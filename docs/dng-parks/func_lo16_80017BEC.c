/* func_lo16_80017BEC -- ovl_dng_lo16, 180 target words.
   PARKED by agent h181, batch 35, 2026-11-25 at 180 words / 51.
   SWEPT AGAIN by agent h331, batch 35, 2026-11-27.  STILL 180 / 51 -- no
   spelling found that improves it -- but the residue is now partitioned into
   FIVE faults instead of "one position fault plus fifty names", two of
   h181's claims are RETRACTED with their proofs left standing, and ten more
   spellings are priced.  The park reproduces exactly: a fresh `parksplice'
   of the committed body measures 180 words / 51 aligned differences.
   The word count has been exact since the first structural fix, so read the
   figures below as a register-allocation residue, not a shape problem.

   WHAT IT IS: the auto-walk that drags the party marker from the spot
   func_lo16_80017F88 picks to a reachable neighbour, step by step, until
   func_lo16_80017EBC's open-cell count runs out.  It is NOT a twin of
   anything; its callees are all in this unit.

   THE FOUR-ARGUMENT CALL IS REAL AND IT MATTERS.  At 0x80017E24 the listing
   is `jal func_lo16_8001816C' with `addiu $a3, $zero, 0x1' computed
   immediately before it and dead after.  func_lo16_8001816C is LANDED in this
   unit at 102/102 with THREE parameters and does not read $a3.  So the
   original declaration had four and the definition ignores the fourth; the
   project fix is the unit-local alias

       s32 func_lo16_8001816C_4(s16, s16 *, s16 *, s16)
           __asm__("func_lo16_8001816C");

   which leaves the landed definition alone.  Do not add a fourth parameter to
   the definition.  The sibling func_lo16_80017F88 (parked, 121 words) is the
   same routine WITH the fourth parameter live, which is why the pair exists.

   RETRACTION 1 -- THERE ARE TWO INSTRUCTION-POSITION FAULTS, NOT ONE.
   h181's header said "every instruction, immediate and displacement matches
   except ONE instruction position".  The second is `cnt--': the candidate
   emits `addiu $a0, $s6, -0x1' / `addu $s6, $a0, $zero' at words 102-103,
   immediately after the `D_8006CCE8[best]' load, where the target has them
   at words 118-119, between `addu $v0, $v0, $s7' (the finished cell address)
   and `lhu $v1, 0x4($v0)'.  Both bodies emit the same two insns; only the
   position differs, and it accounts for four of the eight insertion and
   deletion rows in that block.
   ITS SOURCE POSITION IS NOT MEASURABLE.  Five slots swept in the
   `best >= 0' arm:
       cnt-- first, before `ox = ...'                            53
       between the ox and oy updates                             64
       between the oy update and the c2 address                  51
       after the c2 address, before the `|=' (AS PARKED)         51
       after the `|=', in both arms                              51
   A FLAT tail means the emitted position is the scheduler's choice and no
   source position reaches it.  Record it as NOT MEASURABLE, not as free.

   RETRACTION 2 -- THE DELAY SLOT IS A REGISTER FAULT, NOT A sched1 LUID TIE.
   The fault as h181 recorded it:

       -        94 80017D64      sll $v0, $v0, 1       in the bltz delay slot
       +   96                    sll a0,v0,0x1         two insns later

   and the diagnosis was "at sched1 both are one insn (`la' is still
   unexpanded), so the priorities TIE and rank_for_schedule breaks the tie on
   LUID; the target wants the shift to have the later LUID".  The proof that
   this is the wrong door is in those two rows themselves -- read the
   DESTINATIONS, not the positions:

       target     94  sll $v0, $v0, 1        IN PLACE, dest == source
       candidate  96  sll $a0, $v0, 1        a DIFFERENT destination

   reorg fills the `bltz' slot with the FIRST INSN OF THE FALL-THROUGH BLOCK,
   so the slot follows from which insn comes first, and that follows from
   which register `best * 2' gets.  In the target it takes $v0 -- the register
   the sign-extended `best' has just vacated -- and is therefore the block's
   leading insn.  In the candidate the two `la' temps are allocated first and
   take $v1 and $v0, `best * 2' is pushed out to $a0, and the `lui' leads the
   block and lands in the slot.  So NO reordering of the two table statements
   can move it, and all six reorderings below failing is that prediction
   rather than a mystery.
   FROM `-da' ON A `onefunc' PROBE, `.greg' prints
       ;; 16 regs to allocate: 100 83 172 99 89 90 98 194 197 96 95 97 91 ...
   with dispositions `100 in 3' ($v1), `83 in 4' ($a0) and `172 in 2' ($v0),
   BOTH 100 and 83 conflicting with hard register 2, and 172 carrying
   `preferences: 2 4'.  100 and 83 are allocated ahead of 172 and are the
   pair that has to move.
   COUNT THE BLOCK'S QUANTITIES -- the cheap form of the same fact.  The
   target holds EIGHT distinct caller-saved values across the best-step block
   ($v0 $v1 $a0 $a1 $a2 $a3 $t0 $t1); the candidate holds SEVEN.  THE
   CANDIDATE IS ONE QUANTITY SHORT, which is why its `la' temp reaches $v1
   instead of $t1.  h181's reading -- "registers 2..8 are all taken and the
   `la' temp lands in $t1" -- was right; what it got wrong is that this is the
   CAUSE of the delay slot, not a consequence of it.
   TWO ATTEMPTS TO LOWER THE `la' TEMPS' PRIORITY BY LENGTHENING THEIR LIVE
   RANGES, both WORSE, and both break a row the parked body gets right:
       two NEW `s16 *' locals assigned at the top of the arm        57
       reusing the existing `be' and `bd' locals for the two bases  52
   In both the `bltz' comes out reading $v1 / $a1 where the target and the
   parked body both read $v0.

   h181's SIX SOURCE REORDERINGS OF THE TWO TABLE STATEMENTS, kept because
   they are the evidence for RETRACTION 2:
       ox then oy, both `(u16)' casts (as below)                 51
       oy then ox                                                79
       table read as the FIRST operand of the `+'                77
       `ox += ...' instead of `ox = ox + ...'                    70 variant
       `&D_8006CCD8[best]' into a pointer local first            83
       `*(s16 *)((u8 *)D_8006CCD8 + best * 2)'                   87

   THE 51 ROWS, GROUPED BY ADDRESS.  Work the groups separately and
   re-measure after each.

   G1 -- 2 rows, words 24 and 145.  `sll $v0, $s4, 16' in the target against
      `sll $v0, $v0, 0x10' in the candidate: the target sign-extends `h' from
      the COPY ($s4, set by `addu $s4, $v0, $zero' one word earlier), the
      candidate from the raw call result still sitting in $v0.  Both bodies
      emit the copy.  MEASURED FREE: dropping the `(s16)' cast on the
      `func_lo16_80017F88' result reads 180 / 51 with byte-identical rows, so
      the cast is not the lever.
   G2 -- 13 rows, words 31-37 and 150-156 (the c1 and c3 cell addresses).
      A THREE-QUANTITY PERMUTATION with the insn order ALREADY IDENTICAL:
          target     oy $v0   g->unk_14 $v1   ox $a0
          as parked  oy $v0   ox $v1          g->unk_14 $a0
      Writing the shift term first -- `((oy << g->unk_14) + ox) * 6 + cb' --
      gives
          shift-first oy $v1  g->unk_14 $v0   ox $a0
      which is 180 / 51 at both sites AND IS NOT THE SAME 51 ROWS: the two
      `lh $a0, 0x10($sp)' rows (ox) DISAPPEAR and two `lh $v0, 0x12($sp)'
      rows (oy) appear in their place.  Priced at c1 alone 51, at c3 alone
      51, at both 51, and at the INNER-LOOP site 55 (worse -- do not take it
      there).  So the operand order permutes these three quantities but the
      target's permutation is reachable from NEITHER order, which is
      local-alloc.c's hand-rolled three-quantity comparison: only three of
      six orders exist.  The missing ingredient is a FOURTH QUANTITY in that
      block, not a better operand order -- the same shortfall as RETRACTION 2.
   G3 -- 6 rows, words 49-54.  The two `la' temps that build `bd'/`be' for
      the inner loop go to $v0 where the target has $t1.  ONE cause, six
      rows, the same shortfall again.
   G4 -- 11 rows, words 65-75.  A three-way rotation in the inner-loop cell
      address: target $a1 = ox + *p1, $v1 = *p2, $a0 = g->unk_14; candidate
      $v1, $a0, $a1 for the same three.  Insn order identical.
   G5 -- 19 rows, words 94-126, including all eight insertion and deletion
      rows.  The delay slot (RETRACTION 2) plus `cnt--'s position
      (RETRACTION 1) plus the local rotation they drag with them.

   G1 IS INDEPENDENT AND FREE.  G2, G3, G4 and G5 ARE FOUR INSTANCES OF ONE
   SHORTFALL -- a block that needs one more live caller-saved quantity than
   this source produces.  So look for a MISSING LOCAL or a MISSING STATEMENT,
   not for a device: declaration order and reference priority both decide
   WHICH register, and every group here is short of a register to distribute
   rather than mis-ranked.  The brief's corollary bounds the search: saves
   minus parameters bounds the long-lived locals, and this frame saves TEN
   callee-saved registers plus $fp.

   FACTS MEASURED AND LOAD-BEARING, with the cost of the alternative:

   1. THE THREE SINGLE-USE CELL POINTERS MUST BE THREE SEPARATE LOCALS
      (`c1', `c2', `c3'), with `c' kept only for the inner loop.  As ONE
      function-scope `c' the pointer becomes a GLOBAL allocno -- 24 refs
      across 25 insns, priority 3.84, allocated second -- and takes $a3 for
      the whole body where the target uses a different caller-saved register
      in each block: 180 words / 70 differing.  Measured splits:
          all three separate, `c' for the inner loop only          51
          the two tail sites separate, site 1 on `c'               58
          the two tail sites sharing one extra local               70
          site 1 separate only                                     66
          site 1 separate plus the tails sharing                   63
      Inlining the three sites as `((UnkDungeonCell *)...)->unk_04 |= 0x100'
      measures the same 51, so the three locals are a readability choice and
      not a measured fact; the SPLIT is the fact.
   2. TWO `do { } while (0)' REFERENCE BUMPS ON `h', AND THEY ARE WORTH
      NOTHING APART.  `h' and `best' are both 2-byte allocnos competing for
      $s4: as written, `h' is 8 refs over 85 insns (3 * 8 / 85 = 0.282) and
      `best' 7 over 42 (2 * 7 / 42 = 0.333), so `best' is allocated first and
      takes $s4 where the target has `h'.  Wrapping BOTH `h ='  calls in the
      loop takes `h' to 10 refs (3 * 10 / 85 = 0.353) and the allocation order
      in the .greg dump flips from `... 194 92 93 94 ...' to
      `... 194 93 92 94 ...'.  Measured: both wrappers 51, either one alone
      58, neither 58.  Nine refs is not enough -- 3 * 9 / 85 = 0.318 -- which
      is why one wrapper is free.  This is the brief's "worse or neutral
      alone, necessary in combination" exactly.  Probably macro residue: both
      sites are a height probe.
   3. THE SHARED `return 0' BLOCK IS REACHED BY `goto' FROM INSIDE THE LOOP,
      and the label sits INSIDE the gate's then-arm.  The target's layout is
      `bnez $v0, body' / `nop' / L17C60: `j epilogue' / `v0 = 0' / `body:',
      so the block is between the gate and the body and L17C60 is a BACKWARD
      branch target.  Written as three ordinary `return 0' statements
      jump_optimize cross-jumps them all onto the LAST one and then inverts
      the gate: the block moves to the end, the `return 1' block needs a `j'
      of its own, and it is 77 differing.  A `break' out of the `for (;;)'
      with a trailing `return 0' is the same 77 shape.  BOTH the
      `found == 0' exit AND the else-arm's `h >= 0x200' exit must be
      `goto fail' -- with only one of them converted it is still 84 -- because
      a second `move v0,0' / `j' block anywhere gives cross_jump something to
      merge.  `fail:' placed after the gate instead of inside it measures the
      same 51.
   4. `i' and `found' are `s32'; `h', `cnt', `best' and `ox'/`oy' are `s16';
      `sr' is `u16'.  As `s16 i' the latch needs a sign extension and a copy
      (`addiu $v0,$s0,-1' / `move $s0,$v0' / `sll') where the target has a
      bare `addiu $s0,$s0,-1' / `bgez $s0'; as `s16 found' the `beqz $s3'
      needs its own `sll'.  `u16 sr' is what gives `sh $v1, 0x18($sp)' of the
      RAW parameter and `lhu $t1, 0x18($sp)' + a sign extension at the use --
      it is spilled in both target and candidate.
   5. THE CELL BASE IS AN `s32' `cb', not a `UnkDungeonCell *', and the
      subscript is `(ox + (oy << g->unk_14)) * 6 + cb' -- INDEX FIRST.  Same
      rule as func_lo16_80017F88's park fact 1 and func_lo16_80019A84.
   6. `g' IS A FUNCTION-SCOPE LOCAL here (nine refs across 282 insns, $fp in
      both), which INVERTS func_lo16_80017F88's park fact 2 in the same unit.
      The frame is the discriminator: this body saves TEN callee-saved
      registers plus $fp and has one to spare.
   7. The inner loop walks the two step tables with DECREMENTING POINTERS
      initialised in TWO steps -- `bd = D_8006CCE8; p2 = bd + 7;' -- which is
      the brief's two-pointer-locals rule.  `p2 = &D_8006CCE8[7]' folds the
      +0xE into the R_MIPS_LO16 addend and loses the target's third insn.
      The two bases must be TWO locals, not one reused: merged into one
      pseudo it is 80 differing.

   h331 ADDS TO FACT 5: the `(ox + ...)' operand order is also what ties the
   `* 6' chain's first `addu' to ox's register, which is what the target does.
   Read G2 before changing it.

   WHAT h331's SWEEP HELD CONSTANT -- this is the part that is still untried.
   Every cell kept: the three separate `c1'/`c2'/`c3' locals with `c' for the
   inner loop (fact 1); both `do { } while (0)' wrappers on `h' (fact 2); the
   `goto fail' shape (fact 3); every declared width (fact 4); `s32 cb' with
   the index first (fact 5); `g' function-scope (fact 6); and the two-step
   table-pointer init (fact 7).  It varied ONLY the `cnt--' position, the
   cell-address operand order, the symbol-into-a-local spelling and the
   `(s16)' cast on the call result.  So the sweep said NOTHING about where the
   missing quantity comes from, and that is the whole remaining question.
   THREE DIRECTIONS NOBODY HAS PRICED:
     - a statement this body is MISSING, which is what an eight-quantity
       block against a seven-quantity one usually means;
     - `ox' and `oy' are STACK-RESIDENT because their addresses are passed to
       func_lo16_80017F88 and func_lo16_8001816C.  A separate pair of locals
       copied out of them after each call would add exactly the one or two
       quantities these blocks are short of, and the target does reload them
       with `lhu $a2, 0x10($sp)' / `lhu $a1, 0x12($sp)' and store them back
       with `sh' at words 122-123 -- so the reload pattern is readable and
       the copies are the obvious candidate;
     - the inner loop's `found++' and `best = i' feed the same block as the
       step-table reads.

   NEXT AGENT: do NOT start at the delay slot, and do not reach for a
   reference bump.  Find the eighth quantity.

   DECLARATIONS
   extern u32 D_8008333C[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   typedef struct UnkDungeonCell
   {
       u16 unk_00;
       u16 unk_02;
       u16 unk_04;
   } UnkDungeonCell;
   typedef struct UnkDngLo16Grid
   {
       UnkDungeonCell *unk_00;
       u8 pad_04[0x10];
       s16 unk_14;
       s16 unk_16;
       s16 unk_18;
       s16 unk_1A;
       s16 unk_1C;
       s16 unk_1E;
   } UnkDngLo16Grid;
   s32 func_lo16_80017F88(s16, s16 *, s16 *, s16);
   s32 func_lo16_8001816C_4(s16, s16 *, s16 *, s16) __asm__("func_lo16_8001816C");
   s16 func_lo16_80017EBC(s16);
   s32 func_lo16_80018304(s16, s16, s16, s16);
   s32 func_800BCB04(s32, s32, s16);
   END DECLARATIONS */

