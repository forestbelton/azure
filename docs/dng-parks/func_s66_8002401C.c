/* func_s66_8002401C -- ovl_dng_s66 -- PARK, agent-h391 (brief h313), batch 36.
   Previous park: agent-h237, batch 35, at 174/22.

   HELD: the register half is UNREACHABLE BY SPELLING, and the check h320 named
   as the deciding one has now been RUN. 2026-11-27, dispatcher.

   h320 closed its analysis with: "look in the target for whether the colour is
   written through something already in a HARD REGISTER (the only thing
   set_preference can use). If not, retire the park at 174/13 as unreachable
   rather than sweeping reference counts."

   I read the target listing. BOTH writes are constant materialisations:

       80024188  addu  $a0, $zero, $zero      <- (set (reg) (const_int 0))
       8002418C  lui   $a0, (0x80FF80 >> 16)  <- the lui/ori constant pair

   The `$zero' there is MIPS materialising a constant, not a value arriving from
   a register -- at RTL time the source is a CONST_INT, which is not a hard
   register and not a locally-renumbered pseudo, so NEITHER BRANCH of
   `set_preference' (global.c:1535-1600) can fire. `expand_preferences' merges
   only into a REG destination, and this value's only use is a store. And the
   copy-preference door h319 found the same day -- `find_reg' consults
   `hard_reg_copy_preferences' BEFORE the plain set -- is shut for the same
   reason: there is no copy, so the copy set is empty too.

   So the 9 register rows have a NAMED CAUSE rather than an unswept axis, and
   the remaining 4 position rows are the measured PRICE of the second set that
   bought the other nine (the sched1 boost is gated on exactly one set). The two
   halves are the two ends of one number.

   SCOPE, stated so this is not abandoned too broadly: h320 did not read
   `local.c''s `block_alloc' suggestion machinery, and nobody has priced a
   spelling that raises join-block register pressure -- every candidate either
   adds a word or adds an allocno. RE-OPEN THIS with a block_alloc reading or a
   pressure change, NOT with another reference-count or declaration-order sweep;
   those are closed by arithmetic that reproduces the dump's printed order
   exactly, all seven allocnos.

   174 words target, 174 words candidate, 13 ALIGNED DIFFERENCES
   (was 22; tools/decomp/aligndiff.py --breakdown). ovlverify reports 16
   differing unaligned. Partition: 9 register-only, 0 immediate, 0 opcode,
   4 position. dngfam: 1 member -- this body lands once.

   WHAT CHANGED, AND IT IS ONE LINE. The half-2 `*(u8 **)(q2 - 0x14)' read
   is now stored into the EXISTING local `g' instead of being an anonymous
   temporary:

       g = *(u8 **)(q2 - 0x14);
       *(s32 *)(g + 0xC) = 0x808080;

   That is the brief's "merge two locals with disjoint live ranges" lever,
   and it took 22 rows to 13. The previous park tried the opposite -- it
   added NEW locals (`r'/`r2') for those reads and measured 22 -- so the
   lever is REUSING an allocno that already exists, not naming the value.

   WHAT IT BOUGHT, exactly: case 3's ENTIRE SECOND HALF is now byte-exact
   (rows 110-121 all gone -- q2 in $a1, the mask in $v0, the colour in $a0,
   the 0x1C value in $v1, the q2-0x14 pointer in $a2, every one the
   target's), AND `g' itself moved from $a1 to the target's $a2, which also
   fixed row 9 and row 87.

   THE PARK'S OWN "CAUSE: UNKNOWN" IS NOW SETTLED FOR THE GLOBAL HALF, from
   the `.greg' dump (tools/decomp/dump.sh; this body is the FIRST function in
   the unit, so a whole-unit `-da' compile dumps it and no probe is needed).

       ;; 7 regs to allocate: 83 84 134 175 80 133 81

   | allocno | what it is              | refs/len | allocno_compare | cand | TARGET |
   |---------|-------------------------|----------|-----------------|------|--------|
   | 83      | `q'  (half 1 r+0x60)    | 5/10     | 2*5/10  = 1.000 | $a0  | $a1    |
   | 84      | `q2' (half 2 r+0x60)    | 5/10     | 2*5/10  = 1.000 | $a2  | $a1    |
   | 134     | the half-1 colour       | 3/7      | 1*3/7   = 0.429 | $v1  | $a0    |
   | 175     | the SWITCH SELECTOR     | 3/7      | 1*3/7   = 0.429 | $v1  | $v1    |
   | 80      | `p'  (crosses 4 calls)  | 26/256   | 4*26/256= 0.406 | $s0  | $s0    |
   | 133     | the half-1 q-0x14 ptr   | 2/5      | 1*2/5   = 0.400 | $a0  | $a2    |
   | 81      | `g'                     | 2/38     | 1*2/38  = 0.053 | $a1  | $a2    |

   `floor_log2(refs) * refs / live_length' reproduces the printed order
   EXACTLY, all seven, so the ranking is not in doubt.

   RETRACTED, WITH ITS DISPROOF: the previous park's "the candidate allocates
   colour($v1), q($a0), g($a1)" named pseudo 175 as the colour. **175 is the
   SWITCH SELECTOR** -- insn 326 is `(set (reg:SI 175) (sign_extend (mem:HI
   (plus (reg 16 s0) (const_int 10)))))', i.e. `*(s16 *)(p + 0xA)', and it is
   consumed by the `ltu' range check and the `ashift 2' table index. The
   colour is allocno 134 (built by a `high' plus an `ior'). 175 is the one
   allocno with a `;; 175 preferences: 3' line and it keeps $v1 in BOTH
   bodies, so it is not part of the residue at all. The colour's $v1 is a
   separate fact that happens to use the same register later.

   ALSO RETRACTED: "allocation PRIORITY is not the lever. Every permutation
   of the local declaration order measures IDENTICALLY at 22." The
   measurement stands; the INFERENCE does not. Declaration order cannot
   change `floor_log2(refs)*refs/live_length' for any allocno, so those rows
   never varied priority and cannot rule it out. What DID vary priority --
   giving `g' a second set and two more refs -- is the change that took 22 to
   13. Treat "declaration order is flat" as evidence about declaration order
   only.

   THE REMAINING 13 ROWS, named, in two independent groups.

   (a) 9 REGISTER ROWS, all in case 3's FIRST half, and they are one
   three-way rotation: `q'($a0 -> $a1), the q-0x14 pointer($a0 -> $a2) and
   the colour($v1 -> $a0). The arithmetic says what is needed and why no
   spelling tried reaches it:

     * For 83 (`q') to get $a1, $a0 must already be taken when 83 is
       allocated -- and 83 is allocated FIRST of all seven (priority 1.000).
       So the colour (134) must be allocated BEFORE `q' AND land in $a0.
     * 134 before 83 needs priority > 1.000, i.e. FOUR refs at length 7
       (2*4/7 = 1.14). Three refs cannot do it at any length.
     * AND 134 must be barred from $v1. Its conflict set is
       `80 83 133 134 2 29' -- hard reg 2 ($v0) but NOT 3 ($v1) -- so even
       allocated first it takes $v1. Nothing in the candidate's $v1 is live
       across rows 91-94: the 0x10000000 constant dies at row 85 and the
       selector dies at the dispatch.
     * So the close needs BOTH, together: a fourth reference on the colour
       AND a $v1 conflict for it. That is a PAIR, and every row below is a
       single. THIS IS THE AXIS I DID NOT RUN.

   (b) 4 POSITION ROWS: `g''s `lui'/`addiu' pair now emits at words 3-4
   instead of the target's 8-9. This is NEW and is the price of the one-line
   win -- the second set raised 81's refs from 2 to 4 and its sched1
   placement with it. NOT YET DIAGNOSED. Per the batch brief this is the
   `(high)' row with TWO DOORS: ask `tools/decomp/sched.py --insn N' for the
   `high' insn's `ref_count' FIRST -- ref_count 0 means a hole filler whose
   position no lifetime spelling touches; ref_count > 0 means the hoist/cse2
   door. I DID NOT RUN THAT CHECK; it is the cheapest thing left.

   EVERY SPELLING MEASURED BY ME, from the 174/22 parked body, one change at
   a time (all 174 words unless stated; `aligndiff --breakdown'):

     the body as parked by h237                                 174 /  22
     half-2 q2-0x14 read into the EXISTING `g'          KEPT    174 /  13
     half-2 q2-0x14 read into the existing `h'                  174 /  22
     half-1 q-0x14 read into the existing `n'                   174 /  20
     half-1 q-0x14 read into the existing `h'                   174 /  22
     half-1's two statements swapped (colour store first)       174 /  29
     half-2's two statements swapped (colour store first)       174 /  24
     ... both halves swapped                                    174 /  31
     the colour named as an `s32 col' local                     176 /  27

   AND ON TOP OF THE KEPT CHANGE (base 174/13), all flat or worse:

     + half-1 q-0x14 into `n'                                   174 /  13
     + half-1 q-0x14 into `q2'                                  174 /  13
     + half-1 q-0x14 into `h'                                   174 /  15
     + half-1 q-0x14 into `n' loaded BEFORE the |= store        174 /  13
     + half-1 q-0x14 into `h' loaded BEFORE the |= store        174 /  15

   WHAT THAT SWEEP HELD CONSTANT, and it is the honest limit of it: the
   colour's REFERENCE COUNT. Every one of the fourteen rows leaves the half-1
   colour at three references, and three references cannot outrank `q' at any
   live length. The sweep varied WHICH LOCAL holds a pointer and WHERE a
   statement sits; it never varied the number that decides the order.

   CARRIED FROM h237 AND NOT RE-MEASURED: the jump-table arm order (settled
   two ways there, including a standalone `tools/cdkgcc -O2 -G0 -S' reading
   `.word $L3, $L4, $L8, $L10, $L17' with no pad); the `?:' being
   load-bearing (the if/else form measured 178/35 there); the u16 ARRAY REF
   state bumps; and the case-1 cue gate. I did not re-price any of them.

   STILL TRUE AND STILL WORTH THE WARNING: rewriting all of case 3's loads
   and stores as array refs gave the IDENTICAL 22 rows row-for-row, so this
   body says NOTHING about MEM_IN_STRUCT_P in either direction. NOT
   MEASURABLE, not FREE.

   THIS FUNCTION OWNS jtbl_s66_80024008 and NOTHING I CHANGED TOUCHES IT --
   no arm was added, removed, reordered or re-gated, and the word count is
   unchanged at 174, so h237's arm-order proof still applies verbatim.

   GATE: ovlverify over all FOUR definitions in the unit (describe_stubs
   reports one remaining stub, func_s66_800242D4, which is subtracted):
   func_s66_8002401C 174/174/16, func_s66_800246F4 36/36/0,
   func_s66_80024784 104/104/0, func_s66_80024924 80/80/0. 4 names, 4 rows,
   and func_s66_8002401C IS in the named definition set.

   DECLARATIONS
   UnkNode *func_8003FD64(s32, void *);
   extern u32 D_800814A8;
   extern s16 D_80024A70;
   extern u32 D_800814A0;
   extern u16 D_80082E94;
   extern u8 D_s66_80024A64[];
   extern u8 D_80024A74[];
   void func_800B835C(u8 *, s32 *, s32, s32);
   s32 func_80053EF0(s32);
   s32 func_800A56E0(s32);
   void func_s66_800246F4(u8 *p, u8 *b);
   extern s16 D_80083228;
   END DECLARATIONS

   ==== h320, 2026-11-27.  STILL PARKED AT 174 / 174 / 13 (9 register,
   0 immediate, 0 opcode, 4 position -- reproduced exactly from the park
   file, both halves, before anything was changed).  THREE THINGS CHANGED
   AND NONE OF THEM IS A SPELLING: the cheapest check was run, the position
   rows now have a cause, and THE PARK'S STATED REQUIREMENT FOR THE 9
   REGISTER ROWS IS WRONG AND IS RETRACTED HERE.

   (A) THE `(high)' CHECK THIS PARK ASKED FOR, RUN.  `sched.py --sched1
   --insn 17' on the whole-unit dump: insn 17 is
   `(set (reg:SI 88) (high:SI (symbol_ref "D_80083160")))' with
   `priority = 1, ref_count = 1'.  **ref_count is 1, NOT 0, so it is not a
   hole filler** and the brief's hole-filler door is closed.  But the cse2
   door it points at instead is ALSO not the cause -- see (B).  Cost: one
   dump, no compiles.

   (B) THE 4 POSITION ROWS ARE THE PRICE OF THE ONE-LINE WIN, AND THE
   COUPLING IS `reg_n_sets'.  The pair is insn 17 (`high') and insn 18
   (`(set (reg/v:SI 81) (lo_sum (reg 88) (symbol_ref)))'), i.e. `g'.  In the
   `.sched' (sched1) trace of block 0, EVERY insn in the ready lists carries
   the `adjust_priority' launch boost `(7f000001)' -- 11, 13, 17, 327, 329 --
   except insn 18, which is plain `(1)':

       ;; ready list at T-2: 15 (2) 18 (1) 329 (7f000001), now 329 15 18
       ;; ready list at T-3: 15 (2) 18 (1), now 15 18
       ;; ready list at T-4: 18 (1) 13 (7f000001) 327 (7f000001)
       ;; ready list at T-5: 18 (1) 327 (7f000001), now 327 18
       ;; ready list at T-6: 18 (1) 11 (7f000001), now 11 18
       ;; ready list at T-7: 18 (1), now 18
       ;; ready list at T-8: 17 (7f000001), now 17

   18 LOSES EVERY CYCLE and wins T-7 only because nothing else is left;
   scheduling runs backward, so winning the largest T is being emitted
   FIRST, and that is words 3-4 instead of the target's 8-9.  The boost is
   `birthing_insn_p', gated on `reg_n_sets[dest] == 1', and the one-line win
   that took 22 -> 13 gave `g' its SECOND set.  **So the 9 register rows and
   the 4 position rows are not independent: they are the two ends of
   `reg_n_sets[g]'.**  Any body that keeps the half-2 merge has `g' set at
   least twice and therefore has these 4 rows; any body that restores the
   boost gives up the merge.  That is a NAMED trade, not an undiagnosed
   residue, and it is why `g' with ONE set measured 22.

   (C) THE REQUIREMENT FOR THE 9 ROWS IS NOT "4 REFS AND A HARD $v1
   CONFLICT".  RETRACTED, with the disproof and the replacement, from
   global.c (scratch/gcc-src/cdk-gcc-b18):

   * `find_reg' runs its hard-register scan TWICE (global.c:959-990).  Pass
     0's exclusion set is
     `hard_reg_conflicts[A] | ~regs_used_so_far | regs_someone_prefers[A]';
     only if pass 0 finds nothing does pass 1 drop the last two terms.  The
     comment says it outright: "In the first pass, skip registers that are
     preferred by some other pseudo".
   * `regs_someone_prefers[A]' (`prune_preferences', global.c:838-886) is
     the union of `hard_reg_full_preferences[B]' over every allocno B of
     **LOWER PRIORITY THAT CONFLICTS WITH A** (minus A's own preferences
     when B is no larger).
   * Then, AFTER the scan, the preference stage (global.c:995-1070) can
     OVERRIDE `best_reg' outright with any preferred register of the same
     class.

     So the colour avoids $v1 **iff some lower-priority allocno that
     conflicts with it PREFERS $v1** -- a hard conflict is sufficient but
     not necessary, and it is not what the target has: the target's
     0x10000000 mask dies at `or $v0, $v0, $v1' (80024170), FOUR words
     before the colour is born at `addu $a0, $zero, $zero' (80024188), so
     there is no hard $v1 conflict in the target either.  The park's "AND a
     hard conflict it does not currently have" is therefore not the missing
     half; "a lower-priority conflicting allocno that prefers $v1" is.
   * AND ONE PREFERENCE WOULD DO BOTH JOBS.  `q' (83) is allocated first and
     takes $a0 only because nothing excludes $a0 from its pass 0.  If the
     COLOUR had an $a0 preference, $a0 would be in
     `regs_someone_prefers[83]' (the colour is lower priority and conflicts
     with 83), `q' would take $a1, and the preference stage would then pull
     the colour itself to $a0.  Both of the target's two register moves,
     from one preference.
   * WHY `p' CANNOT BE THAT SOURCE, which looks like the obvious candidate
     and is not: insn 4 is `(set (reg/v:SI 80) (reg:SI 4 a0))', a copy from
     hard $a0, so `set_preference' does give allocno 80 an $a0 copy
     preference -- but `prune_preferences' ORs `call_used_reg_set' into the
     pruning mask for any allocno that crosses a call, and 80 crosses FOUR.
     Every caller-saved register, $a0 among them, is stripped from 80's
     preferences, so 80 ends with none.
   * AND WHY NO SPELLING INSIDE case 3 CAN GIVE THE COLOUR ONE.
     `set_preference' (global.c:1535-1600) fires only on a SET where one
     side is a hard register (or a pseudo local-alloc already renumbered to
     one) and the other a global pseudo; `expand_preferences' only merges
     into a REG destination.  The colour is set by two CONSTANTS and used by
     a STORE, so neither hook is reachable, and case 3 contains no call that
     could put the value in an argument register.  **That is the first named
     reason this park's register half is unreachable rather than unmeasured,
     and it is an argument from the compiler source plus this body's own
     RTL, not a sweep.**

   (D) ALLOCNO 133 CAN BE MADE TO DISAPPEAR, AND THE PARK NEVER TRIED IT.
   The target's $a2 holds the symbol address AND the half-1 `-0x14' pointer
   AND the half-2 one -- `lw $a2, -0x14($a1)' at 8002417C and again at
   800241F4 -- i.e. ONE allocno with THREE sets.  The park's sweep tried the
   half-1 read into `n', `h' and `q2' but never into `g' itself.  Measured:
   it works, in the sense that the pointer lands in the target's $a2 at the
   target's word 88 (`lw a2,-20(a0)'), which no earlier cell achieved, and
   the `.greg' drops from 7 allocnos to 6 (133 is gone, `g' goes to 6 refs /
   29 insns).  It costs holding the `g + 0x4' test across the reassignment,
   and both ways of holding it cost words.

   EVERY CELL MEASURED BY ME, from the parked 174/13 body, aligndiff
   --breakdown, real compiles:

   | spelling                                               | words | rows |
   |--------------------------------------------------------|-------|------|
   | the body as parked by h391 (harness check)             |  174  |  13  |
   | + half-1 `-0x14' read into `g', flag in a new `s32 col'|  176  |  18  |
   | + half-1 `-0x14' read into `g', flag in the existing `n'| 175  |  20  |
   | the SELECTOR latched into `s32 sel' for the switch and  |  177  |  35  |
   |   the trailing `>= 2' test                              |       |      |

   THE SELECTOR LATCH IS NEGATIVE AND EXPLAINED, not just measured.  It was
   not a spelling guess: the selector is the one allocno with
   `;; 174 preferences: 3', so making it conflict with the colour is exactly
   the $v1-preferring conflict (C) asks for.  It fails for a reason that
   rules the whole direction out -- a latch spanning the switch crosses
   case 0's and case 1's calls, so it takes a CALLEE-SAVED register ($s1 in
   the dump) and buys an extra `sw'/`lw' pair, AND it leaves $v1 entirely,
   so it cannot be the conflict it was meant to be.  The target also reads
   p+0xA twice (`lh $v1, 0xA($s0)' at 80024030 and `lh $v0, 0xA($s0)' at
   80024260), so the latch is not the original's shape either.

   WHAT MY SWEEP HELD CONSTANT, and it is the honest limit of it: the
   COLOUR'S PREFERENCE SET.  All four cells leave the colour set only by
   constants and used only by a store, so `set_preference' never fires on it
   and `hard_reg_full_preferences[colour]' is empty in every one.  Per (C)
   that one bitmask is what decides both halves of the rotation, and I never
   varied it -- because I could not find a source construct that would.  I
   also held `reg_n_sets[g]' at 2 or 3 throughout and never tested a body
   that restores the sched1 boost while keeping the merge, which (B) says is
   the other coupled axis.

   THE JUMP TABLE: nothing I measured changed it.  No cell added, removed,
   reordered or re-gated an arm, every cell is still 174+ words, and the two
   measured-worse cells were discarded, so h237's arm-order proof stands
   verbatim.  provision_batch's JTCHECK on this unit prints
   `func_s66_8002401C  jtbl_s66_80024008  5 words = 5 cases + 0 pad
   bound 5  5 distinct target(s)' and `0 where the dispatch bound disagrees
   with the label count'.  **No cell reached 0, so the brief's
   standalone-`-S' label check was NOT NEEDED and was NOT RUN.**

   GATE: ovlverify over all FOUR definitions in the unit copy
   (describe_stubs reports one remaining stub, func_s66_800242D4, which is
   subtracted): func_s66_8002401C 174/174/16 masked-unaligned,
   func_s66_800246F4 36/36/0, func_s66_80024784 104/104/0,
   func_s66_80024924 80/80/0.  4 names, 4 rows, func_s66_8002401C IS in the
   named definition set, all four word counts plausible.

   NEXT MOVE, and it is not a cell sweep.  (C) says the whole register half
   reduces to giving the half-1 colour a hard-register PREFERENCE, and
   `set_preference' needs a hard reg or a locally-renumbered pseudo on the
   other side of one of its SETs.  The thing to look for in the target is
   therefore not a reference count but a hard register: whether the original
   writes that colour through something that is already in a hard register
   -- and if the answer is no, this park is closed as unreachable and should
   be retired at 174/13 rather than swept again.
*/
void func_s66_8002401C(u8 *p)
{
    u8 *g;
    u8 *n;
    u8 *q;
    u8 *q2;
    u8 *h;
    s32 arr[2];

    ((u16 *)p)[0xB] = ((u16 *)p)[0xB] + 1;
    g = (u8 *)&D_80083160;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)((u8 *)D_800814A8 + 0xF4) = (u32)D_s66_80024A64;
        func_s66_800246F4(*(u8 **)(p + 0x0) - 0x20, *(u8 **)(p + 0x4));
        ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) != 0)
        {
            n = (u8 *)D_800814A8;
            *(s16 *)(p + 0x18) = 0x12;
            *(s16 *)(n + 0xA6) -= 1;
            if (func_80053EF0(4) != 2)
            {
                func_800A56E0(0x300);
            }
            else
            {
                func_800A56E0(0x4300);
            }
            *(u8 *)((u8 *)D_800814A8 + 0xA8) = p[0x8];
            *(s16 *)(p + 0x14) = *(u16 *)((u8 *)D_800814A8 + 0x2A);
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 2:
        if ((*(s16 *)(p + 0x18) -= 1) <= 0)
        {
            *(s16 *)(p + 0x18) = 0x10;
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 3:
        q = *(u8 **)((u8 *)D_800814A8 + 0x60);
        if (q != NULL)
        {
            *(s32 *)(q + 0x1C) |= 0x10000000;
            *(s32 *)(*(u8 **)(q - 0x14) + 0xC) = (*(u16 *)(g + 0x4) & 1) ? 0x80FF80 : 0;
        }
        if ((D_80082E94 & 0x8000) != 0 || (*(s16 *)(p + 0x18) -= 1) < 0)
        {
            q2 = *(u8 **)((u8 *)D_800814A8 + 0x60);
            if (q2 != NULL)
            {
                *(s32 *)(q2 + 0x1C) &= 0xEFFFFFFF;
                g = *(u8 **)(q2 - 0x14);
                *(s32 *)(g + 0xC) = 0x808080;
            }
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 4:
        if (D_80024A70 == 0)
        {
            h = (u8 *)&D_80083460;
            *(s32 *)(h + 0xC) = 0;
            *(s16 *)(h + 0xA) -= 1;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
    if (*(s16 *)(p + 0xA) >= 2)
    {
        arr[0] = 0x1000360;
        arr[1] = 0x200020;
        func_800B835C(D_80024A74, arr, 1, 0);
        D_80024A74[8] += 0x10;
    }
    D_80024A70 = 0;
}
