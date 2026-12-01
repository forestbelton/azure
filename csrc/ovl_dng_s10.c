#include "common.h"

typedef struct UnkDngRoom2970
{
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 pad_0E[0x6];
} UnkDngRoom2970;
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

void func_8003DB94(void *, void *, s32);
s32 rand(void);
UnkNode *func_8003FC64(s32);
s32 func_8004491C(UnkNode *, u32);
void func_s10_80024048(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s10_80024224(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_s10_80024CFC(u8 *p, UnkVec *b, u8 *c);
s32 func_s10_80024E44(u8 *p, UnkVec *b, u8 *c);
s32 func_s10_80024EF8(u8 *p, UnkVec *b, u8 *c);
s32 func_800644B8(s32);
s32 func_80064584(s32);
void func_s10_800246AC(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern u8 D_800DEB28[];
extern u8 D_80045340[];
extern u8 D_800DE870[];
extern u8 D_800DE8E8[];

void func_s10_800244A4(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_s10_80024930(u8 *, UnkVec *, u8 *, s16, s32, s16, u8, u8);
s32 func_800A44E0(u16, u16, s16, u32);
s32 func_800BCB04(s32, s32, s16);
s32 func_800A56E0(s32);
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern s16 D_80083228;

/* The 0x212 sprite's step with a repeat: bump the +0x16 counter on the node
   at the actor's +0xC, clear the renderable's +0x1A rotation, then hand the
   renderable to func_800478B8 `rand() % 4 + 1' times, and when its +0x14
   reports 0x6000 mark the owning actor retired and set the same bit in
   D_800814A0. 58 words, 0 differing, first compile.

   This is the already-landed func_s10_80024224 above plus the +0x1A clear and
   the loop. func_80069EF8 IS `rand' -- splat/common_syms.txt names it -- and
   the `bgez'/`addiu 0x3'/`sra 2'/`sll 2'/`subu' run is a signed `% 4', not a
   mask.

   BOTH LOCALS ARE NARROW AND BOTH ARE LOAD-BEARING, measured on this body:

     `s16 n' for the repeat count          58 w,  0   kept
       ... `s32 n'                         55 w,  9
     `s16 i' for the loop counter          58 w,  0   kept
       ... `s32 i'                         55 w,  7

   Three words each: the narrow declarations are what give the two `sll 16' /
   `sra 16' pairs the target has, one at the count's store and one per
   iteration at the loop test. */
void func_s10_80024048(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s16 n;
    s16 i;

    *(s16 *)(*(u8 **)(p + 0xC) + 0x16) = *(u16 *)(*(u8 **)(p + 0xC) + 0x16) + 1;
    *(s16 *)(c + 0x1A) = 0;
    n = rand() % 4 + 1;
    for (i = 0; i < n; i++)
    {
        func_800478B8(c);
    }
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* Spawn the 0x212 node that carries this effect's 0x1000-scale sprite with a
   random start phase: D_800DE8E8 as its dresser, D_80045340 through
   func_8004491C, func_s10_80024048 as its per-frame step, the caller's record
   at +0x2C, and `rand() % 0x1000' into the renderable's +0x1A rotation.
   Returns the node, or NULL when the allocator refuses.
   61 words, 0 differing.

   TWIN: the landed func_s27_800241F8 in csrc/ovl_dng_s27.c (dngtwin 0.824,
   58 words) by way of func_s25_80024148 in csrc/ovl_dng_s25.c, which is the
   same 0x212 spawner. func_80069EF8 IS `rand' -- splat/common_syms.txt names
   it and it needs no declaration; the `bgez'/`addiu 0xFFF'/`sra 12'/`sll
   12'/`subu' run is a signed `% 0x1000', not a mask, exactly as
   func_s25_800240C4 records.

   THE TWIN'S ONE STATED FACT IS NEITHER HELD NOR INVERTED HERE -- IT IS A
   THIRD SHAPE. The twin insists the NULL exit be an `else' arm AFTER the
   whole gate with a trailing `return n' (and prices the early return at 5
   aligned). On this body all three forms are distinguishable and only one
   lands; measured here, aligned differences:

     `if (n != NULL) { ...; return n; } return NULL;'   61 w,  0   kept
     `if (n == NULL) { return NULL; } ...; return n;'   61 w,  5   (41 by
                                                        ovlverify)
     the twin's `else' arm with a trailing `return n'   62 w,  7

   The 62-word row is the tell: with `return n' outside the gate the body
   ends in a jump to the return label AND the `addu $v0,$s1,$zero' needs its
   own block, so jump.c cannot fold the two and the function is a word long.
   Note the sibling func_s10_800242A0 below takes EITHER of the first two at
   0 differing -- the discriminator is this body's `j .Ls10_80024204' tail,
   which only the `return n'-inside-the-gate form produces. */
UnkNode *func_s10_80024130(u8 *v, UnkVec *q)
{
    UnkNode *n;
    u8 *m;
    u8 *m2;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s10_80024048;
        m = (u8 *)n->unk_0C;
        *(u8 **)((u8 *)n + 0x2C) = v;
        m[0xE] = 0x80;
        m[0xD] = 0x80;
        m[0xC] = 0x80;
        func_8003DB94(m, D_800DE8E8, 0);
        *(s16 *)(m + 0x1E) = 0x1000;
        *(s16 *)(m + 0x1C) = 0x1000;
        *(s16 *)(m + 0x1A) = rand() % 0x1000;
        func_8004491C(n, (u32)D_80045340);
        m2 = (u8 *)n->unk_08;
        *(s16 *)(m2 + 0x2) = *(u16 *)((u8 *)q + 0x2);
        *(s16 *)(m2 + 0x6) = *(u16 *)((u8 *)q + 0x6);
        *(s16 *)(m2 + 0xA) = *(u16 *)((u8 *)q + 0xA);
        return n;
    }
    return NULL;
}

/* The 0x212 sprite's own step function: bump the +0x16 counter on the node
   at the actor's +0xC, hand the renderable to func_800478B8, and when its
   +0x14 reports 0x6000 mark the owning actor retired and set the same bit in
   D_800814A0. 31 words, 0 differing, first compile.

   This is the already-landed func_s10_80024374 four words lower in this file
   plus the counter bump, which is exactly what csrc/ovl_dng_s27.c's
   func_s27_8002417C is (dngtwin 0.968) -- the only delta is that the counted
   node is at the actor's +0xC and its counter at +0x16, where the twin uses
   +0x0 and +0x14. That twin's note about D_800814A0 being the PLAIN scalar
   rather than ovl_main_8008A288's array alias holds here too and is what
   gives the `lui' / `lw %lo' pair.

   Measured and FREE at 31 words / 0 differing, so it is NOT why this lands:
   hoisting `*(u8 **)(p + 0xC)' into a pointer local instead of naming it
   twice. cse unifies the two loads either way -- the listing has one
   `lw 0xC($s1)' -- which is the same free that func_s25_800240C4 records. */
void func_s10_80024224(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s16 *)(*(u8 **)(p + 0xC) + 0x16) = *(u16 *)(*(u8 **)(p + 0xC) + 0x16) + 1;
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* Spawn the 0x212 node that carries this effect's 0x1000-scale sprite:
   white renderable, D_800DE8E8 as its dresser, D_80045340 through
   func_8004491C and func_s10_80024224 as its per-frame step, with the
   caller's record saved at +0x2C and the position copied off q. Returns the
   node, or NULL when the allocator refuses. 53 words, 0 differing.

   TWIN: the landed func_s25_80024148 in csrc/ovl_dng_s25.c (dngtwin 0.955,
   58 words) and func_s27_800241F8 in csrc/ovl_dng_s27.c (0.937, same 58).
   Both are 5 words longer and the 5 are MISSING STATEMENTS, not missing
   references: the `+0x12' sprite-id store (2 words) and the `+0x14 |= 0x100'
   read-modify-write (3). The relink also moves the caller's record from
   +0x20 to +0x2C.

   THREE FACTS MEASURED ON THIS BODY, both spellings priced (aligned
   differences at 53 words unless noted):

     the +0x2C store THIRD inside the gate, after the step pointer
       and the `m = n->unk_0C' load                               0   kept
       ... FIRST inside the gate                           51 w, 11
     a SEPARATE local for the `n->unk_08' pointer                 0   kept
       ... reusing `m'                                            5
     the NULL exit as an `else' arm after the gate                0   kept
       ... `if (n == NULL) { return NULL; }' first                5
       ... `return n' inside the gate, `return NULL' after        0

   The +0x20-versus-+0x2C store position and the separate `m2' reproduce
   func_s27_800241F8's own figures (10 and 5) to within one. The gate is the
   interesting one: BOTH the `else' arm and `return n'-inside-the-gate land
   here, where the sibling func_s10_80024130 above accepts only the latter --
   so this body's price table does NOT settle the gate and the twin's fact is
   WEAKER THAN STATED on this copy. */
UnkNode *func_s10_800242A0(u8 *v, UnkVec *q)
{
    UnkNode *n;
    u8 *m;
    u8 *m2;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s10_80024224;
        m = (u8 *)n->unk_0C;
        *(u8 **)((u8 *)n + 0x2C) = v;
        m[0xE] = 0x80;
        m[0xD] = 0x80;
        m[0xC] = 0x80;
        func_8003DB94(m, D_800DE8E8, 0);
        *(s16 *)(m + 0x1E) = 0x1000;
        *(s16 *)(m + 0x1C) = 0x1000;
        func_8004491C(n, (u32)D_80045340);
        m2 = (u8 *)n->unk_08;
        *(s16 *)(m2 + 0x2) = *(u16 *)((u8 *)q + 0x2);
        *(s16 *)(m2 + 0x6) = *(u16 *)((u8 *)q + 0x6);
        *(s16 *)(m2 + 0xA) = *(u16 *)((u8 *)q + 0xA);
    }
    else
    {
        return NULL;
    }
    return n;
}

/* 27 words, 0 differing. */
/* The 0x312 spark's own step function: hand the renderable to func_800478B8,
   and when its +0x14 reports 0x6000 mark the owning actor retired and set the
   same bit in D_800814A0. No xsibs twin at ratio 0.40; written from the
   listing. D_800814A0 is the PLAIN scalar here, not ovl_main_8008A288's
   `D_800814A0_a[0]` array alias -- the `lui`/`lw %lo` pair is what the
   non-array spelling emits. 27 words, 0 differing, first compile. */
void func_s10_80024374(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The same spawner for this effect's 0x2000-scale sprite: the resident
   D_800DE870 as its dresser, the already-landed func_s10_80024374 as its
   per-frame step, and NO caller record -- this one takes the position vector
   ALONE, which is the four words func_s10_800242A0 spends on `v' (its own
   `addu', its save, its restore and the +0x2C store). 49 words, 0 differing,
   AND IT LANDED BECAUSE func_s10_800242A0 WAS ALREADY THERE: same body, same
   declarations, nothing new.

   Measured here, aligned differences at 49 words:

     the NULL exit as an `else' arm after the gate                0   kept
       ... `return n' inside the gate, `return NULL' after        0
       ... `if (n == NULL) { return NULL; }' first                5

   Same as func_s10_800242A0: two of the three forms land, so this body does
   not settle the gate either. See func_s10_80024130 for the one body in this
   unit that does. */
UnkNode *func_s10_800243E0(UnkVec *q)
{
    UnkNode *n;
    u8 *m;
    u8 *m2;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s10_80024374;
        m = (u8 *)n->unk_0C;
        m[0xE] = 0x80;
        m[0xD] = 0x80;
        m[0xC] = 0x80;
        func_8003DB94(m, D_800DE870, 0);
        *(s16 *)(m + 0x1E) = 0x2000;
        *(s16 *)(m + 0x1C) = 0x2000;
        func_8004491C(n, (u32)D_80045340);
        m2 = (u8 *)n->unk_08;
        *(s16 *)(m2 + 0x2) = *(u16 *)((u8 *)q + 0x2);
        *(s16 *)(m2 + 0x6) = *(u16 *)((u8 *)q + 0x6);
        *(s16 *)(m2 + 0xA) = *(u16 *)((u8 *)q + 0xA);
    }
    else
    {
        return NULL;
    }
    return n;
}

/* The step for the node func_s10_80024550 spawns: point the renderable's
   +0x1A rotation at the camera-relative angle, drop the mover 8 units per
   frame, hand the renderable to func_800478B8, and when its +0x14 reports
   0x6000 mark the owning actor retired and set the same bit in D_800814A0.
   43 words, 0 differing, first compile off its own spawner's payload layout
   (p is the node payload at node + 0x20, so p+0x8 is the angle the spawner
   seeded and p-0x2 is the node's own +0x1E).

   D_80083228 IS Unk80083160's unk_C8 -- the camera yaw at 0x80083160 + 0xC8 --
   and the DIRECT SYMBOL is right here, where the spawner wants a pointer
   local instead. The discriminator is in the listing: this body has
   `lui %hi(D_80083228)' / `lh %lo(D_80083228)($v0)', the spawner has
   `lui' + `addiu' into a callee-saved register and `lh 0xC8($s4)'. See
   func_s10_80024550 for the 11-row price of getting that backwards.

   MEASURED AND FREE at 43 words / 0 differing, so it is NOT why this lands:
   `-((f(...) >> 4) << 8) >> 8' in place of `((f(...) >> 4) * -256) >> 8'.
   fold builds the same tree from both, so this is FREE and not merely
   unmeasurable. */
void func_s10_800244A4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s16 *)(c + 0x1A) = ((func_80064584(*(s16 *)(p + 0x8) - D_80083228) >> 4) * -256) >> 8;
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) - 8;
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* Spawn the 0x212 node that carries the camera-facing sprite for this effect:
   a random start angle into the payload at +0x28 (node+0x20+0x8), the
   resident D_800DE870 as its dresser, func_s10_800244A4 as its per-frame
   step, the +0x10 0x20 and +0x14 0xC bits, publication through D_80045340,
   and the mover at n->unk_08 placed at the caller's vector offset by the
   angle's sine and cosine. Returns nothing. 87 words, 0 differing, first
   compile.

   THE ONE FACT IS THE CAMERA YAW'S SPELLING, and it inverts against the step
   function 40 words below. Measured here, aligned differences at 87 words:

     `Unk80083160 *gg = &D_80083160;' with `gg->unk_C8'   87 w,  0   kept
       ... the plain `D_80083228' symbol inline           84 w, 11

   Three words: the pointer local is what gives the target's `lui' + `addiu'
   pair materialising 0x80083160 into $s4 before the first call plus
   `lh 0xC8($s4)', where the direct symbol emits one `lui %hi' / `lh %lo'
   pair at the site. func_s10_800244A4 reads the SAME datum and wants the
   OPPOSITE spelling, so read the lui/addiu-versus-lui/lh shape out of your
   own listing rather than taking a house style from the unit.

   MEASURED AND FREE at 87 words / 0 differing: `-((f(...) >> 4) << 8) >> 8'
   for the +0x1A rotation instead of `((f(...) >> 4) * -256) >> 8'. */
void func_s10_80024550(UnkVec *q)
{
    Unk80083160 *gg = &D_80083160;
    UnkNode *n;
    u8 *m;
    u8 *r;
    u8 *w;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s10_800244A4;
        m = (u8 *)n + 0x20;
        *(s16 *)(m + 0x8) = rand() % 0x1000;
        r = (u8 *)n->unk_0C;
        r[0xE] = 0x80;
        r[0xD] = 0x80;
        r[0xC] = 0x80;
        func_8003DB94(r, D_800DE870, 0);
        *(s16 *)(r + 0x1E) = 0x1000;
        *(s16 *)(r + 0x1C) = 0x1000;
        *(u16 *)(r + 0x10) |= 0x20;
        *(u16 *)(r + 0x14) |= 0xC;
        *(s16 *)(r + 0x1A) = ((func_80064584(*(s16 *)(m + 0x8) - gg->unk_C8) >> 4) * -256) >> 8;
        func_8004491C(n, (u32)D_80045340);
        w = (u8 *)n->unk_08;
        *(s16 *)(w + 0x2) = *(u16 *)((u8 *)q + 0x2) + ((func_800644B8(*(s16 *)(m + 0x8)) << 1) >> 8);
        *(s16 *)(w + 0x6) = *(u16 *)((u8 *)q + 0x6) + ((func_80064584(*(s16 *)(m + 0x8)) << 1) >> 8);
        *(s16 *)(w + 0xA) = *(u16 *)((u8 *)q + 0xA);
    }
}

