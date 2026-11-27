# Where the decompilation is

Numbers here rot. Run the tools; they are the authority.

    make check > /tmp/check.log 2>&1; echo rc=$?   # never pipe to head/tail
    python3 tools/decomp/progress.py               # words landed
    python3 tools/decomp/guard.py                  # stubs known vs accounted for
    python3 tools/decomp/parkresidue.py            # MEASURES every dng park
    # NOT parkstats.py --check -- that is the OLD block's tool. It globs
    # docs/near-misses/ only, so for the dng block it examined ZERO parks
    # and exited 0, which read as `nothing stale'. Fixed to say so loudly.
    python3 tools/decomp/triage.py --easy --fresh  # what to work next

## AS OF 2026-11-26 (end of day): THE DUNGEON.BIN SWEEP IS AT 94.9%

**6,769 of 6,838 functions, 515,683 of 543,606 words, 69 stubs, FOUR artefacts
byte-identical, 68 parks clean.** The day started at 92.7%. Everything below the
next few sections predates the carve and describes a denominator that no longer
exists -- read it for mechanism, not for position.

**THE AGENT BOARD IS EMPTY OF UNPARKED WORK.** `provision_batch.py` with no
arguments reports **0 unparked stubs**. Every remaining stub is either a park or
the one item it lists separately as not-agent-work.

**WHAT IS ACTUALLY LEFT, in three categories:**

1. **68 parks.** Four of them are HELD with a proof rather than an exhausted
   sweep (`func_s30_800241D4`, `func_b55_80170F84`, `func_b57_80170A4C`,
   `func_b29_8017088C`); `parkresidue` flags those so they drop out of the
   queue, and each marker carries its SCOPE and what a re-opening would have to
   bring. The rest are ordinary work.
2. **`func_lo16_8001D4AC`, 75 words -- MINE, not an agent's.** It needs
   `splat/dungeon.bin.yaml`'s `0x2a3000` re-attributed from `data` to
   `.rodata, ovl_dng_lo16` and then a build. `ovl_dng_b01` in the same yaml
   already has a `.rodata` subsegment ahead of its `c` subsegment, so the shape
   is supported and in use. **The safety gate goes first:** make that change,
   `make splat`, and confirm the four artefacts are STILL byte-identical with
   BOTH table owners still `INCLUDE_ASM`. Do not run it while agents are live --
   `make splat` does `rm -rf asm build/asm` and they measure against those
   listings.
3. **`func_lo16_8001E824`, 82 words -- possibly never landable as C.** Its jump
   table must sit at 4 mod 8 and cc1psx always 8-aligns its rodata items. Two
   docs disagree; the park now records both readings, which evidence each rests
   on, and why the mechanical one is the stronger. Settle it after (2).

**RANK PARKS BY THE PARTITION, NOT THE ROW COUNT.** `parkresidue` now prints
`Nr Ni No Np` per park and flags a body that is at the right word count with no
opcode and no position rows as **STRUCTURALLY COMPLETE -- residue is ALL
allocation**. One body went from 7 rows to 10 deliberately by trading a mixed
residue for a pure one; it is closer than it was and a rank by rows buries it.

    uv run python tools/decomp/progress.py          # the only authority on position
    uv run python tools/decomp/provision_batch.py   # bare run = what is LEFT; there is NO --dry-run
    uv run python tools/decomp/parkresidue.py       # measures every park against the CURRENT unit
    uv run python tools/decomp/parkcheck.py --splice
    uv run python tools/decomp/ordercheck.py        # every emitted item ascending by address

**FOUR artefacts, not five.** `make containers` depends on `slus_006.14`,
`town.bin`, `main.bin` and `dungeon.bin`. A log holding both `make check` and
`make containers` shows the executable twice, which is how "five" got repeated
all day. Prefer `rc=0` from both targets over any line count.

### What the remaining 89 stubs are

* **88 parks.** This is the whole remaining backlog and it is much closer than
  the count suggests: `parkresidue.py` measured 1 park at 0 differing, five at 2-3,
  and a dozen under 6. **A park's table is evidence about what was TRIED, never
  proof about what is possible** -- five parks closed on 2026-11-26 and four of
  them had a wrong stated mechanism or had kept the wrong side of an unpriced
  trade. Ask what each sweep held constant.
* **One container-blocked body**, `func_b57_80170A4C`, finished at 1366 words /
  0 differing. **Four routes are closed by measurement** and the recommendation
  is to leave it parked; see `docs/dng-endgame.md`.
* **Two data blobs are no longer counted**, because they are not functions:
  `func_lo20_8001E814` and `func_b31f_80174674` are declared as data in
  `extra_syms` and `progress.py` now excludes them. That is worth 8,750 words of
  denominator nobody could ever write.

### ovl_dng_lo20 is DONE, and its carve damage ran four ways

That unit opened the day looking like 32 stubs and 8,679 words. It is finished,
and the symbol table in `splat/dungeon.bin_symbol_addrs.txt` records the four
distinct kinds of damage with the fix for each:

    spurious interior symbol      type:label          (NOT ignore:True -- see below)
    merged adjacent functions     shrink head, promote inner with type:func
    missing entry point           create with type:func
    one function across symbols   grow head, label the rest

**Every entry needs `segment:ovl_dng_lo20`**: the overlays share one VRAM window,
so an address alone does not say which object owns it, and without the attribute
splat loads the file, discards the symbols and reports success.

**`type:label`, not `ignore:True`.** Removing an interior symbol also deletes its
listing's LABELS, which other overlays reference because those addresses are
inside this unit's code and another object's data when that object is resident.
Patching them back into `extra_syms` by hand is treating a symptom -- five lines
went in that way before the right classification removed the need for all of
them.

**Before promoting an inner entry, grep for `D_lo20_<addr>`.** If anything
references it, leave the symbol merged and put several C definitions under it;
these are handler tables whose functions are stored rather than called, which is
why the carve merged them. That test is four for four at predicting the link.

**Ask the dry-run, not a stub count.** On 2026-11-26 I told three consecutive
agents there was no fresh code left, from a stub count and two units completing
in a row. There were **25 provisionable functions and 3,647 words** sitting
unclaimed at that moment, and a full sweep of 36 units found **87 functions and
24,586 words**. A bare stub count OVERSTATES the work (one unit's 33 stubs are
all fragments) and a park count UNDERSTATES it (a fresh stub has no park file).
Only the provisioner knows which stubs have a body an agent can be handed. A
dry-run over a unit with a LIVE AGENT prints `0 fn 0w` after refusing to
overwrite its copy, so read the refusal lines and dry-run the units nobody is
in.

**The remaining 190 stubs are 87 parks and 103 bare stubs.** The parks are
bodies already correct in shape and stuck on a small residue, each carrying a
priced table of rejected spellings -- **never re-run a priced cell**. Twelve of
them had a baseline that no longer reproduced, and three could not be spliced at
all, until 2026-11-26; `docs/dng-endgame.md` has that story and the two tool
fixes it took.

**The working procedure is `scratch/azure-dng/BRIEF-TEMPLATE.md`** (versioned
copy at `docs/agent-brief-template.md`), and `docs/matching-levers.md` is at
**1,814 entries**. Five agents at a time, one unit each, integrated with
`dngland.py` and gated on `make check` plus `make containers` -- five
byte-identical lines, which is the only authority on rodata placement and the
only check that sees a constant-pool duplicate.

**As of 2026-11-01 the resident executable is DONE: 1052 of 1052 functions,
41767 of 41767 words, 100%.** `make check` is byte-identical, `guard.py`
reports 0 asm stubs, `docs/near-misses/` is empty, and every jump table in the
image is placed (`docs/open-matching-problems.md` has the region map). The
remaining work is the overlays -- see **Scope** below, where the actual game
is.

## How the last ones went

Nothing here is needed to read the finished code; it is here because the
method that finished the project is not the method that started it.

The parks' headers carried a word count, a DIFF and `advise.py`'s aligned
findings, generated by `tools/decomp/parkstats.py`. `advise.py`'s verdict said
what class a park was in: `ALLOC` (every opcode, immediate and displacement
already matching; only register numbers differ), `SHAPE` (the C is wrong) or
`LENGTH` (word counts differ). `docs/landing-a-function.md` was the entry
point for an agent given a function name, and for `ALLOC` and shape search the
first move was the permuter (`docs/permuter-protocol.md`) rather than sweeping
by hand -- search costs CPU, reasoning costs context, and the measured marginal
cost of a landing rose 17x between 2026-10-23 and 2026-10-29 (3.6M raw tokens
per function to 61M).

