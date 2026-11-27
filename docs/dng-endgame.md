# The DUNGEON.BIN endgame: the remaining work is PARKS, not fresh bodies

Written 2026-11-26 at 87.8% (6,563 of 6,825 functions, 262 stubs, 78 parks),
because the dispatch pattern that got here stops working shortly and it is
better to say so before the briefs start coming back empty.

## What is actually left

**Fresh, unparked, unheld work: about 28 functions in eight units.** Measured
with `provision_batch.py <unit> --dry-run`, which drops parks and fragments, so
these are the numbers that matter rather than the stub counts:

| unit | functions | words |
|---|---|---|
| b57 | 3 | 1,993 |
| s37 | 4 | 1,224 |
| s33 | 4 | 923 |
| s70 | 4 | 862 |
| b38 | 3 | 832 |
| b23 | 3 | 809 |
| b19 | 2 | 540 |
| s25 | 5 | 306 |

Plus whatever the five live agents do not land.

**Everything else -- the large majority of the 262 remaining stubs -- is parked
or fragmented**, and three units that look like big blocks are not:

* `lo20`: 40 stubs, but **33 are fragments** and provisioning yields nothing.
* `lo16`: 20 stubs, **19 parked** (and all six that could not even be
  measured are now measurable; two are word-exact).
* `b31f`: 11 stubs, **10 parked**, and the eleventh is the 849-word body whose
  jump table is 4-byte aligned and therefore cannot meet the gate at all.
* `b29`, `s56`, `b22`: 0 provisionable each. Their remaining stubs are all
  parks.

**So the stub count overstates the available work by roughly eight to one.**
Pick targets with the dry-run, never off `progress.py --by-unit`'s stub column
-- its `parked` column reads 0 even for units with nineteen park files, which
is how a whole afternoon's worth of bad picks happens.

## Why the brief has to change shape

A unit brief says "land these N stubs, here is your donor route". That is the
right shape while fresh bodies exist. For a park it is the wrong shape, because
a park already HAS a body, a measured residue and a priced table of rejected
spellings -- the work is not writing C, it is finding the one axis nobody has
probed.

**What has actually cracked parks today**, in order of how often:

1. **A lever that did not exist when the park was written.** The b07 park sat at
   one row with 26 spellings measured flat and a compiler-source argument that
   it was unreachable; it landed on two lines once someone read the *whole*
   predicate in `cse.c:838` and found the second disjunct. **So a park's
   "closed" axes are only closed against the levers of the day it was written.**
2. **A sibling landing in the same family.** The same park's residue was closed
   by an agent working the equivalent body in a different unit, who met the row
   fresh.
3. **A tool fix.** Six lo16 parks were unmeasurable for reasons that were in
   `parksplice`, not in the parks.

**None of the three is "think harder about the park".** A park brief should
therefore carry: the park's own priced table (so it is not re-run), the levers
added since its date, and the names of its family's landed siblings.

## The three bodies that can never meet the gate

Not parks -- held, and they should not be handed to anyone as work:

* `func_b31f_801730AC` (849w) -- its jump table is 4-byte aligned, so a C
  `switch` cannot place it.
* `func_b29_8017088C` (150w) -- splat labels a Shift-JIS rodata word as the
  function's first instruction, so the target word count is 151 and a
  byte-correct body can never measure 0.
* one b31 body with its table in `asm/data/` -- a compiled `switch` emits a
  second copy and the container shifts.

Everything else is reachable as far as anyone has shown.


## A tool change that made the park set WORSE, and why it is recorded here

Three of the six remaining unmeasurable parks fail on `conflicting types`
against a **project header** rather than against their unit --
`extern u8 D_800814A8[];` in a park against `include/structs.h:1242`'s
`extern u32 D_800814A8;`, with the unit perfectly innocent. `parksplice`'s
`drop_known` only ever consulted the unit, so none of its three drop rules
could see the clash.

**Widening `drop_known` to the project headers took the park set from 73
measured / 6 skipped to 55 / 24.** It was reverted immediately.

**Why it backfired, as far as one measurement shows:** the unit is a closed
list of what that unit declares, so "the unit already has this" is a safe
reason to drop a park's copy. `include/structs.h` and `csrc/ovl_dungeon_decls.h`
are the whole project's declarations, so a symbol appearing there does NOT mean
the park's declaration is redundant -- many parks deliberately re-declare a
shared symbol with the narrower or array type their body needs, and dropping
that leaves the body reaching for a type the header does not give it. Eighteen
parks depended on exactly that.

> **So the three header-clash parks need the OPPOSITE of a drop: the park's
> declaration has to stay and the HEADER's has to be the one not in scope**,
> which a splicer cannot arrange. They are per-park repairs -- reconcile the
> park's body to the header's type, or rename its local declaration -- not a
> tool fix.

Two incidental findings from the attempt, both worth keeping:

* `_PROJ` computed with two `dirname`s from `tools/decomp/<file>.py` lands on
  `<root>/tools`, not the root. Every header open then failed into an
  `except OSError: pass` and the change appeared to do nothing at all, which
  cost a round of debugging before the regression was even visible. **A silent
  fallback hid a wrong path, and then a wrong path hid a bad idea.**
* A sweep of 79 parks is the only way to see a change like this. Measuring the
  three parks the change targeted showed them still skipping, which read as
  "no effect" rather than "no effect here, catastrophe elsewhere".
  **Re-measure the WHOLE set after touching a shared splicer.**


## MEASURED: the "sibling landing" route is CLOSED for every current park

This note lists three things that have cracked parks, in order of how often:
a lever that did not exist when the park was written, a sibling landing in the
same family, and a tool fix. **The middle one is measured and it is empty.**

    park family sizes (dngfam.families)   {1: 82, 2: 1}
    parks with a LANDED family sibling    0 of 83

**Eighty-two of the eighty-three parks are ONE-MEMBER families.** That is not a
coincidence: a family with a landed member gets its body replicated by
`dngclone`, so it never stays parked. Parks are, almost by construction, the
functions with no copy anywhere.

> **So for the parks that remain, only two of the three routes are live: a NEW
> LEVER, or a TOOL FIX.** Do not write a park brief that tells an agent to look
> for its family's landed siblings -- `dngfam` has none to offer.

### And `dngfam` would not have found the one sibling that DID crack a park

`func_b07_80170E54`'s park was closed by `func_b08_80170E7C` -- the same
function in another unit, which that agent described as "the park's body with
the symbols relinked". **`dngfam` puts `func_b07_80170E54` in a family of
one.** The normalisation that makes two bodies one family did not match across
those two units, so no amount of consulting `dngfam` would have pointed from
one to the other.

**What did point there was `jtcheck`: both bodies carry the same 12-entry jump
table.** So for finding a park's real siblings, **a shared JUMP TABLE is a
better signal than `dngfam`'s instruction families**, and
`docs/dng-shared-tables.md` is the file to consult rather than `dngfam`.

### One honest correction about how this was measured

My first pass at this printed "83 of 83 parks are in a multi-member family",
which was a bad loop of mine -- it counted every park found in any family,
size-1 included, and labelled the total "multi-member". The figure that matters
(0 with a landed sibling) was right in both passes, but the sentence around it
was wrong until I spot-checked three parks against their own headers, which
state their family size. **A park header that records `dngfam` says
"one member" is a check on the tooling, not just a note to the reader.**

## I ASSERTED "NO FRESH CODE LEFT" WITHOUT RUNNING THE DRY-RUN, AND IT WAS FALSE

Recorded because this document already warns about exactly this confusion and I
made it anyway, in a BRIEF, three times running.

After two units completed in a row I told three consecutive agents *"There is no
fresh code left in DUNGEON.BIN -- every remaining stub is a PARK"* and shaped
their briefs around park work. Then I counted, and the counts disagree:

    INCLUDE_ASM stubs in csrc/        225
      ... that have a park file        84
      ... with NO park file          141

and `provision_batch --dry-run` on the units holding most of those 141:

    lo20    0 fn      0w   fragments:33     <- all fragments, correctly 0
    s24     5 fn    790w
    s45     5 fn    971w
    s49     5 fn    627w
    s54     5 fn    601w
    s66     5 fn    658w
            -----------
            25 fn  3,647w of FRESH, PROVISIONABLE WORK

> **The cost was three briefs pointed at the hardest work in the project while
> 3,647 words of ordinary stubs sat unclaimed.** Park work yields a closed axis;
> a fresh unit yields functions.

**The rule, and it is already written above:** `provision_batch --dry-run` is the
only authority on what is provisionable. A stub count is not, a park count is
not, and "the last two units completed" is not. **Run it before every claim
about what is left, including -- especially -- a claim inside a brief.**

The failure mode is specific: `lo20` alone holds 33 stubs that are all
fragments, so a bare stub count overstates the work by a third on its own, while
the park files undercount it because a fresh stub has no park. **Neither number
is the answer and the dry-run is.** Note also that a dry-run over units with
LIVE AGENTS prints `0 fn 0w` after refusing to overwrite their copies -- so
read the refusal lines, and dry-run the units nobody is in.

## 12 OF 83 PARKS HAVE A CORRUPTED BASELINE, AND NOBODY HAD SWEPT FOR IT

