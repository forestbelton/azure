#include "common.h"

s32 rand(void);
void func_800478B8(u8 *);
s32 func_8004491C(UnkNode *, u32);
extern u8 D_80045340[];

s32 func_800A4688s(u16, u16, s16, s16, s32) __asm__("func_800A4688");
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u8 D_800DEB70[];
extern u8 D_800DEBD8[];
extern u8 D_800DEC00[];
extern u8 D_800DEC28[];
UnkNode *func_8003FD64(s32, void *);
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A56E0(s32);
s32 func_800BCB04(u16, u16, s16);
void func_800DBA90(u8 *);
void func_s05_80024D44(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s05_80024E98(u8 *p, UnkVec *b, u8 *c, u8 *d);
/* 842 words, 0 differing.  THE LAST FOUR ROWS WERE A jump2 CROSS-JUMP SUFFIX,
   AND NO SCHEDULING LEVER CAN REACH ONE.  `jump_optimize' (toplev.c:3690) runs
   AFTER `schedule_insns' (:3661), so an insn that `find_cross_jump' merges is
   placed after both schedulers and both allocators have finished: it stays
   where the second arm's copy sat, immediately before the join label.  In this
   body's `.sched2' OUTPUT both arms still carry their own store, so there is no
   ready list for the merged store -- at sched2 time it does not exist.  That is
   why 40 cancelled pairs, two register ties, four asm placements, 218
   relocation probes and a 6281-iteration permuter run all measured inert
   against these four rows: every one of them varies something an earlier pass
   can act on.

   THE DIAGNOSTIC, AND IT IS CHEAP: READ THE TARGET'S CROSS-JUMP LABEL
   ADDRESSES OFF THE LISTING.  A cross-jump label sits at the START of the
   merged suffix, so the label tells you which insns are inside it.
   `.Ls05_80024744' is target word 458, the `lh', with the store at 459 AFTER
   it -- so the target's first site has NO merged suffix and its store is an
   ordinary join-block insn sched2 was free to order.  `.Ls05_80024764' is
   target word 466, with the store at 468 -- exactly ONE merged insn.  The park
   body merged one insn at the first site and TWO at the second, and that
   length difference WAS the residue.

   So the fix is to change the SUFFIX LENGTH from the source, not to spell
   against the schedule: factor the store out of the arms while leaving the
   arithmetic inside them.  `u' is free as the carrier because it is dead
   between the first store and its reassignment, and the carrier name is the
   whole value -- `j' measures 9 rows here, `i' 19 and `m' 80.  A ternary is
   exactly inert, because gcc folds `*p = c ? a : b' back into the two-arm
   store form.  And the second site pays ONLY in the spelling that keeps the
   addition inside the arms: moving it out destroys the merge and sched2 then
   orders the join block wrongly (842/3 against 842/0).  The AMOUNT factored
   out is the lever, not the factoring.

   Two instruction-free devices are load-bearing and were re-priced on this
   landed body: removing the pure-input asm is 842/172, and removing the
   depth-2 `do { } while (0)' around the clamp is 842/43 (as is moving it to
   depth 1).  */
void func_s05_8002401C(u8 *p, UnkVec *b, u8 *c);

void func_s05_8002401C(u8 *p, UnkVec *b, u8 *c)
{
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q;
    u8 *e;
    UnkNode *n;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 r;
    s32 u;
    s32 x;
    s32 tx;
    s32 ty;
    s32 ax;
    s32 ay;
    UnkVec v;
    s16 out[4];
    u8 rec[0x20];
    SVECTOR vec;

    s = *(u8 **)(p + 0x0);
    o = *(u8 **)(s - 0x14);
    w = s - 0x20;
    k = (*(u16 *)(s + 0x2A) >> 9) & 7;
    tx = D_8006CCD8[k];
    ty = D_8006CCE8[k];
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (func_8003DE58(*(u8 **)(*(u8 **)(w + 0xC) + 0x8), (UnkSlot *)*(u8 **)(w + 0xC), out,
                          0) == 0)
        {
            out[0] = out[1] = 0;
            out[2] = ((*(u16 *)(o + 0x14) & 0x8000) != 0) ? -0x30 : 0;
        }
        b->unk_00 = *(s32 *)(*(u8 **)(w + 0x8) + 0x0) + (out[0] << 16);
        b->unk_04 = *(s32 *)(*(u8 **)(w + 0x8) + 0x4) + (out[1] << 16);
        b->unk_08 = *(s32 *)(*(u8 **)(w + 0x8) + 0x8) + (out[2] << 16);
        n = (UnkNode *)(p - 0x20);
        func_8004491C(n, (u32)D_80045340);
        *(s16 *)(c + 0x1C) = *(s16 *)(c + 0x1E) = 0x1000;
        *(u8 **)(c + 0x0) = D_800DEBD8;
        *(s32 *)(c + 0x8) = *(s32 *)(D_800DEBD8 + 0x4);
        *(s32 *)(c + 0xC) = 0x808080;
        *(u16 *)(c + 0x14) |= 0xC;
        *(u8 *)(c + 0x4) = 0;
        *(u8 *)(c + 0x5) = 0;
        *(s16 *)(c + 0x10) = 0x20;
        *(s32 *)(s + 0x60) = func_800A05A4(s, *(u8 *)(o + 0x24), *(u8 *)(o + 0x25),
                                           *(s16 *)(s + 0x2A), (s16)func_800A3820(5));
        if (*(s32 *)(s + 0x60) == 0)
        {
            ax = ay = m = 0;
            while (m < func_800A3820(5))
            {
                x = (*(u8 *)(o + 0x24) + ax) * 64 + 0x20;
                k = (*(u8 *)(o + 0x25) + ay) * 64 + 0x20;
                if ((s16)func_800A4688s(x, k, (s16)func_800BCB04(x, k, -0x400),
                                        *(s16 *)(s + 0x2A), *(s32 *)(s + 0x60)) != 0)
                {
                    __asm__("" ::"r"(k));
                    break;
                }
                ay += ty;
                m++;
                ax += tx;
            }
            *(u8 *)(s + 0x72) = *(u8 *)(o + 0x24) + tx * m;
            *(u8 *)(s + 0x73) = *(u8 *)(o + 0x25) + ty * m;
        }
        else
        {
            n = (UnkNode *)(*(u8 **)(s + 0x60) - 0x20);
            q = (u8 *)n->unk_0C;
            if ((*(u16 *)(q + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                func_8009CE1C(*(u8 **)(s + 0x60), 8, *(u8 *)(p + 0x9), 2, *(s16 *)(s + 0x2A),
                              (u32)s, 2);
                *(s16 *)(p + 0xA) = 4;
                break;
            }
            *(u8 *)(s + 0x72) = *(u8 *)(q + 0x24);
            *(u8 *)(s + 0x73) = *(u8 *)(q + 0x25);
        }
        *(s16 *)((u8 *)&v + 0x2) = *(s8 *)(s + 0x72) * 0x40 + 0x20;
        *(s16 *)((u8 *)&v + 0x6) = *(s8 *)(s + 0x73) * 0x40 + 0x20;
        if (*(s32 *)(s + 0x60) == 0)
        {
            *(s16 *)((u8 *)&v + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)&v + 0x2), *(u16 *)((u8 *)&v + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)&v + 0xA) >= 0x200)
            {
                *(s16 *)((u8 *)&v + 0xA) = *(u16 *)(*(u8 **)(w + 0x8) + 0xA);
            }
            *(s16 *)((u8 *)&v + 0xA) = *(u16 *)((u8 *)&v + 0xA) - 0x30;
        }
        else
        {
            *(s16 *)((u8 *)&v + 0xA) = *(u16 *)((u8 *)n->unk_08 + 0xA) - 0x28;
        }
        x = *(s16 *)((u8 *)&v + 0x2) - *(s16 *)((u8 *)b + 0x2);
        k = *(s16 *)((u8 *)&v + 0x6) - *(s16 *)((u8 *)b + 0x6);
        m = __builtin_abs(x);
        r = __builtin_abs(k);
        if (m < r)
        {
            m = r;
        }
        *(s16 *)(p + 0x50) = 0;
        for (r = 0; r < (m << 16); r += 0xD6666)
        {
            *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) + 1;
        }
        m = 0;
        for (i = 1; i <= *(s16 *)(p + 0x50); i++)
        {
            m += i;
        }
        *(s32 *)(p + 0x44) = ((x << 16) - tx * 0x66666 * *(s16 *)(p + 0x50)) / m;
        *(s32 *)(p + 0x48) = ((k << 16) - ty * 0x66666 * *(s16 *)(p + 0x50)) / m;
        *(s32 *)(p + 0x4C) = (v.unk_08 - b->unk_08) / m;
        b->unk_0C = tx * 0x66666 + *(s16 *)(p + 0x50) * *(s32 *)(p + 0x44);
        b->unk_10 = ty * 0x66666 + *(s16 *)(p + 0x50) * *(s32 *)(p + 0x48);
        b->unk_14 = *(s16 *)(p + 0x50) * *(s32 *)(p + 0x4C);
        *(s16 *)(p + 0x52) = *(u16 *)(p + 0x50);
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
        for (x = 0x14; x >= 0; x--)
        {
            n = func_8003FD64(0x312, D_80083498);
            if (n != NULL)
            {
                q = (u8 *)n->unk_0C;
                n->unk_10 = (u32)func_s05_80024D44;
                vec.vx = -(rand() & 0x1FF);
                vec.vy = vec.vz = 0;
                *(u8 **)(rec + 0x0) = (u8 *)&vec;
                *(u8 **)(rec + 0x4) = (u8 *)&vec;
                j = *(s16 *)(p + 0x52) - *(s16 *)(p + 0x50);
                k = 0x300 - j * 32 - j * 8;
                e = (u8 *)n + 0x20;
                do
                {
                    do
                    {
                        if (k < 0x40)
                        {
                            k = 0x40;
                        }
                    } while (0);
                } while (0);
                *(s16 *)(rec + 0x8) = (rand() & 0xFF) - 0x80;
                *(s16 *)(rec + 0xC) = (rand() & 0xFF) - 0x80;
                r = *(s16 *)(rec + 0x8);
                if (r <= 0)
                {
                    u = r - k;
                }
                else
                {
                    u = r + k;
                }
                *(s16 *)(rec + 0x8) = u;
                r = *(s16 *)(rec + 0xC);
                u = *(s16 *)(s + 0x2A);
                if (r <= 0)
                {
                    u = r + (u - k);
                }
                else
                {
                    u = r + (k + u);
                }
                *(s16 *)(rec + 0xC) = u;
                *(s16 *)(rec + 0x10) = 0;
                *(s16 *)(rec + 0x12) = 0;
                *(s16 *)(rec + 0x14) = 0;
                *(s16 *)(rec + 0x18) = 1;
                *(s16 *)(rec + 0x1A) = 0;
                func_800DBA90(rec);
                *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x0) += (vec.vx << 12) + (tx << 21);
                *(s32 *)((u8 *)n->unk_08 + 0x4) += (vec.vy << 12) + (ty << 21);
                *(s32 *)((u8 *)n->unk_08 + 0x8) += vec.vz << 12;
                *(s32 *)((u8 *)n->unk_08 + 0xC) = b->unk_0C >> 3;
                *(s32 *)((u8 *)n->unk_08 + 0x10) = b->unk_10 >> 3;
                *(s32 *)((u8 *)n->unk_08 + 0x14) = b->unk_14 >> 3;
                *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x800;
                *(s16 *)(q + 0x10) = 0x60;
                *(u8 **)(q + 0x0) = D_800DEC28;
                *(u16 *)(q + 0x14) |= 0xC;
                *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                *(u8 *)(q + 0x4) = 0;
                *(u8 *)(q + 0x5) = 0;
                *(s32 *)(q + 0xC) = 0x808080;
                *(u8 **)(e + 0x0) = p;
                *(s16 *)(e + 0x48) = rand() & 3;
                *(s16 *)(e + 0x4C) = 0;
            }
        }
        b->unk_0C -= *(s32 *)(p + 0x44);
        b->unk_10 -= *(s32 *)(p + 0x48);
        b->unk_14 -= *(s32 *)(p + 0x4C);
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        b->unk_08 += b->unk_14;
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(u16 *)(c + 0x14) &= 0x9FFF;
            *(u8 **)(c + 0x0) = D_800DEC00;
            *(s32 *)(c + 0x8) = *(s32 *)(D_800DEC00 + 0x4);
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
        }
        *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 1;
        if ((*(s16 *)((u8 *)b + 0x2) / 0x40 == *(s8 *)(s + 0x72) &&
             *(s16 *)((u8 *)b + 0x6) / 0x40 == *(s8 *)(s + 0x73) && *(s16 *)(p + 0x50) < 0) ||
            *(s16 *)(p + 0x50) < -0x20)
        {
            if (*(s32 *)(s + 0x60) == 0)
            {
                *(s16 *)(p + 0xA) = 3;
                break;
            }
            *(u8 **)(c + 0x0) = D_800DEB70;
            *(s32 *)(c + 0x8) = *(s32 *)(D_800DEB70 + 0x4);
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
            *(s32 *)(c + 0xC) = 0xC0C0C0;
            *(s16 *)(c + 0x10) = 0x20;
            *(s16 *)((u8 *)b + 0x2) = *(s8 *)(s + 0x72) * 0x40 + 0x20;
            *(s16 *)((u8 *)b + 0x6) = *(s8 *)(s + 0x73) * 0x40 + 0x20;
            b->unk_0C = b->unk_10 = b->unk_14 = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 2:
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) == 0)
        {
            break;
        }
        if (*(s32 *)(s + 0x60) != 0)
        {
            func_8009CE1C(*(u8 **)(s + 0x60), 0xA, *(u8 *)(p + 0x9), 2, *(s16 *)(s + 0x2A), (u32)s,
                          2);
            for (x = 0x50; x >= 0; x--)
            {
                n = func_8003FD64(0x312, D_80083498);
                if (n != NULL)
                {
                    q = (u8 *)n->unk_0C;
                    n->unk_10 = (u32)func_s05_80024E98;
                    *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00 + (((rand() & 0x3FF) - 0x1FF) << 13);
                    *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04 + (((rand() & 0x3FF) - 0x1FF) << 13);
                    *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08 + (((rand() & 0x3FF) - 0x1FF) << 12);
                    *(s32 *)((u8 *)n->unk_08 + 0xC) =
                        (b->unk_00 - *(s32 *)((u8 *)n->unk_08 + 0x0)) >> 3;
                    *(s32 *)((u8 *)n->unk_08 + 0x10) =
                        (b->unk_04 - *(s32 *)((u8 *)n->unk_08 + 0x4)) >> 3;
                    *(s32 *)((u8 *)n->unk_08 + 0x14) = -((rand() & 0x3FF) << 9);
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x800;
                    *(s16 *)(q + 0x10) = 0x20;
                    *(u8 **)(q + 0x0) = D_800DEC28;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(s32 *)(q + 0xC) = 0x808080;
                    e = (u8 *)n + 0x20;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = rand() & 3;
                }
            }
        }
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 3:
        *(s32 *)(c + 0xC) += 0xFFEFEFF0;
        if (*(u8 *)(c + 0xC) == 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 4:
        if ((*(s32 *)(p + 0xC) & 0x8000) != 0)
        {
            *(s32 *)(p + 0xC) &= 0xFFFF7FFF;
        }
        else
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}