/* The step for one of the ring's eight frames spawned by func_s10_80024790:
   advance the payload angle at p+0x8 by 0x40 modulo 0x1000, hand the
   renderable to func_800478B8, and when its +0x14 reports 0x6000 re-dress it
   from D_800DEB28 at frame 0 and move the caller's vector onto the angle's
   sine and cosine scaled by 28/256. 57 words, 0 differing, first compile.

   It landed off its own spawner: func_s10_80024790 above stores the position
   at (u8 *)n + 0x20 + 0/2/4 and the angle at +0x8, so this body's `p' is that
   payload pointer and no field offset needed guessing. The `bgez' /
   `addiu 0x103F' / `sra 12' / `sll 12' / `subu' run is a signed
   `(angle + 0x40) % 0x1000' with the +0x40 folded into the correction, not a
   mask; the `sra 4' then `* 28' then `sra 8' is the spawner's `>> 4' scaling
   idiom with a different multiplier.

   Everything in this body is ASSERTED, not measured: it landed on the first
   compile, so price any spelling here before building on it. */
void func_s10_800246AC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s16 *)(p + 0x8) = (*(s16 *)(p + 0x8) + 0x40) % 0x1000;
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        func_8003DB94(c, D_800DEB28, 0);
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(p + 0x0) + (((func_800644B8(*(s16 *)(p + 0x8)) >> 4) * 28) >> 8);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(p + 0x2) + (((func_80064584(*(s16 *)(p + 0x8)) >> 4) * 28) >> 8);
    }
}

