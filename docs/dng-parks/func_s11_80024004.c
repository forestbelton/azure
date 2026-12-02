/* PARK: func_s11_80024004, csrc/ovl_dng_s11.c, agent-h263, 2026-11-26.
   UPDATED agent-s11park, 2026-12-01 (2nd visit today): 502/502 words, 57 rows.
   (was 502/140 word-exact-by-COMPENSATION; before that 481/227.)

   ===================================================================
   502/502 WORDS, 57 ALIGNED ROWS, reproduced by `parksplice' from
   committed csrc/. Down from 140. Word count UNCHANGED throughout, so
   every row below was bought without trading a word.
   ===================================================================

   SEVEN CHANGES LANDED, in the order they were measured. Each line is the
   row count of the whole body with that change added to the one above it;
   csrc/ovl_dng_s11.c is a 4 KB unit so a candidate measures in 0.11 s on the
   REAL unit and no `onefunc' standalone was needed.

     140  the park as it arrived (word-exact by compensation -- see below)
     127  (a) device out of the `break' arm into the loop's increment block,
          (b) `k = k * 16;' its own statement, (c) publish order 2,6,E,12
          with the two position expressions' ADDENDS SWAPPED
     122  (d) `r' -- a FRESH local for case 0's facing-object pointer, split
          off `q'                                               -5
     118* (e) `t' -- a FRESH local for case 1's s+0x72 / s+0x73 reads, split
          off `j'                                               -4  (*as 78
          after (d); the chain was measured in this order)
      74  (f) `ay = 0;' before `ax = 0;'                         -4
      69  (g) the device's carrier changed from `gy' to `gx'     -5
      61  (h) `if (gy) { ... } else { ... }' duplicated arm around
          `*(s16 *)(p + 0x50) = i * 4;'                          -8
      57  (i) the two `b->unk_10 = 0; b->unk_0C = 0;' stores moved BELOW
          `t = *(s8 *)(s + 0x73);'                               -4

   THE TWO BIGGEST WINS WERE IN THE TWO HOLES THE BRIEF NAMES, and neither
   tool could have found either:
   * (d), (e) and the `q++; q--;' below are CROSS-VALUE SPLITS/refs. The park
     shared one name across two unrelated values in three places. `partsweep'
     groups by the EXPRESSION ASSIGNED, so a name holding two different
     values is invisible to it -- it reported "no partition helps" at 127, 74
     and 61, correctly and uselessly. The diagnosis came from reading the R
     rows' REGISTERS: the candidate held these values in CALLEE-SAVED
     registers where the target has caller-saved `$v0'/`$v1'/`$a1', which is
     what a name that is live across a call looks like when the target's
     isn't.
   * (i) is a store order inside a block. `stmtsweep' skips any statement
     carrying `[', `->', a deref or a call, so it has never offered ANY
     statement in this body's three node-init blocks; it reported "no safe
     move helps" at 61. Derived instead from the brief's two-pointer-bases
     rule: all four stores there go through `b', so the listing's order IS
     the source order, and the listing puts the two zero stores AFTER the
     `lb $v0, 0x73($s6)'.

   `q++; q--;' AT ONE SITE IS WORTH 40 ROWS (122 -> 82 in the chain above,
   which is where (e)'s 78 comes from). `refsweep' found it the moment the
   body became word-exact and its `(abs(words-target), rows)' key was finally
   valid. It goes between `*(u16 *)(q + 0x14) |= 0xC;' and
   `*(s32 *)(q + 0x8) = ...' in the FIRST node block only -- the same pair at
   the other two `q + 0x8' sites is EXACTLY INERT on top of it (82, 82), so
   only the one device is kept.

   THE CARRIER CHANGE (g) IS THE ONE WORTH GENERALISING. The target holds the
   loop's X sum in CALLEE-SAVED `$s3' and its Y sum in CALLER-SAVED `$a1' --
   i.e. in the target the Y sum does NOT live across the loop's two calls and
   the X sum does. The device is what makes its carrier cross the calls (it is
   referenced after them), so the carrier must be the sum the target keeps
   callee-saved. `gy' was the wrong one. Measured at the same position:
     gx   502/57   <-- KEPT
     gy   502/63   (the 57 body with the carrier put back; it was 74 against
                   gx's 69 when the change was first made)
     ux   485/178  == NO DEVICE AT ALL; the masked value cannot carry it,
                   confirming the original park's `uy' row
     gx and gy together (one asm, two inputs)  525/168
     no device at all                          485/178
   So the device is still worth 17 WORDS and is still load-bearing. This was
   re-tested in case the other six changes had made `b' spill on their own.
   They had not: without the device the body is 485 words, exactly the 17
   short it was before the device existed.

   DEVICE PLACEMENT INSIDE THE BLOCK IS INERT, WHICH IS THE CLEAN CONFIRMATION
   OF THE BRIEF'S COST-2 MECHANISM. All three positions in the increment block
   measure 502/57 -- first, between `ay += dy;' and `ax += dx;', and last. It
   is which BASIC BLOCK the device inhabits that matters, not where in it.

   REJECTED, ALL MEASURED ON THIS BODY (57 rows, 502 words) UNLESS SAID:
   * the park's "listing emission order" row for the node-init block
     (1C/1E, 10, 0, 14, 4, 5, C, 8) is RE-CONFIRMED and it is much worse than
     the park's 13: 102 rows with the `q++/q--' pair kept before the 0x8
     store, and 127 with the pair before the 0x4 store (measured on the
     82-row body). The park's instruction to keep 0xC before 0x0 and 0x8
     before 0x4/0x5 stands.
   * the `+0x20' PINNED IN A LOCAL -- the park's other "three words nearer"
     row -- is still wrong, now for a measurable reason rather than a stale
     one: `j = dx * k + 0x20;' is 504/139 on the 127-body. Swapping the
     addends gets the identical grouping for nothing. Likewise pinning the
     `dx * h' product in `j' is 502/77.
   * the addends UN-swapped (the target's own evaluation order, dx*h before
     dx*k) re-measured on the 57 body: 503/58. One word LONG, from a
     load-delay `nop' that the swap lets `mflo $a2' fill. Re-measured because
     the first measurement was four changes ago; the negative held.
   * `k * 16' inline as `(k * 16) * dx' with no separate statement: 499/89
     -- THREE WORDS SHORT, `fold' reassociating again.
   * `k * 16' into `j' rather than in-place into `k': 502/57, exactly
     equivalent. The carrier does not matter here.
   * A FRESH LOCAL for the `>>8' facing index is a REGRESSION, re-measured
     twice because it looked like the same cross-value split that paid in (d)
     and (e): 94 rows on the 78-body, 73 rows on the 57-body. Putting the
     index on `t' (sharing with case 1) is exactly inert at 57. So the index
     must stay on `i'. Three roles on one name is right here and two was
     right in (e) -- neither split nor merge is a default, which is the same
     finding the b27 park recorded.
   * SPLITTING `gx'/`gy' into the loop sums plus fresh `nx'/`ny' for the
     post-loop delta and product: 83 rows on the 78-body. The merge is
     correct there.
   * DECLARATION ORDER is inert, as expected and for the documented reason:
     the frame slots ALREADY match the target (dx at 0x20($sp), dy at
     0x24($sp), `b' at its 0x54($sp) arg home, confirmed from `.lreg' --
     pseudos 93, 94 and 81 are the three that get no register). `r' declared
     first instead of after `q': 57. `ay' declared before `ax': 57. There is
     no spill in the wrong place to reorder.
     BUT THE INITIALISER ORDER IS NOT THE DECLARATION ORDER AND IS WORTH 4
     ROWS -- change (f). Declaration swap plus initialiser swap back is 61,
     so it is `ay = 0;' running first that pays, not the regno order.
   * `do { } while (0)' around `ax = 0;': depth 1 is exactly inert (57),
     depth 2 is a regression (82). Swept both because the brief says to.
   * the loop increment order `ax += dx; ay += dy;': 61 (the parked order is
     right).
   * `e = (u8 *)n + 0x20;' hoisted to the first statement of the node block:
     57, inert.
   * the duplicated-arm CONDITION at (h)'s site, all definitely-assigned
     names swept: gy 61 <- KEPT, gx 69, j 69, dx 503/75, dy 503/75, i 505/78.
     `gy' is uniquely the best and two of the six are not even word-exact.

   SWEEP FINDS REJECTED ON THE UB GATE, not on score:
   * `if (ax)' duplicated arm around `s = *(u8 **)(p + 0x0);' (devsweep, 84
     and 98 rows on two bodies) -- `ax' is assigned only inside case 0, and
     this is the FIRST statement of the function. Uninitialised read.
   * `if (k)' duplicated arm around `*(s16 *)(p + 0xA) = 2;' (devsweep, 73)
     -- `k' is assigned only in the inner switch, which is AFTER this
     statement on every path. Uninitialised read.
   * `u8 *q' -> `s32 *q' (widthsweep, 110/94 rows on two bodies, always
     word-exact and always the tool's top find) is A DIFFERENT PROGRAM: `q'
     is used as `q[0x24]', `q[0x25]' and `*(s16 *)(q + 0x1C)' etc., so every
     offset is silently scaled by 4 and the two `lbu' become `lw'. Its row
     count drops because difflib RE-ALIGNS -- the R rows fall from 102 to 56
     while the both-differ X rows rise from 9 to 33. It is the cleanest
     example in this park of a sweep's score moving the right way on the
     wrong program. The honest lever in the same place is `refsweep's
     `q++; q--;' above, which is where the 40 rows actually were.

   ALL FIVE SWEEPS WERE RE-RUN FROM SCRATCH, EACH WITH ITS OWN
   `AZURE_SCRATCH', AND EACH PRINTED ITS OWN BASE SO THE RUN COULD BE SEEN
   TO BE UNCONTAMINATED. Because every change moves the allocation, they were
   re-run on each new body rather than once; the stale runs were killed BY PID
   (never by pattern) and their numbers discarded. Bases confirmed at 140,
   127, 74, 61 and 57 respectively, matching the body each was given.
     on the 140 body: widthsweep 110 (UB -- see above), stmtsweep 136,
       devsweep 136, refsweep 96 after round 1, partsweep empty
     on the 127 body: refsweep 87 (`q++; q--;' -- KEPT, 40 rows), devsweep 90
       safe / 92 UB, stmtsweep 123, widthsweep 94 (UB), partsweep empty
     on the 74  body: devsweep 67 (`if (gy)' -- KEPT, 8 rows), refsweep 73,
       widthsweep 73, stmtsweep and partsweep empty
     on the 61  body: refsweep "no cancelled pair helps", devsweep "no
       wrapper helps", stmtsweep "no safe move helps", partsweep and
       widthsweep empty
     on the 57  body: ALL FIVE EMPTY -- devsweep "no wrapper helps",
       stmtsweep "no safe move helps", partsweep "no partition helps",
       widthsweep "no width change helps", refsweep "no cancelled pair
       helps". An empty sweep means the sweeps found nothing, not that there
       is nothing: the two holes the brief names (cross-value partitions and
       cross-block statement placement) are exactly where four of this
       visit's seven changes came from, and clusters 2 and 3 below are both
       in those holes.
   So THREE of the seven changes came from a sweep (c/h and the `q' pair) and
   FOUR came from reading the diff's registers and the target's listing. Two
   of the sweeps' own top finds across the run were undefined behaviour or a
   different program.

   WHAT THE 57 ROWS STILL ARE, for the next visit. 33 R (register-only), 12
   X, 8 + and 8 -, in four clusters:
   1. ~20 rows: a CALLEE-SAVED PERMUTATION in the loop and the abs block.
      Candidate i=$s3, ax=$s5, ay=$s4, x-sum=$s2; target i=$s2, ax=$s4,
      ay=$s5, x-sum=$s3. From `.greg' the allocation ORDER is
      `330 86 334 89 91 96 88 92 125 369 90 95 387 98 97 99 120 100 168 83 84
      80 166 81 85 178 180 93 94 321 82 210 290' and `ax'/`ay' are pseudos 99
      and 100 with 7 refs over 33 and 34 insns -- so close that their relative
      rank is a tie-break, and they need to SWAP. NOTE the brief's priority
      formula `floor_log2(refs)*refs*10000/live_length` does NOT reproduce
      this printed order from the `.lreg' numbers (it gives 26666, 5000, 20000
      for ranks 0, 1, 2 -- not monotonic), so do not solve with it here; the
      `.lreg' figures are pre-local-alloc. Read the printed order instead.
   2. ~10 rows: the publish block's mult/mflo ORDER. The target computes
      `dx * h' before `k * 16'; the separate `k = k * 16;' statement forces
      the `sll' first. The two spellings that fix the order both cost a word
      (see rejected rows). This is the one place where the body is shaped
      differently from the target rather than just coloured differently.
   3. ~12 rows: at all three node-init blocks the 0xC08080 / 0x606060 /
      0x808080 `ori' and its `sw ..., 0xC(...)' are emitted ~7 words EARLIER
      than the target's, and `e = (u8 *)n + 0x20;' ~19 words LATER. Same
      registers, pure position. Entangled with the `q++/q--' device: every
      reordering tried so far pays more than it buys.
   4. 2 rows: the `>>8' index in `$s3' where the target has `$a1'. Both
     splits of it are regressions (above), so this one is a consequence of
     cluster 1 rather than its own fault.


   ===================================================================
   THE 502/140 BODY WAS WORD-EXACT BY COMPENSATION, NOT BY SHAPE, AND
   BOTH HALVES OF THE COMPENSATION ARE NOW CLOSED. 502/502, 127 rows.
   ===================================================================

   THREE CHANGES, each measured on this unit copy (0.11 s a candidate --
   csrc/ovl_dng_s11.c is a 4 KB unit, so no onefunc standalone is needed):

     1. the pure-input device MOVED out of the inner `break' arm to the END
        OF THE LOOP BODY (after `ax += dx;'), i.e. into the increment block
        the target already has.                        502/140 -> 500/139
     2. `k = k * 16;' as its own statement before the publish block, with
        the stores reading `dx * k' / `dy * k'.        500/139 -> 503/149
     3. the publish order `0x2, 0x6, 0xE, 0x12' AND the two position
        expressions written with the ADDENDS SWAPPED,
        `(dx * k + 0x20) + ((o[0x24] + dx * h) << 6)'. 503/149 -> 502/127

   HOW THE COMPENSATION WAS FOUND, because the 140-row figure hid it.
   The 140-row body was +2 words in one place and -2 in another:

   * +2: THE DEVICE'S OWN BASIC BLOCK. `bnez $v0, 0xc4' (the loop exit test)
     branched to the asm's block at 0xc4, which was `j 0x180' + `nop' -- a
     TRAMPOLINE, because `jump.c' only redirects a branch through a block and
     deletes it when the block holds nothing but the jump. This is exactly
     cost 2 of the brief's "instruction-free is not free", and the remedy was
     the one the brief names: put the device in a block the TARGET ALREADY
     HAS. The loop's increment block is that block -- it already exists and
     already ends in the loop-back branch -- and the reference it supplies is
     still in a SECOND basic block from `gy's set, so the `combine_regs' tie
     still breaks and `b' still spills to 0x54($sp). Verified: the 500-word
     body still reloads `b' from 0x54($sp) three times in the publish block.
   * -2: THE PUBLISH BLOCK SHARED A SHIFT. Per-region histogram of
     0x2427C..0x2430C (target 37 words, candidate 35) read exactly
     `lw +2 / sll +1 / nop -1'. The target computes `k * 16' ONCE
     (`sll $v1, $a1, 4') and multiplies dx and dy by it, then computes
     `dx * 16' and `dy * 16' as two further shifts off reloaded dx/dy. The
     candidate reassociated `dx * (k * 16)' to `(dx * 16) * k' and REUSED the
     `dx * 16' shift for both the product and the `b + 0xE' store -- one word
     saved, twice.

   THE PER-REGION HISTOGRAM IS WHAT MADE THIS SOLVABLE, and it is worth the
   note: the WHOLE-BODY count was 502 == 502, i.e. zero, with the +2 and the
   -2 cancelling. Cutting at the `jal' boundaries and histogramming inside the
   publish region alone named all three faults (`lw', `sll', `nop') at once.
   Then each candidate was driven to histogram equality rather than to a row
   count:
     P1 device at end of loop body   500/139   lw -2, sll -1, nop +1
     P3 = P1 + `k = k * 16;'         503/149   lw +1, everything else EXACT
     V2 = P3 + order 2,6,E,12        503/127   nop +1, everything else EXACT
     V5 = V2 + addends swapped       502/127   histogram EXACT
   The last step is the brief's `fold' entry read backwards. `fold'
   reassociates `a + CONST + b' so the constant attaches to the LAST operand,
   so `(... << 6) + (dx * k + 0x20)' emitted `sll; addiu 32; addu' -- the
   +0x20 folded onto the LEFT accumulator -- where the target emits
   `addiu $v1, $a1, 0x20' then `addu $v0, $v0, $v1'. Writing the product term
   FIRST makes the shifted term the last operand instead, and the constant
   stays on the product where the target has it. That also freed the `mflo
   $a2' to fill the `lbu $v0, 0x24($s7)' load shadow, which is the `nop' the
   histogram was complaining about -- a load shadow can only be filled by a
   scheduler (`mips.md' declares no load delay slot), so this was the only
   kind of change that could close it.

   BOTH OF THE PARK'S "THREE WORDS NEARER AND 28 ROWS WORSE" ENTRIES WERE
   THE RIGHT MECHANISM AND THE PREVIOUS HEADER WAS RIGHT TO FLAG THEM.
   `k = k * 16' as its own statement and the `+0x20' pinned out of the fold
   are exactly changes 2 and 3. They measured as regressions at 481 words
   because the publish block could not be judged while the body was 21 words
   short; at 500 they are +3 and the stale table's DIRECTION was correct.
   The one thing the old table got wrong is the carrier: pinning the `+0x20'
   in a LOCAL (`j = dx * k + 0x20;') measures 504/139 on this body -- two
   words WORSE -- while swapping the addends gets the same grouping for
   nothing. Measured, not reasoned.


   ===================================================================
   THE 21-WORD DEFICIT IS CLOSED, AND THE CAUSE WAS SHARED WITH TWO
   OTHER PARKS (func_s03_80024020 and func_s05_8002401C).
   ===================================================================

   502/502 words, 140 aligned differences, reproduced by `parksplice' from
   committed csrc/ (was 481/227). The change is ONE instruction-free asm:

       __asm__("" ::"r"(gy));

   as the first statement of the `break' arm of the case-0 search loop.

   WHY IT WORKS, derived from the gcc source and not swept for.
   The old header's reading -- "the target SPILLS the `b' parameter to its
   incoming home slot and this body keeps it in $s8", 17 of the 21 missing
   words -- was CORRECT. What it got wrong was WHY, and so what to look for.
   It called the x-sum's register "a find_reg scan-order question in global.c
   [that] was not resolved", and it recorded "a ninth call-crossing value in
   the loop, added deliberately as a diagnostic ... NONE of them spills `b'".
   Those diagnostics failed because they added LOW-PRIORITY allocnos, which
   rank BELOW `b' and so cannot displace it. The quantity the target has and
   this body lacked is high-priority and specific:

   * `gy' (the biased `((o[0x25] + ay) << 6) + 0x20') and `uy' (the masked
     value) are ONE quantity here and TWO in the target.
   * local-alloc's `combine_regs' (local-alloc.c:1831) ties the `andi'
     output to its dying input unless `reg_qty[input] < 0`, and
     local-alloc.c:470-473 sets `reg_qty = -1` exactly when
     `reg_basic_block[i] < 0' (the pseudo is referenced in MORE THAN ONE
     basic block) or `reg_n_deaths[i] != 1'.
   * So a REFERENCE TO `gy' IN A SECOND BASIC BLOCK breaks the tie, `gy'
     becomes a tenth conflicting call-crossing allocno, and `b' -- which was
     the ninth and last to fit -- loses its register and goes to its
     `REG_EQUIV' memory, i.e. its incoming argument home at 0x54($sp).
   * THE DIRECTION IS ONE-WAY, which is the fact that unlocks this. The tie
     is decided by local-alloc, whose `combine_regs' looks only at
     reg_qty / reg_basic_block / reg_n_deaths and NOT at global pressure;
     global_alloc and reload run after. So "the untied coordinate is an
     artefact of the target's own higher pressure" (which the s05 park
     offered as its blocking hypothesis) is not possible: tie first, spill
     second.

   PLAIN C CANNOT BUY THE REFERENCE HERE, AND THAT IS MEASURED. A cancelled
   pair (`gy++; gy--;') is INERT at every position tried on the sibling park
   -- combine folds the pair away before flow counts the references -- so the
   instruction-free pure-input asm (`__asm__("" ::"r"(v))', a USE and only a
   use, per the asm-device ruling of 2026-11-30) is the device that delivers
   it. It emits nothing, so it lands without asking.

   PLACEMENT AND CARRIER BOTH MATTER, measured on the standalone:
     gy in the `break' arm      502 / 140   <-- KEPT, word-exact
     gx in the `break' arm      502 / 140
     gy after the `if'          500 / 139   (two words SHORT)
     uy in the `break' arm      483 / 228   (the masked value is the wrong
                                             carrier -- it is the tie's
                                             OUTPUT, not its input)
     nothing                    481 / 227

   EVERY PRICED TABLE BELOW IS NOW HISTORICAL. The allocation has moved
   comprehensively: `b' is in memory, every callee-saved name has shifted,
   and the body is word-exact for the first time, so its 140 rows mean
   something and `refsweep's `(abs(words-target), rows)' key is finally
   valid. Re-run all five sweeps before believing any rejected row below --
   in particular the two entries marked "THREE WORDS NEARER the target and
   28 rows worse", which were explicitly recorded as the first thing to
   retry once the spill was solved.

   --- THE ORIGINAL 2026-11-26 HEADER FOLLOWS, FOR ITS MEASUREMENTS ONLY ---

   TARGET 502 words. BEST BUILT 481 words, 227 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py, which counts register-only R rows in that
   total); ovlverify reports 425 masked on the same body, which is the
   position-by-position inflation of a 21-word deficit -- use the aligndiff
   figure.
   1 member, 502 words (tools/decomp/dngfam.py) -- no replication value.
   This unit owns NO jump table (JTCHECK.txt: 0 tables); the four-arm switch
   on p + 0xA is a COMPARE CHAIN in the listing (beq 1, slti 2, beqz 0, then
   beq 2 / beq 3), and this body reproduces that chain exactly.

   VERDICT: LENGTH, and the whole deficit is ONE allocation decision.
   The target SPILLS the `b' parameter to its incoming home slot and this
   body keeps it in $s8. The target prologue has `sw $a1, 0x54($sp)' and
   twelve `lw $t0, 0x54($sp)' reloads (13 words touching 0x54($sp), plus four
   load-delay `nop's the reloads force) -- 17 of the 21 missing words. The
   remaining four sit in the b + 0x2 / 0xE / 0x6 / 0x12 publish block, where
   fold reassociates the +0x20 differently (see the table).
   Everything else is in place: the diff is 33 delete rows against 12 insert
   rows, and every structural row -- opcodes, immediates, displacements,
   branch polarities, call targets, relocated symbols -- already agrees. The
   register renaming through the body (this body p/s/o = $s7/$s5/$s6 against
   the target fp/$s6/$s7) is the downstream wake of that one spill, not an
   independent fault.

   THE MECHANISM, as far as it was established.
   In case 0 the target uses NINE callee-saved registers inside the two-call
   loop: $s0 uy, $s1 ux, $s2 i, $s3 the x sum, $s4 ax, $s5 ay, $s6 s, $s7 o
   and $fp p. `b' conflicts with all nine, there are only nine callee-saved
   registers, so `b' loses and reload homes it. In this body the x sum shares
   a register with ux (they do not conflict -- the sum dies at the mask), so
   the loop needs only EIGHT and $s8 is left over for `b'. Read off -da:
   `;; Register dispositions' for this body is 80 in 23, 81 in 30, 82 in 6,
   83 in 21, 84 in 22, 85/86/90/94/102 in 16, 87/93/101 in 17, 88/98 in 18,
   89 in 19, 97 in 20 -- nine registers, nothing spilled but dx and dy.
   WHAT WAS NOT ESTABLISHED: why the target gives the x sum its own register
   when the two allocnos do not conflict. That is a find_reg scan-order
   question in global.c and it was not resolved. The claim that the x sum is
   the ninth value is an INFERENCE from the target listing, not a measurement.

   WHAT WAS RULED OUT, all measured, all at 481 words:
   * allocation PRIORITY via declaration order. Fifteen permutations of the
     twenty-local declaration block (14 random plus full reverse) all build
     481 words; rows move 227/233/237/240/241/243 but the spill never
     appears. Per docs/matching-levers.md that rules declaration-order
     ranking out as the cause here.
   * loop SHAPE. for/while/do forms, the increment order, the func_800BCB04
     result in a local, the mask inline at the call sites, the mask as a u16
     local: 227-230 rows, all 481 words.
   * the x/y sum variable. Twenty permutations of which scratch local holds
     the two sums (j, gx, gy, h, k crossed pairwise): 224-257 rows, every one
     481 words. `j' for x and `gy' for y is the best at 224 but it is NOT
     banked below, because 224 was measured against a body with the live
     21-word fault and this project has retracted four facts of exactly that
     shape. The body as parked uses gx/gy and reads 227.
   * one scratch local per axis doing all six jobs (loop sum, the dx*i/q[]
     difference, and the h/k multipliers), which is what the target register
     pattern suggests: 227 rows, 481 words.
   * a ninth call-crossing value in the loop, added deliberately as a
     diagnostic: *(s16 *)(s + 0x2A) hoisted into a local is 483/265,
     *(s32 *)(s + 0x60) hoisted is 480/226, both hoisted is 482/271. NONE of
     them spills `b', which is why the mechanism above is marked an
     inference: the simple count does not predict the spill.
   * preamble order and the D_8006CCD8/D_8006CCE8 index spelling: a separate
     local for the >>8 index 241, the mask folded into the index 240, the
     p + 0x50 decrement first 263 (482 words), w computed last 227, the
     array-ref form D_8006CCD8[i * 2] 227.

   MEASURED SPELLING FACTS THAT DID MOVE THIS BODY, in the order they landed,
   each one priced against the body as it stood at that moment -- so each
   figure prices that change PLUS the live spill fault, and only the
   DIRECTION should be trusted:
   * the two loop x/y values must be TWO locals each -- an s32 sum and a
     masked value -- not one. One local is `ori $sN, $sN, 0x20' where the
     target has `addiu $sM, $vN, 0x20', because combine rewrites
     (plus (ashift X 6) 32) into an IOR once nonzero_bits proves the low six
     bits clear (combine.c, the PLUS arm of simplify_rtx, "If we are adding
     two things that have no bits in common"). Storing the sum into a local
     that is referenced in another basic block defeats both the IOR rewrite
     and local-alloc's tie: combine_regs refuses to tie when the SET reg has
     reg_qty == -1, which is what a multi-block local has. 249 rows one local,
     243 two.
   * __builtin_abs on the y value gets its register-to-register copy back for
     free once the sums are split -- the same change, same 243 figure.
   * the inner switch case 1 must assign a LOCAL in both arms and store it
     once, not store in both arms: 240 against 243. jump.c then hoists one
     constant set above the comparison, which is what the target emits
     (`addu $v1, $a1, $zero' in the beqz delay slot).
   * and the arms of that if must be written != / == rather than == / !=:
     238 against 240. Same program, and gcc hoists the OTHER arm each way.
   * the two *(s8 *)(s + 0x72) / 0x73 reads must go through an s32 local:
     228 against 238, and TWO WORDS, which is the one real word fault this
     body had. Written inline the s16 destination narrows the computation and
     combine merges the sign-extension into the shift, giving
     lbu + sll 0x18 + sra 0x12 where the target has lb + sll 6.
   * spawn B e + 0x48 first instead of last: 227 against 228.

   SPELLINGS MEASURED AND REJECTED:
   * the q publish block in the listing emission order (1C/1E, 0x10, 0x0,
     0x14, 0x4, 0x5, 0xC, 0x8) instead of this body order: 241, WORSE by 13.
     Keep 0xC before 0x0 and 0x8 before 0x4/0x5 as parked.
   * the b + 0x2 / 0x6 publish with the +0x20 pinned in a local
     (j = dx * (k * 16) + 0x20): 484 words / 255 rows. THREE WORDS NEARER the
     target and 28 rows worse. k = k * 16 as its own statement is 484 / 230,
     also three words nearer. Both move the word count the right way and the
     rows the wrong way, which is the signature docs/matching-levers.md calls
     a fix that is worse alone and may be necessary in combination -- the
     combination with a spilled `b' was never reachable, so this is the first
     thing to retry if the spill is solved.
   * the trailing form ... + dx * (k * 16) + 0x20 (no parentheses): 481 / 254.
   * the two b + 0xE / 0x12 stores after both position stores: 482 / 231.

   THINGS A LATER READER SHOULD NOT RE-DERIVE.
   * THE DONOR is func_s06_80024004 (csrc/ovl_dng_s06.c, 503 words), found by
     dngcallee.py at 10 of 13 symbols with a clean gap to the 8/13 tier.
     dngtwin found NOTHING for either stub in this unit at ratio 0.70 and
     xsibs was not needed. The donor is the same (u8 *p, UnkVec *b, u8 *c)
     0x312 spawner: same preamble (s, o, w, the D_8006CCD8/D_8006CCE8 facing
     pair out of *(u16 *)(s + 0x2A) >> 8, the p + 0x50 countdown), the same
     __builtin_abs / "if (i < j) i = j" / "p + 0x50 = i * 4" block, the same
     q publish block, and the same case-0xFF teardown (D_8008346C = 0,
     *(u16 *)(p - 0x2) |= 0x8000, D_800814A0 |= 0x8000) which is case 3 here.
     Its frame is -0x58 with ten saves against this body -0x50 with ten, and
     the donor spills `c' where this one spills `b', so NO allocation fact
     transfers from it. Every shape fact did.
   * func_800A4688 has a real definition at csrc/ovl_dungeon_8009F644.c:4167,
     `s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)', and it
     is declared NOWHERE in include/. That prototype is WRONG for this call
     site: arguments 3 and 4 arrive sign-extended (sll/sra on the
     func_800BCB04 result, lh on *(s16 *)(s + 0x2A)), where u16 parameters
     would emit andi and lhu. The unit-local alias in the DECLARATIONS block
     below is the project fix and it is load-bearing.
   * the three arms of the inner switch on i are 0, 1 and default with
     h/k = 0/2, 0/3 and 1/0; the default also re-reads p + 0x50 and
     subtracts 2, which is why *(s16 *)(p + 0x50) = i * 4 has to be written
     BEFORE the switch even though case 0 overwrites it with 0.
   * the 7-argument func_8009CE1C call in case 2 passes 0x13 and 2 where the
     donor passes 8 and 4; the 7th argument is 2 and the target reuses the
     register that holds *(s16 *)(p + 0xA), which is 2 on that path, so the
     literal and the field read are indistinguishable here.

   relcand.py reports ok on this body: every %hi data symbol and every jal
   target matches the listing (7 data symbols, 18 calls, 0 mismatches,
   re-run on the 57-row body). relocheck needs a build and was NOT RUN.

   `aligndiff --strict' now reads 57 as well, the SAME as the default mode.
   On the 140-row body it read 231. That gap was the positionwise inflation
   of the +2/-2 compensation described at the top; with the stream the right
   length in both regions there are no transposed words left to double-count.
   This unit owns NO jump table (JTCHECK.txt: 0 tables), so there is no
   4-mod-8 rodata question here.

   DECLARATIONS
   s32 rand(void);
   UnkNode *func_8003FD64(s32, void *);
   void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
   s32 func_800A56E0(s32);
   s32 func_800BCB04(s32, s32, s16);
   s32 func_800A4688_s(s32, s32, s16, s32, s32) __asm__("func_800A4688");
   void func_s11_800247DC(u8 *p, UnkVec *b, u8 *c);
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s32 D_8008346C;
   extern u8 D_80083498[];
   extern u32 D_800814A0;
   extern u8 D_800DE9D0[];
   extern u8 D_800DEC28[];
   END DECLARATIONS */
