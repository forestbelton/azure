/*   ================================================================
   LANDED 2026-11-27 by h339 (batch 37): 82 words / 82 words /
   0 ALIGNED DIFFERENCES / 0 differing.  The body below IS the landing and
   the unit copy handed back is
   scratch/azure-dng/agent-h339-parks/both/ovl_dng_b31f.c (136 defined
   bodies, 136 rows, every row 0).  Unit gate, relcand, declcheck and an
   `ovlverify --raw' read of every displacement all clean.
   ================================================================

   WHAT LANDED IT, AND THE MECHANISM IS THE ALIAS ESCAPE IN ALL THREE
   DEPENDENCE PREDICATES.  `true_dependence', `anti_dependence' and
   `output_dependence' (sched.c:854-911, cdk-gcc-b18) each drop a conflict
   when one MEM has MEM_IN_STRUCT_P set with a VARYING address and the other
   has it CLEAR with a FIXED one, provided the excusing side is not QImode.
   `rtx_varies_p' treats a LO_SUM's operand 0 as constant (rtlanal.c:104), so
   D_800E296C's load and store are FIXED non-struct scalars while the
   +0xB2/+0xB0 stores -- through a pointer loaded from D_b31f_80174CD8 --
   VARY.  Writing that pair as ARRAY REFS therefore excuses the whole
   D_800E296C group against them, which is this park's entire residue.  The
   witness is direct: with ONLY that change, F's source position becomes NOT
   MEASURABLE, 35 rows in all eight slots.
   The g-block has to be flagged too, because its base is a PSEUDO and so
   varies as well: left as plain casts it is the `fixed non-struct scalar'
   the pair gets excused against, and the whole 0x3714/0x371A/0x371C block
   floats to the top of the function (36 rows).

   Priced one at a time FROM THE BODY AT 0, flipping one member back:
       the +0xB2/+0xB0 pair as `*(s16 *)(q + 0xB2)'            16 rows
       the three zero stores as `*(s16 *)(g + 0x371x)'         19 rows
       the 0x371C publish as `*(s32 *)(g + 0x371C)'            36 rows
       the 0x3714 RMW as `*(u16 *)(g + 0x3714)'                26 rows
   And from the PARKED body the +0xB2 pair alone is 35 -- WORSE than 16 --
   so a one-at-a-time sweep discards the decisive member at step one.  The
   30-order table below held all four sites constant.

   RETRACTED -- "F's POSITION SWEPT ACROSS ALL NINE SLOTS: 16, 16, 16, 16,
   28, 28, 23, 23, 23 ... 16 is the floor".  Two things are wrong.  The
   re-measured sweep is TEN slots and reads 16, 16, 16, 16, 16, 28, 28, 23,
   23, 23 -- F before the 0x3714 RMW is also 16, and F AFTER THE COPY is 28,
   not 23, so the dispatcher's "F-after-E (23 alone)" lead was pointing at
   the wrong cell.  And from the LANDED body the same sweep is
   0, 0, 0, 0, 0, 0, 0, 0, 16, 28: F's position is FREE anywhere up to the
   zero stores.  The whole order table was pricing one live fault, not a
   shape.  The body below is therefore the PLAIN SOURCE READING
   G A B C D E F H I J, which this park priced at 28.

   RE-PRICED FROM THE BODY AT 0 -- HELD: `i' must be `s32' here (`s16' is
   83 words / 24); the RMW as `(x & ~0x10) | 9' is 3 rows; `q' SET TWICE is
   7 rows (this park priced the same change at 22, so the direction held and
   the magnitude did not).  NOW FREE, so NOT A WITNESS: the three zero stores
   written ASCENDING (0) -- the descending requirement inherited from
   func_b31f_8016DC8C does not reach this body once they are array refs.

   EVERYTHING BELOW THIS LINE IS THE PARK AS IT STOOD, kept as the record of
   what was tried.  Its row counts were all measured against a body with a
   live fault.
   ----------------------------------------------------------------
 PARK: func_b31f_801712C4 (ovl_dng_b31f) -- 82 words / 82 words /
   16 ALIGNED DIFFERENCES.  Agents h173 (batch 35) then h308 (batch 36).
   One-member family.  OWNS NO JUMP TABLE.  `--breakdown': 2 register-only,
   0 immediate/displacement, 4 opcode, 10 position; 16 independent and
   0 branch-derivative.  NO SYMBOL MISMATCHES on any row.

   WHAT IT DOES: the bank's arming routine for the D_b31f_80174CD8 actor.
   Publish D_b31f_80174B38 into D_b31f_80174AB4, clear D_b31f_80174AB8, put
   1 in the record's +0xB2 and +0xB0, copy four bytes of D_b31f_80174C58 to
   the raw address 0x80013720, raise 0x8000000 in D_800E296C, set bits 0 and
   3 and clear bit 4 of the 0x80013714 word, zero 0x8001371A/18/16, publish
   D_b31f_80174C58's ADDRESS at 0x8001371C, then walk the engine's two +0xAC
   actor slots through func_b31f_8016F140 and func_8009A028, raising
   0x80000000 in each live one's node +0x10.

   THE RESIDUE IS ONE GROUP AND NOTHING ELSE.  Re-measured word by word:
   words 0..11, 18..19, 25..34, 37..81 all match EXACTLY.  The whole 16 is
   the F group -- `D_800E296C |= 0x8000000' -- which the candidate emits as
   five insns at words 12, 15, 17, 20 and 22 while the target has them at
   30, 31, 32, 33 and 35:

       target 30  lui $a1, %hi(D_800E296C)
       target 31  lw  $v0, %lo(D_800E296C)($a1)
       target 32  lui $v1, (0x8000000 >> 16)
       target 33  or  $v0, $v0, $v1
       target 34  lui $v1, %hi(D_80013714)        <- H's `(high)', INTERLEAVED
       target 35  sw  $v0, %lo(D_800E296C)($a1)
       target 36  lhu $v0, %lo(D_80013714)($v1)

   CORRECTED FIGURES.  The park's own line "displacing the
   `lw %lo(D_b31f_80174CD8)', the `li 1' and the `lui %hi(D_b31f_80174C58)'
   by two slots each" is right in kind and wrong in size: those three are
   displaced by 4, 8 and 8 slots (candidate 16/23/24 against target 12/15/16).
   The direction claim "all 16 rows are in stream positions 12..24 and
   30..36" is correct.

   RETRACTED -- the park's closing paragraph says "gcc 2.7.2's sched1 is
   bottom-up, so an insn emitted LATE is one picked EARLY, i.e. one with a
   LOW priority and a LOW luid".  The first half is right and the second is
   backwards on both counts.  Picked early means a HIGH priority (or the
   sched1 birthing boost), and at equal priority `rank_for_schedule' takes
   its arguments SWAPPED and returns `LUID (*y) - LUID (*x)', so the HIGHER
   luid sorts to ready[0] and is picked FIRST.  Anything swept off that
   sentence was swept the wrong way.

   THE MECHANISM, NAMED, AND IT IS AN EXISTING LEVER -- grep `birthing'.
   `adjust_priority' (sched.c:2550, cdk-gcc-b18) runs only at sched1
   (`reload_completed == 0').  REG_DEAD notes are stripped first so
   `n_deaths' is always 0 and the `case 0:' arm always runs:
   `if (birthing_insn_p (PATTERN (prev))) INSN_PRIORITY (prev) = max_priority',
   which during scheduling is LAUNCH_PRIORITY 0x7f000001 (sched.c:189, set at
   :3998).  `birthing_insn_p' (sched.c:2512) ends `return (reg_n_sets[i] == 1);'.
   So a single-set value insn is picked the moment it is ready and, the
   scheduler being backward, is EMITTED AS LATE AS POSSIBLE; an insn that is
   NOT boosted (a store, or a multi-set destination) keeps its real priority,
   LINGERS, and is EMITTED EARLY -- which is why the candidate's F group
   lands in the prologue-save region at the top of the block.
   `tools/decomp/sched.py <copy> <fn> --sched1' prints `(7f000001)' beside
   every boosted insn; read it rather than reasoning about it.

   F's five insns are priority 1, 1, 2, 3 and 4.  F is the FIRST statement in
   the body below, so its `(high D_800E296C)' has the LOWEST luid of the
   priority-1 lingerers and is emitted FIRST of them; the target emits it
   LAST of them.  **But the park already swept F across all nine source slots
   (16, 16, 16, 16, 28, 28, 23, 23, 23), so the luid argument alone does not
   close it.**  Per batch 36's rule, that makes F-after-E (23 alone) the half
   to re-try PAIRED with a third change.  h308 ran only one such pairing (see
   below); the rest of that space is OPEN and is the next thing to do.

   MEASURED AND REJECTED BY h308, from the body below:
     * THE PARK'S OWN UN-RUN NEXT STEP, now run.  Splitting the
       read-modify-write through a local -- `w = D_800E296C;' as the first
       statement and `D_800E296C = w | 0x8000000;' after the four-byte copy
       -- is 25 (17 register-only, 0 opcode, 8 position).  It does what the
       park predicted to the LOAD: opcode rows fall from 4 to 0 and position
       rows from 10 to 8.  It is rejected because the long live range costs
       $t0 and $a3 and 17 register rows.  **So the park's hypothesis was
       half right: the load's placement improves, the live range is what
       kills it.**  A spelling that lengthens the `lw''s dependence chain
       WITHOUT a block-spanning local is still worth finding.
     * `q = D_b31f_80174CD8; ... q += 0x20;' (the pointer local SET TWICE,
       to defeat the birthing boost) is 22 -- WORSE by 6.  **And the reason
       matters: `q = D_b31f_80174CD8 + 0x20;' as ONE expression ALREADY
       emits the target's in-place `addiu $v1, $v1, 0x20' (candidate word 21
       against target word 19), because combine folds it.**  Do not spend
       time on this device here even though the target's listing shows the
       in-place form.  THE SAME DEVICE IS THE LEVER ON func_b31f_8016DF94 IN
       THIS UNIT, where it closed that body's `(high D_800E3D7C)' fault --
       so it DOES NOT TRANSFER between the two walks in this one unit, which
       is this file's third instance of that warning.
     * F moved to the plain-source slot (after E, before H) TOGETHER with
       the q-split: 35.  REJECTED -- but this is the ONLY pairing of
       F-after-E that has been priced.

   WHAT THE PARK'S 30-ORDER SWEEP HELD CONSTANT: every one of the 30 held
   the RMW SPELLING fixed (`D_800E296C |= 0x8000000' as a single statement)
   and held `q' as a single expression.  Both are now priced (25 and 22) and
   neither closes.  The table below is what was tried, not what is possible.

   TWO THINGS THIS BODY SETTLES FOR THE UNIT, both from the listing:
   1. THE 0x8001xxxx BLOCK IS THE CONSTANT BASE AGAIN -- one `lui` with no
      `addiu` serving 0x3714/0x3716/0x3718/0x371A/0x371C, exactly as
      func_b31f_8016DC8C measured (struct alias 16/5, declared array 16/5,
      five symbols 19/13, raw constants 21/21).  So THIS BODY ADDRESSES A
      CONSTANT BASE and a masked `0 differing` would not be sufficient for
      it: the four displacements must be read off the listing by eye, and
      the three zero stores are written DESCENDING (0x371A, 0x3718, 0x3716)
      as 8016DC8C requires.
      AND A CONSEQUENCE h308 MEASURED ON THE SIBLING: at sched1 the constant
      base is still a pseudo carrying `REG_EQUAL (const_int -2147418112)',
      so alias analysis RESOLVES it and these stores do not conflict with
      any `symbol_ref' load; at sched2 the base is a register holding
      `lui %hi(...)' and they conflict with everything.  **Every load/store
      ordering question in a constant-base body is decided at sched1, and
      sched2 can only preserve it.**  Do not read sched2 for it.
   2. 0x80013720 IS A SEPARATE RAW CONSTANT ADDRESS, NOT `g + 0x3720`.  The
      target builds it with `lui $a2, 0x8001' / `ori $a2, 0x3720' -- the
      lui/ori pair is how cc1psx materialises an integer CONSTANT, where a
      symbol gives lui/addiu %lo and the 0x80010000 base gives a bare `lui'
      because its low half is zero.  A displacement off `g' would have been
      legal (0x3723 fits an `swl') and is not what the target does.
   3. The four-byte copy is UNALIGNED (`lwl'/`lwr' + `swl'/`swr'), so it
      goes through a 4-byte `u8 bb[4]' name struct of alignment 1 -- the
      same device as func_b31f_8016E138's UnkDngB31fName12 record copy.
   4. `i' IS `s32' HERE, not `s16': this loop's index is `sll $s0, $s1, 2'
      and its test a bare `slti $v0, $s1, 0x2'.  (func_b31f_8016DF94's
      otherwise identical walk has `sll 16'/`sra 14' and `sll 16'/`sra 16',
      which is the `s16' form.  The two walks in one unit want different
      widths, so neither is evidence about the other.)

   MEASURED AND REJECTED by h173 -- 30 orders, FLAT AT 16 on every axis.
   Statement labels: A = the D_b31f_80174AB4 publish,
   B = `q = D_b31f_80174CD8 + 0x20', C = `D_b31f_80174AB8 = 0',
   D = the +0xB2/+0xB0 pair, E = the four-byte copy,
   F = `D_800E296C |= 0x8000000', G = `g = (u8 *)0x80010000',
   H = the 0x3714 read-modify-write, I = the three zero stores,
   J = the 0x371C publish.

   | order                                         | aligned |
   | G A B C D E F H I J   (plain source reading)  |   28    |
   | G F A B C D E H I J   (as written below)      |   16    |
   F's POSITION SWEPT ACROSS ALL NINE SLOTS: 16, 16, 16, 16, 28, 28, 23,
   23, 23 -- so F must come before the +0xB2/+0xB0 pair and anywhere there
   is equivalent.  Not convex, and 16 is the floor.
   E's POSITION SWEPT ACROSS ALL EIGHT SLOTS with F first: 37, 37, 37, 37,
   16, 16, 16, 16 -- E must come after the +0xB2/+0xB0 pair.
   Also measured, all with F first: I before H 16; E last 16; `g' assigned
   just before its own block instead of at the top 16 (NOT MEASURABLE here,
   so this body is no evidence for func_b31f_8016DDB8's position fact);
   `q' computed before the D_b31f_80174AB4 publish 16.
   WORSE: the g block written first 56; A moved after D 33; C after D 26;
   J before I 27; the +0xB0 store before the +0xB2 store 17; the
   D_b31f_80174AB8 clear before the D_b31f_80174AB4 publish 22.

   DECLARATIONS
   extern s32 D_b31f_80174AB4;
   extern s16 D_b31f_80174AB8;
   extern u8 D_b31f_80174B38[];
   extern u8 D_b31f_80174C58[];
   extern u8 *D_b31f_80174CD8;
   extern u32 D_800E296C;
   extern u8 *D_800E3D7C;
   void func_8009A028(u8 *);
   void func_b31f_8016F140(u8 *p);
   typedef struct UnkDngB31fName4
   {
       u8 bb[0x4];
   } UnkDngB31fName4;
   END DECLARATIONS */
void func_b31f_801712C4(void)
{
    u8 *g;
    u8 *q;
    u8 *e;
    s32 i;

    g = (u8 *)0x80010000;
    D_b31f_80174AB4 = (s32)D_b31f_80174B38;
    q = D_b31f_80174CD8 + 0x20;
    D_b31f_80174AB8 = 0;
    ((s16 *)q)[0x59] = 1;
    ((s16 *)q)[0x58] = 1;
    *(UnkDngB31fName4 *)0x80013720 = *(UnkDngB31fName4 *)D_b31f_80174C58;
    D_800E296C |= 0x8000000;
    ((u16 *)g)[0x1B8A] = (((u16 *)g)[0x1B8A] | 9) & ~0x10;
    ((s16 *)g)[0x1B8D] = 0;
    ((s16 *)g)[0x1B8C] = 0;
    ((s16 *)g)[0x1B8B] = 0;
    ((s32 *)g)[0xDC7] = (s32)D_b31f_80174C58;
    for (i = 0; i < 2; i++)
    {
        if (*(u8 **)(D_800E3D7C + i * 4 + 0xAC) != NULL)
        {
            func_b31f_8016F140(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            func_8009A028(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
            *(s32 *)(e + 0x10) |= 0x80000000;
        }
    }
}
