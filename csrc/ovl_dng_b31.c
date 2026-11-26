#include "common.h"

s32 rand(void);

void func_8009A3D0(s32, s32, s32);
s32 func_800A0818(s16, s16, s16, s16, u16 *);
s32 func_8009A66C(u32, u8 *, u8 *, s16);
void func_8009A21C(s32, s32, s32);
void func_b31_80172634(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern void (*D_80173CEC[])(u8 *, UnkVec *, u8 *, u8 *);
extern void (*D_80174198[])(u8 *, UnkVec *, u8 *, u8 *);

s32 func_800A19E4(s32 a, u8 *b, s16 c, s16 d, u8 *out);
u8 *func_800A02AC(u8 *p, u16 x, u16 y);
s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
u16 func_800A6D30(void);
s32 func_8009A66C(u32 f, u8 *c, u8 *d, s16 y);
s16 func_8009FD7C(s16 x1, s16 y1, s16 x2, s16 y2);
s16 func_8009A540(s32 a, s32 x, s32 y, s16 z);
s32 func_800A0E6C(u8 *b, s16 f, u8 *c, u8 *d);
void func_8009A3D0(s32 x, s32 y, s32 f);
void func_8009A21C(s32 a, s32 b, s32 c);
s32 func_8009A180(u8 *a, u8 *b);
s16 func_800BCB04h(s32, s32, s16) __asm__("func_800BCB04");
s32 func_b31_801726B0(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s16 D_8006CD00[];
extern u8 D_80082E80[];
extern u16 D_80082EA4;
typedef struct UnkDngRoom2970
{
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 pad_0E[0x6];
} UnkDngRoom2970;
extern UnkDngRoom2970 D_800E2970_s[] __asm__("D_800E2970");

extern Unk80083462 D_80083460;
extern u8 D_80175554[];
u8 *func_800A04F0_r(u8 *p, s32 x, s32 y, s16 dir) __asm__("func_800A04F0");
s16 func_800A0134(u8 *a, u8 *b);
s16 func_800A2CB8(u8 *a, u8 *b);
s32 func_800A2B5C(void *d);
s32 func_800C7930(u8 *a, u8 *b, s16 c, s32 e);
void func_80047784(u8 *p, s32 b, s32 c);
u8 *func_8009C93C(u8 *a, u8 *b, s32 ang, u16 dist, u8 *e);

extern s16 D_80083228;
extern u8 D_b31_8017554C[];
extern u8 D_801755A4[];
s32 func_800AC82C();
s32 func_800AD9B4(u8 *, u8 *);
void func_80047784(u8 *, s32, s32);

extern u16 D_80083462;
s32 func_800A2BDC(u8 *);
void func_800A9A0C(u8 *);
s16 func_800ADDA0(void *, void *, u8 *, s16, s16, s32);
void func_b31_80171EEC(u8 *, void *, void *, u8 *);

s32 func_800AC010();

s32 func_800AB378();
s32 func_800AD9B4();

s32 func_800AC7EC();

s32 func_800ACE34();

s32 func_800AC5C8();

s32 func_800AC480();

s32 func_800ABDBC();
void func_b31_801716F4(u8 *p, UnkVec *b, u8 *c, u8 *d);

s32 func_800AB778();

s32 func_800AB538();

s32 func_800AD058();

extern u8 D_801755AC[];
s32 func_800AA6B4(u8 *, UnkVec *, u8 *, u8 *);
s32 func_800A2C34(u8 *);
void func_800AA258(u8 *, void *, u8 *, u8 *);
void func_800AA888(u8 *, void *, u8 *, u8 *);
void func_800A9A04(u8 *);
void func_b31_8017430C(u8 *p, u8 *b, u8 *c, u8 *d);

s32 func_80042900(s8 *, s8);
void func_80042B68(s8 *, s8);
s16 func_8009FD40(u8 *, u8 *);
s32 func_800AA79C(u8 *, void *, u8 *, u8 *);

s32 func_800AB464();

UnkNode *func_8003FD64(s32, void *);
extern u8 D_80083498[];
extern u8 D_80045340[];
s32 func_800A9C18(UnkNode *, UnkVec *, UnkSlot *, s16);
s32 func_800AA36C(u8 *, void *, void *, u8 *);
void func_b31_801712A8(u8 *p, UnkVec *b, u8 *c, u8 *d);

s32 func_800AB1C0(u8 *, UnkVec *, u8 *, u8 *);
void func_800AD594(u8 *, s32);
void func_800A4ACC(u8 *);
typedef struct UnkDng708A4SP
{
    u8 pad_00[0x4];
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 pad_0A[0x12];
    u8 *unk_1C;
    u8 pad_20[0x4];
    u8 *unk_24;
    u8 pad_28[0xA8];
    s32 unk_D0;
    s32 unk_D4;
    u8 pad_D8[0x28];
    s32 unk_100;
} UnkDng708A4SP;
typedef struct UnkDngB09A28
{
    s16 unk_00;
    s16 unk_02;
} UnkDngB09A28;
typedef struct UnkDngB09A28Tbl
{
    UnkDngB09A28 unk_00[8];
} UnkDngB09A28Tbl;

void func_800478B8(u8 *);
extern s8 D_800DCECC[];
extern u32 D_800814A0;

/* The tumble-and-settle step of the thrown-slot machine: decay b's three
   velocity components by 9/10 (the third by 8/10), wind c+0x1C/+0x1E on by
   0x32, project both b and the slot's own vector at p+0xA8 through
   RotTransPers (RotTransPers) and set c+0x6 from the DIFFERENCE of the two
   depths less twice the D_800DCECC facing byte, then, once p+0x96 is under
   10, square the sprite up and ease its three colour bytes, re-send the view
   through func_800478B8 and raise 0x8000 in the node's -0x2 and in
   D_800814A0 when the countdown runs out.

   No xsibs twin at ratio 0.70 and none in the resident overlay; written from
   the listing. Two facts carried in from landed code, both re-measured here:
   the countdown test is `(s16)(--*(u16 *)(p + 0x96)) <= 0'
   (func_b08_8017451C's form -- `lhu'/`addiu -1'/`sh'/`sll 16'/`bgtz', no
   `sra' and no reload), and the D_800DCECC byte is `* 2', not `<< 1'.

   THE SPELLING FACT, worth one word of the 151: c+0x12 takes its 0xFF80
   through a `u16' destination. Through `*(s16 *)' the constant folds signed
   and gcc emits `addiu $v1, $zero, -0x80' where the target has
   `ori $v1, $zero, 0xFF80' -- 151 words, 1 differing
   (docs/matching-levers.md :24832).

   THE FRAME SHAPE IS LOAD-BEARING: RotTransPers's second out-parameter is
   EIGHT bytes (`s32 sxy[2]'), which is what puts the third and fourth at
   sp+0x20 and sp+0x24 rather than sp+0x1C and sp+0x20. A plain `s32 sxy'
   leaves a hole where the target has none and moves two `addiu's.

   151 words, 0 differing. */
void func_b31_80171EEC(u8 *p, void *b, void *c, u8 *d);
void func_b31_80171CA8(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b31_80172874(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_b31_8017298C(u8 *a, void *b, void *c, s32 d);
void func_b31_80174FE4(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_800AA924(u8 *p, void *b, u8 *c, u8 *t);
s16 func_8009FB34(u16 x, u16 y);
s16 func_800A1C58(u8 *p);
s32 func_800AAB10(u8 *p, void *b, u8 *c, u8 *d);
void func_800AAF00(u8 *a, UnkVec *b, u8 *c, s32 t, void (*h)());
void func_800AD4D0(u8 *);
void func_800AAA54(u8 *, UnkVec *, u8 *, u8 *);
void func_800A2B04(UnkVec *, s32, s32);
extern u8 D_8017555C[];
extern u8 D_80175564[];
extern u8 D_8017558C[];
extern u8 D_80175594[];
extern u8 D_8006CCF8[];
extern void (*D_80175600[])(u8 *, UnkVec *, u8 *, u8 *);
s32 func_800A9E70(u8 *, void *, u8 *, u8 *);
void func_80047738(u8 *, s16, s16);
void func_800A020C(s32, u8 *);
s32 func_800BCB04(s32, s32, s16);
extern u8 D_8017559C[];

extern u8 D_80175574[];
extern u8 D_8017557C[];
extern u8 D_8017556C[];
extern s32 D_8008346C;
extern u8 D_801755CC[];
extern u8 D_801755D4[];
extern u8 D_80175660[];
extern u8 D_801755B4[];
extern u8 D_80083780[];
void func_80099EA4(u8 *);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A94A0(u8 *, u8 *, s32, u8 *);
s32 func_800A56E0(s32);
s32 func_8003F270(void);
UnkNode *func_8003FC64(s32);
void func_b31_80171030();
typedef struct UnkDngB31Name12
{
    u8 bb[0xC];
} UnkDngB31Name12;
s32 func_800644B8(s32);

s16 func_800A45D8(u16, u16, s32);
s32 func_8004491C(UnkNode *, u32);
s32 func_b31_801745B4(u8 *p, u8 *q);
u8 *func_8009C12C(u8 *p, u8 *q, s16 ang, s16 k);
extern u8 D_80175584[];
extern u8 D_801755BC[];
extern u8 D_801755C4[];
typedef struct UnkDngB31Name4
{
    u8 b[0x4];
} UnkDngB31Name4;
extern s16 D_801755E0[][2];
s32 func_800A7A7C(s16 x, s16 y, s16 z, s32 u, u8 *w);
s32 func_800A7234(s16 x, s16 y, s16 z, s16 *ox, s16 *oy, s16 *oz);

s32 func_800A6DA4(u32, u32);

void func_b31_801708A0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    SVECTOR sv;
    s32 sxy[2];
    s32 pz;
    s32 flag;
    UnkVec *q;
    s32 r;
    s32 v;
    s32 m;

    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    b->unk_08 += b->unk_14;
    b->unk_0C = b->unk_0C * 9 / 10;
    b->unk_10 = b->unk_10 * 9 / 10;
    b->unk_14 = b->unk_14 * 8 / 10;
    if (*(u16 *)(c + 0x1C) == 0)
    {
        *(s16 *)(c + 0x1E) = 0x400;
        *(s16 *)(c + 0x1C) = 0x400;
    }
    v = *(u16 *)(c + 0x1E) + 0x32;
    *(s16 *)(c + 0x1E) = v;
    *(s16 *)(c + 0x1C) = v;
    sv.vx = *(u16 *)((u8 *)b + 0x2);
    sv.vy = *(u16 *)((u8 *)b + 0x6);
    sv.vz = *(u16 *)((u8 *)b + 0xA);
    r = RotTransPers(&sv, (long *)sxy, (long *)&pz, (long *)&flag);
    q = *(UnkVec **)(p + 0xA8);
    sv.vx = *(u16 *)((u8 *)q + 0x2);
    sv.vy = *(u16 *)((u8 *)q + 0x6);
    sv.vz = *(u16 *)((u8 *)q + 0xA);
    *(s16 *)(c + 0x6) = r - RotTransPers(&sv, (long *)sxy, (long *)&pz, (long *)&flag) -
                        D_800DCECC[((D_80083228 + *(s16 *)(p + 0x94) + 0x100) >> 9) & 7] * 2;
    m = *(s16 *)(p + 0x96);
    if (m < 0xA)
    {
        *(s16 *)(c + 0x10) = 0x20;
        *(u16 *)(c + 0x12) = 0xFF80;
        *(u16 *)(c + 0x14) |= 0xC;
        v = (m << 7) / 10;
        c[0xE] = v;
        c[0xD] = v;
        c[0xC] = v;
    }
    func_800478B8(c);
    if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The slot's OTHER tumble step, and NOT the same function as
   func_b23_80170874 above despite both being 151 words: they share only the
   ~45-word tail (the two RotTransPers projections, the D_80083228 /
   D_800DCECC facing fix-up into c+0x6, func_800478B8 and the countdown into
   the node's -0x2 and D_800814A0). The heads are different work -- this one
   has no velocity decay at all, squares the sprite up under a count of 0x15
   rather than 10 and dividing by 20 rather than 10, winds c+0x1C/+0x1E on by
   a FIVE-STEP ladder off p+0x96, and derives c+0x22 from the sprite data at
   c+0x8. No xsibs twin at ratio 0.70; written from the listing.

   Three things read off the listing rather than carried over:
   (1) The two reads of p+0x96 are SEPARATE locals -- the ladder's `lh' is a
   second load, not the compare's register, because the three `sb's to c
   between them wipe cse's memory table.
   (2) The ladder's five arms each reload `lhu 0x1E' for themselves and the
   two `sh's are written ONCE after the chain, which is why the four taken
   arms are `j' to a common join and the fifth falls into it.
   (3) c+0x22 is `-(x / 0x1000) / 2' in that order: `bgez'/`addiu 0xFFF'/
   `sra 12', then `negu', then the `srl 31'/`addu'/`sra 1' halve.

   The frame is func_b23_80170874's, for the same reason: RotTransPers's
   second out-parameter is eight bytes (`s32 sxy[2]'), so the third and
   fourth sit at sp+0x20 and sp+0x24.

   151 words, 0 differing, first compile -- the tail cost nothing because
   func_b23_80170874 had already brought RotTransPers, D_800DCECC and
   D_800814A0 into the unit. */
void func_b31_80170AFC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    SVECTOR sv;
    s32 sxy[2];
    s32 pz;
    s32 flag;
    UnkVec *q;
    u8 *t;
    s32 m;
    s32 n;
    s32 w;
    s32 x;
    s32 r;

    m = *(s16 *)(p + 0x96);
    if (m < 0x15)
    {
        x = (m << 7) / 20;
        c[0xE] = x;
        c[0xD] = x;
        c[0xC] = x;
    }
    n = *(s16 *)(p + 0x96);
    if (n >= 0x2B)
    {
        w = *(u16 *)(c + 0x1E) + 0x2BC;
    }
    else if (n >= 0x28)
    {
        w = *(u16 *)(c + 0x1E) + 0x226;
    }
    else if (n >= 0x26)
    {
        w = *(u16 *)(c + 0x1E) + 0x190;
    }
    else if (n >= 0x24)
    {
        w = *(u16 *)(c + 0x1E) + 0xC8;
    }
    else if (n >= 0x1A)
    {
        w = *(u16 *)(c + 0x1E) + 0x64;
    }
    else
    {
        goto wound;
    }
    *(s16 *)(c + 0x1E) = w;
    *(s16 *)(c + 0x1C) = w;
wound:
    t = *(u8 **)(c + 0x8);
    x = (t[0xB] + *(s8 *)(t + 0x3)) * *(u16 *)(c + 0x1E);
    *(s16 *)(c + 0x22) = -(x / 0x1000) / 2;
    if (*(s16 *)(p + 0xA2) == 0)
    {
        sv.vx = *(u16 *)((u8 *)b + 0x2);
        sv.vy = *(u16 *)((u8 *)b + 0x6);
        sv.vz = *(u16 *)((u8 *)b + 0xA);
        r = RotTransPers(&sv, (long *)sxy, (long *)&pz, (long *)&flag);
        q = *(UnkVec **)(p + 0xA8);
        sv.vx = *(u16 *)((u8 *)q + 0x2);
        sv.vy = *(u16 *)((u8 *)q + 0x6);
        sv.vz = *(u16 *)((u8 *)q + 0xA);
        *(s16 *)(c + 0x6) = r - RotTransPers(&sv, (long *)sxy, (long *)&pz, (long *)&flag) -
                            D_800DCECC[((D_80083228 + *(s16 *)(p + 0x94) + 0x100) >> 9) & 7] * 2;
    }
    else
    {
        *(s16 *)(c + 0x6) = 4;
    }
    func_800478B8(c);
    if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* One frame of a three-axis mover-with-drag, the relinked twin of this block's
   landed func_b25_80170D34 (csrc/ovl_dng_b25.c, dngcallee 4/4 on
   D_800814A0/func_800478B8/func_800A45D8/func_800BCB04): integrate each of the
   mover's three velocity words at p+0x54/+0x58/+0x5C into the UnkVec and wind
   each on by its drag at p+0x60/+0x64/+0x68.  X and Y undo their step whenever
   func_800BCB04 reports the new cell under 0x200 AND func_800A45D8 refuses it;
   Z instead clamps to floor - 0x11 and arms state 1 at p+0x1A.  Then re-send
   the view every fourth frame, ease the two 0x1000-capped brightness words at
   c+0x1C/+0x1E on by 0x64, and raise 0x8000 in the node's -0x2 and in
   D_800814A0 both when the p+0x26 countdown expires and when c+0x14 is
   already flagged.

   THE TWIN'S SHAPE IS NOT THIS BODY'S: func_b25_80170D34 runs Z FIRST and
   gates X and Y behind `state == 1', and it has no c+0x14 tail.  Here all
   three axes run unconditionally in X, Y, Z order and the +0x26 zero store
   joins the state-1 arm.  What carried over is the three idioms, all
   re-measured: the `(s16)func_800BCB04(...)' cast (the sll/sra pair), the
   `!= 0' test on the s16-returning func_800A45D8 (sll with no sra), and the
   brightness cap read off the stored register rather than reloaded.

   THE COUNTDOWN IS THIS UNIT'S OWN FORM, not the twin's: `(s16)(--*(u16 *)(p
   + 0x26)) <= 0' as func_b31_801708A0 above writes it, which is lhu/addiu
   -1/sh/sll 16/bgtz with no sra and no reload.  The twin's `--*(s16 *)(...)'
   loads `lh' where the target has `lhu'.

   182 words, 0 differing. */
void func_b31_80170D58(u8 *p, UnkVec *v, u8 *c)
{
    v->unk_00 += *(s32 *)(p + 0x54);
    *(s32 *)(p + 0x54) += *(s32 *)(p + 0x60);
    if ((s16)func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(s16 *)((u8 *)v + 0xA)) < 0x200)
    {
        if (func_800A45D8(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(s16 *)((u8 *)v + 0xA)) != 0)
        {
            v->unk_00 -= *(s32 *)(p + 0x54);
            *(s32 *)(p + 0x54) = 0;
            *(s32 *)(p + 0x60) = 0;
        }
    }
    v->unk_04 += *(s32 *)(p + 0x58);
    *(s32 *)(p + 0x58) += *(s32 *)(p + 0x64);
    if ((s16)func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(s16 *)((u8 *)v + 0xA)) < 0x200)
    {
        if (func_800A45D8(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(s16 *)((u8 *)v + 0xA)) != 0)
        {
            v->unk_04 -= *(s32 *)(p + 0x58);
            *(s32 *)(p + 0x58) = 0;
            *(s32 *)(p + 0x64) = 0;
        }
    }
    v->unk_08 += *(s32 *)(p + 0x5C);
    *(s32 *)(p + 0x5C) += *(s32 *)(p + 0x68);
    if (*(s16 *)((u8 *)v + 0xA) >
        (s16)func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(u16 *)((u8 *)v + 0xA) - 0x4) - 0x10)
    {
        *(s32 *)(p + 0x5C) = 0;
        *(s16 *)((u8 *)v + 0xA) =
            func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6), *(u16 *)((u8 *)v + 0xA) - 0x4) - 0x11;
        *(s16 *)((u8 *)v + 0x8) = 0;
        if (*(s16 *)(p + 0x1A) == 0)
        {
            *(s16 *)(p + 0x1A) = 1;
            *(s16 *)(p + 0x26) = 0;
        }
    }
    if ((++*(u16 *)(p + 0x28) & 3) == 0)
    {
        func_800478B8(c);
    }
    *(u16 *)(c + 0x1C) += 0x64;
    if (*(u16 *)(c + 0x1C) > 0x1000)
    {
        *(u16 *)(c + 0x1C) = 0x1000;
    }
    *(u16 *)(c + 0x1E) += 0x64;
    if (*(u16 *)(c + 0x1E) > 0x1000)
    {
        *(u16 *)(c + 0x1E) = 0x1000;
    }
    if ((s16)(--*(u16 *)(p + 0x26)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if (*(u16 *)(c + 0x14) & 0x8000)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

void func_b31_80171030(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u16 t;

    if ((s16)(--*(u16 *)(p + 0x2)) >= 5)
    {
        t = *(u16 *)(c + 0x1E) + 0x200;
    }
    else
    {
        t = *(u16 *)(c + 0x1E) - 0x200;
    }
    *(u16 *)(c + 0x1E) = t;
    *(u16 *)(c + 0x1C) = t;
    if (*(s16 *)(p + 0x2) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if (*(u16 *)(c + 0x14) & 0x8000)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The banked room script's SPAWNER for the state-9 actor: allocate a 0x112
   node off D_80083498, install func_b31_801712A8 as the node's +0x10 driver,
   dress the slot from the bank-local D_80175554 facing table, pick the
   +0x14/+0x1C flag pair from the low two bits of the caller's `a', and -- only
   for a==0 -- give one actor in two a random 0x20|rand palette out of
   func_800A48F0 and the OTHER bank-local table D_801755A4. Then hand the
   node to func_800A9C18 and arm the +0x8C continuation func_b31_801716F4.

   Not a twin of anything landed in this block: no carved sibling calls
   func_8003FD64 yet and the resident overlay has no func_800A9C18 caller in C.
   The structural template is the resident dungeon overlay's func_800B23F8
   (csrc/ovl_dungeon_800A4B88.c), which is the same allocate/dress/flag-arm/
   +0x9A-tail skeleton with a different driver, a different +0x13 state and
   without the a==0 arm; all three of ITS named facts hold here and are
   re-measured below on this body.
   114 words, 0 differing (0 aligned, and all 21 raw differences are the
   7 `jal's, 2 `j's and 6 `lui'/`addiu' pairs the verifier masks).

   THE FIRST PARAMETER MUST BE A SIGNED 16-BIT PARAMETER and that is the one
   fact that is not free. As `s32 a' with `(s16)a' written at the
   func_800A9C18 call the body is 111 words / 30 aligned differences -- the
   second copy of `a' ($s7, the one the sll/sra at the call reads) disappears
   entirely, because it only exists as the schedulable parameter copy a
   sub-word parameter type creates (see func_800B23F8's comment and
   docs/matching-levers.md, "A SUB-WORD parameter type is how a parameter copy
   becomes schedulable"). As `u16 a' it is 112 / 4: the a==0 gate folds to one
   `andi $v0, $s3, 0xFFFC'.

   `b' AND `c' MUST BE 16-BIT TOO, though they are only ever stored as the
   bytes at r+0x24 and r+0x25. Signedness is free (s16/s16 is also 0), the
   width is not: `u8 b, u8 c' and `u32 b, u32 c' are both 11 differing /
   13 aligned, `u8 b, u16 c' is 5 and `u16 b, u8 c' is 4 -- all of it the
   interleaved prologue copy order, which the target emits a0, a1, a3, a2.
   `d' is free at either width (s32 also 0).

   `w' IS A SECOND PAYLOAD POINTER and is load-bearing, exactly as in
   func_800B23F8: the three late stores go through the register the `c'
   parameter dies in ($s5), while $s0 stays live as func_800AA36C's FOURTH
   argument. Written through `p' with no `w' at all the body is 113 words /
   8 aligned differences. `w = p;' and `w = (u8 *)n + 0x20;' are
   byte-identical, and so is writing `w = p;' lower down -- the `move' lands
   between the +0x25 and +0x2C stores by scheduling, not by source order.

   `func_800AA36C(w, m, r, p)' and NOT `(w, m, r, w)': the same address twice
   costs the last word ($a3 comes from $s5), 1 aligned difference.
   `(p, m, r, p)' is 4.

   `*(s8 *)(w + 0x9C) = -1;' and NOT `w[0x9C] = 0xFF;' -- through a u8 lvalue
   gcc folds -1 to 0xFF, cse shares it with the neighbouring 0x9A store and
   the `addiu $v0, $zero, -0x1' disappears: 113 words, 2 aligned differences.

   NO DEVICES, and these are free (all measured at 114/0): the a==0 gate as
   `(a & ~3) == 0', `(s16)(a & ~3) == 0', `(u16)(a & ~3) == 0' or
   `((a & ~3) << 16) == 0' -- the truncation comes from `a' being s16, not
   from the cast; `k' inlined as `(a & 3)' at both tests; `k > 1' for
   `k >= 2'; and the two +0x2C stores spelled `*(u32 *)(...) = (u32)D_...'.
   Only `a & 0xFFFC' in the gate is wrong, at 112 / 4.

   func_b31_801712A8 and func_b31_801716F4 are address-taken here and are
   still INCLUDE_ASM stubs below, so both need a declaration above.
   THIS COPY'S OWN CONSTANT: 0x9 -> 0x1f.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
u8 *func_b31_801710E0(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *w;
    s32 k;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        w = p;
        n->unk_10 = (u32)func_b31_801712A8;
        p[0x13] = 31;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        *((u8 *)r + 0x25) = c;
        *(u8 **)((u8 *)r + 0x2C) = D_80175554;
        k = a & 3;
        *((u8 *)r + 0x24) = b;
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
                    *(u8 **)((u8 *)r + 0x2C) = D_801755A4;
                }
            }
        }
        func_800A9C18(n, m, r, a);
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b31_801716F4;
        func_800AA36C(w, m, r, p);
    }
    return p;
}

/* The banked room script's per-frame actor driver -- the relinked twin of the
   resident overlay's func_800D8728 (csrc/ovl_dungeon_800D50FC.c): past the
   engine's 0x2000 gate it runs func_800A9E70, then the record's own +0x8C
   continuation, then the +0x9A entry of this bank's D_80175600 facing table,
   re-aims the tile when the +0x6D facing moved under it, re-skins the slot
   for the eight-way facing, steps the mover by its velocity, runs the +0x9D
   bob counter and leashes +0x92/+0x88 to the ground height func_800BCB04
   reports. 275 words, 0 differing, first compile.

   THE TWIN IS THE LANDED func_b34_801718E0 (csrc/ovl_dng_b34.c, 258 words).
   THE ONE SHAPE DELTA, and exactly the +17 words: a new arm between the
   func_800A9E70 early return and the +0x8C continuation --
   `if ((p+0x14 & 0x800000) && p[0x9A] != 0x17) { clear the bit;
   func_b31_80174FE4(p, b, c, p); }'. Bank-local renames: the +0x8C gate
   compares against func_b31_801716F4 and the facing table is D_80175600.

   THE SPELLING FACT, worth 54 aligned differences: THE RECORD POINTER IS A
   SEPARATE LIVE VALUE HERE AND IT REACHES FIVE MORE SITES THAN b34's. b34
   routes only +0x1C and +0x88 through its alias; this body also routes the
   +0x6D facing compare, the +0x2A facing read and the FOURTH ARGUMENT of all
   three indirect/forwarded calls (the +0x8C handler, the D_80175600 entry and
   func_800AA36C) through it, which is why the target holds p in $s2 and the
   record in $s1 at those sites. Priced:

   | spelling                                          | words | aligned |
   | as written below                                  |  275  |    0    |
   | b34's split: `d' only for +0x1C / +0x88           |  275  |   54    |
   |   ... of which: the three a3 arguments -> p alone |  275  |   56    |
   |   ... the +0x6D compare -> p alone                |  275  |    1    |
   |   ... the +0x2A read -> p alone                   |  275  |    1    |
   | no alias at all, `p' at every use                 |  272  |  128    |
   | `s32 k1'/`s32 k2' instead of `s16'                |  272  |   15    |
   | one handler local instead of `h' and `h2'         |  275  |    3    |
   | the siblings' DUPLICATED ground-height tail       |  275  |    0    |

   The last row is b34's ONE fact that does NOT transfer. b34 prices the
   fourteen siblings' duplicated tail at 267 words / 74 differences and says
   writing it twice "is not a choice" because the extra `q + 0x1C' reference
   moves the record pointer above p in allocno_compare. On THIS body both
   spellings are 275 words / 0 differing -- jump2 cross-joins the duplicated
   copies for free, and the new arm's own p references have already settled
   the rank: the target carries b34's ONCE-WRITTEN tail and still allocates
   the registers the SIBLINGS' way round (p in $s2, the record in $s1). So the
   once/twice choice is FREE here and b34's inference from it is not a fact
   about this shape. Its other two priced facts both HELD, and reproduced
   b34's numbers exactly: 15 for `s32' and 3 for one handler local.

   `--raw' is 27 differing and that is exactly the relocation count (8 `jal',
   9 `j', 5 `%hi', 5 `%lo'), so no masked word hides a constant address.

   RECONCILED PROTOTYPE: this unit's forward declaration of
   func_b31_801712A8 said `void *' for argument 2; it is `UnkVec *'. The only
   use is the address-take in func_b31_801710E0, so nothing moved, and every
   definition in the unit was re-verified at 0 differing after the change. */
void func_b31_801712A8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    void (*h)(u8 *, UnkVec *, u8 *, u8 *);
    void (*h2)(u8 *, UnkVec *, u8 *, u8 *);
    u8 *e;
    s16 dir;
    s32 r;
    s32 v;
    s16 k1;
    s16 k2;

    d = p;
    if ((D_80083462 & 0x2000) != 0)
    {
        h = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
        if (h == (void (*)(u8 *, UnkVec *, u8 *, u8 *))func_b31_801716F4)
        {
            h(p, b, c, p);
        }
        else
        {
            p[0x71] &= 0x7F;
        }
        return;
    }
    dir = (s8)p[0x6D];
    if (func_800A9E70(p, b, c, p) != 0)
    {
        return;
    }
    if ((*(u32 *)(p + 0x14) & 0x800000) != 0 && p[0x9A] != 0x17)
    {
        *(u32 *)(p + 0x14) &= 0xFF7FFFFF;
        func_b31_80174FE4(p, b, c, p);
    }
    h2 = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
    if (h2 != NULL)
    {
        h2(p, b, c, d);
    }
    D_80175600[p[0x9A]](p, b, c, d);
    if (dir != *(s8 *)(d + 0x6D))
    {
        func_800AA36C(p, b, c, d);
    }
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        v = ((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7;
        k1 = v;
        k2 = v;
        if (*(s16 *)(p + 0x94) != k1)
        {
            e = *(u8 **)(c + 0x2C);
            if (e != NULL)
            {
                func_80047738(c, e[k1], *(s8 *)(c + 0x4));
            }
            *(s16 *)(p + 0x94) = v;
        }
        if (D_8006CCF8[k2] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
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
        }
        func_800A020C(*(s32 *)(d + 0x1C), c + 0xC);
    }
    else if ((*(u16 *)(c + 0x14) & 0x800) != 0)
    {
        *(u16 *)(c + 0x14) &= 0x8FFF;
    }
    else
    {
        *(u16 *)(c + 0x14) |= 0x7000;
    }
    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    if ((*(u16 *)(p + 0x98) & 0x8) != 0)
    {
        p[0x9D] = 0;
    }
    else
    {
        b->unk_14 += (*(s8 *)(p + 0x9D) * 5) << 14;
        p[0x9D]++;
    }
    *(s32 *)(p + 0x90) += b->unk_14;
    if ((*(u16 *)(p + 0x98) & 0x4) == 0)
    {
        r = func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(u16 *)(d + 0x88) - 0x20);
        if ((s16)r < 0x200)
        {
            if (*(s16 *)(p + 0x92) + *(s16 *)(d + 0x88) < (s16)r)
            {
                *(u32 *)(d + 0x1C) &= 0xF7FFFFFF;
            }
            else
            {
                if ((s16)r >= *(s16 *)(d + 0x88))
                {
                    *(s32 *)(p + 0x90) = 0;
                }
                else
                {
                    *(s16 *)(p + 0x92) = r - *(u16 *)(d + 0x88);
                }
                b->unk_14 = 0;
                *(u32 *)(d + 0x1C) |= 0x8000000;
                p[0x9D] = 0;
            }
            if ((*(u32 *)(d + 0x1C) & 0x40000000) != 0)
            {
                *(u32 *)(d + 0x1C) &= 0xBFFFFFFF;
                r = func_800BCB04((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)(d + 0x88) - 0x20);
                *(u16 *)(p + 0x92) += *(u16 *)(d + 0x88) - r;
                *(u16 *)(d + 0x88) = r;
            }
        }
        else
        {
            *(u32 *)(d + 0x1C) &= 0xF7FFFFFF;
        }
    }
    else
    {
        *(u32 *)(d + 0x1C) &= 0xF7FFFFFF;
    }
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)(d + 0x88) + *(u16 *)(p + 0x92);
    *(u16 *)(c + 0x14) |= 0x40;
}

/* The +0x8C handler at the head of this bank's actor machine -- the relinked
   twin of the resident overlay's func_800D8C64 (csrc/ovl_dungeon_800D50FC.c),
   which func_b31_801738B8 below arms. Four early exits on the D_80083462 flag
   word and d+0x1C's bits, the +0x9A state byte set to 0xE, the facing
   re-dress from the bank-local byte tables, then either the inlined d+0x46
   dispatch or the walk. 365 words, 0 differing, first compile.

   THE TWIN IS THE LANDED func_b09_80171728 (csrc/ovl_dng_b09.c, 363 words).
   THE ONLY SHAPE DELTA, and the whole +2 words: the state-0xE arm's +0xA0
   seed is `(rand() & 0x1F) + 0xF' where b09 stores a flat 0x14. rand() is
   func_80069EF8 (splat/common_syms.txt) and needs no declaration.

   THE RELINK IS OTHERWISE A RENAME, read off the listing: D_80174E4C ->
   D_801755A4, D_80174E44 -> D_8017559C, D_80174DFC -> D_80175564,
   D_80174E2C -> D_80175594, func_b09_80171CD4 -> func_b31_80171CA8,
   func_b09_80171F40 -> func_b31_80171EEC, func_b09_801743E8 ->
   func_b31_8017430C, func_b09_80172710 -> func_b31_801726B0,
   func_b09_801728D4 -> func_b31_80172874, func_b09_801729EC ->
   func_b31_8017298C, func_b09_80174928 -> func_b31_80174FE4.

   AND ONE TABLE SPLIT: b09 dresses from the single D_b09_80174DEC at all
   three of its sites; here the state-0xE dress and the final dress take
   D_80175554 but THE 0x80000 ARM TAKES D_8017555C. That distinction is
   INVISIBLE TO `ovlverify' -- it masks %hi/%lo, so D_80175554 in the 0x80000
   arm also measures 365 words, 0 differing. It comes from the listing's
   relocations and nowhere else. `--raw' is 87 differing and that is exactly
   the relocation count (25 `jal', 10 `j', 28 `%hi', 24 `%lo'), so no masked
   word is hiding a constant address.

   b09's STATED FACTS ALL HELD, re-measured here, with both spellings priced:

   | spelling                                          | words | aligned |
   | as written below                                  |  365  |    0    |
   | ONE shared table local, not e / e2 / e3 / e4      |  365  |    4    |
   | the two state-0xE stores in the other order       |  366  |    6    |
   | the 0x80000 arm's p+0x90 = 0 FIRST, not last      |  352  |   23    |
   | `w' assigned AFTER the d+0x2A store               |  366  |   16    |
   | no `w' local, D_800814A8 subscripted in place     |  366  |   16    |

   The shared-local row reproduces b09's own 4 exactly and the p+0x90 row its
   23. b09 priced only the EXISTENCE of `w', not its position; both wrong
   spellings cost the same 16 here, so what is load-bearing is that the
   D_800814A8 load precedes the d+0x2A store, not that it goes in a local.

   THIS FUNCTION OWNS jtbl_b31_80170808, the 12-entry table at rodata offset
   0x0, for the switch over (d + 0x46) & 0x3FFF. Entries, cases 1..12:
   1,2,3 -> the func_800AAF00 arm; 4, 10 and 11 -> `default' (the walk), so
   they carry no label of their own; 5,6,7 -> the func_800A0818 / D_800814A8
   arm; 8 -> func_b31_801726B0 then func_b31_80172874; 9 ->
   func_b31_80174FE4; 12 -> func_800A9A0C, written as a `case' label inside
   the `w[0x9A] != 0x11' arm. */
void func_b31_801716F4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s16 n;
    s32 v;
    u16 x;
    u8 *e;
    u8 *e2;
    u8 *e3;
    u8 *e4;
    s32 m;
    u8 *w;

    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b31_80171CA8(p, b, c, d);
        return;
    }
    if (d[0x25] == 0)
    {
        func_800AA79C(p, b, c, d);
        if (*(u8 **)(c + 0x2C) != D_801755A4)
        {
            e = D_8017559C;
            *(u8 **)(c + 0x2C) = e;
            func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x200) != 0)
    {
        if (*(u8 **)(c + 0x2C) == D_801755A4)
        {
            p[0x9A] = 0xD;
            p[0x9B] = 1;
            *(u32 *)(p + 0x8C) = 0;
            *(s32 *)(d + 0x1C) &= ~0x40000;
            return;
        }
        if (func_800AA924(p, b, c, D_8017559C) != 0)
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
            e2 = D_80175554;
            if (*(u8 **)(c + 0x2C) != e2)
            {
                *(u8 **)(c + 0x2C) = e2;
                func_80047784(c, e2[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            }
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0xA0) = (rand() & 0x1F) + 0xF;
            p[0x9A] = 0xE;
        }
        *(u16 *)(p + 0x98) &= ~0xC;
        if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, D_80175564) != 0)
        {
            return;
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            func_b31_8017430C(p, (u8 *)b, c, d);
            e3 = D_8017555C;
            *(u8 **)(c + 0x2C) = e3;
            func_80047784(c, e3[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s32 *)(p + 0x90) = 0;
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
            func_b31_80171EEC(p, b, c, d);
            return;
        }
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((D_80083462 & 0x2000) != 0 &&
                (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
            if ((s16)func_b31_8017298C(p, b, c, 0) == 0)
            {
                return;
            }
            *(u16 *)(d + 0x46) |= 0x4000;
            if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
            {
                func_b31_80171EEC(p, b, c, d);
                return;
            }
        }
        switch (*(u16 *)(d + 0x46) & 0x3FFF)
        {
        case 8:
            if ((s16)func_b31_801726B0(p, b, c, d) != 0)
            {
                return;
            }
            func_b31_80172874(p, b, c, d);
            return;
        case 9:
            func_b31_80174FE4(p, b, c, d);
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
            func_800AAF00(p, b, c, (s32)D_80175594, func_b31_801716F4);
            return;
        default:
            func_b31_80171EEC(p, b, c, d);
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
                if ((s16)func_8009FD7C(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25]) != 0)
                {
                    *(s16 *)(d + 0x2A) =
                        func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
                }
            }
        }
    }
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((*(u16 *)(c + 0x14) & 0x40) != 0)
    {
        return;
    }
    e4 = D_80175554;
    if (*(u8 **)(c + 0x2C) == e4)
    {
        return;
    }
    *(u8 **)(c + 0x2C) = e4;
    func_80047784(c, e4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
}

/* The banked room script's step-the-walk handler, the relinked twin of the
   resident overlay's func_800D904C in csrc/ovl_dungeon_800D50FC.c: advance
   the actor one cell of its queued path, swap in the D_b31_8017554C facing
   table, re-aim the sprite, and either stop at state 0xF or hand on to
   func_b31_80172634.  145 words, 0 differing.

   THE GATE IS THE TWIN'S, INVERTED.  func_800D904C sets state 0xF on
   `(s16)t == 3 && (D_80083462 & 0x80 || c[0x14] & 0x8000)`; here the `t`
   test goes the other way -- func_b31_80172634 is called only on
   `(s16)t == 3 && !(D_80083462 & 0x80) && !(c[0x14] & 0x8000)`, and 0xF is
   the else arm.  The listing shows it: `bne $v0, $v1, .Lb07_8017172C` lands
   on an `addiu $v0, 0xF` of its own, the copy reorg left behind when it
   stole the else arm's `addiu` into the two `bnez` delay slots.  Written the
   twin's way round the function is 143 words and 46 differing: the two arms
   swap, and jump.c then cross-jumps the `sw $zero, 0x8C($s4)` that the
   target keeps in both.

   DEVICE: `x + ((x + x) - x - x)` on func_800A0818's first argument.  It is
   the phantom zero of docs/matching-levers.md :11693 -- cse keeps the three
   insns, flow counts them as references on `x`, and combine deletes them, so
   it emits nothing and ties nothing.  Its job here is allocation only:
   without it `d` outranks the `x`/`t` quantity in global-alloc and the two
   swap callee-saved registers, `d` taking $s0 and `x` $s1 where the target
   has $s1 and $s0 -- 145 words, 28 differing, every one of them that rename
   (and `t`, which shares `x`'s register, renames with it).  What the
   function does without it: the same 145 instructions with two callee-saved
   registers exchanged.  It does NOT warn under -Wall: nothing is read
   uninitialised.

   Measured and rejected, all 145 words unless stated:
     the phantom on func_8009A3D0's first argument instead          7
     the phantom as its own statement, `x = x + ((x + x) - x - x);` 2
     the phantom on `y` as well as `x`                              28
     `__asm__("" ::"r"(x));` before the func_8009A3D0 call          2
     no device at all                                               28
     no device, declaring `x` and `y` first                         28
     no device, `s16 x, y`                                          28
     no device, `d` copied into a local before the first test       28
     merging `t` into `x`                                           53
     merging `r` into `y`                                146 words, 112
     a local for the 0x300/0x3000 select                 146 words, 118
     `x` and `y` inline, no locals                       144 words, 120
     `x` and `y` computed before the table swap          146 words, 134 */
void func_b31_80171CA8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 r;
    s32 t;
    s32 n;
    s32 x;
    s32 y;

    if (*(s8 *)(d + 0x71) > 0 && d[0x71] > *(s16 *)(d + 0x8A))
    {
        if (*(u8 **)(c + 0x2C) != D_b31_8017554C)
        {
            *(u8 **)(c + 0x2C) = D_b31_8017554C;
            func_80047784(c, D_b31_8017554C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        x = c[0x24];
        y = c[0x25];
        func_8009A3D0(x, y, (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        r = func_800A0818(/* DEVICE: the phantom zero.  See the header. */
                          x + ((x + x) - x - x), y, *(d + *(s16 *)(d + 0x8A) + 0x74), *(d + *(s16 *)(d + 0x8A) + 0x7C), (u16 *)(p + 0x98));
        t = func_8009A66C((s16)r, c, d, 0x20);
        c[0x24] = *(d + *(s16 *)(d + 0x8A) + 0x74);
        c[0x25] = *(d + *(s16 *)(d + 0x8A) + 0x7C);
        *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x8A) + 1;
        func_8009A21C(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        *(s16 *)(d + 0x2A) = r;
        if ((s16)t == 3 && (D_80083462 & 0x80) == 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            func_b31_80172634(p, b, c, d);
        }
        else
        {
            p[0x9A] = 0xF;
        }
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

/* The banked room script's walk step, the relinked twin of the resident
   overlay's func_800D92C0 (csrc/ovl_dungeon_800D50FC.c) with three extra
   pre-loop arms: the +0x400/+0x10 pair that re-aims through func_800A02AC or
   func_800A04F0, and the +0x2000/+0x20000 arm that compares the cursor
   against D_80082E80's. Everything after that is func_800D92C0's eight-step
   D_8006CD00 sweep. 466 words, 0 differing.

   THE SECOND PARAMETER IS NEVER READ IN THE BODY AND MUST STILL BE DECLARED
   AND PASSED ON. func_b31_801726B0's call sets only $a0, $a2 and $a3, so its
   $a1 is this function's own incoming $a1, reaching it untouched; the
   parameter is there to carry it.

   func_800BCB04 HAS TO COME THROUGH THE s16 ALIAS, AND IT DECIDES THE WHOLE
   FUNCTION'S REGISTER ASSIGNMENT. `i = func_800BCB04h(...)' is a halfword
   assignment into `i' itself; with the landed `s32 func_800BCB04' and an
   `(s16)' cast the result needs a temporary instead, which takes `i's
   allocno from 17 references over 113 insns down to 14 over 107. The
   priority global.c's allocno_compare computes is
   floor_log2(refs)*refs/live_length, so 4*17/113 beats `d's 6*85/860 and `i'
   is allocated first and takes $s1, while 3*14/107 does not and `i', `d' and
   `c' come out rotated: 466 words, 126 differing.

   AND THE LOOP'S HEADING VALUE SHARES `e' WITH THE TWO ACTOR LOOKUPS. In its
   own local of any type or spelling it is 3 differing -- the `lh' of d + 0x2A
   lands in $a0 where the target has $v1 -- because global.c's
   expand_preferences gives it `s's hard-register preference (it dies in the
   insn that sets `s') and `s' prefers $a0, where the `sll'/`sra' feeding
   func_8009A66C's first argument is local-allocated. Sharing `e', whose other
   live range is in the pre-loop arms, gives the allocno the hard-register
   conflicts that put $a0 out of reach, and find_reg keeps $v1.

   Measured, on this body, by deletion: writing the 0x20000 arm's
   D_80082E80 through a local is 465 words / 23 differing, and the resident
   twin's own note explains why the D_8006CCE8 lookup must stay inline. The
   first gate with the func_800A9A0C call as the *taken* arm rather than the
   if-body is 11 differing. The tail's D_80083460 through `g' instead of its
   own `g2' is 3 differing. The `(s16)' casts on the three s32-returning
   callees are load-bearing -- func_8009A66C 2 words, func_b31_801726B0 1,
   func_8009A180 1 -- while those on the s16-returning func_800A0134,
   func_8009FD7C and func_8009A540 measure 0 and are left off.

   D_800E2970 is indexed as an array of a 0x14-byte record so the +0xC read
   keeps its own displacement; written as `*(u16 *)(D_800E2970 + j * 0x14 +
   0xC)' the constant folds into the `%lo' and the displacement goes to 0. */
void func_b31_80171EEC(u8 *p, void *b, void *c, u8 *d)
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
        if (d[0x12] >= 2 || (s16)func_b31_801726B0(p, b, c, d) == 0)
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
               wrapped in a do-while(0). Worth 4 differing: without it the
               function still builds at 466 words but the loaded word and
               the `lui 0x8000' swap $v0 and $v1. Plain
               `*(s32 *)(d + 0x14) |= 0x80000000;' is 4 differing, as are
               `= *(s32 *)(d + 0x14) | 0x80000000', `|= (s32)0x80000000' and
               hoisting the loaded value into a local of its own. No
               uninitialised read, so nothing warns under -Wall. Same
               construct, same place, as the landed func_800D92C0's `cc2'. */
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
                if ((s16)func_8009A66C(m, c, d, 0x20) <= 0)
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
        else if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            e = (s32)func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A));
            if (e != 0 && (*(s32 *)(e + 0x1C) & 0x2000) != 0 && func_800A0134((u8 *)e, d) < 0x81 &&
                func_8009A540(((s16)(*(u16 *)(d + 0x2A)) >> 9) & 0xFFFF, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25),
                              (s16)(*(u16 *)(d + 0x88) - 0x20)) != 0)
            {
                d[0x71] &= 0x7F;
                return;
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
        if ((s16)func_8009A66C((s16)s, (u8 *)c, d, 0x20) > 0)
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
               insn's destination then has reg_n_sets != 1. Written inline as
               `*(u8 *)(kk + (s32)D_8006CCD8)' it is 8 differing. The second
               lookup must stay inline -- cse knows D_8006CCE8 is
               D_8006CCD8 + 0x10 and folds its `%hi'/`%lo' away. */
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
                /* DEVICE: the return wrapped in a do-while(0). Worth 4
                   differing. A plain `return;' here leaves reorg filling
                   only one of the three branches into the `i++' join with a
                   copy of `addiu $v0, $s1, 0x1', where the target has all
                   three, and puts a `nop' in the third branch's delay slot
                   instead. No uninitialised read, so nothing warns under
                   -Wall. Same construct, same place, as the landed
                   func_800D92C0. */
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

/* State 0x10 with a 0x9E countdown of 2, then dress c from the bank-local
   D_8017556C byte the facing at d+0x2A selects and set the sprite size.
   31 words, 0 differing, FIRST COMPILE.

   THE TWIN IS THE LANDED func_b34_80172BD8 (csrc/ovl_dng_b34.c, 27 words,
   dngtwin 0.862). THE RELINK is D_80174EC8 -> D_8017556C, and the whole
   +4 words is the trailing `*(s16 *)(c + 0x1E) = 0xC00': two words for the
   `addiu'/`sh' and two more for the $s0 save and restore that keeping `c'
   live across func_80047784 costs. b34 needs no callee-saved register at
   all, which is why its frame is smaller.

   b34's ONE STATED FACT INVERTS TO FREE HERE. It says the table base is a
   pointer local "because it is used twice"; with D_8017556C named directly
   at both the c+0x2C store and the func_80047784 index this body is also
   31 words / 0 differing. The local below is kept because it reads well,
   not because anything measured asks for it. */
void func_b31_80172634(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    p[0x9A] = 0x10;
    p[0x9B] = 0;
    *(s16 *)(p + 0x9E) = 2;
    t = D_8017556C;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    *(s16 *)(c + 0x1E) = 0xC00;
}

/* The banked room script's "same slot" branch, the relinked twin of the
   resident overlay's func_800CA788: with the D_80083460 gates clear, ask
   func_800A04F0 what sits under the cursor, and if the two headings are
   within 0x40 of each other put the actor into state 0x11, swap in the
   D_80175554 facing table and re-aim through func_8009C93C.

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
s32 func_b31_801726B0(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
    if ((u16)(0x40 + -func_800A0134(t, d)) > 0x80)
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
    e = D_80175554;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    return 1;
}

/* The banked room script's unconditional "same slot" entry, the 70-word
   sibling of func_b03_80171DA0 above (the relinked twin of the resident
   overlay's func_800CA788) with the cursor pick and the heading window cut
   out: past the single D_80083462 0x2000 gate and the two func_800A2B5C
   tests, put the actor into state 0x11, swap the D_80175554 facing table
   into the slot's +0x2C and re-aim through func_8009C93C.

   THIS ONE IS `void` AND IT CARRIES NO LEFTOVER LOCAL. All three gates fall
   straight into the epilogue with no $v0 set, and the calls here need exactly
   the 0x30 frame the five register saves and func_8009C93C's 0x18 outgoing
   area add up to -- so the 8-byte aggregate func_b03_80171DA0's comment had
   to invent is absent. Adding `s32 unused[2];` back is 12 differing, every
   $sp-relative offset and both ends of the frame.

   AND THE +0x84/+0x85 PAIR MOVED TO THE TAIL. func_b03_80171DA0 stores them
   before the table swap; here they are AFTER the func_8009C93C call, which is
   the only place the scheduler cannot hoist them from. In the sibling's
   position they are 28 differing. `d[0x6D] -= 1;` stays BEFORE that call as
   in the sibling: after it is 10 differing.

   | spelling                                   | words | differing |
   | as written below                            |  70   |     0     |
   | +0x84/+0x85 before the table swap           |  70   |    28     |
   | `s32 unused[2];` restored                   |  70   |    12     |
   | `d[0x6D] -= 1;` after func_8009C93C         |  70   |    10     |
   | p stores in +0x9A, +0x9B, +0x8C order       |  70   |     2     |
   | plain `if (func_800A2B5C(d) != 0)`          |  68   |    51     |

   The `(s16)` on both func_800A2B5C tests is the target's `sll $v0, $v0, 16`
   / `bnez` halfword test; dropping it costs the two `sll`s and 51 differing.
   Three equal spellings, all 0: the gate read as
   `g = (u8 *)&D_80083460; *(u16 *)(g + 0x2)` the way the sibling spells it,
   D_80175554 used directly at both sites with no `e` local, and one
   shared `goto fail` label in place of the three plain `return;`s. The
   simpler of each pair is kept. 70 words, 0 differing on the first compile. */
void func_b31_80172874(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
    e = D_80175554;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    d[0x84] = 0x7C;
    d[0x85] = 0;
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
s32 func_b31_8017298C(u8 *a, void *b, void *c, s32 d)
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
        func_b31_80171EEC(p, b, c, p);
        return 0;
    }
    switch (r)
    {
    case 0:
        p[0x9A] = 0xE;
        func_800A9A0C(p);
        return 0;
    case 2:
        func_b31_80171EEC(p, b, c, p);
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

/* func_800D9884 (csrc/ovl_dungeon_800D50FC.c) minus its trailing D_80083462
   test: the outer gate's failure falls through to the epilogue and the inner
   gate's failure returns, so both branches land on the same word, and the
   installed handler is the bank-local func_b31_801716F4. 31 words,
   0 differing, first compile.
   THIS COPY'S OWN CONSTANT: 0x4 -> 0x3.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b31_80172AD0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    if (func_800AB1C0(p, b, c, d) != 0)
    {
        func_800AD594(d, 3);
        func_800A4ACC(d);
        if ((s16)func_800AD9B4(c, d) <= 0)
        {
            return;
        }
        *(void **)(p + 0x8C) = func_b31_801716F4;
        *(s32 *)(p + 0x90) = 0;
    }
}

/* The banked room script's fall-and-land state machine: the four-state
   p[0x9B] fallthrough switch, the `(num << 16) / step' interpolation into
   b->unk_0C / unk_10, and the shared func_800A2B04 / func_800AD594 /
   func_800A4ACC / func_800AD9B4 tail. 249 words, 0 differing, FIRST COMPILE.

   THE TWIN IS THE LANDED func_b10_80172C54 (csrc/ovl_dng_b10.c, 242 words,
   dngtwin 0.937), itself the relinked twin of the resident func_800D991C.
   Frame and save list are byte-identical to b10's, so its allocation facts
   are in budget here.

   THE RELINK: D_801759A8 -> D_80175574 (case 0), D_801759B8 -> D_8017557C
   (case 2), D_80175988 -> D_80175554 (case 3), func_b10_801717F4 ->
   func_b31_801716F4, and func_800AD594's second argument is 3 where b10's
   is 4. THE THREE DRESS SITES TAKE THREE DIFFERENT TABLES and that is
   invisible to ovlverify, which masks %hi/%lo -- read off the listing's
   relocations at 0x80172BC4, 0x80172D6C and 0x80172DC8.

   THE WHOLE +7 WORDS is four new sprite-size stores b10 has not got:
   `*(s16 *)(c + 0x1E)' = 0x1000 in case 0, 0xC00 in case 2, 0x1000 in
   case 3 and 0x1000 again in the shared tail.

   Facts measured here, both spellings priced:

   | spelling                                            | words | aligned |
   | as written below                                    |  249  |    0    |
   | the tail's c+0x1E store AFTER func_800A2B04         |  250  |   12    |
   | the three b zero stores 0x0C,0x10,0x14 (not 14,10,C)|  249  |    4    |
   | the +0x96 countdown as `(s16)(--*(u16 *)(p+0x96))'  |  249  |    0    |
   | case 3's D_80175554 through a pointer local         |  249  |    0    |

   So the tail's store POSITION and the zero-store ORDER are load-bearing and
   the countdown spelling and the table local are not. b10's own two stated
   facts -- the first numerator split into three statements while the second
   stays inline, and the nested tail guard rather than an `&&' chain -- are
   carried unchanged and were NOT re-priced; b10 inherited them unmeasured
   from func_800D991C too, so treat them as assertions, not measurements. */
void func_b31_80172B4C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    s32 u;
    s32 w;
    s32 v;
    u16 x;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x6000) == 0)
        {
            break;
        }
        *(u8 **)(c + 0x2C) = D_80175574;
        func_80047784(c, D_80175574[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(c + 0x1E) = 0x1000;
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x8000000;
        *(s16 *)(p + 0x9E) = 5;
        *(s32 *)(p + 0xA4) = 0;
        p[0x9B] += 1;
    case 1:
        *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA4);
        if (*(s16 *)(p + 0x9E) != 0)
        {
            u = c[0x24] << 6;
            w = *(s16 *)((u8 *)b + 0x2) - 0x20;
            u -= w;
            b->unk_0C = (u << 16) / *(s16 *)(p + 0x9E);
            w = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - w) << 16) / *(s16 *)(p + 0x9E);
            *(s32 *)(p + 0xA4) = -func_800644B8(*(s16 *)(p + 0x9E) * 409) << 10;
        }
        *(s32 *)(p + 0x90) += *(s32 *)(p + 0xA4);
        if ((*(s16 *)(p + 0x9E) -= 1) < 0)
        {
            *(s32 *)(p + 0x90) = 0;
            *(u16 *)(p + 0x98) &= ~8;
            *(s32 *)(d + 0x1C) |= 0x8000000;
            p[0x9B] += 1;
        }
    case 2:
        if ((*(s32 *)(d + 0x1C) & 0x8000000) != 0)
        {
            *(u16 *)(p + 0x98) &= ~8;
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            *(u8 **)(c + 0x2C) = D_8017557C;
            func_80047784(c, D_8017557C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s16 *)(c + 0x1E) = 0xC00;
            p[0x9B] += 1;
        }
        break;
    case 3:
        if (*(u8 **)(c + 0x2C) != D_80175554)
        {
            *(u8 **)(c + 0x2C) = D_80175554;
            func_80047784(c, D_80175554[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s16 *)(c + 0x1E) = 0x1000;
        }
        break;
    }

    if ((*(s16 *)(p + 0x96) -= 1) > 0)
    {
        return;
    }
    b->unk_14 = 0;
    b->unk_10 = 0;
    b->unk_0C = 0;
    *(s16 *)(c + 0x1E) = 0x1000;
    func_800A2B04(b, c[0x24], c[0x25]);
    func_800AD594(d, 3);
    func_800A4ACC(d);
    g = (u8 *)&D_80083460;
    if (*(s16 *)(g + 0x8) != 0)
    {
        *(u16 *)(g + 0x8) -= 1;
    }
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x2000) != 0)
    {
        if ((*(u16 *)(d + 0x46) & 0x8000) != 0)
        {
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
    }
    else if ((v & 0x410) == 0)
    {
        if ((v & 0x20000) != 0)
        {
            *(s16 *)(d + 0x2A) =
                func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
        }
    }
    if ((s16)func_800AD9B4(c, d) > 0)
    {
        *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        func_800A9A04(d);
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
void func_b31_80172F30(u8 *p, void *b, void *c, void *d)
{
    if (func_800AB378() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        }
    }
}

/* The actor's +0x9B state machine for the hand-off at the end of a carry, the
   relinked twin of func_b42_80172F04 (csrc/ovl_dng_b42.c, dngtwin 0.743, and
   dngcallee 7 of 8 symbols) with FIVE states where the twin has four: state 0
   waits for c+0x14's 0x8000 and either jumps straight to state 4 with 0x6000
   raised and func_8009C12C called, or zeroes the UnkVec's three words and
   steps on; state 1 dresses c from this bank's D_80175584 facing table on the
   fourth frame, raises 0x800, and clears it again on the seventh; state 2 is
   a bare step that FALLS THROUGH into state 3's frame counter, which calls
   func_8009C12C on the seventh frame and rings func_800A56E0(0x814) on the
   third; state 4 arms func_b31_801716F4 as the +0x8C continuation.

   OWNS A JUMP TABLE: jtbl_b31_80170838, 6 words = 5 entries + one pad word,
   at 0x80170838, which is 0 mod 8 so `.align 3' places it.  minval 0 -- the
   dispatch is a bare `sltiu $v1, 0x5' on the `lbu' with no subtraction, so
   the cases are 0..4.  The range check branches to the EPILOGUE
   (.Lb31_801731AC), not to any table entry, so there is NO `default:' in the
   source and the arms are written 0,1,2,3,4 in entry-address order; the
   sixth word is gcc's pad, not a sixth arm.

   TWO ARMS FALL THROUGH, and the table is how you know: .Lb31_801730F8
   (case 2) is two statements long and ends with no jump at all, running
   straight into .Lb31_80173108 (case 3), which in turn runs into
   .Lb31_80173164 (case 4).  State 2's `p[0x9B]++; *(s16 *)(p + 0x96) = 0;'
   is ALSO written out a second time at the end of state 1 and in state 0's
   else arm -- three copies in source, which jump2 cross-joins down to the
   two the listing shows (.Lb31_801730E4 and .Lb31_801730F8).  The pair
   cannot collapse to one because state 2's copy falls through where the
   other ends in a `return'.

   THE TWIN'S INCREMENT SPELLING HOLDS AND IT IS THE ONE FACT WORTH NAMING:
   `*(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;' followed by a plain
   `if (*(s16 *)(p + 0x96) == 4 ...)' is what emits the `sll 16'/`sra 16'
   pair at 80173044 -- cse substitutes the just-stored value for the reload
   and has to sign-extend it, so the apparent `(s16)(++*(u16 *)...)' idiom is
   NOT what is written here.  The SECOND gate in each of states 1 and 3 does
   reload (`lh $v1, 0x96($s0)') because the intervening call kills cse.
   141 words, 0 differing. */
void func_b31_80172F94(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            p[0x9B] = 4;
            *(u16 *)(c + 0x14) |= 0x6000;
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            return;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        return;
    case 1:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) == 4 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u8 **)(c + 0x2C) = D_80175584;
            func_80047784(c, D_80175584[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(u16 *)(c + 0x14) |= 0x800;
        }
        if (*(s16 *)(p + 0x96) == 7 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u16 *)(c + 0x14) &= 0xF7FF;
            p[0x9B]++;
            *(s16 *)(p + 0x96) = 0;
        }
        return;
    case 2:
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        /* fall through */
    case 3:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) == 7 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
        }
        if (*(s16 *)(p + 0x96) == 3)
        {
            func_800A56E0(0x814);
        }
        /* fall through */
    case 4:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        func_800AD594(d, 0x100);
        *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        D_8008346C = 0;
        func_800A4ACC(d);
        *(u16 *)(d + 0x46) &= 0x7FFF;
        return;
    }
}

