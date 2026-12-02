#!/usr/bin/env python3
"""verify.py's job for an OVERLAY function.

An overlay still split as `asm` is ONE big listing with every function in it,
and `tools/decomp/verify.py` cannot read that -- it wants
`asm/nonmatchings/<unit>/<func>.s`, which splat emits only for a `c`
subsegment. So this tool takes the target from whichever of the two exists:
the per-function listing when the overlay has been converted to `c`, and the
single listing otherwise. Either way it supplies the -G0 the overlays need,
which is the other half of why verify.py is not enough.

The overlays are -G0, NOT the -G8 the resident executable is built with, and
that is not a style choice: at -G8 cc1psx records `.extern SYM,4` and the
access comes out as the assembler-expanded `lui $at` / `%lo` pair, while at -G0
cc1psx emits its own `%hi`/`%lo` split address into a general register -- the
hoisted-lui shape the live overlay uses. Measured on set_card_slot: -G8 gives
26 words with two `lui $at`, -G0 gives 25 with `lui $v1`, and the target is 24.
(The debug twin at 0x80400000 uses the `lui $at` shape throughout, so IT looks
like a -G8 build of the same source. Do not assume one -G fits both blocks.)

THE FALSE POSITIVE THAT USED TO BE HERE IS NOW REFUSED. Run on a function
still carried by `INCLUDE_ASM` in SRC, this reported 0 differing -- the stub's
own assembly defines the symbol in the object, so the candidate IS the target.
It now prints a failure line instead, in the same shape as the other failure
lines so a whole-unit sweep catches it, and `--allow-stub` overrides. It cost
an agent nine consecutive false "0 differing" readings on 2026-11-04; a
per-anchor `assert text != orig` in its own harness could not catch it,
because the anchor was never attempted.

WHAT THIS CANNOT SEE, and it has already cost one broken build: it compares
ONE FUNCTION'S words. It says nothing about the unit's .rodata. A C function
with a local array initialiser emits that initialiser into the unit's
.rodata, and if the same bytes are also pulled in by an INCLUDE_RODATA line
the unit gets them twice -- which happened with D_800200A8 and
func_800258C8, put 0x10 extra bytes ahead of the text, and moved every
function from on_sw_card_eof on by 0x10. Every per-function check here still
reported 0 differing; only `make build/main.bin` caught it. So a clean run of
this tool is a reason to build, not a substitute for building.

Usage:
    python3 tools/decomp/ovlverify.py <candidate.c> <func_8002xxxx> [more funcs]
    python3 tools/decomp/ovlverify.py --dump <func_8002xxxx>
"""
import argparse
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asmlib  # noqa: E402

