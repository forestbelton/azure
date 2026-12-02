/* func_lo16_8001AC4C -- ovl_dng_lo16, 1288 target words (listing directive
   0x1420).  WORD-EXACT.  NOT LANDED: 196 aligned rows remain.

       built 1288 words, target 1288 words, 196 aligned differences

   2026-12-02g: 250 -> 196 ON THE PERMUTER, WHICH HAD NEVER BEEN RUN AT A
   CURRENT BASE ON THIS FUNCTION.  Seven value-preserving spellings and one
   stale device, no new device of any kind:

       A   loop 2's `c2' grid index: its two addends COMMUTED
                                               1288 / 243   -7 rows
       B   `a.unk_06 = dir2' moved BELOW `a.unk_02 = ...'
                                               1288 / 248   -2 rows
       D2  `kt = (t + 31) / 32' hoisted out of its own `if'
                                               1289 / 240   +1 word
       F   `a.unk_00 = (cx = p1->unk_00 + (u16)ox1)'
                                               1289 / 244   +1 word
       S1  `a.unk_02 = (sy = p1->unk_02 + (u16)oy1)', `sy' read again below
       S2  `a.unk_00 = (sx = p1->unk_00 + (u16)ox1)', `sx' read again below
       E4  `dd = d' after the first `DPd' pair, and FOUR of the five `d'
           uses below it rewritten -- the FIRST `d / 2 * 10' DELIBERATELY
           LEFT ON `d'.  THE PARTIALITY IS THE DEVICE: rewriting all five
           is +3 WORDS, rewriting these four is +0 words and -6 rows.
                                               1288 / 196   -6 rows
       -H0P  the `h0' cancelled pair inside `D1' REMOVED -- IT IS NOW A COST

       A+B+D2+F+S1+S2        = 1288 / 203
       the same, minus `H0P' = 1288 / 202
       the same, plus `E4'   = 1288 / 196

   Census exact on all six symbols, 53 `lui' (opcode 0x0F) against 53, and
   the `D_8008333C' shape UNCHANGED from the 250 body at 2 x 3w + 6 x 2w
   against the target's 8 x 3w -- this body neither gains nor loses a
   materialisation, so the shape work recorded in 2026-12-02e still stands
   exactly as it did.  clang-format: 0 replacements.
   Verified BOTH WAYS at the start and at the end: a pristine
   `git show HEAD:csrc/ovl_dng_lo16.c' plus `parksplice' reads
   "1288 words, 196 aligned differences", `ovlverify' on that same spliced
   unit reads "target 1288 words, candidate 1288 words", and the
   preamble+body standalone agrees to the row on every cell measured here.
   CONTROL, measured on the 203 body: `s16 i' -> `s32 i' is 1288 / 231, the
   same +28 rows the park recorded at 1288 / 278 on the 250 body.

   WHAT 2026-12-02f LEFT CLOSED AND THIS VISIT DID NOT RE-OPEN: the site
   lattice (3066 cells over two bodies and two name regimes, 0 MISSING), the
   pointer-name-count word lever, `DIRSPLIT', and the declaration-slot fixed
   point.  Those sections are below and they still hold as SITE facts.  THEIR
   ROW FIGURES DO NOT -- every row count measured before this visit is 53 to
   54 rows high, including the gap-to-prize frontier table, which now carries
   a stale marker of its own.  Read a site set off them; re-measure a row.

   *** THIS TOP BLOCK IS THE CURRENT STATE AND MUST BE UPDATED WITH THE BODY.
   A row count further down the header is the PROVENANCE OF THE VISIT THAT
   WROTE IT and is correct in its own place; this one is a claim about the
   body as it stands.  If they disagree, this one is wrong. ***

   ## RUN IT WITH `--source', NOT FROM THE PARK -- AND THE SYMPTOM IS NOT
   ## `base=?'

   `permimport.py func_lo16_8001AC4C' WITH NO `--source' PRODUCES A BASE THAT
   DOES NOT COMPILE.  It concatenates `parkresidue.decls_of' +
   `preamble_of', which for this park DUPLICATES four typedefs
   (`UnkDungeonCell', `UnkDngLo16Grid', `UnkDungeonSlot', `UnkDungeonSpotA')
   and still leaves `D_800E2970_s' undeclared, so `compile.sh' dies on
   "redefinition of `UnkDungeonCell'" and "`D_800E2970_s' undeclared".  That
   is NOT the `base=?' failure the brief warns about and it is not a venv
   problem.
   THE FIX IS ONE LINE: build the `onefunc'-style standalone (the park's own
   declaration block + the body), CHECK THAT IT MEASURES AT THE BASE, and
   hand THAT to `--source'.  The permuter then builds its base
   (base=11865 on the 250 body) and runs at 27 iterations a second on four
   jobs.  Keep the standalone: the same file is the 0.13-s-per-candidate
   harness every sweep in this header now uses.

   ## WHAT THE PERMUTER'S SCORE WAS WORTH, MEASURED THREE TIMES

   Run 1, 250 body, 3 minutes, 4920 iterations, 55 finds, base=11865 ->
   best=10410.  RE-MEASURED EVERY FIND ON `(words, rows)': the score's own
   winner `output-10410-1' is 1297 / 244, NINE WORDS LONG, and the four
   word-exact row-better cells scored 11220, 11720, 11130 and 11330 --
   11th, 36th, 10th and 17th of 55 by score.  THE SCORE RANKED THE PRIZE
   ELEVENTH AND THE JUNK FIRST.
   Run 2, 237 body, 9 minutes, 105 finds: three word-exact row-better, best
   1288 / 228, and the two atoms that matter here (`S1' and the `G'/`G2'
   field hoists) came out of it.
   Run 3, 217 body, 25 minutes, 42576 iterations, 158 finds, base=8615 ->
   best=7235.  SEVEN word-exact row-better cells, best 1288 / 211, and the
   score's own winner is 1297 / 244 again -- NINE WORDS LONG, exactly as in
   run 1.  `E4' came out of this run.
   THE YIELD DID NOT FALL OFF: three runs, three fresh paying atoms, each
   run started from the previous run's composed body.  The axis is NOT
   closed -- it is where this visit stopped, not where it ran out.

   ## ONE FIND WAS A WRONG PROGRAM AND BOTH SHAPE GATES WOULD HAVE PASSED IT

   `output-10005-1' (1287 / 238) DELETES the live `a.unk_02 = b.unk_02;'
   below loop 2's second early-return test and re-inserts an identical
   statement IMMEDIATELY AFTER a `return 1;', where it is unreachable.  Word
   count, row count and statement count all look ordinary; the store simply
   stops happening.  That is the fourth instance on this park of a
   census-clean wrong program, and the screen that catches it is reference
   POSITION, not any opcode histogram.

   ## THE ONE REJECTED WORD-PAYER WAS THE BEST NUMBER ON THE BOARD

   `output-11790-2' wraps loop 1's `else if (cy == (s16)ty)' arm in an
   instruction-free `do { } while (0)' -- call it `C' -- and reads
   1287 / 246, a word short and four rows better, against the park's
   previous best of 1287 / 256 at that length.  Composed: A+B+C = 1287 / 237
   and A+B+C+D2 = 1288 / 227, which at the time was TEN ROWS BETTER than
   anything else measured.  IT IS REJECTED.  `C' buys its word by DELETING a
   `D_8006CCE8' materialisation the target has: HI 17 against 18, 52 `lui'
   against 53, on `C' ALONE and on every cell containing it.
   THE METHOD IS THE POINT: the gate was run PER ATOM, not on the composite.
   On the composite all that is visible is "52 `lui'" with six innocent
   atoms and one guilty one in the same cell; per atom the guilty one is
   named in one line.  Gate the atoms, then the composition.

   ## THE HOIST AXIS -- THE AXIS THE PERMUTER OPENED -- IS SWEPT AND CLOSED

   The paying mechanism is: a subexpression computed twice in a call-free
   region, hoisted into a local that both uses read.  Two spellings:

       field hoist   `pu = p1->unk_02;' then `a.unk_02 = pu + ...'
       SUM hoist     `a.unk_02 = (sy = p1->unk_02 + (u16)oy1);' then
                     `a.unk_02 = sy + (u16)D_8006CCE8[dir2];'

   THE SUM HOIST IS WORTH FOURTEEN ROWS MORE THAN THE FIELD HOIST and they
   are measured against each other in a 45-cell cross (3 field/sum/none x
   3 x 5): the field pair `G'+`G2' composes to 1288 / 217 and the sum pair
   `S1'+`S2' to 1288 / 203.  Hoist the WHOLE REPEATED EXPRESSION, not the
   load inside it.
   FIELD HOISTS, SWEPT EXHAUSTIVELY: every (pointer, field) pair whose
   occurrences have no call, no store through any pointer, no write to that
   field and no reassignment of the pointer between them -- COVERAGE 7 of 7,
   0 MISSING, final canary OK.  Beyond `G' and `G2' every group is inert or
   seven to eight words LONG.  `c2->unk_04' has 17 reads and no writes and
   still forms no group, because the intervening `c2->unk_00 =' and
   `c2->unk_02 =' stores break every run.
   SUM HOISTS: only four repeated sum expressions exist in the function
   (`p1->unk_00 + (u16)ox1' x4, `p1->unk_02 + (u16)oy1' x3,
   `p2->unk_00 + (u16)ox2' x3, `p2->unk_02 + (u16)oy2' x3) and only the two
   `p1' ones repeat inside a single call-free region.  `S1' and `S2' ARE
   THAT AXIS COMPLETE.

   ## THE REASSOCIATION AXIS IS CLOSED TOO

   `A' is a commutation, so every grid index was swept: all four distinct
   `c1'/`c2' index expressions, every permutation of each one's addend list
   (8 + 5 + 5 cells, 0 MISSING, canary each site).  Only `A' pays.  The
   addends are side-effect-free `int' expressions, so every permutation is
   value-identical by construction -- this axis needs no legality screen at
   all, which is why it was worth sweeping flat.

   ## THREE DEVICES HAVE GONE INERT AND ONE HAS TURNED INTO A COST

   Re-priced on the 203 body as a full 64-cell lattice over the six
   instruction-free devices, COVERAGE 64 of 64, 0 MISSING, final canary OK:

       DP3   -1 word, +6 rows     unchanged in sign, still the cheapest word
       DP4   +1 word, +0 rows     unchanged, still the free word
       DWT   +0 word, +0 rows     WAS 1 ROW -- now exactly inert
       DWHS  +0 word, +0 rows     WAS 1 ROW -- now exactly inert
       RHB   +0 word, +0 rows     WAS 1 ROW -- now exactly inert
       H0P   +0 word, -1 ROW      A COST.  REMOVED, and that is the 203 -> 202

   RE-RUN ON THE 196 BODY (32 of 32 cells, 0 MISSING, final canary OK) the
   five survivors are unchanged in sign: DP3 -1 / +6, DP4 +1 / +0, and DWT,
   DWHS and RHB all exactly inert.  No device is a cost on this body.

   The three inert ones are KEPT, because the park's own `ey' lesson is that
   a device's value is contingent on its neighbours and the lattice says
   removing them changes nothing either way.  `H0P' is not kept: it is the
   only one that is now negative.

   ## THE PROHIBITED CELLS RE-PRICED ON THIS BODY, AND THE BARGAIN IS GONE

       `s32 h1' -> `s16 h1'   1288 / 205   TWO ROWS WORSE than the body
       `s32 h1' -> `u16 h1'   1288 / 205   TWO ROWS WORSE
       `s32 cx' -> `s16 cx'   1285 / 407

   The accumulator narrowing read 1288 / 249 on the 250 body -- word-exact
   and a row BETTER -- and the park warned that every future visit would
   meet it as a bargain.  ON THIS BODY IT IS NOT ONE.  The prohibition is
   unchanged and both its reasons stand (`&h1' is the `s32 *' accumulator of
   `func_lo16_8001C5E4', whose callee does a four-byte read-modify-write and
   reads `acc+2'; and `h1 = ny << 16' truncates to identically zero in 16
   bits), but a visit no longer has to be talked out of it.
   NOTHING IN THIS VISIT TOUCHES A PROHIBITED NAME.  `h1' keeps its `s32'
   declaration and is merged with nothing; `cx' keeps its `s32' declaration;
   no signed type becomes unsigned.  The three new locals are `s32' copies
   of expressions that were already `int'.
   `output-9445-1' also offered `h1 = (h0 = ny << 16);'.  That is NOT the
   prohibited `h1' merge -- both names and both objects survive and `&h1'
   still names `h1' -- and it was measured anyway: EXACTLY INERT.

   ## LEGALITY, ATOM BY ATOM

   A   `(X << s) + Y' -> `Y + (X << s)'.  Both operands are side-effect-free
       `int' expressions (array reads and a field read), so `+' commutes on
       the same two values.
   B   `a.unk_00', `a.unk_02' and `a.unk_06' are three DISTINCT,
       NON-OVERLAPPING members of the local `UnkDngLo16Walk a' (s16 / u16 /
       u16 with `pad_04' between), none read between the three stores.
   D2  `t' is not written between `t = t < 0 ? -t : t;' and the test, and
       `s32 kt' is the type the expression already had.
   F   `a.unk_00 = cx;' becomes `a.unk_00 = (cx = ...)'.  The assignment
       expression's value IS `cx' after conversion to `s32', then truncated
       to the `s16' field exactly as before; the store moves above
       `by = p1->unk_02 + oy1;', which touches neither object.
   S1  ASSERTED, not argued.  The region from the hoist to the second read
   S2  (body lines 557..585) contains ZERO function calls, ZERO stores
       through any pointer, ZERO writes to `ox1' or `oy1' and ZERO
       assignments to `p1'.  `ox1' and `oy1' are written ONLY by
       `func_lo16_8001CCEC(d, &ox1, &oy1, (s16 *)p1);', far above loop 1,
       and the only `p1 =' in the function is `p1 = &D_800E2970_s[r1];'.
       `sx' and `sy' are `s32' and the hoisted sums are `int' (u16 + u16
       both promote), so `sx + (u16)D_8006CCD8[dir2]' is the identical sum
       the base computed; neither address is taken.
   E4  `dd = d;' sits immediately below the first `DPd' cancelled pair and
       ASSERTED: the region from it to the last rewritten use (body lines
       375..392) contains NO write to `d' at all, and `&d' does not appear
       ANYWHERE in the function, so the two `func_lo16_8001CE14' calls inside
       the region cannot reach it.  `dd' is `s16' exactly as `d' is, so
       `dd / 2' and `(dd + 2) & 7' are the identical expressions, and leaving
       the first `d / 2 * 10' on `d' is value-identical for the same reason.
   -H0P  removal of a cancelled pair, i.e. of a no-op.

   2026-12-02e: 276 -> 266 ON ADDRESSING SHAPE, the last named gap on this
   park.  `UnkDngLo16Grid *g' is assigned IN THE FUNCTION'S FIRST BLOCK and
   used at ONE of the eight `D_8008333C' sites, which makes that site the
   target's three-word `lui' / `addiu' / `lh' materialisation instead of the
   two-word folded one, and a fourth cancelled pair `DP4' pays the word back
   for free.  THE SHAPE GAP IS EIGHT WORDS, NOT SEVEN -- the tool that said
   seven was pairing each `%hi' with the next `%lo' REGARDLESS OF SYMBOL.
   Census exact on all six symbols, 53 `lui' against 53, and this cell ADDS
   a materialisation the target has rather than deleting one.  The full
   target shape is reachable at 1299 / 250 and costs eleven words, which no
   axis this park carries can supply -- see the 2026-12-02e section.

   2026-12-02d: 283 -> 276 on THE CROSS-VALUE MERGE, an axis no sweep in
   tools/decomp varies.  `s32 bx' and `s32 ha' are deleted and their live
   ranges merged into `cx' and `ny', with the `DP2' cancelled pair removed as
   the word-payer.  The relocation census and the addressing shape are
   BYTE-IDENTICAL to the 283 body on all six symbols, so this cell carries
   none of the debt that got the earlier 276 rejected -- see the section at
   the bottom of this header.

   *** THIS TOP BLOCK IS THE CURRENT STATE AND MUST BE UPDATED WITH THE BODY.
   It said 506 for three visits after the body had moved to 400 and then 399,
   because a rebuild PREPENDED a new section instead of correcting the top --
   my own mistake, caught by an agent that read the lower section as
   authoritative and said so.  A row count further down the header is the
   PROVENANCE OF THE VISIT THAT WROTE IT and is correct in its own place; this
   one is a claim about the body as it stands.  If they disagree, this one is
   wrong. ***

   2026-12-02: 546 -> 506, and `u16 bx' is REVERTED in the same change rather
   than kept for its rows.  Three changes did it, and two of them only pay
   together:

       546   the 2026-12-01 body
       504   + `tx2'/`ty2', the SECOND loop's own copies of `tx'/`ty'
             -- but 1285 words, THREE SHORT
       506   + `g' at ONE of the twelve grid sites (+3 words, -3 rows)
             + the `if (bx)' duplicated arm DELETED (-4 words, it had become
               four words and 1-2 rows)
             + `u16 bx' -> `s32 bx' (+4 words, and the semantics -- see below)
             = 1288 words, word-exact

   Re-verified 2026-12-02 from a PRISTINE `git show HEAD:csrc/ovl_dng_lo16.c'
   plus `parksplice' of this park: "1288 words, 506 aligned differences", and
   `ovlverify' on that same spliced unit reads "target 1288 words, candidate
   1288 words".  clang-format leaves the spliced unit untouched (0
   replacements).  `parkcheck' passes after every header edit here.

   ## VISIT 2026-12-02 -- THREE RESULTS SETTLED BEFORE ANYTHING ELSE, EACH OF
   ## WHICH RETIRES A CLAIM THIS HEADER USED TO MAKE

   (1) `u16 bx' IS REVERTED.  The two previous reports contradicted each other
   and BOTH were half right, each about a DIFFERENT live range.  `bx' has two
   disjoint ranges and only one of them is value-identical:

     RANGE A, `bx = p1->unk_00 + (u16)ox1;' -- uses are `a.unk_00 = bx;' and
       `a.unk_00 = bx + (u16)D_8006CCD8[dir];'.  Both store to the `s16' field
       `a.unk_00', which takes ONLY THE LOW 16 BITS, and the low 16 bits of the
       sum are identical under either declaration.  VALUE-IDENTICAL.  The
       interim report's reasoning is correct here.
     RANGE B, `bx = p1->unk_00 + ox1;' (NO CAST, after the first loop) -- uses
       are the 32-bit grid index in BOTH `c1' and `c2', and
       `nx = bx + D_8006CCD8[(d + 2) & 7];' which feeds another grid index.
       NONE of these truncates.  `p1->unk_00' is `u16' (the unit's own typedef)
       and `ox1' is `s16', so the sum is an `int' and the two spellings differ
       exactly when `p1->unk_00 + ox1 < 0'.  NOT value-identical.

   `ox1' CAN BE NEGATIVE, and this is a CODE fact, not a guess:
   `func_lo16_8001CCEC' is LANDED BYTE-EXACT at csrc/ovl_dng_lo16.c:2888 and
   its `case 4:' arm is `*ox = -1;' (its `default:' arm is `*oy = -1;').  So on
   `d == 4' with `p1->unk_0A != 0', `ox1 == -1' and Range B is
   `p1->unk_00 - 1'.  Whether `p1->unk_00 == 0' at the same time is a DATA
   question that no reading of this function can settle, so the paths CANNOT
   be shown to agree.  Three further facts all point one way:

     * THE TARGET EMITS NO ZERO-EXTENSION OF `bx' AT EITHER 32-BIT USE, and a
       `u16' local feeding a 32-bit add needs one.  0x8001B260-0x8001B288:
         lw   $t2, 0x78($sp)      p1
         lh   $v0, 0x38($sp)      ox1, SIGN-extended
         lhu  $v1, 0x0($t2)       p1->unk_00, zero-extended
         addu $s2, $v1, $v0       bx -> $s2
         sllv $v0, $s3, $t1       by << g->unk_14
         addu $v0, $v0, $s2       + bx     <-- $s2 raw, no andi, no sll/sra
       and `$s2' is used raw again at 0x8001B2CC for `c2'.
     * THE SIBLING EXPRESSION IS WITNESSED 32-BIT.  `ex = p2->unk_00 + ox2' is
       the same shape on the other room and the target stores it with `sw' into
       a FOUR-BYTE slot (`sw $t0, 0x68($sp)' at 0x8001B2F8).  A `u16 ex' would
       be `sh'.
     * ON THE DIVERGENT PATH `u16' IS A WILD STORE.  With `p1->unk_00 == 0' and
       `ox1 == -1', `s32' gives index -1 (one cell back) and `u16' gives
       +65535, i.e. +393210 bytes into D_800EA000 -- and `c1->unk_00 = ...' is
       a WRITE.  So `u16' is only defensible if the path is unreachable, in
       which case it buys no semantics and still contradicts the stream.

   MEASURED COST OF REVERTING: 1288/548 on the 546 body, and FOUR WORDS on
   the tx2/ty2 body (1285 with it, 1289 without).  Taken anyway, and the four
   words are paid for by deleting the `if (bx)' arm instead.
   ONE MORE WAY BACK IN WAS MEASURED AND CLOSED: split `bx' into its two live
   ranges and put the `u16' only on range A, where it IS value-identical
   (`u16 bxa' + `s32 bx').  Pure C, and on the tx2/ty2 body it is 1286 words /
   509 rows -- 3 words SHORT and 3 rows WORSE.  With `g' it is 1289/506,
   exactly the base.  On the 546 body it is 1289/559.  So the split buys
   nothing; `u16' was never doing anything that needed range B.

   (2) `ey' IS INERT ONLY WHILE `u16 bx' IS PRESENT, AND I ALMOST DELETED IT
   ON THAT.  Removing it from the 546 cell reads 1288/546, `+0' -- so the
   first reading was "inert, delete it".  Removing it from the SAME cell with
   `W' also removed reads 1288/549, i.e. it is worth ONE ROW there.  The
   inertness was a property of the pair, not of the device.  It is KEPT, and
   on the final 506 body it is one of the three small atoms the word count
   needs.  **A device's value can be contingent on another device you are
   about to remove, so re-price it AFTER the removal, not before.**

   (3) THE ELEVEN KEPT DEVICES WERE RE-PRICED AS A FULL LATTICE AND THE 546
   CELL IS THE GLOBAL OPTIMUM OF IT.  `.agentwork/ac4cc/lat11.py', all 2048
   subsets of the eleven atoms this park carries, serially, canary every 64.
   COVERAGE: 2048 of 2048 cells measured, 0 MISSING, final canary 1288/592 OK.
   No subset beats 546, so -- unlike the two sibling parks checked the same
   night -- NO kept device here has turned into a cost.  Marginal value of
   each, removed from the 546 cell:

       remove I    1288/557  +11     remove PDY  1288/550  +4
       remove NY   1287/557  +11     remove D1   1288/550  +4
       remove PE2  1288/551   +5     remove BX   1287/549  +3
       remove W    1288/548   +2     remove POX1 1288/547  +1
       remove R1   1288/548   +2     remove D2   1288/547  +1
       remove EY   1288/546   +0  <-- inert HERE only; see (2)

   NOTE `NY' AND `BX' EACH SUPPLY A WORD IN THIS CELL (removing either reads
   1287).  The word count is a function of WHICH DEVICES ARE PRESENT, not only
   of the arithmetic -- which is why the tx/ty split below had to be measured
   as a lattice and not stacked.  Each atom ALONE on the clean 592 body:
   I 581, W 1287/583, NY 585, BX 1287/591, EY 592 (inert), POX1 591, PDY 588,
   PE2 586, D1 588, D2 591, R1 592 (inert alone).

   Re-verified from a PRISTINE `git show HEAD:csrc/ovl_dng_lo16.c' plus
   `parksplice' of this park: "1288 words, 546 aligned differences".
   clang-format leaves the spliced unit untouched.  The park came into
   2026-12-01 at 581 and closed it at 546:

       581  park as it stood at the start of the day
       570  + `s32 i' -> `s16 i'                        widthsweep
       555  + the `ny' / `bx' / `ey' duplicated arms    devsweep
       546  + `u16 bx' + D1 + D2 + R1 (see THE LATTICE) widthsweep/devsweep/refsweep

   Strip every device and both width changes and it is 1288/1288 at 592 rows;
   that is the clean reference body.  An `onefunc.py' standalone reproduces
   the unit byte-for-byte here (~0.35 s a candidate), so search there.
   Tools written for this park, all reusable:
     `.agentwork/ac4cb/reg.py'      per-jal-region decoded histogram PLUS a
                                    side-by-side decoded dump of named regions
     `.agentwork/ac4cb/census.py'   per-symbol relocation census, candidate
                                    object against target listing
     `.agentwork/ac4cb/lattice.py'  measures EVERY SUBSET of a set of atoms,
                                    canary every 16, and prints a COVERAGE
                                    line naming any missing cell
     `.agentwork/ac4cb/dsweep.py'   one-name cancelled-pair sweep over every
                                    statement position, same coverage line
     `.agentwork/ac4c/an.py'        the original per-region histogram
   Added 2026-12-02, all with a COVERAGE line and an interleaved canary:
     `.agentwork/ac4cc/strip.py'    builds the clean 592 reference body from
                                    this park by asserted exact-string removal
     `.agentwork/ac4cc/lat11.py'    all 2048 subsets of the ELEVEN devices the
                                    park carried
     `.agentwork/ac4cc/p3.py'       the four cross-loop name splits
     `.agentwork/ac4cc/lat12.py'    those eleven plus TX, all 4096 subsets;
                                    its `apply()' is the body generator the
                                    rest of these import
     `.agentwork/ac4cc/gsite.py'    the twelve SINGLE grid sites x two
                                    placements, with a census on every cell
     `.agentwork/ac4cc/p4.py'       the `bx' live-range split
     `.agentwork/ac4cc/lattx.py'    the focused 128-cell TX lattice that found
                                    the word-exact cell
     `.agentwork/ac4cc/win.py'      regenerates the winning cell EXPLICITLY
     `.agentwork/ac4cc/p5.py'       the `e'-invariant single sites
     `.agentwork/ac4cc/mkpark.py'   rewrites this park's body, anchors asserted
     `.agentwork/ac4cc/sweeps.log'  the five sweeps on the 506 body
   Added 2026-12-02e, all serial, each with a COVERAGE line and a canary:
     `.agentwork/ac4cshape/shape2.py'  per-symbol addressing SHAPE, matching
                                    `%hi' to a `%lo' ON THE SAME SYMBOL, and
                                    reading the TARGET's shape off the
                                    listing through the same code path.  USE
                                    THIS ONE, not `.agentwork/ac4cmg/shape.py'
     `.agentwork/ac4cshape/gen.py'  the eight `D_8008333C' cse-groups and the
                                    two assignment anchors, adjacent or
                                    first-block, asserted unique
     `.agentwork/ac4cshape/atoms.py'  the eleven devices as asserted
                                    line-range removals
     `.agentwork/ac4cshape/pairsw.py'  a cancelled pair over every statement
                                    position for one or more names, hunting a
                                    WORD-REMOVER -- this is what found `DP4'
     `.agentwork/ac4cshape/slotsw.py'  the declaration-slot sweep, re-run on
                                    the 35-entry list
     `.agentwork/ac4cshape/run*.py'  the measured tables in the 2026-12-02e
                                    section, in order
     `.agentwork/ac4cshape/shape_g.c'  the all-eight 1299 / 250 cell
     `.agentwork/ac4cshape/best266.c'  this body

   ## NEVER PASS `--jobs' TO A SWEEP, AND RUN THEM SERIALLY

   `--jobs' is a `permrun' flag.  `widthsweep' REFUSES an unknown flag
   (`unknown flag --jobs (known: --rounds --unit-copy --body)') and sweeps
   NOTHING, which inside a multi-tool loop reads exactly like a sweep that ran
   and found nothing; the other four have no flag validation and will ignore
   it or mis-parse it into the positionals.  No invocation recorded in this
   park carried it.

   A CONCURRENT MEASUREMENT SILENTLY DROPS CANDIDATES (~6% measured elsewhere,
   71 of 1200, against 0 in 15576 serial).  That is a HOLE IN A SWEEP'S OWN
   COVERAGE, and it lands on NEGATIVES, not on finds: `refsweep' and
   `devsweep' do NOT skip an unparseable measurement, they substitute the
   sentinel `(999, 0, 1)' (devsweep.py:253, refsweep.py:199), which loses
   every comparison, so a dropped candidate can never be ACCEPTED -- it can
   only hide what it would have scored.  Neither tool counts or prints the
   sentinel, so the hole is invisible afterwards.  WHICH RUNS HERE WERE WHICH:

     SERIAL, so their negatives are trustworthy: the second full cycle of all
       five sweeps on the 555 body (one serial chain,
       `.agentwork/ac4cb/r2/chain.log'); the 64-cell lattice below; the
       `ny'/`bx'/`ey' split table.
     CONCURRENT, so their NEGATIVES ARE NOT EXHAUSTIVE: the first devsweep
       (which found 555, overlapping ~290 hand probes), the first refsweep
       (570 body, killed at round 0), the 240-position `d++/--' sweep, and
       every hand probe in the ADDRESSING section.  Their reported numbers are
       right where they exist; their silence is not evidence.

   ## THE LATTICE: ALL FIVE SWEEPS RE-RUN SERIALLY ON 555, THEN ALL 64 SUBSETS

   RE-RUNNING AFTER A CHANGE IS WHAT PAID.  stmtsweep had found NOTHING on the
   570 body and found a row on 555; widthsweep had found only `s16 i' on 581
   and found a second width on 555; refsweep FINISHED FOR THE FIRST TIME on
   any version of this park.  Each tool printed its own base (555 rows,
   1288/1288) before sweeping:

       partsweep   no find (one group only, `ha << 16' -> h0/h1)
       stmtsweep   554  `cnt = 0;' moved below the first 8001CCEC call
       widthsweep  553  `s32 bx' -> `u16 bx'
       devsweep    550  two nested do-whiles + an `if (h0)' duplicated arm
       refsweep    552  `e++/--' in the 8001CCEC gap + `h0++/--'

   EACH TOOL SEARCHED FROM 555 INDEPENDENTLY, SO THEIR FINDS WERE NOT
   COMPOSED.  Six atoms, so 64 cells at ~0.35 s -- there is no reason to guess
   which combination is best, and two individually positive changes can be
   strongly negative together.  `.agentwork/ac4cb/lattice.py' reconstructs
   each atom by diffing that tool's own `best.c' against the 555 base,
   asserts every anchor's occurrence count, and measures the whole lattice.
   COVERAGE: 64 of 64 cells measured, 0 MISSING, canary 1288/555 on all five
   interleaves.  Every tool's own figure reproduced exactly.

       atom  what it is                                        alone
       W     `s32 bx' -> `u16 bx'                              553  -2
       C     `cnt = 0;' moved below the first 8001CCEC call     554  -1
       D1    two nested do{}while(0) around the 2nd loop's
             `a.unk_00 = p1->unk_00 + (u16)ox1 + ...[dir];'     551  -4
       D2    `if (h0)' arm around the SECOND `ty = r2 / ...'    554  -1
       R1    `e++; e--;' between the two 8001CCEC calls         553  -2
       R2    `h0++; h0--;' first in the 2nd loop's unk_0A block 554  -1

       the sixteen best WORD-EXACT cells, best first:
           546   W+C+D1+D2+R1        546   W+D1+D2+R1     <-- the body below
           547   W+C+D1+D2           547   W+C+D1+R1      547   W+D1+R1
           548   C+D1+D2+R1          548   D1+D2+R1       548   W+C+D1
           548   W+D1+D2             549   C+D1+D2        549   C+D1+R1
           549   D1+R1               549   W+D1           550   C+D1
           550   D1+D2               550   W+C+D2+R1

   TWO RESULTS THE LATTICE GIVES THAT NO SINGLE TOOL COULD:

     * `C' IS INERT IN THE BEST CELL.  `W+C+D1+D2+R1' and `W+D1+D2+R1' both
       measure 546, so stmtsweep's own find buys nothing once D1 and R1 are
       present.  The body below therefore does NOT carry it -- a device that
       pays nothing is still a device a later agent has to reason about.
     * `R2' IS POISON WHEREVER `D1' IS.  Every cell containing both reads
       1289 words -- ONE LONG -- `D1+R2' 1289/552, `W+D1+R2' 1289/550,
       `D1+D2+R1+R2' 1289/550, and so on through all eight such cells.  R2
       alone is fine (1288/554) and refsweep's own answer was `R1+R2' at 552,
       so SPLITTING refsweep's find is what saved the word count: R1 is the
       good half.  Both devices want the same `h0'; only one of them can have
       it.

   The marginal value of each atom on top of the chosen 546 cell:
       remove W -> 548    remove D1 -> 550    remove D2 -> 547
       remove R1 -> 547   add C -> 546 (inert)    add R2 -> 1289 words

   ## GATE 2 ON THE NEW DEVICES

   Only `D2' has a condition variable at all -- a `do { } while (0)' has none
   and a cancelled pair is not a condition -- and it is the one that had to be
   taken by OCCURRENCE INDEX.  `h0 = ha << 16;' is an unconditional statement,
   and the only earlier exit is the `if (cnt < (t + 31) / 32) return 1;' above
   it, so `h0' is assigned on every path reaching the SECOND
   `ty = r2 / *(s32 *)D_8001F660;'.  AT THE FIRST ONE, WHICH IS THE SAME
   STATEMENT TEXT, `h0' HAS NO VALUE AND THE DEVICE WOULD BE UNDEFINED
   BEHAVIOUR.  `R2' sits after the same `h0 = ha << 16;' and is also safe (it
   is rejected on words, not on semantics).  `C' moves `cnt = 0;' across a
   call that cannot see it: `cnt' is a plain local whose address is never
   taken and whose first read is `cnt += func_lo16_8001C06C(...)' much later.

   ## `u16 bx' IS FLAGGED, NOT ASSERTED -- AND THE OBJECTION I RAISED WAS WRONG

   It is word-exact, two rows, and widthsweep verified it against the real
   unit.  Two things a later agent needs:

     * IT IS NOT VALUE-IDENTICAL TO `s32 bx'.  `bx = p1->unk_00 + (u16)ox1'
       with `ox1 < 0' gives `p1->unk_00 + 0xFFFF...'; as `u16' that wraps mod
       65536 to the intended coordinate, as `s32' it does not and the value
       reaches `(by << g->unk_14) + bx' unwrapped.  The wrap is what this
       body's pervasive `(u16)' casts exist for, so `u16' is the defensible
       reading -- but it changes a computed value on that path, so the
       dispositioner should know.  Dropping it costs two rows (546 -> 548).
     * THE FRAME-MAP OBJECTION AGAINST IT DOES NOT EXIST, AND THE FRAME MAP
       BELOW WAS WRONG.  I rejected it at first because the target stores
       `0x68($sp)'/`0x6C($sp)' with `sw'/`lw', i.e. 32-bit, and I had those
       slots recorded as `bx'/`by'.  THEY ARE `ex'/`ey': the target's only
       store to 0x68 is at 0x8001B2F8, `lhu $t0, 0x0($fp)' (p2->unk_00) plus
       `lh $v1, 0x3C($sp)' (ox2), i.e. `ex = p2->unk_00 + ox2'.  `bx' is never
       a stack object in the target, so the listing gives NO width evidence
       about it either way.  A narrowing that is checked against a
       misattributed slot is not checked at all.

   ## THE OTHER WIDTH AND THE EARLIER DEVICES

   `s32 i' -> `s16 i', 11 rows (581 -> 570), verified against the real unit.
   GATED AS C: `i' is assigned exactly `i = (s16)(cy * N + cx)' -- already
   explicitly narrowed -- and read only as `flags[i]' and
   `D_800E2970_s[i].unk_0*' subscripts, where an `s16' promotes to `int' with
   the identical value.  It is compared against no constant, so
   `shorten_compare' (c-common.c:2049) cannot delete a guard the way it did on
   func_800ADE74.  No region's word placement moved, so all 11 rows are
   register names and ordering.

   THE THREE DUPLICATED ARMS, 15 rows (570 -> 555), all eight subsets
   measured, canary 1288/570 on all four interleaves:

       base                                    1288 / 570
       `if (ny)'  alone                        1288 / 563   -7
       `if (bx)'  alone                        1287 / 572   1 WORD SHORT, 2 ROWS WORSE
       `if (ey)'  alone                        1288 / 570   INERT
       `if (bx)' + `if (ey)' (nested)          1287 / 572   `ey' adds nothing
       `if (ny)' + `if (bx)'                   1288 / 556  -14
       `if (ny)' + `if (ey)'                   1288 / 563   `ey' still inert
       ALL THREE                               1288 / 555  -15

   `ny' is the only one that stands alone; `bx' is word-inexact AND two rows
   worse by itself and worth seven on top of `ny'; `ey' is inert twice over
   and buys the last row only on top of both.  All three conditions are
   definitely assigned (`ny = by + D_8006CCE8[(d + 2) & 7];' and
   `bx = p1->unk_00 + (u16)ox1;' and `ey = p2->unk_02 + oy2;' are all
   unconditional and all above their devices); none is in the
   `dx'/`dy'/`h0'/`h1'/`hs'/`ha'/`hb'/`t'/`k'/`w' set, which ARE path-dependent
   and would have been the UB class.  devsweep's `best.c' WAS NOT TAKEN: the
   devices were reconstructed by occurrence index and the reconstruction
   diffed byte-identical against `best.c' before anything was split.

   THE THREE CANCELLED PAIRS, 11 rows on the clean 592 body, split
   individually with a canary between every candidate (592/1288 on all nine):

       base, no devices                            1288 / 592
       ox1++/-- before `if (cnt < (t + 31) / 32)'   1288 / 591   -1
       dy++/--  before 2nd `cc.unk_00 += ...'       1288 / 588   -4
       e++/--   before 2nd `ty = r2 / ...'          1288 / 586   -6
       e + ox1 / dy + ox1 / e + dy                  585 / 587 / 582
       ALL THREE                                    1288 / 581  -11

   Exactly additive there, so each can be reverted alone.  THOSE FIGURES
   PREDATE EVERYTHING ABOVE and have not been re-split on 546.

   **THE OCCURRENCE IS THE WHOLE FIND, NOT THE STATEMENT.** This body contains
   almost every statement TWICE -- two near-identical walk loops -- and the
   same device at the two copies measures OPPOSITELY:

       e++/--  at the FIRST `ty = r2 / ...'    1283 words / 592  <- 5 WORDS SHORT
       e++/--  at the SECOND                   1288 words / 586
       dy++/-- at the FIRST `cc.unk_00 += '    1288 words / 600  <- 8 ROWS WORSE
       dy++/-- at the SECOND                   1288 words / 588

   and `D2' above is the same trap with UB rather than words as the penalty.
   Record every device by its occurrence; assert the count in the probe.

   TRAP, AND IT COST TWO WRONG MEASUREMENTS: `refsweep' leaves a working file
   at `$AZURE_SCRATCH/refsweep/<FUNC>/one/ovl_dng_lo16.c', and that file is
   THE LAST CANDIDATE IT TRIED, NOT THE ONE IT ACCEPTED.  Take the position
   from the log line, never from the leftover file.

   ## THE WORD-EXACTNESS IS COMPENSATION, NOT SHAPE -- RELOCATION CENSUS

   THE MOST IMPORTANT STRUCTURAL FACT IN THIS PARK, AND IT IS IN NO OPCODE
   HISTOGRAM.  Two bodies can carry the SAME relocations in a DIFFERENT number
   of instructions.  Measured on the 570 body (`.agentwork/ac4cb/census.py'):

       symbol        cand HI/LO   tgt HI/LO   candidate is
       D_8008333C      8 / 8       8 / 8      8 words SHORT
       D_8006CCD8     13 / 11      8 / 8      8 words LONG
       D_8006CCE8     16 / 14     18 / 14     2 words SHORT
       D_800E2970     10 / 9       9 / 9      1 word LONG
       D_800EA000      6 / 8       6 / 8      equal
       D_8001F660      5 / 4       4 / 4      1 word LONG

   D_8008333C has IDENTICAL relocation counts and still differs by 8 words:

       target     lui $t2,%hi(SYM) / addiu $t2,$t2,%lo(SYM) / lh $v0,0x14($t2)
       this body  lui $v1,%hi(SYM) / lh $t1,%lo(SYM)+0x14($v1)

   All EIGHT target sites are the three-word form (0x8001B270, B444, B618,
   B7D0, B97C, B9B0, BA1C, BA4C).  This body reaches the symbol as the inline
   `((UnkDngLo16Grid *)D_8008333C)->unk_14' at 12 source sites, which cse
   folds to 8 loads, every one of them two words.  So addressing is +3 words
   and everything else is -3: FIXING EITHER SYMBOL ALONE BREAKS THE WORD
   COUNT, by +8 or -8.  Re-take the census on 546 before acting on it.

   ## THE ADDRESSING GROUP SPELLINGS ARE NEGATIVE.  THE SINGLE SITES ARE NOT
   ## MEASURED, AND THAT IS NOT THE SAME THING

   An earlier version of this header said "EVERY ADDRESSING LEVER IS NOW A
   MEASURED NEGATIVE".  THAT WAS AN OVER-CLAIM.  A rejected multi-site
   reorder is NOT evidence against its parts: a sibling park had the target's
   full store order recorded as "much worse" at 102, 127 and 76 rows while the
   ONE-STATEMENT SUBSET of it was worth 14 (one move +14, the other -49).
   Every cell below changes 4, 8, 12 or 27 sites AT ONCE.  The per-site
   placements inside them are UNMEASURED and are the obvious next search --
   and the `g' table's own shape says so, since five assignment sites are 177
   rows worse than one.  All of it also predates the 546 body.

   (1) `UnkDngLo16Grid *g' POINTER LOCAL, all 12 sites, varying only WHERE the
   single assignment sits.  This is the unit's own landed spelling
   (func_lo16_80017668, _80017BEC, _80017EBC, _80019A84) and
   csrc/ovl_dng_lo16.c:1485 records that `g->unk_14' goes through the
   `addiu %lo' base.  PLACEMENT IS WORTH 17 WORDS AND 180 ROWS:

       no `g' (the body below)                        1288 / 570
       `g =' before `k = (d + 4) & 7;'                1285 / 567   3 SHORT
       `g =' before `k' AND before `func_800A6D60(0)' 1287 / 570   1 SHORT
       `g =' at the top, before `p1 = &D_800E2970_s[r1];'  1302 / 574
       `g =' five times, once per grid-reading block  1287 / 747   177 WORSE

   AND THE 567 IS A SHAPE REGRESSION, WHICH ONLY THE CENSUS SEES.  On that
   body D_8008333C reads **1 HI / 1 LO** against the target's 8/8 -- `g' won a
   hard register and the symbol is materialised ONCE for the whole body, SEVEN
   RELOCATIONS FURTHER FROM THE TARGET than the body that scores worse.  Its
   three rows are difflib re-aligning, not a fault closed.  (The target's
   eight `lui/addiu' all write $t2, reload's own scratch register -- the
   signature of a REG_EQUIV pointer that got NO hard register and is
   rematerialised at each use, the `csrc/ovl_dungeon_800CABA8.c:3791' case.
   The target's grid pointer LOST its register; making one win a register is
   the wrong direction.)

   (2) MIXED `g', eight cell-block sites one way and the four ha/hb sites the
   other, because the per-region split says the two halves want opposite
   forms:

       `g->unk_14' at the 8 cell sites only, assign before `k'   1292 / 570
       `g->unk_14' at the 4 ha/hb sites only, assign before `k'  1299 / 570
       same, assigned before `func_800A6D60(0)'                  1286 / 575

   (3) `s16 *bd = D_8006CCD8' / `s16 *be = D_8006CCE8' POINTER LOCALS.  The
   census says this body overspends 8 words on D_8006CCD8, and regions 30 and
   32 side by side show why -- the target does `addu $a2,$v1,$s6' off a base
   set once in the loop preheader (`addu $s5,$v0,$zero' at 0x8001AE40 for loop
   1, `addu $s6,$v0,$zero' at 0x8001BBE4 for loop 2) where this body does
   `lui/addiu/addu'.  EVERY GROUP SPELLING IS WORSE:

       `bd' AND `be' at the top, all 27 subscripts          1331 / 816
       the same plus the `g' top placement                  1339 / 819
       `bd' ONLY (not `be'), loop 2's uses, per-loop assign 1296 / 580
       `bd' ONLY, both loops, SEPARATE name per loop        1303 / 657
       `bd' ONLY, both loops, ONE SHARED name               1288 / 673  <-- WORD-EXACT and 103 ROWS WORSE

   The last row is the cautionary one: word-exact proves nothing by itself.
   ONLY D_8006CCD8 SHOULD EVER BE TRIED -- the candidate is 2 `lui' SHORT on
   D_8006CCE8, so the target rematerialises THAT one more often than this body
   does.  And `s16 *cd;' DOES NOT COMPILE: PSY-Q `kernel.h:192' declares `cd'.

   (4) A PROBE THAT MEASURED A DIFFERENT PROGRAM, recorded so the number is
   not reused: `g->unk_14' at all twelve sites with the assignment before
   `func_800A6D60(0)' reads 1302/574, but the EIGHT CELL-BLOCK USES COME
   EARLIER and therefore read an UNINITIALISED `g'.  It is not a candidate.
   It also warns that the number LOOKED fine -- identical to the valid top
   placement -- because gcc gives the pseudo a REG_EQUIV constant and
   substitutes it everywhere regardless of where the C assigns it.  Any
   `g'/`bd' variant must assert that the assignment precedes every use;
   `.agentwork/ac4cb/probe_g3.py' and `probe_bd.py' do.

   ## THE `lhu +11' CLUSTER IS `d' LOSING ITS REGISTER -- RE-DIAGNOSED

   An earlier header had this cluster (regions 11/13/14/17/26, each `lhu+1
   nop+1') down as `a.unk_00'/`b.unk_00' struct read-modify-writes.  IT IS
   NOT.  Regions 13 and 26 side by side:

       target     sll $v0,$s7,16 / sra $v1,$v0,16 / srl $v0,$v0,31 / addu / sra 1
       candidate  lhu $t4,0x50($sp) / nop / sll $v0,$t4,16 / sra ... (same tail)

   -- the `d / 2 * 10 + 0x27' and `d / 2 * 5 + 0x4F' arithmetic of the four
   cell blocks, off a parameter the TARGET HOLDS IN THE CALLEE-SAVED $s7 and
   this body SPILLS to a halfword slot and reloads, one `lhu' plus one
   load-shadow `nop' per site.  `d' is a parameter set exactly once, so it
   carries a REG_EQUIV and `update_equiv_regs' (local-alloc.c:1094, gated at
   :1043 on `reg_n_sets != 1') DOUBLES its reg_live_length.

   SWEPT OVER ALL 240 STATEMENT POSITIONS ON THE 570 BODY, BUT CONCURRENTLY,
   SO THE NEGATIVE IS NOT EXHAUSTIVE:

       EVERY word-exact position measured 1288 / 570 -- inert
       before `k = (d + 4) & 7;'                      1290 / 566   +2 words
       before `b.unk_00 = p2->unk_00 + (u16)ox2;'     1287 / 569   1 SHORT
       before `w = (e + 4) & 6;'                      1289 / 571
       before `func_800A6D60(0);'                     1292 / 573

   The inert ones are GENUINELY inert, not a different stream with the same
   score: the decoded histogram of two of them is identical to the base's,
   every entry -- combine folds the pair and `reg_n_sets' stays 1, so the
   doubling survives.  At `k' the pair DOES bite (`lhu' +11 -> +10, `addiu'
   leaves the histogram) for two words.  RE-RUN `dsweep.py' SERIALLY on 546;
   it now prints a COVERAGE line and names every missing candidate.

   ## THE ALLOCNO ARITHMETIC IS LIVE ON THIS BODY, AND IT CLOSES ONE DOOR

   `.lreg' + `.greg' of the 1288/570 standalone (`tools/decomp/dump.sh', -G0,
   tools/cdkgcc).  SCOPE THE PARSE TO THE FUNCTION'S OWN `;; Function'
   SECTION: a dump of `csrc/ovl_dng_lo16.c' carries one section per function
   and a whole-file regex reads the wrong one's numbers, which is what made
   this formula look non-monotonic on a sibling park.  Here the standalone
   compiles ONE function and both dumps contain exactly ONE `;; Function
   func_lo16_8001AC4C' section -- checked, so the parse was correctly scoped
   by construction, and the priority sequence is monotonically non-increasing
   (the wrong-dump signature is absent).

   `allocno_compare' (global.c:587) divides as a DOUBLE, then multiplies by
   10000 AND `allocno_size', and breaks ties on the allocno INDEX -- so no
   spelling can invert a tie.  Computed that way from `.lreg''s "Register N
   used R times across L insns" it REPRODUCES `.greg''s printed 65-allocno
   order POSITION FOR POSITION, all 65, zero mismatches.

       65 global allocnos; 50 get a hard register, 15 are spilled.
       spilled, with priority: 99 (1049), 98 (835), 83 (808), 136 (784),
       267 (747), 265 (733), 288 (529), 345 (523), 80 (463), 102 (435),
       268 (364), 86 (235), 82 (226), 88 (49), 84 (35).
       The cutoff is not a clean threshold -- 266 at 943 got $s6 and 83 at
       808 did not -- so it sits in [808, 943] for this conflict graph.

   WHAT THAT RULES OUT.  The quantities the TARGET spills in the second loop
   (the four tx/ty forms and the two `e'-derived invariants) are, in this
   body, the short loop-invariant temps 1386/1388/1398/1409-1413/1524-1528/
   1567: refs 6-10 across 20-118 insns, priorities 2300-6000.  To lose their
   registers their live lengths would have to roughly TRIPLE at the same
   reference counts.  No cast, cancelled pair, declaration width or statement
   position does that -- a pair halves a DENOMINATOR, it does not treble it.
   Region 27's six missing spills need SIX MORE COMPETING HIGH-PRIORITY
   QUANTITIES live across the second loop's calls, which is a structural
   difference in what that loop keeps alive.

   ## WHERE THE 506 BODY STANDS, AND WHAT IS AND IS NOT MEASURED ON IT

   REGION 27 IS STILL THE LARGEST SINGLE FAULT AND TX ONLY DENTED IT.
   Re-taken on the 506 body (`.agentwork/ac4cb/reg.py'):

       region 27  @836  -13 : nop-8 sw-5 lhu+3 addiu-2 lui+2 lw-2 addu+1
                              andi-1 sll-1

   `sw' went from -6 to -5, so the tx2/ty2 split bought exactly ONE of the six
   missing spill slots; the other five and the eight nops are untouched.  The
   40 rows TX bought are register naming and ordering across the second loop,
   NOT the spill count.  The whole body is still word-exact BY COMPENSATION:
   region 27 is -13 and the other fourteen faulty regions sum to +13.  Regions
   with any fault on 506, for the next visit (the twelve not listed are CLEAN
   in both length and histogram):

       0 +2 (sh+1 sw+1)            18 -1 (addiu-1 lui+1 lw-1 nop+1 sh-1)
       2 +0 (nop+2 addu-1 sh-1)    22 +0 (lw-1 nop+1)  SWAP
       5 +2 (lw+2 addu+1 nop-1)    26 +3 (nop+2 lhu+1)
       10 -2                       27 -13  <-- see above
       11 +1 (lhu+1)               28 +1 (addiu+1 andi+1 lw-1)
       13 +2 (lhu+1 nop+1)         29 -3
       14 +2 (lhu+1 nop+1)         30 +1 (addiu+1 lui+1 sll-1)
       17 +2 (lhu+1 nop+1)         31 +1 (sll+3 lw-2 nop-2 sra+2)
                                   32 +2 (addiu+1 lh-1 lhu+1 lui+1)

   THE `e'-INVARIANT SINGLE SITES ARE A CLEAN NEGATIVE, AND THAT CLOSES AN
   AXIS.  The target spills `(s16)e' and `((e+2)&7)*2' in loop 2's preheader
   (0xB0 and 0xB4), and the park had only ever priced naming them as a GROUP
   (+4 words every cell).  All FOUR single uses in loop 2 and all 16 subsets
   (`.agentwork/ac4cc/p5.py'; COVERAGE 16 of 16, 0 MISSING, canary 1288/506
   OK) measure **1288 / 506 -- EXACTLY INERT, every cell.**  So cse already
   folds those two invariants into the same stream whether or not C names
   them, and naming is not the lever for region 27's remaining five slots.

   SWEEP STATE ON 506 -- READ THIS BEFORE TRUSTING ANY SILENCE:

       widthsweep   RUN, base confirmed 506 / 1288-1288.  "no width change
                    helps"
       stmtsweep    RUN, base confirmed.  5 movable assignments, "no safe move
                    helps"
       partsweep    RUN, base confirmed.  Three groups -- ['ty','ty2'],
                    ['tx','tx2'], ['h0','h1'] -- 2 partitions each, "no
                    partition helps".  NOTE this independently confirms the
                    tx/ty SPLIT is the right partition: merging them back is
                    what partsweep tried and rejected.
       devsweep     **NOT RUN.**  It reported "154 statements, 39 names ->
                    6160 candidates per round", i.e. ~36 minutes a round, and
                    was stopped.  Its base DID confirm at 506 / 1288-1288 and
                    it saw "4 devices already in the body".  NOTHING about it
                    is a negative.
       refsweep     **NOT RUN.**  Started and stopped.  Same -- no negative.

   devsweep and refsweep on this body are the obvious next job, and the body
   is word-exact so refsweep's `(abs(words-target), rows)' ranking key is
   correct on it.  Note four other sweeps were running in this repo on
   func_lo16_80019AF8 while the probes above were taken; every probe here
   prints its own COVERAGE line and interleaves a canary, and all of them came
   back complete with the canary OK, so their FINDS are sound -- but a sweep
   negative taken under that load is "coverage not earned".

   ## REGION 27's STRUCTURAL DIFFERENCE IS FOUND: `tx'/`ty' SPAN BOTH LOOPS
   ## 2026-12-02.  1285 words / 504 ROWS -- 42 ROWS, THREE WORDS SHORT

   The section below concluded that region 27 needs SIX MORE COMPETING
   QUANTITIES LIVE ACROSS THE SECOND LOOP'S CALLS and that no spelling, cast,
   width or cancelled pair reaches it.  Both halves of that were right.  The
   structural difference is this:

     `tx' and `ty' are each assigned ONCE BEFORE EACH LOOP and read in BOTH,
     so each has TWO SETS.  `local-alloc.c:470-474' hands a pseudo to LOCAL
     alloc only when `reg_basic_block >= 0 && reg_n_deaths == 1', so both are
     disqualified and `global_alloc' gets ONE quantity spanning BOTH loops --
     and the loop-2 invariants the target spills are priced against that
     merged range.  Give the second loop its own `tx2'/`ty2' and there are
     four single-set names over DISJOINT ranges instead of two long ones.

       the 546 body                      1288 / 546
       + `tx2'/`ty2' for loop 2          1285 / 504   -42 ROWS, 3 WORDS SHORT

   IT IS PURE C AND THE LEGALITY IS BY INSPECTION: nothing between the two
   loops reads `tx' or `ty' (the first loop's values are dead at its `break'),
   the assigned expression is textually identical, and all THREE loop-2 uses
   of each name are rewritten -- asserted by count in the probe, because
   `(s16)tx' appears three times in that loop and not twice.

   THE OTHER THREE CROSS-LOOP SPLITS OF THE SAME SHAPE ARE NEGATIVE OR INERT,
   and they do NOT help TX (16 of 16 cells, 0 missing, canary 1288/546 OK,
   `.agentwork/ac4cc/p3.py'):

       TX   `tx'/`ty'      1285 / 504      TX+CXY        1285 / 519
       CXY  `cx'/`cy'      1288 / 561      TX+I2         1285 / 504
       I2   `i'            1288 / 546      TX+DIR        1285 / 510
       DIR  `dir'          1288 / 555      TX+CXY+DIR    1285 / 525

   So the lever is NOT "split every two-set name"; it is these two names
   specifically, which are exactly the ones whose derived invariants the target
   hoists and spills.  `cx'/`cy' are 15 rows WORSE and `dir' 9 worse.

   THE THREE MISSING WORDS WERE FOUND IN THE DEVICES THEMSELVES, NOT IN THE
   ARITHMETIC.  Two of the eleven kept devices each SUPPLY A WORD in the 546
   cell, so the word count is a function of WHICH DEVICES ARE PRESENT.  All
   4096 subsets of the eleven atoms plus TX (`.agentwork/ac4cc/lat12.py',
   COVERAGE 4096 of 4096, 0 MISSING, canary 1288/592 OK):

       best WORD-EXACT cell without TX      1288 / 546  (the old body)
       best cell WITH TX                    1285 / 504  all twelve atoms
       NO cell with TX is word-exact.       every TX cell is 1281..1289

   The word-valued atoms on the TX structure, read off that cell's marginals:
   `W' is -4 words, `PE2' -4, `NY' +3, `BX' +1 -- nothing like their values on
   the 546 body.  So the gap closed from two directions at once:

       TX, no W                         1289 / 506   ONE WORD LONG
       + `g' at the `ha' else-arm site  1292 / 503   +3 words, -3 rows
       + the `bx' range split           1286 / 509   -3 words, +3 rows
       + both                           1289 / 506   they cancel EXACTLY
       + `g', `if (bx)' arm DELETED     1288 / 506   WORD-EXACT  <-- the body

   A focused 128-cell lattice over the six cheap atoms plus `g' and the split,
   with TX on and W off (`.agentwork/ac4cc/lattx.py', COVERAGE 128 of 128, 0
   MISSING, canary 1289/506 OK), found SIXTEEN word-exact cells, all of them
   carrying `g' and none carrying `BX'; the best two are 506 and differ only
   in whether `R1' is present, so `R1' is dropped.  The winning cell was
   REGENERATED EXPLICITLY (`.agentwork/ac4cc/win.py') rather than taken from
   the sweep's leftover working file, which is the last candidate tried.

   ## THE TWELVE SINGLE-SITE ADDRESSING PLACEMENTS: ELEVEN INERT, ONE A FIND

   The header below rejects every GROUP spelling of the grid pointer and says
   the per-site placements are unmeasured.  They are measured now, all twelve,
   at two placements each, with a relocation census on every cell
   (`.agentwork/ac4cc/gsite.py'; COVERAGE 24 of 24 on each of three bases, 0
   MISSING, canary OK).  The granularity rule paid: a rejected group really
   was not evidence about its parts.

       at the STATEMENT above the use, on the 1288/548 body:
         all eight CELL-BLOCK sites        1288 / 548   EXACTLY INERT, x8
         `ha' else arm ("ha plain")        1288 / 547   -1 ROW, word-exact
         `hb' else arm                     1288 / 550   +2
         `ha' / `hb' oy-arms               1289 / 552, 1289 / 553
       at the TOP of the function:
         all eight cell-block sites        1291 / 558..573   +3 words, +10..+25
         `ha plain'                        1291 / 545   +3 words, -3 rows
         on the tx2/ty2 body `ha plain' at the top is 1288 / 501 with `u16 bx'
         and 1288 / 506 without it -- THE CELL THIS PARK NOW CARRIES

   TWO THINGS THAT GENERALISE.  The eight cell-block sites are inert at the
   statement and a 3-word, 10-to-25-row REGRESSION at the top -- so for those
   the placement is the entire effect and the pointer is not.  And the one
   site that pays is the only one whose use is NOT inside a `c1'/`c2' address
   computation, which is where all four of the park's group cells were aimed.

   THE CENSUS HAS MOVED SINCE THIS HEADER RECORDED IT, so do not act on the
   table below without retaking it.  On the 548 and 506 bodies:

       symbol        cand HI/LO   tgt HI/LO   delta
       D_8006CCD8     13 / 11       8 / 8     +5 / +3   <-- THE BIG ONE NOW
       D_8006CCE8     16 / 14      18 / 14    -2 / +0
       D_800E2970     10 / 9        9 / 9     +1 / +0
       D_8001F660      5 / 4        4 / 4     +1 / +0
       D_8008333C      8 / 8        8 / 8      0 /  0   <-- EXACT, and stays
                                                            exact under `g'
       D_800EA000      6 / 8        6 / 8      0 /  0

   D_8008333C is NO LONGER the fault the header below describes -- it is
   exact, and the `g' cell keeps it exact, so that cell is not a shape
   regression.  The remaining addressing fault is D_8006CCD8 at +5 HI / +3 LO,
   which the header's `bd' section is about and which is still unclosed; note
   its ONLY word-exact group cell was 103 rows worse.

   ## REGION 27 IS A SPILL COUNT, AND THE COUNT IS EXACTLY SIX

   Region boundaries come from the target's own `jal's: region k ends at jal k.
   jal 26 is `func_800A6D60(0)' at 0x8001B930 and jal 27 is the first
   `func_lo16_8001C5E4' at 0x8001BD4C, so REGION 27 IS THE WHOLE TAIL BLOCK.

   THE CANDIDATE FRAME WAS 200 BYTES AND THE TARGET'S IS 224.  Both save ten
   registers ($s0-$s7, $fp, $ra, 40 bytes), so the 24 bytes were SIX 4-byte
   spill slots -- exactly region 27's `sw -6'.  The target's frame, read off
   the listing, WITH 0x68/0x6C CORRECTED (they are ex/ey; the only store to
   0x68 is `p2->unk_00 + ox2' at 0x8001B2F8, and `bx'/`by' are never stack
   objects in the target at all):

       0x10,0x14,0x18   outgoing stack arguments
       0x20/0x22/0x26   struct `a'   (address taken, sp+0x20)
       0x28/0x2A        struct `b'   (address taken, sp+0x28)
       0x30/0x32        struct `cc'  (address taken, sp+0x30)
       0x38/0x3A/0x3C/0x3E  ox1, oy1, ox2, oy2 (address taken, all four)
       0x40/0x42        dx, dy       (address taken)
       0x44 / 0x48 / 0x4C   h0, hs, h1 (address taken; `hs' stored on BOTH
                            arms of `if (hb < ha)')
       0x50 e   0x58 r1   0x60 r2   0x70 k   0x80 cnt   0x88 dir  (halfwords)
       0x68/0x6C ex,ey (WORDS)      0x78 p1   (p2 lives in $fp)
       0x8C,0x90,0x94,0x98,0x9C   FIRST loop's five spills
       0xA0,0xA4,0xA8,0xAC,0xB0,0xB4  SECOND loop's six spills
       0xB8..0xDC       $s0-$s7, $fp, $ra saves

   AND THE ELEVEN SPILL SLOTS ARE THE SAME TWO IDIOMS IN BOTH LOOPS:

       first loop   0x8C (s16)tx   0x90 tx<<16   0x94 ty<<16
                    0x98 (s16)e    0x9C ((e+2)&7)*2
                    -- (s16)ty stays in $s6, so only three of the four
                       tx/ty forms spill
       second loop  0xA0 (s16)tx   0xA4 tx<<16   0xA8 (s16)ty  0xAC ty<<16
                    0xB0 (s16)e    0xB4 ((e+2)&7)*2

   So the target hoists `(s16)e' and `((e + 2) & 7) * 2' OUT OF EACH LOOP as
   invariants and SPILLS BOTH, even though both are used only inside the
   loop's terminating arm.  This body had the first loop's five and none of
   the second loop's six.  Region 27 is therefore not a scheduling question
   and not an arithmetic one; the `nop -8' FOLLOWS the missing loads, and the
   target reloads `p1' from 0x78($sp) three times in the `ha' arm alone, each
   with its own load-shadow nop.

   GIVING THOSE INVARIANTS THEIR OWN NAMES IS NEGATIVE AS A GROUP (each cell
   rewrites all four uses in a loop at once; the single uses are unmeasured):

       `eb = e' in loop 2 only                       1292 / 567
       `eb' and `eb2 = (e + 2) & 7' in loop 2        1292 / 577
       `ea' in loop 1 and `eb' in loop 2             1294 / 688
       all four names                                1290 / 655

   ## HOW THE WORD GAP WAS FOUND -- METHOD FIRST, IT IS THE TRANSFERABLE PART

   USE A DECODED OPCODE HISTOGRAM BRACKETED PER `jal' REGION, and when a
   region is named, DUMP THAT REGION SIDE BY SIDE.  The histogram localises;
   only the side-by-side says which load or store is missing, and here it is
   what re-diagnosed the `lhu +11' cluster (`d', not a struct) and named
   regions 30/32 ($s6, not an arithmetic fault).  `.agentwork/ac4cb/reg.py'
   does both.  AND A HISTOGRAM DOES NOT SEE ADDRESSING AT ALL -- run the
   census too: the whole-body histogram reads `lui +5 / addiu -2', which hides
   an 8-word fault against an 8-word fault.

   DO NOT CLASSIFY A GAP FROM aligndiff's CANDIDATE-ONLY (`+') ROW LIST.
   Measured on this park's own +35 baseline, that list is misleading three
   ways at once: it RANKED THE ANSWER TWELFTH OF NINETEEN; it INFLATED `nop'
   2.5x (15 against a true decoded +6, because a candidate `nop' paired
   against a target `addiu' is an `X' row, not a `+' row); and it SPLIT THE
   objdump ALIASES (`li', `move' are separate entries there and do not exist
   in the decoded histogram, where they are `addiu' and `addu').

   AND PRINT EVERY REGION, INCLUDING THE LENGTH-NEUTRAL ONES.  An earlier
   `an.py' skipped any region whose two sides were the same LENGTH, which
   silently asserts such a region is clean.  It is not: REGION 2 IS A ZERO-NET
   SWAP (`addu-2 nop+2 andi+1 sh-1') and the old script printed nothing for
   it.  ALSO: `ovlverify''s masked word count is NOT the residue on this body
   -- it reads 1230 "differing" against aligndiff's honest 546, because it
   compares word N against word N and a transposition misses twice.  Size the
   residue with `aligndiff'.

   ## THE +38 (REALLY +35) WORD GAP IS CLOSED.  WHAT CLOSED IT

   The park was once recorded at 1326 words / 716 rows.  That figure no longer
   reproduces, benignly: siblings have since landed func_lo16_8001C06C and
   func_lo16_8001C5E4 in `csrc/ovl_dng_lo16.c' with their own prototypes, so
   `parksplice' now drops this park's copies.  The pristine baseline was 1323
   words / 688 rows, i.e. +35, not +38.

   THE WHOLE GAP WAS FOUR SPURIOUS `div's: the park recomputed
   `r2 / *(s32 *)D_8001F660' and `r2 % *(s32 *)D_8001F660' INSIDE each loop as
   an argument of func_800A07D0, which is a second `div' per loop and cannot
   be hoisted -- the divisor is a memory read and the loop contains calls.

   THE SPELLING THAT LANDS THE WORD COUNT, all three parts load-bearing --
   the first two alone measure 1277, ELEVEN WORDS SHORT.  tx and ty take the
   RAW quotient and remainder, with NO `(s16)' on the assignment, and every
   USE carries the cast:

       tx = r2 % *(s32 *)D_8001F660;
       ty = r2 / *(s32 *)D_8001F660;
       ...
       if (cx == (s16)tx && cy == (s16)ty)   /  if (cx == (s16)tx)
       else if (cy == (s16)ty)
       func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty)
       func_800A07D0u((s16)cx, (s16)cy, (s16)tx, cy)

   MEASURED, in order, on the standalone:

       park as recorded (prototypes dropped)                1323 / 688
       args changed to bare `ty' / `tx'                     1277 / 684  (-46, 11 SHORT)
       args `(s16)ty' / `(s16)tx', tx/ty STILL cast         1277 / 684  (NO CHANGE AT ALL)
       tx/ty UNCAST plus `(s16)' at all five use sites      1288 / 592  WORD-EXACT

   WHY THE THIRD ROW IS A NO-OP, AND IT IS THE WHOLE LEVER: with
   `tx = (s16)(r2 % N)' the pseudo is known sign-extended (combine's
   num_sign_bit_copies), so a later `(s16)tx' FOLDS TO NOTHING -- byte
   identical, not a "same score different stream" case.  Assign the RAW
   quotient and remainder and the cast becomes real.  The signature to look
   for elsewhere: **a bare `sra $x, $y, 16' with no `sll' in front of it,
   whose source came from a stack `lw', is a cast whose shift was hoisted --
   and it can only exist if the variable is NOT already sign-extended at its
   definition.**  An agent who "simplifies" tx/ty back to `(s16)(...)' puts 11
   words back and will see NO change from re-adding the casts at the uses.

   ## WHERE THE ROWS WERE ON THE 570 BODY -- DECODED PER-JAL-REGION

   32 `jal's on both sides, so the call structure is right and the faults are
   local.  THIS TABLE IS FROM THE 570 BODY.  IT HAS NOT BEEN RETAKEN ON 546,
   AND THE 546 BODY CARRIES SIX MORE DEVICES -- re-run
   `.agentwork/ac4cb/reg.py' before acting on any row of it.
   Whole-body decoded histogram at 570 (candidate minus target):

       lhu +11   lui +5   sra +2   srl +1
       sw  -6    nop -3   addiu -2   lh -2   sh -2   lw -2   addu -1   bltz -1

   Regions with any fault (`@' is the candidate word index; the 12 regions not
   listed were CLEAN, both in length and in histogram):

       region  0  @0     +4 : sw+3 addu-1 lhu+1 sh+1
       region  1  @42    +1 : lw+2 andi-1
       region  2  @49    +0 : addu-2 nop+2 andi+1 sh-1   <-- SWAP, nets zero
       region  3  @68    +2 : lw+1 nop+1
       region  5  @88    +4 : lw+4 addu+1 sw-1
       region  9  @343   -2 : lw-1 nop-1
       region 10  @372   -2 : addiu-1 lh-1 lhu+1 lw+1 sh-1 sw-1
       region 11  @435   +1 : addu+1 lhu+1 sw-1
       region 13  @469   +2 : lhu+1 nop+1      <-- `d' reload
       region 14  @489   +2 : lhu+1 nop+1      <-- `d' reload
       region 17  @583   +2 : lhu+1 nop+1      <-- `d' reload
       region 18  @603   -2 : lw-2 addiu-1 lui+1 nop+1 sh-1
       region 22  @713   -1 : lw-2 nop+1
       region 26  @818   +3 : nop+2 lhu+1      <-- `d' reload
       region 27  @839  -13 : nop-8 sw-6 addiu-3 lhu+3 lui+2 addu+1 andi-1 sll-1
       region 28  @1089  +1 : addiu+1 andi+1 lw-1
       region 29  @1138  -3 : addu-1 bltz-1 nop-1 sll-1 srl+1
       region 30  @1174  +1 : addiu+1 lui+1 sll-1   <-- &D_8006CCD8 not in $s6
       region 31  @1222  -2 : lw-4 nop-3 sll+3 sra+2
       region 32  @1256  +2 : addiu+1 lh-1 lhu+1 lui+1  <-- same

   WORTH NOTING FOR THE NEXT VISIT: all of the 35 rows closed today came from
   devices in the THIRD and FOURTH cell blocks and the second loop's
   preheader -- regions this table showed as a run of small `lhu+1 nop+1'
   faults.  REGION 27 AT -13 WAS AND REMAINS THE LARGEST SINGLE FAULT AND
   NOTHING HAS MOVED IT.

   THE FIRST STRUCTURAL FAULT IS THE PROLOGUE, AND IT IS AN ALLOCATION
   RESIDUE.  The target moves parameters into callee-saved registers --
   `addu $s2, $a0, $zero' is its THIRD word -- and uses `$fp' ($s8) as a
   general register holding `p2' (`lhu $v1, 0x2($fp)').  A parameter set
   exactly once carries a REG_EQUIV and `update_equiv_regs' DOUBLES its
   reg_live_length, so it prices at half its real live length and loses its
   callee-saved register -- which is why the `e++/--' pairs are the most
   valuable cancelled pairs here, and that lever is landed twice in this very
   unit at `csrc/ovl_dng_lo16.c' lines 3306 (`bh++/--') and 3314 (`xs++/--').
   REMEMBER `$fp' IS `$s8': objdump prints `s8' where the splat listing prints
   `$fp', and the two aligndiff columns disagree about the name.

   ## STILL-VALID PROTOTYPE WORK (from the 2026-11-25 header)

     RETURN TYPES.  func_lo16_8001C06C and func_lo16_8001C5E4 both END with
     `sll $v0, $s6, 16' / `sra $v0, $v0, 16', so both were compiled with an
     `s16' return type.  But func_lo16_8001AC4C does `sll $v0, $v0, 16' then
     `bltz' after its 8001C5E4 call, which tests the sign of the LOW 16 BITS
     -- gcc emits that only when the declaration it compiled against is WIDER
     than `s16'.  The unit now declares `s32 func_lo16_8001C5E4(...)' and
     `s16 func_lo16_8001C06C(...)', exactly that reading, so NO alias is
     required and none is used.

     func_lo16_8001C06C NEEDS NO ALIAS AT ALL (agent h181, from the
     listings).  It has exactly FOUR call sites, all inside this function (at
     0x8001AF90, 0x8001B048, 0x8001B0C8, 0x8001B17C), and at none of them is
     $v0 READ after the jal or its delay slot.  The arity agrees at every
     site: four register arguments plus one stack argument at 0x10($sp).

     PARAMETERS.  Both callees read $a0 with a SIGNED/UNSIGNED MIX at distinct
     offsets -- `lh 0x0($a0)', `lhu 0x2($a0)', `lhu 0x6($a0)' -- the
     usage-witness for a struct with differently-signed fields, so
     UnkDngLo16Walk IS witnessed.  The landed siblings spell those parameters
     `s16 *', which parksplice prefers; that costs nothing at the call and
     this body passes `&a'/`&b' unchanged.

     func_800A07D0's three identifiers collapse to ONE alias; this body uses
     `u32 func_800A07D0u(s32, s32, s32, s32) __asm__("func_800A07D0")', so the
     `>> 9' is logical (`srl'), which is what the target has at 0x8001B200.

   ===================================================================
   2026-12-02 -- loop.c NEVER SCANNED LOOP 2. 592 -> 454 ON ONE `break'
   ===================================================================

   THE SIX MISSING SPILL SLOTS WERE NEVER A PRIORITY PROBLEM.  `-dL' on the
   old body opens with `Loop at 2764 ignored due to multiple entry points.',
   and insn 2764 is loop 2's NOTE_INSN_LOOP_BEG.  Loop 2 is the only real
   loop in this function that `scan_loop' never runs on, so NONE of the six
   invariants the target hoists into its preheader is hoisted -- and FOUR OF
   THE SIX ARE NOT GLOBAL ALLOCNOS AT ALL.  They are block-local pseudos
   inside loop 2, recomputed per iteration (the narrowed copy appears at
   three separate sites, because cse cannot fold across the loop's basic
   blocks).  `global_alloc' never sees them, so no reference count, cast,
   width, cancelled pair, declaration order or statement position could ever
   have made them spill.

   WHY THE LOOP IS INVALID, rebuilt from the `.cse' dump: loop 2 is a
   `while (1)' whose only exits were `return', and it is the LAST thing in
   the function.  So its back edge and barrier are followed by the function's
   COMMON RETURN LABEL, which lands between them and loop 2's
   NOTE_INSN_LOOP_END.  `uid_loop_num' therefore puts the epilogue label
   INSIDE loop 2, every earlier `return' is a jump from outside into it, and
   `mark_loop_jump' (loop.c:2694-2710) sets `loop_invalid'.  The unique
   invalidating edge is the unconditional jump of the `cnt' early return.
   Loop 1 is unaffected because it ends in a `break' with real code after it.

   THE FIX IS PURE C AND SEMANTICS-IDENTICAL: loop 2's terminating arm says
   `break', and `return 0' goes after the loop.  Nothing sits between the
   break target and that return, and the four `return 1' sites are untouched.
   The dump then reads `Loop from 2685 to 3375: 256 real insns' with four
   insns `moved to' the preheader, region 27's `sw' goes -5 to ZERO, twelve
   previously faulty regions go CLEAN, and THE FRAME BECOMES 0xE0 -- the
   target's own size, against 0xC8 before.

       clean 592 reference body                     1288 / 592
       clean + BRK alone, no devices                1288 / 454
       BRK + I + TX + NY + EY + D1   <-- LIVE       1288 / 400

   BRK DOES NOT STACK ON THE OLD BODY -- applied to the 496 cell as-is it is
   1293/559, five words long and 63 rows worse.  It moves the allocation, so
   the whole device set has to be re-chosen, and it was: a 2048-cell lattice
   over eleven atoms with BRK forced, COVERAGE 2048 of 2048, 0 MISSING,
   canary every 16.  Relative to the old body this REMOVES the narrowed
   preheader copy, the grid pointer, the `if (bx)' arm, PE0, POX1, PDY, PE2
   and D2, and ADDS BRK.  Two atoms that mattered before are now exactly
   inert (POX1, R1), and the narrowed preheader copy is +144 ROWS here
   because with loop 2 valid `loop.c' hoists the narrowing itself.

   A 397-row word-exact cell EXISTS and is NOT TAKEN: it needs the narrowed
   `bx', which is the reverted unsafe change (one of its live ranges feeds an
   un-truncated 32-bit grid index that can be -1, and the narrow width turns
   that into a write some 393K bytes past an array).  All 64 subsets of the
   remaining atoms were checked for another legal three-word partner and none
   is word-exact, so 400 is the best LEGAL cell found.

   THE NEXT FAULT IS LOCALISED AND IT IS THE SPILL REGISTER, ONE OFF.  The
   target has NOTHING allocated to $t2 -- all 157 of its $t2 are reloads.  In
   this body a 0-call quantity holds $t2, so `order_regs_for_reload'
   (reload1.c:3925) passes it and spills into $t3: `Spilling reg 11' here
   against `Spilling reg 12' on the old body, and 134 of the 400 rows name
   $t3 in the candidate where 132 name $t2 in the target, 97 mentioning both.
   No ordering lever can block it -- that quantity's only higher-priority
   conflictor crosses 8 calls and can hold only callee-saved registers, so by
   global.c:1197-1201 no conflictor can take $t2.  Three doors measured and
   all negative: moving the pair above the first cell block 1291/580, above
   the direction computation 1304/629, and DELETING the name and inlining the
   expression 1288/422 -- which still prints `Spilling reg 11', because cse
   rematerialises the expression into a fresh 0-call quantity that takes $t2
   again.  IT IS THE CARRIER, NOT THE NAME.  If $t2 is vacated, ~130 rows are
   reachable in one step.

   TWO CLAIMS IN THIS HEADER ARE RETIRED BY THE ABOVE: that region 27 needs
   `six more competing high-priority quantities live across the second loop's
   calls' was right about the destination and wrong about the route, and that
   `to lose their registers their live lengths would have to roughly TRIPLE'
   is simply inapplicable -- four of the six have no live length in
   `global_alloc' at all.

   SWEEP STATE: widthsweep, stmtsweep, partsweep, refsweep and devsweep have
   NEVER been run on a BRK body, and nor has the permuter.  Every sweep
   result recorded above was taken on a body whose loop 2 was invalid, so
   each of those negatives is scoped to a non-hoisted loop 2 and none of them
   transfers.


   ===================================================================
   2026-12-02b -- THREE RESULTS FROM THE RETIRED LINEAGE THAT STILL HOLD
   ===================================================================

   The 506 -> 492 lineage was measured on the body whose loop 2 was invalid,
   so its finds are retired.  Three of its results are NOT about that
   allocation and carry forward.

   (a) THE NESTING ORDER OF DUPLICATED ARMS IS A SIX-WORD DECISION, AND
   devsweep CANNOT SEE IT.  All 16 ordered cells over three conditions,
   COVERAGE 16/16 with a canary between every one:

       no arm             1288/508      ox2 > h0           1288/493
       h0 alone           1288/496      ox2 > h0 > cnt     1288/492
       cnt alone          1288/496      ox2 > cnt > h0     1288/492
       ox2 alone          1288/494      h0 > cnt > ox2     1287/507
                                        h0 > ox2 > cnt     1282/552
                                        cnt > ox2 > h0     1282/552

   One condition must be OUTERMOST or the body loses SIX WORDS and sixty
   rows, and the inner two commute exactly.  **devsweep nests greedily and
   never permutes an existing nest**, so this axis is unsearched by
   construction on every park devsweep has ever run on -- not just this one.
   If an arm nest is re-added to the current body, permute it by hand.

   (b) THE TARGET-SIDE READING OF REGION 27, which is a fact about the ROM
   and so survives the retirement -- and it corroborates the loop-2 cause.
   The target carries TWO narrowed pseudos per name across loop 2: 0xA0 holds
   the finished narrowed value and is RELOADED at both compares (0x8001BC54,
   0x8001BF98), while 0xA4 holds the shifted form and the call argument
   re-narrows it with a bare `sra' off that stack load (0x8001BFE8, and
   0xAC/0x8001BFB8 for the sibling).  The old candidate had neither -- it
   spilled the RAW value and did the shift/narrow inside the loop, which is
   also region 31's `sll+3 lw-2 sra+2' and region 28's missing 0xB4.  The
   `tyc' find of that lineage was buying ONE of those hoists by hand in C,
   which is exactly why it measures +144 ROWS once `break' makes loop.c hoist
   them for real.

   (c) CONCURRENT MEASUREMENT DID NOT DROP A CANDIDATE, INSTRUMENTED RATHER
   THAN ASSUMED.  With four other agents' sweeps running throughout, one
   identical known-answer cell was measured every 55 seconds from outside the
   sweep, logged individually, in its own directory and AZURE_SCRATCH: **93
   measurements, 0 anomalies**, spanning a 43-minute refsweep, a 27-minute
   devsweep and every lattice, with every lattice also carrying its own
   interleaved canary.  So the ~6 percent silent-drop warning did not
   reproduce under five concurrent sweeps with per-process mkdtemp
   intermediates.  Read it as evidence about the measurement harness under
   load, not as a proof that no cell among thousands was dropped -- the
   sample is one cell repeated, not the sweep space.

   STILL OPEN AND BODY-INDEPENDENT ENOUGH TO RE-AIM AT THE CURRENT BODY: the
   relocation census was not retaken, and `D_8006CCD8' at +5 HI / +3 LO is
   still the live addressing fault.  The `bd' SINGLE-SITE placements remain
   unmeasured -- the group cells are all negative, but the sibling result on
   `g' (eleven placements inert, one a find) shows a rejected GROUP is not
   evidence about its PARTS.

      SWEEP STATE, 2026-12-02, ALL FIVE ON THE 306 BODY AND ALL NEGATIVE, each
   printing `standalone agrees' and `base 306 rows, 1288/1288' first:
       devsweep    3 devices already present, 159 statements / 38 names
                   -> 6201 candidates per round -- no wrapper helps
       refsweep    38 names / 10360 insertion points -- no cancelled pair helps
       widthsweep  no width change helps, and it SKIPPED the address-taken
                   names (h1, cy and eight others) rather than proposing the
                   unsafe narrowing it used to return
       stmtsweep   7 movable assignments -- no safe move helps
       partsweep   3 same-expression groups -- no partition helps

   BUT READ refsweep's NEGATIVE NARROWLY.  It accepts only word-exact SINGLE
   insertions, and the 306 -> 300 pair is -1 word plus +1 word, so its 10360
   points could never see it -- the pair was found by hand WHILE that refsweep
   was running on this very body.  A two-sided sweep (record words AND rows for
   every cell, then pair a +1-word row-winner with a -1-word cell) is what
   closes the axis, and on the 300 body that is 2109 cells with exactly ONE
   -1-word cell.  So the cancelled-pair axis is closed at 300 and refsweep's
   figure above is the weaker statement.

   THE BODY IS WORD-EXACT BY COMPENSATION, +15 AGAINST -15:
       long   r0 +1  r5 +2  r12 +3  r14 +1  r16 +3  r22 +1  r26 +3  r32 +1
       short  r18 -4  r27 -7  r28 -1  r29 -1  r30 -1  r31 -1
   which is the frame for the next visit: the named grid-pointer axis ADDS
   words in region 27, where the candidate is SHORT, so its word-payer has to
   REMOVE words from one of the LONG regions -- and r12 and r16 are long partly
   because of this park's own DP0/DP1 devices.

   ===================================================================
   2026-12-02c -- 300 -> 283, AND A 276 CELL MEASURED AND NOT TAKEN
   ===================================================================

   DECLARATION ORDER IS 14 ROWS, WORD-EXACT, PURE C, AND NO TOOL IN
   tools/decomp PERMUTES DECLARATIONS.  Two relocations, both to immediately
   after `s32 ey', are 300 -> 292 -> 286.  Mechanism: `alter_reg' assigns
   stack slots walking the pseudos in order, and `allocno_compare'
   (global.c:587) breaks a tie on the allocno INDEX -- which is the order the
   pseudos are created, i.e. the declaration list.  The brief's only entry on
   this axis is the caution to check there IS a spill first; this body has
   ELEVEN spill slots.  Swept to a FIXED POINT over all 1260 single
   relocations AND all 630 transpositions, then re-swept to a fixed point
   after every structural change since -- three times, 1890 to 2109 cells
   each, COVERAGE complete.  The axis has never been searched on any park in
   this project.

   A do-while(0) NEST'S DEPTH IS THE DEVICE, IT IS NON-MONOTONE, AND DEPTH 1
   CAN BE A REGRESSION.  I briefed "depth is not the device" from an earlier
   cell and that does not transfer.  Measured on their own bases:
       DWHS   depth 1  288  (TWO ROWS WORSE THAN NO DEVICE)
              depth 2  285  <- taken      depth 3/4  285  (saturates)
       DWT    depth 1  284  (inert)
              depth 2  283  <- taken, A STRICT PEAK
              depth 3/4  286  (THREE ROWS WORSE THAN NO DEVICE)
   The first wrapper costs rows and the second pays, so **no single-wrapper
   sweep can find either and devsweep's greedy nesting cannot reach them.**
   Do not simplify either to one wrapper and do not deepen them.

   THE RELOCATION CENSUS IS NOW EXACT ON ALL SIX SYMBOLS (4/4, 8/8, 18/14,
   8/8, 9/9, 6/8 on the 300, 286, 284 and 283 bodies), so the old entry
   "`D_8006CCD8' at +5 HI / +3 LO is the live addressing fault" and the whole
   open single-site addressing axis are STRUCK.  What replaces them: the
   candidate reaches `D_8008333C' in the two-word folded form where the
   target uses 8 x `lui/addiu/lh', which no census and no opcode histogram
   can see, and which is the other half of region 27's gap.
   CORRECTED 2026-12-02e: THE COUNT ON THIS LINE USED TO SAY "1 x addiu-base
   plus 7 x folded, seven words short" AND BOTH NUMBERS WERE WRONG.  All
   eight are folded and the gap is EIGHT words -- see the 2026-12-02e
   section for the tool fault that produced the seven.

   THE DPd PAIRS ARE WORD-REMOVERS, NOT A PAYABLE EXCESS, so the lever I
   briefed -- "regions 12 and 16 are long partly because of DP0/DP1, earn
   their rows another way" -- is STRUCK.  15-of-15 subsets: pair 0 is -1 word
   / 0 rows, pair 1 is +1 / -6, each DPd is -2 / -5, both DPd -4 / -10.  Those
   regions are +3 because the pair materialises a spilled halfword parameter,
   but REMOVING one ADDS a word overall.  There is no local excess to recover,
   and the pairs are at a local optimum in both position and name (35 other
   positions and 32 other names all read 1287/306, the same as deleting).

   A 1288/276 CELL EXISTS AND IS REJECTED ON SHAPE, NOT ON ROWS.  Two grid
   pointers plus a device: `lui' 52 against the target's 53, the
   `D_8008333C' census 6/6 against 8/8, addressing shape 3 x 3-word plus
   3 x 2-word against the target's 8 x 3-word, region 27 at -10 and the frame
   at +18/-18.  **Its seven rows are bought by DELETING two address
   materialisations the target HAS**, so they are a debt -- four words to add
   back and four to find elsewhere before it could reach zero.  This body is
   seven rows worse and carries no debt.  Bodies kept at
   .agentwork/ac4cpay/{d276,b276,d280}.c so nobody re-finds the cell and
   takes it.

   AND THE MECHANISM THAT CELL EXPOSED IS WORTH MORE THAN THE CELL: THE GRID
   POINTER'S WORD DELTA IS A FUNCTION OF THE ASSIGNMENT ANCHOR, NOT OF THE
   SITE COUNT.  The same four sites read 1286/289 assigned before one
   statement and 1296/254 assigned before another -- two words short and
   eight words long for IDENTICAL sites -- because a pointer whose range dies
   inside region 27 wins a hard register and is materialised once, while one
   spanning the call chain is rematerialised.  So the pointer never needed a
   word-payer; it needed a placement, and every placement that earns rows does
   so by removing materialisations the target has.  That is why the
   word-payer search could not succeed.

   ===================================================================
   2026-12-02f -- 266 -> 263 ON THE POINTER NAME COUNT, THEN 263 -> 250 ON
   `DIRSPLIT'.  BOTH WERE AXES THIS PARK HAD ALREADY CLOSED
   ===================================================================

   NEITHER FIND IS A NEW MECHANISM.  Both are cells this park measured and
   wrote off, on bodies whose allocation has since moved.  That is the
   brief's standing rule -- a park's table is valid only for the body it was
   measured on -- and it paid twice in one visit, in the same direction both
   times.

   ## (1) THE NAME COUNT IS A WORD LEVER, NOT A FLAT AXIS

   The header recorded "THE NAME COUNT IS FLAT TOO -- 8 names, 5, 4, 2 as
   4+4, 6+2 or 7+1 all read 1298 / 251, and only the single shared name reads
   1299 / 250".  Read for ROWS that is "flat, and shared is one better".
   Read for WORDS it says ONE LOCAL PER CONVERTED SITE IS A WORD CHEAPER,
   and a word is what every site conversion needs.  It is -1 word / +1 row at
   every subset size:

       sites        one shared name     one name per site
       g1+g7        1289 / 262          1288 / 263   <-- word-exact
       g1+g7+g8     1290 / 259          1289 / 260
       g1+g5+g7     1291 / 256          1290 / 257
       g1..g8       1299 / 250          1298 / 251

   PARTITION AND ANCHOR ARE BOTH FLAT INSIDE THE REGIME.  On three sites,
   three names and all three two-name groupings read 1289 / 260 and only the
   fully shared name reads 1290 / 259, so the lever is "not shared", not
   "how many".  The first-block anchor is flat over `p1 = ...', `cnt = 0;'
   and `p2 = ...' (all 9 two-pointer and all 16 three-pointer combinations),
   and an anchor BELOW `func_800A6D60(1);' is +2 words and +6 to +8 rows --
   the park's "only a first-block anchor survives cse" boundary measured
   from the other side.

   AND THE TWELVE-OCCURRENCE GRANULARITY IS CLOSED BY THE CENSUS.  Each of
   the four two-occurrence groups can have ONE of its two `((UnkDngLo16Grid
   *)D_8008333C)' rewritten and the other left as the cast.  All eight such
   half-groups read HI 9 and 54 `lui' against the target's 8 and 53 -- the
   pointer gets its own materialisation AND the surviving cast keeps one --
   so they are rejected on the census before rows are looked at (1290 /
   276..382 for the record).  The eight cse-groups are the only granularity
   that holds HI 8.

   ## (2) `DIRSPLIT': +0 WORDS AND -13 ROWS, AND THE PARK HAD IT AT +9

   `.agentwork/ac4cc/p3.py' measured `dir' split per loop on the 546 body as
   `DIR 1288 / 555', nine rows worse than that body, and the header drew the
   conclusion "the lever is NOT `split every two-set name'; it is these two
   names specifically, which are exactly the ones whose derived invariants
   the target hoists and spills".  On this body the same change is

       1288 / 263  ->  1288 / 250     +0 words, -13 rows

   census, shape and `lui' count byte-identical.  Four allocation moves
   happened between the two measurements (tx2/ty2, the `g' site, the
   cross-value merge, the addressing shape), and that is the whole
   explanation.  It composes with the site lattice uniformly: every cell of
   the 1022-cell lattice is 13 rows better with `DIRSPLIT' than without.

   THE REST OF THAT AXIS IS NOW SWEPT AND IT IS NEGATIVE.  All 31 top-level
   assignment split points of all 34 locals on the 250 body, COVERAGE 31 of
   31, 0 MISSING, canary every 32: `cx'/`cy' at the loop-1 preheader is -3
   words / +25 rows, `i' is exactly inert, a THIRD `dir' range cut at loop
   1's `dir = a.unk_06;' is -6 words / +29 rows, `cxy' together is +13 rows,
   and everything else is 0 words and 0 to +38 rows.  Only the split at the
   SECOND `dir = d;' pays.

   ## THE SITE LATTICE IS CLOSED IN BOTH NAME REGIMES AND ON BOTH BODIES

   Three full lattices, all serial, canary every 128, every one of them
   complete:

       255 subsets x shared     x DP4 x DP3, no split    1024 of 1024, 0 MISSING
       255 subsets x per-site   x DP4 x DP3, no split    1020 of 1020, 0 MISSING
       255 subsets x both names x DP3, DP4 in, DIRSPLIT  1022 of 1022, 0 MISSING

   NO WORD-EXACT CELL IS BELOW 263 WITHOUT `DIRSPLIT' OR BELOW 250 WITH IT.
   *** STALE AS A ROW TABLE AS OF 2026-12-02g: THE ALLOCATION HAS MOVED AND
   *** EVERY ROW FIGURE BELOW IS 53 TO 54 ROWS HIGH.  The body is 1288 / 196
   *** now, not 1288 / 250, and the 1287 entry reads 202 rather than 256.
   *** WHAT STILL HOLDS is the SITE SET at each word count and the SHAPE of
   *** the frontier -- its slope is still about three rows per word -- because
   *** the 2026-12-02g atoms compose with the site axis rather than replacing
   *** it.  RE-MEASURE THE CELL, do not read a row off this table. ***

   The gap-to-prize frontier on the `DIRSPLIT' body -- best rows at each word
   count, DP4 in -- is

       words  rows  sites                  regime
       1287   256   g1+g7                  per-site, DP3 OUT
       1288   250   g1+g7                  per-site   <-- THE BODY AS OF `f'
       1289   247   g1+g7+g8               per-site
       1290   244   g1+g5+g7               per-site
       1291   241   g1+g5+g7+g8            per-site
       1292   239   g1+g6+g7+g8            per-site
       1293   236   g1+g5+g6+g7            per-site
       1294   233   g1+g5+g6+g7+g8         per-site
       1295   231   g1+g2+g5+g6+g7+g8      per-site
       1296   230   g1+g2+g5+g6+g7+g8      shared
       1298   237   all eight              shared  (THE FULL TARGET SHAPE)

   TWO EARLIER CLAIMS DIE IN THAT TABLE.  The full eight-site target shape
   is TEN words long, not eleven, and at 237 rows it is SIX ROWS WORSE than
   the six-site cell at 1295 / 231 -- `g3' and `g4' cost a word each and pay
   nothing, so "the full target shape" was never the prize and the eleven-word
   bill was a bill for the wrong cell.  And the frontier's slope is almost
   exactly THREE ROWS PER WORD, which is the price any word-remover has to
   beat.

   ## THE WORD-REMOVERS ARE PRICED AND NONE OF THEM BEATS THREE ROWS

       remover                                  words  rows (on 1289 / 247-class)
       `DP4' family (`d' pairs, 5 positions)    -1     already IN, one word once
       `DP3' removal                            -1     +6
       a cancelled pair on ANY of ox1, oy1,
         ox2, oy2, dx, dy, h0, h1, hs at the
         last three statements of either loop   -1     +5
       cross-value merge `t' <- `ny'            -1     +3  BUT ILLEGAL: `ny' is
                                                        read after `t' is written
                                                        (`if (hb < ny)', `h1 =
                                                        ny << 16')
       `e' cancelled pair, 100+ positions       -1..-3 +170 to +190
       `KB2' removal                            -2     +151

   The cheapest LEGAL one is +5 against a frontier that pays 3, so every
   two-site-or-more cell stays out of reach.  SWEPT TWICE, on both
   one-word-long bodies, 37 names x 162 statement positions each:

       on 1289 / 260 (no split)  COVERAGE 5846 of 5994, 148 MISSING,
                                 canary 1289 / 260 every 128, final OK
                                 best word-short 1288 / 265
       on 1289 / 247 (DIRSPLIT)  COVERAGE 5846 of 5994, 148 MISSING,
                                 canary 1289 / 247 every 128, final OK
                                 best word-short 1288 / 252

   Each MISSING cell is an insertion that does not compile, so no candidate
   is hidden by one.  NOT ONE word-neutral cell in either sweep has fewer
   rows than its base -- the cancelled-pair axis holds no row find at all on
   these bodies, only the +5 word-removers.  The merge axis: all 384 ordered
   same-type pairs on the 250 body, COVERAGE 384 of 384, 0 MISSING -- no
   word-exact cell improves on it and its only -1-word cell at a tolerable
   row cost is the illegal one above.

   ## THREE CLOSED AXES RE-CLOSED ON THE 250 BODY, AND ONE PROHIBITED CELL

   * DECLARATION SLOTS ARE STILL A FIXED POINT.  All 1332 single relocations
     of all 37 declarations, COVERAGE 1332 of 1332, 0 MISSING, canary every
     128, final canary OK.  The only word-short cells are the `a'/`b'/`cc'
     AGGREGATE reorders at 1277 with 547 to 682 rows, exactly as the header
     records.  Nothing is word-exact below 250.
   * ALL 44 SINGLE `(u16)' CAST DROPS: 43 exactly inert, one (+1 row) on
     `cx = p1->unk_00 + (u16)ox1;'.  COVERAGE 44 of 44.
   * THE DEVICE MARGINALS ARE UNCHANGED IN SIGN.  Removed one at a time from
     the 250 body: DP3 -1 word / +6 rows, DP4 +1 / +0, DPd +2 / +5, NYARM
     +0 / +102, RHB +0 / +1, DWT +0 / +1, DWHS +0 / +4, H0P +0 / +1, KB2
     -2 / +151, `s16 i' -> `s32 i' +0 / +28.  No kept device has turned into
     a cost.
   * A PROHIBITED CELL IS LIVE AGAIN AND IS NOT TAKEN: `s32 h1' -> `s16 h1'
     (or `u16') reads 1288 / 249, word-exact and one row better.  `&h1' is
     passed as the `s32 *' accumulator of `func_lo16_8001C5E4', whose callee
     does a four-byte read-modify-write and reads `acc+2', so narrowing it
     writes past the object.  THE HEADER'S FIGURE FOR THIS WAS 1288 / 305;
     it is 1288 / 249 now, so the next visit will meet it as an apparent
     one-row win.  IT IS THE SAME PROHIBITION.  All 84 other single width
     changes over the 28 width-changeable declarations are measured and none
     is word-exact below 250.
       AND IT HAS A SECOND, INDEPENDENT BREAK THAT THIS PARK HAD STOPPED
       RECORDING -- recovered from the 2026-12-02 01:51 sweep log, where
       `widthsweep' first proposed it on the 400 body.  `h1 = ha << 16;'
       TRUNCATES TO ZERO IN 16 BITS: the low half of `ha << 16' is all
       zeros, so an `s16 h1' is identically 0 and the fixed-point height
       accumulator loses its whole integer part.  That break needs no
       callee and no aliasing argument -- it is visible in the assignment
       itself -- and EITHER break alone disqualifies the cell.  Record both,
       because the aliasing one is the harder sell to a future visit and the
       truncation one settles it in a line.  `widthsweep' edits declaration
       text only and has no address-taken check and no value-range check;
       this is the exact trap its own docstring warns about, reached from
       the other side.

   ## THE CROSS-TYPE MERGE CROSS IS CLOSED -- AND THE CENSUS GATE PASSES
   ## ILLEGAL CELLS (2026-12-02)

   Closed at 1517 + 211 + 1440 cells on the 250 body.  NO WORD-EXACT CELL
   BELOW 250.  Round 1: every ordered (victim, survivor) pair over 37 locals x
   (37 locals + 5 parameters), 947 of 1517 measured and 570 genuine type errors
   (sampled six and read off the compiler: `aggregate value used where an
   integer was expected', `request for member in something not a structure',
   `invalid type argument of ->').  515 of the 947 are new cross-type coverage;
   the 432 same-type cells reproduce the park's closed 384 as the cross's own
   control.  Round 2, re-run on a legal inert round-1 cell, is a FIXED POINT:
   identical candidate set, no new cell.  Canary (1288,250) every 64.

   THE SHORTLIST IS TWO NAMES, NOT THREE, AND IT SHRANK BY EXACTLY THE NAME THE
   LAST VISIT SPENT.  Only `hb' ($a1, 10 refs, len 22) and `t' ($a0, 11 refs,
   len 12) cross 0 calls while holding a caller-saved register; every other
   allocno that wins a hard register crosses >= 2 calls and is callee-saved.
   `ha' was the third entry on the 283 body and the merge already in this body
   consumed it.  Both shortlist names pay NOTHING: the best cell touching either
   in either role is 1288/251, one row WORSE.

   AND THE ZERO-IS-NOT-A-LIVENESS-FACT CHECK, DONE PROPERLY: `tx', `ty', `i',
   `tx2', `ty2' have NO `Register N used' line at all (per-number grep, count 0
   each), so their 0 is an absent allocno, not a liveness fact.  Separately `g'
   and `g2' DO have `.lreg' lines (2 refs/586 insns, 3 refs/1586 insns) but
   appear in no `.greg' disposition at all: REG_EQUIV, no hard register.  That
   is the addressing-shape mechanism showing up in the allocator -- also not a
   liveness fact.

   *** FOUR CELLS LAND WORD-EXACT BELOW 250 AND ALL FOUR PASS THE CENSUS GATE.
   *** THEY ARE REJECTED PURELY ON SEMANTICS, AND THAT IS THE IMPORTANT PART:
   *** THE CENSUS AND SHAPE TESTS WILL NOT CATCH THEM NEXT TIME.

       cell                merge alone   composed    lui   D_8008333C shape
       h1 > oy1  + g5      1286 / 249    1288 / 243   53   8 HI, 3x3w + 5x2w
       h1 > ox1  + g5      1286 / 250    1288 / 244   53   same class
       h1 > dx   + g5      1286 / 253    1288 / 247   53   same class
       ty2 > r2  + g5+g6   1283 / 261    1288 / 247   53   8 HI, 4x3w + 4x2w

   For comparison the live body is 53 `lui' and 8 HI / 2x3w + 6x2w, and the
   target is 53 `lui' and 8 HI / 8x3w.  So these cells are census-exact on all
   six symbols, read the right `lui' count, AND THEIR SHAPE MOVES TOWARD THE
   TARGET -- census-clean, shape-improving and row-better, all at once.  The
   gate was built to catch a wrong opcode class; it cannot see a wrong program.

   `h1 > oy1' AT 1288/243 IS A SEVEN-ROW FACE OF THE SAME ACCUMULATOR
   PROHIBITION the park already warns about at 1288/249, and it has THREE
   independent breaks:
     1. `h1' is written at body line 289 and `oy1' is read at 293 and 305 --
        read-after-write.
     2. `&h1' is the `s32 *' accumulator of `func_lo16_8001C5E4' at 344 and
        363, so `&oy1' goes in as `s32 *' and the callee's four-byte
        read-modify-write of `acc' and `acc+2' writes two bytes past an `s16'.
     3. `oy1 = ny << 16' truncated to 16 bits is identically 0.
   `h1 > ox1' has the same three (`ox1' read at 291 and 302, after h1's write
   at 289).  `h1 > dx' has the width breaks plus a worse alias: line 344 is
   `func_lo16_8001C5E4(&a, &b, 0, &dx, &dy, &h1, &hs)', so the merge passes ONE
   address as both the `ox' argument and the `acc' argument of a single call.
   `ty2 > r2' is a read-after-write on a parameter (`ty2' written at 310,
   `r2' read at 315).

   EIGHTEEN FREE DECLARATION REMOVALS, all legal, all exactly 1288/250 -- word-
   exact, row-exact, one declaration fewer: `tx' and `ty' each into `k', `w' or
   `dir2'; `tx2' and `ty2' each into `k', `w', `dir', `cnt', `d' or `r1'.
   Screened per pair by reference position: `tx'/`ty' are dead after loop 1
   (last refs 121, 119) and the survivors' first refs (127, 190, 243) are SETS;
   `tx2'/`ty2' are set at 309/310 and the survivors' last references are all
   before that.  Width-safe because every use of all four is already `(s16)',
   which is the same fact as their having no allocno.  They buy nothing and
   round 2 proves they ENABLE nothing, but they are free if the declaration
   list should ever be shorter.

   ONE DEAD END NAMED SO IT IS NOT RE-OPENED: `hb > ny' reads 1247/307, FORTY-
   ONE words short.  Its composed estimate of 184 rows is a fantasy -- the whole
   remaining site axis supplies about nine words and every other payer one or
   two, so nothing on this park can pay 41.  A composed estimate is only worth
   reading when the words exist to pay it.

   ## THE ORDERING AXIS IS CLOSED, AND `find_reg' WAS NEVER CHOOSING
   ## (2026-12-02, on the 400 body, re-based onto 250)

   This closes the whole priority/rank/ordering family for this fault, with a
   proof strictly stronger than the park's earlier one.  The park closed it
   with "no conflictor of `nx' can hold `$t2'".  The real fact is bigger.

   `nx' is pseudo 108: refs 6, live_length 52, CROSSES 0 CALLS, priority 2307,
   allocated `$t2'.  Its `hard_reg_conflicts' name all eight caller-saved
   registers below `$t2', and all 19 of its pseudo conflictors cross at least
   one call and hold a callee-saved register or MEM -- NOT ONE holds a
   caller-saved register.  What actually occupies those eight at 108's turn,
   read off the compiler's own `out.s' across 108's live range:

       $v0  scratch accumulator   block-local; NO global allocno holds $v0
                                  anywhere in this function
       $v1  second scratch        block-local
       $a0  &D_8006CCE8           hoisted table base
       $a1  the constant 0xF      hoisted call argument
       $a2  the constant 0x12     hoisted call argument
       $a3  &D_800EA000           hoisted base
       $t0  &D_8006CCD8           hoisted table base
       $t1  (...D_8008333C)->unk_14   the shift amount

   THREE OF THE EIGHT -- `$a3', `$t0', `$t1' -- ARE AT 108's TURN NOT HELD BY
   ANY HIGHER-PRIORITY ALLOCNO AT ALL.  The global allocnos that end up in them
   rank BELOW 108 and are none of them conflictors of it (117 prio 1190 ->
   `$a3'; 1277 prio 937 -> `$t0'; 1279 prio 405 -> `$t1'; 108 prio 2307).  108
   still cannot have them, because the exclusion is a HARD-REG CONFLICT written
   by `global_conflicts' from hard registers live INSIDE 108's range -- the
   local-alloc quantities and hoisted constants above -- and not a
   `hard_reg_conflicts' bit written from a conflicting allocno at
   global.c:1197-1201.

   SO: NO PRIORITY, RANK, REFERENCE COUNT, CAST, WIDTH OR DECLARATION ORDER CAN
   MOVE A LOCAL-ALLOC QUANTITY OUT OF A REGISTER A GLOBAL ALLOCNO WANTS.  Every
   lever that works by re-ranking allocnos is inapplicable to this fault by
   construction.  That leaves exactly one gate: the binary calls-crossed one at
   global.c:919-923.

   AND THE TARGET'S OWN STREAM SAYS WHICH WAY THAT GATE GOES.  Target word 518
   is `addu $s4, $s2, $v1' -- the target holds `nx' in `$s4', CALLEE-SAVED.  A
   0-call allocno can never reach `$s4': `used1' starts from `fixed_reg_set'
   and the ascending scan would need `$v0'..`$s3' all conflicting, yet the
   target leaves `$t3'-`$t7' COMPLETELY UNUSED, 0 references each.  So in the
   target `nx' is live across a call, which is why nothing is allocated to
   `$t2' there and its 143 `$t2' are reloads.

   Per-register histogram, decoded from the 32-bit word (one count per
   instruction naming the register in rs/rt/rd per format).  Everything not
   shown is within +/-6 on both bodies:

       reg      target   400 body   250 body
       $t2         143          6        136
       $t3           0        134     absent

   THE WHOLE FAULT WAS THE SPILL REGISTER.

   WHY `KB2' -- THE DEVICE ALREADY IN THE BODY -- IS THIS MECHANISM AT A
   CHEAPER SITE.  A duplicated `if (nx)' arm placed in block 2 reads 1294/323
   on the 400 body: 77 rows for SIX WORDS, and `.greg' confirms the mechanism
   (`Spilling reg 11' -> `Spilling reg 10'; 108 becomes refs 7, len 89, XCALL 3,
   prio 1573, hard `$s2'; `$t3' drops to zero).  The landed KB2 arm costs ZERO
   words because jump2 CROSS-JUMPS its two identical arms back into one copy,
   and the block-2 arms are not cross-jumpable.  **When a duplicated arm exists
   only to extend a live range, put it where jump2 can merge it back.**  On the
   250 body the block-2 arm does not stack: 1289/252.

   WHY `nx' WAS UNIQUE AMONG THE 34 NAMES SWEPT AT THE KB2 SITE.  Swapping the
   condition to `ny' reads 1295/449, +7 words and +199 rows.  `ny' is the one
   same-shape name that ALREADY crosses calls here, so its duplicated arm is
   just a reference in a later block and it can never be the carrier.  The
   device is the CALLS-CROSSED BIT ON A 0-CALL QUANTITY -- not the condition,
   not the arm.

   THREE DOORS CLOSED PROPERLY ON THE WAY:
   * A REFERENCE IS NOT ENOUGH; IT MUST SURVIVE TO `flow'.  Exactly inert at
     1288/400: `nx++; nx--;', `nx = nx;', `do { ... } while (nx == 0 && 0);'.
     cse2 runs BEFORE flow (`rtl jump cse loop cse2 bp flow') and folds all
     three, so flow never records the extension.  This is the sharp form of
     "a cancelled pair buys a reference, not a live range".
   * BLOCK-LOCAL IS NOT A WAY TO VACATE A REGISTER.  One name per set does
     remove `nx' from `global_alloc' entirely -- the allocno disappears from
     `;; N regs to allocate' -- and it does not help: `local_alloc''s own
     `find_free_reg' meets the same eight occupied registers in each block and
     puts BOTH new quantities in `$t2', so `Spilling reg 11' is unchanged.
     Site-2 renamed 1288/417, site-1 1288/417, `ny' split 1288/419, both
     1288/423.  It only changes who the ascending scan serves.
   * THE REJECTED PAIR-MOVE, TAKEN APART PER THE SUBSET RULE: all six single
     positions worse (1293/425, 1294/428, 1294/442, 1294/442, 1294/442,
     1293/375).  And a later reference in block 3 is word-neutral at 1288/404
     but does NOT move the spill register -- `nx' still 6 refs in `$t2' --
     because another 0-call quantity of length 30 takes it.  Whack-a-mole.

   32-cell lattice, BRK+NXD2 forced, all subsets of {I,TX,NY,EY,D1}, serial,
   canary every 8: COVERAGE 32 of 32, 0 MISSING, final canary 1288/592.  Best
   1293/320, 1294/323, 1293/324 -- NO WORD-EXACT CELL, so the six-word debt is
   not payable from this park's atom set.  NXD2 on BRK alone is only 1293/448
   (-6 rows) against -77 with the full device set: another changes-that-only-
   pay-together case.

   ## THE NAMED REGISTER LEAD, RE-PRICED -- AND THE PARK'S ORIGINAL CLOSURE
   ## WAS THE CORRECT READING OF THE TARGET, NOT THE "LONG-LIVED LOCAL" ONE

   The 2026-12-02e section reopened "the callee-saved route for the direction
   parameter" on the grounds that region 0's `sw s4,200(sp)' / `sra s4,v0,16'
   shows the target holding the parameter in a callee-saved register for the
   whole function rather than spilling it.  THE FULL STACK-SLOT TRACE SAYS
   THE TARGET DOES BOTH, TO TWO DIFFERENT QUANTITIES, and the one behind the
   `lhu' faults is the SPILLED one.  Every access to either slot, both
   streams, on the all-eight 1299 body:

       target                            candidate
       sh  s3,80(sp)    @00BC  e         sw  v0,136(sp)  @0030  dir
       sh  s2,136(sp)   @00CC  d         sh  s2,80(sp)   @0098  d
       lhu s7,136(sp)   @05FC  d         lw  t2,136(sp)  @0190  dir
       lhu t2,80(sp)    @09B8  e         lw  t2,136(sp)  @0218  dir
       lhu t2,80(sp)    @09D8  e         lhu t2,80(sp)   x7     d
       lhu s7,136(sp)   @0D14  d         sh  s2/s1,80(sp) x3    the `d' pairs
       lhu t2,80(sp)    @0F94  e

   So the target's allocation is {`dir' IN `$s4', `d' SPILLED and reloaded
   TWICE into the callee-saved `$s7', `e' SPILLED and reloaded THREE times
   into `$t2'} and this body's is {`e' IN `$s7', `dir' SPILLED and reloaded
   twice, `d' SPILLED and reloaded SEVEN times into `$t2'}.  Both use nine
   callee-saved registers and both frames are 0xE0.  THE DIFFERENCE IS WHICH
   OF `dir' AND `e' GETS THE REGISTER, plus the class of `d's reload -- and
   the park's older note ("the target's value is a SPILLED local whose reload
   register happens to be callee-saved, which is why one reload serves
   several calls where ours reloads after every call") is exactly right about
   `d'.  The 2026-12-02e reading was right about `dir' and wrong to
   generalise it.

   RE-PRICED ON THE NEW BODIES.  Every C-level route at the parameter
   measured on 1288 / 263 and on 1289 / 260:

       device                                  on 263        on 260
       `DIRSPLIT'                              1288 / 250    1289 / 247  <-- TAKEN
       `s16 dir' -> `s32 dir'                  1284 / 402    1285 / 399
       `s16 dh = d' at the top, 1..6 of the
         six `d / 2' sites rewritten           1288 / 369 .. 1297 / 399
       `s32 dh = d' at the top, same           1285 / 305 .. 1275 / 481
       a cancelled pair on `d' (160 positions) no word-short cell, no row win

   So the ROUTE that pays at the direction parameter is the LIVE-RANGE SPLIT,
   not a narrowed copy and not another cancelled pair: an explicit `dh' copy
   costs 100 to 230 rows at every width and every site count.  What is left
   unreached is `e' losing `$s7' to `dir', and the only cell in this visit
   that does anything like that is the `e' cancelled pair -- -1 to -3 words
   at +170 rows, which is the allocation moving the wrong way.

   ===================================================================
   2026-12-02e -- 276 -> 266 ON ADDRESSING SHAPE, AND THE SHAPE GAP IS
   EIGHT WORDS, NOT SEVEN.  THE TOOL THAT SAID SEVEN WAS MISCOUNTING
   ===================================================================

   FIRST, A CORRECTION THAT CHANGES THE ARITHMETIC THIS PARK HAS BEEN
   WORKING FROM.  `.agentwork/ac4cmg/shape.py' pairs each `%hi' relocation
   with THE NEXT `%lo' RELOCATION IN THE STREAM REGARDLESS OF WHICH SYMBOL
   THAT `%lo' BELONGS TO.  Two symbols materialised in interleaved slots
   therefore cross-attribute.  At the candidate's 0x9d8 a
   `lui %hi(D_8008333C)' is followed two insns later by
   `addiu %lo(D_800EA000)', so that tool booked an `addiu'-base
   materialisation for `D_8008333C' that does not exist, and the park's
   "1 addiu-base plus 7 folded-lh" line was that artefact.  Every `NO-LO'
   entry in the park's shape lines has the same cause.

   `.agentwork/ac4cshape/shape2.py' counts instead the `%lo' relocations PER
   SYMBOL BY THE MNEMONIC THAT CARRIES THEM, which needs no pairing at all:
   an `addiu %lo' is a three-word materialisation (`lui', `addiu', then a
   separate load) and a load carrying `%lo' is a two-word one.  It reads the
   TARGET's shape off the listing with the same code path, so the two sides
   are counted the same way.  On the 276 body:

       symbol        candidate              target
       D_8001F660    4 x folded-lw  (2w)    4 x folded-lw  (2w)   SAME
       D_8006CCD8    8 x addiu-base (3w)    8 x addiu-base (3w)   SAME
       D_8006CCE8   14 x addiu-base (3w)   14 x addiu-base (3w)   SAME
       D_800E2970    9 x addiu-base (3w)    9 x addiu-base (3w)   SAME
       D_800EA000    8 x addiu-base (3w)    8 x addiu-base (3w)   SAME
       D_8008333C    8 x folded-lh  (2w)    8 x addiu-base (3w)   8 WORDS

   SO ADDRESSING IS EXACT ON FIVE OF THE SIX SYMBOLS AND `D_8008333C' IS THE
   WHOLE OF IT, at EIGHT words, not seven.  The eight target sites are
   0x8001B270, B444, B618, B7D0, B97C, B9B0, BA1C, BA4C, every one
   `lui $t2,%hi' / `addiu $t2,$t2,%lo' / `lh $v0,0x14($t2)'.

   ## THE MECHANISM: THE ASSIGNMENT MUST BE IN A DIFFERENT BASIC BLOCK FROM
   ## THE USE.  THE SITE COUNT AND THE NAME COUNT ARE BOTH IRRELEVANT

   A pointer local whose value is the constant reaches the symbol in the
   TARGET's three-word form if and only if cse never gets to propagate the
   constant into the `MEM'.  cse works over extended basic blocks, so an
   assignment ADJACENT to the use is always folded and an assignment in the
   function's first block is never folded.  Once it survives cse,
   `update_equiv_regs' gives the pseudo a `REG_EQUIV' of the `symbol_ref',
   the pseudo gets no hard register, and reload cannot substitute the
   constant into the address because `subst_reg_equivs' builds a bare
   `(plus (symbol_ref) (const_int 20))' which is not `CONSTANT_ADDRESS_P' on
   this target -- so reload RELOADS the base register, which is
   `lui' / `addiu' into its own scratch, and then `lh 0x14' off it.  That is
   the target's shape and the target's `$t2'.

   MEASURED, all eight sites rewritten, census exact and 53 `lui' on every
   row:

       assignment anchor                         words  rows  shape
       (none -- the 276 body)                    1288   276   8 x 2w
       adjacent to each use, 8 names             1290   279   8 x 2w
       adjacent to each use, 1 shared name       1288   283   8 x 2w
       first block, 1 shared name                1299   250   8 x 3w
       first block, 8 separate names             1298   251   8 x 3w
       before `k = (d + 4) & 7;'                 1288   290   1 x 3w

   The last row is the park's old `g' cell re-read with the corrected tool:
   its range dies inside region 27, it wins a hard register and the symbol
   is materialised ONCE.  THE FIRST-BLOCK ANCHOR IS FLAT: `p1 = ...',
   `cnt = 0;', `func_800A6D60(1);' and `dir = d;' all read 1299 / 250, and
   so does every declaration slot for the pointer.  The NAME COUNT is flat
   too -- 8 names, 5, 4, 2 as 4+4, 6+2 or 7+1 all read 1298 / 251, and only
   the single shared name reads 1299 / 250.

   So "one pointer per site" is NOT the lever.  The lever is the assignment
   anchor, exactly as the park's own 1286/289-against-1296/254 finding says,
   and the per-site idea was a wrong prediction from the right mechanism.

   ## THE SITE-BY-SITE SHAPE TABLE, WHICH IS WHAT THE AXIS IS

   Each of the eight cse-groups can be converted on its own.  `g1'..`g4' are
   the four `c1'/`c2' pairs, `g5' and `g6' the two `ny' height arms, `g7'
   and `g8' the two `hb' height arms.  One shared name, first-block anchor,
   census exact and 53 `lui' on every row:

       sites converted      words  rows   shape
       none                 1288   276    8 x 2w
       g1                   1289   266    1 x 3w + 7 x 2w
       g2                   1289   274    1 x 3w + 7 x 2w
       g3                   1289   280    1 x 3w + 7 x 2w
       g4                   1289   280    1 x 3w + 7 x 2w
       g5                   1290   270    1 x 3w + 7 x 2w
       g6                   1291   268    1 x 3w + 7 x 2w
       g7                   1289   272    1 x 3w + 7 x 2w
       g8                   1289   273    1 x 3w + 7 x 2w
       g1+g2                1290   264    2 x 3w + 6 x 2w
       g1..g3               1291   268    3 x 3w + 5 x 2w
       g1..g4               1292   271    4 x 3w + 4 x 2w
       g1..g5               1294   265    5 x 3w + 3 x 2w
       g1..g6               1297   257    6 x 3w + 2 x 2w
       g1..g7               1298   253    7 x 3w + 1 x 2w
       g1..g8               1299   250    8 x 3w   <-- THE TARGET'S SHAPE

   A conversion is +1 word at six of the eight sites, +2 at `g5' and +3 at
   `g6'.  The direction is to ADD materialisations and the rows come with
   them.

   ## WHAT LANDED: 1288 / 266, WORD-EXACT, AND IT NEEDED A ONE-WORD REMOVER

   `g1' converted is 1289 / 266, one word long, so it needs a word back.
   The park's standing word-removers were `DP3' at -1 word and +6 rows and
   `KB2' at -2 words and +161, both too expensive.  A FOURTH CANCELLED PAIR
   IS A FREE ONE: `d++' / `d--' inserted above `cx = p1->unk_00 + (u16)ox1;'
   is -1 WORD AND 0 ROWS on the 276 body (1287 / 276).  Found by sweeping
   one name over all 158 statement positions
   (`.agentwork/ac4cshape/pairsw.py').  The body now carries it as `DP4' and
   the cell is

       g1 converted + `DP4'      1288 words / 266 rows
       census  4/4, 8/8, 18/14, 8/8, 9/9, 6/8 -- exact on all six
       53 `lui' against the target's 53
       shape   1 x 3w + 7 x 2w against the target's 8 x 3w, so the one row
               it moves on this axis moves TOWARD the target

   That last line is the gate the earlier rejected 276 cell failed.  This
   cell does not delete a materialisation the target has -- it ADDS one the
   target has.  Verified on the REAL UNIT from a pristine `parksplice', not
   only on the standalone: "built 1288 words, target 1288 words, 266
   aligned differences", and `ovlverify' reads candidate 1288 words.

   THE POSITION OF `DP4' IS NOT THE DEVICE AND TWO PAIRS DO NOT STACK.
   Five positions in the first block all read 1287 / 276 and every PAIR of
   them also reads 1287 / 276, so the whole family is worth exactly one
   word once.  Doubling it at one position is inert.

   AND THERE IS NO SECOND FREE WORD ON THAT AXIS, which is what a second
   converted site would need.  Twelve names -- `d', `e', `r1', `r2', `cnt',
   `nx', `ey', `hb', `t', `k', `w', `dir', chosen as the SPILLED quantities
   of the `.greg' plus the three caller-saved ones -- over all 160 statement
   positions of the `g1+g2+DP4' body, which is 1289 / 264 and one word long.
   COVERAGE: 1872 of 1920 cells measured, 48 MISSING (each one a cell where
   the insertion does not compile, so no candidate is hidden by it), final
   canary 1289 / 264 OK.  Exactly three word-exact cells, all `cnt' inside
   loop 1 at 401 to 402 rows, and the word-SHORT cells are all `e' at 425 to
   444.  Nothing at 1288 is below 266 rows, so the two-site cells stay out of
   reach: the best of them is `g1+g2+DP4-DP3' at 1288 / 270 and `g1+g7' at
   1288 / 268, both paying `DP3's six rows for the second word.

   ## THE FULL TARGET SHAPE IS REACHABLE AND COSTS ELEVEN WORDS.  REGION 27
   ## CLOSES AT NET ZERO WHEN IT IS TAKEN

   `.agentwork/ac4cshape/shape_g.c' is the all-eight cell, 1299 / 250, and
   it is kept so nobody has to re-find it.  Its per-region word table --
   each stream cut at ITS OWN `jal' indices -- is the bill:

       region  0  +2   sh+1 sw+1
       region  5  +2   lw+2 addu+1 lh+1 lhu-1 nop-1
       region 10  +1
       region 12  +3   addu+1 lhu+1 sh+1
       region 14  +1   sw+1
       region 16  +3   addu+1 lhu+1 sh+1
       region 18  -3   lhu-1 lw-1 sh-1
       region 22  +2
       region 26  +3   nop+2 lhu+1
       region 27  +0   nop-5 lhu+2 lw+2 addu+1, A PURE SWAP
       regions 28..31  -1 each, `sll-1'
       region 32  +1

   REGION 27 WAS THE WHOLE POINT AND IT IS NOW NET ZERO, 263 words against
   263.  The park's "-7" on that region was the shape gap read through the
   miscounting tool and it is closed by the shape change alone.

   THE ELEVEN WORDS ARE NOT ON ANY AXIS THIS PARK CARRIES.  Every device
   removal was priced on the all-eight body: `DP3' is -1, `KB2' is -2 at
   +161 rows, and the other ten are 0 or POSITIVE (`DPD1' and `DPD2' are +2
   each when removed, `NYARM' +117).  All 44 single `(u16)' cast drops are
   exactly inert on it.  Reverting the `TX2' split is 0 words and +29 rows.
   The declaration-slot axis was re-swept on the 1289 / 266 body, all 1190
   single relocations of all 35 declarations, COVERAGE 1190 of 1190 and
   0 MISSING, final canary OK -- a FIXED POINT for rows, and its only
   word-short cells are the `a'-against-`b' aggregate reorders at 1278 with
   544 to 680 rows, which is slot order and not allocation.  So eleven words
   cannot be assembled from what is here.

   ## THE ONE NAMED CAUSE LEFT, AND IT IS WORTH FIVE OF THE ELEVEN

   Regions 0, 12, 16 and 26 are all the SAME FACT.  Region 0 side by side:

       candidate                     target
       sra  v0,v0,16                 sw   s4,200(sp)
       addu a0,v0,zero               sra  s4,v0,16
       ...                           addu a0,s4,zero
       sw   v0,136(sp)               (nothing)
       sh   s2,80(sp)                (nothing)

   THE TARGET KEEPS `(s16)d' IN `$s4' FOR THE WHOLE FUNCTION, saved in the
   prologue at 200(sp), which is inside the 0xB8..0xDC callee-save area.
   The candidate spills it twice instead, a word at 136(sp) and a halfword
   at 80(sp), which is region 0's +2.  Region 26 then reloads it --
   `lhu t2,80(sp)' with two load-shadow `nop's where the target just does
   `sll v0,s7,16' -- which is that region's +3.  Regions 12 and 16 are the
   `DPd' pairs' round trip through the same 80(sp) slot,
   `lhu' / `addu' / `sh', +3 each, and those two ARE paid for: removing
   either `DPd' costs two words elsewhere.

   This park records "the callee-saved route for the direction parameter"
   as closed at +4 words and +98 rows over all 595 anchor pairs, and says
   that in the target it is a spilled local whose reload register happens to
   be callee-saved.  THE REGION 0 DUMP SAYS OTHERWISE: `sw s4,200(sp)' is a
   prologue callee-save and `sra s4,v0,16' writes the parameter into it, so
   `$s4' is a long-lived local, not a reload register.  I did not re-run
   that sweep -- it is on the closed list -- but it was measured on a body
   whose addressing shape was eight words short, and this visit moved the
   allocation.  IT IS RE-OPENABLE, and it is the only named cause left that
   is worth more than one word.

   ===================================================================
   2026-12-02d -- 283 -> 276.  THE CROSS-VALUE MERGE, AN AXIS NO SWEEP IN
   tools/decomp VARIES AND THAT HAD NEVER BEEN RUN HERE
   ===================================================================

   THE CELL.  Delete `s32 bx' and `s32 ha', rename their references to `cx'
   and `ny', and delete the `DP2' cancelled pair below `dir = d;'.  Pure C,
   no new device, 1288 words and 276 aligned rows.  The declaration list goes
   from 36 entries to 34.  The mechanism and the per-pair legality argument
   are on the declarations in the body, so they are not repeated here; what
   belongs in the header is WHY NOTHING FOUND IT AND WHAT IS NOW CLOSED.

   WHY NO EARLIER VISIT COULD FIND IT.  The lever in the brief is "which
   names share a hard register in the target", and `ha' shares one with
   nothing: it is the only allocno in this function that crosses NO CALL and
   still wins a hard register, so local-alloc hands it the caller-saved `$a3'
   outright.  Its partner is selected by CALL COUNT, not by register, and no
   register-sharing scan can nominate a pair on that basis.  The same sentence
   had been written into a sibling park as "this residue offers no cross-value
   merge candidate" and was wrong there for the same reason.

   THE CALLS-CROSSED TABLE, which is the reading that picks the partner, off
   the `.lreg' and `.greg' of the 283 body.  Name to pseudo is DECLARATION
   ORDER, confirmed two independent ways: the HI/SI mode sequence of pseudos
   98..121 matches the declared types exactly, and every pseudo's first use in
   the `.rtl' matches the order the C assigns them (p1 before p2, then cnt,
   dir, bx, by, cx, cy, tx, ty, i, k, c1, c2, ex, ey, nx, ny, w, ha).

       name  pseudo  refs   len  crosses  register   class
       d         80    12   686       23  SPILLED
       e         82     5   876       26  SPILLED
       r1        84     3   853       28  SPILLED
       r2        86     8  1028       32  SPILLED
       flags     88     5  2040       32  SPILLED
       p2        98    29  1039       32  fp         callee
       c1        99    24   172        8  s1         callee
       c2       100    54   271       16  s0         callee
       dir      101    19   414        4  s6         callee
       k        102     4   272        8  s6         callee
       w        103     5   142        7  s4         callee
       bx       104     7   131        4  s3         callee
       by       105     7   138        4  s4         callee
       nx       106     8   502       13  SPILLED
       ny       107     7   180        7  s3         callee
       ex       108     4   303       12  s7         callee
       ey       109     4   309       12  SPILLED
       p1       110    20   877       28  SPILLED
       cnt      111    12   843       28  SPILLED
       cx       112    34   242        8  s4         callee
       cy       113    34   228        8  s3         callee
       tx       114     -     -        -  (no allocno, see below)
       ty       115     -     -        -  (no allocno, see below)
       i        116     -     -        -  (no allocno, see below)
       ha       117     7    85        0  a3         CALLER
       hb       118    10    22        0  a1         CALLER
       t        119    11    12        0  a0         CALLER
       tx2      120     -     -        -  (no allocno, see below)
       ty2      121     -     -        -  (no allocno, see below)

   READ IT AS "WHICH OF MY ALLOCNOS IS IN THE WRONG REGISTER CLASS", and the
   answer is a three-name shortlist: `ha', `hb' and `t' are the only
   quantities that cross no call, and they are the only ones in caller-saved
   registers.  Everything else that wins a hard register crosses at least four
   calls and is callee-saved.  The cross's one find is at the top of that
   shortlist by reference count, and the other two are measurably worse
   (`hb' pairs bottom out at 284 rows, `t' pairs at 285).

   AND FIVE DECLARATIONS HAVE NO ALLOCNO AT ALL.  `tx', `ty', `i', `tx2' and
   `ty2' have no `Register N used' line in the `.lreg' and no disposition in
   the `.greg'.  That is not "crosses no call" -- their declaration's own
   pseudo does not survive to local-alloc, because every use is through a
   narrowed copy (`(s16)tx', the subscript `i') that a later pass created as a
   different pseudo.  **DO NOT READ A ZERO IN THIS TABLE AS A LIVENESS FACT
   FOR THOSE FIVE.**  It corroborates the header's older reading that the
   target carries two narrowed pseudos per name across loop 2.

   THE AXIS IS CLOSED TWO-SIDEDLY: 2525 CELLS, 0 MISSING, CANARY EVERY BATCH.

       round 1, the 283 body, all 426 ordered same-type pairs
                -> exactly two word-exact improvements, `ny'~`ha' and
                   `cx'~`ha', both 1288 / 281, and they DO NOT STACK: the
                   triple is 1287 / 286.  Best off-word 1287 / 278.
       round 2, the 281 body, 392 pairs
                -> a fixed point at 281, and a 1287 / 276 cell ONE WORD SHORT
       round 3, both one-word-short bodies, 360 pairs each
                -> the merge axis holds NO word-payer: its cheapest +1-word
                   cell is 1289 / 278, two rows worse
       the payer, from the cancelled pairs instead
                -> removing `DP2' is +1 word and 0 rows, giving 1288 / 276.
                   All six pairs were probed both ways on four bodies:
                   doubling any pair is exactly inert, removing `DP3' is
                   -1 word / +6 rows and removing either `DPd' is
                   +2 words / +5 rows.
       round 4, this body, 360 pairs            -> a fixed point
       552 two-sided compositions on this body  -> MINIMUM 281 ROWS

   The compositions are every name-disjoint (-k word, +k word) merge pair for
   k = 1 and k = 2, plus every -2-word merge against both `DPd' removals.
   Their best word-exact cell is five rows WORSE than this body, which is the
   shape a closure should have: not "no single cell helps" but "no pair of
   cells helps either".

   THE CENSUS GATE IS PASSED, AND THAT IS WHAT SEPARATES THIS 276 FROM THE
   ONE THE HEADER REJECTED.  The rejected cell had `D_8008333C' at 7 HI / 6 LO
   against the target's 8 / 8, 52 `lui' against 53, and an addressing shape of
   1 NO-LO plus 3 addiu-base plus 3 folded-lh against the target's 1 plus 7.
   This body reads 4/4, 8/8, 18/14, 8/8, 9/9, 6/8 -- exact on all six -- with
   53 HI and the shape line-for-line identical to the 283 body:
   `D_8001F660' 2 NO-LO + 2 folded-lw, `D_8006CCD8' 8 addiu-base,
   `D_8006CCE8' 4 NO-LO + 14 addiu-base, `D_8008333C' 1 addiu-base + 7
   folded-lh, `D_800E2970' 9 addiu-base, `D_800EA000' 6 addiu-base.  So the
   seven rows are not bought by deleting materialisations the target has.
   WHAT WAS STILL OPEN AFTER THE MERGE IS THE OTHER HALF OF REGION 27, the
   addressing SHAPE at identical relocation counts.  CLOSED AS A DIAGNOSIS ON
   2026-12-02e, and the figures on this line are superseded there: the
   candidate reached `D_8008333C' as 8 x folded `lui/lh %lo' against the
   target's 8 x `lui/addiu/lh', EIGHT words, and the shape lines in this
   section ("1 addiu-base + 7 folded-lh", and every "NO-LO" entry) are the
   miscounting tool's artefact.

   ONE THING THE MERGE RETIRES FROM THE HEADER: "`DP2' and `DP3' only pay
   together".  That was true of the body it was measured on and is false here
   -- `DP2' alone is now the word-payer and `DP3' alone stays.  A paired
   finding is a fact about an allocation, and this merge changed the
   allocation.

   AND THE DECLARATION-ORDER AXIS IS STILL AT ITS FIXED POINT ON THE NEW LIST,
   verified rather than assumed, which matters because the merge CHANGED that
   list.  All 34 slots for `ny' and all 34 for `cx' read 1288 / 276 -- the two
   merged names are completely flat -- while `cnt' spans 276..319 and `p1'
   spans 276..319 over the same 34 slots, both already where they belong.
   That the two sensitive names still show a 43-row spread is also the check
   that the slot sweep was doing anything at all.

   THE TWO STANDING UNPAID OFFERS ARE NOT REACHED BY THIS.  They want a cell
   that REMOVES words cheaply and the merge axis's cheapest word-remover on
   this body is 1287 / 279, three rows worse than the base.  What the merge
   did instead was supply a word-SHORT row-earner and let a device removal pay
   the word back, which is the opposite direction.

DECLARATIONS
       s8 unk_02;
   typedef struct UnkDngLo16Walk
   {
       s16 unk_00;
       u16 unk_02;
       u8 pad_04[0x2];
       u16 unk_06;
   } UnkDngLo16Walk;
   RECONSTRUCTED 2026-11-25: this typedef had been truncated to its first
      field, so the body's `.unk_02' and `.unk_06' would not compile and the
      park could not be measured at all. The field set and the SIGNEDNESS come
      from the usage-witness recorded in docs/dng-parks/func_lo16_8001C06C.c.
      The truncated version had `u16 unk_00' where the witness says `lh'.
   void func_lo16_800177D8_h(s16, s16, s16, s16) __asm__("func_lo16_800177D8");
   void func_800A6D60(s32);
   u32 func_800A07D0u(s32, s32, s32, s32) __asm__("func_800A07D0");
   s32 func_lo16_8001C06C(UnkDngLo16Walk *, UnkDngLo16Walk *, s32, s16 *, s16 *);
   s16 func_lo16_8001C5E4(UnkDngLo16Walk *, UnkDngLo16Walk *, s32, s16 *, s16 *, s32 *, s32 *);
   void func_lo16_8001CCEC(s16 d, s16 *ox, s16 *oy, s16 *p);
   s32 func_lo16_8001CE14(s16 a, s16 b, s16 c);
   NOTE: parksplice DROPS the last four as park rot -- the unit declares
      8001C06C, 8001C5E4, 8001CCEC and 8001CE14 itself now.  Every measurement
      above was taken WITH the unit's spellings, so leave them dropped.
   END DECLARATIONS */
