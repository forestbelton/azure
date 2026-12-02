/* func_lo16_8001A768 -- ovl_dng_lo16, 280 target words.

   DISPATCHER, 2026-12-01: THE HARD-REGISTER DEVICE YOU LEFT TO ME IS ALREADY
   ANSWERED, AND IT IS NO.  `register s32 e __asm__("$3")' cannot work on this
   target: the clause that honours a register-asm binding sits inside
   `#ifdef SMALL_REGISTER_CLASSES', and that macro is ABSENT from
   scratch/gcc-src/cdk-gcc-b18/config/mips/ entirely (checked -- zero
   occurrences in the whole directory).  func_b27_80174BEC measured the same
   device this morning for the same reason and got nothing.  So do not spend a
   visit on it; the route is closed by the backend, not by this body.

   =====================================================================
   STATE 2026-12-02 (agent a768f, SIXTH visit): 280/280 WORD-EXACT,
   4 ALIGNED ROWS -- FROM 6.  THE FIFTH VISIT'S CLOSURE IS REFUTED.
   "6 rows is the floor for the FUNCTION, not just for this allocation"
   was wrong, and what moved it is NEITHER of the two mechanisms that
   closure bounded.  Baseline re-verified FIRST and LAST from a pristine
   splice of committed csrc/ovl_dng_lo16.c: the fifth visit's body
   280/280 words / 6 rows, this body 280/280 words / 4 rows, and
   ovlverify IN THE REAL UNIT reads 280 target / 280 candidate /
   4 differing (masked).
   =====================================================================

   THE CHANGE IS TWO EDITS: DELETE `s32 idx;' AND RENAME EVERY `idx' TO
   `e'.  A CROSS-VALUE MERGE, and nothing else in the body moved.

   WHY IT PAYS, AND IT IS NOT A QUESTION ABOUT $v1 AT ALL.  `idx'
   crosses the `func_lo16_8001ABC8' call at both of its sites, so the
   merged `e' prints `crosses 2 calls' and find_reg builds `used1' from
   `call_used_reg_set' instead of `fixed_reg_set' -- the candidate set
   stops being "every general register" and becomes THE NINE
   CALLEE-SAVED, and `e' takes $s0.  That is the whole mechanism.  `e'
   is no longer competing for $v1, so when reload's `spill_hard_reg'
   retries q3 out of `$lo' it finds $v1 free: `.greg' now prints
   ` Register 107 now in 3' where it used to print ` Register 108 now
   in 8', and words 180 and 181 come out `mflo $v1' and
   `addu $a0,$v0,$v1' -- MATCHING THE TARGET.  The fifth visit's
   fourteen-rung ladder walked `e' through eleven registers BY
   PLACEMENT and every rung was a regression of 13 to 69 rows.  This
   moves it into a different REGISTER CLASS and costs nothing.
   `Spilling reg 10' is unchanged, so $t2 is still reload's and the
   forty-odd `$t2' words still match.

   WHY IT IS LEGAL -- CHECK THIS FIRST IF THE BODY EVER MOVES, because
   an illegal merge still compiles and can measure well.  `idx' and the
   extension value are NEVER both live:
     1. the pre-loop `idx' is set at `e = (s16)(nx + ...)', read at
        `c = map[e]', at the call, and at `return e', with no write to
        `e' between them.
     2. the in-loop `idx' is set at `e = (s16)(tx + ...)', read at
        `c = map[e]', at the call, and -- along the `goto found' path
        only -- at `return e'.  `found:' has exactly ONE predecessor,
        that `goto', and only `p[0] = dir2;' sits between them.
     3. on the fall-through and `continue' paths the `idx' value is
        dead before the next iteration's `e = lx', exactly as `idx' was.
     4. the extension values are set at `e = lx' and `e = ly' and each
        is read on the NEXT line but one, with no write between.
     5. if the pre-loop `if' takes its `else', `e' is never set before
        the loop -- and nothing reads it before `e = lx'.  `found:' is
        unreachable without going through the in-loop set, and
        `recurse:' does not read `e'.

   WHAT CLOSED THIS AXIS WRONGLY, AND THE SENTENCE IS IN THIS FILE.
   The park ran its own lever `read the residue as WHICH NAMES SHARE A
   HARD REGISTER IN THE TARGET', found no two named locals sharing one,
   and concluded "this residue offers no cross-value merge candidate --
   a derivation, not a negative sweep".  The merge that pays joins
   `idx', which the target holds in $s0, to the extension value, which
   the target holds in NO REGISTER AT ALL.  A partner with no register
   in the target is INVISIBLE to that lever, so the lever could never
   see the one merge that works.  **A SHARED-REGISTER LEVER CANNOT RULE
   OUT A MERGE WHOSE PARTNER IS SPILLED, AND ON THIS PARK THE SPILLED
   PARTNER WAS THE WHOLE RESIDUE.**  No sweep in tools/decomp proposes
   a merge either: partsweep joins sites holding the SAME value.

   THE TWO-SIDED SWEEPS THE DISPATCHER ASKED FOR, AND THEY ARE ALL
   NEGATIVE: THE WORD-PAYER DOES NOT EXIST.  Every cell recorded as
   (words, rows) with the OFF-WORD ones KEPT, then paired so the two
   word gaps cancel.  Baseline canary re-confirmed per name and per 200
   to 500 compositions, never broken.
     ON THE 6-ROW BODY
       cancelled pairs   40 anchors x 28 names, 1092 of 1120 compiled,
         word histogram 272 274 278 279 280 281 282 283 284 285.
         MIN ROWS 6 == base.  NO cell beats the park at ANY word count,
         either sign.  Cheapest short cell: `lx++; lx--;' before
         `goto recurse' at 279/12.  Cheapest long cell: 281/7.
       off-word cross    59 short x 89 long = 1905 word-cancelling
         compositions, 1507 of them landed at 280 words, MIN ROWS 13.
       pure inputs       `__asm__("" ::"r"(n));' at the same 1120 cells,
         1092 compiled, MIN ROWS 4 -- and all 24 of those cells are
         PRE-LOOP reads of `e' or `t', which is devsweep's rejected
         UNDEFINED-BEHAVIOUR class found by a second device.  Still
         rejected.  `e = 0;' at the top to DEFINE that read costs the
         word and gives nothing back: 281/8, 281/6, 281/6.
       merge sweep       356 ordered same-type merges, all compiled.
         `idx' into `e' at 280/4 is the ONLY legal improvement.
         `i' into `t' measures 280/5 and is ILLEGAL -- it clobbers the
         outer loop counter.  `c' into `t' and `q0' into `tx' are legal
         and exactly inert.
     ON THE 4-ROW BODY, after the merge moved the allocation
       cancelled pairs 1053 cells, MIN 4.  pure inputs 1053 cells,
       MIN 4.  CALLEE-SAVED CLOBBERS 714 cells, MIN 4.  merge sweep
       320 pairs, nothing legal under 4.  ALL FIVE PROJECT SWEEPS
       EMPTY, each confirming base 4 rows, 280/280 words: widthsweep,
       partsweep, stmtsweep, refsweep (34 names, 3498 insertion
       points) and devsweep (47 statements, 34 names, 1645 candidates
       per round).  **devsweep's UB `if (e)' find is GONE** -- the
       merge gives `e' a definition before the loop, so the park's one
       rejected find no longer exists.
       OFF-WORD CROSS 8731 word-cancelling compositions drawn from
       BOTH sweeps, 7000 of them landed at 280 words, MIN ROWS 11.
     So the two-sided axis is now closed with BOTH SIGNS of the word
     gap measured, which is the statement the fifth visit could not
     make.  And the park moved anyway, on an axis no sweep varies.

   THE CLOBBER SWEEP GENERALISES THE FIFTH VISIT'S $fp FINDING.  It
   found `::: "fp"' recorded no conflict bit for register 30 and did
   not establish why.  Measured here at every anchor for each of
   $s0..$s7, for $fp, and for cumulative prefixes: a clobber of ONE,
   TWO or THREE callee-saved registers is INERT -- 280/4 at every
   anchor where it compiles -- while FOUR or more bites hard (284/91).
   So no single callee-saved register can be taken away from an allocno
   by an asm here, and the asymmetric-blocking route is closed for the
   whole callee-saved class, not just for $fp.

   WHAT IS LEFT: 4 ROWS, AND THEY ARE TWO FAULTS.
       R 174  lhu s0,32(sp)    against  lhu  $t2, 0x20($sp)
       R 176  addu v0,s0,a2    against  addu $v0, $t2, $a2
       R 177  lhu s0,40(sp)    against  lhu  $t2, 0x28($sp)
       R 179  addu v0,s0,a0    against  addu $v0, $t2, $a0
   One fault per extension value: `e' in $s0 where the target has
   reload's $t2.

   THE SPILL READING IS CONFIRMED, AND FROM THE TARGET STREAM THIS TIME
   RATHER THAN FROM OUR DUMP.  Every target access to 0x20 and 0x28,
   all six of them: `sh $a1,0x20($sp)' and `sh $a2,0x28($sp)' at words
   22 and 23 -- ONE store each, at function entry, from the incoming
   `x' and `y' -- and then FOUR loads, all `lhu $t2', at words 174,
   177, 253 and 266.  OUR BODY MATCHES 253 AND 266 (the recursive-call
   setup, `lhu $t2,0x20($sp)' then `sll $a1,$t2,16').  So 0x20 is lx, 0x28 is
   ly, both are single-set spilled HImode pseudos, and the target's
   `lhu $t2' at 174 and 177 are RELOADS of lx and ly into the spill
   register -- the target has NOTHING allocated to the extension value.
   Its $t2 also takes an `mflo' twice and a `lui %hi' once, 45 uses in
   all, pure reload scratch.

   AND THE SPILL IS NOW CLOSED BY ARITHMETIC RATHER THAN BY A WORD
   COUNT.  `e' crosses calls, so it spills iff all nine callee-saved
   are allocated before it.  The ten contenders on this body, with
   refs, live length and `allocno_compare' priority read off `.lreg':
       $s0  109 (e)  26 refs /  27 insns   38518
       $s1  288       9 /  18              15000
       $s2   99      21 /  88               9545
       $s3  101      14 /  70               6000
       $s4  102      11 /  73               4520
       $s5   94      17 / 160               4250
       $s6  100       8 /  72               3333
       $s7  103       7 /  52               2692
       $fp  252       8 / 132               1818
   THE BAR IS 1818 AND `e' IS AT THE TOP OF THE TEN, NOT THE BOTTOM.
   At 26 references `floor_log2(26) * 26 * 10000 / L < 1818' needs a
   LIVE LENGTH OVER 577, and the LONGEST live range anywhere in this
   function is 388 (pseudo 83, a parameter).  So the spill is out of
   reach by the formula.  The same arithmetic also says WHY the fifth
   visit's ladder bottomed out at 2532 on the unmerged body: `e' is
   reassigned on EVERY inner-loop iteration, so flow can never
   accumulate a range that spans the loop, and the only reference far
   enough away that is NOT an uninitialised read is at `found:', which
   measures 13 refs / 41 insns.  The word cost of those cells was a
   symptom, not the barrier -- which is exactly the gap the dispatcher
   suspected, and the gap turned out to be on the other side of the
   proof.

   AND THE SAME BAR CLOSES THE TWO REMAINING ROWS DIRECTLY, WHICH IS
   WHAT MAKES 4 A FLOOR CLAIM RATHER THAN A STOPPING POINT.  For words
   174 and 177 to match, the extension value must be an UNALLOCATED
   pseudo, so that reload materialises it into $t2 the way the target
   does.  Unallocated means SPILLED, and spilling needs TWO things at
   once: crossing a call, so the candidate set is the nine callee-saved
   rather than about twenty-five registers, AND a priority under 1818.
   Measured, not argued: split the extension off as `e2' and give it a
   reference after the `func_lo16_8001ABC8' call and it DOES cross one
   call -- `.lreg' prints `Register 115 used 8 times across 66 insns,
   crosses 1 call' -- and its priority is 3636, so it takes $s6 and
   does NOT spill, at 282 words / 29 rows.  At 8 references the bar
   needs a live length over 132, and the extension is confined to the
   inner loop body, whose longest block-23 range on this body is 27
   insns and whose whole span is about 70.  Hoisting `e2 = ly' to the
   top of the inner body to buy length is 282/17.  The control that
   shows both halves of the requirement are needed: pseudo 119 on that
   same body has priority 810 -- well UNDER the bar -- and still takes
   $t1, because it crosses no call.
   So: NOT buyable by placement (fifth visit's ladder, every rung a
   regression), NOT buyable by a conflict bit (the clobber sweep: one
   to three callee-saved clobbers are inert, four or more wreck it),
   and NOT buyable by priority (the length is bounded by the loop the
   value lives in).  THE DERIVED STEP, flagged as derived: that "the
   target's $t2 is reload's" rests on the target storing to 0x20 and
   0x28 exactly ONCE each, at its words 22 and 23, and loading them
   only ever with `lhu $t2'.

   RE-PRICED ON THE 4-ROW BODY, because the allocation moved:
       `t = e + q2; ty = t + q3;' cross-value merge   280/ 4  STILL
         EXACTLY INERT, as it was at 280/6.
       clobber `::: "$3"' after `e = ly'              280/11  (was 20)
       clobber `::: "$3","$8","$9"'                   280/11  (was 61)
       clobber `::: "$3".."$9"' (all seven)           280/71  (was 69)
       `e' split one-name-per-set                     280/ 7  (279/18
         on the 6-row body, so the split's word loss is gone)
       both extensions inlined as `(u16)lx + q0' and
         `(u16)ly + q2 + q3'                          281/ 9
       first extension inlined only                   279/ 9
       second extension inlined only                  281/ 9
       the two inlinings are a word-cancelling PAIR and compose to
         280/15, and `first inlined' with the 279/12 payer's partner
         cells reaches only 280/10.
       `e2' split off, given a read after the call    282/29
       `e2 = ly' hoisted to the inner body's top       282/17
       `e = 0;' at the top with no read at all         280/ 4  inert

   WHAT TO TRY NEXT, IN ORDER
     1. THE PERMUTER HAS NEVER RUN ON THIS ALLOCATION.  Its last run
        was on the 6-row body and the merge moved the register classes,
        not just the placements.  Screen every find by WORD COUNT
        first, and cluster the near-misses by region and by sign of the
        word gap -- a find that fails the word gate is still evidence.
     2. ANOTHER CROSS-VALUE MERGE WITH A SPILLED PARTNER.  The merge
        sweep covered same-type pairs among the NAMED locals only.  It
        did not cover merges that need a cast, merges of the three
        narrow locals, or a merge of a named local with a value the
        body does not name at all.  The lever is not "which names share
        a register in the target" -- that lever is what hid this find.
        It is "which of my allocnos is in the WRONG REGISTER CLASS",
        and the answer is read off `crosses N call(s)' in `.lreg'.
     3. DO NOT re-measure anything in the two-sided tables above, the
        fifth visit's ladder, or the fourth visit's counting proof.
        The seven-register requirement, the `prune_preferences' count,
        the four-pairs ordering experiment and the pass-0 determination
        are all still sound -- they were answering the question
        "which hard register does find_reg hand `e'", and the answer
        was to change the CLASS instead.

   =====================================================================
   STATE 2026-12-02 (agent a768e, FIFTH visit): 280/280 WORD-EXACT,
   6 ALIGNED ROWS, UNCHANGED.  GROUP D IS STILL CLOSED, BUT THE FOURTH
   VISIT'S PROOF WAS INCOMPLETE *AND* ITS CONCLUSION ABOUT THE TARGET
   WAS WRONG.  Baseline re-verified FIRST and LAST from a pristine
   splice of committed csrc/ovl_dng_lo16.c: aligndiff 280/280 words /
   6 rows, ovlverify 280 target / 280 candidate / 6 differing (masked).
   I STILL RECOMMEND RECORDING 6 AS FINAL -- but for a different
   reason, and the fourth visit's two readings below are RETIRED.
   =====================================================================

   WHAT THE FOURTH VISIT GOT WRONG, BOTH MEASURED THIS VISIT.

   (i) "Extra references on `e' can only RAISE a priority that is
       already rank 0 of 46, so they cannot change which register pass 0
       hands it."  FALSE, and it is the reason this visit happened.  A
       reference also lengthens the LIVE RANGE, and `allocno_compare'
       divides by it.  ONE instruction-free pure input placed deep in
       the pre-call region takes `e' from 12 refs / 5 insns (72000,
       RANK 0) to 15 refs / 35 insns (12857, RANK 11) and moves it OFF
       $v1.  The park's own "NOT RE-MEASURED, deliberately" note was
       the error; the direction was inverted.
   (ii) "`e' is an ORDINARY global allocno ... No spill story needed."
       FALSE.  **IN THE TARGET `e' HAS NO HARD REGISTER AT ALL**, and
       the compiler's own messages prove it -- see THE SPILL READING
       below.  The 280/69 seven-clobber measurement the fourth visit
       rested on does not say what it was read as saying.

   -------------------------------------------------------------------
   THE ORDER LEVER: REAL, MEASURED, AND BOUNDED.  `regs_someone_prefers'
   is NOT the only asymmetric mechanism -- ALLOCATION ORDER is a second
   one, because global.c:1197-1201 adds `best_reg' to
   `hard_reg_conflicts[j]' of every allocno j conflicting with the one
   just assigned, and global.c:940 ORs `hard_reg_conflicts' into `used1'
   -- the set PASS 1 COPIES BACK (:964), not the set it discards.  So it
   works in BOTH passes and it is not bounded at one bit.  It is still
   not enough, and here is the whole ladder.
   -------------------------------------------------------------------

   IDENTITIES ON THIS BODY (re-derive them, they move): `e' 110,
   q0 105, q1 106, q2 107, q3 108, `t' 111, `tx' 112, `ty' 113,
   D_8006CCD8 base 234, D_8006CCE8 base 253.  The priority formula
   reproduces the printed 46-allocno order position for position.
   Baseline dispositions: 110 $v1, 105 $a2, 106 $a1, 107 $a0,
   108 $lo then $t0, 112 $a2, 113 $a0, 234 $a3, 253 $fp.  ALL OF
   105/106/107/112/113/234/253 ALREADY SIT ON THEIR TARGET REGISTERS.

   Every cell from a pristine splice, standalone `onefunc', baseline
   canary 280/280 / 6 rows re-confirmed around the batch.  `e's rank is
   printed because the mechanism is "did it become late enough":

     device                                  words/rows rank refs/len/pri   e
    park body                                   280/ 6     0   12/  5/72000 $v1
    4 cancelled pairs EACH on q0,q1,q2          280/15     3   12/  5/72000 $v1
    asm(""::"r"(e)) after `ty = e+q2+q3;'       280/ 6     0   15/  6/75000 $v1
      "        after `g = gb + par*4;'          280/17     7   15/ 27/16666 $a1
      "        after `c = map[idx];'            280/13    11   15/ 34/13235 $a2
      "        before `if (c > 0 && ...)'       280/13    11   15/ 35/12857 $a2
      that + 1 cancelled pair on q0,q1,tx       280/16    13   15/ 35/12857 $a3
      that-1pair + clobber "$6","$7"            280/22    11   15/ 35/12857 $t0
      that-1pair + clobber "$6","$7","$8"       280/60    11   15/ 35/12857 $t1
      that-1pair + clobber "$6".."$9"           280/56    11   15/ 35/12857 $t2
    asm after `g[i] = 1;'   (CROSSES 1 CALL)    282/51    12   15/ 43/10465 $s2
    asm before the inner `cnt++' (1 CALL)       282/51    12   15/ 43/10465 $s2
    asm at `found:' after `p[0] = dir2;'        283/46    15   13/ 41/ 9512 $s3
    asm before `if (cnt >= 3)'    (UB READ)     283/25    26   13/152/ 2565 $fp
    asm before the `recurse' return (UB READ)   282/22    26   13/154/ 2532 $fp
    both of those two                           283/28    25   14/155/ 2709 $s7
    `e = 0;' at the top + the `cnt >= 3' read   284/30    25   14/138/ 3043 $s7

   ORDER CAN NEVER BLOCK $v1, AND THAT IS MEASURED, NOT ARGUED.  Four
   cancelled pairs each on q0/q1/q2 put all three AHEAD of `e' (ranks
   0,1,2 against `e's 3) and `e' STILL TOOK $v1 -- 280/15.  The reason
   is in the conflict lines: 105 and 106 hard-conflict {2,3,4} and 107
   hard-conflicts {2,3}, so NONE of q0/q1/q2 can ever hold $v1 however
   early it runs; 108 holds $lo at global-alloc time (reload moves it
   to a GR afterwards, far too late to block anything); and the other
   seventeen conflictors cross calls.  **NO CONFLICTOR OF `e' CAN HOLD
   $v1, so :1197 can never put bit 3 into `e's conflict set.**  Order
   supplies {4,5,6} for free and {7} only from 234, whose priority is
   1764 -- below any priority `e' can reach without crossing a call.

   -------------------------------------------------------------------
   THE SPILL READING, AND IT IS THE COMPILER'S OWN MESSAGE.  READ THIS
   BEFORE EVER TRYING TO PUT `e' IN $t2 AGAIN.
   -------------------------------------------------------------------

   The 280/56 cell above is the one that matters: `e' IS IN $t2 there,
   and q0,q1,q2,q3,t,tx,ty AND the D_8006CCE8 base are ALL on their
   target registers -- `mflo $v1' and `addu $a0,$v0,$v1' at words 180
   and 181 MATCH THE TARGET.  Yet it is 56 rows, and FORTY of them are
   one fault: every `$t2' in the function became `$t4'.

       park body `.greg':   Spilling reg 10.   Register 108 now in 8.
       280/56 cell `.greg': Spilling reg 12.   Register 108 now in 3.

   Reload takes the LOWEST UNOCCUPIED general register as its spill
   register.  In the park body that is $t2, and the park ALREADY
   MATCHES the target at the ~40 words that use it (`lhu $t2,0x30($sp)',
   `lw $t2,0x78($sp)' and so on).  **PUT ANY ALLOCNO IN $t2 AND THE
   FUNCTION LOSES ITS SPILL REGISTER.**  The target therefore has
   NOTHING allocated to $t2 -- so its `lhu $t2,0x20($sp)' at 174 and
   `lhu $t2,0x28($sp)' at 177 ARE RELOADS, and `e' has no hard register
   in the target at all.  That single reading explains ALL SIX ROWS at
   once: `e' spilled, so reload materialises each of its two sets in
   $t2 (its spill register, exactly as for the other 42 uses), and 108's
   `$lo' retry then finds $v1 free and prints `mflo $v1'.
   The fourth visit had the 280/69 measurement and read it as "the
   target's register IS reachable".  It is reachable and it is WRONG:
   the register is reachable only by making it unavailable to reload.

   -------------------------------------------------------------------
   AND THE SPILL IS OUT OF REACH TOO, which is what closes group D for
   good rather than for this allocation.
   -------------------------------------------------------------------

   `e' spills only if `find_reg' finds nothing.  With no call crossed
   `used1' starts from `fixed_reg_set', so about twenty-five registers
   would have to be blocked -- not available.  CROSSING A CALL narrows
   the candidate set to the nine callee-saved {$s0..$s7,$fp} and all
   nine are `e's conflictors, so `e' spills IFF all nine are allocated
   before it, i.e. iff `e's priority drops below 253's 1818.  The
   LOWEST priority reachable is 2532 (13 refs / 154 insns -- the whole
   post-loop tail), and the ladder shows the cost: every cell that
   extends `e' past the inner loop is 282-284 words, because holding
   the value to the tail costs words the target does not spend.  The
   two cells that get closest (2565 and 2532) also read an
   UNINITIALISED `e' -- the same UB class as devsweep's rejected find --
   and they still land in $fp, one register short of nothing.
   THE ONE REMAINING ASYMMETRIC MOVE IS INERT ON THIS COMPILER:
   blocking $fp with an instruction-free clobber so that 253 takes it
   AFTER `e'.  `::: "fp"', `::: "$fp"' and `::: "$30"' all COMPILE --
   so the name decodes, and `::: "s8"' is rejected as unknown, which is
   the control -- but NONE of the three records a conflict bit for
   register 30.  The control that shows the position is fine:
   `::: "$24"' at the same point puts 24 into 253's conflict line.  So
   register 30 cannot be taken away from an allocno by an asm here;
   I did not establish why and did not need to.

   SO THE EXTENDED CLOSURE, COVERING BOTH ASYMMETRIC MECHANISMS:
     * `regs_someone_prefers' (pass 0 only): at most one bit, by the
       fourth visit's count over `prune_preferences'.  Moot now.
     * ALLOCATION ORDER (:1197, both passes): supplies {4,5,6} free,
       {7} only from an allocno `e' can never outrank, and {3} NEVER.
       Measured: the best it reaches is $a3, and every rung is a
       regression (15, 17, 13, 16 rows).
     * AND THE DESTINATION IS WRONG ANYWAY: $t2 must stay EMPTY for
       reload, so no allocno may hold it.  `e' must be SPILLED, and a
       spill costs 2-4 words in every spelling that can produce one.
   **GROUP D IS CLOSED.  6 ROWS IS THE FLOOR, AND NOT ONLY FOR THIS
   ALLOCATION.**  No code change by agent a768e.
   **REFUTED 2026-12-02 BY AGENT a768f AT 280/4.  Both bounded
   mechanisms are real and both are beside the point: the merge
   changes which REGISTER CLASS `e' is allocated from.  Read the top
   of this file.**

   =====================================================================
   STATE 2026-12-01 (agent a768d, FOURTH visit): 280/280 WORD-EXACT,
   6 ALIGNED ROWS, UNCHANGED.  GROUP D -- THE LAST 6 ROWS -- IS NOW
   CLOSED BY PROOF, and the proof is a COUNTING argument over
   `regs_someone_prefers' that the compiler's own dumps settle outright.
   Baseline re-verified FIRST from a pristine splice of committed
   csrc/ovl_dng_lo16.c: aligndiff 280/280 words / 6 rows, ovlverify
   280/280 words / 6 differing.  I RECOMMEND RECORDING 6 AS FINAL.
   =====================================================================

   WHICH find_reg PASS CHOSE $v1 -- IT IS PASS 0, SO THE PREFERS ROUTE
   WAS GENUINELY LIVE.  The dispatcher was right to make this the first
   question: pass 1 does `COPY_HARD_REG_SET (used, used1)' at
   global.c:966 and throws BOTH the `~regs_used_so_far' and the
   `regs_someone_prefers' terms away, and it runs ONLY if pass 0 found
   nothing -- so if pass 1 had made the choice the route would be
   vacuous.  Settled from the dumps rather than by argument:

     * `.lreg' flow info for `e':
           Register 110 used 12 times across 5 insns in block 23;
           dies in 2 places; GR_REGS or none.
       There is NO `crosses N call(s)' CLAUSE, so
       allocno_calls_crossed[110] == 0 and find_reg builds `used1' from
       `fixed_reg_set', not from `call_used_reg_set'.  $v1 is therefore a
       legal candidate in BOTH passes.  (That `e' ends up in $v1 -- a
       call-used register -- is itself proof of the same thing: had the
       count been non-zero, $v1 would sit in `used1' in both passes and
       `e' could never hold it.)
     * `regs_used_so_far' is seeded with every `call_used_regs[i]' at
       global.c:353, and $v1 is call-used, so pass 0's
       `IOR_COMPL (used, regs_used_so_far)' term does not exclude it.
     * `regs_someone_prefers[110]' is EMPTY.  `.greg' prints exactly
       three preference lines on this body -- `;; 93 preferences: 3',
       `;; 95 preferences: 5', `;; 96 preferences: 6' -- and none of
       93/95/96 appears in `;; 110 conflicts:'.  (preferences ==
       full_preferences for single-word modes, as the park already
       recorded.)

   So pass 0 reaches regno 3, finds it free, and breaks.  PASS 1 NEVER
   RAN, and populating `regs_someone_prefers[110]' WOULD have moved `e'.

   AND HERE IS WHY IT STILL CANNOT REACH $t2.  MIPS defines no
   REG_ALLOC_ORDER, so both passes scan ASCENDING regno, and
   hard_reg_conflicts[110] is only {$v0, $sp}.  For `e' to pick $t2
   (hard reg 10) the pass-0 `used' set must contain ALL SEVEN of
   $v1(3), $a0(4), $a1(5), $a2(6), $a3(7), $t0(8), $t1(9).  MEASURED
   this visit from a pristine splice, with instruction-free clobber-only
   asms placed after `e = ly;' -- and the third row is the end-to-end
   confirmation that the model is right:

       __asm__("" ::: "$3")                     280 / 20   e -> $a0
       __asm__("" ::: "$3","$8","$9")           280 / 61   e -> $a0
       __asm__("" ::: "$3","$4","$5","$6",
                      "$7","$8","$9")           280 / 69   e -> $t2,
         and words 174 AND 177 MATCH THE TARGET EXACTLY -- they drop out
         of the diff as `lhu $t2,0x20($sp)' and `lhu $t2,0x28($sp)' --
         with the q-cluster scattered to $t3/$t4/$t5/$s0 instead.

   So the target's register IS reachable, and ONLY by blocking all
   seven.  **AND REACHING IT IS A 40-ROW MISTAKE -- SEE THE SPILL
   READING AT THE TOP OF THIS FILE.  $t2 IS RELOAD'S SPILL REGISTER AND
   MUST STAY EMPTY.**  The seven split in two, and the second group is
   impossible:

   (1) $v1, $t0, $t1 ARE blockable by a hard conflict, and harmlessly:
       nothing overlapping `e' wants $t0 or $t1.  The 280/61 row is the
       proof that this is harmless BUT USELESS -- `e' simply takes $a0.
   (2) $a0, $a1, $a2, $a3 ARE NOT.  A hard-register clobber is
       SYMMETRIC: it conflicts with every pseudo live at that point, and
       q2($a0), q1($a1), q0 and tx($a2), and the D_8006CCD8 base($a3)
       are ALL live across BOTH of `e's ranges.  `e' is live 414-417 and
       419-425; q0 dies at 417, q1 at 422, q2 at 425, and 217/234/253
       run the whole loop body.  THERE IS NO POINT IN THE FUNCTION WHERE
       `e' IS LIVE AND q2 AND THE BASE ARE NOT.  280/69 is what blocking
       them costs.

   THE ONLY ASYMMETRIC MECHANISM IS `regs_someone_prefers' -- it is
   consulted in pass 0 only and it steers nobody but `e' -- AND IT CAN
   SUPPLY AT MOST ONE OF THE FOUR.  **WRONG: ALLOCATION ORDER IS A
   SECOND ONE AND IT IS NOT BOUNDED AT ONE BIT (global.c:1197-1201,
   effective in BOTH passes).  The count below is correct and it is not
   the whole story -- read the fifth visit's ladder at the top.**
   `prune_preferences' (global.c:836)
   builds it as the union of `hard_reg_full_preferences' over `e's
   LOWER-PRIORITY CONFLICTING allocnos, after pruning each one with

       temp = hard_reg_conflicts[j]
            | (allocno_calls_crossed[j] ? call_used_reg_set : fixed_reg_set)
            | ~reg_class_contents[reg_preferred_class (j)]

   and `e' conflicts with 22 allocnos.  Read the `crosses N call(s)' and
   `pref' clauses straight off `.lreg':

     * SEVENTEEN of the 22 CROSS CALLS -- 80, 83, 89, 90, 91, 92, 94,
       99, 100, 101, 102, 103, 104, 217, 224, 234, 253 -- so
       `call_used_reg_set' is ORed in and EVERY ONE of bits 3..9 is
       pruned from them.  That includes BOTH $a3 holders: 217 prints
       `crosses 2 calls' and 234 prints `crosses 1 call'.
     * FOUR of the remaining five are the product locals, and all four
       print `pref LO_REG, else GR_REGS':
           Register 105 used 6 times across 17 insns in block 23; pref LO_REG
           Register 106 used 6 times across 11 insns in block 23; pref LO_REG
           Register 107 used 6 times across  9 insns in block 23; pref LO_REG
           Register 108 used 6 times across  7 insns in block 23; pref LO_REG
       `reg_preferred_class' is LO_REG, so `~reg_class_contents[LO_REG]'
       prunes EVERY GENERAL-REGISTER BIT out of q0..q3's preference
       sets.  They can only ever carry $lo (65) -- which is exactly the
       `pref LO_REG' story the previous visit found for q3, now read as
       what it also DENIES.
     * That leaves EXACTLY ONE conflictor able to carry a surviving
       general-register preference: 112 (`tx'), `used 9 times across 26
       insns; GR_REGS or none', no `crosses' clause, rank 13 against
       `e's rank 0.  SImode, so full_preferences == preferences: ONE
       BIT.  And it would not even be free -- find_reg's `no_prefs'
       override (global.c:1035) replaces best_reg with a same-class
       PREFERRED register, so a preference for $a3 on `tx' moves `tx'
       off $a2 and breaks word 178.

   MAXIMUM BLOCKABLE: {$v1, $t0, $t1} by clobber, PLUS one bit from
   `tx' = FOUR.  REQUIRED: SEVEN.
   **GROUP D IS CLOSED.  `e' CANNOT REACH $t2.**

   WHAT THIS RETIRES, AND IT IS NOT WHAT THE PARK EXPECTED.  The whole
   `find a $v1 local-alloc holder and build a carrier to it' route is
   dead -- but NOT for the reason the park gave.  $v1 LOCAL-ALLOC
   HOLDERS ARE PLENTIFUL: `.lreg' lists FOURTEEN (`;; Register N in 3.'
   for 114, 123, 133, 157, 158, 184, 186, 188, 197, 221, 230, 245, 265
   and 288).  So "pseudo 109 (`f') was that pseudo and this visit's
   device moved it to $v0, so a new $v1 holder has to be found first"
   was NEVER the obstacle; a carrier was always buildable.  The obstacle
   is that a $v1 preference ALONE sends `e' to $a0 (measured 280/20),
   and the other four bits cannot be created at all.

   A NOTE ON READING A RESIDUE LIKE THIS ONE.  Two readings of the
   target's `lhu $t2,0x20($sp)' were entertained and BOTH are wrong, so
   do not re-derive them: (i) that `e' is SPILLED in the target and $t2
   is the reload register -- $t2 IS the reload spill register for the
   other 42 of its 46 uses in the target, and a spilled SImode `e' would
   fit the frame's free word at 0x4C without growing it, so the frame
   does not refute it -- and (ii) that reload spills $v1 instead.  The
   280/69 measurement settles it the other way: `e' is an ORDINARY
   global allocno and blocking its first seven candidate registers puts
   it in $t2 and makes those exact words match.  No spill story needed.
   **READING (i) IS RIGHT AFTER ALL AND THIS PARAGRAPH IS RETIRED.  The
   fifth visit measured `Spilling reg 10' -> `Spilling reg 12' the
   moment an allocno takes $t2, and the target spends $t2 as its spill
   register at ~40 words this park already matches.  `e' IS SPILLED IN
   THE TARGET.  See the top of this file; the spill is also out of
   reach, so the conclusion does not change.**

   =====================================================================
   STATE 2026-12-01 (agent a768c, third visit): WORD-EXACT, 280/280
   words, 6 ALIGNED ROWS -- from 14.  Verified by splicing THIS park
   into a pristine copy of committed csrc/ovl_dng_lo16.c.  aligndiff and
   ovlverify now AGREE: 280/280 words, 6 differing, 6 aligned rows.
   The ONLY residue left is the old GROUP D.  The old GROUP B (8 rows)
   is closed outright and the 6-row prologue displacement that closing
   it created is closed too.
   =====================================================================

   THE TWO CHANGES ONLY PAY TOGETHER, AND THAT IS THE HEADLINE.  The
   honest split, each measured alone from a pristine splice:

       the two block-13 asms alone              280 / 12   (worth 2)
       `d++; d--;' in the prologue alone        280 / 14   (worth 0)
       BOTH                                     280 /  6   (worth 8)

   The cancelled pair is EXACTLY INERT on the park's old 14-row body --
   which is why the previous visit's COMPLETE refsweep at 14 rows came
   back empty, and why re-running refsweep after a change that moves the
   allocation is not optional.  refsweep on the 12-row body found it in
   round 0, first try, out of 3549 insertion points.

   WHAT THIS VISIT CHANGED, AND IT CLOSED THE OLD GROUP B OUTRIGHT

   The whole of the old GROUP B -- 8 rows, words 86..95, the $v0/$v1
   exchange on the D_8001F6A4 base against the `p[0] >> 1' chain -- is
   GONE, and it went by the park's own arithmetic rather than against it.
   The park said Q_B needs 8 references to outrank Q_A.  Give it exactly
   8 and it wins:

       f = D_8001F6A4;
       d = p[0];
       __asm__("");
       __asm__("" ::"r"(f), "r"(f), "r"(f), "r"(f));
       f[d >> 1] = 1;

   Both asms are INSTRUCTION-FREE, so this lands under forest's
   2026-11-30 ruling without a decision.  Each does a different job and
   NEITHER WORKS WITHOUT THE OTHER:

   (1) THE FOUR-INPUT PURE INPUT IS THE ONLY THING THAT ADDS A REFERENCE
       TO Q_B.  Q_B is the quantity {the `high' of D_8001F6A4, `f' the
       `lo_sum'}: 2 refs each, 4 in all, span 14, QTY_CMP_PRI 5714
       against Q_A's 15000.  Four extra uses of `f' in ONE asm take it to
       8 refs and 3*8*10000/14 = 17142 > 15000, block_alloc allocates it
       first, it takes $v0, and the target's whole block-13 assignment
       falls out -- base in $v0, chain in $v1, the constant 1 reusing
       $v0.  The count is a THRESHOLD, not a gradient: 4 inputs is the
       minimum that reaches 8 refs and 5 inputs measures identically.
       It must be ONE asm with four operands.  FOUR SEPARATE one-input
       asms measure 280/14 -- no flip at all.
   (2) THE BARE `__asm__("")' IMMEDIATELY ABOVE IT BUYS BACK THE WORD THE
       FLIP COSTS.  The pure input alone is 281 words / 16 rows at every
       placement tried (above `d = p[0]', below it, below the store, and
       with `d = p[0]' hoisted above `f = ...'): the flip displaces the
       `lw $t2,0x78($sp)' reload of `p' so that it sits adjacent to the
       `lhu' that consumes it and cc1psx prints a `nop' in the load
       shadow, where the target fills that shadow with
       `addiu $v0,$v0,%lo(D_8001F6A4)'.  Adding the bare asm restores the
       fill: 281/16 -> 280/12.
       A BARE `__asm__("")' IN BLOCK 13 IS FREE AND INERT ON ITS OWN --
       280/14, measured as the control.  So the +1 word is NOT the
       brief's basic-block-inhabitant cost and is not the barrier; it is
       a consequence of the register flip, and the bare asm is a
       placeable cure for it.  That control is what makes the pair
       readable at all.

   PLACEMENT LATITUDE, measured: bare asm after `d = p[0]' with the pure
   input immediately after it (the body below) is 280/12, and so is the
   same bare asm with the pure input moved BELOW `f[d >> 1] = 1;'.  Both
   give the identical 12 rows.

   ---------------------------------------------------------------------
   WHAT IS LEFT: 6 ROWS, ALL OF THEM GROUP D
   ---------------------------------------------------------------------

     GROUP D (6 rows, words 174-181) -- unchanged by this visit.  The
     shared extension local `e' is $v1 against the target's $t2, and
     `q3's `mflo' is $t0 against $v1.  Everything else in the function
     is byte-exact.  Read the next section before measuring anything:
     the two obvious readings of this residue are both now closed by
     direct experiment.

     GROUP P (CLOSED -- kept because the diagnosis is the reason the
     cancelled pair works).  Adding the block-13 asms alone displaced
     `lui/addiu %hi/%lo(D_8006CCD8)' from word 16 to word 1 -- 6 rows,
     zero net words.  The candidate emits
     `lui/addiu %hi/%lo(D_8006CCD8)' at words 1-2, between the
     `subu $sp' and the ten register saves; the target emits the same two
     words at 16-17, after `sll $t1,$v0,16'.  Because $v0 is then held
     from word 1, the candidate's `lhu'/`sll'/`sra' chain for `p[0]' runs
     in $v1 where the target uses $v0 -- that is rows 15 and 17.  So all
     six rows are ONE fault: those two words moved.
       The MIPS prologue's saves are RTL insns, so this is a placement
       inside the entry block, not a prologue-emission difference.
       It is caused by the FOUR-INPUT PURE INPUT specifically, and the
       control that shows it is a flip effect rather than an asm effect:
       the same four-input asm on `cnt' instead of `f' gives 280/26 with
       NO prologue shift at all, and the bare asm alone gives 280/14 with
       no shift.  Nothing in block 13 is in the entry block, so WHY the
       device reaches the entry block is still not understood.
       **WHAT CLOSES IT: `d++; d--;' immediately after `d = p[0];' in
       the prologue.**  All six rows, no words.  `d' is definitely
       assigned on the line above, the pair compiles to nothing (combine
       folds the two addiu), and it is at loop depth 0 so it is pure
       plain C.  Mechanism, from the shape of the fix: the pair gives `d'
       two extra references and a second/third SET in the entry block,
       which re-prices the entry block's quantities so the
       D_8006CCD8 base is no longer born at word 1 and the `p[0]'
       `lhu/sll/sra' chain gets $v0 back.
       Measured and INERT against the displacement: a fresh single-set
       local for the prologue base
       (`cb0 = D_8006CCD8; nx = x + (u16)cb0[d] * n;') 280/12.
       Measured and WORSE: a bare `__asm__("")' as the function's first
       statement 281/20; a bare `__asm__("")' between `d = p[0];' and
       `nx = ...' 280/24.

   ---------------------------------------------------------------------
   GROUP D IS NOT A PRIORITY QUESTION AND NOT A CONFLICT QUESTION.
   BOTH ARE NOW CLOSED BY DIRECT EXPERIMENT.  READ THIS FIRST.
   ---------------------------------------------------------------------

     THE CONFLICT SETS, read from `.greg' of a one-function `onefunc'
     standalone (`grep -c ";; Function"' is 1, so the scoping is
     automatic).  On this body `e' is pseudo 110 and q3's mflo is 108;
     re-identify them, the numbers move with the body.
         ;; 110 conflicts: ... 2 29                 (e)
         ;; 108 conflicts: ... 2 29 64 66           (q3's mflo)
     Hard regs only: 2 is $v0, 3 is $v1, 29 is $sp, 64/66 are the
     md/fake regs.  NEITHER QUANTITY CONFLICTS WITH $v1.  So neither is
     conflict-bound off the register it wants, and the conflict reading
     does not explain this residue.

     AND THE PRIORITY READING DOES NOT EITHER, PROVED BY RAISING q3 TO
     RANK 0 AND WATCHING NOTHING HAPPEN.  Cancelled pairs on `q3' where
     it is live are FREE here, and they move its allocno_compare
     priority exactly as the formula says:
         park body          6 refs /  7 insns = 17142   rank 6 of 46
         + 2 pairs on q3   30 refs / 26 insns = 46153   rank 4   280/14
         + 4 pairs on q3   54 refs / 26 insns = 103846  RANK 0   280/14
     Re-measured on the 6-row body after the allocation moved: 2 pairs
     280/6 and 4 pairs 280/6, still exactly inert.
     At rank 0 q3 is allocated BEFORE `e', has no conflict on $v1, and
     STILL does not get $v1 -- `e' gets it and q3 ends in $t0.  Position
     of the pairs does not matter (position 1 and position 5 both give
     30 refs / 26 insns).  So no amount of reference arithmetic on q3 can
     move this, and two visits of priority work were answering the wrong
     question -- just not for the reason "conflicts" would give.

     WHAT IS ACTUALLY HAPPENING, from global.c: q3's pseudo has
     `pref LO_REG, else GR_REGS' (it is the `mflo' destination), so
     global_alloc's FIRST find_reg call for it uses reg_preferred_class
     = LO_REG and assigns it hard reg 65, `$lo'.  The `.greg' messages
     are `Spilling reg 65.' and ` Register 108 now in 8.' -- so q3 is
     re-allocated out of $lo by reload's spill_hard_reg, which calls
     find_reg again with retrying = 1, and by then `e' already holds
     $v1.  THE PARK PREVIOUSLY RECORDED THIS AS "108 was given $t2 by
     global_alloc and EVICTED to $t0 when reload took $t2 as a spill
     register".  That is wrong: it was given $lo, and `Spilling reg 10'
     ($t2) is a different message in the same dump.  The tension that
     entry called unresolved does not exist.

     SO GROUP D REDUCES TO ONE THING: GET `e' OFF $v1.  `e' is rank 0 of
     46 (12 refs / 5 insns = 72000), conflicts only $v0 and $sp, so it
     takes the first free register, $v1, unconditionally.  Its 72000
     cannot come down -- 4 textual refs at loop depth 2 is the minimum
     the shared-`e' device can have and its live length of 5 is pinned.
     The three ways out, in the order they look promising:
       (a) `regs_someone_prefers[e]'.  find_reg's pass 0 does
           `IOR_HARD_REG_SET (used, regs_someone_prefers[allocno])', and
           prune_preferences builds that set as the union of
           `hard_reg_full_preferences' of all LOWER-priority CONFLICTING
           allocnos.  If anything that conflicts with `e' preferred $v1,
           `e' would skip $v1 in pass 0.  **THE PARK'S OLD REASON FOR
           CLOSING THIS -- "only four allocnos carry a printed preference
           and none of them conflicts with 110" -- IS SOUND BUT ONLY JUST:
           dump_conflicts prints `hard_reg_preferences' and NOT
           `hard_reg_full_preferences' or `regs_someone_prefers'.  The
           two are equal for single-word modes (set_preference sets both
           in the same branch, and `full' only widens for multi-register
           modes), so the printed line IS the whole story here -- but a
           `;; N conflicts:' line is NOT, and a future visit must not
           read pass-0 exclusion off it.**
           What creates such a preference is set_preference on a COPY,
           and it converts through `reg_renumber', so a copy to a pseudo
           that LOCAL alloc already placed in $v1 would do it.  Pseudo
           109 (`f') was that pseudo in $v1 -- and this visit's device
           moves it to $v0, so that particular route is now gone.
           **CLOSED 2026-12-01 BY AGENT a768d -- READ THE PROOF AT THE
           TOP OF THIS FILE.  Pass 0 IS where $v1 is chosen, so the
           mechanism is real and a carrier was always buildable (there
           are fourteen $v1 local-alloc holders, not zero).  It cannot
           reach $t2: `e' needs SEVEN registers blocked and at most FOUR
           are obtainable, because seventeen of its twenty-two
           conflictors cross calls and four of the remaining five carry
           `pref LO_REG'.  A $v1 preference alone measures 280/20.**
       (b) Make `e' not an allocno at all.  `e' has TWO SETS (`e = lx'
           and `e = ly'), which is why it is global rather than
           block-local.  SPLIT ONE NAME PER SET -- measured below, and it
           is a 279-word, 26-row regression.
       (c) Make `e' conflict with $v1.  Block 23 contains no hard
           register, so nothing in plain C creates that conflict.

   ---------------------------------------------------------------------
   THE SET-COUNT AUDIT THE DISPATCHER ASKED FOR.  Every "fresh local"
   and every merge/split cell in this park, with how many SETS the name
   had.  NONE of the five inert block-13 spellings was an artefact of
   the one-set/many-set confusion; the three cross-value merges are
   multi-set BY CONSTRUCTION, which is what a merge is.
   ---------------------------------------------------------------------

     ONE SET EACH, so measured correctly, all still inert at 280/14 in
     kind (the five block-13 spellings):
         `s16 d2' split for block 13      d2 1 set, d left 1 set
         `di = d >> 1; f[di] = 1;'        di 1 set
         `fa = f + (d >> 1); *fa = 1;'    fa 1 set
         `f' as `s8 *' with the cast      f  1 set
         `cst = 1; f[d >> 1] = cst;'      cst 1 set (280/16, regression)
     ONE SET EACH, and the change that landed last visit:
         `gb = (s8 *)D_8001F6E8; g = gb + par * 4;'   gb 1, g 1
     MULTI-SET BY CONSTRUCTION -- a cross-value merge gives the surviving
     name a second set and therefore takes it out of local alloc
     (local-alloc.c:470-474) on top of whatever the merge does.  So these
     three negatives are not comparable to a one-per-set split, and they
     are not evidence against splitting:
         one pointer for D_8001F6A4 and D_8001F6E8   2 sets   281/33
         `t' merged into `nx'                        2 sets   280/45
         `ty' merged into `ny'                       2 sets   281/63
         `lo' merged into `e'                        3 sets   280/22
         `lo' merged into `t'                        2 sets   280/23
         `lo' merged into `tx'                       2 sets   280/22
     MULTI-SET NAME NOW SPLIT ONE-PER-SET, and this is the cell the
     dispatcher was right to suspect -- the park's record of it WAS
     stale, and the direction had INVERTED:
         `e' split into `e'/`e2', statement order kept
             park's old figure (281 words, from the ladder)
             MEASURED THIS VISIT ON THE 14-ROW BODY: 279 words / 26 rows
             AND AGAIN ON THE 6-ROW BODY:            279 words / 18 rows
         One word SHORT, not one over.  The split removes the
         REG_DEP_OUTPUT/REG_DEP_ANTI pair the shared name supplies, the
         `ly' load floats up, and the target's own `nop' at word 175
         disappears from the candidate.  Still a negative, but re-measure
         it rather than quoting either number: it has now moved twice.
     THE TARGET'S REGISTER AT EACH SITE, which is the discriminator the
     dispatcher gave for splitting: the target holds BOTH `e' sites in
     $t2 (`lhu $t2,0x20($sp)' at 174 and `lhu $t2,0x28($sp)' at 177), so
     the sites do NOT differ and the lever predicts a regression.  It
     predicted correctly.

   ---------------------------------------------------------------------
   ALSO MEASURED THIS VISIT, ALL FROM A PRISTINE SPLICE, 280 words
   unless stated
   ---------------------------------------------------------------------

     THE PARK'S OWN NAMED OPEN QUESTION (old "WHAT TO TRY NEXT 1", a
     cross-block carrier for the `d >> 1' value so it cannot join Q_A)
     IS NOW MEASURED AND NEGATIVE.  Both carriers are legal C here --
     `idx' and `c' are dead at block 13 and are re-assigned before any
     later read -- and both lose word-exactness:
         `idx = d >> 1; f[idx] = 1;'      281 / 17
         `c   = d >> 1; f[c]   = 1;'      282 / 24
       It does not matter anyway: broken into singletons the d-chain
       pieces still outrank Q_B (2 refs over spans 2, 2 and 3 give 10000,
       10000 and 6666 against Q_B's 5714), so SHRINKING Q_A cannot work
       and the only route was adding refs to Q_B, which is what the
       device does.
     PLAIN C CANNOT ADD A REFERENCE TO Q_B, and the copy chain is the
     proof: `f2 = f; f2[d >> 1] = 1;' is 280/14 and
     `f2 = f; f3 = f2; f3[d >> 1] = 1;' is 280/14.  Free and inert --
     cse deletes the copies BEFORE flow counts references, so the
     brief's "a reference combine later deletes is free" does not reach
     a same-block copy.  That is why this residue needed an asm.
     ASM REGISTER TIES ON `f' ITSELF (not on a second name, which the
     previous visit measured at 282/22): two self-ties
     `__asm__("" : "=r"(f) : "0"(f));' measure 281 / 15.  The tie has an
     output so it is not implicitly volatile and not a scheduling
     barrier, and it still costs the same displaced `lw'/`nop' and does
     not flip the base.
     A TIE PLUS THREE EXTRA INPUTS,
     `__asm__("" : "=r"(f) : "0"(f), "r"(f), "r"(f), "r"(f));' -- 281/19.
     A NON-VOLATILE ASM WITH A DEAD OUTPUT IS DELETED OUTRIGHT:
     `__asm__("" : "=r"(f4) : "r"(f), "r"(f), "r"(f), "r"(f));' with f4
     never read measures 280/14, i.e. the asm is gone and buys nothing.
     Worth knowing before reaching for that shape as a "non-barrier pure
     input" -- there is no such thing.
     SPLITTING THE `p' RE-READ so the asm can sit between the `lw' and
     the `lhu' (`pp = p; asm; d = pp[0];') -- 281/16.  An
     instruction-free asm cannot fill a load shadow, so this cannot work
     and the brief already says so.
     FOUR-INPUT PURE INPUT ON `cnt' instead of `f' -- 280/26.  Used as
     the control for GROUP P above.

   ---------------------------------------------------------------------
   WHAT TO TRY NEXT, IN ORDER
   ---------------------------------------------------------------------

     1. SUPERSEDED -- READ THE SIXTH VISIT'S LIST AT THE TOP OF THIS
        FILE.  "NOTHING IS LEFT" was wrong by 2 rows.
     1. NOTHING IS LEFT -- now for TWO independent reasons, and the
        second one is the fifth visit's (top of this file): $t2 must stay
        EMPTY because it is reload's spill register, so `e' has to be
        SPILLED rather than allocated, and a spill needs a live range
        ~30x the target's, which costs 2-4 words in every spelling.
        GROUP D IS CLOSED BY PROOF (top of this file)
        and the park is FINAL at 280/280 words, 6 aligned rows.  Route
        (a) -- `regs_someone_prefers' -- was the last live question and
        it is now answered both ways: pass 0 IS where $v1 is chosen so
        the mechanism is real, but `e' needs SEVEN registers blocked to
        reach $t2 and at most FOUR are obtainable.  Everything else
        about group D was already closed by experiment on the 14-row and
        6-row bodies: not priority (q3 at rank 0 changes nothing), not
        conflicts (neither quantity conflicts with $v1), not the `$t2
        spill register' story (q3 is evicted from $lo, not from $t2),
        not splitting `e' one-name-per-set (279/18 on the 6-row body).
        If a later visit wants to re-open this, the ONE thing that would
        do it is a device that moves q2 or the D_8006CCD8 base off
        $a0/$a3 for the duration of `e's two ranges WITHOUT changing
        where they sit at words 160-181 -- and the target holds them
        there, so there is nothing to find.
     2. ALL FIVE SWEEPS HAVE NOW BEEN RUN ON THE 6-ROW BODY, SERIALLY,
        AND ALL FIVE ARE EMPTY.  Each confirmed `base 6 rows, 280/280
        words' first:
            widthsweep  no width change helps
            partsweep   no partition helps
            stmtsweep   no safe move helps
            refsweep    no cancelled pair helps
            devsweep    ONE find, 6 -> 4 rows, and it is the SAME
                        UNDEFINED-BEHAVIOUR `if (e)' duplicated arm
                        around `D_8001F6A0 = ln;' -- REJECTED, see
                        item 4.  Do not record 4 as a floor.
        (On the intermediate 12-row body: widthsweep, partsweep and
        stmtsweep empty, devsweep the same UB find at 12 -> 10, and
        refsweep found the `d' pair at 12 -> 6 in round 0.)
        So the brief's rule applies: when every sweep is empty on a
        word-exact body, what is left is not something a sweep varies.
     3. DO NOT re-measure (fifth visit's additions first): the asm pure
        input on `e' at ANY of its six positions (280/6, 280/17, 280/13,
        280/13, 282/51, 282/51, 283/46, 283/25, 282/22), cancelled pairs
        on q0/q1/q2 at any count (280/15 and `e' still in $v1),
        order-plus-clobber combinations (280/22, 280/60, 280/56),
        `e = 0;' at the top with a post-loop read (284/30), a four-input
        pure input on D_8006CCD8 itself (286, 293, 302 words -- the
        operand does NOT cse onto the hoisted base, it materialises a
        fresh address), or any clobber of $fp (INERT, no conflict bit).
        Then: the cross-block carriers for `d >> 1'
        (281/17, 282/24), the copy chains, the asm ties, the dead-output
        asm, the `pp = p' split, cancelled pairs on q3 at any count or
        position (re-measured INERT at 2 and 4 pairs on the 6-row body),
        the `e' split (re-measured 279/18 on the 6-row body),
        declaration order, the six parameter widths, or any of the five
        partition-neutral block-13 spellings.
     4. DO NOT take `devsweep's `best.c'.  Its only find on this park
        reads an UNINITIALISED `e' -- re-confirmed on the 12-row body,
        where it is the same `if (e)' duplicated arm around
        `D_8001F6A0 = ln;' for 12 -> 10 rows, and it even re-verifies
        against the real unit.  The split table below is the proof that
        the rows ARE the uninitialised read.

   ---------------------------------------------------------------------
   KEPT FROM THE PREVIOUS VISITS -- STRUCTURE THAT IS LOAD-BEARING AND
   MUST NOT BE SIMPLIFIED
   ---------------------------------------------------------------------

   *** PROTOTYPE CHANGE, AND IT IS WORTH 6 ROWS: PARAMETER 6 IS `s16 k',
   NOT `s32 k'.  `assign_parms' attaches REG_EQUIV only when
   nominal_mode == passed_mode, true for `s32 k' and false for a promoted
   `s16 k', and update_equiv_regs (local-alloc.c:1101) then DOUBLES the
   live length of a single-set pseudo carrying that note -- so `s32 k'
   prices `k' at double its real length and swaps $t0/$t1 across six
   rows.  `grep -rn func_lo16_8001A768 csrc/' returns exactly ONE line,
   its own INCLUDE_ASM stub in csrc/ovl_dng_lo16.c, so no C call site
   exists and no landed function's codegen moves with it.  RE-CHECK that
   before committing, since a sibling landing could add one. ***

   * THE TWO INSTRUCTION-FREE ASMS IN BLOCK 13 are the whole of this
     visit's gain and neither is removable: the pure input alone is
     281/16 and the bare asm alone is 280/14.  See the top of this file.
   * THE FLAG-ARRAY BASE NEEDS ITS OWN NAME AND ITS OWN STATEMENT:
     `gb = (s8 *)D_8001F6E8; g = gb + par * 4;'.  One name for both is
     2 rows worse (combine_regs' early-out `if (reg_qty[sreg] >= -1)
     return 0;' -- with one name the base assignment is a COPY, so `g'
     already has a reg_qty at the `addu' and the tie to `par * 4' is
     refused; a FRESH name for the sum is virgin and ties, which is the
     target's partition).  The separate BASE statement is also needed,
     or fold reassociates the symbol onto the last operand.
   * THE `lo'/`ln' COMPARISON IS `(s16)ln > (s8)lo', not
     `(s8)lo < (s16)ln'.  Comparison operands expand left to right, so
     the source order is the emission order, and the target emits the
     `(s16)ln' sign-extension pair first.  4 rows.
   * THE FOUR PRODUCT LOCALS q0..q3 are what keep move_movables from
     hoisting the `lx'/`ly' zero-extensions out of the loops (4 spill
     words).  `m->lifetime' is a LUID span, so naming the products
     collapses the span of the `lx' extension from 9 to 1, and nothing
     else can.  The association `(lx + q0) + q1' is also what gives the
     target's two-`addu' shape with `lx' first.
   * THE `f' LOCAL FOR THE D_8001F6A4 BASE needs its own STATEMENT, for
     the same reason the `gb' statement does.  Its POSITION relative to
     `d = p[0];' no longer matters (measured inert last visit).
   * THE SHARED `e' WITH THE `tx' ADD BELOW `e = ly' is three
     ingredients and none is removable: the multi-set destination kills
     the `birthing_insn_p' boost (sched.c:2513, :2551), the shared name
     supplies the REG_DEP_OUTPUT/REG_DEP_ANTI pair that floors the `ly'
     load after the `lx + q0' add, and the source order wins the
     resulting LUID tie.  Splitting it one-name-per-set is 279/26.
   * `tx'/`ty' ARE THEIR OWN VARIABLES, not `nx'/`ny'.  Sharing makes the
     pseudo span two basic blocks, so reg_basic_block < 0, so reg_qty is
     -1 (local-alloc.c:469-473) and it goes to global alloc and comes
     back with $t0/$a3 where the target has $a2/$a0.  41 rows -> 26.
   * `step = 2' IS HOISTED OUT OF THE `for' HEAD so reorg can steal it
     for the `bnez' delay slot entering the i-loop body.  One word.
   * THE FIRST `if' CHAIN, the `idx'/`map' handling, the recursion and
     the epilogue are word-clean and opcode-clean against the target in
     every region.  Do not simplify them.

   ---------------------------------------------------------------------
   THE MEASURED LADDER
   ---------------------------------------------------------------------

       inherited park body                            287 words / 125 rows
     + `step = 2' hoisted out of the for-init         286 /  123
     + q0..q3 product locals                          283 /   45
     + `f = D_8001F6A4;' before `d = p[0];'           281 /   45
     + shared `e' and the `tx' add below `e = ly'     280 /   41  WORD-EXACT
     + `tx'/`ty' split from `nx'/`ny'                 280 /   26
     + the `g' flag-address statement split           280 /   26
     + parameter 6 declared `s16 k'                   280 /   20
     + `gb' as a separate NAME for the flag base      280 /   18
     + `(s16)ln > (s8)lo' instead of `(s8)lo < ...'   280 /   14
     + four-input pure input on `f' in block 13       281 /   16
     + bare `__asm__("")' above it                    280 /   12
     + `d++; d--;' after the prologue `d = p[0];'     280 /    6
       (that pair alone on the 14-row body is 280/14, exactly inert)
     + `idx' merged into `e' (delete `s32 idx;')      280 /    4   <- park

   ---------------------------------------------------------------------
   MEASURED AND REJECTED BY EARLIER VISITS.  Still believed, but every
   one was measured on a body with a DIFFERENT allocation, and THIS
   VISIT MOVED THE ALLOCATION AGAIN, so re-measure before reasoning
   from any of them.
   ---------------------------------------------------------------------

     DECLARATION ORDER -- six permutations of the new locals, all
       measuring identically.  `alter_reg' assigns stack slots in regno
       order and every slot this body needs already matches the target,
       so there is nothing left to reorder.
     widthsweep, stmtsweep, partsweep -- empty at 26, 20, 12 and 6 rows.
     refsweep -- empty at 20 rows and again at 14 rows (complete run,
       35 names, 3479 insertion points, base confirmed), then its ONE
       find of this park's history on the 12-row body, then empty again
       at 6 rows.
       Its find on the 26-row body (`lk++/--') does NOT transfer: on the
       20-row body it measures 30.
     A CANCELLED PAIR IN THE `for'-INCREMENT IS FREE AND INERT -- the
       pair is DEAD there (both names are re-assigned at the top of the
       next iteration), so it is gone before anything counts references.
     A CANCELLED PAIR ON `f' WHERE IT IS LIVE costs a word: 281/21 both
       above and below `d = p[0];'.
     INSTRUCTION-FREE ASM REGISTER TIES THROUGH A SECOND NAME
       (`__asm__("" : "=r"(f2) : "0"(f))', using the last name in the
       store) chained 1, 2, 3 and 4 deep: 282 words / 22 rows at EVERY
       depth.  block_alloc's combine_regs loop is gated on
       `insn_code_number >= 0' (local-alloc.c:1320) and an `asm' has no
       insn code, so the matching-constraint path that would tie f2 into
       f's quantity never runs.
     BLOCK_ALLOC'S SUGGESTED-REGISTER FIRST PASS IS CLOSED NEGATIVELY
       FROM SOURCE.  local-alloc.c:1575-1585 calls find_free_reg with
       `just_try_suggested = 1', and a suggestion is recorded only by
       combine_regs' hard-register branch (:1865-1890), which needs an
       insn pairing the pseudo with a HARD register.  Block 13 contains
       no hard register at all, so qty_phys_num_sugg is 0 and that pass
       places nothing.  Do not model it again.
     `do { } while (0)' IN BLOCK 13 AND AT THE `q3' STATEMENT, every
       depth tried, all costing a word:
         around `f = D_8001F6A4;'      depth 1  281/22   depth 2  281/20
                                       depth 3  281/20   depth 4  281/20
         around `f[d >> 1] = 1;'       depth 2  281/17
         around `q3 = D_8006CCE8[dir2] * j;'
                                       depth 1  281/21   depth 2  281/21
                                       depth 3  281/41   depth 4  281/45
                                       depth 5  281/45   depth 6  280/59
     `d = p[0];' ABOVE `f = D_8001F6A4;' -- INERT, 280/14.
     LEVER `read the residue as WHICH NAMES SHARE A HARD REGISTER IN THE
       TARGET' -- done properly, every local grouped by the target's
       register:
         cnt $s5   i $s2   step $s4   j $s6   par $s3   dir2 $s7
         idx $s0   g+i $s1   D_8006CCD8 base $a3   D_8006CCE8 base $fp
         m 0x40(sp)   (s16)ln 0x44(sp)   lx/ly/ln/lk 0x20/0x28/0x30/0x38
         q0 $a2   q1 $a1   q2 $a0   q3 $v1   t $v0   tx $a2   ty $a0
         e $t2   f base $v0   the constant 1 $v0
       NO GROUP OF TWO OR MORE NAMED LOCALS SHARES ONE REGISTER except
       the pairs the candidate ALREADY shares.  So this residue offers no
       cross-value merge candidate -- a derivation, not a negative sweep.
       **THIS IS THE SENTENCE THAT COST THIS PARK A VISIT, AND IT IS
       REFUTED.  `idx' is $s0 and the extension value is in NO target
       register, so the merge of the two is invisible to a lever that
       asks which names SHARE one.  It is worth 2 rows.**
     LEVER `MEM_IN_STRUCT_P false memory dependences' DOES NOT APPLY: the
       loads in group D are `(set (reg) (zero_extend:SI (reg/v:HI lx)))',
       pseudo to pseudo, with no memory operand when sched1 runs.  The
       `lhu 0x20($sp)' is manufactured by RELOAD.
     PARAMETER WIDTHS other than `k' -- `u16 k' 278/29; `u16 n, u16 k'
       278/35; all four of x,y,n,k as `u16' 276/106; `s16 n' with
       `s16 k' 281/76; `s16 x' 282/22; `s16 y' 282/24; `s16 arg4'
       284/86; x,y,n all `s16' 284/82.
     `g' PLACEMENT -- after `ty = ...' (outside the guard) 280/44; as
       the first statement of the loop body 281/65; the one-statement
       form inside the guard 280/30.  2-D cast for the flag array
       280/26, inert.
     AN INSTRUCTION-FREE PURE INPUT ON `e' (`__asm__("" ::"r"(e));'),
       a DEFINED read: immediately after `ty = e + q2 + q3;' is 280/20,
       inert; after the inner `if' and before `cnt++' is 282/64; after
       `cnt++' is 282/64.
     devsweep's ONLY find is UNDEFINED BEHAVIOUR -- REJECTED.  Its round
       0 was `if (e)' as a duplicated arm around `D_8001F6A0 = ln;' for
       20 -> 18 rows, and it even re-verified against the real unit.
       `e' is assigned ONLY inside the inner `for', and that statement
       sits in the `if (cnt != 0)' block which runs BEFORE any loop
       iteration, so the condition reads an uninitialised local.  The
       identical duplicated arm on every condition variable that IS
       definitely assigned there:
           if (cnt) 20   if (lx) 20   if (ly) 20   if (ln) 20
           if (lk) 20    if (f)  24   if (ny) 25   if (d)  25
           if (nx) 26                 if (e)  18  <-- UB
       Five inert, four regressions, and the only improvement is the
       uninitialised read.
     THE BLOCK-13 `.lreg' NUMBERS of the 14-row body, kept so they need
       not be re-derived (they will have MOVED on the 12-row body):
           reg 179  `high' of D_8001F6A4   2 refs / 4 insns
           reg 109  `f', the `lo_sum'      2 refs / 8 insns
           reg 181  `d << 16'              2 refs / 2 insns
           reg 183  `d >> 1'               2 refs / 2 insns
           reg 185  the `addu' address     2 refs / 3 insns
           reg 186  the constant 1         2 refs / 4 insns, 1 byte
           reg 93   `d' itself   4 refs / 6 insns, DIES IN 2 PLACES
     THE 46-ALLOCNO ORDER of the 14-row body reproduces
       floor_log2(refs)*refs*10000/live_length position for position off
       `.lreg'/`.greg', so the formula is live on this body.
     THE METHOD THAT PARTITIONS A WORD GAP, kept because it is what took
       this body from 287 words to 280: count each mnemonic DECODED FROM
       THE INSTRUCTION WORD, per jal-bracketed region, and subtract.  An
       implementation is at `.agentwork/a768/hist.py'.  aligndiff pairs a
       candidate `nop' against a target `addiu' as an `X' row, so a `nop'
       never appears in the candidate-only list even when it is the whole
       gap -- which is how three earlier claims about this function came
       to be wrong.

   ---------------------------------------------------------------------
   MEASURED BY AGENT a768d ON THE 6-ROW BODY, 2026-12-01.  All from a
   pristine splice of committed csrc/ovl_dng_lo16.c, standalone
   `onefunc' file, baseline canary 280/280 / 6 rows re-confirmed before
   and after every probe.
   ---------------------------------------------------------------------

     CLOBBER-ONLY INSTRUCTION-FREE ASMS after `e = ly;' -- these are
       DIAGNOSTICS, not candidates; none is an improvement and the
       seven-register one is a 69-row wreck.  They are recorded because
       they are the end-to-end proof of the ascending-scan model:
           ::: "$3"                              280 / 20   e -> $a0
           ::: "$3","$8","$9"                    280 / 61   e -> $a0
           ::: "$3".."$9" (all seven)            280 / 69   e -> $t2,
             words 174 and 177 MATCHING the target exactly.
     A CROSS-VALUE MERGE NO SWEEP VARIES, AND IT IS EXACTLY INERT:
       naming the second extension's partial sum `t' again, i.e.
       `t = e + q2; ty = t + q3;' in place of `ty = e + q2 + q3;' --
       280 / 6, identical to the park.  This is the merge the park's own
       `which names share a hard register in the target' lever points
       at (the target holds BOTH `t' and the `e + q2' temp in $v0, and
       only one of them is a named local in the candidate), and
       partsweep will never propose it because it joins sites holding
       DIFFERENT values.  It is free, it is not better, and the park
       keeps its own spelling.
     NOT RE-MEASURED, deliberately: the asm pure input on `e' at its
       three positions (280/20, 282/64, 282/64 on older bodies).  Extra
       references on `e' can only RAISE a priority that is already rank
       0 of 46, so they cannot change which register pass 0 hands it --
       which is the only thing group D is about.
       **THIS IS THE ONE WRONG SENTENCE IN THIS PARK AND IT COST A
       VISIT.  A reference lengthens the LIVE RANGE as well, and
       allocno_compare DIVIDES by it.  Re-measured by the fifth visit at
       SIX positions: the pure input drops `e' to rank 11 (12857) or
       rank 26 (2565) depending on where it sits, and moves `e' off $v1
       every time.  Read the ladder at the top of this file.**

   PROVENANCE.  The body's skeleton was written by a sub-agent killed
   mid-run by an API limit and recovered by agent h181 in batch 35 on
   2026-11-25; its structure is corroborated rather than inherited.
   287/125 -> 280/20 by agent a768 on 2026-12-01; 280/20 -> 280/14 by
   agent a768b the same day; 280/14 -> 280/6 by agent a768c the same
   day, with the group-B exchange closed outright.  No code change by
   agent a768d the same day: it re-verified 280/6 from a pristine splice
   and CLOSED GROUP D BY PROOF, so 6 rows is the floor for this
   allocation and the park is final unless the body itself changes.
   No code change by agent a768e on 2026-12-02 either: it re-verified
   280/6 from a pristine splice before and after, MEASURED the order
   lever a768d had dismissed (seventeen cells, every one a regression),
   and replaced a768d's "e is an ordinary allocno in $t2" reading with
   `e' IS SPILLED IN THE TARGET -- from the compiler's own
   `Spilling reg 10' / `Spilling reg 12' pair.  6 rows is now the floor
   for the FUNCTION, not just for this allocation.
   280/6 -> 280/4 by agent a768f on 2026-12-02, by merging `idx' into
   `e'.  It ran the two-sided cancelled-pair and pure-input sweeps the
   fifth visit's closure needed -- every cell, both signs of the word
   gap -- and they are ALL NEGATIVE, so the word-payer the dispatcher
   went looking for does not exist.  The find came from a MERGE sweep
   instead, an axis none of the five sweeps varies.

   DECLARATIONS
   extern s32 D_8001F664;
   extern s8 D_8001F66C[];
   s32 func_lo16_8001ABC8(s16, s16);
   END DECLARATIONS */
