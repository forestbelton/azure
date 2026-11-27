/* PARK: func_s17_800259D8, csrc/ovl_dng_s17.c, agent-h390 (brief h313),
   batch 36. Previous park: agent-h217, batch 35, at 791/25.

   TARGET 791 WORDS. BEST BUILT 791 WORDS, 13 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py --breakdown; was 25). ovlverify reports 12
   differing unaligned. Partition: 7 register-only, 0 immediate, 0 OPCODE,
   6 position, 0 branch displacements.
   1 member (tools/decomp/dngfam.py) -- no replication value.

   WHAT CHANGED, AND IT IS ONE LOCAL. `*(s16 *)(p + 0x80)' is now read into
   an `s32 k' in BOTH arms of case 1's distance/step gate, and `k' is used
   for both table reads:

       k = *(s16 *)(p + 0x80);
       dd = __builtin_abs(... v+0x2 ... m+0x2 ...);
       ee = ((s16 *)t)[k * 2];

   `k' is therefore assigned TWICE, which is the whole point -- see below.
   The statements are also swapped so `dd' precedes `ee' in both arms.

   WHAT IT BOUGHT. The BRANCH-TARGET ARM (.Ls17_80025D70, case 1's
   `== e[0x24]' arm) is now BYTE-EXACT -- all eleven of its instructions, in
   the target's order and the target's registers. The remaining 13 rows are
   ALL in the fall-through arm plus the two `mflo'/`sh' words downstream of
   it. The previous park's "every differing word lies inside ONE 24-word
   region" is now ONE 12-word region.

   THE MECHANISM, SETTLED FROM sched.c AND THE sched1 DUMP. The previous park
   said "the real discriminator is still unknown" and "the tie-break is not
   INSN_LUID". Both halves of that are now answered, and the answer is
   `adjust_priority''s boost.

   1. `priority()' (sched.c in scratch/gcc-src/cdk-gcc-b18) walks LOG_LINKS,
      i.e. PRODUCERS, and takes `priority(x) + insn_cost(x) - 1'. With
      cost(load) = 2 and cost(every ALU insn) = 1, that reduces to a rule
      worth remembering:

          priority = 1 + (number of LOADS strictly upstream
                          in the longest producer chain)

      Verified against all 20 printed priorities across the two arms' blocks,
      every one exact. NOTE this CONTRADICTS tools/decomp/sched.py's own
      docstring, which says priority is "the longest path from the block
      START" -- it is the longest path WEIGHTED BY LOAD LATENCY, and a chain
      of ALU insns does not raise it at all.

   2. So in the fall-through arm the `abs' insn and the `lh' that loads `ee'
      BOTH come out at priority 2 and TIE. `schedule_select' only ever
      chooses within one priority group, and inside a group it takes the
      largest `potential_hazard'. `abssi2' in config/mips/mips.md sets NO
      `type' attribute, so it maps to no `define_function_unit' and its
      `potential_hazard' is 0, while a load sits on the "memory" unit and
      scores non-zero. **A LOAD THEREFORE BEATS AN `abs' IN EVERY PRIORITY
      TIE, IN BOTH DIRECTIONS OF THE SORT** -- `schedule_select' only moves
      the winner when it is not already `ready[0]', so the LUID order cannot
      rescue it. That is why 21 spellings all measured 25: none of them
      changed a priority or a unit.

   3. The ONLY thing that breaks such a tie is the `LAUNCH_PRIORITY'
      (0x7f000001) boost that `adjust_priority' hands an insn whose
      `birthing_insn_p' holds -- dest is a REG, live, and `reg_n_sets == 1'.
      `tools/decomp/sched.py --sched1' prints `(7f000001)' beside a boosted
      insn and the bare priority beside an unboosted one, so this is READ,
      not inferred. In the parked body:

          insn 376  `lh' -> `ee'   priority (2)    UNBOOSTED  (ee has 2 sets)
          insn 388  `abs' -> `dd'  priority (2)    UNBOOSTED  (dd has 2 sets)
          insns 365/368/370/381/385/387 (the temps)  (7f000001) BOOSTED

      This is the batch brief's row -- "every row left an accumulator
      three-times-assigned, and that is the thing that denies the scheduler's
      boost" -- at TWO assignments rather than three.

   4. The `k' local works by DENYING a boost, not granting one. `k' assigned
      in both arms makes the index load's dest a 2-set pseudo, so insn 365
      drops from (7f000001) to its bare priority 1. The `subu' (priority 2,
      boosted) then outranks it, is picked one cycle earlier and so EMITTED
      one slot LATER, which puts the index load between the `lh m+0x2' and
      the `subu'. That fills the load-delay slot the assembler was filling
      with a `nop', and the arm loses the word the branch-target arm's
      stolen `addiu' had been paying for. **A DENIED BOOST IS A LEVER IN ITS
      OWN RIGHT, and it is cheaper than any of the twenty-one spellings
      tried before it.**

   THE REMAINING FAULT, derived rather than guessed. The full target pick
   order for the fall-through arm is
   `jump, abs, lh ee, addu, sll, subu, lh k, lh m, lh v' (the scheduler runs
   backward, so emission is the reverse). Walking `rank_for_schedule' and
   `schedule_select' against it, that order needs FOUR boost states at once:

       `dd'            BOOSTED      -> exactly ONE assignment
       `ee'            not boosted  -> two assignments      (have it)
       the `subu' temp not boosted  -> two assignments
       the index temp  not boosted  -> two assignments      (have it, = `k')

   THREE OF THE FOUR ARE NOW SATISFIED. `dd' is the contradiction: the abs
   insn is emitted in BOTH arms, so a single assignment to `dd' requires the
   DIVISION to be duplicated -- and a duplicated division is measured below
   at 787 words, because jump2's cross-join then swallows the `abs(dv)' as
   well as the shared `abs(ee)/div/mflo/sh' tail. **THAT IS THE OPEN
   CONTRADICTION AND IT IS THE WHOLE OF WHAT IS LEFT.** It is also CONFIRMED
   rather than theorised: cell c10 below meets all four conditions and its
   fall-through arm comes out in the EXACT target order
   (`lh v+2, lh m+2, lh k, subu, sll, addu, lh ee' with the abs after) --
   it just pays 4 words to the cross-join.

   SO THE NEXT AGENT'S AXIS, stated plainly: find a spelling that gives `dd'
   ONE assignment while keeping ONE division, or a way to stop jump2 merging
   the two `abs(dv)' insns when the division is duplicated. Marked as an
   ASSUMPTION: I have NOT established that jump2's merge depth can be
   controlled from the source here; I only measured that it eats 4 words in
   every duplicated-division spelling I tried.

   OWNS jtbl_s17_80024078 -- 8 words, 8 cases + 0 pad, minval 0 (the dispatch
   is a bare sltiu $v0, $v1, 0x8 off `lh $v1, 0xA($s4)' with no subtraction),
   8 distinct targets, and the range-check beqz targets the function exit so
   there is NO default: arm. The ROM arm labels are at strictly ascending
   addresses (80025AD0 < 80025B50 < 80026018 < 800261D8 < 8002634C <
   80026498 < 800264B4 < 8002659C), so entry-address order IS ascending case
   order and the arms are written 0..7, with case 0 FALLING THROUGH into
   case 1. VERIFIED by h217 with a standalone compile (tools/cdkgcc -O2 -G0
   -S): the emitted table's eight entries sit at strictly ascending block
   addresses, 8 words standalone and 8 in the ROM. I DID NOT RE-RUN that
   compile; nothing I changed adds, removes, reorders or re-gates an arm, and
   the word count is unchanged at 791, so h217's proof still applies -- but
   it is CARRIED, not re-measured.

   THE TWIN IS func_s20_80024064 in csrc/ovl_dng_s20.c, LANDED at 488 words
   with a nine-row priced fact table. It is the same actor in another bank:
   same `o = *(u8 **)p; n = (UnkNode *)(o - 0x20); m = (u8 *)n->unk_08;'
   head, the same switch on *(s16 *)(p + 0xA), the same case 0 fall-through
   into case 1, the same func_8003DF74 gate with the nested 0x8000 retest,
   the same `(**(u16 **)(p + 0x4) & 0x80)' guard, the same func_8004491C /
   D_80045340 dress block, the same `*(u8 **)(o + 0x60)' pair of arms with
   D_800DDC40 and the D_8006CCD8/D_8006CCE8 byte pair, and the same
   D_8008346C / p-0x2 / D_800814A0 retirement.

   WHAT IT DOES. The eight-state driver of a summoned actor. State 0 paints
   the slot grey, sets its 0x1000 scale pair, copies the 12-byte
   D_s17_80026634 record onto the payload at +0xA2 and publishes it at
   s->unk_08, then latches the owner's facing (bits 9..11 of r[0x2A]) at
   +0x80 and falls through. State 1 asks func_8003DF74 for the spawn offset,
   seeds the mover from the owner, and then -- if the owner has a target at
   r+0x60 -- aims at it, reading the per-facing step from the 0x20-byte
   D_s17_80024058 table copied onto the stack, or else aims straight ahead;
   it ends by spawning eight 0x12 nodes stepped by func_s17_80025814 and
   drawn by func_s17_80024704. State 2 integrates the aim over the remaining
   +0x7C frames, retiring to state 7 when the target goes away or
   func_800A4778 says the tile is blocked, and to state 3 when the count
   runs out. State 3 spawns the single 0x12 node that func_s17_80025470
   steps and func_s17_80024FD4 draws. State 4 fades the slot over 30 frames
   by (0x1E - n) * 0x80 / 0x1E and (0x1E - n) * 0xE0 / 0x1E while spawning
   four 0xE02020 particles a frame through func_s17_80025338. State 5 waits
   on +0x88. State 6 raises 0x10000000 on the target's +0x1C, pulses its
   colour for 0x47 frames and then calls func_s17_80024098. State 7 counts
   0xF frames and clears D_8008346C, the node redraw bit and D_800814A0.

   MEASURED BY ME, all priced ONE CHANGE AT A TIME from the 791/25 parked
   body unless the row says otherwise. `aligndiff --breakdown', words/rows:

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | the body as parked by h217                              |  791  |  25  |
   | both arms' statements swapped (dd before ee)            |  792  |  23  |
   | ... + an `s32 k' index local in both arms       KEPT     |  791  |  13  |
   | ... + also naming the subtraction `dv' in both arms      |  791  |  17  |
   | ... + `ee' before `dd' instead (k local kept)           |  790  |  26  |
   | the division duplicated, dd/dd2 + ee/ee2 split          |  786  |  46  |
   | the division duplicated, dd/dd2 split, `ee' SHARED      |  787  |  46  |
   | ... the same with both arms' statements swapped          |  787  |  46  |
   | ... + the `k' local, `ee' shared          (cell c9)     |  787  |  38  |
   | ... + the `k' local AND a shared `dv'     (cell c10)    |  787  |  34  |

   NOTE ON THE 792/23 ROW. h217 had priced "case 1's branch-target arm, abs
   before the table read" at 792/23 and REJECTED it for being a word long.
   Swapping BOTH arms measures the same 792/23 and, read with the dump, that
   row is really TWO facts cancelling: the branch-target arm becomes
   byte-perfect (worth 2 rows) while the fall-through arm is still one word
   long. It was half of the answer, exactly as the batch brief warns about
   rejected rows -- but it is NOT independently keepable, because the `k'
   local is what pays the word back.

   RE-PRICED AND STILL FLAT: h217's "NOT MEASURABLE" list is intact. The
   fall-through arm's statement swap is inert ALONE (25 rows), which is why
   h217 recorded it as unmeasurable; it is the branch-target arm's swap that
   carries it, and only the pair plus `k' lands 13.

   CARRIED FROM h217 AND FROM THE TWIN, NOT RE-MEASURED BY ME -- do not read
   these as levers I confirmed: the 0x20-byte stack copy needing a `u8 *sr'
   source local (memcpy straight off the symbol is 16 words short); the step
   table as an array of 4-byte structs; `s32 ee' rather than `s16'; case 2's
   7-state retirement block written TWICE; case 7's counter store through an
   array ref; case 6's single `*(u8 **)(r + 0x60)' read with the -0x14 read
   first; case 3's +0x3C store written third; the o/n/m head triple; the
   `(((u16 *)r)[0x15] >> 9) & 0x7' array ref; the nested-if func_8003DF74
   gate; the three descending c[0xE]/c[0xD]/c[0xC] byte stores; the
   `e[0x24] + *(u8 *)&D_8006CCD8[k]' byte lookup; the second inline
   `*(u8 **)(r + 0x60)'; and the `*(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1'
   bump spelling. The residue is now entirely inside 12 words of case 1, so
   none of them is in play.

   PROTOTYPE / ARITY, AND I CHECKED IT RATHER THAN BELIEVING IT:
   func_s17_80024098 is called with THREE arguments at one site here while
   its landed definition higher in this unit takes TWO, so the unit needs
   `void func_s17_80024098_3(u8 *, u8, u8 *) __asm__("func_s17_80024098");'.
   The check is a grep, and it finds ONE landed precedent, not eleven:
   csrc/ovl_dng_s20.c:126 carries exactly this shape
   (`void func_s20_800262B8_3(u8 *, u8, u8 *) __asm__("func_s20_800262B8");')
   against a two-argument definition at :1721, used at :451 in the same
   `func_s20_800262B8_3(*(u8 **)(o + 0x60), p[0x9], o)' form. The landed
   two-argument func_s17_80024098 still measures 60 words / 0 differing with
   the alias in the declaration block -- confirmed in my gate below, not
   assumed. NO OTHER prototype, arity, alias, `const' or width was touched
   by me, and I added no shared struct field.

   GATE: ovlverify over all ELEVEN definitions in the unit
   (cfuncs --stubs reports ZERO remaining stubs, so definitions == the whole
   unit and nothing is subtracted). func_s17_800259D8 IS in that named set.
   func_s17_80024098 60/0, func_s17_80024188 351/0, func_s17_80024704 21/0,
   func_s17_80024758 543/0, func_s17_80024FD4 21/0, func_s17_80025028 148/0,
   func_s17_80025278 48/0, func_s17_80025338 78/0, func_s17_80025470 233/0,
   func_s17_80025814 113/0, func_s17_800259D8 791 words / 12 differing.
   11 names, 11 rows, ten of them zero.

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
