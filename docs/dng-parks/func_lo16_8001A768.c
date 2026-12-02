/* func_lo16_8001A768 -- ovl_dng_lo16, 280 target words.

   =====================================================================
   STATE 2026-12-01 (agent a768b, second visit): WORD-EXACT, 280/280
   words, 14 ALIGNED ROWS -- from 20.  Re-verified by splicing THIS park
   into a pristine copy of committed csrc/ovl_dng_lo16.c.
   Every one of the 14 rows is a REGISTER-NAME difference.  The
   instruction stream -- opcodes, operand order, stack offsets,
   instruction ORDER, frame size 0x78, the ten-register save list and
   every spill slot -- is now identical to the target throughout, with
   no transposition anywhere.
   =====================================================================

   WHAT THIS VISIT CHANGED (both plain C, both derived, neither swept):

   (1) THE FLAG-ARRAY BASE NEEDS ITS OWN NAME, NOT ITS OWN STATEMENT.
       Was two statements on ONE name:
           g = (s8 *)D_8001F6E8;  g = g + par * 4;
       Now two statements on TWO names:
           gb = (s8 *)D_8001F6E8;  g = gb + par * 4;
       20 rows -> 18, still 280 words.  Closed the old GROUP E outright.
       WHY, from local-alloc.c:1390-1405 and combine_regs at :1791.
       For an insn whose operand 0 is `=', block_alloc calls
       combine_regs(operand 1, operand 0) FIRST and ties the destination
       into operand 1's quantity if it wins.  Here operand 1 is par*4 and
       operand 2 is the symbol base, in BOTH streams, and the target's
       `addu $v1,$v1,$v0' has the destination in operand 1's register
       while the old body's `addu $v0,$v1,$v0' has it in operand 2's.
       The cause is combine_regs' early-out `if (reg_qty[sreg] >= -1)
       return 0;': with ONE name, `g = (s8 *)D_8001F6E8' is a COPY, so
       combine_regs already tied `g' into the base's quantity and gave
       `g' a reg_qty, and at the `addu' the tie to par*4 is refused
       because the destination is no longer virgin.  A FRESH name for the
       sum is virgin, so it ties to par*4, which is the target's
       partition.  The base still gets its own statement -- that part of
       the old diagnosis stands, fold would otherwise reassociate the
       symbol to the last operand.
       This is the same shape as the park's old one-statement test
       (`g = (s8 *)D_8001F6E8 + par * 4;', 280/30): that form is virgin
       too, but it loses the separate base statement and pays 10 rows
       elsewhere.  Two names and two statements is the form that wins.

   (2) THE `lo'/`ln' COMPARISON IS WRITTEN THE OTHER WAY ROUND.
       Was `if ((s8)lo < (s16)ln)', now `if ((s16)ln > (s8)lo)'.
       18 rows -> 14, still 280 words.
       The target emits the `(s16)ln' sign-extension pair FIRST and the
       `(s8)lo' extension after it, at words 110-112; the `<' spelling
       emits them in the other order.  Operands of a comparison expand
       left to right, so the source order IS the emission order here.
       The OLD park called these rows `an aligndiff alignment artifact,
       2 of 20, do not chase it' -- that was WRONG, and it was wrong in
       the direction this brief warns about: `sra $v0,$a0,24' really does
       appear on both the + and the - side, but it appears there because
       the two streams hold it in DIFFERENT POSITIONS.  The two `R' rows
       beside it were a real register difference and the pair of signed
       rows a real transposition.  There is no artifact in this residue
       now; all 14 remaining rows are register names.

   ---------------------------------------------------------------------
   WHAT IS LEFT: 14 ROWS IN TWO GROUPS, AND A PROOF OF WHAT CANNOT MOVE
   THEM.  READ THIS BEFORE MEASURING ANYTHING.
   ---------------------------------------------------------------------

     GROUP B (8 rows, words 86-95) -- a straight $v0/$v1 EXCHANGE in the
     `if (cnt != 0)' block.  The candidate puts the D_8001F6A4 base in
     $v1 and the `p[0] >> 1' chain in $v0; the target the reverse.  Both
     tie the `addu' destination to operand 1 (the chain), so the
     PARTITION already matches -- only the two registers are swapped.
     GROUP D (6 rows, words 174-181) -- the shared extension local `e'
     is $v1 against the target's $t2, and `q3's `mflo' is $t0 against
     $v1.  One fact: `e' takes $v1 first and pushes q3 off it.

     THE STRUCTURAL FACT THAT BOUNDS BOTH GROUPS, and it is the thing to
     carry into the next visit:

       The candidate's instruction stream is now IDENTICAL to the
       target's -- same insns, same order.  local_alloc and global_alloc
       both run AFTER sched1, so every quantity's birth index, death
       index and live length is computed on THAT stream and is therefore
       the SAME in both compiles.  Reference counts are flow's, also on
       a stream that now agrees.  So neither QTY_CMP_PRI nor
       allocno_compare can differ between the two compiles for the same
       quantity.  **The only remaining free variable is WHICH PSEUDOS
       ARE GROUPED INTO WHICH QUANTITY/ALLOCNO** -- the partition -- and
       that is decided by combine_regs, i.e. by the source spelling.
       Change (1) above is exactly such a partition change and it is why
       it paid.  Anything that does not change the partition cannot
       change the assignment, which is why so much of the list below is
       inert rather than merely unlucky.

     GROUP B, THE ARITHMETIC, with the quantity structure read off the
     `.greg' dispositions of the park body (local-alloc results):
         Q_A = {181 `d<<16', 183 `d>>1', 185 the `addu'} -- all in $v0,
               tied: 6 refs, born at word 91, dies at word 95.
         Q_B = {179 the `high', 109 `f' the `lo_sum'} -- both in $v1,
               tied: 4 refs, born at word 86, dies at word 93.
         Q_C = {186 the constant 1} -- $v1, reusing Q_B's register after
               it dies.  The target reuses Q_B's register the same way,
               so Q_C is not a separate question.
     QTY_CMP_PRI (local-alloc.c:1693) is
         floor_log2(n_refs) * n_refs * size / (death - birth) * 10000
     with birth and death in 2*insn_number units, so with span_A = 8 and
     span_B = 14 the park body gives Q_A 15000 and Q_B 5714: Q_A is
     allocated first and takes $v0, which is what the candidate does.
     FOR Q_B TO WIN IT NEEDS floor_log2(r)*r > 21, i.e. r >= 8 REFS,
     against the 4 it has.  That is the whole of group B as a number.

     **AND block_alloc's SUGGESTED-REGISTER FIRST PASS IS NOT THE ANSWER.
     THE PREVIOUS VISIT NAMED IT AS `the gap worth attacking'; IT IS
     CLOSED, NEGATIVELY, FROM SOURCE.**  local-alloc.c:1575-1585 runs a
     first pass over quantities ordered by `qty_sugg_compare', but it
     calls find_free_reg with `just_try_suggested = 1' (:1581), and
     find_free_reg then ORs the COMPLEMENT of qty_phys_sugg into the
     candidate set -- so that pass can only ever place a quantity in a
     register that was SUGGESTED to it.  A suggestion is recorded only by
     combine_regs' hard-register branch (:1865-1890), which needs an insn
     pairing the pseudo with a HARD register.  **Block 13 contains no
     hard register at all** -- no call, no argument setup, no return
     value, and `addiu $v0,$zero,1' is a const_int, not a register.  So
     qty_phys_num_sugg is 0 for both Q_A and Q_B, pass 1 places neither,
     and both fall to the QTY_CMP_PRI pass.  Do not spend another visit
     modelling it.

     GROUP D, THE ARITHMETIC, from `.lreg'/`.greg' of the park body:
         `;; 46 regs to allocate: 110 98 295 267 275 97 108 273 286 93
            107 113 106 112 165 100 205 326 105 141 102 133 103 94 202
            101 104 132 188 96 250 139 231 123 214 95 99 87 116 91 80 89
            92 90 221 83'
       **CHECKED AGAINST THE FORMULA AND IT REPRODUCES THIS ORDER** --
       floor_log2(refs)*refs*10000/live_length over the `.lreg' figures
       gives 72000, 60000, 60000, 54000, 25714, 19090, 17142, 15000,
       15000, 13333 ... 312 for the printed sequence, monotonically
       non-increasing position for position.  So the formula IS modelling
       this body (the brief's warning that it is per-body still stands;
       this is the check).
         reg 110 is `e'   -- 12 refs / 5 insns = 72000, RANK 0 of 46,
                             conflicts hard reg 2, so it takes $v1.
         reg 108 is `q3's mflo -- 6 refs / 7 insns = 17142, rank 6.
       `e's 12 refs are its 4 textual refs weighted by 1+loop_depth at
       depth 2 (flow.c:2128), and 4 textual refs (2 sets, 2 uses) is the
       MINIMUM the shared-`e' device can have.  Its live length of 5 is
       pinned by the stream.  So 72000 cannot come down.
       FOR q3 TO BE ALLOCATED FIRST IT NEEDS floor_log2(r)*r/7 > 7.2,
       i.e. 18 refs against the 6 it has -- six textual references to q3
       where it has two.
       Also measured and worth knowing: `.greg' prints `Spilling reg 10'
       and `Register 108 now in 8', i.e. 108 was given $t2 by
       global_alloc and EVICTED to $t0 when reload took $t2 as a spill
       register.  $t2 is this function's spill register in both compiles
       (every `lw/lhu/lbu $t2,<stack>' in the target is a reload), which
       is why the target having `e' in $t2 is not simply `allocated
       later' -- reload1.c:3644's spill_hard_reg exempts only a pseudo
       whose basic block needed no spill of that class, and block 23 is
       full of reloads.  That tension is unresolved and is the honest
       open end of group D.

   ---------------------------------------------------------------------
   THE FOUR LEVERS THE DISPATCHER SENT THIS VISIT TO TRY, AND WHAT EACH
   ONE DID.  TWO ARE NOW CLOSED BY CONSTRUCTION, NOT BY SWEEPING.
   ---------------------------------------------------------------------

     LEVER 1, `read the residue as WHICH NAMES SHARE A HARD REGISTER IN
     THE TARGET'.  Done properly: every local was grouped by the hard
     register the target keeps it in.
         cnt $s5   i $s2   step $s4   j $s6   par $s3   dir2 $s7
         idx $s0   g+i $s1   D_8006CCD8 base $a3   D_8006CCE8 base $fp
         m 0x40(sp)   (s16)ln 0x44(sp)   lx/ly/ln/lk 0x20/0x28/0x30/0x38
         q0 $a2   q1 $a1   q2 $a0   q3 $v1   t $v0   tx $a2   ty $a0
         e $t2   f base $v0   the constant 1 $v0
     **NO GROUP OF TWO OR MORE NAMED LOCALS SHARES ONE REGISTER except
     the pairs the candidate ALREADY shares** -- tx reuses q0's $a2 and
     ty reuses q2's $a0 in both streams, and the constant 1 reuses the
     f base's register in both.  `e's $t2 holds nothing else of mine in
     the target: every other $t2 in the listing is a reload temp or a
     compiler temp, not a named local.  **So this residue offers NO
     cross-value merge candidate, and that is a derivation, not a
     negative sweep.**  It also explains why the old park's three
     hand-built merges were regressions -- none of them was a pair the
     target shares.

     LEVER 2, `MEM_IN_STRUCT_P false memory dependences'.  DOES NOT APPLY
     HERE, from the RTL rather than from measurement.  The loads in
     group D are `(set (reg) (zero_extend:SI (reg/v:HI lx)))' -- pseudo
     to pseudo, with NO memory operand at all when sched1 runs.  The
     `lhu 0x20($sp)' is manufactured by RELOAD, long after sched1, from
     lx's stack home.  There is no store-to-load dependence to discard
     and nothing for the flag to be set on.

     LEVER 3, `do { } while (0) at DEPTH 2, and check it is at the right
     BLOCK'.  Measured at three blocks the old park had not tried, and
     every one costs a word:
         around `f = D_8001F6A4;'      depth 1  281/22
                                       depth 2  281/20
                                       depth 3  281/20
                                       depth 4  281/20
         around `f[d >> 1] = 1;'       depth 2  281/17
         around `q3 = D_8006CCE8[dir2] * j;'
                                       depth 1  281/21   depth 2  281/21
                                       depth 3  281/41   depth 4  281/45
                                       depth 5  281/45   depth 6  280/59
     Depth 2 at the `f' assignment is the one the group-B arithmetic
     asks for -- 3 of Q_B's 4 refs are inside that statement, so depth 2
     prices Q_B at 3*3+1 = 10 refs and 21428 against Q_A's 15000 -- and
     it did NOT flip the group.  So either the weighting does not reach
     local-alloc's qty_n_refs here or the extra word perturbs it; either
     way the lever is priced and negative on this body.

     LEVER 4, `update_equiv_regs on a once-set PARAMETER'.  ALREADY
     SPENT: `s16 k' IS that lever and it is already in this park (see
     the PROTOTYPE note below).  The other six parameters were swept for
     width by the previous visit and by refsweep for a second set this
     visit; both empty.

   ---------------------------------------------------------------------
   MEASURED THIS VISIT, ALL ON THE 14-ROW WORD-EXACT BODY UNLESS SAID
   OTHERWISE.  Everything here is 280 words unless a word count is given.
   ---------------------------------------------------------------------

     refsweep, COMPLETE RUN on the 14-row body: 35 names, 3479 insertion
       points, base confirmed at 14 rows / 280 words, **no cancelled pair
       helps**, final 14 rows.  Re-run because this visit moved the
       allocation, exactly as the brief requires; still empty.
     A CANCELLED PAIR IN THE `for'-INCREMENT IS FREE AND INERT, and that
       is a two-sided result worth recording.  `for (; step > 0; step--,
       par ^= 1, e++, e--)' is 280 words / 14 rows, and so is the same
       with `q3' and with a doubled pair.  **Free** -- the brief's +2-word
       basic-block-inhabitant cost does not appear, because the increment
       block already exists in the target.  **And inert** -- the pair is
       DEAD there (both names are re-assigned at the top of the next
       iteration), so it is gone before anything counts references.  A
       cancelled pair in a loop increment can therefore never buy refs
       for a name the loop body re-assigns.
     A CANCELLED PAIR ON `q3' WHERE IT IS LIVE is also inert: `q3++;
       q3--;' at all five statement positions between `q3 = ...' and
       `ty = e + q2 + q3;' measures 280/14 at every one.
     A CANCELLED PAIR ON `f' WHERE IT IS LIVE still costs a word, on the
       new body as on the old: 281/21 both above and below `d = p[0];'.
       (Re-measured because the allocation moved; the old park's 281/27
       is confirmed in kind.)
     INSTRUCTION-FREE ASM REGISTER TIES ON `f' -- the one device that can
       add references to Q_B without adding an instruction, which is what
       the group-B arithmetic asks for.  `__asm__("" : "=r"(f2) : "0"(f))'
       chained 1, 2, 3 and 4 deep, using the last name in the store:
       **282 words / 22 rows at EVERY depth.**  Two words, and the depth
       does not matter, so the ties are not tying: block_alloc's
       combine_regs loop is gated on `insn_code_number >= 0'
       (local-alloc.c:1320) and an `asm' has no insn code, so the
       matching-constraint path that would tie f2 into f's quantity never
       runs.  The +2 words are the brief's basic-block-inhabitant cost --
       the `#APP'/`#NO_APP' in the `if (cnt != 0)' arm stops jump.c
       folding that block.  **So there is no device, asm or C, that adds
       a reference to the `high'/`lo_sum' quantity on this body.**
     SPLITTING `d' so block 13 has its own `s16 d2' -- INERT, 280/14,
       with and without the other two changes.  Worth recording because
       it looks like it must matter: `d' is a GLOBAL allocno (reg 93, 4
       refs / 6 insns, dies in 2 places, `;; 93 preferences: 2' and a
       hard conflict on 3, so it CANNOT be $v1), and the target's block-13
       load lands in $v1, which reads as proof the target's load is not
       `d'.  It is not: splitting it just merges the load into Q_A, which
       goes from 6 refs/span 8 to 8 refs/span 12 and still beats Q_B
       (20000 against 5714), so the assignment does not move at all.
     `d = p[0];' ABOVE `f = D_8001F6A4;' -- INERT, 280/14.  The old park
       records the opposite order as load-bearing and worth both
       load-shadow words; on the current body the order no longer matters
       at all.  A stale negative in the other direction: do not restore
       the claim.
     THE INDEX IN ITS OWN LOCAL, `di = d >> 1; f[di] = 1;' -- 280/14.
     THE ADDRESS IN ITS OWN LOCAL, `fa = f + (d >> 1); *fa = 1;' --
       280/14.
     `f' AS `s8 *' WITH THE CAST ON THE ASSIGNMENT -- 280/14.
     THE CONSTANT IN ITS OWN LOCAL, `cst = 1; f[d >> 1] = cst;' --
       280/16, a two-row regression.
     All five of the above are PARTITION-NEUTRAL in block 13, which the
     structural fact above predicts, and all five measure inert.  That
     agreement is the reason to trust the model.

   ---------------------------------------------------------------------
   WHAT TO TRY NEXT, IN ORDER, AND WHAT NOT TO
   ---------------------------------------------------------------------

     1. GROUP B NEEDS Q_B AT 8 REFS OR Q_A BELOW 5714.  Both are
        partition questions.  The one partition not yet enumerated is
        making Q_A SMALLER without losing the target's `addu'-ties-to-
        operand-1 shape: any spelling in which `d<<16' or `d>>1' is NOT
        a block-13-local pseudo (so it cannot join Q_A) while the `addu'
        destination still is.  A cross-value merge of the `d>>1' value
        into a name that is live in another block does that -- `idx' and
        `c' are both provably DEAD at block 13, so `idx = d >> 1;
        f[idx] = 1;' is legal C here -- but it also moves the `addu' tie
        onto the base, which is the wrong shape, so it needs a spelling
        that does one and not the other.  That is the open question.
     2. GROUP D NEEDS q3 AT 18 REFS, or `e' off $v1 by a CONFLICT rather
        than by priority.  The second is the unexplored one: find_reg
        (global.c) excludes `regs_someone_prefers[allocno]' in its pass
        0, and that set is the union of the hard_reg_full_preferences of
        LOWER-priority CONFLICTING allocnos.  `e' is rank 0, so if any
        allocno that conflicts with it preferred $v1, `e' would skip $v1
        in pass 0 and q3 could have it.  Only four allocnos in this body
        carry a printed preference (93 prefers 2, 95 prefers 5, 96
        prefers 6, 205 prefers 3) and none of them conflicts with 110.
        What creates such a preference is `set_preference' on a copy, so
        the question is whether any legal spelling copy-connects q3, or
        anything conflicting with `e', to a pseudo that prefers $v1.
     3. DO NOT re-measure: the five sweeps (all empty, refsweep twice),
        declaration order (inert, and the structural fact says why), the
        six parameter widths, the `do { } while (0)' family at any depth
        in block 13 or at the `q3' statement, cancelled pairs anywhere,
        the asm ties, or any of the five partition-neutral block-13
        spellings above.
     4. DO NOT take `devsweep's `best.c'.  Its only find on this park
        reads an UNINITIALISED `e' and the old park's split table is the
        proof; that table is still valid and is kept below.

   ---------------------------------------------------------------------
   KEPT FROM THE PREVIOUS VISITS -- STRUCTURE THAT IS LOAD-BEARING AND
   MUST NOT BE SIMPLIFIED
   ---------------------------------------------------------------------

   *** PROTOTYPE CHANGE, AND IT IS WORTH 6 ROWS: PARAMETER 6 IS `s16 k',
   NOT `s32 k'.  `assign_parms' attaches REG_EQUIV only when
   nominal_mode == passed_mode, true for `s32 k' and false for a promoted
   `s16 k', and update_equiv_regs (local-alloc.c:1101) then DOUBLES the
   live length of a single-set pseudo carrying that note -- so `s32 k'
   prices `k' at double its real length and swaps $t0/$t1 across six
   rows.  `grep -rn func_lo16_8001A768 csrc/' returns exactly ONE line,
   its own INCLUDE_ASM stub in csrc/ovl_dng_lo16.c, so no C call site
   exists and no landed function's codegen moves with it.  RE-CHECK that
   before committing, since a sibling landing could add one. ***

   * THE FOUR PRODUCT LOCALS q0..q3 are what keep move_movables from
     hoisting the `lx'/`ly' zero-extensions out of the loops (4 spill
     words).  `m->lifetime' is a LUID span, so naming the products
     collapses the span of the `lx' extension from 9 to 1, and nothing
     else can: for insn 332 to fail at the inner level the budget would
     need insn_count <= 116 AND > 234.  The association `(lx + q0) + q1'
     is also what gives the target's two-`addu' shape with `lx' first.
   * THE `f' LOCAL FOR THE D_8001F6A4 BASE, placed ABOVE `d = p[0];' in
     the source, was worth the two load-shadow words at words 87/90.
     (This visit finds the ORDER no longer matters -- see the inert entry
     above -- but the separate STATEMENT still does, for the same reason
     the `gb' statement does: fold reassociates a symbol to the last
     operand and only a separate statement stops it.)
   * THE SHARED `e' WITH THE `tx' ADD BELOW `e = ly' is three
     ingredients and none is removable: the multi-set destination kills
     the `birthing_insn_p' boost (sched.c:2513, :2551), the shared name
     supplies the REG_DEP_OUTPUT/REG_DEP_ANTI pair that floors the `ly'
     load after the `lx + q0' add, and the source order wins the
     resulting LUID tie.  Any two of the three are not word-exact: the
     boost alone over-corrects to 279 words.
   * `tx'/`ty' ARE THEIR OWN VARIABLES, not `nx'/`ny'.  Sharing makes the
     pseudo span two basic blocks, so reg_basic_block < 0, so reg_qty is
     -1 (local-alloc.c:469-473) and it goes to global alloc and comes
     back with $t0/$a3 where the target has $a2/$a0.  41 rows -> 26.
   * `step = 2' IS HOISTED OUT OF THE `for' HEAD so reorg can steal it
     for the `bnez' delay slot entering the i-loop body.  One word.
   * THE FIRST `if' CHAIN, the `idx'/`map' handling, the recursion and
     the epilogue are word-clean and opcode-clean against the target in
     every region.  Do not simplify them.

   ---------------------------------------------------------------------
   THE MEASURED LADDER
   ---------------------------------------------------------------------

       inherited park body                            287 words / 125 rows
     + `step = 2' hoisted out of the for-init         286 /  123
     + q0..q3 product locals                          283 /   45
     + `f = D_8001F6A4;' before `d = p[0];'           281 /   45
     + shared `e' and the `tx' add below `e = ly'     280 /   41  WORD-EXACT
     + `tx'/`ty' split from `nx'/`ny'                 280 /   26
     + the `g' flag-address statement split           280 /   26
     + parameter 6 declared `s16 k'                   280 /   20
     + `gb' as a separate NAME for the flag base      280 /   18
     + `(s16)ln > (s8)lo' instead of `(s8)lo < ...'   280 /   14   <- park

   ---------------------------------------------------------------------
   MEASURED AND REJECTED BY EARLIER VISITS.  Still believed, but every
   one of these was measured on a body with a DIFFERENT allocation, so
   re-measure before reasoning from any of them.  The three that were
   re-measured this visit are marked.
   ---------------------------------------------------------------------

     DECLARATION ORDER -- six permutations of the new locals, all
       measuring identically.  `alter_reg' assigns stack slots in regno
       order and every slot this body needs already matches the target,
       so there is nothing left to reorder.  Do not sweep it again.
     widthsweep, stmtsweep, partsweep -- empty at 26 and 20 rows.
     refsweep -- empty at 20 rows and again at 14 rows (this visit).
       Its find on the 26-row body (`lk++/--') does NOT transfer: on the
       20-row body it measures 30.
     CROSS-VALUE MERGES, three by hand: one pointer local for both
       D_8001F6A4 and D_8001F6E8 -> 281/33; `t' merged into `nx' ->
       280/45; `ty' merged into `ny' -> 281/63.  All regressions -- and
       LEVER 1 above now explains why: none of the three is a pair the
       target shares.
     PARAMETER WIDTHS other than `k' -- `u16 k' 278/29; `u16 n, u16 k'
       278/35; all four of x,y,n,k as `u16' 276/106; `s16 n' with
       `s16 k' 281/76; `s16 x' 282/22; `s16 y' 282/24; `s16 arg4'
       284/86; x,y,n all `s16' 284/82.  `s16 k' alone is the only width
       that stays word-exact.
     `g' PLACEMENT -- after `ty = ...' (outside the guard) 280/44; as
       the first statement of the loop body 281/65; the one-statement
       form inside the guard 280/30.  Hoisted above the guard is an
       18-row regression because the address is then computed every
       iteration.  2-D cast for the flag array 280/26, inert, fold
       reassociates it identically.
     MERGING `lo' INTO AN INNER-LOOP LOCAL, the attempt to buy `e' a
       legitimate reference in an earlier basic block: `e' 280/22, `t'
       280/23, `tx' 280/22.  All regressions.
     AN INSTRUCTION-FREE PURE INPUT ON `e' (`__asm__("" ::"r"(e));'),
       a DEFINED read: immediately after `ty = e + q2 + q3;' is 280/20,
       inert; after the inner `if' and before `cnt++' is 282/64; after
       `cnt++' is 282/64.  The two later placements pay the +2-word
       basic-block-inhabitant cost.
     `f' SPELLINGS, all inert: a copy through a second pointer local
       (`f2 = D_8001F6A4; f = f2;') and `*(f + (d >> 1)) = 1;'.
     devsweep's ONLY find is UNDEFINED BEHAVIOUR -- REJECTED, and the
       split table is the proof, so do not re-open it.  Its round 0 was
       `if (e)' as a duplicated arm around `D_8001F6A0 = ln;' for 20 ->
       18 rows, and it even re-verified against the real unit.  **`e' is
       assigned ONLY inside the inner `for', and that statement sits in
       the `if (cnt != 0)' block which runs BEFORE any loop iteration,
       so the condition reads an uninitialised local.**  The identical
       duplicated arm on every condition variable that IS definitely
       assigned there:
           if (cnt) 20   if (lx) 20   if (ly) 20   if (ln) 20
           if (lk) 20    if (f)  24   if (ny) 25   if (d)  25
           if (nx) 26                 if (e)  18  <-- UB
       Five inert, four regressions, and the only improvement is the
       uninitialised read.  Do not take devsweep's `best.c'.
     THE BLOCK-13 .lreg NUMBERS, kept so they need not be re-derived:
           reg 179  `high' of D_8001F6A4   2 refs / 4 insns
           reg 109  `f', the `lo_sum'      2 refs / 8 insns
           reg 181  `d << 16'              2 refs / 2 insns
           reg 183  `d >> 1'               2 refs / 2 insns
           reg 185  the `addu' address     2 refs / 3 insns
           reg 186  the constant 1         2 refs / 4 insns, 1 byte
           reg 93   `d' itself   4 refs / 6 insns, DIES IN 2 PLACES
     THE METHOD THAT PARTITIONS A WORD GAP, kept because it is what took
       this body from 287 words to 280: count each mnemonic DECODED FROM
       THE INSTRUCTION WORD, per jal-bracketed region, and subtract.  An
       implementation is at `.agentwork/a768/hist.py'.  aligndiff pairs a
       candidate `nop' against a target `addiu' as an `X' row, so a `nop'
       never appears in the candidate-only list even when it is the whole
       gap -- which is how three earlier claims about this function came
       to be wrong.

   PROVENANCE.  The body's skeleton was written by a sub-agent killed
   mid-run by an API limit and recovered by agent h181 in batch 35 on
   2026-11-25; its structure is corroborated rather than inherited.
   287/125 -> 280/20 by agent a768 on 2026-12-01; 280/20 -> 280/14 by
   agent a768b the same day.

   DECLARATIONS
   extern s32 D_8001F664;
   extern s8 D_8001F66C[];
   s32 func_lo16_8001ABC8(s16, s16);
   END DECLARATIONS */
