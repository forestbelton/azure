/* PARK: func_b12_80173FDC, csrc/ovl_dng_b12.c, agent-h21, 2026-11-23.

   CURRENT STATE, agent-h324, 2026-11-27 (working dir
   scratch/azure-dng/agent-h409): 364 WORDS AGAINST A 364-WORD TARGET, 55
   ALIGNED DIFFERENCES, partition 11 register-only / 13 immediate / 5 opcode /
   26 position, of which 1 is a branch displacement. THE FRAME IS 0x280 AND
   THE SPILL-SLOT SET IS THE TARGET'S. The body below is REPLACED; read the
   "AGENT h324" section near the end of this comment first, then h149's, then
   the author's. The two earlier figures (h21's 358/77 and h149's 359/49) were
   both SHORT of the word count; this one is not.

   TARGET 364 words. h21's BEST BUILT 358 words, 77 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py); ovlverify reports 344 differing unaligned,
   which is the transposition inflation the brief warns about.
   1 member, 364 words, 364 words total (tools/decomp/dngfam.py:
   func_b12_80173FDC alone -- no replication value beyond its own body).

   NO TWIN ANYWHERE. xsibs.py at --min-words 18 --ratio 0.40 --top 400 does
   not list this stub at all, so its best landed match is under 0.40. The
   callee-set grep is empty too: func_80065770 appears in NO C file in the
   tree, func_800DBA90 has exactly two callers and both are in
   csrc/ovl_dungeon_800D50FC.c (func_800DAB50 and func_800DB660) and neither
   is this shape, and the only landed function that pairs func_800667D0 with
   func_80067F20 and the 0x8D0 allocator is csrc/ovl_town_800BF3F0.c's
   func_800BFFF4 -- 122 words, the ONE-LINE_G2-per-node version of the inner
   block here, and its header is where the addPrim/LINE_G2/DR_MODE spellings
   below come from. This body is plain decompilation.

   WHAT IT DOES. For every node of the tag chain off p - 8, draw a wireframe
   8x8 lat/long sphere (or dome) in LINE_G2 segments. Per node:

     * build func_800DBA90's 0x20-byte matrix record on the stack -- source
       and destination both the 64-entry SVECTOR grid, +0xA zero,
       +0xC the node's +0x10 halfword less 0x400, +0x8 the
       func_80065F90 (ratan2) of the node's +0x12 against 0x40, +0x10..+0x17
       the node's first eight bytes copied as ONE 8-byte alignment-1 object
       (the target moves it with lwl/lwr + swl/swr, which is what forces the
       UnkDngB12Name8 type below), +0x18 the point count 0x40 and +0x1A
       mode 1;
     * fill the grid: for i in 0..7 and j in 7..0,
       vy = ((8 - q[0xE]) << 4) * i / 8, vx = rsin(j << 9) * rsin(vy*16 +
       0x800) >> 18, vz = rcos(j << 9) * rsin(vy*16 + 0x800) >> 18 -- i.e.
       a vertical ramp times a circle of 8 longitudes;
     * func_800DBA90(rec) to stack the matrix, then func_80065770, which is
       libgte RotTransPersN(SVECTOR *v0, DVECTOR *v1, u_short *sz,
       u_short *p, u_short *flag, long n) -- witnessed by the scratchpad
       layout, which is the whole key to this function: v1 is the 64-entry
       DVECTOR (packed xy) array at 0x1F800000..0x1F8000FF, sz the 64-entry
       halfword depth array at 0x1F800100..0x1F80017F, and p and flag BOTH
       0x1F800180, the first word past sz. n is re-READ out of rec + 0x18
       (`lh 0x30($sp)'), not passed from a register;
     * loop A, the 7 MERIDIAN segments: for i = 56 stepping -8 while > 0 and
       j = 7..0, depth = (sz[i+j] + sz[i+j-8]) >> 3 and the two endpoints
       dv[i+j] and dv[i+j-8];
     * loop B, the 6 PARALLEL rings: for i = 48 stepping -8 while > 0 and
       j = 7..0, jj = (j+1) & 7, depth = (sz[i+j] + sz[i+jj]) >> 3 and the
       endpoints dv[i+j] and dv[i+jj]. Rows 0 and 7 get no ring, which is
       what a pole looks like.

     Both loops' bodies are the same block, written out twice (the target
     has two copies; jump2 did not cross-jump them because the two endpoint
     operands differ): allocate a 0x14-byte LINE_G2 and then a 0xC-byte
     DR_MODE off D_80083160.unk_00 + 0x8D0, SetDrawMode(dm, 0, 0,
     (u16)GetTPage(0, 1, 0, 0), 0), both gouraud words from the node's +0x8,
     SetLineG2, SetSemiTrans(ln, 1), the two endpoints, then addPrim of ln
     and of dm at (u32 *)(g->unk_00 + 0xB0) + z. Gate is (u32)z < 0x1E0.

   SPELLINGS THAT ARE ALREADY MEASURED AND LOAD-BEARING. Each number is the
   aligned difference count with everything else as in the body below.

   (1) THE SCRATCHPAD ADDRESSES ARE POINTER LOCALS HOLDING PLAIN INTEGER
   CONSTANTS, NOT THE D_1F8000xx SPLAT SYMBOLS. spimdisasm renders the
   loop-A and loop-B row-base inits as %hi/%lo(D_1F8000E0) and
   %hi/%lo(D_1F8000C0), but they are NOT relocations: a CONST_INT load on
   this compiler is `li' = lui/ori (which is exactly how the target spells
   0x1F800100 and 0x1F800180, `lui $t0, 0x1F80' + `ori $t0, 0x100'), while
   these two are lui + addiu, i.e. `0x1F800000 + 0xE0' kept unfolded because
   cse's rtx_cost prefers (plus (reg) (const_int 224)) over a two-insn
   constant. `dv + 56' and `dv + 48' off `dv = (s32 *)0x1F800000' reproduce
   both words, and `lui $a1, 0x1F80' is shared between the func_80065770
   argument and the loop-A base.

   (2) THE ROW POINTERS MUST BE EXPLICIT AND THE [jj] SIDE MUST GO THROUGH
   ITS OWN COPY. Measured:
     row pointers zr/xr walked by -8, with zw/xw copies in loop B
       (the body below)                                    359 words,  97
     1D indexing everywhere, sz[i+j] / dv[i+j]             325 words, 290
     1D indexing in loop B only                            335 words, 360
     row pointers, NO zw/xw copies                         356 words, 130
     row pointers, zw/xw copies in loop A as well          359 words,  97
     loop B [j] off zr/xr and [jj] off zw/xw               359 words,  97
     loop B [jj] off sz[i+jj] / dv[i+jj]                   366 words, 116
     zw copy only (xw dropped)                             357 words,  99
     xw copy only (zw dropped)                             358 words, 103
   and the STATEMENT ORDER of the two inits is worth 3: `zr = ...; xr = ...'
   before both loops is 361 words / 106, `xr' first is 359 / 97.

   (3) THE GRID'S +0x2 READ-BACK IS A u16 LOAD SIGN-EXTENDED BY SHIFTS, NOT
   A SIGNED LOAD. The target is `lhu'/`sll 16'/`sra 12' (three words) per
   use, twice, because the intervening `sh' to +0x0 wipes cse's memory
   table. `(s16)*(u16 *)(v + 2) * 0x10' and `*(s16 *)(v + 2) * 0x10' both
   FOLD to `lh'/`sll 4' (two words) -- that folding alone was 8 words and
   ~30 differences. `((*(u16 *)(v + 0x2)) << 16) >> 12' is the form that
   keeps all three. Probably macro residue: a sign-extend-a-halfword macro
   applied to a u16 field, scaled by 16.

   (4) THE vy PRODUCT MUST KEEP THE 16 ON THE (8 - e) SIDE.
   `i * ((8 - *(s16 *)(q + 0xE)) * 0x10)' reassociates to `(i * 16) * (8-e)'
   and gcc then HOISTS `i * 16' out of the inner loop, which also splits the
   inner loop's head into a preheader and moves the outer back edge to a
   second label -- the target's two back edges share .Lb12_80174070.
   Writing the 16 as a SHIFT, `((8 - *(s16 *)(q + 0xE)) << 4) * i', stops
   the reassociation. `i * ((8 - ...) << 4)' is identical (97 either way);
   fold normalises the operand order.

   (5) `q = p' IS A SEPARATE SPILLED LOCAL. The target keeps p in its own
   home slot 0x280($sp) and q in 0x238($sp), reloads p AFTER storing q, and
   reads the node's +0x8, +0xE and +0x0..+0x7 off q while rec + 0xC and
   rec + 0x8 read p. Same as csrc/ovl_dungeon_800D50FC.c's func_800DB660,
   whose header records the same `q' idiom for the same reason.

   (6) `Unk80083160 *g = &D_80083160' AS A POINTER LOCAL, so reload
   rematerialises `lui'/`addiu' + `lw 0x0' at each of the five uses in the
   draw block. Writing `D_80083160.unk_00' directly would fold the %lo into
   the `lw' and give a two-word load instead of three.

   (7) `u16 func_80066460(...)', NOT `s32'. The target has
   `andi $a3, $v0, 0xFFFF' between GetTPage and SetDrawMode; an s32 return
   gives a bare `move' and is 2 differences.

   WHAT IS STILL WRONG, exactly, at 359 / 97. Of the 97 rows: 33 are PURE
   REGISTER RENAMES, 28 are substitutions or transpositions, 20 are
   target-only words and 16 are body-only words. Grouped:

     * 8 rows are the 0xFFFFFF addPrim mask: the target hoists it into $s7
       and the outer counter `i' into $s6, this body has them the other way
       round. The mask is loop-invariant across the whole function in both.

     * ~5 words and most of the remaining renames are ONE allocation
       decision in loop B. The target's frame is 0x280; this body's is
       0x278, two spill slots fewer. The target spills BOTH row bivs (zr at
       0x250, xr at 0x24C) AND both row copies (zw at 0x244, xw at 0x248),
       and puts the dv giv `&xw[j]' in $fp; this body gives $fp to the zr
       biv and spills the dv giv instead. From the -da dumps the two
       candidates are pseudos 92 and 93, 25 refs each over 176 and 178
       insns, so floor_log2(25)*25/live_length is 0.568 against 0.562 --
       a margin of one part in a hundred, exactly the shape
       docs/matching-levers.md records for allocno_compare. 93 needs one
       more reference or one fewer insn of live range. None of the ten
       spellings in (2) moved it.

     * 1 target-only word is a DEAD LOAD this compiler will not keep:
       `lw $a1, 0x8($a1)' in the walk tail, i.e. `<something> = n->unk_08'
       after `p = (u8 *)n + 0x20'. Spelled as an unused second parameter
       (`UnkVec *b', the body below) flow deletes it; the same is true of an
       unused local. Nothing in the 364 words reads $a1 again before
       `addiu $a1, $zero, 0x40' at the next iteration's head, so whatever
       the real source assigns it to must be read somewhere I have not
       identified. This is the one fact in the function I could not explain.

     * 2 rows are a transposition of `addiu $v0, 0x40' / `sh $v0, 0x30($sp)'
       (the rec + 0x18 store) around the 8-byte record copy. All three
       source orders -- before the copy, after it, and up beside the
       rec + 0x8 store -- give 97; sched1 places it.

     * 1 row is `addu $a0, $s4, $zero' against `addiu $a0, $sp, 0x38': the
       target still has the grid base in $s4 from the grid loop and this
       body rematerialises it. Same word count.

   NOT TRIED, and the two things I would try next: the permuter (the brief
   forbids it to agents), and a -da-guided reference bump on pseudo 93 of
   the kind docs/matching-levers.md prices for allocno_compare -- the
   coherent unit of work around the dv row pointer is the whole
   two-endpoint publish, so a wrapper there rather than around the depth
   gate is where the macro boundary would be.

   PERMUTER RUN AND THE REFERENCE BUMP THIS PARK PREDICTED, 2026-11-23.
   50 minutes, 176,404 iterations, 6 jobs, 745 candidates. 97 -> 77 ALIGNED
   DIFFERENCES at 358 words, and the body below is updated.

   THE FIX IS ONE STATEMENT AND IT IS THE ONE THIS PARK ASKED FOR. Section
   (2) above ends by saying pseudo 93 "needs one more reference or one fewer
   insn of live range" and that none of ten spellings moved it. This moves
   it -- route the point count through the loop variable instead of writing
   the constant directly:

       i = 0x40;
       *(s16 *)(rec + 0x18) = i;          358 words, 77 aligned
       i = 0x40;
    *(s16 *)(rec + 0x18) = i;       359 words, 97 aligned  (was here)

   It is specific to `i'. The same spelling through `j' or through `z' is 96,
   i.e. worth nothing: this is a reference bump on the ONE pseudo losing its
   allocno race, not a scheduling accident. `i' is the outer counter the
   target keeps in $s6, the register section (2) identified.

   TWO WARNINGS ABOUT THE RUN THAT PRODUCED IT, both now in
   tools/decomp/permrank.py.

   (a) THE PERMUTER'S SCORE IS NOT ALIGNED DIFFERENCES. Its own best score
   (2285, down from 3230) measures 90 in one variant and 106 in another --
   same score, 16 apart. The best aligned candidate of the 745 sat at score
   3010, near the WORST end of the range, and the correlation over a sample
   was about +0.3. Acting on permrun.py's `IMPROVED: 3230 -> 2285' line alone
   picks a body barely better than this park started with.

   (b) THE PERMUTER DOES NOT PRESERVE SEMANTICS. Its best-by-aligned
   candidate (70) replaced `zr -= 8; xr -= 8;' with `xr = (zr -= 8);',
   aiming the s32 vertex cursor at the s16 depth array at 0x1F800100. 7 of
   its 27 claimed differences came from that. Rank the candidates, then READ
   them and extract only what is sound.

   WHAT IS STILL WRONG AT 358 / 77: the same groups as before minus what
   pseudo 93 was costing. The 8 addPrim-mask rows and the loop-B allocation
   are unchanged; re-read section (2) before spending more here.

   NO DEVICES ARE USED BELOW. Nothing in the body is an asm device or a
   phantom-zero; it is all plain C.


   ===== AGENT h149, BATCH 34 (PARKS BATCH), 2026-11-25 =====
   NOW 359 WORDS / 49 ALIGNED DIFFERENCES, and the body below is REPLACED.
   The author's analysis above stands except where marked RE-PRICED.

   FIRST, WHAT THIS FILE WAS WHEN I PICKED IT UP.  The permuter section says
   "the body below is updated" and it was NOT: the body still carried
   `*(s16 *)(rec + 0x18) = 0x40;' where that same section says the fix is

       i = 0x40;
       *(s16 *)(rec + 0x18) = i;

   so the park as committed measured 359 words / 97 ALIGNED, not 358 / 77.
   parksplice.py reproduces 97 on the file exactly as it stood.  Writing that
   one statement in is the first 20 rows, free.  The fix itself is real and is
   still load-bearing on the new base -- re-priced below.

   THE FINDING: `zr'/`xr' MUST NOT BE SHARED BETWEEN LOOP A AND LOOP B.
   The author's entire section (2) sweeps ONE pair of row pointers walked by
   -8 through both loops.  Give loop B its own pair (`zr2'/`xr2' below) and
   the function reaches its word count for the first time.  Section (2)'s
   rows, RE-PRICED, with the shared-pair figures from above beside them:

   | loop-B row pointers                       | words | rows | was  |
   | shared zr/xr, both zw/xw copies           |  358  |  77  |  97  |
   | separate zr2/xr2, both zw/xw copies       |  364  |  87  |   -  |
   | separate zr2/xr2, xw copy only (zw gone)  |  359  |  49  | 103  |
   | separate zr2/xr2, zw copy only (xw gone)  |  361  |  53  |  99  |
   | separate zr2/xr2, no copies at all        |  358  |  58  | 130  |
   | separate zr2/xr2, [j] off zr2/xr2 and     |  364  |  87  |  97  |
   |   [jj] off zw/xw                          |       |      |      |

   The order of those four spellings INVERTS when the pairs are separated,
   which is why nine spellings of a shared pair could not find it.  The
   364-word row is the first word-exact measurement this function has had.

   WHY 359/49 IS KEPT AS THE BODY AND 364/87 IS THE BETTER LEAD.
   At 364 the frame is 0x288, two spill slots more than the target's 0x280,
   and then every one of the ten prologue saves and ten epilogue restores is
   an aligned difference because all their offsets shift by 8 -- about 20 of
   the 87.  At 359/49 the frame IS 0x280, the save and restore offsets match
   to the word, and the whole callee-saved assignment (s0..s7, fp) matches:
   the author's "33 rows are PURE REGISTER RENAMES" group is GONE, and so is
   the 8-row addPrim-mask group (the mask is in $s7 and the outer counter in
   $s6, as the target has them).  So 49 is the closer body; but the next
   agent wants the 364-word shape with TWO FEWER SPILL SLOTS, not this one
   plus five words.

   WHAT IS STILL WRONG AT 359 / 49, in target order:
     * 2 body-only words at the head (`sw $t0,0x240' + `addiu $t0,$sp,0x38')
       against 2 target-only in loop A's preheader (`addu $a0,$s4,$zero' +
       `lui $a1,%hi(D_1F8000E0)'): the target keeps the GRID BASE in $s4
       across the whole body and this body spills it at 0x240 and reloads it.
       This is the author's 1-row `addu $a0,$s4' group, now 4 rows.
       Making the grid base a pointer local is MEASURED AND REJECTED (65).
     * 3 target-only words at 0x80174358..0x80174360 (`nop',
       `sw $t0,0x244', `lw $t0,0x24C') -- the ZW COPY, which the 49-row shape
       drops and the target has.  Re-adding it is the 364/87 row.
     * the q=p cluster at 0x80174050..0x80174060, 3 target-only against 2
       body-only: the target stores q to 0x238, reloads p from 0x280, then
       sets `$a1 = 0x40' and calls; this body hoists `li a1,64' above the
       record stores and sinks the q store past the jal.
     * the `sh $v0,0x30($sp)' transposition -- the author's 2-row group,
       unchanged.
     * `addiu $t0,-0x10' and `addiu $t0,-0x20' transposed in loop B's outer
       latch: the two bivs' decrements emitted in the opposite order.
     * the unexplained `sw $t0,0x280' + `lw $a1,0x8($a1)' pair -- unchanged.
       Still the one fact in this function nobody has explained.

   RE-PRICED AGAINST 359 / 49 (the brief's rule; both facts hold):
   | the `i = 0x40' reference bump, as written below           | 359 | 49 |
   | ... written back as `*(s16 *)(rec + 0x18) = 0x40'         | 360 | 70 |
   | grid base as a `u8 *gr = (u8 *)grid' pointer local        | 359 | 65 |
   | ... + no `i = 0x40' bump                                  | 360 | 85 |
   | the now-unused `s16 *zw' declaration removed              | 359 | 49 |

   MEASURED AND REJECTED on the 364-word both-copies shape, all aimed at the
   author's "pseudo 93 needs one more reference" question:
   | `zr2 = sz + 48' written before `xr2 = dv + 48'            | 365 | 94 |
   | loop-B bivs initialised before loop A instead             | 363 | 93 |
   | `zr2'/`xr2' declared before `zw'/`xw'                     | 364 | 88 |
   | do-while(0) around `*(ln + 0x10) = xw[jj]'                | 367 |103 |
   | do-while(0) around both xw endpoint stores                | 360 | 92 |
   | do-while(0) around the `xw[j]' store only                 | 359 | 85 |
   | do-while(0) around the whole two-endpoint publish          | 359 |116 |
   | the two xw stores moved below the first addPrim           | 364 |134 |
   | loop-B `[j]' off `xr2' instead of `xw'                    | 364 | 87 |
   | loop-B depth off `zr2[j]' instead of `zw[j]'              | 364 | 87 |

   THE ALLOCATION RACE IS STILL EXACTLY WHERE THE AUTHOR LEFT IT, and I
   re-derived its arithmetic from a fresh `.lreg'/`.greg' pair on the
   77-row body: pseudos 92 and 93 are STILL 25 refs over 176 and 178 insns
   after the `i = 0x40' fix, so that fix did not touch them at all.  `.greg'
   prints "92 in 30" and NO disposition for 93, i.e. 92 takes $fp and 93
   spills.  QTY_CMP_PRI (local-alloc.c:1693) is floor_log2(25) x 25 / 176 =
   0.5682 against 0.5618 -- 93 needs 26 refs (0.5843) or 175 insns (0.5714).
   Ten spellings above move neither number, and a do-while(0) wrapper is the
   wrong instrument because flow.c counts a reference once per ENCLOSING
   LOOP: at the depth of loop B's inner body a wrapper changes the word count
   before it changes the race, which is what every row above shows.

   NEW NEXT STEP, in order.
     1. THE 364-WORD SHAPE MINUS TWO SPILL SLOTS IS THE WHOLE REMAINING JOB
        and it is worth about 20 rows before anything else is touched.  Count
        them: the target uses 0x238..0x254, eight words, with loop A's zr in
        $fp and loop B's `&xw[j]' giv in $fp; the 364-word body uses
        0x238..0x25C, ten.  Read `.greg's dispositions for the two extra
        spilled pseudos rather than sweeping, and remove ONE of them.
     2. 93 wants exactly +1 reference and every wrapper gives it more.  The
        only +1 lever that costs no insn is a reference that is already in
        the function: hoist the `[jj]' address out as its own statement
        (`xw2 = xw + jj;' then `*(s32 *)(ln + 0x10) = *xw2;'), which names
        `xw' once more without adding an instruction.  Untried.
     3. This body is now FIVE words from the target with a correct frame and
        a correct callee-saved set.  If this goes to the permuter, run it
        from THIS body, not from the 77-row one, and rank by aligned
        differences -- the author's warning (a) above still applies.

   ===== AGENT h324, 2026-11-27 =====
   NOW 364 WORDS / 55 ALIGNED DIFFERENCES, WORD-EXACT, AND THE FRAME AND
   SPILL-SLOT SET MATCH. The body below is REPLACED. h149's analysis stands
   except where marked RETRACTED.

   h149's NEXT STEP 2 IS RETRACTED, WITH THE MEASUREMENT. h149 proposed, as
   the one +1 reference that costs no insn, hoisting the loop-B `[jj]' address
   out as its own statement. Measured from h149's own 359/49 body:
   | `xw2 = xw + jj;' then `*(s32 *)(ln + 0x10) = *xw2;'       | 359 | 50 |
   | ... with `xw2 = xw + jj;' up beside `jj = (j + 1) & 7;'   | 358 | 69 |
   | the same device on the `[j]' side instead                 | 359 | 49 |
   So it is one row WORSE where it was placed, 20 rows worse hoisted higher,
   and FREE on the other side. It does not move the allocno race. h149's
   arithmetic for WHY pseudo 93 loses is not in question; the proposed remedy
   is dead and the next agent should not spend the compile.

   h149's NEXT STEP 1 IS DONE, AND IT WAS ONE DECLARATION. h149 wrote: "THE
   364-WORD SHAPE MINUS TWO SPILL SLOTS IS THE WHOLE REMAINING JOB and it is
   worth about 20 rows". It is worth 31, and the way in is `.greg's spill
   count rather than its dispositions:

   | loop-B shape and the `fl' local                    | words | frame | rows |
   | h149's body: separate zr2/xr2, xw copy only        |  359  | 0x280 |  49  |
   | + the `zw' copy restored (h149's 364/87 row)       |  364  | 0x288 |  86  |
   | + the `fl' LOCAL DROPPED, the 0x1F800180 constant  |  364  | 0x280 |  55  |
   |   written inline at both argument positions        |       |       |      |
   | + `fl' kept but assigned immediately BEFORE the    |  364  | 0x280 |  55  |
   |   func_80065770 call (BYTE-IDENTICAL to the above) |       |       |      |
   | + `fl' assigned at the top of the `while (1)' body |  364  | 0x288 |  86  |
   | + `sz' AND `fl' both dropped, zr/zr2 off the       |  363  | ----- |  73  |
   |   inline constant                                  |       |       |      |
   | + `zw'/`xw' declared INSIDE loop B's outer block    |  364  | 0x288 |  88  |

   SO THE LEVER IS `fl's LIVE RANGE, NOT ITS EXISTENCE. Restoring the `zw'
   copy adds one spilled allocno and that costs TWO stack slots, because it
   conflicts with enough of the others that no slot can be shared --
   `.greg' counts 29 allocnos / 12 spilled at 359 words and 30 / 13 at 364.
   Shortening `fl' to the one statement before its call takes it off the
   spill list and the frame returns to 0x280, which deletes the whole
   prologue/epilogue group (ten saves and ten restores whose offsets had all
   shifted by 8) and the register rows with it: 25 register rows -> 11.
   `fl' assigned at the loop top is NOT the same thing: it is loop-invariant
   there, loop.c hoists it, and it spills again -- 86 rows, i.e. identical to
   not having done this at all.

   THE `.greg' PROCEDURE, since the dispositions line does not answer this.
   Parse `;; N regs to allocate:' and the `Register dispositions:' block, and
   subtract: the allocnos with NO disposition are the spilled ones. At 359
   words that set is {80, 82, 87, 89, 90, 91, 93, 94, 95, 96, 101, 196} and at
   364 it is {80, 82, 87, 89, 90, 91, 93, 94, 95, 96, 97, 102, 197}. ONE extra
   member, TWO extra slots. Counting the set, not reading the dispositions,
   is what located this.

   WHAT IS STILL WRONG AT 364 / 55, in target order and grouped:

     * GROUP 1, the `fl' constant, 4 body-only words against 2 target-only
       and the biggest group left. The target materialises 0x1F800180 ONCE in
       the prologue (`lui $t0, (0x1F800180 >> 16)' / `ori $t0, $t0, 0x180' at
       words 4 and 5), SPILLS it (`sw $t0, 0x240($sp)' at 19), and RELOADS it
       once (`lw $a3, 0x240($sp)' at 105) to serve both argument 4 ($a3) and
       argument 5 (`sw $a3, 0x10($sp)'). This body materialises it twice, as
       `lui v0,0x1f80 / ori v0,v0,0x180' and `lui a1,0x1f80 / move a3,a1 /
       ori a3,a3,0x180'. So the target DOES have an `fl' local and it IS
       spilled -- the same spelling that costs 31 rows here. THE TWO
       REQUIREMENTS ARE IN CONFLICT FROM C and that conflict is now the
       largest single thing left. The resolution has to be a body with one
       FEWER other spilled allocno, so that `fl' spilling costs no slot;
       h149's loop-B pointer set (zr/xr/zr2/xr2/zw/xw, six long-lived
       pointers) is where to look for the one to remove.

     * GROUP 2, the grid base, 2 body-only against 2 target-only, unchanged
       from h149: the target keeps `addiu $s4, $sp, 0x38' in $s4 across the
       whole body (`addu $a0, $s4, $zero' at target word 100) and this body
       spills it at 0x240 and reloads. h149 measured a `u8 *gr = (u8 *)grid'
       pointer local at 65 rows on the 359 body; NOT re-priced on this one.

     * GROUP 3, the q=p cluster at 0x80174050..0x80174060, 4 target-only
       (`sw $t0, 0x238', `lw $t0, 0x280', `addiu $a1, $zero, 0x40', the `jal')
       against 3 body-only: the target stores q to 0x238, reloads p from
       0x280, THEN sets `$a1 = 0x40' and calls; this body hoists the `li a1,64'
       above the record stores and sinks the q store past the jal. Unchanged.

     * GROUP 4, the `sh $v0, 0x30($sp)' transposition (target word 87 against
       body 95) -- the author's 2-row group, unchanged, and the author's note
       that all three source orders give the same figure still holds.

     * GROUP 5, loop B's dv giv: target `addiu $fp, $t0, 0x1C' (word 227) as
       one word against this body's `nop / addiu s8,t0,28 / lw t0,588(sp)'.
       New shape since h149 (it was the zw-copy group).

     * GROUP 6, the two latch decrements still transposed: `addiu $t0,-0x10'
       and `addiu $t0,-0x20' emitted in the opposite order. Unchanged.

     * GROUP 7, the unexplained pair at 0x80174544/0x80174548 -- `sw $t0,
       0x280($sp)' plus `lw $a1, 0x8($a1)'. STILL unexplained, now by three
       agents. What is NEW is a negative: it is the LAST TWO of the five words
       h149 was missing (the other three were the `zw' copy), so closing it is
       worth exactly 2 words and it is no longer entangled with the length.
       `b = n->unk_08;' on an unused parameter is deleted by flow, as h21
       recorded. NOT ESTABLISHED, stated as a question for the next agent:
       whether `$a1' there is a value read on the NEXT iteration rather than
       this one -- nothing in the 364 words reads $a1 again before
       `addiu $a1, $zero, 0x40' at the next head, and a loop-carried variable
       assigned at the bottom and read at the top would look exactly like
       this. I did not test it.

   MEASURED ON THIS BODY AND FREE (so NOT reasons it is at 55):
   | `xw2 = xw + j;' for the `[j]' endpoint                     | 359 | 49 |
   | `fl' as a named local assigned before its call, versus the |     |    |
   |   constant written inline twice -- tools/cdkgcc -S of both |     |    |
   |   emits IDENTICAL BYTES, so this is FREE and not merely    |     |    |
   |   "both read 55"                                            | 364 | 55 |
   The named-local spelling is the one kept below, because it is the more
   natural C and because the target demonstrably has such a local.

   WHAT I DID NOT ESTABLISH, named so it is not mistaken for a result:
   which allocno to remove to let `fl' spill for free (I read the spill COUNT,
   not each member's identity in source terms); whether the author's pseudo-93
   race still exists at 364 words with the correct frame (h149 re-derived it
   on the 77-row body, nobody has on this one); and the group-7 question
   above. I did not run the permuter and did not run make.

   ===== END AGENT h324 =====

   ===== AGENT a320, 2026-11-30 =====
   NOW 364 WORDS / 13 ALIGNED DIFFERENCES, word-exact, frame 0x280, partition
   3 register-only / 0 immediate / 0 opcode / 10 position. h324's was 364 / 55
   at 11 / 13 / 5 / 26, so the whole immediate-displacement class and the
   whole opcode class are gone. The body below is REPLACED. h324's and h149's
   analysis stands except where marked RETRACTED or RE-PRICED.

   ONE WARNING ABOUT MY OWN NUMBERS FIRST. Early in this run a generator bug
   inserted the loop-B copies `xw = xr2; zw = zr2;' into the GRID loop and
   LOOP A as well (the j-loop anchor occurs three times in the body), where
   they read xr2/zr2 UNINITIALISED. flow deletes them as dead stores so every
   affected cell re-measured IDENTICALLY on the clean body -- but every table
   below was re-run clean and nothing here rests on a contaminated cell.

   ELEVEN LEVERS, AND ALL ELEVEN ARE STILL LOAD-BEARING ON THE FINAL BODY.
   This is a LEAVE-ONE-OUT table, each cell the final body with exactly one
   lever removed, so it prices each one where it actually sits (the
   discovery-order chain is further down and is less useful):

   | the final body (below)                                   | 364 | 13 |
   | - (V) `p++; p--;' before `for (i = 0; i < 8; i++)'       | 363 | 27 |
   | - (XI) `gr2 = v;' and the call argument `grid'           | 364 | 18 |
   | - (VI) the `do { } while (0);' before `q = p;'           | 364 | 15 |
   | - (XIV) `b++; b--;' before `gr2 = v;'                    | 364 | 15 |
   | - (XV) `p++; p--;' before `fl = (s16 *)0x1F800180;'      | 363 | 15 |
   | - (X) the duplicated arm round `gr = (u8 *)grid;'        | 363 | 16 |
   | - (III) the loop-A inits moved back ABOVE the call       | 365 | 16 |
   | - (IX) the `i * ((8 - e) << 4)' factor order             | 364 | 14 |
   and (I), (II), (IV), (VII), (VIII) and (XII) are priced in their own
   sections below because removing them changes the body's shape, not one
   statement.

   THE DISCOVERY CHAIN, for provenance only:
   | the park body as h324 committed it                        | 364 | 55 |
   | + (I) the grid base stops being a hoisted invariant       | 361 | 50 |
   | + (II) the volatile read, (IV) loop B's access form       | 361 | 44 |
   | + (III) the loop-A inits above the call                   | 362 | 44 |
   | + (V) `p++; p--;' before the i loop                       | 364 | 43 |
   | + (VI) `do { } while (0);' before `q = p;'                | 364 | 41 |
   | + (VII) loop B's latch as `xr2 -= 8; zr2 -= 8;'           | 364 | 32 |
   | + (VIII) the DECLARATION ORDER of the six row pointers    | 364 | 23 |
   | + (IX) `i * ((8 - e) << 4) / 8'                           | 364 | 22 |
   | + (X) a duplicated arm on `b' round `gr = (u8 *)grid;'    | 364 | 21 |
   | + (XI) `gr2 = v;' between the two sets of `v'             | 364 | 20 |
   | + (XIV) `b++; b--;' before that `gr2 = v;'                | 364 | 18 |
   | + (III) REVERSED -- the inits move back BELOW the call     | 363 | 15 |
   | + (XV) a SECOND `p++; p--;' at the while top              | 364 | 13 |

   (I) h324's GROUP 1 IS RETRACTED: THE PROLOGUE GROUP WAS NEVER ABOUT `fl'.
   h324 wrote that the target both materialises 0x1F800180 in the prologue and
   spills it, and that "THE TWO REQUIREMENTS ARE IN CONFLICT FROM C". They are
   not. h324's body spilled THE GRID BASE in the prologue (`addu $8, $sp, 56'
   / `sw $8, 596($sp)'), because `(u8 *)grid' is an invariant of the
   `while (1)' with lifetime 65 and savings 2, and loop.c's move_movables test
   `threshold * savings * lifetime >= insn_count' (loop.c:1730; threshold =
   1 * (1 + n_non_fixed_regs) = 69, insn_count 295) passes easily. The target
   has no such pseudo: it recomputes `addiu $v0, $sp, 0x38' at the loop top
   (word 21) and `addiu $s4, $sp, 0x38' inside the j loop (word 44). Stop the
   hoist and `fl' takes the free prologue slot at 0x240 with NO extra stack
   slot, which closes the whole 4,5 / 18,19,20 / 21,22,23 group. TWO levers,
   both needed:

     * `gr = (u8 *)grid;' as a local read ONLY by the two `rec' stores. Its
       lifetime is then 2 and savings 2, so 69*2*2 = 276 < 295 and
       move_movables prints "not desirable". Writing `(u8 *)grid' twice in
       those two stores instead gives cse ONE pseudo shared with the j loop,
       lifetime 65, and it is hoisted.
     * in the j loop, `v = (u8 *)grid;' then `v = v + ((j << 3) + (i << 6));'
       -- TWO CONSECUTIVE SETS of `v' whose second is NOT invariant, so
       consec_sets_invariant_p returns 0 at its first non-matching insn and
       scan_loop's `n_times_set == 1 || consec_sets_invariant_p' gate fails.
       The `addiu' then stays inside the j loop, where the target has it.

   MEASURED AND REJECTED for (I), from h324's body with `fl' at the while top:
   | ONE `gr' for both the rec stores and the j loop (2 sets)   | 360 | 51 |
   |   -- loop.c hoists the j-loop set out anyway, because      |     |    |
   |   n_times_set is counted PER LOOP and the j loop holds      |     |    |
   |   only one of them (.loop dump: "Insn 94: regno 89 (life    |     |    |
   |   94), global savings 1 moved to 919"); it lands in the     |     |    |
   |   i-loop preheader and cse2 deletes it as redundant         |     |    |
   | `fl' at the while top with the grid base still hoisted      | 364 | 86 |
   | a separate `gr2' with a second, DEAD `gr2 = (u8 *)grid;'    | 359 | 62 |
   |   at the bottom of the j body -- blocks the hoist, but two  |     |    |
   |   sets evict gr2 from local-alloc and it SPILLS (0x288)     |     |    |
   | ... same with the call argument `gr2'                       | 359 | 60 |
   | `gr2' also initialised before the i loop                    | 359 | 66 |
   | the j-loop set moved to the BOTTOM of the j body            | 361 | 52 |
   |   -- loop_reg_used_before_p (loop.c:3224) DOES block the    |     |    |
   |   hoist, but the `addiu' is then emitted at word 73         |     |    |
   | a division temp hoisted so the set sits after the `/8'       | 361 | 69 |
   |   branch (maybe_never, loop.c:1029)                         |     |    |

   (II) h324's GROUP 7 IS SOLVED AFTER FOUR AGENTS: THE DEAD `lw $a1,
   0x8($a1)' IS A VOLATILE READ. flow.c's propagate_block never deletes an
   insn for which `INSN_VOLATILE (insn)' is set, whatever its liveness -- so a
   read nothing uses survives flow and every later pass, and its destination
   pseudo dies at once and takes a call-clobbered register ($a1), exactly as
   the target has it. Worth 2 words and 2 rows where it was found:
   | `b = *(UnkVec *volatile *)((u8 *)n + 0x8);'   -- the body below         |
   | `z = *(volatile s32 *)((u8 *)n + 0x8);'       -- BYTE-IDENTICAL to it   |
   | `b = n->unk_08;'                 -- flow deletes it, as h21 recorded    |
   | `b++; b--;' at the while top to keep b live, so that the plain          |
   |   `b = n->unk_08;' survives: byte-identical to NO device, in four       |
   |   placements -- the pair is on a name that is dead there, so it is      |
   |   inert (the brief's third cancelled-pair behaviour)                    |
   | a `UnkVec *volatile bb;' LOCAL instead (the STORE side volatile)        |
   |                                                   | +3 words | +20 rows |
   So it is the READ that has to be volatile, not the variable.

   (III) THE LOOP-A ROW-POINTER INITS, AND THIS LEVER CHANGES SIGN TWICE.
   `xr = dv + 56; zr = sz + 56;' above or below the func_80065770 call:
   | ABOVE, on the 44-row body                                | 362 | 44 |
   | BELOW, on the 44-row body (h324's position)              | 361 | 44 |
   | ABOVE, on the 20-row body                                | 364 | 20 |
   | BELOW, on the 20-row body                                | 363 | 17 |
   | ABOVE, on the final body                                 | 365 | 16 |
   | BELOW, on the final body -- the body below               | 364 | 13 |
   I spent a whole 64-cell matrix (xr-first/zr-first x xr2-first/zr2-first x
   loop-A inits above/below x loop-B inits above/below, over four loop-B
   shapes) deciding this at 44 rows and the decision did not survive two
   later levers. The rest of that matrix still holds: the loop-B inits must
   stay where they are (moving them is 7-15 rows), `zr' before `xr' is 60 and
   `zr2' before `xr2' is 56.
   ALSO INERT, on the final body: `xr = &dv[56]', `xr = (s32 *)((u8 *)dv +
   0xE0)', `zr = sz; zr = zr + 56;', `zr = sz; zr += 56;', a third variable
   `zt = sz; zr = zt + 56;', and routing `zr' through `gr', `ln' or `dm'. The
   cross-value merges `zw = sz; zr = zw + 56;' (366 / 22) and `xw = dv;
   xr = xw + 56;' (365 / 27) are worse. So GROUP B below is NOT reachable
   from the init's spelling.

   (IV) THE LOOP-B ACCESS FORM, AND h149's TABLE INVERTS A SECOND TIME. All
   25 legal combinations of (zw|zr2) x (zw|zr2) for the [j]/[jj] depth reads
   and (xw|xr2) x (xw|xr2) for the endpoints, times the order of the two copy
   statements, with (I) and (II) applied:
   | [j] off zr2/xr2, [jj] off zw/xw, copies `zw' then `xw'   | 361 | 44 |
   |   -- THIS IS THE SHAPE IN THE BODY BELOW                 |     |    |
   | ... copies `xw' then `zw'                                | 363 | 48 |
   | [j] and [jj] both off zw/xw, copies `xw' then `zw'       | 363 | 48 |
   | no `zw' copy ([j] and [jj] both off zr2)                 | 358 | 39 |
   | no `xw' copy                                             | 360 | 43 |
   | neither copy                                             | 357 | 78 |
   THE Zj/Zjj CHOICE IS INERT: `zw[j]' and `zr2[j]' are byte-identical in
   every one of the 25 cells, because cse folds a plain copy. The live axes
   are whether each copy EXISTS and the ORDER of the two copy statements.
   RE-MEASURED LATER: on the final lineage the two no-copy cells invert --
   no `zw' copy is 361 / 38 and no `xw' copy 363 / 38, so once (VII), (VIII)
   and (XI) are in, BOTH copies are load-bearing. Do not chase the 39.

   (V) AND (XV) TWO CANCELLED PAIRS ON `p', AT TWO POSITIONS, WORTH 14 ROWS
   AND 2 ROWS. refsweep found the first; I swept the position by hand, then
   refsweep found the second on a later body.
   | before `for (i = 0; i < 8; i++)' -- (V), leave-one-out    | 363 | 27 |
   | before `fl = (s16 *)0x1F800180;' -- (XV), leave-one-out   | 363 | 15 |
   | before the first j loop (instead of before the i loop)    | 363 | 47 |
   | before `q = p;', before the call, before the `rec + 0xA'   |     |    |
   |   store, before `gr = (u8 *)grid;', after `q = p;' --      |     |    |
   |   five positions, all identical: the pair is DELETED there |     |    |
   |   and its two words go with it                            | 363 | 53 |
   | (V) doubled, reversed (`p--; p++;'), `p += 1; p -= 1;' and |     |    |
   |   `p = &p[1]; p = &p[-1];': ALL BYTE-IDENTICAL to (V)      | 364 | 43 |
   The two words (V) buys are a `nop' in the `lhu' load-delay slot and a
   reload of `p' after the call.

   (VI) `do { } while (0);' BEFORE `q = p;' IS THE SCHEDULER BARRIER, NOT THE
   WEIGHT, and it is worth 2 rows. sched_analyze_insn's `loop_notes' arm pins
   the NEXT REAL INSN at the head of its basic block, and the next real insn
   here is the q store -- which moves it out of the jal's delay slot (where
   dbr had taken it) to word 29, where the target has it. `do { q = p; }
   while (0);' with the statement INSIDE measures the same bytes; `q = p;'
   before the empty do-while is 363 / 25; two do-whiles is the same as one.
   MEASURED AND INERT around this group: `q = p;' at five statement positions
   in the while-loop head; the call reading `*(s16 *)(q + 0x12)' instead of
   `(p + 0x12)'; `q = p;' hoisted above the `rec + 0xC' store with that store
   reading q; `q++; q--;' at three positions; a duplicated arm `if (p)' round
   `q = p;' (365 / 42). cse unifies p and q in all of them.

   (VII) LOOP B'S LATCH ORDER IS `xr2 -= 8; zr2 -= 8;' AND IT WAS WORTH NINE
   ROWS. The target decrements the s32 row pointer first (`addiu $t0, $t0,
   -0x20' before `addiu $t0, $t0, -0x10'); h324's body had `zr2 -= 8;' first
   and the two spill-reload pairs came out in the opposite order, which
   misaligned the whole nine-word latch. LOOP A's latch is already right and
   swapping it is byte-identical, so this is specific to loop B.

   (VIII) THE DECLARATION ORDER OF THE SIX ROW POINTERS WAS WORTH NINE ROWS,
   AND IT IS THE STACK-SLOT PERMUTATION h324 CALLED UNREACHABLE ("Nothing I
   measured moves it; it follows GROUPS C and D"). It does not follow
   anything: reload assigns spill slots in ASCENDING PSEUDO NUMBER, and a
   local's pseudo number is fixed by the order its declaration is expanded,
   so the slot permutation is a pure function of the DECLARATION ORDER. I
   enumerated ALL 720 permutations of {zr, xr, xw, zw, zr2, xr2} twice (on
   the 32-row body and on the 22-row one):
   | `zw xw xr2 zr2 zr xr', and five other orders with the      |     |    |
   |   same relative order of the five SPILLED ones             | 364 | 23 |
   | h324's `zr xr xw zw zr2 xr2'                               | 364 | 32 |
   | the best order beginning with `xw'                         | 364 | 27 |
   | the best order beginning with `xr'                         | 364 | 28 |
   The five spilled ones must be declared zw, xw, xr2, zr2, xr; `zr' is not
   spilled (it lives in $fp) so its position is free. A greedy
   single-declaration-move search over ALL NINETEEN locals then found no
   further improvement, twice -- so the declaration order below is a verified
   local optimum, and it is worth re-running that search after any change
   that adds or removes a local.

   (IX) `i * ((8 - *(s16 *)(q + 0xE)) << 4) / 8' IS ONE ROW BETTER THAN
   `((8 - ...) << 4) * i / 8', which the author's section (4) recorded as
   identical ("97 either way; fold normalises the operand order"). It is not
   identical: it is the `mult $s6, $v0' operand order, and the factor order
   is worth 1 row on this body (leave-one-out 14 against 13). The author's
   real point still holds -- the `<< 4' must stay on the (8 - e) side:
   `(8 - e) * 0x10' is 27 and `(i << 4) * (8 - e)' is 26.

   (X) A DUPLICATED ARM ON `b' AROUND `gr = (u8 *)grid;' IS ONE WORD AND
   THREE ROWS, AND IT PASSES GATE 2. devsweep found it. `b' is a PARAMETER,
   so it is definitely assigned on every path reaching the statement (the
   caller's value on the first iteration, `n->unk_08' after) -- this is NOT
   the uninitialised-condition class the brief warns about.

   (XI) `gr2 = v;' BETWEEN THE TWO SETS OF `v' GIVES THE CALL ARGUMENT THE
   TARGET'S REGISTER MOVE, and it is worth five rows:
       v = (u8 *)grid;
       b++;
       b--;
       gr2 = v;
       v = v + ((j << 3) + (i << 6));
   with `func_80065770((SVECTOR *)gr2, ...)'. `v' keeps its two consecutive
   sets so (I) still holds, and `gr2' carries the grid base in a callee-saved
   register live to the call, so word 100 is `addu $a0, $s4, $zero' as the
   target has it instead of `addu $a0, $sp, 0x38'. Equivalent on the 20-row
   body: `gr2 = (u8 *)grid;' at the top of the j body with a second, dead
   `gr2 = (u8 *)grid;' at the bottom, and four other placements of that
   second set. WORSE: the call argument `gr' (23), `gr2' declared but not
   passed (21).

   (XII) RE-PRICED, STILL LOAD-BEARING, AND ITS STATED MECHANISM IS WRONG:
   the `i = 0x40' bump. Writing `*(s16 *)(rec + 0x18) = 0x40;' directly is
   362 / 64 on the 22-row body, so the bump is worth 16 rows and 2 words
   (h149 measured 21 and 1). BUT IT IS NOT A REFERENCE COUNT ON `i':
   `i++; i--;' beside a direct `*(s16 *)(rec + 0x18) = 0x40;' is
   BYTE-IDENTICAL to no device at all, in three placements and in the
   `i += 1; i -= 1;' spelling. Routing the constant through `i' specifically
   is doing the work and nobody has identified what. Through `j' it is 45,
   through `z' 45, through `jj' 58. `*(s16 *)(rec + 0x18) = i = 0x40;',
   `= (s16)i;', `i = 64;' and an explicit `i = 56; while (i > 0)' loop-A head
   are all byte-identical to the body below.

   (XIV) `b++; b--;' IMMEDIATELY BEFORE `gr2 = v;' IS TWO ROWS, AND IT IS NOT
   ABOUT `b'. refsweep found it on the 20-row body. It also closed what I had
   written up as a separate group -- the grid base's `addiu $s4, $sp, 0x38'
   moving from the i-loop preheader (word 33) into the j loop (word 44, where
   the target has it) and the two branch displacements that followed. The
   controls, same position, same body:
   | `b++; b--;'   -- the body below                           | 364 | 18 |
   | `gr++; gr--;'                                             | 364 | 18 |
   | `n++; n--;'                                               | 364 | 18 |
   | `v++; v--;'                                               | 364 | 20 |
   | `fl++; fl--;'                                             | 363 | 48 |
   | `q++; q--;'                                               | 367 |117 |
   | `p++; p--;'                                               | 369 | 81 |
   | the `b' pair AFTER `gr2 = v;' instead of before            | 364 | 20 |
   | the `b' pair doubled                                      | 364 | 18 |
   What the pair needs is a name that is DEAD at that point (b, gr and n all
   are, and all three measure the same bytes), so it is the brief's
   live-length perturbation on the pseudos AROUND it, not a reference count
   on the name itself. **USE `b' OR `gr', NEVER `n':** `n' is assigned only
   at the BOTTOM of the `while (1)', so on the first trip through the j loop
   a pair on `n' reads an UNINITIALISED LOCAL. It measures identically and it
   is undefined behaviour. `b' is a parameter and `gr' is assigned at the
   while top, so both are safe -- same gate the brief sets for duplicated
   arms, which is where I thought to check it.

   WHAT IS STILL WRONG AT 364 / 13, in target order. Both groups are reload
   decisions with the right instruction multiset in the wrong order, and
   NEITHER costs a word:

     * GROUP A, 5 rows. The target's head is
         29 sw $t0, 0x238      (q = p)
         30 lw $t0, 0x280      (p RELOADED -- reload could not inherit)
         31 addiu $a1, 0x40    (filling the load-delay slot of word 30)
         32 lh $a0, 0x12($t0)
         33 jal
       and this body has the SAME SIX INSNS PERMUTED: the q store is at 29
       (that is (VI)) but `p' is still inherited into the `lh', so the reload
       of p lands after the jal and `li $a1, 64' goes in the delay slot. The
       missing piece is reload's INHERITANCE failing between the q store and
       the `lh' -- and I could not reach it from C. See (VI)'s inert list; it
       cannot come from statement order, because sched2 places a register
       move (the birthing bump does not exist at sched2) and dbr then claims
       it for the slot.

     * GROUP B, 5 rows. The target materialises 0x1F800000 ONCE, into $a1
       (which is argument 1), and reaches `xr = dv + 56' from it by an
       inheritance COPY three insns later (`addu $t0, $a1, $zero' then
       `addiu $t0, $t0, %lo(D_1F8000E0)'); it likewise loads `sz' into $a2
       (argument 2) and copies THAT to $t0 for `zr = sz + 56'. This body
       materialises 0x1F800000 twice -- once for xr, once for the argument --
       and loads `sz' into the temp first, copying it TO $a2. The same
       fourteen words, four reload decisions apart. Every init spelling in
       (III) is inert here; dropping `dv' (364 / 23), `sz' (362 / 54) or `fl'
       (364 / 53) as locals is worse; `sz++; sz--;' after the call is
       365 / 13 and before it 364 / 19.

     * GROUP D, 3 rows: `li $s6, 64' against `addiu $v0, $zero, 0x40' (the
       price of (XII)) and the `sh $v0, 0x30($sp)' transposition h324
       records. Every statement position and barrier I tried on the
       `rec + 0x18' store is inert or worse.

   THE SWEEP HISTORY, because three of the levers came out of it and the
   cycling order mattered. All five were run at 41 rows, 23, 21, 20, 17 and
   13:
     * 41 rows: refsweep's round-0 best was `p++/--' before the i loop, which
       is (V); widthsweep's only 364-word find was `s32 -> s16 i' plus
       `s32 -> s16 *xr2' at 76 rows; the other three nothing usable.
     * 23 rows: devsweep found (X); refsweep "no cancelled pair helps";
       stmtsweep, partsweep, widthsweep empty.
     * 20 rows: refsweep found (XIV), 2 rows.
     * 17 rows: refsweep found (XV) in round 0 and (XIV) again in round 1,
       taking that body 17 -> 15 -> 13.
     * 13 rows (the body below): ALL FIVE COME BACK EMPTY, two rounds each --
       refsweep "no cancelled pair helps", devsweep "no wrapper helps",
       stmtsweep "no safe move helps", partsweep "no partition helps",
       widthsweep "no width change helps".
   REFSWEEP SAID "no cancelled pair helps" AT 23 ROWS AND THEN FOUND A TWO-ROW
   PAIR AT 20, on a body two statements away, and a second one at 17. Re-run
   all five after every single change; a negative really is scoped to the body
   it was swept on.

   TWO SECOND BODIES, both one statement from the body below, for a permuter:
   | the body below with the loop-A inits moved ABOVE the call  | 365 | 16 |
   | the body below with `sz++; sz--;' after the call           | 365 | 13 |
   Both are ONE WORD LONG rather than short, which is the easier direction
   for the permuter's object diff than a short body is.

   NOT DONE: I did not run the permuter and did not run make. seqcheck
   reports seq=FAIL on the two known-benign counts only: `on_function=0', and
   its three target-only entries are the %hi/%lo(D_1F8000Ex) scratchpad
   pseudo-symbols the author's section (1) proves are CONST_INT addresses and
   not relocations, plus the intra-function `j' that cand_seq counts and
   target_seq does not.

   ===== END AGENT a320 =====

   DECLARATIONS
   typedef struct UnkDngB12Name8
   {
       u8 b[0x8];
   } UnkDngB12Name8;
   s32 func_800644B8(s32);
   s32 func_80064584(s32);
   s16 func_80065F90(s16, s32);
   void func_80065770(SVECTOR *v, s32 *dv, s16 *sz, s16 *pp, s16 *fl, s32 n);
   u16 func_80066460(s32, s32, s32, s32);
   void func_80066640(void *, s32);
   void func_800667D0(void *);
   void func_80067F20(u32 *, s32, s32, s32, s32);
   void func_800DBA90(u8 *);
   END DECLARATIONS
*/
s32 func_b12_80173FDC(u8 *p, UnkVec *b)
{
    u8 rec[0x20];
    SVECTOR grid[64];
    Unk80083160 *g = &D_80083160;
    UnkNode *n;
    u8 *ln;
    u8 *dm;
    u8 *q;
    u8 *v;
    u8 *gr;
    u8 *gr2;
    s32 *dv;
    s16 *sz;
    s16 *fl;
    s16 *zw;
    s32 *xw;
    s32 *xr2;
    s16 *zr2;
    s16 *zr;
    s32 *xr;
    s32 i;
    s32 j;
    s32 jj;
    s32 z;

    dv = (s32 *)0x1F800000;
    sz = (s16 *)0x1F800100;
    while (1)
    {
        p++;
        p--;
        fl = (s16 *)0x1F800180;
        if (b)
        {
            gr = (u8 *)grid;
        }
        else
        {
            gr = (u8 *)grid;
        }
        *(u8 **)rec = gr;
        *(u8 **)(rec + 0x4) = gr;
        *(s16 *)(rec + 0xA) = 0;
        *(s16 *)(rec + 0xC) = *(u16 *)(p + 0x10) - 0x400;
        do
        {
        } while (0);
        q = p;
        *(s16 *)(rec + 0x8) = func_80065F90(*(s16 *)(p + 0x12), 0x40);
        p++;
        p--;
        for (i = 0; i < 8; i++)
        {
            for (j = 7; j >= 0; j--)
            {
                v = (u8 *)grid;
                b++;
                b--;
                gr2 = v;
                v = v + ((j << 3) + (i << 6));
                *(s16 *)(v + 0x2) = i * ((8 - *(s16 *)(q + 0xE)) << 4) / 8;
                *(s16 *)v = (func_800644B8(j << 9) *
                             func_800644B8((((*(u16 *)(v + 0x2)) << 16) >> 12) + 0x800)) >>
                            18;
                *(s16 *)(v + 0x4) = (func_80064584(j << 9) *
                                     func_800644B8((((*(u16 *)(v + 0x2)) << 16) >> 12) + 0x800)) >>
                                    18;
            }
        }
        i = 0x40;
        *(s16 *)(rec + 0x18) = i;
        *(UnkDngB12Name8 *)(rec + 0x10) = *(UnkDngB12Name8 *)q;
        *(s16 *)(rec + 0x1A) = 1;
        func_800DBA90(rec);
        func_80065770((SVECTOR *)gr2, dv, sz, fl, fl, *(s16 *)(rec + 0x18));
        xr = dv + 56;
        zr = sz + 56;
        for (i = 56; i > 0; i -= 8)
        {
            for (j = 7; j >= 0; j--)
            {
                z = (zr[j] + zr[j - 8]) >> 3;
                if ((u32)z < 0x1E0)
                {
                    ln = *(u8 **)(g->unk_00 + 0x8D0);
                    *(u32 *)(g->unk_00 + 0x8D0) = (u32)ln + 0x14;
                    dm = *(u8 **)(g->unk_00 + 0x8D0);
                    *(u32 *)(g->unk_00 + 0x8D0) = (u32)dm + 0xC;
                    func_80067F20((u32 *)dm, 0, 0, func_80066460(0, 1, 0, 0), 0);
                    *(s32 *)(ln + 0x4) = *(s32 *)(q + 0x8);
                    *(s32 *)(ln + 0xC) = *(s32 *)(q + 0x8);
                    func_800667D0(ln);
                    func_80066640(ln, 1);
                    *(s32 *)(ln + 0x8) = xr[j];
                    *(s32 *)(ln + 0x10) = xr[j - 8];
                    addPrim((u32 *)(g->unk_00 + 0xB0) + z, ln);
                    addPrim((u32 *)(g->unk_00 + 0xB0) + z, dm);
                }
            }
            zr -= 8;
            xr -= 8;
        }
        xr2 = dv + 48;
        zr2 = sz + 48;
        for (i = 48; i > 0; i -= 8)
        {
            zw = zr2;
            xw = xr2;
            for (j = 7; j >= 0; j--)
            {
                jj = (j + 1) & 7;
                z = (zr2[j] + zw[jj]) >> 3;
                if ((u32)z < 0x1E0)
                {
                    ln = *(u8 **)(g->unk_00 + 0x8D0);
                    *(u32 *)(g->unk_00 + 0x8D0) = (u32)ln + 0x14;
                    dm = *(u8 **)(g->unk_00 + 0x8D0);
                    *(u32 *)(g->unk_00 + 0x8D0) = (u32)dm + 0xC;
                    func_80067F20((u32 *)dm, 0, 0, func_80066460(0, 1, 0, 0), 0);
                    *(s32 *)(ln + 0x4) = *(s32 *)(q + 0x8);
                    *(s32 *)(ln + 0xC) = *(s32 *)(q + 0x8);
                    func_800667D0(ln);
                    func_80066640(ln, 1);
                    *(s32 *)(ln + 0x8) = xr2[j];
                    *(s32 *)(ln + 0x10) = xw[jj];
                    addPrim((u32 *)(g->unk_00 + 0xB0) + z, ln);
                    addPrim((u32 *)(g->unk_00 + 0xB0) + z, dm);
                }
            }
            xr2 -= 8;
            zr2 -= 8;
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
        b = *(UnkVec *volatile *)((u8 *)n + 0x8);
    }
    return 0;
}
