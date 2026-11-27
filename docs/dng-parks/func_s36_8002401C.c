/* PARK: func_s36_8002401C, csrc/ovl_dng_s36.c, agent-h325, 2026-11-27.
   Previous parks: agent (unnamed) at 478/479 and 65 rows; agent-h322 at
   479/479 and 7 rows.

   TARGET 479 words.  NOW 479 BUILT, 7 ALIGNED DIFFERENCES, all seven
   REGISTER-ONLY: 0 opcode, 0 immediate, 0 position.  aligndiff still prints
   "STRUCTURALLY COMPLETE -- the whole residue is allocation".
   dngfam.py: 1 member, 479 words, so this body is the whole yield.

   SAME ROW COUNT AS h322 AND A DIFFERENT, STRICTLY BETTER RESIDUE.  Read the
   rows, not the count -- this is the "an equal row count can hide a different
   fault" case.  h322's seven rows were

       built  li $v1,-1 / li $v1,8 / subu $v1,$v1,$v0 / move $s3,$v1
       target addiu $a0,$zero,-1 / addiu $a0,$zero,8 /
              subu $a0,$v1,$v0 / addu $s3,$a0,$zero

   and the seven rows now are the same seven words with `n' in $v0 instead of
   $v1, so word 41 reads `subu $v0,$v1,$v0' against the target's
   `subu $a0,$v1,$v0' -- the DESTINATION only, where h322's had two operands
   wrong.  The 0x14 constant is now in $v1 and the sign-extended p+0x50 value
   in $v0, exactly as the ROM has them.

   ================================================================
   agent-h338, 2026-11-27.  BODY UNCHANGED at 479 / 7.  **h325's "THE
   REQUIREMENT IS EXACTLY ONE OF TWO THINGS" IS RETRACTED: THERE IS A THIRD,
   IT IS CHEAPER THAN BOTH, AND HALF OF IT IS NOW BOUGHT AT NO WORD COST.
   THE NEW BASE IS 479 WORDS / 17 ROWS AND ITS WHOLE RESIDUE IS ONE
   allocno_order SWAP WITH ARITHMETIC ATTACHED.**  Every h325 dump reading
   re-taken on a fresh dump and reproduced exactly; nothing else of h325's is
   retracted.
   ================================================================

   (0) READINGS RE-TAKEN, because the dump directory was keyed on the basename
   until today and every dump claim through it was suspect.  Fresh dump of a
   `onefunc' probe of the park body prints, verbatim:
       ;; 23 regs to allocate: 89 90 87 398 86 91 99 93 92 95 365 377 364 ...
       ;; 91 conflicts: 80 81 82 83 84 85 91 29
       ;; 91 preferences: 2 3 4
   -- h325's three figures, unchanged.  `.lreg' gives 91 = 5 refs / 8 insns
   and 99 = 7 refs / 12 insns, and the whole printed order is reproduced by
   `floor_log2(R)*R/L' on the printed figures, which is the calibration.
   The probe measures 479 / 7 with the park's seven rows, same as the unit.

   (1) RETRACTED: "the requirement is EXACTLY ONE OF (a) a copy preference on
   $a0, (b) hard conflicts on BOTH $v0 and $v1".  There is a THIRD, and h325
   missed it because it treated the conflict set and the preference set as
   independent.  They are not: `prune_preferences' (global.c) does
       COPY_HARD_REG_SET (temp, hard_reg_conflicts[allocno]);  ...
       AND_COMPL_HARD_REG_SET (hard_reg_preferences[allocno], temp);
   so **a hard conflict on $v0 both excludes $v0 AND DELETES THE $v0
   PREFERENCE.**  One conflict therefore does two jobs, and the requirement
   becomes: a hard conflict on $v0 (leaving prefs {3,4}) PLUS a hard conflict
   on $v1 -- or, equivalently, one allocno allocated before `n' that conflicts
   with it and takes $v1.

   (2) THE SOURCE CHANGE THAT BUYS THE $v0 CONFLICT FOR NOTHING, READ OFF THE
   ROM.  The ROM holds the DECREMENTED `*(u16 *)(p + 0x50)' value in **$a0** --
   word 21 is `sh $a0, 0x50($s5)' and word 28 is `sll $v0, $a0, 16', the
   sign-extension case 1 consumes -- and it holds `n' in $a0 as well.  The park
   has those as TWO pseudos (398, which `.greg' shows getting $a0 with hard
   conflicts `2 3', and 91, which gets $v0 with none).  **The ROM's register is
   the same register because it is ONE VARIABLE.**  Written that way:

       n = *(u16 *)(p + 0x50) - 1;
       *(u16 *)(p + 0x50) = n;
       ...
       case 1:
           n = 0x14 - (s16)n;

   it is **479 words / 17 aligned rows** -- the SAME word count as the park,
   and the entire residue is ONE TWO-REGISTER EXCHANGE: `n' and the selector
   come out $v1 / $a0 where the ROM has $a0 / $v1, with every position already
   correct (all 17 rows are register-class rows; words 16, 21, 28 and 45 are
   the exchange showing through).  Measured in the `onefunc' probe AND
   re-measured in the real unit copy: 479 / 17 both.

   WHY THAT IS THE BETTER BASE THOUGH 17 > 7.  Its `.greg' reads
       ;; 22 regs to allocate: 89 90 87 396 86 91 98 93 92 95 ...
       ;; 91 conflicts: 80 81 82 83 84 85 91 98 2 29
       ;; 91 preferences: 3 4
       ;; 98 conflicts: 80 81 82 83 84 85 91 98 2 29     (98 = the selector)
   -- the hard conflict on $v0 is there and **the $v0 preference h325 could
   not account for is GONE**, pruned by it.  91 and 98 now CONFLICT, which is
   the thing h325 needed and could not get: whichever of the two is allocated
   first takes $v1 and hands the other $a0.

   (3) WHAT IS LEFT IS ONE allocno_order SWAP, AND THE MODEL REPRODUCES BOTH
   SIDES.  Hand-simulating `find_reg' on the printed sets:
     -- printed order (91 sixth, 98 seventh): 91 has used {$v0,$sp}, the
        ascending pass-0 scan gives $v1, the plain-preference rescan over
        {3,4} & ~used takes the FIRST, 3, so 91 -> $v1; 98 then has $v0 and
        $v1 excluded and takes $a0.  **That is the built body, exactly.**
     -- swapped order (98 before 91): 98 has no preference line, its scan
        gives $v1; 91 then has used {$v0,$v1}, pass 0 gives $a0, and the
        rescan over {3,4} & ~used = {4} confirms $a0.  **That is the ROM,
        exactly, including the selector in $v1.**
   So the model is calibrated on the body I can measure and predicts the body
   I want.  `allocno_compare' on `.lreg's figures:
       91 (n)         8 refs / 20 insns -> floor_log2(8)*8/20 = 1.200
       98 (selector)  7 refs / 12 insns -> floor_log2(7)*7/12 = 1.1667
   and 91 wins by three parts in a hundred.  ANY ONE of these four flips it:
       98 gains ONE reference          3*8/12 = 2.000
       98 loses ONE insn of length     2*7/11 = 1.273
       91 gains ONE insn of length     3*8/21 = 1.143
       91 loses ONE reference          2*7/20 = 0.700
   (`shorten_lifetimes' does not run on this target; `.shorten' prints the
   same figures as `.lreg' for every allocno here, so there is no second set
   of numbers to worry about.)

   (4) CELLS MEASURED ON TOP OF (2), all in the probe:

   | cell                                                   |  w  | rows |
   | (2) as written above -- the NEW BASE                   | 479 |  17  |
   | + the decrement pair hoisted above `e = *(u8 **)p'     | 479 |  24  |
   | + the decrement pair between `e =' and `f ='           | 479 |  24  |
   | + `g = (UnkNode *)(e - 0x20)' moved below the store    | 479 |  17  |
   | + `do { } while (0)' round the SWITCH alone            | 479 |  17  |

   The two hoists are 24 because they add a POSITION fault -- `lw $s4, 0x0($s5)'
   moves -- so the park's statement order e / f / g / decrement is right and is
   now measured from this base as well.  Moving `g' alone is BYTE-IDENTICAL,
   which is the measurement that kills the length route below.  The
   `do { } while (0)' cell is the reference-bump attempt on the selector (its
   five dispatch tests double, 7 -> 12 refs, 3*12/12 = 3.0, which should put it
   far above 91): it does NOT work -- the selector lands in **$a1**, so the
   bump moved something else in its conflict set too.  I did not dump it, so
   that cell is a measurement without a mechanism.

   (5) WHY I COULD NOT BUILD THE ONE INSN, stated so the next agent does not
   re-walk it.  91's eight references are exactly the four arm sets, the
   decrement set, the store use, the `(s16)n' use and the `a = n' use -- and
   the ROM emits all eight (four `addiu $a0' words, `sh $a0, 0x50($s5)',
   `sll $v0, $a0, 16', `addu $s3, $a0, $zero'), so the count is not free to
   move in either direction.  The selector's seven are its `lh' plus the
   `blez' and the five tests of the compare tree, and the tree's shape is
   fixed by the case set {1, 2, 0xF0, 0xF1}.  **And the live length cannot be
   changed by adding an insn, because the emitted stream is already identical
   to the ROM's except for registers** -- any insn I add is a word.  It would
   have to be a SCHED1-ORDER difference of one insn that sched2 undoes, and
   `g' is the only independent insn in that window: byte-identical.
   ASSUMPTION I HAVE NOT ESTABLISHED: whether a one-insn sched1-order
   difference in block 0 is reachable from source at all.

   WHAT MY SWEEP HELD CONSTANT.  I varied only (i) whether the decremented
   p+0x50 value and `n' are one variable or two, (ii) where that statement
   pair sits among `e'/`f'/`g', (iii) where `g' sits, and (iv) a
   `do { } while (0)' round the switch.  I did NOT vary: the loc[2] local
   (h325 exhausted it), the six 0x14 spellings (h325), the selector door
   (h325), the loop shape, case 0, any width, any cast, the prototypes or the
   declaration order.  I did NOT re-price anything h325 measured.

   GATE, agent-h338, 2026-11-27: see the UNIT GATE paragraph at the foot of
   this header; it was re-run on my own copy.

   ================================================================
   RETRACTED: h322's KEPT SPELLING CANNOT REACH 0, AND THE LISTING PROVES IT
   ================================================================

   h322 carried loc[2]'s value in `n' (479 w / 7, against 10 for `a' and 10
   for `b') and kept it.  That spelling is a LOCAL MINIMUM THAT CANNOT REACH
   0, and the proof needs no compile: at 0x800242E4..0x800242EC the ROM holds
   loc[2]'s value in $v1 --

       addu  $v1, $zero, $zero          loc[2] = 0, in the beqz's delay slot
       addiu $v1, $zero, -0x30
     .Ls36_800242EC:
       sh    $v1, 0x1C($sp)             loc[2] = <that>

   -- while it holds the spawn count in $a0 across words 30..45.  One allocno
   gets one hard register, so $v1 and $a0 cannot both be `n'.  The ROM has TWO
   pseudos here and h322's body has one.  Its 7 rows were 7 because the
   SHARING accidentally gave the loc[2] half the right register while giving
   the switch half the wrong one.

   THE FIX, and it is this park's only source change over h322's body:
   loc[2]'s value goes in a FRESH `s32 w'.  479 w / 7 rows, and the loc[2]
   block is now byte-correct against the ROM.  Re-measured on the current
   base, the alternatives are:

       loc[2] in a fresh `s32 w' (KEPT)             479 w /  7
       loc[2] in `n', as h322 kept it               479 w /  7   wrong shape
       loc[2] in `b'                                479 w /  10
       loc[2] in `c'                                478 w /  35  loses a word

   `b' is 10 because it puts loc[2] in $a0 and the switch count in $v0 -- the
   two registers EXCHANGED with the target, which is why its three extra rows
   are words 178..180, the loc[2] block itself.

   ================================================================
   THE PASS IS global.c's find_reg, NOT local-alloc's CONFLICTS
   ================================================================

   h322 wrote that the pass it had not established was "LOCAL-ALLOC's conflict
   construction for a global allocno set in several arms", and that "the
   gradient says it needs one more CONFLICT".  Both are wrong, and the
   mechanism is now read out of global.c and out of .greg on this body.

   `n' is pseudo 91.  In h322's body `.greg' prints

       ;; 22 regs to allocate: 89 90 91 87 ...        (91 is THIRD)
       ;; 91 conflicts: 80 81 82 83 84 85 91 2 29
       ;; 91 preferences: 3 4

   and with the fresh `w' it prints

       ;; 23 regs to allocate: 89 90 87 398 86 91 ... (91 is SIXTH)
       ;; 91 conflicts: 80 81 82 83 84 85 91 29       (NO hard conflicts)
       ;; 91 preferences: 2 3 4

   `find_reg' runs its main loop over reg_alloc_order -- which MIPS does not
   define, so it is plain ascending register number -- and takes the lowest
   non-excluded register.  It then re-scans `hard_reg_preferences' ASCENDING
   and overwrites best_reg with the FIRST preferred register that is not in
   `used'.  So the preference set, not the conflict set, is what picks the
   register here: prefs {3,4} with a conflict on $v0 gives $v1 (h322's body),
   prefs {2,3,4} with no conflicts gives $v0 (this body).  A hard conflict on
   $v1 ALONE would not help -- it would leave prefs {2,4} and still give $v0.

   WHERE EACH PREFERENCE COMES FROM, all from global.c:

     -- $v1 (3) is `n's OWN preference, from `set_preference (reg 91,
        SET_SRC)' on the case-1 arm's subtract.  set_preference strips the
        operator (`GET_RTX_FORMAT (MINUS)[0] == 'e'' so it takes XEXP (src,0)
        and sets `copy = 0'), so the donor is the 0x14 CONSTANT pseudo, which
        local-alloc has already put in $v1.  It is a PLAIN preference, not a
        copy preference.
     -- $a0 (4) is INHERITED from `a' (pseudo 92) through
        `expand_preferences': insn 103 is `(set (reg 92) (reg 91))' with
        REG_DEAD (reg 91) and SET_SRC == reg 91, the two allocnos do not
        conflict, so all three preference sets are merged both ways.  `a's own
        $a0 preference comes from `a = *(s8 *)(e + 0x72) * 0x40 + 0x20',
        whose addend register local-alloc put in $a0.
     -- `.greg' prints NO preferences line for `a' at all, because `a'
        conflicts with $v0..$a1 and prune_preferences strips them -- the
        inherited preference's donor shows blank.  Confirmed on this body.

   AND regs_someone_prefers CANNOT BE USED TO EVICT $v1 OR $v0 HERE.
   prune_preferences unions the full preferences of every LOWER-PRIORITY
   CONFLICTING allocno into regs_someone_prefers, but subtracts
   `hard_reg_full_preferences[allocno]' whenever the donor's allocno_size is
   <= this allocno's.  Every allocno in this function is size 1, and 91 itself
   fully-prefers 2, 3 and 4, so all three are PROTECTED from that mask.  The
   only escape would be a conflicting lower-priority allocno of size 2 (a
   DImode or DFmode value), and this body has none.

   SO THE REQUIREMENT IS EXACTLY ONE OF TWO THINGS, and the first one is
   invisible in every dump:

     (a) `hard_reg_copy_preferences[91]' gains $a0.  find_reg masks the COPY
         preference set and scans it BEFORE the plain set, and on a hit it
         does `goto no_prefs' -- skipping the plain loop entirely.  So a copy
         preference on $a0 wins outright even with the plain preference on
         $v1 still present.  `.greg' prints only `hard_reg_preferences', so
         this set is not in any dump.  A copy preference needs a PLAIN
         reg-to-reg copy (`set_preference' with `copy == 1', i.e. SET_SRC is
         a bare REG or SUBREG) between $a0 and either 91 or 92 -- and 92's
         copy preferences reach 91, because expand_preferences merges the
         copy sets too at insn 103.  I did not find a source construct that
         creates one: `a = b' is pseudo-to-pseudo (both are global allocnos),
         and nothing in the body passes `n' or `a' as a first argument.
     (b) `n' gains hard conflicts on BOTH $v0 and $v1, which needs two values
         live ACROSS one of `n's seven sets in registers local-alloc has
         already assigned.  In the ROM's listing there is no such pair: in the
         case-1 arm both the 0x14 and the sign-extended value DIE in the
         subtract, and the dispatch selector's last use is the `slti' two
         words before the first `n' set on every path.

   THE SHARPEST REMAINING QUESTION, and it is (a): WHAT GIVES `n' OR `a' A
   COPY PREFERENCE ON $a0?  Equivalently, which plain register-to-register
   copy does the original source have that this body has not?

   ================================================================
   DOORS CLOSED BY MEASUREMENT THIS SESSION
   ================================================================

   KILLING THE $v1 PREFERENCE BY MAKING ITS DONOR A GLOBAL ALLOCNO IS DEAD.
   set_preference records nothing when both sides are un-renumbered pseudos,
   so a 0x14 pseudo that local-alloc never touched would leave prefs {4} and
   land `n' in $a0.  It is not reachable: cse/loop REMATERIALISE a literal
   constant in the block that uses it, so it is always a single-block
   quantity.  Four spellings, all with `;; 91 preferences: 3 4' UNCHANGED in
   the dump:

       `n = 0x14; n -= *(s16 *)(p + 0x50);'          479 w /  10
       a fresh in-arm `k = 0x14; n = k - ...;'       479 w /  10
       the SAME fresh `k = 0x14;' hoisted OUT of
         the arm into the gate block before the
         switch, arm reads `n = k - ...'             479 w /   7   byte-
                                                    identical residue
       `c = 0x14; n = c - ...' (c is multi-block)    479 w /  44
       `b = 0x14; n = b - ...'                       480 w /  21
       `a = 0x14; n = a - ...'                       480 w /  19

   The third row is the informative one: the assignment is outside the arm, in
   a different basic block, and the residue does not move one word -- gcc
   rematerialises the 20 inside the arm anyway.

   THE SELECTOR DOOR IS CLOSED, and h322 left it open as "untried".  Carrying
   `*(s16 *)(p + 0xA)' in a local used by the gate, the first switch and the
   SECOND switch -- the natural source shape, and the only way to keep the
   selector live past the arms -- is 483 w / 190 rows with a BIGGER FRAME
   (`addiu $sp,-0x50' against the ROM's -0x48, i.e. one more callee-saved
   register).  That makes it BUDGET-class impossible, not merely expensive:
   the selector then crosses the spawn loop's five calls, so it must be
   callee-saved and can never be the $v1 that evicts `n'.  And it could not
   have worked even if it were free: the selector is allocno 98, SEVENTH in
   the allocation order against `n's third or sixth, and a conflict only
   becomes a HARD conflict for `n' if the conflicting allocno is assigned
   FIRST.

   ================================================================
   KEPT FROM h322, STILL LOAD-BEARING, NOT RE-PRICED
   ================================================================

   Everything h322 measured below the loc[2] choice is kept unchanged: the
   `q = (u8 *)np + 0x20' hoist above the three rand() calls (which is what
   denies the D_800DECF8 pseudo a callee-saved register and keeps the `la'
   inside the loop), `r' shared with case 0, case 0's `(h - 0x14)' pointer
   folded into `r' and its slot pointer into `r2', the `(s16)' on
   func_800BCB04's result, and the `func_800A3820_i' unit-local alias.  Those
   are h322's figures, not re-measured here; the only thing I re-priced from
   this base is the loc[2] local, four ways, and the six 0x14 spellings above.

   PROTOTYPES AND WIDTHS THAT ARE LOAD-BEARING -- unchanged, flagged again:
     -- func_800A3820 is LANDED in csrc/ovl_dungeon_8009F644.c as
        `u8 func_800A3820(s16)' and that prototype cannot produce this call
        site's sign extension; the park keeps a unit-local alias
        `s32 func_800A3820_i(s16) __asm__("func_800A3820")' and does NOT
        touch the landed definition.
     -- `(s16)' on func_800BCB04's result is load-bearing: without it the
        body is two words shorter.
   MINE, not the dispatcher's, because each is a cast or a local at one site:
   case 0's `(h - 0x14)' carried in `r' and read as `*(u8 *)((u8 *)r + 0x24)';
   `s32 c' for the velocity divide; and `s32 w' for loc[2], new in this park.

   NO JUMP TABLE.  jtcheck reports 0 tables in ovl_dng_s36 and the seven-case
   dispatch is emit_case_nodes' balanced compare tree, so the arm-order trap
   does not apply to this body.

   ASSUMPTIONS, MARKED AS SUCH.  Everything above about find_reg,
   set_preference, expand_preferences and prune_preferences is read out of
   global.c in scratch/gcc-src/cdk-gcc-b18 and corroborated against this
   body's own `.greg' (the preference lines, the allocation order and the
   conflict sets all match what the source predicts).  The claim that the ROM
   needs TWO pseudos for the spawn count and loc[2] is read off the ROM's
   listing and is not an inference.  WHAT I HAVE NOT ESTABLISHED is which
   register-to-register copy in the original source gives `n' or `a' a COPY
   preference on $a0 -- that set is not printed by any dump, so it has to be
   reasoned from the source or from an instrumented compiler.  `make' was
   never run and the permuter was never run.

DECLARATIONS
UnkNode *func_8003FD64(s32, void *);
s32 func_8004491C(UnkNode *, u32);
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
s32 func_800A3820_i(s16) __asm__("func_800A3820");
s32 func_800A05A4(u8 *p, s32 x, s32 y, s16 dir, s32 n);
s32 func_800BCB04(s32, s32, s16);
s32 func_800A56E0(s32);
void func_80044A50(UnkNode *);
void func_800419EC(u16, u32);
s32 func_8009D218(u8 *, s32, u8 *);
s32 func_800C8900(u8 *, s16, s16);
void func_s36_800249DC(u8 *, UnkVec *, UnkSlot *);
void func_s36_80024B60(u8 *, UnkVec *, UnkSlot *);
s32 func_s36_80024798(u8 *, UnkVec *);
s32 func_s36_80024C7C(u8 *);
void func_s36_8002506C(u8 *, s16);
extern u8 D_80083498[];
extern u8 D_80045340[];
extern u8 D_800DECF8[];
extern s32 D_8008346C;
extern u8 D_800E3D68;
s32 rand(void);
END DECLARATIONS

   D_800814A0 and UnkNode/UnkSlot/UnkElem/UnkVec come from include/structs.h.
   `s32 rand(void);' is in the list because csrc/ovl_dng_s36.c already carries
   it -- h322's note that `rand' comes from common.h is wrong, declcheck
   flags it -- and parksplice drops it as already present, which is expected.
   The five func_s36_* above are this unit's own landed bodies, all DEFINED
   BELOW this one in csrc/ovl_dng_s36.c, so in the unit they need the forward
   declarations listed here; parksplice drops them automatically and says so,
   which is expected, not park rot.

   UNIT GATE, agent-h325, run on scratch/azure-dng/agent-h410/ovl_dng_s36.c:
   6 definitions and 0 stubs (cfuncs.py --stubs prints nothing),
   func_s36_8002401C IS in the named set, names 6 == rows 6, five matches of
   `0 differing' for the five siblings, my body 479/479 with 7 differing.
   Every sibling is unmodified against committed csrc/ovl_dng_s36.c -- `diff'
   shows exactly one hunk and it is this body plus its declarations.  relcand:
   ok, 6 data symbols and 19 calls, 0 mismatches.  declcheck --src: 0 warnings.

   UNIT GATE, agent-h338, 2026-11-27, re-run on
   scratch/azure-dng/agent-h338/s36/ovl_dng_s36.c: cfuncs reports 6
   DEFINITIONS and 0 STUBS, func_s36_8002401C IS in the named set, 6 names ==
   6 rows written literally on the command line, five at `0 differing'
   (145/145, 97/97, 71/71, 252/252, 47/47) and only this body at 7 (masked),
   479 candidate words against 479 target words.  `diff' against committed
   csrc/ovl_dng_s36.c is exactly one hunk (12c12,264), this body plus its
   declarations.  relcand: ok, 6 data symbols and 19 calls, 0 mismatches.
   declcheck --src: 0 warnings, 0 that did not compile standalone.  relocheck
   NOT RUN (it needs a build).  `make' was never run and the permuter was
   never run. */
