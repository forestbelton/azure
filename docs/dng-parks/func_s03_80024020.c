/* PARK: func_s03_80024020, csrc/ovl_dng_s03.c, agent-h249, 2026-11-26.

   DISPATCHER, 2026-12-01: THE PERMUTER IS A NEGATIVE TOO. Run on the final
   357/2 body (permimport --source from a pristine splice, then permrun
   --minutes 3 --jobs 6):

       base=405  best=405  rate=48.5/s  8731 iterations  found=none

   base is a real number, so the run was valid -- a `base=?' permrun is a
   failure and not a result. 8731 iterations moved the score not at all, and
   permrun's own protocol is that three minutes decides what forty would, so
   the long run was NOT started. Combined with the eleven hand routes that all
   measure 358 or worse, the two `ori' words are not reachable by respelling
   this body. Do not re-run the permuter here without a new mechanism.

   UPDATED agent-s03ori, 2026-12-01 -- THIS IS THE LATEST VISIT. Read this
   section; every section below it is an earlier visit and its figures are NOT
   comparable. 357/357 WORD-EXACT at 22 rows -> **357/357 WORD-EXACT at 2
   ROWS**, in FIVE changes, each measured alone and in order, every batch
   canary-interleaved, every change PLAIN C (no new device of any kind):

     357 / 22   the previous visit's body
     357 / 21   `q + 0x4E' reads `b + 0x14', not `b + 0xA'   (1 row, a BUG)
     357 / 16   `d' merged into `i'                          (5 rows)
     357 / 13   `r' merged into `k'                          (3 rows)
     357 / 10   `dd' merged into `k'  (composes with `r')    (3 rows)
     357 /  2   `ee' merged into `f'                         (8 rows)

   **EVERY REGISTER ROW IS GONE.** The residue is exactly the two `ori' words
   and nothing else -- 0 register, 0 position, 0 immediate, 0 length. All
   three conventions agree at 2: aligned 2, `--strict' 2 ("2 positionwise
   differences over 357 compared words"), and `ovlverify' masked "target 357
   words, candidate 357 words, 2 differing".

   VERIFIED FROM A PRISTINE SPLICE of committed `csrc/ovl_dng_s03.c' twice:
   at the START of the visit it reproduced the previous visit's 357 words /
   22 aligned differences exactly, and at the END `parksplice' of THIS park
   into a fresh `git show HEAD:csrc/ovl_dng_s03.c' gives 357 words / 2
   aligned differences with `ovlverify' agreeing. `csrc/', `include/' and
   `splat/' are unmodified; `clang-format' reports 0 replacements on the
   spliced unit.

   THE FOUR CLOSING CHANGES ARE ALL ONE LEVER: **CROSS-VALUE MERGES INTO THE
   NAME THAT ALREADY OWNS THE TARGET'S REGISTER.** The target holds `r', `dd'
   and the case-1/2 loop counter all in `$s2', and `ee' and `f' both in
   `$s4'. Reading the residue that way -- "which names share a register in
   the TARGET" rather than "which register is wrong" -- named all four merges
   before any of them was measured, and all four are legal because in every
   case the merged name's first appearance in its new role is a WRITE:
     * `r' -> `k': `k' is the facing index, dead after
       `dy = D_8006CCE8[k];'.
     * `dd' -> `k': same `k' again, dead again by the case-0 tail.
     * `ee' -> `f': `f' is the case-1/2 flag and case 0 never reads it.
     * `d' -> `i': `i' is the case-0 search counter, dead after
       `s[0x73] = o[0x25] + dy * i;'.
   `r' and `dd' both merging into `k' is three live ranges on one name and it
   is still only three rows each; `ee' -> `f' alone is EIGHT, and it closes
   the `f'/`%lo(func_s03_800245B4)' 2-cycle in a completely different region
   of the function at the same time. **A merge's payoff is not local to the
   region whose row you were reading.**
     ALL FIVE SWEEPS WERE RE-RUN AT 21 ROWS AND AGAIN AT 16 ROWS and
     `widthsweep', `stmtsweep', `partsweep' and `refsweep' printed their own
     base and came back EMPTY at both. Not one of these five rows came from a
     sweep, and not one of them is reachable by any sweep in the toolbox:
     four are cross-value merges, which `partsweep' is blind to by
     construction, and the fifth is a struct offset, which no sweep varies.

   ===================================================================
   ONE ROW CLOSED, AND IT IS A SOURCE FAULT, NOT A LEVER
   ===================================================================

   Word 257 read `lhu $v0, 0xA($t0)' against the target's
   `lhu $v0, 0x14($t0)'. The store into `q + 0x4E' reads **`b + 0x14'** --
   the very field this arm increments at its top (`b->unk_14 += 0x100;') --
   and NOT `b + 0xA'. The target has BOTH loads and they are three words
   apart in the listing:

       80024424  lhu $v0, 0x14($t0)   ->  8002442C  sh $v0, 0x4E($s0)
       80024470  lhu $v0, 0xA($t0)    ->  80024478  sh $v0, 0x50($s0)

   The park had copied the second store's offset into the first. Fixing it is
   357/21 with no word change, and the two spellings are indistinguishable:

     | spelling for the `q + 0x4E' source                | words | rows |
     |---------------------------------------------------|-------|------|
     | `*(u16 *)((u8 *)b + 0x14)'                 KEPT   |  357  |  21  |
     | `b->unk_14'                                       |  357  |  21  |

   The explicit halfword cast is kept because it mirrors the `b + 0xA' line
   two statements below and says that the target reads a HALFWORD of a word
   field. Residue is now **18 register-only, 2 `ori', 1 word-177 opcode, 0
   immediate, 0 position.**
     This row had been carried as "word 257 `lhu 0xA($t0)' vs `lhu
     0x14($t0)' -- 1 row" in the residue table below for two visits, listed
     among the register faults. It was never a register fault. **A row whose
     two sides differ only in an OFFSET is worth decoding against the
     listing before it is filed as allocation noise**; this one was a
     one-character source bug and no sweep in the toolbox can find it,
     because no sweep varies a struct offset.

   ===================================================================
   THE WHOLE RESIDUE: TWO WORDS, ONE MECHANISM
   ===================================================================

     word 103   `ori $s2, $v1, 0x20'   vs   `addiu $s2, $v1, 0x20'
     word 106   `ori $s4, $v0, 0x20'   vs   `addiu $s4, $v0, 0x20'

   Both registers are ALREADY the target's; only the opcode differs. There is
   nothing else: no position row, no length fault, no register fault anywhere
   in 357 words. This is the shape to hand to the permuter.

   ===================================================================
   FOLLOW-UP VISIT, agent-s03ori, 2026-12-01, AFTER 36a9abe7: THE
   OPCODE AXIS IS CLOSED OUT. THE BODY IS FINAL AT 357/2.
   ===================================================================

   The question put to this visit was: is there a spelling where `x' and `y'
   are NOT HImode pseudos and the device still keeps the `and's INPUT alive,
   since the target apparently achieves both at once. **The premise is false,
   and the target's own listing refutes it.** In the target:

       800241BC  addiu $s2, $v1, 0x20      <- x_raw  BORN
       800241CC  andi  $s1, $s2, 0xFFFF    <- x_raw  DIES HERE
       8002420C..80024224  the increment block references
                           NONE of $s0, $s1, $s2, $s4

   So the target does NOT keep the `and's input alive -- `$s2' dies at the
   `andi', inside one basic block, having crossed no call. **The target needs
   no device at all**; its two extra call-crossing allocnos are the two
   MASKED coordinates ($s1 and $s0), which cross the `func_800BCB04' call by
   themselves because each is an argument to BOTH calls. Our device is a
   compensation for a pressure source nobody has identified, and the way it
   compensates -- keeping the `and's INPUT alive into the increment block --
   is exactly what forces the HImode arrangement that folds the `plus'.
   **There is no "both at once" shape to find: the two requirements are the
   same object seen from two sides.**

   DIRECTION 1, THE WITNESS HUNT, AND IT CONFIRMS THE MECHANISM RATHER THAN
   BREAKING IT. Landed bodies carrying this exact construct, found by grepping
   `csrc/' for `* 0x40 + 0x20' and `<< 6) + 0x20' and confirmed as DEFINED
   functions through cfuncs (not from grep output):
     * `csrc/ovl_dng_s30.c:1008' in `func_s30_80025390' (lines 909-1100,
       landed) -- `((cx + D_8006CCD8[...]) << 6) + 0x20 & 0xFFE0', inline in
       a `func_800BCB04' argument, no local at all.
     * `csrc/ovl_dng_s26.c:270', `csrc/ovl_dungeon_8009F644.c:3435' and
       `:4123' -- the same `+ 0x20 & 0xFFE0' into a `func_800BCB04' argument.
     * `csrc/ovl_dungeon_800CABA8.c:1415', `csrc/ovl_dungeon_800C2824.c:2783',
       `csrc/ovl_dungeon_800B6AC4.c:2278', `csrc/ovl_dng_s23.c:480',
       `csrc/ovl_dng_b30.c:3476' -- `(v << 6) + 0x20' or `v * 0x40 + 0x20'
       stored STRAIGHT TO MEMORY through a `*(s16 *)' lvalue.
   **Every landed witness has the `plus' feeding either a MEMORY STORE or an
   explicit `& 0xFFE0' mask on a 32-bit value. Not one assigns it to a `u16'
   LOCAL.** That is the mechanism restated as a corpus fact: a memory store
   and an explicit `and' both give combine a non-PLUS top-level `SET_SRC', so
   the fold is never attempted; a `u16' local gives it a truncating register
   copy, which is a bare `plus' at top level, which always folds. Our own
   body already shows both halves -- the `b->unk_00'/`b->unk_04' sites store
   to memory and emit `addiu' and match, the two loop sites assign a `u16'
   local and emit `ori'.
     Two landed comments also assert `(x << 6) + 0x20' MUST BE A MULTIPLY
     (`csrc/ovl_dungeon_800C2824.c:2755', `csrc/ovl_dungeon_800B6AC4.c:2262').
     That lever is about a dropped SIGN EXTENSION on an `s16' parameter, NOT
     about PLUS-to-IOR, and it does not apply here: this body already writes
     `* 0x40', and the `.combine' dump shows expand turning it into
     `(ashift reg160 6)' with a `REG_EQUAL (mult reg160 64)' note regardless.
     The spelling is already the multiply one.

   DIRECTION 2, THE `block_alloc' TIE. The idea was to keep `s32 x' -- which
   gets the opcode right by itself -- and break the `combine_regs' tie that
   joins the dying raw temp to `x', by giving the raw a SECOND-BLOCK reference
   that does not cross a call. **The only second basic block this loop has is
   the increment block, and it is after both calls**, so there is no such
   placement. A duplicated arm manufactures a second block for free (`jump.c'
   cross-jumps the identical arms, so it costs no word), and it was measured
   both ways. Everything in this table is on the final 2-row base, every batch
   canary-interleaved, and the canary read 357/2 before and after each:

     | spelling                                          | words | rows | ori |
     |---------------------------------------------------|-------|------|-----|
     | THE BODY ABOVE                             KEPT   |  357  |   2  |  2  |
     | `s32 x,y' + `& 0xFFFF' in the assignment          |  339  |  178 |  0  |
     | the same + `if (p)' duplicated arm on the mask    |  339  |  183 |  0  |
     | `u16 x,y' + named raw + `if (p)' arm on `x = xr'  |  360  |  40  |  -  |
     | the same, asms DELETED                            |  339  |  178 |  -  |
     | the same, asms moved onto the raws                |  360  |  41  |  -  |
     | `s32 x,y' + named raw + `& 0xFFFF', asms on raws  |  358  |  16  |  0  |
     | the same, asms on BOTH the raws and the masks     |  358  |  38  |  0  |
     | the same, raws computed first then both masks     |  358  |  16  |  0  |
     | the same + register tie on the mask               |  358  |  22  |  0  |
     | the same + register tie on both raws              |  358  |  38  |  0  |
     | `s32 x,y' + `(u16)' at all 4 call sites           |  358  |  16  |  0  |
     | `s32 x,y' + a `u16'-parameter ALIAS, no casts     |  358  |  16  |  0  |

   READ FOUR THINGS OFF THAT TABLE.
   * **`339' means the device is gone, not that it got worse.** Every
     `s32 x' spelling in which `x' holds the MASKED value measures 339 -- the
     undeviced word count -- however the tie is broken. The duplicated arm
     breaks the tie and buys nothing, so the tie was never what the device
     was doing. What the device actually supplies is TWO EXTRA LONG-LIVED
     PSEUDOS PER COORDINATE PAIR: with `u16 x' there are two per coordinate
     (the HImode `x', kept alive by the asm, and the separate `zero_extend'
     result that crosses the first call); with `s32 x' there is one. Put the
     second one back -- name the raw, mask explicitly, and put the asm on the
     raw -- and the pressure returns and the word count goes to 358, not 339.
   * **NO PROTOTYPE CHANGE IS NEEDED.** `s32 func_800BCB04u(u16, u16, s16)
     __asm__("func_800BCB04")' with no casts in the source measures
     byte-identically to writing `(u16)' at the call sites (358/16 both). So
     the four-cast spelling is not hiding a wrong declaration, and
     `csrc/ovl_dng_s03.c:58's `s32 func_800BCB04(s32, s32, s16);' does not
     need to change. Reported as a negative so nobody re-opens it.
   * **ELEVEN ROUTES REACH 0 OPCODE ROWS AND EVERY ONE OF THEM IS 358 OR
     WORSE.** The best is 358/16, one word over.
   * **THAT ONE WORD IS ALWAYS THE SAME WORD, AND IT IS A sched1 RESULT.**
     In all four 358/16 bodies the residue is identical: word 98 is a `nop'
     where the target has `addiu $a2, $zero, -0x400'. The target fills the
     `lw $t0, 0x20($sp)' load shadow with the `-0x400' call constant; these
     bodies do not, because their two coordinate chains stop interleaving --
     the target emits `lbu $v1,0x24 / lbu $v0,0x25' together and then both
     chains in `$v1' and `$v0', while these emit x's chain whole and then
     y's, BOTH IN `$v0'. Two block-local quantities whose live ranges do not
     overlap get the same register (`find_free_reg' scans a half-open
     `[birth, death)'), so the shared `$v0' is a CONSEQUENCE of the lost
     interleave, not its cause. The cause is sched1, the chains' dependence
     graphs are the same length in both bodies, and per the standing brief a
     load shadow is a sched question that no asm can fill. Three nudges were
     tried and none moved it: source-interleaving the two statements
     (358/16, unchanged), a register tie on the masked value (358/22) and a
     register tie on both raws (358/38).
     **The 357-word body with 2 `ori' rows and the 358-word bodies with 0
     are the same trade reported at the start of this park, now measured
     eleven more ways: two words against two rows, and nothing in between.**

   ===================================================================
   THIRD PASS: THE `combine_regs' VIRGIN-DEST GATE. IT DOES NOT CLOSE
   THE 2 WORDS, BUT IT IS THE CORRECT STATEMENT OF WHAT THE DEVICE
   DOES, AND IT REPLACES THE "TWO EXTRA LONG-LIVED PSEUDOS" READING
   ABOVE.
   ===================================================================

   `local-alloc.c:1909', at the end of `combine_regs', after the hard-reg
   suggestion paths:

       -- comment there: "At this point we know that SREG and UREG are both
       -- pseudos. Do nothing if SREG already has a quantity or is a
       -- register that we don't allocate."
       if (reg_qty[sreg] >= -1
           || (current_function_has_nonlocal_label && ...))
         return 0;

   So the pseudo-to-pseudo tie fires **only when the SET_DEST is VIRGIN**,
   `reg_qty == -2'. `-1' means "not local to one block or dies more than
   once" (`local-alloc.c:470-473') and it REFUSES the tie, as does any
   already-assigned quantity. Note the earlier gate at `:1843' is
   `reg_qty[sreg] == -1', a different test in the same function; the one that
   governs this park is the `>= -1' at `:1909'.

   **READ ON THE COMMITTED BODY, THIS IS WHAT THE ASM DEVICE ACTUALLY DOES.**
   The insn that writes the biased coordinate is
   `(set (subreg:SI (reg:HI x) 0) (ior reg162 32))', so `sreg' is `x' and
   `ureg' is `reg162', the `sll' temp, which dies there. Without the device
   `x' would be virgin and block-local, the tie would fire, and `x' would
   take the `sll' temp's register -- one quantity where the target has two.
   The device's reference to `x' in the increment block makes
   `reg_basic_block[x] < 0', hence `reg_qty[x] == -1', hence `>= -1', hence
   **the tie is REFUSED** and `x' gets its own register. That is why the
   emitted code is `sll $v1, $v1, 6' / `ori $s2, $v1, 0x20' -- two registers,
   exactly the target's `$v1'/`$s2'.
     This supersedes the "two extra long-lived pseudos per coordinate pair"
     explanation written above. It is the better statement because it PREDICTS
     the 339/358 split instead of describing it:
       * put the device on the name the ARITHMETIC WRITES (the raw-valued,
         `$s2'/`$s4' one) and the tie at the arithmetic insn is refused, the
         raw gets its own register, and the body is 357 or 358;
       * put it on the MASKED value and the arithmetic's dest is an anonymous
         virgin block-local temp, the tie fires, two values share one
         register, and the body is **339 -- the undeviced count -- every
         time.**
     Every measurement in this park obeys that rule with no exceptions.

   MEASURED FOR THE INVERSION, on the final 2-row base, canary-interleaved
   (the canary read 357/2 before and after every batch):
     | spelling                                          | words | rows |
     |---------------------------------------------------|-------|------|
     | `s32 x,y' + named raw + `& 0xFFFF', asms on x,y   |  339  |  178 |
     | the same + a COPY (`xa = arith; xr = xa;'),       |       |      |
     |   two names and two statements, asms on x,y       |  339  |  178 |
     | the same COPY shape, asms on `xr' (the copy)      |  358  |  32  |
     | the same COPY shape, asms on `xa' (the addiu)     |  358  |  16  |
   The last one is the same 358/16 as the four other `addiu' routes and its
   residue is IDENTICAL -- word 98 a `nop' where the target has
   `addiu $a2, $zero, -0x400'. **So the copy shape reaches the same ceiling
   by the same route and fails on the same single word.**
     WHY THE INVERSION CANNOT WIN HERE, stated as the gate rather than as a
     score: the tie the inversion is aimed at is ALREADY REFUSED in the
     committed body -- `reg_qty[x] == -1' from the device -- so there is
     nothing left to refuse. The two words are not a tie at all; they are
     the `ori'/`addiu' fold, and the fold is decided in `combine', which runs
     long before `local-alloc' ever computes a `reg_qty'. A local-alloc lever
     cannot reach a combine decision.

   AND THE REMAINING WORD IN THE 358 BODIES IS NOT AN ALLOCATION FACT EITHER.
   The committed body and the best `addiu' body have the SAME NUMBER OF INSNS
   in the coordinate chain -- `sll' / `ior' / `andi' against `sll' / `addiu' /
   `andi', three each -- and the same dependence-graph shape. The 358 bodies
   simply do not get the `-0x400' call constant scheduled into the
   `lw $t0, 0x20($sp)' load shadow. The only structural difference left is
   that the committed body's middle insn writes a **HImode** pseudo through a
   `(subreg:SI ...)' and its last insn is a `zero_extend', while the 358
   bodies' middle insn writes an SImode pseudo and the last is an `and'.
   That is the choice between the two shapes, not a spelling inside either.

   SO: **the body is FINAL at 357/2.** It is word-exact, every register and
   every instruction position is the target's, and the residue is two words
   of one fully-derived mechanism that is settled in `combine' before any
   allocation lever applies. All five sweeps are empty on it. Fifteen
   distinct routes to 0 opcode rows have now been measured and every one is
   358 words or worse. The remaining 2 rows are a permuter job, not a
   hand-spelling job, and three visits' work was needed to establish that
   rather than assume it.

   HOW THE EARLIER RESIDUE READ, AND WHY THAT READING WAS THE KEY. On the
   16-row body eleven of the fourteen non-`ori' rows were the SAME FAULT in
   three regions -- the target held `r', `dd', `ee' and `f' in CALLEE-SAVED
   registers ($s2, $s2, $s4, $s4) where this body held them in CALLER-SAVED
   ones ($v1, $a1, $a0, and $s3 for `f'), and none of the four crosses a
   call. `find_reg's pass 0 (`global.c:948-956') only considers registers in
   `regs_used_so_far' -- "we never allocate a register for the first time in
   pass 0" -- so which register an allocno gets depends on what is already
   allocated when its turn comes, and that is not a thing a local spelling
   reaches. **Four registers moving the same way in three regions was one
   cause, not four, and the cause was that they are not four values in the
   target: they are two.** Reading the residue for SHARED registers rather
   than for wrong ones is what closed all fourteen.

   ===================================================================
   `d' MERGED INTO `i' IS WORTH 5 ROWS NOW, AND IT HAS BEEN RE-PRICED
   THREE TIMES IN THREE DIRECTIONS
   ===================================================================

   The park below records this same change as a WORD-SHORT REGRESSION at
   356/50 (on the 44-row body) and then as EXACTLY INERT at 357/31 (on the
   31-row body). On the 21-row body it is **357/16 -- five rows**, and it
   closes the whole `d' half of the abs region: words 175, 179, 182, 185 and
   187 go, and word 174 changes from `move v1,a1' to `move s3,a1', i.e. `d'
   now lands in the target's `$s3'. `i' is the case-0 loop counter, dead after
   `s[0x73] = o[0x25] + dy * i;', and `d's first appearance is a WRITE
   (`i = __builtin_abs(dd);'), so there is no uninitialised read on either
   path -- including the `else' path, where `i' is never assigned at all.
     **Three measurements of one change, in three directions, across one
     day.** This is the strongest instance this park has of the dispatcher's
     rule that a rejected row goes stale when the allocation moves. A park
     row is a record of what a body did, not of what the change can do.
   No sweep can find it: `partsweep' groups candidate sites by the EXPRESSION
   ASSIGNED, and `i' is assigned `0` while `d' is assigned `__builtin_abs(dd)',
   so the two never land in one group. It is a cross-value merge and that
   space is a hand check, which is where both of this visit's rows came from
   while all five sweeps were empty.

   ===================================================================
   MEASURED ON THE 16-ROW BODY AND REJECTED (canary-interleaved; the
   canary read 357/16 before and after every batch)
   ===================================================================

   CROSS-VALUE MERGES, the space no sweep covers. THIS IS THE FULL TABLE,
   wins and losses together, because the losses are what say the wins are not
   "any merge helps". Every one is definitely-assigned (the merged name's
   first appearance in its new role is a WRITE), so none is the
   undefined-behaviour class this park has rejected three times. Bases: `*'
   rows were measured on the 16-row body, `+' rows on the 10-row body.
     | merge                                             | words | rows |
     |---------------------------------------------------|-------|------|
     | *`r' -> `k'                                KEPT   |  357  |  13  |
     | *`dd' -> `k'                               KEPT   |  357  |  13  |
     | *both of those together                    KEPT   |  357  |  10  |
     | +`ee' -> `f'                               KEPT   |  357  |   2  |
     | *`f' -> `r'    (region 232-250's 2-cycle)         |  357  |  16  |
     | *`f' -> `dd'                                      |  357  |  16  |
     | *`f' -> `i'                                       |  357  |  16  |
     | *`dd' -> `r'                                      |  357  |  16  |
     | *`f' -> `ax'                                      |  357  |  20  |
     | *`ee' -> `r'                                      |  357  |  18  |
     | *`ee' -> `k'                                      |  357  |  18  |
     | *`r' -> `i'                                       |  357  |  26  |
     | +`ee' -> `ax'                                     |  357  |  32  |
     | +`ee' -> `ay'                                     |  357  |  35  |
     | *`f' -> `e'                                       |  356  |  19  |
     | *`r' -> `d'(now `i')  -- re-measure of a park row |  357  |  21  |
     | *`r' -> `dd'          -- re-measure of a park row |  357  |  21  |
   Twelve of the seventeen are inert or worse, and `f' -> `e' is the only one
   that moves the word count -- the wrong way. The two re-measures were
   recorded below as inert at 357/31 and are inert again here, so those two
   park rows are the rare ones that have NOT gone stale.
     THE DISCRIMINATOR IS NOT "WHICH NAMES ARE DEAD": `ee' -> `r', `ee' ->
     `k', `ee' -> `ax' and `ee' -> `ay' are all legal, all dead-name merges,
     and all inert or worse, while `ee' -> `f' is worth eight rows. **The
     one that pays is the one whose partner holds the same HARD REGISTER in
     the target.** Read the target's register assignment first and let it
     choose the merge; do not enumerate dead names.
     Also rejected: naming the hoisted `(u32)func_s03_800245B4' in a local
     `s32 h;' set just above the `for' and storing `n->unk_10 = h;' --
     **357/27** on the 16-row body, an eleven-row regression. `loop.c'
     already hoists the address to exactly that point, and writing it there
     by hand changes which movables precede it in the outer list. (The
     2-cycle it was aimed at closed anyway, as a side effect of `ee' ->
     `f'.)

   THE `e' ABS'S TWO-REGISTER FORM IS NOT REACHABLE BY A DUPLICATED ARM, AND
   THAT IS NOW A COMPLETE ENUMERATION RATHER THAN A SAMPLE. Word 177 is ours
   `nop' against the target's `addu $a0, $s4, $zero': our `e' abs is the
   two-word in-place form plus a load-delay `nop', the target's is the
   three-word two-register form -- same THREE words either way, so there is no
   word gap here, only the shape. The `if (p)' duplicated arm is what bought
   `d' exactly this shape, so the same device on `e' is the obvious move. The
   park below records `p' (inert), `b' (358/43) and `c' (360/48). **Every
   remaining DEFINITELY-ASSIGNED condition in scope at that statement has now
   been measured, and not one of them helps:**
     | `if (COND)' duplicated arm around `e = abs(ee);'  | words | rows |
     |---------------------------------------------------|-------|------|
     | `s'                                               |  357  |  16  |
     | `dd'                                              |  357  |  16  |
     | `i'  (i.e. the merged `d')                        |  357  |  16  |
     | `o'                                               |  358  |  25  |
     | `dx'                                              |  358  |  25  |
     | `dy'                                              |  358  |  25  |
     | `ee'                                              |  358  |  31  |
     | `w'                                               |  363  |  44  |
     | `k'                                               |  363  |  46  |
   That is twelve conditions over two visits: three inert, nine regressions,
   none better. The conditions NOT in that list -- `r', `f', `x', `y', `ax',
   `ay', `g' -- are each assigned only on a path that does not reach this
   statement, so a device on them is the uninitialised read this park has
   already rejected at two other sites. **Do not measure them, and do not
   accept them from `devsweep'.** `r' is the sharpest case: its only
   assignment is inside `if (*(s16 *)(p + 0xA) == 1)', and reaching case 0
   means `p + 0xA' was 0, so `r' is never assigned on any path that reaches
   case 0 at all.

   ===================================================================
   SWEEP STATE AT HAND-BACK: ALL FIVE EMPTY, AND devsweep's UB MARGIN
   HAS GONE WITH THE REST
   ===================================================================

   Every sweep was re-run from scratch on EVERY base this visit produced --
   21 rows, 16 rows, and the final 2 -- each with its own `AZURE_SCRATCH',
   all serial, one tool at a time, and each run printed its own base, so no
   number below is contaminated. On the final body:

     widthsweep   base 2 rows, 357/357   "no width change helps"
     stmtsweep    base 2 rows, 357/357   "no safe move helps"   (7 movable)
     partsweep    base 2 rows, 357/357   "no partition helps"   (15 parts)
     refsweep     base 2 rows, 357/357   "no cancelled pair helps"
                  -- 19 names, 2581 insertion points
     devsweep     base 2 rows, 357/357   "no wrapper helps"
                  -- 77 statements, 19 names, 1540 candidates per round,
                     and it notes the 2 devices already in the body

   **devsweep's "no wrapper helps" is the one to read twice.** On the 22-row
   body devsweep's own final answer was `final 14 rows' and its entire
   remaining margin was an `if (d)' duplicated arm reading `d' uninitialised
   -- the undefined-behaviour find this park rejected, re-priced and refused
   to ship. `d' does not exist any more (it is merged into `i'), and on the
   2-row body devsweep finds nothing at all. The honest floor it offered at
   14 rows was never a floor; it was a measurement of a body that has since
   been replaced, and the eight rows it was "worth" were closed by legal
   merges instead. **An unsafe find is not a lower bound on what safe C can
   do.**

   ===================================================================
   THE `ori' MECHANISM BELOW IS WRONG, AND THE CORRECTED ONE RULES THE
   "FREE SECOND USE" AXIS OUT ENTIRELY
   ===================================================================

   The section further down says the cause is `combine.c:3787-3795's PLUS->IOR
   rewrite reached through an `andi 0xFFFF' MASK that "drags the `plus' into
   the combined pattern", then `recog' failing and `find_split_point' splitting
   it back. **There is no mask in the combination and there is no split.** Read
   off this body's own `.combine' dump (`tools/decomp/dump.sh' on the
   standalone; insns 202/206/208 and 210/212/215/221):

       (insn 202 (set (reg:SI 162) (ashift:SI (reg:SI 160) (const_int 6))))
       (note 206 NOTE_INSN_DELETED)                  <- WAS the `plus'
       (insn 208 (set (subreg:SI (reg/v:HI 89) 0)    <- 89 is `x'
               (ior:SI (reg:SI 162) (const_int 32))) 101 {iorsi3})
       (insn 223 (set (reg:SI 171) (zero_extend:SI (reg/v:HI 89))))

   `x' is `u16', so it is a HImode pseudo, and `expand' emits the biased
   coordinate as TWO insns: `(set reg163 (plus reg162 32))' and then a
   TRUNCATING COPY `(set (subreg:SI (reg:HI x) 0) (reg163))'. combine reaches
   i3 = that copy, substitutes reg163's source into it, and the substituted
   `plus' is now the TOP-LEVEL `SET_SRC'. That is the only place
   `simplify_rtx's `case PLUS' is entered, `nonzero_bits (reg162)' is known
   (its `reg_last_set_value' is the `ashift', low six bits clear), the bits
   are disjoint from 0x20, and the result `(ior reg162 32)' RECOGNISES
   DIRECTLY as `iorsi3'. One successful 2-insn combination; nothing is split
   and no `and' is involved. The `andi 0xFFFF' in the stream is insn 223, the
   zero_extend of a SEPARATE use, which combine never touches.
     The same `(v << 6) + 0x20' at the `b->unk_00'/`b->unk_04' sites keeps its
     `addiu' for the matching reason and NOT because its consumer is a `sll 16'
     rather than a mask: there the value is stored to memory, so there is no
     truncating copy for the `plus' to be substituted into, and nothing ever
     calls `simplify_rtx' on it.

   WHAT THAT COSTS THE "FREE SECOND USE" AXIS: the second use is what is
   expensive, and no carrier can make it free.
   * A second use of the raw means reg163 is not dead at i3, so `try_combine'
     sets `added_sets_2', `newpat' becomes a PARALLEL, and the best combine can
     do is keep the `plus' AND emit the `ior' -- `sll / addiu / ori / andi',
     FOUR words where the target has three. That is exactly the previously
     measured 359/37 (+1 word per coordinate), and it is structural: it does
     not depend on where the second use sits.
   * Measured, on the 22-row body, with the second use added as an EXTRA
     OPERAND ON THE ASM DEVICES THAT ARE ALREADY THERE -- the cheapest
     conceivable carrier, since it adds no asm insn, no scheduling barrier and
     no basic block:
       | second use of the raw                           | words | rows |
       |-------------------------------------------------|-------|------|
       | `asm("" ::"r"(x), "r"(xr))' AND `r(y), "r"(yr)' |  387  |  172 |
       | `asm("" ::"r"(x), "r"(xr))' only                |  382  |  128 |
       | `asm("" ::"r"(y), "r"(yr))' only                |  383  |  126 |
     Thirty words over. The raw's live range now runs from the loop top to the
     increment block and crosses both calls, so it needs a callee-saved
     register it cannot have. **A free carrier for this use does not exist in
     the increment block, which is the only free block this body has.** Do not
     spend another visit looking for one.

   THE OPCODE PARTITION DOES GO TO ZERO, AND IT COSTS ONE WORD, AND THE WORD
   IS A LOAD-SHADOW `nop'. The route is NOT a device: declare `s32 x, y;' (so
   the `plus' writes a named SImode pseudo and there is no truncating copy to
   substitute into) and truncate at the four call-site arguments instead:

       if ((s16)func_800A4688h((u16)x, (u16)y, func_800BCB04((u16)x, (u16)y,
                               -0x400), ...

     | body                                             | words | rows | ori |
     |--------------------------------------------------|-------|------|-----|
     | the 22-row body above                            |  357  |  22  |  2  |
     | `s32 x,y' + `(u16)' at all 4 call sites          |  358  |  36  |  0  |
     | `u16 x,y' + `(...+0x20) & 0xFFFF' in the assign  |  358  |  39  |  2  |
     | `s32 x,y' + `(...+0x20) & 0xFFFF' in the assign  |  339  |  185 |  0  |

   Three things to read off that, because each is a conclusion and not a score:
   * **`(u16)' at the call sites is the ONLY spelling that reaches 0 opcode
     rows at a 1-word cost, and the extra word is a `nop' in a load shadow:**
     the candidate's `li $a2, -1024' sits at word 100 where the target has
     `addiu $a2, $zero, -0x400' at word 98, in the shadow of the `lbu' pair,
     and the x/y chains stop interleaving (the target emits both `lbu's, then
     x's `addu/sll/addiu', then y's; the candidate emits x's chain whole, then
     y's). Per the standing brief a load shadow is a SCHED question and no asm
     can fill one -- so this is a sched1 residue, not a spelling residue, and
     it is where this axis should be picked up next.
   * **`& 0xFFFF' written into the assignment does NOT reach the `addiu'
     while `x' stays `u16'** (358/39, still 2 `ori'): combine merges the `and'
     insn into the truncating copy first and then the `plus' into that, and
     the fold fires from the other side -- `(sll, plus)' combining to
     `(ior (ashift X 6) 32)'. So the `plus' is attacked from BOTH directions
     and only removing the truncating copy altogether escapes it.
   * **`& 0xFFFF' with `s32 x' gets the right opcode and LOSES THE WHOLE
     DEVICE** -- 339 words, which is the undeviced body's count. Cause, from
     `local-alloc.c:1404' and `combine_regs' at `:1831': `block_alloc' ties a
     single-set insn's `SET_DEST' to any input that DIES in that insn, and the
     gate is `reg_qty[input] < 0'. With `s32 x = (...) & 0xFFFF' the dying
     input is the raw TEMP (block-local, one death, therefore eligible), so
     raw and masked are tied into one quantity and the pressure the device
     exists to create disappears. With `u16 x' the dying input of the `andi'
     is `x' ITSELF, and the asm device is what stops `x' dying there. **That
     is the real statement of this park's device: it keeps `x' alive PAST the
     zero_extend so `combine_regs' cannot tie the two coordinates' registers
     together.** Any reshaping that moves `x' off the `and's INPUT side
     throws the device away, however good the opcode looks.

   AND THE CASTS ROUTE WAS RE-MEASURED ON THE FINAL 2-ROW BODY: `s32 x, y' +
   `(u16)' at all four call sites is **358/16** there, i.e. still one word
   over AND fourteen rows worse, because with `s32 x, y' the asm devices then
   reference the RAW coordinates and the whole device changes meaning again.
   So the casts route does not improve as the allocation converges; it is a
   different body, not a refinement of this one. The same row reads 358/44
   from the 30-row base, 358/72 from the 59-row base, 358/36 from the 22-row
   base and 358/16 from the 2-row base -- four values for one change, which is
   this park's own illustration of why a quoted park row is not a result.

   ONE MORE DERIVED ROUTE, MEASURED AND INERT, AND IT IS WORTH KEEPING
   BECAUSE IT TESTS THE MECHANISM ABOVE RATHER THAN GUESSING AT IT. If the
   cause is combine substituting the `plus' into the truncating copy, then
   `can_combine_p's `use_crosses_set_p' (`combine.c:918-930') should block it
   for free: the check fires when `! all_adjacent' and one of the SOURCE
   registers of i2 is set between i2 and i3. Naming the shift so the two
   coordinates share it puts a set of that name between x's `plus' and x's
   copy:

       s32 t, xt, yt;
       t  = (o[0x24] + ax) * 0x40;
       xt = t + 0x20;
       t  = (o[0x25] + ay) * 0x40;      <- a set of `t' after xt's plus
       yt = t + 0x20;
       x  = xt;
       y  = yt;

   Measured on the 2-row body: **357/2, byte-identical to the body above**
   (both rows still `ori', same words, same registers). cse2 propagates `xt'
   into `x = xt' and the RTL is reconstructed exactly as if the locals were
   never written, so `all_adjacent' is true again and the check is never
   reached. **Naming an intermediate does not create an insn boundary here.**
   Note also that the form can only ever block ONE of the two coordinates --
   `t's last set precedes y's `plus', not follows it -- so even if it had
   fired it would have been worth one row, not two.

   AND THE MECHANISM IS NOW PROVEN IN BOTH DIRECTIONS, WHICH IS WHAT TURNS
   IT FROM A STORY INTO A PRICE. Block the (plus, truncating-copy)
   combination outright with the REGISTER TIE -- the only instruction-free
   asm that is not a scheduling barrier, so it cannot be blamed for a
   position fault -- and the `plus' survives exactly as predicted:

       s32 xt, yt;
       xt = (o[0x24] + ax) * 0x40 + 0x20;
       __asm__("" : "=r"(xt) : "0"(xt));      -- a use AND a set of xt
       x = xt;
       yt = (o[0x25] + ay) * 0x40 + 0x20;
       __asm__("" : "=r"(yt) : "0"(yt));
       y = yt;

   **359/9: both `ori' become `addiu' and the body is TWO WORDS OVER** -- one
   per coordinate, and the two words are the truncating copies, which now
   have nothing to be folded into. The tie's LOG_LINK for `x = xt' points at
   the tie insn and not at the `plus', so the `plus' is never offered to the
   copy; it emits nothing itself, and it is not a barrier, so the +2 is
   purely the copies.
     SO THE TRADE IS EXACT AND IT IS NOT A SPELLING PROBLEM: with `u16 x, y'
     the truncating copy either folds into the `plus' (357 words, 2 `ori'
     rows) or it does not (359 words, 0 `ori' rows). **Two words against two
     rows, and nothing in between.** 357/2 is the right side of it.

   SO THE HONEST POSITION ON THE 2 `ori' ROWS. The mechanism is fully read
   off the compiler's own dump and its source, and every route out of it
   either costs a word (the second use, structurally, via `added_sets_2'; the
   casts, via a load-shadow `nop') or is reconstructed away by cse2 (naming
   the raw, naming the shift, splitting the statement). **357/357 with 2
   differing words, all registers and all positions correct, is the right
   state to hand to the permuter** -- that is the shape the brief records it
   closing in two minutes after thirty-three hand spellings. The next hand
   visit, if there is one, should ask only one question: is there a spelling
   in which `x' and `y' are NOT HImode pseudos and the device still keeps the
   `and's INPUT alive? Everything else in this axis is measured.

   --- PREVIOUS UPDATE, agent-s03closer, 2026-12-01: 359/76 -> 357/22 ---

   SEVEN CHANGES, EACH MEASURED ALONE AND IN ORDER, ALL PLAIN C EXCEPT
   THE TWO PURE-INPUT ASMS THAT WERE ALREADY HERE:

     359 / 76   the inherited body (two asms in the `break' arm)
     357 / 72   move both asms to the loop's INCREMENT block     (+2 words)
     357 / 61   `0xFFFD0000' chained store below the `unk_10' one (11 rows)
     357 / 59   `q + 0x52' store above the `q + 0x54' store        (2 rows)
     357 / 44   case 1/2's loop counter is `k', not `i'           (15 rows)
     357 / 39   `if (p)' duplicated arm around `d = abs(dd)'       (5 rows)
     357 / 31   case 0's `q' split out into a fresh local `g'      (8 rows)
     357 / 30   `do {} while (0)' around the `r(x)' asm            (1 row)
     357 / 22   a SECOND `do {} while (0)' nesting around it       (8 rows)

   Residue: 18 register-only, 2 immediate, 2 opcode, 0 position.
   NO position and NO length fault remain: the instruction stream is
   structurally the target's apart from the two `ori' rows below.
   All three row conventions agree at 22 -- aligned 22, `--strict' 22,
   `ovlverify' masked 22 -- which is the no-cascade signature of a
   word-exact body whose faults are all independent.
   ALL FIVE SWEEPS WERE RE-RUN AFTER EVERY ONE of these changes and each
   re-run printed its own base, so no number here is contaminated. On the
   final body four of the five are EMPTY and devsweep's only remaining
   finds are undefined behaviour -- see "SWEEP STATE AT HAND-BACK".
   VERIFIED FROM A PRISTINE SPLICE of committed `csrc/ovl_dng_s03.c'; no
   `csrc/' change is needed or was made; clang-format leaves the spliced
   unit untouched.

   ===================================================================
   THE 2-WORD SURPLUS IS CLOSED, AND IT WAS A JUMP TRAMPOLINE, NOT A
   MISSING OR EXTRA OPERATION. The two pure-input asms are KEPT; only
   their PLACEMENT changed, from the `break' arm to the loop's
   INCREMENT BLOCK (after the `if', before `i++').
   ===================================================================

   HOW IT WAS LOCALISED, in two commands and no sweeping. The
   candidate-only word list from `aligndiff -v' was nine words, and
   eight of them paired against target-only words in the same region
   (the D_8006CCE8 `lui'/`addiu' pair moved early; the `lhu 0x50($fp)'
   moved; a four-word store run moved; the 3-word vs 2-word `abssi2').
   Exactly TWO were unpaired:

       +   74   j 210 <func_s03_80024020+0x210>
       +   75   nop

   -- sitting between the jump table's `jr $v0'/`nop' and the first
   word of case 0, and the loop's exit test read
   `bnez $v0, +0x128' (= word 74) where the target reads
   `bnez $v0, .Ls03_80024228' (= word 132 = +0x210) DIRECTLY.

   THE CAUSE, read off the `-S' output. With the asms inside the
   `break' arm the emitted stream is

       $L36:  #APP / #NO_APP / j $L9          <- the break arm
       $L5:   ...                             <- case 0

   `jump.c' can only redirect `bne ...,$L36' to `$L9' and delete $L36
   when $L36 holds NOTHING BUT the unconditional jump. The two
   ASM_INPUTs emit no words but they ARE insns, so the arm survives
   and costs `j' + its delay-slot `nop' -- exactly 2 words. An
   instruction-free asm is free in BYTES but not free as a BASIC BLOCK
   INHABITANT, and that distinction is the whole of this fix.

   THE FIX. The requirement from the derivation below is only that `x'
   and `y' be REFERENCED IN MORE THAN ONE BASIC BLOCK
   (`local-alloc.c:470-473' sets `reg_qty = -1' when
   `reg_basic_block[i] < 0'). The increment block
   (`i++; ay += dy; ax += dx;') is already a distinct basic block --
   `flow.c's `find_basic_blocks' starts one at the insn after a
   JUMP_INSN -- it already exists in the target, and it already ends
   in the loop-back `bnez', so putting the uses there buys the same
   second block for ZERO words.

   MEASURED (standalone; canary-interleaved, all serial, each run's own
   AZURE_SCRATCH):

     | asm r(x), asm r(y) placement                   | words | rows |
     |------------------------------------------------|-------|------|
     | increment block, FIRST (before `i++')   KEPT   |  357  |  72  |
     | same, order r(y) then r(x)                     |  357  |  72  |
     | increment block, LAST (after `ax += dx')       |  358  |  80  |
     | break arm (the earlier 2026-12-01 body)        |  359  |  76  |
     | r(y) in break arm + r(x) in increment block    |  359  |  75  |
     | after the loop, before `s[0x72] = ...'         |  357  |  91  |
     | r(x) ALONE in the increment block               |  348  | 185  |
     | r(y) ALONE in the increment block               |  348  | 188  |
     | none (historical)                              |  339  | 208  |

   READ THREE THINGS OFF THAT TABLE.
   * BOTH uses are needed and neither is half the win: either alone is
     348 words, NINE SHORT -- worse in words than no device at all is
     short, and 185/188 rows. The pair is not additive.
   * POSITION WITHIN THE SAME BASIC BLOCK IS NOT FREE. First-statement
     is 357/72; last-statement in the SAME block is 358/80. Same block,
     same two uses, one word apart -- so "a second basic block" is the
     necessary condition, not the sufficient one.
   * The order of the two asms relative to each other is worth nothing
     (both 357/72, and the two streams are byte-identical -- checked,
     not assumed, per this brief's "same score is not same stream").

   ===================================================================
   THE SIX CHANGES AFTER THE WORD GAP CLOSED, 72 -> 22 ROWS
   ===================================================================

   1. STATEMENT ORDER ON TWO CHAINED STORES -- 11 ROWS, AND stmtsweep
   CANNOT SEE EITHER OF THEM. `stmtsweep' skips any statement holding a
   call, a deref, `[' or `->', and it does not consider a CHAINED
   assignment at all, so all three of case 1/2's
   `*(s32 *)(q + A) = *(s32 *)(q + B) = <expr>;' statements are invisible
   to it. Moving the `0xFFFD0000' one BELOW the `b->unk_10' one is worth
   11 rows (72 -> 61); it is pure placement, the three offsets are
   distinct and independent. The fault it fixes is a load shadow: the
   candidate put the `0xFFFD0000' block in `lw 0xC($t0)'s shadow, the
   target puts it in `lw 0x10($t0)'s, and source order is what picks.
   Likewise `*(s16 *)(q + 0x52) = *(u16 *)(p + 0x50);' above
   `*(s16 *)(q + 0x54) = f;' is 2 more rows (61 -> 59); they compose
   additively.

   2. CASE 1/2's LOOP COUNTER IS `k', NOT A COUNTER OF ITS OWN -- 15 ROWS,
   AND IT IS A CROSS-VALUE MERGE, WHICH partsweep IS BLIND TO BY
   CONSTRUCTION. `k' is the facing index, assigned unconditionally at the
   top and dead after `dy = D_8006CCE8[k];', so `for (k = 2; k >= 0; k--)'
   is legal and definitely-assigned. 59 -> 44 rows, and it closed the
   ENTIRE facing-table prologue region (the hoisted `lui'/`addiu' pair for
   D_8006CCE8, 4 position rows, and the `srl' temp's register) plus `c's.
     **A FRESH counter `j' IS EXACTLY INERT AT 59.** So this is not
     "separate the two loops' counters" -- the park's old table already
     recorded that as free -- it is specifically the MERGE WITH `k'.
     partsweep groups candidate sites by the EXPRESSION ASSIGNED, and `i'
     is assigned `0` while this loop assigns `2`, so the two never land in
     one group and the merge is outside its space. It reported "no
     partition helps" on every base, correctly and uselessly.

   3. `if (p)' DUPLICATED ARM AROUND `d = __builtin_abs(dd);' -- 5 ROWS.
   devsweep proposed this and `p' is a PARAMETER, so the gate-2 check
   passes trivially. It gives the `d' abs the target's THREE-WORD
   two-register form (`bgez $s2 / addu $s3,$s2,$zero / negu $s3,$s3')
   instead of the two-word in-place form, and takes the body to 0 position
   rows. THE CONDITION VARIABLE IS THE WHOLE LEVER and the obvious choices
   are wrong: `if (dd)' is 359/48 and `if (ee)' is 358/53, both WORSE in
   words as well as rows, though both are definitely assigned. The same
   device on the `e' abs is inert with `if (p)', 358/43 with `if (b)' and
   360/48 with `if (c)'.

   4. CASE 0's `q' IS A SEPARATE LOCAL -- 8 ROWS. The park used one name
   `q' for the else-arm's `*(u8 **)(*(u8 **)(s + 0x60) - 0x14)' and for
   case 1/2's `(u8 *)n + 0x20'. The target holds the first in `$v1' and
   the second in `$s0', so they are NOT one quantity. A fresh `u8 *g;' is
   44 -> 31 and closes `c's four rows with it. Reusing the already-dead
   `w' instead of a fresh local is only 35 -- so here the SPLIT is worth
   more than any merge, which is the opposite of entry 2 and in the same
   function.

   5. `do {} while (0)' AROUND THE `r(x)' ASM, TWICE -- 9 ROWS, AND THE
   SECOND NESTING IS WORTH MORE THAN THE FIRST. One wrapper is 31 -> 30;
   a second wrapper around the first is 30 -> 22. A THIRD is also 22, so
   it saturates at two. This is `flow.c:2128's `reg_n_refs += loop_depth'
   on `x's reference and nothing else -- no words either way -- and at
   depth 2 it puts `x_raw' in `$s2' and `y_raw' in `$s4', which is the
   target's assignment, and closes the whole loop region bar the `ori's.
     Wrapping the `r(y)' asm the same way is 358 words EVERY WAY it was
     tried (alone, both in one wrapper, both in separate wrappers), so
     only `x' takes it. Wrapping the `if (p)' abs device, or either
     `dd'/`ee' statement, is inert or 372 words.

   ===================================================================
   WHAT IS LEFT: 22 ROWS, AND THE 2 OPCODE ROWS ARE A SOLVED MECHANISM
   WITH NO FREE CARRIER YET
   ===================================================================

   THE RESIDUE BY REGION. Every row is a hard-register choice except the
   two `ori's and one `lhu' offset:

     words  53,54,59   `r'  wants $s2, has $v1                   3 rows
     words  103,106    `ori' vs `addiu'  (see below)             2 rows
     words  171-187    `dd' wants $s2/has $a1; `ee' wants
                       $s4/has $a0; `d' wants $s3/has $v1; and
                       word 177 is the `e' abs's two-word form  11 rows
     words  232-250    `f' and the `%lo(func_s03_800245B4)'
                       address hold each other's register
                       ($s3 <-> $s4), a clean 2-cycle            5 rows
     word   257        `lhu 0xA($t0)' vs `lhu 0x14($t0)'         1 row

   THE TWO `ori' ROWS -- MECHANISM PROVEN, CARRIER NOT FOUND. The target
   emits `sll $v1,$v1,6 / addiu $s2,$v1,0x20' and this body emits
   `sll / ori $s2,$v1,0x20'. The cause is `combine.c:3787-3795': "If we
   are adding two things that have no bits in common, convert the addition
   into an IOR" -- `nonzero_bits' of `(ashift X 6)' has bits 0-5 clear and
   0x20 is bit 5, so the test passes, `recog' then fails on
   `(and (ior (ashift X 6) 32) 0xffff)' and `find_split_point' splits it
   back into `sll' + `ori'. It is the `andi 0xFFFF' MASK that drags the
   `plus' into the combined pattern: the SAME `(v << 6) + 0x20' at the two
   `b->unk_00'/`b->unk_04' sites, whose consumer is `sll 16' and not an
   `andi', already emits `addiu' in this body and matches the target at
   both (listing 0x80024330 and 0x80024360 -- the target has `addiu' at
   all FOUR sites).
     **A SECOND USE OF THE RAW VALUE BLOCKS IT, AND THAT IS MEASURED.**
     With `s32 xr, yr;' holding the un-truncated coordinate and a
     `__asm__("" ::"r"(xr))' / `r(yr)' giving each a second use, the
     opcode partition goes to **ZERO** -- both `ori's become `addiu'. But
     it costs 2 words (359/37), so the USE is right and the CARRIER is
     wrong, exactly as `func_b05_80174228' recorded for the pure input.
     **That is the next axis: a FREE second reference to the raw value.**
   SPELLINGS MEASURED AND REJECTED FOR THE `ori' (all on the 30-row base
   unless noted; canary-interleaved):
     | spelling                                          | words | rows |
     |---------------------------------------------------|-------|------|
     | `s32 xr,yr;' + `x = xr;'  (raw named, ONE use)    |  357  |  30  |
     | `x = (...)*0x40;' then `x += 0x20;'  (split stmt) |  357  |  30  |
     | `s32 x,y;' + `(u16)' casts at all 4 call sites    |  358  |  44  |
     | shared-name intervening set (see below)           |  358  |  46  |
     | the same + the plus writing back into `dd'        |  358  |  46  |
     | `s32 xr,yr;' + `asm r(xr)'/`r(yr)'  -> 0 OPCODE   |  359  |  37  |
   The first two leave the opcode count at 2, so naming the raw and
   splitting the statement do NOT block the fold -- only a genuine second
   USE does. `can_combine_p's `use_crosses_set_p' route
   (`combine.c:928-930') was derived and tried both ways -- make both
   coordinate bases share one name so each shift's source register is set
   between the shift and the add -- and it is 358/46 with the opcode count
   UP at 4, so that lever does not reach this fold.

   WHAT WAS RE-MEASURED AND IS NOW INERT. The dispatcher's rule that a
   park's rejected rows go stale when the allocation moves paid again, in
   both directions. All four of these read 357/31 -- EXACTLY the base, no
   better and no worse -- on the 31-row body:
     * `r' merged into `dd'              (was 339/-- , historical)
     * `r' merged into `d'
     * `d' merged into `i'               (356/50 on the 44-row body: it
       was a WORD-SHORT REGRESSION two changes earlier and is free now)
     * `dd'/`ee' naming the loop's raw coordinates (50 rows on the
       44-row body, 59 on the 59-row body)
   And re-measured on the 59-row body, against the old header's claims:
     * `s32 xr,yr;' + `x = (u16)xr;' four locals  357/59 (was 339/211)
     * a FRESH second loop counter                357/59 (was 339/208)
     * `s32 x,y;' + casts at the call sites       358/72 (was 339/211)
   None of them is the 339-word body any more; the old table's numbers are
   not comparable and should not be quoted.

   ONE NEGATIVE WORTH KEEPING, because it refutes the obvious reading of
   this park's own mechanism. Naming the raw coordinates `dd'/`ee' gives
   them a reference in the post-loop tail -- a genuine second basic block
   -- and WITHOUT the two asms that body is **339 words / 194 rows**,
   i.e. exactly the undeviced body. So the thing the asms buy is a second
   block for `x' and `y' THEMSELVES; a second block for the raw values
   does nothing, and "reference in two basic blocks" is not a property you
   can satisfy with whichever nearby value is convenient.

   MEASURED ON THE 22-ROW BODY AND REJECTED (canary-interleaved; the
   canary read 357/22 before and after every batch):
     | change                                            | words | rows |
     |---------------------------------------------------|-------|------|
     | THIRD `do {} while (0)' around the `r(x)' asm     |  357  |  22  |
     | `do {} while (0)' around `*(q+0x54) = f;'         |  357  |  25  |
     | the same, double-nested                           |  357  |  25  |
     | `do {} while (0)' around `n->unk_10 = ...245B4;'  |  357  |  28  |
     | `do {} while (0)' around `*(b+0xA) = r;'          |  357  |  22  |
     | `do {} while (0)' around `*(p+0x50) = d * 12;'    |  358  |  40  |
     | `do {} while (0)' around the `if (p)' abs device  |  357  |  22  |
     | `do {} while (0)' around `e = abs(ee);'           |  357  |  22  |
     | `do {} while (0)' around `ee = ...;'              |  359  |  32  |
     | `do {} while (0)' around both `dd'/`ee' stmts     |  372  | 156  |
     | `s32 f;' declared above `s32 d;'                  |  357  |  22  |
     | `s32 dd; s32 ee;' declared above `s32 d; s32 e;'  |  357  |  22  |
     | `s32 f;' declared above `s32 i;'                  |  357  |  22  |
   Note the wrapper around `*(q + 0x54) = f;' DOES bite -- it takes the
   register-only count from 18 to 17 -- but pays 4 position rows for it,
   so `f's register is reachable and the carrier is again wrong.
   **DECLARATION ORDER IS INERT ON THIS BODY, all three permutations.**
   That is expected rather than surprising and is worth saying once: the
   `func_b05_80174228' lever works through `reload1's `alter_reg' walking
   pseudos in regno order, so it only moves SPILL SLOTS -- and all four of
   this body's slots (`o' 0x20, `dx' 0x24, `dy' 0x28, `b' 0x5C) already
   match the target. There is no spill left to reorder.

   SWEEP STATE AT HAND-BACK -- READ THE SCOPE, IT IS NOT UNIFORM. Every
   sweep was re-run after EVERY change that landed, each with its own
   AZURE_SCRATCH, and each printed its own base, so no number is
   contaminated. On the 22-row body `widthsweep', `stmtsweep',
   `partsweep' and `refsweep' ALL printed `base 22 rows, 357/357 words'
   and ALL came back EMPTY -- refsweep over 23 names and 3171 insertion
   points, "no cancelled pair helps". So four of the five are genuinely
   exhausted on the final body, not merely unrun. devsweep's
   finds were gated by hand and MOST OF THEM ARE UNDEFINED BEHAVIOUR --
   `if (k)' and `if (x)' duplicated arms around `s = *(u8 **)p;', the
   FIRST statement of the function, where neither `k' nor `x' is assigned
   yet, and `if (d)' around a case-1/2 statement where `d' is assigned
   only in case 0's tail. Its `best.c' carried one of those on every run.
   The two safe finds -- `if (p)' and the `do {} while (0)' -- are in the
   body above. **Do not take devsweep's best.c here.**

   AND THE UB FINDS WERE SPLIT OUT AND PRICED, which is the only way to
   know whether the rows are real. On the 22-row body devsweep reaches
   **14 rows** with two `if (d)' duplicated arms in case 1/2 -- around
   `n = func_8003FD64(0x201, D_80083498);' (19 rows) and around
   `*(s16 *)(q + 0x4C) = rand() & 0xFFF;' (14 rows). `d' IS NOT ASSIGNED
   ON ANY PATH THAT REACHES CASE 1/2: its only assignment is in case 0's
   tail, and the switch dispatches on `*(s16 *)(p + 0xA)', so reaching
   case 1 or 2 means case 0 did not run. Both are undefined behaviour.
   Re-placed on definitely-assigned conditions at the SAME two sites:
     | condition at `n = func_8003FD64(...)'             | words | rows |
     |---------------------------------------------------|-------|------|
     | `if (f)'   (assigned just above the loop)         |  357  |  27  |
     | `if (k)'   (the loop counter)                     |  357  |  27  |
     | `if (d)'   UNDEFINED -- do not use                |  357  |  19  |
     | `if (f)' at the `rand()' site                     |  357  |  22  |
   So the 8 rows are THE UNINITIALISED READ, not the free reference --
   the same finding this brief records for `func_s62_80024DAC' and
   `func_800ADE74', now confirmed a third time on a third park. `if (f)'
   was the interesting one to try, because `f' is precisely the variable
   whose register is wrong in that region, and it is a 5-row REGRESSION.
   **There is no safe body at 14 rows. The honest floor devsweep offers
   here is the 22 in this file.**
     devsweep RAN TO COMPLETION and its own final answer is
     `final 14 rows, 357/357 words' with devices
     "do-while around `__asm__("" ::"r"(x));' | if (d) duplicated arm
     around `*(s16 *)(q + 0x4C) = rand() & '" -- i.e. one device that is
     already in the body above and one that is undefined behaviour. So
     ALL FIVE SWEEPS ARE NOW EXHAUSTED ON THE 22-ROW BODY: four empty,
     and devsweep's entire remaining margin is an uninitialised read.
     The residue from here is the register assignment and the two `ori's,
     and neither is reachable by any sweep in the toolbox.

   --- PREVIOUS UPDATE, agent-xpark, 2026-12-01: 339/208 -> 359/76 ---

   DISPATCHER, same day: THE SPLICE DEFECT THIS PARK FOUND IS NOW FIXED IN
   THE TOOLS, so `parksplice' yields 359 words / 76 rows directly and the
   "357/80 as spliced" figure below is historical. It was never a real
   measurement: `csrc/ovl_dng_s03.c' declares `func_800BCB04' at line 58,
   which is correct for the unit's own call at line 121 and BELOW the stub at
   line 11, so the spliced body's two call sites became implicit `int f()'.
   That cost 2 words and 3 rows and cancelled against the body being 2 words
   over, which is what made 357/357 look word-exact. `parkresidue.adopt' now
   takes the splice position and re-inserts a park declaration whose only
   copy in the unit sits below the body (two compatible prototypes are legal
   C), and `parksplice.drop_known' no longer drops one as "park rot" for the
   same reason. NO csrc/ CHANGE IS NEEDED OR WAS MADE: the committed unit is
   correct as it stands, since its own call site is below its declaration.
   The declaration will have to move up when this function LANDS at line 11,
   and not before.

   So the live figure is 359/76 -- TWO WORDS OVER, not word-exact. Close the
   two words before reading the 76 rows.

   ===================================================================
   THIS PARK'S "WHAT I DID NOT SETTLE" IS SETTLED, and the cause was
   shared with func_s11_80024004 (now 502/502, WORD-EXACT) and
   func_s05_8002401C (825/363 -> 847/192).
   ===================================================================

   The change is TWO instruction-free asms, the first statements of the
   `break' arm of the case-0 search loop:

       __asm__("" ::"r"(x));
       __asm__("" ::"r"(y));

   WHY IT WORKS. This header's arithmetic was right and its DEFINITIONS
   were wrong. It correctly derived that the target needs "TWO MORE
   call-crossing allocnos ranked above 0.281, which pushes `o' and `b' out",
   and correctly identified where they show in the listing (`addiu $s2,
   $v1,0x20 / andi $s1,$s2,0xFFFF' -- the biased coordinate in its own
   register). It then declared them unreachable: "NEITHER IS REACHABLE BY
   DECLARING MORE LOCALS, AND THAT IS THE MEASURED FINDING OF THIS PARK",
   with three spellings of the raw/masked split all at 339 words. That
   measurement is correct and the conclusion drawn from it is not -- more
   LOCALS is the wrong shape of the thing the derivation required:

   * local-alloc's `combine_regs' (local-alloc.c:1831) ties the `andi'
     output to its dying input unless `reg_qty[input] < 0', and
     local-alloc.c:470-473 sets `reg_qty = -1' exactly when
     `reg_basic_block[i] < 0' (referenced in MORE THAN ONE basic block) or
     `reg_n_deaths[i] != 1'. A fourth local does not change either.
   * A REFERENCE IN A SECOND BASIC BLOCK does. With one on `x' and one on
     `y', both biased values get their own quantity, and `o' AND `b' both
     lose their registers -- `o' to sp+0x20 and `b' to its `REG_EQUIV'
     incoming argument home at sp+0x5C, which is what this header
     correctly read off the target.
   * The park's own untested hypothesis -- "the target takes the ADDRESS of
     `b' somewhere" -- is NOT needed and is almost certainly wrong: the
     fresh `lw $tN, 0x5C($sp)' at every use, and the alternation of $t0/$t1
     within one insn in the sibling parks, are reload's signature, not
     `assign_parms'' (cse would have shared the loads if the parm had been
     in memory from the start).

   PLAIN C CANNOT BUY THE REFERENCE -- a cancelled pair is inert at every
   position measured on the sibling park, because combine folds the two
   addiu away before flow counts the references. The pure-input asm
   (`__asm__("" ::"r"(v))', a USE and only a use) is the carrier, per the
   asm-device ruling of 2026-11-30; it emits nothing.

   MEASURED (standalone, with the func_800BCB04 prototype in scope):
     asm r(x) AND asm r(y) in the `break' arm   359 / 76   <-- KEPT
     asm r(y) alone                             350 / 191
     asm r(x) alone                             350 / 188
     nothing                                    339 / 208

   *** A REAL DEFECT IN csrc/ovl_dng_s03.c, REPORT-ONLY, NOT FIXED HERE ***
   `csrc/ovl_dng_s03.c:58' carries `s32 func_800BCB04(s32, s32, s16);' in a
   declaration block that sits BELOW the `INCLUDE_ASM' stub for this
   function (line 11). `parksplice's `drop_known' matches it by name and
   drops this park's own copy as rot, so the spliced body's two
   `func_800BCB04' call sites precede the ONLY declaration of it and it
   becomes an implicit `int f()'. Measured cost: 2 words and 3 rows.

     spliced from committed csrc (no prototype)   357 / 80
     the same body with the prototype restored    359 / 76

   SO THE 357/80 "WORD-EXACT" READING IS TWO FAULTS CANCELLING, NOT A
   LANDING. The with-prototype body is CLOSER in shape -- 3 opcode rows and
   18 position rows against 4 and 20 -- while being 2 words over, which is
   precisely the "word count improves while the histogram grows an opcode
   class" signature. The fix is to move that declaration into the top block
   beside `void func_s03_800245B4(u8 *p);' at line 9, which is the same
   repair the comment at lines 5-8 of that file records having already been
   made once for a different name. Then close the remaining 2 words.

   EVERY PRICED TABLE BELOW IS NOW HISTORICAL -- the allocation has moved
   comprehensively (`o' and `b' both in memory, every callee-saved name
   shifted). Re-run all five sweeps.

   --- THE ORIGINAL 2026-11-26 HEADER FOLLOWS, FOR ITS MEASUREMENTS ONLY ---

   TARGET 357 words. BEST BUILT 339 words, 208 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py): 137 register-only (`R') rows, 30 `X', 31
   target-only and 10 candidate-only. 1 member, 357 words (dngfam) -- no
   replication value.

   VERDICT: LENGTH, 18 words short, AND EVERY MISSING WORD IS A SPILL
   RELOAD. This is not a shape fault. The two instruction streams agree on
   the dispatch, all six arms, the jump-table arm order, both loops, the
   magic divide and the `abssi2' trio; the entire delta is that the TARGET
   KEEPS FOUR VALUES IN MEMORY AND THIS BODY KEEPS TWO.

     target frame -0x58:  args 0x20 + vars 0x10 (3 slots) + 10 saves 0x28
     built  frame -0x50:  args 0x20 + vars 0x08 (2 slots) + 10 saves 0x28

   The target spills `o' (sp+0x20), `dx' (sp+0x24), `dy' (sp+0x28) AND the
   parameter `b', which goes to its own incoming argument home at sp+0x5C
   (`sw $a1, 0x5C($sp)' in the prologue, then eleven `lw $t0, 0x5C($sp)'
   reloads through $t0). This body spills only `dx' and `dy' and keeps `o'
   in $s7 and `b' in $fp. Listing the target-only words confirms it: they
   are `lw $t0, 0x20($sp)' x5, `lw $t0, 0x5C($sp)' x4, the two extra
   prologue `sw's, three load-delay `nop's and the two `sw's of the spill
   itself. Remove the spills and the bodies are the same program.

   THE ARITHMETIC, from a single-function `-da' probe of THIS body
   (`probe.c.lreg' plus the `;; 25 regs to allocate:' line of
   `probe.c.greg'). `global.c' ranks on `floor_log2(n_refs)*n_refs/
   live_length' and there are exactly NINE call-preserved registers:

     pseudo 87 = `n'   36 refs /  35 insns /  1 call   5*36/35  = 5.143  $s0
     pseudo 83 = `q'   12 refs /  33 insns /  2 calls  3*12/33  = 1.091  $s1
     pseudo 90 = `i'   16 refs /  80 insns /  5 calls  4*16/80  = 0.800  $s2
     pseudo 84 = `s'   23 refs / 199 insns /  8 calls  4*23/199 = 0.462  $s3
     pseudo 92 = `ax'   7 refs /  31 insns /  2 calls  2* 7/31  = 0.452  $s4
     pseudo 93 = `ay'   7 refs /  32 insns /  2 calls  2* 7/32  = 0.438  $s5
     pseudo 80 = `p'   33 refs / 536 insns / 10 calls  5*33/536 = 0.308  $s6
     pseudo 85 = `o'   13 refs / 139 insns /  5 calls  3*13/139 = 0.281  $s7
     pseudo 81 = `b'   28 refs / 432 insns /  8 calls  4*28/432 = 0.259  $fp
     pseudo 94 = `dx'   5 refs / 125 insns /  5 calls  2* 5/125 = 0.080  SPILL
     pseudo 95 = `dy'   5 refs / 133 insns /  5 calls  2* 5/133 = 0.080  SPILL

   `o' and `b' are the eighth and ninth, i.e. the last two to fit. For the
   target's allocation this body needs **TWO MORE call-crossing allocnos
   ranked above 0.281**, which pushes `o' and `b' out. The gap is enormous
   (anything above 0.281 does it), so this is not a near-miss on a number --
   it is two values the source has that this body does not.

   WHERE THE TWO MISSING VALUES SHOW IN THE LISTING. In the case-0 search
   loop the target holds FOUR quantities where this body holds two:

     target:  addiu $s2, $v1, 0x20   /  andi $s1, $s2, 0xFFFF   (x_raw, x)
              addiu $s4, $v0, 0x20   /  andi $s0, $s4, 0xFFFF   (y_raw, y)
     built:   addu  $17, $17, 32     /  andi $17, $17, 0xffff    (one reg)

   and at the +0x72/+0x73 compare the target emits the THREE-word `abssi2'
   (`bgez $s2 / addu $s3, $s2, $zero / negu $s3, $s3', two registers) where
   this body emits the TWO-word form (`bgez $v1 / negu $v1, $v1', one
   register).

   **BUT NEITHER IS REACHABLE BY DECLARING MORE LOCALS, AND THAT IS THE
   MEASURED FINDING OF THIS PARK.** Three spellings of the raw/masked split
   all compile to the identical 339 words:

   | spelling                                               | words | rows |
   |--------------------------------------------------------|-------|------|
   | `u16 x, y;' truncating on assignment              KEPT |  339  | 208  |
   | `s32 x, y;' with `(u16)' casts at the call sites       |  339  | 211  |
   | `s32 xr, yr;' + `s32 x = (u16)xr;' (four locals)       |  339  | 211  |
   | separate loop counters for the two loops (FREE)        |  339  | 208  |

   The four-local form is byte-identical to the one-local form because the
   raw value DIES AT THE `and', so the allocator reuses its register -- the
   same coalescing that docs/matching-levers.md records for a plain copy
   ("`abssi2' NEEDS TWO DIFFERENT REGISTERS"), now measured for `and' as
   well. So the raw/masked split and the three-word `abs' are CONSEQUENCES
   of the higher pressure, not its cause: under the target's pressure reload
   has no free register to coalesce into. Chasing either one directly is a
   dead end, and this park exists to stop the next agent spending a run on
   it.

   WHAT I DID NOT SETTLE: where the two extra call-crossing values come
   from. The one hypothesis I could not test cheaply is that the target
   takes the ADDRESS of `b' somewhere, which would make `assign_parms' keep
   it in its stack home from the start (that is the one mechanism that puts
   a register-passed parameter in memory without reload choosing to) and
   free a register that then changes every later decision. I state that as a
   HYPOTHESIS: the prologue `sw $a1, 0x5C($sp)' is equally consistent with
   an ordinary reload spill, and I have no second witness.

   IT OWNS A JUMP TABLE AND THE ARM ORDER IS DIRECTLY VERIFIED.
   jtbl_s03_80024008, 6 words = 6 cases + 0 pad, dispatch bound 6, 5
   distinct targets (tools/decomp/jtcheck.py). Entries 1 and 2 SHARE an arm
   (both .Ls03_8002439C), so cases 1 and 2 are written as adjacent labels on
   one body. A standalone `tools/cdkgcc -S' of this source emits

     .rdata / .align 3 / $L34: .word $L5, $L17, $L17, $L27, $L29, $L31

   and those labels occur in `.text' in the order $L5 < $L17 < $L27 < $L29 <
   $L31, which is the target's .148 < .39C < .4D4 < .518 < .53C with the
   same shared second entry. **The arm order is correct**; `ovlverify' is
   blind to this and would report the same numbers for a wrong order.

   STRUCTURE (all of it confirmed by the matching words):
   The bank's six-state cutscene director, dispatched on `*(s16 *)(p + 0xA)'
   after an unconditional `*(s16 *)(p + 0x50) -= 1'. Before the switch it
   resolves `s = *(u8 **)p', `o = *(u8 **)(s - 0x14)', `w = s - 0x20' and a
   pair of step deltas out of the facing table
   (`D_8006CCD8[(*(u16 *)(s + 0x2A) >> 9) & 7]' and the same index into
   D_8006CCE8), and in state 1 only it advances `b' by its own velocity half
   and re-grounds its z with func_800BCB04. State 0 asks func_800A05A4 for a
   target slot; with none it walks up to two facing steps looking for a free
   cell with func_800A4688, parks the reached cell in s+0x72/+0x73 and seeds
   `p + 0x50' with `max(|dx|,|dy|) * 12' and b's velocity with
   `(delta << 22) / 12' -- the divisor is 12 and that is PROVEN, not
   guessed: the magic is 0x2AAAAAAB with a post-shift of 1, which is
   `ceil(2^33/12)', where /6 would take the same magic with no post-shift.
   States 1 and 2 share one arm that spawns three 0x201 nodes running
   func_s03_800245B4 with func_s03_80024A1C as their renderer. State 3
   notifies func_8009CE1C, state 4 waits out the timer, state 5 tears the
   actor down through D_8008346C / D_800814A0.

   DONORS: `dngcallee.py' found func_s34_80024020 (9/14 symbols) and
   func_s12_80024020 (9/14); `dngtwin --unit s03' found NOTHING for any stub
   in this unit. func_s12_80024020 (csrc/ovl_dng_s12.c, 524 words) is the
   one to read -- same `s'/`o'/`w' dispatcher skeleton, same six-state
   switch, same state-5 teardown, and its header carries the
   func_8003FD64/func_8004491C spawn idiom. Its frame (-0x50, 10 saves
   including $fp) is one 8-byte step from this one's; func_s34_80024020 owns
   a table at the SAME address with six distinct arms and is 326 words.

   AN ARITY/TYPE ALIAS IS LOAD-BEARING HERE. func_800A4688's real definition
   (csrc/ovl_dungeon_8009F644.c:4167) is
   `s32 func_800A4688(u16 px, u16 py, u16 face, u16 ang, s32 flag)', and
   that signature CANNOT produce this call site: arguments 3 and 4 arrive as
   `sll 16'/`sra 16' and a bare `lh', which are s16 conversions, where a u16
   parameter would emit `andi 0xFFFF'. The park declares
   `s32 func_800A4688h(u16, u16, s16, s16, u32) __asm__("func_800A4688");'
   -- the project's standard remedy, which leaves the landed definition
   alone. */
