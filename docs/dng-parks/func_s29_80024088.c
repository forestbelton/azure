/* func_s29_80024088 -- PARKED at 81 words / 81 words / 3 aligned differences.
   dngfam: 1 member, 81 words, so this park is worth exactly 81 words.

   WHAT IT IS. The +0x10 step of the 0x212 node func_s29_800247B0 spawns (the
   payload is that body's q at n+0x20): bump the frame counter at +0x4, set
   the +0x8 amplitude to the payload's +0xA swing scaled by a triangle in the
   counter -- rising for the first 0x20 frames, falling after -- retire once
   the counter passes 0x40, otherwise ramp the renderable's +0xE byte up over
   the first 0x10 frames, hold it at 0x80 to 0x30 and run it negative after,
   and cycle the +0xC sprite number through 0x7DCF/0x7E00/0x7E01/0x7E02 on
   the counter mod 4.  A leaf: no frame, no saved registers.

   THE RESIDUE IS THREE ROWS AND ONE REGISTER NAME, with the word count and
   the whole instruction multiset already right:

     word 20   mflo $v0         target  mflo $a2
     word 21   lh   $v1, 0x4($a0)       srl  $v0, $a2, 16
     word 22   srl  $v0, $v0, 16       lh   $v1, 0x4($a0)

   i.e. the target keeps the mult's result (the local `t') in $a2 and shifts
   it into $v0, where this body coalesces the two into $v0; and the reload of
   p+0x4 for the retire gate sits one slot earlier here (filling the
   mflo -> srl latency) than in the target (which fills it with the +0x8
   store instead).  Everything before word 20 and after word 23 is identical.

   DIAGNOSIS, and it is the part worth keeping.  The target's allocation is
   w -> $v1, the sign-extended counter -> $a1, `t' -> $a2, the shifted value
   -> $v0.  This body gets w -> $v1, counter -> $a1, t AND the shifted value
   both -> $v0.  For `t' to be pushed out to $a2 the allocator must find $v0,
   $v1, $a0 ($a0 is the live parameter p) and $a1 all unavailable when it
   reaches t, which means t must be assigned AFTER the block-local temps that
   use $v0 -- i.e. t must have LOWER allocno priority than it has here.
   `allocno_compare' is floor_log2(n_refs) * n_refs / live_length:

     t written as ONE expression per arm (`t = (0x40 - x) * w;')
        gives t 3 refs and a range born at the mult -- the target's shape --
        but then reorg steals arm B's single `mult' into the branch delay
        slot, arm A no longer needs its `j', and the body comes out
        80 words / 11 rows.
     t written SPLIT in arm A (`t = 0x40 - x; t = t * w;')
        gives t 5 refs and a range covering arm A's `subu', which keeps the
        `j' and the 81 words -- but also keeps t's priority above the $v0
        temps, so t stays in $v0.

   THE `w' HALF OF THAT CROSS IS NOW CLOSED (dispatcher, 2026-11-25).  The
   header below suggests "lowers w's ... priority"; `w' has one set and two
   references, so the only way to lower it further is to remove it as an
   allocno entirely, and inlining the shift costs four words because the
   `sll 11' is then computed in both arms:

       t 5 refs (split arm A) x `w' a local     81 words /  3 rows   KEPT
       t 3 refs (one expr/arm) x `w' a local    80       / 11        (reproduced
                                                                      exactly)
       t 5 refs x `w' INLINED in both arms      85       / 20
       t 3 refs x `w' INLINED in both arms      85       / 14

   So the full 2x2 is measured and the kept cell is still the best.  The
   remaining half of the header's suggestion -- RAISING THE COUNTER'S priority
   -- cannot be reached by latching `*(s16 *)(p + 0x4)' into a local, because
   the target re-reads it from memory at all nine sites; a latch would change
   every one of them.  So the next attempt should not look for a spelling at
   all: it wants a `-da' `.sched' dump to see why reorg declines the `sll' in
   the three-reference shape.

   (The 80/11 reproduction is also a harness check: anyone re-opening this park
   should get 80 words / 11 rows from the one-expression-per-arm form before
   trusting their own numbers.)

   So the two halves of the fault are coupled through t's reference count and
   NO ONE-AT-A-TIME SPELLING REACHES BOTH.  The missing piece is a spelling
   that gives t three references AND leaves arm A three instructions long, or
   that lowers w's/raises the counter's priority so reorg can take the `sll'
   for the delay slot in the three-reference shape.  (In the 80-word shape the
   registers come out w -> $a1 and counter -> $v1, exactly swapped from the
   target, and that swap is WHY reorg cannot use the `sll': the sll reads the
   register the intervening sign-extension writes.)

   MEASURED TABLE, all with aligndiff, both columns real compiles.  The first
   block is the 81-word family (3 rows, all of them the mflo register and the
   reload slot above); everything in it is FLAT at 3, which is the signature
   of a fault no source spelling in this family can move:

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | KEPT: `w' local, arm A split, `(u32)t >> 16'          |   81  |   3  |
   |   ... t declared u32, no cast on the shift            |   81  |   3  |
   |   ... `t *= w;' for `t = t * w;'                      |   81  |   3  |
   |   ... arm A `t = w * t;'                              |   81  |   3  |
   |   ... `*(u16 *)(p + 0x8)' destination                 |   81  |   3  |
   |   ... `t' declared before `w'                         |   81  |   3  |
   |   ... `(u16)((u32)t >> 16)'                           |   81  |   3  |
   |   ... a separate local for the shifted value          |   81  |   3  |
   |       (tried s32 / u32 / s16 / u16, all 81 / 3)       |   81  |   3  |
   |   ... BOTH arms split (`t = x; t = t * w;')           |   81  |   3  |
   |   ... arm A as `t = 0x40; t = (t - x) * w;'           |   81  |   3  |
   |   ... gate written `> 0x1F'                           |   81  |   3  |
   |   ... the counter hoisted into its own `s16 k'        |   81  |   3  |
   |   ... the shift written `/ 0x10000'                   |   81  |   3  |
   |   ... `if (1)' round the +0x8 store                   |   81  |   3  |
   | arm A NOT split (one expression)                      |   80  |  11  |
   |   ... plus a separate local for the shifted value     |   80  |  11  |
   |   ... plus a separate local for the subtraction       |   80  |  11  |
   |   ... arm B operands swapped                          |   80  |  11  |
   |   ... the shift arithmetic (`t >> 16')                 |   80  |  11  |
   | arm A split, product in a SECOND local                |   80  |  11  |
   | gate polarity inverted (`< 0x20' first)               |   81  |   9  |
   |   (arms laid out in the other order, otherwise right)  |       |      |
   | no `w' local, the `<< 11' inline in both arms          |   85  |  14  |
   | `w' holding only the LOAD, `(w << 11)' in both arms    |   82  |   6  |
   | `w' split into two statements                          |   82  |  13  |
   | the +0x8 store inside BOTH arms, no `t' at all          |   82  |   3  |
   |   (the 3 rows are a DIFFERENT fault -- see below)      |       |      |
   | do { } while (0) round the `w' assignment              |   82  |  19  |
   | do { } while (0) round the +0x8 store                   |   82  |   5  |
   | do { } while (0) round the whole if/else                |   82  |  13  |
   | do { } while (0) round the retire gate                  |   85  |  13  |

   THE 82-WORD SHAPE IS A SEPARATE, FULLY DIAGNOSED FAULT and it is the one
   to read if this is picked up again.  With the +0x8 store written inside
   both arms (no `t'), every register matches the target and the only residue
   is that the target emits

        lh $v1, 0x4($a0)   /   sh $v0, 0x8($a0)

   in that order while this body emits the `sh' first and then needs a `nop'
   for the `lh''s load delay -- one word long, three rows.  The cause is
   PASS ORDER, not aliasing: cross-jumping runs in jump2, AFTER both
   schedulers, so with the store inside the arms the `sh' is in the ARM's
   basic block and the `lh' in the merge block and sched can never order them.
   Making either MEM an array ref is measured FREE here (`((s16 *)p)[2]' for
   the gate, `((s16 *)p)[4]' for the store, and both together: 82 / 3 in all
   five combinations), which rules MEM_IN_STRUCT_P out -- the two MEMs are
   `p + 4' and `p + 8' and memrefs_conflict_p already separates them.  Moving
   the store out of the arms into a local is what puts both in one block, and
   that is the 80/81-word family above.

   ==== THE h229 RESULT, 2026-11-26.  TWO NEW LEVERS TESTED, BOTH NEGATIVE,
   AND ONE OF THEM IS RULED OUT BY ARGUMENT RATHER THAN BY SWEEPING.

   (a) THE DEAD-INITIALISER LEVER IS FLAT HERE.  docs/matching-levers.md's
   "A DEAD INITIALISER MAKES cse KEEP A REG-REG COPY" says a second local is
   worth nothing WITHOUT a dead earlier set, and this park's table already
   has the second local alone ("a separate local for the shifted value", 81/3).
   The missing half has now been measured, both ways round:

   | a separate `s32 s' for the shifted value + dead `s = 0;' first  | 81 | 3 |
   | a separate `s32 s' for the shifted value + dead `t = 0;' first  | 81 | 3 |

   Bit-flat.  That is consistent with the lever's own stated precondition --
   it needs a REG-REG COPY with a CONSUMER between the two assignments, and
   here the second value is produced by an `srl', not by a copy, so
   `make_regs_eqv' is never reached.  DO NOT re-run this.

   (b) THE sched1 LAUNCH-BOOST LEVER CANNOT APPLY TO THE `mflo'.  The
   mechanism closed out on docs/dng-parks/func_s27_8002443C.c the same day is
   `adjust_priority' -> `birthing_insn_p' (sched.c, scratch/gcc-src/
   cdk-gcc-b18): a `(set (reg) ...)' whose dest is live gets LAUNCH_PRIORITY
   and is dragged down to its consumer, but ONLY when `reg_n_sets[dest] == 1'.
   `t' is set in both arms of the gate in EVERY spelling in the table above --
   two sets in the one-expression form, three in the split form -- so
   `reg_n_sets[t]' is never 1 and the `mflo' is never a birthing insn.  The
   boost therefore explains nothing here and is not an axis to sweep.  (This
   is an argument from the compiler source plus the park's own ref counts, not
   a measurement of this body's dumps.)

   So the `mflo' register really is the local-alloc priority question this
   park already diagnosed, and the next move remains the `.lreg'/`.greg'
   reading it asks for -- not another source spelling.

   TWO FACTS FROM THIS BODY THAT DID LAND AND ARE WORTH CARRYING:

   * THE GATE ARMS ARE INVERTED relative to the obvious reading.  Writing
     `if (x < 0x20) rising else falling' lays the arms out the other way:
     20 rows in the 82-word shape, 9 rows in the 81-word shape with
     everything else already right.  The kept form is
     `if (x >= 0x20) falling else rising'.
   * `p[0xE] = p[0x4] * 8;' AND NOT `*(s16 *)(p + 0x4) * 8'.  The target's
     load is `lbu', which is convert.c narrowing the MULT to the byte
     destination through the UNSIGNED short type; the `s16' spelling keeps
     the `lh' and costs 3 words (83/20 against 86/15 in the same column --
     the two spellings were crossed with the gate polarity, and the byte form
     wins in both columns).
   * `u = *(s16 *)(p + 0x4) % 4 << 3;' AND NOT `% 4 * 8'.  Same convert.c
     rule with the opposite sign: the MULT narrows to the `s16' destination
     and emits `sll 16' / `srl 13' where `<< 3' is one `sll 3'.  Worth
     2 words.  (This is the levers file's "the LSHIFT_EXPR arm is guarded on
     TREE_UNSIGNED and MULT_EXPR's is not", confirmed on a third body.)
   * `s32 k' for the camera angle read, NOT `s16'.  `g->unk_C8' is an `s16'
     field; converting it to `s32' is the single `lh' the target has, while
     an `s16' local adds `lhu' + `sll 16' + `sra 16'.  (That one is from
     func_s29_800241CC in the same unit, which landed.)

   DECLARATIONS
   extern u32 D_800814A0;
   END DECLARATIONS

   D_800814A0 comes from common.h and needs no declaration in the unit; the
   line above is only so this file can be compiled on its own.  The body uses
   no other symbol: it is a leaf with no calls.

   ==== THE h286 RESULT, 2026-11-26.  THIS PARK'S DIAGNOSIS IS WRONG AND I
   AM RETRACTING IT.  `mflo $a2' IS NOT AN ALLOCATION OF $a2 TO `t'.  IT IS
   A RELOAD SPILL REGISTER, AND THE 81-WORD FAMILY ABOVE CANNOT EVER EMIT IT.

   mips.md:1043 `mulsi3_internal' constrains operand 0 to "=l", the LO
   register.  When EVERY set of `t' is a MULT, regclass gives `t' the
   preferred class LO_REG, global-alloc hands it the LO hard register itself,
   and reload then needs a general register for the `srl''s operand and takes
   a SPILL one.  Read straight off the `.greg' of the one-expression-per-arm
   body:

       ;; Register dispositions:  ... 84 in 65 ...
       ;; Need 1 reg of class GR_REGS (for insn 72).
       Spilling reg 6.

   65 is LO, 6 is $a2.  The `mflo' is that reload copy, emitted in the MERGE
   block, which is also why arm A needs its `j'.  Second witness: with
   `w = *(s16 *)(p + 0xA) * 0x800' the body spills $a3 instead and prints
   `mflo $a3' -- the register is whatever is free, which is the whole reason
   it is $a2 here.

   SO THE 80-WORD ROW IN THE TABLE ABOVE ALREADY HAS WORDS 20 AND 21 RIGHT.
   Its 11 rows do not include the `mflo' or the `srl'; they are all `w' and
   the counter.  Every 81-word row has them WRONG.  Any spelling that gives
   `t' a non-MULT set -- the split arm A, a subtraction into `t', an
   initialiser -- moves `t' to GR_REGS and loses the spill, so the whole
   81-word block of the table is the wrong family for this residue and its
   flat 3 is not "a fault no source spelling can move".  DO NOT RE-RUN IT.

   THE ONE-EXPRESSION FAMILY, MEASURED TODAY, aligndiff, all real compiles:

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | one expression per arm  (reproduces the row above)     |   80  |  11  |
   |   ... arm A operands swapped, `w * (0x40 - x)'         |   80  |  11  |
   |   ... `w' split into a load then a shift               |   82  |  12  |
   |   ... `w' written `* 0x800' rather than `<< 11'         |   82  |  10  |
   |   ... a third MULT-only set of `t' before the gate      |   80  |  14  |
   | GATE INVERTED, one expression per arm                  |   81  |   9  |

   THE 81 / 9 ROW IS THE BEST BODY THIS PARK HAS EVER HAD on the words that
   matter.  Right in it: `mflo $a2'; `srl $v0, $a2, 16'; `sll $v1, $v1, 11'
   in the bnez's delay slot; `w' in $v1 and the counter in $a1; arm A keeping
   its `j'.  All nine rows are (a) the two arms laid out in the opposite
   order, seven rows, and (b) the merge block emitting the `lh' before the
   `srl', two rows.

   WHY THE ARM ORDER DECIDES THE REGISTERS, end to end, with global.c line
   numbers.  Four steps, each read off a `.greg' of a standalone onefunc
   probe:

   1. set_preference (global.c:1545) on `(set (reg 83) (ashift (reg 91) 11))'
      gives `w' a preference for $v1, because local-alloc put the p+0xA LOAD
      in $v1 and `GET_RTX_FORMAT (ASHIFT)[0] == 'e'' makes set_preference
      take the FIRST OPERAND of a non-copy.  Printed as `;; 83 preferences: 3'.
   2. expand_preferences (global.c:783) merges preferences between an allocno
      that DIES in an insn and the allocno that insn SETS, when the two do not
      conflict.  In the one-expression form `t' is born exactly where `w'
      dies -- arm A's mult -- and global_conflicts processes the REG_DEAD
      notes BEFORE `note_stores (PATTERN (insn), mark_reg_store)', so the two
      do NOT conflict and `t' inherits $v1.
   3. The expand walk is in INSN ORDER.  With the falling arm laid out first
      its mult merges w -> t FIRST; the rising arm's mult then merges
      t -> THE COUNTER, which dies there.  The counter ends up
      `;; 95 preferences: 3'.
   4. The counter is allocated BEFORE `w' -- allocno_compare is
      floor_log2(n_refs) * n_refs / live_length, so 2*4/6 = 1.33 against
      1*3/9 = 0.33 -- takes $v1, and `w' is pushed to $a1.  reorg then cannot
      use `sll $v1, $v1, 11' for the delay slot because the intervening
      sign-extension now writes $v1, arm B's mult takes the slot instead, arm
      A loses its `j', and the body is 80 words.  That is this park's own
      reading of the 80-word shape, now with its cause.

   INVERTING THE GATE REVERSES STEP 3, and that is a measurement, not an
   argument: the rising arm's mult comes first, so the counter merges with
   `t' while `t' still carries only its own $v0 preference -- which prune
   strips, since the counter conflicts with hard $v0 -- and the w -> t merge
   happens afterwards.  `.greg' then prints `83 in 3' and NO preferences line
   for the counter.

   AND IT EXPLAINS THE SPLIT FORM TOO: there `t' is born at arm A's `subu'
   while `w' is still live, so `;; 84 conflicts: ... 83 ...' and
   expand_preferences skips the merge.  That is exactly why the split form
   has the registers right and the mflo wrong, and the one-expression form
   the reverse.  The two halves of the cross this park describes are real;
   its account of WHICH passes they are is not.

   WHAT IS LEFT IS ONE QUESTION, AND IT IS NOT A SPELLING SWEEP.  With the
   target's layout -- falling arm first, which the target's
   `bnez $v0, .Ls29_800240D4' into the rising arm fixes beyond doubt -- the
   w -> t merge is unavoidable UNLESS `w' is LIVE OUT of the falling arm,
   i.e. carries no REG_DEAD note on that mult.  A conflict is the only other
   break, and the merge block holds nothing but `t' and `p'.  So the next
   move is to look for A USE OF THE +0xA SWING AFTER THE GATE that this
   park's reading of the body does not have: any use that makes `w' live into
   the merge block breaks the merge at arm A and, by the same conflict, at the
   merge-block start as well.  I could not find one in the target listing, so
   this is a HYPOTHESIS: either the original reads p+0xA again later, or there
   is a break I have not found.

   THE OTHER TWO ROWS ARE A SCHED HAZARD, NOT ALLOCATION, and they are
   present in BOTH families.  After reload the merge block is six insns --
   mflo, srl, lh, sh, slti, bnez -- and sched2 says

       ;; ready list at T-4: 72 (1) 79 (1)
       ;; blocking insn 79 for 1 cycles, now 72

   79 is the `lh'.  It is queued off the "memory" function unit
   (mips.md:148-158, multiplicity 1) because the `sh' is already scheduled at
   T-3, so the `srl' takes T-4 and the `lh' is pushed to T-5 -- scheduling
   runs backward, so that EMITS IT FIRST.  The target has the `lh' at T-4
   with the `sh' still at T-3, which these six insns in these units cannot
   produce.  So the original's merge block is not this insn set: something
   there differs.  NOT ESTABLISHED, and it is the second open question.

   TWO LEVERS FROM THE BRIEF, MEASURED NEGATIVE HERE.  `* 0x800' rather than
   `<< 11' is 82 / 10, worse in both columns, and it changes the spill
   register.  The ternary direction does not apply: the target holds TWO
   separate mults, one per arm, so a ternary multiplicand would leave one.

   THE BODY BELOW IS UNCHANGED: 81 / 3 is still the fewest rows, and the
   81 / 9 one-expression body is the one to start from, not this one, the
   moment a break for the w -> t merge is found.

   ==== THE h293 RESULT, 2026-11-26.  h286's HYPOTHESIS IS CONFIRMED AS THE
   MECHANISM AND ITS CONJECTURE IS DISPROVEN, AND THE PARK NOW HAS A 2-ROW
   BODY -- the fewest it has ever had.

   THE CONJECTURE FIRST, because it was the named next move.  h286 asked for
   "A USE OF THE +0xA SWING AFTER THE GATE that this park's reading of the
   body does not have: either the original reads p+0xA again later, or there
   is a break I have not found."  The target listing has EXACTLY ONE read of
   p+0xA -- `lh $v1, 0xA($a0)' at 800240A4, line 14 of
   asm/nonmatchings/ovl_dng_s29/func_s29_80024088.s, and no other
   `0xA($a0)' anywhere in the 81 words.  So the first half is DISPROVEN:
   THE ORIGINAL DOES NOT READ THE SWING AGAIN.  Retract it; the proof of the
   merge chain it sits on is untouched and is reproduced below.

   THE MECHANISM HALF IS NOW A MEASUREMENT, NOT A HYPOTHESIS.  One
   post-gate use of `w' -- a store, so that `w' is live out of the falling
   arm -- fixes EVERY register and the ARM ORDER at once:

   | spelling                                              | words | aligned |
   |-------------------------------------------------------|-------|---------|
   | one expression per arm, TARGET gate polarity          |   80  |   11    |
   | GATE INVERTED, one expression per arm (h286's best)   |   81  |    9    |
   | ... + `k' hoisted before the +0x8 store               |   81  |    9    |
   | TARGET polarity + `*(s16 *)(p + 0x10) = w;' after it  |   82  |    2    |
   | ... + `k' hoisted before the +0x8 store               |   82  |    2    |

   The 82 / 2 body has `mflo $a2'; `srl $v0, $a2, 16'; `sll $v1, $v1, 11' in
   the bnez's delay slot; `w' in $v1 and the counter in $a1; the falling arm
   first with its `j'; and NO arm-order rows at all.  Its two rows are the
   probe store itself (`sh $v1, 0x10($a0)', one word) and the merge block's
   `lh'/`srl' order.  So h286's reading of the fault is right in every part
   except where it hoped the free use would be found.

   THE ALLOCATION-PRIORITY HALF IS NOW CLOSED BY ARITHMETIC, which this park
   asked for twice and never computed.  From the `.lreg' of the
   one-expression body (83 = `w', 95 = the sign-extended counter, 84 = `t',
   108 = the merge-block reload, 80 = `p'):

       Register  83 used 3 times across  9 insns     1*3/9  = 0.333
       Register  95 used 4 times across  6 insns     2*4/6  = 1.333
       Register  84 used 3 times across  5 insns     1*3/5  = 0.600
       Register 108 used 5 times across 10 insns     2*5/10 = 1.000
       Register  80 used 18 times across 136 insns   4*18/136 = 0.529
       Register 145 used 5 times across  7 insns     2*5/7  = 1.429
       Register 148 used 3 times across  4 insns     1*3/4  = 0.750
       Register 152 used 6 times across 10 insns     2*6/10 = 1.200

   which reproduces the dump's own order exactly:
   `;; 8 regs to allocate: 145 95 152 108 148 84 80 83' -- the counter is
   SECOND and `w' is LAST of eight.  For `w' to be allocated before the
   counter it needs floor_log2(n_refs)*n_refs/live_length > 1.333: with its
   3 refs that is live_length <= 2, with 4 refs live_length <= 5.  `w' spans
   the whole gate (9 insns), so NO SPELLING CAN FLIP THE ORDER.  Do not
   re-open "lower w's / raise the counter's priority" -- it is arithmetic,
   not a sweep.  (This is the ninth recorded register residue where
   allocno_compare is not the cause.)

   AND THE ARM ORDER IS FORCED, which closes the only other door.  gcc 2.7.2
   has no block reordering: `jump_optimize' does not move basic blocks and
   sched1 reorders only WITHIN a block, so the RTL insn chain order at
   global-alloc time is the source's text order, and the two mults are in
   different blocks.  The target's `slti $v0, $a1, 0x20' / `bnez $v0,
   .Ls29_800240D4' fixes the source as `if (x >= 0x20) falling else rising',
   hence the falling arm's mult is FIRST in insn order, hence
   expand_preferences reaches `84 <- 83' there before it reaches `95 <- 84'
   at the rising mult.  Nothing in the source can separate those two.

   THE RTL HOOKS, read off the `.lreg' of the one-expression body, so the
   next agent can test a break without re-deriving them.  The falling mult
   is insn 56 and the rising mult insn 68, and BOTH are

       (parallel[ (set (reg/v:SI 84) (mult:SI (reg:SI 101) (reg/v:SI 83)))
                  (clobber (reg:SI 64 hi)) (clobber (reg:SI 66 accum)) ])

   -- a PARALLEL, but `single_set' still returns the SET, so
   expand_preferences does NOT skip it.  Its three gates are
   `single_set (insn) != 0', `GET_CODE (SET_DEST (set)) == REG' and
   `reg_allocno[REGNO (SET_DEST (set))] >= 0'; `t' is global (`84 in 65'),
   so all three hold.  Insn 68's notes are
   `REG_DEAD (95)' THEN `REG_DEAD (83)', and the loop walks that list in
   order -- which is exactly why inverting the arms works: with the rising
   mult first, 95 merges with 84 BEFORE 84 has acquired $v1 from 83.  The
   only remaining breaks are (a) 83 not dead at insn 56 (needs the use the
   listing does not have), or (b) CONFLICTP(84,83), which needs a MULT-ONLY
   set of `t' while `w' is still live and therefore an extra `mult' insn:
   measured as `t = x * w;' before the gate at 80 / 14, with `w' pushed to
   $a2 and `mflo $a3'.  A non-MULT set is the already-closed LO_REG trap.

   THE SECOND OPEN QUESTION SURVIVES UNCHANGED.  The merge block's
   `lh'/`srl' order is the same 2 rows in the 82 / 2 body as in the 81 / 9
   one, and hoisting the counter into its own `k' before the +0x8 store is
   BIT-FLAT on it in both (81/9 and 82/2 above).  The 82 / 2 body emits
   `mflo $a2 / sh(probe) / lh $v1, 0x4($a0) / srl $v0, $a2, 16 /
   sh $v0, 0x8($a0)' against the target's `mflo / srl / lh / sh', so with
   the probe word removed it is still `lh' before `srl'.  mips.md:149-160
   gives a load READY-DELAY 3 and a store READY-DELAY 1 on a multiplicity-1
   "memory" unit with ISSUE-DELAY 0 in both, so the blocking is sched.c's
   hazard bookkeeping and not an issue-rate limit -- NOT ESTABLISHED beyond
   that, and the pass I have NOT read is sched.c's `priority' /
   `schedule_block` choice between the two ready insns at T-4.

   SO THE PARK IS TWO INDEPENDENT FAULTS AND BOTH ARE NAMED WITH A TEST.
   (1) a zero-cost use of `w' after the gate -- the listing says there is
   none, so this one probably wants a different reading of the body, not a
   spelling; (2) the merge-block memory order, which is a sched question and
   the only one left that a dump can still answer.  The 82 / 2 body is the
   one to start from for (2), because its arms and registers are already
   right; the 81 / 3 body below is still the fewest WORDS-plus-rows and is
   ==== h362, 2026-11-26.  THE PASS THIS PARK NAMED AS UNREAD IS NOW READ,
   AND THE MERGE-BLOCK ORDER HAS A MECHANISM INSTEAD OF A SWEEP.

   Open question (2) asked for "sched.c's `priority' / `schedule_block'
   choice between the two ready insns at T-4".  Read, in
   scratch/gcc-src/cdk-gcc-b18/sched.c:

   * sched2 schedules a block BACKWARD.  Clock 1 is the block's LAST slot
     and the emitted chain comes out in DECREASING clock order.  Read a
     `.sched2' dump's `T-N' labels that way or every conclusion inverts.
   * `priority' (sched.c:1456) is the distance from the block's START, not
     to its end: max over LOG_LINKS of priority(pred) + insn_cost(pred) - 1,
     floor 1.  The merge block begins at the `mflo' (it is the `j' target
     .Ls29_800240D8), so its priorities are mflo 1, srl 1, sh 1, lh 1,
     slti 2, bnez huge.  THE `srl' AND THE `lh' ARE IN ONE PRIORITY GROUP
     and nothing in the source can separate them: both hang one insn off the
     block head.
   * `schedule_select' (sched.c:2663) walks the ready list in groups of
     equal priority.  Inside a group it FIRST queues every insn with
     `actual_hazard != 0', and only then picks the FIRST of the survivors
     with the largest `potential_hazard'.
   * `potential_hazard' is a per-FUNCTION-UNIT constant, not a per-insn
     cost: every memory insn ties at one big value and every unit-less insn
     (every ALU insn) scores 0.  SO THE `lh' BEATS THE `srl' WHENEVER IT IS
     NOT QUEUED, and the 2 rows are one `actual_hazard' call, not a tie.
   * THE QUEUEING RULE, MEASURED off three `.sched2' dumps of
     func_b31f_8016ECE4 in this same batch and compiler: a candidate LOAD is
     queued for one cycle when a STORE occupies the immediately preceding
     clock; a candidate STORE is never queued; and a LOAD after a LOAD is
     NOT queued either.  This REFINES the existing lever "actual_hazard
     STARVES LOADS BEHIND A RUN OF STORES IN sched1", which says a load can
     never issue after ANY memory insn; read that entry too.

   APPLIED, this predicts the candidate exactly.  The block's clocks come out
   bnez 1, slti 2, sh 3 -- the `sh' is the only insn ready at clock 3,
   because the `lh' is queued to clock 4 by its 2-cycle load cost from the
   `slti' and the `srl' is not ready until the `sh' is placed.  Then at
   clock 4 the `lh' IS QUEUED, because a store sits at clock 3; the `srl'
   takes clock 4 and the `lh' clock 5.  Emission is decreasing clock:
   `mflo / lh / srl / sh'.  That is this park's body, word for word.

   AND IT MAKES THE TARGET'S ORDER UNREACHABLE FROM THIS INSN SET, so what
   is left is a contradiction to break rather than a sweep to run.
   `mflo / srl / lh / sh' needs the `lh' at clock 4 with the `sh' still at
   clock 3 -- a load NOT queued behind a store.  Either the original's merge
   block carries an insn this reduction does not have, or the queueing rule
   has a case I did not isolate.  NOT ESTABLISHED: the asymmetry "queued
   after a store, not after a load" does NOT fall out of mips.md:148-160,
   where every ISSUE-DELAY is 0, so it comes from genattrtab's generated
   blockage function and I have not read that.  That generated function is
   the whole remaining question for fault (2).

   A SMALL CORRECTION TO THIS PARK'S OWN READING OF mips.md.  It says "a load
   READY-DELAY 3 and a store READY-DELAY 1".  3 is the NON-r3000 arm
   (:148-152); :153-157 gives r3000 2, and 2 is the cost the `.sched2' dumps
   actually show (a load's consumer at clock C puts the load in the queue for
   clock C+2).  The conclusion the park drew from it -- that this is hazard
   bookkeeping and not an issue-rate limit -- is right and is now proved.

   NO NEW SPELLINGS WERE MEASURED on this body: the register half is closed
   by this park's own arithmetic and the schedule half is closed by the rule
   above, so a cell sweep had nothing to vary.  The 81 / 3 below was
   re-confirmed in the unit copy: ovlverify over all 13 defined bodies of
   ovl_dng_s29, 0 differing outside this one, and the changed-row set
   against committed csrc/ empty.

   ==== h320, 2026-11-27.  ***CLOSED AT 81 / 81 / 0.***  THE SECOND OPEN
   QUESTION WAS THE WHOLE PARK, AND ITS ANSWER IS NOT A SPELLING OF THE
   MERGE BLOCK -- IT IS MOVING THE SHIFT OUT OF IT.

   THE BODY THAT MATCHES.  One change from h362's 80 / 11 one-expression
   body: the `>> 16' goes INSIDE BOTH ARMS.

       if (*(s16 *)(p + 0x4) >= 0x20)
           t = (u32)((0x40 - *(s16 *)(p + 0x4)) * w) >> 16;
       else
           t = (u32)(*(s16 *)(p + 0x4) * w) >> 16;
       *(s16 *)(p + 0x8) = t;

   81 words, 0 aligned differences, 0/0/0/0 partition.  Gate: ovlverify over
   all 13 defined bodies of ovl_dng_s29 (describe_stubs reports none, so
   nothing is subtracted), 13 names and 13 rows, func_s29_80024088 IS in the
   named set, every row 0 differing and every word count plausible; the
   changed-row set against committed csrc/ is EMPTY over the 12 shared
   bodies.  dngland --dry-run in the real csrc/: `OK ... 0 differing', 12
   others re-verified 0 failing, 0 new declarations.  Nothing was written to
   csrc/.

   WHICH WORDS MOVED, AND WITH WHAT.  Exactly the three the park had left:
   word 20 `mflo $v0' -> `mflo $a2' and the `srl'/`lh' pair at 21-22.  The
   `mflo' half is h286's LO_REG reload spill and came free with h362's
   one-expression arms; the `srl'/`lh' half is this change.

   THE MECHANISM, and it is derived from sched.c rather than swept.

   (1) THE QUEUEING RULE IS NOT ABOUT THE PREDECESSOR'S KIND.  h362 recorded
   "a candidate LOAD is queued for one cycle when a STORE occupies the
   immediately preceding clock; a LOAD after a LOAD is NOT queued either".
   RETRACT THE SECOND HALF AND THE EXPLANATION OF THE FIRST; the measured
   one-cycle block stands.  From sched.c:1231-1290 (`schedule_unit' and
   `actual_hazard_this_instance'):

       schedule_unit:  unit_tick[u] = clock + function_units[u].max_blockage
       actual_hazard:  if (tick - clock > cost)
                          tick += MAX_BLOCKAGE_COST (blockage_range (u, insn))
                                  - function_units[u].max_blockage

   `blockage_range' takes ONE insn and it is the CANDIDATE, so the whole cost
   collapses to

       cost = (clock of the last memory insn) + (candidate's own ready delay)
              - (candidate's clock),    floored at 0

   with the ready delays from mips.md:148-160 -- load 2 on r3000, store 1,
   xfer 2 -- and `max_blockage' 3, which is the NON-r3000 load entry and is
   why the first `if' is ever entered at all.  So the identity of the
   previous memory insn is irrelevant; only the GAP is.  A LOAD is queued
   exactly when it sits ONE clock after any memory insn, load or store.  A
   STORE is never queued because its own ready delay is 1 and the gap is
   always at least 1 -- which is the park's measured asymmetry, now with its
   cause, and it is a property of the CANDIDATE, not of what came before.

   Checked against the dumps: `.sched2' of the 80-word body blocks the `lh'
   for 1 cycle at T-4 (store at clock 3, 3 + 2 - 4 = 1) and does NOT block
   it at T-5 (3 + 2 - 5 = 0, and the `srl' at clock 4 is not a memory insn
   so it never touches unit_tick).  Both lines are printed.

   (2) THE 6-INSN MERGE BLOCK CANNOT EMIT THE TARGET'S ORDER, which closes
   h362's "either the original's merge block carries an insn this reduction
   does not have, or the queueing rule has a case I did not isolate" -- the
   second half is now ruled out, the first is now proved.  In the
   one-expression family the merge block is SIX insns, the `mflo' among them
   as a reload copy (`.sched2' prints `insn[255]: priority = 1', and 1 not 2
   is itself the proof that `mflo' is type `hilo' on imuldiv at ready-delay
   1, not a memory insn).  Backward, the clocks are forced: bnez 1, slti 2,
   sh 3; the `lh' cannot issue before clock 4 (its consumer the slti is at
   2, load delay 2) and at clock 4 it is queued by the rule above; the `srl'
   becomes ready at clock 4 because its consumer the `sh' is at 3 and a
   shift's `insn_cost' is 1.  **THE SHIFT ALWAYS TAKES THE SLOT THE LOAD
   NEEDS.**  For `mflo / srl / lh / sh' the `lh' must sit at clock 5 with
   clock 4 EMPTY, and clock 4 can only be empty if nothing is ready there.

   (3) CONFIRMED BY CONSTRUCTION BEFORE IT WAS BELIEVED.  Adding one ALU
   insn between the shift and the store -- `*(s16 *)(p + 0x8) =
   ((u32)t >> 16) + 1;', a probe, not a candidate -- makes the merge block
   seven insns and total time 7, and the emitted order becomes
   `mflo / srl / lh / addu / sh': the target's first three words, with the
   probe's `addu' at clock 4.  `.sched2' shows the predicted trace
   (T-7 mflo, T-6 srl, T-5 lh unblocked, T-4 addu, T-3 sh).  That is the
   mechanism verified, and it also says the 7-insn shape CANNOT be the
   original, because emission is strictly decreasing clock and the clock-4
   insn always lands between the `lh' and the `sh', where the target has
   nothing.

   (4) SO THE SHIFT MUST LEAVE THE BLOCK, and then it comes BACK IN behind
   the scheduler's back.  With the `>> 16' inside both arms, each arm ends
   `mult / mflo / srl' and the merge block sched2 sees is only
   `lh / sh / slti / bnez'; CROSS-JUMPING IN jump2 -- which runs AFTER both
   schedulers, the same pass that was already putting this park's `mflo' at
   the merge label -- then merges the two arms' common `mflo'/`srl' tail
   into the merge block, ahead of the `lh'.  The `lh' is still queued one
   cycle behind the `sh', so clock 4 is empty and it is emitted BEFORE the
   `sh' rather than before the `srl'.  Result: `mflo / srl / lh / sh', and
   the arms keep arm A's `j' and the 81st word.

   WHAT THIS RETRACTS FROM THIS PARK'S OWN TABLE.  "a separate local for the
   shifted value (81 / 3)" and the whole flat-at-3 block are NOT the same
   cell as this one and the park's reading of them as "a fault no source
   spelling in this family can move" was right about the FAMILY and wrong
   about the body: the family was the one where the shift stays in the merge
   block.  Nothing in the measured table is withdrawn -- every figure in it
   reproduced today, including the 81 / 3 and the 80 / 11 harness check.

   WHAT WAS NOT ESTABLISHED.  I did not read genattrtab's generated
   `blockage_range' function; the arithmetic above is read off sched.c plus
   mips.md's ready delays and CHECKED against every `blocking insn' and
   non-blocking line in two `.sched2' dumps of this function, which is
   agreement, not derivation of the generated code.  I also did not price
   the closed body against any other member: dngfam says 1 member.

   what was parked, now matched. */
