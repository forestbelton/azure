# Parked candidates for DUNGEON.BIN's 116 carved objects

One file per function, named for the function: `func_b01_80172628.c`. The
names carry their unit's tag, so no two agents ever write the same path and
the directory needs no per-unit subdivision.

These are unit FRAGMENTS, not self-contained park sources: a body here needs
its unit's declaration block to compile. State those declarations in the
header, between `DECLARATIONS` and `END DECLARATIONS` markers, in the form
`docs/dungeon-parks/README.md` describes -- that convention is shared and the
reasons behind it are written up there.

Nothing here is built. The function is still an `INCLUDE_ASM` stub in
`csrc/ovl_dng_*.c`.

## A park here is usually a park for a WHOLE FAMILY

1199 of this block's 2575 stubs are exact copies of a sibling
(`tools/decomp/dngfam.py`). Before parking, run

    python3 tools/decomp/dngfam.py FUNC

and put the copy count in the header. A residue on a 46-copy representative
is worth 46 times what the word count says, and that is what decides whether
it is worth another day.

### AND A PARK IS A PARK FOR THE FAMILY, SO CHECK FOR ONE BEFORE WRITING ONE

`func_s20_80026010` and `func_s21_80025BA0` are one family -- the same 170-word
body -- and they are parked in TWO FILES, by two agents, at 23 and 16 aligned
differences. Each file's header says the other member "is still an
`INCLUDE_ASM`, so there was no landed sibling to read": both agents found the
twin STUB and neither looked for a PARK on it. That is a whole agent-run of
duplicated measurement, and it is invisible unless someone asks.

So before you write a new file here:

    python3 tools/decomp/dngfam.py FUNC          # every member of the family
    ls docs/dng-parks/                           # is any member already parked?

If one is, **update that file instead of writing a second one.** A park that
moves from 23 differences to 16 with ten more rows in its table is the result;
a second file at 16 that does not know about the first is two results that
cannot be read together.

If the figures came from two different C SHAPES -- as those two did -- say so
in the file and keep both tables. The disagreement is evidence: those two
parks appear to contradict each other on whether the array-ref or the integer
address form matches, and the resolution (symbol base vs pointer-local base)
is a spelling neither agent tested. You only see that with both tables in
front of you.


## WHEN A PARK LANDS, DELETE ITS FILE

After batch 12 two of the seven files here named functions that were already
landed, so an agent told to `ls docs/dng-parks/` would have taken one for an
available residue. This directory means "still a stub and still measured",
and a file that is neither makes it lie.

Delete the file in the same change that lands the function. Nothing is lost:
the mechanism and the load-bearing spellings belong in the landed function's
comment in `csrc/`, anything that transfers to another function belongs in
`docs/matching-levers.md` -- which is indexed and which the brief tells every
agent to read -- and git has the file itself at its full content if anyone
ever wants the whole rejected table back. A third copy in a directory nobody
opens is not an archive.


## KNOWN GAP: `parkresidue.py` CANNOT MEASURE TWO OF THESE SIX

`parkresidue.py` reaches the carved block's parks as of batch 12 and
reproduces four of their headers exactly (func_s69_80024C38 at 4,
func_s21_80024050 at 61, func_s14_80024AE4 at 65, func_b12_80173FDC at 97,
func_s27_80024E64 at 152). Two SKIP, and both for the same kind of reason --
splicing a park's `DECLARATIONS` block into a unit that has since grown its
own declarations breaks a DIFFERENT, already-landed function in that unit:

    func_s20_80026010    CompileError in func_s20_80024EF4
    func_s21_80025BA0    CompileError in func_s21_80024A68

So those two headers' figures are currently UNVERIFIED by tooling. Treat them
as the landing agent's measurement rather than a reproduced one, and if you
pick one up, re-measure before you believe its number.

