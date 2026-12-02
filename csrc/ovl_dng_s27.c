#include "common.h"

s32 func_8004491C(UnkNode *, u32);
void func_800478B8(u8 *);
s32 func_8009D218_2(u8 *, s32) __asm__("func_8009D218");
s32 func_800A6870(s16);
void func_800AD4D0(u8 *);
s32 func_800AD568(u8 *);
UnkNode *func_800B4C7C(u16, u8 *, s16, s16);
void func_8003DB94(void *, void *, s32);
UnkNode *func_8003FC64(s32);
void func_s27_80024050(u8 *p, u8 k);
void func_s27_800240EC(void);
void func_s27_8002417C(u8 *p, UnkVec *b, u8 *c, u8 *d);
UnkNode *func_s27_800241F8(u8 *v, UnkVec *q);
s32 func_s27_800249B4(u8 *p, UnkVec *b, u8 *c);
s32 func_s27_80024B34(u8 *p, UnkVec *b, u8 *c);
s32 func_s27_80024C84(u8 *p, UnkVec *b, u8 *c);
s32 func_s27_80024DF4(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern u8 D_80045340[];
extern u32 D_800814A0;
extern u8 D_800DEC70[];
extern u8 D_s27_8002588C[];
void func_80067F20(u32 *, s32, s32, s32, s32);

typedef struct UnkDngS14LineSP
{
    u8 pad_00[0x18];
    u8 *unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
    u16 unk_66;
    u16 unk_68;
    u8 pad_6A[0x2];
    u16 unk_6C;
    u16 unk_6E;
    u16 unk_70;
    u8 pad_72[0x12];
    s32 unk_84;
    s32 unk_88;
    u8 pad_8C[0x28];
    s32 unk_B4;
    u8 pad_B8[0x20];
    u16 unk_D8;
    u16 unk_DA;
    u16 unk_DC;
    u16 unk_DE;
    u8 pad_E0[0x14];
    s32 unk_F4;
    s32 unk_F8;
} UnkDngS14LineSP;

/* Raise the actor's +0x64 pool by func_800A6870's scale of the second
   parameter plus 8, a quarter more when the actor's +0x28 has bit 2, then
   republish it with func_800AD568, float the 0x8004 number and refresh with
   func_800AD4D0. All of it gated on func_8009D218 coming back zero.
   39 words, 0 differing.

   No carved twin above 0.500 (dngtwin.py); main.bin:func_804025F8 sits at
   0.667 and its code was read for the shape, but NO SYMBOL NAME is taken
   from it -- main.bin is not resident alongside DUNGEON.BIN, so a name out
   of its slot would be a lie here.

   TWO SPELLINGS TAKEN FROM csrc/ovl_dng_s18.c's func_s18_800240B8 AND
   RE-MEASURED HERE: the second parameter is `u8', which is what makes the
   `andi $a0, $s1, 0xFF' ahead of func_800A6870 the parameter's own
   truncation rather than a mask; and func_8009D218 is reached through the
   project's TWO-argument alias, because the landed three-argument
   definition's third argument is not passed at this site.

   THE SPELLING THAT TOOK THIS FROM 30 DIFFERING TO 0 IS THE PAIR OF `s16'
   LOCALS WITH THE PLAIN `u = t;' AHEAD OF THE GATE. The target keeps the
   scale in $v1 and the applied amount in $a1 and copies one to the other in
   the `beqz' delay slot, so they are TWO variables and gcc must not coalesce
   them. Measured, all on this body:
     `s16 t; s16 u;' with `u = t;' before an else-less gate   39 w,  0
     `s32 t; s16 u;' with `((s16)t >> 2)'                     39 w,  0
     `s32 t; s32 u;' -- gcc coalesces the copy away           38 w, 28 (8 aligned)
     one variable, `t += (s16)t >> 2;' then `u = t;'          38 w, 28
     `s16 t; s32 u;' with a two-armed if/else                 40 w, 29 (11 aligned)
     `s16 t; s32 u;' with `u = t + (t >> 2)' in a two-armed
       if/else -- the extra sign extension of the addend      42 w, 30 (15 aligned) */
s32 func_s27_80024610(u8 *p, UnkVec *b, u8 *c, s16 w, s32 e, s32 *t, u8 g, s16 h);
s32 rand(void);
s32 func_800644B8(s32);
s32 func_80064584(s32);

void func_s27_80024050(u8 *p, u8 k)
{
    s16 t;
    s16 u;

    if (func_8009D218_2(p, 4) == 0)
    {
        t = func_800A6870(k) + 8;
        u = t;
        if ((p[0x28] & 4) != 0)
        {
            u = t + (t >> 2);
        }
        *(s16 *)(p + 0x64) = *(u16 *)(p + 0x64) + u;
        func_800AD568(p);
        func_800B4C7C(0x8004, p, *(s16 *)(p + 0x64), 1);
        func_800AD4D0(p);
    }
}

/* Paint the two 1x1 VRAM texels this effect's sprite samples: transparent
   black at (0x340, 0x100) and opaque white at (0x340, 0x180), then DrawSync.
   36 words, 0 differing.

   func_800672D8 and func_80067014 ARE `LoadImage' AND `DrawSync' --
   splat/common_syms.txt names both, they come from psyq/include/libgpu.h
   through common.h, and they need no declaration here. The pixel is ONE
   halfword on the stack whose address `&px' is what gcc keeps in $s1 across
   both calls. */
void func_s27_800240EC(void)
{
    RECT r;
    u16 px;

    px = 0;
    setRECT(&r, 0x340, 0x100, 1, 1);
    LoadImage(&r, (u_long *)&px);
    px = 0xFC00;
    setRECT(&r, 0x340, 0x180, 1, 1);
    LoadImage(&r, (u_long *)&px);
    DrawSync(0);
}

/* The 0x212 sprite's own step function: bump the owning node's +0x14 frame
   counter, hand the renderable to func_800478B8, and when its +0x14 reports
   0x6000 mark the owning actor retired and set the same bit in D_800814A0.
   31 words, 0 differing.

   This is the landed func_s10_80024374 in csrc/ovl_dng_s10.c (0.862 by
   dngtwin.py) plus the four-word counter bump on `*(u8 **)(p + 0x0)' at the
   front; that twin's note about D_800814A0 being the PLAIN scalar rather than
   an array alias holds here too and is what gives the `lui' / `lw %lo' pair.
   Measured and FREE at 31 words / 0 differing, so it is NOT the reason this
   lands: reading the counter back through `*(s16 *)' instead of `*(u16 *)'
   for the `+ 1'. */
void func_s27_8002417C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s16 *)(*(u8 **)(p + 0x0) + 0x14) = *(u16 *)(*(u8 **)(p + 0x0) + 0x14) + 1;
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* Spawn the 0x212 node that carries one of the effect's ten sprites: white
   renderable, the 0x7E09 sprite, 0x1000 scale both ways, the +0x14 0x100 bit,
   D_80045340 as its dresser and func_s27_8002417C as its per-frame step, with
   the caller's node saved at +0x20 and the position copied off q. Returns the
   node, or NULL when the allocator refuses. 58 words, 0 differing.

   THE ONE SPELLING FACT, measured on this body: the NULL exit is an `else'
   arm AFTER the whole gate, not an early return. Written as
   `if (n == NULL) { return NULL; }' ahead of the body it is 58 words and 5
   aligned differences (38 unaligned) -- jump.c's `if (foo) bar; else break'
   transform then swaps the two blocks and inverts the branch, because the
   body ends in a jump to the return label and the early-return block is a
   simplejump. With the arms this way round the SAME transform fires in the
   other direction and lands the target's layout exactly.

   Derived from the landed func_s14_8002425C in csrc/ovl_dng_s14.c (0.828 by
   dngtwin.py) with that body's three devices stripped: no `+0x24 = 0' store,
   no rand() jitter and no 0x60 bit on +0x10. That twin's own documented fact
   -- the +0x20 store FIRST inside the gate -- is INVERTED here: written first
   it is 10 aligned differences, and third (after the +0x10 step pointer and
   the `m = n->unk_0C' load) it is 5. A separate local for the second
   `n->unk_08' pointer, rather than reusing `m', is worth another 5. */
UnkNode *func_s27_800241F8(u8 *v, UnkVec *q)
{
    UnkNode *n;
    u8 *m;
    u8 *m2;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s27_8002417C;
        m = (u8 *)n->unk_0C;
        *(u8 **)((u8 *)n + 0x20) = v;
        m[0xE] = 0x80;
        m[0xD] = 0x80;
        m[0xC] = 0x80;
        func_8003DB94(m, D_800DEC70, 0);
        *(s16 *)(m + 0x1E) = 0x1000;
        *(s16 *)(m + 0x1C) = 0x1000;
        *(s16 *)(m + 0x12) = 0x7E09;
        *(u16 *)(m + 0x14) |= 0x100;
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

/* The step function func_s27_8002443C registers on each of the effect's ten
   0x212 sprite nodes: bump the owning node's +0x14 frame counter, add the
   per-sprite drift at the payload's +0x6 to its +0x4 sweep, and once that
   sweep has fallen below -0x80 re-seed the sprite -- a fresh rand()%4096
   angle puts the mover's x/z on the unit circle around the payload's
   +0x8/+0xA centre, the sweep climbs back by 0x80 and the drift is re-rolled
   as -6 - rand()%5. Then publish the vertical as +0xC plus the sweep, hand
   the renderable to func_800478B8, and when its +0x14 reports either 0x6000
   bit re-dress it from D_800DEC70. 87 words, 0 differing, FIRST COMPILE.

   Written from the listing plus the landed func_s27_8002417C in this unit --
   the `*(s16 *)(*(u8 **)(p + 0x0) + 0x14)' counter bump is that body's front
   four words verbatim. No twin: dngtwin.py --unit ovl_dng_s27 reports
   nothing above 0.62 for any function in this object and xsibs.py at
   --min-words 18 --ratio 0.70 finds nothing.

   THREE SPELLINGS PRICED ON THIS BODY, all against 87 words / 0 differing:
     `(func_800644B8(r) >> 7)' for `((func_800644B8(r) << 1) >> 8)'
       -- arithmetically the same shift for these magnitudes, but gcc emits
       ONE `sra 7' for it where the target has `sll 1' / `sra 8'
                                                 85 words, 53 differing
     the b+0xA publish moved AFTER func_800478B8  88 words, 24 differing
     the 0x80 sweep bump written after the drift
       re-roll instead of before it               87 words,  9 differing
   MEASURED AND FREE, so NOT the reason this lands: spelling the gate
   `(s16)*(u16 *)(p + 0x4) < -0x80' instead of reading the field back as
   `*(s16 *)(p + 0x4)' -- cse serves both from the just-stored register and
   both give the `sll 16' / `sra 16' / `slti -0x80'. */
void func_s27_800242E0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 r;

    *(s16 *)(*(u8 **)(p + 0x0) + 0x14) = *(u16 *)(*(u8 **)(p + 0x0) + 0x14) + 1;
    *(s16 *)(p + 0x4) = *(u16 *)(p + 0x4) + *(u16 *)(p + 0x6);
    if (*(s16 *)(p + 0x4) < -0x80)
    {
        r = rand() % 4096;
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(p + 0x8) + ((func_800644B8(r) << 1) >> 8);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(p + 0xA) + ((func_80064584(r) << 1) >> 8);
        *(s16 *)(p + 0x4) = *(u16 *)(p + 0x4) + 0x80;
        *(s16 *)(p + 0x6) = -6 - rand() % 5;
    }
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)(p + 0xC) + *(u16 *)(p + 0x4);
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        func_8003DB94(c, D_800DEC70, 0);
    }
}

