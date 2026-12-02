#!/usr/bin/env python3
"""onefunc.py FUNC -- build a STANDALONE one-function copy of a unit, so that
`aligndiff`/`ovlverify` cost 0.09 s a candidate instead of 25 s.

    python3 tools/decomp/onefunc.py func_800A08A0 --src /tmp/mine/ovl_dungeon.c
    -> /tmp/mine/one/ovl_dungeon.c          (then measure THAT path)

The file is the unit's own top declaration block -- everything before its
first function definition or INCLUDE_ASM -- plus the one function's
definition, and nothing else. That matters twice over:

* the declarations are the UNIT'S, not hand-written ones, which is the failure
  docs/town-sweep.md records as "AN AGENT'S STANDALONE FILE CAN DECLARE A
  SYMBOL DIFFERENTLY THAN csrc/ DOES, so its 0 differing does not transfer"
  (`func_8008FFC8`: 146 words standalone against 152 in the unit, on one
  `extern u8 x[]` that the unit declares as a struct);
* the basename stays `ovl_dungeon.c`, because `ovlverify.py` picks which
  container ELF to resolve landed callees against FROM THE BASENAME. A copy
  called anything else falls back to build/town.bin.elf and prints plausible
  nonsense. The output therefore goes in a SUBDIRECTORY, same name.

WHY THIS IS A MEASUREMENT AND NOT A SHORTCUT: 37k lines of unit compile in
~25 s, and that cost is paid per candidate. On func_800A08A0 the standalone
turned a scheduling residue from "a few spellings an hour" into a sweep of
twenty in a minute, which is what made reading the .sched dump worth doing at
all -- tools/decomp/dump.sh on the whole unit is impractical, on this file it
is instant.

THE ONE WAY IT LIES, AND THE TOOL CHECKS FOR IT
-----------------------------------------------
A callee DEFINED EARLIER in the unit with no prototype is seen by the real
compile as a declared function and by this file as an implicit `int f()`. The
difference is real -- it is worth two words on func_8009DAD8's call to
func_8009FD40 (a lost `sll 16`/`sra 16` pair before a `slti`) -- so the tool
reports every callee of this function that is NOT declared in the preamble,
splitting them into

    DEFINED EARLIER  -- the standalone MAY disagree with the unit; confirm
                        the baseline before trusting a sweep
    defined later / elsewhere -- implicit in both, so harmless

It is a "check this", not a verdict: it fires whenever the two compiles COULD
differ, and often they do not.  func_8009DAD8 calls func_8009DA70, which is
defined earlier with no prototype -- the warning fires and the standalone
still agrees with the unit at `0 differing`, because that callee's arguments
are already the promoted types and its result is unused.  It is worth two
words when it does bite (func_8009FD40, a lost `sll 16`/`sra 16` pair before
a `slti`), which is why the check exists and why confirming the baseline is
not optional.

ALWAYS CONFIRM THE BASELINE BEFORE TRUSTING A SWEEP, and re-measure the final
body against the real unit before landing it. Both were done for every
function landed through this tool: the standalone and the unit agreed on the
park's stated residue first, and on `0 differing` last.

`ovlverify` on a standalone file counts the unresolved `jal` targets of
functions that are not in it, so its masked count is NOT comparable --
compare `aligndiff`'s row count, and run `ovlverify` against the real unit.
"""
import os
import re
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.environ.get("AZURE_ROOT", os.path.dirname(os.path.dirname(HERE)))


def find_definition(text, func):
    """Return (start, end) of func's definition, or None.

    Anchors on a parameter list followed by `{`, which is what rejects the
    FORWARD DECLARATION -- the trap docs/dungeon-parks/README.md records as
    eating ~37000 lines when a park was spliced with a regex. A park's `#if 0`
    alternative body is a second definition; the LIVE one is the first.
    """
    out = []
    for m in re.finditer(r"(?m)^[A-Za-z_][^\n;]*\b" + re.escape(func) + r"\s*\(", text):
        k = m.end() - 1
        depth = 0
        while k < len(text):
            if text[k] == "(":
                depth += 1
            elif text[k] == ")":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        rest = text[k + 1:]
        stripped = rest.lstrip()
        if not stripped.startswith("{"):
            continue
        i = k + 1 + (len(rest) - len(stripped))
        depth = 0
        j = i
        while j < len(text):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        out.append((m.start(), j + 1))
    return out[0] if out else None