/* Spawn the 0x212 node for one of the ring's eight frames: the caller's
   position vector into the node payload at +0x20, the frame index's
   0x100-per-step angle at +0x28, the renderable dressed from D_800DEB28 at
   frame `7 - k % 8', darkened to `~(k << 3)', scaled `k * 64 + 0x1000',
   given the +0x10 0x20 and +0x14 0xC bits and published through D_80045340;
   then the mover at n->unk_08 is placed at the payload position offset by
   the angle's sine and cosine and lowered by `k << 3'. 104 words,
   0 differing.

   NO TWIN. dngtwin.py --unit ovl_dng_s10 reports no carved sibling at 0.70
   and xsibs.py is useless on an s-unit. The route in was the callee-set grep
   on func_800644B8 / func_80064584, which is where the two-statement
   `sra'/`sll'/`subu' modulos and the `>> 4' scaling idiom come from.

   THE WHOLE FUNCTION IS THE SECOND PARAMETER'S TYPE. `s16 k', used
   unqualified at every site, is what lets combine drop the sign extension at
   the two narrowing uses (`~(k << 3)' into a u8 and `- (k << 3)' into an
   s16, both off the RAW register) while keeping it at the three that need
   the signed value (`% 0x1000', `% 8', `* 64'). That is also what supplies
   the target's `addu $s5, $s4, $zero' -- the parameter and its promoted copy
   are two live pseudos, which is the seventh callee-saved register and so
   the `-0x30' frame. Measured, aligned differences:

     `s16 k' parameter, no narrowing local            104 w,  0   kept
       ... `s32 kp' parameter with an `s16 k = kp'    101 w, 11
     `k * 64 + 0x1000' for the scale                  104 w,  0   kept
       ... `(k << 6) + 0x1000'                        102 w, 29
     `m = (u8 *)n + 0x20' as a pointer local          104 w,  0   kept
       ... `(u8 *)n + 0x20/0x22/0x24/0x28' inline     102 w, 21
     `(s16)' cast on func_8003DB94's frame argument   104 w,  0   kept
       ... the bare `7 - k % 8'                       104 w,  9
     the +0x1E scale store BEFORE the +0x1C one       104 w,  0   kept
       ... the two swapped                            104 w,  2

   The `k * 64' row is convert.c's narrowing rule from docs/matching-levers.md
   firing in the direction the file predicts: the store is to `*(s16 *)', the
   LSHIFT_EXPR arm is guarded on TREE_UNSIGNED and MULT_EXPR's is not, so the
   shift gets narrowed and loses the sign-extended operand while the multiply
   keeps it -- the diagnostic is `sll $v0,$s4,6' where the target has
   `sll $v0,$s2,6'.

   MEASURED AND FREE, so neither is why this lands: the three colour bytes as
   one chained `r[0xC] = r[0xD] = r[0xE] = ~(k << 3);' rather than three
   statements in 0xE/0xD/0xC order (104 / 0 either way), and an `s16 j = k'
   copy used at the colour site, which cse deletes (104 / 0). */
UnkNode *func_s10_80024790(UnkVec *q, s16 k)
{
    UnkNode *n;
    u8 *m;
    u8 *r;
    u8 *w;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s10_800246AC;
        m = (u8 *)n + 0x20;
        *(s16 *)(m + 0x0) = *(u16 *)((u8 *)q + 0x2);
        *(s16 *)(m + 0x2) = *(u16 *)((u8 *)q + 0x6);
        *(s16 *)(m + 0x4) = *(u16 *)((u8 *)q + 0xA);
        *(s16 *)(m + 0x8) = (k << 8) % 0x1000;
        r = (u8 *)n->unk_0C;
        r[0xE] = ~(k << 3);
        r[0xD] = ~(k << 3);
        r[0xC] = ~(k << 3);
        func_8003DB94(r, D_800DEB28, (s16)(7 - k % 8));
        *(s16 *)(r + 0x1E) = k * 64 + 0x1000;
        *(s16 *)(r + 0x1C) = k * 64 + 0x1000;
        *(u16 *)(r + 0x10) |= 0x20;
        *(u16 *)(r + 0x14) |= 0xC;
        func_8004491C(n, (u32)D_80045340);
        w = (u8 *)n->unk_08;
        *(s16 *)(w + 0x2) = *(u16 *)(m + 0x0) + ((func_800644B8(*(s16 *)(m + 0x8)) << 1) >> 8);
        *(s16 *)(w + 0x6) = *(u16 *)(m + 0x2) + ((func_80064584(*(s16 *)(m + 0x8)) << 1) >> 8);
        *(s16 *)(w + 0xA) = *(u16 *)(m + 0x4) - (k << 3);
        return n;
    }
    return NULL;
}