/* The actor's +0x9B state machine for the three-slot carry, FOUR states:
   state 0 picks the slot triple out of (d + 0x46) & 0x3FFF and hands it to
   func_800A94A0, state 1 waits on func_8003F270 and FALLS THROUGH into
   state 2, which runs a +0x96 countdown and spawns the 0x212 decoration
   node, and state 3 runs its own countdown, re-arms the bank-local
   D_80175554 facing table and re-installs func_b31_801716F4.
   444 words, 0 differing. Five compiles; the one real fault is below.

   THE TWIN IS THE LANDED func_b27_801737C8 (csrc/ovl_dng_b27.c, 425 words,
   dngtwin 0.743). State 0 and state 3 are b27's line for line with the
   bank's symbols; state 2 is a different machine.

   DELTAS FROM b27, all read off the listing. State 0's func_800A94A0
   success arm gains `*(s16 *)(p + 0x96) = 0x11', the D_801755CC dress and
   the c+0x14 0x800 raise (which jump2 cross-joins with state 1's). State 1
   loses b27's `c+0x14 &= 0xF7FF'. State 2 is new work: a `*(s16 *)(p+0x96)'
   predecrement gated `<= 0 || (c+0x14 & 0xE000)', a `+0x96 == 8' D_80175594
   re-dress, a `+0x96 < 2' escape, and a spawn that installs
   func_b31_80171030 as the node's step, writes 8 at n+0x22 where b27 writes
   b27's 0x13/0x0 pair, seeds the mover from `b' DIRECTLY instead of
   copy-then-jitter, sets unk_1C/unk_1E to 0x200 not 0x1000, copies its 12
   bytes from D_801755D4, and paints 0xE0/0x20/0x20 under a
   `switch (rand() & 3)' where b27 paints 0x80/0x20 under three independent
   bit tests -- with `r->unk_12 = t + 0x7DC6' in place of b27's constant
   0x7DCF. State 3 is b27's with D_80175554 and func_b31_801716F4.

   Facts measured here, both spellings priced:

   | spelling                                            | words | aligned |
   | as written below                                    |  444  |    0    |
   | `s32 t' for the rand()&3 paint selector             |  443  |    8    |
   | jitter as `half - 0x20 + (rand() & 0x3F)'           |  447  |   14    |
   | the same, but summed into an `s32' local first      |  444  |    6    |
   | jitter as written, summed into an `s32' local       |  444  |    0    |
   | the five slot stores ascending, not descending      |  444  |    6    |
   | the `switch (t)' outside the `if (t != 0)' gate     |  442  |   15    |

   THE ONE FAULT IS THE JITTER'S ASSOCIATION, AND IT IS A convert.c FACT,
   NOT AN ALLOCATION ONE. `half - 0x20 + (rand() & 0x3F)' stored through
   `*(s16 *)' is a NARROWING conversion of a PLUS_EXPR, so convert.c's
   `trunc1' arm distributes the truncation into the operands; the inner
   `half - 0x20' gets `typex = unsigned_type (short)' because its unwidened
   left operand is the `u16' load, and fold then rewrites MINUS(half, 32) as
   PLUS(half, 65504) IN THAT UNSIGNED SHORT TYPE. 65504 is not an `addiu'
   immediate, so cc1psx materialises it with `ori $s6, $zero, 0xFFE0' and
   loop.c hoists that constant out of the spawn loop into an EIGHTH
   callee-saved register -- the +3 words, and the frame grows to -0x40.
   Putting the constant on the rand side instead makes fold's `associate:'
   arm, the `split_tree (arg1, ...)' branch, rebuild it as
   `(half + -32) + rand' in SImode, and `addiu $v1, $v1, -0x20' on the LOAD
   is what comes out. An `s32' local for the sum fixes the register count
   but NOT the association, which is why that row reads 444/6 and not 0.

   b27's `k'-as-s32 fact HOLDS, in the shape of the selector row above and
   at b27's own figure of 8. Its __builtin_abs sign fix, its descending
   compare-chain order, its `g2' local and its `D_8006DE24[g[0]]' indexing
   are carried unchanged and were not re-priced. b27's ONE CONJUNCTION FACT
   -- "the two mover jitters must be TWO s32 LOCALS computed BEFORE the two
   read-modify-writes" -- is NOT APPLICABLE here: this body has no
   read-modify-write on the mover, and the locals measure FREE once the
   association is right.

   THIS FUNCTION OWNS jtbl_b31_80170850, at rodata offset 0x48, `.align 3':
   SEVEN live entries for state 0's switch over the 0x3FFF field plus ONE
   PAD WORD (`.word 0x00000000' at 0x8017086C -- 7 entries is 0x1C bytes,
   4 mod 8). Entries, cases 1..7:
     +0x00  .Lb31_801732F0   case 1 -> g = d + 0x8
     +0x04  .Lb31_801732E8   case 2 -> g = d + 0xB
     +0x08  .Lb31_801732E0   case 3 -> g = d + 0xE
     +0x0C  .Lb31_801732F8   case 4 -> the `default', g = NULL
     +0x10  .Lb31_801732A0   case 5 -> k = 1, into case 1's arm
     +0x14  .Lb31_80173298   case 6 -> k = 1, into case 2's arm
     +0x18  .Lb31_80173290   case 7 -> k = 1, into case 3's arm

   ITS ARM ORDER IS SETTLED BY HAND AND NO TOOL COVERS IT. The three `k = 1'
   stubs are word-identical under masking -- `addiu $s4, $zero, 0x1' plus a
   `j' whose target field ovlverify masks, aligndiff masks, and relcand does
   not read at all -- so exchanging two of them measures 444/0 and ships a
   permuted table. Settled off the listing: the stubs emit at 0x80173290,
   0x80173298 and 0x801732A0 for cases 7, 6 and 5, and the `g' arms at
   0x801732E0, E8, F0 and F8 for cases 3, 2, 1 and `default', so the source
   order is DESCENDING in both groups, which is b27's order too. The `g'
   arms sit after the non-0x2000 compare chain because jump2 CROSS-JOINED
   them with that chain's three arms, so that chain's own order is not
   separately visible and is b27's descending as well. The inner
   `switch (t)' IS covered by measurement: it is a compare chain and each of
   its three arms stores to a different offset. */
