/* func_s56_80025AD8 -- ovl_dng_s56, 109 words.
   PARKED at 109 words / 7 ALIGNED DIFFERENCES.  Agent h179 (batch 35)
   recorded 5; re-measured by agent-h295 on 2026-11-26 against the current
   unit it is 7, so THE 5 IN THE OLD HEADER IS STALE -- the body below is
   unchanged and still the best known.
   ovlverify on the same body: 109/109, 5 differing (masked).
   dngfam: one-member family, so this body lands once.

   NOT CLOSED.  What h179's sweep held constant, and what I did about it, is
   at WHAT THE SWEEP HELD CONSTANT below.

   WHAT IT DOES.  The 7x7 scan that FILLS the two bank-local tables
   func_s56_80025C8C later stamps into the cell grid.  It publishes the
   caller's (x, y) cell into D_8002744C / D_8002744D as bytes, then for each
   of the 49 cells around (x - 3, y - 3):
     * D_800273CC[j][i] = -func_800BCA68((u16)(ix * 0x40), (u16)(iz * 0x40))
     * func_8009B4B0(D_800E3D7C, (u16)ix, (u16)iz), and if the result is
       neither NULL nor D_s56_8002732C, raise 0x100000 in its +0x14 word
     * D_800274DC[j][i] = func_s56_80025D30(...) when (ix, iz) is inside the
       grid, NULL otherwise.
   No constant-base (0x800xxxxx) addressing anywhere in this body, so
   ovlverify's masked mode is trustworthy here; relcand is clean.

   THE RESIDUE -- 7 rows, ALL IN THE ONE BASIC BLOCK (.Ls56_80025C14) that
   computes the D_800274DC store address.  PARTITION: 2 insertions,
   2 deletions, 3 register rows.  NO OPCODE ROWS -- every word present is the
   right instruction, so this is a position-plus-allocation fault and nothing
   else.

       target                             candidate
       lui   $v0, %hi(D_800274DC)         sll   $v0, $s1, 2      (i * 4)
       addiu $v0, $v0, %lo(D_800274DC)    sll   $v1, $s4, 5      (j * 0x20)
       sll   $v1, $s4, 5                  lui   $a3, %hi(...)
       addu  $v1, $v1, $v0                addiu $a3, $a3, %lo(...)
       sll   $v0, $s1, 2                  addu  $v1, $v1, $a3
       addu  $v0, $v0, $v1                addu  $v0, $v0, $v1
       sw    $a0, 0x0($v0)                sw    $a0, 0x0($v0)

   TWO FAULTS, AND ONE CAUSES THE OTHER:
   (A) THE BASE IS MATERIALISED LATE.  In the target `lui'/`addiu' are the
   FIRST two insns of the block; in the candidate they sit between the two
   `sll's and the first `addu'.
   (B) THE BASE THEREFORE NEEDS A THIRD REGISTER.  In the target the base
   dies at the first `addu', so $v0 is free again for `i * 4'; in the
   candidate `i * 4' already holds $v0, so the base takes $a3.

   (A) IS NOW PROVEN, not inferred.  sched.py on this body prints basic block
   11 (insns 207..61), and the lui/addiu are insns 307 and 308:

       (insn 307 214 308 (set (reg:SI 7 a3) (high:SI (symbol_ref "D_800274DC"))))
       (insn 308 307 216 (set (reg:SI 7 a3) (lo_sum:SI (reg:SI 7 a3)
                                              (symbol_ref "D_800274DC"))))

   Insn numbers above every original insn in the block, and sitting between
   insn 214 (`sll $v1,$s4,5') and insn 216 (the first `addu'): these are
   RELOAD-GENERATED REMATERIALISATIONS, emitted immediately before the insn
   that uses them, exactly as h179 diagnosed.  sched2 reorders NOTHING in
   this block -- the emitted order equals the insn-number order -- so the
   residue is not a scheduler tie-break and `-da' on the two `sll's, which
   h179 proposed as the next step, WOULD HAVE ANSWERED THE WRONG QUESTION.

   WHY the base is rematerialised: it is a single-set pseudo whose source is
   a SYMBOL_REF, it is live across both `jal's of the inner loop, the body
   already saves s0-s7, fp and ra so there is no callee-saved register left,
   and reload re-emits the constant rather than spilling it.  The TARGET's
   base is in $v0 -- CALLER-saved -- so in the target the base pseudo is born
   INSIDE the join block and never crosses a call.

   WHAT THE SWEEP HELD CONSTANT
   ----------------------------
   h179's 14 spellings all vary the TEXT of the address expression.  Every
   one of them holds the base's STORAGE CLASS fixed: a single-set pointer
   local at the function top, hence always a reg_equiv_constant.  h179's own
   diagnosis says "the base is a rematerialised constant in every spelling
   tried" and then treats that as given rather than as the axis.

   I swept that axis.  FIVE WAYS TO MAKE IT NOT A SINGLE-SET INVARIANT,
   all byte-identical to the body below (so: inert, and the 0 is a witness):
     * `tbl' assigned inside the inner loop instead of at the top
     * assigned twice in a row inside the inner loop
     * declared and assigned in a nested block
     * the same with an empty `do { } while (0);' barrier before the store
     * the same with the barrier after the store
   loop.c's `move_movables' hoists the assignment straight back out, and
   `reg_n_sets' is back to 1, so reg_equiv_constant survives all five.

   THE ONE THING THAT MOVED THOSE TWO WORDS -- and it is a partial, not a win:
   SETTING `tbl' IN BOTH ARMS OF THE GRID GATE.

       if (... out of range ...) { e = NULL;   tbl = (u8 *)D_800274DC; }
       else                      { e = f(...); tbl = (u8 *)D_800274DC; }

   Two sets in two different blocks inside the loop defeats BOTH
   `move_movables' (which wants one set) AND reg_equiv_constant, and the base
   becomes a REAL ALLOCATED PSEUDO materialised at the TOP of the join block
   -- which is the target's shape:

       built                            target
    79 lui   $v0, 0x0                   lui   $v0, %hi(D_800274DC)   MATCHES
    80 addiu $a0, $v0, 0                addiu $v0, $v0, %lo(...)     register
    81 sll   $v0, $s1, 2                --                           insertion
    82 sll   $v1, $s4, 5                sll   $v1, $s4, 5
    83 addu  $v1, $v1, $a0              addu  $v1, $v1, $v0          register
    -- --                               sll   $v0, $s1, 2            deletion

   Fault (A) IS FIXED: row 79 now matches and the `lui' is first.  It costs
   4 rows elsewhere -- `e' is pushed out of $a0 into $a1 (rows 72, 78, 85)
   and a `move a1,zero' fills a nop slot the target leaves empty (rows 60-62)
   -- so the total is 10, worse than 7.  KEPT THE 7-ROW BODY.  But this is
   the first change in this park's history that moved either of those two
   words, and it names the mechanism.

   WHAT IS LEFT IS ONE QUESTION, AND IT IS NOT A SOURCE-TEXT QUESTION.
   The target needs BOTH of these at once:
     (i) the base materialised inside the join block in a caller-saved
         register, which needs a pseudo that is not a single-set loop
         invariant; and
    (ii) the sum grouped `(base + j*0x20) + i*4' with `i * 4' expanded LAST.
   They are in tension and I measured the tension from both ends:
     * SYMBOL INLINE gives (i) but not (ii).  fold-const.c's `split_tree'
       (line 1028: `if (TREE_CONSTANT (TREE_OPERAND (in, 1)))') classifies an
       ADDR_EXPR as the CONSTANT part of a PLUS and fold's `associate:' branch
       rebuilds the sum with it LAST, giving `(j*0x20 + i*4) + base'.
       Re-measured today: 9 aligned rows, NOT the 6 the old header recorded.
       THAT 6 IS ALSO STALE.
     * SEALING the subexpression behind a non-PLUS operator defeats
       split_tree but hands the sealed term to loop.c, which strength-reduces
       it.  `((s32)D_800274DC | (j * 0x20)) + i * 4' -- valid here, because
       D_800274DC's low 5 bits are 0x1C and `j * 0x20' has none -- is 110
       WORDS / 46 rows, with a seventh giv.  A semantic device, measured only
       as a diagnostic, and it says the seal is not the way.

   AND (ii) IS NOT REACHABLE FROM THE SOURCE AT ALL.  Measured twice, with a
   bit-level witness each time:
     * with the base a reg_equiv_constant, NINE spellings of the outer sum
       emit BYTE-IDENTICAL assembly: `i*4 + (j*0x20 + (s32)tbl)',
       `(s32)tbl + j*0x20 + i*4', `((s32)tbl + j*0x20) + i*4',
       `tbl + j*0x20 + i*4', `(tbl + j*0x20) + i*4',
       `((u8 **)(tbl + j*0x20))[i]', `j*0x20 + (s32)tbl + i*4',
       `((u8 **)((s32)tbl + j*0x20))[i]',
       `(u8 *)((s32)tbl + j*0x20) + i*4'.
     * with the base a REAL PSEUDO (the two-sets shape above), SIX spellings
       of the outer sum emit BYTE-IDENTICAL assembly.
   So the operand order of a three-term all-variable sum is canonicalised
   before anything the tools can see, and h179's FREE verdict on that axis is
   CORRECT and now has a witness.  I did NOT establish which pass does the
   canonicalising: expr.c's `both_summands' (line 6082) only swaps a term
   that is a PLUS with a CONSTANT second operand, which does not apply, and
   fold's commutative swap moves only INTEGER_CST.  NAMING THAT PASS IS THE
   NEXT STEP, and it decides whether (ii) is reachable at all.

   NEGATIVES WORTH NOT REPEATING (measured 2026-11-26):
     * devsweep.py, 2 rounds, 11 statements x 11 names = 264 candidates per
       round, both device forms: NO WRAPPER HELPS.  h179 ran NO device sweep
       on this body; now one has been run and it is clean.
     * multiply vs shift: `i << 2' for `i * 4' is BYTE-IDENTICAL (free).
       `j << 5' for `j * 0x20' is 110 WORDS / 72 rows UNLESS it is paired with
       `i << 2', in which case the pair is byte-identical to the baseline.
       Do not reach for shift spellings here.
     * `tbl' as `u32' or `s32' instead of `u8 *', and `u8 **tp': all
       byte-identical.
     * `n = i * 4;' as its own statement before the store: byte-identical.
       `n = j * 0x20 + (s32)tbl;' as its own statement: 110 words / 72 rows.
     * the wrong grouping `(s32)tbl + (j * 0x20 + i * 4)' reads 6 aligned
       rows, FEWER than the kept body's 7 -- but that is difflib alignment
       luck on the same seven instructions, not progress.  Do not chase it.

   SHAPE FACTS -- all four needed, all four still reproduce (h179's, not
   re-swept by me; do not undo):
     * `u8 *m = (u8 *)D_8008333C;' AT THE FUNCTION TOP, not inside the inner
       loop.  Inside the inner loop: 22 differing.
       `((s16 *)D_8008333C)[0xA]' / `[0xB]' inline is 108 words / 56.
     * THE GRID GATE IS ONE `||' CHAIN, NOT AN `&&' WITH THE ARMS SWAPPED.
       The `||' puts the e = NULL block FIRST, where the target has it.
     * `ix++' GOES IN THE INNER `for' INCREMENT, not the body: 2 rows.
     * `row' MUST BE INITIALISED IN THE OUTER `for' COMMA INIT: 2 rows.

   TYPES:
     * the two loop counters must be `u32': the loop tests are `sltiu', and
       `s32' gives `slti' (3 rows).
     * `x' AND `y' ARE `s16'.  An earlier version of this header said `u16';
       that was wrong.  `u16' and `s16' both give 109/109 and the SAME
       residue, so the parameter signedness is NOT MEASURABLE from this body.
       What decides it is THE CALLER: func_s56_8002401C, the only one, sign
       extends both arguments at every call site (`sll 16'/`sra 16'); a `u16'
       parameter would be an `andi 0xFFFF' there.  LAND THEM TOGETHER.
     * `z' is `s16'.

   GATE, 2026-11-26: ovlverify over all 19 bodies this unit already defines,
   named explicitly, run on committed csrc/ovl_dng_s56.c and on the working
   copy -- rows == names on both, the changed-row set is EMPTY, and all 19
   read 0 differing.  func_s56_8002401C, this unit's other park, was NOT
   touched and is still an INCLUDE_ASM stub in the copy.  relocheck NOT RUN
   (it needs a build).

   DECLARATIONS
   s16 func_800BCA68(u16, u16);
   u8 *func_8009B4B0(u8 *, u16, u16);
   u8 *func_s56_80025D30(s32, s32, s16);
   extern u8 *D_800E3D7C;
   extern u8 *D_s56_8002732C;
   extern u8 *D_800274DC[][8];
   extern u16 D_800273CC[];
   extern u8 D_8002744C;
   extern u8 D_8002744D;
   extern u32 D_8008333C[];
   END DECLARATIONS
*/
void func_s56_80025AD8(s16 x, s16 y)
{
    u8 *m = (u8 *)D_8008333C;
    u8 *tbl = (u8 *)D_800274DC;
    u8 *e;
    u8 *o;
    u16 *row;
    s16 ix;
    s16 z;
    u32 i;
    u32 j;

    D_8002744C = x;
    D_8002744D = y;
    z = y - 3;
    for (j = 0, row = D_800273CC; j < 7; j++)
    {
        ix = x - 3;
        for (i = 0; i < 7; i++, ix++)
        {
            row[i] = -func_800BCA68((u16)(ix * 0x40), (u16)(z * 0x40));
            o = func_8009B4B0(D_800E3D7C, (u16)ix, (u16)z);
            if (o != NULL && o != D_s56_8002732C)
            {
                *(u32 *)(o + 0x14) |= 0x100000;
            }
            if (ix < 0 || ix >= (1 << *(s16 *)(m + 0x14)) || z < 0 ||
                z >= (1 << *(s16 *)(m + 0x16)))
            {
                e = NULL;
            }
            else
            {
                e = func_s56_80025D30((u16)(ix * 0x40 + 0x20),
                                      (u16)(z * 0x40 + 0x20), -0x400);
            }
            *(u8 **)(i * 4 + (j * 0x20 + (s32)tbl)) = e;
        }
        row += 8;
        z++;
    }
}
