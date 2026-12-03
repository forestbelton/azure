# Uncarved code in DUNGEON.BIN and TOWN.BIN (2026-12-02)

> ## *** THREE CLAIMS BELOW ARE WRONG. READ THIS FIRST. ***
>
> Corrected 2026-12-02 by the carve agent, each verified by me afterwards.
> The sections below are kept because their *measurements* stand; three of my
> *inferences* do not.
>
> **1. `func_8003F6D4` IS NOT THE READ PRIMITIVE. It is a two-word request
> packer**, four lines at `csrc/unk_12DEC.c:100`:
> `arg2[0] = (arg1 & 0x7FFFFF) | (arg0 << 23); arg2[1] = arg3;`
> It reads nothing. The real submit is **`func_8003E4FC(6, packet, 0)` — 52
> call sites**, and many pass packets the packer never built: static packet
> tables in `slus_006.14` (`&D_80080C50`, `D_8006CE44[kind].unk_04`,
> `D_8006E6F4[]`, `D_8006E704[]`) and packets filled at runtime from overlay
> data. So **"22 sites, closed enumeration" is false.** I inferred the
> primitive from the fact that a known loader *calls* it and never read its
> body. The closed enumeration is over `func_8003E4FC(6, …)`, and part of it
> is only resolvable by decoding static data.
>
> **2. "The third family, confirmed two independent ways" is wrong — row 5 is
> DATA.** `ovl_dng_lo16.c:508` reads the low-RAM *data* window under lo16's
> code base; lo16 works it as `b = (u8 *)0x80010000` / `*(u16 *)(b + 0x3714)`.
> `codemap` pins **no delta anywhere** in `0x4C0000..0x510000`. My "agreement"
> came from reading codemap's **load-address band summary** line — which spans
> first-to-last object in a band — as if it were a contiguous coverage set.
> The actual runs are `0x29F800..0x2AA800`, `0x51B000`, `0x51C800..0x526000`,
> and **zero of them cover `0x4C3800`.** A summary span is not a coverage set;
> this is the brief's own "a derived figure is a claim too", and I presented it
> as the gold standard of conclusiveness.
>
> **3. The "17 uncarved objects" are ONE.** Read by **delta** rather than by
> load-address band: 6 rows are `ovl_dungeon` itself (pinning
> `0xa3000..0xf7700` scores 456/456 at that delta), 1 is `ovl_dng_lo16`, 2 are
> `ovl_dng_lo20`, 5 are the carved `ovl_dng_s*` family, 2 are a **byte-identical
> second copy of `ovl_dng_lo16`** at file `0x51e800` (0 differences over 38,288
> bytes, and the identity runs `0x200000` further — two megabytes mastered
> twice), and 1 is the dead `0x7804..0xbdd4` head block. **Zero genuinely new
> objects came from codemap.** The one real find came from the loader side.
>
> **WHAT THE ACTUAL BUG WAS.** `dungeon_objects.py`'s docstring names *both*
> fixed resources of `func_800A0B94` — `a == 0x31` **and** `a == 0x38` — but
> its `fixed()` at line 162-165 builds only one `Obj`, the `a == 0x31` branch.
> **`a == 0x38` was enumerated and then dropped.** It is the largest single
> object in the container, `0x24` sectors = `0x12000` bytes, four times a bank,
> and it is now carved as `ovl_dng_a38` (125 functions, 13,983 words).
>
> The method that worked was therefore **neither** of the two I wrote up: not
> codemap's sweep, and not my packer enumeration. It was reading the already-
> decompiled loader's own branches and noticing the tool had dropped one.

The project reached 6839/6839 with all four containers byte-identical. That is
100% of the functions splat has **carved**, and it is not a statement about the
images. This file records what is still outside the carve, how it was found,
and why the previous carve did not see it.

## Why the dungeon carve missed it — it traded recall for precision

`tools/decomp/dungeon_objects.py`, in its own docstring: *"Every code object in
DUNGEON.BIN, **enumerated from the loaders that read it** ... This tool does not
search."* Its recall is bounded by **two** functions:

* `func_800A0B94` (`csrc/ovl_dungeon_8009F644.c`) — the per-slot banks
* `func_800A982C` (`csrc/ovl_dungeon_800A4B88.c`) — the 0x80024000 objects

