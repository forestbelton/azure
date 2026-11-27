/* CLOSED -- LANDED at 131 words / 131 words / 0 differing / 0 aligned
   differences.  Agent h330, batch 36.  One-member family.  OWNS NO JUMP TABLE
   (the listing opens at `glabel', no .section .rodata).

   ALL 49 ROWS WERE *ONE* FAULT AND IT WAS A NAMING FAULT, NOT AN ALLOCATION
   ONE.  The park read the residue correctly as a uniform rotation of the nine
   callee-saved registers and then searched the rotation: twelve declaration
   permutations, six parameter-width combinations, three positions for `w = p',
   all flat at 131/49.  Every one of those held the SAME THING CONSTANT -- that
   the trailing +0x48..+0x4B quad is written through `w'.  It is written through
   `p'.

     the quad as `p[0x49] = 0xE; p[0x48] = 3; p[0x4A] = ...; p[0x4B] = 1;'
                                                            131 w /  0 rows
     the quad as `w[...]' (the park's spelling)             131 w / 49 rows

   READ WHICH ROWS AGREE, NOT ONLY WHICH DIFFER -- that is what finds it.  In
   the target the +0x9A/+0x9C/+0x8C/+0xAE/+0xB4/+0xB0 group is addressed off
   `$a0', which `addu $a0, $s5, $zero' loads from `w', while the +0x48..+0x4B
   quad and func_800AA36C's FOURTH argument are both `$s1', which is `p'.  So
   `w' dies at the func_800AA36C call and `p' carries the quad.  MECHANISM:
   with the quad on `w', `w' is live to the end of the `if' and therefore
   CONFLICTS with the spilled `d's register, so `r' cannot have it and takes
   one of its own; with the quad on `p', `w' dies early, `r' takes `d's freed
   $s2 and `w' gets $s5 -- which is the target's map exactly.  The 49 rows are
   that one conflict edge propagating through all nine callee-saved names.
   This is the brief's "9 of 13 register rows were derivative of a single
   position" at full strength: 47 of 49 rows were derivative of one alias
   split, and NO declaration order, width or device could have reached it.

   THE REMAINING 2 ROWS WERE A TRANSPOSITION, AND IT IS THE ALIAS COPY'S LUID.
   At 131/2 the only rows were target word 20 `addu $s6, $s4, $zero' against
   our `move s0,v0' and word 21 vice versa -- the call-result copy
   (`n = func_8003FD64(...)') and the first-parameter copy emitted in the
   opposite order.  Both are single-set insns, so `adjust_priority's
   `birthing_insn_p' boost applies to both and the tie falls to
   `rank_for_schedule's `INSN_LUID': higher LUID is picked first and emitted
   LAST.  Moving the parameter copy BEFORE the call gives it the LOWER LUID and
   it is emitted first.
     the copy before `n = func_8003FD64(...)'   (kept)     131 w /  0 rows
     the copy after it (the park's order)                  131 w /  2 rows

   RETRACTED -- PARK FACT 1, "THERE IS AN ALIAS LOCAL FOR THE FIRST PARAMETER
   AND IT IS WORTH TWO WORDS ... naming `a' at both call sites instead is 133
   words / 83 rows".  From the body at 0 there is NO alias local at all:
   naming the parameter `a' directly at func_800A9C18's fourth argument and at
   func_b31f_8016F160's first measures 131 words / 0 aligned differences, and
   the `g' local is gone from the landed body.  The 133/83 figure was the
   park's naming fault speaking, not the alias.  **The proof of the park's own
   claim still stands and is worth keeping: the target DOES emit
   `sll $a3, $s6, 16' / `sra $a3, $a3, 16' off a second callee-saved register.
   What is retracted is that any SOURCE local is needed to produce it** -- gcc
   makes that register itself, and the two spellings are bit-identical, so the
   alias is FREE and NOT A WITNESS for what the original author wrote.

   KEPT AND NOW PROPERLY PRICED -- PARK FACT 2, func_b31f_8016F160's `u16 b,
   u16 c' WIDTHS ARE WRONG.  **LOUD: this is a prototype claim about ANOTHER
   LANDED BODY.**  Against the real declared
   `u8 *func_b31f_8016F160(s16 a, u16 b, u16 c, s16 d)'
   (csrc/ovl_dng_b31f.c:3609) this body is 129 words / 4 aligned differences
   from the clean body -- the four rows are `andi $a1, $a1, 0xffff' and
   `andi $a2, $s7, 0xffff' where the target has two `sll' 16 / `sra' 16 pairs.
   So arguments 2 and 3 are passed SIGN-extended and those parameters are
   `s16', not `u16'.  The park priced the same fact at 129/53 against its
   faulty body; the direction held and the magnitude did not.
   I did NOT change that prototype.  `asm/nonmatchings/ovl_dng_b31f/
   func_b31f_8016F160.s' DOES NOT EXIST (make deleted it when the body landed),
   so its 96 words cannot be re-verified, and this body is its ONLY caller in
   the whole tree.  The landing therefore goes through the unit-local alias
   `u8 *func_b31f_8016F160_s(s16, s16, s16, s16) __asm__("func_b31f_8016F160")'
   and the dispatcher decides whether to widen the real declaration once that
   listing exists again.  Widening it would need func_b31f_8016F160 itself
   re-verified; nothing else in the unit references it.

   RE-PRICED AND STILL TRUE: `u32 d' is distinguishable (the park's 73 rows
   were taken on the faulty body and the fact was not re-run, so treat 73 as
   unreliable and the DIRECTION as inherited).  The park's twelve declaration
   permutations and six parameter-width combinations are all still 131/49 --
   on the faulty body.  They were NOT re-run from 0 and nothing suggests they
   would differ; they were never the fault.

   THE PASS I HAVE NOT ESTABLISHED: I read no `.greg' for this body.  The
   conflict-edge mechanism above is inferred from the target's register map
   (read off the listing) plus the two measurements, not from an allocator
   dump, and `allocno_compare' was never priced -- correctly, since the cause
   was upstream of it.

   DECLARATIONS
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_b31f_8017467C[];
   extern u8 *D_b31f_80174704;
   void func_b31f_8016B0E8(u8 *p, UnkVec *b, u8 *c);
   void func_b31f_8016B778();
   u8 *func_b31f_8016F160_s(s16, s16, s16, s16) __asm__("func_b31f_8016F160");
   s32 func_800A6DA4(u32 lo, u32 hi);
   void func_80042640(Unk42710 *, s16);
   s32 func_800A152C(s16 a, s16 b);
   s32 func_800AA36C(u8 *, void *, void *, u8 *);
   s32 func_800A9C18(UnkNode *, UnkVec *, UnkSlot *, s16);
   UnkNode *func_8003FD64(s32, void *);
   END DECLARATIONS */
