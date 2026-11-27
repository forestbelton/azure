#include "common.h"

void func_800478B8(u8 *);
s32 func_8004491C(UnkNode *, u32);
extern u8 D_80045340[];
extern u32 D_800814A0;

/* UNIT-LOCAL ALIAS, AND IT MUST STAY ONE. DO NOT "FIX" THIS BY EDITING
   func_800A4688's OWN DECLARATION.

   Arguments 3 and 4 are signed here where the callee's definition says u16.
   That looks like a tree-wide inconsistency to repair, and it is not: this
   is load-bearing (the u16 spelling emits `andi $a2, ..., 0xFFFF' and an
   `lhu $a3' where the target has `sll'/`sra $a2' and a bare `lh $a3'), and
   func_800A4688 is DEFINED at csrc/ovl_dungeon_8009F644.c:4167 with u16 --
   a landed, byte-exact body in a unit that is 100% complete, 82 of 82
   functions. Checked 2026-11-26.

   So the two declarations genuinely differ, the one that cannot move is in a
   finished block, and a per-unit alias is the right answer rather than a
   compromise -- the same situation as bzero's two incompatible declarations.
   Different translation units seeing different prototypes is a real property
   of this codebase, not a defect to tidy. */
s32 func_800A4688_s(u16, u16, s16, s16, s32) __asm__("func_800A4688");
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u8 D_800DE938[];
extern u8 D_800DED28[];
UnkNode *func_8003FD64(s32, void *);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
s32 rand(void);
void func_s04_8002498C(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s04_80024004(u8 *p, UnkVec *b, u8 *c);

void func_s04_80024004(u8 *p, UnkVec *b, u8 *c)
{
    UnkVec v;
    u8 *s;
    u8 *o;
    u8 *w;
    UnkNode *n;
    u8 *q;
    u8 *m;
    u8 *e;
    s32 r;
    s32 i;
    s32 j;
    s32 dx;
    s32 dy;
    s32 ax;
    s32 ay;
    s32 d;
    s32 gi;
    s32 ox;
    s32 oy;
    s32 k;
    s32 h;
    s16 t;

    s = *(u8 **)(p + 0x0);
    o = *(u8 **)(s - 0x14);
    j = *(u16 *)(s + 0x2A) >> 8;
    dx = *(s16 *)((j & 0xE) + (s32)D_8006CCD8);
    dy = *(s16 *)((j & 0xE) + (s32)D_8006CCE8);
    t = *(u16 *)(p + 0x50) - 1;
    *(s16 *)(p + 0x50) = t;
    w = s - 0x20;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        b->unk_00 = *(s32 *)(*(u8 **)(w + 0x8) + 0x0);
        b->unk_04 = *(s32 *)(*(u8 **)(w + 0x8) + 0x4);
        b->unk_08 = *(s32 *)(*(u8 **)(w + 0x8) + 0x8);
        b->unk_0C = dx << 19;
        b->unk_10 = dy << 19;
        r = func_800A05A4(s, *(u8 *)(o + 0x24), *(u8 *)(o + 0x25), *(s16 *)(s + 0x2A),
                          (s16)func_800A3820(4));
        *(s32 *)(s + 0x60) = r;
        if (r == 0)
        {
            *(s16 *)((u8 *)&v + 0x2) = (*(u8 *)(o + 0x24) + dx * func_800A3820(4)) * 64 + 0x20;
            *(s16 *)((u8 *)&v + 0x6) = (*(u8 *)(o + 0x24) + dy * func_800A3820(4)) * 64 + 0x20;
            *(s16 *)((u8 *)&v + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)&v + 0x2), *(u16 *)((u8 *)&v + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)&v + 0xA) > 0)
            {
                *(s16 *)((u8 *)&v + 0xA) = 0;
            }
            i = 0;
            ay = 0;
            ax = 0;
            for (; i < func_800A3820(4); i++)
            {
                j = (*(u8 *)(o + 0x24) + ax) * 64 + 0x20;
                h = (*(u8 *)(o + 0x25) + ay) * 64 + 0x20;
                if ((s16)func_800A4688_s((u16)j, (u16)h, func_800BCB04((u16)j, (u16)h, -0x400),
                                         *(s16 *)(s + 0x2A), *(s32 *)(s + 0x60)) != 0)
                {
                    break;
                }
                if (!((s16)func_800BCB04((u16)j, (u16)h,
                                         *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30) < 0x200))
                {
                    break;
                }
                ay += dy;
                ax += dx;
            }
            j = dx * i;
            h = dy * i;
        }
        else
        {
            n = (UnkNode *)((u8 *)r - 0x20);
            v = *n->unk_08;
            m = (u8 *)n->unk_0C;
            j = *(u8 *)(m + 0x24) - *(u8 *)(o + 0x24);
            h = *(u8 *)(m + 0x25) - *(u8 *)(o + 0x25);
            if ((*(u16 *)(m + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s16 *)(p + 0xA) = 1;
                *(s16 *)(p + 0x50) = 0;
                break;
            }
        }
        i = __builtin_abs(j);
        d = __builtin_abs(h);
        if (i < d)
        {
            i = d;
        }
        if (i < 2)
        {
            j = 0;
            h = 3;
        }
        else
        {
            j = 1;
            h = 0;
        }
        k = *(s16 *)(*(u8 **)(w + 0x8) + 0xA);
        for (; j < i; j++)
        {
            for (; h < 4; h++)
            {
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    n->unk_10 = (u32)func_s04_8002498C;
                    q = (u8 *)n->unk_0C;
                    gi = h * 16;
                    ox = dx * gi + 0x20;
                    oy = dy * gi + 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) = (*(u8 *)(o + 0x24) + j * dx) * 64 + ox;
                    /* Both `n++; n--;' pairs below are DEVICES: they compile
                       to nothing (combine cancels the two addiu) and exist
                       only for the four weighted references each adds to
                       `n', which is what puts the n->unk_10 store in the
                       first multiply's stall window. See the park header. */
                    n++;
                    n--;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) = (*(u8 *)(o + 0x25) + j * dy) * 64 + oy;
                    n++;
                    n--;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) =
                        func_800BCB04(*(u16 *)((u8 *)n->unk_08 + 0x2),
                                      *(u16 *)((u8 *)n->unk_08 + 0x6),
                                      *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
                    e = (u8 *)n + 0x20;
                    if (*(s16 *)((u8 *)n->unk_08 + 0xA) >= 0x200)
                    {
                        *(s16 *)((u8 *)n->unk_08 + 0xA) = k;
                    }
                    k = *(s16 *)((u8 *)n->unk_08 + 0xA);
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x1000;
                    *(u8 **)(q + 0x0) = D_800DE938;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DE938 + 0x4);
                    *(s32 *)(q + 0xC) = 0x808080;
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = j * 4 + h * 2;
                    *(s16 *)(e + 0x4E) = 0;
                    *(s16 *)(e + 0x4C) = 0;
                }
            }
            h = 0;
        }
        *(s16 *)(p + 0x50) = i * 4 + 2;
        if (*(u8 **)(s + 0x60) != NULL)
        {
            n = func_8003FD64(0x112, D_80083498);
            if (n != NULL)
            {
                q = (u8 *)n->unk_0C;
                n->unk_10 = (u32)func_s04_8002498C;
                *n->unk_08 = v;
                *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x2000;
                *(s16 *)(q + 0x10) = 0;
                *(u8 **)(q + 0x0) = D_800DE938;
                *(u16 *)(q + 0x14) |= 0xC;
                *(s32 *)(q + 0x8) = *(s32 *)(D_800DE938 + 0x4);
                *(u8 *)(q + 0x4) = 0;
                *(u8 *)(q + 0x5) = 0;
                *(s32 *)(q + 0xC) = 0x808080;
                e = (u8 *)n + 0x20;
                *(u8 **)((u8 *)n + 0x20) = p;
                *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50);
                *(s16 *)(e + 0x4E) = 1;
                *(s16 *)(e + 0x4C) = 0;
            }
            for (j = 0x28; j >= 0; j--)
            {
                n = func_8003FD64(0x312, D_80083498);
                if (n != NULL)
                {
                    q = (u8 *)n->unk_0C;
                    n->unk_10 = (u32)func_s04_8002498C;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) =
                        *(u16 *)((u8 *)&v + 0x2) + (rand() & 0x3F) - 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) =
                        *(u16 *)((u8 *)&v + 0x6) + (rand() & 0x3F) - 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) =
                        *(u16 *)((u8 *)&v + 0xA) - rand() % 72 - 0x10;
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x1000;
                    *(s16 *)(q + 0x10) = 0x60;
                    *(u8 **)(q + 0x0) = D_800DED28;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DED28 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(s32 *)(q + 0xC) = 0x606060;
                    e = (u8 *)n + 0x20;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50) + rand() % 12 + 2;
                    *(s16 *)(e + 0x4E) = 0;
                    *(s16 *)(e + 0x4C) = 0;
                }
            }
            *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) + 0x16;
        }
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
        if (t >= 0x16)
        {
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
            *(s16 *)((u8 *)b + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)b + 0xA) > 0)
            {
                *(s16 *)((u8 *)b + 0xA) = 0;
            }
        }
        if (*(s16 *)(p + 0x50) < 0)
        {
            if (*(u8 **)(s + 0x60) != NULL)
            {
                func_8009CE1C(*(u8 **)(s + 0x60), 8, *(u8 *)(p + 0x9), 1, *(s16 *)(s + 0x2A),
                              (u32)s, 2);
            }
            *(s16 *)(p + 0x50) = 0x10;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 2:
        if ((*(s16 *)(p + 0x52) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x52) = *(u16 *)(p + 0x52) & 0x7FFF;
        }
        else if (t <= 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}


/* The 0x112/0x312 debris node's per-frame step, installed as the +0x10 step at
   three sites by func_s04_80024004 (still an INCLUDE_ASM stub -- parked at
   docs/dng-parks/func_s04_80024004.c), so the four-argument signature is fixed
   by those sites taking its address and `d' is unused. Sets bit 0x8000 in the
   +0x52 halfword of the record at the actor's +0x0, then runs a two-case
   compare chain on +0x4C: state 0 counts the +0x48 timer down and, when it
   expires, re-registers the renderable through func_8004491C, reloads the timer
   from +0x4E and advances to state 1; state 1 counts the same timer down, hands
   the renderable to func_800478B8 and reloads from +0x4E when it expires, then
   retires the actor once the renderable's +0x14 reports 0x6000.
   66 words, 0 differing, FIRST COMPILE. One-member family (dngfam).

   DONOR: csrc/ovl_dng_s08.c func_s08_80024688 (84 words), which `dngcallee'
   named at 4 of 4 symbols; csrc/ovl_dng_s09.c func_s09_80024C84 and
   csrc/ovl_dng_s12.c func_s12_80024850 are the same body. Frame and save list
   are identical (-0x20, s0/s1/ra), but this relink reverses which parameter
   gets the low callee-saved register -- $s0 holds `p' and $s1 holds `c' here,
   where the donor has them the other way round, because this relink never
   touches `b' at all. That costs nothing: it is the allocator following the
   parameter it actually uses.

   THREE FACTS, all priced one at a time from this finished 66-word body:

   1. THE TWO STATES SPELL THE SAME DECREMENT DIFFERENTLY, AND IT IS WORTH A
      WORD. State 0 tests the NEW value (`*(s16 *)(p + 0x48) = *(u16 *)(p +
      0x48) - 1;' then `if (*(s16 *)(p + 0x48) <= 0)', which cse forwards into
      `addiu'/`sh'/`sll'/`bgtz'); state 1 tests the OLD value and must be
      written as the post-decrement `if ((*(s16 *)(p + 0x48))-- <= 0)'. State
      1 spelled state 0's way is 67 words / 4 aligned differences, with an
      extra `sh' and the `addiu' writing the wrong register. The tell is in
      the listing: in state 1 the `sh' of the decremented value sits in the
      `bgtz' DELAY SLOT, so it is unconditional while the test is of the value
      before it.
   2. STATE 0's LAST TWO STORES GO +0x48 THEN +0x4C -- 4 aligned differences
      the other way round, same word count. The emitted order is the same
      either way (`sh' +0x48, then `sh' +0x4C in the `j' delay slot) but the
      two LOADS swap, so this is a case where the listing's store order is
      readable and its load order is not.
   3. MEASURED FREE, so NOT the reason this lands: the read width on +0x4C and
      +0x4E. `*(u16 *)' and `*(s16 *)' both give 66 words / 0 aligned
      differences at every one of the four sites, because each value only
      feeds a halfword store or an increment. The `*(u16 *)' spelling is kept
      because it is the family idiom, not because it was measured to matter. */
void func_s04_8002498C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(u16 *)(*(u8 **)p + 0x52) |= 0x8000;
    switch (*(s16 *)(p + 0x4C))
    {
    case 0:
        *(s16 *)(p + 0x48) = *(u16 *)(p + 0x48) - 1;
        if (*(s16 *)(p + 0x48) <= 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(p + 0x48) = *(u16 *)(p + 0x4E);
            *(s16 *)(p + 0x4C) = *(u16 *)(p + 0x4C) + 1;
        }
        break;
    case 1:
        if ((*(s16 *)(p + 0x48))-- <= 0)
        {
            func_800478B8(c);
            *(s16 *)(p + 0x48) = *(u16 *)(p + 0x4E);
        }
        if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
