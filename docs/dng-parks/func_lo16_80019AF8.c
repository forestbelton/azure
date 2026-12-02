/* func_lo16_80019AF8 -- ovl_dng_lo16, 774 target words.  THE LARGEST SINGLE
   BODY LEFT IN THIS UNIT.
   PARKED by agent h191, batch 35, 2026-11-25.
   VISIT 2, 2026-12-01: the 36-word gap is CLOSED AND OVERSHOT.  Read the new
   header; most of visit 1's residue table below is now stale and is marked.

   BEST: **774 candidate words -- WORD-EXACT -- 233 ALIGNED differences**
   (was 738 words / 423 rows, 36 words SHORT).  The live body below is that
   one.  THE FRAME AND THE WHOLE STACK SLOT LAYOUT NOW MATCH THE TARGET
   OFFSET FOR OFFSET (0xE0, and the same 26 `($sp)' displacements), and
   `relcand' is clean (4 data symbols, 31 calls, 0 mismatch), so what is left
   is register names and instruction order, nothing structural.

   The word-exactness rests on ONE TOKEN of compensation (`s32 cx'), flagged
   at the declaration and explained under WIDTHS below.  **Revert that one
   token to `s16 cx' and this body is 778 words / 230 rows** -- three rows
   BETTER and four words long, re-measured on the final body.  The
   word-exact one is live because `refsweep's and `widthsweep's ranking key
   `(abs(words - target), rows)' is only correct on a word-exact body, which
   is what the next visit needs; the honest-shape one is three rows closer and
   its four words are accounted for region by region below.  The next visit
   should probably work from the 778/230 body, close those four words for
   real, and then this choice goes away.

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

   SO: 36 words SHORT and 423 rows IN, WORD-EXACT AND 233 ROWS OUT -- the
   whole word gap and 190 rows in one visit.

   Every number above was re-measured serially with the previous body
   interleaved as a canary, and the live body re-verified by `parksplice' from
   committed `csrc/' (774 words, 233 rows, `parkcheck' 0 bad, `relcand' ok,
   `clang-format' no replacements).  On the shape-honest (`s16 cx') body the
   declaration move is the same size (778/278 -> 778/248) and the two gated
   devices bring it to 778/230.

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

   WHY IT DOES NOT GET ONE, FROM THE `.lreg'/`.greg' DUMPS OF THE 787-WORD
   BODY (so this is arithmetic, not a guess).  `nr' is pseudo 95:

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
   measurement is not a weak negative -- it is a *zero*, which is what the
   threshold arithmetic predicts (7 + 8 = 15 references gives a key of
   3*15*10000/510 = 882, still under pseudo 524's ~1111; 7 + 16 = 23 gives
   4*23*10000/510 = 1803, which clears it).  **This is the reason to price a
   device at more than one copy before recording a negative for it**, and
   `refsweep' only ever inserts one pair, so its negative on `nr' was true and
   useless.  Position within the arm is inert; the COUNT is the whole lever.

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
   WHAT THE 251 ROWS ARE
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

   The body is word-exact, the frame and all 26 stack displacements match, and
   `relcand' is clean, so everything left is register assignment and
   instruction order.  All five sweeps have now been run on the word-exact
   body and the only things they offer are the three uninitialised-read finds
   above.  By the brief's own rule, that is when cross-loop-boundary statement
   PLACEMENT is the space to search by hand -- no sweep varies which loop a
   statement sits in.  Four named, priced targets, in order of what they
   explain:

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

   This body is a good permuter candidate now: word-exact, structurally
   complete, and 233 rows of pure allocation cascade.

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
    s32 cx; /* COMPENSATION, see header -- `s16 cx' is 778 words / 230 rows */
    s16 cy;
    s32 d;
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
            if (i > 0)
            {
                d = (dd + 2) & 7;
                fl[idx] = fl[idx] - 1;
                if (fl[idx] <= 0)
                {
                    fl[idx] = -1;
                }
            }
            else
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
