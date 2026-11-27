/* func_s04_80024004 -- SOLVED at 610 words against 610, 0 ALIGNED DIFFERENCES.
   1 member (dngfam --landed), 610 words, so this closure is worth exactly its
   own count and no replication.

   agent-h307, 2026-11-26.  THE CLOSURE IS TWO CANCELLED INCREMENT PAIRS ON
   `n', BOTH INSIDE THE NESTED 0x112 SPAWN BLOCK, and nothing else: every
   other statement is exactly as the park had it.  **They are devices** --
   ordinary C that compiles to nothing, with no reason to be in the source but
   the schedule they buy -- and `tools/decomp/refsweep.py' found them, which
   is what that tool is for.

   | spelling                                                   | words | rows |
   | the parked body                                            |  610  |  15  |
   | + `n++; n--;' before the +0xA store                        |  610  |  11  |
   | + `n++; n--;' before the +0x6 store  == AS BELOW            |  610  |   0  |
   | the +0x6 pair ALONE (no +0xA pair)                          |  610  |  14  |

   NEITHER PAIR CLOSES ANYTHING ALONE AND THE SECOND IS NOT AN IMPROVEMENT ON
   THE FIRST'S MECHANISM -- 15 -> 11 -> 0 is one lever applied at two points,
   and a one-at-a-time sweep that stopped at the first pair would have read
   11 as the floor.

   ===================================================================
   THE MECHANISM, READ OFF sched1's OWN TRACE, AND IT IS NOT WHAT THIS PARK
   SAID

   The park's CAUSE line -- "a SYMBOL_REF costs no insn at expand time, so
   `(u32)func_s04_8002498C' gets its register-forcing insn, and therefore its
   INSN_LUID, at the point of use, and sched1 breaks the tie against the
   `mult'/`mflo' group on LUID" -- is RETRACTED.  What the dumps say:

   * loop.c DOES hoist the symbol: `.sched' shows `(set (reg 453) (high ...))'
     and `(set (reg 228) (lo_sum ...))' in the OUTER loop's preheader, so the
     address is loop-invariant for both loops.  Pseudo 228 is then SPILLED,
     and **reload rematerialises it from its REG_EQUIV immediately before each
     use** -- which is why the `lui'/`addiu' appear per iteration in the
     nested loop and hoisted to $s5 in the 0x312 loop.  The park read that
     asymmetry as a source fact; it is a spill fact.
   * So the two `lui'/`addiu' words have NO position of their own.  **The
     store's position is the entire fault** and the remat follows it.
   * The store is `insn 510', priority **1**, ref_count 9, with NO
     predecessor in the block (its value is the hoisted pseudo).  The `q'
     load is `insn 513', also priority 1 -- because `q' is assigned at all
     THREE spawn sites, so `reg_n_sets(q) == 3' and `birthing_insn_p' never
     boosts its load.  Two unboosted priority-1 insns, and `schedule_select'
     separates them on `potential_hazard', which sched1 prints:

         ;; ready list at T-33: 513 (1) 510 (1), now 513 510
         ;; insn 510 has a greater potential hazard, now 510 513
         ;; ready list at T-34: 513 (1)
         ;; blocking insn 513 for 1 cycles
         ;; launching 513 before 510 with no stalls at T-35
         ;; launching 527 before 513 with no stalls at T-36
         ;; launching 522 before 527 with 6 stalls at T-37
         ;; ready list at T-43: 522 (7f000001)

     A STORE OUTRANKS A LOAD, so 510 is consumed at T-33 -- and because T
     counts BACKWARD from the block end, winning early puts it LATE in the
     program.  T-37..T-43 are the mult's own stall window, empty because every
     priority-1 filler has already been spent.  **The target puts the store in
     that window**, which needs 510 to still be unscheduled at T-37.
   * 510's readiness is gated by its only dependent, `insn 533', the
     `lbu 0x24($fp)' -- a memory dependence that exists ONLY because the
     bases differ ($fp against $s0; `sched.c:704-707', different base
     registers always conflict).  533 lands at T-32, so 510 is ready at T-33
     and there is no later gate.
   * The two cancelled pairs add four weighted references to `n' each.  They
     do not add an insn (combine cancels the `addiu +0x58' against the
     `addiu -0x58'), so sched1's insn set is unchanged; what moves is the
     allocation, and with it which reload register the remat gets and
     therefore the sched2 $t0 chain
     `dx-reload -> mult1 -> dy-reload -> mult2 -> remat -> store'
     that pinned the store after the second multiply.

   ===================================================================
   THE ALIAS ROUTE IS CLOSED, AND HERE IS THE PROOF RATHER THAN THE ARGUMENT

   The obvious fix from the trace is to give `insn 513' (the `q' load) a
   dependence ON the store, which would make 510 ready only at T-36 and drop
   it into the mult window.  `memrefs_conflict_p' makes that unreachable for
   these three accesses and the dumps confirm it:

   * SAME base register, different constant offsets -> NO conflict
     (`sched.c:702-703' then `:770-775').  `n+0x10' against `n+0xC' and
     `n+0x8' at size 4 never overlap, so no spelling of the store conflicts
     with either load.
   * Introducing a base-pointer alias does not create a second base: `u8 *np
     = (u8 *)n;' with TWO uses, with a cancelled pair to push `reg_n_sets'
     past the `sched.c:440' guard, and reusing the existing `m' instead -- all
     three leave `(mem (plus (reg/v:SI 86) (const_int 16)))' in `.sched', i.e.
     cse folds the alias into `n' before the scheduler ever sees it, and all
     three measure 610 / 15 with a BYTE-IDENTICAL row set.
   * `*(u32 *)((u8 *)n + 0x10)' for `n->unk_10' DOES clear the flag -- the
     store reads `mem:SI' in `.sched' where the park's spelling reads
     `mem/s:SI' -- and the row count does not move.  **So MEM_IN_STRUCT_P was
     never what suppressed this dependence**, which is a refutation of the
     neighbouring lever rather than a lead, exactly as that lever's own
     amendment warns.
   * Routing the store through `e' (`*(u32 *)(e - 0x10)', with
     `e = (u8 *)n + 0x20' hoisted to the top of the block) does create a
     second base -- and costs the `addiu' that computes `e' early: 611 / 85.

   ===================================================================
   A SECOND, DEVICE-FREE ROUTE THAT GETS TO 7 AND IS WORTH RECORDING

   `q' is one variable at all three spawn sites, which is what leaves its load
   unboosted.  Giving the NESTED site its own local -- `qa' -- boosts that
   load, it then beats the store at T-33, and the store reaches the mult
   window.  **It is worth nothing on its own and 4 rows in combination:**

   | spelling                                              | words | rows |
   | `qa' alone                                            |  610  |  15  |
   | the +0xA cancelled pair alone                         |  610  |  11  |
   | `qa' + the +0xA pair                                  |  610  |   7  |
   | `qa' + both pairs                                     |  610  |   0  |
   | `qa' + the +0x6 pair only                             |  610  |  14  |

   At 7 the whole `lui'/`addiu'/`sw' cluster is gone and only the first
   coordinate's `ox' / `n->unk_08' exchange at words 284-286 remains.  The
   landed body uses the two pairs WITHOUT `qa' because that is the same 0 with
   one fewer change; `qa' is recorded because it is the only non-device thing
   that moved this residue at all.

   **AND THE THREE `q's MUST STAY ONE VARIABLE AT THE OTHER TWO SITES:**
   giving the 0x312 loop its own `qc' as well is 610 / 94.  So this is not
   "a local per site"; it is one specific site.

   `nv = (u8 *)n->unk_08;' re-assigned before each of the two coordinate
   stores (which un-boosts those loads and keeps the target's two separate
   `lw 0x8($s0)') is 610 / 10 on top of the +0xA pair -- real, smaller than
   11, and not on the path to 0.

   ===================================================================
   RE-MEASURED FROM THE 11-ROW BODY, NOT THE PARK'S 15

   The park listed the three source orderings of `n->unk_10 = ...' as
   "MEASURED NOT MEASURABLE".  That is confirmed and strengthened: from the
   11-row body, FOUR orderings of that statement and of `oy' -- the store
   before `gi', between `ox' and `oy', after `q', and `oy' moved below the
   first coordinate store -- are all 610 / 11 with a **byte-identical row
   set**.  Statement order in this group is not a lever at any baseline.

   The park's own named next step -- "give the symbol a VAR_DECL of its own
   inside the loop body so it has a LUID at all" -- WAS RUN:
   `u32 fn; ... fn = (u32)func_s04_8002498C; n->unk_10 = fn;' is 610 / 15,
   byte-identical.  loop.c hoists the assignment, so the VAR_DECL buys no LUID.

   Barriers cost a word and are a dead end here: `do { n->unk_10 = ...; }
   while (0);' is 611 / 21, the same wrapper with the store between `ox' and
   `oy' is 611 / 18, and an `__asm__("")' after the store is 611 / 23.

   ===================================================================
   WHAT IT IS: ovl_dng_s04's 0x112/0x312 debris-spawn director and the SPAWNER
   that installs func_s04_8002498C as the +0x10 step at three sites.  A
   COMPARE-CHAIN switch (jtcheck reports 0 tables for this unit, and
   `provision_batch' agrees -- "none of my functions owns a table", so there is
   no arm order for the gate to be blind to) on *(s16 *)(p + 0xA) over cases
   0, 1 and 2, balanced on value so the emitted tests are 1, then < 2, then
   == 0, then == 2; arms written ascending.

   Before the switch it reads the actor node `s' at p + 0x0, the node's -0x14
   record `o', the -0x20 window `w', the facing pair out of
   D_8006CCD8 / D_8006CCE8, and runs the p + 0x50 timer down one into a LOCAL
   `t'.  State 0 gates on the p + 0x4 record's bit 0x80, publishes w + 0x8's
   position into b and b's two velocity words from the facing pair shifted
   left 19, then registers the party through func_800A05A4; on a NULL result
   it walks the facing ray with func_800A4688 until the ray leaves the room or
   func_800BCB04 reports an angle past 0x200, and on a non-NULL result it
   copies the found record's whole UnkVec and takes the grid delta to it.
   Either way it then spawns a j x h grid of 0x112 nodes, one 0x112 node
   carrying the saved UnkVec, and 41 jittered 0x312 nodes, all running
   func_s04_8002498C, and advances to state 1.  State 1 advances b while the
   timer is above 0x16 and ends with func_8009CE1C; state 2 is the teardown.

   DONOR: csrc/ovl_dng_s06.c func_s06_80024004 (505 words), named by
   `dngcallee' at 12 of 15 symbols with a CLEAN GAP to the 10/15 tier.  Of its
   nine priced facts only FACT 1 (the facing index must be a variable) carried.

   LOUD, and all of it pre-existing in this park rather than mine:

   * `s32 func_800A4688_s(u16, u16, s16, s16, s32) __asm__("func_800A4688");'
     is an ALIAS DECLARATION with a DIFFERENT PROTOTYPE from the one the unit
     would otherwise use -- arguments 3 and 4 signed 16-bit, 1 and 2 `u16'.
     It is a claim about the CALLEE's real signature (park fact 8) and it is
     load-bearing: with the committed `u16' prototype the third argument emits
     `andi $a2, $v0, 0xFFFF' and the fourth `lhu $a3' where the target has
     `sll'/`sra $a2' and a bare `lh $a3'.  **Whether that signature should
     instead be fixed where func_800A4688 is declared is not my call.**
   * `(s16)func_800A4688_s(...) != 0' -- the result is tested as s16 (the
     `sll $v0, $v0, 16' before the `bnez'); without the cast that word is
     absent (park fact 9).
   * `s16 t' for the timer is load-bearing: the arms sign-extend it with
     `sll'/`sra' before comparing (park fact 11).
   * No shared struct field was added or changed.
   * `declcheck.py s04' reports 0 warnings on this body.

   STILL LOAD-BEARING, carried unchanged from the park and not re-priced here
   (so these remain the park's measurements, not mine): the delta pair and the
   two loop counters being ONE pair of variables (26 rows); the facing index
   being the same variable as the outer counter (8); the first loop's two
   coordinates also being `j' and `h'; the else-branch record pointer NOT
   being the dress blocks' `q' (10); the r != 0 arm's node pointer being the
   same variable as the spawn loops' `n' (61); the q + 0x8 store coming first
   in all three dress blocks (1 word, 28 rows); e + 0x48 before e + 0x4E and
   e + 0x4C (1 word, 21 rows); `g * 16' and `dx * gi + 0x20' being variables
   (2 words, 16 rows); the timer being a local rather than a re-read; and
   case 1's first gate reading the variable while its second reads memory.
   The two magic multiplies are `% 72' (0x38E38E39, post-shift 4) and `% 12'
   (0x2AAAAAAB, post-shift 1), read from raw hex.

   GATE, run on the unit copy with the body spliced in: 2 definitions, 0
   INCLUDE_ASM stubs, func_s04_80024004 asserted present in the real-body
   list, `ovlverify' 2 names / 2 rows / both `0 differing' / exit 0, and a
   differential against csrc/ovl_dng_s04.c showing func_s04_80024004 as the
   only added definition and NO other body changed.  The landed
   func_s04_8002498C's own signature matches this park's declaration of it
   exactly, four parameters, so parksplice's "the unit has REDEFINED it" note
   is a synthesis notice and not an arity conflict.

DECLARATIONS
void func_800478B8(u8 *);
s32 func_8004491C(UnkNode *, u32);
UnkNode *func_8003FD64(s32, void *);
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
s32 func_800A3820(s16);
s32 func_800A4688_s(u16, u16, s16, s16, s32) __asm__("func_800A4688");
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
s32 rand(void);
void func_s04_8002498C(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80083498[];
extern u32 D_800814A0;
extern u8 D_800DE938[];
extern u8 D_800DED28[];
END DECLARATIONS
*/
void func_s04_80024004(u8 *p, UnkVec *b, u8 *c)
{
    UnkVec v;
    u8 *s;
    u8 *o;
    u8 *w;
    UnkNode *n;
    u8 *q;
    u8 *m;
    u8 *e;
    s32 r;
    s32 i;
    s32 j;
    s32 dx;
    s32 dy;
    s32 ax;
    s32 ay;
    s32 d;
    s32 gi;
    s32 ox;
    s32 oy;
    s32 k;
    s32 h;
    s16 t;

    s = *(u8 **)(p + 0x0);
    o = *(u8 **)(s - 0x14);
    j = *(u16 *)(s + 0x2A) >> 8;
    dx = *(s16 *)((j & 0xE) + (s32)D_8006CCD8);
    dy = *(s16 *)((j & 0xE) + (s32)D_8006CCE8);
    t = *(u16 *)(p + 0x50) - 1;
    *(s16 *)(p + 0x50) = t;
    w = s - 0x20;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        b->unk_00 = *(s32 *)(*(u8 **)(w + 0x8) + 0x0);
        b->unk_04 = *(s32 *)(*(u8 **)(w + 0x8) + 0x4);
        b->unk_08 = *(s32 *)(*(u8 **)(w + 0x8) + 0x8);
        b->unk_0C = dx << 19;
        b->unk_10 = dy << 19;
        r = func_800A05A4(s, *(u8 *)(o + 0x24), *(u8 *)(o + 0x25), *(s16 *)(s + 0x2A),
                          (s16)func_800A3820(4));
        *(s32 *)(s + 0x60) = r;
        if (r == 0)
        {
            *(s16 *)((u8 *)&v + 0x2) = (*(u8 *)(o + 0x24) + dx * func_800A3820(4)) * 64 + 0x20;
            *(s16 *)((u8 *)&v + 0x6) = (*(u8 *)(o + 0x24) + dy * func_800A3820(4)) * 64 + 0x20;
            *(s16 *)((u8 *)&v + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)&v + 0x2), *(u16 *)((u8 *)&v + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)&v + 0xA) > 0)
            {
                *(s16 *)((u8 *)&v + 0xA) = 0;
            }
            i = 0;
            ay = 0;
            ax = 0;
            for (; i < func_800A3820(4); i++)
            {
                j = (*(u8 *)(o + 0x24) + ax) * 64 + 0x20;
                h = (*(u8 *)(o + 0x25) + ay) * 64 + 0x20;
                if ((s16)func_800A4688_s((u16)j, (u16)h, func_800BCB04((u16)j, (u16)h, -0x400),
                                         *(s16 *)(s + 0x2A), *(s32 *)(s + 0x60)) != 0)
                {
                    break;
                }
                if (!((s16)func_800BCB04((u16)j, (u16)h,
                                         *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30) < 0x200))
                {
                    break;
                }
                ay += dy;
                ax += dx;
            }
            j = dx * i;
            h = dy * i;
        }
        else
        {
            n = (UnkNode *)((u8 *)r - 0x20);
            v = *n->unk_08;
            m = (u8 *)n->unk_0C;
            j = *(u8 *)(m + 0x24) - *(u8 *)(o + 0x24);
            h = *(u8 *)(m + 0x25) - *(u8 *)(o + 0x25);
            if ((*(u16 *)(m + 0x14) & 0x8000) != 0 && (*(u16 *)(c + 0x14) & 0x8000) != 0)
            {
                *(s16 *)(p + 0xA) = 1;
                *(s16 *)(p + 0x50) = 0;
                break;
            }
        }
        i = __builtin_abs(j);
        d = __builtin_abs(h);
        if (i < d)
        {
            i = d;
        }
        if (i < 2)
        {
            j = 0;
            h = 3;
        }
        else
        {
            j = 1;
            h = 0;
        }
        k = *(s16 *)(*(u8 **)(w + 0x8) + 0xA);
        for (; j < i; j++)
        {
            for (; h < 4; h++)
            {
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    n->unk_10 = (u32)func_s04_8002498C;
                    q = (u8 *)n->unk_0C;
                    gi = h * 16;
                    ox = dx * gi + 0x20;
                    oy = dy * gi + 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) = (*(u8 *)(o + 0x24) + j * dx) * 64 + ox;
                    /* Both `n++; n--;' pairs below are DEVICES: they compile
                       to nothing (combine cancels the two addiu) and exist
                       only for the four weighted references each adds to
                       `n', which is what puts the n->unk_10 store in the
                       first multiply's stall window. See the park header. */
                    n++;
                    n--;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) = (*(u8 *)(o + 0x25) + j * dy) * 64 + oy;
                    n++;
                    n--;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) =
                        func_800BCB04(*(u16 *)((u8 *)n->unk_08 + 0x2),
                                      *(u16 *)((u8 *)n->unk_08 + 0x6),
                                      *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
                    e = (u8 *)n + 0x20;
                    if (*(s16 *)((u8 *)n->unk_08 + 0xA) >= 0x200)
                    {
                        *(s16 *)((u8 *)n->unk_08 + 0xA) = k;
                    }
                    k = *(s16 *)((u8 *)n->unk_08 + 0xA);
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x1000;
                    *(u8 **)(q + 0x0) = D_800DE938;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DE938 + 0x4);
                    *(s32 *)(q + 0xC) = 0x808080;
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = j * 4 + h * 2;
                    *(s16 *)(e + 0x4E) = 0;
                    *(s16 *)(e + 0x4C) = 0;
                }
            }
            h = 0;
        }
        *(s16 *)(p + 0x50) = i * 4 + 2;
        if (*(u8 **)(s + 0x60) != NULL)
        {
            n = func_8003FD64(0x112, D_80083498);
            if (n != NULL)
            {
                q = (u8 *)n->unk_0C;
                n->unk_10 = (u32)func_s04_8002498C;
                *n->unk_08 = v;
                *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x2000;
                *(s16 *)(q + 0x10) = 0;
                *(u8 **)(q + 0x0) = D_800DE938;
                *(u16 *)(q + 0x14) |= 0xC;
                *(s32 *)(q + 0x8) = *(s32 *)(D_800DE938 + 0x4);
                *(u8 *)(q + 0x4) = 0;
                *(u8 *)(q + 0x5) = 0;
                *(s32 *)(q + 0xC) = 0x808080;
                e = (u8 *)n + 0x20;
                *(u8 **)((u8 *)n + 0x20) = p;
                *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50);
                *(s16 *)(e + 0x4E) = 1;
                *(s16 *)(e + 0x4C) = 0;
            }
            for (j = 0x28; j >= 0; j--)
            {
                n = func_8003FD64(0x312, D_80083498);
                if (n != NULL)
                {
                    q = (u8 *)n->unk_0C;
                    n->unk_10 = (u32)func_s04_8002498C;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) =
                        *(u16 *)((u8 *)&v + 0x2) + (rand() & 0x3F) - 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) =
                        *(u16 *)((u8 *)&v + 0x6) + (rand() & 0x3F) - 0x20;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) =
                        *(u16 *)((u8 *)&v + 0xA) - rand() % 72 - 0x10;
                    *(s16 *)(q + 0x1C) = *(s16 *)(q + 0x1E) = 0x1000;
                    *(s16 *)(q + 0x10) = 0x60;
                    *(u8 **)(q + 0x0) = D_800DED28;
                    *(u16 *)(q + 0x14) |= 0xC;
                    *(s32 *)(q + 0x8) = *(s32 *)(D_800DED28 + 0x4);
                    *(u8 *)(q + 0x4) = 0;
                    *(u8 *)(q + 0x5) = 0;
                    *(s32 *)(q + 0xC) = 0x606060;
                    e = (u8 *)n + 0x20;
                    *(u8 **)((u8 *)n + 0x20) = p;
                    *(s16 *)(e + 0x48) = *(u16 *)(p + 0x50) + rand() % 12 + 2;
                    *(s16 *)(e + 0x4E) = 0;
                    *(s16 *)(e + 0x4C) = 0;
                }
            }
            *(s16 *)(p + 0x50) = *(u16 *)(p + 0x50) + 0x16;
        }
        func_800A56E0(0x300);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 1:
        if (t >= 0x16)
        {
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
            *(s16 *)((u8 *)b + 0xA) =
                func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                              *(u16 *)(*(u8 **)(w + 0x8) + 0xA) - 0x30);
            if (*(s16 *)((u8 *)b + 0xA) > 0)
            {
                *(s16 *)((u8 *)b + 0xA) = 0;
            }
        }
        if (*(s16 *)(p + 0x50) < 0)
        {
            if (*(u8 **)(s + 0x60) != NULL)
            {
                func_8009CE1C(*(u8 **)(s + 0x60), 8, *(u8 *)(p + 0x9), 1, *(s16 *)(s + 0x2A),
                              (u32)s, 2);
            }
            *(s16 *)(p + 0x50) = 0x10;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 2:
        if ((*(s16 *)(p + 0x52) & 0x8000) != 0)
        {
            *(s16 *)(p + 0x52) = *(u16 *)(p + 0x52) & 0x7FFF;
        }
        else if (t <= 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
