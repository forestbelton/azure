/* func_lo16_8001A768 -- ovl_dng_lo16, 280 target words.

   =====================================================================
   STATE 2026-12-01 (agent a768): WORD-EXACT, 280/280 words, 20 aligned
   rows -- from 287 words / 125 rows.  Re-verified by splicing THIS park
   into a pristine `git show HEAD:csrc/ovl_dng_lo16.c':
       280 words, 20 aligned differences
       target 280 words, candidate 280 words, 19 differing (masked)
   Every one of the 20 rows is a REGISTER-NAME difference; 2 of them are
   an alignment artifact and not a difference at all (see ARTIFACT below).
   The instruction stream -- opcodes, stack offsets, order, frame size,
   save list, spill slots -- is identical to the target throughout.
   =====================================================================

   *** PROTOTYPE CHANGE, AND IT IS WORTH 6 ROWS: PARAMETER 6 IS `s16 k',
   NOT `s32 k'.  The park's signature now says so.  I checked the only
   thing that could make that unsafe: `grep -rn func_lo16_8001A768 csrc/'
   returns exactly ONE line, its own INCLUDE_ASM stub in
   csrc/ovl_dng_lo16.c:2526 -- no C call site anywhere in the tree, so no
   landed function's codegen can move with it.  Re-check that before
   committing, since a sibling landing could add one. ***

   ---------------------------------------------------------------------
   PART 1 -- THE INHERITED DIAGNOSIS WAS WRONG IN THREE PLACES, ALL FOR
   ONE REASON: IT WAS READ OFF aligndiff's +/- ROWS.
   ---------------------------------------------------------------------

   (1) "THE CANDIDATE SAVES ONE MORE CALLEE-SAVED REGISTER" -- REFUTED.
       The target's prologue saves ALL TEN of $ra, $fp/$s8 and $s7..$s0
       (0x50..0x74).  So did that candidate (0x58..0x7C).  Neither can
       save one more than the other.  The rows differ because the
       candidate's FRAME WAS 8 BYTES LARGER (0x80 vs 0x78) -- two extra
       spill slots -- which shifts the whole save area up by 8 and makes
       difflib pair `sw s7,0x74' against `sw $ra,0x74'.
   (2) "THE TARGET RELOADS $t0 FROM 0x90($sp) WHERE THE CANDIDATE HAS NO
       SUCH LOAD" -- REFUTED.  Both load parameter 6 from its own incoming
       argument home: target 0x90 = frame 0x78 + 0x18, candidate 0x98 =
       frame 0x80 + 0x18.  Same slot, different absolute offset because
       the frames differ.  The jal-bracketed region holding it netted ZERO
       words with an EMPTY opcode histogram -- there was never a word
       there to find.
   (3) "THE SURPLUS IS NOT nops" -- REFUTED.  Three of the seven surplus
       words were nops.  **aligndiff pairs a candidate `nop' against a
       target `addiu'/`lui' as an `X' row, so a nop never appears in the
       candidate-ONLY list even when it is the entire surplus.**

   THE METHOD THAT ACTUALLY PARTITIONS A WORD GAP, and it took one
   command: count each mnemonic DECODED FROM THE INSTRUCTION WORD, in
   each jal-bracketed region, and subtract.  On the inherited body:

       region 0 (before jal0)  +0   histogram EMPTY
       region 1                +4   nop +3  sw +1  lhu +1  addiu -1
       region 2                +2   sw +1  lw +1  addiu +1  lhu -1
       region 3                +1   lw +1
       tail                    +0   histogram EMPTY

   Two extra SPILL SLOTS (0x50 and 0x54, one `sw' + one `lw' each) and
   three nops.  Slot maps were otherwise identical through 0x48.  Faults
   in opposite directions cancel in a whole-body histogram -- `addiu' and
   `lhu' net to zero here and were invisible until the regions were cut.

   ---------------------------------------------------------------------
   PART 2 -- THE 4 SPILL WORDS: A move_movables MODEL THAT REPRODUCES
   EVERY PRINTED VERDICT, AND THAT PROVED THE OBVIOUS LEVER IMPOSSIBLE.
   ---------------------------------------------------------------------

   `.loop' (-dL) named both spills outright:

       Loop from 307 to 533: 91 real insns.      <- inner (step) loop
       Insn 332: regno 218 (life 9), savings 1  moved to 635
       Insn 368: regno 241 (life 8), savings 1  moved to 640
       Loop from 268 to 548: 110 real insns.     <- outer (i) loop
       Insn 635: regno 218 (life 102) ... halved since already moved
                                                 moved to 651

   and the post-loop RTL says what the pseudos are:

       (set (reg:SI 218) (zero_extend:SI (reg/v:HI 88)))   == (int)lx
       (set (reg:SI 241) (zero_extend:SI (reg/v:HI 89)))   == (int)ly

   **So the movables were not memory loads -- they are the ZERO-EXTENSIONS
   that a `u16' local needs at `lx + ...'.**  move_movables hoisted
   (int)lx out of BOTH loops (reload then gave it slot 0x48: `lhu 0x20' +
   `sw 0x48' in the i-loop preheader and `lw 0x48' inside the inner loop)
   and (int)ly out of the inner loop only (so it lived in $t2 across the
   inner `jal' and cost the 0x50/0x54 pair).  The target hoists neither:
   it has `lhu $t2,0x20($sp)' and `lhu $t2,0x28($sp)' INSIDE the inner
   loop.

   THE MODEL.  `move_movables' (loop.c:1730) moves when
       already_moved[regno]
       || threshold * savings * m->lifetime >= insn_count
       || (m->forces && m->forces->done && n_times_used[forces->regno]==1)
   with `insn_count' = the dump's "N real insns", `m->savings' =
   n_times_used (loop.c:893), `m->lifetime' = the pseudo's LUID SPAN
   (loop.c:891), and TWO budget mechanisms, not one:
       * `threshold -= 3' after EVERY successful move (loop.c:1818, :2003)
         -- this is the one that binds inside a single loop;
       * `insn_count *= 2' before testing any movable whose regno was
         already moved out of an INNER loop (loop.c:1709) -- the dump
         prints "halved since already moved" for exactly those.
   `threshold = (loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)'
   (loop.c:631).  **Taking threshold = 29 reproduces all fourteen inner
   verdicts and all sixteen outer verdicts of this function, pass and
   fail**, including the two that pass only via the third disjunct (321
   forces 320, 374 forces 373).  So n_non_fixed_regs = 28 here -- the
   soft-float count -- and both loops have a call.  Worked inner trace:
   29*2*2=116>=91 ok T=26; 321 free T=23; 23*1*9=207>=91 ok T=20;
   20*2*10 ok T=17; 17*1*9 ok T=14; 14*1*8=112>=91 ok T=11; 11*2*8 ok
   T=8; 374 free T=5; then 5*1*1=5<91 and 5*2*4=40<91 fail, which is
   exactly the "not desirable" list (410, 423, 430, 484, 513).

   **THE MODEL'S REAL VALUE WAS A NEGATIVE.**  For insn 332 to FAIL at
   the inner level the budget would have to satisfy `29*2*2 >= insn_count'
   (so 320 still moves -- the target's hoisted table bases prove it must)
   AND `26*1*9 < insn_count', i.e. insn_count <= 116 and > 234.  Empty.
   No threshold change and no insn_count change can un-hoist it, so the
   brief's free-doubling lever (a statement moved into the inner loop)
   could not have worked here and was never measured.  **Only the LIFETIME
   can move it**: 23 * 1 * lifetime < 91 needs lifetime <= 3 against the
   printed 9.

   And `m->lifetime' is a LUID span, so it is PURE SOURCE ORDER.  The
   zero-extension of `lx' is expanded at the leftmost operand of
   `lx + D_8006CCD8[p[0]] * i + ...' and its only use is the first `addu',
   so the whole expansion of `D_8006CCD8[p[0]] * i' sits inside its span.
   NAMING THE FOUR PRODUCTS collapses the span to 1:

       q0 = D_8006CCD8[p[0]] * i;   q1 = D_8006CCD8[dir2] * j;
       q2 = D_8006CCE8[p[0]] * i;   q3 = D_8006CCE8[dir2] * j;

   and it keeps the association `(lx + q0) + q1', hence the target's own
   two-`addu' shape with `lx' as the FIRST operand (`addu $v0,$t2,$a2' /
   `addu $a2,$v0,$a1'), which `q0 + lx' would not.

   ---------------------------------------------------------------------
   PART 3 -- THE THREE nops WERE THREE sched1 TIE-BREAKS, AND ALL THREE
   WERE CLOSED BY SOURCE ORDER.  THE RULE: at equal INSN_PRIORITY,
   rank_for_schedule prefers the HIGHER INSN_LUID; sched runs BACKWARD,
   so the insn picked FIRST is emitted LAST.  **A lower LUID therefore
   means emitted EARLIER.**  Read the `;; ready list at T-N' lines --
   each one names the two insns that competed.
   ---------------------------------------------------------------------

   (a) THE `bnez' DELAY SLOT entering the i-loop body.  The target puts
       `addiu $s4,$zero,0x2' there, i.e. `step = 2' is the FIRST statement
       of the `else' arm and reorg steals it.  With the init inside the
       `for' head it is emitted after the `func_800A6D30' call and the
       slot takes a nop.  Hoisting it above `j = (s16)ln - i;' is worth
       exactly the one word the derivation predicted.

   (b) TWO LOAD-SHADOW nops in the `if (cnt != 0)' block (shadows of
       `lw p' and `lhu p[0]').  The target fills them with
       `addiu $v0,$v0,%lo(D_8001F6A4)' and `lui $a0,%hi(D_8001F6A0)',
       i.e. it emits the D_8001F6A4 `lui'/`addiu' pair FIRST and splits it
       around the `lw'.  The sched1 trace showed why: at T-10 the ready
       list was `203 (7f000001) 205 (7f000001), now 205 203' -- the
       `lo_sum' (insn 205) beat the `sra' of `d >> 1' (insn 203) on LUID
       alone, so it was picked first and emitted last.  **Giving the base
       its own earlier statement inverts the LUIDs** -- a `u8 *f' local,
       `f = D_8001F6A4;' placed above `d = p[0];', then `f[d >> 1] = 1;'.
       Worth both words, first try.

   (c) THE LOAD-SHADOW nop at the `ly' zero-extension in the inner loop.
       Target: `lhu $t2,0x28($sp)' / `addu $a2,$v0,$a1' / `addu
       $v0,$t2,$a0' -- the independent final `tx' add sits in the shadow.
       The `ly' extension (insn 404) was carrying the `birthing_insn_p'
       boost to LAUNCH_PRIORITY 0x7f000001 (`adjust_priority',
       sched.c:2551; the gate is `reg_n_sets[dest] == 1' AND the dest live,
       sched.c:2513) and so beat the `tx' add at priority 0xe.  THREE
       MEASURED STEPS, and the first two are instructive failures:
         * drop the boost by giving the extension a multi-set dest
           (`ny = ly; ny = ny + q2 + q3;') -- the nop closes but the load
           now overtakes the `lx+q0' add as well, so the body goes ONE
           WORD SHORT (279) because the `lx' shadow then has nothing in
           it.  Over-corrected by exactly one slot.
         * share ONE local for both extensions (`e = lx; ... e = ly; ...')
           -- this adds the REG_DEP_OUTPUT/REG_DEP_ANTI pair that FLOORS
           the `ly' load after the `lx+q0' add, which is the missing
           constraint.  Alone it is inert: the anti-dependence also raises
           the load's own priority from 1 to 14, so it ties with the `tx'
           add and wins on LUID again.
         * both, PLUS the `tx' add moved BELOW the `e = ly' in source
           order so it wins that LUID tie:
               e = lx;  t = e + q0;  e = ly;  tx = t + q1;
               ty = e + q2 + q3;
           WORD-EXACT at 280/280, first try.  All three ingredients are
           load-bearing; any two of them are not.

   ---------------------------------------------------------------------
   PART 4 -- THE ROWS: TWO PARTITION FACTS AND A fold FACT.
   ---------------------------------------------------------------------

   * **THE INNER LOOP'S `nx'/`ny' ARE THEIR OWN VARIABLES (`tx'/`ty'),
     not the ones the pre-loop block uses.** Sharing one name makes the
     pseudo span two basic blocks, so `reg_basic_block < 0', so
     `reg_qty = -1' (local-alloc.c:469-473) and it goes to GLOBAL alloc
     and comes back with $t0/$a3 where the target has $a2/$a0.  Splitting
     them: 41 rows -> 26.  partsweep cannot see this (it groups by the
     expression assigned, and these hold different values).
   * **PARAMETER 6 IS `s16'.** `update_equiv_regs' (local-alloc.c:1101)
     doubles `reg_live_length' for a single-set pseudo carrying
     `REG_EQUIV', and `assign_parms' attaches that note only when
     `nominal_mode == passed_mode' -- true for `s32 k' (SI passed as SI),
     false for a promoted `s16 k'.  So `s32 k' prices `k' at DOUBLE its
     real length, sinks its `allocno_compare' rank below the `p[0] << 16'
     quantity, and swaps $t0/$t1 across six rows.  26 rows -> 20, still
     word-exact.  **No sweep in the toolbox varies a PARAMETER's width** --
     widthsweep came back empty on this body twice.
   * **fold REASSOCIATES THE FLAG-ARRAY ADDRESS and a separate statement
     is the only thing that stops it.**  `((s8 *)&D_8001F6E8[par*4])[i]'
     compiles to `(par*4 + i) + base'; the target computes
     `(par*4 + base) + i'.  A 2-D cast (`((s8(*)[4])D_8001F6E8)[par][i]')
     is INERT -- fold reassociates it identically.  What works is
         g = (s8 *)D_8001F6E8;
         g = g + par * 4;
     and it must sit INSIDE the guard, which needs the `&&' chain split
     so the flag test is a nested `if'.  Hoisted above the guard instead
     it is a 18-row regression, because the address is then computed on
     every iteration.  In the final body this is row-neutral (20 either
     way) but it turns two STRUCTURAL rows into two register-name rows,
     so keep it: it is the target's arithmetic.

   ---------------------------------------------------------------------
   THE MEASURED LADDER (onefunc standalone; it reproduced the unit at
   every step, and each figure was re-confirmed against a unit copy)
   ---------------------------------------------------------------------

       inherited park body                            287 words / 125 rows
     + `step = 2' hoisted out of the for-init         286 /  123
     + q0..q3 product locals                          283 /   45
     + `f = D_8001F6A4;' before `d = p[0];'           281 /   45
     + shared `e' and the `tx' add below `e = ly'     280 /   41  WORD-EXACT
     + `tx'/`ty' split from `nx'/`ny'                 280 /   26
     + the `g' flag-address statement split           280 /   26
     + parameter 6 declared `s16 k'                   280 /   20   <- park

   ---------------------------------------------------------------------
   MEASURED AND REJECTED on the word-exact body (all 280 words unless
   stated).  Re-measure before trusting any of these if the allocation
   moves again.
   ---------------------------------------------------------------------

     DECLARATION ORDER -- FIVE permutations of the new locals (q0..q3, f,
       e, t) against the old ones -- all-new-first, all-new-last, q-block
       first, e/t before q, q+f+e+t first -- plus the park's own order:
       **all six orders measure 280/41 exactly**,
       i.e. completely inert.  Expected and worth recording: `alter_reg'
       assigns stack slots in regno order, and every slot this body needs
       (0x20/0x28/0x30/0x38 halfwords, 0x40/0x44/0x48 words) ALREADY
       matches the target, so there is nothing left for declaration order
       to move.  Do not sweep it again.
     widthsweep   -- empty at 26 and 20 rows (locals only; see the
                     parameter-width entry above for what it misses).
     stmtsweep    -- empty at 26 and 20 rows ("13 movable assignments").
     partsweep    -- empty at 26 and 20 rows ("no partition helps").
     refsweep on the 26-row body found `lk++/--' before the pre-loop
       `idx = ...' for 26 -> 23.  **It does NOT transfer: on the 20-row
       body it measures 30.** It was a worse way of buying the same
       reference count that `s16 k' buys properly, and that is why a
       sweep's base matters -- a find from a superseded base can be an
       anti-lever.
     refsweep ON THE 20-ROW BODY, run to completion -- 34 names, 3362
       insertion points, base confirmed at 20 rows / 280 words:
       **"no cancelled pair helps"**, final 20 rows / 280 words.
     SO ALL FIVE SWEEPS ARE EMPTY ON THE PARK BODY (widthsweep,
       stmtsweep, partsweep and refsweep genuinely empty; devsweep's only
       find is the undefined-behaviour one dissected above).  Per the
       brief, an empty sweep set on a word-exact body is where
       cross-loop-boundary placement and the allocation arithmetic have to
       be done BY HAND -- which is what the three register groups below
       are, and all three are allocation, not placement: the instruction
       stream is already the target's.
     `do { } while (0)' around `f[d >> 1] = 1;' at depths 1, 2, 3 and 4
       -- 281 words / 23 rows at EVERY depth.  Costs a word and does not
       help.  (The motive was QTY_CMP_PRI's `qty_n_refs' numerator; see
       the open question below.)
     CROSS-VALUE MERGES, three by hand (partsweep cannot propose them):
       one pointer local for both D_8001F6A4 and D_8001F6E8 -> 281/33;
       `t' merged into `nx' -> 280/45; `ty' merged into `ny' -> 281/63.
       All regressions.
     PARAMETER WIDTHS other than `k' -- `u16 k' 278/29; `u16 n, u16 k'
       278/35; all four of x,y,n,k as `u16' 276/106; `s16 n' with `s16 k'
       281/76; `s16 x' 282/22; `s16 y' 282/24; `s16 arg4' 284/86; x,y,n
       all `s16' 284/82.  **`s16 k' alone is the only width that stays
       word-exact.**
     `g' placement -- after `ty = ...' (outside the guard) 280/44; as the
       first statement of the loop body 281/65; one-statement
       `g = (s8 *)D_8001F6E8 + par * 4;' inside the guard 280/30.
     2-D cast for the flag array -- 280/26, inert, fold reassociates it.
     devsweep's ONLY find is UNDEFINED BEHAVIOUR -- REJECTED, and the
       split table is the proof, so do not re-open it.  Its round 0 was
       `if (e) duplicated arm around D_8001F6A0 = ln;' for 20 -> 18 rows,
       and it even re-verified 18 rows / 280 words against the real unit.
       **`e' is assigned ONLY inside the inner `for', and that statement
       sits in the `if (cnt != 0)' block which runs BEFORE any loop
       iteration, so the condition reads an uninitialised local.**  I
       re-placed the identical duplicated arm on every condition variable
       that IS definitely assigned at that point:
           if (cnt) 20   if (lx) 20   if (ly) 20   if (ln) 20
           if (lk) 20    if (f)  24   if (ny) 25   if (d)  25
           if (nx) 26                 if (e)  18  <-- UB
       Five inert, four regressions, and the ONLY improvement is the
       uninitialised read.  The two rows ARE the UB, exactly as the brief
       says of func_800ADE74 and func_800C2824.  devsweep's `best.c'
       carries it; do not take that file.
     A CANCELLED PAIR ON `f' -- the one device the QTY_CMP_PRI arithmetic
       actually predicted, and it fails for two different reasons
       depending on where it goes.  `f++; f--;' AFTER `f[d >> 1] = 1;' is
       280/20, i.e. exactly inert, because it is then DEAD and flow
       deletes it before anything counts the references (the brief's "a
       dead second set is free and therefore worthless", measured here).
       Placed where it is LIVE -- between `d = p[0];' and the store, or
       immediately after `f = D_8001F6A4;' -- it costs a word: 281/27
       both times.  So on this body there is no position where the pair is
       both alive and free.
     MERGING `lo' INTO AN INNER-LOOP LOCAL, which was the attempt to buy
       `e' a LEGITIMATE reference in an earlier basic block (what the UB
       device above is accidentally doing): `e' 280/22, `t' 280/23,
       `tx' 280/22.  All regressions.  I could not find a defined way to
       reference `e' outside the inner loop.
     AN INSTRUCTION-FREE PURE INPUT ON `e' (`__asm__("" ::"r"(e));'),
       which the allocno arithmetic below asked for -- a free extra
       reference to `e' further down the loop body, to push its live
       length up and its `allocno_compare' priority down.  It is a
       DEFINED read (`e' is assigned above every position tried).  Three
       placements: immediately after `ty = e + q2 + q3;' is 280/20,
       exactly inert; after the inner `if' and before `cnt++' is 282/64;
       after `cnt++' is 282/64.  **Both of the later positions cost TWO
       WORDS**, which is the brief's "a device is a BASIC-BLOCK
       INHABITANT" cost showing up again -- the device is instruction-free
       and its placement is not.
     `f' SPELLINGS, all 280/20 inert: a copy through a second pointer
       local (`f2 = D_8001F6A4; f = f2;', the attempt to let combine_regs
       tie the `high' and `lo_sum' quantities into one), and
       `*(f + (d >> 1)) = 1;' in place of `f[d >> 1] = 1;'.
     WHY THE `f' LOCAL IS NEEDED AT ALL, since this was not obvious:
       `D_8001F6A4[d >> 1] = 1' is `*(D_8001F6A4 + (d >> 1))', and
       expand_expr would evaluate the base first -- but **fold has already
       reassociated the symbol to the LAST operand**, the same rule that
       governs the D_8001F6E8 flag address above.  That is what put the
       `lui'/`addiu' pair after the `d >> 1' chain in LUID order.  So both
       of this body's symbol-plus-index addresses needed a separate
       statement, for one and the same reason.
     THE REAL .lreg NUMBERS for group B, so the next agent does not have
       to re-derive them (block 13 of the T2 compile):
           reg 179  `high' of D_8001F6A4   2 refs / 4 insns
           reg 109  `f', the `lo_sum'      2 refs / 8 insns
           reg 181  `d << 16'              2 refs / 2 insns
           reg 183  `d >> 1'               2 refs / 2 insns
           reg 185  the `addu' address     2 refs / 3 insns
           reg 186  the constant 1         2 refs / 4 insns, 1 byte
           reg 93   `d' itself   4 refs / 6 insns, DIES IN 2 PLACES
       QTY_CMP_PRI on those gives 181 and 183 at 40000, 185 at 26666,
       179 at 20000, `f' at 10000, the constant at 5000 -- so `f' is
       allocated LAST and takes $v1, which is what the candidate does.
       `f' would need about 5 references to overtake 40000; the cancelled
       pair is the only lever that buys references and it is priced above.
       Note `d' dies in two places, so it is a GLOBAL allocno, not a
       local-alloc quantity.

   ---------------------------------------------------------------------
   WHAT IS LEFT: 18 REAL ROWS IN THREE INDEPENDENT REGISTER-NAME GROUPS.
   NOTHING STRUCTURAL REMAINS -- every opcode, offset and position agrees.
   ---------------------------------------------------------------------

     ARTIFACT, NOT A DIFFERENCE (2 of the 20 rows): candidate word 110
     `sra v0,a0,0x18' and target word 112 `sra $v0, $a0, 24' are THE SAME
     INSTRUCTION (0x18 == 24) appearing on both the + and - sides because
     difflib re-aligned around it.  Do not chase it.

     GROUP B (8 rows, words 86-95) -- a straight $v0/$v1 EXCHANGE in the
     `if (cnt != 0)' block: the candidate puts the D_8001F6A4 address in
     $v1 and the `p[0] >> 1' chain in $v0, the target the reverse.
     GROUP D (6 rows, words 174-181) -- the shared extension local `e' is
     $v1 against the target's $t2, and `q3's `mflo' is $t0 against $v1.
     Fixing `e' should free $v1 for `q3', so this is probably one fact.
     GROUP E (2 rows, words 201-202) -- the flag address: same two
     instructions in the same order, dest $v0 against $v1.

     THE MODEL FOR THESE, AND WHERE IT BREAKS -- this is the next agent's
     starting point.  `block_alloc' orders quantities by
         QTY_CMP_PRI(q) = floor_log2(n_refs)*n_refs*size/(death-birth)*10000
     (local-alloc.c:1693), DESCENDING, and `find_free_reg' scans hard regs
     0..75 with no MIPS `REG_ALLOC_ORDER', so the first quantity in that
     order takes $v0.  Hand-computing it for group B gives the `d >> 1'
     chain 80000 and the D_8001F6A4 address 16000, so the address is
     allocated LAST and gets $v1 -- which is what the candidate does.
     **But no refs/span assignment I could construct makes the address win
     in the target**, so one input to that arithmetic is wrong: either
     which RTL temps got merged into one quantity, or the fact that
     `block_alloc' runs a FIRST pass over quantities carrying a SUGGESTED
     hard register (`qty_sugg_compare', QTY_CMP_SUGG before QTY_CMP_PRI)
     which I did not account for at all.  Read the `.lreg' dump's quantity
     list instead of hand-computing it, which is what I ran out of budget
     to do.  The levers that move `qty_n_refs' are a cancelled pair
     (refsweep) and loop-depth nesting (devsweep); the one that moves
     `death - birth' is statement order, and stmtsweep is already empty.
     And note `e' is NOT a local-alloc quantity at all: it has TWO deaths,
     so `local-alloc.c:469-473' sets `reg_qty = -1' and it goes to global
     alloc.  Group D is therefore an `allocno_compare' question, not a
     QTY_CMP_PRI one -- a different calculation with a different lever.
     The measured numbers for it, from `.lreg'/`.greg' of the park body:
         Register 110 used 12 times across 5 insns in block 23;
                      dies in 2 places; GR_REGS or none.
         ;; 110 conflicts: 80 83 89 90 91 92 94 99 100 101 102 103 104
                           105 106 107 108 110 112 214 221 231 250 2 29
     Reg 110 IS `e' (both `(zero_extend:SI (reg/v:HI 89))' and
     `(zero_extend:SI (reg/v:HI 90))' set it, insns 400 and 405).  Twelve
     references over four textual ones is the `reg_n_refs += loop_depth'
     weighting at depth 2 (`flow.c:2128'), and `allocno_compare's
     `floor_log2(12)*12*10000/5' = 72000 is a very HIGH priority, so `e'
     is allocated EARLY among the globals and takes the first register
     local-alloc left, $v1.  **The target has it in $t2, i.e. allocated
     LATE, so the target's priority for it must be LOWER** -- either
     fewer references or a longer live length than 5.  That is the
     arithmetic to attack, and note that the direction is the opposite of
     the usual one: here you want the reference count DOWN, which no
     sweep in the toolbox does (all of them add references).

   ---------------------------------------------------------------------
   PROVENANCE.  The body this visit started from was written by a
   sub-agent killed mid-run by an API limit (its reasoning died with its
   transcript) and recovered by agent h181 in batch 35 on 2026-11-25.  Its
   structure is now corroborated rather than merely inherited: the first
   `if' chain, the `idx'/`map' handling, the recursion and the epilogue
   are word-clean and opcode-clean against the target in every region.
   Do not "simplify" them.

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
    if ((s8)lo < (s16)ln)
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
                    g = (s8 *)D_8001F6E8;
                    g = g + par * 4;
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
