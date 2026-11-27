/* func_lo16_8001CBD4 -- ovl_dng_lo16, 70 target words.

   MATCHED by agent h330, batch 37, 2026-11-26.  70 words, 0 aligned
   differences, 0 differing under ovlverify, and the differential unit gate
   over all 58 landed bodies of ovl_dng_lo16 reports 0 changed rows.
   DELETE THIS PARK WHEN THE BODY LANDS.  It needs NO declaration change and
   NOT the `u8 unk_02' -> `s8' widening another park wants: all 58 baseline
   rows are already 0 without it.

   THREE SOURCE CHANGES FROM THE PARKED 70w/13 BODY.  Priced one at a time
   from the FINISHED body -- each row below is the finished body with that one
   change reverted, and every figure is measured, not predicted (four of my
   own nine predictions were wrong before I ran them):

     finished body                                            70w /  0
     `(ny << D_80083350)` in the gate, no `sh` local           69w / 15
     `dx[d]`/`dy[d]`, no `i` local                             70w /  4
     `i = d;` moved BELOW `dx = D_8006CCD8;`                   70w /  4
     `s16 i` instead of `s32 i`                                70w /  4
     `dy` bare (`D_8006CCE8[i]`) at both sites                 70w /  6
     the loop reading `sh` instead of `D_80083350`             69w / 13
     `dx` bare (`D_8006CCD8[i]`) at both sites                 70w /  0  <<<
     `s16 sh` instead of `s32 sh`                              70w /  0  <<<

   The last two ALSO MATCH, so `dx' as a pointer local and the WIDTH of `sh'
   are NOT MEASURABLE -- three spellings reach 0 and nothing in the words says
   which the author wrote.  `dy' as a local is load-bearing (70w/6) even
   though `dx' is not, which is the asymmetry to distrust in this header: the
   two tables are not interchangeable because `dx' is read first.

   EVERY PRIOR HEADER'S CENTRAL CLAIM IS RETRACTED, AND ITS PROOF STANDS.
   h172/h181/h197 measured 24 declaration orders, 6 direction-index locals, 3
   parameter types, 6 loop shapes and the full 2x2 table-locals square.  All
   of those tables are correct.  All of them held the same thing constant:
   WHAT ELSE IS LIVE IN THE ENTRY BLOCK.  Not one row of the three headers
   changes the number of quantities competing there, which is the only axis
   that moves this residue.

     1. "Every differing row is a REGISTER NAME.  Nothing is moved."  FALSE.
   `aligndiff -v` on the parked body prints a `-`/`+` PAIR: the target's
   `lui $t0, %hi(D_80083350)` is at word 2 and the candidate's at word 18.
   Eleven of the thirteen rows are register names; the other two are that one
   instruction's POSITION, and the eleven are its CONSEQUENCE.  The park's own
   13 counted the pair and its prose denied it -- read `-v`, not the summary.

     2. "This is a combine-stripping residue, so it is not a permuter job
   either; a `-da` `.combine`/`.loop` pair is the only thing that would say
   what the original's `d` reference looked like."  FALSE, and the dump that
   settles it is `.lreg`.  Nothing is stripped.  `.lreg` on the 69w
   dxloc+dyloc body carries the hoisted copy as a real insn:

       (insn 212 (set (reg:SI 128) (reg:SI 92)) (REG_DEAD (reg:SI 92)
                 (REG_EQUAL (sign_extend:SI (reg/v:HI 84)))))

   loop.c DID hoist `(s16)d` and cse2 DID rewrite it as a copy.  It assembles
   to nothing because `;; Register dispositions` says `128 in 8` and
   `92 in 8`: a no-op move.  h197's "the hoisted copy is COALESCED" was the
   right half; the conclusion drawn from it -- that the lever is something
   about `d` -- was not, and it is what sent three agents through the
   direction index, the parameter type and the loop shape.

   WHY 92 AND 128 SHARE $t0, read off `.greg` instead of inferred:

       ;; 12 regs to allocate: 90 84 113 152 128 92 107 87 86 146 82 80
       ;; 92 conflicts:  80 82 84 86 87 90 92 107 113 2 3 4 5 6 7 29
       ;; 128 conflicts: 80 82 84 86 87 90 107 113 128 146 152 2 3 4 29

   92 (the entry block's `(s16)d`) and 128 (the hoist) do NOT conflict -- 92
   dies in the copy -- and 92 is allocated immediately after 128.  128 is
   excluded from 3,5,6,7 and takes 8.  92 is excluded from 2..7, the scan
   walks up from 0, reaches 8, finds it FREE, and stops.  THE COPY DIES
   BECAUSE $t0 WAS STILL FREE FOR ITS SOURCE.  Nothing about `d` can change
   that; only another quantity standing in $t0 can.

   AND THE TARGET SHOWS WHICH QUANTITY.  `lui $t0, %hi(D_80083350)` at word 2,
   with its `%lo` folded into `lh $v1, %lo(D_80083350)($t0)` at word 21, is a
   pseudo live across NINETEEN words of the entry block.  Over that span
   $v0,$v1,$a0..$a3,$t1..$t5 are all busy, so local-alloc has exactly one
   register for it -- $t0 -- and $t0 is then a hard conflict for every global
   allocno spanning it.  Entry-d (92) is pushed to $t1, `dy` to $t2, `dx` to
   $t3, the cell-base copy (146) drops into the $t1 entry-d vacates, and the
   hoisted-d copy keeps $t0 and SURVIVES.  ONE QUANTITY MOVES ALL ELEVEN
   REGISTER ROWS AND SUPPLIES THE MISSING WORD.

   HOW TO GET IT: READ THE SHIFT INTO A LOCAL IN THE FIRST STATEMENT AND LEAVE
   THE LOOP READING THE GLOBAL.  `sh = D_80083350;` first puts
   `(high D_80083350)` first in RTL, where sched1's tie-break leaves it, so
   the pseudo spans the block instead of sitting one insn above its own load.
   The loop's separate `(ny << D_80083350)` is still a loop-invariant load for
   loop.c to hoist, and cse2 still rewrites it as the copy at word 36 -- the
   preheader is the gate's fall-through, so it is the same cse block.  Writing
   the loop as `(ny << sh)` collapses that copy and costs the word: 69w / 13.
   That pairing is the whole trick: ONE LOCAL FOR THE EARLY READ, THE GLOBAL
   FOR THE LATE ONE.

   AND THE LAST FOUR ROWS ARE EXPAND ORDER, NOT SCHEDULING.  With `sh` the
   body is 70w / 4, and the four are the `sll`/`sra` of `(s16)d` at words 5-6
   against the target's 3-4: it sits AFTER `dx`'s `la` instead of before it.
   With `dx` a pointer local, expanding `dx[d]`'s address emits nothing for
   the base -- it is already a register -- and the `la` was emitted by the
   `dx = D_8006CCD8;` statement ABOVE, so the extension can never precede it.
   `s32 i = d;` as its own statement ABOVE `dx = ...` emits the extension
   there and costs NO instruction, because the extension was always two words
   and always one pseudo (92).  Below `dx = ...` it is 70w/4 again, so this is
   a statement-ORDER row, not a new-local row.

   OTHER LOAD-BEARING FACTS, each with the figure that says so:
   * the `(u16)` casts on both table reads give the `lhu`; the project
     declares both tables `extern s16 ...[]' in twenty units and the cast is
     how you get `lhu` from that.
   * `s16 nx, ny` give the `sll 16`/`sra 16` pair before each shift.
   * `s16 d` is right: `s32 d` loses four words (h181's table, still valid).
   * nothing in this unit calls func_lo16_8001CBD4 -- no `jal` to it in any
     listing under asm/nonmatchings/ovl_dng_lo16 -- so the prototype is
     uncontested.

   DECLARATIONS
   extern s16 D_80083350;
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   typedef struct UnkDungeonCell
   {
       u16 unk_00;
       u16 unk_02;
       u16 unk_04;
   } UnkDungeonCell;
   extern UnkDungeonCell D_800EA000_s[] __asm__("D_800EA000");
   END DECLARATIONS
*/
s16 func_lo16_8001CBD4(s16 x, s16 y, s16 d)
{

    s32 sh;
    s32 i;
    s16 *dx;
    s16 *dy;
    s16 nx;
    s16 ny;
    s32 k;

    sh = D_80083350;
    i = d;
    dx = D_8006CCD8;
    nx = x + (u16)dx[i];
    dy = D_8006CCE8;
    ny = y + (u16)dy[i];
    if (D_800EA000_s[(ny << sh) + nx].unk_04 != 0)
    {
        for (k = 2; k < 7; k += 4)
        {
            nx = x + (u16)dx[(d + k) & 6];
            ny = y + (u16)dy[(d + k) & 6];
            if (D_800EA000_s[(ny << D_80083350) + nx].unk_04 == 0)
            {
                return (d + k) & 6;
            }
        }
    }
    return d;
}
