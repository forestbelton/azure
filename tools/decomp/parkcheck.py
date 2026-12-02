#!/usr/bin/env python3
"""parkcheck.py [FILE...] -- structural check on the park directories.

Both of them: `docs/dungeon-parks/` for the resident overlays and
`docs/dng-parks/` for DUNGEON.BIN's 116 carved objects. The second was added
with the carve and went unscanned until a park landed in it, which is the
quiet way a checker stops checking.

These files are a function BODY under a hand-written header comment. They are
not compiled by anything, so nothing catches a malformed one -- and on
2026-11-16 three of thirty-five were malformed at once, two of them by my own
edits. The failure is always the same: an inner `/*` inside the header, which
in C terminates the OUTER comment at the first following `*/` and turns the
rest of the header into code.

It survives unnoticed because every tool that reads a park extracts from the
DEFINITION LINE onward and never sees the header, so the body measures fine
while the file as a whole is not valid C.

    python3 tools/decomp/parkcheck.py            # every park, exit 1 if any is bad
    python3 tools/decomp/parkcheck.py FILE ...   # just these
    python3 tools/decomp/parkcheck.py --splice   # ALSO check each one still
                                                 # SPLICES AND COMPILES

## STRUCTURAL IS NOT MEASURABLE, AND `0 bad' NEVER MEANT WHAT I READ IT AS

The check above is structural only. A park can pass it and still be
impossible to measure, because **a park decays as its own unit lands
beneath it.** Its DECLARATIONS block was written against the agent's copy;
every body the dispatcher then integrates changes the unit's real block,
and sooner or later the two disagree and nothing splices.

That is not hypothetical and it is not slow: a park committed on
2026-11-24 was unmeasurable within the hour, because the five bodies
landed alongside it went into `csrc/` and the park's block no longer
agrees with the unit's. `parkcheck` printed "9 parks, 0 bad" for it.

Parks are the backlog of the hardest remaining work and 10 of 13 were
resurrected in one sweep -- but only because they could still be
measured. Silent rot takes that away, so `--splice` exists to find it.
It is one compile per park, which is slower than the structural pass and
far cheaper than discovering it when an agent picks the park up.
"""
import glob
import os
import re
import sys
import cfuncs as _cf

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.environ.get("AZURE_ROOT", os.path.dirname(os.path.dirname(HERE)))


def check(path):
    """Return a complaint string, or None."""
    try:
        s = open(path, encoding="utf-8").read()
    except OSError as e:
        return str(e)
    depth = 0
    for m in re.finditer(r"/\*|\*/", s):
        if m.group() == "/*":
            if depth:
                line = s.count("\n", 0, m.start()) + 1
                return ("inner `/*` at line %d -- it ends the header comment "
                        "early and orphans the rest" % line)
            depth = 1
        else:
            if not depth:
                line = s.count("\n", 0, m.start()) + 1
                return "stray `*/` at line %d" % line
            depth = 0
    if depth:
        return "unterminated comment"

    name = os.path.basename(path)[:-2]

    # The header must be ONE comment. On 2026-11-16 my own repair of the
    # inner-"/*" bug rewrote each inner opener to "(*" but left its matching
    # "*/", which closed the OUTER comment early and dropped the rest of the
    # header to top level as bare prose -- and this check, which then only
    # looked for a nested "/*", passed all three files. clang-format had
    # already mangled one of them before anyone noticed.
    # ASK THE PARSER FOR THE DEFINITION. This used to be
    # `^[A-Za-z_][\w \*]*\bNAME\s*\(' over re.M, taking the LAST match --
    # which is the same declaration-versus-definition pattern that made
    # permimport slice a park from its own self-prototype and feed prose to
    # cc1psx. It was only accidentally right here (a park's definition
    # normally follows its declaration), and it required column 0, so a K&R or
    # indented definition was invisible to it. Verified against all 65 parks:
    # tree-sitter finds the definition in every one.
    _fn = _cf.find(path, name)
    if _fn is not None:
        head = s[:_fn.byte_start].strip()
        if head.startswith("/*"):
            # Strip EVERY well-formed comment, not just the first. A park may
            # legitimately follow its header with a second commented block of
            # declarations and typedefs, and checking only after the first
            # "*/" reported that block's prose as orphaned.
            rest = re.sub(r"/\*.*?\*/", "", head, flags=re.S)
            for n, ln in enumerate(rest.split("\n")):
                t = ln.strip()
                if not t or t.startswith(("#", "/*", "*", "}", "{", "//")):
                    continue
                if t.endswith((";", "{", "}", ")", ":", "*/", ",")):
                    continue
                if len(t.split()) >= 4:          # a sentence, not C
                    return ("prose OUTSIDE the header comment: %r -- the "
                            "header closed early" % t[:50])
                break
    if _fn is None:
        return ("no DEFINITION of %s -- the merge scripts splice the body by "
                "parsing it, so a forward declaration alone is not enough"
                % name)
    return None


