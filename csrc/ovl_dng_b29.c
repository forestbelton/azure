#include "common.h"

s32 rand(void);

extern Unk80083462 D_80083460;
extern u8 D_80176480[];
u8 *func_800A04F0_r(u8 *p, s32 x, s32 y, s16 dir) __asm__("func_800A04F0");
s16 func_800A0134(u8 *a, u8 *b);
s16 func_800A2CB8(u8 *a, u8 *b);
s32 func_800A2B5C(void *d);
s32 func_800C7930(u8 *a, u8 *b, s16 c, s32 e);
void func_80047784(u8 *p, s32 b, s32 c);
u8 *func_8009C93C(u8 *a, u8 *b, s32 ang, u16 dist, u8 *e);

extern s16 D_80083228;
extern u8 D_80176460[];
extern u8 D_80176470[];
s32 func_800AC82C();
s32 func_800AD9B4(u8 *, u8 *);
void func_80047784(u8 *, s32, s32);

extern u16 D_80083462;
s32 func_800A2BDC(u8 *);
void func_800A9A0C(u8 *);
s16 func_800ADDA0(void *, void *, u8 *, s16, s16, s32);
void func_b29_801718B4(u8 *, void *, void *, u8 *);

s32 func_800AC010();

s32 func_800AB378();
s32 func_800AD9B4();

s32 func_800AC7EC();

s32 func_800ACE34();

s32 func_800AC5C8();

s32 func_800AC480();

s32 func_800ABDBC();
void func_b29_80171094();

s32 func_800AB778();

void func_8009A3D0(s32, s32, s32);
s32 func_800A0818(s16, s16, s16, s16, u16 *);
s32 func_8009A8C0(u32, u8 *, u8 *, s16);
void func_8009A21C(s32, s32, s32);
extern void (*D_80173CEC[])(u8 *, UnkVec *, u8 *, u8 *);
extern void (*D_80174198[])(u8 *, UnkVec *, u8 *, u8 *);
s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
s32 func_8009A8C0(u32 f, u8 *c, u8 *d, s16 y);
void func_8009A3D0(s32 x, s32 y, s32 f);
void func_8009A21C(s32 a, s32 b, s32 c);
typedef struct UnkDngRoom2970
{
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 pad_0E[0x6];
} UnkDngRoom2970;
s32 func_800A19E4(s32 a, u8 *b, s16 c, s16 d, u8 *out);
u8 *func_800A02AC(u8 *p, u16 x, u16 y);
u16 func_800A6D30(void);
s16 func_8009FD7C(s16 x1, s16 y1, s16 x2, s16 y2);
s16 func_8009A540(s32 a, s32 x, s32 y, s16 z);
s32 func_800A0E6C(u8 *b, s16 f, u8 *c, u8 *d);
s32 func_8009A180(u8 *a, u8 *b);
s16 func_800BCB04h(s32, s32, s16) __asm__("func_800BCB04");
s32 func_b29_80171FFC(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s16 D_8006CD00[];
extern u8 D_80082E80[];
extern u8 D_80083498[];
extern u8 D_801764B8[];
/* 150 words, 0 differing.  THE ONE SPELLING FACT: `j = i * 2' is computed at
   the TOP OF THE LOOP BODY, above the exit test, not after the loop.  In the
   loop block it is a quantity of its own (combine_regs cannot merge it into
   the post-loop index chain's $v0) so it takes $a2, AND it precedes the
   `beqz', so fill_simple_delay_slots' backward scan lifts it into the exit
   branch's delay slot.  The same product hoisted AFTER the loop is 4 rows;
   `(i + j) * 4' instead of `(j + i) * 4' is 1 row; `off = i * 0xC' hoisted
   post-loop is 16 and `s = base + i * 0xC' is 7.  Also keep `r[0x24] = b'
   FIRST of the four slot stores -- allocno_compare gives `b' 2 refs / 19
   insns against `m's 4 / 96, and b41's 0x25 / 0x2C / 0x24 order costs 9 rows
   ($s5/$s6 exchanged) even with the hoist in place.  */
UnkNode *func_8003FD64(s32, void *);
s32 func_800A9C18(UnkNode *, UnkVec *, u8 *, s16);
u8 *func_b29_80170890(s16 a, u16 b, u16 c, s16 d);
s32 func_8003F270(void);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A94A0(u8 *, u8 *, s32, u8 *);
void func_800BB044(u8 *);
UnkNode *func_b29_80175858(u8 *p, UnkVec *b, u8 *c);
void func_b29_80172FC0(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_800A44E0(u16, u16, s16, u32);
u8 *func_8009B4B0(u8 *, u16, u16);
extern u16 D_80082EA4;
extern UnkDngRoom2970 D_800E2970_s[] __asm__("D_800E2970");

s32 func_800AB464();

void func_800A4ACC(u8 *p);
s32 func_800AB1C0(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_800AD594(u8 *p, s32 a);

s32 func_800AB538();

extern u8 D_80176478[];
s32 func_800A2C34(u8 *);
void func_800A9A04(u8 *);
void func_800AA258(u8 *, void *, u8 *, u8 *);
s32 func_800AA6B4(u8 *, UnkVec *, u8 *, u8 *);
void func_800AA888(u8 *, void *, u8 *, u8 *);
void func_b29_80174520(u8 *p, u8 *b, u8 *c, u8 *d);

extern u8 D_801764B0[];
void func_800A2B04(UnkVec *, s32, s32);
void func_800AAA54(u8 *, UnkVec *, u8 *, u8 *);
void func_800AD4D0(u8 *);
extern u8 D_801764A0[];
s32 func_80042900(s8 *, s8);
void func_80042B68(s8 *, s8);
s16 func_8009FD40(u8 *, u8 *);
void func_800AA79C(u8 *, void *, u8 *, u8 *);
UnkNode *func_b29_80175060(u8 *p, UnkVec *b);
s32 func_8009A66C(u32, u8 *, u8 *, s16);

s32 func_800C77D0(void *, u8 *, s16, s32);
void func_b29_801718B4(u8 *p, void *b, void *c, u8 *d);
void *func_800990FC(void);
void *func_80099734(u8 *, u8 *);
void *func_80099194(u8 *, u8 *);
u8 *func_80099290(u8 *);
s32 func_800A5720(void *);
extern u8 D_800E1F65[];
extern u8 D_800E1F7B[];
extern u8 D_800E1F93[];
extern u8 D_800E1FB9[];
extern u8 D_800E1FD2[];
extern u8 D_800E1FEA[];
extern u8 D_8017088C_str[] __asm__("D_b29_8017088C");
extern u8 D_80045340[];
UnkNode *func_8003FC64(s32);
void func_b29_801751C4(u8 *e, UnkVec *b, u8 *r);
extern u8 D_80176468[];
extern u8 D_801764A8[];
s32 func_800AA924(u8 *p, void *b, u8 *c, u8 *t);
s32 func_800AAB10(u8 *p, void *b, u8 *c, u8 *d);
void func_800AAF00(u8 *a, UnkVec *b, u8 *c, s32 t, void (*h)());
s16 func_800A1C58(u8 *p);
s16 func_8009FB34(u16 x, u16 y);
void func_b29_801716D8();
s32 func_b29_80172438(u8 *, UnkVec *, u8 *, u8 *);
void func_b29_801721C0(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b29_8017272C(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b29_8017283C(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b29_8017294C(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_b29_80172A5C(u8 *a, void *b, void *c, s32 d);

void func_b29_80175480(u8 *e, UnkVec *b, u8 *r);

extern u8 *D_800E3D7C;
s16 func_800A48F0(s8 *p, s8 kind, s8 c);
extern u32 D_800814A0;
void func_800478B8(u8 *);
s32 func_80064584(s32);
s32 func_800644B8(s32);
extern u8 D_80176498[];
extern u8 D_800DEA68[];
void func_8003DB94(void *, void *, s32);
extern u8 D_800DDC40[];
u8 *func_8003DE58(u8 *, u8 *, void *, s16);
extern s32 D_8008346C;
s32 func_800A56E0(s32);
UnkNode *func_b29_80175D04(u8 *p, UnkVec *b, u8 *c);
UnkNode *func_b29_80175F60(u8 *p, UnkVec *b, u8 *c);
void func_b29_801762A4(s16 f, u8 *p);

s32 func_b29_80176258(u8 *d);
void func_b29_801763CC(s16 f, u8 *p);
void func_b29_80176330(s16 f, u8 *p);
UnkNode *func_b29_80175AF4(u8 *p, UnkVec *b, u8 *c);
s32 func_b29_801761AC(u8 *p);
s32 func_800AA36C(u8 *, void *, u8 *, u8 *);
void func_b29_80170AE8(u8 *p, UnkVec *v, u8 *c, u8 *t);
extern s16 D_8008346A;
void func_800A2FE0(u8 *p);
void func_800A32A4(u8 *);
UnkNode *func_800B8228(u32 x, u32 y, u32 z, u8 *d);
void func_800ACF88(u8 *);
void func_8009A028(u8 *);
extern u8 D_80176488[];
u8 *func_8009C12C(u8 *p, u8 *q, s16 ang, s16 k);
UnkNode *func_b29_801752EC(u8 *p, UnkVec *b, u8 *c);
UnkNode *func_b29_801755A8(u8 *p, UnkVec *b, u8 *c);
s32 func_800BCB04(s32, s32, s16);
extern u8 D_80176490[];
extern u8 D_8006CCF8[];
extern void (*D_801766B8[])(u8 *, UnkVec *, u8 *, u8 *);
s32 func_800A9E70(u8 *, void *, u8 *, u8 *);
void func_80047738(u8 *, s16, s16);
void func_800A020C(s32, u8 *);

u8 *func_b29_80170890(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    u8 *r;
    u8 *p;
    u8 *w;
    u8 *q;
    s32 k;
    s32 i;
    s32 j;
    s32 t;
    RECT rect;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        w = p;
        n->unk_10 = (u32)func_b29_80170AE8;
        p[0x13] = 0x1D;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (u8 *)n->unk_0C;
        r[0x24] = b;
        r[0x25] = c;
        *(u8 **)(r + 0x2C) = D_80176460;
        k = a & 3;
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
        else if ((a & ~3) == 0)
        {
            if ((*(u32 *)(p + 0x14) & 0x200) == 0)
            {
                if ((func_800A6D30() & 1) != 0)
                {
                    func_800A48F0((s8 *)p, 1, (func_800A6D30() & 0x3F) | 0x20);
                    *(u8 **)(r + 0x2C) = D_80176470;
                }
            }
        }
        func_800A9C18(n, m, r, a);
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b29_80171094;
        *(u32 *)(p + 0x1C) |= 0x40000;
        *(s16 *)(w + 0x92) = -0x20;
        i = 0;
        q = *(u8 **)(r + 0x8);
    loop:
        j = i * 2;
        if ((*q & 0x20) != 0)
        {
            q += 0xC;
            i += 1;
            goto loop;
        }
        t = (*(u16 *)(*(u8 **)(r + 0x8) + (j + i) * 4 + 0x6) >> 6) - 1;
        rect.y = t;
        *(s16 *)(w + 0xB0) = t << 6;
        rect.w = 0x100;
        rect.x = 0;
        rect.h = 1;
        LoadImage(&rect, (u_long *)D_801764B8);
        func_800AA36C(w, m, r, p);
    }
    return p;
}

/* The UnkNode +0x10 PER-FRAME DRIVER for this bank's thrown/placed actor --
   the body func_b29_80170890 arms the node with.  Past the engine's 0x2000
   gate (where it runs the +0x8C continuation only when that continuation is
   this object's own func_b29_80171094) it runs func_800A9E70, re-dresses the
   slot from its facing index, runs the record's +0x8C step and the +0x9A entry
   of this bank's D_801766B8 handler table, integrates one frame of the
   caller's UnkVec, then runs a wobble/clamp pair on p + 0x92 under the slot's
   0x8000 and the record's 0x40000.  363 words, 0 differing.

   DONOR: csrc/ovl_dng_b41.c's func_b41_80170A78 (376 words) for the shape and
   csrc/ovl_dng_b25.c's func_b25_80171964 (366) for the clamp, both named by
   dngcallee.py at 10 of 13 symbols; dngtwin's best row is func_b16_80170A58 at
   0.734.  This body saves EIGHT registers ($s0..$s6 + $ra) against those two's
   seven, so by the brief's frame rule their allocation facts were out of
   scope and only their statements carried.  Deltas from b41: the facing/dress
   block is the FIRST thing after func_800A9E70 rather than the last, so the
   slot's 0x8000 is tested TWICE with the step/table/velocity run between the
   two tests; the `*(u8 **)(c + 0x2C)' NULL guard on func_80047738 is new; the
   D_8006CCF8 gate also requires `*(u8 **)(c + 0x2C) == D_80176490'; the wobble
   counter is p + 0xAC; the clamp is against CONSTANTS, which is b25's `lim'
   shape rather than b41's func_800BCB04 call; and the 4th argument is `d' at
   the step, the table and func_800AA36C but `p' at func_800A9E70.

   THE ONE FACT THAT LANDED IT: THE SECOND COPY OF THE 0x40000 IF/ELSE HAS ITS
   ARMS THE OTHER WAY ROUND.  The 0x8000-clear copy is
   `if ((*(s32 *)(d + 0x1C) & 0x40000) != 0) { wobble } else { f block }' and
   the 0x8000-set copy is `if (... == 0) { f block } else { wobble }'.  Written
   the same way round in both, this body is 365 words / 77 aligned rows -- TWO
   WORDS LONG -- because jump2's cross_jump can only merge the two f blocks
   into one when the second copy's f block is the FALL-THROUGH, and with both
   copies the same way round it merges the two clamp tails instead and leaves
   both f blocks standing.  The arm order is therefore not a style choice; it
   is which duplicate jump2 is allowed to delete.  Spelling the shared tail
   with a `goto' instead reaches 363 words but 91-98 rows, because gcc then
   shares the WHOLE clamp where the target shares only its low arm.

   FOUR MORE MEASURED, all from the clean body:
   - `lim = -0x18; if (*(s16 *)(p + 0x92) > lim)' is required: the literal
     `> -0x18' is 364 words / 16 rows, because the target compares against a
     REGISTER (`addiu $v0, $zero, -0x18' then `slt $v0, $v0, $a0') and a
     literal folds into `slti'.  This is b25's `lim' local reproduced; ONE
     shared `lim' across both copies and two separate locals both measure
     363 / 0, so the target does not constrain that choice.
   - `s16 k' for the facing index, not `s32': as `s32' it is 360 words
     (THREE short) / 15 rows, because `i = k' stops being a real copy and the
     body loses a callee-saved local -- the eighth save goes with it.
   - `D_8006CCF8[k]', not `[i]': the `i' form is 363 / 56.  So `i' exists only
     for the p + 0x94 compare and the func_80047738 index, and `k' carries the
     store and the D_8006CCF8 gate.
   - `i = k' must sit BEFORE the p + 0x94 gate: after it, 366 / 150.
   - the `*(u8 **)(c + 0x2C) != NULL' guard really is there: without it the
     body is 361 words / 60. */
void func_b29_80170AE8(u8 *p, UnkVec *v, u8 *c, u8 *t)
{
    void (*h)(u8 *, UnkVec *, u8 *, u8 *);
    void (*h2)(u8 *, UnkVec *, u8 *, u8 *);
    u8 *d;
    s16 dir;
    s32 i;
    s16 k;
    s16 f;
    s16 g;
    u16 w;
    u16 w2;
    s32 lim;

    d = p;
    if ((D_80083462 & 0x2000) != 0)
    {
        h = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
        if (h == (void (*)(u8 *, UnkVec *, u8 *, u8 *))func_b29_80171094)
        {
            h(p, v, c, p);
        }
        else
        {
            p[0x71] &= 0x7F;
        }
        return;
    }
    dir = (s8)p[0x6D];
    if (func_800A9E70(p, v, c, p) != 0)
    {
        return;
    }
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        k = ((D_80083228 + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7;
        i = k;
        if (*(s16 *)(p + 0x94) != i)
        {
            if (*(u8 **)(c + 0x2C) != NULL)
            {
                func_80047738(c, (*(u8 **)(c + 0x2C))[i], *(s8 *)(c + 0x4));
            }
            *(s16 *)(p + 0x94) = k;
        }
        if (*(u8 **)(c + 0x2C) == D_80176490 && D_8006CCF8[k] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
        func_800A020C(*(s32 *)(d + 0x1C), c + 0xC);
        if ((*(s32 *)(d + 0x1C) & 0x20) == 0)
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0)
            {
                func_800478B8(c);
            }
        }
        else
        {
            *(u16 *)(c + 0x14) |= 0x7000;
            *(s32 *)(d + 0x1C) &= 0xFFFBFFFF;
        }
    }
    else
    {
        if ((*(u16 *)(c + 0x14) & 0x800) != 0)
        {
            *(u16 *)(c + 0x14) &= 0x8FFF;
        }
        else
        {
            *(u16 *)(c + 0x14) |= 0x7000;
        }
    }
    h2 = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
    if (h2 != NULL)
    {
        h2(p, v, c, d);
    }
    D_801766B8[p[0x9A]](p, v, c, d);
    if (dir != *(s8 *)(d + 0x6D))
    {
        func_800AA36C(p, v, c, d);
    }
    v->unk_00 += v->unk_0C;
    v->unk_04 += v->unk_10;
    if ((*(s32 *)(d + 0x1C) & 0x40000) == 0 && (*(u16 *)(p + 0x98) & 0x8) == 0)
    {
        v->unk_14 += (*(s8 *)(p + 0x9D) * 5) << 14;
        p[0x9D]++;
    }
    else
    {
        p[0x9D] = 0;
    }
    *(s32 *)(p + 0x90) += v->unk_14;
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        *(s32 *)(d + 0x1C) &= 0xF7FFFFFF;
        if ((*(s32 *)(d + 0x1C) & 0x40000) != 0)
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0 && *(u8 **)(c + 0x2C) == D_80176460)
            {
                w = *(u16 *)(p + 0xAC);
                *(s16 *)(p + 0xAC) = w + 1;
                *(s32 *)(p + 0xA4) += func_800644B8((s16)w * 170) << 5;
            }
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                lim = -0x18;
                if (*(s16 *)(p + 0x92) > lim)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) - 8;
                }
                else if (*(s16 *)(p + 0x92) < -0x20)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + 8;
                }
            }
        }
        else
        {
            *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA4);
            *(s16 *)(p + 0xAC) = 0;
            *(s32 *)(p + 0xA4) = 0;
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                f = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                  (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                    *(u16 *)(d + 0x88);
                if (f < *(s16 *)(p + 0x92))
                {
                    *(s16 *)(p + 0x92) = f;
                    p[0x9D] = 0;
                    v->unk_14 = 0;
                    *(s32 *)(d + 0x1C) |= 0x8000000;
                }
            }
        }
    }
    else
    {
        *(s32 *)(d + 0x1C) &= 0xF7FFFFFF;
        if ((*(s32 *)(d + 0x1C) & 0x40000) == 0)
        {
            *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA4);
            *(s16 *)(p + 0xAC) = 0;
            *(s32 *)(p + 0xA4) = 0;
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                f = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                  (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                    *(u16 *)(d + 0x88);
                if (f < *(s16 *)(p + 0x92))
                {
                    *(s16 *)(p + 0x92) = f;
                    p[0x9D] = 0;
                    v->unk_14 = 0;
                    *(s32 *)(d + 0x1C) |= 0x8000000;
                }
            }
        }
        else
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0 && *(u8 **)(c + 0x2C) == D_80176460)
            {
                w2 = *(u16 *)(p + 0xAC);
                *(s16 *)(p + 0xAC) = w2 + 1;
                *(s32 *)(p + 0xA4) += func_800644B8((s16)w2 * 170) << 5;
            }
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                lim = -0x18;
                if (*(s16 *)(p + 0x92) > lim)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) - 8;
                }
                else if (*(s16 *)(p + 0x92) < -0x20)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + 8;
                }
            }
        }
    }
    if ((*(s32 *)(d + 0x1C) & 0x40000000) != 0)
    {
        *(s32 *)(d + 0x1C) &= 0xBFFFFFFF;
        g = func_800BCB04((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, (s16)(*(u16 *)(d + 0x88) - 0x20));
        if (g < 0x200)
        {
            *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + (*(u16 *)(d + 0x88) - g);
            *(s16 *)(d + 0x88) = g;
        }
    }
    *(s16 *)((u8 *)v + 0xA) = (*(u16 *)(d + 0x88) + *(u16 *)(p + 0x92)) - *(u16 *)(p + 0xA6);
    *(u16 *)(c + 0x14) |= 0x40;
}