**That stopped being true for the last thirteen.** Each had had the permuter
and `search.py` run on it without reaching a match -- func_8005B4D0 alone left
3753 permuter output directories behind -- so from 2026-10-30 they were worked
by hand from the dumps and the gcc source, with `verify.py` as the only
measurement. All thirteen functions landed on 2026-10-30/31 and 2026-11-01 went
that way, several of them after a permuter run
of six figures had failed to improve on the park's own base, and one of them
(func_800345B8, 546 words) the largest function landed in the project. func_80059F8C is the caution on hypotheses
formed from a park's findings rather than from the dumps: its 101 DIFF read
like fenced memory and every `volatile` spelling made it worse, the cause
being loop.c's block placement. func_8004E9EC is the caution on asm devices:
three of them had bought 33 words / 5 DIFF and could not buy the last
register swap, which one 3-byte struct copy -- a block move whose scratch
clobbers prune the parameter's preference -- gave for free. When a park's
remainder is a register assignment no source shape seems to reach, ask what
RTL IDIOM the target's instruction order implies before adding a device.
func_800345B8 is the caution on a park's own diagnosis: it carried three
confident mechanism claims across two passes and all three were wrong, while
the thing that landed it -- where two pointer assignments sit -- was never
named in any of them. Re-derive a park's diagnosis from the dumps; do not
inherit it. func_8004B954 is the caution on reading a park's DIFF: its 247
looked hopeless and was two words of LENGTH plus a positional shift, with
three register-only rows underneath. **Read `advise.py`'s aligned verdict,
never the positional DIFF, when deciding what a park is worth.** A triage in
`docs/carved-sweep.md` that called it a wrong-shape body was wrong.
func_8005B4D0 is the caution on a lever the park itself recorded: its two scan
loops had been written as explicit `goto`s on a 2026-10-27 lever worth 10
words, and that is exactly what held the function -- a goto loop carries no
`LOOP_BEG` note, loop.c never sees it, and nothing gets hoisted. **A lever is
evidence about the function it was measured on.** Reading the `.loop` dump,
which had never been read for that park, turned 333 DIFF into 76 and priced
the hoist decision in numbers the dump prints. func_8004CECC is the caution on
a park's own list of what a thing would take: its row named three ways the
target's copy could have survived jump2 and said no natural spelling produced
one, and the third way -- a non-SI mode -- was a one-byte struct away. **A
"nothing produces this" note is a record of what was tried, not a proof.**
And func_8005B4D0's second pass is the caution on a constant read out of a
dump: it corrected the first pass's `n_non_fixed_regs` from 28 to 30 on the
strength of a printed product, but the 62 it factored came from loop.c:3241's
strength-reduction threshold, `(loop_has_call ? 1 : 2) * (3 +
n_non_fixed_regs)`, not from move_movables' `1 + n_non_fixed_regs` at :532 --
two formulas three apart. 28 was right, and the giv line is a second witness
for it. **When a dump prints a product, check which formula produced it
before factoring.** Do not read
`docs/landing-a-function.md` as requiring the search
tools on these; its contracts (the landing gate, the DEVICE and park
contracts) still hold.

`func_8003CAA8` is not a function: it is `main`'s unreachable epilogue, split
off because it follows `main`'s infinite loop. Landing it is a spec change --
extend the `main` asm subsegment to 0x102c4 and start the C unit there.

## Scope: this is the engine, not the game

`slus_006.14` is 512 KB, of which ~43 KB is game code. `make check` verifies
**only** `slus_006.14`.

| file | size | code-bearing |
|------|------|--------------|
| `slus_006.14` | 0.5 MB | ~216 KB (43 KB game code + PSY-Q library + crt0) |
| `main.bin` | 2.5 MB | ~80 KB |
| `town.bin` | 16.1 MB | ~1.0 MB |
| `dungeon.bin` | 26.5 MB | ~7.3 MB |

So the overlays hold several MB of code against the executable's 216 KB.

**That paragraph used to say `dungeon.bin` had no splat spec, `town.bin` was
one 16 MB `bin` blob and nothing was started. All three are stale.** As of
2026-11-11 five code overlays are split, in the build, and byte-identical:

| overlay | vram | functions | words | median fn | max fn |
|---|---|---|---|---|---|
| `main.bin+0x21800` | `0x80088760` | 26 | 2,539 | -- | -- |
| `main.bin+0x25d000` | `0x80020000` | 241 | 7,487 | 20 | 290 |
| `main.bin+0x269000` | `0x80400000` | 263 | 8,271 | -- | -- |
| `town.bin+0xb000` | `0x80088760` | 1,815 | 70,244 | 24 | 797 |
| `dungeon.bin+0xa3000` | `0x80088760` | 863 | 85,616 | 64 | 1,817 |

For scale against the 41,767 words of this executable: town's overlay is
1.7x it, dungeon's 2.0x, and main's live overlay 18% of it.

**And on 2026-11-14 the dungeon overlay became a `c` subsegment**, which is
what opens it: `csrc/ovl_dungeon.c`, 863 functions, 85,616 words -- the
largest single block in the project, 1.6x `ovl_town` and 2.0x this
executable. Everything about working it is in **`docs/dungeon-sweep.md`**;
`docs/town-sweep.md` is still the operating procedure. The one fact to carry
out of it: **it is not town's overlay with different data.**
`tools/decomp/xsibs.py` -- new, and the first thing to run on any newly
opened block -- compares a unit's stubs against every function landed in ANY
container by opcode stream, reading the landed side out of the reference
images through each container's ELF, and reports **20 of 863 with a near
sibling at 0.88, 582 words, 0.7% of the block.** So it is 85,000 words of
reading rather than a renaming job.

The first day of sweeping it took the unit to **96 of 863 landed, one pair
parked, 4,317 of 85,616 words (5.0%)** -- and all but 67 of those came out of
three readings plus substitutions, because this block is built out of entity
families that differ only in their constants. See `docs/dungeon-sweep.md`
for which readings those were and which sets are left.

Unplaced code remaining, by 4 KB chunk with >=4 prologues and >=3 `jr $ra`:
`main.bin` **none** -- the one 12 KB run at `+0x21000` that this used to call
"too sparse to be code" was the `0x80088760` overlay, split 2026-11-11, so the
container is structurally complete -- `town.bin` 0.64 MB in 59 runs,
`dungeon.bin` 6.13 MB in 401 runs, the dungeon figure inflated by long
stretches of near-identical repeated blocks.

Three things about the overlays that change how they are worked, all in
`docs/overlays.md`:

