#!/usr/bin/env python3
"""parksplice.py FUNC OUT.c -- write the CURRENT unit with FUNC's park spliced in.

parkresidue.py does this into a temp directory and throws it away, which is
right for a ranking sweep and wrong for everything else.  Two jobs need the
spliced unit to PERSIST:

  * `permimport.py --source` wants a file that defines the function and
    compiles, and for a parked function that is exactly this;
  * an agent picking up a park wants to start from the measured body rather
    than re-deriving the splice and the declaration block by hand.

Both were being done by copy-paste, and a splice done by hand is where the
declarations get dropped -- that is how 19 of 34 parks stopped compiling.

    python3 tools/decomp/parksplice.py func_800C5FA8 /tmp/x/ovl_dungeon.c
    python3 tools/decomp/aligndiff.py /tmp/x/ovl_dungeon.c func_800C5FA8

KEEP THE BASENAME `ovl_dungeon.c`.  ovlverify.py picks which container ELF to
resolve against from the source file's BASENAME; anything else silently falls
back to build/town.bin.elf.  This script refuses another name rather than let
that happen quietly.
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import parkresidue as pr


def _norm(t):
    return re.sub(r"\s+", "", t)


def _strip_comments(t):
    """The unit text with comments blanked, for matching declarations in.

    EVERY REGEX IN `drop_known' SEARCHES THE UNIT FOR A DECLARATION, AND A
    UNIT IS FULL OF PROSE THAT LOOKS LIKE ONE. An agent hit this on 2026-11-26:
    the "unit:" side of a PROTOTYPE warning was a line of COMMENT text, and the
    park's figures reproduced exactly, so the warning was pure noise. The same
    text in a comment can also make the `already present' test at the top drop
    a declaration the park genuinely needs -- the silent direction of the same
    bug, and the one that costs words.

    Newlines are preserved so `(?m)^' anchors and relative offsets still mean
    what they did.
    """
    out, i, n = [], 0, len(t)
    while i < n:
        if t.startswith("/*", i):
            j = t.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", t[i:j]))
            i = j
        elif t.startswith("//", i):
            j = t.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        else:
            out.append(t[i])
            i += 1
    return "".join(out)


def _sig(t):
    """A prototype's identity: return type, name and PARAMETER TYPES.

    Parameter NAMES and whitespace are dropped, because `f(s32 n)' and
    `f(s32)' are the same declaration and warning about the pair is noise --
    which is exactly what parksplice did until 2026-11-26, when an agent
    checked three reported divergences by hand and found all three spurious.
    A real width or type change still differs here, so the loud case stays
    loud.
    """
    t = t.strip().rstrip(";")
    i, j = t.find("("), t.rfind(")")
    if i < 0 or j <= i:
        return _norm(t)
    params = []
    for raw in t[i + 1:j].split(","):
        toks = re.sub(r"\*", " * ", raw).split()
        # A BARE TRAILING IDENTIFIER IS A PARAMETER NAME -- but only when a
        # type precedes it, so `s32' and `void' keep their single token and a
        # `u8 **' keeps both stars.
        if len(toks) > 1 and re.fullmatch(r"[A-Za-z_]\w*", toks[-1]):
            toks = toks[:-1]
        params.append("".join(toks))
    return _norm(t[:i]) + "(" + ",".join(params) + ")"


def decl_units(text):
    """Whole declarations: a typedef spans lines and must not be split.

    The first version of this filter worked per LINE, and a typedef's field
    lines (`u16 unk_64;') occur verbatim in other structs -- so it deleted
    them out of the park's own typedef and left `typedef struct X' followed
    by `}', a syntax error at the splice point. Brace depth is what separates
    one declaration from the next.
    """
    out, cur, depth = [], [], 0
    for line in (text or "").split("\n"):
        cur.append(line)
        depth += line.count("{") - line.count("}")
        if depth <= 0 and line.strip().endswith(";"):
            out.append("\n".join(cur))
            cur, depth = [], 0
    if cur:
        out.append("\n".join(cur))
    return out


