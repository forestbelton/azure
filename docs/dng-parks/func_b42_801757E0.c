/* PARKED at 529 words against a 529-word target, 25 ALIGNED DIFFERENCES, all
   25 INDEPENDENT and 0 branch displacement.  `aligndiff --breakdown': 11
   register-only, 2 immediate/displacement, 2 opcode, 10 position.  agent-h337
   (after agent-h333, after agent-h157), 2026-11-27.  WAS 528 / 29 on arrival
   (529 / 56 for h157).  1 member (dngfam.py).

   WHAT CHANGED THIS ROUND, AND IT IS A DEVICE: the first q-store is now
   `*(volatile s32 *)(q + 0x50) = yy << 12;'.

       | h333's body, plain store                             | 528 | 29 |
       | first q-store `volatile'                             | 529 | 25 |
       | BOTH q-stores `volatile'                             | 529 | 25 |  bit-identical

   `volatile' on the store is the corpus's only spelling that stops cse
   forwarding a stored value to a same-base reload, so the target's
   `lw $v1, 0x50($s2)' read-back comes back and the word count is right.  The
   three branch-displacement rows were derivative of the length fault and are
   gone with it; the INDEPENDENT count moved 26 -> 25, so the volatile buys ONE
   real row and the word.  SAY WHAT IT IS: it does NOT fix the store/load order
   that fault 4 is about -- it supplies the word that order would have supplied.
   Drop it the moment the order is fixed and re-measure.

   AND IT WEAKENS h333's DIAGNOSIS, which is retracted as stated: h333 wrote
   "the one-word shortfall is DERIVATIVE of that order and not a separate
   fault".  The word is obtainable WITHOUT the order, so the two are separable.
   The order is still wrong, and the rest of h333's reading of fault 4 stands.

   ---------------------------------------------------------------------
   THE THREE QUESTIONS h333 MARKED NOT ESTABLISHED ARE NOW ANSWERED FROM THE
   DUMPS.  Read these before measuring anything.
   ---------------------------------------------------------------------

   (1) THE TWO NARROW LOADS NEVER MEET IN A READY LIST, so no tie-break ever
   compares them.  In case 1's block 10 at sched1 they are insn 224
   (`lhu m+0x2') and insn 233 (`lhu m+0x6'), BOTH priority 1, ref_count 7 each.
   224 is picked at T-58; 233 is not in the ready list at T-54 or T-52 and
   first appears at T-53, because it becomes ready only after its consumer
   (insn 237, the `addu') is scheduled at T-51.  Its position is DEPENDENCE
   READINESS, not a tie-break, and that is why h333's load hoist was inert.

   (2) FAULT 4's EMITTED ORDER IS FIXED AT **SCHED2**, NOT SCHED1, and this
   retracts the inherited lever's application here.  Three independent facts
   from `sched.py' on block 10:

     * at sched2 NOTHING in the block prints `(7f000001)'.  `adjust_priority's
       `birthing_insn_p' boost runs in sched1 only, so the "first tie-break key
       is a FLAT CONSTANT, therefore INSN_LUID is the only handle left" lever
       (docs/matching-levers.md, from func_b29_80172FC0) is a SCHED1 statement
       and does not reach fault 4 at all;
     * at sched2 the cluster's priorities are DISTINCT and do most of the
       ordering: 224:1, 219:1, 221:1, 228:2, 230:2, 233:2, 237:3, 239:3, 241:3,
       243:3, 245:3, 247:3;
     * `potential_hazard' FIRES TWICE in that block -- "insn 224 has a greater
       potential hazard" at T-56 and "insn 243 has a greater potential hazard"
       at T-46 -- so it is live here, not the 0 the lever assumes.

   The decisive evidence that sched2 and not sched1 produces the emitted order:
   at sched1 the two `sll's are INTERLEAVED with the q-stores (pick order
   241, 243, 245, 247 at T-49..T-46) and in the OUTPUT they are ADJACENT
   (words 125/126 here).  Only sched2 can have done that.

   WHERE THE SCHED1 LUID TIE REALLY IS, since it is worth keeping: block 10's
   one genuine tie is at T-50, `239 (2)' against `230 (2)' -- the two `sh'
   stores, both unboosted because a store sets no pseudo.  239 (higher LUID) is
   `ready[0]', is picked first and is therefore emitted LAST, which is the
   target's order too.  So the LUID lever bears on the two STORES and not on
   the loads or the shifts.

   (3) THE `lui'/`%lo' SPLIT 8 WORDS APART IS NOT PART OF FAULT 4 AND NO
   SOURCE SPELLING OF CASE 1's TABLE READS TOUCHES IT.  The pair is insns 1343
   and 1344, which loop.c hoisted into the LOOP PREHEADER -- basic block 6,
   `from 78 to 1344', immediately before `NOTE_INSN_LOOP_BEG' note 83 -- out of
   case 1's `do { } while (i < 2)'.  `sched.py --sched1 --insn' gives

       insn[1343] (the `high', i.e. the `lui')    priority 1, ref_count 1
       insn[1344] (the `lo_sum', i.e. the `addiu') priority 1, ref_count 0

   so by the brief's own discriminator this is the HOLE-FILLER door, not the
   cse2 lifetime door: ref_count 0 means nothing in the block uses it and no
   lifetime or luid spelling moves it.  reload then REMATERIALISES the pair
   from its `REG_EQUAL (symbol_ref)' note, and the rematerialised insns show up
   in block 10's SCHED2 ready lists as 1346/1347 at priority 1 and 1348/1349 at
   priority 4.  1346 enters the list at T-51 and 1347 sits in it from T-50 all
   the way down to T-43, losing every comparison to the cluster's priority-3
   insns until a hole appears -- which is exactly the 8-word split.  Its
   position is a CONSEQUENCE of the cluster's priorities, which is also why
   h333's `tbl'-pointer-local cell cost 14 rows.

   ---------------------------------------------------------------------
   A REGISTER FAULT THAT h333's BODY HID, and it is the live hypothesis
   ---------------------------------------------------------------------

   h333 wrote "WHAT IS LEFT: 26 INDEPENDENT ROWS, TWO SCHEDULING FAULTS, NO
   REGISTER FAULT ANYWHERE".  At 529 words the residue has 11 register-only
   rows, and word 116 is one of them: `dy' is in `$v0' here where the target
   has it in `$a1'.

   THE HYPOTHESIS, AND IT IS MARKED AS ONE: the target holding `dy' in `$a1'
   leaves BOTH `$v0' and `$v1' free for the two narrow loads, so both can be
   hoisted to the front (target words 119/120); with `dy' in `$v0' only `$v1'
   is left, so the two load/add/store chains have to SERIALISE, which is fault
   4's whole shape.  If that is right, fault 4 is a LOCAL-ALLOC question -- `dy'
   is referenced only in block 10, crosses no call, so `block_alloc' hands it a
   register by `find_free_reg's `reg_alloc_order' scan and `$v0' is first --
   and NOT a scheduling question at all.  NOT ESTABLISHED: I did not read
   `.lreg's quantity order for block 10 to confirm which quantity takes `$v0'
   first, and `local-alloc.c:1593-1618' hand-rolls that comparison for a small
   block so only three of six orders are reachable.  That is the next thing to
   do and it is one `-da' compile.

   FAULT 5 -- 9 rows, case 2 words 243..258 -- IS UNCHANGED AND ITS ALLOCATION
   SIDE IS NOW RULED OUT.  h333 recorded that swapping the two source
   statements is inert.  Re-priced from the 529 / 25 body, the swap is inert
   AND SO IS THE DECLARATION PERMUTATION, both BIT-IDENTICAL in residue rather
   than merely equal in count -- which is the brief's own test that allocation
   PRIORITY is out and the cause is in the arithmetic or the statement order.
   Correct h333 on one detail: rows 252, 254, 256 and 258 ARE register rows
   ($s0/$s1 and $a0/$a1 exchanged), so "the registers are right" is wrong; they
   are the consequence of whichever chain is computed first.

   MEASURED THIS ROUND, ALL FROM THE 529 / 25 BODY, ALL BIT-IDENTICAL IN
   RESIDUE (checked by diffing the row lists, not by comparing counts):

       | both q-stores `volatile' instead of the first only  | 529 | 25 |
       | one shared local with TWO SETS for both m-update
         sums, to kill `birthing_insn_p's boost on the two
         `addu's                                             | 529 | 25 |
       | `yy' declared before `xx'                           | 529 | 25 |
       | case 2's `xx' and `yy' statements swapped           | 529 | 25 |

   and from the 528 / 29 body:

       | BOTH m-loads hoisted into their own locals          | 528 | 29 |  bit-identical

   The shared-local cell is worth a note because it had a named mechanism and
   failed: sharing one local across two consecutive read-modify-write
   statements does NOT give the pseudo two sets.  `sched's block-10 trace still
   prints `(7f000001)' on the second `addu' afterwards, because each assignment
   dies at its own store and the two stay separate single-set pseudos.  If you
   want `reg_n_sets == 2' you need a value that is genuinely written twice and
   read after both.

   STILL STANDING from h333, re-confirmed at 529 / 25: the four stores are
   dependence-chained and their source order is the one below; the +0x2A angle
   wrap as a three-statement local in cases 3 and 7; `xx'/`yy' as `s32' passed
   to the `func_800BCB04u(u16, u16, s16)' alias; the two +0x96 countdowns as
   pre-decrements; `tbl' as a pointer local in case 2 with case 1's two reads
   re-materialising the pair each time; and h333's two closed faults (case 1's
   first jitter spelled `yy', and `u8 *e' dropped in cases 4 and 5).

   RETRACTED THIS ROUND, with the measurements left standing:

   * h333's "the one-word shortfall is DERIVATIVE of that order and not a
     separate fault" -- separable, see above.
   * h333's "no register fault anywhere" -- 11 register-only rows at 529.
   * h333's "Block 10's ready lists here print `(7f000001)' on nearly
     everything, so instruction order is very likely the only handle left" --
     true of SCHED1 and false of SCHED2, which is the pass that fixes this
     order.  The sched1 reading itself is correct.
   * h333's "I did NOT resolve the insn numbers of the two `lhu's" and "I did
     NOT ask `sched.py --insn N' for that high's `ref_count'" -- both done, see
     (1) and (3).
   * AND h157's WHOLE REJECTION TABLE REMAINS RETRACTED AS A TABLE.  It was
     priced against a 529 / 56 body with three live faults.

   IT OWNS jtbl_b42_80170890 AND THE ARM ORDER IS RE-SETTLED BY STANDALONE
   COMPILE, this round, after the edit.  `tools/cdkgcc -S' emits 17 `.word's as
   $L3 $L5 $L14 $L35 $L39 $L42 $L44 $L47 $L51 $L53 $L2 x6 $L54, and those
   labels appear in the emitted text at lines 79, 120, 303, 599, 623, 667, 698,
   712, 736, 754, 772 and 789 -- i.e. in the order $L3 $L5 $L14 $L35 $L39 $L42
   $L44 $L47 $L51 $L53 $L54 $L2, cases 0..9, then case 16, then the default.
   That is h333's recorded sequence unchanged, and it matches the target's
   entries in EMITTED-ADDRESS order: 8017584C 801758B0 80175AE4 80175DC4
   80175E0C 80175E94 80175EE8 80175F28 80175F70 80175F94 80175FC4 (case 16)
   80175FF0 (default, six entries).  17 entries = 17 cases + 0 pad, MINVAL 0,
   12 distinct targets, cases 10..15 all the range check's own `beqz' target.

   NO PROTOTYPE, ARITY, ALIAS, `const' OR WIDTH WAS CHANGED, and no shared
   struct field was touched.  The only source change this round is the
   `volatile' qualifier on one of this body's own stores.

   NO TWIN AT ANY RATIO (h157's dngtwin rows stand).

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

   UNIT GATE (agent h337): cfuncs reports 41 definitions and 0 INCLUDE_ASM
   stubs in the working copy with this body spliced in, func_b42_801757E0
   asserted present in the definition list by name; ovlverify over all 41 names
   written literally on the command line gives 41 rows, 40 at `0 differing'
   with candidate words == target words (checked per row), and the ONE non-zero
   row is this body at 529 target / 529 candidate, 21 word-against-word
   differences where `aligndiff's figure is 25 -- aligndiff resynchronises an
   insert/delete pair into two rows, so 25 is the number to rank with.
   `aligndiff' was re-run immediately after `ovlverify' to rule out a stale
   build.  The stub is NOT spliced into the committed unit and csrc/ is
   unmodified. */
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
                *(volatile s32 *)(q + 0x50) = yy << 12;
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