PROJ = asmlib.PROJ
OVERLAYS = [
    ("ovl_main_80020000", 0x80020000, 0x80027E20),
    ("ovl_main_80400000", 0x80400000, 0x804089E0),
    # Town's text starts at 0x8008AC84, NOT the 0x8008AD90 the prologue
    # fingerprinting reported: four frameless leaf functions build no stack
    # frame and so cast no vote. See splat/town.bin.yaml.
    ("ovl_town", 0x8008AC84, 0x800CF720),
    # 0x800894A0, not the 0x80089588 this table carried until 2026-11-11:
    # dungeon's `asm` subsegment starts at file 0xa3d40, which is vram
    # 0x800894A0, and that is also its first glabel. The stale low bound made
    # overlay_for reject its first few functions outright, and once main.bin's
    # overlapping 0x80088760 overlay was added it would have mis-assigned
    # them instead -- silently, to another container.
    ("ovl_dungeon", 0x800894A0, 0x800DCE60),
    # main.bin's option-screen overlay, LAST on purpose: it loads at the same
    # 0x80088760 as town's and dungeon's, so its range overlaps both of theirs
    # and an address alone cannot say which unit a function belongs to. The
    # tie-break below prefers whichever candidate actually has a per-function
    # listing, and falls back to the FIRST match -- so keeping this entry last
    # leaves every pre-existing lookup resolving exactly as it did.
    # main.bin's option-screen overlay, CARVED into three units on 2026-11-11
    # so that each one's rodata starts where its jump table needs it (see
    # docs/matching-levers.md on `.align 3`). All three are last for the same
    # reason the single entry was: they overlap town's and dungeon's ranges.
    ("ovl_main_80088760", 0x800888C8, 0x80089608),
    ("ovl_main_80089608", 0x80089608, 0x8008A288),
    ("ovl_main_8008A288", 0x8008A288, 0x8008B074),
]
# Which container each overlay lives in. Both ovl_main_* overlays are in
# main.bin, so this cannot be derived from the name by splitting on "_".
CONTAINER = {
    "ovl_main_80020000": "main.bin",
    "ovl_main_80400000": "main.bin",
    "ovl_main_80088760": "main.bin",
    "ovl_main_80089608": "main.bin",
    "ovl_main_8008A288": "main.bin",
    "ovl_town": "town.bin",
    "ovl_dungeon": "dungeon.bin",
    # The carved second unit, 2026-11-20. WITHOUT THIS ENTRY the basename
    # falls through to town.bin.elf and the tool reports plausible nonsense
    # rather than failing -- the trap the module docstring opens with.
    "ovl_dungeon_800B45E0": "dungeon.bin",
    "ovl_dungeon_800B6AC4": "dungeon.bin",
    "ovl_dungeon_800C2824": "dungeon.bin",
    "ovl_dungeon_800CABA8": "dungeon.bin",
    "ovl_dungeon_800D50FC": "dungeon.bin",
}


# ------------------------------------------------------------------ dng units
#
# DUNGEON.BIN's other 116 code objects, carved 2026-11-22. They are NOT reached
# through OVERLAYS/`a = int(func.split("_")[1], 16)` above, because 47 of them
# load at 0x80170800 and 66 at 0x80024000 -- an address names a RAM SLOT here,
# not an object, so no range table could ever resolve one. Instead each object
# gets splat `symbol_name_format: <tag>_$VRAM`, so its functions are named
# `func_<tag>_<VRAM>` and THE NAME ITSELF says which unit owns it. `<tag>` is
# the unit's own suffix: ovl_dng_b01 -> b01, ovl_dng_b31f -> b31f.
TAGGED = re.compile(r"^func_([A-Za-z][A-Za-z0-9]*)_([0-9A-Fa-f]{8})$")
_DNG_UNITS = None


def dng_units():
    """{tag: unit} for every carved DUNGEON.BIN object, from csrc/."""
    global _DNG_UNITS
    if _DNG_UNITS is None:
        import glob as _glob
        _DNG_UNITS = {}
        for f in _glob.glob(os.path.join(PROJ, "csrc", "ovl_dng_*.c")):
            unit = os.path.splitext(os.path.basename(f))[0]
            _DNG_UNITS[unit[len("ovl_dng_"):]] = unit
    return _DNG_UNITS


def container_for(ovl):
    """Which container ELF/binary holds `ovl`."""
    if ovl in CONTAINER:
        return CONTAINER[ovl]
    if ovl.startswith("ovl_dng_"):
        return "dungeon.bin"
    raise SystemExit(f"no container known for {ovl}")


def known_unit(stem):
    """Is `stem` a unit name this tool can resolve a source file against."""
    return stem in CONTAINER or stem in dng_units().values()
ROW = re.compile(r"\s*/\* \w+ (\w+) ([0-9A-F]{8}) \*/\s+(.*)")


# The unit named by the source file this was invoked on, when that file is
# csrc/<overlay>.c. Set in main(); see overlay_for.
SRC_UNIT = None


