/* PARK: func_s11_80024004, csrc/ovl_dng_s11.c, agent-h263, 2026-11-26.

   ===================================================================
   VISIT 4, agent-s11v4, 2026-12-01: NO CODE CHANGE -- AND THE k16 / k
   REGISTER CLUSTER IS NOW CLOSED BY A PROOF RATHER THAN BY A SWEEP.
   The body still measures 502/502 words, 13 aligned rows (ovlverify on
   the real unit: 25 differing, masked) from a pristine `parksplice' of
   committed csrc/. The body is BYTE-IDENTICAL to the one all five
   sweeps were run on, so every verdict below still stands unchanged.
   ===================================================================

   THE PARK'S STATED MECHANISM FOR THE 3 SWAP ROWS WAS WRONG IN BOTH
   HALVES. The header said `k is a CALLER-SAVED local quantity in $a1
   that any extra pseudo displaces to $a0'. Measured from `.lreg' and
   `.greg' taken on an `onefunc' standalone, so the parse is scoped to
   one `;; Function' section by construction:

   * k CROSSES ZERO CALLS. `.lreg' prints `Register 98 used 9 times
     across 24 insns; dies in 2 places' with NO `crosses N calls'
     clause. By global.c:927 k is therefore eligible for the WHOLE
     caller-saved set, and the $a1 / $a0 / $v1 choice is not a
     calls-crossed question at all.
   * IT IS NOT A PRIORITY QUESTION EITHER. `find_reg' scans hard regs
     in ASCENDING NUMBER -- MIPS defines no REG_ALLOC_ORDER -- and
     takes the first one not in `used'. k lands in $a1 only because
     $v0, $v1 AND $a0 are ALL blocked:
       $v0 (2): a hard conflict, present on every body measured here.
       $v1 (3): held by `j' = allocno 91, which is allocated FOURTH
                where k is eighth, and which CONFLICTS with k. j in
                $v1 is also what the target has.
       $a0 (4): a HARD CONFLICT, and it exists for exactly ONE reason:
                `k = k * 16;' UPDATES k IN PLACE, so k is still live at
                word 170, where sched1 has placed
                `(set (reg:SI 4 a0) (const_int 768))' -- the argument
                of `func_800A56E0(0x300)'.
   * PROVED BY DELETING THE CALL (a diagnostic, never a candidate).
     With `func_800A56E0(0x300);' removed and the in-place
     `k = k * 16;' kept, k's hard conflicts lose 4, `98 preferences: 4'
     appears, and k lands IN $a0 -- word 18 `srl a0,v0,0x8', word 162
     `sll a0,a0,0x4' -- while j still holds $v1 (`91 in 3'). So that
     one call argument is the whole of k's claim on $a1.

   THE CONTRADICTION, WHICH IS WHY NO CARRIER CAN WIN:
     R1. k in $a1 requires the $a0 hard conflict, which requires k to
         be LIVE PAST word 170.
     R2. `k * 16' in a register OTHER than k requires k's last read to
         be the `sll' at word 162, which is BEFORE word 170.
   R1 and R2 cannot both hold, and no statement in the publish block
   reads k after the 0x300 setup.

   HOW THE TWO HALVES COME APART, so the next reader can see the prize:
   * `k16 = j' -- the existing $v1 global -- is the best carrier, at
     502/18, and its 18 rows split 7 + 11. The 7 are ONE allocation
     fact: k is in $a0, so words 18, 19, 140, 142, 146, 150 and 162 all
     read $a0 where the target reads $a1. Words 164 and 165 -- two of
     fault 1's three rows -- CLOSE COMPLETELY: it emits `mult $t0,$v1'
     and `mflo $a1', byte-identical to the target. So if k could be put
     back in $a1 this body would be 502/11, BETTER than the parked 13,
     with only the fold cluster left. That is the prize, and R1/R2 is
     why it is unreachable.
   * A BLOCK-LOCAL carrier is worse than `j' for a SECOND, independent
     reason the park had not named, and it is a PREFERENCE mechanism,
     not a conflict one. `set_preference' (called at global.c:1358,
     body at :1545) strips ONE level when
     `GET_RTX_FORMAT (GET_CODE (src))[0] == 'e'', so for
     `(set (reg m) (ashift (reg k) (const_int 4)))' the source becomes
     `(reg k)'; m is already local-allocated, so k acquires
     `hard_reg_preferences |= $v1'. `prune_preferences' then puts $v1
     into `regs_someone_prefers[j]', because k conflicts with j and is
     LOWER priority, so j skips $v1 in find_reg's pass 0 and takes $a2
     -- and k, now preferring $v1 and no longer blocked on it, takes
     $v1 ITSELF. The `sll' is in place again at the register level.
     Dumped and confirmed on `m = k << 4' with a fresh local:
     `98 preferences: 3 4', `91 in 6', `98 in 3', 503/28 -- which
     reproduces this park's own `fresh m 503/28' exactly.
     AND THE +1 WORD THERE IS NOT THE CARRIER: it is the D_8006CCD8
     base address, which stops being split across the prologue (`lui'
     at word 3 plus `addiu' at word 15, as the target has) and comes
     out as a `lui'/`addiu' pair at words 19-20 instead.
   * `m = (k << 3) << 1' as a NAMED carrier does NOT dodge
     `set_preference': combine merges the nested shifts before global
     alloc, so it measures 503/28, identical to `m = k << 4' and to
     `m = k * 16'. This park's inline finding that a shift blocks
     `fold' does NOT transfer to blocking `set_preference'.

   EVERY DEVICE THAT COULD MANUFACTURE A READ OF k AFTER WORD 170 IS
   RULED OUT, AND TWO OF THEM BY CONSTRUCTION:
   * A bare `__asm__("")' and a pure input `__asm__("" ::"r"(k))' are
     FULL SCHEDULING BARRIERS (sched.c:1987 covers ASM_INPUT and any
     output-less ASM_OPERANDS), so sched1 CANNOT place the 0x300 setup
     above one. k then dies at the device and the setup lands after it,
     so a barrier can NEVER create the overlap R1 needs, at any
     placement. Measured on the `k16 = j' body, pure input on k at five
     publish-block boundaries -- after the b+0x2 store, after b+0x6,
     before the call, after the call, after the p+0xA update -- 502/18
     at every one, exactly inert; and at two boundaries at the top of
     the function, also 502/18. The bare form on that body costs words:
     before the call 503/26, after the b+0xE store 504/39.
   * The register tie `__asm__("" : "=r"(k) : "0"(k))' is the only
     instruction-free asm that is NOT a barrier, but it HAS an output,
     so it is not implicitly volatile, and with k dead afterwards the
     WHOLE ASM IS DEAD CODE and goes before flow. Measured at six
     positions, all 502/18, and the proof is in `.lreg': reg 98 reads
     `6 times across 17 insns' WITH the tie, byte-identical to the same
     body without it. The device contributed no reference at all.
   * A device placed AFTER the call does extend the live range and
     loses everything else: `.lreg' then reads `crosses 1 call', which
     by global.c:927 swaps `fixed_reg_set' for `call_used_reg_set' and
     removes the entire caller-saved set from k's eligibility.
   * Statement moves that extend k's range at the TOP of the function
     instead do create the $a0 conflict and then lose $v1 to the same
     preference mechanism: the `p + 0x50' decrement moved above `dy' is
     502/111, and moved above `dx' is 502/88 -- and that one emits
     `sll a2,v1,0x4', i.e. k in $v1 with j pushed out to $a2.

   THE FOLD CLUSTER IS 10 OF THE 13 ROWS, NOT 1 -- THE PARK
   UNDER-COUNTED IT. Only ONE row is the `addiu' itself (word 174,
   `addiu v0,v0,32' against `addiu $v1,$a1,0x20'). The other nine are
   DOWNSTREAM SCHEDULE DISPLACEMENT. With the constant on the
   accumulator the x chain is a FOUR-insn serial dependence,
   `addu' -> `sll' -> `addiu' -> `addu', where the target's is three,
   `addu' -> `sll' -> `addu', with `addiu $v1,$a1,0x20' independent of
   it from word 165. sched1 fills the candidate's extra slot with
   `li a0,768', which therefore lands at word 170 instead of the
   target's 182, and every row from 170 to 192 is that single
   displacement: X170, +172, -173, +175, X183, X186, X189, -191, R192.
   So these are not independent 3-row and 1-row faults; they are a
   3-row cluster and a 10-row cluster, and the 0x300 argument setup is
   load-bearing in BOTH -- it is what blocks $a0 for k and it is the
   word sched1 displaces.

   FOUR NEW WAYS TO STOP `fold' MEASURED, ALL DEAD. `split_tree' only
   splits a tree whose code is PLUS or MINUS with a constant operand,
   and it strips conversions that do NOT change the machine mode, so
   two spellings should have escaped the `associate:' reassociation.
   Neither does:
     `+ (u16)(dx * k + 0x20)' on both stores      502/13  EXACTLY INERT
     `+ (0, dx * k + 0x20)' on both stores        502/13  EXACTLY INERT
     `+ (s16)(dx * k + 0x20)' on both stores      503/17
     `(dx * k + 0x20) + ((o[0x24] + dx * h) << 6)', the product term
       written FIRST on both stores               502/17
     `+ (0x20 + dx * k)' on both stores           502/13  EXACTLY INERT
     `... << 6) + dx * k + 0x20' unparenthesised  503/18
   The first two are the informative negatives: `convert_to_integer'
   distributes a narrowing conversion INTO a PLUS, and `fold' hoists a
   COMPOUND_EXPR out of a binary operator, so in both cases the tree
   `fold' finally sees is the same PLUS it always saw. A separate
   statement really is the only thing that stops it.

   AND THE PIN'S +1 WORD IS NOW IDENTIFIED. The park recorded it as
   `INTRINSIC TO THE EXTRA STATEMENT' without ever saying what the word
   was. The one candidate-only word in the 503-word pinned body is
   `addiu a1,t1,32' at word 170 -- a THIRD `addiu ...,0x20' where the
   target has exactly two. The pin does not add an operation; it gets
   one DUPLICATED.
   The per-set rule was applied to the pin too, and it does not rescue
   it. With the two pins on TWO fresh names, one set each so both are
   block-local, instead of one name with two sets:
     on the parked body       one name 503/28   two names 505/38
     on the `k16 = j' body    one name 504/36   two names 504/28
   so one-name-per-set is 8 rows BETTER on the j body and 10 rows plus
   two WORDS worse on the parked one. A fresh name per set is a real
   rule and it is NOT monotone.

   VISIT 4 VERDICT. The k16 / k-register cluster is CLOSED: R1 and R2
   are contradictory, and every device that could reconcile them is
   ruled out by a compiler-source argument backed by a measurement.
   13 rows at 502/502 words is the floor FOR THIS PARTITION. What is
   NOT proved closed is the FOLD cluster: its 10 rows want the `+0x20'
   on the product without a separate statement, and the one axis left
   is a partition in which the x and y stores do not share a single
   `k * 16' value at all -- note that the target shares it (one `sll',
   two `mult's off $v1), so that axis is probably empty too.
   DO NOT RE-MEASURE, all priced: k16 carriers, pin carriers, pins
   per-set, inline spellings, instruction-free asm devices at any
   boundary in the publish block or at the top, product-first operand
   order, narrowing and widening casts on the addend, comma
   expressions, and the `p + 0x50' statement moves.

   DISPATCHER, 2026-12-01: THE PERMUTER IS A NEGATIVE ON THIS BODY, AND IT IS
   THE CLEAREST CASE YET FOR SCREENING ON WORDS AS WELL AS SCORE.  permimport
   --source from a pristine splice of the 502/13 body, then permrun --minutes 3
   --jobs 6:

       base=720  best=345  rate=51.9/s  9334 iterations  4 finds

   The score improved 52%, which looks like a strong hit.  Measured, all four
   are useless:

       output-345-1   503 words (ONE LONG)   17 rows   <- best SCORE
       output-580-1   504 words              27 rows
       output-600-1   504 words              29 rows
       output-715-1   502 words              13 rows   <- exactly the base

   So the only word-exact candidate IS the base, and the permuter bought its
   rows by spending a word.  base is a real number, so the run was valid, and
   permrun's protocol is that three minutes decides what forty would -- no long
   run was started.  Do not re-run the permuter here without a new mechanism.
   UPDATED agent-s11park2, 2026-12-01 (3rd visit today): 502/502 words, 13 rows.
   (was 502/57 this morning; 502/140 before that; 481/227 originally.)

   ===================================================================
   502/502 WORDS, 13 ALIGNED ROWS, reproduced by `parksplice' from
   committed csrc/. Down from 57. The word count has not moved, so all
   44 rows this visit were bought without trading a word. EVERY
   REMAINING ROW IS IN THE b + 0x2 / b + 0x6 PUBLISH EXPRESSION; the
   loop, the abs block and all three node-init blocks are now clean.
   ===================================================================

   READ THIS FIRST: THE PREVIOUS HEADER'S NAMED AXIS WAS WRONG, AND IT
   WAS THE DISPATCHER'S BRIEFED TASK. It said cluster 1 was a callee-saved
   permutation in which `ax'/`ay' (pseudos 99 and 100) "need to SWAP".
   They do not. From `.greg's own `Register dispositions' on the parked
   57-row body, 99 is in 20 and 100 is in 21 -- ax = $s4 and ay = $s5,
   which is EXACTLY what the target has. The real 2-cycle was
   `i' (pseudo 90) against `gx' (pseudo 95): candidate i = $s3 / gx = $s2,
   target i = $s2 / gx = $s3. The header had the two names of the swap
   inverted and named the wrong pair of pseudos, so the stated tie-break
   between two 7-ref quantities was a fact about the wrong allocnos.
   HOW TO AVOID REPEATING IT: read the dispositions, then confirm each
   name against the target listing's loop body before writing a cluster
   down. `addu $v1, $v1, $s4' after `lbu $v1, 0x24($s7)' is what proves
   $s4 is ax; nothing weaker should be trusted.

   THE PRIORITY FORMULA IS LIVE ON THIS BODY -- THE PARK'S "IT DOES NOT
   REPRODUCE THE ORDER" WAS A WRONG-SECTION PARSE, NOT A MODEL FAILURE.
   The old header recorded that `floor_log2(refs)*refs*10000/live_length'
   gave 26666 / 5000 / 20000 for ranks 0, 1, 2 -- non-monotonic -- and
   told the next agent not to solve with it. THE CAUSE: csrc/ovl_dng_s11.c
   holds TWO functions, so `.lreg' and `.greg' each contain two
   `;; Function' sections, and a whole-file regex for
   `Register N used R times across L insns' takes the LAST match, i.e.
   func_s11_800247DC's numbers. Reproduced that exact 26666/5000/20000
   sequence by parsing the whole file, then scoped the parse to the
   `;; Function func_s11_80024004' section and the formula reproduced the
   printed `;; 33 regs to allocate' order POSITION-FOR-POSITION, all 33
   allocnos, on both the 57-row body and the final 13-row body.
   Two details that matter for using it here:
     * `allocno_compare' (global.c:587) divides as a DOUBLE and then
       multiplies by 10000 and by `allocno_size', truncating to int --
       not an integer division.
     * the tie-break is `v1 - v2' on the ALLOCNO INDEX, and allocnos are
       numbered in regno order, so on a tie the lower-numbered pseudo
       wins and no spelling can invert that without moving a priority.
   SO: SCOPE THE DUMP PARSE TO YOUR FUNCTION. A unit with two functions
   makes the honest failure mode of this model indistinguishable from a
   parse bug, and this park recorded the parse bug as the model failing.

   FIVE CHANGES LANDED, in the order measured. Each line is the whole
   body's row count with that change added to the ones above it.
   csrc/ovl_dng_s11.c is a 4 KB unit, so a candidate measures in ~0.2 s
   on the REAL unit and no `onefunc' standalone was needed.

     57  the park as it arrived
     36  (a) the case-1 `for (i = 0x3C; i >= 0; i--)' counter moved onto
         `h' -- a CROSS-VALUE MERGE                              -21
     33  (b) `i = 0;' hoisted above `ay = 0; ax = 0;' with the loop
         written `for (; i < 2; i++)'                             -3
     31  (c) the `>>8' facing index carried by `k', not `i'       -2
     27  (d) BOTH position stores written with the SHIFTED TERM FIRST,
         `((o[0x24] + dx * h) << 6) + (dx * k + 0x20)'            -4
     13  (e) `*(s32 *)(q + 0xC) = <const>;' moved to the END of the
         q-store run, at ALL THREE node-init blocks               -14

   (a) IS THE WHOLE OF CLUSTER 1 AND IT IS ONE WORD OF SOURCE. `h' is
   written only in case 0's inner switch and read only in case 0's
   publish block; the 0x3C loop is in case 1, its body references
   neither `i' nor `h', and `i' is not read after that loop. So the
   for-init writes `h' on every path that reaches it and the rename is
   semantics-preserving. Taking the 0x3C loop's three references off `i'
   drops i's `reg_n_refs'/`reg_live_length' enough to move it from rank
   10 to rank 5, and i and gx exchange registers. AFTERWARDS EVERY
   CALLEE-SAVED ASSIGNMENT MATCHES THE TARGET: pseudo 90 (i) in 18 =
   $s2, 95 (gx) in 19 = $s3, 97 (h) in 19 = $s3, 88 (e) in 18 = $s2,
   99 (ax) in 20 = $s4, 100 (ay) in 21 = $s5, 96 (gy) in 5 = $a1,
   98 (k) in 5 = $a1. Other carriers for that counter, measured on the
   57-row body: h 36, gx 40, k 43, t 47, j 50, ax 52, ux 59, gy 525/206
   (`uy' was not tried). `h' is uniquely the best and the spread among
   the word-exact ones is 23 rows, so the carrier is the lever, not the
   split.

   (e) IS THE ONE WORTH GENERALISING, AND IT IS A WARNING ABOUT THIS
   PARK'S OWN REJECTED LIST. The park recorded the target's full q-store
   EMISSION ORDER (1C/1E, 10, 0, 14, 4, 5, C, 8) as "RE-CONFIRMED and
   much worse", at 102 and 127 rows. RE-MEASURED ON THE 27-ROW BODY IT
   IS STILL MUCH WORSE -- 76 rows -- and worse than that: under it the
   `q++; q--;' device becomes EXACTLY INERT, all five pair positions
   reading 76 including no pair at all, so the device's 40 rows depend on
   the `0x14 -> pair -> 0x8' adjacency that reorder destroys.
   BUT THE ONE-STATEMENT SUBSET OF THAT SAME REORDER IS WORTH 14 ROWS.
   Moving ONLY the 0xC store to the end of the run, leaving
   `14, pair, 8, 4, 5' exactly as parked, measures 5 + 5 + 4 rows at the
   three blocks and composes additively: 27 -> 22 -> 18/18 -> 13.
   Positions swept for the 0xC store in block 1 on the 27-row body:
     after the pair (…14,P,C,8,4,5)      67
     LAST          (…14,P,8,4,5,C)       22   <-- KEPT
     before pair   (…14,C,P,8,4,5)       27   inert
     before 0x14   (…0,C,14,P,8,4,5)     27   inert
     after 0x8     (…P,8,C,4,5)          24
     between 4,5   (…8,4,C,5)            24
   and `C LAST' alone at each block: b1 22, b2 22, b3 23.
   SO: A REJECTED MULTI-STATEMENT REORDER IS NOT EVIDENCE AGAINST ITS
   PARTS. The park had measured the union of two moves, found a large
   regression, and written the whole direction off; one of the two moves
   was 14 rows and the other was what cost 49.
   THE PARK'S STANDING INSTRUCTION `keep 0xC before 0x0 and 0x8 before
   0x4/0x5' IS HALF RETIRED: the 0x8 half stands and is still load-bearing,
   the 0xC half is now measured WRONG by 14 rows. It was never tested on
   its own -- it was inferred from a reorder that moved both.

   (b) and (c) are the zero-chain and the index. The target emits
   `addu $s2,$zero,$zero / addu $s5,$s2,$zero / addu $s4,$s2,$zero' -- a
   STAR from i's register -- where the parked body emitted a CHAIN,
   `$s5 = 0 / $s4 = $s5 / $s2 = $s4'. Writing `i = 0;' first makes i the
   register the other two copy from. Init orders measured on the 36-row
   body: i,ay,ax 33 <-- KEPT; for(i=0,ay=0,ax=0;;) 33 (identical);
   for(i=0,ax=0,ay=0;;) 37; ax=ay=0 36; ay=ax=0 40; ax;ay 40;
   i=0,ax=0,ay=0 37; i=0,ay=ax=0 37.
   Index carriers measured on the 36-row body: k 34 <-- KEPT, gy 34,
   i 36, t 36, h 36, gx 36, ux 36, ax 44, j 46, uy 48, fresh local 52.
   `k' and `gy' tie; `k' was kept because both land the index in $a1,
   which is what the target has, and k is the shorter live range.

   (d) overturns a stale negative DIRECTLY. The park recorded the
   addends un-swapped (shifted term first) as 503/58 on the 57-row body,
   "one word LONG, from a load-delay nop", and the swapped form as
   required. On the 27-row body the SAME SPELLING is 502/27 -- word-exact
   and 4 rows BETTER. Nothing about the spelling changed; the allocation
   under it did. Writing only the x store that way is also 27, but the y
   store should be written the same way: with both swapped, word 192 is
   `addu v0,v0,t1' against the target's `addu $v0,$v0,$v1', an
   operand-ORDER match; with only x swapped it is `addu v0,t1,v0', which
   is the same row count and a worse shape.

   ===================================================================
   WHAT THE 13 ROWS ARE -- ONE FAULT, AND IT IS SHARPLY LOCAL
   ===================================================================

   All 13 sit between words 162 and 192, in the b + 0x2 / b + 0x6
   expression. Two faults, and they are coupled through k's register:

   1. `k = k * 16;' UPDATES k IN PLACE, so it emits
      `sll $a1, $a1, 4' where the target emits `sll $v1, $a1, 4'. The
      target keeps k (= 3 on that path -- `addiu $a1,$zero,0x3' then
      `addu $v1,$a1,$zero' for the p+0x50 store) LIVE in $a1 and puts 48
      in $v1, then reuses the dying $a1 for `mflo $a1' = dx * 48. So the
      target's source has `k * 16' as a value of its own, not an
      in-place update.
   2. THE `+0x20' LANDS ON THE ACCUMULATOR. Candidate `addu $v0,$v0,32'
      then `addu $v0,$v0,$v1'; target `addiu $v1,$a1,0x20' then
      `addu $v0,$v0,$v1'. This is `fold' reassociating `X + (Y + C)' to
      `(X + C) + Y', and per the lever archive only a SEPARATE STATEMENT
      stops it.

   THE REASON NEITHER CAN BE FIXED HERE IS MEASURED, NOT GUESSED: both
   fixes add a pseudo to that block, and k is a CALLER-SAVED local
   quantity in $a1 that any extra pseudo displaces to $a0. When k moves
   to $a0 it opens SIX new rows -- the two `>>8' index rows and the four
   inner-switch rows (`move a0,zero', `li a0,2', `li a0,3',
   `move v1,a0') -- which is more than the three the fix closes.

   REJECTED, ALL MEASURED ON THE 13-ROW BODY:
   * `k * 16' into a name other than k. This DOES fix fault 1 exactly --
     words 162, 164 and 165 all close -- and costs the six k rows above.
     Full cross of 6 carriers against 9 index carriers, 49 measurements,
     best 15 (k16 = gy with the index on i, t, gx, ux or h), never below
     13. Carrier alone: j 18, gy 19, ux 19, t 22, uy 26, fresh m 503/28,
     gx 503/40. NOTE `k16 = gy' is NOT a real fix: gy is itself $a1, so
     the `sll' is still in place and that variant's residue is exactly
     the 13 rows plus the two index rows.
   * the `+0x20' PINNED in its own statement -- the only thing that stops
     fold. 503 words, ONE WORD LONG, for ALL TEN carriers tried (fresh
     m, t, gx, gy, ux, uy, ax, ay, i, j), 28 to 36 rows. The +1 is
     therefore INTRINSIC TO THE EXTRA STATEMENT and is not a carrier or
     spill artefact, which is worth knowing before anyone sweeps carriers
     again. Combined with a k16 carrier: 503/28 to 504/42.
   * the SHIFTED term named instead of the product: 503-504 / 24.
   * `k * 16' inline. `(k * 16)' is 498 -- FOUR WORDS SHORT, fold
     reassociating `dx * (k * 16)' to `(dx * 16) * k' and sharing the
     `dx * 16' shift with the b + 0xE store, which is the same mechanism
     the park recorded at 499. `(k << 4)' inline is 503/28.
   * `k <<= 4;' and `k = k << 4;' are EXACTLY INERT at 502/13, as is
     `k = 16 * k;' -- the spelling of the multiply does not matter, only
     whether the destination is k.
   * `k * dx' and `h * dx' operand orders: 31 and 32 on the 31-row body.
   * the b + 0xE / 0x12 stores written FIRST: 507/42.
   * `dx * k' named and `+ 0x20' applied to the name: 503/37.
   * INSTRUCTION-FREE ASM DEVICES, all three kinds, in the publish block.
     Bare `__asm__("")' (ASM_INPUT, a full sched barrier): inert before
     `k = k * 16;' and +1 to +4 words at every other boundary (after
     k*16 503/18, after b+0x2 503/40, after b+0x6 506/47, after b+0xE
     504/39, after b+0x12 503/26, before the call 503/26). Register tie
     `__asm__("" : "=r"(v) : "0"(v))' on k: inert at two sites, 503/18 at
     the third; on h: inert at all three; on dx or dy: 505-508 / 46-49.
     Pure input `__asm__("" ::"r"(v))' on k or h: inert at both sites.
     So no sched device reaches this residue either.

   REJECTED EARLIER THIS VISIT, on the bodies named:
   * CROSS-VALUE MERGES SUGGESTED BY THE TARGET'S REGISTER SHARING. The
     target shares $s3 between gx and h and $a1 between gy and k, so by
     the brief's strongest technique both are merge candidates. Merging
     `h' into `gx' and `k' into `gy' (each legal -- gx is dead after
     `i = __builtin_abs(gx);' and gy after the `if (gy)' arm, and all
     three switch arms WRITE the merged name) was EXACTLY INERT at 57 for
     each merge taken alone. RE-MEASURED ON THE 13-ROW BODY the two have
     come apart: `h -> gx' is still inert at 502/13, `k -> gy' is now a
     502/31 REGRESSION, and the two together are 498/97. The sharing the
     target has is achieved by the ALLOCATOR on two names that do not
     conflict, not by one name, and the candidate already reproduces it
     without any merge -- 96 and 98 are both in 5. A target register
     group is a candidate to test, not a finding; and a merge that is
     inert on one body is not inert on the next one.
   * cancelled pairs on `gx': inert at every position tried -- after
     `gx = dx * i;', before `i = __builtin_abs(gx);', after
     `ux = gx & 0xFFFF;' -- and +13 rows in the loop increment block.
     `gx' is a plain scalar, so cse1 folds `gx++; gx--;' to a no-op
     BEFORE flow counts references; the park's own `q++; q--;' survives
     only because q is a pointer with intervening aliasing stores.
     SO A CANCELLED PAIR IS NOT A GENERAL WAY TO ADD A REFERENCE HERE.
   * `do { } while (0)' around gx's references, which DOES add a weighted
     reference for no instruction (`reg_n_refs += loop_depth',
     flow.c:2122, with depth starting at 1 at function level so a wrap
     is worth exactly +1 per reference inside): around `gx = dx * i;'
     inert; around `gx = r[0x24] - o[0x24];' 504/70; around both 504/70;
     around `ux = gx & 0xFFFF;' 85; around the asm device 505/68;
     around `i = __builtin_abs(gx);' inert. The arithmetic said gx needed
     only ONE more weighted reference to outrank i (refs 9 -> 10 gives
     30/37 = 8108 against i's 100/128 = 7812); the two wraps that deliver
     it both cost words, and (a) moved the same ordering for free.
   * `e = (u8 *)n + 0x20;' moved below the three n->unk_08 stores, in
     block 1, block 2 and both: inert at 13. The candidate emits it at
     word 256 and the target at 237, and statement order does not reach
     it.

   ALL FIVE SWEEPS WERE RE-RUN, EACH WITH ITS OWN `AZURE_SCRATCH' AND
   EACH PRINTING ITS OWN BASE SO THE RUN COULD BE SEEN UNCONTAMINATED.
   On the 27-row body refsweep reported `base 27 rows, 502/502 words,
   23 name(s), 4781 candidate insertion point(s), final 27 rows, no
   cancelled pair helps'. All five were then re-run on the 13-row body
   and each printed `base 13 rows, 502/502 words' -- see the SWEEPS
   RE-RUN block at the end of this header for their verdicts. As before,
   an empty sweep means the sweeps
   found nothing: four of this visit's five changes came from reading the
   target's registers and store order, and the fifth (d) came from
   re-measuring a spelling this park had already rejected.

   LEGALITY AUDIT, done by hand as the brief requires, for every change:
   * (a) `h' as the 0x3C counter -- h is written only in case 0's inner
     switch (all three arms) and read only in case 0's publish block;
     the 0x3C loop is in case 1. The for-init WRITES h on every path
     reaching it. The loop body references neither i nor h. `i' is not
     read after that loop on any path.
   * (c) the index on `k' -- all three inner-switch arms WRITE k before
     the publish block reads it, and the index value is consumed by the
     two statements immediately after it is produced.
   * (b) a reordering of three independent zero-initialisations.
   * (d) `X + (Y + C)' written with X first: same value, same type.
   * (e) stores through ONE pointer base `q' at distinct non-overlapping
     offsets (0xC against 0x0, 0x14, 0x4, 0x5, 0x8), so the order is
     unobservable.
   NO DEVICE IN THIS BODY READS AN UNINITIALISED VARIABLE. The only
   device is the pre-existing instruction-free pure input
   `__asm__("" ::"r"(gx))' in the loop increment block, where gx is
   assigned earlier in the same iteration. The duplicated arm at
   `if (gy) { ... } else { ... }' is gated on gy, which is assigned on
   both the then- and else-paths that reach it.

   A SHIFT BLOCKS fold's REASSOCIATION AND A MULTIPLY DOES NOT -- the
   cleanest result of the visit and it should generalise. Crossing five
   inline spellings of `k * 16' against seven index carriers, 35
   measurements, splits perfectly by spelling and ignores the carrier:
     `k * 16', `16 * k', `k * 8 * 2'   498 words -- FOUR SHORT, every time
     `k << 4', `(k << 3) << 1'          502 words -- WORD-EXACT, every time
   The 498s are fold turning `dx * (k * 16)' into `(dx * 16) * k' and
   sharing the `dx * 16' shift with the b + 0xE store. Written as a SHIFT
   the same value does not reassociate, because the tree is
   MULT(dx, LSHIFT(k, 4)) and `associate_trees' has no MULT constant to
   move. So when a `* 2^n' subexpression is being reassociated into a
   neighbouring store's shift, SPELL IT AS A SHIFT -- it is the same value
   and it costs nothing. Best of that family: `dx * (k << 4)' inline with
   the index on gy, 502/22. Still 9 rows worse than the parked 13, so it
   is not the answer here, but it is the only route that is both
   word-exact and leaves `k * 16' an UNNAMED TEMP.

   THE NEXT AXIS, stated as a requirement rather than a guess. The target
   computes `k * 16' into $v1 while `k' stays in $a1, and the TARGET'S
   `k * 16' IS AN UNNAMED TEMP -- a block-local quantity `local_alloc'
   places without consulting the global allocnos, which is exactly why it
   can take $v1 without moving k. Both routes to that have been measured
   and both fail for a different reason:
     * a NAMED carrier gets the DESTINATION right -- `k16 = j' emits
       `sll v1,a0,0x4' against the target's `sll $v1,$a1,4', so the dest
       $v1 is correct and words 164 and 165 close -- but the carrier is a
       global allocno, so it conflicts with k and displaces k to $a0,
       opening six rows (the two index rows and the four inner-switch k
       rows).
     * an INLINE expression keeps it an unnamed temp but k then lands in
       $v1 itself, so the `sll' is in-place again at the register level.
   So the open question is narrow: is there a spelling that makes
   `k * 16' a temp whose local-alloc quantity does not overlap k's, or
   does the target's source name something in this block that this body
   does not have at all? The 13 rows are worth exactly that one
   decision; nothing else in the body is open. Do NOT re-sweep carriers
   or pin positions -- 10 pin carriers, 6 k16 carriers x 9 index
   carriers, 5 inline spellings x 7 index carriers and all three
   instruction-free asm devices are priced above.

   ===================================================================
   THE DEVICE AND THE 21-WORD DEFICIT -- STILL LOAD-BEARING, UNCHANGED
   ===================================================================

   The body carries ONE instruction-free asm, the first statement-level
   device in the loop's increment block:

       __asm__("" ::"r"(gx));

   It is worth 17 WORDS and was re-tested this visit only indirectly
   (every change above was measured with it in place). Its derivation,
   which still holds: `gy'/`gx' and the masked value are ONE quantity in
   this body and TWO in the target; local-alloc's `combine_regs'
   (local-alloc.c:1831) ties the `andi' output to its dying input unless
   `reg_qty[input] < 0', and local-alloc.c:470-473 sets `reg_qty = -1'
   exactly when the pseudo is referenced in MORE THAN ONE basic block or
   `reg_n_deaths != 1'. A reference in a second basic block breaks the
   tie, the carrier becomes a tenth conflicting call-crossing allocno,
   and `b' -- the ninth and last to fit -- loses its register and goes to
   its REG_EQUIV incoming argument home at 0x54($sp), which is the 13
   words touching that slot plus four load-delay nops.
   Measured on the 57-row body: carrier gx 502/57 KEPT, gy 502/63,
   ux 485/178 == no device at all, gx and gy together 525/168, no device
   485/178. Placement inside the increment block is inert (all three
   positions 502/57); which BASIC BLOCK it inhabits is what matters, and
   the increment block is one the target already has, so there is no
   `j'+`nop' trampoline.

   --- MEASUREMENTS FROM THE EARLIER VISITS, KEPT FOR THEIR DIRECTION ---

   Every priced table from before this visit is superseded: the
   allocation has moved five times since, `b' is in memory, and the body
   is word-exact. The facts below are the ones that are about SHAPE and
   have survived every re-measurement.

   * The two loop x/y values must be TWO locals each -- an s32 sum and a
     masked value -- not one. One local emits `ori $sN, $sN, 0x20' where
     the target has `addiu $sM, $vN, 0x20', because combine rewrites
     (plus (ashift X 6) 32) into an IOR once nonzero_bits proves the low
     six bits clear.
   * __builtin_abs on the y value gets its register-to-register copy
     back for free once the sums are split.
   * the inner switch case 1 must assign a LOCAL in both arms and store
     it once, not store in both arms; and the arms must be written
     != / == rather than == / !=. jump.c then hoists one constant set
     above the comparison, which is what the target emits.
   * the two *(s8 *)(s + 0x72) / 0x73 reads must go through an s32 local:
     written inline the s16 destination narrows the computation and
     combine merges the sign-extension into the shift, giving
     lbu + sll 0x18 + sra 0x12 where the target has lb + sll 6.
   * spawn B e + 0x48 first instead of last.
   * the two `b->unk_10 = 0; b->unk_0C = 0;' stores go BELOW
     `t = *(s8 *)(s + 0x73);' -- all four stores there go through `b', so
     the listing's order IS the source order.
   * `q++; q--;' between `*(u16 *)(q + 0x14) |= 0xC;' and
     `*(s32 *)(q + 0x8) = ...' in the FIRST node block only. The same
     pair at the other two 0x8 sites is exactly inert on top of it.
   * DECLARATION ORDER is inert and for the documented reason: the frame
     slots already match the target (dx at 0x20($sp), dy at 0x24($sp),
     `b' at its 0x54($sp) arg home -- pseudos 93, 94 and 81 are the
     three that get no register), so there is no spill in the wrong
     place to reorder.
   * A FRESH LOCAL for the `>>8' index is a regression and so is putting
     it on a name shared with case 1; it belongs on a case-0 name that
     lands in $a1. Splitting `gx'/`gy' into loop sums plus fresh
     post-loop names is a regression.
   * SWEEP FINDS REJECTED ON THE UB GATE, not on score, and recorded in
     prose only so no later session can land them by accident:
     `if (ax)' duplicated around `s = *(u8 **)(p + 0x0);' (84 and 98
     rows) -- ax is assigned only inside case 0 and this is the FIRST
     statement of the function; `if (k)' duplicated around
     `*(s16 *)(p + 0xA) = 2;' (73) -- k is assigned only in the inner
     switch, which is after this statement on every path. Both are
     uninitialised reads.
   * `u8 *q' -> `s32 *q' (widthsweep's top find, 110 and 94 rows, always
     word-exact) is A DIFFERENT PROGRAM: q is used as q[0x24], q[0x25]
     and *(s16 *)(q + 0x1C), so every offset is silently scaled by 4 and
     the two lbu become lw. Its row count falls only because difflib
     RE-ALIGNS. Gate widthsweep on semantics, never on score.

   SWEEPS RE-RUN -- ALL FIVE, ON THE 13-ROW BODY, ALL EMPTY. Each was
   given its own `AZURE_SCRATCH' and each PRINTED ITS OWN BASE, so every
   run can be seen to be uncontaminated:
     refsweep    base 13, 23 name(s), 4781 candidate insertion point(s),
                 final 13 -- `no cancelled pair helps'
     devsweep    base 13, 1 device already in the body, 139 statement(s),
                 23 name(s) -> 3336 candidates per round,
                 final 13 -- `no wrapper helps'
     stmtsweep   base 13, 15 movable assignment(s),
                 final 13 -- `no safe move helps'
     partsweep   base 13, group `0' 5 names [ax, ay, h, i, k] / 52
                 partitions and group `1' 2 names [h, j] / 2 partitions,
                 final 13 -- `no partition helps'
     widthsweep  base 13, final 13 -- `no width change helps'
   TOOL NOTE, so the next agent does not lose a run to it: `widthsweep'
   does NOT accept `--jobs'. Its flags are `--rounds --unit-copy --body'
   only, and passing `--jobs' makes it exit 1 with
   `widthsweep: unknown flag --jobs' -- which in a five-tool loop looks
   exactly like a sweep that ran and found nothing. The other four take
   `--jobs'. Check the exit status of each sweep, not just its log tail.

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
   re-run on the 13-row body). relocheck needs a build and was NOT RUN.

   `aligndiff --strict' now reads 13 as well, the SAME as the default mode.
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
    k = *(u16 *)(s + 0x2A) >> 8;
    dx = *(s16 *)((k & 0xE) + (s32)D_8006CCD8);
    dy = *(s16 *)((k & 0xE) + (s32)D_8006CCE8);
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
            i = 0;
            ay = 0;
            ax = 0;
            for (; i < 2; i++)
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
        *(s16 *)((u8 *)b + 0x2) = ((o[0x24] + dx * h) << 6) + (dx * k + 0x20);
        *(s16 *)((u8 *)b + 0x6) = ((o[0x25] + dy * h) << 6) + (dy * k + 0x20);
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
            *(u8 **)(q + 0x0) = D_800DE9D0;
            *(u16 *)(q + 0x14) |= 0xC;
            q++;
            q--;
            *(s32 *)(q + 0x8) = *(s32 *)(D_800DE9D0 + 0x4);
            *(u8 *)(q + 0x4) = 0;
            *(u8 *)(q + 0x5) = 0;
            *(s32 *)(q + 0xC) = 0xC08080;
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
                    *(u8 **)(q + 0x0) = D_800DE9D0;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DE9D0 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(s32 *)(q + 0xC) = 0x606060;
                    *(u8 **)e = p;
                    *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50);
                    *(s16 *)(e + 0x4E) = 8;
                    *(s16 *)(e + 0x4A) = 8;
                    *(s16 *)(e + 0x4C) = 0;
                }
                for (h = 0x3C; h >= 0; h--)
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
                        *(u8 **)(q + 0x0) = D_800DEC28;
                        *(u16 *)(q + 0x14) |= 0xC;
                        *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                        *(u8 *)(q + 0x4) = 0;
                        *(u8 *)(q + 0x5) = 0;
                        *(s32 *)(q + 0xC) = 0x808080;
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