A park's figures are its whole value -- the first instruction in every park brief
is *never re-run a priced cell*. So a park whose baseline no longer reproduces is
worse than no park: it sends the next agent to attack rows that are not the
body's fault.

An agent found one: `func_lo16_8001EF0C` was recorded at **264/4**, and one of
those four rows came from `parksplice` dropping the park's own **refined**
`UnkDungeonSlot` (with `s8 unk_02`, which that park's own fact is about) in
favour of the unit's coarser `u8 unk_02`. **Its real baseline is 264/3.**

I sweept all 83 parks. **Twelve are affected:**

    TYPEDEF the unit defines differently   2   func_lo16_8001EF0C, func_lo16_8001CFB8
    PROTOTYPE the unit declares differently 10  func_b27_80174BEC, func_b29_80172FC0,
                                               func_b31f_8016FCE4, func_b32_80174428,
                                               func_b55_80170F84, func_lo16_800165B8,
                                               func_lo20_80026EC0, func_lo20_80027A20,
                                               func_s27_80024E64, func_s72_800247C0

> **The prototype warning already existed and printed loudly.** It had simply
> never been run across the corpus, so ten parks were carrying it unnoticed --
> including `func_b31f_8016FCE4`, which an agent spent a session on today. **A
> warning nobody aggregates is a warning nobody sees.**

The typedef case was silent until now, and is the sharper hazard, because a
field's width changes promotion and sign-extension rather than just a call.
`parksplice` now reports a DIFFERING tag definition as loudly as a prototype,
and prints both spellings side by side; an IDENTICAL one stays a quiet drop,
because that genuinely is nothing.

**What to do with an affected park:** re-measure its baseline FIRST and correct
its header, before trusting any cell in its table. Dropping the park's
declaration is still the only option that compiles -- the two cannot both be
present -- so this is not a bug to fix away, it is a fact to surface.

**And the general rule:** every tool warning in this project needs a
corpus-wide sweep, not just a per-invocation print. This is the same failure as
the masked `ovlverify` count and the OK-without-write `dngland` -- a check that
passes wrongly, or warns where nobody is reading.

## THREE PARKS COULD NOT BE MEASURED AT ALL, AND NO INVENTORY SHOWED IT

Beyond the twelve parks with a corrupted baseline, three could not be spliced at
all -- so their recorded figures were simply unreachable. Each failed for a
different reason and all three were invisible, because a park's figures are
recorded when it compiles and nothing re-checks them afterwards.

**1. The unit DEFINES a function the park declares.** `drop_known` matched the
unit's declarations only, and a definition's head does not end in `;`, so when a
sibling landing turned a stub into a definition the park's prototype survived and
the splice died on `conflicting types`. Fixed by matching a definition too -- the
definition is the strongest statement of the truth, so the park's prototype goes,
loudly. **`func_b29_80172FC0` went from unmeasurable to 492 words / 7 rows.**

**2. A MULTI-BODY park's definition against the UNIT's prototype.** A park that
joins fragments carries several definitions, and the unit's preamble may declare
one of them differently -- `conflicting types` with nothing in the PARK to drop.
The reverse direction is now handled: the unit's prototype for a function the
park defines is removed **in the spliced copy only, never in `csrc/`**, together
with that function's `INCLUDE_ASM` (or the assembler reports `symbol is already
defined` from `include/labels.inc`, which names the symbol but not the fact that
two files are providing it). **`func_lo20_80026EC0` now measures** -- at 17 words,
which is its HEAD FRAGMENT, so that park needs `pairverify`, not `ovlverify`.

**3. A genuinely broken DECLARATIONS block.** `func_lo20_80027A20` still fails on
undeclared identifiers. That is the park's own content, not a tool fault, and it
needs an agent to repair the block before any figure in it means anything.

> **Two of the three were tool faults and one is park content.** The pattern
> worth keeping: when a park will not splice, read WHICH error -- `conflicting
> types` is a declaration reconciliation the tool should do, `symbol is already
> defined` is a stub the tool should remove, and an undeclared identifier is the
> park's own block.

Regression-checked after all three changes: `func_s25_800244A0` 117/2,
`func_s29_80024088` 81/3, `func_b31f_8016FCE4` 332/3 -- all unchanged.

## A BACKLOG ITEM, MEASURED AND DEFERRED: 290 `incompatible pointer type` WARNINGS

`declcheck` reports **290** of them across the tree, concentrated in a few
units:

    ovl_dng_s21  29    ovl_dng_s41  13
    ovl_dng_s20  29    ovl_dng_s37  13
    ovl_dng_b23  27    ovl_dng_b42  12
    ovl_dng_s18  18    ovl_dng_b31  12

Almost all are the same class: a body declares `RotTransPers`,
`SetDrawArea` or `LoadImage`'s out-parameters as `s32 *` and casts to match,
where `psyq/include/libgte.h` declares them `long *`.

> **An agent measured the fix as FREE on one body: spelled `long`/`(long *)`
> it is 122 words / 0 differing, byte-identical output, and `declcheck` goes
> clean.** So this is a real cleanup with a known-zero cost, not a risk.

**Why it is not being done piecemeal:** it touches committed units, and every
one needs re-verification plus a container gate afterwards. Doing it while
agents hold those units is how a good landing gets reverted by mistake -- which
happened once today for exactly this reason. **It wants one dedicated batch
with no other work in flight**, and it is worth doing because a warning class
this large is noise that hides the one warning that matters.

**And the inheritance path is worth knowing:** these spread by DONOR. An agent
copying a landed body's spelling copies its warnings verbatim; one reported
inheriting six that way and fixing them in its own copy for free. So the count
grows with replication unless a donor is cleaned.

## THE REMAINING FRESH WORK, AS OF 2026-11-26 EVENING

**15 units, 24 functions, roughly 6,900 words**, from a `provision_batch
--dry-run` over every unclaimed unit (not from a stub count -- see the entry
above about the day I got that wrong):

    s51  1 fn  746w     s11  2 fn  605w     b18  2 fn  386w
    b17  2 fn  722w     b24  1 fn  530w     s13  2 fn  386w
    s04  2 fn  676w     s35  2 fn  474w     b04  1 fn  377w
    s60  2 fn  623w     s20  2 fn  457w     s69  2 fn  159w
                        b37  1 fn  451w     b09  1 fn  150w
                                            b40  1 fn  105w

Plus whatever the five units in flight hand back. **Re-run the dry-run rather
than trusting this table** -- it is a snapshot and the file says so.

> **The small units at the bottom are not filler.** `b09` at 150 words and
> `b40` at 105 are one body each, and a one-body unit with a landed sibling has
> been the cheapest landing in this sweep all day.

## AND THE 290-WARNING CLEANUP IS STILL DEFERRED, DELIBERATELY

Three independent bodies have now measured the fix FREE (122/0, 153/0, and one
agent spelling `RotTransPers`'s out-parameters `(long *)` with `declcheck` going
3 warnings to 0 at an unchanged 153/0). So the cost is known to be zero.

I looked at starting it while five agents held unrelated units, and stopped:
the top eight units are ~20 careful cast edits each, every one needs its body
re-verified and the whole thing needs a container gate, and **a half-done pass
is worse than none** because the remaining warnings still hide the one that
matters. The shape of the fix is now recorded, so the batch is cheap when it
gets its own slot:

    arg 2 of RotTransSV wants `SVECTOR *', arg 3 wants `long *'
    (the sites pass scratchpad addresses cast `(s32 *)`)
    RotTransPers / SetDrawArea / LoadImage out-parameters want `long *'
    against libgte.h, where the bodies declare `s32 *' and cast to match

**Do it as one pass with nothing else in flight**, unit by unit, re-verifying
each unit's bodies and gating once at the end.

## dngclone CARRIES THE DONOR'S SYMBOL NAMES INTO THE REPLICA'S PROSE -- SIX INSTANCES

A replicated body's comment can name the DONOR unit's functions as though they
were local. `csrc/ovl_dng_s09.c` said the body was "installed as the +0x10 step
by **func_s12_80024020's** spawn loops and by its case 4" -- and nothing in
`ovl_dng_s12` installs it. `func_s09_80024020` does, at lines 117 and 242 of the
same file.

**An agent read that sentence as naming the real caller.** It happened to point
at the right DONOR, so the residue helped rather than hurt that time, which is
exactly why it survived this long -- a wrong comment that gives the right answer
by accident does not get reported.

A sweep for a comment in one unit naming another unit's function as an
*installer* finds **six**:

    ovl_dng_b08   func_b09_80172BAC's case ...
    ovl_dng_b19   func_b15_80170D28 installs ...
    ovl_dng_b55   func_b01_80170A44 installs ...
    ovl_dng_s08   func_s09_80024020's case ...
    ovl_dng_s09   func_s12_80024020's spawn loops ...   <- FIXED 2026-11-26
    ovl_dng_s68   func_s12_80024020 case ...

**ALL FIVE CHECKED OUT AS LEGITIMATE. The sweep found ONE defect, not six, and
the caution above was the thing that mattered.** Verified one at a time:

    b08   "THE TWIN IS THE LANDED func_b09_80172BAC (csrc/ovl_dng_b09.c)"
          -- correctly names a twin, with its file. Not an installer claim.
    s08   "func_s09_80024020 (itself the relink of func_s12_80024020)"
          -- correctly names the donor CHAIN, explicitly.
    s68   "func_s12_80024020 (the same skeleton, the same dress block ...)"
          -- correctly names the donor.
    b19   my pattern matched inside a function BODY, not a comment sentence.
    b55   same -- a definition, not an installer claim.

So two of the six hits were my regex matching code rather than prose, and three
were comments doing exactly the right thing: naming the donor and saying it is
the donor. **Only `ovl_dng_s09` actually claimed a foreign function as its
installer**, and the difference is one word -- those three say "the twin is" or
"the relink of", and s09 said "installed by".

> **The lesson is about my sweep, not about the comments.** A pattern for
> `func_<other>_<addr>'s case` or `... installs` cannot tell a donor
> ATTRIBUTION from an installer CLAIM, because both name a foreign function in
> the same grammatical position. I reported six and hedged that some might be
> legitimate; the hedge was load-bearing, and mass-editing would have replaced
> five true sentences with false ones.

**If you sweep for this again, match on the CLAIM and not the name:** `installed
.{0,40}by func_<other>_` is the shape that is wrong, and `the twin is`, `the
relink of`, `the donor` are the shapes that are right.

## `parkcheck --splice` DOES NOT HAVE THE GAP THAT WAS REPORTED

An agent reported that `--splice` "is not checking against the committed unit's
own declarations", because its park passed the check while its `DECLARATIONS`
block still named a typedef the unit already has -- and its own HAND splice into
a pristine `csrc/` failed with `redefinition of struct UnkDngS58Name12`.

**Checked: the tool is right and the hand splice is the wrong comparison.**
`parksplice` reconciles a park's declarations against the unit before compiling
-- that is `drop_known`, which is the whole point of it, and on this park it
reports `dropped 9 declaration(s) the unit already has`. The splice then
measures **746 words / 94 aligned differences**, which is exactly the figure the
park records. A hand splice does not run that reconciliation, so its failure
says nothing about the check.

> **Worth stating because the instinct was right and the conclusion was not.**
> Testing a tool against a manual re-implementation of it only works if the
> manual version does what the tool does. Here the step it skipped IS the
> feature. If I had taken the report at face value I would have logged a bug in
> the one check that found five broken parks today, and someone would have
> "fixed" working code.

**What a park must still satisfy** is that it is self-contained *given* that
reconciliation: everything the body needs, with duplicates the unit also
declares being harmlessly dropped. That is what `--splice` verifies and it is
the right contract.

## FOUR PARKS CARRY FOUR DIFFERENT SIGNATURES FOR `func_800A4688` -- RESOLVE IT BEFORE LANDING ANY OF THEM

The committed definition at `csrc/ovl_dungeon_8009F644.c:4167` is

    s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)

