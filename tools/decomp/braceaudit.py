import os, re, sys, glob
sys.path.insert(0, 'tools/decomp')
from onefunc import find_definition

# Only comments INSIDE find_definition's span can corrupt it: the pass counts
# braces from the signature onward, so a header comment above the body is
# irrelevant however it is written. My first audit sliced on a literal
# "END DECLARATIONS */" that two parks do not contain, so it audited their
# TOP HEADERS and reported two false positives.
COMMENT = re.compile(r"/\*.*?\*/", re.S)
print("=== comments INSIDE each park's definition span ===")
bad = 0
for pk in sorted(glob.glob("docs/dng-parks/*.c")):
    fn = os.path.basename(pk)[:-2]
    txt = open(pk, encoding="utf-8").read()
    sp = find_definition(txt, fn)
    if not sp:
        print("  %-26s NO SPAN" % fn)
        continue
    body = txt[sp[0]:sp[1]]
    n = 0
    for m in COMMENT.finditer(body):
        c = m.group(0)
        d = c.count("{") - c.count("}")
        n += 1
        if d:
            bad += 1
            ln = body[:m.start()].count("\n") + 1
            print("  %s span-line %d delta %+d: %s"
                  % (fn, ln, d, c.strip()[:60].replace("\n", " ")))
    print("  %-26s %3d comments in span, all balanced" % (fn, n))
print("\n  -> %d unbalanced comment(s) inside any definition span" % bad)
