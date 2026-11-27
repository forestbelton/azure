/* PARK: func_b31f_8016FCE4 (ovl_dng_b31f) -- 332 words / 332 words /
   3 ALIGNED DIFFERENCES.  Agent h186, batch 35; agent h230, 2026-11-26.
   One-member family.  OWNS NO JUMP TABLE.

   THE WORD COUNT IS EXACT AND THE ONLY RESIDUE IS ONE REGISTER, three rows:

     173 8016FF98   lh a0,42(s2)   against  lh $v1, 0x2A($s2)
     179 8016FFB0   subu s0,a0,v0  against  subu $s0, $v1, $v0
     182 8016FFBC   addu s0,a0,v0  against  addu $s0, $v1, $v0

   The loop's heading value lands in $a0 where the target has $v1.  Nothing
   else in 332 words differs.

   h230: THE CAUSE IS NOW MEASURED END TO END, AND IT IS A CONFLICT, NOT A
   PREFERENCE-BREAK. Four facts, each read off a `-da' dump of a standalone
   onefunc probe (0.1 s a candidate):

   1. `e' is allocno 86 (`;; 86 conflicts: 80 82 83 86 89 90 98 380 2 29'
      plus `;; 86 preferences: 4'), and it is the FIRST allocno allocated
      (`;; 23 regs to allocate: 86 134 ...'), so allocation ORDER and
      priority are not levers -- nothing else can take $a0 first.
   2. THE $a0 PREFERENCE IS SEEDED BY LOCAL-ALLOC, NOT BY GLOBAL. `.lreg'
      says `;; Register 273 in 4': 273 is the `sll' temp of `(s16)s', tied
      to the hard $a0 of `(set (reg:SI 4 a0) (ashiftrt (reg 273) 16))' by
      combine_regs. global.c:1545 `set_preference' then runs on
      `(set (reg 273) (ashift (reg 92) 16))', and because
      `GET_RTX_FORMAT(code)[0] == 'e'' it takes the FIRST OPERAND of the
      expression (`src = XEXP (src, 0)', copy = 0), so `s' (allocno 92) gets
      hard_reg_preferences bit 4 from a reg whose hard number comes out of
      `reg_renumber' -- i.e. out of local-alloc's result.
   3. global.c:783 `expand_preferences' then copies it to `e', because `e'
      dies in the insn that sets `s' (insns 517 and 536,
      `REG_DEAD (reg/v:SI 86)') and the two do not conflict.
      global.c:836 `prune_preferences' strips bit 4 from `s' (it crosses a
      call, so $a0 is in its conflicts) and KEEPS it on `e' (which crosses
      none). global.c:1038 then overrides the scan's $v1 with $a0.
   4. SO EVERY SPELLING OF THE ARGUMENT RE-SEEDS IT. The target's own
      listing has `sll $a0, $s0, 16 / sra $a0, $a0, 16' at 8016FFC0, so the
      $a0-tied shift temp exists in the ORIGINAL too and `s' has the
      preference there as well. The park's "WHAT I WOULD TRY NEXT -- break
      `s's $a0 preference" axis is therefore CLOSED: the seed is the
      instruction stream, which is already byte-correct.

   AND THE `regs_someone_prefers' ROUTE IS CLOSED BY SOURCE. It would let a
   conflicting allocno's preference push $a0 out of `used' in pass 0, but
   prune_preferences does `AND_COMPL (temp, hard_reg_full_preferences
   [allocno])' when the other allocno's size is <= this one's -- and `e'
   prefers $a0 itself, at the same size, so $a0 can never enter
   regs_someone_prefers[86].

   WHAT IS LEFT IS THE ONE THING THE LANDED TWIN HAS: a hard-register
   CONFLICT with $a0, which makes prune_preferences delete the preference
   outright. Measured on the twin func_b31f_8016BF74 (landed, 457 words, 0
   differing) by compiling it standalone: it emits `lh $3, 42($18)' -- $v1,
   our target -- and its heading allocno reads
   `;; 87 conflicts: 80 82 83 87 91 92 101 499 2 4 5 29' WITH NO
   PREFERENCES LINE AT ALL. The twin gets 4 and 5 into that list because its
   `e' is shared with TWO pre-loop actor lookups whose ranges are live while
   $a0/$a1 are being loaded. The twin also PAYS a `move $3,$2' for that
   sharing (visible in its own compile) and its target has that word; this
   body's target has none, which is why the park's e2-sharing row is 333.

   h230's NEW LEVER, AND IT IS THE FIRST THING THAT HAS EVER MOVED THESE
   THREE ROWS: share `e' with `t' -- the `*(u8 **)(e2 - 0x14)' pointer in the
   0x400 arm, which is live across func_800A0818's argument setup.

       spelling                                            words | aligned
       the body below (separate `e', `e2', `t')              332  |   3
       `e' used for `t': e = (s32)*(u8 **)(e2 - 0x14), then
         *(u8 *)(e + 0x24) / *(u8 *)(e + 0x25) as the args   332  |   5
       `e' used for the 5th argument, (u16 *)e               331  |   7

   THE t-SHARING ROW IS WORTH READING EVEN THOUGH 5 > 3. All three heading
   rows are GONE -- `lh $v1, 0x2A($s2)', `subu $s0, $v1, $v0' and
   `addu $s0, $v1, $v0' all match -- and `;; 86 conflicts: ... 2 4 5 6 29'
   with NO preferences line confirms the mechanism transferred. The five rows
   it leaves are all one register, in the arm:

     -        47 8016FDA0                       lbu $a0, 0x24($s3)
     R   47   48 lw v1,-20(v0)                  lw $v0, -0x14($v0)
     +   48      lbu a0,36(s3)
     R   50   50 lbu a2,36(v1)                  lbu $a2, 0x24($v0)
     R   51   51 lbu a3,37(v1)                  lbu $a3, 0x25($v0)

   i.e. the target wants `t' in $v0 (reusing the dying call result) while the
   merged allocno has to be $v1 for the loop. ONE allocno cannot be both, so
   `t' is not the final partner -- but a partner that conflicts with $a0 and
   whose own range the target ALSO holds in $v1 would land this body.

   SO THE NEXT MOVE IS A PARTNER SEARCH WITH A STATED TEST, not a spelling
   sweep: a local whose live range (a) overlaps some call's argument setup,
   so $a0 enters hard_reg_conflicts, and (b) is held in $v1 in the target
   listing. I read the target listing for $v1 and the only pre-loop locals
   there are `v' (`lw $v1, 0x1C($s2)', which does NOT overlap an argument
   setup -- hence the park's 7 rows) and `k' (`lbu $v1, 0x45($s2)' ...
   `addu $a0, $v1, $a0', which DOES, and is the park's 331/35 row). Neither
   works as written, which leaves the possibility that the original carries a
   local this body does not have.

   WHAT IT DOES: the bank's walk step -- a 332-word REDUCTION of the landed
   func_b31f_8016BF74 in this same file (457 words; READ THAT COMMENT AND
   THROUGH IT func_b25_801726EC'S AND THE RESIDENT func_800D92C0'S).  The
   deltas, all read off this listing:
   1. the opening gate reads the SCALAR D_80083462 twice (one `lhu', the
      0x4000 and 0x2000 tests off the same register), not
      `g = (u8 *)&D_80083460' with +0x2 -- while the TAIL still needs the
      pointer local `g2' for D_80083460 + 0x8;
   2. the first gate's failure is a bare func_800A9A0C(d) + return, with
      none of 8016BF74's d[0x12] / func_b31f_8016C720 interrogation and no
      `*(u8 **)(g + 0xC) == d' arm;
   3. the second top-level arm is NOT 8016BF74's p[0xB2] test: this listing
      goes straight from the 0x410 gate to `(*(u16 *)(d + 0x46) & 0x8000)
      == 0' and has NO `j = *(s8 *)(c + 0x26)' / D_800E2970 arm at all --
      that is 125 of the 125 missing words;
   4. func_8009A66C at both sites, as in 8016BF74;
   5. the ELSE arm of state 3 adds `*(u16 *)(d + 0x46) &= 0x7FFF' before
      `p[0x9C] = c[0x26]'.
   Everything else is 8016BF74's text, including its `cc2' do-while(0)
   reference bump, `tb' for D_8006CCD8 with `*(u8 *)(kk + (s32)tb)' index
   first, `s32 i', D_8006CD00[i] inline with no `tbl' local, and
   `i = (s16)func_800BCB04(...)'.

   TWO FIXES THIS BODY NEEDED OVER THE TWIN'S TEXT, both measured:
   | spelling                                            | words | aligned |
   | the func_800A02AC result in its OWN `e2' local      |  332  |    3    |
   | that result reusing `t' (t = ...; t = *(u8 **)(t-0x14)) | 332 |   5    |
   | that result SHARING `e' with the loop heading       |  333  |    7    |
   The twin shares `e' between the actor lookups and the loop heading; here
   that costs a word (`move v1,v0') because this body has only ONE pre-loop
   lookup, so the shared local is long-lived where the target's is not.

   EVERY CANDIDATE PARTNER TRIED BY h186 (and none reaches 0):
   | the heading value shares...                         | words | aligned |
   | its own `e' local (as written below)                |  332  |    3    |
   | `cc2'                                               |  332  |    5    |
   | `v'                                                 |  332  |    7    |
   | `e2' (the func_800A02AC result)                     |  333  |    7    |
   | `y'                                                 |  332  |   11    |
   | `m'                                                 |  333  |   12    |
   | `x'                                                 |  331  |   14    |
   | `kk'                                                |  333  |   18    |
   | `k'                                                 |  331  |   35    |
   | `s' itself (s = load; s = s -/+ tbl[i])             |  332  |    3    |
   | `f' (the s16 flag)                                  |  329  |  128    |
   | `t' (h230)                                          |  332  |    5    |
   | the 5th argument pointer (h230)                     |  331  |    7    |
   And off the SET/shape side, all still 3: `u32 e' (3), `s16 e' (333/12),
   the gate inverted with the arms swapped (4), `s16 s' with no (s16) cast
   at the func_8009A66C call (3), the ternary form (3), `e' moved to any of
   eight declaration positions (3, 3, 3, 3, 3, 3, 3, 3 -- FLAT, so
   allocation priority is ruled out, which fact 1 above now explains: `e' is
   allocated first in every variant), the heading read inline in both arms
   (334/7), an explicit `s16 *tbl' local (333/22), a do { } while (0) round
   the heading read (333/9), and `&& e == e' after the call (3).

   NOT WORTH RE-RUNNING: the permuter. h186 put it next, but the residue is
   which hard register an existing pseudo gets, decided by a preference
   seeded in local-alloc off a byte-correct instruction stream; a spelling
   search cannot address it (and a 376,000-candidate run on exactly this
   shape moved nothing elsewhere in the project).

   DECLARATIONS
   extern u16 D_80083462;
   extern u8 D_80082E80[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s16 D_8006CD00[];
   extern u16 D_80082EA4;
   extern u8 *func_800A02AC(u8 *p, u16 x, u16 y);
   u8 *func_800A04F0_r(u8 *p, s32 x, s32 y, s16 dir) __asm__("func_800A04F0");
   s32 func_800A19E4(s32 a, u8 *b, s16 c, s16 d, u8 *out);
   s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
   s32 func_8009A66C(u32 f, u8 *c, u8 *d, s16 y);
   s16 func_8009FD7C(s16 x1, s16 y1, s16 x2, s16 y2);
   s32 func_800A0E6C(u8 *b, s16 f, u8 *c, u8 *d);
   void func_8009A3D0(s32 x, s32 y, s32 f);
   void func_8009A21C(s32 a, s32 b, s32 c);
   s32 func_8009A180(u8 *a, u8 *b);
   void func_800A9A0C(u8 *);
   u16 func_800A6D30(void);
   s32 func_800BCB04(s32, s32, s16);
   END DECLARATIONS

   ==== THE h286 RESULT, 2026-11-26.  THE SEARCH IS TWO-SIDED, NOT ONE, AND
   h230 CLOSED ONLY ONE SIDE OF IT.  `e' DOES NOT NEED $a0 TAKEN AWAY; IT
   NEEDS $v1 ADDED.

   find_reg's PREFERENCE LOOP (global.c, the block after the two-pass scan,
   `AND_COMPL_HARD_REG_SET (hard_reg_preferences[allocno], used)' onward)
   walks `i' from 0 UPWARD over the hard registers and `break's on the FIRST
   preferred one that fits the class.  $v1 is 3 and $a0 is 4.  So an allocno
   that prefers BOTH takes $v1, with no conflict needed anywhere.  h230's
   axis -- make hard $a0 a conflict of `e' so prune_preferences deletes the
   preference -- is one way to the same place, but it is not the only way,
   and it is the harder one.

   Two more facts from the same function, worth having when reading h230's
   fact 4 and the `regs_someone_prefers' paragraph:

   * THE SCAN'S $v1 IS NOT FREE CHOICE.  find_reg's pass 0 does
     `IOR_COMPL_HARD_REG_SET (used, regs_used_so_far)' -- "we never allocate
     a register for the first time in pass 0" -- so the $v1 the scan reaches
     before the preference overrides it is $v1 only because a LOCAL already
     holds it.  Pass 1 never runs, because pass 0 succeeds.
   * WHICH IS ALSO WHY THE OVERRIDE STICKS.  The `AND_COMPL' above runs
     against pass-0's `used', which carries `regs_someone_prefers[86]' --
     and h230 showed $a0 can never enter that set -- while $a0 is not a
     conflict either.  Nothing in find_reg removes it.

   HOW A $v1 PREFERENCE WOULD BE SEEDED, and why the two obvious spellings
   cannot do it.  set_preference (global.c:1545) takes XEXP (src, 0) of a
   non-copy, so the seed has to be an insn `(set (reg already in $v1) (op e
   ...))' or `(set e (op (reg already in $v1) ...))'.  Neither exists today:

   * `e''s only SET is `lh $v1, 0x2A($s2)', i.e.
     `(set e (sign_extend (mem ...)))'.  XEXP (src, 0) is the MEM, not a REG,
     so set_preference returns and `e' has NO OWN PREFERENCE AT ALL.  Every
     bit in `;; 86 preferences: 4' is inherited.
   * `e''s only USES are the two arms, whose dest is `s' -- a global in $s0,
     because it crosses func_8009A66C -- so there is no hard register on that
     side to seed from.

   NEW MEASURED ROW, and it turns one of h230's unexamined spellings into a
   result rather than a guess:

       spelling                                            words | aligned
       `s = D_8006CD00[i] + e' in the plus arm               332  |   3

   FLAT, and the `.greg' says why: the table value is in $v0 (target
   8016FFA8 `lh $v0, 0x0($s1)'), so the swap seeds `s' with $v0 and
   `;; 92 conflicts: 80 82 83 89 90 92 98 380 2 4 5 6 7 29' already holds
   $v0, so prune_preferences strips it before expand_preferences can carry it
   to `e'.  The swap does change word 182 to `addu $s0, $v0, $a0', so it is
   not a no-op in the output, only in the count.  THE MINUS ARM CANNOT BE
   SWAPPED, so this closes the operand-order axis.

   AND A THIRD AXIS h230 DID NOT NAME.  expand_preferences merges only when
   the two allocnos DO NOT CONFLICT.  `e' dies in the insn that sets `s', so
   CONFLICTP (86, 92) stops the inheritance outright -- no partner, no $v1
   seed, nothing else needed.  That wants `e' LIVE PAST the arms' add and
   sub.  I found no free use of d+0x2A after them (the success path WRITES
   it, it does not read `e'), so this is recorded as an axis with a stated
   test, not as a result.

   WHY TO TAKE THE CHAIN SERIOUSLY RATHER THAN AS A CURIOSITY: the same two
   global.c functions, in the same order, were traced end to end on
   docs/dng-parks/func_s29_80024088.c the same day, and there inverting the
   insn order of the two arms DOES break the merge and fix both registers --
   measured, in the `.greg', not argued.  Read that park's h286 section for
   the worked shape; the difference here is that b31f's `e' dies in BOTH
   arms, so arm order buys nothing and only a conflict or a rival preference
   will do.

   SO THE NEXT MOVE IS A LISTING READ, NOT A SWEEP: find every LOCAL the
   target holds in $v1 inside the loop body, and ask whether any spelling can
   put one of them either side of an insn that also mentions `e'.  3 beats 4
   in find_reg's loop, so one seed is the whole fix.

   ==== THE h293 RESULT, 2026-11-26.  THE LISTING READ IS DONE AND THE $v1
   SEED IS CLOSED -- AND IT DOES NOT MATTER, BECAUSE THE RESIDUE IS NOW
   MEASURED AT ONE WORD WITH ALL THREE ROWS GONE.

   FIRST, A RETRACTION.  h286's account of why `s = D_8006CD00[i] + e' is
   flat has the pass order backwards.  global_alloc runs expand_preferences
   at global.c:523 and prune_preferences at global.c:548 -- EXPAND FIRST --
   so the $v0 preference the swap seeds on `s' IS carried to `e' before
   anything is pruned.  What kills it is on `e''s own side:
   `;; 86 conflicts: 80 82 83 86 89 90 98 380 2 29' holds hard 2 ($v0),
   because the two locals in `e''s range (the p+0x98 test value and the
   table value) are both in $v0, so prune strips $v0 from `e'.  The
   CONCLUSION stands -- the operand-order axis is closed -- and the swap is
   re-measured today at 332 / 3, changing word 182 to `addu $s0, $v0, $a0'
   exactly as h286 recorded.  Only the proof changes.  The same correction
   applies anywhere this park reasons "prune strips it before expand can
   carry it": prune cannot, it runs 25 lines later.

   THE $v1-SEED AXIS IS CLOSED BY THE LISTING.  set_preference only fires on
   a register LOCAL-ALLOC has renumbered (global.c:1582 `reg_renumber'), so a
   seed needs an insn that mentions `e' or `s' and a block-local pseudo that
   landed in $v1.  `e''s whole live range is four insns -- 8016FF94
   `lhu $v0, 0x98($s5)', 8016FF98 `lh $v1, 0x2A($s2)', the `andi'/`beqz',
   and each arm's `lh $v0, 0x0($s1)' + `subu'/`addu' -- and the target holds
   BOTH locals in it in $v0.  Every value the target puts in $v1 inside the
   loop body is AFTER `jal func_8009A66C', which `e' does not cross:
   `lbu $v1, 0x24($s3)' (8016FFFC), `lbu $v1, 0x25($s3)' (80170010),
   `lw $v1, 0x1C($s2)' (80170024), `addu/lbu $v1' (80170060/64),
   `lbu $v1, 0x0($a0)' (80170084), `lhu $v1, %lo(D_80082EA4)' (801700C4).
   And h230's conflict axis cannot be reached from local-alloc either:
   find_free_reg walks the class from 0 upward, $v0 is free first in every
   block of `e''s range, so no local-allocated pseudo ever lands in $a0
   there.  That is why the twin has to SHARE `e' with a long-lived local --
   and pays the `move $3,$2' this target does not have.

   THE THIRD AXIS IS THE RIGHT ONE, AND IT NEEDS LESS THAN A CONFLICT.
   expand_preferences (global.c:795-800) skips an insn unless
   `single_set (insn)' is non-nil AND `GET_CODE (SET_DEST (set)) == REG' AND
   `reg_allocno[REGNO (SET_DEST (set))] >= 0'.  So `e' does not have to be
   live past the arms and does not have to conflict with `s': it only has to
   DIE IN AN INSN WHOSE DESTINATION IS NOT A REG.  A store qualifies.

   MEASURED, aligndiff, standalone onefunc copy (baseline re-confirmed at
   332 / 3 first):

   | spelling                                              | words | aligned |
   |-------------------------------------------------------|-------|---------|
   | the body below                                        |  332  |    3    |
   | `s = D_8006CD00[i] + e' in the plus arm (h286, again) |  332  |    3    |
   | + `*(s16 *)(d + 0x88) = e;' after the arms            |  333  |    4    |

   THE 333 / 4 ROW IS THE FIRST BODY THIS PARK HAS EVER HAD WITH ALL THREE
   HEADING ROWS RIGHT.  `lh $v1, 0x2A($s2)', `subu $s0, $v1, $v0' and
   `addu $s0, $v1, $v0' all match, and the probe's own extra instruction
   prints `sh $v1, 0x88($s2)' -- `e' IS IN $v1.  The four rows are that one
   extra word plus the three branch displacements it shifts (8016FD4C,
   8016FEC0, 80170104).  So the whole residue of this park is ONE WORD.

   AND THE MECHANISM EXPLAINS WHY $v1 AND NOT SOMETHING ELSE, so the next
   agent does not have to re-derive it.  With no preference left, `e' is
   still allocated FIRST (`;; 23 regs to allocate: 86 134 ...') and
   find_reg's pass-0 scan walks hard registers from 0 upward over
   `used' = conflicts U fixed U ~GENERAL_REGS U ~regs_used_so_far U
   regs_someone_prefers[86].  $zero and $at are fixed, $v0 is a conflict,
   $v1 is neither and local-alloc has already used it -- so $v1 is the first
   fit.  regs_someone_prefers[86] is EMPTY, because every allocno `e'
   conflicts with (80 82 83 89 90 98 380) is a call-crossing $s-register
   global with no preferences line of its own.

   SO THE PARK'S QUESTION IS NOW ONE WORD, NOT THREE ROWS: a use of `e'
   after the arms, in an insn whose destination is not a register, at zero
   cost.  I read the loop body of the target listing for exactly that and
   there is none -- the only `sh' before the call is absent, the success
   path's `sh $s0, 0x2A($s2)' (8016FFF8) stores `s', and 80170050's
   `lhu $a0, 0x2A($s2)' is a RELOAD of what was just stored, not `e'.  So
   either the original's loop body carries a statement this reduction does
   not have, or the break is on the `s' side after all -- and h230 closed
   that one from the instruction stream.  NOT ESTABLISHED: I have not read a
   `.lreg' of the TWIN to see whether its shared-`e' shape is the only thing
   that ever produced `lh $v1' here, and I have not priced a DImode
   conflicting allocno, which is the one way global.c:869 lets $a0 into
   `regs_someone_prefers' (the `allocno_size[j] <= allocno_size[allocno]'
   guard is skipped when j is wider).  Both are long shots; the one-word
   ==== h362, 2026-11-26.  THE $a0 PREFERENCE IS NOW PROVED INSN BY INSN,
   AND ITS CAUSE HAS A NAME: `e' HOLDS A PREFERENCE IT INHERITED FROM A
   REGISTER ITS DONOR IS FORBIDDEN TO USE.

   Read off the `.greg' and `.lreg' of a standalone onefunc copy of the body
   below, baseline re-confirmed at 332 / 3 first, then the same 3 rows
   re-confirmed in the unit copy:

   * `;; 86 preferences: 4' -- `e' prefers hard register 4, $a0 -- and
     `;; 23 regs to allocate: 86 134 ...' allocates it FIRST, so find_reg
     honours that preference before any other allocno has run.
   * `e' (86) HAS EXACTLY ONE POSSIBLE DONOR.  Its defining insn is
     insn 495, `(set (reg/v:SI 86) (sign_extend:SI (mem:HI (plus:SI
     (reg/v:SI 83) (const_int 42)))))', and it carries NO REG_DEAD NOTES AT
     ALL.  The only insns in the function with a `REG_DEAD (reg/v:SI 86)' are
     the two arms: insn 517 `(set (reg/v:SI 92) (minus:SI (reg/v:SI 86)
     (reg:SI 261)))' and insn 536 `(set (reg/v:SI 92) (plus:SI (reg/v:SI 86)
     (reg:SI 269)))'.  261 and 269 are local-alloc pseudos with
     `reg_allocno < 0', so expand_preferences skips them by its third gate.
     So the $a0 on `e' can only have come from `s' (92).
   * `expand_preferences' (global.c:523) MERGES BOTH WAYS -- it IORs a1's
     sets into a2 AND a2's into a1, for hard_reg_preferences,
     hard_reg_copy_preferences and hard_reg_full_preferences alike.  So
     `s's $a0 lands on `e'.
   * `prune_preferences' (global.c:548) then runs
     `if (allocno_calls_crossed[allocno] == 0) IOR fixed_reg_set; else IOR
     call_used_reg_set' and AND_COMPLs that out of all three sets.  `s'
     CROSSES THE CALL, so every call-used register, $a0 among them, is
     stripped from `s'.  `e' crosses nothing, so $a0 SURVIVES ON `e'.

   THAT IS WHY `.greg' LOOKS LIKE `s' HAS NOTHING TO DONATE: allocno 92
   prints no `preferences' line at all, because its whole set was pruned
   AFTER it had already been copied onto 86.  A `.greg' shows the result of
   pruning and never the donation, so the donor of an inherited preference
   is invisible in it.

   AND IT OPENS A SECOND BREAK THIS PARK HAD NOT NAMED: kill the DONOR's
   preference rather than `e's REG_DEAD note.  Eight cells, aligndiff on the
   standalone copy, and every live one is FLAT -- cse folds each attempt back
   to the same rtl, so the sign-extension that ties `s' to $a0 cannot be
   separated from the source:

   | spelling                                                | words | aligned |
   |---------------------------------------------------------|-------|---------|
   | the body below                                          |  332  |    3    |
   | `sv = s;' into an `s16' local, `func_8009A66C(sv, ...)'  |  332  |    3    |
   | `s16 s' and no cast at the call                          |  332  |    3    |
   | `func_8009A66C(s, ...)' with no cast at all               |  331  |    8    |
   | `s = (s16)(e -/+ D_8006CD00[i])' in both arms             |  333  |   10    |
   | `e = *(u16 *)(d + 0x2A)'                                  |  332  |    3    |
   | `s = -D_8006CD00[i] + e' in the minus arm                  |  332  |    3    |
   | both arms re-reading `*(s16 *)(d + 0x2A)', no `e' local     |  334  |    7    |

   TWO DOORS ARE NOW CLOSED BY THE PROOF RATHER THAN BY A SWEEP, which is
   worth as much as the break would be:

   * "make `e' CONFLICT with `s'" and "make `e' live past the arms" are THE
     SAME REQUIREMENT, not two axes.  CONFLICTP(86, 92) can only hold if the
     two are simultaneously live, and the only place `e' could still be live
     is past the arms.  So h230's conflict axis and h293's store axis are one
     axis and they cost the same one word.
   * "make `e' cross a call" would indeed prune $a0 off `e' -- and it would
     prune $v1 too, because $v1 is call-used as well.  The target holds `e'
     in $v1, so `e' does not cross a call in the original either.  Dead.

   SO THE ONE-WORD SEARCH IS STILL THE SEARCH, and it is now known to be the
   ONLY one: the preference has exactly one donation site and exactly one
   gate (a `REG_DEAD (reg 86)' in an insn whose SET_DEST is a REG), and both
   of this park's other axes reduce to it.  NOT ESTABLISHED, unchanged from
   h293: no `.lreg' of the TWIN has been read, and the DImode-conflicting-
   allocno route through global.c:869 is still unpriced.

   search is not. */