typedef struct UnkDngS10QuadSP
{
    u8 pad_00[0x18];
    u8 *unk_18;
    u8 pad_1C[0x48];
    SVECTOR unk_64[4];
    s32 unk_84;
    s32 unk_88;
    u8 pad_8C[0x28];
    s32 unk_B4;
    u8 pad_B8[0x20];
    u16 unk_D8;
    u16 unk_DA;
    u16 unk_DC;
    u16 unk_DE;
    u16 unk_E0;
    u16 unk_E2;
    u16 unk_E4;
    u16 unk_E6;
} UnkDngS10QuadSP;
/* ==== SECOND PASS, agent h148, batch 34. The author's section above is
   intact; this appends to it and CORRECTS ITS DIAGNOSIS AND TWO OF ITS
   TABLE ROWS. The body is unchanged -- nothing measured better than 14.
   THE FIGURE REPRODUCES EXACTLY. parksplice + aligndiff on the unit as it
   stands today: 243 words built, 243 target, 14 aligned differences, and the
   14 rows are the two blocks the author lists, instruction for instruction.
   The park splices and compiles; no rot.
   THE DIAGNOSIS IS NOT `allocno_compare'. It is `expand_divmod's' TARGET
   THREADING, decided at RTL expansion, long before any allocator runs.
   expmed.c:2815 reads
       if (target && GET_MODE (target) == compute_mode)
         tquotient = target;
       else
         tquotient = gen_reg_rtx (compute_mode);
   and `tquotient' is what the `sra' of the signed-%-by-power-of-2 expansion
   writes (expmed.c:3029). In THIS body `target' is the destination variable's
   own pseudo, so the quotient lands in it -- the `.lreg' dump has
       (insn 246 ... (set (reg/v:SI 97) (ashiftrt:SI (reg:SI 138) (const_int 12))))
   with reg 97 = `t', reg 137 = the sum and reg 138 = the +0xFFF correction.
   The target's listing puts that `sra' in a register that is NOT `t's'
   ($v0 against t's $s3), so in the real source `tquotient != target'.
   expmed.c:2758-2768 kills `target' when `rem_flag' and
   `reg_mentioned_p (target, op0)' -- i.e. when the DIVIDEND READS THE
   DESTINATION -- and the mode test above kills it when the destination is
   narrower than the computation.
   PROOF, and it is the most useful measurement in this pass: `s16 t' alone
   (nothing else changed) makes `GET_MODE (target) != compute_mode' and
   BLOCK 1 GOES WORD-EXACT. 245 words / 11 rows, and the surviving rows are
   only the two sign-extension words the narrow declaration costs, the
   `subu' destination, and block 2 (untouched):
       R 98   subu v0,a0,v0            subu $s3, $a0, $v0
       + 99   sll  v0,v0,0x10
       + 100  sra  s3,v0,0x10
       (rows 84-97 -- addu $a0, addu $a1, bgez $a0, addiu $a1, sra $v0,
        sll $v0 -- all leave the residue)
   So the residue is reachable, and it is reachable at the DECLARATION, not
   at the statement split. `s16 t' is not the answer because the two SImode
   call arguments cost the extension and `func_800644B8' / `func_80064584'
   are prototyped `s32' in include/structs.h, which is not this unit's to
   change.
   TWO OF THE AUTHOR'S ROWS ARE TRANSPOSED. Re-measured on today's unit:
     | t spelling    | t2 spelling   | park says | measures |
     | two statements| two statements|    98     |    54    |
     | two statements| one expression|    54     |    98    |
     | one expression| one expression|    58     |    58    |
     | one expression| two statements|    14     |    14    |
   And the 54-row row is the interesting one, because its rows are a
   DIFFERENT fault from the kept body's. With `t' split, block 1's quotient
   moves to $v0 as the target has it -- `sra $v0, $a0, 0xc' -- and what is
   left is that `t's' pseudo now also holds the SUM (op0 == reg(t), which is
   what makes `reg_mentioned_p' fire), so `t' and `sp' exchange $s2/$s3 for
   the whole body. In the 98-row variant (t split, t2 one expression) BOTH
   blocks' quotient placement matches the target and the residue is a
   four-way callee-saved ROTATION: q $s0 where the target has $s1, the
   counter $s1 for $s0, sp $s3 for $s2, t $s2 for $s3.
   SO THE 14 IS A LOCAL MINIMUM with the wrong fault in it, and the two
   layers are now separable:
     layer 1, which pseudo the `%' expansion's intermediates get -- a
       declaration/dividend question, settled by expmed.c's two guards;
     layer 2, a callee-saved rotation among q, the counter, sp and t -- which
       is the allocation question the author diagnosed, but it only becomes
       the WHOLE residue once layer 1 is spelled the target's way.
   MEASURED AND REJECTED IN THIS PASS, all 243 words:
     | spelling                                                   | rows |
     | `t = ((i << 8) + d + ((t + t) - t - t)) % 0x1000' -- the
       PHANTOM ZERO of matching-levers:12070, to make the dividend
       mention `t' without a statement split                      |  14  |
     | the same with `+ (t - t)'                                  |  14  |
     | `t2 = (t2 + ((t2 + t2) - t2 - t2)) % 0x1000'               |  14  |
     | `s16 t2'                                             | 249 words, 89 |
     | `s16 t' and `s16 t2'                                 | 251 words, 86 |
   The phantom zero is a DEAD END HERE and the reason is structural, so do
   not retry it: `reg_mentioned_p (target, op0)' tests the rtx `op0', which
   after expansion is a bare `(reg N)' holding the sum. Extra references to
   `t' inside the dividend do not put `t's' REGISTER into that rtx, so the
   guard cannot fire. Only reading `t' as the dividend itself does -- and
   that makes `t' hold the sum, which the target does not.
   NEW NEXT STEP, in order.
   1. FIND THE SPELLING THAT GIVES `target == 0' WITHOUT PUTTING THE SUM IN
      `t's' REGISTER AND WITHOUT A NARROW DECLARATION. That is the whole
      remaining question for layer 1 and it is a question about expmed.c's
      two guards, not about allocation. The three ways `target' dies are
      `REG_FUNCTION_VALUE_P (target)', `reg_mentioned_p (target, op0)' and
      the mode test; the first is the one nobody has tried to arrange, and
      note that this function's `return 0' makes its value register free.
   2. IF THAT FAILS, TAKE THE 98-ROW VARIANT (t two statements, t2 one
      expression) AS THE BODY AND FIGHT LAYER 2. Its residue is one
      four-allocno rotation with the `%' expansions already correct, which is
      a far better-understood class than what the 14-row body has -- and the
      phantom zero, useless for layer 1, is exactly the tool for it, because
      it adds references to one value and to nothing else.
   3. THE PERMUTER IS STILL REASONABLE on the kept 14-row body, but name the
      statement for it: `t = ((i << 8) + d) % 0x1000;' and
      `t2 = t2 % 0x1000;' are the only two that matter, and the search space
      it needs to cover is the DECLARATION of `t' and `t2' and the dividend's
      shape, not the modulo's.
   NOT RE-PRICED: the author's byte-dressing order table and the eleven rows
   that measure 14 unchanged. The body below is the author's, byte for byte.
*/
/* ==== THIRD PASS, agent h187, batch 35.  The two sections above are intact.
   THE BODY IS UNCHANGED AND THE FIGURE IS UNCHANGED -- 243 words / 243 words /
   14 aligned differences, reproduced today after the eight other stubs in
   ovl_dng_s10 landed, so nothing in the unit's new context moved it.  What this
   pass adds is a PROOF that one of the two layers is unreachable from C, a
   THIRD layer nobody had named, and two alternative bases that are better
   starting points than the 14-row body even though their figures are worse.
   LAYER 1 IS TWO FACTS WITH OPPOSITE REQUIREMENTS.  h148 had this half right.
   Read the three expansions separately:
     block 1, the `t' modulo (rows 84-98):  the target's `sra' writes $v0, a
       pseudo that is NOT t ($s3), so expand_divmod ran with `target == 0'.
     block 2, the `t2' modulo (rows 118-124): the target's `sra', `sll' and
       `subu' ALL write $s0, which IS t2's register, so expand_divmod ran with
       `target' ALIVE -- the exact opposite.
   So the park's kept body has BOTH SIGNS WRONG, and no single change can fix
   both.  Block 2 is fixed by writing t2 as ONE EXPRESSION (the dividend is
   then a fresh pseudo, `reg_mentioned_p' cannot fire, target survives).
   BLOCK 1 IS NOT REACHABLE WITH AN SImode `t', AND THIS IS A PROOF, NOT A
   SWEEP.  There are exactly four ways `target' dies (expmed.c:2760-2771):
   `REG_FUNCTION_VALUE_P (target)', `reg_mentioned_p (target, op0)',
   `reg_mentioned_p (target, op1)', and a MEM/MEM pair; plus the mode test at
   expmed.c:2815, `if (target && GET_MODE (target) == compute_mode) tquotient
   = target'.  Taken in turn:
     - op1 is `(const_int 4096)', so no register is mentioned in it.
     - `REG_FUNCTION_VALUE_P' cannot be arranged from source.
     - MEM/MEM needs BOTH a memory `t' and a memory dividend; the dividend is
       a sum and is always forced into a register.
     - `reg_mentioned_p (target, op0)' fires only when op0's rtx IS t's
       pseudo, and the ONLY source form that does that is the statement split
       `t = sum; t = t % 0x1000;'.  But then op0 and t are ONE PSEUDO and get
       ONE hard register -- measured: with the split the sum lands in t's own
       register ($s2 in that build) -- while the target has the sum in $a0 and
       t in $s3.  So the split is excluded by the listing, not by its score.
     - AND THE DIVIDEND CAN NEVER LAND IN t's PSEUDO BY ACCIDENT, which is the
       fact that closes the argument: expr.c:6325 expands the dividend with
       `subtarget', and expr.c:4820 sets `subtarget = 0' whenever
       `preserve_subexpressions_p ()' is true, which at -O2 is unconditional
       because `flag_expensive_optimizations' is 1.  So for a plain
       `var = X % K;' at -O2 the dividend is ALWAYS a fresh pseudo and
       `target' ALWAYS survives.
   That leaves the mode test, and the mode test is exactly a narrow
   declaration: store_expr's `GET_CODE (target) == SUBREG &&
   SUBREG_PROMOTED_VAR_P (target)' arm (expr.c:3169) calls
   `expand_expr (exp, NULL_RTX, VOIDmode, 0)' -- the one place a plain
   assignment hands expand_divmod a zero target -- and then pays for it with
   the conversion at expr.c:3197/3216.  THE CONVERSION'S PRICE IS THE WHOLE
   REMAINING PROBLEM AND IT IS NOW MEASURED PER SIGNEDNESS:
     | `t' spelling, t2 kept SPLIT                      | words | rows |
     | `s32 t' (the park's body)                        |  243  |  14  |
     | `s16 t'                                          |  245  |  11  |
     | `u16 t'                                          |  244  |  10  |
     | `s32 t', `t = (s16)(sum % 0x1000);'              |  245  |  11  |
     | `s32 t', `t = (u16)(sum % 0x1000);'              |  244  |  10  |
     | `s32 t', `t = (s16)(sum) % 0x1000;'              |  249  | 102  |
   `s16' costs TWO words (`sll 16' + `sra 16'), `u16' costs ONE (`andi
   0xFFFF'), and a cast costs exactly what the matching declaration costs --
   so casts are not a way round it, which is worth knowing because h148's
   note could be read as leaving them open.
   AND THE `u16 t' ROW IS THE MOST USEFUL MEASUREMENT IN THIS PASS: AT 244
   WORDS BLOCK 1 IS WORD-EXACT.  Its entire residue is
     R  98  subu v0,a0,v0           subu $s3, $a0, $v0
     +  99  andi s3,v0,0xffff
     R 118-124                      block 2, the seven known rows
     R 228  bnez (branch target, a consequence of the one extra word)
   Rows 84-97 -- `addu $a0,$v0,$t1', `addu $a1,$a0,$zero', `bgez $a0',
   `addiu $a1,$a0,0xFFF', `sra $v0,$a1,12', `sll $v0,$v0,12' -- are
   word-identical to the target for the first time in this park's history.
   The `subu' destination differs only because the `andi' stands between it
   and t, so IF THAT ONE CONVERSION WORD CAN BE SUPPRESSED the body is 243
   words with block 2 as its only fault.  That is a much smaller question than
   the one this park has been carrying.
   LAYER 3, WHICH IS NEW: SPELLING t2 AS ONE EXPRESSION ROTATES `q' OFF $s1,
   AND `-da' NAMES THE MECHANISM EXACTLY.  `;; N regs to allocate' in `.greg'
   is global.c's `allocno_order', i.e. the priority order, and three builds of
   this body give:
     t2 SPLIT   (14 rows)   22 regs: 98 164 95 153 ...   98=t2 is #1 -> $s0,
                                                         95=q  is #3 -> $s1
     t2 ONE     (58 rows)   23 regs: 163 164 95 153 171 181 98 ...
                                                         95=q  is #3 -> $s0,
                                                         98=t2 is #7 -> $s1
     t2 TWO-STMT (22 rows)  23 regs: 161 98 162 95 ...   98=t2 is #2 -> $s0,
                                                         95=q  is #4 -> $s1
   So q (reg 95, 78 references over 171 insns, `floor_log2 (78) * 78 / 171 =
   2.74') always ranks third or fourth, and whether it gets $s0 depends
   entirely on whether a CALL-CROSSING allocno outranks it and takes $s0
   first.  t2 is that allocno when -- and only when -- an earlier statement
   has already set it; as one expression its allocno falls to #7 and q takes
   $s0, which is 44 of the 58 rows.  `i' sign-extended (the `(s16)i' pseudo)
   then follows t2 into $s0, so the whole q/i exchange h148 described is one
   decision, not two.
   NOTE ALSO that the loop counter itself is $s7, not $s0: $s0 holds the
   `(s16)i' temporary and then t2, two pseudos sharing one register.  h148's
   phrase "the counter" means the sign-extended temporary.
   THE FULL GRID, aligndiff, built words / aligned rows.  t2 forms:
   SPLIT = `t2 = sum; t2 = t2 % 0x1000;' (the park's);
   ONE   = `t2 = (((i + 1) % 0x10) * 0x100 + d) % 0x1000;';
   TWO   = `t2 = (i + 1) % 0x10; t2 = (t2 * 0x100 + d) % 0x1000;'.
     | t            | t2    | words | rows |
     | s32 one-expr | SPLIT |  243  |  14  |  the kept body
     | s32 one-expr | ONE   |  243  |  58  |
     | s32 one-expr | TWO   |  243  |  22  |
     | s32 split    | ONE   |  243  |  98  |  h148's row, reproduced
     | s32 split    | TWO   |  243  |  62  |
     | s16          | SPLIT |  245  |  11  |  h148's row, reproduced
     | s16          | ONE   |  245  |  55  |
     | s16          | TWO   |  245  |  19  |
     | u16          | SPLIT |  244  |  10  |  block 1 WORD-EXACT
     | u16          | ONE   |  244  |  54  |
     | u16          | TWO   |  244  |  18  |
     | u16 split    | ONE   |  240  | 145  |
   MEASURED AND REJECTED THIS PASS, t kept as the park's `s32' one expression
   unless stated:
     | t2 spelling or device                                  | words | rows |
     | a scratch local for the WHOLE t2 sum, `u = sum;
       t2 = u % 0x1000;'                                      |  243  |  58  |
     | `u = (i + 1) % 0x10; t2 = (u * 0x100 + d) % 0x1000;'
       with `s32 u'                                           |  243  |  58  |
     |   ... with `s16 u'                                     |  244  |  61  |
     | `t2 = ((i + 1) % 0x10) * 0x100; t2 = (t2 + d) % 0x1000' |  243  |  59  |
     | `t2 = i + 1; t2 = ((t2 % 0x10) * 0x100 + d) % 0x1000;'  |  245  |  95  |
     | `t2 = i;' then ONE  (the dead set is deleted)           |  243  |  58  |
     | `t2 = (u16)((i + 1) % 0x10);' then `(t2*0x100+d)%0x1000' |  244  |  61  |
     | `t2 = sum; t2 = (t2 + 0x1000) % 0x1000;'                |  244  |  16  |
     | ONE wrapped in `do { } while (0)'                       |  242  |  95  |
     | ONE plus `do { } while (0)' round t2's vx statement      |  243  |  62  |
     | ONE plus `do { } while (0)' round t2's vy statement      |  243  |  93  |
     | the `t' assignment EMBEDDED in the vx statement as
       `func_800644B8(t = sum % 0x1000)', t2 SPLIT              |  243  |  14  |
     |   ... the same with t2 ONE                              |  243  |  58  |
   THE EMBEDDED-ASSIGNMENT ROW IS A REAL NEGATIVE AND WORTH THE LINE: it is
   FREE, not an improvement and not a regression, because store_expr passes
   `target' through on the want_value path too (expr.c:3221).  Reaching
   `target == 0' by nesting the assignment inside an expression therefore does
   not work, and nobody needs to try it again.
   THE DECLARATION-ORDER SWEEP IS FLAT AT THE NEW SET TOO.  Six permutations
   of {sp, gg, q, i, t, t2} with t2 as ONE expression all measure 243 / 58 --
   bit-identical residues -- so order is not reachable at this set either, and
   an unused extra `s32' local is free (gcc drops it) rather than a set
   change.  `s32 i' with no casts is a different program (237 / 91) and is not
   a spelling of this body.
   WHAT TO TRY NEXT, in order, and the question is now SINGULAR.
   1. THE ONLY OPEN QUESTION IS AN SImode SPELLING FOR WHICH expand_divmod
      RECEIVES `target == 0'.  Every source route has been enumerated and
      eliminated above from the compiler's own text, so this is a permuter
      job and the statement to name for it is just
      `t = ((i << 8) + d) % 0x1000;'.  Do NOT spend measurements on the
      dividend's shape or on casts -- both are closed.
   2. IF THAT FAILS, START FROM THE 244-WORD `u16 t' BODY, NOT FROM THE
      14-ROW ONE.  Block 1 is word-exact there and the whole deficit is one
      `andi $s3, $v0, 0xFFFF' that `convert_move' emits at the store.  A
      device that suppresses one zero-extension is a far better-posed target
      than a four-allocno rotation.
   3. THE 243-WORD / 22-ROW TWO-STATEMENT BODY IS THE OTHER BASE WORTH
      HAVING, because it is the only 243-word body in which block 2's
      expmed threading is CORRECT and `q' keeps $s1 at the same time.  Its
      faults are block 1 (7 rows, the unreachable one) and the `% 0x10'
      expansion (8 rows) -- and the `% 0x10' fault is the SAME fault one
      level down, since writing `t2 = (i + 1) % 0x10;' makes t2 that
      modulo's target where the target has a fresh pseudo.
   4. DO NOT REACH FOR A REFERENCE BUMP ON q OR t2.  Bumps on t2's two use
      sites measure 62 and 93, a bump on the t2 statement itself costs a word
      (242 / 95), and q's 78 references over 171 insns cannot be moved by
      anything that does not change the code.
   NOT RE-PRICED: the first author's byte-dressing order table.  The body
   below is unchanged from h148's pass, which is unchanged from the author's.
*/

