import sys, os, re, subprocess, difflib
sys.path.insert(0, '/home/case/projects/azure/tools/decomp')
import asmlib, ovlverify
# THIS TOOL TAKES EXACTLY ONE FUNCTION, AND USED TO IGNORE THE REST IN SILENCE.
# `ovlverify.py' accepts several names, so an agent that has learned its habits
# writes `aligndiff.py copy.c funcA funcB' and gets a measurement of funcA with
# funcB discarded.  agent-h113 lost a sweep of EIGHT spellings that way in
# batch 27: every one read 0, because every one measured the other body in the
# file -- and "all of these are free" is the direction that looks like success.
# That is a distinct way a measurement lies from the four already recorded: the
# tool measured a DIFFERENT FUNCTION than the one you changed.  Refuse instead.
_names = [a for a in sys.argv[3:] if not a.startswith("-")]
if _names:
    sys.exit("aligndiff takes ONE function name; %d extra given (%s).\n"
             "Run it once per function -- unlike ovlverify, it cannot take a list."
             % (len(_names), ", ".join(_names)))
src, func = sys.argv[1], sys.argv[2]

# SAME GUARD AS ovlverify.py's, AND FOR THE SAME REASON. If FUNC is still an
# INCLUDE_ASM in SRC, the stub's own assembly defines the symbol in the object
# and this tool compares the target against ITSELF -- "0 aligned differences",
# which is the exact shape of a landing with no warning attached.
#
# ovlverify.py grew this guard on 2026-11-04 after it reported a false landing
# for nine consecutive spellings. aligndiff did not, and on 2026-11-16 an agent
# running a parallel batch reused a measurement directory whose copy had been
# re-spliced for a DIFFERENT function; this printed
# "109 built / 109 target, 0 aligned differences" for a function that was back
# to being a stub. Re-splice before every measurement -- and now the tool says
# so rather than leaving it to discipline.
if '--allow-stub' not in sys.argv:
    # ASK cfuncs, WHICH STRIPS COMMENTS FIRST. This used to re.search the raw
    # text for the macro, so a park header or a body comment QUOTING
    # `INCLUDE_ASM("...", func_x)' would match and the tool would refuse to
    # measure a body that is really spliced in. The same raw-text mistake, as
    # `grep -c INCLUDE_ASM', once reported one stub for a unit with none.
    try:
        import cfuncs as _cf
        _still_stub = func in _cf.stubs(src)
    except OSError:
        _still_stub = False
    if _still_stub:
        print("%s: STILL AN INCLUDE_ASM STUB in %s -- refusing to measure the "
              "stub against itself (it would report 0 aligned differences). "
              "Re-splice the body first, or pass --allow-stub." % (func, src))
        sys.exit(1)

words, relocs = asmlib.build(src, gasG=0, cflags=('-G0',))
o = os.path.join(asmlib.procdir(), os.path.splitext(os.path.basename(src))[0] + ".o")
syms = {}
for ln in subprocess.run(["mips64-linux-gnu-nm","-n",o],capture_output=True,text=True).stdout.split("\n"):
    m = re.match(r"([0-9a-f]+) [Tt] (\S+)", ln)
    if m: syms[m.group(2)] = int(m.group(1),16)
start = syms[func]
ends = sorted(v for v in syms.values() if v > start)
end = ends[0] if ends else 1 << 30
got = [(a,w,t) for (a,w,t) in words if start <= a < end]
tgt = ovlverify.target(func)
RELOC = ovlverify.RELOC
def key(w, rel):
    op = w >> 26
    if op in (2, 3):
        return (op,)
    if op == 0:
        return (0, w & 0x7FF, (w >> 6) & 0x1F)
    if op in (0x10, 0x11, 0x12, 0x13):
        return (op, w & 0x3FFFFFF)
    imm = w & 0xFFFF
    if rel or op in (1, 4, 5, 6, 7):
        imm = None
    return (op, imm)

grel = set(relocs)
G = [key(w, (a in grel) or bool(RELOC.search(t))) for (a,w,t) in got]
def trel(t):
    if re.search(r'%(?:hi|lo)\(D_1F8[0-9A-F]{5}\)', t):
        return False          # splat pseudo-symbol for a computed scratchpad address
    return bool(RELOC.search(t))
T = [key(w, trel(t)) for (w,t) in tgt]
# The target's own first address, read out of its listing.  This used to be a
# hardcoded 0x800AC4C4, so every run printed addresses for the wrong function.
TBASE = 0
_lst = ovlverify.listing(func)
if _lst:
    _seen = False
    for _ln in open(_lst):
        if _ln.startswith("glabel "):
            _seen = _ln.split()[1].strip() == func
            continue
        if _seen:
            _m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8})', _ln)
            if _m:
                TBASE = int(_m.group(1), 16)
                break

