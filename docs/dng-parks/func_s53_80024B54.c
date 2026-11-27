/* SOLVED -- 506 of 506 words, 0 ALIGNED DIFFERENCES, 0 differing under
   ovlverify, agent-h325, 2026-11-27.  The body below IS the landing; it is
   also in scratch/azure-dng/agent-h411/ovl_dng_s53.c with the full landing
   comment, which carries the mechanism in more detail than this file.  This
   park is kept only so its measured table is not lost; delete it once the
   body is integrated.  Previous states: agent-h194 at 507 w / 65 rows,
   agent-h322 at 506 w / 5 rows.

   WHAT CLOSED THE LAST 5 ROWS, both halves measured from h322's 5-row body:

       h322's park, as inherited                     506 w / 5 rows
       + `u8 *d0' FRESH local naming D_800DE5DC,
         first statement of case 0                   506 w / 4
       + the p+0xA read split off into a FRESH
         `s32 u' ABOVE the h0 statement, its store
         left below                                  506 w / 0   LANDED

   RETRACTED, AND h322's PROOF IS LEFT STANDING: a local on D_800DE5DC does
   NOT cost 2 words.  h322 recorded "every variant that names it in a local is
   508 w" and swept `g2' in three positions.  `g2' is case 4's local, so
   naming D_800DE5DC in it makes that pseudo live in TWO basic blocks;
   local-alloc then has no quantity for it and combine_regs' FIRST refusal
   fires -- "UREG is a pseudo-register that hasn't already been assigned a
   quantity number ... it is not local to this block or dies more than once"
   -- so the `(set (reg $a2) (reg g2))' argument copy gets no copy suggestion
   and survives into the output.  A FRESH local used only in case 0 stays a
   single-block quantity, combine_regs instead records
   qty_phys_copy_sugg[qty] |= $a2, local-alloc's find_free_reg takes copy
   suggestions before anything else, the lo_sum writes $a2 directly and the
   copy is gone.  IDENTICAL SOURCE SHAPE: 508 words through a reused
   multi-block local, 506 through a fresh one.  h322's figure was right about
   `g2' and wrong as a statement about the device.

   THE LUID ARGUMENT IS NOW MEASURED, AND IT IS NOT THE LUID TIE-BREAK.
   h322 marked its own version of this as inference.  sched.py --sched1 on
   case 0's block (insns 26..59) prints

       ready list at T-10: 50 31 37, now 50 37 31
       insn 37 has a greater potential hazard, now 37 50 31
       ready list at T-11: 50 31, now 50 31
       insn 31 has a greater potential hazard, now 31 50
       ready list at T-12: 50 28, now 50 28

   with 28 = high(D_800814A8), 31 = lw %lo(D_800814A8), 37 = lhu p+0xA,
   50 = high(D_800DE5DC).  schedule_select picks, inside a priority group, the
   insn with the LARGEST potential_hazard; potential_hazard is a function of
   the FUNCTION UNIT only, so two loads score EQUAL and the tie falls to
   whichever is earlier in the POST-SORT list -- which is the higher LUID.
   The ROM's emission 50, 28, 37, 31 therefore needs
   LUID(50) < LUID(28) < LUID(31) with LUID(37) < LUID(31).  A `high' and its
   own `lw' come from ONE C statement and cannot be separated, so the only way
   to get the p+0xA load between them is to make it its own statement: the
   source has SIX statements where h194's exhaustive sweep permuted FOUR, and
   no order of four can reach it.  sched2 reproduces sched1's order on this
   block (same picks, LUIDs renumbered to sched1's output), so sched1 is the
   deciding pass.

   MEASURED AND REJECTED by agent-h325, all 506 words, all from the 5-row base:
       `t' (case 1's local) reused for the split read        506 w / 6
       d0 present, p+0x10 store placed before the split      506 w / 9
       d0 present, h0 moved below both p stores              506 w / 8
       no d0, h0 moved below both p stores                   506 w / 8
       no d0 and no h0, the 0xF4 store written inline off
         D_800814A8 after both p stores                      506 w / 8
   So BOTH new locals had to be FRESH.  Third witness on this body for "a
   fresh local beats a reused one": h322 measured it for case 1's `t' (55
   against 57 / 63 / 64) and it holds twice more here.

   `s32 rand(void);' is REQUIRED and measured FREE: without it declcheck
   reports `implicit declaration of function rand' on this body, and with it
   all 8 bodies in the unit are still 0 differing.  h322's note that `rand'
   comes from common.h is wrong; it is now in the DECLARATIONS block below and
   92 other ovl_dng units already declare it.

   JUMP TABLE, RE-SETTLED BY STANDALONE COMPILE AFTER CASE 0 CHANGED.  This
   body owns jtbl_s53_80024008: 5 words, 5 cases, no pad, bound 5, minval 0,
   arms 0..4.  `tools/cdkgcc -O2 -G0 -S' emits the table as
   L37 L38 L42 L56 L70 and defines those labels at strictly ascending
   addresses in that same order, matching the ROM's
   .Ls53_80024BBC < 80024BF0 < 80024C7C < 800250E8 < 800252C0, so entry k is
   case k and the arm order is CORRECT.  Case 0 still falls through into
   case 1 and case 3's retire tail is still cross-joined with case 4's.

   KEPT FROM h322 AND STILL LOAD-BEARING: the `s16 ang' width (expand_divmod
   donates the lhs pseudo to the quotient only when the modes match, so a
   narrower `ang' keeps its single set and adjust_priority's boost; `s32 ang'
   is 23 rows), case 1's p+0xE store split through a fresh `s32 t', and case
   3's teardown pointer carried in `m'.  func_s53_80024494's prototype is NOT
   touched -- its third parameter's type comes from the landed sibling in this
   unit, and the partition (0 immediate, 0 opcode rows at the exact word
   count) had already proved it was never the fault.

   UNIT GATE, run on scratch/azure-dng/agent-h411/ovl_dng_s53.c: 8 definitions
   and 0 stubs, func_s53_80024B54 IS in the named set, names 8 == rows 8, all
   eight at `0 differing', my body 506/506.  The seven siblings are unmodified
   against committed csrc/ovl_dng_s53.c -- `diff' shows only this body and 12
   added declaration lines.  relcand: ok, 11 data symbols and 16 calls, 0
   mismatches.  declcheck --src: 0 warnings.  clang-format leaves the copy
   untouched.  `make' was never run and the permuter was never run.

DECLARATIONS
UnkNode *func_8003FD64(s32, void *);
extern u8 D_80083498[];
void func_s53_800240F0(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_8004491C(UnkNode *, u32);
extern u8 D_80045340[];
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
extern u32 D_800814A8;
extern u8 D_80082E80[];
extern s16 D_80083228;
extern u8 *D_800E3D18;
s32 func_800644B8(s32);
extern u32 D_800814A0;
UnkNode *func_8003FC64(s32);
void func_s53_80024918(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s53_80024700(u8 *p);
void func_s53_8002455C(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern u8 D_800DE938[];
void func_8003DB94(void *, void *, s32);
s32 func_80064584(s32);
void func_800478B8(u8 *);
extern u8 D_800DE5DC[];
s32 rand(void);
s32 func_80053EF0(s32);
void func_800A56E0(s32);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
extern u8 D_8006CCD8[];
extern u8 D_8006CCE8[];
s16 func_800BCAD0(u8 *);
s16 func_800A45D8(u16, u16, s32);
extern u16 D_80082E94;
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
void func_s53_80024B54(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s53_8002401C(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, s16 *out);
void func_s53_80024494(u8 *p, u8 *q, u32 r);
void func_s53_800249E4(u8 *a, UnkVec *b, UnkVec *c, s16 d, MATRIX m, SVECTOR r);
END DECLARATIONS
   D_80083460 is `extern Unk80083462 D_80083460;' in include/structs.h and is
   reached as `(u8 *)&D_80083460' the way csrc/ovl_dng_b08.c spells it;
   D_80083780 and D_800814A8 are already in include/structs.h too.
   parksplice drops 23 of the declarations above as already present in the
   unit, which is expected. */