UnkNode *func_s27_8002443C(u8 *v, UnkVec *q, s16 k, s16 a);

/* ovl_dng_s27, the child-sprite spawner of the 0x7E09 effect. 117 words /
   0 differing. LANDED by agent-h284, 2026-11-26, out of docs/dng-parks.

   THE RESIDUE -- the `%lo' addiu scheduled LAST here and FIRST in the
   target, 2 aligned rows at 117/117, carried identically by the sibling
   func_s25_800244A0 -- is `birthing_insn_p''s LAUNCH_PRIORITY boost in
   sched1, and the cure is to TAKE THE BOOST AWAY by giving the pseudo that
   holds the symbol address a SECOND, NON-CONSTANT set, so that
   reg_n_sets != 1. Here `t' is the function address and then, eight
   statements later, the `q + 0x2' load. Both halves live only in
   caller-saved windows, so the shared pseudo costs no register.

   agent-h229's analysis of the mechanism was right and its conclusion was
   wrong: it read the boost correctly but took the only escape to be a
   single-set CURSOR, which does fix the rotation and costs a sixth
   callee-saved register (119 w / 25 rows). The other escape is to unboost
   the ADDRESS pseudo, which is free. Two ways that do not work, both
   measured: a second set that is another CONSTANT (cse propagates both, the
   boost still fires -- h229's `fptr' reused for D_80045340, 117 w / 2), and
   a DEAD second set (flow deletes it in the same pass that counts
   reg_n_sets). A second set whose value needs a CALLEE-SAVED register --
   `r', `m', `m2' -- unboosts correctly but buys a sixth register instead
   (119 w / 25), so the second set has to be a short-lived value that is not
   live across a call.

   THE PAYLOAD CURSOR MUST STILL REUSE THE PARAMETER `v', for the reason
   h229 recorded: with two pseudos there is no anti-dependence holding
   `sw v, 0x20(n)' ahead of `addiu cursor, n, 0x20', sched hoists the addiu
   above the store, and the overlapping live ranges take a sixth register.

   `return n' INSIDE the then-arm and `return NULL' after the gate is the
   shape; the else-arm form is the landed func_s27_800241F8's shape in this
   same unit, so that fact inverts between two bodies 0x244 apart.

   `func_8003DB94(m, D_800DEC70, (s16)(a % 16))' -- the third argument is
   sign-extended at the call, which with the unit's `s32' third parameter
   needs the explicit cast. Declaring that parameter `s16' emits the same
   code; the cast was preferred because it leaves the two landed callers of
   func_8003DB94 in this unit untouched.
*/
UnkNode *func_s27_8002443C(u8 *v, UnkVec *q, s16 k, s16 a)
{
    UnkNode *n;
    u8 *m;
    u8 *m2;
    s32 r;
    s32 t;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        t = (s32)func_s27_800242E0;
        n->unk_10 = (u32)t;
        *(u8 **)((u8 *)n + 0x20) = v;
        v = (u8 *)n + 0x20;
        *(s16 *)(v + 0x4) = k;
        *(s16 *)(v + 0x6) = -6 - rand() % 5;
        t = *(u16 *)((u8 *)q + 0x2);
        *(s16 *)(v + 0x8) = t;
        *(s16 *)(v + 0xA) = *(u16 *)((u8 *)q + 0x6);
        *(s16 *)(v + 0xC) = *(u16 *)((u8 *)q + 0xA);
        m = (u8 *)n->unk_0C;
        m[0xE] = 0;
        m[0xD] = 0;
        m[0xC] = 0;
        *(s16 *)(m + 0x12) = 0x7E09;
        *(u16 *)(m + 0x14) |= 0xC;
        *(u16 *)(m + 0x10) |= 0x20;
        *(u16 *)(m + 0x14) |= 0x100;
        func_8003DB94(m, D_800DEC70, (s16)(a % 16));
        *(s16 *)(m + 0x1E) = 0x1000;
        *(s16 *)(m + 0x1C) = 0x1000;
        func_8004491C(n, (u32)D_80045340);
        m2 = (u8 *)n->unk_08;
        r = rand() % 4096;
        *(s16 *)(m2 + 0x2) = *(u16 *)(v + 0x8) + ((func_800644B8(r) << 1) >> 8);
        *(s16 *)(m2 + 0x6) = *(u16 *)(v + 0xA) + ((func_80064584(r) << 1) >> 8);
        *(s16 *)(m2 + 0xA) = *(u16 *)(v + 0xC);
        return n;
    }
    return NULL;
}

