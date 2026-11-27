/* PARK: func_b31f_8016ECE4 (ovl_dng_b31f) -- 117 words against a 118-word
   target / 3 ALIGNED DIFFERENCES.  Agent h173 (8 rows), agent h362 batch 35
   (3 rows).  One-member family.  OWNS NO JUMP TABLE.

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

   THE RESIDUE IS ONE SCHEDULING DECISION AND IT IS THE MISSING WORD.  Rows
   0..2 and 4..117 all match.  The target reads the gate byte at stream
   position 11, after all six prologue saves, with a `nop' in its load-delay
   slot at 12; the candidate reads it at position 3 where the saves then fill
   that slot, so the `nop' never appears and the body is one word short.
   The three rows are the candidate's `lbu' at 3, and the target's `lbu' and
   `nop' at 11 and 12.  Every register and every lui now matches.

   ==== WHAT h362 MOVED, 2026-11-26: 8 ROWS -> 3, TWO CHANGES, BOTH BANKED

   1. THE FOUR ZERO STORES ARE NOT ASCENDING.  The target's order is
      0x50, 0x4C, 0x54, 0x60 -- the first PAIR is transposed.  Worth 2 rows
      from the parked body, measured on the standalone onefunc copy and
      re-measured in the unit.  THIS RETRACTS the ascending half of the old
      fact 3: it was carried from func_b31f_8016EB14 and was never measured
      HERE.  The proof standing behind the rest of fact 3 (the `w' pointer
      local before func_8004491C) is untouched and still kept.

   2. THE GATE MASK GOES IN AN `s32 t' BETWEEN `src' AND `q'.  Position is
      the whole lever and the curve is not monotone:

      | where `t = D_80013611 & 3;' sits          | words | aligned |
      |-------------------------------------------|-------|---------|
      | inline in the `if' (the old parked form)  |  117  |    6    |
      | in `t', BEFORE `src' and `q'              |  117  |    5    |
      | in `t', BETWEEN `src' and `q'  -- KEPT    |  117  |  **3**  |
      | in `t', AFTER `q'                         |  117  |    6    |

      (all four rows measured with change 1 already in place).  The old
      park table had this cell at 7 rows and declined to bank it because the
      word count did not move.  It is worth 3 rows once the zero stores are
      right, which is the batch-34 "price PAIRS" rule paying off: neither
      change reaches 3 alone.

   3. FACT 2 IS RE-PRICED AND THE VERDICT IS NOW THE OTHER WAY ROUND, BUT
      THE SYMBOL IS STILL RIGHT AND THE REASON IS NEW.  With both changes
      above, `g = (u8 *)0x80010000; t = g[0x3611] & 3;' ALSO measures
      117 / 3, and at this site the two spellings emit BYTE-IDENTICAL words
      -- `3C028001' then `90423611' either way, because %hi(0x80013611) is
      0x8001 and %lo is 0x3611.  So the bytes cannot decide it.  THE
      SEPARATION DECIDES IT: with a constant base gcc folds the address into
      ONE rtl insn, `(set (reg:QI) (mem (const_int 0x80013611)))', which gas
      expands to an inseparable `lui'/`lbu' PAIR -- the sched2 dump of that
      cell has 15 insns for 16 words.  The target's `lui' and `lbu' are NINE
      WORDS APART, so the target must be the `(high)'/`(lo_sum)' SYMBOL.  A
      constant-base body can never reach 0 here however well it scores.
      Keep `extern u8 D_80013611'.

   4. THE PROTOTYPE WARNING IS DISCHARGED, NOT IGNORED.  parksplice warns
      that one call site above the body reaches this function through an
      implicit declaration and that the splice adds a real prototype.  The
      unit gate ran ovlverify over all 132 defined bodies of the spliced
      copy and over the same 132 in committed csrc/: 0 differing everywhere
      outside this body and an EMPTY changed-row set.  So the prototype costs
      that caller nothing.

   ==== THE MECHANISM, READ OFF sched.c RATHER THAN GUESSED

   The old park asked only "how to make the gate's `lbu' schedule just
   before its `andi'", and quoted sched1's ready-list tie-break.  It is
   sched2, and the decision is `actual_hazard', not a tie:

   * sched2 schedules a block BACKWARD.  `schedule_block' fills clock 1 (the
     block's LAST slot) first, and the emitted chain is in DECREASING clock
     order.  Read the dump's `T-N' labels that way or every conclusion
     inverts.
   * `priority' (sched.c:1456) is the distance from the block's START, not
     to its end: `max over LOG_LINKS of priority(pred) + insn_cost(pred) - 1',
     floor 1.  The gate `lbu's only predecessor is its own `lui', so its
     priority is 1 -- THE SAME GROUP AS THE SIX PROLOGUE SAVES.  Its `andi'
     is 2.  So no spelling that keeps a two-insn address chain can lift the
     load out of the saves' priority group.
   * `schedule_select' (sched.c:2663) walks the ready list in groups of EQUAL
     priority.  Within a group it first QUEUES every insn with
     `actual_hazard != 0', then picks the FIRST of the rest with the largest
     `potential_hazard'.
   * `potential_hazard' is computed PER FUNCTION UNIT and not per insn: for a
     unit with no blockage_range_function the cost is a constant of the unit.
     So every memory insn ties at one big value and every unit-less insn
     (any ALU insn) scores 0 -- A MEMORY INSN ALWAYS BEATS AN ALU INSN INSIDE
     ONE PRIORITY GROUP, and two memory insns are separated by the ready
     list's own order, which `rank_for_schedule' resolves on INSN_LUID.  The
     prologue saves carry the LOWEST LUIDs in the function.
   * THE HAZARD RULE, MEASURED off the sched2 dumps of three cells of this
     body rather than derived from mips.md: a candidate LOAD is queued for
     one cycle when a STORE occupies the immediately preceding clock; a
     candidate STORE is never queued; and a LOAD after a LOAD is NOT queued
     either (`lbu' at clock 13 straight after `lw' at clock 12, no block).
     This REFINES the existing lever "actual_hazard STARVES LOADS BEHIND A
     RUN OF STORES IN sched1", which says a load can never issue after ANY
     memory insn; read that entry too, it names the break.  That is the whole residue: the six saves take clocks
     5..10, the `lbu' is queued at every one of clocks 6..11, and it lands
     at clock 13 -- emission position 3.

   WHY THE TARGET'S LAYOUT NEEDS A HOLE, AND WHY THE HOLE IS NOT REACHABLE
   FROM ANY SYMBOL SPELLING.  Block 0 holds exactly 16 rtl insns in both
   bodies (the 118th word is maspsx's load-delay `nop', not an rtl insn).
   Putting the `lbu' at emission position 11 means clock 6, with the saves
   at 7..12 and CLOCK 5 EMPTY.  sched2 leaves a clock empty only when the
   ready list is empty (sched.c:3786, `if (new_ready == 0) ... clock +=
   stalls'), and at clock 5 the ready list holds the six saves and the
   `addiu $v1, $zero, 1'.  For the saves to be absent they would have to
   DEPEND on the gate load, and they cannot: `memrefs_conflict_p' reduces a
   LO_SUM to its SYMBOL_REF in its first ten lines, and the
   `x == stack_pointer_rtx' arm then returns 0 because `CONSTANT_P (y)' --
   a symbol-addressed MEM never conflicts with an `$sp'-relative store in
   this compiler.  (`true_dependence's two MEM_IN_STRUCT_P escapes are dead
   here too: both require `GET_MODE (x) != QImode' and the gate load is
   QImode.  Do not spend a sweep on MEM_IN_STRUCT_P for a byte load.)

   SO THE PARK'S QUESTION IS NOW SHARP AND IT IS A CONTRADICTION TO BREAK,
   NOT A SPELLING TO FIND.  Under the rule above the target's own schedule is
   unreachable with 16 insns in block 0.  Either (a) the original's block 0
   holds a SEVENTEENTH insn that assembles to 0x00000000 and occupies clock
   5, or (b) the measured hazard rule has a case this park has not isolated
   -- the asymmetry "blocked after a store, not after a load" does not fall
   out of mips.md:148-160 (issue delays are all 0 there), so it comes from
   genattrtab's generated blockage function, which is NOT ESTABLISHED and is
   the one thing left to read.  A dump of a LANDED body whose gate byte sits
   after its saves would settle it in one compile.

   MEASURED AND REJECTED BY h362 (27 cells, aligndiff, standalone onefunc
   copy with the baseline re-confirmed first, then re-measured in the unit):

   | spelling (on top of changes 1 and 2 unless noted)      | words | aligned |
   |--------------------------------------------------------|-------|---------|
   | the body below                                         |  117  |    3    |
   | gate byte through `g = (u8 *)0x80010000'                |  117  |    3    |
   |   -- WRONG SHAPE, see fact 3; do not use                |       |         |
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
   | `t = *(volatile u8 *)&D_80013611 & 3;'                    |  117  |    5    |
   | `q' before `src'                                         |  117  |    5    |
   | the two tests nested instead of `&&'                      |  117  |    5    |
   | `__asm__ __volatile__("nop")' between load and mask       |  119  |   14    |
   | `__asm__("nop")' between load and mask                    |  119  |   14    |
   | `__asm__ __volatile__("nop" ::: "memory")' between them   |  120  |   15    |
   | `__asm__ __volatile__("")' between load and mask          |  118  |   15    |
   | `do { } while (0)' between load and mask                   |  118  |   15    |
   | `__asm__ __volatile__("nop")' before the `if'              |  119  |   16    |

   TWO THINGS WORTH CARRYING OUT OF THE REJECTED COLUMN.  A ZERO-WORD
   BARRIER BETWEEN THE LOAD AND ITS MASK DOES BUY THE `nop' -- both the
   `do { } while (0)' and the empty volatile `asm' reach 118 WORDS, the right
   length, which confirms the missing word is the load-delay nop and nothing
   else.  They cost 15 rows because the same barrier moves `addiu $sp' out of
   position 0 and pushes the branch's own slot to a `nop'; so the device is
   the right KIND of change in the wrong PLACE.  And `s32 unused[2]' is
   load-bearing to within one element in each direction: [1] and [3] are 19
   and 21 rows.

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
