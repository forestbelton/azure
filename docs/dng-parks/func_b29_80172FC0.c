/* PARKED at 492 target / 492 candidate words / 10 ALIGNED DIFFERENCES,
   ALL TEN REGISTER-ONLY.  agent-h363, 2026-11-26, rewritten from the
   agent-h2xx park whose body measured 492/7.

   READ THIS FIRST: THE HEADLINE COUNT WENT UP 7 -> 10 ON PURPOSE, and
   `parkresidue' will now rank this park lower than it deserves.  The 7-row
   body had 1 opcode row, 4 position rows and 2 register rows and a WRONG
   stated mechanism.  This body has ZERO position and ZERO opcode rows: every
   word, every opcode, every displacement and every instruction POSITION in
   the whole function is now the target's, and the entire residue is that
   three values hold each other's register in one basic block.  The old
   spelling is one line away (see the table) if a count is ever wanted back.

   THE PREVIOUS PARK'S MECHANISM IS DISPROVED, and its proof stands as a
   measurement of something else.  It said: "It is a sched2 tie: both chains
   have the same critical path, so rank_for_schedule falls through to
   INSN_LUID ... TWENTY-TWO SPELLINGS MEASURED AND REJECTED, and because they
   all leave the same seven rows they are ONE fact and not twenty-two."  The
   twenty-two figures are real.  The conclusion is not: nothing in that list
   could have won, because the thing that pinned the schedule was a REGISTER,
   not a tie.  Read `-da' `.sched2' on a one-function probe and the `high'
   insn carries

       (insn 976 ... (set (reg:SI 2 v0) (high:SI (symbol_ref "D_800814A0")))
            157 {high} (insn_list:REG_DEP_ANTI 959 (nil)))

   -- an ANTI-DEPENDENCE on insn 959, the `n' copy, because local-alloc had
   put the `high' in $v0, which is the register the copy READS.  The target
   has the `high' in $a0.  So the D_800814A0 chain could not be scheduled
   ahead of the copy in ANY statement order: it was not allowed to be.  The
   park had the right basic block, the right two chains and the wrong pass.
   WHAT ITS SWEEP HELD CONSTANT: all 22 spellings varied STATEMENT ORDER and
   the shape of the `n' copy; not one of them changed which register the
   `high' pseudo could be given, and the register is upstream of the schedule
   (toplev.c: sched1 :3548, local_alloc :3585, global_alloc :3617, sched2
   :3661 -- the allocators sit BETWEEN the two schedulers).

   THE PARK'S DEVICE IS NOT THE RESIDUE, measured rather than assumed.  The
   brief's "the park's own do { } while (0) may BE the residue" was checked:
   moving the bump off `*(s32 *)(p + 0xA0) = 0;' and onto the park's other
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

   3. `D_800814A0' READ AND STORED THROUGH A LOCAL -- `w = D_800814A0;' as the
      FIRST statement of the block and `D_800814A0 = w | 0x8000;' later.  This
      is what gives the `high' insn a LUID below the `n' copy's, which is what
      lets local-alloc give it $a0 and dbr put `lui $a0, %hi(D_800814A0)' in
      the `beqz' delay slot.  The park REJECTED this at "splitting D_800814A0
      into a load local and a late store 500 words / 32" -- re-measured here
      it is 493 / 8 with the n-store first and 492 / 8 with the D-store first,
      so that rejection line is wrong by 7 words; I cannot tell whether the
      park's 500 came from reusing the existing `x' local (whose live range
      spans case 0 and ten calls) or from a different statement order, but the
      brief's "try a rejected change paired anyway" fired exactly as written.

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
   put the `high' in $v0 over an overlapping range.  So ONE decision decides
   all ten rows: WHICH LOCAL QUANTITY local_alloc ALLOCATES FIRST in block 52.
   find_free_reg (local-alloc.c:2229) scans hard registers ASCENDING and the
   MIPS backend defines no REG_ALLOC_ORDER, so first-allocated takes $v0,
   second $v1, third $a0.  The target's order is therefore
   (D value, n value, high); this body's is (high, D value, n value).

   THE ARITHMETIC, AND WHY I COULD NOT FINISH IT.  block_alloc sorts by
   QTY_CMP_PRI (local-alloc.c:1693)

       (int) ((double) (floor_log2 (qty_n_refs) * qty_n_refs * qty_size)
              / (qty_death - qty_birth) * 10000)

   descending (qty_compare returns PRI(q2) - PRI(q1); qty_order[0] is
   allocated first), ties broken on qty NUMBER, earlier-born first.  The
   direction is confirmed by the pair vD/vV below: with cast clears the
   `high' pseudo 352 lives "across 18 insns" (`.lreg') and is allocated LAST
   -> $a0; with all three clears as array refs sched1 hoists them to the top
   of the block, 352's life falls to 12 insns, its PRI rises above the other
   two and it is allocated FIRST -> $v0.  That is the whole trade this park is
   now stuck in, and it is a real trade, not a sweep artefact: THE HOIST THAT
   FIXES THE POSITIONS IS THE SAME HOIST THAT SHORTENS THE high's LIFE.
   What I could NOT do is predict the crossing point, because
   `qty_birth'/`qty_death' are local-alloc's own half-insn indices and NO DUMP
   PRINTS THEM -- `.lreg''s "used N times across M insns" is flow's
   REG_LIVE_LENGTH, computed before sched1, so plugging it into QTY_CMP_PRI
   gives an order that does not reproduce either observed assignment.  This is
   the same unit-mismatch the brief records for global_alloc, one pass down.
   ASSUMPTION, NOT ESTABLISHED: that 98/355 and 356/357 are each ONE quantity
   (they share a register in every variant, which is consistent with both
   combine_regs merging them and with disjoint births at the `ior').

   WHAT TO TRY NEXT, and it is a ONE-DIMENSIONAL search now: make the `high'
   quantity's PRI fall below the n value's WITHOUT losing the hoist -- i.e.
   lengthen 352's life (its 3 refs are fixed: set, lw, sw) by one or two
   local-alloc slots, or shorten the n value's.  What I measured and what it
   cost:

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

   THE REF-BUMP ROUTE IS CLOSED BY THE BARRIER, and that is a finding: a
   `do { } while (0)' would double qty_n_refs (local-alloc weights a reference
   by loop_depth the same way flow does), but all three placements lose more
   to sched.c's loop_notes barrier than they gain -- 12, 9 and 18 rows.  The
   bump has to come from a reference that survives to local-alloc and costs no
   note, i.e. combine's deleted-operation trick, and I did not find one here.

   EVERYTHING ELSE THE PREVIOUS PARK ESTABLISHED STILL HOLDS and is unchanged
   by this rewrite: the two jump tables, the b21 donor, the five measured
   facts (the D_80176490 table named twice, the 0x14-before-0x10 store order
   in case 5, the four-deep c + 0x28 chain, out[2] through `z', and
   `n->unk_1E' as the struct field -- that last one re-checked on THIS body:
   as `*(u16 *)((u8 *)n + 0x1E) |= 0x8000' it is still two words longer).  The
   two "not levers" (&& versus nested ifs, 0xBFFFFFFF versus ~0x40000000) were
   not re-priced on this body and should be treated as unpriced.

   WHAT IT IS: the actor's +0x9B seven-state machine for the three-slot carry.
   State 0 picks the slot triple out of (d + 0x46) & 0x3FFF and hands it to
   func_800A94A0; state 1 waits on func_8003F270; states 2..6 run a +0xAE
   countdown each with its own payload.  SOURCE: the landed func_b21_80175480
   in csrc/ovl_dng_b21.c (286 words), via CALLEE.txt at 13-of-19 symbols.
   OWNS TWO JUMP TABLES, jtbl_b29_80170850 (8 words, states 0..6 + 1 pad) and
   jtbl_b29_80170870 (7 words, case set 1..7, entry index 3 carrying the
   DEFAULT label .Lb29_801730DC).  ARM ORDER NOT RE-CHECKED BY COMPILE in this
   session -- ovlverify cannot see it, so a future agent must run
   `tools/cdkgcc -S' and read the .rdata labels in address order before
   landing.  dngfam: 1 member, so landing it lands one body.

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
