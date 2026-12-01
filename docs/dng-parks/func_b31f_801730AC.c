/* PARK: func_b31f_801730AC (ovl_dng_b31f) -- 849 WORDS BUILT / 849 WORDS
   TARGET / 9 ALIGNED DIFFERENCES.  WORD-EXACT.  Agent b31f-30ac, 2026-12-01.
   Reproduced from COMMITTED csrc/ by `parksplice' + `aligndiff' (849 words,
   9 aligned) and `ovlverify' (849/849, 9 differing masked).
   Previous park (2026-11-27): 854 words / 228 aligned.
   OWNS jtbl_b31f_8016A8B4 (21 words = 21 cases, bound 21, 19 distinct
   targets) -- the listing opens at `.section .rodata'.

   NO `__asm__' ANYWHERE IN THIS BODY.  The one device it uses is a
   `do { } while (0)', which is ordinary C.

   =====================================================================
   THREE CLAIMS IN THE 2026-11-27 HEADER WERE WRONG.  ONE WAS THE WHOLE
   DIAGNOSIS.  ALL THREE ARE NOW MEASURED, NOT ARGUED.
   =====================================================================
   1. "FIRST DRAFT REACHED 849/849 WORDS" was true only of a body that no
      longer existed.  The LIVE body built 854 against 849 -- five words
      LONG -- and the header's own first line said so.  The sentence reads
      as a claim of word-exactness for the live body and cost a dispatcher
      brief.  NEVER put a historical word count where it can read as the
      current one; put it in the ladder beside the body it belongs to.
   2. "THE REGISTER EXCHANGE IS DOWNSTREAM OF THE FIVE WORDS ... THE 205
      ROWS WOULD COLLAPSE WHEN THE WORDS CLOSE" is FALSE.  All five words
      closed (854 -> 849) and the exchange did not move: 228 -> 207 rows,
      p and b still swapped.  THE EXCHANGE WAS A FAULT OF ITS OWN.  What
      closed it was a FREE REFERENCE ON `p': 207 -> 22 rows in one change,
      word count unchanged.  The park said "DO NOT SWEEP THE REGISTERS";
      the registers were precisely what was left, and both sweeps that move
      reference counts found it in ROUND 0 on the word-exact body.
   3. "func_b31f_80171A10 is still an INCLUDE_ASM stub ... had NO
      declaration in scope" is stale: IT HAS LANDED, as
      `void func_b31f_80171A10(u8 *p, u32 b, s32 c, s32 d, s32 e)' -- the
      SECOND PARAMETER IS u32 where this park declared s16.  `parksplice'
      drops the park's prototype and warns.  The declaration block below no
      longer carries it, and the body measures 849/849 against the unit's
      u32 spelling, so the width changes nothing at these four call sites
      (the argument is an already-sign-extended `lh').  D_b31f_80174C6C is
      declared in the unit now too, so the park declares three externs.

   WHAT IT DOES: the +0x10 step for the actor this bank publishes off
   D_80083498 (the spawner in csrc/ovl_dng_b31f.c sets
   `n->unk_10 = (u32)func_b31f_801730AC').  It copies this bank's 32-byte
   rodata record D_b31f_8016A894 to the stack, takes the parked payload
   pointer g = D_b31f_80174CE0 + 0x20, runs func_800478B8 on the slot, then
   dispatches on the state byte p[0x9A] through a 21-case jump table.  The
   arms are a cutscene: frame counters on +0x96, dress-table publishes to
   the slot's +0x2C with func_80047784, mover updates on b->unk_00/unk_04
   from b->unk_0C/unk_10, three `func_b31f_80172CC8' bursts, four copies of
   a 20-iteration `func_b31f_80171A10' sparkle loop, and a six-way compare
   chain on +0x96 that pokes the heading g+0x2A.  The shared tail
   re-publishes the slot's facing byte when the heading's 3-bit bucket
   changed and sets or clears bit 0 of the slot's +0x14 from D_8006CCF8.

   =====================================================================
   HOW THE FIVE WORDS WERE LOCALISED: TWO COMMANDS, AND THE HISTOGRAM WAS
   THE WHOLE ANSWER
   =====================================================================
   An opcode-major histogram of both streams, candidate minus target, after
   normalising gas's aliases (`li' -> `addiu', `move' -> `addu'), read:

       lui +2    nop +3    EVERY OTHER MNEMONIC 0

   Five words, two causes, and the opcode NAMED each: two stolen `lui's (an
   empty BRANCH delay slot makes reorg steal the branch target's first insn
   and shift the branch label) and three unfilled LOAD delay slots that gas
   padded with `nop'.  Pairing the 41 `jal' indices of the two streams and
   printing the running delta gave (0, +1, +1, +1, +1, +2, +5, +5, ...),
   bracketing one fault in case 0, one between case 6's call and case 9's,
   and three between case 9's first call and case 10's -- i.e. cases 0, 9
   and 10 and nowhere else.  NO READ-THROUGH OF THE 849-WORD LISTING.
   NORMALISING THE GAS ALIASES IS NOT OPTIONAL: unnormalised the histogram
   reads `addiu -57 / li +57 / addu -52 / move +52' and buries the signal.

   =====================================================================
   THE LADDER -- EVERY CHANGE, WITH ITS NUMBER
   =====================================================================
   Cumulative, in the order applied.  `rows' is aligndiff's aligned
   differences; words are built against a 849-word target.

   | step                                                     |words|rows|
   | 0. the 2026-11-27 park body                              | 854 | 228|
   | 1. case 0:  `w = h + 1; *(u16 *)(p+0x96) = w;'            | 853 | 227|
   | 2. case 9:  the same split                               | 852 | 226|
   | 3. BOTH arms: `e = t.bb; e += a * 4;'                      | 850 | 217|
   | 4. case 9:  `a <<= 9;' hoisted above the +0x12 store      | 849 | 207| <- WORD-EXACT
   | 5. case 8/13: `do { h = *(u16 *)(p+0x9E); } while (0);'    | 849 |  20|
   | 6. cases 0+9: a FRESH local `w' for the stored h+1        | 849 |  16|
   | 7. cases 9+10: `a = ...[1]; a &= 7;' (named load temp)     | 849 |  13|
   | 8. case 8/13: the whole arm as ONE post-increment         | 849 |   9|

   Measured ALONE, each against the body it was proposed on:
   | 1 alone, on the 854 body                                 | 853 | 227|
   | 2 alone, on the 854 body                                 | 853 | 227|
   | 3 alone, on the 854 body                                 | 852 | 219|
   | 4 alone, on the 854 body                                 | 853 | 218|
   | 5 alone, on the 849/207 body                             | 849 |  20|
   | 5 REMOVED from the 849/13 body                           | 851 | 213| <- by then worth 2 WORDS too
   | 6 alone, on the 849/22 body (step 4 + `p++/--')           | 851 |  31| <- A REGRESSION THERE
   | 6 alone, on the 849/20 body (step 4 + step 5)             | 849 |  16|
   | 7 case 9 only, on the 849/16 body                        | 849 |  15|
   | 7 case 10 only, on the 849/16 body                       | 849 |  14|
   | 8 WITHOUT its do-while wrapper, on the 849/13 body        | 849 | 199| <- the pair again

   STEPS 6 AND 8 ARE THE BRIEF'S "CHANGES THAT ONLY PAY TOGETHER", TWICE.
   Step 6's two lines are 851/31 on one 849-word body and 849/16 on
   another.  Step 8 is 849/9 inside a `do { } while (0)' and 849/199
   without it, because folding the arm into one statement removes the
   statement the device used to wrap.  A sweep's or a park's negative is
   scoped to the body it was measured on and to nothing else.

   =====================================================================
   WHY EACH STEP WORKS
   =====================================================================
   1, 2 -- A STORE SPLIT FILLS A BRANCH DELAY SLOT, AND THE PASS IS REORG,
   NOT SCHED1.  The target's `sh $v1, 0x96($s1)' sits in the `bnez' delay
   slot.  reorg's backward scan CAN sink a store past the compare, but only
   if nothing between it and the branch writes the store's SOURCE register.
   Written as one statement, `*(u16 *)(p+0x96) = h + 1;' puts the addiu's
   result and the sign-extension's result in the SAME register ($v0), so
   `sll/sra/slti $v0' clobber it, reorg is blocked, and it steals
   `lui %hi(D_b31f_80174CE0)' from the branch target instead -- one extra
   word, and the branch label moves D34 -> D38, which is how you recognise
   it in the diff.  Giving the stored value its own local makes it a
   quantity that outlives the extension, it gets $v1, and the `sh' sinks.
   ONE WORD EACH AT TWO SITES.  The 2026-11-27 header's "this is a sched1
   question" named the wrong pass; it is a register-lifetime question.

   3 -- `&t.bb[a * 4]' EMITS THE INDEX FIRST; A SEPARATE STATEMENT EMITS THE
   BASE FIRST.  The target fills the `lbu 0x1(...)' load-delay slot with
   `addiu $v1, $sp, 0x18' -- the stack record's base, which depends on
   nothing.  As one array-ref expression the base address is emitted AFTER
   the `sll ..,2', so it cannot fill the slot and gas writes a `nop'.  Split
   into `e = t.bb; e += a * 4;' the base is its own insn ahead of the index
   and lands in the slot.  The same text occurs in case 9 and case 10, so
   one change is worth TWO words.
   MEASURED AND INERT (all 852/226, the fold unmoved): `e = (u8 *)&t + a *
   4;', `e = &t.bb[a << 2];', `i = a * 4; e = &t.bb[i];'.  Only the
   two-statement form moves it -- the brief's "parentheses do not stop fold,
   only a separate statement does", confirmed on a second body.

   4 -- AN IN-PLACE `a <<= 9' IS THE TARGET'S OWN REGISTER.  The target
   fills the `lhu 0x2($v1)' load-delay slot with `sll $a0, $a0, 9' -- IN
   PLACE on `a', which is dead afterwards.  `*(s16 *)(g + 0x2A) = a << 9;'
   at the end of the arm leaves the shift below the +0x12 store and the slot
   empty.  MEASURED: `a <<= 9;' above the +0xE store instead is identical
   (849/207).  A FRESH destination (`h = a << 9; ... = h;') is 849/209 --
   two rows worse, because the shift then needs a register of its own.

   5 -- A `do { } while (0)' IS WHAT CLOSES THE p/b EXCHANGE.  It weights
   every reference inside it by loop_depth (flow.c:2128), and the references
   inside are `h' and `p'.  That one extra weighted reference on `p' moves
   `allocno_compare's numerator enough to invert p and b, and 194
   register-only rows go away.  Two other devices buy the same inversion and
   are WORSE: `p++; p--;' before the `switch' is 849/22 and
   `if (p) { t = ...; } else { t = ...; }' is 849/24, both on the 849/207
   body, against this device's 849/20.  BY STEP 8 IT IS ALSO WORTH TWO
   WORDS: removing it gives 851/199, and none of the three alternatives
   substitutes (all 851/28 to 851/30 when swapped in on the 849/13 body).

   6 -- THE STORED h+1 NEEDS ITS OWN LOCAL, NOT `a'.  With `a' carrying it,
   `a' has four sets and one global register ($a0), and cases 0 and 9 emit
   `addiu $a0, $v0, 1' / `sh $a0' where the target has `addiu $v1, $v0, 1' /
   `sh $v1'.  A fresh `s32 w' is a caller-saved block quantity in each arm,
   gets $v1, and all four rows go.  MEASURED: `v' instead of `w' is 851/33;
   `i' (the sparkle-loop counter) is byte-identical to `a'.

   7 -- A NAMED LOAD TEMP TIES THE LOAD TO `a'S REGISTER.  The target has
   `lbu $a0, 0x1($v0)' then `andi $a0, $a0, 0x7' -- the load goes STRAIGHT
   into a's register and the mask is in place.  `a = ...[1] & 7;' as one
   expression loads into $v0 and masks into $a0, two registers.  Split into
   `a = ...[1]; a &= 7;' the load temp IS `a'.  3 rows across the two arms.

   8 -- A POST-INCREMENT PUTS ITS STORE BETWEEN THE ARGUMENT SETUP AND THE
   CALL, WHICH NO STATEMENT ORDER CAN DO.  THIS IS THE ONE GENERAL RESULT
   IN THIS PARK.  The target's case 8/13 reads
       lhu $v1,0x9E($s1) ; sll $v0,$v1,16 ; sra ; <v*85 chain> ;
       addiu $v1,$v1,0x1 ; jal func_800644B8 ; sh $v1,0x9E($s1) (delay)
   -- the increment is IN PLACE on h's register and sits AFTER the whole
   multiply chain, immediately before the call.  Written as two statements
   (`*(u16 *)(p+0x9E) = h + 1;' then the call) the RTL order is the source
   order, so the addiu lands right after the `lhu' and h+1 takes a register
   of its own.  THERE IS NO STATEMENT ORDER THAT PRODUCES THE TARGET,
   because the store has to sit INSIDE the next statement's expansion,
   between its argument and its call.  A post-increment does exactly that:
   `expand_expr' ENQUEUES the increment (`enqueue_insn') and `expand_call'
   flushes the queue with `emit_queue ()' after the arguments are computed
   and before the call insn.  So
       *(s32 *)(p + 0xA0) += func_800644B8((s16)(*(u16 *)(p + 0x9E))++ * 85) << 4;
   emits lhu, sll, sra, the v*85 chain, THEN the queued addiu, then the
   call -- the target, exactly, and the increment is in place because h is
   dead by then.  4 rows, and it is why `h' no longer exists in that arm.
   EVERY TWO-STATEMENT SPELLING WAS MEASURED AND NONE REACHES IT:
     `x = (s16)h * 85;' then store then `func_800644B8(x)'       847/28
     `x = (s16)h;'      then store then `func_800644B8(x * 85)'   847/28
   -- both are TWO WORDS SHORT and grow `lh +1 / sll -1' in the histogram,
   i.e. naming the extension lets combine fold `lhu;sll;sra' into one `lh'.
   A WORD COUNT THAT IMPROVES WHILE THE HISTOGRAM GROWS A NEW OPCODE CLASS
   IS A WRONG CHANGE.  Also measured: `*(u16 *)(p+0x9E) += 1;' 849/13
   (identical); `w = h + 1; ... = w;' 849/13 (identical); `a = h + 1;
   ... = a;' 849/22; `h++; ... = h; h--;' 850/30; the store swapped BELOW
   the `+=' 850/31; a do-while around the store 851/34; read and store in
   ONE do-while 851/34; a do-while around the `+=' 851/31; two nested
   do-whiles 851/31; the post-increment form with `h = ...' still read in
   its do-while above it 849/13.

   =====================================================================
   THE RESIDUE: 9 ROWS IN TWO GROUPS.  NO REGISTER IS MISPLACED ANY MORE.
   =====================================================================
   p=$s1, b=$s2, g=$s3, c=$s4, counter=$s0, hoisted 1=$s5, all as the
   target has them.  `aligndiff | grep -v "^R"' is the whole residue.

   GROUP A -- 1 row, case 9 at index 227:
       built  lbu a0,0(v0)        target  lbu $a0, 0x1($v0)
   The `+1' on a SYMBOL array is folded into the `%lo', so the address
   register already carries it; the target materialises `%lo(D_b31f_
   80174C94)' and keeps 1 as the MEM displacement.  This is the 2026-11-27
   park's fact 4, and ITS NEGATIVE FOR CASE 9 IS CONFIRMED on the
   word-exact body -- every pointer-local spelling costs more than the row
   it buys, measured against 849/13:
       `q = D_b31f_80174C94;' + `(q + i*2)[1]'              849/27
       `q = D_b31f_80174C94 + i*2;' + `q[1]'                849/26
       the same with a FRESH pointer local `f'              849/19
   In case 10 the pointer local is already in the body and that arm's
   `lbu 0x1($v1)' is CORRECT.  The asymmetry is real and measured twice.
   partsweep returns "no partition helps" on this body, which rules out the
   obvious reading (one local per arm).

   GROUP B -- 8 rows (4 `-' + 4 `+'), the four sparkle-loop call sites at
   target indices 348, 395, 538, 664.  ONE FAULT IN FOUR COPIES:
       target   andi $v0,$v0,0xFF ; ori $a3,$v0,0x80 ; lh $a1,0x2A($s3) ; jal
       built    andi v0,v0,0xff   ; lh a1,42(s3)     ; ori a3,v0,0x80   ; jal

   READ OUT OF THE `.sched2' DUMP, NOT INFERRED.  `tools/decomp/dump.sh' on
   the one-function standalone, basic block 26 (insns 736..771); the `lh
   $a1' is insn 753 and the `ori $a3' is insn 763:

       ;; insn[ 753]: priority =    1, ref_count =    2
       ;; insn[ 763]: priority =    1, ref_count =    1
       ;; ready list at T-4: 740 (1) 755 (1) 2182 (1) 757 (1) 763 (1), now 755 763 2182 757 740
       ;; ready list at T-5: 763 (1) 2182 (1) 757 (1) 740 (1) 753 (1)
       ;; blocking insn 753 for 1 cycles, now 763 2182 757 740
       ;; launching 753 before 763 with no stalls at T-6
       ;; ready list at T-6: 2182 (1) 757 (1) 740 (1) 746 (1) 753 (1), now 753 746 2182 757 740

   TWO THINGS THAT SETTLES, AND BOTH ARE NEGATIVES WITH A MECHANISM:

   (a) THE PRIORITIES TIE AT 1 AND CANNOT BE SEPARATED BY ANY SPELLING.
       `priority()' accumulates `priority(x) + insn_cost(x) - 1' over
       LOG_LINKS, so a unit-cost edge contributes NOTHING and priority is
       `1 + (LOADS strictly upstream in the longest producer chain)'.
       mips.md gives `type "load"' a ready-delay of 2 on r3000 (the
       `define_function_unit "memory"' at lines 153-157), `store' 1, and
       everything else the default 1; mips.h:3187 `ADJUST_COST' only zeroes
       ANTI and OUTPUT dependences.  Both insns sit one unit-cost edge below
       `jal func_80069EF8' (753 through the call's memory clobber, 763
       through `andi $v0' on the return value), so BOTH ARE PRIORITY 1 and
       no chain length or statement order changes that.  Raising 753 to
       priority 2 needs a LOAD strictly upstream of it inside the loop body,
       which costs an instruction the target does not have.
   (b) SO THE SORT IS DECIDED BY INSN_LUID, AND THE LUID ORDER IS THE ARG
       ORDER.  With all priorities 1 and `last_scheduled_insn' (755, the
       `sw 0x10($sp)') a producer of none of them, every candidate is class
       3 and `rank_for_schedule' falls through to
       `INSN_LUID (tmp) - INSN_LUID (tmp2)', higher LUID first.  The printed
       sort `763 2182 757 740 753' therefore says LUID(753) is the LOWEST of
       the five -- the a1 load is the FIRST arg setup in the chain, because
       `load_register_parameters' emits the register moves in ARGUMENT
       ORDER (a0, a1, a2, a3) and combine folds the `ori' into the a3 move,
       keeping it at the a3 position.  The target needs LUID(753) to be the
       HIGHEST, i.e. the a1 load emitted AFTER the a3 ori, which argument
       order forbids.
   THAT IS WHY EVERY LUID-MOVING SPELLING MEASURED INERT.  All 849/9:
   hoisting `rand()' into a local; hoisting the WHOLE
   `(rand() & 0xFF) | 0x80' into a fresh `x'; the same into `w'; the same
   plus a cancelled `w++; w--;' to give the pseudo extra uses so combine
   cannot fold the `ori' into the move.  (Into `a': 849/29.)  Hoisting the
   OTHER argument, `w = *(s16 *)(g + 0x2A);' before the call, is 855/252 --
   it makes the pseudo live across the rand call.
   ALSO NOTE `blocking insn 753 for 1 cycles': even sorted first, 753 is a
   load whose result the call needs, and the "memory" unit already carries
   755 at T-4.  So a spelling that only wins the sort may still be blocked.

   AND `.sched' (SCHED1, PRE-ALLOCATION) MAKES THE SAME DECISION, so the
   lever is not downstream of register allocation.  Same block 26, same
   insn numbers, one extra insn (759, priority 2, deleted later by the
   allocator) so the block is 13 cycles instead of 12:

       ;; ready list at T-6: 763 (1) 2182 (1) 757 (1) 740 (1) 753 (7f000001)
       ;; blocking insn 753 for 1 cycles, now 763 2182 757 740
       ;; insn 763 has a greater potential hazard, now 763 2182 757 740
       ;; launching 753 before 763 with no stalls at T-7

   AND THE BLOCKAGE, NOT THE SORT, IS THE PROXIMATE CAUSE.  `753' is sorted
   LAST among the priority-1 insns (the LUID argument above), but what
   actually moves it is `blocking insn 753 for 1 cycles': the single
   `define_function_unit "memory"' already carries `755' (the
   `sw $zero, 0x10($sp)' fifth argument) at T-5, and a load issued at T-6
   with a ready-delay of 2 would conflict with it.  THE TARGET HAS THE
   STORE AND THE LOAD ADJACENT (sw at T-4, lh at T-5, ori at T-6) -- i.e.
   the target was scheduled with the memory unit free where this body finds
   it busy, which points at the CYCLE NUMBERING of the block rather than at
   either insn.  That is the thread to pull, and it is a hazard question,
   not a statement-order question.

   AND THE CAUSAL CHAIN IS NOW COMPLETE, READ OFF THE `.sched' RTL.  The
   three insns in the block's RTL are

       (insn 753 746 763 (set (reg:SI 326)
               (sign_extend:SI (mem:HI (plus:SI (reg/v:SI 83)
                           (const_int 42))))) {extendhisi2_internal}
       (insn 763 753 755 (set (reg:SI 7 a3)
               (ior:SI (reg:SI 323) (const_int 128))) {iorsi3}
       (insn 759 755 765 (set (reg:SI 5 a1)
               (reg:SI 326)) {movsi_internal2}

   -- so the a3 value's `ior' WAS folded into its hard-register move (763
   sets $a3 directly) while THE a1 LOAD WAS NOT: it sets pseudo 326 and a
   SEPARATE move 759 copies 326 to $a1.  The chain order is 746, 753, 763,
   755, 759, 765, i.e. `755' -- the `sw $zero, 0x10($sp)' that passes the
   FIFTH argument -- SITS BETWEEN THE LOAD AND ITS MOVE.  combine cannot
   substitute a MEM across an intervening store it cannot prove does not
   alias, so the fold is refused and insn 759 exists.  759 is a copy of a
   loaded value, so `priority = 1 + loads upstream' makes it the only
   PRIORITY-2 insn in the block; it therefore wins T-4 outright, which
   pushes `755' to T-5, which leaves the single `"memory"' function unit
   busy at T-5, which is what BLOCKS the load at T-6 and hands T-6 to the
   `ori'.  The allocator then coalesces 326 into $a1 and deletes 759, so
   the insn that caused the whole reordering IS NOT IN THE FINAL STREAM --
   which is why four spellings that reason about the final stream are inert.

   WHAT I WOULD TRY NEXT ON GROUP B, in order:
   1. GET THE LOAD FOLDED INTO $a1, i.e. make insn 759 not exist.  That is
      the single root cause and everything else in this group is downstream
      of it.  It needs the `mem' to reach its hard-register move without an
      unprovable store in between.  Spellings worth one measurement each:
      make the fifth argument's value something gcc stores EARLIER or later
      in `expand_call' (it is `0' at two sites and `1' at two, so a
      constant it has to materialise first may move the `sw'); or give the
      a1 argument a form whose last insn before the move is not a MEM.
      Check `csrc/' for a landed sibling in this unit that calls
      func_b31f_80171A10 and compare ITS stream -- a five-argument call with
      a loaded second argument is the whole pattern, and the four sites here
      are the only four in this function.
   2. The permuter.  It has never been run on this body.  A 4x-replicated
      argument-order fault is the shape its object diff reads well.
      `permimport' then `permrun' then `measure_finds' -- and gate 2,
      because a moved `rand()' is semantically visible and its object diff
      is not.
   3. ACCEPT IT.  9 rows on an 849-word function, both groups derived to a
      named pass with the dump quoted, is a defensible park.  Do not spend
      another budget sweeping spellings here: refsweep, devsweep, stmtsweep,
      widthsweep and partsweep have all returned empty on this exact body,
      and the derivation above says why they had to.

   =====================================================================
   THE FIVE SWEEPS -- RE-RUN ON FOUR SUCCESSIVE WORD-EXACT BODIES
   =====================================================================
   Sweep results are a property of the body they ran on.  All five were run
   on 849/207, again on 849/16, again on 849/13, and again on 849/9, each
   with its own `AZURE_SCRATCH' so no two shared a tool directory.

   | sweep      | 849/207                  | 849/16 | 849/13 | 849/9 |
   | refsweep   | 22 rows: `p++/--' before `switch (p[0x9A])'
   |            | (also 53 rows for the same pair before `t = ...')
   |            |                          | none   | none   | none  |
   | devsweep   | 20 rows: do-while around `h = *(u16 *)(p + 0x9E);'
   |            | (also 22 rows for the do-while on case 0's counter read,
   |            |  24 rows for an `if (p)' duplicated arm)
   |            |                          | none   | none   | none  |
   | stmtsweep  | no safe move helps       | none   | none   | none  |
   | widthsweep | no width change helps    | none   | none   | none  |
   | partsweep  | no partition helps       | none   | none   | none  |
   Every run reported `base' equal to the body's own measured base, so none
   was contaminated.  THE TWO FINDS THAT MATTERED BOTH CAME FROM ROUND 0 OF
   A SWEEP RE-RUN ON A BODY THAT HAD JUST BECOME WORD-EXACT, and every sweep
   on every later body came back empty -- which is the clearest case this
   block has produced for the rule that a sweep is cheap and a stale sweep
   result is worthless.

   =====================================================================
   STRUCTURE -- ESTABLISHED, DO NOT RE-DERIVE, DO NOT "SIMPLIFY"
   =====================================================================
   frame -0x58, saves s0 s1 s2 s3 s4 s5 ra = 7.  Layout:
       0x00..0x17  outgoing args -- 0x18 because func_b31f_80171A10 takes
                   FIVE arguments (`sw ..., 0x10($sp)' at four call sites)
       0x18..0x37  the 32-byte stack record
       0x38..0x53  the seven saves
   s0 = the sparkle-loop counter (one pseudo, shared by all four copies)
   s1 = p      s2 = b      s3 = g      s4 = c
   s5 = THE CONSTANT 1, hoisted by loop.c into a callee-saved register for
        case 15's copy of the loop.  Case 16's copy needs the same 1 and
        gets $s2, because b is dead by then -- two loops, two pseudos, two
        registers, which is why the body needs a 6th callee-saved register.

   THE 32-BYTE RECORD IS UnkDngB31fName32 (already in the unit, needs no
   change).  The prologue has eight `lwl'/`lwr' pairs off D_b31f_8016A894
   and eight `swl'/`swr' pairs to $sp+0x18, i.e. 32 bytes through a type of
   ALIGNMENT 1 -- the same mechanism func_b31f_8016E138 (0xC bytes) and
   func_b31f_80171168 (0x18 bytes) already record in this unit.

   ARM ORDER, SETTLED FROM THE TABLE AND NOT FROM A WORD COUNT: the table's
   entries for cases 2 and 4 point at the DEFAULT label, so those two cases
   are ABSENT from the source.  Case 8 and case 13 point at ONE body sitting
   between case 12's and case 14's, so the source stacks `case 8:' and
   `case 13:' on a single arm written at position 13.  Source order is
   0 1 3 5 6 7 9 10 11 12 {8,13} 14 15 16 17 18 19 20.  A standalone
   `cdkgcc -S' emits the 21 `.word' entries as
       $L3 $L5 $L2 $L7 $L2 $L9 $L10 $L13 $L46 $L15 $L17 $L27 $L35 $L46
       $L47 $L49 $L56 $L64 $L71 $L74 $L76
   -- $L2 at 2 and 4 (default), $L46 at 8 and 13 (the stacked pair), 19
   distinct labels ascending, 1:1 with jtbl_b31f_8016A8B4's 21 addresses.
   THE TABLE IS STRUCTURALLY CORRECT.  (ovlverify does not measure table
   order, which is why this was measured separately.)

   FOUR OPCODE FACTS FROM THE 2026-11-27 PARK, ALL STILL LOAD-BEARING:
   1. The old-value reads are `u16' with an `(s16)' cast, NOT `*(s16 *)'.
      `h = *(s16 *)(p + 0x96)' emits ONE `lh'; the target emits `lhu' PLUS
      `sll 16'/`sra 16'.  Cost 7 words on its own and removed 11 rows.
      CONFIRMED THREE MORE TIMES HERE, each time as a trap that LOOKS like
      progress: `v = (s16)h;' split out in case 0 reads 852/235 off the 854
      body -- two words SHORTER and seven rows WORSE, histogram
      `lh +1 / sll -1' -- and both case-8/13 hoists read 847/28 the same
      way.  Watch the histogram, not the word count.
   2. The tail's index is an `s16' local (`k').  The target has
      `andi $s2, $v0, 0x7' then `addu $s0, $s2, $zero' -- two callee-saved
      registers for one value across `jal func_80047738'.  A single `s32'
      local gives one register and one `andi' and is one word short.
   3. `h' must be SPLIT from the tail's index.  Shared, the pseudo is live
      across the tail's `jal' so it is callee-saved and cases 0 and 9 emit
      `lh $s0' where the target has `lhu $v0'.  (Case 8/13 no longer reads
      `h' at all -- see step 8.)
   4. A symbol array's `+1' is a DISPLACEMENT, not part of the index -- see
      GROUP A for the re-measurement on the word-exact body.

   =====================================================================
   THINGS THE NEXT AGENT MUST NOT RE-DERIVE
   =====================================================================
   * func_b31f_80172A14 IS CALLED WITH THREE ARGUMENTS HERE and its landed
     definition in this unit takes TWO.  The unit already carries the alias
     `void func_b31f_80172A14_3(u8 *, UnkVec *, UnkSlot *)
     __asm__("func_b31f_80172A14");' and case 18 uses it.  Do not change
     the landed prototype.
   * func_b31f_80171A10 IS LANDED, `(u8 *p, u32 b, s32 c, s32 d, s32 e)'.
     Do not add a prototype for it; parksplice drops one and warns.
   * D_b31f_80174C64/6C/7C/94 are INTERIOR SYMBOLS of func_b31f_80174674,
     this unit's recovered DATA table block (docs/recovered-listings/
     README.md) -- not functions.  D_b31f_80174C6C is declared in the unit
     now, so the park declares only 64/7C/94.
   * D_b31f_8016A894 is already `const u8 [32]' in this unit ABOVE this
     function; no extern is needed and the definition MUST NOT MOVE.
   * func_80069EF8 is `rand', already `s32 rand(void);' at the top of the
     unit.
   * The magic multiply in case 8/13 is read off the shifts, not guessed:
     `sll 2; addu; sll 4; addu' is v*5 then v*5 + v*80 = v * 85 (0x55).
   * ovlverify's masked count is meaningful again now the body is 849 words
     (9 differing).  It was NOT at 854: it compares word N against target
     word N, so a length gap desynchronises the streams and it printed 789.
     aligndiff's row count is still the figure to quote.

   =====================================================================
   DECLARATIONS -- self-contained; everything not already in the unit
   =====================================================================
       extern u8 D_b31f_80174C64[];
       extern u8 D_b31f_80174C7C[];
       extern u8 D_b31f_80174C94[];
   END DECLARATIONS

   For a STANDALONE compile of this park the full set is:

       #include "common.h"
       typedef struct UnkDngB31fName32 { u8 bb[0x20]; } UnkDngB31fName32;
       s32 rand(void);
       extern s16 D_80083228;
       extern u8 *D_b31f_80174CE0;
       extern u8 D_8006CCF8[];
       extern const u8 D_b31f_8016A894[];
       extern u8 D_b31f_80174C64[];
       extern u8 D_b31f_80174C6C[];
       extern u8 D_b31f_80174C7C[];
       extern u8 D_b31f_80174C84[];
       extern u8 D_b31f_80174C8C[];
       extern u8 D_b31f_80174C94[];
       void func_800478B8(u8 *);
       void func_80047784(u8 *p, s32 b, s32 c);
       void func_80047738(u8 *, s16, s16);
       s32 func_800A56E0(s32);
       s32 func_800644B8(s32);
       void func_800419EC(u16, u32);
       void func_b31f_80172B00(u8 *p, UnkVec *b, u8 *c);
       void func_b31f_80171A10(u8 *p, u32 b, s32 c, s32 d, s32 e);
       void func_b31f_80172CC8(UnkVec *b, s16 x, s16 y, s16 z, s16 e);
       void func_b31f_80172A14_3(u8 *, UnkVec *, UnkSlot *);
       void func_b31f_80172F44(UnkVec *b, s32 x, s32 y, s32 z);
       void func_b31f_80170C3C(void);

   NOT RUN, AND NOT CLAIMED AS PASSES: `relocheck', `make check',
   `make containers', the permuter.  `ovlverify --raw' is vacuous above 0
   differing.  THE PERMUTER IS THE OBVIOUS NEXT SPEND: 9 rows in two
   independent groups, both stream-order rather than allocation, all five
   sweeps empty on this body, and the bigger group is one fault replicated
   four times. */
