import os, re, subprocess, sys, glob, collections
sys.path.insert(0,"/home/case/projects/azure/tools/decomp")
import dngfam, dngpick
PROJ="/home/case/projects/azure"
H=re.compile(r"nonmatching (func_[0-9A-Za-z_]+), (0x[0-9A-Fa-f]+)")
sizes={}
for p in glob.glob(PROJ+"/asm/nonmatchings/*/*.s"):
    m=H.search(open(p,encoding="utf-8",errors="replace").read())
    if m: sizes[m.group(1)]=int(m.group(2),16)//4
st=dngfam.stubs() - dngpick.parked()
per=collections.defaultdict(list)
for f in st: per[re.match(r"func_([a-z0-9]+)_",f).group(1)].append((sizes.get(f,0),f))

def fragments(tag):
    """A symbol with no `jr $ra' is a fragment head; its successor is a tail;
    two or more in a small listing is several functions under one symbol.

    FOUR SHAPES, NOT TWO. An agent checked all 32 of lo20's unparked stubs
    against their listings by hand on 2026-11-26 and found four distinct carve
    artefacts, each needing its own test -- then told me this function
    implemented only the first two, which is why three of the five stubs it was
    handed had to be dropped after it read them:

      FRAGMENT HEAD  no `jr $ra' anywhere                             7
      TAIL           predecessor has no `jr $ra' and ends here        9
      MULTI-BODY     a new entry point after an internal `jr $ra'
                     + delay slot -- unreachable from above          10
      TRUNCATED      instructions past the FINAL `jr $ra' + slot      2

    The last two are added here. They matter because a multi-body symbol reads
    as a perfectly good function by the jr-count test -- one 250-word symbol in
    lo20 holds SIX hidden entry points -- so an agent spends its slot
    discovering what a listing read would have told the dispatcher.

    Note the agent's own retraction when it first tried to automate this: its
    sweep regexed the listing's padded `/* rom vram bytes */` prefix with a
    TWO-field pattern where the prefix has THREE, so every `jr' count came back
    0 and it reported "0 landable" -- a plausible wrong number rather than an
    error. It redid the work by splitting on whitespace and asserting
    `header words == parsed instruction count' per listing. The same assertion
    is worth having here if this is ever extended again.
    """
    bad=set(); rows=sorted(per[tag])
    for w,f in rows:
        p=os.path.join(PROJ,"asm/nonmatchings/ovl_dng_%s/%s.s"%(tag,f))
        if not os.path.exists(p): bad.add(f); continue
        t=open(p,encoding="utf-8",errors="replace").read()
        body=t[t.find("glabel"):] if "glabel" in t else t
        n=len(re.findall(r"\bjr\s+\$ra\b", body))
        if n==0 or (n>=2 and w<=48): bad.add(f); continue
        # Walk the instruction lines once. An instruction line carries the
        # three-field padded prefix; split on whitespace rather than matching
        # the prefix's shape, for the reason in the docstring.
        lines=[ln for ln in body.splitlines() if "/*" in ln and "*/" in ln]
        jr_at=[i for i,ln in enumerate(lines) if re.search(r"\bjr\s+\$ra\b", ln)]
        if jr_at:
            last=jr_at[-1]
            # TRUNCATED: anything beyond the final `jr $ra' + its delay slot.
            if len(lines) > last + 2:
                bad.add(f); continue
            # MULTI-BODY: a label or an unreachable insn immediately after an
            # INTERNAL `jr $ra' + delay slot is a second entry point. Only the
            # label form is tested here: an unlabelled insn after a return is
            # indistinguishable from padding without decoding, and the agent
            # found every multi-body case in lo20 carried a label.
            src=body.splitlines()
            ilines=[k for k,ln in enumerate(src) if "/*" in ln and "*/" in ln]
            for i in jr_at[:-1]:
                after=ilines[i] + 2            # skip the delay slot
                for ln in src[after:after+3]:
                    if re.match(r"\s*(glabel|alabel)\s", ln):
                        bad.add(f); break
                if f in bad: break
            if f in bad: continue
    # and every symbol that FOLLOWS a no-jr one, by address.
    #
    # THIS LOOP USED TO MUTATE `bad' WHILE TESTING AGAINST IT, AND THAT CASCADED
    # THROUGH A WHOLE UNIT. Written as
    #
    #     for i,(a,f) in enumerate(addrs):
    #         if f in bad and i+1 < len(addrs): bad.add(addrs[i+1][1])
    #
    # each freshly-tainted successor was itself `in bad' on the NEXT iteration
    # and tainted its own successor, so one self-bad lowest-addressed stub
    # poisoned every remaining symbol in address order. On 2026-11-26
    # `provision_batch.py lo20:5' printed `0 fn 0w tables:0 fragments:32' and
    # wrote a ZERO-BYTE FUNCS.txt: all 32 unparked stubs dropped, where the
    # genuine self-bad set is 11. The agent derived its own list from the
    # listings by hand and landed four bodies anyway.
    #
    # The failure mode is the dangerous kind: an empty FUNCS.txt reads as a
    # FINISHED unit, not as a refusal. Measured scope at the time of the fix:
    # exactly one unit (lo20) went empty, because the cascade only bites when
    # the LOWEST-ADDRESSED unparked stub is itself self-bad.
    #
    # The successor set is now computed from a frozen copy.
    addrs=sorted((int(f.split("_")[-1],16), f) for _,f in rows)
    selfbad=frozenset(bad)
    for i,(a,f) in enumerate(addrs):
        if f in selfbad and i+1 < len(addrs): bad.add(addrs[i+1][1])
    return bad