Code loaded by any other mechanism is invisible to it **by construction**. The
same docstring records that it deliberately replaced `codemap.py`, which *does*
search but returned a bound ("at most 118") instead of a count. So attempt #2
was conclusive *relative to those two loaders*, not relative to the image —
and that is the whole failure. Attempt #1 failed differently and worse:
`codemap.py`'s docstring records that the earlier prologue-vote method had
dungeon.bin "documented as holding exactly one code overlay when it holds about
two hundred".

**The fix is to run both and reconcile**: the search for recall, the loader
enumeration for precision. Neither alone is sufficient, and the project owns
both tools.

## What the search finds (raw output: docs/codemap-dungeon-2026-12-02.txt)

`codemap.py data/dungeon/dungeon.bin` → **212 linked objects**. 195 are in the
`0x8014/15/16` slot bands (the two carved families plus their relinked copies).
**17 are not**, and these are the uncarved ones:

| file range | load address | internal targets |
|---|---|---|
| 0x0008000..0x0008800 | 0x80085760..0x8008BF60 | 2 |
| 0x00A1800..0x00A7800 | 0x80086F60..0x80092F60 | 13 |
| 0x00A9000..0x00C4800 | 0x8008E760..0x800AFF60 | 56 |
| 0x00C6800..0x00D3800 | 0x800ABF60..0x800BEF60 | 27 |
| 0x00DD000..0x00E8800 | 0x800C2760..0x800D3F60 | 24 |
| 0x00E9800..0x00E9800 | 0x800CEF60..0x800D4F60 | 1 |
| 0x00F1000..0x00F6800 | 0x800D6760..0x800E1F60 | 12 |
| 0x029F800..0x02AA800 | 0x80012800..0x80023800 | 23 |
| 0x051B000..0x051B000 | 0x80012800..0x80018800 | 1 |
| 0x051C800..0x0526000 | 0x80014000..0x80023800 | 20 |
| 0x182B000..0x182B800 | 0x80020000..0x80026800 | 2 |
| 0x182D000..0x1832800 | 0x80022000..0x8002D800 | 12 |
| 0x1975000..0x1978800 | 0x80020800..0x8002A000 | 8 |
| 0x197B800..0x197E800 | 0x80021000..0x8002A000 | 7 |
| 0x199F000..0x19A2800 | 0x80020800..0x8002A000 | 8 |
| 0x19C9000..0x19CC800 | 0x80020800..0x8002A000 | 8 |
| 0x19DB000..0x19DF000 | 0x80020800..0x8002A800 | 9 |

These load at `0x8008`–`0x800E` and `0x8001`–`0x8002`: **main-RAM resident
addresses, not dungeon slot windows.** That is exactly why two dungeon-slot
loaders never named them.

## Independent corroboration, and the copies that are NOT missing code

A relocation-masked dedup of every code-bearing `bin` region against all carved
dungeon code (`lui`/`addiu`/`j`/`jal` and every load-store offset masked, so a
relinked copy still matches):

