/* CLOSED -- LANDED at 190 words / 190 words / 0 differing / 0 aligned
   differences.  Agent h330, batch 36.  One-member family.  OWNS NO JUMP TABLE
   (the listing opens at `glabel', no .section .rodata).

   THE PARK'S DIAGNOSIS WAS RIGHT AND ITS ARITHMETIC WAS HALF-READ.  It said
   "the target's frame carries 24 bytes of outgoing-argument space (a 5- or
   6-argument call) or 8 bytes of addressed local, and NOTHING ELSE about this
   body is wrong", then spent the run on the FIRST disjunct.  It is the SECOND.
   `compute_frame_size' (config/mips/mips.c:4844 in scratch/gcc-src/cdk-gcc-b18)
   is

       total = MIPS_STACK_ALIGN (var_size) + MIPS_STACK_ALIGN (args_size)
               + gp_reg_rounded

   with gp_reg_rounded = 24 for the six saves.  Target total 0x30 = 48, so
   var+args = 24; this body had args 16 + var 0 = 16.  The park proved args=24
   costs a word (191/3, its own diagnostic row), which is exactly the evidence
   that the 8 bytes are var_size, NOT args_size -- the body reaches 0 at
   args 16 and var 8.

   THE ONE WORD OF SOURCE: an ADDRESSABLE LOCAL OF 1..8 BYTES WHOSE
   ADDRESS-TAKE EMITS NOTHING.  `u16 x;' plus `(void)&x;'.  `mark_addressable'
   (c-typeck.c, on the ADDR_EXPR) forces `expand_decl' to give x a frame slot
   through `assign_stack_local', which `get_frame_size' counts and nothing ever
   gives back; the expression statement itself has no side effects and emits no
   insn.  No word moved: the only change in the whole output is
   `addiu $sp, $sp, -0x30' and the six save/restore displacements, which were
   the park's 22 rows.

   MEASURED FROM THE BODY AT 0 -- the address-take is REQUIRED and its spelling
   is FREE, and the local's SIZE is load-bearing while its WIDTH is not:
   | spelling                                              | words | aligned |
   | `u16 x;' + `(void)&x;'   (kept)                       |  190  |    0    |
   | `u16 x; u16 *xp; xp = &x;'                            |  190  |    0    |
   | `u16 x;' + `if (&x == NULL) { return; }'              |  190  |    0    |
   | NO addressable local at all                           |  190  |   22    |
   | an UNUSED `u16 x[1]' -- declared, address NEVER taken |  190  |   22    |
   | `s32 x[4]' (16 bytes) + `(void)&x;'                   |  190  |   22    |
   THE LAST TWO ARE THE MECHANISM PROOF.  An aggregate that is merely declared
   gets NO slot, so addressability is the trigger, not the declaration; and at
   16 bytes MIPS_STACK_ALIGN rounds var_size to 16, the frame becomes 0x38, and
   all 22 rows come back.  Any scalar of 1..8 bytes gives the same 8, so the
   width of `x' is NOT MEASURABLE (arithmetic, confirmed at 2 and 4 bytes).

   DEVICE OR MACRO RESIDUE: macro residue, and the donors say which.  The
   resident twin func_800D8C64 (csrc/ovl_dungeon_800D50FC.c:2162) and the
   landed func_b31f_8016B778 (csrc/ovl_dng_b31f.c:1016) BOTH declare `u16 x'
   and pass `&x' to func_800A0818 as a FIFTH argument.  8016B778's frame is
   -0x38 = 24 saves + 24 args (its five-argument func_800AAF00) + 8 var
   (its addressed x) -- both mechanisms visible at once, which is what makes
   the arithmetic here legible.  This relink has NEITHER the func_800A0818 tail
   nor a 5-argument call, so the declaration survived into a bank whose arms do
   not use it: the `(void)&x' is standing in for an address-take that was inside
   a removed arm, i.e. the preprocessor layer.  It is not recoverable, so the
   spelling is a choice and the three that reach 0 are listed above.

   RETRACTED -- PARK FACT 2, `func_b31f_8016FA84 IS CALLED WITH NO ARGUMENTS AT
   ALL'.  It is called with its real FOUR, 190 words / 0 aligned differences,
   and the unit-local `_0(void)' alias is NOT needed.  WHY "nothing is set up
   at all" is not evidence: the call is the first thing in the body, the
   prologue has copied $a0..$a3 into $s2/$s3/$s1/$s0 WITHOUT CLOBBERING THE
   ARGUMENT REGISTERS, so at the call site $a0..$a3 still hold p, b, c, d and
   gcc's post-reload `reload_cse_regs' deletes all four `addu $aN, $sN, $zero'
   copies as redundant.  A call site that sets up no arguments therefore says
   nothing about arity whenever it sits before anything has spent $a0..$a3.
   THE PARK'S OPEN QUESTION FOR THE DISPATCHER IS CLOSED: func_b31f_8016FA84's
   landed four-parameter prototype is correct and needs no change.  The park's
   own 190/0 measurement of the alias form still stands, so the two are
   bit-identical and the alias is merely unnecessary.

   PARK FACTS 1 AND 3 KEPT, UNMEASURED HERE -- the bare constant
   `*(u16 *)0x80013714' and the `k = 0xE' local were inherited at 22 rows and
   not re-priced from the body at 0, because they were not in the fault.  Treat
   them as ASSERTIONS, not measurements.  Likewise MEASURED AND FREE from the
   clean body: nothing -- the park's `s16 n = func_8009FB34(...)' row was
   priced at 22 rows and was not re-run.

   THE PASS I HAVE NOT ESTABLISHED: I did not instrument `expand_decl' or dump
   `.rtl' for the slot.  The frame arithmetic is read out of mips.c and the
   six rows above are measurements; the attribution of the slot to
   `mark_addressable' -> `assign_stack_local' is an inference from that source,
   not from a dump.

   DECLARATIONS
   extern u16 D_80083462;
   extern s16 D_80083228;
   extern u8 D_b31f_80174A2C[];
   extern u8 D_b31f_80174A64[];
   void func_80047784(u8 *, s32, s32);
   void func_800AA258(u8 *, void *, u8 *, u8 *);
   s32 func_800AA6B4(u8 *, UnkVec *, u8 *, u8 *);
   void func_800AA888(u8 *, void *, u8 *, u8 *);
   s16 func_8009FB34(u16 x, u16 y);
   s32 func_8009A180(u8 *a, u8 *b);
   void func_800A9A0C(u8 *);
   void func_b31f_8016FA84(u8 *p, UnkVec *b, u8 *c, u8 *d);
   void func_b31f_8017092C(u8 *p, UnkVec *b, u8 *c, u8 *d);
   s32 func_b31f_80170224(u8 *a, void *b, void *c, s32 d);
   s32 func_b31f_80174320(u8 *p, UnkVec *b, u8 *c);
   void func_b31f_8016FCE4(u8 *p, void *b, void *c, u8 *d);
   END DECLARATIONS */
