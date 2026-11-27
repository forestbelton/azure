/* func_s56_80025AD8 -- ovl_dng_s56, 109 words.

   ==== THE agent-h336 RESULT, 2026-11-27.  PARK BODY UNCHANGED AT 109 / 7.
   **h326'S NAMED UNTOUCHED AXIS -- `e' ITSELF -- IS NOW VARIED IN ALL THREE
   DIRECTIONS AND ALL THREE ARE NEGATIVE.  AND THE PARK'S OWN OPEN STRUCTURAL
   QUESTION IS NOT MERELY UNANSWERED, IT IS IMPOSSIBLE: loop.c's MOVABLE TEST
   MAKES "LOCAL TO THE JOIN BLOCK" AND "NOT HOISTED" MUTUALLY EXCLUSIVE.**
   Four cells, all negative; the park body and the two-arm cell both reproduce.

   (1) FOUR CELLS.

   | cell                                                       | w   | rows |
   |------------------------------------------------------------|-----|------|
   | the park body                                              | 109 |  7   |
   | the two-arm `tbl' cell (h311's), reproduced again           | 109 |  10  |
   | two-arm cell + `do { } while (0)' round the store           | 109 |  10  |
   | the store DUPLICATED into both arms, single-set `tbl',       |     |      |
   |   no `e' at all                                            | 110 |  68  |
   | ... the same + the two-arm `tbl'                            | 120 |  92  |
   | `tbl =' as its own statement in the JOIN BLOCK, between     |     |      |
   |   the if/else and the store                                | 109 |  7   |

   * **THE REFERENCE BUMP ON `e' IS INERT ON TOP OF THE TWO-ARM CELL, AND IT IS
     THE SAME 10 ROWS, not merely the same count** -- the first rows printed are
     identical (row 60 `beqz', row 61 `move a1,zero' where the target has a
     `nop').  h326's device sweep was run on the 7-row body; this is the
     conjunction with h311's cell, which the one-at-a-time rule says to try, and
     it buys nothing.
   * **"WHETHER DUPLICATING THE STORE INTO BOTH ARMS STOPS `e' BEING A GLOBAL
     ALLOCNO" IS ANSWERED: IT DOES, AND IT COSTS THE FRAME.**  With no `e' the
     address computation is duplicated, `jump2' does NOT cross-join the two
     stores (their values differ), the frame grows from -0x40 to -0x48 and then
     to -0x50, an extra callee-saved register is saved and the prologue rotates
     from ROW 0.  That is the same failure shape as h326's 2-D array-ref cell.
     **So `e' must exist as a value, and that is now three independent cells
     saying so.**
   * THE JOIN-BLOCK CELL IS **BYTE-IDENTICAL** to the park body (109 / 7, same
     rows).  Its value is the reason, below.

   (2) WHY EVERY "MAKE THE BASE NOT A SINGLE-SET INVARIANT" CELL IN THIS PARK
   FAILS BY ONE CLAUSE, AND WHY THE TWO-ARM CELL IS THE ONLY SHAPE THAT WORKS.
   `scan_loop' (loop.c:787-800) admits a SET as a movable if ANY of three hold:

       (1) ! maybe_never && ! loop_reg_used_before_p (...)
       (2) ! REG_USERVAR_P (SET_DEST) && ! REG_LOOP_TEST_P (SET_DEST)
       (3) reg_in_basic_block_p (p, SET_DEST)

   For `tbl = (u8 *)D_800274DC;' in the JOIN BLOCK: (1) fails, because
   `maybe_never' is already 1 -- loop.c:1029 sets it at the first conditional
   jump in the body and BOTH gates precede the store; (2) fails, because `tbl'
   is a declared C variable and so carries `REG_USERVAR_P'; but **(3) HOLDS --
   the set and the use are both in the join block** -- so it is a movable and
   `move_movables' hoists it straight back out.  Byte-identical, as measured.
   The two-arm cell works on fault (A) for exactly one reason: putting the sets
   in the ARMS and the use in the JOIN BLOCK is what breaks (3).  h326's 2-D
   array-ref cell fails on (2) instead, because an array ref's base is a
   compiler temp, not a user variable -- which is why that one is hoisted out of
   BOTH loops.

   **SO THE PARK'S OWN OPEN STRUCTURAL QUESTION IS RETRACTED AS POSED.**  The
   old header asks for "anything that would make the base local to the join
   block while keeping it a real pseudo", and calls its five inert cells
   attempts at it.  Local to the join block IS clause (3); clause (3) holding IS
   being hoisted.  **The two requirements are not independent -- they are the
   same clause read twice** -- which is also why fixing fault (A) always costs
   `e' its register: a pseudo that satisfies !(1) && !(2) && !(3) is live across
   a block edge, i.e. a GLOBAL allocno by construction.

   (3) WHAT MY SWEEP HELD CONSTANT.  The gate shape, the two loop counters,
   `m', `row', the parameter widths, and the number of TERMS in the address.  I
   varied `e''s existence (both polarities), the base's set POSITION (the join
   block), and the reference bump in conjunction with the two-arm cell.  I did
   NOT vary `e''s declared TYPE -- the third item on h326's list -- and I did
   not try anything that makes the base a COMPILER TEMP.

   (4) WHERE I JUDGE IT, AND WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE WRONG.
   By (2) the target's base must satisfy !(1) && !(2) && !(3), and the only
   source shape reaching that is the two-arm one, which is 10.  **The one door
   left is clause (2) read the other way: a COMPILER TEMP whose `invariant_p
   (src)' is FALSE** -- i.e. a base expression carrying a loop-varying term, so
   the symbol never appears as a loop-invariant SET at all.  **But the listing
   argues against the only spelling of that I can name:** folding `j * 0x20'
   into the base makes it invariant in the INNER loop, so `move_movables' lifts
   it to the inner preheader and the `sll $v1, $s4, 5' leaves the inner loop --
   and the target recomputes that `sll' inside the inner loop, at
   .Ls56_80025C14, in every iteration.  So for 7 not to be the floor there must
   be an expression that makes the SYMBOL's set non-invariant while leaving
   `j * 0x20' inside the inner loop, and I could not name one.  **NOT
   ESTABLISHED: whether `invariant_p' can be defeated at all without adding a
   term, and whether global-alloc would then rank the temp below `e'.**

   GATE (agent-h336, 2026-11-27): `ovlverify' over all 21 definitions this unit
   has, named literally on the command line, on a fresh `parksplice' of this
   park -- cfuncs reports 21 names and 2 stubs (func_s56_8002401C,
   func_s56_8002616C), disjoint, so 21 real bodies; `func_s56_80025AD8'
   asserted present in that list BY NAME; 20 of 21 at 0 differing; this body
   109/109 and 5 differing masked, 7 aligned.  The unit's other two parks were
   NOT touched and are still INCLUDE_ASM stubs in that copy.  csrc/ and splat/
   UNCHANGED.  relocheck NOT RUN.  This body owns no jump table.

   DO NOT RE-MEASURE (added by h336): a reference bump on `e' on top of the
   two-arm cell; the store duplicated into either arm shape; a `tbl' assignment
   placed in the join block.

   ==== THE agent-h326 RESULT, 2026-11-27.  PARK BODY UNCHANGED AT 109 / 7.
   **THE PARK'S NAMED NOT-ESTABLISHED IS NOW ESTABLISHED: THE SUM IS
   CANONICALISED AT OR BEFORE EXPAND, AND BOTH OF THE PARK'S PROPOSED
   DIAGNOSTICS WOULD HAVE ANSWERED THE WRONG QUESTION.**  Four new cells, all
   negative; the two-arm cell and the park body both reproduce exactly.

   (1) WHICH PASS CANONICALISES THE THREE-TERM ALL-VARIABLE SUM: **NOT AN RTL
   PASS AT ALL.**  Compiled `*(u8 **)(i * 4 + (j * 0x20 + (s32)tbl)) = e' and
   `*(u8 **)(((s32)tbl + j * 0x20) + i * 4) = e' with `-da' and compared the
   per-function section of every dump by md5:

       rtl   SAME      loop   SAME
       jump  SAME      cse2   SAME
       cse   SAME      combine SAME

   **They are already identical in `.rtl', which is the EXPAND output.**  So
   `loop.c' is ELIMINATED, and so are cse2 and combine; this park's own next
   step -- "read the order in `.loop' against `.cse2' against `.combine'" --
   could not have distinguished anything, because there is nothing left to
   see by then.  The surviving candidate is the park's second one, expr.c, and
   here is the mechanism:

     * under `EXPAND_SUM' with `mode == ptr_mode', expr.c's MULT_EXPR arm
       returns a bare `(mult (reg) (const_int))' rtx and its PLUS_EXPR arm a
       bare `(plus ...)' rtx, **EMITTING NOTHING**; so the whole three-term
       address is built as ONE nested rtx and only then materialised, by
       `memory_address' -> `force_reg' -> `force_operand'.  That is where the
       emission order is fixed, and it is downstream of the source's
       parenthesisation.
     * the `.rtl' order for BOTH spellings is: `ashift 2' (i * 4),
       `ashift 5' (j * 0x20), `plus' (j*0x20 + tbl), `plus' (i*4 + that),
       `sw' -- i.e. the CANDIDATE's order, so the normalisation is already
       complete at expand.
     * **fold's `associate:' branch is ruled out FROM THE SOURCE, not merely
       by elimination.**  This tree's `split_tree' takes
       `(in, code, varp, conp, varsignp)' -- an older signature than the one
       the park quotes -- and every one of its three success paths requires
       an operand of the inner PLUS to be `INTEGER_CST' or `TREE_CONSTANT'.
       In the all-variable case neither is, so it returns 0 and the branch
       never runs.  The park's reading was right; this is its proof.
     * fold's only other PLUS reordering (fold-const.c:3677) moves an
       `INTEGER_CST'/`REAL_CST' operand to the right and nothing else.

   **WHAT THIS MEANS FOR (ii): it is unreachable by parenthesisation, and that
   is now a statement about a pass rather than an induction over fifteen
   byte-identical spellings.**  Any route to (ii) has to change the rtx the
   address builds -- i.e. the STORAGE CLASS of a term or the number of terms,
   not their text.  **NOT ESTABLISHED: the exact line in explow.c/expr.c that
   fixes `force_operand's order.**  I did not read `force_operand' or
   `memory_address' themselves, and the two obvious hypotheses (left-to-right
   vs right-to-left evaluation of `expand_binop's two `force_operand'
   arguments) predict DIFFERENT orders for the two spellings, so neither can
   be the whole story on its own.

   (2) FOUR NEW CELLS, ALL NEGATIVE.

   | cell                                                      | w   | rows |
   |-----------------------------------------------------------|-----|------|
   | the park body                                             | 109 |  7   |
   | the two-arm `tbl' cell (h311's), reproduced               | 109 | 10   |
   | `D_800274DC[j][i] = e;' -- 2-D ARRAY REF, no `tbl' local   | 110 | 50   |
   | two-arm cell + `tbl =' FIRST in BOTH arms                  | 112 | 72   |
   | two-arm cell + `tbl =' first in the e=NULL arm ONLY        | 111 | 15   |

   * **THE 2-D ARRAY REF IS AN INVERSION OF THE SIBLING PARK'S FACT AND IT IS
     EXPENSIVE.**  `docs/dng-parks/func_s56_8002401C.c' states that
     `D_800274DC' must be an ARRAY REF (`D_800274DC[j][i] = NULL') in its
     zeroing loop, priced at 36 rows the other way.  Here the same spelling is
     **110 words / 50 rows**: the frame grows (`-0x48' against the target's
     `-0x40'), an extra callee-saved register is saved, and the prologue
     rotates from row 0 -- loop.c hoists the array base out of both loops,
     which is exactly what this body must NOT do.  The two bodies index the
     same array in the same shape and want OPPOSITE spellings; this is the
     "TWO BODIES IN ONE UNIT CAN WANT OPPOSITE ANSWERS" case, 40 words apart,
     on a SELECTION fact.  **Do not carry the sibling's array-ref fact here.**
   * **THE PARK'S OWN NAMED UN-VARIED AXIS IS NOW VARIED AND IT IS WORSE BOTH
     WAYS.**  h311 wrote "I did NOT vary ... the position of the `tbl'
     assignments WITHIN each arm".  Moving `tbl =' ahead of `e =' in both arms
     makes `tbl' live ACROSS the `jal' in the else arm, so
     `allocno_calls_crossed' goes positive, it demands a callee-saved register
     the frame has not got, the frame grows to -0x48 and it is 112 / 72.
     Doing it in the call-free arm only is 111 / 15 -- the base is then
     materialised in that arm too (`lui $v0' lands in the `beqz' delay slot at
     row 61).  **So "lengthen the base's live range" is closed in the only
     direction the source can reach it, and the remaining half of h311's
     next step -- SHORTEN `e''s -- is not reachable either: `e''s only use is
     the store and the store is the block's last insn, so its live length is
     fixed by the target's own instruction order.**

   (3) WHAT MY SWEEP HELD CONSTANT.  The number of TERMS in the address and
   the storage class of `e'.  Everything I varied was the base's storage class
   (again), the base's position within the arms, and the address's text
   (again).  **The axis nobody has touched on this body is `e' itself** -- its
   type, whether the call result goes through it at all, and whether the store
   could be duplicated into the two arms so that `e' never becomes a global
   allocno.  The last of those changes the shape and I did not price it.

   ==== THE agent-h311 RESULT, 2026-11-26.  PARK BODY UNCHANGED AT 109 / 7.
   I re-ran this park's own named-but-unrun axis and its rejected cell.  Both
   REPRODUCE EXACTLY, the byte-identical verdict on the sum's operand order
   now has a SECOND witness, and the residue of the rejected cell is now named
   as a register-allocation question with a specific loser.  Nothing improved
   on 7; three things are newly settled.

   (1) THE TWO-ARM `tbl' CELL REPRODUCES AT 109 WORDS / 10 ALIGNED ROWS,
   figure for figure with the old header, and row 79 (`lui $v0, %hi') MATCHES.
   Partition: 5 register-only, 3 immediate, 0 opcode, 2 position -- of which
   **2 are BRANCH DISPLACEMENTS and therefore derivative**, so the real count
   is 8 independent rows, not 10.  The old header's 10 is a correct aligndiff
   total but overstates the fault by two.

   (2) THE 8 ROWS ARE **ONE** FAULT PLUS ITS CONSEQUENCES, AND THE FAULT IS
   THAT `e' LOSES $a0 TO THE BASE PSEUDO.  Target: `e' = $a0, base = $v0 with
   the `lui' and the `lo_sum' TIED in one register.  Cell: base = $a0 with the
   `lui' in $v0 (two registers), `e' = $a1.
     * rows 72, 78, 85 are `e' in $a1 where the target has $a0.
     * row 61 is DERIVATIVE of that: with `e' in $a1, reorg fills the `beqz'
       delay slot with `move a1,zero' (the `e = NULL' from the branch target),
       where the target leaves a `nop' -- because in the target `e' is $a0,
       which is the else-arm call's FIRST ARGUMENT and so is not dead on the
       fall-through path.  Rows 60 and 62 are the two branch displacements
       that follow.  **Fix the register and five of the eight rows go.**
     * rows 80, 83 and the 81/83 insert-delete pair are the base needing two
       registers and `i * 4' still being expanded first.
   WHY THE BASE WINS $a0: setting `tbl' in both arms makes it a GLOBAL allocno
   (live across the join edge) competing with `e', also global.  Both have
   3 references, so `allocno_compare's `floor_log2(n)*n/live_length' is decided
   by LIVE LENGTH, and `e' lives TWO INSNS LONGER than the base (to the store,
   not to the first `addu'), so `e' ranks lower, is allocated second, and
   `find_reg's ascending scan has already given $a0 away.
   **AND THE DECLARATION ORDER IS NOT THE TIE-BREAK HERE: measured, AND
   PROVEN BY A COMPILE rather than by a matching row count.**  `e' declared
   before `tbl' is 109/109 with the same 10 rows AND a standalone
   `tools/cdkgcc -O2 -G8 -Iinclude -Ipsyq/include -Icsrc -S' emits the
   **identical 177 lines** for this function, md5
   6776f79ec37ba37e7d078d3959bcf11b both ways.  So `allocno_compare' is not
   reaching its `v1 - v2' fallback -- the priorities genuinely differ.  Do not
   re-try declaration order on this body.
   The target's base is NOT a global allocno at all: it is local to the join
   block, which is why local-alloc can tie its `lui' and `lo_sum' into one
   quantity and why it dies in time for `i * 4' to reuse $v0.

   (3) SECOND WITNESS FOR THE SUM'S OPERAND ORDER BEING CANONICALISED.
   `*(u8 **)((s32)tbl + j * 0x20 + i * 4)' ON TOP OF the two-arm cell -- i.e.
   with the base a REAL PSEUDO, where the old header says only six spellings
   were tested -- is **BYTE-IDENTICAL** to `i * 4 + (j * 0x20 + (s32)tbl)'
   (109/109, the same 10 rows, the same partition, AND the same 177 emitted
   lines / md5 6776f79ec37ba37e7d078d3959bcf11b from a standalone
   `tools/cdkgcc -S' -- a compile witness, not just a matching score).
   So the old header's
   "(ii) IS NOT REACHABLE FROM THE SOURCE AT ALL" holds with one more witness
   under the shape where it should have been visible.
   **STILL NOT ESTABLISHED, AND IT IS STILL THE PARK'S NAMED NEXT STEP: WHICH
   PASS CANONICALISES A THREE-TERM ALL-VARIABLE SUM.**  I ruled out one more
   candidate by reading it: fold-const.c's `associate:' branch cannot be the
   one when all three terms are variables, because `split_tree' returns a null
   constant part for each operand and the reassociation is skipped -- it is
   only the SYMBOL-INLINE spelling that `associate' rewrites (which is the old
   header's 9-row cell, correctly diagnosed).  So the canonicaliser for the
   all-variable case is SOMETHING ELSE.  The candidates I did not test are
   `loop.c' (both `i * 4' and `j * 0x20' are givs of the two loops, even though
   neither is strength-reduced here) and `expr.c's `force_operand' /
   `memory_address' expansion of the nested PLUS rtx.  **Decide it with `-da'
   on a single-function probe, reading the order in `.loop' against `.cse2'
   against `.combine'; do not sweep another spelling.**

   (4) WHAT MY OWN SWEEP HELD CONSTANT.  Everything except the base's storage
   class and the sum's text -- so exactly what the old header said it had
   already swept, plus declaration order.  **I did NOT vary: the live length of
   `e' (the one quantity (2) says decides the register), the position of the
   `tbl' assignments WITHIN each arm, or anything that would make the base
   local to the join block while keeping it a real pseudo.**  That last one is
   the open structural question and the old header's five inert cells are all
   attempts at it.

   NEXT STEPS, IN ORDER
   * From the two-arm cell: SHORTEN `e''s live range or LENGTHEN the base's, so
     `e' is allocated first and takes $a0.  Five of the eight rows depend on
     it.  Diagnose with `.greg's printed `;; N regs to allocate:' order, which
     is the FACTS; do not compute priorities from `.flow'.
   * Then the remaining three rows are (A)+(ii) as the old header states them.
   * Do NOT re-measure: declaration order, the sum's grouping under either
     base shape, the five single-set-invariant cells, devices (devsweep is
     clean), shift-vs-multiply.

   GATE, 2026-11-26 (agent-h311): ovlverify over all 21 bodies this unit
   defines, named explicitly, on the two-arm cell's copy -- 21 names, 21 rows,
   `func_s56_80025AD8' asserted present in the DEFINITION list by name, every
   other body 0 differing.  The park body is UNCHANGED, so no csrc/ change was
   made.  relocheck NOT RUN.

   ==== PARKED at 109 words / 7 ALIGNED DIFFERENCES.  Agent h179 (batch 35)
   recorded 5; re-measured by agent-h295 on 2026-11-26 against the current
   unit it is 7, so THE 5 IN THE OLD HEADER IS STALE -- the body below is
   unchanged and still the best known.
   ovlverify on the same body: 109/109, 5 differing (masked).
   dngfam: one-member family, so this body lands once.

   NOT CLOSED.  What h179's sweep held constant, and what I did about it, is
   at WHAT THE SWEEP HELD CONSTANT below.

   WHAT IT DOES.  The 7x7 scan that FILLS the two bank-local tables
   func_s56_80025C8C later stamps into the cell grid.  It publishes the
   caller's (x, y) cell into D_8002744C / D_8002744D as bytes, then for each
   of the 49 cells around (x - 3, y - 3):
     * D_800273CC[j][i] = -func_800BCA68((u16)(ix * 0x40), (u16)(iz * 0x40))
     * func_8009B4B0(D_800E3D7C, (u16)ix, (u16)iz), and if the result is
       neither NULL nor D_s56_8002732C, raise 0x100000 in its +0x14 word
     * D_800274DC[j][i] = func_s56_80025D30(...) when (ix, iz) is inside the
       grid, NULL otherwise.
   No constant-base (0x800xxxxx) addressing anywhere in this body, so
   ovlverify's masked mode is trustworthy here; relcand is clean.

   THE RESIDUE -- 7 rows, ALL IN THE ONE BASIC BLOCK (.Ls56_80025C14) that
   computes the D_800274DC store address.  PARTITION: 2 insertions,
   2 deletions, 3 register rows.  NO OPCODE ROWS -- every word present is the
   right instruction, so this is a position-plus-allocation fault and nothing
   else.

       target                             candidate
       lui   $v0, %hi(D_800274DC)         sll   $v0, $s1, 2      (i * 4)
       addiu $v0, $v0, %lo(D_800274DC)    sll   $v1, $s4, 5      (j * 0x20)
       sll   $v1, $s4, 5                  lui   $a3, %hi(...)
       addu  $v1, $v1, $v0                addiu $a3, $a3, %lo(...)
       sll   $v0, $s1, 2                  addu  $v1, $v1, $a3
       addu  $v0, $v0, $v1                addu  $v0, $v0, $v1
       sw    $a0, 0x0($v0)                sw    $a0, 0x0($v0)

   TWO FAULTS, AND ONE CAUSES THE OTHER:
   (A) THE BASE IS MATERIALISED LATE.  In the target `lui'/`addiu' are the
   FIRST two insns of the block; in the candidate they sit between the two
   `sll's and the first `addu'.
   (B) THE BASE THEREFORE NEEDS A THIRD REGISTER.  In the target the base
   dies at the first `addu', so $v0 is free again for `i * 4'; in the
   candidate `i * 4' already holds $v0, so the base takes $a3.

   (A) IS NOW PROVEN, not inferred.  sched.py on this body prints basic block
   11 (insns 207..61), and the lui/addiu are insns 307 and 308:

       (insn 307 214 308 (set (reg:SI 7 a3) (high:SI (symbol_ref "D_800274DC"))))
       (insn 308 307 216 (set (reg:SI 7 a3) (lo_sum:SI (reg:SI 7 a3)
                                              (symbol_ref "D_800274DC"))))

   Insn numbers above every original insn in the block, and sitting between
   insn 214 (`sll $v1,$s4,5') and insn 216 (the first `addu'): these are
   RELOAD-GENERATED REMATERIALISATIONS, emitted immediately before the insn
   that uses them, exactly as h179 diagnosed.  sched2 reorders NOTHING in
   this block -- the emitted order equals the insn-number order -- so the
   residue is not a scheduler tie-break and `-da' on the two `sll's, which
   h179 proposed as the next step, WOULD HAVE ANSWERED THE WRONG QUESTION.

   WHY the base is rematerialised: it is a single-set pseudo whose source is
   a SYMBOL_REF, it is live across both `jal's of the inner loop, the body
   already saves s0-s7, fp and ra so there is no callee-saved register left,
   and reload re-emits the constant rather than spilling it.  The TARGET's
   base is in $v0 -- CALLER-saved -- so in the target the base pseudo is born
   INSIDE the join block and never crosses a call.

   WHAT THE SWEEP HELD CONSTANT
   ----------------------------
   h179's 14 spellings all vary the TEXT of the address expression.  Every
   one of them holds the base's STORAGE CLASS fixed: a single-set pointer
   local at the function top, hence always a reg_equiv_constant.  h179's own
   diagnosis says "the base is a rematerialised constant in every spelling
   tried" and then treats that as given rather than as the axis.

   I swept that axis.  FIVE WAYS TO MAKE IT NOT A SINGLE-SET INVARIANT,
   all byte-identical to the body below (so: inert, and the 0 is a witness):
     * `tbl' assigned inside the inner loop instead of at the top
     * assigned twice in a row inside the inner loop
     * declared and assigned in a nested block
     * the same with an empty `do { } while (0);' barrier before the store
     * the same with the barrier after the store
   loop.c's `move_movables' hoists the assignment straight back out, and
   `reg_n_sets' is back to 1, so reg_equiv_constant survives all five.

   THE ONE THING THAT MOVED THOSE TWO WORDS -- and it is a partial, not a win:
   SETTING `tbl' IN BOTH ARMS OF THE GRID GATE.

       if (... out of range ...) { e = NULL;   tbl = (u8 *)D_800274DC; }
       else                      { e = f(...); tbl = (u8 *)D_800274DC; }

   Two sets in two different blocks inside the loop defeats BOTH
   `move_movables' (which wants one set) AND reg_equiv_constant, and the base
   becomes a REAL ALLOCATED PSEUDO materialised at the TOP of the join block
   -- which is the target's shape:

       built                            target
    79 lui   $v0, 0x0                   lui   $v0, %hi(D_800274DC)   MATCHES
    80 addiu $a0, $v0, 0                addiu $v0, $v0, %lo(...)     register
    81 sll   $v0, $s1, 2                --                           insertion
    82 sll   $v1, $s4, 5                sll   $v1, $s4, 5
    83 addu  $v1, $v1, $a0              addu  $v1, $v1, $v0          register
    -- --                               sll   $v0, $s1, 2            deletion

   Fault (A) IS FIXED: row 79 now matches and the `lui' is first.  It costs
   4 rows elsewhere -- `e' is pushed out of $a0 into $a1 (rows 72, 78, 85)
   and a `move a1,zero' fills a nop slot the target leaves empty (rows 60-62)
   -- so the total is 10, worse than 7.  KEPT THE 7-ROW BODY.  But this is
   the first change in this park's history that moved either of those two
   words, and it names the mechanism.

   WHAT IS LEFT IS ONE QUESTION, AND IT IS NOT A SOURCE-TEXT QUESTION.
   The target needs BOTH of these at once:
     (i) the base materialised inside the join block in a caller-saved
         register, which needs a pseudo that is not a single-set loop
         invariant; and
    (ii) the sum grouped `(base + j*0x20) + i*4' with `i * 4' expanded LAST.
   They are in tension and I measured the tension from both ends:
     * SYMBOL INLINE gives (i) but not (ii).  fold-const.c's `split_tree'
       (line 1028: `if (TREE_CONSTANT (TREE_OPERAND (in, 1)))') classifies an
       ADDR_EXPR as the CONSTANT part of a PLUS and fold's `associate:' branch
       rebuilds the sum with it LAST, giving `(j*0x20 + i*4) + base'.
       Re-measured today: 9 aligned rows, NOT the 6 the old header recorded.
       THAT 6 IS ALSO STALE.
     * SEALING the subexpression behind a non-PLUS operator defeats
       split_tree but hands the sealed term to loop.c, which strength-reduces
       it.  `((s32)D_800274DC | (j * 0x20)) + i * 4' -- valid here, because
       D_800274DC's low 5 bits are 0x1C and `j * 0x20' has none -- is 110
       WORDS / 46 rows, with a seventh giv.  A semantic device, measured only
       as a diagnostic, and it says the seal is not the way.

   AND (ii) IS NOT REACHABLE FROM THE SOURCE AT ALL.  Measured twice, with a
   bit-level witness each time:
     * with the base a reg_equiv_constant, NINE spellings of the outer sum
       emit BYTE-IDENTICAL assembly: `i*4 + (j*0x20 + (s32)tbl)',
       `(s32)tbl + j*0x20 + i*4', `((s32)tbl + j*0x20) + i*4',
       `tbl + j*0x20 + i*4', `(tbl + j*0x20) + i*4',
       `((u8 **)(tbl + j*0x20))[i]', `j*0x20 + (s32)tbl + i*4',
       `((u8 **)((s32)tbl + j*0x20))[i]',
       `(u8 *)((s32)tbl + j*0x20) + i*4'.
     * with the base a REAL PSEUDO (the two-sets shape above), SIX spellings
       of the outer sum emit BYTE-IDENTICAL assembly.
   So the operand order of a three-term all-variable sum is canonicalised
   before anything the tools can see, and h179's FREE verdict on that axis is
   CORRECT and now has a witness.  I did NOT establish which pass does the
   canonicalising: expr.c's `both_summands' (line 6082) only swaps a term
   that is a PLUS with a CONSTANT second operand, which does not apply, and
   fold's commutative swap moves only INTEGER_CST.  NAMING THAT PASS IS THE
   NEXT STEP, and it decides whether (ii) is reachable at all.

   NEGATIVES WORTH NOT REPEATING (measured 2026-11-26):
     * devsweep.py, 2 rounds, 11 statements x 11 names = 264 candidates per
       round, both device forms: NO WRAPPER HELPS.  h179 ran NO device sweep
       on this body; now one has been run and it is clean.
     * multiply vs shift: `i << 2' for `i * 4' is BYTE-IDENTICAL (free).
       `j << 5' for `j * 0x20' is 110 WORDS / 72 rows UNLESS it is paired with
       `i << 2', in which case the pair is byte-identical to the baseline.
       Do not reach for shift spellings here.
     * `tbl' as `u32' or `s32' instead of `u8 *', and `u8 **tp': all
       byte-identical.
     * `n = i * 4;' as its own statement before the store: byte-identical.
       `n = j * 0x20 + (s32)tbl;' as its own statement: 110 words / 72 rows.
     * the wrong grouping `(s32)tbl + (j * 0x20 + i * 4)' reads 6 aligned
       rows, FEWER than the kept body's 7 -- but that is difflib alignment
       luck on the same seven instructions, not progress.  Do not chase it.

   SHAPE FACTS -- all four needed, all four still reproduce (h179's, not
   re-swept by me; do not undo):
     * `u8 *m = (u8 *)D_8008333C;' AT THE FUNCTION TOP, not inside the inner
       loop.  Inside the inner loop: 22 differing.
       `((s16 *)D_8008333C)[0xA]' / `[0xB]' inline is 108 words / 56.
     * THE GRID GATE IS ONE `||' CHAIN, NOT AN `&&' WITH THE ARMS SWAPPED.
       The `||' puts the e = NULL block FIRST, where the target has it.
     * `ix++' GOES IN THE INNER `for' INCREMENT, not the body: 2 rows.
     * `row' MUST BE INITIALISED IN THE OUTER `for' COMMA INIT: 2 rows.

   TYPES:
     * the two loop counters must be `u32': the loop tests are `sltiu', and
       `s32' gives `slti' (3 rows).
     * `x' AND `y' ARE `s16'.  An earlier version of this header said `u16';
       that was wrong.  `u16' and `s16' both give 109/109 and the SAME
       residue, so the parameter signedness is NOT MEASURABLE from this body.
       What decides it is THE CALLER: func_s56_8002401C, the only one, sign
       extends both arguments at every call site (`sll 16'/`sra 16'); a `u16'
       parameter would be an `andi 0xFFFF' there.  LAND THEM TOGETHER.
     * `z' is `s16'.

   GATE, 2026-11-26: ovlverify over all 19 bodies this unit already defines,
   named explicitly, run on committed csrc/ovl_dng_s56.c and on the working
   copy -- rows == names on both, the changed-row set is EMPTY, and all 19
   read 0 differing.  func_s56_8002401C, this unit's other park, was NOT
   touched and is still an INCLUDE_ASM stub in the copy.  relocheck NOT RUN
   (it needs a build).

   DECLARATIONS
   s16 func_800BCA68(u16, u16);
   u8 *func_8009B4B0(u8 *, u16, u16);
   u8 *func_s56_80025D30(s32, s32, s16);
   extern u8 *D_800E3D7C;
   extern u8 *D_s56_8002732C;
   extern u8 *D_800274DC[][8];
   extern u16 D_800273CC[];
   extern u8 D_8002744C;
   extern u8 D_8002744D;
   extern u32 D_8008333C[];
   END DECLARATIONS
*/
void func_s56_80025AD8(s16 x, s16 y)
{
    u8 *m = (u8 *)D_8008333C;
    u8 *tbl = (u8 *)D_800274DC;
    u8 *e;
    u8 *o;
    u16 *row;
    s16 ix;
    s16 z;
    u32 i;
    u32 j;

    D_8002744C = x;
    D_8002744D = y;
    z = y - 3;
    for (j = 0, row = D_800273CC; j < 7; j++)
    {
        ix = x - 3;
        for (i = 0; i < 7; i++, ix++)
        {
            row[i] = -func_800BCA68((u16)(ix * 0x40), (u16)(z * 0x40));
            o = func_8009B4B0(D_800E3D7C, (u16)ix, (u16)z);
            if (o != NULL && o != D_s56_8002732C)
            {
                *(u32 *)(o + 0x14) |= 0x100000;
            }
            if (ix < 0 || ix >= (1 << *(s16 *)(m + 0x14)) || z < 0 ||
                z >= (1 << *(s16 *)(m + 0x16)))
            {
                e = NULL;
            }
            else
            {
                e = func_s56_80025D30((u16)(ix * 0x40 + 0x20),
                                      (u16)(z * 0x40 + 0x20), -0x400);
            }
            *(u8 **)(i * 4 + (j * 0x20 + (s32)tbl)) = e;
        }
        row += 8;
        z++;
    }
}