/* The smoke node's per-frame step, installed as the +0x10 step by
   func_s05_8002401C's case-1 spawn loop (still an INCLUDE_ASM, parked at
   docs/dng-parks/func_s05_8002401C.c), so the four-argument signature comes
   from that call site and the fourth argument is unused here. Raises bit
   0x8000 in the WORD at +0xC of the record at the actor's +0x0, advances the
   caller's vector by its own velocity half, then runs a two-case compare
   chain on +0x4C: state 0 counts the +0x48 timer down and re-registers the
   renderable through func_8004491C when it expires, state 1 hands the
   renderable to func_800478B8, clears its +0x4/+0x5 once +0x14 reports
   0x6000, and fades its +0xC/+0xD/+0xE colour bytes by a fresh
   (rand() & 0xF) + 9 until the red byte would pass that step, at which point
   it clears the colour word and retires. 85 words, 0 differing. 1-member
   family (dngfam). func_80069EF8 is rand out of splat/common_syms.txt.

   LANDED ON THE FIRST COMPILE off csrc/ovl_dng_s12.c func_s12_80024850
   (dngtwin 0.864, +6 words). The twin's shape carried whole: the two-case
   compare chain, the `*(s16 *)(p + 0x48) = *(u16 *)(p + 0x48) - 1' idiom,
   the `<= 0' guard spelled through the stored halfword, the retire pair and
   the chained colour fade. Deltas from it: the flag is a word at +0xC where
   the twin raises a halfword at +0x52, there is no +0x14 velocity decay, and
   the fade step is a fresh random value rather than the actor's +0x4A byte,
   which is why it needs a local.

   TWO OF THE TWIN'S FACTS RE-PRICED ON THIS BODY, since a first-compile
   landing measures nothing by itself:

   * THE COLOUR FADE MUST BE ONE CHAINED ASSIGNMENT, and the twin's figure
     reproduces to the digit. Written as three statements
     (`c[0xE] -= k; c[0xD] = c[0xE]; c[0xC] = c[0xE];') it is 86 words / 3
     aligned differences, the extra word a `move v1,v0' the chained form does
     not need. Chained, the stores come out +0xE, +0xD, +0xC, which is a
     chained assignment's right-to-left order.
   * THE COMPARE'S OPERAND ORDER IS **NOT MEASURABLE** HERE, not free. The
     twin prices `*(u8 *)(c + 0xC) <= *(s16 *)(p + 0x4A)' against the
     reversed spelling at 2 aligned differences; on this relink
     `k >= *(u8 *)(c + 0xC)' measures 85 words / 0 differing, because fold
     canonicalises `>=' into `<=' with the operands swapped and the two
     spellings are literally the same tree. Do not record this as free. */
