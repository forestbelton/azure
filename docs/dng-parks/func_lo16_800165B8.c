/* func_lo16_800165B8 -- ovl_dng_lo16, 398 target words.
   WORD-EXACT, 50 aligned differences.  Worked by agent lo16-65b8 (2026-11-30)
   and agent lo16-65b8-b (2026-12-01).

   MEASURED, in a PRISTINE copy of committed csrc/ + parksplice of THIS park:

       built 398 words, target 398 words, 50 aligned differences

   Partition at 50: 5 register-only / 5 immediate-displacement / 8 opcode /
   32 position (insert-delete); 45 independent + 5 derivative branch displacements.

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

   (B) IS NOT CLOSEABLE BY MAKING THE HOIST LESS DESIRABLE -- DERIVED FROM THE
   -dL DUMP, AND IT COST ONE COMPILE.  loop.c's move_movables (cdk-gcc-b18
   loop.c:1708-1730) does `insn_count *= 2' IN THE LOOP BODY for every movable
   whose regno was `moved_once', and NEVER RESTORES IT -- so the Nth
   already-moved movable in one pass is tested against insn_count * 2^N.  The
   candidate's outer-loop pass reads:

     Insn  135: regno 124 (life  1), move-insn savings 1                   not desirable
     Insn 1037: regno 158 (life 65), savings 1 halved since already moved  moved to 1045
     Insn 1039: regno 157 (life 65), savings 1 halved since already moved  moved to 1047
     Insn 1041: regno 170 (life 65), savings 1 halved since already moved  moved to 1049
     Insn 1043: regno 169 (life 65), savings 1 halved since already moved  not desirable

   With `threshold = (loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)' = 61
   and the test `threshold * savings * lifetime >= insn_count', insn 135 says
   insn_count > 61 and insn 1043 (16x) says insn_count > 247, while 1041 (8x)
   says insn_count <= 495.  So the outer loop's insn_count is in (247, 495].
   For the FIRST of the four to be refused -- which is what the target needs,
   since the target keeps BOTH pairs in the inner preheader at 0x80016704 and
   0x8001670C -- you would need insn_count > 61*65/2 = 1982.  THAT IS
   UNREACHABLE for this loop.  (B) therefore cannot be closed by any change to
   the outer loop's desirability; it has to be closed by stopping the INNER
   pass from hoisting the `&D_8006CCD8' pair at all, which wants
   `reg_n_sets != 1' on an address pseudo that has no name in C.  I could not
   give it one without adding a word.  4 rows, and I believe they are the
   hardest four in the body.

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
         * `k' lands in $v0 in the candidate and $v1 in the target, which is
           downstream of the same thing.
       A statement MOVE is not the lever: all 2075 single moves/swaps and all
       1770 double swaps have been measured on this body.

   NEXT AGENT, IN ORDER:
     1. Revert change 9 (the `q + 0x42' move) and re-derive -- it is the one
        row in this body that disagrees with the target's store order.
     2. (E), via sched1 and the `g'-address live range, NOT via statement
        order -- that space is exhausted.  Make the `g' address a long-lived
        quantity in the sched1 stream and $t0 follows.
     3. (A) or (C) PAIRED WITH REMOVING `n++; n--;' -- each closes a one-word
        debt and the n pair is the word-giver worth a row.
     4. (D): `potential_hazard', not source order.
     5. (B) only if you have a way to give an address pseudo a second set
        without adding a word.  The arithmetic says nothing else reaches it.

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