* **No `$gp`-relative addressing in any of them** -- 0 refs across ~200K
  instructions, so they are `-G0`, which is confirmed by measurement
  (`func_80020924` is 24 words at `-G0` and 26 at `-G8`) and is forced anyway:
  GPREL16 reaches +/-32K from `$gp` = `0x80080994` and no overlay keeps its
  data in that window. The structural problem class that shaped most of this
  project (symbolic vs split addressing, the out-of-image constant base
  pointer) does not arise. `main.bin`'s overlay is a `c` subsegment as of
  2026-11-01 with per-unit `CFLAGS`/`MASPSXFLAGS` overrides in the Makefile,
  and is **complete: 241 of 241 functions, 7,487 of 7,487 words (100.0%)**,
  with all four containers byte-identical. **Its DATA is complete too, as of
  2026-11-09**: `0x80027E20..0x8002BB6C`, 15,692 bytes, 90 objects, all defined
  in `csrc/ovl_main_80020000.c` rather than `extern`-ed into a splat blob, so
  nothing of this overlay is in `splat/main.bin_undefined_syms_auto.txt` any
  more. `docs/owning-data.md` is the procedure and its §7 the end state.
  **It stopped being the only such block on 2026-11-13**, when the 0x80400000
  twin's data AND both halves of its rodata were owned too -- `0x80400000..
  0x804008A0` and `0x804089E0..0x8040C628`, 2,208 + 15,432 bytes, and not one
  undotted subsegment left in that segment. **And on 2026-11-13 the block was
  CARVED INTO ITS NINE TRANSLATION UNITS** -- ten files in `csrc/main/debug/`,
  because `c_server.c` splits at `func_804016D0`, plus a tail holding the
  statically linked PSY-Q library objects, libcard's own data and the state
  run. **The `.data` window is carved per unit too**, the same forced split
  the live block has: the units take the tables run and one object behind
  them takes the state run, because one object contributes one `.data` run. The nine `__FILE__` strings partition the rodata with no inference;
  six of the eight text boundaries are determined by the twin-to-live pair map
  and three are inferred inside narrow windows. docs/overlays.md, "Carving the
  twin", has the table and what the carve needed that the source split did
  not. The reason `c_server.c` is two units is specific to a -G8 block
  (owning-data §9.1): at -G8 all file-scope data is emitted before all text,
  so rodata that belongs *after* a jump table cannot share the table's unit.
  The rodata needed three units for a day, because a
  jump table also gets `BIGGEST_ALIGNMENT` and so wanted offset 0 of its own
  input section -- until the image was asked what the ORIGINAL toolchain did.
  `jtbl_8040007C` is at a 4-aligned address behind `c_server.c`'s own rodata,
  which no 8-aligning toolchain can produce, so this 4.0-SDK block's did not:
  `tools/decomp/jtbl_align.py` rewrites that one directive for that one unit
  and the third unit is gone. The 4.1 units keep the pad, measured in the live
  overlay's own object, and so do `ovl_town`'s two splits. owning-data §9.3 has
  the whole trail, including why the mechanism was right twice and the
  conclusion drawn from it wrong twice. That completed every block the
  project counted -- **1,293 of 1,293 functions, 100.0% of its words**. It is
  no longer true that there is no `INCLUDE_ASM` anywhere in `csrc/`: the debug
  twin below was opened as a `c` subsegment on 2026-11-09 and carries 261 of
  them. The nineteen landed in the second sweep were all read out of
  `cc1psx -O2 -G0 -da` dumps by hand, with no permuter, and in all nineteen
  the park's stated cause was wrong rather than its spelling.
* **`main.bin+0x269000` is the same source at `-G8`**, with more of its
  asserts compiled in, and its rodata names nine original translation units.
  Unit boundaries are where four previous dead ends turned out to be. One C
  source reproduces both blocks byte-for-byte, so every function in this
  overlay has TWO independent targets. It is dead code on retail
  (`0x80400000` is 8 MB dev-board RAM) but still has to be reproduced.

  **It is now being reproduced, and the reuse is measured rather than
  assumed.** As of 2026-11-09 it is a `c` subsegment -- 262 functions plus 3
  alternate entries, built at `-G8` through an exact-target Makefile override
  past the `ovl_%` `-G0` pattern rule -- and (as of 2026-11-13) **247 of its 263 functions are
  landed from C at 0 differing words**, with all four containers
  byte-identical. **Not one was decompiled from a listing.** Most came from the
  live overlay's own source with their references renamed through
  `tools/decomp/twinalign.py --symmap`, the rest from the `-G8` declared-size
  and increment-order levers, from the compiler switch below, and from the
  RESIDENT units
  (`csrc/unk_1C540.c`), which is where the `twin-only` functions come from:
  this debug build linked libcard's callers statically where retail calls
  them in the executable. For those, the renames were read off the block's
  own listings POSITIONALLY -- the Nth call in the resident body is the Nth
  `jal` here -- which is firmer than the similarity match that found the
  counterpart, and `func_8004F2BC`'s five calls fixed five symbols at once.

  **The block's last 23 functions are not decompilation work at all** -- 289
  words, 3.5% of it, above `func_804084DC`. They are PSY-Q library code, and
  this project keeps PSY-Q library code as assembly everywhere, including for
  the resident executable. Nine are BIOS call stubs (`addiu $t2, $zero, 0xB0;
  jr $t2; addiu $t1, $zero, <call>`), and `func_804087C8` matches
  `_ExitCard` (0x80069D78) at 0.90 masked -- whose own listing is
  `asm/psyq/libcard/END.s`, so the resident copy of that same code is
  assembly here too. Twelve of the 23 are named per module in
  `docs/twin-block-libcard.md`. They stay on `INCLUDE_ASM`, which makes the real
  remaining work 239 functions rather than 262. Rebuilding the LIVE overlay's own
  source at `-G8` and aligning its 241 functions against this block gives the
  scale of what is already in the tree:

  **THIS UNIT BUILDS WITH A DIFFERENT COMPILER as of 2026-11-11, and that is
  the single biggest thing to know before resuming it.** The block is a PSY-Q
  **4.0** build where the rest of the project is 4.1; two passes separate them
  (`reload_cse_regs` and split addresses) and both are Cygnus/SN additions over
  FSF gcc 2.7.2. SN never released 4.0's source, but 4.0's `cc1psx` reports
  `2.7.2.SN32.3.7 Build 0001` -- SN's build of FSF 2.7.2 -- so FSF 2.7.2
  stands in, built natively from the same `vendor/old-gcc` submodule
  (`make psx272-gcc`) and driven by `tools/psx272gcc`. No wine. 105 of the
  previously landed 106 functions were byte-identical under it untouched, the
  106th matched once a frame-padding device was deleted, and FOUR fabricated
  devices came out of the source. `docs/compiler-version.md`'s twin section
  has the provenance, the feature table and the measurements.

  **Re-measuring this block means re-measuring with THAT compiler.** `asmlib`
  resolves it from the Makefile, so `ovlverify`/`verify`/`advise`/`permimport`/
  `twinalign` all do it by themselves; a hand-rolled `tools/cdkgcc` command
  does not. And `rm -rf build/twinalign` after any compiler change -- that
  cache keys on the source mtime only.

  **What it unblocked, and what has since been taken.** `twinalign.py --todo`
  went from **1** mask-identical pair to **33**, and **32 of those 33 landed in
  one pass** -- 21 with nothing changed but their symbol names. Successive
  passes took the rest: stubs went **157 -> 16**.

  **THE UNTRIED LIST IS NOW EMPTY.** Every one of the 16 remaining stubs is
  accounted for: **15** are hand-written assembly that can never be C (nine
  BIOS call stubs, the libapi BIOS-patch routines, a `jr` into a data label,
  two delay loops), and the other **1** is covered by the single remaining
  park in `docs/near-misses/`. There is no function left to pick up cold; the work
  from here is cracking parks, and TEN of them fell on 2026-11-12 --
  func_80402CD4 to a loop-invariance marker, func_8040861C by blocking
  reorg's epilogue scan, func_80401E2C by pinning a sunk load ahead of an
  `la`, func_80406844 by reading `memcpy`'s alignment off a pointer VARIABLE
  rather than a type, func_80406720 with func_804070C4 by stopping reorg's
  BACKWARD scan out of a call's delay slot with an empty `asm`, and
  func_804010F0 with func_804012B0 -- the two state machines, parked at 2
  words for three sessions -- with an asm-only block between the last arm and
  the shared `out:`, func_80402508 by taking its live counterpart's loop
  spelling and then walking the string through a COPY of the pointer, and
  func_804022C8 by giving a register copy a memory dependence on the store
  above it so the scheduler stops hoisting it over the index pseudo.

  The compiler-blaming parks are worth naming as a pattern: three of the six
  had been written off as "the stand-in compiler is FSF 2.7.2 and not SN's 4.0
  build", and all three were levers in the tree the whole time. A park that
  blames the compiler is a hypothesis, not a finding, unless it names the pass
  and the guard.

  **THE PARKS: NONE ARE LEFT. func_804053A0 LANDED 2026-11-13** and it was the
  last one, in the project as well as in this block. Everything from here to
  the end of this block is the record of how the six fell; it is history now,
  not a work list.

  **SUPERSEDED 2026-11-13 -- READ THIS BEFORE THE ENTRIES BELOW.** Two passes
  of agents, each given one function, the procedure doc and NO context from the
  session that wrote these verdicts, took the parks from five to one. The first
  pass moved two of three:

      func_804034D8   6 differing -> 2
      func_804053A0   9 differing -> 3
      func_80404EA0   unchanged at 322/320, and now properly closed

  and then func_804034D8 and func_80404EA0 both LANDED, each of them on a park
  whose verdict said the stand-in compiler made it impossible:

      func_804034D8   LANDED -- stretch a rival quantity's live range so the
                      tied quotient loses the contest for $v0
      func_80404EA0   LANDED -- 322/154 -> 320/0.  Both of its findings were
                      TRUE and both were BYPASSED: a u64 widening multiply
                      with the magic in a plain local never lets the compiler
                      expand the division, so there is no CONST_DOUBLE magic
                      and no multiplier pseudo to tie the `mfhi` against.
                      `(u32)` on the product emits `mfhi` -- the C computes
                      the wrong half and the assembly fetches the right one,
                      which makes it the project's first device whose C
                      meaning differs from its bytes.
      func_804053A0   still parked at 3, and now with a FLOOR rather than a
                      verdict: see its entry.

  **THE SCORE ON COMPILER VERDICTS IS NOW 5 FOR 5 AGAINST.** Every park closed
  in this block on the grounds that PSY-Q 4.0 did something FSF 2.7.2 cannot
  has since landed. Not "had its central claim weakened" -- landed, byte for
  byte, every one. The
  mechanism in those write-ups was right nearly every time; what was wrong,
  every time, was the step from "this is what our compiler does with THIS
  source" to "no source reaches the target". Write the first and stop.

  **Both of the verdicts that moved were mine, and both were wrong in a way
  worth naming.** func_804034D8 was closed because the live twin
  func_80023258 is byte-identical and allocates the way our candidate does --
  which established that our output is REASONABLE for our compiler, and was
  read as establishing that the target was UNREACHABLE. Those are different
  claims and only the first was tested; one cross-block reference that
  refuses a `combine_regs` tie moved four words. func_804053A0 was closed on
  the compiler's own `-dS` trace, every word of which is true, and which was
  explaining a residue of a WRONG SHAPE: the seed is one five-byte object,
  `main_twin.h` declared it as a word plus a byte with a comment insisting it
  was "not a struct", and a `memcpy` that becomes one `movstrsi` insn took all
  six words. A trace explains the code you gave the compiler; it cannot tell
  you the code was the wrong shape, and the more exactly it explains the
  residue the more convincing the wrong shape becomes.

  The entries below are kept as the record of what was believed and why. The
  live numbers are in the park headers, which `parkstats.py` generates.

  - `func_804053A0` -- **LANDED 2026-11-13**, 82 of 82, zero differing. The
    LAST function in the project. It stood at 3 differing through three
    passes, all three words the `n / 3` sign correction: our
    `sra $a0,$s3,31 / mfhi $a3 / subu $a0,$a3,$a0` against the target's
    `sra $v0,$s3,31 / mfhi $a0 / subu $a0,$a0,$v0`.

    **What landed it is a three-part device, and the third part is the one
    nobody had tried.** `register s32 hi asm("$4")` with
    `hi = n / 3 + (n >> 31)` puts the highpart in $a0 -- combine cancels the
    `+` against the division's own sign correction, recog checks predicates
    and not the `"=h"` constraint, and reload spills HI and emits the
    `mfhi $a0` as that insn's output reload. On its own that is 10 differing,
    because `local-alloc`'s `combine_regs` hands the multiplier pseudo
    `qty_phys_sugg = {$a0}` off the same insn and `find_free_reg`'s half-open
    `[born_index, dead_index)` scan never sees $a0 live against a constant
    that dies where $a0 is born. So: `s32 k = 0x55555556;` before the
    division, which **cse1 adopts as the division's own multiplier** --
    `canon_reg` substitutes the equivalence class's first register and a
    block-local newcomer does not displace `k` -- and then
    `__asm__("" ::"r"(k));` immediately after, a use of the multiplier one
    insn past the `mult`, which makes $a0 live inside `k`'s range so
    `find_free_reg` strikes it and `k` falls to $v0. Empty template,
    non-volatile, no output, so it is not a scheduling barrier and emits
    nothing. The C computes exactly `n / 3`.

    **Three claims in the old entry were wrong and are worth keeping as a
    pattern.** "The constant has no C-level name" -- false, and naming it is
    free. "No C spelling puts the highpart in a GPR" and "`mfhi $a0` cannot be
    a reload register at all" -- both disproven on the second pass. And the
    corollary this entry advertised as worth more than the park, that the
    twin's `mfhi` family "needs the highpart in a GPR AND its co-operands
    elsewhere, which this `local-alloc` cannot do, so it is ONE compiler
    difference and not one per function" -- **that is the biggest of the
    four.** This `local-alloc` can do it. It took one extra reference to the
    constant, placed after the multiply, to break the tie that the whole
    corollary rested on. A claim about what an allocator cannot do, inferred
    from the spellings that happened to be tried, outranked the measurements
    it was built from for three passes.

    The park also carried a false SEMANTIC claim, which matters more than a
    false mechanical one: the third pass recorded a `union { long long d;
    s32 w[2]; }` form as "semantically correct, 3 differing" and the pinned
    variant of it as "1 differing, wrong code". The direction of the fold was
    backwards -- `u.w[0]` is never folded into `smulsi3_highpart` at all; the
    dumps show `mulsidi3_internal` with a surviving `(subreg:SI (reg:DI) 0)`.
    Check what a candidate computes before recording what it scores.

    What stayed from the earlier passes, all still load-bearing: the
    five-byte seed as ONE `movstrsi` (`memcpy` of a constant 5 bytes from a
    4-aligned symbol, worth six words over two explicit stores), the loop
    bound written as two comparisons rather than a conditional bound, and the
    element load through the group struct so the `addu` keeps the base as op0
    -- which is what the live counterpart func_80024818 writes. The park's
    `u8 *b; b = buf;` device is GONE: with the division device in place,
    `buf` used directly is 82/0 too. Lever 487 and the new division lever are
    in docs/matching-levers.md; the ruled-out spellings and their scores are
    at the site in `csrc/main/debug/cardinfo.c`.

    **The counterpart check was right about the compiler and wrong about the
    conclusion.** func_80024818 is landed, byte-identical, and its `n / 3`
    comes out in OUR shape -- the quotient in a scratch -- under 4.1; across
    the landed project there are 115 `mfhi` instructions and in none of them
    is the `mfhi` destination also the destination of the insn that consumes
    it, where the twin does it in all six. Every word of that is true. It
    established that our output is what the compiler does by default, and it
    was read as establishing that the target was out of reach. Those are
    different claims and only the first was ever tested -- the same error this
    block already names twice above, made a third time.

  - `func_804022C8` -- **LANDED 2026-11-12**, 63 of 63, zero differing. The
    park had the cause isolated and the verdict wrong: all seven words were
    register names, caused by the `q = w` copy being scheduled ahead of the
    `D_8009DDD8[idx][0] = 0` store so that it was live across the store's
    index pseudo. The park concluded no source spelling could move it, and
    the `-dS` dump says WHY: the copy and the store are both priority 1 and
    both ready for the last slot of the block, and `schedule_select`
    (sched.c:2615) breaks that tie on FUNCTION-UNIT HAZARD, where a store
    always outranks a register move -- `;; insn 97 has a greater potential
    hazard`. Reordering the source never reaches the LUID tie-break, which is
    why eleven spellings all measured 7. What moves it is a DEPENDENCE:
    an empty `__asm__("" : "=r"(w) : "0"(w), "m"(D_8009DDD8[idx][0]))`
    between the store and the copy, which emits nothing (output and input are
    the same variable) and makes the store unready for that slot. The
    companion half is the live counterpart's own `s32 (*tbl)[32]` plus the
    flag read into a local ABOVE the store: that makes the store's address
    opaque, so the load becomes an anti-dependence the store cannot pass, and
    the flag stays out of the branch's shadow. Levers 489 and 490.
  - `func_804034D8` -- NOW 112 of 112, 2 differing (2026-11-13). Written up
    below at 6 differing, ONE register pair, and the
    counterpart check says it is the compiler. The park's
    local-alloc-priority reading was tested against `qty_compare_1`'s own
    formula and does not hold: twenty-two spellings that move the reference
    count or the live range all measure the same. Then the live twin
    `func_80023258` (csrc/main/card_opt.c) -- landed, byte-identical, the
    same source down to the statement -- came out `div $2,$3,$2 /
    lw $3,420($9)`: quotient in $2, pointer in $3, OUR way round, in the
    shipped retail binary. The 4.1 compiler breaks this tie the way we do and
    the twin's 4.0 build breaks it the other way. The park now carries the
    counterpart's own spelling, the group struct `((UnkTwinGrp19C *)p)->ptrs`
    rather than flat word indices; it measures the same 6 and is the truer
    source to start from.
  - `func_80402508` -- **LANDED 2026-11-12**, 44 of 44, zero differing. The
    park's single remaining cause was right and the counterpart check closed
    it. Its live twin `func_8002225C` (csrc/main/card_mes.c, byte-identical)
    writes the glyph walk as a plain `while (*s != ' ' && *s != 0)`, and
    taking that spelling put the first 27 words byte-exact including the
    three separate 0x20 registers the park had named as the whole problem --
    leaving ONE difference, the preheader `lbu` reload, and two words short.
    Walking a COPY of the pointer (`t = s; ... s = t;`) keeps that reload,
    because the loop then has its own pseudo and cse1 has no earlier load of
    `*t` to propagate from. 44 of 44, zero differing. The live one walks `s`
    directly, so the two differ by exactly this one load.
  - `func_80404EA0` -- **LANDED 2026-11-13**, 320 of 320, zero differing, on
    the u64-widening-multiply device described above. The analysis below is
    kept because every mechanism in it is correct and still worth reading --
    the CONST_DOUBLE magic, the reload-register `mfhi`, the three routes that
    each get two of the three properties. What it got wrong was only the
    conclusion that a compiler was needed. The levers are in
    docs/matching-levers.md under "A u64 WIDENING MULTIPLY REACHES A REAL
    `multu` WITH A C-LEVEL MAGIC".

  **A CORRECTION AND A COUNTER-CORRECTION, SAME DAY, AND THE METHOD LESSON IS
  THE POINT.** func_80404EA0's last two words were written up as the
  mips.md:3208 large-constant split failing to fire on an unsigned division
  whose magic has bit 31 set -- `expand_mult_highpart` passes i1 = 0,
  `immed_double_const` makes a CONST_DOUBLE when i0 is negative, and
  `large_int` takes CONST_INT only. On top of that, it concluded the real
  cc1psx must have been built with a 64-bit HOST_WIDE_INT. forest asked why we
  would build the compiler with a 64-bit HOST_WIDE_INT when 64-bit hosts
  barely existed when this game was compiled -- the right question, and that
  conclusion is retracted and stays retracted. cc1psx was a 32-bit DOS/Win32
  binary; SN's base snapshot differing from FSF 2.7.2.3 right there explains
  the target's bytes just as well, and nothing here can tell them apart.

  **The retraction then over-reached, and that is the part worth recording.**
  The check that drove it was the right check -- find the live counterpart and
  see what our own build already does with it -- and it returned the wrong
  answer. `csrc/main/cardinfo.c`'s `func_80024390` does split the same
  0x91A2B3C5 magic. But its splitting divisions are the SIGNED ones: the
  file's own header says "`/ 60` unsigned for seconds, then `/ 3600` and
  `/ 60` signed", and its ONE unsigned division leaves 0x88888889 as a single
  `li`, exactly as the mechanism predicts. Signedness is also the clean
  control, measured on both compilers: `x / 3600u` is one `li`, `x / 3600` is
  `lui` + `ori`, same magic. So the MECHANISM was right all along and is
  re-established; only the build-host inference was ever wrong.

  **Two lessons, not one.** A mechanism that explains the bytes is a
  hypothesis -- it becomes a finding only when what it IMPLIES is checked
  against something independent. And a live-counterpart check only works if
  the thing the hypothesis turns on is read off BOTH sides first; here that
  was one word, "unsigned", in a comment the file already carried. Retracting
  a correct finding costs as much as keeping a wrong one. The counterpart
  check is still worth running on every other "it is the compiler" verdict in
  `docs/near-misses/` -- carefully.

  `func_804062F4` used to be listed here as blocked for a structural reason --
  it needs a 16-byte rodata template at 0x26976C and this unit's single dotted
  `.rodata` subsegment is already spoken for, so writing it as the local array
  initialiser the source has emits the template twice and main.bin comes out
  0x10 long. It landed on 2026-11-12 by copying the blob's own object instead;
  the carve into a second translation unit is NOT needed. **It remains true
  that the block is several translation units, like the live side's nine, and
  that our one `c` subsegment only works while the asm rodata blobs fill the
  gaps -- but nothing now forces the carve.**

  **TWO BUILD-LEVEL FACTS, both found on 2026-11-12 and both now in the
  Makefile.** The block's assembler EXPANDS DIVISION where the rest of the
  game's does not: main.bin holds exactly four `div` instructions, the live
  block's two are a bare `div`/`mflo`, and `func_804034D8`'s two carry the
  full aspsx check sequence. maspsx models that as `--expand-div`, which the
  Makefile now passes for this unit alone, and `asmlib.maspsx_extra_for_unit`
  reads that rule the way `cc1_for_unit` already reads the `CC` one. And
  `func_8007BEF0` -- this block's `exit` -- is **NORETURN**; that one attribute
  landed three functions, one of them the 265-word `open_card_events`, whose
  seven "unfilled" delay slots were reorg declining to steal from an assert arm
  it thought could fall through.

  **A FIXED-ADDRESS SCALAR DOES NOT CONFLICT WITH A VARYING-ADDRESS STRUCT,
  and this block keeps running into it from both sides.** cse's
  `note_mem_written` marks a store through a pointer `nonscalar` and
  `invalidate_memory` then spares fixed-address entries whose `in_struct` is
  clear; `sched.c`'s `true_dependence` excuses the same pair outright. So a
  global that must RELOAD after a store through a pointer, or a store that must
  not float past a load through one, has to be spelled as a STRUCT member.
  `csrc/main_twin.h` has a one-member `UnkTwinWord` for exactly that, used by
  D_801379A8/D_801379B0 (the two input words), D_80010208, and the three
  trailing template words D_8002D6A0/A4/A8.

  Every differing-word count in `csrc/ovl_main_80400000.c`'s "others" triage
  predates the compiler switch and is stale.

  **Eleven functions are parked in `docs/near-misses/`**, all of them with the
  body established and 1-6 words or one register pair left. Two of them --
  `func_80406720`/`func_804070C4` and `func_80406844` -- are the clearest
  evidence that `tools/psx272gcc` is NOT the 4.0 compiler: the first pair's
  live counterpart matches from the same source under 4.1, and the second
  needs a block move with an alignment no C type can ask for.

  **One trap from that batch, and it has fired twice since.** Six of the 32
  linked against the RESIDENT engine and every one measured 0 differing: the
  live source names some objects through `__asm__` aliases
  (`card_file_count`, `card_free_blocks`, `D_800814A0_a`), `twinmove` resolved
  only `#define` aliases, so the names survived the rename and `csrc/main.h`
  resolved them to resident addresses. `ovlverify` masks relocation targets and
  saw nothing; the container link caught it as 33 bytes in 2.5 MB. twinmove
  now resolves `__asm__` aliases, carries an alias suffix across the rename,
  and reports any that survive -- but the standing rule is the lesson: **a
  clean per-function sweep is a reason to build, never a substitute for
  building.**

  Two more cautions, both paid for on 2026-11-11. `twinalign` read only
  `csrc/ovl_main_80020000.c`, so once the nine-unit carve moved every live
  body into `csrc/main/*.c` it paired NOTHING -- every row came back
  `twin-only` at 0.00. And its pairing is arbitrary among identical-masked
  functions, so anchor on the already-landed ones rather than trusting a
  `--todo` row.

  | the twin's 8,272 words | fn | words | share |
  |---|---|---|---|
  | already identical, no source edits | 86 | 1,363 | 16.5% |
  | differs <=10% (an assert inserted) | 33 | 982 | 11.9% |
  | differs 10-40% | 67 | 3,159 | 38.2% |
  | differs >40% | 45 | 2,068 | 25.0% |
  | twin-only, no live counterpart | 32 | 700 | 8.5% |

  231 of 263 pair 1:1 with a function the live source already defines, and the
  32 that do not are engine code this build linked statically rather than
  calling in the resident executable -- 14 of them match an already-decompiled
  resident function exactly under masking (`func_804046C8` is `func_8004EEBC`,
  `func_80404B10` is `func_8004F2BC`, and nine 4-word PSY-Q stubs), and most
  of the rest sit at 0.7-0.85 against one, which is the assert pattern again.
  So **no function here needs decompiling from scratch**; what is missing is
  the asserts, which `tools/assertmap.py` reads out of this block, and the
  per-function register allocation they shift.

  **It is a DIFFERENT REVISION in places, and that is now measured rather
  than suspected.** The question used to be open: 37 assert sites do not
  obviously explain 139 divergent functions. Landing the first 86 answered
  part of it. Of those, 71 needed nothing but renamed symbols; the other 15
  differed only in immediates, and two of the four families cannot be
  asserts:

  * **Four of its tables hold one more entry.** `func_804038C8`,
    `func_80403738`, `func_80403B84` and `func_80403CD4` each want a loop
    bound of 4 where the live source has 3, with a 24-byte (one `UnkStrSet`)
    index shift beside it. `func_804038C8` also writes `0x22` where the live
    source writes `0x1A`, and `func_80402DC8` passes 6 where it passes 7.
  * **Its data is laid out differently**, by a constant word offset per
    structure: `-0x91`, `-0x90`, `-0x21`, `-0xD` and `+6` across the nine
    others. Those bodies index a plain `s32 *p` by word, so the deltas read
    out the layout difference directly.
  * `func_804025F8` carries eight bytes of locals the live source does not.

  So the two sources are close but not the same revision, which is the
  argument for keeping the twin's C separate (`csrc/ovl_main_80400000.c`,
  `csrc/main_twin.h`) until the block is finished rather than merging onto
  one source now. What is still untested is whether the 44 functions at
  <60% similarity are this same kind of small divergence or something
  larger; the asserts have not been put back in any of them yet.