and it is declared **nowhere in `include/`**. Its own comment says the width is
unwitnessed because nothing called it. Four parks now call it, each through a
unit-local `__asm__` alias so the definition stays untouched -- and the four
aliases **disagree**:

    (u16, u16, s16, s16, u32)
    (u16, u16, s16, s16, s32)
    (s32, s32, s16, s16, s32)
    (s32, s32, s16, s32, s32)

**They agree on exactly one thing: argument 3 is a SIGNED halfword**, and three
of the four give the same evidence for it -- the call site sign-extends with
`sll`/`sra` where a `u16` parameter would emit `andi ..., 0xFFFF`. Two also cite
a bare `lh` for argument 4 against a `u16`'s `lhu`.

> **Nobody is wrong yet, because none of these has landed and an alias only has
> to be right at its own call site.** A parameter whose argument is already in
> the right form at one site cannot be distinguished there, so `s32` and `u16`
> are often both consistent with one listing. The disagreement is evidence that
> **three of the four are under-determined, not that any is false.**

**What to do when one of those parks lands:** take the union of the four call
sites, and for each parameter keep the NARROWEST width that every site's
instruction pair permits. Argument 3 is settled. Arguments 1, 2, 4 and 5 need
the sites compared against each other, which no single agent could do because
each saw one. **And at that point the committed definition should probably be
corrected rather than aliased four more times** -- it has no other caller in the
tree, so changing it is cheap, but it is a landed body and the change needs its
own verification and container gate.

## THE THREE MECHANISMS NOBODY HAS ESTABLISHED, AND THE DUMP THAT WOULD SETTLE EACH

Today's work added 195 lines to `docs/matching-levers.md` that flag a
contradiction, a narrowing, a retraction, a precondition or an inference -- and
agents were disciplined about saying which attributions they had NOT proved.
Three of those are still open, and they are buried one per entry, so they are
collected here.

Each has a **measured figure** that is not in doubt and a **named pass** that is
not established. All three need a single-function `-da` probe, which every agent
judged not worth the detour once its body was at 0 or its park was priced. That
judgment was right each time; the questions are collected so that someone
holding a dump for another reason can answer one cheaply.

**1. Why a pointer-base MERGE costs 49 rows** (`func_b37_801732A4`, landed).
Two separate pointer bases are 451/0; one shared base is 451/49, every row a
`$s2`/`$s3` rotation. The inference is that merging gives the one allocno the
references of both arms and lifts it past `c` in `allocno_compare`'s ranking,
while two locals with disjoint ranges both fit in `$s3`. **The reference counts
and the ranking are not established** -- `.greg` on a single-function probe
would print them.

**2. Why a shared `goto` tail collapses ELEVEN words** (`func_b37_801732A4`).
Written out in six reaching arms it is 451/0; a shared `goto bump` is **440/28**,
eleven words SHORT. Both forms emit one `j` per arm and `jump2` merges the
written-out copies into the single block the target has, so on the obvious
accounting they should be equal length. **What collapses the eleven is not
established**; the arms differ in the written-out form because each holds a
symbol address in its own local, which is the likeliest place to look and is a
guess. `.jump2` would settle it.

**3. Why the target gives a non-conflicting value its own hard register**
(`func_s11_80024004`, parked at 481/502). The park's whole cause -- that the
target spills a parameter because nine callee-saved registers are live and the
candidate needs only eight -- rests on this, and the park says so, marking its
cause an INFERENCE rather than a measurement. **It is a `find_reg` scan-order
question in `global.c` and it is open.**

> **None of the three changes a figure or a landing.** All three are "why",
> where the "what" is measured. They are listed because an unestablished
> mechanism that is LABELLED unestablished is an asset -- the next person knows
> exactly what to spend a dump on -- while the same mechanism stated as fact is
> the thing that produced two confident wrong answers today.

## THE func_800A4688 SIGNATURE QUESTION IS SETTLED, AND MY OWN NOTE OF IT WAS WRONG

I had this recorded as **"four parks carry four different signatures for
`func_800A4688`; resolve by union of call sites before landing any of them."**
Both halves were wrong, and the method was the worse error.

**There are three parks, not four.** The fourth match was the same signature
quoted inside three different park header comments, which my count had read as
three separate declarations.

**And the union of call sites was never the way to settle it, because the
function is DEFINED AND LANDED:**

    csrc/ovl_dungeon_8009F644.c:4167
    s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)

No listing remains for it. That definition is authoritative and was there the
whole time; inferring a signature from call sites when the definition is in the
tree is the same mistake as asserting progress from memory when `progress.py`
exists. **Read the definition.**

**All three parks disagree with it, each differently:**

| where | declares | how |
|---|---|---|
| **truth** | `(u16, u16, u16, u16, s32)` | the definition |
| `func_s07_80024020.c` | `(s32, s32, s16, s16, s32)` | **plain local declaration** |
| `func_s05_8002401C.c` | `(u16, u16, s16, s16, s32)` | `__asm__` alias `…s` |
| `func_s03_80024020.c` | `(u16, u16, s16, s16, u32)` | `__asm__` alias `…h` |

**AND THEN I GOT THE CONCLUSION WRONG, IN THE EXACT WAY I WAS CHECKING FOR.**
I first wrote that s07's plain `func_800A4688` declaration was live code and
would be a conflicting redeclaration when landed. I checked before committing,
because a comment-vs-code confusion had already cost me two tool fixes today --
and that is what this was. **s07's line is indented three spaces inside the
park's header comment, under a `DECLARATIONS` heading: it is the park's
DOCUMENTATION of the declarations it needs, not a declaration.** The s03 and s05
lines are unindented and are real code.

So the live picture is the opposite of my first reading, and benign:

* **s03 and s05 declare real `__asm__` aliases** (`func_800A4688h`,
  `func_800A4688s`), each giving the symbol a second type under a different C
  name. That is an established device here -- s13, s14 and s15 all carry it --
  and it cannot collide with the true declaration.
* **s07's differing signature is prose.** Nothing compiles it. When that park is
  landed the declarations get written fresh against the definition anyway, so
  there is no conflict to resolve, only a stale line in a comment.

**What generalises is still worth keeping, and it is not what I thought it was.**
A park's `DECLARATIONS` block is required to be self-contained, and in some parks
that block is CODE while in others it is a documented list inside the header
comment. Both pass `parkcheck --splice`. So when reading a park, **the indentation
is the only thing that tells you whether a declaration is a compile-time claim or
a note to the next reader** -- and an automated sweep over park declarations that
does not distinguish them will produce confident findings about lines no compiler
ever sees. Mine did, for about four minutes.