/* The banked room script's IDLE handler: the body parked at the actor's
   +0x8C and the one its own switch re-installs through func_800AAF00.
   OWNS TWO JUMP TABLES.  jtbl_b29_80170808 is twelve entries for the +0x46
   state 1..12 (`addiu $v1, $v0, -0x1' then `sltiu $v1, 0xC', so minval 1),
   with 4, 10 and 11 carrying the DEFAULT label rather than arms of their own
   -- the range-check `beqz' targets .Lb29_80171600, which is those three
   entries.  jtbl_b29_80170838 is five cases plus a pad word for case 9's
   inner switch on `(s16)(func_b29_80172438(p, b, c, d) + 1)' (`sltiu 0x5'
   with NO minval subtraction, so the set is 0..4), with entries 0 and 2
   carrying the default.  401 words, 0 differing.

   THE TWIN IS THE LANDED func_b25_80171F1C (csrc/ovl_dng_b25.c, 357 words),
   read alongside func_b41_80171058, and all three of b25's named facts hold
   here unchanged: `f = *(u8 **)(c + 0x2C)' loaded into a local AHEAD of the
   table local `e2'; the shared tails written out at every site and never
   reached by `goto'; and `w = (u8 *)D_800814A8' as a pointer local assigned
   BETWEEN the func_800A0818 call and the d + 0x2A store.  b25's "measured
   and free" note on the final tail's D_80082E80 pointer local reproduces as
   free here too (401 / 0 either way), so it is kept only because the
   listing shows one `lui/addiu' pair reused.

   Deltas from b25, all read off this listing: every facing table is
   bank-local (D_80176460 / D_80176468 / D_80176470 / D_801764A8);
   func_800AAF00's fourth argument is (s32)D_80176460; the cleared pair is
   p + 0xA6 / p + 0xAC; the 0x80000 arm hands off to func_b29_80174520; the
   0x2000-gate retry is func_b29_80172A5C; the shared tail is
   func_b29_801718B4; the 0x1000 escape calls func_b29_801716D8 WITH NO
   ARGUMENTS AT ALL -- nothing writes $a0..$a3 before the `jal' -- which is
   why it needs the empty-paren declaration above even though this unit
   defines it with four; and the 0x40000 publish is a TWO-ARM if/else on
   d + 0x1C & 0x20 that b25 does not have, whose shared `sh $v0, 0x98($s1)'
   jump2 cross-joins.

   TWO MEASURED FACTS.

   1. CASE 9'S INNER SWITCH NEEDS FIVE CASE NODES OR IT IS NOT A TABLE.
      With `case 0:' plus the three real arms 1, 3 and 4 -- four nodes --
      cc1psx emits a COMPARISON TREE: 401 words, 17 aligned differences, and
      the unit loses jtbl_b29_80170838 entirely.  Adding `case 2: return;'
      as a fifth node is word-free and produces the table.  So for this
      compiler stmt.c:4818's `count < CASE_VALUES_THRESHOLD' uses the
      threshold 5, i.e. HAVE_casesi is 0 here even though mips.md defines a
      `casesi' expander.  `case 0:' is separately mandatory because minval
      comes from the lowest case written and the dispatch does no
      subtraction.

   2. `(*(s32 *)(d + 0x14) & 0x80000000) == 0' AND `*(s32 *)(d + 0x14) >= 0'
      BOTH COMPILE TO THE SAME SINGLE `bltz' AND ARE NOT INTERCHANGEABLE.
      Spelled `>= 0' this body is 401 words / 4 aligned differences: `lw',
      `bltz', `lui' and `or' with the loaded value and the 0x80000000
      constant exchanging $v0/$v1 and every instruction in place.  Spelled
      `& 0x80000000' it is 0.  From `-da': with `>= 0' the constant's pseudo
      is born AFTER the branch, so it is local to the `or's block,
      local-alloc runs first and hands it $v0, and the loaded value -- which
      crosses the branch and is therefore a global allocno -- can only have
      $v1.  The `& SIGNBIT' spelling makes fold collapse the test to the same
      `bltz' while leaving the constant live ACROSS the branch, so both are
      global and allocno_compare ranks the loaded value (3 refs / 4 insns)
      first.  Eight further spellings all measured 401 / 4 with a
      bit-identical residue, so they are this one fact and not eight: `>= 0'
      with `|=', with an explicit `|', with the constant written first, as
      `> -1', through `*(u32 *)', with `~0x7FFFFFFF', with `1 << 31', and
      with the value in an s32 local.  A `do { } while (0)' round the `|=' is
      also 4, round both statements 4, and `if (1)' 4 -- no device reaches
      it.  The TIED spelling (`g = *(s32 *)(d + 0x14); if (g >= 0) { g |=
      0x80000000; *(s32 *)(d + 0x14) = g; }') is 401 / 5, i.e. WORSE: it
      ties the value and the result into one quantity but the quantity is
      still global and still loses $v0. */
void func_b29_80171094(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s16 n;
    s32 v;
    u16 x;
    u8 *e;
    u8 *e2;
    u8 *f;
    u8 *t80;
    u8 *w;
    s32 m;

    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b29_801716D8();
        return;
    }
    if (d[0x25] == 0)
    {
        func_800AA79C(p, b, c, d);
        if (*(u8 **)(c + 0x2C) != D_80176470)
        {
            e = D_80176468;
            *(u8 **)(c + 0x2C) = e;
            func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x200) != 0)
    {
        if (*(u8 **)(c + 0x2C) == D_80176470)
        {
            p[0x9A] = 0xD;
            p[0x9B] = 1;
            *(u32 *)(p + 0x8C) = 0;
            *(s32 *)(d + 0x1C) &= ~0x40000;
            return;
        }
        if (func_800AA924(p, b, c, D_80176468) != 0)
        {
            return;
        }
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        if (p[0x9A] != 0xE)
        {
            p[0x9A] = 0xE;
        }
        f = *(u8 **)(c + 0x2C);
        e2 = D_80176460;
        if (f != e2)
        {
            *(u8 **)(c + 0x2C) = e2;
            func_80047784(c, e2[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            c[5] = 1;
            *(s16 *)(p + 0xA6) = 0;
            *(s16 *)(p + 0xAC) = 0;
        }
        if ((*(s32 *)(d + 0x1C) & 0x20) != 0)
        {
            *(s32 *)(d + 0x1C) &= ~0x40000;
            *(u16 *)(p + 0x98) |= 8;
        }
        else
        {
            *(s32 *)(d + 0x1C) |= 0x40000;
            *(u16 *)(p + 0x98) &= ~8;
        }
        if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, D_801764A8) != 0)
        {
            return;
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xA6);
            *(s16 *)(p + 0xA6) = 0;
            *(s16 *)(p + 0xAC) = 0;
            func_b29_80174520(p, (u8 *)b, c, d);
            return;
        }
        if ((s16)func_800A1C58(d) != 0)
        {
            func_800AAB10(p, b, c, d);
        }
    }
    n = func_8009FB34(c[0x24], c[0x25]);
    c[0x26] = n;
    if (*(s8 *)(d + 0x6D) > 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x20) != 0)
        {
            func_800A9A0C(d);
            return;
        }
        if (*(u16 *)(c + 0x24) == D_80082EA4)
        {
            func_b29_801718B4(p, b, c, d);
            return;
        }
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((D_80083462 & 0x2000) != 0 &&
                (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
            if ((s16)func_b29_80172A5C(p, b, c, 0) == 0)
            {
                return;
            }
            *(u16 *)(d + 0x46) |= 0x4000;
            if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
            {
                func_b29_801718B4(p, b, c, d);
                return;
            }
        }
        switch (*(u16 *)(d + 0x46) & 0x3FFF)
        {
        case 8:
            if ((s16)func_b29_80171FFC(p, b, c, d) != 0)
            {
                return;
            }
            func_b29_801721C0(p, b, c, d);
            return;
        case 9:
            if ((*(s32 *)(d + 0x1C) & 0x400) != 0 && (*(s32 *)(d + 0x14) & 0x80000000) == 0)
            {
                *(s32 *)(d + 0x14) |= 0x80000000;
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
            switch ((s16)(func_b29_80172438(p, b, c, d) + 1))
            {
            case 0:
                return;
            case 1:
                func_b29_8017272C(p, b, c, d);
                return;
            case 2:
                return;
            case 3:
                func_b29_8017283C(p, b, c, d);
                return;
            case 4:
                func_b29_8017294C(p, b, c, d);
                return;
            }
            return;
        case 5:
        case 6:
        case 7:
            m = func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
            w = (u8 *)D_800814A8;
            *(s16 *)(d + 0x2A) = m;
            if (w[0x9A] != 0x11)
            {
            case 12:
                func_800A9A0C(d);
                return;
            }
        case 1:
        case 2:
        case 3:
            func_800AAF00(p, b, c, (s32)D_80176460, func_b29_80171094);
            return;
        default:
            func_b29_801718B4(p, b, c, d);
            return;
        }
    }
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x2000) == 0)
    {
        if ((s8)n < 0 || (D_800E2970_s[(s8)n].unk_0C & 2) == 0)
        {
            if ((v & 0x430) == 0)
            {
                t80 = D_80082E80;
                if ((s16)func_8009FD7C(c[0x24], c[0x25], t80[0x24], t80[0x25]) != 0)
                {
                    *(s16 *)(d + 0x2A) =
                        func_800A0818(c[0x24], c[0x25], t80[0x24], t80[0x25], &x);
                }
            }
        }
    }
}

/* The banked room script's path-step advance: past the d + 0x71 / d + 0x8A
   step gates, dress the renderable from D_80176460, retire the current
   waypoint through func_8009A3D0, take the next pair out of d + 0x74 /
   d + 0x7C and re-aim with func_800A0818, func_8009A66C and func_8009A21C.
   119 words, 0 differing.

   THE TWIN IS func_b35_801714D8 (csrc/ovl_dng_b35.c), NOT the 0.893-ranked
   func_b25_801724B0 and not the three 0.882 bodies dngtwin offers.
   func_b25_801724B0 is ruled out by the prologue before any C: it is
   `addiu $sp, -0x38' with six saves including $s5, where this listing is
   -0x30 with five.  func_b33_801716CC / func_b57_80172510 /
   func_b06_80171964 ARE this listing's frame to the byte but are the 110-word
   variant with NO func_8009A66C call and func_800A0818 moved AFTER
   func_8009A21C, which is the 9 words this body has over them.
   func_b35_801714D8 is the 145-word variant with both, and this body is that
   one minus its 26-word `(s16)t == 3' arm.

   SO func_8009A66C's RESULT IS DISCARDED HERE.  There is no second gate: the
   `addiu $v0, $zero, 0xF' / `sb $v0, 0x9A($s4)' / `sw $zero, 0x8C($s4)' run
   unconditionally and nothing tests the call's `$v0'.

   THE TWIN'S DEVICE IS NOT NEEDED AND MUST BE LEFT OUT -- a BUDGET fact
   following the frame, exactly as the brief predicts.  func_b35_801714D8
   carries a phantom zero `x + ((x + x) - x - x)' on func_800A0818's first
   argument to lift `x' past `d' in allocno_compare, because its target has
   d = $s1 and x = $s0.  THIS target has d = $s0 and x = $s1, which is what
   that body produces with no device at all -- the 28-difference row in the
   twin's own rejected table, read in reverse.  Written WITH the phantom this body is 119 words
   and 27 aligned differences, all of them `d' and `x' exchanged between $s0
   and $s1 (and `r', which shares `x's register, renaming with it).  First
   compile with the device stripped. */
void func_b29_801716D8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 r;
    s32 n;
    s32 x;
    s32 y;

    if (*(s8 *)(d + 0x71) > 0 && d[0x71] > *(s16 *)(d + 0x8A))
    {
        if (*(u8 **)(c + 0x2C) != D_80176460)
        {
            *(u8 **)(c + 0x2C) = D_80176460;
            func_80047784(c, D_80176460[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        x = c[0x24];
        y = c[0x25];
        func_8009A3D0(x, y, (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        r = func_800A0818(x, y, *(d + *(s16 *)(d + 0x8A) + 0x74), *(d + *(s16 *)(d + 0x8A) + 0x7C),
                          (u16 *)(p + 0x98));
        func_8009A66C((s16)r, c, d, 0x20);
        c[0x24] = *(d + *(s16 *)(d + 0x8A) + 0x74);
        c[0x25] = *(d + *(s16 *)(d + 0x8A) + 0x7C);
        *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x8A) + 1;
        func_8009A21C(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        *(s16 *)(d + 0x2A) = r;
        p[0x9A] = 0xF;
        *(s32 *)(p + 0x8C) = 0;
        *(u32 *)(d + 0x1C) |= 0x40000000;
        if ((D_80083462 & 0x80) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
        }
        else
        {
            *(s16 *)(p + 0x96) = 8;
            n = d[0x71];
            if (n > 0)
            {
                *(s16 *)(p + 0x96) = 8 / n;
            }
        }
    }
}

/* The banked room script's walk step: the relinked twin of
   func_b01_80171C34 in csrc/ovl_dng_b01.c, which is itself the resident
   overlay's func_800D92C0 with three extra pre-loop arms.  Transcribed from
   that landed body with this bank's symbols -- func_8009A8C0 for
   func_8009A8C0, func_b29_80171FFC for func_b01_8017237C -- and ONE
   structural change.  466 words, 0 differing, 0 aligned differences.

   THE 0x8000 GATE WRAPS ONLY THE ACTOR LOOKUP HERE, NOT THE 0x20000 ARM.
   b01 writes `else if ((d[0x46] & 0x8000) == 0)' around both the
   func_800A04F0 lookup and the 0x20000 arm, so a set 0x8000 skips the pair
   and jump.c sends the branch straight to the loop prologue with the
   `i = 0' hoisted into its delay slot.  This copy's gate closes after the
   lookup and the 0x20000 arm runs either way: the branch goes to the
   0x20000 test and its delay slot is a `nop'.  Written b01's way round it is
   466 words and 2 aligned differences, the branch offset and that
   `addu $s1, $zero, $zero'.  That one word is the only normalised
   instruction between the two listings -- `dngfam.py --diff', word 202.

   Everything below is b01's note re-measured on this bank; the numbers are
   mine, not transcribed.

   func_800BCB04 HAS TO COME THROUGH THE s16 ALIAS, AND IT DECIDES THE WHOLE
   FUNCTION'S REGISTER ASSIGNMENT.  `i = func_800BCB04h(...)' is a halfword
   assignment into `i' itself; with a plain `s32 func_800BCB04' and an
   `(s16)' cast the result needs a temporary instead, which drops `i's
   allocno priority -- global.c's allocno_compare ranks on
   floor_log2(refs)*refs/live_length -- below `d's, so `i' no longer takes
   $s1 first and `i', `d' and `c' come out rotated: 466 words, 125 aligned
   differences.

   AND THE LOOP'S HEADING VALUE SHARES `e' WITH THE TWO ACTOR LOOKUPS.  In
   its own local it is 3 aligned differences: the `lh' of d + 0x2A lands in
   $a0 where the target has $v1, because expand_preferences gives it `s's
   hard-register preference and `s' prefers $a0.  Sharing `e', whose other
   live range is in the pre-loop arms, gives the allocno the conflicts that
   put $a0 out of reach and find_reg keeps $v1.

   Both of b01's plain-C devices are still load-bearing here and both are
   kept; each is 4 aligned differences if dropped, and the details are in
   the two DEVICE comments below.  The D_8006CCD8 lookup through a local
   that the index add writes back into is 8 aligned differences written
   inline.  The tail's `t80' measures 0 either way -- D_80082E80 written
   inline in that arm is also 466 words and 0 -- and is kept only to leave
   this body a literal transcription of b01's.

   b01's remaining facts are carried over untested, because this body landed
   on the first compile: D_800E2970 indexed as an array of a 0x14-byte
   record so the +0xC read keeps its own displacement, the second
   D_8006CCE8 lookup left inline because cse folds its `%hi'/`%lo' away, the
   tail's own `g2' for D_80083460, and the `(s16)' casts on the three
   s32-returning callees.  THE SECOND PARAMETER IS NEVER READ AND MUST STILL
   BE DECLARED AND PASSED ON: func_b29_80171FFC's call sets only $a0, $a2
   and $a3, so its $a1 is this function's own incoming $a1 reaching it
   untouched. */
void func_b29_801718B4(u8 *p, void *b, void *c, u8 *d)
{
    u8 *g;
    s32 cc2;
    u8 *g2;
    s32 e;
    u8 *t;
    u8 *t80;
    u16 *w;
    s16 *tbl;
    s16 f;
    s16 i;
    s16 m;
    s32 s;
    s32 v;
    s32 j;
    s32 k;
    s32 kk;
    s32 t1;
    s32 x;
    s32 y;

    g = (u8 *)&D_80083460;
    f = 0;
    if ((*(u16 *)(g + 0x2) & 0x4000) != 0 || *(s8 *)(d + 0x71) >= 0)
    {
        if (d[0x12] >= 2 || (s16)func_b29_80171FFC(p, b, c, d) == 0)
        {
            func_800A9A0C(d);
            return;
        }
        if (*(u8 **)(g + 0xC) == d)
        {
            *(u16 *)(d + 0x46) = 0xC008;
        }
        return;
    }
    if ((*(u16 *)(g + 0x2) & 0x2000) == 0)
    {
        return;
    }
    func_800A19E4((s32)c, d, 3, 6, p + 0x9C);
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x410) != 0)
    {
        if ((v & 0x400) != 0)
        {
            e = (s32)func_800A02AC(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25));
            if (e != 0)
            {
                t = *(u8 **)(e - 0x14);
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t[0x24], t[0x25], (u16 *)(p + 0x98));
                d[0x71] &= 0x7F;
                return;
            }
            /* DEVICE: the constant in a local, and the read-modify-write
               wrapped in a do-while(0).  Measured here: a plain
               `*(s32 *)(d + 0x14) |= 0x80000000;' is 466 words and 4
               aligned differences, the loaded word and the `lui 0x8000'
               swapping $v0 and $v1.  No uninitialised read, so nothing
               warns under -Wall.  Same construct, same place, as
               func_b01_80171C34 and the resident func_800D92C0; the other
               spellings they rejected are in b01's note and are not
               re-measured here. */
            cc2 = 0x80000000;
            if (*(s32 *)(d + 0x14) >= 0)
            {
                do
                {
                    *(s32 *)(d + 0x14) |= cc2;
                } while (0);
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
        }
        else
        {
            if (func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A)) != NULL)
            {
                d[0x71] &= 0x7F;
                return;
            }
        }
    }
    else if ((v & 0x2000) != 0)
    {
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((v & 0x20000) != 0)
            {
                k = ((d[0x45] + ((s16)(*(u16 *)(D_800814A8 + 0x2A)) >> 9)) & 7) * 2;
                x = D_80082E80[0x24] + *(u16 *)(k + (s32)D_8006CCD8);
                y = D_80082E80[0x25] + *(u16 *)(k + (s32)D_8006CCE8);
                if (*(u8 *)(c + 0x24) == (u16)x && *(u8 *)(c + 0x25) == (u16)y)
                {
                    d[0x71] &= 0x7F;
                    return;
                }
                w = (u16 *)(p + 0x98);
                m = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), x, y, w);
                *(s16 *)(d + 0x2A) = m;
                if ((s16)func_8009A8C0(m, c, d, 0x20) <= 0)
                {
                    *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25], w);
                }
                if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25]) != 0)
                {
                    f = 1;
                }
            }
            else
            {
                func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
            }
        }
    }
    else
    {
        j = *(s8 *)(c + 0x26);
        if (j >= 0 && (D_800E2970_s[j].unk_0C & 2) != 0)
        {
            func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
        }
        else
        {
            if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
            {
                e = (s32)func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A));
                if (e != 0 && (*(s32 *)(e + 0x1C) & 0x2000) != 0 && func_800A0134((u8 *)e, d) < 0x81 &&
                    func_8009A540(((s16)(*(u16 *)(d + 0x2A)) >> 9) & 0xFFFF, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25),
                                  (s16)(*(u16 *)(d + 0x88) - 0x20)) != 0)
                {
                    d[0x71] &= 0x7F;
                    return;
                }
            }
            if ((*(s32 *)(d + 0x1C) & 0x20000) != 0)
            {
                t80 = D_80082E80;
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t80[0x24], t80[0x25],
                                                   (u16 *)(p + 0x98));
                if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t80[0x24], t80[0x25]) != 0)
                {
                    if (func_800A0134((u8 *)D_800814A8, d) < 0x81 &&
                        func_8009A540(((s16)(*(u16 *)(d + 0x2A)) >> 9) & 0xFFFF, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25),
                                      (s16)(*(u16 *)(d + 0x88) - 0x20)) != 0)
                    {
                        d[0x71] &= 0x7F;
                        return;
                    }
                }
            }
            else
            {
                func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
            }
        }
    }
    i = 0;
    tbl = D_8006CD00;
    do
    {
        e = *(s16 *)(d + 0x2A);
        if ((*(u16 *)(p + 0x98) & 2) != 0)
        {
            s = e - tbl[i];
        }
        else
        {
            s = e + tbl[i];
        }
        if ((s16)func_8009A8C0((s16)s, (u8 *)c, d, 0x20) > 0)
        {
            if (i >= 3 && f != 0)
            {
                d[0x71] &= 0x7F;
                return;
            }
            *(s16 *)(d + 0x2A) = s;
            *(d + (d[0x71] & 0x7F) + 0x74) = *(u8 *)(c + 0x24);
            *(d + (d[0x71] & 0x7F) + 0x7C) = *(u8 *)(c + 0x25);
            d[0x71]++;
            func_8009A3D0(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
            /* The table address is a local that the index add writes back
               into, exactly as the landed func_800D92C0 needs it: the `%lo'
               insn's destination then has reg_n_sets != 1.  Written inline
               as `*(u8 *)(kk + (s32)D_8006CCD8)' it is 466 words and 8
               aligned differences here.  The second lookup must stay
               inline -- cse knows D_8006CCE8 is D_8006CCD8 + 0x10 and folds
               its `%hi'/`%lo' away. */
            t1 = (s32)D_8006CCD8;
            t1 += kk;
            *(u8 *)(c + 0x24) += *(u8 *)t1;
            *(u8 *)(c + 0x25) += *(u8 *)(kk + (s32)D_8006CCE8);
            func_8009A21C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            break;
        }
        if (i == 0 && D_80082EA4 != *(u16 *)(c + 0x24))
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                /* DEVICE: the return wrapped in a do-while(0).  Measured
                   here: a plain `return;' is 466 words and 4 aligned
                   differences.  No uninitialised read, so nothing warns
                   under -Wall.  Same construct, same place, as
                   func_b01_80171C34 and the resident func_800D92C0, whose
                   note has the reorg mechanism. */
                do
                {
                    return;
                } while (0);
            }
        }
        i++;
    } while (i < 8);
    if (i >= 8)
    {
        d[0x71] &= 0x7F;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A9A0C(d);
        return;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    p[0x9C] = *(u8 *)(c + 0x26);
    d[0x6D]--;
    g2 = (u8 *)&D_80083460;
    *(u16 *)(g2 + 0x8) += 1;
    if (*(s8 *)(d + 0x6D) == 0)
    {
        d[0x71] &= 0x7F;
        return;
    }
    i = func_800BCB04h((*(u8 *)(c + 0x24) << 6) | 0x20, (*(u8 *)(c + 0x25) << 6) | 0x20, (s16)(*(u16 *)(d + 0x88) - 0x20));
    if (i < 0x200)
    {
        *(s16 *)(d + 0x88) = i;
    }
}

