#include "common.h"

s32 rand(void);

s32 func_b06_80172550(u8 *, void *, void *, s32);

s32 func_800A19E4(s32 a, u8 *b, s16 c, s16 d, u8 *out);
u8 *func_800A02AC(u8 *p, u16 x, u16 y);
s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
u16 func_800A6D30(void);
s32 func_8009A8C0(u32 f, u8 *c, u8 *d, s16 y);
s16 func_8009FD7C(s16 x1, s16 y1, s16 x2, s16 y2);
s16 func_8009A540(s32 a, s32 x, s32 y, s16 z);
s32 func_800A0E6C(u8 *b, s16 f, u8 *c, u8 *d);
void func_8009A3D0(s32 x, s32 y, s32 f);
void func_8009A21C(s32 a, s32 b, s32 c);
s32 func_8009A180(u8 *a, u8 *b);
s16 func_800BCB04h(s32, s32, s16) __asm__("func_800BCB04");
s32 func_b06_80172264(u8 *p, UnkVec *b, u8 *c, u8 *d);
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
u8 *func_800A04F0_r(u8 *p, s32 x, s32 y, s16 dir) __asm__("func_800A04F0");
s16 func_800A0134(u8 *a, u8 *b);
s16 func_800A2CB8(u8 *a, u8 *b);
s32 func_800A2B5C(void *d);
s32 func_800C7930(u8 *a, u8 *b, s16 c, s32 e);
void func_80047784(u8 *p, s32 b, s32 c);
u8 *func_8009C93C(u8 *a, u8 *b, s32 ang, u16 dist, u8 *e);

extern s16 D_80083228;
extern u8 D_b06_8017586C[];
extern u8 D_80175894[];
s32 func_800AC82C();
s32 func_800AD9B4(u8 *, u8 *);
void func_80047784(u8 *, s32, s32);

extern u16 D_80083462;
s32 func_800A2BDC(u8 *);
void func_800A9A0C(u8 *);
s16 func_800ADDA0(void *, void *, u8 *, s16, s16, s32);
void func_b06_80171B1C(u8 *, void *, void *, u8 *);

s32 func_800AC010();

s32 func_800AB378();
s32 func_800AD9B4();

s32 func_800ACE34();

s32 func_800AC5C8();

s32 func_800AC480();

s32 func_800ABDBC();
void func_b06_8017140C(u8 *p, UnkVec *b, u8 *c, u8 *d);

s32 func_800AB778();

s32 func_800AB464();

s32 func_800AC7EC();

typedef struct UnkDng73E94SP
{
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    u8 pad_06[0x12];
    u8 *unk_18;
    u8 pad_1C[0x4];
    u8 *unk_20;
    u8 pad_24[0x6C];
    s32 unk_90;
    s32 unk_94;
    u8 pad_98[0x28];
    s32 unk_C0;
} UnkDng73E94SP;

void func_800A4ACC(u8 *p);
s32 func_800AB1C0(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_800AD594(u8 *p, s32 a);

s32 func_800AB538();

extern u8 D_8017588C[];
s32 func_800A2C34(u8 *);
void func_800A9A04(u8 *);
void func_800AA258(u8 *, void *, u8 *, u8 *);
s32 func_800AA6B4(u8 *, UnkVec *, u8 *, u8 *);
void func_800AA888(u8 *, void *, u8 *, u8 *);
void func_b06_80173C34(u8 *p, u8 *b, u8 *c, u8 *d);

extern s16 D_800DCF5E;

extern s16 D_8017591C;
s32 func_800453E0(u8 *, UnkVec *, u8 *, s16);

typedef struct UnkDng74334SP
{
    u8 pad_00[0xC];
    Unk3DBD0W unk_0C;
    Unk3DBD0W unk_10;
    Unk3DBD0W unk_14;
    Unk3DBD0W unk_18;
    u8 pad_1C[0x8];
    u8 *unk_24;
    u16 unk_28;
    u8 pad_2A[0xA];
    VECTOR unk_34;
    u8 pad_44[0x10];
    MATRIX unk_54;
    MATRIX unk_74;
    u8 pad_94[0x10];
    SVECTOR unk_A4;
    u8 pad_AC[0x4];
    SVECTOR unk_B0[4];
    s32 unk_D0;
    s32 unk_D4;
    u8 pad_D8[0x28];
    s32 unk_100;
} UnkDng74334SP;
void func_b06_80174334(u8 *p, UnkVec *v, UnkSlot *s, s16 d);
void func_b06_801740E4(u8 *p, UnkVec *b, u8 *c);
extern u8 D_8017587C[];

UnkNode *func_8003FD64(s32, void *);

void func_b06_80171B1C(u8 *p, void *b, void *c, u8 *d);
void func_800AA79C(u8 *, void *, u8 *, u8 *);
s32 func_800AA924(u8 *p, void *b, u8 *c, u8 *t);
s32 func_800AAB10(u8 *p, void *b, u8 *c, u8 *d);
void func_800AAF00(u8 *a, UnkVec *b, u8 *c, u8 *t, void (*h)());
s16 func_800A1C58(u8 *p);
s16 func_8009FB34(u16 x, u16 y);
void func_b06_80171964_0(void) __asm__("func_b06_80171964");
extern u8 D_80175874[];
extern u8 D_80175884[];
extern s32 D_8008346C;
extern u8 *D_800E3DE8;
void func_800A2B04(UnkVec *, s32, s32);
s32 func_800A56E0(s32);
u8 *func_8009C12C(u8 *p, u8 *q, s16 ang, s16 k);
void func_800478B8(u8 *);
void func_80044A50(UnkNode *);
extern s32 D_80175928;
void func_800AD4D0(u8 *);
void func_800AAA54(u8 *, UnkVec *, u8 *, u8 *);

extern Unk41284 D_801758FC[];
extern s32 D_80175904[];
extern u8 D_80175920[];
extern u8 D_80175921[];
extern UnkNode *D_80175924;
extern s32 D_8006CD58;
extern u8 *D_800DCEEC[];
extern u8 D_8003E140[];
extern u8 D_800DCF5C;
extern u8 D_8014A000[];
UnkNode *func_8003FC64(s32);
void func_8003DB94(void *, void *, s32);
void func_80041588(Unk41284 *, s8 *, s32);
u32 func_800445E0(void);
s32 func_800498A0(u8 *);
s32 func_800C77D0(void *, u8 *, s16, s32);
void func_8009A028(u8 *);
void func_800A18E8(s16, s16);
s32 func_800A504C(u8 *, u8 *);
UnkNode *func_800ADC4C(u8 *, s32, s16, u8 *);
void func_80047738(u8 *, s16, s16);
void func_b06_80174E78(u8 *p, UnkVec *b, u8 *c);
s32 func_8003F270(void);
s32 func_800A05A4(u8 *p, s32 x, s32 y, s16 dir, s32 n);
s32 func_800A94A0(u8 *a, u8 *q, s32 c, u8 *e);
extern u8 D_80083498[];
extern u8 D_80045340[];
s32 func_800A9C18(UnkNode *, UnkVec *, UnkSlot *, s16);
s32 func_800AA36C(u8 *, void *, void *, u8 *);
void func_800478E8(u8 *, u32, s32);
void func_800D78C0(u8 *);
void func_800D71A8();
void func_b06_80170BB8();

/* The banked room script's SPAWNER: allocate the 0x112 node this bank's actor
   lives in off D_80083498, install func_b06_80170BB8 as the node's +0x10 driver
   with state 6 at +0x13, dress the slot from the bank-local D_b06_8017586C
   facing table, pick the +0x14/+0x1C flag pair from the low two bits of `a' and
   -- only for a==0, one actor in two -- raise +0x1C's 0x200, recolour through
   func_800A48F0 and swap in D_80175894.  Then arm the slot (+0x9A/+0x9C/+0x8C/
   +0x1C/+0x92/+0x9E) and, for each of the THREE +0x9E sub-slots, allocate
   another 0x112 node, park it in the +0xA4 pointer array and dress each of its
   0x30-byte sub-renderables at +0x8 with func_800D78C0 as the node driver and
   func_800D71A8 as its node call, handing func_80047784 a facing index that
   counts 0x19, 0x1A, 0x1B across the outer loop.  207 words, 0 differing.

   TWIN: the landed func_b17_8017089C (csrc/ovl_dng_b17.c, 199 words, dngtwin
   0.768 -- the lowest ratio on this agent's list and still a line-for-line
   skeleton; func_b04_801708DC is the same body).  Ten saves either side,
   s0..s7/fp/ra, but the frames differ -- -0x50 here against b17's -0x48 -- and
   the eight bytes are this copy's extra stack local.  Four of b17's facts were
   re-measured and HELD:

   | spelling                                   | words | aligned diffs | b17 |
   | as written below                           |  207  |      0        |  0  |
   | `q + j * 0x30 + 8' (8 outside the parens)  |  207  |      2        | 15  |
   | the r+0x28 store third of the three        |  207  |     14        | last|
   | `w[0x9C] = 0xFF' for `*(s8 *)(w+0x9C)=-1'  |  206  |      3        |  -  |
   | func_800AA36C's fourth argument `w' not `p'|  207  |     32        |  -  |

   THE ONE FACT OF B17'S THAT INVERTED IS ITS LOOP SHAPE, AND IT IS A
   STATEMENT-ORDER FACT, which is the class every inversion measured in this
   block belongs to.  b17 says BOTH ITS LOOPS ARE `do'-WHILE WITH NO ENTRY
   TEST.  Here the OUTER loop is, and the INNER loop is not: the target reads
   `*(s16 *)(q + 0x2)' and `blez'es to the outer loop's bottom before entering.
   Spelled b17's way, 204 words / 12 aligned differences.

   AND THE GUARD HAS TO REFERENCE `j', ALTHOUGH `j' IS ZERO AND CSE FOLDS IT
   AWAY.  `if (j < *(s16 *)(q + 0x2))' and `if (*(s16 *)(q + 0x2) > 0)' emit the
   same `lh'/`blez', but the first one gives `j' a THIRTEENTH reference, and
   that is the whole difference between 0 and 207 words / 6 aligned differences:
   `j' and the inner loop's offset giv exchange $s2 and $s3.  global.c's
   allocno_compare is floor_log2(n_refs)*n_refs/live_length, and `-da' prices it
   exactly -- `j' at 3*11/39 = 0.846 against the giv's 3*11/35 = 0.943 loses and
   is allocated second, while the extra reference makes it 3*13/40 = 0.975 and
   it is allocated first.  Writing the loop as a plain `while' gets the same
   thirteen references and the right registers but puts `t = s' before the entry
   test rather than in the preheader: 206 words / 8.  Moving `j = 0' inside the
   guard shortens its live range instead of lengthening its reference count and
   is 208 words / 11.  Four shapes, one answer; this is the case to remember for
   "a statement-order fault presents as an allocation fault".

   THE func_80047784 FACING ARGUMENT IS A GIV ON THE OUTER COUNTER, NOT A
   LOCAL.  `(s16)(i + 0x19)' lets loop.c strength-reduce the sign extension's
   `sll 16' into an induction variable with init 0x190000 and stride 0x10000,
   which is the `lui $t0, 0x19'/`sw 0x20($sp)' before the loop, the `lui $v0,
   1'/`addu'/`sw' at its bottom and the lone `sra $a1, $fp, 16' at the use.  An
   `s16' local counting 0x19 upwards is 203 words / 59 aligned differences, and
   dropping the `(s16)' cast is 199 words / 84.

   THREE MORE OF THIS COPY'S OWN SPELLINGS, PRICED: the +0x92 store before the
   +0x9E store (reversed, 207 / 4); the sub-slot count written
   `(i != 0) ? 1 : 2' (as `(i == 0) ? 2 : 1', 207 / 3); and
   `*(s16 *)(q + 0x6) = i + 1' stored and then re-read as func_800478E8's third
   argument rather than passed directly (passed directly, 205 / 16).  The +0x98
   0x2000 bit is raised AFTER the loops, immediately before func_800AA36C, where
   b17 raises its 0x4000 before them: b17's position is 207 words / 10.  The
   node is re-read from `t + 0xA4' inside the inner loop rather than reused from
   the `n2' the allocation returned -- reusing `n2' is 211 words / 70. */
s32 func_80042900(s8 *, s8);
void func_80042B68(s8 *, s8);
s16 func_8009FD40(u8 *, u8 *);
void func_b06_80174934(u8 *p, UnkVec *b, UnkSlot *s);
extern u8 D_80175910[];
typedef struct UnkDngB06Name12
{
    u8 b[0xC];
} UnkDngB06Name12;

/* Forward declarations added in batch 26: each of these is called ABOVE its
 * own definition in this file and had NO declaration in scope, so K&R C gave
 * it an implicit `int (...)'.  The emitted code happened to be identical --
 * all arguments are pointers and no result is used -- so ovlverify read 0 and
 * relcand read ok, which is why this went unnoticed.  tools/decomp/declcheck.py
 * finds it; see docs/matching-levers.md. */
void func_b06_80175068(u8 *p, void *b, void *c, u8 *d);
void func_b06_80172428(u8 *p, UnkVec *b, u8 *c, u8 *d);

extern s16 D_8008346A;
void func_800ACF88(u8 *);
void func_800A2FE0(u8 *);
void func_800A32A4(u8 *);
extern void (*D_8017589C[])(u8 *, UnkVec *, u8 *, u8 *);
extern u8 D_8006CCF8[];
s32 func_800644B8(s32);
void func_800A020C(s32, u8 *);
s32 func_800A9E70(u8 *, void *, u8 *, u8 *);
s32 func_800BCB04(s32, s32, s16);

u8 *func_b06_8017087C(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkNode *n2;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *w;
    u8 *q;
    u8 *e;
    u8 *s;
    u8 *t;
    s32 i;
    s32 j;
    s32 k;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        w = p;
        n->unk_10 = (u32)func_b06_80170BB8;
        p[0x13] = 6;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        *(u8 **)((u8 *)r + 0x2C) = D_b06_8017586C;
        *((u8 *)r + 0x24) = b;
        k = a & 3;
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
        else if ((a & ~3) == 0)
        {
            if ((*(u32 *)(p + 0x14) & 0x200) == 0)
            {
                if ((func_800A6D30() & 1) != 0)
                {
                    *(u32 *)(p + 0x1C) |= 0x200;
                    func_800A48F0((s8 *)p, 1, (func_800A6D30() & 0x3F) | 0x20);
                    *(u8 **)((u8 *)r + 0x2C) = D_80175894;
                }
            }
        }
        func_800A9C18(n, m, r, a);
        s = w;
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b06_8017140C;
        *(u32 *)(p + 0x1C) |= 0x40000;
        *(s16 *)(w + 0x92) = -0x18;
        *(s16 *)(w + 0x9E) = 3;
        i = 0;
        do
        {
            n2 = func_8003FD64(0x112, D_80083498);
            *(UnkNode **)(s + 0xA4) = n2;
            if (n2 != NULL)
            {
                q = (u8 *)n2 + 0x20;
                *(s16 *)(q + 0x2) = (i != 0) ? 1 : 2;
                j = 0;
                if (j < *(s16 *)(q + 0x2))
                {
                    t = s;
                    do
                    {
                        e = q + (j * 0x30 + 8);
                        *(s32 *)(e + 0x28) = *(s32 *)((u8 *)r + 0x28);
                        *(s32 *)(e + 0xC) = 0xC0C0C0;
                        (*(UnkNode **)(t + 0xA4))->unk_10 = (u32)func_800D78C0;
                        *(u16 *)(e + 0x14) |= 0xC;
                        func_80047784(e, (s16)(i + 0x19), 0);
                        *(s16 *)(e + 0x10) = 0x60;
                        *(s16 *)(e + 0x12) = *(u16 *)((u8 *)r + 0x12) - 0x80;
                        j++;
                        *(s16 *)(q + 0x6) = i + 1;
                        func_800478E8((u8 *)r, (u32)func_800D71A8, *(u16 *)(q + 0x6));
                        *(s32 *)(q + 0x98) = (s32)n + 0x1E;
                    } while (j < *(s16 *)(q + 0x2));
                }
            }
            s += 4;
        } while (++i < *(s16 *)(w + 0x9E));
        *(u16 *)(w + 0x98) |= 0x2000;
        func_800AA36C(w, m, r, p);
    }
    return p;
}