void func_s29_80024088(u8 *p, UnkVec *b, u8 *c)
{
    s32 w;
    s32 t;

    *(s16 *)(*(u8 **)p + 0x14) = *(u16 *)(*(u8 **)p + 0x14) + 1;
    *(s16 *)(p + 0x4) = *(u16 *)(p + 0x4) + 1;
    w = *(s16 *)(p + 0xA) << 11;
    if (*(s16 *)(p + 0x4) >= 0x20)
    {
        t = (u32)((0x40 - *(s16 *)(p + 0x4)) * w) >> 16;
    }
    else
    {
        t = (u32)(*(s16 *)(p + 0x4) * w) >> 16;
    }
    *(s16 *)(p + 0x8) = t;
    if (*(s16 *)(p + 0x4) >= 0x40)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        return;
    }
    if (*(s16 *)(p + 0x4) < 0x10)
    {
        p[0xE] = p[0x4] * 8;
    }
    else if (*(s16 *)(p + 0x4) < 0x30)
    {
        p[0xE] = 0x80;
    }
    else
    {
        p[0xE] = -0x80 - (*(s16 *)(p + 0x4) - 0x30) * 8;
    }
    switch (*(s16 *)(p + 0x4) % 4)
    {
    case 0:
        *(s16 *)(p + 0xC) = 0x7DCF;
        break;
    case 1:
        *(s16 *)(p + 0xC) = 0x7E00;
        break;
    case 2:
        *(s16 *)(p + 0xC) = 0x7E01;
        break;
    case 3:
        *(s16 *)(p + 0xC) = 0x7E02;
        break;
    }
}
