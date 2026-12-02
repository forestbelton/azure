/* PARK: func_s62_80024DAC -- ovl_dng_s62 -- batch 62.
   Visits: agent-h208 (batch 35, first draft, 1135/550), agent-h253
   (2026-11-26, declarations repair), agent-s62-4dac (2026-12-01, 1135/550 ->
   1130/280), agent-s62-4dac-2 (2026-12-01, 1130/280 -> 1130/60),
   agent-s62-4dac-3 (2026-12-01, 1130/60 -> **1130/38**, cluster 1
   closed, F1 closed, and the global allocation and the whole of case 0's
   instruction stream now the target's), agent-s62-4dac-4 (2026-12-01,
   1130/38 -> **1130/36**, C54; the four items the previous visit left NOT
   RUN are now all run to completion, and the `global.c' `find_reg' question
   is ANSWERED FROM THE DUMP -- with the discovery that the eight-row
   cluster this header calls "case 1's" is CASE 2's), agent-s62-4dac-5
   (2026-12-02, 1130/36 -> **1130/4**, C55..C61; the two `combine_regs'
   ties, the eight-row CASE 2 clamp, cluster 1's remainder and the two
   `MEM_IN_STRUCT_P' rows all CLOSED, and the "two-word debt" this header
   says not to re-walk is PAID BY ONE ADDED CONFLICT).

   STATE 2026-12-02 (FIFTH visit): **WORD-EXACT AT 1130 / 1130 WITH 4
   ALIGNED ROWS**, down from 36.  Reproduced from a PRISTINE splice of
   committed csrc: `parksplice.py func_s62_80024DAC <copy>' prints
   "1130 words, 4 aligned differences"; `ovlverify' reads
   "target 1130 words, candidate 1130 words, 5 differing (masked)", which is
   the usual TRANSPOSITION inflation (the four aligned rows span words
   487..491) and not a word gap; `parkcheck.py' 0 bad;
   clang-format no replacements on the body.
   ROW KINDS at 4: **0 `R', 0 `X', 2 `+', 2 `-'.**  **EVERY REGISTER ROW IN
   THIS FUNCTION IS NOW CLOSED.**  All four remaining rows are PURE POSITION
   and they are TWO TRANSPOSED PAIRS inside one 20-insn window:
       +  487   addu v1,v1,a1
       -  489   lw $a0, %lo(D_800E3D7C)($v0)
       -  490   addu $v1, $v1, $a1
       +  491   lw a0,0(v0)
   i.e. in case 3/4 the third `+=''s `addu'/`sw 0x8($s5)' pair should sit
   BELOW the `lui'/`lw %lo(D_800E3D7C)' pair and ours sits above it.
   The 36-row body's other four clusters -- case 0's 16 rows, CASE 2's
   eight-row 0x38 clamp, the two words at 259/260 and the two
   `combine_regs' ties at 954/955 and 1053/1054 -- are all gone.

   ### THE LADDER, 36 -> 4.  Every figure is `aligndiff' on the `onefunc'
   ### standalone (which reproduces the unit here); the endpoints are
   ### re-checked by `parksplice' from committed csrc.

   | change                                    | words | rows |
   | the park as it arrived (C54 body)         | 1130  |  36  |
   | C55 ALONE                                 | 1130  |  34  |
   | C56 ALONE                                 | 1130  |  34  |
   | C57 ALONE                                 | 1130  |  32  |
   | C58 ALONE                                 | 1130  |  79  |
   | C59 ALONE                                 | 1128  | 406  |
   | C60 ALONE                                 | 1130  |  88  |
   | C61 ALONE                                 | 1130  |  34  |
   | C55 + C56                                 | 1130  |  32  |
   | C55 + C56 + C57                           | 1130  |  28  |
   | + C58                                     | 1130  |  21  |
   | + C59                                     | 1130  |   8  |
   | + C60                                     | 1130  |   6  |
   | + C61  (the body in this file)            | 1130  | **4**|

   THE PAIRINGS THAT IDENTIFY THE MECHANISM, and they are the point of the
   visit -- **C56 ALONE IS WHAT PAYS C59's TWO-WORD DEBT**:

   | C55 + C59                                 | 1128  | 406  |
   | C57 + C59                                 | 1128  | 402  |
   | C56 + C59                                 | 1130  |  21  |
   | C55 + C56 + C59                           | 1130  |  19  |
   | C56 + C57 + C59                           | 1130  |  17  |
   | C55 + C56 + C57 + C59                     | 1130  |  15  |
   | C55 + C56 + C57 + C58                     | 1130  |  21  |
   | C56 + C58 + C59                           | 1130  |  67  |
   | C60 + C61 (on the 36-row body)            | 1130  |  86  |

   AND THE LEAVE-ONE-OUT TABLE ON THE FINAL BODY, which is the one a next
   visit should read first: **every one of the seven is load-bearing, and
   four of them are worth far MORE at the end than they were alone.**

   | the body (all of C55..C61)                | 1130  |   4  |
   | minus C55 (tail `sll' -> `b')             | 1130  |  59  |
   | minus C56 (else `sll' -> `b')             | 1128  | 395  |
   | minus C57 site A (case 0)                 | 1130  |   6  |
   | minus C57 site B (case 1's tail)          | 1130  |   6  |
   | minus C58 (`b5' -> `b')                   | 1130  |  76  |
   | minus C59 (`b6' -> `b4')                  | 1130  |  19  |
   | minus C60 (0x2A store plain)              | 1130  |   6  |
   | minus C61 (0x16 store below)              | 1130  |   6  |

   So C55 is worth 2 rows alone and **55 at the end**; C58 is a 43-row
   regression alone and **72 at the end**; C56 is 2 alone and is the only
   one that carries a WORD.  **Do not re-derive a change's value from its
   alone figure on this function.**

   ### C55 + C56 -- THE TARGET'S `b' QUANTITY ($s2) ALSO HOLDS THE TWO
   ### `* k + 0x400' SHIFT INTERMEDIATES.  THE "combine_regs TIES" WERE NOT
   ### TIES; THEY WERE A NAME.

   Read the WHOLE use list of $s2 off the listing in one go -- that is the
   method, and it is the transferable part of this visit:
       sra $s2,$v0,16 / andi $v0,$s2,0x800 / addu $s2,$v1,$zero /
       subu $v0,$s2,$v1 / sh $s2,0x38($s4)      (cases 1, 2 and 6 = `b')
       **sll $s2,$v0,2 at 80025C94**            (the shared TAIL)
       **sll $s2,$v0,1 at 80025E20**            (the outer ELSE branch)
   So the shift's destination is a callee-saved register because the SOURCE
   ASSIGNS THE PRODUCT TO `b', five hundred words away from `b''s other
   uses.  The previous header spent twelve measured cells looking for "a
   fresh multi-block local plus a real second-block reference"; the answer
   was an existing name.
       C55 (shared TAIL):
           b = *(s16 *)((u8 *)v + 0x16) * 4;
           s->unk_16 = b + 0x400;
       C56 (outer ELSE branch):
           b = (*(s16 *)((u8 *)m + 0xA) - *(s16 *)((u8 *)v + 0xA)) * 10;
           s->unk_16 = b + 0x400;
   Two rows each, additive, both word-exact alone.
   **AND BOTH NAMES ARE UNIQUE.**  At the shared-TAIL site, putting the
   product in any OTHER `s32' local instead of `b' reads 59..76 (`b2' 59,
   `t3' 59, `i' 59, a fresh local 59, `b3'/`b4' 66, `b6' 68, `t' 68, `b5'
   76, `e' 1129 words).  So `b' is the only name at either site, and the
   reason is the same at both: the target's `$s2' is `b''s register.
   **AND THE CUT HAS TO BE EXACTLY AT THE PRODUCT**, which is the check that
   it is `b''s register the shift wants and not something looser.  On the
   4-row body, moving the cut one operation either way costs rows at both
   sites: `b' holding the pre-multiply value (`s->unk_16 = b * 4 + 0x400')
   is 7 and 9; `b' holding the whole sum (`s->unk_16 = b') is 8 and 7.
   Only `b = <product>; s->unk_16 = b + 0x400;' reads 4.
   AND THE LEVER IS SITE-LOCAL: the THIRD `0x400'-shaped site,
   `s->unk_1A = func_800A07D0(0, 0, ...) - 0x400;' in the same shared tail,
   already matches (no row at `sh $v0,0x1A($s6)'), and splitting it the same
   way costs TWO WORDS -- `b' 1132/9, `e' 1132/9.  Only the two `* k + 0x400'
   sites take the name; do not generalise it to the subtraction.

   LEGALITY, reference by reference: `b' is never READ in the shared tail
   (which runs `s->unk_1A', `e', `t3', the `s->unk_0C' arms and four calls)
   nor anywhere in the outer else branch (which uses `o', `r', `m', `s'),
   and the two regions are mutually exclusive with each other.  Both are
   therefore dead stores to a name whose live range ends there.

   ### AND C56 IS WHAT PAYS C59's TWO-WORD DEBT.  "DO NOT RE-WALK IT" WAS
   ### CORRECT FOR THE BODY IT WAS MEASURED ON AND WRONG ONE CHANGE LATER.

   The fourth visit measured `b4@case 2 -> a FRESH local' at 1128 / 406 and
   wrote "separating case 2's clamp from case 0's second trig is a 224-row
   regression even after the word debt is paid.  DO NOT RE-WALK IT."
   **It reproduces exactly on the arrival body -- C59 alone is 1128/406 --
   and C56 turns it into 1130/21.**
   The park's own diagnosis named the cause and then did not act on it:
   splitting `b4' removes the seventh callee-saved allocno, `b''s hard
   conflicts vanish and `b' (allocno 90) COLLAPSES ONTO allocno 84's $s0.
   C56 puts a `b' reference INSIDE THE OUTER ELSE BRANCH, where 84 (`o',
   case 5's loop plus the else branch) is live, so 84 and 90 now conflict
   and the collapse is impossible.  Read off `.greg' on two bodies that
   differ ONLY by C56:
       C55 only: ;; 84 conflicts: 80 81 82 84 85 87 88     126 1037 2..7 29
       C56 only: ;; 84 conflicts: 80 81 82 84 85 87 88 **90** 126 1037 2..7 29
   `b@ELSE -> a fresh local' on the 4-row body measures 1128 / 395, which is
   the clean check that this ONE reference is carrying the word.
   **AND THE NAME IS UNIQUE.**  Put the else branch's product in each other
   `s32' local instead of `b', on the 4-row body: `b2', `b6', `e', `t', `i'
   and a fresh local are all **1128 / 395**, `t3' 1128/399, `b5' 1128/407,
   and `b3'/`b4' are word-exact but **1130 / 67**.  Only `b' -- allocno 90,
   the one that would otherwise take allocno 84's $s0 -- reads 4.  So C56 is
   not "a reference in the else branch"; it is specifically `b''s live range
   reaching into `o''s.
   **THE REUSABLE RESULT: the way to pay a word debt was not to find a
   cancelled pair that buys a `sw'/`lw' back.  It was to add ONE CONFLICT to
   the allocno that was about to collapse.**  The fourth visit ran a
   COMPLETE refsweep over the split body, found the two words, and landed at
   260 rows; one conflict lands at 21.
   **AND A CANCELLED PAIR CANNOT DO THIS JOB, WHICH IS THE SHARPER LESSON.**
   Measured on the 4-row body: revert C56 and put `b++; b--;' in the else
   branch instead -- **1128 / 395**, identical to reverting C56 outright.
   So is a dead `b = 0;' there: 1128 / 395.  A cancelled pair buys
   `b' a REFERENCE (and a second SET, which is what the brief's lever is
   about); it does NOT buy a LIVE RANGE spanning the other allocno, and a
   `.greg' conflict is a live-range fact.  **Only a value that is actually
   LIVE across the conflicting allocno's range creates the conflict** --
   here `b' holding the product from its set to its use in
   `s->unk_16 = b + 0x400'.  That is why eight visits of refsweep could
   never have found C56, and why this park's two biggest remaining clusters
   sat behind it for a day.

   ### C57 -- `pointer + int' IS FOLDED SO THE POINTER IS ALWAYS PLUS
   ### OPERAND 0, AND `combine_regs' TIES OPERAND 0.  32 -> 28.

   Both `*(u8 **)(D_800E3D18 + idx)' sites -- case 0 (words 64/65) and case
   1's tail (words 259/260) -- emitted
       addu $v1, $v1, $v0 / lw $a0, 0x0($v1)
   against the target's
       addu $v0, $v0, $v1 / lw $a0, 0x0($v0)
   -- the same two insns with the destination tied to the OTHER input.
   `block_alloc' (local-alloc.c:1349-1407) walks the insn's inputs from
   operand 1 upward and takes the FIRST that `combine_regs' accepts, so the
   tie goes to PLUS OPERAND 0, which is the D_800E3D18 load.
   **Swapping the source is INERT, and that is the trap**: `int + ptr' is
   folded back to `ptr + int' (pointer_int_sum), and so is
   `&D_800E3D18[idx]' -- all three spell the same tree.  Cast the pointer to
   an integer and the source order survives into the RTL:
       *(u8 **)((((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7)
                 & 0x1C) + (s32)D_800E3D18)
   MEASURED on the 32-row body: `idx + (s32)base' 30 at one site, 28 at
   both; `(s32)idx + (s32)base' and `(u32)idx + (u32)base' identical; and
   **`(s32)base + idx' is INERT at 32**, which is the control that proves it
   is the ORDER and not the cast.
   AND THE OPERAND ORDER INSIDE THE INDEX ITSELF IS ALREADY RIGHT: on the
   4-row body, `*(s16 *)(D_800E3D7C + 0x2A) + D_80083228 + 0x100' is 14 and
   `0x100 + D_80083228 + *(s16 *)(D_800E3D7C + 0x2A)' is 20, against 4 for
   the form in the body.  Do not tidy that expression.

   ### C58 -- CASE 0's `*(u16 *)(p + 0x2C) - 0x50' TEMP IS ITS OWN
   ### SINGLE-SET BLOCK-LOCAL, NOT `b'.  28 -> 21.

   C51 folded it into `b'.  The target has `lhu $v1,0x2C($s4)' then
   `addiu $v1,$v1,-0x50' -- an IN-PLACE tie, so that value must be a
   block-local quantity (`reg_qty >= 0'), which needs `reg_n_sets == 1'
   (local-alloc.c:470-474).  A fresh `s32 b5;' over its two references is
   worth SEVEN rows (28 -> 21).  Every EXISTING same-type name is inert at 28 (`b2', `e',
   `i') or worse (`b3' 99, `t3' 38, `t' 1131/70), because all of them are
   multi-block.
   RE-CHECKED ON THE 4-ROW BODY: any name OTHER than a fresh single-set one
   is 21..33 (`b2' 21, `b4' 21, `i' 21, `t3' 28, `b3' 29, `b6' 29, `e' 33);
   a SECOND fresh name in place of `b5' is exactly 4.  **So what the site
   needs is "a single-set local of its own", not the particular spelling
   `b5'** -- unlike C55/C56, where the name itself is the lever.
   AND IT IS SITE-LOCAL TOO: the OTHER `*(u16 *)(p + 0x2C) - 0x50' site, in
   case 1's tail (held by `t'), does NOT want the same treatment -- a fresh
   local there is 10, `b5' is 23, and only `b6' is inert at 4.  Case 1's
   tail is already the target's; leave `t' alone.
   **THIS IS THE GRANULARITY NO SWEEP HAS, AND IT IS HALF OF ONE SITE
   GROUP:** `b@case 0' holds the first trig pair's second value AND this
   one, and partsweep and the site-group merge/split sweep only ever move a
   WHOLE (name, region) group.  **MEASURED, so the gap is a number and not
   a claim:** the whole-group cell `b@case 0 -> a fresh local' (all six
   references) on the 28-row body is **26** -- two rows, not seven -- so the
   site-group sweep sees a shadow of C58 and ranks it below several other
   cells.  Splitting the group at its set boundary is what gets the 7.  A per-SET split sweep does find it, which is
   why one is now written (see below).

   ### C59 -- CASE 2's CLAMP IS ITS OWN NAME.  21 -> 8, AND IT TAKES BOTH
   ### REMAINING REGISTER CLUSTERS WITH IT.

   C54 merged case 2's clamp into `b4' to buy the seventh callee-saved
   register; with C56 supplying the conflict instead, the merge is no longer
   needed and it costs 13 rows.  Case 2's five `b4' lines (8 references)
   become `b6'; case 0's two stay `b4', which then has ONE set and becomes a
   block-local quantity -- so `sra $s0,$s0,4' ties IN PLACE at word 98 and
   the whole eight-row $s0-against-$v1 clamp cluster at words 297..337 goes
   with it.  Splitting the other way (`b4@case 0 -> b6', leaving case 2 with
   the name) measures the IDENTICAL 1130/8; the cluster does not care which
   side keeps the name.  Every existing same-type name is worse: `b2' 16,
   `e' 16, `i' 16, `t3' 14, `b5' 23.
   RE-CHECKED ON THE 4-ROW BODY: a SECOND fresh name in place of `b6' is
   exactly 4; every existing name is 10..29 (`t3' 10, `b2'/`e'/`i' 12,
   `b3' 19, `b5' 29).  **So, like C58, the site wants "a name of its own"
   and not that spelling** -- which is why both are cells a per-SET split
   sweep finds and a whole-group merge/split sweep cannot.
   AND C49's `A FRESH NAME PER SET' RULE STILL BINDS, re-checked on the
   4-row body: merging case 0's two trig temps back into ONE name (either
   direction, so one pseudo with TWO sets) is **29 rows**, because
   `local-alloc.c:472' then disqualifies it from block-local allocation and
   both in-place `sra' ties are lost at once.  Case 0 needs THREE distinct
   single-set names -- `b3', `b4', `b5' -- and case 2 a fourth, `b6'.

   AND THE OTHER TWO CLAMP ARMS STAY AS THEY ARE: case 1's seven `t' lines
   and case 6's seven `t' lines moved to a FRESH local, or to `b6', are
   EXACTLY INERT at 4 in all four cells (to `b5' they are 31 and 1131/47).
   Both arms are already the target's -- case 1's clamp is pseudo 95 in the
   target's `$v1' and contributes no row -- so the naming axis there is
   genuinely empty, which the fourth visit also measured and was right
   about.
   LEGALITY: `b4''s other value is case 0's second trig, last read in the
   `p + 0x2A' store; case 0 falls through into CASE 1 and not into case 2,
   which is reachable only through the jump table; case 2's first touch of
   `b6' is a WRITE; `b6' is declared `s32' like `b4' and is used nowhere
   else, so the live ranges are disjoint by construction.

   ### C60 -- CASE 0's `p + 0x2A' STORE AS AN INDEXED CAST.  8 -> 6.
   ### THE FOURTH VISIT MEASURED THIS EXACT CELL AT 1130 / 96.

       *(s16 *)(p + 0x2A) = ...   ->   *((s16 *)p + 0x15) = ...
   Same lvalue, `MEM_IN_STRUCT_P' SET instead of clear (expr.c:5332-5350
   sets the flag WHERE THE CAST SITS), so `true_dependence' (sched.c:835-862)
   discards the conflict against the non-struct fixed-address
   `lw %lo(D_800E3D7C)' and that load hoists above the store -- the
   IDENTICAL mechanism as C53, one halfword along, at the site C53's own
   table recorded as a 58-row regression.  Alone on the 36-row body it is
   still 1130/88, so it only pays once C55..C59 have moved the allocation.
   On the 4-row body the 0x2A LOAD, the 0x2C store, the 0x2C load and
   `*((u16 *)D_800E3D7C + 0x44)' are all exactly inert.

   ### C61 -- CASE 3/4's `*(s16 *)((u8 *)v + 0x16) = 0x16;' GOES **ABOVE**
   ### THE THREE `+=', AND THE FOURTH VISIT'S "ILLEGAL REORDERING" VERDICT
   ### IS REFUTED BY THE TARGET'S OWN LISTING.  6 -> 4.

   The fourth visit's possweep found four sub-base cells and rejected all
   four, because `unk_14' occupies 0x14..0x17 and `*(s16 *)((u8 *)v + 0x16)'
   writes its upper halfword, so putting the store above the `+=' makes the
   `+=' read a clobbered value -- "a different program".  **The overlap is
   real and THE TARGET DOES THE OVERLAPPING WRITE FIRST:**
       80025524  addiu $v0, $zero, 0x16
       80025528  sh    $v0, 0x16($s5)     <- the store
       8002552C  lw    $v0, 0x4($s5)
       80025530  lw    $a1, 0x14($s5)     <- the read it clobbers
       80025554  addu  $v1, $v1, $a1
       80025558  sw    $v1, 0x8($s5)
   and the function carries BOTH `sw ..,0x14($s5)' (twice, plus five
   `sw $zero,0x14($s5)') and `sh ..,0x16($s5)' (twice), so the two widths
   genuinely overlap in the ORIGINAL code too.
   **AND SCHED1 CANNOT HAVE DONE IT.**  `anti_dependence' (sched.c:865-889)
   drops a conflict only when one MEM is `MEM_IN_STRUCT_P' with a VARYING
   address and the other is a non-struct scalar with a NON-varying address;
   here both addresses are `$s5'-based and varying, so neither clause can
   fire, and `memrefs_conflict_p' sees 20..23 against 22..23.  The
   dependence is honoured in both directions, which the measurement
   confirms: with the store below, `lw 0x14' is emitted before `sh 0x16';
   with it above, after.  **So the source had the store above, and it is our
   previous order that disagreed with the target.**
   Positions 2, 3 and 4 -- anywhere above the `+= v->unk_14' -- all measure
   1130/4, and positions 0 and 1 (ABOVE either of the two
   `v->unk_NN = f(...) << 8' call assignments) are 8, so the window is
   narrow in one direction only.  Position 2, immediately after both call
   assignments, is the one that matches the target's instruction order and
   is the one in the body.  Swapping the two call assignments is 10 at that
   position and 1129 words at the others; leave them alone.
   **AND THE OVERLAP IS NOT NEW TO THIS BODY, WHICH IS WHY THE "DIFFERENT
   PROGRAM" READING WAS THE WRONG FRAME.**  `include/structs.h' declares
   `UnkVec' as six `s32', and the target reads/writes 0x0 AND 0x2, 0x4 AND
   0x6, 0x8 AND 0xA, 0x14 AND 0x16 on `$s5' -- so the real struct is
   interleaved and the six-`s32' form is an approximation this whole
   function is already built on (every arm mixes `v->unk_08' with
   `*(s16 *)((u8 *)v + 0xA)').  Under the real layout the two statements
   touch different fields and the order is free; under ours they overlap and
   the listing picks the order.  Either way the listing is the ground truth
   and it says store-then-read.
   (So this is the fifth stale "illegal" this park has seen flip, and the
   lesson is narrower than "re-price stale rows": **a legality verdict that
   rests on OUR struct layout is a claim about the TARGET, and the listing
   can settle it.**  Two `grep -oE' lines over the listing did.)

   ### WHAT IS LEFT: FOUR ROWS, AND THE CAUSE IS **IDENTIFIED AND
   ### REPRODUCED**, NOT GUESSED.  IT IS THE `v + 0x8' STORE's
   ### `true_dependence' AGAINST `lw %lo(D_800E3D7C)', AND CLEARING IT
   ### GIVES THE TARGET'S TAIL EXACTLY AND COSTS 18 ROWS AT THE FRONT.

   The four rows say the third `+=''s `addu'/`sw 0x8($s5)' pair should sit
   BELOW the `lui'/`lw %lo(D_800E3D7C)' pair, and ours sits above it.  The
   reason ours cannot move is a REAL DEPENDENCE: the `v + 0x8' store has a
   varying address and (after C48) NO `MEM_IN_STRUCT_P', the
   `lw %lo(D_800E3D7C)' is a non-struct scalar at a fixed address, so
   `true_dependence' (sched.c:835-862) keeps the conflict and the load may
   not be hoisted above the store.
   **PROOF, AND IT IS ONE CELL:** spell that one destination `v->unk_08 +='
   (flag SET) and the end of the block becomes the target's, insn for insn:
       target:  ... sw $v0,0x4 / lui / lw %lo / addu $v1,$v1,$a1 / sw $v1,0x8
       d001:    ... sw $3,4    / lui / lw %lo / addu $2,$2,$3    / sw $2,8
   -- all four rows at 487..491 CLOSE.  **And it opens eighteen new ones at
   474..486**, because with the 0x8 chain no longer held back, sched1 picks
   `lw 0x10($s5)' early and `lw 0x14($s5)' late and the whole front of the
   block inverts: `v->unk_08 +=' alone is 1130 / 22.
   So the last four rows are **ONE MORE PAIRED CHANGE**, which is this
   park's most familiar shape -- C22+C23, C34+C35, C48 (order x spelling),
   C49+C50+C51, C52+C53 and now C56+C59.  The partner has to restore the FRONT of block 50
   (the target's load order 0x0, 0xC, 0x4, 0x14, 0x10, 0x8) while keeping
   the flag on the 0x8 destination.  **MEASURED AND NOT FOUND**, on the
   `v->unk_08 +=' body:
       all 8 destination flag subsets         4, 22, 20, 22, 18, 22, 20, 22
         (d000 is the body; d001 = `0x8' only = 22)
       the same 8 with the INDEXED-CAST form  identical, except `idx d100'
         which is 4 (inert) -- so flagging the 0x0 destination is free and
         flagging 0x4 or 0x8 is not
       the `v->unk_14' load hoisted into a local, 14 names x 8 positions
         (112 cells): best **20**
       a cancelled pair, 27 names x 11 positions (297 cells): best 22
       {the 0x16 store's 6 positions} x {3 source spellings} x {6
         permutations} x {2 call-store spellings} -- inside the 2304-cell
         product below, which contains every d001 cell of that shape
       the `if' block at 7 positions x destinations x permutations (336
         cells, also below)
   **The whole `v->unk_08 +=' basin bottoms out at 20 rows**, so it trades
   four rows for eighteen and the partner, if it exists, is not a spelling
   of this block.  **AND THE BASIN IS FLAT:** on that body, ten further
   single spellings -- the `0x16' store as `22' / `u16' / indexed, the two
   `v->unk_NN = f() << 8' stores cast and indexed, the `v->unk_14' source
   cast and indexed, and the 0x8 destination indexed -- are ALL EXACTLY 22,
   as are all 7 read/add/write splits.  Over that same body: the SITE-GROUP
   MERGE/SPLIT sweep 297 cells / 0 MISSING, the PER-SET SPLIT sweep 64
   cells / 0 MISSING, and the POSITION sweep 870 cells / 145 deterministic
   unmeasurable -- **none of the three reaches 4.**  (Stated that way on
   purpose: my three scripts screen on `rows < 4', the best body's figure,
   so a cell BETWEEN 4 and that body's own base is not reported.  That is
   the screen I want -- only strictly better than the best body counts --
   but it is not the same claim as "the sweep returned its base", and the
   two must not be conflated in a later reading.)
   Nothing inside block 50 perturbs it at all.  Next visit: this is the one place in the function where a
   second lever is needed, and the two candidate directions nobody has
   opened are (a) a spelling that makes the FRONT of block 50 insensitive to
   the 0x8 chain's readiness -- note the target's front load order
   interleaves the pairs (0x0, 0xC, 0x4, 0x14, 0x10, 0x8), which no
   permutation of three `+=' statements produces -- and (b) `sched.c's
   `LAUNCH_PRIORITY' itself, below.

   AND THE `sched.c' READING, so the next visit does not re-derive it.
   Block 50 is insns 1144..1220 = case 3/4's `v->unk_0C =' through the
   `if (*(s16 *)(D_800E3D7C + 0x88) < ...)'.  From `.sched' on the 4-row
   body:
       ;; ready list at T-9: 1186 (4) 1195 (4) 1204 (4) 1206 (7f000001),
       ;;                    now 1206 1204 1195 1186
   `0x7f000001' is **`LAUNCH_PRIORITY'**: `schedule_block' stamps it on the
   insn that FEEDS the one just scheduled when there is a stall to fill, and
   it beats every real priority, so `rank_for_schedule's priority / class /
   LUID keys never get a say at that step.  1206 is
   `lui %hi(D_800E3D7C)', launched because 1209 (`lw %lo') was launched one
   step earlier to fill the 1-cycle load stall before `lh 0x88'.  The
   `lui'/`lw %lo' pair is therefore pulled hard to the end of the block.
   The target fills that same stall with the `addu'/`sw 0x8' pair -- which
   it is only free to do because the store is flagged.  **So the dependence
   is the cause and LAUNCH_PRIORITY is only the mechanism that expresses
   it.**
   The body has ZERO `R' and ZERO `X' rows, so there is no allocation
   question left anywhere in this function.

   ### EVERY SWEEP RE-RUN ON THE 4-ROW BODY (and the two slow ones on the
   ### 6-row body, which differs only by C61's one statement position).
   ### Run with a privately scoped AZURE_SCRATCH, no `--jobs' anywhere.

     widthsweep   base 4, `final 4 rows', `no width change helps'.
     partsweep    base 4, `no partition helps'.  It groups
                  `*(u16 *)(p + 0x38)' and `*(s16 *)(p + 0x38)' over
                  {b6, t} and `*(u16 *)(p + 0x2C) - 0x50' over {b5, t},
                  which is the consistency check that C58 and C59 are in
                  the body it swept.
     stmtsweep    base 4, 8 movable assignments, `no safe move helps'.
     merge/split  the site-group sweep, 297 cells, **0 MISSING**, nothing
                  below 4.  (`b@ELSE -> fresh' is 1128/395 -- see C56.)
                  **AND THE SPACE DOES CONTAIN C59, WHICH IS WORTH
                  KNOWING:** run by hand on the 21-row body,
                  `b4@case 2 -> a fresh local' -- an ordinary (name, region)
                  cell -- reads 1130/8.  So the site-group sweep WOULD have
                  found C59 on that body; it is C58 (half a site group) and
                  C55/C56 (a cross-value merge into a name five hundred
                  words away) that are outside its space.  Order matters:
                  run it after every change, not once.
     per-SET split **A NEW SWEEP; BUILD IT, IT IS TWENTY LINES.**  For each
                  (name, region) site group with two or more SETS, cut at
                  each set boundary and rename one side to a fresh local of
                  the same declared type, both directions.  64 cells, 0
                  MISSING, nothing -- but C58 and C59 are both cells of
                  exactly this shape and the site-group sweep cannot
                  express either, so run it before the whole-group one.
     possweep     **the single-statement position sweep, re-written** (the
                  tools still do not have one).  154 movable statements,
                  864 cells, **145 UNMEASURABLE and 0 dropouts** -- every
                  cell is retried THREE times, so the 145 are deterministic
                  non-compiles (destinations inside a multi-line call
                  argument list, the same class the fourth visit found),
                  not the ~6% silent dropout the brief warns about.  Base
                  confirmed 4 at both ends.  Nothing below 4, and the
                  fourth visit's four "sub-base" cells are gone because
                  C61 has already taken the only real one.
                  (COVERAGE NOTE.  My filter finds 154 single-line
                  statements where the fourth visit's found 243; the
                  binding condition is "the line ends in `;'", not the
                  control-flow skips -- loosening those changes the count
                  by ZERO, measured.  The 89 it does not see are multi-line
                  statement HEADS, which are exactly the destinations that
                  make up the 145 unmeasurable cells, so the two sweeps
                  cover the same legal space: 864 attempted / 145 dead here
                  against 1236 / 111 there.)
     group wrappers  `do { } while (0)' around a GROUP rather than one
                  statement, which devsweep never proposes: around the three
                  `+=' 13, the two `v->unk_NN = f() << 8' assignments 16,
                  the 0x16 store plus the three `+=' 15, the whole region
                  10, the `if' block 10.  On the `v->unk_08 +=' body: 13,
                  22, 15, 27, **10**.  All worse than 4.
     devsweep     on the 6-row body: 246 statements, 27 names, 6888
                  candidates per round, `final 6 rows', `no wrapper helps'.
                  **Re-run to completion on the 4-row body: base 4, 0
                  devices already in the body, 246 statements / 27 names /
                  6888 candidates, `final 4 rows', `no wrapper helps'** --
                  and for the second visit running it proposes no UB at
                  all, so there is nothing to gate.
     refsweep     **COMPLETED ON BOTH BODIES.**  On the 6-row body: 27
                  names, 10041 candidate insertion points, `final 6 rows',
                  `no cancelled pair helps'.  **Re-run to completion on the
                  4-row body: base 4, same 27 names and 10041 insertion
                  points, `final 4 rows', `no cancelled pair helps'
                  (17 minutes).**  So refsweep is exhausted here for the
                  third consecutive visit -- and see the C56 block above
                  for WHY it could never have found this visit's key
                  change: a cancelled pair buys a reference, not a live
                  range.

   TARGETED PRODUCTS ON BLOCK 50, ~3000 cells, 0 MISSING, NOTHING BELOW 4:
     * **2304 cells** = {the two `v->unk_NN = f() << 8' store spellings} x
       {the 0x16 store at 6 positions} x {the three `+=' DESTINATION
       spellings} x {the three SOURCE spellings} x {all 6 permutations}.
       The only cells at 4 are the body's own.  This supersedes C48's
       64-subset table for this body and reconfirms its verdict: only the
       three DESTINATIONS matter, the six loads are irrelevant, and the
       all-cast form is the best one.
     * 336 cells = the `if' block at 7 positions x destinations x
       permutations.  Nothing.
     * the `v->unk_14' load hoisted into a local: 13 names x 7 positions.
       A fresh local is 6 or 7; every existing name loses words or rows.
     * `D_800E3D7C' hoisted into a local for the `if': 6 names x 8
       positions, 48 cells.  Best is 8.
     * all 16 spellings of the `if' condition x its store (plain cast vs
       indexed cast on each of the four references): **ALL EXACTLY 4.**
     * a cancelled pair for each of 27 names at 11 positions in and around
       the region, 297 cells.  Nothing.
     * `+=' with the operands swapped (6, 7, 7); `<< 8' as `* 0x100'
       (inert); the two call assignments swapped (10).
     * the DUPLICATED-ARM device `if (x) { S; } else { S; }' at 6 positions
       in the region, with the condition restricted to the three PARAMETERS
       (the only names DEFINITELY ASSIGNED there -- see the brief's gate):
       `if (s)' two lines above the region is exactly inert at 4, every
       other cell is 8..27 or loses words.  Same on the `v->unk_08 +='
       body: all 22 or worse.  (`g', `o', `q', `m', `r' and the `b*' temps
       are NOT assigned on the path into case 3/4, so devsweep's finds on
       them would be the UB class this park already records; they are not
       measured here on purpose.)
     * C61 (the 0x16 move) CROSSED with the eight destination subsets, 16
       cells: again the body's `c61=1 d000' is the only 4.
     * **THE OTHER FIVE `v->unk_NN +=' TRIPLES ARE AT THEIR OWN OPTIMUM AND
       FOUR OF THEM ARE INDIFFERENT.**  Flipping each other arm's triple to
       the cast form one arm at a time: cases 1, 5, 6 (both halves) are
       exactly 4 and case 2's is 6.  So C48's cast form is required at case
       3/4, forbidden at case 2, and free everywhere else -- which is the
       cleanest statement of why only case 3/4 carries it.
     * C60 (the 0x2A store's cast) CROSSED with the eight destination
       subsets, 16 cells: the body's `c60=1 d000' is the only 4, and with
       the 0x2A store plain every destination subset is 6..24.  So C60 and
       the all-cast destinations are not independent and the body sits at
       the joint optimum.
     * C57's cast SPELLING does not matter -- `(u32)', `(int)' and an extra
       `(u8 *)' on the result are all exactly 4.  Only the ORDER does.
     * the two trig calls' `*(s16 *)(p + 0x38)' argument as an indexed cast
       at either site: inert.  The comparison as `vA > 0x88' : inert;
       as `vA >= 0x88 + 1' : 1131 words.
     * the two FRESH temps' declared widths: `b5' is width-INSENSITIVE
       (s16/u16/u32/s32 all 4); `b6' is 4 at s32 and u32, 7 at s16 and
       1131 words at u16.  Both stay `s32', matching `b3'/`b4'.
     * the case-3/4 clamp as a TERNARY with one store (the shape items (3)
       of the first visit's facts insists on elsewhere): 1131 words / 14 --
       **so this one site keeps the `if'**; the condition with both sides
       `u16' is 10; the store's rhs as `s16' is inert.
     * C60's lever crossed with the OTHER case-0 indexed-cast sites on the
       4-row body: the 0x2A LOAD, the 0x2C store and the 0x2C load, all
       seven non-empty subsets, **ALL EXACTLY 4.**  Only the 0x2A STORE
       matters, which is the same one-site result as C53.

   AND THE TWO `MEM_IN_STRUCT_P' SWEEPS RE-RUN OVER THE **WHOLE** 4-ROW
   BODY, one occurrence at a time (the fourth visit's items (3) and (4),
   which are still not in tools/decomp):
     * the INDEXED-CAST direction (flag SET): every `*(T *)(E + 0xN)' with
       `sizeof(T) | N' over the p, o, q, q2, g, w, w2, w3, w5, m, v
       and s bases -- 100+ cells,
       **every one exactly 4 except the 0x2A store, which is already
       taken (C60).**
     * the CLEARING direction: all 60 `v->unk_NN' references rewritten as
       `*(s32 *)((u8 *)v + 0xNN)' -- **every one exactly 4** -- and the 29
       `s->', `r->' and `m->' references at BOTH widths (58 cells), every
       one 4 or 5.
   So the `MEM_IN_STRUCT_P' axis is exhausted in BOTH directions at the
   single-occurrence granularity on this body, and C48's three-at-once
   grouping is still the only multi-occurrence cell that has ever paid
   here.
     * **each `+=' split into an explicit `zz = DST + SRC; DST = zz;'
       through a fresh local, all 7 subsets, on BOTH bodies: EXACTLY
       INERT** -- 4 on the 4-row body and 22 on the `v->unk_08 +=' body in
       all 7.  So the read/add/write split is transparent here and the
       load's LUID cannot be moved away from its store's that way.

   STATE 2026-12-01 (FOURTH visit of the day): **WORD-EXACT AT 1130 / 1130
   WITH 36 ALIGNED ROWS**, down from 38.  Reproduced from a PRISTINE splice
   of committed csrc: `parksplice.py func_s62_80024DAC <copy>' prints
   "1130 words, 36 aligned differences"; `ovlverify' reads 1130/1130;
   `parkcheck.py' 9 parks checked, 0 bad; clang-format no replacements.
   ROW KINDS at 36: **23 `R', 5 `X', 3 `+', 5 `-'** (counted).
   The 36 rows by word index from `aligndiff' (not estimated):
       case 0, words 64..113                  16   <- 18 before C54
       CASE 2's 0x38 clamp, words 297..337     8   <- NOT case 1's; see below
       case 3/4, words 476..491                6
       case 1's tail, words 259/260            2
       the two `combine_regs' ties, 954/955
         and 1053/1054                         4
   16 + 8 + 6 + 2 + 4 = 36.

   ### C54 -- `b3' AT CASE 2 RENAMED TO `b4'.  38 -> 36, WORD-EXACT, AND IT
   ### IS A SINGLE CHANGE THAT A PARK-REJECTED CELL ALREADY COVERED.

   Case 2's clamp temp -- the five lines C50 renamed from `t' to `b3' -- is
   renamed again to `b4', 8 references, no declaration change (`b3' and `b4'
   are both `s32' already).  **1130 / 36.**
   So after C54 `b3' holds ONLY case 0's first trig value and `b4' holds
   case 0's second trig value AND case 2's clamp.
   LEGALITY, by inspection, as this park requires of every cross-value merge:
   `b4's other value is case 0's second trig, last read in the `p + 0x2A'
   store; case 0 falls through into CASE 1 and NOT into case 2, which is
   reachable only through the jump table; case 2's first touch of `b4' is a
   WRITE (`b4 = *(u16 *)(p + 0x38);'); case 2 ends in `break' and the shared
   tail never reads `b4'; case 1 never reads it either.  The two ranges are
   disjoint.  Identical declared type string, so the `w@case1 -> m' pointer
   trap does not apply.
   **IT IS THE FIFTH STALE NEGATIVE THIS PARK HAS SEEN FLIP, AND BY 15
   ROWS.**  The 729-cell clamp-temp product sweep recorded "`b4' in case 2 is
   51" on the 45-row body.  C52/C53 moved the allocation afterwards and
   nobody re-ran the cheap entries.  Same cell, same spelling: **36.**
   Reverting it measures exactly 1130/38 (`b4@case 2 -> b3' in this visit's
   sweep log), which is the clean check that C54 is the whole difference.
   WHERE THE TWO ROWS CAME FROM -- **NOT from the clamp.**  The clamp cluster
   is still 8 rows and still `$s0'.  The rows closed are in CASE 0, words
   64..113, 18 -> 16, because C54 changes WHICH of case 0's two trig temps is
   the call-crossing one.  Do not read C54 as progress on the clamp.

   ### THE FOUR ITEMS THE THIRD VISIT LEFT "NOT RUN" ARE NOW ALL RUN.

     refsweep on the 38-row body  **COMPLETED** -- the run the third visit
                  started and killed by PID.  25 names, 9222 insertion
                  points, ~16 minutes: `final 38 rows, 1130/1130 words',
                  `no cancelled pair helps'.  Re-run on the 36-row body
                  after C54: also COMPLETED, `final 36 rows', nothing.
                  So refsweep is now genuinely exhausted on both bodies,
                  and this is the first time it has ever finished here.
     the single-statement position sweep (`possweep.py')  **COMPLETED on
                  BOTH bodies, and it has a PERENNIAL INVALID FIND of its
                  own.**  1236 cells, 1125 measured, 111 unmeasurable, 0 bad
                  canaries.  On the 38-row body its only sub-base cells are
                  FOUR at 36; on the 36-row body the same four at 34 -- so
                  like stmtsweep's unreachable move, **it now tracks the
                  honest base and a future agent ranking by rows will take
                  it.**  ALL FOUR ARE THE SAME ILLEGAL REORDERING and they
                  are rejected:
                      L417 `*(s32 *)((u8 *)v + 0x8) += v->unk_14;'  moved +2
                      L418 `*(s16 *)((u8 *)v + 0x16) = 0x16;'  moved -1/-2/-3
                  `UnkVec' is SIX `s32' (include/structs.h), so `unk_14'
                  occupies bytes 0x14..0x17 and `*(s16 *)((u8 *)v + 0x16)'
                  writes ITS OWN UPPER HALFWORD.  Every one of the four puts
                  that store ABOVE the `+= v->unk_14' read, so the `+='
                  reads a value the store has already clobbered -- a
                  different program, for any `unk_14' whose high half is not
                  already 0x16.  C39 put this statement BELOW the three `+='
                  and that direction is the safe one; keep it there.
                  **[FIFTH VISIT: WRONG, AND THE LISTING SETTLES IT.  The
                  target's own stream has `sh $v0,0x16($s5)' at 80025528 and
                  `lw $a1,0x14($s5)' at 80025530 -- the store FIRST -- and
                  the function carries both `sw ..,0x14($s5)' and
                  `sh ..,0x16($s5)' on `$s5', so the overlap is in the
                  ORIGINAL too.  `anti_dependence' cannot have moved it
                  (both addresses vary, so no `MEM_IN_STRUCT_P' exclusion
                  can fire).  The store BELONGS above; it is C61 and it is
                  worth 2 rows.  The general lesson: a legality verdict that
                  rests on OUR struct layout is a claim about the TARGET,
                  and two greps over the listing can settle it.]**  (C39's
                  own table measured "up one 93" against an 89 base, so the
                  same illegal cell was a 4-row REGRESSION then and is a
                  2-row "win" now.)
     the site-group merge/split sweep with the ITERATE  **COMPLETED** --
                  never started on the 38-row body before.  Round 0: 250
                  cells, 0 MISSING, 0 bad canaries, applied C54.  Round 1 on
                  the 36-row body: 250 cells, 0 MISSING, nothing better than
                  36, STOP.  **THE SET COUNT OF EVERY SITE GROUP IS NOW
                  RECORDED** (the sweep prints it), because a fresh name over
                  a group with several SETS can never be block-local
                  (local-alloc.c:470-474).  The counts that matter:
                  `t@case 1=3' -- **THREE sets, not the two this header
                  claims** (the clamp's two plus the case-1-tail
                  `t = *(u16 *)(p + 0x2C) - 0x50'), `t@case 6=3',
                  `b4@case 2=2', `b3@case 0=1', `o@case 5=7', `e@TAIL=5'.
     devsweep on the 36-row body  **RUN, and for the first time on this park
                  it is CLEANLY EMPTY**: 244 statements, 25 names, 6344
                  candidates per round, `final 36 rows', `no wrapper helps'.
                  Nine of its ten historical finds here were uninitialised
                  reads; this time there is no find at all, so there is
                  nothing to gate.  The negative expected value stands as a
                  priority judgement, but the tool is not proposing UB now.

   ### EVERY SWEEP RE-RUN ON THE 36-ROW BODY AFTER C54.  ALL EMPTY.
   ### Run SERIALLY, one process at a time, no `--jobs' anywhere.

     widthsweep   exit 0, `no width change helps'.
     partsweep    exit 0, `no partition helps'.  It now groups
                  `*(u16 *)(p + 0x38)' and `*(s16 *)(p + 0x38)' over
                  {b4, t} rather than {b3, t}, which is the consistency
                  check that C54 is in the body it swept.
     stmtsweep    exit 0, 8 movable assignments, `no safe move helps', and
                  the perennial invalid find is still gone.
     refsweep     exit 0, COMPLETED, `final 36 rows', nothing.
     possweep     exit 0, COMPLETED, only the illegal find above.
     merge/split  exit 0, round 1 returned the base.
     devsweep     exit 0, `no wrapper helps'.

   ### ON "COVERAGE NOT EARNED": THE 111 MISSING CELLS WERE **NOT** A
   ### CONCURRENCY DROPOUT, AND THE RETRY IS WHAT PROVED IT.

   `possweep' reported 1125 measured / 111 MISSING, which reads exactly like
   the ~6 percent silent dropout the brief warns about -- another agent's
   `refsweep' on `func_lo16_8001AC4C' was running for the whole of this
   visit's measuring.  **I nearly recorded it that way.**  Re-running with
   each cell retried up to THREE times returned **exactly 111 again, every
   one failing all three attempts** -- so they are deterministic, not
   transient.  They are destinations INSIDE A MULTI-LINE CALL ARGUMENT LIST:
   the sweep refuses a statement with unbalanced parentheses but checks only
   BRACE depth for the destination, so a move into the middle of a
   continued expression is attempted and does not compile.  The legal space
   is fully covered.
   **The general rule, which cost nothing to apply: RETRY A MISSING CELL
   BEFORE CALLING IT A DROPOUT.**  A dropout is transient and measures on a
   retry; C that does not compile fails every time.  Three retries separate
   them for about one percent extra measuring, and it converts "coverage not
   earned" into a number you can actually stand behind.  Across this visit's
   2472 possweep cells plus ~500 merge/split cells, the unexplained-dropout
   count was **0**, with a foreign sweep running throughout -- so the ~6
   percent figure did not reproduce on this machine tonight.

   ### THE `global.c' `find_reg' QUESTION IS ANSWERED, AND THE ANSWER IS THE
   ### CALLS-CROSSED GATE -- NOT `regs_someone_prefers', AND NOT A CONFLICT.

   This header's item (2) says to "read `find_reg's pass-0
   `regs_someone_prefers' skip".  That is not the operative mechanism.  Read
   from `scratch/gcc-src/cdk-gcc-b18/global.c':

   `find_reg' (:907) builds `used1' at :925-930 as
       accept_call_clobbered ? call_fixed_reg_set
     : allocno_calls_crossed[allocno] == 0 ? fixed_reg_set
     : call_used_reg_set
   then ORs in `no_global_alloc_regs', `losers',
   `COMPL(reg_class_contents[class])' and `hard_reg_conflicts[allocno]'.
   Pass 0 ADDITIONALLY ORs `COMPL(regs_used_so_far)' and
   `regs_someone_prefers[allocno]' (:953-957); **pass 1 does
   `COPY_HARD_REG_SET (used, used1)' and discards BOTH** (:966), and pass 1
   runs only when pass 0 found nothing (the outer loop's guard is
   `i >= FIRST_PSEUDO_REGISTER', so a `break' ends it).  MIPS defines no
   `REG_ALLOC_ORDER', so the scan is ASCENDING REGNO: $v0=2, $v1=3,
   $a0..$a3=4..7, $t0..$t7=8..15, $s0=16.
   **THE GATE IS BINARY AND IT IS THE WHOLE STORY FOR A CALLEE-SAVED
   REGISTER.**  `allocno_calls_crossed == 0' leaves caller-saved registers
   as candidates and $v0/$v1 are tried LONG BEFORE $s0; `!= 0' makes `used1'
   start as `call_used_reg_set', so **only $s0..$s7 can be chosen at all.**
   `local-alloc.c's `find_free_reg' carries the IDENTICAL gate on
   `qty_n_calls_crossed', so this holds in both allocators.
   `allocno_calls_crossed' is a SUM OVER THE PSEUDOS of the allocno
   (:420, `+= reg_n_calls_crossed[i]'), i.e. a WHOLE-FUNCTION quantity --
   which is why "it crosses no call in case 1" was never the right reading.
   **AND THE NUMBER IS PRINTED, on the very line this park has been reading
   refs and live-length off for three visits.**  `dump_flow_info' (flow.c)
   emits `; crosses N call(s)' after `Register N used R times across L
   insns'.  `dump_conflicts' (global.c:1657) also prints a
   `;; <pseudo> preferences:' line per allocno that this park has never
   quoted.  `regs_someone_prefers[A]' is built in `prune_preferences'
   (:835-885) from the `hard_reg_full_preferences' of LOWER-priority
   conflicting allocnos only, minus A's own full preferences when
   `allocno_size[J] <= allocno_size[A]' -- so it is order-dependent and
   cancellable by A preferring the same register.  It is a real lever; it is
   just not this body's.

   READ OFF THE 36-ROW BODY'S OWN DUMPS (onefunc standalone, so
   `grep -c ";; Function"' is 1 in both and the section scoping is
   automatic).  Case 1's clamp is pseudo 95 (`t', set at insn 340
   zero_extend and insn 409 sign_extend, and again at 1679 for case 6);
   case 2's clamp is pseudo 93 (`b4' after C54, set at insn 726):
       Register 95 used 26 times across 48 insns; dies in 12 places;
                   **no `crosses' clause at all** -> 0 calls crossed
       ;; 95 conflicts: 80 81 82 87 90 95 **2 4 29**   ($v0, $a0, $sp)
       ;; 95 preferences: **3**                        ($v1)
       -> disposition `95 in 3' = **$v1, WHICH IS THE TARGET'S REGISTER.**

       Register 93 used 10 times across 21 insns; dies in 5 places;
                   **crosses 1 call**
       ;; 93 conflicts: 80 81 82 90 93 **2 4 17 18 29** ($v0,$a0,$s1,$s2,$sp)
       -> `used1' starts as `call_used_reg_set', so only $s0..$s7 are
          possible and $s0 is the first free one: `93 in 16' = **$s0.**
   So the model predicts both dispositions exactly, from one printed number
   each.

   ### THE EIGHT-ROW CLUSTER IS **CASE 2's**, NOT CASE 1's, AND THAT IS WHY
   ### THE THIRD VISIT'S NAMED EXPERIMENT MEASURED "STREAM UNCHANGED".

   Item (2) below says "CASE 1's 0x38 CLAMP ... Case 1's `t' is in $s0 where
   the target keeps it in $v1".  **Both halves are wrong on this body.**
   Case 1's clamp is pseudo 95 and it is in $v1 ALREADY -- the target's
   register -- and it contributes NO rows.  The eight rows at words
   297..337 are the SECOND clamp block in the stream, and they belong to
   CASE 2.  The proof is three independent readings that agree:
     * words 259/260 are, by this header's own account, the
       `*(u8 **)(D_800E3D18 + ...)' idiom in **case 1's TAIL** -- so case 1
       is finished by word ~260 and word 297 is past it;
     * the rows at 297..337 read `s0', and pseudo 95 is in `$v1', so they
       cannot be case 1's or case 6's clamp.  Pseudo 93 is in `$s0';
     * C54 renamed case 2's temp and nothing else, and it is the only change
       in three visits that moved anything in this region's neighbourhood.
   **THIS RETIRES THE MIS-SPECIFIED EXPERIMENT.**  The third visit split
   CASE 1's `t' per set and reported "the stream is UNCHANGED, both fresh
   names still get $s0".  Of course it was unchanged: it was changing an arm
   that has no rows, and the `$s0' it was looking at belongs to a different
   arm's quantity.  Re-measured this visit, `t@case 1 -> a FRESH local' is
   1130/36, i.e. exactly INERT, and so is `t@case 6 -> fresh'.  That whole
   axis is empty for the reason that it was never the right arm.
   (Note also `t@case 1' has THREE sets, not two -- the clamp's two plus the
   tail's `t = *(u16 *)(p + 0x2C) - 0x50' -- so the per-set recipe applied to
   "both" of its sets was leaving a third behind.)

   ### SO HERE IS THE ACTUAL REMAINING QUESTION, AND IT IS A TWO-WORD DEBT.
   **[FIFTH VISIT: CLOSED.  The debt is PAID -- not by a cancelled pair but
   by C56, which adds ONE CONFLICT (allocno 84 x 90) so that `b' cannot
   collapse onto $s0 when `b4' stops being a global allocno.  Every figure
   below reproduces exactly on the arrival body and every one of them flips
   with C56 in hand: `b4@case 2 -> fresh' is 1128/406 alone and 1130/21
   with C56.  Read this section as the diagnosis that named the cause, and
   "DO NOT RE-WALK IT" as scoped to a body without C56.]**

   Case 2's clamp can only be given the target's `$v1' if its quantity
   CROSSES NO CALL.  It crosses one, and the call is identifiable: `b4' also
   holds case 0's second trig value, which is live across the SECOND
   `func_800644B8' call inside the `p + 0x2A' store expression
   (`... + (func_800644B8(*(s16 *)(D_800E3D7C + 0x2A) - 0x400) >> 4)').
   **EVERY SPELLING THAT SEPARATES THE TWO VALUES COSTS EXACTLY TWO WORDS**,
   because it removes a callee-saved allocno and with it a `sw'/`lw' pair --
   the same shape as C49.  Measured this visit on the 36-row body, and the
   two cells are the SAME partition from either side, which is why they
   score identically:
       `b4@case 2' -> a FRESH local   **1128 / 406**   (two words SHORT)
       `b4@case 0' -> a FRESH local   **1128 / 406**   (two words SHORT)
       `b4@case 2' -> `b3'            1130 /  38   (= reverting C54)
       `b4@case 2' -> i / b / b2 / e / t / t3    1128 or 1112, 406..427
   So the clamp is NOT a ranking problem, NOT a conflict problem and NOT a
   `regs_someone_prefers' problem.  It is a **PAIRED CHANGE WAITING FOR A
   TWO-WORD PARTNER**, which is this park's most familiar shape (C22+C23,
   C34+C35, C48, C49+C50+C51, C52+C53).

   **AND I RAN THAT EXPERIMENT RATHER THAN RECOMMENDING IT.  THE WORDS COME
   BACK AND THE BASIN IS STILL 224 ROWS WORSE.  DO NOT RE-WALK IT.**
   On the `b4@case 2 -> FRESH b5' body (1128 / 406), **refsweep ran to
   COMPLETION** (26 names, 9604 insertion points, ~17 minutes), and because
   the body is two words SHORT its `(abs(words - target), rows)' key is for
   once the right one.  It DID find the words:
       `v++; v--;' before `v->unk_10 -= v->unk_10 >> 3;'   **1130 / 260**
       `p++; p--;' before `if ((*(u16 *)(o + 0x1E) & 0x8000) != 0)'  1130 / 410
   -- so the two words are demonstrably recoverable, and the best word-exact
   body in this basin is **260 rows against the 36 we already have.**
   The merge/split sweep over the same body (265 cells, 0 MISSING, 0 bad
   canaries) agrees from the other direction: its best move is
   `b4@case 0 -> b5', which simply RE-UNIFIES the two values and lands back
   on 1130 / 36 = C54.  Round 1 on that 36 then found nothing.
   **So separating case 2's clamp from case 0's second trig is a 224-row
   regression even after the word debt is paid.**  That is the measured
   answer to "just give the clamp its own name".

   **AND THE OTHER WAY TO CLEAR THE GATE -- KEEP ONE NAME, STOP IT CROSSING
   THE CALL -- IS ALSO MEASURED AND ALSO CLOSED.**  `b4' crosses one call
   because case 0's second trig value is live across the SECOND
   `func_800644B8' call, which sits INLINE inside the `p + 0x2A' store
   expression.  Four spellings of hoisting that call out:
       2nd call hoisted ABOVE `b4 =', fresh local  **1127 / 418** (3 SHORT)
       2nd call hoisted ABOVE `b4 =', into `b3'    **1127 / 433** (3 SHORT)
       2nd call split out, ORDER KEPT, fresh local **1130 /  36** (INERT)
       2nd call split out, ORDER KEPT, into `b3'   **1130 /  36** (INERT)
   The order-keeping pair is inert because `b4's USE is still below the
   call either way, so the live range still spans it; and the two that
   actually reorder the calls lose THREE words.  (They also reorder two
   calls, which is a bigger legality claim than C52's statement move and
   would need a ruling -- but they are regressions, so the question does
   not arise.)
   **WHAT IS LEFT FOR THE CLAMP, STATED NARROWLY:** the eight rows need a
   quantity that holds case 2's clamp, crosses NO call, AND does not cost
   the eighth callee-saved register.  Every partition of the existing names
   has now been measured at the (name, arm) granularity on this body.  The
   unmeasured granularity is the one this header already flags as needing a
   dataflow model -- the per-DEF-USE-CHAIN cut BELOW an arm -- and the one
   place it could bite is `t@case 1', which has **THREE** sets (the clamp's
   two plus the tail's `t = *(u16 *)(p + 0x2C) - 0x50'), so no two-way split
   of it has ever produced a one-set name.

   **AND A SECOND WAY TO BREAK THE HEADER, HIT TWICE ON THE FIFTH VISIT:
   A STAR IMMEDIATELY FOLLOWED BY A SLASH ANYWHERE IN THE PROSE CLOSES THE
   COMMENT.**  I wrote a list of pointer bases separated by slashes, one of
   which was `w' followed by a star, and that two-character pair ended the
   header two thousand lines early; the real terminator then read as a
   stray comment close and the body was outside the comment.  Writing the
   warning itself broke it a second time, for the same reason.
   `parkcheck.py' reports exactly one line -- "stray close at line NNNN" --
   and that is the ONLY symptom, because a splice still succeeds and
   `aligndiff' still measures 4.  So: separate such lists with commas, and
   **run `parkcheck.py' after EVERY header edit, not just a scripted one.**

   **IF YOU PATCH THIS HEADER WITH A SCRIPT, WRITE A TEMP FILE AND
   `os.replace' IT.**  In Python, `open(P, "w")' is evaluated before the
   expression that produces the text, so a script that raises while
   computing the replacement has ALREADY truncated the park to zero bytes.
   That happened to this file today -- a stray `b' prefix made the
   replacement text a BYTES literal, the `t.replace(a, b, 1)' raised
   NameError, and the park was 0 bytes -- and the header had to be rebuilt
   from a saved copy plus the transcript.  `parkcheck.py' catches it ("no
   DEFINITION of func_s62_80024DAC"), so RUN IT AFTER EVERY HEADER EDIT;
   that is what caught it here.  And a patch script should refuse to write
   at all unless EVERY anchor matched.

   STATE 2026-12-01 (THIRD visit of the day): **WORD-EXACT AT 1130 / 1130
   WITH 38 ALIGNED ROWS**, down from 60.  Reproduced from a PRISTINE splice
   of committed csrc: `parksplice.py func_s62_80024DAC <copy>' prints
   "1130 words, 38 aligned differences"; `parkcheck.py' 10 parks checked,
   0 bad; clang-format no replacements.
   **THE GLOBAL ALLOCATION IS NOW THE TARGET'S AND SO IS THE WHOLE OF
   CASE 0's INSTRUCTION STREAM.**  Words 0..103 are `=' except NINE pure
   register substitutions: the prologue is BYTE-EXACT (eight saves,
   ra + $s0..$s6, p/v/s in $s4/$s5/$s6), `w' is in $s1 and the
   `%hi(D_800E3D7C)' in $s2, and **F1 IS CLOSED** -- `lui $s1,
   %hi(D_80083780)' sits in the second jal's delay slot at word 72 and
   `addiu $s1, $s1, %lo' at word 79, exactly the target (see C52).
   This visit's six changes are C48..C53.  **FIVE OF THE SIX ONLY PAY IN A
   PAIR OR A TRIPLE**, which is why every sweep in tools/decomp reported
   the base on the 60-row body and kept reporting it at 48 and at 45.
   The 38 rows, counted by word index from `aligndiff' (not estimated):
       case 0, words 64..113                  18
       case 1's 0x38 clamp, words 297..337     8   <- NEW this visit
         [FOURTH VISIT: this is CASE 2's clamp, not case 1's]
       case 3/4, words 476..491                6
       words 259/260                           2
       the two `combine_regs' ties, 954/955
         and 1053/1054                         4
   18 + 8 + 6 + 2 + 4 = 38.
   **AND THE ROW KINDS ARE 28 `R', 3 `X', 3 `+' AND 4 `-'** (counted, not
   estimated).  So 28 of the 38 are the SAME MNEMONIC in a different
   register; the only pure position rows are the six at words 476..491
   (three insns in case 3/4) and one `+'/`-' pair inside words 104..113,
   which is the same `addiu ..., -0x50' at a different position AND in a
   different register.  Every `R' row is a
   $v0/$v1/$a0/$a1 or $s0/$s2 permutation with the mnemonics identical.

   ### C48 -- `MEM_IN_STRUCT_P' IS A LEVER ON THIS BODY, AND IT PAYS ONLY
   ### PAIRED WITH THE STATEMENT ORDER.  60 -> 48.

   Case 3/4's three `+=' statements, now written

       *(s32 *)((u8 *)v + 0x0) += v->unk_0C;
       *(s32 *)((u8 *)v + 0x4) += v->unk_10;
       *(s32 *)((u8 *)v + 0x8) += v->unk_14;

   -- the NATURAL order 0x0, 0x4, 0x8, so **C40 IS UNDONE**, AND the three
   DESTINATIONS cast through `(u8 *)v + off' instead of spelled
   `v->unk_NN'.  Neither half helps:

       C40's order (0x0, 0x8, 0x4) + `v->unk_NN'  (the 60-row park)   60
       natural order + `v->unk_NN'                                    62
       C40's order + the three casts                                  59
       natural order + the three casts                            **48**

   WHY.  `expr.c:5332-5350' sets `MEM_IN_STRUCT_P' WHERE THE CAST SITS, so
   `v->unk_00' carries it (the RTL prints `mem/s') and
   `*(s32 *)((u8 *)v + 0x0)' does not.  `true_dependence' (sched.c:835-862)
   -- and `anti_dependence' and `output_dependence', which repeat the same
   two clauses -- DISCARD a conflict when one MEM is flagged, has a varying
   address and is not QImode while the other is a non-struct scalar.  So
   clearing the flag on the three STORES changes their dependences against
   the six loads of the same object, and that changes sched1's ready list
   for the whole block.
   **IT IS THE THREE STORES AND NOTHING ELSE.**  All 64 subsets of the six
   references were measured with the natural order.  ALL 64 ARE 1130 WORDS
   and they take exactly FOUR values:
       the 8 subsets containing ALL THREE destinations             **48**
       the 8 containing {0x4, 0x8} but not 0x0                        57
       18 subsets                                                     60
       32 subsets (including the empty one -- the natural order
         with no cast at all)                                         62

   The six LOADS are irrelevant.  And `volatile' -- the brief's
   `output_dependence' volatile-group idiom -- is the WRONG lever at this
   site: `*(volatile s32 *)((u8 *)v + 0x14)' reads 60 with C40's order and
   62 with the natural one, because the target's own stream does NOT keep
   these nine insns in source order.
   WHAT IT BOUGHT, read off the window: the 18 rows in words 470..500
   become 6, and **every register substitution in that window is gone** --
   the window is `=' throughout except three pure POSITION shifts:

       `lw $a1, 0x14($s5)'              emitted 5 insns EARLY
       `addu $v1, $v1, $a1'             emitted 3 insns EARLY
       `lw $a0, %lo(D_800E3D7C)($v0)'   emitted 2 insns LATE

   **AND C40 IS THE SECOND STALE NEGATIVE THIS PARK HAS SEEN FLIP, AND IT
   FLIPPED ONLY AS HALF OF A PAIR.**  C40's own table -- all six
   permutations at all six triple sites, on the 87-row body -- is still
   correct FOR THE `v->unk_NN' SPELLING: there the natural order is 89 and
   C40's is 87.  Change the spelling and the ranking inverts by 11 rows.  A
   permutation sweep and a spelling sweep each return "nothing" on this
   site; only their PRODUCT finds it.  That is the same shape as C22+C23 and
   C34+C35, and it is now this park's third paired change.

   ### C49 + C50 + C51 -- CLUSTER 1, AND THE PARK'S OWN NAMED EXPERIMENT WAS
   ### MIS-SPECIFIED.  48 -> 45, AND EVERY PAIR OF THE THREE IS A REGRESSION.

   **FIRST, THE MIS-SPECIFICATION, BECAUSE IT IS THE REUSABLE PART.**  The
   previous header's "ONE EXPERIMENT I WOULD RUN FIRST" said to split case
   0's trig temp out of `b' "into a fresh local -- four sites".  ONE fresh
   local over those four sites has TWO SETS, and `local_alloc' does
   `continue' on `reg_n_sets[i] != 1' (local-alloc.c:472), so that pseudo
   never becomes a block-local quantity at all -- which was the entire
   point of the change.  It has to be TWO fresh locals, one per trig pair,
   each set exactly once.  On the 48-row body:
       ONE fresh local `b3' over all four sites            1128 / 429
       TWO fresh locals, `b3' + `b4'  (= C49)              1128 / 418
       the FIRST pair only -> `b3'                         1128 / 422
       the SECOND pair only -> `b3'                        1128 / 417
   **A FRESH NAME IS NOT ENOUGH; IT HAS TO BE A FRESH NAME PER SET.**  That
   is the same `reg_n_sets == 1' family the brief lists, read in the one
   direction this park had not used.

   C49  declare `s32 b3;' and `s32 b4;'; case 0's first trig pair becomes
        `b3 = func_80064584(...)' with its `(b3 >> 4)' use and the second
        becomes `b4 = func_800644B8(...)' with its `(b4 >> 4)' use.
        **ALONE: 1128 / 418** -- one word SHORT and a 370-row regression.
   C50  CASE 2's five `t' lines become `b3'.  **ALONE on the 48-row body
        (as `t@case2 -> b2', since `b3' does not exist there): 1130 / 56**,
        an 8-row regression.  This is the change that gives the SEVENTH
        callee-saved register back: it makes `b3' MULTI-BLOCK (case 0 plus
        case 2), so `b3' leaves `local_alloc' and becomes a global allocno.
   C51  CASE 0's six `t2' lines become `b' -- both of `t2's case-0 values,
        the second trig of the first pair and the `*(u16 *)(p + 0x2C) - 0x50'
        read.  `t2' then has no references left and its declaration is
        REMOVED (measured: removing it is exactly inert).
        **ALONE on the 48-row body: 1126 / 79** -- FOUR words short.

   THE PAIRINGS, all `aligndiff' on the onefunc standalone, every endpoint
   re-checked by `parksplice' from committed csrc:

       C48 (the 48-row body)                      1130 /  48
       C49 alone                                  1128 / 418
       C50 alone                                  1130 /  56
       C51 alone                                  1126 /  79
       C49 + C50                                  1130 / 253
       C49 + C51                                  1128 / 419
       C49 + C50 + C51                        **1130 /  45**

   -- so NO PAIR of the three is better than the 48-row body and the triple
   is.  **This park now holds three paired changes (C22+C23, C34+C35) and
   one TRIPLE.  No sweep in tools/decomp proposes two changes at once, which
   is why all five of them reported the base.**

   ### AND THE CAUSE IS IN `.greg's CONFLICT LINES, NOT IN `allocno_compare'

   This is the diagnosis that made C50 findable, and it is the transferable
   result of this visit.  On the 48-row body:

       ;; 90 conflicts: 80 81 82 85 87 90 93 246 396 709 732 741
                        2 3 4 5 6 7 [16 17] 29

   Allocno 90 is `b' (33 refs / 200 insns / 10 calls) and it carries HARD-
   REG conflicts on **$s0 (16) and $s1 (17)** -- because `w' and the `%hi'
   are local-alloc quantities that `local_alloc' has already placed in $s0
   and $s1, and `b' is LIVE ACROSS CASE 0 (case 0 falls through into case 1
   and b's trig values are born in case 0).  **Those two hard conflicts are
   the only reason `b' gets a SEVENTH register on the 48-row body.**  Split
   the trig out (C49) and `b' is no longer live in case 0, the hard
   conflicts vanish, and `b' SHARES $s0 with allocno 84 (41 refs / 92 insns
   / 4 calls, a pointer -- `o' after C24/C26, whose refs are weighted x2
   inside case 5's loop):

       after C49:  ;; 84 conflicts: 80 81 82 84 85 87 88 127 1038 ... -- NO 90

   so the seven callee-saved allocnos collapse to six, p/v/s slide from
   $s4/$s5/$s6 to $s3/$s4/$s5, and every reference in the body moves.
   1128 words is exactly the missing `sw'/`lw' pair.  C50 restores a
   seventh allocno a different way -- by making `b3' global instead.

   **AND IT IS NOT A REFERENCE-COUNT QUESTION, WHICH IS WHERE THIS PARK
   WOULD HAVE LOOKED.**  The `allocno_compare' arithmetic this header is
   built on says `b' crosses `p' on the `floor_log2' step:

       48-row body  b 33 refs / 200 len -> floor_log2 5, pri 8250 (above p)
       after C49    b 29 refs / 190 len -> floor_log2 4, pri 6105 (below p)
       p            173 refs / 1964 len -> floor_log2 7, pri 6165

   -- so three more references put `b' back above `p'.  **IT CHANGES
   NOTHING.**  `b++; b--;' was swept at ALL 196 statement positions of the
   C49 body and every legal cell is EXACTLY 1128 words / 418 rows.  (The one
   non-1128 cell is an ILLEGAL insertion inside a continued expression --
   before the `0x400;' continuation line of
   `s->unk_1A = func_800A07D0(0, 0, ...) -' -- which compiles as `- b++' and
   is a different program.  It reads 1130 / 250 and MUST NOT BE TAKEN; it is
   the same class of find as stmtsweep's perennial one.)
   **The ORDER decides WHICH register an allocno gets; the CONFLICT decides
   whether it gets one of its OWN.**  The second visit spent itself on the
   order and its arithmetic is correct and still in this header -- and
   cluster 1 was a conflict, which that arithmetic cannot see.

   THE OTHER MEASURED WAYS TO GET THE SEVENTH REGISTER BACK on the C49
   body, all word-exact, kept because the next visit may want a different
   one (C50 is the best of them by 208 rows):
       CASE 2's `t' -> `b3'          (= C50)        1130 /  253
       case 1's `t' -> `b3'                         1130 /  255
       case 2's `t' -> `b4'                         1130 /  258
       case 1's `t' -> `b4'                         1130 /  260
       case 5's `m' -> a fresh local                1130 /  286
       case 6's `q' -> `w'                          1130 /  425
       `q++; q--;' in case 1's tail, 3 positions    1130 /  462
       the OUTER ELSE branch's ten `o' refs -> `w'  1130 /   90
   **THE LAST ONE IS THE INTERESTING ONE AND IT IS NOT IN THE BODY.**
   C49 + o@else->w is 1130 / 90, and + case 2's `t' -> `b3' on top of that
   is 1130 / 68 -- a whole separate basin, better than the 48-row body and
   WORSE than 45.  Its defect is structural: renaming the else branch's `o'
   to `w' makes `w' MULTI-BLOCK, so `w' leaves `local_alloc', and in the
   target `w' IS a case-0 local ($s1 = {r, w, case-6 q} is one REGISTER
   shared by disjoint ranges, not one allocno).  The 45-row body leaves `w'
   alone, which is why it beats that basin.  Recorded so nobody re-walks it.

   ### C52 + C53 -- F1 IS CLOSED, AND THE LEVER IS THE INDEXED CAST.
   ### 45 -> 38, AND AGAIN NEITHER HALF WORKS ALONE.

   C52  move `w = D_80083780;' DOWN in case 0, to immediately after
        `b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);' -- below
        BOTH of the first trig pair's calls.  **ALONE: 1131 / 44**, one
        word LONG.
   C53  spell case 0's `p + 0x28' STORE as an INDEXED CAST:
            *((s16 *)p + 0x14) = *(u16 *)(p + 0x28) + (...);
        **ALONE on the 45-row body: 1129 / 43**, one word SHORT.
   TOGETHER: **1130 / 38.**  The two halves are off by a word in OPPOSITE
   directions and each is a regression; the pair is six rows and
   word-exact.

   WHY C52 WORKS, AND IT CONTRADICTS WHAT THE F1 SECTION BELOW SAYS.  That
   section concluded "no statement position splits the `%hi'/`%lo' pair
   across the two calls".  It does.  All eight legal positions for
   `w = D_80083780;' in case 0 (`w's first use is the `p + 0x28' store):
       as written (first)                           1130 / 45
       after `s++;' / after `s--;'                  1130 / 45, 45
       after `b3 = func_80064584(...);'             1131 / 47
       after `b = func_80064584(... - 0x400);'      1131 / 44   <-- C52
       after `b++;' / `b--;' / last                 1131 / 44, 44, 44
   At C52's position words 66..79 are `=' THROUGHOUT and case 0's second
   trig pair (words 90..104) too.  **The old conclusion was taken before
   C49/C50/C51 moved the allocation -- it is the fourth stale negative this
   park has seen flip, and the third that flipped only in a pair.**

   WHY C53 WORKS -- AND THIS IS THE REUSABLE RESULT OF THE WHOLE VISIT.
   `expr.c:5332-5350' sets `MEM_IN_STRUCT_P' **WHERE THE CAST SITS.**  So
       *(s16 *)(p + 0x28)      -- cast on the SUM   -> flag NOT set
       *((s16 *)p + 0x14)      -- cast on `p', then INDEXED -> flag SET
   are the same lvalue with the flag the other way round.  `true_dependence'
   (sched.c:835-862) DISCARDS a conflict when the store is flagged, has a
   varying address and is not QImode while the load is a non-struct scalar
   with a NON-varying address -- which is exactly
   `lw %lo(D_800E3D7C)($s2)'.  So flagging the `p + 0x28' store frees that
   load to be hoisted ABOVE it, into the store's delay, and the surplus
   `nop' disappears.  Read off the two streams at C52's position:
       without C53: ... sh $v0,0x28($s4) / lw $v0,%lo / nop / lh 0x2A
       with C53:    ... lw $a0,%lo / addu / sh $v0,0x28($s4) / lh 0x2A
       target:      ... lw $a0,%lo / addu / sh $v0,0x28($s4) / lh 0x2A
   **IT IS A ONE-SITE FACT, NOT A HOUSE STYLE, AND THE WRONG SITE IS
   CATASTROPHIC.**  The same respelling measured at the neighbouring stores
   on the 38-row body:
       the `p + 0x2A' STORE  -> `*((s16 *)p + 0x15)'       1130 /  96
       the `p + 0x2A' LOAD   -> `*((u16 *)p + 0x15)'       1130 /  38 (inert)
       both 0x2A sides                                     1130 /  96
       the `p + 0x2C' store / load / both                  1130 / 38, 38, 38
       0x2A store + 0x2C store                             1130 /  96
       all four                                            1130 /  96
   -- a 58-row regression one halfword away.  C48 is the same lever in the
   OTHER direction (clearing the flag on three `v->unk_NN' stores), so this
   park now has `MEM_IN_STRUCT_P' paying BOTH WAYS, at two sites, in one
   function.  Neither direction is a default; measure the occurrence.

   ### EVERY SWEEP RE-RUN -- ON THE 45-ROW BODY AND THEN ON THE 38-ROW
   ### BODY.  ALL OF THEM EMPTY.  (Where only one figure is given it was
   ### taken on the 45-row body and C52/C53 have moved the allocation
   ### since, so it is a negative SCOPED TO THAT BODY in the usual sense.)

     widthsweep   `no width change helps'.
     partsweep    `no partition helps'.  It now sees five same-value groups
                  (`D_80083780' over {w, w2, w3, w5}, `*(u16 *)(p + 0x38)'
                  and `*(s16 *)(p + 0x38)' each over {b3, t},
                  `*(u16 *)(p + 0x2C) - 0x50' over {b, t} and
                  `(u8 *)D_800814A8' over {o, q2}) because C50/C51 gave it
                  more to look at, and still nothing.
     stmtsweep    **`no safe move helps'** -- and note that the PERENNIAL
                  INVALID FIND IS GONE.  On the 175/89/48-row bodies its
                  only find was `w = D_80083780;' moved -5 lines into the
                  unreachable gap between `switch (...) {' and `case 0:'
                  (173, then 87, then 46 -- it tracked the honest base for
                  three visits).  On this body it proposes nothing.
     refsweep     the 45-row run was STOPPED, not completed, when C52/C53
                  superseded that body -- do NOT read it as a clean sweep.
                  Nor was the 38-row run completed; see the block below.
     devsweep     NOT RUN, on purpose: nine of its ten finds on this park
                  have been uninitialised reads and the tenth became a
                  four-row liability (C44).
     the site-group merge/split sweep, rebuilt from this header's own recipe
                  (a full round, ~250 cells, ~30 s on the standalone):
                  **returns the base at 45.**  It is the sweep that found
                  C50 and C51 on other bodies, and it is exhausted here.
     the `MEM_IN_STRUCT_P' spelling sweep (NEW -- see "THREE SWEEPS
                  tools/decomp DOES NOT HAVE") at three granularities over
                  every line of the body carrying a `x->unk_NN' reference:
                  182 cells, **177 of them exactly 45 and 5 at 47**.  The
                  lever that bought C48 is exhausted at its one site.
     the triple-site PRODUCT sweep (NEW): all six `v->unk_NN +=' triple
                  sites x 6 permutations x 2 spellings = 72 cells.  Nothing
                  anywhere beats 45; case 3/4's own `048 nonstruct' IS the
                  base and case 5's `048'/`408'/`480' are exactly inert.
     the two `combine_regs' ties (words 954/955 and 1053/1054) -- the
                  previous header's own remaining idea, "a FRESH multi-block
                  local plus a real second-block reference".  **Measured on
                  the 48-row body, and every cell INERT:**
                    tail `* 4', fresh `zz' holding the 0x16 read         48
                    ... + `zz++; zz--;' in the `if ((t3 & 0xFF) >= 0x81)'
                        arm / in the `else' arm / in BOTH arms       48/48/48
                    ... + the pair BEFORE the use (reg_n_sets == 3)      48
                    fresh `zz' holding the SHIFTED value, 1 set / 3 sets
                                                                     48/48
                    follower `* 10', the same two                     48/48
                  **AND THE `if'/`else' CELLS ARE INERT FOR A REASON THIS
                  PARK ALREADY WROTE DOWN:** `zz's last use is the `* 4',
                  which is ABOVE the `if', so a pair in either arm sits
                  after the last use, is dead code, and is deleted before
                  `flow' counts it -- exactly the rule recorded for `o' in
                  the else branch.  A second-block reference has to be
                  BEFORE the use and there is no block boundary there.
     hoisting case 3/4's `v->unk_14' read into a local, on the 48-row body:
                  5 positions x 6 names x both spellings = 60 cells.  Every
                  1130-word cell is EXACTLY 48; `t' costs a word at every
                  position (1131/98) and `n2'/`dv' cost two (1132/70..73).
     `volatile' at case 3/4's 0x14 read: 60 with C40's order, 62 with the
                  natural one.  The brief's `output_dependence'
                  volatile-group idiom is the WRONG lever at this site,
                  because the target's own stream does NOT keep those nine
                  insns in source order.
     **THE CLAMP-TEMP PRODUCT SWEEP, 729 CELLS, AND IT IS EMPTY.**  The
                  0x38 clamp appears in THREE arms (case 1, case 2, case 6)
                  and C50 renamed only case 2's copy, so the obvious
                  suspicion is that the three should agree.  All 729
                  products of {t, b, b2, b3, b4, e, t3, i, a FRESH local}
                  over the three arms were measured.  **Nothing is below
                  45**, and the base configuration -- case 1 `t', case 2
                  `b3', case 6 `t' -- is one of only four cells at 45 (the
                  other three just swap case 6's `t' for a fresh local,
                  which is inert, and case 1's likewise).
                  **AND THE ASYMMETRY IS LOAD-BEARING, NOT AN ACCIDENT:**
                  the MIRROR of C50 -- case 1 `b3', case 2 `t' -- is 47, two
                  rows WORSE, as is every cell that puts `b3' in case 1
                  instead of case 2.  `b4' in case 2 is 51.  So "make the
                  three copies agree" is measured and wrong; the next visit
                  should not spend a budget on it.
     **AND IT IS NOT A TWO-SETS PROBLEM EITHER, WHICH IS THE OBVIOUS
                  GUESS AFTER C49.**  Case 1's clamp `t' has TWO
                  assignments (`t = *(u16 *)(p + 0x38);' and
                  `t = *(s16 *)(p + 0x38);'), so the C49 lesson says give
                  each its own name.  Measured: first set alone to a fresh
                  local 45, second set alone 45, BOTH 45 -- and the stream
                  is UNCHANGED, not merely the score: `lhu $s0, 0x38($s4)'
                  at word 297 and `lh $s0, 0x38($s4)' at 324 survive both
                  splits, so BOTH fresh names still get $s0.
                  **SO THE SHARP QUESTION FOR THE NEXT VISIT IS A
                  `global.c' ONE, NOT A `local-alloc.c' ONE:** that
                  quantity is a global allocno either way (it is live in
                  the ternary's condition and both arms, three basic
                  blocks), it crosses NO call in case 1, and it does not
                  overlap the pseudo that holds `$v1' at words 312..321 --
                  and `find_reg' still gives it $s0 where the target has
                  $v1.  Read `find_reg's pass-0 `regs_someone_prefers' skip
                  and that allocno's own `.greg' conflict line; everything
                  this park has derived so far has been `allocno_compare'
                  and `local-alloc.c', and this one is neither.
     the two 2-row `addu' operand-order rows (words 64/65 and 259/260, the
                  `*(u8 **)(D_800E3D18 + (... & 0x1C))' index feeding
                  func_8003DE58 in case 0 and in case 1's tail).  Ours emits
                  `addu $v1, $v1, $v0' / `lw $a0, 0x0($v1)' where the target
                  has `addu $v0, $v0, $v1' / `lw $a0, 0x0($v0)' -- the SAME
                  two insns with the output tied to the other input, which
                  is `combine_regs' choosing a different operand.  Measured
                  and ALL INERT OR WORSE:
                      writing the sum as `index + D_800E3D18' (legal C,
                        `int + pointer') at the case-0 site / at the case-1
                        tail site / at BOTH                       45/45/45
                      the index through a FRESH `s32'                  45
                      the index through `i' / `e'                   46/46
                      the index through `t3' / `b2'                 50/50
                      the whole address through a FRESH `u8 *'          49
                  gcc canonicalises the commutative operands, so the source
                  order of a `+' does not reach this at all.  If these two
                  rows matter, the lever is on the OTHER input's quantity,
                  not on the expression.

   ### AND ON THE 38-ROW BODY SPECIFICALLY -- ALL RUN *SERIALLY*, ONE
   ### PROCESS AT A TIME, WITH NO `--jobs' ANYWHERE.
   ### `--jobs' is a `permrun' flag.  **`widthsweep' REFUSES it and then
   ### sweeps NOTHING, which inside a five-tool loop reads exactly like a
   ### sweep that ran and found nothing**, and the other four do not
   ### validate flags at all, so an unknown flag is ignored or mis-parsed
   ### into the positional list.  Separately, two CONCURRENT sweeps were
   ### measured silently dropping ~6% of their candidates (71 of the first
   ### 1200) where a serial run dropped 0 in 15576 -- and the failure is a
   ### MISSING number that still prints a verdict.  So: serial, and the two
   ### sweeps that are mine COUNT AND PRINT their missing measurements.

     widthsweep   exit 0, `no width change helps'.
     partsweep    exit 0, `no partition helps'.  FIVE same-value groups now
                  -- `D_80083780' over {w, w2, w3, w5},
                  `*(u16 *)(p + 0x38)' and `*(s16 *)(p + 0x38)' each over
                  {b3, t}, `*(u16 *)(p + 0x2C) - 0x50' over {b, t}, and
                  `(u8 *)D_800814A8' over {o, q2}.  C50/C51 gave it more to
                  look at and it still finds nothing.
     stmtsweep    exit 0, `no safe move helps', and **THE PERENNIAL INVALID
                  FIND IS GONE.**  On the 175-, 89- and 48-row bodies its
                  only find was `w = D_80083780;' moved -5 lines into the
                  UNREACHABLE gap between `switch (...) {' and `case 0:'
                  (173, then 87, then 46 -- it tracked the honest base for
                  three visits).  On this body it proposes nothing.  Note it
                  sees only EIGHT movable assignments here, which is why the
                  single-statement position sweep is a separate tool.
     the indexed-cast sweep (mine, NEW -- see "FOUR SWEEPS tools/decomp
                  DOES NOT HAVE"): **COMPLETED on this body.**  339 cells
                  over every `*(T *)(E + 0xN)' in the body, one occurrence
                  at a time and then whole lines, run with nothing else
                  measuring; best 38 = the base.  C53 is the only cell in
                  it that ever paid and it paid only with C52, so the lever
                  that produced two of this visit's six changes is
                  exhausted in BOTH directions here.  **Caveat: that run
                  was made before the script counted MISSING cells, so read
                  its emptiness as "no cell beat the base among the 339
                  that measured", not as "339 of 339 measured".**  The
                  script counts them now.

   ### FOUR THINGS WERE *NOT* RUN TO COMPLETION ON THE 38-ROW BODY.  SAYING
   ### SO IS THE POINT -- AN UNFINISHED SWEEP MUST NOT READ AS AN EMPTY ONE.

     refsweep     **STARTED AND STOPPED.**  It confirmed the standalone
                  (`standalone agrees (38 rows, 1130 words)'), printed
                  `base 38 rows, 1130/1130 words' and `25 name(s), 9222
                  candidate insertion point(s)', and was killed by PID part
                  way through when this visit ran out of time.  It printed
                  no improvement before then, but **9222 points were not
                  covered and this is NOT a clean sweep.**  (The 45-row run
                  was stopped the same way, when C52/C53 superseded that
                  body.)  **RUN THIS FIRST NEXT VISIT:** refsweep is the
                  tool that found C21, C23's position, C41 and C47, it is
                  the only one of the five never completed on this body,
                  and `--rounds 1' over 9222 points is about twenty minutes.
     the site-group merge/split sweep (mine)  -- queued behind refsweep and
                  never started on the 38-row body.  It DID return the base
                  on the 45-row body (a full round, ~250 cells), and C50 and
                  C51 both came out of it on other bodies, so it is worth
                  re-running here.
     the single-statement position sweep (mine)  -- written
                  (`possweep.py': every single-line statement moved -4..+4
                  lines, brace-depth crossings refused, MISSING cells
                  counted and printed) and never started.  **This is the
                  axis stmtsweep does not cover** -- stmtsweep sees EIGHT
                  movable assignments on this body -- and C52, which closed
                  F1, is exactly a single-statement move that stmtsweep
                  cannot propose.  So this one is not a formality.
     devsweep    deliberately not run: nine of its ten finds on this park
                  have been uninitialised reads and the tenth became a
                  four-row liability (C44).

   ### THE GRANULARITY OF EVERY SWEEP ABOVE, STATED, BECAUSE A GROUP
   ### NEGATIVE IS NOT A NEGATIVE FOR ITS PARTS

   A rejected MULTI-statement change says nothing about its single-move
   subsets, so here is exactly what each axis was measured at:

     the `+=' reorder        ALL SIX PERMUTATIONS of the three adjacent
                             statements, at all six triple sites, crossed
                             with both spellings.  Six permutations is the
                             COMPLETE group on three statements, so there is
                             no unmeasured subset here.
     `MEM_IN_STRUCT_P'       per LINE, per contiguous RUN, per REGION and
       (clearing the flag)   whole-body -- i.e. the group cells AND all of
                             their singleton subsets.
     the indexed cast        per OCCURRENCE and then per LINE.
       (setting the flag)
     `w = D_80083780;'       a SINGLE statement, all eight legal positions.
     widthsweep/partsweep/   single changes by construction.
       refsweep/stmtsweep
     the merge/split sweep   per (NAME, ARM) SITE GROUP, which is the
                             granularity this header recommends and which is
                             a def-use CLUSTER in every arm of this switch.
                             **THE FINER CUT IS NOT MEASURED AND SHOULD NOT
                             BE SWEPT BLIND:** below an arm the right unit is
                             the DEF-USE CHAIN, not the occurrence, because
                             renaming ONE occurrence of a name breaks the
                             chain and changes the program -- case 5's `o'
                             alone holds two values (`(u8 *)D_800814A8' and
                             the loop's `*(u8 **)(o + 0x5C) + 0x20'), and a
                             per-occurrence sweep would propose cutting
                             between them.  That is the same defect class as
                             devsweep's uninitialised conditions and
                             stmtsweep's unreachable move.  A per-chain sweep
                             needs a dataflow model; it would be the fifth
                             sweep this park wants and nobody has built it.
     the single-statement    **NOT RUN ON THIS BODY until the line at the end
       position sweep        of this block.**  stmtsweep sees only EIGHT
                             movable assignments here; the park's own
                             ~2000-cell position sweep was run on the 61-row
                             body and is a negative scoped to it.

   ### THE SECOND VISIT'S STATE, SUPERSEDED BY THE BLOCK ABOVE.  Every
   ### figure below it is still correct FOR THE BODY IT WAS MEASURED ON --
   ### which is no longer the body in this file.  C40 in particular is
   ### UNDONE by C48; its table is still the right table for the
   ### `v->unk_NN' spelling.

   STATE 2026-12-01 (second visit of the day): WORD-EXACT AT 1130 / 1130
   WITH 60 ALIGNED ROWS.  Reproduced from a PRISTINE splice of committed
   csrc: `parksplice.py func_s62_80024DAC <copy>' prints
   "1130 words, 60 aligned differences"; `ovlverify' reads 1130/1130.
   `parkcheck.py': 10 parks checked, 0 bad.  clang-format: no replacements.
   **AND EVERY SWEEP IS EXHAUSTED ON THIS BODY** -- refsweep ran to
   completion and its only device is already in the body, devsweep's only
   find is undefined behaviour, and widthsweep, partsweep, stmtsweep, the
   site-group merge/split sweep and the +/-4 position sweep all return the
   base.  See "EVERY SWEEP RE-RUN ON THE FINAL BODY".
   The `jal' pairing over all 44 calls is FLAT (zero delta in every region),
   and **THE OPCODE HISTOGRAM IS EMPTY** -- candidate minus target, with
   `li' folded into `addiu' and `move' into `addu', every mnemonic class is
   zero.  The instruction STREAM is the target's stream, mnemonic for
   mnemonic; what is left is **32 register substitutions and 29 pure
   POSITION shifts**, in exactly two clusters.  (At 104 rows the histogram
   was `lh -1 / lhu +2 / nop -3 / sll +1 / sra +1'; C34 closed the
   `lh'/`sll'/`sra' fault and C37 the `lhu'/`nop' one -- see "THE LAST
   OPCODE FACT" and C37, both SOLVED.)
   Everything else is register allocation.
   The GLOBAL callee-saved allocation is the target's: $s0 = {o},
   $s1 = {q, r}, $s2 = {b}, $s3 = {m}, $s4 = p, $s5 = v, $s6 = s, eight
   saves (ra + $s0..$s6), against the target's $s0 = {o, case-0 e},
   $s1 = {r, w, case-6 q}, $s2 = {b, %hi}, $s3 = {m}, $s4/$s5/$s6 = p/v/s.
   What is left is `local_alloc' and sched2, not `allocno_compare'.

   **THE PARK'S NAMED AXIS IS CLOSED.**  The previous header's one-sentence
   job -- "`v' IS IN $s2 AND BELONGS IN $s5, AND THAT ONE SWAP IS 126 OF THE
   280 ROWS" -- is done.  All three parameters are now in the target's
   registers and four temps sit in $s0..$s3 ahead of them, which is the
   target's shape:
       target: $s4 = p   $s5 = v   $s6 = s   + four temps in $s0..$s3
       here:   $s4 = p   $s5 = v   $s6 = s   + o/q/b/m in $s0/$s1/$s2/$s3
   The 126-row `s2 -> s5' substitution is gone, and so is every big one:
   the whole substitution histogram at 61 rows is
       v1 -> v0 6   s1 -> s2 5   v0 -> s2 4   a0 -> v0 2   v0 -> a0 1
       s0 -> s1 1   v1 -> s0 1   v0 -> v1 1   (11 more are mixed rows)
   -- no single substitution is worth more than SIX rows, and the three
   `s'-register ones are the single three-way rotation described in
   "WHAT IS LEFT".

   ### THE METHOD THAT DID IT: THE ALLOCNO ORDER IS ARITHMETIC, AND BOTH OF
   ### ITS INPUTS ARE PRINTED.  DO THIS FIRST ON ANY REGISTER RESIDUE.

   `allocno_compare' (global.c:587) is exactly

       pri = (double)(floor_log2(allocno_n_refs[a]) * allocno_n_refs[a])
             / allocno_live_length[a] * 10000 * allocno_size[a]

   and both inputs are in the **`.lreg' dump**, whose first section is
   `dump_flow_info()' run AFTER `local_alloc':

       Register 80 used 172 times across 1968 insns; ...

   -> `allocno_n_refs[80] = 172', `allocno_live_length[80] = 1968'.
   **AND SCOPE THE PARSE TO THE FUNCTION'S OWN `;; Function' SECTION.**  A
   unit holds many definitions and `.lreg'/`.greg' carry one section each,
   so a whole-file read answers from the wrong function -- which is what
   made this formula look non-monotonic on a sibling park.  Every figure in
   this header was read from an `onefunc.py' STANDALONE, where
   `grep -c ';; Function'' is 1 in both dumps, so the scoping is automatic;
   if you read the real unit instead, cut the section first.  The divide is
   a double and the `* 10000 * allocno_size' comes after it (so the result
   TRUNCATES to int -- p is 6165, not 6166), and the tie-break is the
   allocno INDEX, so a tie cannot be inverted by any spelling.
   Sorting the `.greg' allocno list by that key reproduced
   `;; 38 regs to allocate: ...' **POSITION FOR POSITION, on all 38
   allocnos, on five different bodies of this function.**  So "which
   register will `v' get" is a calculation, not a sweep.

   **USE `.lreg', NOT `.flow'.**  `.flow' prints the same sentences with
   PRE-sched1, PRE-doubling numbers and they predict the WRONG ORDER here:
   .flow has p 172/1308 and v 137/1217 (p ahead of v), .lreg has p 172/1968
   and v 137/912 (v ahead of p, which is what the compiler did).  `.flow' is
   the trap; `.lreg' is the answer.

   ### THE OLD HEADER'S REG_EQUIV CLAIM WAS WRONG, AND THE CORRECTION IS THE
   ### WHOLE LANDING.

   It said: "all three parameters are pointers, so `nominal_mode ==
   passed_mode', each carries the `REG_EQUIV' note and each is priced at
   DOUBLE live length (local-alloc.c:1101-1105) -- the denominators are equal
   and the ORDER AMONG p/v/s IS PURELY REFERENCE COUNTS."
   All three DO carry the note (`.lreg' insns 4/6/8 each have
   `REG_EQUIV (mem:SI (reg $0))' / `+4' / `+8'), but `update_equiv_regs'
   does `continue' at **local-alloc.c:1042 on `reg_n_sets[regno] != 1'**,
   long before the `reg_live_length[regno] *= 2' at :1101.
   **A CANCELLED `x++; x--;' PAIR IS TWO EXTRA SETS, SO IT TAKES THE
   DOUBLING AWAY.**  On the 280-row body:
       p  172 refs / 1968 len  -- no pair, doubled      -> pri  6117
       v  137 refs /  912 len  -- two pairs, NOT doubled -> pri 10515
       s   46 refs /  958 len  -- two pairs, NOT doubled -> pri  2401
   so the park's own two load-bearing `v++; v--;' pairs were what put `v'
   ahead of `p' and into $s2.  The denominators were NOT equal, and the
   order was not "purely reference counts".
   **A pair on a parameter is worth ~2x on the DENOMINATOR; no reference
   count reaches that.**  Nothing in the refs direction could have fixed it:
   to drop v below p at the undoubled length of 912 needs refs <= 92 against
   the 137 it has.

   ### C21/C22 + C23 -- THE PAIRED CHANGE.  NEITHER HALF HELPS ALONE.

   C22  DROP BOTH `v++; v--;' pairs (case 0's, and case 3/4's -- the park
        called the latter "worth 173 rows" and "load-bearing").  That
        restores v's doubling: 129 refs / 1820 len -> pri 4961, below p's
        6130 and above s's.  **ALONE: 1131 / 345**, a 65-row regression AND
        one word long, because with `v' out of the way only THREE temps
        outrank `p', so p slides to $s3 and v/s follow.
   C23  ADD `q++; q--;' inside case 5's loop, immediately before
        `*(u16 *)(q + 0x1E) |= 0x2000;'.  q goes 14 refs -> 16, which crosses
        the `floor_log2' step from 3 to 4, so pri 5060 -> 10491 and q becomes
        the FOURTH temp ahead of p.  **ALONE on the 280-row body it is
        1130 / 451 -- a 171-row regression.**
   TOGETHER: **1131 / 178**, with o -> $s0, c -> $s1, q -> $s2, m -> $s3,
   p -> $s4, v -> $s5, s -> $s6.  The pair is worth 102 rows and each half
   is negative.  The arithmetic above is what predicted it; no sweep in
   tools/decomp proposes two changes at once.
   PLACEMENT OF C23 IS THE WHOLE VALUE -- the same pair measured at five
   sites in the same loop/arm:
       before `*(u16 *)(q + 0x1E) |= 0x2000;'   (case 5, in the loop)  178
       before `*(s16 *)(q + 0xA6) = ... - 1;'   (case 1 tail)      1132/198
       after  `q = c - 0x20;' (before the 0x2000 test, case 5)     1131/345
       after  `q = *(u8 **)(p + 0x9C) - 0x20;'  (case 6)           1131/345
       before `*(u16 *)(q + 0x1E) |= 0x2000;'   (case 6)           1131/353
   The in-loop site wins because `reg_n_refs[regno] += loop_depth'
   (flow.c:2122) and `loop_depth' is 2 inside one loop, so an in-loop pair is
   EIGHT references, not four.

   ### C21 -- THE WORD, AND WHY IT IS AN `s' PAIR AT A `v' SITE.

   C22 costs the word C14 used to buy (F1: case 0's D_80083780 `lui'/`addiu'
   pair).  refsweep round 0 on the 1131/178 body found the replacement:
   **`s++; s--;' at exactly the position C14's `v++; v--;' occupied** --
   immediately before case 0's first `b = func_80064584(...)'.  1130 / 175.
   `s' is a parameter, so the device is definitely-assigned and safe; it
   takes s from 46 refs to 50 and leaves s last in the order (pri 2612).
   HOW THE WORD WORKS, read off the two streams: the extra word is a `lui'
   in region 1 (between jal#0 and jal#1), and the fix is not scheduling but
   a REGISTER -- the `lw %lo(D_800E3D7C)' feeding `lh 0x2A' must land in a
   register OTHER than the HIGH's, or sched2 cannot slot the HIGH into that
   load's delay.  Measured both ways:
       without C21: lw $v0 / nop / lh $a0,0x2A($v0) / lui $v0 / jal
                    / addiu(slot)      -- the `lui' is a real word
       with C21:    lw $v1 / lui $v0 / lh $a0,0x2A($v1) / jal
                    / addiu(slot)      -- the `lui' is in the load delay
   The target does neither: it has `lw $v0 / nop / lh' and puts
   `lui $s1, %hi(D_80083780)' in jal#1's DELAY SLOT with
   `addiu $s1, $s1, %lo' after jal#2.  Both shapes are 1130 words; ours
   spends two free slots where the target spends one slot and one word.
   See the F1 section below -- correct about the MECHANISM, wrong about
   the conclusion (C52 closes F1 with a statement move).

   ### CROSS-VALUE MERGES AND SPLITS: 67 ROWS, AND THE SEARCH IS NOW DONE
   ### BY SCRIPT.  THIS IS WHERE EVERYTHING AFTER 175 CAME FROM.

   `partsweep' groups by the EXPRESSION ASSIGNED, so it cannot see any of
   this.  The search that works is mechanical anyway: enumerate the
   (local, ARM) SITE GROUPS and rename each group to each other local of the
   same kind, measure all of them on the onefunc standalone at ~0.12 s a
   cell, then hand-check the live ranges of the WINNERS ONLY.  A full pass is
   about 12 pointer groups x 6 targets plus 27 integer groups x 6 targets =
   ~240 measurements, i.e. half a minute.  Two scripts did it; re-derive the
   line numbers per body (they move) and re-run after EVERY change, because
   this axis kept paying as the allocation moved:
       175 -> 134  `o' -> `q' at case 5's THREE sites only
       134 -> 131  `c' -> `g' everywhere (case 5's cursor; `c' disappears)
       131 -> 129  `g' -> `o' at case 5's nine sites (so case 5's cursor
                   shares a name with the else-branch node pointer)
       125 -> 119  `b' -> `t' at case 3/4's SIX sites (w4[0x24]/w4[0x25])
       119 -> 115  `n2' -> `n' at case 2's tail TWO sites
       115 -> 111  `t' -> `e' at the shared tail's FIVE sites  (+ with the
                   line above; each alone is 115, together 111)
       111 -> 109  `e' -> `n2' at case 6's TWO sites
       109 -> 108  `n2' -> `t' at the shared tail's THREE sites
       108 -> 104  case 5's `b' SPLIT OUT to a FRESH local `b2' -- not a
                   merge at all, a brand-new name for one arm's use of a
                   name six arms share
       127 -> 101  case 0's `t' split out to a FRESH local `t2' (on top of
                   C34, which is itself a 23-row regression)
       101 -> 100  case 1's `q' split out to a FRESH local `q2'
        84 ->  81  the shared tail's `t' split out to a FRESH local `t3'
        76 ->  69  case 1's tail `w' split out to a FRESH local `w5'
   **THE WHOLE-NAME MERGE IS USUALLY THE WRONG GRANULARITY.**  `o' -> `q'
   at ALL thirteen `o' sites is 152; at case 5's three sites only it is
   **134**.  Split every find.
   **AND THE FRESH-LOCAL SPLIT IS A THIRD MOVE, NOT A VARIANT OF THE OTHER
   TWO, AND ITS SPACE IS NOW MEASURED EMPTY SO DO NOT RE-SWEEP IT BLIND.**
   On the 104-row body all 34 site groups were measured with a brand-new
   local and **case 5's `b' was the only one that was not inert**:
       case 5's `b'   **104** (LANDED as C33, from a 108 base)
       case 6's `b'    427     case 2's `b' 156     case 1's `b' 156
       every other group: exactly 104 -- g@case2, o@case5, o@else, q@case1,
       q@case5a, q@case5b, q@case6, w@case0, w@case1, i@top, b@case0,
       b@c6tail, e@case5, e@tail, t@case0, t@case1, t@case2, t@c34,
       t@case6, t@tail2, n@(all nine arms), n2@case6, dv@case0.
   **BUT THAT NEGATIVE DID NOT SURVIVE C34.**  On the 127-row body the
   fresh split of case 0's `t' is 127 -> 101 (C35), and on the 101-row body
   case 1's `q' is 101 -> 100 (C36) -- and BOTH measured exactly inert on
   the 104-row body.  C35 ALONE on the 104-row body is 104; C34 ALONE is
   127; together 101.  That is the second paired change in this park, found
   by re-running the same sweep after a change that was itself a
   regression.  The three sites where a fresh name paid all have the same
   shape: one arm's short-lived use of a name that is long-lived elsewhere.
   **AND MERGING AND SPLITTING BOTH PAY, IN THE SAME FUNCTION.**  Several of
   the rows above are SPLITS of merges this park had already landed:
   `b' -> `t' at case 3/4 splits C15, and `n2'/`t'/`e' at the tail and case 6
   re-cut C17's and C5's groups.  Neither direction is a default; measure.
   **A MERGE RAISES PRIORITY AND A SPLIT LOWERS IT**, because refs add
   linearly while `floor_log2' steps, so `pri' of a merged allocno is
   usually ABOVE both parts.  That is the lever to reason with.

   ### MEASURED AND REJECTED (each figure is scoped to the body it was
   ### measured on, which is stated; the row count moved from 280 to 61
   ### during this visit and several negatives flipped on the way)

   ILLEGAL, A NEW TRAP, AND A MECHANICAL SWEEP WILL PROPOSE IT: a merge
   between two pointers of DIFFERENT POINTEE TYPE changes pointer
   arithmetic, because `+ 0x2' scales by the pointee size.
   `w@case1 -> m' (a `u8 *' value into the `UnkVec *' local) measured
   **98 rows / 1130 words** on the 100-row body and is a different program:
   `m = D_80083780;' is an incompatible assignment and `*(u16 *)(m + 0x2)'
   indexes by `sizeof(UnkVec)'.  Any merge sweep must require the DECLARED
   TYPE STRING to match, not just "both are pointers".  The 98 is not a
   result.

   ILLEGAL, recorded only so nobody re-finds it: `o' -> `c' at all sites,
   1130 / **137** at the time -- it overwrites case 5's list cursor
   (`c = *(u8 **)(c - 0x14);' then `c = *(u8 **)(c + 0x5C) + 0x20;' walks
   from the wrong node).  DO NOT LAND.  Same for any merge that puts the
   `*(u8 **)(x - 0x14)' value into the cursor's name.

   UNDOING C11 (case 0's trig temp split back out of `b') -- measured again
   on the 129-row body because the old table's +6 was taken on a different
   allocation.  It is MUCH worse now, every spelling:
       case-0 b -> e    1128 / 484      case-0 b -> n    1130 / 481
       case-0 b -> i    1128 / 484      case-0 b -> dv   1130 / 481
       case-0 b -> t    1126 / 213      case-0 b -> n2   1130 / 481
   C11 STAYS.  (The target does read as if that value were a separate
   allocno in $s0 -- `addu $s0, $v0, $zero' at 80024EDC -- so this is a
   place where the obvious reading of the listing is NOT the spelling.)

   Hoisting case 5's `g =' / `c =' out of the `if' to the top of case 5 (to
   lengthen the cursor's live range legally): **1132 / 477**.  The load
   becomes unconditional, so it costs two words.

   Lowering `o' by extending its live range in the else branch -- the thing
   devsweep's UB find is really doing -- is UNREACHABLE: a cancelled pair
   placed after `o's last use is DEAD CODE and is deleted before `flow'
   counts it, so the refs and live length in `.lreg' come back UNCHANGED
   (19/37) and the measurement is exactly inert.  Confirmed at six positions
   (before each of the last six statements of the else branch), and also with
   an instruction-free asm tie `__asm__("" : "=r"(o) : "0"(o))' at three of
   them -- **all nine measured 175 against a 175 base.**  A reference device
   only counts where the value is still live.

   **THE `v->unk_NN +=' TRIPLE APPEARS AT SIX SITES AND ONLY CASE 3/4's
   ORDER MATTERS.**  All five permutations measured at every other site on
   the 87-row body:
       case 1 (line 323):   021 100  102  94  120 102  201 108  210 107
       case 2 (line 373):   021  95  102  94  120 103  201  98  210 103
       case 5 (line 439):   021  97  102  87  120  87  201 1127w  210 1127w
       case 6 if (594):     021  98  102  94  120 104  201  98  210 103
       case 6 end (605):    021  96  102  94  120 103  201  99  210 103
   -- nothing better than the 87 base, case 5's two best are exactly inert,
   and case 5's `201'/`210' lose THREE words.  C40 is a one-site fact, not a
   house style; do not propagate it.

   Shared-tail position probes on the 91-row body:
       `t = s->unk_0C[0] + 8;' moved up one statement           91 (inert)
       ... moved above `e += (0x2000 - e) >> 2;'                 91 (inert)
       ... moved above `s->unk_16 = ...' / the `s++; s--;' pair  1131 / 152
       the three `s->unk_1C/0x20/0x1E = e' stores moved below
           the `if ((u32)(t & 0xFF) >= 0x81)'                    1131 /  97
   The target has `lbu $v1, 0xC($s6)' at 80025C90 -- seven insns EARLIER
   than the 91-row body -- and the `sh $a0, 0x1C/0x20($s6)' pair at
   80025CC0/C4, four insns LATER.  C42 closed the `lbu' half; the `sh' pair
   is the tail's remaining position rows and no statement order reaches it.

   Case 0's `p + 0x2C' statement re-spellings on the 61-row body (trying to
   reach the target's `lh' reload a different way than C34):
       `*(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88)
                             + (*(u16 *)(p + 0x2C) - 0x50);'  1132 / 63
       `t2 = *(u16 *)(D_800E3D7C + 0x88); ... + *(u16 *)(p + 0x2C) - 0x50'
                                                              1131 / 66
       `t2 = *(u16 *)(p + 0x2C); ... + t2 - 0x50'              1130 / 62
       `t2 = *(u16 *)(D_800E3D7C + 0x88) - 0x50; ... + t2'     1131 / 64
   -- none beats 61.

   Case 3/4 probes on the 61-row body: trig results through a local
   (`b2 = func_80064584(...); v->unk_0C = b2 << 8;' and the same for 0x10)
   61, i.e. INERT; `*(s16 *)((u8 *)v + 0x16) = 0x16;' moved to first 65 and
   above the three `+=' 63.

   Statement-position probes around case 0's division (where the target
   re-reads `*(s16 *)(p + 0x2C)' and we sign-extend the register):
       `dv = 0x10; *(s16 *)(p + 0x34) = dv;' moved below `t = ...'      108
       `t = ...' moved above the two dv statements                      108
       dv statements moved between the 0x2C store and the read     127-131
       dv statements moved after the division                           110
       `*(s16 *)(p + 0x30) = ... + 1;' moved before the 0x2C store 1129/118
       `*(s16 *)(p + 0x30) = ... + 1;' moved between store and read 1129/142
   The 131 was measured on the 108-row body and the 127 on the 104-row body;
   that one IS the `lh' reload and became C34 once C35 paid for it.  The two
   `p + 0x30' rows lose a word -- reject.  This table was written when it
   read "nothing reaches the target's `lh' reload", which was true of the
   row count and false of the stream.

   Whole-name integer merges, all INERT or worse at their time of measuring:
   `dv' -> `n2' 111, `n@c34' -> `dv'/`n2' 108, `i' -> `t' 1130/193,
   `i' -> `b' 180, `i' -> `e' 181, `dv' -> `n' (inert, 175-era),
   `n2' -> `n' whole (inert, 175-era), `n2' fully -> `n' 119.
   Whole-name pointer merges on the 131-row body: best was `c' <-> `g' at
   131 (= the landed split's base) and everything else 132 or worse;
   `q' <-> `w' is 1129, one word SHORT -- reject on sight.

   ### THE FIVE SWEEPS, RE-RUN ON THIS VISIT'S EARLIER BODIES

     widthsweep  on the 175-row body: **no width change helps.**
     partsweep   on the 175-row body: `D_80083780' over {w,w2,w3} (5
                 partitions) and `(u8 *)D_800814A8' over {g,q} (2) --
                 **no partition helps.**  As the previous header said, the
                 SAME-VALUE partition space is exhausted; everything this
                 visit found is a CROSS-VALUE regroup partsweep cannot
                 propose.
     stmtsweep   on the 175-row body: ONE find, 173 rows, and it is **THE
                 SAME INVALID FIND the previous header already rejected** --
                 `w = D_80083780;' moved -5 lines lands BETWEEN
                 `switch (...) {' and `case 0:', which is UNREACHABLE CODE,
                 so `w' is never assigned and `*(u16 *)(w + 0x2)' reads an
                 uninitialised local.  **The park's gate-2 note held on a
                 body 105 rows better; stmtsweep still has no reachability
                 model.**  Do not take its best.c.
     refsweep/devsweep were ALSO relaunched on the 108-row and 100-row
     bodies.  `devsweep's round-0 find on the 100-row body was `if (dv)'
     duplicated-arm around a `v->unk_0C = func_80064584(...)' statement at
     107 rows, and `dv' is assigned only in case 0 while that statement is
     in a later arm -- UB number SEVEN.  On the 108-row body it was the same
     shape, UB number EIGHT.  Neither log is in the repo.
     refsweep    on the 1131/178 body: round 0's best was `s++/--' before
                 case 0's `b = func_80064584(...)' -- **1130 / 175**, which
                 is C21 and is what restored word-exactness.  Its other
                 round-0 find was `p++/--' at the same position: 1130/345.
                 Re-run on the 131-row body it found `g++/--' before
                 `if ((*(u16 *)(q + 0x1E) & 0x2000) == 0)' -- 127 -- which
                 on the 129-row body is the landed C27 at 125.
     devsweep    on the 175-row body: `if (o)' around case 0's
                 `v->unk_14 = ...' (152) and `if (c)' around a
                 `*(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;' (143).
                 **BOTH ARE UNDEFINED BEHAVIOUR** -- `o' and `c' are
                 assigned only in case 5 / the else branch, which those
                 statements precede.  This is the FIFTH and SIXTH UB find on
                 this one park.
                 **AND THE HONEST SPLIT, MEASURED AGAIN:** at case 0's
                 `v->unk_14 = ...' the DEFINITELY-ASSIGNED conditions there
                 are p, v, s, w, b, t, dv, and every one of them is INERT:
                     if (w) 175   if (b) 175   if (t) 175   if (p) 175
                     if (v) 175   if (s) 175   if (dv) 178
                     do { } while (0)  **197 -- a 22-row REGRESSION**
                 So all 23 rows of devsweep's best find are the
                 uninitialised read, again, with a fresh split table on a
                 fresh body.  On the 131-row body its `if (p)' around
                 `q = g - 0x20;' IS safe (p is a parameter) and measures
                 125 -- the same 125 as C27's cancelled pair at the same
                 site, and the two do not compose (125 together, 125 with
                 two pairs).  They are ALTERNATIVES at one site; the pair is
                 the cheaper spelling, so C27 is the pair.

   ### THE LAST OPCODE FACT, AND IT IS A cse QUESTION, NOT AN ALLOCATION ONE

   The whole-body histogram's `lh -1 / lhu +2 / sll +1 / sra +1 / nop -3'
   is ONE site, case 0's division.  Target 80024F70..80024F84:
       sh   $a0, 0x2C($s4)        <- the store
       lh   $v0, 0x2C($s4)        <- **RE-READS the halfword it just stored**
       lh   $v1, 0xA($s5)
       nop
       subu $v0, $v0, $v1
       sll  $v0, $v0, 16
   This body emits `sh / sll 16 / lh 0xA($s5) / sra 16 / subu / sll 16' --
   cse has the stored value in a register, so
   `(sign_extend:SI (mem:HI (plus p 0x2C)))' folds to a shift pair instead of
   a load.  Same word count, four mnemonic facts, a handful of rows.
   The target's shape needs the mem equivalence KILLED between the store and
   the read.  **SOLVED, FROM cse.c, AND IT IS C34.**  In `cse_insn':
   `note_mem_written' (cse.c:7585) sets `writes_ptr->var = 1' for ANY MEM
   store; `invalidate_from_clobbers (&writes_memory, x)' (cse.c:7280) opens
   with `if (w->var) invalidate_memory (w);'; and `invalidate_memory'
   (cse.c:1713) removes every table entry with
   `p->in_memory && cse_rtx_addr_varies_p (p->exp)'.
   `cse_rtx_addr_varies_p' returns 0 only when the address register has a
   CONSTANT quantity, so `(mem:HI (plus (reg <pseudo p>) (const 0x2C)))'
   ALWAYS varies and **any intervening store to memory kills its
   equivalence, whatever address that store uses.**  (cse.c:7311 confirms
   it: for a MEM dest the per-MEM `invalidate' runs only when the address
   does NOT vary, "unless we have just done an invalidate_memory that covers
   even those".)
   So the spelling is: put a store between the 0x2C store and the read.
   Moving `dv = 0x10; *(s16 *)(p + 0x34) = dv;' there does exactly that and
   the histogram collapses from
       lh -1  lhu +2  nop -3  sll +1  sra +1
   to
       lhu +2  nop -2
   -- the target's `lh $v0, 0x2C($s4)' reload is reproduced and the shift
   pair is gone.  **ALONE it is a 23-row REGRESSION (104 -> 127)**; with C35
   it is 101 and with C36 100, so the three together are 104 -> 100 AND two
   fewer opcode classes.  The target's own stream has the 0x34 store BEFORE
   the 0x2C store (80024F68 vs 80024F70) -- sched moved it back out from
   between them -- which is why no reading of the listing suggests this
   source order.

   ### A THIRD AXIS: CROSS-VALUE MERGES AND SPLITS BY SITE GROUP, AND A
   ### FOURTH: THE SINGLE-STATEMENT POSITION SWEEP.  BOTH ARE NEW SCRIPTS.
   ### (A FIFTH WAS ADDED ON THE THIRD VISIT -- THE `MEM_IN_STRUCT_P'
   ### SPELLING SWEEP, WHICH IS WHERE C48 CAME FROM.  See "THREE SWEEPS
   ### tools/decomp DOES NOT HAVE" below.)

   See "TWO SWEEPS tools/decomp DOES NOT HAVE" below for what they do.
   Between them they found 110 of the 219 rows this visit closed, and both
   are now EXHAUSTED on the 61-row body -- the merge/split sweep returns the
   base at all ~250 cells, the position sweep's only find is illegal.
   **AND THE POSITION SWEEP HAS THE SAME DEFECT AS devsweep AND stmtsweep.**
   Its finds on the 80-row body were `t2 = *(u16 *)(p + 0x2C) - 0x50;'
   moved +2/+3/+4 and the 0x2C store moved -1, all 77 rows and all the SAME
   illegal reordering (the read of `p + 0x2C' ends up AFTER the store to it
   and `t2' is used before assignment).  On the 61-row body its only find is
   `v->unk_04 += v->unk_10;' moved -3, 60 rows, landing ABOVE
   `v->unk_10 = func_800644B8(...) << 8;' so that it adds the OLD
   `v->unk_10'.  A position sweep's model is an object diff; it cannot see a
   read-before-write any more than devsweep can see an uninitialised local.
   Three tools, one defect.

   ### EVERY SWEEP RE-RUN ON THE FINAL 61-ROW BODY, AND WHAT EACH SAID

     widthsweep   `no width change helps'.
     partsweep    `no partition helps'.  It now sees three same-value
                  groups -- `D_80083780' over {w, w2, w3, w5} (15
                  partitions), `*(u16 *)(p + 0x2C) - 0x50' over {t, t2} (2)
                  and `(u8 *)D_800814A8' over {o, q2} (2) -- because this
                  visit's splits GAVE it more to look at, and still nothing.
     stmtsweep    only its one perennial INVALID find: `w = D_80083780;'
                  moved -5 lines, into the unreachable gap between
                  `switch (...) {' and `case 0:'.  It scored 173 on the
                  175-row body and 87 on the 89-row body -- i.e. it has
                  tracked the honest base all the way down, so a future
                  agent could take it and gain nothing while introducing an
                  uninitialised read.  **Do not take its best.c.**
     my merge/split site sweep   nothing; the partition is exhausted.
     my +/-4 position sweep      nothing legal (see above).
     devsweep     round 0's best on this body is `if (t2)' duplicated-arm
                  around the TRAIL-SHIFT statement, 60 rows -- **UB NUMBER
                  NINE on this park**: `t2' is assigned only in case 0 and
                  that statement is the second statement of the function.
                  The honest split at the same position:
                      do { } while (0)   61  (INERT)
                      if (v)             61  (INERT, and SAFE -- parameter)
                      if (s)             61  (INERT, and SAFE -- parameter)
                      if (p)           1144 words / 78  (+14 WORDS, SAFE;
                                       the one-iteration trail loop comes
                                       out completely differently)
                      if (t2)            60  (UB -- the whole find)
                  **Nine of devsweep's ten finds on this park have been
                  uninitialised reads, and the tenth -- the first visit's
                  C20 -- became a four-row liability (C44).  On this
                  function devsweep has a negative expected value; spend
                  the twenty minutes on refsweep or the position sweep.**
     refsweep     **RAN TO COMPLETION on the 61-row body** (`--rounds 1',
                  24 names, 8793 insertion points, twenty minutes):
                  `final 60 rows, 1130/1130 words', ONE device, and that
                  device is C47, which is in the body below.  So refsweep is
                  EXHAUSTED here too, at 60.  It is still the tool to re-run
                  after any change that moves the allocation -- it is the
                  one that repeatedly found things nothing else did (C21,
                  C23's position, C41, C47) -- but on THIS body it has
                  nothing left.
     also measured, and inert: the shared tail's three
                  `s->unk_1C/0x20/0x1E = e' stores taken through a copy
                  (`e2 = e;' into a fresh local, then the three stores use
                  `e2') -- 60, exactly the base.

   ### WHAT IS LEFT, AND WHERE TO GO NEXT

   61 rows: **32 register substitutions and 29 pure POSITION shifts**, in
   two clusters and nothing else.
   `R' rows by word index: 0-99: 18, 100-199: 5, 200-299: 2, 400-499: 3,
   900-999: 2, 1000+: 2.  Every `+'/`-'/`X' row is in 69..110 (case 0) or
   474..493 (case 3/4).

   **CLUSTER 1 -- case 0, words 53..110, and it is ONE THREE-WAY REGISTER
   ROTATION.**  (C45 already fixed the other half of F1: this body's
   `%hi'/`%lo' pair for D_80083780 is now ONE register,
   `lui $s0,0x0' / `addiu $s0,$s0,0', the same single-register shape as the
   target's `lui $s1' / `addiu $s1,$s1'; only the POSITION still differs,
   and the F1 section below says no statement position splits the pair
   across the two calls -- **WHICH IS WRONG; C52 does exactly that and F1
   is closed.  See "C52 + C53" at the top of this header.**)  Read off the
   `R' rows:
       here                       target
       w                 -> $s0   $s1
       %hi(D_800E3D7C)   -> $s1   $s2
       case-0 trig (`b') -> $s2   $s0
   Both `w' and the `%hi' pseudo are **LOCAL-ALLOC** quantities (block-local
   to case 0, so not among the 24 global allocnos; `.greg's dispositions
   show reg 99 = `w' -> $s0 and reg 133 = `%hi' -> $s1, alongside regs 148
   and 335 also -> $s0).  `local_alloc' runs BEFORE `global_alloc', so IT
   picks first and `global' works around it: because `w' sits in $s0 and is
   live across case 0, allocno 90 (`b') carries a hard-reg conflict on $s0
   and cannot have it, and the rotation is blocked at its root.
   **So the next pass to read is `local-alloc.c's `qty_compare' /
   `find_free_reg', not `allocno_compare', which this visit has finished
   with.**  `QTY_CMP_PRI' (local-alloc.c) is
       floor_log2(qty_n_refs) * qty_n_refs * qty_size
           / (qty_death - qty_birth) * 10000
   -- the same shape as `allocno_compare' but over the qty's birth/death
   LUID span inside its block -- and `find_free_reg' takes the FIRST free
   callee-saved register.  So the question is what would make $s0
   unavailable to `w', or what would outrank `w' among case 0's three
   block-local quantities.  In the target the order must be
   trig-temp, w, %hi; here it is w, %hi, and `b' from global.
   Re-checked on this body, splitting case 0's `b' out (which is what would
   make the trig temp a block-local quantity) is still two words SHORT:
   fresh local for both trig pairs 1128 / 434, first pair only 1128 / 427,
   second only 1128 / 422.  It drops one save/restore pair.
   **AND THE WORD IS DEMONSTRABLY RECOVERABLE -- I just could not find a
   cheap way.**  A 2-D probe over the b-split body, 25 names x 8 positions
   (one anchor statement per region: case 0's `w =', case 1's `q2 =', case
   2's `g =', case 3/4's `w3 =', case 5's `q = o - 0x20', case 6's `m =',
   the else branch's `r =' and the shared tail's `s->unk_0C[0] =') -- 200
   cells -- found **exactly one candidate at 1130 words**:
       `p++; p--;' before `r = *(UnkSlot **)(o + 0xC);'   1130 / 417
   Every other one of the 200 was 1128 or worse on words.  So the eighth
   save does come back, and the only pair that brings it back is the one
   the first visit already priced as catastrophic (`p++/--' is +148 rows
   there).  **The next visit should run the FULL refsweep over the b-split
   body, not an 8-position probe** -- and on a body that is two words SHORT
   refsweep's ranking key (word gap first, rows second) is for once exactly
   the right key, the opposite of the warning further down this header.

   **CLUSTER 2 -- case 3/4's three `v->unk_NN +=' statements, words
   474..493.**  Thirteen position rows.  The target's LOAD order there is
   0x0, 0xC, 0x4, 0x14, 0x10, 0x8 and its STORE order 0x0, 0x4, 0x8; ours
   after C40 loads 0x14 first and stores 0x0, 0x8, 0x4.
   **C40 IS NOT A SCORING ARTEFACT, AND IT LOOKS LIKE ONE, SO HERE IS THE
   CHECK:** counting rows in the 400-499 word window as well as the whole
   body, on the 81-row body, with C40 18 rows local / 81 total and with C40
   UNDONE 20 local / 83 total -- better locally AND globally, so the store
   order is not the fault.  All six permutations of the three statements are
   measured (C40's table), all ~2000 cells of the position sweep, and
   hoisting the `v->unk_14' load into a local (semantically free -- nothing
   stores to 0x14 there) at three positions x four names (`b2' 61/61/66,
   `n2' 64 and twice 1132, `e' 73/73/74, `t' three times 1131).  Nothing
   legal reaches it, so this one is sched1's ready list, not statement
   order.

   **THE LAST FOUR SCATTERED `R' ROWS ARE TWO `combine_regs' TIES.**  At
   80025C94 (shared tail) and 80025E20 (follower half) the target computes
   `X * 4 + 0x400' and `X * 10 + 0x400' as
       sll   $s2, $v0, 2        /  sll   $s2, $v0, 1
       addiu $v0, $s2, 0x400    /  addiu $v0, $s2, 0x400
   -- the shift lands in a DIFFERENT register from its input, and a
   CALLEE-saved one -- while this body does it in place
   (`sll v0,v0,2 / addiu v0,v0,1024').  The in-place form is `combine_regs'
   (local-alloc.c:1831) tying output to input, which it refuses when
   `reg_qty[input] < 0', i.e. when the input pseudo is referenced in more
   than one basic block (local-alloc.c:470-473).  So the lever is to make
   the shifted value a local that LIVES IN SEVERAL BLOCKS.  Measured at both
   sites, splitting the operand into an existing multi-block local:
       shared tail `* 4':   t 71   b 62   e 1129/65   n2 61   dv 62   i 62
       follower `* 10':     t 61   b 64   e 64   n2 1132/67   dv 1132/67
                            i 64   b2 64
   -- `n2' at the tail and `t' at the follower are exactly INERT and every
   other name is worse or loses words.  Worth one more look with a FRESH
   multi-block local plus a real second-block reference, which is the shape
   the brief's note actually describes.

   **AND EVERY CANCELLED PAIR IN THIS BODY IS AT SATURATION.**  Doubling
   each of the eight existing pairs in place (so the name gets 8 extra
   references instead of 4) is exactly INERT at seven of the eight sites
   -- `s' in case 0, `t2' in case 0, `o' in case 5, both `s' pairs and the
   `e' pair in the shared tail, and `o' in the else branch all read 60 --
   and at the eighth it is a 39-row REGRESSION: doubling `q++/--' inside
   case 5's loop reads 99, which is the `reg_n_refs += loop_depth' model
   working as advertised (an in-loop pair is worth EIGHT references, so
   doubling it overshoots).  refsweep does not try doubles; they are
   measured now and there is nothing there.
   ### WHERE TO GO NEXT FROM 38, IN THE ORDER I WOULD DO IT

   **32 of the 38 rows are PURE REGISTER SUBSTITUTIONS and only 6 are
   POSITION.**  The instruction stream is the target's stream everywhere
   except three insns in case 3/4 and one inside words 104..113.  So this
   is now an allocation problem almost end to end, and the three remaining
   items are independent.

   **(1) CASE 0, words 64..113, 18 rows -- THE BIGGEST ITEM AND THE
   CHEAPEST TO READ.**
   **[FIFTH VISIT: ALL THREE FAULTS CLOSED.  (a) is C57 -- `pointer + int'
   is folded so the pointer is always plus operand 0 and `combine_regs'
   ties operand 0; cast the pointer to `s32' and the source order survives.
   (b) is C59 -- `b4' with ONE set becomes block-local and `sra $s0,$s0,4'
   ties in place; the C49/C50 trade is OFF because C56 supplies the
   conflict instead.  (c) is C58 -- the `p + 0x2C - 0x50' temp is its own
   single-set block-local, not `b'.]**  Three separate faults, all register-only:
     (a) words 64/65 AND 259/260 are THE SAME two-insn idiom at two sites
         (the `*(u8 **)(D_800E3D18 + (... & 0x1C))' index feeding
         func_8003DE58, in case 0 and in case 1's tail).  Ours emits
         `addu $v1, $v1, $v0' / `lw $a0, 0x0($v1)' and the target
         `addu $v0, $v0, $v1' / `lw $a0, 0x0($v0)' -- the same two insns
         with `combine_regs' tying the output to the OTHER input.  Four
         rows for one fact.  Everything source-level is measured and inert
         (see the sweeps block); the lever is on the OTHER input's
         quantity, not on the expression.
     (b) words 80..89, nine rows: `sra $v1, $s0, 4' against the target's
         `sra $s0, $s0, 4' and then an $a0/$v1/$v0 rotation through the
         `p + 0x28' store.  The `sra' is the IN-PLACE tie that C50
         deliberately forfeits (C50 makes `b3' multi-block to buy the
         eighth save), so **this is the alternative side of the C49/C50
         trade and it is the one place where the two are known to conflict.**
         If a seventh callee-saved allocno can be found that is NOT `b3'
         going multi-block -- the measured field is in the C49/C50 block
         above -- these nine rows come with it.
     (c) words 104..113, the `p + 0x2C' computation: `b' (C51's name for the
         old `t2') is in $s2 where the target has $v1, and our
         `addiu $s2, $v0, -0x50' lands three insns early.  This is the
         price C51 paid.  The indexed-cast lever is measured at both the
         0x2A and the 0x2C sites and does not help (0x2A is a 58-row
         REGRESSION; 0x2C is inert).

   **(2) CASE 1's 0x38 CLAMP, words 297..337, 8 rows.**
   **[FIFTH VISIT: CLOSED by C59, and the fourth visit's own correction
   below was right about the ARM (case 2) and right about the GATE
   (calls-crossed) -- it just drew the wrong conclusion from them.  The gate
   is cleared by giving case 2's clamp its own name, which the fourth visit
   measured at 1128/406 and declared a dead end.  C56 pays the two words by
   adding ONE CONFLICT (allocno 84 x 90), and the eight rows go.]**
   **[FOURTH VISIT: THE ARM IS WRONG.  Words 297..337 are CASE 2's clamp,
   case 1's is already in the target's $v1 and contributes NO rows, and the
   cause is the calls-crossed gate rather than `regs_someone_prefers'.  The
   paragraph below is superseded -- see "THE EIGHT-ROW CLUSTER IS CASE 2's"
   and "A TWO-WORD DEBT" at the head of this header.  Read it as history.]**
   Case 1's `t' is in
   $s0 where the target keeps it in $v1.  **THE WHOLE NAMING AXIS IS
   MEASURED EMPTY** -- the 729-cell product over the three clamp arms, the
   full site-group merge/split sweep, and splitting `t' per SET into two
   fresh locals (which leaves the stream UNCHANGED, both fresh names still
   get $s0).  **So this is a `global.c' `find_reg' question**: a global
   allocno that crosses no call in case 1 and does not overlap the `$v1'
   user at words 312..321 is nevertheless given $s0.  Read `find_reg's
   pass-0 `regs_someone_prefers' skip and that allocno's own `.greg'
   conflict line.  Everything this park has derived has been
   `allocno_compare' and `local-alloc.c'; this one is neither, and it is
   the only item here that has a named pass nobody has opened.

   **(3) CASE 3/4, words 476..491, 6 rows -- THE ONLY POSITION ROWS LEFT.**
   **[FIFTH VISIT: down to FOUR rows (C61), and the remaining cause is
   identified -- the `v + 0x8' store's `true_dependence' against
   `lw %lo(D_800E3D7C)'.  See "WHAT IS LEFT" at the head of this header.]**
   Three insns: `lw $a1, 0x14($s5)' 5 insns early, `addu $v1, $v1, $a1' 3
   early, `lw $a0, %lo(D_800E3D7C)($v0)' 2 late.  C48 closed every REGISTER
   row here and the `MEM_IN_STRUCT_P' axis is exhausted at the site in both
   directions.  **WHAT THE `.sched' DUMP SAYS, so the next visit does not
   re-derive it** (block 50, insns 1144..1220, read on the 48-row body):
   every memory insn after the `jal func_800644B8' has priority **3** --
   they all depend on the CALL, which flushes sched's pending lists -- and
   the three `addu's and three `sw's have **4**.  The three stores are
   1181 (0x0), 1190 (0x8), 1199 (0x4), all three are in the ready list
   together at T-1 of the BACKWARD scan, `rank_for_schedule' ties them on
   priority and on class, so the LUID key decides and the LAST store in
   SOURCE order is emitted last.  `lw 0x14' is insn 1186; the dump prints
   `blocking insn 1186 for 1 cycles' at T-21 and chooses it at T-22, two
   cycles from the end of the scan, which is why it comes out SECOND in the
   stream.  **That is as far as I got -- the trace is readable, the fix is
   not derived.**

   **(4) THE TWO `combine_regs' TIES, words 954/955 and 1053/1054, 4 rows.**
   **[FIFTH VISIT: CLOSED by C55 + C56, and this item's reasoning is the
   wrong dichotomy.  It is neither "a GLOBAL allocno in the target" nor "the
   other side of a call": the target's $s2 use list, read whole off the
   listing, shows `sll $s2,$v0,2' and `sll $s2,$v0,1' SHARING A NAME with
   `b' -- the source assigns the product to `b'.  Two rows each.]**
   Exhausted as far as naming the operand goes (twelve cells, all inert,
   including the previous header's own idea).  The target's
   `sll $s2, $v0, k' puts a TWO-INSN intermediate in a CALLEE-SAVED
   register, which `find_free_reg' only does for a quantity with
   `qty_n_calls_crossed != 0' (it starts `used' from `call_used_reg_set'),
   and there is no call between the `lh' and the `sh' at either site.  So
   either that pseudo is a GLOBAL allocno in the target, or the target's
   source computes the value on the other side of a call.  **Settle that by
   reading, not by sweeping.**

   AND THE GENERAL LESSON OF THIS VISIT, which the next one should budget
   for: **five of this visit's six changes came from PRODUCTS, not from
   single changes.**  Every sweep in tools/decomp plus the four in this
   header returned the base on the 60-row body, on the 48-row body and on
   the 45-row body.  C48 is a 2-cell product (order x spelling),
   C49+C50+C51 is a 3-cell one, C52+C53 another 2-cell one -- and in every
   case BOTH halves were regressions, two of them by a WORD in opposite
   directions.  When the single-change space is empty on this function the
   next axis is not a bigger single-change sweep; it is the product of two
   cheap ones, and `refsweep's word-gap-first ranking is the right key for
   the second half of such a pair.

   ### FOUR SWEEPS tools/decomp DOES NOT HAVE.  (1) AND (2) FOUND 110 OF
   ### THE SECOND VISIT'S 219 ROWS; (3) AND (4) FOUND 18 OF THE THIRD
   ### VISIT'S 22.  BUILD THEM; THEY ARE THIRTY LINES EACH.

   (1) **THE SITE-GROUP MERGE/SPLIT SWEEP.**  Parse the body; read the
       declaration block for {name -> declared type}; find the region
       boundaries (every `case N:' label at the switch's indent, the outer
       `else', and the first statement after the switch); group each local's
       references by region, giving ~34 (local, region) SITE GROUPS.  For
       each group measure (a) renaming it to a BRAND-NEW local of the same
       declared type, and (b) renaming it to each OTHER declared local whose
       declared type STRING IS IDENTICAL.  Keep only 1130-word results,
       print the best, hand-check the live ranges of the winner, apply, and
       RE-RUN -- it kept paying as the allocation moved, eight times.
       ~250 cells, about two minutes on the onefunc standalone.  The
       "identical declared type" rule is load-bearing: see the
       `w@case1 -> m' trap above.
       **THE WHOLE-NAME MERGE IS USUALLY THE WRONG GRANULARITY:** `o' -> `q'
       at ALL thirteen `o' sites is 152; at case 5's three sites only it is
       134.  Split every find.
       **AND MERGING AND SPLITTING BOTH PAY IN THE SAME FUNCTION** -- a
       MERGE raises `allocno_compare' priority and a SPLIT lowers it,
       because refs add linearly while `floor_log2' steps, so a merged
       allocno's `pri' is usually ABOVE both parts.  That is the lever to
       reason with.  Several of this visit's rows are SPLITS of merges the
       first visit landed (C28 splits C15; C29/C30/C32 re-cut C17's and
       C5's groups).

   (2) **THE SINGLE-STATEMENT POSITION SWEEP.**  For every single-line
       statement in the body (243 of them here, against `stmtsweep's 8),
       move it by -4..+4 lines, refusing any move that crosses brace depth,
       and skipping declarations and the `else'/`break'/`case'/`}'/`do'/
       `while' lines.  Keep only 1130-word results.  ~2000 cells, twenty
       minutes.  **Gate every find for read-before-write.**

   (3) **THE `MEM_IN_STRUCT_P' SPELLING SWEEP, AND IT MUST BE RUN AT MORE
       THAN ONE GRANULARITY.**  For every line of the body carrying a
       `base->field' reference, rewrite ALL of that line's struct references
       as `*(TYPE *)((u8 *)base + off)' -- which clears `MEM_IN_STRUCT_P',
       because `expr.c:5332-5350' sets the flag WHERE THE CAST SITS -- and
       measure.  Then do it again for each contiguous RUN of such lines, for
       each whole REGION, and for the whole body.  Identifiers are swapped
       by a TOKEN SCAN, never a regex, and a token preceded by `->' or `.'
       is a field and is skipped.
       **THE PER-LINE PASS ALONE WOULD HAVE MISSED C48 ENTIRELY** -- all 71
       single-line cells are inert; the find is three lines at once AND a
       statement reorder.  So run it crossed with the permutation sweep at
       any site that has several stores to one object (the product is 72
       cells at six sites; it is seconds).
       The reverse direction is available too and was not needed here: this
       body already spells every non-struct field of `v' as
       `*(s16 *)((u8 *)v + 0xNN)', so only `unk_00'..`unk_14' had a struct
       spelling to clear.

   (4) **THE INDEXED-CAST SWEEP, WHICH IS (3) IN REVERSE.**  For every
       `*(T *)(E + 0xN)' in the body where `sizeof(T)' divides N, rewrite it
       as `*((T *)E + 0xM)'.  That is the SAME LVALUE with
       `MEM_IN_STRUCT_P' SET instead of clear, because `expr.c:5332-5350'
       sets the flag where the CAST sits.  Measure one occurrence at a time
       AND then whole lines; 339 cells here, seconds on the standalone.  It
       produced C53 (and C53 needs C52, so run it crossed with a statement
       move).  **A hand-written scanner, not a regex:** find `*(', take the
       type to the matching `)', require the next character to be `(', take
       the inner expression to ITS matching `)', and accept only a trailing
       ` + 0x..' with at most one leading `(u8 *)' cast on the base.

   ### THE SECOND VISIT'S LADDER, 280 -> 60.  Cumulative unless marked.
   Every figure is `built words / aligned rows' from `aligndiff' on the
   onefunc standalone, which reproduces the unit exactly here, and the
   endpoints were re-checked by `parksplice' from committed csrc.

   | change                                                     | words | rows |
   | the park as it arrived (first visit's C20 body)            | 1130  | 280  |
   | C22 ALONE: drop BOTH `v++; v--;' pairs                     | 1131  | 345  |
   | C23 ALONE on the 280-row body: `q++; q--;' in case 5's loop| 1130  | 451  |
   |     -- a 171-row REGRESSION on its own                      |       |      |
   | C22 + C23 (THE PAIR -- neither helps alone)                | 1131  | 178  |
   | C21 `s++; s--;' where C14's `v++; v--;' was                | 1130  | 175  |
   | C24 `o' -> `q' at case 5's THREE sites only                | 1130  | 134  |
   |     ALONE-ish: the same merge at ALL 13 `o' sites           | 1130  | 152  |
   |     ALONE-ish: at the else-branch sites only                | 1130  | 155  |
   | C25 `c' -> `g' at every site (case 5's cursor; `c' goes)    | 1130  | 131  |
   |     (the SAME merge measured 177 on the 175-row body -- a   |       |      |
   |      stale negative that flipped when C24 moved the order)  |       |      |
   | C26 `g' -> `o' at case 5's nine sites                       | 1130  | 129  |
   | C27 `o++; o--;' before case 5's `if ((*(u16 *)(q + 0x1E) &  | 1130  | 125  |
   |     0x2000) == 0)'  (refsweep; devsweep's `if (p)' arms at   |       |      |
   |     the statement above measure the same 125 and do not      |       |      |
   |     compose -- alternatives at one site)                    |       |      |
   | C28 `b' -> `t' at case 3/4's six w4[] sites (SPLITS C15)    | 1130  | 119  |
   |     (`-> dv', `-> n' and `-> n2' all measure 119 too)        |       |      |
   | C29 `n2' -> `n' at case 2's tail two sites                  | 1130  | 115  |
   | C30 `t' -> `e' at the shared tail's five sites              | 1130  | 111  |
   |     (C29 alone 115, C30 alone 115, together 111; and        |       |      |
   |      `n2@tail -> n' + C30 is also 111)                      |       |      |
   | C31 `e' -> `n2' at case 6's two sites                       | 1130  | 109  |
   | C32 `n2' -> `t' at the shared tail's three sites            | 1130  | 108  |
   | C33 case 5's `b' split out to a FRESH local `b2'             | 1130  | 104  |
   | C34 case 0: `dv = 0x10; *(s16 *)(p + 0x34) = dv;' moved      | 1130  | 127  |
   |     BETWEEN the `p + 0x2C' store and the read of `p + 0x2C'   |       |      |
   |     -- a 23-row REGRESSION ALONE, and the change that makes   |       |      |
   |     the target's `lh' reload appear (see THE LAST OPCODE FACT) |       |      |
   | C35 case 0's `t' split out to a FRESH local `t2'              | 1130  | 101  |
   |     ALONE on the C33 body (no C34): 104, i.e. exactly INERT    |       |      |
   | C36 case 1's `q' split out to a FRESH local `q2'              | 1130  | 100  |
   |     ALONE on the C33 body: 104, i.e. exactly INERT             |       |      |
   | C37 **C4's SPELLING APPLIED TO CASES 1 AND 2.**  `t = *(s16 *) | 1130  |  94  |
   |     (p + 0x38);' before the 0x80 clamp's `if', then            |       |      |
   |     `abs(b - t)' and `(t + 0x80) : (t - 0x80)' in the arms --   |       |      |
   |     the shape the first visit landed as C4 for case 6 ONLY,     |       |      |
   |     over a header line claiming cases 1 and 2 "keep the memory  |       |      |
   |     form and are byte-exact".  They were not: each emitted      |       |      |
   |     BOTH an `lh' and an `lhu' of `p + 0x38' where the target     |       |      |
   |     has one `lh' and a `nop'.  **THIS EMPTIES THE HISTOGRAM.**   |       |      |
   |     case 1 alone 97, case 2 alone 97, both 94.  The LOCAL'S      |       |      |
   |     NAME matters: via `t' 94, `t2' 103, `b2' 102, `e' 102,       |       |      |
   |     `n2' 102, `dv' 105.                                         |       |      |
   | C38 case 6's else arm: `t = *(s16 *)((u8 *)v + 0xA) + 0x40;'    | 1130  |  91  |
   |     split out, then `(m->+0xA - t) << 16'.  Without it gcc      |       |      |
   |     REASSOCIATES `a - (b + 0x40)' into `(a - 0x40) - b' and     |       |      |
   |     emits `addiu $v0,$v0,-0x40' where the target has            |       |      |
   |     `addiu $v1,$v1,0x40' (80025AE0).  Via `t' 91; via `t2',      |       |      |
   |     `b', `b2', `e' it costs a word (1131), via `n'/`n2'/`dv'     |       |      |
   |     two (1132).                                                 |       |      |
   | C39 case 3/4: `*(s16 *)((u8 *)v + 0x16) = 0x16;' moved BELOW    | 1130  |  89  |
   |     the three `v->unk_NN +=' statements (it was above them)      |       |      |
   |     -- down one 91, down two 91, down three 89, up one 93.       |       |      |
   | C40 case 3/4: `v->unk_08 += v->unk_14;' moved to be the SECOND  | 1130  |  87  |
   |     of the three `+=' statements, not the third.  First 93,      |       |      |
   |     second 87, third (as written) 89.  The target loads          |       |      |
   |     `0x0($s5)'/`0xC($s5)' into the second `jal's shadow at       |       |      |
   |     80025514 and `0x14($s5)' seven insns later, which is this    |       |      |
   |     order.                                                      |       |      |
   | C41 shared tail: cancelled `e++; e--;' before                   | 1130  |  84  |
   |     `s->unk_0C[0] = t;'  (refsweep found it on the 100-row body; |       |      |
   |     it transfers.  `e' is the tail's own 0x1C temp after C30, so |       |      |
   |     it is definitely assigned there.  The NAME is the whole      |       |      |
   |     value: at that position `t++/--', `s++/--', `o++/--',        |       |      |
   |     `q++/--' and `b++/--' are all exactly INERT at 87.  The      |       |      |
   |     POSITION matters too: before `s->unk_1C = e;' also 84, and   |       |      |
   |     at the five other statement boundaries in that block 87.)    |       |      |
   | C42 shared tail: `t' split out to a FRESH local `t3'             | 1130  |  81  |
   | C43 case 1's tail: `q2 = (u8 *)D_800814A8;' moved DOWN one       | 1130  |  80  |
   |     statement, to between the two `w'-using stores.  Positions:  |       |      |
   |     above `w =' 81, as written 81, down one 80, down two 1132,   |       |      |
   |     down three 1132, down four 1132/89, last 1131/86.  Moving    |       |      |
   |     `w = D_80083780;' instead: down one 81, down two or more     |       |      |
   |     1129 (one word SHORT) -- so only `q2' moves.                 |       |      |
   | C44 **DROP THE FIRST VISIT'S C20 `do { s->unk_20 = t; }          | 1130  |  76  |
   |     while (0);'.**  It was worth ONE row when it landed and it   |       |      |
   |     is a FOUR-ROW LIABILITY now.  Same position measured: plain  |       |      |
   |     statement 76, C20's do-while 80, an EXTRA do-while around    |       |      |
   |     `s->unk_1C = e;' 108.  (A do-while around `s->unk_1E = e;'   |       |      |
   |     does not compile -- last statement before an `else' brace.)  |       |      |
   |     Permuting the three `s->unk_1C/0x20/0x1E = e' stores is 82   |       |      |
   |     either way.  **The clearest stale lever in the park: a       |       |      |
   |     DEVICE that paid once and now costs, and only re-measuring   |       |      |
   |     it finds that.**                                             |       |      |
   | C45 case 1's tail `w' split out to a FRESH local `w5' (so        | 1130  |  69  |
   |     case 0 keeps `w' to itself).  The target's case-1 tail puts  |       |      |
   |     both D_80083780 and D_800814A8 in CALLER-saved `$a0',        |       |      |
   |     sequentially (800251C8..800251EC), which a block-local can    |       |      |
   |     have and a name shared with case 0 cannot.  Splitting from    |       |      |
   |     the case-0 side instead is also 69, as is `w@case0 -> q'.     |       |      |
   | C46 case 5: `*(s16 *)(p + 0x46) = n;' moved BELOW the two        | 1130  |  61  |
   |     `*(u8 *)(p + 0x98/0x99) = ...' stores, i.e. to just before    |       |      |
   |     `if (n <= 0)'.  Positions: as written 69, one down 1131,      |       |      |
   |     two down (this) 61, inside the `if' 74.  **Eight rows for a   |       |      |
   |     statement move, and the single biggest change of the second   |       |      |
   |     half of this visit.**                                        |       |      |
   | C47 case 0: cancelled `t2++; t2--;' before the                   | 1130  |  60  |
   |     `*(s16 *)(p + 0x28) = ... + ((*(u16 *)(w + 0x2) - (b >> 4))   |       |      |
   |     + (t2 >> 4));' statement.  refsweep found it on this body.    |       |      |
   |     `t2' is assigned on the line above, so it is safe.  At the    |       |      |
   |     same position `b++/--', `w++/--', `t++/--' and `e++/--' are   |       |      |
   |     all exactly INERT at 61 -- the NAME is the whole value, as it  |       |      |
   |     was for C41.                                                 |       |      |
   | C48 **UNDO C40 AND CAST THE THREE DESTINATIONS.**  case 3/4's     | 1130  |  48  |
   |     three `+=' become, in the NATURAL order,                      |       |      |
   |         *(s32 *)((u8 *)v + 0x0) += v->unk_0C;                     |       |      |
   |         *(s32 *)((u8 *)v + 0x4) += v->unk_10;                     |       |      |
   |         *(s32 *)((u8 *)v + 0x8) += v->unk_14;                     |       |      |
   |     A PAIR: natural order alone 62, the three casts alone (with    |       |      |
   |     C40's order) 59, together 48.  The three SOURCES and all 61     |       |      |
   |     other subsets of the six references do not help; the LOADS are  |       |      |
   |     irrelevant.  `MEM_IN_STRUCT_P', set where the CAST sits         |       |      |
   |     (expr.c:5332-5350) and consulted by `true_dependence'           |       |      |
   |     (sched.c:835-862).  See "C48" at the top of this header.        |       |      |
   | C49 case 0's TWO trig pairs into TWO fresh locals `b3' and `b4'   | 1128  | 418  |
   |     -- ONE fresh local over all four sites has TWO SETS and        |       |      |
   |     local_alloc skips it (local-alloc.c:472): that spelling is      |       |      |
   |     1128/429.  ALONE this is one word SHORT and +370 rows.          |       |      |
   | C50 CASE 2's five `t' lines -> `b3'.  ALONE on the 48-row body      | 1130  |  56  |
   |     (as `-> b2', since `b3' does not exist there) it is +8 rows.    |       |      |
   |     This is what gives the SEVENTH callee-saved register back: it   |       |      |
   |     makes `b3' MULTI-BLOCK, so `b3' leaves local_alloc.             |       |      |
   | C51 CASE 0's six `t2' lines -> `b' (both of t2's case-0 values);    | 1126  |  79  |
   |     `t2' then has no references and its declaration is REMOVED      |       |      |
   |     (removing it is exactly inert).  ALONE: FOUR words short.       |       |      |
   | C49 + C50                                                          | 1130  | 253  |
   | C49 + C51                                                          | 1128  | 419  |
   | C48 + C49 + C50 + C51                                             | 1130  |  45  |
   |     No PAIR of C49/C50/C51 beats the 48-row body; the TRIPLE does.  |       |      |
   | C52 case 0: `w = D_80083780;' moved DOWN, to just after            | 1131  |  44  |
   |     `b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);'.      |       |      |
   |     ALONE it is ONE WORD LONG.  **F1's `lui' lands in the second     |       |      |
   |     jal's DELAY SLOT at word 72 and the `addiu' at 79, exactly the   |       |      |
   |     target, and words 66..79 and 90..104 go fully `='.**            |       |      |
   | C53 case 0: the `p + 0x28' STORE as an INDEXED CAST,                | 1129  |  43  |
   |     `*((s16 *)p + 0x14) = ...'.  ALONE (on the 45-row body) it is    |       |      |
   |     one word SHORT.  Sets `MEM_IN_STRUCT_P' (expr.c:5332-5350 puts   |       |      |
   |     the flag WHERE THE CAST SITS), so `true_dependence' discards the  |       |      |
   |     store's conflict with the non-struct non-varying                 |       |      |
   |     `lw %lo(D_800E3D7C)' and that load fills the store's delay.      |       |      |
   | **C48 + C49 + C50 + C51 + C52 + C53 -- THE BODY BELOW**            | 1130  |  38  |  <- THE BODY BELOW
   |     C52 and C53 are off by a word in OPPOSITE directions and each    |       |      |
   |     is a regression; together they are six rows and word-exact.      |       |      |
   |     NOTE: C47's cancelled pair is spelled `b++; b--;' in the body,    |       |      |
   |     because C51 renamed case 0's `t2' to `b'.                        |       |      |
   | ALONE after C29+C30: `n2' fully -> `n'                       | 1130  | 119  |

   THE LEGALITY OF C33..C46, by inspection, because none of them is
   something a sweep can gate:
     C33  trivially legal: `b2' is a fresh local, written before read.
     C34  a statement MOVE, not a merge; `dv' is written and read only in
          case 0 and the two statements move together, so nothing changes
          but the order.  `p + 0x34' and `p + 0x2C' are distinct words of
          the same payload.
     C35/C36/C42/C45  trivially legal: each is a fresh local, written
          before read.
     C37  `t' is reassigned; its previous value in cases 1 and 2 (the
          `*(u16 *)(p + 0x38)' read for the 0x800 clamp) is dead after
          `*(s16 *)(p + 0x38) = ((t & 0x800) != 0) ? ...;', and no store to
          `p + 0x38' happens between the new read and the two arms' uses.
     C38  `t' is dead on entry to case 6's ELSE arm (its case-6 uses are all
          in the `if' arm) and dead after, since the shared tail writes `t'
          before reading it (C32).
     C39/C40  statement moves inside one basic block; the three `+='
          statements touch disjoint fields of `*v' and
          `*(s16 *)((u8 *)v + 0x16)' is a fourth, so every permutation
          computes the same thing.
     C41  `e' is assigned at the top of the shared tail, which every arm
          reaching this statement has executed.
     C47  `t2' is assigned by the statement immediately above it.
     C43  a statement move inside one basic block; `D_800814A8' is a
          pointer global and the two statements it moves past store through
          `p', a dungeon payload, so `p + 0x28'/`p + 0x2A' cannot be
          `&D_800814A8' (the aliasing argument C16 already cleared).
     C44  removing a device; nothing to check.
     C46  the moved store writes `p + 0x46'/`p + 0x47'; the two statements
          it moves past read `p + 0x40'/`p + 0x42' and write
          `p + 0x98'/`p + 0x99', all distinct bytes of the same payload, and
          `n' is not touched.
     C48  TWO independent things, both semantics-preserving.  The REORDER:
          the three `+=' touch disjoint words of `*v' (0x0, 0x4, 0x8) and
          read three other disjoint words (0xC, 0x10, 0x14) that none of
          them writes, so every permutation computes the same thing -- the
          same argument C39/C40 already made.  The RESPELLING:
          `*(s32 *)((u8 *)v + 0x0)' and `v->unk_00' name the same `s32' at
          the same offset of the same object (UnkVec is three `s32' pairs,
          0x0..0x14, no padding), so the two forms are the same lvalue with
          the same type and the same alignment.  It IS A DEVICE -- the cast
          is there for `MEM_IN_STRUCT_P' and nothing else -- but it is
          plain C, it needs no device decision, and this body already
          spells every non-struct field of `v' the same way
          (`*(s16 *)((u8 *)v + 0xA)' and twelve more), so it does not even
          read as foreign.
     C49  trivially legal: `b3' and `b4' are fresh locals, each written
          before read, each inside case 0.
     C50  `b3' is written and read only inside case 0, and case 0 falls
          through into case 1 and NOT into case 2, so `b3' is dead on entry
          to case 2; case 2 writes `t'/`b3' (`b3 = *(u16 *)(p + 0x38);')
          before it reads it, and case 2 ends in `break'.  `t's other uses
          -- case 1, case 3/4's w4[] reads, case 6 and the shared tail --
          are untouched.
     C51  `b' holds two case-0 values after this, each written immediately
          before its only use, and `b' is DEAD at the fall-through into
          case 1 because case 1's first statement is
          `b = func_800A07D0(...)'.  `b' is not read anywhere in case 0
          before it is written.  C47's cancelled pair rides along on `b'
          instead of `t2' and is still definitely-assigned (the line above
          it assigns `b').
     C52  a statement MOVE inside one basic block.  `w's only use is the
          `p + 0x28' store below it; the two statements it moves past are
          `b3 = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));' and
          `b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);', which
          neither read nor write `w' nor `D_80083780'.  (Both are calls, so
          they could in principle store to `D_80083780' -- but the whole
          body already reads `D_80083780' AFTER those calls in every arm,
          including case 1's tail and case 3/4, so no reading of this
          function treats that global as clobbered by them.)
     C53  `*((s16 *)p + 0x14)' and `*(s16 *)(p + 0x28)' are the SAME lvalue:
          `(s16 *)p + 0x14' scales by `sizeof(s16)' to `p + 0x28', the type
          is `s16' either way, and the alignment is the same.  It IS a
          device -- the indexed form is there for `MEM_IN_STRUCT_P' and
          nothing else -- but it is plain C and needs no device decision.

   THE LEGALITY OF EVERY ONE OF C24..C32, by inspection, because none of them
   is something a sweep can gate:
     C24  case 5's `o' value (`*(u8 **)(c - 0x14)') dies at the end of the
          `if' condition; `q = c - 0x20;' is the next write of `q'.  `q's
          other values are in case 1's tail and case 6, different arms.
     C25  `g's D_800814A8 value dies at `g = *(u8 **)(g + 0x5C) + 0x20;'
          (the `while' test compares against `(u8 *)D_800814A8' directly,
          not against the old `g'), and `g's other value is case 2's
          D_800E3D7C, a different arm.
     C26  `o' is used only in the else branch after C24, and case 5 is in
          the `if' branch -- fully disjoint.
     C28  `t' is dead on entry to case 3/4 (nothing on the switch path sets
          it) and is reassigned in the shared tail after the `break'.
     C29  `n's last use in case 2 is the `if (n <= 0)' test, which precedes
          the tail block.
     C30  `e' is set only in case 5 and case 6 and is dead at both `break's;
          the shared tail assigns it first.
     C31  `n2' is used only in the shared tail after C29/C30, which case 6
          reaches by `break' and which assigns it first.  The value is a
          `*(u16 *)' read stored through `*(s16 *)', so the s16 name is
          width-exact.
     C32  `t' is dead at the shared tail after C30 moved the tail's `t' to
          `e'.

   ### THE FIRST VISIT'S LADDER AND MECHANISMS, 1135 -> 280, KEPT VERBATIM.
   Every figure below predates C21..C32, so every one of them is a STALE
   NEGATIVE in the sense the brief means: the allocation has moved
   comprehensively since.  C25 is the proof -- 177 then, 131 now.

   THE LADDER.  Every figure is `built words / aligned rows', measured with
   aligndiff on the onefunc standalone (which reproduces the unit exactly
   here), each line cumulative on the one above unless marked ALONE.

   | change                                                     | words | rows |
   | the park as it arrived (agent-h208/h253)                   | 1135  | 550  |
   | C1  case 0: `w = D_80083780' moved DOWN to after `e ='     | 1134  | 550  |
   | C1b case 0: ... moved to just BEFORE `e =' instead         | 1134  | 548  |
   | C2  case 1 tail: `q = (u8 *)D_800814A8' local, hoisted     | 1134  | 513  |
   | C3  case 2 tail: `g = D_800E3D7C' local, first in block    | 1133  | 518  |
   | C4  case 6: one `t = *(s16 *)(p + 0x38)' for the 0x80 clamp| 1133  | 519  |
   | C5  case 6: `e = *(u16 *)((u8 *)m + 0xA)' split out        | 1130  | 541  |
   | C6  case 2 tail: `n2 = *(u16 *)(g + 0x2A)' split out       | 1129  | 535  |
   | C7  ... with `((u32)n2 >> 9)' so it is `srl' and not `sra' | 1129  | 535  |
   | C8  case 0: second trig call split out as `t = func_...()' | 1130  | 533  |
   | C9  follower: `o += 0x20;' not `q = o + 0x20;'             | 1130  | 530  |
   | C10 case 3/4: cancelled `v++; v--;' before the            | 1130  | 357  |
   |     `if (*(s16 *)(D_800E3D7C + 0x88) < v->+0xA)' statement |       |      |
   |     ^^ THE WORD-EXACT BODY.  To get back to it from the    |       |      |
   |        body below: undo C11 (rename case 0's `b' back to   |       |      |
   |        `e', 4 occurrences), undo C13 (drop the `s++; s--;' |       |      |
   |        pair), and move `w = D_80083780;' back to AFTER the |       |      |
   |        two `func_80064584' statements.                      |       |      |
   | C11 case 0: `e' RENAMED TO `b' -- a CROSS-VALUE MERGE of   | 1132  | 325  |
   |     case 0's trig temp with cases 1/2/6's bearing.          |       |      |
   |     **THIS IS WHAT CLOSES F2.**  +2 words, -32 rows.        |       |      |
   | C12 case 0: `w = D_80083780;' moved BEFORE the two calls   | 1131  | 327  |
   |     (on top of C11 -- 2 rows WORSE alone, 1 word closer)    |       |      |
   | C13 shared tail: cancelled `s++; s--;' before              | 1131  | 321  |
   |     `t += (0x2000 - t) >> 2;'                               |       |      |
   | C14 case 0: cancelled `v++; v--;' before                   | 1130  | 318  |  [NOT the body: C22 dropped it, C21 replaced it]
   |     `b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));'       |       |      |
   |     **CLOSES F1**: word-exact AND 8 saves AND a flat jal    |       |      |
   |     pairing.  refsweep found it; verified by hand.          |       |      |
   | C15 case 3/4: `e' RENAMED TO `b' at the `w4[0x25]' site     | 1130  | 313  |
   |     (second cross-value merge; `b' dies at                   |       |      |
   |      `*(u8 *)(p + 0x98) = b;' before `e' is set, so the      |       |      |
   |      ranges are disjoint by inspection)                      |       |      |
   | ALONE-ish: the SAME merge extended to case 5's three `e'    | 1130  | 316  |
   |     sites as well -- 3 rows WORSE, so case 5 keeps `e'       |       |      |
   | ALONE: `p++; p--;' before `D_800269F8++;' on the C14 body   | 1130  | 466  |
   |     -- +148 rows.  `p' must NOT outrank `v' here.            |       |      |
   | C16 case 2 tail: `g = D_800E3D7C;' moved BELOW              | 1130  | 298  |
   |     `*(s16 *)(p + 0x34) = 4;'  (stmtsweep, aliasing cleared  |       |      |
   |      below)                                                  |       |      |
   | C17 `s16 n2;' instead of `s32 n2;'  (widthsweep)            | 1130  | 292  |
   | C18 follower: cancelled `o++; o--;' before                  | 1130  | 283  |
   |     `m = *(UnkVec **)(o + 0x8);'   (refsweep)                |       |      |
   | C19 shared tail: cancelled `s++; s--;' before               | 1130  | 281  |
   |     `s->unk_0C[0] = n2;'   (refsweep; this is a SECOND `s'   |       |      |
   |     pair, the first being C13)                              |       |      |
   | C20 shared tail: `do { s->unk_20 = t; } while (0);'          | 1130  | 280  |  [NOT the body: C44 dropped it]
   |     (devsweep; the ONE device of its six finds that is both  |       |      |
   |      SAFE and worth anything -- no condition variable at     |       |      |
   |      all, so there is nothing to gate)                      |       |      |
   | ALONE: `if (p)' duplicated arm around                       | 1130  | 281  |
   |     `t += (0x2000 - t) >> 2;' -- INERT, and inert again      |       |      |
   |     STACKED on C20 (280).  devsweep scored it -7 on a body   |       |      |
   |     that did NOT carry C13's `s++; s--;' at the same         |       |      |
   |     statement: the two are ALTERNATIVES at one site and C13  |       |      |
   |     is the cheaper spelling.  `p' IS a parameter, so this    |       |      |
   |     one is SAFE -- it is just worth nothing here.            |       |      |
   |                                                            |       |      |
   | --- F1 variants, all measured on top of C1b..C7 ---        |       |      |
   | case 0 `D_80083780' INLINE at both uses, no `w'            | 1128  | 539  |
   |   (puts the `lui' in the delay slot, which is the target's |       |      |
   |    placement, but gcc then folds `%lo(+2)'/`%lo(+6)' into   |       |      |
   |    the two `lhu' and emits NO `addiu' -- one word SHORT)   |       |      |
   | C8 + `w = D_80083780' BEFORE `e = func_80064584(...)'      | 1129  | 535  |
   | C8 + `w = D_80083780' BETWEEN the two split calls          | 1129  | 537  |
   | C8 + `w = D_80083780' AFTER both (= C8 as written)         | 1130  | 533  |

   WHAT EACH CHANGE ACTUALLY DID -- the mechanism, measured, not guessed.

   C1/C1b.  THE PARKED BODY MATERIALISED &D_80083780 BEFORE case 0's FIRST
   CALL.  `w = D_80083780;' as case 0's first statement emits `lui'+`addiu'
   at words 49/50, ahead of `jal func_8003DE58'; the target has no address
   there at all.  Moving the statement below the call is worth 1 word, and
   putting it immediately BEFORE `e = func_80064584(...)' rather than after
   is worth 2 rows more at the same word count.  THREE POSITIONS WERE
   MEASURED: first statement 1135, before `e =' 1134/548, after `e ='
   1134/550.  None of the three reproduces the target's SPLIT pair (see F1).

   C2.  THE 37-ROW CHANGE, AND IT IS WHAT FIRST BOUGHT THE EIGHTH REGISTER.
   case 1's tail block ends `*(s16 *)((u8 *)D_800814A8 + 0xA6) =
   *(u16 *)((u8 *)D_800814A8 + 0xA6) - 1;'.  D_800814A8 is a POINTER global,
   so that is `lw' the pointer, `nop', `lhu', `nop'.  The target loads the
   pointer SEVEN insns earlier, into the load-delay slot after
   `lhu $v1, 0x6($a0)' (80025194 region), so neither `nop' exists.  Writing
   `q = (u8 *)D_800814A8;' as a statement near the top of the block and using
   `q' twice gives the load its own early position: -2 words, -37 rows, AND
   the prologue grew to EIGHT saves.  That is the only change measured here
   that moved the save count up, and it is the lever to re-try for F2.

   C3/C6.  case 2's tail block reads `*(u16 *)(D_800E3D7C + 0x2A)' twice and
   stores to D_80026B28 between them.  Same shape: `g = D_800E3D7C;' first in
   the block hoists the pointer load (-1 word), and splitting the SECOND read
   out as `n2 = *(u16 *)(g + 0x2A);' ahead of `D_80026B28 = 0;' lets the
   `lui'/`sh' of D_80026B28 fill that read's load delay (-1 word), which is
   exactly the target's order at 80025A6C..80025A74: lhu, lui, sh, srl, andi.
   C6 ALONE IS A 6-ROW REGRESSION AND STILL CORRECT; keep it.
   C7: `n2' is `s32', so `(n2 >> 9)' is `sra' and the target has `srl'.
   `((u32)n2 >> 9) & 7' is the spelling.  Word-neutral, and the row count
   does not move because aligndiff was already charging that word.

   C4.  case 6's final 0x80 clamp read `*(s16 *)(p + 0x38)' in the `abs' and
   again in both ternary arms.  The abs read compiles to `lh' and the arms'
   reads to `lhu' (the result is stored as `s16', so the top bits are dead),
   so cse cannot unify them and the body emits BOTH loads.  The target has
   ONE `lh $v1, 0x38($s4)' at 80025898 feeding the `subu' AND both
   `addiu $v1, +/-0x80'.  `t = *(s16 *)(p + 0x38);' before the `if', then
   `abs(b - t)' and `t + 0x80 : t - 0x80', reproduces it.  Word-neutral alone
   (it trades an `lhu' for a `nop') and it is still the target's shape; it is
   a PAIR with C5, which is the change that collects the words.

   C5.  THE THREE-WORD CHANGE, AND THE ONLY ONE THAT MOVED MORE THAN ITS OWN
   REGION.  In case 6's `if (n == 0)' arm the parked body wrote
       v->unk_14 = 0;
       *(s16 *)((u8 *)v + 0xA) = *(u16 *)((u8 *)m + 0xA) - 0x40;
   which emits `sw $zero', then `lhu' + `nop'.  The target (8002590C) emits
   `lhu $v0, 0xA($s3)' FIRST, then `sw $zero, 0x14($s5)' into the load delay,
   then `addiu -0x40', then `sh'.  Splitting the LOAD ONLY --
       e = *(u16 *)((u8 *)m + 0xA);
       v->unk_14 = 0;
       *(s16 *)((u8 *)v + 0xA) = e - 0x40;
   -- reproduces that order exactly.  Worth 1 word in its own region; it took
   the body from 1133 to 1130 because it ALSO dropped the eighth save C2 had
   bought.  Splitting the whole expression (`e = *(u16 *)((u8 *)m + 0xA) -
   0x40;') was not measured and is the obvious next variant.

   THE TWO FAULTS, WITH THE MEASUREMENT THAT PINS EACH.

   C8.  THE WORD-EXACTNESS CHANGE.  case 0's first big statement embeds the
   SECOND func_80064584 call inside the expression that also reads
   `*(u16 *)(w + 0x2)'.  Splitting that call out --
       e = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));
       t = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);
       w = D_80083780;
       *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28)
                            + ((*(u16 *)(w + 0x2) - (e >> 4)) + (t >> 4));
   -- gives `w = D_80083780;' a statement position AFTER BOTH CALLS, which is
   where the target's `addiu %lo' is.  +1 word, -2 rows, and it is what makes
   the body word-exact.  A `jal' does NOT end a basic block in gcc 2.7.2's
   `find_basic_blocks', so sched1 is free to place either half of the address
   pair on either side of a call; this is a sched1 priority question and not a
   block-structure one, which is why STATEMENT POSITION is the lever here.

   C11.  THE CHANGE THAT CLOSED F2, AND NO SWEEP CAN FIND IT.  case 0's two
   trig results were a local `e'; cases 1, 2 and 6 use `b' for the
   func_800A07D0 bearing.  RENAMING case 0's `e' TO `b' -- one variable
   carrying two unrelated values in arms that case 0 FALLS THROUGH between --
   is what puts the eighth callee-saved register in the frame:
       before: sw/lw deltas -1/-1, prologue ra,s5,s4,s3,s2,s1,s0 (7)
       after:  sw/lw deltas  0/0,  prologue ra,s6,s5,s4,s3,s2,s1,s0 (8)
   +2 words (the save/restore pair) and -32 rows, and after it the jal
   pairing collapses from two fault regions to one.
   **partsweep WILL NOT PROPOSE THIS.**  Its docstring says it never merges
   sites holding DIFFERENT values, because that is legal only when the live
   ranges are provably disjoint and it cannot prove that.  Here they are
   disjoint by inspection: case 0's last read of the trig result is in the
   `*(s16 *)(p + 0x2A) = ...' statement, and case 1's first write of `b' is
   `b = func_800A07D0(...)' at the top of case 1, with nothing in between.
   So the merge is safe, it is invisible to every sweep in tools/decomp, and
   it was worth the whole of F2.  **Look for the other cross-value merges in
   this body by hand** -- `t', `n2', `e', `q' and `g' are all carrying more
   than one value now and the partition is nowhere near searched.


   F1 -- CASE 0's ADDRESS PAIR WILL NOT SPLIT.
   **[THIRD VISIT, 2026-12-01: THIS WHOLE SECTION'S CONCLUSION IS WRONG AND
   F1 IS CLOSED.  C52 -- `w = D_80083780;' moved DOWN to just after
   `b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);' -- puts the
   `lui' in the second jal's delay slot and the `addiu' after the third,
   byte-identical to the target.  It IS a statement-position problem and it
   WAS a sweep target; the nine spellings below were all measured before
   C49/C50/C51 moved the allocation.  Read it as history.]**
   Target, 80024EC8..80024EF0:
       jal  func_80064584
       lui  $s1, %hi(D_80083780)      <- the jal's DELAY SLOT
       ... lw/nop/lh/addu ...
       jal  func_80064584
       addiu $a0, $a0, -0x400         <- that jal's delay slot
       addiu $s1, $s1, %lo(D_80083780)
       sra  $s0, $s0, 4
       lhu  $v1, 0x2($s1)             ... and later lhu $a0, 0x6($s1)
   So the HIGH is scheduled before the first call and the LO_SUM after the
   second, and ONE register holds the full address for both uses.  Three
   spellings were measured and none of them splits the pair:
     - `w = D_80083780;' before `e ='   -> lui BEFORE the jal, addiu IN the
       slot, plus a load-delay `nop' 16 insns later.  +1 word.  (1129/535)
     - `w = D_80083780;' after `e ='    -> both at the use.  +1 word. (1134
       on the then-current body, 550 rows)
     - D_80083780 INLINE at both uses   -> `lui' lands IN the delay slot,
       which is the target's placement, but gcc then folds `%lo(D_80083780+2)'
       and `%lo(+6)' into the two `lhu' and emits NO `addiu' at all, so the
       body is one word SHORT.  1128/539.
   AND THE SCHED DUMP SAYS WHY, SO DO NOT SWEEP FOR IT.  `dump.sh' on the
   body below, `.sched', insn 169:

       (insn 169 165 170 (set (reg:SI 157)
               (high:SI (symbol_ref:SI ("D_80083780")))) 157 {high}
           (insn_list:REG_DEP_ANTI 165 (nil)))
       (insn 170 169 174 (set (reg/v:SI 96)
               (lo_sum:SI (reg:SI 157) (symbol_ref:SI ("D_80083780")))) ...)

   insn 165 is the second `jal func_80064584'.  **EVERY INSN AFTER A CALL
   CARRIES A `REG_DEP_ANTI' ON THAT CALL** -- insns 169, 170, 172 and 174 all
   do, and there are 9 such edges on insn 165 alone -- so sched1 CANNOT move
   anything across a `jal' in this compiler, in either direction.  The HIGH
   and the LO_SUM are emitted ADJACENT by movsi's split (the HIGH into its own
   fresh pseudo, which is why this body's pair is two registers, `lui $v1' /
   `addiu $s2, $v1' where the target has the one-register `lui $s1' /
   `addiu $s1, $s1'), and no statement position can put them on opposite sides
   of two calls.  Reorg cannot do it either: it filled jal#1's slot with the
   LO_SUM (the insn immediately before the call) in every spelling where the
   pair sits before jal#1, and the HIGH is in a CALLER-SAVED register, so it
   is not a candidate for a slot across a call.
   SO F1 IS NOT A STATEMENT-POSITION PROBLEM AND NOT A SWEEP TARGET.
   **[WRONG -- see the bracketed note at the head of this section.  It is
   exactly a statement-position problem, and C52 is the position.]**  The
   target's shape needs the HIGH and the LO_SUM to come from DIFFERENT SOURCE
   CONSTRUCTS -- most plausibly a SECOND reference to D_80083780 before jal#1
   whose HIGH cse then shares with the LO_SUM after jal#2 (cse records the
   `REG_EQUAL (high (symbol_ref "D_80083780"))' note on insn 169, so it can
   do this).  Untested spellings for that: a reference to D_80083780 in the
   preceding `func_8003DE58' statement's arguments; or `w' and a second
   pointer local both assigned the symbol on either side of the calls (cse
   will turn the second into a plain `move' if `w' is still live, so the
   first one has to DIE before the calls, which no reading of this arm
   supports).  **F1 WAS CLOSED WITHOUT ANY OF THAT, BY C14** -- a cancelled
   `v++; v--;' pair before case 0's first `func_80064584' statement, which
   changes `v's reference count and nothing else, and the `lui' went into
   the delay slot on its own.  So the whole derivation above is CORRECT about
   the mechanism (sched1 cannot cross a call; reorg picks the insn before the
   branch) and WRONG about the conclusion that no spelling reaches it: the
   reachable lever was the ALLOCATION, not the statement position.  Record
   that as the lesson -- a mechanism proof bounds the pass you reasoned
   about, not the search space.  The nine-spelling table below is still the
   right map of the statement-position axis, and it is still a dead end on
   its own.

   NINE F1 SPELLINGS, ALL MEASURED.  The first five are on the pre-C11 body
   (7 saves) and the last four on the body below (8 saves); re-measure
   anything you inherit, because C11 changed the allocation under all of it.
       pre-C11:  `w =' first statement of case 0              1135 / 550
       pre-C11:  `w =' before the first `func_80064584'        1129 / 535
       pre-C11:  `w =' between the two split calls             1129 / 537
       pre-C11:  `w =' after both calls                        1130 / 533
       pre-C11:  D_80083780 inline at both uses                1128 / 539
       post-C11: `w =' after both calls                        1132 / 325
       post-C11: `w =' before the first call  [NOT the body; and see
         C52 -- moving `w =' DOWN is what closes F1]   1131 / 327
       post-C11: `w =' between the two calls                   1131 / 329
       post-C11: `w =' first statement of case 0               1132 / 329
       post-C11: D_80083780 inline at both uses                1130 / 479
   The inline form is WORD-EXACT post-C11 and **152 rows worse**: folding
   `%lo' into the two `lhu' removes the pointer local entirely and the
   eighth callee-saved register goes with it.  A rank on word count alone
   picks it.  Do not.


   THE OLD HEADER'S REMAINING F2 NOTES, kept because they are still true:
   Read off the target listing, the callee-saved assignments are
     $s4 = p, $s5 = v, $s6 = s   (the three parameters)
     $s0 = case 0's `e' (the trig result: addu $s0,$v0,$zero / sra $s0,$s0,4)
     $s1 = case 0's `w' (&D_80083780), and case 6's `q'
          (`addiu $s1, $a0, -0x20' at 800259B0, used at 80025A08/80025A14)
     $s2 = case 0's %hi(D_800E3D7C), and case 6's `b'
     $s3 = `m', EVERYWHERE (80025748, 800257F8, 8002590C, 8002594C, 80025974,
          800259EC, 80025ACC, 80025DDC -- case 5, case 6 and the follower half)
   This body assigns $s3 = p, $s4 = v, $s5 = s and only THREE temps
   ($s0,$s1,$s2).  So the deficit is not "a register the body does not need":
   it is that FOUR allocnos outrank the three parameters in `allocno_compare'
   in the target and only THREE do here, and `find_reg' hands out $s0, $s1,
   ... in register order to whoever is assigned first.  NO ARM NEEDS FOUR
   TEMPS AT ONCE -- case 6, the densest, uses $s1/$s2/$s3 -- so looking for
   the arm that needs four (which the previous header proposed, and proposed
   compiling the arms one at a time to find) IS THE WRONG EXPERIMENT and
   that is why it found nothing.
   The quantity to promote is `m'.  allocno_compare's key is
   `floor_log2(refs)*refs*10000/live_length' and `reg_n_refs += loop_depth'
   per reference (flow.c:2128), so the levers are a cancelled `m++; m--;' or
   a `do { } while (0)' around an `m' reference -- and C2 is the measured
   proof that this body's save count MOVES: adding `q' took it from 7 to 8.
   All three parameters are pointers, so `nominal_mode == passed_mode' and
   each already carries the `REG_EQUIV' doubling (local-alloc.c:1101-1105);
   the parameter-width lever is NOT available here.


   STILL-VALID FACTS INHERITED FROM agent-h208, re-checked where cheap.
   (1) THE TRAIL SHIFT IS A ONE-ITERATION LOOP written
       `for (i = 0; i >= 0; i--)' over an 8-byte align-2 struct.  A pointer
       cursor is 1143/687 and counting up is 1143/695.  UNTOUCHED, and words
       0..27 of this body are now byte-exact against the target.
   (2) EVERY `-1' COUNTDOWN LOCAL IS `s16', not `s32' (six sites).  `s32'
       loses a word at every one: 1139/620 against the then-current 1135/550.
   (3) EACH BEARING CLAMP IS A TERNARY WITH ONE STORE, not a nested if/else
       with a store per arm (1141/575).  C4 refines this for case 6 ONLY: the
       clamp still has one store, but the read it tests is now a local.
       Cases 1 and 2 keep the memory form and are byte-exact.
   (4) THE DIVISIONS BY 16 DIVIDE A VARIABLE, not a literal: `dv = 0x10;
       *(s16 *)(p + 0x34) = dv; ... / dv'.  Reading the divisor back as
       `*(s16 *)(p + 0x34)' is 1136/553.  UNTOUCHED.
   (5) D_80083780 NEEDS u8 * LOCALS, ONE PER SITE, in case 3/4 -- one shared
       local for both sites there is 1146/596 against 1137/563.  UNTOUCHED.
       Case 0 is the EXCEPTION: there the target shares ONE register for both
       the +0x2 and the +0x6 read (lhu 0x2($s1) / lhu 0x6($s1)), so case 0
       keeps its single `w'.
   (6) func_800A07D0 IS TAKEN AS `s16' HERE and as the `s32' alias
       `func_800A07D0i' by the landed func_s62_80025F54 in the same unit.
       Both declarations coexist; do not unify them.
   (A) func_s62_80024938 IS CALLED WITH FIVE ARGUMENTS, twice, the fifth
       being `(rand() & 3) | 4' stored to 0x10($sp) at 80025770 and 80025A04.
       The landed definition in csrc/ovl_dng_s62.c has FOUR parameters.  This
       is carried by the __asm__ ALIAS `func_s62_80024938_5' in the block
       below; csrc/ IS NOT TO BE WIDENED.  Widths read off the listing:
       (s16, s16, s16, s16, s32) -- the first four are `lh', the fifth is a
       whole `sw' with no sll/sra.
   (B) THE FOLLOWER HALF'S `D_8000001E' IS NOT A SYMBOL.  splat names
       `lui $a0, 0x8000' as `%hi(D_8000001E)'; the pair is the 0x80000000 bit
       being ORed back onto the stored link, and `%lo(D_8000000C)' /
       `%lo(D_80000008)' / `%lo(D_80000020)' are plain +0xC/+0x8/+0x20
       displacements.  Declare none of them.
   (C) `rand' IS func_80069EF8 AND TAKES NO ARGUMENT.  m2c's
       `func_80069EF8(temp_a0_4)' and `func_800A56E0(0x300, temp_a1)' are
       both scheduling artefacts (the value is dead after the call, and `$a1'
       is never set).
   (D) JUMP TABLE jtbl_s62_80024020: 17 .word, cases {0..16}, bare
       `sltiu $v0, $v1, 0x11' with no minval subtraction, address 0 mod 8.
       Cases 7..15 and the range-check `beqz' all go to .Ls62_80025C6C, which
       is ALSO the code physically after the switch -- so the body needs NO
       `default:' label and 7..15 must NOT be written as empty `break' arms.
       Case 0 falls through into case 1.  jtcheck agrees.

   [STALE, kept for the record: this was the FIRST visit's "what was not
   re-run" note.  Everything in it has since been re-run twice; see "EVERY
   SWEEP RE-RUN ON THE FINAL 61-ROW BODY" above.  Every "measured and
   rejected" figure in the FIRST VISIT'S tables was taken on a body between
   1135/550 and 1130/280 and is only valid there -- C25 is the worked proof
   (177 on the 175-row body, 131 on the 134-row body), and C44 is the other
   one (a device worth +1 that became -4).]

DECLARATIONS
extern u8 D_80026BD4[];
extern u8 D_80082E80[];
extern u8 *D_800E3D7C;
extern u8 *D_800E3D18;
extern s16 D_80083228;
s16 func_800A07D0(s16, s16, s16, s16);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
void func_800B8D64(s32, s32, s32);
void func_s62_800262F4(u8 *s, s16 *b, s16 lo, s16 hi);
void func_s62_800263C0(u8 *s, s16 d);
u8 *func_s62_80026444(u8 *p);
s32 func_s62_80026694(void *a, u8 *b, s16 c, s32 d);
UnkNode *func_s62_80024938_5(s16, s16, s16, s16, s32) __asm__("func_s62_80024938");
typedef struct UnkDngS62Trail
{
    s16 h[4];
} UnkDngS62Trail;
END DECLARATIONS
   Everything else is already in csrc/ovl_dng_s62.c's declaration block:
   D_80083780, D_80026BC8, D_80027C94, D_80027C96, D_80027C98, D_800269D0,
   D_800814A8, D_80026B28, func_800A56E0, func_8003DE58, func_8004491C and
   the forward declarations of the in-unit callees. */