void func_s05_80024D44(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 k;

    *(s32 *)(*(u8 **)p + 0xC) |= 0x8000;
    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    b->unk_08 += b->unk_14;
    switch (*(s16 *)(p + 0x4C))
    {
    case 0:
        *(s16 *)(p + 0x48) = *(u16 *)(p + 0x48) - 1;
        if (*(s16 *)(p + 0x48) <= 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(p + 0x4C) = *(u16 *)(p + 0x4C) + 1;
        }
        break;
    case 1:
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
        }
        k = (rand() & 0xF) + 9;
        if (*(u8 *)(c + 0xC) <= k)
        {
            *(s32 *)(c + 0xC) = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        else
        {
            *(u8 *)(c + 0xC) = *(u8 *)(c + 0xD) = *(u8 *)(c + 0xE) -= k;
        }
        break;
    }
}

/* The heavier variant of the step above, installed as the +0x10 step by
   func_s05_8002401C's case-2 spawn loop. Same +0xC flag, then it advances
   the caller's vector and damps the two horizontal velocity words by an
   eighth while pulling the vertical one down by 0x4000 plus a random
   multiple of four; the whole tail from the +0x4C compare chain down is the
   body above verbatim with the fade step at (rand() & 0xF) + 4 instead of
   + 9. 101 words, 0 differing. 1-member family (dngfam).

   Written off csrc/ovl_dng_s12.c func_s12_80024850 (dngtwin 0.760, 10 words
   shorter than this one) and off the body above, which landed first. It
   compiled at 101 words / 3 aligned differences first time, and ONE spelling
   closed it:

   THE VERTICAL PULL MUST BE A COMPOUND SUBTRACTION OF THE WHOLE TERM:
     b->unk_14 -= 0x4000 + (rand() << 2);              101 words / 0
     b->unk_14 = b->unk_14 - 0x4000 - (rand() << 2);   101 words / 3
   The three rows are `lw'/`sll'/`addiu' transposed and the `addiu -0x4000'
   landing on the random term instead of on the loaded word. fold's
   `split_tree' (scratch/gcc-src/cdk-gcc-b18/fold-const.c:991, caller at
   4201) is the mechanism and it fires on BOTH spellings -- the difference is
   which side it splits. For `(a - C) - r' it splits arg0, finds the constant
   second under a MINUS, negates it and rebuilds `var - (arg1 - con)', i.e.
   `a - (r + C)'. For `a - (C + r)' it splits arg1 instead, finds the
   constant FIRST under a PLUS, and rebuilds `fold(arg0 - con) - var', i.e.
   `(a - C) - r' -- the form the target emits. So the compound operator is
   not cosmetic here: it is what puts the constant on the splittable side.

   NOT RE-PRICED on this body: the chained colour fade and the compare's
   operand order. Both are the body above's measurements and the tail is
   byte-identical between the two, so they carry by construction rather than
   by evidence. */
void func_s05_80024E98(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 k;

    *(s32 *)(*(u8 **)p + 0xC) |= 0x8000;
    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    b->unk_08 += b->unk_14;
    b->unk_0C -= b->unk_0C >> 3;
    b->unk_10 -= b->unk_10 >> 3;
    b->unk_14 -= 0x4000 + (rand() << 2);
    switch (*(s16 *)(p + 0x4C))
    {
    case 0:
        *(s16 *)(p + 0x48) = *(u16 *)(p + 0x48) - 1;
        if (*(s16 *)(p + 0x48) <= 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(p + 0x4C) = *(u16 *)(p + 0x4C) + 1;
        }
        break;
    case 1:
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
        }
        k = (rand() & 0xF) + 4;
        if (*(u8 *)(c + 0xC) <= k)
        {
            *(s32 *)(c + 0xC) = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        else
        {
            *(u8 *)(c + 0xC) = *(u8 *)(c + 0xD) = *(u8 *)(c + 0xE) -= k;
        }
        break;
    }
}
