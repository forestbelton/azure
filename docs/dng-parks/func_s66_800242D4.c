/* func_s66_800242D4 -- ovl_dng_s66 -- LANDED, agent-h341, batch 35.
   264 words target, 264 words candidate, 0 DIFFERING (ovlverify, masked) and
   0 aligned differences.  Was parked at 264/264 and 70 aligned differences.
   dngfam: 1 member -- this body lands once.  Owns no jump table.

   THE 70 ROWS WERE ONE DECISION, AND agent-h237's PARK HAD THE AXIS RIGHT
   AND THE ARITHMETIC IN THE WRONG UNITS.  Its sentence

     "Whatever gives the target's $s0 to sl is therefore NOT priority, and the
      next agent should not spend measurements on reference bumps"

   is RETRACTED.  Priority was the whole of it and a reference bump closed it.
   The proof the park offered -- "sl has 5 references over roughly 130 RTL
   lines while p has around 40 over roughly 680, a factor of four the wrong
   way" -- priced both quantities from RTL-LINE SPANS.  `allocno_compare'
   divides by `allocno_live_length', which is flow's count of INSNS THE VALUE
   IS LIVE FOR, not a span, and the two differ by a factor of seven here.

   THE NUMBERS global_alloc ACTUALLY USES ARE THE ONES `.lreg' PRINTS.
   Calibrated on this body and on func_s51_80024B38, 13 allocnos and 24
   allocnos, both orders reproduced EXACTLY from

       pri = (int)((floor_log2(n_refs) * n_refs / live_length) * 10000)

   fed with `.lreg''s `used N times across M insns'.  NOT `.flow''s figures and
   NOT `.shorten''s: for this body `.flow' says p is 51/244, `.shorten' says
   51/198 and `.lreg' says 51/396, and only the last reproduces the printed
   `;; 13 regs to allocate:' order.  `.lreg''s length for a PARAMETER is
   exactly twice `.shorten''s (p 198->396, b 169->338) while a non-parameter
   is unchanged (sl 19->19, i 112->112), which is the live-length doubling the
   equivalence pass applies to parameters, visible as a dump-to-dump delta.

   SO THE REAL LADDER, from `.lreg':

     80 p   51 refs / 396  floor_log2 5  pri  6439   -> $s0   (target $s1)
     81 b   37 refs / 338  floor_log2 5  pri  5473   -> $s1   (target $s2)
     83 sl   5 refs /  19  floor_log2 2  pri  5263   -> $s2   (target $s0)
     82 i    7 refs / 112  floor_log2 2  pri  1250   -> $s2   (shares with sl)

   The margin from sl to p is 18%, not a factor of four.  sl needs
   floor_log2(r)*r/19 > 0.6439, i.e. floor_log2(r)*r > 12.23: r=6 gives 12 and
   MISSES, r=7 gives 14 and CLEARS.  Measured, with one `do { } while (0)' per
   step around the existing `sl = ...' statement -- which carries one sl
   reference and one p reference, so each nesting level adds 1 to each count:

     the body as parked (5 refs)                             264 /  70
     1 wrapper  (sl 6 refs, pri 6316 < p's 6565)             264 /  43
     2 wrappers (sl 7 refs, pri 7368 > p's 6692)             264 /   0  LANDED
     3 wrappers (sl 8 refs)                                  264 /   0

   The predicted crossing sits between one wrapper and two and the measurement
   lands on it.  One wrapper is not inert either: at 6316 sl passes b (5473)
   but not p, so it takes $s1 and b takes $s2 -- a two-thirds rotation, which
   is the 43.

   WHY A REFERENCE BUMP IS THE ONLY LEVER, AND WHY A DEVICE IS NEEDED FOR IT.
   `flow.c:2122' adds `loop_depth' per reference and depth starts at 1, so at
   top level each source reference counts 1 and sl's five references ARE its
   five source references.  Lowering p instead is out of reach: 255/L < 0.5263
   needs L > 484 against 396, and cutting p from 51 refs to below 32 is not a
   spelling.  Shortening sl needs length <= 15 against 19 and its range is
   fixed by the listing.  A `do { } while (0)' emits nothing and only raises
   `loop_depth', so it is the only thing that moves the count without moving a
   word -- and at 264 words exact no word is available.

   READ THAT AS EVIDENCE ABOUT THE ORIGINAL: this body's SHAPE is the
   target's (0 opcode, 0 immediate, 0 position rows at the exact word count
   before any device), and the only disagreement was a reference WEIGHT.  Two
   nesting levels on one statement is what the original would look like if
   that `sl = ...' load sat inside a macro.

   ONE DEVICE-FREE SPELLING WAS TRIED AND IS PROVABLY WRONG, recorded so it is
   not re-tried: chaining the set as `sl = *(u8 **)(p + 0x0); sl = *(u8 **)(sl
   + 0xC);' reaches 7 references with no device and measures 264 / 2.  It is
   wrong -- it emits `lw $s0, 0x0($s1)' / `lw $s0, 0xC($s0)' where the target
   has `lw $v0, 0x0($s1)' / `lw $s0, 0xC($v0)', so the intermediate must be a
   separate call-clobbered temp and the two rows are OPCODE-decidable.

   THE THREE NON-REGISTER ROWS IN THE PARK WERE DOWNSTREAM, CONFIRMED.  They
   were the prologue saves `sw $s0/$s1/$s2' at words 3, 5 and 12 with their
   own slot displacements.  sched2 places those three saves at words 3, 5 and
   12 in BOTH streams -- the save of the register written at word 4 goes to 3,
   at word 18 goes to 5, at word 28 goes to 12 -- and each save's displacement
   follows its register (s0->0x40, s1->0x44, s2->0x48).  So all three rows are
   the rotation re-read in the prologue, not a separate fault.

   agent-h237's OTHER RULINGS ALL STAND AND ARE IN THIS BODY:
   (1) x, y, z and func_s66_80024924's matching parameters MUST be `s32' --
   as `s16' the call site gets sll/sra promotion pairs, 268 words / 92 rows;
   (2) the +0x28 state bump must be the u16 ARRAY REF `((u16 *)p)[0x14]' so
   MEM_IN_STRUCT_P is set on the store and the fixed-address D_800814A0 load
   can move above it -- as a plain cast, 265 words / 74 rows;
   (3) the awkward layout where state 2's loop-exit block sits physically
   before the loop needs no device and no goto;
   (4) declaration order is a tie-break that does not exist here: `sl' first
   instead of `i' measures 264 / 70, identical.

   STILL ASSUMED AND STILL NOT PRICED (inherited, flagged again): `off' as
   `s16 off[3]' and `w' as `s32 w[3]'; the func_8003DE58 table index as an
   integer sum rather than an array ref; `*(s16 *)(p + 0x2E) * 170' as the
   plain constant.

   GATE: `ovlverify' over every real definition in the unit copy --
   4 names, 4 rows, every row `0 differing', exit status 0, and
   func_s66_800242D4 present in the name list by name.  `relocheck' was NOT
   run: it requires a built tree and this agent does not run `make'.

   DECLARATIONS
   extern s16 D_80024A70;
   extern s8 D_80024AE0[];
   extern u32 D_800814A0;
   extern u32 D_800814A8;
   extern s16 D_80083228;
   extern u8 *D_800E3D18;
   u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
   void func_800B8D64(s16, s16, s16);
   s32 func_800644B8(s32);
   UnkNode *func_s66_80024924(u8 *tmpl, s32 x, s32 y, s32 z, u8 *m, u8 *c, s16 k, u8 *d, s32 e);
   END DECLARATIONS
*/
void func_s66_800242D4(u8 *p, UnkVec *b)
{
    s32 i;
    u8 *sl;
    u8 *vv;
    u8 *cend;
    u8 *cyc;
    UnkNode *nn;
    s32 x;
    s32 y;
    s32 z;
    s16 off[3];
    s32 w[3];

    D_80024A70 += 1;
    switch (*(s16 *)(p + 0x28))
    {
    case 0:
        do
        {
            do
            {
                sl = *(u8 **)(*(u8 **)(p + 0x0) + 0xC);
            } while (0);
        } while (0);
        if ((*(u16 *)(sl + 0x14) & 0x8000) != 0 ||
            func_8003DE58(*(u8 **)(sl + 0x8), (UnkSlot *)sl, off, 0) != NULL)
        {
            vv = *(u8 **)(*(u8 **)(p + 0x0) + 0x8);
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)(vv + 0x2);
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)(vv + 0x6);
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)(vv + 0xA);
            if ((*(u16 *)(sl + 0x14) & 0x8000) == 0)
            {
                *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + (u16)off[0];
                *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + (u16)off[1];
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + (u16)off[2];
            }
            else
            {
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) - 0x20;
            }
        }
        if ((**(u16 **)(p + 0xC) & 0x80) != 0)
        {
            *(s16 *)(p + 0x2E) = 8;
            *(s16 *)(p + 0x30) = 9;
            ((u16 *)p)[0x14] = ((u16 *)p)[0x14] + 1;
        }
        break;
    case 1:
        if ((*(s16 *)(p + 0x30) -= 1) <= 0)
        {
            ((u16 *)p)[0x14] = ((u16 *)p)[0x14] + 1;
        }
        break;
    case 2:
        i = 0;
        cend = (u8 *)D_80024AE0;
        cyc = cend - 0x54;
        while (1)
        {
            x = *(s16 *)((u8 *)b + 0x2);
            y = *(s16 *)((u8 *)b + 0x6);
            z = *(s16 *)((u8 *)b + 0xA);
            vv = *(u8 **)(*(u8 **)(p + 0x4) + 0x8);
            w[0] = *(s32 *)(vv + 0x0);
            w[1] = *(s32 *)(vv + 0x4);
            w[2] = (*(s16 *)(p + 0x38) - 0x50) << 16;
            if (func_8003DE58(
                    *(u8 **)((((D_80083228 + *(s16 *)((u8 *)D_800814A8 + 0x2A) + 0x100) >> 7) &
                              0x1C) +
                             (s32)D_800E3D18),
                    *(UnkSlot **)(*(u8 **)(p + 0x4) + 0xC), off, 0) != NULL)
            {
                w[0] += off[0] << 16;
                w[1] += off[1] << 16;
                w[2] += off[2] << 16;
            }
            *(s32 *)((u8 *)b + 0x0) += (w[0] - *(s32 *)((u8 *)b + 0x0)) / *(s16 *)(p + 0x2E);
            *(s32 *)((u8 *)b + 0x4) += (w[1] - *(s32 *)((u8 *)b + 0x4)) / *(s16 *)(p + 0x2E);
            *(s32 *)((u8 *)b + 0x8) +=
                (w[2] - *(s32 *)((u8 *)b + 0x8)) / *(s16 *)(p + 0x2E) -
                (func_800644B8(*(s16 *)(p + 0x2E) * 170) << 7);
            nn = func_s66_80024924(*(u8 **)(p + 0x8), x, y, z, (u8 *)b, *(u8 **)(p + 0x10), 4,
                                   *(u8 **)(p + 0x14), i);
            if (nn != NULL)
            {
                *(UnkNode **)(p + 0x8) = nn;
                *(u8 **)(p + 0x14) = (u8 *)nn->unk_08;
            }
            if ((*(s16 *)(p + 0x2E) -= 1) <= 0)
            {
                *(s32 *)((u8 *)b + 0x0) = w[0];
                *(s32 *)((u8 *)b + 0x4) = w[1];
                *(s32 *)((u8 *)b + 0x8) = w[2];
                func_800B8D64(*(s16 *)((u8 *)b + 0x2), *(s16 *)((u8 *)b + 0x6),
                              *(s16 *)((u8 *)b + 0xA));
                *(u16 *)(p - 0x2) |= 0x8000;
                ((u16 *)p)[0x14] = ((u16 *)p)[0x14] + 1;
                D_800814A0 |= 0x8000;
                break;
            }
            *(u8 **)(p + 0x10) += 0xC;
            if (*(u8 **)(p + 0x10) >= cend)
            {
                *(u8 **)(p + 0x10) = cyc;
            }
            i++;
        }
        break;
    }
}
