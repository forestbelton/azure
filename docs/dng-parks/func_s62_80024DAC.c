/* PARK: func_s62_80024DAC -- ovl_dng_s62 -- batch 62.
   Visits: agent-h208 (batch 35, first draft, 1135/550), agent-h253
   (2026-11-26, declarations repair), agent-s62-4dac (2026-12-01, 1135/550 ->
   1130/280), agent-s62-4dac-2 (2026-12-01, 1130/280 -> **1130/60**).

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

   STATE 2026-12-01 (second visit of the day): **WORD-EXACT AT 1130 / 1130
   WITH 60 ALIGNED ROWS.**  Reproduced from a PRISTINE splice of committed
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
   See the F1 section below, which is still correct about the mechanism.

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
   and the F1 section below is still correct that no statement position
   splits the pair across the two calls.)  Read off the `R' rows:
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
   ### THE ONE EXPERIMENT I WOULD RUN FIRST NEXT TIME

   **`refsweep --body <the b-split body>' (and `devsweep' nowhere).**
   Splitting case 0's trig temp out of `b' into a fresh local -- four sites,
   `b = func_80064584(...)', its `(b >> 4)' use, `b = func_800644B8(...)'
   and its `(b >> 4)' use -- gives the target's case-0 register SHAPE by
   making the trig temp a block-local quantity, which is what puts it in
   $s0 ahead of `w' and the `%hi' and closes the three-way rotation that is
   18 of the 61 rows.  It costs exactly ONE save/restore pair (1128 words).
   So the whole question is "what second change claims the freed
   callee-saved register", which is the shape refsweep searches: ~8800
   cancelled-pair positions over 24 names.  The first visit's C2 is the
   proof the save count moves (adding the `q' local took it 7 -> 8), and my
   200-cell probe proves the word is recoverable (one cell at 1130 words).
   Do not spot-probe it; sweep it.

   ### TWO SWEEPS tools/decomp DOES NOT HAVE, AND THEY FOUND 110 OF THE 219
   ### ROWS THIS VISIT CLOSED.  BUILD THEM; THEY ARE THIRTY LINES EACH.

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
   | C46 case 5: `*(s16 *)(p + 0x46) = n;' moved BELOW the two        | 1130  |  61  |  <- THE BODY BELOW
   |     `*(u8 *)(p + 0x98/0x99) = ...' stores, i.e. to just before    |       |      |
   |     `if (n <= 0)'.  Positions: as written 69, one down 1131,      |       |      |
   |     two down (this) 61, inside the `if' 74.  **Eight rows for a   |       |      |
   |     statement move, and the single biggest change of the second   |       |      |
   |     half of this visit.**                                        |       |      |
   | C47 case 0: cancelled `t2++; t2--;' before the                   | 1130  |  60  |  <- THE BODY BELOW
   |     `*(s16 *)(p + 0x28) = ... + ((*(u16 *)(w + 0x2) - (b >> 4))   |       |      |
   |     + (t2 >> 4));' statement.  refsweep found it on this body.    |       |      |
   |     `t2' is assigned on the line above, so it is safe.  At the    |       |      |
   |     same position `b++/--', `w++/--', `t++/--' and `e++/--' are   |       |      |
   |     all exactly INERT at 61 -- the NAME is the whole value, as it  |       |      |
   |     was for C41.                                                 |       |      |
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
    s32 e;
    s32 t;
    s32 t3;
    s32 t2;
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
                *(u8 **)(D_800E3D18 +
                         (((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C)),
                (UnkSlot *)D_80082E80, (s16 *)(p + 0x28), 0);
            w = D_80083780;
            s++;
            s--;
            b = func_80064584(*(s16 *)(D_800E3D7C + 0x2A));
            t2 = func_80064584(*(s16 *)(D_800E3D7C + 0x2A) - 0x400);
            t2++;
            t2--;
            *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) + ((*(u16 *)(w + 0x2) - (b >> 4)) + (t2 >> 4));
            b = func_800644B8(*(s16 *)(D_800E3D7C + 0x2A));
            *(s16 *)(p + 0x2A) =
                *(u16 *)(p + 0x2A) +
                ((*(u16 *)(w + 0x6) - (b >> 4)) +
                 (func_800644B8(*(s16 *)(D_800E3D7C + 0x2A) - 0x400) >> 4));
            t2 = *(u16 *)(p + 0x2C) - 0x50;
            *(s16 *)(p + 0x2C) = *(u16 *)(D_800E3D7C + 0x88) + t2;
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
                    *(u8 **)(D_800E3D18 +
                             (((D_80083228 + *(s16 *)(D_800E3D7C + 0x2A) + 0x100) >> 7) & 0x1C)),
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
            v->unk_00 += v->unk_0C;
            v->unk_08 += v->unk_14;
            v->unk_04 += v->unk_10;
            *(s16 *)((u8 *)v + 0x16) = 0x16;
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
        s->unk_16 = *(s16 *)((u8 *)v + 0x16) * 4 + 0x400;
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