void func_s62_80024DAC(u8 *p, UnkVec *v, UnkSlot *s)
{
    u8 *g;
    u8 *o;
    u8 *q;
    u8 *q2;
    UnkVec *m;
    UnkSlot *r;
    s32 i;
    s32 b;
    s32 b2;
    s32 b3;
    s32 b4;
    s32 b5;
    s32 b6;
    s32 e;
    s32 t;
    s32 t3;
    s16 n;
    s16 dv;
    s16 n2;
    u8 *w;
    u8 *w5;
    u8 *w2;
    u8 *w3;
    u8 *w4;
    s16 sp20[3];

    D_800269F8++;
    for (i = 0; i >= 0; i--)
    {
        *(UnkDngS62Trail *)(p + 0x50 + i * 8) = *(UnkDngS62Trail *)(p + 0x48 + i * 8);
    }
    *(s16 *)(p + 0x48) = *(u16 *)((u8 *)v + 0x2);
    *(s16 *)(p + 0x4A) = *(u16 *)((u8 *)v + 0x6);
    *(s16 *)(p + 0x4C) = *(u16 *)((u8 *)v + 0xA);
    if (*(s32 *)(p + 0x20) == 0)
    {
        switch (*(s16 *)(p + 0x30))
        {
        case 0:
            func_8003DE58(
                *(u8 **)((((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C) +
                         (s32)D_800E3D18),
                (UnkSlot *)D_80082E80, (s16 *)(p + 0x28), 0);
            s++;
            s--;
            b3 = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));
            b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);
            w = D_80083780;
            b++;
            b--;
            *((s16 *)p + 0x14) = *(u16 *)(p + 0x28) + ((*(u16 *)(w + 0x2) - (b3 >> 4)) + (b >> 4));
            b4 = func_800644B8(*(s16 *)(D_800E3D7C + 0x2A));
            *((s16 *)p + 0x15) =
                *(u16 *)(p + 0x2A) +
                ((*(u16 *)(w + 0x6) - (b4 >> 4)) +
                 (func_800644B8(*(s16 *)(D_800E3D7C + 0x2A) - 0x400) >> 4));
            b5 = *(u16 *)(p + 0x2C) - 0x50;
            *(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88) + b5;
            dv = 0x10;
            *(s16 *)(p + 0x34) = dv;
            v->unk_14 = ((*(s16 *)(p + 0x2C) - *(s16 *)((u8 *)v + 0xA)) << 16) / dv;
            *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
            /* fall through */
        case 1:
            b = func_800A07D0(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6), *(s16 *)(p + 0x28),
                              *(s16 *)(p + 0x2A));
            t = *(u16 *)(p + 0x38);
            *(s16 *)(p + 0x38) = ((t & 0x800) != 0) ? (t | 0xF800) : (t & 0x7FF);
            b = ((b & 0x800) != 0) ? (b | -0x800) : (b & 0x7FF);
            if (__builtin_abs(*(s16 *)(p + 0x38) - b) > 0x800)
            {
                *(s16 *)(p + 0x38) = (b & -0x1000) | (*(u16 *)(p + 0x38) & 0xFFF);
            }
            t = *(s16 *)(p + 0x38);
            if (__builtin_abs(b - t) > 0x80)
            {
                *(s16 *)(p + 0x38) = (*(s16 *)(p + 0x96) != 0) ? (t + 0x80) : (t - 0x80);
            }
            else
            {
                *(s16 *)(p + 0x38) = b;
            }
            v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
            v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
            n = *(u16 *)(p + 0x34) - 1;
            *(s16 *)(p + 0x34) = n;
            if (n <= 0)
            {
                *(s16 *)((u8 *)v + 0xA) = *(u16 *)(p + 0x2C);
                *(s16 *)(p + 0x34) = 0;
                v->unk_14 = 0;
            }
            *(s16 *)((u8 *)D_800814A8 + 0x96) = 2;
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            if (__builtin_abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)(p + 0x28)) < 0x40 &&
                __builtin_abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)(p + 0x2A)) < 0x40 &&
                __builtin_abs(*(s16 *)((u8 *)v + 0xA) - *(s16 *)(p + 0x2C)) < 0x40)
            {
                func_8003DE58(
                    *(u8 **)((((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C) +
                             (s32)D_800E3D18),
                    (UnkSlot *)D_80082E80, (s16 *)(p + 0x28), 0);
                w5 = D_80083780;
                *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) + *(u16 *)(w5 + 0x2);
                q2 = (u8 *)D_800814A8;
                *(s16 *)(p + 0x2A) = *(u16 *)(p + 0x2A) + *(u16 *)(w5 + 0x6);
                t = *(u16 *)(p + 0x2C) - 0x50;
                *(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88) + t;
                *(s16 *)(q2 + 0xA6) = *(u16 *)(q2 + 0xA6) - 1;
                *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
            }
            break;
        case 2:
            b = func_800A07D0(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6), *(s16 *)(p + 0x28),
                              *(s16 *)(p + 0x2A));
            b6 = *(u16 *)(p + 0x38);
            *(s16 *)(p + 0x38) = ((b6 & 0x800) != 0) ? (b6 | 0xF800) : (b6 & 0x7FF);
            b = ((b & 0x800) != 0) ? (b | -0x800) : (b & 0x7FF);
            if (__builtin_abs(*(s16 *)(p + 0x38) - b) > 0x800)
            {
                *(s16 *)(p + 0x38) = (b & -0x1000) | (*(u16 *)(p + 0x38) & 0xFFF);
            }
            b6 = *(s16 *)(p + 0x38);
            if (__builtin_abs(b - b6) > 0x80)
            {
                *(s16 *)(p + 0x38) = (*(s16 *)(p + 0x96) != 0) ? (b6 + 0x80) : (b6 - 0x80);
            }
            else
            {
                *(s16 *)(p + 0x38) = b;
            }
            v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
            v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
            n = *(u16 *)(p + 0x34) - 1;
            *(s16 *)(p + 0x34) = n;
            if (n <= 0)
            {
                *(s16 *)((u8 *)v + 0xA) = *(u16 *)(p + 0x2C);
                *(s16 *)(p + 0x34) = 0;
                v->unk_14 = 0;
            }
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            *(s16 *)((u8 *)D_800814A8 + 0x96) = 2;
            if (__builtin_abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)(p + 0x28)) < 0x20 &&
                __builtin_abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)(p + 0x2A)) < 0x20)
            {
                *(s16 *)(p + 0x34) = 4;
                g = D_800E3D7C;
                *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
                *(s16 *)((u8 *)D_800814A8 + 0x96) = 0;
                *(s16 *)(p + 0x38) = *(u16 *)(g + 0x2A);
                n = *(u16 *)(g + 0x2A);
                D_80026B28 = 0;
                *(s16 *)(p + 0x44) = ((u32)n >> 9) & 7;
            }
            break;
        case 3:
        case 4:
            if (func_8003DE58((u8 *)((UnkSlot *)D_80082E80)->unk_08, (UnkSlot *)D_80082E80, sp20,
                              0) != NULL)
            {
                if (*(s16 *)(p + 0x30) == 3)
                {
                    w2 = D_80083780;
                    func_800B8D64(*(s16 *)(w2 + 0x2) + sp20[0], *(s16 *)(w2 + 0x6) + sp20[1],
                                  *(s16 *)(w2 + 0xA) + sp20[2]);
                    *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
                }
                w3 = D_80083780;
                func_s62_80024B2C(*(u16 *)(w3 + 0x2) + *(u16 *)&sp20[0],
                                  *(u16 *)(w3 + 0x6) + *(u16 *)&sp20[1],
                                  *(u16 *)(w3 + 0xA) + *(u16 *)&sp20[2],
                                  *(s16 *)(D_800E3D7C + 0x2A), 0);
            }
            v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
            v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
            *(s16 *)((u8 *)v + 0x16) = 0x16;
            *(s32 *)((u8 *)v + 0x0) += v->unk_0C;
            *(s32 *)((u8 *)v + 0x4) += v->unk_10;
            *(s32 *)((u8 *)v + 0x8) += v->unk_14;
            if (*(s16 *)(D_800E3D7C + 0x88) < *(s16 *)((u8 *)v + 0xA))
            {
                *(s16 *)((u8 *)v + 0xA) = *(u16 *)(D_800E3D7C + 0x88);
            }
            n = *(u16 *)(p + 0x34) - 1;
            *(s16 *)(p + 0x34) = n;
            if (n <= 0)
            {
                w4 = D_80082E80;
                t = w4[0x24];
                *(s16 *)(p + 0x40) = t;
                *(u8 *)(p + 0x98) = t;
                t = w4[0x25];
                *(s16 *)(p + 0x30) = 5;
                *(s16 *)(p + 0x46) = 3;
                *(s16 *)(p + 0x34) = 0;
                *(s16 *)(p + 0x42) = t;
                *(u8 *)(p + 0x99) = t;
                func_800A56E0(0x300);
            }
            break;
        case 5:
            v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
            v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
            v->unk_14 = 0;
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            b2 = *(s16 *)((u8 *)v + 0x2);
            if (b2 < 0)
            {
                b2 += 0x3F;
            }
            *(s16 *)(p + 0x40) = b2 >> 6;
            e = *(s16 *)((u8 *)v + 0x6);
            if (e < 0)
            {
                e += 0x3F;
            }
            e >>= 6;
            *(s16 *)(p + 0x42) = e;
            if (*(u8 *)(p + 0x98) != *(s16 *)(p + 0x40) || *(u8 *)(p + 0x99) != e)
            {
                o = (u8 *)D_800814A8;
                o = *(u8 **)(o + 0x5C) + 0x20;
                while (o != (u8 *)D_800814A8)
                {
                    q = *(u8 **)(o - 0x14);
                    if (*(u8 *)(q + 0x24) == *(s16 *)(p + 0x40) &&
                        *(u8 *)(q + 0x25) == *(s16 *)(p + 0x42) &&
                        __builtin_abs(*(s16 *)(o + 0x88) - *(s16 *)((u8 *)v + 0xA)) < 0x80)
                    {
                        q = o - 0x20;
                        o++;
                        o--;
                        if ((*(u16 *)(q + 0x1E) & 0x2000) == 0)
                        {
                            func_8009CE1C(o, 0xC, D_80027C96, 0xA,
                                          (s16)(*(u16 *)(p + 0x44) << 9), (u32)D_80027C98, 2);
                            m = *(UnkVec **)(o - 0x18);
                            func_s62_80024938_5(*(s16 *)((u8 *)m + 0x2), *(s16 *)((u8 *)m + 0x6),
                                                *(s16 *)((u8 *)m + 0xA), *(s16 *)(p + 0x38),
                                                (rand() & 3) | 4);
                            q++;
                            q--;
                            *(u16 *)(q + 0x1E) |= 0x2000;
                        }
                    }
                    o = *(u8 **)(o + 0x5C) + 0x20;
                }
                n = *(u16 *)(p + 0x46) - 1;
                *(u8 *)(p + 0x98) = *(u8 *)(p + 0x40);
                *(u8 *)(p + 0x99) = *(u8 *)(p + 0x42);
                *(s16 *)(p + 0x46) = n;
                if (n <= 0)
                {
                    *(s16 *)(p + 0x8A) = (rand() & 0x1F) + 0x10;
                    *(u32 *)(p + 0x9C) = 0;
                    *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
                }
            }
            break;
        case 6:
            if (*(u32 *)(p + 0x9C) != 0)
            {
                m = *(UnkVec **)(*(u8 **)(p + 0x9C) - 0x18);
                b = func_800A07D0(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6),
                                  *(s16 *)((u8 *)m + 0x2), *(s16 *)((u8 *)m + 0x6));
                t = *(u16 *)(p + 0x38);
                *(s16 *)(p + 0x38) = ((t & 0x800) != 0) ? (t | 0xF800) : (t & 0x7FF);
                b = ((b & 0x800) != 0) ? (b | -0x800) : (b & 0x7FF);
                if (__builtin_abs(*(s16 *)(p + 0x38) - b) > 0x800)
                {
                    *(s16 *)(p + 0x38) = (b & -0x1000) | (*(u16 *)(p + 0x38) & 0xFFF);
                }
                n = *(u16 *)(p + 0x9A) - 1;
                *(s16 *)(p + 0x9A) = n;
                if (n <= 0)
                {
                    *(s16 *)(p + 0x9A) = 0x1E;
                    *(s16 *)(p + 0x38) = b;
                }
                t = *(s16 *)(p + 0x38);
                if (__builtin_abs(b - t) > 0x80)
                {
                    *(s16 *)(p + 0x38) = (*(s16 *)(p + 0x96) != 0) ? (t + 0x80) : (t - 0x80);
                }
                else
                {
                    *(s16 *)(p + 0x38) = b;
                }
                if (*(s16 *)(p + 0x34) != 0)
                {
                    n = *(u16 *)(p + 0x34) - 1;
                    *(s16 *)(p + 0x34) = n;
                    if (n == 0)
                    {
                        n2 = *(u16 *)((u8 *)m + 0xA);
                        v->unk_14 = 0;
                        *(s16 *)((u8 *)v + 0xA) = n2 - 0x40;
                        *(s16 *)(p + 0x8A) = 0;
                    }
                }
                else
                {
                    n = *(u16 *)(p + 0x8A) + 1;
                    *(s16 *)(p + 0x8A) = n;
                    *(s16 *)((u8 *)v + 0x16) = func_800644B8((n << 16) >> 9) >> 9;
                }
                if (__builtin_abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)((u8 *)m + 0x2)) < 0x20 &&
                    __builtin_abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)((u8 *)m + 0x6)) < 0x20)
                {
                    q = *(u8 **)(p + 0x9C) - 0x20;
                    func_8009CE1C(*(u8 **)(p + 0x9C), 0xC, D_80027C96, 0xA,
                                  (s16)(*(u16 *)(p + 0x44) << 9), (u32)D_80027C98, 2);
                    func_800A56E0(0x300);
                    func_s62_80024938_5(*(s16 *)((u8 *)m + 0x2), *(s16 *)((u8 *)m + 0x6),
                                        *(s16 *)((u8 *)m + 0xA), *(s16 *)(p + 0x38),
                                        (rand() & 3) | 4);
                    *(u16 *)(q + 0x1E) |= 0x2000;
                    *(u32 *)(p + 0x9C) = 0;
                    *(s16 *)(p + 0x8A) = (rand() & 0x1F) + 0x10;
                }
                v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
                v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
                if (*(s16 *)(p + 0x38) == b)
                {
                    v->unk_0C += v->unk_0C >> 1;
                    v->unk_10 += v->unk_10 >> 1;
                }
            }
            else
            {
                v->unk_14 = 0;
                n = *(u16 *)(p + 0x8A) - 1;
                *(s16 *)(p + 0x8A) = n;
                if (n <= 0)
                {
                    *(u8 **)(p + 0x9C) = func_s62_80026444(D_80082E80);
                    if (*(u32 *)(p + 0x9C) == 0)
                    {
                        *(s16 *)(p + 0x30) = 0x10;
                        *(s16 *)(p + 0x8A) = 8;
                    }
                    else
                    {
                        m = *(UnkVec **)(*(u8 **)(p + 0x9C) - 0x18);
                        *(s16 *)(p + 0x34) = 0x10;
                        t = *(s16 *)((u8 *)v + 0xA) + 0x40;
                        v->unk_14 = ((*(s16 *)((u8 *)m + 0xA) - t) << 16) / *(s16 *)(p + 0x34);
                        *(s16 *)(p + 0x9A) = 0x3C;
                    }
                }
                else
                {
                    *(s16 *)(p + 0x38) = *(u16 *)(p + 0x38) + 0x80;
                }
                v->unk_0C = func_80064584(*(s16 *)(p + 0x38)) << 8;
                v->unk_10 = func_800644B8(*(s16 *)(p + 0x38)) << 8;
            }
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            break;
        case 16:
            v->unk_0C -= v->unk_0C >> 3;
            v->unk_10 -= v->unk_10 >> 3;
            if (*(s16 *)(p + 0x3E) - 0x10 < *(s16 *)((u8 *)v + 0xA))
            {
                *(s16 *)((u8 *)v + 0xA) = *(u16 *)(p + 0x3E) - 0x10;
            }
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            s->unk_0C[0] -= s->unk_0C[0] / *(s16 *)(p + 0x8A);
            s->unk_0C[1] -= s->unk_0C[1] / *(s16 *)(p + 0x8A);
            s->unk_0C[2] -= s->unk_0C[2] / *(s16 *)(p + 0x8A);
            n = *(u16 *)(p + 0x8A) - 1;
            *(s16 *)(p + 0x8A) = n;
            if (n <= 0)
            {
                D_80027C94 = 0;
                *(u16 *)(p - 0x2) |= 0x8000;
                D_800814A0 |= 0x8000;
            }
            return;
        }
        s->unk_1A = func_800A07D0(0, 0, *(s16 *)((u8 *)v + 0xE), *(s16 *)((u8 *)v + 0x12)) - 0x400;
        e = *(u16 *)((u8 *)s + 0x1C);
        b = *(s16 *)((u8 *)v + 0x16) * 4;
        s->unk_16 = b + 0x400;
        s++;
        s--;
        e += (0x2000 - e) >> 2;
        t3 = s->unk_0C[0] + 8;
        s++;
        s--;
        e++;
        e--;
        s->unk_0C[0] = t3;
        s->unk_1C = e;
        s->unk_20 = e;
        s->unk_1E = e;
        if ((u32)(t3 & 0xFF) >= 0x81)
        {
            *(u32 *)s->unk_0C = 0x808080;
        }
        else
        {
            s->unk_0C[1] += 8;
            s->unk_0C[2] += 8;
        }
        func_s62_80026694(p - 0x20, v, 8, 0x300);
        func_s62_800262F4((u8 *)s, (s16 *)(p + 0x36), *(s16 *)(p + 0x3C), *(s16 *)(p + 0x3A));
        func_s62_80026240(p, (u8 *)s->unk_00);
        if (s->unk_04 == *(s16 *)(p + 0x3A))
        {
            *(s16 *)(p + 0x36) = -1;
        }
        else if (s->unk_04 == *(s16 *)(p + 0x3C))
        {
            *(s16 *)(p + 0x36) = 1;
        }
        func_s62_8002470C(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6),
                          *(s16 *)((u8 *)v + 0xA), *(s16 *)(p + 0x38),
                          D_80026BD4[s->unk_04]);
    }
    else
    {
        o = (u8 *)(*(s32 *)(p + 0x20) | 0x80000000);
        if ((*(u16 *)(o + 0x1E) & 0x8000) != 0)
        {
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        r = *(UnkSlot **)(o + 0xC);
        o++;
        o--;
        m = *(UnkVec **)(o + 0x8);
        if ((*(s32 *)(p + 0x20) & 0x80000000) != 0)
        {
            o += 0x20;
            s->unk_1A = func_800A07D0(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6),
                                      *(s16 *)((u8 *)m + 0x2), *(s16 *)((u8 *)m + 0x6)) -
                        0x400;
            b = (*(s16 *)((u8 *)m + 0xA) - *(s16 *)((u8 *)v + 0xA)) * 10;
            s->unk_16 = b + 0x400;
            s->unk_14 = r->unk_14;
            *(s16 *)((u8 *)v + 0x2) = *(u16 *)(o + 0x50);
            *(s16 *)((u8 *)v + 0x6) = *(u16 *)(o + 0x52);
            *(s16 *)((u8 *)v + 0xA) = *(u16 *)(o + 0x54);
        }
        else
        {
            *(s16 *)((u8 *)v + 0x2) = *(u16 *)((u8 *)m + 0x2);
            *(s16 *)((u8 *)v + 0x6) = *(u16 *)((u8 *)m + 0x6);
            *(s16 *)((u8 *)v + 0xA) = *(u16 *)((u8 *)m + 0xA);
            s->unk_16 = r->unk_16;
            s->unk_18 = r->unk_18;
            s->unk_1A = r->unk_1A;
            s->unk_14 = r->unk_14;
        }
        s->unk_1C = r->unk_1C;
        s->unk_1E = r->unk_1E;
        s->unk_20 = r->unk_20;
        *(u32 *)s->unk_0C = *(u32 *)r->unk_0C;
        if (D_80026BC8[*(s16 *)(p + 0x88)] != 0)
        {
            func_s62_800263C0((u8 *)s, r->unk_04);
            func_s62_80026240(p, (u8 *)s->unk_00);
        }
    }
    *(s16 *)(p + 0x94) = *(u16 *)(p + 0x94) + 1;
}