/* The UnkNode +0x10 PER-FRAME DRIVER for this bank's actor, installed by
   func_b06_8017087C above with state 6 at +0x13: past the engine's D_80083462
   0x2000 gate -- where it runs the +0x8C continuation only when that
   continuation is this object's own func_b06_8017140C -- it runs
   func_800A9E70, the record's +0x8C step, the +0x9A entry of this bank's
   D_8017589C table, re-aims through func_800AA36C when the +0x6D facing moved
   under it, steps the mover and the +0x9D bob, then runs the +0x1C 0x200 arm
   (a 0x808080/-0x80808 fade on the first sub-renderable plus a +0xA0 countdown
   that re-dresses all of the sub-node's +0x2 sub-renderables to facing 0x1C)
   or, without 0x200, the +0x80808 fade-in with the 0x1000/0x2000 dress arms at
   facings 0x1D and 0x19/0x24.  After that it is func_b01_80170DA8's body: the
   eight-way facing re-skin, the +0x40000 D_b06_8017586C drift through
   func_800644B8, and the +0x92/+0x88 leash to the ground height
   func_800BCB04 reports.  533 words, 0 differing.  1 member (dngfam.py).

   DONOR: the landed func_b01_80170DA8 (csrc/ovl_dng_b01.c, 459 words), found
   by dngcallee.py at 11 of 14 symbols with a clean gap to the 10/14 tier
   (7 functions).  dngtwin --unit offered only func_b02_80170A94 at 0.714 and
   func_b33_80170B64 at 0.712, both ~130 words shorter; the donor is the better
   body and dngcallee named it first, which is the eleventh unit running.
   FRAMES: both -0x30, but the donor saves SEVEN callee-saved registers and
   this body saves EIGHT -- the extra one is `r', the sub-renderable cursor the
   donor has no analogue for -- so the donor's budget facts were re-priced
   rather than inherited.  Field mapping from the donor: its +0xA0 drift
   accumulator is this copy's +0xB4, its +0x9E drift counter is +0xB8, its
   +0xA2 tail bias is +0xB6, its D_80174168 handler table is D_8017589C and
   its D_801740E0/D_801740E8 facing pair is the single D_b06_8017586C.

   (1) THE 0x1C DRESS LOOP MUST INDEX, NOT WALK THE CURSOR, AND IT IS THE WHOLE
   RESIDUE -- 25 ALIGNED ROWS, every one of them an $s0/$s1 exchange between
   `r' and the dir/n/k group, with nothing moved and no word gained.  Written
   `func_80047784(r, 0x1C, 0); r += 0x30;' the loop counter is a two-set
   pseudo whose allocno `-da' ranks THIRD of 28 (`;; 28 regs to allocate:
   92 235 90 ...', 90 being the counter), so it takes $s0 before `r' -- which
   is ELEVENTH, ahead of even `p' at twelfth -- and every later callee-saved
   name sits one position across.  Written `func_80047784(r + n * 0x30, 0x1C,
   0)' loop.c strength-reduces the index into a giv, `r' is single-set, `r'
   dies at the giv's preheader copy on this path so regmove folds the copy
   away, and the giv inherits $s0: 533 words / 0.  This is the
   two-register-exchange-is-not-an-allocation-fault case with a THIRD cause
   (a loop-cursor mutation) added to the five already in the brief, and the
   fix is more natural C than the fault.

   (2) THE LOOP COUNTER MUST NOT BE THE FACING INDEX `i'.  Sharing one local
   between the 0x1C loop and the `i = k' facing index 100 words later puts
   THREE sets on it and is 533 words / 6 aligned rows -- all six in the facing
   block, where `k' and `i' exchange $s0 and $s1.  Own local (`n') per loop.

   (3) THE +0xA0 COUNTDOWN'S ZERO TEST IS SIGNED, AND A CAST WILL NOT BUY IT.
   `if ((s16)(*(u16 *)(p + 0xA0) -= 1) == 0)' is 533 / 1 -- `andi $v0, 0xFFFF'
   where the target has `sll $v0, $v0, 16' -- because fold drops a widening
   conversion that cannot change zero-ness, so the compare stays UNSIGNED
   short and gcc tests the low half with `andi'.  The store and the read-back
   through DIFFERENT signedness is what gets the signed compare:
   `*(s16 *)(p + 0xA0) = *(u16 *)(p + 0xA0) - 1; if (*(s16 *)(p + 0xA0) == 0)'
   keeps the `lhu' (cse forwards the stored value, so no `lh' is emitted) and
   compares a signed short, which is the `sll 16'.

   (4) `q' BEFORE `r' IS WORTH 2 ROWS, and I MEASURED IT FREE MID-FIGHT AND
   WAS WRONG.  Assigning `r' first is 533 / 2 (the two `addiu's off the cse'd
   +0xA4 load emit in the other order).  At 34 rows, before facts (1) and (3)
   were fixed, both orders read 34 and I recorded the order as free; it is not.
   An equal row count mid-fight is not a free.

   (5) THE DRIFT COUNTER NEEDS A LOCAL PER COPY, and the donor's figure
   reproduces EXACTLY.  The +0x40000 D_b06_8017586C block is written out in
   both arms of the c + 0x14 0x8000 gate; one shared `w' is 533 / 4, two per
   copy, which is the same 2-rows-per-copy the donor records for its own four
   copies (8 rows across four).  `local-alloc.c:1759' refuses to tie an
   output to a dying input whose `reg_qty' is -1, and a `w' used in two blocks
   dies twice.
   `(s16)w * 170' is load-bearing in the other direction: without the cast the
   body is 531 words / 9 rows, because the sign extension is what loop.c has
   to keep and the multiply loses two words of its `sll'/`addu' chain.

   MEASURED AND FREE FROM THE FINISHED BODY, so NOT why this lands (533 / 0
   either way):
   -- the 0x1C loop's guard spelled `*(s16 *)(q + 0x2) > 0' instead of
      `n < *(s16 *)(q + 0x2)'.  Both emit the same `lh'/`blez'.  NOTE THIS
      CONTRADICTS func_b06_8017087C's comment eleven listings up, which prices
      the counter's extra reference in the guard at 6 rows on ITS body: that
      fact is real there and vacuous here, because fact (1)'s giv already took
      the register the reference was fighting for.  A reference bump only pays
      when the competition is still live.
   -- ONE `e' shared by both copies of the +0x92 clamp (the donor keeps two).
   -- ONE `e2' shared by both copies of the 0x40000-clear block (likewise).
      Both agree with the donor's own "one `e' shared ... 459 / 0" row, so
      three independent bodies now measure this local's scope free.

   No jump table and no rodata of its own -- the listing opens at `glabel',
   and the four-way +0x1C/0x1000/0x2000 dispatch is a compare chain. */
void func_b06_80170BB8(u8 *p, UnkVec *v, u8 *c)
{
    void (*h)(u8 *, UnkVec *, u8 *, u8 *);
    void (*h2)(u8 *, UnkVec *, u8 *, u8 *);
    u8 *d;
    u8 *q;
    u8 *r;
    s16 dir;
    s32 i;
    s32 n;
    s16 k;
    s32 x;
    u16 w;
    u16 w2;
    s16 e;
    s16 e2;
    s16 g;

    d = p;
    q = *(u8 **)(p + 0xA4) + 0x20;
    r = *(u8 **)(p + 0xA4) + 0x28;
    if ((D_80083462 & 0x2000) != 0)
    {
        h = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
        if (h == (void (*)(u8 *, UnkVec *, u8 *, u8 *))func_b06_8017140C)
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
    h2 = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
    if (h2 != NULL)
    {
        h2(p, v, c, p);
    }
    D_8017589C[p[0x9A]](p, v, c, p);
    if (dir != *(s8 *)(p + 0x6D))
    {
        func_800AA36C(p, v, c, p);
    }
    v->unk_00 += v->unk_0C;
    v->unk_04 += v->unk_10;
    if ((*(s32 *)(p + 0x1C) & 0x40000) == 0 && (*(u16 *)(p + 0x98) & 0x8) == 0)
    {
        v->unk_14 += (*(s8 *)(p + 0x9D) * 5) << 14;
        p[0x9D]++;
    }
    else
    {
        p[0x9D] = 0;
    }
    *(s32 *)(p + 0x90) += v->unk_14;
    if ((*(s32 *)(d + 0x1C) & 0x200) != 0)
    {
        if ((*(u16 *)(p + 0x98) & 0x4000) != 0)
        {
            x = 0x808080;
            *(s32 *)(r + 0x3C) = x;
            *(s32 *)(r + 0xC) = x;
        }
        else if (r[0xC] >= 8)
        {
            x = *(s32 *)(r + 0x3C) - 0x80808;
            *(s32 *)(r + 0x3C) = x;
            *(s32 *)(r + 0xC) = x;
        }
        if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
        {
            if (r[0xC] < 8 || (*(u16 *)(p + 0x98) & 0x4000) != 0)
            {
                if ((*(u16 *)(p + 0x98) & 0x8000) == 0)
                {
                    *(u16 *)(p + 0x98) |= 0xC000;
                    *(u16 *)(q + 0x4) |= 0x8000;
                    *(s16 *)(p + 0xA0) = (rand() & 7) + 0x10;
                }
            }
        }
        *(s16 *)(p + 0xA0) = *(u16 *)(p + 0xA0) - 1;
        if (*(s16 *)(p + 0xA0) == 0)
        {
            n = 0;
            *(u16 *)(p + 0x98) &= 0x7FFF;
            *(u16 *)(q + 0x4) &= 0x7FFF;
            if (n < *(s16 *)(q + 0x2))
            {
                do
                {
                    func_80047784(r + n * 0x30, 0x1C, 0);
                } while (++n < *(s16 *)(q + 0x2));
            }
        }
    }
    else
    {
        if (r[0xC] >= 0x80)
        {
            x = 0x808080;
        }
        else
        {
            x = *(s32 *)(r + 0x3C) + 0x80808;
        }
        *(s32 *)(r + 0x3C) = x;
        *(s32 *)(r + 0xC) = x;
        if ((*(u16 *)(p + 0x98) & 0x4000) != 0)
        {
            *(u16 *)(p + 0x98) &= 0x3FFF;
            *(u16 *)(q + 0x4) &= 0x7FFF;
        }
        if ((*(u16 *)(p + 0x98) & 0x1000) != 0)
        {
            func_80047784(r, 0x1D, 0);
            func_80047784(r + 0x30, 0x1D, 0);
            *(u16 *)(p + 0x98) &= 0xEFFF;
        }
        else if ((*(u16 *)(p + 0x98) & 0x2000) != 0)
        {
            if ((*(u16 *)(r + 0x14) & 0x6000) != 0)
            {
                if (p[0x9A] == 7)
                {
                    func_80047784(r, 0x19, 0);
                    func_80047784(r + 0x30, 0x24, 0);
                }
                else
                {
                    func_80047784(r, 0x19, 0);
                    func_80047784(r + 0x30, ((rand() & 3) != 0) ? 0x19 : 0x24, 0);
                }
            }
        }
    }
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        k = ((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7;
        i = k;
        if (*(s16 *)(p + 0x94) != i)
        {
            func_80047738(c, (*(u8 **)(c + 0x2C))[i], *(s8 *)(c + 0x4));
            *(s16 *)(p + 0x94) = k;
        }
        if (D_8006CCF8[i] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
        if (p[0x9A] != 8)
        {
            func_800A020C(*(s32 *)(d + 0x1C), c + 0xC);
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
            *(s32 *)(d + 0x1C) &= 0xFFFBFFFF;
        }
        *(s32 *)(d + 0x1C) &= 0xF7FFFFFF;
        if ((*(s32 *)(d + 0x1C) & 0x40000) != 0)
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0)
            {
                if (*(u8 **)(c + 0x2C) == D_b06_8017586C)
                {
                    w = *(u16 *)(p + 0xB8);
                    *(s16 *)(p + 0xB8) = w + 1;
                    *(s32 *)(p + 0xB4) += func_800644B8((s16)w * 170) << 5;
                }
            }
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                e = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                  (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                    *(u16 *)(d + 0x88);
                if (*(s16 *)(p + 0x92) > e - 0x18)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) - 8;
                }
                else if (*(s16 *)(p + 0x92) < e - 0x20)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + 8;
                }
            }
        }
        else
        {
            *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xB4);
            *(s16 *)(p + 0xB8) = 0;
            *(s32 *)(p + 0xB4) = 0;
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                e2 = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                   (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                     *(u16 *)(d + 0x88);
                if (e2 < *(s16 *)(p + 0x92))
                {
                    *(s16 *)(p + 0x92) = e2;
                    p[0x9D] = 0;
                    v->unk_14 = 0;
                    *(s32 *)(d + 0x1C) |= 0x8000000;
                }
            }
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
        *(s32 *)(d + 0x1C) &= 0xF7FFFFFF;
        if ((*(s32 *)(d + 0x1C) & 0x40000) == 0)
        {
            *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xB4);
            *(s16 *)(p + 0xB8) = 0;
            *(s32 *)(p + 0xB4) = 0;
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                e2 = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                   (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                     *(u16 *)(d + 0x88);
                if (e2 < *(s16 *)(p + 0x92))
                {
                    *(s16 *)(p + 0x92) = e2;
                    p[0x9D] = 0;
                    v->unk_14 = 0;
                    *(s32 *)(d + 0x1C) |= 0x8000000;
                }
            }
        }
        else
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0)
            {
                if (*(u8 **)(c + 0x2C) == D_b06_8017586C)
                {
                    w2 = *(u16 *)(p + 0xB8);
                    *(s16 *)(p + 0xB8) = w2 + 1;
                    *(s32 *)(p + 0xB4) += func_800644B8((s16)w2 * 170) << 5;
                }
            }
            if ((*(u16 *)(p + 0x98) & 0x8) == 0)
            {
                e = func_800BCB04(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                                  (s16)(*(u16 *)(d + 0x88) - 0x20)) -
                    *(u16 *)(d + 0x88);
                if (*(s16 *)(p + 0x92) > e - 0x18)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) - 8;
                }
                else if (*(s16 *)(p + 0x92) < e - 0x20)
                {
                    *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + 8;
                }
            }
        }
    }
    if ((*(s32 *)(d + 0x1C) & 0x40000000) != 0)
    {
        *(s32 *)(d + 0x1C) &= 0xBFFFFFFF;
        g = func_800BCB04((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20,
                          (s16)(*(u16 *)(d + 0x88) - 0x20));
        if (g < 0x200)
        {
            *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + (*(u16 *)(d + 0x88) - g);
            *(s16 *)(d + 0x88) = g;
        }
    }
    *(s16 *)((u8 *)v + 0xA) = (*(u16 *)(d + 0x88) + *(u16 *)(p + 0x92)) - *(u16 *)(p + 0xB6);
    *(u16 *)(c + 0x14) |= 0x40;
}

