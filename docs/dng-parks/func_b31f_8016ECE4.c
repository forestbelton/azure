/* PARK: func_b31f_8016ECE4 (ovl_dng_b31f) -- 117 words against a 118-word
   target / 3 ALIGNED DIFFERENCES.  Agent h173 (8 rows), agent h362 batch 35
   (3 rows), agent h319 2026-11-27 (still 3 rows; the REQUIREMENT is now
   derived cycle by cycle and two of this park's own conclusions are
   retracted).  One-member family.  OWNS NO JUMP TABLE.

   WHAT IT DOES: func_b31f_8016EB14's 0x12 helper node again (read THAT
   function's landed comment in csrc/ovl_dng_b31f.c first -- this is the same
   spawner with a probability gate and a zeroed +0x4C..+0x60 block), gated on
   `(D_80013611 & 3) == 1' and a coin flip.  It installs
   func_b31f_8016E528 as the driver, parks the actor's +0x20 record at the
   new payload's +0x24, copies the mover with +0xA pulled 0x80 back, zeroes
   +0x4C..+0x60, stores the octant at +0x18, 0x1000 scale halves, the slot's
   +0x6 at six times the octant table's second column, 0x4D at the record's
   +0xAA, the /64 pair at +0x48/+0x49, the grey triple at 0x80, D_800777F4 at
   the slot's +0x8 with 0x80 raised in its flags, and 3/6/0/0 over
   +0x44..+0x47.

   THE RESIDUE IS ONE SCHEDULING DECISION AND IT IS THE MISSING WORD.  Rows
   0..2 and 4..117 all match.  The target reads the gate byte at stream
   position 11, after all six prologue saves, with a `nop' in its load-delay
   slot at 12; the candidate reads it at position 3 where the saves then fill
   that slot, so the `nop' never appears and the body is one word short.
   The three rows are the candidate's `lbu' at 3, and the target's `lbu' and
   `nop' at 11 and 12.  Every register and every lui now matches.

   ==== WHAT h362 MOVED, 2026-11-26: 8 ROWS -> 3, TWO CHANGES, BOTH BANKED

   1. THE FOUR ZERO STORES ARE NOT ASCENDING.  The target's order is
      0x50, 0x4C, 0x54, 0x60 -- the first PAIR is transposed.  Worth 2 rows
      from the parked body, measured on the standalone onefunc copy and
      re-measured in the unit.  THIS RETRACTS the ascending half of the old
      fact 3: it was carried from func_b31f_8016EB14 and was never measured
      HERE.  The proof standing behind the rest of fact 3 (the `w' pointer
      local before func_8004491C) is untouched and still kept.

   2. THE GATE MASK GOES IN AN `s32 t' BETWEEN `src' AND `q'.  Position is
      the whole lever and the curve is not monotone:

      | where `t = D_80013611 & 3;' sits          | words | aligned |
      |-------------------------------------------|-------|---------|
      | inline in the `if' (the old parked form)  |  117  |    6    |
      | in `t', BEFORE `src' and `q'              |  117  |    5    |
      | in `t', BETWEEN `src' and `q'  -- KEPT    |  117  |  **3**  |
      | in `t', AFTER `q'                         |  117  |    6    |

      (all four rows measured with change 1 already in place).  The old
      park table had this cell at 7 rows and declined to bank it because the
      word count did not move.  It is worth 3 rows once the zero stores are
      right, which is the batch-34 "price PAIRS" rule paying off: neither
      change reaches 3 alone.  h319 re-confirmed the 117/3 baseline on a
      fresh splice and on a fresh standalone onefunc copy.

   3. FACT 2 IS RE-PRICED AND THE VERDICT IS NOW THE OTHER WAY ROUND, BUT
      THE SYMBOL IS STILL RIGHT AND THE REASON IS NEW.  With both changes
      above, `g = (u8 *)0x80010000; t = g[0x3611] & 3;' ALSO measures
      117 / 3, and at this site the two spellings emit BYTE-IDENTICAL words
      -- `3C028001' then `90423611' either way, because %hi(0x80013611) is
      0x8001 and %lo is 0x3611.  So the bytes cannot decide it.  THE
      SEPARATION DECIDES IT: with a constant base gcc folds the address into
      ONE rtl insn, `(set (reg:QI) (mem (const_int 0x80013611)))', which gas
      expands to an inseparable `lui'/`lbu' PAIR -- the sched2 dump of that
      cell has 15 insns for 16 words.  The target's `lui' and `lbu' are NINE
      WORDS APART, so the target must be the `(high)'/`(lo_sum)' SYMBOL.  A
      constant-base body can never reach 0 here however well it scores.
      Keep `extern u8 D_80013611'.

   4. THE PROTOTYPE WARNING IS DISCHARGED, NOT IGNORED.  parksplice warns
      that one call site above the body reaches this function through an
      implicit declaration and that the splice adds a real prototype.  The
      unit gate ran ovlverify over all 132 defined bodies of the spliced
      copy and over the same 131 in committed csrc/: 0 differing everywhere
      outside this body and an EMPTY changed-row set.  So the prototype costs
      that caller nothing.  RE-RUN BY h319 2026-11-27, same result (132
      names, 132 rows, target named in the spliced set, only the target
      nonzero).

   ==== h319, 2026-11-27.  THE T LABELS ARE SETTLED FOR THIS BODY, THE
   "CLOCK 5 EMPTY" ARITHMETIC IS RETRACTED, AND THE TARGET'S SCHEDULE IS NOW
   DERIVED CYCLE BY CYCLE.  IT IS A TWO-BLOCK SCHEDULE, NOT A STALL.

   READ THIS BEFORE THE OLDER MECHANISM SECTION BELOW.  Everything here is
   off the sched2 dump of the body as parked plus the standalone `-S' of it,
   so the pick order is measured, not reasoned.

   THE T MAPPING, SETTLED (the brief says to settle it per body and not to
   trust a T label from another park).  Block 0 prints `total time = 16' and
   sixteen insns; pick at T-k is emitted at POSITION 16-k.  Verified against
   the standalone compile word for word:

     T-16 265 subu $sp     -> 0      T-8  271 sw $s3   -> 8
     T-15   8 lui $v1 704  -> 1      T-7  273 sw $s2   -> 9
     T-14  15 lui $v0 3611 -> 2      T-6  275 sw $s1   -> 10
     T-13  18 lbu GATE     -> 3      T-5  277 sw $s0   -> 11
     T-12  11 lw $a0 704   -> 4      T-4   20 andi     -> 12
     T-11  30 li $v1,1     -> 5      T-3   27 addu $s3 -> 13
     T-10 267 sw $ra       -> 6      T-2   13 lw $s2   -> 14
     T-9  269 sw $s4       -> 7      T-1   31 bne      -> 15

   (dbr then lifts 27 into the branch's slot, which is why the assembly reads
   andi / lw $s2 / bne / addu $s3 in BOTH bodies and the tail aligns.)

   RETRACTED: "putting the `lbu' at emission position 11 means clock 6, with
   the saves at 7..12 and CLOCK 5 EMPTY."  Position 11 is clock 5, and the
   target's saves move with the load -- they sit at positions 5..10, not
   6..11.  The old sentence held the saves still while moving the load, which
   double-counts one cycle.  The CONCLUSION that a hole is needed survives,
   but only in the single-block model, and for the reason below.

   THE DEPENDENCE STRUCTURE, off the dump (`sched.py --insn'):

   * all six saves are LOG_LINKS of insn 13, `lw $s2, 0x8($a0)' -- a load
     through a REGISTER may-alias the stack, so each `sw' must precede it.
     That is why the saves are not ready until T-3 and why they end up
     bunched late;
   * insn 11, `lw $a0, %lo(D_b31f_80174704)($v1)', is held by a REG_DEP_ANTI
     from insn 30, `li $v1, 1' -- 11 reads $v1 and 30 writes it.  THIS IS THE
     ONLY THING IN THE BLOCK THAT PINS `lw $a0' EARLY, and it matters below;
   * the gate `lbu' (18) has one predecessor, its own `lui', so priority 1 --
     the same group as the six saves and as `li $v1,1'.  Its consumer `andi'
     (20) is priority 2 and is picked at T-4, so the load's latency of 2 makes
     it UNAVAILABLE until T-6.  The dump shows exactly that: `launching 18
     before 277 ... at T-6'.

   WHY THE CANDIDATE PUTS IT AT POSITION 3: at T-6..T-11 a store was
   scheduled in the cycle before, so `actual_hazard' queues the load every
   time (`blocking insn 18 for 1 cycles', six times).  It is picked at T-13.
   RETRACT the park's "the generated blockage function is the one thing left
   to read", AND RETRACT ITS STATEMENT OF THE RULE.  agent-h320 settled this
   from `sched.c:1190-1310' on 2026-11-27 (docs/matching-levers.md, "A LOAD IS
   QUEUED ONE CLOCK AFTER *ANY* MEMORY INSN"): `blockage_range' takes the
   CANDIDATE, `max_blockage' cancels, and the whole thing reduces to the GAP
   -- a load is queued exactly when it sits one clock after any memory insn,
   load or store alike, and a store is never queued because its own ready
   delay is 1.  So this park's "queued behind a STORE, never behind a LOAD"
   is the right measurement with the wrong cause, and nothing in genattrtab
   needs reading.  It is also not the obstacle: in the two-block model below
   the load is picked at T-1 of a fresh block, where no memory insn has been
   scheduled on the unit at all, so there is no gap to be queued by.

   PROVED: THE TARGET IS UNREACHABLE WITH THESE 16 INSNS IN ONE BASIC BLOCK,
   AND THE PROOF IS ABOUT `li $v1, 1', NOT ABOUT THE LOAD.  In a single block
   the target's order forces the pick sequence
   31, 13, 27, 20, STALL, 18, 277..267, 30, 11, 15, 8, 265.
   So insn 30 (`li $v1, 1') must be picked AFTER all six saves -- it is
   emitted at position 4, before them -- and the cycle T-5 must produce no
   insn.  `schedule_block' (sched.c:3789/3812) stalls only when the ready
   list is empty or `schedule_select' queued all of it, and `actual_hazard'
   never queues a unit-less insn: `li $v1,1' scores 0 on potential_hazard
   (the dump proves it -- at T-5 the list is `30 277 275 ...' and the store
   wins by "greater potential hazard", which can only happen if 30's hazard
   is smaller).  So insn 30 must be UNREADY at T-5, i.e. it must have an
   unscheduled successor, and its last successor must be the save picked at
   T-12.  A save can only depend on `li $v1,1' through $v1, and the six saves
   read $ra/$s4..$s0 and $sp.  No register and no memory dependence can
   constrain a constant materialisation to precede a stack store.  THIS IS A
   PROOF, not a conclusion: the single-block door is shut.

   AND THE TWO-BLOCK MODEL REPRODUCES ALL SEVENTEEN TARGET WORDS WITH NO
   STALL AND NO SEVENTEENTH INSN.  Put a CODE_LABEL between the gate `lbu'
   and its `andi'.  Then block 0 is {265, 8, 15, 11, 30, six saves, 18},
   twelve insns, and block 1 is {20, 27, 13, 31}.  Derived from the same
   three rules (priority group, then potential_hazard, then INSN_LUID with
   the higher LUID picked first):

     block 0, T-1 : 18 has no in-block successor -- its `andi' is in block 1
                    -- so it is ready at once, and it is the only LOAD in a
                    ready list of six stores and two ALU insns.  Hazard 2
                    beats 1: PICKED FIRST, EMITTED LAST -> position 11.
     T-2..T-7     : the six saves (hazard 1 beats 0), highest LUID first, so
                    277 275 273 271 269 267 -> positions 10..5.
     T-8          : 30 `li $v1,1' -- highest LUID of {30, 15, 265}
                    -> position 4.
     T-9          : 11 `lw $a0' becomes ready only now, because its only
                    in-block successor is 30.  Load, hazard 2 -> position 3.
     T-10, T-11   : 15 then 8 (LUID order) -> positions 2 and 1.
     T-12         : 265 `subu $sp' -> position 0.
     block 1      : 31 is the tail; 13 (load) at T-2, 27 at T-3, 20 at T-4,
                    emitted andi / addu $s3 / lw $s2 / bne, and dbr lifts
                    27 into the slot -> positions 13, 14, 15, 16.

   MARK THIS AS A DERIVATION, NOT A MEASUREMENT.  The pick order of the
   CANDIDATE above is off the dump; the twelve-insn block 0 has never been
   compiled, because no spelling produces it.  Its two load-beats-store steps
   assume `potential_hazard' ranks load over store in that cycle, and
   agent-h318 showed on 2026-11-27 (docs/matching-levers.md, "`potential_hazard'
   IS NOT A PER-UNIT CONSTANT") that the same two insns can reverse on the
   same cycle because the verdict depends on the unit's reservation state.
   The steps that are NOT at risk are the ones that decide the shape: 18's
   readiness at T-1 (it has no in-block successor), 11's being held to T-9 by
   its anti-dependence on 30, and the LUID ordering of the saves -- and those
   alone put the load last in block 0 and `lw $a0' at position 3.

   The `lbu' at 11 then abuts the `andi' at the head of block 1, so the
   load-delay `nop' appears at 12.  That is the 118th word, and every one of
   the other seventeen positions matches the listing.

   SO THE PARK'S QUESTION IS NOW TWO REQUIREMENTS, NOT A CONTRADICTION:

     (a) a surviving CODE_LABEL between the gate load and its mask, and
     (b) the comparison's `1' materialised BEFORE that label, so that the
         $v1 anti-dependence still pins `lw $a0' to position 3.

   (b) is the hard half, and it is the whole remaining search: `li $v1,1' is
   force_reg'd by `emit_cmp_insn' at the comparison, which is after the mask
   in every spelling tried.  WITHOUT (b) the label alone is not enough and
   the failure is measurable, not hypothetical: with 30 in block 1, insn 11
   has no in-block successor, becomes ready at T-1 as a second LOAD, and is
   picked at T-2 -- `lw $a0' lands next to the `lbu' near the end of block 0
   instead of at position 3.

   AND THIS RETIRES THE WHOLE BARRIER FAMILY, WITH A MEASURED REASON.  A
   zero-word barrier INSN (`do { } while (0)', any `__asm__ __volatile__')
   cannot substitute for a label, because a barrier is an insn and the load
   then DEPENDS on it: `schedule_insn' releases a predecessor `insn_cost'
   cycles after the barrier, which is 2 for the load and 1 for a store, so
   every store becomes ready a cycle earlier, wins the cycle, and the load is
   queued behind it again -- exactly the candidate's failure.  A CODE_LABEL
   adds no insn, so the load has NO in-block successor and is ready at T-1.
   Measured, h319: `__asm__ __volatile__("" :: "r"(1))' between load and mask
   gives 119 / 14 with the `lbu' still at position 4 and the saves still
   after it; and the park's own `do { } while (0)' cell was re-dumped and its
   block 0 still holds all sixteen insns -- the barrier never split the block.

   RETRACTED, AND THIS ONE COST h362 AND h173 THE DIAGNOSIS: "a zero-word
   barrier between the load and its mask DOES buy the `nop' -- both reach 118
   WORDS, the right length, which confirms the missing word is the load-delay
   nop and nothing else."  IT CONFIRMS NOTHING.  h319 compiled the
   `do { } while (0)' cell and read its assembly: that cell's 118th word is
   the BRANCH's delay-slot `nop'.  The barrier reorders block 0 so that
   `addu $s3, $a0, 0x20' is no longer the insn before the `bne', gcc drops
   its `.set noreorder' block, and the assembler fills the branch slot --
   while the gate load is still nowhere near its `andi' and still has no
   load-delay nop.  The right LENGTH from the wrong WORD is the plausible-
   wrong-number shape; do not read a length agreement as a located word.
   (The target's own `bne' slot IS filled, with `addiu $s3, $a0, 0x20' at
   8016ED24, which is how to tell the two 118s apart.)

   STANDING AND UNCHANGED: the saves cannot be made absent at T-5 by aliasing
   alone -- `memrefs_conflict_p' reduces a LO_SUM to its SYMBOL_REF in its
   first ten lines and the `x == stack_pointer_rtx' arm then returns 0
   because `CONSTANT_P (y)', so a symbol-addressed MEM never conflicts with
   an `$sp'-relative store (re-read from sched.c, confirmed).  And
   `true_dependence's two MEM_IN_STRUCT_P escapes both require
   `GET_MODE (x) != QImode', so they are dead for a byte load.  Also
   confirmed by measurement: `*(volatile u8 *)&D_80013611' changes nothing at
   all, because `true_dependence' needs MEM_VOLATILE_P on BOTH references and
   the stack stores are not volatile -- it measures 117 / 3, byte-identical
   to the body below, and its sched2 dump is identical insn for insn.  (The
   old table's 117/5 for that cell does not reproduce on a clean splice.)

   NOT ESTABLISHED by h319: no source spelling has been found that leaves a
   CODE_LABEL between the gate load and its mask -- a bare `goto' to the next
   statement is deleted with its label by jump.c, and `do { } while (0)' and
   every `asm' form leave block 0 whole (dumped, not assumed).  And (b) above
   has no candidate at all.  The two doors nobody has opened are therefore:
   a source shape that merges control flow at the mask, and a shape in which
   the comparison constant is live before that merge.

   MEASURED AND REJECTED (h362's 27 cells, aligndiff, standalone onefunc copy
   with the baseline re-confirmed first, then re-measured in the unit; h319's
   four marked):

   | spelling (on top of changes 1 and 2 unless noted)      | words | aligned |
   |--------------------------------------------------------|-------|---------|
   | the body below                                         |  117  |    3    |
   | gate byte through `g = (u8 *)0x80010000'                |  117  |    3    |
   |   -- WRONG SHAPE, see fact 3; do not use                |       |         |
   | `u8 t' holding the unmasked byte, mask in the `if'       |  117  |    4    |
   | `s32 t' holding the unmasked byte, mask in the `if'      |  117  |    4    |
   | `t' before `src'/`q'                                     |  117  |    5    |
   | `t' after `q'                                            |  117  |    6    |
   | the mask split off as `t &= 3;'                          |  117  |    8    |
   | the mask split and moved after `q'                       |  117  |    8    |
   | `unused' declared first among the locals                 |  117  |    5    |
   | `u8 unused[8]' for `s32 unused[2]'                       |  117  |    5    |
   | `s32 unused[3]'                                          |  117  |   21    |
   | `s32 unused[1]'                                          |  117  |   19    |
   | `s32 unused1; s32 unused2;' (two scalars)                |  117  |   21    |
   | `s32 unused[2] = {0, 0}' (the sched2 prologue lever)     |  121  |   17    |
   | `s32 unused[2] = {0}'                                    |  121  |   17    |
   | `u8 *gp = &D_80013611; t = *gp & 3;'                      |  117  |    5    |
   | `t = *(volatile u8 *)&D_80013611 & 3;'  -- h319: 117/3    |  117  |    3    |
   | `q' before `src'                                         |  117  |    5    |
   | the two tests nested instead of `&&'                      |  117  |    5    |
   | `__asm__ __volatile__("nop")' between load and mask       |  119  |   14    |
   | `__asm__("nop")' between load and mask                    |  119  |   14    |
   | `__asm__ __volatile__("nop" ::: "memory")' between them   |  120  |   15    |
   | `__asm__ __volatile__("")' between load and mask          |  118  |   15    |
   | `do { } while (0)' between load and mask (h319 re-ran)     |  118  |   15    |
   | `__asm__ __volatile__("" :: "r"(1))' between them (h319)   |  119  |   14    |
   | `__asm__ __volatile__("nop")' before the `if'              |  119  |   16    |

   `s32 unused[2]' is load-bearing to within one element in each direction:
   [1] and [3] are 19 and 21 rows.  Do not touch it.

   ==== h334, 2026-11-27.  THE PARK'S T TABLE AND INSN IDENTITIES ARE
   CONFIRMED; THE SINGLE-BLOCK PROOF IS GENERALISED; REQUIREMENT (b) IS
   RETIRED AS IMPOSSIBLE RATHER THAN UNFOUND; AND A SECOND, FULLY MEASURED
   SINGLE-BLOCK AXIS IS OPENED AND THEN CLOSED BY A sched1 COUPLING.

   METHOD BUG FIRST, BECAUSE IT CAN INVALIDATE ANY DUMP CLAIM IN THIS PARK.
   `sched.py'/`dump.sh' key the dump directory on the source BASENAME, and
   every cell of this body is called `ovl_dng_b31f.c', so two cells measured
   in sequence SHARE ONE DUMP DIRECTORY and `--keep' then reads the other
   cell's dumps.  I read a cell's `out.s' that way and briefly concluded
   `-da' changes codegen; it does not -- `with_da.s' and `without_da.s' from
   the same input are byte-identical (`diff' clean).  Any dump figure must
   name the cell it came from and use its own AZURE_SCRATCH.

   THE PARK'S OWN T TABLE IS RIGHT, re-read from a dump collected in a
   private scratch directory for the body below.  Identities, straight off
   `sched.py --insn': 8 = `lui $v1, %hi(D_b31f_80174704)', 15 = `lui $v0,
   %hi(D_80013611)', 18 = the gate `lbu $v0 ($v0)', 11 = `lw $a0 ($v1)',
   20 = `andi', 27 = `addiu $s3, $a0, 0x20' (`q'), 30 = `li $v1, 1',
   13 = `lw $s2, 0x8($a0)' (`src').  Printed priorities: 20, 27 and 13 are
   PRIORITY 2; 18, 30, 11, 8, 15, 265 and all six saves are PRIORITY 1.  So
   `schedule_select' picks {13, 27, 20} first, in that order, and the lbu is
   in the priority-1 group with the saves -- which is the whole fault.

   THE SINGLE-BLOCK IMPOSSIBILITY, PROVED WITHOUT REFERENCE TO THESE 16
   INSNS.  The 118th word is a load-delay `nop', so the `andi' must be the
   insn IMMEDIATELY AFTER the `lbu' in the emitted stream; emission is the
   reverse of the pick order, so the `andi' must be picked immediately
   BEFORE the `lbu'; `schedule_insn' releases the `lbu' `insn_cost' = 2
   cycles after the `andi''s clock, so there is EXACTLY ONE CLOCK between
   them that must produce no insn; and at that clock `li $v1, 1' is always
   ready -- its only in-block successor is the branch, which is picked first
   -- and scores 0 on `potential_hazard', so `schedule_block' can never
   stall there.  The six saves are ready too (they are released one cycle
   after `lw $s2', pick 2).  This is the park's own proof with the
   dependence on insn 30's register relations removed: it now rests only on
   the comparison constant being a ready, unit-less insn, which it is in
   every spelling.

   AND REQUIREMENT (b) IS IMPOSSIBLE, NOT MERELY UNFOUND.  The comparison's
   `1' is force_reg'd when the BRANCH is generated -- `emit_cmp_insn'
   canonicalises a constant to operand 1 and the MIPS branch expander forces
   it -- so insn 30 is created strictly AFTER the mask, and the chain order
   confirms it at both schedulers (8, 11, 13, 15, 18, 20, 27, 30, 31 into
   sched1; 265, saves, 8, 15, 18, 11, 20, 27, 30, 13, 31 into sched2).  No
   pass between RTL generation and sched2 moves an insn across a basic-block
   boundary.  Therefore a CODE_LABEL between the gate load and its mask
   ALWAYS leaves `li $v1, 1' in block 1, and (a) and (b) cannot hold
   together.  DERIVATION, not a measurement: with 30 in block 1 it is that
   block's first emitted insn, so it fills the load-delay slot itself and the
   `nop' never appears -- the label alone cannot even reach 118 words.
   THE ONE DOOR THIS LEAVES, and it is unpriced and unread: a pass that
   creates a label AND hoists both the load and the constant above it, i.e.
   loop.c's `move_movables' with the gate as a LOOP condition and the load
   and the constant hoisted into the preheader.  I did not read loop.c and I
   priced nothing on it; the obvious objection is that the `andi' is
   loop-invariant too and would be hoisted with them.

   THE SECOND AXIS, MEASURED: THE TARGET IS A SINGLE BLOCK IF AND ONLY IF
   TWO THINGS HOLD, AND sched1 MAKES THEM MUTUALLY EXCLUSIVE.
   (B) `andi' must be picked at T-3 rather than T-4, so that the lbu is
       released at T-5 while the T-4 insn is the non-memory `addiu $s3' and
       the gap rule does not queue it.  Within the priority-2 group the order
       is `rank_for_schedule's third key, INSN_LUID, higher first (the class
       key does not fire: every LOG_LINK of the branch has insn_cost 1 or 0,
       so all three score class 3).  So (B) == LUID(andi) > LUID(addiu $s3)
       at sched2 == `q' BEFORE `t' in the source.
   (C) `li $v1, 1' must take the TABLE high's register, so its anti-
       dependence pins `lw $a0' to position 3.  If it takes the GATE high's
       register instead it pins the LBU, which is measurably fatal.  The rule,
       from two dumps: $v0 is held by the gate value from the lbu through the
       andi to the bne, so the li always gets $v1; and $v1 goes to whichever
       `%hi' pseudo DIES LAST, i.e. whichever of {lbu, lw $a0} sched1 emits
       LAST.  So (C) == sched1 emits `lw $a0' after the lbu.
   THE COUPLING: in sched1 the lbu is released at clock(andi)+2 and `lw $a0'
   at clock(its last-picked consumer)+2, and its consumers are exactly
   `lw $s2' (always pick 2, promoted as a load) and `addiu $s3'.  Released
   earlier means picked earlier means emitted LATER.  So (B) -> andi picked
   before addiu $s3 -> lbu released first -> lbu emitted LAST -> gate high
   dies last -> li takes the gate's register -> NOT (C).  (B) implies not (C)
   through sched1, with no spelling in between.

   ALL SIX STATEMENT ORDERS MEASURED (aligndiff, standalone onefunc copy,
   baseline re-confirmed at 117/3 first; the park's existing rows for two of
   them reproduce):

   | order of the three head statements        | words | aligned | why |
   |-------------------------------------------|-------|---------|-----|
   | src, t, q   -- the body below             |  117  |    3    | (C) ok, (B) fails |
   | t, src, q   (park's "t before src/q")     |  117  |    5    | (C) ok, (B) fails |
   | t, q, src   (park's "q before src")       |  117  |    5    | (C) ok, (B) fails |
   | src, q, t   (park's "t after q")          |  117  |    6    | (C) FAILS |
   | q, t, src                                 |  117  |    6    | (B) ok, (C) FAILS |
   | q, src, t                                 |  117  |    6    | (C) FAILS |

   The three (C)-failing cells are recognisable without a dump: their first
   three rows are `R' rows on the two `lui's and the `lw $a0' with the two
   `%hi' registers EXCHANGED, and the lbu sits at position 4 rather than 3.
   The dump for `q, t, src' shows why -- insn 18's ref_count is 2 there
   instead of 1, because `li $v1, 1' now anti-depends on the LBU, which holds
   it unready until T-12.

   NOT ESTABLISHED by h334: the loop.c door above; and I have not found any
   source shape that decouples (B) from (C).  Moving `q' INSIDE the `if'
   body was derived (not measured) to give (B) and (C) together by removing
   the third priority-2 insn from the block -- and then fails anyway, because
   with 15 insns the lbu's pick index is 4 and the clock before it is filled
   by a save; it also contradicts the listing, which has `lw $s2' before the
   branch.

   DECLARATIONS
   extern u8 D_80013611;
   extern u8 *D_b31f_80174704;
   extern s16 D_b31f_80174708[][2];
   extern u8 D_80045340[];
   extern u32 D_800777F4[];
   void func_b31f_8016E528();
   END DECLARATIONS */
