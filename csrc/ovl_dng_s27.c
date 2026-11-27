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
    r.x = 0x340;
    r.y = 0x100;
    r.w = 1;
    r.h = 1;
    LoadImage(&r, (u_long *)&px);
    px = 0xFC00;
    r.x = 0x340;
    r.y = 0x180;
    r.w = 1;
    r.h = 1;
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

INCLUDE_ASM("asm/nonmatchings/ovl_dng_s27", func_s27_80024E64);