void func_b31_801731C8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    Unk8006DE24 *tbl;
    u8 *g;
    u8 *e;
    u8 *m;
    u8 *q;
    u8 *g2;
    s16 k;
    s16 i;
    s32 j;
    s32 x;
    s32 y;
    s16 t;
    UnkNode *n;
    UnkVec *mv;
    UnkSlot *r;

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
                j = g[0];
                e = (u8 *)&tbl[j];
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
                *(s16 *)(p + 0x96) = 0x11;
                *(u8 **)(c + 0x2C) = D_801755CC;
                func_80047784(c, D_801755CC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7],
                              0);
                p[0x9B] += 1;
                *(u16 *)(c + 0x14) |= 0x800;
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
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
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
        p[0x9B] += 1;
        func_800A56E0(0x703);
    case 2:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;
        if (*(s16 *)(p + 0x96) <= 0 || (*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            *(u16 *)(p + 0x98) |= 0x80;
            p[0x9B] += 1;
            *(u16 *)(c + 0x14) |= 0x800;
            *(s16 *)(p + 0x96) = 0xF;
        }
        if (*(s16 *)(p + 0x96) == 8)
        {
            *(u8 **)(c + 0x2C) = D_80175594;
            *(u16 *)(c + 0x14) &= 0xF7FF;
            func_80047784(c, D_80175594[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        if (*(s16 *)(p + 0x96) < 2)
        {
            break;
        }
        for (i = 0; i < 1; i++)
        {
            n = func_8003FC64(0x212);
            if (n != NULL)
            {
                *(s16 *)((u8 *)n + 0x22) = 8;
                n->unk_10 = (u32)func_b31_80171030;
                func_8004491C(n, (u32)D_80045340);
                r = (UnkSlot *)n->unk_0C;
                r->unk_10 = 0x20;
                r->unk_14 |= 0xC;
                mv = n->unk_08;
                *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)b + 0x2) + ((rand() & 0x3F) - 0x20);
                *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)b + 0x6) + ((rand() & 0x3F) - 0x20);
                *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)b + 0xA) - (rand() & 0x1F) - 0x30;
                r = (UnkSlot *)n->unk_0C;
                r->unk_1E = 0x200;
                r->unk_1C = 0x200;
                r->unk_0C[2] = 0x80;
                r->unk_0C[1] = 0x80;
                r->unk_0C[0] = 0x80;
                *(UnkDngB31Name12 *)((u8 *)n + 0x40) = *(UnkDngB31Name12 *)D_801755D4;
                r->unk_08 = (u32)((u8 *)n + 0x40);
                t = rand() & 3;
                if (t != 0)
                {
                    r->unk_12 = t + 0x7DC6;
                    r->unk_14 |= 0x100;
                    switch (t)
                    {
                    case 1:
                        r->unk_0C[0] = 0xE0;
                        r->unk_0C[2] = 0x20;
                        r->unk_0C[1] = 0x20;
                        break;
                    case 2:
                        r->unk_0C[2] = 0xE0;
                        r->unk_0C[0] = 0x20;
                        r->unk_0C[1] = 0x20;
                        break;
                    case 3:
                        r->unk_0C[1] = 0xE0;
                        r->unk_0C[2] = 0x20;
                        r->unk_0C[0] = 0x20;
                        break;
                    }
                }
            }
        }
        break;
    case 3:
        g2 = (u8 *)&D_80083460;
        if (*(u32 *)(g2 + 0xC) == 0)
        {
            *(s16 *)(p + 0x96) = 0;
        }
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0;
            *(u16 *)(c + 0x14) &= 0xF7FF;
        }
        if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            *(s32 *)((u8 *)b + 0x14) = 0;
            *(s32 *)((u8 *)b + 0x10) = 0;
            *(s32 *)((u8 *)b + 0xC) = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            if (*(u8 **)(c + 0x2C) != D_80175554)
            {
                *(u8 **)(c + 0x2C) = D_80175554;
                func_80047784(c, D_80175554[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7],
                              0);
                *(u16 *)(c + 0x14) &= 0xF7FF;
            }
            if (*(u32 *)(g2 + 0xC) == 0)
            {
                *(u16 *)(g2 + 0xA) -= 1;
                *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
                func_800A4ACC(d);
                d[0x73] = 0;
                d[0x72] = 0;
                d[0x6D] -= 1;
                *(u16 *)(d + 0x46) &= 0x7FFF;
                func_800A56E0(0xB4);
            }
        }
        break;
    }
}