sm = difflib.SequenceMatcher(None, G, T, autojunk=False)
out=[]
def wordeq(gi,tj):
    gw, gt = got[gi][1], got[gi][2]
    tw, tt = tgt[tj][0], tgt[tj][1]
    rel = (got[gi][0] in grel) or bool(RELOC.search(gt)) or bool(RELOC.search(tt))
    if re.search(r'%(?:hi|lo)\(D_1F8[0-9A-F]{5}\)', tt):
        rel = False
    if rel:
        op = gw>>26
        if op in (2,3): return (tw>>26) in (2,3)
        return (gw & 0xFFFF0000) == (tw & 0xFFFF0000)
    return gw == tw
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        for k in range(i2-i1):
            gi, tj = i1+k, j1+k
            out.append(('=' if wordeq(gi,tj) else 'R', gi, tj))
    elif tag=='replace':
        for k in range(max(i2-i1,j2-j1)):
            gi = i1+k if i1+k<i2 else None
            tj = j1+k if j1+k<j2 else None
            # A raw constant address in the candidate has NO relocation, so
            # key() keeps its immediate, while the listing's %hi(D_...) side
            # drops it -- the keys differ and difflib calls it a 'replace'
            # even though the two WORDS are identical.  That false class cost
            # an agent most of a budget on 2026-11-15 (six of its twenty-five
            # reported differences were matching code), so check the bytes
            # before reporting a replace.
            tag2 = 'X'
            if gi is not None and tj is not None and wordeq(gi, tj):
                tag2 = '='
            out.append((tag2, gi, tj))
    elif tag=='delete':
        for gi in range(i1,i2): out.append(('+', gi, None))
    elif tag=='insert':
        for tj in range(j1,j2): out.append(('-', None, tj))
nd = sum(1 for r in out if r[0]!='=')
print("built %d words, target %d words, %d aligned differences" % (len(got), len(tgt), nd))

# `--strict' -- THE POSITIONWISE COUNT, word N against word N, no realignment.
#
# THERE ARE THREE CONVENTIONS IN THIS PROJECT AND THEY DISAGREE BY A LOT. On one
# intermediate body of func_s41_800257D0 on 2026-11-30 they read 13 (aligned),
# 23 (ovlverify, masked) and 29 (positionwise). An agent reasonably called the
# largest "the honest figure" and wrote its own counter. All three are correct
# about different questions:
#
#   aligned (default)  INDEPENDENT faults. difflib realigns first, so a
#                      one-instruction SHIFT inside a run with equal
#                      (opcode, immediate) keys is reported as one `+' and one
#                      `-' rather than as every word in the run differing.
#                      This is what you want when RANKING a park or deciding
#                      what to change next -- see the --breakdown note on
#                      derivative branch rows, same idea.
#   ovlverify          word N vs word N, but it MASKS every relocated word, so
#                      a wrong `jal' target or a wrong %lo symbol is invisible.
#                      `seqcheck.py' is the other half of that check.
#   --strict (this)    word N vs word N with only the relocation-aware
#                      comparison aligndiff already does -- the high half of a
#                      %hi/%lo pair, the opcode class of a j/jal. Counts the
#                      CASCADE, so a single missing word early in the body
#                      inflates it, which is exactly why it is not the default.
#
# WHAT IS NOT IN DOUBT, and it is the property the landing gate rests on:
# **0 aligned differences implies 0 positionwise differences.** Zero requires
# every row tagged `=', which requires `wordeq' on every pair and no insert or
# delete, so with equal lengths the alignment is the identity. A landing can
# never be hidden by the realignment. Verified on every landed body, which is
# also container-verified byte-identical.
#
# MEASURED ON 2026-11-30, AND THE DIRECTION IS THE OPPOSITE OF "aligndiff
# UNDERSTATES". Two parks, same build:
#
#   func_s65_8002458C   873/873 words, WORD-EXACT   aligned  11   strict  12
#   func_s05_8002401C   825 of 842 words, 17 short  aligned 363   strict 670
#
# On a word-exact body the two agree within one row -- the default is honest and
# `--strict' tells you nothing new. On a body with a length gap the positionwise
# count is almost entirely CASCADE: 307 of s05's 670 rows exist only because
# every word after the first missing one is compared against its neighbour.
# So the larger number is not the more honest one, and ranking a queue on it
# would put length-fault parks last when they are usually the cheapest -- which
# is exactly backwards. func_s70_80024C14 read 101 aligned rows while five words
# short and 18 the moment it was word-exact; its positionwise count would have
# read far worse and been no more informative.
#
# RANK WITH THE DEFAULT. Reach for `--strict' as a DIAGNOSTIC: a large gap
# between the two means one early positional fault rather than many independent
# ones, which tells you to go find the missing word instead of chasing rows.
if '--strict' in sys.argv:
    n = min(len(got), len(tgt))
    bad = [i for i in range(n) if not wordeq(i, i)]
    extra = abs(len(got) - len(tgt))
    print("strict: %d positionwise differences over %d compared words%s"
          % (len(bad), n,
             (" (+%d unmatched, lengths differ)" % extra) if extra else ""))
    if nd == 0 and bad:
        print("strict: *** 0 aligned but %d positionwise -- REPORT THIS, it "
              "would break the landing gate's premise ***" % len(bad))

