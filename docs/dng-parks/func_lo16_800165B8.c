/* func_lo16_800165B8 -- ovl_dng_lo16, 398 target words.
   WORD-EXACT, 50 aligned differences.  Worked by agent lo16-65b8 (2026-11-30),
   agent lo16-65b8-b (2026-12-01) and agent lo16-65b8-c (2026-12-01).

   MEASURED, in a PRISTINE copy of committed csrc/ + parksplice of THIS park:

       built 398 words, target 398 words, 50 aligned differences

   Partition at 50: 5 register-only / 5 immediate-displacement / 8 opcode /
   32 position (insert-delete); 45 independent + 5 derivative branch displacements.

   --------------------------------------------------------------------------
   AGENT lo16-65b8-c, 2026-12-01.  BODY UNCHANGED AT 398/50 -- NOTHING I
   MEASURED BEAT IT.  Four results, all of them NEGATIVES WITH CAUSES, and
   three of them retire a stated mechanism in this header.

   BASELINE.  Pristine copy of committed csrc/ + parksplice of this park:
   398 words / 50 rows.  `onefunc.py' standalone reproduces 398/50 exactly at
   0.095 s a candidate.  `ovlverify' on the unit copy: target 398, candidate
   398, 322 differing (masked) -- the inflated word-vs-word figure the brief
   warns about; aligndiff's 50 is the honest one.  csrc/, include/ and splat/
   untouched.

   1. REVERTING CHANGE 9 IS A 2-ROW REGRESSION, NOT A 1-ROW ONE.  398 / 52.
      `*(s8 *)(q + 0x42) = 0;' put back above `*(u32 *)(p + 0xDC) = ...',
      i.e. the target's own store order, measures 52 against this body's 50.
      So change 9 is worth TWO rows here, not the one the header claims, and
      the "first thing to drop" advice is measured WRONG.  CHANGE 9 STAYS.
      The header's unease about it is still correct as a reading -- the body
      disagrees with `sb $zero,0x42($s3)' at 0x80016AD0 -- but the row is not
      free to give back, and reverting it did not open anything else.
      (One real fact the header missed: q and p are NOT one register in the
      target.  `sb $zero,0x42($s3)' and `sw $v1,0xDC($s5)' use DIFFERENT hard
      regs, so `q = p' survives as its own live quantity -- 0x80016688
      `addu $s3,$s5,$zero', in the delay slot of the if-test branch.)

   2. THE free-doubling RECIPE (brief, `move_movables') DOES NOT REACH THIS
      BODY, AND THE PARK'S (B) ARITHMETIC WAS WRONG IN BOTH INPUTS.
      See the rewritten (B) section below for the corrected derivation.  The
      short version: `threshold' is in [13, 22] and NOT 61; the outer loop's
      `insn_count' is 91 and NOT in (247, 495]; (B) needs THREE extra
      `moved_once' movables ahead of insn 1037, and the carrier CANNOT be a
      named C variable.  MEASURED: a duplicate `p = (u8 *)n + 0x20;' as the
      first statement of the inner `for (i = -1; i < 2; i++)' -- the shape the
      brief's recipe asks for -- is 399 / 98, and the -dL dump says exactly
      why (loop.c:794, below).

   3. (E) IS NOT A FREE SCHEDULING CHOICE -- THE SPLIT IS BOUNDED BY THE
      DEPENDENCE GRAPH, READ OFF THE sched1 DUMP.  See the rewritten (E)
      section.  All four instruction-free asm devices on `g' priced; the
      word-free one moves the allocation the RIGHT WAY ($v1 -> $a2 against the
      target's $t0) and still costs 12 rows.

   4. (A)'s TWO REACHABLE CONDITIONS ARE BOTH BYTE-IDENTICAL TO NOT TRYING.
      The header derives three cases in which the missing copy would survive
      and says all four spellings tried "cse-collapse".  Two of the three
      cases are reachable INSTRUCTION-FREE with the asm devices, which this
      park had never tried -- it only measured plain C.  Both are inert:
        `m2 = D_80083780; m = m2; __asm__("" ::"r"(m2));'
            -- condition 1, source pseudo has a second USE      398 / 50
        `m2 = D_80083780; m = m2; __asm__("" : "=r"(m) : "0"(m));'
            -- condition 2, destination has a second SET        398 / 50
        `__asm__("" : "=r"(m) : "0"(m));' alone, n pair removed 397 / 66
      The first two are BYTE-IDENTICAL to the base, verified by diffing the
      emitted `.s' and not by the score alone.  THE REASON MATTERS AND IT
      RETIRES THE HEADER'S DIAGNOSIS: the copy does not die in COMBINE, it
      dies in **cse1**, which puts `m' and `m2' in one value class and
      propagates `m2' into `m''s uses before combine or sched ever sees a
      copy.  Both asm devices act on combine/sched, so they are aimed at the
      wrong pass.  (A) needs condition 3 -- the set and the copy in DIFFERENT
      BASIC BLOCKS -- or something that blocks cse1.  Do not re-price
      conditions 1 and 2; they are closed, instruction-free, at 0 rows.

   --------------------------------------------------------------------------
   AGENT lo16-65b8-b, 2026-12-01.  WHAT I RE-RAN, WHAT MOVED, WHAT IS CLOSED.

   ALL FIVE SWEEPS ARE EMPTY ON THIS BODY AND ON BOTH 51-ROW INTERMEDIATES.
   They were re-run three times -- at 52, at 51 and at 50 rows -- because the
   park header asked for it.  Every one reported the body's own base, so none
   of the runs was contaminated:

     refsweep    2717 insertion points, "no cancelled pair helps"   (52/51/50)
     stmtsweep   2 movable assignment(s), "no safe move helps"      (52/51/50)
     widthsweep  "no width change helps"                            (52/51/50)
     partsweep   "no two locals hold the same expression"           (52/51/50)
     devsweep    one find at every base -- the SAME UB one the park already
                 rejected: `if (g) { p = (u8 *)n + 0x20; } else { same; }',
                 worth 1 row (51 at base 52, 50 at base 51, 49 at base 50).
                 `g' is still assigned only much later.  STILL REJECTED.

   stmtsweep IS STRUCTURALLY BLIND ON THIS BODY: it finds only 2 movable
   assignments out of 103 statements, because almost every statement here is a
   store through a cast pointer and its model only moves `name = <expr>;'.
   That is why the two rows below came out of a hand sweep and not out of it.

   TWO ROWS LANDED, EACH MEASURED ALONE AND TOGETHER

   8. `*(u16 *)(p + 0xA2) |= 0x10;' SWAPPED ABOVE
      `*(u32 *)((u8 *)r + 0xC) = 0x2C808080;'.   52 -> 51 alone.
      This is in cluster (D) and it is DERIVED, not swept.  The old park read
      "the target's store order is the source order" as binding here; IT IS
      NOT BINDING FOR THIS PAIR, and the target's own stream proves it.  The
      target runs
        0x80016838 lhu $v0,0xA2($s5)    <- the RMW's LOAD
        0x8001683C addu $a1,$s3,$zero
        0x80016840 sw  $v1,0xC($s6)     <- the r+0xC STORE, BETWEEN them
        0x80016844 ori $v0,$v0,0x10
        0x80016848 sh  $v0,0xA2($s5)    <- the RMW's STORE
      so sched moved the r+0xC store ACROSS the p+0xA2 load: `r' has a
      SYMBOL base (D_80082E80) and `p' a pointer base, init_alias_analysis
      disambiguates those, and therefore the RELATIVE ORDER OF THESE TWO
      STORES IS NOT RECOVERABLE FROM THE STREAM.  Swapping them moves the
      candidate's `sw v1,0xC(s6)' from stream position 157 to 162 (the target
      has it at 162) and takes (D) from 8 rows to 7.
      *** THE STORE-ORDER RULE ONLY BINDS A PAIR sched CANNOT DISAMBIGUATE --
          i.e. two pointer bases, or one base register and another derived
          from it.  q+0x5C vs r+0x1E (change 6) is that kind of pair; this
          one is not.  Check which kind you have before trusting it. ***

   9. `*(s8 *)(q + 0x42) = 0;' MOVED DOWN below `*(u32 *)(p + 0xE0) = ...'.
      52 -> 51 alone, and 50 PAIRED WITH 8.  *** THIS ONE IS A ROW I DO NOT
      TRUST AND THE NEXT AGENT SHOULD TRY REVERTING IT FIRST. ***  Unlike 8,
      `q + 0x42' and `p + 0xDC/0xE0' are two POINTER bases (q == p, two
      pseudos), so sched cannot disambiguate them and their stream order IS
      their source order -- and the target has `sb $zero,0x42($s3)' at
      0x80016AD0, BEFORE `sw $v1,0xDC($s5)' at 0x80016AD8.  So this move makes
      the source DISAGREE with the target while scoring one row better: the
      row it saves is difflib re-aligning the `lui a0' of `g' against the
      0x42 store, not a fault closed.  It is semantically identical C
      (0x41/0x42/0xDC/0xE0 are disjoint bytes of one object), it is
      word-exact, and it is in the body because 50 is the honest measurement
      of this body -- but it is the first thing to drop if a structural fix
      for (A) or (E) turns up.

   AND THE BODY AT 50 IS A LOCAL OPTIMUM OVER 2075 NEIGHBOURS: every adjacent
   statement swap and every intra-block single statement move, hill-climbed to
   exhaustion.  All 1770 PAIRS of non-overlapping adjacent swaps were measured
   too (see "two statements moved simultaneously", which stmtsweep's docstring
   names as a shape it cannot reach).

   THREE PARK CLAIMS THAT ARE WRONG ON THIS BODY -- MEASURED

   * "no x++/x-- -> 397/53".  IT IS 397/76.  The x pair is worth A WORD AND
     24 ROWS, not a word and one row.  Do not treat it as a bare word-filler.
   * "no g++/g-- -> (not recorded)".  It is 398/87 -- WORD-NEUTRAL AND WORTH
     35 ROWS.  `g++; g--;' is the single biggest lever in this body.  Both
     pairs are SATURATED: doubling or tripling either (`g++;g--;g++;g--;') is
     398/52 exactly, and wrapping either in `do { } while (0)' is WORSE
     (g: 56, x: 54).
   * `n++/n--' is the only one that is a bare word-filler: removing it is
     397/52 from the 52-row body and 397/50 from this one -- it buys the
     398th word and EXACTLY ZERO rows, at both bases.  Its whole cost in the
     stream is the one insn `addiu s7,s5,-32' at candidate position 52 (an
     `n' rematerialised from `p'), and dropping it just trades that `+' row
     for the `-' row of the word it no longer has.
     SO: ANY CHANGE THAT CLOSES (A) OR (C) -- each of which ADDS a word --
     MUST BE MEASURED WITH `n++; n--;' REMOVED, because at 398 words it
     cannot be measured at all.  THE (A) FAMILY WAS RE-MEASURED THAT WAY ON
     THIS BODY and every member still cse-collapses -- all at 397/50, i.e.
     byte-identical to not making the change:
       base, n pair removed                              397 / 50
       func_8003DB4C((int *)D_80083780, 6)               397 / 50
       n->unk_08 = (UnkVec *)D_80083780;                 397 / 50
       both of those together                            397 / 50
       a second `m = (UnkVec *)D_80083780;' before DB4C  397 / 50
       `m = D_80083780' twice, `n->unk_08 = m' after     397 / 50
       m++/m-- after `m ='                               397 / 66
       m++/m-- before the DB4C call                      397 / 66
     The old park measured these at base 53 and got 53; they are confirmed
     dead at base 50 too.  No spelling of `m' makes combine keep the copy.

   THE PAIR SITE/NAME SPACE IS ALSO EXHAUSTED.  2404 candidates: each of the
   three pairs removed and re-inserted with each of the 15 definitely-assigned
   names at each top-level statement position, with the other two kept.  No
   candidate beat the body's own base.  (refsweep only ADDS a fourth pair; it
   never re-sites an existing one, so this space was never searched before.)

   (B): THE DERIVATION, CORRECTED IN BOTH INPUTS BY AGENT lo16-65b8-c.
   loop.c's move_movables (cdk-gcc-b18 loop.c:1708-1730) does `insn_count *= 2'
   IN THE LOOP BODY for every movable whose regno was `moved_once', and NEVER
   RESTORES IT -- so the Nth already-moved movable in one pass is tested
   against insn_count * 2^N.  `insn_count *= 2' is the ONLY mutation of
   insn_count in the whole function; `already_moved[regno]' and the
   `m->forces->done' clause are the only other ways in.  The candidate's
   outer-loop pass reads:

     Loop from 104 to 331: 91 real insns.
     Insn  135: regno 124 (life  1), move-insn savings 1                   not desirable
     Insn  163: regno 128 (life  1), move-insn savings 1                   not desirable
     Insn  170: regno 132 (life  1), move-insn savings 1                   not desirable
     Insn 1037: regno 158 (life 65), savings 1 halved since already moved  moved to 1045
     Insn 1039: regno 157 (life 65), savings 1 halved since already moved  moved to 1047
     Insn 1041: regno 170 (life 65), savings 1 halved since already moved  moved to 1049
     Insn 1043: regno 169 (life 65), savings 1 halved since already moved  not desirable

   *** TWO NUMBERS IN THE OLD VERSION OF THIS SECTION WERE WRONG. ***

   `insn_count' IS THE DUMP'S OWN "N real insns".  It is the same variable:
   count_loop_regs_set fills it at loop.c:692, the dump prints it at
   loop.c:700-702, and it is passed to move_movables at loop.c:1065 with
   nothing in between.  So for this outer loop insn_count = **91**, not the
   (247, 495] the old derivation inferred.  Read it off the dump; do not
   solve for it.

   `threshold' IS IN [13, 22], NOT 61.  threshold = (loop_has_call ? 1 : 2) *
   (1 + n_non_fixed_regs) (loop.c:631), loop_has_call = 1 here, and the four
   outer verdicts pin it directly: 1037 moved at insn_count 182, 1039 at 364,
   1041 at 728 (=> threshold*65 >= 728, threshold >= 11.2), 1043 REFUSED at
   1456 (=> threshold*65 < 1456, threshold <= 22.3), and 135/163/170 refused
   at 91 (=> threshold < 91).  The tail `for (i = 0; i < 2; i++)' loop (13
   real insns, life 1 savings 1, all three moved) pins threshold >= 13.
   So threshold in [13, 22].  (The brief's "= 35 for this project" does not
   reproduce either, and 1*(1+67) is 68, not 35 -- don't take either figure
   on faith, solve the dump.)

   DO NOT USE THE `do {...i--;} while (i >= 0)' LOOP TO PIN threshold.  It
   gives a verdict pair that NO reading of loop.c:1730 explains: at 45 real
   insns, 477/493/505 (each life 2, savings 2) are MOVED and 521/533/549
   (each life 2, savings 2) are REFUSED, with no `halved' line between them,
   no `matches' anywhere in the dump, and insn_count therefore constant at 45
   across all six.  Unexplained; it is the one place the model leaks.

   WHAT THE TARGET NEEDS, AND IT IS CONFIRMED FROM THE LISTING.  All four
   insns stay in the inner preheader -- `lui $v0,%hi(D_8006CCD8)' /
   `addiu $s4,$v0,%lo' at 0x80016704/08 and `lui $v0,%hi(D_8006CCE8)' /
   `addiu $s2,$v0,%lo' at 0x8001670C/10, with the INNER loop top at
   .Llo16_80016714 and the OUTER loop top at .Llo16_8001668C.  So insn 1037,
   the FIRST of the four, must be refused: threshold*1*65 < 2^(E+1) * 91,
   where E is the number of extra `moved_once' movables ahead of it in the
   outer list.  For threshold = 13 that needs 2^(E+1) > 10.7; for threshold
   = 22, 2^(E+1) > 15.7.  Either way **E >= 3**: THREE extra doublings.

   AND THE CARRIER CANNOT BE A NAMED C VARIABLE -- THIS IS THE REAL BLOCKER
   AND IT IS WHY THE BRIEF'S free-doubling RECIPE DOES NOT TRANSFER HERE.
   loop.c:794-799 admits a movable only if ONE of:
     (a) `! maybe_never && ! loop_reg_used_before_p(...)';
     (b) the dest is NOT `REG_USERVAR_P' and not `REG_LOOP_TEST_P'
         -- i.e. it is a COMPILER TEMP;
     (c) `reg_in_basic_block_p' -- every use is in the set's own block.
   `maybe_never' is set by the FIRST label or jump in the loop body
   (loop.c:1019-1029) and this outer loop body OPENS with the
   `do { } while (func_800A4E2C(&x, &y) < 0)' loop, so (a) is dead for
   everything after it.  Every local here is read outside its block, so (c)
   is dead too.  **Only a compiler temp qualifies, and a compiler temp is
   exactly what you cannot name in C.**

   MEASURED, 399 / 98: a duplicate `p = (u8 *)n + 0x20;' written as the first
   statement of the inner `for (i = -1; i < 2; i++)' -- the brief's recipe
   verbatim, with an invariant-at-both-levels statement that already exists
   above the loop and is set once in the outer loop.  The -dL dump shows the
   inner hoist DID happen --
     Insn 209: regno 83 (life 408), global savings 1  moved to 1039
   -- and that insn 1039 is **ABSENT from the outer loop's movable list**
   (135, 163, 170, 1041, 1043, 1045, 1047).  That is loop.c:794 rejecting it
   for being a user variable past `maybe_never'.  No doubling, and the extra
   `addiu' survives cse2, so it costs the word too.  DO NOT RE-MEASURE THIS
   SHAPE WITH ANY NAMED LOCAL; the rejection is structural, not a tuning.

   ONE MORE THING THE DUMP SETTLES, so nobody reads the target's 0x8001668C
   as a doubling: the `do { } while (func_800A4E2C(...))' loop (108 -> 132,
   8 real insns) has NO movables in the candidate because `&x' and `&y' are
   set STRAIGHT INTO THE HARD REGS -- insns 116/118 are
   `(set (reg:SI 4 a0) (plus (reg:SI 30 $fp) 16))' and the same for a1/17 --
   and `may_not_optimize' is 1 for every hard reg (loop.c:694).  The target's
   `addiu $a0,$sp,0x10' at 0x8001668C with the copy at 0x800166A0 is reorg's
   delay-slot COPY of the insn before the loop top, not a loop hoist.  So
   there is no doubling to be had there in the original either.

   (B) is 4 rows and they remain the hardest four in the body.

   THE D_800DCE60[3] SPLIT IS A DEAD END -- 20 CANDIDATES.  The target's
   `D_800DCE60[3]' STORE is last in the block, in the `jal func_8009FB34'
   delay slot (`sh $a3,0x6($s0)' at 0x80016B64), while its VALUE is computed
   early (0x80016B0C..0x80016B2C).  Splitting the statement into
   `k3 = D_800DD26C[...];' + `D_800DCE60[3] = k3;' and placing the two parts
   at every pair of positions in the tail block measures 52 at best and 78 at
   worst -- AND THE STORE POSITION MAKES NO DIFFERENCE AT ALL (all five store
   positions score identically for a given value position), which says the
   compiler already puts that store where it wants it.  Do not re-measure it.

   --------------------------------------------------------------------------
   HOW THE TWO MISSING WORDS WERE FOUND -- REUSE THIS, IT IS THE CHEAPEST STEP
   IN THE WHOLE RUN.  aligndiff's "60 position rows" said nothing useful.  What
   localised everything in two commands was:

     1. The OPCODE-MAJOR HISTOGRAM of both streams (candidate minus target).
        At 396 words it read  addiu +2 / addu -5 / lbu +2 / sra -1  -- four
        localised faults netting -2.  `sra -1' pointed straight at a missing
        sign extension; `lbu +2 / addu -2' at a value re-read where the target
        keeps it.
     2. PAIRING THE `jal' INDICES of the two streams.  The running delta
        (0,0,-1,-1,+1,+1,0,-2,-2,...) brackets each fault between two calls,
        which turns a 398-word diff into four 15-word regions to read.

   WHAT LANDED THE WORDS AND THE ROWS (each measured alone, in this order)

   1. `(s16)' ON func_8009A350's THIRD ARGUMENT.  396 -> 397 words, 92 -> 88.
      The target sign-extends `i' at the call -- `sll $a2,$s1,16 /
      sra $a2,$a2,16' at 0x80016714/18 -- where the park passed it bare.  The
      unit declares `s16 func_8009A350(s16, s16, s32, u16 *);' and DO NOT TOUCH
      THAT PROTOTYPE: csrc/ovl_dng_lo16.c:1665 is a landed caller passing an
      s32.  The cast at the call site is the whole fix.

   2. CANCELLED PAIRS (refsweep) -- 397 -> 398 words, 88 -> 76.  WORD-EXACT.
      The body carries three, two of them re-sited later (see 7):
        n++/n-- before the `for (;;)'
        x++/x-- before `b = (u8 *)0x80010000;'
        g++/g-- before the second `*(u16 *)(p + 0xA2) |= 0x10;'
      ALL THREE READ A DEFINITELY-ASSIGNED NAME.  The first version of this
      body used `x++/x--' before the `for (;;)', where `x' is not yet assigned;
      re-sweeping with that pair REMOVED found `n++/n--' at the same statement,
      same rows, same 398 words, and `n' is assigned by func_8003FE78 two
      statements earlier.  If you perturb this body, re-check that gate.
      See the three corrected numbers above for what each pair is worth.

   3. `xx'/`yy' -- LOAD x AND y ONCE FOR THE func_800A2B04 BLOCK.  76 -> 73.
      The target has ONE pair of loads feeding both the r+0x24/0x25 stores and
      the call's arguments:
        lbu $v0,0x10($sp) / lbu $v1,0x11($sp) / addu $a1,$v0,$zero /
        addu $a2,$v1,$zero / sb $v0,0x24($s6) / jal / sb $v1,0x25($s6)
      `x' and `y' are address-taken (&x,&y go to func_800A4E2C), so a store
      through `r' invalidates them for cse and every read becomes a fresh
      `lbu' -- the park had FOUR.  Two plain non-address-taken locals fix it.
      The LATER `func_8009A21C(x, y, 0x300)' must keep reading `x'/`y'
      directly: the target reloads there (0x800167F8/FC).

   4. `ex'/`ey' -- SPLIT `(x << 6) + 0x20' OUT OF THE INNER ADDRESS.  73 -> 66.
      fold reassociates `(x << 6) + 0x20 + (D_8006CCD8[i & 7] << 6)' so the
      constant attaches to the LAST operand (`sll a0 / sll v0 / addiu v0,32 /
      addu'), while the target adds it to the x term:
        sll $a0,$a0,6 / addiu $a0,$a0,0x20 / sll $v0,$v0,6 / addu $a0,$a0,$v0
      Parentheses do NOT stop the reassociation; only a separate statement
      does.  `ex'/`ey' are recomputed per iteration (not hoisted) because they
      read the address-taken x,y across a call.  SEVEN ROWS.

   5. `i = 7;' MOVED BELOW func_800A2B04 (stmtsweep).  66 -> 63.
      This is really about DELAY SLOTS.  reorg's fill_slots_from_thread steals
      the join thread's first insn into each break's slot and -- the label not
      being owned by one branch -- COPIES it.  THE TARGET'S JOIN BLOCK HAS
      BOTH COPIES AND THE STRUCTURE IS NOW FULLY READ OFF THE LISTING:
        0x800167D4 addu  $a0,$fp,$zero   <- else-block fall-through
        .Llo16_800167D8: addiu $s1,$zero,0x7
        .Llo16_800167DC: lbu $v0,0x10($sp) ...
      and FOUR predecessors' slots: 0x800166B4 and 0x800166C4 hold
      `addu $a0,$fp,$zero' (both branch to .Llo16_800167D8), 0x800166D8 and
      0x800167C0 hold `addiu $s1,$zero,0x7' (both branch to .Llo16_800167DC,
      i.e. they were redirected PAST the copied `i = 7').  So in the target the
      join block is `a0 = m' FIRST, `i = 7' SECOND, then the `lbu's.  Moving
      `i = 7' back to the top of the join block on THIS body does not do it --
      stmtsweep tries exactly that move and reports no gain -- because the
      ordering inside the block is sched's, not the source's.

   6. SWAPPED `r->unk_1E/unk_1C = 0x1000' WITH `*(s32 *)(q + 0x5C/0x58) = n'.
      63 -> 55.  EIGHT ROWS, AND IT IS DERIVED, NOT SWEPT.  Two POINTER bases
      that sched cannot disambiguate keep their source order in the stream, so
      for THAT KIND OF PAIR the target's store order is the source order:
        sw $v1,0xC($s6) / sh $v0,0xA2($s5) / sw $s7,0x5C($s3) /
        sw $s7,0x58($s3) / sh $v0,0x1E($s6) / sh $v0,0x1C($s6)
      See change 8 for the limit of this rule.

   7. `*((u8 *)0x80012D6C + i)' INSTEAD OF `D_80012D6C[i]'.  55 -> 52, AND IT
      HAD TO BE MEASURED AS A PAIR.  The symbol spelling makes cc1psx
      materialise the FULL address out of the loop (`lui' + `addiu', then
      `lbu $v0,0x0($v0)'); the target keeps only the high half out of the loop
      and folds the low half into the load:
        lui $a2,%hi(D_80012D6C) ... addu $v0,$s1,$a2 /
        lbu $v0,%lo(D_80012D6C)($v0)
      The constant form is ONE WORD SHORTER, so ALONE it reads 397/53 -- a
      regression on the only metric that matters.  Re-running refsweep ON THAT
      397-word body found the cancelled pair that buys the word back.
      0x80012D6C is outside the loaded image (0x8002d000..0x8008875f), which is
      where the constant-address spelling is expected; `b = (u8 *)0x80010000'
      in this same body already does it for 0x800120A0/A2 and 0x80013714 --
      and the listing CONFIRMS that spelling is right, because the target's
      `lui $s1,%hi(D_800120A2)' feeds BOTH `lhu $v0,%lo(D_800120A2)($s1)' and
      `lhu $v0,%lo(D_800120A0)($s1)' off ONE register, which is what
      `b = 0x80010000' compiles to and not what two symbols would.
      `extern u8 D_80012D6C[];' is KEPT in the declarations as a breadcrumb so
      the symbol stays greppable -- it is no longer referenced.
      Declaring a size (`[2]', `[4]') changes nothing: 398/55 both times.

   MEASURED AND REJECTED (with the body each was measured on)

     396/92: m++/m-- after `m = (UnkVec *)D_80083780;'       397 / 99
     396/92: func_8003DB4C((int *)D_80083780, 6)             397 / 88 (identical; cse)
     396/92: `n->unk_08 = m;' moved below func_8003DB4C      397 / 91
     55:     `D_800DCE60[3] = ...' moved up after `[0]'      398 / 56
     55:     `g = (u8 *)&D_80083160;' moved down to `k ='    398 / 55 (no change)
     55:     `t = *(u16*)(b+0x20A2); k = D_800DD264[(s16)t]' 399 / 64
     53:     m++/m-- after `m = ...' (retested, paired)      397 / 69
     53:     symbol at the func_8003DB4C call instead of `m' 397 / 53 (identical; cse)
     53:     symbol at the `n->unk_08' store instead of `m'  397 / 53 (identical; cse)
     53:     `extern UnkVec D_80083780s __asm__("D_80083780");'
             plus `m = &D_80083780s;' -- the SCALAR spelling 397 / 53 (identical)
     52:     g++/g-- doubled / tripled                       398 / 52 (saturated)
     52:     x++/x-- doubled                                 398 / 52 (saturated)
     52:     do { g++; g--; } while (0)                      398 / 56
     52:     do { x++; x--; } while (0)                      398 / 54
     52:     D_800DCE60[3] split value/store, 20 placements  398 / 52 best, 78 worst
     52:     2404 pair re-sites (3 pairs x 15 names x 100 positions)  none < 52
     52:     every adjacent statement swap + intra-block move (2075)  only 8 and 9
     50:     all 4962 pairs of non-overlapping adjacent swaps (101
             swappable adjacent statement pairs, taken two at a time)
             -- exactly ONE "find", and it is the invalid control-flow one
             described below                                       none < 50
     50:     func_8009FB34's two args loaded into locals `rx'/`ry'
             early in the tail block (4 anchor positions)            398 / 58
             -- the opposite of what the target's early `lbu $a0,0x24($s6)' /
             `lbu $a1,0x25($s6)' at 0x80016AE8/AF0 looks like it wants.  All
             four anchors score the same 58, so the anchor is not the issue:
             NAMING the loads is what costs the 8 rows.
     50:     `g' declared `s16 *', `g[0x62] = k' / `(u16)g[0x63]'    398 / 50
             (identical -- the pointer's TARGET TYPE is not a lever here)
     50:     `*(u16 *)0x800120A2' / `0x800120A0' in place of `b'     398 / 83
             -- this is the measurement that PROVES `b = (u8 *)0x80010000'.
             Two separate constant addresses do NOT share a `lui'; the target
             feeds both `lhu's off one `$s1'.  Do not "simplify" `b' away.
     50:     each cancelled pair REVERSED (`n--; n++;' etc), alone and in
             all 7 combinations:  g and x reversed are 398/50 (identical);
             ANY combination containing `n--; n++;' is 397/50 -- reversing
             the n pair LOSES the 398th word, so the pair's word depends on
             the increment coming FIRST.  (And `n--' on a pointer walks
             before the object: pointer-underflow UB, so do not land it even
             if a future body wants 397 words.)
     50:     the `g = ...; g++; g--;' group RELOCATED AS A GROUP to every
             one of 114 statement boundaries in the function, INCLUDING
             inside the three loops and the if/else arms -- i.e. the
             CROSS-BLOCK move that stmtsweep's docstring names as a shape it
             cannot reach.  Same for `b = (u8 *)0x80010000;' (116 positions)
             and for `x++; x--;' (76).  306 candidates, NONE below 50; every
             position inside the tail block is exactly 50 and every position
             outside it is worse.  Those three statements are
             position-insensitive and that space is closed.
     50:     --- agent lo16-65b8-c, 2026-12-01, all against this 398/50 body ---
     50:     change 9 REVERTED (`q+0x42' store back above `p+0xDC')   398 / 52
     50:     duplicate `p = (u8 *)n + 0x20;' as first statement of the
             inner `for (i = -1; i < 2; i++)' -- the brief's
             free-doubling shape                                     399 / 98
             (no doubling: loop.c:794 rejects a USER VARIABLE past
             `maybe_never'; see the rewritten (B) section)
     50:     `__asm__("" ::"r"(g));' after `g--;'                     398 / 62
     50:     `__asm__("" : "=r"(g) : "0"(g));' after `g--;'           399 / 64
     50:     `__asm__("" ::"r"(g));' REPLACING `g++; g--;'            398 / 64
     50:     `__asm__("" ::"r"(g));' at top AND mid-block             399 / 61
     50:     `m2 = D_80083780; m = m2; __asm__("" ::"r"(m2));'        398 / 50
             (BYTE-IDENTICAL -- emitted .s diffed, not just the score)
     50:     `m2 = D_80083780; m = m2;
              __asm__("" : "=r"(m) : "0"(m));'                       398 / 50
             (BYTE-IDENTICAL, same check)
     50:     `__asm__("" : "=r"(m) : "0"(m));' after `m = ...',
             with `n++; n--;' removed                                397 / 66
     50:     SPLITTING a local into two names -- the direction partsweep does
             NOT search (it only merges, and it reports "no two locals hold
             the same expression" here, so it never looked):
               `g2 = (u8 *)&D_80083160;' for the 0xC6 read       398 / 50
               `g2' for the 0xC4 store instead                   398 / 50
               `b2 = (u8 *)0x80010000;' for the 0x20A0 read      398 / 50
               `b3' for the 0x3714 read                          398 / 50
             All four are BYTE-IDENTICAL -- cse collapses the second name
             into the first every time.  No extra word, no extra row, no
             change.  The partition space for `g' and `b' is closed in both
             directions.

   A SWEEP HAZARD THAT PRODUCED A BOGUS ROW, WRITTEN DOWN SO IT IS NOT
   REDISCOVERED: a hand double-swap sweep over "statements ending in `;'"
   reported `n++/n--' reversed + `break;' swapped with `retry:;' at 398/49.
   IT IS NOT A CANDIDATE -- swapping the label past the `break' makes
   `goto retry' LEAVE the outer `for (;;)' instead of re-running it, so the
   retry logic is gone.  `break;', `continue;', `goto X;' and `LABEL:;' all
   end in a semicolon and all change control flow when moved; any hand sweep
   over this body must exclude them.  It was the only find in 4851 pairs.

   REJECTED AS UNSAFE, NOT AS SLOW -- DO NOT RE-MEASURE IT INTO THE BODY:
     devsweep's only find, at the 66, 55, 52, 51 AND 50 bases, is
     `if (g) { p = (u8 *)n + 0x20; } else { p = (u8 *)n + 0x20; }' -- one row
     each time.  `g' is assigned only at `g = (u8 *)&D_80083160;', MUCH later,
     so the condition reads an uninitialised local.  One row, and it is
     undefined behaviour: the exact class the brief's gate 2 names.

   DO NOT TOUCH `s16 func_8009A350(s16, s16, s32, u16 *);' --
   csrc/ovl_dng_lo16.c:1665 is a landed caller passing an s32.  The `(s16)'
   cast belongs at this body's call site only.

   THE RESIDUE THAT IS LEFT, as five clusters, biggest last

   (A) rows 28/29 + 30 + 40, 4 rows, AND IT IS A ONE-WORD DEBT.  The target
       materialises `&D_80083780' into $v0 and then COPIES it:
         addiu $v0,$v0,%lo(D_80083780) / addu $fp,$v0,$zero / addu $a0,$fp,$zero
       The candidate lands the %lo addiu straight in $s8 (= $fp, the same
       register the target ends up using) and has no copy -- ONE RTL INSN
       FEWER.  So in the original, `m''s pseudo is NOT the destination of the
       `lo_sum'; it is a copy, and a copy only survives combine when the source
       pseudo has more than one use, the destination has more than one set, or
       the two are in different basic blocks.  The four spellings tried for
       those three cases are in the rejected table and all three cse-collapse.
       *** CONDITIONS 1 AND 2 ARE NOW CLOSED INSTRUCTION-FREE AND THE STATED
       CAUSE IS WRONG (agent lo16-65b8-c).  The asm devices reach both
       conditions with no instruction, and both are BYTE-IDENTICAL to the base
       (emitted `.s' diffed, not just the score):
         `m2 = D_80083780; m = m2; __asm__("" ::"r"(m2));'     398 / 50
         `m2 = D_80083780; m = m2; __asm__("" : "=r"(m) : "0"(m));'
                                                              398 / 50
         `__asm__("" : "=r"(m) : "0"(m));' alone, n pair out   397 / 66
       The copy does NOT die in combine.  It dies in **cse1**, which puts `m'
       and `m2' in one value class and propagates `m2' into `m''s uses before
       combine or sched ever sees a copy -- so every device aimed at combine
       or at sched is aimed at the wrong pass.  What is left for (A) is
       condition 3 only: the lo_sum and the copy in DIFFERENT BASIC BLOCKS,
       or something that blocks cse1 itself. ***
       NOTE the sibling `r = (UnkSlot *)D_80082E80' has NO such copy in the
       target (0x80016640/44/48), so whatever makes it is specific to `m'.
       PAIR ANY ATTEMPT WITH REMOVING `n++; n--;' (see above): that is the one
       change in this body that gives a word back AND is worth a row.

   (B) rows 52/53/54 vs 83/84, 5 rows (4 of them (B) proper, 1 the n pair).
       The candidate hoists `&D_8006CCD8' out of the OUTER `for (;;)'; the
       target hoists it only into the INNER loop's preheader, at 0x80016704/08.
       THE MECHANISM IS DERIVED AND THE LEVER IS PROVED UNREACHABLE -- see the
       loop.c:1708-1730 `insn_count *= 2' derivation above.

   (C) rows 67/72/73, 3 rows.  One more `addu $a0,$fp,$zero' duplicated into
       the delay slot of the second `bnez' (0x800166C4), where the candidate's
       reorg filled that slot from the FALL-THROUGH
       (`lui $v0,%hi(D_8008146C)') instead.  The candidate's break-3 slot then
       holds `move a0,s8' where the target has `addiu $s1,$zero,0x7'.  Change
       5's note above now carries the full four-slot structure; closing (C)
       ADDS a word, so pair it with removing `n++; n--;'.

   (D) rows ~154/155/162/165-168, 7 rows (was 8; change 8 closed one).  The
       target puts func_80094988's `lbu $a2,0x10($sp)' / `lbu $a3,0x11($sp)'
       at 154/155, the candidate at 165/166.  Same words, same store order.
       The one generalisation worth having: in BOTH (D) and (E) the target
       schedules a CALL-ARGUMENT LOAD much earlier than the candidate does
       (`lbu 0x10($sp)'/`0x11($sp)' here, `lbu 0x24($s6)'/`0x25($s6)' there),
       and in both the surrounding ALU work is identical.  Those loads are at
       priority 1 with the highest INSN_LUID in their region, so they should
       already go first; they do not, which points at `potential_hazard'
       (live `unit_n_insns' state, sched.c) rather than at the dependence
       graph or at source order.  No source-order change reached either.

   (E) rows ~296-353, ~21 rows and THE BIGGEST SINGLE CLUSTER.  The tail
       block's interleaving: same instructions, same store order, different
       schedule, and it is ONE basic block (no label between 0x80016A5C and
       0x80016B60), so it is one list-scheduling decision.  Three things
       worth knowing before spending compiles:
         * `priority = 1 + (LOADS strictly upstream in the longest producer
           chain)' -- see tools/decomp/sched.py's docstring.  An ALU chain does
           not raise it.  The sched2 dump for this block (basic block 22,
           insns 788..984, total time 72) shows priorities 1..10.
         * THE ONE STRUCTURAL TELL, AND IT IS AN ALLOCATION FACT, NOT A
           SCHEDULE ONE: the target's `g' address lives in $t0 -- a
           CALLER-saved temp -- as an adjacent `lui $t0,%hi(D_80083160)' /
           `addiu $t0,$t0,%lo' at 0x80016A68/A70, live for ~24 insns to
           `lhu $v0,0xC6($t0)' at 0x80016B30.  The candidate splits it across
           thirteen insns and TWO registers (`lui a0' at 324, `addiu v1,a0,0'
           at 337) and so the address only lives 337->346.  MIPS defines no
           REG_ALLOC_ORDER, so hard regs are handed out in ascending order:
           $t0 (reg 8) means regs 2..7 were ALL busy over that range, i.e. the
           target's `g' address is a LONG-LIVED quantity and the candidate's a
           short-lived one.  Register allocation runs on the SCHED1 stream, so
           the lever is sched1, not sched2.  Read `sched.py --sched1' for the
           block before trying anything.
         * *** THE sched1 DUMP HAS NOW BEEN READ, AND THE SPLIT IS NOT A FREE
           CHOICE -- IT IS BOUNDED BY THE DEPENDENCE GRAPH (agent
           lo16-65b8-c).  The tail block is 75 cycles in sched1.  The two
           g-address insns are 802 (`high(D_80083160)') and 809
           (`lo_sum' -> reg/v 86 = `g').  The dump reads:
             ;; ready list at T-49: 809 (1), now 809
             ;; launching 858 before 809 with no stalls at T-50
             ;; ready list at T-50: 802 (7f000001) 858 (7f000001), now 858 802
             ;; ready list at T-51 .. T-56: 802 (7f000001) still there
             ;; ready list at T-56: 802 (7f000001), now 802
           **809 is the ONLY insn in the ready list at T-49**, so it is forced
           there; it became ready at T-49 because its last consumer, insn 861
           (`sh k -> g+0xC4'), was scheduled at T-48.  802 then loses seven
           consecutive tie-breaks (T-50..T-56) and is taken at T-56.  sched
           runs BACKWARD, so that is the 13-insn / two-register split.
           CONSEQUENCE: 802's earliest schedule is bounded by 809's, and
           809's by its only two uses (`g+0xC4', `g+0xC6').  To get the
           target's shape, 809 has to sit in the ready list and LOSE for ~37
           cycles, as the target's does -- its `addiu $t0' is at block
           position 5 while its uses are at positions 43 (`sh $v1,0xC4($t0)',
           0x80016B08) and 53 (`lhu $v0,0xC6($t0)', 0x80016B30).  So the park
           is right that `g' must be long-lived; the mechanism is that 809
           must become ready EARLY (high T) and keep losing, which needs a use
           of `g' near the TOP of the block.
           ALL FOUR INSTRUCTION-FREE ASM DEVICES ON `g' PRICED, each
           word-checked:
             `__asm__("" ::"r"(g));' after `g--;' (earliest use)   398 / 62
             `__asm__("" : "=r"(g) : "0"(g));' same place          399 / 64
             pure use REPLACING `g++; g--;'                        398 / 64
             pure use at top AND mid-block (two uses)              399 / 61
           The FIRST ONE IS WORD-FREE AND IT MOVES THE ALLOCATION THE RIGHT
           WAY: `g' goes from `$v1' (reg 3) to `$a2' (reg 6) against the
           target's `$t0' (reg 8), and the `lui'->`addiu' gap closes from 13
           insns to 12.  It still costs 12 rows elsewhere.  The DIRECTION is
           confirmed and the magnitude is not reachable from that placement --
           so the next try should be a use of `g' whose sched1 position is
           higher still, or fewer competing quantities over the range, not
           another device at the same spot.  Note also that replacing
           `g++; g--;' with the pure use recovers only 23 of the pair's 35
           rows, so the pair is doing something the asm use is not. ***
         * `k' lands in $v0 in the candidate and $v1 in the target, which is
           downstream of the same thing.
       A statement MOVE is not the lever: all 2075 single moves/swaps and all
       1770 double swaps have been measured on this body.

   NEXT AGENT, IN ORDER (rewritten by agent lo16-65b8-c; the previous list's
   items 1, 2 and 3 have all now been spent and are reported above).

   WHAT IS CLOSED, SO DO NOT SPEND IT AGAIN:
     * Reverting change 9 -- measured 398/52, a 2-row regression.
     * The free-doubling / cross-loop placement shape with ANY NAMED LOCAL as
       the carrier -- rejected structurally at loop.c:794, not by tuning.
     * (A) conditions 1 and 2 (source has 2 uses / dest has 2 sets) -- both
       reachable instruction-free, both BYTE-IDENTICAL to the base.
     * The four asm devices on `g' at the top and middle of the tail block.
     * Everything in the 2026-11-30 and -12-01 tables above.

     1. (C), 3 rows, AND IT IS NOW THE BEST-SHAPED TARGET IN THE BODY.  It is
        the only cluster whose mechanism is a pass NOBODY HAS DUMPED YET
        (reorg / `fill_slots_from_thread'), it is a one-word debt that
        `n++; n--;' pays for exactly, and the target's four-slot structure is
        already fully written down under change 5.  The candidate is missing
        the SECOND duplicated `addu $a0,$fp,$zero' (target 0x800166C4) and its
        break-3 slot holds `move a0,s8' where the target has
        `addiu $s1,$zero,0x7'.  Read the `dbr' dump (dump.sh collects it) for
        which thread reorg chose for each of the three `break' branches, then
        pair whatever you change with REMOVING `n++; n--;' -- at 398 words a
        (C) fix cannot be measured at all.
     2. (A) condition 3 ONLY: get the `lo_sum' and the copy into DIFFERENT
        BASIC BLOCKS, or block cse1.  Conditions 1 and 2 are dead (above), and
        the cause is cse1 and not combine, so do not reach for a combine- or
        sched-level device.  Pair with removing `n++; n--;'.  5 rows.
     3. (E), 21 rows, via sched1 -- but with the bound now known.  809 must
        become ready EARLY and then LOSE ~37 ready-list tie-breaks.  A use of
        `g' near the block top is the right idea and the pure-input asm proved
        the direction ($v1 -> $a2 of a wanted $t0); it is not enough on its
        own.  What has NOT been tried: changing what COMPETES with 809 over
        that range, i.e. making some other tail-block quantity shorter-lived
        so the ascending-order allocation reaches reg 8.  Read the `.lreg'
        dump for the block and compute the allocno priorities before
        compiling anything.
     4. (D): `potential_hazard', not source order.  Untouched this visit.
     5. (B), 4 rows: now PROVED to need THREE extra `moved_once' movables
        ahead of insn 1037, each of which must be a COMPILER TEMP.  There is
        no C spelling for that carrier.  Treat (B) as closed unless someone
        finds a way to put a compiler temp's invariant set inside the inner
        loop -- a subexpression, not a name.

   DECLARATIONS
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_80082E80[];
   extern s16 D_80083228;
   extern u8 D_80012D6C[];
   extern s16 D_800DCE60[];
   extern s32 D_800E4938[];
   extern s32 D_800E3540;
   extern s32 D_80081484;
   extern s32 D_80081470;
   extern s8 D_80082A3B;
   extern u8 *D_800E3D18;
   extern s32 D_800E3D80[];
   extern s32 D_800E3CF8[];
   extern s32 D_800E3D48[];
   extern u8 D_800DD078[];
   extern u8 D_800DD090[];
   extern u8 D_800DD0A8[];
   extern u8 *D_800DD274[];
   extern u8 *D_800DCFB0[];
   extern u16 D_800DD264[];
   extern u16 D_800DD26C[];
   typedef struct UnkDngLo16Name13
   {
       u8 unk_00[0xD];
   } UnkDngLo16Name13;
   UnkNode *func_8003FE78(s32, UnkNode *, s16);
   s32 func_80042900(s8 *, s8);
   void func_80089AA0(u8 *, UnkVec *, u8 *);
   void func_80094988(u8 *, u8 *, s16, s16);
   void func_800489F4_4(u8 *, s32, s32, s32) __asm__("func_800489F4");
   void func_80096088(u8 *, u8 *);
   void func_800A2B04(UnkVec *, s32, s32);
   s16 func_8009FB34(u16, u16);
   void func_8009D380(void);
   UnkNode *func_800A6C00(void);
   UnkNode *func_800BC26C(void *, s16, s32, s32);
   END DECLARATIONS */