/* The 0x800D1C70..0x800D4634 state machine with a fourth state: the switch on
   p[0x9B], the `stop:' label reached from state 0's `else' by `goto', the
   func_800AAA54 bail-out, the divide-by-step-count state and the
   D_80083460+0x10 / handler-install tail. 200 words, 0 differing.

   THE TWIN IS THE LANDED func_b23_80173B4C (csrc/ovl_dng_b23.c, 198 words).
   THE ONLY SHAPE DELTA, and the whole +2 words: state 3 sets `p[0x9A] = 0xE'
   after installing the +0x8C handler, which b23 does not. Renames:
   D_80174ED8 -> D_8017558C, D_80174E98 -> D_80175564, D_80174E88 ->
   D_80175554, func_b23_80171760 -> func_b31_801716F4.

   THE DEVICE, and it is the only thing between this and a first-compile
   landing: the `do { } while (0)' around state 3's PUBLISH -- install the
   handler, set the state. Without it the body is 200 words with p and b
   holding each other's callee-saved register, $s0 <-> $s1, for 40 aligned
   differences. Read straight off `tools/cdkgcc -da': in `.lreg' p is 21 refs
   across 256 insns and b is 17 across 202, so allocno_compare's
   floor_log2(n)*n/len gives b 4*17/202 = 0.3366 against p's 4*21/256 =
   0.3281 and b takes $s0. p needs 22 references; the wrapper's loop depth
   buys them, because flow.c counts a reference once per enclosing loop.
   Calling this MACRO RESIDUE rather than a device: the braces fall on a
   coherent unit of work (hand the actor back to the walk handler), which is
   what a macro boundary looks like, and it is exactly the pair of statements
   a macro would hold.

   | spelling                                          | words | aligned |
   | as written below                                  |  200  |    0    |
   | no wrapper at all                                 |  200  |   40    |
   | wrapper around `p[0x9A] = 0xE' alone              |  200  |    0    |
   | the D_8006CCD8 index hoisted into a local         |  200  |   22    |
   | state 2's tail as a PRE-decrement                 |  201  |   10    |
   | state 1 without the s32 `n', both reads in place  |  200  |    0    |
   | ... that same spelling with no wrapper            |  200  |   40    |

   The narrow wrapper measures the same 0, so one reference is all that is
   short; the pair is kept because it is the macro-shaped boundary. Two of
   b23's facts HELD -- the un-hoisted facing index (22) and the post-decrement
   in state 2's tail (10). b23's THIRD fact is FREE here: it prices the s32
   `n' holding the compound assignment's value in state 1 as load-bearing,
   and on this body writing both tests as plain reloads of p+0x96 is 200
   words, 0 differing. It is not the reason this lands, and the wrapper is
   still needed with or without it.

   `--raw' is 32 differing and that is exactly the relocation count (4 `jal',
   7 `j', 11 `%hi', 10 `%lo'), so no masked word hides a constant address. */