## QUEUED: TWO DISPATCHER-ONLY TASKS THAT NEED AN EMPTY BOARD

Both of these are available now and neither can be delegated, because both need
a build. They are blocked on nothing except **having no live agents**, so they
are the right work for the moment the last batch hands back.

### 1. `func_lo16_8001D4AC` -- 75 words waiting on one yaml line

`dngpick`'s own notes say this is landable as soon as `0x2a3000` is attributed
`.rodata, ovl_dng_lo16` instead of being a bare `data` subsegment, and
**verified today, the claim is not stale**: it is the unit's only remaining
unparked stub, and `splat/dungeon.bin.yaml:321` still reads `- [0x2a3000, data]`.
Its listing reaches the table through `%hi`/`%lo(jtbl_lo16_80016000)`, and the
table sits at offset 0 of the region where `cc1psx`'s `.align 3` is a no-op --
which is the whole reason this one is landable where its sibling
`func_lo16_8001E824` (4 mod 8) never will be.

Mind **the rodata dot** (`splat/dungeon.bin.yaml:120`, `docs/overlays.md`): it
must be `.rodata` WITH the dot because `csrc/ovl_dungeon.c` exists, or the
unit's own rodata comes out undefined.

### 2. The 290 `incompatible pointer type` warnings

Recipe already recorded. Eight units carry them, all on PSY-Q geometry routines
(`RotTransPers`, `RotTransPers4`, `RotTransSV`) in bodies that verify at 0 -- the
fix is a `(long *)` cast, which `libgte.h:326` is what declares. **One agent
cleared six of them in passing today just by casting correctly**, so the backlog
is 284 now and the per-unit work is small. `declcheck`'s summary line says
"undeclared **or mistyped** callee", which conflates the two; an agent today read
29 warnings on a unit with zero undeclared callees and had to say so explicitly.

### WHY BOTH WAIT, which is the part worth writing down

**`make splat` does `rm -rf asm build/asm`.** Every live agent is reading
`asm/nonmatchings/` continuously -- it is the target listing, the thing they
measure against. Running it mid-batch does not corrupt the repo, it **breaks
every agent in flight**, and they would report confusing failures with no
obvious cause.

And the warning cleanup is blocked by something subtler: it edits committed units
and then needs `make check` + `make containers` to prove nothing moved. **The
gate is shared.** If an agent hands back during that cycle, two independent
changes sit in one gate run and a failure cannot be attributed to either -- which
is exactly how I reverted a GOOD lo20 landing today, by testing it in the same
cycle as a failing b57 one and blaming the wrong change.

> **The rule: a task that runs `make splat`, or that needs a clean gate cycle to
> interpret, waits for an empty board.** Not for the files to be free -- the
> files were free for both of these hours ago.

## func_lo16_8001D4AC IS NOT "75 WORDS BEHIND A ONE-LINE YAML CHANGE" -- I TRIED IT

`dngpick`'s docstring says this function is *"LANDABLE as soon as 0x2a3000 is
attributed `.rodata, ovl_dng_lo16' instead of being a bare `data' subsegment --
75 words waiting on a one-line yaml change and a build."* I queued that as the
first task for an empty board, and when the board emptied I did it. **The claim
is wrong, and the way it fails is informative.**

The change itself is right and `make splat` accepts it:

    - [0x2a3000, data]   ->   - [0x2a3000, .rodata, ovl_dng_lo16]

