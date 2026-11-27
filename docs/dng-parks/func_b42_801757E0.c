/* PARKED at 528 words against a 529-word target, 29 ALIGNED DIFFERENCES --
   26 independent plus 3 branch displacements derivative of the one-word
   length fault.  `aligndiff --breakdown': 10 register-only, 5
   immediate/displacement, 3 opcode, 11 position.  agent-h333 (after
   agent-h157), 2026-11-27.  WAS 529 / 56 on arrival.  1 member (dngfam.py).

   THE RESIDUE GROUPED BY ADDRESS -- h157's ONE fault was really THREE, and
   two of them are now closed.  On arrival, grouping the 56 rows by address:

       | case 1, words 81..130   (0x80175924..0x801759E8) | 27 rows |
       | case 2, words 233..258 + 303,305                  | 25 rows |
       | cases 4 and 5, words 403,410,433,434              |  4 rows |

   h157's header says "every differing row is one consistent TWO-REGISTER
   TRANSPOSITION plus the scheduling that follows from it" and "there is no
   extra or absent instruction anywhere outside those two clusters".  THE
   THIRD GROUP IS NEITHER: it is 60 words past case 2, in two sibling cases
   h157 never names, and it is a different mechanism with a different fix.
   GROUP ROWS BY ADDRESS BEFORE BELIEVING ANY "it is all one decision".

   ---------------------------------------------------------------------
   FAULT 1 and 2 (CLOSED, 23 rows): THE $s0/$s1 EXCHANGE IS *NOT* A
   PREFERENCE QUESTION.  `dx' IS A SINGLE-BLOCK LOCAL THAT CROSSES A CALL,
   SO *local-alloc* TAKES $s0 BEFORE global_alloc EVER RUNS.
   ---------------------------------------------------------------------

   Read off `-da' on the one-function standalone (onefunc.py + dump.sh), not
   inferred.  `.lreg' and `.greg' for the parked body:

       Register  95: used 6 times across 11 insns IN BLOCK 10; crosses 1 call
       Register  86: used 28 times across 33 insns; crosses 3 calls
       ;; 19 regs to allocate: 88 97 86 87 94 85 338 489 80 90 358 82 81 98
                               83 264 263 150 91
       ;; 86 conflicts: 80 81 82 83 85 86 87 98 150 2 3 4 5 6 7 16 29
       dispositions: 95 in 16   132 in 16   141 in 16   264 in 16
                     86 in 17   263 in 17

   reg 95 is `dx' and reg 86 is `m'.  `dx' is referenced only in block 10, so
   `reg_basic_block' is not GLOBAL and **local-alloc allocates it**; it
   crosses the second `rand', so it needs a callee-saved register, and
   `find_free_reg' scans `reg_alloc_order' and takes the FIRST one, $s0 (16).
   local-alloc runs BEFORE global_alloc (toplev.c), so by the time `m' is
   considered -- and it is considered THIRD, which is right, its priority is
   the third highest in the function -- **16 is already a HARD CONFLICT in
   86's conflict set** and `m' can only have $s1.  h157's conclusion that
   "`find_reg's preference machinery and not `allocno_compare' is deciding
   here, which is why none of the reference-count levers below moved it" is
   RETRACTED: nothing was deciding in `find_reg' at all, and no reference
   bump on a global allocno could ever have moved a conflict put there by the
   previous pass.  The 2.80 priority figure h157 quotes is CORRECT and is
   exactly why the fault is invisible from the priority side.

   THE SECOND HALF, group 2, is `allocno_compare' and the arithmetic is
   confirmed 19 FOR 19 on this body -- the printed `;; N regs to allocate'
   order is exactly descending `floor_log2(refs) * refs / length':

       263 (xx): 3 refs / 50 insns -> 1 * 3 / 50 = 0.0600
       264 (yy): 3 refs / 46 insns -> 1 * 3 / 46 = 0.0652   <- wins, takes $s0

   so `yy' is allocated first and takes $s0 where the target has `xx' there.

   THE FIX FOR BOTH, ONE CHANGE: **case 1's first jitter and case 2's `yy'
   ARE ONE LOCAL VARIABLE.**  Spelling case 1's `dx' as `yy' makes that
   pseudo span blocks, so local-alloc skips it, $s0 is free when `m' is
   reached, and the merged allocno then CONFLICTS with $s0 through `m' and
   takes $s1 -- after which `xx', which does not conflict with `m', takes
   $s0.  All four assignments land the target's way in one step:

       | as h157 parked it                                    | 529 | 56 |
       | case 1's `dx' spelled `yy' (merge with case 2's yy)   | 528 | 33 |

   and the register rows fall from 40 to 14.  `m' -> $s0, `dx' -> $s1,
   `xx' -> $s0, `yy' -> $s1, and rows 303/305 (the second call's argument
   copies) vanish.

   **THE MERGE PARTNER IS NOT ARBITRARY AND THAT IS THE EVIDENCE.**  Merging
   case 1's jitter with `k' instead -- which makes it global just as well --
   is 528 words / 70 rows, 47 of them register, far WORSE than the parked
   body, and leaves group 2 untouched.  Only `yy' is consistent with the
   target's $s0/$s1 contents, and only `yy' fixes both groups.  The other
   three candidates are excluded by the target's own registers: `xx' is $s0
   where the jitter is $s1, `dy' is $a1, `hh' is a `$v0' call result.

   ---------------------------------------------------------------------
   FAULT 3 (CLOSED, 4 rows): `u8 *e' IS AN INVENTED LOCAL.  CASES 4 AND 5
   WRITE THE SYMBOL AT BOTH SITES.
   ---------------------------------------------------------------------

       word 403  mine `lui $v1'  target `lui $a1, %hi(D_801760A4)'
       word 410  mine `addiu $a1, $v1'  target `addiu $a1, $a1, %lo(...)'
       word 433  mine `lui $v0'  target `lui $a1, %hi(D_b42_8017609C)'
       word 434  mine `addiu $a1, $v0'  target `addiu $a1, $a1, %lo(...)'

   The POSITIONS are right in both (the `lui' is in a branch delay slot in
   each case); only the `(high)' pseudo's register differs, and in the target
   it is the SAME register as the `lo_sum' destination.  Dropping `e' and
   writing `D_801760A4' / `D_b42_8017609C' at both of their uses closes all
   four:

       | with the `e' pointer local (h157's body)             | 528 | 33 |
       | `e' dropped, symbol written at both sites            | 528 | 29 |

   Removing the now-unused `u8 *e;' declaration is FREE (528 / 29 either
   way).  NOTE the tell for next time: an adjacent `lui'/`addiu' pair whose
   two destinations DIFFER means the `(high)' pseudo is not dying into the
   `lo_sum', and a pointer local holding the address is what keeps it alive.

   ---------------------------------------------------------------------
   WHAT IS LEFT: 26 INDEPENDENT ROWS, TWO SCHEDULING FAULTS, NO REGISTER
   FAULT ANYWHERE.
   ---------------------------------------------------------------------

   FAULT 4 -- 17 rows and THE ONE MISSING WORD, case 1 words 116..130.  All
   four stores are dependence-chained and come out in source order in both
   streams (`sh m+0x2', `sh m+0x6', `sw q+0x50', `sw q+0x54' -- the m-store
   and q-store bases are different registers, `memrefs_conflict_p' returns a
   conflict, and `output_dependence' pins them), so the SOURCE ORDER OF THE
   FOUR STORES IS SETTLED AND IS THE ONE BELOW.  What differs is where the
   two free insns go:

       target  116 addiu $a1,$v0,-0x10   (dy)
               117 lui   $t0, %hi(D_8017610C)
               118 addiu $t0, $t0, %lo(D_8017610C)
               119 lhu   $v0, 0x2($s0)
               120 lhu   $v1, 0x6($s0)       <- BOTH loads up front
               121 addu  $v0, $v0, $s1
               122 addu  $v1, $v1, $a1
               123 sh    $v0, 0x2($s0)
               124 sll   $v0, $s1, 12
               125 sh    $v1, 0x6($s0)
               126 sw    $v0, 0x50($s2)
               127 sll   $v0, $a1, 12
               128 sw    $v0, 0x54($s2)
               130 lw    $v1, 0x50($s2)      <- THE MISSING WORD

       mine    116 lhu   $v1, 0x2($s0)
               117 addiu $v0, $v0, -0x10     (dy, used as the delay filler)
               118 addu  $v1, $v1, $s1
               119 sh    $v1, 0x2($s0)
               120 lhu   $v1, 0x6($s0)       <- second load LATE
               121 lui   $t0                 (the %lo is 8 words away, at 129)
               122 addu  $v1, $v1, $v0
               123 sh    $v1, 0x6($s0)
               124 sll   $v1, $s1, 12
               125 sll   $v0, $v0, 12
               126 sw    $v1, 0x50($s2)

   The one-word shortfall is DERIVATIVE of that order and not a separate
   fault: the target slots `sll dy << 12' BETWEEN the `sw q+0x50' and the
   `+=' that reads it back, which clobbers the register, so the value has to
   come back from memory as `lw $v1, 0x50($s2)'.  Mine emits both `sll's
   before the store, the shifted value is still live in $v1, and the read-back
   costs nothing.  Get the order and the word returns.

   SO FAR INERT ON THIS FAULT, all measured from the 528 / 29 body:
       | the m+0x6 load hoisted into its own local          | 528 | 33 |
         (cse folds it straight back -- bit-identical to not doing it)
       | the m+0x6 update written before the m+0x2 update   | 528 | 31 |
       | `tbl' hoisted as a pointer local in CASE 1 too,
         materialised before the two m-updates              | 528 | 43 |
   That last row RE-CONFIRMS h157's settled fact at the new baseline: case 1's
   two cell reads are NOT a pointer local, and giving them one costs 14 rows.
   It was worth trying because the target's FIRST D_8017610C `lui'/`addiu'
   pair is emitted at words 117/118, ahead of both m-loads, which by the LUID
   rule means that materialisation is EARLIER in the target's RTL than the
   m-updates -- and a `tbl` local is the obvious way to put it there.  It is
   not the way; the pair's early position has some other source, and finding
   it is the live question on fault 4.

   A SIBLING'S UNCOMMITTED LEVER BEARS DIRECTLY ON THIS and the next agent
   should read it first: `sched's TIE-BREAK LADDER HAS FOUR KEYS, AND THE
   FIRST ONE IS A FLAT CONSTANT' (docs/matching-levers.md, from
   func_b29_80172FC0).  `adjust_priority's boost is `max_priority', a flat
   constant printed as `(7f000001)', so two boosted insns tie EXACTLY and no
   dependence-depth change separates them; `potential_hazard' is 0 for every
   non-memory insn on r3000, so two ALU insns never reorder on it.  Block 10's
   ready lists here print `(7f000001)' on almost everything, so fault 4's
   competitors are very likely all boosted and **INSN_LUID is the only handle
   left** -- which is exactly why the two source-order cells above move the
   count and the load hoist does not.

   AND TWO THAT SCORE BETTER AND ARE STRUCTURALLY WRONG, kept here because
   the next agent will find them and should not keep them:
       | the two q-stores moved BEFORE the two m-updates    | 529 | 29 |
       | each jitter's m-update and q-store paired          | 529 | 30 |
   Both restore the word count, and both reverse the m-store/q-store
   dependence above, so their emitted store order contradicts the target's.
   **A better row count on a shape the target's own store order excludes is
   not an improvement.**

   FAULT 5 -- 9 rows, case 2 words 242..258.  The registers are right; the
   `xx' chain and the `yy' chain are emitted in the opposite order from the
   target's, which computes `xx' first.  Swapping the two source statements
   is INERT (528 / 29, the same rows), so this is not an `INSN_LUID'
   tie-break; the two chains are not tying.  The visible asymmetry is that in
   the target the raw sum of XX occupies $s1 and the truncation goes to $s0,
   while in mine the raw sum and the truncation of YY share $s1 -- i.e. the
   target's short-lived raw sum is in the register the OTHER coordinate later
   gets, and mine is tied into its own variable's.  I did not establish
   which pass does that.

   ---------------------------------------------------------------------

   MARKED AS ASSUMPTIONS, AND THE PASSES I HAVE **NOT** ESTABLISHED:

   * that fault 4's order is fixed at SCHED1 rather than at SCHED2.  I read
     `.sched' for block 10 (it exists, priorities 1..8, and the ready lists
     print) but I did NOT resolve the insn numbers of the two `lhu's and so
     never read their priorities or the ready list they compete in.  That is
     the next thing to do and it is one `sched.py --insn N' away.
   * that the `lui'/`%lo' split 8 words apart in mine (words 121 and 129) is
     part of fault 4 rather than a fault of its own.  I did NOT ask
     `sched.py --insn N' for that `lui''s `ref_count', which the brief says
     decides between the hole-filler door and the cse2 lifetime door.
   * fault 5's cause entirely.

   RETRACTED from h157, with its measurements left standing:

   * "every differing row is one consistent TWO-REGISTER TRANSPOSITION plus
     the scheduling that follows from it" and "nothing is structurally
     missing ... outside those two clusters" -- the four rows in cases 4 and 5
     are outside both clusters and are a third mechanism.
   * "`find_reg's preference machinery and not `allocno_compare' is deciding
     here" -- it is local-alloc's prior claim on $s0 in group 1 and plain
     `allocno_compare' in group 2.  The `-da' figures h157 quotes are right.
   * "THIS IS GOOD PERMUTER INPUT: ... the search space is which of two
     pseudos is allocated first" -- the search space was one local variable's
     identity, which no permuter mutation reaches.
   * **EVERY NUMBER IN h157's REJECTION TABLE IS NOW STALE** and must not be
     read as a verdict: it was priced against a 529/56 body with three live
     faults.  Two of its rows have already inverted in sign at the new
     baseline (the two store-order rows above now read 29 and 30 where they
     read 56 and 56).  RE-PRICE THE WHOLE TABLE; do not trust a row of it.

   STILL STANDING, re-confirmed at 528 / 29: the +0x2A angle wrap as a
   three-statement local in cases 3 and 7; `xx'/`yy' as `s32' passed to the
   `func_800BCB04u(u16, u16, s16)' alias; the two +0x96 countdowns as
   pre-decrements; and `tbl' as a pointer local in case 2 with case 1's two
   reads re-materialising the `%hi'/`%lo' pair each time (the target listing
   has three pairs for D_8017610C: 801759B4/801759B8 adjacent,
   801759FC/80175A10 split by five words, and 80175B84/80175B9C in case 2).

   IT OWNS jtbl_b42_80170890, AND THE ARM ORDER IS CONFIRMED BY STANDALONE
   COMPILE, not by the row count.  `tools/cdkgcc -S' on this body emits 17
   `.word's as $L3 $L5 $L14 $L35 $L39 $L42 $L44 $L47 $L51 $L53 $L2 x6 $L54,
   and those labels appear in the emitted text in the order $L3 $L5 $L14 $L35
   $L39 $L42 $L44 $L47 $L51 $L53 $L54 $L2 -- cases 0..9, then case 16, then
   the default.  The target's entries in EMITTED-ADDRESS order are
   8017584C 801758B0 80175AE4 80175DC4 80175E0C 80175E94 80175EE8 80175F28
   80175F70 80175F94 80175FC4(case 16) 80175FF0(default, six entries), the
   same sequence.  17 entries = 17 cases + 0 pad, MINVAL 0, 12 distinct
   targets, cases 10..15 all the range check's own `beqz' target.

   NO PROTOTYPE, ARITY, ALIAS, `const' OR WIDTH WAS CHANGED, and no shared
   struct field was touched.  The only declaration changes are the REMOVAL of
   two of this body's own locals, `s32 dx;' and `u8 *e;'.

   NO TWIN AT ANY RATIO (h157's dngtwin rows stand; all five are the +0x8C
   handler family and this is a +0x9B state machine).

   DECLARATIONS
   extern u8 D_800DE870[];
   s16 func_800BCB04u(u16, u16, s16) __asm__("func_800BCB04");
   s16 func_8009A350(s16, s16, s32, u16 *);
   END DECLARATIONS

   The other symbols this body needs are already declared in
   csrc/ovl_dng_b42.c after batch 36: func_8003FC64, func_8004491C,
   func_8003DE58, func_8003DB94, func_800A45D8, func_800A2B04, func_80047784,
   func_800A56E0, func_800AD594, func_b42_80170B48, func_b42_80174A00,
   func_b42_80175494, func_b42_801714B8, D_80045340, D_8017610C (as
   `UnkDngB09A28 []'), D_801760A4, D_b42_8017609C, D_80083228, D_8008346C and
   rand.

   UNIT GATE (agent h333): csrc/ovl_dng_b42.c has 40 definitions and exactly
   ONE INCLUDE_ASM stub, this function (cfuncs describe_functions /
   describe_stubs, the two sets disjoint).  With this body spliced into a
   working copy there are 41 definitions; ovlverify over all 41 names written
   literally on the command line gives 41 rows, 40 at `0 differing' with
   candidate words == target words, and the ONE non-zero row is this body
   (529 target / 528 candidate; its 414 word-against-word differences are
   ovlverify's positional inflation, and `aligndiff's 29 is the figure).  The
   stub is NOT spliced into the committed unit and csrc/ is unmodified. */