s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4, s32 n, s16 k)
{
    u8 lo;
    u16 lx;
    u16 ly;
    u16 ln;
    u16 lk;
    s16 d;
    s32 cnt;
    s32 nx;
    s32 ny;
    s32 c;
    s32 m;
    s32 i;
    s32 j;
    s32 par;
    s32 step;
    s32 dir2;
    s32 q0;
    s32 q1;
    s32 q2;
    s32 q3;
    u8 *f;
    s32 e;
    s32 t;
    s32 tx;
    s32 ty;
    s8 *g;
    s8 *gb;

    lx = x;
    ly = y;
    ln = n;
    lk = k;
    cnt = 0;
    d = p[0];
    d++;
    d--;
    nx = x + (u16)D_8006CCD8[d] * n;
    ny = y + (u16)D_8006CCE8[d] * n;
    if ((s16)nx >= 0 && (s16)nx < *(s32 *)D_8001F660 && (s16)ny >= 0 &&
        (s16)ny < D_8001F664 && ((s8 *)D_8001F6A4)[d >> 1] == 0)
    {
        e = (s16)(nx + (s16)ny * *(s32 *)D_8001F660);
        c = map[e];
        if (c > 0)
        {
            if (func_lo16_8001ABC8(e, (s16)lk) == 0)
            {
                return e;
            }
            cnt++;
        }
        else if (c < 0)
        {
            cnt++;
        }
    }
    else
    {
        cnt++;
    }
    if (cnt != 0)
    {
        f = D_8001F6A4;
        d = p[0];
        __asm__("");
        __asm__("" ::"r"(f), "r"(f), "r"(f), "r"(f));
        f[d >> 1] = 1;
        if ((s16)ln < *(s8 *)&D_8001F6A0)
        {
            D_8001F6A0 = ln;
        }
    }
    lo = D_8001F6A0;
    if ((s16)ln > (s8)lo)
    {
        m = (s8)lo;
    }
    else
    {
        m = (s16)ln;
    }
    for (i = 1; i < (s16)ln; i++)
    {
        if (i >= m)
        {
            cnt++;
        }
        else
        {
            step = 2;
            j = (s16)ln - i;
            par = func_800A6D30() & 1;
            for (; step > 0; step--, par ^= 1)
            {
                dir2 = (p[0] + D_8001F66C[par]) & 6;
                q0 = D_8006CCD8[p[0]] * i;
                q1 = D_8006CCD8[dir2] * j;
                q2 = D_8006CCE8[p[0]] * i;
                q3 = D_8006CCE8[dir2] * j;
                e = lx;
                t = e + q0;
                e = ly;
                tx = t + q1;
                ty = e + q2 + q3;
                if ((s16)tx >= 0 && (s16)tx < *(s32 *)D_8001F660 &&
                    (s16)ty >= 0 && (s16)ty < D_8001F664)
                {
                    gb = (s8 *)D_8001F6E8;
                    g = gb + par * 4;
                    if (g[i] == 0)
                    {
                        e = (s16)(tx + (s16)ty * *(s32 *)D_8001F660);
                        c = map[e];
                        if (c == 0)
                        {
                            continue;
                        }
                        if (c > 0 && func_lo16_8001ABC8(e, (s16)lk) == 0)
                        {
                            goto found;
                        }
                        g[i] = 1;
                    }
                }
                cnt++;
            }
        }
    }
    if (cnt >= 3)
    {
        return -1;
    }
    goto recurse;
found:
    p[0] = dir2;
    return e;
recurse:
    return (s16)func_lo16_8001A768(p, (s16)lx, (s16)ly, map, arg4,
                                   (s16)(ln + 1), (s16)lk);
}
