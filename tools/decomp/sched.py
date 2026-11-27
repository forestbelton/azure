#!/usr/bin/env python3
"""sched.py -- read cc1psx's instruction-scheduler decisions for one function.

`tools/decomp/dump.sh` already collects all sixteen of cc1psx's RTL dumps;
this reads the two scheduler ones out of that collection and prints the part
for one function, so that an insn number in a ready list can be turned back
into an instruction.

    sched2  after reload, with HARD registers -- the pass that interleaves the
            prologue saves with the body, so this is the one matching wants
    sched   before register allocation

Each dump prints, per basic block: every insn's `priority` and `ref_count`;
the ready list at each cycle as `;; ready list at T-N:` with the reordering
that follows it; every hazard decision (`;; blocking insn N for M cycles`,
`;; insn N has a greater potential hazard`, `;; launching N before M`); and
then the scheduled RTL.

WHY THIS EXISTS: "sched's tie-break is INSN_LUID" is the THIRD key, not the
first, and several write-ups in this repo leaned on it. The order the keys
actually apply in -- with gcc 2.7.2's sched.c line numbers -- is in section 8
of docs/matching-levers.md. Two things that dump reading settles immediately:

  * which insns share a priority, because `schedule_select` only ever chooses
    WITHIN a priority group. **Priority is NOT the longest path from the block
    start, which is what this docstring used to say, and reading it that way
    makes a tie INVISIBLE.** `priority()` accumulates
    `priority(x) + insn_cost(x) - 1` over LOG_LINKS, so an edge of latency 1
    contributes NOTHING -- sched.c's own comment says the subtraction is there
    precisely "so that in such cases all instructions will end up with a
    priority of one, and hence no scheduling will be done". So:

        priority = 1 + (LOADS strictly upstream in the longest producer chain)

    at a load latency of 2, and A CHAIN OF ALU INSNS DOES NOT RAISE IT AT ALL.
    An agent verified that against all 20 printed priorities in two blocks on
    2026-11-26, and the compiler's comment says the same thing independently.
    That is why so much of a function sits at priority 1 and the choice there
    is `potential_hazard` rather than the dependence graph (func_8005947C is
    priority 1 throughout; func_8003719C runs 1 to 11, all of its entry region
    at 1).

    **Within a group the choice is `potential_hazard`, and IT IS NOT A
    PER-UNIT CONSTANT.** I wrote that here two hours earlier, from one agent's
    report, without checking -- and a second agent measured the same two insns
    on the same cycle REVERSING between two spellings, which sent me to the
    source. `potential_hazard` (sched.c) is gated on `max_blockage > 1`, then
    calls `blockage_range (unit, insn)` -- **which takes the INSN** -- and
    finally scales by `(unit_n_insns[unit] - 1) * 0x1000 + unit`, where
    `unit_n_insns` is **live scheduling state**. So the value varies with the
    instruction AND with how much is already on the unit, and for a unit whose
    `max_blockage` is 1 or less it contributes nothing at all.

    What does hold: some patterns declare no `type` attribute (`abssi2` is
    one), so they match no `define_function_unit` and score 0; and
    `schedule_select` guards its swap with `if (best_insn != 0)`, so an insn
    already at `ready[0]` can win without any comparison. **Do not predict the
    winner -- read the trace.** `sched.py` prints the `now` list and an
    explicit `has a greater potential hazard` line when the override fires; its
    absence between two spellings is itself the measurement.

    `rank_for_schedule` also has a THIRD key before LUID -- the insn's class
    against `last_scheduled_insn` -- which no sweep in this project has yet
    used;
  * which insn number is which instruction, via `--insn`.

Scheduling runs BACKWARD: `T-N` counts cycles from the block end, so the insn
chosen at the LARGEST T is the one emitted first.

    python3 tools/decomp/sched.py cand.c func_8003719C
    python3 tools/decomp/sched.py cand.c func_8003719C --sched1
    python3 tools/decomp/sched.py cand.c func_8003719C --insn 27
    python3 tools/decomp/sched.py cand.c func_8003719C --rtl

`--keep` skips the recompile and reads the dumps already in the scratch
directory, which is what to use when stepping through several insn numbers.
"""
import os
import re
import subprocess
import sys

import asmlib


