/* CLOSED -- LANDED at 153 words / 153 words / 0 differing / 0 aligned
   differences.  Agent h330, batch 36.  One-member family.  OWNS NO JUMP TABLE
   (the listing opens at `glabel', no .section .rodata).

   THE PARK'S 24 ROWS WERE THREE FAULTS, AND ITS OWN PARTITION HID THE THIRD.
   It named two -- "the residue is TWO MISSING PSEUDOS" -- and called the axis
   flat.  Grouped by ADDRESS the 24 rows are:

     A  target word 16/20  `addiu $s0, $s5, 0x20' + `addu $fp, $s0, $zero'
        -- n + 0x20 in TWO registers, $s0 for the early +0x1C/+0x2A reads and
        $fp for the late `lbu 0x9A($fp)'.  +1 word.  18 of the 24 rows are
        this one cause, every later row being the register rotation it forces.
     B  target word 65/67  `andi $s0, $v0, 0x7' + `addu $v1, $s0, $zero'
        -- the facing index in TWO registers, $s0 (callee-saved, for the
        `sh 0x94($s1)' AFTER the func_80047784 call) and $v1 (for the compare
        and the table index).  +1 word.
     C  target word 137  `sh $zero, 0x96($s1)' sitting between the
        `lw %lo(D_800814A0)' and its `ori', with the branch delay slot left a
        `nop'.  The park's body emitted that store SEVEN WORDS EARLY and paid
        a `nop' for the load delay instead.  -1 word.  **aligndiff scored this
        as one `+' row and one substitution, which is why the park's partition
        read "0 position rows" -- the two blocks are the same LENGTH, so the
        fault is a position fault that no insert/delete pair marks.**

   153 = 152 - 1 (C) + 1 (A) + 1 (B), which is the whole word accounting.

   FAULT C -- MEM_IN_STRUCT_P, A DEPENDENCE AND NOT A SCHEDULE.  `D_800814A0'
   is a FIXED-ADDRESS scalar and `p + 0x96' is a varying pointer deref; written
   as the plain cast `*(s16 *)(p + 0x96) = 0' the flag is CLEAR, so
   `true_dependence' will not excuse the store against the symbol's `lw'/`sw'
   pair and sched cannot sink it into the load-delay hole.  Written as the
   ARRAY REF `((s16 *)p)[0x4B] = 0' the cast is INSIDE the index expression, so
   `expand_expr's INDIRECT_REF arm sees a PLUS_EXPR at the top of the address
   tree (not a NOP_EXPR over one), MEM_IN_STRUCT_P is SET, and the store sinks
   into the `lw's shadow -- and the `nop' the park was paying in the branch
   delay slot disappears with it.  SWEEPING THE STORE'S POSITION CANNOT FIND
   THIS: all four slots in that block price the same, because the dependence
   and not the order is what pins it.
   | spelling                                              | words | aligned |
   | `((s16 *)p)[0x4B] = 0;'            (kept)             |  153  |    0    |
   | `*(s16 *)(p + 0x96) = 0;'   (plain cast, flag CLEAR)  |  154  |    4    |
   | the plain cast moved LAST in the block                 |  152  |   24    |
   | the plain cast as the park has it                      |  152  |   24    |

   FAULT A -- THE COPY MUST BE IN THE *ENTRY* BLOCK, AND THAT IS THE DOOR THE
   PARK'S SWEEP HELD CLOSED.  Its table prices SIX placements of `q2' and every
   one of them is at or after the `p[0x9A]' early return.  `make_regs_eqv'
   (cse.c:838) makes the copy's destination the new `qty_first_reg' when

       (uid_cuid[regno_last_uid[new]]  > cse_basic_block_end
        || uid_cuid[regno_first_uid[new]] < cse_basic_block_start)
       && uid_cuid[regno_last_uid[new]] > uid_cuid[regno_last_uid[firstr]]

   For a copy placed LATE, both ends live inside one cse basic block, the pair
   collapses and jump2 deletes the copy -- which is exactly what the park
   measured six times.  Placed in the ENTRY block the FIRST disjunct is free:
   `q2's last use (`lbu 0x9A') is hundreds of insns past that block's end, so
   `q2' becomes canonical, `q's uses in the LATER blocks are in different cse
   blocks and keep `q', and TWO PSEUDOS SURVIVE with no device.  reorg then
   puts the copy in the early return's delay slot, which is where the target
   has it.
   | spelling                                              | words | aligned |
   | `q2 = q;' in the ENTRY block, 3rd statement  (kept)   |  153  |    0    |
   | `q2 = q;' just before the +0x9A gate (the park's)     |  152  |   36    |
   | `q2 = NULL;' first + `q2 = q' before the gate         |  152  |   24    |
   THE DEAD-INITIALISER LEVER (docs/matching-levers.md :55756) DOES NOT APPLY
   HERE and I measured it rather than assuming: its second disjunct needs the
   NON-canonical member consumed BEFORE the copy, and placed late there is
   nothing between.  It is worth exactly 0 rows on this body.

   FAULT B -- A NARROWER-THAN-SImode DESTINATION IS WHAT KEEPS THE SECOND
   COPY.  Here the COMPUTED pseudo is the long-lived one (the `andi' writes
   $s0, which survives the call for the `sh 0x94'), so the copy's destination
   is the SHORTER-lived member and `make_regs_eqv's second conjunct can never
   be satisfied -- no placement of a plain `s32' copy survives.  A sub-word
   destination defeats the equivalence one step earlier, in `insert_regs'
   (cse.c:1030), which calls `make_regs_eqv' only for a class member whose
   GET_MODE equals the destination's; combine's `significant_bits' then proves
   the masked value is already 0..7 and folds the truncation to a bare
   `addu $v1, $s0, $zero', one word.
   | spelling                                              | words | aligned |
   | `u8 k2 = k;'                       (kept)             |  153  |    0    |
   | `s16 k2 = k;'                                         |  153  |    0    |
   | `s32 k2 = k;'                                         |  152  |    6    |
   | no second local at all                                |  152  |    6    |
   `s32' is BIT-IDENTICAL to having no second local, so the narrowness is the
   whole lever and the extra local on its own buys nothing.  `u8' and `s16' are
   FREE against each other (both 0, no masked field), so the WIDTH is not a
   witness -- only "narrower than int" is.

   THE PARK'S THREE SHAPE FACTS WERE KEPT AND ARE NOT RE-PRICED: the `i2'/`j'
   locals for the heading comparison, the heading read through `j', and the
   +0x9A bump before the -0x2 raise.  They were priced at 24-50 rows against a
   body with all three faults live, so treat their FIGURES as unreliable and
   their DIRECTION as inherited.  Mark them ASSERTIONS.

   THE PASS I HAVE NOT ESTABLISHED: no `-da' dump was read for the final body.
   The cse.c and expand_expr attributions above are read out of
   scratch/gcc-src/cdk-gcc-b18 and are consistent with every row in the four
   tables, but they are inferences from source plus measurement, not from an
   instrumented `.cse' or `.sched' dump.

   DECLARATIONS
   extern s16 D_80083228;
   extern s8 D_800DCECC[];
   extern u8 D_b31f_80174C6C[];
   void func_800A020C(s32, u8 *);
   void func_800478B8(u8 *);
   void func_80047784(u8 *, s32, s32);
   END DECLARATIONS */
