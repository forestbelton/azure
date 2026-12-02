#!/usr/bin/env python3
"""permrun.py FUNC [--minutes N] [--jobs N] -- run decomp-permuter on one park.

Parallel searches are safe with no setup. This used to need the wine prefix
pool (`make permuter-prefixes`), because concurrent ccpsx runs in one prefix
silently swapped each other's output -- measured 3 wrong in 80 at 8-way --
which a search selecting the minimum score turns into false winners. The
native compiler has no shared mutable state, so the pool is gone from the
requirements.

Prints ONE line and appends it to nonmatchings/permlog.tsv. A run costs CPU and
no context, so let it run long and read only the verdict.

    python3 tools/decomp/permimport.py func_8004D880
    python3 tools/decomp/permrun.py func_8004D880 --minutes 60 --jobs 8

A `best` below `base` means the permuter found something: its source is in
nonmatchings/FUNC/output-*/, and the gate for it is still verify.py then
make check on a cleaned-up version.

## "IMPROVED" IS NOT FEWER ALIGNED ROWS. MEASURE EVERY WINNER WITH aligndiff.

The permuter's score is its own objective and it is NOT aligndiff's row count.
A lower score can be a WORSE body. Three for three on DUNGEON.BIN on
2026-11-30, every one reported as IMPROVED:

    func_b31f_80171A10   50 -> 30    aligndiff  20 rows vs base  5, AND
                                     SEMANTICALLY WRONG -- it replaced
                                     `*(s16 *)(q + 0x14) = f;' with a
                                     duplicate of the line above it.
    func_s70_80024C14   305 -> 280   aligndiff   9 rows vs base  7.
    func_lo16_8001E994  300 -> 185   aligndiff  14 rows at 67 WORDS, against a
                                     base of 10 rows at 68/68 -- it bought its
                                     score by LOSING A WORD.

Those were 45-60 minute runs at 6-8 jobs each on word-exact bodies whose five
sweeps were all empty -- precisely the case where this is meant to be the right
tool. Yield: zero landings and three confident misleading verdicts.

The score is not broken: with `--stop-on-zero' a 0 is still byte-identical, so
a true match would be recognised. Its GRADIENT just does not point at
aligndiff's metric here, and a body one word short can score better -- the same
trap as ranking parks on the positionwise count, from the other direction.

So never pass a winner onward on the strength of that line:

    uv run python3 tools/decomp/permcheck.py FUNC <unit copy> nonmatchings/FUNC/output-N-1
    uv run python3 tools/decomp/aligndiff.py <unit copy>.permwin.c FUNC --strict

permcheck prints a statement-level diff against the base so a semantic break is
visible. If the winner measures worse, say so and discard it.

JOBS ARE A MACHINE-WIDE BUDGET OF 20, not a per-run setting. This script
counts the jobs every other running permuter already holds and clamps
`--jobs` to what is left, because the jobs are what compete for the machine
the user is also using. If the budget is already spent, it refuses rather
than queueing -- run ONE search at a time.

SCREEN EVERY CANDIDATE BY WORD COUNT BEFORE ANYTHING ELSE, AND BEFORE
COMMITTING A LONG RUN. The permuter's objective is not aligned rows and has
NO LENGTH TERM, so it will happily walk to a longer body. Measured 2026-12-01:

  func_b31f_801730AC  base 270 -> 210, winner EQUAL length, 9 -> 7 rows, and
                      generalising it by hand to the loop's other three copies
                      landed the function.
  func_b05_80174228   base 705 -> 395 in two minutes -- and ALL SIX candidates
                      were 353 or 354 words against 352. Not one word-exact.
  func_s65_8002458C   base 685 -> 645 -- 874 words against 873.

So the protocol is a THREE-MINUTE run, then `permcheck' plus `aligndiff' on
each output, and read the WORD COUNT first: a candidate that is not word-exact
has not been measured at all (the gap inflates every aligndiff bucket), and if
the whole batch is long the objective is pulling the wrong way and a 40-minute
run will too. Three minutes decides what forty would have.

AN EQUAL-LENGTH CANDIDATE IS NOT ENOUGH EITHER -- READ THE ROW COUNT TOO.
Measured 2026-12-01 on func_b27_80174BEC, base 484/20 and all five sweeps
empty, which is the case this tool is meant for: IMPROVED base=1140 ->
best=1120, and the three candidates measured 484/22, 484/22 and 483/22. TWO
WERE WORD-EXACT AND STILL TWO ROWS WORSE THAN THE BASE. So the word count only
rules candidates OUT; it never rules one in. Note the shape of that verdict --
a 1.8% score gain on a body scoring 1140, with three candidates in 8009
iterations. A score improvement smaller than the permuter's own reprinting
noise is not a finding, and on a big body that is most of what three minutes
produces. Start the long run only for a candidate that is equal length AND has
FEWER aligned rows than the base.
"""
import datetime
import io
import os
import re
import signal
import collections
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.environ.get("AZURE_ROOT", os.path.dirname(os.path.dirname(HERE)))
PERMUTER = os.path.join(PROJ, "vendor/decomp-permuter/permuter.py")
LOG = os.path.join(PROJ, "nonmatchings/permlog.tsv")