def overlay_for(func):
    """Which split overlay holds `func`.

    THREE overlays load at 0x80088760 -- town's, dungeon's and main.bin's
    option screen -- so their address ranges OVERLAP and the address alone is
    never enough. Three signals, in descending order of trust:

    1. **The source file you passed.** `csrc/ovl_main_80089608.c` says the
       unit outright, and that is authoritative in a way an address cannot be.
       This matters most for a LANDED function: splat writes per-function
       listings only for stubs, so once a function lands its listing is gone
       at the next `make splat` and signal 2 has nothing to go on. Before this
       existed, re-measuring a landed function in a carved unit went looking
       in dungeon.bin.elf.
    2. **The per-function listing**, which splat writes under the owning
       unit's own directory. Decisive while the function is still a stub.
    3. **The first range that matches**, which is what this did when only one
       overlay loaded at 0x80088760.
    """
    # A TAGGED NAME RESOLVES BY NAME, NOT BY ADDRESS -- see TAGGED above.
    m = TAGGED.match(func)
    if m and m.group(1) in dng_units():
        return dng_units()[m.group(1)]
    a = int(func.split("_")[1], 16)
    cands = [name for name, lo, hi in OVERLAYS if lo <= a < hi]
    if not cands:
        raise SystemExit(f"{func} is in none of the split overlays")
    # Only trust the hint when the address agrees with it, so that a genuinely
    # wrong OVERLAYS range still surfaces instead of being papered over.
    if SRC_UNIT in cands:
        return SRC_UNIT
    # A CARVED UNIT'S NAME IS NOT AN OVERLAY NAME. `csrc/ovl_dungeon_800B45E0.c'
    # is one of six translation units making up ovl_dungeon, so SRC_UNIT is
    # never in `cands' for it and signal 1 goes silently unused -- which is how
    # func_800B51C8 came to be measured against build/town.bin.elf after its
    # pre-carve listing was deleted. Accept a SRC_UNIT that is a carved sibling
    # of a candidate: the prefix is the overlay, and the suffix is the address
    # the unit starts at.
    for n in cands:
        if SRC_UNIT and SRC_UNIT.startswith(n + "_"):
            return n
    if len(cands) > 1:
        import glob as _glob
        have = [n for n in cands
                if os.path.exists(os.path.join(PROJ, "asm", "nonmatchings",
                                               n, func + ".s"))
                # ...or under one of that overlay's carved units, which is
                # where splat puts it once the overlay is split.
                or _glob.glob(os.path.join(PROJ, "asm", "nonmatchings",
                                           n + "_*", func + ".s"))]
        if len(have) == 1:
            return have[0]
    return cands[0]


def listing(func):
    """The listing holding `func`: per-function if the overlay is `c`, else the
    overlay's single `asm` listing. A per-function listing can open with a
    migrated rodata block, but that uses `dlabel`, so the `glabel` scan below
    is unaffected."""
    ovl = overlay_for(func)
    per_fn = os.path.join(PROJ, "asm", "nonmatchings", ovl, func + ".s")
    if os.path.exists(per_fn):
        return per_fn
    # An overlay can be split across SEVERAL translation units, and then its
    # listings live under the unit's directory, not the overlay's --
    # overlay_for() maps an address range to ONE name and cannot know that.
    # ovl_town was carved into three units on 2026-11-03 and every function in
    # the carved range stopped resolving. Search the sibling unit directories
    # before giving up.
    import glob as _glob
    for cand in sorted(_glob.glob(os.path.join(
            PROJ, "asm", "nonmatchings", ovl + "_*", func + ".s"))):
        return cand
    whole = os.path.join(PROJ, "asm", ovl + ".s")
    if os.path.exists(whole):
        return whole
    return None