void func_s53_80024B54(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    UnkVec loc;
    SVECTOR rot;
    MATRIX mtx;
    s16 out[4];
    UnkVec *q;
    u8 *r;
    u8 *w;
    u8 *m;
    u8 *g;
    u8 *h;
    u8 *h2;
    u8 *g2;
    u8 *h0;
    u8 *d0;
    s32 u;
    s16 ang;
    s32 n;
    s32 k;
    s32 i;
    s32 t;

    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        d0 = (u8 *)D_800DE5DC;
        u = *(u16 *)(p + 0xA);
        h0 = (u8 *)D_800814A8;
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0xA) = u + 1;
        *(s32 *)(h0 + 0xF4) = 0;
        func_s53_80024494(*(u8 **)p - 0x20, *(u8 **)(p + 0x4), (u32)d0);
        /* fallthrough */
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        h = (u8 *)D_800814A8;
        *(s16 *)(p + 0x18) = 0xA;
        *(s16 *)(h + 0xA6) = *(u16 *)(h + 0xA6) - 1;
        h[0xA8] = p[0x8];
        h2 = (u8 *)D_800814A8;
        t = *(u16 *)(h2 + 0x2A);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0xE) = t;
        if (func_80053EF0(4) != 2)
        {
            func_800A56E0(0x300);
        }
        else
        {
            func_800A56E0(0x4300);
        }
        break;
    case 2:
        *(s16 *)(p + 0x18) = *(u16 *)(p + 0x18) - 1;
        if (*(s16 *)(p + 0x18) > 0)
        {
            break;
        }
        ang = rand() % 0x1000;
        b->unk_00 = ((s32 *)D_80083780)[0];
        b->unk_04 = ((s32 *)D_80083780)[1];
        b->unk_08 = (*(s16 *)(D_800814A8 + 0x88) - 0x50) << 16;
        r = D_80082E80;
        i = ((D_80083228 + *(s16 *)(D_800814A8 + 0x2A) + 0x100) >> 9) & 7;
        if (func_8003DE58(((u8 **)D_800E3D18)[i], (UnkSlot *)r, out, 0) != 0)
        {
            b->unk_00 += out[0] << 16;
            b->unk_04 += out[1] << 16;
            b->unk_08 += out[2] << 16;
        }
        n = func_800A05A4((u8 *)D_800814A8, r[0x24], r[0x25], *(s16 *)(D_800814A8 + 0x2A), 8);
        *(s32 *)(p + 0x14) = n;
        if (n != 0)
        {
            q = *(UnkVec **)((u8 *)n - 0x18);
        }
        else
        {
            q = &loc;
            *(s16 *)((u8 *)q + 0x2) = (r[0x24] * 0x40) + 0x20;
            *(s16 *)((u8 *)q + 0x6) = (r[0x25] * 0x40) + 0x20;
            for (k = 0; k < 8; k++)
            {
                *(s16 *)((u8 *)q + 0x2) =
                    *(u16 *)((u8 *)q + 0x2) + (((s16 *)D_8006CCD8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x40);
                *(s16 *)((u8 *)q + 0x6) =
                    *(u16 *)((u8 *)q + 0x6) + (((s16 *)D_8006CCE8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x40);
                *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                *(s16 *)((u8 *)q + 0xA) = func_800BCAD0((u8 *)q);
                if (*(s16 *)((u8 *)q + 0xA) > 0x200)
                {
                    *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                }
                if (func_800A45D8(*(u16 *)((u8 *)q + 0x2), *(u16 *)((u8 *)q + 0x6),
                                  *(s16 *)((u8 *)q + 0xA)) != 0)
                {
                    *(s16 *)((u8 *)q + 0x2) =
                        *(u16 *)((u8 *)q + 0x2) - (((s16 *)D_8006CCD8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x20);
                    *(s16 *)((u8 *)q + 0x6) =
                        *(u16 *)((u8 *)q + 0x6) - (((s16 *)D_8006CCE8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x20);
                    *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                    *(s16 *)((u8 *)q + 0xA) = func_800BCAD0((u8 *)q);
                    if (*(s16 *)((u8 *)q + 0xA) > 0x200)
                    {
                        *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                    }
                    break;
                }
            }
        }
        func_s53_8002401C(*(s16 *)((u8 *)b + 0x2), *(s16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA),
                          *(s16 *)((u8 *)q + 0x2), *(s16 *)((u8 *)q + 0x6),
                          *(s16 *)((u8 *)q + 0xA), (s16 *)&rot);
        RotMatrix(&rot, &mtx);
        func_s53_800249E4(p, b, q, ang, mtx, rot);
        func_s53_800249E4(p, b, q, ang + 0x555, mtx, rot);
        func_s53_800249E4(p, b, q, ang + 0xAAA, mtx, rot);
        *(s16 *)(p + 0x18) = 0x18;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 3:
        if (*(u8 **)(p + 0x14) != NULL)
        {
            *(u32 *)(*(u8 **)(p + 0x14) + 0x1C) |= 0x10000000;
            m = *(u8 **)(*(u8 **)(p + 0x14) - 0x14);
            if (*(s16 *)(p + 0x18) >= 0xC)
            {
                m[0xC] += 8;
                m[0xD] -= 8;
                m[0xE] -= 8;
                if (m[0xC] > 0xE0)
                {
                    m[0xC] = 0xE0;
                }
                if (m[0xD] < 0x20)
                {
                    m[0xD] = 0x20;
                }
                if (m[0xE] < 0x20)
                {
                    m[0xE] = 0x20;
                }
            }
            else
            {
                m[0xC] -= 8;
                m[0xD] += 8;
                m[0xE] += 8;
                if (m[0xC] < 0x80)
                {
                    m[0xC] = 0x80;
                }
                if (m[0xD] > 0x80)
                {
                    m[0xD] = 0x80;
                }
                if (m[0xE] > 0x80)
                {
                    m[0xE] = 0x80;
                }
            }
        }
        if ((D_80082E94 & 0x8000) == 0)
        {
            *(s16 *)(p + 0x18) = *(u16 *)(p + 0x18) - 1;
            if (*(s16 *)(p + 0x18) >= 0)
            {
                break;
            }
        }
        if (*(s32 *)(p + 0x14) != 0)
        {
            func_8009CE1C(*(u8 **)(p + 0x14), 0xA, p[0x9], 9,
                          (*(u16 *)(p + 0xE) << 9) + 0x800, (u32) * (u8 **)p, 1);
            w = *(u8 **)(p + 0x14);
            *(u32 *)(w + 0x1C) &= 0xEFFFFFFF;
            m = *(u8 **)(w - 0x14);
            *(u32 *)(m + 0xC) = 0x808080;
        }
        if (*(s16 *)(p + 0x1A) != 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            break;
        }
        g = (u8 *)&D_80083460;
        *(u16 *)(g + 0xA) -= 1;
        *(u32 *)(g + 0xC) = 0;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        return;
    case 4:
        if (*(s16 *)(p + 0x1A) != 0)
        {
            break;
        }
        g2 = (u8 *)&D_80083460;
        *(u16 *)(g2 + 0xA) -= 1;
        *(u32 *)(g2 + 0xC) = 0;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        return;
    }
    *(s16 *)(p + 0x1A) = 0;
}