s32 func_lo16_8001AC4C(s16 d, s16 e, s16 r1, s16 r2, u8 *flags)
{
    UnkDngLo16Walk a;
    UnkDngLo16Walk b;
    UnkDngLo16Walk cc;
    s32 sy;
    s32 sx;
    s16 ox1;
    s16 oy1;
    s16 ox2;
    s16 oy2;
    s16 dx;
    s16 dy;
    s16 dd;
    s32 h0;
    s32 hs;
    s32 h1;
    UnkDngRoom2970 *p2;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    s16 dir;
    /* DEVICE `DIRSPLIT': the SECOND loop gets its own `dir2', so `dir' has
       ONE set per live range instead of four over the whole function.  +0
       WORDS AND -13 ROWS (1288 / 263 -> 1288 / 250), census, shape and
       `lui' count all byte-identical.
       THE PARK HAD THIS AXIS CLOSED AND THE CLOSURE WAS STALE.  `.agentwork/
       ac4cc/p3.py' measured the same split on the 546 body as `DIR 1288 /
       555' -- NINE ROWS WORSE -- and the header concluded "the lever is NOT
       `split every two-set name'; it is these two names specifically".  That
       was true of the 546 body.  The allocation has moved four times since
       (tx2/ty2, the `g' site, the cross-value merge, the addressing shape),
       and on this body the same change is the largest single row find of the
       visit.  RE-PRICE A SPLIT AFTER EVERY ALLOCATION MOVE.
       THE LEGALITY IS BY INSPECTION AND IT IS THE WHOLE GATE.  The split
       point is the SECOND `dir = d;', which is at the function's top level in
       straight-line code immediately below `func_800A6D60(0);', so it
       executes unconditionally and DOMINATES every later read of the name.
       All sixteen code references from that statement to the end are
       rewritten -- asserted by count in the edit, because `dir' also appears
       in the comments below and a blind rename corrupts them.  Nothing above
       that statement reads `dir2' and nothing below it reads `dir'.
       THE REST OF THE AXIS IS MEASURED AND NEGATIVE: all 31 top-level
       assignment split points of all 34 locals on this body, COVERAGE 31 of
       31, 0 MISSING, canary every 32 -- `cx'/`cy' split at the loop-1
       preheader is -3 words / +25 rows, `i' is exactly inert, a THIRD `dir'
       range cut at loop 1's `dir = a.unk_06;' is -6 words / +29 rows, and
       everything else is 0 words and 0 to +38 rows. */
    s16 dir2;
    s16 k;
    s16 w;
    s32 by;
    s32 nx;
    /* THE CROSS-VALUE MERGE: `s32 bx' AND `s32 ha' ARE GONE, THEIR LIVE
       RANGES NOW LIVE IN `cx' AND `ny', AND WITH THE `DP2' PAIR REMOVED AS
       THE WORD-PAYER THAT IS 283 -> 276 ROWS, WORD-EXACT AND CENSUS-EXACT.
       **NO SWEEP IN tools/decomp VARIES THIS AXIS**: partsweep joins sites
       holding the SAME value and a merge joins sites holding DIFFERENT ones.

       WHY IT PAYS, AND IT IS THE MECHANISM THE BRIEF PREDICTS.  `ha' was
       the only allocno in this function that CROSSED NO CALL AT ALL and
       still won a hard register, so local-alloc gave it the caller-saved
       `$a3' for seven references.  Merging it into a quantity that crosses
       seven calls (`ny') or eight (`cx') flips the merged quantity's `used1'
       from `fixed_reg_set' to `call_used_reg_set' (global.c:919-923), its
       candidate set becomes the nine callee-saved registers, and the whole
       `$a3' allocno DISAPPEARS -- 24 register locals become 23 and `ha's
       references move into the existing `$s3'/`$s4' quantity.
       **A REGISTER-SHARING SCAN CANNOT PROPOSE THIS MERGE**, which is why no
       earlier visit found it: `ha' shares a hard register with nothing, and
       its partner is chosen by CALL COUNT, not by register.

       THE LEGALITY IS BY INSPECTION AND IT IS THE WHOLE GATE -- an illegal
       merge still compiles and can measure BETTER.  Both merges join live
       ranges that are DISJOINT AND SEQUENTIAL, and no range is cut by either
       `while (1)' back edge:

         `cx' = old `bx' then old `cx'.  bx's first range is the three
           references between `dir = d;' and the `cx = (s16)(r1 % ...)'
           below it; loop 1 then owns `cx' and leaves it dead at the `break';
           bx's second range is `cx = p1->unk_00 + ox1;' down to
           `nx = cx + D_8006CCD8[(d + 2) & 7];', all of it after loop 1 and
           before loop 2's unconditional `cx = (s16)(r1 % ...)' re-assignment.
           Four intervals, strictly ordered, no overlap.
         `ny' = old `ny' then old `ha'.  ny's last reference is the second
           `c2 = ...' inside the `if (D_800E2970_s[r2].unk_0A != 0)' block,
           which closes before `func_800A6D60(0);'.  ha's only writes are the
           two arms below that -- both arms assign, so the merged name is
           defined on every path -- and its reads are `t = hb - ny;',
           `if (hb < ny)' and the two `<< 16's.  Nothing reads ny after the
           height is stored and nothing reads the height before it is.

       AND THE PROHIBITION ON NARROWING `bx' NOW ATTACHES TO `cx': the
       declaration is `s32 cx;' and must stay s32.  `cx = p1->unk_00 + ox1;'
       is the old range B -- the un-truncated 32-bit grid index that can be
       -1, because `func_lo16_8001CCEC' is landed byte-exact at
       csrc/ovl_dng_lo16.c:2888 and its `case 4:' arm writes `*ox = -1'.  A
       `u16' there makes a write about 393K bytes past D_800EA000.

       THE AXIS IS CLOSED, TWO-SIDEDLY, 2525 CELLS AND 0 MISSING.  Round 1 on
       the 283 body, all 426 ordered same-type pairs: exactly two word-exact
       improvements, `ny'~`ha' and `cx'~`ha', both 281, and they DO NOT STACK
       (the triple `cx'+`ny'+`ha' is 1287 / 286).  Round 2 on 281, 392 pairs:
       a fixed point, plus a 1287 / 276 cell one word SHORT.  Round 3 on both
       one-word-short bodies, 360 pairs each: the merge axis holds no
       word-payer.  The payer came from removing `DP2' (+1 word, 0 rows),
       which the park had recorded as a pure -1-word atom.  Round 4 on this
       body, 360 pairs: a fixed point.  Then 552 two-sided compositions, every
       name-disjoint (-k word, +k word) merge pair for k = 1 and 2 plus every
       -2-word merge against both `DPd' removals: MINIMUM 281 ROWS, five
       WORSE than this body.  Canary between every batch, final canary
       1288 / 276 OK.

       WHICH NAME SURVIVES IS FREE AND SO IS THE SLOT.  All four survivor
       choices for the two groups measure 1288 / 276, as do all three for the
       alternative route `ny'+`ha'+`by' (also 1288 / 276 -- a second, equally
       legal way to the same cell, where `ny = by + ...' becomes a
       self-increment).  A cosmetic rename of both to `gx'/`gy' is also
       1288 / 276, so the names here are the sweep's and carry no claim.
       And the merged declarations are FLAT: all 34 slots for `ny' and all 34
       for `cx' read 1288 / 276, while `cnt' still spans 276..319 and `p1'
       276..319 over the same 34 slots and both are already at their optimum.
       So the closed declaration-order axis is still at a fixed point here --
       verified, not assumed. */
    s32 ny;
    s32 ex;
    s32 ey;
    /* DECLARATION ORDER IS 14 ROWS ON THIS BODY, WORD-EXACT, AND PURE C.
       `UnkDngRoom2970 *p1' and `s16 cnt' belong HERE, immediately after
       `s32 ey' -- not up in the pointer group and the counter group where
       they read naturally.  300 -> 292 on `cnt', 292 -> 286 on `p1'.
       Reordering uninitialised block-scope declarations cannot change what
       the function computes, so there is nothing to gate.

       WHY IT IS A LEVER HERE.  `alter_reg' assigns stack slots walking the
       pseudos in order, and `allocno_compare' (global.c:587) breaks a tie
       on the allocno INDEX -- and the index order is the order the pseudos
       are created, i.e. THIS LIST.  The brief's precondition is "check
       there IS a spill before sweeping it"; this body has ELEVEN spill
       slots, so it was amply met and nobody had swept it.

       **NO TOOL IN tools/decomp PERMUTES DECLARATIONS**, and the park had
       never recorded a round of it.  Swept to a FIXED POINT over all 1260
       single relocations AND all 630 transpositions, COVERAGE complete,
       canary every 512 -- then re-swept to a fixed point again after every
       structural change below, three times -- and re-verified
       on THIS body, where `cnt' spans 276..319 over its 34 slots and `p1'
       spans 276..319, both already at the optimum.

       `cnt' IS A THRESHOLD, NOT A POINT: every slot from here to the end of
       the block measures 1288 / 292, so the find is "anywhere after `ey'",
       not "slot 26".  `p1' is a point.  The only off-word cells in the
       whole space are `a' <-> `b' at 1276 / 548 -- TWELVE words short, and
       that is aggregate slot order, not allocation -- and `cc' to slot 0
       at 1290. */
    UnkDngRoom2970 *p1;
    s16 cnt;
    /* `cx' CARRIES THE OLD `bx' TOO AND MUST STAY `s32' -- see the
       merge note above. */
    s32 cx;
    s32 cy;
    s32 tx;
    s32 ty;
    /* `s16 i' not `s32 i': 22 ROWS on this body (432 against 454 with
       BRK alone), re-priced here from the 11 it was worth on the 581 body.
       Safe as C: `i' is assigned the already-narrowed
       `(s16)(cy * N + cx)' and read only as an array subscript, where an
       s16 promotes to int identically. */
    s16 i;
    s32 hb;
    s32 t;
    s32 tx2;
    s32 ty2;
    s32 kt;
    /* THE ADDRESSING-SHAPE POINTER, 10 ROWS (266 against 276), word-exact
       with `DP4' below, and it moves the shape TOWARD the target rather
       than away from it.  THE ASSIGNMENT ANCHOR IS THE WHOLE DEVICE and it
       MUST STAY IN THIS FIRST BLOCK: cse works over extended basic blocks,
       so an assignment adjacent to the use is folded back into the load and
       reads 8 x two-word, while from here the pseudo survives cse, gets a
       `REG_EQUIV' of the `symbol_ref', wins no hard register, and reload
       rematerialises `lui' / `addiu' into its own scratch at the use --
       which is the target's `lui $t2' / `addiu $t2' / `lh 0x14($t2)' and the
       target's `$t2'.  Moving the assignment below loop 1 (before
       `k = (d + 4) & 7;') makes the range die inside region 27, it wins a
       hard register, the symbol is materialised ONCE and the body reads
       1288 / 290 with the census seven relocations from the target.
       ONLY THE FIRST `c1'/`c2' PAIR USES IT.  All eight sites converted is
       1299 / 250 -- the target's shape exactly, and region 27 closes at net
       zero -- but it is ELEVEN WORDS LONG and nothing here can pay that.
       The eight-site cell is kept at `.agentwork/ac4cshape/shape_g.c'. */
    UnkDngLo16Grid *g;
    /* THE SECOND POINTER IS A WORD LEVER, NOT A COSMETIC SPLIT, AND THE
       PARK'S "THE NAME COUNT IS FLAT" LINE IS RETIRED.  That line was read
       off the ALL-EIGHT cell, where one shared name is 1299 / 250 and eight
       separate names are 1298 / 251, and only the one-row difference was
       noted.  The WORD difference is the lever: ONE LOCAL PER CONVERTED SITE
       is -1 WORD AND +1 ROW at every subset size, so the two-site cell that
       is one word long at 1289 / 262 shared is WORD-EXACT here.  Measured at
       four sizes: g1+g7 1289/262 -> 1288/263, g1+g7+g8 1290/259 -> 1289/260,
       g1+g5+g7 1291/256 -> 1290/257, all eight 1299/250 -> 1298/251.
       `g2' IS NOT SHARED WITH `g' ON PURPOSE -- sharing them IS the 1289/262
       cell.  Every other partition of three sites (three names, and all
       three two-name groupings) reads the same 1289 / 260, so the lever is
       "not shared", not "how many".  And the first-block assignment anchor
       is flat: all 9 two-pointer and all 16 three-pointer combinations over
       `p1 = ...', `cnt = 0;' and `p2 = ...' read the same, while an anchor
       BELOW `func_800A6D60(1);' is +2 words and +6 to +8 rows -- the park's
       "only a first-block anchor survives cse" boundary, measured from the
       other side.
       DO NOT SPLIT A TWO-OCCURRENCE GROUP ACROSS TWO POINTERS.  Converting
       one of `g1's two `c1'/`c2' occurrences and leaving the other as the
       cast reads HI 9 and 54 `lui' against the target's 8 and 53, so the
       twelve-occurrence granularity is closed BY THE CENSUS and not by rows
       (measured at all 8 half-groups, 1290 / 276..382).
       Pure C: two uninitialised locals, each assigned the same constant in
       the function's FIRST BLOCK, each read once. */
    UnkDngLo16Grid *g2;
    g = (UnkDngLo16Grid *)D_8008333C;
    g2 = (UnkDngLo16Grid *)D_8008333C;
    p1 = &D_800E2970_s[r1];
    p2 = &D_800E2970_s[r2];
    cnt = 0;
    func_lo16_8001CCEC(d, &ox1, &oy1, (s16 *)p1);
    func_lo16_8001CCEC((e + 4) & 6, &ox2, &oy2, (s16 *)p2);
    if (p1->unk_0A != 0)
    {
        func_lo16_800177D8_h(r1, p1->unk_00 + (u16)ox1, p1->unk_02 + (u16)oy1, 0);
    }
    if (p2->unk_0A != 0)
    {
        func_lo16_800177D8_h(r2, p2->unk_00 + (u16)ox2, p2->unk_02 + (u16)oy2, 0);
    }
    func_800A6D60(1);
    dir = d;
    /* DEVICE `DP4': a fourth cancelled pair on the direction parameter, and
       the FREE word-remover this park never had -- -1 WORD AND 0 ROWS
       (1287 / 276 on the 276 body), which is what pays for the shape
       pointer above.  `DP3' is the only other word-remover here and it
       costs six rows.  THE POSITION IS NOT THE DEVICE: five positions in
       this block all read 1287 / 276 and so does every PAIR of them, and
       doubling it at one position is inert, so the whole family is worth
       exactly one word once.  Found by sweeping one name over all 158
       statement positions (`.agentwork/ac4cshape/pairsw.py').
       SAFE, the same argument as `DP3': `d' is an s16 parameter, the two
       statements are adjacent so nothing reads it between them, the
       arithmetic happens in int so there is no signed overflow, and the
       narrowing back is modulo under this compiler, so the value is
       restored for every input. */
    d++;
    d--;
    a.unk_00 = (cx = p1->unk_00 + (u16)ox1);
    /* DEVICE `CAST57': the `(u16)' is DROPPED on this one line and nowhere
       else, 1 ROW.  VALUE-IDENTICAL: this `by' is overwritten by the uncast
       `by = p1->unk_02 + oy1;' after loop 1 before any 32-bit use, so its
       only consumers are the 16-bit stores `a.unk_02 = by;' and
       `a.unk_02 = by + (u16)D_8006CCE8[dir];', and the low 16 bits of a sum
       do not depend on how the addend was extended.  It is NOT the
       prohibited class: no declaration narrows and no signed type becomes
       unsigned.  THE OTHER 37 `(u16)' CASTS ARE EXACTLY INERT -- all 41
       single drops were measured on the 286 body and 40 read 1288 / 286. */
    by = p1->unk_02 + oy1;
    a.unk_06 = dir;
    a.unk_02 = by;
    if (p1->unk_0A != 0)
    {
        a.unk_00 = cx + (u16)D_8006CCD8[dir];
        a.unk_02 = by + (u16)D_8006CCE8[dir];
    }
    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[dir];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[dir];
    tx = r2 % *(s32 *)D_8001F660;
    ty = r2 / *(s32 *)D_8001F660;
    while (1)
    {
        if (cx == (s16)tx && cy == (s16)ty)
        {
            if (D_800E2970_s[r2].unk_0A != 0)
            {
                b.unk_00 = p2->unk_00 + (u16)ox2;
                b.unk_02 = p2->unk_02 + (u16)oy2;
            }
            else
            {
                b.unk_00 = p2->unk_00;
                b.unk_02 = p2->unk_02;
            }
            b.unk_00 -= (u16)D_8006CCD8[e];
            b.unk_02 -= (u16)D_8006CCE8[e];
            cnt += func_lo16_8001C06C(&a, &b, 1, &dx, &dy);
            a.unk_00 += (u16)D_8006CCD8[(dir + 2) & 7];
            a.unk_02 += (u16)D_8006CCE8[(dir + 2) & 7];
            b.unk_00 += (u16)D_8006CCD8[(e + 2) & 7];
            b.unk_02 += (u16)D_8006CCE8[(e + 2) & 7];
            dx -= (u16)D_8006CCD8[dir];
            dy -= (u16)D_8006CCE8[dir];
            func_lo16_8001C06C(&a, &b, 0, &dx, &dy);
            break;
        }
        i = (s16)(cy * *(s32 *)D_8001F660 + cx);
        flags[i] = 2;
        b.unk_00 = D_800E2970_s[i].unk_00;
        b.unk_02 = D_800E2970_s[i].unk_02;
        cnt += func_lo16_8001C06C(&a, &b, 1, &dx, &dy);
        cc = a;
        cc.unk_00 += (u16)D_8006CCD8[(dir + 2) & 7];
        cc.unk_02 += (u16)D_8006CCE8[(dir + 2) & 7];
        dx -= (u16)D_8006CCD8[dir];
        dy -= (u16)D_8006CCE8[dir];
        func_lo16_8001C06C(&cc, &b, 0, &dx, &dy);
        a.unk_00 = b.unk_00;
        a.unk_02 = b.unk_02;
        if (D_8006CCD8[dir] != 0)
        {
            if (cx == (s16)tx)
            {
                a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty) >> 9) & 6;
            }
        }
        else if (cy == (s16)ty)
        {
            a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, (s16)tx, cy) >> 9) & 6;
        }
        dir = a.unk_06;
        cx += D_8006CCD8[a.unk_06];
        cy += D_8006CCE8[a.unk_06];
    }
    k = (d + 4) & 7;
    /* DEVICE `DP3': a cancelled pair on the direction parameter.  ITS
       PARTNER `DP2' -- the identical pair that used to sit below
       `dir = d;' -- IS NOW DELETED, and that deletion is the word-payer for
       the merge above: on the one-word-short merged body it is +1 word and
       0 rows.  The park recorded the two as "they only pay together", and
       that was true of the body it was measured on; it is not true once the
       merge removes the `$a3' allocno.  Re-measured here: removing THIS pair
       as well is 1287 / 282, one word short and six rows worse, so `DP3'
       stays -- RE-MEASURED 2026-12-02e on the shape body below, where it is
       still -1 word and +6 rows, so it is the cheapest SECOND word if one is
       ever wanted and `DP4' above is the first.  Doubling either pair is
       exactly inert.
       SAFE, unchanged: `d' is an s16 parameter, the two statements are
       adjacent so nothing reads it between them, the arithmetic happens in
       int so there is no signed overflow, and the narrowing back is modulo
       under this compiler, so the value is restored for every input. */
    d++;
    d--;
    cx = p1->unk_00 + ox1;
    by = p1->unk_02 + oy1;
    c1 = (UnkDungeonCell *)(((by << g->unk_14) + cx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((by + D_8006CCE8[k]) << g->unk_14) + cx + D_8006CCD8[k]) * 6 +
                            (s32)D_800EA000_s);
    ex = p2->unk_00 + ox2;
    ey = p2->unk_02 + oy2;
    if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
    {
        c1->unk_00 = (c2->unk_04 >> 1) + d / 2 * 5 + 0x4F;
        c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
        if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c1->unk_02 += 0x60;
        }
    }
    /* DEVICE `DPd': a cancelled pair on the direction parameter, one of a
       MATCHING PAIR -- an identical one sits before the other grid pair's
       test and BOTH are needed.  Each is -1 word under the new KB2
       condition and WORD-BREAKING without it, which is why neither could
       be found except together with it.  `d' is an s16 parameter, the two
       statements are adjacent so nothing reads it between them, the
       arithmetic happens in int so there is no signed overflow, and the
       narrowing back is modulo under this compiler, so the value is
       restored for every input.  They are also the first half of the next
       lever: a second set stops update_equiv_regs halving this
       parameter's live length, which a callee-saved register for it needs. */
    d++;
    d--;
    dd = d;
    if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
    }
    else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
    {
        c2->unk_00 = c2->unk_04 + dd / 2 * 10 + 0x27;
        c2->unk_02 += 0x60;
    }
    nx = cx + D_8006CCD8[(dd + 2) & 7];
    ny = by + D_8006CCE8[(dd + 2) & 7];
    c1 = (UnkDungeonCell *)(((ny << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((ny + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx + D_8006CCD8[k]) * 6 +
                            (s32)D_800EA000_s);
    if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
    {
        c1->unk_00 = (c2->unk_04 >> 1) + dd / 2 * 5 + 0x4F;
        c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
        if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c1->unk_02 += 0x60;
        }
    }
    /* DEVICE `DPd': a cancelled pair on the direction parameter, one of a
       MATCHING PAIR -- an identical one sits before the other grid pair's
       test and BOTH are needed.  Each is -1 word under the new KB2
       condition and WORD-BREAKING without it, which is why neither could
       be found except together with it.  `d' is an s16 parameter, the two
       statements are adjacent so nothing reads it between them, the
       arithmetic happens in int so there is no signed overflow, and the
       narrowing back is modulo under this compiler, so the value is
       restored for every input.  They are also the first half of the next
       lever: a second set stops update_equiv_regs halving this
       parameter's live length, which a callee-saved register for it needs. */
    d++;
    d--;
    if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
    }
    else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
        c2->unk_02 += 0x60;
    }
    if (D_800E2970_s[r2].unk_0A != 0)
    {
        k = e;
        c1 = (UnkDungeonCell *)(((ey << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + ex) * 6 + (s32)D_800EA000_s);
        c2 = (UnkDungeonCell *)(((ex + D_8006CCD8[k]) +
                                 ((ey + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14)) *
                                    6 +
                                (s32)D_800EA000_s);
        w = (e + 4) & 6;
        if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
        {
            c1->unk_00 = (c2->unk_04 >> 1) + w / 2 * 5 + 0x4F;
            c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
            if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
            {
                c1->unk_02 += 0x60;
            }
        }
        if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
        {
            /* DEVICE `ny': duplicated arm, 7 ROWS on this body (447
               against 454).  `ny' is definitely assigned -- it is set by
               the unconditional `ny = by + D_8006CCE8[(d + 2) & 7];' at
               function scope above this block -- and both arms are
               identical, so the device is the identity.  `ny' NOW ALSO
               CARRIES THE OLD `ha' -- see the merge note on the
               declarations -- but not yet at this point, so the condition
               reads the same grid row it always did. */
            if (ny)
            {
                c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
            }
            else
            {
                c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
            }
        }
        else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
            c2->unk_02 += 0x60;
        }
        nx = ex + D_8006CCD8[(w - 2) & 7];
        ny = ey + D_8006CCE8[(w - 2) & 7];
        c1 = (UnkDungeonCell *)(((ny << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx) * 6 + (s32)D_800EA000_s);
        c2 = (UnkDungeonCell *)((((ny + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx +
                                 D_8006CCD8[k]) *
                                    6 +
                                (s32)D_800EA000_s);
        if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
        {
            c1->unk_00 = (c2->unk_04 >> 1) + w / 2 * 5 + 0x4F;
            c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
            if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
            {
                c1->unk_02 += 0x60;
            }
        }
        if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
        {
            c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
        }
        else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
            c2->unk_02 += 0x60;
        }
    }
    func_800A6D60(0);
    dir2 = d;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        ny = (s16)D_800EA000_s[((p1->unk_02 + oy1) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p1->unk_00 + ox1].unk_02;
    }
    else
    {
        ny = (s16)D_800EA000_s[(p1->unk_02 << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p1->unk_00].unk_02;
    }
    if (D_800E2970_s[r2].unk_0A != 0)
    {
        hb = (s16)D_800EA000_s[((p2->unk_02 + oy2) << g2->unk_14) + p2->unk_00 + ox2].unk_02;
        /* DEVICE `RHB': cancelled pair, 1 ROW (398 against 399), stacked on
           the `h0' pair above.  IN THIS ARM ONLY, so it is two references to
           `hb' on the taken-branch path and none on the other -- refsweep's
           printed anchor was just a closing brace, and the position came from its
           own best.c, not reconstructed.  SAFE: `hb' is s32, assigned on the
           line above, its address is never taken, and its only other uses are
           `t = hb - ny;' and `if (hb < ny)'.  The value arrives through an
           `(s16)' cast, so the increment cannot overflow. */
        hb++;
        hb--;
    }
    else
    {
        hb = (s16)D_800EA000_s[(p2->unk_02 << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p2->unk_00].unk_02;
    }
    if (cnt == 0)
    {
        cnt = 1;
    }
    /* DEVICE `DWT': two nested `do { } while (0)' around `t = hb - ny;',
       1 ROW (283 against 284).  Instruction-free, and a `do { } while (0)'
       has no condition variable, so there is nothing to gate.
       **THE DEPTH IS THE DEVICE AND TWO IS A STRICT PEAK**, measured on this
       body: depth 1 reads 284 (inert), depth 2 reads 283, depth 3 and
       depth 4 read 286 -- THREE ROWS WORSE THAN NO DEVICE AT ALL.  Do not
       "simplify" it to one wrapper and do not deepen it. */
    do
    {
        do
        {
            t = hb - ny;
        } while (0);
    } while (0);
    t = t < 0 ? -t : t;
    kt = (t + 31) / 32;
    if (cnt < kt)
    {
        return 1;
    }
    /* DEVICE `DWHS': two nested `do { } while (0)' around
       `hs = (t << 16) / cnt;', 1 ROW (285 against 286), and it is additive
       with `CAST57' (both present, 284; 16-of-16 lattice).  Instruction-free
       and unconditional.  **DEPTH 1 IS A REGRESSION, NOT A SMALLER WIN**:
       measured on this body, depth 1 reads 288 -- TWO ROWS WORSE than no
       device -- while depth 2, 3 and 4 all read 285.  So the first wrapper
       alone costs rows and the second is what pays, which is why no
       single-wrapper sweep could find it. */
    do
    {
        do
        {
            hs = (t << 16) / cnt;
        } while (0);
    } while (0);
    if (hb < ny)
    {
        hs = -hs;
    }
    h1 = ny << 16;
    h0 = ny << 16;
    a.unk_00 = (sx = p1->unk_00 + (u16)ox1);
    a.unk_02 = (sy = p1->unk_02 + (u16)oy1);
    a.unk_06 = dir2;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        /* DEVICE `D1': two nested `do { } while (0)' wrappers, 4 ROWS on
           this body (450 against 454).  No condition variable, so there is
           nothing to gate: a `do { } while (0)' weights every reference
           inside it by loop_depth (flow.c:2128) and nesting two doubles it
           again. */
        do
        {
            do
            {
                a.unk_00 = sx + (u16)D_8006CCD8[dir2];
            } while (0);
        } while (0);
        a.unk_02 = sy + (u16)D_8006CCE8[dir2];
    }
    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[dir2];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[dir2];
    tx2 = r2 % *(s32 *)D_8001F660;
    ty2 = r2 / *(s32 *)D_8001F660;
    while (1)
    {
        if (cx == (s16)tx2 && cy == (s16)ty2)
        {
            if (D_800E2970_s[r2].unk_0A != 0)
            {
                b.unk_00 = p2->unk_00 + (u16)ox2;
                b.unk_02 = p2->unk_02 + (u16)oy2;
            }
            else
            {
                b.unk_00 = p2->unk_00;
                /* DEVICE `KB2': duplicated arm.  THE CONDITION IS NOW `nx'
                   AND IT IS WHAT VACATES THE SPILL REGISTER -- re-swept over
                   all 34 names on the 306 body, `nx' is UNIQUE and the old
                   `k' is now 1285, THREE WORDS SHORT.  `nx' is definitely
                   assigned here: unconditional before this loop, and
                   reassigned unconditionally on its own path inside the
                   block.  Register counts, decoded from the 32-bit word:
                   target $t2 143 / $t3 0, the old body $t2 6 / $t3 138, this
                   body $t2 134 / $t3 0.
                   (Historic: as `if (k)' it was 11 rows, 387 against 398.)
                   jump2's cross-jumping merges the two identical arms back
                   into one copy, so it costs nothing and the word count is
                   unchanged.  THE CONDITION IS THE DEVICE: `dir' here is
                   inert and `cnt' is a row worse, and fourteen conditions
                   were swept at this site.  `k' is DEFINITELY ASSIGNED here --
                   `k = (d + 4) & 7;' is unconditional above this loop.
                   THE SAME ARM AT THE FIRST LOOP'S IDENTICAL STATEMENT ALSO
                   MEASURES 387, but `k' is UNINITIALISED at that point, so
                   this site is preferred for the same number rather than
                   traded for it; the two DO NOT stack (388). */
                if (nx)
                {
                    b.unk_02 = p2->unk_02;
                }
                else
                {
                    b.unk_02 = p2->unk_02;
                }
            }
            b.unk_00 -= (u16)D_8006CCD8[e];
            b.unk_02 -= (u16)D_8006CCE8[e];
            if (func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, &h0, &hs) < 0)
            {
                return 1;
            }
            a.unk_00 += (u16)D_8006CCD8[(dir2 + 2) & 7];
            a.unk_02 += (u16)D_8006CCE8[(dir2 + 2) & 7];
            b.unk_00 += (u16)D_8006CCD8[(e + 2) & 7];
            b.unk_02 += (u16)D_8006CCE8[(e + 2) & 7];
            dx -= (u16)D_8006CCD8[dir2];
            dy -= (u16)D_8006CCE8[dir2];
            if (func_lo16_8001C5E4(&a, &b, 0, &dx, &dy, &h1, &hs) < 0)
            {
                return 1;
            }
            break;
        }
        i = (s16)(cy * *(s32 *)D_8001F660 + cx);
        flags[i] = 2;
        b.unk_00 = D_800E2970_s[i].unk_00;
        b.unk_02 = D_800E2970_s[i].unk_02;
        if (func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, &h0, &hs) < 0)
        {
            return 1;
        }
        cc = a;
        cc.unk_00 += (u16)D_8006CCD8[(dir2 + 2) & 7];
        cc.unk_02 += (u16)D_8006CCE8[(dir2 + 2) & 7];
        dx -= (u16)D_8006CCD8[dir2];
        dy -= (u16)D_8006CCE8[dir2];
        if (func_lo16_8001C5E4(&cc, &b, 0, &dx, &dy, &h1, &hs) < 0)
        {
            return 1;
        }
        a.unk_00 = b.unk_00;
        a.unk_02 = b.unk_02;
        if (D_8006CCD8[dir2] != 0)
        {
            if (cx == (s16)tx2)
            {
                a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty2) >> 9) & 6;
            }
        }
        else if (cy == (s16)ty2)
        {
            a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, (s16)tx2, cy) >> 9) & 6;
        }
        dir2 = a.unk_06;
        cx += D_8006CCD8[a.unk_06];
        cy += D_8006CCE8[a.unk_06];
    }
    return 0;
}
