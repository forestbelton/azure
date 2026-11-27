/* func_s56_8002616C -- ovl_dng_s56, 218 words.

   ==== THE agent-h336 RESULT, 2026-11-27.  BODY UNCHANGED AT 218 / 4.
   **(E)'s ASSUMPTION IS ANSWERED AND IT IS FALSE -- THE TARGET'S ARM-2 UV BASE
   AND THE SetPolyFT4 ARGUMENT ARE TWO PSEUDOS -- AND THE CONTRADICTION SURVIVES
   ANYWAY, NOW ON TWO PSEUDOS AND WITH ITS MECHANISM NAILED TO ONE LINE OF
   `memrefs_conflict_p'.**  (D)'s named axis is measured and it is FREE, not
   merely negative.  Three cells, all negative; nothing improved on 4.

   (A) (E) IS SETTLED FROM THE LISTING ALONE, NO COMPILE.  Two witnesses:
     * the target TIES the `(high)' and the `lo_sum' into ONE register --
       `lui $a0, %hi(D_80027374)' / `addiu $a0, $a0, %lo(...)' at rows 91/92.
       `combine_regs' only ties a destination whose quantity is eligible, and
       `local_alloc' marks a pseudo eligible (`reg_qty[i] = -2') only for
       `reg_basic_block[i] >= 0 && reg_n_deaths[i] == 1' -- confined to ONE
       basic block, dying once.  `d' has three sets across three blocks and
       cannot be that pseudo.  (This park's own section (2) already states the
       rule; it did not notice that the TARGET's single register is evidence
       the rule was satisfied there.)
     * `$a0' demonstrably carries THREE pseudos inside arm 2: D_80027374 at
       rows 91..125, the divide's magic multiplier 0x88888889 (`lui $a0' at row
       126, `ori' at 132), and `t' (`addu $a0, $s0, $zero' at row 135).  So
       pseudo-sharing in this very register in this very arm is a fact.
   **So "a listing cannot tell one multi-set pseudo from two pseudos sharing a
   register" was the right caution and the answer is TWO.**  (E)'s conclusion --
   "if they are two pseudos the contradiction is an artefact" -- is RETRACTED:
   the contradiction is between a pseudo's set count and a DIFFERENT pseudo's
   known value, and it is still real.  (E)'s proof -- the three $a0 rows it
   cites -- stands and is what made the question answerable.

   (B) WHY THE SINGLE-SET FORM LOSES THE 218th WORD, FROM THE SOURCE, END TO
   END.  (D) had the shape of this right and no mechanism.  cc1psx links
   `sched.c', not `haifa-sched.c', and the chain is:
     1. `*(u32 *)&sp->unk_70[k] = C' emits `(mem:SI (plus (reg sp) (const_int
        0x70)))' -- the base stays a PSEUDO, which is why all four stores are
        `offset($s1)'.
     2. `(set (reg sp) (const_int 0x1F800000))' carries a `REG_EQUAL' note.
        **cc1psx attaches these to plain constant loads -- insns 183 and 188 of
        THIS body's own `.sched' print `(expr_list:REG_EQUAL (const_int 64))'
        and `(const_int 4194304)'.**
     3. `init_alias_analysis' (sched.c) fills `reg_known_value' ONLY from
        `REG_EQUAL' (gated on `reg_n_sets == 1') or `REG_EQUIV' (NOT gated).
        `sp' has one set, so `reg_known_value[sp]' is the CONST_INT.
     4. `canon_rtx' recurses through `reg_known_value' and `plus_constant', so
        the store's address canonicalises to `CONST_INT 0x1F800070'.
     5. `memrefs_conflict_p' STRIPS a `LO_SUM' to its operand 1 at the top, so
        the load's `(plus (lo_sum (reg) (symbol_ref)) 4)' reduces to the bare
        `(symbol_ref "D_80027374")', and the function falls to its last arm:
        `if (CONSTANT_P (x)) ... if (CONSTANT_P (y)) return
        rtx_equal_for_memref_p (x, y) && ...' -- **0.**
   **A CONST_INT ADDRESS AND A SYMBOL_REF ADDRESS ARE PROVEN DISJOINT.**  That
   is the whole of (D), and it says which three things can reach the verdict:
   the LOAD base's known value, the STORE base's known value, and
   `MEM_VOLATILE_P' on BOTH mems (true_dependence returns 1 only when both are
   volatile -- which is why the park's `volatile' on the load alone was inert).

   The dependence is visible in the park body, not inferred: insn 201,
   `(set (reg:HI 129) (mem:HI (plus (reg/v:SI 89) (const_int 4))))', has
   LOG_LINKS `180 185 190 195 198' -- all four corner stores plus the lo_sum.

   (C) THREE CELLS.

   | cell                                                       | w   | rows |
   |------------------------------------------------------------|-----|------|
   | the park body                                              | 218 |  4   |
   | single-set `e' for the arm-2 UV loads, `d = t' both arms    | 217 |  11  |
   | ... + the 4 corner stores through a 2-set `u32 *v' set in   |     |      |
   |     BOTH arms (the store-base route)                       | 219 |  52  |
   | ... + the 3 scratchpad args as `(MATRIX *)((u8 *)sp+0x50)'  | 217 |  11  |

   * THE SINGLE-SET CELL REPRODUCES THE OLD ROW 2 EXACTLY AND ITS RESIDUE IS
     NOW READ, WHICH THE OLD TABLE DID NOT DO.  The pair is byte-exact at
     91/92; the first `lhu' is emitted at ROW 93, between `sw 0x70' and
     `sw 0x80', so a corner store cannot fill its delay slot and the target's
     `nop' at 97 is gone -- one word.  Its result lands in `$v1', which pushes
     the 0x400040 constant out of `$v1' into `$a1' (rows 86, 87, 96).  **So the
     11 rows are 1 missing word plus ONE displaced constant, not 11 faults, and
     every one of them is downstream of the lost dependence.**
   * **THE STORE-BASE ROUTE IS NEGATIVE AND INSTRUCTIVE.**  A `u32 *v' set to
     `&sp->unk_70[0]' in BOTH arms does become a real allocated pseudo -- it is
     materialised with its own `lui'/`ori' pair (+2 words) and the stores come
     out `0(a2)/8(a2)/16(a2)/24(a2)' instead of off `$s1' -- and **the `lhu'
     still hoists above two stores**, in exactly the c1 pattern.  So two sets on
     a base that is not `sp' do not restore the verdict, and the +2 words make
     it unusable regardless.
   * **(D)'s NAMED UNTRIED AXIS IS *FREE*, AND THAT IS A STRONGER VERDICT THAN
     NEGATIVE.**  Writing the three scratchpad-address arguments
     sp-RELATIVE -- `(MATRIX *)((u8 *)sp + 0x50)' for all three -- is
     BYTE-IDENTICAL to the constant spelling: `tools/cdkgcc -O2 -G0 -S' emits
     the identical 267 lines, **md5 1379459a1c0803d6774a8259741480a3 both
     ways**.  `sp' is a known constant, so `(u8 *)sp + 0x50' folds to
     0x1F800050 in the TREE; the spelling gives `sp' no extra set, no extra
     reference and no extra insn.  **A CONSTANT-POINTER LOCAL'S ARITHMETIC IS
     NOT A SPELLING.**  Do not try it again, here or elsewhere.

   (D) WHERE I JUDGE IT, AND WHAT WOULD HAVE TO BE TRUE FOR THAT TO BE WRONG.
   By (B) the 218th word needs `memrefs_conflict_p' to fail on (corner store,
   UV load), and only three things reach it.  The load base's known value is
   denied only by a second set, which is the park body and costs the pair's
   `adjust_priority' boost.  The store base's is denied only by a second set on
   `sp' -- and `sp' is used BEFORE the gate (unk_64/68/6C, unk_28, the four vz
   seeds), so no arm-local set can be its only set and any extra set is a `lui'
   that the target does not have.  `MEM_VOLATILE_P' on both is a device and
   changes cse and combine as well.  **So 4 rows is a floor unless there is a
   FOURTH participant in `true_dependence' I have not found, or a free second
   set on a pointer whose every use lies after the gate.**  I did NOT read
   `anti_dependence'/`read_dependence' for a route that pins the load without a
   true dependence, and I did not read reorg's delay-slot filler to ask whether
   the `nop' can be forced from that side instead.  Both are open.

   (E) STILL TRUE AND NOT OPTIONAL: csrc/ovl_dng_s56.c:64 must change from
   `s32' to `s16' at landing time.  I did not touch csrc/.

   GATE (agent-h336, 2026-11-27): `ovlverify' over all 21 definitions this unit
   has, named literally on the command line, on a fresh `parksplice' of this
   park -- cfuncs reports 21 names and 2 stubs (func_s56_8002401C,
   func_s56_80025AD8), disjoint, so 21 real bodies; `func_s56_8002616C'
   asserted present in that list BY NAME; 20 of 21 at 0 differing, including
   func_s56_80026064 at 66/66/0; this body 218/218 and 5 differing masked,
   4 aligned.  csrc/ and splat/ UNCHANGED.  relocheck and relcand NOT RUN.
   This body owns no jump table.

   DO NOT RE-MEASURE (added by h336): the sp-relative spelling of the three
   scratchpad-address arguments (BYTE-IDENTICAL); a two-set corner-store base
   that is not `sp' (219 words); `volatile' on the load alone (both mems must
   be volatile for `true_dependence' to short-circuit).

   ==== THE agent-h326 RESULT, 2026-11-27.  BODY UNCHANGED AT 218 / 4.
   **THE 4 ROWS ARE ONE FAULT, NOT TWO: THE REGISTER IS DOWNSTREAM OF THE
   POSITION.**  Five cells, four of them new, all negative; the park's named
   open assumption is answered (global-alloc is not involved); and the
   remaining axis is narrowed to one thing nobody has priced.  Every figure
   below is from a fresh `parksplice' of this park, which reproduces 218 / 4.

   (A) RETRACTED, this header's own "it is NOT a pure rotation (the REGISTER
   differs too -- `lui $v0' against `lui $a0')".  **IT IS ONE FAULT.**  Read
   the target's own neighbourhood:

       row 86/87  lui $v1 / ori $v1, 0x400040   <- $v1 live until row 95
       row 88     addiu $v0, $zero, 0x40
       row 89     sw $v0, 0x78($s1)
       row 90     lui $v0, (0x400000 >> 16)     <- $v0 live until row 94
       row 91/92  lui $a0 / addiu $a0, %lo(D_80027374)
       row 93/94/95  sw 0x70 / sw 0x80 / sw 0x88
       row 96/97  lhu $v0, 0x4($a0) / nop

   At rows 91-92 BOTH $v0 and $v1 are live, so the lowest free register for a
   one-insn `(high)' is $a0 -- which is also `d's, and the pair reads as
   tied.  At the candidate's position (88/89) $v0 is free and the ascending
   scan takes it.  **So there is no separate register fact to fix: put the
   pair at 91/92 and the register follows.**  The `(high)' pseudo (reg 128 in
   this body's dumps) is NOT in `.greg's `;; 9 regs to allocate: 88 89 147 85
   83 90 82 80 86', so **global.c's `find_reg' CANNOT be the lever and the
   open assumption at the end of the next section is ANSWERED IN THE
   NEGATIVE** -- it is a block-local quantity, and it also carries a
   `REG_EQUIV (high:SI (symbol_ref "D_80027374"))' note, so reload can
   rematerialise it.  I did not need to read `expand_preferences' and neither
   does the next agent.

   (B) THE BOOST CONTRADICTION IS REAL, CONFIRMED FROM SOURCE.
   `birthing_insn_p' (sched.c) ends `if (bb_live_regs[offset] & bit) return
   (reg_n_sets[i] == 1);' -- so the launch boost on the `lo_sum' insn genuinely
   requires its destination to have exactly one set, and the park's named
   contradiction on one pseudo is not a misreading.  **AND THE ONE OTHER
   PRIORITY LEVER IN `adjust_priority' IS DEAD CODE:** its `n_deaths' switch
   that demotes insns which kill registers is preceded by the compiler's own
   comment "??? This code has no effect, because REG_DEAD notes are removed
   before we ever get here", so there is no "defer the stores" route either.
   Within one priority group `potential_hazard' decides, and nothing in C
   reaches it.

   (C) FOUR NEW CELLS, ALL NEGATIVE, AND TWO OF THEM CLOSE AXES.

   | cell                                                      | w   | rows |
   |-----------------------------------------------------------|-----|------|
   | the park body                                             | 218 |  4   |
   | `d = D_80027374;' FIRST in arm 2 (before all four stores)  | 218 |  4   |
   | ... after the unk_70[0] store                             | 218 |  4   |
   | ... after the unk_70[1] store                             | 218 |  4   |
   | ... after the unk_70[2] store                             | 218 |  4   |
   | arm 2's unk_70[1] store written BEFORE unk_70[0]          | 218 |  4   |
   | single-set `e' + 1st UV load as `((u16 *)e)[0x2]'         | 217 | 11   |
   | single-set `e' + 1st UV load `*(volatile u16 *)(e + 0x4)' | 217 | 11   |

   * **THE STATEMENT'S POSITION IN ARM 2 IS EXHAUSTED AND THE PARK BODY
     ALREADY HAS THE BEST SLOT.**  All four earlier slots are 4 rows and
     BIT-IDENTICAL TO EACH OTHER, with the pair at rows 86/87 -- i.e. two
     slots WORSE than the park body's 88/89, which is the last slot.  A flat
     sweep with the kept slot strictly best: do not re-run it.
   * **THE CORNER-STORE TRANSPOSITION IS BIT-IDENTICAL TO THE PARK BODY**, and
     that is worth knowing because the TARGET EMITS 0x78 BEFORE 0x70 while the
     park body writes 0x70 first.  sched1 transposes independent adjacent
     stores, so the emitted order there is not evidence about the source order
     in either direction.  This confirms the old "DO NOT RE-MEASURE the arm-2
     corner-store order" and supplies its reason.
   * **BOTH LOAD SPELLINGS ARE BIT-IDENTICAL TO THE PLAIN CAST on the
     single-set body -- three spellings, one residue.**  And the reason
     MEM_IN_STRUCT_P was never the handle is better than "memrefs_conflict_p
     decides first": **the flag is ALREADY SET on `*(u16 *)(e + 0x4)'.**
     expand_expr's INDIRECT_REF arm sets `MEM_IN_STRUCT_P' whenever the
     address tree's top node is a PLUS_EXPR (expr.c:5340-5351), and
     `e + 0x4' is one, so the subscript escape adds nothing at a NON-ZERO
     displacement.  (That is the complement of func_s56_8002401C's finding
     that at displacement ZERO no subscript spelling can set it.)  A
     `volatile' on the load does not pin it either.
   * So the 217-word cell's hoist is NOT reachable from the load's side at
     all, which leaves only the STORES' side.

   (D) THE ONE AXIS LEFT, AND I DID NOT PRICE IT EITHER.  With `e' single-set
   the pair is byte-exact at 91/92 and the only missing word is the
   load-delay `nop' at row 97, because the `lhu' hoists to 93 above two of the
   corner stores.  To keep it down with `e' single-set, the CORNER STORES must
   stop being provably disjoint from the symbol -- i.e. `sp' must lose its
   `reg_known_value', i.e. `sp' needs two sets.  **I could not find a spelling
   of a second set on `sp' that cse does not delete** (a repeat of the same
   constant goes; a dead set goes), and I did not try restructuring the three
   `(MATRIX *)0x1F800050' arguments through it, which is the obvious candidate
   because the target materialises 0x1F800028 and 0x1F800050 with their OWN
   `lui'/`ori' pairs rather than off $s1.  That is where the next pass should
   go, and it is a change to the SCRATCHPAD BASE, not to `d'.

   (E) AN ASSUMPTION I DID NOT ESTABLISH.  That the target's arm-2 UV base is
   the same pseudo as the SetPolyFT4 argument.  The listing is consistent with
   it ($a0 at row 92 is the `lo_sum' destination, $a0 at row 96 is the `lhu'
   base, and the call's argument is $a0) but **a listing cannot tell one
   multi-set pseudo from two pseudos sharing a register**, and the whole
   "contradiction on one pseudo" rests on it.  If they are two pseudos in the
   original, the contradiction is an artefact and the cell to write is the one
   in (D).

   ==== THE agent-h318 RESULT, 2026-11-27.
   NOW 218 WORDS / 4 ALIGNED DIFFERENCES (agent-h318, 2026-11-27).  Was
   218 / 9 (agent-h311) and 216 / 21 before that.  **CLUSTER (1), THE
   PROLOGUE PARAMETER-COPY ORDER, IS CLOSED -- all five rows, zero words.**
   One change did it and it is a PROTOTYPE change; read the next section
   before anything else.  dngfam: one-member family.

   *** LOUD: THIS BODY'S FIRST PARAMETER IS NOW `s16 yoff', NOT `s32'. ***
   LANDING IT REQUIRES ONE LINE OF csrc/ovl_dng_s56.c TO CHANGE:

       line 64:  void func_s56_8002616C(s32, u8 *, u8 *, u8 *);
            ->   void func_s56_8002616C(s16, u8 *, u8 *, u8 *);

   I did NOT make that change (agents do not commit under csrc/).  It is not
   optional and it is not cosmetic: an `s16' definition against the `s32'
   forward declaration is a HARD COMPILE ERROR, not a warning -- measured,
   `aligndiff' dies in `asmlib.compile_asm' on exactly that pair.
   **THE PARK ITSELF IS SAFE: `parksplice' REWRITES line 64 FROM THE PARK'S
   OWN DEFINITION SIGNATURE**, so a fresh splice of this park reads
   `void func_s56_8002616C(s16 yoff, u8 *w, u8 *b, u8 *ot);' at line 64 and
   measures 218 words / 4 aligned differences; `parkcheck.py --splice' passes
   (verified, "2 parks checked (incl. splice), 0 bad").  The csrc/ edit is
   needed at LANDING time, by whatever path puts the body in the unit, and it
   is the one thing about this park that cannot be inferred from the body.
   I checked the only other consumer: the unit's
   own caller `func_s56_80026064' (line 1211, two call sites passing an
   `s32 t' that is 0 or -0xE0) still measures **66 words / 0 differing** with
   the `s16' prototype -- it is in my gate below, not assumed.  No other
   prototype, arity, alias, `const' or width was touched, and I added no
   shared struct field.

   *** USES CONSTANT-BASE ADDRESSING: the 0x1F800000 scratchpad throughout,
   and `*(u32 *)0x1F800020 = (u32)ot' is an ABSOLUTE store that gas expands
   through $at.  ovlverify's masked mode cannot see a displacement off a
   constant base, so every figure below is from aligndiff; ovlverify reads
   218/218 with 5 differing for the same body. ***

   ==== WHY `s16' CLOSES THE PROLOGUE -- THE PASS IS assign_parms, NOT sched

   The old header's cluster (1) said the target "needs `yoff' to outrank the
   other two, and the parameter order forbids it", marked ASSUMPTION, with
   `.sched2' for block 0 unread.  **I read it.  The assumption is WRONG and
   the whole account above it is retracted; its replacement is in the
   compiler source, not in a dump reading.**

   RETRACTED (proof left standing: the listing rows it rests on are real and
   the register identification $s4=w/$s2=b/$s5=yoff is correct):
     * "the three copies are a priority-2 group while the saves are priority
       1" -- NO.  `.sched2' block 0 prints `priority = 1' for insns 4, 6, 8
       (the copies) AND for 530..546 (the saves).  Every one of them is 1.
     * "within the group `rank_for_schedule' falls through to INSN_LUID" --
       true, but it is the whole story, not a fallback, and the LUID is not
       settled by "the parameter order".

   THE MECHANISM, FROM THE SOURCE, IN TWO PARTS.

   (1) **`schedule_block' REMOVES THE LEADING PARAMETER COPIES FROM sched1
       ALTOGETHER** (sched.c:3250-3276 in scratch/gcc-src/cdk-gcc-b18, under
       `if (reload_completed == 0 && b == 0)').  It advances HEAD over every
       leading `(set pseudo, hard_reg)' insn, setting `INSN_REF_COUNT = 1'
       with the comment "Keep this insn from ever being scheduled."  The loop
       `break's at the first head insn whose SET_SRC is not a hard register
       (SUBREG/SIGN_EXTEND/ZERO_EXTEND are stripped first), and the
       NOTE_INSN_FUNCTION_BEG that `expand_function_start' emits AFTER
       `assign_parms' (function.c:5328 vs :5343) is what terminates it.
       CONFIRMED in the dump: sched1's block 0 is "from 4 to 97" yet insns
       4, 6 and 8 get no printed priority and are never picked -- the first
       scheduled insn is 16.  At sched2 the guard is `reload_completed == 0',
       so the copies ARE scheduled there, in the RTL order sched1 refused to
       touch.  **Their sched2 LUID order is therefore frozen at expand
       order, and no scheduling spelling can reach it.**

   (2) **`assign_parms' DEFERS A PARM THAT NEEDS A MODE CONVERSION.**  When
       `promoted_mode != nominal_mode' it emits only `(set tempreg,
       entry_parm)' in place and pushes the real assignment into a
       `conversion_insns' sequence, emitted by `emit_insns (conversion_insns)'
       at function.c:4093 -- i.e. AFTER all the plain hard-register copies
       but still BEFORE the FUNCTION_BEG note, so still inside the head
       region.  Declaring `yoff' as `s16' therefore moves its copy to the
       END of the parm block: copy order becomes a1, a2, a0 instead of
       a0, a1, a2.

   WHAT THAT BUYS, EXACTLY.  The emitted (save, copy) pair order is the
   ASCENDING LUID order of the COPIES, because each save anti-depends on its
   own copy (insn 4 ANTI 536, 6 ANTI 538, 8 ANTI 542) and so becomes ready
   only once its copy is picked, whereupon it beats the remaining copies as a
   store.  Copies a0,a1,a2 give pairs s5, s4, s2 -- the old candidate.
   Copies a1,a2,a0 give pairs s4, s2, s5 -- the target.  The delayed-branch
   pass then takes the LAST-emitted copy into PushMatrix's delay slot in both
   streams, which is `move s2,a2' in the old body and `addu $s5,$a0' in the
   target.  All five rows go, and the body stays 218 words.

   **A BODY-ONLY NEAR MISS, PRICED, AND WORTH KNOWING.**  An `s32 y; y =
   yoff;' local with every use renamed (no prototype change) ALSO defers the
   copy -- the a0 parm copy is coalesced into a0 itself and deleted, and the
   surviving `(set s5, a0)' is a BODY insn (insn 22).  It fixes exactly the
   five rows of cluster (1), including the delay slot, but insn 22's LUID is
   then HIGHER than insn 19's (`addiu $s6, $v1, %lo(D_80083160)'), so insn
   19 loses the T-28 pick and `sw s6'/`addiu s6'/`sw ra'/`sw s5' rotate:
   **218 words / 10 rows.**  The `s16' form keeps the copy inside the head
   prefix, LUID 5, below insn 18/19, and costs nothing.  Statement position
   cannot rescue the `y' form -- `y = yoff;' is already the FIRST statement
   and insn 18/19 still precede it.

   ==== WHAT IS LEFT -- 4 ROWS, 0 WORDS, ONE FAULT

   partition: 0 register-only, 0 immediate, 0 opcode, 4 position.

       +   88   lui v0,0x0            (built)        %hi in $v0
       +   89   addiu a0,v0,0
       -        91  lui $a0, %hi(D_80027374)  (target) %hi in $a0
       -        92  addiu $a0, $a0, %lo(D_80027374)

   **THE OLD HEADER'S CLUSTER (2) MECHANISM IS RETRACTED.**  It said "the
   pair and the four corner stores are ALL priority 1, so they are ONE
   group... AN ALU INSN CAN NEVER BE PICKED AHEAD OF A READY STORE IN THE
   SAME PRIORITY GROUP... the pair can only be picked earlier if it is in a
   HIGHER priority group, or if the stores are not ready", and called it a
   pure rotation.  Three things are wrong: it is NOT a pure rotation (the
   REGISTER differs too -- `lui $v0' against `lui $a0'); at sched2 the pair
   never competes with the stores at all; and the remedy named is for the
   wrong pass.  The proof it rests on -- that the pair loses to the stores on
   `potential_hazard' -- is real, but it happens at **sched1**, and sched1 is
   not what pins the pair.

   THE CAUSAL CHAIN, ESTABLISHED, IN ORDER OF PASS:

   1. **sched1.**  Insn 198, `(set d (lo_sum high D_80027374))', is priority 1
      and UNBOOSTED, and sits in the ready list from T-50 to T-56 losing to
      every corner store in turn ("insn 195 / 190 / 185 / 180 has a greater
      potential hazard").  It is picked last and so emitted FIRST, ahead of
      all the constant temps.  Insn 197, the `(high)', IS boosted
      (`197 (7f000001)'), as are the 0x40 and 0x400000 temps (183, 188).
      sched1 emission: lui v1 / ori v1 / **high / lo_sum** / sw 0x70 /
      li 0x40 / sw 0x78 / lui 0x400000 / sw 0x80 / sw 0x88.
   2. **local-alloc.**  The one-insn `(high)' pseudo is block-local and gets
      $v0 -- the first free register in alloc order -- because
      **`combine_regs' REFUSES to tie it to the lo_sum's destination**:
      local-alloc.c's guard `(sreg >= FIRST_PSEUDO_REGISTER && reg_qty[sreg]
      == -1)' rejects a destination that is not confined to one basic block,
      and `d' has three sets across three blocks.  `local_alloc' sets
      `reg_qty[i] = -2' (eligible) only for `reg_basic_block[i] >= 0 &&
      reg_n_deaths[i] == 1'.  The 0x40 and 0x400000 temps then also get $v0,
      their ranges being disjoint from it.
   3. **sched2.**  That register reuse creates real dependences, read off the
      dump: insn 183 (`li v0,64') carries
      `(insn_list:REG_DEP_OUTPUT 197 (insn_list:REG_DEP_ANTI 198 (nil)))'.
      **The pair is PINNED ahead of `li v0,0x40' by an output dependence on
      197 and an anti dependence on 198.  No sched2 lever can move it**, and
      the v0 chain 197-198-183-185-188-190 is strictly ordered throughout.

   **THE OPEN QUESTION, AND IT IS NOW A NAMED CONTRADICTION ON ONE PSEUDO
   RATHER THAN "I DID NOT FIND IT".**  Cluster (2) wants `d' to have ONE set,
   so that insn 198 is boosted at sched1, emitted late, and the `(high)' lands
   in $a0 with nothing to pin it.  The 218th word -- fact (b) below -- wants
   `d' to have TWO OR MORE sets, so that `init_alias_analysis' refuses it a
   `reg_known_value' and the arm-2 UV load keeps its dependence on the corner
   stores.  **Both halves are MEASURED, not argued:**

   | cell                                                   | w   | rows |
   |--------------------------------------------------------|-----|------|
   | `d' multi-set (THIS BODY)                              | 218 |   4  |
   | arm-2 base is a single-set `u8 *e', `d = t' both arms   | 217 |  11  |
   | ... + `e = D_80027374; d = e;' then loads off `d'       | 218 |   4  |

   Row 2 is the other half and it is decisive: the pair comes out
   **`lui $a0, %hi(D_80027374)' / `addiu $a0, $a0, %lo(...)' at target
   positions 91 and 92, byte-exact, right register, right slot** -- cluster
   (2) CLOSED -- while the body drops to 217 words, losing exactly the
   load-delay `nop' that fact (b) buys.  Row 3 is the obvious attempt to have
   both and is INERT, byte-identical to row 1: `combine' merges the copy
   chain so the lo_sum's destination is `d' again.  That is the old header's
   own fact (a) reappearing -- a copy inside an arm dies, because an arm that
   falls through is the same cse extended basic block as its gate, and only a
   block with two predecessors keeps one.

   **A SECOND BODY CONFIRMS THIS MECHANISM, FOUND INDEPENDENTLY THE SAME
   DAY.**  docs/matching-levers.md's "A WIN THAT GIVES A POINTER A SECOND SET
   PAYS FOR IT IN THE POSITION OF ITS `lui'/`addiu' PAIR" (agent-h320,
   func_s66_8002401C) records the sched1 half of exactly this -- a pointer's
   second set costs the symbol-address `lo_sum' its `adjust_priority' boost,
   and the pair moves EARLY -- and calls it a THIRD DOOR beside the batch
   brief's `ref_count == 0' hole-filler and the cse2 lifetime door.  That
   park bought nine register rows and sold four position rows on one line,
   which is the same trade priced in the table above.  So this is a cause and
   not a coincidence: **two bodies, one mechanism**, and the half this body
   adds is what makes it unfixable at sched2 -- the $v0 reuse that local-alloc
   then creates welds the pair in place with a real output/anti dependence.
   Read both entries together before sweeping either body.

   SO THE NEXT AGENT'S AXIS: find a way to keep the arm-2 UV load's base
   multi-set WITHOUT the D_80027374 lo_sum writing that same pseudo -- the
   two requirements are on one register only because one `d' carries both the
   symbol and the UV base.  A copy between them cannot do it (row 3).  What
   has NOT been tried: making the corner stores' addresses non-constant so
   that `memrefs_conflict_p' cannot prove disjointness at all, which would
   free `d' to be single-set -- but `sp = (UnkDng2616CSP *)0x1F800000' is
   load-bearing for the whole body, so that is a large change, and I did not
   price it.  **ASSUMPTION I DID NOT ESTABLISH: that global-alloc could not
   be persuaded to give the `(high)' pseudo $a0 while `d' stays multi-set.  I
   read `combine_regs' and local-alloc.c's eligibility rule, and I did NOT
   read global.c's `find_reg'/`expand_preferences' for this body.**

   ==== GATE (agent-h318, 2026-11-27)

   ovlverify over all 21 definitions this unit has, named literally on the
   command line, with this body spliced and line 64 changed to `s16':
   21 names, 21 rows, `func_s56_8002616C' asserted present in the
   DEFINITION list by name with the 2 INCLUDE_ASM stubs subtracted
   (cfuncs reports 21 definitions and 2 stubs, disjoint), and **20 of 21 at
   0 differing**, including func_s56_80026064 at 66/66/0.
   func_s56_8002616C: 218 words / 218 words / 5 differing masked, 4 aligned.
   aligndiff on the full unit and on the `onefunc' standalone agree exactly
   (218/4, same four rows).  The unit's other two parks (func_s56_8002401C,
   func_s56_80025AD8) were NOT touched and are still stubs in that copy.
   relocheck NOT RUN (it needs a build).  Arm order: this body owns no jump
   table, so the table caveat does not apply.

   ==== FACTS THAT HOLD (from the old header, none re-swept, do not undo)
   * THE SetPolyFT4 ARGUMENT GOES THROUGH THE SAME `u8 *d' THAT CARRIES THE
     ARM-2 UV BASE, ASSIGNED `d = t' AT THE END OF **BOTH** ARMS, WITH
     `SetPolyFT4(d)' IN THE JOIN BLOCK.  Worth both missing words:
     (a) the duplicated `addu $a0, $s0, $zero' and the merged `jal's NOP
     delay slot, which cse cannot forward away because the join block has
     two predecessors and so starts a new cse extended basic block; and
     (b) the `reg_n_sets[d] != 1' that denies `d' a `reg_known_value' and
     keeps the arm-2 `lhu 0x4($a0)' pinned below the four corner stores, its
     load-delay `nop' being the 218th word.  **The mechanism in (b) is the
     NUMBER OF SETS ON THE BASE, not `MEM_IN_STRUCT_P' on the MEM** -- the
     old header's "`true_dependence' is not the handle" is retracted and its
     `((u16 *)d)[0x2]' measurement is correct but inert, because both
     addresses canonicalise to constants and `memrefs_conflict_p' decides it
     before the struct test is reached.
   * `verts = *(u32 *)((u8 *)g + 0x1E4)' AS A PLAIN CAST, not `g->unk_1E4': 15 rows.
   * THE MATRIX TRANSLATION ZEROS FIRST, THE ROTATION VECTOR SECOND AND
     DESCENDING.  Part of the same 15.
   * THE PRIM IS A `u8 *t' WITH PLAIN CASTS AND BYTE ARRAY REFS, NOT A
     `POLY_FT4 *': 215 words / 65 rows through members.
   * `*(u32 *)(t + 0x4) = 0x808080' IS THE LAST STORE OF ARM 1: ~10 rows.
   * EACH COORDINATE FIXUP'S SUBTRACTION NEEDS ITS OWN BLOCK-SCOPE `s32 k':
     one expression is 8 rows AND 2 extra words; a function-scope `k' reused
     eight times exchanges $v0/$v1 across sixteen rows.
   * `t = t + 0x28;' MUST BE ITS OWN STATEMENT after PopMatrix: 5 rows.
   * the four corner vz seeds are written DESCENDING (unk_70[3] first).

   ==== WHAT THIS PARK'S SWEEPS HELD CONSTANT
   The first sweep's 14 facts all held `reg_n_sets == 1' on every pointer
   local fixed, which is what hid fact (b).  **The second sweep held the
   PARAMETER TYPES fixed** -- all 21 of its priced spellings vary a statement
   position or an address's text, and not one of them changes a parameter's
   declared width, which is the only thing `assign_parms' looks at.  That is
   why cluster (1) survived a sweep that had already found its own listing
   rows: the axis was in the function's SIGNATURE, not in its body.

   ==== DO NOT RE-MEASURE
   MEM_IN_STRUCT_P on the arm-2 UV loads; the arm-2 corner-store order; the
   sum groupings; `SetPolyFT4' duplicated inside the arms; `d = e' with the
   loads off `d'; an `s32 y = yoff' body local; `y = yoff' moved later.

   DECLARATIONS
   typedef struct UnkDng2616CSP
   {
       u8 pad_00[0x20];
       u8 *unk_20;
       u8 pad_24[0x4];
       SVECTOR unk_28;
       u8 pad_30[0x34];
       s32 unk_64;
       s32 unk_68;
       s32 unk_6C;
       SVECTOR unk_70[4];
       s32 unk_90;
       s32 unk_94;
   } UnkDng2616CSP;
   extern u8 D_80027374[];
   extern u32 D_800273A8;
   END DECLARATIONS
*/
void func_s56_8002616C(s16 yoff, u8 *w, u8 *b, u8 *ot)
{
    UnkDng2616CSP *sp = (UnkDng2616CSP *)0x1F800000;
    Unk80083160 *g = &D_80083160;
    u8 *t;
    u8 *d;
    u32 verts;

    t = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    *(u32 *)0x1F800020 = (u32)ot;
    verts = *(u32 *)((u8 *)g + 0x1E4);
    PushMatrix();
    sp->unk_6C = 0;
    sp->unk_68 = 0;
    sp->unk_64 = 0;
    sp->unk_28.vz = 0;
    sp->unk_28.vy = 0;
    sp->unk_28.vx = 0;
    RotMatrix(&sp->unk_28, (MATRIX *)0x1F800050);
    SetTransMatrix((MATRIX *)0x1F800050);
    SetRotMatrix((MATRIX *)0x1F800050);
    sp->unk_70[3].vz = 0x800;
    sp->unk_70[2].vz = 0x800;
    sp->unk_70[1].vz = 0x800;
    sp->unk_70[0].vz = 0x800;
    if (b != NULL)
    {
        *(u32 *)&sp->unk_70[0] = *(u32 *)(*(u16 *)(b + 0x0) * 8 + verts);
        *(u32 *)&sp->unk_70[1] = *(u32 *)(*(u16 *)(b + 0x2) * 8 + verts);
        *(u32 *)&sp->unk_70[2] = *(u32 *)(*(u16 *)(b + 0x4) * 8 + verts);
        *(u32 *)&sp->unk_70[3] = *(u32 *)(*(u16 *)(b + 0x6) * 8 + verts);
        *(u32 *)(t + 0xC) = *(u32 *)(b + 0x8);
        *(u32 *)(t + 0x14) = *(u32 *)(b + 0xC);
        *(s16 *)(t + 0x1C) = *(u16 *)(b + 0x12);
        *(s16 *)(t + 0x24) = *(u16 *)(b + 0x14);
        *(u32 *)(t + 0x4) = 0x808080;
        d = t;
    }
    else
    {
        *(u32 *)&sp->unk_70[0] = 0;
        *(u32 *)&sp->unk_70[1] = 0x40;
        *(u32 *)&sp->unk_70[2] = 0x400000;
        *(u32 *)&sp->unk_70[3] = 0x400040;
        d = D_80027374;
        *(s16 *)(t + 0x16) = *(u16 *)(d + 0x4);
        *(s16 *)(t + 0xE) = *(u16 *)(d + 0x6);
        t[0xC] = t[0x1C] = d[0x8];
        t[0x14] = t[0x24] = d[0x8] + d[0xA];
        t[0xD] = t[0x15] = d[0x9];
        t[0x1D] = t[0x25] = d[0x9] + d[0xB];
        t[0x5] = t[0x6] = t[0x4] = *(u8 *)&D_800273A8 * 0x80 / 0xF0;
        d = t;
    }
    SetPolyFT4(d);
    RotTransPers4(&sp->unk_70[0], &sp->unk_70[1], &sp->unk_70[2], &sp->unk_70[3],
                  (s32 *)(t + 0x8), (s32 *)(t + 0x10), (s32 *)(t + 0x18),
                  (s32 *)(t + 0x20), &sp->unk_90, &sp->unk_94);
    {
        s32 k;

        k = *(u16 *)(t + 0x8) - 0xA0;
        *(s16 *)(t + 0x8) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x18) - 0xA0;
        *(s16 *)(t + 0x18) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x10) - 0xA0;
        *(s16 *)(t + 0x10) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x20) - 0xA0;
        *(s16 *)(t + 0x20) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0xA) - 0x78;
        *(s16 *)(t + 0xA) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x12) - 0x78;
        *(s16 *)(t + 0x12) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x1A) - 0x78;
        *(s16 *)(t + 0x1A) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x22) - 0x78;
        *(s16 *)(t + 0x22) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    AddPrim(sp->unk_20, t);
    PopMatrix();
    t = t + 0x28;
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)t;
}