* **town and dungeon have no such oracle.** None of town's 76 assert records
  is inside its big overlay, and dungeon has zero.

Inside the executable, measured in 4 KB chunks by zero density, Shift-JIS
density, MIPS prologue count and entropy:

**The first thing to know is that the 512 KB file is not the program.** The
PS-X EXE header gives `t_addr` 0x8002D000 and `t_size` 0x54800, so the loaded
image is file 0x800-0x55000 / vram 0x8002D000-0x80081800 -- 346,112 bytes --
and the last 176,128 bytes of the file (33.6%) are mastering slack the PSX
loader never reads. The earlier version of this table counted them as
"high-entropy data (packed assets)", which was wrong: nothing reaches them.
`azure libscan`'s `--end` default already knew the boundary; the splat spec
did not until 2026-10-30, and the tail is now the `tail_unloaded` subsegment.
`docs/data-map.md` has the full accounting and the evidence.

**The executable is now fully mapped: `splat split` reports 0 bytes
unknown**, and `make containers` stays byte-identical on all four containers.
Percentages below are of the 346,112-byte **image**, not of the file:

| what | bytes | % of image |
|------|-------|-------------|
| C translation units (text) | 167,596 | 48.4% |
| identified library/asm (`psyq/*`, `main`) | 57,408 | 16.6% |
| `.data`/`.sdata` owned by a C unit | 63,156 | 18.2% |
| `.rodata` owned by a C unit (pools and jump tables) | 25,208 | 7.3% |
| `data` subsegments, all PSY-Q's but 968 bytes | 30,868 | 8.9% |
| `rodata` subsegments, all PSY-Q's but 24 bytes | 1,876 | 0.5% |
| **unknown** | **0** | **0.0%** |