void func_b31f_80172610(u8 *p, UnkVec *b, u8 *c)
{
    u8 *n;
    u8 *q;
    u8 *q2;
    u8 *r;
    UnkVec *m;
    u8 *g;
    s32 k;
    u8 k2;
    s32 j;
    s32 i2;

    n = *(u8 **)(p + 0xAC);
    q = n + 0x20;
    q2 = q;
    r = *(u8 **)(n + 0xC);
    m = *(UnkVec **)(n + 0x8);
    if (p[0x9A] != 0)
    {
        return;
    }
    func_800A020C(*(s32 *)(q + 0x1C), c + 0xC);
    if (!(*(s32 *)(q + 0x1C) & 0x20))
    {
        func_800478B8(c);
    }
    if (*(u8 **)(r + 0x2C) == D_b31f_80174C6C)
    {
        func_800478B8(c);
        func_800478B8(c);
    }
    i2 = *(s16 *)(p + 0x2A);
    j = *(s16 *)(q + 0x2A);
    if (i2 != j)
    {
        *(s16 *)(p + 0x2A) = *(u16 *)(q + 0x2A);
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + j + 0x100) >> 9) & 7], 0);
    }
    g = (u8 *)&D_80083160;
    k = ((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7;
    k2 = k;
    if (*(s16 *)(p + 0x94) != k2)
    {
        func_80047784(c, (*(u8 **)(c + 0x2C))[k2], 0);
        *(s16 *)(p + 0x94) = k;
    }
    *(s16 *)(c + 0x14) = *(u16 *)(r + 0x14);
    *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)m + 0x2);
    *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)m + 0x6);
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)m + 0xA);
    *(s16 *)(c + 0x6) = *(s8 *)((((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7) + (s32)D_800DCECC) * 4;
    *(s16 *)(c + 0x1C) = *(u16 *)(r + 0x1C);
    *(s16 *)(c + 0x1E) = *(u16 *)(r + 0x1E);
    *(s16 *)(c + 0x12) = *(u16 *)(r + 0x12);
    if (*(u16 *)(n + 0x1E) & 0x8000)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if (q2[0x9A] == 0x13)
    {
        p[0x9A] += 1;
        *(u16 *)(p - 0x2) |= 0x8000;
        ((s16 *)p)[0x4B] = 0;
        D_800814A0 |= 0x8000;
    }
}
