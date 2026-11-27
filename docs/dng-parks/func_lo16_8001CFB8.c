/* func_lo16_8001CFB8 -- ovl_dng_lo16, 79 target words.

   LANDED.  79 candidate words, 0 ALIGNED differences, 0 differing under
   ovlverify, in the REAL UNIT (not only a onefunc standalone), with all 63
   defined bodies of ovl_dng_lo16 re-verified at 0 afterwards.  relcand ok
   (3 data symbols, 3 calls).  Closed by agent-h335, batch 38, 2026-11-27,
   from the 82-word / 31-row parked body.

   THE THREE SURPLUS WORDS AND WHAT REMOVED EACH, priced ONE AT A TIME FROM
   THE BODY AT 0 (so these are not mid-fight figures):

     the cursor form      SUBSCRIPT the arrays off the counter, do not walk
                          pointers.  Reverting to `s = D_800E3648_s; ... s++'
                          and `t = D_800E39C8; ... t++' is 84 words / 33 rows,
                          i.e. the pointer-walk form costs FIVE words here.
     the counter position `i++' is the LAST statement of the loop, not the
                          first.  Moving it back above the gate is 83 words /
                          14 rows -- FOUR words.
     the two call results BOTH func_800A6DA4 calls happen before EITHER store.
                          One local with `t->unk_06' stored between the calls
                          is 76 words / 39 rows -- it is three words SHORT,
                          because it leaves three independent insns free to
                          fill the three load-delay slots the target leaves as
                          `nop' (8001CFFC, 8001D044, 8001D080).

   THE MECHANISM, read out of `-da' `.loop' and checked against loop.c in
   scratch/gcc-src/cdk-gcc-b18.  The park's diagnosis (two DEST_ADDR giv
   cursors costing 1 and 2 words asymmetrically) was exactly right, and so was
   its closing instruction to make the givs NOT EXIST rather than price them
   out.  The arithmetic that says they cannot be priced out, stated exactly:

       a DEST_ADDR giv on `(plus (reg biv) (const_int K))' gets
       `benefit = rtx_cost (addr, SET) = 2'                     loop.c:4462
       combine_givs sums benefit and lifetime over the group    loop.c:5846
       strength_reduce then does `benefit -= add_cost * bl->biv_count'
       with `add_cost = rtx_cost (PLUS reg reg) = 2'            loop.c:3963
       and ignores the giv iff `lifetime * threshold * benefit < insn_count'
       with `threshold = (loop_has_call ? 1 : 2) * (3 + n_non_fixed_regs)'
                                                                loop.c:3359/3996

   So for a group of k DEST_ADDR givs off a class with b bivs the final
   benefit is exactly `2k - 2b', and since threshold is tens while insn_count
   is 41, the giv is reduced for ANY positive benefit.  k=1,b=1 gives 0 and is
   ignored -- that is the "not worth while, 0 vs 41" line in the dump.  t has
   three field MEMs (6,7,8) and one increment, so 6-2=4: reduction is FORCED.
   NO store order, no cursor bias and no reference count reaches it, which is
   what the park's store-order closure already said from the other side.

   WHY THE SUBSCRIPT FORM ESCAPES IT, and this is the transferable part:
   subscripting makes the array base a loop-invariant REGISTER, so the field
   MEMs' add_val is `(plus (reg 104) (const_int K))' rather than a CONST_INT.
   `general_induction_var' then records NO DEST_ADDR giv for them at all (the
   dump lists dest-address givs only for the pointer-walk class), and the one
   giv that does form is the `&arr[i]' address itself, mult 4/24 add (reg),
   which reduces to a cursor at BASE+0 -- the target's.  `express_from'
   (loop.c:5720) also refuses a non-CONST_INT add_val, so such givs cannot
   combine into a biased cursor even when several form.

   WHY THE COUNTER'S POSITION IS WORTH FOUR WORDS: loop.c inserts a reduced
   giv's increment immediately after the biv's increment insn.  With `i++'
   first, each cursor's increment lands at the TOP of the loop, so the user
   variable needs its own `move' copy of the giv before the giv advances
   (`move $16,$3' / `addu $3,$3,4' in the 83-word cell).  With `i++' last, the
   increments land in the latch where the target has them and no copy exists.

   MEASURED AND FREE -- BYTE-IDENTICAL, so it is NOT the reason this lands:
   whether the subscript is written inline at every site
   (`D_800E39C8[i].unk_06 = ...') or hoisted into pointer locals assigned from
   `&D_800E3648_s[i]' / `&D_800E39C8[i]' at the top of the loop.  Both are
   79 words / 0 rows and `tools/cdkgcc -S' emits the same text for both.  The
   body below uses the inline form because that is this table's idiom in the
   resident overlay (csrc/ovl_dungeon_800B45E0.c:747 and :1103 both record it).

   MEASURED AND LOAD-BEARING AT THE RIGHT WORD COUNT: one call-result local
   with the stores reordered (`unk_07' stored between the calls, `unk_06'
   after) is 79 words / 11 rows.  So the SECOND local is what matters, not the
   store order: the target holds the first result in $s0 across the second
   call (`andi $s0, $v0, 0xFFFF' at 8001D06C, used at 8001D084), which is the
   sixth callee-saved save the parked body did not have.  The parked body
   saves five registers plus $ra; the target saves six.

   RETRACTIONS FROM THE PARKED PASS, with their proofs left standing:
   - "the cheapest untried cell is to subscript ONE cursor and leave the other
     a pointer walk, and it should be 80 words".  Measured: s subscripted with
     t walked is 79 words / 45 rows, t subscripted with s walked is 82 / 33.
     Neither is the answer and the first one's word count is a coincidence --
     its three cursor-housekeeping insns fill the target's three nops.
   - "the `i * 24' intermediate products are the remaining word".  They are
     not: with `i++' in the latch the intermediate givs cost nothing (K1 and
     K2 above are both 76 words), and the remaining word was the second
     call-result local.
   - the park's "NOT ESTABLISHED: what insn 132 is" is answered: it is
     `s->unk_00 = 0x13', the offset-0 store.  loop.c:4467 refuses a DEST_ADDR
     giv with mult 1 add 0, so an offset-0 MEM is a bare biv use, which is why
     biv 81 was ineliminable while biv 82 went.  It is moot now.

   UNCHANGED AND STILL TRUE from the parked pass: `s32 r = f() & 0xFFFF' keeps
   the `andi' (free here, load-bearing in func_lo16_8001D328); the
   product-first form of `n'; and the RETRACTED mixed-width suspicion -- the
   target's `lbu $v1, 0x0($s3)' / `lbu $v1, 0x2($s3)' beside `lhu' at 0x4/0x6
   is `s16 *p' with combine narrowing the load behind a byte store, NOT a
   mixed-width struct parameter.

   DECLARATIONS
   extern u32 D_800E296C;
   typedef struct UnkDungeonSlot
   {
       u8 unk_00;
       u8 unk_01;
       u8 unk_02;
       u8 unk_03;
   } UnkDungeonSlot;
   extern UnkDungeonSlot D_800E3648_s[] __asm__("D_800E3648");
   typedef struct UnkDungeonSpotB
   {
       u8 pad_00[0x6];
       u8 unk_06;
       u8 unk_07;
       s32 unk_08;
       void *unk_0C;
       s16 unk_10;
       s16 unk_12;
       u16 unk_14;
       u8 pad_16[0x2];
   } UnkDungeonSpotB;
   extern UnkDungeonSpotB D_800E39C8[];
   s32 func_800A6DA4(u32, u32);
   u16 func_800A6D30();
   END DECLARATIONS

   UnkDungeonSpotB is the unit's own copy (`void *unk_0C'), not the park's
   earlier `UnkNode *' one -- the field is unused here and the figures are the
   same either way.  `UnkDungeonSlot.unk_02' stays `u8'; nothing in this body
   wants it widened.
*/
void func_lo16_8001CFB8(s16 *p)
{
    s32 i;
    s16 n;
    s32 r;
    s32 r2;

    if ((D_800E296C & 0x10000000) != 0)
    {
        return;
    }
    n = (((u16)p[3] * (u16)p[2]) >> 2) + (func_800A6D30() & 7);
    if (n >= 0x1D)
    {
        n = 0x1C;
    }
    i = 0;
    do
    {
        if (D_800E3648_s[i].unk_01 == 0)
        {
            r = func_800A6DA4(0, (u16)((u16)p[2] - 1)) & 0xFFFF;
            r2 = func_800A6DA4(0, (u16)((u16)p[3] - 1)) & 0xFFFF;
            D_800E39C8[i].unk_06 = p[0] + r;
            D_800E39C8[i].unk_07 = p[1] + r2;
            D_800E3648_s[i].unk_00 = 0x13;
            D_800E3648_s[i].unk_01 = 0x15;
            D_800E3648_s[i].unk_03 = 0xC0;
            D_800E3648_s[i].unk_02 = n;
            D_800E39C8[i].unk_08 = 0;
            return;
        }
        i++;
    } while (i < 0x20);
}
