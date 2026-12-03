# Uncarved code in DUNGEON.BIN and TOWN.BIN (2026-12-02)

> ## *** a38's FOUR CALLS ARE ANSWERED, AND THERE *IS* COMPRESSED CODE — THREE BLOBS, DECOMPRESSED ***
>
> Added 2026-12-02 by the dungeon four-regions agent. All four containers
> byte-identical after every change
> (`27f9fcc384a570a991e349b920881e7070c0e13c` for dungeon.bin).
>
> **1. `ovl_dng_a38`'s four unresolved calls are RAW CODE at dungeon.bin file
> `0x941000`, read by a packet nobody had looked for.** The carved dungeon
> overlay holds a **six-entry packet table at vram `0x800DF3CC`** (file
> `0xf9c6c`), 8-byte records `{(nsec << 23) | dest, lba}`:
>
> | vram | nsec | dest | lba | file |
> |---|---|---|---|---|
> | `0x800DF3CC` | 19 | `0x80016000` | 13660 | `0x2a3000` — **`ovl_dng_lo16`, already carved** |
> | `0x800DF3D4` | 19 | `0x80016000` | 14931 | `0x51e800` — lo16's byte-identical twin |
> | `0x800DF3DC` | 5 | `0x80025000` | 24681 | `0x1829800` |
> | `0x800DF3E4` | 8 | `0x80025000` | 24686 | `0x182c000` |
> | `0x800DF3EC` | 12 | `0x800F6000` | 16307 | `0x7ce800` |
> | `0x800DF3F4` | 2 | `0x800F6000` | 17048 | `0x941000` |
>
> Entry 1 reproduces `ovl_dng_lo16`'s carved start **and** vram exactly, which
> is the anchor that makes the rest measurements. **The 399-packet sweep missed
> this table because it swept `slus_006.14` and `ovl_town` and never
> `ovl_dungeon`.**
>
> The last two entries read two different objects into the same `0x800F6000`
> window, and they separate six for six:
>
> | caller | target | 2-sector read (`0x941000`) | 12-sector read (`0x7ce800`) |
> |---|---|---|---|
> | `ovl_dng_a38` | `0x800F6598` `0x800F685C` `0x800F692C` `0x800F6B2C` | **4 of 4 function starts** | 0 of 4 |
> | `csrc/ovl_dng_b57.c` | `0x800F6D28` `0x800F6DFC` | 0 of 2 | **2 of 2 function starts** |
>
> Both are now carved: **`ovl_dng_f6a` (30 functions) and `ovl_dng_f6b` (21
> functions), 51 in all**, boundaries from the packets' own `nsec`.
>
> **2. THERE IS COMPRESSED CODE ON THIS DISC. Three blobs, decompressed, with
> the numbers.** The codec is `func_8004068C` (LZSS; see
> `splat/dungeon.bin.yaml`'s note at `0xf800` for the full specification). A
> blob is a 16-byte record `{0x00100005, stream offset, {x,y}, {w=0x40,h=0x80}}`
> — the `{x,y,w,h}` is the **VRAM staging rect for the compressed chunk**, which
> is why asset banks and code banks share a header shape.
>
> | stream | in | out | `jr $ra` | frame-paired | branch closure | load address |
> |---|---|---|---|---|---|---|
> | `0xf824` | 16,382 | 33,474 | 219 | **99.4%** | **100%** | `0x8021aea0`, 251/256 (98%), runner-up 10% |
> | `0x4a3014` | 14,322 | 30,096 | 192 | **98.7%** | **100%** | `0x80016000`, 147/148 (99%) |
> | `0x4a7014` | 14,336 | 30,096 | 239 | **99.4%** | **93.9%** | `0x8001d590`, 164/164 (100%) |
>
> Known code in these images scores 97–100% on both; known data scores 0–9%.
> `0x4a3014` and `0x4a7014` **concatenate into ONE 60,192-byte linked object at
> `0x80016000`** — codemap, run blind on the decompressed buffer, reports one
> run of constant delta over the whole of it — and `0x8001d590` is
> `0x80016000 + 0x7590`, the first half's own length. **They have a descriptor**:
> `slus_006.14` file `0x542e0`/`0x542e8`, two adjacent `nsec 8, dest 0` packets
> at LBA 14684 and 14692. That is ~350 functions of retail code, at
> `ovl_dng_lo16`'s own slot, that no byte scan could ever have found.
>
> `0xf824` is different: 270 of its 464 `jal`s target `0x8021`/`0x8022`/`0x8025`,
> it carries `Assertion failed: file "%s", line %d` with **thirteen source
> filenames** (`win_cmd.c`, `win_stat.c`, `win_item.c`, `wit_foot.c`,
> `wit_item.c`, `wf_selec.c`, `win_menu.c`, `win_uni.c`, `wu_gage.c`,
> `wu_selct.c`, `wme_selc.c`, `wft_foot.c`, `win_foot.c`) and the build-host
> paths `c:\vx035\data\dungeon\mst` / `...\pst`, and it loads **past the 2 MB
> retail limit**. `codemap.py` cannot see it: its `RAM` constant is
> `(0x80010000..0x80200000, 0x80400000..0x80800000)` and `0x8021xxxx` is in
> neither window. **This is the devkit case the town agent correctly withdrew
> for town.bin** — but on completely different evidence: 98% against a 10%
> runner-up, not an 11/12-at-threshold hit.
>
> **3. The dest-0 texture result REPRODUCES independently.** Running the LZSS
> decoder over every record header in the whole container returns ~70 blobs;
> every one whose file range matches a dest-0 packet in
> `docs/town-read-packets-2026-12-02.txt` decompresses to 8,192 bytes with
> **0 `jr $ra`** and 0–15% closure. The scan found those packets without being
> told about them.
>
> **4. Three claims in `splat/dungeon.bin.yaml`'s `0x0` note are wrong.**
> * *"inside the 22-sector preamble town.bin and main.bin share byte-for-byte"*
>   — dungeon.bin matches town.bin and main.bin only over `0x0..0x7800`; it
>   diverges at exactly `0x7800`, which is where the head block starts. town and
>   main match each other to `0xb000`. And **dungeon.bin has no preamble at all**:
>   the ISO 9660 directory in `az.bin` gives `DUNGEON.BIN;1` at LBA 12310, size
>   27,813,888 — the container file *is* the extracted file, offset 0 is byte 0.
> * *"the 0x7804..0xbdd4 head block"* — its `jr $ra` run to `0xf7e4`, and
>   `0xf800` is where the compressed blob begins, so the block is
>   `0x7804..0xf800`.
> * *"handlers in 0x8010ae28..0x8010d810 that exist on no container"* — under
>   the delta its own head pointer implies (`0x801036f8`, from
>   `0x8010aefc` ↔ file `0x7804`) those nine targets land at file
>   `0x7730..0xa118`, i.e. **inside the block itself**. Only 2 of 9 are on a
>   function start, so the delta is not established; but "exists on no
>   container" is not established either, and the stronger statement should not
>   have been made.
>
> **5. `ovl_dng_lo20` may have swallowed an 8-sector foreign object, and I did
> not fix it.** Packet-table entry 4 reads file `0x182c000`, 8 sectors, to
> `0x80025000` — and `codemap --pin 0x182c000 0x1830000` independently returns
> **`0x80025000` at 12/12 (100%)**, at delta `0x7e7f9000`. lo20's own delta is
> `0x7e7f5000`. That range is inside lo20's carved `c` subsegment. Supporting
> it: lo20's text pins **94/109 (86%)** as carved, but **94/95 (99%)** over
> `0x1830000..0x18337ec` alone, and `0x1829814..0x182c000` pins **nothing at
> all**. Re-carving a landed, decompiled, byte-exact unit was out of scope here.
> Stated as an open question, not a finding.
>

> ## *** TOWN ROUND 3: 45 MORE OBJECTS CARVED, THE 0xF0 GAP IS EXPLAINED, ***
> ## *** AND IT WAS NEVER A GAP. ***
>
> Added 2026-12-02 by the third town carve agent. All four containers build
> byte-identical with 58 tier-2 town objects live, 3,948 functions in all
> (+2,842 today). **92.0% of the 4,281 `jr $ra` in the `bin, assets` region
> are now inside a carved `code` segment**, up from the handful the previous
> round covered.
>
> **1. THE 0x80016000 FAMILY IS 54 OBJECTS AND THE MAGIC ENUMERATES IT.**
> Sweep town.bin for a SECTOR-ALIGNED pair `{0x00000000, 0x4C070707}` -- the
> first record of the `{id, 0x4C070707, entry}` header this file already
> documents as the family's membership test -- and you get **54 hits and
> nothing else** in 16.9 MB. Nine were carved in round 2. The other 45 are
> carved now: 2,842 functions, every one of them real MIPS at vram
> 0x80016000.
>
> **2. THE 0xF0 GAP IS AN ARTEFACT OF THE CLUSTER DEFINITION, NOT A DISC
> FORMAT.** Round 2 recorded "27 of the 33 begin between 0xC0 and 0x400 bytes
> AFTER a read range ends ... modal offset 0xF0, six times over ... the code
> is wedged into the slack between reads" and left the mechanism open. There
> is no slack. **A cluster starts at its first `jr $ra`**, and the objects
> start *exactly* on the read end -- resources are mastered back to back.
> **25 of the 43 clusters sit on a read end whose first two words are
> `{0x00000000, 0x4C070707}`, gap zero.** The "0xC0..0x400" is the distance
> from an object's first byte to the END OF ITS FIRST FUNCTION: a
> 0xB4..0x120 assert-rodata block ("Assertion failed: file \"%s\", line %d",
> `lshop.c`, `main.c`, `player.c`, `cdhd_cntr`, the OSETDT sizeof string)
> followed by one or two two-word frameless leaves (`jr $ra` / `move $v0,
> $zero`). 0xF0 is the modal size of that prologue. Neither a fixed header
> nor an alignment pad: both candidates in the brief are wrong.
>
> **3. WHAT READS THEM: A 38-ENTRY PACKET TABLE INSIDE `ovl_town_12f8`,** at
> vram **`0x8001C1EC`**, file **`0x02B19EC`**. Ordinary
> `{(nsec << 23) | dest, lba}` pairs, every `dest` `0x80016000`, LBAs
> 5071..6628 unsorted. It is one of the **rodata islands this file already
> described** -- `splat/town.bin.yaml`'s own note says ovl_town_12f8 carries
> "195 undecodable words in thirteen runs over 0x2B09F8..0x2B1B58" -- nobody
> had decoded them. Ten more objects are named by smaller tables and lone
> descriptors inside other family members (7 at `0x0056C00`, 5 at
> `0x03E7B74`, 3 at `0x04A18FC`, 2 at `0x03FF8D8` / `0x04814F4` /
> `0x06F5C6C`, plus singletons). **48 of 54 objects now have a static
> descriptor, and every one of the 39 carved objects that has one has its
> measured text end INSIDE that descriptor's `nsec` extent.**
>
> **4. WHY THE 399-PACKET SWEEP MISSED IT, AND IT IS NOT A METHOD FAILURE.**
> That sweep covered `slus_006.14` and town.bin **`0xB000..0x96000`** -- the
> RESIDENT overlay. The table is at `0x2B19EC`, inside a tier-2 overlay that
> was still typed `bin` when the sweep ran. The enumeration was closed over
> the wrong region. **Re-run it over the newly carved tier-2 text and it
> closes.** The lesson generalises: each carve round makes the next sweep
> see more, so a sweep's region list is part of its result.
>
> **5. THE NAMED LEAD -- `func_80053CFC` / `D_801131B8 + 0x2C` -- IS A DEAD
> END FOR THIS QUESTION, and here is the chain.** `func_8009D5C0`
> (`csrc/ovl_town.c`) fills eleven words of `D_801131B8` and publishes its
> address with `*(u32 *)0x80016000 = (u32)d` -- so the resident module record
> is reachable from inside any 0x80016000 overlay as `*(u32 *)0x80016000`,
> and that is how the family talks to the engine. **It never writes +0x2C or
> +0x34.** Every one of the nine round-2 overlays does, in one function each
> (`func_t12f8_8001A484` and its siblings): `d->unk_28`, `d->unk_34` and
> `d->unk_2C` get three addresses in the overlay's own data. `+0x34` is the
> `(descriptor, record)` pair table `func_8008AF2C` walks -- and **it is all
> zeroes on disc in all nine**; it is built at run time by
> `func_t12f8_8001A044`, which walks a 28-byte-stride table whose head is a
> runtime pointer (`*(u32 *)D_t12f8_8001C370`) and inserts entries through
> `func_t12f8_800196E4`. `+0x2C`, which `func_8008AFB0` hands
> `func_80053CFC` as the packet `dest`, points at a `{0x00000007, ...}`
> display/primitive block near the end of each overlay's own window, **not
> at a load address for new code**. So that path streams sub-resources into
> the resident module's scratch area; it is not the loader for the 45. The
> descriptor table in (3) is.
>
> **6. FIVE OF ROUND 2's TWELVE TEXT STARTS STILL EXCLUDED REAL FUNCTIONS,**
> and this is the same error class the round-2 banner itself corrected --
> the rule it replaced the prologue scan with ("lowest internal `jal`
> target") cannot see a leading function nothing calls internally. Fixed,
> rebuilt, byte-identical:
>
> | object | published | corrected | what was outside |
> |---|---|---|---|
> | `ovl_town_4360` | +0x3250 | **+0x3248** | the first function's `lui`/`lw` pair (0 functions, 1 mislabelled) |
> | `ovl_town_4380` | +0xD8 | **+0xC8** | **2** two-word leaves |
> | `ovl_town_4390` | +0x154 | **+0x130** | **3** three-word `lui`/`jr`/`addiu` leaves |
> | `ovl_town_4378` | +0xD0 | **+0xC0** | **2** two-word leaves |
> | `ovl_town_4388` | +0xD0 | **+0xC0** | **2** two-word leaves |
>
> The three `0x80020000` objects and `ovl_town_12f8` re-measure to their
> published starts; their lower candidates are pointer tables
> (`80025940 800259c4 ...`), not code.
>
> **7. RABBITIZER `isValid()` IS NOT "THE ASSEMBLER WILL TAKE IT".** The
> round-2 banner's second confirmation -- "rabbitizer decodes every word" --
> accepts MIPS II+ opcodes that `as -march=mips1` rejects. My first carve
> attempt put a text start on a rodata word that decodes as `bgezl $zero`
> and the build died at `asm/ovl_town_03ef000.s:13`. A MIPS1 ban list
> (`beql bnel b*zl ll sc sync t* mov[fntz] mul madd clz d*`) is part of the
> test, not an optimisation.
>
> **8. SIX OBJECTS AT `0x08CD000..0x08D2000` HAVE NO DESCRIPTOR ANYWHERE.**
> Their LBAs (7583, 7585, 7587, 7589, 7591, 7593) occur as a word **zero**
> times in any of the four images, and no packet's extent covers them. They
> carry the family magic, they pin 13/15 (87%) at 0x80016000 against a 20%
> runner-up, and they build byte-identical -- but their extent is
> scan-derived, not loader-derived. Say so when quoting them.
>
> **WHAT IS LEFT IN THE ASSETS REGION: 342 `jr $ra`, 8%.** By run:
> `0x026E398` (22, best pin 47% at 0x80405000), `0x02D3E8C` (7),
> `0x02DA5A4` (3), `0x078BCCC..0x0795384` (67, immediately before
> `ovl_town_4740`, the 0x80020000 family, no `4C070707` magic), and the
> `D_800D3C00` band -- `0x07F4C94` (57), `0x07FFC4C` (53), `0x0832A14` (30),
> `0x0837DCC` (64), `0x0843980` (19) -- whose best deltas are 34-48% at
> `0x806f`/`0x8070`, i.e. still the threshold-floor noise round 2 demolished.
> **That band is the one real remaining prize and no single delta explains
> it**, which is what several small objects sharing a base looks like -- the
> same shape `0x645000` had before the magic sweep split it into ten.


> ## *** ALL TWELVE REMAINING TOWN TIER-2 OVERLAYS ARE CARVED. ***
> ## *** FIVE TEXT STARTS IN THE TABLE BELOW WERE WRONG. ***
>
> Added 2026-12-02 by the second town carve agent. All four containers build
> byte-identical with the twelve live. 1,040 functions in all.
>
> **1. Every one of the twelve pins reproduced.** Re-measured one `--pin` per
> object before carving, exactly as the table states them: 61/62, 60/60,
> 32/32, 32/32, 17/17, 35/35, 18/18, 17/17, 17/17, 11/11, 3/3, 9/10. The two
> thin ones hold: `#11`'s 3/3 and `#10`'s 11/11 are the ONLY candidates
> codemap prints for those windows -- there is no runner-up line at all --
> and `#12`'s 9/10 beats its runner-up 3/10.
>
> **2. FIVE of the twelve `text starts at` values are wrong, all late, all
> from the same rule.** The column was taken as the first
> `addiu $sp, $sp, -N`, and in this family that is not the first instruction
> of the text:
>
> | # | file | published | measured | why |
> |---|---|---|---|---|
> | 1 | `0x02AB800` | +0x1C | **+0x16C** | +0x1C is a word of the header that happens to read `0x27BDFFE0`; the next word is `0x00001215`, and 0x1C..0x16C is this object's assert rodata (`lshop.c`, `main.c`, `player.c`) |
> | 5 | `0x03FE000` | +0xE0 | **+0xD8** | the function opens `lui`/`lw` and only then the prologue |
> | 8 | `0x06F4800` | +0xD8 | **+0xD0** | same shape as 5 |
> | 9 | `0x06F7000` | +0xD8 | **+0xD0** | same shape as 5 |
> | 10 | `0x0796000` | +0x78 | **+0x178** | +0x78 is two bytes inside the string `"GAME OVER\0"`, where 0xBD 0x27 complete a `0x27BDxxxx` word; the text begins with a FRAMELESS LEAF and the object's first prologue is 0x398 bytes further on |
>
> Each corrected start was confirmed two independent ways: it is the lowest
> internal `jal` target in the object (5, 8, 9) or the word after the last
> pointer of the header table (1, 10), **and** rabbitizer decodes every word
> from it to the text end. At the published starts, `#1` has 216 undecodable
> words and `#10` begins mid-string; at the corrected ones, eleven of the
> twelve decode with ZERO invalid words end to end.
>
> **3. The three `#8`/`#9`-style pairs really are distinct, as the table
> says** -- and the generated listings prove it independently: `#3` and `#4`
> both yield 107 functions but byte-different asm, `#8` and `#9` both 40.
>
> **4. THE REAL OBSTACLE WAS NOT IN THIS DOCUMENT AND NOT IN THE YAML.** It
> is a splat symbol-routing rule, and it cost most of a session. A FUNCTION
> symbol is routed to a segment by VROM (`ElementBase.getSegmentForVrom`);
> a data symbol or branch label by VRAM. Both check the global segment
> first. splat sets the global segment's ROM range to [min, max] over every
> GLOBAL segment **that has a vram** -- and `filler`, `assets_tail` and
> `ovl_town_b9c` all had one, so that range was `[0xb000, 0x9fb000]` and
> contained the ROM of all twelve objects. Every function symbol inside them
> was therefore created in the GLOBAL segment as `func_8001616C`, while the
> defining label came from the overlay as `D_t12f8_8001616C` -- untyped,
> hence `D_`, with branch labels referenced and never defined. One object,
> ~390 undefined symbols. The tell is `glabel D_..._8001616C` sitting on a
> word that is plainly `addiu $sp, $sp, -0x20`.
>
> The fix is to give every vram-carrying segment except the resident overlay
> an `exclusive_ram_id` (`town_fill` for the placeholder bins, `town_b9c`
> for b9c), which shrinks the global ROM range to `[0xb000, 0x7e000]`.
> dungeon.bin never hit this because none of its bins carry a vram: its
> global ROM range is the overlay's own `[0xa3000, 0xf7700]`.
>
> **5. town.bin's link now needs `--no-check-sections`, as dungeon's does.**
> Eight objects at 0x80016000 and three at 0x80020000 genuinely overlap in
> VMA. Placement is by LMA through splat's `AT(..._ROM_START)` and
> `objcopy -O binary`, so the output is unchanged and `tools/check.py` is
> still the authority.
>
> **6. One `extra_syms` entry was needed, not one per object.**
> `D_t12f8_8001B8A8`, a rodata island inside object 1's text that the
> object's own code names three times. Expectation 5 of the carve brief --
> "expect this per object" -- did not hold: the other eleven needed nothing,
> and the ten `func_8002xxxx` entries the resident overlay calls into the
> 0x80020000 family were NOT un-minted, because a global segment cannot see
> into an overlay's namespace and splat keeps minting them as undefined.
>

> ## *** TOWN ROUND 2: SIX CLAIMS BELOW ARE WRONG. ***
>
> Added 2026-12-02 by the town carve agent, after closing the
> `func_8003E4FC(6, ...)` enumeration. Every measurement below still stands;
> six inferences do not, and the headline reading is inverted.
>
> **1. There are 54 kind-6 call sites, not 52.** `grep -rn
> "func_8003E4FC(6,\|func_8003E4FC(0x6," csrc/` returns 55 lines and exactly
> one is a comment (`unk_1C540.c:6532`). Minor, but the count was load-bearing
> in the brief.
>
> **2. `D_80080C48` (kind 3) reads MAIN.BIN, not "neither".** main.bin's base
> LBA is **1817**, so `file = (lba - 1817) * 2048` and main.bin spans
> LBA 1817..3075 -- one sector below town.bin's 3077. Three independent
> anchors, each exact to the byte: `D_80080AC0` (2 sectors, dest 0x8002C000,
> LBA 1882) lands on `0x20800`, which main.bin.yaml already types as
> `.rodata str/monsters` at vram 0x8002C000; `D_80080C48` (14 sectors, dest
> 0x80088760, LBA 1884) lands on `0x21800..0x28800`, which that yaml already
> types as the GAME OPTION overlay at vram 0x80088760; and `D_800811A0`
> (55 sectors, LBA 1826) lands on `0x4800`, which it types as `snd_bank.vb`.
> `D_8007164C`/`D_80071644` (dest 0x80020000, LBA 3018/3027) land on
> `0x258800..0x269000`, which contains the card overlay at `0x25d000` vram
> 0x80020000. The "container: neither" rows in the tables below are wrong
> wherever the LBA is 1817..3075.
>
> **3. The read enumeration is NOT 17 of 52 resolved -- it is essentially
> closed, and the method is a sweep, not a grep.** Every static packet is
> two words, `w0 = (nsec << 23) | (dest & 0x7FFFFF)`, `w1 = lba`. Sweeping
> slus_006.14 and the carved ovl_town for every 4-aligned word pair that is a
> valid packet (nsec 1..0x200; dest 0 or 4-aligned in RAM; lba inside one of
> the three containers) and keeping only those **something points at** -- a
> pointer word in either region, a `lui`/`addiu` materialisation in either
> region's code, or an 8-byte table step off an accepted one -- yields
> **399 packets: 263 town, 124 dungeon, 12 main**. Town coverage is
> **7,344,128 bytes in 82 merged runs, 43.5% of the container**, not the
> handful of ranges the tables below list.
>
> **4. "5 of 43 clusters intersect a known read" becomes 10 of 43, and the
> count was never the finding -- the OFFSETS are.** With the closed
> enumeration: **6 clusters fully covered, 4 partly, 33 not at all.** But
> **27 of those 33 begin between 0xC0 and 0x400 bytes AFTER the end of a read
> range and end before the next read begins**, and the modal offset is
> **0xF0 exactly, six times over**. The uncarved code is not scattered through
> the region; it is wedged into the slack between what the loader reads and
> where the next resource starts. That is a mechanism, and a count of
> uncovered clusters cannot see it.
>
> **5. THE DEVKIT FINDING DOES NOT HOLD UP.** The 6 objects codemap put at
> `0x806f`/`0x8070` score **11/12 and 13/15 internal targets** -- twelve, the
> sweep's own minimum, at the sweep's own 90% threshold. Pinned at the exact
> boundaries the loader gives, a REAL object in this container scores **60/60,
> 61/62, 32/32, 35/35, 29/30**. Four of the six sit inside file ranges that
> static descriptors at `D_800D3C00`..`D_800D3C48` read to **`0x80016000`** --
> retail RAM, 0x6E9000 away from `0x806f9000`. So the devkit band is a weak
> delta over content that is read into low RAM, not code at an 8 MB address.
> The `#readram0`/`#writeram0` config is real but sits at file **0x9FB012**,
> i.e. in `dev_tail` and OUTSIDE the assets region; and the 113 `FNO_*`
> strings at `0x80D950..0x80E910` are a **32-byte `{u32 id; char name[28]}`
> name table** (`SB01_NORM_STEP`, `ANMWAY_LEFT`, `func_town_map_set`) -- the
> scenario tool's id/name dump, data, not a debug code build. There is no
> `LNK`, `CPE`, `PS-X EXE` or `SYM` magic anywhere in town.bin.
>
> **6. The 38 unexplained clusters were never the biggest prize. The
> DESCRIPTORS were.** Thirteen tier-2 code overlays in town.bin are each read
> by a static descriptor AND independently confirmed by codemap at that
> descriptor's own `dest`, at 90-100%. They are tabulated in
> "TOWN TIER-2 OVERLAYS" below. One is carved
> (`ovl_town_b9c`, 66 functions); the other twelve are hand-work.

> ## *** SIX MORE CLAIMS WERE WRONG — SECOND ROUND OF CORRECTIONS ***
>
> From the town carve agent, each verified by me afterwards.
>
> **A. THE DEVKIT FINDING DOES NOT HOLD. It was mine and it is withdrawn.**
> I argued six objects at `0x806f`/`0x8070` were past the retail 2 MB limit and
> therefore dev-only. Demolished three ways:
> * those six score **11/12, 13/15, 12/13, 11/12** internal targets — twelve,
>   which is *codemap's own minimum*, at its own 90% threshold. A **real**
>   object in this container pinned at loader-exact boundaries scores
>   **60/60, 61/62, 32/32, 35/35**. They are threshold-floor hits, not objects.
> * four of the six sit inside file ranges that static descriptors at
>   `D_800D3C00..D_800D3C48` read to **`0x80016000` — retail RAM.**
> * **the PSY-Q debugger config is not in the assets region at all.**
>   `#version`/`#readram0`/`#writeram0` are at file **`0x9FB000..0x9FB071`**,
>   which is `dev_tail` — the assets region *ends* at `0x9fb000`. I repeated
>   the yaml's "opens with" attribution without checking the offset.
> * the 113 `FNO_*` strings are a **32-byte `{u32 id; char name[28]}` name
>   table** at `0x80D950..0x80E910` (`SB01_NORM_STEP`, `ANMWAY_LEFT`) — the
>   scenario tool's id/name dump, i.e. **data**, not a debug code build. And
>   there is no `LNK`/`CPE`/`PS-X EXE`/`SYM` magic anywhere in town.bin.
>
> **B. `main.bin`'s base LBA is 1817**, `file = (lba - 1817) * 2048`, spanning
> LBA 1817..3075 — one sector below town.bin's 3077. **Every "neither" verdict
> in this file with an LBA in 1817..3075 is wrong.** Verified: the kind-3
> descriptor (LBA 1884) → main file `0x21800`, and `splat/main.bin.yaml:61`
> already has a segment there at vram `0x80088760`; LBA 1882 → `0x20800`,
> already `.rodata str/monsters`. Two independent anchors. (LBA 280 is still
> below 1817 — a fourth disc file this project does not carry.)
>
> **C. 54 kind-6 submit sites, not 52**, of 55 grep lines (one is a comment).
>
> **D. The enumeration is essentially closed, and a grep was never going to do
> it.** Sweeping slus and the carved ovl_town for every 4-aligned valid
> `{(nsec<<23)|dest, lba}` pair, keeping only those something *reaches*, gives
> **399 packets — 263 town, 124 dungeon, 12 main** — and town read coverage of
> **7,344,128 bytes in 82 merged runs, 43.48%** of the container. Method and
> full list: `docs/town-read-packets-2026-12-02.txt`.
>
> **E. My intersection COUNT was the wrong statistic; the OFFSETS are the
> finding.** Re-run: 6 clusters fully covered, 4 partly, 33 not at all — but
> **27 of the 33 begin between 0xC0 and 0x400 bytes AFTER a read range ends**
> and finish before the next begins, modal offset **0xF0, six times exactly**.
> The code is wedged in the slack between reads. A count cannot see that.
>
> **F. `unk_154BC`'s town range is TWO records**, not unbounded: the `0x28`
> head-word test holds at `0x07C4000` and `0x07D9800` and fails at
> `0x07EF000`. My "arg0 is unbounded" caution would have swallowed five
> clusters on a false positive.
>
> **AND THE FIVE "COVERED" CLUSTERS ARE ALL REAL CODE**, covered by the tier-2
> descriptors below — not by `unk_154BC` at all. Town's two map records contain
> **zero** of the 43 clusters, so the dungeon-side "map records, not code"
> result transfers cleanly.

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


---

# TOWN TIER-2 OVERLAYS (2026-12-02, round 2)

Thirteen code objects in town.bin, each read by a static CD descriptor and
each confirmed independently by `codemap.py --pin` ranking the descriptor's
own `dest` FIRST. `file` is the descriptor's own extent
(`file = (lba - 3077) * 2048`, `nsec` sectors), so the boundaries come from the
loader, not from a scan hit. `pin` is internal `jal` targets landing two words
after a `jr $ra` at that vram.

| file | nsec | vram | pin | descriptor | text start | text end | status |
|---|---|---|---|---|---|---|---|
| 0x02AB800..0x02B5000 | 19 | 0x80016000 | 61/62 (98%) | `D_800812F8` | **+0x16C** | 0x02B35CC | **CARVED** `ovl_town_12f8`, 234 fn |
| 0x03E5000..0x03EF000 | 20 | 0x80016000 | 60/60 (100%) | `D_800D4360` | +0x3250 | 0x03ED950 | **CARVED** `ovl_town_4360`, 206 fn |
| 0x03F5000..0x03F9800 | 9 | 0x80016000 | 32/32 (100%) | `D_800D4368` | +0x1218 | 0x03F8BB0 | **CARVED** `ovl_town_4368`, 107 fn |
| 0x03F9800..0x03FE000 | 9 | 0x80016000 | 32/32 (100%) | `D_800D4370` | +0x1218 | 0x03FD3B0 | **CARVED** `ovl_town_4370`, 107 fn |
| 0x03FE000..0x0400000 | 4 | 0x80016000 | 17/17 (100%) | `D_800D4380` | **+0xD8** | 0x03FF6D0 | **CARVED** `ovl_town_4380`, 51 fn |
| 0x0400000..0x0403800 | 7 | 0x80016000 | 35/35 (100%) | `D_800D4390` | +0x154 | 0x0402824 | **CARVED** `ovl_town_4390`, 85 fn |
| 0x04CF800..0x04D1800 | 4 | 0x80016000 | 18/18 (100%) | `D_800D23B0` | +0x110 | 0x04D10B4 | **CARVED** `ovl_town_23b0`, 59 fn |
| 0x06F4800..0x06F6800 | 4 | 0x80016000 | 17/17 (100%) | `D_800D4378` | **+0xD0** | 0x06F5BE4 | **CARVED** `ovl_town_4378`, 40 fn |
| 0x06F7000..0x06F8800 | 3 | 0x80016000 | 17/17 (100%) | `D_800D4388` | **+0xD0** | 0x06F83E4 | **CARVED** `ovl_town_4388`, 40 fn |
| 0x0796000..0x079D800 | 15 | 0x80020000 | 11/11 (100%) | `D_800D4740` | **+0x178** | 0x079CDC8 | **CARVED** `ovl_town_4740`, 58 fn |
| 0x079D800..0x07A2000 | 9 | 0x80020000 | 3/3 (100%) | `D_800D4750` | +0x298 | 0x07A1BF0 | **CARVED** `ovl_town_4750`, 24 fn |
| 0x08D3000..0x08D7800 | 9 | 0x80020000 | 9/10 (90%) | `D_800D4748` | +0x1C8 | 0x08D7020 | **CARVED** `ovl_town_4748`, 29 fn |
| 0x08E2800..0x08FB000 | 49 | 0x8011AC98 | 29/30 (97%) | `D_80080B9C` | +0x6FF8 | 0x08EE4C4 | **CARVED** `ovl_town_b9c`, 66 fn |

161 sectors, 329,728 bytes. `text start` is an offset into the read: each of
these objects opens with a header and rodata, so a `code` segment must begin
at the text, not at the descriptor's `start`. **All thirteen are carved as of
2026-12-02**, 1,106 functions in all; the five text starts in bold were
corrected when they were -- see the banner at the top of this file and the
per-object notes in `splat/town.bin.yaml`.

The eight `0x80016000` objects open with the SAME 12-byte record header --
`{u32 id, 0x4C070707, entry pointer into its own text}` repeated -- which is
the membership test for this family, the way the head-word pointer test is for
dungeon.bin's banks.

**The three "copies" are not copies.** `0x03F5000` vs `0x03F9800` differ in 43
bytes over 0x4800, and `0x06F4800` vs `0x06F7000` in 179 over 0x1800. They are
distinct objects that share a base, so both of each pair is work -- the
"ONLY ONE COPY OF EACH IS CARVED" rule does not apply here.

## And the 25-descriptor table nobody had read: `D_800D3C00`

`0x800D3C00..0x800D3CC8` in the carved town overlay is a **25-entry packet
table**, every entry `dest 0x80016000`, LBAs 0x1BE3..0x1CF5 monotone, covering
file `0x07EF000..0x087C000`. It is immediately followed at `0x800D3CC8` by the
function-pointer dispatch table that `csrc/ovl_town_800BF3F0.c` reaches as
`D_800D3C00 + 0x124` and up -- which is why the symbol's name sits on the
packet table and its documented uses sit 0x124 past it.

**None of those 25 ranges pins as code at `0x80016000`.** They are read into
the same buffer the code overlays use, and what is in them is data or
compressed. This is where the brief's `0x806f` objects live.

## The five clusters that ARE covered, settled

The brief asked whether the five covered clusters sit inside `unk_154BC`'s
town reads and are therefore map records rather than code. **They do not.**
`unk_154BC`'s town bases are `0x07C4000` and `0x07D1000`, and no cluster
starts inside either read.

**And `arg0`'s town range is TWO, which the brief's caution #1 said was
unbounded.** The family tiles at 43 sectors (0x15800) from `0x07C4000`, and the
dungeon side's membership test -- a `0x00000028` head word -- holds at `k = 0`
(`0x07C4000`) and `k = 1` (`0x07D9800`) and at no later `k`:

    k=0  0x07C4000  00000028 0000000A 00000208 00000BF8
    k=1  0x07D9800  00000028 00000025 000009A4 00001C94
    k=2  0x07EF000  7002A417 02FA1780 2C178070 50807003   <- not a record

So the town half of that function reads `0x07C4000..0x07EF000` and stops.
That matters because `0x07C4000 + k * 0x15800` for `k = 2, 5, 12, 13` would
otherwise have swallowed five of the 33 uncovered clusters
(`0x07F4C94`, `0x07FFC4C`, `0x0832A14`, `0x0837DCC`, `0x0843980`,
`0x08CD02C`) on a formula with no bound. It does not: `k = 2` is where
`D_800D3C00`'s own table takes over the same region. The covered clusters are covered by the tier-2
descriptors above: `0x02AB9B8` by `D_800812F8`, `0x04CF9C4` by `D_800D23B0`,
`0x08EAB08` by `D_80080B9C`, `0x03E8278` and `0x06F0030` partly by the
`D_800D43xx` family, `0x078BCCC` partly by `D_800D4740`/`D_800D4750`, and
`0x08CD02C` partly by `D_800D4748`. All are real code.

## What is still open

* Raw packet list and merged coverage: `docs/town-read-packets-2026-12-02.txt`.
* **The 33 clusters in the unread slack.** Their `jal` targets are 100% in the
  `0x8001` band (824 of 824 in `0x645000..0x065C570`, 146 of 146 in
  `0x04378E4..0x043A2E8`, 258 of 258 in `0x068DCDC..0x0691A58`), so they are
  linked MIPS at a `0x8001xxxx` base -- but no SINGLE delta explains a whole
  cluster (12-16%), which is what several objects sharing one base looks like.
  Sub-dividing them is the next measurement, and a descriptor for any one of
  them would settle the dev-residue question outright.
* **The runtime sites.** `unk_264E0.c:1173` takes its LBA from a record
  `csrc/ovl_town.c:4591` hands it; `ovl_town.c:41931` submits `s + 0xD8` of a
  heap object filled by `func_800B6D54`; `unk_264E0.c:1131` walks a chain whose
  head `D_8006ADC0[0]` the town overlay writes. Each is reachable only by
  tracing a runtime value, and each is a candidate reader for the 33.
* **`D_80080C50`** (133 sectors, dest 0x80176800, LBA 280) is below main.bin's
  base 1817, so it is a fourth file on the disc that this project does not
  carry. Same for `D_800D1BF4`-adjacent LBAs under 1817.

---

# a38's callees arrive via a dest-0 read, not a direct write (2026-12-02)

Earlier in this file I left open whether the code `ovl_dng_a38` calls at
`0x800F6598` / `0x800F692C` / `0x800F6B2C` / `0x800F685C` is **compressed on
disc** (findable by no byte scan) or **streamed uncompressed** to that address
(findable at whatever LBA reads it). The 399-packet sweep settles half of it.

**No static packet writes to that buffer's address. Zero of 399.**

| dest | packets |
|---|---|
| `0x80000000` (= dest **0**, the work-buffer sentinel) | **257** |
| `0x80016000` | 41 |
| `0x801BEE40` | 35 |
| `0x80020000` | 19 |
| `0x801BDE40` | 15 |
| `0x801C4640` | 9 |
| `0x80088760` / `0x8011AC98` | 3 / 3 |
| everything else | ≤2 each |
| **anything inside `0x800E6000..0x800FE800`** | **0** |

The packer computes `w0 = (nsec << 23) | (dest & 0x7FFFFF)`, so a recorded dest
of `0x80000000` masks to **0** — "read into the current work buffer", which is
`D_8008148C`, which `csrc/unk_12DEC.c:1380` sets to `0x800E6000` (size
`0x18800`) whenever `kind == 2`, the dungeon overlay. **257 of the 399 reads go
there.**

**So the "streamed uncompressed to an absolute address" case is ruled out.**
Nothing names `0x800F6xxx` as a destination; the only way bytes reach it is as
part of a dest-0 payload landing in the work buffer.

**What is still open, and it is now a narrower question.** A dest-0 payload is
on the disc *verbatim at its own LBA* — so if a38's callees arrive that way
untransformed, they are still findable, just at the payload's LBA rather than
at a code-looking address. They are only invisible to a byte scan if
`func_8004068C` (the decompressor) or `func_80041588` (pointer-table
relocation) transforms them on the way in.

**The test:** take the dest-0 packets whose LBAs fall in dungeon.bin, run the
frame-pairing/branch-closure classifier over each payload, and see whether any
of them scans as code. If one does, that payload is a38's callees and nothing
is compressed. If none does — 257 payloads, all failing a classifier that
separates known code at 97–99% from known data at 0.0% — then the transform is
real and **this project has code that exists on disc only in compressed form**,
which no method in this file can find.

That single measurement is worth running before anyone claims the images are
fully enumerated.

---

# *** THERE IS COMPRESSED CODE ON THIS DISC *** (2026-12-02)

The question left open above — whether `ovl_dng_a38`'s callees at `0x800F6xxx`
arrive compressed or are merely streamed to an address nothing names — is
**settled in favour of compressed**, and it is the most consequential result in
this file.

**Measurement.** Of the 399 statically-discoverable read packets, **105 read
dungeon.bin with `dest == 0`** — i.e. into the work buffer, which
`csrc/unk_12DEC.c:1380` points at `0x800E6000` (size `0x18800`) whenever
`kind == 2`, the dungeon overlay. That is 1,966,080 bytes of payload. Every one
was classified with the same frame-pairing / branch-closure test that separates
known code at **97–99%** from known data at **0.0%**:

> **0 of 105 dest-0 dungeon payloads scan as code.**

The two that come closest are instructive rather than borderline:

| payload | bytes | `jr $ra` | frame-paired | branch closure |
|---|---|---|---|---|
| `0x08CE000..0x08D1800` | 14,336 | 3 | 67% | **8%** |
| `0x08E8000..0x08EB800` | 14,336 | 11 | 80% | **12%** |

Decent frame pairing with **8–12% branch closure** is the signature of
compressed data containing incidental matching byte patterns. Real code in
this project closes branches at **97–100%**, and `jr $ra` density here is one
per ~326 words against roughly one per 80 in real code.

## What follows

1. **a38 calls code that exists as instructions NOWHERE on the disc.** Nothing
   writes to `0x800F6xxx`; the only path in is a dest-0 payload; no dest-0
   payload is code. The producer is therefore `func_8004068C` (the
   decompressor), with `func_80041588` relocating pointer tables after it.
2. **Every byte-scanning method in this file has a blind spot of exactly this
   shape**, including `codemap.py`'s function-start test, frame pairing, and
   the dedup classifier. They all require instructions to be present.
   Compressed code is invisible to all of them, and *looks like data by every
   test we have*.
3. **"No code here" verdicts in this file are therefore bounded**, including my
   confident ones for `slus_006.14` and `main.bin`. Those remain true as
   stated — zero `jr $ra`, zero prologues in every unsplit region — but the
   honest form is **"no code stored as instructions"**, not "no code".
4. Reaching this code means **understanding `func_8004068C` and decompressing
   offline**, then carving the output as a synthetic object. That is a
   different kind of work from everything above.

## Bounds on this result, stated

It covers dest-0 reads **from dungeon.bin** among the **399 statically
discoverable** packets. Three genuinely runtime sites remain unresolved
(`unk_264E0.c:1131`, `unk_264E0.c:1173`, `ovl_town.c:41931`) and could read
elsewhere. So the claim is "compressed code exists", which needs one example
and has one — not "every dest-0 payload everywhere is compressed", which would
need the enumeration fully closed.

---

# *** RETRACTED: "THERE IS COMPRESSED CODE" — THE PAYLOADS ARE TEXTURES ***

The section above is withdrawn **one hour after I committed it**, by the test I
should have run before asserting it.

**The test.** I ported `func_8004068C` (`csrc/unk_12DEC.c:876`) to Python —
`tools/decomp/lzss.py`. It is LZSS: a control byte consumed bit by bit, literal
on 0, back-reference on 1; the long form takes a 12-bit offset and 4-bit length
with `off == 0` as the end marker; the short form takes a 2-bit length and an
8-bit offset where `0` means `0x100`.

**The result.** Both dest-0 payloads I had cited as closest-to-code decompress
cleanly from stream offset `+0x34`, each producing exactly **8192 bytes**. The
`0x34` bytes in front are a table of 16-byte records:

```
01 00 10 00  34 00 00 00  00 03 00 00  40 00 80 00
01 00 10 00  18 1A 00 00  00 03 40 00  40 00 80 00
07 00 10 00  94 34 00 00  C0 7B 10 00  00 00 00 00
```

`{flags, stream offset, x/y, w=0x40, h=0x80}`, with offsets `0x34`, `0x1A18`,
`0x3494` pointing at successive sub-streams — and the call site is
`func_8004068C(e->unk_00, D_80081480); LoadImage(&e->rect, ...)`.

**They are compressed TEXTURES.** The decompressed output scores jr=0,
prologues=0, branch closure 0–2%.

## What survives and what does not

| claim | status |
|---|---|
| 0 of 105 dest-0 dungeon payloads scan as code | **stands** |
| Nothing writes to `0x800E6000..0x800FE800` (0 of 399) | **stands** |
| `ovl_dng_a38` calls four addresses nothing maps | **stands — still unexplained** |
| `func_8004068C` produces a38's callees | **WITHDRAWN** |
| "There is compressed code on this disc" | **WITHDRAWN — back to unknown** |
| "Every byte-scanning method has a blind spot of this shape" | **WITHDRAWN** |

The dest-0 path I examined is an **asset** path. The decompressor I pointed at
is demonstrably an image decompressor in this call chain. My chain was
plausible at every link and wrong at the last one, and the last link was the
only one I did not test.

## What is actually gained

1. **The LZSS format is now implemented and verified** — `tools/decomp/lzss.py`,
   `decomp(bytes) -> bytes` plus the `classify()` scorer. A region that opens
   with a `{flags, offset, x/y, w, h}` record table followed by LZSS
   sub-streams is an **asset bank**, and that is now a measurement rather than
   an inference. Useful for exactly the large low-density regions still
   outstanding.
2. **The branch-closure discriminator gained a positive control.** These
   texture banks score 8–12% where real code scores 97–100% — so the test is
   validated against compressed data as well as against plain data (0.0%).
3. **a38's four calls remain the open question**, and are now *more*
   interesting, not less: the obvious explanation has been eliminated by
   measurement rather than left hanging.

## The lesson, since this is the fourth time today

Every one of these has the same shape: a chain where each link is plausible,
and the one link I did not test is the one that was wrong. The packer. The
codemap band summary. The devkit addresses. Now the decompressor. **The test
was cheap and available in every case** — read the function body, check the
run boundaries, pin the object, decompress the payload. A conclusion is worth
exactly the weakest link you actually measured.

---

# The compressed `0x80016000` object: how it can actually be carved

Verified independently with `tools/decomp/lzss.py` and a texture control in the
same run:

```
uv run python tools/decomp/lzss.py data/dungeon/dungeon.bin 0x4a3014 0x4a7014 > obj.bin
  0x04A3014 -> 30096 bytes
  0x04A7014 -> 30096 bytes
  TOTAL 60192 bytes  jr=431  prologues=333  paired=331 (99.4%)  branch-closure=96.6%
```

**~432 function boundaries.** Strings `ATK    DEF` / `MAX    MAX`, Shift-JIS in
the header — a stats/menu module. Its descriptor is in `slus_006.14` at
`0x542e0`/`0x542e8`, two adjacent `nsec 8, dest 0` packets at LBA 14684/14692.
It is **not** `ovl_dng_lo16` (0.6% window overlap, the control rate).

## *** THE CONSTRAINT NOBODY HAS STATED: YOU CANNOT CARVE THIS THE NORMAL WAY ***

The gate is `make containers` reproducing the four images **byte for byte**, and
**the bytes on disc are the compressed stream.** Carving the decompressed code
as `asm`/`c` and linking it into `dungeon.bin` would require **recompressing
bit-exactly** — and an LZSS encoder's output depends on its match-selection
policy (greedy vs lazy, tie-breaking, window search order), which is a property
of a 1997 build tool that is **not on the disc**. Reproducing it is a research
problem in its own right and may be impossible.

So the three options are:

1. **Leave it `bin` and study the decompressed buffer separately.** Honest,
   zero risk, and gains no decompiled code in the project.
2. **Write a bit-exact recompressor.** Would allow a normal carve. Requires
   reverse-engineering a compressor from its output alone; high risk of never
   converging.
3. **A SECOND GATE — the right answer, and standard practice for compressed
   overlays.** Keep the compressed blob as `bin` in the container, so
   `make containers` stays byte-exact and untouched. Separately, build the
   object as its own target from `asm`/`c` sources and verify **that** output
   against the decompressed buffer byte for byte. The decompressed image is a
   perfectly good reference: it is deterministic, reproducible from the
   container with the command above, and 60,192 bytes of it.

**Option 3 makes ~432 functions real, gated decompilation work** without
touching the container's byte-exactness, and without needing a compressor. It
needs: a `data/` reference produced by the extraction command (or produced at
build time, which is better — no derived binary in the repo), a build rule for
the object, and a comparison step alongside `tools/check.py`.

The same structure applies to the devkit blob at `0xf824` (33,474 bytes, 219
`jr $ra`, 100% closure, thirteen source filenames in its rodata) — though that
one is dev-only code and is a scope decision, not automatically work.

## What is NOT yet known about it

* Its **vram is inferred** as `0x80016000` from the descriptor's `dest` plus
  codemap pinning the decompressed buffer at 147/148 and 164/164. That is
  strong, but no loader literal states it the way `t = D_80164800` does for
  a38.
* Whether the two halves are **one object or two** is established only by
  codemap reporting a single constant delta across the join, plus
  `0x8001d590 == 0x80016000 + 0x7590` (the first half's own length).
* **Nothing has disassembled it yet.** The function count is a `jr $ra`+delay
  boundary count, not a symbol table.
