/* func_s23_800246BC -- PARKED at 467 words against a 467-word target (WORD
   COUNTS NOW EQUAL), 23 aligned differences (tools/decomp/aligndiff.py), which
   tools/decomp/ovlverify.py reports as 24 differing (masked) on the real unit
   copy -- its position-by-position compare double-counts one transposed pair,
   as the brief warns; aligndiff's 23 is the honest figure.
   agent a322, 2026-11-30.  Previous state: 459 words / 88 rows (agent h152,
   batch 35) -- the EIGHT-WORD deficit is closed and 65 of the 88 rows are gone.
   Residue partition: 7 rows in case 0's head, 4 in the then arm, 12 in case 4.

   dngfam.py: 1 member, 467 words.  The other SEVEN functions of ovl_dng_s23
   all LANDED, so every symbol, signature and idiom below is corroborated by a
   landed body in the same unit.

   WHAT IT IS.  The 0x212 sprite family's state machine, and the owner of
   jtbl_s23_80024008.  It bumps the instance's +0x10 frame counter and
   dispatches on the +0xA state.  Seven real arms, case 0 falling through into
   case 1, the range check's `beqz' going to the common tail.  (All of the
   previous header's structural findings -- the table shape, the frame layout,
   `e' being a two-element array because of the 8-byte BLKmode alignment
   round, the three inverted gates, the four really-distinct FAIL blocks, the
   in-place two-word abssi2 -- still hold and are NOT repeated here.  They were
   all confirmed by this agent's measurements.)

   ======================================================================
   THE FOUR CHANGES THAT CLOSED 64 ROWS AND ALL EIGHT WORDS
   ======================================================================

   1. SIX WORDS AND 18 ROWS: THE TWO THEN-ARM TABLE BASES SHARE ONE LOCAL,
      WHICH GIVES THAT PSEUDO A SECOND SET AND UNGLUES ITS %lo.
      The old header's item 1 diagnosed the right fault -- in the
      `(u16 at u+0x1E | 0x2000) != 0' arm the target's table-base and index
      registers are $v1/$v0 and the park's were $v0/$v1, which made the two
      arms' tails byte-identical so jump2 cross-joined six words away -- but
      its stated mechanism ("the index pseudo must be born before the
      table-base pseudo") is WRONG, and nine spellings had been measured
      against it.  Birth order was already right in the park's own body.
      The real cause is docs/matching-levers.md,
      "`birthing_insn_p' GLUES A %hi/%lo PAIR TO ITS CONSUMER":
      a symbol-address pseudo set ONCE is bumped to LAUNCH_PRIORITY by
      adjust_priority, so sched1 schedules the lui/addiu pair immediately
      before its consumer.  Its live range is then 3 half-insns long, its
      QTY_CMP_PRI (floor_log2(refs)*refs*size/(death-birth), local-alloc.c:1693)
      is 2*4/3 = 26666 -- the highest in the block -- and it is allocated FIRST
      and takes $v0 outright.  The escape in that lever entry is a second set
      that does real work, and here it comes free from giving both lookups
      ONE base local:

          tb = (s32)D_8006CCD8;
          k  = (*(u16 *)(g + 0x2A) >> 8) & 0xE;
          *(s16 *)(p + 0x16) = D_80082E80[0x24] + *(u16 *)(k + tb);
          tb = (s32)D_8006CCE8;
          k  = (*(u16 *)(g + 0x2A) >> 8) & 0xE;
          *(s16 *)(p + 0x18) = D_80082E80[0x25] + *(u16 *)(k + tb);

      `tb' then has two sets, the %lo is no longer birthing, the pair floats,
      its priority drops below the index chain's, local-alloc hands $v0 to the
      INDEX, the two arms' tails stop being identical and the six cross-joined
      words come back.  459 w / 88 rows -> 465 w / 70 rows.
      MEASURED AND REJECTED on the way there, all on the park's own body:
          `tb += k' as the accumulator (the lever's literal spelling)
                          459 w / 84 -- right COLOURS, wrong TIE: the addu's
                          dest ties to the accumulator, so it lands in the
                          base's register instead of the index's
          only the first lookup through `tb'            459 w / 87
          only the second lookup through `tb'           459 w / 85
          `u8 *tb' instead of `s32 tb', both lookups    459 w / 84
          index as the accumulator (`tb = k; tb += sym') 460 w / 88
      `(tb + k)' vs `(k + tb)' and `tb' assigned before vs after `k' are all
      FREE at the final score.

   2. FOUR WORDS AND 11 ROWS: THE FIRST TWO abs() OPERANDS NEED
      `*(volatile s16 *)', AND THE THIRD MUST NOT HAVE IT.
      The target reads q+0x2 and q+0x6 as `lhu' + `sll 16' + `sra 16' and
      q+0xA as a plain `lh'.  combine folds the HImode load into the following
      extendhisi2 whenever a LOG_LINK joins them, and the only things that
      break that link are a store or a call strictly between the two insns
      (combine.c:942 `INSN_CUID (insn) < last_call_cuid', and :10506
      `if (code == MEM && mem_last_set > from_cuid) return 1;' reached through
      can_combine_p's `use_crosses_set_p').  In this body the two loads and
      their sign extensions sit in the join block of the five-way guard chain
      with nothing between them, so EVERY plain spelling folds.  Measured, all
      on the park's own body, all 459 w / 88 rows -- i.e. all producing `lh':
          `s16 x = *(u16 *)(q + 0x2)' then `abs(x - ...)'   (the parked form)
          `(s16)*(u16 *)(q + 0x2)' inline
          `s32'/`u32'/`u16' locals with an `(s16)' cast at the use
          fresh locals instead of the shared `x'/`y'
          a `u16' COMPONENT_REF through a cast struct pointer, with `(s16)'
            -- docs/matching-levers.md:56462 says this does NOT fold; on this
            body it DOES.  That entry has now been corrected three times.
          `((u16 *)q)[1]' with `(s16)'
          `x++; x--;' after the load (combine deletes the pair and the
            decrement it makes to reg_n_sets, so nothing survives to block it)
      A standalone probe (12 spellings, tools/cdkgcc -S) found exactly three
      shapes that keep the triple: an intervening STORE, an intervening CALL,
      and a duplicated-arm `if (v) { x = ...; } else { x = ...; }' (the block
      boundary, docs/matching-levers.md:20385).  None of the three can be
      spelled in this block without also moving the stores:
          both loads hoisted above the three abs, v[2] computed FIRST (so the
            v[2] store falls between the loads and their uses)
                                                   467 w / 81 rows
            -- the right word count, but abs() branches so the three v[]
               stores cannot be re-ordered back: the emitted order becomes
               v[2], v[0], v[1].
          both loads hoisted, source order v[0] v[1] v[2]
                                                   465 w / 63 rows
            -- only the SECOND site gets the pair, because the v[0] store is
               between y's load and y's use and nothing is between x's.
          duplicated arm `if (p)' around x's load   465 w / 65 rows
      So the device stands.  CONTROLS, all on the 24-row body:
          no volatile at all                      463 w / 37 rows (4 SHORT)
          volatile on q+0x2 only                  465 w / 32 rows (2 short)
          volatile on q+0x6 only                  465 w / 32 rows (2 short)
          volatile on q+0xA as well (all three)   469 w / 30 rows (2 LONG)
          volatile moved to the `b' side instead  467 w / 32 rows
          `(s16)*(volatile u16 *)' vs `*(volatile s16 *)'
                                                  BYTE-IDENTICAL (checked by
                                                  dumping both streams)
      The two sites are additive at two words each, the third site is a
      two-word regression, and the `b' side is the wrong side -- which is what
      distinguishes a real mechanism from "any volatile helps".  No UB: these
      are ordinary volatile-qualified reads of a frame local.
      THE NEXT AGENT'S BEST SHOT AT REMOVING IT is a source order that puts a
      store between the loads and the first two abs while keeping the v[]
      stores in the order v[0] v[1] v[2]; the 467 w / 81 row cell above shows
      the word count is reachable without volatile.

   3. 25 ROWS: `h' MUST BE TWO LOCALS, NOT ONE.
      The old header's "THE 0xA0 AND 0xA00000 ADDENDS EACH NEED A LOCAL" is
      right about needing a local and wrong about it being the SAME local.
      One `s32 h' serving both `*(s16 *)(b + 0xA) + 0xA0' and
      `b->unk_08 + 0xA00000' is one quantity spanning the abs block, the max
      loop and both divisions; splitting it into `h2' (the 0xA0 addend) and
      `h' (the 0xA00000 addend) took 467 w / 55 rows -> 467 w / 30 and cleared
      the whole division block's register permutation.
      Widths of the second local, all on that body:
          s32 / u32   30 rows   <- kept
          u16         35 (468 w)      s16  42 (469 w)
          u8          37 (468 w)      s8   42 (469 w)
      NOTE FOR THE NEXT AGENT: widthsweep will offer `s32 h -> u16 h' on the
      UNSPLIT body (54 rows against 63).  REJECT IT -- it truncates
      `b->unk_08 + 0xA00000', which is a semantic break, and the split gets
      more rows anyway with honest types.

   4. SEVEN ROWS, in four one-line changes:
      * `p[0x1C] = 0;' moved AFTER `*(s16 *)(p + 0xE) = ...' in case 0
        (30 -> 28).  Moving it to the very end of case 0 is 30, i.e. inert.
      * the max loop's comparison written `v[i] > *(s16 *)(p + 0x12)' rather
        than `*(s16 *)(p + 0x12) < v[i]' (28 -> 26).  expand emits operand 0
        first and the target loads `lh $v1, 0x18($a1)' before `lh $v0,
        0x12($s0)'.
      * `p++; p--;' before `q = *(u8 **)(p + 0x0);' (26 -> 24).  refsweep
        found this on round 0 of EVERY body it was run on (88->86, 55->53,
        30->28, 24->23 variants); it is the only device in the body and it
        fixes the prologue's `lw $s1, 0x0($s0)' position.  `q++; q--;' in the
        same place is inert; moving the statement above the +0x10 bump is
        inert.

   ======================================================================
   WHAT IS STILL WRONG -- 24 rows, THREE independent groups, no word delta
   ======================================================================

   A. CASE 0'S HEAD, 7 rows (aligned rows 25,26,28,30/31,31,32,33).
      Everything from word 35 on is identical.  The target is
          lui $t0,%hi(E80) / addiu $t0 / lui $a3,%hi(CCD8) / lw $v0,-0x14($s1)
          / addiu $a3 / lbu $a0,0x24($v0) / lbu $a1,0x25($v0)
          / lui $v0,%hi(814A8) / lw $v0,%lo(814A8)($v0) / lbu $a2,0x24($t0)
      and mine is the same ten words with `w' in $v1 instead of $v0 and the
      814A8 pair floated to the TOP of the block.
      DIAGNOSED FROM THE DUMPS, not guessed.  sched1 ALREADY emits the
      target's order -- `tools/decomp/sched.py <file> FUNC --sched1' on block 3
      schedules insn 38 (`w = *(u8 **)(q - 0x14)') first and the
      %hi/%lo pair (insns 40, 43) immediately before their consumer, exactly
      like the ROM.  The fault is that ONE of w's two argument loads (insn 93,
      `lbu -> $a1') is launched into a slot AFTER that pair, so w's quantity
      (reg 86, 3 refs / 12 insns, block-local) OVERLAPS the pair's and cannot
      share $v0.  In the target w dies at word 31 and the %hi is born at 32 --
      DISJOINT, so both take $v0 and sched2 then cannot float the lui, because
      it now has a real dependence on w's death.
      So the lever wanted is "schedule BOTH of w's `lbu's before the 814A8
      pair", and it is a sched1 delay-slot-filling decision.  MEASURED AND
      REJECTED (all 24 rows, i.e. inert, on the final body):
          `k = ...' computed before `w = ...'            24
          w's two bytes hoisted into `s16 w0/w1' locals  24
          `w[0x24]' written `*(u8 *)(w + 0x24)'          24
          `w++; w--;' after w's load                     24
          `k++; k--;' after k                            24
          the call result through an `r' local           24
          `w' merged into `m', `g' or `gg' (cross-value) 24
          D_800814A8 through a fresh single-set `u8 *'
            or `s32' local, or the halfword through a
            `u16 kk' local first                         24
          `w' merged into `u'                            43
          D_800814A8 through `g' (which the then arm also
            sets, so two sets)                           41
          `k' as `(x & 0xE00) >> 8'                      26
          `k' off a `u8' read                            30 (466 w)
          `w += 0x24' with `w[0]'/`w[1]'                 26 (468 w)
          the two table bases through `tb' here too      64
      refsweep, devsweep, widthsweep, stmtsweep and partsweep have all been run
      on this body; widthsweep and stmtsweep come back empty, devsweep offers
      only `if (p)' round `w = *(u8 **)(q - 0x14);' for ONE row.

   B. THE THEN ARM'S TWO %hi/%lo PAIRS, 4 rows (rows 129,130,132,134).
      PURELY POSITIONAL, AND THE REGISTERS ARE ALREADY RIGHT -- which
      aligndiff cannot show you, because it masks the relocated word and
      reports the register.  Dump the stream and compare per symbol:
          target  lui $v0,%hi(814A8) / lui $a0,%hi(E80) / addiu $a0
                  / lw $a1 / lui $v1,%hi(CCD8) / lhu $v0,0x2A($a1) / addiu $v1
          mine    lui $v0            / lui $v1,%hi(CCD8) / addiu $v1
                  / lw $a1 / lui $a0,%hi(E80) / lhu $v0,0x2A($a1) / addiu $a0
      i.e. D_80082E80 is in $a0 and D_8006CCD8 in $v1 in BOTH; only which pair
      gets the first load-delay slot differs.  Both pairs are unpinned in this
      body (change 1 above), so this is a sched2 tie.  MEASURED AND REJECTED:
          E80 hoisted into a single-set `u8 *tc'            25
          `tc' with a cancelled pair                        28
          `tc' assigned twice (two real sets)               25
          two separate base locals `tb'/`tb2'               24
          `(tb + k)' instead of `(k + tb)'                  24
          `g' assigned after `tb'                           24
          `tb' assigned after `k'                           24
          a dummy third set of `tb'                         24
          E80 through an `s32 tc' with `*(u8 *)(tc + 0x24)' 24
          `*(u16 *)(k + tb) + D_80082E80[0x24]' (addend swap) 65 (465 w)
          `*(u8 *)((s32)D_80082E80 + 0x24)'                 40 (466 w)
          `tb' holding the full base+index address          41 (461 w)

   C. CASE 4'S CLAMP, 12 rows (rows 410..421).
      The target computes the sum in $a0, COPIES it to $v0
      (`addu $v0, $a0, $zero'), tests $a0 and overwrites $v0 with 0xFF; mine
      computes the sum in $v1, carries a COPY OF p[0x9] in $a0
      (`move a0,v1') and clamps in place in $v1.  Same word count, two
      different surviving copies.
      TRACED THROUGH THE DUMPS.  The park's body reads `p[0x9]' twice and the
      `.shorten' dump still has TWO `zero_extendqisi2' insns, so this is not
      cse; the second load becomes a register-to-register move between
      `.shorten' and `.greg' (i.e. in local-alloc/reload), and the resulting
      tie makes the `srl' in-place on p[0x9]'s register, which is why the sum
      lands in $v1 instead of a fresh $a0.
      THE TWO-VARIABLE CLAMP IS NOT THE MISSING PIECE -- I measured it and
      then read the dump.  With `jj = j; if (j >= 0x100) jj = 0xFF;' combine
      makes the SUM's dest be `jj' directly and eliminates `j' (insn 1050 in
      `.shorten' sets reg/v 95 straight from the `addiu ... 16'), so the copy
      never reaches the allocator.  The whole family measures BYTE-IDENTICAL
      to the one-variable clamp -- verified by dumping both streams, not by
      comparing scores:
          `jj = j;' then `if (j >= 0x100)'                 24 (identical)
          `jj = j = ...;'                                  24 (identical)
          `jj = (j < 0x100) ? j : 0xFF;'                   24
          `if (j >= 0x100) { jj = 0xFF; } else { jj = j; }' 24
          `if (jj >= 0x100)' on the copy                   24
          `jj = 0xFF; if (j < 0x100) jj = j;'              32
          the sum in `i'/`h'/`h2'/`tb' and the clamp in `j' 24
          the clamp in `tb'                                24
          the clamp in `i' 31, `h' 36, `h2' 37, `n' 36 (468 w), `k'/`x'/`y'/`r'
                                                           28 (468 w)
      A SINGLE READ OF p[0x9] does remove my `move' -- and it is a word SHORT
      and wrecks the rest of the body, because the extra local rotates the
      whole callee-saved file.  `n9 = p[0x9]' into a fresh local of any width:
      466 w / 164 rows.  Into an existing disjoint local:
          `tb' 120, `h' 117, `i' 111, `n' 100 (467 w), `k'/`x'/`y' 163,
          `h2' 179, `r' 116 (470 w) -- all far worse.
      Term-order variants of the sum are all inert or worse:
          `0x10 + ...' 31, `(rand & 3) + ...' 32, `... + 0x10 + (rand & 3)' 31,
          `(p9 << 1) + (p9 >> 1)' 34 (466 w), `/2' and `*2' 31 (466 w),
          the sum split over two statements 161, the rand hoisted into `i'
          46 (468 w), into a fresh local 30.
      THIS IS THE GROUP TO GIVE THE PERMUTER.  The statement to permute is the
      five lines from `j = (p[0x9] >> 1) ...' to `q[0x29] = j;'.

   ======================================================================
   NOTES FOR WHOEVER PICKS THIS UP
   ======================================================================
   * All five mechanical sweeps have been run on FOUR successive bodies
     (88, 55, 30 and 24 rows).  Their only finds are the `p++; p--;' already
     in the body and a one-row `if (p)' duplicated arm round
     `w = *(u8 **)(q - 0x14);' -- safe (p is a parameter) but a fake branch
     for one row, so I left it out.  widthsweep, stmtsweep and partsweep all
     report nothing on the 24-row body.
   * SPELLINGS RE-CONFIRMED FREE on the final body, so do not spend budget
     preserving them: `(tb + k)' vs `(k + tb)'; the `g' assignment's position;
     `w' written through `m'/`g'/`gg'; the call result through an `r' local;
     `p[0x1C] = 0' at the very end of case 0; the two-variable clamp in any
     spelling.
   * THE OLD HEADER'S ITEM 3 IS CLOSED AND ITS DIAGNOSIS WAS BACKWARDS.  It
     read "`(*(s16 *)(p + 0x16) << 6) + 0x20' emits `lhu' in mine and `lh' in
     the target ... something keeps the full width live there".  The cure is
     `* 0x40' instead of `<< 6' (docs/matching-levers.md, "`* 0x40' KEEPS
     `lh' WHERE `<< 6' NARROWS IT TO `lhu'"), worth 2 rows, and the displaced
     `lui $s3, %hi(D_800814A8)' it blamed was a SEPARATE fault: hoisting the
     D_800814A8 pointer into a `u8 *gg' local assigned BETWEEN the two `<< 6'
     stores fills both load-delay slots and removes two `nop's.  Position is
     the whole lever there -- before the first store 464 w / 67, between them
     463 w / 63, after both 465 w / 68, and an `s32' local holding the
     halfword instead 465 w / 68.
   * TWO SWEEP FINDS FROM AN EARLIER BODY ARE SUBSUMED, NOT MISSED.  On the
     55-row body (before `h' was split) refsweep found `h++; h--;' before the
     `b->unk_14' division worth 5 rows and widthsweep found `s32 h -> s16 h'
     worth 10.  Both were partial, worse routes into the same division-block
     permutation that the `h'/`h2' SPLIT closes for 25 rows, and both are dead
     on the final body: re-measured there, `h++; h--;' is a 7-row REGRESSION
     (30) and the pair on `h2', `tb', `i', `j', `q' and `p' at that statement
     is inert (23), while `b++; b--;' there is 89.  A pair before
     `h = b->unk_08 + 0xA00000;' is inert on `h' and on `h2'.  `s16 h' is
     also a semantic break now that `h' carries only the 0xA00000 addend.
     This is the brief's "a sweep's negative -- and its positive -- is scoped
     to the body it was swept on", in the positive direction.
   * I DID NOT RUN THE PERMUTER -- the brief forbids it.
   * No prototype, struct or header change was needed.

   DECLARATIONS
   u8 *func_8003DE58(u8 *, u8 *, void *, s16);
   void func_80042640(Unk42710 *, s16);
   s16 func_8009A350(s16, s16, s32, u16 *);
   s32 func_800A0818(s16, s16, s16, s16, u16 *);
   s16 func_800A45D8(u16, u16, s32);
   s32 func_800A5690(void);
   s32 func_800A56E0(s32);
   u16 func_800A6D30(void);
   s16 func_800BCAD0(u8 *);
   u8 *func_800D24A8(s16, s16, s16, s16);
   UnkNode *func_s23_800240CC(u8 *p, UnkVec *b, s16 k);
   UnkNode *func_s23_8002441C(u8 *p, UnkVec *b);
   UnkNode *func_s23_800245CC(u8 *p, UnkVec *b);
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern u8 D_80082E80[];
   extern s32 D_8008346C;
   extern u32 D_800814A0;
   extern u32 D_800814A8;
   END DECLARATIONS */
