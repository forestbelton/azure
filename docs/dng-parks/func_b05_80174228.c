/* PARK: func_b05_80174228, csrc/ovl_dng_b05.c, agent-b05-4228b, 2026-12-01.
   (visit 1: agent-h202, 2026-11-25 -- INHERITED NOTES below.
    visit 2: agent-b05-4228, 2026-12-01 -- eleven changes, 355/122 -> 352/12.
    visit 3: THIS ONE -- 352/12 -> 352/11, and the L2 cluster's mechanism is
    now named at the pass level with the two obstacles that remain.)

   TARGET 352 words.  BUILT 352 words -- **WORD-EXACT** -- 5 ALIGNED
   DIFFERENCES (inherited 12).  Every number below was measured with
   aligndiff on a standalone onefunc file at 0.10 s/candidate (~140
   candidates this visit); the live body reproduces from a PRISTINE copy of
   committed `csrc/' via parksplice, and ovlverify reads 352/352 words.

   **L2 IS CLOSED.  THE WHOLE RESIDUE IS NOW ONE CLUSTER, 5 WORDS:**

     L1  5 rows -- the `-0xA0' loop invariant hoisted one loop too far.
         **UNREACHABLE BY SPELLING, WITH EXACT ARITHMETIC** (below).
         This is a result, not an unmeasured row.  Everything else in the
         function is byte-exact: the ONLY differences are the target's
         `addiu $a3, $zero, -0xA0' at word 26 (missing here), the candidate's
         `li $t0, -160' at word 41 (rematerialised inside the loop), the
         `sh $a3'/`sh $t0' register at word 43, and two branch
         displacements at words 39/40 and 46 derivative of the insertion.

     L2 WAS 7 rows in visit 2 ("the fold stays") and 6 after this visit's
     first change.  It is now 0.  Visit 2's diagnosis of L2 was RIGHT and
     ITS REMEDY WAS WRONG: the cse fold can be removed for no words at all,
     and once it is, the delay slot, the registers and the whole 13-row
     cascade come out right by themselves.  Three changes did it, and the
     third was found by a sweep that visit 2 had recorded as empty.

   ===================================================================
   THIS VISIT'S CHANGES -- 12 -> 5 rows, AND THEY ONLY PAY TOGETHER
   ===================================================================

   (L) THE `t->v3' STORE ABOVE THE `t->v0' READ, A FRESH `u8 tv' FOR THE
       tex[3] BYTE, THE GATE'S COMPARE IN ITS OWN STATEMENT, AND A
       DUPLICATED ARM ON `t' AROUND THE tex[3] READ.  Four changes; the
       first three are each a REGRESSION on their own and the fourth was
       found only after the other three had landed:

           park's body (visit 2)                      352 | 12
           + `t->v3 = ux;' above `m = t->v0 + 2;'     352 | 25   ("b1")
           + a fresh `u8 tv' instead of reusing `ux'  353 |  9   ("i3")
           + the compare hoisted into `span'          352 | 11   ("j5")
           + `if (t)' duplicated arm on the tex read  352 |  9   (devsweep)
           + the compare's holder changed to `tc'     352 |  5   <-- LIVE

       WHAT EACH ONE IS FOR:
       * the store above the read un-folds `t->v0' (see the cse section);
       * the FRESH local is what fixes the REGISTER PAIR -- `tv' takes $v0
         and the `t->v0' read takes $v1, which is the target's assignment,
         and it is what closes the 13-row cascade `b1' pays when the byte
         is held in `ux'.  Visit 2's change (A) said "reusing the dead
         `ux' is worth 2 words, a NEW local only 1"; that was measured on
         the 355/353-word body and **its sign is now reversed**.  On this
         body the fresh local is what makes the gate match at all.
       * the compare in its own statement stops it being merged into the
         branch (see the sched section) -- but ONLY for a holder gcc will
         not merge away, and WHICH holder is worth 26 rows: on the body
         with the duplicated arm, `tc'(fresh), `j', `k', `uy' and `ux' all
         measure 5, while `ax' 12, `nb' 18, `q' 25, `na' 28, `ay' 31, and
         `span' -- the best holder on the body WITHOUT the arm -- is 9.
         All five 5-row holders produce the IDENTICAL residue, so they are
         the same stream; `tc' is in the body because it is a fresh name
         that overloads nothing.
       * the duplicated arm is devsweep's, and it is SAFE: both arms are
         identical, so the program does not depend on the condition's
         value at all, and `t' is assigned UNCONDITIONALLY ten statements
         above it (`t = (POLY_FT4 *)*(u32 *)(g->unk_00 + 0x8D0);') on
         every path that reaches the site -- the brief's gate-2 reading.
         It is NOT the UB class the 59-row body's find was.

       **THE ORDER MATTERS AND IT IS THE BRIEF'S "CHANGES THAT ONLY PAY
       TOGETHER".**  `b1' alone is +13 rows.  `i3' alone takes the body
       OUT of word-exactness.  devsweep had been run on five earlier
       word-exact bodies of this function and came back EMPTY on all five;
       it found this device on the first round of the sixth, because the
       three changes above had moved the allocation.  Re-running the
       sweeps after a change that moves the allocation is what closed L2.

   ===================================================================
   THE MECHANISM OF THE FOLD -- NAMED, NOT GUESSED (cse.c)
   ===================================================================

   Visit 2 said "for cse not to fold, a store must separate the zero store
   from the read".  The rule is sharper and it is in `note_mem_written'
   (cse.c): for a store to a MEM whose address VARIES (a pointer with no
   constant qty, i.e. every `t->x' here),

       if (! (... && GET_MODE (written) != QImode && ...))
         writes_ptr->all = 1;

   so **ANY BYTE STORE THROUGH A POINTER SETS `all' AND `invalidate_memory'
   WIPES EVERY `in_memory' ENTRY IN THE TABLE.**  Not just an overlapping
   one -- `invalidate'/`refers_to_mem_p' would have disambiguated 0x25 from
   0xD perfectly well (same base reg, non-overlapping [start,end)).  It is
   the QImode escape hatch that does it, and it is why `t->v3 = ux' kills
   the cached `(mem:QI t+13) == 0' from ten insns earlier.

   TWO CONSEQUENCES, both measured:
     * the fold is free to block -- `t->v3 = tv;' above `m = t->v0 + 2;'
       costs no instruction and un-folds the read.  No local, no second
       read, no word.
     * cse only ever propagates CONSTANTS through a MEM.  `t->v3 = tv'
       records `(mem:QI t+37) = (reg tv)', and the arm's
       `(zero_extend:SI (mem:QI t+37))' is NOT a constant, so the arm
       re-loads `lbu $v0, 0x25($s0)' -- in the candidate and in the target
       alike.  That row was never a fault.

   AND THE ZERO STORE'S POSITION IS SEPARATELY PINNED.  Its words 226/227
   require its statement to sit AFTER `t->u2 = t->u3 = ...' in source: put
   it before, and sched drops the two `sb $zero' into the FIRST division's
   mult gap at 214/215 instead of the second's (measured, 4 rows, the whole
   `s07' family at 352/15).  So `t->u2/u3' is NOT available as the
   invalidator, and `t->v3 = ux' is the only free one.  Also measured:
   moving `t->u0 = t->u1 = k;' below the zero store to invalidate instead
   costs a word (353/44).

   ===================================================================
   HOW L2 WAS CLOSED: ONE sched2 READY-LIST TIE AT T-2
   ===================================================================
   This section is the derivation, kept because it is what the four
   changes are FOR and because it is the only part of this park a later
   agent needs if the gate ever regresses.  It describes the 353-word
   intermediate ("i3"), where the tie was still lost.

   THE 353-WORD BODY ("i3").  From the live body, three lines:
       -                span = (u32)tv < 2;
       -                if (!span)
       +                if ((u32)tv >= 2)
   i.e. the compare left inside the `if' and the store/read order kept.
   It measures **353 words / 9 ALIGNED DIFFERENCES**, and its only faults
   outside L1 are:

       +  233      lbu v1,13(s0)                 (candidate: 4 words early)
       X  238/237  nop            | lbu $v1, 0xD($s0)
       R  157, 329 -- two branch displacements, derivative of the length

   Everything else in the gate is byte-identical to the target, DELAY SLOT
   INCLUDED:
       236 lbu $v0,0x16($sp) / 237 lbu $v1,0xD($s0) / 238 sb $v0,0x25($s0)
       239 sltiu $v0,$v0,2   / 240 bnez            / 241 addiu $a0,$v1,0x2
       242 lbu $v0,0x25($s0) / 243 nop             / 244 addu $a0,$v1,$v0
   The ONE extra word is a STALL: the `lbu 0xD' is scheduled at 233 instead
   of 237, so nothing fills the `lbu 0x16($sp)' load delay and `final'
   emits a nop.  **There is no missing or extra operation.**

   WHY 233 AND NOT 237 (read off sched.py's trace of the block):

       ;; ready list at T-2: 593 (26) 597 (26), now 597 593
       ;; ready list at T-3: 593 (26) 589 (26), now 589 593
       ;; ready list at T-4: 593 (26), now 593
       ;; launching 586 before 593 with no stalls at T-5
       ;; ready list at T-6: 576 (25) 578 (25) 581 (19) 591 (25),
       ;;                    now 591 578 576 581
       ;; insn 578 has a greater potential hazard, now 578 591 576 581
       ;; ready list at T-7: 591 (25) ... blocking insn 591 for 1 cycles

   591 = `lbu $v1,0xD', 586 = `lbu $v0,0x16($sp)', 589 = `sb 0x25',
   593 = `addiu $a0,$v1,2', 597 = `sltiu', 598 = the branch.
   Scheduling runs BACKWARD, so T-2 is the insn emitted just before the
   branch.  The target's order is 593 at T-2, 597 at T-3, 589 at T-4,
   591 at T-5, 586 at T-6.  The candidate puts 597 at T-2, which pushes
   593 to T-4, which (load latency 2) forbids 591 before T-6, where it
   meets the two `t->u2/u3' stores at the same priority and LOSES.

   SO THE WHOLE OF L2 IS "GET 593 CHOSEN AT T-2", AND THERE ARE EXACTLY
   TWO KEYS, both blocked:

   1. `rank_for_schedule' (sched.c).  Key 1 is INSN_PRIORITY -- both are
      38.  Key 2 is the class against `last_scheduled_insn' -- both are
      class 3, because MIPS `ADJUST_COST' (mips.h:3187) zeroes any
      anti/output dependence and `insn_cost' then floors it at 1, which is
      exactly the test for class 3.  Key 3 is `INSN_LUID (tmp) -
      INSN_LUID (tmp2)' with tmp = *y, i.e. **DESCENDING LUID: the LATER
      insn in source order is chosen first**.  597 is the `if's compare, so
      it is always later than `m = t->v0 + 2'.
        * Hoisting the compare into its own statement puts it earlier in
          LUID -- and COMBINE MERGES IT BACK into the branch whenever the
          holder is set once, so the body is bit-identical (353/9) for
          `tc', `uy', `ux', `j', `k', `s16/u8/u16 te', `tv' itself, and
          with `tv++; tv--;' or a copy through a second local to try to
          stop the merge: ALL 353/9.
        * A holder with a SECOND set in the loop does stop the merge (that
          is the live body's `span'), but then the compare no longer writes
          $v0, the anti-dependence that kept `sb 0x25' out of the T-2 ready
          group is gone, the store enters it and WINS (see 2), so the slot
          goes back to the `sb'.  Measured holders with a second set:
          span 11, uy 13, j 13, k 13, nb 20, q 26, na 29, ay 32, ax 35,
          w 354/10.  `span' is the best of that family and is the live body.
   2. `schedule_select' (sched.c).  Within one priority group it takes the
      member with the greatest `potential_hazard'.  A store is on mips.md's
      "memory" function unit (max_blockage > 1); `addsi3_internal' and
      `sleu_si_const' match NO `define_function_unit' at all, so
      `insn_unit' is -1 and `potential_hazard' returns 0 for them.
      **A store in the group therefore always beats the addiu and the
      compare**, which is why every arrangement that lets `sb 0x25' reach
      T-2 puts the `sb' in the delay slot.

   THE ONLY ESCAPE WOULD BE INSN_PRIORITY 39 FOR 593, i.e. 38 for 591.
   `priority(x) = max over LOG_LINKS of priority(p) + insn_cost(p) - 1',
   so 591 needs either an anti/output dep on an insn at 38 (only 589
   precedes it, and 591 writes $v1 while 589 reads $v0/$s0 -- no conflict)
   or a TRUE dep on a load at 37 (586).  Both would follow from sched
   failing to disambiguate `sb 0x25' from `lbu 0xD'.  It does not: same
   base register, distinct constant offsets.  Routing the read through a
   second pointer to break that (`tb = (u8 *)t + 0xD; m = *tb + 2;',
   `tb = (u8 *)t; m = tb[0xD] + 2;', the store through `tb' instead, and a
   two-step `tc = (u8 *)t; tb = tc + 0xD;') is folded back by combine in
   every form: all four measure 353/9, bit-identical.
   Reading `t->v0' back into `tv' so the load anti-depends on the store
   (which DOES give 593 priority 39 by construction) measures 13 to 32 rows
   -- the register pair is destroyed by it.  Nine holders tried.

   **AND THAT IS WHERE I WAS WRONG FOR AN HOUR, SO IT IS WORTH WRITING
   DOWN.**  I concluded from the above that L2 needed `m = t->v0 + 2' to
   carry a higher INSN_LUID than the `if's own compare WHILE that compare
   still wrote the tex[3] byte's register -- two requirements that are
   contradictory in gcc 2.7.2 (the first needs the compare hoisted out of
   the `if', the second needs it merged back into it) -- and wrote L2 up as
   a reorg/sched-level negative.  The escape is that the tie never has to
   be WON: with the duplicated arm in place the whole group's priorities
   move, and the hoisted compare (which does keep the `sb' in the T-2 ready
   group) stops costing anything, because the `sb' is no longer the insn
   that ends up adjacent to the branch.  **The lesson is the brief's: a
   derivation that proves a particular ROUTE is blocked proves nothing
   about the cluster, and the thing that broke it was a sweep re-run, not
   a sharper derivation.**  I nearly handed this park back at 11 rows with
   a confident wrong verdict.

   ===================================================================
   L1 -- UNREACHABLE, AND NOW WITH THE EXACT NUMBERS
   ===================================================================
   `svp[i].vz = -0xA0' and `= 0x10' are invariants of the seeding `for'.
   loop.c hoists both out of it; in the OUTER (`while') pass, 954 (-0xA0)
   is hoisted again -- out of the `while' -- where it crosses 5 calls,
   spills, and reload rematerialises it as `li $t0,-160' inside the loop.
   The target keeps both before the `for' ($a3 = -0xA0, $a2 = 0x10).

   `move_movables' (loop.c:1730) moves m when
       already_moved[regno] || threshold * savings * m->lifetime >= insn_count
   and `insn_count *= 2' at :1709 for EVERY `moved_once' movable it reaches,
   cumulatively.  From the `-dL' dump of the live body:

       Loop from 30 to 864: 303 real insns.          <- insn_count base
       Insn  43: regno 141 (life  1)  not moved_once, not desirable
       Insn 954: regno 125 (life 30)  halved  ->  MOVED to 967   (the fault)
       Insn 956: regno 129 (life 30)  halved  ->  not desirable
       Insn 939: regno 147 (life 69)  halved  ->  not desirable

   savings = 1 (its minimum) for all three.  954 sees insn_count = 606 and
   956 sees 1212, so 954 passing gives threshold >= 20.2 and 956 failing
   gives threshold < 40.4; 939 (insn_count 2424) failing tightens it to
   threshold < 35.1.  Independently, mips.h's FIXED_REGISTERS over 75 regs
   leaves 67 non-fixed and `-msoft-float' fixes the 32 FP regs via
   CONDITIONAL_REGISTER_USAGE, so `threshold = (loop_has_call ? 1 : 2) *
   (1 + n_non_fixed_regs)' = 35.  **threshold = 35.**

   (On the LIVE body the same four lines read 306 real insns and insns
   974/976 at life 30 -- the duplicated arm added 3 insns and changed
   nothing else.)

   THERE ARE EXACTLY THREE TERMS AND ALL THREE ARE BLOCKED.

   1. insn_count.  To make 974 fail we need 35 * 1 * 30 = 1050 < 2 *
      insn_count, i.e. insn_count > 525 against the body's 306 -- **+219
      real insns, +72%**.  The `if (t)' device is worth +3, so this is
      ~73 more devices.  Not a spelling.
   2. lifetime.  Need <= 17 against 30 (35*18 = 630 > 612 already).
      `lifetime' is empirically (seeding-`for' real insns + 12): 18 -> 30
      here, 22 -> 34 when the `vz' if/else moves to the top of the `for'
      (measured, h1).  So lifetime <= 17 needs a `for' body of <= 5 real
      insns, which cannot hold four stores and two conditionals.
   3. THE DOUBLING -- visit 2's route, "ONE MORE `moved_once' movable
      recorded BEFORE 974".  It is sound: one more doubling puts 974 at
      4*306 = 1224 > 1050 and BOTH constants stay before the `for', which
      is the target.  **I attacked it directly and it is blocked in four
      distinct ways, each one measured on the live body (all 352/5, i.e.
      free in the output and inert in the dump):**
        (a) a plain copy of a while-invariant inside the `for'
            (`sp2 = svp;', three forms): CSE1 DELETES IT -- the `for'
            loop's movable list is unchanged at 4 and its real-insn count
            unchanged at 18.  cse runs before loop (toplev.c), so a copy
            never reaches scan_loop.
        (b) a MEM read of a slot written only BEFORE the `while'
            (`ax = *(s16 *)&tex[2];' and four variants): it DOES create
            three new INNER movables, hoisted before the constants -- and
            **NOT ONE OF THEM APPEARS IN THE OUTER LIST**, because the
            `while' body contains five calls, so `unknown_address_altered'
            is set and NO MEM read can be a while-level invariant at all.
            That, and not "its source is written inside the while", is the
            real reason the `w'/`-w' movables are not outer movables either
            -- visit 2's explanation of that was the right fact for the
            wrong reason.
        (c) a register computation over a while-invariant, held in an
            EXISTING local (`ax = (s32)svp + 1;' and eight variants):
            survives cse1 and IS hoisted by the inner pass -- and is
            rejected at the outer level by loop.c:804's `n_times_set != 1',
            because every existing local is assigned somewhere else in the
            `while' body.  Dump confirms: hoisted to 974 inner, absent
            from the outer list.
        (d) the same with a FRESH local (`s32 tz;', six variants): the set
            is then DEAD, and cse1 deletes a set whose destination is
            never used -- the `for' is back to 18 real insns and 4
            movables.  A fresh holder therefore needs a USE, the use must
            be free, and there is none: nothing in the `while' recomputes
            a value derived from `svp', `vv', `g' or `s'.
      So the requirement is a local that is set inside the seeding `for'
      from a while-invariant REGISTER, set exactly once in the whole
      `while', and USED for free.  Three of those four are satisfiable;
      the fourth is not.

   **L1 is a measured negative, not an unmeasured row.  Do not spend a
   visit on it without a new idea for (d)'s free use.**

   ===================================================================
   LADDER -- this visit only.  All on the 352/12 body of visit 2
   unless a different base is named.  Visit 2's ladder is still valid and
   is NOT repeated; its last three rows are superseded by this one.
   ===================================================================

   | change                                                  | on  |words|rows|
   | visit 2's body (re-measured, reproduces)                 |  -  | 352 |  12|
   | `t->v3 = ux;' above `m = t->v0 + 2;'  ("b1")             | 12  | 352 |  25|
   |   b1 + `t->v0 = t->v2 = 0;' above `t->u2'                | b1  | 352 |  36|
   |   b1 + the zero store split in two                       | b1  | 352 |  25|
   |   b1 + `m = 2 + t->v0' / `m = t->v3 + t->v0'             | b1  | 352 |  25|
   |   b1 + an explicit holder for `t->v0': ax 30, ay 30,     |     |     |    |
   |     na 31, nb 36, q 350w, span 27, j 25, k 38, uy 25     | b1  | 352 |  25+|
   |   b1 + `u32 ux' 27 / `u8 ux' 26 / ux declared first 25   | b1  | 352 |  25+|
   |   b1 + `ax' 34 / `uy' 31 / `ay'(=b1) for the tex byte    | b1  | 352 |  31+|
   | b1 + a FRESH `u8 tv' for the tex[3] byte  ("i3")         | b1  | 353 |   9|
   |   the same with `u16 tv'                                 | b1  | 353 |   9|
   |   i3 + compare hoisted, holder set ONCE (16 spellings)   | i3  | 353 |   9|
   | i3 + compare into `span'                          ("j5") | i3  | 352 |  11|
   |   i3 + compare into uy 13 / j 13 / k 13 / nb 20 / q 26   | i3  | 352 |  13+|
   |   i3 + compare into na 29 / ay 32 / ax 35 / w 354w       | i3  | 352 |  29+|
   |   i3 + read `t->v0' back into `tv' (9 holders)           | i3  | 353 |  13+|
   |   i3 + the read via a second pointer (4 forms)           | i3  | 353 |   9|
   |   j5 + `span' declared in 6 other positions (all inert)  | j5  | 352 |  11|
   | j5 + `if (t)' duplicated arm on the tex[3] read   (dev1) | j5  | 352 |   9|
   | dev1 + the compare's holder -> fresh `tc'                |dev1 | 352 |   5|  <-- LIVE
   |   dev1 + the holder -> j / k / uy / ux (identical rows)  |dev1 | 352 |   5|
   |   dev1 + the holder -> ax 12 / nb 18 / q 25              |dev1 | 352 |  12+|
   |   dev1 + the holder -> na 28 / ay 31 / span 9 / m 9      |dev1 | 352 |   9+|
   |   dev1 + the holder -> mn 349w / mx 346w / w 353w        |dev1 |349- |  43+|
   | zero store above `t->u2' + holder `span'  ("s07")        | 12  | 352 |  15|
   |   s07 with holder ay 18 / ax 18 / na 19 / nb 24 / j 15   | 12  | 352 |  15+|
   |   s07 bare (no holder)                                   | 12  | 353 |  19|
   | the `ux' read moved above the division chain (4 forms)   | 12  | 352 |  36+|
   | `t->u0 = t->u1 = k;' moved below the zero store          | 12  | 352 |  44|
   |   ...with `t->v3 = ux' above the read as well            | 12  | 352 |  54|
   | the 2nd division split into a local, then stored         | 12  | 357 |  65+|
   |   ...into an `s16' local (j, k)                          | 12  | 354 |  20|
   | `vz' if/else moved to the top of the `for' body    (h1)  | 12  | 352 |  20|
   |   `vz' between the `vx' and `vy' stores            (h2)  | 12  | 352 |  12|
   |   `vy' first, then `vx', then `vz'                 (h4)  | 12  | 352 |  12|
   |   `vy', `vz', `vx' 22 / `vz' arms swapped 13 or 21       | 12  | 352 |  13+|
   | STALE-REJECTED RE-MEASURES, all INERT on this body (12): |     | 352 |  12|
   |   `mx = (uy << 16) | mx';  `u16 uy' declared before `ay';|     |     |    |
   |   `* 4' for `<< 2';  `(s16)tex[2]/0x17 + k';  `mn + w';  |     |     |    |
   |   `(mn >> 16) + arr[i]';  `nb' declared before `na';     |     |     |    |
   |   `(u8)w' for `*(u8 *)&w';  na/nb declared early;        |     |     |    |
   |   `m' declared late                                      |     |     |    |
   | ...and the ones that are WORSE on this body:             |     |     |    |
   |   `w = nb + na' 15; `nb' statement before `na' 21;       |     |     |    |
   |   `q = i * span / 0x17' 13; `t->v3 = t->v1 = m' 14;      |     |     |    |
   |   `m = t->v3 + t->v0' 13; `__builtin_abs(i - 0xB)' 351w; |     |     |    |
   |   `q' and `span' from one expression 351w/44             |     |     |    |

   ===================================================================
   SWEEPS
   ===================================================================
   | body     | width | stmt | part | dev                 | ref  |
   | 59 rows  |  -11  | none | none | -9 but UB, REJECTED | n/a  |
   | 31 rows  | none  | none | none | none                | none |
   | 24 rows  | none  | none | none | none                | none |
   | 16 rows  | none  | none | none | none                | none |
   | 12 rows  | none  | none | none | none                | none |
   | 11 rows  | none  | none | none | **-2, SAFE, LANDED**| none |
   | 5 rows   | none  | none | none | none                | none |

   **THIS IS THE ENTRY THAT MATTERS.**  devsweep came back EMPTY on five
   successive word-exact bodies of this function (59, 31, 24, 16, 12 rows)
   and visit 2 concluded "on this function the sweeps' value was confirming
   the negatives".  Re-run on the 352/11 body -- after three changes that
   MOVED THE ALLOCATION -- it found `if (t)' around the tex[3] read in its
   FIRST round, worth 2 rows, and that device is half of this visit's seven.
   Five empty runs are not evidence the tool has nothing to find on the
   next body.  All five sweeps were re-run on the 11-row body, each
   reporting `base 11 rows, 352/352 words' as its own canary: widthsweep
   "no width change helps", stmtsweep "5 movable assignment(s) ... no safe
   move helps", partsweep "2 names ['w','z'] ... no partition helps",
   refsweep "26 name(s), 3430 candidate insertion point(s) ... no cancelled
   pair helps", devsweep the find above (and nothing in round 1).

   ALL FIVE WERE THEN RE-RUN ON THE 352/5 LIVE BODY and all five are
   empty, each reporting `base 5 rows, 352/352 words' as its canary --
   which is also an independent confirmation of this park's figure by five
   separate tools.  devsweep reports `1 device(s) already in the body,
   83 statement(s), 27 name(s) -> 2324 candidates per round ... no wrapper
   helps'.  **So every sweep in the toolbox is exhausted on this body, and
   the 5 remaining rows are L1 and nothing else.**
   I also ran widthsweep and partsweep ON `i3' (`--body', both confirming
   `base 9 rows, 353/352 words').  partsweep: empty.  widthsweep found two
   width changes that make `i3' WORD-EXACT -- `s32 w' -> `u8 w' at 352/38
   and **`s32 ay' -> `u16 ay' at 352/17** -- and BOTH ARE SEMANTICALLY
   WRONG, so neither may be landed: `ay' holds `*(s16 *)(&xy + 2)' and is
   the operand of the SIGNED compares `(mx >> 16) < ay' and
   `ay < (mn >> 16)'; widened unsigned, a negative screen y compares the
   wrong way and the min/max box is wrong.  (`w' is address-taken by
   RotTransPers, so `u8 w' is worse than wrong.)  widthsweep cannot see
   either -- it only edits declaration text.  **So the useful fact is that
   `i3's extra word CAN be removed by a width change; it costs 8 rows and
   the only two that do it change the program.**
   I also swept the declaration POSITION of `span' (six placements, the
   change-(C) axis) on the 11-row body: all six inert at 11, canary 11.

   HAND SWEEPS ON THE LIVE 352/5 BODY, all inert (352/5) and therefore all
   free in the output -- they are recorded because each one is a NEGATIVE
   FOR L1 and the dump explains why (see L1 term 3):
     `sp2 = svp;' inside the seeding `for', three forms;
     `ax/ay = *(s16 *)&tex[2]' and `*(u16 *)&tex[0]' inside it, two
       positions;  `ax = (s32)svp + 1 / (s32)vv + 1 / (s32)s + 1 /
       (s32)g + 1 / -(s32)svp / (s32)svp << 1', two positions, three
       holders;  `s32 tz = (s32)svp + 1' and four variants with a FRESH
       holder, two positions.
   `mn = *(s16 *)&tex[2];' is 353 words and `mx = (s32)svp + 1;' is 353 --
   those two locals are live across the seeding loop, so a store to them
   is not dead.

   THE devsweep FIND ON THE 59-ROW BODY IS UNSAFE AND MUST NOT BE RELANDED:
   `if (m) { svp = sv; } else { svp = sv; }' measures 50 rows against 59, and
   `m' is assigned only inside the inner drawing loop while `svp = sv;' is
   before the `while' -- so the condition reads an UNINITIALISED local.
   Every duplicated arm needs that same check.  Nothing in this visit's
   candidates reads an unassigned local: `span', `tv', `uy', `j', `k' are
   each ASSIGNED before being read at every site used above.

   ===================================================================
   INHERITED NOTES from agent-h202 -- structural, still load-bearing
   ===================================================================

     NO TWIN. dngtwin finds nothing at 0.70; xsibs lists this stub not at
     all. dngcallee.py gives func_s68_80024B20 and func_s36_80024798 at 5 of
     7 symbols; func_s36_80024798 (csrc/ovl_dng_s36.c) is the right SKELETON
     -- the chain walk off p - 8, the +0x8D0 prim cursor and the inlined
     addPrim come from it. func_800DBA90's record layout came from
     csrc/ovl_dungeon_800D50FC.c and from the landed func_b04_801743EC.

     WHAT IT DOES. A 23-segment semi-transparent beam, drawn once per node of
     the tag chain off p - 8. Per node: seed four SVECTORs as a 0x80-wide,
     0xB0-deep quad (vx +/-0x40, vy 0, vz 0x10 or -0xA0 by parity), rotate
     them in place through func_800DBA90 with the view's -0x80083160+0xC8 yaw
     and the node's first 8 bytes as the translation, RotTransPers all four
     while accumulating (z - 8) and tracking a packed min/max xy box, average
     the depth by 4, build a 23-entry symmetric half-width taper from the
     node's +0xE halfword, and if the averaged depth is under 0x1E0 emit 23
     POLY_FT4s whose grey ramps with the taper, whose u-span is i/23 of the
     texture width and whose x-span interpolates the box, inserting each on
     OT row `depth'.

     THE MIN/MAX BOX IS NOT A DVECTOR. The target keeps both halves of each
     corner in ONE REGISTER ($s2 = min, $s3 = max) and inserts the halves
     with `and'/`or'. A psyq DVECTOR (two shorts, align 2) is BLKmode here --
     layout_type refuses a non-BLK mode for a RECORD whose TYPE_ALIGN is
     under its size with STRICT_ALIGNMENT on -- so `DVECTOR mn' goes on the
     STACK. The same fact puts `xy' at a 4-byte slot: as a `DVECTOR' it is a
     BLKmode temp that assign_stack_temp rounds to BIGGEST_ALIGNMENT = 8, so
     the frame comes out 0xD8 instead of 0xC8. `s32 xy' read through
     `*(s16 *)&xy' lands at 0x88 with `w' at 0x8C, the target's frame exactly.

     FRAME, read off the listing and reproduced: 0x10 outgoing args, `u16
     tex[4]' at 0x10, `SVECTOR sv[4]' at 0x18, `u8 rec[0x20]' at 0x38,
     `u16 arr[0x18]' at 0x58, `s32 xy' at 0x88, `s32 w' at 0x8C (both
     address-taken via RotTransPers), THREE SPILL SLOTS at 0x90/0x94/0x98,
     and ten saves at 0xA0..0xC4.

     (1) AN 8-BYTE `memcpy' FROM A NAMED ARRAY COMES OUT ALIGNED.
     `memcpy(dst, D_b05_8017087C, 8)' emits `lw'/`sw', not the target's
     `lwl'/`lwr', while the SAME call at 0x20 bytes emits `lwl'/`lwr'.
     expr.c's `emit_block_move' takes the `move_by_pieces' path when
     `move_by_pieces_ninsns(size, align) < MOVE_RATIO', and that function
     RAISES align to MOVE_MAX. Routing the source through a `u8 *' LOCAL
     (`s = (u8 *)D_b05_8017087C; memcpy(tex, s, 8);') forces
     get_pointer_alignment to 1 and restores the unaligned pair.

     (2) THE `while' BODY MUST READ THE PARAMETER INTO ITS OWN CURSOR
     (`e = p'). Without it `p' stays in a callee-saved register: 341 / 237.

     (3) THE SVECTOR ARRAY IS REACHED THROUGH ONE POINTER LOCAL (`svp').
     Indexing the array directly makes two pseudos and two spill slots.

     (4) THE mn/mx SEEDING IS AFTER func_800DBA90(rec). $s2/$s3 are
     callee-saved so the `andi' halves hoist across the call on their own;
     seeding before the call puts all six words before it.

     (5) THE +0x25 V GATE IS ASSIGN-THEN-OVERWRITE, not if/else. The
     target's `addiu $a0, $v1, 0x2' sits in the `bnez' DELAY SLOT.

   ===================================================================
   VISIT 2's ELEVEN CHANGES -- still in the body, do not "simplify" them
   ===================================================================
   (A) hold `*(u8 *)&tex[3]' in a local and compare it UNSIGNED
       (`sltiu'), 3 rows.  **THE HOLDER CHOICE IS NOW A FRESH `u8 tv',
       not `ux' -- see change (L).**
   (B) `k' must NOT be updated by the second division: write
       `t->u2 = t->u3 = k + (s16)tex[2] / 0x17;' and leave `k' dead.
       2 words -- a `sll 16'/`sra 16' pair otherwise.
   (C) `s32 z;' declared ABOVE `SVECTOR *svp;' -- the spill-slot order is
       the declaration order (reload1's alter_reg walks pseudos in regno
       order; expand_decl fixes a local's regno by where it is declared).
       6 rows.
   (D) NO `do { } while (0)' around the `addPrim' -- the device OVERSHOOTS
       the `z'/`z*4' priority window.  Removing it was 30 rows.
   (E) `s16 j', not `s32 j' -- 51 rows.
   (F) `t->v0 = t->v2 = 0;' AFTER `t->u2 = t->u3 = ...', not before.
       2 rows for the row count AND it is what puts the two `sb $zero' at
       words 226/227 (see the fold section).
   (G) `m = t->v0 + 2;' before `t->v3 = ux;' -- 13 rows.  **THIS VISIT
       REVERSES THE STORE/READ ORDER AND KEEPS THE 13 ROWS ANYWAY**, because
       the fresh local (L) holds the allocation in place.  Visit 2's note
       that the reversal is "WORSE -- 18, 22, 25, 26, 29" was measured with
       `ux' as the holder every time.
   (H) widths: `u16 ux', `u16 uy', `s16 k' -- 11 rows (widthsweep).
   (I) no `j' temp in the taper loop: `arr[0xB-i] = arr[0xB+i] =
       (s16)arr[0xC-i] >> 1;' -- 5 rows (expand_assignment expands the
       LVALUE address first, so `0xB' is materialised before `0xC').
   (J) `(arr[i] - abs(0xB-i)) * 2' hoisted into a FRESH `na' -- 10 rows,
       and the cut point and the holder both matter.
   (K) `(e[0x18] << 2) + 0x5C' split into a FRESH `nb' -- 4 rows; `fold'
       reassociates `q + (X + 0x5C)' and only a separate statement stops it.
       (J) and (K) are a PAIR: each is wrong alone in the other's absence.

   DECLARATIONS
   void func_800DBA90(u8 *);
   extern const u8 D_b05_8017087C[];
   END DECLARATIONS
*/
s32 func_b05_80174228(u8 *p, UnkVec *vv)
{
    Unk80083160 *g;
    u16 tex[4];
    SVECTOR sv[4];
    u8 rec[0x20];
    u16 arr[0x18];
    s32 xy;
    s32 w;
    POLY_FT4 *t;
    UnkNode *n;
    s32 z;
    SVECTOR *svp;
    u8 *e;
    u8 *s;
    s32 mn;
    s32 mx;
    s32 i;
    s16 j;
    s16 k;
    s32 m;
    s32 ax;
    u16 ux;
    s32 ay;
    u16 uy;
    u8 tv;
    s32 tc;
    s32 span;
    s32 q;
    s32 na;
    s32 nb;

    s = (u8 *)D_b05_8017087C;
    memcpy(tex, s, 8);
    g = &D_80083160;
    z = 0;
    svp = sv;
    while (1)
    {
        e = p;
        w = 0x40;
        for (i = 3; i >= 0; i--)
        {
            svp[i].vx = w;
            if (i < 2)
            {
                svp[i].vx = -w;
            }
            svp[i].vy = 0;
            if ((i & 1) != 0)
            {
                svp[i].vz = -0xA0;
            }
            else
            {
                svp[i].vz = 0x10;
            }
        }
        *(s16 *)(rec + 0x8) = *(s16 *)(rec + 0xA) = 0;
        *(u8 **)rec = (u8 *)svp;
        *(u8 **)(rec + 0x4) = (u8 *)svp;
        *(s16 *)(rec + 0xC) = -*(u16 *)((u8 *)g + 0xC8);
        memcpy(rec + 0x10, e, 8);
        *(s16 *)(rec + 0x18) = 4;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
        mn &= 0xFFFF;
        mn |= 0x75300000;
        mn &= 0xFFFF0000;
        mn |= 0x7530;
        mx &= 0xFFFF;
        mx |= 0x8AD00000;
        mx &= 0xFFFF0000;
        mx |= 0x8AD0;
        for (i = 3; i >= 0; i--)
        {
            z += RotTransPers(&svp[i], &xy, (long *)&w, (long *)&w) - 8;
            ax = *(s16 *)&xy;
            ux = *(u16 *)&xy;
            if ((s16)mx < ax)
            {
                mx &= 0xFFFF0000;
                mx = ux | mx;
            }
            else if (ax < (s16)mn)
            {
                mn &= 0xFFFF0000;
                mn = ux | mn;
            }
            ay = *(s16 *)((u8 *)&xy + 0x2);
            uy = *(u16 *)((u8 *)&xy + 0x2);
            if ((mx >> 16) < ay)
            {
                mx &= 0xFFFF;
                mx |= uy << 16;
            }
            else if (ay < (mn >> 16))
            {
                mn &= 0xFFFF;
                mn |= uy << 16;
            }
        }
        z >>= 2;
        arr[0xB] = *(u16 *)(e + 0xE);
        for (i = 1; i < 0xC; i++)
        {
            arr[0xB - i] = arr[0xB + i] = (s16)arr[0xC - i] >> 1;
        }
        if ((u32)z < 0x1E0)
        {
            for (i = 0; i < 0x17; i++)
            {
                t = (POLY_FT4 *)*(u32 *)(g->unk_00 + 0x8D0);
                *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x28;
                na = (*(s16 *)&arr[i] - __builtin_abs(0xB - i)) * 2;
                nb = (*(s16 *)(e + 0x18) << 2) + 0x5C;
                w = na + nb;
                if (w < 0)
                {
                    w = 0;
                }
                t->r0 = t->g0 = t->b0 = *(u8 *)&w;
                SetPolyFT4(t);
                SetSemiTrans((u8 *)t, 1);
                t->tpage = GetTPage(2, 1, 0x340, 0x100);
                k = i * (s16)tex[2] / 0x17;
                t->u0 = t->u1 = k;
                t->u2 = t->u3 = k + (s16)tex[2] / 0x17;
                t->v0 = t->v2 = 0;
                if (t)
                {
                    tv = *(u8 *)&tex[3];
                }
                else
                {
                    tv = *(u8 *)&tex[3];
                }
                t->v3 = tv;
                tc = (u32)tv < 2;
                m = t->v0 + 2;
                if (!tc)
                {
                    m = t->v0 + t->v3;
                }
                t->v1 = t->v3 = m;
                span = (s16)mx - (s16)mn;
                q = span * i / 0x17;
                w = q;
                if (i < 0xB)
                {
                    w = q + *(s16 *)(e + 0xA);
                    if ((span >> 1) < w)
                    {
                        w = span >> 1;
                    }
                }
                else if (i >= 0xC)
                {
                    w = q - *(s16 *)(e + 0xA);
                    if (w < (span >> 1))
                    {
                        w = span >> 1;
                    }
                }
                j = w + mn;
                t->x0 = t->x1 = j;
                j += span / 0x17;
                t->x2 = t->x3 = j;
                t->y0 = t->y2 = arr[i] + (mn >> 16);
                t->y1 = t->y3 = arr[i] + (mx >> 16);
                addPrim((u32 *)(g->unk_00 + 0xB0) + z, t);
            }
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
