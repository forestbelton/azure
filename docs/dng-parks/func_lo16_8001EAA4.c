/* func_lo16_8001EAA4 -- ovl_dng_lo16, 108 target words.
   PARKED by agent h176, batch 35, 2026-11-25 at 108 words / 54.
   ADVANCED by agent h331, batch 35, 2026-11-27: now 108 words / 51 ALIGNED
   DIFFERENCES, of which 48 are `R' rows.  The word count, the control flow,
   every branch target and every delay slot agree.

   FIRST, TWO CORRECTIONS TO THIS FILE -- BOTH ARE PARK ROT, read them before
   anything else.

   1. THE FIGURE IN THE OLD HEADER (54) DID NOT MATCH THE BODY IN THIS FILE.
      A fresh `parksplice' of the committed body measured 108 / 58.  The gap
      is fact 2 below: the header says a separate `s32 m' for the masked value
      is what the kept body uses, and the committed body had `k' assigned
      twice instead.  Restoring `m' is worth exactly the missing 4 rows
      (58 -> 54).  So the old 54 was real, but the body that produced it was
      not the body that was committed.  Re-measure a park before trusting it.
   2. The old header said FIFTY OF FIFTY-FOUR rows were `R'.  At 51 the split
      is 48 `R' plus 3 structural rows in two groups, listed below.

   WHAT IT IS: a weighted random pick over D_80073414.  It draws
   `rand() % D_8001F6F8[0x13]', walks D_8001F6F8[1..0x12] to find the band
   the draw falls in, then walks that band's D_80073414[i] entry list
   accumulating a per-entry weight (0x80 / 0x55 / 0x20 / 1, selected by bits
   12-13 of each entry's first halfword) until the running total passes the
   draw.  It writes the band in a[0] and the entry index in b[0] and returns
   the band, or zeroes both and returns 0.  func_lo16_8001E660 calls it as
   its fall-out path.

   WHAT h331 CLOSED, each measured alone from the parked body and then paired:

   A. `j = 1' MUST BE A STATEMENT BEFORE `q', NOT THE `for' INIT -- 3 ROWS.
      58 -> 55 alone.  The target emits `addiu $t0, $zero, 0x1' TWICE: at
      word 21, in the band loop's `beqz' delay slot, and again at word 26 on
      the loop's fall-out path.  That is reorg stealing the first insn of the
      loop-exit JOIN BLOCK into the delay slot and retargeting the branch one
      insn further on, which it can only do when `j = 1' IS that first insn.
      As the `for' init it is emitted once, after the `sll $a1, $a2, 2' of
      `&D_80073414[i]', and the delay slot comes out `nop'.  The old header
      names this row and calls it "one of the four non-`R' rows"; it is
      fixable and it was never tried.
   B. A SEPARATE `s32 m' FOR THE MASKED VALUE -- 4 ROWS.  58 -> 54 alone.
      This is the old header's own fact 2, which the committed body had lost.
      `k = x & 0x3000; k = k / 0x1000 & 3;' costs a `move $v0, $a1' in the
      `bgez' delay slot where the target has a `nop'; `m = x & 0x3000;
      k = m / 0x1000 & 3;' does not.
   A and B are ADDITIVE: both together 108 / 51.

   NEW MEASURED FACTS (all priced from the parked body, one change at a time)

   3. `q = &D_80073414[i]' MUST COME BEFORE `acc = D_8001F6F8[i - 1]'.
      q first    108 / 51      KEPT
      q after acc 107 / 58     ONE WORD SHORT
      Measured in both spellings of the swap (`j, acc, q, off' and
      `j, acc, off, q'), both 107 / 58.  This is a LENGTH fact, so it is not
      a wash: write acc first and the body cannot be landed from here.
   4. `off = 0x14's POSITION AMONG THE PREHEADER STATEMENTS IS FREE.  Three
      positions measured, 51 / 51 / 51.
   5. DECLARATION ORDER IS INERT -- FOUR permutations, 51 / 51 / 51 / 51,
      including one that moves every `s32' ahead of every `u16' and one that
      reverses the whole list.  By the brief's rule that RULES ALLOCATION
      PRIORITY OUT as the cause of the 48-row rotation.  Do not spend another
      measurement on `allocno_compare' here.
   6. THE POINTER-SUM OPERAND ORDER IS FREE, AND THE OLD READING OF ROWS 50
      AND 65 IS RETRACTED.  `unk_0C' is a `u8 *', so
      `*(u16 *)(q->unk_0C + off)' is a `pointer_int_sum' and emits
      base-first, while the target's `addu $v0, $a3, $v0' has `off' first.
      Writing the integer form `*(u16 *)(off + (s32)q->unk_0C)' at BOTH reads
      measures 108 / 51 with those two rows unchanged -- they are naming rows
      inside the whole-body rotation, not an operand-order fault.
   7. THE EXTRA `andi $a0, $a0, 0xFFFF' AT WORD 42 IS `r's SECOND
      TRUNCATION.  The target truncates the remainder ONCE, into $a1 at word
      16, uses $a1 for the band test and the RAW $a0 (the `mfhi' result) for
      `r < acc'.  With `u16 r' both reads go through the truncated pseudo and
      gcc re-materialises it in the inner loop's preheader.
      `u32 r' alone                                 107 / 54   one word short
      `u32 r' with `(u16)r' in the band test        108 / 52   andi row GONE
      So the word is accounted for, but neither spelling is better overall.

   THE RESIDUE AT 51, GROUPED INTO FAULTS

   F1 -- 48 `R' rows, ONE whole-body rotation, and it is NOT a priority
      fault (fact 5).  The map, target against candidate:
        i     $a2 / $a3        acc   $t1 / $t2
        off   $a3 / $t1        j     $t0 / $t0   (agrees)
        w     $a1 / $a2        D_8001F6F8 base  $a3 / $t2
      The target reuses ONE register for `D_8001F6F8 base' then the
      D_80073414 guard address then `off' ($a3 three times); the candidate
      reuses its base register for `acc' instead.  `i' is the head of the
      chain and `i's register is decided in the BAND LOOP, which no cell in
      this park has ever varied -- it is written as a pointer walk
      (`$v1 = base + 2', `$v1 += 2') in both, and that is the one shape left
      to sweep.
   F2 -- 3 rows, the PREHEADER ORDERING of the two addresses.  The target
      computes `&D_8001F6F8[i]' FIRST (words 28-29, `sll $v1, $a2, 1' /
      `addu $v1, $a3, $v1') and `&D_80073414[i]' after (words 30-34); the
      candidate does the reverse.  Rows -28 / +29 / X33.  Fact 3 says the
      SOURCE order cannot be swapped without losing a word, so this ordering
      has to come from somewhere else.
   F3 -- 4 rows, words 39-44, AND IT IS A CONJUNCTION IN THE WORD COUNT.
      The target has `addu $t5, $a3, $zero' at word 42 -- `q' as a surviving
      COPY of the address the loop guard computed -- and `addiu $a3, $zero,
      0x14' LAST at word 44.  The candidate has neither: it has one pseudo
      serving both the guard and `q', plus the extra `andi' of fact 7.
      Supplying the copy alone would give 109 words, removing the `andi'
      alone gives 107, so the two must be fixed TOGETHER.

   WHY `q' CANNOT BE A COPY WHILE IT IS A PREHEADER LOCAL -- MECHANISM, AND
   IT CLOSES THE OBVIOUS DOOR.  For the guard to compute into its own pseudo
   and `q' to be a copy of it, `q's SET must come AFTER the guard in RTL.
   Every preheader statement precedes the guard, because the guard is the
   copy of the exit test that jump.c's loop rotation inserts at the END of the
   preheader.  The only position after it is inside the loop, where loop.c's
   invariant motion then hoists the set to `loop_start' -- after the guard.
   Measured, three ways:
      `q = &D_80073414[i]' first in the loop body        103 / 32
      the same at its use site, after the `||' gate      103 / 32
      the same plus a `do { } while (0)' round the read  103 / 32
   All three are FIVE WORDS SHORT and all three lose the whole second read
   (`lw $v0, 0xC($t5)' / `nop' / `addu' / `lhu' / `nop', target words
   63-67), which collapses into `v'.  THE 32 IS AN ARTEFACT OF THE SHORTER
   BODY, NOT A BETTER ALLOCATION -- do not chase it.
   The cause is `cse_end_of_basic_block's SKIP_BLOCKS arm, cse.c around line
   8196 in scratch/gcc-src/cdk-gcc-b18.  `-fcse-skip-blocks' is on at -O2;
   the `||' short-circuit's forward branch to the body label satisfies
   `LABEL_NUSES == 1' and the insn before that label is a JUMP_INSN rather
   than a CODE_LABEL, so cse EXTENDS ITS PATH across it and the body block
   inherits the loop-top block's equivalences.  `q's in-loop address
   computation then unifies with the first read's base, both `lw's become one
   MEM and the second `lhu' is replaced by `v'.  With `q' set in the
   preheader there is no in-loop computation to unify, cse knows nothing about
   `q's value inside the loop, and both reads survive -- which is exactly the
   old header's fact 1, now with a mechanism.
   NOTE the `do { } while (0)' is INERT here (103 / 32, identical): the
   NOTE_INSN_LOOP_END break is in the `! after_loop' scan loop, not in the
   skip-blocks path, so a loop note does not break this walk.
   A HAND-ROTATED form -- `if (j < D_80073414[i].unk_02) { q = ...;
   do { ... } while (j < ...); }' -- is 102 / 52, six words short: the
   explicit guard cross-joins with the latch test.

   OTHER SPELLINGS MEASURED BY h176, against the body as parked (so against
   a body with faults A and B live -- re-price before keeping any of them):
     r as `u16'                                      KEPT      108 / 54
     r as `s32'                                                107 / 59
     r as `u32'                                                107 / 58
     r without the `(u32)' on the rand() result                108 / 54
     acc as `s32'                                              106 / 60
     the first read through `q', the second through the symbol 101 / 45
     the three reads all inline, no `v' local                  108 / 54
     the 0x3000 mask and the divide as three statements        108 / 54
     `off' replaced by `j * 0x14' in all three subscripts      108 / 54
   NOTE the cluster at 54: eight different spellings give the IDENTICAL
   figure, which is the brief's signature for a cause none of them touches.
   That cause is now known to be faults A and B plus F1.

   READ THE DISPATCH SHAPES OFF THE LISTING, they are settled:
   - the band walk is `for (i = 1; i < 0x13; i++) if (D_8001F6F8[i] >= r)
     break;' -- an UNSIGNED compare (`sltu'), and `acc = D_8001F6F8[i - 1]'
     afterwards reuses the loop's giv (`lhu $t1, -0x2($v1)').
   - the weight selector is an if/else-if CHAIN, not a switch: 0 -> 0x80,
     1 -> 0x55, 2 -> 0x20, else -> 1, and the ELSE's `addiu $a1, $zero, 0x1'
     sits in the `bne $v1, $t2' delay slot with the `k == 2' arm falling
     through, exactly as func_lo16_8001E824's case 4 does.
   - THIS BODY ADDRESSES A CONSTANT BASE: `*(s32 *)0x80012090', the same
     verdict func_lo16_8001E660 measures 3 rows for and
     csrc/ovl_dungeon_800A4B88.c records.  The masked verifier cannot see
     that displacement.
   - the return is `(s16)i' and the sign extension is LOOP-INVARIANT: the
     target computes `sll $v0, $a2, 16' / `sra $t4, $v0, 16' once in the
     preheader and the return is `addu $v0, $t4, $zero'.

   WHAT THIS SWEEP HELD CONSTANT, so the next agent does not repeat it:
   every cell kept the BAND LOOP as a subscript walk over `D_8001F6F8' with
   `i' as an `s32' counter, and kept the two entry reads ASYMMETRIC (the
   first through the `D_80073414[i]' subscript, the second through `q').
   F1's head is `i's register and `i' is born in that band loop, so the band
   loop's shape -- a cursor pointer instead of the subscript, `i' narrowed,
   the `>=' flipped to `<' with the arms swapped -- is the untried direction.

   PROTOTYPE NOTE: the unit's existing declaration for this function has to
   be `s32 func_lo16_8001EAA4(u8 *, u8 *);' -- it returns the band.  It is
   ALREADY in the committed unit, so `parksplice' now drops this park's copy
   as already-present; that is expected and not rot.  Its only caller,
   func_lo16_8001E660, discards the result, so the width moves nothing.

   FIGURES IN THIS HEADER ARE FROM `aligndiff' ON THE REAL UNIT COPY.
   `ovlverify' on the same body reads 108 / 108 and 49 differing (masked);
   the standalone `onefunc' probe agrees with the unit at 108 / 51.

   DECLARATIONS
   extern u16 D_8001F6F8[];
   s32 func_lo16_8001EAA4(u8 *, u8 *);
   END DECLARATIONS
*/
s32 func_lo16_8001EAA4(u8 *a, u8 *b)
{
    u16 r;
    u16 acc;
    Unk80073414 *q;
    u16 v;
    s32 i;
    s32 j;
    s32 off;
    s32 k;
    s32 m;
    s32 w;

    r = (u32)func_800A6D30() % D_8001F6F8[0x13];
    for (i = 1; i < 0x13; i++)
    {
        if (D_8001F6F8[i] >= r)
        {
            break;
        }
    }
    j = 1;
    q = &D_80073414[i];
    acc = D_8001F6F8[i - 1];
    off = 0x14;
    for (; j < D_80073414[i].unk_02; j++)
    {
        v = *(u16 *)(D_80073414[i].unk_0C + off);
        if ((v & 0x10) == 0)
        {
            if ((v & 0x40) == 0 || *(s32 *)0x80012090 == 2)
            {
                m = *(u16 *)(q->unk_0C + off) & 0x3000;
                k = m / 0x1000 & 3;
                if (k == 0)
                {
                    w = 0x80;
                }
                else if (k == 1)
                {
                    w = 0x55;
                }
                else if (k == 2)
                {
                    w = 0x20;
                }
                else
                {
                    w = 1;
                }
                acc += w;
                if (r < acc)
                {
                    a[0] = i;
                    b[0] = j;
                    return (s16)i;
                }
            }
        }
        off += 0x14;
    }
    a[0] = 0;
    b[0] = 0;
    return 0;
}