def _decl_symbol(t):
    """The symbol a one-line declaration declares, or None.

    `s32 f(s32, s16);' -> `f'; `extern u8 D_x[];' -> `D_x'. Used only to
    locate the UNIT's copy of a declaration so its POSITION can be compared
    against the splice point -- see `drop_known'.
    """
    t = t.strip().rstrip(";").strip()
    if "{" in t:
        return None
    paren = t.find("(")
    if paren >= 0:
        head = t[:paren]
        ids = re.findall(r"[A-Za-z_]\w*", head)
        return ids[-1] if ids else None
    t = re.sub(r"\[[^\]]*\]", "", t)
    ids = re.findall(r"[A-Za-z_]\w*", t)
    return ids[-1] if ids else None


def drop_known(decls, unit, func="", quiet=False):
    """Drop any park declaration the UNIT already carries, and say which.

    A declaration the unit already has is by definition not needed, so
    dropping it is safe in every case and silent when there is nothing to
    drop. Without this, a sibling landing that adds a typedef to the unit
    makes the park stop compiling -- `redefinition of struct Unk...' -- and
    the park looks stale when it is fine.

    SHARED, because it was a closure here and `parkresidue.py' did not have
    it: a measured ranking of 40 parks skipped FOUR of them for exactly that
    redefinition, and `parksplice' spliced the same parks cleanly.
    """
    # SEE _strip_comments: every match below is against code, never prose.
    unit = _strip_comments(unit)
    unit_norm = _norm(unit)
    # WHERE THE PARK BODY GOES. A declaration the unit carries BELOW this
    # point does not serve the spliced body at all, so dropping the park's
    # copy as "already present" leaves the body's calls undeclared. See the
    # `late' branch below.
    _sp = (re.search(r"INCLUDE_ASM\s*\([^)]*?\b%s\b[^)]*?\)" % re.escape(func),
                     unit) if func else None)
    splice_idx = _sp.start() if _sp else -1
    # MATCHING BY EXACT TEXT WAS NOT ENOUGH. A unit that has since REFINED a
    # typedef the park also declares -- renamed a field, resized a pad -- no
    # longer contains the park's spelling, so the park's copy survived and the
    # splice died on `redefinition of struct Unk...'. Measured 2026-11-25: SIX
    # of ovl_dng_lo16's nineteen parks could not be measured at all for this
    # reason, which is invisible in any park inventory because the figures were
    # recorded when the park still compiled.
    #
    # So a struct/union/enum declaration is now matched BY TAG. If the unit
    # defines that tag, the unit's definition is the current truth and the
    # park's copy goes, whether or not the two agree. They cannot both be
    # present, and keeping the park's is not an option that compiles.
    tags = set(re.findall(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{",
                          unit))
    kept, dropped, refined, protos, tagdiff, late = [], [], [], [], [], []
    for decl in decl_units(decls):
        t = decl.strip()
        if t and len(_norm(t)) > 8 and _norm(t) in unit_norm:
            # DROPPING IT IS ONLY SAFE IF THE UNIT'S COPY PRECEDES THE SPLICE
            # POINT. `csrc/ovl_dng_s03.c' declares `func_800BCB04' at line 58,
            # BELOW the stub at line 11 -- correct for the unit's own call at
            # line 121, useless to a park body spliced in at 11. Dropping the
            # park's copy made the body's two call sites implicit `int f()',
            # which cost 2 WORDS and 3 ROWS and read as the park being stale.
            # It took a day to find, and the same class had already bitten
            # `ovl_dng_lo16'. A duplicate compatible PROTOTYPE or EXTERN is
            # legal C, so the fix is to keep the park's copy; a struct/union/
            # enum DEFINITION cannot be duplicated, so `_decl_symbol' returns
            # None for those and they still drop.
            sym = _decl_symbol(t)
            if sym and splice_idx >= 0:
                um = re.search(r"(?m)^[^;{\n]*\b%s\b[^;{\n]*;" % re.escape(sym),
                               unit)
                if um and um.start() > splice_idx:
                    late.append("%s (the unit declares it BELOW the splice "
                                "point)" % sym)
                    kept.append(decl)
                    continue
            dropped.append(t.split("\n")[0])
            continue
        # SAME RULE FOR A DATA SYMBOL. A park's `extern s32 D_800E3D6C;'
        # against the unit's `extern u32 D_800E3D6C;' is `conflicting types',
        # which names the symbol but not which side to believe. The unit is
        # the current truth, so the park's declaration goes.
        m = re.match(r"extern\s+[^;{]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;",
                     t)
        if m and re.search(r"(?m)^\s*extern\b[^;{\n]*\b%s\b\s*(?:\[[^\]]*\])?\s*;"
                           % re.escape(m.group(1)), unit):
            refined.append("%s (the unit declares it with a different type; "
                           "using the unit's)" % m.group(1))
            dropped.append(t.split("\n")[0])
            continue
        # AND THE THIRD KIND: A FUNCTION PROTOTYPE. The unit's own block
        # declares the unit's stubs and callees, and a park that declares one
        # of them differently is `conflicting types' -- which blocked
        # func_lo16_800165B8 entirely. Dropping the park's copy is again the
        # only option that compiles, BUT unlike a typedef this can change
        # CODEGEN at the call: a parameter's width decides promotion. So this
        # one is reported LOUDLY and separately, because the park's recorded
        # figures were measured against ITS prototype and may not reproduce.
        # NOT A PROTOTYPE IF THE IDENTIFIER IS BEHIND A `(*' -- that is a
        # function POINTER, and the pattern below reads its RETURN TYPE as the
        # function's name. On
        #
        #     extern void (*D_80029514[])(void);
        #     extern void (*D_800294D0[])(void *);
        #
        # it captured `void', looked `void' up in the unit, matched an
        # unrelated declaration, concluded "the unit declares this prototype
        # differently" and DROPPED the park's real declaration as park rot --
        # after which the splice died on `D_80029514 undeclared'. Any park whose
        # DECLARATIONS block holds one of these was de-declared whenever the
        # unit had any other such extern.
        #
        # Found 2026-11-26 by an agent that proved, by stashing its own edit,
        # that func_lo20_80027A20's park had ALREADY been unmeasurable before it
        # started -- a recorded 44/44/0 unreachable from the repo. Note that the
        # comment below already lists that park as one this code FIXED: that fix
        # addressed a different cause, so a tool comment claiming a park is
        # fixed is not evidence the park measures.
        #
        # Skipping is the conservative direction: it leaves the park's own
        # declaration in place rather than silently dropping one, so a genuine
        # conflict still surfaces loudly instead of being swallowed. A prototype
        # that takes a function-pointer PARAMETER is skipped too, and that is
        # the right trade -- not dropping something is always recoverable.
        m = (None if re.search(r"\(\s*\*", t) else
             re.match(r"(?:[A-Za-z_][\w \*]*?)\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*;",
                      t))
        if m:
            fn = m.group(1)
            um = re.search(r"(?m)^\s*[A-Za-z_][\w \*]*?\b%s\s*\(([^;{]*)\)\s*;"
                           % re.escape(fn), unit)
            # OR THE UNIT DEFINES IT, which is the case this missed entirely.
            # A sibling landing turns a stub into a DEFINITION, and a
            # definition's head does not end in `;', so the declaration
            # pattern above never matched it -- the park's prototype survived
            # and the splice died on `conflicting types'. THREE PARKS COULD NOT
            # BE MEASURED AT ALL for this reason (func_b29_80172FC0,
            # func_lo20_80026EC0, func_lo20_80027A20), which no park inventory
            # showed because their recorded figures were taken when the sibling
            # was still asm.
            #
            # The definition is the strongest possible statement of the truth,
            # so the park's prototype goes -- and loudly, because a parameter's
            # width changes promotion at the call.
            if not um:
                # ONLY IF THE DEFINITION PRECEDES THE SPLICE POINT. A
                # definition LATER in the file does not declare the function
                # for a body spliced above it, so the park's forward prototype
                # is required and dropping it costs words.
                #
                # My first version of this ignored position and regressed a
                # park from 401 words / 1 row to 399 / 5 -- the exact
                # missing-prototype signature, because the dropped prototype
                # was `func_lo16_80019684(s16, s16, s16)' and without it the
                # argument's sll/sra sign-extension disappears. Caught by
                # re-measuring a park I had a known figure for, which is the
                # only reason I found it: the splice still compiled.
                dm = re.search(
                    r"(?m)^\s*[A-Za-z_][\w \*]*?\b%s\s*\(([^;{]*)\)\s*\{"
                    % re.escape(fn), unit)
                # `stub' lives in main(), not here -- find the splice
                # point from the unit text instead (my first attempt raised
                # NameError, which at least failed loudly).
                m_stub = re.search(r"INCLUDE_ASM\([^)]*\b%s\)"
                                   % re.escape(func), unit)
                at = m_stub.start() if m_stub else len(unit)
                if dm and dm.start() < at:
                    um = dm
                elif dm:
                    # THE DEFINITION IS BELOW THE SPLICE POINT, so the park
                    # needs a forward prototype -- and the park's own may
                    # DISAGREE with that definition, which is `conflicting
                    # types' whether we keep it or drop it. Neither is right:
                    # REPLACE it with one synthesised from the definition's
                    # own head, which is the truth by construction.
                    #
                    # The two cases really do need different handling, and
                    # trying to serve both with one rule cost me three
                    # attempts: dropping fixed b29 and regressed lo16 by two
                    # words, keeping fixed lo16 and broke b29 again.
                    proto = " ".join(dm.group(0).split())
                    proto = proto[:proto.rfind(")") + 1] + ";"
                    kept.append(proto)
                    tagdiff_note = ("%s (the unit DEFINES it below this "
                                    "splice; using a prototype synthesised "
                                    "from that definition)" % fn)
                    refined.append(tagdiff_note)
                    dropped.append(t.split("\n")[0])
                    continue
            if um:
                # COMPARE BEFORE WARNING. This appended unconditionally, so
                # the "N PROTOTYPE(S) THE UNIT DECLARES DIFFERENTLY ... THIS
                # PARK'S RECORDED FIGURES MAY NOT REPRODUCE" banner fired
                # whenever the unit declared the function AT ALL -- identical
                # text included. An agent chased three of them by hand on
                # 2026-11-26, found every one spurious, and the figures
                # reproduced. A warning that cries wolf is worse than none,
                # because the next agent stops reading it.
                #
                # The park's prototype is still dropped either way, which is
                # what has to happen for the splice to compile; only the
                # banner is conditional now.
                if _sig(t) != _sig(um.group(0)):
                    protos.append((fn, " ".join(t.split()),
                                   " ".join(um.group(0).split())))
                dropped.append(t.split("\n")[0])
                continue
        m = re.search(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{", t)
        if m and m.group(1) in tags:
            # DROPPING IS STILL THE ONLY OPTION THAT COMPILES -- the two
            # definitions cannot both be present. But whether that is HARMLESS
            # or changes the park's figures depends on whether they AGREE, and
            # reporting both cases the same way hid a real fault: a park whose
            # own fact was about a field it had refined to `s8' got spliced
            # against the unit's `u8', and the extra aligned row that produced
            # was recorded as the park's own residue. Its real baseline was
            # 264/3, not 264/4 -- one of its four rows was never that body's
            # fault, and the park had been worked against the wrong number.
            #
            # A field width decides promotion and sign-extension, so a
            # DIFFERING definition deserves the same loud treatment a
            # prototype gets. An identical one is genuinely nothing.
            tag = m.group(1)
            um = re.search(r"\b(?:struct|union|enum)\s+%s\s*\{[^}]*\}"
                           % re.escape(tag), unit)
            if um and _norm(um.group(0)) == _norm(m.group(0) + t[m.end():].split("}")[0] + "}"):
                dropped.append(t.split("\n")[0])
                continue
            tagdiff.append((tag,
                            " ".join(t.split())[:160],
                            " ".join(um.group(0).split())[:160] if um else "?"))
            dropped.append(t.split("\n")[0])
            continue
        kept.append(decl)
    if protos and not quiet:
        print("%s: %d PROTOTYPE(S) THE UNIT DECLARES DIFFERENTLY -- dropped the "
              "park's, kept the unit's. A parameter's width changes promotion "
              "at the call, so THIS PARK'S RECORDED FIGURES MAY NOT REPRODUCE:"
              % (func, len(protos)))
        for fn, parkv, unitv in protos:
            print("    %s\n      park: %s\n      unit: %s" % (fn, parkv, unitv))
    if tagdiff and not quiet:
        print("%s: %d TYPEDEF(S) THE UNIT DEFINES DIFFERENTLY -- dropped the "
              "park's, kept the unit's. A FIELD'S WIDTH CHANGES PROMOTION AND "
              "SIGN-EXTENSION, so THIS PARK'S RECORDED FIGURES MAY NOT "
              "REPRODUCE -- re-measure the baseline before trusting its table:"
              % (func, len(tagdiff)))
        for tag, parkv, unitv in tagdiff:
            print("    %s\n      park: %s\n      unit: %s" % (tag, parkv, unitv))
    if refined and not quiet:
        print("%s: %d park typedef(s) the unit has REDEFINED since: %s"
              % (func, len(refined), "; ".join(refined[:4])))
    if late and not quiet:
        print("%s: KEPT %d park declaration(s) the unit has only BELOW the "
              "splice point -- dropping them would have left the spliced "
              "body's calls undeclared (implicit `int'), which is a silent "
              "WORD-COUNT fault, not a compile error: %s"
              % (func, len(late), "; ".join(late[:4])))
    if dropped and not quiet:
        print("%s: dropped %d declaration(s) the unit already has "
              "(park rot from a sibling landing): %s"
              % (func, len(dropped),
                 "; ".join(d[:48] for d in dropped[:4])
                 + (" ..." if len(dropped) > 4 else "")))
    return ("\n".join(kept) if dropped else decls), dropped


def header_closes_early(park):
    """Line of the nested `/*' that ends the park's header comment early.

    A park file is one big `/* ... */' prose header followed by the body, and
    an author who writes a C example containing a comment -- or any literal
    `/*' in the prose -- closes the header AT THAT POINT, because C comments do
    not nest.  Every line of prose after it is then handed to cc1 as CODE, and
    cc1 reports whatever that prose happens to look like: on 2026-12-01 it was
    `unterminated character constant' on a line of English, at a line number
    inside the header.

    That diagnostic is unrecognisable, and this tool used to answer it with
    "the park needs its DECLARATIONS block repaired", which names a part of the
    file that is BLAMELESS.  The agent that hit it had to find the real cause
    by bisecting its own header.  So check for the nested opener and say so.

    Returns the 1-based line number of the offending `/*', or None.
    """
    try:
        text = open(park, encoding="utf-8", errors="replace").read()
    except OSError:
        return None
    start = text.find("/*")
    if start < 0:
        return None
    close = text.find("*/", start + 2)
    if close < 0:
        return None
    inner = text.find("/*", start + 2)
    if inner < 0 or inner > close:
        return None
    return text.count("\n", 0, inner) + 1


def main():
    if len([a for a in sys.argv[1:] if not a.startswith("--")]) != 2:
        print(__doc__)
        return 2
    func, out = sys.argv[1], sys.argv[2]
    alt = "--alt" in sys.argv
    want = os.path.basename(pr.unit_of(func)[0] or "ovl_dungeon.c")
    if os.path.basename(out) != want:
        print("%s: the output basename must be %s (ovlverify picks "
              "the container ELF from it); got %r"
              % (out, want, os.path.basename(out)))
        return 2
    # SEARCH BOTH PARK DIRECTORIES. This hardcoded `docs/dungeon-parks/' --
    # the OLD block's directory -- so it could not find any of the twelve
    # carved parks in `docs/dng-parks/' and reported "no park at ..." for every
    # one of them. parkresidue.py already resolves both through PARK_DIRS;
    # reuse it rather than keep a second copy of the path. Third tool today
    # still wired to the pre-carve layout, after permimport's name pattern and
    # dngcallee's unit glob.
    park = None
    for d in pr.PARK_DIRS:
        cand = os.path.join(pr.PROJ, d, "%s.c" % func)
        if os.path.exists(cand):
            park = cand
            break
    if park is None:
        print("%s: no park in %s"
              % (func, " or ".join(pr.PARK_DIRS)))
        return 1
    body = pr.body_of(park, func)
    if body is None:
        print("%s: no definition line in the park" % func)
        return 1
    unit = open(pr.unit_of(func)[0], encoding="utf-8").read()
    stub = 'INCLUDE_ASM("asm/nonmatchings/%s", %s);' % (pr.unit_of(func)[1], func)
    if unit.count(stub) != 1:
        print("%s: not a stub in the unit (landed already?)" % func)
        return 1
    decls = pr.decls_of(park) + pr.preamble_of(park, func)

    # DROP ANY DECLARATION THE UNIT ALREADY HAS.
    #
    # A park's DECLARATIONS block is written against the AGENT's copy of the
    # unit. Every body that agent landed alongside the park then goes into
    # `csrc/', bringing its own typedefs and prototypes with it -- so the
    # park's copy becomes a REDEFINITION and the park stops splicing. This has
    # now happened three times, and the third was entirely predictable: the
    # park and the landed bodies came from the SAME agent in the SAME batch, so
    # the duplicate was created by integrating that agent's work.
    #
    # `dngland' already filters this way for the landing direction
    # (dngclone.reconcile_decls against the unit text); parksplice did not
    # filter at all. A declaration the unit already carries is by definition
    # not needed, so dropping it is safe in every case and silent when there is
    # nothing to drop.
    decls, _dropped = drop_known(decls, unit, func)

    # AND THE REVERSE DIRECTION, for a MULTI-BODY park. A park that joins
    # fragments carries several DEFINITIONS, and the unit's own preamble may
    # declare one of them with a different signature -- which is
    # `conflicting types' with nothing in the PARK to drop. Two parks in
    # ovl_dng_lo20 could not be measured at all for this
    # (func_lo20_80026EC0, func_lo20_80027A20), which no inventory showed
    # because their figures were recorded before the sibling landed.
    #
    # The park's definition is what we are measuring, so the unit's prototype
    # for that same function is what gives way -- IN THE SPLICED COPY ONLY,
    # never in csrc/. A prototype the definition follows is redundant; one it
    # contradicts cannot both be present.
    extra_defs = re.findall(
        r"(?m)^[A-Za-z_][\w \*]*?\b(%s_[0-9A-Fa-f]{8})\s*\([^;{]*\)\s*\{"
        % re.escape("func_" + pr.unit_of(func)[1].replace("ovl_dng_", "")),
        re.sub(r"(?s)/\*.*?\*/", "", body))
                # THE PARK'S BODIES WITH COMMENTS STRIPPED. Two mistakes here,
                # both mine, an hour apart:
                #
                # 1. My first attempt searched `decls' and found nothing,
                #    because a multi-body park's extra DEFINITIONS live in the
                #    body section.
                # 2. Searching `body' RAW then matched code quoted inside the
                #    park's header comment -- and park headers quote a lot of
                #    code. On func_b57_80170A4C a commented-out
                #    `void func_b57_801755A0(...)' matched, so this stripped
                #    the UNIT's real prototype for a landed body, and the
                #    whole park stopped splicing with an error inside that
                #    other function. Exactly the comment-vs-code confusion I
                #    had just fixed in onefunc.py, repeated in code written
                #    the same hour.
    shadowed = []
    for fn in sorted(set(extra_defs)) :
        if fn == func:
            continue
        pat = re.compile(r"(?m)^[A-Za-z_][\w \*]*?\b%s\s*\([^;{]*\)\s*;[ \t]*\n"
                         % re.escape(fn))
        hit = False
        if pat.search(unit):
            unit = pat.sub("", unit, count=1)
            hit = True
        # AND ITS STUB. A function the park DEFINES must not also be an
        # INCLUDE_ASM in the unit, or the assembler reports `symbol is already
        # defined' from include/labels.inc -- which names the symbol but not
        # the fact that two files are providing it.
        es = 'INCLUDE_ASM("asm/nonmatchings/%s", %s);\n' % (
            pr.unit_of(func)[1], fn)
        if es in unit:
            unit = unit.replace(es, "", 1)
            hit = True
        if hit:
            shadowed.append(fn)
    if shadowed:
        print("%s: dropped the UNIT's prototype for %d function(s) this "
              "multi-body park DEFINES, in the spliced copy only: %s"
              % (func, len(shadowed), ", ".join(shadowed)))

    # THE SYNTHESISED SELF-PROTOTYPE IS A MEASUREMENT AID THAT CAN BREAK A
    # LANDED FUNCTION, SO SAY SO BEFORE ANYONE MERGES THIS FILE.
    #
    # pr.splices() appends the park's own signature as a forward declaration
    # (`decls + sig + ";"'), which is right for MEASURING: without it, a call
    # hundreds of lines above the body draws "type mismatch with previous
    # implicit declaration" and the park will not compile at all.
    #
    # But a caller that currently reaches this function through an implicit
    # `int f()' is relying on DEFAULT ARGUMENT PROMOTIONS, and a real
    # prototype changes them. On 2026-11-22, splicing func_800ADE74 -- whose
    # signature takes `u16 d, u16 e' -- made its only in-unit caller,
    # the LANDED func_800ADDA0, go from 53/53 and 0 differing to 52 candidate
    # words and 50 DIFFERING: its s16 arguments are SIGN-extended through the
    # implicit declaration, which is what the target has, and ZERO-extended
    # through the u16 prototype. func_800ADE74 itself measures identically
    # either way.
    #
    # So the file this tool writes is correct to MEASURE and wrong to MERGE,
    # which is the most dangerous shape a tool output can have. Warn whenever
    # the unit calls the function above the splice point and does not already
    # declare it -- exactly the case where adding the prototype changes a
    # caller.
    _stub_at = unit.find(stub)
    _above = unit[:_stub_at] if _stub_at > 0 else ""
    _calls_above = len(re.findall(r"\b%s\s*\(" % re.escape(func), _above))
    _declared = re.search(r"^[A-Za-z_][^\n;]*\b%s\s*\([^;]*;" % re.escape(func),
                          _above, re.M) is not None
    if _calls_above and not _declared:
        print("%s: *** %d call site(s) above the body reach this function "
              "through an IMPLICIT declaration, and this splice adds a real "
              "prototype." % (func, _calls_above))
        print("%s: *** That changes their DEFAULT ARGUMENT PROMOTIONS. Measure "
              "those callers with ovlverify before you merge, and omit the "
              "synthesised `%s(...);' line if any of them moves." % (func, func))
        print("%s: *** It cost func_800ADDA0 50 differing rows on 2026-11-22; "
              "the park is correct to MEASURE and wrong to MERGE." % func)
    # SAME placement and prototype-adoption logic as parkresidue.measure, and
    # it has to stay the same: this file is what an agent picks up and what
    # permimport --source compiles, so a splice that differs from the one the
    # ranking measured hands them a different function to work on.
    cands = list(pr.splices(unit, stub, body, decls))
    if alt:
        cands = cands[-1:]
    d = os.path.dirname(os.path.abspath(out))
    if d:
        os.makedirs(d, exist_ok=True)

    # TRY EACH PLACEMENT AND KEEP THE ONE THAT COMPILES, rather than writing
    # the first and leaving the caller to discover it does not. On 2026-11-16
    # an agent was handed the default placement for a park whose typedefs
    # build on UnkDungeonSPXY -- declared ~900 lines below the top block -- and
    # had to work out for itself that `--alt` was the one that worked.
    # The measurement is worth having anyway: it hands the caller a verified
    # starting residue instead of a file and a promise.
    env = dict(os.environ)
    env.setdefault("AZURE_SCRATCH", os.path.join(d or ".", "sp"))
    os.makedirs(env["AZURE_SCRATCH"], exist_ok=True)
    last = None
    for i, text in enumerate(cands):
        # COLLAPSE ANY RUN OF BLANK LINES THE SPLICE LEFT BEHIND. The assembly
        # left THREE newlines at the spliced body's end, so every spliced copy
        # reported exactly one clang-format replacement while the committed
        # unit and the un-spliced copy both report zero. Cosmetic in itself,
        # but it broke a check agents are told to run: "clang-format leaves
        # your copy untouched" could not be confirmed for a parksplice output,
        # so the one real replacement had nothing to stand out against.
        # Done without a regex, deliberately -- this is a C file, and the rule
        # against regexing one does not get an exception for whitespace.
        while "\n\n\n" in text:
            text = text.replace("\n\n\n", "\n\n")
        # ...and exactly ONE newline at end of file, which is a separate fault
        # from the one above: collapsing a run of three leaves two, and at EOF
        # two is still one too many.
        text = text.rstrip("\n") + "\n"
        # WHAT THIS DOES *NOT* FIX, so that a leftover replacement means
        # something: a park's own DECLARATIONS text is written through
        # unchanged, and some parks write a typedef with its members
        # unindented. clang-format then reports a replacement per member line
        # on the spliced copy. That is the park author's text, not the
        # splicer's, so the tool does not rewrite it -- which means
        # "clang-format reports 0 on my spliced copy" is the right check for
        # the splice itself, while a small non-zero count localised inside the
        # park's declaration block is expected and harmless. Check the count
        # against the committed unit AFTER landing, where it must be 0.
        open(out, "w").write(text)
        r = subprocess.run(
            [sys.executable, "tools/decomp/aligndiff.py", out, func],
            capture_output=True, text=True, env=env, cwd=pr.PROJ)
        m = re.search(r"built (\d+) words, target (\d+) words, (\d+) aligned",
                      r.stdout)
        if m:
            print("%s: spliced into %s (%d declaration line(s), placement %d "
                  "of %d) -- %s words, %s aligned differences"
                  % (func, out, len(decls.strip().split("\n")) if decls else 0,
                     i + 1, len(cands), m.group(1), m.group(3)))
            if m.group(1) != m.group(2):
                print("  NOTE: target is %s words; this body is %s."
                      % (m.group(2), m.group(1)))
            return 0
        # KEEP THE WHOLE TAIL, NOT THE LINES CONTAINING "error".
        # cc1psx's own diagnostics frequently contain neither "error" nor
        # "undeclared" -- "unterminated character constant", "parse error
        # before ...", "conflicting types for ..." -- so this filter threw
        # the message away and printed "Last error:" with nothing after it.
        # Two parks were unmeasurable for a day with no diagnosis available,
        # and the filter was why.
        raw = (r.stderr or "") + (r.stdout or "")
        tail = [l for l in raw.strip().split("\n") if l.strip()]
        # KEEP THE HEAD OF THE BLOCK TOO, NOT JUST THE TAIL. cc1 emits the
        # decisive error FIRST and then any warnings that follow it, so a unit
        # with pre-existing warnings pushes the real diagnostic out of a
        # tail-only window. This produced a WRONG DIAGNOSIS, not merely a
        # vague one: on func_b31f_8016F78C the single real error is
        # `conflicting types for D_800814A8', and the six-line tail showed
        # only `In function func_b31f_80170A54:' and
        # `In function func_b31f_80171704:' with their RotTransPers warnings.
        # I read that as "two landed bodies are broken", reverted a fix that
        # was CORRECT AND COMPLETE, and dispatched an agent to re-find it.
        # On func_s27_80024610 the window hid the error completely -- six
        # RotTransPers warnings and nothing else.
        #
        # The comment above records the previous version of this same failure,
        # where the fix was to stop filtering for the word "error". The filter
        # was not the remaining fault; the WINDOW was. ~290 such warnings exist
        # tree-wide, so any unit carrying one reproduces this.
        head = [l for l in tail[:4]]
        rest = [l for l in tail[-6:] if l not in head]
        last = "\n  ".join(head + (["  ..."] if rest and len(tail) > 10 else [])
                           + rest)[:1400] if tail else "did not compile"
    print("%s: NO placement compiles. Last error:\n  %s" % (func, last))
    nested = header_closes_early(park)
    if nested is not None:
        print("CAUSE: the park's header comment CLOSES EARLY. There is a "
              "nested `/*' at line %d, and C comments do not nest, so every "
              "line of prose after it is compiled as CODE -- which is why the "
              "diagnostic above points inside the header and reads like "
              "nonsense. Remove or respell that `/*'; the DECLARATIONS block "
              "is not the problem." % nested)
    else:
        print("The park needs its DECLARATIONS block repaired before it can "
              "be measured; see docs/dungeon-parks/README.md.")
    return 1



if __name__ == "__main__":
    sys.exit(main())
