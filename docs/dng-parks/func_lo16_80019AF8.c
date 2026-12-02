/* func_lo16_80019AF8 -- ovl_dng_lo16, 774 target words.  THE LARGEST SINGLE
   BODY LEFT IN THIS UNIT.
   PARKED by agent h191, batch 35, 2026-11-25.
   VISIT 2, 2026-12-01: the 36-word gap is CLOSED AND OVERSHOT.  Read the new
   header; most of visit 1's residue table below is now stale and is marked.

   VISIT 2b, 2026-12-01 (same day): the permuter found one more change on the
   committed 774/233 body and it is reconstructed below in plain C.
   774/233 -> **774/204**.

   BEST: **774 candidate words -- WORD-EXACT -- 187 ALIGNED differences**
   (was 738 words / 423 rows, 36 words SHORT).  The live body below is that
   one.  THE FRAME AND THE WHOLE STACK SLOT LAYOUT NOW MATCH THE TARGET
   OFFSET FOR OFFSET (0xE0, and the same 26 `($sp)' displacements), and
   `relcand' is clean (4 data symbols, 31 calls, 0 mismatch), so what is left
   is register names and instruction order, nothing structural.

   The word-exactness rests on ONE TOKEN of compensation (`s32 cx'), flagged
   at the declaration and explained under WIDTHS and THE FORK below.
   **Revert that one token to `s16 cx' and this body is 778 words / 176
   rows** -- ELEVEN rows better and four words long.  The word-exact one is
   live because `refsweep's and `widthsweep's ranking key
   `(abs(words - target), rows)' is only correct on a word-exact body; the
   honest-shape one is eleven rows closer and its four words are accounted
   for region by region below.  **Visit 3 should work from the 778/176 body
   and close those four words**, after which the choice disappears.

   THE WHOLE 36-WORD GAP CLOSED IN ONE VISIT, IN SEVEN CHANGES:

       738 / 423   park, visit 1
       790 / 390   + bare `__asm__("")' blocking the cross-jump   (+52 words)
       787 / 376   + `room' assigned AFTER the 80017668 call       (-3)
       778 / 286   + TWO cancelled `nr++; nr--;' pairs            (-9)
       778 / 278   + `s16 rx' and `s16 ry' (they only pay as a PAIR)
       774 / 283   + `s32 cx' (COMPENSATION -- word-exact, 5 rows worse)
       774 / 251   + `s16 x; s16 y;' DECLARED ABOVE THE POINTERS
                     (frame 0xD8 -> 0xE0, slot layout now exact, -32 rows)
       774 / 244   + bare `do { q->unk_00 = 2; } while (0);'  (-7 rows)
       774 / 233   + `if (y)' duplicated arm on `*cc = *cc - 1;' (-11 rows)
       774 / 204   + THE `if (i > 0)' ARMS SWAPPED, condition negated (-29)
       774 / 203   + `s16 d' instead of `s32 d'                     (-1)
       774 / 197   + ONE cancelled `room++; room--;' pair           (-6)
       774 / 187   + ONE cancelled `lim++; lim--;' pair             (-10)

   SO: 36 words SHORT and 423 rows IN, WORD-EXACT AND 197 ROWS OUT -- the
   whole word gap and 226 rows.

   THE LAST TWO BOTH CAME FROM RE-RUNNING SWEEPS AFTER THE PERMUTER'S CHANGE
   LANDED, and both had been clean negatives one body earlier.  `refsweep's
   `room++/--' find arrived STACKED on its uninitialised-`dd' round-0 best
   (199 -> 198); split out onto the 203-row body it is **774/197** on its
   own, so the UB half contributed nothing again.  TWO CANCELLED PAIRS IN ONE
   BODY WITH OPPOSITE COUNT BEHAVIOUR: `nr' needs exactly TWO pairs (one is a
   literal zero) and `room' SATURATES AT ONE (one, two and three pairs all
   measure 774/197).  So "sweep the count" is not a rule, it is a
   per-site question -- and `refsweep', which only ever inserts one pair,
   finds the `room' lever and cannot find the `nr' one.

   RE-RUNNING THE SWEEPS ON THE 204-ROW BODY PAID, WHICH IS THE BODY-SCOPING
   RULE AGAIN.  `widthsweep' had come back with nothing safe on the 233-row
   body; on the 204-row body it FINISHED at 203 with the single change
   `s32 -> s16 d', and a hand re-measurement agrees exactly.  Note what the
   stale entry actually said: visit 1 priced **`u16 d'** and **`s32 d'** as
   identical and never tried `s16' at all, so this is an untested width
   rather than a contradicted negative -- worth distinguishing, because the
   two call for different amounts of suspicion.  GATE: `d' holds 0..7 only
   (`rand() & 6', then `(d + 2) & 6' / `(dd + 2) & 7'), every use goes through
   `(u16)d >> 1', `(s16)d' or a mask, and `dd' is already `s16', so the
   narrowing is range-safe and witnessed.  SHAPE: it is an improvement there
   too, not compensation -- the histogram loses the spurious `lh +1' the
   candidate had and the target does not (774/204 reads
   `addu +3 lh +1 lhu -2 lw +2 nop +1 sll -2 sra -3'; 774/203 reads
   `addu +3 lhu -1 lw +2 nop +1 sll -2 sra -3').

   ===================================================================
   THE PERMUTER'S FIND, RECONSTRUCTED: ARM ORDER, NOT A DEVICE
   ===================================================================

   On the committed 774/233 body the permuter ran base=9295 -> best=7965 in
   three minutes (7481 iterations, 52 finds) and forty more minutes found
   nothing better.  Six finds screened to 774 words / 204 rows.  Diffing
   `output-7965-1/source.c' against `base.c' through `cfuncs' -- the rest of
   the textual diff is the permuter's own reformatting -- the whole semantic
   change is ONE THING:

       the two arms of `if (i > 0)' after the four-directions `do' loop are
       EXCHANGED and the condition negated.

   That is all of it.  No device, no cast, no width, no new local: the
   all-directions-failed search becomes the THEN arm and the success path the
   ELSE arm.  Reconstructed in house style it measures **774 words / 204
   rows**, exactly the permuter's screened number.

   TWO SPELLINGS, ONE STREAM.  `if (i <= 0)' and the permuter's own
   `if (!(i > 0))' both read 774/204, and their `out.s' files are
   BYTE-IDENTICAL apart from the `.file' directive -- checked, not assumed,
   because "same score" is not "same stream" in this project.  The house
   spelling is therefore free and is what the body carries.

   ALL SIX 204-ROW FINDS ARE THE SAME CHANGE.  `output-7965-1', `-2' and `-3'
   are byte-identical source files -- the permuter reported one find three
   times.  `output-8105-1' differs from them by `*cn = (*cn) + -1;' against
   `*cn = (*cn) - 1;', the same expression.  `output-8165-1' carries the arm
   swap plus four inert-or-worse extras (a `new_var` alias for `(s16 *)q', a
   split of `room->unk_08 = rand() & 0x60' into two statements,
   `D_8001F668 += 1', and -- note -- `*D_8001F660' with the `(s32 *)' cast
   DROPPED, which is a `u8' read and a different program).  `output-8135-1'
   is the 775-word one the dispatcher already rejected: it is the arm swap
   plus a `new_var = &D_8001F668' alias that costs the word.  So the clean
   expression is the bare swap, and that is what is in the body.

   IT IS NOT BIT-INERT, AND THE COMPOSITION IS MEASURED IN FULL.  Every cell
   below is a serial measurement with a canary; all are 774 words except the
   last row:

       devices present                             rows
       ---------------------------------------     ----
       none (the 774/251 body)                      251
       do-while                                     244
       if (y)                                       240
       do-while + if (y)        (committed 9495353d) 233
       SWAP                                         214
       SWAP + do-while                              207
       SWAP + if (y)                                211
       SWAP + do-while + if (y)   <-- LIVE          204
       SWAP, on the shape-honest `s16 cx' body       201  (778 words)

   Reading it: **the do-while is exactly independent -- it is -7 in all four
   places it appears** (251->244, 240->233, 214->207, 211->204).  The swap is
   -37 without `if (y)' and -29 with it; `if (y)' is -11 without the swap and
   -3 with it.  So the swap and the duplicated arm OVERLAP by 8 rows (they
   close some of the same rows) while neither is inert and neither subsumes
   the other.  The naive sum of the three changes is -55 and the measured
   total is -47; that 8-row gap is the overlap, not an error.

   And the `s16 cx' advantage SURVIVES the swap unchanged: 230 -> 201, the
   same -29.

   ===================================================================
   THE FORK HAS WIDENED FROM 3 ROWS TO 11, AND IT IS NOW THE DECISION
   ===================================================================

       774 words / 187 rows   `s32 cx'   <-- LIVE, word-exact, COMPENSATING
       778 words / 176 rows   `s16 cx'   <-- shape-honest, 4 words long

   One token apart.  When the swap landed the gap was 3 rows (204 vs 201); at
   the end of this visit it is **11** (197 vs 186), because every later change
   paid more on the honest body.  That trend is the argument for switching,
   and it is measured rather than assumed.

   AND `widthsweep' CANNOT CLOSE THE FOUR WORDS.  Run on the 778/186 body (an
   earlier revision of it) it
   finishes by proposing `s16 -> s32 cx' and landing back on 774/197 -- i.e.
   it rediscovers the compensation and nothing else (its other two round-0
   candidates, `s8 -> s32 fl[0x10]' at 771/384 and `s16 -> u16 x' at 771/256,
   are both a word SHORT and far worse).  Its key `(abs(words - target), rows)'
   forces that: a 774-word candidate beats a 778-word one at any row count.
   **So no width reaches word-exactness honestly, and the four words are a
   register-pressure question** -- regions 4 and 18 (a load-shadow `nop'
   each, a sched2 matter), region 23 (`addiu'+`sw': the target spills `&fl' to
   0xA8 and the candidate spills `&cnt' to 0xA0), and regions 8/11/24.

   MY RECOMMENDATION, and the dispatcher's call: **keep 774/197 live for now,
   but start visit 3 on the 778/176 body.**  The word-exact one is what is
   committed and the only one the sweeps rank correctly, so it is the right
   thing to hold; but 186 is eleven rows closer, its four words are localised
   region by region above, and the thing that finally removes the choice is
   closing them, not sweeping around them.

   Every number above was re-measured serially with the previous body
   interleaved as a canary, and the live body re-verified by `parksplice' from
   committed `csrc/' (774 words, 197 rows, `parkcheck' 0 bad, `relcand' ok --
   4 data symbols, 31 calls, 0 mismatch -- `clang-format' no replacements).
   The shape-honest (`s16 cx') track runs 778/278 -> 778/248 (declaration
   move) -> 778/230 (the two gated devices) -> 778/201 (the arm swap) ->
   778/186 (`s16 d' and the `room' pair) -> 778/176 (the `lim' pair).

   ===================================================================
   VISIT 2 (2026-12-01) -- WHAT CLOSED THE 36 WORDS
   ===================================================================

   Visit 1's diagnosis was CORRECT and its conclusion about the remedy was
   WRONG.  The 45-word fault really is cross-jumping merging the two copies of
   the "scatter a decorative marker" block, and the target really does keep
   both copies because reload's spill-register rotation exchanges $t1/$t2.
   Visit 1 then set the next agent the task of "making some insn need TWO
   reloads" so the rotation reappears.  THAT IS NOT NECESSARY.  A bare
   `__asm__("")' is an ASM_INPUT, `jump.c:2676-2681' sets `lose = 1' on one, so
   `find_cross_jump' refuses to match across it -- and it emits no instruction.
   Placed as the LAST statement of the `else' of `if (*pc > 0)' (i.e. at the end
   of the SECOND of the two copies) it blocks the merge outright:

       738 words / 423 rows   park (visit 1 best)
       791 words / 391 rows   bare __asm__("") at end of the FIRST copy
                              (the `else' of the func_lo16_80017584 gate)
       790 words / 390 rows   bare __asm__("") at end of the SECOND copy
                              (the `else' of `if (*pc > 0)')  <-- KEPT

   One word and one row better in the second arm, which is the placement
   caution in the brief holding exactly as written.  After the block all 31
   `jal's pair with zero offset (they were +0..+10 before), so `relcand's three
   missing `func_800a6d30' calls -- visit 1's own corroboration -- are gone.

   THE SECOND CHANGE IS A ROW VISIT 1 MEASURED AND REJECTED.  Its table said

       "`D_800E2970_s[idx].unk_0A = 1;' through the bare subscript with
        `room = &D_800E2970_s[idx];' moved AFTER the func_lo16_80017668 call
        ... is 735 words / 411 rows but 66 X against 51, so it is worse where
        it counts.  REJECTED."

   On the blocked body it is 787 words / 376 rows against 790 / 390: THREE
   WORDS AND FOURTEEN ROWS BETTER.  Nothing about the spelling changed; the
   allocation it interacts with did.  This is the stale-rejected-row rule in
   the brief, and it is now measured twice on this park.

       790 / 390   blocked, room = &D_800E2970_s[idx] before the call
       787 / 376   blocked, bare subscript + room assigned after    <-- KEPT

   ===================================================================
   THE RESIDUE NOW: +13 WORDS, AND ~10 OF THEM ARE ONE CAUSE
   ===================================================================

   Opcode histogram decoded from the instruction WORD (not objdump's mnemonic
   text), per `jal'-bracketed region.  Whole body:

       addiu +1  bgtz -1  blez +1  lh +1  lui +1  lw +1  nop +8
       sh +1  sll -1  sra -1  sw +2

   and per region (candidate minus target; regions that net 0 omitted):

       region  3   +1   sw +1
       region  4   +1   nop +2  sw -1
       region 10   +4   addiu +1  lw +1  nop +1  sw +1
       region 11   -1   addiu -1
       region 14   +1   sh +1
       region 17   +1   nop +1
       region 18   +5   lhu +1  lw +1  nop +3
       region 23   +2   addiu +1  sw +1
       region 24   -2   addiu -1  lui +1  lw +1  sll -1  sra -1  sw -1
       region 25   +1   lw +1

   `lw'/`sw' with `nop' is a SPILL/RELOAD difference, and regions 3, 10 and 18
   are ALL THE SAME ONE: **`nr' lives in MEMORY at 0x8C($sp) in the candidate
   and in $s7 in the target.**  Priced site by site off the listing:

       nr = 1       cand `li'+`sw' 2 words; target `addiu $s7,$zero,1' in the
                    `j .Llo16_8001A120' DELAY SLOT, 1 word          region 3
       nr++         cand `lw'/`nop'/`addiu'/`sw' 4 words; target
                    `addiu $s7,$s7,1' at 0x80019EEC, 1 word         region 10
       h[3] = nr    cand `lhu'/`nop'/`sh' 3 words; target
                    `sh $s7, 0x6($v1)' in the `beqz' delay slot at
                    0x8001A140, 1 word                              region 18
       (s16)nr < 2  cand reloads first (`lw'/`nop'); target
                    `sll $s7,16'/`sra'/`slti' straight off $s7      region 18

   against which the target pays `sw $s7, 0xD4($sp)' in the prologue and
   `addu $s7,$zero,$zero' for `nr = 0'.  Net about -7 words if `nr' gets a
   callee-saved register, which would leave about +6.

   *** READ THE PSEUDO NUMBERS BELOW AS BODY-SCOPED.  The MECHANISM is
   confirmed and the numbering is not: on the final 774/203 body `nr' is
   pseudo **96**, not 95, and pseudo 95 is a different quantity that happens
   to have a near-identical signature (7 refs / 511 insns, in MEMORY).  Do
   not carry a pseudo number between bodies -- identify it from the dump each
   time. ***

   WHY IT DOES NOT GET ONE, FROM THE `.lreg'/`.greg' DUMPS OF THE 787-WORD
   BODY (so this is arithmetic, not a guess).  `nr' is pseudo 95 THERE:

       Register 95 used 7 times across 510 insns; crosses 25 calls

   `allocno_compare's key `floor_log2(refs)*refs*10000/live_length' is
   2*7*10000/510 = 274, which is DEAD LAST of the 77 allocnos -- it is literally
   the last name in `;; 77 regs to allocate'.  All nine callee-saved registers
   ($s0..$s7, $fp) are taken, and the LOWEST-priority allocno that holds one is
   pseudo 524 (4 refs / 72 insns, key ~1111).  So `nr' needs

       floor_log2(r) * r * 10000 / 510 > 1111   ->   floor_log2(r)*r > 57

   i.e. r >= 16 weighted references against the 7 it has.  `nr++' sits at loop
   depth 2, and `flow.c:2128' does `reg_n_refs += loop_depth', so a cancelled
   `nr++; nr--;' there is worth 4 references x depth 2 = 8.

   THE ARITHMETIC IS RIGHT AND IT NEEDS **TWO** PAIRS, WHICH IS WHY THE
   ONE-PAIR SWEEP READS AS A CLEAN NEGATIVE.  Measured, all at the same site
   (immediately after `nr++' inside the generation double loop):

       1 pair    787 words / 376 rows   EXACTLY INERT, byte-identical to base
       2 pairs   778 words / 286 rows   <-- KEPT
       3 pairs   778 words / 294 rows
       4 pairs   778 words / 297 rows
       2 pairs, moved to the END of the same arm (after
       `*(s32 *)cnt[idx] += 0x1010101;')
                 778 words / 286 rows   identical to the above

   So the lever SATURATES at two and then decays slightly, and the one-pair
   measurement is not a weak negative -- it is a *zero*.  **This is the reason
   to price a device at more than one copy before recording a negative for
   it**, and `refsweep' only ever inserts one pair, so its negative on `nr'
   was true and useless.  Position within the arm is inert; the COUNT is the
   whole lever.

   *** AND THE REFERENCE-COUNT-ONLY MODEL OF WHY WAS HALF WRONG.  CORRECTED
   FROM THE `.greg'/`.lreg' OF THE FINAL BODY. ***  This park previously
   predicted the threshold from `reg_n_refs' alone (7 -> ~15 -> ~23).  On the
   774/203 body `nr' is pseudo 96 and the dumps say:

       before (787-word body)   used  7 times across 511 insns   key   273
       after  (two pairs)       used 34 times across 299 insns   key  5685

   so the pairs do TWO things, not one: they take the weighted reference count
   from 7 to **34** (five increment/decrement statements, each a read and a
   write, all at loop depth 2 under `flow.c:2128's `reg_n_refs += loop_depth')
   AND they CUT THE LIVE LENGTH from 511 to **299**, because the extra sets
   break the range up.  The denominator halving is worth about as much as the
   numerator, and a model that watches only the refs underestimates the
   device by roughly 2x.  The key goes up 21x and clears the lowest
   callee-saved holder -- pseudo 514 on the final body, `used 4 times across
   72', key **exactly 1111**, which is the same number the 787-word body's
   pseudo 524 gave, so that part of the old arithmetic held.

   THE PRIORITY FORMULA IS VALIDATED ON THIS BODY, NOT INHERITED.  Sorting
   `.greg's `;; 77 regs to allocate' list by
   `floor_log2(refs) * refs * 10000 / live_length', with refs and
   live_length read from `.lreg' (whose `dump_flow_info' runs AFTER
   `local_alloc', so its numbers ARE `allocno_n_refs'/`allocno_live_length'),
   reproduces the printed order with **0 violations across all 77 allocnos**.
   Never take these from `.flow': those are pre-doubling and can order two
   allocnos the opposite way.

   THE `REG_EQUIV' PARAMETER-DOUBLING LEVER DOES NOT APPLY TO THIS FUNCTION
   AT ALL, and that is worth writing down so nobody spends a visit on it.
   `update_equiv_regs' doubles `reg_live_length' only for a single-set pseudo
   carrying a `REG_EQUIV (mem <incoming arg slot>)' note, and only
   `assign_parms' attaches that note.  `func_lo16_80019AF8' is
   `(void)' -- it has NO parameters -- so no pseudo in it can carry the note,
   nothing is being doubled, and the related trick (a cancelled pair REMOVING
   the doubling by making `reg_n_sets != 1', which `local-alloc.c:1042'
   `continue's on before the `*= 2' at `:1101') has nothing to act on here.
   Both of this body's cancelled pairs are on `nr', a plain local, and what
   they buy is the refs-and-live-length change measured above.

   With `nr' in a register regions 3 and 10 go CLEAN and region 18 falls from
   +5 to +1, exactly as the site-by-site pricing above predicted, and all 31
   `jal' deltas sit in [-1, +4].  New histogram at 778 words:

       whole body:  addiu +1  addu +2  bgtz -1  blez +1  lh +1  lhu -1
                    lui +1  lw +2  nop -1  sh +1  sll -1  sra -1
       region  4   +1   nop +1
       region  8   -1   addu -1
       region 11   -1   addiu -1
       region 14   +1   sh +1
       region 18   +1   nop +1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1 lui +1 lw +1 nop +1 sll -1 sra -1 sw -1
       region 25   +1   lw +1
       region 27   +1   addiu +1 addu +2 bgtz -1 blez +1 lh +1 lhu -1 nop -2

   Regions 23/24/25 are visit 1's item 2 -- the `%hi(D_8001F668)' loop hoist
   that costs phase 2 a register, with the missing `sll 16'/`sra 16' sitting
   in the same place.  That is where the next visit should start.

   ===================================================================
   WIDTHS -- `widthsweep' ON THE 778-WORD BODY, AND ITS OWN BEST IS A
   DIFFERENT PROGRAM
   ===================================================================

   `widthsweep' had never been run on this park and it is where the last
   words are.  Its finished answer is **277 rows / 774 words** from four
   changes, and ONE OF THEM IS NOT THIS FUNCTION:

       s16 -> s32 cx       safe, and COMPENSATION -- see below
       u8  -> s32 *cn      *** WRONG PROGRAM.  REJECT. ***
       s32 -> s16 rx       safe
       s32 -> s16 ry       safe

   `cn = &cnt[nxt][((dd + 4) & 7) >> 1];' then `*cn = *cn - 1;'.  As `u8 *'
   that is a BYTE decrement of one lane of the four-byte `cnt' row, which is
   what the target does -- 0x8001A4A4 region reads `lbu'/`addiu -1'/`sb'.  As
   `s32 *' it decrements the whole word and writes four bytes.  The tool's
   object diff cannot see it; `s16 -> s32 dd' (which it also offered, twice)
   is the same class, since `&dd' is passed to
   `func_lo16_8001A768(s16 *, ...)' and the target does `sh $fp, 0x70($sp)' /
   `lh' on that slot.  Neither is in the live body.

   SPLIT, the three safe ones measure (all on the 778/286 body):

       s16 rx alone                      778 / 283
       s16 ry alone                      778 / 332   <-- 46 rows WORSE
       s16 rx + s16 ry                   778 / 278   <-- best shape-honest
       s32 cx + s16 rx + s16 ry          774 / 283   <-- LIVE, word-exact
       s32 cx alone                      774 / 291

   `ry' ALONE IS A 46-ROW REGRESSION AND THE PAIR IS A 5-ROW WIN, so this is
   the brief's "changes that only pay together" shape -- do not price either
   narrowing on its own.  Both are safe on range (`rx', `ry' are
   `rand(0, 0x40/dim/2 - 1) + x * (0x40/dim)', so at most ~63) and both feed
   `s16' call arguments and `s16' struct fields, so the narrowing is witnessed.

   `s32 cx' IS COMPENSATION AND MUST NOT BE READ AS SHAPE.  The target
   sign-extends BOTH `cx' and `cy' from 16 bits in each of the two marker
   copies -- 0x8001A08C/0x8001A098 `sll $s0,16'/`sra $s0,16' for `cy' and
   0x8001A09C/0x8001A0A0 for `cx', feeding `(cy << g->unk_14) + cx' -- so
   `s16 cx' is the honest declaration.  Widening it DELETES three `sll'/`sra'
   pairs the target has and the four words it saves come back as
   `lui +1 / lw +2 / addu +2 / addiu +1' elsewhere.  The histogram is the
   proof: the honest 778-word body reads `sll -1 / sra -1' and the word-exact
   one reads `sll -3 / sra -3', with regions 14 and 17 flipping from +1/0 to
   -1/-2.  **So the four words are still unexplained; `s32 cx' only moves
   them.**  Revert that one token to get the shape back.

   ===================================================================
   THE FRAME WAS 8 BYTES SHORT -- CLOSED, AND IT WAS WORTH 32 ROWS
   ===================================================================

   *** SOLVED: move `s16 x; s16 y;' ABOVE the pointer declarations.  774/283
   with a 0xD8 frame becomes 774/251 with a 0xE0 frame and a slot layout
   identical to the target's.  The diagnosis below is kept because it is what
   predicted the lever and the precondition it had to satisfy. ***

   Candidate `.frame $sp,216' (0xD8); target `addiu $sp, $sp, -0xE0' (224).
   Every one of the ten callee-saved stores and ten restores therefore has a
   displacement 8 lower than the target's, which is twenty `R'/`X' rows plus
   the two `addiu $sp' words, for free, the moment the frame size matches.
   `relcand' is already CLEAN on this body (4 data symbols, 31 calls, 0
   mismatch), so nothing structural is missing -- this is purely slot layout.

   The two layouts, read off `out.s' and the listing:

       candidate spills   0x70 0x74 0x78 0x80 0x88 0x8C 0x90 0x94 0x98
                          0x9C 0xA0 0xA4 0xA8        (ends 0xAC)
                 saves    0xB0 .. 0xD4
       target    spills   0x70      0x78 0x80 0x88 0x8C 0x90 0x94 0x98
                          0x9C 0xA0 0xA4 0xA8 0xB0   (ends 0xB4)
                 saves    0xB8 .. 0xDC

   Thirteen slots each.  TWO differences, 4 bytes apiece: the candidate FILLS
   the 4-byte hole at 0x74 that `dd' (the declared `s16' local at 0x70) leaves
   and the target does not, and the target's 0xA8 slot has an 8-byte stride to
   0xB0 where the candidate's has 4.  `reload1.c alter_reg' passes align = -1
   when total_size != inherent_size, which gives a HImode spill
   BIGGEST_ALIGNMENT (8), and `alter_reg' walks pseudos in REGNO order, which
   is declaration order for locals -- so DECLARATION ORDER is the lever here
   and the precondition the brief asks for (is a slot actually in the wrong
   place?) is SATISFIED, unlike the parks where it measured inert.

   AND THE MECHANISM IS EXACTLY THAT.  `x' and `y' are the two HImode reload
   spills.  Declared BELOW the pointers they get HIGHER regnos, so `alter_reg'
   reaches a pointer first, gives it the 4-byte hole at 0x74, and `x'/`y' then
   take 0x78/0x80 -- thirteen slots in 60 bytes.  Declared ABOVE the pointers
   they are reached first, each demands BIGGEST_ALIGNMENT, the 0x74 hole is
   SKIPPED and every later slot shifts up 4; the top slot then lands at 0xB0
   exactly as in the target and the frame rounds to 0xE0 -- thirteen slots in
   68 bytes.  One declaration move, 32 rows, 0 words.
   **The 8 bytes are not "one more spilled pseudo" -- they are the same
   thirteen slots laid out with two alignment holes instead of none**, which
   is why counting spilled pseudos was the wrong way to look for it.

   AND THE SPACE IS NOW EXHAUSTED, which is the brief's expected result once a
   layout matches: `s16 cy' hoisted up beside `x'/`y' is 774/251 and `x'/`y'
   moved ABOVE `dd' is 774/251 -- both EXACTLY INERT.  Do not sweep
   declaration order again on this body; the thirteen slots are in the
   target's thirteen places and there is nothing left to permute.

   ===================================================================
   WHAT THE 197 ROWS ARE, AND THE ARITHMETIC FOR THEM
   ===================================================================

   Row classes on the live 774/197 body: **48 X, 22 +, 24 -, 103 R.**  The
   `+'/`-' rows have more than halved since 233 (52/43 -> 22/24), so the
   insertion/deletion residue is genuinely going away; `R' (same instruction,
   different register) is 103 and has barely moved (109 -> 103).  **The
   remaining residue is a register-assignment cascade and nothing else.**
   Histogram: `addu +2  lhu -1  lw +2  nop +2  sll -2  sra -3', and the
   `sll -2 / sra -3' is entirely the `s32 cx' compensation (regions 14 and 17).

   THE PRIORITY FORMULA IS A CALCULATION -- BUT IT PREDICTS THE ORDER, NOT
   THE OUTCOME, AND THAT DISTINCTION IS LOAD-BEARING HERE.  Validated on this
   body: sorting `.greg's 77 allocnos by
   `floor_log2(refs)*refs*10000/live_length' from `.lreg's numbers reproduces
   the printed `;; regs to allocate' order with **0 violations**.  But the
   lowest-priority allocno that actually HOLDS a callee-saved register is
   pseudo 514 (`used 4 times across 72', key 1111, in $s4) and **eleven
   MEMORY allocnos outrank it** -- pseudo 183 at 5421, 247 at 4736, 81 at
   4354, 217 at 3970, 88 at 3461, 82 at 2835, 781 at 2278, 177 at 2164, 219
   at 1747, 798 at 1722, 594 at 1719.  They were tried FIRST and failed, and
   514 succeeded later because its 72-insn / 1-call range is disjoint from
   whatever holds $s4 elsewhere.

   **So "raise X's key above Y's and X takes Y's register" is only valid when
   X and Y actually compete over an overlapping range.**  That is why it
   worked for `nr', which spans nearly the whole function and conflicts with
   everything, and it is why a short-lived quantity will not move by reference
   count however much weight it is given.  Before spending a visit on this
   lever, read the conflict sets for the specific pair, not just the keys.

   ===================================================================
   WHAT THE 251 ROWS WERE (one body earlier)
   ===================================================================

   On the 774/251 body (one do-while before the live 774/244 one, so these
   proportions are the right order): 47 X, 52 +, 43 -, 109 R.  **109 of 251 are
   register NAMES only** and there is no systematic permutation to undo -- the
   twenty commonest pairs are
   v0/v1 x11, v0/s1 x10, t2/t1 x8, a3/s7 x7, t1/t2 x6, s3/s0 x6, a0/v1 x6,
   s1/s2 x4, s3/s1 x4, s4/s3 x4, s6/fp x4, t2/v1 x4, s2/s1 x3, v1/v0 x3,
   s7/a0 x3 ... i.e. a cascade, not one swap.  (`$fp' IS `$s8'/`$30'; objdump
   prints `s8' where the listing prints `$fp', and the s6/fp pairs above are
   real, not that alias.)  The +4-word regional faults listed earlier --
   region 4 and region 18 each a load-shadow `nop', region 23 an
   `addiu'+`sw' pair, regions 8/11/24 each -1 -- are the places to aim at;
   everything else is downstream of them.

   ===================================================================
   ALL THREE SWEEPS RE-RUN ON THE WORD-EXACT 774/251 BODY, AND EVERY
   ONE OF THEIR BEST FINDS READS AN UNINITIALISED LOCAL
   ===================================================================

   This is worth stating as a group because it is three tools failing gate 2
   the same way on one body, and all three bases confirmed 251 rows / 774
   words first:

   - `widthsweep' final **244 rows / 774 words**, changes `u8 -> s32 *cn' and
     `s16 -> s32 dd'.  BOTH ARE DIFFERENT PROGRAMS, for the reasons above
     (`*cn = *cn - 1' must be a BYTE decrement -- the target reads
     `lbu'/`addiu -1'/`sb' -- and `&dd' is passed to
     `func_lo16_8001A768(s16 *, ...)' with the target doing `sh'/`lh' on
     0x70($sp)).  REJECTED.  With both removed `widthsweep' has nothing left:
     every safe width is already in the live body.
   - `refsweep' round 0 best **246 rows**, `dd++; dd--;' before
     `*(s32 *)cnt[i] = 0;'.  That statement is in the FIRST init loop and `dd'
     is assigned only inside the 0x400 carve loop (`dd = d;'), so the pair
     reads an indeterminate value.  It is milder than the devsweep class --
     a cancelled pair has no control effect and `dd' is dead until `dd = d;'
     -- but it is still a read of an uninitialised local for 5 rows, so it is
     recorded here in prose and deliberately NOT in the body.  `refsweep'
     swept all 26 names at that position and `dd' is the only one that
     improves, so there is no safe substitute at that site.
   - `devsweep' round 0 **249, 248 then 247 rows**, `if (cc)' duplicated arms
     around `qq[1] = 0;', around `*(s32 *)cnt[i] = 0;' and around `i++;'.
     `cc' is assigned only as `cc = &cnt[idx][(u16)d >> 1];' inside the carve
     loop, hundreds of instructions later.  Every one of the three is the
     brief's documented devsweep UB class exactly.  REJECTED.

   - `devsweep', SAME ROUND, ALSO OFFERED A SAFE ONE AND SPLITTING WAS WORTH
     ALL OF IT: `do { q->unk_00 = 2; } while (0);' in the `nr < 2' fallback,
     at 244 rows stacked on the three UB arms.  **Measured ALONE on the
     774/251 body it is 774/244 -- the entire 7 rows are the safe device and
     the three uninitialised-read arms contribute NOTHING.**  It is in the
     live body.  It has no condition variable at all, so there is nothing to
     gate; `q = D_800E2970_s;' is the statement immediately above it.  Depth
     sweep: depth 2 is 244 (inert, so it SATURATES at 1, unlike the
     `func_s03_80024020' case where depth 2 paid a further 8), and extending
     the wrapper to cover `q->unk_02 = 2;' as well is 245, one row WORSE.

   - `devsweep', SAME ROUND AGAIN: `if (x)' and then `if (y)' duplicated arms
     around `*cc = *cc - 1;' in the carve loop, 242 and 240 stacked.  **THESE
     TWO PASS THE GATE.**  `y = idx / *(s32 *)D_8001F660;' and
     `x = idx % *(s32 *)D_8001F660;' are executed immediately above the `do'
     loop on every path that reaches the statement, so neither reads an
     uninitialised local.  Split and measured alone on the 774/244 body:
     `if (y)' is **774/233** (11 rows) and `if (x)' is 774/235 (9).  `if (y)'
     is in the live body.
   - `devsweep', `do-while around q->unk_0A = 1;' at 243 stacked: ALONE on
     774/244 it is **774/245, one row WORSE**.  A device that only looks good
     on top of three uninitialised reads.  REJECTED.

   - `devsweep' RE-RUN A THIRD TIME on the final 774/233 body (base
     confirmed, "2 device(s) already in the body"): its round-0 finds are
     `if (cc)' duplicated arms again -- around `qq[1] = 0;' (227),
     `*(s32 *)cnt[i] = 0;' (225) and `i++;' (224) -- i.e. the SAME three
     uninitialised-`cc' sites it has offered on every body.  `cc' is assigned
     only inside the carve loop.  All three REJECTED again.  The tool has one
     persistent false basin on this function and it is worth knowing that
     before spending a visit on its numbers.

   **SO NEITHER TOOL'S FINAL ANSWER IS USABLE ON THIS BODY** -- each stacks
   later rounds ON TOP of its round-0 best, so both `best.c' files are built
   on an uninitialised read -- **and splitting EVERY find individually is what
   separated 18 real rows from the noise.**  Of devsweep's six reported finds
   on this body, two are genuine and safe (-7 and -11 rows, both in the live
   body), one is a 1-row REGRESSION that only read as a win while stacked on
   UB, and three are the uninitialised-condition class.  That is the brief's
   gate 3 paying in both directions in one run.

   ===================================================================
   THE SWEEPS RE-RUN AGAIN ON THE 204- AND 197-ROW BODIES
   ===================================================================

   Worth recording because it is three more data points for "a sweep's price
   is body-scoped", and because the UB basins are now a documented constant
   of this function rather than a surprise.

   On the 204-row body (the permuter's change just applied):
   - `widthsweep' FINISHED at 203, one change, `s32 -> s16 d'.  SAFE, kept.
     It had nothing on the 233-row body.
   - `refsweep' round 0: `dd++/--' at 199 (UB, `dd' unassigned there) and then
     `room++/--' before `room->unk_00 = rx + 1;' at 198, STACKED on it.
     Split onto the 203-row body the `room' pair alone is **774/197**.  SAFE
     -- `room' is assigned on the line above -- and kept.
   - `devsweep' round 0: the same three `if (cc)' sites, 198/196/195.  UB,
     rejected for the fourth time.

   On the 197-row body (the live one):
   - `widthsweep' FINISHED: **no width change helps.**  Every safe width is
     in the body.
   - `refsweep' best: `dd++/--' again, 192.  Still the uninitialised read,
     still rejected -- and note it is worth 5 rows here and was worth 5 on the
     251-row body, so unlike the others this one is NOT growing.
   - `devsweep': `if (cn)' around `*(s32 *)D_8001F660 = 4;' (196), then
     `if (q)' around `D_8001F668 = 0;' (194) and around `i++;' (193).
     **ALL THREE UB**: `cn' and `q' are first assigned inside the carve loop
     and the `nr < 2' branch respectively, hundreds of instructions after
     these statements, which sit in the opening dimension draws and the
     D_8001F6A8 init loop.  Rejected.
   *** BOTH WERE RE-RUN TO COMPLETION AFTERWARDS AND BOTH PAID.  SEE THE NEXT
   SECTION; the caveat below is kept only as the record of why they had to be
   re-run. ***

   **HONEST CAVEAT ON THOSE LAST TWO: I STOPPED THEM part-way through ROUND
   0** -- neither printed a `final' line -- so they are not complete negatives
   on the 197-row body, only the best each had found when it was killed.
   `widthsweep' DID finish there.
   (And the reason they were stopped early is itself worth one line, because
   it is the brief's waiter trap wearing new clothes: my wait loop,
   `while ...; if ! ps -eo args | grep -F PAT | grep -v grep >/dev/null',
   printed "BOTH DONE" while both were demonstrably still running, and a
   `ps -eo pid,args' a minute later listed six live processes.  **A waiter
   that reports completion is a measurement like any other -- check it against
   the process list before believing it.**  Nothing was mis-measured as a
   result, because every number in this park came from an explicit
   `aligndiff' with a canary rather than from a sweep's log.
   I could NOT reproduce the false negative afterwards and therefore do not
   claim a cause -- but one plausible one is ELIMINATED: `ps -eo args' is not
   truncating on this machine (its longest line measured 1147 characters), so
   the pattern was not being cut off past column 80.  The `| grep -v grep'
   guard was present and did its job.  **The remedy is not a better pattern,
   it is not polling at all:** the completed runs recorded below were launched
   as background jobs whose EXIT the harness reports, so no shell of mine
   decides whether they finished.  Use that, or wait on a captured PID with
   `kill -0`; do not hand-roll a `ps | grep` loop.)
   A later round-0 candidate is exactly where the two safe devices came from
   on an earlier body, so this is the cheapest unfinished work in the park:
   re-run `refsweep' and `devsweep' on the live body with a longer timeout.

   AND THE UB IS DOING THE WORK, PROVED RATHER THAN ASSUMED.  `devsweep's
   best UB arm on the 197-row body is `if (q)' around `D_8001F668 = 0;' at
   194.  Re-placing the SAME duplicated arm at the SAME statement on
   definitely-assigned conditions instead:

       if (lim)   775 words / 305 rows
       if (qq)    775 words / 211 rows
       if (g)     776 words / 307 rows

   -- every one a regression AND a word long, where the uninitialised `q'
   version is word-exact and -3.  So the three rows are the uninitialised
   read, not the device, which is the brief's own finding on `func_800ADE74'
   reproduced here.  **A duplicated arm is not generally free on this body**;
   only the `*cc = *cc - 1;' site is, and that one is gated on `y'.

   THE PATTERN IS STABLE AND IS THIS FUNCTION'S SIGNATURE: `devsweep' has
   offered an uninitialised-condition arm as its round-0 best on every one of
   the SIX bodies it has been run on here, cycling through `cc', `cn' and `q'
   -- the three pointers assigned latest in the function.  Two safe devices
   have ever come out of it (the `do-while' and `if (y)'), both found further
   down a round, both still in the body.  **Read past round 0.**

   ===================================================================
   THE TWO PARTIAL RUNS FINISHED -- AND FINISHING THEM WAS WORTH 10 ROWS
   ===================================================================

   Re-run on the 197-row body as BACKGROUND jobs with a 5400s timeout, so
   nothing of mine had to decide when they ended.  Both COMPLETED (each
   printed its `final' line).  Both of their final answers are contaminated
   and both contained one real find, so the split is the whole story:

   `refsweep' final **182 rows**, two devices:
       `lim++/--' before `cc = &cnt[idx][(u16)d >> 1];'   SAFE
       `dd++/--'  before `*(s32 *)cnt[i] = 0;'            UB -- REJECTED
     Split: the `lim' pair ALONE on the 197-row body is **774/187**, ten rows,
     zero words.  `lim' is assigned `lim = 0x400;' unconditionally at the top
     of the function, so it is nowhere near the uninitialised class.  It
     SATURATES AT ONE -- two and three pairs both measure 774/187.  KEPT.

   `devsweep' final **190 rows**, three devices:
       `if (q)'   arm around `i++;'                       UB -- REJECTED
       `if (nxt)' arm around `D_8001F668 = 0;'            UB -- REJECTED
       `if (pc)'  arm around `idx = (idx + 1) % (...)'     safe but see below
     `pc' IS definitely assigned there -- `pc = &fl[idx];' is unconditional in
     the generation double loop, both dimension loops always run at least once
     (dims are 2..4), and the carve loop is only reachable with `nr >= 2',
     which requires that body to have executed.  So this one passes gate 2.
     **It still does not go in.**  Split: `if (pc)' ALONE is 774/196, worth
     ONE row; stacked on the `lim' pair it is **774/208, twenty-one rows WORSE
     than the `lim' pair by itself**.  So devsweep's apparent 7-row gain at
     that site was almost entirely its two uninitialised reads, and the one
     legitimate device in its answer is actively harmful in combination.
     REJECTED on the composition, not on the gate.

   **THAT IS THE REVERSE OF "changes that only pay together", and it is worth
   naming: two individually-POSITIVE changes that are strongly NEGATIVE in
   combination.** The brief has the forward case (inert or worse alone,
   good together); this is the same warning read backwards, and the only way
   to see either is to measure every subset rather than the tool's answer.

   So the tally for the whole sweep cycle on this park: of the eleven distinct
   finds the two tools have reported across all bodies, THREE were real and
   safe (`do-while', `if (y)', and now the `lim' pair -- 7, 11 and 10 rows,
   all in the body), one was safe-but-anti-synergistic (`if (pc)'), one was a
   1-row regression that only read as a win on top of UB, and six were the
   uninitialised-condition class.

   `stmtsweep': 0 movable assignments, final 286/778 -- genuinely empty.
   `partsweep': 4 expression groups (`&D_800E2970_s[idx]' over {q, rc, room},
   `0' over {i, nr}, `D_800E2970_s' over {base, q},
   `(idx + 1) % (...)' over {idx, j}), 11 partitions, NO partition helps.
   `refsweep' on the 778-word body: nothing better than the base at gap 4 --
   every find traded words for rows (776/398, 776/327, 775/310, 774/314) and
   its key took them because `abs(words - 774)' dominates, which is the key
   inversion the brief warns about, seen directly.
   `refsweep' RE-RUN on the WORD-EXACT 774/251 body, where the key IS correct:
   its only round-0 improvement is the uninitialised `dd' pair at 246 (above).
   So on a word-exact body `refsweep' has nothing safe for this function, and
   `stmtsweep', `partsweep' and `widthsweep' are all genuinely empty as well.
   Every one of the five sweeps has now been run on a word-exact body; the
   only safe finds in the whole cycle were devsweep's two, and both are in the
   live body.

   MEASURED AND REJECTED ON THE 787/778-WORD BODIES:

   - `y++; y--;' BEFORE `rh = 5;' -- `refsweep's own best find, and it is a
     TRAP.  On the 787-word body it is **775 words / 368 rows**, i.e. a gap of
     +1, and `refsweep's ranking key `(abs(words - target), rows)' therefore
     prefers it to everything else and swept two more rounds from it.  Its
     histogram is `addu +8 / lhu -6 / sh -6': the pair pushes `y' OUT of the
     target's 0x80($sp) slot and into a callee-saved register, so twelve
     `lhu'/`sh' pairs the target really has disappear and eight `addu' copies
     the target does not have appear.  The word count moved 12 the right way
     while the SHAPE got further from the target -- the brief's
     "new nonzero mnemonic class the target does not have" test, failing.
     Stacked on the two `nr' pairs it is **771 words / 374 rows**: three words
     SHORT and 88 rows worse than 778/286.  REJECTED on shape, twice.
   - `nr' pair counts other than 2: see the saturation table above.
   - TWO MORE SAFE DUPLICATED ARMS, BY HAND, on definitely-assigned `x' in the
     carve loop, to see whether a second one compounds: `if (x)' around
     `room->unk_0C = 1;' is **783 words / 290 rows** and `if (x)' around
     `D_8001F668 = D_8001F668 + 1;' is **783 words / 423 rows**.  Both are
     NINE words long -- unlike the `*cc = *cc - 1;' site, these statements
     store through a pointer/symbol and the duplicated arm emits real code
     rather than collapsing.  So the device is NOT free wherever it is placed
     on this body; the `*cc' site is special and placement is the whole value,
     exactly as the brief says.  REJECTED.

   - `insn_count' DOUBLING VIA `base = D_800E2970_s;'.  The brief's free
     `move_movables' budget doubling -- take a statement sitting just above the
     outer loop and write it as the first statement of the inner loop -- aimed
     at visit 1's item 2 (the candidate hoists `%hi(D_8001F668)' out of the
     0x400 loop and the target does not).  Moving `base = D_800E2970_s;' from
     above the `do' into the `for (i = 0; ...)' search loop is
     **796 words / 491 rows**: 9 words and 115 rows WORSE.  The precondition
     fails -- `base' is READ inside that loop, so this is not the free
     statement move the lever wants.  REJECTED.

   ===================================================================
   WHERE VISIT 3 SHOULD START
   ===================================================================

   The body is word-exact, the frame and all 26 stack displacements match,
   `relcand' is clean, and the `+'/`-' residue is down to 22/24 against 103
   register-name rows, so everything left is register assignment and
   instruction order.  **Start on the 778/176 body (see THE FORK above), and
   the first job there is the four words.**  All five sweeps have now been run
   on three successive word-exact bodies and the only things they still offer
   are the uninitialised-read basins.  By the brief's own rule, that is when
   cross-loop-boundary statement PLACEMENT is the space to search by hand --
   no sweep varies which loop a statement sits in.  Four named, priced
   targets, in order of what they explain:

   1. **Region 23, the one remaining 2-word fault.**  The target spills `&fl'
      (`addiu $t1, $sp, 0x20' at 0x8001A2BC) to 0xA8($sp) in the
      `jal func_800A6D30' delay slot at 0x8001A2D8, and uses it as the base
      for `fl[idx]' in the search loop (`lw $t1,0xA8($sp)' /
      `addu $v0,$t1,$s2' / `lb').  The candidate spills `&cnt' (`$sp+0x30')
      to 0xA0($sp) instead and pays an extra `addiu'+`sw'.  Two DIFFERENT
      pointers chosen as the thing to keep; that is a placement/pressure
      question about the search loop, not a width.
   2. **Regions 4 and 18, one load-shadow `nop' each.**  In the init loop the
      target fills the `lhu $t1,0x80($sp)' shadow with `addiu $s2,$s2,0x1'
      (`i++') and puts the `cnt' giv increment `addiu $s0,$s0,4' in the
      `bgez' DELAY SLOT; the candidate does the opposite -- `addu $16,$16,4'
      ahead of the `lhu', `#nop' in the shadow, `addu $17,$17,1' in the delay
      slot.  The two increments are simply SWAPPED between the two slots.
      A load shadow is a sched2 decision (`mips.md' has no load
      `define_delay', so no asm and no reorg can reach it), and the brief's
      counter-side lever does NOT apply here because its precondition fails:
      `i' is read in the loop body, in both subscripts.
   3. **Visit 1's item 2 is still open and is regions 24/25.**  The candidate
      hoists `%hi(D_8001F668)' out of the 0x400 loop; the target materialises
      `lui $a0, %hi(D_8001F668)' inside the join block at 0x8001A498 and
      spends that register on `cnt + idx*4' ($s7 at 0x8001A3A0) instead.  The
      free `move_movables' budget-doubling route to stopping that hoist is
      REJECTED (see above) because the only statement above the loop that
      could carry it, `base = D_800E2970_s;', is read inside the loop.
   4. **Then `s32 cx'.**  It is the last compensation in the body.  Closing
      the four real words lets it go back to `s16 cx' and the two marker
      copies get their `sll 16'/`sra 16' pairs back.

   It was a good permuter candidate and that paid: the run on the committed
   774/233 body is what found the arm swap (see above).  **The permuter has
   now been spent on THIS body and plateaued** -- base=9295 -> best=7965 in
   three minutes, and forty more minutes found nothing better -- so re-import
   it only after a change has moved the allocation, which is the same rule as
   for the sweeps.  The 778/176 shape-honest body has never been permuted.

   ===================================================================
   VISIT 1's TABLE BELOW -- STILL TRUE unless marked STALE
   ===================================================================

   An earlier agent was assigned this body and was killed by a usage limit
   before writing any C at all, so nothing was inherited.  dngtwin finds no
   carved sibling at ratio >= 0.70 and every callee but
   func_800A6D30/func_800A6DA4 is in this unit, so there is no twin.

   WHAT IT IS: the dungeon GENERATOR.  It picks a room grid of
   cols x rows (each independently 2, 3 or 4 from one rand draw), marks
   roughly three quarters of the cells as wanted, tries to place a rectangular
   room in each wanted cell, then runs a 0x400-iteration randomised
   depth-first carve that joins rooms through the four directions, recording
   each join as a byte pair in D_8001F6A8 and counting the joins in
   D_8001F668.  It returns 1 if func_lo16_8001AC4C refuses a corridor and 0
   otherwise.  cols is `*(s32 *)D_8001F660', rows is `D_8001F664' and EVERY
   product in the body is `D_8001F664 * *(s32 *)D_8001F660' -- rows first,
   written INLINE at all eight sites, never through a local: a local keeps the
   product live and the target recomputes the two `lw's and the `mult' after
   every loop exit, which is cse's extended-basic-block boundary.

   STALE -- THE 45-WORD BLOCK IS CLOSED.  Visit 1's analysis of it is kept
   because it is correct and it is what made the device placeable:

   Words 270..320 and 321..372 of the target are TWO COPIES of the same
   "scatter a decorative marker in this cell" block -- the `else' of the
   `fl[idx] > 0' gate and the `else' of the func_lo16_80017584 gate.  I
   normalised both and diffed them: they are instruction-for-instruction,
   immediate-for-immediate IDENTICAL for 49 of 51 insns, and the ONLY
   difference is that $t1 and $t2 are EXCHANGED at every single reload point:

       copy 1   lui $t1 F660 / lw 0x90($sp)->$t2 / mflo $t1 / lui $t2 F664 /
                lw 0x8C->$t1 / lui $t2 E2970 / lui $t2 333C / lui $t1 EA000
       copy 2   lui $t2 F660 / lw 0x90($sp)->$t1 / mflo $t2 / lui $t1 F664 /
                lw 0x8C->$t2 / lui $t1 E2970 / lui $t1 333C / lui $t2 EA000

   cross-jumping is `jump_optimize (insns, 1, 1, 0)' at toplev.c:3142, which
   runs AFTER reload and sched2 and compares with `rtx_renumbered_equal_p',
   i.e. on HARD registers.  The exchange therefore limits the match to the one
   final `sh $v0, 0x2($v1)' -- which IS merged, at .Llo16_8001A0CC -- and the
   other 50 insns of copy 2 survive.  The exchange exists because reload
   rotates its spill registers (`last_spill_reg') and copy 1 contains exactly
   ONE MORE RELOAD than copy 2: the `lw $t2, 0x94($sp)' that reloads the `pc'
   pointer for copy 1's extra `*pc = 0;'.  One extra reload shifts the phase by
   one and the whole block comes out with the two names swapped.
   MY BUILD HAS ONLY ONE SPILL REGISTER, so the two copies came out
   byte-identical and cross_jump merged all 50 insns.  Visit 2 did not have to
   recreate the rotation: the ASM_INPUT blocker above makes the merge illegal
   whatever the register names are.

   STALE -- re-measure before trusting.  Visit 1's remaining residue table,
   all of it allocation.  Every row was measured on the 738-word MERGED body
   and the allocation has moved comprehensively since (one of its REJECTED
   rows is now +3 words / +14 rows, see above):

   1. GENERATION PHASE, 2 values on the wrong side.  The target holds `nr'
      in $s7 and `rw' in $fp and SPILLS `(s32)x' to 0x90($sp).  I hold
      `(s32)x' in $s0 and `room' in $s5 and spill `nr' (0x8C) and `rw'
      (0x98).  My ten callee-saved demands are {(s32)x, idx, 4 args, room, rh,
      0x40} against the target's nine {nr, 0x40, rw, rh, idx, 4 args}: the
      target REUSES the two dead argument registers $s1 and $s0 for `idx * 4'
      and `room' immediately after copying the four arguments into $a0..$a3,
      while my build computes `room' BEFORE the argument copies and so needs
      a tenth register.  VISIT 2: this is the one that paid -- moving `room'
      after the call is the 787/376 change above -- and the `nr' half is still
      open, now with the priority arithmetic that prices it.
   2. PHASE 2, one wasted register.  My build hoists `%hi(D_8001F668)' out of
      the 0x400 loop into $s7; the target does not hoist it at all (it
      materialises `lui $a0, %hi(D_8001F668)' inside the join block and shares
      it across all four accesses) and spends $s7 on `cnt + idx * 4' instead,
      which my build spills to 0xA0($sp).  VISIT 2: this is regions 23/24,
      +2 and -2.  The `move_movables' budget route to it is REJECTED above.
   3. The A-init loop's `y--' is read late in my build (`lhu' + `nop' where
      the target fills the load delay with `idx++'), 4 words.  VISIT 2: the
      loop is now the SAME LENGTH as the target's (14 insns each) -- the
      candidate fills the `jal' delay slot with `&fl[i]' and pays a `#nop'
      after the `lhu', the target leaves the `jal' slot empty and fills the
      load shadow with `i++'.  A load shadow is a sched2 question and no asm
      can fill one (mips.md has no load `define_delay').
   4. The `nr < 2' single-room fallback is ~6 words short.  VISIT 2: it is now
      +5 words LONG and it is the `nr' spill, region 18.

   FACTS MEASURED IN VISIT 1 (against the 738 / 423 body):

   - THE TWO 2/3/4 DIMENSION DRAWS MUST STORE INSIDE EACH ARM.  Written
     `if ((r & 0x7F) == 0) { *(s32 *)D_8001F660 = 2; } else if ...' the three
     arms each end `lui'/`li'/`sw', cross-jumping merges only the `sw', and
     the target's shape falls out exactly -- a `lui' in arm 1, a second `lui'
     in arm 2's `bnez' DELAY SLOT serving arms 2 and 3, one `sw' at the join.
     Hoisting the store out (`i = 2/3/4;' then one `*(s32 *)D_8001F660 = i;')
     is 732 words / 449 rows: 6 WORDS AND 26 ROWS.  This is the cheapest
     measured fact in the body and it generalises to any n-way constant store.
   - `s8 fl[0x10];' and `u8 cnt[0x10][4];' as TWO SEPARATE LOCALS, declared in
     that order, NOT as one struct.  As a single
     `struct { s8 unk_00[0x10]; u8 unk_10[0x10][4]; }' reached through its
     members the body is 736 words / 473 rows (76 +, 118 -, 218 R, 61 X): the
     struct folds phase 2's `&cnt[0]' into `&gen + 0x10' and loses the
     target's separate `addiu $s6, $sp, 0x30' base entirely.  Two locals is
     738 / 423 with 51 X.  BOTH FORMS still give the generation phase's
     `addu $s1, $s1, $t1' + `lw 0x10($s1)' -- i.e. the +0x10 displacement off
     the hoisted `&fl' base -- so that shape does NOT prove a struct, which is
     what I first concluded from it.
   - `UnkDngRoom2970 *base = D_800E2970_s;' assigned once, after the
     `d = rand() & 6' draw and before the 0x400 loop, and used for every
     D_800E2970 access INSIDE that loop and in the following
     func_lo16_8001DC34 sweep -- but NOT in the func_lo16_8001CE44 double loop
     before it and NOT in the final count loop, both of which take the bare
     symbol.  Worth 4 words and 77 rows (742 / 521 -> 738 / 444) and it is
     what brings the FRAME to the target's 0xE0: the pointer is the pseudo
     the target puts in $t0 with a caller-save slot at 0xB0($sp), and without
     it the frame is 0xD8.
   - A SEPARATE POINTER FOR THE MARKER BLOCK'S ROOM.  The two copies of the
     common block must use a DIFFERENT variable (`rc') from the place-a-room
     arm's `room'; sharing one variable makes the allocno cross a call and
     forces it callee-saved.  21 rows (444 -> 423), 0 words.
   - `u16 r' for the two rand draws, not `s32 r': 2 rows (423 -> 425).  Nearly
     free -- the `andi 0xFFFF' combine removes anyway.
   - `u16 d' and `s32 d' with explicit `(u16)d >> 1' / `(s16)d' casts are
     IDENTICAL, 738 / 423 both ways.  So the target's `sll 16'/`sra 16' before
     the func_lo16_8001AC4C call is NOT reachable by the cast; gcc proves the
     range either way.  That missing sign-extension is one of the target's ten
     phase-2 register demands and I could not create it.
   - `D_800E2970_s[idx].unk_0A = 1;' through the bare subscript with
     `room = &D_800E2970_s[idx];' moved AFTER the func_lo16_80017668 call --
     an attempt at the argument-register reuse in item 1 -- is 735 words /
     411 rows but 66 X against 51, so it is worse where it counts.  REJECTED.
     *** VISIT 2: THIS ROW IS WRONG ON THE CURRENT BODY. It is 787 / 376
     against 790 / 390 and it is KEPT. ***

   FACTS THAT ARE NOT LEVERS BUT COST HOURS TO ESTABLISH:

   - EVERY 0x8001xxxx ADDRESS IN THIS BODY IS A REAL RELOCATED SYMBOL, not a
     constant address.  D_8001F660, D_8001F664, D_8001F668 and D_8001F6A8 all
     pair `lui 0x8002' with an `addiu'/`%lo' displacement, which is what a
     reloc looks like; gas' `li' macro for a CONST_INT would emit lui/ori.
     The batch brief's blanket "every 0x8001xxxx in this unit is a plain
     CONSTANT" is about the OUT-OF-IMAGE ones and must not be applied to this
     unit's own 0x8001F5B4..0x8001F6E8 data, which 53 landed bodies already
     reach as symbols.
   - D_8001F664 IS ITS OWN SYMBOL and is read with `lw': `extern s32
     D_8001F664'.  D_8001F660 is the unit's existing `extern u8
     D_8001F660[]' reached as `*(s32 *)D_8001F660', the idiom
     func_lo16_8001A710 already uses -- a second extern under the same
     assembler name is two symbols and a second `lui'.
   - THE SECOND HALFWORD AT D_8001F66A IS `(&D_8001F668)[1]'.  splat renders
     it `%lo(D_8001F668 + 0x2)', so it is an addend on D_8001F668 and not a
     symbol; the subscript off `&D_8001F668' gives exactly that.
   - THE FRAME'S THREE DECLARED LOCALS ARE `fl' (0x20), `cnt' (0x30) and
     `dd' (0x70), in that declaration order; everything from 0x78 up is a
     reload spill slot.  0x78 and 0x80 are HImode spills at EIGHT-byte
     alignment, which is reload1.c `alter_reg' passing align = -1 when
     total_size != inherent_size, so do not try to pack them.
   - THE FIRST `fl'/`cnt' INIT LOOP GENUINELY COUNTS DOWN IN THE SOURCE.  It
     has a down-counter in the 0x80($sp) slot (the same `s16 y' the generation
     loops use) and a separate up-counter `i' for the two subscripts.
     check_dbra_loop cannot be the cause: `i' is used in both addresses, so
     the comparison biv is not dead, and a reversed loop would run the
     addresses DOWN.  Written `for (y = rows * cols - 1; y >= 0; y--)' with
     `i++' in the body it reproduces the target's entry guard, both bivs and
     the giv.
   - THE 0x40-DIVISION CONSTANT IS A HOISTED LOOP INVARIANT, `0x40 / cols'
     and `0x40 / rows' written inline at all six sites off a `0x40' that
     loop.c puts in a callee-saved register ($s6 in the target).
   - THE SEARCH LOOPS' GATES ARE NOT SYMMETRIC, which is easy to get backwards
     off the listing: the FIRST search breaks on
     `fl[idx] > 0 && base[idx].unk_0A != 0' and the SECOND (the
     all-four-directions-failed fallback) breaks on
     `base[j].unk_0C != 0 && fl[j] > 0'.
   - func_lo16_8001A768 TAKES SEVEN ARGUMENTS and func_lo16_8001AC4C FIVE;
     both are still INCLUDE_ASM in this unit so the declarations below are new
     and nothing had to be reconciled.  No alias was needed anywhere in this
     body and no already-landed prototype was touched.
   - jtcheck: this function owns NO jump table, so ovl_dng_lo16's missing
     rodata support does not apply to it.
   - VISIT 2: `parksplice' now drops four of the park's declarations as park
     rot -- func_lo16_8001A710, func_lo16_8001CE44, func_lo16_8001DC34 and
     func_lo16_8001DE2C are all DEFINED in the unit below this splice, so it
     synthesises prototypes from the definitions.  That is correct and
     expected; the declarations are kept below as a breadcrumb.

   *** THE TYPEDEF CHANGE VISIT 1 ASKED FOR IS ALREADY IN COMMITTED csrc/ --
   NO SHARED CHANGE IS OUTSTANDING. ***  Visit 1 required UnkDngRoom2970's
   `u8 pad_08[0x2]' to become `s16 unk_08' (the room record's 0x8 halfword
   takes `rand() & 0x60') and re-verified all 53 landed bodies in
   ovl_dng_lo16 with it.  `csrc/ovl_dng_lo16.c:98-109' now reads `s16 unk_08'
   already, so the live body compiles against committed `csrc/' with no
   header or typedef edit at all -- which is why `parksplice' reproduces
   774/251 straight from it.  This body needs NOTHING outside itself: no new
   typedef, no prototype change, no alias, and the seven declarations below
   are what `parksplice' places (it correctly drops four of them as park rot,
   since func_lo16_8001A710, _8001CE44, _8001DC34 and _8001DE2C are DEFINED
   in the unit below the splice and it synthesises prototypes from those).

   DEVICES IN THE LIVE BODY -- THREE, ALL INSTRUCTION-FREE, ALL DECLARED:
     1. ONE bare `__asm__("")' in the `else' of `if (*pc > 0)' -- the
        cross-jump blocker, detailed below.  This is the only asm.
     2. TWO cancelled `nr++; nr--;' pairs after `nr++'.
     3. ONE bare `do { q->unk_00 = 2; } while (0);' and ONE `if (y)'
        duplicated arm on `*cc = *cc - 1;' -- plain C, both gated (the
        do-while has no condition at all; `y' is definitely assigned).
   Nothing else in the body is a device.

   THE ASM DEVICE: ONE bare `__asm__("")', INSTRUCTION-FREE, in the
   `else' of `if (*pc > 0)'.  It is a cross-jump blocker (jump.c:2676-2681)
   and under the 2026-11-30 ruling it is ordinary C for landing purposes.
   It is also a full sched1 barrier (sched.c:1987, ASM_INPUT takes the
   `code != ASM_OPERANDS' disjunct); its word count is COMPENSATION for a
   reload-spill-register rotation the candidate does not have, not shape, and
   that is said here deliberately.

   DECLARATIONS
   extern s32 D_8001F664;
   void func_lo16_8001A710(void);
   void func_lo16_8001CE44(s16 *, s16);
   s16 func_lo16_8001A768(s16 *, s16, s16, s8 *, u8 *, s32, s16);
   s16 func_lo16_8001AC4C(s16, s16, s16, s32, s8 *);
   void func_lo16_8001DC34(s16 *);
   void func_lo16_8001DE2C(void);
   END DECLARATIONS
*/
s32 func_lo16_80019AF8(void)
{
    s8 fl[0x10];
    u8 cnt[0x10][4];
    s16 dd;
    /* `s16 x; s16 y;' MUST SIT HERE, ABOVE THE POINTERS.  This is the whole
       frame-size lever: it is what makes the frame 0xE0 and the stack slot
       layout identical to the target's.  See the FRAME section in the header.
       Moved below the pointers it is 774 words / 283 rows and a 0xD8 frame. */
    s16 x;
    s16 y;
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *room;
    UnkDngRoom2970 *base;
    UnkDngRoom2970 *rc;
    UnkDngRoom2970 *q;
    s8 *pc;
    u8 *qq;
    u8 *cc;
    u8 *cn;
    s32 cx; /* COMPENSATION, see THE FORK in the header -- `s16 cx' on this
               exact body is 778 words / 176 rows, ELEVEN rows better and four
               words long. Revert this one token to get the honest shape. */
    s16 cy;
    s16 d; /* NOT s32 -- 1 row.  See WIDTHS: visit 1 priced `u16' and `s32'
              and never tried `s16'. */
    s32 lim;
    s32 nr;
    s32 i;
    s32 j;
    s32 idx;
    s32 nxt;
    s16 rx;
    s16 ry;
    s32 rw;
    s32 rh;
    u16 r;

    nr = 0;
    lim = 0x400;
    g = (UnkDngLo16Grid *)D_8008333C;
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        *(s32 *)D_8001F660 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        *(s32 *)D_8001F660 = 3;
    }
    else
    {
        *(s32 *)D_8001F660 = 4;
    }
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        D_8001F664 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        D_8001F664 = 3;
    }
    else
    {
        D_8001F664 = 4;
    }
    for (i = 0x20; i > 0; i--)
    {
        qq = &D_8001F6A8[i * 2];
        qq[1] = 0;
        qq[0] = 0;
    }
    D_8001F668 = 0;
    if ((s16)func_800A6DA4(0, 0x200) < 2)
    {
        nr = 1;
    }
    else
    {
        i = 0;
        for (y = D_8001F664 * *(s32 *)D_8001F660 - 1; y >= 0; y--)
        {
            fl[i] = (func_800A6D30() & 3) != 0;
            *(s32 *)cnt[i] = 0;
            i++;
        }
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                pc = &fl[idx];
                if (*pc > 0)
                {
                    rx = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1)) +
                         x * (0x40 / *(s32 *)D_8001F660);
                    ry = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + y * (0x40 / D_8001F664);
                    rw = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1));
                    rh = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + 5;
                    if ((s16)rh < 5)
                    {
                        rh = 5;
                    }
                    if (func_lo16_80017584(rx - 2, ry - 2, rw + 9, rh + 4) == 0)
                    {
                        D_800E2970_s[idx].unk_0A = 1;
                        func_lo16_80017668(rx - 2, ry - 2, rw + 9, rh + 4, (u16)(idx + 1));
                        room = &D_800E2970_s[idx];
                        /* Cancelled pair, 6 rows and 0 words.  GATED: `room'
                           is assigned by the statement immediately above, so
                           this is not the uninitialised-read class.  Unlike
                           the `nr' pairs this one SATURATES AT ONE -- two and
                           three pairs both measure 774/197 as well, so the
                           count is not a lever here.  The struct is 0x14
                           bytes and combine folds the `addiu 0x14' against
                           the `addiu -0x14'. */
                        room++;
                        room--;
                        room->unk_00 = rx + 1;
                        room->unk_02 = ry + 1;
                        room->unk_04 = rw + 3;
                        room->unk_06 = rh - 2;
                        nr++;
                        nr++;
                        nr--;
                        nr++;
                        nr--;
                        room->unk_08 = func_800A6D30() & 0x60;
                        *pc = 2;
                        *(s32 *)cnt[idx] += 0x1010101;
                    }
                    else
                    {
                        *pc = 0;
                        cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                        cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                        rc = &D_800E2970_s[idx];
                        rc->unk_00 = cx;
                        rc->unk_02 = cy;
                        D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                    }
                }
                else
                {
                    cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                    cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                    rc = &D_800E2970_s[idx];
                    rc->unk_00 = cx;
                    rc->unk_02 = cy;
                    D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                    __asm__("");
                }
            }
        }
    }
    func_lo16_80017560();
    D_80081468h[3] = nr;
    if ((s16)nr < 2)
    {
        D_80081468h[3] = 1;
        q = D_800E2970_s;
        /* This bare `do { } while (0)' is worth 7 rows and 0 words.  It has
           NO condition variable, so there is nothing to gate -- it is a pure
           identity wrapper.  Depth 2 is inert (244) and wrapping `q->unk_02'
           as well is one row worse (245), so one statement at depth 1 is the
           whole lever. */
        do
        {
            q->unk_00 = 2;
        } while (0);
        q->unk_02 = 2;
        q->unk_0A = 1;
        q->unk_04 = (1 << g->unk_14) - 4;
        q->unk_06 = (1 << g->unk_16) - 4;
        q->unk_08 = func_800A6D30() & 0x60;
        func_lo16_8001CE44((s16 *)q, 0);
    }
    else
    {
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                q = &D_800E2970_s[idx];
                if (q->unk_0A != 0)
                {
                    func_lo16_8001CE44((s16 *)q, idx);
                }
            }
        }
        func_lo16_80019A84(0x4000);
        idx = (func_800A6D30() & 0xFFFF) % (D_8001F664 * *(s32 *)D_8001F660);
        d = func_800A6D30() & 6;
        base = D_800E2970_s;
        do
        {
            for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
            {
                if (fl[idx] > 0 && base[idx].unk_0A != 0)
                {
                    break;
                }
                idx = (idx + 1) % (D_8001F664 * *(s32 *)D_8001F660);
            }
            if (i >= D_8001F664 * *(s32 *)D_8001F660)
            {
                break;
            }
            y = idx / *(s32 *)D_8001F660;
            x = idx % *(s32 *)D_8001F660;
            nxt = idx;
            room = &base[idx];
            i = 4;
            do
            {
                /* Cancelled pair, 10 rows and 0 words.  GATED: `lim' is
                   assigned `lim = 0x400;' unconditionally at the top of the
                   function.  SATURATES AT ONE (two and three pairs are both
                   774/187).  DO NOT also add devsweep's `if (pc)' arm around
                   the search loop's `idx = (idx + 1) % ...': alone that is
                   774/196, but stacked on this pair it is 774/208 -- 21 rows
                   WORSE than this pair by itself. */
                lim++;
                lim--;
                cc = &cnt[idx][(u16)d >> 1];
                if (*cc != 0)
                {
                    dd = d;
                    func_lo16_8001A710();
                    nxt = func_lo16_8001A768(&dd, x, y, fl, cnt[0], 1, idx);
                    if (nxt >= 0)
                    {
                        if (func_lo16_8001AC4C((s16)d, dd, idx, nxt, fl) != 0)
                        {
                            return 1;
                        }
                        cn = &cnt[nxt][((dd + 4) & 7) >> 1];
                        /* Duplicated-arm device, 11 rows and 0 words.  GATED:
                           `y' is assigned by `y = idx / *(s32 *)D_8001F660;'
                           immediately above this `do' loop, on every path
                           that reaches here, so this is NOT the
                           uninitialised-condition class.  Measured:
                           `if (x)' at this site 774/235, `if (y)' on
                           `*cn = *cn - 1;' instead 774/235, and the device at
                           BOTH sites 775/237 -- which loses word-exactness,
                           so one device on `*cc' is the whole lever. */
                        if (y)
                        {
                            *cc = *cc - 1;
                        }
                        else
                        {
                            *cc = *cc - 1;
                        }
                        *cn = *cn - 1;
                        room->unk_0C = 1;
                        base[nxt].unk_0C = 1;
                        D_8001F6A8[D_8001F668 * 2] = idx;
                        D_8001F6A8[D_8001F668 * 2 + 1] = nxt;
                        D_8001F668 = D_8001F668 + 1;
                        break;
                    }
                }
                i--;
                d = (d + 2) & 6;
            } while (i > 0);
            /* ARM ORDER IS A 29-ROW LEVER AND IT IS NOT A DEVICE.  Written the
               other way round -- `if (i > 0)' with the `d = (dd + 2) & 7;'
               arm first -- this body is 774/233.  The all-directions-failed
               search has to be the THEN arm and the success path the ELSE
               arm.  `i <= 0' and `!(i > 0)' emit byte-identical assembly
               (only the `.file' directive differs), so the house spelling is
               free. */
            if (i <= 0)
            {
                j = (idx + 1) % (D_8001F664 * *(s32 *)D_8001F660);
                for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
                {
                    if (base[j].unk_0C != 0 && fl[j] > 0)
                    {
                        break;
                    }
                    j = (j + 1) % (D_8001F664 * *(s32 *)D_8001F660);
                }
                nxt = j;
            }
            else
            {
                d = (dd + 2) & 7;
                fl[idx] = fl[idx] - 1;
                if (fl[idx] <= 0)
                {
                    fl[idx] = -1;
                }
            }
            idx = nxt;
            lim--;
        } while (lim >= 0);
        for (i = D_8001F664 * *(s32 *)D_8001F660 - 1; i >= 0; i--)
        {
            q = &base[i];
            if (q->unk_0C == 0 && q->unk_0A != 0)
            {
                func_lo16_8001DC34((s16 *)q);
            }
        }
        (&D_8001F668)[1] = 0;
        for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
        {
            q = &D_800E2970_s[i];
            if (q->unk_0C == 0 && q->unk_0A != 0)
            {
                (&D_8001F668)[1] = (&D_8001F668)[1] + 1;
            }
        }
    }
    func_lo16_800176EC();
    func_lo16_80017530();
    func_lo16_8001DE2C();
    return 0;
}
