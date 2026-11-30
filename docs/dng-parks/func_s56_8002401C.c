/* func_s56_8002401C -- ovl_dng_s56, 219 words.  THE UNIT'S JUMP-TABLE OWNER.

   ==== THE agent-a307 RESULT, 2026-11-30.  **BODY REPLACED: 219 WORDS /
   4 ALIGNED, 3 HONEST ROWS, down from 5, AND THE D_800814A8 `%hi' / `z'
   EXCHANGE THIS PARK HAS BEEN ABOUT SINCE h326 IS CLOSED.**  Rows 32, 33, 38
   and 40 are now the target's own registers.  The change is ONE LINE: the
   p[0x8] value goes through its own single-set local `u8 b8', so the `lbu'
   is GENERATED BEFORE the 0xA8 store's `lw %lo(D_800814A8)' instead of after
   it.  Nothing else in the body moves.  **AND `local-alloc''s decision for
   this block is now an EXACT, VALIDATED MODEL** (section B): it predicts all
   14 of block 3's hard registers on three different bodies, so what is left
   is one inequality with three numeric ways to satisfy it, none of them
   reachable from any spelling measured here.

   (A) THE RESIDUE, 219/219 words.  `aligndiff' says 4; the honest count --
   comparing block 3 instruction by instruction INCLUDING the `%hi'/`%lo'
   SYMBOL, which aligndiff masks -- is **3**, and `ovlverify' agrees at 3:

       blk44  lbu $a0,8($s1)                 vs  lw  $a0, %lo(D_800814A8)($a1)
       blk45  lw  $v0,%lo(D_800814A8)($a1)   vs  lbu $v0, 0x8($s1)
       blk47  sb  $a0,168($v0)               vs  sb  $v0, 0xA8($a0)

   -- the 0xA8 store's two independent inputs are TRANSPOSED and their two
   registers go with the transposition.  Rows 24..43 and 46 are byte-exact
   including every symbol.

   (B) **THE EXACT MODEL OF `block_alloc' FOR THIS BLOCK.  USE THIS, NOT THE
   ARITHMETIC IN THE SECTIONS BELOW -- h326's AND h336's INPUTS ARE BOTH
   WRONG IN AT LEAST TWO PLACES EACH.**  Validated against `.lreg''s
   `;; Register N in H' lines on THREE bodies (h326's, the P3 cell, and the
   landed one): **14 of 14 hard registers predicted on each.**

     1. THE INSN CHAIN IS `.lreg''s, NOT `.sched''s.  `block_alloc' walks the
        insn chain as local-alloc sees it (after sched1 AND after
        `shorten_lifetimes', toplev.c:3568) and that chain is printed at the
        top of the `.lreg' dump.  Number the NON-NOTE insns of the block from
        1, the CODE_LABEL included.  h336's order, taken off `.sched', is a
        different order and its index 7 / index 13 births do not reproduce.
     2. `qty_birth = 2 * n' for a SET -- `reg_is_born (reg, 2 * this_insn_number
        - (GET_CODE (setter) == CLOBBER))', local-alloc.c:2038, and the
        subtrahend is 1 only for a CLOBBER.  `qty_death = 2 * m + output_p'
        (:2126), so a last USE gives `2 * m'.  **`death - birth = 2 * (m - n)'**
        where n is the set's index and m the last reference's.
     3. **`qty_size' IS IN WORDS, NOT BYTES.**  Every pseudo here is one word,
        so `qty_size' is 1 for the QI byte values as well as the SI pointers.
        Pricing a QI quantity at 1 and an SI one at 4 inverts the order and
        is what made the earlier hand-arithmetic unreproducible.
     4. `qty_n_refs = reg_n_refs' -- `.lreg''s `used R times'.  Block 3 is not
        in a loop, so each reference counts 1.
     5. `QTY_CMP_PRI = floor_log2 (refs) * refs * 1 / (2 * (m - n)) * 10000';
        `qsort' with `qty_compare_1' puts the HIGHER first, ties by QUANTITY
        NUMBER (the order `block_alloc' creates them in = birth order), and
        `find_free_reg' then takes the lowest hard register free over the
        HALF-OPEN `[birth, death)'.
     6. **THE FREE CHECK THAT PROVES YOU HAVE THE RIGHT CHAIN:** `.lreg''s
        printed `across L insns' is the INCLUSIVE insn count of the live
        range, DOUBLED when the pseudo carries a REG_EQUIV and
        `reg_n_sets == 1' (`update_equiv_regs', local-alloc.c:1094).  Every
        `(high SYM)' and every `mem/s' load has such a note; a plain
        `(mem (reg))' load does not.  All fourteen match exactly on all three
        bodies.  Check this BEFORE pricing anything.
     7. **h336's "`combine_regs' merges the second 814A8 load into the `%hi'
        quantity" IS FALSE.**  `block_alloc''s tie loop only calls
        `combine_regs' when the candidate operand is a REG or SUBREG
        (local-alloc.c:1402); on `(set (reg) (mem (lo_sum (reg) (symbol))))'
        the operand is the MEM, so no tie is even attempted.  The two
        quantities are separate and the second load's 2 refs are its own.

   (C) WHAT THE OLD 5-ROW RESIDUE WAS, EXACTLY, AND WHAT THE NEW ONE IS.
   On h326's body (`.lreg' chain `15 78 17 20 22 25 27 30 33 35 38 43 40 45
   52 55 47 50 57 66 659 71 73 660 75'):

       z     reg84   set idx 9, dies idx 18   len 18  2 refs  PRI 1111
       %hi   reg110  set idx 15, dies idx 22  len 14  3 refs  PRI 2142

   The `%hi' sorts first; $v0 and $v1 are both blocked across its range
   (reg107 [34,36) and reg108 [32,40)), so `find_free_reg' gives it $a0, and
   `z' -- which conflicts with it on [30,36) -- takes $a1.  **The target needs
   `z' ALLOCATED FIRST**, and then the registers fall out exactly: `z' -> $a0
   ($v0/$v1 blocked by the same quantities), `%hi' -> $a1 (blocked out of $a0
   by `z'), p[0x9] -> $v1, the const 1 -> $a2.  So the whole 5-row residue was
   the single inequality **PRI(z) > PRI(%hi)**.

   In the LANDED body the `lbu' of p[0x8] is generated before the 0xA8 load,
   so the chain tail becomes `... 660(high 274DC) 69(lbu p8) 74(lw 814A8)
   661(low) 76(sb)' instead of `... 659 71(lw) 73(lbu) 660 75', and TWO things
   change at once:
     * the `%hi' now dies one slot later (idx 23), len 16, PRI 1875;
     * the p[0x8] value (reg96, [44,50), PRI 3333) is allocated BEFORE the
       `%hi' (1875) and lands in **$a0**, where it overlaps the `%hi''s
       [30,46) on [44,46) -- so the `%hi' is blocked out of $a0 and takes
       $a1, and `z' (allocated last, [18,36), disjoint from reg96) gets $a0.
   **That is a SECOND, different mechanism for the same result**: not
   `PRI(z) > PRI(%hi)' but "something else holds $a0 across the `%hi''s tail".
   It costs the tail: reg116 (the 0xA8 load, [46,50), PRI 5000) is allocated
   first and takes $v0, reg276 is pushed to $v1, and reg96 to $a0 -- the
   target's $a0/$v0 the other way round, with the two insns transposed with
   them.

   (D) **THE TWO MECHANISMS ARE MUTUALLY EXCLUSIVE AND THE TARGET MUST USE THE
   FIRST ONE.  THIS IS THE WHOLE REMAINING QUESTION, AS ARITHMETIC.**
   For the target's tail you need the 0xA8 `lw' generated BEFORE the `lbu'
   (that is what puts `lw' at blk44 with $a0 and `lbu' at blk45 with $v0 --
   the pre-a307 body already had that half right).  But then the `%hi' dies AT
   the `lw''s own insn, `[.., 2m)' against the load's `[2m, ..)', which under
   the half-open test is NOT a conflict, so nothing holds $a0 across the
   `%hi''s range and mechanism 2 is unavailable **by construction, with only
   two 814A8 loads in the block.**  Therefore the target is mechanism 1 and
   the requirement is PRI(z) > PRI(%hi), i.e. ONE of:

       (i)   `z' with **4 references** (one set + three uses):
             `2*4/18 = 4444' against 2142.  THREE IS NOT ENOUGH (1666).
       (ii)  `z''s live range **5 insns inclusive or shorter** in the
             `.lreg' chain (len <= 8 -> 2500).  It is 10 now.
       (iii) the `%hi''s live range **15 insns inclusive or longer**
             (len >= 28 -> 1071).  It is 8-9 now, and the block has 25
             insns with the `%hi' born at index 15, so the greatest
             reachable is 11 (len 20, PRI 1500).  **(iii) IS CLOSED BY
             ARITHMETIC** unless the `(high)' is also born by index 11.

   (E) MEASURED THIS PASS.  ~270 cells, all on an `onefunc' standalone that
   reproduces the unit figure exactly, with a baseline canary every 3-25 cells
   (none ever broke).  Honest = block 3 compared with symbols; aligned =
   `aligndiff'.

   | cell                                                   | w   | aln | hon |
   |--------------------------------------------------------|-----|-----|-----|
   | h326/h336's park body                                  | 219 |  5  |  5  |
   | **b8: p[0x8] through its own single-set local**        | 219 |  4  |  3  |
   | P3: the 2732C store moved ABOVE the 273C0 statement    | 219 |  4  |  8  |
   | `if (z) {2732C store} else {same}' (duplicated arm)    | 224 | 18  |  -  |
   | `if (z) {273C0 stmt} else {same}'                      | 220 | 15  |  -  |
   | do-while round {z load .. 2732C store}                 | 219 | 19  |  -  |
   | do-while round the z load only / the store only        | 219 | 10  |  -  |
   | a `u8 *wa = (u8 *)D_800814A8' for the 0xF4+0x102 pair, |     |     |     |
   |   at EVERY position in case 0's opening                | 219 |  5  |  5  |
   | the same local for the 0xA8 store instead              | 218 | 16  |  -  |
   | `wb = (u8 *)D_800814A8' after 0x102 + b8 (either order)| 219 |  5  |  5  |
   | b8 declared u8 / s32 / u32                             | 219 |  4  |  3  |
   | b8 at any position OTHER than immediately before the   |     |     |     |
   |   0xA8 store (9 positions x 3 widths)                  | 219 |4-19 |3-23 |
   | b8 + a second set / b8 + `b8++; b8--;'                 | 219 |  4  |  3  |
   | volatile: both p+0 loads / the 2732C store + a p+0     |     |     |     |
   |   load / the 273C0 + 2732C stores / ALL FIVE stores    | 219 |  4  |  3  |

   **FOUR RESULTS IN THAT TABLE ARE WORTH CARRYING AWAY:**

   * **A `u8 *' LOCAL FOR A `%hi'/`%lo' GLOBAL POINTER IS POSITION-INERT.**
     `wa = (u8 *)D_800814A8;' assigned at any of the eight positions in case
     0's opening is 219/5/5 every time -- cse propagates the copy and the
     `lui'/`lw' pair is regenerated at the USE sites, so the `%hi''s birth
     index does not move.  This is the general reason (iii) above cannot be
     reached from statement position: **you cannot move a `%hi''s birth by
     moving the statement that materialises it, only by moving the statement
     that USES it**, and moving those moves the emitted stores with them.
   * **`volatile' IS COMPLETELY INERT ON THIS BLOCK -- BIT-IDENTICAL, in four
     different placements including both-mems-volatile on a load/store pair
     and on all five global stores at once.**  The dependence graph is not
     what orders this block: `adjust_priority' boosts every
     `(set (reg) (mem))' and every `(set (reg) (high SYM))' with
     `reg_n_sets == 1' to `max_priority' (sched.c:2551, gated on
     `reload_completed == 0'), so sched1's order here is BOOSTED INSNS IN
     LUID ORDER with the stores (halved, because they have deaths) filling in
     around them.  Removing a dependence edge changes nothing while the
     priorities are saturated.  **Do not spend the volatile lever here.**
   * **ALL FIVE SWEEPS RUN TWICE, ON BOTH BODIES, ALL TEN NEGATIVE -- and no
     sweep had ever been recorded on this park.**
         refsweep   15/16 names, 1304 / 1414 insertion points   no pair helps
         devsweep   816 / 884 candidates                        no wrapper
         stmtsweep  1 movable assignment                        no safe move
         partsweep  `*(u8 **)p', 2 names, 2 partitions          no partition
         widthsweep every declared width                        no width
     stmtsweep calls only ONE assignment in this body movable, so **case 0's
     ten-statement order is in NO sweep's search space.**  It is now swept by
     hand and honestly: all 90 single-statement moves and all 45 pair swaps on
     h326's body, all 95 of both on the landed body, the six permutations of
     the three D_800814A8 statements, and the three 814A8 statements moved as
     a group/pair/singleton to each of seven earlier positions.  **NOTHING
     BEATS THE KEPT ORDER.**  Best rivals: honest 6 (`b = p[0x9]' first) and
     honest 7 (`move the 0xF4 store two later').
   * **`aligndiff' AND `ovlverify' BOTH MASK THE `%lo' SYMBOL, SO A ROW COUNT
     CAN FALL WHILE THE BODY GETS WORSE -- h302's warning, with a fresh
     instance that cost an hour.**  The P3 cell above reads **4 aligned** and
     is honestly **8**: its rows 36/37/39/40 are
     `lui %hi(2732C) / sw %lo(2732C) / lui %hi(273C0) / sw %lo(273C0)' where
     the target has the two globals the other way round, and with the
     registers coincidentally equal the swap is INVISIBLE to both tools.
     **Score any cell on this park with a symbol-aware comparison** -- compile
     the standalone with `tools/cdkgcc -O2 -G0 -o out.s -S', take the `$L3:'
     block, normalise `$N' to names, `move'/`li' to `addu'/`addiu' and hex to
     int, and compare to the listing's `.Ls56_8002407C' block line by line.
     aligndiff's figure and the honest figure differ on three of the cells in
     the table above, in both directions.

   (F) WHERE I JUDGE IT, AND WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE WRONG.
   (D) reduces the park to "give `z' a fourth reference, or a live range of 5
   insns, without spending a word".  Every word-free device for a reference is
   now priced and none works: a cancelled `z++; z--;' gives the pseudo a
   SECOND SET and `local_alloc' (local-alloc.c:472) then drops it out of local
   allocation altogether, which is why refsweep's 1304-point negative is a
   real negative and not a gap; a duplicated arm costs 1 to 5 words because
   the branch is NOT eliminated and the block splits; a `do { } while (0)'
   weights the references of everything inside it, including the `%hi''s
   competitors, and loop.c then rebuilds the neighbourhood (10 to 22 rows in
   five placements); and `combine_regs' cannot tie anything into `z''s
   quantity because both of `z''s insns have a MEM in the operand position
   the tie loop requires to be a REG.  `z''s range is sched1's, and 135
   honest position cells do not shorten it.
   **For that to be wrong, one of these must be true:** (a) there is a
   reference-count device I have not found that adds a USE without a set and
   without an insn; (b) the target's `.lreg' chain differs from ours in the
   24..47 window in a way that makes `z''s range shorter THERE -- the
   remaining free parameter, and the one thing no measurement here can see;
   or (c) the block has a 15th local quantity in the original that I cannot
   produce.  **The permuter is the right tool for (a)/(b) and it has NOT been
   run on either of today's bodies** -- the 2026-11-25 run (`base = 60 ->
   best = 60', 205,805 iterations) was on the pre-COMPONENT_REF 2-row body,
   which is a different compilation.  Import the LANDED body and search for a
   permutation that gives `z''s quantity a `.lreg' span of 5 insns or fewer
   while leaving blk44/45's generation order as it is.
   **NOT ESTABLISHED:** I did not re-derive which pass between sched1 and
   local_alloc reorders the lui/load pairs (h326's open question stands), and
   I did not read `.greg' -- every claim above is from `.lreg''s printed
   chain, its `;; Register N in H' lines and the local-alloc source.

   DO NOT RE-MEASURE (a307): any `volatile' placement; a `u8 *' local for
   D_800814A8 at any position; `b8' at any position but immediately before the
   0xA8 store; `b8' at any width; a second set or cancelled pair on `b8'; any
   single move or pair swap of case 0's ten/eleven opening statements; any
   permutation of the three D_800814A8 statements; a duplicated arm or a
   `do { } while (0)' aimed at `z'; and all five sweeps.

   GATE (agent-a307, 2026-11-30): `cfuncs' reports 22 definitions and 1 stub
   (func_s56_80025AD8) in this unit, disjoint, and `func_s56_8002401C' is in
   the definition list BY NAME.  `ovlverify' over all 22 names, given
   literally on the command line, on a working copy of `csrc/ovl_dng_s56.c'
   with this body spliced in: 21 of 22 at 0 differing, this one 219 target /
   219 candidate / **3 differing (masked)**.  `aligndiff' on the same copy:
   219/219, 4 aligned.  The `onefunc' standalone agrees with the unit copy on
   both figures.  csrc/, include/ and splat/ UNCHANGED; `clang-format
   -style=file:.clang-format` leaves the copy untouched.  relocheck and
   relcand NOT RUN.  The jump table was NOT re-verified -- h326's standalone
   label-order check stands and this change does not touch the arms.

   NEW DECLARATION THIS BODY NEEDS: `u8 b8;' in the local block (nothing
   else; no extern, no prototype, no typedef beyond the park's own
   UnkDng2401CHead).

   ==== THE agent-h336 RESULT, 2026-11-27.  BODY UNCHANGED AT 219 / 5.
   **h326'S HONEST LOOSE END IS CLOSED: `rtx_varies_p' HAS AN EXPLICIT `LO_SUM'
   CASE THAT NEVER REACHES THE REGISTER, SO A `%hi'/`%lo' GLOBAL STORE IS A
   FIXED-ADDRESS MEM AND ESCAPE CLAUSE 2 FIRES.  AND THE REMAINING 5 ROWS'
   ARITHMETIC IS IN THE WRONG UNITS WITH ITS LENGTH COMPARISON INVERTED -- read
   off the dump, two of (F)'s three named levers are CLOSED BY ARITHMETIC.**
   Two cells, both negative; nothing improved on 5.

   (A) **CLOSED: WHICH ESCAPE CLAUSE FIRES, AND WHY h326'S READING OF
   `rtx_addr_varies_p' CAME OUT WRONG.**  (B) above says "`rtx_addr_varies_p'
   returns 1 for the store's `(lo_sum (reg) (symbol_ref))' by my reading of
   rtlanal.c, which should have blocked BOTH clauses, and the measurement says
   otherwise.  That reading is therefore wrong somewhere and I did not find
   where."  **Here is where.**  `rtx_addr_varies_p' (rtlanal.c) on a MEM returns
   `GET_MODE (x) == BLKmode || rtx_varies_p (XEXP (x, 0))', and `rtx_varies_p'
   carries, ABOVE its generic `fmt[i] == 'e'' operand loop:

       case LO_SUM:
         ... its own comment says "The operand 0 of a LO_SUM is considered
         constant (in fact is it related specifically to operand 1)" ...
         return rtx_varies_p (XEXP (x, 1));

   Operand 0 -- the register -- is never looked at.  Operand 1 is the
   `symbol_ref', which returns 0.  **So `rtx_addr_varies_p' of a
   `(mem (lo_sum (reg) (symbol_ref)))' is 0: the store's address DOES NOT
   VARY.**  The earlier reading went through the generic loop, hit the REG and
   got 1; the `LO_SUM' case is the step that is skipped.

   With that, `true_dependence' (sched.c:835 -- and **cc1psx links `sched.c',
   not `haifa-sched.c'**; only sched.c prints `has a greater potential hazard')
   has all four conjuncts of its SECOND escape clause true for (global store,
   p+0 COMPONENT_REF load): the load is `MEM_IN_STRUCT_P', its address
   `(reg p)' varies, its mode is SImode and not QImode, its address is not an
   AND, and the store is not `MEM_IN_STRUCT_P' and does not vary.  The argument
   order is confirmed at the call site, sched.c:1954 --
   `true_dependence (XEXP (pending_mem, 0), x)' -- so `mem' is the STORE and
   `x' is the LOAD.
   **h285's generalisation is now disproved WITH its mechanism, and the lever
   is bigger than this park: `MEM_IN_STRUCT_P' on a varying-address non-QI load
   removes its dependence edge to EVERY `%hi'/`%lo' global store in the block.**
   h326's measurement and its priority argument both stand unchanged; only the
   "mechanism open" caveat is retracted.

   (B) **THE 5-ROW ARITHMETIC: WRONG UNITS, AND THE LENGTH COMPARISON IS
   INVERTED.**  (F) prices `z' at 2 refs over rows 32..40 and the D_800814A8
   `%hi' temp at 3 refs over rows 33..44, "counting refs and the TARGET's row
   distances", for a margin of 227 in 10000, and flags the units as an
   assumption.  The assumption is the fault.  From the source:
     * `qty_n_refs[qty] = reg_n_refs[regno]' (local-alloc.c:297) -- flow's
       LOOP-WEIGHTED count.  `flow.c' starts `depth = 1' (flow.c:441) and
       `reg_n_refs[regno] += loop_depth' (flow.c:2122), so at loop depth 0 each
       reference counts **1**.  Block 3 is not in a loop: `z' = 2, `%hi' = 3.
     * `qty_birth'/`qty_death' are `2 * insn_number +- 1' (local-alloc.c:382-383
       and :2126) in `block_alloc''s own forward walk -- i.e. **SCHED1's OUTPUT
       ORDER**, which is NOT the final row order.
   Read off this body's `.sched', block 3 is 24 insns and sched1 emits them in
   this order (the pick order reversed; `nop'-free uids):

       78 17 20 22 25 27 [33] 35 38 43 40 45 [52] 55 47 [50] 57 66 659 [71]
       73 660 75

   with 33 = the first `p + 0' load (`z' = reg84), 52 = `(high D_800814A8)'
   (= reg110), 55 and 71 = the two 814A8 loads, 50 = the 2732C store.  So

       z     born index  7, dies index 16  ->  qty_death - qty_birth ~ 17
       %hi   born index 13, dies index 20  ->  qty_death - qty_birth ~ 13

   **`z''s quantity is the LONGER-lived one, not the shorter.**  QTY_CMP_PRI:
   `z' = 1*2/17 = **1176**, `%hi' = 1*3/13 = **2307** -- a margin of about
   1130 in 10000, five times (F)'s figure and in a direction (F) did not have.
   `combine_regs' then merges the second 814A8 load's destination into the
   `%hi' quantity (`qty_n_refs[sqty] += reg_n_refs[sreg]', local-alloc.c:1939),
   widening it further, which is the `lw a0,0(a0)' at row 44 that (F) already
   identified.

   (C) **THAT CLOSES TWO OF (F)'s THREE LEVERS WITH NO COMPILE.**
     * "lengthen the `%hi''s range past 12 so the two TIE at 2500":
       **IMPOSSIBLE.**  For `3/dh < 2/17' we need `dh > 25.5'; the `%hi' is born
       at index 13 of a 24-insn block, so its greatest reachable span is
       `2*23 - 27 = 19'.  The tie does not exist at any reachable length.
     * "take the `%hi' temp to 2 refs": **WRONG SIGN.**  The formula rewards
       SHORT-lived quantities, so 2 refs over its 13 is `1*2/13 = 1538', still
       above `z''s 1176 -- and splitting the two 814A8 loads onto separate
       `%hi's costs a word anyway.
     * "give `z' 4 references": the only reachable one.  `2*4/17 = 4705' against
       2307, with margin.  **THREE references is NOT enough** (`1*3/17 = 1764'),
       which is why the single `do { } while (0)' on the 2732C store in the
       table above could never have worked -- a prediction the park's own 14-row
       row now confirms rather than a story.
   And the tie-break, if one were ever reached, is settled from source:
   `qty_compare_1' returns `q1 - q2' on equal priority, so qsort puts the LOWER
   quantity number first, and `block_alloc' numbers quantities as it walks the
   block -- the EARLIER-BORN wins.  `z' is born at index 7 and the `%hi' at 13,
   so (F)'s guess that "`z' is likely to be the lower" is CORRECT.

   (D) TWO CELLS, both from the 5-row body, both the arithmetic's reachable
   levers, both worse:

   | cell                                                       | w   | rows |
   |------------------------------------------------------------|-----|------|
   | the park body                                              | 219 |  5   |
   | nested `do { do { D_s56_8002732C = z; } while (0); }        |     |      |
   |   while (0)' -- `z' to 4 weighted refs in ONE wrapped stmt  | 219 |  20  |
   | the +0xF4 statement moved to the TOP of case 0 (maximise    |     |      |
   |   the `%hi''s span)                                        | 219 |  13  |

   They fail for one reason each and the reason is the same shape: both change
   **SCHED1's output**, and the emitted store moves with it.  The +0xF4 cell
   emits `lui a3' at row 24, `lw a2,0(a3)' at 27 and `sw zero,244(a2)' at 29
   where the target has that store at row 41.  The nested wrapper's `LOOP_BEG'/
   `LOOP_END' notes act as a scheduling barrier and also triple the 2732C
   `%hi''s weighted refs, so rows 24..40 all move.

   (E) WHERE I JUDGE IT, AND WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE WRONG.
   `z' has exactly TWO references in any spelling that emits these instructions
   -- one set (the `p + 0' load) and one use (the 2732C store) -- so 4 weighted
   references need either a loop note (measured, 20 rows) or an extra insn (a
   word).  The `%hi' side is closed by (C).  **So the 5 rows are a floor for
   any change to these two quantities.**  For that to be wrong, the original's
   block 3 must come out of SCHED1 in a different insn order from ours: the
   spans are the only free parameter left and they are set by the whole 24-insn
   block, not by the two quantities.  Six statement permutations of that window
   have now been priced across h292, h311, h326 and me, and every one that
   changed a span also moved an emitted row.  **The right tool for the
   remaining search is the permuter over the ten statements of case 0's opening,
   which is the dispatcher's to spend, and the thing to search FOR is now
   stated numerically: a permutation whose sched1 output gives `z''s quantity a
   span under 12 insn-units or the 814A8 `%hi' a span over 25, while sched2
   restores rows 24..47.**
   **NOT ESTABLISHED:** I did not read the printed quantity table (local-alloc
   prints only `;; Register N in M'), so the birth/death figures above are
   computed from the dumped sched1 ORDER and the formula, not read out; and I
   did not check whether `shorten_lifetimes' (toplev.c:3568, between sched1 and
   local_alloc) perturbs `block_alloc''s own walk -- it recomputes
   `reg_live_length', which this formula does not use, but I did not verify it
   leaves the insn order alone.

   (F') ARM ORDER: the body is UNCHANGED from h326's, so h326's standalone
   check stands -- `$L23' emits `.word $L3 / $L14 / $L17 / $L19 / $L21' in
   ascending address order, 5 entries, 5 distinct targets, odd count so no pad.
   I did not re-run it.

   GATE (agent-h336, 2026-11-27): `ovlverify' over all 21 definitions this unit
   has, named literally on the command line, on a fresh `parksplice' of this
   park -- cfuncs reports 21 names and 2 stubs (func_s56_80025AD8,
   func_s56_8002616C), disjoint, so 21 real bodies; `func_s56_8002401C'
   asserted present in that list BY NAME; 20 of 21 at 0 differing; this body
   219/219 and 5 differing masked, 5 aligned, all register-only.  csrc/ and
   splat/ UNCHANGED.  relocheck and relcand NOT RUN.

   DO NOT RE-MEASURE (added by h336): a nested `do { } while (0)' reference
   bump on `z'; the +0xF4 statement at the top of case 0; and anything aimed at
   lengthening the 814A8 `%hi''s live range or cutting its reference count --
   (C) closes both by arithmetic.

   ==== THE agent-h326 RESULT, 2026-11-27.  **THE POSITION RESIDUE IS CLOSED
   AND THE PARK BODY IS REPLACED: 219 WORDS / 5 ALIGNED ROWS, ALL FIVE
   REGISTER-ONLY, ZERO POSITION AND ZERO OPCODE ROWS.**  Every instruction
   from row 24 to row 47 now sits in the target's own slot; the two global
   stores are in the target's order, the 814A8 `lw' is at 38, and the whole
   remaining residue is ONE $a0/$a1 exchange.  Read this before every section
   below.  It RETRACTS h285's (4) generalisation and REFUTES the dispatcher's
   first way out, and it leaves every earlier MEASUREMENT standing.

   **THE SCORE WENT UP (2 -> 5) AND THE BODY WAS SWAPPED ANYWAY.**  That is a
   deliberate override of the keep-the-lowest-score rule, on this park's own
   stated grounds (h229: "a low row count is not evidence the structure is
   right").  The old 2-row body's residue was a POSITION row that h285, h229,
   h292, h302 and h311 proved unreachable; this one's five rows are one
   allocation decision.  The old body differed from this one only in case 0's
   opening, which was exactly:

       D_800273BC = 1;
       D_800273BE = p[0x9];
       D_s56_80027328 = 0;
       D_800273C0 = *(u32 *)p;
       D_s56_8002732C = *(u8 **)p;

   with no `b', no `z' and no typedef.  Restore those five lines and delete
   `u8 *z;', `u8 b;' and the typedef to get the 2-row body back.

   (A) WHAT CLOSED IT: `MEM_IN_STRUCT_P' ON THE SECOND p+0 LOAD ONLY -- the
   dispatcher's second way out, AND IT WORKS.  Starting from h292's (3)
   statement shape, the 273C0 read spelled as a COMPONENT_REF through a
   unit-local one-field typedef:

       D_800273C0 = (u32)((UnkDng2401CHead *)p)->unk_00;

   | cell                                                      | rows        |
   |-----------------------------------------------------------|-------------|
   | the OLD park body                                         |  2, 2 POS   |
   | c3 = h292's (3) reproduced exactly                        | 11, 3R+4POS |
   | c3 + COMPONENT_REF on the 273C0 (SECOND) load             | 11, ALL R   |
   | c3 + COMPONENT_REF + a FRESH SINGLE-SET carrier `z'       |  5, ALL R   |
   | ... same, `z' declared first / declared last              |  5 / 5      |
   |     (BIT-IDENTICAL, so qty-number order is NOT the cause) |             |
   | ... + `z' given a 2nd set as `z = (u8 *)D_800814A8' ahead |             |
   |     of the 0xA8 store (h302's S4 re-priced on this body)  | 15          |
   | ... + `do { D_s56_8002732C = z; } while (0)' ref bump     | 14          |
   | ... + the 0xA8 store through its own `w8' pointer local   | 15          |
   | c3 + the +0xF4 statement between the two stores (= S9)    | 16          |
   | c3 + the 2732C store moved below the +0x102 store         | 11, 4 POS   |

   THE MIDDLE CELL IS THE RESULT.  The same 11 rows become ELEVEN REGISTER
   ROWS with no displacement anywhere: rows 36/37/38/40 -- the 814A8 `lw' two
   slots early and the two global stores swapped, which is the fault h302,
   h311 and this park spent four passes on -- are gone in one character.  The
   fresh carrier then removes six of the eleven (case 1's `move', the const-1
   register, and $a2's range).

   (B) RETRACTED, h285's (4): "No store to a %hi/%lo global can ever be on the
   clean side of that escape, whatever the load looks like."  **THE EDGE DOES
   COME OFF.**  h285's own measurement stands -- the flag on the 2732C load is
   byte-identical at 2 rows -- but its generalisation is false, and the reason
   the two SITES differ is arithmetic, not aliasing:

     the 2732C load already has priority 1, so deleting an incoming edge
     cannot lower it and changes nothing;
     the 273C0 load has priority 2 (the `sb' to D_800273BE is upstream of it
     and that store's value is a load), so its store has priority 3 against
     the 2732C store's 2 -- which is EXACTLY the swapped-store fault.  Delete
     that one edge and the load drops to 1, its store to 2, and the whole
     neighbourhood lands in the target's order.

   **SO: price MEM_IN_STRUCT_P on the load whose PRIORITY you need to lower,
   and read the priority off `sched.py' before choosing the site.**  Which
   escape clause fires was NOT established -- `rtx_addr_varies_p' returns 1
   for the store's `(lo_sum (reg) (symbol_ref))' by my reading of rtlanal.c,
   which should have blocked BOTH clauses, and the measurement says otherwise.
   **That reading is therefore wrong somewhere and I did not find where.**
   Treat "no %hi/%lo store can be escaped" as DISPROVED BY MEASUREMENT with
   its mechanism open.

   (C) REFUTED, the dispatcher's FIRST way out: "a sixth store of priority 1
   between the two loads".  **IMPOSSIBLE BY CONSTRUCTION, no measurement
   needed.**  Any store between the two p+0 loads takes an anti-dependence
   from the first load (read in the dump: insn 30's LOG_LINKS are
   `REG_DEP_ANTI 25' + 27, insn 38's are `REG_DEP_ANTI 33' + 25 + 35), so its
   priority is at least the first load's.  In M1 that load is priority 2, so
   the mid store can never be 1 and can never be emitted below the 273BE
   store.  The axis is open (h229's K1 proved a sixth statement is free) and
   the cell it asks for does not exist.

   (D) WHY THE THREE-WAY CONSTRAINT IN (D) BELOW DISSOLVED.  It was stated for
   a body in which the 2732C store must outrank the 273C0 store, and it was
   right that the five-statement set cannot do that by ORDER.  What it missed
   is that the ranking is set by two PRIORITIES, not by the order, and that
   one of the two is removable at the dependence graph.  The constraint was
   real; it was a constraint on the wrong axis.

   (E) THE ARITHMETIC, now checked on BOTH dumps rather than modelled.
   `sched.py --sched1' and `sched.py' on cell c3, block 3 (24 insns, rows
   24..47, total time 24 both passes):

     * **sched2 IS the deciding pass here and sched1 is not** -- c3's final
       emitted order is sched2's pick order reversed, and it DIFFERS from
       sched1's output order (sched1 emits 33,35,38,43,47,50,52,55,40,45;
       the final stream is 35,33,52,38,43,55,47,50,40,45).  An intermediate
       pass between them reorders the lui/load pairs; WHICH PASS IS NOT
       ESTABLISHED.
     * sched2 priorities in c3: 33 (the 2732C load) 1, 38 (`sb' 273BE) 2,
       43 (the 273C0 load) 2, 45 (`sw' 273C0) 3, 50 (`sw' 2732C) 2,
       55 (`lw' 814A8) 2, every lui 1 or 2, 57/66 (the F4 and 0x102 stores) 3.
     * the model in (B) below -- `priority = 1 + loads strictly upstream in
       the longest producer chain', memory edges 0 and load-to-use 1 --
       reproduces all of those, and it also predicted (A)'s outcome before it
       was compiled.  **But it MISPREDICTED c3's emitted order from source
       order**, because its LUIDs are sched1's OUTPUT, not the source.  Use it
       for PRIORITIES and read the LUIDs off the dump.
     * `potential_hazard' overrides LUID in this block: at T-10 insn 55 is
       `ready[0]' and the dump says `insn 50 has a greater potential hazard'.
       So two insns at one priority here are NOT settled by LUID alone.

   (F) THE REMAINING 5 ROWS ARE ONE FACT AND IT IS local-alloc's, NOT
   global's.  Rows 32, 33, 38, 40 and 44: the carrier `z' gets $a1 where the
   target has $a0, and the D_800814A8 `%hi' temp gets $a0 where the target has
   $a1.  Nothing moves.  Both are BLOCK-LOCAL quantities -- `.greg's
   `;; 12 regs to allocate: 275 89 267 266 278 271 90 270 215 80 241 81' does
   not contain either, and only allocnos 215 and 278 have a preference at all
   -- so the decision is `QTY_CMP_PRI' in local-alloc.c:1693:

       floor_log2 (n_refs) * n_refs * qty_size / (death - birth) * 10000

   Counting refs and the TARGET's row distances: `z' is 2 refs over rows
   32..40, i.e. 1*2/8 = 2500; the `%hi' temp is 3 refs over rows 33..44, i.e.
   1*3/11 = 2727.  The %hi wins by 227 parts in 10000, is allocated first, and
   `find_reg's ascending scan gives it $a0; `combine_regs' then ties the second
   814A8 load's destination into the same quantity (`lw a0,0(a0)' at row 44,
   where the target has `lw $a0,...($a1)').  **THAT IS AN ASSUMPTION IN ONE
   PLACE: local-alloc measures birth/death in SCHED1's output order, not in
   the final rows, and I did not read the quantity table.**  If the margin is
   really that small the fix is one slot of live range either way.

   WHAT TO TRY NEXT, in this order:
   * anything that gives `z' 4 references (crossing floor_log2 2 -> 3 is
     worth 2x) or takes the %hi temp to 2, or lengthens the %hi's range past
     12 -- at 3/12 = 2500 the two TIE and `qty_compare_1' breaks on quantity
     number, where `z' is likely to be the lower.  The three cheapest
     spellings of "more references on z" are all priced above and all cost
     rows, so this wants the quantity table read first.
   * DO NOT re-run: the declaration permutations (bit-identical, so allocation
     ORDER is out), the two-set carrier, the do-while(0) bump, the 0xA8
     pointer local, the +0xF4 position, or anything in the tables below.
   * DO NOT go back to the position rows.  They are closed.

   GATE, 2026-11-27 (agent-h326): `ovlverify' over all 21 bodies this unit
   defines, named literally on the command line, on the new park body spliced
   into a working copy -- 21 names, 21 rows, `func_s56_8002401C' asserted
   present in the real-body list by name with the 2 stubs subtracted, every
   other body 0 differing, this one 219/219 and 5 masked.  csrc/ UNCHANGED.
   relocheck NOT RUN; relcand NOT RUN.
   **THE TABLE CHECK THE DISPATCHER ASKED FOR HAS NOW BEEN RUN, AND IT
   PASSES.**  A standalone compile of the new body emits `$L23' as
   `.word $L3 / $L14 / $L17 / $L19 / $L21', and those five labels occur in the
   emitted text in exactly that address order ($L3 first, $L21 last) -- so the
   five arms written ascending 0,1,2,3,4 produce an ascending entry-address
   table, which is what the listing has.  5 entries, 5 distinct targets, odd
   count so no pad word.

   ==== THE agent-h311 RESULT, 2026-11-26.  PARK BODY UNCHANGED AT 219 / 2.
   **h302'S REMAINING FAULT IS CLOSED: THE TWO GLOBAL STORES CAN BE PUT IN THE
   TARGET'S ORDER, AND ROWS 35, 36, 37, 39, 41 AND 43 THEN MATCH EXACTLY WITH
   THE 2732C LOAD ON TARGET INDEX 32.**  The body that does it is cell M1
   below, at 219 words / 16 aligned rows -- a HIGHER score than the park's 2,
   so the park body is left as it was, but M1's stream is structurally exact
   from row 35 on and the park's 2-row stream is not (h229's point, in
   reverse).  Read this before h302's section; it RETRACTS one sign in h302's
   (F) and leaves every h302 measurement standing.

   (A) RETRACTED, h302's (F): "the handle is whatever lengthens the 273C0
   store's chain or shortens the 2732C store's".  **THE SIGN IS BACKWARDS.**
   By this park's own settled tie-break -- higher rank is picked FIRST and
   therefore EMITTED LAST (h292's (1), and the batch brief) -- the 273C0 store
   must be emitted EARLIER, so it must be picked LATER, so it must rank LOWER.
   The handle is to LENGTHEN THE 2732C STORE'S CHAIN or SHORTEN THE 273C0
   STORE'S.  Everything else in (F) is right, including that the two stores
   have no dependence on each other.

   (B) THE PRIORITY ARITHMETIC FOR THIS BLOCK, READ OFF `.sched' AND THEN USED
   PREDICTIVELY.  `priority()' is the longest LATENCY path from the block
   START (sched.c; `tools/decomp/sched.py's docstring says so and the dump
   agrees).  The two costs that matter here, both measured from the parked
   body's own dump:
       a memory dependence (store -> load)      cost 0
       a load -> use dependence                 cost 1
   so for the parked body `.sched' prints exactly
       insn 22  sh %lo(D_800273BC)      priority 1
       insn 29  sb %lo(D_800273BE)      priority 2   (its value is a load)
       insn 34  sw %lo(D_s56_80027328)  priority 1
       insn 39  lw 0($s1)   [273C0]     priority 2   (below the 273BE store)
       insn 41  sw %lo(D_800273C0)      priority 3
       insn 46  lw 0($s1)   [2732C]     priority 3   (below the 273C0 store)
       insn 48  sw %lo(D_s56_8002732C)  priority 4
   **AND BOTH `p + 0' LOADS CARRY REAL EDGES TO EVERY PRECEDING GLOBAL STORE**
   -- insn 39's LOG_LINKS are 22, 29, 34 and insn 46's are 22, 29, 34, 41.
   That is why the parked body cannot reach the target at all: the target
   emits BOTH loads ABOVE BOTH stores, which no ordering of these five
   statements permits while the second load depends on the first store.

   (C) THE CELL THAT WORKED, AND IT IS A STATEMENT ORDER NOBODY HAD TRIED.
   Start from h292's (3) body (`b' and `q' both two-set carriers, so both
   escape the launch boost) and **MOVE `D_800273BE = b' ABOVE `q = *(u8 **)p',
   leaving `D_s56_80027328 = 0' BETWEEN THE TWO `p + 0' LOADS**:

       D_800273BC = 1;
       b = p[0x9];
       D_800273BE = b;            <- moved up, above the first p+0 load
       q = *(u8 **)p;
       D_s56_80027328 = 0;        <- now the store between the two loads
       D_800273C0 = *(u32 *)p;
       D_s56_8002732C = q;
       *(u32 *)(D_800814A8 + 0xF4) = 0;
       *(u8 *)(D_800814A8 + 0x102) = 1;
       *(u8 *)(D_800814A8 + 0xA8) = p[0x8];

   WHY IT WORKS, as predicted before it was compiled: with the 273BE store
   (priority 2) ABOVE the first load, that load's chain becomes 2 instead of
   1, so the 2732C store rises from 2 to 3 and TIES the 273C0 store at 3.
   `rank_for_schedule' then falls through to INSN_LUID, the 2732C store is
   written LAST so it has the higher LUID, it is picked first and therefore
   **EMITTED LAST** -- the target's order.

   MEASURED (aligndiff, all 219 words unless stated):

   | cell                                                        | rows |
   |-------------------------------------------------------------|------|
   | the park body (unchanged)                                   |   2  |
   | h292's (3) body, reproduced again today                     |  11  |
   | M1  (3) + the 273BE store moved above the first p+0 load    |  16  |
   | M2  M1 + the 27328 store ALSO above the first p+0 load      | 218w |

   M1's partition is 11 register-only, 1 immediate, 2 OPCODE, 2 position --
   and **every one of the position and opcode rows is in the 28-34 span**:
   rows 35, 36, 37, 39, 41 and 43 are byte-identical, row 32 (the 2732C load),
   row 38 (the 814A8 `lw'), row 40 (the 2732C store), row 42 and row 44 are
   REGISTER-ONLY.  The park's two-row slot fault and h302's store-order fault
   are both gone.

   (D) M1'S NEW RESIDUE, AND IT IS A THREE-WAY CONSTRAINT I COULD NOT SATISFY.
   M1 swaps the 273BE and D_s56_80027328 stores (target emits 27328 at row 30
   and 273BE at row 34; M1 emits 273BE at 31 and 27328 at 34).  The cause is
   the same arithmetic: the store that sits BETWEEN the two loads inherits an
   anti-dependence from the first load and so inherits ITS priority, 2 -- the
   same priority as the 273BE store -- and then the LUID tie-break emits
   whichever was written LAST, which is the mid store.  So the block needs all
   three of these at once and the five-statement set provides only two:
     (i)  a priority-2 store ABOVE the first p + 0 load      (-> 2732C ties 273C0)
     (ii) a store BETWEEN the two p + 0 loads, or cse collapses them
          (M2 measures this: with nothing between, the body is 218 WORDS)
     (iii) that mid store at priority 1, i.e. with a LOWER LUID than the
          273BE store                                        (-> 27328 emitted first)
   (i) and (iii) both want the 273BE store first, and (ii) then has nothing
   left to put between the loads except an 814A8 store, whose address comes
   from a load and whose priority is therefore 3 or more -- which would push
   the 273C0 store back above the 2732C store.

   **THE TWO WAYS OUT, NEITHER TRIED, AND ONE IS NOT MINE TO TAKE:**
   * A SIXTH STORE of priority 1 between the two loads.  h229 already proved a
     sixth statement in this block is FREE (cell K1, 2 rows, bit-identical),
     so the axis is open; what is missing is a priority-1 store that does not
     cost a word.  `D_800273A8 = 0' is the only priority-1 global store left
     in case 0, and moving it up out of the `ax'/`az' region moves its two
     words.  MEASURE THAT.
   * `MEM_IN_STRUCT_P' ON EXACTLY ONE OF THE TWO LOADS -- the SECOND one.
     With the flag on the 273C0 load only, that load loses its edges to every
     preceding store, its priority drops to 1, the 273C0 store drops to 2, the
     2732C store stays at 3, and 3 > 2 picks the 2732C store first and emits
     it last with NO tie needed.  **The flag at displacement 0 needs a
     COMPONENT_REF (this park's (3) proves that), i.e. a struct type for `p'
     -- a SHARED-STRUCT decision and therefore the dispatcher's, not mine.  I
     have NOT measured it.**

     DISPATCHER'S ANSWER: MEASURE IT, AND IT IS PROBABLY NOT A SHARED-STRUCT
     DECISION AT ALL.  Thank you for deferring it -- but a COMPONENT_REF does
     not require re-typing `p' or changing any prototype.  `((T *)p)->field' IS
     a COMPONENT_REF in gcc's tree and sets MEM_IN_STRUCT_P unconditionally;
     what does NOT set it is `*(T *)(p + K)', a cast deref of a computed
     address.  That distinction is the whole content of the MEM_IN_STRUCT_P
     lever and it is measured on several bodies.  So:

       1. Try a CAST to a struct type that already exists and whose layout fits
          the offsets -- no shared type touched, no prototype touched, no
          parameter re-typed.  `((UnkSomething *)p)->unk_00'.
       2. If no existing type fits, a UNIT-LOCAL typedef is fine; that is the
          established idiom here, and it is how lo16's signed-field problem was
          solved today after two parks had insisted the shared struct must
          change.  It did not.
       3. Only if BOTH fail does this become a shared-type question, and then
          hand it back rather than doing it.

     A shared struct field is mine because it changes promotion and
     sign-extension for every reader.  A cast at one site is not that, and the
     rule exists to stop the former, not to block the latter.**

     Note this is a DIFFERENT cell from the park's
     own (4), which put the COMPONENT_REF on the 2732C load, in the parked
     body, before the carrier work -- (4)'s "DO NOT re-measure MEM_IN_STRUCT_P
     on this load" is about the 2732C load and does not cover this one.

   (E) WHAT I DID NOT ESTABLISH.  I did not read `.sched' for M1 itself -- the
   priority figures in (D) are computed from the two costs in (B) and the
   parked body's dump, not printed for M1, so **treat (D)'s priority numbers
   as a MODEL that correctly predicted M1 and has not been verified on M1.**
   I did not touch the register residue in M1's 28-44 span (11 rows) and did
   not run `.lreg'/`.greg' on anything.

   GATE, 2026-11-26 (agent-h311): ovlverify over all 21 bodies this unit
   defines, named explicitly, on the M1 copy -- 21 names, 21 rows,
   `func_s56_8002401C' asserted present in the DEFINITION list by name, every
   other body 0 differing, M1 at 219/219 and 16 masked.  The park body itself
   is UNCHANGED, so no csrc/ change was made.  relocheck NOT RUN.
   **TABLE WARNING STILL APPLIES: this body owns jtbl_s56_80024008 and a clean
   ovlverify is not proof of its arm order.  I did not re-run the standalone
   compile for the arm order; the park's own resolution of the five arms
   stands unchallenged and unverified by me.**

   ==== THE h302 RESULT, 2026-11-26.  STILL 219 / 2, PARK BODY UNCHANGED.
   **h292's READING OF ITS OWN 11-ROW BODY IS WRONG, AND IT IS WRONG BECAUSE
   `aligndiff' MASKS THE `%lo' SYMBOL: THE 8 "REGISTER" ROWS AND THE "VALUE
   NUMBERING CROSSES THE TWO p+0 LOADS" DIAGNOSIS ARE BOTH ARTEFACTS.  THE
   REAL FAULT IS THAT THE TWO GLOBAL STORES ARE IN THE OPPOSITE ORDER, AND
   NOTHING ORDERS THEM.**  Read this before h292's section; it replaces
   h292's (4), (5) and (8) and its "the load is at 32 and its store at 40"
   claim, and leaves every h292 MEASUREMENT standing.

   (A) I REPRODUCED h292's (3) BODY EXACTLY: 219 words / 11 aligned rows,
   11 independent and 0 branch displacements.

   (B) **HOW THE MISREADING HAPPENED, and it is a tool fact worth carrying.**
   `aligndiff.py's `key()' drops the immediate field of any RELOCATED word and
   `wordeq' compares only the top 16 bits, so `sw $x, %lo(A)($v0)' and
   `sw $y, %lo(B)($v0)' differ ONLY in the register field as far as the tool
   can see.  **TWO STORES TO DIFFERENT GLOBALS, SWAPPED, READ AS TWO REGISTER
   ROWS.**  Read the candidate with `mips64-linux-gnu-objdump -dr' on
   asmlib's object and the picture changes completely:

     idx | h292's (3) body                     | TARGET
      32 | lw   $a3, 0x0($s1)         (L1)     | lw   $a0, 0x0($s1)      (L1)
      33 | lui  $a0, %hi(D_800814A8)           | lui  $a1, %hi(D_800814A8)
      34 | sb   $v1, %lo(D_800273BE)           | sb   $v1, %lo(D_800273BE)
      35 | lw   $a1, 0x0($s1)         (L2)     | lw   $v1, 0x0($s1)      (L2)
      36 | lw   $v1, %lo(D_800814A8)($a0)      | lui  $v0, %hi(D_800273C0)
      37 | lui  $v0, %hi(D_s56_8002732C)       | **sw $v1, %lo(D_800273C0)**
      38 | **sw $a3, %lo(D_s56_8002732C)**     | lw   $v1, %lo(D_800814A8)($a1)
      39 | lui  $v0, %hi(D_800273C0)           | lui  $v0, %hi(D_s56_8002732C)
      40 | **sw $a1, %lo(D_800273C0)**         | **sw $a0, %lo(D_s56_8002732C)**

   **THE VALUE ROUTING IS ALREADY CORRECT IN BOTH**: L1 feeds the 2732C store
   and L2 feeds the 273C0 store, on both sides.  So h292's (4) -- "value
   numbering CROSSES the two `p + 0' loads, so the row-32 load feeds the
   D_800273C0 store" -- is FALSE, and with it the whole "the residue is now an
   ALLOCATION one" framing and the five-carrier table's interpretation.  What
   is actually wrong is that **the 2732C store is TWO SLOTS EARLY (38, not 40)
   and the 273C0 store THREE SLOTS LATE (40, not 37)**, with the `lw
   %lo(D_800814A8)' hoisted into the gap at 36.  h292's own "2 rows are ONE
   displacement: `lw %lo(D_800814A8)' at 36 where the target has it at 38" was
   the visible corner of this.

   (C) **WHY THE TWO STORES ARE FREE TO SWAP, AND IT GENERALISES.**  They are
   stores to two DISTINCT `symbol_ref's at fixed addresses, so
   `memrefs_conflict_p' proves them disjoint and `sched_analyze_insn' records
   NO dependence between them in either scheduler.  Read sched1's output off
   `.sched' for the (3) body -- block 3 comes out
       33 (L1=reg 83) | 35 lui %hi(273BE) | 38 sb 273BE | 43 (L2=reg 104) |
       47 lui %hi(2732C) | 50 sw 2732C | 52 lui %hi(814A8) | 55 lw 814A8 |
       40 lui %hi(273C0) | ...
   -- sched1 has SUNK the `lui %hi(D_800273C0)' and its store below the 2732C
   store even though the source writes the 273C0 statement FIRST.  So the
   residue is a `rank_for_schedule' choice between two mutually independent
   stores, NOT a statement position and NOT an allocation.  The registers
   follow the store order; they are not a separate problem.

   (D) THE `.lreg'/`.greg' READ h292 ASKED FOR, DONE.  On the (3) body the
   carrier `q' is **pseudo 83, a GLOBAL allocno** (`;; 13 regs to allocate:
   274 88 266 265 277 270 83 89 269 214 80 240 81') and its line is
       ;; 83 conflicts: 80 81 83 89  2 3 4 5 6 29
   -- `$v0', `$v1', `$a0', `$a1' and `$a2' are ALL hard conflicts, so
   `find_reg's ascending scan lands on 7 = `$a3'.  That is the whole cause of
   the case-1 `move $a1, $a3' where the target has a `nop': in the target `q'
   gets `$a1' from a COPY PREFERENCE on `func_s56_8002453C's second argument
   (`set_preference' on `(set (reg:SI 5 a1) (reg q))'), which `prune_preferences'
   can only keep if `$a1' is NOT in `q's conflicts.  **AND ONLY TWO ALLOCNOS
   IN THE WHOLE FUNCTION HAVE A PREFERENCE AT ALL** -- `;; 214 preferences: 3'
   and `;; 277 preferences: 3'.
   **BUT THE CASE-1 MERGE IS NOT WHAT COSTS THE REGISTER** -- see cell S4
   below, where the carrier never enters case 1 and is STILL `$a3'.

   (E) CELLS MEASURED THIS PASS, all 219 words, all 0 branch displacements:

     | cell                                                        | rows |
     |-------------------------------------------------------------|------|
     | h292's (3) body, reproduced                                 |  11  |
     | S5  (3) with the two `p+0' STATEMENTS swapped               |  18  |
     | S4  (3) with the carrier a fresh `z' whose SECOND SET is    |  17  |
     |     `z = (u8 *)D_800814A8' ahead of the +0xA8 store, so the |      |
     |     carrier never enters case 1 -- carrier STILL `$a3'      |      |
     | S9  (3) with the +0xF4 statement moved ABOVE the 2732C      |  16  |
     |     store (to pin the 814A8 `lw' down) -- it hoists FURTHER |      |

   S4 is the informative failure: it was built precisely to test (D)'s merge
   story, because the target holds BOTH the 2732C value (row 32) and the
   0xA8 store's 814A8 value (row 44) in `$a0'.  The carrier stayed `$a3' and
   the 0xA8 base came with it.  So the carrier's `$a3' is not caused by
   sharing `q' with case 1, and h292's (5) "the carrier's identity is now the
   whole remaining axis" is not supported.

   (F) WHAT IS LEFT, STATED ON THE RIGHT AXIS.  The 2732C store must sink
   below the `lw %lo(D_800814A8)' and the 273C0 store must rise to sit
   immediately after L2.  The two stores have NO dependence on each other, so
   this is a priority/LUID question between two independent stores in sched1,
   and the handle is whatever lengthens the 273C0 store's chain or shortens
   the 2732C store's.  **DO NOT spend another pass on the carrier's identity,
   on the statement positions of the two `p+0' reads, or on allocation**: (D)
   and (E) price all three, and (B) shows the allocation rows are downstream
   of the store order.

   (G) A WARNING FOR EVERY PARK IN THIS TREE.  Whenever `aligndiff' reports a
   run of `R' rows that include a `%hi'/`%lo' access, **read the candidate with
   `objdump -dr' before you believe the register diagnosis**: the symbol is
   masked and a swapped pair of global accesses is indistinguishable from a
   pair of wrong registers.  h285, h229 and h292 all reasoned about this body
   for three passes without noticing which global each `sw' was writing.

   ==== THE h292 RESULT, 2026-11-26.  **THE PARK'S FAULT IS SOLVED.**  THE
   LOAD LANDS ON TARGET ROW 32 AND ITS STORE ON TARGET ROW 40, AND THE BODY
   THAT DOES IT IS 219 WORDS / 11 ALIGNED ROWS.  Read this before every
   section below; it replaces h285's "WHAT IS LEFT, STATED EXACTLY", retracts
   two of its claims, and leaves its measurements standing.
   **QUALIFIED BY h302 ABOVE: "the load lands on target row 32 and its store
   on target row 40" IS WRONG -- the store lands on 38 and the 273C0 store on
   40.  Read (B) above.**

   THE PARK BODY IS STILL THE 2-ROW ONE, because 2 < 11 and the contract says
   keep the best measured score.  **BUT THE 2-ROW BODY IS A DEAD END AND THE
   11-ROW BODY IS NOT.  START FROM THE BODY IN (3).**

   (1) RETRACTED, h285's "WHAT IS LEFT": "a sched1-output LUID ABOVE uid 50's".
   THE SIGN IS BACKWARDS -- it must be BELOW.  `rank_for_schedule'
   (sched.c:2429) ends `return INSN_LUID (tmp) - INSN_LUID (tmp2);' with
   `tmp = *y' and `tmp2 = *x', so qsort puts the HIGHER LUID FIRST; ready[0] is
   picked first; and because the scan is backward, picked first means EMITTED
   LAST.  Target row 32 is EARLIER than candidate row 37, so the load must be
   picked LATER (T-16, not T-11), so it must rank LOWER, so its LUID must be
   LOWER than uid 50's.  Everything else in that paragraph is right.

   METHOD, and it is reusable: sched1's OUTPUT ORDER is the REVERSE OF ITS
   PICK ORDER, and the pick at each T is the first insn of the `now' list
   unless a `has a greater potential hazard' line names another.  Reading that
   off the parked body's block 3 gives

     0:76 1:17 2:20 3:22 4:27 5:31 6:34 7:24 8:29 9:39 10:36 11:41 12:50
     13:46(THE LOAD) 14:53 15:43 16:48 17:55 18:64 19:657 20:69 21:71 22:658 23:73

   which reproduces h285's own "stores at indices 3, 6, 8 and 11 and uid 50 at
   index 12" independently, so the reconstruction is checked.  `tools/decomp/
   sched.py' prints the trace; the index list has to be built from it.

   (2) RETRACTED, h285's "A SECOND SET ON THE CARRIER DOES NOT MOVE THE LOAD
   AT ALL".  It moves it exactly ONE index, and it is a NECESSARY HALF of the
   fix.  Re-measured cell J1 (`q = *(u8 **)p; D_s56_8002732C = q;' in the
   parked slot, `q' two-set via case 1): 219 w / 12 rows, and in its sched1
   trace the load is `44 (3)' with NO `7f000001' -- the LAUNCH boost IS denied
   -- and its sched1-output index goes 13 -> 12, i.e. it drops BELOW uid 50
   (demand (1) met).  What it does NOT do on its own is drop the load's sched2
   PRIORITY, which is 3 because the `sw %lo(D_800273C0)' is still above it at
   index 11.  One demand of two: that is why a carrier alone looked inert.

   (3) THE SECOND HALF, AND THE BODY.  Priority 1 needs the load above EVERY
   store whose own sched2 priority exceeds 1 -- uid 29 (`sb %lo(D_800273BE)',
   priority 2) and uid 41 (`sw %lo(D_800273C0)', priority 3); uid 22 and uid 34
   are priority 1 and are harmless above it.  So the 2732C LOAD must be written
   above BOTH of those stores while the 2732C STORE stays last, AND some store
   to a global must sit between the two `p + 0' loads or cse collapses them
   (218 words).  The only shape that satisfies all four constraints splits BOTH
   statements -- and `b' must be SINGLE-set, which is the one thing K8 got
   wrong:

       D_800273BC = 1;
       b = p[0x9];
       D_s56_80027328 = 0;
       q = *(u8 **)p;
       D_800273BE = b;
       D_800273C0 = *(u32 *)p;
       D_s56_8002732C = q;
       *(u32 *)(D_800814A8 + 0xF4) = 0;
       *(u8 *)(D_800814A8 + 0x102) = 1;
       *(u8 *)(D_800814A8 + 0xA8) = p[0x8];

   with `u8 b;' declared last and everything else exactly as the park body.
   **219 WORDS / 11 ALIGNED ROWS.**  Rows 24-31, 34, 36, 39, 41-43 and 45-47
   are BYTE-IDENTICAL; the load is at 32 and its store at 40, both on the
   target's own index.  This is K8 minus K8's `b = p[0x8]' reuse: 11 rows
   against K8's 19, so the SECOND SET MUST BE ON THE POINTER CARRIER ONLY.

   (4) THE 11 ROWS, DECOMPOSED -- and the residue is now an ALLOCATION one,
   which is a different and smaller problem than this park has ever had:
     * 8 rows are REGISTER NAMES ($a3/$a0, $a0/$a1, $a1/$v1) in rows 32-44.
       Three of them are one fact: value numbering CROSSES the two `p + 0'
       loads, so the row-32 load feeds the D_800273C0 store and the row-35 load
       feeds the 2732C store, where the target has it the other way round.
     * 1 row is case 1's `move $a1, $a3' where the target has a `nop' -- the
       price of reusing `q'.
     * 2 rows are ONE displacement: `lw %lo(D_800814A8)' at 36 where the
       target has it at 38.

   (5) THE CARRIER'S IDENTITY IS NOW THE WHOLE REMAINING AXIS, and `q' and
   `w8' have COMPLEMENTARY faults.  All five cells are the (3) statement shape
   with only the carrier changed, so every difference below is allocation:

     | carrier (2nd set's home)         | w   | rows | what is wrong        |
     |----------------------------------|-----|------|----------------------|
     | q   (case 1)                     | 219 |  11  | 814A8 `lw' 2 early;  |
     |                                  |     |      | case-1 `move'        |
     | w8  (case 1's inner if)          | 219 |  11  | 814A8 `lw' RIGHT, no |
     |                                  |     |      | `move'; BE `lui'     |
     |                                  |     |      | 31->37; 3 case-1 rows|
     | g2  (case 4)                     | 219 |  13  | as w8 + 5 case-4 rows|
     | t   (case 1, the call result)    | 220 |  13  | costs a word         |
     | x   (the tail)                   | 220 |  24  | costs a word         |

   THE NEXT MOVE: a two-set carrier whose second set is in a block that pays
   nothing, or `q' plus whatever holds the 814A8 `lw' down two slots.  Diagnose
   it in `.lreg'/`.greg', not with more statement spellings.

   (6) POSITION CELLS MEASURED THIS PASS, all with the two-set `q' carrier
   (the park's own position sweep was done with a BOOSTED load and is
   therefore about a different compilation):

     | cell                                              | w   | rows |
     |---------------------------------------------------|-----|------|
     | whole statement (unsplit) at slot 1               | 219 |   7  |
     | load split to slot 1, store last                  | 219 |  12  |
     | load split to slot 2 (before 27328), store last   | 219 |  16  |
     | load split to slot 3 (after 27328), store last    | 218 |  15  |
     | 27328 before BE, load slot 2, store last          | 219 |  13  |
     | (3) above: BE also split, `b' single-set          | 219 |  11  |

   Read the failures, they are informative: slot 1 puts the load at row 28
   (priority 1, LUID too low); slot 2 puts it at row 32 but EXCHANGES the
   D_800273BE and D_s56_80027328 stores; slot 3 lets cse COLLAPSE the two
   `p + 0' loads (218 words); and leaving the BE statement whole after the load
   lands its `lbu' four slots late.  Only splitting BE puts the `lbu' at 28,
   the 27328 store at 30, the load at 32 and the BE store at 34 all at once.

   (7) SO QUALIFY, NOT RETRACT, THE FACT "`D_800273BE = p[0x9]' MUST BE THE
   SECOND STATEMENT OF CASE 0".  Its measurement stands for the UNSPLIT
   statement.  In the (3) shape the statement is SPLIT and its two halves sit
   in slots 1 and 4, which is what the target's own six-slot gap between
   `lbu $v1, 0x9($s1)' (row 28) and `sb $v1, %lo(D_800273BE)' (row 34) was
   telling us all along.

   (8) WHAT I HAVE NOT ESTABLISHED, AS AN ASSUMPTION.  I have not read
   `.lreg'/`.greg' for the (3) body at all -- every claim about rows 32 and 40
   is from `aligndiff', and the attribution of the 8 register rows to
   allocation rather than to a further scheduling fault is an INFERENCE from
   the five carrier cells all sharing one statement shape, not a dump reading.
   I have also not established why value numbering crosses the two `p + 0'
   loads, and I have NOT re-derived the target's sched1 output index for the
   (3) body.

   ==== THE PERMUTER HAS BEEN SPENT ON THIS PARK, 2026-11-25. NEGATIVE.
   32 minutes, 205,805 iterations, 8 jobs, seeded from this body:
   `base = 60 -> best = 60, found = none'. NOT ONE improving candidate in
   200,000 tries.

   That corroborates this park's own finding rather than contradicting it.
   The header already records a position sweep of the offending statement
   across all five slots with a FLAT minimum at 2, and the permuter -- which
   permutes statements, splits and merges locals and varies types -- could not
   better it either. So the two remaining rows are NOT reachable by any local
   source permutation, and the next person should not spend another sweep on
   the statement's position.

   What that leaves is the one thing neither a sweep nor the permuter can
   reach: the target holds $a0 from row 32 to the store at row 40, five slots
   earlier than any spelling puts it. That is a register-lifetime question, so
   the next move is `-da' on this body to see which allocno wins $a0 in the
   target's ordering, not another spelling.
   PARKED at 219 words / 6 differing (ovlverify) / 2 ALIGNED (agent h179,
   batch 35).  dngfam: one-member family.

   ==== `-da' HAS NOW BEEN RUN, 2026-11-25 (agent h207, batch 35).  IT IS NOT
   AN ALLOCATION QUESTION; THE BARRIER IS A MEMORY DEPENDENCE ON THE `sb' TO
   D_800273BE; AND ONE ROW OF THE TABLE BELOW WAS MEASURING NOTHING FOR A
   REASON WORTH KNOWING.  See THE `-da' RESULT at the end of this header; the
   body and every other figure are unchanged.

   *** THE TABLE, RESOLVED.  jtbl_s56_80024008, 5 words = 5 cases + 0 pad,
   dispatch bound 5, 5 distinct targets.  MINVAL IS 0: the dispatch is
   `lh $v1, 0xA($s1)' / `sltiu $v0, $v1, 0x5' with NO subtraction, so entry k
   is case k.  THERE IS NO DEFAULT AMONG THE ENTRIES -- the range check's
   `beqz $v0, .Ls56_80024290' goes to the function's COMMON TAIL, which is not
   any entry's address.  So all five arms are real and written out:

       entry 0  .Ls56_8002407C   case 0   seeds the bank state, zeroes
                                          D_800274DC and calls
                                          func_s56_80025AD8 -- FALLS THROUGH
       entry 1  .Ls56_80024184   case 1   spawns func_s56_8002453C, breaks
       entry 2  .Ls56_800241E0   case 2   counts +0x1C down, calls
                                          func_800A56E0(0x300) -- FALLS THROUGH
       entry 3  .Ls56_80024214   case 3   waits on D_800273BC, calls
                                          func_s56_80025C8C, breaks
       entry 4  .Ls56_80024244   case 4   waits on D_80027330, retires the
                                          actor, breaks

   Case 0 falls through into case 1 and case 2 falls through into case 3 (case
   2's fall-through is CONDITIONAL -- `if (n >= 0) break;' first), so the arms
   are written in ascending source order 0,1,2,3,4 and NO `default:' label.
   Arms 1 and 3 both end with the `*(s16 *)(p + 0xA) += 1' bump and jump2
   cross-joins them into the target's shared .Ls56_80024230; writing it out in
   both places is what produces that.  `.Ls56_80024290' and `.Ls56_80024294'
   are ONE tail -- the difference is only that reorg duplicated the
   `lui $a0, %hi(D_80027398)' into the delay slots of the paths that reach the
   second label.  Measured with the arms as above; the arms are NOT
   cross-joinable with each other, so ovlverify's clean rows ARE evidence
   about their order here. ***

   THE RESIDUE -- 2 aligned rows, one load's slot:
       target row 32   lw $a0, 0x0($s1)     (the value for D_s56_8002732C)
       candidate       the same load at row 37
   Everything else is byte-identical, including both nested loops, all five
   arms, the tail's 49 func_s56_80026064 calls and the epilogue.  The target
   hoists that load five slots earlier, holding $a0 from row 32 to the store
   at row 40; the candidate holds it from 37.  Both blocks are dense (no nops
   either side), so this is a pure `rank_for_schedule' choice on a load that
   is ready from the top of the block.  Twelve spellings left it at exactly
   these 2 rows -- see the table.

   MEASURED TABLE (all at 219 candidate words; aligndiff rows):

   FACTS THAT HOLD (each one priced by removing it from the kept body):
   * `D_800274DC' IS AN ARRAY REF IN THE ZEROING LOOP (`D_800274DC[j][i] =
     NULL') AND A ROW POINTER IN NEITHER.  With a `row' pointer local bumped
     by 8, `j' has no use left but the exit test, `check_dbra_loop' REVERSES
     the outer loop (`li 6' / `addiu -1' / `bgez' where the target has
     `addiu +1' / `slti 7' / `bnez'), and that is 36 rows.  Keeping `j' in the
     address blocks the reversal.
   * THE TAIL LOOP IS ALSO AN ARRAY REF (`func_s56_80026064((u8 *)w,
     D_800274DC[j][i])').  With a row pointer the loop-invariant `0x10' that
     feeds `w[2] = w[3] = 0x10' is hoisted one slot LATER than the giv's init,
     because a for-init is emitted before loop.c's invariant hoist while a
     giv's init is emitted after it: 2 rows.  (Same mechanism as
     func_s56_80025C8C's `row[i]' fact, with the sign of the conclusion
     reversed because there the cursor was the giv.)
   * THE func_s56_80025AD8 ARGUMENTS MUST GO THROUGH `s32' LOCALS.  Written
     inline the two `D_8006CCD8'/`D_8006CCE8' halfword reads come out `lhu'
     where the target has `lh' -- the call narrows to the callee's `s16'
     parameter, convert.c distributes the truncation into the sum and the
     high half stops mattering, so combine drops the sign extension.  An
     `s32' local keeps the sum in `int': 28 rows.
   * AND THE `(x >> 8) & 0xE' INDEX MUST BE INLINED IN BOTH ARGUMENTS, not
     hoisted into a local.  As a local `k' the D_800E3D7C load is the first
     thing in its statement and the scheduler lifts it above the
     `D_800273A8 = 0' store and ahead of `D_80082E80[0x24]': 6 rows.  Inlined,
     the first operand of each argument is the `lbu' and the order is the
     target's.
   * `func_s56_80025AD8' TAKES TWO `s16' PARAMETERS, not `u16': the call sites
     here are `sll 16'/`sra 16' sign extensions, where a `u16' parameter would
     be `andi 0xFFFF'.  **This contradicts the signature in
     docs/dng-parks/func_s56_80025AD8.c, which was derived from the callee's
     own spill reloads; the callee's `lhu' reload is explicable with an `s16'
     parameter (only the low half of `x - 3' matters) but the caller's sign
     extension is not explicable with `u16', so s16 wins and that park's
     prototype should be changed.**
     RESOLVED 2026-11-25 -- NOTHING TO DO: docs/dng-parks/func_s56_80025AD8.c
     already declares `void func_s56_80025AD8(s16 x, s16 y)' and contains no
     `u16' spelling at all, so this note is stale and would send the next
     reader chasing a fix already made.  The reasoning above is confirmed
     from both listings: the caller does `sra $a0, $a0, 16' and
     `sll $a1, $a1, 16' -- sign extensions on BOTH argument registers, where
     a `u16' parameter would give `andi 0xFFFF' -- and the callee's
     `sh $a0, 0x10($sp)' halfword spill is explicable under either sign and
     therefore carries no information.  The asymmetry is the whole argument:
     prefer the side whose instruction CANNOT be explained by the other
     reading.
   * CASE 4's D_80027330 TEST READS IT SIGNED, AS `*(s16 *)&D_80027330'.
     The unit declares `extern u16 D_80027330;' (three landed bodies do
     `D_80027330 += 1' off it and must keep it), and `D_80027330 == 0' or
     `(s16)D_80027330 == 0' both give `lhu' where the target has `lh': 1 row.
     The plain-cast read of the symbol's address is the only spelling that
     reaches `lh' without changing the declaration.
   * CASE 1 READS D_800814A8 THROUGH A POINTER LOCAL (`w8 = (u8 *)D_800814A8;'
     ahead of the two stores) WHILE CASE 0 READS IT DIRECTLY THREE TIMES.
     Direct in case 1, the `lui'/`lw' pair has a higher LUID than the
     `*(s16 *)(p + 0x1C) = 0x10' store, nothing is left to cover the `lw's
     delay slot and the body is 220 WORDS with an extra `nop': 7 rows and a
     word.  Splitting the +0xA6 read-modify-write around the 0x1C store as
     well is 25 differing, so the pointer local is the whole fact.
   * `D_800273BE = p[0x9]' MUST BE THE SECOND STATEMENT OF CASE 0, between
     `D_800273BC = 1' and `D_s56_80027328 = 0'.  Third (after the 80027328
     store) its `lbu' lands three slots late: 2 rows.
   * CASE 4's D_80083460 COUNTER BUMP IS SPLIT around the +0xC store
     (`c = *(u16 *)(g2 + 0xA); *(u32 *)(g2 + 0xC) = 0;
     *(s16 *)(g2 + 0xA) = c - 1;') and reached through ITS OWN pointer local,
     separate from the one used for D_80027374 in the tail.  Sharing one local
     between the two splits the `lui'/`addiu' pair across two registers where
     the target ties them.
   * `g = &D_80083160' is a pointer local used only by the last two stores
     (`x[0x8] = (g->unk_04 & 0x1F) + 0x80; x[0x9] = g->unk_04 & 0x1F;' off a
     second local `x = D_80027374').

   NOT MEASURABLE / FREE, measured:
   * the position of `D_s56_8002732C = *(u8 **)p' among case 0's five opening
     stores: slots 3 and 4 are both 2 rows, slots 0, 1 and 2 are 5-6 rows, so
     the curve has a flat minimum and the statement order is not the cause.
   * `*(u32 *)&D_s56_8002732C = *(u32 *)p' and `((u8 *)D_800814A8)[0xA8]' are
     each bit-identical to the kept spelling (2 rows), so the store width does
     not move the residue.  `((u32 *)D_800814A8)[0x3D]' for the +0xF4 store is
     16 rows -- worse.
     *** QUALIFIED 2026-11-25: the `((u8 **)p)[0]' row that used to sit here
     is a true NOT-MEASURABLE, and the clause "so MEM_IN_STRUCT_P on those
     references does not move the residue" that it carried is FALSE.  That
     subscript does not set the flag, for a reason that matters wherever this
     project reaches for the subscript escape -- see (3) below.  The flag was
     then set by a different spelling and measured properly. ***
   * reordering case 0's two `*(u32 *)p' reads: free (2 rows either way), and
     CONFIRMED 2026-11-25 by compiling both standalone: the two emitted
     streams are a MIRROR IMAGE of each other, identical instruction for
     instruction with only the two `%hi'/`%lo' symbols and the two
     destination registers exchanged.  The two statements are provably
     symmetric, so that row carries no information either.
   * a local holding `*(u8 **)p' for the D_s56_8002732C store: 15-17 rows,
     worse -- the target genuinely loads p + 0 twice.

   ==== THE `-da' RESULT, 2026-11-25 (agent h207).  Probe: this body plus the
   DECLARATIONS below, compiled standalone with
   `tools/cdkgcc -O2 -G0 -DPERMUTER -da -S', which reproduces the parked
   candidate's case-0 opening instruction for instruction.

   (1) IT IS NOT AN ALLOCATION QUESTION.  sched1 runs BEFORE local-alloc, so
   the slot is settled in `.sched', not in `.lreg'/`.greg'.  The block is
   `basic block number 3', 24 insns, `total time = 24' -- one insn per cycle,
   no stalls -- and the register is $a0 in BOTH streams, so "which allocno
   wins $a0" is the wrong question; only the issue slot differs.

   (2) THE BARRIER IS A MEMORY DEPENDENCE, AND IT IS THE `sb' TO D_800273BE,
   NOT THE `sw' TO D_800273C0.  Read the target again: the hoisted
   `lw $a0, 0x0($s1)' sits ABOVE `sb $v1, %lo(D_800273BE)($v0)' as well as
   above the D_800273C0 store.  `true_dependence' (sched.c; its `mem' is the
   store and its `x' the load) conflicts a fixed-address store with a
   pseudo-based load through `memrefs_conflict_p' unless one of its two
   escape clauses fires, and the only one that can here needs
   `MEM_IN_STRUCT_P (x) && rtx_addr_varies_p (x) && GET_MODE (x) != QImode'
   on the LOAD together with `! MEM_IN_STRUCT_P (mem) && ! rtx_addr_varies_p
   (mem)' on the store.  A plain cast off `p' fails the first conjunct, so the
   parked candidate's load is PINNED below that `sb' by a real edge -- no
   scheduling choice can move it, which is why twelve spellings and 205,805
   permuter candidates all stopped at the same 2 rows.

   (3) **THE SUBSCRIPT ESCAPE FOR `MEM_IN_STRUCT_P' IS UNAVAILABLE AT A ZERO
   NET DISPLACEMENT, AND THAT IS WHY THE `((u8 **)p)[0]' ROW MEASURED
   NOTHING.**  docs/matching-levers.md's entry "CORRECTION: `MEM_IN_STRUCT_P'
   NEEDS A `PLUS_EXPR' ON TOP, NOT A STRUCT" is right that expand_expr's
   INDIRECT_REF arm sets the flag when the TOP NODE of the address tree is a
   PLUS_EXPR, and right that `((T *)p)[k]' is normally the way to get one.
   But `fold' runs on that tree first, so at displacement 0 there is no
   subscript spelling that keeps the PLUS: `((u8 **)p)[0]' folds `PLUS(p, 0)'
   away and `((u8 **)(p - 0x4))[1]' reassociates `(p - 4) + 4' back to `p',
   leaving the cast's NOP_EXPR on top in both cases.  Measured on the `.sched'
   dump of this block (ref_counts of insns 22 / 29 / 34 / 39, and the block's
   longest path):

       `*(u8 **)p'                      7 / 6 / 6 / 5, path 5   flag CLEAR
       `((u8 **)p)[0]'                  7 / 6 / 6 / 5, path 5   flag CLEAR
       `((u8 **)(p - 0x4))[1]'          7 / 6 / 6 / 5, path 5   flag CLEAR
       `((UnkSlot *)p)->unk_00'         6 / 5 / 5 / 4, path 4   flag SET

   The only route to the flag at offset 0 is a COMPONENT_REF, whose own arm of
   expand_expr sets it unconditionally (or an AGGREGATE_TYPE_P load).  The
   `UnkSlot' above is a PROBE for the flag, not a claim about `p'.

   (4) AND WITH THE EDGE GONE, THE SCHEDULE STILL DOES NOT FOLLOW -- so the
   direction is closed rather than open.  Two orders measured with the
   COMPONENT_REF load:
     * as the FIFTH statement (the parked order): the two p + 0 loads COLLAPSE
       into one `lw' plus a `move', so the body loses a load the target has --
       worse.
     * as the FOURTH statement, with the D_800273C0 store after it: both loads
       survive, but the emitted stream is BYTE-IDENTICAL to the plain
       mirror-image swap and the load is STILL below the `sb'.
   Removing the edge SHORTENS this load's chain (path 5 -> 4), and in a
   backward scheduler a shorter chain is scheduled sooner and therefore
   emitted LATER.  The load feeds only the 2732C store, so its INSN_PRIORITY
   is 2 against competitors at 1-4, and it loses ready-list ties for eight
   cycles in the target and three in the candidate.  **DO NOT re-measure
   MEM_IN_STRUCT_P on this load, and do not re-measure the statement swap.**

   ==== THE h229 RESULT, 2026-11-26.  THE SIXTH-STATEMENT AXIS WAS THE RIGHT
   ONE, AND (2) ABOVE IS REFUTED: THE LOAD IS NOT PINNED.  Rows 28 to 40 can
   be made INDEX-EXACT against the target.  Read this before the list below,
   most of which is now spent.

   WHAT IS REFUTED.  (2) concludes "the parked candidate's load is PINNED
   below that `sb' by a real edge -- no scheduling choice can move it".  The
   edge is real, but it exists only because the `sb' to D_800273BE PRECEDES
   the load IN THE INSN CHAIN, and that is a property of the SOURCE, not of
   the body.  The target's own listing says so and nobody read it that way:

     row 28  lbu $v1, 0x9($s1)                  the p[0x9] value
     row 32  lw  $a0, 0x0($s1)                  the 2732C value
     row 33  lui $a1, %hi(D_800814A8)
     row 34  sb  $v1, %lo(D_800273BE)($v0)      its store -- SIX slots later
     row 35  lw  $v1, 0x0($s1)                  the D_800273C0 value
     row 38  lw  $v1, %lo(D_800814A8)($a1)
     row 40  sw  $a0, %lo(D_s56_8002732C)($v0)  EIGHT slots after its load

   So in the target BOTH p-relative loads sit far from their stores, and the
   `sb' sits BETWEEN the 2732C load and the D_800273C0 load.  A load six or
   eight slots from its store is not the shape a single statement produces --
   it is the shape of a CARRIER LOCAL, and of a carrier whose pseudo has more
   than one set, because `adjust_priority' -> `birthing_insn_p' in sched.c
   gives a `(set (reg) (mem))' LAUNCH_PRIORITY (0x7f000001, sched.c:189) and
   drags it down to its consumer whenever `reg_n_sets[dest] == 1'.  That is
   the mechanism closed out on docs/dng-parks/func_s27_8002443C.c the same
   day, and it is why every single-set spelling of these statements put the
   load adjacent to its store.

   MEASURED, all at 219 words, aligndiff rows:

   | cell                                                        | rows |
   |-------------------------------------------------------------|------|
   | the parked body                                             |   2  |
   | K1  `D_800273C0' through its own `u32 raw' (a 6th statement) |   2  |
   | J1  the p+0 value through `q' (2 sets, via case 1)           |  12  |
   | K2  `D_800273BE = p[0x9]' moved to slot 4                    |   8  |
   | K3  `D_800273BE = p[0x9]' moved to slot 5 (last)             |   5  |
   | K4  p[0x9] through `j' (2 sets, but a loop counter)          |  20  |
   | K5  p[0x9] through a `u8 b' used AGAIN for p[0x8]            |  13  |
   | K6  K5 + the `D_800273BE = b' store after the two p+0 reads  |  20  |
   | K7  K6 + the two p+0 statements swapped                      |  17  |
   | K8  K7 + the 2732C value ALSO through `q'                    |  19  |

   K1 IS THE ANSWER TO THE SIXTH-STATEMENT QUESTION IN THE ABSTRACT: a sixth
   statement in that block is FREE (2 rows, bit-identical) rather than
   harmful, so the axis was open, not costly.

   AND K8 IS THE RESULT THAT MATTERS.  Its rows 28, 32, 33, 34, 35, 38 and 40
   ALL LAND ON THE TARGET'S OWN INDICES and every difference in that span is
   an `R' -- a register name -- with no `+'/`-' displacement anywhere between
   28 and 40.  The two-row slot residue this park is about IS GONE.  K8's 19
   rows are a DIFFERENT residue: register names in that span, plus a
   displacement that starts at row 41 (an extra `lui' at 41 and the
   D_800274DC `lui' / D_800814A8 `lw' at 43/44 absent).

   K8, exactly -- case 0's opening, with `u8 b' declared last and `q' reused:

       D_800273BC = 1;
       b = p[0x9];
       D_s56_80027328 = 0;
       q = *(u8 **)p;
       D_800273BE = b;
       D_800273C0 = *(u32 *)p;
       D_s56_8002732C = q;
       *(u32 *)(D_800814A8 + 0xF4) = 0;
       *(u8 *)(D_800814A8 + 0x102) = 1;
       b = p[0x8];
       *(u8 *)(D_800814A8 + 0xA8) = b;

   Both carriers get a second set and so escape the launch boost: `b' from the
   p[0x8] store later in case 0, `q' from `q = *(u8 **)p' in case 1.  A
   single-set carrier does not work -- that is the whole point -- and neither
   does a two-set carrier that is a loop counter (K4, 20 rows) or a bare
   statement move (K2/K3).

   THE PARK BODY IS LEFT AS IT WAS, because 2 rows is still the lower score
   and the contract says keep the best measured.  THAT IS A SCORE, NOT A
   VERDICT: the levers file's own warning applies here in reverse -- a low
   row count is not evidence the structure is right, and this park's 2 rows
   are a structurally unreachable stream while K8's 19 are register names on
   a structurally exact one.  **Start from K8, not from the park body.**

   WHAT TO TRY NEXT, in this order:
   * FROM K8: the span 28-40 is index-exact, so the remaining question there
     is purely which pseudo gets which hard register, and the row-41-to-44
     displacement is a separate and smaller problem than this park ever had.
     Diagnose the registers with `.lreg'/`.greg', not with more spellings of
     the statements, and do not re-run any cell in the table above.
   * The load must lose MORE ready-list ties, which means some OTHER chain in
     the block must get LONGER -- not this statement's shorter.  The
     candidates are the three D_800814A8 reads and the
     `*(u8 *)(D_800814A8 + 0x102) = 1' store, which shares its `li 1' with
     `D_800273BC = 1' and gives $a2 a live range across the whole block.  Read
     `rank_for_schedule's tie-break in sched.c for what separates two
     priority-2 insns before writing any C.
   * The park assumes the five opening statements are exactly these five, in
     case 0, with nothing else between.  A SIXTH statement in that block --
     anything that lengthens a competing chain -- has never been tried, and it
     is the one axis both the position sweep and the permuter miss, because
     both permute a FIXED STATEMENT SET.
   * NOT worth another pass: the statement swap, the statement position sweep,
     MEM_IN_STRUCT_P on either p + 0 read, a local for either value, the store
     widths, or the permuter.

   ==== THE h285 RESULT, 2026-11-26.  STILL 219 WORDS / 2 ALIGNED.  THE PASS
   EVERY SECTION ABOVE REASONS ABOUT IS THE WRONG ONE, AND THE SLOT IS NOT A
   TIE AT ALL -- IT IS A PRIORITY, SET BY A MEMORY DEPENDENCE THAT CANNOT BE
   REMOVED.  Read this before (2), (3), (4) or the h229 result; it replaces
   their mechanism, not their measurements.

   USE `tools/decomp/sched.py' FOR ANY OF THIS.  Everything below was read out
   of `tools/cdkgcc ... -dR -S' by hand before I found that tool; it collects
   both scheduler dumps and maps an insn number back to an instruction.

   (1) sched1 IS NOT THE DECIDING PASS.  `birthing_insn_p' (sched.c:2513)
   opens with `if (reload_completed == 1) return 0;' and `adjust_priority' is
   wrapped in `if (reload_completed == 0)'.  sched2 runs AFTER register
   allocation and is the pass that emits the final order, so IN sched2 THERE
   IS NO LAUNCH BOOST AT ALL.  sched1's boost still matters, but only
   indirectly: it fixes sched1's OUTPUT ORDER, which is what sched2 reads as
   INSN_LUID.  Any claim of the form "the boost put this insn at word N" is a
   claim about LUIDs, not about the slot.

   (2) EVERY WORD OF CASE 0'S OPENING MAPS TO A sched2 PICK.  `-dR' on this
   body plus the DECLARATIONS below gives `basic block number 3', 24 insns,
   and the pick order T-1..T-24 reversed is rows 24..47 exactly:

       76 17 20 22 27 31 34 24 50 29 39 36 41 46 53 43 48 55 64 657 69 71
       658 73

   `uid 46' IS THE LOAD (`(set (reg:SI 107) (mem:SI (reg/v:SI 80)))'), and it
   sits at index 13 = row 37.  The target wants it at index 8 = row 32.

   (3) ITS SLOT IS A PRIORITY, NOT A TIE-BREAK.  sched2 prints
   `insn[46]: priority = 3, ref_count = 5'.  The five dependents are its own
   store (48) plus anti-dependences to the three later stores (55, 64, 73).
   The priority is 3 because `sw %lo(D_800273C0)' -- insn 41, priority 3 --
   PRECEDES it in the chain and `true_dependence' conflicts them.  It is
   therefore picked at T-11 on priority alone:

       ;; ready list at T-11: 46 (3) 76 (1) 50 (1), now 46 50 76

   against two priority-1 insns it would lose to on LUID.  To be emitted at
   row 32 it must be picked at T-16 instead, which needs priority <= 1 AND a
   sched1-output LUID above uid 50's (`lui %hi(D_800814A8)', index 12).

   (4) THE ESCAPE CLAUSE (2) ABOVE RELIES ON CANNOT FIRE AGAINST ANY STORE IN
   THIS BLOCK, AND THE REASON GENERALISES TO THE WHOLE PROJECT.
   `true_dependence's second escape needs
   `! MEM_IN_STRUCT_P (mem) && ! rtx_addr_varies_p (mem)' on the STORE.  Every
   store here is to an out-of-$gp global, so its address is
   `(lo_sum (reg:SI <pseudo>) (symbol_ref ...))' -- and `rtx_addr_varies_p'
   walks that tree and returns 1 for the pseudo.  **No store to a %hi/%lo
   global can ever be on the clean side of that escape, whatever the load
   looks like.**  MEASURED, not merely read: with
   `D_s56_8002732C = (u8 *)((UnkSlot *)p)->unk_00;' the load emits as
   `(mem/s:SI (reg/v:SI 80))' -- MEM_IN_STRUCT_P SET, mode SI, address varies,
   every conjunct on the LOAD side satisfied -- and its sched2 priority is
   STILL 3 and the stream is byte-identical.  That is the direct test (3) and
   (4) above never ran, and it is why "do not re-measure MEM_IN_STRUCT_P on
   this load" was right for the wrong reason.

   (5) `const' IS NOT AN EXIT EITHER.  `true_dependence' returns 0 outright on
   `RTX_UNCHANGING_P (x) && ! RTX_UNCHANGING_P (mem)', which would kill this
   edge.  But expr.c's INDIRECT_REF arm sets
   `RTX_UNCHANGING_P (temp) = TREE_READONLY (exp) & TREE_STATIC (exp);' and an
   INDIRECT_REF is NEVER TREE_STATIC.  Measured: `*(u8 *const *)p' emits a
   plain `(mem:SI ...)' with no `/u' flag and reads 2 rows, unchanged.  A
   `const' on a cast dereference buys nothing in this compiler -- for aliasing
   or for anything else that reads that flag.

   MEASURED THIS PASS, all 219 words unless stated, aligndiff rows:

   | cell                                                      | rows      |
   |-----------------------------------------------------------|-----------|
   | the parked body                                           |     2     |
   | `((UnkSlot *)p)->unk_00' at slot 5                        |     7     |
   | ... at slot 4 (before the D_800273C0 statement)           |     2     |
   | `*(u8 *const *)p' at slots 0,1,2,3,4                      | 9,9,8,2,2 |
   | `const' on the OTHER p+0 read instead / on both           |   2 / 2   |
   | carrier local `z', PLAIN cast, load hoisted to slot 0..4   | 9,10,10,  |
   |                                                           | 218w/6, 2 |
   | ... same, `z' given a SECOND set by reusing it for         | 18,18,20, |
   |     `(u8 *)D_800814A8' ahead of the +0xA8 store            | 218w/21,16|
   | COMPONENT_REF carrier, load hoisted to slot 0..4           | 6,6,6,    |
   |                                                           | 218w/4, 7 |
   | ... same with the two-set `z'                              | 17,17,20, |
   |                                                           | 218w/21,16|
   | `z' two-set, 2732C store moved after the +0x102 store      |    21     |
   | `z' two-set, ONE load serving all three D_800814A8 reads   |  218w/20  |
   | reusing the EXISTING case-1 `w8' for both case-0 roles      |    19     |

   TWO THINGS WORTH KEEPING FROM THAT TABLE.

   * A SECOND SET ON THE CARRIER DOES NOT MOVE THE LOAD AT ALL.  `z' with two
     sets leaves it at row 37 -- exactly where the one-set cse temp leaves it.
     So the h229 section's reading of K8 is wrong: whatever K8 bought, it was
     not the set count defeating a boost, because sched2 has no boost and the
     priority is unchanged.
   * "HOIST THE LOAD" AND "SET THE FLAG" ARE MUTUALLY EXCLUSIVE HERE.  A
     COMPONENT_REF carrier whose load is hoisted above the stores COLLAPSES
     the two p + 0 reads (218 words, a `move' where the target has an `lw'),
     because cse spares a MEM_IN_STRUCT_P varying load from invalidation by
     those same stores.  The target genuinely loads p + 0 twice, so any
     spelling that wins the dependence loses the second load.

   WHAT IS LEFT, STATED EXACTLY.  The load needs sched2 priority 1 -- i.e. NO
   store before it in SCHED1'S OUTPUT -- together with a sched1-output LUID
   above uid 50's.  sched1's output has stores at its indices 3, 6, 8 and 11
   and uid 50 at index 12, so the two demands cannot both be met by moving
   this statement, with or without a carrier.  What would have to change is
   WHICH INSNS sched1 EMITS BEFORE ITS OWN INDEX 12 -- that is the only axis
   left, and it is a question about the OTHER four statements, not this one.
   Do not spend another sweep on this statement's position, on
   MEM_IN_STRUCT_P, on `const', or on a carrier's set count: all four are now
   measured rather than argued.

   DECLARATIONS
   typedef struct UnkDng2401CHead
   {
       u8 *unk_00;
   } UnkDng2401CHead;
   extern u32 D_s56_80027328;
   extern u8 D_800273BE;
   extern u32 D_800273C0;
   extern u32 D_800273A8;
   extern u8 D_80027398[];
   extern u8 D_80027374[];
   extern u8 D_80082E80[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern u8 *D_800E3D7C;
   extern u8 *D_s56_8002732C;
   extern u8 *D_800274DC[][8];
   extern s16 D_800273BC;
   extern u16 D_80027330;
   s32 func_800A56E0(s32);
   void func_800B835C(u8 *, s32 *, s32, s32);
   void func_s56_80025AD8(s16, s16);
   void func_s56_80025C8C(void);
   u8 *func_s56_8002453C(u8 *, u8 *);
   void func_s56_80026064(u8 *, u8 *);
   END DECLARATIONS
*/
void func_s56_8002401C(u8 *p)
{
    Unk80083160 *g = &D_80083160;
    u8 *q;
    u8 *z;
    u8 *t;
    u8 *x;
    u8 *w8;
    u8 *g2;
    s32 i;
    s32 j;
    s32 ax;
    s32 az;
    s16 n;
    u16 c;
    s16 w[4];
    u8 b;
    u8 b8;

    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        D_800273BC = 1;
        b = p[0x9];
        D_s56_80027328 = 0;
        z = *(u8 **)p;
        D_800273BE = b;
        D_800273C0 = (u32)((UnkDng2401CHead *)p)->unk_00;
        D_s56_8002732C = z;
        *(u32 *)(D_800814A8 + 0xF4) = 0;
        *(u8 *)(D_800814A8 + 0x102) = 1;
        b8 = p[0x8];
        *(u8 *)(D_800814A8 + 0xA8) = b8;
        for (j = 0; j < 7; j++)
        {
            for (i = 6; i >= 0; i--)
            {
                D_800274DC[j][i] = NULL;
            }
        }
        D_800273A8 = 0;
        ax = D_80082E80[0x24] +
             (*(s16 *)((u8 *)D_8006CCD8 + ((*(u16 *)(D_800E3D7C + 0x2A) >> 8) & 0xE))
              << 2);
        az = D_80082E80[0x25] +
             (*(s16 *)((u8 *)D_8006CCE8 + ((*(u16 *)(D_800E3D7C + 0x2A) >> 8) & 0xE))
              << 2);
        func_s56_80025AD8(ax, az);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) != 0)
        {
            q = *(u8 **)p;
            t = func_s56_8002453C(*(u8 **)(q - 0x18), q);
            *(u32 *)(p + 0xC) = (u32)t;
            if (t != NULL)
            {
                w8 = (u8 *)D_800814A8;
                *(s16 *)(p + 0x1C) = 0x10;
                *(u16 *)(w8 + 0xA6) -= 1;
                *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            }
        }
        break;
    case 2:
        n = *(u16 *)(p + 0x1C) - 1;
        *(s16 *)(p + 0x1C) = n;
        if (n >= 0)
        {
            break;
        }
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
    case 3:
        if (D_800273BC == 0)
        {
            func_s56_80025C8C();
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 4:
        if (*(s16 *)&D_80027330 == 0)
        {
            g2 = (u8 *)&D_80083460;
            c = *(u16 *)(g2 + 0xA);
            *(u32 *)(g2 + 0xC) = 0;
            *(s16 *)(g2 + 0xA) = c - 1;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
    w[0] = 0x340;
    w[1] = 0x180;
    w[2] = 0x70;
    w[3] = 0x70;
    func_800B835C(D_80027398, (s32 *)w, 0, 2);
    for (j = 0; j < 7; j++)
    {
        for (i = 0; i < 7; i++)
        {
            w[0] = 0x340 + i * 0x10;
            w[1] = 0x180 + j * 0x10;
            w[2] = 0x10;
            w[3] = 0x10;
            func_s56_80026064((u8 *)w, D_800274DC[j][i]);
        }
    }
    D_80027330 = 0;
    x = D_80027374;
    x[0x8] = (g->unk_04 & 0x1F) + 0x80;
    x[0x9] = g->unk_04 & 0x1F;
}