# TAKE THE BATCH FROM THE COMMAND LINE.
#
# This dict used to be the ONLY way to say what to provision, and the script
# accepted no arguments at all -- so `provision_batch.py b31f s10 ... --batch
# 42' re-provisioned the PREVIOUS batch's five units and printed five rows of
# "0 fn 0w", which reads like a finished batch rather than ignored input.
# Found 2026-11-25 by running exactly that.
#
# Usage:  provision_batch.py [--first-agent hNNN] TAG[:COUNT] ...
#   provision_batch.py b31f s10 b25 s58 s19 --first-agent h186
#   provision_batch.py b31f:17 s10:9          (explicit per-unit counts)
#   provision_batch.py                        (no tags: PRINT THE INVENTORY)
#
# A BARE RUN USED TO RE-PROVISION `LAST_BATCH', AND THAT IS A DATA-LOSS PATH.
# The fallback was added so an accidental bare run "did something inspectable
# rather than nothing" -- but what it does is attempt ten writes into five
# directories that may hold LIVE agents' work. On 2026-11-26 the dispatcher ran
# a bare `provision_batch.py --dry-run' (believing --dry-run existed, because a
# memory note said this script was the authority on remaining work), the flag
# was swallowed by the `startswith("-")' skip, and it tried to re-provision five
# running agents. All ten writes were refused by the guards below, so nothing
# was lost -- but the guards are a backstop, not a design.
#
# So a bare run now PRINTS THE REMAINING-WORK INVENTORY and exits without
# writing anything. That is what a dispatcher actually wants from a bare run,
# it makes `--dry-run' real rather than silently ignored, and it removes the
# re-provision path instead of relying on a refusal to catch it.
def _inventory():
    """Unparked stubs per unit, largest first. Writes nothing.

    IT MUST APPLY fragments() OR IT COUNTS DATA BLOCKS AS CODE. I wrote the
    first version of this on 2026-11-26 straight off `per[tag]', which is the
    raw stub list -- while the provisioning loop below filters it through
    fragments(). So the two disagreed, and the inventory was the optimistic one:

      inventory:     b31f  1 fn  2083w
      provisioning:  b31f  0 fn     0w   fragments:1

    That 2,083-word "function" is this unit's recovered DATA table block
    (symbol type O, not F, 0x208C bytes, 52 interior symbols, documented in
    docs/recovered-listings/README.md). splat emits no listing for it, which is
    exactly what fragments() keys on.

    I briefed an agent off the unfiltered figure as "2 stubs, roughly 1,450
    words each" and it had to open by telling me the unit has one landable body.
    The same mistake had already happened on lo20 hours earlier, where 6,667 of
    its 8,679 words are a data blob -- so by the project's own rule that one
    body gives a number and two give a cause, the second occurrence is what made
    it a tool bug rather than bad luck.
    """
    # AND IT MUST ALSO DROP THE HOMELESS TABLE OWNERS, for the same reason: the
    # provisioning loop below drops a function whose jump table is defined in
    # asm/data/ (a compiled switch emits a SECOND copy and the container
    # shifts), so counting them here makes the inventory disagree with what an
    # agent can actually be handed. Found by cross-checking every listed unit
    # against provisioning after the fragments() fix: four units agreed and
    # lo16 said 1 against 0.
    #
    # These are NOT counted, but they ARE printed separately, because the
    # information is load-bearing rather than noise: func_lo16_8001D4AC is
    # homeless only because jtbl_lo16_80016000 lives in asm/data, which is the
    # precise thing a one-line yaml change fixes. It is real work that is not
    # AGENT work -- so it belongs on the board, under its own heading.
    homeless = set()
    for dp in glob.glob(PROJ + "/asm/data/*.s"):
        for m in re.finditer(r"dlabel (jtbl_\w+)",
                             open(dp, errors="replace").read()):
            homeless.add(m.group(1))

    def owns_homeless(tag, func):
        p = os.path.join(PROJ, "asm/nonmatchings/ovl_dng_%s/%s.s" % (tag, func))
        try:
            t = open(p, encoding="utf-8", errors="replace").read()
        except OSError:
            return False
        return any(j in t for j in re.findall(r"jtbl_\w+", t) if j in homeless)

    rows, blocked = [], []
    for tag in per:
        bad = fragments(tag)
        keep = []
        for w, f in sorted(per[tag]):
            if f in bad:
                continue
            if owns_homeless(tag, f):
                blocked.append((w, tag, f))
            else:
                keep.append((w, f))
        if not keep:
            continue
        rows.append((sum(w for w, _ in keep), tag, len(keep)))
    rows.sort(reverse=True)
    print("remaining unparked stubs, by unit (nothing was provisioned):")
    print("  %-6s %4s %8s" % ("UNIT", "FN", "WORDS"))
    for w, tag, n in rows:
        print("  %-6s %4d %8d" % (tag, n, w))
    print("  %-6s %4d %8d   across %d units"
          % ("TOTAL", sum(n for _, _, n in rows),
             sum(w for w, _, _ in rows), len(rows)))
    if blocked:
        print("NOT agent work -- table defined in asm/data, needs a yaml change"
              " and a build:")
        for w, tag, f in sorted(blocked, reverse=True):
            print("  %-6s %4s %8d   %s" % (tag, "", w, f))
    print("to provision:  provision_batch.py TAG [TAG ...]")