def rom_target(func):
    """[(word, "")] for `func`, taken from the REFERENCE BINARY.

    Why this exists: splat emits `asm/nonmatchings/<unit>/<func>.s` only for a
    function still carried by `INCLUDE_ASM`, and PRUNES it the next time it
    runs. So every already-landed function loses its listing, and on 2026-11-03
    `asm/nonmatchings/ovl_town*/` held 763 listings against 1,058 landed
    functions -- the whole-unit sweep in docs/town-sweep.md could verify ONE of
    the 618 definitions it collected, and because the recipe ends in
    `grep -v ' 0 differing'` the hard exit came out as EMPTY OUTPUT, which is
    indistinguishable from a clean sweep. Several reported clean sweeps were
    vacuous for that reason.

    The reference bytes do not need splat. `build/<container>.elf` carries every
    function's address and size, and its sections carry the vram->rom map in the
    LMA: .B000 is VMA 0x80088760, LMA 0xb000. Use the LMA, NOT `File off` --
    that is 0x28760 here and would read the wrong bytes.

    This is sound only while `make build/<container>` is byte-identical, since
    the ELF supplies the LAYOUT. That is the gate every landing already passes,
    and if it ever fails, make fails first and loudly.

    POSITIVE CONTROL, and re-runnable: for all 763 ovl_town functions that
    still had a listing, the words derived this way equalled the listing's
    words exactly -- 763 checked, 0 mismatches, 0 missing symbols.

    One asymmetry to know about: a listing carries TEXT, and report() uses it
    to decide which target words carry a relocation. The ROM carries only
    words, so this returns "" for every text and masking falls to the
    CANDIDATE's own reloc table alone. That errs in the safe direction -- a
    word relocated in the target but not in the candidate is a real difference
    and stays visible -- but the printed table has no target text column.
    """
    ovl = overlay_for(func)
    container = container_for(ovl)
    stem = container[:-4]
    elf = os.path.join(PROJ, "build", container + ".elf")
    ref = os.path.join(PROJ, "data", stem, container)
    if not os.path.exists(elf) or not os.path.exists(ref):
        raise SystemExit(
            f"no listing for {func} and no reference fallback: need both "
            f"{elf} and {ref}. Build the container first.")

    # The SYMBOL'S OWN SECTION, not the first section whose range contains
    # its address.
    #
    # WHY, and it produced silent garbage for a whole block before it was
    # caught on 2026-11-24. This used to find the address with `nm' and then
    # scan `objdump -h' for the first section with `vma <= addr < vma + sz'.
    # That is sound for town/main/slus, where sections do not overlap -- and
    # the docstring's 763-function positive control was run there. It is WRONG
    # for the carved DUNGEON.BIN: 115 of its 116 objects share the one RAM
    # window at 0x80170800, so the first matching section is almost never the
    # right object, and the fallback read another object's bytes. The symptom
    # was `func_b20_8017523C' reporting 14 words / 14 differing with target
    # words like 06C6AC3A that are not MIPS instructions at all, while the
    # candidate's were correct -- and dngland's regression guard turned that
    # into a refusal to land a good batch.
    #
    # `objdump -t' names the section per symbol, which disambiguates exactly.
    addr = size = sect = None
    for ln in subprocess.run(["mips64-linux-gnu-objdump", "-t", elf],
                             capture_output=True, text=True).stdout.splitlines():
        p = ln.split()
        # `8017523c g     F .ovl_dng_b20\t00000038 func_b20_8017523C'
        if len(p) >= 5 and p[-1] == func and "F" in p[1:3]:
            addr, sect, size = int(p[0], 16), p[-3], int(p[-2], 16)
            break
    if addr is None:
        raise SystemExit(f"no listing for {func}, and no such text symbol "
                         f"in {elf}")

    off = None
    for ln in subprocess.run(["mips64-linux-gnu-objdump", "-h", elf],
                             capture_output=True, text=True).stdout.splitlines():
        p = ln.split()
        if len(p) >= 6 and p[0].isdigit() and p[1] == sect:
            vma, lma = int(p[3], 16), int(p[4], 16)
            off = addr - vma + lma
            break
    if off is None:
        raise SystemExit(
            f"{func} at {addr:08X} is in no section of {elf}. If a build is "
            f"running concurrently, this file is half-written -- re-run once "
            f"it finishes rather than trusting the sweep.")

    with open(ref, "rb") as f:
        f.seek(off)
        blob = f.read(size)
    if len(blob) != size:
        raise SystemExit(f"{func}: reference {ref} is short at {off:#x}")
    return [(int.from_bytes(blob[i:i + 4], "little"), "")
            for i in range(0, size, 4)]