/* func_s27_80024610 -- 233 words, 0 differing. Landed by agent-h328 out of a park
   that had been at 235 words / 44 aligned rows (agent-h196) and then 233 / 6
   (agent-h324). Sixteen semi-transparent LINE_G2 primitives projected through the
   0x1F800000 scratchpad; the shape, the `uu' carrier pair and the `gg' pointer all
   come from the park unchanged and are NOT re-measured here.

   THE ONE LINE THAT CLOSED IT: `a5 = (long *)&sp->unk_DC;' as a named local for the
   SECOND call's second argument. It is not an allocation fact and it buys no
   movable -- `a5' never appears in loop.c's movable list at all. What it does is
   take ONE INSN OUT OF THE SPAN between the FOURTH argument's address set and that
   pseudo's last use, which drops its `m->lifetime' from 13 to 12 and so fails
   move_movables' gate (loop.c:1730) `threshold * savings * lifetime >= insn_count'
   at 14 * 1 * 12 = 168 < 176. The third argument's named local `a4' keeps lifetime
   15 and still passes at 17 * 1 * 15 = 255 >= 176. Net: 0x1F800084 is hoisted and
   spilled to 0x20($sp) and 0x1F800088 stays in the loop in $s0, which is the ROM's
   assignment. Dump-verified on a onefunc probe: `Insn 267 ... (life 15) moved',
   `Insn 277 ... (life 12) not desirable'.

   WHY THE PARK'S 6 ROWS WERE ONE LUID AND NOT AN ALLOCATION: argument register $a3
   is loaded AFTER $a2, so an inline FOURTH-argument address always lives exactly
   one LUID longer than an inline third-argument one. Measured on this body:
   named-as-arg3 life 15, named-as-arg4 life 16, inline-as-arg3 life 12,
   inline-as-arg4 life 13. 14*13 = 182 >= 176 moves; 14*12 = 168 < 176 stays. That
   one LUID is the park's entire residue, and it retires the park's open question
   ("which pass decides the exchange"): it is loop.c's move_movables, not
   allocation and not the scheduler.

   MEASURED AND REJECTED, all from this body with aligndiff --breakdown:
     the park's body (`a4 = &sp->unk_88', arg3 inline)        233 w,   6 rows
     `a4 = &sp->unk_84', arg4 inline, nothing else            233 w, 103 rows
     + `s32 gw = g' read at the shift and both colour stores
       (buys a FIFTH movable of life 41, so arg4 instead
       fails at threshold 11 -- roles correct, but the
       hoisted zero_extend becomes a real `andi')             234 w,  13 rows
     + the same with `gw' at the colour stores only
       (BIT-IDENTICAL to the row above: ONE non-result)       234 w,  13 rows
     + `u8 gw' instead of `s32 gw'                            237 w,  68 rows
     + both call results carried in locals and stored after
       the second call (reaches lifetime 12 too and has ZERO
       register rows, but the carrier costs a `move')         234 w,   5 rows
     + only the first result carried                          234 w,   5 rows
     + `s32 k0..k3' locals for the four (t[i] * w) >> 8       232 w, 147 rows
   MEASURED AND FREE, so NOT a reason this lands: `(long *)' casts rather than
   `(s32 *)' on all four RotTransPers pointer arguments -- 233 / 0 either way.
   `(long *)' is kept because it is the house idiom (85 call sites against 15) and
   it clears declcheck's six `incompatible pointer type' warnings.

   insn_count is 176 and did NOT move under any of the six spellings above, so
   raising it was never the route. Owns no jump table (jtcheck: 0 tables for this
   function; the unit's only table belongs to func_s27_80024E64, still a stub).
   relcand ok, 2 data symbols, 4 calls. */
s32 func_s27_80024610(u8 *p, UnkVec *b, u8 *c, s16 w, s32 e, s32 *t, u8 g, s16 h)
{
    UnkDngS14LineSP *sp = (UnkDngS14LineSP *)0x1F800000;
    Unk80083160 *gg = &D_80083160;
    LINE_G2 *q;
    u8 *dm;
    s32 i;
    s32 j;
    s32 u;
    s32 uu;
    s32 m0;
    s32 m1;
    long *a5;
    long *a4;

    sp->unk_18 = D_80083160.unk_00 + 0xB0;
    sp->unk_68 = sp->unk_70 = e;
    for (i = 0xF; i >= 0; i--)
    {
        q = *(LINE_G2 **)(gg->unk_00 + 0x8D0);
        *(LINE_G2 **)(gg->unk_00 + 0x8D0) = q + 1;
        setlen(q, 4);
        setcode(q, 0x52);
        u = g << 16;
        u = u / 255;
        uu = u;
        j = i + h;
        u = u * D_s27_8002588C[j % 16];
        m0 = u >> 18;
        q->g0 = g;
        q->r0 = m0;
        q->b0 = m0;
        u = uu;
        u = u * D_s27_8002588C[(j + 1) % 16];
        m1 = u >> 18;
        q->g1 = g;
        q->r1 = m1;
        q->b1 = m1;
        sp->unk_64 = *(u16 *)((u8 *)b + 0x2) + ((t[i] * w) >> 8);
        sp->unk_6C = *(u16 *)((u8 *)b + 0x2) + ((t[i + 1] * w) >> 8);
        sp->unk_66 = *(u16 *)((u8 *)b + 0x6) + ((t[i + 17] * w) >> 8);
        sp->unk_6E = *(u16 *)((u8 *)b + 0x6) + ((t[i + 18] * w) >> 8);
        a4 = (long *)&sp->unk_84;
        a5 = (long *)&sp->unk_DC;
        sp->unk_F4 = RotTransPers((SVECTOR *)&sp->unk_64, (long *)&sp->unk_D8, a4,
                                  (long *)&sp->unk_88);
        sp->unk_F8 = RotTransPers((SVECTOR *)&sp->unk_6C, a5, a4, (long *)&sp->unk_88);
        q->x0 = sp->unk_D8;
        q->y0 = sp->unk_DA;
        q->x1 = sp->unk_DC;
        q->y1 = sp->unk_DE;
        sp->unk_B4 = (sp->unk_F4 + sp->unk_F8) / 2;
        if ((u32)sp->unk_B4 < 0x1E0)
        {
            addPrim(sp->unk_18 + sp->unk_B4 * 4, q);
            dm = *(u8 **)(gg->unk_00 + 0x8D0);
            *(u32 *)(gg->unk_00 + 0x8D0) = (u32)dm + 0xC;
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim(sp->unk_18 + sp->unk_B4 * 4, dm);
        }
    }
    return 0;
}

/* The first of the effect's three dresser arms, reached from
   func_s27_80024DF4's jump table case 4. Builds a 17-entry sine and a
   17-entry cosine table on the stack at 1/16-turn steps, each scaled down by
   4, then calls func_s27_80024610 once per live sprite with a 1/16-turn sine of the payload's +0x10
   phase minus the sprite index as its radius, for as many sprites as the
   payload's +0x16 allows -- its quarter, capped at 8.

   96 words, 0 differing.

   FOUR SPELLING FACTS, each measured on this body (every price below is this
   body's own):

   * THE TWO TRIG TABLES ARE ONE `s32 v[34]' ARRAY, NOT TWO OF 17. The target
     walks a single induction variable and reads the cosine half at a `0x44'
     displacement off it, which only happens if gcc knows the two halves are
     0x44 apart. Two separate `s32 v[17]' / `s32 cs[17]' arrays are
     96 words / 21 differing.

   * THE ARRAY BASE IS A POINTER LOCAL ASSIGNED BEFORE THE FIRST LOOP.
     `vp = v;' there gives the target's `addiu $s6, $sp, 0x20' in the
     prologue and one callee-saved register to hold it; passing `v' directly
     to func_s27_80024610 is 94 words / 88 differing, because gcc then
     rematerialises `addiu $sp, 0x20' inside the second loop instead of
     keeping it live, and assigning `vp' AFTER the first loop rather than
     before it is 96 words / 27 differing.

   * func_s27_80024610's EIGHTH PARAMETER IS `s16', NOT `u16'. The callee
     cannot tell you -- a plain HImode load is `lhu' there whatever the sign
     -- but the caller promotes, and `u16' gives `andi $a1, $a1, 0xFFFF'
     where the target has `sll 17' / `sra 16'. All three dressers are 2 words
     short with `u16'.

   * THE COS CALL WHOSE RESULT IS DISCARDED IS REAL. `func_80064584(i << 9);'
     stands between the sine that feeds the 4th argument and the
     func_s27_80024610 call, and its return value is dead in the target too
     ($v0 is overwritten by `li 0xFF' two words later). Written as a bare
     statement it is the `jal' plus its argument, and the body is short
     without it.

   * THE SPRITE COUNT NEEDS TWO LOCALS. `m = *(s16 *)(p + 0x16) >> 2;
     n = 8; if (m < 9) { n = m; }' gives the target's two registers and the
     `li $s3, 8' in the `beqz' delay slot; the one-variable
     `n = ... >> 2; if (n > 8) { n = 8; }' is 96 words / 5 differing.
     MEASURED AND FREE: `(s16)*(u16 *)(p + 0x16) >> 2' for
     `*(s16 *)(p + 0x16) >> 2' -- both emit `lhu' / `sll 16' / `sra 18'.

   NO TWIN for any of the three; they were written from the listings, and
   func_s27_80024610's eight-parameter list was read off the three call
   sites' stack-argument stores before any of them compiled. */