void func_s11_80024004(u8 *p, UnkVec *b, u8 *c)
{
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q;
    u8 *r;
    u8 *e;
    UnkNode *n;
    s32 i;
    s32 j;
    s32 t;
    s32 dx;
    s32 dy;
    s32 gx;
    s32 gy;
    s32 h;
    s32 k;
    s32 ax;
    s32 ay;
    s32 ux;
    s32 uy;

    s = *(u8 **)(p + 0x0);
    o = *(u8 **)(s - 0x14);
    w = s - 0x20;
    i = *(u16 *)(s + 0x2A) >> 8;
    dx = *(s16 *)((i & 0xE) + (s32)D_8006CCD8);
    dy = *(s16 *)((i & 0xE) + (s32)D_8006CCE8);
    *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (*(s32 *)(s + 0x60) == 0)
        {
            ay = 0;
            ax = 0;
            for (i = 0; i < 2; i++)
            {
                gx = ((o[0x24] + ax) << 6) + 0x20;
                gy = ((o[0x25] + ay) << 6) + 0x20;
                ux = gx & 0xFFFF;
                uy = gy & 0xFFFF;
                if ((s16)func_800A4688_s(ux, uy, (s16)func_800BCB04(ux, uy, -0x400),
                                         *(s16 *)(s + 0x2A), *(s32 *)(s + 0x60)) != 0)
                {
                    break;
                }
                ay += dy;
                ax += dx;
                __asm__("" ::"r"(gx));
            }
            gx = dx * i;
            gy = dy * i;
        }
        else
        {
            r = *(u8 **)(*(s32 *)(s + 0x60) - 0x14);
            gx = r[0x24] - o[0x24];
            gy = r[0x25] - o[0x25];
            if ((*(u16 *)(r + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s16 *)(p + 0xA) = 2;
                *(s16 *)(p + 0x50) = 0;
                break;
            }
        }
        i = __builtin_abs(gx);
        j = __builtin_abs(gy);
        if (i < j)
        {
            i = j;
        }
        if (gy)
        {
            *(s16 *)(p + 0x50) = i * 4;
        }
        else
        {
            *(s16 *)(p + 0x50) = i * 4;
        }
        switch (i)
        {
        case 0:
            h = 0;
            k = 2;
            *(s16 *)(p + 0x50) = 0;
            break;
        case 1:
            h = 0;
            k = 3;
            if (*(s32 *)(s + 0x60) != 0)
            {
                j = 1;
            }
            else
            {
                j = k;
            }
            *(s16 *)(p + 0x50) = j;
            break;
        default:
            h = 1;
            k = 0;
            *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 2;
            break;
        }
        k = k * 16;
        *(s16 *)((u8 *)b + 0x2) = (dx * k + 0x20) + ((o[0x24] + dx * h) << 6);
        *(s16 *)((u8 *)b + 0x6) = (dy * k + 0x20) + ((o[0x25] + dy * h) << 6);
        *(s16 *)((u8 *)b + 0xE) = dx * 16;
        *(s16 *)((u8 *)b + 0x12) = dy * 16;
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
        *(s16 *)((u8 *)b + 0xA) =
            func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                          *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
        if (*(s16 *)((u8 *)b + 0xA) >= 0x200)
        {
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)(*(u8 **)(w + 0x8) + 0xA);
        }
        n = func_8003FD64(0x112, D_80083498);
        if (n != NULL)
        {
            q = (u8 *)n->unk_0C;
            n->unk_10 = (u32)func_s11_800247DC;
            e = (u8 *)n + 0x20;
            *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00;
            *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04;
            *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08;
            *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x1000;
            *(s16 *)(q + 0x10) = 0x60;
            *(s32 *)(q + 0xC) = 0xC08080;
            *(u8 **)(q + 0x0) = D_800DE9D0;
            *(u16 *)(q + 0x14) |= 0xC;
            q++;
            q--;
            *(s32 *)(q + 0x8) = *(s32 *)(D_800DE9D0 + 0x4);
            *(u8 *)(q + 0x4) = 0;
            *(u8 *)(q + 0x5) = 0;
            *(u8 **)e = p;
            *(s16 *)(e + 0x48) = rand() & 3;
            *(s16 *)(e + 0x4E) = (rand() & 3) + 8;
            *(s16 *)(e + 0x4A) = (rand() & 7) + 0xC;
            *(s16 *)(e + 0x4C) = 0;
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            if (*(s32 *)(s + 0x60) != 0)
            {
                *(s16 *)(p + 0x50) = 4;
                *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
                t = *(s8 *)(s + 0x72);
                *(s16 *)((u8 *)b + 0x2) = (t << 6) + 0x20;
                t = *(s8 *)(s + 0x73);
                b->unk_10 = 0;
                b->unk_0C = 0;
                *(s16 *)((u8 *)b + 0x6) = (t << 6) + 0x20;
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    q = (u8 *)n->unk_0C;
                    n->unk_10 = (u32)func_s11_800247DC;
                    e = (u8 *)n + 0x20;
                    *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00;
                    *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04;
                    *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08;
                    *(s16 *)(q + 0x1C) = 0x2000;
                    *(s16 *)(q + 0x1E) = 0x2800;
                    *(s16 *)(q + 0x10) = 0x20;
                    *(s32 *)(q + 0xC) = 0x606060;
                    *(u8 **)(q + 0x0) = D_800DE9D0;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DE9D0 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(u8 **)e = p;
                    *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50);
                    *(s16 *)(e + 0x4E) = 8;
                    *(s16 *)(e + 0x4A) = 8;
                    *(s16 *)(e + 0x4C) = 0;
                }
                for (i = 0x3C; i >= 0; i--)
                {
                    n = func_8003FD64(0x312, D_80083498);
                    if (n != NULL)
                    {
                        q = (u8 *)n->unk_0C;
                        n->unk_10 = (u32)func_s11_800247DC;
                        *(s16 *)((u8 *)n->unk_08 + 0x2) =
                            *(u16 *)((u8 *)b + 0x2) + (rand() & 0x3F) - 0x20;
                        *(s16 *)((u8 *)n->unk_08 + 0x6) =
                            *(u16 *)((u8 *)b + 0x6) + (rand() & 0x3F) - 0x20;
                        *(s16 *)((u8 *)n->unk_08 + 0xA) =
                            *(u16 *)((u8 *)b + 0xA) - (rand() & 0x1F);
                        *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x800;
                        *(s16 *)(q + 0x10) = 0x60;
                        *(s32 *)(q + 0xC) = 0x808080;
                        *(u8 **)(q + 0x0) = D_800DEC28;
                        *(u16 *)(q + 0x14) |= 0xC;
                        *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                        *(u8 *)(q + 0x4) = 0;
                        *(u8 *)(q + 0x5) = 0;
                        *(s32 *)((u8 *)n->unk_08 + 0xC) = dx * (rand() << 3);
                        *(s32 *)((u8 *)n->unk_08 + 0x10) = dy * (rand() << 3);
                        *(s32 *)((u8 *)n->unk_08 + 0x14) = -0x80001 - rand();
                        e = (u8 *)n + 0x20;
                        *(u8 **)e = p;
                        *(s16 *)(e + 0x48) = 2;
                        *(s16 *)(e + 0x4E) = (rand() & 7) + 8;
                        *(s16 *)(e + 0x4A) = 0x10;
                        *(s16 *)(e + 0x4C) = 0;
                    }
                }
            }
            else
            {
                *(s16 *)(p + 0x50) = 4;
                *(s16 *)(p + 0xA) = 3;
            }
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        break;
    case 2:
        if (*(s16 *)(p + 0x50) <= 0)
        {
            if (*(s32 *)(s + 0x60) != 0)
            {
                func_8009CE1C(*(u8 **)(s + 0x60), 0x13, *(u8 *)(p + 0x9), 2, *(s16 *)(s + 0x2A),
                              (u32)s, 2);
            }
            *(s16 *)(p + 0x50) = 0x10;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 3:
        if ((*(s16 *)(p + 0x52) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x52) = *(u16 *)(p + 0x52) & 0x7FFF;
        }
        else if (*(s16 *)(p + 0x50) <= 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
