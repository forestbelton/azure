/* PARK: func_s17_800259D8, csrc/ovl_dng_s17.c, agent-h318 (brief h313),
   batch 36.  Previous parks: agent-h390 at 791/13, agent-h217 at 791/25.

   TARGET 791 WORDS.  BEST BUILT 791 WORDS, 13 ALIGNED DIFFERENCES -- the
   SAME 13 h390 left, byte for byte.  **I MOVED NO ROWS.  What I did is
   retract h390's mechanism, which was pointing the next agent at the wrong
   pass, and answer the question h390 marked as its open assumption.**
   Partition: 7 register-only, 0 immediate, 0 OPCODE, 6 position, 0 branch.
   1 member (tools/decomp/dngfam.py) -- no replication value.

   THE BODY IS UNCHANGED FROM h390's.  Its account of what the body says and
   what it bought (791/25 -> 791/13 on an `s32 k' read in both arms plus one
   statement swap, which made the branch-target arm byte-exact) is correct
   and I re-measured the headline figure: 791/13 from the spliced unit and
   791/13 from an `onefunc' standalone, identical rows.

   ==== THE RESIDUE, AND WHAT IT ACTUALLY IS

       R 218  lh v0,2(s6)     | lh $v1, 0x2($s6)
       R 219  lh v1,2(s1)     | lh $a0, 0x2($s1)
       R 220  lh a0,128(s4)   | lh $v0, 0x80($s4)
       R 221  subu v0,v0,v1   | subu $v1, $v1, $a0
       + 222  bgez v0,...     |                      <- abs, 3 slots EARLY
       + 223  move v1,v0      |
       + 224  negu v1,v1      |
       R 225  sll v0,a0,0x2   | sll $v0, $v0, 2
       -      (225/226/227)   | bgez $v1 / nop / negu $v1, $v1
       R 247  mflo v0         | mflo $v1
       R 249  sh v0,124(s4)   | sh $v1, 0x7C($s4)

   **THE ABS IS NOT IN PLACE, AND THAT IS THE WHOLE FAULT.**  The target's
   abs is `bgez $v1 / nop / negu $v1, $v1' -- operand and result are the SAME
   register, so the branch's delay slot has nothing to fill it and takes a
   `nop'.  The built's is `bgez v0 / move v1,v0 / negu v1,v1' -- operand $v0,
   result $v1, so the copy fills the slot.  Both are three words, which is
   why the body is already the right length; the three-way $v0/$v1/$a0
   rotation on the arm's loads and the quotient register are the same fault
   seen from the other end.

   ==== RETRACTED: "the abs and the `lh ee' TIE AT sched AND THE LOAD WINS"

   h390's section 2 said `abssi2' declares no `type' attribute, scores 0 on
   `potential_hazard', and so "A LOAD THEREFORE BEATS AN `abs' IN EVERY
   PRIORITY TIE, IN BOTH DIRECTIONS OF THE SORT", and concluded that only
   `adjust_priority''s boost can break it.  **Measured against the dumps for
   the fall-through arm (basic block 14), that is wrong twice.**  Its proof
   is left standing where it is right: priority really is
   `1 + loads strictly upstream', verified again here, and the abs and the
   `lh ee' really are both priority 2.

   (i) **AT sched2 THERE IS NO TIE AT ALL.**  `.sched2' block 14 reads
       `;; ready list at T-2: 377', the abs ALONE -- `lh ee' is not even
       ready at that cycle.  The emitted code comes from sched2, so the
       emitted order in this block is settled by the dependence chain that
       register allocation created, NOT by any ready-list contest.
   (ii) **AT sched1 THE HAZARD IS NOT A PER-UNIT CONSTANT.**  In the parked
       body `.sched1' block 14 reads `ready list at T-2: 377 (2) 389 (2),
       now 389 377' with **no hazard message printed at all** -- the load
       won on `rank_for_schedule''s LUID tie-break, not on `potential_hazard'.
       In the cell below where the arm's two statements are swapped, the same
       cycle reads `insn 377 has a greater potential hazard, now 377 389' and
       **the ABS wins** -- the same two insns, the opposite verdict.  So
       `potential_hazard' depends on the cycle's unit reservation state, and
       h390's "in both directions of the sort" claim does not hold.
   (iii) `rank_for_schedule' has a THIRD key that no sweep in this park has
       used: between priority and LUID it classifies each candidate against
       `last_scheduled_insn' -- class 3 (independent, or latency 1), class 2
       (anti/output dependent), class 1 (data dependent) -- and the HIGHER
       class sorts to the front.  At T-2 `last_scheduled_insn' is the arm's
       bare `j', which has no data producers, so both candidates are class 3
       here; but this is the key to reach for in any block whose tail reads
       one of the candidates.

   ==== THE CAUSE: local-alloc's `combine_regs' CANNOT TIE A CROSS-BLOCK DEST

   From `.lreg' and `.greg' for this body, not inferred:

       Register 93  used 4 times across 10 insns; GR_REGS or none.
       Register 213 used 2 times across 4 insns in block 14; GR_REGS or none.
       ;; 93 preferences: 3        (= $v1)
       ;; 94 preferences: 2        (= $v0)
       ;; 93 conflicts: ... 2 ...  (so 93 CANNOT take $v0)

   Pseudo 93 is `dd', pseudo 213 is the arm's subtraction temp, pseudo 94 is
   `ee'.  **213 is block-local (".. in block 14"); 93 is not** -- it is set
   in both arms and divided in the join.  `local_alloc' marks a pseudo
   eligible only when `reg_basic_block[i] >= 0 && reg_n_deaths[i] == 1', and
   `combine_regs' then refuses any tie whose destination is ineligible
   (`sreg >= FIRST_PSEUDO_REGISTER && reg_qty[sreg] == -1', local-alloc.c).
   So `(set 93 (abs 213))' CANNOT tie, local-alloc gives 213 the first free
   register ($v0) before global-alloc has even looked at 93, 93 then
   conflicts with $v0 and takes its preference $v1 -- and the abs is not in
   place.  **The same refusal, on the same line of local-alloc.c, is the
   whole of what is left on func_s56_8002616C's park.  It is one mechanism
   with two witnesses.**

   It also explains the rotation h390 could not place: `lh $v0,0x80($s4)' and
   `sll $v0,$v0,2' share a register in the target because the index load's
   pseudo is tied to the shift's, and h390's `k' -- assigned in BOTH arms, so
   cross-block -- is refused that tie, which is why the built's `lh' lands in
   $a0 and the shift in $v0.  **`k' is simultaneously what bought 25 -> 13
   and what blocks the tie.**

   ==== THE QUESTION h390 MARKED AS AN ASSUMPTION IS ANSWERED: YES

   h390 wrote: "Marked as an ASSUMPTION: I have NOT established that jump2's
   merge depth can be controlled from the source here."  **It can, and the
   rule is exact.**  `find_cross_jump (e1, e2, minimum, f1, f2)' is called
   with `minimum = 2' (jump.c:2151, :2203, :2234), decrements `minimum' once
   per MATCHING insn, and the merge happens only at

       if (minimum <= 0 && last1 != 0 && last1 != e1)      -- jump.c:2754

   -- so **cross-jumping needs TWO matching insns.**  `minimum' is reduced by
   one more only in two cases it names: when the walk reaches a CODE_LABEL,
   and when the merge would feed a jump-around-jump.

   READ THE TARGET AGAINST THAT RULE AND IT IS CONSISTENT TO THE WORD.  The
   target's two arms are
       arm 1 (fall-through): ... sll, addu, lh $v0,0x28($v0), ABS, j
       arm 2 (.Ls17_80025D70): ... sll, addiu, addu, lhu $v0,0x2($v0), ABS
   and the join at .Ls17_80025DA4 holds `sra', `abs(ee)', `div', `mflo', `sh'.
   Walking back from the join the arms match in **exactly one** insn -- the
   `abssi2' -- and the insn before it differs (`lh ... 0x28' against
   `lhu ... 0x2').  One match: `minimum' goes 2 to 1, never reaches 0, **no
   cross jump**, and both abs triples survive.  That is why the ROM is 791.
   h390's five duplicated-division cells put `abs(ee)', `div', `mflo', `sh'
   into the arms as well, which makes the matching tail two or more insns,
   trips the merge, and costs the 4 words -- every time, which is exactly
   what h390 measured (786/46, 787/46, 787/46, 787/38, 787/34).  **So the
   division must stay SHARED in the join, as it already is in this body.**

   ==== THE REMAINING CONTRADICTION, STATED PLAINLY

   The in-place abs needs `dd' BLOCK-LOCAL, which means the division must be
   in the arm, i.e. duplicated.  The 791-word length needs the division
   SHARED in the join, by the `minimum = 2' rule above.  `dd' cannot be both.
   **That is the open question and it is sharper than h390's, because it now
   names a PASS (local-alloc, not sched) and a LINE (the `reg_qty == -1'
   refusal) on each side.**

   **AND THE CURE FOR THE REGISTER HALF IS ALREADY IN THE LEVERS FILE, UNDER
   A HEADING THIS PARK NEVER SEARCHED.**  `docs/matching-levers.md:58406`,
   "A VARIABLE SET IN SEVERAL BLOCKS CAN NEVER BE TIED BY `combine_regs', SO
   AN IN-PLACE UPDATE OF IT COMES OUT AS TWO REGISTERS" -- `func_b57_80170A4C`,
   worth 8 words, same `reg_qty == -1' refusal, and its recorded cure is
   exactly row 3 of my table: **split the shared local into one per arm**,
   which "closed all eight rows at no word cost" there.  It also records the
   trap row 3 fell into, in its own words: "the order of the two statements is
   load-bearing for the WORD COUNT and the scope of `nn' is load-bearing for
   the REGISTERS, and they pull in opposite directions if you confuse them."
   **So the next cell is not a new idea, it is row 3 CROSSED WITH A STATEMENT
   ORDER that holds 791 words** -- per-arm index locals for the registers,
   plus whichever ordering of the index read, the subtraction and the table
   read keeps the length.  h390's table varies statement order with ONE shared
   `k'; mine varies the scope with ONE order.  Nobody has varied both.
   Three sessions of this park are a worked example of the batch brief's
   "spend two minutes grepping before you spend an hour sweeping": 32 priced
   spellings against a lever that was already written down.

   WHAT I DID NOT ESTABLISH, AND IT IS THE NEXT THING TO READ:
   `dd' is allocated by **global_alloc**, not local-alloc, and `.greg'
   already prefers it $v1 -- the register the target uses.  Whether
   global.c's `find_reg' or `expand_preferences' can be made to give the
   arm's subtraction temp the same $v1 (which would put the abs in place with
   `dd' still cross-block, dissolving the contradiction) is **UNREAD BY ME**.
   **But a sibling read `find_reg' the same day: docs/matching-levers.md's
   "find_reg SCANS THE HARD REGISTERS TWICE, AND PASS 0 SKIPS EVERY REGISTER
   A LOWER-PRIORITY CONFLICTING ALLOCNO PREFERS" (agent-h320,
   func_s66_8002401C).**  Its point 1 -- that pushing an allocno off a
   register needs only some LOWER-PRIORITY CONFLICTING allocno to prefer that
   register, not a hard conflict -- and its point 2 -- that one preference can
   move TWO allocnos, so a rotation is one fault and not three -- are exactly
   the shape of this residue.  **CAVEAT I DID CHECK: that entry is about
   `global_alloc', and the arm's subtraction temp (pseudo 213) is BLOCK-LOCAL,
   so it is allocated by `local_alloc''s `find_free_reg', a different
   function, before global_alloc runs at all.**  So read it for `dd' (93) and
   for the quotient, and read local-alloc's own `find_free_reg' and
   `qty_compare' order for 213.  Do not assume the global-alloc rules transfer
   to a block-local quantity -- that confusion is what this park has already
   paid for twice.
   Every spelling this park has tried in three sessions -- h217's 21,
   h390's 9, my 2 -- is a SCHEDULING spelling.  The register ladder has not
   been walked, and the batch brief's row for "all register-only, and `.greg'
   prints no `;; preferences:' line" does not apply here, because `.greg'
   DOES print one and it is already correct.

   ==== CELLS I MEASURED (aligndiff --breakdown; from the 791/13 body)

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | the body as parked by h390                              |  791  |  13  |
   | FALL-THROUGH arm's `ee'/`dd' swapped, else arm kept      |  791  |  13  |
   | each arm given its OWN block-scope index local           |  792  |  23  |

   Row 2 is the ASYMMETRIC swap -- h390's table only ever swaps BOTH arms
   together -- and it is **INERT, byte-identical to row 1**, even though it
   flips the sched1 pick order in the arm (see (ii) above).  That is the
   cleanest demonstration in this park that sched1 is not the pass that
   decides this residue.
   Row 3 is the direct test of the `combine_regs' tie: per-arm block-scope
   index locals DO make the index pseudo block-local, and the arm's first
   load correctly becomes `lh $v1, 0x2($s6)' -- row 218 disappears -- but the
   abs moves earlier again and a `nop' appears, so it is a word long at
   792/23.  Keep it in mind as a HALF: it fixes a register row no other
   spelling has fixed, and the batch brief's "a fix can be worse alone and
   necessary in combination" row is the reason not to discard it.

   ==== CARRIED FROM h390 AND h217, NOT RE-MEASURED BY ME

   All of h390's "CARRIED ... NOT RE-MEASURED" list stands unchanged: the
   0x20-byte stack copy needing a `u8 *sr' source local; the step table as
   4-byte structs; `s32 ee' not `s16'; case 2's 7-state retirement block
   written TWICE; case 7's counter store through an array ref; case 6's
   single `*(u8 **)(r + 0x60)' read with the -0x14 read first; case 3's +0x3C
   store written third; the o/n/m head triple; the
   `(((u16 *)r)[0x15] >> 9) & 0x7' array ref; the nested-if func_8003DF74
   gate; the three descending c[0xE], c[0xD], c[0xC] byte stores; the
   `e[0x24] + *(u8 *)&D_8006CCD8[k]' byte lookup; the second inline
   `*(u8 **)(r + 0x60)'; and the `*(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1'
   bump.  The residue is inside 12 words of case 1, so none is in play.
   So is h390's "RE-PRICED AND STILL FLAT" note on h217's unmeasurable list.

   PROTOTYPE / ARITY -- CARRIED FROM h390, RE-CHECKED BY GREP, NOT ASSUMED:
   func_s17_80024098 is called with THREE arguments at one site here while
   its landed definition higher in this unit takes TWO, so the unit needs
   `void func_s17_80024098_3(u8 *, u8, u8 *) __asm__("func_s17_80024098");'.
   There is **ONE** landed precedent with the identical shape, not eleven:
   csrc/ovl_dng_s20.c:126 against a two-argument definition at :1721, used at
   :451.  The landed two-argument func_s17_80024098 still measures 60 words /
   0 differing with the alias in the declaration block -- in my gate, not
   assumed.  **I touched no prototype, arity, alias, `const' or width, and
   added no shared struct field.**

   OWNS jtbl_s17_80024078 -- 8 words, 8 cases + 0 pad, minval 0, 8 distinct
   targets, no default arm (the range-check beqz targets the function exit).
   The ROM arm labels ascend (80025AD0 < 80025B50 < 80026018 < 800261D8 <
   8002634C < 80026498 < 800264B4 < 8002659C), so entry-address order is
   ascending case order and the arms are written 0..7 with case 0 falling
   through into case 1.  **CARRIED FROM h217's standalone compile, NOT
   RE-MEASURED BY ME EITHER** -- I changed nothing that adds, removes,
   reorders or re-gates an arm, and the word count is unchanged at 791.  This
   body did not reach 0, so the "settle arm order by a standalone
   `tools/cdkgcc -S' before handing back" rule did not trigger; it MUST be
   run before this body is ever landed.

   THE TWIN IS func_s20_80024064 in csrc/ovl_dng_s20.c, LANDED at 488 words
   with a nine-row priced fact table -- the same actor in another bank (same
   o/n/m head, same switch on *(s16 *)(p + 0xA), same case 0 fall-through,
   same func_8003DF74 gate with the nested 0x8000 retest, same
   `(**(u16 **)(p + 0x4) & 0x80)' guard, same func_8004491C and D_80045340
   dress block, same `*(u8 **)(o + 0x60)' arms with D_800DDC40 and the
   D_8006CCD8 / D_8006CCE8 byte pair, same D_8008346C, p-0x2 and D_800814A0
   retirement).

   WHAT IT DOES.  The eight-state driver of a summoned actor.  State 0 paints
   the slot grey, sets its 0x1000 scale pair, copies the 12-byte
   D_s17_80026634 record onto the payload at +0xA2 and publishes it at
   s->unk_08, then latches the owner's facing (bits 9..11 of r[0x2A]) at +0x80
   and falls through.  State 1 asks func_8003DF74 for the spawn offset, seeds
   the mover from the owner, and then -- if the owner has a target at r+0x60 --
   aims at it, reading the per-facing step from the 0x20-byte D_s17_80024058
   table copied onto the stack, or else aims straight ahead; it ends by
   spawning eight 0x12 nodes stepped by func_s17_80025814 and drawn by
   func_s17_80024704.  State 2 integrates the aim over the remaining +0x7C
   frames, retiring to state 7 when the target goes away or func_800A4778
   says the tile is blocked, and to state 3 when the count runs out.  State 3
   spawns the single 0x12 node that func_s17_80025470 steps and
   func_s17_80024FD4 draws.  State 4 fades the slot over 30 frames by
   (0x1E - n) scaled by 0x80 and by 0xE0, both over 0x1E, while spawning four
   0xE02020 particles a frame through func_s17_80025338.  State 5 waits on
   +0x88.  State 6 raises 0x10000000 on the target's +0x1C, pulses its colour
   for 0x47 frames and then calls func_s17_80024098.  State 7 counts 0xF
   frames and clears D_8008346C, the node redraw bit and D_800814A0.

   ==== WHAT THIS PARK'S SWEEPS HELD CONSTANT

   All 32 priced spellings across three sessions hold the REGISTER ALLOCATION
   fixed and vary only what the scheduler sees: statement order, which local
   exists, how many sets it has, and whether the division is duplicated.  The
   residue is 7 register-only rows and 6 position rows derivative of them, and
   `.sched2' says there is no contest in that block to win.  **The axis the
   table has never touched is the one the register ladder names: give
   global-alloc a reason to put the arm's subtraction temp and `dd' in the
   same register.**

   ==== GATE (agent-h318, 2026-11-27)

   ovlverify over all ELEVEN definitions in the unit, named literally on the
   command line (cfuncs: 11 definitions, 0 remaining stubs, so nothing is
   subtracted), with `func_s17_800259D8' asserted present in that DEFINITION
   list by name.  11 names, 11 rows, ten of them 0 differing:
   func_s17_80024098 60/0, func_s17_80024188 351/0, func_s17_80024704 21/0,
   func_s17_80024758 543/0, func_s17_80024FD4 21/0, func_s17_80025028 148/0,
   func_s17_80025278 48/0, func_s17_80025338 78/0, func_s17_80025470 233/0,
   func_s17_80025814 113/0, func_s17_800259D8 791 words / 12 differing
   (13 aligned).  relocheck NOT RUN (it needs a build).

   DECLARATIONS
   extern u8 D_s17_80026634[];
   extern u8 D_80026640[];
   extern u8 D_8002664C[];
   extern u8 D_80045340[];
   extern u8 D_800DDC40[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s32 D_8008346C;
   UnkNode *func_8003FC64(s32);
   u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
   s32 func_800A4778(u16, u16, s16, s32);
   s32 func_800A56E0(s32);
   void func_s17_80024098_3(u8 *, u8, u8 *) __asm__("func_s17_80024098");
   typedef struct UnkDngS17Step
   {
       u16 unk_00;
       u16 unk_02;
   } UnkDngS17Step;
   END DECLARATIONS
*/
void func_s17_800259D8(u8 *p, UnkVec *v, u8 *c)
{
    u16 out[3];
    UnkDngS17Step t[8];
    UnkNode *n;
    UnkNode *n2;
    u8 *r;
    u8 *b;
    u8 *m;
    u8 *e;
    u8 *q;
    u8 *u;
    u8 *mv;
    s32 i;
    s32 dd;
    s32 ee;
    s32 k;
    s32 f;
    u8 *sr;

    r = *(u8 **)p;
    sr = (u8 *)D_s17_80024058;
    memcpy(t, sr, 0x20);
    n = (UnkNode *)(r - 0x20);
    b = (u8 *)n->unk_08;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)(c + 0xC) = 0x808080;
        *(s16 *)(c + 0x1E) = 0x1000;
        *(s16 *)(c + 0x1C) = 0x1000;
        memcpy(p + 0xA2, D_s17_80026634, 0xC);
        *(u32 *)(c + 0x8) = (u32)(p + 0xA2);
        D_80026664 = 1;
        *(s16 *)(p + 0x80) = (((u16 *)r)[0x15] >> 9) & 0x7;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        /* fallthrough */
    case 1:
        if (func_8003DF74((u8 *)((UnkSlot *)n->unk_0C)->unk_08, (UnkSlot *)n->unk_0C, (s16 *)out,
                          0) == NULL)
        {
            if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
            {
                break;
            }
        }
        *(s16 *)((u8 *)v + 0x2) = *(u16 *)(b + 0x2);
        *(s16 *)((u8 *)v + 0x6) = *(u16 *)(b + 0x6);
        *(s16 *)((u8 *)v + 0xA) = *(u16 *)(b + 0xA);
        if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
        {
            *(s16 *)((u8 *)v + 0x2) += out[0];
            *(s16 *)((u8 *)v + 0x6) += out[1];
            *(s16 *)((u8 *)v + 0xA) += out[2];
        }
        else
        {
            *(s16 *)((u8 *)v + 0xA) -= 0x40;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if ((p[0x7A] & 0x4) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(c + 0x10) = 0x20;
            c[0xE] = 0x80;
            c[0xD] = 0x80;
            c[0xC] = 0x80;
            *(u16 *)(c + 0x14) |= 0xC;
            p[0x7A] |= 0x4;
        }
        if (*(u8 **)(r + 0x60) != NULL)
        {
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            *(s16 *)(p + 0x74) = *(u16 *)(m + 0x2);
            *(s16 *)(p + 0x76) = *(u16 *)(m + 0x6);
            *(s16 *)(p + 0x78) = *(u16 *)(m + 0xA) - D_800DDC40[(*(u8 **)(r + 0x60))[0x13]] - 0x60;
            e = *(u8 **)(r - 0x14);
            p[0xAE] = e[0x24] + *(u8 *)&D_8006CCD8[*(s16 *)(p + 0x80)];
            p[0xAF] = e[0x25] + *(u8 *)&D_8006CCE8[*(s16 *)(p + 0x80)];
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            if (*(s8 *)(r + 0x72) != e[0x24])
            {
                k = *(s16 *)(p + 0x80);
                dd = __builtin_abs(*(s16 *)((u8 *)v + 0x2) - *(s16 *)(m + 0x2));
                ee = ((s16 *)t)[k * 2];
            }
            else
            {
                k = *(s16 *)(p + 0x80);
                dd = __builtin_abs(*(s16 *)((u8 *)v + 0x6) - *(s16 *)(m + 0x6));
                ee = (s16)t[k].unk_02;
            }
            *(s16 *)(p + 0x7C) = dd / __builtin_abs(ee);
        }
        else
        {
            *(s16 *)(p + 0x7C) = 0x80;
            *(s16 *)(p + 0x74) =
                *(u16 *)((u8 *)v + 0x2) + (t[*(s16 *)(p + 0x80)].unk_00 << 7);
            *(s16 *)(p + 0x76) = *(u16 *)((u8 *)v + 0x6) +
                                 t[*(s16 *)(p + 0x80)].unk_02 * *(u16 *)(p + 0x7C);
            *(s16 *)(p + 0x78) = *(u16 *)(r + 0x88) - 0x50;
        }
        *(s32 *)((u8 *)v + 0xC) = (s16)t[*(s16 *)(p + 0x80)].unk_00 << 16;
        *(s32 *)((u8 *)v + 0x10) = t[*(s16 *)(p + 0x80)].unk_02 << 16;
        *(s32 *)((u8 *)v + 0x14) = ((*(s16 *)(p + 0x78) << 16) - v->unk_08) / *(s16 *)(p + 0x7C);
        *(s16 *)(p + 0x84) = 0;
        *(s16 *)(p + 0x9C) = 0x37;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        for (i = 0; i < 8; i++)
        {
            n2 = func_8003FC64(0x12);
            if (n2 != NULL)
            {
                q = (u8 *)n2 + 0x20;
                *(u32 *)(q + 0x38) = (u32)r;
                *(u32 *)(q + 0x44) = (u32)v;
                *(u32 *)(q + 0x48) = (u32)c;
                *(u32 *)(q + 0x4C) = (u32)p;
                n2->unk_10 = (u32)func_s17_80025814;
                func_8004491C(n2, (u32)func_s17_80024704);
                u = (u8 *)n2->unk_0C;
                *(s16 *)(u + 0x10) = 0x20;
                *(u16 *)(u + 0x14) |= 0xC;
                mv = (u8 *)n2->unk_08;
                *(s16 *)(q + 0xA) = (rand() & 0x7) + 0xC;
                *(s16 *)(q + 0xC) = rand() & 0xFFF;
                *(s16 *)(u + 0x16) = (rand() & 0xFF) << 4;
                *(s16 *)(u + 0x18) = (rand() & 0xFF) << 4;
                *(s16 *)(u + 0x1A) = (rand() & 0xFF) << 4;
                *(s32 *)(mv + 0x0) = *(s16 *)(q + 0xA) * func_80064584(*(s16 *)(q + 0xC)) << 4;
                *(s32 *)(mv + 0x4) = *(s16 *)(q + 0xA) * func_800644B8(*(s16 *)(q + 0xC)) << 4;
                *(s16 *)(mv + 0xA) = *(u16 *)((u8 *)v + 0xA);
                u = (u8 *)n2->unk_0C;
                *(s16 *)(u + 0x1E) = 0x1000;
                *(s16 *)(u + 0x1C) = 0x1000;
                u[0xE] = 0x80;
                u[0xD] = 0x80;
                u[0xC] = 0x80;
                memcpy((u8 *)n2 + 0x4C, D_80026640, 0xC);
                *(u32 *)(u + 0x8) = (u32)((u8 *)n2 + 0x4C);
            }
        }
        break;
    case 2:
        if (*(s16 *)(p + 0xA0) == 0)
        {
            *(s16 *)(p + 0xA0) = 1;
            p[0xAA] += 0x18;
        }
        else
        {
            *(s16 *)(p + 0xA0) = 0;
            p[0xAA] -= 0x18;
        }
        if ((s16)func_800A4778(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                               *(s16 *)((u8 *)v + 0xA), (s32) * (u8 **)(r + 0x60)) != 0)
        {
            *(s16 *)(p + 0xA) = 7;
            *(s16 *)(p + 0x84) = 0;
            c[0xE] = 0;
            c[0xD] = 0;
            c[0xC] = 0;
            break;
        }
        {
            if (*(u8 **)(r + 0x60) == NULL)
            {
                c[0xC] -= 4;
                c[0xD] -= 4;
                c[0xE] -= 4;
                if (c[0xC] == 0)
                {
                    *(s16 *)(p + 0x7C) = 1;
                }
            }
            if ((*(s16 *)(p + 0x7C) -= 1) <= 0)
            {
                if (*(u8 **)(r + 0x60) != NULL)
                {
                    *(s16 *)(p + 0xA) = 3;
                    *(s16 *)(p + 0x84) = 0;
                    m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
                    *(s16 *)((u8 *)v + 0x2) = *(u16 *)(m + 0x2);
                    *(s16 *)((u8 *)v + 0x6) = *(u16 *)(m + 0x6);
                    *(s16 *)((u8 *)v + 0xA) = *(u16 *)(p + 0x78);
                    func_800A56E0(0x300);
                    break;
                }
                *(s16 *)(p + 0xA) = 7;
                *(s16 *)(p + 0x84) = 0;
                c[0xE] = 0;
                c[0xD] = 0;
                c[0xC] = 0;
                break;
            }
            *(s32 *)((u8 *)v + 0xC) = ((*(s16 *)(p + 0x74) << 16) - v->unk_00) / *(s16 *)(p + 0x7C);
            *(s32 *)((u8 *)v + 0x10) =
                ((*(s16 *)(p + 0x76) << 16) - v->unk_04) / *(s16 *)(p + 0x7C);
            *(s32 *)((u8 *)v + 0x14) =
                ((*(s16 *)(p + 0x78) << 16) - v->unk_08) / *(s16 *)(p + 0x7C);
            v->unk_00 += *(s32 *)((u8 *)v + 0xC);
            v->unk_04 += *(s32 *)((u8 *)v + 0x10);
            v->unk_08 += *(s32 *)((u8 *)v + 0x14);
            break;
        }
    case 3:
        if (*(s16 *)(p + 0xA0) == 0)
        {
            *(s16 *)(p + 0xA0) = 1;
            p[0xAA] += 0x18;
        }
        else
        {
            *(s16 *)(p + 0xA0) = 0;
            p[0xAA] -= 0x18;
        }
        n2 = func_8003FC64(0x12);
        if (n2 != NULL)
        {
            q = (u8 *)n2 + 0x20;
            *(s16 *)(q + 0x2) = 0;
            *(u32 *)(q + 0x38) = (u32)r;
            *(u32 *)(q + 0x3C) = (u32) * (u8 **)(r + 0x60);
            *(s16 *)(q + 0xA) = 0xC;
            *(s16 *)(q + 0xC) = 0x8;
            *(u32 *)(q + 0x40) = (u32)p;
            *(s16 *)(q + 0xE) = 0;
            *(s16 *)(q + 0x10) = 0;
            *(s16 *)(q + 0x12) = 0;
            *(s16 *)(q + 0x1C) = 0;
            *(s16 *)(q + 0x1A) = 0x40;
            m = *(u8 **)(*(u8 **)(r + 0x60) - 0x18);
            n2->unk_10 = (u32)func_s17_80025470;
            func_8004491C(n2, (u32)func_s17_80024FD4);
            u = (u8 *)n2->unk_0C;
            *(s16 *)(u + 0x10) = 0x20;
            *(u16 *)(u + 0x14) |= 0xC;
            mv = (u8 *)n2->unk_08;
            *(s32 *)(mv + 0x0) = *(s32 *)(m + 0x0);
            *(s32 *)(mv + 0x4) = *(s32 *)(m + 0x4);
            *(s32 *)(mv + 0x8) =
                *(s32 *)(m + 0x8) - (D_800DDC40[(*(u8 **)(r + 0x60))[0x13]] << 15);
            u = (u8 *)n2->unk_0C;
            *(s16 *)(u + 0x1E) = 0x1000;
            *(s16 *)(u + 0x1C) = 0x1000;
            u[0xE] = 0x80;
            u[0xD] = 0x80;
            u[0xC] = 0x80;
            memcpy((u8 *)n2 + 0x4C, D_8002664C, 0xC);
            *(u32 *)(u + 0x8) = (u32)((u8 *)n2 + 0x4C);
        }
        *(s16 *)(p + 0xA) = 4;
        *(s16 *)(p + 0x84) = 0;
        break;
    case 4:
        *(s16 *)(p + 0x84) = *(u16 *)(p + 0x84) + 1;
        if (*(s16 *)(p + 0x84) < 0x1E)
        {
            c[0xC] = (0x1E - *(s16 *)(p + 0x84)) * 0x80 / 0x1E;
            c[0xD] = (0x1E - *(s16 *)(p + 0x84)) * 0x80 / 0x1E;
            c[0xE] = (0x1E - *(s16 *)(p + 0x84)) * 0xE0 / 0x1E;
            if (*(s16 *)(p + 0xA0) == 0)
            {
                *(s16 *)(p + 0xA0) = 1;
                p[0xAA] += 0x18;
            }
            else
            {
                *(s16 *)(p + 0xA0) = 0;
                p[0xAA] -= 0x18;
            }
            for (i = 0; i < 4; i++)
            {
                func_s17_80025338((UnkNode *)(p - 0x20), *(s16 *)(p + 0x80), 0xE02020,
                                  (rand() & 0xFF) | 0x80, 0, 0, 0);
            }
        }
        else
        {
            *(s16 *)(p + 0x84) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            *(u16 *)(c + 0x14) |= 0x80;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x88) != 0)
        {
            *(s16 *)(p + 0x84) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        *(s16 *)(p + 0x84) = *(u16 *)(p + 0x84) + 1;
        e = *(u8 **)(*(u8 **)(r + 0x60) - 0x14);
        *(s32 *)(*(u8 **)(r + 0x60) + 0x1C) |= 0x10000000;
        if (*(s16 *)(p + 0x84) >= 0x24)
        {
            e[0xC] += 2;
            e[0xD] += 2;
            e[0xE] -= 3;
        }
        else
        {
            e[0xC] -= 2;
            e[0xD] -= 2;
            e[0xE] += 3;
        }
        if (*(s16 *)(p + 0x84) >= 0x47)
        {
            e = *(u8 **)(*(u8 **)(r + 0x60) - 0x14);
            *(s32 *)(*(u8 **)(r + 0x60) + 0x1C) &= 0xEFFFFFFF;
            e[0xE] = 0x80;
            e[0xD] = 0x80;
            e[0xC] = 0x80;
            func_s17_80024098_3(*(u8 **)(r + 0x60), p[0x9], r);
            *(s16 *)(p + 0x84) = 0xD;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 7:
        f = *(u16 *)(p + 0x84);
        *(s16 *)(p + 0x84) = f + 1;
        if ((s16)f >= 0xF)
        {
            ((s16 *)p)[0x42] = f;
            if (D_80026664 == 0)
            {
                D_8008346C = 0;
                *(u16 *)(p - 0x2) |= 0x8000;
                D_800814A0 |= 0x8000;
            }
            else
            {
                D_80026664 = 0;
            }
        }
        break;
    }
}
