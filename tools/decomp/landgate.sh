#!/bin/sh
# landgate.sh FUNC -- the four checks a dungeon landing must pass, in one go.
#
# Run this on the DISPATCHER side, before `git add', on a park whose body is
# believed finished. It never touches csrc/: it splices into a scratch copy and
# prints a verdict. On PASS it names the file to copy over.
#
#     sh tools/decomp/landgate.sh func_s56_80025AD8
#
# WHY A SCRIPT. I ran these four by hand for seven landings on 2026-11-30 and
# the one I kept forgetting is the formatting check -- the func_b57_80170A4C
# landing took its unit from 0 clang-format violations to 314, because a park
# file is a hand-written FRAGMENT whose indentation is whatever its authors
# left, while csrc/ is formatted on save. Nobody notices until the next person
# to open the file produces a 300-line reformat diff on top of their own work.
#
# THE FOUR:
#   1. aligndiff        0 aligned differences AND equal word counts.
#   2. ovlverify        EVERY body in the unit at 0 differing, not just this
#                       one -- a landing changes declarations and callee
#                       prototypes, so it can move its neighbours.
#   3. rodata delta     the compiler must not emit a constant pool or table
#                       the old unit did not. ovlverify and aligndiff both work
#                       per function and CANNOT see this: it is settled by the
#                       link. func_b57_80170A4C measured 1366/1366 at 0
#                       differing for four days while `make containers'
#                       rejected it at `size differs by +0x10', because a local
#                       array initialiser emitted a $LC pool duplicating a data
#                       object splat already emitted from another file.
#   4. clang-format     0 violations, and the body still measures 0 after.
#
# A PASS HERE IS A FAST FILTER, NOT THE DECISION. Run
# tools/decomp/linkcheck.sh after a wave for that, and note WHY it is not
# redundant: aligndiff and ovlverify both MASK the relocated word, so they
# cannot see which SYMBOL a `%lo' refers to. A row count can therefore fall
# while the body gets worse -- measured on func_s56_8002401C, where one cell
# reads 4 aligned differences and is honestly 8, because two global stores are
# swapped and their registers happen to be equal. The link resolves
# relocations, so a swapped `%lo' changes the container's bytes and
# `make containers' catches exactly this class.
set -e

FUNC="$1"
[ -n "$FUNC" ] || { echo "usage: landgate.sh FUNC"; exit 2; }

ROOT="${AZURE_ROOT:-/home/case/projects/azure}"
cd "$ROOT"

UNIT=$(uv run python3 -c "
import sys; sys.path.insert(0, 'tools/decomp')
import parkresidue as pr
p, n = pr.unit_of('$FUNC')
print(p if p else '')")
[ -n "$UNIT" ] || { echo "landgate: no unit carries a stub for $FUNC (landed already?)"; exit 1; }
BASE=$(basename "$UNIT")

D=$(mktemp -d "${TMPDIR:-/tmp}/landgate-XXXXXX")
export AZURE_SCRATCH="$D/sp"
mkdir -p "$AZURE_SCRATCH"
CAND="$D/$BASE"

echo "== $FUNC in $UNIT"

# 1. splice and measure
uv run python3 tools/decomp/parksplice.py "$FUNC" "$CAND" >"$D/splice.log" 2>&1 || {
    echo "FAIL(1): parksplice"; tail -5 "$D/splice.log"; exit 1; }
uv run python3 tools/decomp/aligndiff.py "$CAND" "$FUNC" >"$D/ad.log" 2>&1 || true
AD=$(grep -E 'built .* words, target .* words' "$D/ad.log" | tail -1)
echo "   aligndiff: ${AD:-<no measurement>}"
echo "$AD" | grep -q ', 0 aligned differences' || { echo "FAIL(1): not 0 aligned differences"; exit 1; }
set -- $(echo "$AD" | tr -d ',' | awk '{print $2, $5}')
[ "$1" = "$2" ] || { echo "FAIL(1): word counts differ ($1 vs $2)"; exit 1; }

# 4a. format BEFORE the unit-wide verify, so the verify runs on what lands
BEFORE_FMT=$(clang-format -style=file:.clang-format --dry-run "$CAND" 2>&1 | grep -c warning || true)
clang-format -style=file:.clang-format -i "$CAND"
uv run python3 tools/decomp/aligndiff.py "$CAND" "$FUNC" >"$D/ad2.log" 2>&1 || true
grep -qE ', 0 aligned differences' "$D/ad2.log" || {
    echo "FAIL(4): clang-format changed the measurement"; exit 1; }
echo "   clang-format: $BEFORE_FMT violation(s) fixed; body still 0 after"

# 2. every body in the unit
PRE=$(echo "$FUNC" | sed -E 's/^(func_[^_]+)_.*/\1/')
grep -oE "${PRE}_[0-9A-F]{8}" "$CAND" | sort -u > "$D/names.txt"
uv run python3 tools/decomp/ovlverify.py "$CAND" $(tr '\n' ' ' < "$D/names.txt") 2>&1 \
  | grep -E "^${PRE}_[0-9A-F]{8}: target" > "$D/v.txt" || true
awk -F'[ ,]+' '{t=$3;c=$6;d=$8;n++; if(d!=0||t!=c){print "   BAD: "$0; bad++}}
     END {printf "   ovlverify: %d bodies, %d bad\n", n, bad+0; exit (bad+0)?1:0}' "$D/v.txt" \
  || { echo "FAIL(2): a body in the unit does not verify"; exit 1; }
[ -s "$D/v.txt" ] || { echo "FAIL(2): ovlverify produced no verdicts"; exit 1; }

# 3. rodata delta -- the class only the link can see
for f in "$UNIT" "$CAND"; do
    tools/cdkgcc -O2 -Iinclude -Ipsyq/include -G0 -S -o "$D/$(basename "$f").s" "$f" 2>/dev/null
done
rod () { printf '%s %s' \
    "$(grep -c '^\$LC' "$1" || true)" "$(grep -cE '^[[:space:]]*\.rdata' "$1" || true)"; }
OLD=$(rod "$D/$(basename "$UNIT").s"); NEW=$(rod "$D/$(basename "$CAND").s")
echo "   rodata (LC .rdata): was [$OLD], now [$NEW]"
[ "$OLD" = "$NEW" ] || {
    echo "FAIL(3): the candidate emits different rodata -- the LINK will decide this,"
    echo "         and neither aligndiff nor ovlverify can see it. See func_b57_80170A4C."
    exit 1; }

echo "PASS -- copy it over:  cp $CAND $UNIT"
