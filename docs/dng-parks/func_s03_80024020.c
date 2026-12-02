/* PARK: func_s03_80024020, csrc/ovl_dng_s03.c, agent-h249, 2026-11-26.
   UPDATED agent-s03closer, 2026-12-01: 359/76 -> 357/357 WORD-EXACT, 22 rows.

   SEVEN CHANGES, EACH MEASURED ALONE AND IN ORDER, ALL PLAIN C EXCEPT
   THE TWO PURE-INPUT ASMS THAT WERE ALREADY HERE:

     359 / 76   the inherited body (two asms in the `break' arm)
     357 / 72   move both asms to the loop's INCREMENT block     (+2 words)
     357 / 61   `0xFFFD0000' chained store below the `unk_10' one (11 rows)
     357 / 59   `q + 0x52' store above the `q + 0x54' store        (2 rows)
     357 / 44   case 1/2's loop counter is `k', not `i'           (15 rows)
     357 / 39   `if (p)' duplicated arm around `d = abs(dd)'       (5 rows)
     357 / 31   case 0's `q' split out into a fresh local `g'      (8 rows)
     357 / 30   `do {} while (0)' around the `r(x)' asm            (1 row)
     357 / 22   a SECOND `do {} while (0)' nesting around it       (8 rows)

   Residue: 18 register-only, 2 immediate, 2 opcode, 0 position.
   NO position and NO length fault remain: the instruction stream is
   structurally the target's apart from the two `ori' rows below.
   All three row conventions agree at 22 -- aligned 22, `--strict' 22,
   `ovlverify' masked 22 -- which is the no-cascade signature of a
   word-exact body whose faults are all independent.
   ALL FIVE SWEEPS WERE RE-RUN AFTER EVERY ONE of these changes and each
   re-run printed its own base, so no number here is contaminated. On the
   final body four of the five are EMPTY and devsweep's only remaining
   finds are undefined behaviour -- see "SWEEP STATE AT HAND-BACK".
   VERIFIED FROM A PRISTINE SPLICE of committed `csrc/ovl_dng_s03.c'; no
   `csrc/' change is needed or was made; clang-format leaves the spliced
   unit untouched.

   ===================================================================
   THE 2-WORD SURPLUS IS CLOSED, AND IT WAS A JUMP TRAMPOLINE, NOT A
   MISSING OR EXTRA OPERATION. The two pure-input asms are KEPT; only
   their PLACEMENT changed, from the `break' arm to the loop's
   INCREMENT BLOCK (after the `if', before `i++').
   ===================================================================

   HOW IT WAS LOCALISED, in two commands and no sweeping. The
   candidate-only word list from `aligndiff -v' was nine words, and
   eight of them paired against target-only words in the same region
   (the D_8006CCE8 `lui'/`addiu' pair moved early; the `lhu 0x50($fp)'
   moved; a four-word store run moved; the 3-word vs 2-word `abssi2').
   Exactly TWO were unpaired:

       +   74   j 210 <func_s03_80024020+0x210>
       +   75   nop

   -- sitting between the jump table's `jr $v0'/`nop' and the first
   word of case 0, and the loop's exit test read
   `bnez $v0, +0x128' (= word 74) where the target reads
   `bnez $v0, .Ls03_80024228' (= word 132 = +0x210) DIRECTLY.

   THE CAUSE, read off the `-S' output. With the asms inside the
   `break' arm the emitted stream is

       $L36:  #APP / #NO_APP / j $L9          <- the break arm
       $L5:   ...                             <- case 0

   `jump.c' can only redirect `bne ...,$L36' to `$L9' and delete $L36
   when $L36 holds NOTHING BUT the unconditional jump. The two
   ASM_INPUTs emit no words but they ARE insns, so the arm survives
   and costs `j' + its delay-slot `nop' -- exactly 2 words. An
   instruction-free asm is free in BYTES but not free as a BASIC BLOCK
   INHABITANT, and that distinction is the whole of this fix.

   THE FIX. The requirement from the derivation below is only that `x'
   and `y' be REFERENCED IN MORE THAN ONE BASIC BLOCK
   (`local-alloc.c:470-473' sets `reg_qty = -1' when
   `reg_basic_block[i] < 0'). The increment block
   (`i++; ay += dy; ax += dx;') is already a distinct basic block --
   `flow.c's `find_basic_blocks' starts one at the insn after a
   JUMP_INSN -- it already exists in the target, and it already ends
   in the loop-back `bnez', so putting the uses there buys the same
   second block for ZERO words.

   MEASURED (standalone; canary-interleaved, all serial, each run's own
   AZURE_SCRATCH):

     | asm r(x), asm r(y) placement                   | words | rows |
     |------------------------------------------------|-------|------|
     | increment block, FIRST (before `i++')   KEPT   |  357  |  72  |
     | same, order r(y) then r(x)                     |  357  |  72  |
     | increment block, LAST (after `ax += dx')       |  358  |  80  |
     | break arm (the earlier 2026-12-01 body)        |  359  |  76  |
     | r(y) in break arm + r(x) in increment block    |  359  |  75  |
     | after the loop, before `s[0x72] = ...'         |  357  |  91  |
     | r(x) ALONE in the increment block               |  348  | 185  |
     | r(y) ALONE in the increment block               |  348  | 188  |
     | none (historical)                              |  339  | 208  |

   READ THREE THINGS OFF THAT TABLE.
   * BOTH uses are needed and neither is half the win: either alone is
     348 words, NINE SHORT -- worse in words than no device at all is
     short, and 185/188 rows. The pair is not additive.
   * POSITION WITHIN THE SAME BASIC BLOCK IS NOT FREE. First-statement
     is 357/72; last-statement in the SAME block is 358/80. Same block,
     same two uses, one word apart -- so "a second basic block" is the
     necessary condition, not the sufficient one.
   * The order of the two asms relative to each other is worth nothing
     (both 357/72, and the two streams are byte-identical -- checked,
     not assumed, per this brief's "same score is not same stream").

   ===================================================================
   THE SIX CHANGES AFTER THE WORD GAP CLOSED, 72 -> 22 ROWS
   ===================================================================

   1. STATEMENT ORDER ON TWO CHAINED STORES -- 11 ROWS, AND stmtsweep
   CANNOT SEE EITHER OF THEM. `stmtsweep' skips any statement holding a
   call, a deref, `[' or `->', and it does not consider a CHAINED
   assignment at all, so all three of case 1/2's
   `*(s32 *)(q + A) = *(s32 *)(q + B) = <expr>;' statements are invisible
   to it. Moving the `0xFFFD0000' one BELOW the `b->unk_10' one is worth
   11 rows (72 -> 61); it is pure placement, the three offsets are
   distinct and independent. The fault it fixes is a load shadow: the
   candidate put the `0xFFFD0000' block in `lw 0xC($t0)'s shadow, the
   target puts it in `lw 0x10($t0)'s, and source order is what picks.
   Likewise `*(s16 *)(q + 0x52) = *(u16 *)(p + 0x50);' above
   `*(s16 *)(q + 0x54) = f;' is 2 more rows (61 -> 59); they compose
   additively.

   2. CASE 1/2's LOOP COUNTER IS `k', NOT A COUNTER OF ITS OWN -- 15 ROWS,
   AND IT IS A CROSS-VALUE MERGE, WHICH partsweep IS BLIND TO BY
   CONSTRUCTION. `k' is the facing index, assigned unconditionally at the
   top and dead after `dy = D_8006CCE8[k];', so `for (k = 2; k >= 0; k--)'
   is legal and definitely-assigned. 59 -> 44 rows, and it closed the
   ENTIRE facing-table prologue region (the hoisted `lui'/`addiu' pair for
   D_8006CCE8, 4 position rows, and the `srl' temp's register) plus `c's.
     **A FRESH counter `j' IS EXACTLY INERT AT 59.** So this is not
     "separate the two loops' counters" -- the park's old table already
     recorded that as free -- it is specifically the MERGE WITH `k'.
     partsweep groups candidate sites by the EXPRESSION ASSIGNED, and `i'
     is assigned `0` while this loop assigns `2`, so the two never land in
     one group and the merge is outside its space. It reported "no
     partition helps" on every base, correctly and uselessly.

   3. `if (p)' DUPLICATED ARM AROUND `d = __builtin_abs(dd);' -- 5 ROWS.
   devsweep proposed this and `p' is a PARAMETER, so the gate-2 check
   passes trivially. It gives the `d' abs the target's THREE-WORD
   two-register form (`bgez $s2 / addu $s3,$s2,$zero / negu $s3,$s3')
   instead of the two-word in-place form, and takes the body to 0 position
   rows. THE CONDITION VARIABLE IS THE WHOLE LEVER and the obvious choices
   are wrong: `if (dd)' is 359/48 and `if (ee)' is 358/53, both WORSE in
   words as well as rows, though both are definitely assigned. The same
   device on the `e' abs is inert with `if (p)', 358/43 with `if (b)' and
   360/48 with `if (c)'.

   4. CASE 0's `q' IS A SEPARATE LOCAL -- 8 ROWS. The park used one name
   `q' for the else-arm's `*(u8 **)(*(u8 **)(s + 0x60) - 0x14)' and for
   case 1/2's `(u8 *)n + 0x20'. The target holds the first in `$v1' and
   the second in `$s0', so they are NOT one quantity. A fresh `u8 *g;' is
   44 -> 31 and closes `c's four rows with it. Reusing the already-dead
   `w' instead of a fresh local is only 35 -- so here the SPLIT is worth
   more than any merge, which is the opposite of entry 2 and in the same
   function.

   5. `do {} while (0)' AROUND THE `r(x)' ASM, TWICE -- 9 ROWS, AND THE
   SECOND NESTING IS WORTH MORE THAN THE FIRST. One wrapper is 31 -> 30;
   a second wrapper around the first is 30 -> 22. A THIRD is also 22, so
   it saturates at two. This is `flow.c:2128's `reg_n_refs += loop_depth'
   on `x's reference and nothing else -- no words either way -- and at
   depth 2 it puts `x_raw' in `$s2' and `y_raw' in `$s4', which is the
   target's assignment, and closes the whole loop region bar the `ori's.
     Wrapping the `r(y)' asm the same way is 358 words EVERY WAY it was
     tried (alone, both in one wrapper, both in separate wrappers), so
     only `x' takes it. Wrapping the `if (p)' abs device, or either
     `dd'/`ee' statement, is inert or 372 words.

   ===================================================================
   WHAT IS LEFT: 22 ROWS, AND THE 2 OPCODE ROWS ARE A SOLVED MECHANISM
   WITH NO FREE CARRIER YET
   ===================================================================

   THE RESIDUE BY REGION. Every row is a hard-register choice except the
   two `ori's and one `lhu' offset:

     words  53,54,59   `r'  wants $s2, has $v1                   3 rows
     words  103,106    `ori' vs `addiu'  (see below)             2 rows
     words  171-187    `dd' wants $s2/has $a1; `ee' wants
                       $s4/has $a0; `d' wants $s3/has $v1; and
                       word 177 is the `e' abs's two-word form  11 rows
     words  232-250    `f' and the `%lo(func_s03_800245B4)'
                       address hold each other's register
                       ($s3 <-> $s4), a clean 2-cycle            5 rows
     word   257        `lhu 0xA($t0)' vs `lhu 0x14($t0)'         1 row

   THE TWO `ori' ROWS -- MECHANISM PROVEN, CARRIER NOT FOUND. The target
   emits `sll $v1,$v1,6 / addiu $s2,$v1,0x20' and this body emits
   `sll / ori $s2,$v1,0x20'. The cause is `combine.c:3787-3795': "If we
   are adding two things that have no bits in common, convert the addition
   into an IOR" -- `nonzero_bits' of `(ashift X 6)' has bits 0-5 clear and
   0x20 is bit 5, so the test passes, `recog' then fails on
   `(and (ior (ashift X 6) 32) 0xffff)' and `find_split_point' splits it
   back into `sll' + `ori'. It is the `andi 0xFFFF' MASK that drags the
   `plus' into the combined pattern: the SAME `(v << 6) + 0x20' at the two
   `b->unk_00'/`b->unk_04' sites, whose consumer is `sll 16' and not an
   `andi', already emits `addiu' in this body and matches the target at
   both (listing 0x80024330 and 0x80024360 -- the target has `addiu' at
   all FOUR sites).
     **A SECOND USE OF THE RAW VALUE BLOCKS IT, AND THAT IS MEASURED.**
     With `s32 xr, yr;' holding the un-truncated coordinate and a
     `__asm__("" ::"r"(xr))' / `r(yr)' giving each a second use, the
     opcode partition goes to **ZERO** -- both `ori's become `addiu'. But
     it costs 2 words (359/37), so the USE is right and the CARRIER is
     wrong, exactly as `func_b05_80174228' recorded for the pure input.
     **That is the next axis: a FREE second reference to the raw value.**
   SPELLINGS MEASURED AND REJECTED FOR THE `ori' (all on the 30-row base
   unless noted; canary-interleaved):
     | spelling                                          | words | rows |
     |---------------------------------------------------|-------|------|
     | `s32 xr,yr;' + `x = xr;'  (raw named, ONE use)    |  357  |  30  |
     | `x = (...)*0x40;' then `x += 0x20;'  (split stmt) |  357  |  30  |
     | `s32 x,y;' + `(u16)' casts at all 4 call sites    |  358  |  44  |
     | shared-name intervening set (see below)           |  358  |  46  |
     | the same + the plus writing back into `dd'        |  358  |  46  |
     | `s32 xr,yr;' + `asm r(xr)'/`r(yr)'  -> 0 OPCODE   |  359  |  37  |
   The first two leave the opcode count at 2, so naming the raw and
   splitting the statement do NOT block the fold -- only a genuine second
   USE does. `can_combine_p's `use_crosses_set_p' route
   (`combine.c:928-930') was derived and tried both ways -- make both
   coordinate bases share one name so each shift's source register is set
   between the shift and the add -- and it is 358/46 with the opcode count
   UP at 4, so that lever does not reach this fold.

   WHAT WAS RE-MEASURED AND IS NOW INERT. The dispatcher's rule that a
   park's rejected rows go stale when the allocation moves paid again, in
   both directions. All four of these read 357/31 -- EXACTLY the base, no
   better and no worse -- on the 31-row body:
     * `r' merged into `dd'              (was 339/-- , historical)
     * `r' merged into `d'
     * `d' merged into `i'               (356/50 on the 44-row body: it
       was a WORD-SHORT REGRESSION two changes earlier and is free now)
     * `dd'/`ee' naming the loop's raw coordinates (50 rows on the
       44-row body, 59 on the 59-row body)
   And re-measured on the 59-row body, against the old header's claims:
     * `s32 xr,yr;' + `x = (u16)xr;' four locals  357/59 (was 339/211)
     * a FRESH second loop counter                357/59 (was 339/208)
     * `s32 x,y;' + casts at the call sites       358/72 (was 339/211)
   None of them is the 339-word body any more; the old table's numbers are
   not comparable and should not be quoted.

   ONE NEGATIVE WORTH KEEPING, because it refutes the obvious reading of
   this park's own mechanism. Naming the raw coordinates `dd'/`ee' gives
   them a reference in the post-loop tail -- a genuine second basic block
   -- and WITHOUT the two asms that body is **339 words / 194 rows**,
   i.e. exactly the undeviced body. So the thing the asms buy is a second
   block for `x' and `y' THEMSELVES; a second block for the raw values
   does nothing, and "reference in two basic blocks" is not a property you
   can satisfy with whichever nearby value is convenient.

   MEASURED ON THE 22-ROW BODY AND REJECTED (canary-interleaved; the
   canary read 357/22 before and after every batch):
     | change                                            | words | rows |
     |---------------------------------------------------|-------|------|
     | THIRD `do {} while (0)' around the `r(x)' asm     |  357  |  22  |
     | `do {} while (0)' around `*(q+0x54) = f;'         |  357  |  25  |
     | the same, double-nested                           |  357  |  25  |
     | `do {} while (0)' around `n->unk_10 = ...245B4;'  |  357  |  28  |
     | `do {} while (0)' around `*(b+0xA) = r;'          |  357  |  22  |
     | `do {} while (0)' around `*(p+0x50) = d * 12;'    |  358  |  40  |
     | `do {} while (0)' around the `if (p)' abs device  |  357  |  22  |
     | `do {} while (0)' around `e = abs(ee);'           |  357  |  22  |
     | `do {} while (0)' around `ee = ...;'              |  359  |  32  |
     | `do {} while (0)' around both `dd'/`ee' stmts     |  372  | 156  |
     | `s32 f;' declared above `s32 d;'                  |  357  |  22  |
     | `s32 dd; s32 ee;' declared above `s32 d; s32 e;'  |  357  |  22  |
     | `s32 f;' declared above `s32 i;'                  |  357  |  22  |
   Note the wrapper around `*(q + 0x54) = f;' DOES bite -- it takes the
   register-only count from 18 to 17 -- but pays 4 position rows for it,
   so `f's register is reachable and the carrier is again wrong.
   **DECLARATION ORDER IS INERT ON THIS BODY, all three permutations.**
   That is expected rather than surprising and is worth saying once: the
   `func_b05_80174228' lever works through `reload1's `alter_reg' walking
   pseudos in regno order, so it only moves SPILL SLOTS -- and all four of
   this body's slots (`o' 0x20, `dx' 0x24, `dy' 0x28, `b' 0x5C) already
   match the target. There is no spill left to reorder.

   SWEEP STATE AT HAND-BACK -- READ THE SCOPE, IT IS NOT UNIFORM. Every
   sweep was re-run after EVERY change that landed, each with its own
   AZURE_SCRATCH, and each printed its own base, so no number is
   contaminated. On the 22-row body `widthsweep', `stmtsweep',
   `partsweep' and `refsweep' ALL printed `base 22 rows, 357/357 words'
   and ALL came back EMPTY -- refsweep over 23 names and 3171 insertion
   points, "no cancelled pair helps". So four of the five are genuinely
   exhausted on the final body, not merely unrun. devsweep's
   finds were gated by hand and MOST OF THEM ARE UNDEFINED BEHAVIOUR --
   `if (k)' and `if (x)' duplicated arms around `s = *(u8 **)p;', the
   FIRST statement of the function, where neither `k' nor `x' is assigned
   yet, and `if (d)' around a case-1/2 statement where `d' is assigned
   only in case 0's tail. Its `best.c' carried one of those on every run.
   The two safe finds -- `if (p)' and the `do {} while (0)' -- are in the
   body above. **Do not take devsweep's best.c here.**

   AND THE UB FINDS WERE SPLIT OUT AND PRICED, which is the only way to
   know whether the rows are real. On the 22-row body devsweep reaches
   **14 rows** with two `if (d)' duplicated arms in case 1/2 -- around
   `n = func_8003FD64(0x201, D_80083498);' (19 rows) and around
   `*(s16 *)(q + 0x4C) = rand() & 0xFFF;' (14 rows). `d' IS NOT ASSIGNED
   ON ANY PATH THAT REACHES CASE 1/2: its only assignment is in case 0's
   tail, and the switch dispatches on `*(s16 *)(p + 0xA)', so reaching
   case 1 or 2 means case 0 did not run. Both are undefined behaviour.
   Re-placed on definitely-assigned conditions at the SAME two sites:
     | condition at `n = func_8003FD64(...)'             | words | rows |
     |---------------------------------------------------|-------|------|
     | `if (f)'   (assigned just above the loop)         |  357  |  27  |
     | `if (k)'   (the loop counter)                     |  357  |  27  |
     | `if (d)'   UNDEFINED -- do not use                |  357  |  19  |
     | `if (f)' at the `rand()' site                     |  357  |  22  |
   So the 8 rows are THE UNINITIALISED READ, not the free reference --
   the same finding this brief records for `func_s62_80024DAC' and
   `func_800ADE74', now confirmed a third time on a third park. `if (f)'
   was the interesting one to try, because `f' is precisely the variable
   whose register is wrong in that region, and it is a 5-row REGRESSION.
   **There is no safe body at 14 rows. The honest floor devsweep offers
   here is the 22 in this file.**
     devsweep RAN TO COMPLETION and its own final answer is
     `final 14 rows, 357/357 words' with devices
     "do-while around `__asm__("" ::"r"(x));' | if (d) duplicated arm
     around `*(s16 *)(q + 0x4C) = rand() & '" -- i.e. one device that is
     already in the body above and one that is undefined behaviour. So
     ALL FIVE SWEEPS ARE NOW EXHAUSTED ON THE 22-ROW BODY: four empty,
     and devsweep's entire remaining margin is an uninitialised read.
     The residue from here is the register assignment and the two `ori's,
     and neither is reachable by any sweep in the toolbox.

   --- PREVIOUS UPDATE, agent-xpark, 2026-12-01: 339/208 -> 359/76 ---

   DISPATCHER, same day: THE SPLICE DEFECT THIS PARK FOUND IS NOW FIXED IN
   THE TOOLS, so `parksplice' yields 359 words / 76 rows directly and the
   "357/80 as spliced" figure below is historical. It was never a real
   measurement: `csrc/ovl_dng_s03.c' declares `func_800BCB04' at line 58,
   which is correct for the unit's own call at line 121 and BELOW the stub at
   line 11, so the spliced body's two call sites became implicit `int f()'.
   That cost 2 words and 3 rows and cancelled against the body being 2 words
   over, which is what made 357/357 look word-exact. `parkresidue.adopt' now
   takes the splice position and re-inserts a park declaration whose only
   copy in the unit sits below the body (two compatible prototypes are legal
   C), and `parksplice.drop_known' no longer drops one as "park rot" for the
   same reason. NO csrc/ CHANGE IS NEEDED OR WAS MADE: the committed unit is
   correct as it stands, since its own call site is below its declaration.
   The declaration will have to move up when this function LANDS at line 11,
   and not before.

   So the live figure is 359/76 -- TWO WORDS OVER, not word-exact. Close the
   two words before reading the 76 rows.

   ===================================================================
   THIS PARK'S "WHAT I DID NOT SETTLE" IS SETTLED, and the cause was
   shared with func_s11_80024004 (now 502/502, WORD-EXACT) and
   func_s05_8002401C (825/363 -> 847/192).
   ===================================================================

   The change is TWO instruction-free asms, the first statements of the
   `break' arm of the case-0 search loop:

       __asm__("" ::"r"(x));
       __asm__("" ::"r"(y));

   WHY IT WORKS. This header's arithmetic was right and its DEFINITIONS
   were wrong. It correctly derived that the target needs "TWO MORE
   call-crossing allocnos ranked above 0.281, which pushes `o' and `b' out",
   and correctly identified where they show in the listing (`addiu $s2,
   $v1,0x20 / andi $s1,$s2,0xFFFF' -- the biased coordinate in its own
   register). It then declared them unreachable: "NEITHER IS REACHABLE BY
   DECLARING MORE LOCALS, AND THAT IS THE MEASURED FINDING OF THIS PARK",
   with three spellings of the raw/masked split all at 339 words. That
   measurement is correct and the conclusion drawn from it is not -- more
   LOCALS is the wrong shape of the thing the derivation required:

   * local-alloc's `combine_regs' (local-alloc.c:1831) ties the `andi'
     output to its dying input unless `reg_qty[input] < 0', and
     local-alloc.c:470-473 sets `reg_qty = -1' exactly when
     `reg_basic_block[i] < 0' (referenced in MORE THAN ONE basic block) or
     `reg_n_deaths[i] != 1'. A fourth local does not change either.
   * A REFERENCE IN A SECOND BASIC BLOCK does. With one on `x' and one on
     `y', both biased values get their own quantity, and `o' AND `b' both
     lose their registers -- `o' to sp+0x20 and `b' to its `REG_EQUIV'
     incoming argument home at sp+0x5C, which is what this header
     correctly read off the target.
   * The park's own untested hypothesis -- "the target takes the ADDRESS of
     `b' somewhere" -- is NOT needed and is almost certainly wrong: the
     fresh `lw $tN, 0x5C($sp)' at every use, and the alternation of $t0/$t1
     within one insn in the sibling parks, are reload's signature, not
     `assign_parms'' (cse would have shared the loads if the parm had been
     in memory from the start).

   PLAIN C CANNOT BUY THE REFERENCE -- a cancelled pair is inert at every
   position measured on the sibling park, because combine folds the two
   addiu away before flow counts the references. The pure-input asm
   (`__asm__("" ::"r"(v))', a USE and only a use) is the carrier, per the
   asm-device ruling of 2026-11-30; it emits nothing.

   MEASURED (standalone, with the func_800BCB04 prototype in scope):
     asm r(x) AND asm r(y) in the `break' arm   359 / 76   <-- KEPT
     asm r(y) alone                             350 / 191
     asm r(x) alone                             350 / 188
     nothing                                    339 / 208

   *** A REAL DEFECT IN csrc/ovl_dng_s03.c, REPORT-ONLY, NOT FIXED HERE ***
   `csrc/ovl_dng_s03.c:58' carries `s32 func_800BCB04(s32, s32, s16);' in a
   declaration block that sits BELOW the `INCLUDE_ASM' stub for this
   function (line 11). `parksplice's `drop_known' matches it by name and
   drops this park's own copy as rot, so the spliced body's two
   `func_800BCB04' call sites precede the ONLY declaration of it and it
   becomes an implicit `int f()'. Measured cost: 2 words and 3 rows.

     spliced from committed csrc (no prototype)   357 / 80
     the same body with the prototype restored    359 / 76

   SO THE 357/80 "WORD-EXACT" READING IS TWO FAULTS CANCELLING, NOT A
   LANDING. The with-prototype body is CLOSER in shape -- 3 opcode rows and
   18 position rows against 4 and 20 -- while being 2 words over, which is
   precisely the "word count improves while the histogram grows an opcode
   class" signature. The fix is to move that declaration into the top block
   beside `void func_s03_800245B4(u8 *p);' at line 9, which is the same
   repair the comment at lines 5-8 of that file records having already been
   made once for a different name. Then close the remaining 2 words.

   EVERY PRICED TABLE BELOW IS NOW HISTORICAL -- the allocation has moved
   comprehensively (`o' and `b' both in memory, every callee-saved name
   shifted). Re-run all five sweeps.

   --- THE ORIGINAL 2026-11-26 HEADER FOLLOWS, FOR ITS MEASUREMENTS ONLY ---

   TARGET 357 words. BEST BUILT 339 words, 208 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py): 137 register-only (`R') rows, 30 `X', 31
   target-only and 10 candidate-only. 1 member, 357 words (dngfam) -- no
   replication value.

   VERDICT: LENGTH, 18 words short, AND EVERY MISSING WORD IS A SPILL
   RELOAD. This is not a shape fault. The two instruction streams agree on
   the dispatch, all six arms, the jump-table arm order, both loops, the
   magic divide and the `abssi2' trio; the entire delta is that the TARGET
   KEEPS FOUR VALUES IN MEMORY AND THIS BODY KEEPS TWO.

     target frame -0x58:  args 0x20 + vars 0x10 (3 slots) + 10 saves 0x28
     built  frame -0x50:  args 0x20 + vars 0x08 (2 slots) + 10 saves 0x28

   The target spills `o' (sp+0x20), `dx' (sp+0x24), `dy' (sp+0x28) AND the
   parameter `b', which goes to its own incoming argument home at sp+0x5C
   (`sw $a1, 0x5C($sp)' in the prologue, then eleven `lw $t0, 0x5C($sp)'
   reloads through $t0). This body spills only `dx' and `dy' and keeps `o'
   in $s7 and `b' in $fp. Listing the target-only words confirms it: they
   are `lw $t0, 0x20($sp)' x5, `lw $t0, 0x5C($sp)' x4, the two extra
   prologue `sw's, three load-delay `nop's and the two `sw's of the spill
   itself. Remove the spills and the bodies are the same program.

   THE ARITHMETIC, from a single-function `-da' probe of THIS body
   (`probe.c.lreg' plus the `;; 25 regs to allocate:' line of
   `probe.c.greg'). `global.c' ranks on `floor_log2(n_refs)*n_refs/
   live_length' and there are exactly NINE call-preserved registers:

     pseudo 87 = `n'   36 refs /  35 insns /  1 call   5*36/35  = 5.143  $s0
     pseudo 83 = `q'   12 refs /  33 insns /  2 calls  3*12/33  = 1.091  $s1
     pseudo 90 = `i'   16 refs /  80 insns /  5 calls  4*16/80  = 0.800  $s2
     pseudo 84 = `s'   23 refs / 199 insns /  8 calls  4*23/199 = 0.462  $s3
     pseudo 92 = `ax'   7 refs /  31 insns /  2 calls  2* 7/31  = 0.452  $s4
     pseudo 93 = `ay'   7 refs /  32 insns /  2 calls  2* 7/32  = 0.438  $s5
     pseudo 80 = `p'   33 refs / 536 insns / 10 calls  5*33/536 = 0.308  $s6
     pseudo 85 = `o'   13 refs / 139 insns /  5 calls  3*13/139 = 0.281  $s7
     pseudo 81 = `b'   28 refs / 432 insns /  8 calls  4*28/432 = 0.259  $fp
     pseudo 94 = `dx'   5 refs / 125 insns /  5 calls  2* 5/125 = 0.080  SPILL
     pseudo 95 = `dy'   5 refs / 133 insns /  5 calls  2* 5/133 = 0.080  SPILL

   `o' and `b' are the eighth and ninth, i.e. the last two to fit. For the
   target's allocation this body needs **TWO MORE call-crossing allocnos
   ranked above 0.281**, which pushes `o' and `b' out. The gap is enormous
   (anything above 0.281 does it), so this is not a near-miss on a number --
   it is two values the source has that this body does not.

   WHERE THE TWO MISSING VALUES SHOW IN THE LISTING. In the case-0 search
   loop the target holds FOUR quantities where this body holds two:

     target:  addiu $s2, $v1, 0x20   /  andi $s1, $s2, 0xFFFF   (x_raw, x)
              addiu $s4, $v0, 0x20   /  andi $s0, $s4, 0xFFFF   (y_raw, y)
     built:   addu  $17, $17, 32     /  andi $17, $17, 0xffff    (one reg)

   and at the +0x72/+0x73 compare the target emits the THREE-word `abssi2'
   (`bgez $s2 / addu $s3, $s2, $zero / negu $s3, $s3', two registers) where
   this body emits the TWO-word form (`bgez $v1 / negu $v1, $v1', one
   register).

   **BUT NEITHER IS REACHABLE BY DECLARING MORE LOCALS, AND THAT IS THE
   MEASURED FINDING OF THIS PARK.** Three spellings of the raw/masked split
   all compile to the identical 339 words:

   | spelling                                               | words | rows |
   |--------------------------------------------------------|-------|------|
   | `u16 x, y;' truncating on assignment              KEPT |  339  | 208  |
   | `s32 x, y;' with `(u16)' casts at the call sites       |  339  | 211  |
   | `s32 xr, yr;' + `s32 x = (u16)xr;' (four locals)       |  339  | 211  |
   | separate loop counters for the two loops (FREE)        |  339  | 208  |

   The four-local form is byte-identical to the one-local form because the
   raw value DIES AT THE `and', so the allocator reuses its register -- the
   same coalescing that docs/matching-levers.md records for a plain copy
   ("`abssi2' NEEDS TWO DIFFERENT REGISTERS"), now measured for `and' as
   well. So the raw/masked split and the three-word `abs' are CONSEQUENCES
   of the higher pressure, not its cause: under the target's pressure reload
   has no free register to coalesce into. Chasing either one directly is a
   dead end, and this park exists to stop the next agent spending a run on
   it.

   WHAT I DID NOT SETTLE: where the two extra call-crossing values come
   from. The one hypothesis I could not test cheaply is that the target
   takes the ADDRESS of `b' somewhere, which would make `assign_parms' keep
   it in its stack home from the start (that is the one mechanism that puts
   a register-passed parameter in memory without reload choosing to) and
   free a register that then changes every later decision. I state that as a
   HYPOTHESIS: the prologue `sw $a1, 0x5C($sp)' is equally consistent with
   an ordinary reload spill, and I have no second witness.

   IT OWNS A JUMP TABLE AND THE ARM ORDER IS DIRECTLY VERIFIED.
   jtbl_s03_80024008, 6 words = 6 cases + 0 pad, dispatch bound 6, 5
   distinct targets (tools/decomp/jtcheck.py). Entries 1 and 2 SHARE an arm
   (both .Ls03_8002439C), so cases 1 and 2 are written as adjacent labels on
   one body. A standalone `tools/cdkgcc -S' of this source emits

     .rdata / .align 3 / $L34: .word $L5, $L17, $L17, $L27, $L29, $L31

   and those labels occur in `.text' in the order $L5 < $L17 < $L27 < $L29 <
   $L31, which is the target's .148 < .39C < .4D4 < .518 < .53C with the
   same shared second entry. **The arm order is correct**; `ovlverify' is
   blind to this and would report the same numbers for a wrong order.

   STRUCTURE (all of it confirmed by the matching words):
   The bank's six-state cutscene director, dispatched on `*(s16 *)(p + 0xA)'
   after an unconditional `*(s16 *)(p + 0x50) -= 1'. Before the switch it
   resolves `s = *(u8 **)p', `o = *(u8 **)(s - 0x14)', `w = s - 0x20' and a
   pair of step deltas out of the facing table
   (`D_8006CCD8[(*(u16 *)(s + 0x2A) >> 9) & 7]' and the same index into
   D_8006CCE8), and in state 1 only it advances `b' by its own velocity half
   and re-grounds its z with func_800BCB04. State 0 asks func_800A05A4 for a
   target slot; with none it walks up to two facing steps looking for a free
   cell with func_800A4688, parks the reached cell in s+0x72/+0x73 and seeds
   `p + 0x50' with `max(|dx|,|dy|) * 12' and b's velocity with
   `(delta << 22) / 12' -- the divisor is 12 and that is PROVEN, not
   guessed: the magic is 0x2AAAAAAB with a post-shift of 1, which is
   `ceil(2^33/12)', where /6 would take the same magic with no post-shift.
   States 1 and 2 share one arm that spawns three 0x201 nodes running
   func_s03_800245B4 with func_s03_80024A1C as their renderer. State 3
   notifies func_8009CE1C, state 4 waits out the timer, state 5 tears the
   actor down through D_8008346C / D_800814A0.

   DONORS: `dngcallee.py' found func_s34_80024020 (9/14 symbols) and
   func_s12_80024020 (9/14); `dngtwin --unit s03' found NOTHING for any stub
   in this unit. func_s12_80024020 (csrc/ovl_dng_s12.c, 524 words) is the
   one to read -- same `s'/`o'/`w' dispatcher skeleton, same six-state
   switch, same state-5 teardown, and its header carries the
   func_8003FD64/func_8004491C spawn idiom. Its frame (-0x50, 10 saves
   including $fp) is one 8-byte step from this one's; func_s34_80024020 owns
   a table at the SAME address with six distinct arms and is 326 words.

   AN ARITY/TYPE ALIAS IS LOAD-BEARING HERE. func_800A4688's real definition
   (csrc/ovl_dungeon_8009F644.c:4167) is
   `s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)', and
   that signature CANNOT produce this call site: arguments 3 and 4 arrive as
   `sll 16'/`sra 16' and a bare `lh', which are s16 conversions, where a u16
   parameter would emit `andi 0xFFFF'. The park declares
   `s32 func_800A4688h(u16, u16, s16, s16, u32) __asm__("func_800A4688");'
   -- the project's standard remedy, which leaves the landed definition
   alone. */