/* The banked room script's "same slot" branch, the relinked twin of the
   resident overlay's func_800CA788: with the D_80083460 gates clear, ask
   func_800A04F0 what sits under the cursor, and if the two headings are
   within 0x40 of each other put the actor into state 0x11, swap in the
   D_80176480 facing table and re-aim through func_8009C93C.

   TWO THINGS THAT ARE NOT VISIBLE IN THE LOGIC.

   THE FRAME IS 0x40 WHERE THE CALLS NEED 0x38, SO THE ORIGINAL DECLARED AN
   UNREFERENCED 8-BYTE AGGREGATE LOCAL. The widest call here is
   func_8009C93C's five arguments, which is a 0x18 outgoing-argument area and
   a 0x38 frame -- which is exactly what func_800CA788 gets for the same call
   set. gcc allocates the slot for an aggregate even when flow deletes every
   reference to it, so the extra 8 bytes are a leftover declaration. Only the
   size is witnessed, never the type. No local at all, and `s32 unused;`
   instead of the array, both give 113 words and 16 differing -- every
   $sp-relative offset and both ends of the frame.

   AND THE SHARED `-1` EXIT BELONGS TO THE *LAST* GATE, NOT THE FIRST ONE THAT
   REACHES IT. All four failure exits are one `goto fail`, and the label sits
   in the second func_800A2B5C test, which is where the merged
   `j .Lb03_80171F3C` / `addiu $v0, $zero, -0x1` block is emitted -- as the
   fall-through of that test's `beqz`, with reorg then copying the constant
   into the other three branches' delay slots. func_800CA788's note puts its
   own label in its SECOND test; that is its layout, not a rule.

   | spelling                                  | words | differing |
   | four plain `return -1;`, no label         |  113  |    35     |
   | label in the second D_80083460 gate       |  113  |    36     |
   | label in the `& 0x8` arm                  |  112  |    73     |
   | label in the second func_800A2B5C test    |  113  |     0     |

   func_800A04F0 is reached through a unit-local alias because the landed
   definition in csrc/ovl_dungeon_8009F644.c is `void` while this call site
   uses $v0, and its fourth parameter has to be declared `s16` here rather
   than the definition's `u16`: `u16` makes the `lh` of d + 0x2A an
   `lh`/`andi $a3, $a3, 0xFFFF` pair -- 113 words, 1 differing.

   `d[0x6D] -= 1;` is also BEFORE the func_8009C93C call, not after it as in
   func_800CA788: after the call is 113 words, 8 differing, because the store
   can no longer sink past the `lh` of d + 0x2A. 113 words, 0 differing. */
s32 func_b29_80171FFC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *t;
    u8 *e;
    s32 unused[2];

    d[0x71] &= 0x7F;
    g = (u8 *)&D_80083460;
    if ((*(u16 *)(g + 0x2) & 0x2000) != 0)
    {
        goto fail;
    }
    t = func_800A04F0_r(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A));
    if ((s16)func_800A2CB8(d, t) == 0)
    {
        return 0;
    }
    if ((*(u16 *)(g + 0x2) & 0x2000) != 0)
    {
        goto fail;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0 && (*(u16 *)(g + 0x2) & 0x8) != 0)
    {
        goto fail;
    }
    if ((u16)(0x3F + -func_800A0134(t, d)) > 0x7E)
    {
        return 0;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        goto fail;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
    fail:
        return -1;
    }
    p[0x9A] = 0x11;
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    d[0x84] = 0x7C;
    d[0x85] = 0;
    e = D_80176480;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    return 1;
}

/* The banked room script's unconditional "same slot" entry: past the single
   D_80083462 0x2000 gate and the two func_800A2B5C tests, put the actor into
   state 0x11, swap the D_80176480 facing table into the slot's +0x2C and
   re-aim through func_8009C93C.  The twin is the landed func_b16_80172090
   (csrc/ovl_dng_b16.c, 0.945), which carries the SAME state byte 0x11 -- the
   reason to prefer it over func_b57_801730A8 and func_b02_80172234, which are
   0x17 at the identical ratio and the identical prologue.  Everything its
   comment states held: the `(s16)' on both func_800A2B5C tests, no leftover
   aggregate local, `d[0x6D] -= 1' before the func_8009C93C call, and the
   p + 0x9A, p + 0x8C, p + 0x9B store order.

   TWO DELTAS, both read off the listing.  The facing table is this bank's
   D_80176480.  And THE TWIN'S LAST FACT IS INVERTED HERE: the +0x84/+0x85
   pair goes BEFORE the func_8009C93C call, not after it.  Written the twin's
   way round -- `d[0x84] = 0x7C; d[0x85] = 0;' after the call -- this body is
   73 words and 13 aligned differences, and the shape of that residue is the
   tell: d stays in $s0 to the end and the `addu $a0, $s0, $zero' parameter
   copy sits one insn later, where the target copies d into $a0 immediately
   after func_80047784 returns and then addresses 0x6D, 0x2A, 0x84 and 0x85
   through $a0, because d is still live past the call's argument setup.  It is
   a STATEMENT-ORDER fact, the class the brief says follows neither the shape
   nor the frame -- the frame and the save list here are byte-identical to the
   twin's.  73 words, 0 differing. */
void func_b29_801721C0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *e;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    p[0x9A] = 0x11;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9B] = 0;
    e = D_80176480;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    *(u16 *)(p + 0x98) |= 8;
    d[0x84] = 0x7C;
    d[0x85] = 0;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
}

/* State 0x17 of the same machine as this unit's already-landed
   func_b29_8017272C / func_b29_8017283C / func_b29_8017294C (68 words each),
   which is where this body came from -- no outside twin was needed.  Four
   deltas, all read off the listing: the gate mask is 0x2008 and not 0x2000;
   the state constant is 0x17; a func_800A0818 block is inserted before the
   state stores, with `q' the two-level +0x60/-0x14 payload pointer and
   `u16 w' the sp+0x18 scratch the call fills; and a FOURTH call,
   func_800C77D0(d - 0x20, (u8 *)b, 8, 0x300), closes the body after the
   p + 0x98 bump.  85 words, 0 differing, first compile.

   AND ONE OF THOSE THREE SIBLINGS' RECORDED FACTS INVERTS HERE.
   func_b29_8017272C's comment states -- and re-measured there -- that
   `*(s32 *)(p + 0x8C) = 0' must sit BETWEEN the p + 0x9A and p + 0x9B byte
   stores, pricing the after-both order at 2 differing.  On this body it is
   the other way round: `p[0x9A]; p[0x9B]; *(p + 0x8C)' is 0 differing and
   the siblings' between-order is 85 words / 2 differing, the same
   transposed 0x8C word store and 0x9B byte store.  It is a STATEMENT-ORDER
   fact, the one class that inverts, so the three 68-word comments above
   should not be read as covering this body. */
void func_b29_801722E4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *q;
    u16 w;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2008) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    q = *(u8 **)(*(u8 **)(d + 0x60) - 0x14);
    *(s16 *)(d + 0x2A) = func_800A0818(c[0x24], c[0x25], q[0x24], q[0x25], &w);
    p[0x9A] = 0x17;
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    *(u8 **)(c + 0x2C) = D_801764A0;
    func_80047784(c, D_801764A0[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    *(u16 *)(p + 0x98) |= 8;
    func_800C77D0(d - 0x20, (u8 *)b, 8, 0x300);
}

s32 func_b29_80172438(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;
    s32 i;
    s16 tx;
    s16 ty;
    u16 dir;
    s32 g;
    s16 h;
    s32 x;
    s32 y;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return -1;
    }
    g = (*(u16 *)(d + 0x2A) >> 9) & 7;
    dir = g;
    tx = c[0x24];
    ty = c[0x25];
    *(s16 *)(p + 0xB2) = 0;
    for (i = 0; i < 4; i++)
    {
        x = tx;
        y = ty;
        *(s16 *)(p + 0xB2) = *(u16 *)(p + 0xB2) + 1;
        if ((s16)func_800A44E0(x << 6, y << 6, *(s16 *)(d + 0x88), dir << 9) != 0)
        {
            *(s16 *)(p + 0xB2) = *(u16 *)(p + 0xB2) - 1;
            return 2;
        }
        h = func_800BCB04((((x + D_8006CCD8[g]) << 6) + 0x20) & 0xFFE0,
                          (((y + D_8006CCE8[g]) << 6) + 0x20) & 0xFFE0,
                          (s16)(*(u16 *)(d + 0x88) - 0x20));
        if (h > 0x200)
        {
            *(s16 *)(p + 0xB2) = *(u16 *)(p + 0xB2) - 1;
            return 3;
        }
        if ((u16)(h - *(u16 *)(d + 0x88) + 0x3F) >= 0x7F)
        {
            *(s16 *)(p + 0xB2) = *(u16 *)(p + 0xB2) - 1;
            return 3;
        }
        t = func_8009B4B0(d, tx + (D_8006CCD8[g] & 0xFFFF), ty + (D_8006CCE8[g] & 0xFFFF));
        *(u8 **)(d + 0x60) = t;
        if (t != NULL)
        {
            break;
        }
        tx += D_8006CCD8[g] & 0xFFFF;
        ty += D_8006CCE8[g] & 0xFFFF;
    }
    if (i >= 4)
    {
        return 3;
    }
    if ((s16)func_800A2CB8(d, t) == 0)
    {
        return 0;
    }
    if ((D_80083462 & 0x2000) != 0)
    {
        return -1;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0 && (D_80083462 & 8) != 0)
    {
        return -1;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return -1;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return -1;
    }
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9A] = 0x17;
    *(u8 **)(c + 0x2C) = D_801764A0;
    func_80047784(c, D_801764A0[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    return 1;
}

/* State 0x17: the relinked twin of the landed func_b42_801756E0 in
   csrc/ovl_dng_b42.c (0.970), which is 64 words to this body's 68.  Two
   deltas, both read off the listing: the facing table is this bank's
   D_801764A0, and this copy has a FOURTH statement after the `d[0x6D] -= 1'
   decrement -- `*(u16 *)(p + 0x98) |= 8' -- which is the whole of the
   4-word difference (`lhu'/`ori'/`sh' plus a load-delay `nop').

   THE TWIN'S ONE STATED FACT HELD: `*(s32 *)(p + 0x8C) = 0' must sit BETWEEN
   the p+0x9A and p+0x9B byte stores.  Moved after both of them -- the order
   csrc/ovl_dng_b08.c uses, which the twin priced at 2 differing -- this body
   is 68 words and 2 differing too, the same transposed 0x8C word store and
   0x9B byte store.

   MEASURED AND FREE, so it is NOT why this lands: the `u8 *t' pointer local.
   With D_801764A0 named directly at both the c + 0x2C store and the
   func_80047784 index it is also 68 words / 0 differing.  The twin's note
   does not claim it as a fact and it is not one here.  (The brief's rule
   agrees: a pointer-local hoist is a BUDGET fact, and this body's frame and
   save list are byte-identical to the twin's, so neither spelling is short
   of a register.)

   68 words, 0 differing. */
void func_b29_8017272C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    p[0x9A] = 0x17;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9B] = 0;
    t = D_801764A0;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    *(u16 *)(p + 0x98) |= 8;
}

/* State 0x18: the relinked twin of the landed func_b42_801756E0 in
   csrc/ovl_dng_b42.c (0.970), which is 64 words to this body's 68.  Two
   deltas, both read off the listing: the facing table is this bank's
   D_801764A0, and this copy has a FOURTH statement after the `d[0x6D] -= 1'
   decrement -- `*(u16 *)(p + 0x98) |= 8' -- which is the whole of the
   4-word difference (`lhu'/`ori'/`sh' plus a load-delay `nop').

   Identical to func_b29_8017272C above except for the 0x9A state constant;
   a normalised diff of the two listings (operands kept, labels
   folded) puts the ONLY difference
   between the three copies at one word, the `addiu $v0, $zero, 0x18'.
   The twin's statement-order fact (the 0x8C store between the two byte
   stores) was re-measured on func_b29_8017272C in this unit and held there.

   68 words, 0 differing. */
void func_b29_8017283C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    p[0x9A] = 0x18;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9B] = 0;
    t = D_801764A0;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    *(u16 *)(p + 0x98) |= 8;
}

/* State 0x19: the relinked twin of the landed func_b42_801756E0 in
   csrc/ovl_dng_b42.c (0.970), which is 64 words to this body's 68.  Two
   deltas, both read off the listing: the facing table is this bank's
   D_801764A0, and this copy has a FOURTH statement after the `d[0x6D] -= 1'
   decrement -- `*(u16 *)(p + 0x98) |= 8' -- which is the whole of the
   4-word difference (`lhu'/`ori'/`sh' plus a load-delay `nop').

   Identical to func_b29_8017272C above except for the 0x9A state constant;
   a normalised diff of the two listings (operands kept, labels
   folded) puts the ONLY difference
   between the three copies at one word, the `addiu $v0, $zero, 0x19'.
   The twin's statement-order fact (the 0x8C store between the two byte
   stores) was re-measured on func_b29_8017272C in this unit and held there.

   68 words, 0 differing. */
void func_b29_8017294C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    p[0x9A] = 0x19;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9B] = 0;
    t = D_801764A0;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    *(u16 *)(p + 0x98) |= 8;
}