void func_b31f_8016FCE4(u8 *p, void *b, void *c, u8 *d)
{
    s32 cc2;
    u8 *g2;
    s32 e;
    u8 *t;
    u16 *w;
    s16 f;
    s32 i;
    s16 m;
    s32 s;
    s32 v;
    s32 k;
    s32 kk;
    s32 x;
    s32 y;
    u8 *tb;
    s32 e2;

    f = 0;
    if ((D_80083462 & 0x4000) != 0 || *(s8 *)(d + 0x71) >= 0)
    {
        func_800A9A0C(d);
        return;
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        return;
    }
    func_800A19E4((s32)c, d, 3, 6, p + 0x9C);
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x410) != 0)
    {
        if ((v & 0x400) != 0)
        {
            e2 = (s32)func_800A02AC(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25));
            if (e2 != 0)
            {
                t = *(u8 **)(e2 - 0x14);
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t[0x24], t[0x25], (u16 *)(p + 0x98));
                d[0x71] &= 0x7F;
                return;
            }
            cc2 = 0x80000000;
            if (*(s32 *)(d + 0x14) >= 0)
            {
                do
                {
                    *(s32 *)(d + 0x14) |= cc2;
                } while (0);
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
        }
        else
        {
            if (func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A)) != NULL)
            {
                d[0x71] &= 0x7F;
                return;
            }
        }
    }
    else if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
    {
        if ((v & 0x20000) != 0)
        {
            k = ((d[0x45] + ((s16)(*(u16 *)(D_800814A8 + 0x2A)) >> 9)) & 7) * 2;
            x = D_80082E80[0x24] + *(u16 *)(k + (s32)D_8006CCD8);
            y = D_80082E80[0x25] + *(u16 *)(k + (s32)D_8006CCE8);
            if (*(u8 *)(c + 0x24) == (u16)x && *(u8 *)(c + 0x25) == (u16)y)
            {
                d[0x71] &= 0x7F;
                return;
            }
            w = (u16 *)(p + 0x98);
            m = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), x, y, w);
            *(s16 *)(d + 0x2A) = m;
            if ((s16)func_8009A66C(m, (u8 *)c, d, 0x20) <= 0)
            {
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25], w);
            }
            if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25]) != 0)
            {
                f = 1;
            }
        }
        else
        {
            func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
        }
    }
    i = 0;
    tb = (u8 *)D_8006CCD8;
    do
    {
        e = *(s16 *)(d + 0x2A);
        if ((*(u16 *)(p + 0x98) & 2) != 0)
        {
            s = e - D_8006CD00[i];
        }
        else
        {
            s = e + D_8006CD00[i];
        }
        if ((s16)func_8009A66C((s16)s, (u8 *)c, d, 0x20) > 0)
        {
            if (i >= 3 && f != 0)
            {
                d[0x71] &= 0x7F;
                return;
            }
            *(s16 *)(d + 0x2A) = s;
            *(d + (d[0x71] & 0x7F) + 0x74) = *(u8 *)(c + 0x24);
            *(d + (d[0x71] & 0x7F) + 0x7C) = *(u8 *)(c + 0x25);
            d[0x71]++;
            func_8009A3D0(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
            *(u8 *)(c + 0x24) += *(u8 *)(kk + (s32)tb);
            *(u8 *)(c + 0x25) += *(u8 *)(kk + (s32)D_8006CCE8);
            func_8009A21C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            break;
        }
        if (i == 0 && D_80082EA4 != *(u16 *)(c + 0x24))
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
        }
        i++;
    } while (i < 8);
    if (i >= 8)
    {
        d[0x71] &= 0x7F;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A9A0C(d);
        return;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    p[0x9C] = *(u8 *)(c + 0x26);
    d[0x6D]--;
    g2 = (u8 *)&D_80083460;
    *(u16 *)(g2 + 0x8) += 1;
    if (*(s8 *)(d + 0x6D) == 0)
    {
        d[0x71] &= 0x7F;
        return;
    }
    i = (s16)func_800BCB04((*(u8 *)(c + 0x24) << 6) | 0x20, (*(u8 *)(c + 0x25) << 6) | 0x20, (s16)(*(u16 *)(d + 0x88) - 0x20));
    if (i < 0x200)
    {
        *(s16 *)(d + 0x88) = i;
    }
}
