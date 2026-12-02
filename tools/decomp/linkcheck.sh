#!/bin/sh
# linkcheck.sh -- run `make containers' in an ISOLATED COPY of the repo, so it
# is safe to run while agents are live.
#
# WHY THIS EXISTS. `make containers' relinks build/<container>.elf, and
# ovlverify.py READS build/<container>.elf as its reference bytes
# (ovlverify.py:241). An agent that calls ovlverify while ld is rewriting that
# file gets garbage back, which looks like a real difference -- and the cost of
# that is an agent discarding a body that was already correct. ovlverify's own
# header records the case where `make build/town.bin' rewrote town.bin.elf
# under a measurement. So with a batch in flight there are only two options:
# wait for the batch, or build somewhere else. This is somewhere else.
#
# AND IT IS THE ONLY CHECK THAT DECIDES SOME THINGS. ovlverify and aligndiff
# both work per function and cannot see a duplicated or mispositioned RODATA
# object, because that is settled by the LINK. func_b57_80170A4C measured
# 1366/1366 at 0 differing for four days while `make containers' rejected it
# with `size differs by +0x10' -- a constant pool duplicating a data object the
# link brought together from another file. A standalone probe cannot see that
# class at all.
#
#     sh tools/decomp/linkcheck.sh            # sync + build + verdicts
#     sh tools/decomp/linkcheck.sh --fresh    # rebuild the copy from scratch
#
# First run copies ~2.9G and takes a few minutes; later runs rsync only what
# changed, so they cost about one link.
set -e

SRC="${AZURE_ROOT:-/home/case/projects/azure}"
W="${AZURE_LINKCHECK_DIR:-/home/case/azure-linkcheck}"

[ "$1" = "--fresh" ] && rm -rf "$W"

mkdir -p "$W"

# scratch/ is 2.3G of agent working files and dumps; only three subdirectories
# are build inputs. cdk-gcc is the game compiler, psx272-gcc the second one
# that stands in for PSY-Q 4.0 on the 0x80400000 twin (without it the main.bin
# debug objects fail), and psyq-include-lf the LF-converted PSY-Q headers.
# /asm/ IS EXCLUDED, AND THAT IS LOAD-BEARING, NOT AN OPTIMISATION.
# Everything under asm/ is splat output and nothing else -- it is gitignored and
# regenerated wholesale by `splat split'. If rsync copies SRC's asm/ in, it
# OVERWRITES the listings splat generated here, and then the yaml content stamp
# below lies: the stamp says "W's linker scripts match W's yaml", which is true,
# while W's asm/ has silently reverted to whatever SRC happens to have.
#
# MEASURED ON 2026-11-30, and it cost a false FAIL. splat/dungeon.bin.yaml had
# just gained a `.rodata, ovl_dng_lo16' window. The first run after that change
# saw the hash differ, re-split in W, and reported all four containers
# byte-identical -- correct. The SECOND run saw the same hash, skipped the
# re-split, and rsync had just restored SRC's pre-change listings, so dungeon.bin
# came out +0x50 with the first difference at 0x2ab85c, inside the very window
# that had changed. The failure looked exactly like the landing under test
# breaking the container, which is the most expensive way for this script to be
# wrong: the honest answer was already proved and the next step would have been
# to discard a correct body.
#
# /build/ IS EXCLUDED FOR THE SAME REASON, and leaving it in reproduced the
# identical false FAIL one directory over. build/*.ld is ALSO splat output, so
# rsync restored SRC's stale linker script over the one `splat split' had
# generated here, and the stamp then `touch'ed that stale file to look current.
# The symptom was a container whose asm/ was right and whose LINKER SCRIPT had
# no `.rodata' window at all -- 0x8052 bytes differing from 0x2a3034, which
# again looked like the landing under test. Checked rather than guessed:
# `grep ovl_dng_lo16 build/dungeon.bin.ld' in the copy showed DATA_START
# running straight into TEXT_START while the copy's asm/data/2A3000.data.s
# correctly held only the first table's 13 words.
#
# So W owns its whole build tree. That is also what makes later runs cheap --
# make rebuilds only what the synced sources changed -- and nothing in build/
# is an input that SRC should be dictating.
#
# THE GENERAL RULE, since this bug has now appeared three times in this script:
# the stamp records that W's GENERATED files match W's yaml. Anything generated
# that rsync is allowed to overwrite breaks that invariant silently, and the
# failure always presents as the body under test breaking the container.
#
# .agentwork/ IS EXCLUDED FOR A DIFFERENT REASON, and it is the only exclude
# here that is about concurrency rather than correctness. Agents keep working
# copies and compiler temp files under $SRC/.agentwork/. Those temps are
# created and unlinked continuously, so rsync hits "file has vanished",
# returns code 24, and -- because this script runs under `set -e' -- the whole
# linkcheck ABORTS BEFORE BUILDING ANYTHING. The symptom is no output at all,
# which is easy to misread as a pass. It is never a build input, so never copy
# it.
rsync -a --delete \
      --exclude '/scratch/' --exclude '/.git/' \
      --exclude '/asm/' --exclude '/build/' \
      --exclude '/.agentwork/' \
      "$SRC"/ "$W"/
mkdir -p "$W/scratch"
for d in cdk-gcc psx272-gcc psyq-include-lf; do
    [ -d "$SRC/scratch/$d" ] && rsync -a --delete "$SRC/scratch/$d" "$W/scratch/"
done

# build/*.ld is generated from splat/*.yaml by `splat split'. If make decides
# the .ld is stale it reruns `splat split', which fails here anyway -- splat is
# in the project venv and make runs under the system python.
#
# MTIME IS THE WRONG TEST, and this is the trap. On 2026-11-30
# splat/dungeon.bin.yaml was four days NEWER than build/dungeon.bin.ld and the
# .ld was perfectly current: the yaml's last CONTENT change was committed the
# day before the .ld was generated and the file had merely been touched since.
# Regenerating proved it -- the new .ld was byte-identical. So a refusal on
# mtime alone blocks a correct check, and the honest test is a CONTENT hash.
#
# When the hash does differ, regenerate here rather than refusing: this copy is
# isolated, so `splat split' rewriting asm/ in it cannot take a listing out
# from under a live agent, which is the only reason that command is forbidden
# elsewhere.
# The stamp lives OUTSIDE $W. Inside it, `rsync --delete' removes it on the
# next run -- the source tree has no such file, so it counts as extra -- and
# the script then regenerates the linker scripts every single time while
# appearing to work. Found by noticing the "content changed" line on a run
# where no yaml had changed.
STAMP="$W.yaml-sha"
NOW=$(cat "$SRC"/splat/*.yaml | sha256sum | cut -d' ' -f1)
if [ -f "$STAMP" ] && [ "$(cat "$STAMP")" = "$NOW" ]; then
    touch "$W"/build/*.ld
else
    echo "linkcheck: splat/*.yaml content changed since the last run; regenerating the linker scripts."
    for y in "$W"/splat/*.yaml; do
        case "$y" in *_undefined_funcs_auto.txt) continue ;; esac
        ( cd "$W" && AZURE_ROOT="$W" uv run --project "$SRC" splat split "splat/$(basename "$y")" >/dev/null 2>&1 ) || {
            echo "linkcheck: splat split failed on $(basename "$y")"; exit 1; }
    done
    printf '%s' "$NOW" > "$STAMP"
    touch "$W"/build/*.ld
fi

cd "$W"
AZURE_ROOT="$W" make containers -j"${JOBS:-12}" 2>&1 | tail -40
