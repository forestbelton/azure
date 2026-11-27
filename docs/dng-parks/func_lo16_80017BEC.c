/* func_lo16_80017BEC -- ovl_dng_lo16, 180 target words.
   PARKED by agent h181, batch 35, 2026-11-25 at 180 words / 51.
   SWEPT by agent h331, batch 35, 2026-11-27, still 180 / 51.
   ADVANCED by agent h343, batch 35, 2026-11-27: now 180 words / 42 ALIGNED
   DIFFERENCES.  Nine rows closed on ONE source change, h331's central
   diagnosis is RETRACTED with its proof left standing, h331's fact 2 is
   RETRACTED AS APPLIED and its two devices removed, and the residue is four
   decisions.  Reproduces: a fresh parksplice of the body below measures
   180 words / 42 aligned differences, and the standalone onefunc probe agrees.

   WHAT IT IS: the auto-walk that drags the party marker from the spot
   func_lo16_80017F88 picks to a reachable neighbour, step by step, until
   func_lo16_80017EBC's open-cell count runs out.  It is NOT a twin of
   anything; its callees are all in this unit.

   THE FOUR-ARGUMENT CALL IS REAL AND IT MATTERS.  At 0x80017E24 the listing
   is `jal func_lo16_8001816C' with `addiu $a3, $zero, 0x1' computed
   immediately before it and dead after.  func_lo16_8001816C is LANDED in this
   unit at 102/102 with THREE parameters and does not read $a3.  So the
   original declaration had four and the definition ignores the fourth; the
   project fix is the unit-local alias

       s32 func_lo16_8001816C_4(s16, s16 *, s16 *, s16)
           __asm__("func_lo16_8001816C");

   which leaves the landed definition alone.  Do not add a fourth parameter to
   the definition.  The sibling func_lo16_80017F88 (parked, 121 words) is the
   same routine WITH the fourth parameter live, which is why the pair exists.

   =====================================================================
   WHAT h343 CHANGED, AND IT IS ONE LINE OF SCOPE
   =====================================================================

   `bd = D_8006CCE8;' and `be = D_8006CCD8;' MOVE ABOVE THE `for (;;)' loop,
   and the tail subscripts are read THROUGH them -- `be[best]' and `bd[best]'
   instead of `D_8006CCD8[best]' and `D_8006CCE8[best]'.  Nothing else.

       as parked (bases inside the loop)                      180 / 51
       bases hoisted above `for (;;)', tail through be/bd     180 / 42   KEPT
       bases back inside the loop, tail still through be/bd   183 / 89

   THE WORDS THAT MOVED: words 49-54 (h331's G3, 6 rows) and words 94-96
   (h331's RETRACTION-2 delay slot, 3 rows) left the diff entirely.  The third
   figure above is the control: the hoist ABOVE the outer loop is the whole
   fact, and the tail subscript spelling alone buys nothing.

   =====================================================================
   RETRACTION 3 -- "FIND THE EIGHTH QUANTITY" WAS IMPOSSIBLE AS POSED
   =====================================================================

   h331's NEXT AGENT note said: do not start at the delay slot, do not reach
   for a reference bump, find the eighth quantity so the `la' temp reaches
   $t1.  The first two clauses are right.  The third cannot be done, and the
   reason is in our own `.greg' dump:

       ;; Need 1 reg of class GR_REGS (for insn 397).
       Spilling reg 9.

   printed twice.  $t1 is register 9, and it is RELOAD's SPILL REGISTER -- in
   the candidate AND in the target, both of which reload the spilled `u16 sr'
   with `lhu $t1, 0x18($sp)'.  reload1.c's spill_hard_reg evicts every pseudo
   assigned to a spilled hard register, so NO added quantity can ever make an
   allocated pseudo land in $t1.  Confirmed from the other side: in the
   candidate's emitted asm $9 appears exactly twice, as `lhu $9,24($sp)' and
   `sll $4,$9,16' -- the sr reload and nothing else.

   SO WHAT ARE THE TARGET'S FOUR $t1 SYMBOL MATERIALISATIONS (words 49-50,
   52-53, 95-96, 98-99)?  They are RELOAD REMATERIALISATIONS of two pseudos
   that got NO REGISTER AT ALL.  The route is therefore the OPPOSITE of the
   park's: the two table-base pseudos must LOSE their register, not win a
   better one.  The mechanism, and it is why the hoist works:

   * a base set above `for (;;)' and used inside it spans basic blocks, so it
     is a GLOBAL allocno rather than a local quantity;
   * its set is `(set (reg) (symbol_ref))', so local-alloc.c's
     update_equiv_regs attaches a REG_EQUIV and then does
     `reg_live_length[regno] *= 2;' -- with its own comment "Note that the
     statement below does not affect the priority in local-alloc!", i.e. it
     affects the GLOBAL one, HALVING it;
   * the two land LAST in the allocation order -- `;; 18 regs to allocate:
     100 83 172 99 89 90 98 190 193 95 96 97 91 104 82 88 87 94' -- and
     pseudos 87 and 88 appear in that list and in NO `Register dispositions'
     entry.  They have no hard register.
   * reload then emits `lui'/`addiu' into the spill register at each use,
     which is the target's shape at all four sites.

   AND h331'S "G2, G3, G4 AND G5 ARE FOUR INSTANCES OF ONE SHORTFALL" IS
   REFUTED.  G3 and the delay slot closed together on this one change; G2 and
   G4 are BYTE-IDENTICAL afterwards, same row addresses, same registers.  They
   were at most two instances, and probably two unrelated ones.

   =====================================================================
   RETRACTION 4 -- h331's FACT 2 IS NOW INERT.  BOTH DEVICES REMOVED.
   =====================================================================

   Fact 2 was the two `do { } while (0)' reference bumps on `h', measured on
   the pre-hoist body at both=51, either=58, neither=58.  THAT MEASUREMENT IS
   NOT WRONG AND ITS PROOF STANDS.  On the hoisted body it is worth nothing:

       both wrappers                                          180 / 42
       the `best >= 0' arm's wrapper only                     180 / 42
       neither wrapper                                        180 / 42

   and all three produce the IDENTICAL 42 row addresses.  The allocation order
   prints `... 95 96 97 91 ...' in every one of the three.  So the body below
   carries NO do-while devices, which is also what the brief prefers.

   =====================================================================
   THE 42 ROWS -- FOUR DECISIONS
   =====================================================================

   F1 -- 9 rows, words 23, 24, 46, 55, 84, 91, 136, 144, 145.  NEW, AND
      INTRODUCED BY THE HOIST.  `h' and `best' have swapped: the target has
      h in $s4 and best in $s5, the candidate the reverse.  The parked body
      got this RIGHT, so this is a regression traded for G3 plus the delay
      slot, nine rows for nine, and it is the one open decision.
      MECHANISM: h is pseudo 96, best is pseudo 95.  The parked body's order
      was `... 96 95 ...' and the hoisted body's is `... 95 96 ...'.
      allocno_compare (global.c) returns `v1 - v2' when the two priorities are
      EQUAL, and allocno numbers follow pseudo numbers, so best(95) wins an
      exact tie.  The hoist removed the two symbol materialisations from inside
      the outer loop, which SHORTENED `best's live range and raised its
      priority to the tie.
      NOT reachable by a reference bump any more -- see RETRACTION 4; the
      margin is wider than 8 refs against 10.  UNTRIED, and in this order:
      lengthen `best' without spending a word, or shorten `h'.
   F2 -- 12 rows, words 32-37 and 151-156.  h331's G2, UNCHANGED.  The c1 and
      c3 cell addresses, a three-quantity permutation with the insn order
      already identical: target oy $v0 / g->unk_14 $v1 / ox $a0, candidate
      oy $v0 / ox $v1 / g->unk_14 $a0.  h331's operand-order sweep and its
      local-alloc.c three-quantity argument are in the history below.
   F3 -- 9 rows, words 65, 67, 68, 70-75.  h331's G4, UNCHANGED.  A three-way
      rotation in the inner-loop cell address, insn order identical.
   F4 -- 12 rows: the insertions at 101 and 102, the deletions at 117 and 118,
      and words 115-120, 124, 126.  `cnt--'s emitted position (h331's
      RETRACTION 1) and the local rotation it drags with it.  h331 measured
      five source slots at 53/64/51/51/51 and recorded the position as NOT
      MEASURABLE from source, which is still the state.

   SO: 42 = 9 + 12 + 9 + 12, four decisions.  AND THE ORIGINAL 51 WAS FIVE --
   these four plus the table-base decision, which was worth 9 rows (G3's 6 and
   the delay slot's 3) and is now closed.

   =====================================================================
   ALSO MEASURED BY h343
   =====================================================================

   * a THIRD `do { } while (0)', around the FIRST `h =' call: 179 / 52.  ONE
     WORD SHORT -- it loses the `h' copy and rewrites the whole prologue.  Do
     not try to raise `h's refs this way.
   * `-0x400' as a cross-block single-use constant local assigned just before
     `for (;;)' and read once in the call: 180 / 53, priced from the 51 body.
     FREE IN WORDS as the brief predicts, and 2 rows WORSE.  The free +1 lever
     is real here and points the wrong way.

   =====================================================================
   FACTS CARRIED FORWARD FROM h181 AND h331 -- still load-bearing
   =====================================================================

   1. THE THREE SINGLE-USE CELL POINTERS MUST BE THREE SEPARATE LOCALS
      (`c1', `c2', `c3'), with `c' kept only for the inner loop.  As ONE
      function-scope `c' the pointer becomes a GLOBAL allocno -- 24 refs
      across 25 insns, priority 3.84, allocated second -- and takes $a3 for
      the whole body: 180 words / 70 differing.  Measured splits:
          all three separate, `c' for the inner loop only          51
          the two tail sites separate, site 1 on `c'               58
          the two tail sites sharing one extra local               70
          site 1 separate only                                     66
          site 1 separate plus the tails sharing                   63
      Inlining the three sites measures the same 51, so the three NAMES are a
      readability choice; the SPLIT is the fact.
   3. THE SHARED `return 0' BLOCK IS REACHED BY `goto' FROM INSIDE THE LOOP,
      and the label sits INSIDE the gate's then-arm.  Written as three
      ordinary `return 0' statements jump_optimize cross-jumps them onto the
      last and inverts the gate: 77 differing.  A `break' out of the
      `for (;;)' is the same 77 shape.  BOTH the `found == 0' exit AND the
      else-arm's `h >= 0x200' exit must be `goto fail' -- with only one
      converted it is still 84.  `fail:' after the gate instead of inside it
      measures the same.
   4. `i' and `found' are `s32'; `h', `cnt', `best' and `ox'/`oy' are `s16';
      `sr' is `u16'.  As `s16 i' the latch needs a sign extension and a copy
      where the target has a bare `addiu $s0,$s0,-1' / `bgez $s0'; as
      `s16 found' the `beqz $s3' needs its own `sll'.  `u16 sr' is what gives
      `sh $v1, 0x18($sp)' of the RAW parameter and the `lhu $t1, 0x18($sp)'
      reload at the use -- it is spilled in both target and candidate, and
      RETRACTION 3 above turns on that being true.
   5. THE CELL BASE IS AN `s32' `cb', not a `UnkDungeonCell *', and the
      subscript is `(ox + (oy << g->unk_14)) * 6 + cb' -- INDEX FIRST.  Same
      rule as func_lo16_80017F88's park fact 1 and func_lo16_80019A84.  The
      `(ox + ...)' order is also what ties the `* 6' chain's first `addu' to
      ox's register, which is what the target does.  Read F2 before changing
      it.
   6. `g' IS A FUNCTION-SCOPE LOCAL here (nine refs across 282 insns, $fp in
      both), which INVERTS func_lo16_80017F88's park fact 2 in the same unit.
      The frame is the discriminator: this body saves TEN callee-saved
      registers plus $fp.
   7. THE TWO TABLE POINTERS ARE INITIALISED IN TWO STEPS --
      `bd = D_8006CCE8; p2 = bd + 7;' -- because `p2 = &D_8006CCE8[7]' folds
      the +0xE into the R_MIPS_LO16 addend and loses the target's third insn.
      AMENDED BY h343: the two bases must still be TWO pseudos (merged into
      one it is 80 differing) and they must now live ABOVE the outer loop.

   h181's SIX SOURCE REORDERINGS OF THE TWO TABLE STATEMENTS are kept as the
   evidence for h331's RETRACTION 2, and h331's reading of that retraction --
   that the `bltz' delay slot follows from which register `best * 2' gets --
   survives h343's change, because the delay-slot rows closed when the two
   `la' temps stopped taking registers at all:
       ox then oy, both `(u16)' casts (as below)                 51
       oy then ox                                                79
       table read as the FIRST operand of the `+'                77
       `ox += ...' instead of `ox = ox + ...'                    70 variant
       `&D_8006CCD8[best]' into a pointer local first            83
       `*(s16 *)((u8 *)D_8006CCD8 + best * 2)'                   87
   h331's `.greg' reading for that retraction, which also still holds:
       ;; 16 regs to allocate: 100 83 172 99 89 90 98 194 197 96 95 97 91 ...
   with `100 in 3' ($v1), `83 in 4' ($a0), `172 in 2' ($v0), both 100 and 83
   conflicting with hard register 2, and 172 carrying `preferences: 2 4'.
   h343 adds only that 100 and 83 were never going to reach $t1.

   =====================================================================
   WHAT h343's SWEEP HELD CONSTANT -- the next agent's room
   =====================================================================

   Every cell kept: the three separate `c1'/`c2'/`c3' locals (fact 1); the
   `goto fail' shape (fact 3); every declared width (fact 4); `s32 cb' with
   the index first (fact 5); `g' function-scope (fact 6); the two-step
   table-pointer init (fact 7); `cnt--'s position; and both cell-address
   operand orders.  It varied ONLY the table bases' SCOPE, the tail subscript
   spelling, the number of `do { } while (0)' wrappers, and one constant
   local.  So it says nothing about F2, F3 or F4, and nothing about how to
   lengthen `best'.

   NEXT AGENT: F1 is a priority TIE and the tie-break is the pseudo number, so
   it needs a LENGTH change on `best' or on `h', not a reference bump.  F2 and
   F3 are the same three-quantity-permutation shape at two sites and were
   never touched by this change.  Do not re-run the wrapper sweep and do not
   look for a quantity that reaches $t1.

   FIGURES IN THIS HEADER ARE FROM `aligndiff' ON THE REAL UNIT COPY.
   `ovlverify' on the same body reads 180/180 and 52 differing (masked).
   Unit gate on the copy carrying this body: 64 names, 64 rows, every other
   defined body 0 differing, this function named in the list.

   DECLARATIONS
   extern u32 D_8008333C[];
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   typedef struct UnkDungeonCell
   {
       u16 unk_00;
       u16 unk_02;
       u16 unk_04;
   } UnkDungeonCell;
   typedef struct UnkDngLo16Grid
   {
       UnkDungeonCell *unk_00;
       u8 pad_04[0x10];
       s16 unk_14;
       s16 unk_16;
       s16 unk_18;
       s16 unk_1A;
       s16 unk_1C;
       s16 unk_1E;
   } UnkDngLo16Grid;
   s32 func_lo16_80017F88(s16, s16 *, s16 *, s16);
   s32 func_lo16_8001816C_4(s16, s16 *, s16 *, s16) __asm__("func_lo16_8001816C");
   s16 func_lo16_80017EBC(s16);
   s32 func_lo16_80018304(s16, s16, s16, s16);
   s32 func_800BCB04(s32, s32, s16);
   END DECLARATIONS */
