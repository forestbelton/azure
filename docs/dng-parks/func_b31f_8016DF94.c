/*   ================================================================
   LANDED 2026-11-27 by h339 (batch 37): 99 words / 99 words /
   0 ALIGNED DIFFERENCES / 0 differing.  The body below IS the landing and
   the unit copy handed back is
   scratch/azure-dng/agent-h339-parks/both/ovl_dng_b31f.c (136 defined
   bodies, 136 rows, every row 0).  Unit gate, relcand, declcheck and an
   `ovlverify --raw' read of every displacement all clean.
   ================================================================

   WHAT LANDED IT: a FOUR-SITE conjunction no one-at-a-time sweep can reach.
   Four MEMs in the entry block become ARRAY REFS through a cast pointer
   instead of plain `*(T *)(g + K)' casts, and the 0x371C publish reads the
   table INLINE instead of through a hoisted `s32 *t'.  Priced one at a time
   FROM THE BODY AT 0, flipping one member back:
       the 0x371C publish through `t' instead of inline        8 rows
       the 0x371C store as `*(s32 *)(g + 0x371C)'              7 rows
       the three zero stores as `*(s16 *)(g + 0x371x)'        14 rows
       the 0x3714 read-modify-write as `*(u16 *)(g + 0x3714)' 23 rows
   The 24-spelling table below held ALL FOUR constant, which is why it read
   15 as a floor.

   THE THREE-LINE DELTA IS RETRACTED, NOT KEPT.  Added to the landed body the
   park's `p' SET TWICE spelling costs 20 rows.  Its stated gain was closing
   fault A; the array refs close A, B and C together.

   WHAT THE PARK GOT RIGHT, RE-TAKEN AFTER THE 2026-11-27 DUMP FIX: the
   reload's sched1 LOG_LINKS really are {the (high), the +0xD2 `sb'} and
   nothing else -- and they are BYTE FOR BYTE THE SAME in the parked and the
   landed body.  So the alias escape that explains the sibling
   func_b31f_801712C4 is NOT what moved this body, and what the flags do to
   this schedule is NOT ESTABLISHED.

   FACTS RE-PRICED FROM THE BODY AT 0 -- HELD: `i' must be `s16' (`s32' is
   98 words / 28); the RMW as `(x & ~0x10) | 9' is 2 rows; the statement
   order is the floor (D_800DCF4D before the slot read 13, the `r'/`q' block
   early 28, `D_80083460h[5]' last 31).  NOW FREE, so NOT A WITNESS: the
   three zero stores written ASCENDING (0); `(u16)m >> 9' (0); the loop as
   `do { } while' (0); `*(u8 *)(D_b31f_80174704 + 0xD2) = 1' (0, because the
   excusing side must not be QImode, sched.c:856, so no `sb' site can carry
   this lever); `((s16 *)q)[0x15] = m' (0).  `D_80083460h[5] -= 1' through a
   pointer cast is 98 words / 25, so that array ref IS load-bearing.

   EVERYTHING BELOW THIS LINE IS THE PARK AS IT STOOD, kept as the record of
   what was tried.  Its row counts were all measured against a body with
   three live faults.
   ----------------------------------------------------------------
 PARK: func_b31f_8016DF94 (ovl_dng_b31f) -- 99 words / 99 words /
   15 ALIGNED DIFFERENCES.  Agents h173 (batch 35) then h308 (batch 36).
   1 member (one-member family, no replication).  OWNS NO JUMP TABLE
   (jtcheck: the unit's three tables belong to 8016B778, 8016E528 and
   801730AC).  `--breakdown': 7 register-only, 0 immediate/displacement,
   0 opcode, 8 position; 15 independent and 0 branch-derivative.  NO SYMBOL
   MISMATCHES on any row.

   WHAT IT DOES: the bank's re-entry/arming routine.  Put 1 in the parked
   record's +0xD2, zero the three halfwords at 0x8001371A/18/16, spend one
   of D_80083460's +0xA counter, set bits 0 and 3 and clear bit 4 of the
   0x80013714 word, publish a D_b31f_801748C8 row at 0x8001371C, raise
   D_800DCF4D, take the parked actor's cell through func_800A0818 into the
   payload's +0x2A, publish a D_b31f_801749E0 row into D_b31f_80174CCC with
   D_b31f_80174CD0 cleared, then walk the engine's two +0xAC actor slots,
   handing each live one to func_b31f_8016A908 and func_8009A028 and raising
   0x80000000 in its node's +0x10.

   ================================================================
   START FROM THE THREE-LINE DELTA BELOW, NOT FROM THE BODY AS PARKED.
   ================================================================

   DISPATCHER'S ANSWER TO THE QUESTION h308 ASKED -- DO NOT SWAP THE BODIES.
   It asked whether the 28-row delta body should replace this 15-row one,
   calling 28 "structurally much closer but it reads worse to parkresidue".
   Measured with the partition parkresidue now prints, that framing does not
   hold: this body is 7 register / 0 immediate / 0 opcode / 8 position, and the
   delta body is 14 / 0 / 0 / 14. The delta is better on NEITHER axis -- it is
   worse on both, and the parked body already has zero opcode rows too. What
   the delta really bought is ONE NAMED FAULT (A) closed, which is why the
   banner above is right and the swap is not.

   So: keep this body, start from the delta, and judge the next spelling on the
   PARTITION rather than on either row count.

   The body below is kept at 15 because that is the lowest ROW COUNT and
   every ranking in this project sorts on rows.  But h308 measured a
   spelling that is STRUCTURALLY MUCH CLOSER and closed the one fault three
   agents could not place.  The delta, applied to the body below:

       declare   u8 *p;          and DELETE   u8 *q;
       replace   r = *(u8 **)(D_b31f_80174704 + 0xC);
                 q = D_b31f_80174704 + 0x20;
       with      p = D_b31f_80174704;
                 r = *(u8 **)(p + 0xC);
                 p += 0x20;
       and the later `*(s16 *)(q + 0x2A) = m;' becomes `*(s16 *)(p + 0x2A) = m;'

   99 words / 28 ALIGNED (14 register-only, 0 immediate, 0 opcode,
   14 position).  Words 0..12, 20..24, 28, 34 and 36..98 then match
   EXACTLY -- including
       word 7  sw   $s2, 0x28($sp)
       word 8  lui  $s2, %hi(D_800E3D7C)
   which is the pair the park below calls "TWO INSNS SCHEDULED LATE" and
   could not produce.  The 0x3714/0x371A/18/16/0x371C displacements were
   read off the candidate by eye in that spelling and are still correct and
   still DESCENDING (14106, 14104, 14102 for the zero stores; 14100 for the
   RMW; 14108 for the publish), so the constant-base requirement is intact.

   WHY IT WORKS, AND IT IS AN EXISTING LEVER I SHOULD HAVE GREPPED FIRST.
   `docs/matching-levers.md' already holds ten headings on it -- grep
   `birthing'.  `adjust_priority' (sched.c:2550, cdk-gcc-b18) runs only when
   `reload_completed == 0', i.e. AT sched1 ONLY.  REG_DEAD notes are stripped
   before it, so `n_deaths' is always 0 and the `case 0:' arm always runs:
   `if (birthing_insn_p (PATTERN (prev))) INSN_PRIORITY (prev) = max_priority',
   and `max_priority' during scheduling is LAUNCH_PRIORITY 0x7f000001
   (sched.c:189, assigned at :3998).  `birthing_insn_p' (sched.c:2512) ends in
   `return (reg_n_sets[i] == 1);' -- so the boost is GATED ON THE DESTINATION
   PSEUDO BEING SET EXACTLY ONCE IN THE FUNCTION.  A boosted insn is picked
   the moment it is ready and, because sched1 is backward, is EMITTED AS LATE
   AS POSSIBLE.  A pseudo SET TWICE loses the boost, keeps its real priority,
   lingers in the ready list and is EMITTED EARLY.
   Read it straight off the dump: `tools/decomp/sched.py <copy> <fn> --sched1'
   prints `(7f000001)' beside every boosted insn.

   AND THIS IS A CORRECTION TO THE EXISTING HEADING "THE CURE FOR A
   `birthing_insn_p' PRIORITY FAULT IS THE BLOCK'S INSN COUNT, NOT THE
   DESTINATION'S SET COUNT".  That entry records six spellings of a
   multi-set destination costing 392-395 words and 17-45 rows and concludes
   "do not try to defeat the boost by changing the destination".  HERE THE
   MULTI-SET DESTINATION COST NO WORDS AT ALL (99/99) and bought the two
   hardest rows in the body.  The discriminator is that the second set is an
   IN-PLACE `+=' on the same pointer, which the target itself emits as
   `addiu $s0, $s0, 0x20' in the jal's delay slot -- so no live range is
   lengthened and no new quantity is created.  Re-read both entries.

   RETRACTED -- THE PARK'S STATED MECHANISM IS DISPROVED, AND ITS SIGN WAS
   BACKWARDS.  The park below says "`rank_for_schedule' ties on INSN_LUID
   with the LOWEST luid picked FIRST, so an insn with no in-block dependent
   and a HIGH luid is placed at the TOP of the block", and concludes the
   target's `lui %hi(D_800E3D7C)' must be loop.c's hoist with a luid near the
   END.  `rank_for_schedule' takes its arguments SWAPPED (`tmp = *y;
   tmp2 = *x;') and returns `INSN_LUID (tmp) - INSN_LUID (tmp2)', so the
   HIGHER luid sorts to ready[0], is picked FIRST, and is emitted LAST.  All
   24 spellings in the table below were swept off the inverted sign.
   THE PROOF OF THE SIGN STANDS (it is settled in the batch brief from two
   independent witnesses); what is retracted is this park's use of it.

   RETRACTED -- THE `(high D_800E3D7C)' IS NOT A LUID QUESTION AT ALL.
   Measured from `sched.py --sched1' and `--insn 282': it is
   `(set (reg:SI 18 s2) (high:SI (symbol_ref "D_800E3D7C")))' with
   `priority = 1, ref_count = 0' -- NOTHING IN THE BLOCK USES IT, so it sits
   in the ready list from T-1 and is only ever picked when nothing else is
   available.  It is a HOLE FILLER.  The candidate's schedule has a hole at
   T-28 (sched2) because insn 72, the 0x371C publish, is picked at T-27 and
   its producer insn 70, the table load, is queued one cycle behind it; the
   filler eats that hole and lands at word 31.  THE TARGET FILLS THE SAME
   HOLE WITH `lui $a0, %hi(D_800DCF4D)' and the filler survives to word 8.
   So the question was never "what gives it that luid" -- it is "what else is
   ready at that cycle", and the three-line delta answers it.

   THE RESIDUE IS THREE FAULTS, NOT FIFTEEN.  Do not diagnose the seven
   register rows separately:
     A. `lui %hi(D_800E3D7C)' at word 31, target word 8.
        **CLOSED by the three-line delta.**
     B. the `lw %lo(D_b31f_80174704)' reload at word 33, target word 19.
     C. `lui %hi(D_b31f_801748C8)' emitted AFTER `lhu %lo(D_800834E2)'
        instead of before it (candidate 23/24, target 25/26).  ALL SEVEN
        REGISTER-ONLY ROWS ARE DERIVATIVE OF C: in the target the table's
        `(high)' is born at word 25 while `%hi(D_800834E2)' is still live at
        word 26, so it cannot take $v0, takes $v1, and the index chain keeps
        $v0; reverse the two and the whole chain rotates.  There is no
        allocation fault here.

   B IS THE WHOLE REMAINING QUESTION AFTER THE DELTA, AND IT IS A PRIORITY
   QUESTION, NOT A POSITION ONE.  With the delta the reload OVERSHOOTS: it
   lands at word 13 and the target has it at 19 (six slots, 12 of the 28
   rows).  Measured from the sched1 dump:

     * at sched1 the reload's LOG_LINKS are ONLY {the `(high)', the +0xD2
       `sb'} -- THE CONSTANT-BASE STORES DO NOT ALIAS IT, because `g' is
       still a pseudo carrying `REG_EQUAL (const_int -2147418112)' and alias
       analysis resolves it against a `symbol_ref'.  Its priority is 2.
     * AT sched2 `g' is `$a1' holding `lui %hi(D_8001371A)' -- a REGISTER
       base -- so every one of those stores conflicts with the reload and
       sched2 can only PRESERVE whatever sched1 chose.  **This body's
       load/store order is decided entirely at sched1.**  That asymmetry is
       worth knowing before blaming sched2 for any constant-base body.
     * the reload is then blocked by the store/load hazard three times in a
       row -- `blocking insn 77 for 1 cycles' at T-51, T-52 and T-53 -- and
       comes out ahead of all three zero stores.  This is the existing
       heading "`actual_hazard' STARVES LOADS BEHIND A RUN OF STORES IN
       sched1 -- AND A BUMPED ALU PRODUCER RELEASED MID-RUN IS WHAT BREAKS
       THE RUN", and the target's shape is that entry's INTERLEAVED case
       while the delta's is its DEFAULT case.  **Read that entry.**  Its cure
       is "which store a bumped ALU producer attaches to"; here the three
       zero stores store a bare `$zero' and have no producer at all, and the
       only producer in the run is `g' itself, which the park's constant-base
       fact pins.  THAT is the unexplored corner.
     * to land at word 19 the reload has to be picked at ~T-45, ahead of the
       store run, which needs priority >= 3.  NOT TRIED: anything that gives
       the reload a predecessor of priority >= 2.

   MEASURED AND REJECTED BY h308, all from the body at 15 unless said:
     * `p = D_b31f_80174704;' as its own statement with `r' and `q' still
       taken off `p' -- i.e. p SET ONCE -- is BYTE-IDENTICAL to the body
       below at all four positions tried (after the +0xD2 store, after the
       zero stores, after H5, after the 0x3714 RMW).  NOT MEASURABLE: at
       sched1 the load is unconstrained and floats straight back.
       **This re-reads the A-table below:** its rows "r after Z 27 / r after
       H5 20 / r after RMW 22" were pricing the position of the `+0xC'
       DEREF, never the reload's.
     * with p SET TWICE the statement's position is likewise NOT MEASURABLE:
       28 at the post-Z, post-RMW and post-TBL positions alike.
     * `b = D_b31f_801748C8; t = &b[...]' (table base through a local) 24,
       with 5 OPCODE rows -- the local becomes a real pointer value.
     * `p = *(u8 *volatile *)&D_b31f_80174704;' -- NOT MEASURABLE both ways
       (15 with p set once, 28 with p set twice).  The cast does not produce
       a volatile MEM here, so THIS BODY IS NO EVIDENCE about the volatile
       lever either way.
     * the delta with `D_800DCF4D = -1;' moved ahead of the `p'/`r' block:
       35.  REJECTED.

   WHAT THE PARK'S OWN 24-SPELLING SWEEP HELD CONSTANT: every one of them
   held `q' as a SEPARATE local, i.e. held `reg_n_sets(pointer) == 1' -- and
   that is precisely the predicate that gates the sched1 priority boost.
   The table below is what was tried, not what is possible.

   MEASURED AND REJECTED by h173 -- 24 spellings, all 15 or worse.

   A. STATEMENT ORDER (the g-block, the record store, the slot read, the
      D_800DCF4D raise).  The kept order is the floor:
      | order                                                   | aligned |
      | D2, Z, H5, RMW, TBL, RQ, CF  (as below)                 |   15    |
      | ... TBL, CF, RQ   (the D_800DCF4D raise before the slot) |   22    |
      | ... RMW, RQ, TBL, CF                                     |   22    |
      | ... H5, RQ, RMW, TBL, CF                                 |   20    |
      | ... Z, RQ, H5, RMW, TBL, CF                              |   27    |
      | ... D2, RQ, Z, ...                                       |   35    |
      | RQ first, before the +0xD2 store                         |   42 (98 words) |
      | TBL before the 0x3714 read-modify-write                  |   38    |
      | D_80083460h[5] first                                     |   51    |
      | D_80083460h[5] after the 0x3714 RMW                       |   35    |
      | D_80083460h[5] last                                       |   40    |
      | the +0xD2 store after the three zero stores              |   27    |
      | the +0xD2 store after the table publish                  |   25    |
      | the +0xD2 store between the zero stores and the RMW      |   50    |
      `r' and `q' SPLIT to different positions (they share one `lw' of the
      symbol, so they need not be adjacent).  SEE THE RETRACTION ABOVE --
      these price the DEREF, not the reload:
      | r after H5, q after TBL                                  |   20    |
      | r after Z,  q after TBL                                  |   27    |
      | r after RMW, q after TBL                                 |   22    |
      | r after TBL, q last                                      |   15    |
      | q second, r after TBL                                    |   15    |
      | r after H5, q last                                       |   20    |

   B. THE TABLE ROW'S ADDRESSING.  `t = &D_b31f_801748C8[...]' then `*t'
      (the pointer-value hoist) is 15; the MEM form
      `*(s32 *)(g + 0x371C) = D_b31f_801748C8[...]' is 40.  This REPRODUCES
      func_b31f_8016DC8C's fact 2 in this file (18 rows there) at a
      different price, so it is settled: the pointer-value hoist is right.

   C. LOOP SHAPE AND LOCALS.  `for (i = 0; i < 2; i++)' 15;
      `i = 0; do { ... i++; } while (i < 2)' 15; `i != 2' as the test 17;
      the gate's pointer through a local `e' reused for the first call 17.
      `i' MUST BE `s16' -- the loop's `sll 16' / `sra 14' index and the
      `sll 16'/`sra 16'/`slti 2' test are the narrow form.

   D. ALLOCATION PRIORITY IS RULED OUT.  Three permutations of the local
      DECLARATION order (`i' first, `i' last, `e' last) all measure 15
      exactly, which is the brief's test for this.  Also free at 15: the
      index shifted as `(u16)m >> 9' instead of `m >> 9'.  Worse: the
      0x3714 read-modify-write as `(x & ~0x10) | 9' instead of
      `(x | 9) & ~0x10' is 17 (the listing's `ori' precedes its `andi').
      The D_80083460 access through a POINTER LOCAL instead of the
      `D_80083460h[5]' array reference is 15 either way, at the top of the
      body or in place -- NOT MEASURABLE here, so this body is no evidence
      about that lever.

   THE CONSTANT BASE.  This body addresses the 0x8001xxxx block through
   `g = (u8 *)0x80010000' with five displacements off one `lui', which is
   the spelling func_b31f_8016DC8C measured in this unit (a struct alias is
   16/5, a declared array 16/5, five declared symbols 19/13, five raw
   constants 21/21).  THAT MEANS A MASKED `0 differing' WOULD NOT BE
   SUFFICIENT FOR THIS BODY: ovlverify's mask ignores the displacement
   field, so the four store displacements (0x371A, 0x3718, 0x3716, 0x3714)
   and the 0x371C publish must be read against the listing by eye.  They
   are, below, and they are written DESCENDING as 8016DC8C requires.

   DECLARATIONS
   extern u16 D_800834E2;
   extern s32 D_b31f_801748C8[];
   extern u8 *D_b31f_801749E0[];
   extern u16 D_80083460h[] __asm__("D_80083460");
   extern u8 *D_b31f_80174704;
   extern u8 *D_b31f_80174CCC;
   extern s16 D_b31f_80174CD0;
   extern u8 *D_800E3D7C;
   extern u8 D_80082E80[];
   s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
   void func_8009A028(u8 *);
   void func_b31f_8016A908(u8 *p);
   END DECLARATIONS */
