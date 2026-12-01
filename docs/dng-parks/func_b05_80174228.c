/* PARK: func_b05_80174228, csrc/ovl_dng_b05.c, agent-b05-4228, 2026-12-01.
   (earlier visit: agent-h202, 2026-11-25; its structural facts are kept under
   INHERITED NOTES, with the three claims this visit DISPROVED marked.)

   TARGET 352 words.  BUILT 352 words -- **WORD-EXACT** -- 12 ALIGNED
   DIFFERENCES.  Inherited state was 355 / 122, and that 122 was never a
   measurement: three surplus words were inflating every bucket.

   PARTITION AT WORD-EXACT (aligndiff --breakdown):
       3 register-only, 3 immediate/displacement, 2 opcode,
       4 position (insert/delete);  9 independent, 3 branch displacement
   ovlverify (positionwise, masked): 352/352 words.

   AND THE STRONGEST STATEMENT ABOUT THIS BODY: the opcode-major histogram
   of candidate minus target is now EMPTY, both for the whole body and for
   all six jal-bracketed regions (every region net 0, all five jal deltas
   +0).  The instruction MULTISET is the target's, region by region.  The 12
   rows are register choices, two immediates, and one swapped pair inside the
   `t->v0 + 2' gate -- nothing is missing and nothing is extra.

   TWO CLUSTERS LEFT, both named and both measured to death: the `-0xA0'
   loop-invariant (5 rows, which I argue below is UNREACHABLE by spelling,
   with the loop.c arithmetic) and one cse fold in the `t->v0 + 2' gate
   (7 rows, where keeping the fold is worth 13 rows elsewhere).

   1 member, 352 words (tools/decomp/dngfam.py) -- no replication value.

   ===================================================================
   HOW THE THREE WORDS WERE FOUND -- two derivations, no read-through
   ===================================================================

   1. OPCODE-MAJOR HISTOGRAM, candidate minus target, DECODED FROM THE WORD
      AND NOT FROM THE MNEMONIC TEXT.  objdump prints `li'/`move' where the
      listing prints `addiu'/`addu', so a text histogram reads
      `li +15 / addiu -14 / move +9 / addu -8' and hides everything else.
      Decoded from the encoding, the whole body read
          addiu +1  addu +1  lbu +1  lhu -1  lui +1  sll +1  sra +1  sw -2
   2. JAL PAIRING -- five calls each side, running delta
          #0 +0   #1 +0   #2 -5   #3 -5   #4 -5
      so FIVE WORDS SHORT between RotTransPers and func_800666F4 and EIGHT
      WORDS LONG after func_80066460.  Taking the histogram PER JAL-BRACKETED
      REGION turned 122 rows into four localised faults:

      | region                      | net | cause                            |
      | 0: entry .. 800DBA90        |  +0 | `addu'+1/`sw'-1: `z = 0' is a    |
      |                             |     | move here, a store to 0x90 there |
      | 2: RotTransPers .. 800666F4 |  -5 | the target's `z' spill traffic   |
      | 5: 80066460 .. return       |  +8 | +4 reloading `z*4' from 0x98 and |
      |                             |     | rematerialising &D_80083160 twice|
      |                             |     | +2 a re-read of tex[3]           |
      |                             |     | +2 a sign extension of a quotient|

   **THE PER-REGION SPLIT IS THE WHOLE TRICK.** The `lw' and `nop' counts
   CANCEL in the whole-body histogram (-3 in region 2, +3 in region 5) and are
   invisible there; per region they point straight at the spill that moved.

   ===================================================================
   THE ELEVEN CHANGES, IN THE ORDER THEY PAID
   ===================================================================

   (A) HOLD `*(u8 *)&tex[3]' IN A LOCAL -- 2 words.  The target loads it ONCE
       (`lbu $v0, 0x16($sp)') and reuses the register for both the `t->v3'
       store and the `>= 2' gate.  Reusing the dead `ux' is worth 2 words; a
       NEW local `tv' only 1 (354).  AND THE COMPARE MUST BE UNSIGNED: the
       target's gate is `sltiu $v0, $v0, 0x2'.  A u8 read into an `s32' local
       compared `>= 2' is a SIGNED compare (`slti') -- cc1psx does not narrow
       it on range -- so it is `if ((u32)ux >= 2)'.  3 rows, no words.

   (B) `k' MUST NOT BE UPDATED BY THE SECOND DIVISION -- 2 words.  Written
       `k += (s16)tex[2] / 0x17;  t->u2 = t->u3 = k;' the quotient gains a
       `sll 16'/`sra 16' pair before the `addu'.  Written
       `t->u2 = t->u3 = k + (s16)tex[2] / 0x17;', with `k' left at its
       `t->u0'/`t->u1' value and dead afterwards, the pair is gone.
       THE CAST SPELLING IS NOT THE LEVER: `(s32)(s16)tex[2]' measures
       exactly the same 354 as `(s16)tex[2]'.

   (C) THE SPILL-SLOT ORDER IS THE DECLARATION ORDER -- 6 rows.  The body was
       spilling `svp' to 0x90 and `z' to 0x94, the target's pair being the
       other way round.  reload1's `alter_reg' walks pseudos in REGNO order
       and a local's regno is fixed by `expand_decl' -- by WHERE IT IS
       DECLARED.  `s32 z;' above `SVECTOR *svp;', nothing else: 146 -> 140.
       (At the very top of the block it is also 140, so only the order
       relative to `svp' matters.)

   (D) REMOVE THE `do { } while (0)' AGAIN -- 30 rows.  See THE ALLOCATION
       FLIP below; this is the single most instructive number in the visit.

   (E) `s16 j', NOT `s32 j' -- 51 rows, 110 -> 59.  `j' holds `w + mn' and
       then `j + span/0x17', and every use is a 16-bit store (`t->x0'..
       `t->x3'; plus `arr[0xB+-i]' until change (I) removed that use).
       Declared `s16' the whole chain is HImode, so the target's
       `lhu $a0, 0x8C($sp)' read of `w' appears instead of a full `lw'.
       No sweep proposed it: widthsweep had never been run on a word-exact
       body of this function, and on the 355-word body it could not be.

   (F) `t->v0 = t->v2 = 0;' AFTER `t->u2 = t->u3 = ...', not before -- 2 rows.
       stmtsweep cannot find this: it moves only SIMPLE assignments and this
       is a chained one, so it reports "5 movable assignment(s)" and never
       considers it.

   (G) `m = t->v0 + 2;' BEFORE `t->v3 = ux;' -- 13 rows (44 -> 31).  This is
       what moves `m' from $a1 to $a0 and with it `span' from $a2 to $a1,
       a 10-row systematic cluster of its own.
       NOTE WHAT IT COSTS, because the next agent will see it: with no store
       between `t->v0 = t->v2 = 0;' and this read, cse folds `t->v0' to 0 and
       emits `li $a0, 2' where the target has `lbu $v1, 0xD($s0)' +
       `addiu $a0, $v1, 0x2'.  Four of the twelve remaining rows are that
       fold.  Every arrangement that restores the re-read is WORSE -- 18, 22,
       25, 26, 29, and two at 353 words.  See the ladder.

   (H) WIDTHS: `u16 ux', `u16 uy', `s16 k' -- 11 rows (59 -> 48 alone), and
       they also closed the whole `ay'/`uy' register swap.  widthsweep.

   (I) DROP THE `j' TEMP IN THE TAPER LOOP -- 5 rows.
       `arr[0xB - i] = arr[0xB + i] = (s16)arr[0xC - i] >> 1;' instead of
       `j = (s16)arr[0xC - i] >> 1; arr[0xB - i] = arr[0xB + i] = j;'.
       The target materialises `0xB' BEFORE `0xC' ($a3 = 0xB, $a2 = 0xC) and
       computes `0xB - i' before `0xC - i'.  With the `j' temp the source's
       first mention of a constant is `0xC'; without it `expand_assignment'
       expands the LVALUE address (`arr[0xB + i]') before the RHS, so `0xB'
       comes first.

   (J) CUT `w's EXPRESSION IN TWO, AND THE CUT POINT AND THE NAME BOTH
       MATTER -- 10 rows (26 -> 16).  `w = (arr[i] - abs(0xB-i)) * 2 +
       ((e[0x18] << 2) + 0x5C)' becomes two statements:
           cut after the subtraction, into `ay'        25
           cut after the `* 2',       into `ay'        22
           cut after the `* 2',       into a NEW local 26
           cut after the `* 2',       into `q'         16   <-- this one
       `ay' is live in the RotTransPers loop, so it drags that block's
       `lh'/`lhu' pair out of alignment (6 rows).  `q' is right because its
       other value (`span * i / 0x17') is in the SAME loop iteration, so the
       merged quantity has the live range the target's has.

   (K) ...AND THEN THE OPPOSITE, FOR THE OTHER HALF -- 4 rows (16 -> 12 in
       two steps), and this is the pair of (J) that a single-pass reading
       would have missed.  Splitting `(e[0x18] << 2) + 0x5C' into its own
       statement is row-NEUTRAL at 16 whichever existing local holds it
       (`m', `span', `ax' all 16), but it turns that block's 4 rows from a
       position fault into a pure register permutation, because `fold'
       reassociates `q + (X + 0x5C)' into `(q + 0x5C) + X' and only a
       separate statement stops it.  Give that half a FRESH single-use local
       (`nb') and it is 15: the `+0x5C' is then computed IN PLACE in $v0 as
       the target does, because a single-use quantity can be tied to the
       dying `X << 2' temp while `m' -- which also holds `t->v0 + 2' later --
       cannot.  **AND THEN RE-TEST THE OTHER HALF:** with `nb' in place, the
       fresh local that was WORSE for the `* 2' half (26 against `q's 16) is
       now BETTER -- `na' measures 12 against `q's 15.  Two holder choices
       that are individually wrong in opposite directions and right together.

   ===================================================================
   THE ALLOCATION FLIP, AND WHY ITS DEVICE IS NOT IN THE BODY
   ===================================================================

   `z' vs `z*4' for $fp was the whole structure of the word fault, and it is
   ELEVEN PRIORITY POINTS.  On the inherited body, read off `-dg'/`-dl'
   (tools/decomp/dump.sh), global.c's allocno_compare
   (floor_log2(refs)*refs*10000/live_length) gave

       pseudo  92 = `z'    15 refs / 270 live  ->  1666
       pseudo 307 = `z*4'   8 refs / 145 live  ->  1655

   so `z' outranked `z*4' by 11 out of 1666, took $fp, and `z*4' spilled to
   0x98 -- which costs two reloads AND two `lui'/`addiu' rematerialisations
   of &D_80083160, because each reload clobbers the $t0 the target keeps the
   pointer in.  `do { } while (0)' around the `addPrim' statement lifts the
   two `z*4' references from loop_depth 3 to 4 (flow.c:2128), refs 8 -> 10,
   priority 1655 -> 2069, and regions 0..4 all went to net 0 in that one
   change.

   **BUT THE DEVICE IS NOT IN THE FINAL BODY, AND REMOVING IT IS WORTH 30
   ROWS.**  Once (B) and (C) had landed, the do-while measured 352/140 and
   the SAME BODY WITHOUT IT measures 352/110: the flip then happens on its
   own, and the device had OVERSHOT -- at 2069 `z*4' outranked `e' (1737)
   too, so it took $s7 and `e' took $fp, the reverse of the target's pair.
   The attainable window is narrow: `z*4' must land strictly between `z'
   (1666) and `e' (1737), which at live 142 means refs exactly 8.
   `z' is spilled to 0x90 and `z*4' lives in $fp in the final body, which is
   the target's arrangement, with no device at all.

   ===================================================================
   LADDER -- every change measured ALONE, on the body named
   ===================================================================

   | change                                                  | on  |words|rows|
   | park as inherited                                       |  -  | 355 | 122|
   | hold `*(u8 *)&tex[3]' in `ux', `if (ux >= 2)'            | park| 353 | 138|
   | same but in a NEW local `tv' instead of `ux'             | park| 354 | 123|
   | `if ((u32)ux >= 2)'                                      | 353 | 353 | 135|
   | + `do { } while (0)' around the `addPrim'                | 353 | 354 | 147|
   | + fold the 2nd division into the `t->u2/u3' store        | 354 | 352 | 146|
   | + `s32 z;' declared above `SVECTOR *svp;'                | 352 | 352 | 140|
   | + REMOVE the do-while again                              | 352 | 352 | 110|
   | + `s16 j' instead of `s32 j'                             | 352 | 352 |  59|
   |   `mx = (uy << 16) | mx' instead of `mx |= uy << 16'     |  59 | 352 |  59|
   |   `uy' read BEFORE `ay' (statement order)                |  59 | 352 | 114|
   |   `s32 uy;' declared before `s32 ay;'                    |  59 | 352 |  59|
   |   -0xA0 hand-hoisted into a local before the `for'       |  59 | 351 |  73|
   |   -0xA0 hand-hoisted into a local before the `while'     |  59 | 351 |  73|
   | + `t->v0 = t->v2 = 0;' moved after `t->u2 = t->u3 = ..'  |  59 | 352 |  57|
   | + `u16 ux', `u16 uy', `s16 k' (widthsweep)               |  57 | 352 |  44|
   |   swap the two addends of the `w = ...' expression       |  57 | 352 |  58|
   | + `m = t->v0 + 2;' before `t->v3 = ux;'                  |  44 | 352 |  31|
   |   `t->v0 = t->v2 = 0;' above `t->u2 = ..' as well        |  31 | 353 |  38|
   | + drop the `j' temp in the taper loop                    |  31 | 352 |  26|
   |   `__builtin_abs(i - 0xB)' instead of `(0xB - i)'        |  26 | 351 |  28|
   |   `* 4' instead of `<< 2' on `e + 0x18'                  |  26 | 352 |  26|
   |   hoist `arr[i]' alone into `ay' / into `ax'             |  26 | 352 |  24|
   |   hoist `arr[i]' into `ay' + `e+0x18 << 2' into `q'      |  26 | 352 |  24|
   |   hoist `arr[i] - abs(...)' into `ay'                    |  26 | 352 |  25|
   | + hoist `(arr[i] - abs(...)) * 2' into `ay'              |  26 | 352 |  22|
   |   the same hoist into a NEW local `aw'                   |  26 | 352 |  26|
   | + the same hoist into `q' instead of `ay'                |  22 | 352 |  16|
   | + split `(e+0x18 << 2) + 0x5C' into its own stmt (`m')   |  16 | 352 |  16|
   |   the same split into `span' / into `ax'                 |  16 | 352 |  16|
   |   `w = m + q' instead of `w = q + m'                     |  16 | 352 |  16|
   |   the `m' statement BEFORE the `q' statement             |  16 | 352 |  23|
   |   `m = X << 2; m += 0x5C;' as two statements             |  16 | 352 |  17|
   |   `w = 0x5C + (X << 2) + q' (no parens)                  |  16 | 352 |  19|
   |   `w = ((X << 2) + 0x5C) + q'                            |  16 | 352 |  19|
   |   swap the `(i & 1)' arms of the vz if/else              |  16 | 352 |  17|
   |   `t->v3 = ux;' before `m = t->v0 + 2;'                  |  16 | 352 |  18|
   |   as above + an explicit `ay = t->v0;' local             |  16 | 352 |  22|
   |   `t->v0 = t->v2 = 0;' between `ux = ..' and `t->v3 = ..'|  16 | 352 |  26|
   |   -0xA0 in a local with a DEAD SECOND SET (`nz = i')     |  16 | 353 |  36|
   |   the same with `nz = 0'                                 |  16 | 353 |  36|
   | + that split into a FRESH single-use local `nb'          |  16 | 352 |  15|
   |   `w = nb + q' instead of `w = q + nb'                   |  15 | 352 |  15|
   | + the `* 2' hoist into a FRESH local `na' as well        |  15 | 352 |  12|
   |   `t->v3 = ux;' before `m = t->v0 + 2;' (re-tested)      |  12 | 352 |  25|
   |   zero-store above `t->u2' + explicit `ay = t->v0'       |  12 | 352 |  18|
   |   the same with a fresh local `nc' instead of `ay'       |  12 | 352 |  29|
   | BEST, this park's body                                   |     | 352 |  12|

   ===================================================================
   WHAT IS LEFT, 12 rows, in two clusters
   ===================================================================

   L1. THE -0xA0 CONSTANT IS HOISTED ONE LOOP TOO FAR -- 3 independent rows
       plus 2 derivative branch displacements.  **I BELIEVE THIS CLUSTER IS
       UNREACHABLE BY SPELLING AND THE ARITHMETIC IS BELOW; it is a result,
       not an unmeasured row.**

       `svp[i].vz = -0xA0' and `svp[i].vz = 0x10' are both invariants of the
       seeding `for'; loop.c moves BOTH out of it (`.loop' dump:
       `Insn 101: regno 125 (life 1) ... moved to 954',
       `Insn 116: regno 129 ... moved to 956').  In the OUTER (`while') pass
       move_movables tests `threshold * savings * lifetime >= insn_count' and
       DOUBLES its own local `insn_count' for every movable already moved
       once (loop.c:1707-1714), so the FIRST of the two passes and the second
       cannot:
           Insn 954: regno 125 (life 30), savings 1 halved ...  moved to 967
           Insn 956: regno 129 (life 30), savings 1 halved ... not desirable
       regno 125 is `(set (reg:HI 125) (const_int -160))'.  Hoisted out of
       the `while' it crosses 5 calls, reads 4 refs / 530 live = priority
       150, LAST of 41 allocnos, spills, and reload rematerialises it inside
       the `for' body as `li $t0, -160'.  The target keeps both constants
       inside the `while' ($a3 = -0xA0 at word 26, $a2 = 0x10 at word 27).

       THE ARITHMETIC.  `threshold = (loop_has_call ? 1 : 2) *
       (1 + n_non_fixed_regs)' (loop.c:631) and this loop has calls.  The two
       observed verdicts bracket the loop's insn count:
           threshold*1*30 >= 2*insn_count   (954 passed)
           threshold*1*30 <  4*insn_count   (956 failed)
       so `insn_count' is in (threshold*7.5, threshold*15].  To make 954 fail
       as well I need `insn_count > threshold*15', i.e. ROUGHLY A DOUBLING of
       the while body's pre-combine insn count.  A cancelled `v++; v--;' pair
       adds TWO insns at loop.c time (combine folds them later, so they are
       free in the output) -- about 250 of them would be needed.  There is no
       other C-reachable term: `savings' is already its minimum of 1, and
       `lifetime' is the distance from the hoisted set to the single use.

       ALSO TRIED AND MEASURED:
         * hand-hoisting into a named local (before the `for' or before the
           `while'): 351 words.  cse then propagates the constant into the
           arm, the if/else collapses and two `sh' become one `sw'
           (region-0 histogram: `j' -1, `sh' -1, `sw' +1).
         * the same with a DEAD SECOND SET after the loop, to trip loop.c's
           `n_times_set != 1' gate (loop.c:804): 353 words.  **flow does NOT
           delete the second set**, so the device costs a word -- worth
           recording, because the brief's "a dead second set is free" does
           not hold for a set of a local whose only other set is the loop's
           own invariant.
         * swapping the two arms so `0x10' is the first movable: 17 rows.
           It only mirrors the fault; the hoisted `0x10' spills and is
           rematerialised instead.

   L2. THE `t->v0 + 2' cse FOLD -- 7 rows, 4 of them the fold itself.
           cand 236 lbu $v1,0x16($sp) / 237 li $a0,2 / 238 sltiu / 239 bnez
                240 sb $v1,0x25($s0)  / 241 lbu $v1,0xD($s0)
           tgt  236 lbu $v0,0x16($sp) / 237 lbu $v1,0xD($s0)
                238 sb $v0,0x25($s0)  / 239 sltiu / 240 bnez
                241 addiu $a0,$v1,0x2
       The target reads `t->v0' ONCE at word 237 and uses $v1 in both arms
       across the `t->v3' store; its delay slot holds the `addiu', this
       body's holds the `sb'.  For cse not to fold, a store must separate
       `t->v0 = t->v2 = 0;' from the read -- in the target that is the
       `t->u2'/`t->u3' pair, i.e. the zero store sits ABOVE them.  Every
       spelling of that was measured: 353 words bare (the two arms then read
       `t->v0' twice), 352/18 with an explicit `ay = t->v0' local, 352/29
       with a fresh local, 352/25 with `t->v3 = ux' first.  Keeping the fold
       is worth 13 rows elsewhere (change (G)), so the fold stays.
       NEXT MOVE, if anyone wants these 7: the question is not the fold but
       the DELAY SLOT.  reorg fills it from the insn preceding the branch, so
       what is wanted is a spelling where `m = t->v0 + 2' is the last insn
       before the `bnez' AND the zero store sits above `t->u2' without
       costing the second `lbu'.  I did not find one in nine measurements.

   ===================================================================
   SWEEPS -- all five, on five successive word-exact bodies
   ===================================================================
   | body     | width | stmt | part | dev                 | ref  |
   | 59 rows  |  -11  | none | none | -9 but UB, REJECTED | n/a  |
   | 31 rows  | none  | none | none | none                | none |
   | 24 rows  | none  | none | none | none                | none |
   | 16 rows  | none  | none | none | none                | none |
   | 12 rows  | none  | none | none | none                | none |

   THE devsweep FIND ON THE 59-ROW BODY IS UNSAFE AND MUST NOT BE RELANDED:
   `if (m) { svp = sv; } else { svp = sv; }' measures 50 rows against 59, and
   `m' is assigned only inside the inner drawing loop while `svp = sv;' is
   before the `while' -- so the condition reads an UNINITIALISED local.  That
   is exactly the trap in the brief's duplicated-arm section.  Not used.

   EVERY ONE OF THE ELEVEN CHANGES ABOVE EXCEPT (H) WAS FOUND BY HAND, from
   the per-region histogram and the residue rows; the five sweeps between
   them found (H) and nothing else, across five bodies.  On this function the
   sweeps' value was confirming the negatives.

   ===================================================================
   INHERITED NOTES from agent-h202 -- structural, still load-bearing
   ===================================================================

     NO TWIN. dngtwin finds nothing at 0.70; xsibs lists this stub not at
     all. dngcallee.py gives func_s68_80024B20 and func_s36_80024798 at 5 of
     7 symbols; func_s36_80024798 (csrc/ovl_dng_s36.c) is the right SKELETON
     -- the chain walk off p - 8, the +0x8D0 prim cursor and the inlined
     addPrim come from it. func_800DBA90's record layout came from
     csrc/ovl_dungeon_800D50FC.c and from the landed func_b04_801743EC.

     WHAT IT DOES. A 23-segment semi-transparent beam, drawn once per node of
     the tag chain off p - 8. Per node: seed four SVECTORs as a 0x80-wide,
     0xB0-deep quad (vx +/-0x40, vy 0, vz 0x10 or -0xA0 by parity), rotate
     them in place through func_800DBA90 with the view's -0x80083160+0xC8 yaw
     and the node's first 8 bytes as the translation, RotTransPers all four
     while accumulating (z - 8) and tracking a packed min/max xy box, average
     the depth by 4, build a 23-entry symmetric half-width taper from the
     node's +0xE halfword, and if the averaged depth is under 0x1E0 emit 23
     POLY_FT4s whose grey ramps with the taper, whose u-span is i/23 of the
     texture width and whose x-span interpolates the box, inserting each on
     OT row `depth'.

     THE MIN/MAX BOX IS NOT A DVECTOR. The target keeps both halves of each
     corner in ONE REGISTER ($s2 = min, $s3 = max) and inserts the halves
     with `and'/`or'. A psyq DVECTOR (two shorts, align 2) is BLKmode here --
     layout_type refuses a non-BLK mode for a RECORD whose TYPE_ALIGN is
     under its size with STRICT_ALIGNMENT on -- so `DVECTOR mn' goes on the
     STACK. The same fact puts `xy' at a 4-byte slot: as a `DVECTOR' it is a
     BLKmode temp that assign_stack_temp rounds to BIGGEST_ALIGNMENT = 8, so
     the frame comes out 0xD8 instead of 0xC8. `s32 xy' read through
     `*(s16 *)&xy' lands at 0x88 with `w' at 0x8C, the target's frame exactly.

     FRAME, read off the listing and reproduced: 0x10 outgoing args, `u16
     tex[4]' at 0x10, `SVECTOR sv[4]' at 0x18, `u8 rec[0x20]' at 0x38,
     `u16 arr[0x18]' at 0x58, `s32 xy' at 0x88, `s32 w' at 0x8C (both
     address-taken via RotTransPers), THREE SPILL SLOTS at 0x90/0x94/0x98,
     and ten saves at 0xA0..0xC4.

     (1) AN 8-BYTE `memcpy' FROM A NAMED ARRAY COMES OUT ALIGNED.
     `memcpy(dst, D_b05_8017087C, 8)' emits `lw'/`sw', not the target's
     `lwl'/`lwr', while the SAME call at 0x20 bytes emits `lwl'/`lwr'.
     expr.c's `emit_block_move' takes the `move_by_pieces' path when
     `move_by_pieces_ninsns(size, align) < MOVE_RATIO', and that function
     RAISES align to MOVE_MAX. Routing the source through a `u8 *' LOCAL
     (`s = (u8 *)D_b05_8017087C; memcpy(tex, s, 8);') forces
     get_pointer_alignment to 1 and restores the unaligned pair.

     (2) THE `while' BODY MUST READ THE PARAMETER INTO ITS OWN CURSOR
     (`e = p'). Without it `p' stays in a callee-saved register: 341 / 237.

     (3) THE SVECTOR ARRAY IS REACHED THROUGH ONE POINTER LOCAL (`svp').
     Indexing the array directly makes two pseudos and two spill slots.

     (4) THE mn/mx SEEDING IS AFTER func_800DBA90(rec). $s2/$s3 are
     callee-saved so the `andi' halves hoist across the call on their own;
     seeding before the call puts all six words before it.

     (5) THE +0x25 V GATE IS ASSIGN-THEN-OVERWRITE, not if/else. The
     target's `addiu $a0, $v1, 0x2' sits in the `bnez' DELAY SLOT.

     *** DISPROVED BY THIS VISIT ***
     - "VERDICT: ALLOC with a 3-word surplus ... what is left is ONE
       allocation decision that cascades plus a handful of schedule rows."
       The allocation decision was real, but it was not the only word fault:
       two surplus words were a re-read of `tex[3]' and two more a sign
       extension on the second quotient.  Fixing the allocation ALONE takes
       the body to 354, not to 352.
     - "the body is 3 words short because the spilled form costs a `lw'/`sw'
       pair at the `+=' site."  It is 3 words LONG, and the spilled form is
       the TARGET's, not this body's.
     - "`z' scores roughly 3*8/350 = 0.069 against `z * 4''s 2*5/170 =
       0.059."  Both operands' refs and lengths were wrong.  The dump reads
       15/270 and 8/145, i.e. 1666 against 1655 -- the right order of
       magnitude but a much tighter margin, and that margin is why one
       `do { } while (0)' overshoots it by 400 points.

   ===================================================================
   L1 ADDENDUM: THE ONE ROUTE I COULD NOT MAKE FREE
   ===================================================================
   `moved_once' is allocated ONCE PER FUNCTION (loop.c:408), not per loop, so
   `insn_count *= 2' fires in the OUTER pass for every movable whose pseudo
   an INNER pass already moved.  The outer movables list is in while-body
   insn order and reads
       43(regno 141, not moved_once) , 954(125) , 956(129) , 161 , 178 , ...
   so 954 is the FIRST moved_once entry, doubles `insn_count' once, and
   passes; 956 doubles it again and fails.  **If any moved_once movable were
   recorded BEFORE 954, `insn_count' would already be 2*base at 954's turn,
   954 would face 4*base and fail, 956 would face 8*base and fail, and BOTH
   constants would stay inside the `while' -- which is exactly the target.**
   The two other invariants hoisted out of the same `for' (insns 951 and 952,
   regnos 142 and 117, from `w' and `-w') ARE moved_once and ARE emitted
   before 954, but they are not outer movables at all because their sources
   read `w', a stack MEM written inside the `while'.
   So the requirement is: ONE MORE CONSTANT INVARIANT IN THE SEEDING `for',
   recorded before insn 101, whose source is invariant at the `while' level.
   The only constants in that part of the loop body are the `2' of `i < 2'
   (an `slti' immediate, no pseudo) and the `0' of `svp[i].vy = 0' (`$zero',
   no pseudo), so making one costs an instruction, and the body is already
   word-exact.  That is why I call this cluster unreachable rather than
   unmeasured -- but the route above is precise, and if a later change to
   this body happens to add such a movable for free, these 5 rows go with it.

   DECLARATIONS
   void func_800DBA90(u8 *);
   extern const u8 D_b05_8017087C[];
   END DECLARATIONS
*/
s32 func_b05_80174228(u8 *p, UnkVec *vv)
{
    Unk80083160 *g;
    u16 tex[4];
    SVECTOR sv[4];
    u8 rec[0x20];
    u16 arr[0x18];
    s32 xy;
    s32 w;
    POLY_FT4 *t;
    UnkNode *n;
    s32 z;
    SVECTOR *svp;
    u8 *e;
    u8 *s;
    s32 mn;
    s32 mx;
    s32 i;
    s16 j;
    s16 k;
    s32 m;
    s32 ax;
    u16 ux;
    s32 ay;
    u16 uy;
    s32 span;
    s32 q;
    s32 na;
    s32 nb;

    s = (u8 *)D_b05_8017087C;
    memcpy(tex, s, 8);
    g = &D_80083160;
    z = 0;
    svp = sv;
    while (1)
    {
        e = p;
        w = 0x40;
        for (i = 3; i >= 0; i--)
        {
            svp[i].vx = w;
            if (i < 2)
            {
                svp[i].vx = -w;
            }
            svp[i].vy = 0;
            if ((i & 1) != 0)
            {
                svp[i].vz = -0xA0;
            }
            else
            {
                svp[i].vz = 0x10;
            }
        }
        *(s16 *)(rec + 0x8) = *(s16 *)(rec + 0xA) = 0;
        *(u8 **)rec = (u8 *)svp;
        *(u8 **)(rec + 0x4) = (u8 *)svp;
        *(s16 *)(rec + 0xC) = -*(u16 *)((u8 *)g + 0xC8);
        memcpy(rec + 0x10, e, 8);
        *(s16 *)(rec + 0x18) = 4;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
        mn &= 0xFFFF;
        mn |= 0x75300000;
        mn &= 0xFFFF0000;
        mn |= 0x7530;
        mx &= 0xFFFF;
        mx |= 0x8AD00000;
        mx &= 0xFFFF0000;
        mx |= 0x8AD0;
        for (i = 3; i >= 0; i--)
        {
            z += RotTransPers(&svp[i], &xy, (long *)&w, (long *)&w) - 8;
            ax = *(s16 *)&xy;
            ux = *(u16 *)&xy;
            if ((s16)mx < ax)
            {
                mx &= 0xFFFF0000;
                mx = ux | mx;
            }
            else if (ax < (s16)mn)
            {
                mn &= 0xFFFF0000;
                mn = ux | mn;
            }
            ay = *(s16 *)((u8 *)&xy + 0x2);
            uy = *(u16 *)((u8 *)&xy + 0x2);
            if ((mx >> 16) < ay)
            {
                mx &= 0xFFFF;
                mx |= uy << 16;
            }
            else if (ay < (mn >> 16))
            {
                mn &= 0xFFFF;
                mn |= uy << 16;
            }
        }
        z >>= 2;
        arr[0xB] = *(u16 *)(e + 0xE);
        for (i = 1; i < 0xC; i++)
        {
            arr[0xB - i] = arr[0xB + i] = (s16)arr[0xC - i] >> 1;
        }
        if ((u32)z < 0x1E0)
        {
            for (i = 0; i < 0x17; i++)
            {
                t = (POLY_FT4 *)*(u32 *)(g->unk_00 + 0x8D0);
                *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x28;
                na = (*(s16 *)&arr[i] - __builtin_abs(0xB - i)) * 2;
                nb = (*(s16 *)(e + 0x18) << 2) + 0x5C;
                w = na + nb;
                if (w < 0)
                {
                    w = 0;
                }
                t->r0 = t->g0 = t->b0 = *(u8 *)&w;
                SetPolyFT4(t);
                SetSemiTrans((u8 *)t, 1);
                t->tpage = GetTPage(2, 1, 0x340, 0x100);
                k = i * (s16)tex[2] / 0x17;
                t->u0 = t->u1 = k;
                t->u2 = t->u3 = k + (s16)tex[2] / 0x17;
                t->v0 = t->v2 = 0;
                ux = *(u8 *)&tex[3];
                m = t->v0 + 2;
                t->v3 = ux;
                if ((u32)ux >= 2)
                {
                    m = t->v0 + t->v3;
                }
                t->v1 = t->v3 = m;
                span = (s16)mx - (s16)mn;
                q = span * i / 0x17;
                w = q;
                if (i < 0xB)
                {
                    w = q + *(s16 *)(e + 0xA);
                    if ((span >> 1) < w)
                    {
                        w = span >> 1;
                    }
                }
                else if (i >= 0xC)
                {
                    w = q - *(s16 *)(e + 0xA);
                    if (w < (span >> 1))
                    {
                        w = span >> 1;
                    }
                }
                j = w + mn;
                t->x0 = t->x1 = j;
                j += span / 0x17;
                t->x2 = t->x3 = j;
                t->y0 = t->y2 = arr[i] + (mn >> 16);
                t->y1 = t->y3 = arr[i] + (mx >> 16);
                addPrim((u32 *)(g->unk_00 + 0xB0) + z, t);
            }
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
