/* LANDED 2026-11-30 by agent-a302.  281/281 words, 0 differing.
   PARK HISTORY: agent-h278, h363, h310, h327, h332 (2026-11-27), closed by
   agent-a302 (2026-11-30).  Kept here only so the merge can lift the body and
   the write-up together; delete the file once it is in csrc/ovl_dng_s60.c.

   ========================================================================
   THE ANSWER WAS NOT A REFERENCE ON c1.  IT WAS A CANCELLED PAIR ON `r',
   WHICH LENGTHENS `i' -- THE WINDOW COLUMN agent-h310 DECLARED UNREACHABLE.
   ========================================================================

   Five agents hunted "one free flow reference on c1" and priced that family
   to its floor (2 register rows for an extra SET, 1 opcode row for an extra
   SET combine folds, +1 word for an extra USE that is a store).  The park's
   own window table had a SECOND column -- `i' length 137 -> 139..146 -- and
   agent-h310 closed it with "loop.c puts the (set i 0) in the preheader
   wherever the source puts it, so i's live length is as immovable as c1's".
   THAT IS RETRACTED.  i's live length is reachable, it is reachable from a
   statement that mentions neither i nor c1, and the body is otherwise the
   CLEAN SINGLE-SET body (the 281 / 11 one), not the split body that was
   parked:

       sp->unk_30 = (func_800644B8(...0x50...) >> 4) * *(s16 *)(p + 0x14) << 8;
       r++;
       r--;
       sp->unk_40 = (func_800644B8(...0x52...) >> 4) * *(s16 *)(p + 0x16) << 8;

       c1 = (r * 23 >> 16 & 0xFF) * 0x10101;     <-- ONE statement again

   MEASURED, on a one-function probe and re-measured in the real unit
   (ovlverify: target 281, candidate 281, 0 differing; --raw's 17 rows are all
   unresolved `jal'/`j' relocations):

   | body                                      | words | rows |
   |-------------------------------------------|-------|------|
   | THE BODY BELOW: clean c1 + `r++; r--;'    |  281  |   0  |
   | clean single-set c1, no device            |  281  |  11  |
   | agent-h327's split-at-the-final-add c1    |  281  |   2  |

   WHY IT WORKS, read off `.lreg' and `.greg' of both bodies (dump.sh on the
   probe).  allocno_compare's priority is floor_log2(refs) * refs / length:

                      clean body            with `r++; r--;'
       c2  reg 86   8 / 76  -> 3157      8 / 76  -> 3157
       i   reg 84  11 / 137 -> 2408     11 / 142 -> 2323   <-- THE WHOLE FIX
       c1  reg 85   9 / 113 -> 2389      9 / 113 -> 2389   <-- UNCHANGED
       c3  reg 87   7 / 62  -> 2258      7 / 62  -> 2258
       r   reg 89  21 / 214            25 / 215   (+4 refs: 2 insns x set+use)

       .greg  `;; 22 regs to allocate: ... 86 84 85 87 201'   clean, WRONG
       .greg  `;; 22 regs to allocate: ... 86 85 84 87 201'   THE TARGET'S

   c1 is untouched at 9 refs / 113.  `i' drops BELOW it on length alone, and
   stays above c3 by 65 parts in 10000 (c1 - i is 66).  Both margins are
   comfortable; this is not a knife-edge.

   AND THE NEW GENERAL LEVER, which is why the pair can move a length at all:
   A CANCELLED `v++; v--;' IS NOT DELETED BY combine -- IT IS FOLDED INTO A
   SURVIVING NO-OP MOVE `(set v v)', AND THAT IS STILL AN INSN FOR sched1 AND
   local_alloc.  Traced through the dumps of the probe:

     .flow     two real insns, `(set r (plus r 1))' / `(set r (plus r -1))'
               (insns 145 and 148).  Flow COUNTS them: r goes 21 -> 25 refs
               and gets three sets instead of one.
     .combine  the two are folded into ONE insn, and it is `(set r r)' --
               combine does NOT delete it.
     .sched    that no-op is still there and sched1 has MOVED it, from where
               the source wrote it to just before the opening
               func_s60_80024770 argument setup (insn 148 sits between
               insns 265 and 269).
     .lreg     i's length is 137 without the pair and 142 with it; c1's is
               113 either way.  (At `.flow' BOTH bodies print i as 11 / 122 --
               the lengths global_alloc sees are the ones sched1 recomputes,
               which is also why i's "crosses N calls" goes 5 -> 7 between
               the two dumps.)
     final     zero words: the no-op never reaches the output.

   So a cancelled pair has TWO payoffs, not one.  The documented one is the
   +4 flow references (and the second set, update_equiv_regs) on the name you
   write it on.  The second is that it perturbs the live LENGTHS sched1 hands
   global_alloc for pseudos that have NOTHING TO DO with that name.  That is
   the one that landed this function: the pair is on `r', and it moved `i'.

   THE METHODOLOGICAL LESSON, worth more here than the function.  THE PARKED
   BODY WAS A LOCAL OPTIMUM AND IT HID THE ANSWER FROM EVERY SWEEP.  On
   2026-11-30 all five sweeps were run on the parked 2-row body and all five
   came back empty -- devsweep 484 candidates, refsweep 682 insertion points,
   stmtsweep 8 moves, widthsweep, partsweep.  Re-run with `--body' on the
   CLEAN 11-row body, refsweep landed it on ROUND 0 (`r++/-- before
   sp->unk_40'), and devsweep found a 0-row candidate on round 0 as well.
   SWEEP THE SECOND-BEST BODY TOO, especially when the best one's residue is
   understood and the second-best one's is not.

   DEVSWEEP'S 0-ROW FIND IS REJECTED AS UB, and recorded in prose only so a
   later session does not land it by accident: an `if (c1) { S } else { S }'
   duplicated arm around `r = *(s16 *)(p + 0x6) * 0x140000;' inside `case 0:'
   of the switch.  `c1' is declared and never assigned before the switch, so
   the condition reads an uninitialised local -- the exact gate-2 failure
   docs/matching-levers.md records for func_800ADE74 and func_800C2824.
   It also measures 281 / 0, so the two routes are independent.

   AND THE DUPLICATED-ARM DEVICE IS NOT FREE HERE, WHICH CLOSES agent-h332's
   ONE OPEN ROUTE BY MEASUREMENT.  agent-h332 left the floor claim conditional
   on "a conditional in the colour region whose arms jump2 cross-joins", since
   a cross-joined duplicate leaves no trace.  Measured on the clean body:

   | spelling                                            | words | rows |
   |-----------------------------------------------------|-------|------|
   | if (c1) dup arm round `sp->unk_38 = (p+0x8C)<<16'   |  284  |  53  |
   | if (c1) dup arm round in-loop `sp->unk_38 = unk_48' |  282  |  56  |

   In the loop the arms ARE cross-joined -- two 2-insn arms plus a branch and
   a jump would be +5 words and it is +1 -- but THE CONDITIONAL BRANCH ITSELF
   SURVIVES, so the device costs exactly one word and can never be free.
   Pre-loop it is +3 and nothing merges.

   OTHER SPELLINGS agent-a302 MEASURED AND REJECTED, all on the clean body,
   canary-interleaved (the parked body read 2 rows before, between and after
   every batch):

   | spelling                                                 | words | rows |
   |----------------------------------------------------------|-------|------|
   | c0, a 5th colour local, for the pre-loop 29r value        |  280  |  31  |
   | t1 + t2 as the two prevs, c3 pre-loop only (6 locals)     |  280  |  31  |
   |    BOTH ARE ONE WORD SHORT: splitting the pre-loop 29r value
   |    off c3 deletes the `c2 = c3' copy, which the target HAS
   |    (`addu $s4, $a2, $zero' at 0x80024FD8).  THE FOUR COLOUR LOCALS
   |    ARE THE AUTHOR'S COUNT -- agent-h327's one open structural
   |    question, now answered.
   | t1 holds prev c2 and c3 holds prev c1 (roles swapped)     |  282  |  73  |
   | `c1 = c1;' after the set                                  |  281  |  11  |
   |    BYTE-IDENTICAL to clean: a no-op move buys no reference
   | the same c1 expression assigned twice verbatim            |  281  |  11  |
   |    BYTE-IDENTICAL: cse folds the second set away before flow
   | `sp->unk_60/64 = ...' lifted above c1's set               |  281  |  37  |
   | DECLARATION ORDER of i/c1/c2/c3, four permutations        |  281  | 11/2 |
   |    INERT on BOTH bodies -- all four read the baseline exactly.
   |    allocno_compare only breaks EXACT ties by allocno number and
   |    these four priorities are never tied.

   WHAT agent-a302's SWEEP HELD CONSTANT: everything except (a) the pre-loop
   c1 statement's split, (b) one inserted cancelled pair or wrapper, (c) the
   number and roles of the colour locals, (d) the declaration order, and
   (e) two liftable sp stores.  I did NOT vary the switch, the divisor 29,
   the loop's shape or bound, the subscript form of the ten loop reads, the
   call arities, or the post-loop stores.

   WHAT THE FUNCTION IS (agent-h278, unchanged).  It builds a 23-segment
   translucent ribbon in the PSX scratchpad: `sp' is the UnkDngS60PolySP at
   the constant 0x1F800000 that the unit's landed func_s60_80024770
   (POLY_GT3) and func_s60_80024A30 (POLY_GT4) read their six vertices out
   of.  A brightness ramp `r' is picked from the actor's state at +0x4,
   divided by 29, and scaled by 23 / 24 / 29 to greyscale the opening
   triangle; the loop walks 23 pairs of angles out of the actor record with
   two-byte stride, projects them through func_800644B8 and func_80064584
   (sin / cos), and emits one GT4 per step with the previous and current
   greyscales as its four vertex colours.  The divisor 29 was brute-forced
   numerically against the lui 0x8D3D / ori 0xCB09 / mult / mfhi / sra 4
   add-variant signed divide.  The `* 0x10101' is the greyscale replication
   of one byte into R, G and B.  OWNS NO JUMP TABLE: the dispatch on
   *(s16 *)(p + 0x4) is a balanced compare tree over {0,1,2,3}, under
   cc1psx's five-case threshold.

   STILL WORTH KNOWING, from the closed park, because it is general:
     * combine.c:3787 turns a `plus' whose operands have no bits in common
       into an `ior'.  The target's own INLINE 24r colour is emitted as
       `or $a0, $a0, $a1' (0x80024FA4) for exactly that reason, while c1's
       identical chain keeps its `addu' because combine never re-simplifies
       it.  Any device that makes combine look at c1's defining insn costs
       that opcode.
     * flow does not count a reference in an insn it DELETES
       (`propagate_block' jumps to `flushed' past `mark_used_regs'), so
       nothing is free merely because it is dead.
     * the six loop reads MUST be subscripts off `p' (`p + i * 2 + K'); a
       walked cursor `q += 2' makes loop.c combine all ten DEST_ADDR givs
       onto the last one and rebase at q + 0x84.  Worth 11 rows.
     * c1 MUST be assigned before c3: the three colour constants 23, 24 and
       29 share one multiply chain seeded by 24r, and swapping them costs
       24 rows.

   DECLARATIONS -- none new.  The unit already declares func_800644B8,
   func_80064584, func_s60_80024770, func_s60_80024A30 and the
   UnkDngS60PolySP typedef (parksplice dropped all five as park rot).
   No prototype change.
   END DECLARATIONS
*/
s32 func_s60_80024D84(u8 *p, UnkVec *b, u8 *s)
{
    UnkDngS60PolySP *sp = (UnkDngS60PolySP *)0x1F800000;
    s32 i;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 t1;
    s32 r;

    r = 0;
    switch (*(s16 *)(p + 0x4))
    {
    case 0:
        r = *(s16 *)(p + 0x6) * 0x140000;
        break;
    case 1:
        r = 0xA00000;
        break;
    case 2:
        r = 0xA00000;
        break;
    case 3:
        r = (0xA0 - *(s16 *)(p + 0x6) * 20) << 16;
        break;
    default:
        r = r & 0xFFFF;
        break;
    }
    r = r / 29;
    sp->unk_30 =
        (func_800644B8(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    r++;
    r--;
    sp->unk_40 =
        (func_800644B8(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_50 =
        (func_800644B8(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    sp->unk_34 =
        (func_80064584(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    sp->unk_44 =
        (func_80064584(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_54 =
        (func_80064584(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    c1 = (r * 23 >> 16 & 0xFF) * 0x10101;
    c3 = (r * 29 >> 16 & 0xFF) * 0x10101;
    sp->unk_38 = *(s16 *)(p + 0x8C) << 16;
    sp->unk_48 = *(s16 *)(p + 0x8E) << 16;
    sp->unk_58 = *(s16 *)(p + 0x82) << 16;
    func_s60_80024770((r * 24 >> 16 & 0xFF) * 0x10101, c1, c3);
    c2 = c3;
    sp->unk_60 = sp->unk_50;
    sp->unk_64 = sp->unk_54;
    sp->unk_68 = sp->unk_58;
    for (i = 0; i < 0x17; i++)
    {
        sp->unk_30 = sp->unk_40;
        sp->unk_40 = (func_800644B8(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                         *(s16 *)(p + i * 2 + 0x18)
                     << 8;
        sp->unk_50 = sp->unk_60;
        sp->unk_60 = (func_800644B8(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                         *(s16 *)(p + i * 2 + 0xC)
                     << 8;
        sp->unk_34 = sp->unk_44;
        sp->unk_44 = (func_80064584(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                         *(s16 *)(p + i * 2 + 0x18)
                     << 8;
        sp->unk_54 = sp->unk_64;
        sp->unk_64 = (func_80064584(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                         *(s16 *)(p + i * 2 + 0xC)
                     << 8;
        sp->unk_38 = sp->unk_48;
        sp->unk_48 = *(s16 *)(p + i * 2 + 0x90) << 16;
        sp->unk_58 = sp->unk_68;
        sp->unk_68 = *(s16 *)(p + i * 2 + 0x84) << 16;
        c3 = c2;
        t1 = c1;
        c1 = ((0x16 - i) * r >> 16 & 0xFF) * 0x10101;
        c2 = ((0x1C - i) * r >> 16 & 0xFF) * 0x10101;
        func_s60_80024A30(t1, c1, c3, c2);
    }
    sp->unk_30 = sp->unk_40;
    sp->unk_40 = sp->unk_60;
    sp->unk_34 = sp->unk_44;
    sp->unk_44 = sp->unk_64;
    sp->unk_38 = sp->unk_48;
    sp->unk_48 = sp->unk_68;
    func_s60_80024770(c1, c2, c3);
    return 0;
}