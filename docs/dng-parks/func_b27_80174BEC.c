/* func_b27_80174BEC -- PARK.  484/484 words, WORD-EXACT, 12 ALIGNED
   DIFFERENCES (2026-12-01 second visit; 484/20 at the start of it, 484/30
   before that, 479/484 and 105 rows two visits ago).

   **RESIDUE B IS CLOSED.  20 -> 12.**  The eight scheduling rows fell to one
   device: the `-0x14' statement's `rand() & 0x1F' goes into a PER-LOOP local
   (`tr' / `tr2') carrying an INSTRUCTION-FREE register tie,
   `__asm__("" : "=r"(tr) : "0"(tr));'.  That gives the `andi's destination a
   SECOND SET that survives to sched1, `birthing_insn_p' stops firing, the
   LAUNCH_PRIORITY inheritance stops, and sched1 emits the whole group in the
   target's exact order.  The dump line that proves it, and the four
   conditions the device has to satisfy at once, are in the section
   "RESIDUE B: HOW IT CLOSED" below.  Everything that remains is RESIDUE A's
   12 rows -- the sum wants $v1 and a reg-reg copy of `ax' in the load-delay
   slot -- and those are now the whole park.

   WHAT IT IS.  The spawner for the two mover steps landed in the same unit.
   A four-state machine on p[0x9B] (a balanced compare tree over {0,1,2,3};
   the unit owns no jump table and jtcheck agrees).  State 0 zeroes the UnkVec
   deltas, clears c + 0x14 0x6000 and FALLS THROUGH into state 1.  State 1,
   gated on p + 0x96 being 0 or 7, runs two spawn loops: five 0x112 nodes
   whose step is func_b27_80171040 and four 0x212 nodes whose step is
   func_b27_8017142C, each node getting a two-axis rand jitter, a table term
   out of a 0x20-byte stack copy of this unit's const D_b27_80170854, and a
   negative rand spin.  State 2 re-dresses off D_b27_801753BC.  State 3 is the
   post-decrement countdown that installs func_b27_80171E20 at p + 0x8C.

   THE STRUCTURE IS SETTLED AND IS NOT WHERE THE RESIDUE IS.  All four states,
   both loops, every call, every constant and both struct copies are read off
   the listing and agree; `relcand' is ok on the candidate (data symbols and
   call targets both audited).

   DONOR.  The in-unit landed func_b27_801737C8 (426 words, same file) is the
   idiom donor -- its `(rand() & 0x3F) - 0x20' pair, its
   `*(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;' read-modify-write
   spelling, its `UnkDngB27Name12' struct-copy idiom and its `>> 7 & 0x1C'
   table index all carried verbatim and none of them is in the residue.  NOTE
   the donor declares `jx'/`jy' `s32'; HERE THEY MUST BE `s16' -- the target's
   `sll $s1,16 / sra $s1,4' at listing lines 200-201 is that narrowing.

   ===================================================================
   THE LADDER.  Every number is ALIGNED ROWS AT 484/484 WORDS, measured alone
   from the body named, with aligndiff on an onefunc standalone that
   reproduces the real unit's figure exactly (both read 484/20 for the body
   below; ovlverify's positional count on the spliced unit is 22).
   ===================================================================

   LANDED ON EARLIER VISITS (105 -> 30).  Do not disturb any of these.
     1. the table row read as a 2-field struct (UnkDngB27Pair4), not `+ 0x2'
     2. three cancelled pairs in the FIRST loop, for `insn_count' >= 146
     3. `ax'/`ay' locals with two sets each for the two fixed-point terms
     4. `w2'/`r2' for the second loop
     5. func_800C857C's SECOND argument

   LANDED THIS VISIT, 30 -> 20.  BOTH ARE STORE / SUBEXPRESSION ORDER, AN AXIS
   NO SWEEP IN THIS PROJECT VARIES: stmtsweep moves only `name = <expr>;' with
   no call, no deref, no `[' and no `->', so it never moves a STORE and never
   hoists a subexpression out of a CALL ARGUMENT.  Both faults had a stated
   mechanism in this park's previous header and BOTH STATED MECHANISMS WERE
   WRONG.

   6. THE 0x96 HALFWORD STORE GOES BEFORE THE 0x9B BYTE STORE.  30 -> 28.
      The target emits `lhu $v0,0x96($s5)' / `addiu $v1,$zero,0x28' BEFORE
      `sb $zero,0x9B($s4)' (listing lines 116-118); the candidate emitted the
      `sb' two words early.  TWO STORES OFF THE SAME BASE AT DIFFERENT
      CONSTANT OFFSETS ARE DISAMBIGUATED BY `memrefs_conflict_p', so their
      source order is FREE and is therefore a lever -- the brief's "the
      target's store order is the source order" holds only for stores sched
      CANNOT disambiguate, and this park had read these two as fixed.
          *(s16 *)(w + 0x96) = 0x28 - *(u16 *)(p + 0x96);  w[0x9B] = 0;
                                                            28   <- KEPT
          w[0x9B] = 0;  then the 0x96 store (the old park)   30
          the `sb' moved further down, below `r = n->unk_0C' 33
   7. `D_8017541C[0]' IS READ INTO A LOCAL **BEFORE** THE `r + 0x2C' STORE.
      28 -> 20; the same change alone from the 30-row body is 22.
      Both the store and the call's second argument use `%hi(D_8017541C)'.
      The target reuses ONE register for the `lui' and for the `addiu %lo'
      (`lui $v0' / `lbu $a1,%lo($v0)' / `addiu $v0,$v0,%lo', lines 147-149),
      which requires the `lbu' -- the `high' pseudo's LAST use -- to come
      BEFORE the `addiu', so the `high' DIES there and local-alloc ties the
      two quantities.  With the array read left inside the call the `high'
      outlives the `addiu' and the candidate got `lui $v1' /
      `addiu $v0,$v1,%lo' / `lbu $a1,%lo($v1)' AND the wrong delay slot
      (`move $a2,$zero' where the target has `sw $v0,0x2C($s3)') AND the
      `addu $a2,$zero,$zero' in the wrong place.  All six rows (132-137) fall
      to the one hoist.
          k = D_8017541C[0];  store;  func_80047784(.., k, 0)   20  <- KEPT
            (the same change alone, from the 30-row body)       22
          store;  k = D_8017541C[0];  call                      28
            -- the POSITION is the whole value; the local alone is worth 0
          `k = *D_8017541C;' instead of `D_8017541C[0]'         20  (tie)
          `s32 k' instead of `u8 k'                             20  (tie;
            `u8' kept: D_8017541C is `u8 []' and the insn is `lbu')
          `sy = D_8017541C; k = sy[0]; store sy;'               20  (tie)
          `k' declared last in the block instead of before `jx' 20  (tie)
          the old park (read inline in the call)                28
      THE PARK'S PREVIOUS DIAGNOSIS WAS WRONG: it said "both statements are
      already in the target's order" and priced only moving the CALL (485
      words / 33 rows).  The lever was never the statement order -- it was
      hoisting the SUBEXPRESSION out of the call argument.

   ===================================================================
   THE REMAINING 20 ROWS
   ===================================================================

   RESIDUE A -- 12 ROWS.  Rows 203/205/206 and 215/217/219, and the same four
   in the second loop.  The target emits `addu $v1,$s1,$zero' in the
   `lh'/`lhu' load-delay slot and then `addu $v1,$v1,$v0'; the candidate adds
   in place and the slot takes a `nop', so THE WORD COUNT IS EQUAL and the
   target simply has ONE MORE REAL INSN -- a reg-reg copy of `ax' -- per axis
   per loop.

   THE THREE PASSES INVOLVED ARE NOW ALL IDENTIFIED AND THE GATE IS cse, NOT
   combine.

   (a) THE PREFERENCE QUESTION THE PARK LEFT OPEN IS ANSWERED: the call is
       `expand_preferences' (global.c).  For any `single_set' insn whose dest
       is an allocno, every register carrying a `REG_DEAD' note on that insn
       that is ALSO an allocno and does NOT conflict with the dest has its
       `hard_reg_preferences' AND `hard_reg_full_preferences' merged with the
       dest's, SYMMETRICALLY.  The merge is NOT conditioned on the insn being
       a copy -- the copy test (`XEXP (link, 0) == SET_SRC (set)') only adds
       `hard_reg_copy_preferences'.  So `bx = ax + term' inherits ax's $s1
       preference exactly as `bx = ax; bx += term' does, which is what the
       previous visit measured and could not explain.
   (b) THE REGISTER IS ACTUALLY DECIDED ONE PASS EARLIER, by local-alloc's
       `combine_regs': the sum ties to whichever OPERAND QUANTITY DIES AT THE
       ADD and is a local-alloc candidate.  That is measurable and it moves:
           sum tied to `ax'                -> $s1  (`addu $s1,$s1,$v0')
           sum tied to the table term      -> $v0  (`addu $v0,$s1,$v0')
           neither (both operands kept live by a zero-insn `asm' reference)
                                           -> still $v0 or back to $s1
       NOTHING REACHED $v1.  $v1 is what an UNTIED fresh quantity gets, $v0
       being held by the term, and the target needs an untied sum AND a
       surviving copy of `ax' at the same time.
   (c) WHY NO COPY SURVIVES.  `can_combine_p' (combine.c) refuses to combine
       ACROSS A CALL unconditionally for a non-constant source
       (`INSN_CUID (insn) < last_call_cuid'), so a `rand()' between the copy
       and the add IS a combine barrier -- AND IT CHANGES NOTHING, because
       **cse eats the copy first**: `make_regs_eqv' (cse.c) only keeps the
       copy's dest as the class's canonical register when its live range
       leaves the cse block, and here it does not, so cse rewrites the add's
       operand back to `ax' and the copy dies.  Measured proof: hoisting
       `ax = jx << 12; bx = ax;' above the `-0x14' statement so the `rand()'
       call sits between the copy and the add measures 484/74 -- BYTE-FOR-BYTE
       IDENTICAL to hoisting `ax' alone with no copy at all (484/74).  The
       combine barrier is real and irrelevant.

   THIRTY-FOUR SPELLINGS MEASURED FOR RESIDUE A ACROSS THE TWO VISITS, EVERY
   ONE 484 WORDS, AND SIX OF THEM COMPILE TO A STREAM BYTE-IDENTICAL TO THE
   PARK'S OWN (md5 of the .s with the `.file' line stripped) -- which is the
   real result: cse normalises every copy spelling before the allocator sees
   it.  Scores are on the body current when measured (30 before item 6/7, 20
   after); the shape never changes.
       BYTE-IDENTICAL stream to the park's:
         `bx = ax;' `*w = bx;' `bx += t;'      (store through the copy)   30
         both copies hoisted above both plain stores                      30
         `bx = ax;' `cx = bx + t;'  (two one-set pseudos)                 30
         `u32' sums                                                       30
         `bx'/`by' copies with the plain stores kept                      30
         `ax++; ax--;' after each sum                                     30
           -- cancelled pairs do NOT extend a live range: combine folds the
              two addiu before local-alloc prices it
       A DIFFERENT stream, same rows, sum in $v0 instead of $s1:
         `tx = <table term>;' `*w = ax + tx;'       addu $v0,$s1,$v0      30
         `bx = <table term> + ax;' (operands swapped) addu $v0,$v0,$s1    30
         one shared term local `t' for both axes    addu $v0,$s1,$v0      30
         ditto with the sum in a shared local       addu $v0,$s1,$v0      30
         ditto, operands swapped                    addu $v0,$v0,$s1      30
         separate `tx'/`ty', operands swapped       addu $v0,$v0,$s1      30
         `t = term; ax += t;' (keeps ax's two sets) addu $s1,$s1,$v0      30
       shared sum local `bx' used for BOTH axes     addu $s1,$s0,$v0      30
       ENTRY-BLOCK DEAD SET (make_regs_eqv's first disjunct -- the one route
       that should make cse keep the copy).  All FREE (still 484 words, so the
       dead set is deleted) and all INERT:
         `bx = 0; by = 0;' at function entry + `bx = ax; cx = bx + t;'     20
         ditto + `bx = ax; bx += t;'                                       20
         ditto with the entry set on the SUM pseudos instead               20
         ditto on all four pseudos                                         20
         control, same body with no entry set                              20
       ZERO-INSTRUCTION `asm' DEVICES (instruction-free, so landable under
       the brief's policy -- none of them pays):
         `__asm__("" : "=r"(bx) : "0"(ax));' + `cx = bx + t;'              20
           -- the matching constraint TELLS the allocator to tie bx to ax,
              which is the opposite of what is needed; the copy becomes a
              no-op move and is deleted
         ditto + `bx += t;'                                                20
         ditto + the sum written straight into the store                    20
         ditto with both ties hoisted above both plain stores               20
         one shared tie pseudo + shared sum                                 22
         `__asm__("" ::"r"(ax));' after the sum (keeps ax live, so neither
           expand_preferences nor combine_regs can use it)                  20
           -- this DOES untie the x sum from `ax', and it lands in $v0
         ditto after the store / both at the end of the block           20 / 20
         `bx = ax; bx += t;' + the asm reference                            20
         term hoisted + asm references on BOTH operands                     22
         term hoisted + asm reference on the term only                      22
         register tie + asm reference on ax (emits real copies but reload
           adds words)                                      486 words / 33
         ditto with the term hoisted too                     488 words / 33
         `__asm__("")' barrier between copy and add, plain and `__volatile__'
           (previous visit)                                                 30
       CALL-BARRIER HOISTS (see (c)):
         `ax = jx << 12; bx = ax;' above the `-0x14' statement              74
         `ax = jx << 12;' alone above it, no copy                           74
         both axes with their copies above it              495 words / 190

   RE-MEASURED ON THE 12-ROW BODY (2026-12-01, second visit).  The brief's
   stale-rejected-list rule says a spelling measured against an older body has
   not been measured against yours, and the device above MOVED the allocation
   in this very block (the $v0/$v1 assignment and the whole emitted order of
   the group changed).  So the six cheapest residue-A entries were re-spliced
   on the 12-row body.  **ALL SIX ARE STILL INERT -- 484 words / 12 rows, every
   one**, which is the opposite of what happened on func_b31f_801730AC and is
   worth recording as such:
       term hoisted into `tx'/`ty', sum into the store        12
       `bx = <term> + ax;' (operands swapped)                 12
       `tx = <term>; ax += tx;' (ax keeps its two sets)       12
       park's spelling + `__asm__("" ::"r"(ax));' after it    12
       `bx = ax; cx = bx + tx;' (two one-set pseudos)         12
       one shared term local `tx' for both axes               12

   AND A NEW PASS-LEVEL FACT: **THE COPY CAN BE MADE TO SURVIVE.**  This is
   the first body on which it has.  Two instruction-free devices are needed
   TOGETHER -- an opaque second SET on the copy's dest to stop combine folding
   `bx = ax; bx += t;' into one `addu', and a keep-alive reference on `ax' to
   stop local-alloc's `combine_regs' tying `bx' to `ax' and turning the copy
   into a no-op move:

       bx = ax;
       __asm__("" : "=r"(bx) : "0"(bx));      -- combine barrier
       __asm__("" ::"r"(ax));                 -- stops the combine_regs tie
       bx += <term>;
       *(s32 *)(w + 0xA4) = bx;

   measures **488 words / 25 rows**, and the stream now CONTAINS the copy:
   `move a0,s1' and `move v1,s0', i.e. `addu $a0,$s1,$zero' -- four of them,
   one per axis per loop, which is exactly the four words it is long.  EITHER
   DEVICE ALONE IS INERT: the tie alone is 484/12 (`addu s1,s1,v0', local-alloc
   ties `bx' to `ax' and the no-op move is deleted) and the keep-alive alone is
   484/12 (`addu v0,s1,v0', combine folded the copy away).  That is the
   brief's "changes that only pay together" shape.
   WHAT IS LEFT IS PURELY THE COPY'S SCHEDULED POSITION.  The target puts it
   in the term load's delay slot (word 203, where the 12-row body has a `nop',
   which is why the word count is equal); the device body floats it to word
   189, ABOVE the `-0x14' statement's `lhu', and leaves the `nop' standing --
   hence +1 word per site.  Naming the term and loading it BEFORE the copy
   does not move it (`tx = <term>; bx = ax; tie; keep; bx += tx;' is the same
   488/25, with the copy still at 189), and nor does putting the copy after
   the term with the keep-alive dropped (484/12).  **So the next visit's
   residue-A question is a scheduling one and not an allocation one: how to
   make sched2 place an existing, independent reg-reg copy into the load's
   delay slot instead of hoisting it to the top of the block.**  That is a
   different question from the thirty-four spellings above, all of which were
   about whether the copy exists at all.

   ===================================================================
   RESIDUE B: HOW IT CLOSED (2026-12-01, second visit).  20 -> 12.
   ===================================================================

   THE DEVICE, verbatim, in BOTH loops (the second loop's local is `tr2'):

       tr = rand() & 0x1F;
       __asm__("" : "=r"(tr) : "0"(tr));
       *(s16 *)((u8 *)mv + 0xA) = (s16)(*(u16 *)((u8 *)mv + 0xA) - 0x14) + tr;

   plus `s32 tr; s32 tr2;' declared between `s16 i;' and `u16 out[3];'.  The
   asm contains NO INSTRUCTION and emits nothing (484 words unchanged), so it
   lands under the brief's asm policy.

   THE CHECK, from `sched.py --insn --sched1', and it is the thing to read
   FIRST on any re-spelling.  The park body's own line was

       ;; ready list at T-38: 347 (2) 340 (2) 307 (7f000001) 310 (7f000001),
                                                      now 310 307 347 340

   with insn 310 = `(set (reg:SI 168) (and:SI (reg:SI 2 v0) (const_int 31)))'.
   On the device body the same group reads

       ;; ready list at T-38: 348 (2) 341 (2) 306 (2) 311 (7f000001),
                                                      now 311 348 341 306
       ;; ready list at T-44: 306 (2), now 306
       ;; ready list at T-45: 304 (2), now 304

   with insn 304 = the `andi' (dest `reg/v:SI 97' = `tr') and insn 306 = the
   asm's second SET of reg 97.  **NEITHER EVER PRINTS 7f000001.**  sched runs
   backward, so being picked at T-45 means being emitted FIRST; the emitted
   group becomes 301 304 [asm] 339 341 346 309 348 311 317 318, i.e. rand,
   andi, sll, sra, sll, lhu, sra, addiu, addu, sh -- the target's order
   exactly.  The dispatcher's reading of the axis was RIGHT: the `andi' had to
   STOP being boosted, not be pushed harder.

   FOUR CONDITIONS AT ONCE, AND EACH ONE WAS MEASURED SEPARATELY.  This is
   why nine other spellings of "give it a second set" all FAILED:

   (1) `reg_n_sets != 1' AT SCHED1, i.e. AFTER combine.  `reg_n_sets' is
       flow's (flow.c:2102/2120/2378/2781) and flow runs at toplev.c:3463,
       BEFORE combine at :3488 and sched1 at :3548 -- but **combine
       DECREMENTS it when it deletes a set (combine.c:2368, :2391)**.  So
       `tr = rand(); tr &= 0x1F;' -- two real sets at flow time, visible as
       insns 303/305 in the `.flow' dump -- is NOT ENOUGH: combine folds the
       copy into the `andi' and puts `reg_n_sets' back to 1.  Measured 484/20,
       the park's own shape, with 305 still printing (7f000001).
   (2) The second set must survive CSE2 as well, which runs at :3375 ahead of
       flow.  Every self-folding plain-C device is gone by then: `tr &= 0x1F;',
       `tr &= 0x3F;', `tr = tr & 0x1F;', `tr |= 0;', `tr ^= 0;', `tr += 0;'
       after the assignment ALL measure 484/20, i.e. all inert.
   (3) `reg_n_deaths == 1', because local-alloc.c:469-473 only hands a pseudo
       to LOCAL alloc when `reg_basic_block >= 0 && reg_n_deaths == 1'.  Two
       sets with two REAL uses in the block (`tr' reused for the `0x7FFF'
       spin, or for `jx's `andi') gives deaths 2, the pseudo goes to
       GLOBAL alloc, and global alloc runs AFTER local -- by which time the
       `-0x14' chain already holds $v0 and `tr' CONFLICTS with hard reg 2
       (`;; 97 conflicts: ... 2 16 17 29' in the `.greg' dump).  The order
       comes out right and the registers come out SWAPPED, five rows a loop:
       `andi v1,v0,0x1f / lhu v0 / addiu v0 / addu v0,v0,v1 / sh v0' against
       the target's `andi $v0 / lhu $v1 / addiu $v1 / addu $v1,$v1,$v0 /
       sh $v1'.  The asm tie READS `tr', so it is a set with no death.
   (4) ONE BLOCK, so a SEPARATE LOCAL PER LOOP.  A single shared `tr' assigned
       in both spawn loops is referenced in two blocks, which makes it global
       (flow.c:2561) and loses condition (3) the same way -- 484/22 with the
       order right and the registers swapped.

   THE SPELLING TABLE FOR THE CLOSURE.  All 484 words unless stated; rows are
   aligndiff on the onefunc standalone, which reproduces the real unit's
   figure exactly (both read 484/12 for the body below), with the 20-row park
   body interleaved as a canary between every batch and reading 20 every time.
       per-loop `tr'/`tr2' + asm tie + second addend        12  <- KEPT
       ditto with `tr' as the FIRST addend                  16
       ditto with `s16 tr'                                  16
       ditto + one `__asm__("" ::"r"(tr));' free use        36
       ditto + two / four such free uses                 36 / 36
       the free use WITHOUT the tie (one set again)         44
       ONE SHARED `tr' + asm tie (global, registers swap)   22
       --- the nine failed "second set" spellings ---
       one shared `tr', plain `tr = rand() & 0x1F;'         22  (global)
       ditto with `tr' first                                22
       ditto `s16 tr'                                       24
       ditto + `tr++; tr--;' after (or before)         22 / 22
       ditto + `tr = 0;' at function entry                  22
       per-loop `tr'/`tr2', single set                      20  (= the park;
         naming per loop is NEUTRAL, the second set is the whole lever)
       per-loop + dead `tr = 0;' immediately before         20  (set deleted
         before flow -- a dead set buys NO `reg_n_sets', confirming the
         brief's "do not assume a dead second set is free" from the other end)
       per-loop + `tr = rand(); tr &= 0x1F;' (rmw)          20  (combine)
       per-loop + `tr = rand(); tr = tr & 0x1F;'            20  (combine)
       per-loop, `tr' reused for `jx's `andi' (2 deaths)     26
       ditto for `jx' AND `jy' (3 sets, 3 deaths)           30
       per-loop, `tr' reused for the `0x7FFF' spin           27  (2 deaths;
         order RIGHT, registers swapped -- this is the (3) witness)
       `u32 tr'                                      486 words / 31

   WHAT THE PARK USED TO SAY ABOUT THESE 8 ROWS (kept, because the trace is
   still the right trace): Rows 184/188/189 and 317/321/322.  Target order is
   `andi $v0,$v0,0x1F' (line 199, immediately after the `rand()' delay slot),
   then `sll $s1' / `sra $s1' / `sll $s0', then `lhu $v1,0xA($s2)'
   INTERLEAVED, then `sra $s0'; the candidate emits all four shift insns,
   then the `lhu', then the `andi'.

   THE TRACE IS READ, AND THE DECISION POINT IS NAMED IN BOTH SCHEDULERS.
   `sched.py --insn' identifies the group: insn 301 is the `rand()' call, 305
   the `lhu $v1,0xA($s2)', 310 the `andi', 307 the `addiu -0x14', 316 the
   `addu', 318 the `sh', and 338/340/345/347 the four shift insns.
       sched1 emits  301 338 340 345 305 347 307 310 316 318
       sched2 emits  301 338 340 345 347 305 310 307 316 318
       the TARGET is 301 310 338 340 345 305 347 307 316 318
   -- i.e. the target is sched1's own order with the `andi' moved from eighth
   to first, and sched2 makes it worse rather than better.  At sched2 the
   decision is
       ;; ready list at T-43: 310 (2) 347 (2) 340 (2), now 310 347 340
   with NO `greater potential hazard' line, so `rank_for_schedule' itself put
   310 first; all six of 305/310/338/340/345/347 print `priority = 2' in BOTH
   dumps, so this is a tie inside one priority group and the key that decides
   it is the third one, `INSN_LUID' (higher first: the comparator is
   `INSN_LUID (*y) - INSN_LUID (*x)', and sched runs BACKWARD, so the higher
   LUID is placed at the SMALLER T and therefore emitted LATER).  LUID is
   positional in the stream sched2 is HANDED, i.e. SCHED1'S OUTPUT -- which is
   why source statement order cannot reach it directly.
   CAVEAT FOR THE NEXT AGENT, UNRESOLVED: in the sched1 trace the ready-list
   parenthetical for 307/310/338/345 prints `7f000001' while the per-insn
   `priority =' lines say 2 and 3.  sched.c prints `INSN_PRIORITY' there in
   hex, so the two printouts disagree and I did not settle which one
   `rank_for_schedule' saw.  Settle that before theorising further about
   sched1's choice at its T-38, where the ready list was
   `347 (2) 340 (2) 307 (7f000001) 310 (7f000001)' and 310 won.
   Measured from the 20-row body:
       the park's spelling (narrowed load first)                   20 <- KEPT
       `(rand() & 0x1F) + (s16)(load - 0x14)'  (operands swapped)  24
       `tr = rand() & 0x1F;' as its own statement, `s32 tr'        22
       ditto with `tr' as the first addend                         22
       ditto with `s16 tr'                                         24
       `tr = rand() & 0x1F;' hoisted up next to `jy = ...'         64
       `(s16)(rand() & 0x1F)' on the second addend                 20  (tie)
       the load split into `tm = *(u16 *)(mv + 0xA);' first   495 words / 121
       the narrowed value split into `tn = (s16)(load - 0x14);'
                                                              495 words / 180
   and from the previous visit's 30-row body: the rand hoisted into a local
   inside the same statement 32, with `tr' two statements earlier 71, the
   whole statement moved before `jx =' 478 words/251 rows, before `jy ='
   478/251, before the mv+0x2 store 64, before the mv+0x6 store 66, before
   `ay =' 94.
   AND THE `-0x14' STATEMENT IS LOAD-BEARING FOR THE WORD COUNT, not just for
   these 8 rows: every spelling that splits its load or its narrowing out, and
   three of the five orderings that move the `ax'/`ay' computations above it,
   flip the loop-invariant choice back and LOSE ELEVEN WORDS (495/198,
   495/200, 495/121, 495/180; `ax' alone above it is 484/74).

   ===================================================================
   RULED OUT THIS VISIT, WITH THE MEASUREMENT
   ===================================================================

   MEM_IN_STRUCT_P IS NOT THE LEVER FOR EITHER STORE-ORDER ROW.  Giving the
   0x9B store and the `r + 0x2C' store COMPONENT_REF form through invented
   structs (`{u8 pad[0x96]; s16 unk_96; u8 pad[3]; u8 unk_9B; ...}' and
   `{u8 pad[0x2C]; u8 *unk_2C;}') produces a BYTE-IDENTICAL .s -- separately
   and together.  The lever index's "a global's load floats over a
   struct-typed field store, and not over a cast one" does not apply: these
   two orderings are not alias decisions, and item 6 got the rows from the
   SOURCE ORDER instead.

   THE POSITION OF THE NON-SWEEPABLE STATEMENTS (those stmtsweep skips because
   they carry a `->' or a deref) IS ALSO EXHAUSTED, and three of them are
   WORD-load-bearing:
       swap `r = (UnkSlot *)n->unk_0C;' with `n->unk_10 = ...'      20  (tie)
       `e = *(UnkSlot **)(p - 0x14);' above the three mv stores 480 words / 37
       ditto above `mv = n->unk_08;'                           480 words / 37
       ditto between the mv stores                             480 words / 37
       the three `mv + 0x2/0x6/0xA = b + ...' stores as A,6,2        44
       ditto as 2,A,6                                                32

   ALL FIVE SWEEPS ARE EMPTY ON THE 12-ROW BODY TOO (2026-12-01, second
   visit), re-run because the device moved the allocation.  Each printed
   `base 12 rows, 484/484 words' and each ran with its OWN `AZURE_SCRATCH',
   so none is contaminated:
       refsweep    19 names, 3186 insertion points -- "no cancelled pair helps"
       devsweep    122 statements, 19 names, 2440 candidates/round
                                            -- "no wrapper helps"
       stmtsweep   4 movable assignments    -- "no safe move helps"
       widthsweep                           -- "no width change helps"
       partsweep   enumerates the new `rand() & 0x1F' partition
                   (2 names ['tr','tr2'], 2 partitions) and KEEPS THE SPLIT,
                   which is the right answer -- merging them is the 484/22
                   global-alloc case of condition (4) above
                                            -- "no partition helps"
   That is TWENTY empty sweep runs on four bodies now.

   AND THE DEVICE'S OWN PLACEMENT IS A TIE EVERYWHERE IT CAN GO:
       `s32 tr; s32 tr2;' between `s16 i;' and `u16 out[3]'   12  <- KEPT
       declared FIRST in the block (above `UnkNode *n;')      12  (tie)
       declared above `s16 jx;'                               12  (tie)
       declared last, immediately above `tbl'                 12  (tie)
       the device in the FIRST loop only                      16
         -- so each loop's copy is worth exactly 4 rows and both are needed

   ALL FIVE SWEEPS WERE ALSO RUN ON THREE DIFFERENT BODIES EARLIER THIS DAY
   AND ALL FIFTEEN RUNS CAME BACK EMPTY, each printing the body's own base so
   none is contaminated:
       the 30-row park body       base 30 rows, 484/484 -- all five empty
       a 30-row body with a DIFFERENT instruction stream (the `bx = term + ax'
         spelling, to test the pairing rule)
                                  base 30 rows, 484/484 -- all five empty
       the 20-row body below      base 20 rows, 484/484 -- all five empty
   refsweep "no cancelled pair helps", stmtsweep "no safe move helps",
   devsweep "no wrapper helps" (118 statements, 17 names, 2124 candidates per
   round), widthsweep "no width change helps", partsweep "no partition helps"
   (it enumerates the r/r2 partition correctly and keeps the split).

   STILL TRUE FROM THE EARLIER VISITS, and not re-measured:
     * The -0x14 narrowing needs the NARROW cast, `(s16)(load - 0x14)'.  A
       cast round the subtraction alone (`(s32)(load - 0x14)') is 2 words
       long; see the five-spelling table below.
     * The 0x20-byte `D_b27_80170854' copy must be a BYTE-aligned struct
       (`UnkDngB27Name32 { u8 b[0x20]; }') for the `lwl'/`lwr' + `swl'/`swr'
       groups of 3, 3 and 2 words.
     * `tbl' MUST BE DECLARED LAST (out[3] at sp + 0x10, tbl at sp + 0x18);
       declaring it first was worth 32 rows.  `ax', `ay', `w2', `r2' and the
       new `k' all take registers and the frame is still -0x68.
     * `*(s16 *)((u8 *)n + 0x20) = 0;' rather than `*(s16 *)w = 0;', and the
       interposed `r->unk_10 = 0x60;' between the two `r->unk_14 |=' stores
       (without it gcc merges the two `|=' into one `ori').
     * The three cancelled pairs are a pure `insn_count' device for
       `loop.c:1730' (threshold 29; `insn_count' must exceed 145): 141
       combinations of 3 and 4 names over {n,r,e,mv,w,jx,jy,i} ALL measure 484
       words; `i' in the set is 107/112 rows and `w' with no `r' is 65.  Any 3
       of {n,r,e,mv,jx,jy} is the minimum; `n,e,mv' is what the body carries.
     * DO NOT ADOPT the devsweep `if (jx)' duplicated-arm find (60 -> 46 on an
       older body): `jx' is not assigned on the path that reaches
       `n = func_8003FD64(0x112, D_80083498);' on the first iteration of
       either loop, so both arms read an uninitialised local -- the UB class
       the batch brief describes.  Item 3 gets the same rows legally.

   THE -0x14 SPELLING TABLE, kept from the earlier visit (scores are that
   body's, 479 words):
       *(s16 *)(mv+0xA) = (s16)(*(u16 *)(mv+0xA) - 0x14) + (rand()&0x1F)
                                                 479 / 105   <- KEPT
       ... = *(s16 *)(mv+0xA) - 0x14 + (rand()&0x1F)         479 / 109
       ... = *(u16 *)(mv+0xA) + (rand()&0x1F) - 0x14         479 / 109
       ... = (s32)(*(u16 *)(mv+0xA) - 0x14) + (s32)(rand()&0x1F)
                                                 481 / 113
       ... = (*(u16 *)(mv+0xA) - 0x14) + (rand()&0x1F)       481 / 113
       ... = *(u16 *)(mv+0xA) - 0x14 + (rand()&0x1F)         481 / 113

   THE PERMUTER WAS RUN AND IT IS A NEGATIVE (2026-12-01, dispatcher).
   permimport scaffolded cleanly (the UnkDngB27Name12 typedef shape that used
   to break it is fixed); permrun reported IMPROVED base=1140 -> best=1120 in
   three minutes at 4 jobs, 8009 iterations, three candidates.  Screened all
   three with permcheck + aligndiff against the spliced unit copy (which
   reproduces this park's own figure, 484/20):
       output-1120-1   484 words / 22 rows
       output-1120-2   484 words / 22 rows
       output-1120-3   483 words / 22 rows
   TWO OF THE THREE ARE EQUAL LENGTH AND STILL WORSE THAN THE BASE.  That is
   a NEW failure mode for the screening protocol -- b05 and s65 were rejected
   on length alone, and an equal-length candidate is what the protocol says is
   worth a long run.  So a word-count screen is NECESSARY AND NOT SUFFICIENT;
   read aligndiff's ROW count too before committing the forty minutes.  A 1.8%
   score improvement on a body scoring 1140 is inside the noise the permuter
   makes by reprinting, which is also why only three candidates appeared in
   8009 iterations.  DO NOT RE-RUN IT LONGER on the strength of that line.

   ==== THE RESIDUE B CAVEAT IS SETTLED (2026-12-01, dispatcher), AND IT
   ==== INVERTS THIS PARK'S READING OF THE SCHED1 DECISION.

   Read out of sched.c in scratch/gcc-src/cdk-gcc-b18 -- no measurement
   needed, this is a source question:

   * BOTH PRINTOUTS ARE INSN_PRIORITY.  The ready-list parenthetical
     (sched.c:3817-3820) prints it with `%x'; the per-insn lines
     (sched.c:3746-3749) print the same field with `%4d'.  Neither is a
     different field, so there is no mis-reading to resolve -- they are the
     same field AT DIFFERENT TIMES.
   * THE PER-INSN DUMP IS STATIC.  It runs ONCE, after `SCHED_SORT' and
     IMMEDIATELY BEFORE `clock = 0' and the list-scheduling loop, so
     `priority = 2' is the value `priority()' computed and nothing has
     mutated it yet.  The ready-list line prints the LIVE value at each
     clock.
   * `0x7f000001' IS NOT A PRIORITY AT ALL.  It is `LAUNCH_PRIORITY',
     sched.c:189, verbatim.  Line 3998 assigns it to the insn CURRENTLY being
     scheduled for the duration of `schedule_insn' and then overwrites it with
     `DONE_PRIORITY' (-1) at line 4000, with the comment saying why: to give
     that insn "high enough priority that at least one (maybe more)
     reg-killing insns can be launched ahead of all others".
   * SO AN INSN SHOWING 7f000001 IN THE READY LIST INHERITED IT.  The route
     is `adjust_priority' (sched.c ~2555-2595) via `birthing_insn_p':
     `case 0: if (birthing_insn_p (PATTERN (prev))) { int max = max_priority;
     if (max > INSN_PRIORITY (prev)) INSN_PRIORITY (prev) = max; }', and
     `max_priority' (line 2621) is `MAX (INSN_PRIORITY (ready[0]),
     INSN_PRIORITY (insn))' -- `insn' being the one holding LAUNCH_PRIORITY.
     That is how TWO insns print 7f000001 in one ready list.
   * AND IT IS THE ONLY SCHED1 MUTATION THAT EVER FIRES.  The whole
     `adjust_priority' body is gated on `reload_completed == 0', so it is
     sched1-only -- which agrees with this park's sched2 dump showing plain
     `2's and with the s65 park's finding that `birthing_insn_p' returns 0
     outright once reload is done.  Inside it, the REG_DEAD switch carries
     gcc's own comment that it "has no effect, because REG_DEAD notes are
     removed before we ever get here", so `n_deaths' is always 0 and EVERY
     ready insn in sched1 reaches the birthing test.

   WHAT THAT MEANS FOR THE 8 ROWS.  **IT WAS NEVER A TIE, AND INSN_LUID NEVER
   ENTERED IT.**  At sched1's T-38 the ready list was `347 (2) 340 (2)
   307 (7f000001) 310 (7f000001)': 310 beat 347 and 340 on
   `rank_for_schedule's FIRST key (sched.c:2439,
   `INSN_PRIORITY (tmp) - INSN_PRIORITY (tmp2)'), by 0x7f000001 against 2.
   This park's conclusion that "the key that decides it is the third one,
   INSN_LUID ... which is why source statement order cannot reach it directly"
   is WRONG, and it is wrong in the direction that matters: the decision is on
   the FIRST key, and that key is reachable.

   AND THE SIGN IS THE OPPOSITE OF WHAT A BOOST SOUNDS LIKE.  sched runs
   BACKWARD, so being PICKED EARLY places an insn LATE in the emitted stream.
   The `andi' (310) is boosted, wins its pick, and is emitted EIGHTH.  The
   target emits it FIRST.  **So what is wanted is for the `andi' to STOP being
   boosted** -- to stop being a birthing insn -- not to be pushed harder.

   THE NEW AXIS, AND IT IS A SOURCE-LEVEL CONDITION.  `birthing_insn_p'
   (sched.c:2513) returns, for a `SET' whose dest is a `REG' that IS live
   before the insn, exactly `reg_n_sets[i] == 1'.  A pseudo with TWO OR MORE
   SETS IN THE FUNCTION IS NOT BIRTHING.  That is a property of the SOURCE,
   and it is an axis no sweep in this project varies and that none of the ten
   residue-B spellings above touches: every one of them keeps the `andi's
   destination a fresh single-set pseudo, which is why `tr = rand() & 0x1F;'
   as its own statement measured 22 and not 20 -- it is still single-set.
   Give that destination a second set and the boost should not fire.
   CAVEAT TO CHECK FIRST, because it decides whether the idiom works:
   `reg_n_sets' is flow.c's count, and this park has already measured that a
   cancelled `x++; x--;' pair "does NOT extend a live range: combine folds the
   two addiu before local-alloc prices it".  Live range is not the same
   question as `reg_n_sets', but if combine deletes the pair the sets go with
   it.  So verify the count in the dump (`.flow'/`.combine', or the `.sched1'
   dump's own ready-list line changing from 7f000001 to 2) rather than
   assuming the pair survived -- THE READY-LIST LINE IS THE CHECK, and it
   reports what the compiler actually did.

   THAT AXIS WAS RIGHT AND IT IS NOW SPENT -- see "RESIDUE B: HOW IT CLOSED"
   above.  The one correction to the paragraph above: the dispatcher wrote
   that `tr = rand() & 0x1F;' as its own statement "is still single-set".  It
   is NOT -- a single `tr' assigned in BOTH spawn loops has TWO sets, and that
   is exactly why it measured 22: the boost was already gone and the 22 is the
   REGISTER SWAP that condition (3) above explains, not a surviving boost.
   The `.sched1' line for that body reads `304 (2)', not 7f000001.  Reading
   the dump rather than the row count is what separated the two faults.

   NEXT AGENT'S BEST MOVE: RESIDUE A's 12 ROWS, and they are the whole park
   now.  Thirty-four spellings are spent on it, six of them compiling to
   byte-identical streams, because cse normalises every copy before the
   allocator sees it -- do not spend a visit on it without a NEW pass-level
   idea.  What IS new since those 34 were measured: the allocation has MOVED
   (the fixed-point block's $v0/$v1 assignment and the whole emitted order of
   the group changed with the device), so the brief's stale-rejected-list rule
   applies to every one of them.  The cheapest four were re-measured on the
   12-row body this visit and are recorded with the residue-A table.

   DECLARATIONS
   u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
   u8 *func_8003DE58(u8 *, u8 *, void *, s16);
   void func_8003DB94(void *, void *, s32);
   s32 func_8004491C(UnkNode *, u32);
   s32 func_800C857C(u8 *, u8 *);
   extern const u8 D_b27_80170854[];
   extern u8 D_8017541C[];
   extern u8 D_800DE870[];
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_b27_801753BC[];
   extern s16 D_80083228;
   extern s32 D_8008346C;
   extern u32 D_800814A0;
   s32 rand(void);
   UnkNode *func_8003FC64(s32);
   UnkNode *func_8003FD64(s32, void *);
   void func_80047784(u8 *, s32, s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800AD594(u8 *, s32);
   s32 func_800A56E0(s32);
   void func_b27_80171040(u8 *, UnkVec *, u8 *);
   void func_b27_8017142C(u8 *, UnkVec *, u8 *);
   void func_b27_80171E20(u8 *, UnkVec *, u8 *, u8 *);
   typedef struct UnkDngB27Name32
   {
       u8 b[0x20];
   } UnkDngB27Name32;
   typedef struct UnkDngB27Pair4
   {
       s16 x;
       u16 y;
   } UnkDngB27Pair4;
   typedef struct UnkDngB27Word48
   {
       u32 w[0xC];
   } UnkDngB27Word48;
   END DECLARATIONS

   dngfam.py: 1 copy -- a one-member family, so landing it lands it once. */

