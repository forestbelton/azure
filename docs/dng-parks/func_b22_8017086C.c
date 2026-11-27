/* func_b22_8017086C -- PARKED at 288 words against 288, 13 ALIGNED DIFFERENCES.
   1 member (dngfam), 288 words, so this is worth exactly its own count.

   agent-h289, 2026-11-26: THE MISSING WORD IS FOUND AND THE BODY IS NOW THE
   RIGHT LENGTH. The whole residue is ONE ALLOCNO-PRIORITY FLIP, measured off
   the `.greg' dump, plus three rows that are NOT downstream of it.

   WHAT IT IS: the bank actor's TRAIL renderer.  It composes the slot's
   rotation with the camera matrix in the 0x1F800000 scratchpad, works out how
   many 16-unit segments the payload's +0x5A/+0x5E displacement needs, and for
   each segment allocates a 0x10-byte LINE_F2 off the resident OT cursor at
   g->unk_00 + 0x8D0, interpolates the two endpoints from +0x5A/+0x5E/+0x62
   scaled by i and i+1 over n, RotAverage4s them straight into the primitive
   and links it at sp->unk_24 + sp->unk_100 * 4.  After the loop one more
   0xC-byte DR_MODE closes the run.

   NO TWIN.  dngtwin finds nothing at 0.70.  dngcallee gives 12 of 18 symbols
   over six functions, all of them the GTE call set, and the best of them
   (func_b20_80173E40, csrc/ovl_dng_b20.c, 312 words) supplied the ENTIRE
   HEAD -- the UnkDng74334SP scratchpad, the PushMatrix / RotMatrix /
   ReadRotMatrix / CompMatrix / ScaleMatrix / SetTransMatrix / SetRotMatrix
   chain, `sp->unk_28 = s->unk_14', the `- d - 6', the sp->unk_0C[3] flag
   fiddle and the closing func_80067F20 / GetTPage(0, 1, 0, 0) / PopMatrix.
   Everything from the segment count down was read off the listing.

   ===================================================================
   THE MISSING WORD WAS THE SECOND abs, AND THE LEVER WAS ALREADY WRITTEN

   `docs/matching-levers.md' has carried the whole mechanism since
   func_8008C758, under `## abs() IS ONE INSN, and its delay slot tells you
   how it was SPELLED'. MIPS `abssi2' (config/mips/mips.md:1766) is a single
   `define_insn' whose output template emits its OWN branch and its OWN delay
   slot in `.set reorder' mode, so reorg NEVER SEES that branch and can never
   fill it. An `if (x < 0) { x = -x; }' emits the same three words through a
   real CODE_LABEL, so its delay slot IS fillable -- and reorg then steals or
   duplicates the next instruction into it, which is the lost word.

   This park's own table had swept nine spellings of the FIRST abs (the +0x5E
   one) and never touched the SECOND. One line closes the length:

       if (x < 0) { x = -x; }      ->      x = x >= 0 ? x : -x;

   fold turns `A >= 0 ? A : -A' into ABS_EXPR (fold-const.c), ABS_EXPR
   expands to `abssi2', and the body goes 287 -> 288. MEASURED, unit copy and
   standalone agreeing:

   | spelling (everything else as parked)              | words | aligned |
   | the parked 2026-11-25 body (both abs are `if's)   |  287  |    5    |
   | second abs as a ternary  == AS PARKED BELOW       |  288  |   13    |
   | second abs ternary, +0x5A load moved below `y=w'  |  289  |    5    |
   | both abs as ternaries, `y = w' between them       |  287  |    6    |
   | both abs as ternaries, `y = w' after both         |  287  |   15    |
   | second abs ternary, `y = w' AFTER it              |  288  |   12    |
   | second abs ternary, max as `if/else' into `t'     |  288  |   12    |

   THE 289/5 ROW IS THE IMPORTANT ONE. With the +0x5A load written BELOW
   `y = w' instead of above it, the whole abs/max block is BYTE-EXACT --
   registers included, words 68..81 all of them -- and the only faults are
   (a) one extra word, because the load then cannot occupy word 69 and a
   load-delay `nop' takes its place, and (b) the three +0x7 rows. That body
   is the proof that the structure below is right and the registers are the
   only thing left:

       w = *(s16 *)(p + 0x5E);
       if (w < 0) { w = -w; }
       y = w;
       x = *(s16 *)(p + 0x5A);        <-- MOVED DOWN: 289 words / 5 rows
       x = x >= 0 ? x : -x;

   WHY THE PARKED BODY IS 13 AND NOT 5: ONE allocno ORDER FLIP, and I read it
   off the dump rather than inferring it. `tools/decomp/dump.sh' on the three
   bodies, then line 4 of `.greg':

       parked body (both `if's)   ;; regs to allocate: ... 200 91 92 90 ...
       +0x5A load moved down      ;; regs to allocate: ... 200 91 92 90 ...
       AS PARKED BELOW            ;; regs to allocate: ... 200 92 91 90 ...

   reg 91 is `x', reg 92 is `y'; dispositions are `91 in 3 / 92 in 4' for the
   first two (x in $v1, y in $a0 -- the TARGET'S) and `91 in 4 / 92 in 3' for
   the third. Nothing else in the 23-allocno list moves. global.c's
   `allocno_compare' priority is
   `floor_log2(refs) * refs / (live_length * size)', and turning the x-abs
   from a compare+negu pair into ONE `abssi2' insn costs `x' one reference
   (6 -> 5, floor_log2 stays 2) while `y' keeps 4, so the two cross. The
   parked body's figures are therefore a TIE THAT TIPPED, not a shape error:
   with the load moved down `x' starts four insns later, `live_length' falls,
   and `x' wins again.

   AND THAT IS WHY THE DELAY SLOT BEHAVES DIFFERENTLY IN THE TWO BODIES --
   which is the levers file's own `$a0 is then live on a fall-through' clause,
   now witnessed a second time. With `y' in $v1 (the parked body) reorg's
   `fill_eager_delay_slots' DUPLICATES `y = w' into the first `bgez's slot and
   redirects the branch past the copy (word 71 is `move v1,v0' where the
   target has `nop'); with `y' in $a0 (the 289 body) it does not, because
   `fill_slots_from_thread's win test is
   `! insn_sets_resource_p (trial, &opposite_needed, 1)' (reorg.c) and $a0 is
   in the fall-through thread's live set. So FIXING THE ALLOCATION FIXES THE
   DELAY SLOT TOO -- they are one fault, not two.

   WHAT I TRIED AGAINST THE FLIP AND IT DID NOT MOVE (all 288 / 13 or 12):
   declaring `y' before `x'; loading `x' first; the max compared on `w'
   instead of `y' (cse rewrites the compare back to `y'); the x-abs into a
   fresh local `t' with `n = y / 16'; the max as an if/else into `t'. The
   remaining axis is NAMED AND NARROW: raise `x's reference count by one, or
   shorten its live range, or lengthen `y's, with the x-abs still a single
   insn. `docs/matching-levers.md's `A REDUNDANT OUTGOING ARGUMENT is a FREE
   REFERENCE' is the obvious instrument and it CANNOT reach here -- it needs
   a call between the block and the loop and there is none.

   RETRACTED, by the 289/5 body: this park used to say the three +0x7 rows
   were "almost certainly downstream of cluster 1". THEY ARE NOT. In the 289
   body the abs/max block is byte-exact, every register in it right, and the
   `+0x7' rows are still there -- ours in $a0 where the target has $v0. They
   are an INDEPENDENT caller-saved-temp allocation, and the three cells for
   the +0x7 ternary in the table below were all priced while cluster 1 was
   live, so they are worth re-measuring on top of the 288 or 289 body. Say so
   if you do.

   ===================================================================
   THE TWO THINGS THAT GOT THE BODY FROM 84 ROWS TO 5, both worth recording:

   (1) `s->unk_0C[3] |= 0x2' AND `s->unk_0C[3] &= 0xFD' IN TWO ARMS, NOT A
   VALUE TERNARY.  As
   `s->unk_0C[3] = (sp->unk_28 & 4) != 0 ? (s->unk_0C[3] | 2) : (...& 0xFD)'
   the body is 288 words / 31 aligned differences, and all of it is a THREE-WAY
   ROTATION of `s', `p' and the 0xFFFFFF mask over $s4/$s5/$s6.  The reason is
   allocno_compare and it is measured off the `.lreg' dump: the ternary gives
   `s' 15 references over 352 insns (3*15/352 = 0.1278) which TIES `p' at
   15/352 and loses to the hoisted mask at 7/105 = 0.1333; the two `|=' arms
   give `s' 17 references, floor_log2 crosses to 4, the score becomes
   4*17/352 = 0.193 and `s' is allocated first.  jump2 cross-joins the two
   `sb $v0, 0xF($s4)' back into the one the listing shows, so the two arms
   cost no word.  This is the "references buy nothing until one crosses a
   power of two" rule with the power-of-two crossing doing all the work.

   (2) THE SEGMENT LOOP IS A `while (i < n)' AND NOT `if (n > 0) { do ... }'.
   The do-while form is 288 words / 7 aligned differences: it emits an extra
   `move $a0, $zero' ahead of the loop and loses the abs steal, which lands on
   the same word count by accident.  The `while' form was 287 / 5 before the
   abs fix.  The loop IS a real loop in both -- loop.c hoists the 0xFFFFFF and
   0xFF000000 addPrim masks into the preheader, which is what $s5 and $s7 are
   -- so the goto-back-edge lever does NOT apply here and was not tried.

   MEASURED AND REJECTED EARLIER, one change at a time, with aligndiff. EVERY
   ROW HERE WAS TAKEN AGAINST THE 287-WORD BODY, i.e. with the lost word still
   in it, so a row that cost 2 or 3 may price differently now:

   | spelling                                          | words | aligned |
   | the 2026-11-25 parked body                        |  287  |    5    |
   | `n = y / 16' with no `t' temp                     |  287  |    5    |
   | `if (x > y)' for `if (y < x)'                     |  287  |    5    |
   | `/ 0x10' for `/ 16'                               |  287  |    5    |
   | the two +0x5A/+0x5E loads in the other order      |  287  |    5    |
   | `if (n < 1)' for `if (n == 0)'                    |  287  |    6    |
   | `t = w' inserted before the second abs            |  287  |    6    |
   | `if (n > 0) { do ... } while (i < n); }'          |  288  |    7    |
   | `for (i = 0; i < n; i++)'                         |  287  |    5    |
   | +0x7 ternary as `(x & 4) != 0 ? 0x42 : 0x40'      |  287  |    7    |
   | +0x7 ternary through an `s32 f' local             |  287  |    8    |
   | +0x7 as two separate `q[7] =' stores              |  290  |   80    |
   | `w = __builtin_abs(...)' then `y = w'             |  287  |    8    |
   | `y = __builtin_abs(...)', no `w'                  |  287  |    8    |
   | `y = w < 0 ? -w : w'                              |  287  |    9    |
   | `if (w < 0) { y = -w; } else { y = w; }'          |  287  |    9    |
   | `y = w' then `if (y < 0) y = -y'                  |  287  |    9    |
   | explicit ifs with no `w' at all                   |  287  |   11    |
   | `do { y = w; } while (0)'                         |  287  |   12    |
   | `s16 w'                                           |  288  |   16    |
   | abs(+0x5A) before abs(+0x5E)                      |  288  |   17    |
   | `y = w' moved after the second abs                |  287  |   14    |
   | `if (1) { y = w; }'                               |  287  |    5    |

   `if (1) { y = w; }' is FREE, so the construct is not a barrier reorg can
   see -- do not reach for it again here.

   NOTE on the three `__builtin_abs' rows above: they are all on the FIRST
   abs, and all of them MERGE the following `y = w' copy into the abs insn
   (combine substitutes the copy's source, so `(set w (abs w))' + `(set y w)'
   becomes one `(set y (abs w))' and the triple comes out
   `bgez'/`move'/`negu' -- three words where the target has four). That is why
   the first abs must stay an `if' and the second must be the ternary, and it
   is the reason "both as ternaries" is 287 and not 288.

   SIX SPELLINGS THAT ARE LOAD-BEARING AND WERE PRICED ON THE WAY DOWN, all
   from the 84-row first compile: the +0x7 ternary at all (two stores is
   290/80); `*(s32 *)(q + 0x4) = *(s32 *)((u8 *)s + 0xC)' BEFORE `q[3] = 3'
   (the other order strands the `lw 0xC($s4)' behind a load-delay `nop');
   `q = *(u8 **)(g->unk_00 + 0x8D0)' re-read from `g' inside the loop rather
   than hoisted; the six interpolated stores written
   `sp->unk_B0[0].vx = sp->unk_B0[2].vx = <expr>' with the [2] lvalue
   INNERMOST, because the innermost lvalue emits first; RotAverage4's fifth
   through eighth arguments being `q + 0x8, q + 0xC, q + 0x8, q + 0xC' (the
   primitive is a 0x10-byte two-point line, not the twin's four-point quad);
   and `(u32)q + 0x10' for the cursor bump.

   OWNS NO JUMP TABLE and no rodata of its own.  The listing opens at
   `glabel'.  All eleven `jal' targets were resolved through
   splat/common_syms.txt and spelled by their real names -- CompMatrix,
   PushMatrix, PopMatrix, ReadRotMatrix, ScaleMatrix, SetRotMatrix,
   SetTransMatrix, RotAverage4, RotMatrix, GetTPage -- which need no
   declaration; only func_80067F20 does.

   PRE-EXISTING WARNINGS, not mine: `declcheck.py b22' reports six
   `passing arg 5..10 of RotAverage4 from incompatible pointer type' on this
   body. They come from the load-bearing `(s32 *)(q + 0x8)' spelling above and
   were there before the abs change. Leave them.

DECLARATIONS
void func_80067F20(u32 *, s32, s32, s32, s32);
END DECLARATIONS
*/
void func_b22_8017086C(u8 *p, UnkVec *v, UnkSlot *s, s16 d)
{
    UnkDng74334SP *sp = (UnkDng74334SP *)0x1F800000;
    Unk80083160 *g;
    MATRIX m;
    u8 *q;
    u8 *q2;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s32 t;
    s32 w;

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
    sp->unk_28 = s->unk_14;
    w = *(s16 *)(p + 0x5E);
    x = *(s16 *)(p + 0x5A);
    if (w < 0)
    {
        w = -w;
    }
    y = w;
    x = x >= 0 ? x : -x;
    if (y < x)
    {
        y = x;
    }
    t = y;
    n = t / 16;
    if (n == 0)
    {
        n = 1;
    }
    i = 0;
    while (i < n)
    {
        {
            q = *(u8 **)(g->unk_00 + 0x8D0);
            *(u32 *)(g->unk_00 + 0x8D0) = (u32)q + 0x10;
            sp->unk_B0[0].vx = sp->unk_B0[2].vx = *(s16 *)(p + 0x5A) * i / n;
            sp->unk_B0[1].vx = sp->unk_B0[3].vx = *(s16 *)(p + 0x5A) * (i + 1) / n;
            sp->unk_B0[0].vy = sp->unk_B0[2].vy = *(s16 *)(p + 0x5E) * i / n;
            sp->unk_B0[1].vy = sp->unk_B0[3].vy = *(s16 *)(p + 0x5E) * (i + 1) / n;
            sp->unk_B0[0].vz = sp->unk_B0[2].vz = *(s16 *)(p + 0x62) * i / n;
            sp->unk_B0[1].vz = sp->unk_B0[3].vz = *(s16 *)(p + 0x62) * (i + 1) / n;
            sp->unk_100 = RotAverage4(&sp->unk_B0[0], &sp->unk_B0[1], &sp->unk_B0[2],
                                      &sp->unk_B0[3], (s32 *)(q + 0x8), (s32 *)(q + 0xC),
                                      (s32 *)(q + 0x8), (s32 *)(q + 0xC), &sp->unk_D0,
                                      &sp->unk_D4) -
                           d - 6;
            if ((sp->unk_28 & 0x8) != 0)
            {
                if ((sp->unk_28 & 0x4) != 0)
                {
                    s->unk_0C[3] |= 0x2;
                }
                else
                {
                    s->unk_0C[3] &= 0xFD;
                }
            }
            *(s32 *)(q + 0x4) = *(s32 *)((u8 *)s + 0xC);
            q[3] = 3;
            q[7] = 0x40;
            if ((sp->unk_28 & 0x8) != 0)
            {
                q[7] = (sp->unk_28 & 0x4) == 0 ? 0x40 : 0x42;
            }
            i++;
            addPrim(sp->unk_24 + sp->unk_100 * 4, q);
        }
    }
    q2 = *(u8 **)(g->unk_00 + 0x8D0);
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)q2 + 0xC;
    func_80067F20((u32 *)q2, 0, 0, GetTPage(0, 1, 0, 0), 0);
    addPrim(sp->unk_24 + sp->unk_100 * 4, q2);
    PopMatrix();
}