s32 func_s27_800249B4(u8 *p, UnkVec *b, u8 *c)
{
    s32 n;
    s32 m;
    s32 v[34];
    s32 *vp;
    s32 i;
    s32 k;
    s32 t;

    vp = v;
    for (i = 0x10; i >= 0; i--)
    {
        k = (i % 16) << 8;
        v[i] = func_800644B8(k) >> 4;
        v[i + 17] = func_80064584(k) >> 4;
    }
    m = *(s16 *)(p + 0x16) >> 2;
    n = 8;
    if (m < 9)
    {
        n = m;
    }
    for (i = 0; i < n; i++)
    {
        t = (func_800644B8(((*(s16 *)(p + 0x10) - i) % 16) << 9) >> 9) + 0x20;
        func_80064584(i << 9);
        func_s27_80024610(p, b, c, t,
                          (s16)(*(u16 *)((u8 *)b + 0xA) - *(u16 *)(p + 0x1A + i * 2)), vp, 0xFF,
                          i * 2);
    }
    return 0;
}

/* The second of the effect's three dresser arms, reached from
   func_s27_80024DF4's jump table case 5. Builds a 17-entry sine and a
   17-entry cosine table on the stack at 1/16-turn steps, each scaled down by
   4, then calls func_s27_80024610 once per live sprite with a fixed count of eight sprites and a
   doubled index into the per-sprite cosine argument (`i << 10' where the
   other two arms use `i << 9').

   84 words, 0 differing.

   FOUR SPELLING FACTS, each measured on this body (every price below is this
   body's own):

   * THE TWO TRIG TABLES ARE ONE `s32 v[34]' ARRAY, NOT TWO OF 17. The target
     walks a single induction variable and reads the cosine half at a `0x44'
     displacement off it, which only happens if gcc knows the two halves are
     0x44 apart. Two separate `s32 v[17]' / `s32 cs[17]' arrays are
     84 words / 19 differing.

   * THE ARRAY BASE IS A POINTER LOCAL ASSIGNED BEFORE THE FIRST LOOP.
     `vp = v;' there gives the target's `addiu $s5, $sp, 0x20' in the
     prologue and one callee-saved register to hold it; passing `v' directly
     to func_s27_80024610 is 82 words / 75 differing, because gcc then
     rematerialises `addiu $sp, 0x20' inside the second loop instead of
     keeping it live, and assigning `vp' AFTER the first loop rather than
     before it is 84 words / 25 differing.

   * func_s27_80024610's EIGHTH PARAMETER IS `s16', NOT `u16'. The callee
     cannot tell you -- a plain HImode load is `lhu' there whatever the sign
     -- but the caller promotes, and `u16' gives `andi $a1, $a1, 0xFFFF'
     where the target has `sll 17' / `sra 16'. All three dressers are 2 words
     short with `u16'.

   * THE COS CALL WHOSE RESULT IS DISCARDED IS REAL. `func_80064584(i << 10);'
     stands between the sine that feeds the 4th argument and the
     func_s27_80024610 call, and its return value is dead in the target too
     ($v0 is overwritten by `li 0xFF' two words later). Written as a bare
     statement it is the `jal' plus its argument, and the body is short
     without it.

   NO TWIN for any of the three; they were written from the listings, and
   func_s27_80024610's eight-parameter list was read off the three call
   sites' stack-argument stores before any of them compiled. */
s32 func_s27_80024B34(u8 *p, UnkVec *b, u8 *c)
{
    s32 v[34];
    s32 *vp;
    s32 i;
    s32 k;
    s32 t;

    vp = v;
    for (i = 0x10; i >= 0; i--)
    {
        k = (i % 16) << 8;
        v[i] = func_800644B8(k) >> 4;
        v[i + 17] = func_80064584(k) >> 4;
    }
    for (i = 0; i < 8; i++)
    {
        t = (func_800644B8(((*(s16 *)(p + 0x10) - i) % 16) << 9) >> 9) + 0x20;
        func_80064584(i << 10);
        func_s27_80024610(p, b, c, t,
                          (s16)(*(u16 *)((u8 *)b + 0xA) - *(u16 *)(p + 0x1A + i * 2)), vp, 0xFF,
                          i * 2);
    }
    return 0;
}

/* The third of the effect's three dresser arms, reached from
   func_s27_80024DF4's jump table case 6. Builds a 17-entry sine and a
   17-entry cosine table on the stack at 1/16-turn steps, each scaled down by
   4, then calls func_s27_80024610 once per live sprite with the sprites the first arm has NOT yet
   reached -- the loop starts at the payload's +0x16 quarter plus one and
   runs to 8, so it is the fade-out of the same ring.

   92 words, 0 differing.

   FOUR SPELLING FACTS, each measured on this body (every price below is this
   body's own):

   * THE TWO TRIG TABLES ARE ONE `s32 v[34]' ARRAY, NOT TWO OF 17. The target
     walks a single induction variable and reads the cosine half at a `0x44'
     displacement off it, which only happens if gcc knows the two halves are
     0x44 apart. Two separate `s32 v[17]' / `s32 cs[17]' arrays are
     92 words / 19 differing.

   * THE ARRAY BASE IS A POINTER LOCAL ASSIGNED BEFORE THE FIRST LOOP.
     `vp = v;' there gives the target's `addiu $s5, $sp, 0x20' in the
     prologue and one callee-saved register to hold it; passing `v' directly
     to func_s27_80024610 is 90 words / 83 differing, because gcc then
     rematerialises `addiu $sp, 0x20' inside the second loop instead of
     keeping it live, and assigning `vp' AFTER the first loop rather than
     before it is 92 words / 32 differing.

   * func_s27_80024610's EIGHTH PARAMETER IS `s16', NOT `u16'. The callee
     cannot tell you -- a plain HImode load is `lhu' there whatever the sign
     -- but the caller promotes, and `u16' gives `andi $a1, $a1, 0xFFFF'
     where the target has `sll 17' / `sra 16'. All three dressers are 2 words
     short with `u16'.

   * THE COS CALL WHOSE RESULT IS DISCARDED IS REAL. `func_80064584(i << 9);'
     stands between the sine that feeds the 4th argument and the
     func_s27_80024610 call, and its return value is dead in the target too
     ($v0 is overwritten by `li 0xFF' two words later). Written as a bare
     statement it is the `jal' plus its argument, and the body is short
     without it.

   NO TWIN for any of the three; they were written from the listings, and
   func_s27_80024610's eight-parameter list was read off the three call
   sites' stack-argument stores before any of them compiled. */