(Re-measured 2026-11-14, at the end of the day that owned the lot. The
`shiftjis` row is gone -- that subsegment type is not used in this container
any more. Of the 32,744 bytes still disassembled, **31,752 are PSY-Q library
data and rodata**, which stay assembly by the same policy that keeps the
library code assembly; the game's own share is 992 bytes and 968 of those
cannot be C.)

(splat's own report line reads 79.58%, not 100%. It drops every `data`,
`rodata` and `.bss` subsegment -- those segtypes inherit `statistics` from
`CommonSegGroup`, which aggregates subsegments they do not have, so their
bytes are never registered. It is a splat bug, and it means the headline
number goes DOWN as blobs are mapped out of `bin` into `data`. The `unknown`
line is unaffected and correct. `docs/data-map.md` has the detail.)

Of the 105,668 `data` + `rodata` bytes, **31,752 are PSY-Q library data and
rodata** placed at module granularity, and 73,916 are the game's. Two things
made that possible, both on 2026-11-01 and both written up in
`docs/data-map.md`:

- **The library stamp.** Every PSY-Q library carries one 8-byte record
  `50 73 <id> 15 9C <ck> 40 00` -- ASCII "Ps" plus a library id -- at offset 0
  of one designated module's section. All 18 libraries in `psyq/lib` carry
  one, so the id is a lookup table, and the seven in this executable each mark
  a section start exactly.
- **`.data` scanning.** `azure libscan` matches modules with relocation
  masking but only over `.text`. The same method applied to `.data` and
  `.rdata` places 31 library module sections with zero mismatching words,
  including all four libgte tables (`rsin_tbl`, `SQRT`, `rcossin_tbl`,
  `ratan_tbl`) and libc's `_ctype_`. 42 real PSY-Q names came out of the
  modules' export tables.

It also corrected two things in the config. The 0x69F4-0x7130 region is the
libraries' `.rdata`, not `.data` -- splat had been saying so on every run --
and the libcd/libgpu boundary was 24 bytes too late, filing libgpu/PRIM's
`"tpage: (%d,%d,%d,%d)"` under libcd. And the claim that
`ld_legacy_generation` groups a segment's subsegments by section, which two
yaml comments and `data-map.md` all asserted, is **false**; the real
constraint is `subalign: 4`. Correcting it completed the character-name list
at nineteen names, which the old rule had blocked at sixteen.

The binary also states its own layout. libsn/SNMAIN's 36-byte `.data` at
0x3E01C is the SN module descriptor, and it self-validates: `__text` +
`__textlen` is exactly `__data`, and `__data` + `__datalen` is exactly `_gp`.
It pins `.bss` at 0x800815C0-0x80088760, which nothing else in the file does.