/* THE PARAMETER COPY HAS TO LEAVE THE PROLOGUE'S UNSCHEDULABLE PREFIX. The
   target saves and copies its four parameters in the order $s1, $s2, $s3,
   $s0 -- parameter 0 LAST -- and the leading run of (set pseudo hard_reg)
   insns is pinned by sched.c and emitted in LUID order, so no spelling
   inside those four copies can reorder them. A plain `p = a;` in the body
   is the cure: combine folds parameter 0's prologue copy into the body copy,
   the surviving move is a user insn inside sched's region, and sched2's
   entry block (all priority 1, ranked on INSN_LUID) therefore puts it after
   the other three. Used directly, with no local, the function is 8
   differing; the same copy made of parameter 1 instead is also 8.

   Two other measured facts. `if ((s16)d != 0)` is the halfword test the
   target's `sll $v0, $s3, 16` / `bnez` is: a plain `if (d != 0)` is 80 words
   and 59 differing. The case arms are in the target's own order -- case 0,
   case 2, then case 1 falling into `default` -- and putting case 2 first is
   79 words and 47 differing. `s32 r` with `(s16)` casts at its three uses
   also measures 0; `s16 r` is kept because it needs none of them.
   81 words, 0 differing. */
s32 func_b29_80172A5C(u8 *a, void *b, void *c, s32 d)
{
    u8 *p;
    s16 r;

    p = a;
    r = func_800ADDA0(b, c, p, 3, 6, (s32)(p + 0x9C));
    if (r < 0)
    {
        return 0;
    }
    if ((s16)d != 0)
    {
        func_b29_801718B4(p, b, c, p);
        return 0;
    }
    switch (r)
    {
    case 0:
        p[0x9A] = 0xE;
        func_800A9A0C(p);
        return 0;
    case 2:
        func_b29_801718B4(p, b, c, p);
        return 0;
    case 1:
        p[0x71] &= 0x7F;
        if ((s16)func_800A2BDC(p) != 0)
        {
            *(u16 *)(p + 0x46) &= 0x7FFF;
            return 0;
        }
    default:
        p[0x71] &= 0x7F;
        if ((D_80083462 & 8) == 0)
        {
            return 1;
        }
        *(u16 *)(p + 0x46) &= 0x7FFF;
        return 0;
    }
}

/* The banked room script's two-gate installer, the relinked twin of the
   resident overlay's func_800D9884 (csrc/ovl_dungeon_800D50FC.c): the same
   func_800AB1C0 gate, the same func_800AD594 / func_800A4ACC pair, the same
   `blez'-to-the-epilogue inner gate, and the same D_80083462 & 0x80 tail.
   Two deltas, both read off the listing: this copy does NOT clear p + 0x90
   after installing the handler, and its flag arm writes -0x20 to p + 0x92
   where the resident writes 0. The handler is the bank-local
   func_b29_80171094. 37 words, 0 differing, on the first compile -- no
   alternative spelling was measured, so nothing here is claimed to be
   load-bearing beyond the `(s16)' cast on func_800AD9B4, which the twin's
   own note measures at 38 differing when dropped. */
void func_b29_80172BA0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    if (func_800AB1C0(p, b, c, d) != 0)
    {
        func_800AD594(d, 4);
        func_800A4ACC(d);
        if ((s16)func_800AD9B4(c, d) <= 0)
        {
            return;
        }
        *(void **)(p + 0x8C) = func_b29_80171094;
    }
    if ((D_80083462 & 0x80) != 0)
    {
        *(s16 *)(p + 0x92) = -0x20;
    }
}

/* A two-gate handler installer: the outer gate is called with no arguments at
   all -- no instruction sets up $a0..$a3 before it -- so the four incoming
   registers reach it untouched, and the inner gate is handed the third and
   fourth parameters. The second parameter is never mentioned. The inner
   result is read as a halfword: `sll 16` with no `sra` and a `blez` is
   `(s16)x > 0`. Same shape as the landed func_800D9C18 in
   csrc/ovl_dungeon_800D50FC.c. 25 words, 0 differing.

   The handler field is written through a `u8 *` rather than UnkDungeonActor,
   whose typedef lives in csrc/ovl_dungeon_decls.h and is not in this unit's
   context; `*(u32 *)(p + 0x8C) = (u32)f` is the spelling the landed
   func_800D991C tail already uses for the same store. */
void func_b29_80172C34(u8 *p, void *b, void *c, void *d)
{
    if (func_800AB378() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
        }
    }
}

/* The four-state +0x9B knockback this bank parks at the actor's +0x8C: state 0
   seeds the UnkVec's +0xC/+0x10 velocity with a six-step backwards impulse off
   the record's facing, state 1 either retires on the slot's 0x8000 or -- once
   the slot raises 0x6000 -- re-dresses from the bank-local D_80176488, reseeds
   the velocity at twice the scale and fires the func_b29_801752EC /
   func_b29_801755A8 spark pair, state 2 counts five frames, and state 3 hands
   the actor back to func_b29_80171094.  202 words, 0 differing, FIRST COMPILE.

   NO TWIN: dngtwin returns nothing at 0.70 for this stub.  dngcallee.py named
   csrc/ovl_dng_b02.c's func_b02_80172DDC and func_b02_801728A8 at 9 of 11
   symbols, and they are the same KIND of machine with a different frame
   (-0x30 against this body's -0x28); what they supplied is the UnkVec field
   names, the `*(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1' idiom and state 3's
   teardown order.  Everything else came off the listing.

   THREE MEASURED, from the clean body:
   - the two velocity seeds are `-(((f(...) >> 4) << 13) / *(s16 *)(p + 0xAE))'
     with the NEGATION OUTSIDE the divide.  Inside -- `(-x) / n' -- is 202
     words / 8 rows: the target has `div / mflo / negu' and the negated form
     puts the `negu' before the `div'.
   - state 1's three zero stores run 0x14, 0x10, 0x0C (descending).  Ascending
     is 202 / 4, and putting `p[0x9B] = 3' after them instead of before is
     202 / 2.
   MEASURED AND FREE, so neither is why this lands: `*(s16 *)(p + 0x96) = 0'
   before or after `p[0x9B]++' in state 1's tail (202 / 0 either way), and
   `<< 13' against `* 0x2000' on the second seed (202 / 0 either way -- the
   brief's product-versus-shift rule does NOT fire here, because the shifted
   operand is a `sra' result and not a `mult' result). */
void func_b29_80172C98(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        *(s16 *)(p + 0xAE) = 6;
        b->unk_0C = -(((func_80064584(*(s16 *)(d + 0x2A)) >> 4) << 13) / *(s16 *)(p + 0xAE));
        b->unk_10 = -(((func_800644B8(*(s16 *)(d + 0x2A)) >> 4) << 13) / *(s16 *)(p + 0xAE));
        p[0x9B]++;
        /* fall through */
    case 1:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            p[0x9B] = 3;
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            *(u16 *)(c + 0x14) |= 0x6000;
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            return;
        }
        *(s16 *)(p + 0xAE) = *(u16 *)(p + 0xAE) - 1;
        if (*(s16 *)(p + 0xAE) < 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
        }
        if ((*(u16 *)(c + 0x14) & 0x6000) == 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_80176488;
        func_80047784(c, D_80176488[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0xAE) = 6;
        b->unk_0C = ((func_80064584(*(s16 *)(d + 0x2A)) >> 4) << 14) / *(s16 *)(p + 0xAE);
        b->unk_10 = ((func_800644B8(*(s16 *)(d + 0x2A)) >> 4) << 14) / *(s16 *)(p + 0xAE);
        *(s16 *)(p + 0xAE) = *(u16 *)(p + 0xAE) - 1;
        func_b29_801752EC(p, b, c);
        func_b29_801755A8(p, b, c);
        func_800A56E0(0x80E);
        *(s16 *)(p + 0x96) = 0;
        p[0x9B]++;
        return;
    case 2:
        *(s16 *)(p + 0xAE) = *(u16 *)(p + 0xAE) - 1;
        if (*(s16 *)(p + 0xAE) < 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
        }
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) == 5 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            func_800A56E0(0x808);
        }
        /* fall through */
    case 3:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        func_800AD594(d, 0x100);
        func_800A2B04(b, c[0x24], c[0x25]);
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(s32 *)(p + 0x8C) = (u32)func_b29_80171094;
        D_8008346C = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A4ACC(d);
        break;
    }
}

void func_b29_80172FC0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    Unk8006DE24 *tbl;
    Unk80083160 *h;
    u8 *g;
    u8 *e;
    u8 *m;
    UnkNode *n;
    u8 *q;
    u8 *f;
    u8 *g2;
    s16 k;
    s16 z;
    s32 i;
    s32 x;
    s32 y;
    u32 dl;
    u16 v;
    s16 out[4];

    k = 0;
    switch (p[0x9B])
    {
    case 0:
        if ((*(u32 *)(d + 0x1C) & 0x2000) != 0)
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 7:
                k = 1;
            case 3:
                g = d + 0xE;
                break;
            case 6:
                k = 1;
            case 2:
                g = d + 0xB;
                break;
            case 5:
                k = 1;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        else
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 3:
                g = d + 0xE;
                break;
            case 2:
                g = d + 0xB;
                break;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        if (g[0] != 0)
        {
            *(u16 *)(p + 0x98) &= 0xFF7F;
            if (k != 0)
            {
                m = (u8 *)D_800814A8;
                *(s32 *)(d + 0x60) = (s32)m;
                q = *(u8 **)(m - 0x14);
                d[0x72] = q[0x24];
                d[0x73] = q[0x25];
            }
            else
            {
                tbl = D_8006DE24;
                i = g[0];
                e = (u8 *)&tbl[i];
                if (e[0x12] == 2)
                {
                    m = *(u8 **)(d + 0x60);
                    if (m != NULL)
                    {
                        q = *(u8 **)(m - 0x14);
                        d[0x72] = q[0x24];
                        d[0x73] = q[0x25];
                    }
                }
                else
                {
                    *(s32 *)(d + 0x60) =
                        func_800A05A4(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A), 0x10);
                    x = *(s8 *)(d + 0x72);
                    y = *(s8 *)(d + 0x73);
                    d[0x72] = __builtin_abs(x);
                    d[0x73] = __builtin_abs(y);
                }
            }
            if (func_800A94A0(d, g, k, p + 0x98) != 0)
            {
                func_800BB044(d);
                p[0x9B] += 1;
            }
        }
        else
        {
            *(s32 *)((u8 *)b + 0x14) = 0;
            *(s32 *)((u8 *)b + 0x10) = 0;
            *(s32 *)((u8 *)b + 0xC) = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            D_8008346C = 0;
            *(u16 *)(D_800814A8 + 0xA6) -= 1;
            func_800A4ACC(d);
            d[0x6D] -= 1;
            *(void **)(p + 0x8C) = func_b29_80171094;
            d[0x73] = 0;
            d[0x72] = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        break;
    case 1:
        if (func_8003F270() != 0)
        {
            *(u16 *)(c + 0x14) |= 0x800;
            break;
        }
        *(u16 *)(c + 0x14) &= 0xF7FF;
        *(s16 *)(p + 0xAE) = 8;
        p[0x9B] += 1;
    case 2:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0)
        {
            *(u16 *)(c + 0x1E) -= 0x100;
            *(u16 *)(c + 0x1C) = *(u16 *)(c + 0x1E);
            break;
        }
        n = (UnkNode *)func_b29_80175858(p, b, c);
        *(UnkNode **)(p + 0xA0) = n;
        h = &D_80083160;
        e = ((u8 **)*(u8 **)*(u8 **)*(u8 **)(c + 0x28))
            [D_80176498[((h->unk_C8 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7]];
        *(u8 **)(c + 0x0) = e;
        *(u8 **)(c + 0x8) = *(u8 **)(e + 0x4);
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
        if (func_8003DE58(*(u8 **)(c + 0x8), c, out, 0) != NULL)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + out[0];
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + out[1];
            z = out[2];
            *(s16 *)(p + 0xB2) = z;
            *(s16 *)(p + 0x92) = (*(u16 *)((u8 *)b + 0xA) - *(u16 *)(d + 0x88)) + z / 2;
        }
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x40000000;
        *(u8 **)(c + 0x2C) = D_80176490;
        func_80047784(c, D_80176490[((h->unk_C8 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(c + 0x1E) = 0x800;
        *(u16 *)(c + 0x1C) = 0x800;
        *(s16 *)(p + 0xAE) = 8;
        p[0x9B] += 1;
        break;
    case 3:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) >= 0)
        {
            *(u16 *)(c + 0x1E) += 0x100;
            *(u16 *)(c + 0x1C) = *(u16 *)(c + 0x1E);
            *(s16 *)(p + 0x92) += (s16) * (u16 *)(p + 0xB2) >> 4;
            break;
        }
        *(s16 *)(p + 0xAE) = 4;
        *(u16 *)(p + 0x98) |= 0x80;
        p[0x9B] += 1;
        break;
    case 4:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) < 0)
        {
            *(s32 *)(p + 0xB4) = *(s32 *)(c + 0xC);
            *(s16 *)(p + 0xBA) = *(u16 *)(c + 0x10);
            *(s16 *)(p + 0xB8) = *(u16 *)(c + 0x12);
            *(u16 *)(c + 0x12) -= 0x80;
            *(s16 *)(p + 0xAE) = 9;
            p[0x9B] += 1;
        }
        break;
    case 5:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0)
        {
            *(s32 *)(d + 0x1C) |= 0x10000000;
            *(u16 *)(c + 0x14) |= 0xC;
            *(u16 *)(c + 0x10) |= 0x20;
            c[0xC] -= c[0xC] / *(s16 *)(p + 0xAE);
            c[0xD] -= c[0xD] / *(s16 *)(p + 0xAE);
            c[0xE] -= c[0xE] / *(s16 *)(p + 0xAE);
            if (*(s16 *)(p + 0xAE) == 1)
            {
                *(s16 *)(p + 0xAE) = 8;
                p[0x9B] += 1;
            }
        }
        break;
    case 6:
        *(s16 *)(p + 0xAE) -= 1;
        if (*(s16 *)(p + 0xAE) > 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            break;
        }
        if (*(s32 *)(p + 0xA0) != 0)
        {
            dl = D_800814A0;
            n = *(UnkNode **)(p + 0xA0);
            ((s16 *)p)[0x56] = 0;
            ((s32 *)p)[0x29] = 0;
            ((s32 *)p)[0x24] = 0;
            v = n->unk_1E;
            D_800814A0 = dl | 0x8000;
            n->unk_1E = v | 0x8000;
            if (k)
            {
                *(s32 *)(p + 0xA0) = 0;
            }
            else
            {
                *(s32 *)(p + 0xA0) = 0;
            }
        }
        *(s32 *)(d + 0x1C) &= ~0x10000000;
        *(s16 *)(c + 0x12) = *(u16 *)(p + 0xB8);
        *(s32 *)(c + 0xC) = *(s32 *)(p + 0xB4);
        *(s16 *)(c + 0x10) = *(u16 *)(p + 0xBA);
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        *(u16 *)(p + 0x98) &= 0xFFF7;
        *(s32 *)(d + 0x1C) |= 0x40000000;
        f = D_80176460;
        if (*(u8 **)(c + 0x2C) != f)
        {
            *(u8 **)(c + 0x2C) = f;
            func_80047784(c, f[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        g2 = (u8 *)&D_80083460;
        if (*(u32 *)(g2 + 0xC) == 0)
        {
            *(u16 *)(g2 + 0xA) -= 1;
            *(void **)(p + 0x8C) = func_b29_80171094;
            *(u16 *)(c + 0x1E) = 0x1000;
            *(u16 *)(c + 0x1C) = 0x1000;
            func_800A4ACC(d);
            d[0x73] = 0;
            d[0x72] = 0;
            d[0x6D] -= 1;
            *(u16 *)(d + 0x46) &= 0x7FFF;
            func_800A56E0(0xB4);
        }
        break;
    }
}

/* The banked room script's three-state glide, switching on p + 0x9B: the
   relinked twin of the landed func_b55_80172B4C in csrc/ovl_dng_b55.c
   (0.989), whose comment carries the measured spelling facts this shape
   relies on -- the three-statement first numerator, the second numerator
   left two-statement, `if (x > 0) x--;' in case 1 against `if (--x > 0)' in
   case 2, and the D_8006CCD8 index recomputed inline for both tables rather
   than held in a local.  Five deltas from that twin, all read off the
   listing: the two seeds are a POSITIVE `<< 19' here where b55 negates and
   shifts 15 (`negu'/`sll 15'); case 2's gate is `> 0' (`blez') where b55 has
   `!= 0' (`beqz'); both case-2 numerators shift by 16 rather than 15;
   func_800AAA54's fourth argument is this bank's D_801764B0; and the
   installed handler is func_b29_80171094.  179 words, 0 differing. */
void func_b29_80173770(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    s32 u;
    s32 w;

    switch (p[0x9B])
    {
    case 0:
        func_800AD4D0(d);
        b->unk_0C = D_8006CCD8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 19;
        b->unk_10 = D_8006CCE8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 19;
        p[0x9B] += 1;
        if (d[0x28] != 0)
        {
            if (*(u16 *)(c + 0x14) & 0x8000)
            {
                *(s16 *)(p + 0x96) = 0;
                p[0x9B] = 2;
                return;
            }
            *(s16 *)(p + 0x96) = (*(s32 *)(d + 0x1C) & 0x228) ? 8 : -1;
        }
        else
        {
            goto stop;
        }
        /* fallthrough */
    case 1:
        b->unk_0C -= b->unk_0C / 4;
        b->unk_10 -= b->unk_10 / 4;
        if (*(s16 *)(p + 0x96) > 0)
        {
            *(s16 *)(p + 0x96) -= 1;
        }
        else if (*(u16 *)(c + 0x14) & 0x6000)
        {
            *(s16 *)(p + 0x96) = 0;
        }
        if (*(s16 *)(p + 0x96) != 0)
        {
            return;
        }
        if (d[0x28] == 0)
        {
        stop:
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800AAA54(p, b, c, D_801764B0);
        }
        else
        {
            *(s16 *)(p + 0x96) = 8;
            p[0x9B] += 1;
        }
        return;
    case 2:
        if (*(s16 *)(p + 0x96) > 0)
        {
            u = c[0x24] << 6;
            w = *(s16 *)((u8 *)b + 0x2) - 0x20;
            u -= w;
            b->unk_0C = (u << 16) / *(s16 *)(p + 0x96);
            w = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - w) << 16) / *(s16 *)(p + 0x96);
        }
        if (--*(s16 *)(p + 0x96) > 0)
        {
            return;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        g = (u8 *)&D_80083460;
        if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
        {
            *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
        }
        *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
        return;
    }
}