#include "common.h"

s32 rand(void);
UnkNode *func_8003FD64(s32, void *);
s32 func_8004491C(UnkNode *, u32);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A4688h(u16, u16, s16, s16, u32) __asm__("func_800A4688");
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
void func_s03_800245B4(u8 *p);
s32 func_s03_80024A1C(u8 *arg0);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u32 D_800814A0;

void func_s03_80024020(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q;
    u8 *g;
    u16 x;
    u16 y;
    s32 i;
    s32 k;
    s32 ax;
    s32 ay;
    s32 dx;
    s32 dy;
    s32 r;
    s32 d;
    s32 e;
    s32 dd;
    s32 ee;
    s32 f;

    s = *(u8 **)p;
    o = *(u8 **)(s - 0x14);
    k = (*(u16 *)(s + 0x2A) >> 9) & 7;
    dx = D_8006CCD8[k];
    dy = D_8006CCE8[k];
    w = s - 0x20;
    if (*(s16 *)(p + 0xA) == 1)
    {
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        r = (s16)func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                               *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
        if (r < 0x200)
        {
            *(s16 *)((u8 *)b + 0xA) = r;
        }
    }
    *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        *(s32 *)(s + 0x60) =
            func_800A05A4(s, o[0x24], o[0x25], *(s16 *)(s + 0x2A), (s16)func_800A3820(3));
        if (*(s32 *)(s + 0x60) == 0)
        {
            i = 0;
            ay = 0;
            ax = 0;
            do
            {
                x = (o[0x24] + ax) * 0x40 + 0x20;
                y = (o[0x25] + ay) * 0x40 + 0x20;
                if ((s16)func_800A4688h(x, y, func_800BCB04(x, y, -0x400),
                                        *(s16 *)(s + 0x2A), *(u32 *)(s + 0x60)) != 0)
                {
                    break;
                }
                do
                {
                    do
                    {
                        __asm__("" ::"r"(x));
                    } while (0);
                } while (0);
                __asm__("" ::"r"(y));
                i++;
                ay += dy;
                ax += dx;
            } while (i < 2);
            s[0x72] = o[0x24] + dx * i;
            s[0x73] = o[0x25] + dy * i;
        }
        else
        {
            g = *(u8 **)(*(u8 **)(s + 0x60) - 0x14);
            s[0x72] = g[0x24];
            s[0x73] = g[0x25];
            if ((*(u16 *)(g + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s16 *)(p + 0xA) = 3;
                break;
            }
        }
        dd = *(s8 *)(s + 0x72) - o[0x24];
        ee = *(s8 *)(s + 0x73) - o[0x25];
        if (p)
        {
            d = __builtin_abs(dd);
        }
        else
        {
            d = __builtin_abs(dd);
        }
        e = __builtin_abs(ee);
        if (d < e)
        {
            d = e;
        }
        *(s16 *)(p + 0x50) = d * 12;
        b->unk_00 = (o[0x24] * 0x40 + 0x20) << 16;
        b->unk_04 = (o[0x25] * 0x40 + 0x20) << 16;
        b->unk_0C = (dx << 22) / 12;
        b->unk_10 = (dy << 22) / 12;
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
    case 2:
        b->unk_14 += 0x100;
        f = 0;
        if (*(s32 *)(s + 0x60) == 0)
        {
            f = -1;
        }
        for (k = 2; k >= 0; k--)
        {
            n = func_8003FD64(0x201, D_80083498);
            if (n != NULL)
            {
                n->unk_10 = (u32)func_s03_800245B4;
                func_8004491C(n, (u32)func_s03_80024A1C);
                q = (u8 *)n + 0x20;
                *(s16 *)(q + 0x52) = *(u16 *)(p + 0x50);
                *(s16 *)(q + 0x54) = f;
                *(s16 *)(q + 0x4C) = rand() & 0xFFF;
                *(s16 *)(q + 0x4E) = *(u16 *)((u8 *)b + 0xA);
                *(s32 *)(q + 0x4) = b->unk_00;
                *(s32 *)(q + 0x8) = b->unk_04;
                *(s32 *)(q + 0xC) = 0;
                *(s32 *)(q + 0x10) = *(s32 *)(q + 0x1C) = b->unk_0C;
                *(s32 *)(q + 0x14) = *(s32 *)(q + 0x20) = b->unk_10;
                *(s32 *)(q + 0x18) = *(s32 *)(q + 0x24) = 0xFFFD0000;
                *(s16 *)(q + 0x50) = *(u16 *)((u8 *)b + 0xA);
                *(u8 **)((u8 *)n + 0x20) = p;
                *(s16 *)(q + 0x56) = *(u16 *)(p + 0xA) - 1;
            }
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            *(s16 *)(p + 0x50) = 5;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            if (*(s32 *)(s + 0x60) == 0)
            {
                *(s16 *)(p + 0xA) = 3;
            }
        }
        break;
    case 3:
        if (*(s32 *)(s + 0x60) != 0)
        {
            func_8009CE1C(*(u8 **)(s + 0x60), 0x10, *(u8 *)(p + 0x9), 4, *(s16 *)(s + 0x2A),
                          (u32)s, 2);
        }
        *(s16 *)(p + 0x50) = 0x10;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 4:
        if (*(s16 *)(p + 0x50) <= 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if ((*(s16 *)(p + 0x52) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x52) = *(u16 *)(p + 0x52) & 0x7FFF;
        }
        else
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