void func_lo16_800165B8(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *q;
    u8 *b;
    u8 *g;
    s32 i;
    s32 d;
    s32 v;
    s32 k;
    u8 c;
    u8 x;
    u8 y;
    u16 t;
    u8 xx;
    u8 yy;
    s32 ex;
    s32 ey;

    D_800DCF5A = 1;
    n = func_8003FE78(0, (UnkNode *)D_80083498, 0x53);
    n->unk_10 = (u32)func_80089AA0;
    func_8004491C(n, (u32)D_80045340);
    m = (UnkVec *)D_80083780;
    n->unk_08 = m;
    func_8003DB4C((int *)m, 6);
    r = (UnkSlot *)D_80082E80;
    n->unk_0C = (u32)r;
    func_8003DB4C((int *)r, 0xC);
    p = (u8 *)n + 0x20;
    D_800814A8 = (u32)p;
    D_800E3D7C = p;
    p[0x13] = 0;
    q = p;
    if ((D_80082E60.unk_16 & 1) == 0)
    {
        n++;
        n--;
        for (;;)
        {
            do
            {
            } while (func_800A4E2C(&x, &y) < 0);
            if (D_80012090 != 0)
            {
                break;
            }
            if (func_80033BC0(0x1389) != 0)
            {
                break;
            }
            if (D_8008146C != 0x1F)
            {
                break;
            }
            d = func_800BCB04((x << 6) | 0x20, (y << 6) | 0x20, -0x400);
            for (i = -1; i < 2; i++)
            {
                func_8009A350(x, y, (s16)i, &t);
                if ((t & 0x8000) != 0)
                {
                    goto retry;
                }
                ex = (x << 6) + 0x20;
                ey = (y << 6) + 0x20;
                if (abs((func_800BCB04((ex + (D_8006CCD8[i & 7] << 6)) & 0xFFE0,
                                       (ey + (D_8006CCE8[i & 7] << 6)) & 0xFFE0,
                                       -0x400) &
                         0xFF) -
                        (d & 0xFF)) >= 0x21)
                {
                    goto retry;
                }
            }
            break;
        retry:;
        }
    }
    else
    {
        x = D_80082E60.unk_10;
        y = D_80082E60.unk_12;
    }
    xx = x;
    yy = y;
    *((u8 *)r + 0x24) = xx;
    *((u8 *)r + 0x25) = yy;
    func_800A2B04(m, xx, yy);
    i = 7;
    func_8009A21C(x, y, 0x300);
    v = func_800BCB04(*(u16 *)((u8 *)m + 0x2), *(u16 *)((u8 *)m + 0x6), -0x400);
    *(s16 *)((u8 *)m + 0xA) = v;
    *(s16 *)(q + 0x88) = v;
    *(s16 *)(q + 0x8A) = v;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(u32 *)((u8 *)r + 0xC) = 0x2C808080;
    *(s32 *)(q + 0x5C) = (s32)n;
    *(s32 *)(q + 0x58) = (s32)n;
    r->unk_1E = 0x1000;
    r->unk_1C = 0x1000;
    r->unk_28 = D_80080A80;
    func_80094988(p, q, x, y);
    *(s32 *)(q + 0x14) &= 0xFFEFFFFF;
    do
    {
        func_800489F4_4((u8 *)r, D_800DD078[i], 0, 0);
        D_800E3D80[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD0A8[i], 0, 0);
        D_800E3CF8[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD090[i], 0, 0);
        D_800E3D48[i] = r->unk_08;
        i--;
    } while (i >= 0);
    D_800E3D18 = (u8 *)D_800E3CF8;
    if ((s16)func_80042900((s8 *)q, 0xA) != 0)
    {
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DD274;
        func_8003DB94((u8 *)r, (s32)D_800DD274[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
    }
    else
    {
        func_800489F4_4((u8 *)r, 0xB0, 0, 1);
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DCFB0;
    }
    *(s16 *)(p + 0x94) = -1;
    *(s16 *)(p + 0x118) = 0;
    *(s16 *)(q + 0x2A) = 0x400 - (((u16)D_80083228 + 0x100) & 0xE00);
    func_800BC26C(D_80083498, 1, (s32)((u8 *)r + 0x2C), (s32)(p + 0x2A));
    p[0x9A] = 0xFF;
    *(s32 *)(q + 0x1C) &= 0xFFEFFFFF;
    func_80096088(p, q);
    r->unk_14 |= 0x8000;
    for (i = 0; i < 2; i++)
    {
        c = *((u8 *)0x80012D6C + i);
        *(p + i + 0xFA) = c;
        if (c == 2)
        {
            *(p + i + 0xFA) = 1;
        }
    }
    x++;
    x--;
    b = (u8 *)0x80010000;
    g = (u8 *)&D_80083160;
    g++;
    g--;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x14) |= 0x4000;
    *(UnkDngLo16Name13 *)(q + 0x34) = *(UnkDngLo16Name13 *)0x8001020C;
    *(s8 *)(q + 0x41) = 0;
    *(u32 *)(p + 0xDC) = 0x2C808080;
    *(u32 *)(p + 0xE0) = 0x2C808080;
    *(s8 *)(q + 0x42) = 0;
    k = D_800DD264[(s16)(*(u16 *)(b + 0x20A2))];
    *(s16 *)(g + 0xC4) = k;
    D_800DCE60[0] = k;
    D_800DCE60[2] = 0;
    D_800DCE60[1] = *(u16 *)(g + 0xC6);
    D_800DCE60[3] = D_800DD26C[(s16)(*(u16 *)(b + 0x20A0))];
    D_800E4938[0] = 0;
    D_800E4938[1] = (s32)n;
    D_800E4938[2] = 0;
    D_80083460h[1] |= 2;
    *((u8 *)r + 0x26) = func_8009FB34(*((u8 *)r + 0x24), *((u8 *)r + 0x25));
    *(s8 *)(p + 0x9C) = -2;
    func_8009D380();
    D_800E3540 = 0;
    D_80081484 = 0;
    D_80081470 = 0;
    func_lo16_800172A0(m, D_800DCE60[3]);
    D_80082A3B = -0x24;
    if ((*(u16 *)(b + 0x3714) & 4) != 0)
    {
        func_800A6C00();
    }
}