The fix belongs in `parkresidue.adopt()`, which already exists to reconcile a
park's declarations against the unit's: it needs to drop a park declaration
the unit now defines or declares incompatibly, rather than adding a second
one. A hand-rolled splice is NOT a substitute -- one written during batch 12
omitted that reconciliation entirely and duplicated a `typedef struct` the
unit already had, which fails with `redefinition of struct' and looks like a
broken park.

## State of the remaining parks, 2026-12-01 -- AND SIX OF ELEVEN HAVE A WORD GAP

Figures below are each park's OWN stated header figure, collected by reading
the headers, not re-measured. Four of the eleven headers needed a distinct
regex to read at all (there are seven different wordings in use across the
directory), so if you automate this, **print which pattern matched each park
and treat an unmatched park as unmatched** -- an inventory that silently drops
four parks is worse than no inventory.

    park                        target   built    gap   rows
    func_b27_80174BEC              484     484     +0      8
    func_s65_8002458C              873     873     +0     11
    func_lo16_800165B8             398     398     +0     50
    func_s27_80024E64              650     650     +0    139
    func_s62_80024DAC             1130    1130     +0    280
    func_lo16_8001A768             280     287     +7    125
    func_s05_8002401C              842     847     +5    192   <- moved 2026-12-01
    func_s03_80024020              357     359     +2     76   <- moved 2026-12-01
    func_s11_80024004              502     502     +0    140   <- moved 2026-12-01
    func_lo16_80019AF8             774     738    -36    423
    func_lo16_8001AC4C            1288    1326    +38    716

**UPDATED 2026-12-01: SIX ARE NOW WORD-EXACT** -- `func_s11_80024004` joined
the five, `func_s03_80024020` went from 18 short to 2 OVER, and
`func_s05_8002401C` from 17 short to 5 over (see the resolved cross-park lead).

`func_s03_80024020` briefly read 357/357 and that was NOT word-exact: it was
a splice defect cancelling against a real 2-word surplus. The unit declares
`func_800BCB04` below the splice point, so the spliced body's calls became
implicit `int f()` -- worth 2 words and 3 rows in the other direction. The
tools are fixed (`parkresidue.adopt` takes the splice position now) and the
honest figure is 359/76. **A gap of +0 that appears the same day two separate
faults were in play deserves a second look, not a celebration.**

Only a word-exact body has a row count that means anything. For the five that
still have a gap the length difference inflates every aligndiff bucket, and
ranking the directory by rows puts them in an order that is mostly an artifact
of their gaps. Rank those five by GAP, and close the gap before reading the
rows at all.

### RESOLVED 2026-12-01: THE THREE SHORT PARKS HAD ONE SHARED CAUSE

`func_s11_80024004` (-21), `func_s03_80024020` (-18) and
`func_s05_8002401C` (-17) were ONE idiom, and the lead below was correct.
In all three the target holds the second parameter `b` (a `UnkVec *`, passed
in `$a1`) in MEMORY at its own INCOMING ARGUMENT HOME -- `sw $a1,
<frame+4>($sp)` in the prologue, then `lw $t0/$t1, <frame+4>($sp)` at every
use, plus the load-delay `nop`s -- while each candidate kept it in
`$fp`/`$s8`. The offsets prove the slot is the arg home and not a vars slot:
frame 0x50 -> 0x54 (s11), 0x58 -> 0x5C (s03), 0xA0 -> 0xA4 (s05).

All three bodies are the same donor-family state director, and all three
contain the same case-0 facing-walk loop. In that loop the target gives the
BIASED coordinate (`(v << 6) + 0x20`) its own callee-saved register and the
candidates tie it to the `andi 0xFFFF` output. That tie is local-alloc's
`combine_regs` (local-alloc.c:1831), which refuses when `reg_qty[input] < 0`,
and local-alloc.c:470-473 sets `reg_qty = -1` exactly when the pseudo is
referenced in MORE THAN ONE BASIC BLOCK or dies more than once. One
instruction-free pure-input asm -- `__asm__("" ::"r"(y));` as the first
statement of the loop's `break` arm -- supplies that second-block reference,
unties the chain, adds the missing call-crossing allocno, and `b` (the ninth
and last to fit in nine callee-saved registers) falls out to its `REG_EQUIV`
home. Plain C cannot buy the reference: a cancelled pair is INERT at every
position measured, because combine folds the two `addiu` away before flow
counts the references.

    park                   was        now        note
    func_s11_80024004   481 / 227  502 / 140  WORD-EXACT
    func_s03_80024020   339 / 208  357 /  80  word-exact only because the
                                              unit's missing func_800BCB04
                                              prototype costs 2 words; with
                                              it, 359 / 76
    func_s05_8002401C   825 / 363  847 / 192  now 5 words OVER

Two things that cost the earlier agents the result, and both are definition
faults rather than arithmetic faults. The s05 park had recorded "the
asymmetry is an artefact of the target's own higher pressure ... no source
change reaches it" -- false, because `combine_regs` reads only
reg_qty/reg_basic_block/reg_n_deaths and `local_alloc` runs BEFORE
`global_alloc` (toplev.c:3585 vs :3617), so the causality is one-way. The
s03 park had recorded "NEITHER IS REACHABLE BY DECLARING MORE LOCALS, AND
THAT IS THE MEASURED FINDING OF THIS PARK" -- the measurement was right and
the conclusion was the wrong shape: a fourth local changes neither gate.

Also found: `csrc/ovl_dng_s03.c:58` carries `s32 func_800BCB04(s32, s32,
s16);` BELOW this function's `INCLUDE_ASM` stub, so `parksplice` drops the
park's own copy as rot and the spliced body sees an implicit `int f()`. The
park reproduced 337/211 instead of its stated 339/208 until the declaration
was restored. Same class as the `csrc/ovl_dng_lo16.c` defect already in the
brief; the fix is to move it into the top block.

### The original lead, 2026-12-01: THREE PARKS ARE SHORT BY NEARLY THE SAME AMOUNT

`func_s11_80024004` is -21, `func_s03_80024020` is -18 and
`func_s05_8002401C` is -17. Three bodies landing within four words of each
other, all SHORT -- the candidate missing instructions the target has -- is
the shape of one shared idiom rather than three unrelated faults. Each park
records itself as a one-member family per `dngfam.py`, so this is NOT
replication: they are different functions, which is what makes a common cause
interesting rather than tautological.

Nobody has looked for it, because a park agent sees one function and this is
only visible across the directory. Worth one pass: diff the three parks'
residue partitions against each other and look for a target idiom all three
are missing. If it is one mechanism it is worth ~56 words across three parks,
and all three become measurable for the first time.

**This is also the standing argument for keeping the inventory honest.** The
three-way coincidence was invisible while four of the eleven parks were
dropping out of the table on a regex miss.
