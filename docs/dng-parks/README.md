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

## State of the remaining parks -- UPDATED LATE 2026-12-01

Ten parks. `func_b05_80174228`, `func_s70_80024C14`, `func_lo16_8001E994`,
`func_lo16_8001D5D8` and `func_b27_80174BEC` all landed today and their parks
are gone; `ovl_dng_s70` and `ovl_dng_b27` are both at 100%.

Figures are each park's own stated header figure, EXCEPT `func_s03_80024020`
and `func_s05_8002401C`, which are the dispatcher's own measurements from a
pristine splice this session -- stronger evidence than a header.

    park                        target   built    gap   rows
    func_s65_8002458C              873     873     +0     11   <- being worked
    func_s03_80024020              357     357     +0     22   <- being worked
    func_lo16_800165B8             398     398     +0     50
    func_s27_80024E64              650     650     +0    139
    func_s11_80024004              502     502     +0    140
    func_s62_80024DAC             1130    1130     +0    280
    func_s05_8002401C              842     847     +5    192
    func_lo16_8001A768             280     287     +7    125
    func_lo16_80019AF8             774     738    -36    423
    func_lo16_8001AC4C            1288    1326    +38    716

**SIX are word-exact, so only six have a row count that means anything.** For
the other four the length difference inflates every aligndiff bucket, and
ranking the directory by rows orders them mostly by an artifact of their gaps.
Rank those four by GAP and close the gap before reading the rows.

### Reading this table by script: there are now NINE header wordings

A dispatcher script that collected these by regex silently dropped FOUR of
eleven parks on its first pass, and the two parks rewritten later the same day
added two more wordings it also missed. **Print which pattern matched each
park and treat an unmatched park as UNMATCHED** -- the cross-park coincidence
that resolved three parks today was invisible while four of them were missing
from the table. An inventory with holes is worse than no inventory.

### RESOLVED 2026-12-01: THE THREE SHORT PARKS HAD ONE SHARED CAUSE

`func_s11_80024004` (-21), `func_s03_80024020` (-18) and
`func_s05_8002401C` (-17) were ONE idiom. In all three the target held the
second parameter `b` in MEMORY at its own incoming argument home -- the
offsets prove the slot is the arg home and not a vars slot, `frame_size + 4`
in all three -- while each candidate kept it in a callee-saved register.

The mechanism is one local-alloc tie suppressing a register-pressure cascade.
`combine_regs` (`local-alloc.c:1831`) refuses a tie when `reg_qty[input] < 0`,
and `local-alloc.c:470-473` sets that exactly when a pseudo is referenced in
MORE THAN ONE BASIC BLOCK. So the lever is a reference in a second basic
block; one instruction-free pure-input asm supplies it, the tie breaks, a
call-crossing allocno is added, and `b` -- ninth and last to fit in nine
callee-saved registers -- falls out to its `REG_EQUIV` home. Plain C cannot
buy the reference: a cancelled pair is inert at every position measured,
because combine folds the two `addiu` away before flow counts references.

This also refuted `func_s05_8002401C`'s recorded blocker, that the asymmetry
was "an artefact of the target's own higher pressure ... no source change
reaches it". `combine_regs` reads only `reg_qty`/`reg_basic_block`/
`reg_n_deaths` and nothing about global pressure, and `local_alloc` runs
BEFORE `global_alloc`, so the causality is one-way: tie first, spill second.

**Where the parks went after it:** s11 to word-exact at 502/502 (227 -> 140
rows); s03 overshot to 2 over, then went word-exact at 357/357 with 22 rows
once the surplus was traced to a `j`+`nop` TRAMPOLINE caused by the asm
inhabiting a `break` arm (`jump.c` only deletes a block holding nothing but
the jump) and the device was moved to the loop's increment block, which the
target already has; s05 overshot to 5 over, and four of those five words are
load-shadow `nop`s -- see its park for the exact `final_prescan_insn`
condition and why no cast, no asm and no reorg reading can remove one.

**`func_lo16_8001A768` (+7) may be the fourth member.** Its candidate saves
one more callee-saved register than the target, and the target reloads `$t0`
from `0x90($sp)` where the candidate has no such load -- the same "target
holds in memory what the candidate holds in a register" shape, in the same
family. Not confirmed: nobody has read its `.greg` yet. Its park says what
would settle it. Note its surplus is NOT nops, so the s05 analysis does not
transfer.