s32 func_s27_80024C84(u8 *p, UnkVec *b, u8 *c)
{
    s32 v[34];
    s32 *vp;
    s32 i;
    s32 k;
    s32 t;

    vp = v;
    for (i = 0x10; i >= 0; i--)
    {
        k = (i % 16) << 8;
        v[i] = func_800644B8(k) >> 4;
        v[i + 17] = func_80064584(k) >> 4;
    }
    for (i = (*(s16 *)(p + 0x16) >> 2) + 1; i < 8; i++)
    {
        t = (func_800644B8(((*(s16 *)(p + 0x10) - i) % 16) << 9) >> 9) + 0x20;
        func_80064584(i << 9);
        func_s27_80024610(p, b, c, t,
                          (s16)(*(u16 *)((u8 *)b + 0xA) - *(u16 *)(p + 0x1A + i * 2)), vp, 0xFF,
                          i * 2);
    }
    return 0;
}

/* The effect's dresser callback: states 4, 5 and 6 of the node's +0xA hand
   the three arguments straight through to func_s27_800249B4 /
   func_s27_80024B34 / func_s27_80024C84; every other state does nothing.
   Always returns 0. 28 words, 0 differing.

   THIS FUNCTION OWNS jtbl_s27_80024008, EIGHT ENTRIES: 0..3 and 7 are the
   default label .Ls27_80024E54, 4 is .Ls27_80024E2C, 5 is .Ls27_80024E3C and
   6 is .Ls27_80024E4C.

   THE ONE SPELLING FACT: THE FIVE EMPTY CASES ARE LOAD-BEARING. With only
   cases 4, 5 and 6 written, three labels are under gcc 2.7.2's
   case_values_threshold and expand_end_case emits a COMPARISON TREE instead
   of the table -- 32 words, 20 differing (19 aligned), and the unit loses the
   rodata table the ROM has. Spelling 0..3 and 7 as empty `break' arms puts
   the range at 0..7, which is what gives the target's bare `sltiu $v0, $v1,
   0x8' with no minval subtraction.

   No twin above 0.62 anywhere (dngtwin.py, xsibs.py); written from the
   listing and the three callees' prologues, which is where the arity comes
   from -- each takes $a0/$a1/$a2 and this function sets NONE of them at the
   call, so it passes its own first three parameters through unchanged. */
s32 func_s27_80024DF4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        func_s27_800249B4(p, b, c);
        break;
    case 5:
        func_s27_80024B34(p, b, c);
        break;
    case 6:
        func_s27_80024C84(p, b, c);
        break;
    case 7:
        break;
    }
    return 0;
}

void func_s27_80024050_3(u8 *, u8, u8 *) __asm__("func_s27_80024050");
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
s32 func_800A44E0(s32, s32, s16, u32);
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
/* 650 words, 0 differing.  TWO FACTS CARRY THE LAST EIGHT ROWS.

   ONE NAME SHARED ACROSS MUTUALLY EXCLUSIVE ARMS.  The target shares $a2
   between `r' (the locked-on arm and case 3) and the walk arm's stack-vector
   pointer; merging them into one name makes the merged allocno take $a2
   structurally.  `partsweep' can never find this -- by design it does not
   merge sites holding different values.  And the register rotation this
   closes was NOT a trade: with the two devices present the quantity's range
   reached past the max loop and acquired hard conflicts with $v0 and $v1,
   and `prune_preferences' ANDs the conflict set out of hard_reg_preferences
   (global.c:862), so its $v0 preference was stripped and $a1 was all it
   could have -- which was the only reason `r' sat in $a2 at all.

   A THIRD ARGUMENT, WHICH IS THE ONLY WAY TO GET AN RTL COPY HERE.  Case 6
   calls func_s27_80024050 with a third argument through the alias declared
   in this unit's block.  `expand_call' emits `(set (reg:SI 6 a2) (reg q))'
   for the argument setup; cse then puts hard $a2 into q's equivalence class
   and `canon_reg' rewrites the FIRST argument's address off it, which is
   where the target's `lw $a0, 0x60($a2)' comes from -- the second of the two
   rows -- and the copy, being the first insn of the branch's fall-through
   and non-trapping, is lifted into the delay slot at ZERO word cost.  A `lw'
   cannot be lifted there (`may_trap_p').  Every plain-C copy is inert for
   the reason you would expect: cse's `canon_reg' replaces the copy's
   destination with `qty_first_reg', which is q itself.  A third argument is
   the only spelling whose destination is a HARD register, which cse cannot
   fold away.

   The callee's own definition is NOT changed and still matches at 39 words,
   0 differing; the third argument is dead in it, which is what an old-style
   non-prototype definition in the original TU looks like.  ROM evidence that
   the argument is `q': every other read of `q + 0x60' in the function is
   `lw $v0, 0x60($s7)' straight off $s7, which holds `q' for the whole body,
   and only this one site copies it -- into the third-argument register.

   THREE DEVICES THIS BODY USED TO CARRY ARE GONE, all measured inert on the
   landed body: a barrier after the walk pointer (3 rows for three visits)
   and two nested `do { } while (0)' (11 rows) were both paying for exactly
   what the merge pays for, and went to zero the moment it landed.  The one
   device left is a bare `__asm__("")' after the out[2] store, and it buys a
   WORD, not a row -- deleting it is 649/11.  */
void func_s27_80024E64(u8 *p, UnkVec *b, u8 *c);