s32 func_s10_80024930(u8 *a, UnkVec *b, u8 *c, s16 d, s32 e, s16 f, u8 g, u8 h)
{
    UnkDngS10QuadSP *sp = (UnkDngS10QuadSP *)0x1F800000;
    Unk80083160 *gg = &D_80083160;
    POLY_GT4 *q;
    s16 i;
    s32 t;
    s32 t2;

    sp->unk_18 = D_80083160.unk_00 + 0xB0;
    sp->unk_64[0].vz = sp->unk_64[1].vz = *(u16 *)((u8 *)b + 0xA) - e + 1;
    sp->unk_64[3].vz = sp->unk_64[2].vz = *(u16 *)((u8 *)b + 0xA);
    for (i = 0; i < 0x10; i++)
    {
        q = *(POLY_GT4 **)(gg->unk_00 + 0x8D0);
        *(u32 *)(gg->unk_00 + 0x8D0) = (u32)q + 0x34;
        setPolyGT4(q);
        if (g == 4)
        {
            q->tpage = GetTPage(0, 0, 0x280, 0x100);
        }
        else
        {
            setSemiTrans(q, 1);
            q->tpage = GetTPage(0, g, 0x280, 0x100);
        }
        q->clut = 0x7E00;
        q->u0 = 0;
        q->v0 = 0x80;
        q->u1 = 0x3F;
        q->v1 = 0x80;
        q->u2 = 0;
        q->v2 = 0xBF;
        q->u3 = 0x3F;
        q->v3 = 0xBF;
        q->r0 = 0;
        q->g0 = 0;
        q->b0 = 0;
        q->r1 = 0;
        q->g1 = 0;
        q->b1 = 0;
        q->r2 = h;
        q->g2 = h;
        q->b2 = h;
        q->r3 = h;
        q->g3 = h;
        q->b3 = h;
        t = 0;
        t += ((i << 8) + d) % 0x1000;
        sp->unk_64[0].vx = sp->unk_64[2].vx =
            *(u16 *)((u8 *)b + 0x2) + ((func_800644B8(t) >> 4) * f >> 8);
        t2 = 0;
        t2 += (((i + 1) % 0x10) * 0x100 + d) % 0x1000;
        sp->unk_64[1].vx = sp->unk_64[3].vx =
            *(u16 *)((u8 *)b + 0x2) + ((func_800644B8(t2) >> 4) * f >> 8);
        sp->unk_64[0].vy = sp->unk_64[2].vy =
            *(u16 *)((u8 *)b + 0x6) + ((func_80064584(t) >> 4) * f >> 8);
        sp->unk_64[1].vy = sp->unk_64[3].vy =
            *(u16 *)((u8 *)b + 0x6) + ((func_80064584(t2) >> 4) * f >> 8);
        sp->unk_B4 = RotAverage4(&sp->unk_64[0], &sp->unk_64[1], &sp->unk_64[2], &sp->unk_64[3],
                                 (long *)&sp->unk_D8, (long *)&sp->unk_DC, (long *)&sp->unk_E0,
                                 (long *)&sp->unk_E4, (long *)&sp->unk_84, (long *)&sp->unk_88);
        q->x0 = sp->unk_D8;
        q->y0 = sp->unk_DA;
        q->x1 = sp->unk_DC;
        q->y1 = sp->unk_DE;
        q->x2 = sp->unk_E0;
        q->y2 = sp->unk_E2;
        q->x3 = sp->unk_E4;
        q->y3 = sp->unk_E6;
        if ((u32)sp->unk_B4 < 0x1E0)
        {
            addPrim(sp->unk_18 + sp->unk_B4 * 4, q);
        }
    }
    return 0;
}