def target(func):
    """[(word, text)] for one function, out of its overlay listing -- or out of
    the reference binary when splat has pruned the listing. See rom_target."""
    path = listing(func)
    if path is None:
        return rom_target(func)
    out, inside = [], False
    for ln in open(path):
        if ln.startswith("glabel "):
            inside = ln.split()[1].strip() == func
            continue
        if ln.startswith("endlabel") and inside:
            break
        if not inside:
            continue
        m = ROW.match(ln)
        if m:
            out.append((int.from_bytes(bytes.fromhex(m.group(2)), "little"),
                        m.group(3).strip()))
    if not out:
        # The listing exists but does not hold this function -- e.g. a sibling
        # unit's file matched the glob. Fall back rather than dying.
        return rom_target(func)
    return out


RELOC = re.compile(r"%(?:hi|lo)\(|^(?:jal|j)\s+(?:func_|\.L)")


def norm(w, text, relocated):
    """Mask ONLY the fields the linker still has to fill in.

    An unresolved `jal` or `%hi`/`%lo` in a freshly assembled object reads 0,
    so comparing those raw reports every global access as wrong. But masking
    every i-type immediate, which this did at first, also hides REAL
    displacement differences: func_800240EC came back "1 differing" when its
    cursor started at p + 0x260 with displacement 0 against the target's p
    with displacement 0x260 -- every load and store differed and only the
    `addiu`-against-`addu` showed. So the mask is now driven by whether that
    particular word carries a relocation, taken from the candidate object's
    own reloc table and from the target listing's `%hi`/`%lo`/symbolic-target
    text.
    """
    if not relocated:
        return w
    op = w >> 26
    if op in (2, 3):
        return 0x0C000000 if op == 3 else 0x08000000
    return w & 0xFFFF0000               # lui / i-type: drop the imm16


