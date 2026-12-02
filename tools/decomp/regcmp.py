import re, sys
from collections import Counter
# $fp IS $s8 and $30: the two disassemblers spell the same register
# differently, so normalise before counting or the delta is pure artifact.
ALIAS = {"fp": "s8", "s8": "s8", "30": "s8"}
NAMES = r'(t[0-9]|s[0-8]|v[01]|a[0-3]|fp|ra|gp|sp|at|k[01])'
def norm(r):
    return ALIAS.get(r, r)
cand, targ = Counter(), Counter()
rows = 0
for ln in open(sys.argv[1], encoding="utf-8", errors="replace"):
    m = re.match(r'\s*(\d+)\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+(.*)$', ln)
    if not m:
        continue
    rows += 1
    rest = m.group(4)
    first = rest.find('$')
    ctext = rest if first < 0 else rest[:first]
    ttext = "" if first < 0 else rest[first:]
    for r in re.findall(r'\b' + NAMES + r'\b', ctext):
        cand[norm(r)] += 1
    for r in re.findall(r'\$' + NAMES + r'\b', ttext):
        targ[norm(r)] += 1
print("compared %d word rows" % rows)
print("%-5s %7s %7s %7s" % ("reg", "cand", "target", "delta"))
keys = ["t%d" % i for i in range(10)] + ["v0","v1"] + ["a%d" % i for i in range(4)] \
       + ["s%d" % i for i in range(9)] + ["ra","gp","sp","at"]
for k in keys:
    c, t = cand.get(k, 0), targ.get(k, 0)
    if c or t:
        flag = "  <<<" if abs(c - t) >= 15 else ""
        print("%-5s %7d %7d %+7d%s" % (k, c, t, c - t, flag))
