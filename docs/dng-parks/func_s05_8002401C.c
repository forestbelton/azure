/* PARK: func_s05_8002401C, csrc/ovl_dng_s05.c, agent-h244, 2026-11-26.

   DISPATCHER, 2026-12-01: THE PERMUTER IS A NEGATIVE ON THIS BODY.
   permimport --source from a pristine splice of the 842/4 body, then
   permrun --minutes 3 --jobs 6:

       base=180  best=180  rate=34.9/s  6281 iterations  found=none

   base is a real number, so the run was valid.  permrun's own protocol is
   that three minutes decides what forty would, so the long run was not
   started.  The remaining 4 rows are not reachable by respelling this body,
   which agrees with the hand result: 40 cancelled-pair probes, both register
   ties, four asm placements and three arm re-associations all measured
   against them.  The sched2 ready-list reading named in this park is the
   remaining route.
   UPDATED agent-xpark, 2026-12-01: 825/363 -> 847/192 (5 words OVER).
   UPDATED agent-s05nop, 2026-12-01: 847/192 -> **842 / 842 WORD-EXACT,
   107 ALIGNED ROWS** (93 register-only + 7/7), reproduced from a PRISTINE
   parksplice of this file, clang-format clean.
   UPDATED agent-s05reg, 2026-12-01: 842/107 -> **842 / 842 WORD-EXACT,
   4 ALIGNED ROWS** -- and `ovlverify` now reports **4 differing (masked)**,
   down from 114, so the two measures agree exactly. Verified from a
   PRISTINE parksplice of committed csrc; clang-format clean; parkcheck clean.

   ===================================================================
   THE REGISTER RESIDUE IS CLOSED. EVERY CALLEE-SAVED ASSIGNMENT NOW
   MATCHES THE TARGET -- q=$s0, k=$s2, m=$s3, n=$s4, ax=$s5, ay=$s6,
   s=$s7, o=$fp, e=$s3, x=$s1 -- and the 4 remaining rows contain NO
   register row at all. They are ONE sched2 POSITION pair, twice.
   EVERYTHING IN THIS HEADER BELOW THE NEXT ===== RULE PREDATES THIS
   BODY: its 93-register-row residue, its allocno table and its whole
   rejected list were measured on the 842/107 and 842/124 bodies and the
   allocation has moved four times since. Re-measure before believing any
   of it.
   ===================================================================

   HOW IT WAS DONE, and the method is the transferable part: READ THE
   RESIDUE AS WHICH NAMES SHARE A HARD REGISTER IN THE TARGET, then make
   the allocno PRIORITY ARITHMETIC produce that order. Both halves were
   needed -- the merges alone were worse, and the arithmetic alone had no
   quantity to move.

   STEP 1, THE PSEUDO MAP (from `tools/decomp/dump.sh` -da on an onefunc
   standalone; `.lreg` gives refs/live-length, `.greg` the printed
   allocno order and the dispositions). On the 842/107 body:
     86=q(68/202) $s0   92=m(29/76) $s1   88=n(57/307) $s2
     89=i(27/136) $s3   87=e(12/127) $s4  82=c $s5  101/100=ay/ax
     83=s $s7  84=o $fp  90=j $a1  91=k $a2  93=r $v1  94=t $s3
     80=p, 81=b SPILLED
   `floor_log2(refs)*refs*10000/live_length` reproduces the printed order
   position for position on every body measured today (6 of them), so the
   question is arithmetic. A single tool was worth the whole visit:
   `.agentwork/s05reg/alloc.py` prints name/refs/len/priority/position/reg
   in one table.

   STEP 2, THE TARGET'S SHARING GROUPS, read off the listing by grouping
   this body's locals by the hard register the TARGET keeps them in:
     $s0 = q, the masked y coordinate
     $s1 = the x coordinate, case-0's j, case-1's counter, case-2's counter
     $s2 = the step index, the y coordinate, case-0's k, case-1's m
     $s3 = case-0's search counter, case-0's m, e
     $s4 = n           $s5 = ax        $s6 = ay
   Four of those groups are CROSS-VALUE MERGES this park had never tried,
   and `partsweep` structurally cannot see any of them (it groups by the
   expression assigned). THE DISCRIMINATOR IS THE TARGET'S SHARING, and
   it was right four times out of four:
     the search counter, case-0's m and e are one name  -> `m`
     the step index, the y coordinate and case-0's k    -> `k`
     the x coordinate, case-0's j and both countdown
       counters                                        -> `x`
     case-1's m is NOT case-0's m                       -> split

   STEP 3, THE FIVE CHANGES IN THE BODY BELOW, each measured alone and in
   combination (CANARY re-read before and after every batch):
     1. case-1's `m` renamed, so case-0's m and case-1's m are separate
        pseudos. It ends up as `k` (see 4). Alone: 842/108.
     2. case-2's countdown counter out of `i` -- alone 840/122, TWO WORDS
        SHORT, because it lets find_cross_jump collapse the two arms of
        case-1's `if (r <= 0)` that the target keeps separate.
     3. TWO bare `__asm__("");`, one as the first statement of each arm of
        that `if (r <= 0)`/`else`. Instruction-free, so it lands under the
        2026-11-30 ruling. `jump.c:2676-2681` sets `lose = 1` on an
        ASM_INPUT so `find_cross_jump` refuses to match across one, and it
        costs no word. ALONE IT IS INERT (842/107); it only pays against
        change 2, and only as a PAIR -- one arm alone is 840/95 or 840/94,
        both arms 842/88. Three of today's five changes were inert or
        worse alone.
     4. the search counter merged into `m`, and the step index plus the
        y coordinate merged into `k`: 842/85 -> 842/62 -> 842/55.
     5. case-0's j and both countdown counters merged into `x`
        (842/51 -> 842/24), then case-1's m moved from `ax` into `k`
        (842/52 at that point -- a REGRESSION of 28 rows, kept anyway
        because it puts ax at $s5 and ay at $s6, i.e. ON the target, and
        leaves `m` and `k` merely SWAPPED), and finally
     6. ONE depth-2 `do { } while (0)` around case-1's
        `if (k < 0x40) { k = 0x40; }` clamp: 842/52 -> 842/10.
     7. **THE PARK'S OWN FIX 5 DEVICE IS NOW OBSOLETE AND WAS COSTING 4
        ROWS.** Deleting the depth-2 `do { } while (0)` that FIX 5 had put
        around case 2's q dress block reads 842/6. It was the right change
        on the 842/124 body -- it is what first moved `q` to $s0 -- and it
        is simply superseded: `q` is 48 refs / 203 insns / 11822 without
        it, still clear of `k` at 28/101/11089, so q keeps $s0 for
        nothing. **THE FINAL ORDER IS NARROW -- q 11822 > k 11089 >
        m 10549 > n 9283, with $s1 held by the block-local x quantity --
        so anything that adds a reference to k, m or n can invert it.
        Re-read `.lreg`/`.greg` before any further change.** Depth 1 and
        depth 3 are both 842/10, i.e. the wrapper at ANY depth is now
        4 rows worse than none. THIS IS THE LESSON OF THE VISIT: a device
        that paid is not a fact about the function, and the first thing to
        re-price after an allocation moves is the park's OWN kept devices.
     8. **THE TWO BARE `__asm__("")` OF CHANGE 3 ARE ALSO NOW OBSOLETE.**
        With (7) applied, removing both reads 842/6 as well -- identical.
        They bought the two words back from change 2's cross-jump on the
        842/88 body and nothing since needs them, so the body below
        carries NO bare asm. The pure-input `__asm__("" ::"r"(k))` in the
        search loop's `break` arm IS still load-bearing: removing it is
        842/177.
     9. case 2's `*(u8 **)(q + 0x0) = D_800DEC28;` moved from first to
        THIRD in its (now unwrapped) dress block, i.e. after the
        `0x1C/0x1E` and `0x10` stores: 842/6 -> **842/4**. That is exactly
        the target's own store order (0x1E, 0x1C, 0x10, 0x0, 0x14, 0x4,
        0x5, 0xC, 0x8), read off the listing. Position 2 and position 3
        measure identically; position 1 and 4 are 842/6 and 843/20.
        FOUND BY A RELOCATION SWEEP THAT HAD BEEN EMPTY TWICE BEFORE on
        the 842/24 and 842/10 bodies -- a third re-run after (7) is what
        paid.

   WHY (6) IS NOT A GUESS, and this is the one number to carry away. At
   842/52 the ONLY register rows left were 11 of `cand $s2 -> tgt $s3`
   and 7 of `cand $s3 -> tgt $s2`: `m` and `k` wanted swapping, and the
   table said m=10549 (24 refs / 91 insns) against k=9320 (24/103). k
   needed to pass 10549, i.e. floor_log2(r)*r > 10549*103/10000 = 108.6,
   i.e. 28 refs at floor_log2 4 -- FOUR MORE REFERENCES. The clamp holds
   exactly two k-references and `reg_n_refs += loop_depth` (flow.c:2128)
   at depth 2 adds 2 to each. 28 refs measured, 10873 computed, k and m
   swapped, 42 rows closed. Depth 1 is inert (842/52) and depths 3 and 4
   measure identically to depth 2.

   TWO OPERATIONAL FACTS ABOUT THE do-while DEVICE, both measured here
   and neither in the brief:
   * **IT ADDS NO REFERENCE TO A GROUP WITH NO MEMORY OPERATION IN IT.**
     `do { i++; } while (0);` at depth 1 and 2 left `i` at 27 refs and
     changed the word count; `do { __asm__("" ::"r"(y)); } while (0);` at
     depths 2 through 6 is BYTE-IDENTICAL to no device and leaves the
     pseudo at 5 refs. The same device around `m += i;` moved i 27->29
     AND m 29->33, and around a three-store block moved e 12->21 at
     depth 3. So pick a group that contains a store or a load whose
     address is loop-variant; a pure pseudo update buys nothing.
   * **THE DEPTH MULTIPLIES PER REFERENCE: +d refs per reference inside,
     with d the number of nested do-whiles.** That is what makes the
     requirement "four more refs" into "two references at depth 2".

   MEASURED AND REJECTED ON THE WAY (every one word-exact unless noted):
     merging case-0's m with e into one name          842/88 (3 WORSE --
       it was in the 842/88 body and taking it OUT is what gave 842/85)
     the same merge on top of the search-counter
       merge                                          842/111
     case-1's m moved to a fresh local `z`            849/312
     case-1's m moved to `y`, `t`, `j` or `u`         849/312, 312, 337, 339
     case-1's rec+0x8 value left in `k`               842/52 -> needed its
       own name; `r` and `i` both give 842/51, identically
     depth 1/2/3/4/5/6 do-while on case-1's e stores  842/107 all, INERT
     depth 1..3 on case-2's e stores                  842/107 all, INERT
     depth 1/2/3 do-while on `m += i;`                842/129 all
     depth 1..5 do-while on the two `s + 0x72/0x73`
       stores (weighting i)                           842/141, 175, 185, 185
     do-while on case-1's k clamp at depth 1          842/52 (inert)
     `k` weighted by a do-while on the p+0x48 store   844/81, 844/77, 844/108
       at depth 2/3/4, and 809/322 at depth 6 and 8
     `k` weighted on its loop assignment, d2..d8      845/38, 38, 102, 152, 155
     the step index given its own name (`u`)          842/140
     the step index to `k` WITHOUT the y merge        842/87
     case-0's j to `x` alone                          843/55 (+1 word)
     case-1's counter to `x` alone                    843/96
     case-2's counter to `x` alone                    843/81
     the y coordinate to `k` alone                    842/81
     a SECOND pure-input asm on x beside the y one    850/263
     the pure-input asm on x INSTEAD of y             842/55 IDENTICAL
       (re-confirms this park's reading that the BLOCK BOUNDARY is the
        lever and the value named is not)
     dropping the now-unused `s32 t;` and `s32 y;`
       declarations                                   842/10, residue
       BYTE-IDENTICAL -- so they are dropped in the body below

   WHAT IS LEFT: 4 ROWS, NO REGISTER ROW AMONG THEM, AND BOTH ARE THE
   SAME FACT -- the target defers a `sh` into `rec` by ONE SLOT and we do
   not:
     1. `lh $v1, 0x4C($sp)` (case 1's `r = rec + 0xC`) at target word 458
        against candidate 459: the target puts the LOAD before the
        `sh $v0, 0x48($sp)` that find_cross_jump moved out of the first
        `if (r <= 0)` arms into the join block; we emit the store first.
     2. `addiu $a0, $sp, 0x40` (the `rec` argument of func_800DBA90) at
        target 467 against 468: the target puts the ADDRESS SETUP before
        the `sh $v0, 0x4C($sp)` that came out of the second pair's arms.
   In both the two insns are in ONE basic block with no dependence between
   them (distinct constant offsets of one `sp`-based object), the insn
   sets are identical, and the merged `sh` is the one that moves. So both
   are a single sched2 priority/LUID question about a cross-jump-merged
   store against the next statement's first insn. The three groups the
   842/10 body also had -- the `0x808080` lui, `sw $s2,0x0($s0)` and the
   `lw $t0,0xA0($sp)` reload, all in case 2 -- were closed by changes 7
   and 9 above and are NOT separate faults.

   WHAT WAS TRIED AGAINST THE LAST ROWS AND DID NOT MOVE THEM (the first
   block was measured on the 842/10 body, the second on 842/4):
     FOUR SWEEPS, each printing "base 10 rows, 842/842 words" first:
       partsweep "no partition helps"; widthsweep "no width change helps";
       stmtsweep "5 movable assignment(s)", "no safe move helps";
       devsweep "2 device(s) already in the body", "no wrapper helps".
       refsweep was still running at hand-back (log:
       `.agentwork/s05reg/sweeps.log`); it confirmed "base 10 rows,
       842/842 words, 20 name(s), 5047 candidate insertion point(s)"
       before starting, so it is not contaminated -- but it is scoped to
       the 842/10 body, which changes 7, 8 and 9 have since superseded.
     ON THE 842/4 BODY, by hand: a cancelled `v++; v--;` for each of
     r, u, k, i, j, x, q, e at five positions across case 1's second
     if/else region -- 40 probes, EVERY ONE INERT at 842/4, because
     combine folds the two addiu before flow counts the references.
     `u` read before `r` (842/4, identical); the two arms rewritten as
     `r + u - k` / `r + k + u` and as `(r + u) - k` / `(r + k) + u`
     (842/8 both -- fold's split_tree reassociates and costs 4 rows);
     a bare `__asm__("")` after the second if/else or before it (842/4,
     inert), before the `func_800DBA90` call or after the `rec + 0x10`
     store (842/6 both); the instruction-free REGISTER TIE
     `__asm__("" : "=r"(v) : "0"(v))` on `r` and on `u` (842/4, inert --
     so the `birthing_insn_p` route is measured and does not reach this).
     RELOCATION SWEEPS re-run on the 842/6 body: case 1's 8-statement
     dress block (56 probes, nothing under 6), the five `rec + 0x10..0x1A`
     stores plus func_800DBA90 (30 probes, nothing under 8).
     AND RE-RUN AGAIN ON THE FINAL 842/4 BODY, all five blocks, because a
     negative is scoped to the body it was measured on: the `rec + 0x0/0x4`
     through `e =` run (lines 177-181, 20 probes), the two `rand()` seeds
     (192-193, 2), the `rec + 0x10..0x1A` plus the call (213-218, 30),
     case 1's 11-statement dress block (228-238, 110) and case 2's
     8-statement dress block (303-310, 56). **218 single-statement probes,
     NOTHING BELOW 4 ROWS.** Every one of those is a SINGLE move, so no
     part of this space is written off on the strength of a group result.

   THREE MEASUREMENT HYGIENE NOTES, since each is a way these numbers
   could have been wrong and each was checked rather than assumed:
   * **NO SWEEP WAS GIVEN `--jobs`** (it is a `permrun` flag; `widthsweep`
     refuses it and sweeps nothing, which reads as an empty result). All
     five ran SERIALLY from `.agentwork/s05reg/runsweeps.sh` with the bare
     function name. Exit statuses 0, 0, 0, 0 and -- for refsweep -- 143,
     which is the SIGTERM of a deliberate `kill` by pid, not a failure.
   * **EVERY `-da` DUMP PARSED HERE HAS EXACTLY ONE `;; Function`
     SECTION**, verified by counting it in all 17 of them, because every
     dump was taken on an `onefunc.py` STANDALONE and never on the
     multi-function `csrc/ovl_dng_s05.c`. `.agentwork/s05reg/alloc.py`
     regexes the whole file, so it is only sound on a standalone -- point
     it at the unit and it will read a neighbour's refs and live lengths.
   * Every batch carried a BASELINE CANARY before and after; no batch was
     kept whose canary did not re-read the base.
     FULL single-statement RELOCATION SWEEPS (the thing stmtsweep cannot
     do, since it skips every statement with a deref) of case-2's
     8-statement dress block (56 probes), case-1's 8-statement dress block
     (56), the five `rec + 0x10..0x1A` stores plus func_800DBA90 (30), and
     case-2's `e`/p-store tail (6). NOTHING below 10 rows. Two moves of
     case-2's `*(u8 **)(q + 0x0) = D_800DEC28;` to position 2 or 3 also
     read 842/10 but are NOT the same stream -- they fix row group 3's
     store and lose the same count on the `lhu`, so the group is a
     PAIRING problem, not a wrong statement order.
     MEM_IN_STRUCT_P (the `expr.c:5332` cast-position lever): writing the
     rec+0x8 stores as `*((s16 *)rec + 4)` so the store is flagged and the
     rec+0xC load is not -- in both arms, with and without the earlier
     `rand()` store, and the mirror on the load -- is INERT at 842/10
     every way round. The store and the load are at distinct constant
     offsets of one `sp`-based object, so `memrefs_conflict_p` already
     disambiguates them and there is no dependence to discard. DO NOT
     SPEND THE LEVER HERE AGAIN.
     case-1's rec+0x8 store deferred past the rec+0xC load through a temp
     (842/25), the rec+0xC value given its own name (842/10, identical),
     case-2's `0x808080` through a local `t` (842/10 identical) or `u`
     (842/13), the 0x808080 store moved out of the depth-2 wrapper to
     three earlier points (842/11, 840/22, 841/22), case-2's rand chain
     moved below the wrapper or below the tail (842/18, 842/20),
     `func_800DBA90(&rec[0])` (842/10 identical), case-2's p store written
     through `e` (842/10 identical).

   WHAT TO TRY NEXT, in order:
     1. **It is ONE question asked twice: a cross-jump-merged `sh` into
        `rec` wins a sched2 slot it should lose.** Read `.sched2` for the
        two join blocks, take the ready list at the clock where the merged
        store competes with the following statement's first insn, and read
        the parenthetical as `INSN_PRIORITY` in HEX -- 7f000001 is the
        LAUNCH_PRIORITY sentinel, not a priority, so do not conclude "they
        tie" without checking every member prints the same value. Statement
        order is exhausted (four relocation sweeps, three re-runs) and so
        is the register tie, so the answer is in the dump or in the
        dependence list of that store.
     2. The park's own kept devices should be RE-PRICED FIRST after any
        further change: that is what changes 7 and 8 were, and together
        they were worth 4 rows and two devices removed.
     3. The permuter has never run on a word-exact body here, and now has
        a 4-row one.
     4. refsweep's log is `.agentwork/s05reg/sweeps.log` -- scoped to the
        842/10 body, so re-run it on this one.

   THE WORKING COPIES, all under `.agentwork/s05reg/`: `probe.py` (exact
   string probe driver with per-anchor count assertions), `alloc.py` (the
   allocno table above), `tally.py` (the (cand reg -> tgt reg) histogram
   over aligndiff's R rows, which is what named every merge), `relo.py`
   (the single-statement relocation sweep), and `best_842_10.c` /
   `best_final.c`.

   ===================================================================
   THE FIVE SURPLUS WORDS ARE CLOSED. EVERY PER-REGION OPCODE HISTOGRAM
   NOW NETS ZERO, so the whole remaining residue is a REGISTER
   PERMUTATION -- no missing, extra or mis-spelled operation anywhere.
   ===================================================================

   WHAT THE +5 ACTUALLY WAS, measured per jal-bracketed region (28 jals,
   both streams agree on all 28, so the regions pair exactly):

     region 2    +1 lw  +1 sh  -1 sw      a REDUNDANT RELOAD, not a nop
     region 9    -1 nop                   candidate FILLED a slot the target leaves empty
     region 18   +1 nop
     region 20   +3 nop
     region 27   +1 nop

   The dispatcher's partition ("four of the five are nops") was right in
   total and the FIFTH word was a real extra `lw'. The whole-body
   histogram read only `lw +1 / nop +4' -- the per-region split is what
   named each fault.

   FIX 1 -- THE EXTRA `lw' (region 2). The case-0 dress block read
   `*(s32 *)(c + 0x8) = *(s32 *)(*(u8 **)(c + 0x0) + 0x4);' -- re-reading
   the pointer it had just stored. Our cse does not forward that store, so
   it emitted `lw v1,0(s5)' before `lw v0,4(v1)'; the target has only
   `lw $a1,0x4($v0)' off the register still holding D_800DEBD8. Written
   off the symbol directly -- `*(s32 *)(D_800DEBD8 + 0x4)' -- the reload
   goes away. This is the SAME change this park's own table had already
   recorded as worth rows for the case-1 and case-2 copies of the dress
   block ("the same read written off D_800DEC28 directly"); case 0 had
   simply never had it applied. 847/192 -> 846/194.

   FIX 2 -- THE FOUR NOPS ARE A SOURCE STATEMENT-ORDER FACT, AND IT IS
   THE SAME FACT FOUR TIMES. Each nop site is a node-dress block that ends

       *(u8 **)(X + 0x0) = SYM;        -- and the other field stores
       ...
       *(s32 *)(X + 0x8) = *(s32 *)(SYM + 0x4);    <-- the load

   with the load written LAST. sched2 then has nothing independent left to
   put in its shadow, so `final_prescan_insn' prints the `#nop'. Moving
   that ONE STATEMENT EARLIER in its own block gives the load several
   independent stores to be covered by, and the nop disappears:

     BLOCK (all four are the same edit)                 WORDS / ROWS
     baseline after FIX 1                                846 / 194
     case-1 teardown D_800DEC00: load to position 1      845 / 190
     case-1 teardown D_800DEB70: load to position 1      844 / 178
     case-0 dress D_800DEBD8:    load to position 2      844 / 157
     case-1 dress D_800DEC28:    load to position 4      843 / 149
     case-2 dress D_800DEC28:    load to position 4      842 / 138  <-- WORD-EXACT

   Each was found by a single-statement RELOCATION sweep over the block's
   line range (move statement i to position j, all i,j) -- 12 to 56
   probes a block at 0.12 s each on an `onefunc' standalone. Every one of
   these stores is to a distinct offset of one object, so every
   permutation of the block is semantically identical; no gate is needed.
   **`stmtsweep' CANNOT FIND ANY OF THEM**: it skips every statement
   containing a deref, which is all five blocks entirely. That hole is
   recorded in the brief and this is a second, independent instance of it.
   The target's own emission is the confirmation, not the row count: at
   each site the target issues the load 2-4 insns early and fills the
   shadow with the `sb'/`sw'/`ori' that the candidate had put before it.

   A NOTE ON THE `ori' THE DISPATCHER'S .sched2 PLAN WOULD HAVE LOOKED
   FOR: a 0x808080 / 0xC0C0C0 constant IS split -- `li' is not one macro
   here, gcc's `large_int' split gives a separate `lui' and `ori' and
   sched2 schedules them apart, so the target's `ori $a2,$a2,0x8080' sits
   23 insns after its `lui'. That is real and it is what fills two of the
   target's shadows. But it is a CONSEQUENCE of the schedule, not a lever:
   nothing in the source names those two insns. The lever was the load's
   statement position.

   FIX 3 -- THE REGION-9 `nop' IS A BRANCH DELAY SLOT, NOT A LOAD SHADOW,
   AND IT PAID ONLY IN A PAIR. The target leaves the `beqz' of
   `if (m < r)' with an empty delay slot; our dbr filled it with `t = 0'
   (the first for-loop's counter init). It can only do that because in our
   body `r' and `t' get DIFFERENT hard registers, while in the target they
   share $v1 -- the WAR dependence on $v1 is what blocks the fill. Making
   the first loop's counter BE `r' (`for (r = 0; r < (m << 16); r += 0xD6666)',
   `t' then unused) creates that dependence. Alone it is a REGRESSION:

     merge t into r, alone                               843 / 141   (+1 word)
     move `b->unk_0C = b->unk_10 = b->unk_14 = 0;'
       below the `b + 0x6' store, alone                  841 / 134   (-1 word)
     BOTH                                                842 / 133  <-- kept

   Each change moves one nop in the opposite direction; only together are
   they word-exact. (This is the brief's "changes that only pay together".)

   FIX 4 -- TWO MORE PARTITION MOVES, read off the target's registers.
     the second loop's accumulator written as `m' rather than `r'
       (the target shares one register between `m' and that sum:
       `addu $s3,$zero,$zero' then `addu $s3,$s3,$v1', and all three
       `div $zero,...,$s3')                              842 / 127
     case 1's `for (i = 0x14; i >= 0; i--)' counter given its own
       name (`t', free after FIX 3) -- the target uses $s1 there and
       $s3 for case 0's search counter, so they are not one variable
                                                         842 / 124

   FIX 5 -- AND THEN THE ALLOCATION ITSELF MOVED, WORD-EXACT, FOR A
   `do { } while (0)' AT DEPTH 2 AROUND CASE 2's q DRESS BLOCK:
     depth 2 around case 2's q dress block               842 / 108
     plus `*(u8 **)(q + 0x0) = D_800DEC28;' first in
       that same block                                   842 / 107  <-- CURRENT
   `reg_n_refs += loop_depth' (flow.c:2128) is the whole mechanism: it
   raises the ref count of the node colour-record pointer `q' without
   emitting an instruction. **THE CHECK IS THE REGISTER, NOT THE ROW
   COUNT:** `q' is now `$s0' in the candidate AND in the target (words
   181, 418, 710 all read `lw s0,12(...)' against `lw $s0,0xC(...)', the
   rows differing only in the BASE), where before it was our `$s1'
   against the target's `$s0'.
     BE PRECISE ABOUT WHAT THAT PROVES AND WHAT IT DOES NOT. The case-0
     `x' chain is STILL our `$s0' against the target's `$s1'/`$v1', and
     `q' and `x' do not conflict, so one hard register can serve both.
     So this is the ORDER moving in the right direction on one quantity,
     not a demonstration that the 92-vs-86 inversion specifically fired.
     Re-read `-da' on this body before building on it.
     DEPTH IS A PARAMETER AND IT SATURATES AT 2: depth 1 on the same block
     is 842/129 and depth 2 is 842/108. Depth 3 MEASURES IDENTICALLY to
     depth 2 (842/108) -- same score, which is not the same claim as the
     same stream, and it was not checked byte for byte.
     PLACEMENT IS THE WHOLE VALUE, as always with this device: the same
     depth-2 wrapper around CASE 1's q dress block instead is 843/112
     (one word OVER -- see the compensation note below), and adding case
     1's wrapper ON TOP of case 2's is a regression at 843/122.
   Every per-region opcode histogram still nets ZERO on this body.

   HOW TO READ A REGISTER RESIDUE LIKE THIS ONE: tally the (candidate reg,
   target reg) pairs over the `R' rows. It is the cheapest diagnostic here
   and it is what produced FIX 3 and FIX 4 -- `cand $a2 -> tgt $s3' nine
   times named the accumulator, and `i' appearing as $s4 in BOTH cases 0
   and 1 while the target uses $s3 and $s1 proved they are two variables.

   Verified by hand on a pristine splice: 847/842, 192 aligned, and the
   candidate-only word list contains EXACTLY FOUR nops (e.g. candidate word
   607 `lw v0,4(v0)' immediately followed by 608 `nop'). The rest of the
   candidate-only list pairs off against target-only words elsewhere -- those
   are position moves. So four of the five surplus words are nops.

   A nop here is NOT an insn any optimiser emitted. It is printed at
   ASSEMBLY-OUTPUT time by `final_prescan_insn' (config/mips/mips.c:4498),
   which prints `#nop' at :4514 when the PREVIOUS insn was a load
   (`dslots_number_nops > 0') and:

       length == 0
       || reg_mentioned_p (mips_load_reg,  pattern)
       || reg_mentioned_p (mips_load_reg2, pattern)   -- DImode pair
       || reg_mentioned_p (mips_load_reg3, pattern)   -- MD_REG_FIRST
       || reg_mentioned_p (mips_load_reg4, pattern)

   and otherwise takes the `else' branch and counts `dslots_load_filled++'.
   cc1psx writes the text `#nop'; maspsx turns it into a real `nop'.

   WHAT THAT RULES OUT, so you do not spend the visit the way two other parks
   did:
   * **No cast, width change or arithmetic respelling removes a nop.** The nop
     is a function of WHICH INSN FOLLOWS A LOAD, nothing else.
   * **No instruction-free asm can EVER fill a load shadow** -- read the
     condition: `length == 0' is itself a trigger, so a zero-length asm makes
     the nop print anyway. Measured independently on func_b27_80174BEC, where
     an asm did win that ready-list position and the `.s' still carried the
     nop. The three asm devices are useless for THIS five words. (They remain
     useful for the 192 rows.)
   * **reorg cannot help.** `mips.md:115-133` carries three `define_delay's
     and only three -- branch, jump, call -- under its own comment that it
     cannot describe load delay slots, and `reorg.c' enqueues an insn only
     when `num_delay_slots (insn) > 0'. Neither reorg scan ever runs after a
     load. Do not read the `.dbr' dump for this.

   WHAT IS LEFT, AND IT IS ONE THING: the `else' branch. The nop disappears
   only when the insn immediately after the load has NONZERO length and does
   NOT mention the loaded register (nor its DImode partner, nor the MD regs).
   The only pass that orders insns that late is **sched2**, via
   `define_function_unit "memory" ... (eq_attr "type" "load") 2/3 0'
   (mips.md:148-156). So this is a SCHED2 READY-LIST question, and the source
   lever is to make an INDEPENDENT real insn available at that point -- the
   target evidently has one and the candidate does not. Read `.sched2`, find
   what is ready at the load's clock at each of the four sites, and ask what
   the target has there instead.

   Note the shape of candidate 607: `lw v0,4(v0)' loads into the register it
   indexes from, so the very next use is guaranteed to mention it. A spelling
   that gives the loaded value a DIFFERENT destination from its base, or that
   separates the load from its first use by one independent statement, is the
   direction -- and unlike a device it costs nothing if sched2 was already
   able to fill the slot.

   THE 192 ROWS ARE NOT YET MEANINGFUL. Close the five words first: a length
   gap inflates every aligndiff bucket, and `refsweep''s ranking key is
   inverted until it is gone.

   ===================================================================
   THE PARK'S OWN "WHAT TO TRY NEXT" ITEM 1 IS SOLVED, AND ITS STATED
   BLOCKER IS REFUTED FROM THE GCC SOURCE. The same single change moved
   func_s11_80024004 (481/227 -> 502/140, WORD-EXACT) and
   func_s03_80024020 (339/208 -> 359/76).
   ===================================================================

   The change is ONE instruction-free asm, the first statement of the
   `break' arm of the case-0 search loop:

       __asm__("" ::"r"(y));

   WHY IT WORKS. This header already named the target: "THE TENTH ALLOCNO IS
   THE SECOND COORDINATE'S PRE-MASK QUANTITY". It then recorded a
   HYPOTHESIS that blocked further work -- "the asymmetry is an artefact of
   the target's own higher pressure ... in which case the two facts are
   mutually causal and no source change reaches it". THAT HYPOTHESIS IS
   FALSE, and the gcc source settles it without a compile:

   * The tie is made by local-alloc's `combine_regs' (local-alloc.c:1831),
     which refuses when `reg_qty[input] < 0'; local-alloc.c:470-473 sets
     `reg_qty = -1' exactly when `reg_basic_block[i] < 0' (referenced in
     MORE THAN ONE basic block) or `reg_n_deaths[i] != 1'.
   * `combine_regs' reads reg_qty / reg_basic_block / reg_n_deaths and
     NOTHING about global pressure, and local_alloc runs BEFORE
     global_alloc and reload (toplev.c:3585 vs :3617). So the causality is
     ONE-WAY: the tie is decided first, the spill follows from it. The two
     facts are not mutually causal and a source change does reach it.
   * The reach is a REFERENCE TO THE BIASED VALUE IN A SECOND BASIC BLOCK.
     That makes `reg_basic_block[y] < 0', the `andi 0xFFFF' no longer ties,
     y's pre-mask value becomes the tenth conflicting call-crossing
     allocno, and `b' -- the ninth and last to fit -- loses its register
     and goes to its `REG_EQUIV' memory, its incoming argument home at
     0xA4($sp). All 14 `lw $tN, 0xA4($sp)' reloads and the prologue
     `sw $a1, 0xA4($sp)' now appear in this body too.

   THE ARITHMETIC, from `-da' on the standalone (confirming this header's
   own figures with current pseudo numbers). `b' is pseudo 81: 54 refs,
   live_length 1240, 26 calls crossed, priority
   `floor_log2(54)*54*10000/1240 = 2177'. It is the THIRTY-FIRST of 42
   allocnos and the TENTH call-crossing one; there are nine callee-saved
   registers. The nine above it are 92, 86, 88, 89, 100, 101, 83, 87, 84.
   `b''s 1240 is ALREADY the `update_equiv_regs' doubling
   (local-alloc.c:1105, gated at :1043 on `reg_n_sets != 1'), so the
   REG_EQUIV doubling is not the discriminator -- it applies in both the
   target and this body. Only the allocno COUNT differs.

   WHY NOT PLAIN C, MEASURED. A cancelled pair is INERT here at every
   position tried -- combine folds the two addiu away before flow counts
   the references, so the second-block reference never exists:
     y++; y--; after the `if'                 825 / 363   (= base, inert)
     y++; y--; inside the `break' arm         825 / 363
     y++; y--; after `ay += ty;'              825 / 363
     y++; y--; after `ax += tx;'              825 / 363
     y++; y--; after the loop                 825 / 363
     x++; x--; after the `if'                 825 / 363
   and splitting the chain into more locals is inert too, which this header
   already recorded and which re-measures the same way:
     j/k pre-shift sums for both coords       825 / 361
     k pre-shift sum for y only               825 / 367
     k shifted local, then y = k + 0x20       825 / 366
     explicit (u16) casts at both call sites  825 / 363
   The pure-input asm is the only carrier that works, which is exactly the
   case the asm-device ruling of 2026-11-30 describes.

   PLACEMENT IS THE WHOLE VALUE:
     asm r(y) in the `break' arm              847 / 192   <-- KEPT
     asm r(y) after `ay += ty;'               847 / 192
     asm r(y) after the `if'                  846 / 202
     asm r(y) BEFORE the `if' (SAME block)    825 / 365   (no effect -- the
                                                           BLOCK BOUNDARY is
                                                           the lever, not the
                                                           use)
     asm r(y) after the loop                  827 / 375
     asm r(x) AND asm r(y) after the `if'     854 / 399
     nothing                                  825 / 363

   WHAT IS LEFT, 2026-12-01 (agent-s05nop): 107 ALIGNED ROWS ON A
   WORD-EXACT BODY -- 93 REGISTER-ONLY rows, plus 14 rows that are five
   position moves (the x chain's `andi'+`move' at candidate 139-140
   against target 142-143; `lh $v1,0x4C($sp)' at 459 against 458;
   `addiu $a0,$sp,0x40' at 468 against 467; and in case 2's dress block
   `lui $a0,(0x808080>>16)' and `sw $s1,0x0($s0)' at 759-760 against
   754/766 plus `lw $t0,0xA0($sp)' at 776 against 775). The position moves
   and the register residue are ONE CAUSE: what is left of the
   callee-saved assignment is still a PERMUTATION of the target's -- the
   SURVIVING pairs are `cand $s2 -> tgt $s4' (the node `n'), `cand $s3 ->
   tgt $s1' (case 1's and case 2's loop counters) and `cand $a1/$a2/$s1 ->
   tgt $s1/$s2/$s3' (j, k and m). `q' now AGREES at $s0 (see FIX 5).
   THE FIGURES BELOW ARE FROM THE 842/124 BODY, i.e. BEFORE FIX 5 moved
   the allocation -- re-read `-da' before acting on them. They are kept
   because the METHOD is what transfers:

     allocno order (greg, 43 allocnos): 93 95 176 533 545 92 86 363 88 274
       89 517 692 297 316 97 129 279 90 91 202 661 100 101 83 278 206 676
       87 84 81 80 528 357 82 341 94 85 98 99 642 489 599
     dispositions: 92 in 16(s0)  86 in 17(s1)  88 in 18(s2)  89 in 19(s3)
       87 in 20(s4)  82 in 21(s5)  101 in 22(s6)  83 in 23(s7)  84 in 30(fp);
       80 and 81 (p and b) SPILLED, which is what the target does too.
     `floor_log2(refs)*refs*10000/live_length' off `.lreg' REPRODUCES that
       printed order POSITION FOR POSITION (checked, 21 of the 43):
         93=34545 (19 refs/22 insns)   95=30000 (6/4)
         92=15263 (29/76)              86=11822 (48/203)
         88= 9283 (57/307)             89= 7941 (27/136)
         97= 6250 (5/16)               90= 5869 (9/46)
         91= 5409 (11/61)             100= 4117 (7/34)
        101= 4000 (7/35)               83= 3827 (32/418)
         87= 2368 (12/152)             84= 2307 (10/130)
         81= 2177 (54/1240)            80= 2014 (54/1340)
         82= 1791 (30/670)             94=  945 (7/148)
         85=  777 (7/180)              98=  742 (10/404)
         99=  719 (10/417)
       So the priority model is CONFIRMED on this body and the question is
       arithmetic, not guesswork.
     The target wants 86 in $s0, 92 in $s2 and 88 in $s4 -- i.e. 86 must
       OUTRANK 92, and two other call-crossing allocnos must land between
       86 and 92 and between 92 and 88. 92 is the pseudo our stream keeps
       in $s0, which carries case 0's `x' chain (29 refs / 76 insns,
       crosses the loop's 2 inner calls, not a pointer); 86 is a pointer
       with 48 refs / 203 insns crossing 11 calls.
     NOTE the live lengths here are NOT pinned by the matching stream:
       `reg_live_length' is recomputed by SCHED1, which runs BEFORE both
       allocators, so it is the sched1 stream that prices these -- not the
       final one that matches the target. The brief's "once the stream is
       byte-exact every live length is pinned" does NOT close this door.

   THE OTHER HALF OF THE SAME FACT, read off the listing: the target's
   `x' post-mask value is $s1 and its `y' post-mask value is $s0, i.e.
   **x and y are swapped relative to this body**. The pre/post-mask SPLIT
   of y is already correct here (the asm device below bought it).

   MEASURED AND REJECTED TODAY on the 842/124 body (all word-exact unless
   noted; CANARY re-read 842/124 before and after each batch):
     decl `s32 y;' before `s32 x;'                       842 / 124  inert
     compute y before x in the loop                      842 / 124  inert
     both                                                842 / 124  inert
     decl `s32 ay;' before `s32 ax;'                     842 / 124  inert
     `ay = ax = i = 0;'                                  842 / 127
     increment order ax,i,ay (park has ay,i,ax)          842 / 128
     do { y = ...; } while (0);                          845 / 138
     do { y = ...; } while (0); at depth 2               845 / 138
     do { x = ...; } while (0);                          843 / 132
     do { x = ...; y = ...; } while (0);                 843 / 135
     do { <the whole if/break> } while (0);              842 / 204
     a SECOND pure-input asm on x as well as y           850 / 333
     the pure-input asm on x INSTEAD of y                842 / 124  identical
     case-2 loop counter given its own name              842 / 161
     the step index `i' given its own name               842 / 172
     the search-loop counter given its own name          842 / 124  inert
     the accumulate counter given its own name           842 / 123  (-1; a
       new declaration for one row, not adopted -- re-price it if you
       are also moving declaration order for spill slots)
     accumulate counter written as `r' (sharing with the
       first loop, which is what the target's $v1 does)  842 / 189
     accumulate counter as a fresh name while `t' holds
       case 1's counter                                  842 / 189
   Note `asm r(x)' and `asm r(y)' measure BYTE-IDENTICALLY, which confirms
   this park's own reading that the BLOCK BOUNDARY is the lever and the
   particular value used is not.

   TARGET 842 words. BEST BUILT **842 words, 107 ALIGNED DIFFERENCES**
   (tools/decomp/aligndiff.py); `ovlverify' reports 114 masked, i.e. almost
   the same figure -- with the length gap gone the two measures nearly
   coincide, and the 7-word spread is the handful of transpositions listed
   above. 1 member, 842 words (tools/decomp/dngfam.py), so no
   replication value (`dngfam' measures REPLICATION, not genre). relcand ok
   (10 data symbols, 28 calls). declcheck clean. It owns jtbl_s05_80024008
   (5 words, settled below).

   --- THE ORIGINAL 2026-11-26 HEADER FOLLOWS, FOR ITS MEASUREMENTS ONLY ---

   THE FIGURE BREAKS DOWN AS: 255 register-only rows, 20 opcode rows,
   51 target-only words, 37 candidate-only words. 14 of the 51 target-only
   words are `lw $tN, 0xA4($sp)' and one is `sw $a1, 0xA4($sp)'.

   VERDICT: ALLOC, and it is ONE ALLOCNO. The whole residue is that the
   target SPILLS BOTH PARAMETERS p AND b to their incoming argument homes
   (0xA0 and 0xA4 off $sp) and reloads them through $t0/$t1 at every use,
   while this body spills only p and keeps b in $fp. Frames are IDENTICAL --
   `.frame $sp,160,$31  vars= 88, regs= 10/0, args= 32' in both, and both
   save s0..s7, fp, ra in the same order. The 17-word deficit is b's 14
   reload words plus their load-delay `nop's; the 255 register-only rows are
   the same instruction with $s8 as the base where the target has $t0/$t1,
   plus the one-position shift of every callee-saved name that follows from
   it.

   THE COLOUR COUNT, measured off -da `.greg' rather than guessed. At the
   switch dispatch, eight values are live: p, b, c, s, o, w, tx, ty. Case 0's
   search loop adds i, ax, ay and the two coordinates; case 1's spawn loop
   adds i, the hoisted D_800DEC28, n, q, m and e. This body's allocation
   order ends `... 87 82 84 81 80 531 362 346 85 98 99' -- e, c, o, b, p,
   then w, tx, ty -- and the dispositions are
   `81 in 30  82 in 21  83 in 22  84 in 23  86 in 17  87 in 20  88 in 18
   89 in 19 ... 92 in 16', i.e. b=$fp, c=$s5, s=$s6, o=$s7, q=$s1, e=$s4,
   n=$s2, i=$s3, m=$s0 -- NINE registers for nine allocnos, with p, w, tx and
   ty spilled. The target needs a TENTH, so b goes too.

   THE TENTH ALLOCNO IS THE SECOND COORDINATE'S PRE-MASK QUANTITY, and that
   is where this body stops. In the target's search loop the x chain is tied
   into one register
     sll $v1,$v1,6 / addiu $s1,$v1,0x20 / andi $s1,$s1,0xFFFF
   and the y chain is NOT
     sll $v0,$v0,6 / addiu $s2,$v0,0x20 / andi $s0,$s2,0xFFFF
   so y costs two callee-saved registers where x costs one. This body ties
   both ($s1 and $s0). The tie is local-alloc's `combine_regs'
   (local-alloc.c around 1759): it refuses to tie an output to a dying input
   whose `reg_qty' is -1, which is the case when the input is not local to
   the block or dies more than once. Both chains here are straight-line
   inside one basic block with one death each, so both tie.

   HYPOTHESIS, NOT MEASURED: the asymmetry is an artefact of the target's own
   higher pressure -- p and b being spilled gives reload more $t temporaries
   to place, and the y chain loses its tie as a consequence -- in which case
   the two facts are mutually causal and no source change reaches it. The
   alternative, that the biased coordinate crosses a basic-block boundary in
   the original (which would explain the missing tie AND the missing
   `flow.c:2143' LOG_LINK at once), was looked for and no plausible source
   shape produces it: the two calls that consume the coordinates sit in the
   same basic block in the target's own listing.

   THE INSTRUCTION STREAM OF THE SEARCH LOOP NOW MATCHES EXACTLY, which is
   how the above was isolated. Getting there needed one non-obvious fact:

   `addiu $s1, $v1, 0x20' AFTER AN `sll ... 6' NEEDS TWO USES OF THE BIASED
   VALUE. combine.c:3792 rewrites `(plus X C)' as `(ior X C)' whenever
   `nonzero_bits' says the operands share no bits, and a left shift by 6
   always clears the low six, so every one-use spelling emits
   `ori $reg,$reg,0x20'. SIX spellings measured on a standalone probe, all
   `ori': one expression with a u16 destination; an s32 step local with two
   sets; a u16 step local with two sets; an s16 step local; a sum local then
   scale-and-bias; and scale into a local then bias at the use. What lands
   `addiu' + `andi 0xFFFF' is coordinates that are PLAIN s32 LOCALS with the
   `u16' conversion coming from BOTH callees' parameter types -- two uses of
   the biased value, so flow.c builds no LOG_LINK from the plus to either and
   combine never sees the shift. `x = (x + 0x20) & 0xFFFF' also keeps the
   `addiu' but narrows the mask to `andi 0xFFE0' (`simplify_and_const_int'
   ands the constant with the operand's nonzero bits), which is one wrong
   word, and it measured 780 words / 516 rows against 780 / 512 for the
   `ori' form at that stage.

   SO func_800A4688 AND func_800BCB04 BOTH TAKE u16 COORDINATES HERE. That
   is a real claim about two LANDED resident bodies and it needs saying out
   loud: csrc/ovl_dungeon_8009F644.c defines
   `s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)' and its
   own comment says "Nothing calls this function anywhere in the project, so
   the width is unwitnessed" -- this body is the first witness, and it wants
   `face' and `ang' SIGNED: the listing passes `(s16)func_800BCB04(...)'
   with `sll 16'/`sra 16' and `*(s16 *)(s + 0x2A)' with a plain `lh', where
   u16 parameters would have forced an `andi 0xFFFF' and an `lhu'. The
   declaration block below therefore carries a unit-local alias
   `func_800A4688s' and leaves the landed definition alone. func_800BCB04 is
   declared `s32 func_800BCB04(u16, u16, s16)' in this unit; the two call
   sites here want exactly that, and the case-0 tail site confirms it
   independently with `lhu $a0, 0x22($sp)' / `lhu $a1, 0x26($sp)'.

   IT OWNS A JUMP TABLE AND THE TABLE IS SETTLED AND MEASURED.
   jtbl_s05_80024008, 5 words = 5 cases + 0 pad, dispatch bound 5, 5 distinct
   targets (tools/decomp/jtcheck.py; MYTABLES.txt agrees). MINVAL IS 0 --
   the listing has a bare `sltiu $v0, $a1, 0x5' with no subtraction -- and
   the range check's `beqz' goes to the function's EPILOGUE, which is not one
   of the five entries, so there is no `default:' among them and none is
   written. Entries in listing order:
     0 -> .Ls05_800240C8   1 -> .Ls05_8002467C   2 -> .Ls05_80024AB0
     3 -> .Ls05_80024C78   4 -> .Ls05_80024CB8
   which is ascending by entry address, so case order IS entry-address order.
   NOT INFERRED FROM A WORD COUNT: a standalone `tools/cdkgcc -S' of this
   body emits `.rdata / .align 3 / $L62: .word $L3, $L29, $L48, $L57, $L59',
   five entries, ascending, matching the listing one for one.

   WHAT THE BODY DOES. A five-state cutscene director on *(s16 *)(p + 0xA),
   relinked from the same family as csrc/ovl_dng_s12.c func_s12_80024020
   (dngcallee.py, 10 of 22 symbols with a clean gap at 9/22; dngtwin found
   NOTHING at 0.70 for this stub). s = *(u8 **)p, o = *(u8 **)(s - 0x14),
   w = s - 0x20, and tx/ty are the step pair D_8006CCD8/D_8006CCE8 indexed by
   `(*(u16 *)(s + 0x2A) >> 9) & 7'. State 0 projects the party record into b,
   re-registers the renderable, dresses c from D_800DEBD8, asks func_800A05A4
   for a target and -- if there is none -- walks the facing direction with
   func_800BCB04/func_800A4688 until it is blocked, then solves a
   constant-acceleration path into p + 0x44/0x48/0x4C and seeds b's velocity
   half. State 1 spawns 21 smoke nodes running func_s05_80024D44, each one
   jittered by a func_800DBA90 rotation of a -(rand() & 0x1FF) vector, then
   advances b and retires once both axes line up with s + 0x72/0x73. State 2
   spawns 81 nodes running func_s05_80024E98. State 3 fades c + 0xC by
   0xFFEFEFF0 until its low byte reaches 0. State 4 is the teardown.

   EVERY FACT MEASURED ON THIS BODY, in the order it was priced. The counts
   are aligndiff rows at the state the body was in when measured, so only the
   last column is priced against the body below.

     SPELLING                                            WORDS / ROWS
     first compile, before any of the below               784 / 527
     case 0 dress block with +0x10 and +0x8 in the
       donor's order instead of the listing's             784 / 527
     rec + 0x8 and rec + 0xC read back in place
       instead of through a local (two loads, `lh'
       for the test and `lhu' for the sum, where the
       target has one `lh')                               784 / 527
     the same two reads through locals, and
       *(s16 *)(s + 0x2A) through a local too             780 / 512
     tx * (*(s16 *)(p + 0x50) * 0x66666)                  780 / 512
     tx * 0x66666 * *(s16 *)(p + 0x50)                    798 / 510
     case 0's else arm keyed on its own local `e'         798 / 510
     the same arm keyed on `n', the local cases 1
       and 2 already use for the func_8003FD64 node       829 / 370
     *(s32 *)(q + 0x8) = *(s32 *)(*(u8 **)(q + 0x0)
       + 0x4) in case 1                                   829 / 370
     the same read written off D_800DEC28 directly        828 / 364
     the same change in case 2                            827 / 364
     coordinates as u16 locals, `ori 0x20'                827 / 364
     coordinates as s32 locals, `addiu 0x20'              827 / 368
     the two rec angle gates with the arms the
       target's way round                                 827 / 367
     e = (u8 *)n + 0x20 after the m clamp                 827 / 367
     the same assignment before the clamp                 827 / 366
     the c + 0x8 reads in case 1's teardown written
       off D_800DEC00 and D_800DEB70 directly             825 / 363

   MEASURED AND FREE, so not the reason anything above moved:
     declaring `i' first in the local list                 -- / no change
     n = (UnkNode *)(p - 0x20) as its own statement        -- / no change
     a local holding D_800DEC28 across case 1's loop
       (cse propagates the SYMBOL_REF into the store and
       the local disappears, which is the levers file's
       "cse eats every plain-C way of buying a reference
       to an ADDRESS")                                     -- / no change
     one s32 step local shared between the two
       coordinates, two sets                               -- / no change
     removing the then-unused u16 coordinate locals        -- / no change

   THREE THINGS THE LISTING SETTLES THAT ARE EASY TO GET WRONG, all read off
   the encodings rather than the mnemonics:
     the biased coordinate is `20007124' = addiu, NOT ori;
     `0x300 - j * 32 - j * 8' is the source order that emits
       `sll 3 / subu / sll 5 / subu', because fold's split_tree
       (fold-const.c:991, caller at 4201) rewrites `C - A - B' as
       `(C - B) - A';
     `b->unk_14 -= 0x4000 + (rand() << 2)' is what emits
       `addiu -0x4000' on the loaded word then `subu'; written
       `b->unk_14 - 0x4000 - (rand() << 2)' the same split_tree path gives
       `a - (r + 0x4000)' and costs 3 rows -- that one is measured on
       func_s05_80024E98 in this unit, which lands at 0 with it.

   WHAT TO TRY NEXT, in the order I would try it:
     1. [SOLVED 2026-12-01 -- the pure-input asm in the `break' arm gives
        the second coordinate's pre-mask value its own quantity.]
     2. failing that, price a `volatile s32' on the two coordinates: it is
        the one spelling measured to produce `addiu 0x20' + `andi 0xFFFF'
        AND a separate quantity (probe variant w6), but it costs a frame
        slot and a store/load pair per coordinate, so it is a DEVICE and it
        was not tried on the real body.
     3. the permuter. It was not run -- this batch's agents do not run it.

   WHAT TO TRY NEXT, 2026-12-01 (agent-s05nop), on the WORD-EXACT 842/107
   body. The body is word-exact, so `refsweep's ranking key is now CORRECT
   here and every per-region histogram nets zero -- do not look for a
   missing operation, a cast, a width or a sign extension. There is none.
     0. **THE SAME DEVICE, THE SAME MECHANISM, THE REMAINING QUANTITIES.**
        FIX 5 closed `q' with ONE depth-2 `do { } while (0)' and the
        surviving pairs are `cand $s2 -> tgt $s4' (the node `n'), `cand
        $s3 -> tgt $s1' (the case 1/2 loop counters) and `cand $a1/$a2/$s1
        -> tgt $s1/$s2/$s3' (j, k, m). Each is another allocno that needs
        its priority moved, and `reg_n_refs += loop_depth' around a GROUP
        of that quantity's references is the lever that has now worked
        once here. Re-read `-da' on THIS body first (the figures in the
        section above are from the 842/124 one), identify the pseudo for
        `n' and for the counters, and wrap a group of their references --
        depth 2, since depth 1 under-shoots and depth 3 is identical.
        The negatives already measured on this body:
          2nd wrapper on case 1's q dress block, depth 1  843 / 122
          the same at depth 2                             843 / 122
          case 1's 0x808080 through the local `u'         840 / 115
          case 2's 0x808080 through the local `u'         840 / 115
            (both are -2 WORDS, so they are PAIRING candidates for
             anything that is +2 -- not failures)
          depth 2 around case 1's `n->unk_08' store group 828 / 294
          depth 2 around case 2's `n->unk_08' store group 828 / 288
          depth 1 around either of the same two groups    828 / 306, 288
          depth 2 around both                             828 / 294
          depth 1 / depth 2 around case 0's c dress block  842/148, 842/148
          depth 1 / depth 2 around the D_800DEC00 teardown 842/107 (inert),
                                                           842/140
          depth 1 / depth 2 around the D_800DEB70 teardown 843/112, 843/145
        So of the five dress blocks, ONLY case 2's responds -- the device
        is not generic to the shape, it is specific to that block's
        position in the allocno order.
        **DO NOT RE-TRY THE `n->unk_08' GROUPS.** They are 14 words SHORT,
        not a near miss: wrapping them makes `n->unk_08' loop-invariant to
        `loop.c' and the repeated load is hoisted out, so the device
        deletes real instructions. That is the opposite failure from the q
        dress blocks, where every statement writes a DIFFERENT offset and
        nothing can be hoisted -- which is probably why the q blocks are
        the ones that work. Pick the group to wrap by asking what in it
        could become invariant, not by which quantity you want weighted.
     1. [HISTORICAL, SOLVED BY FIX 5] MOVE ALLOCNO 92 (priority 15263, 29 refs / 76 insns -- the
        case-0 `x' chain, our $s0) BELOW ALLOCNO 86 (11822, 48 refs /
        203 insns, a pointer crossing 11 calls -- our $s1). That one
        inversion is the head of the whole 120-row register cascade, and
        the table above makes it arithmetic: 92 needs its length roughly
        doubled or its refs cut to the 23-ref band, or 86 needs refs
        enough to pass 15263 (at length 203 that is 64 refs at
        floor_log2 5, or 48 refs would need length <= 157).
        **Do not re-try the x/y spellings** -- declaration order, statement
        order, four `do { } while (0)' placements and a second asm are all
        priced above and none of them moved it.
        **THE AXIS IS CONFIRMED AND HAS ALREADY PAID -- see FIX 5 above.
        Raising `q's loop-depth-weighted ref count with a depth-2
        `do { } while (0)' around CASE 2's q dress block is word-exact and
        took the body from 842/124 to 842/107, and `q' now gets the same
        $s0 the target gives it. Everything below was measured BEFORE that,
        on the 842/124 body, and is kept for its negatives.**

          do { do { <case 1's whole q dress block> } while (0); } while (0);
                                                    843 / 112

        12 rows better than the park body, and its ONLY defect is a SINGLE
        `nop' in region 18 -- every other region still nets zero, so this
        is a one-word pairing problem and not a wrong mechanism. What was
        measured around it, all on the 842/124 base (CANARY 842/124 before
        and after each batch):
          depth 1, case 1's q dress block               843 / 131
          depth 2, case 1's q dress block               843 / 112  <-- LEAD
          depth 3, case 1's q dress block               843 / 115
          depth 1, case 2's q dress block               842 / 129
          depth 1, BOTH q dress blocks                  843 / 118
          depth 2, first four statements only           844 / 137
          depth 2, last three statements only           844 / 131
          depth 2, load moved OUT, before the wrapper   845 / 120
          depth 2, load moved OUT, after the wrapper    845 / 126
          `q++; q--;' after `q = (u8 *)n->unk_0C;'      842 / 124  inert
          pure-input asm on q at the same point         843 / 128
        and, inside the LEAD body, a full single-statement relocation
        sweep of the eight wrapped statements (56 probes): NOTHING reaches
        842 -- every position is 843 or 844, best 843/111 -- so the `nop'
        is not the load's position inside the wrapper.
        A relocation sweep of the nine `n->unk_08' stores above the
        wrapper (72 probes) offered exactly one 842: `move 5->0', which
        puts `*(... + 0x8) += vec.vz << 12;' BEFORE the
        `*(... + 0x8) = b->unk_08 + ...' that initialises that word.
        **THAT IS A DIFFERENT PROGRAM and it is rejected**, not kept -- it
        is the same read-modify-write-before-its-store shape the brief
        records for func_8009E798. Nothing else in 72 probes was
        word-exact.
        **SUPERSEDED BY FIX 5 (842/107, clean shape) -- KEPT AS THE RECORD
        OF A COMPENSATION BODY AND WHY IT WAS NOT TAKEN.**
        A WORD-EXACT 842/121 EXISTS AND IS DELIBERATELY NOT THE PARK
        BODY -- IT IS WORD-EXACT BY COMPENSATION. The recipe is three
        changes on the body below:
          i.   the depth-2 `do { do { ... } while (0); } while (0);'
               around case 1's whole q dress block (the LEAD);
          ii.  case 1's `*(s32 *)(q + 0xC) = 0x808080;' written through
               the local `u' (`u = 0x808080; *(s32 *)(q + 0xC) = u;' --
               legal, `u's last read is the `rec + 0xC' arms above and it
               is reassigned from `s + 0x2A' each iteration). Worth -2
               WORDS on its own: on the park body it reads 840/131 and on
               the LEAD 841/117. Doing it in case 2 as well adds nothing
               (840/133, 841/117).
          iii. `b->unk_0C = b->unk_10 = b->unk_14 = 0;' put BACK above the
               `b + 0x6' store (undoing half of FIX 3), which is +1 word.
        Together: 842 / 121.
        **WHY IT IS NOT ADOPTED:** its per-region histograms are
        `region 14: j -1, nop -1' and `region 18/20: nop +1' each. The
        total is zero but the SHAPE is worse than the body below, whose
        every region nets zero -- it is three fewer rows bought with a
        MISSING JUMP, i.e. our `find_cross_jump' collapsing one arm of the
        `if (r <= 0)' / `else' pair that the target keeps separate
        (target: `bgtz / nop / j / subu(slot) / addu'; candidate:
        `bgtz / addu(slot) / subu / addu'). A bare `__asm__("")' in either
        arm does NOT restore the `j': measured 846/127, 845/125, 842/121
        and 842/120 for the four placements, and the 842/120 one trades
        the `j' for a `bgtz'->`blez' swap, which is worse again. So the
        121 body is a real 3 rows ONLY IF that cross-jump is also fixed,
        and nothing tried fixes it. Pick it up from here rather than
        re-deriving it.

        **WHERE THE LEAD'S ONE WORD IS, read off its own stream:** the
        `nop' is at candidate word 529, immediately after
        `lw $t1,0xA4($sp)' -- and the target fills that slot with
        `lui $a2,(0x808080 >> 16)'. In the park body the same `lui' DOES
        fill that shadow; in the lead body it has moved to word 544 and
        the slot goes empty. The reason is visible in the register: the
        lead puts the 0x808080 constant in **$a0**, which is also the
        first argument register for the `jal' 15 insns later, so sched2
        cannot float it as freely; the park body and the target both use
        $a2. So the pairing to look for is NOT another statement move --
        it is anything that keeps that constant out of $a0. The
        paired-change precedent is already in this header (FIX 3 above).

        Two further axes NOT yet tried, in order of cheapness:
          a. the `.lreg' length of 92 is a SCHED1 quantity, so anything
             that changes where sched1 puts the x chain relative to the
             loop's two calls changes the denominator without changing
             the final stream. Read `.sched' (sched1) for the x chain's
             clocks before spelling.
          b. the word that pairs with the depth-2 wrapper above. That is
             the shortest path to 112 rows and it is a word-count hunt,
             not a row hunt: the wrapper's cost is one `nop' in region 18
             (the case-1 dress block) and the nine candidate positions
             around it are all priced above.
     2. The 4 non-register rows are three position moves (listed above)
        and are almost certainly consequences of (1), not separate faults
        -- two of the three are IN the x chain. Do not spell against any
        of them until (1) moves.
     3. THE SWEEPS, RE-RUN ON THE 842/107 BODY (each confirmed
        "base 107 rows, 842/842 words" first, so none of these is a
        contaminated run):
          partsweep   "no partition helps"
          stmtsweep   "5 movable assignment(s)", "no safe move helps"
          widthsweep  "no width change helps"
          devsweep    ONE find, 842/104 -- **REJECTED AS UNDEFINED
                      BEHAVIOUR**, see the gate below
          refsweep    "22 name(s), 5486 candidate insertion point(s)",
                      "no cancelled pair helps"
        ALL FIVE ARE THEREFORE EMPTY ON THIS BODY, with every one of them
        printing "base 107 rows, 842/842 words" first. Per the brief, an
        empty sweep means the sweeps found nothing, not that there is
        nothing -- and the thing they cannot see is the one that paid
        today: statement position across a deref (FIX 2) and a
        `do { } while (0)' placed by hand on a chosen quantity (FIX 5).

        **devsweep's ONLY FIND IS UB AND THE SPLIT PROVES THE ROWS WERE
        THE UB.** It proposed `if (j) { func_800478B8(c); } else
        { func_800478B8(c); }' as the FIRST STATEMENT OF `case 2:'
        ("1 device(s) already in the body, 164 statement(s), 22 name(s)
        -> 3772 candidates per round; round 0: 104 rows, 842 words"), and
        `j' is a plain local that NOTHING assigns on any path reaching
        that point -- case 2 is entered straight from the switch and `j'
        is only ever written in case 0 and inside case 1's loop. Its
        `best.c' carries the device, so **do not take that file**.
        Re-placed on every name that IS definitely assigned there (the
        three parameters and the six locals set before the switch), the
        3 rows do not survive:
          if (s)   842 / 107   (= base, inert)
          if (o)   842 / 107   (inert)
          if (i)   843 / 108
          if (c)   845 / 115
          if (w)   843 / 133
          if (tx)  843 / 133
          if (ty)  843 / 133
          if (p)   843 / 133
          if (b)   843 / 133
          do { } while (0) around it, no condition at all   842 / 107
        So the device is worth NOTHING here once it is legal, and the
        reported 104 was the uninitialised read. This is the third
        recorded instance of the pattern (func_800ADE74, func_s62_80024DAC,
        this one) and the gate cost nine probes.
     3b. ALL FIVE BLOCK RELOCATION SWEEPS WERE RE-RUN ON THE 842/124 BODY
        and every one is EMPTY -- no single-statement move inside any of
        the five dress blocks (line ranges 80:87, 224:231, 247:250,
        262:271, 299:306 of the body below) reaches 841, 840, or 842 with
        fewer than 120 rows. The moves that DID pay are already in the
        body; the space is exhausted at the single-move level. CROSS-BLOCK
        PAIRS WERE THEN SEARCHED TOO -- the five best word-exact singles
        from each block, all 10 block-pairs, 250 probes -- and NOT ONE
        pair is below 124 rows. Statement position inside the dress blocks
        is finished; do not sweep it again.
     4. The permuter now has a word-exact 124-row body to work from, which
        is the first time that has been true for this park.

DECLARATIONS
s32 rand(void);
void func_800478B8(u8 *);
s32 func_8004491C(UnkNode *, u32);
UnkNode *func_8003FD64(s32, void *);
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A4688s(u16, u16, s16, s16, s32) __asm__("func_800A4688");
s32 func_800A56E0(s32);
s32 func_800BCB04(u16, u16, s16);
void func_800DBA90(u8 *);
void func_s05_80024D44(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s05_80024E98(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern u8 D_80045340[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u8 D_800DEB70[];
extern u8 D_800DEBD8[];
extern u8 D_800DEC00[];
extern u8 D_800DEC28[];
END DECLARATIONS */
void func_s05_8002401C(u8 *p, UnkVec *b, u8 *c)
{
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q;
    u8 *e;
    UnkNode *n;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 r;
    s32 u;
    s32 x;
    s32 tx;
    s32 ty;
    s32 ax;
    s32 ay;
    UnkVec v;
    s16 out[4];
    u8 rec[0x20];
    SVECTOR vec;

    s = *(u8 **)(p + 0x0);
    o = *(u8 **)(s - 0x14);
    w = s - 0x20;
    k = (*(u16 *)(s + 0x2A) >> 9) & 7;
    tx = D_8006CCD8[k];
    ty = D_8006CCE8[k];
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (func_8003DE58(*(u8 **)(*(u8 **)(w + 0xC) + 0x8), (UnkSlot *)*(u8 **)(w + 0xC), out,
                          0) == 0)
        {
            out[0] = out[1] = 0;
            out[2] = ((*(u16 *)(o + 0x14) & 0x8000) != 0) ? -0x30 : 0;
        }
        b->unk_00 = *(s32 *)(*(u8 **)(w + 0x8) + 0x0) + (out[0] << 16);
        b->unk_04 = *(s32 *)(*(u8 **)(w + 0x8) + 0x4) + (out[1] << 16);
        b->unk_08 = *(s32 *)(*(u8 **)(w + 0x8) + 0x8) + (out[2] << 16);
        n = (UnkNode *)(p - 0x20);
        func_8004491C(n, (u32)D_80045340);
        *(s16 *)(c + 0x1C) = *(s16 *)(c + 0x1E) = 0x1000;
        *(u8 **)(c + 0x0) = D_800DEBD8;
        *(s32 *)(c + 0x8) = *(s32 *)(D_800DEBD8 + 0x4);
        *(s32 *)(c + 0xC) = 0x808080;
        *(u16 *)(c + 0x14) |= 0xC;
        *(u8 *)(c + 0x4) = 0;
        *(u8 *)(c + 0x5) = 0;
        *(s16 *)(c + 0x10) = 0x20;
        *(s32 *)(s + 0x60) = func_800A05A4(s, *(u8 *)(o + 0x24), *(u8 *)(o + 0x25),
                                           *(s16 *)(s + 0x2A), (s16)func_800A3820(5));
        if (*(s32 *)(s + 0x60) == 0)
        {
            ax = ay = m = 0;
            while (m < func_800A3820(5))
            {
                x = (*(u8 *)(o + 0x24) + ax) * 64 + 0x20;
                k = (*(u8 *)(o + 0x25) + ay) * 64 + 0x20;
                if ((s16)func_800A4688s(x, k, (s16)func_800BCB04(x, k, -0x400),
                                        *(s16 *)(s + 0x2A), *(s32 *)(s + 0x60)) != 0)
                {
                    __asm__("" ::"r"(k));
                    break;
                }
                ay += ty;
                m++;
                ax += tx;
            }
            *(u8 *)(s + 0x72) = *(u8 *)(o + 0x24) + tx * m;
            *(u8 *)(s + 0x73) = *(u8 *)(o + 0x25) + ty * m;
        }
        else
        {
            n = (UnkNode *)(*(u8 **)(s + 0x60) - 0x20);
            q = (u8 *)n->unk_0C;
            if ((*(u16 *)(q + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                func_8009CE1C(*(u8 **)(s + 0x60), 8, *(u8 *)(p + 0x9), 2, *(s16 *)(s + 0x2A),
                              (u32)s, 2);
                *(s16 *)(p + 0xA) = 4;
                break;
            }
            *(u8 *)(s + 0x72) = *(u8 *)(q + 0x24);
            *(u8 *)(s + 0x73) = *(u8 *)(q + 0x25);
        }
        *(s16 *)((u8 *)&v + 0x2) = *(s8 *)(s + 0x72) * 0x40 + 0x20;
        *(s16 *)((u8 *)&v + 0x6) = *(s8 *)(s + 0x73) * 0x40 + 0x20;
        if (*(s32 *)(s + 0x60) == 0)
        {
            *(s16 *)((u8 *)&v + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)&v + 0x2), *(u16 *)((u8 *)&v + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)&v + 0xA) >= 0x200)
            {
                *(s16 *)((u8 *)&v + 0xA) = *(u16 *)(*(u8 **)(w + 0x8) + 0xA);
            }
            *(s16 *)((u8 *)&v + 0xA) = *(u16 *)((u8 *)&v + 0xA) - 0x30;
        }
        else
        {
            *(s16 *)((u8 *)&v + 0xA) = *(u16 *)((u8 *)n->unk_08 + 0xA) - 0x28;
        }
        x = *(s16 *)((u8 *)&v + 0x2) - *(s16 *)((u8 *)b + 0x2);
        k = *(s16 *)((u8 *)&v + 0x6) - *(s16 *)((u8 *)b + 0x6);
        m = __builtin_abs(x);
        r = __builtin_abs(k);
        if (m < r)
        {
            m = r;
        }
        *(s16 *)(p + 0x50) = 0;
        for (r = 0; r < (m << 16); r += 0xD6666)
        {
            *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) + 1;
        }
        m = 0;
        for (i = 1; i <= *(s16 *)(p + 0x50); i++)
        {
            m += i;
        }
        *(s32 *)(p + 0x44) = ((x << 16) - tx * 0x66666 * *(s16 *)(p + 0x50)) / m;
        *(s32 *)(p + 0x48) = ((k << 16) - ty * 0x66666 * *(s16 *)(p + 0x50)) / m;
        *(s32 *)(p + 0x4C) = (v.unk_08 - b->unk_08) / m;
        b->unk_0C = tx * 0x66666 + *(s16 *)(p + 0x50) * *(s32 *)(p + 0x44);
        b->unk_10 = ty * 0x66666 + *(s16 *)(p + 0x50) * *(s32 *)(p + 0x48);
        b->unk_14 = *(s16 *)(p + 0x50) * *(s32 *)(p + 0x4C);
        *(s16 *)(p + 0x52) = *(u16 *)(p + 0x50);
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
        for (x = 0x14; x >= 0; x--)
        {
            n = func_8003FD64(0x312, D_80083498);
            if (n != NULL)
            {
                q = (u8 *)n->unk_0C;
                n->unk_10 = (u32)func_s05_80024D44;
                vec.vx = -(rand() & 0x1FF);
                vec.vy = vec.vz = 0;
                *(u8 **)(rec + 0x0) = (u8 *)&vec;
                *(u8 **)(rec + 0x4) = (u8 *)&vec;
                j = *(s16 *)(p + 0x52) - *(s16 *)(p + 0x50);
                k = 0x300 - j * 32 - j * 8;
                e = (u8 *)n + 0x20;
                do
                {
                    do
                    {
                        if (k < 0x40)
                        {
                            k = 0x40;
                        }
                    } while (0);
                } while (0);
                *(s16 *)(rec + 0x8) = (rand() & 0xFF) - 0x80;
                *(s16 *)(rec + 0xC) = (rand() & 0xFF) - 0x80;
                r = *(s16 *)(rec + 0x8);
                if (r <= 0)
                {
                    *(s16 *)(rec + 0x8) = r - k;
                }
                else
                {
                    *(s16 *)(rec + 0x8) = r + k;
                }
                r = *(s16 *)(rec + 0xC);
                u = *(s16 *)(s + 0x2A);
                if (r <= 0)
                {
                    *(s16 *)(rec + 0xC) = r + (u - k);
                }
                else
                {
                    *(s16 *)(rec + 0xC) = r + (k + u);
                }
                *(s16 *)(rec + 0x10) = 0;
                *(s16 *)(rec + 0x12) = 0;
                *(s16 *)(rec + 0x14) = 0;
                *(s16 *)(rec + 0x18) = 1;
                *(s16 *)(rec + 0x1A) = 0;
                func_800DBA90(rec);
                *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08 + (((rand() & 0x1FF) - 0xFF) << 9);
                *(s32 *)((u8 *)n->unk_08 + 0x0) += (vec.vx << 12) + (tx << 21);
                *(s32 *)((u8 *)n->unk_08 + 0x4) += (vec.vy << 12) + (ty << 21);
                *(s32 *)((u8 *)n->unk_08 + 0x8) += vec.vz << 12;
                *(s32 *)((u8 *)n->unk_08 + 0xC) = b->unk_0C >> 3;
                *(s32 *)((u8 *)n->unk_08 + 0x10) = b->unk_10 >> 3;
                *(s32 *)((u8 *)n->unk_08 + 0x14) = b->unk_14 >> 3;
                *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x800;
                *(s16 *)(q + 0x10) = 0x60;
                *(u8 **)(q + 0x0) = D_800DEC28;
                *(u16 *)(q + 0x14) |= 0xC;
                *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                *(u8 *)(q + 0x4) = 0;
                *(u8 *)(q + 0x5) = 0;
                *(s32 *)(q + 0xC) = 0x808080;
                *(u8 **)(e + 0x0) = p;
                *(s16 *)(e + 0x48) = rand() & 3;
                *(s16 *)(e + 0x4C) = 0;
            }
        }
        b->unk_0C -= *(s32 *)(p + 0x44);
        b->unk_10 -= *(s32 *)(p + 0x48);
        b->unk_14 -= *(s32 *)(p + 0x4C);
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        b->unk_08 += b->unk_14;
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
        {
            *(u16 *)(c + 0x14) &= 0x9FFF;
            *(u8 **)(c + 0x0) = D_800DEC00;
            *(s32 *)(c + 0x8) = *(s32 *)(D_800DEC00 + 0x4);
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
        }
        *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 1;
        if ((*(s16 *)((u8 *)b + 0x2) / 0x40 == *(s8 *)(s + 0x72) &&
             *(s16 *)((u8 *)b + 0x6) / 0x40 == *(s8 *)(s + 0x73) && *(s16 *)(p + 0x50) < 0) ||
            *(s16 *)(p + 0x50) < -0x20)
        {
            if (*(s32 *)(s + 0x60) == 0)
            {
                *(s16 *)(p + 0xA) = 3;
                break;
            }
            *(u8 **)(c + 0x0) = D_800DEB70;
            *(s32 *)(c + 0x8) = *(s32 *)(D_800DEB70 + 0x4);
            *(u8 *)(c + 0x4) = 0;
            *(u8 *)(c + 0x5) = 0;
            *(s32 *)(c + 0xC) = 0xC0C0C0;
            *(s16 *)(c + 0x10) = 0x20;
            *(s16 *)((u8 *)b + 0x2) = *(s8 *)(s + 0x72) * 0x40 + 0x20;
            *(s16 *)((u8 *)b + 0x6) = *(s8 *)(s + 0x73) * 0x40 + 0x20;
            b->unk_0C = b->unk_10 = b->unk_14 = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 2:
        func_800478B8(c);
        if ((*(u16 *)(c + 0x14) & 0x6000) == 0)
        {
            break;
        }
        if (*(s32 *)(s + 0x60) != 0)
        {
            func_8009CE1C(*(u8 **)(s + 0x60), 0xA, *(u8 *)(p + 0x9), 2, *(s16 *)(s + 0x2A), (u32)s,
                          2);
            for (x = 0x50; x >= 0; x--)
            {
                n = func_8003FD64(0x312, D_80083498);
                if (n != NULL)
                {
                    q = (u8 *)n->unk_0C;
                    n->unk_10 = (u32)func_s05_80024E98;
                    *(s32 *)((u8 *)n->unk_08 + 0x0) = b->unk_00 + (((rand() & 0x3FF) - 0x1FF) << 13);
                    *(s32 *)((u8 *)n->unk_08 + 0x4) = b->unk_04 + (((rand() & 0x3FF) - 0x1FF) << 13);
                    *(s32 *)((u8 *)n->unk_08 + 0x8) = b->unk_08 + (((rand() & 0x3FF) - 0x1FF) << 12);
                    *(s32 *)((u8 *)n->unk_08 + 0xC) =
                        (b->unk_00 - *(s32 *)((u8 *)n->unk_08 + 0x0)) >> 3;
                    *(s32 *)((u8 *)n->unk_08 + 0x10) =
                        (b->unk_04 - *(s32 *)((u8 *)n->unk_08 + 0x4)) >> 3;
                    *(s32 *)((u8 *)n->unk_08 + 0x14) = -((rand() & 0x3FF) << 9);
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x800;
                    *(s16 *)(q + 0x10) = 0x20;
                    *(u8 **)(q + 0x0) = D_800DEC28;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DEC28 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(s32 *)(q + 0xC) = 0x808080;
                    e = (u8 *)n + 0x20;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = rand() & 3;
                }
            }
        }
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 3:
        *(s32 *)(c + 0xC) += 0xFFEFEFF0;
        if (*(u8 *)(c + 0xC) == 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 4:
        if ((*(s32 *)(p + 0xC) & 0x8000) != 0)
        {
            *(s32 *)(p + 0xC) &= 0xFFFF7FFF;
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
