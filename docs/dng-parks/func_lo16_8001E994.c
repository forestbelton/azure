/* func_lo16_8001E994 -- ovl_dng_lo16, 68 target words.
   PARKED by agent h172, batch 35, 2026-11-25.  REWORKED 2026-11-30 (agent lo16a).

   BEST NOW: 68 candidate words (WORD-EXACT), 10 ALIGNED differences.
   The live body carries ONE device, devsweep's duplicated arm `if (i)' around
   the `k = ...' statement, worth 3 rows (13 -> 10).  ITS GATE IS CLEAN: `i' is
   the outer loop variable, assigned in the `for' init on every path that
   reaches the statement, so this is not the undefined-behaviour class the
   brief warns about.  WITHOUT the device the body is 68w / 13 rows -- delete
   the `if (i) { ... } else { ... }' and keep ONE copy of the `k = ...' line.
   ALL FIVE SWEEPS (ref, dev, stmt, width, part) COME BACK EMPTY ON THIS BODY.
   The park's previous best was 61 words / 46 rows (48 as recorded, 46 on
   re-measure) and it DID NOT COMPILE -- see REPAIR below.

   REPAIR (2026-11-30).  The park reported SKIP in every queue measurement:
   `D_8001F6F8' undeclared.  Cause: a sibling landing (func_lo16_8001EAA4) had
   put `extern u16 D_8001F6F8[];' in the unit at the line AFTER this function's
   INCLUDE_ASM stub, so parksplice correctly dropped the park's own
   `extern s16 D_8001F6F8[];' as park rot ("the unit declares it with a
   different type") and the spliced body then preceded the only declaration.
   Fixed by hoisting that extern into the unit's top declaration block (where
   the house rule puts it) and spelling the park's copy `u16' to match.  The
   type does not change this body's codegen -- it only stores -- but the unit
   is the current truth.

   TWO MEASURED FACTS CARRY MOST OF THE RESIDUE, and the first was the park's
   FAULT 2 with the WRONG MECHANISM attached:

   (1) D_80012090 IS THE CONSTANT ADDRESS `*(s32 *)0x80012090', NOT the
       structs.h symbol.  As the symbol it is loop-hoisted to the function head
       (61w/46); as the constant address it stays in the `(v & 0x40)' arm where
       the target has it (64w/23) -- +3 words and 23 rows for one spelling.
       MECHANISM, read off cdk-gcc-b18: loop.c:814 refuses to move an invariant
       when `(maybe_never || call_passed) && may_trap_p (src)', and
       rtxanal.c's `rtx_addr_can_trap_p' returns 0 for a SYMBOL_REF but falls
       through to 1 for a CONST_INT address.  So the symbol spelling is
       hoistable out of a conditional arm and the constant-address spelling is
       not.  The park's note ("loop.c will not move it because the insn is not
       executed on every iteration") is only true for the constant address.
       This is the same verdict func_lo16_8001784C, func_lo16_80018E80 and
       func_lo16_8001E660 record for this symbol in this unit.
       THIS BODY THEREFORE ADDRESSES A CONSTANT BASE: keep the `extern s32
       D_80012090' breadcrumb in structs.h; 0x80012090 is that symbol.
   (2) That one change ALSO fixed the park's unexplained store-address shape:
       with the head load gone, loop.c strength-reduces `D_8001F6F8[i] = acc'
       into the target's `sh $t0, 0x0($t3)' / `addiu $t3, $t3, 0x2' cursor and
       recomputes `lui/addiu/sll/addu' for the post-loop store, with no change
       to the source.  There was never a separate fault there.

   FAULT 1 (the park's, 4 words) IS CLOSED by giving the SECOND read its own
   outer-loop POINTER CURSOR.  The target reads the entry halfword twice, the
   second through `$t2', a preheader copy of the record cursor `$a3'.  cse1
   folds the second read away whenever both reads' bases have the same VALUE
   NUMBER, and that is unavoidable while both are spelled `D_80073414[i]':
   measured negative for EVERY gate shape (two `continue's, one `&&'/`||'
   gate, `goto'/label, do-while(0) -- all 61w/26).  cse.c's
   `cse_end_of_basic_block' skip-blocks arm takes the `(v & 0x40)' branch
   AROUND the D_80012090 block, so the gated block is in the SAME extended
   basic block as the first read and no gate shape cuts it.
   What works is a base cse1 CANNOT value-number: a pointer advanced in the
   outer loop.

     `s = &D_80073414[1]' before the loop, `s++' after the store, second read
     `*(u16 *)(s->unk_0C + j * 0x14)'                      68w / 13  <- kept

   And the asymmetry that makes it legal: the FIRST read's base must stay a
   `D_80073414[i]' recomputation, because a pointer that is invariant in the
   inner loop lets loop.c hoist `lw 0xC(p)' and the `lbu 0x2' count load out
   of the inner loop (measured: first read via the cursor, second via the
   array, is 69w/40 -- the count becomes a preheader `move' and the first
   read's address gets strength-reduced).  The SECOND read is immune to that
   hoist although its base IS inner-invariant, because it sits in the gated
   arm: `maybe_never' plus `may_trap_p' on a register-based address.

   SPELLINGS MEASURED (candidate words / aligned rows), all on top of (1):
     second read via `D_80073414[i]', any gate shape               61 / 26
     ... via `s = &D_80073414[i]' assigned in the outer body       61 / 26
         (cse1 keeps both reads; loop.c reduces s's giv to the
          same register as the array's and cse2 folds them -- the
          .loop dump says "giv at 32 reduced to (reg 185)")
     ... same + a dead `s = D_80073414' after the loop             61 / 26
         (this DOES make the giv non-replaceable in the .loop dump
          and still does not keep the read)
     ... same + `s++; s--;' in the outer body                      69 / 25
         (gives s its own reduced giv: `li t3,20' + `addiu t3,t3,20')
     ... same + `if (acc) { s = &D_80073414[i]; }'                 67 / 31
     ... same + a duplicated arm on `i'                            72 / 25
     ... first read via s, second via the array (V7)               68 / 34
     ... `volatile' on the second read's halfword (park's body)     64 / 23
     ... `volatile' on the second read's POINTER load              67 / 23
     ... outer cursor, `s++' in the for-increment                   68 / 18
     ... outer cursor, `s = &D_80073414[1]' AFTER `acc = 0'         68 / 17
     ... outer cursor, `s = &D_80073414[1]' BEFORE `acc = 0'        68 / 13
     ... that + devsweep's `if (i)' duplicated arm on `k = ...'       68 / 10  <- kept
     ... that + a second biv `m' with `s = &D_80073414[m]' inside
         the inner loop / the outer body / the gated block      70/15, 69/16, 70/15
     ... declaration order: all 7 positions of `s32 acc'              68 / 10 (no effect)
     ... outer cursor, `s++' before the store instead of after      68 / 17
     ... outer cursor initialised as `s = D_80073414' + `s++' at
         the top of the outer body                                 67 / 18
     ... `i = 1; s = &D_80073414[i];' before a bare `for (;;)'      69 / 18

   WHAT IS LEFT -- 13 rows, ONE mechanism, and it is a ROLE SWAP, not a word
   count.  The target's record pointer `$a3' is loop.c's own reduced giv
   (`lui' / `addiu %lo' / `addiu $a3, $v0, 0x14' in the outer preheader, insns
   6-8) and `$t2' is a ONE-WORD COPY of it emitted in the INNER PREHEADER
   (insn 14).  This body has it the other way round: the explicit cursor is
   primary (`lui' / `addiu $t1, $v0, 0x14' at insns 0-1, with %lo folded into
   the +0x14, and `addiu $t1, $t1, 0x14' at insn 56) and the giv's init is the
   copy (`move $a3, $t1' at insn 8).  Same five words, different places, and
   the four register rows at insns 30/58/59/64 are derivative of it.
   THE TESTABLE CLAIM: the target's copy is loop.c:4199's "not replaceable;
   emit an insn to set the original giv reg from the reduced register", for a
   second `&D_80073414[i]' giv whose insn sits in the INNER PREHEADER -- i.e.
   written INSIDE the inner loop and hoisted there by move_movables, which is
   also why it is not_every_iteration and its last use is in another basic
   block (record_giv's two replaceable tests).  The blocker is cse1: written
   inside the inner loop it is value-numbered against the first read.  So the
   next axis is a spelling that is `&D_80073414[i]' to loop.c and a DIFFERENT
   VALUE to cse1 -- e.g. a second outer biv (`for (i = 1, m = 1; i < 0x13;
   i++, m++)' with `s = &D_80073414[m]' inside the inner loop), which puts the
   giv in a different iv class at cse1 time and may still combine at
   combine_givs time.  That family is NOT yet measured.

   WHAT THE FUNCTION DOES.  For each of the 0x12 resident descriptors
   D_80073414[1..0x12] it walks that descriptor's +0x0C table (unk_02 entries
   of 0x14 bytes, starting at index 1), and for every entry whose halfword at
   +0 has 0x10 clear and either 0x40 clear or *(s32 *)0x80012090 == 2, it adds
   a weight chosen by `(halfword >> 12) & 3' -- 0x80 for 0, 0x55 for 1, 0x20
   for 2, 1 otherwise -- to a running total that is NEVER RESET between
   descriptors, publishing the total into D_8001F6F8[i] after each descriptor
   and once more at D_8001F6F8[0x13] after the loop (through `i', not the
   literal 0x13: the listing recomputes `lui'/`addiu'/`sll'/`addu' rather
   than folding 0x26 into the %lo).

   STILL LOAD-BEARING, do not simplify:
   * `(s16)' on the AND before the divide.  `((x & 0x3000) / 0x1000)' on an
     `int' is a single `srl'; the `(s16)' cast restores the target's
     `bgez' / `addiu 0xFFF' / `sra 12' bias sequence.  +4 words.
   * the gate as two `continue' statements, not one `&&'/`||' expression.
   * `s32 k' and `s32 a', not narrower.

   DECLARATIONS
   extern u16 D_8001F6F8[];
   END DECLARATIONS

   Unk80073414 (with unk_02 the +0x0C entry count and unk_0C the table
   pointer) comes from include/structs.h.  D_80012090 is NOT referenced by
   name here -- see (1).
*/
void func_lo16_8001E994(void)
{
    Unk80073414 *s;
    s32 i;
    s32 j;
    s32 acc;
    s32 k;
    s32 a;
    u16 v;

    s = &D_80073414[1];
    acc = 0;
    for (i = 1; i < 0x13; i++)
    {
        for (j = 1; j < D_80073414[i].unk_02; j++)
        {
            v = *(u16 *)(D_80073414[i].unk_0C + j * 0x14);
            if ((v & 0x10) != 0)
            {
                continue;
            }
            if ((v & 0x40) != 0)
            {
                if ((*(s32 *)0x80012090) != 2)
                {
                    continue;
                }
            }
            {
                if (i)
                {
                    k = (((s16)(*(u16 *)(s->unk_0C + j * 0x14) & 0x3000)) / 0x1000) & 3;
                }
                else
                {
                    k = (((s16)(*(u16 *)(s->unk_0C + j * 0x14) & 0x3000)) / 0x1000) & 3;
                }
                if (k == 0)
                {
                    a = 0x80;
                }
                else if (k == 1)
                {
                    a = 0x55;
                }
                else if (k == 2)
                {
                    a = 0x20;
                }
                else
                {
                    a = 1;
                }
                acc += a;
            }
        }
        D_8001F6F8[i] = acc;
        s++;
    }
    D_8001F6F8[i] = acc;
}