def _next_free_agent():
    """The lowest hNNN with no directory yet.

    THE DEFAULT USED TO BE THE LITERAL "h186", and that was a data-loss bug.
    Every agent that ran `provision_batch --units X' without --first-agent
    landed in scratch/azure-dng/agent-h186/ -- so they shared one directory,
    and the second one through OVERWROTE the first's FUNCS.txt, JTCHECK.txt,
    MYTABLES.txt, TINY.txt and TYPES.txt. The unit .c had a refuse-to-overwrite
    guard; the metadata files had none, and one agent lost all five.
    Three separate agents reported "the directory it printed already held
    another agent's work" before one of them read the source and found why.

    Allocating the next unused id removes the collision rather than reporting
    it, which is the right shape: an agent should never have to pass a flag to
    avoid clobbering a stranger.
    """
    base = os.path.join(PROJ, "scratch/azure-dng")
    used = set()
    if os.path.isdir(base):
        for n in os.listdir(base):
            m = re.match(r"^agent-h(\d+)$", n)
            if m:
                used.add(int(m.group(1)))
    n = 186
    while n in used:
        n += 1
    return "h%d" % n


def _picks_from_argv(argv):
    """-> {agent: (tag, count)}; count 0 means "every stub in the unit"."""
    first = _next_free_agent()
    tags = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--first-agent":
            first = argv[i + 1]; i += 2; continue
        if a == "--batch":          # accepted and ignored: agents are named
            i += 2; continue        # by --first-agent, not by batch number
        if a.startswith("-"):
            i += 1; continue
        tag, _, cnt = a.partition(":")
        tags.append((tag, int(cnt) if cnt else 0))
        i += 1
    if not tags:
        _inventory()
        sys.exit(0)
    base = int(re.match(r"h(\d+)", first).group(1))
    return {"h%d" % (base + k): (tag, cnt)
            for k, (tag, cnt) in enumerate(tags)}