/* State 3 of the effect's dresser: two passes of the sixteen-segment ring
   func_s10_80024930 draws, the first at tpage 3 with colour 0x40 and the
   second at tpage 1 with the +0x10 byte's own level, both at the node's +0x14
   angle and its negation, with the three radii taken off func_800644B8 of the
   +0x10 byte's angle scaled by 320, 2 and 24. Always returns 0. 82 words,
   0 differing, first compile.

   TWO WIDTHS MEASURED, both load-bearing, aligned differences:

     `u8 h' for the second pass's colour      82 w,  0   kept
       ... `s32 h'                           81 w,  2
     `s16 t1' / `s16 t2' / `s16 t3'          82 w,  0   kept
       ... all three `s32'                   80 w,  2

   The `u8' is what gives the two `andi $v0, $s3, 0xFF' the target has -- one
   at the `if (h != 0)' gate and one at the outgoing argument slot -- and the
   `s16' radii are what give the three `sll 16' / `sra 16' pairs before the
   stack stores. Note the fifth parameter of func_s10_80024930 is `s32' and
   the sixth `s16', so an `s16' local satisfies both slots with no extension.

   The `(s16)(*(u16 *)(p + 0x14) << 5)' and `(s16)(-(*(u16 *)(p + 0x14) << 6))'
   arguments are the combined form of a narrowing shift: the listing's
   `sll 21' / `sra 16' and `sll 22' / `negu' / `sra 16' are what cc1psx emits
   for an SImode shift converted to the `s16 d' parameter, not a separate
   mask. */
s32 func_s10_80024CFC(u8 *p, UnkVec *b, u8 *c)
{
    u8 h;
    s16 t1;
    s16 t2;
    s16 t3;

    h = *(u8 *)(p + 0x10) << 4;
    if (h != 0)
    {
        h = 0xFF;
    }
    t1 = ((func_800644B8(*(s16 *)(p + 0x10) << 6) >> 4) * 320) >> 8;
    t2 = (func_800644B8(*(s16 *)(p + 0x10) << 6) << 1) >> 8;
    t3 = ((func_800644B8(*(s16 *)(p + 0x10) << 6) >> 4) * 24) >> 8;
    func_s10_80024930(p, b, c, *(u16 *)(p + 0x14) << 5, t1, t2, 3, 0x40);
    func_s10_80024930(p, b, c, -(*(u16 *)(p + 0x14) << 6), t1, t3, 1, h);
    return 0;
}

/* State 4 of the dresser: the same two passes of func_s10_80024930's ring
   with every radius a constant -- 0x140 and 0x20 at tpage 3 colour 0x40, then
   0x140 and 0x18 at tpage 1 colour 0xFF. Always returns 0. 45 words,
   0 differing, first compile, and it landed because func_s10_80024CFC above
   was already there: same call shape, same argument widths, nothing new.

   The repeated 0x140 is held in one callee-saved register across both calls
   because cse unifies the two constants; that is free and not a spelling.
   Everything else here is ASSERTED rather than measured. */
s32 func_s10_80024E44(u8 *p, UnkVec *b, u8 *c)
{
    func_s10_80024930(p, b, c, *(u16 *)(p + 0x14) << 5, 0x140, 0x20, 3, 0x40);
    func_s10_80024930(p, b, c, -(*(u16 *)(p + 0x14) << 6), 0x140, 0x18, 1, 0xFF);
    return 0;
}

/* State 5 of the dresser: the same two passes of func_s10_80024930's ring,
   both at radius 0x140, with the angle argument taken from `0x10 - the +0x10
   byte' rather than the byte itself and the second pass's colour the
   one's-complement `~(byte << 4)'. Always returns 0. 74 words, 0 differing,
   first compile off func_s10_80024CFC above.

   `u8 h' IS LOAD-BEARING HERE TOO BUT IT COSTS NO WORD, which is the
   difference from func_s10_80024CFC and is worth recording as a per-body
   price rather than a unit idiom:

     `u8 h' for the second pass's colour      74 w,  0   kept
       ... `s32 h'                            74 w,  7

   Same width, same mechanism, 2 rows and a word in the sibling and 7 rows and
   no word here -- the sibling's `h' is computed under a gate and this one's is
   a single `nor', so the narrowing lands in a different place in the
   schedule. */
s32 func_s10_80024EF8(u8 *p, UnkVec *b, u8 *c)
{
    u8 h;
    s16 t1;
    s16 t2;

    h = ~(*(u8 *)(p + 0x10) << 4);
    t1 = (func_800644B8((0x10 - *(s16 *)(p + 0x10)) << 6) << 1) >> 8;
    t2 = ((func_800644B8((0x10 - *(s16 *)(p + 0x10)) << 6) >> 4) * 24) >> 8;
    func_s10_80024930(p, b, c, *(u16 *)(p + 0x14) << 5, 0x140, t1, 3, 0x40);
    func_s10_80024930(p, b, c, -(*(u16 *)(p + 0x14) << 6), 0x140, t2, 1, h);
    return 0;
}

/* The effect's dresser callback: states 3, 4 and 5 of the node's +0xA hand
   the first three arguments straight through to func_s10_80024CFC /
   func_s10_80024E44 / func_s10_80024EF8; every other state does nothing.
   Always returns 0. 28 words, 0 differing.

   THIS FUNCTION OWNS jtbl_s10_80024008: EIGHT `.word's = SEVEN CASES PLUS
   ONE PAD. The dispatch bound `sltiu $v0, $v1, 0x7' is the authority and
   tools/decomp/jtcheck.py agrees (`8 words = 7 cases + 1 pad   bound 7
   4 distinct target(s)'); the eighth word is the `.align 3' filler an odd
   case count needs, not a case. Entries, in order:

     0 .Ls10_80025080   1 .Ls10_80025080   2 .Ls10_80025080
     3 .Ls10_80025058   4 .Ls10_80025068   5 .Ls10_80025078
     6 .Ls10_80025080   pad 0x00000000

   .Ls10_80025080 is the epilogue, so 0, 1, 2 and 6 are `break' arms.

   THE FOUR EMPTY CASES ARE LOAD-BEARING. With only 3, 4 and 5 written, three
   labels are under gcc 2.7.2's case_values_threshold, expand_end_case emits
   a COMPARISON TREE instead of the table -- 32 words, 19 aligned
   differences -- and the unit loses the rodata table the ROM has. Spelling
   0..2 and 6 as empty `break' arms puts the range at 0..6, which is what
   gives the bare `sltiu $v0, $v1, 0x7' with no minval subtraction. This is
   csrc/ovl_dng_s27.c:func_s27_80024DF4's fact reproducing to within one row
   (it records 32 words / 19 aligned for a 0..7 table).

   THE ARM ORDER IS HAND-SETTLED, NOT MEASURED. ovlverify masks a `jal's
   target field, so exchanging two of these arms is invisible to it, and
   relcand compares the call SET rather than the sequence, so it reads `ok'
   either way (it does: 0 data symbols, 3 calls). What pins the order is the
   table's entry ADDRESSES, since the arms emit in SOURCE order:
   case 3 at 0x80025058 < case 4 at 0x80025068 < case 5 at 0x80025078, so
   ascending. Case 5 is independently pinned as LAST by measurement, because
   its arm has no trailing `j'. Confirmed by compiling this unit standalone
   with tools/cdkgcc -S: the emitted table is
   $L46,$L46,$L46,$L50,$L51,$L52,$L46 with $L50/$L51/$L52 in that order in
   .text and $L52 falling through into $L46.

   THE THREE-ARGUMENT CALLS ARE NOT MEASURABLE AND COME FROM THE CALLEES'
   PROLOGUES. This function sets none of $a0/$a1/$a2 at any arm, and all
   three callees read them (func_s10_80024CFC takes $a0/$a1, the other two
   $a0/$a1/$a2), so it passes its own first three parameters through
   unchanged. Written `func_s10_80024CFC()' with no arguments the body is
   also 28 words / 0 differing, i.e. the tools cannot see the difference --
   that is NOT a free fact, it is an unmeasurable one. */