* ~45 regions of ~150 KB each match carved code at **46–98%**. These are the
  relinked copies `dungeon_carve.py` deliberately leaves as `bin` ("ONLY ONE
  COPY OF EACH OBJECT IS CARVED"). **Not missing code. Do not decompile them.**
* Four regions match at **0–5%** while containing code, and their file offsets
  are exactly where the 17 objects above live: `0x00000000..0x000A3D40`,
  `0x002AC590..0x00995000`, `0x010D0470..0x01271000`,
  `0x0134EF00..0x01829800`.

## TOWN.BIN

The `bin, assets` region at `0x20b000..0x9fb000` (8,323,072 bytes) holds
**43 code clusters totalling 688,404 bytes, with 4,281 `jr $ra` and 2,907
matching prologues**. It is not a copy of anything decompiled: 0 of 44 carved
slices verbatim, and 10 of 166 relocation-masked windows (the incidental rate).
The yaml note above that segment is accurate about what the region *isn't* —
no image blob, sound bank or sequence — because an asset inventory does not
look for functions. Its sector count also covers 2,773 sectors (5.4 MB) of a
4,064-sector (8.3 MB) region.

`strings` finds 113 `FNO_*` symbols there (`FNO_change_map`,
`FNO_akichi_vivian_chk`, `FNO_baken_uriba`) plus `func_town_map_{set,del,reset}`
— **game symbol names, which the shipped images do not carry.**

## Classifier: precision and recall

Validated against controls *inside these images*:

| | frame-paired | branch closure |
|---|---|---|
| known real code (carved, byte-exact) | 97.3%, 99.4% | 100% |
| known data (image-blob region) | **0.0%** | — |
| town `assets` clusters | 92–100% | 100% on most |
| dungeon candidates | 98.8% | 97–99% |

Frame pairing — `addiu $sp,-N` matched by `addiu $sp,+N` immediately before
`jr $ra`, same N — is the discriminator. Opcode validity is not: data decodes
as plausible MIPS constantly and still pairs at 0%.

`codemap.py`'s **function-start test is stronger still**: a `jal` inside a
linked object targeting that object must land exactly two words after an
`0x03E00008`, because cc1psx emits functions back to back. On the known dungeon
overlay that scores 453 of 453 (100%) against 4% for the runner-up.

**Known recall gaps**: leaf functions have no stack frame, so pairing cannot see
them (`dungeon_carve.py` already documents nine objects that open with one); a
region holding a single small function is below the ≥2 `jr $ra` floor; and
compressed code does not decode at all. Scanning every non-`c` segment type
found **no** code in any `data` or `rodata` segment in either image.

## Status of the other two images

`slus_006.14` — one unsplit region, 176,128 bytes, **`jr $ra`: 0, prologues: 0**.
`main.bin` — nine unsplit regions, 2,449,276 bytes, **`jr $ra`: 0** in every one.
Both are finished in the strong sense.

---

# The method for attempt #3: enumerate the READ PRIMITIVE's callers

Found 2026-12-02. This is the recall driver the previous two attempts lacked,
and it is a **closed enumeration over decompiled C**, not a search.

Every disc read in this game goes through one primitive:

    func_8003F6D4(nsec, dest, queue, lba)

`func_800A0B94` calls it as `func_8003F6D4(w, t, D_800E58A8, n)`. So **every
caller of `func_8003F6D4` is a loader**, and the whole codebase is decompiled,
so the list is enumerable rather than guessable:

    grep -rn "func_8003F6D4(" csrc/

**22 call sites in 14 files.** Excluding the prototype declarations, the real
load sites include at least these — and `dungeon_objects.py` used TWO of them:

| file | call | status |
|---|---|---|
| `ovl_dungeon_8009F644.c` | `func_8003F6D4(w, t, D_800E58A8, n)` | carved (loader #1) |
| `ovl_dungeon_800A4B88.c` | `func_8003F6D4(0xC, q, D_800E58B0, t)` | carved (loader #2) |
| **`ovl_dng_lo16.c`** | **`func_8003F6D4(0xC, 0x80010000, buf, n * 12 + 0x399D)`** | **NOT carved** |
| **`ovl_dng_lo16.c`** | **`func_8003F6D4(1, (s32)b, buf, n + 0x3F5E)`** | **NOT carved** |
| `unk_154BC.c` | `func_8003F6D4(k, arg1, D_800814F0, n)` | not examined |
| `unk_154BC.c` | `func_8003F6D4(0x11, arg1, D_800814F8, n)` | not examined |
| `unk_19434.c` | `func_8003F6D4(0x10, 0, (s32 *)&buf, addr)` | not examined |
| `unk_12DEC.c` | 3 sites, `(p->unk_00 & 0x7FFFFF) + (i << 11)` | generic streamer |

## LBA → file offset, and it is verified

dungeon.bin begins at **LBA 12310**:

    file_offset = (lba - 12310) * 2048

Checked against the documented anchor: the overlay load table at `0x80080C40`
reads LBA 12636 for dungeon.bin+0xa3000, and the formula returns exactly
`0xA3000`. The arithmetic is sound.

## The third family, confirmed two independent ways

`ovl_dng_lo16.c:508`, guarded by `if (D_80082E60.unk_0B >= 0x12)` with
`n = D_80082E60.unk_0B - 0x12`:

    func_8003F6D4(0xC, 0x80010000, buf, n * 12 + 0x399D);

Twelve sectors — `0x6000` bytes, one banked overlay slot — loaded to
**`0x80010000`**, at file offsets:

| n | LBA | file offset |
|---|---|---|
| 0 | 14749 | 0x04C3800 |
| 1 | 14761 | 0x04C9800 |
| 2 | 14773 | 0x04CF800 |
| 10 | 14869 | 0x04FF800 |

**`codemap.py`, which knows nothing about loaders, independently reports an
object band at `0x8001????` over file `0x029F800..0x0526000`.** The loader's
predicted offsets fall inside it. Two methods with no shared assumptions
agreeing is what "conclusive" should mean here.

## Why this gives precision AND recall

* **Recall** — the loader list is closed. Code can only come off the disc
  through `func_8003F6D4`, every caller is visible in decompiled C, and each
  one's LBA formula is readable. Nothing can hide behind an unknown entry
  point, which is exactly how two loaders became "all of them".
* **Precision** — each predicted site is then confirmed by `codemap.py`'s
  function-start test (453/453 vs 4% for the runner-up on a known overlay) and
  by frame pairing (97–99% on known code, 0.0% on known data). A predicted site
  that fails those is a data read, not code.

## Still to do

1. Walk all 22 call sites, record each LBA formula and its `n` range, and
   convert to file offsets. That is the complete load map.
2. Reconcile against `codemap.py`'s 212 objects. Every codemap object should
   have a loader; every loader site should have codemap support. **Disagreement
   in either direction is the finding.**
3. Only then carve. Boundaries come from the loader (`nsec` gives the exact
   size), not from sector-granular scan hits — `0x00F1000` is mid-function,
   which is why the scan's "first hit" is not an object start.
4. **The 17 objects load into main RAM (`0x8008`-`0x800E`, `0x8001`-`0x8002`),
   overlapping main.bin.** They need their own `exclusive_ram_id`;
   `dungeon_carve.py` documents that getting this wrong produced hundreds of
   undefined `.L` symbols via splat's cross-id fallback. Its rule is two ids,
   one per RAM space — this needs a third.

---

# TOWN.BIN: the same method, and the numbers are worse

Everything above about the read primitive applies unchanged — town.bin's code
comes off the disc through the same `func_8003F6D4`. What differs is the
starting point and the scale of the gap.

## town.bin is carved almost not at all

    splat coverage:  c: 281 KB (1.67%)   bin: 16 MB (97.21%)

**One** `code` segment (`ovl_town`, vram `0x80088760`) with three `c`
subsegments: `0xd524`, `0x41444`, `0x41c90`.

`codemap.py data/town/town.bin` → **51 linked objects** (raw output:
`docs/codemap-town-2026-12-02.txt`). So 51 detected against 3 carved.

## The six load-address bands, and where they sit

| band | objects | file range | vs the `assets` region | LBA range |
|---|---|---|---|---|
| `0x8001????` | **41** | 0x02A8800..0x08D9000 | INSIDE | 4438..7607 |
| `0x806f????` | 5 | 0x07F0000..0x083F000 | INSIDE | 7141..7299 |
| `0x8070????` | 1 | 0x07F8000..0x07FE000 | INSIDE | 7157..7169 |
| `0x8011????` | 1 | 0x08E6800..0x08F1800 | INSIDE | 7634..7656 |
| `0x8008????` | 2 | 0x0008000..0x003F800 | outside | 3093..3204 |
| `0x800b????` | 1 | 0x003D800..0x0056000 | outside | 3200..3249 |

**48 of the 51 objects are inside the `bin, assets` region** at
`0x20b000..0x9fb000`. That is the same region whose yaml note concludes
"dev-machine residue in reserved space" — accurate about assets, silent about
code, because an asset inventory does not look for functions.

The three outside it are in the carved overlay's own neighbourhood
(`ovl_town` is vram `0x80088760`, and `0x8008????`/`0x800b????` is that band),
so they are probably the carved overlay plus adjacent objects.

## LBA conversion for town.bin

`docs/town-map.md` line 11: town.bin maps to an absolute LBA as

    lba = 3077 + offset / 0x800

so town.bin spans **LBA 3077..11324**. Any `func_8003F6D4` call site whose
LBA falls in that window reads town.bin. Of the 22 call sites, the two dungeon
loaders and both `ovl_dng_lo16.c` sites are ruled out by their LBAs
(0x399D/0x3F5E → LBA 14749+/16222+, inside dungeon.bin's 12310..25891). **The
open candidates for town are the variable-LBA sites**: `unk_154BC.c` (two),
`unk_19434.c` (one) and `unk_12DEC.c` (three, the generic
`(p->unk_00 & 0x7FFFFF) + (i << 11)` streamer). Those have not been read.

## *** THE DEVKIT FINDING, AND IT MAY SAVE THE WORK ***

**`0x806f????` and `0x8070????` are past the retail 2 MB limit.** A retail PSX
has RAM to `0x801FFFFF`; `0x806F0000` is only addressable in the **8 MB devkit
window**. Those **6 objects cannot run on retail hardware.**

That matches the region's own evidence exactly: the yaml note records it opens
with a PSY-Q debugger CONFIGURATION FILE whose directives `#readram0` /
`#writeram0` cover **8 MB of RAM**. And `strings` there finds 113 `FNO_*`
symbols plus `func_town_map_{set,del,reset}` — **symbol names the shipped
images do not carry**, which is what a debug build leaves behind.

So before decompiling anything here, decide whether dev-only code is in scope.
`main.bin` already has precedent for this: the project carries a dead
`0x80400000` twin that needed its own compiler (`tools/psx272gcc`), so
dev-build artefacts are a known category here, not a surprise.

**The 41 objects at `0x8001????` are the ones that matter** — low RAM, retail
addressable, and the largest block of genuinely uncarved code in the project.

## *** THE TOWN RECIPE BELOW IS SUPERSEDED. CORRECTED VERSION FIRST. ***

Steps 1-2 of the old recipe named the wrong enumeration: `func_8003F6D4` is a
packer, not the read primitive (see the banner at the top of this file). The
recall driver for town is the same as for dungeon: **`func_8003E4FC(6, packet,
0)`, 52 sites**, plus the static packet tables in `slus_006.14`, which the
packer-based grep cannot see at all.

### What the static table says about town

Decoded from slus (`vram = file + 0x8002C800`), the overlay descriptors at
`0x80080C38`:

| kind | packet vram | nsec | dest | LBA | container | file |
|---|---|---|---|---|---|---|
| 1 | `0x80080C38` | `0x116` (278) | `0x80088760` | 3099 | **town** | `0x00B000..0x096000` |
| 2 | `0x80080C40` | `0xBB` (187) | `0x80088760` | 12636 | dungeon | `0x0A3000..0x100800` |
| 3 | `0x80080C48` | `0x0E` | `0x80088760` | 1884 | neither (LBA < 3077) | — |
| — | `0x80080C50` | `0x85` (133) | `0x80176800` | 280 | neither | — |

**Kind 1 is the town overlay itself**: 278 sectors at LBA 3099, file
`0x00B000..0x096000`. That is the region whose three `c` subsegments
(`0xd524`, `0x41444`, `0x41c90`) are already carved.

### *** AND HERE IS THE MEASUREMENT THAT MATTERS: 38 OF THE 43 CODE CLUSTERS
### *** IN THE `assets` REGION ARE READ BY NOTHING IDENTIFIED.

Every known town read site resolved to a file range and intersected against
the 43 clusters (which span `0x026E398..0x08EE4BC`):

* the town overlay descriptor covers `0x00B000..0x096000` — **below every
  cluster**, since the first begins at `0x026E398`;
* `unk_154BC`'s two town branches (LBA `0x1B8D`/`0x1BA7`, stride 43 sectors)
  cover `0x07C4000..0x07EF000` and onward;
* **result: 5 of 43 clusters intersect a known read. 38 do not.**

**This has two readings and I am not going to pick one for you.**

1. **Dev residue the retail game never loads.** Supported by: 6 objects at
   `0x806f`/`0x8070`, **past the retail 2 MB limit** and only addressable in
   the 8 MB devkit window; the region opening with a PSY-Q debugger config
   whose `#readram0`/`#writeram0` span 8 MB; 113 `FNO_*` symbols plus
   `func_town_map_{set,del,reset}` that the shipped images do not carry; and
   now, no descriptor reading 38 of the 43.
2. **An incomplete enumeration.** 38 unexplained clusters is also exactly what
   a partial loader list looks like. I resolved **17** read sites of the 52,
   `unk_154BC`'s `arg0` range is bounded by nothing I read, and the runtime-
   descriptor sites (`unk_19434.c`, `unk_12DEC.c`, `unk_176B8.c`,
   `unk_1AF38.c`, `unk_1C540.c`, `unk_264E0.c`, `ovl_town.c`) are unresolved.

**What would distinguish them:** walk all 52 `func_8003E4FC(6, …)` sites to a
resolved LBA or an explicit "runtime, unresolvable", then re-run this
intersection. If the 38 are still uncovered with the enumeration closed, the
dev-residue reading is established rather than merely supported. Note also
that the 5 clusters which *are* covered sit inside `unk_154BC`'s reads, which
the dungeon side showed to be **map records, not code** — so either those five
are not real code, or the records carry code, and that is worth settling on
its own.

## SUPERSEDED Recipe for town.bin, in order

1. **Read the four variable-LBA call sites** (`unk_154BC.c` ×2,
   `unk_19434.c`, `unk_12DEC.c` ×3) and derive each LBA formula. Any that
   lands in 3077..11324 is a town loader.
2. **Reconcile against codemap's 51 objects.** Every object should have a
   loader; every town-range loader should have codemap support. Disagreement
   either way is the finding.
3. **Classify each object retail vs devkit** by its load address against
   `0x80200000`. Devkit-only is a scope decision, not a work item.
4. **Carve boundaries from the loader's `nsec`**, never from codemap's
   sector-granular "first hit" — on dungeon, `0x00F1000` turned out to be
   mid-function.
5. `textbin` is **not** the right transition here, unlike dungeon's 45 copies:
   the clusters are 688,404 bytes of code inside an 8,323,072-byte region, so
   typing the whole region as `.text` would be false. Carve the clusters.

---

# The loader table, as far as it has been read (2026-12-02)

`file = (lba - base) * 2048`, base **3077** for town.bin (span LBA 3077..11324)
and **12310** for dungeon.bin (span 12310..25891). Step is `nsec_stride * 2048`.

## *** `csrc/unk_154BC.c` READS BOTH CONTAINERS, BRANCHING ON ITS `arg0` ***

This is why it was never counted as a dungeon loader — it looks like a town
loader. Two call sites, each with a three-way LBA:

```
site 1   func_8003F6D4(k, arg1, D_800814F0, n),  k = 0x1A
    arg0 >= 0x3A :  n = (arg0 - 0x3A) * 43 + 0x1B8D    -> TOWN
    arg0 <  0x3A :  n = (arg0 - 1)    * 43 + 0x56D6    -> DUNGEON

site 2   func_800437A4, nsec 0x11
    arg0 == 0x38 :  n = 0x426D                         -> DUNGEON
    arg0 >= 0x3A :  n = (arg0 - 0x3A) * 43 + 0x1BA7    -> TOWN
    arg0 <  0x3A :  n = (arg0 - 1)    * 43 + 0x56F0    -> DUNGEON
```

| loader | base LBA | nsec | container | file offset | step |
|---|---|---|---|---|---|
| `unk_154BC` s1 `arg0<0x3A` | 0x56D6 | 0x1A | dungeon | 0x1360000 | 0x15800 |
| `unk_154BC` s2 `arg0<0x3A` | 0x56F0 | 0x11 | dungeon | 0x136D000 | 0x15800 |
| `unk_154BC` s2 `arg0==0x38` | 0x426D | 0x11 | dungeon | 0x092B800 | — |
| `unk_154BC` s1 `arg0>=0x3A` | 0x1B8D | 0x1A | **town** | 0x07C4000 | 0x15800 |
| `unk_154BC` s2 `arg0>=0x3A` | 0x1BA7 | 0x11 | **town** | 0x07D1000 | 0x15800 |
| `ovl_dng_lo16.c:508` | 0x399D | 0x0C | dungeon | 0x04C3800 | 0x6000 |
| `ovl_dng_lo16.c` 2nd | 0x3F5E | 0x01 | dungeon | 0x07A4000 | 0x800 |
| `ovl_dungeon_8009F644.c` | per `docs/dungeon-map.md` | 0xC/0x18/0x24 | dungeon | carved | — |
| `ovl_dungeon_800A4B88.c` | `(a-1)*12 + 0x607F` | 0xC | dungeon | carved | — |

**Every one of the five newly-derived dungeon bases lands inside one of the
five regions still typed `bin`** — `0x04C3800`, `0x07A4000` and `0x092B800` in
`0x02AC590..0x0995000`; `0x1360000` and `0x136D000` in `0x134EF00..0x1829800`.
Independent confirmation that those regions are where the uncarved code is, and
that `textbin` was correctly withheld from them.

**Both town bases land inside the `bin, assets` region** (`0x20b000..0x9fb000`):
`0x07C4000` and `0x07D1000`, adjacent to codemap's devkit band at
`0x07f0000..0x083f000` and inside its `0x8001????` band at
`0x02a8800..0x08d9000`.

## Two cautions on these formulas

1. **`arg0`'s range is not bounded here.** Site 1's dungeon branch is
   `(arg0 - 1) * 43`, so the family runs as far as `arg0` does, and banks past
   the end of a real family hold texture records rather than code. Apply
   `dungeon_objects.py`'s membership test per predicted bank — the head word
   must be a pointer into the object's own load window, at a word that is
   `addiu $sp, $sp, -N` — rather than trusting the formula's range.
2. **`dest` is a caller-supplied parameter (`arg1`), not a constant**, unlike
   the two carved loaders. Load addresses must be traced from the callers to
   get a segment `vram`; `codemap.py` reports a load-address band per object
   independently, so use it as the cross-check and report disagreement rather
   than preferring either.

## Still unread

* `csrc/unk_19434.c` — `func_8003F6D4(0x10, 0, &buf, addr)` where `addr` comes
  from `D_8006E7F0[arg0]->unk_00->unk_04` and advances `+= 0x10` in a loop: a
  streaming reader.
* `csrc/unk_12DEC.c` — three sites, `(p->unk_00 & 0x7FFFFF) + (i << 11)`: a
  generic streamer.

Both look like data streamers rather than code loaders. "Looks like" is not a
finding; their LBAs need checking against the container windows.

---

# a38's four unresolved calls land in a RUNTIME-POPULATED buffer (2026-12-02)

`ovl_dng_a38` (carved) calls four addresses that no container holds:
`func_a38_80169D28` → `0x800F6598`; `func_a38_80170F68` → `0x800F692C` and
`0x800F6B2C`; `func_a38_80171D74` → `0x800F685C`. The dungeon overlay's loaded
extent ends at `0x800E5F60` (`0x80088760 + 0xBB*0x800`), slus ends at
`0x800AC800`, and main.bin's `0x80088760` overlay ends at `0x8008B380` — so
nothing static maps `0x800F6xxx`.

**They are all inside a work buffer whose base and size are verified from
decompiled source**, not inferred. `csrc/unk_12DEC.c:1378-1386`:

```c
if (kind == 2) {
    D_8008148C = (u32)D_800E6000;   /* buffer base */
    D_80080A7C = 0x18800;           /* buffer size */
} else {
    D_8008148C = (u32)&D_80126804;
    D_80080A7C = 0x38000;
}
```

so the kind-2 buffer is **`0x800E6000..0x800FE800`**, and:

| a38 call target | inside `0x800E6000..0x800FE800`? |
|---|---|
| `0x800F6598` | yes |
| `0x800F692C` | yes |
| `0x800F6B2C` | yes |
| `0x800F685C` | yes |

**`kind == 2` is the DUNGEON overlay** — its static descriptor at `0x80080C40`
reads LBA 12636 for dungeon.bin+`0xa3000`. So while the dungeon overlay is
resident, this is the buffer, and a38 calls into it.

The same function also takes a per-kind entry function pointer,
`D_80082E60.unk_04 = D_6CE44[kind].unk_00`, and streams the payload in
`0x100`-sector chunks to `(p->unk_00 & 0x7FFFFF) + (i << 11)` where
`p = D_8006CE44[kind].unk_04`.

## What this does and does not establish

**Established:** a38 calls code that is not present at any static address, and
the only region that can hold it is a buffer filled at run time.

**NOT established: whether that payload is compressed.** Two possibilities and
I have not separated them:
1. **Compressed.** `func_8004068C` is a decompressor and `func_80041588`
   relocates pointer tables inside the buffer. If the payload arrives
   compressed, **no byte scan of any container can ever find this code** — it
   does not exist as instructions on the disc. That would be a real blind spot
   in every method in this file.
2. **Streamed uncompressed to that address.** The streamer writes to the
   packet's own `dest` field, so if some kind's packet has a dest inside
   `0x800E6000..0x800FE800`, the code is on the disc verbatim and a byte scan
   would find it in whichever container that packet's LBA names.

**The test that separates them** is to decode the `D_8006CE44[kind]` table
(slus vram `0x8006CE44`, file `0x40644`) and read each kind's packet `dest` and
`lba`. A dest inside the buffer range means case 2; no such dest, with the
decompressor in the path, means case 1. **That table is also in the town
agent's scope** (the brief lists `D_8006CE44[kind].unk_04` as one of the
static-table paths), so it is deliberately left for that work rather than
raced here.

This does not affect the a38 carve: its vram comes from the loader's literal
`t = D_80164800` and from codemap's independent delta, which agree exactly.
