/* func_lo16_8001CFB8 -- ovl_dng_lo16, 79 target words.

   BEST BY ROWS: 82 candidate words, 31 ALIGNED differences (the body below).
   BEST BY WORDS: 80 candidate words, 47 ALIGNED differences -- a ONE-LINE
   change, given in full under THE STRUCTURAL ANSWER.  The two are not
   rankable against each other and the dispatcher should choose; I left the
   31-row body in place so nothing regresses.

   ADVANCED by agent-h394, batch 37, 2026-11-26.  The parked 82/31 was
   REPRODUCED first (82 words, 31 aligned differences, in the real unit and
   in a `onefunc' standalone).  PARK ROT CONFIRMED as the brief predicted:
   parksplice dropped 7 declarations the unit now already has.

   THE THREE WORDS ARE NAMED EXACTLY NOW, from `-da' on the `.loop' dump --
   which this park's own closing line said to run and never ran:

       Insn 72/137/142/145:  DEST_ADDR givs off biv 81 (`s'), adds 1,1,3,2
       Insn 100/127/148:     DEST_ADDR givs off biv 82 (`t'), adds 6,7,8
       biv 82 can be eliminated. / biv 82 was eliminated.
       Cannot eliminate biv 81: biv used in insn 132.
       giv at 148 reduced to (reg:SI 130)      <- the t cursor, base +8
       giv at 145 reduced to (reg:SI 131)      <- the s cursor, base +2

   So the three words are:
       +1   the `addiu' that biases the t cursor to +8 (biv 82 eliminated, so
            only the giv survives and it needs its own initialisation)
       +2   the `addiu' that biases the s cursor to +2 AND the extra
            increment, because biv 81 is NOT eliminable and therefore `s' and
            its giv are both live and both incremented
   That is the whole +3.  The park's "two extra loop cursors" was right about
   the count and did not have the biv-elimination asymmetry, which is why the
   two cursors cost different amounts.

   THE GIV-BASE RULE IS CONFIRMED HERE AND THE TARGET FALSIFIES IT AS A
   DESCRIPTION OF THE TARGET.  docs/matching-levers.md's "THE GIV BASE FOR A
   LOOP POINTER IS THE OFFSET OF ITS LAST *MEM* REFERENCE" carries a caveat
   that nobody had falsified it by moving the last reference on purpose.  In
   the candidate it holds exactly: s's last MEM ref is `s->unk_02' -> base
   +2, t's is `t->unk_08' -> base +8.  BUT THE TARGET'S STORE ORDER IS THE
   SAME (`sb 0x0', `sb 0x1', `sb 0x3', `sb 0x2' on $s1; `sb 0x6', `sb 0x7',
   `sw 0x8' on $s2) AND BOTH ITS CURSORS ARE BASE+0.  So the target has NO
   giv on either pointer, and NO store order in the pointer-walk form can
   reach it -- the rule guarantees a nonzero bias for any order whose last
   reference is nonzero, and t has no field at 0 at all.  That closes the
   store-order axis for good; the park had already measured it flat (82w/36)
   and this says why.

   AND THE REDUCTION IS NOT AVOIDABLE BY PRICING.  loop.c:3996 is
   `if (v->lifetime * threshold * benefit < insn_count) ... v->ignore = 1',
   with `threshold = (loop_has_call ? 1 : 2) * (3 + n_non_fixed_regs)'
   (loop.c:3359).  This loop HAS calls, so the multiplier is 1, but
   `n_non_fixed_regs' on MIPS is tens, so threshold swamps `insn_count' (38)
   for any giv with nonzero benefit.  The dump confirms the shape: a giv
   whose benefit nets to 0 prints "not worth while, 0 vs 46" and is skipped,
   and every giv with benefit left over is reduced.  SO THE GIVS MUST NOT
   EXIST, rather than be priced out.

   THE STRUCTURAL ANSWER, AND IT IS THE PARK'S OWN UNTRIED AXIS.
   `general_induction_var' only forms a giv when the address's base is a
   BIV.  If the cursors are themselves givs off the counter, their field
   MEMs hang off giv pseudos and no DEST_ADDR giv is formed at all.  Replace

       i = 0;
       s = D_800E3648_s;
       t = D_800E39C8;
       do { i++; ... s++; t++; } while (i < 0x20);

   with

       i = 0;
       do {
           s = &D_800E3648_s[i];
           t = &D_800E39C8[i];
           i++;
           ...
       } while (i < 0x20);

   MEASURED: 80 words / 47 aligned differences, and the cursors come out
   `addiu $s1, $v0, %lo(D_800E3648)' and `addiu $v1, $v0, %lo(D_800E39C8)' --
   BASE+0, the target's, with every field displacement matching (0x1 gate
   read; 0x0/0x1/0x3/0x2 stores; 0x6/0x7/0x8 stores).  `.loop' for it:

       Insn 68: giv reg 81 src reg 83 mult 4  add (reg 103)    <- s
       Insn 79: giv reg 82 src reg 83 mult 24 add (reg 109)    <- t
       no DEST_ADDR givs at all
       giv of insn 72 not worth while, 0 vs 46     (skipped)
       giv of insn 64 not worth while, 0 vs 46     (skipped)
       giv at 79/75/74/68 reduced

   TWO OF THE THREE WORDS ARE GONE AND THE THIRD IS IDENTIFIED: insns 74
   (mult 3) and 75 (mult 24) are the INTERMEDIATE products of `i * 24', and
   loop.c reduces those too, so `t' costs an extra reduced register plus the
   `move s1,a0' / `addiu a0,a0,24' pair at the bottom of the loop.  sizeof
   UnkDungeonSpotB is 0x18, so the index scaling is a multiply chain rather
   than a shift; that chain is the remaining word and the bulk of the 47
   rows (21 are register-only churn behind the extra cursor).

   WHAT TO TRY NEXT, in order:
   1. Kill the `i * 24' intermediate givs while keeping the subscript form.
      Giv 74's benefit nets to just ABOVE the threshold while giv 72's nets
      to 0, so this is a near-miss on one `rtx_cost' -- read the two benefit
      figures out of a patched dump before sweeping.
   2. MIXED FORM, not swept: `s' subscripted (base+0, free) and `t' left as
      a pointer biv (bias +8, +1 word, biv eliminated).  Should also be 80
      words but with far fewer rows than 47, because it has no multiply
      chain.  This is the cheapest untried cell and it is one line.
   3. Only then the call/store ordering inside the fill block.
   WHAT THIS SWEEP HELD CONSTANT: that both cursors must have the same form.
   They need not.

   RETRACTED SUSPICION, with its evidence: the target reads `lbu $v1,
   0x0($s3)' and `lbu $v1, 0x2($s3)' for p[0]/p[1] while using `lhu' at 0x4
   and 0x6, which looks like a mixed-width struct parameter rather than
   `s16 *p'.  IT IS NOT.  The candidate's `s16 *p' with `t->unk_06 = p[0] + r'
   emits `lbu v1,0(s2)' too -- combine narrows the load because the
   destination is a byte store.  `s16 *p' is right; do not widen or
   restructure the parameter.

   NOT ESTABLISHED: what insn 132 is, i.e. the non-address use of `s' that
   makes biv 81 inelirminable while biv 82 goes.  Worth one dump read,
   because if it can be removed the pointer-walk form drops from +3 to +2.

   UNCHANGED AND STILL TRUE: `s32 r = f() & 0xFFFF' keeps the `andi' that
   `u16 r = (u16)f()' lets combine delete (free here, load-bearing in
   func_lo16_8001D328); the product-first form of `n'; the slot store order
   is not a lever (and see above for why it cannot be).

   DECLARATIONS
   extern u32 D_800E296C;
   typedef struct UnkDungeonSlot
   {
       u8 unk_00;
       u8 unk_01;
       u8 unk_02;
       u8 unk_03;
   } UnkDungeonSlot;
   extern UnkDungeonSlot D_800E3648_s[] __asm__("D_800E3648");
   typedef struct UnkDungeonSpotB
   {
       u8 pad_00[0x6];
       u8 unk_06;
       u8 unk_07;
       s32 unk_08;
       UnkNode *unk_0C;
       s16 unk_10;
       s16 unk_12;
       u16 unk_14;
       u8 pad_16[0x2];
   } UnkDungeonSpotB;
   extern UnkDungeonSpotB D_800E39C8[];
   s32 func_800A6DA4(u32, u32);
   u16 func_800A6D30();
   END DECLARATIONS

   UnkDungeonSpotB is copied from csrc/ovl_dungeon_decls.h, not invented.
*/
void func_lo16_8001CFB8(s16 *p)
{
    UnkDungeonSlot *s;
    UnkDungeonSpotB *t;
    s32 i;
    s16 n;
    s32 r;

    if ((D_800E296C & 0x10000000) != 0)
    {
        return;
    }
    n = (((u16)p[3] * (u16)p[2]) >> 2) + (func_800A6D30() & 7);
    if (n >= 0x1D)
    {
        n = 0x1C;
    }
    i = 0;
    s = D_800E3648_s;
    t = D_800E39C8;
    do
    {
        i++;
        if (s->unk_01 == 0)
        {
            r = func_800A6DA4(0, (u16)((u16)p[2] - 1)) & 0xFFFF;
            t->unk_06 = p[0] + r;
            t->unk_07 = p[1] + (func_800A6DA4(0, (u16)((u16)p[3] - 1)) & 0xFFFF);
            s->unk_00 = 0x13;
            s->unk_01 = 0x15;
            s->unk_03 = 0xC0;
            s->unk_02 = n;
            t->unk_08 = 0;
            return;
        }
        s++;
        t++;
    } while (i < 0x20);
}
