/* PARK: func_s17_800259D8, csrc/ovl_dng_s17.c, agent-h328, batch 37.
   Previous parks: agent-h318 at 791/13, agent-h390 at 791/13, agent-h217 at
   791/25.

   TARGET 791 WORDS.  BEST BUILT 791 WORDS, 13 ALIGNED DIFFERENCES -- still the
   same 13, byte for byte, and THE BODY BELOW IS UNCHANGED FROM h390's.
   Partition: 7 register-only, 0 immediate, 0 OPCODE, 6 position, 0 branch.
   1 member (tools/decomp/dngfam.py) -- no replication value.

   I MOVED NO ROWS EITHER.  What this session adds is a NEW MECHANISM that
   fixes the structural half of the fault for free, a RETRACTION of h318's
   "remaining contradiction", and a re-statement of what is left that names a
   different pass from the one h318 named.

   ==== THE RESIDUE (unchanged)

       R 218  lh v0,2(s6)     | lh $v1, 0x2($s6)
       R 219  lh v1,2(s1)     | lh $a0, 0x2($s1)
       R 220  lh a0,128(s4)   | lh $v0, 0x80($s4)
       R 221  subu v0,v0,v1   | subu $v1, $v1, $a0
       + 222  bgez v0,...     |                      abs, 3 slots EARLY
       + 223  move v1,v0      |
       + 224  negu v1,v1      |
       R 225  sll v0,a0,0x2   | sll $v0, $v0, 2
       -      (225/226/227)   | bgez $v1 / nop / negu $v1, $v1
       R 247  mflo v0         | mflo $v1
       R 249  sh v0,124(s4)   | sh $v1, 0x7C($s4)

   ==== NEW AND LOAD-BEARING: AN IN-PLACE ABS IS A SOURCE SPELLING, NOT A TIE

   h318's diagnosis -- that `combine_regs' cannot tie `(set 93 (abs 213))'
   because `dd' is set in both arms so `reg_qty[93] == -1' -- is CORRECT and
   its proof stands.  What does NOT follow is h318's conclusion that the
   in-place abs therefore needs `dd' block-local.  NO TIE IS NEEDED AT ALL:
   write the chain so that the SAME VARIABLE is loaded, subtracted and
   absoluted, and gcc emits one pseudo with no tie to make.

       dd = *(s16 *)((u8 *)v + 0x2);
       dd = dd - *(s16 *)(m + 0x2);
       dd = __builtin_abs(dd);

   `.lreg' then holds `(insn 379 (set (reg/v:SI 93) (abs:SI (reg/v:SI 93))))'
   -- operand and destination the same pseudo -- where the parked body holds
   `(set (reg/v:SI 93) (abs:SI (reg:SI 213)))'.  The emitted abs becomes
   `bgez aN / nop / negu aN,aN': the misplaced `move' is GONE, the `nop'
   matches, the word count stays 791 and the opcode partition stays 0.
   SO h318's "REMAINING CONTRADICTION" IS RETRACTED.  There is no conflict
   between an in-place abs and a shared division: the arms keep their own abs
   triples, the division stays in the join, and h318's `minimum = 2'
   cross-jump rule is never tripped.  That rule itself STANDS and is still the
   reason the five duplicated-division cells cost 4 words.

   ==== WHAT IT COSTS, AND WHERE THE FAULT MOVED TO

   The in-place chain triples `dd's reference count and strips its copy
   preference, and `.lreg'/`.greg' say so:

       parked body  Register 93 used  4 times across 10 insns
                    ;; 93 preferences: 3        (= $v1, the ROM's register)
                    ;; 93 conflicts: ... 2 ...  (so not $v0)
                    allocated 14th  ->  $v1    CORRECT
       in place     Register 93 used 12 times across 22 insns
                    NO preferences line at all
                    ;; 93 conflicts: ... 2 3 ... (so neither $v0 NOR $v1)
                    allocated  6th  ->  $a0    WRONG

   The new hard conflict with $v1 is NOT global-alloc's doing.  It is local
   alloc: `(set (reg 226) (ashift (reg 95) 2))' in the SECOND arm -- the
   index times four -- is a block-local quantity and `.greg' prints `226 in 3'.
   MIPS DEFINES NO `REG_ALLOC_ORDER', so `find_free_reg' (local-alloc.c)
   scans hard registers in ASCENDING NUMBER and hands out $v0 then $v1.  Arm 2
   needs TWO local registers at once, because the shift temp and the
   `addiu $vX, $sp, 0x28' array-base temp are both live into the `addu' that
   adds them; so they take $v0 and $v1, and `dd' -- a global, allocated after
   -- can have neither.

   ==== WHAT IS LEFT, STATED AS AN ARITHMETIC REQUIREMENT

   Read the ROM's two arms as a register budget:

       arm 1: dd $v1 | op2 $a0 | index chain $v0 (lh/sll/addu/lh, all tied)
       arm 2: dd $v1 | op2 $v0 | index chain $a0 | array-base temp $v0

   In BOTH arms the LOCAL quantities use only $v0 and $a0 and NEVER $v1, while
   `dd' -- which is live across both arms and the join, so it is a global
   allocno -- holds $v1.  Two overlapping local quantities under an ascending
   `find_free_reg' must take $v0 and $v1.  THEREFORE $v1 WAS UNAVAILABLE TO
   local-alloc IN BOTH ARMS, and `find_free_reg's only source of
   unavailability is `used', built from `fixed_reg_set' plus
   `regs_live_at[ins]' over the quantity's range -- and `regs_live_at' is a
   HARD_REG_SET seeded from `basic_block_live_at_start[b]' (local-alloc.c:1269)
   plus local-alloc's own `post_mark_life'.  A pseudo that global-alloc has not
   reached contributes NOTHING to it.

   SO THERE IS A GENUINE GAP BETWEEN THIS MODEL AND THE ROM, AND I HAVE NOT
   CLOSED IT.  Marked as the open question, with the three candidates, because
   exactly one of them must be wrong:
     (i)   `dd' is not a plain global allocno in the original at all;
     (ii)  `basic_block_live_at_start' for the arms contributes a hard $v1 that
           I have not accounted for;
     (iii) one of the arms' quantities is allocated through
           `qty_phys_sugg'/`qty_phys_copy_sugg' in `block_alloc's FIRST pass,
           which tries only suggested registers and so can skip $v1.
   (iii) is the one I would read first, and I did not read `block_alloc's
   two-pass structure or its `qty_sugg_compare' order at all.
   NOT ESTABLISHED: which of the three it is.  What IS established, and is new,
   is that the competition is local-alloc's ascending `find_free_reg' and NOT
   global-alloc's `find_reg' -- so h318's pointer at the `find_reg' /
   `expand_preferences' lever is aimed one pass too late.  h318 half-caught
   this itself ("the arm's subtraction temp is BLOCK-LOCAL, so it is allocated
   by local_alloc's find_free_reg, a different function"); the part it did not
   draw is that this makes the whole residue local-alloc's, `dd' included,
   because local-alloc's choices become `dd's hard conflicts.

   ==== CELLS I MEASURED (aligndiff --breakdown, from the 791/13 body)

   Eighteen spellings, EIGHT distinct residues.  Rows sharing a residue are
   BIT-IDENTICAL and are ONE non-result, not several facts.

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | the body below, as parked by h390                     |  791  |  13  |
   | + per-arm block-scope `d1' carrying the whole chain,   |  791  |  13  |
   |   `dd = d1' at the end of each arm                     |       |      |
   | + the same with `ee' read between the abs and the copy |  791  |  13  |
   |   -- all three BIT-IDENTICAL: cse propagates `d1' back |       |      |
   |      onto `dd', so the carrier never exists            |       |      |
   | the abs alone split off (`dd = a - b; dd = abs(dd)')   |  791  |  20  |
   | + the abs statement moved after the `ee' read          |  791  |  20  |
   |   -- BIT-IDENTICAL: the abs's SOURCE POSITION is inert |       |      |
   | THE WHOLE CHAIN IN PLACE (load, subtract, abs on `dd') |  791  |  22  |
   | + the `m' operand through a per-arm block-scope local  |  791  |  22  |
   | + the `ee' read FIRST in the arm                       |  791  |  22  |
   | + `dd' declared last instead of first                  |  791  |  22  |
   | + `ee = __builtin_abs(ee)' as its own statement        |  791  |  22  |
   |   -- all five BIT-IDENTICAL.  Declaration order        |       |      |
   |      measuring identically rules allocation PRIORITY   |       |      |
   |      out by the batch brief's own test                 |       |      |
   | + per-arm block-scope index locals                     |  792  |  25  |
   | + no index local at all, the read inlined in both arms |  792  |  25  |
   | + the index local's statement moved down one slot      |  792  |  25  |
   | + in-place `ee' abs on top of per-arm index locals     |  792  |  25  |
   |   -- all four BIT-IDENTICAL, and 20 of those 25 rows   |       |      |
   |      are independent: 5 are branch displacements       |       |      |
   |      derivative of the one extra word                  |       |      |
   | + `tp = &t[k]' pointer local in arm 2                  |  791  |  23  |
   | + `ee' reused as its own index carrier                 |  791  |  25  |
   | + the `m' operand through a SHARED cross-block local,  |  791  |  24  |
   |   read BEFORE `dd's load                               |       |      |
   | + the same read AFTER `dd's load                       |  791  |  24  |

   THOSE LAST TWO ARE THE MOST INTERESTING PAIR IN THE TABLE AND THEY ARE
   DELIBERATELY NOT COLLAPSED: they read 24 and 24 and their rows are
   DIFFERENT (hashes 802da2a2 and ba909096).  Making the `m' operand
   cross-block removes one local quantity per arm, and then
     `mm' read FIRST  -- the index chain comes out RIGHT
                         (`sll v0,v0,0x2' in place, row 220 gone) and the two
                         subtraction loads come out SWAPPED;
     `mm' read SECOND -- the two loads come out RIGHT and the index chain
                         breaks again.
   Nothing in this park has had both at once.  That is the batch brief's
   "AN EQUAL ROW COUNT CAN HIDE A DIFFERENT FAULT" row firing, and it is the
   cell I would cross next: the shared-`mm' shape times the in-place chain
   times a statement order, rather than any one of the three.

   ==== WHAT THIS PARK'S SWEEPS HELD CONSTANT

   h217's 21 cells, h390's 9 and h318's 2 are all SCHEDULING spellings and
   hold the register allocation fixed; h318 said so and was right.  My 18 are
   the first that vary the ALLOCATION, and they hold two things fixed:
     the division stays SHARED in the join in every one of them (h318's
       `minimum = 2' rule says it must, and I did not re-test that);
     `dd' is a cross-block variable in every one of them, so no cell makes the
       arms' chains block-local all the way to the division.
   The second is the one to break, and (i) above is the same statement from
   the other side.

   ==== CARRIED, NOT RE-MEASURED BY ME

   All of h318's and h390's "CARRIED ... NOT RE-MEASURED" list stands
   unchanged: the 0x20-byte stack copy needing a `u8 *sr' source local; the
   step table as 4-byte structs; `s32 ee' not `s16'; case 2's 7-state
   retirement block written TWICE; case 7's counter store through an array
   ref; case 6's single read of r+0x60 with the -0x14 read first; case 3's
   +0x3C store written third; the o/n/m head triple; the
   `(((u16 *)r)[0x15] >> 9) & 0x7' array ref; the nested-if func_8003DF74
   gate; the three descending c[0xE], c[0xD], c[0xC] byte stores; the
   `e[0x24] + *(u8 *)&D_8006CCD8[k]' byte lookup; the second inline read of
   r+0x60; and the `*(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1' bump.  The
   residue is inside 12 words of case 1, so none is in play.  h390's
   "RE-PRICED AND STILL FLAT" note on h217's unmeasurable list also stands.

   Also carried: h318's retraction of h390's "a load beats an abs in every
   priority tie" (there is no tie at sched2 -- `.sched2' block 14 reads
   `;; ready list at T-2: 377', the abs ALONE), and its proof that
   `potential_hazard' is not a per-unit constant.  I did not re-read the sched
   dumps; nothing I measured depends on them, and the in-place abs result is
   consistent with them, since it changes the INSN rather than the schedule.

   PROTOTYPE / ARITY -- CARRIED FROM h318 AND h390, NOT RE-CHECKED BY ME:
   func_s17_80024098 is called with THREE arguments at one site here while its
   landed definition higher in this unit takes TWO, so the unit needs
   `void func_s17_80024098_3(u8 *, u8, u8 *) __asm__("func_s17_80024098");'.
   ONE landed precedent of the identical shape exists, at
   csrc/ovl_dng_s20.c:126 against a two-argument definition at :1721, used at
   :451.  I touched no prototype, arity, alias, `const' or width, and added no
   shared struct field.

   OWNS jtbl_s17_80024078 -- 8 words, 8 cases + 0 pad, minval 0, 8 distinct
   targets, no default arm.  The ROM arm labels ascend, so entry-address order
   is ascending case order and the arms are written 0..7 with case 0 falling
   through into case 1.  CARRIED FROM h217's standalone compile, NOT
   RE-MEASURED BY ME EITHER -- I changed nothing that adds, removes, reorders
   or re-gates an arm, and every cell above is 791 or 792 words with the
   switch untouched.  This body did not reach 0, so the "settle arm order by a
   standalone tools/cdkgcc -S before handing back" rule did not trigger; it
   MUST be run before this body is ever landed.

   THE TWIN IS func_s20_80024064 in csrc/ovl_dng_s20.c, LANDED at 488 words
   with a nine-row priced fact table -- the same actor in another bank.

   WHAT IT DOES.  The eight-state driver of a summoned actor.  State 0 paints
   the slot grey, sets its 0x1000 scale pair, copies the 12-byte
   D_s17_80026634 record onto the payload at +0xA2 and publishes it at
   s->unk_08, then latches the owner's facing (bits 9..11 of r[0x2A]) at +0x80
   and falls through.  State 1 asks func_8003DF74 for the spawn offset, seeds
   the mover from the owner, and then -- if the owner has a target at r+0x60 --
   aims at it, reading the per-facing step from the 0x20-byte D_s17_80024058
   table copied onto the stack, or else aims straight ahead; it ends by
   spawning eight 0x12 nodes stepped by func_s17_80025814 and drawn by
   func_s17_80024704.  State 2 integrates the aim over the remaining +0x7C
   frames, retiring to state 7 when the target goes away or func_800A4778 says
   the tile is blocked, and to state 3 when the count runs out.  State 3
   spawns the single 0x12 node that func_s17_80025470 steps and
   func_s17_80024FD4 draws.  State 4 fades the slot over 30 frames by
   (0x1E - n) scaled by 0x80 and by 0xE0, both over 0x1E, while spawning four
   0xE02020 particles a frame through func_s17_80025338.  State 5 waits on
   +0x88.  State 6 raises 0x10000000 on the target's +0x1C, pulses its colour
   for 0x47 frames and then calls func_s17_80024098.  State 7 counts 0xF
   frames and clears D_8008346C, the node redraw bit and D_800814A0.

   ==== GATE (agent-h328, 2026-11-27)

   ovlverify over all ELEVEN definitions in the unit, named literally on the
   command line (cfuncs describe_functions: 11 definitions; describe_stubs: 0
   remaining stubs, so nothing is subtracted), with `func_s17_800259D8'
   asserted present in that DEFINITION list by name.  11 names, 11 rows, ten
   of them 0 differing: func_s17_80024098 60/0, func_s17_80024188 351/0,
   func_s17_80024704 21/0, func_s17_80024758 543/0, func_s17_80024FD4 21/0,
   func_s17_80025028 148/0, func_s17_80025278 48/0, func_s17_80025338 78/0,
   func_s17_80025470 233/0, func_s17_80025814 113/0, func_s17_800259D8
   791 words / 12 differing (13 aligned).  Every cell above was measured on a
   tools/decomp/onefunc.py standalone whose baseline was confirmed against the
   spliced unit first -- 791/13 both ways, identical rows.  relocheck NOT RUN
   (it needs a build).

   ================  FIFTH AGENT, agent-h340, batch 38.  791 / 13.  ================

   FIGURE UNCHANGED: 791 built words against 791 target, 13 aligned differences,
   partition 7 register-only / 0 immediate / 0 opcode / 6 position.  THE BODY
   BELOW IS UNCHANGED from h390's and I moved no rows either.  Reproduced twice
   -- parksplice into the real unit and a tools/decomp/onefunc.py standalone --
   791/13 both ways with IDENTICAL rows.

   WHAT THIS SESSION ADDS: h328's open question is ILL-POSED, the quantity that
   decides arm 1 is one NO agent has named, the proof is free off the listing,
   and the residue is now a SINGLE requirement that is provably self-cancelling
   in C.  Also, and nobody has said it: ARM 2 IS AT ZERO ROWS.  Grouped by
   address the 13 rows are ELEVEN in arm 1 (80025D40..80025D50 plus the three
   inserted and three deleted abs words) and TWO in the SHARED JOIN -- rows 247
   and 249, `mflo v0' / `sh v0,0x7C($s4)' against `mflo $v1' / `sh $v1', which
   are the QUOTIENT's register.  Those two are NOT purely arm-1 derivative:
   they survive the per-arm-local cell below, so the quotient is a third thing
   to account for and this park has never separated it from the arms.

   ==== THE SENTENCE THAT RULES THE AXIS OUT, AND IT IS h328's OWN

   h328 ends with three candidates and "exactly one of them must be wrong",
   having shown that local-alloc's `used' set cannot know about a pseudo
   global-alloc has not reached.  That reasoning is correct.  The question is
   ill-posed because of an assumption made before it: that the quantities
   competing in the arms are the ones h328 listed.  They are not.  The quantity
   that takes $v0 in the TARGET's arm 1 is the INDEX CHAIN, and h328's register
   budget does not contain it as a competitor at all -- it reads the index chain
   as `$v0' in arm 1 and `$a0' in arm 2 without asking how one variable does
   that.

   ==== THE PROOF, FREE OFF THE LISTING, NO COMPILE

   The same source variable `k' holds DIFFERENT HARD REGISTERS in the two arms
   of the target:

       80025D48  lh $v0, 0x80($s4)     arm 1
       80025D78  lh $a0, 0x80($s4)     arm 2

   A global allocno has ONE hard register for its whole live range.  Therefore
   the original's index value is NOT a cross-block variable: it is BLOCK-LOCAL
   TO EACH ARM.  In this body `k' is declared at function scope and assigned in
   both arms, so it is a global allocno -- confirmed from `.greg':
   `;; 30 regs to allocate: 341 350 90 89 88 95 ...', where 95 is `k',
   allocated 6th of 30, and it still gets $a0.

   AND NO GLOBAL-SIDE CHANGE CAN FIX THAT.  local_alloc runs before
   global_alloc, so arm 1's two block-local quantities are committed first and
   `find_free_reg' ascends from $v0: $v0 and $v1 are gone before global_alloc
   reaches `k'.  `k' can only ever get $a0 while it is global.  So h328's
   pointer at local-alloc is right and the remedy is a SCOPE change, not a
   priority or lifetime change.

   ==== THE `move' / `nop' IS NOT A FAULT OF ITS OWN -- RETRACTED AS A TARGET

   h328 reads the misplaced `move' as needing an in-place abs in the SOURCE.
   It does not.  `abssi2' emits `bgez / move $0,$1 / negu' when operand 0 and
   operand 1 differ after allocation and `bgez / nop / negu' when they coincide.
   THIS BODY'S ARM 2 ALREADY EMITS THE `nop' FORM from the identical source
   spelling `dd = __builtin_abs(a - b)', at zero rows.  So the `nop' is a
   CONSEQUENCE of dd_pre and dd landing in one hard register, and h328's
   in-place-abs spelling is not required -- which is why it priced 20 and 22.

   ==== WHAT I MEASURED, AND WHAT IT PROVED

   Per-arm block-scope index locals (fresh `k1' / `k2', function-scope `k'
   removed) -- h328's "per-arm block-scope index locals 792/25" shape with
   fresh names instead of a reused `k':

       791 / 13   the body below, as parked
       792 / 23   per-arm block-scope index locals k1 / k2

   Worse, and it is the informative failure.  ARM 1's REGISTERS GO CORRECT:
   A becomes $v1, the index becomes $v0, the shift is in place, the abs loses
   its `move' and gains the `nop', and row 218 closes.  The emitted arm 1 is

       lh $v1,2($s6) / lh $v0,2($s1) / nop / subu $v1,$v1,$v0 / lh $v0,0x80($s4)
       / bgez / negu $v1 / sll $v0,$v0,2 / addu $v0,$sp,$v0 / lh $v0,0x28($v0)

   against the target's

       lh $v1,2($s6) / lh $a0,2($s1) / lh $v0,0x80($s4) / subu $v1,$v1,$a0
       / sll $v0,$v0,2 / addu $v0,$sp,$v0 / lh $v0,0x28($v0) / bgez / nop / negu

   The one remaining arm-1 fault is that B takes $v0 where the target has $a0,
   because the index load has moved BELOW the subtraction and no longer overlaps
   B; the unfilled load-delay `nop' that follows is the one extra word.  Arm 2
   regresses from 0 rows to 7.

   ==== WHY THE INDEX LOAD MOVES, READ OUT OF `.sched' AND NOT INFERRED

       ;; ready list at T-6: 376 (7f000001) 365 (7f000001), now 376 365
       ;; insn 365 has a greater potential hazard, now 365 376

   365 is the index load, 376 the subtraction.  BOTH are boosted to the flat
   `max_priority' 0x7f000001, so they tie EXACTLY, and `schedule_select's
   "select the first one with the largest potential hazard" arm then promotes
   the LOAD to ready[0].  ready[0] is picked first and the scheduler builds the
   block from its end, so the load is EMITTED LAST -- after the subtraction.

   In the PARKED body the index load is NOT boosted: `k' is set in both arms, so
   `reg_n_sets != 1', so `birthing_insn_p' returns 0.  It is then picked last
   and emitted FIRST, which is exactly the target's order.  Confirmed in
   `.lreg': parked order 370(A) 374(B) 365(k) 376(subu); k-local order
   370 374 376 365, with EVERYTHING ELSE IDENTICAL.

   ==== THE RESIDUE AS ONE REQUIREMENT, AND IT IS SELF-CANCELLING

   The index pseudo must be SIMULTANEOUSLY

     (a) BLOCK-LOCAL, so local_alloc ranks it by `QTY_CMP_PRI' and
         `find_free_reg' hands it $v0 ahead of the A / dd chain; and
     (b) MULTI-SET, so `adjust_priority's boost does not fire and sched1 emits
         its load BEFORE the subtraction.

   In C those pull opposite ways: a pseudo assigned in two basic blocks is not
   block-local, and a pseudo assigned once is boosted.  THAT IS THE WHOLE
   RESIDUE, and it is why every cell in this park's four tables reads 13, 20,
   22, 23 or 25 and none reads 0.

   ==== CELLS I MEASURED (each restored to byte-identical before the next)

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | the body below, as parked                             |  791  |  13  |
   | `ee' read BEFORE `dd' in arm 1 only                   |  791  |  13  |
   |   -- BIT-IDENTICAL.  New: h328 only tried this ON TOP |       |      |
   |      of the in-place chain.  Arm-internal statement   |       |      |
   |      order is inert on the PARKED body too            |       |      |
   | per-arm block-scope index locals k1 / k2              |  792  |  23  |
   | + the index local doubled in place, `k1 = k1 * 2'     |  792  |  23  |
   |   -- BIT-IDENTICAL, and `.sched' shows insn 365 STILL |       |      |
   |      boosted: combine absorbs the second set into the |       |      |
   |      index, so it is NOT a second `reg_n_sets'        |       |      |
   | + `ee' before `dd' on the k-local body                |  792  |  23  |
   |   -- BIT-IDENTICAL                                    |       |      |

   ==== IF THIS IS A FLOOR, WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE WRONG

   A C spelling that gives the ARM-LOCAL index pseudo a SECOND SET inside the
   same basic block, surviving cse AND combine, at ZERO word cost.  Three were
   tried and all were absorbed.  Two more are ruled out BY READING rather than
   by measurement, and both readings should be checked before they are trusted:
     an in-place ADDRESS bump (`tp = (u8 *)t; tp += ...') forces offset 0 in the
       load, where the target folds 0x28 into it -- so it costs a word, and it
       is arm 2's emitted shape rather than arm 1's;
     a `volatile' reload adds a real load and costs a word outright.
   NOT ESTABLISHED: whether `reg_n_sets' is recomputed after combine.  I read
   the boost's EFFECT in `.sched', not the counter itself, so "combine absorbs
   the second set" is an inference from a flag, not a reading of a count.

   ==== WHAT THIS SWEEP HELD CONSTANT

   The division stays SHARED in the join in every cell.  `dd' and `ee' stay
   cross-block in every cell.  I varied ONLY the index value's scope, its set
   count, and the arm's statement order.  I did NOT vary the two arms'
   address spellings, and that asymmetry is load-bearing and already correct:
   arm 1's 0x28 is folded into the load off `((s16 *)t)[k * 2]' while arm 2's is
   a materialised `addiu $v0, $sp, 0x28' off `t[k].unk_02', and both match the
   target.  I also did not re-test h318's `minimum = 2' cross-jump rule.

   ==== CARRIED, NOT RE-MEASURED BY ME

   Every "CARRIED" item of h217, h318, h390 and h328 stands unchanged, and the
   whole of h328's cell table stands -- I reproduced its baseline exactly and
   contradicted none of its figures, only its framing.  PROTOTYPE / ARITY /
   ALIAS / const / WIDTH: I touched NONE, added no shared struct field, and did
   not re-check the `func_s17_80024098_3' three-argument alias.

   OWNS jtbl_s17_80024078 -- unchanged by this run.  I added, removed, reordered
   and re-gated no arm, and every cell above is 791 or 792 words with the switch
   untouched.  The body did not reach 0, so the standalone-compile arm-order
   check did not trigger; it MUST be run before this body is ever landed.

   ==== GATE (agent-h340, 2026-11-27)

   ovlverify over all ELEVEN definitions in the unit copy, named literally on
   the command line.  cfuncs describe_functions: 11 definitions;
   describe_stubs: 0 stubs, so nothing is subtracted; `func_s17_800259D8'
   asserted present in that DEFINITION list by name.  11 names, 11 rows, ten at
   0 differing: func_s17_80024098 60/0, func_s17_80024188 351/0,
   func_s17_80024704 21/0, func_s17_80024758 543/0, func_s17_80024FD4 21/0,
   func_s17_80025028 148/0, func_s17_80025278 48/0, func_s17_80025338 78/0,
   func_s17_80025470 233/0, func_s17_80025814 113/0, and func_s17_800259D8
   791 words / 12 differing masked (13 aligned).  EXIT STATUS READ DIRECTLY,
   NOT THROUGH A PIPELINE: ovlverify exits 1, accounted for ENTIRELY by the
   parked body's non-zero count -- the captured output contains no refusal, no
   stub message and no traceback (grep count 0).  relocheck NOT RUN (needs a
   build).

   DECLARATIONS
   extern u8 D_s17_80026634[];
   extern u8 D_80026640[];
   extern u8 D_8002664C[];
   extern u8 D_80045340[];
   extern u8 D_800DDC40[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s32 D_8008346C;
   UnkNode *func_8003FC64(s32);
   u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
   s32 func_800A4778(u16, u16, s16, s32);
   s32 func_800A56E0(s32);
   void func_s17_80024098_3(u8 *, u8, u8 *) __asm__("func_s17_80024098");
   typedef struct UnkDngS17Step
   {
       u16 unk_00;
       u16 unk_02;
   } UnkDngS17Step;
   END DECLARATIONS
*/
void func_s17_800259D8(u8 *p, UnkVec *v, u8 *c)
{
    u16 out[3];
    UnkDngS17Step t[8];
    UnkNode *n;
    UnkNode *n2;
    u8 *r;
    u8 *b;
    u8 *m;
    u8 *e;
    u8 *q;
    u8 *u;
    u8 *mv;
    s32 i;
    s32 dd;
    s32 ee;
    s32 k;
    s32 f;
    u8 *sr;

    r = *(u8 **)p;
    sr = (u8 *)D_s17_80024058;
    memcpy(t, sr, 0x20);
    n = (UnkNode *)(r - 0x20);
    b = (u8 *)n->unk_08;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)(c + 0xC) = 0x808080;
        *(s16 *)(c + 0x1E) = 0x1000;
        *(s16 *)(c + 0x1C) = 0x1000;
        memcpy(p + 0xA2, D_s17_80026634, 0xC);
        *(u32 *)(c + 0x8) = (u32)(p + 0xA2);
        D_80026664 = 1;
        *(s16 *)(p + 0x80) = (((u16 *)r)[0x15] >> 9) & 0x7;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        /* fallthrough */
    case 1:
        if (func_8003DF74((u8 *)((UnkSlot *)n->unk_0C)->unk_08, (UnkSlot *)n->unk_0C, (s16 *)out,
                          0) == NULL)
        {
            if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
            {
                break;
            }
        }
        *(s16 *)((u8 *)v + 0x2) = *(u16 *)(b + 0x2);
        *(s16 *)((u8 *)v + 0x6) = *(u16 *)(b + 0x6);
        *(s16 *)((u8 *)v + 0xA) = *(u16 *)(b + 0xA);
        if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
        {
            *(s16 *)((u8 *)v + 0x2) += out[0];
            *(s16 *)((u8 *)v + 0x6) += out[1];
            *(s16 *)((u8 *)v + 0xA) += out[2];
        }
        else
        {
            *(s16 *)((u8 *)v + 0xA) -= 0x40;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if ((p[0x7A] & 0x4) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(c + 0x10) = 0x20;
            c[0xE] = 0x80;
            c[0xD] = 0x80;
            c[0xC] = 0x80;
            *(u16 *)(c + 0x14) |= 0xC;
            p[0x7A] |= 0x4;
        }
        if (*(u8 **)(r + 0x60) != NULL)
        {
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            *(s16 *)(p + 0x74) = *(u16 *)(m + 0x2);
            *(s16 *)(p + 0x76) = *(u16 *)(m + 0x6);
            *(s16 *)(p + 0x78) = *(u16 *)(m + 0xA) - D_800DDC40[(*(u8 **)(r + 0x60))[0x13]] - 0x60;
            e = *(u8 **)(r - 0x14);
            p[0xAE] = e[0x24] + *(u8 *)&D_8006CCD8[*(s16 *)(p + 0x80)];
            p[0xAF] = e[0x25] + *(u8 *)&D_8006CCE8[*(s16 *)(p + 0x80)];
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            if (*(s8 *)(r + 0x72) != e[0x24])
            {
                k = *(s16 *)(p + 0x80);
                dd = __builtin_abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)(m + 0x2));
                ee = ((s16 *)t)[k * 2];
            }
            else
            {
                k = *(s16 *)(p + 0x80);
                dd = __builtin_abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)(m + 0x6));
                ee = (s16)t[k].unk_02;
            }
            *(s16 *)(p + 0x7C) = dd / __builtin_abs(ee);
        }
        else
        {
            *(s16 *)(p + 0x7C) = 0x80;
            *(s16 *)(p + 0x74) =
                *(u16 *)((u8 *)v + 0x2) + (t[*(s16 *)(p + 0x80)].unk_00 << 7);
            *(s16 *)(p + 0x76) = *(u16 *)((u8 *)v + 0x6) +
                                 t[*(s16 *)(p + 0x80)].unk_02 * *(u16 *)(p + 0x7C);
            *(s16 *)(p + 0x78) = *(u16 *)(r + 0x88) - 0x50;
        }
        *(s32 *)((u8 *)v + 0xC) = (s16)t[*(s16 *)(p + 0x80)].unk_00 << 16;
        *(s32 *)((u8 *)v + 0x10) = t[*(s16 *)(p + 0x80)].unk_02 << 16;
        *(s32 *)((u8 *)v + 0x14) = ((*(s16 *)(p + 0x78) << 16) - v->unk_08) / *(s16 *)(p + 0x7C);
        *(s16 *)(p + 0x84) = 0;
        *(s16 *)(p + 0x9C) = 0x37;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        for (i = 0; i < 8; i++)
        {
            n2 = func_8003FC64(0x12);
            if (n2 != NULL)
            {
                q = (u8 *)n2 + 0x20;
                *(u32 *)(q + 0x38) = (u32)r;
                *(u32 *)(q + 0x44) = (u32)v;
                *(u32 *)(q + 0x48) = (u32)c;
                *(u32 *)(q + 0x4C) = (u32)p;
                n2->unk_10 = (u32)func_s17_80025814;
                func_8004491C(n2, (u32)func_s17_80024704);
                u = (u8 *)n2->unk_0C;
                *(s16 *)(u + 0x10) = 0x20;
                *(u16 *)(u + 0x14) |= 0xC;
                mv = (u8 *)n2->unk_08;
                *(s16 *)(q + 0xA) = (rand() & 0x7) + 0xC;
                *(s16 *)(q + 0xC) = rand() & 0xFFF;
                *(s16 *)(u + 0x16) = (rand() & 0xFF) << 4;
                *(s16 *)(u + 0x18) = (rand() & 0xFF) << 4;
                *(s16 *)(u + 0x1A) = (rand() & 0xFF) << 4;
                *(s32 *)(mv + 0x0) = *(s16 *)(q + 0xA) * func_80064584(*(s16 *)(q + 0xC)) << 4;
                *(s32 *)(mv + 0x4) = *(s16 *)(q + 0xA) * func_800644B8(*(s16 *)(q + 0xC)) << 4;
                *(s16 *)(mv + 0xA) = *(u16 *)((u8 *)v + 0xA);
                u = (u8 *)n2->unk_0C;
                *(s16 *)(u + 0x1E) = 0x1000;
                *(s16 *)(u + 0x1C) = 0x1000;
                u[0xE] = 0x80;
                u[0xD] = 0x80;
                u[0xC] = 0x80;
                memcpy((u8 *)n2 + 0x4C, D_80026640, 0xC);
                *(u32 *)(u + 0x8) = (u32)((u8 *)n2 + 0x4C);
            }
        }
        break;
    case 2:
        if (*(s16 *)(p + 0xA0) == 0)
        {
            *(s16 *)(p + 0xA0) = 1;
            p[0xAA] += 0x18;
        }
        else
        {
            *(s16 *)(p + 0xA0) = 0;
            p[0xAA] -= 0x18;
        }
        if ((s16)func_800A4778(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                               *(s16 *)((u8 *)v + 0xA), (s32) * (u8 **)(r + 0x60)) != 0)
        {
            *(s16 *)(p + 0xA) = 7;
            *(s16 *)(p + 0x84) = 0;
            c[0xE] = 0;
            c[0xD] = 0;
            c[0xC] = 0;
            break;
        }
        {
            if (*(u8 **)(r + 0x60) == NULL)
            {
                c[0xC] -= 4;
                c[0xD] -= 4;
                c[0xE] -= 4;
                if (c[0xC] == 0)
                {
                    *(s16 *)(p + 0x7C) = 1;
                }
            }
            if ((*(s16 *)(p + 0x7C) -= 1) <= 0)
            {
                if (*(u8 **)(r + 0x60) != NULL)
                {
                    *(s16 *)(p + 0xA) = 3;
                    *(s16 *)(p + 0x84) = 0;
                    m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
                    *(s16 *)((u8 *)v + 0x2) = *(u16 *)(m + 0x2);
                    *(s16 *)((u8 *)v + 0x6) = *(u16 *)(m + 0x6);
                    *(s16 *)((u8 *)v + 0xA) = *(u16 *)(p + 0x78);
                    func_800A56E0(0x300);
                    break;
                }
                *(s16 *)(p + 0xA) = 7;
                *(s16 *)(p + 0x84) = 0;
                c[0xE] = 0;
                c[0xD] = 0;
                c[0xC] = 0;
                break;
            }
            *(s32 *)((u8 *)v + 0xC) = ((*(s16 *)(p + 0x74) << 16) - v->unk_00) / *(s16 *)(p + 0x7C);
            *(s32 *)((u8 *)v + 0x10) =
                ((*(s16 *)(p + 0x76) << 16) - v->unk_04) / *(s16 *)(p + 0x7C);
            *(s32 *)((u8 *)v + 0x14) =
                ((*(s16 *)(p + 0x78) << 16) - v->unk_08) / *(s16 *)(p + 0x7C);
            v->unk_00 += *(s32 *)((u8 *)v + 0xC);
            v->unk_04 += *(s32 *)((u8 *)v + 0x10);
            v->unk_08 += *(s32 *)((u8 *)v + 0x14);
            break;
        }
    case 3:
        if (*(s16 *)(p + 0xA0) == 0)
        {
            *(s16 *)(p + 0xA0) = 1;
            p[0xAA] += 0x18;
        }
        else
        {
            *(s16 *)(p + 0xA0) = 0;
            p[0xAA] -= 0x18;
        }
        n2 = func_8003FC64(0x12);
        if (n2 != NULL)
        {
            q = (u8 *)n2 + 0x20;
            *(s16 *)(q + 0x2) = 0;
            *(u32 *)(q + 0x38) = (u32)r;
            *(u32 *)(q + 0x3C) = (u32) * (u8 **)(r + 0x60);
            *(s16 *)(q + 0xA) = 0xC;
            *(s16 *)(q + 0xC) = 0x8;
            *(u32 *)(q + 0x40) = (u32)p;
            *(s16 *)(q + 0xE) = 0;
            *(s16 *)(q + 0x10) = 0;
            *(s16 *)(q + 0x12) = 0;
            *(s16 *)(q + 0x1C) = 0;
            *(s16 *)(q + 0x1A) = 0x40;
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            n2->unk_10 = (u32)func_s17_80025470;
            func_8004491C(n2, (u32)func_s17_80024FD4);
            u = (u8 *)n2->unk_0C;
            *(s16 *)(u + 0x10) = 0x20;
            *(u16 *)(u + 0x14) |= 0xC;
            mv = (u8 *)n2->unk_08;
            *(s32 *)(mv + 0x0) = *(s32 *)(m + 0x0);
            *(s32 *)(mv + 0x4) = *(s32 *)(m + 0x4);
            *(s32 *)(mv + 0x8) =
                *(s32 *)(m + 0x8) - (D_800DDC40[(*(u8 **)(r + 0x60))[0x13]] << 15);
            u = (u8 *)n2->unk_0C;
            *(s16 *)(u + 0x1E) = 0x1000;
            *(s16 *)(u + 0x1C) = 0x1000;
            u[0xE] = 0x80;
            u[0xD] = 0x80;
            u[0xC] = 0x80;
            memcpy((u8 *)n2 + 0x4C, D_8002664C, 0xC);
            *(u32 *)(u + 0x8) = (u32)((u8 *)n2 + 0x4C);
        }
        *(s16 *)(p + 0xA) = 4;
        *(s16 *)(p + 0x84) = 0;
        break;
    case 4:
        *(s16 *)(p + 0x84) = *(u16 *)(p + 0x84) + 1;
        if (*(s16 *)(p + 0x84) < 0x1E)
        {
            c[0xC] = (0x1E - *(s16 *)(p + 0x84)) * 0x80 / 0x1E;
            c[0xD] = (0x1E - *(s16 *)(p + 0x84)) * 0x80 / 0x1E;
            c[0xE] = (0x1E - *(s16 *)(p + 0x84)) * 0xE0 / 0x1E;
            if (*(s16 *)(p + 0xA0) == 0)
            {
                *(s16 *)(p + 0xA0) = 1;
                p[0xAA] += 0x18;
            }
            else
            {
                *(s16 *)(p + 0xA0) = 0;
                p[0xAA] -= 0x18;
            }
            for (i = 0; i < 4; i++)
            {
                func_s17_80025338((UnkNode *)(p - 0x20), *(s16 *)(p + 0x80), 0xE02020,
                                  (rand() & 0xFF) | 0x80, 0, 0, 0);
            }
        }
        else
        {
            *(s16 *)(p + 0x84) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            *(u16 *)(c + 0x14) |= 0x80;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x88) != 0)
        {
            *(s16 *)(p + 0x84) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        *(s16 *)(p + 0x84) = *(u16 *)(p + 0x84) + 1;
        e = *(u8 **)(*(u8 **)(r + 0x60) - 0x14);
        *(s32 *)(*(u8 **)(r + 0x60) + 0x1C) |= 0x10000000;
        if (*(s16 *)(p + 0x84) >= 0x24)
        {
            e[0xC] += 2;
            e[0xD] += 2;
            e[0xE] -= 3;
        }
        else
        {
            e[0xC] -= 2;
            e[0xD] -= 2;
            e[0xE] += 3;
        }
        if (*(s16 *)(p + 0x84) >= 0x47)
        {
            e = *(u8 **)(*(u8 **)(r + 0x60) - 0x14);
            *(s32 *)(*(u8 **)(r + 0x60) + 0x1C) &= 0xEFFFFFFF;
            e[0xE] = 0x80;
            e[0xD] = 0x80;
            e[0xC] = 0x80;
            func_s17_80024098_3(*(u8 **)(r + 0x60), p[0x9], r);
            *(s16 *)(p + 0x84) = 0xD;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 7:
        f = *(u16 *)(p + 0x84);
        *(s16 *)(p + 0x84) = f + 1;
        if ((s16)f >= 0xF)
        {
            ((s16 *)p)[0x42] = f;
            if (D_80026664 == 0)
            {
                D_8008346C = 0;
                *(u16 *)(p - 0x2) |= 0x8000;
                D_800814A0 |= 0x8000;
            }
            else
            {
                D_80026664 = 0;
            }
        }
        break;
    }
}