#include "common.h"

s32 rand(void);
UnkNode *func_8003FD64(s32, void *);
s32 func_8004491C(UnkNode *, u32);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A4688h(u16, u16, s16, s16, u32) __asm__("func_800A4688");
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
void func_s03_800245B4(u8 *p);
s32 func_s03_80024A1C(u8 *arg0);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u32 D_800814A0;

void func_s03_80024020(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    u8 *s;
    u8 *o;
    u8 *w;
    u8 *q;
    u8 *g;
    u16 x;
    u16 y;
    s32 i;
    s32 k;
    s32 ax;
    s32 ay;
    s32 dx;
    s32 dy;
    s32 e;
    s32 f;

    s = *(u8 **)p;
    o = *(u8 **)(s - 0x14);
    k = (*(u16 *)(s + 0x2A) >> 9) & 7;
    dx = D_8006CCD8[k];
    dy = D_8006CCE8[k];
    w = s - 0x20;
    if (*(s16 *)(p + 0xA) == 1)
    {
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        k = (s16)func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                               *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
        if (k < 0x200)
        {
            *(s16 *)((u8 *)b + 0xA) = k;
        }
    }
    *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) - 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        *(s32 *)(s + 0x60) =
            func_800A05A4(s, o[0x24], o[0x25], *(s16 *)(s + 0x2A), (s16)func_800A3820(3));
        if (*(s32 *)(s + 0x60) == 0)
        {
            i = 0;
            ay = 0;
            ax = 0;
            do
            {
                x = (o[0x24] + ax) * 0x40 + 0x20;
                y = (o[0x25] + ay) * 0x40 + 0x20;
                if ((s16)func_800A4688h(x, y, func_800BCB04(x, y, -0x400),
                                        *(s16 *)(s + 0x2A), *(u32 *)(s + 0x60)) != 0)
                {
                    break;
                }
                do
                {
                    do
                    {
                        __asm__("" ::"r"(x));
                    } while (0);
                } while (0);
                __asm__("" ::"r"(y));
                i++;
                ay += dy;
                ax += dx;
            } while (i < 2);
            s[0x72] = o[0x24] + dx * i;
            s[0x73] = o[0x25] + dy * i;
        }
        else
        {
            g = *(u8 **)(*(u8 **)(s + 0x60) - 0x14);
            s[0x72] = g[0x24];
            s[0x73] = g[0x25];
            if ((*(u16 *)(g + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s16 *)(p + 0xA) = 3;
                break;
            }
        }
        k = *(s8 *)(s + 0x72) - o[0x24];
        f = *(s8 *)(s + 0x73) - o[0x25];
        if (p)
        {
            i = __builtin_abs(k);
        }
        else
        {
            i = __builtin_abs(k);
        }
        e = __builtin_abs(f);
        if (i < e)
        {
            i = e;
        }
        *(s16 *)(p + 0x50) = i * 12;
        b->unk_00 = (o[0x24] * 0x40 + 0x20) << 16;
        b->unk_04 = (o[0x25] * 0x40 + 0x20) << 16;
        b->unk_0C = (dx << 22) / 12;
        b->unk_10 = (dy << 22) / 12;
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
    case 2:
        b->unk_14 += 0x100;
        f = 0;
        if (*(s32 *)(s + 0x60) == 0)
        {
            f = -1;
        }
        for (k = 2; k >= 0; k--)
        {
            n = func_8003FD64(0x201, D_80083498);
            if (n != NULL)
            {
                n->unk_10 = (u32)func_s03_800245B4;
                func_8004491C(n, (u32)func_s03_80024A1C);
                q = (u8 *)n + 0x20;
                *(s16 *)(q + 0x52) = *(u16 *)(p + 0x50);
                *(s16 *)(q + 0x54) = f;
                *(s16 *)(q + 0x4C) = rand() & 0xFFF;
                *(s16 *)(q + 0x4E) = *(u16 *)((u8 *)b + 0x14);
                *(s32 *)(q + 0x4) = b->unk_00;
                *(s32 *)(q + 0x8) = b->unk_04;
                *(s32 *)(q + 0xC) = 0;
                *(s32 *)(q + 0x10) = *(s32 *)(q + 0x1C) = b->unk_0C;
                *(s32 *)(q + 0x14) = *(s32 *)(q + 0x20) = b->unk_10;
                *(s32 *)(q + 0x18) = *(s32 *)(q + 0x24) = 0xFFFD0000;
                *(s16 *)(q + 0x50) = *(u16 *)((u8 *)b + 0xA);
                *(u8 **)((u8 *)n + 0x20) = p;
                *(s16 *)(q + 0x56) = *(u16 *)(p + 0xA) - 1;
            }
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            *(s16 *)(p + 0x50) = 5;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            if (*(s32 *)(s + 0x60) == 0)
            {
                *(s16 *)(p + 0xA) = 3;
            }
        }
        break;
    case 3:
        if (*(s32 *)(s + 0x60) != 0)
        {
            func_8009CE1C(*(u8 **)(s + 0x60), 0x10, *(u8 *)(p + 0x9), 4, *(s16 *)(s + 0x2A),
                          (u32)s, 2);
        }
        *(s16 *)(p + 0x50) = 0x10;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 4:
        if (*(s16 *)(p + 0x50) <= 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if ((*(s16 *)(p + 0x52) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x52) = *(u16 *)(p + 0x52) & 0x7FFF;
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
