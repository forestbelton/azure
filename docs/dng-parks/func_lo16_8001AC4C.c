/* func_lo16_8001AC4C -- ovl_dng_lo16, 1288 target words.
   WORD-EXACT as of 2026-12-01.  NOT LANDED: 546 aligned rows remain.

       built 1288 words, target 1288 words, 546 aligned differences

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
    s16 ox1;
    s16 oy1;
    s16 ox2;
    s16 oy2;
    s16 dx;
    s16 dy;
    s32 h0;
    s32 hs;
    s32 h1;
    UnkDngRoom2970 *p1;
    UnkDngRoom2970 *p2;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    s16 cnt;
    s16 dir;
    s16 k;
    s16 w;
    /* WIDTHSWEEP on the 555 body, 2026-12-01: `s32 bx' -> `u16 bx' is TWO
       ROWS at 1288/1288 (553 alone, and -2 inside the best cell), verified
       against the real unit.  NOT value-identical to `s32': where `(u16)ox1'
       has its high bit set (ox1 < 0) the two differ by a mod-65536 wrap, and
       `u16' is the one that wraps -- which is what this body's pervasive
       `(u16)' casts are for.  The target gives NO width evidence either way,
       because `bx' is never a stack object in it (see the frame map; 0x68 and
       0x6C are ex/ey, not bx/by).  FLAGGED, not asserted: dropping it costs
       two rows and takes the body to 548. */
    u16 bx;
    s32 by;
    s32 nx;
    s32 ny;
    s32 ex;
    s32 ey;
    s32 cx;
    s32 cy;
    s32 tx;
    s32 ty;
    /* WIDTHSWEEP on the 581 body: `s32 i' -> `s16 i' is ELEVEN ROWS
       (581 -> 570) at 1288/1288, re-verified against the real unit.  Safe as
       C: `i' is assigned the already-narrowed `(s16)(cy * N + cx)' and read
       only as an array subscript, where an s16 promotes to int identically. */
    s16 i;
    s32 ha;
    s32 hb;
    s32 t;

    p1 = &D_800E2970_s[r1];
    p2 = &D_800E2970_s[r2];
    cnt = 0;
    func_lo16_8001CCEC(d, &ox1, &oy1, (s16 *)p1);
    /* DEVICE `R1': cancelled pair, 2 rows alone (555 -> 553) and -2 inside
       the best cell.  This is a SECOND `e++/--' -- the body already carries
       one before the second loop's `ty = ...' -- and the two are independent.
       `e' is a parameter, so always assigned; the pair restores its value
       before the call below reads `(e + 4) & 6'. */
    e++;
    e--;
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
    bx = p1->unk_00 + (u16)ox1;
    by = p1->unk_02 + (u16)oy1;
    a.unk_00 = bx;
    a.unk_06 = dir;
    a.unk_02 = by;
    if (p1->unk_0A != 0)
    {
        a.unk_00 = bx + (u16)D_8006CCD8[dir];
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
    bx = p1->unk_00 + ox1;
    by = p1->unk_02 + oy1;
    c1 = (UnkDungeonCell *)(((by << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + bx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((by + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + bx + D_8006CCD8[k]) * 6 +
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
    if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
    }
    else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
        c2->unk_02 += 0x60;
    }

    nx = bx + D_8006CCD8[(d + 2) & 7];
    ny = by + D_8006CCE8[(d + 2) & 7];
    c1 = (UnkDungeonCell *)(((ny << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((ny + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + nx + D_8006CCD8[k]) * 6 +
                            (s32)D_800EA000_s);
    if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
    {
        c1->unk_00 = (c2->unk_04 >> 1) + d / 2 * 5 + 0x4F;
        c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
        if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c1->unk_02 += 0x60;
        }
    }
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
        c2 = (UnkDungeonCell *)((((ey + D_8006CCE8[k]) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) +
                                 (ex + D_8006CCD8[k])) *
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
            /* DEVICE `ny': duplicated arm, SEVEN ROWS on the 570 body
               (570 -> 563) at 1288/1288.  `ny' is definitely assigned --
               `ny = by + D_8006CCE8[(d + 2) & 7];' is at function scope above
               this block -- so both arms being identical makes this the
               identity.  It is also the device the other two depend on. */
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
                /* DEVICES `bx' and `ey': nested duplicated arms, and NEITHER
                   PAYS ALONE.  On the 570 body `bx' alone is 1287 words --
                   ONE SHORT -- and 572 rows, two WORSE than no device; with
                   `ny' above it is 1288/556.  `ey' alone is inert (570) and
                   inert with `ny' (563); only on top of `ny'+`bx' is it worth
                   the last row.  Both are definitely assigned far above
                   (`bx = p1->unk_00 + (u16)ox1;' at the top and again after
                   the first loop; `ey = p2->unk_02 + oy2;' above the first
                   cell block). */
                if (bx)
                {
                    if (ey)
                    {
                        c1->unk_02 += 0x60;
                    }
                    else
                    {
                        c1->unk_02 += 0x60;
                    }
                }
                else
                {
                    c1->unk_02 += 0x60;
                }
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
    dir = d;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        ha = (s16)D_800EA000_s[((p1->unk_02 + oy1) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p1->unk_00 + ox1].unk_02;
    }
    else
    {
        ha = (s16)D_800EA000_s[(p1->unk_02 << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p1->unk_00].unk_02;
    }
    if (D_800E2970_s[r2].unk_0A != 0)
    {
        hb = (s16)D_800EA000_s[((p2->unk_02 + oy2) << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p2->unk_00 + ox2].unk_02;
    }
    else
    {
        hb = (s16)D_800EA000_s[(p2->unk_02 << ((UnkDngLo16Grid *)D_8008333C)->unk_14) + p2->unk_00].unk_02;
    }
    if (cnt == 0)
    {
        cnt = 1;
    }
    t = hb - ha;
    t = t < 0 ? -t : t;
    /* DEVICE: cancelled pair, 1 row (592 -> 591).  Compiles to nothing --
       combine folds the two addiu.  `ox1' is definitely assigned here, by
       the first func_lo16_8001CCEC call. */
    ox1++;
    ox1--;
    if (cnt < (t + 31) / 32)
    {
        return 1;
    }
    hs = (t << 16) / cnt;
    if (hb < ha)
    {
        hs = -hs;
    }
    h1 = ha << 16;
    h0 = ha << 16;

    a.unk_00 = p1->unk_00 + (u16)ox1;
    a.unk_06 = dir;
    a.unk_02 = p1->unk_02 + (u16)oy1;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        /* DEVICE `D1': TWO NESTED `do { } while (0)' wrappers, 4 rows alone
           (555 -> 551) and the largest single contributor to the best cell.
           devsweep took the same wrapper twice, in two separate rounds, and
           the second one is NOT redundant -- one wrapper alone was round 0's
           554.  There is no condition variable, so there is nothing to gate:
           a `do { } while (0)' weights every reference inside it by
           loop_depth (flow.c:2128), and nesting two doubles that again.
           NOTE a `h0++/--' here instead (refsweep's `R2') is 1289 words --
           ONE LONG -- whenever this wrapper is present. */
        do
        {
            do
            {
                a.unk_00 = p1->unk_00 + (u16)ox1 + (u16)D_8006CCD8[dir];
            } while (0);
        } while (0);
        a.unk_02 = p1->unk_02 + (u16)oy1 + (u16)D_8006CCE8[dir];
    }

    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[dir];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[dir];
    tx = r2 % *(s32 *)D_8001F660;
    /* DEVICE: cancelled pair, 6 rows (592 -> 586) on the clean body -- the
       most valuable one there.  `e' is a parameter set exactly once, so
       update_equiv_regs (local-alloc.c:1094) doubles its reg_live_length and
       it loses its callee-saved register; the pair buys the second set for no
       instructions.  THE OCCURRENCE IS THE FIND: at the FIRST loop's
       `ty = ...' instead, this measures 1283 words -- FIVE SHORT. */
    e++;
    e--;
    /* DEVICE `D2': duplicated arm on `h0', 1 row alone (555 -> 554) and -1
       inside the best cell.  THE OCCURRENCE IS THE WHOLE GATE: `h0' is
       assigned by the unconditional `h0 = ha << 16;' above, so it is
       definitely assigned HERE -- but at the FIRST loop's `ty = ...', which
       is the same statement text, `h0' has no value at all and the device
       would be undefined behaviour.  Taken by occurrence index, asserted. */
    if (h0)
    {
        ty = r2 / *(s32 *)D_8001F660;
    }
    else
    {
        ty = r2 / *(s32 *)D_8001F660;
    }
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
            if (func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, &h0, &hs) < 0)
            {
                return 1;
            }
            a.unk_00 += (u16)D_8006CCD8[(dir + 2) & 7];
            a.unk_02 += (u16)D_8006CCE8[(dir + 2) & 7];
            b.unk_00 += (u16)D_8006CCD8[(e + 2) & 7];
            b.unk_02 += (u16)D_8006CCE8[(e + 2) & 7];
            dx -= (u16)D_8006CCD8[dir];
            dy -= (u16)D_8006CCE8[dir];
            if (func_lo16_8001C5E4(&a, &b, 0, &dx, &dy, &h1, &hs) < 0)
            {
                return 1;
            }
            return 0;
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
        /* DEVICE: cancelled pair, 4 rows (592 -> 588).  `dy' was written by
           the func_lo16_8001C5E4 call above, which the `dy -=' below already
           depends on.  THE OCCURRENCE IS THE FIND: in the FIRST loop
           instead, this measures 600 rows -- EIGHT WORSE than no device. */
        dy++;
        dy--;
        cc.unk_00 += (u16)D_8006CCD8[(dir + 2) & 7];
        cc.unk_02 += (u16)D_8006CCE8[(dir + 2) & 7];
        dx -= (u16)D_8006CCD8[dir];
        dy -= (u16)D_8006CCE8[dir];
        if (func_lo16_8001C5E4(&cc, &b, 0, &dx, &dy, &h1, &hs) < 0)
        {
            return 1;
        }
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
}