def preamble_end(text):
    """Index one past the unit's declaration block.

    The definition pattern must accept a CARVED name. It used to read
    `func_[0-9A-Fa-f]+`, which matches the resident `func_80174F24` and NOT
    `func_b10_80174F24` -- the tag has an underscore and a `b`/`s` that is not
    a hex digit. On a carved unit with no INCLUDE_ASM left (ovl_dng_b10 is one:
    its only "INCLUDE_ASM" text is inside a comment) neither arm matched and
    the tool exited "no function definition or INCLUDE_ASM found", so no
    standalone probe could be built for any park in the whole dng block.
    Fixed 2026-11-26.
    """
    lines = text.split("\n")
    for i, l in enumerate(lines):
        if l.startswith("INCLUDE_ASM("):
            return i
        if i > 20 and re.match(r"^[A-Za-z_][^;]*\)\s*$", l) \
                and re.search(r"\bfunc_[0-9A-Za-z_]+\s*\(", l):
            return i
    raise SystemExit("onefunc: no function definition or INCLUDE_ASM found")


def preamble_end_char(text):
    """preamble_end() as a CHARACTER offset, for bounding a walk-back."""
    lines = text.split("\n")
    n = preamble_end(text)
    return len("\n".join(lines[:n])) + (1 if n else 0)


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith("-"):
        raise SystemExit(__doc__)
    func = args[0]
    src = os.path.join(PROJ, "csrc/ovl_dungeon.c")
    out_dir = None
    i = 1
    while i < len(args):
        if args[i] == "--src":
            src = args[i + 1]
            i += 2
        elif args[i] == "--out":
            out_dir = args[i + 1]
            i += 2
        else:
            raise SystemExit("onefunc: unknown argument %r" % args[i])

    text = open(src).read()
    span = find_definition(text, func)
    if span is None:
        raise SystemExit("onefunc: no DEFINITION of %s in %s (still INCLUDE_ASM? "
                         "splice a park body in first with parksplice.py)" % (func, src))
    start, end = span
    body = text[start:end]
    pre = "\n".join(text.split("\n")[:preamble_end(text)])

    # AND THE DECLARATIONS A PARK SPLICE PUT *AFTER* THE PREAMBLE.
    # parksplice.py places a park's own DECLARATIONS block immediately before
    # the definition it splices -- which is past preamble_end, because that
    # stops at the first INCLUDE_ASM or definition. Dropping them did not
    # merely fail to compile; on func_lo16_80018E80 the standalone BUILT and
    # read 399 words / 5 rows where the real unit reads 401 / 1, because the
    # missing prototype was `func_lo16_80019684(s16, ...)' and without it the
    # sll/sra sign-extension of the argument disappears. A plausible wrong
    # answer is the dangerous kind, and two agents were told to use this tool
    # on parks before it was found.
    #
    # Walk back from the definition to the end of the previous body (or the
    # preamble) and keep the declaration-shaped lines.
    head = text[:start]
    cut = head.rfind("\n}\n")          # end of the previous function body
    pstart = max(cut + 3, 0) if cut != -1 else 0
    if pstart < preamble_end_char(text):
        pstart = preamble_end_char(text)
    extra = []
    # STRIP COMMENTS BY DEPTH, NOT BY HOW A LINE LOOKS. My first version
    # skipped lines starting with `/*', `*' or `//', which misses a block
    # comment's CONTINUATION line -- and this project indents those with
    # spaces, so a line reading "   typedef struct UnkFoo ..." inside a
    # comment strips to something the declaration pattern below accepts. An
    # agent hit it on 2026-11-26: a prose line in its header merely CONTAINING
    # the word `typedef' was carried into the standalone's declaration block,
    # which then failed with `syntax error before for' on a unit that compiles
    # perfectly. Nothing was wrong with its body, and the error pointed
    # nowhere near the cause.
    region = head[pstart:]
    out, i, depth = [], 0, 0
    while i < len(region):
        if depth == 0 and region.startswith("/*", i):
            depth, i = 1, i + 2
            continue
        if depth and region.startswith("*/", i):
            depth, i = 0, i + 2
            continue
        if depth == 0:
            out.append(region[i])
        elif region[i] == "\n":
            out.append("\n")          # keep line structure for the split
        i += 1
    for l in "".join(out).split("\n"):
        t = l.strip()
        if not t or t.startswith("//"):
            continue
        # NOT an INCLUDE_ASM: it looks exactly like a prototype to the
        # pattern below (an identifier, parens, a semicolon), and carrying one
        # pulls another function's assembly into a file that is supposed to
        # hold exactly one body.
        if t.startswith("INCLUDE_ASM") or t.startswith("INCLUDE_RODATA"):
            continue
        # a prototype, an extern, a typedef, or a struct/union member line
        if re.match(r"^(extern|typedef|static|const)\b", t) \
                or re.match(r"^[A-Za-z_][\w \t*]*\**\w+\s*\(.*\)\s*;$", t) \
                or re.match(r"^[\w]+\s*\**\s*\w+(\[[^\]]*\])?"
                            r"(\s*:\s*\d+)?\s*;$", t) \
                or t in ("{", "}", "};") or t.startswith("}"):
            extra.append(l)
    # AND A SECOND PASS, BECAUSE THE WALK-BACK ABOVE ASSUMES THE SPLICE SITS
    # IMMEDIATELY BEFORE THE DEFINITION AND parksplice DOES NOT ALWAYS PUT IT
    # THERE. On 2026-12-02 a sibling landing gave ovl_dng_lo16 the real
    # prototypes, so one park contributed only `extern s32 D_8001F664;' and
    # parksplice placed it at line 532 beside the unit's own prototypes --
    # while preamble_end() stopped at 260 and the definition was near 2900, so
    # the walk-back region never held it and every standalone for that park
    # failed with `D_8001F664' undeclared. That is not a slow fallback: it
    # puts all five tool sweeps on the ~25 s/candidate unit path, about 45 h
    # for one refsweep round.
    #
    # So also sweep the whole text before the definition and keep file-scope
    # declarations wherever they sit. BRACE DEPTH is what makes it safe: a
    # line inside any function body is at depth > 0 and is never considered,
    # so this cannot drag another function's statements in.
    #
    # CORRECTION, SAME NIGHT: the failure that motivated this pass was NOT
    # purely a placement problem. The park also still carried a now-wrong
    # prototype of the landed function; once that was deleted, parksplice
    # dropped five declarations and the extern ended up in the unit's OWN top
    # block -- which `preamble_end()' already keeps -- so the standalone
    # compiles and agrees with the unit WITHOUT this pass. Verified by
    # reverting it: 774 words / 102 aligned either way. This pass is therefore
    # belt-and-braces against the class, not the fix for a live failure, and
    # the commit that added it overstated the case.
    # SINGLE-LINE DECLARATIONS ONLY, DELIBERATELY. I tried extending this to
    # collect multi-line typedef/struct blocks as well -- func_lo16_8001AC4C's
    # standalone fails for exactly that reason, its park declaring a
    # multi-line typedef -- and the attempt BROKE the case this pass had just
    # fixed. Two changes, one test, and the regression was mine. If someone
    # wants the typedef case, add it as a THIRD pass and re-run the agreement
    # check on every park before and after.
    seen = set(l.strip() for l in pre.split("\n")) | set(l.strip() for l in extra)
    extra2, i, cdepth, bdepth, line = [], 0, 0, 0, ""
    while i < len(head):
        ch = head[i]
        if cdepth == 0 and head.startswith("/*", i):
            cdepth, i = 1, i + 2
            continue
        if cdepth and head.startswith("*/", i):
            cdepth, i = 0, i + 2
            continue
        if cdepth:
            if ch == "\n":
                line = ""
            i += 1
            continue
        if ch == "\n":
            s = line.strip()
            if bdepth == 0 and s and s not in seen \
                    and not s.startswith("//") \
                    and not s.startswith("INCLUDE_ASM") \
                    and not s.startswith("INCLUDE_RODATA") \
                    and (re.match(r"^extern\b", s)
                         or re.match(r"^[A-Za-z_][\w \t*]*\**\w+\s*\(.*\)\s*;$", s)
                         or re.match(r"^[\w]+\s*\**\s*\w+(\[[^\]]*\])?\s*;$", s)):
                extra2.append(s)
                seen.add(s)
            line = ""
        else:
            line += ch
            if ch == "{":
                bdepth += 1
            elif ch == "}":
                bdepth = max(bdepth - 1, 0)
        i += 1

    if extra:
        pre = pre + "\n\n/* carried from the park splice: */\n" + "\n".join(extra)
    if extra2:
        pre = pre + "\n\n/* carried from file scope below the preamble: */\n" \
            + "\n".join(extra2)

    # Which callees does the preamble NOT declare?
    # Any mention, not just a call: an address-taken handler like
    # `n->unk_10 = (u32)func_800B14FC;` is an undeclared identifier too, and
    # catching only `func_X(` left the standalone failing to compile at all.
    #
    # "The preamble" means the preamble PLUS the headers it includes by quoted
    # name: after the 2026-11-20 carve the unit's declaration block is
    # csrc/ovl_dungeon_decls.h, so searching `pre` alone finds almost nothing
    # and this would synthesise a prototype for a callee the header already
    # declares. A repeated IDENTICAL declaration is harmless C, but one that
    # disagrees with the header's -- say the header has `void f();` and the
    # definition is `s32 f(u8 *)` -- is a hard "conflicting types" failure.
    declared = pre
    for _h in re.findall(r'(?m)^\s*#\s*include\s+"([^"]+)"', pre):
        for _cand in (os.path.join(os.path.dirname(os.path.abspath(src)), _h),
                      os.path.join(PROJ, "csrc", _h)):
            if os.path.exists(_cand):
                with open(_cand) as _fh:
                    declared += "\n" + _fh.read()
                break
    # THE CARVED-NAME BUG AGAIN, in a second place. `func_[0-9A-Fa-f]{8}'
    # matches the resident `func_80174F24' and never `func_b10_80174F24',
    # whose tag holds an underscore and a non-hex letter -- so every CARVED
    # callee went undetected and no prototype was ever synthesised for one.
    # Found while fixing the park-declarations bug above; same root cause as
    # the preamble_end pattern, one function apart.
    called = sorted(set(re.findall(r"\b(func_(?:[a-z0-9]+_)?[0-9A-Fa-f]{8})\b",
                                   body)) - {func})
    undeclared_earlier, undeclared_other = [], []
    for c in called:
        if re.search(r"(?m)^[A-Za-z_][^\n;]*\b" + c + r"\s*\([^;]*;", declared):
            continue
        d = find_definition(text, c)
        (undeclared_earlier if d and d[0] < start else undeclared_other).append(c)

    # A callee DEFINED EARLIER with no prototype is a DECLARED function to the
    # real compile and an implicit `int f()' to this file, and that difference
    # is worth two words when it bites. Reproduce the unit's view by
    # synthesising a prototype from the callee's own definition line -- which
    # is exactly what the unit's compile sees, so it ADDS no divergence.
    # Without this the standalone is unusable for any function whose callees
    # sit above it, which on ovl_dungeon.c is most of the back half.
    synth = []
    for c in list(undeclared_earlier):
        d = find_definition(text, c)
        head = text[d[0]:text.index("{", d[0])].strip().rstrip()
        head = " ".join(head.split())
        if head.endswith(")"):
            synth.append(head + ";")
            undeclared_earlier.remove(c)
    if synth:
        pre = pre + "\n\n/* onefunc.py: prototypes for callees DEFINED EARLIER in the unit with no\n" \
                    "   declaration of their own -- the real compile sees these, so the\n" \
                    "   standalone file has to as well. */\n" + "\n".join(synth) + "\n"

    if out_dir is None:
        out_dir = os.path.join(os.path.dirname(os.path.abspath(src)), "one")
    # NEVER WRITE A PROBE INSIDE THE COMMITTED TREE. The default above puts it
    # beside the source, which for `--src csrc/ovl_dng_b31f.c' means
    # `csrc/one/ovl_dng_b31f.c' -- a probe file inside csrc/. An agent hit that
    # on 2026-11-27, noticed, copied it out and `rm -rf csrc/one'. One that did
    # not notice could COMMIT A PROBE INTO THE BUILD, and `git add csrc/...'
    # by path would not save it, because the path is under csrc/.
    #
    # So when the default would land under a tracked source directory, divert
    # to AZURE_SCRATCH (which every agent already sets per cell) or to a
    # temporary directory, and say where it went.
    _abs = os.path.abspath(out_dir)
    _guard = tuple(os.path.join(PROJ, d) + os.sep
                   for d in ("csrc", "splat", "include", "asm", "docs", "tools"))
    if _abs.startswith(_guard):
        _base = os.environ.get("AZURE_SCRATCH") or tempfile.mkdtemp(prefix="onefunc_")
        out_dir = os.path.join(_base, "one")
        print("onefunc: the default output directory %s is inside the committed "
              "tree, so the probe goes to %s instead. Pass an explicit output "
              "directory to choose your own." % (_abs, out_dir))
    os.makedirs(out_dir, exist_ok=True)
    dst = os.path.join(out_dir, os.path.basename(src))
    with open(dst, "w") as f:
        f.write(pre + "\n\n" + body + "\n")

    # The unit's declaration block now lives in a HEADER (csrc/ovl_dungeon.c
    # was carved on 2026-11-20, so both units share it). gcc resolves a
    # quoted include against the INCLUDING FILE'S directory first, and the
    # standalone file is not in csrc/ -- so copy every header the preamble
    # includes by quoted name next to it, or the file compiles with no
    # declarations at all and every measurement is nonsense.
    copied = []
    for h in re.findall(r'(?m)^\s*#\s*include\s+"([^"]+)"', pre):
        cand = os.path.join(os.path.dirname(os.path.abspath(src)), h)
        if not os.path.exists(cand):
            cand = os.path.join(PROJ, "csrc", h)
        if os.path.exists(cand) and os.path.abspath(cand) != os.path.abspath(
                os.path.join(out_dir, h)):
            tgt = os.path.join(out_dir, h)
            os.makedirs(os.path.dirname(tgt) or ".", exist_ok=True)
            with open(cand) as fh, open(tgt, "w") as fo:
                fo.write(fh.read())
            copied.append(h)

    print("onefunc: %s -> %s (%d preamble lines + %d body lines)"
          % (func, dst, pre.count("\n") + 1, body.count("\n") + 1))
    if copied:
        print("onefunc: copied alongside it: %s" % " ".join(copied))
    if synth:
        print("onefunc: synthesised %d prototype(s) for callees defined earlier in the"
              % len(synth))
        print("onefunc: unit with no declaration, so this file sees what the unit sees:")
        for h in synth:
            print("onefunc:       %s" % h)
    if undeclared_earlier:
        print("onefunc: *** MAY DISAGREE WITH THE UNIT *** these callees are DEFINED")
        print("onefunc: *** EARLIER in %s with no prototype, so the unit sees a" % os.path.basename(src))
        print("onefunc: *** declaration and this file sees an implicit `int f()'.")
        print("onefunc: *** Often it makes no difference; CONFIRM THE BASELINE:")
        for c in undeclared_earlier:
            print("onefunc:       %s" % c)
        print("onefunc: *** if this file reproduces the residue you measured in the")
        print("onefunc: *** unit, it is safe to sweep on; if it does not, add the")
        print("onefunc: *** prototype to the unit rather than to this file.")
    if undeclared_other:
        print("onefunc: implicit in BOTH (defined later or in another unit), harmless: %s"
              % " ".join(undeclared_other))
    print("onefunc: CONFIRM THE BASELINE -- measure this file and the real unit and")
    print("onefunc: check they agree, before sweeping anything. Re-measure the final")
    print("onefunc: body against the real unit before landing, and use ovlverify")
    print("onefunc: THERE: on a standalone file its masked count includes the")
    print("onefunc: unresolved `jal' targets of every function that is not in it.")


if __name__ == "__main__":
    main()