s16 func_lo16_80017BEC(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    UnkDungeonCell *c3;
    s16 *bd;
    s16 *be;
    s16 *p1;
    s16 *p2;
    s32 cb;
    s16 ox;
    s16 oy;
    u16 sr;
    s16 best;
    s16 h;
    s16 cnt;
    s32 found;
    s32 i;
    u16 v;

    cb = (s32)D_8008333C[0];
    g = (UnkDngLo16Grid *)D_8008333C;
    sr = r;
    h = (s16)func_lo16_80017F88(r, &ox, &oy, 0);
    if (h >= 0x200)
    {
    fail:
        return 0;
    }
    {
        c1 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
        c1->unk_04 |= 0x100;
        cnt = func_lo16_80017EBC(r);
        for (;;)
        {
            best = -1;
            found = 0;
            i = 7;
            bd = D_8006CCE8;
            p2 = bd + 7;
            be = D_8006CCD8;
            p1 = be + 7;
            for (; i >= 0; i--)
            {
                if ((s16)func_lo16_80018304(ox, oy, h, i) != 0)
                {
                    c = (UnkDungeonCell *)(((ox + *p1) + ((oy + *p2) << g->unk_14)) * 6 + cb);
                    v = c->unk_04;
                    if ((v & 0x100) == 0)
                    {
                        c->unk_04 = v | 0x200;
                        best = i;
                    }
                    found++;
                }
                p2--;
                p1--;
            }
            if (found == 0)
            {
                goto fail;
            }
            if (best >= 0)
            {
                ox = (u16)ox + (u16)D_8006CCD8[best];
                oy = (u16)oy + (u16)D_8006CCE8[best];
                c2 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
                cnt--;
                c2->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
                do
                {
                    h = (s16)func_800BCB04((ox * 64 + 0x20) & 0xFFE0,
                                           (oy * 64 + 0x20) & 0xFFE0, -0x400);
                } while (0);
            }
            else
            {
                do
                {
                    h = (s16)func_lo16_8001816C_4((s16)sr, &ox, &oy, 1);
                } while (0);
                if (h >= 0x200)
                {
                    goto fail;
                }
                c3 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
                cnt--;
                c3->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
            }
        }
    }
}