/* The banked room script's IDLE handler -- the body this unit's other states
   park at the actor's +0x8C, and the one the switch below re-installs through
   func_800AAF00. OWNS A JUMP TABLE: jtbl_b06_80170808, twelve entries for the
   +0x46 state 1..12, with 4, 10 and 11 carrying the default label rather than
   arms of their own. 342 words, 0 differing.

   THE TWIN IS THE LANDED func_b01_801714D4 (csrc/ovl_dng_b01.c), 337 words,
   SAME FRAME (addiu $sp, -0x38; $s0..$s3 + $ra), so its allocation facts were
   expected to carry. Measured, on this body:

   (1) ITS `func_b01_80171C34 TAIL WRITTEN OUT AT ALL THREE SITES' FACT IS
   FREE HERE. b01 (via b03) prices the shared-label form at 62 aligned
   differences; here `goto' to one shared `func_b06_80171B1C(p, b, c, d);
   return;' and the three copies written out BOTH measure 342 words / 0
   differing. Do not spend budget preserving it in this copy.
   (2) ONE TABLE LOCAL PER DRESS SITE HOLDS, but it is cheap: sharing one
   local across the d[0x25] dress and the +0x9A dress is 342 words / 2
   aligned differences, both rows the `lui' picking $v0 over $a1.
   (3) ARM B's D_800814A8 POINTER LOCAL AHEAD OF THE d + 0x2A STORE HOLDS, and
   it is the expensive one: with the call inlined into the store and
   `((u8 *)D_800814A8)[0x9A]' written directly it is 343 words / 16 aligned
   differences -- b03's own figure for the same alternative.
   (4) b01's OWN measured fact HOLDS IN A WEAKER FORM. b01 needs c + 0x2C in
   a local (`f') ahead of the table local so the block after the +0x9A gate
   OPENS WITH THE `lw'; here there is only ONE table to compare against, and
   `e2 = D_b06_8017586C;' first still lets the `lui' fill the gate's `beq'
   delay slot: 341 words -- one SHORT -- and 5 aligned differences, the lost
   `nop' and the displaced `lui'. Loading `f' first is what lands it.

   Deltas from the twin, all read off the listing. The relink: D_80174158 ->
   D_80175894, D_80174150 -> D_8017588C, and D_801740F0 -> D_8017588C TOO --
   the d[0x25] dress table and func_800AA924's refusal table are the SAME
   symbol in this copy where b01 has two. D_801740E0 -> D_b06_8017586C,
   D_80174140 -> D_80175874, and p + 0xA2 / p + 0x9E -> p + 0xB6 / p + 0xB8.
   Four shape deltas: the +0x9A dress is a ONE-WAY table test (b01's second
   compare against D_801740E8 is absent), func_800AAB10's result is TESTED and
   gates a func_b06_80175068 call where b01 discards it, func_800AAF00's
   fourth argument is the table D_80175884 where b01 passes 0, and the switch
   has case 10 on the DEFAULT label where b01 groups it with 8 and 9.
   Nesting that func_800AAB10 test instead of `&&' is also free: 0 differing.

   func_b06_80171964 is called WITH NO ARGUMENTS -- nothing writes $a0..$a3
   before the `jal' -- but it is already DEFINED in this unit with four
   parameters, so the zero-arity call goes through the alias
   func_b06_80171964_0 rather than b01's empty-paren declaration. */