void func_s23_800246BC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    UnkVec t;
    s16 v[3];
    u16 e[2];
    u8 *q;
    u8 *u;
    u8 *w;
    u8 *m;
    u8 *g;
    u16 n;
    s32 h;
    s16 k;
    s16 x;
    s16 y;
    s16 r;
    s32 j;
    s32 i;
    s32 tb;
    s32 h2;
    u8 *gg;

    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    p++;
    p--;
    q = *(u8 **)(p + 0x0);
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        w = *(u8 **)(q - 0x14);
        do
        {
        } while (0);
        k = (*(u16 *)(D_800814A8 + 0x2A) >> 8) & 0xE;
        x = D_80082E80[0x24] + *(u16 *)(k + (s32)D_8006CCD8);
        y = D_80082E80[0x25] + *(u16 *)(k + (s32)D_8006CCE8);
        *(s16 *)(q + 0x2A) = func_800A0818(w[0x24], w[0x25], x, y, e);
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0xE) = (*(u16 *)(q + 0x2A) >> 9) & 0x7;
        p[0x1C] = 0;
        *(u32 *)(c + 0xC) = 0x808080;
        /* fallthrough */
    case 1:
        u = q - 0x20;
        if (func_8003DE58(*(u8 **)(*(u8 **)(u + 0xC) + 0x8), *(u8 **)(u + 0xC), v, 0) == NULL &&
            (*(u16 *)(*(u8 **)(u + 0xC) + 0x14) & 0x8000) == 0)
        {
            break;
        }
        m = *(u8 **)(u + 0x8);
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(m + 0x2);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(m + 0x6);
        n = *(u16 *)(m + 0xA);
        *(s16 *)((u8 *)b + 0xA) = n;
        if ((*(u16 *)(*(u8 **)(u + 0xC) + 0x14) & 0x8000) == 0)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + v[0];
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + v[1];
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + v[2];
        }
        else
        {
            *(s16 *)((u8 *)b + 0xA) = n - 0x40;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        q = (u8 *)&t;
        if ((*(u16 *)(u + 0x1E) | 0x2000) != 0)
        {
            g = (u8 *)D_800814A8;
            tb = (s32)D_8006CCD8;
            k = (*(u16 *)(g + 0x2A) >> 8) & 0xE;
            *(s16 *)(p + 0x16) = D_80082E80[0x24] + *(u16 *)(k + tb);
            tb = (s32)D_8006CCE8;
            k = (*(u16 *)(g + 0x2A) >> 8) & 0xE;
            *(s16 *)(p + 0x18) = D_80082E80[0x25] + *(u16 *)(k + tb);
        }
        else
        {
            *(s16 *)(p + 0x16) = D_80082E80[0x24] + *(u16 *)(*(s16 *)(p + 0xE) * 2 + (s32)D_8006CCD8);
            *(s16 *)(p + 0x18) = D_80082E80[0x25] + *(u16 *)(*(s16 *)(p + 0xE) * 2 + (s32)D_8006CCE8);
        }
        *(s16 *)(q + 0x2) = *(s16 *)(p + 0x16) * 0x40 + 0x20;
        gg = (u8 *)D_800814A8;
        *(s16 *)(q + 0x6) = *(s16 *)(p + 0x18) * 0x40 + 0x20;
        *(s16 *)(q + 0xA) = *(u16 *)(gg + 0x88) - 0x20;
        r = func_800BCAD0(q);
        *(s16 *)(q + 0xA) = r;
        *(s16 *)(p + 0x1A) = r;
        func_8009A350(*(u16 *)(p + 0x16) - 1, *(s16 *)(p + 0x18), 0, &e[1]);
        if ((e[1] & 0x3300) != 0)
        {
            *(s32 *)(q + 0x8) = *(s16 *)(D_800814A8 + 0x88) << 16;
            *(s16 *)(p + 0xA) = 6;
        }
        else if (*(s16 *)(q + 0xA) > 0x200)
        {
            *(s32 *)(q + 0x8) = *(s16 *)(D_800814A8 + 0x88) << 16;
            *(s16 *)(p + 0xA) = 6;
        }
        else if ((s16)func_800A45D8(*(u16 *)(q + 0x2), *(u16 *)(q + 0x6), *(s16 *)(q + 0xA)) != 0)
        {
            *(s32 *)(q + 0x8) = *(s16 *)(D_800814A8 + 0x88) << 16;
            *(s16 *)(p + 0xA) = 6;
        }
        else if ((s16)func_800A5690() == 0)
        {
            *(s32 *)(q + 0x8) = *(s16 *)(D_800814A8 + 0x88) << 16;
            *(s16 *)(p + 0xA) = 6;
        }
        else
        {
            if ((*(u16 *)(u + 0x1E) | 0x2000) != 0)
            {
                p[0x1C] = 1;
            }
            else
            {
                p[0x1C] = 2;
            }
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        v[0] = abs(*(volatile s16 *)(q + 0x2) - *(s16 *)((u8 *)b + 0x2));
        v[1] = abs(*(volatile s16 *)(q + 0x6) - *(s16 *)((u8 *)b + 0x6));
        h2 = *(s16 *)((u8 *)b + 0xA) + 0xA0;
        v[2] = abs(*(s16 *)(q + 0xA) - h2);
        *(s16 *)(p + 0x12) = v[0];
        for (i = 1; i < 3; i++)
        {
            if (v[i] > *(s16 *)(p + 0x12))
            {
                *(s16 *)(p + 0x12) = v[i];
            }
        }
        *(s16 *)(p + 0x12) = (*(s16 *)(p + 0x12) >> 4) + (*(s16 *)(p + 0x12) >> 5);
        if (*(s16 *)(p + 0x12) == 0)
        {
            *(s16 *)(p + 0x12) = 1;
        }
        b->unk_0C = (*(s32 *)(q + 0x0) - b->unk_00) / *(s16 *)(p + 0x12);
        b->unk_10 = (*(s32 *)(q + 0x4) - b->unk_04) / *(s16 *)(p + 0x12);
        h = b->unk_08 + 0xA00000;
        b->unk_14 = (*(s32 *)(q + 0x8) - h) / *(s16 *)(p + 0x12);
        func_s23_800240CC(p, b, *(s16 *)(p + 0x12));
        func_s23_800240CC(p, b, *(s16 *)(p + 0x12));
        func_s23_800240CC(p, b, *(s16 *)(p + 0x12));
        *(s16 *)(p + 0x10) = 0;
        break;
    case 2:
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        b->unk_08 += b->unk_14;
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            func_s23_8002441C(p, b);
            func_800A56E0(0x300);
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 3:
        if (*(s16 *)(p + 0x10) >= 0x10)
        {
            func_s23_800245CC(p, b);
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 4:
        if (*(s16 *)(p + 0x10) >= 0x11)
        {
            if (p[0x1C] != 0)
            {
                q = func_800D24A8(p[0x1C], *(s16 *)(p + 0x16), *(s16 *)(p + 0x18), *(s16 *)(p + 0x1A));
                func_80042640((Unk42710 *)q, 0x34);
                j = (p[0x9] >> 1) + (p[0x9] << 1) + (func_800A6D30() & 0x3) + 0x10;
                if (j >= 0x100)
                {
                    j = 0xFF;
                }
                q[0x28] = j;
                q[0x29] = j;
            }
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x14) == 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    case 6:
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            *(s16 *)(p + 0xA) = 5;
            *(s16 *)(p + 0x10) = 0;
        }
        break;
    }
    *(s16 *)(p + 0x14) = 0;
}