void func_s27_80024E64(u8 *p, UnkVec *b, u8 *c)
{
    u8 *q;
    u8 *n;
    u8 *m;
    u8 *mm;
    u8 *e;
    u8 *r;
    u8 *t;
    UnkVec targ;
    s16 out[3];
    s32 rr;
    s32 ab;
    s32 k4;
    s32 k5;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 i;
    s32 x;
    s32 y;
    s32 k;
    s32 aa;
    s16 tx;
    s16 ty;
    u16 bx;
    u16 by;
    s16 h;
    u16 zz;
    u32 zg;

    q = *(u8 **)(p + 0x0);
    for (i = 7; i >= 0; i--)
    {
        *(s16 *)(p + 0x1A + i * 2) = *(u16 *)(p + 0x1A + i * 2) + *(u16 *)(p + 0x18);
        *(s16 *)(p + 0x1A + i * 2) = *(s16 *)(p + 0x1A + i * 2) % 0x80;
    }
    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    *(s16 *)(p + 0x16) = *(u16 *)(p + 0x16) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0x16) = 0;
        *(s16 *)(p + 0x18) = 4;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        for (i = 7; i >= 0; i--)
        {
            *(s16 *)(p + 0x1A + i * 2) = 0;
        }
        for (i = 9; i >= 0; i--)
        {
            *(s32 *)(p + 0x2C + i * 4) = 0;
        }
        func_s27_800240EC();
        *(s16 *)(p + 0xE) = (*(u16 *)(q + 0x2A) >> 9) & 7;
        *(u32 *)(c + 0xC) = 0x808080;
        /* fallthrough */
    case 1:
        n = q - 0x20;
        if (func_8003DE58(*(u8 **)(*(u8 **)(n + 0xC) + 0x8), (UnkSlot *)*(u8 **)(n + 0xC), out,
                          0) == 0 &&
            (*(u16 *)(*(u8 **)(n + 0xC) + 0x14) & 0x8000) == 0)
        {
            break;
        }
        m = *(u8 **)(n + 0x8);
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(m + 0x2);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(m + 0x6);
        zz = *(u16 *)(m + 0xA);
        *(s16 *)((u8 *)b + 0xA) = zz;
        if ((*(u16 *)(*(u8 **)(n + 0xC) + 0x14) & 0x8000) == 0)
        {
            *(s16 *)((u8 *)b + 0x2) += out[0];
            *(s16 *)((u8 *)b + 0x6) += out[1];
            *(s16 *)((u8 *)b + 0xA) += out[2];
        }
        else
        {
            *(s16 *)((u8 *)b + 0xA) = zz - 0x40;
        }
        if ((*(u16 *)(p + 0xC) & 1) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)func_s27_80024DF4);
            *(s16 *)(p + 0xC) = *(u16 *)(p + 0xC) | 1;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (*(u8 **)(q + 0x60) != NULL)
        {
            r = *(u8 **)(*(u8 **)(q + 0x60) - 0x18);
            /* THE MINUEND OF EVERY DIFFERENCE IS THE OTHER OBJECT, NOT `b'.
               abs() is symmetric so the source order is free, and it decides
               which operand expand_expr reaches first and therefore which of
               $v0/$v1 each side gets. `r - b' is the target's order -- it
               reads `lh $v1,0x2($s6)' / `lh $v0,0x2($a2)' /
               `subu $v0,$v0,$v1' -- and these two blocks are worth 2 rows
               each, 4 together (122 -> 118). This is the "unsolvable register
               exchange" this park carried for a week; it also puts `r' in $a2
               where the target has it. Do not write them `b - r' again. */
            out[0] = abs(*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)(r + 0x6) - *(s16 *)((u8 *)b + 0x6));
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                /* THE SUBTRACTION LIVES IN THE JOIN BLOCK, NOT IN THE ARMS.
                   Each arm loads BOTH operands into names (`aa' and `rr',
                   each therefore two sets, one per arm, hence a global
                   allocno) and the join computes `abs(rr - aa)'. That makes
                   the DIFFERENCE an anonymous single-set, single-block,
                   single-death temp, so local_alloc takes it (
                   local-alloc.c:470-474) and, MIPS defining no
                   REG_ALLOC_ORDER, it gets $v0 -- which is where the target
                   has it -- and the `abssi2' it feeds takes the IN-PLACE arm
                   (`bgez / nop / negu $v0,$v0'), which is the target's three
                   words INCLUDING the template nop. With `dl' assigned in the
                   two arms instead, the difference had two sets, went to
                   global_alloc and landed in $a1/$a2.
                   The per-arm load ORDER is the source order and the target's
                   two arms differ: arm1 loads b+0xA then r+0xA, arm2 the
                   other way round. Keep them as written.
                   `aa' is still updated IN PLACE so arm1 gets the target's
                   `addiu $v1,$v1,-0x10'. */
                aa = *(s16 *)((u8 *)b + 0xA);
                aa -= 0x10;
                rr = *(s16 *)(r + 0xA);
            }
            else
            {
                rr = *(s16 *)(r + 0xA);
                aa = *(s16 *)((u8 *)b + 0xA);
            }
            /* THE BARE `__asm__("")' AFTER THE STORE IS THE ONE DEVICE THIS
               BODY STILL CARRIES, AND IT BUYS A WORD, NOT A ROW. It is a sched
               barrier (sched.c:1987 treats an ASM_INPUT as using and
               clobbering every register and all of memory), and it stops
               sched2 lifting the max loop's `i = 1' / out[] giv init to the
               TOP of this join block, where they would fill the load-delay
               `nop' the target leaves standing at .Ls27_8002513C. The target
               cannot fill it because that `nop' is the FIRST insn of the join
               block and the `lh' it shadows is in the predecessor arm.
               RE-PRICED ON THE LANDED 0-ROW BODY: deleting it is 649 w / 11 --
               still the word. BEFORE the store instead of after was 84 on the
               84-row body; placement is the whole value.
               THE `rr++; rr--;' CANCELLED PAIR AND THE `if (rr)' DUPLICATED
               ARM THAT USED TO SIT HERE AND BELOW ARE BOTH DELETED. They
               existed to keep `r' in $a2 by parking `rr' in $a1, and they
               bought that at the cost of SIX ROWS in this very block, because
               an `rr' whose live range reaches past the max loop acquires HARD
               conflicts with $v0 and $v1 (local-alloc quantities there) and so
               `prune_preferences' strips its $v0 preference. With the r/tt
               merge `r' is in $a2 for its own reasons and both devices are
               pure loss: the pair alone was 20 and pair+arm 16 against 8 on
               the old body, and 2 with them both gone here. See THE r/tt MERGE
               in the header. */
            out[2] = abs(rr - aa);
            __asm__("");
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                /* `out[i] > p+0x12', NOT `p+0x12 < out[i]'. expand_expr's
                   `binop:' reaches operand 0 first, so the written order
                   decides which of the two loads comes out first, and the
                   target loads `out[i]' first (`lh $v1,0x18($a0)' at target
                   192 in the locked-on copy, `lh $v1,0x18($a3)' at 386 in the
                   walk copy). 2 rows at each of the two copies, 14 -> 10. */
                if (out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                /* NO DEVICE HERE ANY MORE. An `if (rr) { S; } else { S; }'
                   duplicated arm sat here and its value swung FOUR times:
                   13 rows on the old displaced-pair body, EXACTLY ZERO on the
                   61-row shape-exact body, 8 ROWS on the 8-row body, and pure
                   LOSS once the walk pointer merged into `r' -- the whole
                   point of it was to park `rr' in $a1 so `r' could have $a2,
                   and the merge gets `r' $a2 without it.
                   If a later session re-opens this site: `rr' is the only name
                   that is definitely assigned here (both arms of the 0x40000
                   test above set it). c0, c1, c2, mm, tx, ty, bx, by, h, x, y,
                   k4, k5, ab are assigned ONLY in the walk branch or only
                   later, so reading any of them here is UB and devsweep cannot
                   see that -- do not take a row figure for one of those as a
                   find. On the 8-row body the safe set measured: out[0],
                   out[1], n, q, p, b, i, r all inert; m 12, c 12, zz 13,
                   aa 654 w / 17; and devsweep's own find, `if (by)', scored 5
                   and is UB. */
                *(s16 *)(p + 0x12) = 1;
            }
            *(s16 *)((u8 *)b + 0xE) =
                (*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2)) / *(s16 *)(p + 0x12);
            *(s16 *)((u8 *)b + 0x12) =
                (*(s16 *)(r + 0x6) - *(s16 *)((u8 *)b + 0x6)) / *(s16 *)(p + 0x12);
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                /* `ab', NOT `aa': the b+0x16 divide's z offset needs a name of
                   its own. Sharing `aa' with the out[2] block above gives one
                   pseudo whose `.greg' line reads
                   `;; 103 conflicts: ... 2 3 29' -- it conflicts with hard
                   $v0 AND $v1 and is forced out to $a1, where the target has
                   it in $v1. Split, it conflicts with neither. 7 rows when
                   paired with moving the duplicated arm to `dl'. */
                ab = *(s16 *)((u8 *)b + 0xA);
                ab -= 0x10;
                *(s16 *)((u8 *)b + 0x16) = (*(s16 *)(r + 0xA) - ab) / *(s16 *)(p + 0x12);
            }
            else
            {
                *(s16 *)((u8 *)b + 0x16) =
                    (*(s16 *)(r + 0xA) - *(s16 *)((u8 *)b + 0xA)) / *(s16 *)(p + 0x12);
            }
            *(volatile s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            *(volatile s16 *)(p + 0x10) = 0;
            *(volatile s16 *)(p + 0x16) = 0;
        }
        else
        {
            i = 0;
            /* `mm', NOT `m': THE WALK BRANCH'S NODE POINTER NEEDS ITS OWN
               NAME. Sharing `m' with case 1's `*(u8 **)(n + 0x8)' is 1 row
               and, on the 103-row body, the whole of the TWO MISSING WORDS --
               with `mm' the opcode histogram is EMPTY (every mnemonic count
               matches the target) where with `m' it reads `lui-1 nop+1'. */
            mm = *(u8 **)(n + 0xC);
            tx = mm[0x24];
            ty = mm[0x25];
            bx = tx;
            by = ty;
            do
            {
                x = tx;
                y = ty;
                if ((s16)func_800A44E0((x << 6) & 0xFFC0, (y << 6) & 0xFFC0, *(s16 *)(q + 0x88),
                                       (s16)(*(u16 *)(p + 0xE) << 9)) != 0)
                {
                    break;
                }
                /* EVERY `*(s16 *)(p + 0xE) * 2' SITE GETS ITS OWN NAME --
                   k5 here, k4 below, `k' only in case 3; the two COMPONENT
                   sites that used to share `k2' are array refs now and have
                   no name at all (see the component block below). One shared
                   `k' has 23 references across 36 insns in the `.lreg' dump
                   and takes $a1 for the whole function; the target recomputes
                   a FRESH temp at each site. k2 alone was 104 -> 87, k4 alone
                   104 -> 94, the pair 104 -> 73, k5 73 -> 68. Do not fold k4
                   and k5 back together -- partsweep enumerated all five
                   partitions of {k2,k4,k5} and none helped; and writing THESE
                   two reads as array refs as well is exactly inert at 28. */
                k5 = *(s16 *)(p + 0xE) * 2;
                h = func_800BCB04((((x + *(s16 *)(k5 + (s32)D_8006CCD8)) << 6) + 0x20) & 0xFFE0,
                                  (((y + *(s16 *)(k5 + (s32)D_8006CCE8)) << 6) + 0x20) & 0xFFE0,
                                  (s16)(*(u16 *)(q + 0x88) - 0x20));
                if (h >= 0x201)
                {
                    break;
                }
                if ((s16)(h - *(u16 *)(q + 0x88)) < -0x3F)
                {
                    break;
                }
                i++;
                k4 = *(s16 *)(p + 0xE) * 2;
                tx = tx + *(u16 *)(k4 + (s32)D_8006CCD8);
                ty = ty + *(u16 *)(k4 + (s32)D_8006CCE8);
                bx = tx;
                by = ty;
            } while (i < 8);
            /* `r', NOT A SECOND NAME `tt': THE STACK TARGET VECTOR'S POINTER
               AND THE LOCKED-ON ACTOR RECORD ARE ONE LOCAL. They live in the
               two mutually exclusive arms of `if (*(u8 **)(q + 0x60) != NULL)'
               -- `r' in the locked-on arm and in case 3, this pointer in the
               walk arm -- so the ranges are provably disjoint and the merge is
               a pure partition change. THE TARGET KEEPS BOTH IN $a2 (target
               177 `lh $v0, 0xA($a2)' in the locked-on arm, target 346
               `sh $a1, 0x2($a2)' in the walk arm), and with two names the
               merged allocno's register was reachable only by a device that
               cost the join block six rows. 16 -> 2 rows as a single change,
               and it is what let the `rr++; rr--;' pair and the `if (rr)'
               duplicated arm both be DELETED. See THE r/tt MERGE in the
               header for why two names could not get there.
               The instruction-free barrier that used to sit after this
               assignment (worth 3 rows for three visits) IS INERT NOW:
               deleting it reads 650 w / 0. The two nested `do { } while (0)'
               round the three `b->unk_*' statements below (worth 11 rows for
               one visit) are INERT NOW TOO, same 650 w / 0, and are gone. */
            r = (u8 *)&targ;
            /* THE TABLE READ IS AN ARRAY REF, `D_8006CCD8[*(s16 *)(p+0xE)]',
               NOT `*(s16 *)(k2 + (s32)D_8006CCD8)' WITH A NAMED `k2'. THIS IS
               WORTH 26 ROWS (54 -> 28) AND IT IS THE LARGEST SINGLE CHANGE
               EVER MEASURED ON THIS BODY. c0 alone 54 -> 48, c1 alone
               54 -> 36, the two together 28.
               WHY, AND IT INVERTS THIS PARK'S OWN STANDING EXPLANATION. The
               park read the residue here as "the D_8006CC** SYMBOL is in $v0
               and the k2/address chain in $v1, exactly swapped from the
               target", and concluded that `k2' had to be made single-set.
               Making it single-set (k2/k3, one per site) is EXACTLY INERT --
               confirmed again on this body. The fault was that `k2' EXISTED:
               a named local is a pseudo that local_alloc ranks against the
               symbol's own temp, and it won $v0. An array ref gives the index
               no name at all, so each site gets an anonymous temp with the
               target's own live range, and the whole $v0/$v1 rotation and
               the component-1 $v1/$a0 rotation close together.
               `k2 = *(s16 *)(p + 0xE);' with `D_8006CCD8[k2]' -- the array
               ref but keeping a name for the unscaled index -- also reads 28,
               so it is the `* 2' plus the byte-offset add that was the
               problem, not the name as such. The declaration-free form is
               kept because it is the shorter program.
               The SAME change at the walk loop's two sites (`k5' and `k4') is
               EXACTLY INERT at 28, singly and together, so those keep the
               byte-offset spelling and `k4'/`k5' stay. `s32 k2;' and `s32 d;'
               are both deleted now and deleting them is inert.
               Swapping the c0 and c1 statement order is 66.
               WHAT THE COMPONENT LOCALS ARE STILL WORTH, re-measured on the
               28-row body's predecessor: c1 inline is 71 against 54, so c1
               still carries ~17 rows; c0 inline and c2 inline are both
               exactly inert.
               Inside one big `*(s16 *)(tt + 0xN) = ...' statement the whole
               RHS is truncated to HImode, force_to_mode rewrites the
               sign_extend of the table read away, and the read comes out
               `lhu' where the target has `lh'. Splitting the store off keeps
               the `lh'. On THIS body, reverting one at a time:
                 c1 inline -> 79 rows   (c1 carries all 18 rows)
                 c0 inline -> 61 rows, histogram gains `lh-1 lhu+1'
                                        (c0 buys the opcode, not a row)
                 c2 inline -> 61 rows, histogram UNCHANGED (c2 is INERT and
                                        may be deleted without re-measuring)
               The group was worth 2 rows at the 118-row stage, which is where
               the 118 -> 116 figure in the park header comes from. Keep c1;
               keep c0 for the opcode; c2 is symmetry only. */
            c0 = ((s32)(bx << 16) >> 10) + ((D_8006CCD8[*(s16 *)(p + 0xE)] + 1) << 5);
            *(s16 *)(r + 0x2) = c0;
            c1 = ((s32)(by << 16) >> 10) + ((D_8006CCE8[*(s16 *)(p + 0xE)] + 1) << 5);
            *(s16 *)(r + 0x6) = c1;
            c2 = *(u16 *)((u8 *)b + 0xA) + 0x20;
            *(s16 *)(r + 0xA) = c2;
            /* ALL THREE ARE `abs()' NOW, AND THE THIRD ONE IS WHAT THE PARK
               SPENT TWO VISITS CALLING "the one non-register fault".
               `abs()' is ONE RTL insn whose template carries its own branch,
               so it does not split the basic block and it keeps its own
               `nop'; a hand `if (d < 0)' splits the block AND gives reorg a
               fillable delay slot, so it is one word SHORT and it leaves
               `i = 1' / the out[] giv init at the bottom of the block
               instead of floated to the top as the target has them.
               The third `abs()' alone is 651 w / 80 on the displaced-pair
               61-row body -- it only pays once the TWO SURPLUS WORDS in case
               6's release loop are gone (see the zg hoist below) and the
               locked-on join block has been rebuilt above. Reading the
               difference off the LOCAL -- `abs((s16)c0 - b+0x2)' -- was
               exactly inert on the previous body. */
            out[0] = abs(*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)(r + 0x6) - *(s16 *)((u8 *)b + 0x6));
            out[2] = abs(*(s16 *)(r + 0xA) - *(s16 *)((u8 *)b + 0xA));
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                /* `out[i] > p+0x12', NOT `p+0x12 < out[i]'. expand_expr's
                   `binop:' reaches operand 0 first, so the written order
                   decides which of the two loads comes out first, and the
                   target loads `out[i]' first (`lh $v1,0x18($a0)' at target
                   192 in the locked-on copy, `lh $v1,0x18($a3)' at 386 in the
                   walk copy). 2 rows at each of the two copies, 14 -> 10. */
                if (out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                *(s16 *)(p + 0x12) = 1;
            }
            /* TWO NESTED `do { } while (0)' USED TO WRAP THESE THREE
               STATEMENTS AND WERE WORTH 11 ROWS (25 -> 14) WITH THE WALK
               POINTER NAMED `tt'. They bought the same thing the r/tt merge
               buys -- `tt' takes $a2 and the out[] giv $a3, as the target has
               them -- by re-weighting `tt's allocno priority through
               flow.c:2128's `reg_n_refs += loop_depth'. With ONE name for the
               walk pointer and the actor record, the register is right without
               them: DELETING BOTH WRAPPERS IS 650 w / 0, EXACTLY INERT.
               Kept for the record, measured on the `tt' body: depth 1 inert,
               depth 2 fourteen, depth 3 fourteen (saturated), depth 4 sixty-
               seven; the same wrapper round the three COMPONENT stores instead
               was 651 w / 52, at depth 2 666 w / 85, both together 651 w / 42;
               `tt++; tt--;' inert at every stage. */
            b->unk_0C = (*(s32 *)(r + 0x0) - b->unk_00) / *(s16 *)(p + 0x12);
            b->unk_10 = (*(s32 *)(r + 0x4) - b->unk_04) / *(s16 *)(p + 0x12);
            b->unk_14 = (*(s32 *)(r + 0x8) - b->unk_08) / *(s16 *)(p + 0x12);
            *(s16 *)(p + 0xA) = 8;
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
        }
        break;
    case 2:
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
        *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        func_s27_800241F8(p, b);
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            func_800A56E0(0x300);
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 3:
        if (*(s16 *)(p + 0x10) >= 8)
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            r = *(u8 **)(*(u8 **)(q + 0x60) - 0x18);
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)(r + 0x2);
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)(r + 0x6);
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)(r + 0xA) + 0x10;
            }
            else
            {
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)(r + 0xA);
            }
            /* `i = 7' BEFORE `k = 0x10', WHICH THE `for' INIT CANNOT EXPRESS
               IN THAT ORDER -- so the init is hoisted out of the `for'. The
               target emits `addiu $s0,$zero,0x7' at 488 and
               `addiu $v1,$zero,0x10' at 489; written `k = 0x10;' first the
               two come out the other way round. 2 rows, 10 -> 8.
               `for (i = 7, k = 0x10; i > 0; i--)' measures the same 8 and is
               the same program; this spelling was kept as the plainer one. */
            i = 7;
            k = 0x10;
            for (; i > 0; i--)
            {
                *(s16 *)(p + 0x1A + i * 2) = k;
                k += 0x10;
            }
            *(s16 *)(p + 0x1A) = 0;
            for (i = 9; i >= 0; i--)
            {
                *(s32 *)(p + 0x2C + i * 4) =
                    (s32)func_s27_8002443C(p, b, (s16)(i * -0x19), (s16)i);
            }
        }
        break;
    case 4:
        for (i = 9; i >= 0; i--)
        {
            t = *(u8 **)(*(u8 **)(p + 0x2C + i * 4) + 0xC);
            *(u32 *)(t + 0xC) = *(u32 *)(t + 0xC) + 0x40404;
        }
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        for (i = 9; i >= 0; i--)
        {
            t = *(u8 **)(*(u8 **)(p + 0x2C + i * 4) + 0xC);
            *(u32 *)(t + 0xC) = *(u32 *)(t + 0xC) + 0xFFFBFBFC;
        }
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            /* THE CALL PASSES A THIRD ARGUMENT, `q', AND THAT IS THE LAST TWO
               ROWS. The target emits `addu $a2, $s7, $zero' (target 560, in
               the `bnez's delay slot) and then `lw $a0, 0x60($a2)'; every
               other read of `q + 0x60' in the function is `lw $v0, 0x60($s7)'
               straight off $s7, so this site alone wants `q' in a register of
               its own, and $a2 is the THIRD ARGUMENT REGISTER.
               WHY IT PRODUCES BOTH WORDS AT ONCE. `expand_call' emits
               `(set (reg:SI 6 a2) (reg q))' for the third argument; cse then
               puts hard $a2 into `q's equivalence class and `canon_reg'
               rewrites the FIRST argument's address, so the load comes out
               `lw $a0, 0x60($a2)' rather than off $s7. The copy is now the
               first insn of the `bnez's fall-through block and does not trap,
               so reorg lifts it into the delay slot, where it costs no word --
               which is why the body is 650 both with the `nop' and with the
               `addu'. A plain `lw' cannot be lifted there (`may_trap_p').
               NOTHING IN PLAIN C REACHES THIS, AND THAT IS MEASURED. Every
               spelling of a reg-reg copy is folded by cse's `canon_reg' --
               `t = q', `m = q', `n = q', `mm = q', a fresh `qq = q' declared
               first or last, `t = *(u8 **)(q + 0x60)',
               `e6 = *(u8 **)(q + 0x60)', `__asm__("" :: "r"(q))' before the
               call and the register tie `__asm__("" : "=r"(q) : "0"(q))' are
               ALL EXACTLY INERT; `do { } while (0)' round the call is 10 at
               depth 1 and 2, and a cancelled pair on `q' is 112.
               `func_s27_80024050' IS LANDED IN THIS UNIT WITH TWO PARAMETERS
               (`u8 *p, u8 k', 39 words, 0 differing) and never reads $a2, so
               the third argument is DEAD in the callee. That is consistent
               with an old-style (non-prototype) definition in the original TU,
               which imposes no arity check on a later call; the alias
               declaration above is this project's own recipe for exactly that
               and leaves the landed definition alone. All ten functions in the
               unit were re-verified with the alias declaration present and all
               ten are still 0 differing. */
            func_s27_80024050_3(*(u8 **)(q + 0x60), p[0x9], q);
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            for (i = 9; i >= 0; i--)
            {
                e = *(u8 **)(p + 0x2C + i * 4);
                /* THE `i++; i--;' CANCELLED PAIR THAT USED TO SIT HERE IS
                   DELETED, AND DELETING IT IS WORTH 7 ROWS (61 -> 54) ON THIS
                   BODY. It was worth 2 rows when it was found (refsweep, on
                   the 124-row body) and it is a REGRESSION now: it held `i'
                   and the release loop's giv in the wrong registers, so `e'
                   sat in $a1 against the target's $a0 and the giv in $a0
                   against $a1. An `e++; e--;' pair here instead also reads
                   54, at any of four positions, and so does e-pair plus
                   i-pair; the i-pair alone is 61. Fewest devices wins, so
                   nothing is here now. `zg++; zg--;' is 64. */
                if (e != NULL)
                {
                    /* THE D_800814A0 READ IS HOISTED ABOVE THE e+0x1E
                       READ-MODIFY-WRITE, AND THAT IS THE TWO SURPLUS WORDS
                       THIS BODY CARRIED FOR THREE VISITS. The target
                       INTERLEAVES the two read-modify-writes --
                       `lhu e+0x1E / lw D / ori / ori / sh e+0x1E / sw D' --
                       so each load's delay is filled by the other chain's
                       `ori'. Written as two sequential RMWs the body emits
                       `lhu / nop / ori / sh' then `lw / nop / ori / sw': TWO
                       REAL nops, +2 words in this region, which the
                       whole-body histogram hid because the two abs template
                       nops were missing elsewhere (see THE REGION HISTOGRAM
                       at the top). Hoisting just the D_800814A0 read into a
                       fresh `zg' removes both: 650/61 -> 648/52 as a single
                       change. Five other spellings of the same hoist all give
                       648 words: both reads hoisted with the ors separate 55,
                       both reads with or-and-store 52, `zg' as `s32' 52, only
                       the e+0x1E read 56, stores in the other order 56.
                       The statement order of the three statements is still
                       right: the five other orders measured 62, 62, 62, 62,
                       64 against 61 on the previous body. */
                    zg = D_800814A0;
                    *(s16 *)(e + 0x1E) = *(u16 *)(e + 0x1E) | 0x8000;
                    D_800814A0 = zg | 0x8000;
                    *(s32 *)(p + 0x2C + i * 4) = 0;
                }
            }
        }
        break;
    case 7:
        if (*(s16 *)(p + 0x14) == 0)
        {
            /* the five other orders measured 68, 68, 72, 72, 78. */
            D_8008346C = 0;
            *(s16 *)(p - 0x2) = *(u16 *)(p - 0x2) | 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    case 8:
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
        *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        func_s27_800241F8(p, b);
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 9:
        if (*(s16 *)(p + 0x10) >= 8)
        {
            *(s16 *)(p + 0xA) = 7;
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
        }
        break;
    }
    *(s16 *)(p + 0x14) = 0;
}
