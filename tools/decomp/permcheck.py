"""permcheck.py FUNC UNIT OUTDIR -- transplant a permuter winner into a real
unit copy and measure it honestly. The permuter's own score is a different
objective from aligndiff and has disagreed with it badly: on
func_b31f_80171A10 it reported IMPROVED 50 -> 30 while aligndiff read 20 rows
against the base's 5, and the candidate was semantically WRONG."""
import io, os, re, subprocess, sys, difflib
func, unit, outdir = sys.argv[1], sys.argv[2], sys.argv[3]

def extract(path, name):
    s = io.open(path, encoding='utf-8', errors='replace').read()
    m = re.search(r'^[A-Za-z_][\w \t\*]*\b%s\s*\([^;{]*\)\s*\n?\{' % re.escape(name), s, re.M)
    if not m:
        raise SystemExit('no definition of %s in %s' % (name, path))
    i = m.start(); k = s.index('{', i); d = 0; j = k
    while True:
        if s[j] == '{': d += 1
        elif s[j] == '}':
            d -= 1
            if d == 0: break
        j += 1
    return s[i:j+1]

win = extract(os.path.join(outdir, 'source.c'), func)
base = extract(unit, func)
io.open(unit + '.permwin.c', 'w').write(
    io.open(unit, encoding='utf-8').read().replace(base, win, 1))
def norm(t):
    t = re.sub(r'\s+', ' ', t); t = re.sub(r'\s*([(){};,*])\s*', r'\1', t)
    return [x for x in t.split(';') if x.strip()]
a, b = norm(base), norm(win)
sa, sb = set(a), set(b)
print('statements: base %d, winner %d' % (len(a), len(b)))
only_w = [x for x in b if x not in sa]
only_b = [x for x in a if x not in sb]
print('--- only in winner (%d) ---' % len(only_w))
for x in only_w[:12]: print('  +', x[:120])
print('--- only in base (%d) ---' % len(only_b))
for x in only_b[:12]: print('  -', x[:120])
