#!/usr/bin/env python3
"""progress.py -- how far each translation unit has got, by function and by word.

`guard.py` answers one question ("is every function splat knows about still
accounted for?") and prints one number. This answers the other one: for each
file in csrc/, how many of its functions are C, how many are still
INCLUDE_ASM, how many of those have a park file with measurements, and what
share of the unit's WORDS is done -- which is the figure that moves when a
600-word function lands and the function count barely notices.

  progress.py                 every unit, plus a TOTAL row
  progress.py unk_1C540 ...   those units' remaining stubs, smallest first
  progress.py --parked        every park file, closest first

The function names come from csrc/*.c -- INCLUDE_ASM invocations and
definitions, with guard.py's own regexes, so the two tools cannot disagree
about what exists. The SIZES come from `objdump -t` on build/csrc/<unit>.o,
which carries every function in the unit including the INCLUDE_ASM'd ones,
since the asm is assembled into the same object. That means the word columns
need a build: without one they read `-`, and after a source edit they are as
stale as build/. The asm/nonmatchings headers are the fallback, and they only
ever cover the stubs.
"""
import glob, os, re, subprocess, sys

PROJ = os.environ.get('AZURE_ROOT',
    os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
OBJDUMP = os.environ.get('OBJDUMP', 'mips64-linux-gnu-objdump')

STUB_RE = re.compile(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)')
# The parameter list must be matched lazily -- see the note in guard.py, whose
# regex this is. Greedy matching swallows a run of bodyless definitions whole
# and reports all but the first as missing.
# A LANDED FUNCTION IS LANDED WHETHER OR NOT IT IS STILL CALLED `func_<addr>`.
# This matched `func_[0-9A-Fa-f]+` only until 2026-11-10, so every renamed
# definition was invisible: csrc/main/c_server.c counted 2 of its 46 functions
# and the project total was short by the number of names the sweeps had
# recovered. A declaration still cannot match, because the pattern requires
# `)` followed by `{` rather than `;`, and a statement keyword cannot, because
# the name has to sit at column 0.
DEF_RE = re.compile(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{', re.M)
# AN OLD-STYLE (K&R) DEFINITION PUTS ITS PARAMETER DECLARATIONS BETWEEN `)`
# AND `{`, so DEF_RE's `\)\s*\{` cannot see it and the function is counted as
# a stub. Found 2026-11-03: func_8009C7A8 is landed K&R on purpose -- a
# prototyped definition is byte-identical but adds three
# incompatible-pointer-type warnings, because the unit already disagrees with
# itself about that handler slot's types -- and ovl_town's landed count was
# one LOW for it. The whole-unit sweep's `awk` recipe does catch it, so the
# sweep expectation became "progress.py's count, plus yours, plus TWO" and
# only one of the two showed up as a failure line, which is how it surfaced.
#
# The K&R signature's parameter list is BARE IDENTIFIERS with no types, and
# the line ends without `;` or `{`.
#
# `void` IS a bare identifier, which my first version of this missed: it
# matched every `void func_X(void)` definition line -- 44 in ovl_town alone --
# and inflated the function total by 13 before the filter below was added.
# DEF_RE already handles those, because its `\)\s*\{` spans the newline.
# So the identifiers are filtered against the C type keywords, which is what
# makes the K&R form unambiguous.
KNR_RE = re.compile(
    r'^[A-Za-z_][\w \*]*?\b(func_(?:[A-Za-z][A-Za-z0-9]*_)?[0-9A-Fa-f]+)\s*\('
    r'(\s*[A-Za-z_]\w*\s*(?:,\s*[A-Za-z_]\w*\s*)*)\)\s*$', re.M)
TYPE_WORDS = {
    'void', 'int', 'char', 'short', 'long', 'float', 'double', 'signed',
    'unsigned', 'const', 'volatile', 'struct', 'union', 'enum',
    's8', 's16', 's32', 's64', 'u8', 'u16', 'u32', 'u64', 'f32', 'f64',
}


def knr_defs(text):
    """Names defined in the old-style form, excluding anything whose
    'parameter list' is really a type."""
    out = []
    for name, params in KNR_RE.findall(text):
        ids = [q.strip() for q in params.split(',')]
        if any(q in TYPE_WORDS for q in ids):
            continue
        out.append(name)
    return out
ALIAS_RE = re.compile(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*'
                      r'__asm__\s*\(\s*"(\w+)"\s*\)\s*;', re.M)


def units():
    """unit -> (C function names, INCLUDE_ASM names), in csrc order.

    csrc/ nests to ANY depth, and a unit is keyed by its path under csrc/
    without the suffix -- 'main/c_server', 'main/debug/cardinfo' -- so
    `sizes()` finds build/csrc/<key>.o.

    THIS GLOB HAS SILENTLY UNDER-REPORTED TWICE. It was flat, and carving the
    0x80020000 overlay into csrc/main/ on 2026-11-10 dropped 171 functions out
    of the total without failing anything; it was then two levels, and moving
    the twin's units to csrc/main/debug/ on 2026-11-13 dropped 240 and the
    one park. Both times the headline percentage went UP. It recurses now, so
    there is no third time. guard.py had the identical bug, same day.
    """
    # A STUB WHOSE ADDRESS IS DECLARED AS DATA IS NOT A FUNCTION, and two of
    # them were inflating this total. `func_lo20_8001E814' (6,667 words) and
    # `func_b31f_80174674' (2,083) are a data blob inside lo20's `c' subsegment
    # and b31f's recovered table block -- splat emits nothing for either, which
    # is why their listings live in docs/recovered-listings/, and
    # splat/dungeon.bin_extra_syms.txt declares each one as DATA
    # (`D_lo20_8001E814', `D_b31f_80174674').
    #
    # Their INCLUDE_ASM lines are load-bearing: that macro is what emits the
    # bytes at those addresses, so the stubs cannot simply go. But counting
    # them as unfinished FUNCTIONS says the project owes 8,750 words of
    # decompilation that nobody can ever write. The pair has been quietly
    # overstating the denominator and understating the percentage all along.
    #
    # The test is the one extra_syms itself records: a `D_<tag>_<addr>' entry at
    # the same tag and address as a `func_<tag>_<addr>' stub.
    data_syms = set()
    try:
        _es = open(PROJ + '/splat/dungeon.bin_extra_syms.txt').read()
        for _m in re.finditer(r'^D_([a-z0-9]+)_([0-9A-Fa-f]{8})\s*=', _es, re.M):
            data_syms.add('func_%s_%s' % (_m.group(1), _m.group(2)))
    except OSError:
        pass

    out = {}
    for f in sorted(glob.glob(PROJ + '/csrc/**/*.c', recursive=True)):
        t = open(f).read()
        stubs = [s for s in STUB_RE.findall(t) if s not in data_syms]
        found = DEF_RE.findall(t) + knr_defs(t)
        done = [n for n in dict.fromkeys(found) if n not in stubs]
        # A definition may be emitted under an __asm__ label, so its C name is
        # not the assembler name (matching-levers section 7). Count the label.
        for name, label in ALIAS_RE.findall(t):
            if re.search(r'^[A-Za-z_][\w \*]*?\b' + name + r'\s*\([^;]*?\)\s*\{',
                         t, re.M) and label not in done:
                done.append(label)
        key = os.path.relpath(f, PROJ + '/csrc')[:-2]
        out[key] = (done, stubs)
    return out


def sizes(unit):
    """name -> size in bytes for one unit, from its object or from the asm."""
    o = '%s/build/csrc/%s.o' % (PROJ, unit)
    if os.path.exists(o):
        try:
            out = subprocess.run([OBJDUMP, '-t', o], capture_output=True,
                                 text=True).stdout
        except FileNotFoundError:
            out = ''
        if out:
            got = {}
            for l in out.split('\n'):
                p = l.split()
                # addr flags 'F' '.text' size name -- the size field is the
                # one before the name, and a symbol with no size (an alias,
                # or a label) must not overwrite a real one.
                if len(p) >= 2 and ' F ' in l and '.text' in l:
                    n, sz = p[-1], int(p[-2], 16)
                    if sz or n not in got:
                        got[n] = sz
            if got:
                return got
    got = {}
    for f in glob.glob(PROJ + '/asm/nonmatchings/*/*.s'):
        m = re.search(r'nonmatching (\w+), (0x[0-9A-Fa-f]+)', open(f).read())
        if m:
            got[m.group(1)] = int(m.group(2), 16)
    return got


def parks():
    """func -> (built, target, diff), or None when the first line says nothing."""
    out = {}
    # THIS GLOBBED docs/near-misses/ ALONE -- the OLD block's park directory,
    # which holds 2 files -- so the `parked' column read 0 FOR EVERY UNIT IN THE
    # PROJECT and `--parked' printed nothing, while docs/dng-parks/ held 83
    # parks. Reported by an agent on 2026-11-26; parkstats.py had the identical
    # wiring and parkresidue.py's own header records three more tools with it.
    # The dng parks do not carry the `N of M words, N DIFF' header this parses,
    # so they come back as "no measurement" rather than a figure -- which is
    # honest, and is what `--parked' then says. parkresidue.py is the tool that
    # MEASURES them.
    for f in (glob.glob(PROJ + '/docs/near-misses/func_*.c')
              + glob.glob(PROJ + '/docs/dng-parks/func_*.c')
              + glob.glob(PROJ + '/docs/dungeon-parks/func_*.c')):
        m = re.search(r'(\d+) of (\d+) words, (\d+) DIFF', open(f).readline())
        out[os.path.basename(f)[:-2]] = (int(m.group(1)), int(m.group(2)),
                                         int(m.group(3))) if m else None
    return out


def table(us, PARK):
    rows = []
    unknown = False
    for unit, (done, stubs) in us.items():
        sz = sizes(unit)
        wd = sum(sz.get(n, 0) for n in done) // 4
        ws = sum(sz.get(n, 0) for n in stubs) // 4
        if not sz:
            unknown = True
        rows.append((unit, len(done) + len(stubs), len(done), len(stubs),
                     len([n for n in stubs if n in PARK]), wd, wd + ws))
    rows.sort(key=lambda r: (-r[3], -r[6]))
    w = max(len(r[0]) for r in rows)
    fmt = '%-*s  %5s %5s %5s %6s  %7s %7s %6s'
    print(fmt % (w, 'unit', 'funcs', 'C', 'stub', 'parked', 'words', 'of', 'done'))
    tot = [0] * 6
    for r in rows:
        tot = [a + b for a, b in zip(tot, r[1:])]
        pct = '%5.1f%%' % (100.0 * r[5] / r[6]) if r[6] else '     -'
        print('%-*s  %5d %5d %5d %6d  %7s %7s %s' %
              (w, r[0], r[1], r[2], r[3], r[4],
               r[5] or '-', r[6] or '-', pct))
    pct = '%5.1f%%' % (100.0 * tot[4] / tot[5]) if tot[5] else '     -'
    print('%-*s  %5d %5d %5d %6d  %7d %7d %s' %
          (w, 'TOTAL', tot[0], tot[1], tot[2], tot[3], tot[4], tot[5], pct))
    if unknown:
        print('\nsome units have no build/csrc/*.o; run make for the word columns')


def listing(us, PARK, wanted):
    for unit in wanted:
        if unit not in us:
            print('no such unit: %s' % unit, file=sys.stderr)
            continue
        stubs = us[unit][1]
        sz = sizes(unit)
        print('%s -- %d stubs, %d words still asm' %
              (unit, len(stubs), sum(sz.get(n, 0) for n in stubs) // 4))
        for n in sorted(stubs, key=lambda n: sz.get(n, 0)):
            if n not in PARK:
                state = ''
            elif PARK[n] is None:
                state = '  parked'
            else:
                state = '  parked %d/%d words, %d DIFF' % PARK[n]
            print('  %-18s %5d words%s' % (n, sz.get(n, 0) // 4, state))


def parked_listing(PARK):
    rows = [(n,) + p for n, p in PARK.items() if p]
    rows.sort(key=lambda r: (r[3], r[2]))
    for n, built, target, diff in rows:
        flag = '' if built == target else '  (%+d words)' % (built - target)
        print('%-18s %5d of %-5d words  %4d DIFF%s' % (n, built, target, diff, flag))
    blank = sorted(n for n, p in PARK.items() if not p)
    if blank:
        print('\nno measurement in the first line of: %s' % ' '.join(blank))


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    us, PARK = units(), parks()
    if '--parked' in sys.argv:
        parked_listing(PARK)
    elif args:
        listing(us, PARK, args)
    else:
        table(us, PARK)
