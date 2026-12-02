/* func_lo16_800165B8 -- ovl_dng_lo16, 398 target words.
   WORD-EXACT, **7 aligned differences** (was 19, was 34, was 50).
   **ALL SIX CLUSTERS ARE NOW CLOSED ON A MECHANISM.  7 IS FINAL UNLESS THE
   loop.c HOIST IS REFUSED, WHICH IS PRICED AT -61.**
   Worked by agent lo16-65b8 (2026-11-30), lo16-65b8-b, lo16-65b8-c,
   lo16-65b8-d, lo16-65b8-e, lo16-65b8-f, lo16-65b8-g, lo16-65b8-h
   (all 2026-12-01), lo16-65b8-i and lo16-65b8-j (2026-12-02).
   **(A), (C) AND THE 40/41 TRANSPOSITION ARE ALL CLOSED BY AGENT -i, EACH ON A
   NAMED COMPILER GATE AND EACH AT ZERO NET WORDS: 19 -> 17 -> 9 -> 7.  (E),
   THE LAST CLUSTER, IS CLOSED BY AGENT -j ON TWO MEASURED MECHANISMS -- ITS
   POSITION IS DEPENDENCE-FORCED (NOT PRIORITY-CHOSEN) AND ITS REGISTER IS THE
   FUNCTION'S SPILL REGISTER.  READ -j's AND -i's SECTIONS BEFORE BELIEVING ANY
   "CLOSED" HEADER BELOW THEM.**

   MEASURED, in a PRISTINE copy of committed csrc/ + parksplice of THIS park:

       built 398 words, target 398 words, 7 aligned differences

   `ovlverify' on this one reads `398 words, candidate 398 words, 35 differing
   (masked)'.  It compares word N against word N and (E) displaces two words,
   so everything from the tail block on misses twice; `aligndiff's 7 is the
   number of record and the WORD COUNT is what `ovlverify' is for here.  (It
   read 304 differing when the park was 19 rows, because (A)'s missing word at
   index 30 shifted the two streams for most of the body.  That is gone.)

   Remaining 7, all one cluster:
     (E)  7 rows  299/300/302 + 324/331 + 340/350
                  `g''s address: 2 misplaced words + its register + 3
                  alignment rows.  -h priced the only known route at -61 and
                  -j closed the cluster on two further mechanisms.
   **AND THE BYTE-LEVEL RESIDUE IS SIX WORDS, NOT SEVEN ROWS.**  Candidate word
   300 is `lui $s1,0x8001' from `b = (u8 *)0x80010000' and target word 299 is
   `lui $s1,%hi(D_800120A2)'; BOTH ASSEMBLE TO 0x3C118001 (the target listing
   reads `80016A64 0180113C'), so they are the same word and `aligndiff' can
   only miss them because it masks the `%hi'.  The 299/300/302 triple is
   therefore a 2-WORD DISPLACEMENT ARTIFACT of `g''s pair being absent at
   300/302, not three independent faults.  What actually differs in bytes:
   `g''s `lui'/`addiu' at candidate 324/331 instead of target 300/302, and the
   two uses `sh $v1,0xC4' / `lhu $v0,0xC6' off $s2 instead of $t0.
   (A), (B), (C), (D), the `n' row and the 40/41 transposition ARE CLOSED.
   (A) was 5 rows (3 of its own plus the 40/41 pair, which was a separate
   fault), (C) 6 rows as counted at base 19 and 8 as counted at base 17,
   (D) 9 and (B) 4.

   ==========================================================================
   AGENT lo16-65b8-j, 2026-12-02.  STILL 7.  NO CHANGE TO THE BODY.
   **(E) CLOSED, AND WITH IT THE WHOLE PARK.  TWO MECHANISMS, BOTH READ OFF
   DUMPS AND BOTH CONTRADICTING A STANDING CLAIM OF THIS PARK:
     1. (E)'s POSITION AND REGISTER ARE ONE FAULT -- but the arrow runs
        REGISTER -> POSITION only in the sense that both follow from `g''s
        ALLOCATION CLASS, and the position in sched1 is DEPENDENCE-FORCED, not
        priority-chosen.  `adjust_priority' is NOT the lever and cannot be.
     2. THE TARGET'S REGISTER FOR `g' IS THIS FUNCTION'S SPILL REGISTER, and
        the candidate ALREADY MATCHES the target at all 12 words where that
        register appears.  Allocating `g' into it costs those 12 words.**
   ~90 measurements, ALL SERIAL, 9 canaries, every canary read 398/7 (or its
   own base 17 where the sweep ran on the device-removed body).
   Baseline re-confirmed FIRST from a pristine `git show HEAD:csrc/
   ovl_dng_lo16.c' + parksplice of this park: 398 words, 7 aligned rows, and
   `ovlverify' 398/398/35 masked.  Final body re-verified the same way.
   csrc/, include/, splat/ and tools/ untouched.  No sweep tool was re-run:
   the body did not change, so -i's ten empty verdicts still scope to it.

   ----- FIRST, THE THREE ALLOCATION CLASSES `g' CAN HAVE, ALL MEASURED ON
   ----- THIS BODY, WITH `.lreg'/`.greg' SCOPED TO THIS FUNCTION'S SECTION.
   `g' is `reg/v:SI 87' (`.rtl' insn 798 = `high D_80083160' into temp 306,
   insn 799 = `lo_sum' into 87).  Three bodies, three classes, three registers
   AND THREE DIFFERENT POSITIONS -- which is the dispatcher's "is it one
   fault" question answered YES by measurement:

     body                         .lreg on reg 87           reg  pair at   rows
     A  park (device, `g' set in
        the tail block)           4 refs/94 insns, X3 calls  $s2  324/331   7
     A' device removed            3 refs/24 insns, BLOCK 22
                                  (no calls clause)          $a2  323/--   17
     B  `g' set above the i-loop,
        device removed            3 refs/100 insns, NO calls $t0  281/282  12
     B' `g' set above the i-loop,
        device KEPT               4 refs/170 insns, X3 calls $s2  281/282   8

   `;; Register 87 in 6' in A''s `.greg' is local-alloc giving it $a2; A and B'
   send it to global alloc (`;; 19 regs to allocate' contains 87) and it comes
   out $s2; B is the only one that reaches $t0, and it does so through
   `global.c:927' -- `allocno_calls_crossed == 0' makes `used1' the FIXED set
   rather than `call_used_reg_set'.  **B' AT 398/8 IS NEW AND IS THE SECOND-
   BEST BODY THIS PARK HAS EVER HAD**: one row worse than the park, with `g''s
   pair moved out of the tail block entirely.

   ----- SECOND: THE POSITION IS FORCED BY THE DEPENDENCE GRAPH.  THE BOOST
   ----- AXIS IS RETIRED ON A MECHANISM, NOT ON A SCORE.
   -i reported that killing `birthing_insn_p's boost does not move the pair.
   That is right and here is WHY, which -i did not have.  In the park's own
   `.sched' trace (tail block, 70 cycles, T-70 is block position 0):

     ;; insn[ 799]: priority =    1, ref_count =    3
     ;; ready list at T-46: 918 (3) 916 (3) 799 (7f000001), now 799 918 916

   insn 851 is `sh k,196(g)' -- `g''s FIRST use, priority 5 -- and it is
   scheduled at T-45, i.e. block position 25.  **799 becomes ready only when
   851 is placed, and it is placed immediately before it.**  Now the control:
   `i' re-used as `g''s carrier (`i = (s32)&D_80083160;' and `i + 0xC4' /
   `i + 0xC6'), which gives that `lo_sum' dest a name with FIVE sets, so
   `reg_n_sets != 1' and `birthing_insn_p' returns 0.  In THAT body's trace:

     ;; insn[ 799]: priority =    1, ref_count =    3
     ;; ready list at T-48: 799 (1), now 799          <- NO 7f000001.  BOOST
                                                         IS DEAD, AND 799 IS
                                                         THE ONLY READY INSN.

   **At the cycle 799 becomes ready the ready list is EMPTY of alternatives, so
   the scheduler must take it whatever its priority is.**  Measured 398/41
   (the 41 are `i''s register rows all over the body, not (E)) and the pair
   still lands at 324/332.  A second, independent unboosting carrier -- `v'
   re-used the same way -- reads 399/20 and ALSO leaves the pair at 325/333.
   So no priority, LUID or `adjust_priority' manipulation can move it: the
   position is a dependence fact.

   AND THE ARITHMETIC OF WHAT WOULD BE NEEDED, FROM THE SAME TRACE.  To take
   `g' off $a2, local-alloc must see its range OVERLAP the 0x8001020C block
   copy's address quantity, whose `find_free_reg' range is half-open and ends
   at block position 12 (`la $6,0x8001020C' .. `lb $v0,12($6)').  799 sits at
   position 22-24.  Even a fully unboosted 799 can only lose to 916/918
   (priority 3, placed at positions 13 and 14), so its floor is position 15 --
   **three positions short of 12, and that is the whole gap.**

   ----- THIRD: $t0 IS THE SPILL REGISTER AND THE CANDIDATE ALREADY MATCHES
   ----- THE TARGET EVERYWHERE IT APPEARS.  THIS IS WHY B IS A REGRESSION AND
   ----- IT IS A SHARPER REASON THAN -g's "6 rows for 2".
   `.greg', scoped to this function, on the three bodies:
     A  (`g' in $s2)   `Spilling reg 8.'  x2     <- $t0
     A' (`g' in $a2)   `Spilling reg 8.'  x2     <- $t0
     B  (`g' in $t0)   `Spilling reg 9.'  x2     <- $t1
   `order_regs_for_reload' (reload1.c:3925) offers reload the call-used hard
   regs with `hard_reg_n_uses[i].uses == 0' FIRST and in ascending number, so
   any pseudo in reg 8 evicts reg 8 from that group and reg 9 is next.  The two
   reloads are the rematerialisations of D_800DD078's and D_800DD0A8's
   addresses, hoisted out of the do-while by `loop.c' -- and those twelve words
   (184/185/186 and 193/195/197) ALREADY MATCH THE TARGET BYTE FOR BYTE in $t0.
   So B trades (E)'s 4 closable rows for 6 rows in code that was already right,
   plus 3 because `g''s pair is then emitted in the PRE-i-LOOP block instead of
   the tail block.  398/12, measured on this body.
   **The reading to keep: the register the target uses for `g' is the register
   this candidate SPILLS INTO, and every word the candidate emits in it is
   already correct.  Stop trying to allocate into it.**  The target reaches $t0
   for BOTH only because the ROM did not hoist those two addresses at all (-g's
   and -h's reading), and refusing the hoist is -h's -61.

   ----- WHAT -j MEASURED AND REJECTED, ALL SERIAL, ALL WITH CANARIES.
   * **THE DEVICE'S CONDITION, ALL 16 SAFE NAMES.**  `if (g)' is UNIQUELY good
     and the 10 rows it buys ARE `g''s free reference:
       g 398/7 | k 398/15 | b,m,n,p,r,x,y 398/17 (= device removed) |
       i 398/42 | q 398/65 | c 399/20 | m2 399/26 | yy 400/49 | xx 400/52 |
       v 406/29
     (`d', `t', `ex', `ey' are not safely assigned there and were not measured;
     `x'/`y' are address-taken.)
   * **THE DEVICE MOVED to every one of the 27 statements at or after `g''s
     set**, with the final call left bare.  `func_800A6C00();' -- where it is --
     is the ONLY placement at 398/7.  Next best 398/17 (inert), then 398/20,
     398/27, 398/30; 14 of the 27 cost a word.  So the device cannot be used to
     lengthen `g''s range upward: every early placement is inert or worse.
   * **A SECOND SET ON `g' BY DUPLICATION IS BYTE-INERT, 14 PLACEMENTS.**
     `g = (u8 *)&D_80083160;' duplicated above `r->unk_14 |= 0x8000;', above
     the i-loop, above `func_80096088', above `D_800E3D18 = ...', above
     `func_80094988', above `i = 7;' and inside the i-loop body: ALL 398/7 with
     the device and ALL 398/17 without it.  The value is identical so cse
     deletes the redundant set and `reg_n_sets' stays 1.  **Only a CROSS-VALUE
     merge gives `g' a real second set**, and the two that work (`i', `v') are
     the unboosting controls above.
   * **CANCELLED PAIRS AFTER `g''s LAST USE**, 4 positions x 3 spellings
     (`g++;g--;', `g--;g++;', `g+=2;g-=2;'): 398/16 with the device at all 12,
     398/17 (byte-inert, combine deletes them) without it at all 12.

   ----- WHAT IS CLOSED BY THIS VISIT -- DO NOT SPEND IT AGAIN.
     * **(E), AND THEREFORE THE PARK.**  Its position is dependence-forced
       (trace above, with an unboosted control), its register is the spill
       register (three `.greg' bodies), and its only $t0 route is 398/12.
     * The `adjust_priority' / `birthing_insn_p' / LUID axis on (E), for good.
     * Duplicated-set second sets: byte-inert, 14 placements.
     * The device's condition name (16) and the device's position (27).
     * Cancelled pairs on `g' after its last use (12).

   NEXT AGENT, IN ORDER (agent lo16-65b8-j, the CURRENT list).
     1. NOTHING.  **BANK 398 WORDS AT 7 ROWS.**  Five of the six clusters were
        closed by earlier visits on named compiler gates; (E) is now closed on
        two more.  The only unexhausted thing in the whole park is -h's hoist
        refusal, measured from two independent carriers at -61 rows, and it is
        not a judgement call -- it is 61 rows.
     2. If anyone reopens it, reopen THAT and nothing else: the question is
        whether the ROM's {D_800E3D80}-only hoist set and the target's four
        callee-saved registers can be true of one compile.  -h showed they
        cannot be of any body it measured.  That is a compiler-flags question,
        not a spelling question.
   ==========================================================================
   AGENT lo16-65b8-i, 2026-12-02.  19 -> **7**.  WORD-EXACT THROUGHOUT.
   THREE CLUSTERS CLOSED, ALL THREE ON A LINE OF COMPILER SOURCE, ALL THREE IN
   FAMILIES THIS PARK HAD DECLARED STRUCTURALLY DEAD.  ~170 measurements, ALL
   SERIAL, 11 canaries, every canary read its base (19, 17, 9 or 7).
   Baseline re-confirmed FIRST from a pristine `git show HEAD:csrc/
   ovl_dng_lo16.c' + parksplice of this park: 398 words, 19 aligned rows.
   Final body re-verified the same way: 398 words, 7 aligned rows.
   csrc/, include/, splat/ and tools/ untouched.  clang-format: no change.
   All five tool sweeps re-run twice, serially (see the end of this section).

   ----- THE READING THAT UNLOCKED ALL THREE.  Each of (A), (C) and (F) was
   ----- a FAMILY declared dead from its SYMPTOM.  In each case the gate that
   ----- produces the symptom is three lines of gcc source, it has a term
   ----- nobody had read, and that term is reachable from plain C.
   The park's three dead families and the term each was missing:
     (A) "the copy dies in cse1 because the address is a CONSTANT, so no
         second USE can force a register copy".  The constant is irrelevant.
         What kills the copy is an ADJACENCY test (cse.c:7511).
     (C) "it needs a pseudo the allocator puts in $v0 and that is live at the
         start of the join block".  True, but it is only ONE of three ways to
         lose the fall-through thread, and `stop_search_p' (reorg.c) offers a
         second one for free.
     (F) "the `lui %hi(D_800814A8)' is one basic block too early" / counted
         inside (A).  It is a sched1 TIE, decided by INSN_LUID, and the LUID
         order of two insns from one statement is chosen by `expand_assignment'.

   ==================== (A) CLOSED.  3 ROWS, ZERO NET WORDS. ================

   ----- FIRST, THE PARK'S PREMISE WAS WRONG: THERE WAS NEVER A COPY TO LOSE.
   Every earlier visit priced (A) as "keep the copy alive".  The `.rtl' dump
   of the 19-row body says there is no copy in the stream at all:

     (insn 43 (set (reg:SI 108)   (high:SI (symbol_ref ("D_80083780")))))
     (insn 44 (set (reg/v:SI 81)  (lo_sum:SI (reg:SI 108) (symbol_ref ...))))
     (insn 47 (set (mem/s:SI (plus (reg/v:SI 80) (const_int 8))) (reg/v 81)))
     (insn 50 (set (reg:SI 4 a0)  (reg/v:SI 81)))

   `reg/v 81' IS `m'.  `mips.md's `movsi' expander writes the `high' into a
   fresh pseudo and the `lo_sum' STRAIGHT INTO operands[0], so `m = &sym'
   is two insns at expand time and there is nothing for any pass to delete.
   (A) was never "a copy that dies"; it was "a copy that is never born".

   ----- SECOND, THE GATE THAT KILLS A COPY YOU DO WRITE.  cse.c:7498-7535,
   ----- "Special handling for (set REG0 REG1) where REG0 is the cheapest".
   Write the copy in C (`m2 = &sym; m = m2;') and cse1 does not delete it --
   it REWRITES THE PREVIOUS INSN'S SET_DEST and turns the copy into a dead
   store.  Measured: in the `.rtl' dump insn 44 sets reg 82 (`m2') and insn 47
   is `(set (reg/v 81) (reg/v 82))'; in the `.cse' dump insn 44 sets reg/v 81
   and insn 47 IS GONE.  The whole gate:

     if (n_sets == 1 && sets[0].rtl && GET_CODE (SET_DEST (sets[0].rtl)) == REG
         && NEXT_INSN (PREV_INSN (insn)) == insn
         && GET_CODE (SET_SRC (sets[0].rtl)) == REG
         && REGNO (SET_SRC (sets[0].rtl)) >= FIRST_PSEUDO_REGISTER
         && REGNO_QTY_VALID_P (REGNO (SET_SRC (sets[0].rtl)))
         && (qty_first_reg[reg_qty[REGNO (SET_SRC (sets[0].rtl))]]
             == REGNO (SET_DEST (sets[0].rtl))))
       {
         rtx prev = PREV_INSN (insn);
         while (prev && GET_CODE (prev) == NOTE) prev = PREV_INSN (prev);
         if (prev && GET_CODE (prev) == INSN && GET_CODE (PATTERN (prev)) == SET
             && SET_DEST (PATTERN (prev)) == SET_SRC (sets[0].rtl))
           { ... validate_change (prev, &SET_DEST (PATTERN (prev)), dest, 1); ... }
       }

   Two of its terms are reachable from C and ONE of them is cheap:
     * `qty_first_reg[...] == REGNO (dest)' -- the copy's DEST must be the
       quantity's canonical register.  `make_regs_eqv' (cse.c:838) grants that
       when the dest's last use is beyond `cse_basic_block_end' AND LATER THAN
       THE SOURCE'S last use.  So a source that OUTLIVES the dest refuses the
       transform.  Not used here (it needs a late use of `m2', and cse
       canonicalisation rewrites those back), but it is a second handle and it
       is recorded for the next park that meets this gate.
     * **`SET_DEST (PATTERN (prev)) == SET_SRC (sets[0].rtl)' with only NOTEs
       skipped: the insn that computed the copy's source must be IMMEDIATELY
       BEFORE the copy.**  ANY real insn between them refuses it.

   ----- THIRD, AND THIS IS WHY THE PARK'S OLD TABLE IS ALL 398/19: BREAKING
   ----- cse's GATE ALONE BUYS NOTHING, BECAUSE COMBINE THEN FOLDS THE PAIR.
   Four spellings, one gate each, measured at base 19:

     m2 + the STORE `n->unk_08 = m2;' between        **399/16**  (+1 word)
     m2 + `__asm__("");' between                       398/19  (INERT)
     m2 + `n++; n--;' between                          398/19  (INERT)
     m2, nothing between (the park's own old spelling) 398/19  (INERT)

   The two middle rows break cse.c:7511 and still lose, because `m2' then has
   exactly ONE use and **combine** substitutes the `lo_sum' into the copy and
   deletes it.  The store wins because it does BOTH jobs at once:
     1. it makes `prev' a `(set (mem ...) ...)', so cse.c:7511 fails;
     2. it is a SECOND USE of `m2' sitting between the `lo_sum' and the copy,
        so combine may not delete the `lo_sum' insn -- its dest is still
        needed -- and `can_combine_p' refuses.
   The `.cse', `.flow', `.combine' and `.regmove' dumps all still carry
   `(insn 50 (set (reg/v 81) (reg/v 82)))'.  sched1 then moves the store BELOW
   the copy (`.lreg' chain 43 -> 44 -> 50 -> 53 -> 55 -> 47), local-alloc gives
   reg 82 $v0 ("used 2 times across 7 insns in block 0") and `m' gets $fp, and
   the emitted words are the target's byte for byte:

     lui $2,%hi(D_80083780) / addiu $2,$2,%lo / move $fp,$2 / move $4,$fp
     ... jal func_8003DB4C / sw $fp,8($23)

   So the source is three lines and NO device:

     m2 = (UnkVec *)D_80083780;
     n->unk_08 = m2;
     m = m2;

   ----- FOURTH, (A)'s WORD WAS PAID FOR BY MOVING A PAIR, NOT BY REMOVING ONE.
   399/16 needed one word back.  Removing a pair cost 19 and 24 rows:
     `n++; n--;' removed (it was in the `else')            398/35
     `x++; x--;' removed                                   398/40
   But **`n++; n--;' only costs a word WHERE THE PARK HAD IT.**  A 111-site
   sweep of that pair on the no-pair body (canary every 12, 0 missing):
     59 sites  398/17   <- the plateau, ZERO words and still worth 18 rows
     12 sites  398/35   (i.e. inert)
     12 sites  398/50
      5 sites  398/68
      2 sites  399/16   <- the `else' branch: the park's old site, +1 word
      4 sites  399/18
      1 site each 398/18, 398/23, 398/41
   The pair now sits above `b = (u8 *)0x80010000;', with the 58 other
   plateau sites measuring the same.  **398/17.**

   ==================== (C) CLOSED.  8 ROWS, ZERO NET WORDS. ================

   ----- THE WIN CONDITION, WHICH ALSO EXPLAINS WHY BREAK 1 IS ALREADY RIGHT.
   `fill_slots_from_thread' (reorg.c:3457), for a conditional branch:

     if (condition == const_true_rtx
         || (! insn_sets_resource_p (trial, &opposite_needed, 1)
             && ! may_trap_p (pat)))

   with `opposite_needed = mark_target_live_regs (opposite_thread)'.  With
   `mostly_true_jump' <= 0, `fill_eager_delay_slots' tries the FALL-THROUGH
   thread first for ALL THREE breaks, and the three outcomes in our own body
   are explained by that one `if':
     break 1  fall-through insn `(set (reg 4 a0) (const_int 5001))' -- SETS
              $a0, which is needed at the opposite (join) thread, so it loses
              and reorg falls back to the join thread: slot `addu $a0,$fp,0'.
              CORRECT ALREADY, and this is why -e/-f/-g could not see the
              difference between break 1 and break 2 as a prediction question.
     break 2  fall-through insn `(set (reg 2 v0) (high D_8008146C))' -- sets
              nothing needed at the join and cannot trap, so it WINS.  THE
              FAULT.
     break 3  `redundant_insn' sees $a0 already set by break 2's slot, skips
              `addu $a0,$fp,0' and takes `addiu $s1,$zero,0x7'.  A CONSEQUENCE
              of break 2, exactly as -g said.
   -f's reading ("(C) needs a pseudo the allocator puts in $v0, live at the
   start of the join block") is the FIRST disjunct and it is correct.  It is
   not the only one.

   ----- AND THE SCAN CAN BE STOPPED OUTRIGHT, FOR NOTHING.  THE LOOP HEADER:

     for (trial = thread;
          ! stop_search_p (trial, ! thread_if_true) && (! lose || own_thread);
          trial = next_nonnote_insn (trial))

   and `stop_search_p' (reorg.c) returns 1 for

     case CODE_LABEL: return labels_p;           -- labels_p = ! thread_if_true
     case INSN:       return (GET_CODE (PATTERN (insn)) == SEQUENCE
                              || GET_CODE (PATTERN (insn)) == ASM_INPUT
                              || asm_noperands (PATTERN (insn)) >= 0);

   `thread_if_true' is 0 for the fall-through thread, so for THAT thread a
   CODE_LABEL stops the search -- and so does an ASM_INPUT insn, on either
   thread.  **One instruction-free `__asm__("");' as the first statement after
   break 2's `if' block stops the fall-through scan before it examines
   anything**, `fill_eager_delay_slots' falls through to its target-thread
   call, and break 2's slot becomes `addu $a0,$fp,$zero' -- the target's own
   missing word.  Break 3 then takes `addiu $s1,$zero,0x7' by the
   `redundant_insn' cascade above.  Measured:

     `__asm__("");' after break 2                   **399/9**  (+1 word)
     ... and `x++; x--;' removed                    **398/9**
     `__asm__("");' after break 1 instead             398/17   (INERT -- break
                                                      1 already loses its
                                                      fall-through on its own)
     after break 1 AND break 2                        399/9    (= break 2 alone)

   ----- AND THE WORD IS NOW FREE, WHICH RETIRES THIS PARK'S STANDING CLAIM
   ----- THAT "(C) ADDS A WORD AND THE CHEAPEST PAIR TO GIVE IT BACK COSTS 17".
   On the 398/17 body the `x++; x--;' pair is a PURE WORD AT ZERO ROWS:
     `x' pair removed, nothing else      397/17   (same 17 rows, one word short)
   so deleting it pays (C)'s word and costs nothing.  The claim was true of
   the 398/44 and 398/19 bodies and is false of this one; it is the park-table-
   goes-stale-when-the-allocation-moves case again.

   ----- WHY AN ASM, AND WHAT WAS TRIED FIRST.  The device is instruction-free
   (`__asm__("")' assembles to nothing; the word counts above are the proof).
   The three non-asm routes to the same stop, and why each fails here:
     * a CODE_LABEL would do it, but an unreferenced label is deleted by jump1
       and the only spelling that puts a REFERENCED one after break 2 inverts
       the branch (`beqz' where the target has `bnez' at 0x800166C0) and adds
       a `j'.
     * `do { } while (0)' leaves no insn at all, and agent -d already proved
       no instruction-free basic-block boundary survives jump1.
     * `may_trap_p' needs the first fall-through insn to be a MEM.  Every way
       of putting one there (a store, or a stack-local load like `x++; x--;'
       moved into the loop) costs a word in a position where the target has
       `lui $v0,%hi(D_8008146C)'.
   Note the scan is `(! lose || own_thread)', so a LOSING first insn is not
   enough on its own -- the scan continues through an owned thread.  It
   happens to lose anyway here, because everything after the `lui' either
   reads or re-sets $v0, which is then in `set'.  The asm does not depend on
   that accident.

   ============ (F) THE 40/41 TRANSPOSITION CLOSED.  2 ROWS, 0 WORDS. ========
   The park counted this inside (A) ("+ 40") and -d called it "one
   materialisation sitting one basic block too early".  It is neither:

     target  lui $v0,%hi(D_800814A8) / addiu $s5,$s7,0x20 / sw $s5,%lo(..)($v0)
     ours    addu $21,$23,32 / lui $2,%hi(D_800814A8) / sw $21,%lo(..)($2)

   -- the same three insns with the first two swapped, and the `.sched' trace
   prints the decision:

     ;; ready list at T-11: 73 (7f000001) 75 (7f000001), now 75 73

   insn 73 is `(set p (plus n 32))', insn 75 is `(set (reg 112) (high
   D_800814A8))'.  BOTH carry `adjust_priority's LAUNCH_PRIORITY, because
   `birthing_insn_p' holds for both (plain REG dest, dest in `bb_live_regs',
   `reg_n_sets == 1'), so it is a PRIORITY TIE; `rank_for_schedule' then falls
   through its class key to its last key

     return INSN_LUID (tmp) - INSN_LUID (tmp2);   -- tmp is *y, tmp2 is *x

   which makes the HIGHER LUID `ready[0]'.  sched.c schedules a block
   BACKWARD, so the higher-LUID winner is placed LATER -- and insn 75 has the
   higher LUID because it belongs to the NEXT statement.  To get the target's
   order the `addiu' must be the higher LUID, i.e. the `high' must be
   generated first; and `expand_assignment' emits the LHS address insns
   BEFORE `store_expr' expands the RHS.  So fold the two statements into one:

     D_800814A8 = (u32)(p = (u8 *)n + 0x20);        **398/7**

   No device, no word, two rows.  (Control: swapping `D_800814A8 = (u32)p;'
   with `D_800E3D7C = p;' is inert at 398/9.)
   **THIS IS THE FIRST TIME A sched1 PRIORITY TIE ON THIS PARK HAS BEEN
   STEERED FROM C, AND (E)'s POSITION HALF IS THE SAME TIE.**  See below.

   ----- DEVICES ON THIS BODY, RE-PRICED AT BASE 7.
     `n++; n--;' above `b = (u8 *)0x80010000;'   18 rows, ZERO words
     the final `if (g)' duplicated arm           10 rows, ZERO words
                                                 (device removed: 398/17)
     `__asm__("");' after break 2                 8 rows, ZERO words
     `x++; x--;'                                 GONE -- it was a pure word
                                                 at zero rows, and (C)'s word
                                                 is what it now pays for.

   ----- (E): FOUR PROBES ON THE 398/7 BODY, ALL WORSE OR INERT.
     `g++; g--;' below `g = (u8 *)&D_80083160;'            398/18
     a duplicate `g = (u8 *)&D_80083160;' (second set)     398/7  (INERT --
       cse1 deletes the redundant second set, so `reg_n_sets' stays 1 and the
       birthing boost does NOT die.  This is why -e's "give `g' a second set"
       family needed real statements to fire at all.)
     `g = ...' moved above `b = (u8 *)0x80010000;'         398/7  (inert)
     final `if (g)' device removed                         398/17
     device removed + `g++; g--;'                          398/27
   So (E) is unchanged in kind by this visit's three closures, and -h's
   pricing of its one known route (-61) stands.
   **AND ONE NEW NEGATIVE THAT NARROWS (E), FROM READING THE 398/18 DIFF
   RATHER THAN ITS SCORE: KILLING THE birthing BOOST DOES NOT MOVE `g''s
   MATERIALISATION.**  With `g++; g--;' the boost dies (-e's finding, and
   `reg_n_sets' is 3), and `g''s `lui'/`addiu' STILL land at our positions
   324/332 -- not at the target's tail-block 2 and 4.  What the 11 extra rows
   buy is a reshuffle of the `k' chain and the `%lo(D_800120A2)' loads, not a
   move of `g'.  So (E)'s POSITION half is not the `adjust_priority' boost at
   all, which is where -d, -e and -g all pointed it; the pair is being placed
   as late as its first use allows (its use is the `sh $v1,0xC4' at 340) and
   the question is what forced the target's copy 38 words EARLIER than its
   own first use.  Do not spend another visit on the boost.

   ----- THE FIVE TOOL SWEEPS, RUN TWICE, SERIALLY, EACH WITH ITS OWN
   ----- AZURE_SCRATCH AND TMPDIR, NO `--jobs'.  ALL TEN RUNS EMPTY.
   On the 398/17 body, every tool independently reported base 17:
     widthsweep  no width change helps
     stmtsweep   3 movable assignment(s), no safe move helps
     partsweep   `(UnkVec *)D_80083780' -- 2 names ['m','m2'], 2 partitions,
                 no partition helps
     refsweep    20 names, 2950 insertion points, no cancelled pair helps
     devsweep    1 device already in the body; 104 statements x 20 names =
                 2184 per round, no wrapper helps
   And again on the 398/7 body, every tool reporting base 7:
     widthsweep  no width change helps
     stmtsweep   3 movable assignment(s), no safe move helps
     partsweep   2 names ['m','m2'], 2 partitions, no partition helps
     refsweep    20 names, 2910 insertion points, no cancelled pair helps
     devsweep    1 device already in the body; 102 statements x 20 names =
                 2142 per round, no wrapper helps
   TEN RUNS, TEN EMPTY VERDICTS, and all ten reported the body's own base
   (17 or 7), so none was contaminated.  Every row this visit bought came from
   a dump plus three lines of compiler source; not one came from a sweep.

   NEXT AGENT, IN ORDER (agent lo16-65b8-i -- SUPERSEDED BY -j's LIST ABOVE,
   which closed the (E) item below on two mechanisms).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * (A), (B), (C), (D), the `n' row and the 40/41 transposition.  All in
       the body.
     * (A)'s cse.c:7498 gate: `__asm__("")' or `n++; n--;' between the
       `lo_sum' and the copy is INERT, because combine then folds the pair.
       Only a SECOND USE of the intermediate between them works, and the
       store is the one the function already has.
     * (C): an asm after break 1 is inert; break 1 loses its own fall-through
       on the `insn_sets_resource_p' disjunct.
     * (E) on this body: the five probes above.
     * All five tool sweeps at base 17 and at base 7.

     1. (E), 7 rows, and it is the ONLY thing left.  -h priced its one known
        route at -61 and that pricing stands.  **But its position half is a
        sched1 question of exactly the shape (F) turned out to be**, and (F)
        is now closed by a C spelling that changed which of two tied insns had
        the higher LUID.  -e closed "a second set on `g'" by measurement and
        -g re-read `birthing_insn_p' without a handle; neither had the LUID
        tie-break in hand, and neither tried to move `g''s `high' insn's LUID
        rather than to kill its boost.  `g''s `lui'/`addiu' have to land at
        tail-block positions 2 and 4; they currently land where the backward
        scheduler puts a BOOSTED insn, i.e. as late as its first use allows.
        The question to ask is not "how do I kill the boost" (that is -e's
        28 measurements and it is a regression) but "which tail-block insn
        must be BOOSTED AND HIGHER-LUID so that `g''s pair is picked last" --
        and note the new negative above: the boost is NOT what holds the pair
        where it is, because killing it leaves the pair at 324/332.
     2. Nothing else.  If (E) does not move, 398/7 is the number to bank.
   ==========================================================================
   AGENT lo16-65b8-h, 2026-12-01.  STILL 19.  NO CHANGE TO THE BODY.
   (E) CLOSED.  THE HOIST **CAN** BE REFUSED AT ZERO WORDS -- AND THE REFUSAL
   IS WHAT COSTS 60 ROWS, NOT THE CARRIER.  (C)'s LAST IDEA CLOSED TOO.
   ~58 measurements, ALL SERIAL, 0 missing, 14 canaries, every canary read
   398/19.  Baseline re-confirmed FIRST from a pristine `git show HEAD:csrc/
   ovl_dng_lo16.c' + parksplice of this park: 398 words, 19 aligned rows;
   `onefunc.py' reproduced 398/19 at ~0.1 s a candidate.  csrc/, include/,
   splat/ and tools/ untouched.  No sweep tool was run (the body did not
   change, and -e's five at base 19 still stand).

   ----- FIRST, THE SOURCE LINE -g's ARITHMETIC WAS MISSING, AND IT RETIRES
   ----- "a one-set carrier whose `lo_sum' is not a movable" AS IMPOSSIBLE.
   -g priced the hoist off `savings 2 / lifetime 2' but did not have the line
   that produces the 2s.  It is `force_movables' (loop.c:1310-1322), the whole
   function:

     for (m1 = movables; m1; m1 = m1->next)
       if (!m1->partial && !m1->done)
         {
           int regno = m1->regno;
           for (m = m1->next; m; m = m->next)
             if (INSN_UID (m->insn) == regno_last_uid[regno] && !m->done)
               break;
           if (m != 0 && m->set_src == m1->set_dest && m->consec == 0)
             m = 0;
           if (m != 0)
             {
               m->forces = m1;
               m1->lifetime += m->lifetime;
               m1->savings += m1->savings;      <-- i.e. doubles it
             }
         }

   So the `high''s OWN savings is 1 and its own lifetime is 1; the `lo_sum'
   being a later movable at `regno_last_uid[high]' doubles the savings to 2 and
   adds the `lo_sum''s lifetime, giving 2.  Checked against the dump: 481
   (regno 217) 1->2 and 1+1=2; 497 (regno 221) 1+2=3 because 498's lifetime is
   2; 509, 525, 537, 553 all 1+1=2.  Also confirmed: `m->savings =
   n_times_used[regno]' (loop.c:893) and `n_times_used' is a `bcopy' of
   `n_times_set' (loop.c:696), so savings counts SETS, not uses -- every
   address `high' here starts at savings 1.

   **AND THE FORCES LINK CANNOT BE BROKEN FROM C.**  Enumerated against the
   source, every way the search above can come back empty:
     * the `lo_sum' is not in the movables list.  It is admitted unless
       `may_not_optimize[lo_sum_dest]' or `n_times_set[lo_sum_dest] != 1'
       (loop.c:747, :807) -- and `count_loop_regs_set' (loop.c:3107) sets
       `may_not_optimize' ONLY for an explicit `(clobber (reg))', for a reg set
       in two basic blocks of the loop, or for a reg set twice with a use
       between.  All three need TWO SETS of that pseudo, and the `lo_sum' dest
       is a COMPILER TEMP: C has no way to set it twice.  That is the park's
       two-set user-name carrier, which is the only reason it works.
     * `regno_last_uid[high]' points somewhere else.  `loop.c:480' re-runs
       `reg_scan' at the top of `loop_optimize', so the staleness the comment
       in `force_movables' worries about ("CSE does not update
       regno_last_uid") cannot be arranged.
     * the `m->set_src == m1->set_dest' escape at :1316 needs a later movable
       that is a BARE REGISTER COPY of the `high''s dest.  Not expressible.
     * `m1->done' / `m1->partial': `ignore_some_movables' sets `done' only
       inside a libcall range, and `partial' only for the `(set (reg) 0)' of a
       zero-extend.
     * killing the `high' instead kills the `lo_sum' for free (its
       `invariant_p' needs the `high' marked invariant at :807), but the `high'
       is admitted through the SAME gate and its dest is also a temp.
   So savings 2 and lifetime >= 2 are FORCED for a (high, lo_sum) pair, and the
   refusal condition is exactly `29 * 2 * 2 = 116 < insn_count'.  **Only
   `insn_count' is left.**  -g's "or a one-set carrier whose `lo_sum' is not a
   movable" is not a thing.

   ----- AND `insn_count' IS INFLATABLE AT ZERO BYTES.  THE FIRST ZERO-WORD
   ----- REFUSAL THIS PARK HAS EVER HAD.
   `count_loop_regs_set' does `++count' for EVERY insn with
   `GET_RTX_CLASS (GET_CODE (insn)) == 'i'' (loop.c:3121) -- it does not care
   whether the insn emits anything.  An instruction-free `__asm__("");' is one
   such insn and assembles to nothing.  Measured in the `-dL' dump: five of
   them at the top of the do-while took the loop from `477 to 577: 45 real
   insns' to `477 to 587: 50 real insns'.  One asm, one insn, zero words.

   With K empty asms immediately after the do-while's `{', `insn_count' is
   45+K and the verdicts follow -g's arithmetic exactly, position for position.
   The window that reproduces THE TARGET'S OWN HOIST SET is
   `insn_count' in [117,174], i.e. **K in [72,129]**:
     481  29*2*2=116 < insn_count      REFUSED, threshold stays 29
     482  forces 481, not done         "not safe", stays
     497  29*2*3=174 >= insn_count     MOVED, T->26
     498  forces 497, done             MOVED, T->23
     509  23*2*2= 92 < insn_count      REFUSED
     525/537/553  92 < insn_count      REFUSED
   and the `-dL' dump on the K=72 body prints precisely that.  MEASURED, all
   word-exact and all on the plateau:
     K=72, 80, 100, 129  (asms at the loop top)        **398/80**
     K=175 (insn_count 220 > 174, so 497 refused too)    397/94
   versus the park's only previously known carrier, a two-set user name:
     `ga' = D_800DD078 + D_800DD0A8, two sets                400/82
     control: `ga'/`gb', ONE SET EACH (the park's control)   398/19  (inert)
   **So the hoist refusal is now available at ZERO WORDS and TWO ROWS BETTER
   than the carrier -g said was the only one.  -g's stated requirement
   ("without the word") is MET.  It still does not pay.**

   ----- WHY IT DOES NOT PAY, AND WHY THAT IS THE REFUSAL AND NOT THE CARRIER.
   The two carriers are completely unrelated -- one adds 72 zero-byte insns in
   the loop, the other renames two addresses onto one two-set local -- and they
   land 2 rows apart (398/80 and 400/82) with THE SAME systematic fault: a
   four-cycle in the callee-saved assignment.  Ours against the target:
     p    $s4   (target $s5)        E3CF8's address  $s2   (target $s4)
     r    $s5   (target $s6)        E3D80's giv      $s6   (target $s2)
   That is ~40 of the ~60 new rows, as pure `R' renames spread over the whole
   body (170..367).  The BASELINE -- hoist taken, 216/226 in memory, reload
   rematerialising them -- reproduces the target's four registers EXACTLY.
   Mechanism: the refusal moves 6 insns from before the loop to inside it, so
   `reg_live_length' moves the other way for the pre-loop quantities and the
   loop-crossing ones, and `allocno_compare's priority
   (refs^2 * log / live_length) reorders.  It is a PRIORITY change, not a tie:
   SIX different orders of the seven pointer declarations (`n m r p q b g',
   `p' before `r', `r' first, `p' first, `g' last, fully reversed) are BYTE-
   IDENTICAL at K=0 (398/19) and at K=72 (398/80) -- twelve probes, no
   variation at all, so pseudo numbering is not a handle on it.

   ----- THE PAIRED CHANGE WORKS.  -g's CHAIN IS VINDICATED AND STILL LOSES.
   Refusal + Route B's `g' (set above the `for (i = 0; i < 2; i++)') + the
   final-`if' device removed:
     K=72 + `g' moved + device removed                 **398/79**
     K=72 + `g' moved + device kept                      398/81
     K=72 + device removed, `g' where it is              398/90
     K=72 alone (Route A's `g' and device)                398/80
   In the 398/79 body:
     * `.greg' prints **NO `Spilling' line at all** -- the reload
       rematerialisation that `reload1.c:3925' was ordering is simply gone, so
       the whole `order_regs_for_reload' question -g opened is MOOT once the
       hoist is refused;
     * `.lreg' Register 86 (`g') "used 3 times across 104 insns", no "crosses
       N calls" clause, and `g' IS EMITTED IN $t0;
     * (E)'s two REGISTER rows -- `R340 sh v1,196(s2)' and
       `R350 lhu v0,198(s2)' -- are **GONE from the diff**, exactly as -g
       predicted, and so are the `+324 lui a2' / `+331 addiu s2,a2' pair.
   So the prerequisite is real, it is reachable, and the pair does what the
   park said it would.  It buys **ONE NET ROW** (80 -> 79), because `g''s
   address still lands at tail-block positions 1 and 2 (`+281 addiu t0,v0,0',
   `+282 lui a2,0x8001') instead of the target's 2 and 4, so (E)'s POSITION
   half and the 3 shared X rows survive -- and all of that sits on top of the
   refusal's ~60.  **(E) is worth -61.**

   ----- WHAT THAT MEANS FOR -g's READING OF THE TARGET, STATED AS MEASURED.
   -g concluded "in the ROM the do-while's addresses were NOT hoisted".  The
   target listing agrees for five of the six and ALSO SHOWS SOMETHING THE PARK
   DOES NOT RECORD: `D_800E3D80' **is** hoisted in the ROM, and strength-
   reduced into a biv --
     80016878 lui   $v0, %hi(D_800E3D80)     (before the loop label)
     8001687C addiu $v0, $v0, %lo(D_800E3D80)
     80016884 addiu $s2, $v0, 0x1C
     800168D8 addiu $s2, $s2, -0x4           (in the loop)
   which is exactly insn 497/498 moved, i.e. our baseline's and our K=72
   body's verdict for it.  So the target's hoist set is {D_800E3D80} and the
   K in [72,129] window reproduces it exactly.  But the target's four
   callee-saved registers are reproduced ONLY by the body that ALSO hoists
   D_800DD078 and D_800DD0A8 and lets reload rematerialise them.  Both cannot
   be true of one compile, so one of the two is a coincidence of this body --
   and since the baseline is 61 rows ahead, the hoist-taken one is the one to
   keep.  Either way **there is nothing further to spend here**: the refusal is
   the only route to $t0 for `g', it is now priced from two independent
   carriers, and it is a 61-row regression.

   ----- (C): ITS ONE UNMEASURED IDEA IS MEASURED AND NEGATIVE.
   -g left exactly one idea for (C), "worth one splice, not more": make
   `xx'/`yy' live-in to the join block by assigning them after the last call on
   each incoming path, expecting `find_cross_jump' to merge the copies back.
   Done, five paths (the three `break's, the loop-exit `break', and the end of
   the `else'):
     `xx = x; yy = y;' on all five paths, join copy KEPT      398/19  (INERT)
     ... on all five paths, join copy REMOVED                 398/30
     ... on the four loop paths only, join copy REMOVED       399/36
     ... on break 1 only, join copy kept                      398/19
     ... on the `else' only, join copy kept                   398/19
   `find_cross_jump' does merge them straight back -- the all-five-plus-join
   body is BYTE-IDENTICAL to the park -- so the device cannot make them
   live-in, and removing the join copy to force it costs 11 rows.  **(C)'s
   carrier search is closed on this axis.**

   ----- ONE NEW OBSERVATION ON (A), NOT CHASED.  It is the only item left.
   The target's two sibling address-to-pointer-local assignments differ, and
   the difference is visible in the listing:
     80016624 lui   $v0, %hi(D_80083780)     `m' -- HAS the extra copy
     80016628 addiu $v0, $v0, %lo(D_80083780)   (high and lo_sum SHARE $v0)
     8001662C addu  $fp, $v0, $zero             <- row 29, the missing word
     80016630 addu  $a0, $fp, $zero
     80016640 lui   $v0, %hi(D_80082E80)     `r' -- has NO extra copy
     80016644 addiu $s6, $v0, %lo(D_80082E80)   (lo_sum straight into $s6)
     80016648 addu  $a0, $s6, $zero
   So in the ROM `m''s address went into a BLOCK-LOCAL temp (high and lo_sum
   sharing one register, `find_free_reg's half-open range) and was then COPIED
   into the global `m', while `r''s lo_sum was emitted straight into `r'.  Our
   body emits `r''s shape for BOTH (`addiu s8,v0,0', no copy), and `m' is
   already in $fp/$s8 -- the same hard register the target uses -- so (A) is
   not a register-choice fault at all: it is that our `m''s FIRST SET IS the
   `lo_sum' insn, where the ROM's is a `(set m temp)' copy.  `m' has two sets
   in our body already (the top-level one and the one inside
   `do { m = ...; } while (func_800A4E2C(...) < 0);'), so "make `m' global" is
   not the missing ingredient either.  What is wanted is a `m = <temp>' whose
   temp cse1 will not re-materialise -- which is the family -e closed, so this
   is an observation and NOT a recommendation.

   ----- WHAT IS CLOSED BY THIS VISIT -- DO NOT SPEND IT AGAIN.
     * **(E), ENTIRELY.**  Two independent zero/two-word carriers for the
       hoist refusal, the paired change measured and working, 398/79 best,
       61 rows behind the park.  Nothing about `order_regs_for_reload',
       `global.c:927' or `g''s register is live any more: refuse the hoist and
       the spill disappears, and refusing the hoist is what costs the rows.
     * The `force_movables' impossibility proof above: no one-set carrier can
       make a `lo_sum' a non-movable.
     * `insn_count' inflation as a lever in general here: K<=5 is byte-inert
       (398/19), K=10 already 398/49 and K=20 398/72 WITH THE HOIST SET
       UNCHANGED, so the device is only usable at volumes that have already
       moved the allocation.  (Also: `i++; i--;' inside this do-while is NOT a
       usable pad -- it gives `i' extra sets, `reg 87' stops being a biv, the
       `addiu $s2,$s2,-0x4' giv dies and the body comes out 397 words:
       2, 5, 10 pairs all 397/107, 36 and 60 pairs 397/112.)
     * Declaration order of the seven pointer locals: six orders, inert at
       K=0 and at K=72.
     * (C)'s live-in-via-the-four-paths idea, five bodies above.

   NEXT AGENT, IN ORDER (agent lo16-65b8-h, the CURRENT list).
     1. (A), 5 rows, with the new `m'-versus-`r' observation above.  It is the
        ONLY cluster on this park that has not been closed on a mechanism, and
        -e's reason for calling it dead (the address is a constant that cse1
        re-materialises) is about the SECOND-USE family, not about the
        `m = <temp>' shape.  Low confidence, but it is what is left.
     2. Nothing else.  (B), (D), (C) and (E) are all closed on mechanisms, and
        the `n' row is the price of a device the park needs.  **Consider
        recommending this park be left at 19 and the 398 words banked.**
   ==========================================================================
   AGENT lo16-65b8-g, 2026-12-01.  STILL 19.  NO CHANGE TO THE BODY.
   ROUTE B RETIRED WITH A MECHANISM; (E) NOW HAS A NAMED PREREQUISITE.
   54 probes plus 5 tool sweeps, ALL SERIAL, 0 missing, 10 canaries, every
   canary read its base (19 on Route A, 24 on Route B).
   Baselines re-confirmed FIRST from a pristine `git show HEAD:csrc/
   ovl_dng_lo16.c' + parksplice of this park: 398 words, 19 aligned rows, and
   `onefunc.py' reproduced 398/19 at 0.10 s a candidate.  Route B's standalone
   (copied from .agentwork/lo16-65b8-f/v_P2) reproduced 398/24.
   csrc/, include/, splat/ and tools/ untouched.

   ----- THE WHOLE RESIDUE, AS A TABLE OVER FOUR MEASURED BODIES.  READ THIS
   ----- FIRST; IT REPLACES EVERY EARLIER ACCOUNT OF (E).
   Twelve of the 19 rows are (A) 5 + (C) 6 + the `n' pair 1 and are the same in
   every body.  The other rows are `g' and the do-while, and they trade:

     body                      g's reg  do-while  g pos  g reg  shared X  total
     ROUTE A (the body below)    $s2       $t0       2      2       3        19
     ROUTE B (g above i-loop,
              device removed)    $t0       $t1       3      0       3        24
     ROUTE B + device restored   $s2       $t0       3      2       3        20
     A, device removed           $a2       $t0      (26 rows; `g' block-local)

   "shared X" is the three X rows at target 299/300/302 -- the `x' pair's
   `lbu v0,16(sp)' word sitting where the target has `lui $s1,%hi(D_800120A2)'
   and `lui $t0,%hi(D_80083160)'.  THOSE THREE ROWS ARE IDENTICAL IN EVERY
   BODY and they are part of the same fault as "g pos": they close only when
   `g''s `lui'/`addiu' land at tail-block positions 2 and 4.
   So, priced exactly:
     * putting `g' in $t0 is worth **2 rows** (R340/R350) and costs **6**;
     * Route A's `g' SET POSITION (in the tail block) is a row better than
       Route B's (above the i-loop): 2 position rows against 3.
   Route B's whole claim was "(E) CLOSED".  It is not closed -- it closed the
   2 register rows and opened 6 elsewhere.  Route A is optimal.

   ----- WHY $t0 FOR `g' AND $t0 FOR THE do-while ARE MUTUALLY EXCLUSIVE.
   ----- ONE LOOP IN `order_regs_for_reload', AND IT IS NOT A CONFLICT, NOT A
   ----- PRIORITY AND NOT `find_reg'.
   The dispatcher asked for `allocno_calls_crossed' on the do-while's two
   symbol addresses first.  From `.lreg' on the ROUTE B body, scoped to this
   function's own `;; Function' section:
     Register 216  addr of D_800DD078   3 refs / 90 insns; crosses 3 calls
     Register 226  addr of D_800DD0A8   3 refs / 86 insns; crosses 3 calls
     Register 86   `g'                  3 refs / 104 insns; NO calls clause
   So both DO cross calls, `global.c:927' hands them `call_used_reg_set' as
   `used1', and **neither $t0 nor $t1 is reachable for them by allocation at
   all** -- the question was never which of the two.  ($t0 is also absent from
   `;; 216 conflicts:' entirely, so the conflict reading would mislead again.)
   They cross 3 calls because `loop.c' HOISTS them out of the do-while; the
   `-dL' dump on the Route B body reads

     Loop from 477 to 577: 45 real insns.
     Insn 481: regno 217 (life 2), move-insn savings 2            moved to 1014
     Insn 482: regno 216 (life 1), move-insn forces 481 savings 1 moved to 1016
     Insn 497: regno 221 (life 3), move-insn savings 2            moved to 1018
     Insn 498: regno 220 (life 2), move-insn forces 497 savings 1 moved to 1020
     Insn 509: regno 227 (life 2), move-insn savings 2            moved to 1022
     Insn 510: regno 226 (life 1), move-insn forces 509 savings 1 moved to 1024
     Insn 525: regno 231 (life 2), move-insn savings 2            not desirable
     Insn 537: regno 237 (life 2), move-insn savings 2            not desirable
     Insn 553: regno 241 (life 2), move-insn savings 2            not desirable

   i.e. D_800DD078, D_800E3D80 and D_800DD0A8 are hoisted and D_800E3CF8,
   D_800DD090 and D_800E3D48 are not.  No callee-saved register is free for
   216/226 either, and the `flag_caller_saves' retry at `global.c:1086' is
   refused because `CALLER_SAVE_PROFITABLE(3 refs, 3 calls)' is false.  So both
   go to MEMORY carrying `REG_EQUIV (symbol_ref)' and **reload rematerialises
   them in a SPILL REGISTER** -- which is why the lui/addiu still appear inside
   the loop body and why Route A matches the target there byte for byte by a
   completely different route than the target used.

   WHICH spill register is the entire 6 rows, and one loop decides it:

     reload1.c:3925   if (hard_reg_n_uses[i].uses == 0 && call_used_regs[i])
                        potential_reload_regs[o++] = i;

   `order_regs_for_reload' offers reload, FIRST and in ASCENDING REGISTER
   NUMBER, only the call-used hard regs TO WHICH NO PSEUDO IS ALLOCATED.  The
   not-call-used uses==0 group follows (`:3930') and everything with uses != 0
   goes last, sorted by increasing uses (`:3943').  `hard_reg_n_uses[r]' counts
   `reg_n_refs' of every pseudo with `reg_renumber == r', plus a half bonus for
   a local-alloc one, so ANY pseudo in reg 8 makes reg 8 ineligible for the
   first group.  Measured both ways in `.greg':
     ROUTE A  `g' is in $s2, nothing is in reg 8  ->  `Spilling reg 8.'  (x2)
     ROUTE B  `g' IS in reg 8                     ->  `Spilling reg 9.'  (x2)
   and reg 9..15 are empty in both bodies, so reg 9 is always the next one up.
   **Therefore every body in which `g' is an allocated pseudo in $t0 pays those
   six rows, whether `g' is block-local or global.**  Route B + the device
   restored is the control: `g' back in $s2, the do-while rows GONE, the two
   register rows BACK, 398/20.  Four bodies, two directions, one rule.

   ----- SO (E) HAS A PREREQUISITE AND IT IS THE loop.c HOIST.
   The target has $t0 for BOTH.  Under hoist+reload that is impossible, and the
   target's `g' is certainly an ALLOCATED pseudo rather than a reload: a reload
   of a pseudo whose `REG_EQUIV' is `symbol_ref D_80083160' substitutes the
   constant and folds the offsets, giving `lui' plus `sh %lo(D_80083160+0xC4)',
   while the target has a separate `addiu $t0,$t0,%lo(D_80083160)' with
   `0xC4($t0)' and `0xC6($t0)'.  So in the ROM the do-while's addresses were
   NOT hoisted: each was a block-local quantity and `local_alloc' gave it $t0,
   the `high' and the `lo_sum' dest sharing it because `find_free_reg's range
   is half-open.  No reload is involved anywhere in the target's do-while.
   **The order is therefore: refuse the hoist FIRST; only then is `g' in $t0
   free.**  Six visits have worked on `g' and none has looked at the hoist.
   This is a paired change in the strict sense: the hoist refusal alone is
   worthless on Route A, which already matches the do-while, and `g' in $t0
   alone is 6 rows for 2.

   ----- THE HOIST'S ARITHMETIC, EXACT, AND IT PINS `threshold' TO [24,29].
   ----- (THE BRIEF SAYS "do not quote a threshold constant"; THIS IS A BOUND
   ----- DERIVED FROM 22 VERDICTS, AND IT EXCLUDES THE HARD-FLOAT CANDIDATE.)
   Three facts from `loop.c', all needed and the third missing from every
   earlier reading of this function:
     * `loop.c:1730'  moved when  already_moved[regno]
                                  || threshold * m->savings * m->lifetime
                                     >= insn_count
                                  || (m->forces && m->forces->done
                                      && n_times_used[m->forces->regno] == 1)
     * `loop.c:1710'  insn_count *= 2, but ONLY when `moved_once[regno]' -- the
       reg was moved out of an INNER loop.  Not once per movable moved.
     * `loop.c:1818' AND `loop.c:2003'  **threshold -= 3 for every movable
       actually moved** ("The more regs we move, the less we like moving
       them").  Both sites are in the `m->move_insn' and the general branch, so
       every movable here decays it; only the `m->partial && m->match' branch
       does not.  `insn_count' is the dump's "45 real insns" (`loop.c:690',
       printed `:699').
   With threshold 29 that reproduces ALL TWENTY-TWO verdicts across this body's
   FIVE loops, position for position.  The do-while, insn_count 45:
     481  29*2*2=116 >= 45 moved, T 29->26     497  23*2*3=138 >= 45 moved
     482  forces 481 (third disjunct) T->23    498  forces 497        T->17
     509  17*2*2= 68 >= 45 moved, T->14        525  11*2*2= 44 < 45  REFUSED
     510  forces 509                  T->11    537, 553 likewise refused, and
                                               526/538/554 print "not safe"
                                               because their `forces' is not
                                               done.
   T0=30 would have moved 525 and T0=23 would have refused 509, so **threshold
   is in [24,29]**.  29 is `(loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)'
   with 28 non-fixed regs, i.e. SOFT float; the hard-float candidate 61 is
   excluded.  The earlier reading in the brief that bounded it to [13,22] from
   this very function did not know about the `threshold -= 3' decay.
   To refuse 481 at its list position needs `T*4 < 45', i.e. T <= 11, i.e.
   5 to 6 MOVED movables ahead of it -- and 481 is the FIRST movable in the
   list, because `D_800DD078[i]' is the loop's first statement.

   ----- AND THE HOIST **CAN** BE REFUSED IN PLAIN C.  FIRST TIME ON THIS PARK.
   ----- THE CARRIER COSTS A WORD AND THE REFUSAL CASCADES.  ALL MEASURED.
   `scan_loop' (`loop.c:798-808') admits a movable on `n_times_set[dest] == 1'
   or `consec_sets_invariant_p'.  A compiler temp always passes the earlier
   three-case gate at `:790' through clause 2 (`! REG_USERVAR_P'), so there is
   no way to refuse one there.  But ONE USER NAME carrying TWO addresses gives
   its `lo_sum' dest two NON-CONSECUTIVE sets, so the `lo_sum' stops being a
   movable -- and that drops the matching `high''s `m->savings' and
   `m->lifetime' from 2/2 to **1/1** (`m->savings = n_times_used[regno]',
   `loop.c:893'), and 29*1*1 = 29 < 45.  The `-dL' dump on that body:
     Insn 481: regno 217 (life 1), move-insn savings 1 not desirable
     Insn 510: regno 226 (life 1), move-insn savings 1 not desirable
   and the emitted loop body then has `lui $v0,%hi(D_800DD078)' /
   `addiu $v1,$v0,%lo' at the target's own positions.  TWO PROBLEMS, both
   measured, neither solved:
     1. THE DECAY CASCADES.  The two freed decays let D_800E3CF8 (527) and
        D_800DD090 (539) through, and the target keeps both in the loop.
        Pairing those into a second name refuses them too, which is the
        target's pattern -- and every pairing costs a word:
          `ga' = D_800DD078 + D_800DD0A8                        400/81 (B)
                                                                400/82 (A)
          `ga' = those three (DD078, DD0A8, DD090)              401/110 (B)
                                                                401/111 (A)
          `ga' pair + `gb' = D_800E3CF8 + D_800E3D48            399/70 (B)
                                                                399/71 (A)
          `ga' triple + `gb' pair                               399/66 (B)
                                                                399/67 (A)
          `gb' pair ALONE, no `ga'                              399/56 (B)
                                                                399/51 (A)
     2. THE REGISTER SHAPE IS WRONG.  A multi-set name is not block-local
        (`local-alloc.c:470-474', deaths != 1), so it goes to global alloc and
        the `high' and the `lo_sum' dest no longer share one register:
        `lui $v0 / addiu $v1,$v0' against the target's `lui $t0 / addiu $t0'.
   CONTROL, and it is the clean one: **a FRESH NAME PER SET is INERT.**
   `ga' = D_800DD078 and `gb' = D_800DD0A8, one set each, measures 398/19 on
   Route A and 398/24 on Route B -- byte-neutral, because one set each keeps
   them movables and they are hoisted exactly as the temps were.  So the lever
   is specifically TWO SETS, not "name the address".

   ----- (E) RE-READ AS A LIVE-RANGE PACKING FACT, WHICH IS WHY $a2.
   With the final-`if' device removed (and with or without a pure-input asm on
   `g'), `g' is a BLOCK-LOCAL quantity in the tail block with ONE
   materialisation -- the park's older claim that `%hi(D_80083160)' is
   re-materialised TWICE is STALE; on this body it is not:
     `.lreg'  Register 86 used 3 times across 24 insns in block 22
     emitted  lui $6,%hi(D_80083160) ... addiu $6,$6,%lo ... sh 196($6) ...
              lhu 198($6)
   and it gets **$a2**, because its 24-insn range sits EXACTLY BETWEEN the two
   things that hold $a2 in the tail block: the `la $6,0x8001020C' block copy
   just above it and `lui $6,%hi(D_80083460)' just below it.  In the TARGET
   `g''s range (0x80016A68..0x80016B30) strictly CONTAINS both of those, so $a2
   is unavailable and `local_alloc' walks up to $t0.
   **So (E)'s register half is a CONSEQUENCE of its position half**, and one
   change closes all seven rows: get `g''s `lui'/`addiu' emitted at tail-block
   positions 2 and 4 instead of 22 and 29.  That is the `adjust_priority' /
   `birthing_insn_p' sched1 question agent -e closed, and -g re-read the source
   without finding a new handle: `birthing_insn_p' needs `SET_DEST' to be a
   plain REG, the dest to be in `bb_live_regs', and `reg_n_sets == 1', and the
   `n_deaths' switch is always case 0, so the boost cannot be removed without
   the second set that -e priced 28 ways.
   THE OTHER DIRECTION -- make $a2 BUSY across `g''s range instead of making
   `g''s range longer -- IS MEASURED AND IS A REGRESSION EVERYWHERE.  On the
   device-removed body (398/29) and the device-removed-plus-pure-input body
   (398/26), moving an $a2 user into `g''s range:
     `D_80083460h[1] |= 2;' moved above `*(s16 *)(g + 0xC4) = k;'   399/42 (np)
                                                                    398/42 (nd)
       ... above `D_800DCE60[0] = k;'              399/42 (np)  398/42 (nd)
       ... above `D_800DCE60[3] = ...;'            399/42 (np)  398/42 (nd)
       ... above `D_800DCE60[2] = 0;'              399/38 (np)  398/34 (nd)
       ... above `D_800DCE60[1] = ...;'            398/34 (np)  398/37 (nd)
       ... above `k = D_800DD264[...];'            398/33 (np)
       ... above the 0x8001020C block copy         398/48 (np)
     the 0x8001020C block copy moved DOWN into `g''s range, 5 positions
       398/47, 398/47, 398/57, 398/80, 398/79  (np)
   Not one reaches 26, let alone 19.

   ----- THE PURE-INPUT ASM ON `g' IS POSITION-INSENSITIVE AND WORTH 3 ROWS
   ----- OVER NO DEVICE AT ALL, AND THAT IS ITS CEILING.
   `__asm__("" ::"r"(g));' is a non-address USE of the bare base that combine
   cannot fold into a `mem', which is the one thing the park said the device's
   job was.  With the final-`if' device removed, SIX placements, all AFTER
   `g''s last use so the barrier cannot pin the block's interior:
     device removed, nothing added                              398/29
     + pure input after `D_800DCE60[1] = *(u16 *)(g + 0xC6);'    398/26
     + ... after `D_800E4938[2] = 0;'                            398/26
     + ... after `D_80083460h[1] |= 2;'                          398/26
     + ... after `*(s8 *)(p + 0x9C) = -2;'                       398/26
     + ... after `D_80082A3B = -0x24;'                           398/26
     + ... after `D_800DCE60[0] = k;'                            398/26
   ALL SIX ARE 398/26.  With the device KEPT, three placements all 398/20.
   On Route B (where `g' is already in $t0 with one materialisation) it COSTS A
   WORD at all three placements: 399/23.  The park's only earlier datum was
   398/26 for the placement immediately below `g = ...', so the whole family is
   now one number and it is 7 rows short.

   ----- THE FIVE TOOL SWEEPS, RE-RUN ON ROUTE B BECAUSE IT IS A DIFFERENT
   ----- BODY.  ALL FIVE REPORTED base 24, SO NONE WAS CONTAMINATED.
     stmtsweep   "2 movable assignment(s)", no safe move helps        24
     widthsweep  no width change helps                                24
     partsweep   no partition helps                                   24
     refsweep    19 names, 2698 insertion points, no cancelled pair helps
     devsweep    102 statements x 19 names = 2040 per round; ONE find,
                 `if (g)' duplicated arm around `func_800A6C00();'  -> 398/20,
                 verified against the real unit.  That is Route A's own device
                 restored on top of Route B's `g' position, and it is the
                 "Route B + device" row of the table above.  SAFE (`g' is
                 assigned ~30 statements earlier on every path) and still a row
                 worse than Route A.
   They were run SERIALLY, one tool at a time, each with its own
   AZURE_SCRATCH; no probe of mine ran while any of them did.

   ----- WHAT I DID NOT TOUCH.
   (A) and (C).  -e's and -f's accounts stand and I added nothing to them; they
   are still a matched pair worth 12 of the 19 rows together with the `n' word,
   and (C)'s carrier -- a pseudo the allocator puts in $v0, live at the join
   block's start, dead before `func_800A2B04' -- is still unfound.  One
   observation while reading it, offered as an idea and NOT measured: every
   candidate must be assigned after the LAST CALL on each of the four incoming
   paths, because anything live across `func_800A4E2C' or `func_80033BC0' is
   forced callee-saved, and the only values with that shape are `xx'/`yy',
   which are assigned INSIDE the join block.  Moving `xx = x; yy = y;' onto the
   four paths would make them live-in -- but all three breaks jump to one label,
   so `find_cross_jump' should merge the copies straight back.  Worth one
   splice, not more.

   NEXT AGENT, IN ORDER (agent lo16-65b8-g, the CURRENT list).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * Everything in -e's and -f's closed lists, which all still holds.
     * **ROUTE B.  Do not work it.**  Its 6-row do-while cluster is not a
       register-ordering question about short-lived temps -- it is the price of
       `g' holding $t0, fixed by `reload1.c:3925', and `g' holding $t0 is worth
       only 2 rows.  Four bodies measured, the trade is exact.
     * The five tool sweeps at base 24 on Route B (above).
     * A FRESH NAME PER SET for the do-while addresses: byte-inert, 398/19 and
       398/24.  Only a TWO-SET name changes anything.
     * The pure-input asm on `g': one number, 398/26 at six placements with the
       device removed, 398/20 at three with it kept, 399/23 on Route B.
     * Making $a2 busy across `g''s range: 17 probes, best 398/33, all worse.

     1. (E), 7 rows, and it is ONE change with a PREREQUISITE, which is new:
        (a) PREREQUISITE -- refuse `loop.c's hoist of D_800DD078's and
            D_800DD0A8's addresses out of the do-while, WITHOUT the cascade and
            WITHOUT a word.  The only known carrier (a two-set user name) costs
            a word and loses the high/lo_sum register sharing.  What is needed
            is 5-6 MOVED movables ahead of insn 481 in the do-while's list, or
            a one-set carrier whose `lo_sum' is not a movable.  The arithmetic
            is above and it is exact; the carrier search came up empty.
        (b) THEN `g''s address at tail-block positions 2 and 4, which closes
            the 2 position rows, the 3 shared X rows AND the 2 register rows
            at once, because the longer range is what takes `g' off $a2.
        Do NOT attempt (b) without (a): it is 6 rows for 2 on its own.
     2. (C), 6 rows, as -f left it, plus the "assigned after the last call on
        every path" narrowing above.  Still pairs with (A).
     3. (A), 5 rows.  Still structurally dead.  Lowest value.
   ==========================================================================
   AGENT lo16-65b8-f, 2026-12-01.  STILL 19.  NO CHANGE TO THE BODY.
   [ITS RECOMMENDATION TO WORK ROUTE B IS SUPERSEDED BY AGENT -g: Route B's
   9 "extra rows" are really 6 + the 3 shared X rows it also had, and the 6
   are the price of `g' holding $t0 rather than an unexplored allocation
   question.  Everything else in this section stands, including (E)'s closed
   store-order axis and the `global.c:927' reading, which -g extended.]
   3471 measurements, ALL SERIAL, 0 missing, every canary read 398/19.
   Baseline re-confirmed FIRST from a pristine `git show HEAD:csrc/
   ovl_dng_lo16.c' + parksplice of this park: 398 words, 19 aligned rows, and
   `onefunc.py' reproduced 398/19 at 0.10 s a candidate.  csrc/, include/,
   splat/ and tools/ untouched.

   ----- (E)'s NAMED AXIS IS CLOSED, AND CLOSED ON A MECHANISM, NOT A SAMPLE.
   The -e list named one unreached axis: "a three-way or whole-group
   permutation of the `k = D_800DD264[...]' chain against the D_800DCE60/
   D_800E4938 stores", i.e. a CROSS-RUN permutation of the two 7-statement
   runs that -e had only permuted internally (5039 + 5039).
   I swept ALL 3432 order-preserving interleavings of
     RUN2  `*(u16 *)(p + 0xA2) |= 0x10;' .. `*(u32 *)(p + 0xE0) = 0x2C808080;'
     RUN1  `D_800DCE60[0] = k;'          .. `D_800E4938[2] = 0;'
   carrying the glued `k = ...' / `g + 0xC4' pair immediately above whichever
   RUN1 statement came first, so `k', `b' and `g' are always set before use.
   Canary every 40, 0 missing out of 3432.
     best        the IDENTITY, i.e. the body's own order        398/19
     next best                                                 398/43
   A 24-ROW CLIFF.  The current grouping of the two runs is not merely a local
   optimum, it is 24 rows clear of the whole rest of the space.

   *** AND HERE IS WHY NO STORE ORDER CAN EVER PAY, WHICH RETIRES THE AXIS
       RATHER THAN JUST SAMPLING IT.  `adjust_priority' (sched.c:2551) grants
       the boost only when `birthing_insn_p' holds, and `birthing_insn_p'
       (sched.c) opens with
         if (GET_CODE (pat) == SET && GET_CODE (SET_DEST (pat)) == REG)
       A STORE IS A SET OF A MEM, SO A STORE CAN NEVER BE BOOSTED.  This body's
       tail block is almost entirely stores.  Read -e's own trace again with
       that in hand:
         T-53: 806 (7f000001) 926 (4) 924 (4)   -> 806
       806 does not win a LUID tie-break there; it wins `rank_for_schedule's
       FIRST key, the raw `INSN_PRIORITY (tmp) - INSN_PRIORITY (tmp2)', against
       two insns at priority 4.  So "what (E) needs is more boosted,
       higher-LUID insns ready between T-53 and T-70" is correct AND
       unreachable by reordering stores: reordering a store changes its LUID
       and never makes it boostable.  The only boostable insns in the block are
       the address materialisations and the `k' chain, and the 3432-candidate
       cliff is what that scarcity looks like from the outside.
       Two more source facts while they are cheap: `adjust_priority' assigns
       `max_priority', and `schedule_insn' (sched.c:2621) sets
       `max_priority = MAX (INSN_PRIORITY (ready[0]), INSN_PRIORITY (insn))'
       while the insn being scheduled is still carrying LAUNCH_PRIORITY from
       sched.c:3998 -- so the boost value is always at least 0x7f000001.  And
       the `n_deaths' switch is ALWAYS case 0, per the compiler's own comment
       that REG_DEAD notes are removed before `adjust_priority' is reached. ***

   ----- (E) IS NOT CONFLICT-BOUND.  THE DISPATCHER'S QUESTION, ANSWERED.
   `;; 86 conflicts:' from `.greg' on the 398/19 body, reg 86 being `g':
     ;; 86 conflicts: 80 81 82 83 86 2 3 4 5 6 7 16 17 29
   **$t0 (reg 8) IS NOT IN `hard_reg_conflicts[86]'.**  So no amount of
   conflict work is needed and `global.c's `find_reg' is NOT the pass to open.
   What forbids $t0 is one line, `global.c:927':
     else if (allocno_calls_crossed[allocno] == 0)
       COPY_HARD_REG_SET (used1, fixed_reg_set);
     else
       COPY_HARD_REG_SET (used1, call_used_reg_set);
   `g' has only to cross ZERO calls.  Nothing else.

   ----- AND IT CAN.  $t0 IS REACHABLE AND (E) FULLY CLOSES WHEN IT IS.
   ----- THIS RETIRES -d's "NONE puts `g' in `$t0'" AND -d's 22-ROW CLAIM THAT
   ----- (E) "hangs on finding a block boundary inside the tail block".
   ONE LINE MOVED plus the final-`if' device removed:
     `g = (u8 *)&D_80083160;' placed above `for (i = 0; i < 2; i++)'
     and `if (g) {func_800A6C00();} else {same;}' reduced to the bare call
   measures **398/24**, and in THAT body
     `.greg'  86 in 8, i.e. `g' IS IN $t0
     `.lreg'  Register 86 used 3 times across 104 insns   <- NO "crosses N
              calls" clause at all, so it crosses zero
   and ALL of (E)'s rows are gone from the diff: the `+324 lui a2,0x0' /
   `+331 addiu s2,a2,0' pair AND the `R340 sh v1,196(s2)' /
   `R350 lhu v0,198(s2)' register rows ALL disappear.  (E) is CLOSED there.
   It buys that with 9 new rows, in exactly two places, both named:
     6 rows  183/184/185 and 192/194/196 -- the do-while's `D_800DD078' and
             `D_800DD0A8' addresses move $t0 -> $t1
     3 rows  280/281/282 -- `g''s `lui'/`addiu' land about 20 words EARLY, in
             the PRE-i-loop block, against the target's tail-block position 3
   ROUTE B IS INSENSITIVE TO EVERYTHING I PUT ON IT:
     + the device restored on `b' instead of `g'          398/24
     + `u8 *g;' declared last (spill/pseudo order)        398/24
     + both of those                                      398/24
     `g' set as the LAST statement of the i-loop body     397/32 (nodev)
     the same with the device kept                        397/28
     - the `x' pair                                       397/48
     - the `n' pair                                       397/41
   Other set positions, all in the same basic block as the i-loop preheader
   and so all identical in kind: above `r->unk_14 |= 0x8000;' 398/24 (nodev) /
   398/20 (device kept); above the i-loop with the device KEPT 398/20; `g' set
   as the FIRST statement of the i-loop body 398/20 (device) / 398/24 (nodev).

   *** [SUPERSEDED BY AGENT -g: the next visit picked, and it is ROUTE A.
       The "gap is 5" below is right; the reason is that `g' in $t0 buys 2
       rows and costs 6, measured over four bodies.  Route B's 6-row do-while
       fault IS about pseudos other than `g' only in the sense that they are
       reload rematerialisations whose spill register `g' displaces.] ***
   *** SO THIS PARK NOW HAS TWO ROUTES AND THE NEXT VISIT SHOULD PICK ONE.
       Route A, the body as it stands: device, `g' a two-block GLOBAL allocno
         in $s2 -- **19 rows**, (E)'s 7 open, and (E)'s axis closed above.
       Route B, one line moved: `g' a two-block global in **$t0** -- 24 rows,
         (E) CLOSED, 9 new rows in two named places.
       The gap is 5.  Route B's 6-row do-while fault is a register-assignment
       question about pseudos OTHER THAN `g' -- which nothing in this park's
       four visits has ever looked at -- and its 3-row fault is one
       materialisation sitting one basic block too early.  Route A's remaining
       7 rows now have a proof that their named axis cannot pay.  I think
       Route B is the better 5-row bet, but I did not get it below 24. ***

   ----- WHY NO TAIL-BLOCK REGISTER USE OF `g' WORKS.  14 PROBES, ALL WORSE.
   The unit's OWN landed comment -- it is in the declaration block that
   `onefunc.py' carries into the standalone -- says `b = (u8 *)&D_80083160'
   then `q = b + 0x18' is "the unit's two-pointer-locals idiom" and that "cse
   unifies two identical constants only within ONE MACHINE MODE".  And with
   the device removed, the emitted `.s' re-materialises `%hi(D_80083160)'
   TWICE (`lui a2,0x0' at 323 AND again at 350), because BOTH of `g''s uses
   are address operands and nothing holds the bare base in a register.  So the
   device's real job is not "make `g' two-block" in the abstract -- it is to
   put a use of the BARE BASE somewhere, and the only place that costs nothing
   is a later block.  Every way of putting that use INSIDE the tail block,
   with the device removed so `g' crosses no calls:
     device removed, nothing added                        398/29
     + `g++; g--;' just below `g = ...'                   398/39
     + pair above `D_800DCE60[0] = k;'                    398/37
     + pair above `k = D_800DD264[...];'                  398/39
     + pair above `*(u16 *)(p + 0xA2) |= 0x10;'           398/39
     + pair above `*(s16 *)(g + 0xC4) = k;'               398/39
     + pair below `D_800DCE60[1] = ...;'                  398/29 (inert, it is
                                                           after `g''s last use)
     + pair above `D_800E4938[0] = 0;'                    398/29 (inert, same)
     + `__asm__("" ::"r"(g));' just below `g = ...'       398/26
     + `__asm__("" : "=r"(g) : "0"(g));' same place       399/36
     + pair below the set AND the set above the i-loop    398/31
     DEVICE KEPT + `g++; g--;' just below `g = ...'       398/29
   NOT ONE REACHES 19.  The later-block reference is strictly the best way to
   buy the single materialisation and $s2 is its price.  Do not re-sweep this.

   ----- `g''s `.lreg' NUMBERS IN THE -d SECTION ARE STALE, AND BY A LOT.
   -d records "`.lreg' now says `Register 86 used 8 times across 50 insns;
   crosses 3 calls'".  On the 398/19 body it reads
     Register 86 used 4 times across 94 insns; crosses 3 calls
   Any allocno-priority arithmetic done off 8 refs / 50 insns is wrong.

   ----- (C): THE TEST IS RIGHT, ITS CARRIER IS NAMED, AND `mostly_true_jump'
   ----- HAS A HOOK THE PARK HAS NEVER READ.
   Two source facts, neither of which changes -e's conclusion but both of
   which stop the next visit re-deriving it:
   * `mostly_true_jump' (reorg.c) OPENS with a CYGNUS LOCAL branch-prediction
     hook, BEFORE the `LABEL_OUTSIDE_LOOP_P' clause:
       int expected = condjump_expect_p (jump_insn);
       if (expected > 0) return 2; else if (expected < 0) return -1;
     So -e's "the prediction really is -1 for all three, confirmed" holds only
     while `condjump_expect_p' returns 0.  It almost certainly does here, but
     it is the first thing that function does and it was not in the park.
   * `mark_target_live_regs' (reorg.c) builds `opposite_needed' from
     `basic_block_live_at_start[b]' PLUS every LIVE PSEUDO RENUMBERED TO A HARD
     REG (it walks `regs_live' and sets `current_live_regs' for each
     `reg_renumber[i] >= 0').  So (C) is not "make $v0 live" in the abstract:
     it needs **a PSEUDO THAT THE ALLOCATOR PUTS IN $v0 AND THAT IS LIVE AT THE
     START OF THE JOIN BLOCK'S BASIC BLOCK**, dying before `func_800A2B04'.
     That is why no spelling of the three CONDITIONS can ever reach it, which
     is the -d table's result explained rather than just observed.
     I did not find a carrier, and the constraint is tight: it has to be
     assigned on all three break paths AND on the `else' path, be read in the
     join block before the call, and be short enough to earn a caller-saved
     register.  `xx'/`yy' are SET inside the join block; `d' is set only after
     break 3; `v' only after the call.

   ----- THE TWO CORRECTIONS I WAS SENT, BOTH CHECKED, BOTH NEGATIVE HERE.
   * "A fresh name is only block-local if it has ONE SET."  The five merges in
     -e's table are EXPLAINED rather than stale: a merged name has two or more
     sets, so `local-alloc.c:470-474' (`reg_basic_block >= 0 &&
     reg_n_deaths == 1') stops admitting it and it goes to global alloc.  That
     is the mechanism of those regressions, so re-measuring them is not
     indicated.
     AND `m' CANNOT BE SPLIT PER SET, which is the one place the lever looked
     applicable: `m''s two sets are the top-level one and change 10's
     duplicate inside `do { m = ...; } while (func_800A4E2C(&x, &y) < 0);',
     and that do-while is inside `if ((D_80082E60.unk_16 & 1) == 0)'.  A
     per-set split leaves `m' UNINITIALISED on the `else' path.  Recorded so
     nobody measures it.
   * "Every value SITE wants its own name, the discriminator being whether the
     TARGET's register differs between the sites."  The discriminator says DO
     NOT SPLIT here, and it agrees with -e's one-register-disagreement reading
     from the other direction.  The target keeps `i' in $s1 at ALL FOUR of its
     sites -- `i = 7' (`addiu $s1,$zero,0x7'), `for (i = -1; i < 2; i++)'
     (`addiu $s1,$zero,-0x1'), the do-while's `i--' (`addu $v0,$s1,$t0') and
     `for (i = 0; i < 2; i++)' (`addiu $s1,$s1,0x1') -- and `b' in $s1 too;
     our body already shares $s1 between pseudo 87 (`i') and pseudo 85 (`b')
     without being asked.  `g''s two sites are BOTH $t0 in the target.
     Splitting where the target shares is the regression case, so this park
     has nothing for the lever.

   ----- ONE MORE TARGET FACT WORTH HAVING, because it is what made Route B
   ----- legible and it is not anywhere in this park.
   The target's `g' is a ONE-BLOCK LOCAL, not a global: `lui $t0,%hi' at
   0x80016A68 and `addiu $t0' at 0x80016A70, last use `lhu $v0,0xC6($t0)' at
   0x80016B30, and the first call after it is `jal func_8009FB34' at
   0x80016B60.  So it dies BEFORE the call and crosses zero.  And the target
   re-uses $t0 for the do-while's `D_800DD078' at 0x80016898, which is only
   possible because `g''s range does not reach back there -- which is exactly
   the 6-row fault Route B pays.

   ----- WHAT I DID NOT DO.
   I did not re-run the five tool sweeps: -e ran all five at base 19, nothing
   in the body changed this visit, and the brief's own rule is that they pay
   after a change that MOVES THE ALLOCATION, not after a visit that measures.
   I did not touch (A): -e's reasoning that `&D_80083780' is a CONSTANT, so
   cse1 re-materialises it and no second use can force a register copy, is
   sound and my own P9 diff is independent evidence for it (the same cse1
   re-materialisation, on `g', visible as two `lui's).

   NEXT AGENT, IN ORDER (agent lo16-65b8-f -- SUPERSEDED by -g above; kept for
   its closed list, which holds, except that item 1 names Route B).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * Everything in -e's closed list, which all still holds.
     * (E)'s cross-run permutation axis: 3432 interleavings, 0 missing, best
       is the identity, next best 24 rows worse -- AND the mechanism above
       says no store reordering can supply a boosted competitor at all.
     * The conflict question for (E): $t0 is NOT in `hard_reg_conflicts[86]';
       the binding constraint is `allocno_calls_crossed' at `global.c:927'.
     * Any tail-block register use of `g' with the device removed: 14 probes,
       best 398/26, none near 19.
     * Both corrections sent this visit: the merge table is explained not
       stale, `m' cannot be split per set (UB on the else path), and the
       per-site split lever is contra-indicated by the target's own sharing.

     1. ROUTE B, 24 rows with (E) ALREADY CLOSED, is the better bet than
        Route A's 7.  It is one line: `g = (u8 *)&D_80083160;' above
        `for (i = 0; i < 2; i++)' with the final-`if' device reduced to the
        bare `func_800A6C00();'.  Two faults, both localised:
        (a) 6 rows -- the do-while's `D_800DD078'/`D_800DD0A8' addresses take
            $t1 where the target takes $t0.  These are NOT `g'; they are
            short-lived address temps in the do-while's own block, and no
            visit of this park has ever read their allocation.  Start at
            `.lreg'/`.greg' for the do-while block, not at `g'.
        (b) 3 rows -- `g''s `lui'/`addiu' sit one basic block too early
            (pre-i-loop) against the target's tail-block position 3.  Needs a
            set that is in an EARLIER BLOCK than the uses but as late as
            possible; every position I tried is in the same block as the
            i-loop preheader, so they are all one choice, not five.
     2. (C), 6 rows.  The one test is `! insn_sets_resource_p (trial,
        &opposite_needed, 1)' as -e says, and the carrier is now named: a
        PSEUDO the allocator puts in $v0, live at the start of the join
        block's basic block, dead before `func_800A2B04'.  Look for a value
        assigned on all three break paths and the `else' path and read in the
        join block before the call.  Still pairs with (A) or costs 17.
     3. (A), 5 rows.  Still structurally dead; the constant-address reasoning
        is now doubly witnessed.  Lowest value.
   ==========================================================================
   AGENT lo16-65b8-e, 2026-12-01.  34 -> 19.  THREE CHANGES, ALL THREE PURE
   STATEMENT ORDER OR THE REMOVAL OF A DEVICE THE PARK HAD JUST ADDED.

   BASELINE CONFIRMED FIRST: `git show HEAD:csrc/ovl_dng_lo16.c' + parksplice
   of the park as it stood = 398 words / 34 rows, and `onefunc.py' reproduced
   398/34 at 0.13 s a candidate.  csrc/, include/ and splat/ untouched.  Every
   number below was measured with a canary interleaved (every 8 probes, every
   40-200 sweep candidates); every canary read its base, except one 3-way
   parallel sweep whose canary returned no output at all -- that run was
   discarded and the whole family re-run serially.

   *** A PARALLELISM HAZARD THAT IS NOT THE ONE THE BRIEF WARNS ABOUT, AND IT
       IS SILENT IF YOUR HARNESS SWALLOWS IT.  Two of MY OWN concurrent
       `aligndiff' sweeps, each with its own per-candidate `AZURE_SCRATCH' and
       `TMPDIR' (so none of the known collisions apply), produced NO OUTPUT AT
       ALL for **about 6% of candidates** -- 71 of the first 1200 in one run,
       68 in the other.  The SAME candidates measure fine serially: I re-ran
       one of the failures by hand and it read 398/68.  Run ONE at a time and
       the rate is **0 in 1000**, and 0 across all 15576 serial candidates.
       The machine was also carrying three other agents' sweeps throughout
       (`func_lo16_8001AC4C', `func_s27_80024E64', `func_s11_80024004', one of
       them `--jobs 4'), so the budget that matters is MACHINE-WIDE and your
       own two processes can be the ones that tip it.
       The failure is not a wrong number, it is a MISSING number, and a sweep
       that writes `if result is None: continue' turns it into a 6% hole in
       its own coverage and still prints "DONE".  **Make every sweep you write
       PRINT a missing measurement**, and count them before you believe an
       empty sweep.  `mv2.py' had exactly that silent `continue' and its first
       two runs were discarded and re-run for it. ***

   ----- THE ONE THING TO TAKE AWAY: NO SWEEP IN THE TOOLBOX MOVES A STORE,
   ----- AND THIS BODY IS ALMOST ENTIRELY STORES.  ALL THREE CHANGES CAME
   ----- FROM A HAND RELOCATION SWEEP OVER THE TAIL BLOCK'S STATEMENTS.
   `stmtsweep' reports "2 movable assignment(s)" here out of ~24 tail-block
   statements, because its model only moves `name = <expr>;' and skips
   anything carrying a call, a deref, `[' or `->'.  A 304-candidate hand sweep
   -- every tail-block statement taken out and re-inserted at every other
   position, with a dependency table for `b', `g', `k' and the glued pairs --
   found 7 rows on its first round, 1 more on its third, and the second round
   found the device removal that was worth another 7.  All five tool sweeps
   were EMPTY at 34 and are EMPTY again at 19.  The implementation is at
   `.agentwork/lo16-65b8-e/mv.py' and `mv2.py' if it is still there.

   ----- CHANGE 15.  `D_800DCE60[3] = ...' MOVED UP, ABOVE `D_800DCE60[2]'
   ----- AND `D_800DCE60[1]'.  34 -> 27.  SEVEN ROWS FOR ONE LINE.
   The four D_800DCE60 stores now read [0], [3], [2], [1].  Independent
   addresses, so every permutation is one program; the only earlier evidence
   was "55: `D_800DCE60[3] = ...' moved up after `[0]'  398/56", a REGRESSION
   measured on the 398/55 body, and it is the exact change that is now worth
   7 rows.  That entry is the cleanest example on this park of the brief's
   rule: a rejected spelling measured against an older body has not been
   measured against yours.

   ----- CHANGE 16.  `g++; g--;' IS DELETED.  27 -> 20.  THE PARK'S BIGGEST
   ----- SINGLE DEVICE BECAME ITS BIGGEST SINGLE COST IN TWO CHANGES.
   Removing the pair is WORD-NEUTRAL (398) and worth 7 rows.  Its price over
   this park's history, every figure measured:
     base 46   remove `g++; g--;'   398/60   (a 14-row cost)
     base 35   remove                398/46   (an 11-row cost)
     base 27   remove                398/20   (a 7-row GAIN)
   Change 14 (the pair re-sited to just above `D_800DCE60[0] = k;') was worth
   a row at base 35 and is worth MINUS SEVEN once change 15 lands.  The two
   changes are 1 statement apart in the body.  Re-price a device after every
   change that touches its neighbourhood, not just after one that moves the
   allocation.

   ----- CHANGE 17.  `*(s8 *)(q + 0x42) = 0;' MOVED BACK ABOVE
   ----- `*(s8 *)(q + 0x41) = 0;'.  20 -> 19.  CHANGE 9 IS NOW REVERTED AND
   ----- THE SOURCE AGREES WITH THE LISTING AGAIN.
   Change 9 moved this store DOWN below `*(u32 *)(p + 0xE0)' for a row at
   base 52, and the old header recorded honestly that it made the source
   disagree with `sb $zero,0x42($s3)' at 0x80016AD0 and that "the row it saves
   is difflib re-aligning, not a fault closed".  At base 20 the target's own
   order is a row BETTER, and the body now emits the two `sb's in the
   listing's order.  Two positions tie at 19 (above `x++;' and above
   `*(s8 *)(q + 0x41) = 0;'); the one in the body is the one the listing
   witnesses.

   ----- (E) IS NOW 7 ROWS AND ITS CAUSE IS A SINGLE sched1 TIE-BREAK CHAIN.
   The 19-row diff localises it completely.  Every register in the body except
   `g' matches the target, and every tail-block instruction except two is in
   the target's position:
     target 300/302  `lui $t0,%hi(D_80083160)' / `addiu $t0,$t0,%lo'
     cand   324/331  `lui $a2,%hi(D_80083160)' / `addiu $s2,$a2,%lo'
   plus two register rows (`sh $v1,0xC4($t0)' at 340 and `lhu $v0,0xC6($t0)'
   at 350, both at the SAME positions in both streams) and three alignment
   rows.  The two consumers are position-exact; only the address pair is late.

   *** THE MECHANISM IS `adjust_priority' / `birthing_insn_p', AND I
       CONFIRMED IT IN THE READY LIST RATHER THAN INFERRING IT.  The `.sched'
       ready-list trace for the 19-row body:
         T-46: 926 (4) 924 (4) 807 (7f000001)            -> 807
         T-47: 926 (4) 924 (4) 806 (7f000001) 856 (7f..) -> 856
         T-48: 806 (7f..) 926 (4) 924 (4) 855 (7f..)     -> 855
         T-49: ... 850 (7f..) 853 (7f..)                 -> 853
         T-50: 850 847                                   -> 850
         T-51: 847 849                                   -> 849
         T-52: 847 806 926 924                           -> 847
         T-53: 806 (7f000001) 926 (4) 924 (4)            -> 806
       807 is `(set (reg/v:SI 86) (lo_sum (reg 308) D_80083160))' -- reg 86 is
       `g' -- and 806 is its `high'.  BOTH carry LAUNCH_PRIORITY 0x7f000001,
       which `adjust_priority' (sched.c:2583) grants when `birthing_insn_p'
       holds: a SET of a REG that is live at that point with
       `reg_n_sets[regno] == 1'.  sched runs BACKWARD, so a boosted insn is
       chosen as soon as it is ready and therefore emitted LATE.  806 loses
       only to boosted insns with a HIGHER `INSN_LUID' (rank_for_schedule's
       tie-break), which here are the `k = D_800DD264[...]' chain (847, 849,
       850, 855, 856), and runs out of competitors at T-53 -- emitted at
       block position 22.  The target's is at block position 3, i.e. it has to
       lose about 37 tie-breaks, not 7. ***

   THE OBVIOUS FIX FIRES AND IS A REGRESSION, MEASURED 28 WAYS.  Giving `g' a
   second set kills the boost: with `__asm__("" : "=r"(g) : "0"(g));' after
   `g = (u8 *)&D_80083160;' the ready list reads `807 (1)' instead of
   `807 (7f000001)' and `.lreg' reports reg 86 with 6 refs instead of 8 -- the
   mechanism is not in doubt -- and 807 then loses 9 tie-breaks instead of 1
   and the score gets WORSE.  The tie at each of eight positions, alone and
   with each compensation pair removed:
     after `g = ...'                   399/29   + no n pair 398/46
     before `k = ...'                  399/29   + no n pair 398/46
     after `*(s16 *)(g + 0xC4) = k;'   398/30   + no n pair 397/47
     before the `g + 0xC6' read        398/30   + no n pair 397/47
     after the `g + 0xC6' read         398/28   + no n pair 397/45
     before the func_8009FB34 line     398/28   + no n pair 397/45
     after `D_80082A3B = -0x24;'       398/28   + no n pair 397/45
     inside BOTH final-`if' arms       398/19   (byte-identical: the set is
                                        dead there and does not survive)
   and a REAL dead second set (`g++;' with no cancelling `g--;', which
   flow does not delete and which costs a word) is 399/29 at two positions,
   398/46 with the n pair removed.  Two ties at once: 398/30.
   With the final-`if' device ALSO removed, so `g' crosses no call and is a
   two-set global allocno: tie after the 0xC4 store 398/34, after the 0xC6
   read 398/29, after `D_80082A3B' 398/29, after `g = ...' 399/36, both ties
   398/34, plus `g' set before the i-loop 398/33.  NONE reaches 19 and NONE
   puts `g' in `$t0'.  So: the unboost is the right mechanism for the
   POSITION and it does not deliver the position, because the ready list runs
   dry instead of handing 807 thirty more competitors.  **What (E) needs is
   more boosted, higher-LUID insns ready between T-53 and T-70** -- i.e. a
   tail block whose later address computations become ready later -- and that
   is a statement-order question the 304-candidate sweep did not reach,
   because it only moves one statement at a time.

   ----- THE DEVICE'S PRICE AT 19, AND THE COMPENSATION PAIRS' PRICE AT 19.
     final-`if' device removed                      398/29  (worth 10 rows)
     device condition `if (g)' -> `if (b)'          398/29  (so it is still
       the `g' REFERENCE doing the work, not the duplicated arm)
     device removed + `g' set before the i-loop     398/24
     device removed + that + `g' pair in the i-loop 398/31
     remove `n++; n--;'                             397/36
     remove `x++; x--;'                             397/43
     both `g' memory refs rewritten as `mem/s'      398/19  (inert, as at 35)
   The two compensation words are unchanged from the previous visit's
   finding: the `x' pair's is `lbu $2,16($sp)' at the top of the tail block
   and the `n' pair's is `addiu s7,s5,-32'; the two target words we lack are
   (A)'s `addu $fp,$v0,$zero' and (C)'s second `addu $a0,$fp,$zero'.  So (A)
   and (C) are still a matched pair and still cost 17 or 25 rows to attempt
   one at a time.

   ----- (A): SIX MORE SPELLINGS, ALL INERT, AND THE REASON IS NOW NAMED.
   The target computes `&D_80083780' into `$v0', COPIES it to `$fp' and
   copies THAT to `$a0'; we combine the `lo_sum' straight into `$s8' and copy
   once.  Every attempt to keep the copy alive by giving the address a SECOND
   USE is byte-inert at 398/19:
     `n->unk_08 = (UnkVec *)D_80083780;' (symbol at the store)   398/19
     `func_8003DB4C((int *)D_80083780, 6);' (symbol at the call) 398/19
     both of those together                                      398/19
     `q = (u8 *)D_80083780; m = (UnkVec *)q; n->unk_08 = ...q;'   398/19
     the same through `p'                                        398/19
     a redundant `m = (UnkVec *)D_80083780;' after the call       398/19
     n pair removed + symbol at the store                         397/36
   **`&D_80083780' IS A CONSTANT, so cse1 propagates it into every use and
   re-materialises it; a second USE can never create a register copy of it.**
   That is why this whole family is inert and why it should not be swept
   again.  (A) needs either a basic-block boundary between the `lo_sum' and
   the copy -- nothing instruction-free survives jump1, see agent -d -- or an
   explanation of the copy that is not "the value is needed twice".

   ----- (C): `mostly_true_jump' IS NO LONGER THE QUESTION.  READ THIS BEFORE
   ----- SPENDING ANYTHING ON (C).
   `mostly_true_jump' (reorg.c) begins with
     if (... LABEL_OUTSIDE_LOOP_P (the branch's label) ...) return -1;
   and all three `break' branches are the same shape -- forward conditional
   jumps out of the same `for (;;)' -- so whatever `mostly_true_jump' returns,
   it returns THE SAME VALUE for break 2 and break 3.  (The first clause above
   should fire and give -1 for all three; the argument does not depend on it.)
   `fill_eager_delay_slots' with `prediction <= 0' then does
       if (own_fallthrough) try the FALL-THROUGH thread first;
       if (delay_list == 0) try the TARGET thread;
   and with `prediction > 0' the other order.  Our break 2 took its
   fall-through and our break 3 did not, from the same prediction, so the
   discriminator is **`own_thread_p (NEXT_INSN (insn), NULL_RTX, 1)'** or a
   refusal inside `fill_slots_from_thread' -- NOT the prediction.  The
   previous visit's "(C) reduces to `mostly_true_jump' for break 2 against
   break 3" is therefore unreachable as stated, and the hand-trace it
   recommends is of the wrong function.
   AND THE PRE-REORG STREAM ANSWERS IT.  From the `.sched2' dump of the
   398/19 body (which is what `dbr' runs on):
     jump_insn 138  break 1  -> `(label_ref/s 357)'  fall-through insn 147,
                                 `(set (reg 4 a0) (const_int 5001))'
     jump_insn 153  break 2  -> `(label_ref/s 357)'  fall-through insn 161,
                                 `(set (reg 2 v0) (high D_8008146C))'
     jump_insn 169  break 3  -> `(label_ref/s 357)'  fall-through insn 188,
                                 `(set (reg 6 a2) (const_int -1024))'
     code_label 357 ... insn 374 `(set (reg 4 a0) (reg/v 30 $fp))'
                        insn 383 `(set (reg/v 17 s1) (const_int 7))'
   Four facts fall straight out of that, and three of them retire guesses:
   * **All three breaks jump to the SAME label**, so `insn_at_target',
     `own_target' and `opposite_needed' are IDENTICAL for all three.
   * **`label_ref/s' IS `LABEL_OUTSIDE_LOOP_P'** (it is `in_struct' on a
     LABEL_REF), so `mostly_true_jump's first clause fires and the prediction
     really is -1 for all three.  Confirmed, not assumed.
   * **All three OWN their fall-through**: between each branch and its trial
     the dump holds only NOTE_INSN_DELETED, no CODE_LABEL, so
     `own_thread_p (..., allow_fallthrough = 1)' returns 1 for all three.
   * **`move $a0,$fp' is insn 374, the join block's FIRST insn**, and reorg
     MOVED it out of the join into break 1's slot (own target thread) and
     copied it for the others.  That is where that slot insn comes from in
     both streams.
   So every input to the decision is the same for the three branches except
   ONE: the hard register the trial insn SETS -- `$a0', `$v0', `$a2'.  (C) is
   therefore exactly ONE test, `! insn_sets_resource_p (trial,
   &opposite_needed, 1)' in `fill_slots_from_thread', where `opposite_needed'
   is `mark_target_live_regs' at label 357.  Our break 1 and break 3 are
   REFUSED (the argument registers `$a0'/`$a2' are in that set, because the
   join block's `func_800A2B04' call uses them) and our break 2 is ALLOWED
   (`$v0' is not).  **The target refuses break 2 too, so in the ROM `$v0' is
   live into the join block and in our body it is not.**  That is the whole of
   (C), it is one resource question, and it is what to spell against.
   What will NOT work, and why, so it is not re-tried: reordering the three
   tests so that break 2's fall-through sets an argument register changes
   which side effects run (func_80033BC0 is called conditionally), and the
   five condition spellings in the -d section are all byte-identical because
   they do not change which register test 3's first insn writes.
   AND READ THE PRE-REORG STREAM, NOT THE LISTING, FOR THE THREADS: the slot
   insn the target uses at breaks 1 and 2 (`addu $a0,$fp,$zero') is NOT the
   first insn of either `.Llo16_800167D8' or `.Llo16_800167DC' in the FINAL
   stream -- reorg MOVED it out of the join block into the slots -- so the
   "which thread did this slot come from" reading has to be done on the
   stream reorg saw, which is the `.dbr' dump's input.  The previous visit's
   break-by-break table is a reading of the output.

   ----- WHAT I RULED OUT, SO IT IS NOT SWEPT AGAIN.
   * **THE CROSS-VALUE MERGE LEVER HAS NOTHING TO BUY HERE, AND THE DIFF
     PROVES IT BEFORE ANY MEASUREMENT.** The 19-row diff contains exactly ONE
     register disagreement in the whole body (`g': `$s2' against `$t0'), so
     every other local is already in the register the target keeps it in.  I
     built the target's name-to-hard-register map anyway: `$s7'=n, `$fp'=m,
     `$s6'=r, `$s5'=p, `$s3'=q, `$s1'=i AND b, `$s0'=d plus two compiler
     temps, `$t0'=g plus two compiler temps, `$s4'/`$s2' temps only.  The only
     group of two or more NAMED locals is `i' and `b', and the allocator
     ALREADY shares `$s1' between them in our body without being asked.
     Measured anyway, five merges, all regressions:
       `b' merged into `i' (one s32 name for both)   400/41
       `k' merged into `v'                           399/37
       `k' merged into `d'                           398/31
       `v' merged into `d'                           399/23
       `xx' merged into `c'                          398/30
     Legality was audited by hand first: each merged name's first appearance
     in its new role is a WRITE on every path (`i' is dead after the
     2-iteration loop, `v' and `d' never overlap, `k' is written after both).
   * The `update_equiv_regs' / REG_EQUIV doubling lever (local-alloc.c:1094)
     does NOT apply to this function at all: it takes no parameters, and the
     doubling is gated on a note `assign_parms' attaches to a parameter's
     initialising insn.
   * **STATEMENT RELOCATION IS NOW EXHAUSTED ON THE 398/19 BODY**, 15576
     candidates, every run SERIAL, every run reporting 0 missing measurements
     and a base-19 canary:
       304   single relocations, every tail-block statement to every other
             position, with a dependency table for `b', `g', `k' and the
             glued pairs
       5039  ALL permutations of the run `D_800DCE60[0] = k;' ..
             `D_800E4938[2] = 0;'
       5039  ALL permutations of the run `*(u16 *)(p + 0xA2) |= 0x10;' ..
             `*(u32 *)(p + 0xE0) = 0x2C808080;'
       1428  pairs of relocations over that first run plus
             `D_80083460h[1] |= 2;' (8 statements)
       3735  pairs of relocations over the ten-store run before
             `func_80094988' (its 90 singles were empty too)
       18, 18, 3  the `p+0x94'/`p+0x118'/`q+0x2A', the
             `D_800E3540'/`D_80081484'/`D_80081470' and the
             `p[0x9A]'/`q+0x1C' runs, fully permuted
       96, 96  the `x' and `n' cancelled pairs REMOVED and re-inserted at
             every statement boundary in the function
     A full permutation subsumes every single, pair and triple relocation
     inside its run, so the two 7-statement runs are CLOSED, not sampled.
     Statements containing a call were pinned and never moved across: moving
     a store across a call is a semantic change and this sweep does not make
     one, which is why the runs stop where they do.
   * **THE `x' PAIR RE-SITE SWEEP FOUND 398/18 AND IT IS UNDEFINED BEHAVIOUR.
     DO NOT LAND IT.** `x++; x--;' placed before the
     `m = (UnkVec *)D_80083780;' INSIDE the
     `do { } while (func_800A4E2C(&x, &y) < 0)' measures 398/18, and on the
     first iteration `x' has not been written yet -- `func_800A4E2C' is what
     writes it, on the line below.  This is a DIFFERENT site from the 398/33
     UB find the -d section records (that one is the top-level `m = ...',
     above the `if'), same variable and same class, and a hand sweep found it
     again.  **18 is not a floor and says nothing about what safe C can reach
     here.**  The valid `x' sites all TIE at 19: before
     `b = (u8 *)0x80010000;' (the body's own), before
     `g = (u8 *)&D_80083160;' and before `*(u16 *)(p + 0xA2) |= 0x10;'.  The
     `n' pair ties at 19 at its own site and before
     `y = D_80082E60.unk_12;'.  Removal costs: `x' 397/43, `n' 397/36.
   * All five tool sweeps, re-run on the 398/19 body, every one reporting
     base 19: refsweep 19 names / 2774 insertion points "no cancelled pair
     helps"; devsweep 103 statements x 19 names = 2060 per round "no wrapper
     helps"; stmtsweep "2 movable assignment(s)", "no safe move helps";
     widthsweep "no width change helps"; partsweep "no partition helps".

   ==========================================================================
   NOTE ON EVERY NUMBER BELOW THIS LINE: it was measured on the 398/34,
   398/35, 398/44, 398/46 or 398/50 body, all of which are three to five
   changes old.  Treat each as a direction, not a price.

   ==========================================================================
   AGENT lo16-65b8-d, 2026-12-01.  50 -> 34.  FIVE CHANGES, AND BOTH BIG ONES
   CAME FROM RETIRING A "PROVED UNREACHABLE" CLAIM IN THIS HEADER.

   BASELINE CONFIRMED FIRST: pristine `git show HEAD:csrc/ovl_dng_lo16.c' +
   parksplice of the park as it stood = 398 words / 50 rows, and `onefunc.py'
   reproduced 398/50 at 0.1 s a candidate.  csrc/, include/ and splat/
   untouched.  Every number below was measured with a 398/50 (then /46, /44)
   canary interleaved; every canary read its base.

   ----- CHANGE 10.  (B) IS CLOSED.  50 -> 46, AND THE HEADER'S STRUCTURAL
   ----- REJECTION OF THE free-doubling RECIPE WAS WRONG.

       do
       {
           m = (UnkVec *)D_80083780;        <- duplicate of the statement
       } while (func_800A4E2C(&x, &y) < 0);    above the outer loop

   The previous visit proved "(B) needs THREE extra `moved_once' movables
   ahead of insn 1037 and the carrier CANNOT be a named C variable", because
   loop.c:794 only admits a user variable when `! maybe_never', and
   `maybe_never' is set by the outer loop body's FIRST label or jump -- which
   is the `do { } while (func_800A4E2C(...))' loop at the very top.

   THAT IS TRUE FOR A CARRIER HOISTED TO A POSITION AFTER THE do-while AND
   FALSE FOR ONE HOISTED OUT OF THE do-while ITSELF.  An invariant written
   inside the do-while is moved by the do-while's own scan_loop pass into the
   do-while's PREHEADER -- which sits BEFORE the outer loop body's first label
   or jump, so `maybe_never' is still 0 there and loop.c:794 clause (a)
   applies to a user variable.  The previous visit measured the recipe only in
   the inner `for (i = -1; i < 2; i++)' loop, which IS past `maybe_never'.

   THE -dL DUMP, with the duplicate in place (the body's own numbers):
     Loop from 108 to 136: 10 real insns.            <- the do-while
     Insn 112: regno 119 (life 433), move-insn savings 2  moved to 1049
     Insn 113: regno 81  (life 432), global move-insn forces 112  moved to 1051
     Loop from 104 to 335: 94 real insns.            <- the outer for(;;)
     Insn 1049: regno 119 ... halved since already moved  moved to 1053
     Insn 1051: regno 81  ... halved since already moved  moved to 1055
     Insn  139: regno 125 (life 1) ... not desirable
     Insn  167: regno 129 (life 1) ... not desirable
     Insn  174: regno 133 (life 1) ... not desirable
     Insn 1041: regno 159 (life 65) ... halved  moved to 1057
     Insn 1043: regno 158 (life 65) ... halved  not desirable
     Insn 1045: regno 171 (life 65) ... halved  not desirable
     Insn 1047: regno 170 (life 65) ... halved  not desirable
   TWO doublings is enough: both %hi/%lo pairs end up in the INNER preheader,
   adjacent, exactly as the target has them at 0x80016704/08 and 0x8001670C/10.

   EIGHT CARRIER SETS WERE PRICED AND ALL EIGHT ARE **BYTE-IDENTICAL** (the
   emitted `.s' was diffed, not just the score) -- 398/46 every time:
     `p = (u8 *)n + 0x20;' alone                              398/50 (1 doubling,
                                                               NOT enough)
     `m = (UnkVec *)D_80083780;' alone                        398/46  <- in body
     `p' + `m' / `m' + `p' / `p' + `b' / `p' + `g'            398/46
     `p' + `b' + `g' / `p' + `m' + `b'                        398/46
     `p' + `q = p;'                                           398/70  (BAD)
     `p' + `r = (UnkSlot *)D_80082E80;'                       399/138 (BAD)
   So the minimum is in the body: ONE duplicated statement, one line.  The
   three compiler-temp movables already ahead of 1041 (139/167/174 --
   `high(D_80012090)', `high(D_8008146C)' and `const 31') are NOT `moved_once'
   and contribute nothing; that is the derivation the old header wanted and
   the answer is that you do not need them.
   NOTE the duplicate gives `m' a second set, which costs `m' its
   `init_alias_analysis' constant address (sched.c:440) -- but the `p'+`g'
   carrier set, which never touches `m', is byte-identical, so it costs
   nothing here.

   ----- CHANGE 11.  THE `n++; n--;' PAIR MOVES TO THE ELSE ARM.  46 -> 45.
   refsweep re-run on the 397-word body (the n pair REMOVED) ranked
   `n++/n--' before `x = D_80082E60.unk_10;' at 398/45 against 398/46 for its
   old site before the `for (;;)'.  `n' is assigned by func_8003FE78 long
   before the `if', so the gate holds on the else path too.  refsweep's other
   round-0 sites: before `n->unk_10 = ...' 397/46, before `D_800814A8 = (u32)p'
   398/47, before `for (;;)' 398/46.

   ----- CHANGE 12.  devsweep's DUPLICATED ARM, AND THIS ONE IS SAFE.  45 -> 44.

       if (g) { func_800A6C00(); } else { func_800A6C00(); }

   *** AND AFTER CHANGE 13 IT IS WORTH SIXTEEN ROWS, NOT ONE.  Re-measured on
   the 398/34 body: deleting the arms is 398/50, and replacing `if (g)' with
   `if (b)' is ALSO 398/50.  So the whole 16 rows are the `g' REFERENCE, not
   the duplicated arm: it sits OUTSIDE the tail block, which makes `g' a
   two-block pseudo (flow.c:2561) and a GLOBAL allocno, and that is what
   lands its address in `$s2' instead of `$v1'.  This is the single biggest
   lever in the body now and it was a one-row devsweep find two changes ago --
   the clearest case on this park of "a sweep's price is scoped to the body it
   was measured on".
   The second-block reference is SATURATED: adding more is inert.  `g++; g--;'
   moved into the final `if' as well, 398/34; the pair placed INSIDE both arms
   of the device, 398/34.  And a device in the TAIL block costs words --
   `if (g) {D_80082A3B = -0x24;} else {same;}' is 400/42.
   NOR DOES ANY OTHER NAME WANT A SECOND-BLOCK REFERENCE: a cancelled pair on
   `k', `b', `p', `q', `n', `i' and `v' placed inside BOTH arms of the device
   -- so the reference lands in the post-tail block, exactly like `g''s --
   measures 398/34 for all seven.  `g' is the only quantity in this body
   whose allocation class is worth changing.
   *** AND HERE IS THE TENSION THE NEXT AGENT HAS TO BREAK.  `.lreg' now says
   `Register 86 used 8 times across 50 insns; crosses 3 calls', so `g' is a
   GLOBAL allocno that crosses calls and therefore MUST have a callee-saved
   register -- which is why it gets `$s2'.  The target's `g' is in `$t0', a
   CALLER-saved temp, so the original's `g' crosses ZERO calls.  The device
   buys 16 rows by making `g' two-block and simultaneously makes it cross the
   three calls after it (func_8009FB34, func_8009D380, func_lo16_800172A0),
   which is the one thing that forbids `$t0'.  A second-block reference
   placed BEFORE those calls -- i.e. a device inside the tail block, after
   `g''s last use -- is what would give both, and it costs THREE WORDS every
   time, because splitting that block loses the cross-jumping:
     `if (g) {D_800E4938[0] = 0;} else {same;}'      401/48
     `if (g) {D_80083460h[1] |= 2;} else {same;}'    401/52
     `if (g) {D_800DCE60[3] = ...;} else {same;}'    401/59
   (each one REPLACING the final-`if' device, so `g' no longer crosses the
   calls).  So: 22 of the 34 remaining rows hang on finding a block boundary
   inside the tail block, after `*(u16 *)(g + 0xC6)' and before
   `func_8009FB34', that costs nothing.  That is the sharpest statement of (E)
   this park has had.
   THE OTHER WAY ROUND IS ALSO MEASURED AND ALSO WORSE: make `g' global by
   putting its SET in an EARLIER block instead of a use in a later one, so it
   crosses no calls.  `g = (u8 *)&D_80083160;' moved up (the `g++; g--;' pair
   left where it is in the tail):
     before `r->unk_14 |= 0x8000;'          398/40
     before `func_80096088(p, q);'          398/39
     before `for (i = 0; i < 2; i++)'       398/40
   and each of the three measures EXACTLY THE SAME with the final-`if' device
   kept as without it (40/39/40) -- which is the clean confirmation that the
   device's only job is making `g' two-block, since once the set is in another
   block `g' is global already and the device adds nothing.
   AND MOVING `g''s USES EARLIER DOES NOT LENGTHEN ITS RANGE EITHER.  The
   target's `g' is a LOCAL quantity with a long range (block positions 6..54
   of 67) and gets `$t0' because regs 2-7 are busy across it; ours is local
   and short (337..346) and gets `$v1'.  Relocating the whole
   `k = D_800DD264[...]' / `g+0xC4' / `g++;g--;' / `D_800DCE60[0..2]' GROUP
   earlier in the tail block -- legal, because `D_800DCE60' is a symbol base
   and the p/q stores are pointer bases, so sched disambiguates them and the
   relative order is not recoverable:
     to just above `*(u16 *)(p + 0xA2) |= 0x10;'     399/56
     to just above `*(s32 *)(q + 0x14) |= 0x4000;'   398/53
     to just above `*(s8 *)(q + 0x41) = 0;'          398/65
     to just above `*(u32 *)(p + 0xDC) = ...;'       398/66
   The group is where it wants to be. ***
   **Unlike the
   devsweep find this park has rejected five times, `g' IS definitely assigned
   here** -- `g = (u8 *)&D_80083160;' is ~30 statements earlier on every path,
   and it is the address of a static, so the test is always true and both arms
   are identical.  Word-neutral at 398.  (The rejected one gates on `g' at
   `p = (u8 *)n + 0x20;', where `g' is still uninitialised.  Check WHICH
   statement a devsweep find wraps before reusing this park's rejection.)

   ----- CHANGE 13.  (D) IS CLOSED: 9 ROWS.  44 -> 35.  SIX STORES REWRITTEN
   ----- AS STRUCT MEMBER REFERENCES.  THIS IS THE RESULT WORTH CARRYING AWAY.

   *** A `*(T *)(ptr + off)' STORE AND A `ptr->field' STORE ARE NOT THE SAME
       PROGRAM TO THE SCHEDULER.  `true_dependence' (cdk-gcc-b18 sched.c:
       835-862) DISCARDS a store/load dependence when
         MEM_IN_STRUCT_P(store) && rtx_addr_varies_p(store)
           && GET_MODE(store) != QImode && GET_CODE(addr) != AND
           && ! MEM_IN_STRUCT_P(load) && ! rtx_addr_varies_p(load)
       and `MEM_IN_STRUCT_P' is set by expand_expr for a COMPONENT_REF,
       an ARRAY_REF on a real array and an aggregate-typed INDIRECT_REF --
       and NOT for `*(s16 *)(q + 0x88)'.  So every cast-pointer store in a
       park body is a FALSE MEMORY DEPENDENCE that pins every later
       stack-slot load behind it. ***

   HOW IT WAS FOUND, and this is the cheap route: the `.sched' dump's LOG_LINKS
   line for the pinned load.  func_80094988's two argument loads are

     (insn 463 ... (set (reg:SI 6 a2) (zero_extend (mem:QI (plus (reg 30 $fp)
                                                           (const_int 16))))))
        deps: 410 413 416 422 430 433 + REG_DEP_ANTI 405

   i.e. it depended on SIX stores, and the dump prints `mem/s:' for exactly
   the ones it did NOT depend on (438/443/450 = `r->unk_1E', `r->unk_1C',
   `r->unk_28').  `mem/s' IS `MEM_IN_STRUCT_P'.  Read that flag in the dump;
   it names the lever directly.

   *** AND NO STRUCT TYPE IS NEEDED TO GET `MEM_IN_STRUCT_P'.  THIS IS THE
       PART TO REUSE.  `expr.c:5332-5350', the INDIRECT_REF case, sets it
       whenever **the deref's operand is a PLUS_EXPR** ("if address was
       computed by addition, mark this as an element of an aggregate"), as
       well as for an aggregate type or `&aggregate'.  So the flag turns on
       the CAST'S POSITION and nothing else:
         *(s16 *)(q + 0x88)   operand is a NOP_EXPR (the cast) -> plain `mem'
         *((s16 *)q + 0x44)   operand is a PLUS_EXPR          -> `mem/s'
       Moving the cast from the whole address onto the BASE is the entire
       device.  It is also why `*((u8 *)r + 0x24)' was ALREADY `mem/s' in the
       dump while every `*(T *)(q + off)' in the same body was not -- a
       difference that looks like nothing in the C and decides the schedule.
       Both spellings were measured and are BYTE-IDENTICAL at 398/35 (emitted
       `.s' diffed), so the body keeps the pointer form and the park now
       invents NO struct at all. ***

   The six that had to change, ALL SIX TOGETHER (the dependence set has to be
   emptied -- any subset leaves the load pinned).  Index units are the cast
   type's, so the byte offset is the index times the element size:
     *(s16 *)((u8 *)m + 0xA) = v;    -> *((s16 *)m + 0x5) = v;
     *(s16 *)(q + 0x88) = v;         -> *((s16 *)q + 0x44) = v;
     *(s16 *)(q + 0x8A) = v;         -> *((s16 *)q + 0x45) = v;
     *(u16 *)(p + 0xA2) |= 0x10;     -> *((u16 *)p + 0x51) |= 0x10;
       (the FIRST of the two, above `*(u32 *)((u8 *)r + 0xC) = ...')
     *(s32 *)(q + 0x5C) = (s32)n;    -> *((s32 *)q + 0x17) = (s32)n;
     *(s32 *)(q + 0x58) = (s32)n;    -> *((s32 *)q + 0x16) = (s32)n;
   `*(u32 *)((u8 *)r + 0xC)' is deliberately LEFT as a whole-address cast: 463
   never depended on it, because `r' has a one-set symbol address and
   init_alias_analysis already disambiguates it.  The equivalent struct-member
   spelling, through two park-local typedefs with explicit `u8 pad' arrays
   (`UnkDngLo16Q' for the five q/p offsets and `UnkDngLo16M' for m+0xA), was
   how this was found and measures the same 398/35 byte for byte; so does a
   full-width `UnkDngLo16Q' covering every q/p offset the body touches
   (0x13..0x118).  All three spellings are one program.  The pointer form is
   in the body because it claims nothing about either object's layout.

   THE SUBSET TABLE (each on the 398/44 body; b1 = m+0xA, b2 = q+0x88/0x8A,
   b3 = p+0xA2, b4 = q+0x5C/0x58):
     b1 44   b2 44   b3 43   b4 41
     b2+b4 41   b1+b2+b4 41   b1+b3+b4 39   b2+b3+b4 37
     b1+b2+b3+b4 (= the body)  **35**
   So it is strictly all-or-nothing and the full set is 6 rows better than the
   best subset.  THAT IS THE SHAPE TO EXPECT from this lever: a half-applied
   alias fix looks like a 1-3 row nudge.

   AND CONVERSION IS NOT FREE EVERYWHERE -- measured on the 35-row body, the
   same rewrite applied to other sites is INERT or WORSE:
     the SECOND `*(u16 *)(p + 0xA2) |= 0x10;' (tail block)      398/45
       and in any combination with the four below it costs the word: 399/46
     `*(s8 *)(q + 0x41)' + `*(s8 *)(q + 0x42)'                  398/35 (inert)
     `*(u32 *)(p + 0xDC)' + `*(u32 *)(p + 0xE0)'                398/35 (inert)
     `*(s32 *)(q + 0x14) |= 0x4000'                             398/35 (inert)
     `*(s32 *)(q + 0x14) &=' + `*(s32 *)(q + 0x1C) &='          398/35 (inert)
     `*((u8 *)r + 0x24/0x25)' stores, and the func_8009FB34 reads 398/35 (inert)
     `p[0x13]', `p+0x94', `p+0x118', `p[0x9A]', `p+0x9C'        398/43
     `*(s16 *)(q + 0x2A)' read and write                        397/45
     `*(u32 *)((u8 *)r + 0xC)'                                  398/41
     `*(u8 **)((u8 *)r + 0x2C)' (both arms + the `(s32)&' arg)  398/39
     ALL of the above together (the "convert everything" body)   398/64
   So this is a PER-SITE lever, not a style: convert the set that pins the
   load you are trying to free, and nothing else.  The all-in body is 29 rows
   WORSE than the six.

   *** FOR THE DISPATCHER: `UnkSlot' (include/structs.h) already has
   `u8 pad_24[0x4]' covering r+0x24/0x25/0x26 and stops at 0x2C, so
   `r->pad_24[0]' etc. would give the same MEM_IN_STRUCT_P without a new type
   -- and r+0x2C needs the struct extended.  Both are include/ changes, which
   this agent must not make; and measured here they are inert (r24/r26) or a
   regression (r2c, 39), so there is no reason to make them for THIS function. ***

   ----- CHANGE 14.  [REVERTED BY AGENT -e's CHANGE 16: the `g++; g--;' pair
   ----- is GONE.  At base 27 removing it is word-neutral and worth 7 rows,
   ----- so this change went from +1 to -7 once change 15 landed one
   ----- statement away from it.]  THE `g++; g--;' PAIR MOVES TO JUST ABOVE
   ----- `D_800DCE60[0] = k;'.  35 -> 34.  AND IT RETIRES THE PARK'S
   ----- "POSITION-INSENSITIVE" CLAIM FOR THE THIRD TIME.
   The park had 306 whole-group relocations of `g = ...; g++; g--;' measured
   on the 398/50 body with "every position inside the tail block is exactly
   50".  Separating the PAIR from its assignment -- which that sweep never
   did, because it moved the three statements as a GROUP -- is worth a row
   once (D) is closed.  Found by `refsweep --body' on a 46-row body with the
   `g' pair REMOVED, and re-measured by hand at 398/34.

   AND ALL THREE PAIR SITES ARE NOW RE-SWEPT ON THE 34-ROW BODY, 98 top-level
   statement boundaries each, control-flow statements and declarations
   excluded.  Each pair removed and re-inserted at every position, the other
   two left where they are:
     `g' pair: 34 is the best, and SIX positions tie at 34 -- before
       `D_800DCE60[0] = k;' (in the body), `D_800DCE60[1] = ...',
       `D_80083460h[1] |= 2;', `D_80082A3B = -0x24;', `D_80081484 = 0;' and
       `D_80081470 = 0;'.  All six are in the tail block, after `g''s first
       use; nothing earlier reaches 34.
     `n' pair: 34 is the best and the body's own site (before
       `x = D_80082E60.unk_10;') is one of the two that reach it.
     `x' pair: 34 is the best VALID score.  ** THE 33 IS UNDEFINED BEHAVIOUR.
       `x++; x--;' before `m = (UnkVec *)D_80083780;' measures 398/33, and
       that statement is ABOVE the `if' that assigns `x' on both paths, so it
       reads an uninitialised local.  It is the devsweep trap in refsweep
       clothing -- a HAND sweep found it, so the gate is not devsweep's
       problem, it is any sweep's.  DO NOT LAND IT.  The next-best valid x
       sites are 34: before `b = (u8 *)0x80010000;' (the body's own),
       `g = (u8 *)&D_80083160;' and `*(u16 *)(p + 0xA2) |= 0x10;'. **

   ----- WHAT I RE-MEASURED FROM THE OLD TABLES, BECAUSE THE ALLOCATION MOVED.
   The brief's rule paid: half the park's prices changed.  On the 398/46 body:
     remove `n++; n--;'                      397/62  (was "397/50, ZERO rows")
     remove `g++; g--;'                      398/60  (was 398/87)
     remove `x++; x--;'                      397/71  (was 397/76)
     `__asm__("" ::"r"(g));' after `g--;'    398/58  (was 398/62)
     `__asm__("" : "=r"(g) : "0"(g));' same  399/60  (was 399/64)
     pure use REPLACING `g++; g--;'          398/60  (was 398/64)
     change 9 REVERTED                       398/48  (+2, same sign as before)
   On the 398/44 body: x pair worth a word + 25 rows, g pair 11 rows, n pair a
   word + 17 rows.  **THE n PAIR IS NO LONGER FREE IN ROWS**, so the old
   advice "pair any (A)/(C) attempt with removing `n++; n--;'" now costs 16-17
   rows before the fix has bought anything.  Any (A) or (C) fix has to beat
   that, or find a different word.

   ----- (A): FOUR MORE SPELLINGS, ALL DEAD.  The target materialises
   `&D_80083780' into $v0 and COPIES it (`addiu $v0,$v0,%lo' /
   `addu $fp,$v0,$zero' / `addu $a0,$fp,$zero'); the candidate lands the %lo
   straight in $s8 and has no copy -- one RTL insn fewer.  The previous visit
   proved the copy dies in **cse1**, not combine.  I tried using an EXISTING
   local as the lo_sum's destination, reassigned LATER so cse1 cannot
   propagate it past that point -- `p' (reassigned 6 statements later), `q',
   `g', `b':
     `p = (u8 *)D_80083780; m = (UnkVec *)p;'             398/46 (identical)
     same with `n++; n--;' removed                        397/62 (= no change)
     `q' as the intermediate, n pair removed              397/62 (= no change)
     `g' as the intermediate, n pair removed              397/62 (= no change)
     `b' as the intermediate, n pair removed              401/70
   The reassignment does not save the copy: no extra word appears in any of
   them.  (A) still needs a real BASIC-BLOCK boundary between the `lo_sum' and
   the copy, and nothing instruction-free makes one -- jump1 runs before cse1
   and deletes an empty `do { } while (0)' and a jump-to-next-insn, so the
   label is gone before cse1 sees it.

   ----- (C): THE reorg MECHANISM IS NOW FULLY DERIVED.  Read this before
   spending anything on it.  The target's four slots are
     0x800166B4  bnez -> .L167D8, slot `addu $a0,$fp,$zero'   (break 1)
     0x800166C4  bnez -> .L167D8, slot `addu $a0,$fp,$zero'   (break 2)
     0x800166D8  bne  -> .L167DC, slot `addiu $s1,$zero,0x7'  (break 3)
     0x800167C0  j    -> .L167DC, slot `addiu $s1,$zero,0x7'  (loop exit)
   and the candidate's are
     break 1  -> $L35, slot `move $4,$fp'          same as the target
     break 2  -> $L21, slot `lui $2,%hi(D_8008146C)'   <- THE ONE FAULT
     break 3  -> $L35, slot `move $4,$fp'          target has `li $17,7'
     loop exit-> $L39, slot `li $17,7'             same as the target
   Delay slots execute unconditionally, so break 2's slot setting $a0 is what
   makes `addu $a0,$fp,$zero' REDUNDANT at break 3 (reorg.c's
   `redundant_insn' check inside `fill_slots_from_thread'); reorg then skips
   it, takes the NEXT thread insn (`i = 7') and redirects break 3 past it.
   Break 3 is therefore a CONSEQUENCE of break 2, not a separate fault, and
   break 1 is fine in both because its own fall-through insn is a `jal', which
   cannot go in a slot.  **So (C) is ONE question: why does break 2 take its
   fall-through `lui' instead of the target thread?**  `fill_eager_delay_slots'
   (reorg.c:3870-3955) tries the target thread first only when
   `mostly_true_jump' > 0 and otherwise tries the FALL-THROUGH first.
   **AND `fill_simple_delay_slots' IS RULED OUT**, which halves the search:
   its forward scan can only steal when `target == 0' (reorg.c:3236), and for
   a conditional jump with a label `target = JUMP_LABEL (insn)' is non-zero
   (:3186).  So break 2's `lui' came from `fill_eager_delay_slots' and from
   nowhere else, and (C) reduces to `mostly_true_jump' (reorg.c:1345-1465)
   for break 2 against break 3.
   Read the evidence carefully: break 1 gets a target-thread insn only
   because its own fall-through insn is a `jal', which `eligible_for_delay'
   refuses, so break 1 says NOTHING about its own prediction.  break 3's
   fall-through insn (`li $6,-1024') IS eligible and was NOT taken, so break 2
   and break 3 genuinely differ -- and all three are `NE'-shaped forward
   branches out of the same loop, so `LABEL_OUTSIDE_LOOP_P' alone cannot be
   the discriminator.  The next step is a hand-trace of `mostly_true_jump'
   (`rare_destination' and the `condition' switch) for break 2 and break 3,
   plus `fill_slots_from_thread's `opposite_needed' test for break 3's
   fall-through steal.  The insn stream from break 1 to break 2 is identical
   to the target's, so nothing in the C before that point is implicated.
   Closing (C) adds a word.
   AND IT IS NOT A SPELLING OF THE CONDITIONS -- five tried on the 398/34
   body, four of them byte-identical:
     `if (0x1F != D_8008146C)'                       398/34 (identical)
     `if ((s16)D_8008146C != 0x1F)'                  398/34 (identical)
     `if (func_80033BC0(0x1389))' without the `!= 0' 398/34 (identical)
     `if (D_80012090)' without the `!= 0'            398/34 (identical)
     `v = D_8008146C; if (v != 0x1F)'                399/40
   The `lui $2,%hi(D_8008146C)' that break 2 steals is the first insn of test
   3 under every spelling of test 3 that compiles to the same code, so the
   lever is not in the source text of the tests.

   ----- (E), 22 rows, UNMOVED.  [SUPERSEDED by agent -e: (E) is 7 rows and
   ----- its 22-row statement "hangs on finding a block boundary inside the
   ----- tail block" is NOT how it moved -- three statement-order changes and
   ----- deleting the `g' pair took it to 7 with no new block at all.  The
   ----- sched1 reading below is still correct for the body it was taken on.]
   The MEM_IN_STRUCT_P lever does NOT reach it:
   the tail block's pinned load pair (`lbu $a0,0x24($s6)' / `lbu $a1,0x25($s6)'
   at target 330/332, candidate 339/340) has the same shape as (D)'s, but
   every combination of tail-block store conversions is inert at 35 or costs
   the word (table above).  The previous visit's sched1 derivation still
   stands on this body, with the insn numbers renamed: 806 = `high(D_80083160)',
   813 = `lo_sum' -> reg/v 86 = `g', block total time 75.
     ;; ready list at T-49: 813 (1), now 813          <- 813 is ALONE, forced
     ;; ready list at T-50..T-55: 806 (7f000001) + one other each time
     ;; ready list at T-56: 806 (7f000001), now 806
   813 becomes ready at T-49 because its last consumer went at T-48; 806 then
   loses six tie-breaks.  The target's `addiu $t0' is at block position 6 of
   67 with uses at 44 and 54, i.e. it becomes ready EARLY and loses ~37
   tie-breaks.  One datum the previous visit did not have: the two (D)-style
   argument loads 463/465 print INSN_PRIORITY **5** against their competitors'
   4, 4 and 1, so they WIN on the first key and never reach the LUID
   tiebreak -- they are not boosted (no 7f000001) and the fix is not a second
   set.  Lowering a priority means shortening the longest downstream chain.

   THE (E) LOADS CANNOT BE FREED BY THE (D) LEVER, AND THE SOURCE SAYS WHY.
   The tail block's pinned pair is insns 930/932,
     (set (reg:SI 4 a0) (zero_extend (mem/s:QI (plus (reg/v:SI 82)
                                                     (const_int 36)))))
   depending on stores 819/825/833/836/841/846/849/865/790 -- and the loads
   are themselves **`mem/s' AND QImode**.  Both of `true_dependence's discard
   disjuncts need the load to be a non-struct scalar, and the second also
   needs `GET_MODE (x) != QImode'.  A `u8' read through a struct pointer fails
   both, whatever the stores look like.  That is the whole reason every
   tail-block conversion measures inert, and it is a structural NO, not a
   tuning: don't re-price it.

   ANY DEVICE PLACED INSIDE THE TAIL BLOCK DESTROYS IT, measured five ways on
   the 398/35 body.  The tail block's 22 rows are ONE list-scheduling decision
   over ONE basic block (no label 0x80016A5C..0x80016B60), and a duplicated
   arm -- the only instruction-free way to give `g' an early READ without the
   barrier the pure-input asm brings -- splits that block:
     `if (g) {S;} else {S;}' around `*(u16 *)(p + 0xA2) |= 0x10;'   399/92
     ... around `*(s32 *)(q + 0x14) |= 0x4000;'                     399/64
     ... around the `UnkDngLo16Name13' block copy                   398/61
     ... around `k = D_800DD264[...];'                              399/58
     ... around `*(s8 *)(q + 0x41) = 0;'                            398/56
   Change 12's arm works precisely because it is OUTSIDE this block, in the
   final `if'.  An early use of `g' is still the right idea for (E); there is
   no instruction-free, block-preserving way to spell one found so far.

   RE-MEASURED ON THE 398/35 BODY (the g-address and store-order entries,
   because change 13 moved `g' from $v1 to $s2 and closed the lui->addiu gap
   from 13 insns to 8 against the target's 2):
     change 9 REVERTED                                              398/37
     `__asm__("" ::"r"(g));' after `g--;'                           399/37
     pure use REPLACING `g++; g--;'                                 398/45
     remove `n++; n--;' / `g++; g--;' / `x++; x--;'    397/52 / 398/46 / 397/60
     `*(s16 *)(g + 0xC4) = k;' as a struct ref                      398/35
     `D_800DCE60[1] = *(u16 *)(g + 0xC6);' as a struct ref          398/35
     both of those together                                         398/35
   WHERE THE TWO COMPENSATION WORDS ARE, which the park had never located:
   the `x' pair's word is `lbu $2,16($sp)' at the TOP of the tail block (the
   target has no such load there) and the `n' pair's is `addiu s7,s5,-32'.
   The target's two words we lack are (A)'s `addu $fp,$v0,$zero' and (C)'s
   second `addu $a0,$fp,$zero'.  So (A) and (C) are a MATCHED PAIR: closing
   both lets BOTH cancelled pairs go, and that is 5 + 6 + 1 + 1 = 13 rows,
   not 11.  Closing only one of them cannot be measured at 398 words without
   paying 17 rows for the `n' pair or 25 for the `x' pair.

   ==========================================================================
   EARLIER VISITS' MEASUREMENTS.  **EVERY SCORE BELOW WAS TAKEN ON A BODY
   THAT NO LONGER EXISTS** (the 398/50 one, four changes ago), so treat each as
   a direction and not a price -- seven of the ones I re-measured had moved.

   WHAT LANDED THE WORDS AND THE FIRST NINE CHANGES (agent -b, 2026-11-30/-12-01)

   1. `(s16)' ON func_8009A350's THIRD ARGUMENT.  396 -> 397 words, 92 -> 88.
      The target sign-extends `i' at the call (`sll $a2,$s1,16 / sra $a2,$a2,16'
      at 0x80016714/18).  DO NOT TOUCH the `s16 func_8009A350(s16, s16, s32,
      u16 *);' prototype: csrc/ovl_dng_lo16.c:1665 is a landed caller passing
      an s32.  The cast at this call site is the whole fix.
   2. CANCELLED PAIRS -- 397 -> 398 words, 88 -> 76.  WORD-EXACT.  Three pairs;
      all three must read a DEFINITELY-ASSIGNED name.  (`n' pair re-sited by
      change 11.)
   3. `xx'/`yy' -- load x and y ONCE for the func_800A2B04 block.  76 -> 73.
      `x'/`y' are address-taken (&x,&y -> func_800A4E2C) so every read is a
      fresh `lbu'; the target has ONE pair feeding both the r+0x24/0x25 stores
      and the call.  The LATER `func_8009A21C(x, y, 0x300)' must keep reading
      `x'/`y' directly -- the target reloads there (0x800167F8/FC).
   4. `ex'/`ey' -- SPLIT `(x << 6) + 0x20' out of the inner address.  73 -> 66.
      `fold' reassociates `a + CONST + b' so the constant attaches to the LAST
      operand and parentheses do not stop it; only a separate statement does.
   5. `i = 7;' MOVED BELOW func_800A2B04.  66 -> 63.  Delay slots; see (C).
   6. SWAPPED `r->unk_1E/unk_1C = 0x1000' WITH `*(s32 *)(q + 0x5C/0x58) = n'.
      63 -> 55.  Two POINTER bases sched cannot disambiguate keep their source
      order, so for THAT KIND OF PAIR the target's store order is the source
      order.  *** Change 13 adds the condition the old note missed: this is
      only true while BOTH stores are plain casts.  A `mem/s' store is
      disambiguated from a scalar load -- that is (D). ***
   7. `*((u8 *)0x80012D6C + i)' INSTEAD OF `D_80012D6C[i]'.  55 -> 52, as a
      PAIR with a cancelled pair, because the constant form is one word
      shorter (397/53 alone).  The symbol spelling materialises the full
      address out of the loop; the target keeps only the high half out and
      folds the low half into the `lbu'.  `extern u8 D_80012D6C[];' is kept as
      a breadcrumb; it is no longer referenced.  Declaring a size changes
      nothing (398/55 for `[2]' and `[4]').
   8. `*(u16 *)(p + 0xA2) |= 0x10;' SWAPPED ABOVE `*(u32 *)((u8 *)r + 0xC) =
      0x2C808080;'.  52 -> 51.  `r' has a SYMBOL base and `p' a pointer base,
      so init_alias_analysis disambiguates them and the target's own stream
      puts `sw $v1,0xC($s6)' BETWEEN the `lhu' and the `sh' of the p+0xA2 RMW.
   9. [REVERTED BY AGENT -e's CHANGE 17 -- at base 20 the listing's own order
      is a row better.]
      `*(s8 *)(q + 0x42) = 0;' MOVED DOWN below `*(u32 *)(p + 0xE0) = ...'.
      52 -> 51 alone, 50 paired with 8.  Re-measured TWICE as a 2-row cost to
      revert (398/52 at base 50, 398/48 at base 46), so it stays -- but it
      makes the source DISAGREE with `sb $zero,0x42($s3)' at 0x80016AD0 and
      the row it saves is difflib re-aligning, not a fault closed.

   THE SWEEPS.  All five were empty at 52, 51, 50 AND -- re-run by agent -d
   after each of its changes -- at **46**, at **35** and at **34**.  Every one
   of the fifteen runs reported the body's own base, so none was contaminated.
   The 34-row cycle in full: refsweep 2812 points "no cancelled pair helps";
   devsweep 105 statements x 19 names = 2100/round, "no wrapper helps";
   stmtsweep "2 movable assignment(s)", "no safe move helps"; widthsweep "no
   width change helps"; partsweep "no partition helps".  The two finds this
   visit took from them (changes 12 and 14) both came from a run on a
   DIFFERENT body -- devsweep at base 46 and refsweep at base 46 with the `g'
   pair removed -- which is the whole argument for re-running them after every
   change rather than once.  At base 34 they are genuinely exhausted:
     refsweep 2736 insertion points "no cancelled pair helps"
     stmtsweep "2 movable assignment(s)" -- structurally blind here, because
       almost every statement is a store through a cast pointer and its model
       only moves `name = <expr>;'
     widthsweep / partsweep  no change (partsweep now says "no partition
       helps" rather than "no two locals hold the same expression", because
       change 10's duplicate gives it two sites to look at)
     devsweep  the one find that matters is change 12, above.
   Also exhausted on the 398/50 body and NOT re-run since: 2075 single
   statement moves/adjacent swaps; 4962 pairs of non-overlapping adjacent
   swaps; 2404 pair re-sites (3 pairs x 15 names x 100 positions); 306
   whole-group relocations of `g = ...; g++; g--;', `b = (u8 *)0x80010000;'
   and `x++; x--;' to every statement boundary in the function.  Those three
   statements were position-insensitive at 50.  THE PAIR RE-SITE SPACE IS NOW
   KNOWN TO BE STALE -- change 11 found a better site for the `n' pair at base
   46 -- so the `x' and `g' pair sites are worth re-running too.

   REJECTED, with the body each was measured on (all pre-change-10):
     396/92: m++/m-- after `m = ...'                          397/99
     396/92: func_8003DB4C((int *)D_80083780, 6)              397/88 (identical)
     396/92: `n->unk_08 = m;' below func_8003DB4C             397/91
     55: `D_800DCE60[3] = ...' moved up after `[0]'           398/56
     55: `g = (u8 *)&D_80083160;' moved down to `k ='         398/55 (no change)
     55: `t = *(u16*)(b+0x20A2); k = D_800DD264[(s16)t]'      399/64
     53: symbol in place of `m' at the DB4C call / the store  397/53 (identical)
     53: `extern UnkVec D_80083780s __asm__("D_80083780");'   397/53 (identical)
     52: g / x pair doubled or tripled                        398/52 (saturated)
     52: do { g++; g--; } while (0) / do { x++; x--; } ...    398/56 / 398/54
     52: D_800DCE60[3] split value/store, 20 placements  398/52 best, 78 worst
     50: func_8009FB34's args in locals `rx'/`ry', 4 anchors  398/58 -- all
         four anchors score the same, so NAMING the loads is the cost
     50: `g' declared `s16 *', `g[0x62]'/`g[0x63]'            398/50 (identical)
     50: `*(u16 *)0x800120A2'/`0x800120A0' in place of `b'    398/83 -- this is
         what PROVES `b = (u8 *)0x80010000'; two constant addresses do not
         share a `lui' and the target feeds both `lhu's off one `$s1'.
     50: each pair REVERSED, alone and in all 7 combinations: g and x reversed
         are 398/50 (identical); anything containing `n--; n++;' is 397/50 --
         the pair's word needs the increment FIRST.  (And `n--' first is
         pointer-underflow UB.)
     50: (A) condition 1 and 2 reached instruction-free --
         `m2 = D_80083780; m = m2; __asm__("" ::"r"(m2));'    398/50
         `m2 = D_80083780; m = m2; __asm__("" : "=r"(m) : "0"(m));'  398/50
         both BYTE-IDENTICAL (emitted `.s' diffed).  The copy dies in cse1.
     50: the whole (A) family with `n++; n--;' removed        397/50 (all)
     50: SPLITTING `g' or `b' into two names (4 ways)         398/50 (identical)
     50: duplicate `p = (u8 *)n + 0x20;' in the INNER for     399/98 -- the
         free-doubling shape in the WRONG loop; see change 10.
     50: `__asm__("" ::"r"(g));' at top AND mid-block         399/61

   REJECTED AS UNSAFE -- DO NOT RE-MEASURE INTO THE BODY: devsweep's find at
   the 66/55/52/51/50 bases is `if (g) { p = (u8 *)n + 0x20; } else { same; }',
   one row, and `g' is uninitialised there.  Change 12 is a DIFFERENT site
   where `g' is assigned; do not confuse them.

   A SWEEP HAZARD, recorded so it is not rediscovered: a hand double-swap
   sweep over "statements ending in `;'" reported 398/49 by swapping `break;'
   with `retry:;' -- which makes `goto retry' LEAVE the outer `for (;;)'.
   `break;', `continue;', `goto X;' and `LABEL:;' all end in a semicolon and
   all change control flow when moved.  It was the only find in 4962 pairs.

   DO NOT USE THE `do {...i--;} while (i >= 0)' LOOP TO PIN loop.c's
   `threshold'.  At 45 real insns, 477/493/505 (life 2, savings 2) are MOVED
   and 521/533/549 (life 2, savings 2) are REFUSED, no `halved' line between
   them and `already_moved' is per-call (loop.c:1643-1645), so insn_count is
   constant at 45 across all six.  Unexplained.  `insn_count' IS the dump's
   "N real insns" (filled loop.c:690, printed :699).  After change 10 the
   threshold question is moot for this body: the dump shows all four refused.

   ==========================================================================
   NEXT AGENT, IN ORDER (agent lo16-65b8-e -- SUPERSEDED by -f above;
   kept for its closed list and its sched1 trace, both of which hold).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * (B) and (D).  Both are in the body.
     * The free-doubling carrier space (8 sets, all byte-identical) and the
       MEM_IN_STRUCT_P conversion of every OTHER site (11 groups).
     * (A)'s "give the address a second use" family: 6 more spellings this
       visit, all byte-inert, and the reason is structural -- `&D_80083780'
       is a CONSTANT, so cse1 re-materialises it and no second use can ever
       force a register copy.  Do not sweep it again.
     * The cross-value merge lever: the 19-row diff has exactly one register
       disagreement in the body, so there is nothing to merge.  Five merges
       measured, all regressions.
     * `update_equiv_regs' / REG_EQUIV doubling: inapplicable, no parameters.
     * The second-set-on-`g' family (28 measurements, the ready-list trace
       confirming the boost dies), and the final-`if' device's own price (10
       rows), and all three compensation pairs' prices, all at base 19.
     * All five tool sweeps at base 19, and ~6400 hand statement relocations
       and relocation pairs at base 19.

     1. (E), 7 rows.  Fully localised: `lui'/`addiu' for `g''s address at
        block positions 22 and 29 instead of 3 and 5, and `g' in `$s2'
        instead of `$t0'.  The cause is `adjust_priority's LAUNCH_PRIORITY
        boost plus `rank_for_schedule's INSN_LUID tie-break (trace above).
        The one axis not reached: a tail-block statement order that leaves
        MORE boosted, higher-LUID insns ready between T-53 and T-70.  Single
        and paired relocations are exhausted; what is not is a three-way or
        whole-group permutation of the `k = D_800DD264[...]' chain against
        the D_800DCE60/D_800E4938 stores.  Do NOT re-try the second set --
        it fires and it is a regression, 28 ways.
     2. (C), 6 rows, and the previous visit named the WRONG function.  The
        prediction is -1 for all three breaks (LABEL_OUTSIDE_LOOP_P), so the
        discriminator is `own_thread_p' on break 2's fall-through, not
        `mostly_true_jump'.  Start there.  It adds a word and the cheapest
        pair to give back now costs 17 rows, so (C) and (A) have to be
        attempted together or not at all.
     3. (A), 5 rows.  Lowest value and the family above is closed.
     4. Re-run the five tool sweeps after ANY change: this visit's three
        changes were each worth 7, 7 and 1 rows, and two of them were
        REJECTED ENTRIES in this park's own table measured on an older body.

   ==========================================================================
   NEXT AGENT, IN ORDER (agent lo16-65b8-d -- SUPERSEDED, kept for its
   derivations; its row counts are from the 398/34 body).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * (B) and (D).  Both are in the body.
     * The free-doubling carrier space: 8 sets priced, all byte-identical.
     * The MEM_IN_STRUCT_P conversion of every OTHER site in the body: 11
       groups priced, all inert or worse (table above).
     * (A) conditions 1 and 2, and the four reassigned-intermediate spellings.
     * All five sweeps at base 46.

     1. (E), 22 rows, THE ONLY BIG ONE LEFT.  `g' must become a long-lived
        quantity so ascending allocation reaches $t0 (reg 8).  Two concrete
        openings this visit found and did not spend:
        (a) the two (D)-style argument loads in the tail block print
            INSN_PRIORITY 5 against competitors at 4/4/1, so they win on
            sched's FIRST key.  `priority()' is the longest downstream chain,
            so SHORTENING what those loads feed is the lever -- not a second
            set, not a device: they carry no 7f000001 boost to remove.
        (b) the pair-re-site spaces are now DONE on the 34-row body (see
            change 14) -- all three pairs are at a best-scoring site and the
            only better number is undefined behaviour.  Do not re-sweep them
            until something else moves the allocation again.
     2. (C), 6 rows, and it is now ONE question (above): why does break 2 fill
        from its fall-through?  Read `fill_simple_delay_slots''s forward scan
        and `mostly_true_jump' for that branch.  It adds a word, and the `n'
        pair now costs 17 rows to give back, so price the word first.
     3. (A), 5 rows.  Needs a real basic block between the `lo_sum' and the
        copy and nothing instruction-free survives jump1.  Lowest value.
     4. All five sweeps were re-run EMPTY on the 398/35 body (refsweep 2812
        points, devsweep 2100/round "no wrapper helps", stmtsweep,
        widthsweep, partsweep), and again on the 398/34 body -- see the
        sweeps section.  Every run reported its own base, so none was
        contaminated.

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
    UnkVec *m2;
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
    m2 = (UnkVec *)D_80083780;
    n->unk_08 = m2;
    m = m2;
    func_8003DB4C((int *)m, 6);
    r = (UnkSlot *)D_80082E80;
    n->unk_0C = (u32)r;
    func_8003DB4C((int *)r, 0xC);
    D_800814A8 = (u32)(p = (u8 *)n + 0x20);
    D_800E3D7C = p;
    p[0x13] = 0;
    q = p;
    if ((D_80082E60.unk_16 & 1) == 0)
    {
        for (;;)
        {
            do
            {
                m = (UnkVec *)D_80083780;
            } while (func_800A4E2C(&x, &y) < 0);
            if (D_80012090 != 0)
            {
                break;
            }
            if (func_80033BC0(0x1389) != 0)
            {
                break;
            }
            __asm__("");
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
    *((s16 *)m + 0x5) = v;
    *((s16 *)q + 0x44) = v;
    *((s16 *)q + 0x45) = v;
    *((u16 *)p + 0x51) |= 0x10;
    *(u32 *)((u8 *)r + 0xC) = 0x2C808080;
    *((s32 *)q + 0x17) = (s32)n;
    *((s32 *)q + 0x16) = (s32)n;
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
    n++;
    n--;
    b = (u8 *)0x80010000;
    g = (u8 *)&D_80083160;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x14) |= 0x4000;
    *(UnkDngLo16Name13 *)(q + 0x34) = *(UnkDngLo16Name13 *)0x8001020C;
    *(s8 *)(q + 0x42) = 0;
    *(s8 *)(q + 0x41) = 0;
    *(u32 *)(p + 0xDC) = 0x2C808080;
    *(u32 *)(p + 0xE0) = 0x2C808080;
    k = D_800DD264[(s16)(*(u16 *)(b + 0x20A2))];
    *(s16 *)(g + 0xC4) = k;
    D_800DCE60[0] = k;
    D_800DCE60[3] = D_800DD26C[(s16)(*(u16 *)(b + 0x20A0))];
    D_800DCE60[2] = 0;
    D_800DCE60[1] = *(u16 *)(g + 0xC6);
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
        if (g)
        {
            func_800A6C00();
        }
        else
        {
            func_800A6C00();
        }
    }
}