void func_b06_8017140C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s16 n;
    s32 v;
    u16 x;
    u8 *e;
    u8 *e2;
    u8 *f;
    s32 m;
    u8 *w;

    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b06_80171964_0();
        return;
    }
    if (d[0x25] == 0)
    {
        func_800AA79C(p, b, c, d);
        if (*(u8 **)(c + 0x2C) != D_80175894)
        {
            e = D_8017588C;
            *(u8 **)(c + 0x2C) = e;
            func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x200) != 0)
    {
        if (*(u8 **)(c + 0x2C) == D_80175894)
        {
            p[0x9A] = 0xD;
            p[0x9B] = 1;
            *(u32 *)(p + 0x8C) = 0;
            *(s32 *)(d + 0x1C) &= ~0x40000;
            return;
        }
        if (func_800AA924(p, b, c, D_8017588C) != 0)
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
        e2 = D_b06_8017586C;
        if (f != e2)
        {
            *(u8 **)(c + 0x2C) = e2;
            func_80047784(c, e2[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            c[5] = 1;
            *(s16 *)(p + 0xB6) = 0;
            *(s16 *)(p + 0xB8) = 0;
        }
        *(s32 *)(d + 0x1C) |= 0x40000;
        *(u16 *)(p + 0x98) &= ~8;
        if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, D_80175874) != 0)
        {
            return;
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xB6);
            *(s16 *)(p + 0xB6) = 0;
            *(s16 *)(p + 0xB8) = 0;
            func_b06_80173C34(p, (u8 *)b, c, d);
            return;
        }
        if ((s16)func_800A1C58(d) != 0 && (s16)func_800AAB10(p, b, c, d) != 0)
        {
            func_b06_80175068(p, b, c, d);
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
            func_b06_80171B1C(p, b, c, d);
            return;
        }
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((D_80083462 & 0x2000) != 0 &&
                (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
            if ((s16)func_b06_80172550(p, b, c, 0) == 0)
            {
                return;
            }
            *(u16 *)(d + 0x46) |= 0x4000;
            if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
            {
                func_b06_80171B1C(p, b, c, d);
                return;
            }
        }
        switch (*(u16 *)(d + 0x46) & 0x3FFF)
        {
        case 8:
        case 9:
            if ((s16)func_b06_80172264(p, b, c, d) != 0)
            {
                return;
            }
            func_b06_80172428(p, b, c, d);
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
            func_800AAF00(p, b, c, D_80175884, func_b06_8017140C);
            return;
        default:
            func_b06_80171B1C(p, b, c, d);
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
}

/* The banked room script's path-step advance, the twin of func_b35_801714D8
   (csrc/ovl_dng_b35.c) and of the resident overlay's func_800D904C: past the
   d + 0x71 / d + 0x8A step gates, dress the renderable from D_b06_8017586C,
   retire the current waypoint through func_8009A3D0, take the next pair out
   of d + 0x74 / d + 0x7C, and re-aim with func_8009A21C and func_800A0818.
   110 words, 0 differing, on the first compile, and WITH NO NEW DECLARATIONS
   -- D_b06_8017586C, D_80083228, D_80083462, func_80047784, func_8009A3D0,
   func_8009A21C and func_800A0818 were all already in this unit.

   Three deltas from those twins, all read off the listing. There is no
   func_8009A66C call and no `(s16)t == 3' arm, so `p[0x9A] = 0xF' is
   unconditional. func_800A0818 is called AFTER func_8009A21C, not before it,
   and its first two arguments are the `x'/`y' locals straight -- which is why
   this copy needs none of the phantom-zero device func_b35_801714D8 and
   func_800D904C both carry. And the D_b06_8017586C dress has only the `!=' arm;
   func_800D904C's `else if' on the c + 0x14 0x6000 bits is absent. */
void func_b06_80171964(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 n;
    s32 x;
    s32 y;

    if (*(s8 *)(d + 0x71) > 0 && d[0x71] > *(s16 *)(d + 0x8A))
    {
        if (*(u8 **)(c + 0x2C) != D_b06_8017586C)
        {
            *(u8 **)(c + 0x2C) = D_b06_8017586C;
            func_80047784(c, D_b06_8017586C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        x = c[0x24];
        y = c[0x25];
        func_8009A3D0(x, y, (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        c[0x24] = *(d + *(s16 *)(d + 0x8A) + 0x74);
        c[0x25] = *(d + *(s16 *)(d + 0x8A) + 0x7C);
        *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x8A) + 1;
        func_8009A21C(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        *(s16 *)(d + 0x2A) = func_800A0818(x, y, c[0x24], c[0x25], (u16 *)(p + 0x98));
        *(u32 *)(d + 0x1C) |= 0x40000000;
        p[0x9A] = 0xF;
        *(s32 *)(p + 0x8C) = 0;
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
   AND PASSED ON. func_b06_80172264's call sets only $a0, $a2 and $a3, so its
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
   func_8009A8C0's first argument is local-allocated. Sharing `e', whose other
   live range is in the pre-loop arms, gives the allocno the hard-register
   conflicts that put $a0 out of reach, and find_reg keeps $v1.

   Measured, on this body, by deletion: writing the 0x20000 arm's
   D_80082E80 through a local is 465 words / 23 differing, and the resident
   twin's own note explains why the D_8006CCE8 lookup must stay inline. The
   first gate with the func_800A9A0C call as the *taken* arm rather than the
   if-body is 11 differing. The tail's D_80083460 through `g' instead of its
   own `g2' is 3 differing. The `(s16)' casts on the three s32-returning
   callees are load-bearing -- func_8009A8C0 2 words, func_b06_80172264 1,
   func_8009A180 1 -- while those on the s16-returning func_800A0134,
   func_8009FD7C and func_8009A540 measure 0 and are left off.

   D_800E2970 is indexed as an array of a 0x14-byte record so the +0xC read
   keeps its own displacement; written as `*(u16 *)(D_800E2970 + j * 0x14 +
   0xC)' the constant folds into the `%lo' and the displacement goes to 0. */
void func_b06_80171B1C(u8 *p, void *b, void *c, u8 *d)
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
        if (d[0x12] >= 2 || (s16)func_b06_80172264(p, b, c, d) == 0)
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

/* The banked room script's "same slot" branch, the relinked twin of the
   resident overlay's func_800CA788: with the D_80083460 gates clear, ask
   func_800A04F0 what sits under the cursor, and if the two headings are
   within 0x40 of each other put the actor into state 0x11, swap in the
   D_b06_8017586C facing table and re-aim through func_8009C93C.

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
s32 func_b06_80172264(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
    e = D_b06_8017586C;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    return 1;
}

/* State 0x11's entry: clear the record's +0x71 top bit, and unless the
   D_80083462 0x2000 gate is up or func_800A2B5C reports the record busy,
   step it forward through func_800C7930, then -- if it is still not busy --
   mark state 0x11/0, clear the +0x8C word, hang the bank-local D_8017587C
   facing table off the renderable's +0x2C, re-key the sprite through
   func_80047784, spend one of the record's +0x6D charges and re-aim with
   func_8009C93C, raise the owner's +0x98 0x8 bit and set the +0x84 timer to
   0x7C.  74 words, 0 differing.

   The twin is csrc/ovl_dng_b33.c's func_b33_80171FCC (113 words), which is
   this function with a func_800A04F0/func_800A2CB8 reach test, a second
   D_80083460 gate and a `return -1` chain in front of it; the whole of this
   function's gate chain, the func_80047784 byte-table index and the
   `d[0x6D] -= 1;` BEFORE the func_8009C93C call are taken from it unchanged
   and re-measured here.  This one is `void` -- the target leaves $v0 dead at
   every exit -- so the three gates are plain `return;`s sharing the
   epilogue and none of the twin's return-value plumbing appears.

   ONE SPELLING FACT, and it is a store order: `*(s32 *)(p + 0x8C) = 0;`
   comes BETWEEN `p[0x9A] = 0x11;` and `p[0x9B] = 0;`.  Written the twin's
   way, with the +0x8C word last of the three, the word count and every
   opcode are already right and the `sw $zero, 0x8C($s1)` sits one slot late
   -- 74 words, 2 aligned differences. */
void func_b06_80172428(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
    e = D_8017587C;
    *(u8 **)(c + 0x2C) = e;
    func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    *(u16 *)(p + 0x98) |= 0x8;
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
s32 func_b06_80172550(u8 *a, void *b, void *c, s32 d)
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
        func_b06_80171B1C(p, b, c, p);
        return 0;
    }
    switch (r)
    {
    case 0:
        p[0x9A] = 0xE;
        func_800A9A0C(p);
        return 0;
    case 2:
        func_b06_80171B1C(p, b, c, p);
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
   func_b06_8017140C. 37 words, 0 differing, on the first compile -- no
   alternative spelling was measured, so nothing here is claimed to be
   load-bearing beyond the `(s16)' cast on func_800AD9B4, which the twin's
   own note measures at 38 differing when dropped. */
void func_b06_80172694(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    if (func_800AB1C0(p, b, c, d) != 0)
    {
        func_800AD594(d, 4);
        func_800A4ACC(d);
        if ((s16)func_800AD9B4(c, d) <= 0)
        {
            return;
        }
        *(void **)(p + 0x8C) = func_b06_8017140C;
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
void func_b06_80172728(u8 *p, void *b, void *c, void *d)
{
    if (func_800AB378() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        }
    }
}

/* The four-state +0x9B machine in front of the shared func_800A2B04 /
   func_800AD594 / +0x8C-park / D_8008346C / func_800A4ACC / +0x6D tail.
   121 words, 0 differing, on the first compile.

   THE TWIN IS THE LANDED func_b41_80172650 (csrc/ovl_dng_b41.c), 121 words,
   SAME FRAME (addiu $sp, -0x20; $s0..$s2 + $ra) and the same statement for
   statement shape. Its facts, measured here:

   * The +0x6D ARM ORDER HOLDS -- `== 0' with the +0x46 mask as the FIRST arm.
     Written the other way round (`!= 0' with D_800E3DE8 first) it is 121
     words / 7 aligned differences, the inverted `bnez' and the whole
     D_800E3DE8 store block moved ahead of the mask.
   * Its state-2 compare being folded onto the dispatch's live `lbu' is
     b41's own quirk and does NOT arise here -- this copy's gate is a
     countdown against 0, so the literal never appears.

   TWO CONSTANT DELTAS AND ONE INVERTED COUNTER. The facing table is
   D_8017587C (b41: D_801748B8), the +0x8C park is func_b06_8017140C (b41:
   func_b41_80171058), func_800A56E0's argument is 0x804 (b41: 0x808), and
   the +0x96 counter runs the OTHER WAY: seeded to 9 on the state-1 else path
   and DECREMENTED in state 2, where b41 seeds 0 and increments. That is why
   the test is `(... -= 1) <= 0' reaching `sll 16'/`bgtz' with no `sra',
   against b41's `sll'/`sra'/`bne'.

   MEASURED AND FREE, so NOT the reason this lands: splitting the countdown
   into `*(s16 *)(p + 0x96) -= 1;' followed by a separate
   `if (*(s16 *)(p + 0x96) <= 0)' is also 121 words / 0 differing. The
   compact form is kept only because it is the twin's.

   NO NEW bank-local DECLARATIONS -- D_8017587C, D_80083228, func_80047784,
   func_800AD594, func_800A4ACC and func_b06_8017140C were all already in
   this unit, the last of them brought in by func_b06_8017140C above. */
void func_b06_8017278C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        p[0x9B] = 1;
    case 1:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            p[0x9B] = 3;
            *(u16 *)(c + 0x14) |= 0x6000;
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            return;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(u8 **)(c + 0x2C) = D_8017587C;
        func_80047784(c, D_8017587C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 9;
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(s16 *)(p + 0x96) -= 1) <= 0)
        {
            func_800A56E0(0x804);
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            p[0x9B] += 1;
        }
        return;
    case 3:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        func_800A2B04(b, c[0x24], c[0x25]);
        func_800AD594(d, 0x100);
        *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        D_8008346C = 0;
        func_800A4ACC(d);
        if (*(s8 *)(d + 0x6D) == 0)
        {
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        else
        {
            D_800E3DE8 = d - 0x20;
        }
        return;
    }
}

/* The actor's +0x9B state machine for the three-slot carry: state 0 picks the
   slot triple out of (d + 0x46) & 0x3FFF, raises +0x98's 0x1000 and hands it to
   func_800A94A0, state 1 waits on func_8003F270, state 2 runs the +0x96
   countdown and the D_b06_8017586C facing table, then re-installs
   func_b06_8017140C.  280 words, 0 differing on the first compile.

   THIS FUNCTION OWNS jtbl_b06_80170838, the 7-entry table at 0x80170838
   (rodata offset 0x30) for state 0's FIRST switch -- cases 1,2,3,5,6,7 over
   the 0x3FFF field, with case 4 sharing the `default' arm's label.  The second
   switch (the (d + 0x1C) & 0x2000 `else') has only three cases and compiles to
   a compare chain, so this unit gets one new table here and not two.  A zero
   padding word follows it in the ROM.

   TWIN: the landed func_b26_80172870 (csrc/ovl_dng_b26.c, 301 words, dngtwin
   0.936).  dngtwin ranked func_b41_80172834 equal-first, but b26 was taken on
   the PROLOGUE: b26's save ORDER is this body's exactly (s3,s4,s2,s1,s5,ra,s0
   with a0->$s3, a1->$s4, a2->$s2, a3->$s1, k in $s5) while b41's and b16's are
   a0->$s5, a1->$s3, a3->$s0.  The frames differ -- -0x38 here against b26's
   -0x40 -- and the eight bytes are b26's dead `SVECTOR t', which this copy has
   not got.

   ALL EIGHT OF THE TWIN'S PRICED SPELLINGS HELD, AND SEVEN OF THEM TO THE
   DIGIT, ACROSS THE FRAME MISMATCH -- they are all SELECTION facts:

   | spelling                                   | words | aligned diffs | b26 |
   | as written below                           |  280  |      0        |  0  |
   | `s32 k'                                    |  279  |      7        |  7  |
   | `u32 k'                                    |  279  |      7        |  7  |
   | `u8 k'                                     |  280  |      1        |  1  |
   | `s8 k'                                     |  280  |      0        |  0  |
   | `k > 0' instead of `k != 0'                |  280  |      1        |  1  |
   | inner three-case switch written 1, 2, 3    |  282  |     10        | 10  |
   | `D_8008346C = 0' after the 0xA6 decrement  |  281  |      9        |  9  |
   | the D_8006DE24 record indexed inline       |  280  |      1        |  1  |

   The 301 -> 280 is STATEMENTS, not references: b26's dead `SVECTOR t' and its
   three stores go, b26's big state-2 head (the +0x4 == 5 / 0x1000 gate, the
   0x96 = 32 reset and the n <= 0 arm) collapses to one `&&', and this copy adds
   `*(u16 *)(p + 0x98) |= 0x1000' before func_800A94A0 and `*(s16 *)(p + 0x96) =
   0xE' after func_800A56E0.

   TWO PLAUSIBLE SPELLINGS MEASURED AND FREE, so they are NOT why this lands:
   state 2's countdown gate split into two nested `if's instead of the one
   `&&' (280 / 0), and state 2's facing table read as the bare symbol
   `D_b06_8017586C[...]' instead of through `*(u8 **)(c + 0x2C)' (280 / 0 --
   cse reuses the just-stored pointer either way).  Also free: moving the
   `+0x98 |= 0x1000' into the func_800A94A0 call's own expression (280 / 0). */
void func_b06_80172970(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    Unk8006DE24 *tbl;
    u8 *g;
    u8 *e;
    u8 *m;
    u8 *q;
    u8 *g2;
    s16 k;
    s32 i;
    s32 x;
    s32 y;
    s16 n;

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
                    *(s32 *)(d + 0x60) = func_800A05A4(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A), 0x10);
                    x = *(s8 *)(d + 0x72);
                    y = *(s8 *)(d + 0x73);
                    d[0x72] = __builtin_abs(x);
                    d[0x73] = __builtin_abs(y);
                }
            }
            *(u16 *)(p + 0x98) |= 0x1000;
            if (func_800A94A0(d, g, k, p + 0x98) == 0)
            {
                break;
            }
            *(u16 *)(c + 0x14) &= 0xF7FF;
            func_800A56E0(0x703);
            *(s16 *)(p + 0x96) = 0xE;
            p[0x9B]++;
        }
        else
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            D_8008346C = 0;
            *(u16 *)(D_800814A8 + 0xA6) -= 1;
            func_800A4ACC(d);
            d[0x6D] -= 1;
            *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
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
        p[0x9B]++;
    case 2:
        if ((s16)(--*(u16 *)(p + 0x96)) > 0 && (*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        *(u16 *)(p + 0x98) |= 0x80;
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        if (*(u8 **)(c + 0x2C) != D_b06_8017586C)
        {
            *(u8 **)(c + 0x2C) = D_b06_8017586C;
            func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        g2 = (u8 *)&D_80083460;
        if (*(s32 *)(g2 + 0xC) != 0)
        {
            break;
        }
        *(u16 *)(g2 + 0xA) -= 1;
        *(u16 *)(c + 0x14) &= 0xF7FF;
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
        func_800A4ACC(d);
        if (*(s8 *)(d + 0x6D) > 0)
        {
            d[0x6D] = d[0x6D] - 1;
        }
        d[0x73] = 0;
        d[0x72] = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A56E0(0xB4);
        break;
    }
}

/* The banked three-state lunge switched on the actor's +0x9B, the relinked
   twin of the resident overlay's func_800B2CA0 by way of the landed
   func_b43_80172E8C (csrc/ovl_dng_b43.c), 193 words. 206 words,
   0 differing, on the first compile.

   SAME FRAME (addiu $sp, -0x28; $s0..$s4 + $ra) BUT THE SAVE ORDER IS NOT
   THE SAME: this copy keeps d in $s4 and the facing index in $s3 where b43
   has them the other way round, so it writes `sw $s4' before `sw $ra' and
   `sw $s3' after. That resolved itself from the plain C -- no device -- and
   it is worth knowing which spellings DISTURB it, below.

   b43's ONE FOUGHT-FOR FACT -- case 2's EMBEDDED ASSIGNMENT -- HOLDS HERE,
   at the same prices it recorded:

   | spelling of case 2's two eases                       | words | aligned |
   | as written below: `(x = ...)' inside, then `>> 1'    |  206  |    0    |
   | `x = ...;' as its own statement first                |  206  |    7    |
   | no local at all                                      |  204  |   20    |

   The 7 is b43's 7 and it is the same row: the `lbu' of c + 0x24 evaluated
   after the `lh' of b + 0x2. The no-local form loses the two words the
   embedded assignment buys by stopping fold-const, and it also INVERTS THE
   $s3/$s4 ASSIGNMENT -- its first difference is `sw $s3, 0x1C($sp)' against
   the target's `sw $s4, 0x20($sp)' -- which is why 20 here against b43's 8.

   TWO SHAPE DELTAS OF THIS COPY'S OWN, both measured:

   (1) CASE 2 EASES AGAIN BY A HALF after the two assignments:
   `b->unk_0C += b->unk_0C >> 1; b->unk_10 += b->unk_10 >> 1;' -- seven of
   the thirteen extra words, with the unk_0C reload hoisted into the second
   assignment's `sll'/`sra' pair. `>> 1' IS NOT `/ 2' HERE: written
   `+ (b->unk_0C / 2)' it is 211 words / 15 aligned differences, all of them
   the signed-division correction and the reload it displaces.

   (2) THE TWO d[0x28] == 0 ARMS ARE NO LONGER ONE BLOCK. b43 reaches one
   shared func_800AAA54 call from both states with one table; here state 0
   passes D_b06_8017586C and state 1 passes D_8017588C and ALSO zeroes
   p[0x9B] first, so the two arms are written out separately and jump2 folds
   only the three zero-stores and the `jal'. `p[0x9B] = 0;' MUST COME BEFORE
   those zero-stores: moved after them it is 211 words / 14 aligned
   differences, because the cross-join no longer reaches the shared tail.

   The relink is D_80173FC8 -> two tables and
   func_b43_80170F68 -> func_b06_8017140C, which was already in this unit. */
void func_b06_80172DD0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    s32 k;
    s32 t;
    s32 x;
    s32 y;

    k = (*(u16 *)(d + 0x6A) >> 9) & 7;
    switch (p[0x9B])
    {
    case 0:
        func_800AD4D0(d);
        b->unk_0C = D_8006CCD8[k] << 18;
        b->unk_10 = D_8006CCE8[k] << 18;
        p[0x9B]++;
        if (d[0x28] == 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800AAA54(p, b, c, D_b06_8017586C);
            return;
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] = 2;
            return;
        }
        t = -1;
        if ((*(s32 *)(d + 0x1C) & 0x228) != 0)
        {
            t = 8;
        }
        *(s16 *)(p + 0x96) = t;
        b->unk_0C -= b->unk_0C / 4;
        b->unk_10 -= b->unk_10 / 4;
        /* fallthrough */
    case 1:
        b->unk_0C -= D_8006CCD8[k] << 14;
        b->unk_10 -= D_8006CCE8[k] << 14;
        if (*(s16 *)(p + 0x96) > 0)
        {
            *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;
        }
        else if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
        }
        if (*(s16 *)(p + 0x96) != 0)
        {
            return;
        }
        if (d[0x28] == 0)
        {
            p[0x9B] = 0;
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800AAA54(p, b, c, D_8017588C);
            return;
        }
        *(s16 *)(p + 0x96) = 8;
        p[0x9B]++;
        break;
    case 2:
        if (*(s16 *)(p + 0x96) != 0)
        {
            b->unk_0C = (((c[0x24] << 6) - (x = *(s16 *)((u8 *)b + 0x2) - 0x20)) << 15) >> 1;
            b->unk_10 = (((c[0x25] << 6) - (y = *(s16 *)((u8 *)b + 0x6) - 0x20)) << 15) >> 1;
            b->unk_0C += b->unk_0C >> 1;
            b->unk_10 += b->unk_10 >> 1;
        }
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) - 1;
        if (*(s16 *)(p + 0x96) > 0)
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
        *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        break;
    }
}

/* The banked room script's four-state actor step for the sub-slot swarm,
   state index at +0x9B: state 0 waits on the D_8008346A gate and falls
   straight through into state 1, which may run the func_800ACF88 arm, cues
   func_800A56E0(0x805), dresses the slot to 0x60 / 0xC, drops p + 0x98's
   0x2000 and then, for each of the +0x9E sub-nodes in the +0xA4 pointer array
   func_b06_8017087C filled, re-dresses every one of that sub-node's +0x2
   sub-renderables to facing 0x23 with the colour 0xFFFFFF; state 2 fades the
   same sub-renderables' +0x14 colour by 0x101010 a frame and, once the last
   sub-node's +0x1C shows 0x6000, points the slot's +0x2C at the bank-local
   D_8017588C facing table, re-dresses from it and arms +0x96 at 0x80; state 3
   bleeds +0x96 out through the slot's +0xC/+0xD/+0xE grey, and when that grey
   reaches 0 releases D_80083460's +0x10 claim and tears the actor down.
   201 words, 0 differing.  1 member (dngfam.py).

   DONOR: the landed func_b12_801732EC (csrc/ovl_dng_b12.c, 202 words), found
   by dngcallee.py at 11 of 12 symbols -- the only function at that tier, with
   a clean gap to 10/12.  dngtwin --unit found NO carved sibling at 0.70 for
   this stub at all, so dngcallee is the whole reason this body exists; that
   is the eleventh unit on which it has beaten dngtwin.  Its four-state
   skeleton, its dispatch shape (beq 1 / slti 2 / beqz 0 / beq 2 / beq 3) and
   its whole state-3 teardown carried verbatim.  FRAMES DIFFER COMPLETELY --
   the donor is -0x20 with four saves, this body is -0x30 with eight -- so
   only its SELECTION facts were taken and nothing of its allocation.  The
   two nested sub-node loops have no analogue in the donor and came instead
   from func_b06_8017087C, the SPAWNER 1300 lines up in this same file, which
   builds exactly the +0xA4 array and the 0x30-byte sub-renderables this body
   walks: the `*(u8 **)(p + 0xA4) + 0x20' idiom and `q + (j * 0x30 + 8)' are
   its spellings, and no offset in either loop needed guessing.

   (1) `q = NULL' BEFORE THE SWITCH IS LOAD-BEARING, AND IT IS WHAT STATE 2's
   LOOP GUARD COMPARES.  The target's state-2 guard is `slt $v0, $s2, $v0'
   against a callee-saved register holding 0 from the prologue, not the `blez'
   state 1 has.  Deleting `q = NULL;' is 199 words / 8 aligned rows and the
   residue names the cause outright: the guard collapses to `blez'.  The
   mechanism is that a cse basic block ends at a CODE_LABEL (cse.c:8086), so
   the switch's case labels stop cse propagating the function-level zero into
   case 2's guard -- it has to materialise a register -- while inside state 1
   the `i = 0' and the guard are in ONE block and cse folds it to the literal.
   `q' is also the local the loop assigns and the +0x1C read after the loop
   consumes, so one pseudo spans prologue-to-after-the-loop; that is why the
   compared register and the loop's own counter are DIFFERENT registers, which
   reads as an allocation fault and is not one.

   (2) THE THREE GREY BYTES ARE ONE CHAINED ASSIGNMENT, AND ITS DIRECTION IS
   BACKWARDS FROM THE EMITTED ORDER.  `c[0xC] = c[0xD] = c[0xE] = p[0x96];'
   emits `sb 0xE' / `sb 0xD' / `sb 0xC' -- innermost assignment first -- which
   is the target.  Written the other way round, `c[0xE] = c[0xD] = c[0xC] =',
   it is 201 / 4.  Three SEPARATE statements are 205 words / 6, because a
   store through `c' invalidates cse's entry for `p + 0x96' and each
   statement reloads it: the chain is what makes the single `lbu' legal.

   (3) THE +0xA4 WALK MUST BE INDEXED, NOT A CURSOR.  `*(u8 **)(p + 0xA4 +
   i * 4)' lets loop.c strength-reduce the address into a giv whose
   initialisation is emitted AFTER the invariants it hoists into the same
   preheader; an explicit `s = p; ... s += 4;' puts `s = p' BEFORE the hoisted
   0xFFFFFF and is 201 / 2, with the counter and the cursor also exchanging
   $s3 and $s4.

   (4) STATE 2's `i = 0' GOES BEFORE ITS GUARD, NOT INSIDE IT.  Inside the
   `if' the guard's `beqz' delay slot comes out as a `nop' and the body is
   202 words / 4; before the guard, reorg takes the `i = 0' down into that
   slot, which is the target's `addu $s3, $zero, $zero'.

   MEASURED AND FREE FROM THE FINISHED BODY, so NOT why this lands (201 / 0
   either way): state 2's guard written `if ((s32)q < *(s16 *)(p + 0x9E))'
   instead of `if (i < ...)' -- cse puts `q' and `i' in one equivalence class
   once both are 0, so canon_reg substitutes the same register for either
   spelling and `i' is the better C.  Note this is a NOT-MEASURABLE rather
   than a free: the two spellings are indistinguishable to the compiler, not
   equally good.

   NOT RE-MEASURED, because two already-landed bodies in this file carry the
   couple verbatim (func_b06_80173C34 and the block at +0x2C below it):
   `*(u8 **)(c + 0x2C) = D_8017588C;' followed by
   `func_80047784(c, D_8017588C[...], 0)' with the table named directly rather
   than read back through c + 0x2C.

   This function does NOT own a jump table: four cases is under gcc 2.7.2's
   case_values_threshold, so the dispatch is the balanced compare chain the
   listing shows, and jtcheck reports 0 tables for this unit. */
void func_b06_80173108(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *q;
    u8 *e;
    u8 *g;
    s32 i;
    s32 j;

    q = NULL;
    switch (p[0x9B])
    {
    case 0:
        if (D_8008346A != 0)
        {
            return;
        }
        p[0x9B] = 1;
        /* fallthrough */
    case 1:
        if (*(s32 *)(d + 0x14) & 0x4000)
        {
            if ((*(s32 *)(d + 0x14) & 0x20000000) == 0)
            {
                func_800ACF88(d);
            }
        }
        func_800A56E0(0x805);
        i = 0;
        *(s16 *)(c + 0x10) = 0x60;
        *(u16 *)(c + 0x14) |= 0xC;
        *(u16 *)(p + 0x98) &= 0xDFFF;
        if (i < *(s16 *)(p + 0x9E))
        {
            do
            {
                q = *(u8 **)(p + 0xA4 + i * 4) + 0x20;
                j = 0;
                if (j < *(s16 *)(q + 0x2))
                {
                    do
                    {
                        e = q + (j * 0x30 + 8);
                        *(s32 *)(e + 0xC) = 0xFFFFFF;
                        func_80047784(e, 0x23, 0);
                        j++;
                    } while (j < *(s16 *)(q + 0x2));
                }
            } while (++i < *(s16 *)(p + 0x9E));
        }
        p[0x9B] += 1;
        return;
    case 2:
        i = 0;
        if (i < *(s16 *)(p + 0x9E))
        {
            do
            {
                q = *(u8 **)(p + 0xA4 + i * 4) + 0x20;
                j = 0;
                if (j < *(s16 *)(q + 0x2))
                {
                    do
                    {
                        *(s32 *)(q + (j * 0x30 + 0x14)) += -0x101010;
                        j++;
                    } while (j < *(s16 *)(q + 0x2));
                }
            } while (++i < *(s16 *)(p + 0x9E));
        }
        if ((*(u16 *)(q + 0x1C) & 0x6000) == 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_8017588C;
        func_80047784(c, D_8017588C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0x80;
        p[0x9B] += 1;
        return;
    case 3:
        *(s32 *)(d + 0x1C) |= 0x10000000;
        c[0xC] = c[0xD] = c[0xE] = p[0x96];
        *(u16 *)(p + 0x96) -= 0x10;
        if (c[0xC] == 0)
        {
            g = (u8 *)&D_80083460;
            if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
            {
                *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
            }
            func_800A2FE0(d);
            func_800A32A4(d);
            func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            func_8009A028(d);
            *(u16 *)(d - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        return;
    }
}

/* A one-call forwarder with a tail store: func_800AB538 takes this
   function's own incoming $a0..$a3 untouched and p + 0xA2 is cleared after
   it returns. The empty-paren `s32 func_800AB538();' declaration already in
   this unit is what allows the argument-free call -- func_800AB538's landed
   definition is K&R with four parameters
   (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in the project
   disagrees with it. 11 words, 0 differing, on the first compile.
   THIS COPY'S OWN CONSTANT: 0xa2 -> 0xb6.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b06_8017342C(u8 *p)
{
    func_800AB538();
    *(s16 *)(p + 0xb6) = 0;
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB778's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b06_80173458(void)
{
    func_800AB778();
}

/* 14 words, 0 differing. */
void func_b06_80173478(u8 *p)
{
    if (func_800ABDBC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}

/* The banked room script's three-state tail of the handler installed at
   p + 0x8C: state 0 re-dresses the renderable from the D_80175894 facing
   table, state 1 is the long refusal chain with the dress/flag/bump tail
   written out TWICE, state 2 hands the actor back to func_b06_8017140C.
   268 words, 0 differing, ON THE FIRST COMPILE. 1 member (dngfam.py).
   It owns no jump table.

   THE TWIN IS THE LANDED func_b41_801730B4 (csrc/ovl_dng_b41.c, 267 words,
   dngtwin 0.998) AND NOT THIS UNIT'S OWN func_b06_801738E0 forty words
   below, which opens state 1 with the d[0x25] test this listing opens with
   func_80042900. Frames and alias splits agree with b41 exactly: -0x28,
   {s0,s1,s2,s3,s4,ra}, a0->$s2, a1->$s3, a2->$s1, a3->$s0.

   Deltas from b41, read off the listing: ONE facing table, D_80175894, at
   all THREE dress sites where b41 has two (D_801748E0 and D_801748E8);
   state 0 carries an extra `*(s16 *)(p + 0x96) = 0' before the counter step,
   which is the one word by which 268 exceeds b41's 267; the 0x80000 arm's two
   clears are p + 0xB6 and p + 0xB8 for b41's p + 0xA6 and p + 0xB2; and the
   bank-local hand-over is func_b06_80173C34.

   PRICED HERE, BOTH SPELLINGS, aligndiff.py (b41's own figure in brackets):

     as written below                                    268 words /  0
     `*(s16 *)(p + 0x96) = 0' AFTER the 0xA decrement    269 words /  8   [--]
     the first func_80042900 test without its (s16)      267 words /  3   [3]
     the 0x80000 arm's p + 0xB6 clear BEFORE the
       p + 0x92 step rather than after it                265 words / 12   [12]
     ONE SHARED local for the two state-1 dress sites    268 words / 30   [28]
     `p[0x9B] += 1' reached by ONE `goto bump' instead
       of written out at all three sites                 266 words / 33   [32]
     all five &D_80083460 pointer locals collapsed
       into one hoisted above the switch                 261 words / 35   [35]

   EVERY ONE OF b41's FIVE PRICED ROWS REPRODUCED -- three to the digit, two
   within two rows -- and the p + 0x96 row is this body's own, since b41 has
   no such statement. Nothing inverted.

   MEASURED AND FREE, so none of these is why this lands: ONE LOCAL PER DRESS
   SITE at all three sites (268 / 0, as on b41 -- on a three-site body naming
   the table directly and one local per site are indistinguishable and only
   the SHARING costs); the `*(s16 *)(d + 0x64) != 0 && func_800AA6B4(...)'
   pair split into two nested `if's (268 / 0); the `v' local dropped and both
   d + 0x1C tests written inline (268 / 0). And state 2's gate arms the other
   way round is 268 / 0, which is NOT MEASURABLE rather than free: that gate's
   `== 0' arm is a bare `return', so the two spellings are one program. */
void func_b06_801734B0(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
            return;
        }
        *(u8 **)(c + 0x2C) = D_80175894;
        func_80047784(c, D_80175894[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0;
        h = (u8 *)&D_80083460;
        *(u16 *)(h + 0xA) -= 1;
        p[0x9B] += 1;
        return;
    case 1:
        if ((s16)func_80042900((s8 *)d, 1) == 0)
        {
            *(u8 **)(c + 0x2C) = D_80175894;
            func_80047784(c, D_80175894[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s32 *)(d + 0x1C) |= 0x40000;
            if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s32 *)(d + 0x1C) &= ~0x200;
                *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
                return;
            }
            k = (u8 *)&D_80083460;
            *(u16 *)(k + 0xA) += 1;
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
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xB6);
            *(s16 *)(p + 0xB6) = 0;
            *(s16 *)(p + 0xB8) = 0;
            func_b06_80173C34(p, (u8 *)b, c, d);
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
        *(u8 **)(c + 0x2C) = D_80175894;
        func_80047784(c, D_80175894[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s32 *)(d + 0x1C) |= 0x40000;
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s32 *)(d + 0x1C) &= ~0x200;
            *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
            return;
        }
        k2 = (u8 *)&D_80083460;
        *(u16 *)(k2 + 0xA) += 1;
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        m = (u8 *)&D_80083460;
        *(u16 *)(m + 0xA) -= 1;
        *(s32 *)(d + 0x1C) &= ~0x200;
        *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        return;
    }
}

/* The banked room script's three-state tail of the handler installed at
   p + 0x8C, switching on the state index at p + 0x9B: state 0 re-dresses the
   renderable from the D_80175894 facing table, state 1 is the long refusal
   chain, state 2 hands the actor back to func_b06_8017140C. The landed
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
   func_800AA888 and the bank-local func_b06_80173C34 -- p + 0x92 reduced by
   p + 0xA2 as halfwords (both reads `lhu', so both are unsigned), then
   p + 0xA2 and p + 0x9E cleared. p + 0x92 is READ BEFORE p + 0xA2 IS
   CLEARED in the listing, which is the order the three statements are
   written in. 213 words, 0 differing, on the first compile; the six-word
   block and the `~8' account for the 213 against the twin's 207.
   THIS COPY'S OWN CONSTANT: 0xa2 -> 0xb6 at 2 sites, 0x9e -> 0xb8, -0x9 -> -0x209 (as ~0x8 -> ~0x208).
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b06_801738E0(u8 *p, UnkVec *b, u8 *c, u8 *d)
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
        *(u8 **)(c + 0x2C) = D_80175894;
        func_80047784(c, D_80175894[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        goto bump;
    case 1:
        if (d[0x25] != 0)
        {
            *(u8 **)(c + 0x2C) = D_8017588C;
            func_80047784(c, D_8017588C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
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
            *(u16 *)(p + 0x92) -= *(u16 *)(p + 0xb6);
            *(s16 *)(p + 0xb6) = 0;
            *(s16 *)(p + 0xb8) = 0;
            func_b06_80173C34(p, (u8 *)b, c, d);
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
        *(u8 **)(c + 0x2C) = D_8017588C;
        func_80047784(c, D_8017588C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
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
        *(s32 *)(d + 0x1C) &= ~520;
        *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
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
   call emits the bare `jal` either way); hoisting D_b06_8017586C into a local as
   ovl_dungeon_800B348C.c does; splitting the `&&` into nested `if`s; reading
   the +0x1C flag word as `u32` instead of `s32`. */
void func_b06_80173C34(u8 *p, u8 *b, u8 *c, u8 *d)
{
    if (func_800AC82C() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        }
    }
    else if (*(u8 **)(c + 0x2C) == D_80175894 && (*(s32 *)(d + 0x1C) & 0x208) == 0)
    {
        *(u8 **)(c + 0x2C) = D_b06_8017586C;
        func_80047784(c, D_b06_8017586C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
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
void func_b06_80173CFC(u8 *p, void *b, void *c, void *d)
{
    if (func_800AC010() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b06_8017140C;
        }
    }
}

/* 14 words, 0 differing. */
void func_b06_80173D60(u8 *p)
{
    if (func_800AC480(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}

/* 14 words, 0 differing. */
void func_b06_80173D98(u8 *p)
{
    if (func_800AC5C8(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}

/* 14 words, 0 differing. */
void func_b06_80173DD0(u8 *p)
{
    if (func_800ACE34(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}

/* The node walk, the relinked twin of the resident overlay's func_800ADBCC
   (csrc/ovl_dungeon_800A4B88.c): walk the second list off p - 8, park a
   halfword in the scratchpad each turn and call func_800453E0 for every slot
   whose +0x14 does not carry 0x80. 35 words, 0 differing, first compile.

   THE RELINK IS THE SCRATCHPAD VALUE. func_800ADBCC parks the record's own
   `*(s16 *)(p + 0x8)'; this copy parks the bank-local s16 D_8017591C, whose
   `lui' is hoisted out of the loop while the `lh' stays inside it -- that is
   the whole of the three-word difference from the twin.

   Both of the twin's load-bearing spellings were kept and still are: the
   scratchpad goes through a POINTER LOCAL (as an absolute `*(s32 *)0x1F80013C'
   it is the assembler's `lui $at'/`sw' macro, which cannot leave the loop),
   and the slot stays a `u8 *' rather than a struct pointer so its +0x14 read
   is not MEM_IN_STRUCT_P and sched1 leaves the load-delay `nop's alone. */
s32 func_b06_80173E08(u8 *p, UnkVec *v, u8 *s)
{
    UnkNode *n;
    u8 *sp;

    sp = (u8 *)0x1F800000;
    for (;;)
    {
        *(s32 *)(sp + 0x13C) = D_8017591C;
        if (!(*(u16 *)(s + 0x14) & 0x80))
        {
            func_800453E0(p, v, s, *(s16 *)(s + 0x6));
        }
        n = *(UnkNode **)(p - 8);
        if (n == NULL)
        {
            return 0;
        }
        p = (u8 *)n + 0x20;
        v = n->unk_08;
        s = (u8 *)n->unk_0C;
    }
}

/* One semi-transparent 1x1 tile and one DR_MODE per node of the tag chain,
   projected through the 0x1F800000 scratchpad, with the tile's colour word
   copied off the payload at +0x8 and then faded: each of the three bytes is
   scaled by the payload's s16 life counter at +0x32 over 0x100. The twin is
   csrc/ovl_dungeon_800D50FC.c's func_800D5AC0 (120 words, resident), which is
   this function without the fade; the relink moves every scratchpad slot down
   by 4 -- the input SVECTOR to +0x00, the OT cursor to +0x18, the OT base to
   +0x20, RotTransPers' two out-parameters to +0x90/+0x94 and the OT index to
   +0xC0 -- so the struct is this unit's own, and the input vector is the
   scratchpad base itself, which is why $a0 is a bare register copy.

   THE FADE REPLACES THE TWIN'S DEAD setRGB0 ECHO. func_800D5AC0 needs
   setRGB0(t, t->r0, t->g0, t->b0) to keep three loads whose stores cse
   strips; here the three lbu/mult/sb runs are the real work and the echo must
   NOT be written -- added in front of the tag setup it is 151 words and 76
   differing.

   `/ 0x100' AND NOT `>> 8': the bgez/addiu 0xFF pair ahead of each sra is the
   signed division's correction, and `>> 8' drops it -- 139 words, 102
   differing.

   THE SCALE FACTOR IS RE-READ AT ALL THREE CHANNELS. A local for
   *(s16 *)(p + 0x32) is 145 words and 109 differing; the target has three
   separate `lh 0x32($s3)'.

   Three orderings, every one re-measured here rather than taken from the
   twin: the colour word and its three scalings come BEFORE the tag setup
   (setTile1 first is 147 words and 111 differing); `sp->unk_18' is assigned
   BEFORE `sp->unk_20' even though the target STORES them the other way round
   (swapped, 11 differing, against the twin's 20 for the same pair); and
   `p = (u8 *)n + 0x20;' comes before `v = n->unk_08;' (swapped, 17
   differing, against the twin's 4).

   setTile1(t) plus setSemiTrans(t, 1) is the whole `sb 2, 0x3' /
   `sb 0x6A, 0x7' pair: cse folds the getcode back to the 0x68 setTile1 just
   stored and drops the dead store. `(SVECTOR *)&sp->unk_00' written for
   `(SVECTOR *)sp' is a tie at 0.

   148 words, 0 differing. raw 7 == relocdump's 7, none on a function symbol:
   1 HI16 + 2 LO16 on D_80083160, R_MIPS_26 on RotTransPers, GetTPage and
   func_80067F20, and one on .text for the loop's own backward `j'. The
   +0x90/+0x94 addresses that splat auto-names D_1F800090/D_1F800094 carry no
   relocation on this side and come out byte-identical, so seqcheck counts one
   extra entry in the target and reports seq=FAIL on that bookkeeping alone. */
s32 func_b06_80173E94(u8 *p, UnkVec *v)
{
    UnkDng73E94SP *sp = (UnkDng73E94SP *)0x1F800000;
    Unk80083160 *g = &D_80083160;
    UnkNode *n;
    TILE_1 *t;
    DR_MODE *dm;

    sp->unk_18 = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    sp->unk_20 = D_80083160.unk_00 + 0xB0;
    while (1)
    {
        sp->unk_00 = *(u16 *)((u8 *)v + 0x2);
        sp->unk_02 = *(u16 *)((u8 *)v + 0x6);
        sp->unk_04 = *(u16 *)((u8 *)v + 0xA);
        t = (TILE_1 *)sp->unk_18;
        sp->unk_18 = (u8 *)(t + 1);
        sp->unk_C0 = RotTransPers((SVECTOR *)sp, (long *)&t->x0, (long *)&sp->unk_90, (long *)&sp->unk_94);
        if ((u32)sp->unk_C0 < 0x1E0)
        {
            *(u32 *)&t->r0 = *(u32 *)(p + 0x8);
            t->r0 = t->r0 * *(s16 *)(p + 0x32) / 0x100;
            t->g0 = t->g0 * *(s16 *)(p + 0x32) / 0x100;
            t->b0 = t->b0 * *(s16 *)(p + 0x32) / 0x100;
            setTile1(t);
            setSemiTrans(t, 1);
            addPrim(sp->unk_20 + sp->unk_C0 * 4, t);
            dm = (DR_MODE *)sp->unk_18;
            sp->unk_18 = (u8 *)(dm + 1);
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim(sp->unk_20 + sp->unk_C0 * 4, dm);
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
        v = n->unk_08;
    }
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)sp->unk_18;
    return 0;
}

/* The node's drift step: bleed the mover along the D_8006CCD8/D_8006CCE8
   direction pair at the slot's +0x14, scaled by its +0x32 countdown and
   shifted 7, with a fresh rand() & 0x7FFF jitter on each axis and a flat
   0xFFFE0000 climb less rand() & 0xFFF on the third; then drop +0x32 by 8 and,
   at zero OR when the view's +0x14 carries 0x8000, raise the redraw bit in
   the node's -0x2 and in D_800814A0. 76 words, 0 differing, first compile.
   1 copy (dngfam.py).

   NO TWIN -- dngtwin's best carved row is 0.888 to the STILL-STUBBED
   func_s01_80024448 and xsibs found nothing usable. The body came out of the
   LANDED PARTIAL: func_s69_80024B00 (csrc/ovl_dng_s69.c, 78 words), found by
   grepping `D_8006CCD8[' over the landed side. Its three-axis bleed and its
   whole +0x30 countdown tail are this function's, at other offsets (0x36/0x30
   for 0x14/0x32) and shifted 11 rather than 7; what is new here is the three
   rand() terms, the `<< 7', and the SECOND arm of the gate.

   SPELLINGS MEASURED ON THIS BODY, since nothing above it was priced:

   LOAD-BEARING:
   * THE THIRD AXIS IS `+= 0xFFFE0000 - (rand() & 0xFFF)', not
     `= b->unk_08 - 0x20000 - (rand() & 0xFFF)'. The target materialises the
     whole constant with ONE `lui $a0, 0xFFFE0000' and reassociates to
     `(b->unk_08 + 0xFFFE0000) - r'; the 0x20000 form is 76 words / 5 aligned
     differences, a `lui $a0, 0x2' and a `subu' pair in place of it.
   * THE rand() TERM COMES SECOND IN EACH SUM: `(X << 7) + (rand() & 0x7FFF)'.
     Written `(rand() & 0x7FFF) + (X << 7)' it is 76 words / 4 aligned
     differences -- both `addu's with their operands exchanged, on both axes.
     The call is still evaluated FIRST either way; only the adds move.

   MEASURED AND FREE, so NEITHER is why this lands:
   * The countdown as two statements -- `*(u16 *)(p + 0x32) -= 8;' then
     `if (*(s16 *)(p + 0x32) <= 0 || ...)' -- is also 76 words / 0 differing.
     func_s69_80024B00 records the same thing for its own copy.
   * The two table reads as `*(s16 *)((u8 *)D_8006CCD8 + idx * 2)' rather
     than array subscripts: also 76 words / 0 differing. Same again.

   Three parameters, not four: $a3 is never read, and c is used only for the
   gate's +0x14. func_80069EF8 is `rand' (splat/common_syms.txt), so it needs
   no declaration, and D_8006CCD8, D_8006CCE8 and D_800814A0 were all already
   in this unit. */
void func_b06_801740E4(u8 *p, UnkVec *b, u8 *c)
{
    b->unk_00 += ((D_8006CCD8[*(s16 *)(p + 0x14)] * *(s16 *)(p + 0x32)) << 7) + (rand() & 0x7FFF);
    b->unk_04 += ((D_8006CCE8[*(s16 *)(p + 0x14)] * *(s16 *)(p + 0x32)) << 7) + (rand() & 0x7FFF);
    b->unk_08 += 0xFFFE0000 - (rand() & 0xFFF);
    if ((s16)(*(u16 *)(p + 0x32) -= 8) <= 0 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* A 0x211 spawner: seed the new node's mover from the parent `a`'s, jitter
   each axis by a fresh rand() & 0x1F and the caller's own offset
   less 0x10, then park func_b06_801740E4 as the step and
   func_b06_80173E94 as the draw, with `b` at the payload's +0x14, `d` at
   +0x32 and `c` at +0x8.  72 words, 0 differing.  The twin is
   csrc/ovl_dungeon_800D50FC.c's func_800D6AD4 -- the same 0x211 spawner
   without the jitter.

   THE THREE STACK OFFSETS ARE `s16` AND THE SUBTRACTION WEARS AN `(s16)`
   CAST, and both halves of that are load-bearing:

   * `s32 dx/dy/dz` is 66 words and 71 differing.  An `s32` stack parameter
     keeps its incoming MEM as its rtl and is rematerialised with a
     `lw 0x48($sp)` at its single use; the promoted `s16` goes through a
     pseudo, which register allocation then parks in $s2/$s3/$s4.  The six
     missing words are those three registers' save/restore pairs.  (Same
     mechanism, opposite sign, as func_800D6AD4's own note.)
   * `s16` with a bare `(dx - 0x10)` is 74 words and 20 aligned differences:
     fold's associate step splits `(X + jitter) + (dx + -0x10)` into
     `(X + jitter + dx) + -0x10` and the `addiu` lands on the running sum
     instead of on the parameter.  The NOP_EXPR the cast leaves blocks that
     split, which is the whole of the remaining 20 rows -- with it the
     `andi` falls into the `lhu`'s load-delay slot and the destination's
     `lw 0x8($s0)` moves ahead of the first `addu` on its own. */
void func_b06_80174214(UnkNode *a, s16 b, u32 c, s16 d, s16 dx, s16 dy, s16 dz)
{
    UnkNode *n;
    u8 *p;

    n = func_8003FD64(0x211, a);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b06_801740E4;
        *(s16 *)((u8 *)n->unk_08 + 0x2) =
            *(u16 *)((u8 *)a->unk_08 + 0x2) + (rand() & 0x1F) + (s16)(dx - 0x10);
        *(s16 *)((u8 *)n->unk_08 + 0x6) =
            *(u16 *)((u8 *)a->unk_08 + 0x6) + (rand() & 0x1F) + (s16)(dy - 0x10);
        *(s16 *)((u8 *)n->unk_08 + 0xA) =
            *(u16 *)((u8 *)a->unk_08 + 0xA) + (rand() & 0x1F) + (s16)(dz - 0x10);
        p = (u8 *)n + 0x20;
        *(s16 *)(p + 0x14) = b;
        *(s16 *)(p + 0x32) = d;
        func_8004491C(n, (u32)func_b06_80173E94);
        *(u32 *)(p + 0x8) = c;
    }
}

/* One gouraud-textured billboard quad per tag-chain node: compose the slot's
   rotation with the camera matrix in the 0x1F800000 scratchpad, RotAverage4
   the four SVECTORs taken off the payload's +0x64..+0x7B into the POLY_GT4 at
   the +0x8D0 cursor, and -- when the OT index is in range and at least one
   corner is on screen -- build its UV/CLUT/TPAGE words out of the slot's own
   +0x10/+0x12 overrides and hang the quad on the OT row.  0x34 bytes of
   cursor, which is what a POLY_GT4 costs.  346 words, 0 differing.

   The twin is csrc/ovl_dungeon_800D50FC.c's func_800D6170 (400 words, the
   ladder strip): same signature, same scratchpad layout, same
   PushMatrix/RotMatrix/ReadRotMatrix/CompMatrix/ScaleMatrix/SetTransMatrix/
   SetRotMatrix chain, same `- d - 6`, and the same four on-screen tests.
   Two of its three spelling facts hold here and were re-measured:

   * THE SCALE VECTOR IS ONE CHAINED ASSIGNMENT, which emits +0x3C, +0x38,
     +0x34 in that order.
   * THE FOUR ON-SCREEN TESTS ARE `|`, NOT `||` -- each `or` sits in the next
     term's branch delay slot.

   AND ONE OF THEM IS INVERTED: `&m` DOES *NOT* GO THROUGH A POINTER LOCAL
   here.  func_800D6170 needs `MATRIX *mp = &m;` for its 400th word; this
   function has no loop, the two `addiu $a0, $sp, 0x28` are what the target
   has, and a pointer local would make them a single $s register copy.  Write
   `ReadRotMatrix(&m); CompMatrix(&m, ...)` directly.  (The twin's `q[4]`
   declaration order does not arise -- `m` is the only stack local, so it
   sits at $sp+0x28 above RotAverage4's six-word outgoing argument area.)

   THE UV SCALARS ARE SET ARM B'S WAY AND ARITHMETIC'D ARM A'S WAY.  The four
   `sw` of e[8..0xB] into +0x0C/+0x10/+0x14/+0x18 are
   csrc/ovl_dungeon_800B45E0.c func_800B51C8's SECOND arm (straight stores,
   no pre-correction), while the `+=` / `& 0x100` / `<<= 8` block inside the
   on-screen test is its FIRST arm; the +0x100 correction moved from before
   RotAverage4 to after it.  Both halves relink +4 from func_800B51C8's
   offsets, which is the same +4 the whole scratchpad carries.

   THE ONE THING FOUGHT FOR: `e = (u8 *)s->unk_08;` COMES BEFORE
   `sp->unk_28 = s->unk_14;`.  Written the other way round the body is 348
   words and 3 aligned differences -- both MEMs are MEM_IN_STRUCT_P and
   varying, so sched1 keeps the dependence, the `lw $s3, 0x8($s5)` cannot
   reach the `lhu 0x14($s5)`'s load-delay slot and a `nop` is emitted on each
   side of the store.  Reading `e` first puts the load where the target has
   it with no alias question to answer.  (docs/matching-levers.md, "A LOAD'S
   DELAY SLOT CROSSES A STORE ONLY WHEN *BOTH* POINTER-SIDE MEMs CARRY
   MEM_IN_STRUCT_P" -- here the exemption is unreachable, so the cure is
   source order rather than a spelling.)

   `u16 unk_28` AND NOT THE TWIN'S `s16`: this function reads the field back
   three times (`& 0x100`, `& 0x8`, `& 0x4`) and the target's loads are
   `lhu`.  The scratchpad is therefore this unit's own typedef.

   The two OT links are `addPrim` -- P_TAG bitfield stores, which a
   hand-written `|` cannot produce -- exactly as in the twin.

   raw 16 against the masked 0: 1 HI16 + 2 LO16 on D_80083160, R_MIPS_26 on
   the ten library calls, and three on .text for the clut/tpage blocks' own
   forward `j`s.  The ten 0x1F8000xx addresses carry no relocation on either
   side and come out byte-identical: cse replaces each one's `lui` with a
   copy of the $s2 that already holds 0x1F800000, which is the `move`/`ori`
   pair the listing shows. */
void func_b06_80174334(u8 *p, UnkVec *v, UnkSlot *s, s16 d)
{
    UnkDng74334SP *sp = (UnkDng74334SP *)0x1F800000;
    Unk80083160 *g;
    MATRIX m;
    u8 *q;
    u8 *e;
    u8 f;

    g = &D_80083160;
    sp->unk_24 = g->unk_00 + 0xB0;
    sp->unk_74.t[0] = *(s16 *)((u8 *)v + 0x2);
    sp->unk_74.t[1] = *(s16 *)((u8 *)v + 0x6);
    sp->unk_74.t[2] = *(s16 *)((u8 *)v + 0xA);
    s->unk_14 |= 0x8000;
    PushMatrix();
    sp->unk_34.vx = sp->unk_34.vy = sp->unk_34.vz = 0x2000;
    sp->unk_A4.vx = s->unk_16;
    sp->unk_A4.vz = s->unk_1A;
    sp->unk_A4.vy = s->unk_18;
    RotMatrix(&sp->unk_A4, &sp->unk_74);
    ReadRotMatrix(&m);
    CompMatrix(&m, &sp->unk_74, &sp->unk_54);
    ScaleMatrix(&sp->unk_54, &sp->unk_34);
    SetTransMatrix(&sp->unk_54);
    SetRotMatrix(&sp->unk_54);
    e = (u8 *)s->unk_08;
    sp->unk_28 = s->unk_14;
    sp->unk_0C.w = e[8];
    sp->unk_10.w = e[9];
    sp->unk_14.w = e[10];
    sp->unk_18.w = e[11];
    q = *(u8 **)(g->unk_00 + 0x8D0);
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)q + 0x34;
    sp->unk_B0[0].vx = *(u16 *)(p + 0x64);
    sp->unk_B0[1].vx = *(u16 *)(p + 0x6A);
    sp->unk_B0[2].vx = *(u16 *)(p + 0x70);
    sp->unk_B0[3].vx = *(u16 *)(p + 0x76);
    sp->unk_B0[0].vy = *(u16 *)(p + 0x66);
    sp->unk_B0[1].vy = *(u16 *)(p + 0x6C);
    sp->unk_B0[2].vy = *(u16 *)(p + 0x72);
    sp->unk_B0[3].vy = *(u16 *)(p + 0x78);
    sp->unk_B0[0].vz = *(u16 *)(p + 0x68);
    sp->unk_B0[1].vz = *(u16 *)(p + 0x6E);
    sp->unk_B0[2].vz = *(u16 *)(p + 0x74);
    sp->unk_B0[3].vz = *(u16 *)(p + 0x7A);
    sp->unk_100 = RotAverage4(&sp->unk_B0[0], &sp->unk_B0[1], &sp->unk_B0[2], &sp->unk_B0[3],
                              (long *)(q + 0x8), (long *)(q + 0x14), (long *)(q + 0x20),
                              (long *)(q + 0x2C), (long *)&sp->unk_D0, (long *)&sp->unk_D4) -
                  d - 6;
    if ((u32)sp->unk_100 < 0x1E0)
    {
        if (((u16)(*(u16 *)(q + 0x8) + 0x20) < 0x181 && (u16)(*(u16 *)(q + 0xA) + 0x20) < 0x121) |
            ((u16)(*(u16 *)(q + 0x14) + 0x20) < 0x181 && (u16)(*(u16 *)(q + 0x16) + 0x20) < 0x121) |
            ((u16)(*(u16 *)(q + 0x20) + 0x20) < 0x181 && (u16)(*(u16 *)(q + 0x22) + 0x20) < 0x121) |
            ((u16)(*(u16 *)(q + 0x2C) + 0x20) < 0x181 && (u16)(*(u16 *)(q + 0x2E) + 0x20) < 0x121))
        {
            s->unk_14 &= 0x7FFF;
            sp->unk_14.w += sp->unk_0C.w;
            if ((sp->unk_14.w & 0x100) != 0)
            {
                sp->unk_14.w -= 1;
            }
            sp->unk_18.w += sp->unk_10.w;
            if ((sp->unk_18.w & 0x100) != 0)
            {
                sp->unk_18.w -= 1;
            }
            sp->unk_10.w <<= 8;
            sp->unk_18.w <<= 8;
            if (s->unk_12 != 0)
            {
                if ((sp->unk_28 & 0x100) != 0)
                {
                    *(u16 *)(q + 0xE) = s->unk_12;
                }
                else
                {
                    *(u16 *)(q + 0xE) = s->unk_12 + *(u16 *)(e + 0x6);
                }
            }
            else
            {
                *(u16 *)(q + 0xE) = *(u16 *)(e + 0x6);
            }
            *(u16 *)(q + 0xC) = sp->unk_10.h + sp->unk_0C.h;
            *(u16 *)(q + 0x18) = sp->unk_10.h + sp->unk_14.h;
            if (s->unk_10 != 0)
            {
                *(u16 *)(q + 0x1A) = s->unk_10 + (*(u16 *)(e + 0x4) & 0xFF9F);
            }
            else
            {
                *(u16 *)(q + 0x1A) = *(u16 *)(e + 0x4);
            }
            *(u16 *)(q + 0x24) = sp->unk_18.h + sp->unk_0C.h;
            *(u16 *)(q + 0x30) = sp->unk_18.h + sp->unk_14.h;
            if (*(s16 *)(q + 0x8) > *(s16 *)(q + 0x2C))
            {
                q[0x18] -= 1;
                q[0x30] -= 1;
            }
            if (*(s16 *)(q + 0xA) > *(s16 *)(q + 0x2E))
            {
                q[0x25] -= 1;
                q[0x31] -= 1;
            }
            *(s32 *)(q + 0x4) = *(s32 *)(p + 0x4);
            *(s32 *)(q + 0x10) = *(s32 *)(p + 0x8);
            *(s32 *)(q + 0x1C) = *(s32 *)(p + 0xC);
            *(s32 *)(q + 0x28) = *(s32 *)(p + 0x10);
            SetPolyGT4((POLY_GT4 *)q);
            f = e[1];
            s->unk_0C[3] = f;
            if ((sp->unk_28 & 0x8) != 0)
            {
                if ((sp->unk_28 & 0x4) != 0)
                {
                    s->unk_0C[3] = f | 0x2;
                }
                else
                {
                    s->unk_0C[3] = f & 0xFD;
                }
            }
            q[0x7] |= s->unk_0C[3];
            addPrim(sp->unk_24 + sp->unk_100 * 4, q);
        }
    }
    PopMatrix();
}

/* Walk the tag chain from `p` and hand every node to func_b06_80174334 with a
   zero fourth argument.  21 words, 0 differing, first compile.

   The twin is func_b06_80173E08 two listings up in THIS unit -- the same
   walk with a different per-node call -- and csrc/ovl_dungeon_800D50FC.c's
   func_800D67B0 is the resident original, identical down to the
   `s = (UnkSlot *)n->unk_0C;` cast.  Nothing was fought for; the loop is a
   `for (;;)` with the NULL test in the middle, which is what puts the
   `addiu $s0, $a2, 0x20` in the `beqz`'s delay slot. */
s32 func_b06_8017489C(u8 *p, UnkVec *v, UnkSlot *s)
{
    UnkNode *n;

    for (;;)
    {
        func_b06_80174334(p, v, s, 0);
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            return 0;
        }
        p = (u8 *)n + 0x20;
        v = n->unk_08;
        s = (UnkSlot *)n->unk_0C;
    }
}

/* Spend one frame of the payload's +0x1A life counter and, when it runs out,
   raise the 0x8000 kill bit both in the node's -0x2 flags and in
   D_800814A0.  17 words, 0 differing, first compile.

   The twin is csrc/ovl_dungeon_800D50FC.c's func_800D5CA0, whose tail is
   this function verbatim with the counter at +0x32; the relink moves it to
   +0x1A and nothing else changes.  The decrement stays folded into the test
   (`--*(s16 *)(p + 0x1A) <= 0`), which is what keeps the one `lhu`/`addiu`/
   `sh` run and the `sll`/`bgtz` pair instead of a reload. */
void func_b06_801748F0(u8 *p)
{
    if (--*(s16 *)(p + 0x1A) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The ring segment's own step, installed at the node's +0x10 by
   func_b06_80174E78 three listings below: a three-state machine on the
   payload's +0x16 that drives the slot's three colour bytes through a
   `/ 10' fade (state 0 fading up from a 0x32 bias, state 2 fading down) and,
   in state 1, throws one func_b06_80174214 spark at a rand()-chosen height;
   then, every frame, FOUR 0x12 sub-nodes dressed from D_80175910, each
   carrying the parent's colour, its +0x64 SVECTOR quad copied row by row and
   its own -16*i / -16*(i+1) z pair; and last the +0x1A countdown that kills
   the node. 337 words, 0 differing. 1 member (dngfam.py).
   It owns no jump table: the three-case dispatch is a COMPARE CHAIN
   (`beq 1' / `slti 2' / `beq 2'), and the listing has no .rodata section.

   NO TWIN, CARVED OR RESIDENT. dngtwin's only lead is func_b14_8017414C
   (0.921, csrc/ovl_dng_b14.c), which is the exactly-corresponding handler of
   b14's ring and is STILL A STUB; xsibs at --min-words 18 --ratio 0.70 lists
   nothing for this function at all. Written from the listing against three
   landed neighbours in THIS unit: func_b06_801748F0 (the +0x1A countdown tail
   verbatim), func_b06_80174214 (the seven-parameter spark spawner, whose
   landed signature fixes the argument widths) and func_b06_80174334 (which
   reads p + 0x64..0x7A as four SVECTORs, which is what says the row copy is
   4 x 3 halfwords of stride 6). The 12-byte D_80175910 blob copy is
   csrc/ovl_dng_b08.c func_b08_801741D0's idiom: an all-u8 struct type, so
   TYPE_ALIGN is 1 and the copy expands to the unaligned lwl/lwr + swl/swr
   triple the listing shows -- `u32 b[3]' instead is 331 words / 14.

   THE TWO THINGS FOUGHT FOR, BOTH IN THE ROW-COPY LOOP, AND NEITHER IS A
   DEVICE:

   * THE ROW BASES MUST BE POINTER LOCALS, AND THE +0x64 MUST BE INSIDE THEM.
     Written inline as `*(s16 *)(q + 0x64 + k * 6 + j * 2)' fold always floats
     the constant out to the MEM's offset field, so the two `addiu $xx, 0x64'
     the target hoists out of the inner loop never exist: 335 words / 14. No
     cast blocks that -- `((s16 *)(q + 0x64 + k * 6))[j]' and
     `*(s16 *)((u8 *)(q + 0x64 + k * 6) + j * 2)' are both 335 / 14 as well.
     Only a VAR_DECL holding `q + k * 6 + 0x64' keeps the addiu.
   * AND THE ROW BASE IS AN INTEGER SUM WITH THE INDEX FIRST. The target's
     `addu $v0, $v1, $s1' puts k * 6 before q; a pointer sum
     `qr = q + k * 6 + 0x64' is `addu $v0, $s1, $v1' -- 337 words / 2, two
     rows, nothing moved -- because pointer_int_sum always builds
     PLUS(ptr, intop). `(u8 *)(k * 6 + (s32)q + 0x64)' is a plain integer
     PLUS, which keeps the written order and is 0.

   THE INNER LOOP'S `j = 0' HAS TO BE A STATEMENT OF ITS OWN, AHEAD OF THE
   ROW BASES, WITH THE LOOP A `do/while'. As `for (j = 0; j < 3; j++)' after
   the two base assignments the initialiser is in the same basic block as the
   base chain, has no successor in it, and sched1 sinks it to the bottom --
   which makes the k-loop's head insn a `sll', and reorg then COPIES that head
   into the backward branch's delay slot instead of taking the i-tail's own
   `sll $v1, $s3, 16' from the fall-through: 338 words / 6, the extra word
   being the copy. With `j = 0' first the head insn is the `move' and reorg
   takes the fall-through, as the target does. I call this MACRO RESIDUE
   rather than a device -- a "copy one row" macro taking the counter as an
   argument is the natural way to get an initialiser outside the loop it
   belongs to -- but the C below is ordinary C either way.

   PRICED HERE, BOTH SPELLINGS, aligndiff.py:

     as written below                                    337 words /  0
     first j loop without its `u8 *e = q + j * 4'        337 words /  1
     the row bases as plain pointer sums                 337 words /  2
     the two `= 1' stores in the other order             337 words /  2
     `n->unk_0C' NOT re-read for the second slot block   336 words /  3
     the rand() & 1 gate's two arms exchanged            337 words /  3
     the mover copy without its `v' local                339 words /  4
     `for (j = 0; j < 3; j++)' for the j=0/do-while      338 words /  6
     case 0's first product with operands exchanged      337 words /  7
     `-((i + 1) << 4)' for `-((i + 1) * 16)'             336 words / 14
     no row locals at all, 0x64 inline in the MEM        335 words / 14
     the blob typedef built from `u32 b[3]'              331 words / 14
     the +0x8/+0x9 bumps through a `u8 *' local
       instead of re-reading r->unk_08                   336 words / 20
     arm A's dz as `-(rand() & 0x1F) - 0x70'             345 words / 17
     the switch arms written 0, 2, 1                     336 words / 84

   TWO OF THOSE ARE WORTH CARRYING. `-((i + 1) * 16)' is the brief's
   convert.c MULT/LSHIFT asymmetry at a THIRD SITE: the narrowing `s16' store
   lets convert_to_integer shorten a MULT_EXPR but not a LSHIFT_EXPR, so the
   shift spelling is a word short and 14 rows out. And the arm order matters
   because this is a COMPARE-CHAIN switch, not a table: the arms emit in
   source order and the tree is balanced on value.

   MEASURED AND FREE, so none of these is why this lands: `r->unk_10 = 0x20'
   before the `r->unk_14 |= 0xC' rather than after it (337 / 0 -- unlike
   func_b06_80174E78's twin, which prices the same move at 5, because that
   body has TWO ors round it and this one has a single or with nothing to be
   deleted as dead); the three `r->unk_0C[] = 0x80' stores written separately
   in 0xE/0xD/0xC order instead of chained (337 / 0, and the emitted words are
   bit-identical, so this is NOT MEASURABLE rather than free); the +0x1A
   countdown as two statements instead of folded into the test (337 / 0, the
   same free func_b06_801740E4's neighbour records); and the third parameter
   declared `u8 *s' with `s[0xC]' subscripts rather than `UnkSlot *s' with
   `s->unk_0C[0]' (337 / 0 -- the field is kept because func_b06_8017489C in
   this unit already witnesses the type at this argument position). */
void func_b06_80174934(u8 *p, UnkVec *b, UnkSlot *s)
{
    UnkNode *n;
    UnkVec *v;
    UnkSlot *r;
    u8 *q;
    u8 *e;
    u8 *qr;
    u8 *pr;
    s16 i;
    s16 j;
    s16 k;

    switch (*(s16 *)(p + 0x16))
    {
    case 0:
        s->unk_0C[0] = (p[0x4] * (0x32 - *(s16 *)(p + 0x1A))) / 10;
        s->unk_0C[1] = (p[0x5] * (0x32 - *(s16 *)(p + 0x1A))) / 10;
        s->unk_0C[2] = (p[0x6] * (0x32 - *(s16 *)(p + 0x1A))) / 10;
        if (*(s16 *)(p + 0x1A) < 0x29)
        {
            *(u16 *)(p + 0x16) += 1;
        }
        break;
    case 1:
        if (*(s16 *)(p + 0x1A) < 0xC)
        {
            *(u16 *)(p + 0x16) += 1;
        }
        if ((rand() & 1) != 0)
        {
            func_b06_80174214((UnkNode *)(p - 0x20), rand() & 7, 0xF0, (rand() & 0xFF) | 0x80,
                              *(s16 *)(p + 0x64), *(s16 *)(p + 0x66), -0x70 - (rand() & 0x1F));
        }
        else
        {
            func_b06_80174214((UnkNode *)(p - 0x20), rand() & 7, 0xF0, (rand() & 0xFF) | 0x80,
                              *(s16 *)(p + 0x64), *(s16 *)(p + 0x66), -0x40 - (rand() & 0x1F));
        }
        break;
    case 2:
        s->unk_0C[0] = (p[0x4] * *(s16 *)(p + 0x1A)) / 10;
        s->unk_0C[1] = (p[0x5] * *(s16 *)(p + 0x1A)) / 10;
        s->unk_0C[2] = (p[0x6] * *(s16 *)(p + 0x1A)) / 10;
        break;
    }
    *(u16 *)(p + 0x20) += 1;
    for (i = 0; i < 4; i++)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            q = (u8 *)n + 0x20;
            *(s16 *)(q + 0x1A) = 1;
            *(s16 *)(q + 0x1C) = 1;
            n->unk_10 = (u32)func_b06_801748F0;
            func_8004491C(n, (u32)func_b06_8017489C);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 |= 0xC;
            r->unk_10 = 0x20;
            v = n->unk_08;
            v->unk_00 = b->unk_00;
            v->unk_04 = b->unk_04;
            v->unk_08 = b->unk_08;
            r = (UnkSlot *)n->unk_0C;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            r->unk_0C[0] = r->unk_0C[1] = r->unk_0C[2] = 0x80;
            for (j = 0; j < 4; j++)
            {
                e = q + j * 4;
                e[0x4] = s->unk_0C[0];
                e[0x5] = s->unk_0C[1];
                e[0x6] = s->unk_0C[2];
            }
            if (i == 3)
            {
                q[0x4] = q[0x5] = q[0x6] = q[0x8] = q[0x9] = q[0xA] = 0;
            }
            r->unk_06 = 0;
            *(UnkDngB06Name12 *)(q + 0x28) = *(UnkDngB06Name12 *)D_80175910;
            r->unk_08 = (u32)(q + 0x28);
            ((u8 *)r->unk_08)[0x8] += *(s16 *)(p + 0x1E) * 4;
            ((u8 *)r->unk_08)[0x9] += (*(u16 *)(p + 0x20) & 3) * 8;
            for (k = 0; k < 4; k++)
            {
                j = 0;
                qr = (u8 *)(k * 6 + (s32)q + 0x64);
                pr = (u8 *)(k * 6 + (s32)p + 0x64);
                do
                {
                    *(s16 *)(qr + j * 2) = *(u16 *)(pr + j * 2);
                    j++;
                } while (j < 3);
            }
            *(s16 *)(q + 0x68) = *(s16 *)(q + 0x6E) = -((i + 1) * 16);
            *(s16 *)(q + 0x74) = *(s16 *)(q + 0x7A) = -(i * 16);
        }
    }
    if (--*(s16 *)(p + 0x1A) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* Spawn this bank's sixteen-segment ring: for each of 16 steps allocate a
   0x12 node, dress it with D_80045340, arm it with func_b06_80174934, copy
   the caller's position vector into the node's mover, and seed the payload's
   four-corner SVECTOR quad at +0x64..+0x7A from the step's two angles --
   `i << 8' and `(i + 1) << 8' -- so each node is one wall of a cylinder.
   124 words, 0 differing, ON THE FIRST COMPILE. 1 member (dngfam.py).
   It owns no jump table.

   THE TWIN IS THE LANDED func_b14_801745E0 (csrc/ovl_dng_b14.c, 124 words,
   dngtwin 0.976), whose own comment names this function as its lead while it
   was still a stub. Frames agree exactly: -0x38, {s0..s7,fp,ra}. This body is
   that one with the arming handler changed to the bank-local
   func_b06_80174934 and THREE SLOT CONSTANTS MOVED: r->unk_0C[0] is 0x80 here
   where b14 has 0x20, and r->unk_0C[1] is 0x20 where b14 has 0x80.

   PRICED HERE, BOTH SPELLINGS, aligndiff.py (b14's own figure in brackets):

     as written below                                    124 words /  0
     `r->unk_10 = 0x20' before BOTH `unk_14 |=' ors      122 words /  5   [5]
     ... after both                                      122 words /  5   [5]
     `s32 i' for the loop counter                        120 words / 26   [26]
     `u16 i'                                             121 words / 17   [17]
     `i != 0x10' for `i < 0x10'                          124 words /  2   [2]
     one `r' kept across the four trig calls             124 words / 29   [29]
     `(f(a) * 24) / 4096' for `>> 12' at one site        130 words / 46   [46]
     `q[0x4] = 0x80' as a literal                        124 words / 31   [18]
     `q[0x4]/[0x5]/[0x6] = 0x80/0x20/0x20' literals      120 words / 43   [29]

   SEVEN OF b14's NINE PRICED ROWS REPRODUCE TO THE DIGIT. The two that do not
   are a THIRD SHAPE of the same fact rather than an inversion: the read-back
   `q[0x4] = r->unk_0C[0]' is still what lands, but it is dearer here because
   this copy's constant is 0x80 -- a fresh literal -- where b14's was 0x20,
   which loop.c had already hoisted into $s5 for the three other uses.

   MEASURED AND FREE, so neither is why this lands: the two constant quad
   pairs as four separate stores with the HIGH offset first (124 / 0,
   reproducing b14's free); `if (n == NULL) continue;' in place of wrapping
   the body in `if (n != NULL)' (124 / 0, also b14's). */
void func_b06_80174E78(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *v;
    UnkSlot *r;
    u8 *q;
    s16 i;

    for (i = 0; i < 0x10; i++)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            q = (u8 *)n + 0x20;
            *(s16 *)(q + 0x1A) = 0x32;
            *(s16 *)(q + 0x1C) = *(u16 *)(p + 0x96);
            n->unk_10 = (u32)func_b06_80174934;
            func_8004491C(n, (u32)D_80045340);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 |= 0xC;
            r->unk_10 = 0x20;
            r->unk_14 |= 0x80;
            v = n->unk_08;
            v->unk_00 = b->unk_00;
            v->unk_04 = b->unk_04;
            v->unk_08 = b->unk_08;
            *(s16 *)(q + 0x68) = *(s16 *)(q + 0x6E) = -0x40;
            *(s16 *)(q + 0x74) = *(s16 *)(q + 0x7A) = 0;
            *(s16 *)(q + 0x64) = *(s16 *)(q + 0x70) = (func_80064584((i + 1) << 8) * 24) >> 12;
            *(s16 *)(q + 0x6A) = *(s16 *)(q + 0x76) = (func_80064584(i << 8) * 24) >> 12;
            *(s16 *)(q + 0x66) = *(s16 *)(q + 0x72) = (func_800644B8((i + 1) << 8) * 24) >> 12;
            *(s16 *)(q + 0x6C) = *(s16 *)(q + 0x78) = (func_800644B8(i << 8) * 24) >> 12;
            r = (UnkSlot *)n->unk_0C;
            r->unk_0C[0] = 0x80;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            r->unk_0C[1] = 0x20;
            r->unk_0C[2] = 0x20;
            q[0x4] = r->unk_0C[0];
            q[0x5] = r->unk_0C[1];
            q[0x6] = r->unk_0C[2];
        }
    }
}

/* State 0x17's entry: clear the node's +0x71 top bit and +0x6D, install
   ITSELF in the slot's +0x8C handler slot and mark state 0x17/0; then, unless
   D_80083460's +0x2 0x2000 bit is up, if func_800A2BDC says the engine is
   idle, drop the handler again, re-mark 0x17/0, reset D_800DCF5E and bump
   D_80083460's +0xA counter. 43 words, 0 differing, first compile.

   THE +0x8C STORE IS THE FUNCTION'S OWN ADDRESS -- `lui'/`addiu' of
   %hi/%lo(func_b06_80175068) -- so the self-reference is written as the
   plain identifier, not as a table lookup.

   D_80083460 goes through the unit's `g = (u8 *)&D_80083460' idiom: one
   `addiu' base in $s1 serves both the +0x2 gate and the +0xA bump. */
void func_b06_80175068(u8 *p, void *b, void *c, u8 *d)
{
    u8 *g;

    d[0x71] &= 0x7F;
    *(void **)(p + 0x8C) = func_b06_80175068;
    p[0x9A] = 0x17;
    p[0x9B] = 0;
    d[0x6D] = 0;
    g = (u8 *)&D_80083460;
    if ((*(u16 *)(g + 0x2) & 0x2000) == 0)
    {
        if ((s16)func_800A2BDC(d) == 0)
        {
            *(s32 *)(p + 0x8C) = 0;
            p[0x9A] = 0x17;
            p[0x9B] = 0;
            D_800DCF5E = 0;
            *(u16 *)(g + 0xA) += 1;
        }
    }
}

/* The two-phase white-out: with the slot's +0x9A still zero, park the view's
   +0x8 in the bank-local D_80175928, re-send the view through func_800478B8
   and -- only if its +0x14 carries one of 0xE000 -- unlink the node, set the
   0x10-frame countdown in +0x96 and step +0x9A; one frame in four of that
   phase also bumps D_8017591C. Afterwards, ease D_80083160's three
   +0xA8..+0xAA colour bytes towards 0x80 by (0x80 - v) / +0x96 and, when the
   countdown runs out, raise 0x8000 in the node's -0x2 and in D_800814A0.
   87 words, 0 differing, on the first compile.

   THE TWIN IS THE LANDED func_b16_80173B94 (csrc/ovl_dng_b16.c), 86 words,
   SAME FRAME (addiu $sp, -0x20; $s0/$s1 + $ra). THREE of its four named
   facts hold and the fourth is FREE here:

   * D_80083160 THROUGH A `u8 *' BASE TAKEN BEFORE THE GATE holds, and it is
     the expensive one. Its `addiu' belongs in the `bnez's delay slot even
     though the only use is the else arm; assigning `g' inside that arm is
     87 words / 27 aligned differences, the whole prologue reordered.
   * THE `lh' OF +0x96 RE-READ FOR EACH OF THE THREE COLOUR BYTES holds --
     each `sb' through the `u8 *' wipes cse's memory table. Hoisting the
     divisor into one local is 84 words / 30 aligned differences.
   * THE POST-INCREMENT holds: the target stores the BUMPED halfword and
     masks the OLD one. Written `(((*(u16 *)(p + 0x96)) += 1) & 3)' it is
     86 words -- one SHORT -- and 8 aligned differences.
   * MEASURED AND FREE, so NOT the reason this lands: the countdown test
     reading the decremented value. `*(u16 *)(p + 0x96) -= 1;' followed by a
     separate `if (*(s16 *)(p + 0x96) <= 0)' is also 87 words / 0 differing,
     where b16/b04 state it as `(s16)(--*(u16 *)(p + 0x96)) <= 0'. The
     compact form is kept only because it is the twins'.

   THE RELINK AND ONE CONSTANT DELTA: D_801742E8 -> D_80175928,
   D_801742E0 -> D_8017591C, the bump is `+= 1' where b16 has `+= -1', and
   the `& 3' arm's test is `== 1' where b16 has `== 0'. That last one is the
   extra word: `== 1' needs `addiu $v1, $zero, 0x1' and a `bne', which pushes
   the `sh' out of the branch's delay slot, where b16's `== 0' is a bare
   `bnez' with the `sh' in the slot. 86 + 1 = 87.

   D_8017591C's `extern s16' was already in this unit (func_b06_80173E94
   parks it in the scratchpad); D_80083160 and D_800814A0 come from
   include/structs.h. */
void func_b06_80175114(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;

    g = (u8 *)&D_80083160;
    if (p[0x9A] == 0)
    {
        D_80175928 = *(s32 *)(c + 0x8);
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            func_80044A50((UnkNode *)(p - 0x20));
            *(s16 *)(p + 0x96) = 0x10;
            p[0x9A] += 1;
        }
        if (((*(u16 *)(p + 0x96))++ & 3) == 1)
        {
            D_8017591C += 1;
        }
    }
    else
    {
        g[0xA8] += (0x80 - g[0xA8]) / *(s16 *)(p + 0x96);
        g[0xA9] += (0x80 - g[0xA9]) / *(s16 *)(p + 0x96);
        g[0xAA] += (0x80 - g[0xAA]) / *(s16 *)(p + 0x96);
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
        {
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
    }
}

/* The bank's nine-state white-out cutscene, run off the slot's +0x9B: step the
   counter, hand func_80041588 the D_801758FC command stream and its D_80175920
   handshake byte, turn the actor to face 2, swap the HUD pair through
   func_8003F540/func_8003E4FC, open with func_800C77D0, ease D_80083160's three
   colour bytes while the D_80175921 handshake is pending, spawn the 0x12 node
   whose driver is func_b06_80175114 and kick func_b06_80174E78, wait for the
   node's +0x14 to carry one of 0xE000, then func_800ADC4C the replacement in,
   re-aim it and finally raise 0x8000 in the node's -0x2 and in D_800814A0 and
   drop D_80083460's +0xA counter.  355 words, 0 differing.

   THIS FUNCTION OWNS jtbl_b06_80170858, the 9-entry table at 0x80170858
   (rodata offset 0x50) for states 0..8.  Every state has a label of its own,
   no two share an arm and there is no `default': the `sltiu $v1, 0x9' gate
   sends everything else to the epilogue.  States 1, 2, 5 and 7 fall through to
   their successors.  No padding word follows it in the ROM.

   TWIN: the landed func_b08_80174648 (csrc/ovl_dng_b08.c, 349 words, dngtwin
   0.983).  BYTE-IDENTICAL PROLOGUE -- addiu $sp,-0x28, six saves s0..s4/ra at
   0x10..0x24, same save order -- so its two allocation facts were expected to
   carry, and BOTH DID.  The deltas: state 1 clears +0xBA where the twin clears
   +0xB0 and adds a `*(s32 *)(d + 0x1C) &= ~0x40000' the twin has not got;
   state 4 installs func_b06_80175114 as the node's +0x10 driver and hands
   func_b06_80173E08 to func_8004491C (the twin has func_b08_8017451C and
   func_b08_801740F4), PARKS THE NODE IN THE GLOBAL D_80175924 instead of the
   slot's +0xAC, writes -0xC into D_8017591C where the twin writes 5 into
   D_80174D14, and tail-calls func_b06_80174E78(p, b, c); and state 6's
   func_800ADC4C reads D_80175928/D_8017591C.

   THE TWIN'S FACTS, RE-MEASURED ON THIS BODY -- all three outcomes as the twin
   recorded their direction, none inverted:

   (1) STATE 3'S D_80175921 FLAG MUST BE READ INTO A LOCAL BEFORE THE +0x96
   RESTORE STORE.  With the restore written ahead of the test, 356 words / 8
   aligned differences.  HELD (twin's own price 350 / 248).

   (2) STATE 6'S `d - 0x20' MUST BE THE SAME LOCAL AS STATES 4/5/7'S SLOT
   POINTER.  Given its own local it is 354 words / 14 aligned differences.
   HELD (twin's 349 / 6; it costs more here because this copy's state 5 pays
   for the same block a second time).

   (3) D_80083160 IS REACHED THROUGH A `u8 *' BASE TAKEN BEFORE THE GATE, so
   its `addiu' sits in the `beqz's delay slot although the only use is state 3.
   Taken inside state 3 instead, 356 words / 19 aligned differences.  HELD.

   (4) STATE 5'S ARM IS THE WHOLE OF STATE 6'S BODY WRITTEN OUT A SECOND TIME.
   Reduced to the twin's bump-only state 5 it is 341 words / 21 aligned
   differences.  HELD (twin's 335 / 118).

   MEASURED AND FREE, so NOT the reason this lands: the position of
   `D_8017591C = -0xC' inside state 4.  Written after `r = (u8 *)n->unk_0C'
   instead of before it, still 355 / 0 -- the twin reported the same freedom
   for its own `D_80174D14 = 5', so this is a free fact that reproduces as a
   free fact.

   THIS COPY'S OWN ONE LOAD-BEARING SPELLING, which the twin cannot have
   because it has no such statement: STATE 1'S `*(s16 *)(d + 0x8A)' STORE
   COMES BEFORE THE `d + 0x1C' MASK.  Written the other way round it is 355
   words / 2 aligned differences -- sched1 emits `sh 0x8A' ahead of `sw 0x1C'
   either way, and the pair simply transposes. */
void func_b06_80175270(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *g2;
    u8 *q;
    u8 *r;
    u8 *w;
    UnkNode *n;
    s32 t2;
    s32 v;
    s32 f;
    s16 t;
    s16 k;

    g = (u8 *)&D_80083160;
    switch (p[0x9B])
    {
    case 0:
        p[0x9B] += 1;
        return;
    case 1:
        func_80041588(D_801758FC, (s8 *)D_80175920, 0);
        *(s16 *)(p + 0xBA) = 0;
        p[0x9B] += 1;
        *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x2A);
        *(s32 *)(d + 0x1C) &= ~0x40000;
        /* fallthrough */
    case 2:
        t2 = ((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7;
        if (D_80175920[0] == 0 || t2 != 2)
        {
            if (t2 != 2)
            {
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + 0x200;
            }
            return;
        }
        func_80041588(D_801758FC, (s8 *)D_80175920, 1);
        func_8003F540(0, D_8006CD58, 0x4000AD4, 0x5000CC4);
        func_8003E4FC(0x15, (u8 *)func_800445E0(), 0);
        D_80175921[0] = 0;
        func_8003E4FC(0xFF, D_8003E140, (s32)D_80175921);
        func_800C77D0(d - 0x20, (u8 *)b, 8, 0x300);
        *(s16 *)(p + 0x96) = 0x10;
        p[0x9B] += 1;
        /* fallthrough */
    case 3:
        t = *(u16 *)(p + 0x96);
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
        {
            f = D_80175921[0];
            *(s16 *)(p + 0x96) = t;
            if (f == 0)
            {
                return;
            }
            p[0x9B] += 1;
            func_800A56E0(0x300);
            return;
        }
        q = D_800DCEEC[func_800498A0(d)];
        g[0xA8] += (q[0] - g[0xA8]) / *(s16 *)(p + 0x96);
        g[0xA9] += (q[1] - g[0xA9]) / *(s16 *)(p + 0x96);
        g[0xAA] += (q[2] - g[0xAA]) / *(s16 *)(p + 0x96);
        return;
    case 4:
        n = func_8003FC64(0x12);
        if (n == NULL)
        {
            return;
        }
        n->unk_10 = (u32)func_b06_80175114;
        func_8004491C(n, (u32)func_b06_80173E08);
        D_80175924 = n;
        n->unk_08->unk_00 = b->unk_00;
        n->unk_08->unk_04 = b->unk_04;
        n->unk_08->unk_08 = b->unk_08;
        D_8017591C = -0xC;
        r = (u8 *)n->unk_0C;
        *(s16 *)(r + 0x1E) = 0x1000;
        *(s16 *)(r + 0x1C) = 0x1000;
        *(u32 *)(r + 0xC) = 0x808080;
        k = func_800498A0(d) - 1;
        if (k < 0)
        {
            k = rand() % 3;
        }
        func_8003DB94(r, D_8014A000 + D_80175904[k], 0);
        *(u16 *)(c + 0x14) |= 0x80;
        *(s16 *)(p + 0x96) = 0;
        p[0x9B] += 1;
        func_b06_80174E78(p, b, c);
        return;
    case 5:
        n = D_80175924;
        r = (u8 *)n->unk_0C;
        if ((*(u16 *)(r + 0x14) & 0xE000) != 0)
        {
            *(s16 *)(p + 0x96) = 0x10;
            p[0x9B] += 1;
            func_800A18E8(d[0x13], 3);
            func_8009A3D0(c[0x24], c[0x25], 0x300);
            func_8009A028(d);
            r = d - 0x20;
            *(u32 *)(r + 0x10) |= 0x80000000;
        }
        /* fallthrough */
    case 6:
        if (p[0x9B] == 6 &&
            func_800ADC4C((u8 *)b, D_80175928, D_8017591C, &D_800DCF5C) != NULL)
        {
            *(s16 *)(p + 0x96) = 0x10;
            p[0x9B] += 1;
            func_800A18E8(d[0x13], 3);
            func_8009A3D0(c[0x24], c[0x25], 0x300);
            func_8009A028(d);
            r = d - 0x20;
            *(u32 *)(r + 0x10) |= 0x80000000;
        }
        return;
    case 7:
        v = func_800A504C(c, d);
        *(s32 *)(d + 0x60) = v;
        if (v == 0)
        {
            return;
        }
        *(s16 *)(p + 0x96) = 0x10;
        p[0x9B] += 1;
        *(s16 *)(*(u8 **)(d + 0x60) + 0x2A) = *(u16 *)(d + 0x2A);
        w = *(u8 **)(d + 0x60);
        r = *(u8 **)(w - 0x14);
        func_80047738(r,
                      (*(u8 **)(r + 0x2C))[((D_80083228 + *(s16 *)(w + 0x2A) + 0x100) >> 9) & 7],
                      *(s8 *)(r + 0x4));
        *(u16 *)(r + 0x14) &= ~1;
        /* fallthrough */
    case 8:
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
        {
            *(s16 *)(*(u8 **)(d + 0x60) + 0x2A) = *(u16 *)(d + 0x8A);
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            g2 = (u8 *)&D_80083460;
            *(u16 *)(g2 + 0xA) -= 1;
            d[0x6D] = 0;
        }
        return;
    }
}

/* 14 words, 0 differing. */
void func_b06_801757FC(u8 *p)
{
    if (func_800AB464(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}

/* 14 words, 0 differing. */
void func_b06_80175834(u8 *p)
{
    if (func_800AC7EC(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b06_8017140C;
    }
}
