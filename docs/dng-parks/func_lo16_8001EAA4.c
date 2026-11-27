/* func_lo16_8001EAA4 -- ovl_dng_lo16, 108 target words.
   PARKED by agent h176, batch 35, 2026-11-25 at 108 words / 54.
   ADVANCED by agent h331, batch 35, 2026-11-27 to 108 / 51.
   DIAGNOSED by agent h343, batch 35, 2026-11-27.  STILL 108 words / 51 --
   no cell improved it -- but the 51 are now ONE CASCADE plus one conjunction
   instead of three faults, the first link is named down to the compiler pass
   and the source line that decides it, h331's stated untried direction is
   RETRACTED as the wrong axis with its proof left standing, and the one
   spelling that reaches the target's word 44 is identified.
   Reproduces: parksplice measures 108 words / 51 aligned differences and the
   standalone onefunc probe agrees.

   WHAT IT IS: a weighted random pick over D_80073414.  It draws
   `rand() % D_8001F6F8[0x13]', walks D_8001F6F8[1..0x12] to find the band
   the draw falls in, then walks that band's D_80073414[i] entry list
   accumulating a per-entry weight (0x80 / 0x55 / 0x20 / 1, selected by bits
   12-13 of each entry's first halfword) until the running total passes the
   draw.  It writes the band in a[0] and the entry index in b[0] and returns
   the band, or zeroes both and returns 0.  func_lo16_8001E660 calls it as
   its fall-out path.

   =====================================================================
   THE FIRST ROW BY ADDRESS, AND WHAT IS EXCHANGING THERE
   =====================================================================

   Word 13, 0x8001EAD8.  Candidate `li a3,1', target `addiu $a2,$zero,0x1'.
   That is `i = 1'.  It is not two values exchanging but THREE, a 3-cycle over
   $a2 / $a3 / $t2:

       value                  target    candidate
       i                      $a2       $a3
       D_8001F6F8 base        $a3       $t2
       D_80073414 base        $t2       $a2

   and every other global allocno in the body sits one or two registers HIGHER
   in the candidate than in the target.  The full map, read off `-da' on a
   `onefunc' probe and checked against the aligndiff rows:

       pseudo  value                      target  candidate
       151     m (the 0x3000 mask)        $v0     $v0     agrees
       89      k                          $v1     $a1
       91      w                          $a1     $a2
       85      v                          $v1     $a1
       182     D_8001F6F8[1] cursor       $v1     $v1     agrees
       86      i                          $a2     $a3
       124     i*4                        $a1     $a1     agrees
       87      j                          $t0     $t0     agrees
       88      off                        $a3     $t1
       108     (u32)r for the band test   $a1     $a1     agrees
       83      acc                        $t1     $t2
       114     D_80073414 base            $t2     $a2
       84      q                          $t5     $t3
       82      r                          $a0     $a0     agrees
       145     the constant 2             $t2     $t4
       130     a COPY of 114, in-loop     $t3     $v1
       159     sign_extend(i), invariant  $t4     $t5
       156     a SECOND (u32)r            --      $a0     fact 7's extra andi
       101     D_8001F6F8 base            $a3     $t2
       80 / 81 a / b                      $s0     $s0     agrees

   Note the target puts THREE of these in $a3 in disjoint ranges: the
   D_8001F6F8 base (word 14), the D_80073414 guard address (word 34), and
   `off' (word 44).

   =====================================================================
   WHICH PASS DECIDED IT: LOCAL-ALLOC, and it is ONE decision
   =====================================================================

   `;; 21 regs to allocate: 151 89 91 85 182 86 124 87 88 108 83 114 84 82
   145 130 101 159 156 80 81', with `151 preferences: 2', `130 preferences: 3',
   `82 preferences: 4', `156 preferences: 4'.

   global.c's find_reg runs TWO passes, and PASS 0 adds
   `regs_someone_prefers[allocno]' to the used set (global.c:955-956).
   prune_preferences (global.c:866-884) builds that set from the
   `hard_reg_full_preferences' of every LOWER-priority CONFLICTING allocno.
   For k (allocno 89, allocated SECOND) that set is exactly {3, 4}: 3 from
   130 and 4 from 156, both of which 89 conflicts with and both of which are
   allocated later.  Those are precisely the two registers the target gives to
   k/v and to r.  So:

       k  is shut out of $v1 in pass 0 and takes $a1
       w  conflicts with k, so it takes $a2
       v  is shut out of $v1 too and shares $a1 with k
       i  hard-conflicts with 2, 3 and 4 and conflicts with k and w,
          so it takes $a3
       and off, acc, the D_80073414 base and the constant 2 all shift up
       one register behind i.

   WHERE 130'S PREFERENCE FOR $v1 COMES FROM -- THIS IS THE DECISION.
   Insn 80 is `(set (reg 114) (lo_sum (reg 122) (symbol_ref "D_80073414")))'.
   LO_SUM's RTX format begins with `e', so set_preference (global.c:1545)
   takes src = XEXP(src,0) = reg 122 and then does
   `if (reg_renumber[src_regno] >= 0) src_regno = reg_renumber[src_regno];'
   -- it converts a LOCAL-ALLOCATED pseudo to its hard register.  LOCAL-ALLOC
   put pseudo 122, the `high(D_80073414)' temp, in $v1 (`122 in 3'), so 114
   gets a plain (non-copy) preference for register 3.  expand_preferences
   (global.c:520) then MERGES 114's preference into 130 across the copy
   `(set (reg 130) (reg 114))' -- 130 is dead-source-linked to 114, which is
   the function's exact condition -- and prune_preferences deletes it from 114
   (114 hard-conflicts with 3) but NOT from 130, which does not.  130 is
   SIXTEENTH in the order and conflicts with k, v and w, so one inherited
   preference reserves $v1 against all three.

   AND THE TARGET'S `%hi' TEMP IS IN $v0, NOT $v1.  Target word 30 is
   `lui $v0, %hi(D_80073414)'; candidate word 30 is `lui $v1, 0x0'.  The
   reason is the EMITTED ORDER: the target computes `i*5' and `i*20' AFTER the
   lui/addiu pair (target words 32-33), the candidate BEFORE it (candidate
   words 28-29), so in the candidate $v0 is live across the lui and the `%hi'
   temp is pushed to $v1.  Every arithmetic temp in that block is
   local-allocated to $v0 in the candidate: `112 in 2', `113 in 2',
   `119 in 2', `120 in 2'.

   SO h331's F1 AND F2 ARE ONE DECISION, NOT TWO.  F2's three position rows
   (the preheader address ordering) are the CAUSE of F1's register rows.
   CORRECTION TO h331's PARTITION, and it matters because the decision count
   rests on it: the header said "48 `R' rows".  aligndiff counts
   44 `R' + 4 `X' + 2 deletions + 1 insertion = 51, which is also the
   dispatcher's own figure (44r 1i 2o 4p).  The four `X' rows are words 33,
   39, 42 and 43, so THREE of them are inside D2's word-39..44 group and one
   (word 33) is inside D1's position trio.  F1 is 44 rows, not 48.
   I traced the cascade by hand through find_reg for allocnos 89, 91, 85, 182,
   86, 124, 87, 88, 108, 83, 114 and 145 against the printed conflict sets,
   assuming only that 130 loses its preference for register 3, and every one
   of them lands on the TARGET's register.  MARK THAT AS A PREDICTION: I never
   produced the order, so it is unverified by compilation.

   WHICH PASS CHOOSES THE EMITTED ORDER -- NOT ESTABLISHED, AND READ THIS
   BEFORE SWEEPING.  local-alloc runs after sched1, so the order is sched1's.
   `sched.py --sched1' basic block 3 picks 90, then 88, then 82 at T-5, T-6,
   T-7; insns 90 and 82 BOTH carry the boosted flat constant 7f000001, so the
   pick between them is the LUID tie-break, and the target needs insn 82
   (`q = base + i*20') to have the HIGHER luid -- i.e. to come AFTER insn 90
   (`&D_8001F6F8[i]') in RTL.  That is fact 3's swap, and fact 3 is one word
   short, so the order is REACHABLE but not by that spelling.  What I have NOT
   established is whether a reachable RTL order exists that does not cost the
   band loop's base copy.

   =====================================================================
   RETRACTED: THE BAND LOOP IS NOT THE AXIS
   =====================================================================

   h331's closing note said "F1's head is `i's register and `i' is born in
   that band loop, so the band loop's shape -- a cursor pointer instead of the
   subscript, `i' narrowed, the `>=' flipped to `<' with the arms swapped --
   is the untried direction."  That is the WRONG AXIS.  `i's register is not
   decided in the band loop; it is decided in the inner loop's PREHEADER by
   which register local-alloc gives the `high(D_80073414)' temp, and `i' is
   simply sixth in a queue behind k, w and v.
   h331's PROOF STANDS and is in fact what rules the band loop out: fact 5's
   four inert declaration permutations reach `i's allocno ordering and move
   nothing, so no reordering of `i' against its neighbours is the lever.

   =====================================================================
   NEW MEASUREMENTS BY h343, one change at a time from the 51 body
   =====================================================================

   8. FACT 3 RE-MEASURED, AND THE LOST WORD IS NAMED.  `acc' before `q' is
      107 / 58, confirming h331's figure.  aligndiff says WHICH word goes: it
      is target word 14, `addu $a3, $v1, $zero' -- the D_8001F6F8 BASE COPY.
      The swapped body walks the band loop off $v1 directly (`addiu a1,v1,2')
      and spends the saved word on a `move a2,a0' copy of `r'.  So fact 3's
      "one word short" is a BAND-LOOP fact, not a preheader fact: the base
      copy survives only when `q' is computed before `acc'.  It also does NOT
      move the `%hi' temp off $v1 -- the lui/addiu simply slide to words
      32-33 behind the i*20 chain, which is the wrong half of the swap.
   9. `off' IS A STRENGTH-REDUCED GIV, NOT A PREHEADER LOCAL, AND THAT IS
      WHERE THE TARGET'S WORD 44 COMES FROM.  Writing `j * 0x14' in both
      subscripts and deleting `off' entirely measures 108 / 55, and the
      DELETION ROW AT WORD 44 DISAPPEARS: `addiu $t0, $zero, 0x14' is emitted
      in BASIC BLOCK 4 -- the loop preheader proper, after jump.c's rotated
      guard -- exactly where the target has `addiu $a3, $zero, 0x14', because
      a giv's initial value is computed at `loop_start' and a preheader
      statement is emitted before the guard.  h176's own table priced this
      spelling at 108/54 against the parked body, where faults A and B were
      still live, and it was never re-priced.
      It costs 4 rows elsewhere (`j' moves to $t1 and `off' to $t0, adding
      rows 21, 26, 37), so it is WORSE ALONE.  HOLD IT: it is the brief's
      "worse alone, necessary in combination" shape, and it is the only cell
      anyone has found that reaches the target's block for that word.

   =====================================================================
   THE 51 ROWS REGROUPED -- TWO DECISIONS
   =====================================================================

   D1 -- 47 rows: the 44 `R' rows AND F2's 3 position rows (-28 / +29 / X33)
      are ONE decision: the
      `high(D_80073414)' temp's local-alloc register, which follows from the
      emitted order of the lui/addiu pair against the i*5 / i*20 chain.
   D2 -- the word-39..44 group (X39, X42, X43, -44), h331's F3.  A
      conjunction in the word count: the target has `addu $t5,$a3,$zero' at
      word 42 (`q' as a surviving COPY of the guard address) and
      `addiu $a3,$zero,0x14' LAST at word 44; the candidate has neither, plus
      fact 7's extra `andi' at word 42.  h331 measured the copy alone at 109
      words and the andi removal alone at 107, hence "must be fixed together".
      MEASUREMENT 9 ABOVE SPLITS IT: the word-44 half is now reachable on its
      own, so this is two separable halves rather than one indivisible pair.

   Honest count: THE 51 ARE TWO DECISIONS -- one cascade of 44 register rows
   with the 3 position rows that are its cause (47), and one word-count
   conjunction of 4.  47 + 4 = 51.

   =====================================================================
   FACTS CARRIED FORWARD -- all still load-bearing
   =====================================================================

   A. `j = 1' MUST BE A STATEMENT BEFORE `q', NOT THE `for' INIT -- 3 ROWS.
      The target emits `addiu $t0, $zero, 0x1' TWICE, at word 21 in the band
      loop's `beqz' delay slot and again at word 26 on the fall-out path.
      That is reorg stealing the first insn of the loop-exit JOIN BLOCK into
      the delay slot and retargeting the branch one insn further on, which it
      can only do when `j = 1' IS that first insn.
   B. A SEPARATE `s32 m' FOR THE MASKED VALUE -- 4 ROWS.  `k = x & 0x3000;
      k = k / 0x1000 & 3;' costs a `move $v0, $a1' in the `bgez' delay slot
      where the target has a `nop'; `m = x & 0x3000; k = m / 0x1000 & 3;'
      does not.  A and B are ADDITIVE.
   3. `q = &D_80073414[i]' MUST COME BEFORE `acc = D_8001F6F8[i - 1]'.
      q first 108 / 51 KEPT; q after acc 107 / 58, one word short, in both
      spellings of the swap.  See measurement 8 for which word.
   4. `off = 0x14's POSITION AMONG THE PREHEADER STATEMENTS IS FREE -- three
      positions, 51 / 51 / 51.
   5. DECLARATION ORDER IS INERT -- four permutations, 51 / 51 / 51 / 51,
      including one that moves every `s32' ahead of every `u16' and one that
      reverses the whole list.  Do not spend another measurement on
      `allocno_compare' here.  This is also the proof that retracts the band
      loop as an axis.
   6. THE POINTER-SUM OPERAND ORDER IS FREE.  `unk_0C' is a `u8 *', so
      `*(u16 *)(q->unk_0C + off)' is a `pointer_int_sum' and emits base-first
      while the target's `addu $v0, $a3, $v0' has `off' first; writing the
      integer form at BOTH reads measures 108 / 51 with those two rows
      unchanged.  They are naming rows inside D1's rotation.
   7. THE EXTRA `andi $a0, $a0, 0xFFFF' AT WORD 42 IS `r's SECOND TRUNCATION
      (pseudo 156).  The target truncates once, into $a1 at word 16, and uses
      the RAW `mfhi' result for `r < acc'.
      `u32 r' alone 107 / 54, one word short; `u32 r' with `(u16)r' in the
      band test 108 / 52 with the andi row GONE.
      NOTE FOR D1: 156 is also the source of the `4' in
      `regs_someone_prefers[89]', so removing it changes k's pass-0 exclusion
      set as well.  Nobody has priced it PAIRED with anything.

   WHY `q' CANNOT BE A COPY WHILE IT IS A PREHEADER LOCAL -- mechanism, and
   it closes the obvious door on D2's other half.  For the guard to compute
   into its own pseudo and `q' to be a copy of it, `q's SET must come AFTER
   the guard in RTL.  Every preheader statement precedes the guard, because
   the guard is the copy of the exit test jump.c's loop rotation inserts at
   the END of the preheader.  The only position after it is inside the loop,
   where loop.c's invariant motion hoists the set to `loop_start'.  Measured
   three ways:
      `q = &D_80073414[i]' first in the loop body        103 / 32
      the same at its use site, after the `||' gate      103 / 32
      the same plus a `do { } while (0)' round the read  103 / 32
   All three are FIVE WORDS SHORT and all three lose the whole second read
   (target words 63-67), which collapses into `v'.  THE 32 IS AN ARTEFACT OF
   THE SHORTER BODY -- do not chase it.  The cause is
   `cse_end_of_basic_block's SKIP_BLOCKS arm, cse.c around line 8196 in
   scratch/gcc-src/cdk-gcc-b18: `-fcse-skip-blocks' is on at -O2, the `||'
   short-circuit's forward branch satisfies `LABEL_NUSES == 1' and the insn
   before that label is a JUMP_INSN rather than a CODE_LABEL, so cse EXTENDS
   its path across it and the body block inherits the loop-top block's
   equivalences.  The `do { } while (0)' is INERT here because the
   NOTE_INSN_LOOP_END break is in the `! after_loop' scan, not the
   skip-blocks path.  A HAND-ROTATED form is 102 / 52, six words short: the
   explicit guard cross-joins with the latch test.

   OTHER SPELLINGS MEASURED BY h176 against the body AS PARKED, so with
   faults A and B live -- RE-PRICE BEFORE KEEPING ANY OF THEM, measurement 9
   is what happens when you do:
     r as `u16'                                      KEPT      108 / 54
     r as `s32'                                                107 / 59
     r as `u32'                                                107 / 58
     r without the `(u32)' on the rand() result                108 / 54
     acc as `s32'                                              106 / 60
     the first read through `q', the second through the symbol 101 / 45
     the three reads all inline, no `v' local                  108 / 54
     the 0x3000 mask and the divide as three statements        108 / 54
     `off' replaced by `j * 0x14' in all three subscripts      108 / 54
   The cluster at 54 -- eight spellings, one figure -- is the brief's
   signature for a cause none of them touches.  That cause is faults A and B
   plus D1.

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

   =====================================================================
   WHAT h343's SWEEP HELD CONSTANT, and whether this is a floor
   =====================================================================

   Every cell kept the band loop as a subscript walk with `i' an `s32'
   counter, `r' as `u16', `m' separate, and the two entry reads asymmetric.
   It varied ONLY the preheader statement order and the `off' / `j * 0x14'
   spelling -- two cells.  It says NOTHING about how to get the lui/addiu
   emitted BEFORE the i*5 / i*20 chain, which is the whole remaining question,
   and nothing about fact 7 paired with anything.

   NEXT AGENT: the single question is "what makes $v0 free across the
   `lui %hi(D_80073414)'", because that is what gives the `%hi' temp $v0,
   deletes 130's inherited preference for $v1, and lets k, v, w, i, off, acc,
   the D_80073414 base and the constant 2 all fall into the target's
   registers at once.  Pair measurement 9 with whatever you try; it is the
   only cell that reaches block 4.

   IF THIS IS AT A FLOOR, here is what would have to be false: that the
   emitted order of {lui, addiu} against {i*5, i*20} is reachable from C at
   all.  It is a sched1 LUID tie-break between two insns that both carry the
   flat boost, so it can only move by changing RTL order, and every RTL order
   found so far that puts insn 82 after insn 90 costs the band loop's base
   copy (measurement 8).  If someone shows that no such order exists, the body
   is at a floor at 51 and the park should be closed as a permuter job.

   PROTOTYPE NOTE: the unit's existing declaration has to be
   `s32 func_lo16_8001EAA4(u8 *, u8 *);' -- it returns the band.  It is
   ALREADY in the committed unit, so `parksplice' drops this park's copy as
   already-present; that is expected and not rot.  Its only caller,
   func_lo16_8001E660, discards the result, so the width moves nothing.

   FIGURES IN THIS HEADER ARE FROM `aligndiff' ON THE REAL UNIT COPY.
   `ovlverify' on the same body reads 108/108 and 49 differing (masked);
   the standalone `onefunc' probe agrees with the unit at 108 / 51.
   Unit gate on the copy carrying this body: 64 names, 64 rows, every other
   defined body 0 differing, this function named in the list.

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