s32 func_s10_80025020(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        func_s10_80024CFC(p, b, c);
        break;
    case 4:
        func_s10_80024E44(p, b, c);
        break;
    case 5:
        func_s10_80024EF8(p, b, c);
        break;
    case 6:
        break;
    }
    return 0;
}

/* THE ACTOR DRIVER, the biggest body in this unit and the owner of
   jtbl_s10_80024028. Bumps both the actor's +0x10 frame counter and its +0x14
   on every call and dispatches *(s16 *)(p + 0xA) through the table; every arm
   leaves through the shared `*(s16 *)(p + 0x16) = 0' after the switch.
   State 0 seeds the facing from the actor's +0x2A, whitens the tint and clears
   the 32-entry node-pointer array at p+0x1C before falling through into
   state 1; state 1 reads the target through func_8003DE58, publishes this
   object's own dresser func_s10_80025020 once under a `p+0xC & 1' gate, then
   either locks on to the party member at `*(u8 **)(s + 0x60) - 0x18' or walks
   up to eight tiles with func_800A44E0 / func_800BCB04 and aims at the far
   end; state 2 integrates and spawns through func_s10_800243E0; state 3 fills
   the 32-entry array from func_s10_80024790; state 4 sprinkles
   func_s10_80024550 every fourth frame and then retires everything in the
   array; state 5 is the func_8009CE1C hit; state 6 the teardown; state 7 the
   five-phase func_s10_80024130 flash. 709 words, 0 differing.

   THIS FUNCTION OWNS jtbl_s10_80024028: EIGHT `.word's = EIGHT CASES PLUS NO
   PAD. The dispatch bound `sltiu $v0, $v1, 0x8' is the authority and
   tools/decomp/jtcheck.py agrees; the case count is even so no `.align 3'
   filler is needed. Entries, in order, all eight distinct and ascending:

     0 .Ls10_8002510C   1 .Ls10_8002515C   2 .Ls10_80025674
     3 .Ls10_80025730   4 .Ls10_80025770   5 .Ls10_80025824
     6 .Ls10_80025878   7 .Ls10_800258B0

   The range-check `beqz $v0, .Ls10_80025B6C' lands on the function's COMMON
   TAIL, which is not a table entry, so there is NO default label among the
   entries and no `default:' arm is written. Case 0 falls through into case 1.

   DONOR: the landed func_s43_80025954 in csrc/ovl_dng_s43.c (454 words,
   7-case table) and func_s44_80025408 in csrc/ovl_dng_s44.c (450 words).
   dngtwin reports NO carved sibling at 0.70 for this stub and xsibs is
   useless on an s-unit; what found it was tools/decomp/dngcallee.py, which
   matched 9 of 10 symbols and named both bodies with the SAME -0x70 frame and
   the same ten saves. All thirteen of s43's priced source-shape facts carried
   unchanged -- the shared `UnkVec *v' across the lock-on and walk arms,
   `(cx << 6) & 0xFFFFFFC0' (not `& 0xFFC0'), `ox * 64' (not `(ox << 6)'),
   `(D_8006CCD8[dir] + 1) * 32', `u16 z' for the target's +0xA across the flag
   gate, the `i = 1' hoisted ahead of the max loop, the walk's output vector
   reached through `v = &vv', and the rest -- and the body landed at 720 words
   / 77 aligned differences on the first compile with all of them in place.

   FIVE FACTS, every one priced on THIS body at 709 words / 0 differing:

     the case-7 tail written ONCE after the if/else chain     709 w,  0  kept
       ... written out in BOTH arms of the two gates          717 w, 29
     `*(s16 *)(p + 0x10) <= *(s16 *)(p + 0x12) + 4'          709 w,  0  kept
       ... `*(s16 *)(p + 0x12) + 4 >= *(s16 *)(p + 0x10)'     709 w,  7
     `(s16) * (u16 *)(p + 0x12) >> 5'                        709 w,  0  kept
       ... `>> 4', which is the donor's shift                 709 w,  1
     case 0's +0xE store BEFORE the three zero stores        709 w,  0  kept
       ... after them                                         709 w,  6
     the retired node's flag as `->unk_1E |= 0x8000'         709 w,  0  kept
       ... `*(u16 *)(*(u8 **)(p + 0x18) + 0x1E) |= 0x8000'    711 w, 18
       ... the same plain cast at the array site in case 4    711 w, 21

   THE TAIL ROW IS THE LARGEST AND THE LEAST OBVIOUS. Both gates in case 7
   reach the same `if (p12 + 4 >= p10 && p12 * 2 >= p10)' block, and the
   listing's two labels .Ls10_80025B08 / .Ls10_80025B0C look exactly like two
   cross-joined copies -- .Ls10_80025B08 reloads p+0x12 and .Ls10_80025B0C
   does not. They are not: one textual copy reached from both arms gives both
   labels for free, because jump.c redirects the else-arm's branch past the
   reload its own gate has already performed. Writing the block out twice
   costs EIGHT WORDS, since jump2 then cross-joins the copies only from the
   first `slt' onward and each copy keeps its own prologue.

   THE COMPARISON ROW IS THE SAME LEVER docs/matching-levers.md records, with
   the residue it predicts: seven rows that are a uniform $a0/$v1 exchange in
   the tail block with every instruction in place and nothing moved. The
   `slt' operand order in the listing is NOT the source's.

   THE +0x1E ROW IS MEM_IN_STRUCT_P IN THE DIRECTION THAT WANTS THE FIELD.
   `D_800814A0 |= 0x8000' sits beside each node flag update, and the target
   interleaves the two read-modify-writes -- `lhu 0x1E', `lw %lo(D_800814A0)',
   two `ori's, `sh 0x1E', `sw %lo(D_800814A0)'. Through a plain cast
   `true_dependence' refuses to hoist the fixed-address load above the store
   through the pointer, each pair serialises behind its own `nop', and the two
   sites cost two words each. The COMPONENT_REF off `UnkNode *' makes
   MEM_IN_STRUCT_P true and the dependence goes away.

   THE DELTAS OFF func_s43_80025954, for whoever lands the next relink: eight
   cases rather than seven; the +0x14 counter is BUMPED on entry here and
   zeroed inside states 0 and 1, where s43 zeroes it once after the switch,
   and the shared tail is `p+0x16 = 0' instead; state 1 publishes this
   object's dresser with `func_8004491C((UnkNode *)(p - 0x20),
   (u32)func_s10_80025020)' under a once-only `p+0xC & 1' gate that s43 has
   not got; the lock-on z reads the party member's own +0x88 as
   csrc/ovl_dng_s28.c does, not D_800DDC40 with a 0x300000 lift; the lock-on
   arm's velocity is three HALFWORD stores at b+0xE / b+0x12 / b+0x16 while
   the walk arm's is three WORD stores at b->unk_0C / unk_10 / unk_14, and
   both arms are in the same body, so this is not a unit idiom; the walk arm
   has three abs deltas and a `v->z = b->z + 0x20'; states 3 and 4 own a
   32-entry node-pointer array at p+0x1C walked by a DOWN loop from 0x1F whose
   giv is `p + i * 4' with 0x1C left in the MEM displacement; and state 7 has
   no counterpart at all. */