def dumpdir(src):
    """Where dump.sh puts `src`'s dumps: keyed on PATH AND CONTENT.

    This used to be `dumps/<basename>' in both tools, and a sweep's cells all
    keep the unit basename on purpose -- so cell 2 overwrote cell 1 and --keep
    answered from the wrong cell. dump.sh carries the full account.

    The key must match dump.sh's `sha1sum' of the NUL-terminated absolute path
    followed by the file's bytes. `collect' cross-checks against the directory
    dump.sh prints, so a drift between the two is loud.
    """
    import hashlib
    ab = os.path.abspath(src)
    h = hashlib.sha1()
    h.update(ab.encode() + b"\0")
    with open(src, "rb") as f:
        h.update(f.read())
    base = os.path.splitext(os.path.basename(src))[0]
    return os.path.join(asmlib.SP, 'dumps', '%s.%s' % (base, h.hexdigest()[:12]))


def collect(src, keep=False):
    """Run dump.sh for `src` unless --keep; return its dump directory."""
    d = dumpdir(src)
    if keep and os.path.isdir(d):
        return d
    r = subprocess.run([os.path.join(asmlib.PROJ, 'tools/decomp/dump.sh'), src],
                       cwd=asmlib.PROJ, capture_output=True, text=True)
    out = r.stdout + r.stderr
    m = re.search(r"dump\.sh: dumps in (\S+)", out)
    if m and os.path.abspath(m.group(1)) != os.path.abspath(d):
        raise asmlib.CompileError(
            "sched.py and dump.sh disagree about the dump directory:\n"
            "  sched.py expected %s\n  dump.sh  reported %s\n"
            "The two key computations have drifted -- fix them before trusting "
            "any dump figure." % (d, m.group(1)))
    if not os.path.isdir(d):
        raise asmlib.CompileError(out)
    return d


def section(text, func):
    """The dump text for one function, between its header and the next."""
    starts = [(m.start(), m.group(1))
              for m in re.finditer(r'^;; Function (\S+)', text, re.M)]
    for k, (pos, name) in enumerate(starts):
        if name == func:
            end = starts[k + 1][0] if k + 1 < len(starts) else len(text)
            return text[pos:end]
    raise SystemExit('sched.py: no `;; Function %s` in the dump (it holds: %s)'
                     % (func, ', '.join(n for _, n in starts[:8]) or 'nothing'))


def split_rtl(sec):
    """(decisions, rtl): the `;;` trace, and the printed RTL after it."""
    m = re.search(r'^\(note ', sec, re.M)
    return (sec[:m.start()], sec[m.start():]) if m else (sec, '')


def one_insn(rtl, n):
    """The RTL for insn N as printed, paren-balanced."""
    m = re.search(r'^\((?:insn|jump_insn|call_insn)(?::\w+)? %d ' % n, rtl, re.M)
    if not m:
        return None
    depth = 0
    for j in range(m.start(), len(rtl)):
        if rtl[j] == '(':
            depth += 1
        elif rtl[j] == ')':
            depth -= 1
            if depth == 0:
                return rtl[m.start():j + 1]
    return rtl[m.start():]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) < 2:
        raise SystemExit('usage: sched.py <file.c> <func> '
                         '[--sched1] [--insn N] [--rtl] [--keep]')
    src, func = args[0], args[1]
    name = 'sched' if '--sched1' in sys.argv else 'sched2'
    path = os.path.join(collect(src, '--keep' in sys.argv), name)
    if not os.path.exists(path):
        raise SystemExit('sched.py: dump.sh collected no %s for %s' % (name, src))
    sec = section(open(path, encoding='utf-8', errors='replace').read(), func)
    decisions, rtl = split_rtl(sec)

    if '--insn' in sys.argv:
        n = int(sys.argv[sys.argv.index('--insn') + 1])
        print(one_insn(rtl, n) or 'sched.py: no insn %d in this function' % n)
        return 0
    if '--rtl' in sys.argv:
        print(rtl, end='')
        return 0

    # Only the per-insn lines, and not the block tail's sentinel (gcc gives the
    # last insn a huge priority so the backward pass takes it first).
    pris = sorted({int(m.group(1)) for m in
                   re.finditer(r'^;; insn\[\s*\d+\]: priority =\s*(\d+)',
                               decisions, re.M)}
                  - {2147483647})
    pris = [x for x in pris if x < 1 << 20]
    print(decisions, end='')
    print(';; priorities present: %s%s'
          % (', '.join(str(x) for x in pris) or 'none',
             '  <-- ALL 1, so the priority key does nothing here and'
             '\n;;   schedule_select decides on potential_hazard instead'
             if pris == [1] else ''))
    print(';; %d line(s) of scheduled RTL follow in the dump'
          ' (--rtl prints them, --insn N prints one)' % rtl.count('\n'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