# IMPORTING THIS MODULE USED TO PROVISION, OR PRINT AND EXIT. Everything below
# ran at import time, so `import provision_batch' to reach fragments() or
# _inventory() executed _picks_from_argv(sys.argv[1:]) against the IMPORTER's
# argv -- which, with no tags, prints the whole inventory and calls sys.exit(0),
# killing the caller mid-script. That happened twice on 2026-11-26 while
# counting the remaining stubs, and both times the answer I wanted never
# printed: the script died before reaching it and the inventory it printed
# instead looked like output.
#
# fragments() and _inventory() are the reusable parts and callers want them
# without side effects, so the whole entry point is guarded below. A module-level
# `return' is a SyntaxError -- which is how a previous fix in this file found out
# (see the `continue' note in the metadata guard) -- so the guard has to wrap the
# body rather than bail out early.
# No reindent: on import PICKS is empty, so the `for' below iterates zero times
# and the whole entry point is inert. Two guarded lines beat indenting 83.
PICKS=_picks_from_argv(sys.argv[1:]) if __name__ == "__main__" else {}
if __name__ == "__main__":
    print("provisioning %d unit(s): %s" % (
          len(PICKS), ", ".join("%s=%s" % (a, t) for a, (t, _) in sorted(PICKS.items()))))