# `--breakdown' (OPT-IN -- the default output is byte-for-byte what it always
# was, because agents are parsing it right now) splits that count into
# INDEPENDENT faults and BRANCH DISPLACEMENTS.
#
# WHY IT MATTERS: a branch's encoded word carries its displacement, so ONE
# moved or missing word makes every branch that spans it differ too. Those
# rows are DERIVATIVE -- they disappear when the real fault does -- but the
# headline counts them the same as a wrong register or a wrong opcode, so a
# park's row count can OVERSTATE its distance. Two parks reported as 8 and 10
# rows on 2026-11-26 were really 3 and 4.
#
# BUT THE EFFECT IS PARK-SPECIFIC, NOT SYSTEMATIC, and I overstated it when I
# first wrote this comment -- I said I had been ranking the whole queue by an
# inflated number. Then I measured six more length-fault parks and they came
# back with 0, 2, 0, 1, 1 and 1 derivative rows, so their ranking was already
# right. What the two inflated parks have in common is a missing word EARLY in
# a body with many branches spanning it; a word missing late, or a body with
# few branches, costs nothing. So this is worth checking on a park you are
# about to work, and not worth re-measuring a queue over.
#
# A row counts as a branch displacement only when both sides are present, the
# mnemonic is the same branch, and every operand BUT the target matches -- so
# a branch on the wrong register, or a branch where the target has something
# else entirely, still counts as independent.
BRANCHES = frozenset("""
b beq bne beqz bnez bgez bgtz blez bltz bgezal bltzal bc1t bc1f j
beql bnel beqzl bnezl bgezl bgtzl blezl bltzl
""".split())


def _toks(t):
    """Mnemonic and operands, with the renderings made comparable.

    The candidate side is objdump (`bnez v0,17c8 <f+0x12>') and the target
    side is the listing (`bnez $v0, .Lb43_80172020'), so the `$' and the
    trailing `<...>' have to go before the two can be compared at all.
    """
    t = re.sub(r'<[^>]*>', ' ', t).replace('$', '')
    parts = [q for q in re.split(r'[\s,]+', t.strip().lower()) if q]
    return (parts[0], parts[1:]) if parts else ('', [])


def _sym(t):
    """The symbol a relocated word names, normalised, or None.

    Both sides' disassembly carries `%hi(NAME)' / `%lo(NAME)', which is the one
    piece of a relocated word the mask throws away. Names can differ in their
    unit tag (`D_s56_8002732C' vs `D_8002732C'), so the trailing 8 hex digits
    are the identity when they exist.
    """
    m = re.search(r"%(?:hi|lo)\(([A-Za-z_]\w*)\)", t)
    if not m:
        return None
    n = m.group(1)
    h = re.search(r"([0-9A-Fa-f]{8})$", n)
    return h.group(1).upper() if h else n


