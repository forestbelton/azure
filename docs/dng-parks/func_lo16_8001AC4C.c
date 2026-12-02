/* func_lo16_8001AC4C -- ovl_dng_lo16, 1288 target words.
   WORD-EXACT as of 2026-12-01.  NOT LANDED: 581 aligned rows remain.

       built 1288 words, target 1288 words, 581 aligned differences

   581 is WITH the three cancelled-pair devices in the body (see DEVICES).
   Delete all three and it is 1288/1288 at 592 rows; that is the clean
   reference body and reverting is three deletions.

   Re-verified 2026-12-01 from a PRISTINE `git show HEAD:csrc/ovl_dng_lo16.c'
   plus `parksplice' of this park.  Also measured in a full spliced unit copy
   and in an `onefunc.py' standalone; the standalone reproduces the unit
   byte-for-byte here at 0.14 s a candidate, so do the searching there.

   ## HOW THE WORD GAP WAS FOUND -- METHOD FIRST, IT IS THE TRANSFERABLE PART

   USE A DECODED OPCODE HISTOGRAM BRACKETED PER `jal' REGION.  Decode the
   mnemonic from the 32-bit instruction word and cut the body at each `jal',
   then diff the per-region histograms.  That named this park's whole 35-word
   gap in ONE command.  A working copy is at `.agentwork/ac4c/an.py' (reads
   the words in-process via asmlib/ovlverify, no dump files needed);
   `.agentwork/a768/hist.py' is the same method from another park.

   DO NOT CLASSIFY A GAP FROM aligndiff's CANDIDATE-ONLY (`+') ROW LIST.
   Measured on this park's own +35 baseline, that list is misleading three
   ways at once:

     * it RANKED THE ANSWER TWELFTH OF NINETEEN.  `div' appeared with the
       correct count of 4, under `lw 26, lhu 21, nop 15, addiu 15, lui 14,
       sll 9'.  Nothing in the list says which of those is the cause and
       which is wake.  The per-region split named it uniquely and
       immediately: regions 9 and 31, each `div+2 mfhi+1 mflo+1'.
     * it INFLATED `nop' 2.5x, reading 15 against a true decoded +6, because
       a candidate `nop' paired against a target `addiu' is an `X' row, not a
       `+' row, so the two directions do not cancel in that list.
     * it SPLIT THE objdump ALIASES: `li 8' and `move 3' are separate
       entries there and do not exist at all in the decoded histogram, where
       they are `addiu' and `addu'.

   AND PRINT EVERY REGION, INCLUDING THE LENGTH-NEUTRAL ONES.  An earlier
   version of `an.py' skipped any region whose two sides were the same
   LENGTH, which silently asserts such a region is clean.  It is not: a
   region with `addu-2 nop+2 andi+1 sh-1' nets zero and is a SWAP -- the same
   equal-and-opposite cancellation the per-region split exists to defeat, one
   level further down.  NEGATIVE, then POSITIVE, both measured here: on the
   device-free 592-row body all 13 net-zero regions were genuinely empty, so
   the omission had hidden nothing; on the 581-row device body REGION 2 IS A
   ZERO-NET SWAP and the old script would have printed nothing for it.

   ## THE +38 (REALLY +35) WORD GAP IS CLOSED.  WHAT CLOSED IT

   The park was recorded at 1326 words / 716 rows.  THAT FIGURE NO LONGER
   REPRODUCES, and the reason is benign: siblings have since landed
   func_lo16_8001C06C and func_lo16_8001C5E4 in `csrc/ovl_dng_lo16.c' with
   their own prototypes, so `parksplice' now drops this park's copies (the
   unit spells them `s16 func_lo16_8001C06C(s16 *, s16 *, s16, s16 *, s16 *)'
   and `s32 func_lo16_8001C5E4(s16 *, s16 *, s16, s16 *, s16 *, s32 *,
   s32 *)').  The pristine baseline on 2026-12-01 was **1323 words / 688
   rows, i.e. +35, not +38**.  The unit's return types already AGREE with
   this park's listing-derived conclusion below, so no `__asm__' alias is
   needed for either callee and none is used.

   THE WHOLE GAP WAS FOUR SPURIOUS `div's:

       whole-body:  div +4  mfhi +2  mflo +2  nop +6  (candidate 9, target 5)
       region  9:   +10, div+2 mfhi+1 mflo+1 nop+3 sll+2 lw+1
       region 31:   +11, div+2 mfhi+1 mflo+1 sll+3 sra+2 lhu+2

   The target has exactly FIVE `div's: two per loop preamble (`r1 % N' and
   `r1 / N' share one `div' via mflo/mfhi, likewise r2) plus one for
   `hs = (t << 16) / cnt'.  The park recomputed `r2 / *(s32 *)D_8001F660' and
   `r2 % *(s32 *)D_8001F660' INSIDE each loop as an argument of
   func_800A07D0, which is a second `div' per loop and cannot be hoisted --
   the divisor is a memory read and the loop contains calls, so loop.c cannot
   treat it as invariant.

   THE SPELLING THAT LANDS THE WORD COUNT, all three parts load-bearing --
   the first two alone measure 1277, ELEVEN WORDS SHORT.  tx and ty take the
   RAW quotient and remainder, with NO `(s16)' on the assignment, and every
   USE carries the cast:

       tx = r2 % *(s32 *)D_8001F660;
       ty = r2 / *(s32 *)D_8001F660;
       ...
       if (cx == (s16)tx && cy == (s16)ty)
       if (cx == (s16)tx)
       else if (cy == (s16)ty)
       func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty)
       func_800A07D0u((s16)cx, (s16)cy, (s16)tx, cy)

   MEASURED, in order, on the standalone:

       park as recorded (prototypes dropped)                1323 / 688
       args changed to bare `ty' / `tx'                      1277 / 684  (-46, 11 SHORT)
       args `(s16)ty' / `(s16)tx', tx/ty STILL cast          1277 / 684  (NO CHANGE AT ALL)
       tx/ty UNCAST plus `(s16)' at all five use sites       1288 / 592  WORD-EXACT

   WHY THE THIRD ROW IS A NO-OP, AND IT IS THE WHOLE LEVER: with
   `tx = (s16)(r2 % N)' the pseudo is known sign-extended (combine's
   num_sign_bit_copies), so a later `(s16)tx' FOLDS TO NOTHING -- not a "same
   score, different stream" case, byte-identical.  Assign the RAW quotient
   and remainder and the cast becomes real.  The target's own stream is the
   proof: it keeps BOTH forms of each value live and spills them.

       8001AE8C sll $a3, $a3, 16     ; (r2%N) << 16
       8001AE90 sra $t2, $a3, 16     ; (s16)(r2%N)
       8001AE94 sll $a2, $a2, 16     ; (r2/N) << 16
       8001AE9C sra $s6, $a2, 16     ; (s16)(r2/N) -> ty, stays in $s6
       8001AEA0 sw  $a3, 0x90($sp)   ; SPILL the <<16 form of tx
       8001AEA4 sw  $t2, 0x8C($sp)   ; SPILL the extended tx
       8001AEA8 sw  $a2, 0x94($sp)   ; SPILL the <<16 form of ty

   and then inside the loop each use re-derives the s16 from the SPILLED
   `<<16' temp rather than from the extended one:

       8001AEB0 lw $t2, 0x8C($sp) / bne $s4, $t2      ; loop-top cx == (s16)tx
       8001AEC0 bne $s3, $s6                          ; loop-top cy == (s16)ty
       8001B1C4 lw $t2, 0x94($sp) / sra $a3, $t2, 16  ; arg = (s16)ty
       8001B1EC lw $t2, 0x90($sp) / sra $a2, $t2, 16  ; arg = (s16)tx

   loop.c hoists the invariant `sll' AND the loop-header `sra' out of the
   loop; the `sra's in the two CONDITIONAL arms are not hoisted, so they stay
   inside and read the spilled shift temp.  The signature to look for
   elsewhere: **a bare `sra $x, $y, 16' with no `sll' in front of it, whose
   source came from a stack `lw', is a cast whose shift was hoisted -- and it
   can only exist if the variable is NOT already sign-extended at its
   definition.**  An agent who "simplifies" tx/ty back to `(s16)(...)' puts
   11 words back and will see NO change from re-adding the casts at the uses.

   ## DEVICES IN THE BODY -- THREE CANCELLED PAIRS, WORTH 11 ROWS

   From a `refsweep.py' run (base 592, 36 names, 9095 insertion points, cut
   by a 50-minute `timeout' part-way through round 1).  ALL THREE WERE SPLIT
   AND RE-MEASURED INDIVIDUALLY, with the parked body interleaved as a canary
   between every candidate; the canary read 592/1288 on all nine interleaves,
   so these numbers are not a parallelism artifact.

       base, no devices                            1288 / 592
       ox1++/-- before `if (cnt < (t + 31) / 32)'   1288 / 591   -1
       dy++/--  before 2nd `cc.unk_00 += ...'       1288 / 588   -4
       e++/--   before 2nd `ty = r2 / ...'          1288 / 586   -6
       e + ox1                                      1288 / 585   -7
       dy + ox1                                     1288 / 587   -5
       e + dy                                       1288 / 582  -10
       ALL THREE (what the body carries)            1288 / 581  -11

   They are exactly ADDITIVE (-6, -4, -1 summing to -11 at every pairing), so
   none of them depends on another and each can be reverted alone.

   **THE OCCURRENCE IS THE WHOLE FIND, NOT THE STATEMENT.** This body contains
   almost every statement TWICE -- two near-identical walk loops -- and the
   same device at the two copies measures OPPOSITELY:

       e++/--  at the FIRST `ty = r2 / ...'    1283 words / 592  <- 5 WORDS SHORT
       e++/--  at the SECOND                   1288 words / 586
       dy++/-- at the FIRST `cc.unk_00 += '    1288 words / 600  <- 8 ROWS WORSE
       dy++/-- at the SECOND                   1288 words / 588

   So a device recorded by its anchor STATEMENT alone is not reproducible
   here, and one of the two placements BREAKS WORD-EXACTNESS.  Both rejected
   placements are recorded above so nobody re-measures them.

   TRAP, AND IT COST ME TWO WRONG MEASUREMENTS: `refsweep' leaves a working
   file at `$AZURE_SCRATCH/refsweep/<FUNC>/one/ovl_dng_lo16.c', and that file
   is THE LAST CANDIDATE IT TRIED, NOT THE ONE IT ACCEPTED.  Its `ox1++/--'
   sat at the top of the function, before `func_lo16_8001CCEC(d, &ox1, ...)'
   writes `ox1' -- i.e. reading an uninitialised local, the same gate-2
   failure devsweep finds have -- and it measures 1289 words / 594 rows
   there.  The ACCEPTED position is the one refsweep PRINTS, before
   `if (cnt < (t + 31) / 32)', where `ox1' has been written unconditionally
   at the top of the function.  Take the position from the log line, never
   from the leftover file.  All three devices as carried are on
   definitely-assigned names (`e' is a parameter; `ox1' is written by the
   first `func_lo16_8001CCEC' call; `dy' is written by the
   `func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, ...)' that precedes it, which the
   next statement already depends on).

   THE SWEEP WAS CUT, SO IT IS NOT EXHAUSTED.  It never printed `final' /
   `verified' / `saved', and it was still in round 1 of 3 when the timeout
   fired.  Re-run it with a longer budget.  `widthsweep', `devsweep',
   `stmtsweep' and `partsweep' have NOT been run on this body at all.

   ## WHERE THE 581 ROWS ARE -- DECODED PER-JAL-REGION, 2026-12-01

   32 `jal's on both sides, so the call structure is right and the faults are
   local.  Measured ON THE 581-ROW BODY (the one below, devices included).
   Whole-body decoded histogram (candidate minus target):

       lhu +11   lui +5   sra +2   srl +1
       sw  -6    nop -3   addiu -2   lh -2   sh -2   lw -2   addu -1   bltz -1

   Regions with any fault (`@' is the candidate word index; the 12 regions not
   listed are CLEAN, both in length and in histogram):

       region  0  @0     +4 : sw+3 addu-1 lhu+1 sh+1
       region  1  @42    +1 : lw+2 andi-1
       region  2  @49    +0 : addu-2 nop+2 andi+1 sh-1   <-- SWAP, nets zero
       region  3  @68    +2 : lw+1 nop+1
       region  5  @88    +4 : lw+4 addu+1 sw-1
       region  9  @343   -2 : lw-1 nop-1
       region 10  @372   -2 : addiu-1 lh-1 lhu+1 lw+1 sh-1 sw-1
       region 11  @435   +1 : addu+1 lhu+1 sw-1
       region 13  @469   +2 : lhu+1 nop+1
       region 14  @489   +2 : lhu+1 nop+1
       region 17  @583   +2 : lhu+1 nop+1
       region 18  @603   -2 : lw-2 addiu-1 lui+1 nop+1 sh-1
       region 22  @713   -1 : lw-2 nop+1
       region 26  @818   +3 : nop+2 lhu+1
       region 27  @839  -13 : nop-8 sw-6 addiu-3 lhu+3 lui+2 addu+1 andi-1 sll-1
       region 28  @1089  +1 : addiu+1 andi+1 lw-1
       region 29  @1138  -3 : addu-1 bltz-1 nop-1 sll-1 srl+1
       region 30  @1174  +1 : addiu+1 lui+1
       region 31  @1222  -2 : lw-4 nop-3 sll+3 sra+2
       region 32  @1256  +2 : addiu+1 lh-1 lhu+1 lui+1

   Region boundaries, from the target's own `jal's: region k ends at jal k.
   jal 26 is `func_800A6D60(0)' at 0x8001B930 and jal 27 is the first
   `func_lo16_8001C5E4' at 0x8001BD4C, so REGION 27 IS THE WHOLE TAIL BLOCK:
   the `ha'/`hb' height reads, `cnt == 0', `t', `hs = (t << 16) / cnt',
   `h0'/`h1', the second `a.unk_*' setup and the second loop's preamble.

   NEXT AGENT, START AT REGION 27 (@839, candidate 250 words against 263).
   It is by far the largest remaining fault and it is CANDIDATE-SHORT by 13
   with `nop -8 / sw -6 / addiu -3'.  Read it as the target keeping values in
   MEMORY where this body keeps them in registers.  Two pieces of the target
   are already decoded and support that:

       8001BA7C lhu $t2, 0x80($sp) / sll $v0,$t2,16 / bnez / sh $t2,0x80($sp)
            -- `cnt' lives in memory as a halfword and is reloaded for the
               `if (cnt == 0) cnt = 1;' test.
       8001BAE4 beqz / sw $v1,0x48($sp) / negu $v0,$v1 / sw $v0,0x48($sp)
            -- `hs' is stored on BOTH arms of `if (hb < ha) hs = -hs;',
               i.e. it is a memory object, which it must be anyway because
               `&hs' is passed to func_lo16_8001C5E4.
       8001BAF8 sll $v0,$a2,16 / sw $v0,0x4C($sp) / sw $v0,0x44($sp)
            -- `h1' and `h0' both written from one `ha << 16'.

   Do NOT read region 27's nops as a scheduling problem first: `nop -8' sits
   with `sw -6' and the target reloads `p1' repeatedly from 0x78($sp)
   (`lw $t2, 0x78($sp)' three times in the `ha' arm alone, each with its own
   load-shadow nop), so the missing loads and stores come first and the nops
   follow them.

   The `lhu +11' cluster (regions 11/13/14/17/26, each `lhu+1 nop+1') looks
   like ONE repeated idiom; those sites are all `a.unk_00'/`a.unk_02' or
   `b.unk_00'/`b.unk_02' read-modify-writes through `UnkDngLo16Walk', and the
   target reads one fewer halfword at each.  Worth a pass on the `(u16)'
   casts in `a.unk_00 += (u16)D_8006CCD8[...]'.  UNMEASURED -- flagged only.

   THE FIRST STRUCTURAL FAULT IS THE PROLOGUE, AND IT IS AN ALLOCATION
   RESIDUE.  The target moves parameters into callee-saved registers and uses
   `$fp' ($s8) as a general register -- `addu $s2, $a0, $zero' is its THIRD
   word, `$s3' holds `e' (`addiu $a0, $s3, 0x4; andi $a0, $a0, 0x6' is
   `(e + 4) & 6'), and `$fp' holds `p1' (`lhu $v1, 0x2($fp)').  This body
   instead SPILLS `e' to the stack and reloads it.  A parameter set exactly
   once carries a REG_EQUIV and `update_equiv_regs' (local-alloc.c:1094)
   DOUBLES its reg_live_length, gated at :1043 on `reg_n_sets != 1', so it
   prices at half its real live length and loses its callee-saved register --
   which is exactly why `e++/--' is the single most valuable device found.
   That lever is landed twice in this very unit, at `csrc/ovl_dng_lo16.c'
   lines 3306 (`bh++/--') and 3314 (`xs++/--'), so it is well witnessed here.
   REMEMBER `$fp' IS `$s8': objdump prints `s8' where the splat listing
   prints `$fp', and the two aligndiff columns disagree about the name.

   EVERY ROW-LEVEL CLAIM IN THIS PARK'S PRE-2026-12-01 HEADER IS VOID and has
   been deleted rather than carried forward.  Closing 35 words moved the whole
   allocation: the candidate frame went from 192 to 200 bytes against the
   target's 224, and the register assignment changed throughout.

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
     site: four register arguments plus one stack argument at 0x10($sp), i.e.
     FIVE parameters.

     PARAMETERS.  Both callees read $a0 with a SIGNED/UNSIGNED MIX at distinct
     offsets -- `lh 0x0($a0)', `lhu 0x2($a0)', `lhu 0x6($a0)' -- the
     usage-witness for a struct with differently-signed fields, so
     UnkDngLo16Walk IS witnessed.  The landed siblings spell those parameters
     `s16 *', which parksplice prefers; that costs nothing at the call (both
     are pointers) and this body passes `&a'/`&b' unchanged.

     func_800A07D0's three identifiers collapse to ONE alias; this body uses
     `u32 func_800A07D0u(s32, s32, s32, s32) __asm__("func_800A07D0")', so the
     `>> 9' is logical (`srl'), which is what the target has at 8001B200.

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
    s32 bx;
    s32 by;
    s32 nx;
    s32 ny;
    s32 ex;
    s32 ey;
    s32 cx;
    s32 cy;
    s32 tx;
    s32 ty;
    s32 i;
    s32 ha;
    s32 hb;
    s32 t;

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
            c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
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
        a.unk_00 = p1->unk_00 + (u16)ox1 + (u16)D_8006CCD8[dir];
        a.unk_02 = p1->unk_02 + (u16)oy1 + (u16)D_8006CCE8[dir];
    }

    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[dir];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[dir];
    tx = r2 % *(s32 *)D_8001F660;
    /* DEVICE: cancelled pair, 6 rows (592 -> 586) -- the most valuable one.
       `e' is a parameter set exactly once, so update_equiv_regs
       (local-alloc.c:1094) doubles its reg_live_length and it loses its
       callee-saved register; the pair buys the second set for no
       instructions.  THE OCCURRENCE IS THE FIND: at the FIRST loop's
       `ty = ...' instead, this measures 1283 words -- FIVE SHORT. */
    e++;
    e--;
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