BASE = re.compile(r"base score = (\d+)")
ITER = re.compile(r"iteration (\d+)")
SCORE = re.compile(r"score = (\d+)")


# Machine-wide, across every concurrent permuter. The user shares this
# box with the search, so this is a ceiling on what the searches may
# take, not a target to reach. Override with AZURE_PERM_JOBS.
MAX_JOBS = int(os.environ.get("AZURE_PERM_JOBS") or 20)


def jobs_in_flight():
    """Jobs held by permuter processes other than this one's children.

    Counts only the TOP-LEVEL permuter.py invocations, identified by PARENTAGE:
    a process is top-level when its parent is not itself a permuter.py.

    WHY NOT BY ARGV. That is what this did, filtering the pool out by looking
    for `multiprocessing' or `forkserver' in the worker's command line -- and
    decomp-permuter's pool carries NEITHER. Its workers are plain forks with
    argv byte-identical to the parent, so an 8-job search presented as nine
    matching processes and the budget read 9 * 8 = 72.

    MEASURED ON 2026-11-30: one live `--jobs 8' search made every subsequent
    permrun refuse with "72 of the 20-job budget is already held", so a second
    search could never start while a first one ran -- and the message named a
    cause that did not exist, which is the expensive part. `ps' showed nine
    processes, one parent and eight forks, all with the same argv.

    Parentage is immune to how the pool is spawned, which argv-matching never
    was. Note the ordering: the `timeout' wrapper is EXCLUDED from the set
    first, so the real top-level (whose parent IS that wrapper) still counts
    while the forks (whose parent is the top-level) do not.
    """
    me = os.getpid()
    matching = {}
    for ent in os.listdir("/proc"):
        if not ent.isdigit() or int(ent) == me:
            continue
        pid = int(ent)
        try:
            with open(os.path.join("/proc", ent, "cmdline"), "rb") as fh:
                argv = fh.read().split(b"\0")
            with open(os.path.join("/proc", ent, "stat"), "rb") as fh:
                stat = fh.read()
        except (IOError, OSError):
            continue
        argv = [a.decode("utf-8", "replace") for a in argv if a]
        if not argv or not any(a.endswith("permuter.py") for a in argv):
            continue
        # The `timeout` wrapper carries the same argv as the search it wraps,
        # so counting both doubles every run -- which quietly halved this
        # budget the moment the wrapper was added. It must also stay OUT of
        # `matching', or the search it wraps looks like a child and vanishes.
        if os.path.basename(argv[0]) == "timeout":
            continue
        # /proc/PID/stat field 4 is the ppid, after a comm field that may
        # itself contain spaces or parentheses -- so split after the last ')'.
        try:
            ppid = int(stat[stat.rindex(b")") + 1:].split()[1])
        except (ValueError, IndexError):
            continue
        matching[pid] = (ppid, argv)

    total = 0
    for pid, (ppid, argv) in matching.items():
        if ppid in matching:
            continue          # a worker fork of a search already counted
        if "-j" in argv:
            try:
                total += int(argv[argv.index("-j") + 1])
            except (IndexError, ValueError):
                total += 1
        else:
            total += 1
    return total