void func_s10_80025090(u8 *p, UnkVec *b, u8 *c)
{
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q4;
    UnkVec *v;
    u16 z;
    s32 i;
    s32 h;
    s32 cx;
    s32 cy;
    s16 xx;
    s16 yy;
    s16 ox;
    UnkVec vv;
    u16 out[4];
    s16 oy;

    s = *(u8 **)(p + 0x0);
    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    *(s16 *)(p + 0x14) = *(u16 *)(p + 0x14) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0xE) = (*(u16 *)(s + 0x2A) >> 9) & 7;
        *(s16 *)(p + 0x14) = 0;
        *(s16 *)(p + 0x16) = 0;
        *(s32 *)(p + 0x18) = 0;
        for (i = 0x1F; i >= 0; i--)
        {
            *(s32 *)(p + 0x1C + i * 4) = 0;
        }
        *(s32 *)(c + 0xC) = 0x808080;
        /* fall through */
    case 1:
        o = s - 0x20;
        if (func_8003DE58(*(u8 **)(*(u8 **)(o + 0xC) + 0x8), (UnkSlot *)*(u8 **)(o + 0xC),
                          (s16 *)out, 0) == 0 &&
            (*(u16 *)(*(u8 **)(o + 0xC) + 0x14) & 0x8000) == 0)
        {
            break;
        }
        w = *(u8 **)(o + 0x8);
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(w + 0x2);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(w + 0x6);
        z = *(u16 *)(w + 0xA);
        *(s16 *)((u8 *)b + 0xA) = z;
        if ((*(u16 *)(*(u8 **)(o + 0xC) + 0x14) & 0x8000) == 0)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + out[0];
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + out[1];
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + out[2];
        }
        else
        {
            *(s16 *)((u8 *)b + 0xA) = z - 0x40;
        }
        if ((*(u16 *)(p + 0xC) & 0x1) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)func_s10_80025020);
            *(u16 *)(p + 0xC) |= 0x1;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (*(u8 **)(s + 0x60) != NULL)
        {
            v = (UnkVec *)*(u8 **)(*(u8 **)(s + 0x60) - 0x18);
            out[0] = abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)((u8 *)b + 0x6));
            out[2] = abs(*(s16 *)(*(u8 **)(s + 0x60) + 0x88) - *(s16 *)((u8 *)b + 0xA));
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                if ((s16)out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = (s16) * (u16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                *(s16 *)(p + 0x12) = 1;
            }
            *(s16 *)((u8 *)b + 0xE) =
                (*(s16 *)((u8 *)v + 0x2) - *(s16 *)((u8 *)b + 0x2)) / *(s16 *)(p + 0x12);
            *(s16 *)((u8 *)b + 0x12) =
                (*(s16 *)((u8 *)v + 0x6) - *(s16 *)((u8 *)b + 0x6)) / *(s16 *)(p + 0x12);
            *(s16 *)((u8 *)b + 0x16) =
                (*(s16 *)(*(u8 **)(s + 0x60) + 0x88) - *(s16 *)((u8 *)b + 0xA)) /
                *(s16 *)(p + 0x12);
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        else
        {
            q4 = *(u8 **)(o + 0xC);
            xx = q4[0x24];
            yy = q4[0x25];
            ox = xx;
            oy = yy;
            for (i = 0; i < 8; i++)
            {
                cx = xx;
                cy = yy;
                if ((s16)func_800A44E0((cx << 6) & 0xFFFFFFC0, (cy << 6) & 0xFFFFFFC0,
                                       *(s16 *)(s + 0x88),
                                       (s16)(*(s16 *)(p + 0xE) << 9)) != 0)
                {
                    break;
                }
                h = func_800BCB04(((cx + D_8006CCD8[*(s16 *)(p + 0xE)]) << 6) + 0x20 & 0xFFE0,
                                  ((cy + D_8006CCE8[*(s16 *)(p + 0xE)]) << 6) + 0x20 & 0xFFE0,
                                  (s16)(*(u16 *)(s + 0x88) - 0x20));
                if ((s16)h >= 0x201)
                {
                    break;
                }
                if ((s16)(h - *(u16 *)(s + 0x88)) < -0x3F)
                {
                    break;
                }
                xx = xx + (D_8006CCD8[*(s16 *)(p + 0xE)] & 0xFFFF);
                yy = yy + (D_8006CCE8[*(s16 *)(p + 0xE)] & 0xFFFF);
                oy = yy;
                ox = xx;
            }
            v = &vv;
            *(s16 *)((u8 *)v + 0x2) = ox * 64 + (D_8006CCD8[*(s16 *)(p + 0xE)] + 1) * 32;
            *(s16 *)((u8 *)v + 0x6) = oy * 64 + (D_8006CCE8[*(s16 *)(p + 0xE)] + 1) * 32;
            *(s16 *)((u8 *)v + 0xA) = *(u16 *)((u8 *)b + 0xA) + 0x20;
            out[0] = abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)((u8 *)b + 0x6));
            out[2] = abs(*(s16 *)((u8 *)v + 0xA) - *(s16 *)((u8 *)b + 0xA));
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                if ((s16)out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = (s16) * (u16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                *(s16 *)(p + 0x12) = 1;
            }
            b->unk_0C = (v->unk_00 - b->unk_00) / *(s16 *)(p + 0x12);
            b->unk_10 = (v->unk_04 - b->unk_04) / *(s16 *)(p + 0x12);
            b->unk_14 = (v->unk_08 - b->unk_08) / *(s16 *)(p + 0x12);
            *(s16 *)(p + 0xA) = 7;
        }
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0x14) = 0;
        break;
    case 2:
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
        *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            v = (UnkVec *)*(u8 **)(*(u8 **)(s + 0x60) - 0x18);
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)v + 0x2);
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)v + 0x6);
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)(*(u8 **)(s + 0x60) + 0x88);
            *(s32 *)(p + 0x18) = (s32)func_s10_800243E0(b);
            func_800A56E0(0x300);
        }
        else
        {
            func_s10_800242A0(p, b);
        }
        break;
    case 3:
        if (*(s16 *)(p + 0x10) >= 0x10)
        {
            for (i = 0x1F; i >= 0; i--)
            {
                *(s32 *)(p + 0x1C + i * 4) = (s32)func_s10_80024790(b, i);
            }
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 4:
        if ((*(u16 *)(p + 0x10) & 0x3) == 0)
        {
            func_s10_80024550(b);
        }
        if (*(s16 *)(p + 0x10) >= 0x20)
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            if (*(u8 **)(p + 0x18) != NULL)
            {
                (*(UnkNode **)(p + 0x18))->unk_1E |= 0x8000;
                D_800814A0 |= 0x8000;
                *(s32 *)(p + 0x18) = 0;
            }
            for (i = 0x1F; i >= 0; i--)
            {
                if (*(u8 **)(p + 0x1C + i * 4) != NULL)
                {
                    (*(UnkNode **)(p + 0x1C + i * 4))->unk_1E |= 0x8000;
                    D_800814A0 |= 0x8000;
                    *(s32 *)(p + 0x1C + i * 4) = 0;
                }
            }
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x10) >= 0x10)
        {
            func_8009CE1C(*(u8 **)(s + 0x60), 0x13, p[0x9], 1, (s16)(*(u16 *)(p + 0xE) << 9),
                          (u32)s, 1);
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        if (*(s16 *)(p + 0x16) == 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    case 7:
        if (*(s16 *)(p + 0x10) < 0x5)
        {
            if (*(s16 *)(p + 0x12) >= *(s16 *)(p + 0x10))
            {
                *(s16 *)((u8 *)b + 0x2) =
                    *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE) * *(u16 *)(p + 0x10);
                *(s16 *)((u8 *)b + 0x6) =
                    *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12) * *(u16 *)(p + 0x10);
                *(s16 *)((u8 *)b + 0xA) =
                    *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16) * *(u16 *)(p + 0x10);
                func_s10_80024130(p, b);
                *(s16 *)((u8 *)b + 0x2) =
                    *(u16 *)((u8 *)b + 0x2) - *(u16 *)((u8 *)b + 0xE) * *(u16 *)(p + 0x10);
                *(s16 *)((u8 *)b + 0x6) =
                    *(u16 *)((u8 *)b + 0x6) - *(u16 *)((u8 *)b + 0x12) * *(u16 *)(p + 0x10);
                *(s16 *)((u8 *)b + 0xA) =
                    *(u16 *)((u8 *)b + 0xA) - *(u16 *)((u8 *)b + 0x16) * *(u16 *)(p + 0x10);
                break;
            }
        }
        else if (*(s16 *)(p + 0x12) >= *(s16 *)(p + 0x10))
        {
            if (*(s16 *)(p + 0x12) < 0x4)
            {
                *(s16 *)((u8 *)b + 0x2) =
                    *(u16 *)((u8 *)b + 0x2) + *(s16 *)((u8 *)b + 0xE) * (*(s16 *)(p + 0x12) + 1);
                *(s16 *)((u8 *)b + 0x6) =
                    *(u16 *)((u8 *)b + 0x6) + *(s16 *)((u8 *)b + 0x12) * (*(s16 *)(p + 0x12) + 1);
                *(s16 *)((u8 *)b + 0xA) =
                    *(u16 *)((u8 *)b + 0xA) + *(s16 *)((u8 *)b + 0x16) * (*(s16 *)(p + 0x12) + 1);
                func_s10_80024130(p, b);
                *(s16 *)((u8 *)b + 0x2) =
                    *(u16 *)((u8 *)b + 0x2) - *(u16 *)((u8 *)b + 0xE) * *(u16 *)(p + 0x12);
                *(s16 *)((u8 *)b + 0x6) =
                    *(u16 *)((u8 *)b + 0x6) - *(u16 *)((u8 *)b + 0x12) * *(u16 *)(p + 0x12);
                *(s16 *)((u8 *)b + 0xA) =
                    *(u16 *)((u8 *)b + 0xA) - *(u16 *)((u8 *)b + 0x16) * *(u16 *)(p + 0x12);
            }
            else
            {
                *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(s16 *)((u8 *)b + 0xE) * 5;
                *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(s16 *)((u8 *)b + 0x12) * 5;
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(s16 *)((u8 *)b + 0x16) * 5;
                func_s10_80024130(p, b);
                *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) - *(s16 *)((u8 *)b + 0xE) * 4;
                *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) - *(s16 *)((u8 *)b + 0x12) * 4;
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) - *(s16 *)((u8 *)b + 0x16) * 4;
            }
            break;
        }
        if (*(s16 *)(p + 0x10) <= *(s16 *)(p + 0x12) + 4 &&
            *(s16 *)(p + 0x12) * 2 >= *(s16 *)(p + 0x10))
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        }
        else
        {
            *(s16 *)(p + 0xA) = 6;
            *(s16 *)(p + 0x10) = 0;
        }
        break;
    }
    *(s16 *)(p + 0x16) = 0;
}