`make check` passes. **`make containers` fails at the link:**

    warning: section `.ovl_dng_lo16' type changed to PROGBITS
    undefined reference to `jtbl_lo16_80016000'   (x2)
    undefined reference to `jtbl_lo16_80016034'   (x2)

**The cause is a chicken-and-egg that the queued note did not see.** While a
table's owning function is `INCLUDE_ASM`, **splat migrates the table into that
function's own listing** -- the yaml's own note says so, and the regenerated
`asm/nonmatchings/ovl_dng_lo16/func_lo16_8001D4AC.s` indeed opens
`.section .rodata` / `.align 3` / `dlabel jtbl_lo16_80016000`. So splat generates
**no standalone rodata file** for the unit, and there is nothing for an
`INCLUDE_RODATA` directive to pull in. The working precedent,
`csrc/ovl_dungeon.c`, has explicit
`INCLUDE_RODATA("asm/nonmatchings/ovl_dungeon", D_80088760);` lines backed by a
real `D_80088760.s`; `csrc/ovl_dng_lo16.c` has **zero** such directives and no
file to point one at.

So: the table cannot be placed as unit rodata until the function is landed, and
the function cannot be landed until the table is placed as unit rodata. **The
one-line change is necessary and not sufficient**, and whatever the full recipe
is, it is not a yaml edit plus a build.

**Reverted in full** -- yaml restored from a backup taken before the edit,
`make splat` re-run, `make check` and `make containers` both clean, five
containers byte-identical, 6695 functions. The tree is exactly where it was.

> **Two process notes.** First, this is why that task was queued for an empty
> board rather than done when the files were free: it needed `make splat`, which
> does `rm -rf asm build/asm`, and it needed a gate cycle whose failure could be
> attributed to one change. Both mattered -- the failure was real and I could
> read it immediately.
>
> Second, **I had read half of the rule before acting.** The yaml note at
> `splat/dungeon.bin.yaml:120` states both halves of the rodata-dot rule, and the
> half I skipped ("without a sibling the dot extracts nothing and every reference
> into the overlay's own rodata comes out undefined") is the one that describes
> this failure. Reading the whole note first would have cost two minutes and
> saved two full rebuilds.

## THE PSY-Q ARGUMENT WARNINGS: RECIPE ESTABLISHED, 300 -> 268, AND A CHECK THAT LIES

Measured, not remembered: **300 warnings over 36 units** at the start (I had been
carrying "284" and before that "290"). All but four are
`passing arg N of 'X' from incompatible pointer type` on PSY-Q geometry and GPU
routines. Distribution:

    RotTransPers   165      SetDrawArea     20
    RotTransPers4   52      LoadImage        2
    RotAverage4     30      func_800AA36C    1   <- OUR function, not PSY-Q
    RotTransSV      24      SetPolyG4        1

**The signatures, read from the headers rather than assumed** -- this is the part
that makes the rest mechanical:

    RotTransPers (SVECTOR *v0, long *sxy, long *p, long *flag)
    RotTransPers4(SVECTOR *v0..v3, long *sxy0..sxy3, long *p, long *flag)
    RotAverage4  (SVECTOR *v0..v3, long *sxy0..sxy3, long *p, long *flag)
    RotTransSV   (SVECTOR *v0, SVECTOR *v1, long *flag)      <- arg 2 is SVECTOR*
    SetDrawArea  (DR_AREA *p, RECT *r)

### A CHECK THAT PASSES WRONGLY, FOUND BY GETTING ONE CAST WRONG

I cast `RotTransSV`'s **arg 2** to `long *` because the other four routines take
`long *` there. It is `SVECTOR *`. **The unit's `ovlverify` output was
byte-identical to baseline anyway** -- 14 of 14 bodies at 0, diff clean -- so

> **"no codegen change" does NOT prove a cast is correct.** A wrong pointer cast
> between two 32-bit pointer types emits exactly the same instruction. Only the
> warning disappearing proves the cast says what the header means.

So the recipe needs **both** checks, and they answer different questions:

    ovlverify over every body in the unit, diffed against a baseline
        -> did the edit change any emitted word?   (safety)
    declcheck <unit>
        -> is the cast actually the declared type?  (correctness)

Neither alone is sufficient. I would have "verified" a wrong cast on identical
output and moved on.

### Pilot results

| unit | warnings | after | bodies at 0 | ovlverify vs baseline |
| b10  | 3        | **0** | 41 of 41    | identical             |
| s20  | 29       | **0** | 14 of 14    | identical             |

Full gate after both: `make check` 0, `make containers` 0, **five containers
byte-identical**, 6695 functions unchanged, and the corpus total **300 -> 268**.

### WHY THIS IS WORTH FINISHING, which is not "a clean log"

`declcheck`'s summary line reads *"N with an undeclared **or mistyped**
callee"* -- it conflates a genuine missing declaration with these casts. **Two
agents today had to disambiguate by hand**, one reporting "29 warnings, all
pre-existing, ZERO undeclared callees" and another retracting a wrong
undeclared-callee claim after checking `structs.h`. A third found committed code
calling `strncpy` with nothing in scope at all -- the real defect this check
exists to catch, and it was sitting in the same output as 300 cast warnings.
**Clearing the casts makes `declcheck` sharp again.**

`func_800AA36C`'s single warning is on one of our own functions and should be
read as a possible genuine type error, not cast away.

## THE SHAPE TESTS LOOK AT THE WRONG SIDE OF THE PAIR

I added two carve-artefact tests to `provision_batch.fragments()` and then
briefed an agent on the four survivors as "the last four landable candidates".
**All four were artefacts.** The agent explained why my screen cannot catch them,
and the explanation is the useful part:

> My screen is: has `jr $ra`; nothing past the final return but its delay slot;
> `instruction count == header words`. **A fragment TAIL satisfies all three,
> because the tail is where the `jr $ra` lives.**

The existing rule finds the **head** by the *absence* of `jr $ra` and infers the
tail from address order — so it only works when you sweep a unit in order and
carry the verdict forward. Screening a candidate on its own listing lets every
tail through.

**Four tests that fire on the TAIL itself**, mechanical, listing-only, no
compile, each independently decisive:

* **REFS-UNDEFINED-LABEL** — branches to a `.L` label its own listing does not define.
* **DEFINES-UNREFERENCED-LABEL** — defines a `.L` label nothing inside it references.
  These two are a **matched pair** across a split and name both halves.
* **PREV-FALLS-THROUGH** — the previous symbol by address ends in no transfer.
  **Test its last TWO instructions**: testing only the last gives a false positive
  on every clean `jr $ra` + `nop` ending — 8 of them on lo20 before the agent
  fixed its own version.
* **EPILOGUE-NO-PROLOGUE** — restores `$ra` from `$sp` with no `addiu $sp, $sp, -N`.

Plus **count entry prologues** for the multi-body case. The rule, the pair list
and the prologue-count flags are recorded in
`docs/dng-parks/func_lo20_80026EC0.c`, the park that is explicitly about this
unit's symbol table.

**And the candidate list does not consult the parks.** Three of the four had been
diagnosed and finished as joined bodies on 2026-11-25, with the parks sitting in
`docs/dng-parks/` the whole time — but a pair-park is named after the **head**
while the backlog lists the **tail**, so `dngpick.parked()`'s filename key misses
it. This is the same shape as the family bug fixed earlier today and it is not
fixed by family expansion: a park can cover a different symbol than the one on
the list.

## parksplice.py DE-DECLARES A FUNCTION-POINTER-ARRAY EXTERN

`parkcheck --splice` reports `func_lo20_80027A20` as **NO placement compiles**,
and the agent proved by stashing its own edit that **this pre-dated its run** —
so that park's recorded 44/44/0 is currently unreachable from the repo, which is
the exact failure mode the brief warns about.

Cause, proven rather than inferred: `parksplice.py:112`'s prototype matcher,

    (?:[A-Za-z_][\w \*]*?)\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*;

captures the **return type** as the function name for a function-pointer-array
extern:

    extern void (*D_80029514[])(void);     -> captured name: 'void'
    extern void (*D_800294D0[])(void *);   -> captured name: 'void'

It then looks up `void` in the unit, matches an unrelated declaration, concludes
the unit declares the prototype differently, drops the park's `D_80029514`
declaration as "park rot from a sibling landing", and the splice dies on
`D_80029514 undeclared`. **Any park whose `DECLARATIONS` block holds an
`extern <ret> (*NAME[])(...)` is de-declared when the unit has any other such
extern.**

The agent **did not fix the tool**, correctly: it is shared, and a wrong fix
silently moves many parks' measured baselines. The visible repair is to key the
match on the declared identifier rather than on whatever token precedes the
first `(`. Note that the comment at `parksplice.py:122` already lists this park
as one it fixed — that fix addressed a different cause and this one is still
live, so **a tool comment claiming a park is fixed is not evidence the park
measures.**

## THE WARNING SWEEP IS DONE: 300 -> 4, AND THE FOUR LEFT ARE A DIFFERENT DEFECT

**300 warnings over 36 units became 4 over 1.** 96 lines changed 1:1 across 33
files, **801 bodies measured, every unit byte-identical to its pre-edit
baseline**, nothing reverted, five containers byte-identical at the gate.

### Callee signatures that were not what the call site assumed

Four turned up outside the table I had written, each read from the header rather
than inferred:

    LoadImage  (RECT *rect, u_long *p)       -- sites cast arg 2 (u32 *): unsigned INT *, not long *
    SetPolyG4  (POLY_G4 *p)                  -- one site passed a bare u8 *
    CompMatrix (MATRIX *m0, *m1, *m2)        -- a global declared OVERSIZED on purpose
    SetDrawArea(DR_AREA *p, RECT *r)         -- BOTH arguments wrong at all 10 sites

**The whole sweep exists because of one typedef:** `include/types.h:16` is
`typedef int s32`, and PSY-Q's `long` is a **different type** even though both
are 32 bits. Hence a cast that emits nothing and still says the wrong thing --
which is the same reason `ovlverify` cannot see any of this.

Two shapes worth remembering because the cast *states what the code already
does* rather than changing it: `(RECT *)D_80083160.unk_00` is a `u8 *` into a
DRAWENV whose first member is its `RECT clip`; and `(RECT *)b` reinterprets an
`s32 *` parameter that the surrounding code already reads as
`*(u16 *)b` for x and `*((s16 *)b + 1)` for y. **No `s16 w[6]` or `s32 sxy[2]`
declaration was touched** -- their declared sizes are load-bearing for frame
layout.

### `func_800AA36C`: not a type error, a spelling mismatch -- FIXED

The one warning on one of our own functions was the one I told the sweep not to
cast away. It is not a type confusion: the definition takes `u8 *` third, the
callee reads `c[0x24]`/`c[0x25]`, and the b12 caller **writes exactly those two
bytes a few lines earlier** through the same object. Only the pointer's spelling
differed, and the sibling `csrc/ovl_dng_b01.c:384` already writes the call as
`func_800AA36C(w, m, (u8 *)r, p)`. Applied the same cast; b12 is 0 warnings.

**And a warning made to go away rather than fixed:** `csrc/ovl_dng_b22.c:42`
declares the third parameter `void *`, which **disagrees with the definition**.
That silences the diagnostic locally and loses the information. Left alone and
recorded here -- it is the counter-example to this whole exercise, and worth
reconciling against the definition when somebody touches b22.

### The four remaining are IMPLICIT DECLARATIONS, not casts

In `ovl_dng_lo16` only, and this is the real defect `declcheck` exists for:

    bzero            psyq/include/memory.h:33   -- common.h includes neither
    VSync            psyq/include/libetc.h:70   -- header, so these are
                                                   implicit TREE-WIDE
    func_8004AB7C    csrc/unk_1C540.c:1460      void func_8004AB7C(void) -- unambiguous
    func_8004E634    csrc/unk_1C540.c:4151      AMBIGUOUS RETURN TYPE

**`bzero` and `VSync` are a project-wide convention, not an lo16 bug.** Several
resident units call them with nothing in scope too; lo16 is merely the only
`ovl_dng_*` unit that does, which is the only reason this check sees them. The
fix is an include in `common.h` -- corpus-wide and build-gate material, so it
waits for an empty board like the other two queued tasks.

**`func_8004E634` must not be guessed.** It is defined `void` but declared
`u8 *func_8004E634(u32, u8 *)` in at least six other translation units, because
those use its `$v0` -- `csrc/ovl_town.c:40433` carries a comment saying so. lo16
discards the result, so either spelling is codegen-neutral *there*, which is
exactly why picking one on lo16's evidence alone would be wrong.

## TWO SYMBOLS ARE COUNTED AS LANDED FUNCTIONS AND ARE NOT FUNCTIONS

`docs/dng-parks/func_lo20_80026EC0.c` states that two of lo20's "landed" bodies
are fragment TAILS, and it is right. Verified:

    csrc/ovl_dng_lo20.c:496   void func_lo20_80025FF4(void) { }
    csrc/ovl_dng_lo20.c:1654  void func_lo20_80028208(void) { }

They read 2 words / 0 differing **only because `void f(void) { }` compiles to
`jr $ra` + `nop`**, which is exactly what a two-word epilogue fragment is. Their
parents, `func_lo20_80025E3C` and `func_lo20_800280FC`, are **still
`INCLUDE_ASM` stubs** — so these are not even tails of finished work.

**The headline therefore overstates by 2 functions.** 6698 of 6826 should be read
as 6696 real functions plus two symbols that will disappear into their parents
when those land. `guard.py` does not flag them because they *are* defined, and
`ovlverify` reports 2/2/0 because the words genuinely match. **Every check in the
project passes on them.**

`ABSORBED` in `guard.py` is the right home for this, but not yet: it requires the
parent to be present and prints a staleness warning otherwise. These two go in
when their parents land as joined bodies, and the definitions get deleted at the
same time.

### AND "AN EMPTY BODY" IS NOT THE DISCRIMINATOR -- 45 OF THEM ARE FINE

I started to write a check for this and measured first. There are **45
empty-bodied definitions corpus-wide**, most in `ovl_town.c` and other COMPLETE
blocks, and the overwhelming majority are **legitimate**: this game really does
have empty handler slots, and they really do compile to two words. A check that
flagged emptiness alone would cry wolf 43 times — the same over-reporting that
made my `dngclone` comment sweep wrong about five of six.

The actual discriminator is **emptiness AND a predecessor-by-address with no
`jr $ra`** — the fragment-tail shape.

**My first attempt at that test was VACUOUS and said so with a clean zero.** It
keyed on each empty function's own listing to find its position in the unit's
address order, and **`make` deletes a landed function's listing** — so 44 of the
45 fell through a "not in listings" branch straight into the pass pile, including
the two known-bad ones. "0 suspicious" meant "I could not look". I only found
out by printing the reason counts instead of the verdict.

> **So the check is NOT written, deliberately.** It must key on an address list
> that survives landing — `splat/dungeon.bin_extra_syms.txt` or `guard.py`'s own
> `known` set — not on `asm/nonmatchings/`. A wrong check here is worse than
> none, because this is precisely the class of defect where every existing check
> already passes.

## THE lo20 SYMBOL-TABLE CORRECTION: MECHANISM PROVEN, LANDING STILL BLOCKED

The three fragment-pair parks say *"nothing here can be landed until splat's
symbol list for this object is corrected, and that is the dispatcher's call"*. I
made the call, took it as far as a container, and **reverted** — the tree is back
to five byte-identical containers and 6698 of 6826. What follows is everything
established, so the next attempt starts from step 5 and not step 1.

### 1. The file splat already expects does not exist

`splat/dungeon.bin.yaml:32` has pointed `symbol_addrs_path` at
`splat/dungeon.bin_symbol_addrs.txt` from the start, and that file is absent.
`town.bin`, `main.bin` and `slus_006.14` all have theirs. Creating it is the
right move and `splat/town.bin_symbol_addrs.txt` is the model — its own header
says *"the file did not exist until it was needed"*.

### 2. EVERY ENTRY NEEDS `segment:` AND WITHOUT IT THE FILE SILENTLY DOES NOTHING

The idiom for a mis-split, from town.bin:

    func_800A64C0 = 0x800A64C0; // type:func size:0x1C4
    func_800A652C = 0x800A652C; // ignore:True size:0x4

Copied verbatim for lo20 it had **no effect at all**: splat loaded the file,
reported success, and emitted the same listings. It also printed the reason, once,
in a progress-bar line — *"Try specifying the segment they belong to with
'segment:segment_name' in your symbol_addrs file"*. **dungeon.bin's overlays
share one VRAM window, so an address alone does not say which object owns it.**
town.bin needs no such attribute because it has one segment there. With
`segment:ovl_dng_lo20` added, it works immediately.

### 3. With that, the correction DOES work

    head                 before  after   tail listing
    func_lo20_80026EC0   0x10    0x44    gone
    func_lo20_80026C20   0x68    0xAC    gone
    func_lo20_80027008   0x68    0x108   gone

Heads grew to exactly the joined sizes the parks record, interior symbols
disappeared. Arithmetic was re-derived from the listings first: in all five pairs
`head_addr + head_size == tail_addr` exactly.

### 4. The multi-body park joins THREE pairs, not one

`docs/dng-parks/func_lo20_80026EC0.c` carries three joined bodies and **each
spans two symbols**. Configuring only the first left the container **+0x60**,
because the C defined joined bodies for the other two while their tails kept
their own stubs and listings — so those tails were emitted twice. The full set is
five pairs: add `func_lo20_80027328` (size 0x5C, ignore `…7368`) and
`func_lo20_80026F04` (size 0x50, ignore `…6F1C`).

### 5. SUPPRESSING A TAIL LISTING ALSO DELETES DATA LABELS OTHER UNITS NEED

With all five configured the link failed: **undefined reference to `D_80027374`
and `D_80027380`**, both from `ovl_dng_s56`, which declares
`extern u8 D_80027380[]` and passes it to `func_800B835C`. Those labels were
defined, incidentally, by the listing of `func_lo20_80027368` — the tail I had
just suppressed.

**They are not lo20's data.** The overlays share this RAM window, so when s56 is
resident those addresses hold s56's own data; lo20's listing defining them was an
accident of which object splat disassembled that range into. The right home is
`splat/dungeon.bin_extra_syms.txt`, which is hand-maintained and survives
`make splat`. Adding them fixed the link.

### 6. AND THEN THE CONTAINER STILL DIFFERS BY 0x3e8 BYTES OF CONTENT

Link clean, size correct, and `dungeon.bin` differs in **0x3e8 bytes, first at
ROM 0x1830638**. That is misplacement, not sizing, and it is where I stopped.

**The likeliest cause, stated as an inference:** declaring
`func_lo20_80027328 size:0x5C` asserts that 0x80027328..0x80027384 is code, but
`D_80027374` and `D_80027380` live inside that range. If those words are data,
the "joined function" is not 0x5C of code and the park's body cannot be byte-
correct over the whole extent — **even though the park measures 0 differing**,
because `pairverify` compares the candidate against the listing, and the listing
would have carried those data words as code too. That would make the park's
figure self-consistent and still wrong about the extent.

> **So the next step is not more splat configuration.** It is to establish
> whether 0x80027374 and 0x80027380 are data inside the function or merely
> addresses other overlays reuse — and the five-pair symbol_addrs file plus the
> two extra_syms lines are the starting point, not something to rediscover.

### What this did prove

* The **Makefile restore of the recovered listings works end to end** — both were
  restored on every one of five `make splat` runs, `lstcheck` 0 MISSING each time.
* `lstcheck` inside the splat target **correctly fails mid-transition**, when
  listings are suppressed but their stubs still exist. That is the check doing its
  job, not a bug, and it is a useful tripwire for exactly this operation.

### STEP 6 CORRECTED: MY INFERENCE WAS WRONG, AND THE EVIDENCE POINTS AT PLACEMENT

I wrote above that the 0x3e8-byte content difference was probably data living
inside the range I had declared to be code. **That is wrong, and one listing read
disproves it.** `asm/nonmatchings/ovl_dng_lo20/func_lo20_80027368.s` is a pure
epilogue, seven words of it:

    80027368  addu   $v0, $s0, $zero
    8002736C  lw     $ra, 0x18($sp)
    80027370  lw     $s1, 0x14($sp)
    80027374  lw     $s0, 0x10($sp)     <- D_80027374 is THIS INSTRUCTION
    80027378  addiu  $sp, $sp, 0x20
    8002737C  jr     $ra
    80027380   nop                      <- D_80027380 is the delay slot

So `0x80027374` and `0x80027380` are **code**, and the `D_` names `ovl_dng_s56`
uses for them are addresses s56 reuses for its own data in the shared RAM window
— exactly the reading that put them in `extra_syms`, which was right. **The
extent is correct**: head 0x40 + this epilogue 0x1C = 0x5C, ending on
`jr $ra` + `nop`, a textbook head/tail pair.

**And the difference is not in the pairs at all.** Converting the first differing
byte through the listing's own ROM/VRAM pair (ROM 0x1832368 == VRAM 0x80027368):

    first differing ROM 0x1830638  ->  VRAM 0x80025638      250 words differ

Every pair I configured sits at 0x80026C20 or higher. **The difference starts
BELOW all of them**, around `func_lo20_800255FC`, in code I did not touch.

**New hypothesis, with its evidence:** 250 consecutive differing words beginning
in untouched code, after inserting three function bodies into the unit, is the
signature of **displaced code** — the emitted order no longer matches the
original layout. `parksplice` reported `placement 1 of 1`, meaning its placement
search found exactly one position that compiles. **A placement that compiles is
not a placement that preserves emitted order**, and this project's containers
require the original function order exactly.

That also explains the thing that looked paradoxical: the park measures 0
differing per body while the container is wrong, because a per-function
comparison is placement-independent and the container is not.

> **So the next attempt should fix placement, not extents.** The five-pair
> `symbol_addrs` file and the two `extra_syms` lines are correct as written; what
> needs deciding is where in `csrc/ovl_dng_lo20.c` the three joined bodies belong,
> which the listing addresses settle. And the general lesson is worth keeping:
> **`parkcheck --splice` proves a park can be measured, never that landing it
> preserves the container.** Only `make containers` says that.

### PROVEN: parksplice BREAKS THE ASCENDING-ADDRESS INVARIANT ON A MULTI-BODY PARK

The placement hypothesis is now measured, not inferred.

**The invariant, verified on the committed unit:** all **111** emitted items in
`csrc/ovl_dng_lo20.c` — every `INCLUDE_ASM` and every definition — are in
**strictly ascending address order**, with no exception. That is what the
container requires, because each item emits at the current position.

**The spliced copy violates it, exactly once:**

    func_lo20_80027328   then   func_lo20_80026F04      <-- inverted

`parksplice` placed the multi-body park's three joined bodies **together, as one
block, at the first body's position**, rather than each at its own head's
position. `0x80026F04` belongs before `0x80027328` and ended up after it.

**That is a tool defect with a one-line test.** Any fix must keep this true:

    every emitted item in the unit, in file order, strictly ascending by address

and the check is twenty lines of Python over the file — worth adding to
`parkcheck` or `declcheck` so no landing can break it silently again. **Nothing
in this project currently checks it**, which is why `parkcheck --splice` passed a
placement the container rejects.

**I have NOT established that the inversion accounts for the whole 0x3e8.** The
inversion is at `0x80026F04` and the first differing word is at `0x80025638`,
which is *below* it, and nothing I changed sits below that address. Either the
mapping from ROM to VRAM needs a per-subsegment base rather than the single
listing line I used, or there is a second cause. **Stated as open, because one
confirmed defect is not licence to assume it explains every symptom** — that is
the same mistake as the extent inference this section already had to retract.

**Why `parksplice` cannot simply be patched blind:** it is shared by 98 parks,
and its placement search is what makes those parks measurable. Changing where it
puts a body changes what every multi-body park measures. The fix wants the
invariant check first, then a placement rule derived from the head addresses,
then a re-measure of every park — in that order.

## THE GATE VERIFIES FOUR ARTEFACTS, NOT FIVE -- I HAVE BEEN MISCOUNTING ALL DAY

`make containers` depends on **four** targets (`Makefile:383`):

    slus_006.14   the executable      -- also verified by `make check`
    town.bin
    main.bin
    dungeon.bin

I have been reporting **"five containers byte-identical"** in commit messages
throughout today. The number came from `grep -c "OK  byte-identical"` over a log
holding **both** `make check` and `make containers` output — and when both
targets rebuild the executable, its line appears **twice**. A clean run of both,
with `build/*.bin` removed first, prints **4**.

**No gate outcome changes**: every artefact was byte-identical on every pass, and
a failure always showed as a missing line plus a non-zero `rc`. The count was
inflated by one, not the result.

**The lesson is the one already in this file twice over:** I was grepping a
summary line out of a concatenated log instead of asking what the target
actually builds. `Makefile:383` names its four prerequisites in one line, and
reading it would have been quicker than the grep. Same shape as
`sort -u | head -20` hiding the symbol I was looking for, and as counting
`INCLUDE_ASM` in prose.

**Report it as: four artefacts byte-identical**, and prefer `rc=0` from both
targets over any line count.

## NOTES TO CLEAN UP LATER, AT forest's REQUEST

### The symbol file: `type:label`, not `ignore:True` plus hand-patched labels

forest asked whether an interior symbol could just be a **label**. It can —
splat takes `type:label` — and that question replaced an hour of patching
symptoms. Recorded at the top of `splat/dungeon.bin_symbol_addrs.txt`; the
recipe is two lines per mis-split pair:

    head       type:func size:<joined>
    interior   type:label
    segment:ovl_dng_lo20 on every entry   (the overlays share a VRAM window)

**What was wrong before:** `ignore:True` on the interior address merges the
halves *and* deletes the tail listing's labels, which other overlays reference
because those addresses are inside lo20's code and another object's data when
that object is resident. The link fails, and I patched five labels into
`dungeon.bin_extra_syms.txt` by hand across two pairs, then wrote it up as a
rule — "expect to add a few lines each time". **A rule about how often to apply
a workaround should have been the tell.** With `type:label` all five became
unnecessary and the link has zero undefined references.

forest's first instinct, that only *removals* should be needed, is half right
and the half that is wrong is worth recording: **`size:` on the head is still
required.** Reclassifying the interiors without it puts the heads straight back
to their truncated extents — tested.

### `func_lo16_8001D4AC` is WRITTEN AND VERIFIED but cannot land yet

An agent wrote it: **75 words, 0 differing, 0 aligned differences, first
compile**, 57 of 57 bodies in the unit verifying, with the jump table's arm
order established by a standalone compile (13 entries, index 3 is gcc's default
label and therefore a *gap*, and the 8 repeated entries are a real case run that
must be written out — spelling them `default:` would route case 3 into them and
change the program). The body and its priced table are in the hand-back; it is
not lost.

**What blocks it is a subsegment tangle, and both halves of the obvious fix
fail:**

* **Leave the yaml alone** → the compiled `switch` emits its own copy of
  `jtbl_lo16_80016000` while the ROM's copy still comes from
  `asm/data/2A3000.data.s`, and the container is **+0x40** (13 words plus
  `.align 3` padding).
* **Attribute `0x2a3000` as `.rodata, ovl_dng_lo16`** → that table now resolves
  correctly from the compiled body, but `jtbl_lo16_80016034` goes **undefined**.

The reason for the second, which took the object's own section table to see
(`.rodata` is 0x34 — only the compiled table — and the symbol is `U`): that
second table belongs to `func_lo16_8001E824`, and **that function has no
`INCLUDE_ASM` anywhere in the unit — only a declaration and two call sites.** So
its listing is orphaned: splat migrates the table into a listing nothing
includes. Before the change, both tables came from `asm/data/2A3000.data.s`,
which is a `data` subsegment compiled as its **own object**, which is why it
worked without any C file including it.

> **So the real question is not where the rodata is attributed but what emits
> `func_lo16_8001E824`'s bytes at all.** That is the thing to settle before
> trying this again, and it is unrelated to the 75-word body, which is finished.
> `tools/decomp/dngpick.py`'s docstring already carries the correction that this
> is not "a one-line yaml change and a build".

## lo20's SEVEN REMAINING MULTI-BODY SYMBOLS ARE 25 FUNCTIONS -- ANALYSIS READY TO APPLY

Measured read-only while an agent held the unit, so this is analysis and not yet
a change. **Eight symbols hold twenty-five functions**, with seventeen hidden
entry points between them and 822 words in total:

    symbol                 words  functions
    func_lo20_80027BBC      250      7
    func_lo20_800255FC      149      4
    func_lo20_80025A0C      144      3
    func_lo20_800253C0       85      2
    func_lo20_8002640C       80      2
    func_lo20_8002661C       59      3
    func_lo20_800274A8       35      2
    func_lo20_800255AC       20      2

### THE DISCRIMINATOR, AND THE WRONG ONE I USED FIRST

My first pass counted *"the address after an internal `jr $ra` + delay slot"* as
an entry point. **That finds RETURNS, not entries** — a function with early
returns has several returns and is still one function. The figures it produced
were wrong in a way that looked plausible (it reported `func_lo20_80027BBC` as 7
parts because it has 6 returns).

The real test is **reachability**: after the return and its delay slot, is the
next address a branch target *from inside this listing*? If yes it is an ordinary
join point; if no it is unreachable from above and therefore an entry reached
only by an outside `jal`. Applied properly, all seventeen candidates are
unreachable.

**Seventeen out of seventeen is uniform enough to distrust**, so I read the
smallest listing by eye. `func_lo20_800255AC`, 20 words, is unambiguously two
functions:

    800255AC  addiu $sp, $sp, -0x18   <- prologue
              sw $ra / lw $a0, 0x40($a0) / jal func_lo20_80026340
              lw $ra / addiu $sp, +0x18 / jr $ra / nop        9 words
    800255D0  addiu $sp, $sp, -0x18   <- ITS OWN prologue
              sw $ra / lw $a0, 0x14($a0) / jal / jal
              lw $ra / addiu $v0, 1 / jr $ra / addiu $sp      11 words

Each has its own prologue, `$ra` save and epilogue, and nothing branches between
them. The uniformity is real: this unit's carve systematically merged **adjacent
small functions**, which is why so many of its symbols are wrong in the same way.

Every listing was parsed by splitting on whitespace, with
`instruction count == header words` asserted per symbol — all eight passed.

### The correction is the INVERSE of a mis-split

A mis-split needs the head grown and the interior labelled. These need the head
**shrunk** to its real size and each inner entry **promoted**:

    head        type:func size:<real size, not the merged one>
    inner entry type:func size:<its size>

which is what `func_lo20_80027A20` already took (one symbol, three functions).
The full 25-line block is generated and verified; regenerate it with the
reachability test above, or recover it from this section's table plus the sizes
in each listing.

> **Applying it needs `make splat`, so it waits for an empty board** — `rm -rf asm`
> would break any agent mid-measurement. Nothing else blocks it: no body has to
> be written first, because each part gets its own listing and becomes ordinary
> agent work afterwards.

## func_8004E634: THE LAST declcheck WARNING, AND ITS ANSWER IS NOW EVIDENCED

One warning remains in the corpus: `implicit declaration of func_8004E634` in
`ovl_dng_lo16`. I left it twice today on the grounds that lo16 discards the
result, so either spelling is codegen-neutral *there* and choosing on lo16's
evidence alone would be wrong. **That reasoning stands, and the evidence now
comes from elsewhere.**

`csrc/unk_1C540.c:4151`:

    void func_8004E634(u32 n, u8 *s) {
        s32 len = 0;
        u32 q;
        do { q = n / 10; *s = n - q*10 + 0x30; len++; s++; n = q; } while (n != 0);
        *s = 0;
        func_8004E478(s - len, len);      <- last statement, result DISCARDED
    }

and `csrc/unk_1C540.c:4052` is **`u8 *func_8004E478(u8 *p, u16 n)`** — verified,
not assumed. So `$v0` at return genuinely holds a `u8 *`: specifically
`s - len`, the start of the digit string just rendered. That is exactly what the
**six** translation units declaring `u8 *func_8004E634(u32, u8 *)` are reading,
and `csrc/ovl_town.c:40433` carries a comment saying so. `ovl_town.c:40449` does
`strcat(s, func_8004E634(1, buf))`, which only makes sense on that reading.

**So the `u8 *` declarations are right about what is in `$v0`, and the `void`
definition is right about what the C text promises.** The honest repair is one
line in `unk_1C540.c`:

    u8 *func_8004E634(u32 n, u8 *s) { ... return func_8004E478(s - len, len); }

which would legitimise all six and clear the warning.

**NOT DONE, and not because of doubt about the reading.** Two reasons:

1. **It is a landed body in the RESIDENT block, which is COMPLETE at 1052/1052.**
   A tail call whose result is returned rather than discarded should emit the
   same `jal` with the value already in `$v0`, so this is very likely
   codegen-neutral — **but "very likely" is not a measurement**, and the only
   check that can settle it is `make check` against the executable.
2. **`ovlverify` cannot measure it at all.** It answers
   `func_8004E634 is in none of the split overlays` — the tool is for overlay
   bodies, and a resident function is outside its world. That is worth knowing
   on its own: *the usual per-function check does not exist for the resident
   block*, so a change there is gated only by the whole-executable comparison.

> **To finish it:** make the one-line change, `make check`, and confirm
> `slus_006.14` is still byte-identical. If it is, also drop lo16's implicit
> call to a proper declaration and the corpus reaches zero warnings. If it is
> not, the `void` definition is load-bearing and the six `u8 *` declarations are
> the thing to document rather than fix.

## func_b57_80170A4C: THE SEGMENT SURGERY, NOW A SPECIFIC THREE-LINE CHANGE

The park says this body is finished at **1366 words / 0 differing**, that all 33
bodies of `ovl_dng_b57` verify with it in place, and that the only remaining work
is "segment surgery on splat's data segment". That is now specific.

**The duplicate, read out of `asm/data/12C5000.data.s`:**

    D_b57_80170800  @12c5000  1 word   .word func_b57_801708AC     <- a function pointer
    D_b57_80170804  @12c5004  5 words  0x00050004 0x00070006
                                        0x00010000 0x00030002      <- u16[8]={4,5,6,7,0,1,2,3}
                                        0x00000000                 <- AND A TRAILING ZERO WORD

**That fifth word is the whole problem.** `u16 t[8] = {4,5,6,7,0,1,2,3}` makes gcc
emit a **16-byte** `$LC0` pool; the ROM object is **20 bytes**. So keeping both
grows the image by 0x10, and deleting the data object leaves it 4 bytes short —
exactly as the park says. The trailing zero is not padding gcc would reproduce;
it is a word of its own.

**And the yaml already has a `.rodata` subsegment for this unit, in the wrong
place** (`splat/dungeon.bin.yaml:895-897`):

    - [0x12c5000, data]
    - [0x12c5018, .rodata, ovl_dng_b57]
    - [0x12c50ac, c, ovl_dng_b57]

The unit's rodata starts at `0x12c5018`, *after* the ROM's array, so the
compiler's pool lands there instead of at `0x12c5004` where the ROM wants it.

### The change to try, and why it should work now

Split the data subsegment so the unit's rodata begins exactly where the pool
belongs, with the trailing zero word left as data:

    - [0x12c5000, data]                      1 word, the function pointer
    - [0x12c5004, .rodata, ovl_dng_b57]      the compiler's 16-byte pool
    - [0x12c5014, data]                      the trailing zero word
    - [0x12c5018, .rodata, ovl_dng_b57]      the unit's existing rodata
    - [0x12c50ac, c, ovl_dng_b57]

**The precondition that lo16 lacked is satisfied here.** When I tried the
equivalent change on `ovl_dng_lo16` it failed, because the owner of the table was
still `INCLUDE_ASM` and splat migrates a table into its owner's listing — so
nothing emitted the bytes. Here the owner **is the body being landed**, so the
compiled pool is what fills the region. That is the difference, and it is why
this is worth trying where that was not.

**The risk, stated rather than discovered:** splat may refuse a `.rodata`
subsegment that is interrupted by a `data` one and resumed, or may require the
two `.rodata` runs to be one. If it does, the fallback is to move the trailing
zero word into the C as part of the initialiser — but note that changes the
object's size, and for a non-static local initialiser that would move the frame
and the copy length, so it would have to be re-measured against the 1366/0 rather
than assumed.

> **This needs `make splat` plus a container gate, so it waits for an empty
> board.** Nothing else blocks it: the body is finished and the words are right,
> and the park says so in capitals at the top.

### b57, ATTEMPTED: the pool CAN be placed, and three of the four routes are now closed by measurement

Tried on an empty board. **Reverted to green** — check and containers rc=0, four
artefacts byte-identical, 6748 of 6838. What was established:

**1. The pool can be made to land correctly.** With

    - [0x12c5000, data]                    the function pointer
    - [0x12c5004, .rodata, ovl_dng_b57]    the compiled pool
    - [0x12c5014, data]                    the trailing zero word
    - [0x12c5018, .rodata, ovl_dng_b57]    the unit's existing rodata

the **size difference disappeared entirely** and the container's first difference
moved to **0x12c5014** — i.e. `0x12c5004..0x12c5014` matched, so **gcc's 16-byte
`$LC0` landed exactly where the ROM has the array.** 0x45 bytes differ from the
trailing word onward. That is the thing the park said was unknown, and it is now
known.

**2. The interleaved form is mechanically impossible, which is the risk I had
written down.** splat *accepts* it and emits the right files, but **the link
merges sections**: the two `.rodata` runs become adjacent and the `data` word
between them lands elsewhere. No yaml spelling fixes that, because it is the
linker script's doing, not splat's.

**3. The `.align 3` padding idea is wrong, measured.** Collapsing to a single
`.rodata` run from 0x12c5004 and hoping cc1psx's own alignment would pad
0x12c5014 to 0x12c5018 made it **worse** — 0x46de bytes differing from
0x12c5000 — so the next rodata object does **not** need 8-byte alignment and no
padding is emitted.

**4. The `u16 t[10]` fallback is closed by measurement, not by argument.**
Writing the array as ten elements with two trailing zeros gives a 20-byte pool
that would line up perfectly — and the body goes to **1369 words / 1332
differing**. It is a plain local initialiser, so the extra four bytes move the
frame and the copy length, exactly as the earlier note predicted. **Do not
retry it.**

### What is left to try

The problem reduces to one sentence: **supply four zero bytes inside the unit's
`.rodata`, between the compiled pool and the next rodata object.** The one
untried avenue is an `INCLUDE_RODATA` of a 4-byte object placed in the C file
after the function, so it lands in the same output section rather than in
`.data`:

    - [0x12c5000, data]
    - [0x12c5004, .rodata, ovl_dng_b57]   pool, then a 4-byte rodata object,
                                          then the unit's existing rodata

with the zero word emitted as a rodata listing and pulled in by
`INCLUDE_RODATA("asm/nonmatchings/ovl_dng_b57", D_b57_80170814)` positioned
after the function. Ordering within `.rodata` follows position in the object, and
the compiler's pool is emitted with the function, so an `INCLUDE_RODATA` after it
should follow it. **Untested.**

> The body itself has never been in doubt: **1366 words / 0 differing / 0 aligned
> differences**, all 33 bodies of the unit verifying with it in place. Everything
> above is about four bytes of zero in a different section.

### b57, SECOND ATTEMPT: the INCLUDE_RODATA route is closed too, for a reason worth knowing

Tried the one avenue the previous section named. **Closed, and reverted to
green** (check and containers rc=0, four artefacts byte-identical).

**There is no listing to include.** With `[0x12c5004, .rodata, ovl_dng_b57]`
covering the whole region, splat emits **nothing at all** for it — no
`D_b57_80170814` listing, no listing for the rodata objects that used to be at
0x12c5018. I checked both orderings, because the lo16 lesson said ordering
matters:

* **Function still a stub** → splat migrates the rodata into the function's own
  listing, exactly as it does in lo16. Nothing standalone to `INCLUDE_RODATA`.
* **Function landed first, then `make splat`** → splat emits nothing for the
  region at all, because with the owner landed it treats the rodata as the C's
  to supply.

So `INCLUDE_RODATA("asm/nonmatchings/ovl_dng_b57", D_b57_80170814)` has no file
to name in either order. **That route is closed.**

**And supplying the word from the C directly does not work either.** A
`static const u32 = 0;` placed after the function **is** emitted — verified in
`build/csrc/ovl_dng_b57.s` — but the container came back **+0x10 and 21.87%
differing**, because attributing the whole region to the unit also stops splat
emitting the rodata objects that follow at 0x12c5018, and the C does not supply
those. Narrowing the subsegment to end before them puts us back in the
interleaved form the link cannot honour.

### Where this actually stands

**Four routes closed by measurement** (interleaved subsegments, `.align 3`
padding, `u16 t[10]`, `INCLUDE_RODATA`/`static const`), and **one fact
established**: the compiled pool *can* be made to land exactly where the ROM has
the array, with the size difference gone and the first container difference at
the trailing word.

What remains is not a C question and not a yaml question in isolation: **the
unit's rodata would have to be assembled from the compiled pool, four bytes of
zero, and splat's existing objects, in that order, in one output section.** That
is a linker-script shape, and `build/dungeon.bin.ld` is generated by splat from
the yaml, so it means either a splat feature nobody here has used or a
hand-maintained script fragment.

> **The body remains 1366 words / 0 differing with all 33 bodies verifying.** It
> is worth saying plainly that this is now the most expensive four bytes in the
> project, and that the next person should weigh a linker-script change against
> leaving 1,366 finished words parked. **I would leave it parked** and spend the
> time on the other 88 parks, which need no build-system work at all.