s16 func_lo16_80017BEC(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    UnkDungeonCell *c3;
    s16 *bd;
    s16 *be;
    s16 *p1;
    s16 *p2;
    s32 cb;
    s16 ox;
    s16 oy;
    u16 sr;
    s16 best;
    s16 h;
    s16 cnt;
    s32 found;
    s32 i;
    u16 v;

    cb = (s32)D_8008333C[0];
    g = (UnkDngLo16Grid *)D_8008333C;
    sr = r;
    h = (s16)func_lo16_80017F88(r, &ox, &oy, 0);
    if (h >= 0x200)
    {
    fail:
        return 0;
    }
    {
        c1 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
        c1->unk_04 |= 0x100;
        cnt = func_lo16_80017EBC(r);
        bd = D_8006CCE8;
        be = D_8006CCD8;
        for (;;)
        {
            best = -1;
            found = 0;
            i = 7;
            p2 = bd + 7;
            p1 = be + 7;
            for (; i >= 0; i--)
            {
                if ((s16)func_lo16_80018304(ox, oy, h, i) != 0)
                {
                    c = (UnkDungeonCell *)(((ox + *p1) + ((oy + *p2) << g->unk_14)) * 6 + cb);
                    v = c->unk_04;
                    if ((v & 0x100) == 0)
                    {
                        c->unk_04 = v | 0x200;
                        best = i;
                    }
                    found++;
                }
                p2--;
                p1--;
            }
            if (found == 0)
            {
                goto fail;
            }
            if (best >= 0)
            {
                ox = (u16)ox + (u16)be[best];
                oy = (u16)oy + (u16)bd[best];
                c2 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
                cnt--;
                c2->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
                h = (s16)func_800BCB04((ox * 64 + 0x20) & 0xFFE0,
                                       (oy * 64 + 0x20) & 0xFFE0, -0x400);
            }
            else
            {
                h = (s16)func_lo16_8001816C_4((s16)sr, &ox, &oy, 1);
                if (h >= 0x200)
                {
                    goto fail;
                }
                c3 = (UnkDungeonCell *)((ox + (oy << g->unk_14)) * 6 + cb);
                cnt--;
                c3->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
            }
        }
    }
}