/* A two-state fade-and-retire: state 0 refuses while D_8008346A says a
   transition is running, otherwise arms the renderable (+0x10 = 0x20,
   +0x12 -= 0x80, +0x14 |= 0xC), raises the record's 0x10000000, rings 0x805
   and sets a twelve-step ramp; state 1 decays the three colour bytes and the
   two scales towards zero and, on the last step or the slot's 0x8000,
   releases the engine's +0x10 slot and retires the record down one of two
   tails.  197 words, 0 differing, FIRST COMPILE.

   DONOR: the resident func_800AD058 (csrc/ovl_dungeon_800A4B88.c, 286 words),
   named by dngcallee.py at 11 of 11 symbols with a clean gap -- dngtwin
   returns nothing at 0.70.  This body is that function's case 2 verbatim,
   with its cases 0 and 1 merged into one arm and its case 3 absent, and it is
   `void' where the donor is a K&R `s32' returning 0/1.  Its three named facts
   all carried: the retire tail written out in BOTH arms rather than reached by
   `break', the D_80083460 pointer as a local, and the three divisions written
   out instead of cached.  Deltas: the colour walk DECAYS (`c[n] -= c[n] / s')
   where the donor walks towards 0x20, the ramp is twelve steps not sixteen,
   the func_800A56E0 argument is the plain 0x805 with no kind ternary, and the
   two scales get a `>>= 2' / `>>= 1' then `*= 3' pair the donor has not got.

   THREE MEASURED HERE, and two of them re-price the donor's:
   - the `g = (u8 *)&D_80083460' pointer local is load-bearing: naming the
     symbol at both sites is 196 words (one SHORT) / 6 rows.
   - the three `/ *(s16 *)(p + 0x96)' divisions must be written out; a cached
     `s16 n' divisor is 194 words / 30 rows.  The target reloads +0x96 for
     each one, which is the donor's fact holding.
   - `*= 3' and not `(x << 1) + x': the shift-add form is 196 / 15.
   MEASURED AND NOT MEASURABLE: the four scale statements in the order
   0x1C >>= 2, 0x1E >>= 1, 0x1C *= 3, 0x1E *= 3 (as below) and grouped per
   field (0x1C, 0x1C, 0x1E, 0x1E) BOTH measure 197 / 0, so sched's
   interleaving hides the source order and the listing cannot be read for it. */
