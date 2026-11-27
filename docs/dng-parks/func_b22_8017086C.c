/* func_b22_8017086C -- SOLVED at 288 words against 288, 0 ALIGNED DIFFERENCES.
   1 member (dngfam --landed), 288 words, so this closure is worth exactly its
   own count and no replication.

   agent-h307, 2026-11-26.  THREE CHANGES FROM THE 13-ROW PARKED BODY, each
   measured one at a time from the body below with the file restored and
   diffed back to byte-identical between edits:

   | spelling                                                   | words | rows |
   | the parked 2026-11-26 body (13 rows)                       |  288  |  13  |
   | + FIRST abs as a ternary too (both `abssi2')                |  287  |   6  |
   | + `w = y; n = w / 16;' for `t = y; n = t / 16;'              |  288  |   3  |
   | + the +0x7 flag through its own test temporary  == BELOW     |  288  |   0  |

   ===================================================================
   WHAT EACH CHANGE DID, AND WHICH WORDS MOVED

   (1) BOTH ABS ARE `x = x >= 0 ? x : -x;', NOT ONE `if' AND ONE TERNARY.
   The target's two abs blocks are mips.md:1766 `abssi2' in its SAME-REGISTER
   arm -- `bgez %1,1f%#' + `subu %0,$0,%0' -- whose `%#' emits nothing in
   `.set reorder', so GAS supplies the delay-slot `nop'.  reorg never sees
   that branch and can never fill it, which is why target words 71 and 75 are
   both `nop'.  Written as an `if' the same three words come out through a
   real CODE_LABEL and reorg DOES fill the slot: as `if'+ternary (the parked
   body) `fill_eager_delay_slots' DUPLICATES `y = w' into word 71 and
   redirects the branch past the copy -- same word count, wrong registers --
   and as `if'+`if' `fill_simple_delay_slots' MOVES the copy into the second
   `bgez's slot (reorg.c:3086, the backward scan) for 287 words.

   (2) THE POST-MAX TEMPORARY IS `w' REUSED, NOT A SEPARATE `t'.
   With both abs as ternaries, `(set w (abs w))' and `(set y w)' are adjacent
   with `w' dying in the copy, so combine substitutes and emits the
   DIFFERENT-REGISTER arm of `abssi2' -- `bgez $v0,1f / move $a0,$v0 /
   subu $a0,$0,$a0' -- three words where the target has four.  **Giving `w' a
   later SET is what blocks the merge:** writing `w = y; n = w / 16;' instead
   of `t = y; n = t / 16;' makes `reg_n_sets(w)' 3, the copy stops being the
   insn `w' dies into, the in-place abs survives, and words 68..81 come out
   BYTE-EXACT, registers included.  This also fixed the register of the
   +0x7 value's allocno as a side effect (13 -> 3 rows, not 13 -> 10).
   `s32 t' is then unused and removing its declaration is free (0 both ways).

   SIX SPELLINGS THAT DO *NOT* BLOCK THE MERGE, all 287 / 6 from (1):
   the max compared on `w' instead of `y' (cse rewrites it back to `y' -- the
   parked body's claim, now confirmed in the merge shape too); `t = w;'
   inserted before `t = y;' (flow deletes the dead store, so the reference is
   never counted); `do { y = w; } while (0);' around the copy; `n = y / 16'
   with no temp; an `else { y = w; }' arm on the max; and the x-abs moved
   between the w-abs and the copy (287 / 15).  **A reference that cse or flow
   removes is not a reference: flow.c runs BEFORE combine and counts what
   survives it, so the blocker has to be a real later SET.**

   (3) THE +0x7 FLAG GOES THROUGH ITS OWN TEST TEMPORARY.
   `docs/matching-levers.md's `REUSE THE TEST'S OWN TEMPORARY AS THE VALUE TO
   BEAT jump.c's STORE-FLAG HOIST' and its refinement
   `"REUSE THE TEST'S OWN TEMPORARY AS THE VALUE" IS A REGISTER LEVER FIRST'
   describe this residue exactly -- "the 3 are `v' in `$a0', on exactly the
   two `li's and the `sb'".  Read off `.greg' before the fix: the hoisted
   `(set 216 (const_int 66))' (insn 609, placed by jump1 BETWEEN the `andi'
   and its branch) makes allocno 216 live across the `andi' whose pseudo
   local-alloc had already put in `$v0', so `;; 216 conflicts: ... 2 29' and
   `find_reg' took `$a0'.  `f = sp->unk_28 & 0x4; if (f == 0) f = 0x40;
   else f = 0x42; q[7] = f;' makes the mask, the branch operand and the
   stored value ONE pseudo, the conflict with `$v0' disappears, and all
   three words land.

   RE-PRICED FROM THE 3-ROW BODY and NOT better: the arms swapped
   (`!= 0 ? 0x42 : 0x40', 5); a `(u8)' cast on one arm (5); `?:' with no
   `!= 0' (5); the value through an `s32 f' with the ternary kept (6); a
   nested `if`/`else' pair of stores (291 / 78); one store in one arm only
   (287 / 5).  FLAT at 3, i.e. not measurable, so do not spend compiles on
   them: `*(u8 *)(q + 0x7)' for `q[7]' on both stores; `q[7] = 0x40' before
   `q[3] = 3'; an `(s32)' cast on the masked value.

   ===================================================================
   RETRACTIONS, with the proofs left standing

   * The parked body's RETRACTION -- "the three +0x7 rows are NOT downstream
     of cluster 1, they are an INDEPENDENT caller-saved-temp allocation" --
     was right that they survive the 287 and 289 bodies (re-measured here:
     A287 = 287 / 5 and B289 = 289 / 5, and both carry all three +0x7 rows),
     and WRONG that they are independent.  They vanish on their own when
     change (2) lands: 288 / 3 with the +0x7 statement untouched, then the
     same statement that was "worth +2 rows" at 287 is worth all three.  The
     correct statement is **the +0x7 allocno's register is independent of the
     abs/max REGISTERS but not of the abs/max ALLOCNO COUNT.**
   * The parked body's "ONE allocno-priority flip in `allocno_compare'" is a
     true reading of the 288/13 body's `.greg' and a DEAD END as an axis: the
     flip is a consequence of the `if'+ternary shape, and the shape change in
     (1) removes it rather than out-pricing it.  Nothing on the park's named
     axis -- raise `x's reference count, shorten its live range, lengthen
     `y's -- was needed.  Measured on that axis and flat at 288 / 13: the two
     loads in the other order; `n = y / 16' with no temp; `if (x > y)'; both
     of those together.  The max as `if/else' into `t' is 288 / 12 and the
     `i = 0' hoist 289 / 17.

   ===================================================================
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
   HEAD.  Everything from the segment count down was read off the listing.

   STILL LOAD-BEARING, from the earlier sessions and unchanged here:

   (a) `s->unk_0C[3] |= 0x2' AND `s->unk_0C[3] &= 0xFD' IN TWO ARMS, NOT A
   VALUE TERNARY.  The ternary is 288 / 31, a three-way rotation of `s', `p'
   and the 0xFFFFFF mask over $s4/$s5/$s6: the two `|=' arms give `s' 17
   references instead of 15, `floor_log2' crosses to 4, and `s' is allocated
   first.  jump2 cross-joins the two `sb $v0, 0xF($s4)'.
   (b) THE SEGMENT LOOP IS A `while (i < n)', NOT `if (n > 0) { do ... }'
   (288 / 7 -- an extra `move $a0, $zero' ahead of the loop).  loop.c hoists
   the 0xFFFFFF and 0xFF000000 addPrim masks into the preheader ($s5, $s7), so
   it IS a real loop and the goto-back-edge lever does not apply.
   (c) The six priced spellings in the dress block: the +0x7 conditional at
   all; `*(s32 *)(q + 0x4) = *(s32 *)((u8 *)s + 0xC)' BEFORE `q[3] = 3';
   `q = *(u8 **)(g->unk_00 + 0x8D0)' re-read from `g' inside the loop;
   the six interpolated stores written `sp->unk_B0[0].vx = sp->unk_B0[2].vx =
   <expr>' with the [2] lvalue INNERMOST; RotAverage4's fifth through eighth
   arguments being `q + 0x8, q + 0xC, q + 0x8, q + 0xC'; and `(u32)q + 0x10'
   for the cursor bump.

   OWNS NO JUMP TABLE and no rodata (`provision_batch' reports tables:0 for
   b22).  The listing opens at `glabel'.  All eleven `jal' targets are spelled
   by their real names and need no declaration; only func_80067F20 does.

   PRE-EXISTING WARNINGS, not mine: `declcheck.py b22' reports six
   `passing arg 5..10 of RotAverage4 from incompatible pointer type' on this
   body.  They come from the load-bearing `(s32 *)(q + 0x8)' spelling and were
   there before this session.  Leave them.

   GATE, run on the unit copy with the body spliced in: 41 definitions, 0
   INCLUDE_ASM stubs, func_b22_8017086C asserted present in the real-body
   list, `ovlverify' 41 names / 41 rows / every row `0 differing' / exit 0,
   and a differential against csrc/ovl_dng_b22.c showing func_b22_8017086C as
   the only added definition and NO other body changed.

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
    s32 w;
    s32 f;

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
    w = w >= 0 ? w : -w;
    y = w;
    x = x >= 0 ? x : -x;
    if (y < x)
    {
        y = x;
    }
    w = y;
    n = w / 16;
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
                f = sp->unk_28 & 0x4;
                if (f == 0)
                {
                    f = 0x40;
                }
                else
                {
                    f = 0x42;
                }
                q[7] = f;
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