def new_session_and_die_with_parent():
    """preexec: own session (so killpg hits only the search), and PDEATHSIG.

    Without the second half, killing permrun.py orphans the search instead of
    stopping it: os.setsid() puts it out of reach of the shell's own group.

    THE TRAP THIS CREATES, and it has already cost one agent a 50-minute run:
    the summary row is written ONCE, at the end (see the bottom of main()).
    So if permrun.py itself dies -- which it does on SIGHUP when the shell
    that backgrounded it with a bare `&` exits -- the search dies with it via
    PDEATHSIG and NO row is appended and NOTHING is printed. That is
    indistinguishable from a clean search that found nothing, and on
    2026-11-13 it was reported as "exit 0, empty log, no permlog row" and
    nearly filed as a bug in the import path. LAUNCH IT WITH `nohup` (or
    setsid, or a harness that keeps the process alive across the call):

        nohup python3 tools/decomp/permrun.py FUNC --minutes 40 --jobs 6 \
            > run.log 2>&1 &

    An empty log DURING a run is normal -- the child's output is piped and
    only the summary is printed -- so judge a run by the permlog.tsv row,
    never by the log being empty.
    """
    os.setsid()
    try:
        import ctypes
        PR_SET_PDEATHSIG = 1
        ctypes.CDLL("libc.so.6", use_errno=True).prctl(
            PR_SET_PDEATHSIG, signal.SIGTERM, 0, 0, 0)
    except Exception:
        pass            # a missing prctl costs promptness, not the deadline


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        print((__doc__ or "").strip().split("\n\n")[0])
        return 2
    func = args[0]
    minutes = 60.0
    jobs = 0
    for a in sys.argv[1:]:
        if a.startswith("--minutes="):
            minutes = float(a.split("=", 1)[1])
        elif a.startswith("--jobs="):
            jobs = int(a.split("=", 1)[1])
    if "--minutes" in sys.argv:
        minutes = float(sys.argv[sys.argv.index("--minutes") + 1])
    if "--jobs" in sys.argv:
        jobs = int(sys.argv[sys.argv.index("--jobs") + 1])

    if not jobs:
        jobs = max(1, min(8, os.cpu_count() or 1))

    held = jobs_in_flight()
    free = MAX_JOBS - held
    if free < 1:
        print("permrun: REFUSING -- %d of the %d-job budget is already held "
              "by running permuters. Run ONE search at a time; wait for it "
              "or stop it first." % (held, MAX_JOBS))
        return 1
    if jobs > free:
        print("permrun: -j %d clamped to %d (%d of the %d-job budget is held "
              "by other permuters)." % (jobs, free, held, MAX_JOBS))
        jobs = free

    d = os.path.join(PROJ, "nonmatchings", func)
    if not os.path.isdir(d):
        print("permrun: no %s -- run permimport.py %s first"
              % (os.path.relpath(d, PROJ), func))
        return 1

    env = dict(os.environ)

    before = set(os.listdir(d))
    # The deadline is enforced TWICE on purpose. The loop below kills the
    # group when this process sees the clock run out, and `timeout` kills it
    # from inside the group when this process is not there to look -- which
    # happens whenever the shell that backgrounded permrun.py is reaped,
    # leaving permuter.py running in the session os.setsid() gave it with
    # nothing left to time it. That is how 16 searches accumulated on
    # 2026-10-30: each permrun.py had died, and every orphan ran past its
    # --minutes forever. PR_SET_PDEATHSIG makes an orphan die at once rather
    # than at the deadline.
    cmd = ["timeout", "--kill-after=30", "%ds" % int(minutes * 60 + 15),
           sys.executable, PERMUTER, os.path.relpath(d, PROJ),
           "-j", str(jobs), "--better-only", "--stop-on-zero"]
    proc = subprocess.Popen(
        cmd, cwd=PROJ, env=env, stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT, text=True, bufsize=1,
        preexec_fn=new_session_and_die_with_parent)

    base = best = None
    iters = 0
    # EVERY LINE THAT MATCHES NONE OF THE THREE REGEXES USED TO BE DISCARDED,
    # so a permuter that died at import printed `base=?' and nothing else --
    # which reads as a broken park (the known causes being a PERMUTER-guarded
    # structs.h and a park missing the unit's inline declarations) when the
    # real cause may be environmental. Measured 2026-11-25: permuter.py could
    # not `import toml' under the project venv, every run reported `base=?'
    # with 0 iterations, and the park was entirely fine. Keep the tail so the
    # verdict can name the reason.
    tail = collections.deque(maxlen=25)
    t0 = time.time()
    deadline = t0 + minutes * 60
    try:
        assert proc.stdout is not None
        while True:
            if time.time() > deadline:
                os.killpg(os.getpgid(proc.pid), signal.SIGTERM)
                break
            line = proc.stdout.readline()
            if not line:
                break
            tail.append(line.rstrip())
            m = BASE.search(line)
            if m:
                base = int(m.group(1))
                best = base if best is None else best
            m = ITER.search(line)
            if m:
                iters = max(iters, int(m.group(1)))
            for m in SCORE.finditer(line):
                v = int(m.group(1))
                if best is None or v < best:
                    best = v
    except KeyboardInterrupt:
        os.killpg(os.getpgid(proc.pid), signal.SIGTERM)
    finally:
        try:
            proc.wait(timeout=20)
        except subprocess.TimeoutExpired:
            os.killpg(os.getpgid(proc.pid), signal.SIGKILL)

    elapsed = time.time() - t0
    found = sorted(n for n in set(os.listdir(d)) - before if n.startswith("output-"))
    row = "\t".join([
        datetime.date.today().isoformat(), func,
        "%.0fm" % (elapsed / 60.0), "%d" % iters,
        "base=%s" % ("?" if base is None else base),
        "best=%s" % ("?" if best is None else best),
        "rate=%.1f/s" % (iters / elapsed if elapsed else 0),
        ("found=" + ",".join(found)) if found else "found=none",
        "jobs=%d" % jobs,
    ])
    with io.open(LOG, "a", encoding="utf-8") as fh:
        fh.write(row + "\n")
    print(row)
    # A `base=?' IS A FAILURE, NOT A RESULT. Say why, with the permuter's own
    # last words, so the reader is not left to guess between a park problem and
    # an environment problem.
    if base is None:
        print("FAILED: the permuter never reported a base score, so nothing was "
              "searched. Its last output follows.")
        if not tail:
            print("  (it printed nothing at all -- check that %s exists)"
                  % os.path.relpath(PERMUTER, PROJ))
        for ln in tail:
            print("  | %s" % ln)
        hay = "\n".join(tail)
        if "ModuleNotFoundError" in hay or "ImportError" in hay:
            print("  ^ an IMPORT failure: a dependency is missing from the "
                  "interpreter running this script, NOT a problem with the "
                  "park. permuter.py runs under sys.executable.")
        elif "base.c" in hay or "compile" in hay.lower():
            print("  ^ base.c did not compile. Run its compile.sh by hand: "
                  "`bash compile.sh base.c x /tmp/base.o'. The usual causes are "
                  "a PERMUTER-guarded declaration, a callee or DATA symbol the "
                  "park never declared, and a prototype that conflicts with "
                  "csrc/ovl_dungeon_decls.h.")
        raise SystemExit(1)
    if base is not None and best is not None and best < base:
        print("IMPROVED: %d -> %d. Source in %s/output-*/; gate is verify.py "
              "then make check." % (base, best, os.path.relpath(d, PROJ)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