if '--breakdown' in sys.argv:
    # A MASKED SYMBOL MISMATCH IS A ROW THAT READS AS *EQUAL*. For a relocated
    # word `wordeq' compares only the top 16 bits -- opcode, rs, rt -- because
    # the candidate's immediate is unresolved. So two stores of the SAME
    # register to DIFFERENT globals compare equal and vanish from the residue
    # entirely, and two stores of different registers to different globals show
    # up as a plain register row.
    #
    # An agent lost most of a session to the second form on 2026-11-26: a
    # SWAPPED PAIR of global stores read as "wrong registers", which sent a
    # park's diagnosis into allocation when the fault was instruction order.
    # Count the symbols before the registers.
    masked = []
    for tag, gi, tj in out:
        if gi is None or tj is None:
            continue
        gs, ts = _sym(got[gi][2]), _sym(tgt[tj][1])
        if gs and ts and gs != ts:
            masked.append((tag, gi, tj, gs, ts))
    if masked:
        print("SYMBOL MISMATCH on %d row(s) -- the mask hides this, so a row "
              "below may be a DIFFERENT INSTRUCTION rather than a wrong "
              "register, and a row reading `=' can still be wrong:" % len(masked))
        for tag, gi, tj, gs, ts in masked[:12]:
            print("    %s word %-4d built %-10s target %-10s%s"
                  % (tag, gi, gs, ts,
                     "   <- READ AS EQUAL" if tag == '=' else ""))
    # THE PARTITION EVERY AGENT COMPUTES BY HAND, straight off the encoded
    # words. Register-only, immediate, opcode and position rows are four
    # different problems and the split is what names the family -- it is the
    # first thing every brief asks for, and it was being done by eye.
    #
    # It also fixes a RANKING fault. On 2026-11-26 a park went from 7 rows to
    # 10 deliberately: every word, opcode, displacement and position in a
    # 492-word body became the target's, leaving a residue that is purely three
    # values holding each other's register. That body is CLOSER than it was and
    # parkresidue ranked it lower, because the headline counts rows and not
    # what kind they are.
    def _parts(w, rel):
        """(kind, fixed, regs) -- `fixed' is what is NOT a register field.

        A relocated word's immediate is unresolved until link time, so it is
        dropped from `fixed' exactly as wordeq drops it.
        """
        op = w >> 26
        if op == 0:
            return ('R', (op, w & 0x3F, (w >> 6) & 0x1F),
                    ((w >> 21) & 0x1F, (w >> 16) & 0x1F, (w >> 11) & 0x1F))
        if op in (2, 3):
            return ('J', (op,) if rel else (op, w & 0x3FFFFFF), ())
        return ('I', (op,) if rel else (op, w & 0xFFFF),
                ((w >> 21) & 0x1F, (w >> 16) & 0x1F))

    # CAVEAT, and two agents hit it: A `nop' WHERE THE TARGET HAS A REAL INSN
    # IS A POSITION FAULT HOWEVER THIS PARTITION LABELS IT. When a store moves
    # one way and a `nop' moves the other, the two streams stay the SAME LENGTH,
    # so difflib aligns them and the rows come out as `opcode' -- there is a
    # word at that index on both sides, and the classifier is right about the
    # encoding and misleading about the cause.
    #
    # On 2026-11-27 one park's recorded "3 position rows / register-only"
    # reading is what HID such a fault for several runs, and a second body's
    # "2 opcode rows" were three agents' "position rows". So: 0 position with a
    # `nop' anywhere in the differing rows means READ THE ROWS, and an opcode
    # row whose two sides are a real insn against a `nop' is a filled-versus-
    # empty delay slot, which is a scheduling question and not a spelling one.
    kinds = {'register': 0, 'immediate': 0, 'opcode': 0, 'position': 0}
    for tag, gi, tj in out:
        if tag == '=':
            continue
        if gi is None or tj is None:
            kinds['position'] += 1
            continue
        gw, tw = got[gi][1], tgt[tj][0]
        rel = ((got[gi][0] in grel) or bool(RELOC.search(got[gi][2]))
               or bool(RELOC.search(tgt[tj][1])))
        gk, gf, gr = _parts(gw, rel)
        tk, tf, tr = _parts(tw, rel)
        if gk != tk or gf[0] != tf[0]:
            kinds['opcode'] += 1
        elif gf != tf:
            kinds['immediate'] += 1
        elif gr != tr:
            kinds['register'] += 1
        else:
            kinds['immediate'] += 1      # differed only in a masked field
    print("partition: %d register-only, %d immediate/displacement, %d opcode, "
          "%d position (insert/delete)"
          % (kinds['register'], kinds['immediate'], kinds['opcode'],
             kinds['position']))
    if nd and kinds['position'] == 0 and kinds['opcode'] == 0 and len(got) == len(tgt):
        print("    NOTE: right word count, no opcode and no position rows -- "
              "this body is STRUCTURALLY COMPLETE and its whole residue is "
              "allocation. A rank by row count understates it.")
    deriv = 0
    for tag, gi, tj in out:
        if tag == '=' or gi is None or tj is None:
            continue
        gm, gops = _toks(got[gi][2])
        tm, tops = _toks(tgt[tj][1])
        if (gm == tm and gm in BRANCHES and len(gops) == len(tops)
                and gops[:-1] == tops[:-1] and gops[-1:] != tops[-1:]):
            deriv += 1
    print("of those, %d independent and %d branch displacement(s) -- a branch "
          "displacement is DERIVATIVE of a length or position fault, not a "
          "fault of its own" % (nd - deriv, deriv))
show = '-v' in sys.argv
ctx = 0
for i,(tag,gi,tj) in enumerate(out):
    if tag=='=' and not show: continue
    gt = re.sub(r'\s+',' ',got[gi][2].strip()) if gi is not None else ''
    tt = re.sub(r'\s+',' ',tgt[tj][1].strip()) if tj is not None else ''
    ta = ('%08X'%(TBASE + 4*tj)) if (tj is not None and TBASE) else '        '
    print("%s %4s %4s %s  %-40s %s" % (tag, gi if gi is not None else '', tj if tj is not None else '', ta, gt, tt))
