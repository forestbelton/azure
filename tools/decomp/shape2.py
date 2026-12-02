"""Per-symbol addressing SHAPE, matching HI16 to a LO16 on THE SAME SYMBOL.

shape.py (.agentwork/ac4cmg/shape.py) pairs each HI16 with the NEXT LO16 reloc
regardless of symbol.  Two symbols materialised in interleaved slots therefore
cross-attribute: at 0x9d8 a `lui %hi(D_8008333C)' is followed by
`addiu %lo(D_800EA000)' and shape.py counts an addiu-base for D_8008333C that
does not exist.  That is where the "1 addiu-base + 7 folded-lh" line came from.

Counts the LO16 relocs per symbol by the MNEMONIC THAT CARRIES THEM, which
needs no pairing at all:
    addiu %lo      -> a 3-word materialisation (lui + addiu + a separate load)
    load/store %lo -> a 2-word materialisation (lui + the folded load)
"""
import sys, os, re, subprocess, collections
sys.path.insert(0, '/home/case/projects/azure/tools/decomp')
import asmlib

LOADS = set('lb lbu lh lhu lw lwl lwr sb sh sw swl swr lwc1 swc1 ld sd'.split())

def items_from_object(src, func):
    asmlib.build(src, gasG=0, cflags=('-G0',))
    o = os.path.join(asmlib.procdir(), os.path.splitext(os.path.basename(src))[0] + ".o")
    r = subprocess.run(["mips64-linux-gnu-objdump", "-dr", "--no-show-raw-insn", o],
                       capture_output=True, text=True).stdout
    blk, inf = [], False
    for l in r.split("\n"):
        if re.match(r'^[0-9a-f]+ <%s>:' % re.escape(func), l):
            inf = True; continue
        if inf and re.match(r'^[0-9a-f]+ <\w+>:', l):
            break
        if inf and l.strip():
            blk.append(l)
    items = []
    for l in blk:
        if 'R_MIPS' in l:
            if items: items[-1][2].append(l.strip())
        elif re.match(r'\s+[0-9a-f]+:', l):
            m = re.match(r'\s+([0-9a-f]+):\s+(\S+)', l)
            items.append([m.group(2), m.group(1), []])
    return [(mn, addr, rel) for mn, addr, rel in items]

def items_from_listing(path, func):
    """Target listing rows: `/* HHHH AAAAAAAA WWWWWWWW */ mnemonic operands'."""
    items = []
    for line in open(path):
        m = re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]+ \*/\s+(\S+)\s*(.*)', line)
        if not m: continue
        addr, mn, ops = m.group(1), m.group(2).strip('.'), m.group(3)
        rel = []
        # THE OFFSET FORM IS LOAD-BEARING, NOT A CURIOSITY.  A listing writes
        # `%hi(D_8001F668 + 0x2)' when the reference is to a symbol PLUS an
        # offset, and a bare `(\w+)' cannot match it -- so those references
        # were silently dropped FROM THE TARGET SIDE ONLY, which inflated the
        # candidate's relative HI count and manufactured a per-symbol
        # "surplus" that does not exist.  On func_lo16_80019AF8 that cost a
        # whole visit: a brief entry, a park section and a memory entry all
        # claiming one symbol read HI 3 against 2, when it reads 3 against 3,
        # plus six source forms measured to "fix" a surplus that was never
        # there.  The symbol is captured WITHOUT the offset, because the
        # census question is which symbol is materialised, not at what
        # displacement.  (func_lo16_80019AF8's target has 1 such %hi and 3
        # such %lo; func_lo16_8001AC4C's has none, which is why its figures
        # were never wrong.)
        hm = re.search(r'%hi\((\w+)(?:\s*\+\s*[^)]+)?\)', ops)
        lm = re.search(r'%lo\((\w+)(?:\s*\+\s*[^)]+)?\)', ops)
        if hm: rel.append('R_MIPS_HI16 ' + hm.group(1))
        if lm: rel.append('R_MIPS_LO16 ' + lm.group(1))
        items.append((mn, addr, rel))
    return items

def shape(items):
    hi = collections.Counter(); lo = collections.Counter()
    for mn, addr, rel in items:
        for r in rel:
            m = re.search(r'R_MIPS_HI16\s+(\S+)', r)
            if m: hi[m.group(1)] += 1
            m = re.search(r'R_MIPS_LO16\s+(\S+)', r)
            if m:
                kind = 'addiu-base(3w)' if mn in ('addiu', 'addu', 'ori', 'daddiu') \
                       else ('folded-%s(2w)' % mn if mn in LOADS else 'other-%s' % mn)
                lo[(m.group(1), kind)] += 1
    return hi, lo

def report(label, items):
    hi, lo = shape(items)
    print('--- %s' % label)
    words = 0
    for sym in sorted(hi):
        parts = []
        for (s, k), n in sorted(lo.items()):
            if s != sym: continue
            parts.append('%d x %s' % (n, k))
            words += n * (3 if '3w' in k else 2)
        print('  %-12s HI %2d   %s' % (sym, hi[sym], '  '.join(parts) or '(no LO)'))
    return hi, lo

if __name__ == '__main__':
    src, func = sys.argv[1], sys.argv[2]
    report('candidate ' + src, items_from_object(src, func))
    lst = '/home/case/projects/azure/asm/nonmatchings/ovl_dng_lo16/%s.s' % func
    if os.path.exists(lst):
        report('TARGET ' + lst, items_from_listing(lst, func))