void func_b31f_8016F78C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 k;
    u16 x;

    (void)&x;
    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b31f_8016FA84(p, b, c, d);
        return;
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        k = 0xE;
        if (p[0x9A] != k)
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A2C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A2C), 0);
            }
            p[0x9A] = k;
        }
        *(u16 *)(p + 0x98) &= 0xFFF3;
        if (*(s16 *)(d + 0x64) != 0)
        {
            if (func_800AA6B4(p, b, c, D_b31f_80174A64) != 0)
            {
                return;
            }
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            func_b31f_8017092C(p, b, c, d);
            *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
            func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A2C), 0);
            *(s32 *)(p + 0x90) = 0;
            return;
        }
    }
    c[0x26] = func_8009FB34(c[0x24], c[0x25]);
    if (*(s8 *)(d + 0x6D) <= 0)
    {
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x20) != 0)
    {
        func_800A9A0C(d);
        return;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
    {
        if ((D_80083462 & 0x2000) != 0)
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
        }
        if ((*(u16 *)0x80013714 & 8) != 0)
        {
            func_b31f_80174320(p, b, c);
            d[0x71] &= 0x7F;
            func_800A9A0C(d);
            *(u16 *)(d + 0x46) &= 0x7FFF;
            return;
        }
        if ((s16)func_b31f_80170224(p, b, c, 0) == 0)
        {
            return;
        }
        *(u16 *)(d + 0x46) |= 0x4000;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    d[0x71] &= 0x7F;
    func_800A9A0C(d);
    func_b31f_8016FCE4(p, b, c, d);
}