u8 *func_b31f_8016AEDC(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *w;
    u8 *e;
    s32 k;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        D_b31f_80174704 = (u8 *)n;
        n->unk_10 = (u32)func_b31f_8016B0E8;
        p[0x13] = 0x31;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        w = p;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        k = a & 3;
        *(u8 **)((u8 *)r + 0x2C) = D_b31f_8017467C;
        *((u8 *)r + 0x24) = b;
        *((u8 *)r + 0x25) = c;
        if (k == 1)
        {
            *(u32 *)(p + 0x14) |= 0x6000;
            *(u32 *)(p + 0x1C) |= 0x6000;
        }
        else if (k >= 2)
        {
            *(u32 *)(p + 0x14) |= 0x2000;
            *(u32 *)(p + 0x1C) |= 0x2000;
        }
        func_800A9C18(n, m, r, a);
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b31f_8016B778;
        *(s16 *)(w + 0xAE) = 0;
        w[0xB4] = 0;
        w[0xB0] = 0;
        r->unk_14 |= 0x80;
        func_800AA36C(w, m, r, p);
        p[0x49] = 0xE;
        p[0x48] = 3;
        p[0x4A] = func_800A6DA4(0x10, 0x18);
        p[0x4B] = 1;
    }
    e = func_b31f_8016F160_s(a, b + 1, c, d);
    func_800A152C(e[0x13], 1);
    func_80042640((Unk42710 *)e, e[0x13]);
    e[0x43] = 0xFF;
    e[0x12] = 0;
    return p;
}