s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4, s32 n, s16 k)
{
    u8 lo;
    u16 lx;
    u16 ly;
    u16 ln;
    u16 lk;
    s16 d;
    s32 cnt;
    s32 nx;
    s32 ny;
    s32 idx;
    s32 c;
    s32 m;
    s32 i;
    s32 j;
    s32 par;
    s32 step;
    s32 dir2;
    s32 q0;
    s32 q1;
    s32 q2;
    s32 q3;
    u8 *f;
    s32 e;
    s32 t;
    s32 tx;
    s32 ty;
    s8 *g;
    s8 *gb;

    lx = x;
    ly = y;
    ln = n;
    lk = k;
    cnt = 0;
    d = p[0];
    nx = x + (u16)D_8006CCD8[d] * n;
    ny = y + (u16)D_8006CCE8[d] * n;
    if ((s16)nx >= 0 && (s16)nx < *(s32 *)D_8001F660 && (s16)ny >= 0 &&
        (s16)ny < D_8001F664 && ((s8 *)D_8001F6A4)[d >> 1] == 0)
    {
        idx = (s16)(nx + (s16)ny * *(s32 *)D_8001F660);
        c = map[idx];
        if (c > 0)
        {
            if (func_lo16_8001ABC8(idx, (s16)lk) == 0)
            {
                return idx;
            }
            cnt++;
        }
        else if (c < 0)
        {
            cnt++;
        }
    }
    else
    {
        cnt++;
    }
    if (cnt != 0)
    {
        f = D_8001F6A4;
        d = p[0];
        f[d >> 1] = 1;
        if ((s16)ln < *(s8 *)&D_8001F6A0)
        {
            D_8001F6A0 = ln;
        }
    }
    lo = D_8001F6A0;
    if ((s16)ln > (s8)lo)
    {
        m = (s8)lo;
    }
    else
    {
        m = (s16)ln;
    }
    for (i = 1; i < (s16)ln; i++)
    {
        if (i >= m)
        {
            cnt++;
        }
        else
        {
            step = 2;
            j = (s16)ln - i;
            par = func_800A6D30() & 1;
            for (; step > 0; step--, par ^= 1)
            {
                dir2 = (p[0] + D_8001F66C[par]) & 6;
                q0 = D_8006CCD8[p[0]] * i;
                q1 = D_8006CCD8[dir2] * j;
                q2 = D_8006CCE8[p[0]] * i;
                q3 = D_8006CCE8[dir2] * j;
                e = lx;
                t = e + q0;
                e = ly;
                tx = t + q1;
                ty = e + q2 + q3;
                if ((s16)tx >= 0 && (s16)tx < *(s32 *)D_8001F660 &&
                    (s16)ty >= 0 && (s16)ty < D_8001F664)
                {
                    gb = (s8 *)D_8001F6E8;
                    g = gb + par * 4;
                    if (g[i] == 0)
                    {
                        idx = (s16)(tx + (s16)ty * *(s32 *)D_8001F660);
                        c = map[idx];
                        if (c == 0)
                        {
                            continue;
                        }
                        if (c > 0 && func_lo16_8001ABC8(idx, (s16)lk) == 0)
                        {
                            goto found;
                        }
                        g[i] = 1;
                    }
                }
                cnt++;
            }
        }
    }
    if (cnt >= 3)
    {
        return -1;
    }
    goto recurse;
found:
    p[0] = dir2;
    return idx;
recurse:
    return (s16)func_lo16_8001A768(p, (s16)lx, (s16)ly, map, arg4,
                                   (s16)(ln + 1), (s16)lk);
}
