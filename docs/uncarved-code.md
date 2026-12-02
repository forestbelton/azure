# Uncarved code in DUNGEON.BIN and TOWN.BIN (2026-12-02)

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
