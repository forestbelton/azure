import re, sys, os
sys.path.insert(0, 'tools/decomp')
from onefunc import find_definition

NARROW = ("s8", "u8", "s16", "u16")
DECL = re.compile(r"^\s*(s8|u8|s16|u16|s32|u32)\s+(\**[A-Za-z_][A-Za-z0-9_]*)\s*;\s*$", re.M)

def check(label, body):
    hits = []
    for m in DECL.finditer(body):
        ty, nm = m.group(1), m.group(2).lstrip("*")
        if m.group(2).startswith("*"):
            continue  # a pointer local, not a narrowed scalar
        if ty not in NARROW:
            continue
        if re.search(r"&\s*" + re.escape(nm) + r"\b", body):
            hits.append((ty, nm))
    if hits:
        print("%-34s %s" % (label, ", ".join("%s %s" % h for h in hits)))
    return hits

total = 0
# landed functions from tonight
for fn, unit in [("func_s05_8002401C", "csrc/ovl_dng_s05.c"),
                 ("func_b27_80174BEC", "csrc/ovl_dng_b27.c"),
                 ("func_b05_80174228", "csrc/ovl_dng_b05.c"),
                 ("func_s27_80024E64", "csrc/ovl_dng_s27.c"),
                 ("func_s03_80024020", "csrc/ovl_dng_s03.c"),
                 ("func_s11_80024004", "csrc/ovl_dng_s11.c"),
                 ("func_s62_80024DAC", "csrc/ovl_dng_s62.c")]:
    if not os.path.exists(unit):
        continue
    t = open(unit, encoding="utf-8").read()
    sp = find_definition(t, fn)
    if not sp:
        print("%-34s (not found -- not landed in this unit)" % fn)
        continue
    total += len(check("LANDED " + fn, t[sp[0]:sp[1]]))

# park bodies
import glob
for pk in sorted(glob.glob("docs/dng-parks/*.c")):
    t = open(pk, encoding="utf-8").read()
    i = t.find("END DECLARATIONS */")
    body = t[i:] if i >= 0 else t
    total += len(check("PARK " + os.path.basename(pk)[:-2], body))

print("\n%d narrowed address-taken local(s) found" % total)