void func_b31_801738B8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *t;
    s32 n;
    s32 goal;
    s32 now;

    switch (p[0x9B])
    {
    case 0:
        func_800AD4D0(d);
        *(s16 *)(p + 0x96) = 4;
        p[0x9B] += 1;
        if (d[0x28] != 0)
        {
            if (*(u16 *)(c + 0x14) & 0x8000)
            {
                *(s16 *)(p + 0x96) = 0;
                p[0x9B] = 3;
            }
        }
        else
        {
            goto stop;
        }
        return;
    case 1:
        n = (*(s16 *)(p + 0x96) -= 1);
        if (n > 0)
        {
            b->unk_0C = D_8006CCD8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 19;
            b->unk_10 = D_8006CCE8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 19;
        }
        else if (n == 0)
        {
            b->unk_0C = D_8006CCD8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 18;
            b->unk_10 = D_8006CCE8[(*(u16 *)(d + 0x6A) >> 9) & 7] << 18;
            *(s16 *)(p + 0x96) = 6;
            p[0x9B] += 1;
        }
        return;
    case 2:
        if (d[0x28] == 0)
        {
        stop:
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800AAA54(p, b, c, D_8017558C);
            return;
        }
        if (*(s16 *)(p + 0x96) != 0)
        {
            goal = c[0x24] << 6;
            now = *(s16 *)((u8 *)b + 0x2) - 0x20;
            goal -= now;
            b->unk_0C = (goal << 16) / *(s16 *)(p + 0x96);
            now = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - now) << 16) / *(s16 *)(p + 0x96);
        }
        if ((*(s16 *)(p + 0x96))-- > 0)
        {
            return;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        p[0x9B] += 1;
        return;
    case 3:
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        if (*(u8 **)(c + 0x2C) == D_80175564)
        {
            t = D_80175554;
            *(u8 **)(c + 0x2C) = t;
            func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        g = (u8 *)&D_80083460;
        if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
        {
            *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
        }
        do
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
            p[0x9A] = 0xE;
        } while (0);
        return;
    }
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AD058's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b31_80173BD8(void)
{
    func_800AD058();
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB538's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b31_80173BF8(void)
{
    func_800AB538();
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB778's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b31_80173C18(void)
{
    func_800AB778();
}

/* 14 words, 0 differing. */
void func_b31_80173C38(u8 *p)
{
    if (func_800ABDBC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}

/* The banked room script's three-state tail, switching on the state index at
   p + 0x9B: the relinked twin of the resident overlay's func_800DA014
   (csrc/ovl_dungeon_800D50FC.c), which is this body statement for statement
   with four local changes -- two separate bank-local facing tables
   (D_801755A4 in state 0, D_801755AC in state 1's re-dress) where the
   resident uses D_800E262C for both, func_80047784 for func_8003DB94,
   func_b31_8017430C/func_b31_801716F4 for func_800DA660/func_800D8C64, and
   NEITHER of the twin's two `*(s32 *)(d + 0x1C) &= ~0x200' clears: state 1's
   0x8000 arm and state 2 install the handler and nothing else.
   228 words, 0 differing.

   STATE 1 OPENS WITH A func_80042900 GATE THE RESIDENT TWIN DOES NOT HAVE,
   and its false arm is the re-dress block the long refusal chain also falls
   into -- so the whole chain is the body of
   `if ((s16)func_80042900((s8 *)d, 1) != 0)' and the re-dress follows it.

   THE `p[0x9B] += 1;' TAIL IS WRITTEN OUT PER ARM, NOT `goto'-ed, and
   jump2's cross-jumping puts the single copy back: as `goto bump' it is
   226 words / 29 aligned differences, because with one bump block the two
   `sh' stores either side of it come out in the same registers and
   cross-jumping merges them too, costing state 0's `sh $v0, 0xA($v1)' and
   the load-delay `nop' the target has. Written per arm the two `sh's differ
   ($v1 address/$v0 value in state 0, $v0 address/$v1 value in state 1), the
   merge stops at the bump, and the word count is the target's.

   DEVICE: state 0's bump is wrapped in a `do { } while (0)'. Without it the
   body is 228 words / 18 aligned differences and every one of them is `p'
   and `b' holding each other's callee-saved register -- the target has
   p = $s2, b = $s3 and the plain body gives b = $s2, p = $s3. flow.c counts
   a reference once per enclosing loop depth, so the zero-trip loop makes
   state 0's two `p' references count twice, and that is enough to lift `p'
   past `b' in allocno_compare without lifting it past `c' and `d'. The
   cancelled pointer pair `p++; p--;' after the declarations overshoots --
   it also gives `p' a second set, which turns off update_equiv_regs'
   live-length doubling, and `p' comes out in $s0 ahead of `d': 49 aligned
   differences. Measured and equal at 0 differing, so the exact spelling of
   the wrapped statement is not the lever: `++p[0x9B];' inside the
   do-while, and widening it to wrap the `*(u16 *)(h + 0xA) -= 1;' as well.
   Measured and rejected: the do-while around state 1's bump instead is
   226 words / 11 differences and around both bumps 226 / 37;
   `p[0x9B] = p[0x9B] + 1;' long-hand in state 0 and declaring `b' as
   `void *' are both 18, i.e. no change at all.

   `&D_80083460' is FOUR separate pointer locals, one per arm, as in both
   resident twins; sharing state 0's with state 1's re-dress is 226 words /
   30 differences. */
void func_b31_80173C70(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *h;
    u8 *k;
    u8 *m;
    u8 *e;
    s32 v;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_801755A4;
        func_80047784(c, D_801755A4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        h = (u8 *)&D_80083460;
        *(u16 *)(h + 0xA) -= 1;
        do
        {
            p[0x9B] += 1;
        } while (0);
        return;
    case 1:
        if ((s16)func_80042900((s8 *)d, 1) != 0)
        {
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
                func_b31_8017430C(p, (u8 *)b, c, d);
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
        }
        *(u8 **)(c + 0x2C) = D_801755AC;
        func_80047784(c, D_801755AC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
            return;
        }
        k = (u8 *)&D_80083460;
        *(u16 *)(k + 0xA) += 1;
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        m = (u8 *)&D_80083460;
        *(u16 *)(m + 0xA) -= 1;
        *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        return;
    }
}

/* The banked room script's three-state tail of the handler installed at
   p + 0x8C, switching on the state index at p + 0x9B: state 0 re-dresses the
   renderable from the D_801755A4 facing table, state 1 is the long refusal
   chain, state 2 hands the actor back to func_b31_801716F4. The resident
   overlay's func_800DA398 (csrc/ovl_dungeon_800D50FC.c) is the same machine
   over the same record and its comment covers the shape; the landed
   func_b05_80173BEC is the nearer twin, since like this copy it opens state 1
   with the same d[0x25] test that closes it, so the dress/bump tail is
   written out twice. Representative of a 10-member family.

   THIS COPY CARRIES NO FLAG UPDATES. The resident twin's
   `*(s32 *)(d + 0x1C) |= 0x40000` at both state-1 dress sites and its
   `&= ~0x208` in state 2 are absent here: writing them in, which is exactly
   func_b05_80173BEC's body, is 207 words with 142 differing.

   THE `p[0x9B] += 1;` BUMP MUST BE WRITTEN OUT IN ALL THREE REACHING ARMS,
   NOT REACHED BY A SHARED `goto` LABEL, and that is the only thing that makes
   this function land. jump2 cross-jumps the three copies back into the one
   the target has, so they cost no code -- but flow counts them first, and
   they are worth four references on `p`. One shared label is 195 words with
   15 differing, EVERY ONE OF THEM A REGISTER: `p` takes $s3 and `b` takes
   $s2, the other way round from the target. Two copies -- the opening arm
   reaching the tail's label -- is the same 195 words and the same 15.

   The cause is read off the compiler, not guessed. global.c's
   allocno_compare ranks on floor_log2 (n_refs) * n_refs / live_length, and
   from `.flow` one bump copy gives `p` 9 references over 173 insns against
   `b`'s 5 over 47:

       p = 3 *  9 / 173 = 0.156     loses to
       b = 2 *  5 /  47 = 0.213

   so `p` is allocated second. Three copies put `p` at 13 references over 177
   insns -- 3 * 13 / 177 = 0.220 -- and it wins. The threshold either side was
   solved before compiling: 12 references scores 3 * 12 / 177 = 0.203 and
   still loses, which is why two copies cannot work and three must.
   (docs/matching-levers.md, "HOW MANY REFERENCES YOU NEED IS AN ARITHMETIC
   PROBLEM, NOT A SWEEP".)

   `&D_80083460` IS FOUR SEPARATE POINTER LOCALS, one per arm. Sharing one
   across the arms is 191 words with 146 differing -- the gate load sinks and
   the arms merge.

   The facing tables are NAMED DIRECTLY at all three dress sites. One shared
   `u8 *` local for the three is 195 words with 6 differing, the `%hi`/`%lo`
   pair splitting across registers at each site; three separate locals, one
   per site, also measure 0 and the bare symbols are kept because they need no
   extra declaration.

   Other spellings measured and rejected: `d[0x6D]` read as `u8` rather than
   `*(s8 *)(d + 0x6D)` is 1 differing, an `lbu` for the target's `lb`;
   `*(s32 *)(d + 0x64)` for the `lh` of d + 0x64 is 1 differing; dropping the
   `(s16)` cast on the first func_800A2C34 result is 194 words with 103
   differing. Measured and equal at 195 words / 0 differing, so none of these
   is the reason it lands: re-reading d + 0x1C at both flag tests instead of
   through the `v` local, writing state 2 as a positive `if` arm instead of an
   early return, nesting the d + 0x64 test instead of `&&`, and the three
   separate table locals above.

   195 words, 0 differing. */
void func_b31_80174000(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
        *(u8 **)(c + 0x2C) = D_801755A4;
        func_80047784(c, D_801755A4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        p[0x9B] += 1;
        return;
    case 1:
        if (d[0x25] != 0)
        {
            *(u8 **)(c + 0x2C) = D_801755AC;
            func_80047784(c, D_801755AC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            j = (u8 *)&D_80083460;
            *(u16 *)(j + 0xA) += 1;
            p[0x9B] += 1;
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
            func_b31_8017430C(p, (u8 *)b, c, d);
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
        *(u8 **)(c + 0x2C) = D_801755AC;
        func_80047784(c, D_801755AC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(g + 0xA) += 1;
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        k = (u8 *)&D_80083460;
        *(u16 *)(k + 0xA) -= 1;
        *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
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
   call emits the bare `jal` either way); hoisting D_b31_8017554C into a local as
   ovl_dungeon_800B348C.c does; splitting the `&&` into nested `if`s; reading
   the +0x1C flag word as `u32` instead of `s32`. */
void func_b31_8017430C(u8 *p, u8 *b, u8 *c, u8 *d)
{
    if (func_800AC82C() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        }
    }
    else if (*(u8 **)(c + 0x2C) == D_801755A4 && (*(s32 *)(d + 0x1C) & 0x208) == 0)
    {
        *(u8 **)(c + 0x2C) = D_b31_8017554C;
        func_80047784(c, D_b31_8017554C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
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
void func_b31_801743D4(u8 *p, void *b, void *c, void *d)
{
    if (func_800AC010() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        }
    }
}

/* 14 words, 0 differing. */
void func_b31_80174438(u8 *p)
{
    if (func_800AC480(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}

/* 14 words, 0 differing. */
void func_b31_80174470(u8 *p)
{
    if (func_800AC5C8(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}

/* 14 words, 0 differing. */
void func_b31_801744A8(u8 *p)
{
    if (func_800ACE34(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}

/* The octant classifier: compare the party record D_80083780's +0x2 and
   +0x6 halfwords against p's and return a direction code -- 9 when both
   match, 5/3/4 when p's +0x2 is the greater, 7/1/0 when it is the smaller,
   6/2/0 when the two are equal. 53 words, 0 differing, two compiles.

   NO TWIN ANYWHERE. dngtwin's only hit is the clone below; xsibs finds
   nothing at ratio 0.60 either, and the callee-set grep cannot run because
   the body has NO callees and exactly one symbol. Written from the listing.

   THE 1 AND THE 2 ARE NOT IN THE SOURCE. jump.c collapses the branch
   around a constant store, so `return 1;' followed by `return 0;' becomes
   the `slt' itself and `return 2;' followed by `return 0;' becomes that
   `slt' plus `sll $v0, $v0, 1'. The plain `return N;' chain below is what
   produces them; nothing needs to be written as a flag.

   THE ONE FACT: D_80083780 NEEDS TWO POINTER LOCALS, one for the equality
   gate and one for the ordering chain.

   | spelling                                            | words | aligned |
   | as written below, `q' and `q2'                      |   53  |    0    |
   | one local reused for both blocks                     |   53  |    7    |
   | the symbol written inline in the ordering chain      |   55  |   15    |

   Every row of the 7 is a $a1/$a2 exchange: the target holds the pointer in
   $a2 and the compared halfword in $a1, and reusing one local gives the
   pointer $a1 because it is then the same pseudo the equality gate used.
   The inline row is 2 words longer because `extern u8 D_80083780[]' folds
   the +0x2 offset into the `lh's `%lo' where the listing splits it into
   `addiu' plus a `lh' at 0x2.

   CLONE FAMILY, 2 MEMBERS: func_b31f_8016A928 (csrc/ovl_dng_b31f.c) is the
   other. A normalised diff of the two listings puts the ONLY difference in
   the branch and jump LABEL addresses; the symbol set of both bodies is
   exactly {D_80083780}, a resident symbol below the overlay slot, so
   nothing relinked and there is no per-copy table to get wrong. */
s32 func_b31_801744E0(u8 *p)
{
    u8 *q;
    u8 *q2;

    q = D_80083780;
    if (*(s16 *)(q + 0x2) == *(s16 *)(p + 0x2) && *(s16 *)(q + 0x6) == *(s16 *)(p + 0x6))
    {
        return 9;
    }
    q2 = D_80083780;
    if (*(s16 *)(q2 + 0x2) < *(s16 *)(p + 0x2))
    {
        if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
        {
            return 5;
        }
        if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
        {
            return 3;
        }
        return 4;
    }
    if (*(s16 *)(p + 0x2) < *(s16 *)(q2 + 0x2))
    {
        if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
        {
            return 7;
        }
        if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
        {
            return 1;
        }
        return 0;
    }
    if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
    {
        return 6;
    }
    if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
    {
        return 2;
    }
    return 0;
}

s32 func_b31_801745B4(u8 *p, u8 *q)
{
    Unk80073414 *tb;
    Unk80073414 *e;
    s32 base;
    s32 ok;
    s32 r;
    s32 r2;
    s32 i;
    s32 v;

    ok = 0;
    i = 0xF;
    base = *(u16 *)(D_80073414[p[1]].unk_0C + p[0] * 20) & 0x3000;
    tb = D_80073414;
again:
    r = func_800A6DA4(1, 0x13);
    e = (Unk80073414 *)((u8 *)0 + (u8)r * 20 + (s32)tb);
    if (e->unk_02 == 1 || (u8)r == 0x12 || (u8)r == 0xE)
    {
        goto next;
    }
    r2 = func_800A6DA4(1, (u16)(e->unk_02 - 1));
    if ((*(u16 *)(e->unk_0C + (u8)r2 * 20) & 0x10) != 0)
    {
        goto next;
    }
    if (i >= 0xC)
    {
        if (base == (*(u16 *)(tb[p[1]].unk_0C + p[0] * 20) & 0x3000))
        {
            ok = 1;
        }
        v = ok;
    }
    else
    {
        if ((*(u16 *)(tb[p[1]].unk_0C + p[0] * 20) & 0x3000) <= base)
        {
            ok = 1;
        }
        v = ok;
    }
    /* DEVICE: `| (base & 0x4000)' is a REFERENCE BUMP on `base' that is NOT a
       loop, and it costs nothing. `base' is masked to 0x3000 at its only
       assignment, so combine's simplify_and_const_int reduces
       `(and base 0x4000)' to 0 (nonzero_bits(base) & 0x4000 == 0, and `base'
       is set once so combine.c's set_nonzero_bits_and_sign_copies records
       that globally), then `(ior v 0)' to `v' -- both insns are deleted and
       the body is still 143 words. The test is therefore exactly `v == 0'.
       What it buys: flow.c:2122 counts the reference before combine runs, so
       `base' has 4 references instead of 3, and global.c's
       floor_log2(n)*n/live_length puts it at 2*4/71 = 0.1127, above `tb''s
       2*4/144 = 0.0556 and just below `ok''s 2*5/88 = 0.1136, which is the
       target's order r, i, ok, base, tb. Measured: 143 words / 0 aligned
       differences. The earlier route to the same 4 references was a
       `do { } while (0)' around the head, which also reaches the right
       registers but costs 4 rows -- sched.c's loop-note arm sets
       `reg_pending_sets_all' on the insn after the note, pinning the
       `lui/addiu %hi/%lo(D_80073414)' pair to the start of the loop body so
       it can no longer be interleaved with the prologue saves. A SECOND mask
       as a statement (`base &= 0x3000;') is also free in words but adds TWO
       references (a set and a use) and lands base in $s3: 143 / 16.
       Warns under -Wall? No. */
    if ((v | (base & 0x4000)) == 0)
    {
        goto next;
    }
    do
    {
        p[1] = r;
        p[0] = r2;
        p[2] = 0;
        p[3] = 0;
        if ((u8)r == 4)
        {
            p[3] = 0x80;
            if ((u8)r2 == 0x11)
            {
                p[2] = 1;
            }
            else
            {
                p[2] = (q[0x25] + 0xF) / 16;
            }
        }
    } while (0);
    return 1;
next:
    if (--i >= 0)
    {
        goto again;
    }
    return 0;
}

/* The three-state hop machine for this bank's grid-walking actor, and the
   relinked twin of func_b31f_8016E528 (csrc/ovl_dng_b31f.c, dngtwin 0.945)
   with its state-3 fade preamble REMOVED -- that block is exactly the 17-word
   difference dngtwin reports, so nothing else had to be found.  State 1
   interpolates b's three components onto the cell centre in a countdown
   derived from the Chebyshev-ish distance between b's +0xE/+0x12 target and
   the actor's own p+0x50/+0x51 cell; state 2 falls under gravity until
   func_800BCB04's ground height; state 0 integrates x and y with their drags,
   steps the cell along the D_801755E0 octant table when b has crossed into
   the next 64-unit cell, and on touching the ground arms state 1 through
   func_800A7234 or state 2 with a 0xFFF80000 vertical kick.

   OFFSET RELINK from the twin: state p+0x1C (was +0x12), init flag p+0x1E
   (+0x14), countdown p+0x26 (+0x1A), cell bytes p+0x50/+0x51 (+0x48/+0x49),
   payload p+0x2C..+0x2F (+0x44..+0x47), table index p+0x24 (+0x18),
   velocities p+0x54/+0x58/+0x5C (+0x4C/+0x50/+0x54), drags p+0x60/+0x64/+0x68
   (+0x58/+0x5C/+0x60), table D_801755E0 (D_b31f_80174708).

   OWNS A JUMP TABLE: jtbl_b31_80170870, 6 words = 5 entries + one pad word,
   at 0x80170870, which is 0 mod 8 so `.align 3' places it.  minval 0 -- the
   dispatch is a bare `sltiu $v1, 0x5' with no subtraction, so the cases are
   0..4.  The range-check target .Lb31_801748B4 IS the fifth table entry, so
   `default:' is real and `case 4:' shares it, exactly as in the twin.  Entry
   addresses ascend with the case values, so the arms are written 0,1,2,3,4.

   FOUR OF THE TWIN'S FACTS RE-MEASURED HERE, all three of its shape facts
   holding and its 0x20/0xFFE0 state-0 mask INVERTED:
   -- the three state loops are `label:' + `goto', not `while' + `break'
   -- the two distances are `x = x >= 0 ? x : -x;' (abssi2 is one rtl insn, so
      the second difference's two loads sched1-hoist above the first `bgez',
      which this listing shows at 80174840/80174848)
   -- the countdown gate reads the `s16 n' latch, and `n' is the FIRST
      division's divisor while the other two reload +0x26
   -- each ground-height tail gets its OWN local (`h', `h2')
   -- BUT the state-0 ground call uses the SAME `(x << 6) & 0xFFC0' mask and
      the same `*(u16 *)(b + 0xA) - 0x20' third argument as the state-2 tail,
      where the twin's state-0 site has `((x << 6) + 0x20) & 0xFFE0' and
      passes `h2'.  Written the twin's way -- the 0xFFE0 mask at both sites
      and `h2' as the third argument -- it is 360 words / 18 aligned rows.

   362 words, 0 differing. */
void func_b31_801747F0(u8 *p, UnkVec *b, u8 *c)
{
    u8 t[4];
    s32 x;
    s32 y;
    s32 v;
    s32 u;
    s32 w;
    s16 n;
    s32 h;
    s32 h2;

again1:
    if (*(s16 *)(p + 0x1C) == 1)
    {
        if (*(s16 *)(p + 0x1E) == 0)
        {
            *(s16 *)(p + 0x1E) = *(u16 *)(p + 0x1E) + 1;
            x = *(s16 *)((u8 *)b + 0xE) - *(s8 *)(p + 0x50);
            x = x >= 0 ? x : -x;
            y = *(s16 *)((u8 *)b + 0x12) - *(s8 *)(p + 0x51);
            y = y >= 0 ? y : -y;
            switch (x + y)
            {
            case 0:
                v = 4;
                break;
            case 1:
                v = 8;
                break;
            case 2:
                v = 0xC;
                break;
            case 3:
                v = 0xE;
                break;
            case 4:
            default:
                v = 0x10;
                break;
            }
            *(s16 *)(p + 0x26) = v;
        }
        n = *(u16 *)(p + 0x26) - 1;
        *(s16 *)(p + 0x26) = n;
        if (n != 0)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) +
                                      ((*(s16 *)((u8 *)b + 0xE) << 6) - (u = *(s16 *)((u8 *)b + 0x2) - 0x20)) / n;
            *(s16 *)((u8 *)b + 0x6) =
                *(u16 *)((u8 *)b + 0x6) +
                ((*(s16 *)((u8 *)b + 0x12) << 6) - (w = *(s16 *)((u8 *)b + 0x6) - 0x20)) / *(s16 *)(p + 0x26);
            *(s16 *)((u8 *)b + 0xA) =
                *(u16 *)((u8 *)b + 0xA) + (*(s16 *)((u8 *)b + 0x16) - *(s16 *)((u8 *)b + 0xA)) / *(s16 *)(p + 0x26);
        }
        if (*(s16 *)(p + 0x26) <= 0)
        {
            t[0] = p[0x2C];
            t[1] = p[0x2D];
            t[2] = p[0x2E];
            t[3] = p[0x2F];
            func_800A7A7C(*(s16 *)((u8 *)b + 0xE), *(s16 *)((u8 *)b + 0x12), *(s16 *)((u8 *)b + 0x16), *(s32 *)(c + 0x8), t);
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again1;
        }
    }
again2:
    if (*(s16 *)(p + 0x1C) == 2)
    {
        b->unk_08 += *(s32 *)(p + 0x5C);
        *(s32 *)(p + 0x5C) += *(s32 *)(p + 0x68);
        *(s16 *)(c + 0x1C) = *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) - 0xC8;
        h = *(s16 *)((u8 *)b + 0xA);
        if ((s16)func_800BCB04(((*(s8 *)(p + 0x50) << 6) & 0xFFC0), ((*(s8 *)(p + 0x51) << 6) & 0xFFC0),
                               *(u16 *)((u8 *)b + 0xA) - 0x20) -
                7 <
            h)
        {
            *(s16 *)((u8 *)b + 0xA) = func_800BCB04(((*(s8 *)(p + 0x50) << 6) & 0xFFC0), ((*(s8 *)(p + 0x51) << 6) & 0xFFC0),
                                                    *(u16 *)((u8 *)b + 0xA) - 0x20);
            *(s16 *)((u8 *)b + 0x8) = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again2;
        }
    }
again3:
    if (*(s16 *)(p + 0x1C) == 0)
    {
        b->unk_00 += *(s32 *)(p + 0x54);
        *(s32 *)(p + 0x54) += *(s32 *)(p + 0x60);
        b->unk_04 += *(s32 *)(p + 0x58);
        *(s32 *)(p + 0x58) += *(s32 *)(p + 0x64);
        if (*(s8 *)(p + 0x50) + D_801755E0[*(s16 *)(p + 0x24)][0] == *(s16 *)((u8 *)b + 0x2) / 64 &&
            *(s8 *)(p + 0x51) + D_801755E0[*(s16 *)(p + 0x24)][1] == *(s16 *)((u8 *)b + 0x6) / 64)
        {
            if (func_800A45D8(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA)) != 0 ||
                (s16)func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA)) >= 0x200)
            {
                b->unk_00 -= *(s32 *)(p + 0x54);
                *(s32 *)(p + 0x54) = 0;
                *(s32 *)(p + 0x60) = 0;
                b->unk_04 -= *(s32 *)(p + 0x58);
                *(s32 *)(p + 0x58) = 0;
                *(s32 *)(p + 0x64) = 0;
            }
            else
            {
                p[0x50] += (u8)D_801755E0[*(s16 *)(p + 0x24)][0];
                p[0x51] += (u8)D_801755E0[*(s16 *)(p + 0x24)][1];
            }
            *(s16 *)(c + 0x6) = 0;
        }
        b->unk_08 += *(s32 *)(p + 0x5C);
        *(s32 *)(p + 0x5C) += *(s32 *)(p + 0x68);
        h2 = *(s16 *)((u8 *)b + 0xA);
        if ((s16)func_800BCB04(((*(s8 *)(p + 0x50) << 6) & 0xFFC0), ((*(s8 *)(p + 0x51) << 6) & 0xFFC0),
                               *(u16 *)((u8 *)b + 0xA) - 0x20) -
                0x10 <
            h2)
        {
            *(s16 *)((u8 *)b + 0xA) = func_800BCB04(((*(s8 *)(p + 0x50) << 6) & 0xFFC0), ((*(s8 *)(p + 0x51) << 6) & 0xFFC0),
                                                    *(u16 *)((u8 *)b + 0xA) - 0x20);
            *(s16 *)((u8 *)b + 0x8) = 0;
            *(s32 *)(p + 0x64) = 0;
            *(s32 *)(p + 0x58) = 0;
            *(s32 *)(p + 0x60) = 0;
            *(s32 *)(p + 0x54) = 0;
            *(s16 *)(p + 0x1C) = *(u16 *)(p + 0x1C) + 1;
            if ((s16)func_800A7234(*(s8 *)(p + 0x50), *(s8 *)(p + 0x51), *(u16 *)((u8 *)b + 0xA) - 0x20, (s16 *)((u8 *)b + 0xE),
                                   (s16 *)((u8 *)b + 0x12), (s16 *)((u8 *)b + 0x16)) == 0)
            {
                *(s16 *)(p + 0x1C) = 2;
                *(s32 *)(p + 0x5C) = 0xFFF80000;
            }
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again3;
        }
    }
}

/* The 0x12 helper node that drives this bank's grid-walker: a kind-0x12 node
   with func_b31_801747F0 (above) as its +0x10 driver, the caller's own record
   parked at the payload's +0x34, the four-byte item quad lifted off q+0x48 and
   handed with q to func_b31_801745B4, the mover copied out of `src' with +0xA
   pulled 0x20 back, the +0x54/+0x58 pair seeded from the D_801755E0 octant
   table scaled by 1 << 18, -0x80000 at +0x5C and 0x14900 at +0x68, the octant
   itself at +0x24, 0x1000 scale halves, the slot's +0x6 at six times the
   table's second column, 0x4D in the caller's +0xA2, src's +0x2/+0x6 divided
   by 64 into +0x50/+0x51, the grey triple at 0x80, and finally the slot's
   +0x8 from the resident D_80073414 descriptor indexed by the quad.

   The twin is func_b31f_8016EB14 (csrc/ovl_dng_b31f.c, dngtwin 0.768).  Two
   of its three facts hold, ONE IS FREE HERE, and the whole residual fight was
   the D_80073414 tail, which the twin does not have at all.  Everything in
   this table was measured on THIS body:
   | spelling                                               | words | aligned |
   | as written below                                       |  147  |    0    |
   | the four +0x54..+0x68 stores in the EMITTED order      |  147  |   15    |
   | the q+0x48 quad copied as a plain `u32'                |  143  |   11    |
   | the octant table as a flat `s16 []' with `[i * 2 + 1]' |  147  |   24    |
   | no `t'/`tb' base-pointer locals in the tail            |  148  |   15    |
   | one tail with an `i' index local, not one per arm      |  148  |    5    |
   | `w = (u8 *)n + 0x20' after func_8004491C               |  147  |    0    |

   1. The four velocity/drag stores are written in ASCENDING OFFSET order;
      the listing emits them 0x54, 0x5C, 0x68, 0x58 and sched1 is what
      reorders them.  Transcribing the emitted order is 15 rows.
   2. THE q+0x48 QUAD COPY MUST GO THROUGH AN ALIGNMENT-1 STRUCT
      (`UnkDngB31Name4 { u8 b[0x4]; }'), which is what makes cc1psx emit the
      lwl/lwr + swl/swr pair at 80174E0C; a `u32' copy is an aligned lw/sw,
      four words shorter.  Same lever as func_b32_80174D48's +0x48 copy
      (csrc/ovl_dng_b32.c), repriced here.
   3. D_801755E0 is `s16 [][2]', indexed `[i][0]'/`[i][1]'; flat with
      `[i * 2 + 1]' the +1 folds into the base where the target keeps it in
      the MEM displacement (`lh $v1, 0x2($v0)').
   4. THE RESIDENT-DESCRIPTOR TAIL IS func_8004A658's, VERBATIM
      (csrc/unk_1C540.c): the two symbols go into `t' and `tb' FIRST so each
      is materialised before the index that uses it -- named directly in the
      expression, `&D_80073414[i]' folds to index + a TREE_CONSTANT ADDR_EXPR
      and fold puts the address second, so the two `lui/addiu' pairs come out
      AFTER the shifts instead of at 80174F40/80174F44 (148 / 15).  And the
      whole `t[*(s16 *)(e->unk_0C + ... + 2)]' expression is written ONCE PER
      ARM, with jump2 cross-joining the shared `addu'/`sll 2' tail into the
      80174F94 merge block; hoisted into one tail behind an `i' index local it
      is one word short and 5 rows, the missing word being the `lw 0xC($a0)'
      that then leaves the merge.
      The gate is `e->unk_00 == 0' with the *20 stride as its THEN arm, which
      is how csrc/unk_154BC.c:785 writes the same lookup; the strides are
      `(j * 4 + j) * 4' and `(j * 2 + j) * 4'.

   MEASURED AND FREE, so it is NOT the reason this lands, and it INVERTS the
   twin's second fact: `w = (u8 *)n + 0x20' written AFTER func_8004491C is
   also 147 / 0 here.  The twin needed it before the call to keep a
   callee-saved register; this body has five saves either way.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   147 words, 0 differing. */
void func_b31_80174D98(u8 *p, UnkVec *src, u8 *c, u8 *q)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    Unk80073414 *e;
    Unk80073414 *tb;
    u32 *t;
    u8 *w;

    n = func_8003FC64(0x12);
    if (n != NULL)
    {
        w = (u8 *)n + 0x20;
        n->unk_10 = (u32)func_b31_801747F0;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_14 &= 0xFFF3;
        *(u8 **)(w + 0x34) = p;
        *(UnkDngB31Name4 *)(w + 0x2C) = *(UnkDngB31Name4 *)(q + 0x48);
        func_b31_801745B4(w + 0x2C, q);
        q[0x48] = 0;
        q[0x49] = 0;
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x20;
        *(s32 *)(w + 0x54) = D_801755E0[(*(u16 *)(q + 0x2A) >> 9) & 7][0] << 18;
        *(s32 *)(w + 0x58) = D_801755E0[(*(u16 *)(q + 0x2A) >> 9) & 7][1] << 18;
        *(s32 *)(w + 0x5C) = -0x80000;
        *(s32 *)(w + 0x68) = 0x14900;
        *(s16 *)(w + 0x24) = (*(u16 *)(q + 0x2A) >> 9) & 7;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        *(s16 *)((u8 *)r + 0x6) = D_801755E0[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
        *(s16 *)(p + 0xA2) = 0x4D;
        *(s8 *)(w + 0x50) = *(s16 *)((u8 *)src + 0x2) / 64;
        *(s8 *)(w + 0x51) = *(s16 *)((u8 *)src + 0x6) / 64;
        ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
        t = D_8007361C;
        tb = D_80073414;
        e = &tb[w[0x2D]];
        if (e->unk_00 == 0)
        {
            r->unk_08 = t[*(s16 *)(e->unk_0C + (w[0x2C] * 4 + w[0x2C]) * 4 + 2)];
        }
        else
        {
            r->unk_08 = t[*(s16 *)(e->unk_0C + (w[0x2C] * 2 + w[0x2C]) * 4 + 2)];
        }
    }
}

/* The view publish: copy d+0x6C/+0x6E into this bank's view record at
   D_80175660, run func_80099EA4 over it, and if the record's +0x6D byte
   came back non-zero drop the actor into state 0x17 -- handler, sub-state
   and +0x96 counter all cleared, c dressed from the bank-local D_801755B4,
   d+0x6D decremented and D_80083460+0xA bumped. 69 words, 0 differing,
   FIRST COMPILE.

   LEADS NAMES THE WRONG TWIN AND THAT IS WORTH RECORDING. The three
   0.715 candidates (func_b29_8017294C, func_b29_8017283C,
   func_b29_8017272C, csrc/ovl_dng_b29.c, 68 words each) are a DIFFERENT
   routine: b29's state-0x17 body is a D_80083462 / func_800A2B5C /
   func_800C7930 gate chain with none of the D_80175660 view publish, and
   this body has none of those gates. Only the common tail -- the 0x9A/0x8C/
   0x9B stores, the dress and the d+0x6D decrement -- is shared, which is
   exactly the BLEND the dngtwin docstring warns a whole-body ratio cannot
   see. Written from the listing; b29 was read only for the tail's facts.

   Facts measured here, both spellings priced:

   | spelling                                            | words | aligned |
   | as written below                                    |   69  |    0    |
   | `*(s32 *)(p + 0x8C) = 0' after BOTH byte stores     |   69  |    2    |
   | one pointer local for the record and D_80083460     |   67  |   11    |
   | D_801755B4 through a pointer local at both sites    |   69  |    0    |

   b29's STATEMENT-ORDER FACT HOLDS AND REPRODUCES ITS FIGURE TO THE DIGIT:
   the 0x8C word store must sit BETWEEN the p+0x9A and p+0x9B byte stores,
   and moved after both it is the same 2 transposed words b29 and
   func_b42_801756E0 both record. b29's "measured and free" note on the
   facing table's pointer local reproduces too -- free here, so the symbol
   is written inline at both sites. The TWO pointer locals run the other
   way: `t' for the view record and `g' for D_80083460 collapsed into one is
   2 words short and 11 rows, because the record is live across
   func_80099EA4 and the D_80083460 base across two calls after it. */
void func_b31_80174FE4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;
    u8 *g;

    t = D_80175660;
    *(u16 *)(t + 0x6C) = *(u16 *)(d + 0x6C);
    *(u16 *)(t + 0x6E) = *(u16 *)(d + 0x6E);
    func_80099EA4(t);
    if (*(s8 *)(t + 0x6D) == 0)
    {
        return;
    }
    d[0x71] &= 0x7F;
    g = (u8 *)&D_80083460;
    if ((*(u16 *)(g + 0x2) & 0x2000) != 0)
    {
        return;
    }
    p[0x9A] = 0x17;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9B] = 0;
    *(s16 *)(p + 0x96) = 0;
    *(u8 **)(c + 0x2C) = D_801755B4;
    func_80047784(c, D_801755B4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    func_800A4ACC(d);
    d[0x6D] -= 1;
    *(u16 *)(g + 0xA) += 1;
}

/* The SIX-state +0x9B machine for the bank's scripted hand-over: state 0
   aims d+0x2A from func_b31_801744E0 every frame and waits up to 0x78 frames
   for d+0x14's 0x800000, bailing to state 5 on the timeout and otherwise
   dressing c from D_801755BC and ringing 0x51E; state 1 waits for c+0x14's
   0x6000 and dresses from D_801755CC; state 2 is a 0xF-frame pause that drops
   c+0x14's 0x800; state 3 rocks c's two scale halves by 0x258 on a 3/7/0xB/
   0xF/0x11 frame schedule and at frame 0x14 restores 0x1000, dresses from
   D_801755C4, rings 0x509 and spawns the helper node through
   func_b31_80174D98; state 4 is a 9-frame pause; state 5 decrements
   D_80083460+0xA, dresses from D_8017555C, and arms func_b31_801716F4 as the
   +0x8C continuation.

   OWNS A JUMP TABLE: jtbl_b31_80170888, 6 words = 6 entries and NO pad, at
   0x80170888, which is 0 mod 8 so `.align 3' places it.  minval 0 -- the
   dispatch is a bare `sltiu $v1, 0x6' on the `lbu' with no subtraction, so
   the cases are 0..5.  The range check branches to the EPILOGUE
   (.Lb31_801754BC), not to any table entry, so there is NO `default:'.  All
   six entries are distinct and ascend with the case value, so the arms are
   written 0,1,2,3,4,5; no arm falls through.

   STATE 3's FIVE RANGE ARMS ARE A PLAIN `else if' CHAIN AND THE SHARING IS
   jump2's, NOT THE SOURCE'S.  Arms 1 and 3 of the chain (`< 3' and `< 0xB')
   are identical and the listing shows ONE block for them (.Lb31_80175318),
   reached by a branch from the first test and a branch from the third, with
   `addiu $a0, $zero, 0x51F' duplicated into both delay slots; arms 2, 4 and 5
   share only their two `sh's (.Lb31_80175374).  Written out in full, five
   times, cross-joining gets all of that for free.

   THE INCREMENT IDIOM IS func_b31_80172F94's above, repriced here:
   `*(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;' then a plain reload in the
   gate, which cse turns into the `sll 16'/`sra 16' pair on the stored value.
   In state 3 the ONE `sra $v1, $v0, 16' at 801752E0 serves all five range
   tests -- they are one cse extended basic block because each `else if' is
   entered by fall-through -- and the +0x14 gate at .Lb31_8017537C reloads
   with `lh' because func_800A56E0 killed the entry.

   THE ONE SPELLING FACT, and it is worth the body's last word: state 0's aim
   is `(s16)func_b31_801744E0(b) * 0x200', a MULTIPLY, not `<< 9'.  Both are
   the same arithmetic, but with `<< 9' combine folds the cast's
   sign-extension into the store -- only bits 0..15 reach the `sh' -- and
   emits a single `sll $v0, $v0, 9': 248 words, 3 aligned differences.  As a
   multiply the sign-extension survives and combine merges it with the shift
   into the target's `sll 16' + `sra 7' pair.  `((s16)... << 16) >> 7' also
   measures 249 / 0 and is the same two insns written out by hand; the
   multiply is the form kept.  The cast itself is NOT optional in either
   form: func_b31_801744E0 above returns `s32', and its nonmatchings listing
   is gone (it is landed), so an s16-returning `__asm__' alias would have
   been the alternative -- it measures 248 / 3, i.e. it does NOT help, so NO
   PROTOTYPE WAS CHANGED for this body.
   249 words, 0 differing. */
void func_b31_801750F8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;

    switch (p[0x9B])
    {
    case 0:
        *(s16 *)(d + 0x2A) = (s16)func_b31_801744E0((u8 *)b) * 0x200;
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) >= 0x78)
        {
            p[0x9B] = 5;
            *(s16 *)(p + 0x96) = 0;
            return;
        }
        if ((*(u32 *)(d + 0x14) & 0x800000) == 0)
        {
            return;
        }
        *(u32 *)(d + 0x14) &= 0xFF7FFFFF;
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        *(u8 **)(c + 0x2C) = D_801755BC;
        func_80047784(c, D_801755BC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800A56E0(0x51E);
        return;
    case 1:
        if ((*(u16 *)(c + 0x14) & 0x6000) == 0)
        {
            return;
        }
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        *(u8 **)(c + 0x2C) = D_801755CC;
        func_80047784(c, D_801755CC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(u16 *)(c + 0x14) |= 0x800;
        return;
    case 2:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) < 0xF)
        {
            return;
        }
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        *(u16 *)(c + 0x14) &= 0xF7FF;
        return;
    case 3:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) < 3)
        {
            *(u16 *)(c + 0x1C) -= 0x258;
            *(u16 *)(c + 0x1E) += 0x258;
            func_800A56E0(0x51F);
        }
        else if (*(s16 *)(p + 0x96) < 7)
        {
            *(u16 *)(c + 0x1C) += 0x258;
            *(u16 *)(c + 0x1E) -= 0x258;
        }
        else if (*(s16 *)(p + 0x96) < 0xB)
        {
            *(u16 *)(c + 0x1C) -= 0x258;
            *(u16 *)(c + 0x1E) += 0x258;
            func_800A56E0(0x51F);
        }
        else if (*(s16 *)(p + 0x96) < 0xF)
        {
            *(u16 *)(c + 0x1C) += 0x258;
            *(u16 *)(c + 0x1E) -= 0x258;
        }
        else if (*(s16 *)(p + 0x96) < 0x11)
        {
            *(u16 *)(c + 0x1C) -= 0x258;
            *(u16 *)(c + 0x1E) += 0x258;
        }
        if (*(s16 *)(p + 0x96) < 0x14)
        {
            return;
        }
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        *(u16 *)(c + 0x1E) = 0x1000;
        *(u16 *)(c + 0x1C) = 0x1000;
        *(u8 **)(c + 0x2C) = D_801755C4;
        func_80047784(c, D_801755C4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800A56E0(0x509);
        func_b31_80174D98(p, b, c, d);
        return;
    case 4:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) < 9)
        {
            return;
        }
        p[0x9B]++;
        *(s16 *)(p + 0x96) = 0;
        return;
    case 5:
        g = (u8 *)&D_80083460;
        *(u16 *)(g + 0xA) = *(u16 *)(g + 0xA) - 1;
        *(u8 **)(c + 0x2C) = D_8017555C;
        func_80047784(c, D_8017555C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800AD594(d, 0x1000);
        *(u32 *)(p + 0x8C) = (u32)func_b31_801716F4;
        *(s32 *)(g + 0xC) = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        return;
    }
}

/* 14 words, 0 differing. */
void func_b31_801754DC(u8 *p)
{
    if (func_800AB464(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}

/* 14 words, 0 differing. */
void func_b31_80175514(u8 *p)
{
    if (func_800AC7EC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31_801716F4;
    }
}
