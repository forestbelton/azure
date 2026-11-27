/* PARKED at 492 target / 492 candidate words / 10 ALIGNED DIFFERENCES,
   ALL TEN REGISTER-ONLY.  agent-h363, then agent-h310 (2026-11-26), who did
   not change the body and did change what is known about it.

   READ THIS FIRST: THE HEADLINE COUNT WENT UP 7 -> 10 ON PURPOSE, and
   `parkresidue' will rank this park lower than it deserves.  `aligndiff
   --breakdown' now says so itself: "right word count, no opcode and no
   position rows -- this body is STRUCTURALLY COMPLETE and its whole residue
   is allocation."  Every word, opcode, displacement and instruction POSITION
   is the target's.

   ========================================================================
   agent-h310's HEADLINE: THE ARITHMETIC IS SOLVED, IT REPRODUCES ALL THREE
   MEASURED BODIES, AND IT PROVES THIS BODY'S SHAPE CANNOT CLOSE.
   ========================================================================

   RETRACTED (both halves), proofs below: "`.lreg''s `used N times across M
   insns' is flow's REG_LIVE_LENGTH, computed before sched1, so plugging it
   into QTY_CMP_PRI gives an order that does not reproduce either observed
   assignment."

   (a) IT IS NOT FLOW'S NUMBER.  One compile, one function, two dumps:

           reg   .flow says        .lreg says
           352   3 refs /  8       3 refs / 12
           356   2 refs /  2       2 refs /  8
           350   3 refs /  5       3 refs /  7
            89   5 refs / 11       5 refs /  7

       The recompute is `shorten_lifetimes (insns)' at toplev.c:3568 -- a
       CYGNUS LOCAL (mentoropt/law) pass that runs BETWEEN sched1 and
       local_alloc and has its own `.shorten' dump (which is why cc1psx emits
       a `.shorten' that upstream 2.7.2 has no suffix for).  So `.lreg''s
       numbers ARE post-sched1 and ARE the ones local-alloc prices.

   (b) IT DOES REPRODUCE THE ASSIGNMENT -- on three bodies -- once the right
       SORT is applied.  block_alloc does NOT qsort when the block has
       exactly three quantities.  local-alloc.c:1593-1618 hand-rolls that
       case, and the comparisons pass the LITERAL indices 0, 1, 2 as QUANTITY
       NUMBERS while EXCHANGE permutes qty_order:

           step 1   if (qty_compare (0, 1) > 0) EXCHANGE (0, 1);
           step 2   if (qty_compare (1, 2) > 0) EXCHANGE (2, 1);
           step 3   if (qty_compare (0, 1) > 0) EXCHANGE (0, 1);

       STEPS 1 AND 3 TEST THE SAME CONDITION, so they cancel.  With q0, q1, q2
       in BIRTH order, s1 = (PRI(q1) > PRI(q0)) and s2 = (PRI(q2) > PRI(q1)),
       the only reachable allocation orders are

           s1 & s2    -> (q2, q1, q0)
           s1 & !s2   -> (q0, q1, q2)
           !s1 & s2   -> (q0, q2, q1)
           !s1 & !s2  -> (q0, q1, q2)

       -- THREE of the six permutations, and THE MIDDLE-BORN QUANTITY CAN
       NEVER BE ALLOCATED FIRST.

   THE MODEL, stated so it can be used without hand-counting:

       PRI(q) = (int) ((double) (floor_log2 (refs) * refs * size)
                       / live * 10000)

       refs = `.lreg''s "used N times"; size = 1 for SI (PSEUDO_REGNO_SIZE is
       in WORDS); live = `.lreg''s "across N insns" FOR THE PSEUDO THAT BORE
       THE QUANTITY.  combine_regs merges the ior's destination into the
       load's quantity, so take the LOAD's printed length and ignore the ior
       pseudo's own 2-insn line.  find_free_reg then scans ascending, so
       first-allocated takes $v0, second $v1, third $a0 (there is no
       REG_ALLOC_ORDER in config/mips/mips.h).

       Hand-counting also works and is worth knowing: birth = 2 * (the insn's
       index among the block's non-NOTE insns, from 1), death = 2 * (index of
       the last use), read off the `.lreg' RTL.  That reproduces the PRINTED
       length exactly for the D value and the n value in all three bodies and
       is 2 LESS for the `high' pseudo in all three (12 v 10, 22 v 20, 8 v 6).
       USE THE PRINTED NUMBER.  Why the `high' is +2 is NOT ESTABLISHED; it is
       the one pseudo carrying a REG_EQUIV note, which is what
       update_equiv_regs looks at, but I did not read that pass.

   THREE WITNESSES (all computed from `.lreg', all confirmed against the
   emitted registers):

   | body | birth order         | refs/live            | sort  | observed |
   |------|---------------------|----------------------|-------|----------|
   | this | high, D, n          | 3/12, 2/6, 2/8       |[0,1,2]| high $v0, D $v1, n $a0 |
   | vN1  | high, n, D          | 3/22, 2/6, 2/14      |[0,1,2]| high $v0, n $v1, D $a0 |
   | vN3  | n, high, D          | 2/3, 3/8, 2/4        |[0,2,1]| n $v0, D $v1, high $a0 |

   WHY THIS BODY CANNOT CLOSE, AND IT IS A PROOF, NOT A FIGURE.  The three
   quantities are born high (insn 958) < D value (961) < n value (982).  The
   target's assignment (D value $v0, n value $v1, high $a0) requires the
   allocation order (D, n, high) -- the middle-born first -- which the sort
   above cannot produce for ANY values of the three PRIs.  So the previous
   park's "WHAT TO TRY NEXT: lengthen 352's life ... it is a ONE-DIMENSIONAL
   search now" is DISPROVED: PRI(high) appears only in the s1/s3 condition,
   which is tested twice and cancels, so changing it alone cannot move the
   high off $v0.  The only thing it can buy is (n, D, high) -- n in $v0 --
   which is not the target either.

   WHAT IS ACTUALLY NEEDED, and it is still one-dimensional but on a
   DIFFERENT axis: THE n VALUE MUST BE BORN BEFORE THE D VALUE.  Then the
   birth order is (high, n, D), the target order is (q2, q1, q0), and the
   conditions are exactly

       PRI(n) > PRI(high)   i.e.  L_high > 1.5 * L_n
       PRI(D) > PRI(n)      i.e.  L_D    < L_n

   (refs are fixed at 3 for the high and 2 for each value, so floor_log2 is 1
   throughout and the refs cancel.)  vN1 ALREADY SATISFIES THE FIRST --
   L_high 22 against 1.5 * 6 = 9 -- and fails ONLY the second, 14 against 6.
   So the search is: the n chain spread over >= 3 insn slots, the D chain
   (lw / ori / sw) CONTIGUOUS, and the `high' still at the top of the block.

   THE ASSUMPTION IS NOW CONFIRMED, not assumed: 98/355 and 356/357 ARE each
   ONE quantity, so next_qty is 3 and the quirk sort applies.  Proof: price
   the no-combine alternative (5 quantities, proper qsort) and it predicts 356
   in $v1 with 357 in $v0 -- two registers for one ior chain -- while the
   emitted code is `lhu a0,30(a1); ori a0,a0,0x8000; sh a0,30(a1)', one
   register.  (Retract "consistent with both combine_regs merging them and
   with disjoint births".)

   agent-h310's MEASUREMENTS, all off the 492/10 body below:

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | vN1  n read+store ABOVE the three clears, array clears  |  492  |  14  |
   |      6 register + 8 position; high $v0, n $v1, D $a0; .lreg 3/22, 2/6, 2/14
   | vN2  the same with CAST clears                          |  492  |  14  |
   |      BYTE-IDENTICAL to vN1.  So park fact 2 (the three array refs) is
   |      CONDITIONAL on the clears sitting BEFORE the D load: once the n
   |      chain is above them, `w = D_800814A0' is first in RTL and the
   |      anti-dependence alone keeps it there, so cast v array costs nothing.
   | vSPLIT  a separate local `n2' for case 6's node pointer  |  491  |  16  |
   |      ONE WORD SHORT: the `addu $a1,$v0,$zero' copy is GONE, because a
   |      block-local destination lets combine_regs tie the test load to it
   |      and delete the copy.  THE TARGET'S NODE POINTER MUST THEREFORE BE
   |      THE FUNCTION-SCOPE `n' (a global pseudo, reg_qty -1, which
   |      combine_regs refuses) -- that is what keeps the copy alive.  A
   |      fourth quantity cannot be bought this way.
   | vN3  n RMW split (`v = n->unk_1E' then `n->unk_1E = v | 0x8000'), one
   |      clear between the two, `w = D_800814A0' moved below all three
   |      clears, cast clears                                |  493  |  18  |
   |      The layout asked for WAS delivered -- `.lreg' block 52 reads copy,
   |      lhu, clear, ior-n, sh, clear, clear, high, lw, ior-D, sw -- but
   |      sched1 put the `high' at position 8 instead of 1, L_high fell to 8,
   |      and the order came out (q0, q2, q1).  Also lost the delay slot (a
   |      `nop' appears) and the `lui' left the `beqz' slot.

   NOT ESTABLISHED, and it is the next agent's one question: whether any C
   spelling pins the `(set r (high SYM))' insn at the TOP of the block while
   its `lw' stays at the BOTTOM.  The insn has no operands, so nothing can
   depend on it; vN1 has it at position 1 and vN3 at position 8 with no
   source change aimed at it.  That is a sched.c priority/LUID question --
   read `.sched' with tools/decomp/sched.py rather than sweeping C.

   WHAT agent-h310's SWEEP HELD CONSTANT: every variant kept the three
   clears, the `do { } while (0)' device, the `n->unk_1E' field form, the `w'
   local's type and all of cases 0-5.  I varied ONLY the case-6 statement
   order, the clears' cast-versus-array spelling, the node pointer's scope,
   and whether the n read/modify/write was one statement or three.  The unit
   gate was 50 names / 50 rows with exactly one non-zero row (this body).

   ========================================================================
   EVERYTHING BELOW IS agent-h363's AND STILL HOLDS.
   ========================================================================

   THE PREVIOUS PARK'S MECHANISM IS DISPROVED, and its proof stands as a
   measurement of something else.  It said: "It is a sched2 tie: both chains
   have the same critical path, so rank_for_schedule falls through to
   INSN_LUID ... TWENTY-TWO SPELLINGS MEASURED AND REJECTED."  The twenty-two
   figures are real.  The conclusion is not: nothing in that list could have
   won, because the thing that pinned the schedule was a REGISTER, not a tie.
   Read `-da' `.sched2' on a one-function probe and the `high' insn carries

       (insn 976 ... (set (reg:SI 2 v0) (high:SI (symbol_ref "D_800814A0")))
            157 {high} (insn_list:REG_DEP_ANTI 959 (nil)))

   -- an ANTI-DEPENDENCE on insn 959, the `n' copy, because local-alloc had
   put the `high' in $v0, which is the register the copy READS.  The target
   has the `high' in $a0.  So the D_800814A0 chain could not be scheduled
   ahead of the copy in ANY statement order: it was not allowed to be.
   WHAT ITS SWEEP HELD CONSTANT: all 22 spellings varied STATEMENT ORDER and
   the shape of the `n' copy; not one of them changed which register the
   `high' pseudo could be given, and the register is upstream of the schedule
   (toplev.c: sched1 :3548, shorten_lifetimes :3568, local_alloc :3585,
   global_alloc :3617, sched2 :3661 -- the allocators sit BETWEEN the two
   schedulers).

   THE PARK'S DEVICE IS NOT THE RESIDUE, measured rather than assumed.
   Moving the bump off `*(s32 *)(p + 0xA0) = 0;' and onto the park's other
   priced scope, `*(s16 *)(p + 0xB2) = z;' in case 2, measures 492 words / 8
   rows AND THE SAME 8 ROWS on the body below's predecessor -- byte-identical
   output.  The two scopes are interchangeable and the loop note's barrier
   lands on a store the target already has last.  Keep the bump; it is still
   worth 132 rows -> 7 (the $s2/$s3 exchange), and vE2 below shows what
   happens when a statement move disturbs it: 133 rows.

   WHAT ACTUALLY MOVED THE WORDS, three changes, each useless alone:

   1. `D_800814A0 |= 0x8000;' BEFORE `n->unk_1E |= 0x8000;' (the park had them
      the other way round, one of its 8 orderings).  ALONE on the old body:
      492 / 8, and it fixes the ORDER of the four interleaved ori/store words
      -- 404 ori(D), 405 ori(n), 406 sw(D), 407 sh(n) all land right.

   2. THE THREE p CLEARS AS ARRAY REFS -- `((s16 *)p)[0x56] = 0;',
      `((s32 *)p)[0x29] = 0;', `((s32 *)p)[0x24] = 0;' for p + 0xAC, p + 0xA4,
      p + 0x90.  ALONE: 492 / 7, byte-identical to the park's body -- FREE,
      and that is why the park recorded its own COMPONENT_REF experiment as
      "MEASURED FREE here and the invented typedef is not in this body".  It
      is half of a pair.  This is MEM_IN_STRUCT_P without inventing a struct:
      expr.c:5347 (`case INDIRECT_REF') sets MEM_IN_STRUCT_P whenever
      TREE_OPERAND (exp, 0) is a PLUS_EXPR, and an array ref IS
      INDIRECT_REF (PLUS_EXPR (...)) while `*(s32 *)(p + K)' is
      INDIRECT_REF (NOP_EXPR (PLUS_EXPR (...))) -- the cast interposes and the
      test fails.  The dumps show it: the clears become `(mem/s:SI ...)' and
      the landed `d[0x72] = ...' array refs in this same body were already
      `mem/s' all along.  What it BUYS is sched.c:860 true_dependence's
      fixed-scalar-versus-varying-struct escape, so the `lw %lo(D_800814A0)'
      stops depending on the three clears and moves from 403 to 399.
      ALL THREE MUST BE ARRAY REFS: one or two of the three measures 492 / 8
      and reverts to the pre-hoist shape (vC2/vC3/vC4 below, identical rows).
      AMENDED BY agent-h310: free ONLY while the clears precede the D load --
      see vN2 above.

   3. `D_800814A0' READ AND STORED THROUGH A LOCAL -- `w = D_800814A0;' as the
      FIRST statement of the block and `D_800814A0 = w | 0x8000;' later.  This
      is what gives the `high' insn a LUID below the `n' copy's, which is what
      lets local-alloc give it $a0 and dbr put `lui $a0, %hi(D_800814A0)' in
      the `beqz' delay slot.  The park REJECTED this at "splitting D_800814A0
      into a load local and a late store 500 words / 32" -- re-measured here
      it is 493 / 8 with the n-store first and 492 / 8 with the D-store first,
      so that rejection line is wrong by 7 words; the brief's "try a rejected
      change paired anyway" fired exactly as written.

   THE WHOLE RESIDUE IS ONE local-alloc TIE.  The ten rows are five
   instructions and they are a THREE-WAY ROTATION of $v0/$v1/$a0:

       value                             target   this body
       the p + 0xA0 test load (350)      $v0      $v1
       high (D_800814A0 address) (352)   $a0      $v0
       the D_800814A0 value (98/355)     $v0      $v1
       the n + 0x1E value (356/357)      $v1      $a0
       n (89)                            $a1      $a1   ok

   and the test load is DERIVATIVE: 350 is a global allocno, global_alloc runs
   after local_alloc, and it only takes $v1 because local_alloc has already
   put the `high' in $v0 over an overlapping range.  (agent-h310 confirmed the
   mechanism both ways: in the target the `high' holds $a0 over [8,18) so $v0
   is free for 350's range, which ends at the copy.)  So ONE decision decides
   all ten rows: WHICH LOCAL QUANTITY local_alloc ALLOCATES FIRST in block 52.
   The target's order is (D value, n value, high); this body's is (high,
   D value, n value).

   THE REF-BUMP ROUTE IS CLOSED BY THE BARRIER: a `do { } while (0)' would
   double qty_n_refs (local-alloc weights a reference by loop_depth the same
   way flow does), but all three placements lose more to sched.c's loop_notes
   barrier than they gain -- 12, 9 and 18 rows.

   | spelling (all on the 492 / 10 body below unless said)   | words | rows |
   |---------------------------------------------------------|-------|------|
   | THE BODY BELOW (3 array clears, D-first, w local)       |  492  |  10  | all register
   | the park's old body (cast clears, n-first, D |=)        |  492  |   7  | 1 opcode + 4 position + 2 register
   |   ... + all three clears as array refs, NOTHING ELSE    |  492  |   7  | FREE, same rows
   |   ... + D-first swap only (vB)                          |  492  |   8  | ori/store order FIXED, lui still $v0
   |   ... + D-first swap + array clears (vU)                |  492  |   8  | lw at 399 right, lui/copy transposed
   |   ... + w local + D-first, CAST clears (vD)             |  492  |   8  | lui $a0 RIGHT, lw before copy
   |   ... + w local, n-store first, cast clears (v1)        |  493  |   8  |
   |   ... + w local only, &D_800814A0 address local (v2)    |  492  |  10  |
   | one or two of the three clears as array refs (vC2-4)    |  492  |   8  | identical rows to vD
   | the A0 test/read/store as array refs too (vC1)          |  492  |  10  | identical rows
   | the clears reordered 0x90, 0xA4, 0xAC (vE1)             |  492  |  14  |
   | the clears moved above the `n' read (vE2)               |  492  | 133  | breaks the p/d reference balance
   | `w |= 0x8000; D_800814A0 = w;' as two statements (vD1)  |  492  |   8  | reverts to the vD shape
   | n-store, A0 store, D-store last (vD2)                   |  492  |  10  | sw lands at 408
   | D-store, A0 store, n-store (vD3)                        |  493  |  20  |
   | the device moved to the p + 0xB2 scope (vP)             |  492  |   8  | BYTE-IDENTICAL to vD
   | do { } while (0) round `D_800814A0 = w | 0x8000;' (vW1) |  492  |  12  | barrier beats the ref bump
   | do { } while (0) round `w = D_800814A0;' (vW2)          |  492  |   9  |
   | do { } while (0) round `D_800814A0 |= 0x8000;' (vW3)    |  494  |  18  |
   | `w = &D; n = ...; v = *w;' three statements (vJ)        |  492  |   8  | combine folds it back to vD exactly
   | D statement second, no w local (vA)                     |  494  |  20  |
   | D-first with `w = &D' + array clears (vG/vY3)           |  494  |   8  |

   EVERYTHING ELSE THE PREVIOUS PARK ESTABLISHED STILL HOLDS: the two jump
   tables, the b21 donor, the five measured facts (the D_80176490 table named
   twice, the 0x14-before-0x10 store order in case 5, the four-deep c + 0x28
   chain, out[2] through `z', and `n->unk_1E' as the struct field -- that last
   one re-checked: as `*(u16 *)((u8 *)n + 0x1E) |= 0x8000' it is still two
   words longer).  The two "not levers" (&& versus nested ifs, 0xBFFFFFFF
   versus ~0x40000000) were not re-priced on this body and are UNPRICED.

   WHAT IT IS: the actor's +0x9B seven-state machine for the three-slot carry.
   State 0 picks the slot triple out of (d + 0x46) & 0x3FFF and hands it to
   func_800A94A0; state 1 waits on func_8003F270; states 2..6 run a +0xAE
   countdown each with its own payload.  SOURCE: the landed func_b21_80175480
   in csrc/ovl_dng_b21.c (286 words), via CALLEE.txt at 13-of-19 symbols.
   OWNS TWO JUMP TABLES, jtbl_b29_80170850 (8 words, states 0..6 + 1 pad) and
   jtbl_b29_80170870 (7 words, case set 1..7, entry index 3 carrying the
   DEFAULT label .Lb29_801730DC).  ARM ORDER STILL NOT RE-CHECKED BY COMPILE
   -- ovlverify cannot see it, so a future agent must run `tools/cdkgcc -S'
   and read the .rdata labels in address order before landing.  agent-h310
   did not run it either.  dngfam: 1 member.

   DECLARATIONS
   extern u8 D_80176460[];
   extern u8 D_80176490[];
   extern u8 D_80176498[];
   extern u32 D_800814A0;
   extern s32 D_8008346C;
   extern s16 D_80083228;
   extern Unk80083462 D_80083460;
   s32 func_8003F270(void);
   u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
   s32 func_800A05A4(u8 *, s32, s32, s16, s32);
   s32 func_800A94A0(u8 *, u8 *, s32, u8 *);
   void func_800BB044(u8 *);
   s32 func_800A56E0(s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800A4ACC(u8 *p);
   void func_80047784(u8 *, s32, s32);
   s32 func_b29_80175858(u8 *, UnkVec *, u8 *);
   void func_b29_80171094(u8 *, UnkVec *, u8 *, u8 *);
   END DECLARATIONS
*/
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
    u32 w;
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
        if (func_8003DE58(*(u8 **)(c + 0x8), (UnkSlot *)c, out, 0) != NULL)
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
            *(s16 *)(p + 0x92) += (s16)*(u16 *)(p + 0xB2) >> 4;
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
            w = D_800814A0;
            n = *(UnkNode **)(p + 0xA0);
            ((s16 *)p)[0x56] = 0;
            ((s32 *)p)[0x29] = 0;
            ((s32 *)p)[0x24] = 0;
            D_800814A0 = w | 0x8000;
            n->unk_1E |= 0x8000;
            do
            {
                *(s32 *)(p + 0xA0) = 0;
            } while (0);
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