void func_b29_80173A3C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;

    switch (p[0x9B])
    {
    case 0:
        if (D_8008346A != 0)
        {
            return;
        }
        p[0x9B] = 1;
        *(s16 *)(c + 0x10) = 0x20;
        *(s16 *)(c + 0x12) -= 0x80;
        *(u16 *)(c + 0x14) |= 0xC;
        *(u32 *)(d + 0x1C) |= 0x10000000;
        func_800A56E0(0x805);
        *(u32 *)(c + 0xC) = 0x808080;
        *(s16 *)(p + 0x96) = 0xC;
        /* fall through */
    case 1:
        c[0xC] -= c[0xC] / *(s16 *)(p + 0x96);
        c[0xD] -= c[0xD] / *(s16 *)(p + 0x96);
        c[0xE] -= c[0xE] / *(s16 *)(p + 0x96);
        *(s16 *)(c + 0x1C) = *(u16 *)(c + 0x1C) >> 2;
        *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) >> 1;
        *(s16 *)(c + 0x1C) = *(u16 *)(c + 0x1C) * 3;
        *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) * 3;
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;
        if (*(s16 *)(p + 0x96) > 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            return;
        }
        if ((*(s32 *)(d + 0x14) & 0x20000000) == 0)
        {
            g = (u8 *)&D_80083460;
            if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
            {
                *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
            }
        }
        if ((*(s32 *)(d + 0x14) & 0x4000) == 0)
        {
            func_800A2FE0(d);
            func_800A32A4(d);
            if (d[0x49] != 0 && (d[0x4B] & 0x20) == 0)
            {
                func_800B8228(*(s16 *)((u8 *)b + 0x2), *(s16 *)((u8 *)b + 0x6), *(s16 *)(d + 0x88), d + 0x48);
            }
            if ((s16)func_80042900((s8 *)d, 0x1B) == 0)
            {
                func_8009A3D0(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            }
            func_8009A028(d);
            *(u16 *)(d - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        if ((*(s32 *)(d + 0x14) & 0x20000000) == 0)
        {
            func_800ACF88(d);
        }
        func_800A2FE0(d);
        func_800A32A4(d);
        if ((s16)func_80042900((s8 *)d, 0x1B) == 0)
        {
            func_8009A3D0(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        }
        func_8009A028(d);
        *(u16 *)(d - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        func_800A56E0(0x609);
        break;
    }
}

/* A one-call forwarder with a tail store: func_800AB538 takes this
   function's own incoming $a0..$a3 untouched and p + 0xA2 is cleared after
   it returns. The empty-paren `s32 func_800AB538();' declaration already in
   this unit is what allows the argument-free call -- func_800AB538's landed
   definition is K&R with four parameters
   (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in the project
   disagrees with it. 11 words, 0 differing, on the first compile.
   THIS COPY'S OWN CONSTANT: 0xa2 -> 0xa6.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b29_80173D50(u8 *p)
{
    func_800AB538();
    *(s16 *)(p + 0xa6) = 0;
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB778's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b29_80173D7C(void)
{
    func_800AB778();
}

/* 14 words, 0 differing. */
void func_b29_80173D9C(u8 *p)
{
    if (func_800ABDBC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* The banked room script's three-state tail of the handler installed at
   p + 0x8C, switching on p + 0x9B: state 0 re-dresses the renderable from
   the D_80176470 facing table, state 1 is the long refusal chain, state 2
   hands the actor back to func_b29_80171094.  TWO SOURCES: the SHAPE is the
   landed func_b57_80174954 (csrc/ovl_dng_b57.c, 0.974) -- state 1 opened and
   closed with func_80042900 tests rather than the d[0x25] one, the
   func_800AA79C arm behind the g + 0x2 0x2008 gate, the
   D_80082E80 / func_8009FD40 / func_800A6D30 window, and the dress/flag/bump
   tail written out TWICE which gcc cross-jumps -- while every SYMBOL and
   CONSTANT is this unit's own already-landed func_b29_801741CC above
   (D_80176470 / D_80176478, func_b29_80174520, func_b29_80171094, and the
   0x80000 arm's p + 0xA6 / p + 0xAC where b57 has 0xA2 / 0x9E).  That split
   is the brief's rule applied: b57 and this body have the same frame
   (-0x28, {s0,s1,s2,s3,s4,ra}) but a different save ORDER, so the shape
   facts carry and only the alias names differ.

   ONE DELTA FROM BOTH, and it is the whole of the 254 against b57's 241: a
   block of FOUR plain calls to func_b29_80175060(p, b) -- four `jal' with
   identical argument setup, no counter and no loop, so four statements and
   not an unrolled loop (gcc 2.7.2 at -O2 does not unroll).  IT IS WRITTEN
   OUT TWICE, in state 0's `(c + 0x14 & 0xE000) == 0' arm and again as
   state 2's, and jump.c cross-joins the two copies into the single block at
   .Lb29_80174178.  Three measured facts about it, in the order they came off
   the residue:

   1. THE ARMS OF STATE 2'S GATE ARE THE OTHER WAY ROUND from the obvious
      reading.  `if ((c + 0x14 & 0xE000) == 0) { four calls; return; }'
      followed by the D_80083460 decrement is 255 words and 57 aligned
      differences -- the whole decrement/store block emitted after the calls
      instead of before, plus a `j'/`nop' pair it does not need.  Written
      `if (... != 0) { decrement; store; return; }' with the four calls after
      it, 254 words.

   2. THE SECOND COPY IN STATE 0 IS WHAT MAKES THE REGISTERS FALL OUT RIGHT,
      and it is not a device -- the cross-joined block is in the target, so
      the branch at word 29 PROVES the arm runs the calls.  With state 0's
      arm a bare `return' it is 254 words and 29 aligned differences, every
      row `b' and `c' exchanged between $s1 and $s2.  `-da' on this body
      prices it exactly: `c' is 18 refs over 306 insns (4*18/306 = 0.2353)
      against `b's 10 over 130 (3*10/130 = 0.2308), a 2% margin the wrong
      way, and the four extra `b' references in state 0's copy take `b'
      over it.

   3. THE DEVICE THAT ALSO FIXES IT IS WRONG, and measuring it was how I found
      the real spelling.  A `do { } while (0)' reference bump round ONE or TWO
      of the four calls reaches 254 words / 1 aligned difference -- that one
      row being word 29's branch, which is fact 2 showing through -- and round
      ALL FOUR it overshoots to 33, because `p' then passes `c' too
      (4*24/407 = 0.2359 against 0.2353).  A device that leaves exactly one
      row standing is a device covering for a missing statement.

   254 words, 0 differing. */
void func_b29_80173DD4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *h;
    u8 *k;
    u8 *k2;
    u8 *m;
    u8 *e;
    s32 v;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            func_b29_80175060(p, b);
            func_b29_80175060(p, b);
            func_b29_80175060(p, b);
            func_b29_80175060(p, b);
            return;
        }
        *(u8 **)(c + 0x2C) = D_80176470;
        func_80047784(c, D_80176470[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        h = (u8 *)&D_80083460;
        *(u16 *)(h + 0xA) -= 1;
        p[0x9B] += 1;
        return;
    case 1:
        if ((s16)func_80042900((s8 *)d, 1) == 0)
        {
            *(u8 **)(c + 0x2C) = D_80176478;
            func_80047784(c, D_80176478[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7],
                          0);
            *(s32 *)(d + 0x1C) |= 0x40000;
            if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
                return;
            }
            p[0x9B] += 1;
            k = (u8 *)&D_80083460;
            *(u16 *)(k + 0xA) += 1;
            return;
        }
        g = (u8 *)&D_80083460;
        if ((*(u16 *)(g + 0x2) & 0x1000) != 0)
        {
            return;
        }
        if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, NULL) != 0)
        {
            return;
        }
        if (d[0x25] == 0)
        {
            if ((*(u16 *)(g + 0x2) & 0x2008) != 0)
            {
                return;
            }
            func_800AA79C(p, b, c, d);
            return;
        }
        if ((s16)func_800A2C34(d) != 0)
        {
            return;
        }
        v = *(s32 *)(d + 0x1C);
        if ((v & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        if ((v & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xA6);
            *(s16 *)(p + 0xA6) = 0;
            *(s16 *)(p + 0xAC) = 0;
            func_b29_80174520(p, (u8 *)b, c, d);
            return;
        }
        if (*(s8 *)(d + 0x6D) == 0)
        {
            return;
        }
        if ((s16)func_800A2C34(d) != 0 &&
            (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
        {
            return;
        }
        func_800A9A0C(d);
        func_800A9A04(d);
        if ((s16)func_80042900((s8 *)d, 1) != 0)
        {
            e = D_80082E80;
            if (*(s8 *)(c + 0x26) != *(s8 *)(e + 0x26) || *(s8 *)(c + 0x26) < 0)
            {
                if ((s16)func_8009FD40(e, c) >= 2)
                {
                    goto again;
                }
            }
            if ((func_800A6D30() & 7) == 0)
            {
                func_80042B68((s8 *)d, 1);
            }
        }
    again:
        if ((s16)func_80042900((s8 *)d, 1) != 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_80176478;
        func_80047784(c, D_80176478[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s32 *)(d + 0x1C) |= 0x40000;
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
            return;
        }
        p[0x9B] += 1;
        k2 = (u8 *)&D_80083460;
        *(u16 *)(k2 + 0xA) += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            m = (u8 *)&D_80083460;
            *(u16 *)(m + 0xA) -= 1;
            *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
            return;
        }
        func_b29_80175060(p, b);
        func_b29_80175060(p, b);
        func_b29_80175060(p, b);
        func_b29_80175060(p, b);
        return;
    }
}

/* The banked room script's three-state tail of the handler installed at
   p + 0x8C, switching on the state index at p + 0x9B: state 0 re-dresses the
   renderable from the D_80176470 facing table, state 1 is the long refusal
   chain, state 2 hands the actor back to func_b29_80171094. The landed
   func_b05_80173BEC (csrc/ovl_dng_b05.c) is the twin -- like this copy it
   opens state 1 with the same d[0x25] test that closes it, so the
   dress/flag/bump tail is written out twice, and it carries the same
   `*(s32 *)(d + 0x1C) |= 0x40000' at both dress sites. Read its comment for
   the mechanism: the facing table named directly at all three sites rather
   than held in a `u8 *' local (6 differing there), `&D_80083460' as separate
   pointer locals per arm (160 differing shared there), and the `p[0x9B] += 1'
   bump as a `goto' label inside the switch (177 differing after the switch
   there).

   Two deltas from that twin, both read off the listing: state 2 clears only
   bit 3 of d + 0x1C (`addiu $v1, $zero, -0x9') where func_b05_80173BEC
   clears 0x208, and the 0x80000 arm has a six-word block between
   func_800AA888 and the bank-local func_b29_80174520 -- p + 0x92 reduced by
   p + 0xA2 as halfwords (both reads `lhu', so both are unsigned), then
   p + 0xA2 and p + 0x9E cleared. p + 0x92 is READ BEFORE p + 0xA2 IS
   CLEARED in the listing, which is the order the three statements are
   written in. 213 words, 0 differing, on the first compile; the six-word
   block and the `~8' account for the 213 against the twin's 207.
   THIS COPY'S OWN CONSTANT: 0xa2 -> 0xa6 at 2 sites, 0x9e -> 0xac.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b29_801741CC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *h;
    u8 *j;
    u8 *k;
    s32 v;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        h = (u8 *)&D_80083460;
        *(u16 *)(h + 0xA) -= 1;
        *(u8 **)(c + 0x2C) = D_80176470;
        func_80047784(c, D_80176470[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        goto bump;
    case 1:
        if (d[0x25] != 0)
        {
            *(u8 **)(c + 0x2C) = D_80176478;
            func_80047784(c, D_80176478[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s32 *)(d + 0x1C) |= 0x40000;
            j = (u8 *)&D_80083460;
            *(u16 *)(j + 0xA) += 1;
            goto bump;
        }
        g = (u8 *)&D_80083460;
        if ((*(u16 *)(g + 0x2) & 0x1000) != 0)
        {
            return;
        }
        if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, NULL) != 0)
        {
            return;
        }
        if ((s16)func_800A2C34(d) != 0)
        {
            return;
        }
        v = *(s32 *)(d + 0x1C);
        if ((v & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        if ((v & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xa6);
            *(s16 *)(p + 0xa6) = 0;
            *(s16 *)(p + 0xac) = 0;
            func_b29_80174520(p, (u8 *)b, c, d);
            return;
        }
        if (*(s8 *)(d + 0x6D) == 0)
        {
            return;
        }
        if ((s16)func_800A2C34(d) != 0 &&
            (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
        {
            return;
        }
        func_800A9A0C(d);
        func_800A9A04(d);
        if (d[0x25] == 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_80176478;
        func_80047784(c, D_80176478[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s32 *)(d + 0x1C) |= 0x40000;
        *(u16 *)(g + 0xA) += 1;
    bump:
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        k = (u8 *)&D_80083460;
        *(u16 *)(k + 0xA) -= 1;
        *(s32 *)(d + 0x1C) &= ~8;
        *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
        return;
    }
}

/* The four-argument installer's banked twin: func_800DA660 in the resident
   overlay is its first half verbatim, and this one adds the gate's `else`.
   50 words, 0 differing.
   THE `(s16)` CAST ON func_800AD9B4 IS THE ONE LOAD-BEARING SPELLING: the
   target tests the result as a halfword, `sll $v0, 16` then `blez` with no
   `sra`. Written `func_800AD9B4(c, d) > 0` it is 49 words / 38 differing.
   Measured and equal at 50 words / 0 differing, so none of these is the
   reason it lands: passing the four arguments explicitly to func_800AC82C
   (they are already in $a0..$a3, and the declaration is empty-paren, so the
   call emits the bare `jal` either way); hoisting D_80176460 into a local as
   ovl_dungeon_800B348C.c does; splitting the `&&` into nested `if`s; reading
   the +0x1C flag word as `u32` instead of `s32`. */
void func_b29_80174520(u8 *p, u8 *b, u8 *c, u8 *d)
{
    if (func_800AC82C() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
        }
    }
    else if (*(u8 **)(c + 0x2C) == D_80176470 && (*(s32 *)(d + 0x1C) & 0x208) == 0)
    {
        *(u8 **)(c + 0x2C) = D_80176460;
        func_80047784(c, D_80176460[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    }
}

/* A two-gate handler installer: the outer gate is called with no arguments at
   all -- no instruction sets up $a0..$a3 before it -- so the four incoming
   registers reach it untouched, and the inner gate is handed the third and
   fourth parameters. The second parameter is never mentioned. The inner
   result is read as a halfword: `sll 16` with no `sra` and a `blez` is
   `(s16)x > 0`. Same shape as the landed func_800D9C18 in
   csrc/ovl_dungeon_800D50FC.c. 25 words, 0 differing.

   The handler field is written through a `u8 *` rather than UnkDungeonActor,
   whose typedef lives in csrc/ovl_dungeon_decls.h and is not in this unit's
   context; `*(u32 *)(p + 0x8C) = (u32)f` is the spelling the landed
   func_800D991C tail already uses for the same store. */
void func_b29_801745E8(u8 *p, void *b, void *c, void *d)
{
    if (func_800AC010() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b29_80171094;
        }
    }
}

/* 14 words, 0 differing. */
void func_b29_8017464C(u8 *p)
{
    if (func_800AC480(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* 14 words, 0 differing. */
void func_b29_80174684(u8 *p)
{
    if (func_800AC5C8(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* 14 words, 0 differing. */
void func_b29_801746BC(u8 *p)
{
    if (func_800ACE34(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* 14 words, 0 differing. */
void func_b29_801746F4(u8 *p)
{
    if (func_800AB464(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* 14 words, 0 differing. */
void func_b29_8017472C(u8 *p)
{
    if (func_800AC7EC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b29_80171094;
    }
}

/* func_b29_80174AF4's and func_b29_80174D2C's third sibling: the same
   three-state +0x9B hand-off, for the func_b29_80175AF4 burst and the 0x708
   cue, with a FLINCH BLOCK the other two have not got -- on the slot's 0x8000
   in state 0 and on the counter running out in state 1 it runs
   func_b29_80176258 / func_b29_801761AC on the record's +0x60 target and
   narrates the result through func_b29_801763CC or func_b29_80176330.
   228 words, 0 differing, FIRST COMPILE.

   SOURCE: this unit's own landed func_b29_80174AF4 (142 words), found by
   dngcallee.py at 7 of 7 symbols -- it and func_b29_80174D2C are the only two
   rows and both are in this file.  func_b29_80174AF4's countdown fact (the
   test must be on a SIGNED short) is inherited unchanged and not re-measured.
   The 86 extra words are the flinch block, written out TWICE because it
   appears in two states; jump2 cross-joins the shared
   `*(s16 *)(p + 0x96) = K; p[0x9B] += 1;' tail of states 0 and 1 by itself.

   TWO MEASURED HERE:
   - `*(u8 **)(d + 0x60)' is re-read at EVERY site in the flinch block, five
     times per copy.  Hoisting it into one pointer local for state 0's copy is
     225 words -- THREE SHORT -- and 8 rows.
   - state 1's second disjunct is `& 0x8000', not the `| 0x8000' that
     func_b29_80174AF4 records as a `&'-for-`|' typo in its own copy: the OR
     here is 228 words / 1 row (the one `ori'/`andi' word).  So this bank has
     the typo in exactly one of its three copies, which is what
     func_b29_80174D2C's comment already concluded from the other direction. */
void func_b29_80174764(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u16 *)(c + 0x14) |= 0x6000;
            if ((*(s32 *)(d + 0x14) & 0x4000) != 0)
            {
                if (func_b29_80176258(*(u8 **)(d + 0x60)) != 0)
                {
                    func_b29_801763CC(1, *(u8 **)(d + 0x60));
                }
                else
                {
                    func_b29_801763CC(0, *(u8 **)(d + 0x60));
                }
            }
            else if ((*(s32 *)(*(u8 **)(d + 0x60) + 0x14) & 0x4000) != 0)
            {
                if (func_b29_801761AC(*(u8 **)(d + 0x60)) != 0)
                {
                    func_b29_80176330(1, *(u8 **)(d + 0x60));
                }
                else
                {
                    func_b29_80176330(0, *(u8 **)(d + 0x60));
                }
            }
            else
            {
                func_b29_801761AC(*(u8 **)(d + 0x60));
            }
            p[0x9B] = 2;
            return;
        }
        if ((*(s8 *)(c + 0x4) == 1 && (*(u16 *)(c + 0x14) & 0x1000) != 0) ||
            (*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            func_b29_80175AF4(p, b, c);
            if ((*(s32 *)(d + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(1, d);
            }
            else if ((*(s32 *)(*(u8 **)(d + 0x60) + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(0, d);
            }
            func_800A56E0(0x708);
            *(s16 *)(p + 0x96) = 0x20;
            p[0x9B] += 1;
        }
        break;
    case 1:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            if ((*(s32 *)(d + 0x14) & 0x4000) != 0)
            {
                if (func_b29_80176258(*(u8 **)(d + 0x60)) != 0)
                {
                    func_b29_801763CC(1, *(u8 **)(d + 0x60));
                }
                else
                {
                    func_b29_801763CC(0, *(u8 **)(d + 0x60));
                }
            }
            else if ((*(s32 *)(*(u8 **)(d + 0x60) + 0x14) & 0x4000) != 0)
            {
                if (func_b29_801761AC(*(u8 **)(d + 0x60)) != 0)
                {
                    func_b29_80176330(1, *(u8 **)(d + 0x60));
                }
                else
                {
                    func_b29_80176330(0, *(u8 **)(d + 0x60));
                }
            }
            else
            {
                func_b29_801761AC(*(u8 **)(d + 0x60));
            }
            *(s16 *)(p + 0x96) = 4;
            p[0x9B] += 1;
        }
        break;
    case 2:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            func_800AD594(d, 0x400);
            func_800A2B04(b, c[0x24], c[0x25]);
            *(s32 *)(p + 0x8C) = (u32)func_b29_80171094;
            D_8008346C = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        else
        {
            return;
        }
        break;
    }
    if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
    {
        *(u8 **)(c + 0x2C) = D_80176460;
        func_80047784(c, D_80176460[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(p + 0x98) &= 0xFFF7;
    }
}

/* The +0x9B hand-off this bank parks at the actor's +0x8C while the func_b29_
   80175D04 burst runs: state 0 either escapes on the slot's 0x8000 or fires
   the burst and the func_b29_801762A4 message, state 1 counts 0x20 frames
   down, state 2 counts four more and then hands the actor back to
   func_b29_80171094 through func_800AD594 / func_800A2B04.  Every surviving
   path re-dresses the slot from the bank-local D_80176460 and drops 0x8 in
   p + 0x98.  142 words, 0 differing.

   NO TWIN AT ANY RATIO.  The dress tail and the facing-table idiom are this
   unit's own landed func_b29_80171FFC's, NAMED DIRECTLY at both sites as the
   dispatcher's note for this unit requires (the listing's single
   `addiu $a1, $a1, %lo(D_80176460)' feeding both the `sw 0x2C' and the index
   `addu' is cse unifying two direct references, not a local).

   ONE MEASURED FACT: THE COUNTDOWN TEST MUST BE ON A SIGNED SHORT.
   `(s16)(--*(u16 *)(p + 0x96)) == 0' -- the spelling this unit's other bodies
   and b16/b18 use for the same counter -- is 142 words and 2 aligned rows,
   both of them `andi $v0, $v0, 0xFFFF' where the target has `sll $v0, $v0,
   16'.  The two are the same test of the low 16 bits and that is exactly why
   it is cheap to get wrong: the `sll' is the residue of a SIGN extension
   combine then folded, so the compared value has to be signed.
   NOT MEASURABLE which signed spelling: `(--*(s16 *)(p + 0x96)) == 0',
   a separate `*(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;' followed by
   `*(s16 *)(p + 0x96) == 0', and `(s16)(*(s16 *)(p + 0x96) =
   *(u16 *)(p + 0x96) - 1) == 0' all measure 142 / 0.

   NOT A LEVER BUT WORTH RECORDING, because it reads as a decompilation error
   and is not one: state 1's second disjunct really is
   `(*(u16 *)(c + 0x14) | 0x8000) != 0' with an OR, not an AND.  The listing
   has `ori $v0, $v0, 0x8000' followed by `beqz', a test that can never
   succeed, and the fall-through from it is the body the first disjunct
   branches to -- so the whole second test is dead code that cc1psx emitted
   anyway.  An `andi' there would be one word in the same place and would
   NOT measure 0.  Read it as a `&'-for-`|' typo in the original. */
void func_b29_80174AF4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u16 *)(c + 0x14) |= 0x6000;
            p[0x9B] = 2;
            return;
        }
        if ((*(s8 *)(c + 0x4) == 1 && (*(u16 *)(c + 0x14) & 0x1000) != 0) ||
            (*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            func_b29_80175D04(p, b, c);
            if ((*(s32 *)(d + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(1, d);
            }
            else if ((*(s32 *)(*(u8 **)(d + 0x60) + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(0, d);
            }
            func_800A56E0(0x80D);
            *(s16 *)(p + 0x96) = 0x20;
            p[0x9B] += 1;
        }
        break;
    case 1:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) | 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 4;
            p[0x9B] += 1;
        }
        break;
    case 2:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            func_800AD594(d, 0x400);
            func_800A2B04(b, c[0x24], c[0x25]);
            *(s32 *)(p + 0x8C) = (u32)func_b29_80171094;
            D_8008346C = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        else
        {
            return;
        }
        break;
    }
    if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
    {
        *(u8 **)(c + 0x2C) = D_80176460;
        func_80047784(c, D_80176460[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(p + 0x98) &= 0xFFF7;
    }
}

/* func_b29_80174AF4's twin: the same three-state +0x9B hand-off for the other
   burst.  The two listings differ in EXACTLY TWO WORDS -- the `jal' names
   func_b29_80175F60 instead of func_b29_80175D04, and state 1's second
   disjunct is `andi $v0, $v0, 0x8000' where func_b29_80174AF4 has
   `ori $v0, $v0, 0x8000'.  142 words, 0 differing.

   That second word SETTLES THE `|'-FOR-`&' QUESTION func_b29_80174AF4's
   comment raises: this copy has the sensible
   `(*(u16 *)(c + 0x14) & 0x8000) != 0' and its sibling really does have the
   OR, so the OR is a typo in one of two otherwise identical routines and not
   something cc1psx did.  The signed-countdown fact is func_b29_80174AF4's and
   is not re-measured here. */
void func_b29_80174D2C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u16 *)(c + 0x14) |= 0x6000;
            p[0x9B] = 2;
            return;
        }
        if ((*(s8 *)(c + 0x4) == 1 && (*(u16 *)(c + 0x14) & 0x1000) != 0) ||
            (*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            func_b29_80175F60(p, b, c);
            if ((*(s32 *)(d + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(1, d);
            }
            else if ((*(s32 *)(*(u8 **)(d + 0x60) + 0x14) & 0x4000) != 0)
            {
                func_b29_801762A4(0, d);
            }
            func_800A56E0(0x80D);
            *(s16 *)(p + 0x96) = 0x20;
            p[0x9B] += 1;
        }
        break;
    case 1:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 4;
            p[0x9B] += 1;
        }
        break;
    case 2:
        if ((--*(s16 *)(p + 0x96)) == 0 || (*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            func_800AD594(d, 0x400);
            func_800A2B04(b, c[0x24], c[0x25]);
            *(s32 *)(p + 0x8C) = (u32)func_b29_80171094;
            D_8008346C = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        else
        {
            return;
        }
        break;
    }
    if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
    {
        *(u8 **)(c + 0x2C) = D_80176460;
        func_80047784(c, D_80176460[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(p + 0x98) &= 0xFFF7;
    }
}

/* A projectile step: bump the payload's +0x0 tick, advance the owning slot
   through func_800478B8, and either retire the pair (+0x6000 in the slot's
   +0x14 flags) or integrate one frame of motion -- the +0x6 speed gains +0x8
   of acceleration and the vector's x/y take sin/cos of the +0x4 heading.
   63 words, 0 differing.

   NO TWIN AT ANY RATIO: dngtwin and xsibs both return nothing for every stub
   in this unit, so the shape came off the listing.  The IDIOM came from
   dngcallee.py on D_800814A0 / func_800478B8 / func_800644B8 / func_80064584,
   which names twelve bodies at 4 of 4 symbols; csrc/ovl_dng_b16.c's
   func_b16_80173738 and csrc/ovl_dng_b18.c's func_b18_801741A0 are the two
   carved ones with this frame, and the retire pair
   `*(u16 *)(p - 0x2) |= 0x8000; D_800814A0 |= 0x8000;' is theirs verbatim.

   THE ONE FACT THAT COST ANYTHING IS THE POSITION OF THE +0xA STORE, and it
   is a scheduling position, not a readable one.  `*(s16 *)((u8 *)m + 0xA) -= 2'
   must be the LAST statement in the else arm even though the listing shows it
   between the second `mult' and the second `lw' -- sched1 hoists it into the
   multiply's latency gap from there.  Written where the listing shows it
   (between the two vector stores) it is 63 words / 15 rows; written FIRST in
   the arm it is 69 words / 39.  A three-slot sweep with one minimum, so the
   brief's positional-sweep procedure applies and the listing's order is not
   the source's.

   Three more measured, all from the clean body:
   - `* 0x100' on the unk_04 product, NOT `<< 8': the shift form is 62 words
     (one SHORT) and 13 rows.  This is the brief's "a constant multiply by a
     power of two is the same tree as the shift" rule FAILING, because the
     operand here is a `mult' result: with `* 0x100' cc1psx keeps `mflo $a3'
     then `sll $v1, $a3, 8', and with `<< 8' it folds the shift differently and
     loses a word.
   - `>> 4' on the sin/cos result, not `/ 16': the divide is 66 words / 33,
     because func_80064584's result is signed and a signed divide needs the
     negative-bias correction the target has not got.
   - the +0x6 speed is RE-READ for each product.  Keeping the summed value in
     an `s16' local and multiplying by that is 64 words / 35 rows; the target
     has `sh $v0, 0x6($s1)' followed by two `lh $v1, 0x6($s1)' reloads, which
     cse cannot unify across the two calls. */
void func_b29_80174F64(u8 *e, UnkVec *m, u8 *r)
{
    *(s16 *)(e + 0x0) = *(u16 *)(e + 0x0) + 1;
    func_800478B8(r);
    if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(e - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    else
    {
        *(s16 *)(e + 0x6) = *(u16 *)(e + 0x6) + *(u16 *)(e + 0x8);
        m->unk_00 = m->unk_0C + ((func_80064584(*(s16 *)(e + 0x4)) >> 4) * *(s16 *)(e + 0x6)) * 0x100;
        m->unk_04 = m->unk_10 + ((func_800644B8(*(s16 *)(e + 0x4)) >> 4) * *(s16 *)(e + 0x6)) * 0x100;
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)m + 0xA) - 2;
    }
}

/* The 0x212 spawner driven by func_b29_80174F64: allocate the node, seed its
   payload with a random 0..0xFFF heading and a speed of 4, dress the slot
   0x60/0x60/0x60 from D_800DEA68 and D_80045340 at 0x1000 scale with a random
   spin, then copy the caller's whole UnkVec in, make the vector's +0xC/+0x10
   velocity a copy of its own +0x0/+0x4 position and overwrite its +0xA
   halfword from the actor's +0x88.  Returns the node, or NULL.
   89 words, 0 differing, FIRST COMPILE.

   DONOR: csrc/ovl_dng_b28.c's func_b28_80174084, found by the callee-set
   intersection on D_800DEA68 (dngtwin's two rows for this stub, func_s44_
   80025270 at 0.733 and func_s28_80025614 at 0.728, are both the wrong
   routine).  Its whole 0x212 dress block is reproduced here in the same order
   -- colour, `|= 0xC', `|= 0x20', func_8003DB94, func_800478B8, the +0x1A
   spin, +0x1E, +0x1C, func_8004491C -- and its `*m = *b' struct assignment
   with it.  Deltas: colour 0x60 as ONE WORD store, no SVECTOR projection, no
   loop, two extra payload stores, and this body RETURNS the node.

   PROTOTYPE CHANGED: this unit's declaration block had
   `void func_b29_80175060(u8 *, UnkVec *);' and the body returns the node, so
   it is now `UnkNode *'.  Both landed callers (the two four-call blocks in
   func_b29_80173770 and func_b29_80174520) discard the result and were
   re-verified at 0 differing.

   TWO MEASURED FACTS, both priced from the clean body, and both confirm the
   donor's:
   - `rand() % 0x1000', NOT `rand() & 0xFFF': the mask is 78 words -- ELEVEN
     short -- and 77 rows, because the target has the signed-modulo bias
     correction (`bgez / addiu 0xFFF / sra 12 / sll 12 / subu') at both sites.
     b28 priced the same spelling at 111/9 on its own body, so the DIRECTION
     transfers and the magnitude does not.
   - the grey is ONE WORD, `*(u32 *)(r + 0xC) = 0x606060': b28's three
     descending byte stores are 90 words / 74 rows here.  This is the same
     split csrc/ovl_dng_b29.c's own func_b29_801752EC records for 0x808080, so
     the whole-word form is this bank's idiom and the byte form is b28's. */
UnkNode *func_b29_80175060(u8 *p, UnkVec *b)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_80174F64;
        e = n->payload;
        *(s16 *)(e + 0x4) = rand() % 0x1000;
        *(s16 *)(e + 0x8) = 4;
        r = (u8 *)n->unk_0C;
        *(u32 *)(r + 0xC) = 0x606060;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_8003DB94(r, D_800DEA68, 0);
        func_800478B8(r);
        *(s16 *)(r + 0x1A) = rand() % 0x1000;
        *(s16 *)(r + 0x1E) = 0x1000;
        *(s16 *)(r + 0x1C) = 0x1000;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *m = *b;
        m->unk_0C = m->unk_00;
        m->unk_10 = m->unk_04;
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x88);
        return n;
    }
    return NULL;
}

/* The step for the node func_b29_801752EC spawns: bump the payload's +0x0
   tick, retire the pair at tick 8, and until then jitter the slot's +0x12
   palette index by the heading's low three bits -- with a +8 bias once the
   tick reaches 6, and the caller's vector advanced by its own +0xC/+0x10 bias
   only BEFORE that.  74 words, 0 differing.  2 members by hand, not dngfam:
   func_b29_80175480 is the identical body with sprite 0x31 for 0x30, and the
   two listings differ in exactly ONE WORD (`addiu $a1, $zero, 0x30').

   NO TWIN AT ANY RATIO.  The idiom is this unit's own landed
   func_b29_801752EC, which spawns this node: the `(heading + K) % 8' index,
   the `*(u16 *)(e - 0x2) |= 0x8000; D_800814A0 |= 0x8000;' retire pair, and
   the `b->unk_00 += b->unk_0C; b->unk_04 += b->unk_10;' vector tail are all
   its.

   TWO MEASURED FACTS, AND THE FIRST IS THE EXPENSIVE ONE.

   1. `k + 6' MUST GO THROUGH A LOCAL DECLARED INSIDE EACH ARM.  Written
      inline, in any of four spellings -- `e4 + (k + 6)', `e4 + k + 6',
      `k + 6 + e4', `(k + 6) + e4' -- the body is 76 words (TWO load-delay
      `nop's too many) and 12 aligned rows, because fold reassociates all four
      to the same `(e4 + 6) + k' and the `addiu' then DEPENDS on the
      `lh $v1, 0x4($a0)' instead of being free to fill its delay slot.  Four
      spellings at the identical residue is the brief's "if two spellings of
      one operator read the same number, that operator is not the fault";
      what fixes it is a statement boundary, not an operator.  The local's
      SCOPE is load-bearing and it is local-alloc.c:1759, not a tie-break:
      declared ONCE at function scope and assigned in both arms it is 74
      words / 9 rows, and declared inside each arm it is 0.  Priced and
      rejected: `(s16)(k + 6)' to block fold with a conversion, 78 / 58; and
      `s32 k' with the sign extension written as `(s16)(...)' on the tick
      assignment, 75 / 58.

   2. THE TICK IS AN `s16' LOCAL, not a re-read of `*(s16 *)(e + 0x0)'.  The
      target's `sh $v0, 0x0($a0)' is followed by `sll 16 / sra 16' on the
      SAME register, which is the sign extension of a short local's value for
      the two `slti' tests, and the store uses the unextended one. */
void func_b29_801751C4(u8 *e, UnkVec *b, u8 *r)
{
    s16 k;

    k = *(u16 *)(e + 0x0) + 1;
    *(s16 *)(e + 0x0) = k;
    if (k >= 8)
    {
        *(u16 *)(e - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    else
    {
        if (k >= 6)
        {
            s32 j;

            j = k + 6;
            *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + j) % 8 + 8;
        }
        else
        {
            s32 j;

            j = k + 6;
            *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + j) % 8;
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
        }
        func_800478B8(r);
        if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
        {
            func_80047784(r, 0x30, 0);
        }
    }
}

/* Spawns the 0x312 node for the 0x30 sprite, gives it func_b29_801751C4 as
   its step, seeds two halfwords of the node's own payload from the actor's
   +0x2A heading and +0xB0, dresses the slot and copies the caller's vector
   into it with its own +0xC/+0x10 bias.  101 words, 0 differing.
   2 members (dngfam.py); func_b29_801755A8 is the other.

   TWIN: the landed func_b44_80174BC8 / func_b44_80174A6C in
   csrc/ovl_dng_b44.c, which CALLEE.txt found at 4 of 4 symbols -- dngtwin
   scores it 0.606, below anything worth opening.  Both of b44's stated
   facts HOLD as stated: the success path INSIDE the `if' with `return NULL'
   after it (b44 prices the early-return spelling at 69 differing), and
   `*m = *b' as a struct assignment.  Deltas from it: a payload pointer
   `e = n->payload' with two halfwords written at e+4 and e+6; the grey is
   ONE WORD store, `*(u32 *)(r + 0xC) = 0x808080', where b44 writes three
   separate 0x80 bytes at 0xE/0xD/0xC; r + 0x6 is -1 and not 1; an extra
   `*(u16 *)(r + 0x14) |= 0x100' ahead of the dress block; sprite 0x30; and
   no func_8003DE58 call at all, the tail being just
   `m->unk_00 += m->unk_0C; m->unk_04 += m->unk_10;'.

   ONE MEASURED FACT, AND IT IS POSITIONAL EVIDENCE FROM A MODULO.
   `*(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + 6) % 8;'
   must sit IMMEDIATELY AFTER the `|= 0x100' and BEFORE the 0xC / 0x1E /
   0x1C / 0x6 dress stores.  Written after them -- which is where the
   listing's `sh $v0, 0x12($a0)' appears -- it is 101 words and 26 aligned
   differences.  The reason is that the `% 8' opens a basic block (the
   `bgez' on the numerator correction), so ITS position is fixed by source
   order and visible, while everything after that join is one block the
   scheduler reshuffles freely.  So a store sitting next to a modulo is
   positional evidence and the rest of a dress block is not.

   Also load-bearing, and not a lever but a type fact: the +0x2A heading
   must pass through an s16 LOCAL -- `t = *(s16 *)(p + 0x2A) % 0x1000;' then
   `*(s16 *)(e + 0x4) = t >> 9;' -- because the target's `sll 16 / sra 25'
   pair is a sign extension of the 16-bit value, and
   `(*(s16 *)(p + 0x2A) % 0x1000) >> 9' as one int expression is a bare
   `sra 9'. */
UnkNode *func_b29_801752EC(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;
    s16 t;

    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_801751C4;
        func_8004491C(n, (u32)D_80045340);
        e = n->payload;
        t = *(s16 *)(p + 0x2A) % 0x1000;
        *(s16 *)(e + 0x4) = t >> 9;
        *(s16 *)(e + 0x6) = *(u16 *)(p + 0xB0);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(u16 *)(r + 0x14) |= 0x100;
        *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + 6) % 8;
        *(u32 *)(r + 0xC) = 0x808080;
        *(s16 *)(r + 0x1E) = 0x1000;
        *(s16 *)(r + 0x1C) = 0x1000;
        *(s16 *)(r + 0x6) = -1;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_80047784(r, 0x30, 0);
        m = n->unk_08;
        *m = *b;
        m->unk_00 += m->unk_0C;
        m->unk_04 += m->unk_10;
        return n;
    }
    return NULL;
}

/* func_b29_801751C4's twin, the step for the node func_b29_801755A8 spawns.
   The two listings differ in EXACTLY ONE WORD -- sprite 0x31 for 0x30 -- so
   every fact in func_b29_801751C4's comment above holds here unchanged and
   none of them is re-measured.  74 words, 0 differing. */
void func_b29_80175480(u8 *e, UnkVec *b, u8 *r)
{
    s16 k;

    k = *(u16 *)(e + 0x0) + 1;
    *(s16 *)(e + 0x0) = k;
    if (k >= 8)
    {
        *(u16 *)(e - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    else
    {
        if (k >= 6)
        {
            s32 j;

            j = k + 6;
            *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + j) % 8 + 8;
        }
        else
        {
            s32 j;

            j = k + 6;
            *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + j) % 8;
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
        }
        func_800478B8(r);
        if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
        {
            func_80047784(r, 0x31, 0);
        }
    }
}

/* Spawns the 0x312 node for the 0x30 sprite, gives it func_b29_80175480 as
   its step, seeds two halfwords of the node's own payload from the actor's
   +0x2A heading and +0xB0, dresses the slot and copies the caller's vector
   into it with its own +0xC/+0x10 bias.  101 words, 0 differing.
   2 members (dngfam.py); func_b29_801755A8 is the other.

   TWIN: the landed func_b44_80174BC8 / func_b44_80174A6C in
   csrc/ovl_dng_b44.c, which CALLEE.txt found at 4 of 4 symbols -- dngtwin
   scores it 0.606, below anything worth opening.  Both of b44's stated
   facts HOLD as stated: the success path INSIDE the `if' with `return NULL'
   after it (b44 prices the early-return spelling at 69 differing), and
   `*m = *b' as a struct assignment.  Deltas from it: a payload pointer
   `e = n->payload' with two halfwords written at e+4 and e+6; the grey is
   ONE WORD store, `*(u32 *)(r + 0xC) = 0x808080', where b44 writes three
   separate 0x80 bytes at 0xE/0xD/0xC; r + 0x6 is -1 and not 1; an extra
   `*(u16 *)(r + 0x14) |= 0x100' ahead of the dress block; sprite 0x30; and
   no func_8003DE58 call at all, the tail being just
   `m->unk_00 += m->unk_0C; m->unk_04 += m->unk_10;'.

   ONE MEASURED FACT, AND IT IS POSITIONAL EVIDENCE FROM A MODULO.
   `*(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + 6) % 8;'
   must sit IMMEDIATELY AFTER the `|= 0x100' and BEFORE the 0xC / 0x1E /
   0x1C / 0x6 dress stores.  Written after them -- which is where the
   listing's `sh $v0, 0x12($a0)' appears -- it is 101 words and 26 aligned
   differences.  The reason is that the `% 8' opens a basic block (the
   `bgez' on the numerator correction), so ITS position is fixed by source
   order and visible, while everything after that join is one block the
   scheduler reshuffles freely.  So a store sitting next to a modulo is
   positional evidence and the rest of a dress block is not.

   Also load-bearing, and not a lever but a type fact: the +0x2A heading
   must pass through an s16 LOCAL -- `t = *(s16 *)(p + 0x2A) % 0x1000;' then
   `*(s16 *)(e + 0x4) = t >> 9;' -- because the target's `sll 16 / sra 25'
   pair is a sign extension of the 16-bit value, and
   `(*(s16 *)(p + 0x2A) % 0x1000) >> 9' as one int expression is a bare
   `sra 9'.
   THIS COPY'S OWN CONSTANT: 0x30 -> 0x31, -0x1 -> 0x1.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
UnkNode *func_b29_801755A8(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;
    s16 t;

    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_80175480;
        func_8004491C(n, (u32)D_80045340);
        e = n->payload;
        t = *(s16 *)(p + 0x2A) % 0x1000;
        *(s16 *)(e + 0x4) = t >> 9;
        *(s16 *)(e + 0x6) = *(u16 *)(p + 0xB0);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(u16 *)(r + 0x14) |= 0x100;
        *(s16 *)(r + 0x12) = *(u16 *)(e + 0x6) + (*(s16 *)(e + 0x4) + 6) % 8;
        *(u32 *)(r + 0xC) = 0x808080;
        *(s16 *)(r + 0x1E) = 0x1000;
        *(s16 *)(r + 0x1C) = 0x1000;
        *(s16 *)(r + 0x6) = +1;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_80047784(r, 0x31, 0);
        m = n->unk_08;
        *m = *b;
        m->unk_00 += m->unk_0C;
        m->unk_04 += m->unk_10;
        return n;
    }
    return NULL;
}

/* The same payload/slot pair's OTHER step: bump the +0x2 tick, advance the
   slot, re-dress it from the bank-local facing table D_80176460 while the
   +0x6000 flags are up, then run a two-state machine on the payload's +0x0 --
   state 0 waits eight ticks, state 1 ramps the slot's +0x1C/+0x1E scale to
   0x1000 and advances.  71 words, 0 differing.  The second (UnkVec *) argument
   is UNUSED -- $a1 is never saved and never read -- and is kept because every
   step in this family has that signature.

   NO TWIN AT ANY RATIO (dngtwin and xsibs are both empty for this unit).  The
   facing-table dress is this unit's own idiom, copied from the landed
   func_b29_80171FFC / func_b29_80174520 block 500 lines up:
   `D_80176460[((D_80083228 + <heading> + 0x100) >> 9) & 7]' named DIRECTLY,
   with the heading here at e + 0x4 rather than d + 0x2A.

   TWO MEASURED FACTS.

   1. THE SWITCH NEEDS A THIRD, EMPTY CASE NODE.  With only `case 0:' and
      `case 1:' this body is 70 words -- ONE SHORT -- and 42 aligned rows: the
      two-node tree is `beqz / beq 1 / j default' where the target has
      `beq 1 / slti 2 + beqz / bnez', i.e. the three-node tree's range check.
      Adding `case 2: break;' is 71 / 0.  This is the brief's missing-empty-case
      lever presenting as a ONE-WORD DEFICIT rather than as a lost jump table,
      because 3 nodes is still under cc1psx's threshold of 5 and stays a
      comparison tree.  NOT MEASURABLE: which value the third node has --
      `case 3: break;' also measures 71 / 0, because jump2 collapses an empty
      arm's label into the default either way.  Also measured: the same arms as
      an `if / else if' chain are 68 words / 42, and switching on
      `*(u16 *)', `*(u8 *)' or `(s32)*(s16 *)' is 70 / 42 in all three cases,
      so the index's declared type is not what decides the tree.

   2. STATE 1'S GATE IS AN `||' AND THE OPERAND ORDER IS LOAD-BEARING:
      `*(u16 *)(r + 0x1C) >= 0x1000 || *(u16 *)(r + 0x1E) >= 0x1000', with
      +0x1C FIRST.  Swapped it is 71 words / 11 rows, and as the single test
      `*(u16 *)(r + 0x1E) >= 0x1000' it is 67 / 27.  The order is readable off
      the listing for once: the first operand compiles to
      `andi $v0, $v0, 0xFFFF / sltiu' with NO load, because cse forwards the
      value the `sh $v0, 0x1C($s0)' two lines up just stored and has to mask it
      back to 16 bits, while the second operand RELOADS with `lhu $v0, 0x1E',
      because that same +0x1C store invalidated cse's entry for +0x1E.  So a
      masked compare with no load names the field that was stored LAST. */
void func_b29_8017573C(u8 *e, UnkVec *b, u8 *r)
{
    *(s16 *)(e + 0x2) = *(u16 *)(e + 0x2) + 1;
    func_800478B8(r);
    if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
    {
        func_80047784(r, D_80176460[((D_80083228 + *(s16 *)(e + 0x4) + 0x100) >> 9) & 7], 0);
    }
    switch (*(s16 *)(e + 0x0))
    {
    case 0:
        if (*(s16 *)(e + 0x2) >= 8)
        {
            *(s16 *)(e + 0x0) = *(u16 *)(e + 0x0) + 1;
        }
        break;
    case 1:
        *(s16 *)(r + 0x1E) = *(u16 *)(r + 0x1E) + 0x100;
        *(s16 *)(r + 0x1C) = *(u16 *)(r + 0x1E);
        if (*(u16 *)(r + 0x1C) >= 0x1000 || *(u16 *)(r + 0x1E) >= 0x1000)
        {
            *(s16 *)(r + 0x1E) = 0x1000;
            *(s16 *)(r + 0x1C) = 0x1000;
            *(s16 *)(e + 0x0) = *(u16 *)(e + 0x0) + 1;
        }
        break;
    case 2:
        break;
    }
}

/* The spawner for func_b29_8017573C: allocate the 0x312 node, give it that
   step, seed the payload's +0x4 from the actor's +0x2A heading, dress the slot
   at scale 0x800 from the bank-local facing table D_80176498, and copy the
   caller's vector in.  72 words, 0 differing.

   SOURCE: this unit's own landed func_b29_801752EC / func_b29_801755A8 two
   screens up, which are the same spawner for a different step.  Everything
   structural is theirs -- the success path inside the `if' with `return NULL'
   after it, `e = n->payload', `r = (u8 *)n->unk_0C', the one-word
   `*(u32 *)(r + 0xC) = 0x808080', and `*m = *b' as a struct assignment -- and
   none of it is re-measured here.  Deltas from them: scale 0x800 not 0x1000;
   no +0x14 or +0x10 flag ors; no +0x6; no func_80047784 sprite call but a
   func_80047784 FACING DRESS instead, off D_80176498; +0x12 copied from the
   caller's slot (`c + 0x12') rather than computed from a modulo; and no
   +0xC/+0x10 bias on the copied vector.

   ONE MEASURED FACT, AND IT IS A FOUR-STATEMENT ORDER, NOT A LEVER.  The dress
   block must be written +0x28, +0x12, +0xC, then the +0x1E/+0x1C pair.  The
   listing's order is +0x28, +0x1E, +0x1C, +0xC, +0x12 and that order is 73
   words / 46 rows -- sched1 reshuffles independent stores freely, so this
   position is priced, never read.  The full sweep, with the +0x28 store fixed
   first and the equal-valued +0x1E/+0x1C pair kept adjacent:

       +0x12, +0xC,  pair     ->  72 /  0      <- kept
       +0x12, pair,  +0xC     ->  72 /  8
       +0xC,  +0x12, pair     ->  72 / 11
       pair,  +0x12, +0xC     ->  72 / 16
       +0xC,  pair,  +0x12    ->  73 / 44
       pair,  +0xC,  +0x12    ->  73 / 46
       (+0x12 ahead of +0x28  ->  72 / 10)

   The residue is informative: every wrong order is a rotation of $v1/$a1/$a2
   among the 0x808080 constant, the +0x12 value and `e', because whichever of
   the three is emitted first takes $a2.  Getting the +0x12 load early enough
   for sched to hoist it is what frees $a2 for `e', and the two orders that
   cost a WHOLE WORD are the two that leave the +0x12 load adjacent to its own
   store with a load-delay `nop' between them. */
UnkNode *func_b29_80175858(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;

    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_8017573C;
        func_8004491C(n, (u32)D_80045340);
        e = n->payload;
        *(s16 *)(e + 0x4) = *(u16 *)(p + 0x2A);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(s16 *)(r + 0x12) = *(u16 *)(c + 0x12);
        *(u32 *)(r + 0xC) = 0x808080;
        *(s16 *)(r + 0x1E) = 0x800;
        *(s16 *)(r + 0x1C) = 0x800;
        func_80047784(r, D_80176498[((D_80083228 + *(s16 *)(e + 0x4) + 0x100) >> 9) & 7], 0);
        m = n->unk_08;
        *m = *b;
        return n;
    }
    return NULL;
}

/* A two-state projectile step with a camera shake: state 0 integrates the
   payload's three +0x4/+0x8/+0xC positions by its three +0x10/+0x14/+0x18
   velocities into the mover, biases z by a cosine of the tick, grows the
   slot's scale 0x40 a frame and advances at tick 0x20; state 1 retires the
   pair after four more ticks.  Every surviving path re-opens the node's
   display through func_800C77D0 and re-dresses the slot.  95 words,
   0 differing, FIRST COMPILE.

   NO TWIN AT ANY RATIO.  The two idioms came from inside the project:
   `func_800C77D0(e - 0x20, (u8 *)b, 8, 0x300)' off csrc/ovl_dng_b14.c's
   func_b14_80174E6C, and the retire pair off this unit's own landed bodies.

   THREE MEASURED FACTS, all priced from the landing.

   1. THE SWITCH HAS EXACTLY TWO CASE NODES, AND func_b29_8017573C FORTY WORDS
      UP NEEDS THREE.  Adding `case 2: break;' here is 95 words / 64 rows.
      That is the brief's "two bodies in one unit can want opposite answers"
      firing on the same construct in the same file, and the discriminator is
      readable off each listing rather than guessable: a two-node tree is
      `beqz / beq 1 / j default' and a three-node tree is
      `beq 1 / slti 2 + beqz / bnez'.  Count the dispatch tests, do not copy
      the neighbour.

   2. `* 0xC000', NOT `(x * 3) << 14'.  The decomposition you can read off the
      listing -- `sll 1 / addu / sll 14' -- is 95 words / 6 rows; the plain
      constant 0xC000 is what cc1psx expands into exactly those three
      instructions.  (The brief's rule, reproduced.)

   3. THE TICK IS RE-READ FROM MEMORY IN STATE 0, NOT CARRIED IN A LOCAL.
      `s16 k = *(u16 *)(e + 0x2) + 1;' with both tests spelled on `k' is 97
      words / 95 rows.  The asymmetry is cse, not style: state 1's test is the
      forwarded store value (`sll 16 / sra 16' on the register the `sh' just
      wrote) because nothing intervenes, while state 0's two reads are real
      `lh $v0, 0x2($s0)' reloads because the +0x1E/+0x1C/+0x4/+0x8 stores
      between them invalidate cse's entry.  A local would have removed both
      reloads. */
void func_b29_80175978(u8 *e, UnkVec *b, u8 *r)
{
    *(s16 *)(e + 0x2) = *(u16 *)(e + 0x2) + 1;
    switch (*(s16 *)(e + 0x0))
    {
    case 0:
        *(s16 *)(r + 0x1E) = *(u16 *)(r + 0x1E) + 0x40;
        *(s16 *)(r + 0x1C) = *(u16 *)(r + 0x1E);
        *(s32 *)(e + 0x4) += *(s32 *)(e + 0x10);
        b->unk_00 = *(s32 *)(e + 0x4);
        *(s32 *)(e + 0x8) += *(s32 *)(e + 0x14);
        b->unk_04 = *(s32 *)(e + 0x8);
        *(s32 *)(e + 0xC) += *(s32 *)(e + 0x18);
        b->unk_08 = *(s32 *)(e + 0xC) - (func_800644B8(*(s16 *)(e + 0x2) << 6) >> 4) * 0xC000;
        if (*(s16 *)(e + 0x2) >= 0x20)
        {
            *(s16 *)(e + 0x2) = 0;
            *(s16 *)(e + 0x0) = *(u16 *)(e + 0x0) + 1;
        }
        break;
    case 1:
        if (*(s16 *)(e + 0x2) >= 4)
        {
            *(u16 *)(e - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        break;
    }
    func_800C77D0(e - 0x20, (u8 *)b, 8, 0x300);
    func_800478B8(r);
    if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
    {
        func_80047784(r, 0x47, 0);
    }
}

/* The 0x312 spawner for func_b29_80175978: allocate the node, dress the slot
   0x80/0x80/0x80 at 0x800 scale with sprite 0x47, copy the caller's whole
   UnkVec into the payload at +0x4 as the projectile's own position/velocity
   pair, add func_8003DE58's projection of the caller's slot to the payload's
   three high halfwords AND to the node's mover, and finally set the payload's
   three +0x10/+0x14/+0x18 velocities to a thirty-second of the distance to
   the target at `*(u8 **)(*(u8 **)(p + 0x60) - 0x18)', with the z term biased
   by D_800DDC40 indexed by that owner's +0x13 byte.  Returns the node, or
   NULL.  132 words, 0 differing, FIRST COMPILE.

   DONOR: csrc/ovl_dng_b28.c's func_b28_80174084 again, for the zeroed SVECTOR
   / func_8003DE58 / `(u16)out.vx' block, plus this unit's own
   func_b29_801752EC for the dress block.  No dngtwin or xsibs row exists.

   FOUR MEASURED FACTS, all priced from the landing.

   1. `/ 32', NOT `>> 5'.  The shift is 129 words -- THREE short -- and 46
      rows: all three terms are signed and each `/ 32' carries its own
      `bgez / addiu 0x1F' bias correction, which a `>>' does not emit.  This
      is the inverse of the usual "an unsigned divide by a power of two simply
      IS the shift" note: for a SIGNED numerator the two are different code.

   2. `q = *(u8 **)(*(u8 **)(p + 0x60) - 0x18);' MUST BE HOISTED ABOVE THE
      ALLOCATION, not written inside the `if'.  Inside it is 131 words / 125
      rows.  Evidence in the listing: the double indirection is the FIRST pair
      of loads in the function, ahead of `jal func_8003FC64', and $s3 is saved
      for it.  Note `*(u8 **)(p + 0x60)' is read a SECOND time for the
      D_800DDC40 index at the end -- that read must stay separate, since the
      calls in between invalidate cse.

   3. THE SVECTOR IS ZEROED vz, vy, vx (DESCENDING): ascending is 132 / 2.
      b28 priced the same order at 116 / 4 on its own body, so the direction
      transfers and the magnitude does not.

   4. THE MOVER'S THREE HALFWORDS ARE COPIES OF THE PAYLOAD'S, NOT THEIR OWN
      READ-MODIFY-WRITES.  `*(s16 *)((u8 *)m + 0x2) = *(u16 *)(e + 0x6);'
      after the payload's `+= (u16)out.vx' is what the target's single
      register stored twice means; spelling the mover store as its own
      `*(u16 *)((u8 *)m + 0x2) + (u16)out.vx' is 136 words / 78 rows.  b28's
      body does it the OTHER way (it has no payload copy to read), so this is
      a delta from the donor and not an inherited fact. */
UnkNode *func_b29_80175AF4(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;
    u8 *q;
    SVECTOR out;

    q = *(u8 **)(*(u8 **)(p + 0x60) - 0x18);
    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_80175978;
        func_8004491C(n, (u32)D_80045340);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(s16 *)(r + 0x1E) = 0x800;
        *(s16 *)(r + 0x1C) = 0x800;
        *(u32 *)(r + 0xC) = 0x808080;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_80047784(r, 0x47, 0);
        m = n->unk_08;
        e = n->payload;
        *(UnkVec *)(e + 0x4) = *b;
        out.vz = 0;
        out.vy = 0;
        out.vx = 0;
        if (func_8003DE58(*(u8 **)(c + 0x8), c, &out, 1) != NULL)
        {
            *(s16 *)(e + 0x6) = *(u16 *)(e + 0x6) + (u16)out.vx;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)(e + 0x6);
            *(s16 *)(e + 0xA) = *(u16 *)(e + 0xA) + (u16)out.vy;
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)(e + 0xA);
            *(s16 *)(e + 0xE) = *(u16 *)(e + 0xE) + (u16)out.vz;
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)(e + 0xE);
        }
        *(s32 *)(e + 0x10) = (*(s32 *)(q + 0x0) - *(s32 *)(e + 0x4)) / 32;
        *(s32 *)(e + 0x14) = (*(s32 *)(q + 0x4) - *(s32 *)(e + 0x8)) / 32;
        *(s32 *)(e + 0x18) =
            (*(s32 *)(q + 0x8) - (D_800DDC40[(*(u8 **)(p + 0x60))[0x13]] << 15) - *(s32 *)(e + 0xC)) / 32;
        return n;
    }
    return NULL;
}

/* func_b29_80175F60's twin, and the burst func_b29_80174AF4 fires: the same
   0x312 node, the same func_b29_80175978 driver and the same dress block, with
   the target position pushed along the actor's facing by D_8006CCD8 /
   D_8006CCE8 scaled by the +0xB2 reach.  Returns the node, or NULL.
   151 words, 0 differing, FIRST COMPILE.

   SOURCE: the landed func_b29_80175F60 four listings below in this same file
   (dngtwin 0.973, 147 words) -- dngcallee.py puts it at 7 of 7 symbols as the
   only row.  All four of its facts hold here unchanged and are not
   re-measured: the facing index computed BEFORE `t = *b', `* 0x40' and not
   `<< 6' on the product, the +0xB2 reach read twice (once per table), and
   `UnkVec t' declared before `SVECTOR out'.

   THE WHOLE DELTA IS FOUR WORDS, TWO PER AXIS: this body adds a half-cell
   offset, so each term is `(D_8006CCxx[k] * reach) * 0x40 + D_8006CCxx[k] *
   0x20' -- a `mult', an `sll 6' on the product and an `sll 5' on the table
   entry, summed.  MEASURED, and this is func_b29_80175F60's `* 0x40' fact
   firing on the SECOND factor too: writing both scales as shifts
   (`(a * b) << 6) + (a << 5)') is 151 words / 8 rows, and factoring the whole
   thing to `(a * (reach * 2 + 1)) * 0x20' -- algebraically the same number --
   is 149 words / 27, because fold then computes `2 * reach + 1' first and the
   `mult' operands change.  The two terms must also be in this order: the
   0x20 term first is 151 / 16.

   PROTOTYPE CHANGED, SAID LOUDLY: this unit's declaration block had
   `void func_b29_80175D04(u8 *, UnkVec *, u8 *);' and the body returns the
   node, so it is now `UnkNode *'.  Its one landed caller,
   func_b29_80174AF4's state 0, discards the result and was re-verified at
   142 words / 0 differing. */
UnkNode *func_b29_80175D04(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;
    s32 k;
    UnkVec t;
    SVECTOR out;

    k = (*(u16 *)(p + 0x2A) >> 9) & 7;
    t = *b;
    *(s16 *)((u8 *)&t + 0x2) = *(u16 *)((u8 *)&t + 0x2) +
                               ((D_8006CCD8[k] * *(s16 *)(p + 0xB2)) * 0x40 + D_8006CCD8[k] * 0x20);
    *(s16 *)((u8 *)&t + 0x6) = *(u16 *)((u8 *)&t + 0x6) +
                               ((D_8006CCE8[k] * *(s16 *)(p + 0xB2)) * 0x40 + D_8006CCE8[k] * 0x20);
    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_80175978;
        func_8004491C(n, (u32)D_80045340);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(s16 *)(r + 0x1E) = 0x800;
        *(s16 *)(r + 0x1C) = 0x800;
        *(u32 *)(r + 0xC) = 0x808080;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_80047784(r, 0x47, 0);
        m = n->unk_08;
        e = n->payload;
        *(UnkVec *)(e + 0x4) = *b;
        out.vz = 0;
        out.vy = 0;
        out.vx = 0;
        if (func_8003DE58(*(u8 **)(c + 0x8), c, &out, 1) != NULL)
        {
            *(s16 *)(e + 0x6) = *(u16 *)(e + 0x6) + (u16)out.vx;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)(e + 0x6);
            *(s16 *)(e + 0xA) = *(u16 *)(e + 0xA) + (u16)out.vy;
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)(e + 0xA);
            *(s16 *)(e + 0xE) = *(u16 *)(e + 0xE) + (u16)out.vz;
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)(e + 0xE);
        }
        *(s32 *)(e + 0x10) = (t.unk_00 - *(s32 *)(e + 0x4)) / 32;
        *(s32 *)(e + 0x14) = (t.unk_04 - *(s32 *)(e + 0x8)) / 32;
        return n;
    }
    return NULL;
}

/* func_b29_80175AF4's sibling spawner, and the one func_b29_80174D2C fires:
   the same 0x312 node driven by func_b29_80175978 and the same dress block,
   but the target position is a LOCAL COPY of the caller's UnkVec pushed one
   cell along the actor's facing by D_8006CCD8 / D_8006CCE8 scaled by the
   actor's +0xB2 reach, rather than a pointer read out of
   `*(u8 **)(p + 0x60) - 0x18'.  Two velocity terms here against that body's
   three, and no D_800DDC40 z bias.  Returns the node, or NULL.
   147 words, 0 differing.

   SOURCE: func_b29_80175AF4 above (same unit, written minutes earlier), plus
   csrc/ovl_dng_b41.c's func_b41_80173BD4 for the
   `k = (*(u16 *)(p + 0x2A) >> 9) & 7' index into the two resident step tables.
   All four of func_b29_80175AF4's facts hold here unchanged and are not
   re-measured.  THREE MORE, priced from this landing:

   1. THE FACING INDEX MUST BE COMPUTED BEFORE `t = *b', not after: after it,
      the body is 147 words / 6 aligned rows, every row the position of
      `lhu $a1, 0x2A($a0)' relative to the struct copy's four loads and the
      two argument registers it displaces.  The target loads p + 0x2A as the
      function's FIRST memory reference; the six-word copy cannot be
      scheduled around it.

   2. `* 0x40', NOT `<< 6' -- 147 words / 18 rows for the shift.  THIS
      CONTRADICTS THE BRIEF'S "the plain-constant multiply rule is about
      NON-powers of two; `i * 0x400' and `i << 10' are the same tree and free
      either way", and it is the SECOND body in this unit to contradict it:
      func_b29_80174F64 measures 63 words for `* 0x100' against 62 words / 13
      rows for `<< 8'.  The precondition the brief's version is missing is
      that the multiplicand here is itself a `mult' RESULT.  `(a * b) * 2^n'
      keeps the product in LO for an `mflo' and then shifts, while
      `(a * b) << n' lets fold rewrite the whole thing; so for a product the
      two spellings are different trees.  On a plain variable they are not.
      Diagnostic: a listing with `mult / mflo / sll K' wants the CONSTANT.

   3. THE ACTOR'S +0xB2 REACH IS READ TWICE, once per table.  Hoisting it
      into an `s32' local is 146 words -- one SHORT -- and 128 rows: the
      target has two `lh $v0, 0xB2($a0)' and cse does not unify them across
      the first `mult'.  (The brief's "a repeated load across a `div' is NOT
      unified"; a `mult' is the same barrier.)

   And one BUDGET fact with no lever in it: `UnkVec t;' must be declared
   BEFORE `SVECTOR out;'.  The other order is 147 words / 19 rows -- the frame
   is the same size and the two objects simply swap stack slots, moving every
   `sp' displacement in the body. */
UnkNode *func_b29_80175F60(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *e;
    u8 *r;
    s32 k;
    UnkVec t;
    SVECTOR out;

    k = (*(u16 *)(p + 0x2A) >> 9) & 7;
    t = *b;
    *(s16 *)((u8 *)&t + 0x2) = *(u16 *)((u8 *)&t + 0x2) + (D_8006CCD8[k] * *(s16 *)(p + 0xB2)) * 0x40;
    *(s16 *)((u8 *)&t + 0x6) = *(u16 *)((u8 *)&t + 0x6) + (D_8006CCE8[k] * *(s16 *)(p + 0xB2)) * 0x40;
    n = func_8003FC64(0x312);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b29_80175978;
        func_8004491C(n, (u32)D_80045340);
        r = (u8 *)n->unk_0C;
        *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
        *(s16 *)(r + 0x1E) = 0x800;
        *(s16 *)(r + 0x1C) = 0x800;
        *(u32 *)(r + 0xC) = 0x808080;
        *(u16 *)(r + 0x14) |= 0xC;
        *(u16 *)(r + 0x10) |= 0x20;
        func_80047784(r, 0x47, 0);
        m = n->unk_08;
        e = n->payload;
        *(UnkVec *)(e + 0x4) = *b;
        out.vz = 0;
        out.vy = 0;
        out.vx = 0;
        if (func_8003DE58(*(u8 **)(c + 0x8), c, &out, 1) != NULL)
        {
            *(s16 *)(e + 0x6) = *(u16 *)(e + 0x6) + (u16)out.vx;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)(e + 0x6);
            *(s16 *)(e + 0xA) = *(u16 *)(e + 0xA) + (u16)out.vy;
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)(e + 0xA);
            *(s16 *)(e + 0xE) = *(u16 *)(e + 0xE) + (u16)out.vz;
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)(e + 0xE);
        }
        *(s32 *)(e + 0x10) = (t.unk_00 - *(s32 *)(e + 0x4)) / 32;
        *(s32 *)(e + 0x14) = (t.unk_04 - *(s32 *)(e + 0x8)) / 32;
        return n;
    }
    return NULL;
}

/* The 0x19 recolour probe for an actor that is not the player: roll
   func_800A6D30 modulo the actor's +0x3 count, and on a roll below 0x10
   re-dress the slot through func_800A48F0 with a palette index built from
   p[0x11] and two more random bits.  43 words, 0 differing.  No twin at any
   ratio -- dngtwin and xsibs both return nothing for every stub in this unit
   -- so this is plain decompilation off the listing, with func_800A48F0's
   `s8' parameter types taken from the landed declaration in csrc/ovl_dng_b11.c.

   ONE MEASURED FACT, AND IT IS THE BRIEF'S "A MISSING move CAN BE A NARROW
   DECLARATION" LEVER FIRING ON A MODULO.  The merged value must be declared
   `s16 t', not `s32 t'.  As `s32' this body is still 43 words but 3 aligned
   differences: `mfhi $v1 / addu $v0, $v1, $zero' collapses to `mfhi $a0' and
   reorg then duplicates the join's `slti' into the `j's delay slot, so the
   length is unchanged and the register of every later row moves.

   The mechanism, from the -da dumps and combine.c:1301.  modsi3 is gated on
   `!optimize' in mips.md, so at -O2 smod_optab has no SImode handler and
   expand_divmod always computes the remainder into a FRESH pseudo and emits
   `t = remainder' as a separate copy (visible in .cse as reg 88 -> reg 82).
   With an SImode `t' that copy is `(set (reg:SI t) (reg:SI 88))', a bare REG
   source, and combine's "I3 is a simple move of a dying register and I2 is a
   PARALLEL" case substitutes t straight into divmodsi4's remainder operand --
   .combine already shows `(set (reg/v:SI 82) (mod ...))' -- which deletes the
   copy AND makes t conflict with the quotient's $v0, so t can only have $v1
   (`.greg': `82 conflicts: ... 2 ...').  Declaring t `s16' makes the copy
   `(set (reg:HI t) (subreg:HI (reg:SI 88) 0))', whose SET_SRC is not a REG, so
   that case fails, the copy survives as a plain `move', and t is free to take
   $v0.  The `s16' sign is load-bearing too, but only just: `u16' and `u8' are
   43 words / 1 differing (the promotion before the compare), and `s8' is 45
   words / 26.

   Also measured, all from the final clean body:
   - ONE local for both the roll and the remainder (`r = rand(); if (p[3])
     r = r % p[3]; else r = 0;') is 43 / 4 -- `mfhi $a0'.
   - p[3] really is read TWICE: a divisor local `n = p[3]' is 42 / 33.
   - `t = 0;' ahead of the gate instead of an `else' arm is 42 / 35.
   - the arms exchanged with the gate inverted is 44 / 33.
   - `u16 r' for the roll is 42 / 33, so the `andi $a0, $v0, 0xFFFF' is the
     s32 assignment of the u16 return and not a promotion at the use.
   - the if/else written as the ternary `t = p[3] != 0 ? r % p[3] : 0' is NOT
     MEASURABLE against the if/else: both read 43 / 3 with `s32 t'. */
s32 func_b29_801761AC(u8 *p)
{
    s32 r;
    s16 t;

    if (p != D_800E3D7C)
    {
        r = func_800A6D30();
        if (p[3] != 0)
        {
            t = r % p[3];
        }
        else
        {
            t = 0;
        }
        if (t < 0x10)
        {
            if (func_800A48F0((s8 *)p, 0x19, (p[0x11] >> 2) + 0x20 + (func_800A6D30() & 3)) >= 0)
            {
                return 1;
            }
        }
    }
    return 0;
}

/* The 0x19 flag probe: raise it and report whether it was already set.
   19 words, 0 differing.  Source: this unit's own landed
   func_b29_801741CC / func_b29_80173DD4, which already use the
   func_80042900 / func_80042B68 pair on the same `(s8 *)d' with the
   `(s16)' cast on the result.

   ONE MEASURED FACT, and it is the brief's "check which arm is the then":
   `if ((s16)func_80042900((s8 *)d, 0x19) == 0) { return 0; }' followed by
   the set and `return 1' is 19 words and 6 aligned differences -- a
   `beqz'/`j'/`move $v0, $zero' where the target branches once with `bnez'
   and everything after shifted.  Written with the arms the other way round
   it is 0. */
s32 func_b29_80176258(u8 *d)
{
    if ((s16)func_80042900((s8 *)d, 0x19) != 0)
    {
        func_80042B68((s8 *)d, 0x19);
        return 1;
    }
    return 0;
}

/* One of the three debug-message builders at the end of this unit: open a
   func_800990FC stream, append the caller's string and a bank-local suffix
   chosen by the first (halfword) parameter, publish it and release the
   handle.  35 words, 0 differing, first compile.

   SOURCE: the landed func_b21_80175DA4 / func_b21_80175E14 in
   csrc/ovl_dng_b21.c, whose comment carries the whole idiom (`m' holding
   the func_800990FC handle for the func_800A5720 teardown while `h'
   threads the func_80099734 / func_80099194 / func_80099290 chain).  The
   dngtwin rows for this body -- func_b21_80175DA4 at 0.825,
   func_b44_8017291C, func_b45_801722DC -- are all FALSE POSITIVES: they are
   two-gate handler installers, not message builders.  The right donor came
   out of the callee-set grep on func_800990FC / func_80099194 /
   func_80099734 / func_80099290 / func_800A5720 instead.

   Delta from b21: the suffix is chosen by a gate, so the func_80099734 call
   is written out in BOTH arms and jump2 cross-joins the shared
   func_80099194 / func_80099290 / func_800A5720 tail.  Nothing here is
   claimed as a lever -- it landed first compile and no alternative spelling
   was measured. */
void func_b29_801762A4(s16 f, u8 *p)
{
    void *m;
    void *h;

    m = func_800990FC();
    if (f != 0)
    {
        h = func_80099734(p, m);
        h = func_80099194(D_800E1FB9, h);
    }
    else
    {
        h = func_80099734(p, m);
        h = func_80099194(D_800E1F65, h);
    }
    func_80099290(h);
    func_800A5720(m);
}

/* func_b29_801762A4's three-string form: the false arm prepends
   D_800E1F93 and appends the string at 0x8017088C, where the true arm just
   appends D_800E1F7B.  39 words, 0 differing, first compile, off the same
   func_b21_80175DA4 idiom.

   READ THIS BEFORE MOVING THIS UNIT'S FIRST .rodata BOUNDARY.  The false
   arm's third func_80099194 argument is spelled `%hi/%lo(func_b29_80170890)'
   in the listing, and 0x8017088C is NOT code: it is the word immediately
   after jtbl_b29_80170870's last entry (0x80170888; seven cases, odd count,
   so no pad), and its contents 0x2E004981 are the bytes 81 49 00 2E -- a
   Shift-JIS "!" followed by NUL.  splat has mislabelled that rodata word as
   the first instruction of func_b29_80170890, which is why that function's
   listing opens with a phantom `sltiu $zero, $s0, 0x4981'.  The reference
   is aliased at the top of this file as D_8017088C_str so the call site
   reads as the string reference it is; when the subsegment boundary is
   corrected this must become a real rodata object and the alias must go. */
void func_b29_80176330(s16 f, u8 *p)
{
    void *m;
    void *h;

    m = func_800990FC();
    if (f != 0)
    {
        h = func_80099734(p, m);
        h = func_80099194(D_800E1F7B, h);
    }
    else
    {
        h = func_80099194(D_800E1F93, m);
        h = func_80099734(p, h);
        h = func_80099194(D_8017088C_str, h);
    }
    func_80099290(h);
    func_800A5720(m);
}

/* func_b29_801762A4 with its own pair of suffix strings, D_800E1FD2 and
   D_800E1FEA.  35 words, 0 differing, first compile. */
void func_b29_801763CC(s16 f, u8 *p)
{
    void *m;
    void *h;

    m = func_800990FC();
    if (f != 0)
    {
        h = func_80099734(p, m);
        h = func_80099194(D_800E1FD2, h);
    }
    else
    {
        h = func_80099734(p, m);
        h = func_80099194(D_800E1FEA, h);
    }
    func_80099290(h);
    func_800A5720(m);
}
