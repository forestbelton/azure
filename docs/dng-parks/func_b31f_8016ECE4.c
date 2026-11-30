/* PARK: func_b31f_8016ECE4 (ovl_dng_b31f) -- 117 words against a 118-word
   target / 3 ALIGNED DIFFERENCES.  Agent h173 (8 rows), agent h362 batch 35
   (3 rows), agent h319 2026-11-27 (3 rows), agent h334 2026-11-27 (3 rows),
   agent a304 2026-11-30 (still 3 rows -- BUT THE PARK'S TWO IMPOSSIBILITY
   PROOFS ARE BOTH WRONG AND ARE RETRACTED HERE, THE SINGLE-BLOCK SCHEDULE IS
   DERIVED IN FULL AND CONFIRMED BY A COMPILED WITNESS, AND THE REAL
   OBSTRUCTION IS A local-alloc QTY_CMP_PRI TIE, NOT A SCHEDULER ONE),
   agent a326 2026-11-30 (still 3 rows -- a304's model CONFIRMED against the
   dumps of three bodies, the (B)/(C) switch identified as sched1's BIRTHING
   BUMP and not LUID alone, a304's stated exit SHOWN TO BE CONDITIONAL, the
   "insn between the two luis" door OPENED AND MEASURED TO FLIP BOTH %hi
   REGISTERS, and then closed by a four-part proof that the insn it needs
   cannot exist.  READ THE a326 SECTION BEFORE THE a304 ONE.)
   One-member family.  OWNS NO JUMP TABLE.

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

   THE RESIDUE: rows 0..2 and 4..117 all match.  The target reads the gate
   byte at stream position 11, after all six prologue saves, with a `nop' in
   its load-delay slot at 12; the candidate reads it at position 3 where the
   saves then fill that slot, so the `nop' never appears and the body is one
   word short.  The three rows are the candidate's `lbu' at 3, and the
   target's `lbu' and `nop' at 11 and 12.  Every register and every lui in
   the PARKED body matches.

   ================================================================
   ==== a326, 2026-11-30.  READ THIS SECTION FIRST.  IT CONFIRMS a304's
   ==== MODEL, CORRECTS IT IN THREE PLACES, AND CLOSES ITS FIRST DOOR.
   ================================================================

   BASELINES REPRODUCED BEFORE ANY SWEEP: fresh parksplice = 117 words / 3
   aligned; onefunc standalone = 117/3; the `src, q, t' (B) body = 117/6 on
   both.  Canaries interleaved through every batch below; all read 3 and 6.

   A1. THE SWITCH BETWEEN THE TWO BASINS IS `adjust_priority's BIRTHING BUMP
       AT SCHED1, AND a304's "LUID decides" IS ONLY HALF OF IT.  Off the
       sched1 dump of the (B) body: EVERY insn in block 0 is bumped to
       `7f000001', so the ready list is sorted on INSN_LUID alone and
       LUID(ANDI=27) > LUID(Q=20) makes sched1 pick the ANDI first.  Add
       `t++; t--;' and the dump prints the ANDI as `33 (2)' -- UNBUMPED,
       because `birthing_insn_p' needs `reg_n_sets == 1' and the pair gave
       `t' three -- so Q wins and the body REVERTS TO THE PARKED ORDER, 6
       rows -> 3 rows with the parked residue exactly.  So the (B)/(C) switch
       has TWO handles, not one: the statement order (LUID) and the ANDI's
       set count (the bump).  Anything that adds a set to `t' flips the body
       to the parked basin; anything that adds a set to `q' flips it the
       other way.  That single fact explains most of the 3-vs-6 pattern in
       every table below, including a304's own.

   A2. THE LOAD READY-DELAY IS 2, AND THAT IS WHY THE TARGET'S SCHEDULE IS
       POSSIBLE AND BODY A MISSES IT BY ONE CLOCK.  mips.md's second `memory'
       function unit (ready-delay 2) is the one in force, not the default-3
       one; confirmed on both bodies' dumps (the ANDI picked at T-k launches
       the LBU at T-(k+2) every time).  Full sched2 pick order of the PARKED
       body, straight off the dump:

         T-1 BNE  T-2 LWS  T-3 Q  T-4 ANDI  T-5..T-10 the six saves
         T-11 LI  T-12 LWA  T-13 LBU  T-14 LUIG  T-15 LUIT  T-16 subu

       The ANDI at T-4 launches the LBU at T-6 -- ONE CLOCK AFTER THE FIRST
       SAVE -- and from there the dump prints `blocking insn 18 for 1 cycles'
       at every one of T-6..T-11, the gap rule, until the saves run out.  The
       target needs the ANDI at T-3 so the LBU launches at T-5 and beats a
       store on `potential_hazard' (load 2 > store 1).  THAT, not the
       emission order of the ANDI against Q, is what (B) buys.

   A3. SO a304's (B) IS RIGHT IN EFFECT AND WRONG IN FORM.  Both sched2
       emissions -- `... LBU / Q / ANDI / LWS / BNE' and
       `... LBU / ANDI / Q / LWS / BNE' -- give the target once `dbr' lifts Q
       into the slot and maspsx puts the nop between the LBU and the ANDI, so
       the park should not ask for a particular ANDI/Q order.  It should ask
       for the ANDI AT T-3.  (Which, since both are priority 2, both
       `potential_hazard' 0 and both `rank_for_schedule' class 3 against
       last_scheduled_insn = LWS, still reduces to LUID(ANDI) > LUID(Q) --
       so the requirement is unchanged, only its statement is.)

   A4. a304's LOCAL-ALLOC ARITHMETIC IS CORRECT AND IS NOW VALIDATED AGAINST
       `.lreg' ON THREE BODIES.  The quantities of block 0, with
       birth/death = 2*index in sched1's OUTPUT (local-alloc.c:2038/:2126 --
       and note `insn_number' counts every non-NOTE insn in the block, so a
       deleted insn that became a NOTE does not shift it):

       (B) body, output LUIT(0) LUIG(1) LWA(2) LBU(3) Q(4) ANDI(5) LI(6)
       LWS(7) BNE(8):
         table %hi [0,4)  2 refs  5000   qty #0
         gate  %hi [2,6)  2 refs  5000   qty #1
         table ptr [4,14) 3 refs  3000
         gate byte+t [6,16) 4 refs 8000   (the ANDI's dest tied in)
         LI        [12,16) 2 refs 5000
       8000 first takes $v0 over [6,16); the table %hi's [0,4) is DISJOINT
       from that, so it takes $v0 too, and the gate %hi is pushed to $v1.
       `.lreg' prints `Register 89 in 2 / Register 94 in 3' -- the exchange.
       The parked body differs ONLY in that its LBU precedes its LWA, which
       makes the gate byte BORN AT INDEX 2 so the table %hi's [0,6) OVERLAPS
       it and cannot have $v0.  Every hard register in both bodies, and in
       every new body below, comes out of this by hand.

       THE GENERAL CONDITION, with both %hi pseudos at 2 refs:
           (C) holds  <=>  i(LBU) - i(LUIG) < i(LWA) - i(LUIT)
       and (B) forces i(LWA) < i(LBU) and i(LUIT) < i(LUIG), so
           i(LUIG) - i(LUIT) >= 2 + (i(LBU) - i(LWA) - 1) >= 2,
       i.e. AT LEAST ONE INSN STRICTLY BETWEEN THE TWO LUIS -- a304's door
       (i), and the only door the arithmetic leaves at 2 refs.

   A5. THAT DOOR IS OPEN, AND IT IS MEASURED TO WORK.  Hoist the comparison
       constant into a local placed between `src' and `q':

           src = *(UnkVec **)(D_b31f_80174704 + 0x8);
           one = 1;
           q = D_b31f_80174704 + 0x20;
           t = D_80013611 & 3;
           if (t == one && (rand() & 1) == 0)

       sched1 emits LUIT(0) ONE(1) LUIG(2) LWA(3) LBU(4) Q(5) ANDI(6)
       LWS(7) BNE(8) -- the insn IS between the two luis -- and `.lreg'
       prints the table %hi in $v1 and the gate %hi in $v0: **(C) HOLDS AND
       THE EXCHANGE IS GONE.**  117 words / 8 rows.  What is left wrong is
       only that the hoisted `one' is a LONG block-local quantity ([2,16),
       priority 1428), so it is allocated last and takes $a0 while the table
       pointer takes $v1 -- the two registers the target has the other way
       round.  (`li a0,1' / `lw v1,0(v1)' in the diff.)

       AND THE ARITHMETIC SAYS WHAT FIXES THAT: keep the LITERAL `1' in the
       comparison, so the LI is born at index 7 with length 4 and priority
       5000 and blocks $v1 across the table pointer's range, and put some
       OTHER insn at index 1.  Predicted allocation, by hand, for output
       LUIT(0) X(1) LUIG(2) LWA(3) LBU(4) Q(5) ANDI(6) LI(7) LWS(8) BNE(9):
         gate byte [8,18) 8000 -> $v0;  gate %hi [4,8) 5000 -> $v0;
         LI [14,18) 5000 -> $v1;  table %hi [0,6) 3333 -> $v1;
         table ptr [6,16) 3000 -> $a0
       = THE TARGET'S FIVE REGISTERS EXACTLY.  So the whole park is now one
       insn.

   A6. AND HERE IS WHY THAT INSN CANNOT EXIST.  Four requirements, each read
       off the sched1 dump rather than guessed:

       (a) IT MUST CARRY THE BIRTHING BUMP.  `schedule_select' only ever
           looks at the TOP priority group (sched.c, the `for (i = 0; i < n_ready;
           i = j)' loop breaks as soon as one group has an unqueued member), and
           both luis are bumped to `7f000001'.  An insn at any lower priority is
           therefore never considered while a lui is ready, is picked LAST, and
           is emitted at INDEX 0 where it changes nothing.  So X must be a
           `(set p ...)' with `reg_n_sets[p] == 1' and p live.
       (b) ITS LUID MUST LIE STRICTLY BETWEEN LUIT's AND Q's, i.e. its RTL
           must sit between `src = ...' and `q = ...'.  Lower than LUIT's and
           it loses the T-9 pick; higher than Q's and it WINS at T-5 and is
           emitted between Q and the ANDI instead.
       (c) IT CAN HAVE NO BLOCK-0 INPUT.  It is emitted at index 1, so
           everything it depends on must be emitted at index 0 -- and index 0
           is LUIT, whose output is a `%hi' pseudo no C expression can read.
           This function takes NO PARAMETERS, so the only values available at
           block entry are constants and `$sp'.
       (d) IT MUST EMIT ZERO WORDS.

       (a) and (d) are incompatible.  The only zero-word SETs this compiler
       has are `(set r r)', which `final' skips but whose destination
       necessarily has two sets and so is never birthing, and an empty `asm'
       with an "=r" output, whose value is then uninitialised so every use of
       it is UB.  And (c) and (d) are incompatible too: a constant
       materialisation is a word.  Measured, as controls:
         * `z = 0;' between `src' and `q', with the four zero stores reading
           `z' -- BYTE-IDENTICAL to the baseline, because a zero constant
           needs no insn on MIPS, so it is not an index-1 insn at all;
         * `__asm__("" : "=r"(z));' there, z read in the `if' body -- 119/29
           and 119/15 for one store, because z then lives across both calls
           and buys a callee-saved register.  (UB; witness only.)

   A7. `combine_regs' CAN NEVER REACH A REGISTER INSIDE A MEM ON MIPS, AND
       THIS IS NOW A PROOF RATHER THAN A READING.  block_alloc walks into an
       operand looking for a REG only `while (GET_CODE (r1) == PLUS || MULT)'
       and only when `insn_operand_constraint[code][i][0] == 'p''.
       **config/mips/mips.md CONTAINS NO 'p' CONSTRAINT AT ALL** (grep).  So
       no MIPS insn can ever tie a quantity to a register that appears only
       inside a MEM address: the gate %hi can never join the gate byte's
       quantity, and the table %hi can never join the table pointer's.  Both
       of those would otherwise land this function outright.

   A8. a304's STATED EXIT IS CONDITIONAL, AND THE CONDITION IS THE ONE THAT
       BITES.  "n_refs(gate %hi) = 3 scores 7500 against 5000" is only true
       AT THE (B) OUTPUT ORDER.  Witness, measured here: read the gate
       through `gp = &D_80013611' and access `gp[1]' as well, so the `lo_sum'
       survives combine and `combine_regs' ties it -- `.lreg' duly prints
       `Register 94 used 3 times' -- and THE REGISTERS COME OUT EXCHANGED
       ANYWAY, 123 words / 22 rows, because the surviving `addiu' reorders
       sched1's output to LUIT / LWA / Q / LUIG / LBU / addiu / ... which
       collapses the TABLE %hi's length to 2 (priority 10000) and it wins
       outright.  Any device large enough to buy the reference is large
       enough to move the order that made the reference worth buying.  State
       the exit as "three references on the gate %hi AT THE
       LUIT/LUIG/LWA/LBU OUTPUT ORDER", or it is not an exit.

       And the reference itself is unbuyable for free, for a reason worth
       writing down: `reg_n_refs' is built by flow (flow.c:2122/:2566 -- the
       other two increment sites are under `#ifdef AUTO_INC_DEC', which MIPS
       does not define), flow runs ONCE and BEFORE combine, and it counts
       only LIVE insns.  The gate %hi's only possible references are
       `lo_sum's.  A `lo_sum' whose destination is dead is deleted BY FLOW
       and never counted; a `lo_sum' whose destination has exactly one MEM
       use is deleted by COMBINE and would be free -- but that MEM use is a
       SECOND LOAD, which is the word we do not have.  There is no third
       state.

   A9. FIVE SWEEPS RE-RUN ON A PLATFORM NO SWEEP HAD SEEN.  The table
       pointer hoisted into a named local,

           base = D_b31f_80174704;
           src = *(UnkVec **)(base + 0x8);
           q = base + 0x20;            -- or `t' here, for the parked order

       is BYTE-IDENTICAL to both bodies (117/3 and 117/6) and gives
       refsweep/widthsweep/partsweep/stmtsweep/devsweep a name they never
       had.  Nothing: refsweep 118/11 and 118/9 (both the wrong 118),
       widthsweep and partsweep empty, stmtsweep walks back to the parked
       body (117/3, a clean consistency check).  **devsweep's find is UB and
       must not be taken:** `if (t)' as a duplicated arm around
       `src = *(UnkVec **)(base + 0x8)' scores 118/10, and in the `src, q, t'
       order `t' IS NOT ASSIGNED YET at that point.

   A10. TWO-NAME CANCELLED PAIRS (`s += e; s -= e;'), WHICH refsweep DOES NOT
        GENERATE, SWEPT BY HAND ON BOTH BODIES.  They only ever move the body
        between the two known basins, exactly as A1 predicts:

        | pair, placed after the three head statements | A order | B order |
        |----------------------------------------------|---------|---------|
        | `q += t; q -= t;'                            | 117/17  | 117/17  |
        | `t += (s32)q; t -= (s32)q;'                  | 117/14  | 117/14  |
        | `src += t; src -= t;'  (through `u8 *')      | 117/6   | 118/11  |
        | `t += (s32)src; t -= (s32)src;'              | 117/3   | 117/3   |
        | `q += (s32)src; q -= (s32)src;'              | 117/17  | 117/17  |
        | `src += (s32)q; src -= (s32)q;'              | 118/16  | 118/11  |

        Note rows 3 and 4: the `src' pair flips the PARKED body into the
        exchanged-register basin (6 rows) and the `t' pair flips the (B) body
        into the parked one (3 rows).  Neither reaches both at once, and A1
        says why.

   A11. OTHER NEW CELLS, all aligndiff on the standalone with canaries:

        | spelling                                              | words | aligned |
        |-------------------------------------------------------|-------|---------|
        | the parked body re-spelt as three early `return's      |  117  |    3    |
        |   (byte-identical -- a clean control, not a lever)     |       |         |
        | the (B) body re-spelt the same way                     |  117  |    6    |
        | `base' named local, parked order                       |  117  |    3    |
        | `base' named local, (B) order                          |  117  |    6    |
        | `one = 1' hoisted, 3 positions, parked order           |  117  | 8,8,10  |
        | `one = 1' hoisted, 3 positions, (B) order              |  117  | 8,8,7   |
        | `gp = &D_80013611' FIRST, then direct read, (B) order  |  117  |    4    |
        |   -- NOT PROGRESS: aligndiff masks the relocation, and |       |         |
        |   the two luis are SYMBOL-SWAPPED here (the `lw' reads |       |         |
        |   $v0, so the TABLE %hi is the SECOND lui).  Check     |       |         |
        |   `--breakdown' before believing a row count that      |       |         |
        |   improves only on the lui lines.                      |       |         |
        | `gp = &D_80013611' then `t = *gp & 3', 2 positions     |  117  |    6    |
        | `t0 = gate; t = t0;' (plain copy), both orders         |  117  |  3 / 6  |
        | `t0 = gate; asm("":"=r"(t):"0"(t0));', parked order    |  118  |   13    |
        |   -- the asm's matching constraint did NOT tie: reload |       |         |
        |   emitted a real `move a0,v0'.  Same on the (B) body,  |       |         |
        |   119/12.  So this device cannot be used to lengthen   |       |         |
        |   a dependence chain at zero words here.               |       |         |
        | `v++; v--;' on `t'/`src'/`q' x 4 positions, parked     |  117/118 | 3,3,3,3 / 3,16,16,16 / 3,3,3,3 |

   A12. WHAT I WOULD TRY NEXT, IN ORDER.  (1) The permuter, from BOTH bodies
        and from the `one = 1' body at 117/8 -- that third one is a NEW BASIN
        with the two %hi registers CORRECT and only the table pointer and the
        constant exchanged, which is a different residue from either parked
        cell and no permuter has ever been imported from it.  (2) Nothing
        else by hand.  a304's door (ii) is THE SAME CELL as the park's
        "`D_b31f_80174704 + 0x20' re-spelled inside the `if'" at 119/19: a
        `%hi' pseudo can only be made to cross a block at flow time by a
        second reference that survives cse, cse runs BEFORE flow, and the
        only thing that survives it is a second LOAD placed after a call --
        which is the word we do not have.  A6, A7 and A8 close every free
        route I could construct, and A5 says the park is one zero-word
        birthing insn away and that no such insn exists in this compiler.

   ================================================================
   ==== a304, 2026-11-30.  READ THIS SECTION SECOND; IT REPLACES THE
   ==== h319 AND h334 SECTIONS BELOW WHEREVER THEY DISAGREE.
   ================================================================

   NAMES USED THROUGHOUT (sched1 insn roles, not insn numbers -- the numbers
   move with the statement order):

     LUIT = lui %hi(D_b31f_80174704)      LUIG = lui %hi(D_80013611)
     LWA  = lw  %lo(D_b31f_80174704)(..)  LBU  = lbu %lo(D_80013611)(..)
     LWS  = lw  0x8($a0)   (`src')        Q    = addiu $s3,$a0,0x20  (`q')
     ANDI = andi $v0,$v0,3 (`t')          LI   = addiu $v1,$zero,1
     BNE  = bne $v0,$v1

   1. RETRACTED, AND THIS IS THE WHOLE POINT OF THIS VISIT: "THE TARGET IS
      UNREACHABLE WITH THESE 16 INSNS IN ONE BASIC BLOCK" (h319) AND "THE
      SINGLE-BLOCK IMPOSSIBILITY, PROVED WITHOUT REFERENCE TO THESE 16 INSNS"
      (h334).  BOTH PROOFS REST ON THE SAME FALSE PREMISE: that because the
      118th word is a load-delay `nop', the ANDI must be the insn IMMEDIATELY
      AFTER the LBU in the emitted stream, hence picked immediately before it,
      hence one clock must produce no insn, hence `li $v1,1' must be unready
      at that clock, which no register relation can arrange.

      IT NEED NOT BE ADJACENT BEFORE `dbr'.  cc1psx emits NO load-delay nop
      itself -- that was checked on the parked body's own `-S' output, which
      has `lbu' followed directly by `lw $a0' and no nop -- the nop is
      inserted by maspsx on the FINAL assembly text.  And between the LBU and
      the ANDI, gcc's own output can carry Q, which `dbr' then LIFTS INTO THE
      BNE's DELAY SLOT, after which the LBU and the ANDI ARE adjacent and
      maspsx puts the nop between them.

      THIS IS NOT SPECULATION ABOUT dbr: the parked body's own output already
      has dbr lift Q over `lw $s2' into that slot (pre-dbr the order is
      ANDI / Q / LWS / BNE, emitted as ANDI / LWS / BNE / Q).  dbr skips
      `lw $s2' because mips.md's `define_delay' for a branch requires
      `hazard "none"' and a load's hazard is "delay"; it skips the ANDI and
      the LBU because the branch depends on them; Q is the first eligible
      insn scanning back.  So a 16-INSN SINGLE BASIC BLOCK WITH NO STALL AND
      NO SEVENTEENTH INSN produces all 17 words of the entry region.

   2. THE TARGET'S SINGLE-BLOCK SCHEDULE, DERIVED CYCLE BY CYCLE.  Required
      sched2 pick order (16 insns, total time 16, no stall):

        T-1  BNE     T-5  LBU            T-12 LI
        T-2  LWS     T-6..T-11 the six   T-13 LWA
        T-3  ANDI      saves, LUID desc  T-14 LUIG
        T-4  Q         (277..267)        T-15 LUIT
                                         T-16 subu $sp

      which emits, pre-dbr,
        subu / LUIT / LUIG / LWA / LI / 6 saves / LBU / Q / ANDI / LWS / BNE
      and after dbr + maspsx
        subu / LUIT / LUIG / LWA / LI / 6 saves / LBU / nop / ANDI / LWS /
        BNE / Q-in-the-slot
      = THE TARGET, WORD FOR WORD, positions 0..16.

      Every step is off the rules the dump prints: the saves are released one
      cycle after LWS (they are its LOG_LINKS), they beat LI because
      `potential_hazard' ranks a store (1) over a unit-less insn (0), the LBU
      beats a store at T-5 because a load ranks 2, and it is NOT queued at
      T-5 because T-4 scheduled Q, which is not a memory insn -- the gap rule
      (docs/matching-levers.md, "A LOAD IS QUEUED ONE CLOCK AFTER *ANY*
      MEMORY INSN") only bites when the previous cycle was memory, which is
      exactly what kills the parked body (it picks a save at T-5).

   3. THE SCHEDULE NEEDS EXACTLY TWO THINGS, AND THEY ARE MUTUALLY EXCLUSIVE.

      (B) sched2 must pick the ANDI at T-3 and Q at T-4, not the other way
          round.  Both are priority 2, both unit-less, so `schedule_select'
          takes `ready[0]' and `rank_for_schedule' decides on INSN_LUID,
          higher first.  So (B) == LUID(ANDI) > LUID(Q) at sched2 == SCHED1
          EMITTED Q BEFORE THE ANDI.

      (C) local-alloc must give LUIT's pseudo $v1 and LUIG's pseudo $v0, so
          that LI (which always takes the other of $v0/$v1, because $v0 is
          held by the gate byte from the LBU through the ANDI to the BNE)
          lands on $v1 and its REG_DEP_ANTI pins LWA to position 3.  If LUIG
          gets $v1 instead, the anti-dependence lands on the LBU and pins the
          LBU to the END of the pick order -- which is measurably what the
          (B) cells do: `src, q, t' has the LBU not even ready until T-12,
          right after LI is picked at T-11, straight off its sched2 dump.

   4. WHY THEY ARE EXCLUSIVE -- THE ARITHMETIC, AND IT IS local-alloc's, NOT
      sched1's.  h334's coupling ("$v1 goes to whichever %hi pseudo DIES
      LAST") is the right EFFECT with the wrong CAUSE, and the cause is what
      tells you which levers exist.

      Global-alloc never decides this: `.lreg' says every pseudo here is "in
      block 0", so it is `qty_compare_1' alone (local-alloc.c:1693-1715),
      with
          QTY_CMP_PRI = floor_log2(n_refs) * n_refs * qty_size
                        / (qty_death - qty_birth) * 10000
      `qty_size' is 1 for every single-word quantity on MIPS and cancels;
      births and deaths are 2*insn_number IN SCHED1'S OUTPUT ORDER
      (local-alloc.c:2038, :2126); and on a tie `qty_compare_1' returns
      `q1 - q2', so the LOWER QUANTITY NUMBER wins, and quantity numbers are
      assigned in the forward birth order of that same sched1 output.

      Both %hi pseudos have n_refs = 2 -- set once, used once -- confirmed in
      `.lreg' and in `.flow' for both cells.  So only the DENOMINATOR can
      separate them, and the denominator is twice the distance in sched1's
      output from a lui to its own load:

        len(LUIT) = 2 * (idx(LWA) - idx(LUIT))
        len(LUIG) = 2 * (idx(LBU) - idx(LUIG))

      PARKED BODY (`src, t, q'), sched1 emits
        LUIT LUIG LBU LWA ANDI Q LI LWS BNE
        len(LUIT) = 6 -> 3333,  len(LUIG) = 2 -> 10000
        LUIG is allocated first and takes $v0.  (C) HOLDS.
        But sched1 emitted the ANDI BEFORE Q, so LUID(ANDI) < LUID(Q) and
        sched2 picks Q at T-3.  (B) FAILS.  117 words / 3 rows.

      (B) BODY (`src, q, t'), sched1 emits
        LUIT LUIG LWA LBU Q ANDI LI LWS BNE
        len(LUIT) = 4 -> 5000,  len(LUIG) = 4 -> 5000.  AN EXACT TIE.
        `qty_compare_1' breaks it on the quantity number; LUIT is born first,
        so LUIT takes $v0 and LUIG takes $v1.  (C) FAILS.  117 words / 6 rows,
        and the three R rows are exactly the two luis and `lw $a0' with the
        two %hi registers exchanged.

      AND THE TIE IS FORCED, not a coincidence of this spelling.  (B) is
      equivalent to "sched1 picks the ANDI before Q", which releases the LBU
      (at clock(ANDI)+2) before LWA (at clock(max(LWS,Q))+2), so sched1 picks
      the LBU before LWA and therefore EMITS LWA before the LBU; the two luis
      are released one cycle after their own loads and are the last two
      picked, in LUID order, so sched1's output is forced to the four
      CONSECUTIVE insns LUIT LUIG LWA LBU and both distances are 2.
      For the tie to break in LUIG's favour you need
          idx(LWA) - idx(LUIT) > idx(LBU) - idx(LUIG)
      which with idx(LUIT) < idx(LUIG) (itself required: position 1 must be
      the TABLE lui, so LUID(LUIG) > LUID(LUIT)) and idx(LWA) < idx(LBU)
      (that is (B)) forces idx(LUIG) - idx(LUIT) >= 2 -- AT LEAST ONE INSN
      STRICTLY BETWEEN THE TWO LUIS IN SCHED1'S OUTPUT.  There is none to put
      there: an insn emitted between them must be PICKED between them, i.e.
      become ready only after LUIG is picked, i.e. be consumed by LUIG or by
      LWA's own producer, and no insn in the block is.  LI goes to index 0 or
      6 depending on whether it is birthing, never to index 1 (both derived
      and both measured, see the table).

   5. CONFIRMED BY A COMPILED WITNESS, which is why 1-4 are not just a story.
      Give LUIG's pseudo more references and NOTHING ELSE about the required
      shape has to be argued.  With the gate read through a base symbol that
      is accessed twice, gcc materialises the gate address (`lui'/`addiu',
      which `combine_regs' TIES into one quantity, so n_refs becomes 4) and
      the compiler produces

        subu $sp / lui $v1,%hi(TABLE) / lui $v0,%hi(GATE) / lw $v1,%lo(TABLE)
        / addiu $v0,$v0,%lo(GATE) / the six saves / lbu / lbu / NOP / andi ...

      -- the table %hi on $v1, the gate %hi on $v0, THE GATE LOAD AFTER ALL
      SIX SAVES, and maspsx's LOAD-DELAY NOP between it and the `andi'.  That
      is the target's entry region exactly, and the only reason the cell is
      not the function is the extra words it took to buy the references.  So
      the single-block schedule in 2 is reachable; (C) is the only thing
      missing; and (C) is a reference count.

   6. WHAT WOULD CLOSE THE PARK, STATED AS A NUMBER.  On the (B) body,
      n_refs(LUIG) = 3 gives 1*3/4 = 7500 > 5000 and n_refs(LUIG) = 4 gives
      2*4/4 = 20000; either clears the tie and, by 5, lands the function.
      Equivalently, two more references anywhere in a quantity that LUIG's
      pseudo belongs to.

      WHY NEITHER IS AVAILABLE FOR FREE, so the next agent does not re-walk
      it:
        * the %hi pseudo is a compiler temp with exactly one set and one use,
          so no cancelled pair, no width and no partition can reach it --
          refsweep, widthsweep, partsweep and stmtsweep were all re-run on
          BOTH bodies and all four come back empty (table below);
        * `combine_regs' cannot tie it to anything, because its only consumer
          is a LOAD whose address is a MEM operand, not a REG operand -- the
          same reading as docs/matching-levers.md, "TWO MORE REFERENCES ON A
          TIED CHAIN", which says in so many words that nothing ties to a
          pointer the `lbu' consumes.  (What IS tied here is the gate byte to
          `t': the ANDI's operand 1 is a REG that dies in it, so V and V2 are
          one 4-ref quantity.  That reproduces the whole observed allocation
          of both cells to the register, which is how the model above was
          validated -- without it the arithmetic mispredicts LI and `t'.)
        * `reg_n_refs' is loop-weighted (flow.c:2122), so a `do { } while (0)'
          around the gate statement WOULD double it -- but every placement
          costs the block: loop.c hoists the table load into the preheader and
          the prologue stops being first.  Four placements measured, 16, 9, 12
          and 9 rows (table).
        * a zero-word `asm' adds an insn to the block but cannot be made to
          land between the two luis (4 above), and 27 asm cells were measured
          (table).

      THE DOORS LEFT, both unmeasured: (i) an insn that exists at sched1 and
      local-alloc but is DELETED before sched2 -- a register copy that
      `combine' refuses to propagate (two sets on the copy's source) and that
      reload then deletes as a no-op once combine_regs gives both pseudos one
      register; such an insn is free in words and WOULD change local-alloc's
      insn numbering, which is the one thing 4 says is needed.  (ii) making
      LUIT's pseudo cross a basic block AT FLOW TIME with a reference combine
      later deletes, so that local-alloc never prices it at all and LUIG is
      the only lui quantity (docs/matching-levers.md, "WHICH OF TWO LOCALS
      WINS $s0 IS DECIDED BY WHETHER ONE OF THEM IS *LOCAL* AT ALL").  Four
      naive versions of (ii) were measured and all re-load the global, 119 to
      122 words.

   7. THE PERMUTER SHOULD BE RUN FROM THE `src, q, t' BODY AS WELL AS FROM
      THIS ONE.  They are different basins: this body is 3 position rows with
      the registers right, that one is 6 rows -- 3 register rows plus the same
      position pair -- with the SCHEDULE right.  Its only fault is one
      allocation decision, and its object diff is worse, so a permuter
      imported from this body will never visit it.  The one-line difference is
      moving `t = D_80013611 & 3;' to AFTER `q = D_b31f_80174704 + 0x20;'.

   ================================================================
   ==== STILL TRUE AND STILL KEPT (h362, h319, h334)
   ================================================================

   1. THE FOUR ZERO STORES ARE NOT ASCENDING.  The target's order is
      0x50, 0x4C, 0x54, 0x60 -- the first PAIR is transposed.  Worth 2 rows
      from the parked body.  THIS RETRACTS the ascending half of the old
      fact 3: it was carried from func_b31f_8016EB14 and was never measured
      HERE.  The `w' pointer local before func_8004491C is untouched and
      still kept.

   2. THE GATE MASK GOES IN AN `s32 t' BETWEEN `src' AND `q'.  Position is
      the whole lever and the curve is not monotone:

      | where `t = D_80013611 & 3;' sits          | words | aligned |
      |-------------------------------------------|-------|---------|
      | inline in the `if' (the old parked form)  |  117  |    6    |
      | in `t', BEFORE `src' and `q'              |  117  |    5    |
      | in `t', BETWEEN `src' and `q'  -- KEPT    |  117  |  **3**  |
      | in `t', AFTER `q'                         |  117  |    6    |

      (all four with change 1 already in place).  Re-confirmed by a304 on a
      fresh splice and a fresh standalone.  Section 4 above now EXPLAINS this
      table: the three cells at 5 and 6 are the ones where local-alloc
      exchanges the two %hi registers or where sched1's LUID order loses (B).

   3. THE GATE MUST BE THE `(high)'/`(lo_sum)' SYMBOL FORM, NOT A CONSTANT
      BASE.  `g = (u8 *)0x80010000; t = g[0x3611] & 3;' emits BYTE-IDENTICAL
      words at this site, but with a constant base gcc folds the address into
      ONE rtl insn, which gas expands to an inseparable `lui'/`lbu' PAIR.
      The target's `lui' and `lbu' are NINE WORDS APART, so the target must be
      the symbol form.  Keep `extern u8 D_80013611'.

   4. THE PROTOTYPE WARNING IS DISCHARGED, NOT IGNORED.  parksplice warns
      that one call site above the body reaches this function through an
      implicit declaration and that the splice adds a real prototype.  The
      unit gate ran ovlverify over all defined bodies of the spliced copy and
      the same ones in committed csrc/: 0 differing everywhere outside this
      body and an EMPTY changed-row set.  Re-run by h319 2026-11-27, same
      result.

   5. ALIASING CANNOT MAKE THE SAVES ABSENT.  `memrefs_conflict_p' reduces a
      LO_SUM to its SYMBOL_REF and the `x == stack_pointer_rtx' arm returns 0
      because `CONSTANT_P (y)', so a symbol-addressed MEM never conflicts with
      an `$sp'-relative store.  `true_dependence's two MEM_IN_STRUCT_P escapes
      both require `GET_MODE (x) != QImode', dead for a byte load.  And
      `*(volatile u8 *)&D_80013611' changes nothing, because `true_dependence'
      needs MEM_VOLATILE_P on BOTH references: 117 / 3, byte-identical, and an
      identical sched2 dump.  (NOTE: section 2 above means the saves do NOT
      need to be absent.  This section is kept only so the aliasing family is
      not re-measured.)

   6. `s32 unused[2]' IS LOAD-BEARING to within one element in each
      direction: [1] and [3] are 19 and 21 rows.  Do not touch it.

   7. RETRACTED (h319, and still retracted): "a zero-word barrier between the
      load and its mask DOES buy the `nop' -- both reach 118 WORDS, which
      confirms the missing word is the load-delay nop."  IT CONFIRMS NOTHING.
      That cell's 118th word is the BRANCH's delay-slot `nop': the barrier
      reorders block 0 so Q is no longer the insn before the BNE, gcc drops
      its `.set noreorder' block and the assembler fills the branch slot.
      The target's own BNE slot IS filled, with `addiu $s3, $a0, 0x20' at
      8016ED24, which is how to tell the two 118s apart.  Every "118 words"
      row in the tables below is this shape unless it says otherwise.

   8. ALSO RETRACTED (h319/h334): requirements (a) a surviving CODE_LABEL
      between the gate load and its mask, and (b) the comparison's `1'
      materialised before that label.  Section 1 removes the need for both.
      The reading behind (b) is still correct as a fact about gcc -- the `1'
      is force_reg'd by the MIPS `cmpsi' expander when the BRANCH is
      generated, so insn LI is created strictly after the mask and no pass
      between RTL generation and sched2 moves an insn across a block boundary
      -- it is just no longer load-bearing.  The loop.c `move_movables' door
      h334 left open is also no longer needed.

   ================================================================
   ==== MEASURED AND REJECTED
   ================================================================

   h362's 27 cells and h319's four, all re-confirmed against this baseline
   where re-measured (aligndiff, standalone onefunc copy, baseline
   re-confirmed first):

   | spelling                                               | words | aligned |
   |--------------------------------------------------------|-------|---------|
   | the body below                                         |  117  |    3    |
   | gate byte through `g = (u8 *)0x80010000'                |  117  |    3    |
   |   -- WRONG SHAPE, see kept-fact 3; do not use           |       |         |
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
   | `t = *(volatile u8 *)&D_80013611 & 3;'                    |  117  |    3    |
   | `q' before `src'                                         |  117  |    5    |
   | the two tests nested instead of `&&'                      |  117  |    5    |
   | `__asm__ __volatile__("nop")' between load and mask       |  119  |   14    |
   | `__asm__("nop")' between load and mask                    |  119  |   14    |
   | `__asm__ __volatile__("nop" ::: "memory")' between them   |  120  |   15    |
   | `__asm__ __volatile__("")' between load and mask          |  118  |   15    |
   | `do { } while (0)' between load and mask                   |  118  |   15    |
   | `__asm__ __volatile__("" :: "r"(1))' between them          |  119  |   14    |
   | `__asm__ __volatile__("nop")' before the `if'              |  119  |   16    |

   h334's six statement orders, re-measured by a304 and reproducing exactly.
   The `why' column is now section 4's arithmetic rather than h334's sched1
   story, and it is the same verdict:

   | order of the three head statements        | words | aligned | why |
   |-------------------------------------------|-------|---------|-----|
   | src, t, q   -- the body below             |  117  |    3    | (C) ok, (B) fails |
   | t, src, q                                 |  117  |    5    | (C) ok, (B) fails |
   | t, q, src                                 |  117  |    5    | (C) ok, (B) fails |
   | src, q, t                                 |  117  |    6    | (B) ok, (C) FAILS |
   | q, t, src                                 |  117  |    6    | (B) ok, (C) FAILS |
   | q, src, t                                 |  117  |    6    | (C) FAILS |

   NEW CELLS, a304 2026-11-30.  All on the `src, q, t' (B) body unless the
   row says otherwise, all aligndiff on a standalone onefunc copy with the
   baseline re-confirmed at 117/3 and 117/6 as canaries before and after.
   EVERY ONE OF THEM LEAVES THE REGISTER EXCHANGE IN PLACE -- that is the
   point of the table, not the row counts:

   | spelling                                                 | words | aligned |
   |----------------------------------------------------------|-------|---------|
   | `src, q, t' (the (B) body)                                |  117  |    6    |
   |   + `t = *(volatile u8 *)&D_80013611 & 3;'                |  117  |    6    |
   |   + `u8 *gp = &D_80013611; t = *gp & 3;'                   |  117  |    6    |
   |   + `t = ((u8 *)&D_80013611)[0] & 3;'                      |  117  |    6    |
   |   + `s32 t' unmasked, mask in the `if'                     |  117  |    6    |
   |   + `u8 t' unmasked, mask in the `if'                      |  117  |    6    |
   |   + gate inlined in the `if', no `t' local                 |  117  |    6    |
   |   + `t = D_80013611; t &= 3;'                              |  117  |    8    |
   |   + `u8 *p = D_b31f_80174704;' local for both reads        |  117  |    6    |
   |   + that, plus `p++; p--;' after the two reads             |  117  |    6    |
   |   + that, plus `p++; p--;' before the two reads            |  117  |   11    |
   |   + `unused' declared first                                |  117  |    6    |
   |   + `t' declared first among the locals                    |  117  |    6    |
   |   + `!(rand() & 1)' for `(rand() & 1) == 0'                |  117  |    6    |
   |   + `1 == t' for `t == 1'                                  |  117  |    6    |
   |   + `t++; t--;' after `t = ...'                            |  117  |    3    |
   | PARKED body + `q++; q--;' after `q = ...'                  |  117  |    3    |
   | do-while(0) round the gate stmt AND the whole `if'          |  118  |   16    |
   | do-while(0) round all three stmts AND the whole `if'        |  117  |    9    |
   | do-while(0) round the `if' only                             |  117  |   12    |
   | do-while(0) round the gate stmt only                        |  119  |    9    |
   | `__asm__ __volatile__("")' before `src' (parked order)      |  117  |    8    |
   | ... between `src' and `t'                                   |  118  |   15    |
   | ... between `t' and `q'                                     |  118  |   14    |
   | ... after `q', before the `if'                              |  118  |   15    |
   | `__asm__ __volatile__("")' before `src' ((B) order)         |  117  |    9    |
   | ... at the other four positions ((B) order)                 |  118  | 15,15,17,13 |
   | plain `__asm__("")' at every one of those nine positions    | same as volatile |
   | `__asm__("" : "=r"(q) : "0"(q));' (zero words) x 4 posns    |  117/118 | 3,3,3,18 |
   | same device on `t', parked order, x 4 positions             |  117  | 3,3,8,8 |
   | same device on `src', parked order, x 4 positions           |  117  | 3,11,11,11 |
   | same device on `q'/`t'/`src', (B) order, x 5 positions each  |  117/118 | 6..18 |
   | `D_b31f_80174704 + 0x20' re-spelled inside the `if'          |  119  |   19    |
   | that, parked order                                          |  119  |   19    |
   | `q + 0x2A' re-spelled as the global inside the `if'          |  121  |   36    |
   | `src' re-spelled as the global inside the `if'               |  122  |   33    |

   ALL FIVE SWEEPS RE-RUN ON BOTH BODIES, a304 2026-11-30, nothing better
   than the baseline:

   | sweep       | on the parked body        | on the `src, q, t' body    |
   |-------------|---------------------------|----------------------------|
   | devsweep    | 118 words / 8 rows (wrong 118) | 118 / 11 (wrong 118) |
   | refsweep    | 118 words / 9 rows (wrong 118) | 118 / 11 (wrong 118) |
   | widthsweep  | no width change helps     | no width change helps      |
   | stmtsweep   | no safe move helps        | moves `q' back, 117 / 3    |
   | partsweep   | no partition helps        | no partition helps         |

   (stmtsweep's find on the (B) body is just the parked body again, which is a
   useful consistency check on both: the two bodies really are one statement
   apart and the sweep walks between them.)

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