for ag,(tag,n) in PICKS.items():
    d="/home/case/projects/azure/scratch/azure-dng/agent-%s"%ag
    os.makedirs(d, exist_ok=True)
    bad=fragments(tag)
    rows=[r for r in sorted(per[tag]) if r[1] not in bad]
    rows=rows[:n] if n else rows   # n == 0 means every stub in the unit
    unit="ovl_dng_%s"%tag
    # NEVER OVERWRITE AN EXISTING WORKING COPY. This `cp' was unconditional
    # and it DESTROYED A LIVE AGENT'S WORK on 2026-11-25: the hardcoded PICKS
    # above re-provisioned the previous batch's five units, and for the one
    # agent still running it replaced its edited ovl_dng_lo16.c with the
    # pristine csrc copy. That agent kept its own snapshots and lost nothing,
    # which was its diligence and not this script's safety.
    #
    # A provisioner's job is to SET UP a directory, so an existing unit file is
    # someone's work in progress and refusing is always right. --force is there
    # for a genuine re-provision of a finished agent's directory.
    dst = os.path.join(d, "%s.c" % unit)
    if os.path.exists(dst) and "--force" not in sys.argv:
        print("  REFUSING to overwrite %s (%d bytes, mtime %s) -- an agent may "
              "be working in it. Pass --force to replace it."
              % (dst, os.path.getsize(dst),
                 __import__("time").strftime("%H:%M",
                     __import__("time").localtime(os.path.getmtime(dst)))))
    else:
        subprocess.run(["cp",os.path.join(PROJ,"csrc","%s.c"%unit),dst],check=True)
    # AND THE METADATA FILES GET THE SAME GUARD AS THE UNIT .c. They had none,
    # which is how one agent's five .txt files were destroyed: the unit copy
    # refused to be clobbered and the metadata beside it was rewritten without
    # a word. The auto-allocated agent id above should make this unreachable,
    # so this is a backstop for an explicit --first-agent that collides.
    meta = ("FUNCS.txt", "JTCHECK.txt", "MYTABLES.txt", "TINY.txt", "TYPES.txt")
    held = [m for m in meta
            if os.path.exists(os.path.join(d, m)) and "--force" not in sys.argv]
    if held:
        print("  REFUSING to overwrite %d metadata file(s) in %s -- another "
              "agent's: %s. Pass --first-agent with an unused id (the default "
              "now picks one), or --force."
              % (len(held), d, ", ".join(held)))
        continue    # a module-level `for', not a function -- `return' here is
                    # a SyntaxError, which is how I found out
    with open(os.path.join(d,"FUNCS.txt"),"w") as fh:
        for w,f in rows: fh.write("%-30s %4dw\n"%(f,w))
    for name,cmd in (("JTCHECK",["python3","tools/decomp/jtcheck.py","--unit",unit]),
                     ("TINY",["python3","tools/decomp/dngtiny.py","--unit",tag]),
                     ("TYPES",["python3","tools/decomp/dngtypes.py","--unit",tag])):
        r=subprocess.run(cmd,cwd=PROJ,capture_output=True,text=True,timeout=1800)
        open(os.path.join(d,name+".txt"),"w").write(r.stdout+("\n[stderr]\n"+r.stderr if r.returncode else ""))
    # A TABLE DEFINED IN asm/data/ IS HOMELESS: a compiled switch emits a
    # SECOND copy and the container shifts. One such body landed at
    # 0 differing and failed the container by 76%, because ovlverify compares
    # the function's words and never sees rodata placement. Drop the owner
    # from the list rather than let an agent spend a day on it.
    homeless=set()
    for dp in glob.glob(PROJ+"/asm/data/*.s"):
        for m in re.finditer(r"dlabel (jtbl_\w+)", open(dp,errors="replace").read()):
            homeless.add(m.group(1))
    drop=set()
    for ln in open(os.path.join(d,"JTCHECK.txt")):
        t=ln.split()
        if len(t)>1 and t[1].startswith("jtbl_") and t[1] in homeless:
            drop.add(t[0])
    if drop & {f for _,f in rows}:
        rows=[r for r in rows if r[1] not in drop]
        with open(os.path.join(d,"FUNCS.txt"),"w") as fh:
            for w,f in rows: fh.write("%-30s %4dw\n"%(f,w))
    mine=[]
    for ln in open(os.path.join(d,"JTCHECK.txt")):
        t=ln.split()
        if len(t)>2 and t[0].startswith("func_") and t[1].startswith("jtbl_") and t[0] in {f for _,f in rows}:
            mine.append(" ".join(t))
    open(os.path.join(d,"MYTABLES.txt"),"w").write("\n".join(mine) or "none of my functions owns a table\n")
    # PRINT THE DIRECTORY. Two agents have had to `ls scratch/azure-dng/' to
    # find where their unit copy went, because this line named the agent id and
    # not the path -- and since the id is now auto-allocated, the agent cannot
    # predict it either. One of them reported it as a dispatcher nit; it is a
    # tool nit.
    print("%s %-5s %2d fn %5dw  tables:%d  fragments:%d  homeless dropped:%d"
          % (ag,tag,len(rows),sum(w for w,_ in rows),len(mine),len(bad),len(drop)))
    print("    -> %s" % d)
