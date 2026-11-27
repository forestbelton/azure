/* PARK: func_s60_80024D84, csrc/ovl_dng_s60.c, agent-h278 then agent-h363,
   2026-11-26.

   TARGET 281 words.  BEST BUILT 281 words, 11 ALIGNED DIFFERENCES, ALL
   ELEVEN REGISTER-ONLY (tools/decomp/aligndiff.py --breakdown: 11
   independent, 0 branch displacements).  The body below is UNCHANGED from
   agent-h278's; what is new is that THE ARITHMETIC IS SOLVED and the park's
   two closing claims about it are retracted below, with the correct
   computation and a measurement that flips the order.

   VERDICT (unchanged, and it is right): ALLOC, and it is ONE PAIR OF
   REGISTERS.  Every opcode, immediate and displacement matches and nothing
   is moved.  The loop counter `i' and the top-vertex colour `c1' hold each
   other's callee-saved register: the target has i in $s6 and c1 in $s5, this
   body has i in $s5 and c1 in $s6.  The 11 rows are words 105, 117, 141,
   207, 211, 214, 216, 228, 235, 250 and 253 -- every site either variable is
   named at.

   ========================================================================
   RETRACTED: "the arithmetic that would say how big a nudge is needed is not
   available from any dump this body produces".  IT IS AVAILABLE, IT IS
   `.lreg''s OWN TWO NUMBERS, AND IT REPRODUCES THE DUMPED ORDER EXACTLY.
   ========================================================================

   global.c's allocno_compare priority is
   floor_log2 (n_refs) * n_refs / live_length, and `.lreg''s header line
   gives both terms ("Register N used R times across L insns").  For this
   body:

       c2  reg 86   8 refs / 76 insns   floor_log2 8 = 3   ->  3157
       i   reg 84  11 refs / 137 insns  floor_log2 11 = 3  ->  2408
       c1  reg 85   9 refs / 113 insns  floor_log2 9 = 3   ->  2389
       c3  reg 87   7 refs / 62 insns   floor_log2 7 = 2   ->  2258

   and `.greg' prints `;; 22 regs to allocate: ... 86 84 85 87' -- c2, i, c1,
   c3, which is that list in descending priority, EXACTLY.  The target needs
   86 85 84 87.  So the whole park is a 19-parts-in-10000 gap between c1 and
   i, and it is a NUMBER, not a mystery.

   WHY THE PREVIOUS PARK CONCLUDED OTHERWISE, because the mistake is worth
   knowing: it reported "c3 scores highest of the four on them and is
   allocated LAST" and took that as proof the numbers were the wrong ones.
   c3 scores LOWEST (2258) and is allocated last, which is agreement, not
   contradiction.  Drop the floor_log2 factor and you get exactly the
   inverted ranking the park reported -- 7/62 = .1129 > 8/76 = .1053 >
   11/137 = .0803 > 9/113 = .0796 -- so the park was ranking bare
   refs/length.  THE floor_log2 FACTOR IS THE WHOLE DIFFERENCE between a
   dump that disagrees with you and a dump that tells you the answer.
   (Also retracted with it: the inference that "the two priorities are NOT
   equal, so allocno_compare's `return v1 - v2' tie-break is never reached".
   The premise is true and the figures above confirm it -- 2408 against
   2389 -- but it was reached from a declaration-order sweep rather than
   from the numbers, and it is the 19-point gap that matters.)

   THE WINDOWS, computed from those four figures.  Anything that puts c1
   strictly above i and strictly below c2 closes this park:

       c1 refs 9 -> 10, length unchanged   3*10/113 = 2654   IN WINDOW
       c1 refs 9 -> 11                     3*11/113 = 2920   IN WINDOW
       c1 refs 9 -> 12                     3*12/113 = 3185   OVERSHOOTS c2
       c1 length 113 -> 112 or below       27/112   = 2410   IN WINDOW
         (the whole window is length 86..112 at 9 refs)
       i length 137 -> 139..146            33/139   = 2374   IN WINDOW
         (below 139 it does not pass c1; above 146 it falls below c3)
       i refs 11 -> 10                     3*10/137 = 2189   FALLS BELOW c3

   THAT c1 NEEDS ONE MORE REFERENCE IS MEASURED, NOT INFERRED.  Spelling the
   final `func_s60_80024770(c1, c2, c3)' argument as
   `c1 | (c1 & 0xFE000000)' -- a mask against bits the value provably cannot
   carry -- takes c1 to 10 refs / 115 insns in `.lreg' and `.greg' then
   prints

       ;; 23 regs to allocate: ... 86 85 84 87

   i.e. c2, c1, i, c3 -- THE TARGET'S ORDER.  So the diagnosis is closed and
   the park is now a search for a CHEAP bump, not for a mechanism.  Why that
   particular bump is not the answer: it is free in WORDS (281, so combine
   does delete the and/or) but its two pseudos are still live at global_alloc
   -- 23 allocnos where the clean body has 22 -- $s7 is saved, the frame goes
   from -0x38 to -0x40, and the body measures 24 to 38 rows.  Same for the
   bump placed inside the loop (`t1 = c1 | (c1 & 0xFE000000);', 281 / 24,
   $s7 again) and at the opening call (281 / 24).

   SO THE REMAINING TASK IS EXACTLY THIS, and it is one sentence: find a
   reference to `c1' that SURVIVES cse1, is COUNTED by flow, and leaves NO
   PSEUDO ALIVE AT global_alloc.  What blocks the obvious candidates:

     - a mask on the REGISTER (`c1 &= 0x1FFFFFF;') cannot be folded by
       combine, because `set_nonzero_bits_and_sign_copies' only records
       `reg_nonzero_bits' for a pseudo with `reg_n_sets == 1' and c1 is set
       twice (once before the loop, once inside it).  A mask on the DEFINING
       EXPRESSION does fold -- nonzero_bits of `(X & 0xFF) * 0x10101' is
       0x01FFFFFF, since combine.c's MULT arm adds the two widths 8 + 17 --
       but it adds no reference to the REGISTER, which is what is counted.
     - a plain copy (`t1 = c1;' outside the loop) is propagated away by cse1
       before flow ever counts it; this is already in the corpus.
     - a `do { } while (0)' round the c1 assignment doubles the set's weight
       to the right number and loses far more to sched.c's loop_notes
       barrier: 281 / 46.  agent-h278's `do { t1 = c1; } while (0)' inside
       the loop is the same failure at 282 / 58.
     - a reference inside the loop is worth 2, not 1 (flow.c:2122 weights by
       loop_depth), and 11 refs is still in the window, so an in-loop bump is
       allowed -- it just has to be free.

   RETRACTED, WITH ITS REPLACEMENT PROOF: "shortening c1's live range" by
   STATEMENT ORDER.  Not stated by the previous park, but it is the obvious
   next move from the window above and it does not work, so it is recorded
   here rather than left for the next agent.  Moving BOTH the `c1 = ...' and
   `c3 = ...' assignments below the three `sp->unk_38/48/58' stores is
   BYTE-IDENTICAL -- 281 / 11, the same 11 rows, and `.lreg' still reads
   11/137, 9/113, 8/76, 7/62 and `.greg' still prints 86 84 85 87.  The
   reason is that REG_LIVE_LENGTH is measured on the POST-cse RTL, where the
   position of `(set c1 ...)' is fixed by the shared multiply chain and not
   by the source statement order.  AND c1 MUST BE ASSIGNED BEFORE c3: swap
   them and the body measures 281 / 24, because the target computes 24r as
   `sll 1 / addu / sll 3' and then 23r as `subu 24r - r' (target words
   108..111), and reversing the two assignments breaks that CSE chain.  That
   is also a new fact about the body: the three colour constants 23, 24 and
   29 share one multiply chain seeded by 24r.

   WHAT THE FUNCTION IS (agent-h278, unchanged).  It builds a 23-segment
   translucent ribbon in the PSX scratchpad: `sp' is the UnkDngS60PolySP at
   the constant 0x1F800000 that the unit's landed func_s60_80024770
   (POLY_GT3) and func_s60_80024A30 (POLY_GT4) read their six vertices out
   of.  A brightness ramp `r' is picked from the actor's state at +0x4,
   divided by 29, and scaled by 23 / 24 / 29 to greyscale the opening
   triangle; the loop walks 23 pairs of angles out of the actor record with
   two-byte stride, projects them through func_800644B8 and func_80064584
   (sin / cos), and emits one GT4 per step with the previous and current
   greyscales as its four vertex colours.  The closing block re-publishes the
   last ring and emits one more GT3.  1 member, 281 words (dngfam.py) -- no
   replication value.  OWNS NO JUMP TABLE: the dispatch on *(s16 *)(p + 0x4)
   is a balanced compare tree over {0,1,2,3}, under cc1psx's five-case
   threshold.  relcand: ok, 0 data symbols, 13 calls.  declcheck s60 --src:
   clean.

   THE MAGIC DIVISOR IS 29, computed numerically, not by hand.  The listing
   has lui 0x8D3D / ori 0xCB09 / mult / mfhi / addu / sra 4 / subu(sra 31),
   gcc's add-variant signed divide; brute-forcing the quotient function
   against x / d over ten probe values gives d = 29 uniquely.

   THE DONOR is the landed func_s28_80024A64 (csrc/ovl_dng_s28.c, 348 words,
   3 params, s32 return), found by GREPPING THE LISTING'S OWN SHAPE: the
   constant 0x1F800048 appears in exactly THREE listings in the corpus and
   two are landed bodies in ovl_dng_s28.  Its
   `UnkDngS28PolySP *sp = (UnkDngS28PolySP *)0x1F800000;' idiom, its
   `(f(angle) >> 4) * radius << 8' vertex form and its `sp->unk_A = sp->unk_B'
   ring-shuffle are this body's verbatim.  AND THE UNUSED TYPEDEF IN THIS
   UNIT NAMED THE SHAPE FIRST: `UnkDngS60PolySP' sits in the declaration
   block with no user among the 13 landed bodies that have it in scope.

   MEASUREMENT TABLE.  agent-h278's rows are MID-FIGHT (the body never
   reached 0, so each prices its spelling AND the live exchange together);
   agent-h363's rows are all off the 281 / 11 body below.

   | spelling                                                | words | rows |
   |---------------------------------------------------------|-------|------|
   | the body as parked                                      |  281  |  11  |
   | THE SIX LOOP READS AS SUBSCRIPTS OFF p, p + i * 2 + K    |  281  |  11  |
   |   ... a walked cursor, q = p; ... ; q += 2;              |  281  |  22  |
   | case 1 and case 2 as TWO SEPARATE ARMS, same body        |  281  |  11  |
   |   ... written case 1: case 2: sharing one arm            |  282  |  66  |
   |   ... the same, measured before the cursor fix           |  281  | 123  |
   | the OLD c1 saved to a temp, c1 and c2 assigned direct    |  281  |  11  |
   |   ... new values in t1/t2 then c1 = t1; c2 = t2;         |  282  |  22  |
   | c2 = c3 AFTER the opening func_s60_80024770 call         |  281  |  11  |
   |   ... before it                                          |  281  |  37  |
   | default arm as r = r & 0xFFFF                            |  281  |  11  |
   | --- agent-h363, all re-priced on the 281 / 11 body ---   |       |      |
   | c1 and c3 assignments moved below the three sp stores    |  281  |  11  | BYTE-IDENTICAL, .lreg unchanged
   | c3 assigned before c1 (both before the sp stores)        |  281  |  24  | breaks the 24r -> 23r multiply chain
   | c3, sp stores, then c1                                   |  281  |  24  | same cause
   | `c1 | (c1 & 0xFE000000)' at the final call               |  281  |  24  | ORDER BECOMES 86 85 84 87 (correct); 23 allocnos, $s7 saved, frame -0x40
   | `t1 = c1 | (c1 & 0xFE000000);' inside the loop           |  281  |  24  | same
   | `c1 | (c1 & 0xFE000000)' at the opening call             |  281  |  24  | same
   | do { c1 = (r * 23 >> 16 & 0xFF) * 0x10101; } while (0)   |  281  |  46  | loop_notes barrier
   | NOT MEASURABLE, identical 11 rows and identical rows:    |       |      |
   |   declaring i first among the s32 locals, or last        |  281  |  11  |
   |   t1 = c1 and c3 = c2 in either order                    |  281  |  11  |
   |   a local for the opening r * 24 colour, or inline       |  281  |  11  |
   |   q += 2 before or after the GT4 call (cursor form)      |  281  |  22  |
   | ALLOCATION ATTEMPTS, all worse:                          |       |      |
   |   do { t1 = c1; } while (0)                              |  282  |  58  |
   |   do { } while (0) round the whole colour-and-emit block |  283  | 118  |

   WHY THE CURSOR FOLDS, read off the compiler and off a landed comment
   (agent-h278, unchanged and still correct).  With `q = p; ... q += 2;' the
   ten address uses of q are all DEST_ADDR givs on one biv; loop.c's
   combine_givs merges all ten onto giv_array[0], which is the LAST giv in
   the loop because record_giv PREPENDS (`v->next_iv = bl->giv; bl->giv = v'),
   so the base becomes q + 0x84 -- the offset of the last read.  The
   accumulated lifetime and benefit then clear the
   `v->lifetime * threshold * benefit < insn_count' test and `biv 84 was
   eliminated' is printed verbatim in the -da .loop dump of a single-function
   probe.  The displacements come out -0x30, -0x6C, -0x3C, -0x78, 0xC and 0.
   The landed func_800D6C18 in csrc/ovl_dungeon_800D50FC.c already prices this
   exact mechanism in its own header, and its cure -- writing the reads as
   subscripts off p -- carried here for 11 rows.

   WHAT IS STILL NOT ESTABLISHED, marked as such.  (a) Whether the target's
   source differs from this body at all: every window above could also be
   reached by a spelling that changes c1's reference count naturally, and I
   did not find one, so "this body plus one free reference" is a HYPOTHESIS
   about the author, not a fact.  (b) Whether `.lreg''s refs and length are
   still the numbers global_alloc sees after regmove and local_alloc have run
   -- they reproduce the order for this body, which is evidence but not proof,
   and the brief's standing warning that they are the wrong units should be
   read as "check, do not assume" rather than as "do not compute".

   DECLARATIONS
   s32 func_800644B8(s32);
   s32 func_80064584(s32);
   s32 func_s60_80024770(s32 a, s32 b, s32 c);
   s32 func_s60_80024A30(s32 a, s32 b, s32 c, s32 d);
   typedef struct UnkDngS60PolySP
   {
       u8 *unk_00;
       s32 unk_04;
       s32 unk_08;
       s32 unk_0C;
       s16 unk_10;
       s16 unk_12;
       s16 unk_14;
       u8 pad_16[0x2];
       s16 unk_18;
       s16 unk_1A;
       s16 unk_1C;
       u8 pad_1E[0x2];
       s16 unk_20;
       s16 unk_22;
       s16 unk_24;
       u8 pad_26[0x2];
       s16 unk_28;
       s16 unk_2A;
       s16 unk_2C;
       u8 pad_2E[0x2];
       s32 unk_30;
       s32 unk_34;
       s32 unk_38;
       u8 pad_3C[0x4];
       s32 unk_40;
       s32 unk_44;
       s32 unk_48;
       u8 pad_4C[0x4];
       s32 unk_50;
       s32 unk_54;
       s32 unk_58;
       u8 pad_5C[0x4];
       s32 unk_60;
       s32 unk_64;
       s32 unk_68;
       u8 pad_6C[0x4];
       u16 unk_70;
       u16 unk_72;
       u16 unk_74;
       u16 unk_76;
       u16 unk_78;
       u16 unk_7A;
       u16 unk_7C;
       u16 unk_7E;
   } UnkDngS60PolySP;
   END DECLARATIONS
*/
s32 func_s60_80024D84(u8 *p, UnkVec *b, u8 *s)
{
    UnkDngS60PolySP *sp = (UnkDngS60PolySP *)0x1F800000;
    s32 i;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 t1;
    s32 r;

    r = 0;
    switch (*(s16 *)(p + 0x4))
    {
    case 0:
        r = *(s16 *)(p + 0x6) * 0x140000;
        break;
    case 1:
        r = 0xA00000;
        break;
    case 2:
        r = 0xA00000;
        break;
    case 3:
        r = (0xA0 - *(s16 *)(p + 0x6) * 20) << 16;
        break;
    default:
        r = r & 0xFFFF;
        break;
    }
    r = r / 29;
    sp->unk_30 =
        (func_800644B8(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    sp->unk_40 =
        (func_800644B8(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_50 =
        (func_800644B8(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    sp->unk_34 =
        (func_80064584(*(s16 *)(p + 0x50) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x14) << 8;
    sp->unk_44 =
        (func_80064584(*(s16 *)(p + 0x52) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0x16) << 8;
    sp->unk_54 =
        (func_80064584(*(s16 *)(p + 0x46) + *(s16 *)(p + 0x8)) >> 4) * *(s16 *)(p + 0xA) << 8;
    c1 = (r * 23 >> 16 & 0xFF) * 0x10101;
    c3 = (r * 29 >> 16 & 0xFF) * 0x10101;
    sp->unk_38 = *(s16 *)(p + 0x8C) << 16;
    sp->unk_48 = *(s16 *)(p + 0x8E) << 16;
    sp->unk_58 = *(s16 *)(p + 0x82) << 16;
    func_s60_80024770((r * 24 >> 16 & 0xFF) * 0x10101, c1, c3);
    c2 = c3;
    sp->unk_60 = sp->unk_50;
    sp->unk_64 = sp->unk_54;
    sp->unk_68 = sp->unk_58;
    for (i = 0; i < 0x17; i++)
    {
        sp->unk_30 = sp->unk_40;
        sp->unk_40 = (func_800644B8(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0x18) << 8;
        sp->unk_50 = sp->unk_60;
        sp->unk_60 = (func_800644B8(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0xC) << 8;
        sp->unk_34 = sp->unk_44;
        sp->unk_44 = (func_80064584(*(s16 *)(p + i * 2 + 0x54) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0x18) << 8;
        sp->unk_54 = sp->unk_64;
        sp->unk_64 = (func_80064584(*(s16 *)(p + i * 2 + 0x48) + *(s16 *)(p + 0x8)) >> 4) *
                     *(s16 *)(p + i * 2 + 0xC) << 8;
        sp->unk_38 = sp->unk_48;
        sp->unk_48 = *(s16 *)(p + i * 2 + 0x90) << 16;
        sp->unk_58 = sp->unk_68;
        sp->unk_68 = *(s16 *)(p + i * 2 + 0x84) << 16;
        c3 = c2;
        t1 = c1;
        c1 = ((0x16 - i) * r >> 16 & 0xFF) * 0x10101;
        c2 = ((0x1C - i) * r >> 16 & 0xFF) * 0x10101;
        func_s60_80024A30(t1, c1, c3, c2);
    }
    sp->unk_30 = sp->unk_40;
    sp->unk_40 = sp->unk_60;
    sp->unk_34 = sp->unk_44;
    sp->unk_44 = sp->unk_64;
    sp->unk_38 = sp->unk_48;
    sp->unk_48 = sp->unk_68;
    func_s60_80024770(c1, c2, c3);
    return 0;
}