void func_b31f_8016ECE4(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;
    u8 *q;
    u8 *w;
    s32 t;
    s32 unused[2];

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    t = D_80013611 & 3;
    q = D_b31f_80174704 + 0x20;
    if (t == 1 && (rand() & 1) == 0)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            w = (u8 *)n + 0x20;
            *(s16 *)(w + 0x12) = 3;
            n->unk_10 = (u32)func_b31f_8016E528;
            func_8004491C(n, (u32)D_80045340);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 &= 0xFFF3;
            *(u8 **)(w + 0x24) = q;
            m = n->unk_08;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x80;
            *(s32 *)(w + 0x50) = 0;
            *(s32 *)(w + 0x4C) = 0;
            *(s32 *)(w + 0x54) = 0;
            *(s32 *)(w + 0x60) = 0;
            *(s16 *)(w + 0x18) = (*(u16 *)(q + 0x2A) >> 9) & 7;
            r = (UnkSlot *)n->unk_0C;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            *(s16 *)((u8 *)r + 0x6) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
            *(s16 *)(q + 0xAA) = 0x4D;
            *(s8 *)(w + 0x48) = *(s16 *)((u8 *)src + 0x2) / 64;
            *(s8 *)(w + 0x49) = *(s16 *)((u8 *)src + 0x6) / 64;
            ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
            r->unk_08 = (u32)D_800777F4;
            r->unk_14 |= 0x80;
            w[0x44] = 3;
            w[0x45] = 6;
            w[0x46] = 0;
            w[0x47] = 0;
        }
    }
}