def _figure(out):
    """`N words, M aligned differences' as parksplice prints it, or None."""
    m = re.search(r"(\d+) words, (\d+) aligned difference", out)
    return "%s words / %s aligned" % (m.group(1), m.group(2)) if m else None


def splices(path):
    """(reason_or_None, measured_figure_or_None) for one park.

    THE FIGURE IS RETURNED BECAUSE "0 bad" HAS NEVER MEANT "THE HEADER'S
    NUMBER IS RIGHT". An agent hit that on 2026-11-27: a park's header claimed
    108 words / 54 aligned, its COMMITTED BODY measures 108/58, and this check
    passed -- because the header described a body that was never committed (its
    own recorded fact named a local the committed body does not use, and
    restoring it is exactly the missing 4 rows).

    So FIGURE ROT AND BODY ROT ARE DIFFERENT CHECKS. `--splice' proves the
    declarations build and the body compiles; only the figure parksplice prints
    proves the body is the one the header measured. Printing it here means the
    comparison is one glance instead of a second tool run -- and parkresidue
    remains the authority on the number itself.
    """
    import subprocess
    import tempfile
    func = os.path.basename(path)[:-2]
    # SAY SO WHEN THE PATH YOU WERE GIVEN IS NOT THE FILE THAT GETS SPLICED.
    # Only the NAME is taken from `path'; parksplice then re-reads the
    # canonical docs/dng-parks/<func>.c. So pointing this at a copy -- an
    # agent's working version, or an older revision pulled out of git --
    # measures the COMMITTED park and says nothing about the copy. On
    # 2026-11-27 an agent used it that way and briefly concluded a breakage
    # pre-existed at HEAD when it did not. Same family as the park whose
    # DECLARATIONS opener had no closer: the tool answered a question other
    # than the one it was asked, and the answer looked fine.
    canon = os.path.join(PROJ, "docs", "dng-parks", func + ".c")
    if os.path.abspath(path) != os.path.abspath(canon):
        print("parkcheck: NOTE -- only the NAME `%s' was taken from the path "
              "you gave.\n"
              "parkcheck:   splicing %s\n"
              "parkcheck:   NOT      %s\n"
              "parkcheck: so this measures the COMMITTED park, not that file."
              % (func, canon, path), file=sys.stderr)
    with tempfile.TemporaryDirectory() as d:
        # parksplice insists on the unit's own basename, and derives it itself.
        r = subprocess.run(
            [sys.executable, os.path.join(HERE, "parksplice.py"), func,
             os.path.join(d, "PLACEHOLDER.c")],
            capture_output=True, text=True)
        out = r.stdout + r.stderr
        m = re.search(r"must be ([A-Za-z0-9_.]+\.c)", out)
        if not m:
            if r.returncode == 0:
                return None, _figure(out)
            return (out.strip().split("\n")[0] or "parksplice failed"), None
        r = subprocess.run(
            [sys.executable, os.path.join(HERE, "parksplice.py"), func,
             os.path.join(d, m.group(1))],
            capture_output=True, text=True)
        out = r.stdout + r.stderr
        if r.returncode == 0:
            return None, _figure(out)
        lines = out.strip().split("\n")
        return next((l.strip() for l in lines
                     if "rror" in l or "NO placement" in l),
                    lines[0] if lines else "parksplice failed"), None


def main():
    argv = [a for a in sys.argv[1:] if a != "--splice"]
    do_splice = "--splice" in sys.argv[1:]
    files = argv or sorted(
        glob.glob(os.path.join(PROJ, "docs/dungeon-parks/func_*.c"))
        + glob.glob(os.path.join(PROJ, "docs/dng-parks/func_*.c")))
    bad = 0
    # A PARK FOR A FUNCTION THAT IS NO LONGER A STUB IS STALE, and this check
    # reported "0 bad" while exactly that existed: the permuter closed a
    # 520-word park, I landed the body and staged the park file in the same
    # commit without deleting it. Nothing in the structural check looks at
    # whether the function is still parked, so the park count drifts upward
    # and a later agent can be handed a park for a body that is already done.
    try:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import dngfam
        stubs = dngfam.stubs()
    except Exception:
        stubs = None
    for p in files:
        c = check(p)

        if c:
            print("%s: %s" % (os.path.relpath(p, PROJ), c))
            bad += 1
            continue
        if stubs is not None:
            fn = os.path.basename(p)[:-2]
            if fn not in stubs:
                print("%s: STALE -- %s is LANDED; delete this park"
                      % (os.path.relpath(p, PROJ), fn))
                bad += 1
                continue
        if do_splice:
            why, figure = splices(p)
            if why:
                print("%s: STRUCTURALLY OK BUT WILL NOT SPLICE -- %s"
                      % (os.path.relpath(p, PROJ), why))
                bad += 1
            elif figure:
                # Not a verdict -- the MEASUREMENT, so that a header claiming a
                # different number is visible without a second tool run.
                print("%-46s %s" % (os.path.basename(p)[:-2], figure))
    print("%d park%s checked%s, %d bad"
          % (len(files), "" if len(files) == 1 else "s",
             " (incl. splice)" if do_splice else "", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
