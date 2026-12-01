/* PARK: func_s62_80024DAC -- ovl_dng_s62 -- agent-s62-4dac, batch 62.
   Previous visits: agent-h208 (batch 35, first draft), agent-h253 (2026-11-26,
   declarations repair).

   STATE 2026-12-01: **WORD-EXACT AND STRUCTURALLY CLEAN.  built 1130 words
   / target 1130 words / 280 aligned differences**, reproduced by
   `parkcheck --splice' from committed csrc.  The park arrived at 1135 / 550.

   BOTH LENGTH FAULTS ARE CLOSED, and this is the first body of this function
   for which that is true:
     * the frame is the target's -- 8 saves, ra,s6,s5,s4,s3,s2,s1,s0 at
       0x28..0x44, `sw' and `lw' counts EQUAL to the target's;
     * the `jal' pairing over all 44 calls is FLAT -- zero delta at every
       call and at the tail -- so there is no bracketed length fault left
       anywhere in the body.
   partition at 1130/1130 (measured at 318 rows, one change before the body
   below): **275 register-only, 7 immediate/displacement, 8 opcode,
   28 position**, of which 2 are derivative branch displacements.
   The opcode histogram (candidate minus target, `li' folded into `addiu'
   and `move' into `addu') nets ZERO and reads:
       lh -1   lhu +2   nop -3   sll +1   sra +1
   -- so three delay slots this body FILLS that the target leaves empty, one
   `lh' the target has that this body spells as `lhu' + `sll' + `sra', and
   one spare `lhu'.  Those five are the only non-register instruction facts
   left; everything else is allocation.

   **THE NEXT AGENT'S WHOLE JOB, IN ONE SENTENCE: `v' IS IN $s2 AND BELONGS
   IN $s5, AND THAT ONE SWAP IS 126 OF THE 280 ROWS.**
   (Re-measured on the body below: `s2 -> s5' is still 126, so none of
   C16..C20 touched it.)
   Because the jal pairing is flat there is no length gap, so a POSITIONWISE
   register comparison is now valid, and it reads (candidate -> target,
   mnemonic-matched, counted):
       s2 -> s5  126      s1 -> s2  26      a0 -> v1  25      v0 -> v1  20
       v1 -> v0   12      a1 -> a0  11      s0 -> s1  10      s1 -> s0   9
   -- one dominant substitution and a long tail.  The prologue says it
   plainly:
       here:    p -> $s4   v -> $s2   s -> $s6
       target:  p -> $s4   v -> $s5   s -> $s6
   so `p' and `s' are ALREADY RIGHT and the register SET is already the
   target's ($s0..$s6 + ra, 8 saves).  Only `v' is misplaced.

   AND THE `.greg' DUMP SAYS EXACTLY WHY.  `dump.sh' on the 318-row body
   prints the `allocno_compare' order
     ;; 38 regs to allocate: 1109 92 836 91 95 89 256 407 84 85 81 559 677
        737 888 90 83 121 261 412 728 87 80 242 393 705 88 86 237 388 700
        950 996 96 82 1034 445 287
   and the callee-saved dispositions in that order:
     84 -> $s0 (idx 8)   85 -> $s1 (idx 9)   **81 -> $s2 (idx 10)**
     90 -> $s1 (15)      87 -> $s3 (21)      **80 -> $s4 (22)**
     88 -> $s0 (26)      **86 -> $s5 (27)**  96 -> $s3 (33)
     **82 -> $s6 (34)**  287 -> $s1 (37)
   reg 80 = `p', 81 = `v', 82 = `s'.  `v' is assigned TENTH -- ahead of `p'
   at 22 -- so it takes $s2, and reg 86 (which should be one of the four
   temps ahead of the parameters) is pushed out to $s5.  The target needs
   FOUR temps before all three parameters and has them; this body has three
   (84, 85, 87) plus `v' wedged in at position three.
   SO: **lower `v's priority to between `p's and `s's, or raise reg 86's
   above `p's.**  `allocno_compare's key is
   `floor_log2(refs)*refs*10000/live_length'; all three parameters are
   pointers, so `nominal_mode == passed_mode', each carries the
   `REG_EQUIV' note and each is priced at DOUBLE live length
   (local-alloc.c:1101-1105) -- the denominators are equal and the ORDER
   AMONG p/v/s IS PURELY REFERENCE COUNTS.  The target therefore has
   refs(p) > refs(v) > refs(s), and this body has refs(v) > refs(p).
   **`v' IS OVER-REFERENCED BY EXACTLY THE TWO CANCELLED PAIRS THAT BOUGHT
   THE STRUCTURE (C10 and C14), SO THE FIX IS NOT TO DELETE THEM** -- both
   are load-bearing, C10 for 173 rows and C14 for the whole of F1.  The two
   axes that remain:
     (a) RAISE reg 86.  Identify it (it is a `reg/v' in the `.sched' dump;
         pre-C11 the same slot was case 0's trig temp) and give it a
         cancelled pair or a `do { } while (0)'.  refsweep sweeps 20 names
         over ~7000 positions and is the right tool, but see the WARNING
         about its ranking key below.
     (b) MORE CROSS-VALUE MERGES, which no sweep will propose.  Two have
         landed already (C11, worth F2 and 32 rows; C15, worth 5) and the
         partition is nowhere near searched -- `t', `n2', `e', `q', `g',
         `w'/`w2'/`w3'/`w4' and `n' are all carrying more than one value or
         could.  The gate is only that the live ranges be disjoint BY
         INSPECTION; case 5's version of C15 is 3 rows worse and case 6's
         is ILLEGAL (`b' is live across `e' there, at
         `if (*(s16 *)(p + 0x38) == b)'), so check before measuring.
     Adding a pair to `p' does NOT work: `p++; p--;' before `D_800269F8++;'
     on the 318-row body is 466 rows, +148.  The order must be p THEN v,
     not p ahead of everything.
     TWO MORE CROSS-VALUE MERGES WERE MEASURED AND ARE **INERT** on the body
     below -- both exactly 292, so they are neither wins nor evidence:
       case 0's second trig temp `t' renamed to `e'        1130 / 292
       case 0's divisor `dv' renamed to `n'                1130 / 292
     (both are legal: case 0's `t' dies in the `p + 0x28' statement before
     the `p + 0x2C' use of `t', and `dv' dies at the division before case 1
     first assigns `n'.)  So the merges that pay are the ones that join a
     SHORT-LIVED temp to a value that already wins a callee-saved register
     (`b'), not ones that join two short-lived temps.

   ### THE FIVE SWEEPS, RE-RUN ON THE WORD-EXACT 313-ROW BODY (all five
   confirmed `base 313 rows, 1130/1130 words', each with its own
   `AZURE_SCRATCH', so none of them is contaminated):

     partsweep   NOTHING.  It enumerated `D_80083780' over {w, w2, w3}
                 (5 partitions) and `(u8 *)D_800814A8' over {g, q}
                 (2 partitions) and reported "no partition helps".  The
                 SAME-VALUE partition space is therefore EXHAUSTED on this
                 body; every partition win left is a CROSS-VALUE merge,
                 which partsweep will not propose by design (C11, C15).
     widthsweep  `s16 n2' for `s32 n2' -- 313 -> 307 alone, and it composes
                 to 292 with C16.  LANDED as C17.  Checked by hand: `n2'
                 holds `*(u16 *)(g + 0x2A)' in case 2's tail and
                 `s->unk_0C[0] + 8' in case 16, and `((u32)n2 >> 9) & 7'
                 keeps bits 9..11 either way, so the narrowing does not
                 change what the function computes.
     stmtsweep   TWO moves, ONE OF THEM INVALID.
                 * `g = D_800E3D7C;' moved BELOW `*(s16 *)(p + 0x34) = 4;'
                   -- 313 -> 298.  stmtsweep flags it `CHECK ALIASING' and
                   it CLEARS: it sinks a LOAD of the pointer global past a
                   STORE through `p', and `p' is a dungeon payload, so
                   `p + 0x34' cannot be `&D_800E3D7C'.  The target's own
                   order agrees -- 80025A54..80025A60 is
                   `addiu $v0,$zero,4' / `lui $v1,%hi(D_800E3D7C)' /
                   `sh $v0,0x34($s4)' / `lw $v1,%lo(D_800E3D7C)($v1)'.
                   LANDED as C16.
                 * **`w = D_80083780;' moved -5 lines: REJECT.  It lands
                   BETWEEN `switch (...) {' AND `case 0:', which is
                   UNREACHABLE CODE in C**, so `w' is never assigned and
                   `*(u16 *)(w + 0x2)' reads an uninitialised local.  It
                   scores 311 alone and 296 stacked with the `g' move, and
                   both numbers are of a program this function is not.
                   **This is a stmtsweep defect of exactly the same shape as
                   the documented devsweep one: the tool's model is an
                   object diff, so a position before the first case label
                   looks like an ordinary position in the switch's block.**
                   Add the same gate-2 reading to stmtsweep finds that the
                   brief already demands for devsweep's.
     devsweep    THREE finds, ALL THREE UNDEFINED BEHAVIOUR, and the reason
                 is structural rather than bad luck -- its best duplicated
                 arms wrap statements near the TOP of the function, where a
                 device is weighted over the longest live ranges, and at
                 that point no local is assigned yet:
                     if (g)  around the trail shift            307   (UB)
                     if (c)  around the trail shift            306   (UB)
                     if (o)  around case 0's `v->unk_14 = ...'  292   (UB)
                 `g', `c' and `o' are assigned only in switch arms or in the
                 FOLLOWER half, all of which those statements precede.
                 **At the first statement of this function the only
                 definitely-assigned names are the parameters `p', `v' and
                 `s'**, so that is the whole safe condition set for a device
                 there, and `v' already carries two cancelled pairs.  Land
                 none of the three.  This park is the fourth body in the
                 block to hit this trap.
                 **AND THE UB IS DOING ALL OF THE WORK -- MEASURED, NOT
                 ASSUMED.**  `do { } while (0)' needs no condition variable
                 and is the safe device with the same `loop_depth' effect
                 (flow.c:2128), so it is the honest split of each find.  At
                 the two positions devsweep liked:
                     do-while around case 0's `v->unk_14 = ...'   302
                       (against 281 -- a **21-row REGRESSION**, and `if (o)'
                        scored exactly 21 rows BETTER than its base there)
                     do-while around the trail-shift assignment     281
                       (INERT, against `if (g)' -6 and `if (c)' -7)
                 So at both positions the loop-depth weighting is worth
                 nothing or less than nothing, and every row devsweep found
                 came from reading an uninitialised local.  Do not spend a
                 visit trying to make these safe; there is nothing there.
     refsweep    **RAN TO COMPLETION: EXHAUSTED.**  `--rounds 2', 7067
                 insertion points over 20 names, final 297 rows / 1130
                 words with exactly two devices:
                     o++/-- before `m = *(UnkVec **)(o + 0x8);'
                     s++/-- before `s->unk_0C[0] = n2;'
                 Both are already in the body below as C18 and C19, and the
                 body below is 280 because it also carries C16/C17/C20,
                 which refsweep's 313 base did not.  **So refsweep has
                 NOTHING LEFT TO GIVE on this body and re-running it is a
                 waste of twenty minutes** -- it is only worth re-running
                 after a change that moves the allocation, which is what
                 made it pay before (C10 on the 533-row body, 173 rows;
                 C14 on the 321-row body, the whole of F1).
     devsweep    **RAN TO COMPLETION.**  Final 281 rows with three devices,
                 and the honest accounting of its six total finds is: ONE
                 is safe and worth a row (C20, the condition-free do-while
                 on `s->unk_20 = t;'), ONE is safe and inert (`if (p)'
                 around `t += (0x2000 - t) >> 2;', see the ladder), and
                 FOUR ARE UNDEFINED BEHAVIOUR:
                     if (g)  around the trail shift               307  (UB)
                     if (c)  around the trail shift               306  (UB)
                     if (o)  around case 0's `v->unk_14 = ...'    292  (UB)
                     if (g)  around the follower's `s->unk_16 ='  291  (UB)
                     if (dv) around the 0x800 clamp's store       290  (UB
                             on any path that enters case 1, 2 or 6
                             directly -- `dv' is assigned only in case 0)
                 `g', `c' and `o' are assigned only in arms or in the
                 FOLLOWER half that those statements precede; the follower
                 `if (g)' is the clearest case, since `g' is written only at
                 case 2's tail and inside case 3/4, both in the HEAD half,
                 and that statement is in the `else'.  **FOUR of devsweep's
                 six finds on this one body are UB, and its final 281-row
                 answer carries one of them.** Do not take its `best.c'.

   ### WARNING ABOUT refsweep ON THIS PARK, and it is a tool fact, not a
   park fact.  refsweep ranks candidates on `key = (abs(words - target),
   rows)' -- word gap FIRST.  While this park was 1131 words with its single
   remaining fault being a +1 length fault CHEAPER than the alternative,
   that key preferred a 1130-word candidate at **463 rows** over the
   1131-word base at **321**, and would have applied it as the round's best
   and swept three rounds from there.  The defence of that key in
   refsweep.py's own comment is about a park that is LONG by code the target
   does not have; it inverts on a park that is long by ONE word whose
   removal costs a register.  On a word-exact body (which this now is) the
   key is fine.  If you take this park back off word-exactness for any
   reason, read every line refsweep prints and rank by ROWS yourself.

   WHAT IS LEFT IS 275 REGISTER ROWS ON A BODY WHOSE STREAM IS THE RIGHT
   LENGTH EVERYWHERE.  Per the ceiling note, `reg_live_length' is recomputed
   by sched1 on the post-schedule stream (`sched.c:3156', `:3961'), so any
   park claim of the form "shorten L(x)" is unreachable; the two variables
   still free are loop-depth-weighted reference counts (`flow.c:2128') and
   the partition -- WHICH LOCALS SHARE ONE NAME.  Both of this visit's
   biggest wins were one of those two, so keep going there.

   THE PREVIOUS HEADER'S FRAME MAP WAS WRONG AND IT COST THIS PARK A VISIT.
   It said "mine: ra,s4,s3,s2,s1,s0 (6 saves) ... the target assigns FOUR
   non-parameter callee-saved registers and mine assigns TWO, so the whole
   remaining residue is that two-register deficit."  Counted off the emitted
   prologue, the parked body saved SEVEN (it missed $s5), the deficit was ONE
   register and not two, and the body was +7 words of its own on top of a
   -2 frame.  Count the `sw' in the prologue; do not infer the count.

   HOW THE FIVE WORDS WERE FOUND -- two commands, no read-through.
   1. Opcode-major histogram, candidate minus target, with objdump's `li'
      folded into `addiu' and `move' into `addu'.  On the parked body:
        nop +4 / lhu +3 / lh -1 / sll +1 / sra +1 / sw -1 / lw -1
      i.e. FOUR of the five extra words were NOPS -- unfilled load delays --
      and the `sw -1'/`lw -1' pair was the frame, not the body.  Subtracting
      the frame gives +7 BODY words against a -2 frame, which is the number
      to work with and is not the headline 5.
   2. Pairing the 44 `jal' indices and printing the running delta bracketed
      every fault between two calls:
        (+1 at jal#0) (+2 at jal#9) (+2 at jal#12) (+1 at jal#25) (-1 tail)
      -> five ~15-word regions to read instead of a 1130-word diff.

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
   | C14 case 0: cancelled `v++; v--;' before                   | 1130  | 318  |  <- THE BODY BELOW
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
   | C20 shared tail: `do { s->unk_20 = t; } while (0);'          | 1130  | 280  |  <- THE BODY BELOW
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

   F1 -- CASE 0's ADDRESS PAIR WILL NOT SPLIT.  Target, 80024EC8..80024EF0:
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
   SO F1 IS NOT A STATEMENT-POSITION PROBLEM AND NOT A SWEEP TARGET.  The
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
       post-C11: `w =' before the first call  <- THE BODY      1131 / 327
       post-C11: `w =' between the two calls                   1131 / 329
       post-C11: `w =' first statement of case 0               1132 / 329
       post-C11: D_80083780 inline at both uses                1130 / 479
   The inline form is WORD-EXACT post-C11 and **152 rows worse**: folding
   `%lo' into the two `lhu' removes the pointer local entirely and the
   eighth callee-saved register goes with it.  A rank on word count alone
   picks it.  Do not.

   F2 -- IT *IS* THE FOLLOWER HALF.  THE OLD HEADER SAID IT IS NOT, IN SO
   MANY WORDS, AND THAT SENT THE PREVIOUS VISIT AT THE WRONG ARM.
   Counting s-registers over words 1019..1129 (the follower half) on the
   target and on the body below:
       target: $s0 10  $s1 12  $s2 3  $s3 8  | $s4 7  $s5 10  $s6 14
       here:   $s1 10  $s0 12  --      $s2 8 | $s3 7  $s4 10  $s5 14
   FOUR non-parameter registers there against THREE here, and the target's
   extra one is $s2, used exactly 3 times: `sll $s2, $v0, 1' /
   `addiu $v0, $s2, 0x400' at 80025E20 -- the `* 10' temp of
   `s->unk_16 = (m->+0xA - v->+0xA) * 10 + 0x400;'.  THAT TEMP IS NOT THE
   CAUSE: $s2 is `b' (the func_800A07D0 bearing) in cases 1, 2 and 6
   (80024FCC, 80025254, 8002581C) and %hi(D_800E3D7C) in case 0, so by the
   follower half $s2 is ALREADY SAVED and local-alloc spends it on a
   one-insn temp for free.  The same reuse is at 80025C94 in the shared
   tail (`sll $s2, $v0, 2' / `addiu $v0, $s2, 0x400').  The old header was
   right about that much.

   WHAT THE SEVENTH REGISTER ACTUALLY IS: a GREEDY-COLOURING ORDER, and the
   `.greg' dump gives it.  `dump.sh' on the body below prints
     ;; 38 regs to allocate: 1109 92 836 91 85 89 256 407 84 559 677 737 888
        90 83 121 95 261 412 728 87 86 80 242 393 705 88 237 388 700 950 996
        81 96 1034 445 82 287
   -- `allocno_compare' order -- and the dispositions, from which the
   callee-saved ones are, IN ASSIGNMENT ORDER:
     91 -> $s0/$s1 ... 84 -> $s0, 90 -> $s0, 87 -> $s2, 86 -> $s1,
     80 -> $s3 (p), 88 -> $s0, 81 -> $s4 (v), 96 -> $s2 (w), 82 -> $s5 (s),
     287 -> $s1
   and a max-clique search over the conflict lists of every allocno that got
   a callee-saved register returns **6**, {80, 81, 82, 84, 86, 87}, against
   the 6 hard registers actually used.  SO THIS BODY'S COLOURING IS TIGHT:
   it is not that a value is missing, it is that the GROUPING differs.
     target grouping:  $s0 = {o, case-0 e}   $s1 = {r, w, case-6 q}
                       $s2 = {b, %hi(D_800E3D7C)}   $s3 = {m}
     this body:        $s0 = {r, b}   $s1 = {o, q}   $s2 = {m, w}
   `m' conflicts with o, r, q AND b (b and m are both live in case 6), so in
   the target's grouping every one of $s0/$s1/$s2 is excluded for `m' and it
   takes $s3; in this body `b' shares $s0 with `r' (disjoint arms) and three
   colours suffice.  **The lever is therefore the allocno ORDER -- which of
   o/r/m/b/q is assigned first -- and that is reference counts and live
   lengths, i.e. exactly what refsweep's cancelled pair and devsweep's
   `do { } while (0)' move.**  Looking for an arm that needs four temps at
   once (the old header's proposed experiment) cannot find this, because no
   arm does.
   MEASURED PROGRESS ON IT, and it is most of this visit's row count:
     * C9, `o += 0x20;' in place of `q = o + 0x20;' in the follower half,
       moved `o' from $t0 -- a CALLER-saved register -- into a callee-saved
       one, which is the target's disposition.  3 rows.
     * C10, a cancelled `v++; v--;' pair before case 3/4's
       `if (*(s16 *)(D_800E3D7C + 0x88) < *(s16 *)((u8 *)v + 0xA))', is
       worth **173 rows** (530 -> 357) at the same word count.  refsweep
       found it on the C8 body (533 -> 360 there) and it COMPOSES with C9.
       It is the parameter-priority lever the derivation above predicts:
       two extra references to `v' with no instructions, which is
       `reg_n_refs += loop_depth' (flow.c:2128) in `allocno_compare's
       numerator for `v' and nothing else.
   Neither moved the save count off 7, so F2 is still open at 357 rows.
   NEXT: re-run refsweep/devsweep ON THIS BODY -- the 173-row find came from
   a sweep of a body 173 rows worse, and the brief's rule that a sweep's
   negative is scoped to the body it ran on cuts both ways.  refsweep's
   round 0 on the C8 body also liked `p++/--' before `D_800269F8++;' (514)
   and before case 0's `v->unk_14 = ...' (513), and `v++/--' before
   `D_800269F8++;' (371) and before a `v->unk_04 += v->unk_10;' (367) --
   all SUPERSEDED by C10 but all evidence that `p' and `v' reference counts
   are the live axis.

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

   WHAT WAS NOT RE-RUN, SO THE NEXT AGENT SHOULD: the five sweeps
   (refsweep, devsweep, stmtsweep, widthsweep, partsweep) were launched on
   the C7 body; see the sweep note at the end of this header for what they
   returned.  Every "measured and rejected" figure in the table above that
   predates C1b was taken on the 1135-word body and is only valid there.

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
    u8 *c;
    u8 *o;
    u8 *q;
    UnkVec *m;
    UnkSlot *r;
    s32 i;
    s32 b;
    s32 e;
    s32 t;
    s16 n;
    s16 dv;
    s16 n2;
    u8 *w;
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
                *(u8 **)(D_800E3D18 +
                         (((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C)),
                (UnkSlot *)D_80082E80, (s16 *)(p + 0x28), 0);
            w = D_80083780;
            v++;
            v--;
            b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));
            t = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);
            *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) + ((*(u16 *)(w + 0x2) - (b >> 4)) + (t >> 4));
            b = func_800644B8(*(s16 *)(D_800E3D7C + 0x2A));
            *(s16 *)(p + 0x2A) =
                *(u16 *)(p + 0x2A) +
                ((*(u16 *)(w + 0x6) - (b >> 4)) +
                 (func_800644B8(*(s16 *)(D_800E3D7C + 0x2A) - 0x400) >> 4));
            dv = 0x10;
            *(s16 *)(p + 0x34) = dv;
            t = *(u16 *)(p + 0x2C) - 0x50;
            *(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88) + t;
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
            if (__builtin_abs(b - *(s16 *)(p + 0x38)) > 0x80)
            {
                *(s16 *)(p + 0x38) = (*(s16 *)(p + 0x96) != 0) ? (*(s16 *)(p + 0x38) + 0x80)
                                                               : (*(s16 *)(p + 0x38) - 0x80);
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
                    *(u8 **)(D_800E3D18 +
                             (((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C)),
                    (UnkSlot *)D_80082E80, (s16 *)(p + 0x28), 0);
                w = D_80083780;
                q = (u8 *)D_800814A8;
                *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) + *(u16 *)(w + 0x2);
                *(s16 *)(p + 0x2A) = *(u16 *)(p + 0x2A) + *(u16 *)(w + 0x6);
                t = *(u16 *)(p + 0x2C) - 0x50;
                *(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88) + t;
                *(s16 *)(q + 0xA6) = *(u16 *)(q + 0xA6) - 1;
                *(s16 *)(p + 0x30) = *(u16 *)(p + 0x30) + 1;
            }
            break;
        case 2:
            b = func_800A07D0(*(s16 *)((u8 *)v + 0x2), *(s16 *)((u8 *)v + 0x6), *(s16 *)(p + 0x28),
                              *(s16 *)(p + 0x2A));
            t = *(u16 *)(p + 0x38);
            *(s16 *)(p + 0x38) = ((t & 0x800) != 0) ? (t | 0xF800) : (t & 0x7FF);
            b = ((b & 0x800) != 0) ? (b | -0x800) : (b & 0x7FF);
            if (__builtin_abs(*(s16 *)(p + 0x38) - b) > 0x800)
            {
                *(s16 *)(p + 0x38) = (b & -0x1000) | (*(u16 *)(p + 0x38) & 0xFFF);
            }
            if (__builtin_abs(b - *(s16 *)(p + 0x38)) > 0x80)
            {
                *(s16 *)(p + 0x38) = (*(s16 *)(p + 0x96) != 0) ? (*(s16 *)(p + 0x38) + 0x80)
                                                               : (*(s16 *)(p + 0x38) - 0x80);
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
                n2 = *(u16 *)(g + 0x2A);
                D_80026B28 = 0;
                *(s16 *)(p + 0x44) = ((u32)n2 >> 9) & 7;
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
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
            v++;
            v--;
            if (*(s16 *)(D_800E3D7C + 0x88) < *(s16 *)((u8 *)v + 0xA))
            {
                *(s16 *)((u8 *)v + 0xA) = *(u16 *)(D_800E3D7C + 0x88);
            }
            n = *(u16 *)(p + 0x34) - 1;
            *(s16 *)(p + 0x34) = n;
            if (n <= 0)
            {
                w4 = D_80082E80;
                b = w4[0x24];
                *(s16 *)(p + 0x40) = b;
                *(u8 *)(p + 0x98) = b;
                b = w4[0x25];
                *(s16 *)(p + 0x30) = 5;
                *(s16 *)(p + 0x46) = 3;
                *(s16 *)(p + 0x34) = 0;
                *(s16 *)(p + 0x42) = b;
                *(u8 *)(p + 0x99) = b;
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
            b = *(s16 *)((u8 *)v + 0x2);
            if (b < 0)
            {
                b += 0x3F;
            }
            *(s16 *)(p + 0x40) = b >> 6;
            e = *(s16 *)((u8 *)v + 0x6);
            if (e < 0)
            {
                e += 0x3F;
            }
            e >>= 6;
            *(s16 *)(p + 0x42) = e;
            if (*(u8 *)(p + 0x98) != *(s16 *)(p + 0x40) || *(u8 *)(p + 0x99) != e)
            {
                g = (u8 *)D_800814A8;
                c = *(u8 **)(g + 0x5C) + 0x20;
                while (c != (u8 *)D_800814A8)
                {
                    o = *(u8 **)(c - 0x14);
                    if (*(u8 *)(o + 0x24) == *(s16 *)(p + 0x40) &&
                        *(u8 *)(o + 0x25) == *(s16 *)(p + 0x42) &&
                        __builtin_abs(*(s16 *)(c + 0x88) - *(s16 *)((u8 *)v + 0xA)) < 0x80)
                    {
                        q = c - 0x20;
                        if ((*(u16 *)(q + 0x1E) & 0x2000) == 0)
                        {
                            func_8009CE1C(c, 0xC, D_80027C96, 0xA,
                                          (s16)(*(u16 *)(p + 0x44) << 9), (u32)D_80027C98, 2);
                            m = *(UnkVec **)(c - 0x18);
                            func_s62_80024938_5(*(s16 *)((u8 *)m + 0x2), *(s16 *)((u8 *)m + 0x6),
                                                *(s16 *)((u8 *)m + 0xA), *(s16 *)(p + 0x38),
                                                (rand() & 3) | 4);
                            *(u16 *)(q + 0x1E) |= 0x2000;
                        }
                    }
                    c = *(u8 **)(c + 0x5C) + 0x20;
                }
                n = *(u16 *)(p + 0x46) - 1;
                *(s16 *)(p + 0x46) = n;
                *(u8 *)(p + 0x98) = *(u8 *)(p + 0x40);
                *(u8 *)(p + 0x99) = *(u8 *)(p + 0x42);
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
                        e = *(u16 *)((u8 *)m + 0xA);
                        v->unk_14 = 0;
                        *(s16 *)((u8 *)v + 0xA) = e - 0x40;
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
                        v->unk_14 = ((*(s16 *)((u8 *)m + 0xA) - (*(s16 *)((u8 *)v + 0xA) + 0x40))
                                     << 16) /
                                    *(s16 *)(p + 0x34);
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
        t = *(u16 *)((u8 *)s + 0x1C);
        s->unk_16 = *(s16 *)((u8 *)v + 0x16) * 4 + 0x400;
        s++;
        s--;
        t += (0x2000 - t) >> 2;
        n2 = s->unk_0C[0] + 8;
        s++;
        s--;
        s->unk_0C[0] = n2;
        s->unk_1C = t;
        do
        {
            s->unk_20 = t;
        } while (0);
        s->unk_1E = t;
        if ((u32)(n2 & 0xFF) >= 0x81)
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
            s->unk_16 = (*(s16 *)((u8 *)m + 0xA) - *(s16 *)((u8 *)v + 0xA)) * 10 + 0x400;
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
