/* PARK: func_s60_80024D84, csrc/ovl_dng_s60.c, agent-h278, then agent-h363,
   then agent-h310, then agent-h327, then agent-h332 (2026-11-27).

   TARGET 281 words.  THE BODY BELOW BUILDS 281 words / 2 ALIGNED DIFFERENCES,
   BOTH REGISTER-ONLY, 0 opcode and 0 position.  Measured in the REAL UNIT
   (ovlverify: target 281, candidate 281, 2 differing) and on a one-function
   probe, which agree.  It was 11 rows when agent-h310 handed it over.
   agent-h332 re-measured the baseline in the real unit (15 names, 15 rows,
   exactly one non-zero) and did not improve on it.

   ========================================================================
   agent-h332: THE CELL IS ANSWERED FROM flow.c.  A FREE *USE* OF c1 DOES
   NOT EXIST, AND THE BODY THAT PROVES IT IS 282 WORDS WITH THE TARGET'S
   ALLOCATION AND THE TARGET'S `addu'.
   ========================================================================

   agent-h327 left one cell: "an extra reference which is a USE rather than a
   SET ... I did not try a use whose own consuming insn blocks the
   substitution."  That use is a STORE -- a MIPS store's source operand must
   be a register, so combine cannot fold c1's defining expression into it and
   the `addu' is never re-simplified.  Written on the CLEAN single-set body:

       c1 = (r * 23 >> 16 & 0xFF) * 0x10101;
       sp->unk_38 = c1;
       sp->unk_38 = *(s16 *)(p + 0x8C) << 16;

   measures 282 words / 4 rows -- 0 REGISTER-ONLY, 0 immediate, 1 opcode,
   3 position -- and words 114..117 are BYTE-IDENTICAL to the target:

       114  sll  a0, v1, 8      115  addu a0, a0, v1
       116  sll  a0, a0, 8      117  addu s5, a0, v1

   So one USE satisfies every requirement at once: c1 reaches 10 flow
   references, the allocation is EXACTLY the target's four registers, c1 is
   set ONCE so no intermediate sits in $s5, no pseudo survives to
   global_alloc, and the final `addu' is NOT turned into `or'.  The entire
   residue is the one surviving `sw s5, 0x38($s1)' and its relocation wake.
   THE PARK IS ONE WORD, NOT ONE REGISTER.

   WHY THAT WORD CANNOT BE REMOVED, read out of flow.c and not inferred.
   Two independent rules close the whole family:

   (1) FLOW DOES NOT COUNT A REFERENCE IN AN INSN IT DELETES.
       `propagate_block' does
           if (final && insn_is_dead) { PUT_CODE (insn, NOTE); ... goto flushed; }
       and `flushed' is PAST both `mark_set_regs' and `mark_used_regs'; the
       counters themselves (`reg_n_refs[regno] += loop_depth',
       `reg_n_sets[regno]++') live in `mark_set_1' under `if (insn)', which is
       true only on the FINAL pass.  So every "free because it is dead" idea
       -- a dead store, a dead register set -- buys NOTHING.
       MEASURED on both sides: `c2 = c1;' immediately before the existing
       `c2 = c3;' is 281 words / 11 rows, BYTE-IDENTICAL to the clean body;
       and with the overwriting store made adjacent the dead store appears as
       `(note 324 ... NOTE_INSN_DELETED)' in the `.flow' dump of a probe.
       RETRACTED, pre-emptively, because it is the obvious next idea: "a dead
       store buys a free reference".  It is wrong in both directions at once.

   (2) A STORE SURVIVES FLOW EXACTLY WHEN A MEMORY REFERENCE SEPARATES IT
       FROM ITS OVERWRITER -- AND THEN IT IS EMITTED.
       `insn_dead_p' deletes a store only when `rtx_equal_p (dest,
       last_mem_set)', and `mark_used_regs' `case MEM:' clears
       `last_mem_set' on ANY memory reference that is not a constant-pool
       address.  That clear is a CYGNUS LOCAL (the source comment reads
       "CYGNUS LOCAL dje/8176").  So the two horns are exhaustive:
         no memory reference between the two stores -> deleted -> uncounted;
         a memory reference between them            -> kept    -> one word.
       In the 282-word body above it is the `lh' of `*(s16 *)(p + 0x8C)' that
       keeps the store alive, which is precisely why the reference is counted.

   TOGETHER WITH agent-h327's COMBINE ARGUMENT, THE FLOOR IS NOW A
   DISJUNCTION WITH NOTHING LEFT IN IT:

       extra SET of c1            -> c1 holds an intermediate between its two
                                     sets, so its callee-saved register takes
                                     one scratch write and its reader: 2
                                     REGISTER rows (priced at three split
                                     points, 7 / 3 / 2)
       extra USE, ALU             -> combine removes it only by substituting
                                     c1's defining insn, and the `* 0x10101'
                                     chain's last add has provably disjoint
                                     operands: 1 OPCODE row (`or' for `addu')
       extra USE, STORE           -> counted if and only if emitted (above):
                                     +1 WORD

   WHAT WOULD HAVE TO BE TRUE FOR THAT FLOOR TO BE WRONG -- ONE ROUTE, NAMED,
   AND IT IS NOT CLOSED.  An insn deleted AFTER flow by something other than
   combine.  Of the passes that run after flow, the only one that can delete a
   USE of c1 at no cost is `jump_optimize's CROSS-JUMPING, which runs after
   reload and merges two identical blocks: flow counts the references in BOTH
   copies and one copy then disappears.  That needs a two-armed gate in the
   region AFTER c1 is set, and this body has none -- the residue is 0 opcode
   and 0 position rows, so the control flow is already exactly the target's,
   and the two cross-joined arms this body does have (`case 1' / `case 2',
   kept separate on purpose) are both above the divide and mention no colour.
   A cross-joined duplicate leaves NO TRACE in the output, so the listing
   cannot rule one out.  SO: the floor claim is wrong iff the author's source
   carries a conditional in the colour region whose arms jump2 cross-joins.
   MARKED AS AN ASSUMPTION: that cross-jumping is the only such deleter is an
   argument from toplev.c's pass list.  I did NOT read jump.c's cross-jumping
   code and I did NOT read `reload_cse_regs'.

   WHAT agent-h332's SWEEP HELD CONSTANT: the entire body except the pre-loop
   c1 assignment and ONE added statement beside it.  I varied only (a) the
   single-set versus split spelling of the pre-loop c1, (b) one added store of
   c1 before `sp->unk_38 = ...', (c) the same store made adjacent to its
   overwriter through a `t1' precompute, and (d) one added dead set `c2 = c1;'.
   I did NOT vary the number of colour locals, the loop, the switch, any call
   arity, or anything after the loop.  agent-h327's standing open question --
   whether the author used a different NUMBER of colour variables -- is STILL
   UNTESTED by anyone.

   agent-h332's ROWS, all off the CLEAN single-set body (281 / 11) unless
   stated, measured on a one-function probe whose baseline reproduced the
   unit (281 / 2 for the parked body, same two rows):

   | spelling                                                 | words | rows |
   |----------------------------------------------------------|-------|------|
   | single-set c1 + `sp->unk_38 = c1;' before the 0x38 store |  282  |   4  |
   |    0 register, 0 immediate, 1 opcode, 3 position.  THE ALLOCATION AND
   |    THE `addu' ARE BOTH THE TARGET'S; the residue is the surviving `sw'
   | the same with the 0x38 value precomputed into `t1' so
   |   the two stores are ADJACENT                             |  282  |  17  |
   |    13 register + 1 immediate + 3 position.  The dead store IS deleted by
   |    flow (NOTE_INSN_DELETED in `.flow'), so the reference is NOT counted,
   |    and `t1's second live range breaks the allocation instead
   | `c2 = c1;' immediately before the existing `c2 = c3;'     |  281  |  11  |
   |    BYTE-IDENTICAL to the clean body.  A dead REGISTER set is free in
   |    words and buys no reference either -- same flow.c rule

   ========================================================================
   agent-h327: THE REFERENCE REQUIREMENT IS MET.  THE ALLOCATION RESIDUE IS
   GONE -- ALL FOUR ALLOCNOS NOW GET THE TARGET'S REGISTERS.  WHAT IS LEFT
   IS ONE INSTRUCTION AND IT IS A `combine' FAULT, NOT AN ALLOCATION ONE.
   ========================================================================

   agent-h310 stated the remaining task as: "find a reference to `c1' that
   SURVIVES cse1, is COUNTED by flow, and leaves NO PSEUDO ALIVE AT
   global_alloc."  THAT REFERENCE EXISTS AND IT IS NOT A NEW PSEUDO AT ALL:
   it is an extra SET OF `c1' ITSELF.  Split the pre-loop assignment in two
   and `c1' is referenced three times where it was referenced once, with no
   fourth variable, no extra allocno and no extra word.

       c1 = ((r * 23 >> 16 & 0xFF) * 0x101) << 8;
       c1 = c1 + (r * 23 >> 16 & 0xFF);

   `.lreg' then reads `Register 85 used 11 times across 114 insns', `.greg'
   prints `;; 22 regs to allocate: ... 86 85 84 87' -- THE TARGET'S ORDER,
   same allocno count as the clean body -- and the dispositions are
   `84 in 22  85 in 21  86 in 20  87 in 23', i.e. i $s6, c1 $s5, c2 $s4,
   c3 $s7, EXACTLY the target's four.  Every one of the eleven old rows is
   gone, the frame stays -0x38, and no callee-saved register is added.

   SO THE WINDOW TABLE IS NOW CONFIRMED FROM BOTH SIDES: 11 refs at length
   114 is 3 * 11 / 114 = 2894, inside (2408, 3157), and it lands.

   THE TWO REMAINING ROWS, AND THEY ARE A PROPERTY OF THE SPLIT, NOT A
   MYSTERY:

       116  sll s5,a0,0x8        target  sll  $a0, $a0, 8
       117  addu s5,s5,v1        target  addu $s5, $a0, $v1

   Between its two sets `c1' holds an INTERMEDIATE, so one scratch write
   lands in $s5 and its reader reads $s5.  That is unavoidable for an extra
   SET: whichever insn of the chain you split at, c1's register displaces one
   scratch register for exactly one insn, which is two rows (the write and
   the read).  Measured at three split points -- after the `subu' 7 rows,
   after the inner `addu' 3 rows predicted and the LAST `addu' 2 rows -- so
   splitting at the final add is the optimum of that family and 2 IS ITS
   FLOOR.

   A 281 / 1 BODY ALSO EXISTS AND ITS ONE ROW IS AN OPCODE, WHICH IS WHY IT
   IS NOT THE PARKED BODY.  Replace the two lines above with

       c1 = (r * 23 >> 16 & 0xFF) * 0x10101;
       c1 = c1 << 6 >> 6;

   -- an identity, because nonzero_bits of `(X & 0xFF) * 0x10101' is
   0x01FFFFFF so num_sign_bit_copies is 7 and simplify_shift_const cancels
   `(ashiftrt (ashift X 6) 6)'.  combine deletes it, the body is 281 words,
   `c1' is 11 refs / 164 insns, the allocation is again the target's, and the
   WHOLE residue is one word:

       117  or s5,a0,v1          target  addu $s5, $a0, $v1

   WHY, AND THIS IS THE NEW BLOCKER THE NEXT AGENT NEEDS.  combine.c:3787 in
   scratch/gcc-src/cdk-gcc-b18 says it outright: "If we are adding two things
   that have no bits in common, convert the addition into an IOR", guarded
   only on `(nonzero_bits (XEXP (x, 0)) & nonzero_bits (XEXP (x, 1))) == 0'.
   The last insn of a `* 0x10101' chain adds `((x << 8) + x) << 8' (bits
   0x01FFFF00) to `x' (bits 0xFF) and those are ALWAYS disjoint, for every
   grouping of the expansion.  In the clean body combine never looks at that
   insn, so the `addu' survives.  ANY device that makes combine re-simplify
   c1's DEFINING insn -- a mask on the register, a shift identity, a
   `+ K' / `- K' pair -- converts it to `or'.  Three such devices were
   measured and ALL THREE produce the `or'.

       So the two routes are exhaustive and each costs exactly one thing:
       an extra SET that combine KEEPS  -> 2 register rows (c1 holds an
                                           intermediate)
       an extra SET that combine FOLDS  -> 1 opcode row (plus becomes ior)

   WHAT WOULD CLOSE IT, STATED AS AN ASSUMPTION: an extra reference to `c1'
   that is a USE rather than a SET, free in words, creating no pseudo.  I did
   not find one and I do not know that one exists.  Every candidate I could
   construct fails for a reason now recorded:

     - a plain copy is propagated (agent-h310's row, re-confirmed below);
     - any idempotent expression (`c1 | c1', `c1 & -1', `c1 * 1', `c1 - c1',
       `c1 + 0', `c1 ? c1 : c1') is folded by fold-const BEFORE cse1, so flow
       never sees it;
     - a non-idempotent redundant expression needs combine to remove it, and
       combine removes it only by substituting c1's defining insn, which is
       the `or' above.
     That triple is why I believe the USE route may not exist at all, but it
     is an argument, not a proof: I did not read fold-const's full PLUS/AND
     arms, and I did not try a use consumed by an insn whose own definition
     blocks the substitution.

   RETRACTED by agent-h327, with its replacement: "a mask on the REGISTER
   (`c1 &= 0x1FFFFFF;') cannot be folded by combine, because
   set_nonzero_bits_and_sign_copies only records reg_nonzero_bits for a
   pseudo with reg_n_sets == 1 and c1 is set twice."  THE PREMISE IS RIGHT AND
   THE CONCLUSION IS WRONG.  Written as its OWN STATEMENT immediately after
   the set, `c1 = c1 & 0x1FFFFFF;' IS folded -- combine substitutes the
   DEFINING EXPRESSION into the mask insn and `simplify_and_const_int' then
   works on the expression, exactly the case the park already knew folds.  It
   measures 281 words (free), 22 allocnos, 11 refs.  It fails for two OTHER
   reasons: the `or' above, and `c1' reads 11 refs / 164 insns with 11 calls
   crossed, which drops its priority below c3 (281 / 16).  Why the printed
   length goes 113 -> 164 when word 117 is still word 117 is NOT ESTABLISHED;
   I did not read `.shorten' or update_equiv_regs.  So the lever to record is
   "a redundant operation ON THE REGISTER, IN ITS OWN STATEMENT, buys a flow
   reference for free in words" -- and its two side-effects.

   THE MEASUREMENT TRAP ON "+1 REFERENCE", worth more than the park's own
   arithmetic: `c1 = r * 23 >> 16 & 0xFF; c1 = c1 * 0x10101;' is the obvious
   split and it costs +4 REFERENCES, not +2, because synth_mult expands
   `* 0x10101' into THREE uses of its operand.  Measured: 13 refs / 117
   insns, PRI 3 * 13 / 117 = 3333 above c2's 3157, `.greg' prints
   `85 86 84 87' -- c1 FIRST -- and the body is 281 / 15.
   That is the overshoot the park predicted at 12 refs, now witnessed.  COUNT
   THE OPERAND USES OF THE EXPANSION, not the statements.

   RETRACTED-AS-ONE-DIRECTIONAL: agent-h310's vC proof ("the emitted slot
   order follows the order of the two SETS") is correct but it does NOT give
   you the converse as a lever.  Splitting c2 so ITS chain starts first while
   c1's SET stays first --

       k = (0x1C - i) * r >> 16 & 0xFF;
       c1 = ((0x16 - i) * r >> 16 & 0xFF) * 0x10101;
       c2 = k * 0x10101;

   -- is BYTE-IDENTICAL to the parked body: 281 / 11, `.lreg' still 9/113,
   `.greg' still 86 84 85 87, and `k' costs no allocno.  cse folds `k' back,
   so c1's set does not move and its live length does not change.  The
   asymmetry is the point: moving c1's SET later shortens c1's range (vA/vC,
   113 -> 107) and moving c2's CHAIN earlier does nothing.

   AND THE `t1 = c1' POSITION IS INERT, which closes the last statement-order
   idea on c1's live length.  Moving `t1 = c1;' one statement UP in the loop
   (above `sp->unk_68 = ...') is BYTE-IDENTICAL -- 281 / 11, `.lreg' still
   9/113.  The copy is propagated, so c1's last use in the loop is the call's
   $a0 argument setup wherever the copy is written, and sched decides where
   that lands.  Within one block c1's live length is `block insns - dead gap'
   and the dead gap is sched's, not the source's.

   agent-h327's ROWS.  All measured from the 281 / 11 body agent-h310 parked,
   on a one-function probe whose baseline reproduced the unit exactly
   (281 / 11, same eleven rows); the two KEPT rows were then re-measured in
   the real unit and agree.

   | spelling                                                 | words | rows |
   |----------------------------------------------------------|-------|------|
   | THE BODY BELOW: pre-loop set split at the final add (vR7)|  281  |   2  |
   |    .lreg 11/114; .greg 86 85 84 87; 22 allocnos; frame -0x38
   |    dispositions 84 in 22, 85 in 21, 86 in 20, 87 in 23 -- ALL FOUR RIGHT
   | `c1 = c1 << 6 >> 6;' after the set (vR9)                 |  281  |   1  |
   |    .lreg 11/164; same .greg order; 22 allocnos; the one row is
   |    `or' where the target has `addu' (combine.c:3787)
   | `c1 = c1 & 0x1FFFFFF;' after the set (vR3)                |  281  |  16  |
   |    15 register + 1 opcode; .lreg 11/164 with 11 calls crossed;
   |    22 allocnos.  Folds, free in words, but the length drops c1 below c3
   | `c1 = r * 23; c1 = (c1 >> 16 & 0xFF) * 0x10101;' (vR2)    |  281  |   7  |
   |    .lreg 11/115; .greg 86 85 84 87 -- ALLOCATION ALREADY RIGHT; the 7
   |    rows are words 111..117, the whole chain rotating because c1 holds 23r
   | `c1 = r * 23 >> 16 & 0xFF; c1 = c1 * 0x10101;' (vR1)      |  281  |  15  |
   |    .lreg 13/117 -- the multiply expansion is THREE uses, so +4 refs;
   |    .greg 85 86 84 87, c1 overshoots c2
   | `c1 = EXPR + 1; c1 = c1 - 1;' (vR10)                      |  281  |  11  |
   |    10 register + 1 opcode.  Gains no reference AND still produces the
   |    `or' -- the worst of both
   | c2's in-loop chain split so it starts first, c1's set
   |   still first (vS1)                                       |  281  |  11  |
   |    BYTE-IDENTICAL to the parked body; .lreg 9/113 unchanged
   | `t1 = c1;' moved one statement up in the loop (vT1)       |  281  |  11  |
   |    BYTE-IDENTICAL; .lreg 9/113 unchanged

   WHAT agent-h327's SWEEP HELD CONSTANT -- and it is narrower than the
   earlier sweeps, so read this before concluding anything is closed.  Every
   variant kept: the switch and all five arms, the divisor 29, the six
   pre-loop vertex assignments and their order, `c1' before `c3', the three
   `sp->unk_38/48/58' stores, the inline 24r colour at the opening call,
   `c2 = c3' after that call, the three `sp->unk_60/64/68' stores, ALL TWELVE
   in-loop store statements and their order, the in-loop `c3 = c2' / `t1 = c1'
   pair, the in-loop c1-then-c2 set order, the subscript form of the ten loop
   reads, the six post-loop stores, the final call and `return 0'.  I varied
   ONLY (a) the split point of the PRE-LOOP c1 assignment, (b) one redundant
   operation on `c1' immediately after that assignment, (c) the position of
   the in-loop `t1 = c1', and (d) splitting c2's in-loop chain.  I did NOT
   vary: the loop's shape, `i', the number of colour locals, the call arities,
   or anything after the loop.  In particular NOTHING here tests whether the
   author used a different NUMBER of colour variables, which is the one
   structural question still open.

   ========================================================================
   agent-h310's SECTIONS FOLLOW.  Its arithmetic is confirmed; its "the
   remaining task is ONE LINE" is now answered, and the line costs one row.
   ========================================================================

   READ THIS BEFORE THE 11-ROW BODY.  Computing c2 BEFORE c1 inside the
   loop -- i.e. swapping the two colour statements to

       c3 = c2;
       t1 = c1;
       c2 = ((0x1C - i) * r >> 16 & 0xFF) * 0x10101;
       c1 = ((0x16 - i) * r >> 16 & 0xFF) * 0x10101;
       func_s60_80024A30(t1, c1, c3, c2);

   measures 281 words / 4 ALIGNED DIFFERENCES and GIVES EVERY VARIABLE THE
   TARGET'S REGISTER.  `.lreg' then reads

       c1  reg 85   9 refs / 107 insns   (was 113)   -> 2523
       c2  reg 86   8 refs /  82 insns   (was  76)   -> 2926
       i   reg 84  11 refs / 137 insns   unchanged   -> 2408
       c3  reg 87   7 refs /  62 insns   unchanged   -> 2258

   and `.greg' prints `;; 22 regs to allocate: ... 86 85 84 87' -- the
   target's order, c2, c1, i, c3.  All eleven of the old rows are gone: c1 is
   $s5, c2 is $s4, i is $s6, exactly as the target has them.

   SO THE PARK'S WHOLE WINDOW TABLE IS CONFIRMED BY MEASUREMENT, not just
   computed: c1 at 9 refs and length 107 sits inside the predicted 86..112
   window and the order flips exactly as predicted.  The 19-parts-in-10000 gap
   is real and the arithmetic is the right arithmetic.

   WHY IT IS STILL PARKED, and this is the new fact: the four remaining rows
   are the two colour chains sitting in each other's EMITTED SLOTS --

       206  li v1,28   (target  addiu $v1, $zero, 0x16)
       210  li v1,22   (target  addiu $v1, $zero, 0x1C)
       228  addu s4    (target  addu $s5, $v0, $v1)
       234  addu s5    (target  addu $s4, $v0, $v1)

   -- and the slot order and c1's live length ARE THE SAME LEVER.  THE EMITTED
   SLOT ORDER FOLLOWS THE ORDER OF THE TWO SETS, NOT THE ORDER OF THE CHAINS'
   FIRST INSNS.  Proof (vC): split c1 so its chain STARTS first and only its
   final `* 0x10101' lands after c2 --

       k = (0x16 - i) * r >> 16 & 0xFF;
       c2 = ((0x1C - i) * r >> 16 & 0xFF) * 0x10101;
       c1 = k * 0x10101;

   -- and it measures 281 / 4 with THE SAME FOUR ROWS, byte-identical to the
   swap.  `li 0x16' is first in RTL and still lands in the second slot.
   (agent-h327: the converse is NOT a lever -- see vS1 above.)

   CONSEQUENCE, AND IT NARROWS THE PARK TO ONE LINE: c1's live length is NOT
   REACHABLE FROM STATEMENT ORDER AT ALL.  Its set cannot move later without
   flipping the emitted slot order (measured twice above), nothing else in the
   loop can move above it (every `sp->unk_*' store is already above the colour
   block), its last use is pinned at the call's argument setup (agent-h278
   measured `t1 = c1' and `c3 = c2' in either order as byte-identical), and
   the pre-loop set is pinned by the shared multiply chain (agent-h363).  So
   the ONLY remaining route is the +1 or +2 REFERENCE on c1 -- 9 -> 10 or 11,
   length unchanged at 113 -- that is free in words and leaves no pseudo alive
   at `global_alloc'.  The blocker list below stands unchanged.

   AND THE "i length 137 -> 139..146" COLUMN OF THE WINDOW TABLE IS CLOSED.
   Writing `i = 0;' as a statement three statements earlier (before
   `sp->unk_60 = sp->unk_50;', loop written `for (; i < 0x17; i++)') is
   BYTE-IDENTICAL: 281 / 11, the same eleven rows, and `.lreg' still prints
   `Register 84 used 11 times across 137 insns'.  loop.c puts the `(set i 0)'
   in the preheader wherever the source puts it, so i's live length is exactly
   as immovable as c1's.  Any use of i BEFORE the loop would lengthen it but
   also add a reference, which moves i's priority the WRONG WAY (12 refs at
   143 insns is 2727, above c1 rather than below).

   WHY THE 4-ROW BODY IS NOT THE PARKED BODY, stated loudly because the
   ranking will disagree: the two immediate rows are a CERTAIN fault -- the
   target demonstrably computes the 0x16 chain in the first slot -- whereas
   the 11-row body's source order is certainly the target's and only its
   allocation is wrong.  A future agent should start from the 11-row body
   below and spend its effort on the one reference, using the swap only as the
   proof that the arithmetic and the window are right.
   (agent-h327: this reasoning is why the 2-row body is parked rather than the
   1-row one -- the 1-row body's fault is an opcode and so is CERTAIN, and the
   2-row body's two rows are register-only.)

   THE MECHANISM BEHIND THE `$s7' COST, for the reference hunt: `reg_n_refs'
   AND `reg_basic_block' are computed by flow (flow.c:2128, `reg_n_refs[regno]
   += loop_depth'), which runs BEFORE combine.  That is why a reference
   combine later deletes still COUNTS -- and it is also why its temp still
   gets an allocno, since global.c builds allocnos from `reg_n_refs != 0'.
   The two facts are the same fact, so "free in words" and "no allocno" are
   genuinely separate requirements and the park's three placements of
   `c1 | (c1 & 0xFE000000)' all satisfy the first and fail the second.
   (agent-h327: an extra SET OF c1 ITSELF satisfies BOTH, because there is no
   temp -- that is the whole advance above.)

   agent-h310's ROWS, all off the 281 / 11 body below:

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | in-loop c2 computed BEFORE c1 (vA)                      |  281  |   4  |
   |    2 immediate + 2 register; .lreg 9/107 and 8/82; .greg 86 85 84 87;
   |    c1 $s5, c2 $s4, i $s6 -- THE TARGET'S ASSIGNMENT
   | c1 split, `k = (0x16 - i) * r >> 16 & 0xFF' then
   |   `c2 = ...;' then `c1 = k * 0x10101;' (vC)             |  281  |   4  |
   |    BYTE-IDENTICAL to vA -- the emitted slot follows the SET
   | `i = 0;' hoisted out of the for-init, three statements
   |   earlier, `for (; i < 0x17; i++)' (vB)                 |  281  |  11  |
   |    BYTE-IDENTICAL to the body below; `.lreg' 11/137 unchanged

   WHAT agent-h310's SWEEP HELD CONSTANT: the six pre-loop vertex
   assignments, the switch, the divisor, the `sp' typedef, the subscript form
   of the ten loop reads, and `t1'.  I varied ONLY the in-loop order of the
   c1/c2 assignments, the split of c1's `* 0x10101' tail, and the placement
   of `i = 0'.  The unit gate was 15 names / 15 rows with exactly one non-zero
   row (this body).

   ========================================================================
   agent-h363's SECTIONS FOLLOW -- the arithmetic, now confirmed.
   ========================================================================

   VERDICT: ALLOC, and it is ONE PAIR OF REGISTERS.  Every opcode, immediate
   and displacement matches and nothing is moved.  The loop counter `i' and
   the top-vertex colour `c1' hold each other's callee-saved register: the
   target has i in $s6 and c1 in $s5, the 11-row body has i in $s5 and c1 in
   $s6.  The 11 rows are words 105, 117, 141, 207, 211, 214, 216, 228, 235,
   250 and 253 -- every site either variable is named at.

   RETRACTED by agent-h363: "the arithmetic that would say how big a nudge is
   needed is not available from any dump this body produces".  IT IS
   AVAILABLE, IT IS `.lreg''s OWN TWO NUMBERS, AND IT REPRODUCES THE DUMPED
   ORDER EXACTLY.  global.c's allocno_compare priority is
   floor_log2 (n_refs) * n_refs / live_length, and `.lreg''s header line gives
   both terms ("Register N used R times across L insns").  For this body:

       c2  reg 86   8 refs / 76 insns   floor_log2 8 = 3   ->  3157
       i   reg 84  11 refs / 137 insns  floor_log2 11 = 3  ->  2408
       c1  reg 85   9 refs / 113 insns  floor_log2 9 = 3   ->  2389
       c3  reg 87   7 refs / 62 insns   floor_log2 7 = 2   ->  2258

   and `.greg' prints `;; 22 regs to allocate: ... 86 84 85 87' -- c2, i, c1,
   c3, which is that list in descending priority, EXACTLY.  The target needs
   86 85 84 87.  (agent-h310 re-ran this on a one-function probe and got the
   same four lines and the same `.greg' line.  agent-h327 reproduced all four
   lines and the same `.greg' line a third time.)

   WHY THE FIRST PARK CONCLUDED OTHERWISE: it reported "c3 scores highest of
   the four and is allocated LAST" and took that as proof the numbers were the
   wrong ones.  c3 scores LOWEST (2258) and is allocated last, which is
   agreement.  Drop the floor_log2 factor and you get exactly the inverted
   ranking the park reported -- 7/62 = .1129 > 8/76 = .1053 > 11/137 = .0803 >
   9/113 = .0796.  THE floor_log2 FACTOR IS THE WHOLE DIFFERENCE between a
   dump that disagrees with you and a dump that tells you the answer.

   THE WINDOWS.  Anything that puts c1 strictly above i and strictly below c2
   closes this park:

       c1 refs 9 -> 10, length unchanged   3*10/113 = 2654   IN WINDOW
       c1 refs 9 -> 11                     3*11/113 = 2920   IN WINDOW
       c1 refs 9 -> 12                     3*12/113 = 3185   OVERSHOOTS c2
       c1 length 113 -> 112 or below       27/112   = 2410   IN WINDOW
         (the whole window is length 86..112 at 9 refs -- CONFIRMED at 107)
       i length 137 -> 139..146            33/139   = 2374   IN WINDOW
         (CLOSED by agent-h310: unreachable, see above)
       i refs 11 -> 10                     3*10/137 = 2189   FALLS BELOW c3
   (agent-h327: the "refs 9 -> 11" row is the one that lands, at length 114 or
   115, and it is reached by splitting c1's own set.  "refs 9 -> 13" was also
   measured and overshoots, as the 12-ref row predicts.)

   THAT c1 NEEDS ONE MORE REFERENCE IS MEASURED, NOT INFERRED.  Spelling the
   final `func_s60_80024770(c1, c2, c3)' argument as `c1 | (c1 & 0xFE000000)'
   takes c1 to 10 refs / 115 insns in `.lreg' and `.greg' then prints
   `;; 23 regs to allocate: ... 86 85 84 87' -- THE TARGET'S ORDER.  Why that
   bump is not the answer: it is free in WORDS (281) but its two pseudos are
   still live at global_alloc -- 23 allocnos where the clean body has 22 --
   $s7 is saved, the frame goes from -0x38 to -0x40, and the body measures 24
   to 38 rows.  Same for the bump inside the loop (281 / 24) and at the
   opening call (281 / 24).

   SO THE REMAINING TASK IS EXACTLY THIS: find a reference to `c1' that
   SURVIVES cse1, is COUNTED by flow, and leaves NO PSEUDO ALIVE AT
   global_alloc.  What blocks the obvious candidates:

     - a mask on the REGISTER (`c1 &= 0x1FFFFFF;') cannot be folded by
       combine, because `set_nonzero_bits_and_sign_copies' only records
       `reg_nonzero_bits' for a pseudo with `reg_n_sets == 1' and c1 is set
       twice (once before the loop, once inside it).  A mask on the DEFINING
       EXPRESSION does fold -- nonzero_bits of `(X & 0xFF) * 0x10101' is
       0x01FFFFFF, since combine.c's MULT arm adds the two widths 8 + 17 --
       but it adds no reference to the REGISTER, which is what is counted.
       (RETRACTED IN PART by agent-h327: as its OWN STATEMENT after the set it
       DOES fold and DOES add the reference.  See the top of this header.)
     - a plain copy (`t1 = c1;' outside the loop) is propagated away by cse1
       before flow ever counts it.
     - a `do { } while (0)' round the c1 assignment doubles the set's weight
       to the right number and loses far more to sched.c's loop_notes
       barrier: 281 / 46.  agent-h278's `do { t1 = c1; } while (0)' inside
       the loop is the same failure at 282 / 58.
     - a reference inside the loop is worth 2, not 1 (flow.c:2122 weights by
       loop_depth), and 11 refs is still in the window, so an in-loop bump is
       allowed -- it just has to be free.

   RETRACTED, WITH ITS REPLACEMENT PROOF: "shortening c1's live range" by
   STATEMENT ORDER.  Moving BOTH the `c1 = ...' and `c3 = ...' assignments
   below the three `sp->unk_38/48/58' stores is BYTE-IDENTICAL -- 281 / 11,
   the same 11 rows, `.lreg' still 11/137, 9/113, 8/76, 7/62 and `.greg'
   still 86 84 85 87.  REG_LIVE_LENGTH is measured on the POST-cse RTL, where
   the position of `(set c1 ...)' is fixed by the shared multiply chain and
   not by the source statement order.  AND c1 MUST BE ASSIGNED BEFORE c3:
   swap them and the body measures 281 / 24, because the target computes 24r
   as `sll 1 / addu / sll 3' and then 23r as `subu 24r - r' (target words
   108..111), and reversing the two assignments breaks that CSE chain.  The
   three colour constants 23, 24 and 29 share one multiply chain seeded by
   24r.  (agent-h310's in-loop swap is NOT a counter-example: the two in-loop
   chains, `(0x16 - i) * r' and `(0x1C - i) * r', share nothing -- the target
   emits two independent `li' / `subu' pairs at 206/207 and 210/211 -- which
   is exactly why the in-loop order is a real lever where the pre-loop one is
   not.)

   WHAT THE FUNCTION IS (agent-h278, unchanged).  It builds a 23-segment
   translucent ribbon in the PSX scratchpad: `sp' is the UnkDngS60PolySP at
   the constant 0x1F800000 that the unit's landed func_s60_80024770
   (POLY_GT3) and func_s60_80024A30 (POLY_GT4) read their six vertices out
   of.  A brightness ramp `r' is picked from the actor's state at +0x4,
   divided by 29, and scaled by 23 / 24 / 29 to greyscale the opening
   triangle; the loop walks 23 pairs of angles out of the actor record with
   two-byte stride, projects them through func_800644B8 and func_80064584
   (sin / cos), and emits one GT4 per step with the previous and current
   greyscales as its four vertex colours.  The closing block re-publishes the
   last ring and emits one more GT3.  1 member, 281 words (dngfam.py) -- no
   replication value.  OWNS NO JUMP TABLE: the dispatch on *(s16 *)(p + 0x4)
   is a balanced compare tree over {0,1,2,3}, under cc1psx's five-case
   threshold.  relcand: ok, 0 data symbols, 13 calls.  declcheck s60 --src:
   clean.
   (agent-h327: the `* 0x10101' is the greyscale replication of one byte into
   R, G and B, which is why the parked body's two-statement spelling --
   `(v * 0x101) << 8' then `+ v' -- is at least PLAUSIBLE as macro residue
   rather than a pure device.  I am not claiming it is the author's.)

   THE MAGIC DIVISOR IS 29, computed numerically, not by hand.  The listing
   has lui 0x8D3D / ori 0xCB09 / mult / mfhi / addu / sra 4 / subu(sra 31),
   gcc's add-variant signed divide; brute-forcing the quotient function
   against x / d over ten probe values gives d = 29 uniquely.

   THE DONOR is the landed func_s28_80024A64 (csrc/ovl_dng_s28.c, 348 words,
   3 params, s32 return), found by GREPPING THE LISTING'S OWN SHAPE: the
   constant 0x1F800048 appears in exactly THREE listings in the corpus and
   two are landed bodies in ovl_dng_s28.  Its
   `UnkDngS28PolySP *sp = (UnkDngS28PolySP *)0x1F800000;' idiom, its
   `(f(angle) >> 4) * radius << 8' vertex form and its `sp->unk_A = sp->unk_B'
   ring-shuffle are this body's verbatim.  AND THE UNUSED TYPEDEF IN THIS
   UNIT NAMED THE SHAPE FIRST: `UnkDngS60PolySP' sits in the declaration
   block with no user among the 13 landed bodies that have it in scope.

   MEASUREMENT TABLE.  agent-h278's rows are MID-FIGHT (the body never
   reached 0, so each prices its spelling AND the live exchange together);
   agent-h363's, agent-h310's and agent-h327's rows are all off the 281 / 11
   body agent-h310 parked.

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | the 11-row body as agent-h310 parked it                 |  281  |  11  |
   | THE SIX LOOP READS AS SUBSCRIPTS OFF p, p + i * 2 + K    |  281  |  11  |
   |   ... a walked cursor, q = p; ... ; q += 2;              |  281  |  22  |
   | case 1 and case 2 as TWO SEPARATE ARMS, same body        |  281  |  11  |
   |   ... written case 1: case 2: sharing one arm            |  282  |  66  |
   |   ... the same, measured before the cursor fix           |  281  | 123  |
   | the OLD c1 saved to a temp, c1 and c2 assigned direct    |  281  |  11  |
   |   ... new values in t1/t2 then c1 = t1; c2 = t2;         |  282  |  22  |
   | c2 = c3 AFTER the opening func_s60_80024770 call         |  281  |  11  |
   |   ... before it                                          |  281  |  37  |
   | default arm as r = r & 0xFFFF                            |  281  |  11  |
   | --- agent-h363, all re-priced on the 281 / 11 body ---   |       |      |
   | c1 and c3 assignments moved below the three sp stores    |  281  |  11  | BYTE-IDENTICAL, .lreg unchanged
   | c3 assigned before c1 (both before the sp stores)        |  281  |  24  | breaks the 24r -> 23r multiply chain
   | c3, sp stores, then c1                                   |  281  |  24  | same cause
   | `c1 | (c1 & 0xFE000000)' at the final call               |  281  |  24  | ORDER BECOMES 86 85 84 87 (correct); 23 allocnos, $s7 saved, frame -0x40
   | `t1 = c1 | (c1 & 0xFE000000);' inside the loop           |  281  |  24  | same
   | `c1 | (c1 & 0xFE000000)' at the opening call             |  281  |  24  | same
   | do { c1 = (r * 23 >> 16 & 0xFF) * 0x10101; } while (0)   |  281  |  46  | loop_notes barrier
   | --- agent-h310 ---                                       |       |      |
   | in-loop c2 computed BEFORE c1                            |  281  |   4  | ALLOCATION SOLVED; .lreg 9/107, 8/82; .greg 86 85 84 87
   | c1's `* 0x10101' tail split below c2's chain             |  281  |   4  | BYTE-IDENTICAL to the swap
   | `i = 0;' hoisted out of the for-init                     |  281  |  11  | BYTE-IDENTICAL; .lreg 11/137 unchanged
   | --- agent-h327 ---                                       |       |      |
   | PRE-LOOP SET SPLIT AT THE FINAL ADD -- THE BODY BELOW     |  281  |   2  | .lreg 11/114; .greg 86 85 84 87; 22 allocnos; ALL FOUR REGISTERS RIGHT
   | `c1 = c1 << 6 >> 6;' after the set                        |  281  |   1  | .lreg 11/164; one OPCODE row, `or' for `addu' (combine.c:3787)
   | `c1 = c1 & 0x1FFFFFF;' after the set                      |  281  |  16  | folds and is free in words; length 164 drops c1 below c3
   | `c1 = r * 23; c1 = (c1 >> 16 & 0xFF) * 0x10101;'          |  281  |   7  | .lreg 11/115; allocation ALREADY right; 7 rows are the chain rotating
   | `c1 = r * 23 >> 16 & 0xFF; c1 = c1 * 0x10101;'            |  281  |  15  | .lreg 13/117 -- the multiply is THREE operand uses, +4 refs, overshoot
   | `c1 = EXPR + 1; c1 = c1 - 1;'                             |  281  |  11  | no reference gained AND the `or' appears anyway
   | c2's in-loop chain split so it starts first               |  281  |  11  | BYTE-IDENTICAL; the converse of vC is INERT
   | `t1 = c1;' one statement earlier in the loop              |  281  |  11  | BYTE-IDENTICAL; the copy is propagated, its position is inert

   WHY THE CURSOR FOLDS, read off the compiler and off a landed comment
   (agent-h278, unchanged and still correct).  With `q = p; ... q += 2;' the
   ten address uses of q are all DEST_ADDR givs on one biv; loop.c's
   combine_givs merges all ten onto giv_array[0], which is the LAST giv in
   the loop because record_giv PREPENDS (`v->next_iv = bl->giv; bl->giv = v'),
   so the base becomes q + 0x84 -- the offset of the last read.  The
   accumulated lifetime and benefit then clear the
   `v->lifetime * threshold * benefit < insn_count' test and `biv 84 was
   eliminated' is printed verbatim in the -da .loop dump of a single-function
   probe.  The displacements come out -0x30, -0x6C, -0x3C, -0x78, 0xC and 0.
   The landed func_800D6C18 in csrc/ovl_dungeon_800D50FC.c already prices this
   exact mechanism in its own header, and its cure -- writing the reads as
   subscripts off p -- carried here for 11 rows.

   WHAT IS STILL NOT ESTABLISHED, marked as such.  (a) Whether the target's
   source differs from this body at all: every window above could also be
   reached by a spelling that changes c1's reference count naturally, and no
   agent has found one, so "this body plus one free reference" is a HYPOTHESIS
   about the author, not a fact.  (b) agent-h363's "whether `.lreg''s refs and
   length are still the numbers global_alloc sees" is now ANSWERED YES for
   this body on four more witnesses (the swap, the split, and agent-h327's
   vR2 and vR7 each predicted their own `.greg' order from `.lreg''s four
   lines), but it remains evidence rather than a reading of global.c's
   recompute.  (c) agent-h327: why `c1 = c1 & 0x1FFFFFF;' takes the printed
   live length from 113 to 164 with 11 calls crossed, when word 117 is still
   emitted at word 117 -- `.shorten' and update_equiv_regs were NOT read.
   (d) agent-h327: whether an extra reference to c1 that is a USE and not a
   SET exists at all.  The three-way argument above says probably not, and it
   is an argument.

   DECLARATIONS
   s32 func_800644B8(s32);
   s32 func_80064584(s32);
   s32 func_s60_80024770(s32 a, s32 b, s32 c);
   s32 func_s60_80024A30(s32 a, s32 b, s32 c, s32 d);
   typedef struct UnkDngS60PolySP
   {
       u8 *unk_00;
       s32 unk_04;
       s32 unk_08;
       s32 unk_0C;
       s16 unk_10;
       s16 unk_12;
       s16 unk_14;
       u8 pad_16[0x2];
       s16 unk_18;
       s16 unk_1A;
       s16 unk_1C;
       u8 pad_1E[0x2];
       s16 unk_20;
       s16 unk_22;
       s16 unk_24;
       u8 pad_26[0x2];
       s16 unk_28;
       s16 unk_2A;
       s16 unk_2C;
       u8 pad_2E[0x2];
       s32 unk_30;
       s32 unk_34;
       s32 unk_38;
       u8 pad_3C[0x4];
       s32 unk_40;
       s32 unk_44;
       s32 unk_48;
       u8 pad_4C[0x4];
       s32 unk_50;
       s32 unk_54;
       s32 unk_58;
       u8 pad_5C[0x4];
       s32 unk_60;
       s32 unk_64;
       s32 unk_68;
       u8 pad_6C[0x4];
       u16 unk_70;
       u16 unk_72;
       u16 unk_74;
       u16 unk_76;
       u16 unk_78;
       u16 unk_7A;
       u16 unk_7C;
       u16 unk_7E;
   } UnkDngS60PolySP;
   END DECLARATIONS
*/
s32 func_s60_80024D84(u8 *p, UnkVec *b, u8 *s)
{
    UnkDngS60PolySP *sp = (UnkDngS60PolySP *)0x1F800000;
    s32 i;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 t1;
    s32 r;

    r = 0;
    switch (*(s16 *)(p + 0x4))
    {
    case 0:
        r = *(s16 *)(p + 0x6) * 0x140000;
        break;
    case 1:
        r = 0xA00000;
        break;
    case 2:
        r = 0xA00000;
        break;
    case 3:
        r = (0xA0 - *(s16 *)(p + 0x6) * 20) << 16;
        break;
    default:
        r = r & 0xFFFF;
        break;
    }
    r = r / 29;
    sp->unk_30 =
        (func_800644B8(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    sp->unk_40 =
        (func_800644B8(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_50 =
        (func_800644B8(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    sp->unk_34 =
        (func_80064584(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    sp->unk_44 =
        (func_80064584(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_54 =
        (func_80064584(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    c1 = ((r * 23 >> 16 & 0xFF) * 0x101) << 8;
    c1 = c1 + (r * 23 >> 16 & 0xFF);
    c3 = (r * 29 >> 16 & 0xFF) * 0x10101;
    sp->unk_38 = *(s16 *)(p + 0x8C) << 16;
    sp->unk_48 = *(s16 *)(p + 0x8E) << 16;
    sp->unk_58 = *(s16 *)(p + 0x82) << 16;
    func_s60_80024770((r * 24 >> 16 & 0xFF) * 0x10101, c1, c3);
    c2 = c3;
    sp->unk_60 = sp->unk_50;
    sp->unk_64 = sp->unk_54;
    sp->unk_68 = sp->unk_58;
    for (i = 0; i < 0x17; i++)
    {
        sp->unk_30 = sp->unk_40;
        sp->unk_40 = (func_800644B8(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0x18) << 8;
        sp->unk_50 = sp->unk_60;
        sp->unk_60 = (func_800644B8(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0xC) << 8;
        sp->unk_34 = sp->unk_44;
        sp->unk_44 = (func_80064584(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0x18) << 8;
        sp->unk_54 = sp->unk_64;
        sp->unk_64 = (func_80064584(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0xC) << 8;
        sp->unk_38 = sp->unk_48;
        sp->unk_48 = *(s16 *)(p + i * 2 + 0x90) << 16;
        sp->unk_58 = sp->unk_68;
        sp->unk_68 = *(s16 *)(p + i * 2 + 0x84) << 16;
        c3 = c2;
        t1 = c1;
        c1 = ((0x16 - i) * r >> 16 & 0xFF) * 0x10101;
        c2 = ((0x1C - i) * r >> 16 & 0xFF) * 0x10101;
        func_s60_80024A30(t1, c1, c3, c2);
    }
    sp->unk_30 = sp->unk_40;
    sp->unk_40 = sp->unk_60;
    sp->unk_34 = sp->unk_44;
    sp->unk_44 = sp->unk_64;
    sp->unk_38 = sp->unk_48;
    sp->unk_48 = sp->unk_68;
    func_s60_80024770(c1, c2, c3);
    return 0;
}