void func_b27_80174BEC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    UnkNode *n;
    UnkSlot *r;
    UnkSlot *e;
    UnkVec *mv;
    u8 *w2;
    UnkSlot *r2;
    u8 *w;
    u8 k;
    s16 jx;
    s16 jy;
    s32 ax;
    s32 ay;
    s16 i;
    s32 tr;
    s32 tr2;
    u16 out[3];
    UnkDngB27Name32 tbl = *(UnkDngB27Name32 *)D_b27_80170854;

    switch (p[0x9B])
    {
    case 0:
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        *(s16 *)(p + 0x96) = 0;
        p[0x9B] += 1;
        *(u16 *)(c + 0x14) &= 0x9FFF;
    case 1:
        if (*(s16 *)(p + 0x96) == 0 || *(s16 *)(p + 0x96) == 7)
        {
            if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
            {
                func_800A56E0(0x80D);
            }
            for (i = 0; i < 5; i++)
            {
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    w = (u8 *)n + 0x20;
                    *(s16 *)(w + 0x96) = 0x28 - *(u16 *)(p + 0x96);
                    w[0x9B] = 0;
                    r = (UnkSlot *)n->unk_0C;
                    n->unk_10 = (u32)func_b27_80171040;
                    *(UnkDngB27Word48 *)r = *(UnkDngB27Word48 *)c;
                    r->unk_14 &= 0xFFFC;
                    func_8004491C(n, (u32)D_80045340);
                    k = D_8017541C[0];
                    *(u8 **)((u8 *)r + 0x2C) = D_8017541C;
                    func_80047784((u8 *)r, k, 0);
                    mv = n->unk_08;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)b + 0x2);
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)b + 0x6);
                    *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)b + 0xA);
                    e = *(UnkSlot **)(p - 0x14);
                    if (func_8003DF74((u8 *)e->unk_08, e, (s16 *)out, 1) != NULL)
                    {
                        *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + out[0];
                        *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + out[1];
                        *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)mv + 0xA) + out[2];
                    }
                    jx = (rand() & 0x1F) - 0x10;
                    jy = (rand() & 0x1F) - 0x10;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + jy;
                    tr = rand() & 0x1F;
                    __asm__("" : "=r"(tr) : "0"(tr));
                    *(s16 *)((u8 *)mv + 0xA) = (s16)(*(u16 *)((u8 *)mv + 0xA) - 0x14) + tr;
                    n++;
                    n--;
                    e++;
                    e--;
                    mv++;
                    mv--;
                    ax = jx << 12;
                    *(s32 *)(w + 0xA4) = ax;
                    ay = jy << 12;
                    *(s32 *)(w + 0xA8) = ay;
                    ax += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->x << 19);
                    *(s32 *)(w + 0xA4) = ax;
                    ay += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->y << 19);
                    *(s32 *)(w + 0xA8) = ay;
                    *(s32 *)(w + 0xAC) = -((rand() & 0x7FFF) << 1);
                    *(s32 *)(w + 0xB0) = 0x1000;
                    r->unk_1E = 0x1000;
                    r->unk_1C = 0x1000;
                    r->unk_0C[2] = 0x80;
                    r->unk_0C[1] = 0x80;
                    r->unk_0C[0] = 0x80;
                }
            }
            for (i = 0; i < 4; i++)
            {
                n = func_8003FC64(0x212);
                if (n != NULL)
                {
                    w2 = (u8 *)n + 0x20;
                    *(s16 *)(w2 + 0x24) = 0x19 - *(u16 *)(p + 0x96);
                    *(s16 *)((u8 *)n + 0x20) = 0;
                    n->unk_10 = (u32)func_b27_8017142C;
                    func_8004491C(n, (u32)D_80045340);
                    r2 = (UnkSlot *)n->unk_0C;
                    r2->unk_14 |= 0xC;
                    r2->unk_10 = 0x60;
                    r2->unk_14 |= 0x2;
                    mv = n->unk_08;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)b + 0x2);
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)b + 0x6);
                    *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)b + 0xA);
                    e = *(UnkSlot **)(p - 0x14);
                    if (func_8003DE58((u8 *)e->unk_08, (u8 *)e, out, 1) != NULL)
                    {
                        *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + out[0];
                        *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + out[1];
                        *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)mv + 0xA) + out[2];
                    }
                    jx = (rand() & 0x1F) - 0x10;
                    jy = (rand() & 0x1F) - 0x10;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + jy;
                    tr2 = rand() & 0x1F;
                    __asm__("" : "=r"(tr2) : "0"(tr2));
                    *(s16 *)((u8 *)mv + 0xA) = (s16)(*(u16 *)((u8 *)mv + 0xA) - 0x14) + tr2;
                    ax = jx << 12;
                    *(s32 *)(w2 + 0x60) = ax;
                    ay = jy << 12;
                    *(s32 *)(w2 + 0x64) = ay;
                    ax += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->x << 19);
                    *(s32 *)(w2 + 0x60) = ax;
                    ay += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->y << 19);
                    *(s32 *)(w2 + 0x64) = ay;
                    *(s32 *)(w2 + 0x68) = -((rand() & 0x7FFF) << 1);
                    *(s32 *)(w2 + 0x74) = 0x400;
                    r2->unk_1C = 0x800;
                    r2->unk_1E = 0x800;
                    r2->unk_0C[1] = 0x80;
                    r2->unk_0C[0] = 0x80;
                    r2->unk_0C[2] = 0;
                    r2->unk_12 = 0x7DCF;
                    r2->unk_14 |= 0x100;
                    func_8003DB94(r2, D_800DE870, 0);
                }
            }
        }
        *(u16 *)(p + 0x96) += 1;
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        p[0x9B] += 1;
        if (*(u8 **)(d + 0x60) == NULL)
        {
            break;
        }
        func_800C857C(d, *(u8 **)(d + 0x60));
        break;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        if (*(u8 **)(c + 0x2C) == D_b27_801753BC)
        {
            break;
        }
        *(u8 **)(c + 0x2C) = D_b27_801753BC;
        *(u16 *)(c + 0x14) &= 0xF7FF;
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0x14;
        p[0x9B] += 1;
        break;
    case 3:
        if ((s16)((*(u16 *)(p + 0x96))--) > 0)
        {
            if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
            {
                break;
            }
        }
        func_800AD594(d, 0x1000);
        *(u32 *)(p + 0x8C) = (u32)func_b27_80171E20;
        D_8008346C = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        break;
    }
}
