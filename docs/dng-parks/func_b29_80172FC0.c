/* PARKED at 492 target / 492 candidate words / 4 ALIGNED DIFFERENCES --
   2 REGISTER-ONLY + 2 POSITION, and the two pairs are ONE fault.
   agent-h363, then agent-h310 (2026-11-26), then agent-h327, then
   agent-h332 (2026-11-27), then agent-a306 (2026-11-30).

   Measured in the real unit (`ovlverify': target 492, candidate 492,
   7 differing -- positional inflation; `aligndiff': 4) and on a
   one-function probe, which agree.  `declcheck b29 --src': 0 warnings.

   ========================================================================
   agent-a306: THE BODY HAS BEEN REPLACED.  SAME 4 ROWS, DIFFERENT SHAPE,
   AND THE OLD SHAPE IS NOW PROVED DEAD WHILE THIS ONE IS NOT.
   ========================================================================

   THE OLD 4-ROW BODY CAN NEVER REACH 0 AND THAT IS NOW A PROOF, not a
   diagnosis.  Its case-6 block was

       n = *(UnkNode **)(p + 0xA0);
       v = n->unk_1E;
       ((s16 *)p)[0x56] = 0;  ((s32 *)p)[0x29] = 0;  ((s32 *)p)[0x24] = 0;
       D_800814A0 |= 0x8000;
       n->unk_1E = v | 0x8000;
       do { *(s32 *)(p + 0xA0) = 0; } while (0);

   -- 492 / 4, 0 register + 4 position.  With the n read ABOVE the clears the
   three clears carry a REG_DEP_ANTI on the `lhu' (agent-h332's Fault B proof:
   `true_dependence' has no escape for that pair).  An anti-dependence fixes
   the pair's order in EVERY later schedule, so the `lhu' is emitted before
   the clears in post-sched1 AND in sched2, and the target emits it AFTER
   them.  **No spelling of that shape can be byte-exact**, so its 4 rows are
   a floor, not a residue.  The body below is in the clears-first family,
   where no such proof exists.

   THE NEW BODY, AND WHAT EACH OF ITS THREE PIECES BUYS.

       dl = D_800814A0;                      <-- (1)
       n = *(UnkNode **)(p + 0xA0);
       ((s16 *)p)[0x56] = 0;
       ((s32 *)p)[0x29] = 0;
       ((s32 *)p)[0x24] = 0;
       v = n->unk_1E;                        <-- (2) clears ABOVE the read
       D_800814A0 = dl | 0x8000;
       w = v | 0x8000;                       <-- (3)
       w++;
       w--;
       n->unk_1E = w;
       do { *(s32 *)(p + 0xA0) = 0; } while (0);

   (1) THE D READ AS ITS OWN STATEMENT ABOVE `n = ...' (agent-h363's `w'
       local, un-retired).  It gives the `(set r (high SYM))' insn a LUID
       below the node-pointer copy's, so sched1 emits the `high' first and
       `fill_slots_from_thread' puts the `lui' in the `beqz' delay slot.
       That is Fault A, cured.  The whole `D_800814A0 |= 0x8000;' moved to
       the front instead is vC2, 494 words / 143 rows -- it must be the READ
       alone.
   (2) THE CLEARS ABOVE THE n READ.  Fault B, cured, at the cost of the
       birth order -- which is what (3) pays for.
   (3) THE n READ-MODIFY-WRITE THROUGH **TWO** PSEUDOS WITH DIFFERENT SET
       COUNTS, which is the new mechanism and the only reason this body
       exists.  `v' is set once (the `lhu' keeps adjust_priority's
       `birthing_insn_p' boost); `w' is set three times (the `ior' LOSES it).
       `w++; w--;' compiles to nothing -- combine cancels the two addiu --
       and leaves one `(use (reg w))' insn, which emits no word either.

   WHY (3) IS WORTH SIX ROWS -- READ OFF THE TWO TRACES, AND IT IS NOT A
   TIE-BREAK, IT IS A READY CYCLE.  A load's ready cycle is the cycle of its
   consumer plus 2, and sched1 runs BACKWARD, so the load with the LATER
   ready cycle gets the larger cycle and is emitted FIRST.

     * ior BOOSTED (`w = v | 0x8000;' alone, no pair): sched1's tail is
       `iorD'(T-5) `swD'(T-4) `iorN'(T-3) `shN'(T-2), because the boosted
       `iorN' beats `swD' at T-3 outright on priority.  So ready(lhu) = 5
       and ready(lw) = 7; the `lhu' takes T-6 (it is blocked at T-5 by the
       store at T-4) and the `lw' takes T-7, so the **`lw' is emitted
       FIRST**, births are (high, D, n), and local-alloc's three-quantity
       sort can never turn that into (D value, n value, high).  492 / 10,
       all ten rows register.
     * ior UNBOOSTED: at T-3 the unboosted `iorN' (priority 2) loses to
       `swD' on `potential_hazard' -- a store is on the `memory' unit and an
       ALU insn is on none -- so the tail becomes `iorN'(T-5) `iorD'(T-4)
       `swD'(T-3) `shN'(T-2).  The two iors have SWAPPED, so ready(lhu) = 7
       and ready(lw) = 6: the `lw' takes T-6, the `lhu' takes T-7, and
       **they never meet in one ready list at all**.  Births become
       (high, n, D), s1 and s2 both hold, and the emitted registers are
       `lui $a0' / `lw $v0' / `lhu $v1' -- THE TARGET'S THREE.

   (Written down once as "the two compete and the `lw' wins on LUID".  It is
   not: the trace has the `lw' scheduled at T-6 before the `lhu' is ready at
   all.  The whole lever is the ready cycle, which is why the ior's boost --
   two cycles away in the tail -- decides a load order.)

   MEASURED (one-function probe and the real unit agree):

   | case-6 block                                        | words | rows   |
   |-----------------------------------------------------|-------|--------|
   | THE BODY BELOW                                      |  492  |  4     |
   |   2 register + 2 position.  high $a0, D $v0, n $v1 -- ALL THREE RIGHT
   | the same with no `w++; w--;'  (ior boosted)          |  492  | 10     |
   |   10 register, 0 POSITION -- structurally complete, allocation only
   | the same with `n->unk_1E = v | 0x8000;' (no `w')     |  492  | 10     |
   |   byte-identical to the row above
   | the same with `dl |= 0x8000; D_800814A0 = dl;'       |  492  |  8     |
   | the same with a second local `dm' for the D ior      |  492  |  4     |
   |   BYTE-IDENTICAL to the body below -- combine folds `dm' away, so the
   |   D ior CANNOT be unboosted this way (three spellings tried)
   | `u32 v' + `v |= 0x8000;' (ONE pseudo, both unboosted)|  492  |  6     |
   |   3 register + 1 opcode + 2 position; births (n, high, D)

   ========================================================================
   THE FLOOR, AS AN INEQUALITY.  BLOCK 52 MUST CONTAIN ONE MORE INSN THAT
   EMITS NO WORD, AND I CAN SAY EXACTLY WHICH CYCLE IT HAS TO BE READY AT.
   ========================================================================

   The two position rows and the two register rows ARE ONE FAULT.  The whole
   emitted block is the target's except that post-sched1 comes out

       (use w)  c c c  high  copy  lhu  lw  iorN  iorD  swD  shN  A0st

   with `iorN' BEFORE `iorD'.  That one transposition costs both pairs: it
   makes sched2 emit `iorN' first (the two register rows at 404/405, which
   are the two `ori's with each other's register), and it makes `iorD' ready
   one cycle too early, so the `lw' is ready one cycle too early, takes a
   free cycle instead of competing with the three clears, and lands after
   them instead of above them (the two position rows at 399/403).

   Write cycle(x) for the cycle sched1 gives x.  sched1 runs BACKWARD, so a
   LARGER cycle is emitted EARLIER, and an insn takes the SMALLEST cycle
   >= its ready cycle at which it is neither blocked nor outranked.  Three
   requirements, each proved elsewhere in this header:

     R1  the clears precede the `lhu' in the source (Fault B), so they are
         above it in post-sched1 and sched2 keeps them there;
     R2  sched2 must emit `iorD' before `iorN'.  The two ALWAYS meet in one
         sched2 ready list: ready(iorN) = cycle(shN)+1,
         ready(iorD) = cycle(swD)+1, and the target emits swD before shN, so
         iorD arrives one cycle after iorN while iorN is still waiting.
         They tie on priority (2 and 2) and on class (an ALU insn's
         `insn_cost' is 1, so both are class 3 against `swD'), and INSN_LUID
         decides: the HIGHER LUID is picked, the picked insn takes the
         SMALLER cycle and is emitted LAST.  So sched2 emits iorD first IFF
         LUID(iorD) < LUID(iorN) IFF **post-sched1 emits iorD first** IFF
         cycle(iorD) > cycle(iorN);
     R3  births must be (high, n, D) -- the only birth order the
         three-quantity sort turns into (D, n, high), and the `high' is
         always born before the `lw' that uses it -- so cycle(lhu) >
         cycle(lw).

   A load's `result_ready_cost' on r3000 is 2 (config/mips/mips.md), so

       ready(lw) = cycle(iorD) + 2        ready(lhu) = cycle(iorN) + 2

   and R2 makes ready(lw) > ready(lhu): the `lhu' becomes ready FIRST and
   must still end at a LARGER cycle than the `lw'.  It has to LOSE every
   cycle in [ ready(lhu), cycle(iorD)+1 ].  Two things can make an insn lose,
   and both are ruled out at the LAST cycle of that range:

     * BLOCKED.  `schedule_select' queues an insn with an `actual_hazard' on
         its unit, and a memory insn at cycle k blocks the memory unit at
         k+1 -- visible in the trace: with the tail `iorD swD iorN shN' the
         `lhu' is blocked for exactly one cycle, immediately after `swD'.
         To lose cycle(iorD)+1 there would have to be a memory insn at
         cycle(iorD), and that cycle holds `iorD', an ALU insn.  **Blocking
         can never close the range, for ANY tail order.**
     * OUTRANKED.  At cycle(iorD)+1 the unscheduled insns are `high',
         `copy', the three clears, the `lw' and the `lhu', and the first six
         are all UNREADY: the `lw' only at cycle(iorD)+2, the `high' only at
         cycle(lw)+1, and the clears and the copy are the `lhu''s own
         predecessors, so they become ready only after IT is scheduled.  The
         ready list is `{lhu}'.

   SO ONE MORE WORD-FREE INSN HAS TO BE READY AT cycle(iorD)+1 AND OUTRANK
   THE `lhu'.  What can outrank it:

     * the `lhu' is boosted to 0x7f000001 (`birthing_insn_p': its dest is set
       once) and `schedule_select' walks the ready list in PRIORITY GROUPS,
       so no priority-1 or priority-2 insn beats it.  Only another BOOSTED
       insn can, and then `potential_hazard' decides -- the `lhu' is on the
       `memory' unit and beats everything that is not.  The only boosted
       memory insns are LOADS, and a third load costs a word.
     * an UNBOOSTED `lhu' (priority 1) loses to any priority-2 insn, and a
       word-free insn CAN be priority 2: `priority' counts the loads
       strictly upstream, so the `(use dl)' left behind by a cancelled
       `dl++; dl--;' placed AFTER `dl = D_800814A0;' is priority 2.
       **THAT COMBINATION IS THE ONE THING STILL OPEN**, and it needs `v' to
       carry two sets that SURVIVE COMBINE.  A cancelled pair does not give
       them: **combine DECREMENTS reg_n_sets when it deletes an insn**
       (combine.c:2368-2392), so `v++; v--;' leaves reg_n_sets[v] == 1 and
       all five placements measured BYTE-IDENTICAL to the body below.  This
       CORRECTS the brief's `reg_n_sets == 1' family, which says a second set
       that combine later deletes is free -- it is free for REG_BASIC_BLOCK,
       because `flow_analysis' runs once, but NOT for reg_n_sets.
       `u32 v' with `v |= 0x8000;' does give two surviving sets, but then one
       pseudo carries the load and the ior, so it unboosts BOTH -- that is
       the 6-row row in the table above.  A spelling that unboosts ONLY the
       load is what this park now needs.

   AND THE CLOSED FORM OF THAT, WHICH IS THE ONE SENTENCE TO CARRY AWAY.
   To outrank a BOOSTED `lhu' an insn must (i) be boosted itself, so its
   pattern is a SET of a REG set exactly once, and (ii) beat it on
   `potential_hazard', so it must be on the `memory' unit.  A SET of a REG
   on the memory unit is a LOAD, and a load costs a word -- and this body
   already has the target's 492.  **So either `v' is unboosted in the
   author's source, or the author's case-6 statement set is not this one.**
   Everything I measured says it is not the ORDER (all 840 of those are
   swept) and not any width, cast, local count or cancelled pair I could
   reach, so the next thing to doubt is the SET: whether the three clears
   are really three separate stores off `p', and whether the
   `do { } while (0)' round the A0 store stands in for a real construct.
   agent-h327 priced its REMOVAL on the OLD body at 4 -> 109 rows -- far
   more than a free-reference wrapper usually buys, which is itself evidence
   it stands in for something -- and I did NOT re-price its removal on the
   body below, only its re-placement (devsweep, above).

   AND THE SECOND-SET-IN-ANOTHER-BLOCK ROUTE IS MEASURED AND SHUT.  A second
   set of `v' that combine has no reason to delete can be had for free by
   routing an EXISTING load/store pair in another arm through it -- four
   sites tried, each already compiling to `lhu' + `sh':

   | `v' also used for ...                               | words | rows   |
   |-----------------------------------------------------|-------|--------|
   | case 4's `*(s16 *)(p + 0xBA) = *(u16 *)(c + 0x10);'  |  492  | 10     |
   | case 4's `*(s16 *)(p + 0xB8) = *(u16 *)(c + 0x12);'  |  492  | 10     |
   | case 6's `*(s16 *)(c + 0x12) = *(u16 *)(p + 0xB8);'  |  492  | 10     |
   | case 6's `*(s16 *)(c + 0x10) = *(u16 *)(p + 0xBA);'  |  492  | 10     |
   |   all four: 7 register + 1 opcode + 2 position, free in WORDS but
   |   `v' is then referenced in two blocks, so flow.c:2561 makes it GLOBAL,
   |   block 52 drops to TWO local quantities, the three-way quirk sort no
   |   longer applies and global_alloc does not give the n value $v1

   THE DEVICE DOOR IS NOW MEASURED AND SHUT TOO.  `do { } while (0)' round a
   DIFFERENT statement is a FULL scheduling barrier -- sched.c:2088, the insn
   carrying the loop notes gets a dependence on every pending use and every
   pending set -- so it can force an order sched1 would never choose, and it
   was the one dimension none of the sweeps above varied.  `devsweep.py' on
   THIS body (149 statements, 21 names, 3278 candidates: a do-while round
   every statement and a duplicated-arm `if' on every local at every
   statement) reports **"final 4 rows, 492/492 words -- no wrapper helps"**.
   Hand-checking agrees with it and says why: round the n read, round the D
   store and round the n ior each put the `lw' ready at the same cycle as the
   `lhu' or earlier, which R3 forbids.

   ALL FIVE TOOL SWEEPS WERE RE-RUN ON THE BODY BELOW AND ALL FIVE ARE
   NEGATIVE, so the brief's "a sweep's negative is scoped to the body it was
   swept on" is discharged for this body:

       widthsweep.py   final 4 rows -- "no width change helps"
       stmtsweep.py    final 4 rows -- "no safe move helps" (16 movable)
       partsweep.py    final 4 rows -- "no partition helps"
       devsweep.py     final 4 rows -- "no wrapper helps" (3278 candidates)
       refsweep.py     final 4 rows -- "no cancelled pair helps"
                       (21 names x 4740 insertion points)

   WHAT agent-a306's SWEEPS HELD CONSTANT, and what they covered:
     * ALL 840 LEGAL ORDERS of the old statement set (n, c1, c2, c3, v, D|=,
       nst with n < v < nst) were measured on a one-function probe.  4 rows
       is the floor for THAT SET -- four orders tie at 4, twenty-one at 5.
       The statement-ORDER space of the old park is now CLOSED.
     * refsweep.py over all 20 names x 4424 insertion points on the OLD
       body: "no cancelled pair helps".  (It cannot find the pair in the
       body below, because that pair is on `w', which the old body never
       assigns.)
     * 7680 bodies over the statement SET, on the probe: v declared
       u16/u32/s32/s16, the n ior through v / through w / fused into the
       store / through a copy, with one and with two cancelled pairs, the D
       read-modify-write plain / through `dl' / through `dl' and `dm' /
       `dl |= 0x8000', the D store before and after the n ior, and a
       cancelled pair on each of dl, dm, w, v, n at every statement
       position of every one of those bodies.  **4 rows is the best of all
       7680, and the body below is it.**  Two other spellings tie: `wior'
       with the pair at w's store instead (byte-identical), and a second
       local `dm' for the D ior (byte-identical -- combine folds it away).
     * plus the four "`v' also set in another arm" bodies in their own table
       above, which are the only candidates here that touch a statement
       OUTSIDE the A0 block.
     * and the clears and the device, RE-PRICED ON THIS BODY (agent-h327's
       figures were for the old one, and all four of its kept facts hold
       here too, two of them harder):

   | the body below, with ONE thing changed                  | words | rows |
   |---------------------------------------------------------|-------|------|
   | the three clears as CASTS instead of array refs          |  493  | 14   |
   |   4 register + 7 immediate + 3 position AND ONE WORD LONG
   | the clears as 0xAC, 0x90, 0xA4                           |  492  |  6   |
   | the clears as 0xA4, 0xAC, 0x90                           |  492  |  6   |
   | the clears as 0xA4, 0x90, 0xAC                           |  492  |  6   |
   | the clears as 0x90, 0xAC, 0xA4                           |  492  |  5   |
   | the clears as 0x90, 0xA4, 0xAC                           |  492  |  8   |
   |   so the clears' order 0xAC, 0xA4, 0x90 is a STRICT optimum here, not
   |   just the best of a tie
   | the `do { } while (0)' REMOVED                           |  492  | 109  |
   |   105 register + 2 immediate + 2 position -- the same 4 -> 109 price
   |   agent-h327 measured on the old body, so the device is exactly as
   |   load-bearing in the clears-first family
   | the device MOVED to round `v = n->unk_1E;'               |  492  | 115  |
   | the device MOVED to round `D_800814A0 = dl | 0x8000;'    |  492  | 115  |
   | the device MOVED to round `n->unk_1E = w;'               |  492  | 109  |
   |   it has to be on the A0 store; moving it is strictly worse than
   |   having none, which is what a full scheduling barrier in the wrong
   |   place costs

     * and the MIRROR OF agent-h363's ARRAY-REF LEVER, applied to
       D_800814A0 instead of to `p'.  Its point was that an array ref is
       `INDIRECT_REF (PLUS_EXPR ...)' and so MEM_IN_STRUCT_P, which is one
       half of `true_dependence's escape; the D symbol is the OTHER half
       (not in a struct, and a `lo_sum(symbol)' address does not vary), and
       that is why the `lw' may float above the clears.  Making the D access
       MEM_IN_STRUCT_P too -- `extern u32 D_800814A0_a[] __asm__("D_800814A0");'
       and `D_800814A0_a[0]' -- destroys the escape, and it is worse on every
       shape:

   | D_800814A0 as an ARRAY REF, on ...                      | words | rows |
   |---------------------------------------------------------|-------|------|
   | the body below                                           |  493  | 14   |
   | the body below with no `w++; w--;'                       |  492  |  8   |
   | the body below with the n RMW fused                      |  492  |  8   |
   | vB4 (`n, c, c, c, v, D|=, nst')                          |  492  |  8   |
   | the OLD park body                                        |  493  | 15   |
   |   so the D read-modify-write must stay the plain `D_800814A0 |= ' /
   |   `dl = D_800814A0' form.  Two of the five are also a WORD long

     * and the A0 TEST itself, which is part of the statement set and had
       never been varied:

   | the A0 test written as ...                              | words | rows |
   |---------------------------------------------------------|-------|------|
   | `if (*(s32 *)(p + 0xA0) != 0)'          -- the body below|  492  |  4   |
   | `if (*(UnkNode **)(p + 0xA0) != NULL)'                   |  492  |  4   |
   |   BYTE-IDENTICAL                                                        |
   | `if (*(s32 *)(p + 0xA0))'                                |  492  |  4   |
   |   BYTE-IDENTICAL -- the test's spelling is NOT a lever                   |
   | `n = *(..)(p + 0xA0); if (n != NULL) { dl = ...; ...}'   |  491  | 13   |
   |   ONE WORD SHORT: hoisting the node-pointer read out of the `if' lets
   |   combine_regs tie the test load to `n' and DELETES the
   |   `addu $a1,$v0,$zero' copy, the same way agent-h310's vSPLIT did.  The
   |   copy the target has exists ONLY because the pointer is loaded TWICE,
   |   once for the test and once inside -- so the double load is forced
   | the same with `dl = D_800814A0;' above the `if'           |  489  | 21   |
   |   TWO words short

     * NOT varied, and these are the holes left: the `n->unk_1E'
       struct-field spelling (agent-h363 priced the cast form at +2 words on
       its own body); the function-scope `n' (agent-h310 proved a
       block-local one loses the copy and a word); and the number of
       statements in the D chain beyond read / ior / store.

   ========================================================================
   EVERYTHING BELOW IS agent-h332's, agent-h327's, agent-h310's and
   agent-h363's.  It is all still valid as measurement; where it reasons
   about "the park's own 4-row body" it means the OLD body quoted at the top
   of this header, not the one below.
   ========================================================================

   ========================================================================
   agent-h332: THE ONE UNTRIED DOOR IS NOW READ AND IT IS SHUT.  FAULT A IS
   DECIDED BY INSN_LUID AND BY NOTHING ELSE, AND THE PROPOSED CURE ("one
   more instruction of depth decides it by PRIORITY") IS IMPOSSIBLE.
   ========================================================================

   RETRACTED (agent-h327's, with its proof left standing): "Anything that
   makes the D chain one insn deeper, or the n chain one shallower, decides
   it by PRIORITY instead."  IT CANNOT.  At the cycle that decides Fault A,
   `sched.py --sched1' prints

       ;; ready list at T-12: 973 (7f000001) 959 (7f000001), now 973 959

   -- BOTH insns carry INSN_PRIORITY 0x7f000001, which is `adjust_priority's
   `birthing_insn_p' boost assigning the FLAT CONSTANT `max_priority'
   (sched.c, `case 0:').  A flat constant cannot be separated by chain depth,
   so no depth change of either chain can break that tie.  The only way out
   of it is for one of the two to LOSE the boost (`reg_n_sets != 1'), and the
   `high' pseudo is compiler-generated with exactly one set.  The park's
   premise "the two chains are the same depth, which is why the tie reaches
   instruction order" is therefore not the reason the tie reaches LUID --
   the priorities are not depth-derived at that cycle at all.

   THE CLASS ARM: READ, REACHABLE, AND PROVABLY NO USE FOR FAULT A.
   `rank_for_schedule' takes its arguments SWAPPED and returns
   `class(*y) - class(*x)', so the HIGHER class sorts to the front, is picked
   first, and is therefore emitted LAST.  Classes are 3 (independent of
   `last_scheduled_insn', OR cost 1), 2 (anti/output), 1 (data).  For Fault A
   the `high' must be picked LAST, i.e. ranked BELOW the node-pointer copy,
   i.e. given a class lower than the copy's.  It cannot be:

     * the `high's ONLY consumers in block 52 are the `lw %lo(D)' and the
       `sw %lo(D)', and cost(high -> lw) == 1 is confirmed BY THE TRACE: at
       T-11, with 978 (the `lw') as `last_scheduled_insn', the ready list
       `962 973' sorts to `973 962'.  Were the cost anything but 1 the `high'
       would be class 1 there and 962 would have sorted first.  So the `high'
       is class 3 -- THE MAXIMUM -- against any last-scheduled insn.
     * `potential_hazard' is the FOURTH key (applied by `schedule_select',
       not by `rank_for_schedule') and it is 0 for BOTH: neither `high'
       (pattern 157) nor the `move'/`addu' matches any `define_function_unit'
       in config/mips/mips.md -- on r3000 the only units are `memory'
       (load/store/xfer) and the FP/imuldiv ones.  `schedule_select' compares
       with a strict `>' and leaves `best_insn = 0', so no override is
       possible, and the dump prints no `greater potential hazard' line at
       that cycle.

   SO FAULT A'S ONLY HANDLE IS INSN_LUID, exactly as the park said, and the
   park's cure (the D materialisation must precede `n = *(UnkNode **)(p +
   0xA0);') is the only one.  The class arm is NOT the door to Fault A --
   but it is NOT inert either: it is the mechanism of THIS PARK'S OWN 4-ROW
   BODY.  With the n read above the clears, the `lhu' carries an ANTI
   dependence on the first clear, so it is class 2 against it while the `lw'
   is class 3; that is what makes the `lw' be picked first and the `lhu' be
   emitted first, which is what gives the body its correct birth order.

   FAULT B IS NOW PROVED FROM THE SOURCE, NOT ASSERTED.  `true_dependence'
   (sched.c:834) drops a conflict only when ONE side is
   `MEM_IN_STRUCT_P && rtx_addr_varies_p' and the OTHER is
   `! MEM_IN_STRUCT_P && ! rtx_addr_varies_p'.  Both the clears (off the
   parameter `p') and `n->unk_1E' (off the loaded node pointer) VARY, so
   neither arm of the escape can ever hold, for ANY cast or array-ref
   spelling of either.  There is no MEM_IN_STRUCT_P route for that pair.

   ========================================================================
   THE ALLOCATION MODEL NOW PREDICTS THREE MEASURED BODIES, AND IT GIVES THE
   EXACT POST-SCHED1 ORDER THE TARGET NEEDS
   ========================================================================

   Using agent-h327's merged-quantity rule and
   `len = 2 * (inclusive insn count from the quantity's set to its last use)'
   over block 52's post-sched1 insns:

   | body          | post-sched1 block 52                    | births      |
   |---------------|-----------------------------------------|-------------|
   | PARKED 4-row  | copy high lhu lw c c c iorD swD iorN shN| (high,n,D)  |
   |   L 16/18/12  PRI 1875 / 4444 / 6666   s1 & s2  -> (D,n,high)  CORRECT
   | vB4 8-row     | c c c copy high lw lhu iorD swD iorN shN| (high,D,n)  |
   |   L 10/10/8   PRI 3000 / 8000 / 10000  s1 & !s2 -> (high,D,n)
   |   emitted `lui v0 / lw v1 / lhu a0' -- as predicted
   | vC1 7-row     | c c c copy high lhu lw iorN shN iorD swD| (high,n,D)  |
   |   L 14/8/10   PRI 2142 / 10000 / 8000  s1 & !s2 -> (high,n,D)
   |   `.lreg': Register 354 in 2, 99 in 3, 352 in 3, 357 in 4, 358 in 4
   |   -- high $v0, n $v1 (ALREADY RIGHT), D $a0

   THREE FOR THREE.  And the order the target needs is now known exactly:

       c c c  copy  high  lhu  lw  iorD  swD  iorN  shN
       L_high 10, L_n 12, L_D 6; PRI 3000 / 6666 / 13333; s1 & s2
       -> (D, n, high) -> $v0, $v1, $a0 -- THE TARGET

   ========================================================================
   THE TENSION, RESTATED -- IT IS NOT WHERE THE PARK PUT IT
   ========================================================================

   The park framed the 4 rows as "Fault A versus Fault B".  The sharper
   statement is about the two read-modify-write CHAINS:

     * the target allocation needs birth (high, n, D) AND s2, i.e. L_D < L_n;
     * birth (high, n, D) means the `lhu' is emitted before the `lw', which
       means the n chain is unwound LAST in pick order, which -- with nothing
       between -- puts the n chain's ior and store FIRST in the emitted
       stream, which makes L_n the SHORTER span and s2 FALSE;
     * the PARKED body escapes that only because THE THREE CLEARS SIT BETWEEN
       THE TWO LOADS AND THE TWO IORS in post-sched1, padding the start of the
       D span and the end of the n span asymmetrically.

   Cure Fault B -- put the clears above the `lhu', which Fault B's own proof
   above says is forced -- and that padding is gone, so s2 can no longer be
   satisfied.  THAT is the whole remaining 4 rows.

   AND IT MISSES BY ONE CYCLE, which the trace shows outright.  In vB4 the
   required order fails only because sched1 picks `shN'(T-2), `iorN'(T-3),
   `swD'(T-4), `iorD'(T-5), giving the n chain a two-cycle head start: the
   `lhu' is ready at T-5, is blocked one cycle on the `memory' unit, and is
   taken at T-6, while the `lw' only becomes ready at T-7.  WHEN BOTH ARE IN
   THE READY LIST TOGETHER LUID DECIDES AND THE `lw' WINS (its LUID is the
   higher in the vB4 order), WHICH IS WHAT THE TARGET NEEDS.  So the park
   reduces to: delay the `lhu' by one cycle, or make `iorD' reachable at T-4.
   `iorD' at T-4 needs `swD' at T-3, and at T-3 `swD' (priority 2) loses to
   `iorN' (boosted to 0x7f000001) -- the same flat boost as above.

   THE 4-QUANTITY DOOR, OPENED AND SHUT.  local-alloc's hand-rolled 3-way
   sort applies only at EXACTLY three quantities; at four it qsorts and every
   order is reachable, which would make the birth order irrelevant.  But the
   target's block holds three ONE-REGISTER values (`lhu $v1 / ori $v1 / sh
   $v1', `lw $v0 / ori $v0 / sw $v0', `lui $a0'), so neither chain's
   `combine_regs' merge may be broken, and the node pointer must stay
   function-scope (vSPLIT: block-local loses the copy and a word).  MEASURED
   confirmation that breaking a merge is the WRONG fourth quantity: reusing
   `v' for the case-6 tail store is free in words, does break the merge, and
   emits `lhu a0 / ori v0,a0 / sh v0' -- two registers where the target has
   one.  So three quantities is forced and the impossibility proof stands.

   WHAT WOULD HAVE TO BE TRUE FOR THIS FLOOR TO BE WRONG.  Either (a) a
   fourth block-local quantity in block 52 that is free in words and does
   not split either RMW chain's register -- I found none and the three values
   above are all the block has; or (b) something that makes `iorN' unready at
   sched1's T-3, so `swD' is picked there; or (c) a case-6 statement SET
   different from this one.  NOBODY HAS VARIED THE STATEMENT SET -- every
   sweep in this park, mine included, has permuted the same eight statements.

   WHAT agent-h332's SWEEP HELD CONSTANT: everything outside case 6's
   `if (*(s32 *)(p + 0xA0) != 0)' block, the array-ref clears (except one
   internal reorder), the `n->unk_1E' struct-field spelling, the `u16 v'
   type, the function-scope `n', and the `do { } while (0)' on the A0 store.
   I varied ONLY the statement order inside the block, the `v |= ' spelling
   of the n read-modify-write, one permutation of the clears, and one reuse
   of `v' in the case-6 tail.  I did NOT vary the statement SET, any
   constant, any cast width, or the device's scope.

   agent-h332's ROWS.  All measured in the REAL UNIT with the park spliced
   (50 names, 50 rows, exactly one non-zero), cross-checked on a
   one-function probe whose baseline reproduced it (492 / 4, the same four
   rows).

   | source order of the case-6 block                         | words | rows |
   |----------------------------------------------------------|-------|------|
   | n, c1, c2, c3, v, D|=, nst                       (vB4)    |  492  |   8  |
   |    6 register + 2 position; reproduces the park's figure for this
   |    order; births (high, D, n); emitted `lui v0 / lw v1 / lhu a0'
   | n, D|=, c1, c2, c3, v, nst                       (vC3)    |  492  |   8  |
   |    BYTE-IDENTICAL to vB4 -- so the D statement's position among the
   |    clears is NOT MEASURABLE in the clears-first shape either
   | D|=, n, c1, c2, c3, v, nst                       (vC2)    |  494  | 143  |
   |    125 register + 10 immediate + 8 position AND TWO WORDS LONG.  The D
   |    statement CANNOT be the block's first statement
   | n, c1, c2, c3, v, nst, D|=                       (vC1)    |  492  |   7  |
   |    2 register + 1 opcode + 4 position.  BIRTHS (high, n, D) -- the n
   |    value is ALREADY $v1 and only high/D are exchanged.  s2 fails by
   |    8000 against 10000, i.e. by L_D 10 against L_n 8
   | vB4 + `v |= 0x8000;' as its own statement                 |  492  |   8  |
   |    BYTE-IDENTICAL to vB4.  combine folds it back, the ior's destination
   |    is still a fresh single-set pseudo, so this does NOT remove the
   |    priority boost that decides T-3
   | vB4 + the clears written 0x90, 0xA4, 0xAC                 |  492  |  12  |
   |    6 register + 6 position.  The clears' order moves POSITIONS and
   |    leaves every register row standing -- the same verdict agent-h327
   |    reached on the bW1 shape, now confirmed on this one
   | vB4 + `v' reused for the tail
   |   `*(s16 *)(c + 0x12) = *(u16 *)(p + 0xB8);'              |  492  |  11  |
   |    7 register + 4 position.  FREE IN WORDS (a tail load/store through a
   |    local costs nothing) and it DOES break `combine_regs' merge, giving
   |    the n chain two registers.  The wrong fourth quantity

   READ THIS FIRST.  THE WHOLE REGISTER RESIDUE IS GONE.  Three agents left
   this body with a three-way $v0/$v1/$a0 rotation across ten words;
   `aligndiff --breakdown' now reports `0 register-only' and the four rows
   that remain are TWO INSTRUCTIONS IN THE WRONG EMITTED SLOT.  The park's
   arithmetic was right, its route was the only possible route, and the
   source change that takes it is two lines.  Measured in the REAL UNIT
   (`ovlverify': target 492, candidate 492, 7 differing -- positional
   inflation; `aligndiff': 4) and on a one-function probe, which agree.

   ONE PROTOTYPE RECONCILED, SAID LOUDLY.  The park's DECLARATIONS block has
   carried `u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);' while
   csrc/ovl_dng_b29.c declares `u8 *func_8003DE58(u8 *, u8 *, void *, s16);'.
   `parksplice' drops the park's and keeps the UNIT's, so every figure this
   park has ever recorded was measured against the unit's prototype -- and
   with the park's `(UnkSlot *)c' cast at the one call site that made
   `declcheck b29 --src' report `passing arg 2 of func_8003DE58 from
   incompatible pointer type'.  **Dropping the cast is FREE -- 492 words / 4
   aligned differences, the identical partition and the identical four
   rows -- and `declcheck' then reports 0 warnings.**  So the park now spells
   the declaration the way the unit does and passes `c' uncast.  NOTHING IN
   csrc/ WAS CHANGED; this is the park catching up to what is already landed.

   ========================================================================
   agent-h327: WHAT MOVED THE TEN WORDS, AND IT IS TWO CHANGES
   ========================================================================

   1. DROP THE `w' LOCAL.  `D_800814A0 |= 0x8000;' as ONE statement, where
      agent-h363's body had `w = D_800814A0;' first and
      `D_800814A0 = w | 0x8000;' last.
   2. SPLIT THE n READ-MODIFY-WRITE AND PUT ITS READ ABOVE THE THREE CLEARS:
      `v = n->unk_1E;' immediately after the node-pointer load, and
      `n->unk_1E = v | 0x8000;' last.  (`u16 v;', so the read stays HImode --
      the RTL is `(set (reg:HI) (mem/s:HI ...))' either way.)

   Together: 492 / 4, and `.lreg' block 52 reads 3/16 for the `high', 2/10
   for the D value and 2/8 for the n value, with the EMITTED registers
   `lui a0' / `lw v0' / `lhu v1' -- high $a0, D value $v0, n value $v1,
   WHICH IS THE TARGET'S ASSIGNMENT, all three.  Each change alone is worse
   than the pair (8 and 8 rows, tables below); this is the brief's
   "price PAIRS" case again.

   WHICH WORDS MOVED.  All ten of agent-h363's register rows -- the
   p + 0xA0 test load, the `high', the D value, the n value at every site
   they are named -- are now the target's.  The new residue is only

       the `lui %hi(D_800814A0)' ONE WORD LATE (target 397, mine 398), and
       the `lhu v1, 0x1E(a1)'  FOUR WORDS EARLY (target 403, mine 399).

   Everything from word 404 on (ori, ori, sw, sh) is byte-identical.

   ========================================================================
   THE ALLOCATION MODEL, CORRECTED TWICE.  Both corrections matter and both
   were needed to predict a body.
   ========================================================================

   (A) RETRACTED: "the printed length ... is 2 LESS for the `high' pseudo in
   all three (12 v 10, 22 v 20, 8 v 6).  Why the `high' is +2 is NOT
   ESTABLISHED; it is the one pseudo carrying a REG_EQUIV note."  THERE IS NO
   HIGH-SPECIFIC QUIRK.  The printed figure is

       length = 2 * (number of insns from the SET to the LAST USE, INCLUSIVE)

   counted over block 52's non-NOTE insns.  agent-h310's hand rule was the
   EXCLUSIVE count, which is 2 low for EVERY pseudo, not just the `high'.
   Proof on the parked predecessor, whose post-sched1 block 52 is

       1 sh 0xAC   2 sw 0xA4   3 sw 0x90   4 high(352)   5 copy(89)
       6 lw(98)    7 lhu(356)  8 ior(355)  9 sw D       10 ior(357)
      11 sh n

   -- high 352 set at 4, last used by the D store at 9, inclusive count 6,
   printed 12; D value 98 set at 6, last used by the ior at 8, count 3,
   printed 6; n value 356 set at 7, last used by the ior at 10, count 4,
   printed 8.  Three for three, exactly, with no correction term.  So
   `update_equiv_regs' does NOT need reading and the REG_EQUIV lead is dead.

   (B) AND THE PRIORITY MUST BE COMPUTED ON THE MERGED QUANTITY, NOT ON THE
   LOAD PSEUDO'S PRINTED LINE.  agent-h310's model says "take the LOAD's
   printed length and ignore the ior pseudo's own 2-insn line".  That
   reproduces the predecessor by luck and FAILS on the body below.
   `combine_regs' unions the ior destination into the load's quantity, so

       qty_n_refs      = SUM of the merged pseudos' refs      (2 + 2 = 4)
       qty_live_length = the span of the UNION, set of the load to the
                         last use of the ior destination (the STORE)

   On the body below, post-sched1 block 52 is

       1 copy(89)  2 high(353)  3 lhu(99)  4 lw(356)  5 sh 0xAC
       6 sw 0xA4   7 sw 0x90    8 ior(357) 9 sw D    10 ior(358)  11 sh n

   and the three quantities price as

       high  {353}       refs 3  span  2..9   count 8  len 16  PRI 1*3/16 = 1875
       n     {99,358}    refs 4  span  3..11  count 9  len 18  PRI 2*4/18 = 4444
       D     {356,357}   refs 4  span  4..9   count 6  len 12  PRI 2*4/12 = 6666

   births high(2) < n(3) < D(4), so q0 = high, q1 = n, q2 = D; s1 = PRI(n) >
   PRI(high) is TRUE, s2 = PRI(D) > PRI(n) is TRUE, and the hand-rolled sort
   gives (q2, q1, q0) = (D value, n value, high) -- $v0, $v1, $a0 -- WHICH IS
   WHAT THE COMPILE EMITS.  With the load-pseudo-only model the same lines
   give high 1875, n 2500, D 2000, s2 FALSE, and the prediction is (high, n,
   D), which is wrong.  **Print both and use the merged one.**

   ========================================================================
   AND THE PARK'S ROUTE WAS THE ONLY ROUTE.  THAT IS NOW A PROOF.
   ========================================================================

   agent-h310 showed only three of six allocation orders are reachable and
   that the target needs (D, n, high).  It did not say which BIRTH orders can
   produce that.  Enumerating the quirk sort over all three birth orders that
   are physically possible:

       (high, n, D)  s1 & s2            -> (D, n, high)   TARGET
       (high, D, n)  no assignment of s1, s2 gives it     IMPOSSIBLE
       (n, high, D)  no assignment of s1, s2 gives it     IMPOSSIBLE

   and the three others are not physically possible at all, because **the
   `(set r (high SYM))' insn must precede its own `lw', which uses r** -- so
   the `high' quantity is ALWAYS born before the D value, and no schedule can
   put D or n first.  Confirmed against three measured bodies: the parked
   predecessor is (high, D, n) and emits (high, D, n); bW3 below is
   (high, D, n) and emits (high, D, n); the body below is (high, n, D) and
   emits (D, n, high).  So agent-h310's "THE n VALUE MUST BE BORN BEFORE THE
   D VALUE" is not merely sufficient, it is NECESSARY.

   agent-h310's own live-length conditions are confirmed too, with the merged
   lengths: L_high > 1.5 * L_n (16 against 1.5 * 18 ... see below) and
   L_D < L_n (12 < 18).  NOTE THE FIRST CONDITION AS agent-h310 WROTE IT IS
   NOT WHAT THE BODY SATISFIES: with refs 3 on the `high' and 4 on each value
   the floor_log2 factors are 1 and 2, so the conditions are
   3/L_high < 8/L_n and 8/L_n < 8/L_D, i.e. L_n < 2.67 * L_high and
   L_D < L_n.  agent-h310's 1.5 came from assuming refs 2 on the values; the
   merge makes it 4.  **This is the park's third floor_log2 correction and
   the second time the refs were counted on the wrong object.**

   ========================================================================
   WHY IT IS 4 AND NOT 0: TWO FAULTS IN DIRECT TENSION, BOTH MECHANISMS NAMED
   ========================================================================

   FAULT A -- the `lui' must be in the `beqz' delay slot, i.e. the FIRST insn
   of block 52.  `fill_slots_from_thread' takes the first eligible insn of
   the fall-through thread, so whichever of {`high', node-pointer copy} is
   first in the block wins the slot.  The two have the same sched priority
   (both are one cost above a three-insn chain), so `rank_for_schedule' falls
   through to `INSN_LUID' and the LOWER LUID is emitted first.  That means
   **the D materialisation must precede `n = *(UnkNode **)(p + 0xA0);' in the
   source.**

   FAULT B -- the `lhu' must sit AFTER the three clears.  `n->unk_1E' is
   `mem/s' off the node pointer and the clears are `mem/s' off `p'; both
   addresses VARY, so `true_dependence' cannot disambiguate them and there is
   a dependence either way round.  The source order therefore FIXES their
   relative schedule order and no pass can undo it.  **There is no
   MEM_IN_STRUCT_P escape for that pair** -- the escape agent-h363 found for
   the D load works only because `lo_sum(symbol)' is a FIXED address, and
   neither of these is.  So **the n read must FOLLOW the clears in the
   source.**

   THE TENSION: Fault B's cure puts the n read after the clears, which puts
   the `lhu' after the `lw' in post-sched1 (the clears get scheduled to the
   top of the block, the D chain above them), which is birth order
   (high, D, n), which is PROVABLY unable to give the target allocation.
   Fault A's cure puts the D statement first, which gives the `lw' a LUID
   below the `lhu''s, with the same consequence.  Measured at both ends:

       bW1  D statement first, n read AFTER the clears
            492 / 10 -- 10 register rows, ZERO POSITION ROWS
       THE BODY BELOW  no `w' local, n read BEFORE the clears
            492 /  4 -- 0 register rows, 4 position rows

   Each one is exactly the other's residue.  **That is the shape of the whole
   remaining problem and it is one scheduler tie.**

   WHAT WOULD BREAK IT, AND IT IS NOT ESTABLISHED.  `rank_for_schedule'
   compares INSN_PRIORITY first, then the insn's CLASS relative to the
   last-scheduled insn, then INSN_LUID.  The two chains are the same depth --
   lw -> ior -> sw and lhu -> ior -> sh -- so the tie reaches LUID, and that
   is why the source order decides.  **Anything that makes the D chain one
   insn deeper, or the n chain one shallower, decides it by PRIORITY instead
   and would let the D statement be first (Fault A) while the `lw' is still
   emitted after the `lhu' (the allocation).**  I did not find a word-free
   way to change either depth and I did not read `schedule_insns`'s class
   arm, so the class route is UNTRIED.  That is the next agent's one
   question, and it is a sched.c question, not a C sweep: read
   `tools/decomp/sched.py --sched1' on this body before writing any C.

   I also ruled the cheap hypotheses out by measurement, not by argument:
   SIX permutations of the three clears on the bW1 shape leave all 10
   register rows standing (10, 10, 12, 14 rows), so the class tie-break is
   not reachable from the clears' order.

   ========================================================================
   agent-h327's ROWS.  Every row is the full function, array-ref clears and
   the `do { } while (0)' unless stated.  `n' is the node pointer load,
   `c1 c2 c3' the three clears at 0xAC / 0xA4 / 0x90, `v' the split n read,
   `w' the split D read, `Dst' the D store, `nst' the n store.
   ========================================================================

   | source order of the case-6 block                         | words | rows |
   |----------------------------------------------------------|-------|------|
   | n, v, c1, c2, c3, D|=, nst   -- THE BODY BELOW            |  492  |   4  |
   |    0 register, 0 opcode, 4 position.  .lreg 3/16, 2/10, 2/8;
   |    emitted high $a0, D $v0, n $v1 -- THE TARGET'S THREE
   | n, v, D|=, c1, c2, c3, nst                                |  492  |   4  |
   |    BYTE-IDENTICAL to the body below, so the D statement's position
   |    among the clears is NOT MEASURABLE
   | n, v, c1, D|=, nst, c2, c3                                |  492  |   8  | 0 register, 8 position
   | n, c1, c2, c3, v, D|=, nst                                |  492  |   8  | 6 register, 2 position
   | n, c1, c2, c3, D|=, nRMW (no v)                           |  492  |   8  | 6 register, 2 position
   | n, c1, c2, c3, nRMW, D|=                                  |  492  |   7  | 2 register, 1 opcode, 4 position
   | n, c1, c2, c3, v, nst, D|=                                |  492  |   7  | 2 register, 1 opcode, 4 position
   | w, n, c1, c2, c3, v, Dst, nst   (bW1)                     |  492  |  10  | 10 register, 0 POSITION
   | w, n, c1, c2, c3, v, nst, Dst                             |  492  |  10  | 6 register, 4 position
   | w, n, c1, c2, c3, nRMW, Dst                               |  492  |  10  | 6 register, 4 position
   | w, n, v, c1, c2, c3, Dst, nst                             |  492  |  11  | 9 register, 2 position
   | w, n, v, c1, c2, c3, nst, Dst                             |  492  |   8  | 2 register, 6 position
   | w, n, v, c1, nst, c2, c3, Dst                             |  492  |  12  | 2 register, 10 position
   | w, n, v, c1, Dst, nst, c2, c3                             |  492  |  16  | 10 register, 6 position
   | w, n, v, nst, Dst, c1, c2, c3                             |  492  |  15  | 5 register, 10 position
   | bW1 with the clears as 0x90, 0xA4, 0xAC                   |  492  |  14  | 10 register, 4 position
   | bW1 with the clears as 0xA4, 0xAC, 0x90                   |  492  |  12  | 10 register, 2 position
   | bW1 with nst before Dst and v above it                    |  492  |  10  | 6 register, 4 position

   RE-PRICED FROM THE 4-ROW BODY -- all four of the park's kept facts HOLD,
   and two are worth MORE than the park recorded:

   | the body below, with ONE thing changed                   | words | rows |
   |----------------------------------------------------------|-------|------|
   | the three clears as CASTS instead of array refs           |  493  |  15  |
   |    3 register + 7 immediate + 2 opcode + 3 position, AND ONE WORD LONG.
   |    agent-h363 priced the array refs FREE and agent-h310 amended that to
   |    "free only while the clears precede the D load".  On this body they
   |    are worth a WORD and 11 rows -- the strongest this fact has measured
   | the D store BEFORE the n store                            |  492  |   8  | 2 register, 6 position
   | the three clears as 0x90, 0xA4, 0xAC                      |  492  |   9  | 1 opcode, 8 position
   | the `do { } while (0)' REMOVED                            |  492  | 109  |
   |    103 register + 2 immediate + 4 position.  agent-h363 priced the
   |    device at 132 -> 7; from a body with no register fault it is
   |    4 -> 109, so the device is MORE load-bearing than recorded, not less

   WHAT agent-h327's SWEEP HELD CONSTANT.  Everything outside the case-6
   `if (*(s32 *)(p + 0xA0) != 0)' block: all of cases 0 to 5, both inner
   switches of case 0 and their arm order, the `n->unk_1E' STRUCT-FIELD
   spelling (never the cast form -- agent-h363 priced that at +2 words and I
   did not re-price it), the `do { } while (0)' scope on
   `*(s32 *)(p + 0xA0) = 0;' except in the one row that removes it, the
   function-scope `n' (never a block-local node pointer -- agent-h310 proved
   that loses the copy and a word), the `u32 w' type, and the whole tail of
   case 6 from `*(s32 *)(d + 0x1C) &= ~0x10000000;' down.  Inside the block I
   varied ONLY the statement ORDER, whether the n read-modify-write is split
   through `v', whether the D read-modify-write is split through `w', and the
   clears' cast-versus-array spelling and internal order.  **I did not vary
   the number of locals, any cast width, any constant, or anything in another
   case**, so nothing here bears on whether the author's case-6 block has the
   same statement SET as this one.

   ========================================================================
   THE TWO JUMP TABLES ARE NOW SETTLED BY COMPILE.  This was flagged open by
   two agents and `ovlverify' is blind to it; it is CORRECT.
   ========================================================================

   `tools/cdkgcc -O2 -G0 -S' on a one-function probe of the body below emits
   two `.rdata' tables.  Reading the labels in EMITTED-ADDRESS order and
   comparing the sequence to the listing's:

     jtbl_b29_80170850 -- the +0x9B seven-state dispatch, 8 words in the ROM
       (7 cases + 1 pad; the standalone emits 7 words and lets `.align 3' do
       the pad).  Listing entries 0..6 are .Lb29_80173024, 8017325C,
       801732A0, 80173424, 80173490, 801734EC, 801735B8 -- STRICTLY
       ASCENDING, so the arms emit in case order 0..6.  The standalone's
       entries are $L3, $L30, $L32, $L35, $L37, $L39, $L42 and their emitted
       order is strictly ascending too.  **MATCH.**

     jtbl_b29_80170870 -- case 0's FIRST inner switch, 7 words, case set
       1..7, entry index 3 carrying the default label.  Listing entries 0..6
       are .Lb29_801730D4, 801730CC, 801730C4, 801730DC (default), 80173080,
       80173078, 80173070, whose address ranking is
       entry6 < entry5 < entry4 < entry2 < entry1 < entry0 < entry3.  The
       standalone's entries are $L18, $L17, $L53, $L19, $L10, $L8, $L6 with
       the identical ranking.  **MATCH.**

   And the reason that ordering is not the one you would guess: the three
   `k = 1' arms (cases 7, 6, 5) emit as TWO-WORD STUBS -- `j' plus
   `addiu $s5, $zero, 1' -- that jump into cases 3, 2 and 1's blocks, because
   jump2 cross-joined those blocks with the ELSE branch's identical ones.
   The ELSE branch's switch is NOT a table at all: it is the balanced compare
   tree at .Lb29_80173088 (four cases, under cc1psx's five-case threshold).
   So the fall-through spelling in the body below is right, and the apparent
   "descending case order" in the table is jump2's doing, not the source's.

   ========================================================================
   EVERYTHING BELOW IS agent-h363's AND agent-h310's.  Where it conflicts
   with the sections above, the sections above are the later measurement.
   ========================================================================

   RETRACTED (both halves), proofs in agent-h310's section: "`.lreg''s `used
   N times across M insns' is flow's REG_LIVE_LENGTH, computed before sched1,
   so plugging it into QTY_CMP_PRI gives an order that does not reproduce
   either observed assignment."

   (a) IT IS NOT FLOW'S NUMBER.  One compile, one function, two dumps:

           reg   .flow says        .lreg says
           352   3 refs /  8       3 refs / 12
           356   2 refs /  2       2 refs /  8
           350   3 refs /  5       3 refs /  7
            89   5 refs / 11       5 refs /  7

       The recompute is `shorten_lifetimes (insns)' at toplev.c:3568 -- a
       CYGNUS LOCAL (mentoropt/law) pass that runs BETWEEN sched1 and
       local_alloc and has its own `.shorten' dump.  So `.lreg''s numbers ARE
       post-sched1 and ARE the ones local-alloc prices.

   (b) IT DOES REPRODUCE THE ASSIGNMENT once the right SORT is applied.
       block_alloc does NOT qsort when the block has exactly three
       quantities.  local-alloc.c:1593-1618 hand-rolls that case, and the
       comparisons pass the LITERAL indices 0, 1, 2 as QUANTITY NUMBERS while
       EXCHANGE permutes qty_order:

           step 1   if (qty_compare (0, 1) > 0) EXCHANGE (0, 1);
           step 2   if (qty_compare (1, 2) > 0) EXCHANGE (2, 1);
           step 3   if (qty_compare (0, 1) > 0) EXCHANGE (0, 1);

       STEPS 1 AND 3 TEST THE SAME CONDITION, so they cancel.  With q0, q1,
       q2 in BIRTH order, s1 = (PRI(q1) > PRI(q0)) and s2 = (PRI(q2) >
       PRI(q1)), the only reachable allocation orders are

           s1 & s2    -> (q2, q1, q0)
           s1 & !s2   -> (q0, q1, q2)
           !s1 & s2   -> (q0, q2, q1)
           !s1 & !s2  -> (q0, q1, q2)

       -- THREE of the six permutations, and THE MIDDLE-BORN QUANTITY CAN
       NEVER BE ALLOCATED FIRST.

   THE MODEL, as agent-h310 stated it:

       PRI(q) = (int) ((double) (floor_log2 (refs) * refs * size)
                       / live * 10000)

       size = 1 for SI (PSEUDO_REGNO_SIZE is in WORDS).  find_free_reg scans
       ascending, so first-allocated takes $v0, second $v1, third $a0 (there
       is no REG_ALLOC_ORDER in config/mips/mips.h).
       (agent-h327: use the MERGED QUANTITY's refs and length -- see above.)

   THE ASSUMPTION IS CONFIRMED, not assumed: 98/355 and 356/357 ARE each ONE
   quantity, so next_qty is 3 and the quirk sort applies.  Proof: price the
   no-combine alternative (5 quantities, proper qsort) and it predicts 356 in
   $v1 with 357 in $v0 -- two registers for one ior chain -- while the
   emitted code is `lhu a0,30(a1); ori a0,a0,0x8000; sh a0,30(a1)', one
   register.

   THE PREVIOUS PARK'S MECHANISM IS DISPROVED, and its proof stands as a
   measurement of something else.  It said: "It is a sched2 tie: both chains
   have the same critical path, so rank_for_schedule falls through to
   INSN_LUID ... TWENTY-TWO SPELLINGS MEASURED AND REJECTED."  The twenty-two
   figures are real.  The conclusion is not: nothing in that list could have
   won, because the thing that pinned the schedule was a REGISTER, not a tie.
   Read `-da' `.sched2' on a one-function probe and the `high' insn carries

       (insn 976 ... (set (reg:SI 2 v0) (high:SI (symbol_ref "D_800814A0")))
            157 {high} (insn_list:REG_DEP_ANTI 959 (nil)))

   -- an ANTI-DEPENDENCE on insn 959, the `n' copy, because local-alloc had
   put the `high' in $v0, which is the register the copy READS.  The target
   has the `high' in $a0.  So the D_800814A0 chain could not be scheduled
   ahead of the copy in ANY statement order: it was not allowed to be.
   WHAT ITS SWEEP HELD CONSTANT: all 22 spellings varied STATEMENT ORDER and
   the shape of the `n' copy; not one of them changed which register the
   `high' pseudo could be given, and the register is upstream of the schedule
   (toplev.c: sched1 :3548, shorten_lifetimes :3568, local_alloc :3585,
   global_alloc :3617, sched2 :3661 -- the allocators sit BETWEEN the two
   schedulers).
   (agent-h327: this is why the body below works.  It does not fight the
   anti-dependence; it changes which register the `high' is given, and the
   anti-dependence goes with it.)

   WHAT agent-h363 FOUND MOVED THE WORDS ON ITS OWN BODY, three changes, each
   useless alone -- RE-PRICED ABOVE, and point 3 is now RETIRED because the
   body below has no `w' local at all:

   1. `D_800814A0 |= 0x8000;' BEFORE `n->unk_1E |= 0x8000;'.  ALONE on the
      old body: 492 / 8, and it fixes the ORDER of the four interleaved
      ori/store words.  STILL HOLDS: the other order is 492 / 8 on the body
      below.

   2. THE THREE p CLEARS AS ARRAY REFS -- `((s16 *)p)[0x56] = 0;',
      `((s32 *)p)[0x29] = 0;', `((s32 *)p)[0x24] = 0;' for p + 0xAC, p + 0xA4,
      p + 0x90.  This is MEM_IN_STRUCT_P without inventing a struct:
      expr.c:5347 (`case INDIRECT_REF') sets MEM_IN_STRUCT_P whenever
      TREE_OPERAND (exp, 0) is a PLUS_EXPR, and an array ref IS
      INDIRECT_REF (PLUS_EXPR (...)) while `*(s32 *)(p + K)' is
      INDIRECT_REF (NOP_EXPR (PLUS_EXPR (...))) -- the cast interposes and the
      test fails.  What it BUYS is sched.c:860 true_dependence's
      fixed-scalar-versus-varying-struct escape, so the `lw %lo(D_800814A0)'
      stops depending on the three clears.  STRENGTHENED: on the body below
      the casts cost a WORD as well, 493 / 15.

   3. `D_800814A0' READ AND STORED THROUGH A LOCAL.  RETIRED -- the body
      below drops it and that is half of what closed the register residue.
      agent-h363's reason for it ("it gives the `high' insn a LUID below the
      `n' copy's") is exactly Fault A above, and it is now known to be in
      tension with the birth order.

   THE REF-BUMP ROUTE IS CLOSED BY THE BARRIER: a `do { } while (0)' round
   the D statement would double qty_n_refs, but all three placements lose
   more to sched.c's loop_notes barrier than they gain -- 12, 9 and 18 rows.

   | agent-h363's and agent-h310's rows, on the 492/10 and 492/7 bodies     |
   |---------------------------------------------------------|-------|------|
   | agent-h363's body (3 array clears, D-first, w local)    |  492  |  10  | all register
   | the park's old body (cast clears, n-first, D |=)        |  492  |   7  | 1 opcode + 4 position + 2 register
   |   ... + all three clears as array refs, NOTHING ELSE    |  492  |   7  | FREE, same rows
   |   ... + D-first swap only (vB)                          |  492  |   8  | ori/store order FIXED, lui still $v0
   |   ... + D-first swap + array clears (vU)                |  492  |   8  | lw at 399 right, lui/copy transposed
   |   ... + w local + D-first, CAST clears (vD)             |  492  |   8  | lui $a0 RIGHT, lw before copy
   |   ... + w local, n-store first, cast clears (v1)        |  493  |   8  |
   |   ... + w local only, &D_800814A0 address local (v2)    |  492  |  10  |
   | one or two of the three clears as array refs (vC2-4)    |  492  |   8  | identical rows to vD
   | the A0 test/read/store as array refs too (vC1)          |  492  |  10  | identical rows
   | the clears reordered 0x90, 0xA4, 0xAC (vE1)             |  492  |  14  |
   | the clears moved above the `n' read (vE2)               |  492  | 133  | breaks the p/d reference balance
   | `w |= 0x8000; D_800814A0 = w;' as two statements (vD1)  |  492  |   8  | reverts to the vD shape
   | n-store, A0 store, D-store last (vD2)                   |  492  |  10  | sw lands at 408
   | D-store, A0 store, n-store (vD3)                        |  493  |  20  |
   | the device moved to the p + 0xB2 scope (vP)             |  492  |   8  | BYTE-IDENTICAL to vD
   | do { } while (0) round `D_800814A0 = w | 0x8000;' (vW1) |  492  |  12  | barrier beats the ref bump
   | do { } while (0) round `w = D_800814A0;' (vW2)          |  492  |   9  |
   | do { } while (0) round `D_800814A0 |= 0x8000;' (vW3)    |  494  |  18  |
   | `w = &D; n = ...; v = *w;' three statements (vJ)        |  492  |   8  | combine folds it back to vD exactly
   | D statement second, no w local (vA)                     |  494  |  20  |
   | D-first with `w = &D' + array clears (vG/vY3)           |  494  |   8  |
   | vN1  n read+store ABOVE the three clears, array clears  |  492  |  14  |
   |      6 register + 8 position; high $v0, n $v1, D $a0; .lreg 3/22, 2/6, 2/14
   | vN2  the same with CAST clears                          |  492  |  14  | BYTE-IDENTICAL to vN1
   | vSPLIT  a separate local `n2' for case 6's node pointer  |  491  |  16  |
   |      ONE WORD SHORT: the `addu $a1,$v0,$zero' copy is GONE, because a
   |      block-local destination lets combine_regs tie the test load to it
   |      and delete the copy.  THE TARGET'S NODE POINTER MUST THEREFORE BE
   |      THE FUNCTION-SCOPE `n'.  A fourth quantity cannot be bought this way
   | vN3  n RMW split, one clear between, `w = D_800814A0'
   |      moved below all three clears, cast clears           |  493  |  18  |
   |      sched1 put the `high' at position 8 instead of 1

   EVERYTHING ELSE THE FIRST PARK ESTABLISHED STILL HOLDS: the b21 donor and
   the five measured facts (the D_80176490 table named twice, the
   0x14-before-0x10 store order in case 5, the four-deep c + 0x28 chain,
   out[2] through `z', and `n->unk_1E' as the struct field -- that last one
   re-checked by agent-h363: as `*(u16 *)((u8 *)n + 0x1E) |= 0x8000' it is
   still two words longer).  The two "not levers" (&& versus nested ifs,
   0xBFFFFFFF versus ~0x40000000) are still UNPRICED on any body.

   WHAT IT IS: the actor's +0x9B seven-state machine for the three-slot carry.
   State 0 picks the slot triple out of (d + 0x46) & 0x3FFF and hands it to
   func_800A94A0; state 1 waits on func_8003F270; states 2..6 run a +0xAE
   countdown each with its own payload.  SOURCE: the landed func_b21_80175480
   in csrc/ovl_dng_b21.c (286 words), via CALLEE.txt at 13-of-19 symbols.
   OWNS TWO JUMP TABLES -- see the arm-order section above, both now verified
   by standalone compile.  dngfam: 1 member.

   DECLARATIONS
   extern u8 D_80176460[];
   extern u8 D_80176490[];
   extern u8 D_80176498[];
   extern u32 D_800814A0;
   extern s32 D_8008346C;
   extern s16 D_80083228;
   extern Unk80083462 D_80083460;
   s32 func_8003F270(void);
   u8 *func_8003DE58(u8 *, u8 *, void *, s16);
   s32 func_800A05A4(u8 *, s32, s32, s16, s32);
   s32 func_800A94A0(u8 *, u8 *, s32, u8 *);
   void func_800BB044(u8 *);
   s32 func_800A56E0(s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800A4ACC(u8 *p);
   void func_80047784(u8 *, s32, s32);
   s32 func_b29_80175858(u8 *, UnkVec *, u8 *);
   void func_b29_80171094(u8 *, UnkVec *, u8 *, u8 *);
   END DECLARATIONS
*/
void func_b29_80172FC0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    Unk8006DE24 *tbl;
    Unk80083160 *h;
    u8 *g;
    u8 *e;
    u8 *m;
    UnkNode *n;
    u8 *q;
    u8 *f;
    u8 *g2;
    s16 k;
    s16 z;
    s32 i;
    s32 x;
    s32 y;
    u32 w;
    u32 dl;
    u16 v;
    s16 out[4];

    k = 0;
    switch (p[0x9B])
    {
    case 0:
        if ((*(u32 *)(d + 0x1C) & 0x2000) != 0)
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 7:
                k = 1;
            case 3:
                g = d + 0xE;
                break;
            case 6:
                k = 1;
            case 2:
                g = d + 0xB;
                break;
            case 5:
                k = 1;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        else
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 3:
                g = d + 0xE;
                break;
            case 2:
                g = d + 0xB;
                break;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        if (g[0] != 0)
        {
            *(u16 *)(p + 0x98) &= 0xFF7F;
            if (k != 0)
            {
                m = (u8 *)D_800814A8;
                *(s32 *)(d + 0x60) = (s32)m;
                q = *(u8 **)(m - 0x14);
                d[0x72] = q[0x24];
                d[0x73] = q[0x25];
            }
            else
            {
                tbl = D_8006DE24;
                i = g[0];
                e = (u8 *)&tbl[i];
                if (e[0x12] == 2)
                {
                    m = *(u8 **)(d + 0x60);
                    if (m != NULL)
                    {
                        q = *(u8 **)(m - 0x14);
                        d[0x72] = q[0x24];
                        d[0x73] = q[0x25];
                    }
                }
                else
                {
                    *(s32 *)(d + 0x60) =
                        func_800A05A4(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A), 0x10);
                    x = *(s8 *)(d + 0x72);
                    y = *(s8 *)(d + 0x73);
                    d[0x72] = __builtin_abs(x);
                    d[0x73] = __builtin_abs(y);
                }
            }
            if (func_800A94A0(d, g, k, p + 0x98) != 0)
            {
                func_800BB044(d);
                p[0x9B] += 1;
            }
        }
        else
        {
            *(s32 *)((u8 *)b + 0x14) = 0;
            *(s32 *)((u8 *)b + 0x10) = 0;
            *(s32 *)((u8 *)b + 0xC) = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            D_8008346C = 0;
            *(u16 *)(D_800814A8 + 0xA6) -= 1;
            func_800A4ACC(d);
            d[0x6D] -= 1;
            *(void **)(p + 0x8C) = func_b29_80171094;
            d[0x73] = 0;
            d[0x72] = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        break;
    case 1:
        if (func_8003F270() != 0)
        {
            *(u16 *)(c + 0x14) |= 0x800;
            break;
        }
        *(u16 *)(c + 0x14) &= 0xF7FF;
        *(s16 *)(p + 0xAE) = 8;
        p[0x9B] += 1;
    case 2:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0)
        {
            *(u16 *)(c + 0x1E) -= 0x100;
            *(u16 *)(c + 0x1C) = *(u16 *)(c + 0x1E);
            break;
        }
        n = (UnkNode *)func_b29_80175858(p, b, c);
        *(UnkNode **)(p + 0xA0) = n;
        h = &D_80083160;
        e = ((u8 **)*(u8 **)*(u8 **)*(u8 **)(c + 0x28))
            [D_80176498[((h->unk_C8 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7]];
        *(u8 **)(c + 0x0) = e;
        *(u8 **)(c + 0x8) = *(u8 **)(e + 0x4);
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
        if (func_8003DE58(*(u8 **)(c + 0x8), c, out, 0) != NULL)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + out[0];
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + out[1];
            z = out[2];
            *(s16 *)(p + 0xB2) = z;
            *(s16 *)(p + 0x92) = (*(u16 *)((u8 *)b + 0xA) - *(u16 *)(d + 0x88)) + z / 2;
        }
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x40000000;
        *(u8 **)(c + 0x2C) = D_80176490;
        func_80047784(c, D_80176490[((h->unk_C8 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(c + 0x1E) = 0x800;
        *(u16 *)(c + 0x1C) = 0x800;
        *(s16 *)(p + 0xAE) = 8;
        p[0x9B] += 1;
        break;
    case 3:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) >= 0)
        {
            *(u16 *)(c + 0x1E) += 0x100;
            *(u16 *)(c + 0x1C) = *(u16 *)(c + 0x1E);
            *(s16 *)(p + 0x92) += (s16)*(u16 *)(p + 0xB2) >> 4;
            break;
        }
        *(s16 *)(p + 0xAE) = 4;
        *(u16 *)(p + 0x98) |= 0x80;
        p[0x9B] += 1;
        break;
    case 4:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) < 0)
        {
            *(s32 *)(p + 0xB4) = *(s32 *)(c + 0xC);
            *(s16 *)(p + 0xBA) = *(u16 *)(c + 0x10);
            *(s16 *)(p + 0xB8) = *(u16 *)(c + 0x12);
            *(u16 *)(c + 0x12) -= 0x80;
            *(s16 *)(p + 0xAE) = 9;
            p[0x9B] += 1;
        }
        break;
    case 5:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0)
        {
            *(s32 *)(d + 0x1C) |= 0x10000000;
            *(u16 *)(c + 0x14) |= 0xC;
            *(u16 *)(c + 0x10) |= 0x20;
            c[0xC] -= c[0xC] / *(s16 *)(p + 0xAE);
            c[0xD] -= c[0xD] / *(s16 *)(p + 0xAE);
            c[0xE] -= c[0xE] / *(s16 *)(p + 0xAE);
            if (*(s16 *)(p + 0xAE) == 1)
            {
                *(s16 *)(p + 0xAE) = 8;
                p[0x9B] += 1;
            }
        }
        break;
    case 6:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            break;
        }
        if (*(s32 *)(p + 0xA0) != 0)
        {
            dl = D_800814A0;
            n = *(UnkNode **)(p + 0xA0);
            ((s16 *)p)[0x56] = 0;
            ((s32 *)p)[0x29] = 0;
            ((s32 *)p)[0x24] = 0;
            v = n->unk_1E;
            D_800814A0 = dl | 0x8000;
            w = v | 0x8000;
            w++;
            w--;
            n->unk_1E = w;
            do
            {
                *(s32 *)(p + 0xA0) = 0;
            } while (0);
        }
        *(s32 *)(d + 0x1C) &= ~0x10000000;
        *(s16 *)(c + 0x12) = *(u16 *)(p + 0xB8);
        *(s32 *)(c + 0xC) = *(s32 *)(p + 0xB4);
        *(s16 *)(c + 0x10) = *(u16 *)(p + 0xBA);
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        *(u16 *)(p + 0x98) &= 0xFFF7;
        *(s32 *)(d + 0x1C) |= 0x40000000;
        f = D_80176460;
        if (*(u8 **)(c + 0x2C) != f)
        {
            *(u8 **)(c + 0x2C) = f;
            func_80047784(c, f[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        g2 = (u8 *)&D_80083460;
        if (*(u32 *)(g2 + 0xC) == 0)
        {
            *(u16 *)(g2 + 0xA) -= 1;
            *(void **)(p + 0x8C) = func_b29_80171094;
            *(u16 *)(c + 0x1E) = 0x1000;
            *(u16 *)(c + 0x1C) = 0x1000;
            func_800A4ACC(d);
            d[0x73] = 0;
            d[0x72] = 0;
            d[0x6D] -= 1;
            *(u16 *)(d + 0x46) &= 0x7FFF;
            func_800A56E0(0xB4);
        }
        break;
    }
}