void func_b31f_8016DF94(void)
{
    u8 *g;
    u8 *q;
    u8 *r;
    u8 *e;
    u16 m;
    u16 x;
    s16 i;

    g = (u8 *)0x80010000;
    D_b31f_80174704[0xD2] = 1;
    ((s16 *)g)[0x1B8D] = 0;
    ((s16 *)g)[0x1B8C] = 0;
    ((s16 *)g)[0x1B8B] = 0;
    D_80083460h[5] -= 1;
    ((u16 *)g)[0x1B8A] = (((u16 *)g)[0x1B8A] | 9) & ~0x10;
    ((s32 *)g)[0xDC7] = D_b31f_801748C8[(D_800834E2 >> 9) & 7];
    r = *(u8 **)(D_b31f_80174704 + 0xC);
    q = D_b31f_80174704 + 0x20;
    D_800DCF4D = -1;
    m = func_800A0818(r[0x24], r[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
    *(s16 *)(q + 0x2A) = m;
    D_b31f_80174CD0 = 0;
    D_b31f_80174CCC = D_b31f_801749E0[(m >> 9) & 7];
    for (i = 0; i < 2; i++)
    {
        if (*(u8 **)(D_800E3D7C + i * 4 + 0xAC) != NULL)
        {
            func_b31f_8016A908(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            func_8009A028(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
            *(s32 *)(e + 0x10) |= 0x80000000;
        }
    }
}
