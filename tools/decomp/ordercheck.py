"""Every emitted item in a unit must be in ascending address order.

A unit's `.text` is emitted in FILE ORDER: each `INCLUDE_ASM` drops its listing
where it stands, and each definition compiles where it stands. The container
therefore requires the file's order to match the original layout, which is
ascending by address -- and `csrc/ovl_dng_lo20.c` satisfies that across all 111
of its emitted items, as does every other unit (measured; see below).

NOTHING IN THIS PROJECT CHECKED IT UNTIL NOW, and that gap cost a day. On
2026-11-26 `parksplice` spliced a multi-body park by placing its three joined
bodies TOGETHER as one block at the first body's position, rather than each at
its own head's position. That put func_lo20_80027328 before func_lo20_80026F04
and the dungeon container came out with 250 differing words. Every existing
check passed on it: the park measured 0 differing per body, `parkcheck --splice`
was clean, `declcheck` was clean, and `make check` was clean -- because a
per-function comparison is placement-independent and only the container is not.

So this is the cheapest possible guard against the most expensive kind of
mistake, and it runs without a build.

    uv run python tools/decomp/ordercheck.py            # every unit
    uv run python tools/decomp/ordercheck.py <file.c>   # one file

Prints the inversions and exits non-zero if any unit has one.

A NOTE ON WHAT THIS DOES NOT PROVE. Ascending order is necessary, not
sufficient: a body can sit in the right place and still be wrong, and the
container is the only authority on that. This check exists to make one specific
silent failure loud, nothing more.
"""
import os
import re
import sys
import glob

PROJ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

# An emitted item is either an INCLUDE_ASM or a function DEFINITION. The
# definition pattern requires the brace on its own line, which is this tree's
# style (Allman) -- a declaration ends in `;' and is not matched, which is the
# distinction that matters here and the one a looser pattern gets wrong.
ITEM = re.compile(
    r'INCLUDE_ASM\("[^"]*",\s*(\w+)\s*\)\s*;'
    r'|\n[A-Za-z_][A-Za-z_0-9 \*]*?\b(\w*_[0-9A-Fa-f]{8})\s*\([^;{]*\)\s*\n\{')

ADDR = re.compile(r"_([0-9A-Fa-f]{8})$")


def items(path):
    """-> [(name, addr)] in FILE order, for every item with an address in its name."""
    t = open(path, encoding="utf-8", errors="replace").read()
    out = []
    for m in ITEM.finditer(t):
        name = m.group(1) or m.group(2)
        a = ADDR.search(name)
        if a:
            out.append((name, int(a.group(1), 16)))
    return out


def check(path):
    """-> list of (prev_name, next_name) pairs that are out of order."""
    seq = items(path)
    return [(seq[i][0], seq[i + 1][0])
            for i in range(len(seq) - 1) if seq[i][1] >= seq[i + 1][1]]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    paths = args or sorted(glob.glob(os.path.join(PROJ, "csrc", "*.c")))
    bad = 0
    total = 0
    for p in paths:
        inv = check(p)
        total += len(items(p))
        if inv:
            bad += 1
            print("%s: %d ORDER INVERSION(S)" % (os.path.relpath(p, PROJ), len(inv)))
            for a, b in inv[:8]:
                print("    %s  then  %s" % (a, b))
            if len(inv) > 8:
                print("    ... and %d more" % (len(inv) - 8))
    print("%d unit(s) checked, %d emitted item(s), %d with an order inversion"
          % (len(paths), total, bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