**THE EXECUTABLE'S DATA IS OWNED AS OF 2026-11-14.** 416 bytes of the game's
own are still typed `data`/`rodata`, down from 70,308 that morning, and 392
of the 416 cannot be owned in C at all -- `gp_sbss` is `.sbss`, which a
definition emits as NOBITS. The other 24 are `tbl_660C` and `smf_magic`, not
worth a unit each. The 576 bytes above `__bss` (vram 0x800815C0, where
libsn/SNMAIN's descriptor pins it) are a `pad` subsegment: the linker never
emitted them and they are in the file only because `t_size` rounds up to a
2 KB sector. Six units did it:
`csrc/str/speakers.c` (1,472 bytes, 107 objects), `csrc/str/spells.c` (3,836,
103), `csrc/str/commands.c` (852, 36), `csrc/game_gp.c` (60, 10),
`csrc/gp_data.c` (2,508, 287) and `csrc/game_data.c` (60,588, 666). No
`rodata` subsegment of the game's is left.

**What is left is ATTRIBUTION, not ownership.** The last three of those files
hold data that belonged to the game's ~43 original translation units, in one
unit each, because the carve that would place it does not exist -- see the
measurement two bullets down. Each file's header says so, and all three
dissolve into the real units when a carve appears. The five, and the order to
work them, are in **`docs/data-map.md`, "What is left, in order"**; the two
things worth carrying out of it are:

- **`game_data` LANDED 2026-11-14 as `csrc/game_data.c`**, 666 objects in 668
  C objects, 60,588 bytes, and THE TEXT CARVE THAT WOULD SETTLE ITS OWNERSHIP
  IS NOT AVAILABLE. The reference signal is good -- 116 of the 127
  single-referenced objects fit a monotone link-order assignment, against a
  null whose maximum over 2,000 shuffles is 76 -- but eight of the eleven
  exceptions are `unk_72A8`, which is 305 functions and an ADDRESSING-MODE
  carve rather than one translation unit, so giving it one contiguous `.data`
  window would be a false claim. The oracle that would fix that is `$gp`
  membership, and `tools/tuscan.py` can now read it out of `build/csrc/*.o`
  (`--source objects`, sound because the container is byte-identical). **It
  is too sparse to carve with**: `--cores` reports 67 of 1053 functions making
  a `$gp`-relative access at all, 29 proven cores covering 8.5% of the block,
  and boundary windows up to 170 functions wide. So it went the way the gp
  region went -- a unit with no code, attribution stated as undetermined --
  which is also forced, because defining a small object of it inside a `-G8`
  unit would ask gas for a GPREL16 that cannot reach: the region starts
  0x16154 below `_gp`.
- **Its 1,072 relocations were checked exhaustively rather than sampled.**
  142 objects carry a symbol operand, naming 852 distinct symbols. The
  (address, symbol) pairs `dataverify.py` reports and the ones in the listing
  are the same set, with nothing in one and not the other. That check is the
  only one those words get: a relocated word is masked in the byte
  comparison, which is the bargain `ovlverify.py` makes for text.
- **`game_gp` LANDED 2026-11-14 as `csrc/game_gp.c`**, 60 bytes, and it
  turned the `game_data` argument above into a proof. Two relocations sixteen
  bytes apart inside `build/csrc/unk_72A8.o` -- `R_MIPS_HI16 D_800809A8` and
  `R_MIPS_GPREL16 D_800809B8` -- say that the function reaching the second
  was compiled in the unit that DEFINED it and the function reaching the
  first was not. Both are inside our `unk_72A8`, so `unk_72A8` is at least
  two original translation units over a 60-byte run, and no assignment of
  that run to our 38 units can be right. So the bytes went to a unit with no
  code, which is the only shape that cannot perturb a reference: defining
  them in `unk_72A8.c` or `gprel_72A8.c` would flip their absolute
  neighbours to GPREL16. Every relocation in both consumers was checked
  unchanged. It is also the first `.sdata` subsegment in the project;
  `auto_link_sections` gained `".sdata"` and was verified byte-identical
  before anything used it.
- **`gp_data`'s `.sdata` run LANDED the same day as `csrc/gp_data.c`**, 287
  objects and 2,508 bytes, the same data-only shape and for the same reason.
  The boundary was derived twice and the two agree: the last non-zero byte of
  the old blob is at rom 0x54C35 and `dataverify.py`'s section size puts the
  next yaml boundary at 0x54C38. `tools/decomp/dataverify.py`, written for
  the town overlay, needed one `WINDOWS` entry to work on the executable.
  The 968 bytes above it are `.sbss` and the 0x800-rounded tail of `t_size`
  and are NOT ownable in C at any `-G` -- a tentative definition is NOBITS --
  so they stay the `gp_sbss` subsegment.
- **NO ARRAY MAY START AT AN ADDRESS THAT IS NOT 4-ALIGNED**, which came out
  of that landing and is general. gcc 2.7.2's `DATA_ALIGNMENT` raises every
  `ARRAY_TYPE`, `RECORD_TYPE` and `UNION_TYPE` to `BITS_PER_WORD`, and
  `__attribute__((aligned(1)))` does not lower it -- measured, the attribute
  is ignored and `.align 2` is emitted anyway. Scalars keep their natural
  alignment, so such an object is written as one scalar per element. The
  drift from getting it wrong appears at the object AFTER the bad one.

The five formerly-unidentified code gaps -- 0x31CC4, 0x32934, 0x33234,
0x34BD0 and 0x362B4, 5,556 bytes in all -- are now `asm` subsegments, which is
what the bytes are. `azure libscan psyq` still names no module, at any
`--min-invariant` down to 2, but the **library** is settled by the data each
block reaches: the first three share libspu private state (`_spu_RQmask`,
`_spu_RXX`, `_spu_mem_mode_plus`) with S_INI, S_SK, SPU, S_CRWA, S_M_INIT,
S_M_UTIL and S_STSA, and the last two share libcd BIOS state (`CD_nopen`
among it) with BIOS_1/2/3. They are now `psyq/libspu/unk_*` and
`psyq/libcd/unk_*`.

Why `libscan` cannot name them has an answer too: the game's libspu/S_INI
`.data` matches ours exactly **minus the 8-byte library stamp**, which is also
why no libspu stamp occurs anywhere in the file. The game linked a libspu and
libcd build this project has no copy of. `azure libmatch psyq` still confirms
the library set is the right release (162 of 163 placed modules exact, mean
fuzzy 0.998).

The 817 functions carved as `unk_72A8` (294, 0x80033aa8-0x8003c9f8) and
`unk_1C540` (465, 0x80048d40-0x8005c9a8) are the game's own code, not SDK
modules: they call `AddPrim`, `GetTPage`, `ClearImage`, `RotTransPers4`,
`RotMatrix`, `CompMatrix`, `PushMatrix`/`PopMatrix`.

**The overlays were scanned too, 2026-11-10, and `main.bin`'s twin block
statically links its own copy of libcard** -- twelve modules at
0x271644-0x271848, currently twelve `INCLUDE_ASM` stubs in
`csrc/ovl_main_80400000.c`. That the tail is library code was already known
-- it is why the work above is counted at 239 and not 262, and why
`func_804087C8`'s resident twin was already tied to `libcard/END`; what is
new is WHICH modules the other eleven are, and their export names.
`town.bin`, `dungeon.bin` and the live 0x80020000 overlay are clean. Full table, evidence and the remaining steps are in
`docs/twin-block-libcard.md`, which exists so that `psyq/lib` -- an analysis
input, never a link input -- is no longer needed to finish the twin block.

## Before writing a function

Read `docs/matching-levers.md` -- the lever index for this compiler. Add to it
whenever a session establishes a new one.

Check the compilation context before sweeping source shapes; a bound computed
in the wrong context is void, not weakened. The context is: which functions
share the translation unit and in what order, each symbol's declared type and
size, the `-G` value, the struct layout, the flags.

## Hazards that have each cost a day

- **`make clean` deletes `asm/` and `assets/`, not just `build/`.** Recovery is
  `make clean && make splat && make`. Do not wire `splat` in as a build
  prerequisite -- it re-splits the 26 MB dungeon container.
- **`make splat` only clears `asm/nonmatchings`.** `SFILES` is a `find` over
  `asm/`, so a removed or renamed subsegment leaves its old `.s` behind and it
  keeps getting linked. Link failures on symbols from a deleted segment mean
  orphans in `asm/`.
- **Do not run `make splat` while anything reads those listings.**
- **FIXED 2026-11-02 by going native: concurrent `ccpsx` runs under one wine
  prefix cross-contaminate.** Measured 2026-10-29: at 8-way parallelism with
  distinct inputs, 2 of 80 outputs were *another input's* object, complete with
  its `.file` symbol -- a wrong answer that assembles. A per-invocation `TEMP`
  does not fix it (5/80 to 2/80); one prefix per parallel slot does (0/80).
  Nothing runs the compiler under wine any more (`tools/cdkgcc`), so this
  cannot happen; `tools/ccpsx` and the pool were deleted on 2026-11-02.
- **Every tool that shells out to the compiler must pass `-Ipsyq/include`**,
  not just `-Iinclude`. The failure is a misleading
  `gnu/stubs-32.h: No such file or directory` from the host headers, on every
  file at once, with `make` still green.
- **`verify.py` compares only the upper 16 bits of any relocated word.** A
  `%lo(SYM)+N` where the target has `%lo(SYM)` passes, and so does a jump-table
  reference pointing at the wrong place. `make check` is the only authority;
  treat a verify MATCH as "worth running make check on".
- **Declaration decides addressing.** A scalar or an array within `-G8` gets
  the assembler-expanded symbolic form; anything larger or an incomplete
  `extern u16 X[];` gets the compiler split.
- **splat's `%hi`/`%lo` rendering hides the difference** between a symbol
  reference and a constant address: a bare `lui reg, 0x8001` prints as
  `%hi(SYM)` whenever splat can pair it with a later `%lo`. Globals outside the
  loaded image (0x8002d000..0x8008875f) were constant addresses in the
  original, reached through a constant base pointer with the offset inside the
  index expression -- see func_80043568 in `csrc/unk_14934.c`. A symbol array
  with a *variable* index always materialises the whole address, so declaring
  such a symbol is a dead end.
- **The permuter's scorer handles relocations on both sides**, so a constant
  address raises the floor rather than breaking the search -- the penalty is
  constant and does not change the ranking. Only `func_8004AC3C` among the
  parks uses the idiom. `objdump_command` in a function's `settings.toml`
  resolves it if the zero floor is wanted.
- **Both of these died with wine on 2026-11-02** and are kept only so a
  stale listing or an old scratch file is recognisable: `cc1psx` output had
  CRLF line endings, so the CR had to be stripped before matching labels; and
  wine's filesystem was case-insensitive, so `zz_gA.s` and `zz_ga.s` were one
  file, the compiler wrote the wrong one, exited 0, and the caller died with
  FileNotFoundError on a file it had "written". The native compiler emits LF
  and writes the path given to `-o`.
- **grep needs `-a` on the psyq headers** (CRLF plus extended ASCII makes grep
  treat them as binary and find nothing silently).
- **Scratch belongs in `scratch/`.** `.gitignore` covers `scratch/`, `zz*.c`
  and `b[0-9]*.py`.
- **A park's rejected variant is evidence only against the source it was
  measured on.** After any shape in a function changes, re-measure the
  rejections. `search.py` does this mechanically and costs no tokens.
- **`search.py` has been run greedily over every park within 8 DIFF** (17 of
  them, 2026-10-27) and no single change improved on any base. It explores
  source shapes, so it cannot reach a `local-alloc`/`sched1` tie-break. It is
  still the right first move on a park whose remainder is not yet diagnosed.

## Open TODOs

1. **The overlays**, which are where the actual game is and are now the only
   large thing left: 8.4 MB of code against the executable's 216 KB.
   `docs/overlays.md` has the mechanisms; `progress.py` has the state.

   `town.bin`'s overlay is the one in progress and has its own operating
   procedure in **`docs/town-sweep.md`**: the nine-step loop, the work ranking,
   the verbatim subagent brief with a measured list of what in it is
   load-bearing, the traps, the parks, and what is established about its
   types. Start there rather than here when continuing it. `main.bin`'s overlay
   is complete, and `town.bin`'s is too. `dungeon.bin`'s was converted from
   `asm` to `c` on 2026-11-14 and is the front that is open now, at 67 of 863
   functions; **`docs/dungeon-sweep.md`** is its entry point, and the yaml's
   boundary error was fixed on 2026-11-09 before the conversion.

   **Two things about the ranking, as of 2026-11-02.** Run
   `tools/decomp/nearsibs.py <unit> --groups` BEFORE `worklist.py`: it finds
   the sets that are one source with small edits, which `families.py` masks
   only `jal` targets and i-type immediates and so cannot see. It found a
   four-function collision sweep that landed as **1,334 words from one reading
   plus substitution** and reported 2,820 more words of candidates in the same
   run. And the FAMILY pool is nearly drained -- `worklist.py --summary` went
   from 69 families of 2+ totalling 1,892 words to 37 totalling 675 over one
   session, against roughly a thousand twinless functions. The unit of work is
   now a CLUSTER: functions sharing a caller, a callee, a record layout or a
   near-identical shape.

   **State on 2026-11-09: `town.bin` IS DONE, and with it the whole project.**
   All three ovl_town units are 100%: `ovl_town` 1,203 of 1,203 functions and
   53,192 of 53,192 words, `ovl_town_800BF3F0` 612 of 612, `ovl_town_800BEBA4`
   100%. `progress.py` reports the project total as **3,103 of 3,103 functions
   and 119,577 of 119,577 words, 100.0%**; `guard.py` reports **0 asm stubs**
   and `docs/near-misses/` holds no parks. `make check` and `make containers`
   are byte-identical on all four outputs. The last function to land was
   `func_800AC4C4` (797 words, the town's map-cell POLY_FT4/LINE_F4 pass);
   its mechanism is the last section of `docs/matching-levers.md`.

   The paragraph this replaced recorded the state at the end of 2026-11-04 --
   1,811 of 1,818 ovl_town functions, 7 stubs project-wide, all of them parks.
   Those 7 were retired one at a time over the five days that followed.

   TEN parks have now been RETIRED by solving them rather than giving up, and
   the last four of those went in one session: func_800B8E08 (139 words, 5
   DIFF, on one extra statement that moved an UNRELATED symbol's high/lo_sum
   pair), func_800AD138 (432 words, 9 DIFF, the biggest -- its copy turned out
   to be reload's via update_equiv_regs, not combine's, which the park had
   argued from for weeks), func_800A9ADC (20 words, 3 DIFF, after 73 earlier
   spellings and a 142k-candidate permuter run) and, before them, the
   func_800A64C0 splat mis-split, which was a build-structure problem rather
   than a matching one.

   Two parks were closed the other way in the same session and the negatives
   were worth keeping: func_800B9260 (73 words, 2 DIFF) and func_8009CDB4
   (6 words, 5 DIFF). Both reach 0 only through a tautology with two identical
   arms, and both refusals are recorded with the mechanism rather than the
   number. func_8009CDB4's park was also found to be CARRYING A FALSE CLAIM --
   the device it named as reaching 0 measures 5 -- which is the argument for
   re-measuring a park's own assertions before building on them.
   (The 2026-11-03 figures this paragraph used to carry were 1,456 functions,
   84.2% of the three units and 90.1% of the project; the earlier 2026-11-04
   ones were 1,459 functions and 90.3%.) Take these from `progress.py`, which
   now also counts old-style (K&R) definitions; `DEF_RE` requires `\)\s*\{`
   and was missing two of them, 132 uncounted words.

   **The most recent two were retired by a function that shares no call-graph
   edge with either of them**, and that is the most reusable fact in this
   section. func_800B6FB8 and func_800B72B8 write six halfwords off one record;
   both had the word count right and both had permuted all 720 orders of those
   six stores, bottoming out at 13 and 11. Those figures reproduced exactly --
   their measurements were sound. Their FRAME was wrong: the six fields are
   three PAIRS, each park held the pairing consecutive and searched inside it,
   and the answer writes the FIRST element of all three pairs and then the
   SECOND of all three. One of them had cost about 2,900 compiles.

   So: **a park is a statement about a search space, and the thing to question
   is what it held constant.** That has now paid three times. And a park on a
   SIBLING -- same record, same source fragment, no caller and no callee in
   common -- was invisible to every provisioning route until
   `provision.py`'s route (i2), which now reports a park sharing a global and a
   field offset with the target.

   **The town overlay is now THREE translation units, not one.** A park that
   matched at 366/366 words with zero differing instructions, and another at
   138/138, were blocked by nothing in their own code: `cc1psx` emits
   `.align 3` before every jump table, and one table sat at rodata offset
   0x114C, which is 4 mod 8, so compiled inside one big unit it gained four
   bytes of pad the reference does not have and the container came out eight
   bytes long. The reference is not missing an alignment -- the whole ORIGINAL
   translation unit sat at 4 mod 8, which is what `subalign: 4` and
   `SUBALIGN(4)` in the generated linker script reproduce. Splitting those
   functions into a unit whose rodata STARTS at 0x114C makes every `.align 3`
   inside it a no-op and both land. The split points, 0xc14c and 0xc1a0, are
   the two `splat` had suggested in `town.bin.yaml` from the beginning;
   0xc1a0 is a boundary CONDITION, not a choice, and the yaml says why.

   So: `csrc/ovl_town.c` (to 0x800BEBA4), `csrc/ovl_town_800BEBA4.c`
   (0x800BEBA4..0x800BF3F0), `csrc/ovl_town_800BF3F0.c` (the rest). Four
   consequences that bite:

   - `brief.py UNIT PREFIX FUNC...` must be given the RIGHT unit per target.
   - Overlay units compile **`-G0`**, and the new ones silently inherited the
     resident's `-G8` at first: a landed 27-word function compiled to 29 with
     `cc1psx`'s output IDENTICAL in both contexts, because the whole
     difference was in the flags. The Makefile now carries an `ovl_%` pattern
     rule so a fourth unit needs no edit. Teaching `asmlib.py`'s two `-G`
     parsers to read pattern rules was NOT optional: they parse only explicit
     targets, so the pattern made them default to 8 for every overlay and
     silently re-measure two parks ten words longer -- the failure their own
     docstring calls "silent in the worst way".
   - Carving separates a call site from a callee defined across the cut. An
     address-take fails loudly; a plain call rides an implicit declaration and
     silently changes codegen.
   - The clang-format total is **36**, not 37: the carve duplicates the
     3,026-line preamble, so one preamble complaint now costs 3. A single
     doubled blank line took the total to 39 before it was fixed at the root.

   The campaign is driven by `tools/decomp/batcher.py`, which partitions
   every remaining stub into groups by shared callees and globals weighted by
   rarity, slot-chain edges and address locality. It reports **429 stubs,
   14,381 words, 71 groups** at a 200-word target. The groups at the head of
   that list are single large functions, not families -- the largest remaining
   stub is 475 words -- so the batch economics have inverted since the family
   era: one agent per function, with the templates coming from
   `provision.py`'s relatives, the C-file neighbours and idiom greps rather
   than from a sibling.

   `tools/decomp/provision.py` now builds a brief's whole provisioning block
   (six routes to a relative, callee classification with position markers, the
   masked address-taken symbols, arity leads). It has had **nineteen defects
   found by the agents using it**, which is the point: a wrong provisioning fact
   is cheap to emit and expensive to act on, so it is worth having one place to
   fix instead of a habit to remember.

   The 0.88 nearsibs seam is exhausted. Lowering it to
   `--ratio 0.80 --min-words 16` opened **187 pairs / 9,544 words**, of which
   this batch took 1,543. Beware the transitive closure at that ratio: the
   largest "component" is 66 members chained together and is not a family.
   Work the tight components. All three units sweep clean -- **1,456 names
   verified, 0 nonzero** apart from the documented benign `func_800C3050`
   off-by-one (its multi-line declaration's first line) -- and both
   `make build/town.bin` and `make check` are byte-identical. Read that number, not just the absence of failures: until
   2026-11-03 the sweep was verifying ONE function out of 618 and reporting
   clean, because splat prunes a landed function's listing and the recipe's
   closing `grep -v ' 0 differing'` swallowed the hard exit. `ovlverify.py` now
   falls back to the reference binary via the ELF's section LMA, and the recipe
   prints its own coverage. See docs/town-sweep.md, "A sweep that verified
   nothing". `docs/matching-levers.md` is at **434 levers**, as `leverindex.py` itself
   reports. Take that number from the tool, not from a `grep -c` of headings --
   the two count differently and a heading grep over-reports (it said 371 when
   the tool said 368). Commit `8122e23` carries the wrong figure for that reason.

   The cluster seam has NOT run out, and the way to reopen it when it looks
   drained is to lower the threshold: `nearsibs.py` at its default ratio had
   fallen to 3 sets / 326 words, and `--ratio 0.88 --min-words 24` opened
   **32 sets / 3,494 words** -- including the thirteen-member bind family (356
   words, the largest single landing of the sweep). After the 2026-11-03 batch
   it still lists roughly **20 sets and ~1,500 words**.

   Two batch-level lessons from 2026-11-03, both expensive to relearn:

   * **Six of six clusters landed, and six of six agents found an error in
     their brief.** None was in the analysis; all were in the provisioning --
     a template of the wrong arity, a function named as landed that lives in
     another unit, a misattributed source comment, a miscounted symbol class,
     a broken tool invocation, and a discriminator asserted without being
     measured. There is now a pre-send checklist in `docs/town-sweep.md`.
     Budget for the brief being the weak link, not the matching.
   * **This repo can have another session working in it.** On 2026-11-03 a peer
     session refactored the eleven carved `gprel_*` units and the Makefile
     concurrently (landed as `3b58483`), including `tools/decomp/asmlib.py`,
     which is the compile path every measurement goes through. A whole-tree
     checksum tripwire flagged all of it as an agent rule violation and nearly
     got it reverted. **Scope a tripwire to the files you own**, check mtimes
     before concluding anything, and verify a shared tool's change is
     comment-only (tokenise HEAD vs worktree with comments and layout
     stripped) rather than assuming either way.

   The three biggest landings of that session all came from CLUSTERS whose
   members were handed to one agent together, and the pattern is worth
   repeating: the collision sweep's -Z and +Z members plus their forwarder
   (**640 words**, `func_8008D0B8`/`func_8008D5C4`/`func_8008CF48`), the window
   draw with eleven looked-up callee prototypes (**466 words**,
   `func_800970FC`), and a twin pair that is one source with a `-` written `+`
   (**192 words**, `func_80097AD0`/`func_800A895C`). None of the three needed a
   permuter.

   The richest remaining cluster is the one where the CALLERS are already
   landed and so are the callees: `func_800B0024`/`func_800B3734`/`func_800B4D64`
   each have a landed `s32 f(u8 *s, void *p)` caller and seven or eight landed
   callees, which is as much context as this unit ever gives you.
2. Devices stay in a number of landed functions, each deliberate and each
   documented at its site with what it is worth and what was ruled out.
   `grep -rn "DEVICE:" csrc/` is the index -- 34 markers as of 2026-11-02,
   fewer than that distinct devices, since a paired device is marked in both
   arms. Many are plain C (a phantom zero, a duplicated arm, a degenerate
   `do/while(0)` placed for its `NOTE_INSN_LOOP_BEG`); the ones spelled with
   `__asm__` are the ones to revisit if a better shape turns up.

   **A LANDED DEVICE'S WORTH IS RE-MEASURABLE**, and the contract in
   `docs/landing-a-function.md` saying it is not -- repeated in several of the
   comments -- is wrong. Build the container and diff the one function against
   the reference, taking its range from the linked elf's symbol table: output
   offset is `lma + (vram - vma)`, NOT objdump's "File off"; `make`'s recipe
   runs `tools/check.py` and fails the target on a mismatch, so use `-k` and
   test a real failure by whether the binary came out older than the sources;
   and a function's end is the next STRICTLY GREATER symbol address, because
   `nm -n` lists the `func_8004437Cw` aliases at the same address.

   Doing that on 2026-11-02 found four comments' figures had drifted with
   their unit's context (unk_2879C 3 -> 6 DIFF, unk_154BC 1 -> 4,
   unk_2CDC0's `zz` 2 -> 11) and **one device no longer load-bearing at all**
   -- func_8005B4D0's dead `v = D_80085458`, removed. Re-run the removal
   before trusting any "worth N words" in a DEVICE comment.
3. Two device comments have been WRONG about what C can express, so read a
   "not expressible" note as a record of what was tried. func_8003E758's
   memory clobber -- this item used to be the open decision on it -- is gone:
   a `volatile` re-read does the reload and the instruction order, a
   degenerate loop around it supplies the reference weight on `q`, and the
   pair MATCHes. func_8004A574's `"+r"(v)` operand, which its comment called
   impossible in C, is a `do { } while (0)` around the call; only the `$4`
   clobber is left there.
4. Deferred type merges, each held back for a stated reason -- read the reason
   first: four scratchpad typedefs (Unk3DBD0SP/Unk463ECSP/Unk44D24SP/
   Unk3CCB0SP), Unk800E3E48 into Unk42710, and the RotAverage4 prototype
   disagreement (`s32 *` against `u32 *`).
5. `tools/lib2ar.sh` references a path under `$HOME/scratch` and does
   `basename $1 .LIB` against a lowercase `.lib`.
6. **The node payload thread**, legibility rather than matching:
   `UnkNode` is a 0x20 header and now ends with `u8 payload[0]`, so
   `(u8 *)n + 0x20` can be `n->payload` and `p[-4]` can be
   `((UnkNode *)p - 1)->unk_10`. Eight sites landed in `faa8e5f`, all free;
   142 are left, 108 of them in `ovl_town.c`, and the work is establishing
   each base as a node rather than measuring. **`docs/node-payload.md`** has
   the loop, the one query that counts the sites correctly, and the two
   traps.
7. **The 0x80020000 overlay is carved**, 2026-11-10: its nine translation
   units are `csrc/main/*.c` and `csrc/ovl_main_80020000.c` is data only.
   `docs/overlays.md`'s "Carving the nine" has the evidence per boundary and
   says which four are inferences. The unit map table above it is marked
   SUPERSEDED for this overlay; three of its results were wrong.
   **The data is carved too**, as of the same day: each unit's `.data` sits at
   the end of its own file, and `csrc/ovl_main_80020000.c` is down from 966
   lines to 168, holding only the state run -- the overlay's `.bss`, which
   cannot be `.bss` and cannot go with the units, because a unit can only own
   the FIRST of the image's two data runs. The per-unit partition is
   determined except one inferred cut (the message pool and its tables, put
   in `memory.c`, alternative `cardsme.c`), and it is confirmed independently
   by the two residue words falling on the only two misaligned unit
   boundaries. Also there: the twin is the Japanese build and its per-unit
   Shift-JIS text names `cardbk.c` as the saved-game summary panel. What is left is the per-window head fields: `UNK_CARD_GROUP` is
   still one macro over six files, so naming them means six declarations that
   agree on the tail.

## Running agents on this

A fresh `general-purpose` agent pointed at `docs/matching-levers.md` costs far
less than a fork of the main session: measured 212K tokens / 47 tool calls for
func_80044D24 against ~890K / 326 for a fork, which inherits the whole
conversation and pays for it every turn. Give it the function, the documents to
read, and an explicit instruction not to run `make splat`, not to touch
`csrc/`, and not to commit.

Do not kill a long-running agent -- its measurements are in its context. Ask it
to report what it has, which caps its remaining turns and still yields them.

**Measured again on 2026-11-02, over twelve agents in two batches of six, all
twelve of which landed.** Cost per agent ran 77K-127K tokens (median ~100K),
17-44 tool calls, 2.5-12 minutes wall clock, for functions of 25-82 words. The
spread is almost entirely the LEAD: the cheapest runs were the ones handed a
landed relative with its line number and a hazard screen already done, the
dearest were the ones that had to settle an arity from a grandcaller or search
a 28-point spelling grid. Six in parallel is the right width -- they do not
contend, and the main session can land small functions by hand meanwhile, which
is how 29 functions came out of two agent batches.

Two things that only show up at that width. **Agents working in parallel
produce signature CONFLICTS that each of them measures as 0 differing**, because
a narrow parameter or a pointer type can be invisible inside one function and
decided only by the other -- two such conflicts in one batch, both resolved at
merge time by re-measuring in the unit. And **a landed function's agent REPORT
is worth more than its code**, because it carries the call-site readings: three
functions landed from recipes handed over in another agent's report without
their dumps being read at all. Ask every agent, explicitly, what it established
about its callees and callers.

`docs/town-sweep.md` carries the brief and a measured list of what in it is
load-bearing. The short version: a landed relative quoted with its line number,
the word count read off the listing header, the jump-table and rodata screen
done for them, a unique scratch filename, verification in a merged copy of the
unit with a positive-control count, and a demand for a table of every spelling
measured rather than a verdict.