void func_b31f_801730AC(u8 *p, UnkVec *b, u8 *c)
{
    UnkDngB31fName32 t;
    u8 *g;
    u8 *e;
    s32 a;
    s32 h;
    s32 i;
    s16 k;
    u8 *q;
    s32 v;
    s32 w;

    t = *(UnkDngB31fName32 *)D_b31f_8016A894;
    g = D_b31f_80174CE0 + 0x20;
    func_800478B8(c);
    switch (p[0x9A])
    {
    case 0:
        h = *(u16 *)(p + 0x96);
        w = h + 1;
        *(u16 *)(p + 0x96) = w;
        if ((s16)h >= 0x1E)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0xFFF80000;
        }
        break;
    case 1:
        b->unk_00 += b->unk_0C;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x28)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 3:
        *(u16 *)(c + 0x14) &= 0xFF7F;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 5:
        *(u8 **)(c + 0x2C) = D_b31f_80174C8C;
        func_80047784(c, D_b31f_80174C8C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800A56E0(0x801);
        *(s16 *)(p + 0x96) = 0;
        p[0x9A] += 1;
        break;
    case 6:
        if (*(u16 *)(c + 0x14) & 0x6000)
        {
            p[0xB6] = 0;
            *(u16 *)(g + 0x88) = *(u16 *)((u8 *)b + 0xA);
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
                func_b31f_80172B00(p, b, c);
            }
        }
        break;
    case 7:
        *(u16 *)((u8 *)b + 0xA) -= 8;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x4)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0xA2) = 0;
            *(s16 *)(p + 0x92) = -0x20;
        }
        break;
    case 9:
        h = *(u16 *)(p + 0x96);
        w = h + 1;
        *(u16 *)(p + 0x96) = w;
        if ((s16)h >= 0x7)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            b->unk_0C = 0xFFF80000;
            *(s16 *)(p + 0xB4) = 5;
            *(s16 *)(p + 0x96) = 0x10;
            a = (D_b31f_80174C94 + *(s16 *)(p + 0xB4) * 2)[1];
            a &= 7;
            e = t.bb;
            e += a * 4;
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            a <<= 9;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            *(s16 *)(g + 0x2A) = a;
        }
        break;
    case 10:
        if (*(s16 *)(p + 0x96) <= 0)
        {
            q = D_b31f_80174C94;
            *(s16 *)(p + 0x96) = q[*(s16 *)(p + 0xB4) * 2] * 4 + 1;
            a = (q + *(s16 *)(p + 0xB4) * 2)[1];
            a &= 7;
            e = t.bb;
            e += a * 4;
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            if ((a << 9) == *(s16 *)(g + 0x2A))
            {
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
                *(u16 *)(p + 0x96) -= 1;
            }
            *(s16 *)(g + 0x2A) = a << 9;
            if (((q + *(s16 *)(p + 0xB4) * 2)[1] & 0xF8) == 0xF8)
            {
                *(s16 *)(p + 0x96) = 0x13;
                p[0x9A] += 1;
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
            }
            *(u16 *)(p + 0xB4) += 1;
        }
        else
        {
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
        }
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        break;
    case 11:
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x2E;
            p[0x9A] += 1;
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            }
        }
        break;
    case 12:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x6;
            if (*(s16 *)(g + 0x2A) < 0x800)
            {
                *(u16 *)(g + 0x2A) += 0x200;
            }
            else
            {
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
            }
        }
        if (*(s16 *)(p + 0x96) == 0x28)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0x1E)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x1D)
        {
            *(s16 *)(g + 0x2A) = 0x200;
        }
        if (*(s16 *)(p + 0x96) == 0x12)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x11)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0xA)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        break;
    case 8:
    case 13:
        do
        {
            *(s32 *)(p + 0xA0) += func_800644B8((s16)(*(u16 *)(p + 0x9E))++ * 85) << 4;
        } while (0);
        *(u16 *)((u8 *)b + 0xA) = (*(u16 *)(g + 0x88) + *(u16 *)(p + 0x92)) - *(u16 *)(p + 0xA2);
        break;
    case 14:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 15:
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x19)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = -0x10;
            *(s16 *)((u8 *)b + 0x12) = 0;
        }
        break;
    case 16:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = 4;
            *(s16 *)((u8 *)b + 0x12) = 0;
            func_b31f_80172CC8(b, -0x50, 0, -0x10, 0);
            func_b31f_80172CC8(b, -0x28, 0, -0x8, 0);
            func_b31f_80172CC8(b, -0x1C, 0, -0x1E, 0);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        if (*(s16 *)(p + 0x96) == 0x8)
        {
            func_b31f_80172CC8(b, -0x30, 0, -0xA, 1);
            func_b31f_80172CC8(b, -0x18, 0, -0x18, 1);
            func_b31f_80172CC8(b, 0, 0, -0x10, 1);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
            } while (i < 0x14);
        }
        break;
    case 17:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) < 0xE)
        {
            if ((*(s16 *)(p + 0x96) & 1) == 0)
            {
                *(u16 *)(g + 0x2A) += 0x200;
                if (*(s16 *)(g + 0x2A) >= 0x1000)
                {
                    *(u16 *)(g + 0x2A) -= 0x1000;
                }
            }
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s16 *)((u8 *)b + 0xA) < *(s16 *)(g + 0x88))
        {
            *(u16 *)((u8 *)b + 0xA) += 0x6;
        }
        if (*(s16 *)(p + 0x96) >= 0x13)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0x12) = 0;
            *(s16 *)((u8 *)b + 0xE) = 0;
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 18:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3C)
        {
            *(s16 *)(p + 0x96) = 0x4;
            p[0x9A] += 1;
            func_b31f_80172A14_3(p, b, (UnkSlot *)c);
            *(u8 **)(c + 0x2C) = D_b31f_80174C7C;
            func_80047784(c, D_b31f_80174C7C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x800);
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 19:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C84;
            func_80047784(c, D_b31f_80174C84[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 20:
        func_b31f_80170C3C();
        break;
    }
    if (D_b31f_80174CE0 != NULL)
    {
        k = ((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7;
        if (*(s16 *)(p + 0x94) != k)
        {
            func_80047738(c, (*(u8 **)(c + 0x2C))[k], *(s8 *)(c + 0x4));
            *(s16 *)(p + 0x94) = k;
        }
        if (D_8006CCF8[k])
        {
            *(u16 *)(c + 0x14) |= 0x1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
    }
}