def report(func, got, gotrel, tgt, masked):
    gw = [w for _, w, _ in got]
    tw = [w for w, _ in tgt]
    if masked:
        # A pair is masked when EITHER side carries a relocation: the
        # candidate's comes from objdump's reloc table, the target's from the
        # listing text splat wrote.
        trel = [bool(RELOC.search(t)) for w, t in tgt]
        grel = [a in gotrel or bool(RELOC.search(t)) for a, w, t in got]
        n = max(len(gw), len(tw))
        rel = [(grel[i] if i < len(grel) else False)
               or (trel[i] if i < len(trel) else False) for i in range(n)]
        gc = [norm(w, t, rel[i]) for i, (_, w, t) in enumerate(got)]
        tc = [norm(w, t, rel[i]) for i, (w, t) in enumerate(tgt)]
    else:
        gc, tc = gw, tw
    diff = sum(1 for i in range(max(len(gc), len(tc)))
               if (gc[i] if i < len(gc) else None)
               != (tc[i] if i < len(tc) else None))
    print(f"{func}: target {len(tw)} words, candidate {len(gw)} words, "
          f"{diff} differing ({'masked' if masked else 'raw'})")
    print(f"{'':4s} {'candidate':>9s} {'target':>9s}  "
          f"{'candidate text':38s} target text")
    for i in range(max(len(gw), len(tw))):
        g = gw[i] if i < len(gw) else None
        t = tw[i] if i < len(tw) else None
        same = ((gc[i] if i < len(gc) else None)
                == (tc[i] if i < len(tc) else None))
        gt = got[i][2] if i < len(got) else ""
        tt = tgt[i][1] if i < len(tgt) else ""
        print(f"{i:4d} {('%08X' % g) if g is not None else '--------':>9s} "
              f"{('%08X' % t) if t is not None else '--------':>9s}  "
              f"{gt:38s} {tt}" + ("" if same else "   <<<"))
    return diff


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", nargs="?")
    ap.add_argument("funcs", nargs="*")
    ap.add_argument("--dump", metavar="FUNC",
                    help="print one target function and exit")
    ap.add_argument("--G", type=int, default=0,
                    help="cc1psx -G (default 0, which is what the overlays are)")
    ap.add_argument("--raw", action="store_true",
                    help="compare raw words, without masking unresolved fields")
    ap.add_argument("--allow-stub", action="store_true",
                    help="measure even a function still carried by INCLUDE_ASM "
                         "in SRC (the result is the stub against itself)")
    args = ap.parse_args()

    if args.dump:
        for i, (w, t) in enumerate(target(args.dump)):
            print(f"{i:4d} {w:08X}  {t}")
        return

    stem = os.path.splitext(os.path.basename(args.src or ""))[0]
    if known_unit(stem):
        global SRC_UNIT
        SRC_UNIT = stem
    if not args.src or not args.funcs:
        ap.error("need a candidate .c and at least one function name")

    # The COMPILER comes from the unit too, not just the -G: main.bin's
    # 0x80400000 twin is built by tools/psx272gcc and everything else by
    # tools/cdkgcc. Same silent-failure shape as a wrong -G -- see
    # asmlib.cc1_for_unit.
    # AND THE SAME TRAP ONE LEVEL UP: this picks the compiler from the FIRST
    # name, so an unclassifiable first name killed the run before the loop's
    # per-name guard could report anything -- ZERO rows printed for a long list,
    # with the traceback on stderr where a `| tail' hides it. The agent that
    # found it had `D_lo20_80025BD4' first after sorting its 118 names, and only
    # noticed because it asserted rows == names.
    #
    # Classifying the whole list and using the first name that works is right
    # rather than merely safe: every name in one run belongs to one unit, so any
    # classifiable name picks the same compiler.
    _unit = None
    for _f in args.funcs:
        try:
            _unit = overlay_for(_f)
            break
        except Exception:
            continue
    if _unit is None:
        print("none of the %d name(s) given can be classified to an overlay -- "
              "ovlverify needs at least one `func_<tag>_<8hex>'. A merged "
              "symbol's parts and __asm__ aliases have none; measure that "
              "symbol with pairverify.py." % len(args.funcs))
        return 2
    words, relocs = asmlib.build(args.src, gasG=0, cflags=(f"-G{args.G}",),
                                 unit=_unit)
    # Recover each function's extent from the object's symbol table: objdump
    # gives one flat .text, so the candidate has to be cut at the symbols.
    # asmlib.procdir(), NOT asmlib.SP: e6ff081 moved compile intermediates
    # into a private per-process mkdtemp so concurrent measurements of the
    # same unit could not clobber each other's .s/.o. This line kept building
    # the OLD path, so `nm' read nothing, `syms' came back empty and EVERY
    # function reported "not defined in <src>" whatever its body -- i.e. the
    # fix for one silent wrong answer introduced another. Caught by the f644b
    # agent within the hour. procdir() is per process and this runs in the
    # same process as asmlib.build above, so it names the object just built.
    o = os.path.join(asmlib.procdir(),
                     os.path.splitext(os.path.basename(args.src))[0] + ".o")
    syms = {}
    for ln in subprocess.run(["mips64-linux-gnu-nm", "-n", o],
                             capture_output=True, text=True).stdout.split("\n"):
        m = re.match(r"([0-9a-f]+) [Tt] (\S+)", ln)
        if m:
            syms[m.group(2)] = int(m.group(1), 16)
    # THE DOCSTRING'S "ONE FALSE POSITIVE" IS NOW AN ERROR, because
    # documenting it was not enough. On 2026-11-04 an agent dropped a name
    # from its merge script's list and kept probing that name with the same
    # script: the merge silently left the INCLUDE_ASM in place, the stub's own
    # assembly defined the symbol in the object, and this tool reported
    # "20 words, 20 words, 0 differing" for NINE consecutive spellings. It
    # believed it had landed the function. Re-measured properly those nine are
    # 21-24 words and 15-20 differing.
    #
    # Its own per-anchor `assert text != orig` could not catch it, because the
    # anchor was never attempted -- so the guard belongs HERE, once, rather
    # than in every agent's harness.
    try:
        src_txt = open(args.src, encoding="utf-8", errors="replace").read()
    except OSError:
        src_txt = ""
    total = 0
    for f in args.funcs:
        # A NAME overlay_for() CANNOT CLASSIFY USED TO KILL THE WHOLE RUN. It
        # does `int(func.split("_")[1], 16)' as its last resort, which raises
        # ValueError on any name that is not `func_<tag>_<8hex>' -- a
        # `D_lo20_80026690' part of a merged symbol, or an `__asm__' alias
        # spelled `..._2' / `..._f'. The exception propagated out of the loop,
        # so every name AFTER it was silently never measured.
        #
        # An agent hit this on 2026-11-26: its gate printed FOUR ROWS FOR 114
        # NAMES and would have read as a pass. It only noticed because it had
        # asserted rows == names, which is the habit this whole file keeps
        # teaching. Reported per name now, and the loop goes on.
        try:
            overlay_for(f)
        except Exception as exc:
            print(f"{f}: CANNOT CLASSIFY -- {type(exc).__name__}: {exc}. "
                  f"ovlverify needs a `func_<tag>_<8hex>' name; a merged "
                  f"symbol's part or an __asm__ alias has none, so measure "
                  f"that symbol with pairverify.py instead. SKIPPED, and the "
                  f"remaining names were still measured.")
            total += 1
            continue
        if not args.allow_stub and re.search(
                r'INCLUDE_ASM\("[^"]*",\s*%s\s*\)' % re.escape(f), src_txt):
            # THIS MESSAGE USED TO CONTAIN THE LITERAL "0 differing", which
            # is the exact string a gate greps for to count a passing row. A
            # refusal that reads as a pass to `grep " 0 differing"' is a
            # footgun, so the number is gone from the wording. (It is not what
            # bit me on 2026-11-26 -- that was a name list built from
            # definitions, which omits a stub entirely -- but it would have.)
            print(f"{f}: STILL AN INCLUDE_ASM STUB in {args.src} -- refusing "
                  f"to measure it, because a stub assembles the listing's own "
                  f"bytes and compares EQUAL TO ITSELF. Merge the body first, "
                  f"or pass --allow-stub.")
            total += 1
            continue
        if f not in syms:
            print(f"{f}: not defined in {args.src}")
            total += 1
            continue
        lo = syms[f]
        later = sorted(v for v in syms.values() if v > lo)
        hi = later[0] if later else max(a for a, _, _ in words) + 4
        body = [(a, w, t) for a, w, t in words if lo <= a < hi]
        # A FUNCTION WHOSE TARGET CANNOT BE RESOLVED MUST NOT END THE RUN.
        # This used to SystemExit out of the middle of a whole-unit sweep, and
        # the recipe's own `grep` then showed a SHORT list with no failures in
        # it -- which reads exactly like a clean sweep. That is the same defect
        # as the one the reference-binary fallback was added to fix, one level
        # down, and it bit on 2026-11-03: an agent's sweep reported
        # "verified-clean=327" with an empty failure list because a PARALLEL
        # `make build/town.bin` was rewriting build/town.bin.elf at that
        # instant, so one address fell in no section of the half-written file.
        # Report it as a failure, in the same shape as the other failure lines,
        # and carry on through the remaining names.
        try:
            tgt = target(f)
        except SystemExit as e:
            print(f"{f}: NO TARGET -- {e}")
            total += 1
            print()
            continue
        total += report(f, body, relocs, tgt, not args.raw)
        print()
    sys.exit(1 if total else 0)


if __name__ == "__main__":
    main()
