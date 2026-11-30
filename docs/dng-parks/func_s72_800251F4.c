/* func_s72_800251F4 -- ovl_dng_s72 -- PARKED at 277 words / 5 aligned rows.

   WHAT IT DOES.  The thrown object's impact burst: four times over, allocate a
   0x212 node driven by func_s72_80025088 and registered against
   func_s72_80025034, seed its payload's 0x78-tick fuse and a rand()&1 phase,
   dress the slot (0x20 at +0x10, 0xC raised in +0x14, 0x1000 scales), publish
   (x, y, z) jittered by rand()&0x3F into the new node's vector, cast the
   ground record under (x, y) with this unit's func_s72_80024064 and copy that
   0x18-byte polygon record into the node at +0x52, then pick a random quarter
   of the record's UV rectangle (a min/max over u0/u2 and v0/v1, a rand()&3
   quadrant index, a signed /4 step), write the four corner SVECTORs at
   +0x4A..+0x60 as rand()&3 plus a per-axis bias, paint the four colour words
   0x80808080, seed the +0x16/+0x18/+0x1A rotation from rand()&0xFFF and the
   +0x7C..+0x84 velocity from scaled rand()&0x7FFF draws, and hand the slot to
   func_8003DB94 against D_800DE870.

   NO TWIN.  dngcallee and dngtwin find nothing; written from the listing with
   this unit's own landed func_s72_8002626C (the n->unk_08-read-inline fact),
   func_s72_800244BC (the 0x212 spawn head) and func_s72_80025CE8 (the
   s16-loop-counter idiom) as the sources of spelling.

   ===================================================================
   agent-a313, 2026-11-30.  **18 ROWS -> 5, AT THE SAME EXACT 277 WORDS.  TWO
   CAUSES, AND BOTH CAME FROM THINGS THIS PARK HAD NEVER DONE: (a) THE FIVE
   MECHANICAL SWEEPS HAD NEVER BEEN RUN ON IT, and (b) THE DIVISION HAD NEVER
   BEEN WRITTEN OUT BY HAND, WHICH REMOVES `expand_divmod' AND MAKES THE WHOLE
   DIVIDEND SPELLING FREE -- VOIDING h329's SECTION (5).**  Everything below is
   measured; the park body was re-measured as a canary at 18 rows before and
   after every table.

   (0) THE SWEEPS.  Neither h312's, h329's nor h338's "held constant"
   paragraph mentions a single mechanical sweep, and three of the five found
   something on their FIRST ROUND from the 18-row park body:

   | sweep       | best round-0 find                          |  w  | rows |
   | refsweep    | `w++; w--;' before `b = b + j * w;'        | 277 |   7  |
   | devsweep    | do-while around `k2 = rand() & 0x3;'       | 277 |   9  |
   | widthsweep  | `k2' declared `u16'                        | 277 |  10  |
   | stmtsweep   | nothing                                     | 277 |  18  |
   | partsweep   | nothing (it only groups `rand() & 0x3')     | 277 |  18  |

   refsweep verified its own find against the real unit at 7/277.  The three
   finds DO NOT COMPOSE: `w++/--' + do-while on `k2' is 278/11, `w++/--' +
   `u16 k2' is 278/12, all three 278/12.

   **TWO devsweep FINDS ARE REJECTED AS UB, NOT AS SCORES**: `if (j)' and
   `if (jp)' duplicated arms around `n = func_8003FC64(0x212);' measure 14 and
   10 rows, and `j' and `jp' are assigned ONLY inside the UV block, so on the
   first loop iteration the condition reads an uninitialised local.  Recorded
   in prose, deliberately not as a body.  `u16 k2' is also not a better park:
   it buys 8 rows with an OPCODE fault (`andi $a0,$a2,0xffff' where the target
   has `addu $a0,$a2,$zero'), i.e. the type is simply wrong.

   (1) WHY `w++; w--;' IS WORTH ELEVEN ROWS, AND IT IS NOT THE REFERENCE
   COUNT.  Swept over all twenty locals at that one position, `w' is unique:
   `k2' 13, `j' 16 (and 276 words), and FOURTEEN OF THE TWENTY measure 18 and
   byte-identical to the park.  From `-da' on a `onefunc' probe the single
   effect is that **`w' acquires a second set, so `birthing_insn_p'
   (`reg_n_sets == 1', sched.c) fails, `adjust_priority' cannot boost the
   `sra', and the `sra' is PICKED LATER and therefore EMITTED EARLIER** -- two
   insns earlier, ahead of the `addu $a0,$s1,$zero' / `addiu $v1,$a0,0x1' pair
   instead of behind it.  That is this park's own fact (3) run in reverse.

   The `sra' is where the axis-1 dividend DIES, so moving it up shortens that
   allocno's live range from 7 insns to 5 and **deletes its conflicts with
   `j' and `jp'**:

       park body:  ;; 23 regs to allocate: 99 157 102 100 88 172 ...
                   ;; 157 conflicts: ... 100 102 ...          157 -> $v1
       +w++/--:    ;; 23 regs to allocate: 157 99 102 100 88 172 ...
                   ;; 157 conflicts: ... (no 99, 100, 102, 172)  157 -> $v1

   With those conflicts gone `jp' SHARES $v1 with `b' and the chain falls into
   the target's registers: `jp' $a0->$v1, `j' $a1->$a0, the axis-2 dividend
   $a2->$a1, `k2' $a3->$a2.  Four of the five scratch registers become the
   target's; the axis-1 dividend does not.

   (2) **THE HAND-WRITTEN DIVIDE IS A NEW BASIN AND EVERY CELL OF IT IS 277
   WORDS.  THIS VOIDS h329's SECTION (5).**  h329 proved "the ref-steal family
   cannot be 277 words" from `expand_divmod' (expmed.c:3021) emitting an
   unconditional `t1 = copy_to_mode_reg (op0)' that a named multi-set dividend
   leaves behind as a surviving `move'.  **Write the division out and
   `expand_divmod' never runs:**

       d = hi - lo;
       if (d < 0)
       {
           d += 3;
       }
       w = d >> 2;

   emits the ROM's `subu / bgez / addiu ,3 / sra ,2' exactly -- `d/4' for
   signed d IS `(d < 0 ? d + 3 : d) >> 2', and the ROM's `bgez' is that test.
   The word cost h329 priced is gone:

   | HAND DIVIDE                                       |  w  | rows |
   | per-axis `d'/`d2'                                 | 277 |  18  |
   | one shared `d'                                     | 277 |  17  |
   | the dividend IS `w' (`w = hi-lo; ...; w >>= 2')    | 277 |  15  |
   | the dividend is `jp'  (cross-value merge)          | 277 |  20  |
   | the dividend is `b'   (cross-value merge)          | 277 |  24  |

   | SAME CARRIERS WITH `/ 4' KEPT -- h329's rule holds |  w  | rows |
   | shared `d'                                         | 278 |  14  |
   | `d' axis-1 only                                    | 277 |  18  |
   | per-axis `dv'/`dv2'                                | 277 |  18  |
   | `b'                 / `b' axis-1 only              | 279 |  15  |
   |                                                    | 278 |  14  |
   | `jp'                / `jp' axis-1 only             | 279 |  28  |
   |                                                    | 278 |  14  |
   | `j'                                                | 279 |  22  |
   | `w'                                                | 279 |  32  |

   So the cross-value merge the batch brief points at IS legal and free here.
   It is simply not the merge that lands this function -- but a hand-written
   dividend is a NAMED LOCAL whose references, width, position and partition
   all cost nothing, and that is the space the next agent should work in.

   (3) AND IN THAT BASIN, stmtsweep CLOSES THE PARK'S OLD POSITION ROW FOR
   FREE.  h312's route (1) for the axis-2 transposition was "write the axis-2
   `minus' above `b = lo'", which he measured at 273/76 and declared spent,
   because `expand_divmod's `copy_to_mode_reg' RE-SITES the `minus' back down
   to the division statement (his cells A and C, both byte-identical to their
   bases).  **With the division written by hand there is nothing to re-site**,
   and stmtsweep finds the move by itself:

       `d2 = hi2 - lo2;' moved -11 lines   ->  277 words, 5 rows
       (verified by stmtsweep against the real unit)

   i.e. the axis-2 subtraction written immediately after the axis-1 rounding
   block and before `w = d >> 2;'.  It lowers the axis-2 `minus's INSN_LUID
   below `b = lo's, which is exactly h312's route (1), and `rank_for_schedule'
   then picks `b = lo' at T-9 and emits it last.  THE AXIS-2 POSITION ROW IS
   CLOSED.

   (4) THE REMAINING FIVE ROWS, AND THEY ARE ONE COUPLED FACT.

       R  114/114  subu v1,s6,s3     vs  subu $a1, $s6, $s3
       R  115/115  bgez v1           vs  bgez $a1
       R  117/117  addiu v1,v1,3     vs  addiu $a1, $a1, 0x3
       +  118      sra v0,v1,0x2         (the target has it at 120)
       -       120                   vs  sra $v0, $a1, 2

   Three REGISTER rows (the axis-1 dividend wants $a1, gets $v1) and two
   POSITION rows for the `sra'.  **They are the same fact twice:** the `sra'
   being early is what deletes the conflicts that fixed the other four
   registers (section 1), and it is also what denies the dividend $a1.  Drop
   the `w++/--' device and the `sra' goes back to 120 -- and the body goes to
   **17 rows**, all register.  Any candidate that fixes one half without the
   other is a wash; the table of w-pair positions on the 5-row body:
   `b = b + j * w;' 5, `j = k;' 5, `b = lo;' 6, `jp = j + 1;' 6,
   `q[0x3E] = ...' 16, `q[0x46] = b;' 17, `w = d >> 2;' 17, no pair 17,
   `q[0x3A] = ...' 283 words / 43.

   (5) THE ALLOCATION REQUIREMENT, DERIVED, AND SHARPER THAN h338's.
   `find_reg's ascending scan, hand-simulated on the sra-LATE conflict graph,
   gives the target's six registers for allocno order `99 102 100 88 104 103
   97' AND for `99 102 100 103 88 104 97' AND for `102 100 99 103 88 104 97'.
   So the condition is ONLY

       score(jp) > score(j) > score(axis-1 dividend)

   where `allocno_compare's score is `floor_log2(R)*R/L'.  h338's "157 must
   sort fourth" is confirmed as "below `j'", and h329's "99 must be first" is
   NOT required: 99 conflicts with neither 100 nor 102 and shares $v1 with
   whichever goes first.

   **AND THE ROM'S OWN STREAM PINS L AND R FOR ALL THREE.**  Counting live
   segments on the ROM stream in sched1's insns only (the `mflo's and the
   mult-latency `nop's are created AFTER allocation, by reload spilling reg
   65, so they are not sched1 insns), block C is

       1 addu(j=k)  2 addiu(jp=j+1)  3 sra(w)  4 mult(jp*w)  5 mult(j*w)
       6 subu(axis-2)  7 addu(b=lo)  8 addu  9 addiu  10 sb  11 sb
       12 addu  13 sb  14 sb  15 bgez

   so L(dividend) = 3 (block A: subu, andi, bgez) + 1 (block B: addiu) + 3
   (block C: 1..3) = **7**, L(j) = 5 + 5 = **10**, L(jp) = 3 + 3 = **6** --
   all three reproduced to the digit by `.lreg' on both the `/ 4' body
   (pseudos 157/100/102) and the hand-divide body (pseudos 103/100/102).  And
   R(dividend) = 5 refs x loop_depth 2 = **10** in BOTH spellings: `/ 4' gives
   set / compare-use / inc-use / inc-set / shift-use, and the hand divide
   gives `d = hi-lo' / `d < 0' / `d += 3' (use+set) / `d >> 2' -- the same
   five.  So

       score(dividend) = 3*10/7 = 4.2857 IS FORCED BY THE ROM,

   and the requirement reduces to **score(j) > 4.2857 with L(j) = 10**, i.e.
   `floor_log2(R)*R > 42.857':  R=12 (36) FAILS, R=14 (42) FAILS, **R=16 (64)
   is the first that works -- `j' needs EIGHT source references where the body
   has six** -- and then `jp' needs R >= 14, i.e. SEVEN where it has four.
   That is the whole park in one line, and it says the answer is a REFERENCE
   COUNT ON `j' AND `jp', not another device on `w' or on the dividend.

   (6) SIX FAMILIES MEASURED AND CLOSED, each with what it held constant.

   * **The `j' x `jp' CONJUNCTION, 441 cells** -- a cancelled pair on `j' at
     every statement position in the UV block CROSSED with one on `jp' at
     every position.  Derived straight from (5): a pair adds 4 source refs, so
     `j' reaches R=20 and `jp' R=16, which is exactly the inequality.  Best
     cell is **16 rows at 276 WORDS** -- a word SHORT -- and the shape says
     why: a pair on `j' at `b = b + j * w;' lets combine tie the `j = k' copy
     away.  The inequality is right; cancelled pairs are the wrong instrument.
   * **NESTED do-while REFERENCE WEIGHTING, 26 cells.**  R is the sum of
     `loop_depth' over a pseudo's references (flow.c:2122), so nesting a
     statement in 1 or 2 `do { } while (0)' levels raises the weight of
     exactly the refs inside it: 0/1/2 levels around `jp = j + 1;' x around
     `= b + jp * w' x around `b = b + j * w', on the sra-late body.  Every
     cell is WORSE (best 41 rows / 273 words) because the `NOTE_INSN_LOOP_END'
     also ends cse1's basic block and the two identical store expressions stop
     being a common subexpression.  **So reference weighting cannot be bought
     with loop notes on this body.**
   * **PER-AXIS PARTITIONS of `j', `jp', `b'** -- the one partition axis
     `partsweep' does NOT search, because it keys on the assigned expression's
     TEXT and `j = k' / `j = k2' do not group.  All seven non-empty subsets,
     on the park body and on the 7-row body: `j' 275/16, `jp' 277/29,
     `b' 275/32, `j'+`jp' 275/33, `j'+`b' 273/33, `jp'+`b' 275/34, all three
     273/35.  Per-axis `j' is two words SHORT because single-set lets
     `combine_regs' tie the copy away (this park's fact (4)), and a cancelled
     pair on each to buy the second set back does NOT recover it: still
     275/16.
   * **THE SHARED-DIVIDEND CROSS-VALUE MERGE in the free basin, 12 cells** --
     one `d' carrying both axes' values as two provably disjoint ranges (the
     axis-1 value's last read is `w = d >> 2', before `d = hi2 - lo2'), with
     the axis-2 assignment placed at each of six positions, on the 5-row and
     the 17-row bodies.  All 277 words (the basin), all 16-18 rows.
   * **THE DIVIDEND-CARRIER family with `/ 4'** -- the nine cells in (2).
   * **COMPOSITIONS of the three sweep finds** -- the table in (0).

   * **PER-AXIS CANCELLED PAIRS ON `j' AND `jp' TOGETHER, 48 cells** -- the
     sharper form of the conjunction, a pair on `j' in BOTH axes crossed with
     a pair on `jp' in BOTH axes, at six matched statement positions each, on
     the sra-late body.  The arithmetic predicts it: per-axis pairs give `j'
     R=20 / L=12 -> 6.67 and `jp' R=16 / L=8 -> 8.0, which satisfies (5).
     Best cell is **14 rows at 275 WORDS** -- TWO words short, and every cell
     in the top of the table carries a `j' pair, so the `j' pair itself is
     what costs the two words: it lets both `j = k' / `j = k2' copies be tied
     away, which is this park's fact (4) again.  **So (5)'s inequality is
     satisfiable and the register half IS reachable -- just not with cancelled
     pairs, which always pay for the references with the copies.**
   * **THE `volatile' GATES RE-PRICED IN THE HAND-DIVIDE BASIN**, because (2)
     shows h329's `/ 4' pricing does not transfer: gate 1 plain 276/10, gate 2
     plain 276/10, both plain 275/13.  The WORD cost is unchanged at one per
     gate (so h329's "exactly one word per gate and the two gates are
     symmetric" does transfer) but the ROWS are far better here than his
     23/23/26 -- which is only to say the device is still required, and both
     gates stay.

   ALL FIVE SWEEPS RE-RUN ON THE 7-ROW BODY AND ON THE 5-ROW BODY COME BACK
   EMPTY -- all five on both.  A sweep negative is scoped to its body, so
   re-run them after ANY change.

   (7) WHAT IS STILL OPEN, cheapest first.
     (i) Something that gives `j' two more source references and `jp' three
         more, at 277 words, LANDS THIS FUNCTION -- that is (5).  Neither
         cancelled pairs nor loop notes do it: pairs buy the references and
         pay for them with the two `j = k' copies (275 words), loop notes
         break the stores' common subexpression (273 words).  **What is NOT
         tried is a spelling in which `j' or `jp' genuinely CARRIES another
         value**, which in the hand-divide basin costs no words -- but note
         that the obvious donors are excluded by the ROM: the dividend cannot
         merge into `j' or `jp' because the ROM holds the dividend in $a1 and
         `j'/`jp' in $a0/$v1, and merging `j' with the `j * w' product (they
         share $a0 in the ROM) doubles L(j) to 24 and drives the score the
         wrong way.  A donor whose value is dead before `j = k' and whose
         range adds at most two insns is what is wanted.
     (ii) h329's cell B family was priced ONLY with `/ 4', and (2) shows that
         pricing does not transfer; the gates ARE now re-priced here (see
         above) and stand.
     (iii) The 15-row "the dividend IS `w'" cell merges the dividend and the
         quotient into one pseudo and is a genuinely different allocno
         structure; I did not sweep it (two sweeps I launched on it shared one
         `AZURE_SCRATCH' with another job and their results were discarded).

   WHAT MY SWEEP HELD CONSTANT.  I did NOT vary: the two `volatile' gates
   (both kept), the `(s16)' cast, the `>' direction of the min/max gates, the
   four corner stores, the colour block, the velocity stores, the prologue,
   the tail, or the declaration order (the park exhausted it).

   GATE, agent-a313, 2026-11-30, on
   scratch/azure-dng/agent-a313/ovl_dng_s72.c, copied fresh from committed
   `csrc/ovl_dng_s72.c' AFTER func_s72_800247C0 landed and re-copied before
   the final measurement: `parksplice' reproduced the park's stated 277/18
   before anything changed, and the `onefunc' standalone agreed with the unit
   on every body reported here.  `ovlverify' over all 22 names written
   literally on the command line -- 22 rows, 21 at `0 differing' and only
   func_s72_800251F4 at 5 (masked), 277 candidate words against 277 target
   words.  No prototype, arity, alias, `const' or width was touched, and no
   shared struct field.  `make' was never run, the permuter was never run,
   relocheck NOT RUN (it needs a build).

   ===================================================================
   h338's, h329's AND h312's SECTIONS FOLLOW.  Three of their readings are
   superseded and are marked here rather than deleted: h329's (5) "the
   ref-steal family cannot be 277 words" is VOID outside the `/ 4' spelling
   (see (2)); h312's (3) "the hoist axis is measured and closed" is void for
   the same reason (see (3)); and h338's (2) "the live-length axis has no
   handle I can find" was reached without running any of the five sweeps, one
   of which closed eleven rows on its first round.
   ===================================================================
   agent-h338, 2026-11-27.  BODY UNCHANGED at 277 / 18.  **THIS PARK RULES
   ITS OWN AXIS OUT AND THEN DOES NOT NOTICE.  h329's section (5) --
   "Any spelling that moves a reference off `t1' must leave the donor live
   across the copy, so: the ref-steal family cannot be 277 words" -- closes
   the REFERENCE half of its own stated requirement, which leaves the LIVE
   LENGTH half ("live length 9 or more, where it is 7") as the only route to
   the 16 register rows.  And h329's own "WHAT MY SWEEP HELD CONSTANT"
   paragraph shows the live length was NEVER VARIED.**  Every dump reading in
   h329's and h312's sections re-taken on a fresh dump and reproduced
   verbatim; nothing is retracted.  I add no new cell: I could not build the
   one insn either, and this section says exactly what it would have to be.

   (0) READINGS RE-TAKEN, because the dump directory was keyed on the basename
   until today.  A fresh `-da' dump of a `onefunc' probe of the park body
   (which measures 277 / 18 with the park's own eighteen rows) prints:
       ;; 23 regs to allocate: 99 157 102 100 88 172 173 185 158 170 96 89 ...
       Register  99 used 24 times across 17 insns
       Register 157 used 10 times across  7 insns
       Register 102 used  8 times across  6 insns
       Register 100 used 12 times across 10 insns
       Register  88 used 102 times across 193 insns
       Register 172 used 10 times across 13 insns
       Register  98 in 2.
       ;; insn[ 247]: priority =    1, ref_count =    2
       ;; insn[ 294]: priority =    1, ref_count =    1
       ;; ready list at T-9: 294 (1) 247 (1), now 294 247
   -- h329's figures to the digit, and `floor_log2(R)*R/L' on them reproduces
   the printed order exactly, which is the calibration.  **`.shorten' prints
   the IDENTICAL `used R times across L insns' lines**, so there is no second
   set of lengths to worry about on this body (`shorten_lifetimes' does not
   run on this target; the dump exists anyway).

   (1) THE EXACT NUMERIC REQUIREMENT, with the truncation written out.
   `allocno_compare' computes `pri = (double)(floor_log2(R)*R/L) * 10000 *
   allocno_size' and every allocno here is size 1, so
       157:  3*10/7  -> 42857        100 (j):  3*12/10 -> 36000
   and 157 must come out BELOW 36000.  `30/L*10000 < 36000' gives
   `L > 8.333', i.e. **live length 9 or more where it is 7 -- TWO MORE INSNS
   INSIDE THE RANGE.**  (L = 8 is 37500 and still loses, so one insn is not
   enough; that is sharper than "9 or more" reads.)

   AND h329's "157 MUST SORT FOURTH" IS TIGHTER THAN THE REQUIREMENT.  Any
   position below 100 gives the target's six, not only fourth.  Hand-simulating
   `find_reg' on the printed conflict sets: with order `99 102 100 88 157 172
   97' the scan gives 99->$v1, 102->$v1, 100->$a0, 88->callee-saved ($s0, it
   crosses 25 calls), 157->$a1, 172->$a1, 97->$a2; and with 157 below 172,
   `... 172 157 97', 172->$a1 and 157->$a1 as well, because h329 established
   that 157 and 172 do not conflict.  **Both are the target's six.**  So the
   target does not pin 157's rank, only that it is after `j'.  MARKED AS AN
   INFERENCE: h329 verified the printed-order simulation against the built
   body's six registers, and I verified the same simulation method against a
   measured body on func_s36_8002401C today, but I did not measure a cell in
   which 157 actually moves.

   (2) WHAT THE TWO INSNS WOULD HAVE TO BE, AND WHY I COULD NOT MAKE THEM.
   157's range in the emitted stream is seven insns, and the ROM's are the
   same seven (listing lines 126-133, `aligndiff' words 114-120):
       subu $a1,$s6,$s3 | bgez $a1 | andi $a2,$v0,0x3 | addiu $a1,$a1,0x3 |
       .Ls72_800253CC: | addu $a0,$s1,$zero | addiu $v1,$a0,0x1 |
       sra $v0,$a1,2
   -- birth at the `subu', death at the `sra', with `k2's `andi' already
   scheduled into the branch's shadow and `j'/`jp' already inside.  **Both ends
   are fixed by `expand_divmod' and cannot be separated** (the copy/compare/
   inc/shift sequence is emitted as a unit, and the `sra' is already as late as
   it can go because `w' is per-axis and single-set, which is this park's
   fact (3)).  So the two extra insns have to be insns the ROM ALREADY HAS,
   moved into the window in the SCHED1 order only -- the final stream is
   identical to the ROM's in that window apart from registers, so anything I
   add is a word.  The only two candidates in the block are the axis-2 `subu'
   (word 126) and `b = lo' (word 127), and h312 measured both hoists: cell A
   and cell C are BYTE-IDENTICAL to their bases because `expand_divmod's
   `copy_to_mode_reg' re-sites the `minus' back down to the division.  **So the
   live-length axis has no handle I can find, and that is now the park's single
   open question rather than one of three.**

   (3) THE POSITION ROW IS DECIDED AT SCHED1, WHICH NOBODY HAD ESTABLISHED,
   AND THE BOOST CAN NEVER SEPARATE THE PAIR.  `.sched' (sched1's OUTPUT) has
   the chain `283 -> 247 -> 294 -> 259', and `.sched2' has the SAME relative
   order `247 -> 294', so sched2 does not touch it and every sched1-only fact
   is in scope for this row.  Both insns print `priority = 1` with no
   `(7f000001)` beside either, i.e. **neither is boosted** -- and that is
   forced, not incidental: `adjust_priority's `birthing_insn_p' wants
   `reg_n_sets == 1`, `b' (reg 99) is multi-set because this park's fact (4)
   requires it to be shared across the two axes, and the divide temp (reg 172)
   is multi-set because `expand_divmod' always emits `expand_inc' on it
   (h312's retraction (1)).  So the dispatcher's "two boosted insns tie
   exactly" caveat does not apply here at all: this is a genuine priority-1
   tie between two UNBOOSTED insns, and h329's three-route analysis of it --
   LUID open-but-expensive, CLASS proved shut, PRIORITY open and precisely
   stated -- is confirmed on a fresh dump and stands unchanged.

   WHAT MY SWEEP HELD CONSTANT.  I measured no new cell on this body: I
   re-took every dump reading and re-derived the arithmetic, and the one axis
   I identified as untried (157's live length) has no source handle I could
   construct.  I did NOT vary anything -- not the gates' `volatile', not the
   dividend's scope, not the statement order, not the widths, not the
   declaration order, not cell B.  Everything in h329's and h312's "held
   constant" lists is still held constant.

   IF THIS IS A FLOOR, HERE IS WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE
   WRONG.  (i) `expand_divmod's five references on `t1' could be reduced to
   four by something other than cse's redirection -- h329 proved the
   redirection route costs a word, but not that no other route exists; (ii)
   a sched1-order difference of two insns inside the divide window could be
   reachable from source and undone by sched2, which is the mechanism I am
   asserting is unreachable and have NOT proved unreachable; or (iii) `j'
   (allocno 100) could be lifted above 157 instead -- `3*12/L > 4.2857' needs
   L <= 8 where it is 10, or 16 references where it has 12, and I did not
   price either, nor did I check whether lifting `j' alone (leaving `jp' at
   4.000, which is also below 157) gives the target's six at all.  (iii) is the
   cheapest unexplored thing in this park.

   GATE, agent-h338, 2026-11-27, run on
   scratch/azure-dng/agent-h338/s72b/ovl_dng_s72.c: `cfuncs' reports 21
   DEFINITIONS and 1 STUB (func_s72_800247C0, the unit's other park), and
   func_s72_800251F4 IS in the named set.  `ovlverify' over all 21 names
   written literally on the command line -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800251F4 at 18 (masked), 277 candidate
   words against 277 target words.  `diff' against committed
   csrc/ovl_dng_s72.c is exactly one hunk (845c845,967), this body plus its
   declarations, so the CHANGED-ROW SET IS EMPTY apart from the body under
   test.  relcand: ok, 1 data symbol and 27 calls, 0 mismatches.  declcheck
   --src: 0 warnings, 0 that did not compile standalone.  relocheck NOT RUN
   (it needs a build).  `make' was never run and the permuter was never run.

   ===================================================================
   agent-h329, 2026-11-27.  BODY UNCHANGED at 277 / 18.  **THE PARK'S LAST
   UNPRICED CELL IS CLOSED, THE 16 REGISTER ROWS ARE NOW ONE PIECE OF
   ARITHMETIC ABOUT ONE ALLOCNO'S POSITION IN `allocno_order', TWO OF THE
   POSITION ROW'S THREE ROUTES ARE PROVED SHUT, AND THERE IS A NEW BEST CELL AT
   277 WORDS / 15 ROWS.**  Every h312 measurement reproduced (277/18, 278/14).
   Nothing in h312's section is retracted.

   (1) THE OPEN CELL IS CLOSED.  h312 wrote that the park "never priced ONE
   gate volatile and the other not".  Priced, both ways, in the real unit:

   | cell                                             |  w  | rows |
   | both gates `volatile' (the PARK)                 | 277 |  18  |
   | gate 1 `volatile', gate 2 PLAIN                  | 276 |  23  |
   | gate 2 `volatile', gate 1 PLAIN                  | 276 |  23  |
   | both gates PLAIN (the park's own row)            | 275 |  26  |
   | `volatile' moved to the ARM reads, both gates     | 280 |  51  |

   So **the device is exactly one word per gate and the two gates are
   symmetric**; there is no 276-word cell worth having, and h312's guess that
   it "would be 276 words" is right while the rows are worse, not better.  And
   moving the `volatile' from the gate reads to the ARM reads is 280/51 -- the
   gate reads are where it has to go, which the park asserted and nobody had
   measured.

   (2) THE MIN/MAX-MACRO READING OF THE DOUBLE RELOAD IS DEAD.  The shape begs
   for it: six `lbu' of two addresses is exactly what a macro that evaluates its
   two arguments in the gate AND in both arms would emit, and `do { } while (0)'
   is the canonical macro body, which `docs/matching-levers.md' records as
   supplying the `NOTE_INSN_LOOP_END' that `cse_end_of_basic_block' breaks on.
   Measured: each whole gate-plus-arms wrapped in `do { ... } while (0)', plain
   reads, is **275 / 54** -- the SAME 275 as plain reads, so the loop notes do
   not end cse1's block here at all, and the reference bump rotates `n' out of
   `$s2' into `$s6' across the whole body (every `swl'/`swr' of the polygon copy
   moves).  **So the double reload is not recoverable as macro residue by that
   route, and the `volatile' device stands as a device.**

   (3) NEW BEST, 277 WORDS / 15 ROWS -- AND I DELIBERATELY DID NOT MAKE IT THE
   PARK'S BODY.  It is h312's cell B (one shared multi-set dividend local `d')
   PAIRED with exactly ONE of the two gates plain:

   | cell                                             |  w  | rows |
   | B  (shared dividend `d', both gates volatile)     | 278 |  14  |
   | B + gate 2 plain                                  | 277 |  15  |
   | B + gate 1 plain                                  | 277 |  15  |
   | B + both gates plain                              | 276 |  20  |

   The two devices' word costs cancel: cell B's surviving `copy_to_mode_reg'
   adds one word and dropping one gate's `volatile' removes one.  **It is the
   first cell in this park's history to reach the target's exact word count
   with fewer than 18 rows.**  I left the park body alone because its 15 rows
   have THREE independent causes (the missing arm reload, the surviving `move'
   plus its callee-saved knock-on, and the position row) where the park body's
   18 have TWO with full mechanisms below -- it is two wrong things paying for
   each other, and the next agent is better served by the clean decomposition.
   Recorded as a measurement, not as a base to build on.

   (4) THE 16 REGISTER ROWS ARE **ONE** FACT: ALLOCNO 157 IS ALLOCATED SECOND
   AND MUST BE FOURTH.  This replaces the park's "(b) a four-register SCRATCH
   permutation", which is a description of the symptom.  From `-da' on a
   single-function probe of the park body, `.greg' prints

       ;; 23 regs to allocate: 99 157 102 100 88 172 173 185 158 170 96 89 ...

   and that list is `allocno_order', i.e. the allocation order.  The pseudos
   (read off `.lreg''s RTL): **99 = `b', 157 = the AXIS-1 divide temp, 102 =
   `jp', 100 = `j', 88 = `q', 172 = the AXIS-2 divide temp, 97 = `k2'**, and
   98 = `w' is a LOCAL quantity (`;; Register 98 in 2.' -> `$v0').
   `allocno_compare' (global.c) ranks on
   `floor_log2 (n_refs) * n_refs / live_length'.  **These are all GLOBAL
   allocnos, so the length `dump_flow_info' prints IS the denominator**
   (`global.c:422' sets `allocno_live_length' to the max of the constituent
   pseudos' `reg_live_length') -- the corpus's "`QTY_CMP_PRI''s DENOMINATOR IS
   NOT THE NUMBER `.lreg' PRINTS" correction is about block-local quantities and
   does not apply here, and the arithmetic reproducing the printed order
   exactly is the calibration.  `.lreg''s own `used R times across L insns'
   lines give:

       99  (b)    24 / 17 -> 4*24/17 = 5.647
       157 (d1)   10 /  7 -> 3*10/7  = 4.286
       102 (jp)    8 /  6 -> 3*8/6   = 4.000
       100 (j)    12 / 10 -> 3*12/10 = 3.600
       88  (q)   102 /193 -> 6*102/193 = 3.171
       172 (d2)   10 / 13 -> 3*10/13 = 2.308

   -- descending, exactly the printed order.  `find_reg''s scan is plain
   ascending, so that order forces every register in the residue:
   99->$v1, 157->$v1 (disjoint from 99), 102->$a0, 100->$a1, 172->$a2 (99,100,
   102 conflict; 157 does not), 97->$a3.  **That reproduces all six of the
   built body's registers.**  Move 157 BELOW 100 and the same scan gives
   99->$v1, 102->$v1, 100->$a0, 157->$a1, 172->$a1, 97->$a2 -- **the target's
   six, exactly, including the target's sharing of `$a1' between the two
   dividends.**  So the whole 16-row register half is "157 must sort fourth",
   and the numeric requirement is `3*10/L < 3.600', i.e. **live length 9 or
   more, where it is 7**, or 4 source references where it structurally has 5.

   (5) WHY THE REFERENCE COUNT CANNOT BE 4, AND WHY THE REF-STEAL FAMILY'S
   FLOOR IS 278 WORDS.  `expand_divmod' (expmed.c:3021-3029) emits, for a
   signed power-of-two divide, `t1 = copy_to_mode_reg (op0)', a compare, a
   branch, `expand_inc (t1, abs_d - 1)' and a shift.  That is FIVE references on
   `t1' -- set, compare-use, inc-use, inc-set, shift-use -- doubled to 10 by the
   loop weighting, and none of them is removable.  Cell B gets 157 down to 6
   refs (`.lreg': `Register 157 used 6 times across 7 insns', score 1.714)
   because cse redirects the compare AND the inc to read the named local 103
   instead of `t1' (`.lreg' of cell B: `238 bgez 103', `240 157 = 103 + 3').
   **But that redirection is exactly what keeps 103 live past the copy at 236,
   and that is why the copy survives as a word.**  Any spelling that moves a
   reference off `t1' must leave the donor live across the copy, so:
   **the ref-steal family cannot be 277 words.**  Measured corroboration:
   b2 and b3 (the shared local used for ONE axis only, hence single-set) are
   both 277 / 18 and byte-identical to the park, because combine substitutes the
   `minus' straight into the copy and nothing is stolen.

   (6) CELL B's CALLEE-SAVED PERMUTATION IS NOT A SEPARATE FAULT -- IT IS THE
   SURVIVING `move''s ONE INSN OF LIVE LENGTH, AND THE PARK BODY SITS ON A TIE.
   The park's order for the four long-lived UV values is 92(`lo') 94(`hi2')
   95(`lo2') 93(`hi') -> `$s3 $s4 $s5 $s6', which is the target.  The scores:

       park:    92  8/29 -> 0.8276   94  6/17 -> 0.70588
                95  8/34 -> 0.70588  93  6/18 -> 0.6667
       cell B:  92  8/30 -> 0.8000   95  8/35 -> 0.6857
                93  6/18 -> 0.6667   94  6/18 -> 0.6667

   **94 and 95 TIE in the park body at 0.70588 and the tie is broken on allocno
   number (`allocno_compare''s `return v1 - v2'), which is what puts `hi2'
   before `lo2'.**  In cell B the extra `move' lies inside `hi2''s range, its
   length goes 17 -> 18, its score drops to 0.6667, and it falls below `lo2' --
   so `hi'/`hi2'/`lo2' come out `$s5'/`$s6'/`$s4'.  One insn.  **Anything that
   lengthens `hi2''s range by one word breaks the callee-saved order**, which is
   worth knowing before adding any statement in the 94..126 window.

   (7) THE POSITION ROW, MECHANISED FROM `.sched', WITH TWO OF ITS THREE ROUTES
   PROVED SHUT.  h312 identified the LUID tie-break; the dump gives the whole
   decision.  Block 10 (insns 240..298) prints

       ;; insn[ 247]: priority = 1   (`b = lo')
       ;; insn[ 294]: priority = 1   (the axis-2 `subu')
       ;; ready list at T-9: 294 (1) 247 (1), now 294 247

   and `priority' (sched.c) is the longest dependence path INTO an insn
   (`prev_priority = priority (x) + insn_cost (x, prev, insn) - 1' over
   `LOG_LINKS'), so both read 1 because both read only values set OUTSIDE the
   block.  `rank_for_schedule' therefore falls through to class and then LUID.
   The three routes to make 247 the pick at T-9 (and so the EMITTED-LAST of the
   pair, which is the target's order):
     * **LUID** -- needs the axis-2 `minus' written above `b = lo' in the
       source.  h312 showed the `minus' is re-sited back to the DIVISION
       statement, so this means moving `w2 = (hi2 - lo2) / 4' above `b = lo',
       which drags the axis-2 `bgez' and its label above the axis-1 stores.
       Measured: that spelling is **273 / 76**, and the target plainly has the
       axis-1 `sb's (words 130-134) BEFORE the axis-2 `bgez' (135).  A named
       axis-2 dividend local assigned before the axis-1 divide's label, so that
       combine cannot link across the block boundary, is **278 / 47** with a
       whole-body callee-saved shift.
     * **CLASS -- PROVED SHUT.**  `rank_for_schedule' classifies against
       `last_scheduled_insn', which at T-9 is insn 259 (`b + jp*w'), and prefers
       the HIGHER-numbered class.  294 is already class 3, the maximum, because
       it is not in `LOG_LINKS (259)' at all; 247 IS in `LOG_LINKS (259)' and
       only reaches class 3 because `insn_cost' of a reg-reg move is 1 (the
       `link == 0 || insn_cost (...) == 1' arm).  So 247 can never out-CLASS
       294, and making 247 cost more than 1 would push it to class 1, i.e. the
       WRONG way.
     * **PRIORITY -- the one that is open, and it is now precisely stated.**
       `priority (247) >= 2' makes 247 the pick at T-9 and the emitted order
       becomes `..., 283, 294, 247, 259, ...', which IS the target.  That needs
       `b = lo' to have a LOG_LINK inside block 10: either a DATA dependence
       (so `lo' would have to be set inside the block, which it cannot be --
       the gate that sets it is what the divide consumes), or an anti/output
       dependence on an insn of priority >= 3 that PRECEDES it in the block
       (MIPS' `ADJUST_COST' zeroes an anti- or output-dependence's cost, so
       `priority (x) - 1' is what propagates, and every insn before 247 in that
       block is priority 1).  **I could not construct either.**

   (8) THREE MORE INERT ORDERS, measured so nobody re-prices them.
   `j = k; jp = j + 1; b = lo;' and `b = lo; j = k; jp = j + 1;' are both
   **277 / 18 AND BYTE-IDENTICAL TO THE PARK** -- same 18 rows, same words, so
   that is a FREE verdict and not just an equal count (the park's own
   "`b = lo' before `j = k' 277/18" row is confirmed as byte-identical, which it
   did not claim).  Hoisting `w2 = (hi2 - lo2) / 4' to sit directly after
   `w = (hi - lo) / 4' is 273 / 76.

   WHAT MY SWEEP HELD CONSTANT.  I varied only (i) which of the two gates is
   `volatile' and whether the `volatile' sits on the gate or the arm reads,
   (ii) whether each gate-plus-arms is wrapped in `do { } while (0)',
   (iii) whether the dividend is a shared multi-set local, a per-axis local, or
   inline, (iv) where a named axis-2 dividend local is assigned, and (v) the
   order of `j = k' / `b = lo' / `jp = j + 1'.  I did NOT vary: the `(s16)'
   cast, the `jp'/`w' sharing, the declaration order (the park exhausted it),
   the four corner stores, the colour block, the velocity stores, the widths of
   `lo'/`hi'/`hi2'/`lo2', the prologue or the tail.

   GATE, agent-h329, 2026-11-27: `cfuncs' reports 21 DEFINITIONS and 1 stub
   (func_s72_800247C0, the unit's other park) in the spliced copy, and
   func_s72_800251F4 IS in the named set.  `ovlverify' over all 21 names
   written literally on the command line -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800251F4 at 18 (masked).  The same 20 names
   on committed `csrc/ovl_dng_s72.c' are 20 rows all `0 differing', so the
   CHANGED-ROW SET IS EMPTY apart from the body under test.  Cells B, B+gate2
   plain and B+gate1 plain were re-measured in the REAL unit and agree with the
   `onefunc' probe to the row (278/14, 277/15, 277/15).  No prototype, arity,
   alias, `const' or width was touched, and no shared struct field.
   relocheck NOT RUN (it needs a build).

   ===================================================================
   agent-h312, 2026-11-26.  STILL 277 / 18, BODY UNCHANGED.  **MECHANISM (a)
   IS RETRACTED -- `adjust_priority' NEVER FIRES ON THAT SUBTRACTION -- AND
   THE "ONE CAUSE WITH TWO PRESENTATIONS" IS RETRACTED TOO: THE POSITION ROW
   AND THE 16 REGISTER ROWS ARE INDEPENDENT.**  Every measurement in this
   header stands; three of its conclusions do not.  Read this first.

   (1) RETRACTED: "the subtraction's destination is a single-set pseudo that is
   still live, so `adjust_priority' boosts it to max_priority".  **The
   subtraction's destination has TWO SETS, so `birthing_insn_p' returns 0 and
   `adjust_priority' cannot reach the boost at all.**  `birthing_insn_p'
   (sched.c) returns `reg_n_sets[i] == 1' and nothing else, and the `n_deaths'
   switch above it is dead code (its own comment says REG_DEAD notes are
   removed before it runs), so `case 0' + `birthing_insn_p' is the only path.
   Proof, from `-da' on a single-function probe of THIS body:
     * `.regmove' (the dump sched1 reads) has exactly two sets of the axis-2
       dividend, `(insn 294 (set (reg:SI 172) (minus 94 95)))' and
       `(insn 300 (set (reg:SI 172) (plus (reg 172) 3)))';
     * the second set is `expand_inc (t1, abs_d - 1)' from `expand_divmod'
       (expmed.c:3021) -- `copy_to_mode_reg' then `expand_inc' means the
       dividend temp is ALWAYS multi-set for a signed power-of-two divide, in
       every spelling, so this retraction is not specific to the park body.

   (2) WHAT THE POSITION ROW REALLY IS, read off the scheduler's own trace.
   Both insns are at PRIORITY 1 and the choice is the LUID tie-break, settled
   in the batch brief.  `.sched' block 10 prints:

       ;; insn[ 247]: priority = 1   (the `b = lo' copy)
       ;; insn[ 294]: priority = 1   (the axis-2 `subu')
       ;; ready list at T-9: 294 (1) 247 (1), now 294 247

   `rank_for_schedule' therefore falls through priority (equal) and class
   (both are class 3 against insn 259, which is `b + jp*w' and has no link to
   294) to `INSN_LUID (tmp) - INSN_LUID (tmp2)'.  `.regmove' has 247 at line
   585 and 294 at line 660, so LUID(294) > LUID(247): 294 sorts to `ready[0]',
   is picked first, becomes the tail, and is EMITTED LAST.  **To get the
   target's order the `b = lo' copy must have the HIGHER LUID, i.e. the axis-2
   subtraction must come EARLIER in the RTL than `b = lo'.**  Neither priority
   nor class can be used instead: max class is 3 and 294 has no dependence on
   anything scheduled before it.

   (3) THE HOIST AXIS IS MEASURED AND CLOSED -- TWO SPELLINGS, BOTH
   BYTE-IDENTICAL TO THE PARK.  This is the axis the park's table never had:
   it varied WHICH locals carry the dividend, never WHERE the subtraction is
   written.

   | cell                                                        |  w  | rows |
   | PARK                                                        | 277 |  18  |
   | A: per-axis `dv'/`dv2', `dv2 = hi2 - lo2' hoisted above     | 277 |  18  |
   |    `b = lo' (`w2 = dv2 / 4' left at the axis-2 position)    |     |      |
   |    -- BYTE-IDENTICAL to PARK                                |     |      |
   | B: one shared `d' (the park's "shared dividend" row)        | 278 |  14  |
   | C: shared `d' AND `d = hi2 - lo2' hoisted above `b = lo'    | 278 |  14  |
   |    -- BYTE-IDENTICAL to B                                   |     |      |

   **The hoist is inert because the subtraction is RE-SITED back down to the
   divide.**  `expand_divmod' emits `t1 = copy_to_mode_reg (op0)' immediately
   before the compare, and the dividend's setter is then folded into that copy
   -- so the `minus' ends up wherever the DIVISION statement is, not where the
   assignment is written.  Cell A shows this for a single-set local (combine
   substitutes), cell C shows it still happens for a MULTI-SET shared local
   (visible in `.flow': axis 2's `(set 103 (minus 94 95))' is gone, `(insn 295
   (set (reg:SI 171) (minus 94 95)))' is in the copy's place, and the copy
   itself is `(note 298 NOTE_INSN_DELETED)').  There is no basic-block boundary
   available between the two -- the only label in that window is the axis-1
   divide's, and putting the subtraction above it emits the `subu' around word
   114 instead of 126 -- so **hoisting cannot lower that LUID and the axis is
   spent.**

   (4) RETRACTED: "all 18 rows are ONE cause with two presentations".  **Cell
   B closes 14 of the 16 register rows WHILE THE POSITION ROW REMAINS** (the
   `subu' is still emitted after `b = lo', at built 128 against target 126).
   With a shared dividend, `j' = `$a0', `jp' = `$v1', `w'/`w2' = `$v0' and
   `k2' = `$a2' all become the target's -- the entire 118-125 / 135-145 block
   of register rows disappears -- and the transposition is untouched.  So the
   register permutation does NOT follow from the transposition, and a future
   agent can work the two halves separately.

   (5) AND THE PARK OVERSTATES CELL B.  "the four SCRATCH registers then match
   the target exactly" is not what it measures.  Cell B is 278 / 14 and its
   residue is:
     * ONE extra word, `move a1,v1' at 115 -- the surviving
       `copy_to_mode_reg';
     * the dividend's own register still wrong (`subu v1,...' + `addiu a1,v1,3'
       against the target's `subu $a1,...' + `addiu $a1,$a1,3');
     * **THREE CALLEE-SAVED REGISTERS PERMUTED**, which the park does not
       mention at all: `hi'/`hi2'/`lo2' come out `$s5'/`$s6'/`$s4' where the
       target has `$s6'/`$s4'/`$s5' (rows 94, 97, 105, 109, 111, 147).
   So cell B trades 14 register rows for 1 word + 6 callee-saved rows + the
   same position row.  It is a better STARTING POINT than the park body but it
   is not "registers correct, one word long".

   (6) WHERE CELL B's EXTRA WORD COMES FROM, exactly, because it is the one
   word between 278 and 277.  Axis 2 costs nothing and axis 1 costs one word,
   and the asymmetry is already present in `.flow' -- i.e. BEFORE combine runs:
   for axis 1, cse has propagated the shared local `(reg 103)' into the `bgez'
   AND into the `+3' insn (both read 103, not the divide temp 157), so 103 and
   157 are live simultaneously over [236,240] and the copy `(insn 236 (set
   (reg:SI 157) (reg/v:SI 103)))' can never be tied away; for axis 2 the same
   pass instead rewrote the `minus' to set the divide temp directly and deleted
   the copy.  **So the word is not `expand_divmod's fault but cse's choice of
   which member of the equivalence class to propagate, and it is decided before
   combine.**  If that one word can be removed, cell B is the 277-word body to
   work from.

   WHAT MY SWEEP HELD CONSTANT.  I varied only (i) whether the dividend is a
   named local, (ii) per-axis vs shared, and (iii) WHERE the dividend
   assignment is written relative to `b = lo'.  I did NOT vary: the two
   `volatile' gates (both kept -- and note the park never priced ONE gate
   volatile and the other not, which would be 276 words, so that cell is still
   open), the `(s16)' cast, the `j'/`b' copies, the `jp'/`w' sharing, the
   declaration order, the four corner stores, the colour block, the velocity
   stores, the prologue or the tail.

   GATE, agent-h312, 2026-11-26: `cfuncs' reports 21 DEFINITIONS and 1 stub
   (func_s72_800247C0, the unit's other park) in the spliced copy, and
   func_s72_800251F4 IS in the named set.  `ovlverify' over all 21 names
   written literally on the command line -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800251F4 at 18 (masked).  The same 20 names
   on committed `csrc/ovl_dng_s72.c' are 20 rows all `0 differing', so the
   CHANGED-ROW SET IS EMPTY apart from the body under test.  The standalone
   `onefunc' probe reproduces 277 / 18 with the same partition and the same
   rows as the real unit, so every dump cited above is from the compilation
   being matched.  No prototype, arity, alias, `const' or width was touched,
   and no shared struct field.  relocheck NOT RUN (it needs a build).
   `parkcheck.py --splice' NOT RUN at the time of writing; see the hand-back.

   ===================================================================

   THE WORD COUNT IS EXACT.  277 candidate words against 277 target words, and
   every instruction outside a 30-word window (rows 114..146, the two UV-axis
   arithmetic blocks) is bit-identical.  relcand: ok, 1 data symbol, 27 calls.
   declcheck: clean.

   | spelling                                              | words | rows |
   | as written below                                       |  277  |  18  |
   | the two min/max gates read NON-volatile                |  275  |  26  |
   | one shared dividend local `d = hi - lo; w = d / 4'     |  278  |  14  |
   | per-axis `dv'/`dv2' dividend locals                    |  277  |  18  |
   | no `jp' local, `(j + 1)' inline, `w' per axis           |  277  |  29  |
   | no `jp', `w' SHARED between the axes                    |  277  |  21  |
   | `jp' per axis instead of shared                        |  277  |  29  |
   | `w' shared and `jp' shared                             |  277  |  21  |
   | no `j' copy and no `b' copy (b2/j2 per axis)           |  273  |  35  |
   | `b' single-set with a second local for the accumulate   |  275  |  32  |
   | `hi'/`lo' updated in place instead of `b'               |  271  |  73  |
   | `b = lo' before `j = k'                                |  277  |  18  |
   | `w' computed after `j'/`b'                             |  277  |  89  |
   | `b' then `w' then `j'                                  |  278  |  44  |
   | `j'/`b'/`w' last                                       |  277  |  97  |
   | lo2/hi2 declaration order swapped                      |  277  |  25  |
   | k/k2 as `s16'                                          |  277  |  18  |
   | `jp' as `s16'                                          |  277  |  29  |
   | `b' as `s16'                                           |  273  |  64  |
   | the first gate as `q[0x44] < q[0x3A]'                  |  277  |  22  |
   | `x - 0x20 + (rand() & 0x3F)' without the `(s16)' cast  |  277  |  28  |
   | the min/max arms reached by explicit `goto'            |  275  |  26  |
   | a `uv = q + 0x3A' pointer local for the gates          |  278  |  25  |

   FOUR MEASURED FACTS THAT HOLD.

   (1) THE `(s16)' CAST ON `x - 0x20' IS LOAD-BEARING, 10 ROWS.  The target
   emits `addiu $v1, $fp, -0x20' BEFORE the `andi' that masks the rand draw,
   i.e. the tree is PLUS(PLUS(x, -32), r).  Written `x - 0x20 + (rand() &
   0x3F)' fold's associate rule (fold-const.c, the PLUS arm) rewrites it as
   PLUS(PLUS(x, r), -32) and the constant folds into the LAST addiu instead of
   the first.  `(s16)(x - 0x20) + (rand() & 0x3F)' blocks the association and
   the narrowing costs nothing because the result is stored as a halfword.

   (2) BOTH MIN/MAX GATES MUST BE WRITTEN `q[hi_off] > q[lo_off]', NOT
   `q[lo_off] < q[hi_off]' -- 4 rows.  Same `sltu', but the operands are
   evaluated in SOURCE order, so the `>' form loads +0x3A first, which is what
   the target does.

   (3) `jp = j + 1' MUST BE A SEPARATE SHARED LOCAL AND `w' MUST BE PER AXIS.
   This is a CONJUNCTION and a one-at-a-time sweep cannot find it: w-shared /
   no-jp is 21, w-per-axis / no-jp is 29, w-per-axis / jp-per-axis is 29, and
   only w-per-axis / jp-SHARED reaches 18.  The mechanism is sched.c's
   `adjust_priority': a single-set pseudo whose dest is still live gets
   `birthing_insn_p' and its priority raised to max_priority, and because
   sched1 builds the block backwards that means it is EMITTED LAST.  With `w'
   per axis the `sra' is boosted and lands after the `move'/`addiu' pair the
   way the target has it; with `jp' shared its `addiu' is NOT boosted and so
   does not overtake the `sra'.

   (4) THE `j = k' AND `b = lo' COPIES ARE REQUIRED AND THEY COST TWO WORDS
   EACH.  `j' and `b' must be SHARED across the two axes, i.e. multi-set, so
   local-alloc.c's `combine_regs' refuses to tie them (a pseudo that "dies more
   than once" has reg_qty -1) and the `addu $a0, $s1, $zero' / `addu $v1, $s3,
   $zero' copies the target has survive.  Written per axis they are single-set,
   cse propagates through them and the body comes out FOUR WORDS SHORT at 273.

   WHAT IS LEFT, AND THE DIAGNOSIS.  All 18 rows are inside the two UV
   arithmetic blocks and they are ONE cause with two presentations:

     (a) a single sched1 TRANSPOSITION.  The target emits the second axis's
         `subu $a1, $s4, $s5' BEFORE the first axis's `addu $v1, $s3, $zero'
         (`b = lo'); this body emits them the other way round.  Mechanism,
         read off sched.c: the subtraction's destination is a single-set pseudo
         that is still live, so `adjust_priority' boosts it to max_priority and
         the backward scheduler places it first, i.e. emits it LAST.  `b' is
         multi-set (fact 4) so its copy is never boosted.  THE ONLY SPELLING
         THAT UN-BOOSTS THE SUBTRACTION IS A SHARED DIVIDEND LOCAL, and that
         costs exactly one word: `expand_divmod' (expmed.c:3021) does
         `t1 = copy_to_mode_reg (compute_mode, op0)' unconditionally for a
         signed power-of-two divide, and with a multi-set `op0' the copy is in
         a different basic block from one of its sets, so combine_regs cannot
         tie it and the `move' survives.  That branch measures 278 / 14 -- the
         four SCRATCH registers then match the target exactly and the body is
         one word long.  Read it as evidence that the mechanism is right and
         the spelling is not.

     (b) a four-register SCRATCH permutation that follows from (a).  This body
         puts (hi-lo) in $v1, jp in $a0, j in $a1, (hi2-lo2) in $a2 and k2 in
         $a3 -- six scratch quantities.  The target puts jp in $v1, j in $a0,
         k2 in $a2 and BOTH subtraction temps in $a1 -- five, because its two
         dividend ranges are disjoint and get the same register.  Every
         callee-saved register already matches (q=$s0, r/k=$s1, n=$s2, lo=$s3,
         hi2=$s4, lo2=$s5, hi=$s6, 0x80=$s7, x=$fp) and so does the frame.

     DECLARATION ORDER IS EXHAUSTED AS AN AXIS: five permutations (w/b/j, jp
     first, w2 adjacent, k2 before k, lo2/hi2) all measure identically at 18,
     which by docs/matching-levers.md's rule puts allocation priority out and
     the cause in the arithmetic or the statement order.

   THE `volatile' GATE IS A DEVICE AND IT IS WORTH TWO WORDS.  The target
   reloads BOTH bytes inside the fall-through arm of each min/max gate even
   though the gate's own loads are still available; this body cannot reproduce
   that without stopping cse from recording them.  cse1's basic block ends only
   at a CODE_LABEL (cse.c, `cse_end_of_basic_block') or a NOTE_INSN_LOOP_END,
   and the fall-through arm has neither, so with plain reads cse rewrites the
   arm's `lbu' as a `move' and reorg then fills the branch's delay slot with
   it: 275 words / 26 rows.  Ruled out as legal spellings, all measured:
   `*(u8 *)(q + K)' against `q[K]' (identical trees -- build_array_ref on a
   pointer is build_indirect_ref of a PLUS, so MEM_IN_STRUCT_P is not set
   either way and cse's exp_equiv_p compares addresses only); the arms reached
   by an explicit `goto' with a `<=' gate (275 / 26, cse still unifies); and a
   `uv = q + 0x3A' pointer local for the gate, which DOES defeat cse1 -- both
   arms reload -- but combine then folds `uv' through `q = (u8 *)n + 0x20' to
   base $s2 where the target has base $s0, and the surviving `addiu' makes it
   278 words / 25 rows.  If a legal spelling exists it has to keep base $s0.

DECLARATIONS
s32 rand(void);
UnkNode *func_8003FC64(s32);
void func_8003DB94(void *, void *, s32);
extern u8 D_800DE870[];
typedef struct UnkDngS72Poly
{
    s16 m[12];
} UnkDngS72Poly;
END DECLARATIONS
*/
void func_s72_800251F4(u8 *p, s16 x, s16 y, s16 z)
{
    UnkNode *n;
    u8 *q;
    u8 *r;
    u8 *e;
    s16 i;
    s32 lo;
    s32 hi;
    s32 hi2;
    s32 lo2;
    s32 k;
    s32 k2;
    s32 w;
    s32 b;
    s32 j;
    s32 w2;
    s32 jp;
    s32 d;
    s32 d2;

    for (i = 0; i < 4; i++)
    {
        n = func_8003FC64(0x212);
        if (n != NULL)
        {
            q = (u8 *)n + 0x20;
            *(s16 *)(q + 0x28) = 0x78;
            *(s16 *)(q + 0x2C) = rand() & 0x1;
            n->unk_10 = (u32)func_s72_80025088;
            func_8004491C(n, (u32)func_s72_80025034);
            r = (u8 *)n->unk_0C;
            *(s16 *)(r + 0x10) = 0x20;
            *(u16 *)(r + 0x14) |= 0xC;
            *(s16 *)((u8 *)n->unk_08 + 0x2) = (s16)(x - 0x20) + (rand() & 0x3F);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = (s16)(y - 0x20) + (rand() & 0x3F);
            *(s16 *)((u8 *)n->unk_08 + 0xA) = z;
            e = func_s72_80024064((u16)x, (u16)y, z);
            *(UnkDngS72Poly *)((u8 *)n + 0x52) = *(UnkDngS72Poly *)e;
            /* DEVICE: the two `volatile' reads keep cse1 from recording the
               gate's bytes, so both arms reload them the way the target does.
               Worth 2 words -- without it the body is 275 / 26.  The legal
               spellings ruled out are listed in the header. */
            if (*(volatile u8 *)(q + 0x3A) > *(volatile u8 *)(q + 0x44))
            {
                lo = q[0x44];
                hi = q[0x3A] + 1;
            }
            else
            {
                lo = q[0x3A];
                hi = q[0x44] + 1;
            }
            if (*(volatile u8 *)(q + 0x3B) > *(volatile u8 *)(q + 0x3F))
            {
                lo2 = q[0x3F];
                hi2 = q[0x3B] + 1;
            }
            else
            {
                lo2 = q[0x3B];
                hi2 = q[0x3F] + 1;
            }
            k = rand() & 0x3;
            k2 = rand() & 0x3;
            /* THE DIVISION IS WRITTEN OUT BY HAND, and that is what makes the
               rest of this block free.  `d / 4' for signed `d' goes through
               `expand_divmod' (expmed.c:3021), which emits an unconditional
               `t1 = copy_to_mode_reg (d)' -- so every named-dividend spelling
               costs that surviving `move' (278/279 words; the table is in the
               header), and the dividend's setter is RE-SITED back down to the
               division, which is why h312 measured the axis-2 hoist as inert.
               Spelled out, there is no copy and nothing to re-site: this emits
               the ROM's `subu / bgez / addiu ,3 / sra ,2' exactly, at 277
               words, and the `d2 = hi2 - lo2;' hoist below then works. */
            d = hi - lo;
            if (d < 0)
            {
                d += 3;
            }
            /* HOISTED: the axis-2 subtraction written HERE, above
               `w = d >> 2;', lowers its INSN_LUID below `b = lo's, so
               `rank_for_schedule' picks `b = lo' at T-9 and emits it last --
               the ROM's order.  Worth 2 rows; stmtsweep found it. */
            d2 = hi2 - lo2;
            w = d >> 2;
            j = k;
            b = lo;
            jp = j + 1;
            q[0x3E] = b + jp * w - 1;
            q[0x3A] = b + jp * w - 1;
            /* DEVICE: a cancelled pair, so it compiles to nothing (combine
               folds the two addiu).  It gives `w' a SECOND SET, which fails
               `birthing_insn_p's `reg_n_sets == 1' (sched.c), so
               `adjust_priority' cannot boost the `sra'; the `sra' is then
               picked later and emitted two insns earlier, which shortens the
               axis-1 dividend's live range and deletes its conflicts with
               `j' and `jp'.  Worth 11 rows -- without it this body is 17.
               Swept over all twenty locals at this position, `w' is the only
               name that does anything: fourteen of the twenty are
               byte-identical to no device at all. */
            w++;
            w--;
            b = b + j * w;
            q[0x46] = b;
            q[0x44] = b;
            if (d2 < 0)
            {
                d2 += 3;
            }
            w2 = d2 >> 2;
            j = k2;
            b = lo2;
            jp = j + 1;
            q[0x47] = b + jp * w2 - 1;
            q[0x3F] = b + jp * w2 - 1;
            b = b + j * w2;
            q[0x45] = b;
            q[0x3B] = b;
            r = (u8 *)n->unk_0C;
            *(s16 *)(r + 0x1E) = 0x1000;
            *(s16 *)(r + 0x1C) = 0x1000;
            *(s16 *)(q + 0x4A) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x4C) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x4E) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x50) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x52) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x54) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x56) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x58) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x5A) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x5C) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x5E) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x60) = (rand() & 0x3) + 1;
            q[0xE] = 0x80;
            q[0xD] = 0x80;
            q[0xC] = 0x80;
            q[0x12] = 0x80;
            q[0x11] = 0x80;
            q[0x10] = 0x80;
            q[0x16] = 0x80;
            q[0x15] = 0x80;
            q[0x14] = 0x80;
            q[0x1A] = 0x80;
            q[0x19] = 0x80;
            q[0x18] = 0x80;
            *(s16 *)(r + 0x16) = rand() & 0xFFF;
            *(s16 *)(r + 0x18) = rand() & 0xFFF;
            *(s16 *)(r + 0x1A) = rand() & 0xFFF;
            *(s32 *)(q + 0x7C) = ((rand() & 0x7FFF) - 0x4000) * 32;
            *(s32 *)(q + 0x80) = ((rand() & 0x7FFF) - 0x4000) * 32;
            *(s32 *)(q + 0x84) = ((rand() & 0x7FFF) - 0x6000) * 64 - 0x20000;
            *(s32 *)(q + 0x90) = 0x10000;
            r[0xE] = 0x80;
            r[0xD] = 0x80;
            r[0xC] = 0x80;
            func_8003DB94(r, D_800DE870, 0);
        }
    }
}