void func_s36_8002401C(u8 *p, UnkVec *v, UnkSlot *s)
{
    u8 *e;
    u8 *f;
    UnkNode *g;
    UnkNode *np;
    UnkSlot *r;
    UnkSlot *r2;
    u8 *q;
    u8 *h;
    s32 n;
    s32 a;
    s32 b;
    s32 c;
    s32 w;
    s16 loc[3];

    e = *(u8 **)p;
    f = *(u8 **)(e - 0x14);
    g = (UnkNode *)(e - 0x20);
    *(u16 *)(p + 0x50) -= 1;
    if (*(s16 *)(p + 0xA) > 0)
    {
        switch (*(s16 *)(p + 0xA))
        {
        case 1:
            n = 0x14 - *(s16 *)(p + 0x50);
            break;
        case 2:
            n = 8;
            break;
        case 0xF0:
        case 0xF1:
            n = 8;
            break;
        default:
            n = -1;
            break;
        }
        for (a = n; a >= 0; a--)
        {
            np = func_8003FD64(0x312, D_80083498);
            if (np != NULL)
            {
                func_8004491C(np, (u32)D_80045340);
                r = (UnkSlot *)np->unk_0C;
                np->unk_10 = (u32)func_s36_800249DC;
                q = (u8 *)np + 0x20;
                *(s16 *)((u8 *)np->unk_08 + 0x2) = *(u16 *)((u8 *)v + 0x2) + (rand() & 0x1FF) - 0x100;
                *(s16 *)((u8 *)np->unk_08 + 0x6) = *(u16 *)((u8 *)v + 0x6) + (rand() & 0x1FF) - 0x100;
                *(s16 *)((u8 *)np->unk_08 + 0xA) = *(u16 *)((u8 *)v + 0xA) + (rand() & 0xF) - 0x8;
                *(s32 *)(q + 0x1C) = v->unk_00;
                *(s32 *)(q + 0x20) = v->unk_04;
                *(s32 *)(q + 0x24) = v->unk_08;
                *(s32 *)(q + 0x34) = v->unk_0C;
                *(s32 *)(q + 0x38) = v->unk_10;
                *(s32 *)(q + 0x3C) = v->unk_14;
                *(u16 *)(q + 0x48) = *(u16 *)(p + 0x50);
                r->unk_1E = 0x1000;
                r->unk_1C = 0x1000;
                r->unk_10 = 0x20;
                *(u32 *)r->unk_0C = 0x101010;
                r->unk_00 = (UnkElem *)D_800DECF8;
                r->unk_14 |= 0xC;
                r->unk_08 = r->unk_00->unk_04;
                r->unk_04 = 0;
                r->unk_05 = 0;
                *(u32 *)q = (u32)p;
                *(u16 *)(q + 0x4C) = 0;
            }
        }
    }
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        r2 = (UnkSlot *)g->unk_0C;
        if (func_8003DE58((u8 *)r2->unk_08, r2, loc, 0) == NULL)
        {
            loc[1] = 0;
            loc[0] = 0;
            if ((*(u16 *)(f + 0x14) & 0x8000) != 0)
            {
                w = -0x30;
            }
            else
            {
                w = 0;
            }
            loc[2] = w;
        }
        h = (u8 *)func_800A05A4(e, *(u8 *)(f + 0x24), *(u8 *)(f + 0x25), *(s16 *)(e + 0x2A),
                                (s16)func_800A3820_i(0x24));
        *(u32 *)(e + 0x60) = (u32)h;
        if (h == NULL)
        {
            *(u8 *)(e + 0x72) = *(u8 *)(f + 0x24);
            *(u8 *)(e + 0x73) = *(u8 *)(f + 0x25);
        }
        else
        {
            r = (UnkSlot *)*(u8 **)(h - 0x14);
            if ((*(u16 *)((u8 *)r + 0x14) & 0x8000) != 0 && (s->unk_14 & 0x8000) != 0)
            {
                *(u16 *)(p + 0xA) = 0xF0;
                break;
            }
            *(u8 *)(e + 0x72) = *(u8 *)((u8 *)r + 0x24);
            *(u8 *)(e + 0x73) = *(u8 *)((u8 *)r + 0x25);
        }
        v->unk_00 = ((UnkVec *)g->unk_08)->unk_00 + (loc[0] << 16);
        v->unk_04 = ((UnkVec *)g->unk_08)->unk_04 + (loc[1] << 16);
        v->unk_08 = ((UnkVec *)g->unk_08)->unk_08 + (loc[2] << 16);
        func_8004491C((UnkNode *)(p - 0x20), (u32)func_s36_80024798);
        a = __builtin_abs(*(s8 *)(e + 0x72) - *(u8 *)(f + 0x24));
        b = __builtin_abs(*(s8 *)(e + 0x73) - *(u8 *)(f + 0x25));
        if (a < b)
        {
            a = b;
        }
        if (a < 4)
        {
            a = 4;
        }
        *(u16 *)(p + 0x50) = a * 4;
        a = *(s8 *)(e + 0x72) * 0x40 + 0x20;
        b = *(s8 *)(e + 0x73) * 0x40 + 0x20;
        c = *(s16 *)((u8 *)v + 0x6);
        v->unk_0C = ((a - *(s16 *)((u8 *)v + 0x2)) / *(s16 *)(p + 0x50)) << 16;
        v->unk_10 = ((b - c) / *(s16 *)(p + 0x50)) << 16;
        a = (s16)func_800BCB04(*(s8 *)(e + 0x72) * 0x40 & 0xFFC0, *(s8 *)(e + 0x73) * 0x40 & 0xFFC0,
                               *(u16 *)((u8 *)g->unk_08 + 0xA) - 0x30) -
            0xC0;
        v->unk_14 = ((a - *(s16 *)((u8 *)v + 0xA)) / *(s16 *)(p + 0x50)) << 16;
        *(u16 *)(p + 0x52) = 0;
        func_800A56E0(0x300);
        *(u16 *)(p + 0xA) += 1;
        break;
    case 1:
        if (*(s16 *)(p + 0x50) >= 0)
        {
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
        }
        *(u16 *)(p + 0x52) += 1;
        if (*(s16 *)(p + 0x52) >= 8)
        {
            *(u16 *)(p + 0x52) = 4;
        }
        if (*(s16 *)(p + 0x50) <= 0 && *(s16 *)(p + 0x52) == 7)
        {
            *(u16 *)(p + 0x50) = 8;
            *(u16 *)(p + 0xA) += 1;
        }
        break;
    case 2:
        *(u16 *)(p + 0x52) += 1;
        if (*(s16 *)(p + 0x50) == 2 && *(u32 *)(e + 0x60) != 0)
        {
            np = func_8003FD64(0x302, D_80083498);
            if (np != NULL)
            {
                func_8004491C(np, (u32)func_s36_80024C7C);
                np->unk_10 = (u32)func_s36_80024B60;
                q = (u8 *)np + 0x20;
                *(u16 *)(q + 0xC) = *(s8 *)(e + 0x72) * 0x40;
                *(u16 *)(q + 0xE) = *(s8 *)(e + 0x73) * 0x40;
                *(u16 *)(q + 0x10) = *(u16 *)((u8 *)v + 0xA);
                *(u32 *)q = (u32)p;
                *(u16 *)(q + 0x4C) = 0;
            }
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            if (*(u32 *)(e + 0x60) != 0)
            {
                *(u16 *)(p + 0xA) = 0xF0;
            }
            else
            {
                func_80044A50((UnkNode *)(p - 0x20));
                *(u16 *)(p + 0xA) = 0xFF;
            }
        }
        break;
    case 0xF0:
        func_80044A50((UnkNode *)(p - 0x20));
        *(u16 *)(p + 0x50) = 0xA;
        func_800419EC(8, 0x10);
        *(u16 *)(p + 0xA) += 1;
        break;
    case 0xF1:
        func_s36_8002506C(*(u8 **)(e + 0x60), *(s16 *)(p + 0x50));
        if (*(s16 *)(p + 0x50) == 6 && func_8009D218(*(u8 **)(e + 0x60), 4, e) == 0 &&
            *(u8 **)(e + 0x60) != NULL)
        {
            func_800C8900(*(u8 **)(e + 0x60), D_800E3D68 == 0xFF ? 0xFF : 0x10, 4);
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            func_80044A50((UnkNode *)(p - 0x20));
            *(u16 *)(p + 0xA) = 0xFF;
        }
        break;
    case 0xFF:
        if ((*(u32 *)(p + 0x10) & 0x8000) != 0)
        {
            *(u32 *)(p + 0x10) &= ~0x8000;
        }
        else
        {
            *(u16 *)(p + 0x50) = 0xA;
            *(u16 *)(p + 0xA) += 1;
        }
        break;
    case 0x100:
        if (*(s16 *)(p + 0x50) < 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