void func_b42_801757E0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    SVECTOR out;
    u16 sp18;
    UnkNode *n;
    UnkVec *m;
    u8 *q;
    u8 *r;
    u8 *r0;
    u8 *tbl;
    s32 xx;
    s32 yy;
    s32 hh;
    s32 dy;
    s32 k;
    s32 i;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            p[0x9B] = 2;
            *(u16 *)(c + 0x14) |= 0x6000;
            break;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(s16 *)(p + 0x96) = 0xE;
        p[0xAC] = 0;
        p[0xAD] = 0;
        p[0x9B] += 1;
        func_800A56E0(0x80A);
        break;
    case 1:
        i = 0;
        do
        {
            n = func_8003FC64(0x212);
            if (n != NULL)
            {
                q = (u8 *)n + 0x20;
                *(s16 *)(q + 0x1E) = 0x28;
                n->unk_10 = (u32)func_b42_80170B48;
                func_8004491C(n, (u32)D_80045340);
                r = (u8 *)n->unk_0C;
                *(u16 *)(r + 0x14) |= 0xC;
                *(s16 *)(r + 0x10) = 0x60;
                *(u16 *)(r + 0x14) |= 0x2;
                r0 = *(u8 **)(p - 0x14);
                m = n->unk_08;
                if (func_8003DE58(*(u8 **)(r0 + 0x8), r0, &out, 1) != NULL)
                {
                    *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)b + 0x2);
                    *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)b + 0x6);
                    *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)b + 0xA);
                    *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) + (u16)out.vx;
                    *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) + (u16)out.vy;
                    *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)m + 0xA) + (u16)out.vz;
                }
                yy = (rand() & 0x1F) - 0x10;
                dy = (rand() & 0x1F) - 0x10;
                *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) + yy;
                *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) + dy;
                *(s32 *)(q + 0x50) = yy << 12;
                *(s32 *)(q + 0x54) = dy << 12;
                *(s32 *)(q + 0x50) +=
                    ((UnkDngB09A28 *)((u8 *)D_8017610C + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))
                        ->unk_00
                    << 16;
                *(s32 *)(q + 0x54) +=
                    ((UnkDngB09A28 *)((u8 *)D_8017610C + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))
                        ->unk_02
                    << 16;
                *(s32 *)(q + 0x58) = -(rand() + 0x50000);
                *(s32 *)(q + 0x64) = 0x6000;
                r = (u8 *)n->unk_0C;
                *(s16 *)(r + 0x1C) = 0x800;
                *(s16 *)(r + 0x1E) = 0x800;
                r[0xE] = 0x80;
                r[0xD] = 0x80;
                r[0xC] = 0x80;
                *(s16 *)(r + 0x12) = 0x7DCF;
                *(u16 *)(r + 0x14) |= 0x100;
                func_8003DB94(r, D_800DE870, 0);
            }
            i++;
        } while (i < 2);
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 0x78;
            p[0x9B] += 1;
        }
        break;
    case 2:
        if ((*(s8 *)(c + 0x4) == 2 && (*(u16 *)(c + 0x14) & 0x1000) != 0) ||
            (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(u16 *)(c + 0x14) |= 0x800;
            *(s16 *)(p + 0x96) = 0x23;
        }
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
            *(u16 *)(c + 0x14) &= 0xF7FF;
        }
        if (*(s16 *)(p + 0x96) == 0xA || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            tbl = (u8 *)D_8017610C;
            p[0xAD] = 0;
            xx = *(s16 *)((u8 *)b + 0x2) +
                 (((UnkDngB09A28 *)(tbl + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->unk_00 << 6);
            yy = *(s16 *)((u8 *)b + 0x6) +
                 (((UnkDngB09A28 *)(tbl + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->unk_02 << 6);
            if ((s16)func_800A45D8(xx, yy, *(s16 *)((u8 *)b + 0xA)) != 0)
            {
                p[0xAD] = 1;
            }
            if (*(s8 *)(p + 0xAD) == 0)
            {
                func_8009A350(c[0x24], c[0x25], (*(u16 *)(d + 0x2A) >> 9) & 7, &sp18);
                if ((sp18 & 0x8400) != 0)
                {
                    p[0xAD] = 1;
                }
            }
            if (*(s8 *)(p + 0xAD) == 0)
            {
                if (func_b42_80174A00(
                        d, c[0x24] + *(u16 *)(tbl + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)),
                        c[0x25] + *(u16 *)(tbl + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C) + 2),
                        *(s16 *)((u8 *)b + 0xA)) != NULL)
                {
                    p[0xAD] = 1;
                }
            }
            if (*(s8 *)(p + 0xAD) == 0)
            {
                hh = func_800BCB04u(xx, yy, *(u16 *)((u8 *)b + 0xA) - 0x20);
                if (hh >= 0x200 || hh > *(s16 *)((u8 *)b + 0xA) + 0x20 ||
                    hh < *(s16 *)((u8 *)b + 0xA) - 0x20)
                {
                    p[0xAD] = 1;
                }
            }
            if (*(s8 *)(p + 0xAD) == 0)
            {
                func_b42_80175494(p, b, c);
            }
        }
        if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            if (*(u8 **)(c + 0x2C) != D_b42_8017609C)
            {
                *(u8 **)(c + 0x2C) = D_b42_8017609C;
                *(u16 *)(c + 0x14) &= 0xF7FF;
                func_80047784(c,
                              (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) &
                                                   7],
                              0);
            }
            *(s16 *)(p + 0x96) = 0;
            if (*(s8 *)(p + 0xAD) == 0)
            {
                p[0x9B] += 1;
            }
            else
            {
                p[0x9B] = 0x10;
            }
        }
        break;
    case 3:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if ((*(u16 *)(p + 0x96) & 3) == 0)
        {
            k = *(s16 *)(d + 0x2A);
            k += 0x200;
            if (k >= 0x1000)
            {
                k -= 0x1000;
            }
            *(s16 *)(d + 0x2A) = k;
        }
        if (*(s16 *)(p + 0x96) == 0x13)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        break;
    case 4:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) >= 0xA || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
            *(u8 **)(c + 0x2C) = D_801760A4;
            func_80047784(c, D_801760A4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7],
                          0);
        }
        break;
    case 5:
        if ((*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            *(u8 **)(c + 0x2C) = D_b42_8017609C;
            func_80047784(
                c, D_b42_8017609C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        break;
    case 6:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) >= 0x14 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        break;
    case 7:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if ((*(u16 *)(p + 0x96) & 3) == 0)
        {
            k = *(s16 *)(d + 0x2A);
            k += 0x200;
            if (k >= 0x1000)
            {
                k -= 0x1000;
            }
            *(s16 *)(d + 0x2A) = k;
        }
        if (*(s16 *)(p + 0x96) == 0x13)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        break;
    case 8:
        if (*(s8 *)(p + 0xAC) == 0x4D)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        break;
    case 9:
        func_800AD594(d, 0x800);
        *(s32 *)(p + 0x8C) = (s32)func_b42_801714B8;
        D_8008346C = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
    case 16:
        *(s16 *)(p + 0x96) = *(u16 *)(p + 0x96) + 1;
        if (*(s16 *)(p + 0x96) >= 0x1E)
        {
            p[0x9B] = 9;
            *(s16 *)(p + 0x96) = 0;
        }
        break;
    }
}
