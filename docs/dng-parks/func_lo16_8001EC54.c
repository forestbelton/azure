/* func_lo16_8001EC54 -- ovl_dng_lo16, 174 target words.

   BODY BELOW: 174 candidate words, 29 ALIGNED differences (27 differing under
   ovlverify), re-measured IN THE REAL UNIT with all 63 of ovl_dng_lo16's
   defined bodies at 0 differing afterwards.  relcand ok (3 data symbols, 11
   calls).  ADVANCED by agent-h335, batch 38, 2026-11-27, from 174/32.

   THE DIVIDE IS NOW BYTE-EXACT AND THE WHOLE REGISTER ALLOCATION IS THE
   TARGET'S.  The change is ONE WORD OF SOURCE: declare `b' as `u8'.  That
   makes the division's destination QImode, combine narrows the quotient, and
   BOTH of the two things the previous pass could not reach happen at once:

       the sign correction (`sra op0,0x1f' + `subu') VANISHES, and
       the post-shift comes out `srl $s5,$t0,2' -- LOGICAL, the target's.

   Emitted: `andi $18,$2,0xffff' / `ori $2,$2,0x6667' / `mult $18,$2' /
   `mfhi $8' / `srl $21,$8,2' against the target's `andi $s2,$v0,0xFFFF' /
   `lui $v0,0x6666' / `ori' / `mult $s2,$v0' / `mfhi $t0' / `srl $s5,$t0,2'.
   Zero rows in the divide.  `-da' `.greg' also gives the target's dispositions
   outright -- `80 in 17  81 in 19  82 in 22  83 in 18  84 in 20  85 in 21',
   i.e. q=$s1, cost=$s2, n=$s3, a=$s4, b=$s5, slot=$s6 -- so the 25-row
   four-register rotation of the parked body is gone too.

   RETRACTED, AND THIS IS THE MAIN RESULT.  The previous pass concluded "THE
   SIGNED SPELLING IS THE TARGET'S and the 2 extra words are a sign
   correction", recommended the 176-word / 17-row `s32 cost' body as the base,
   and left the park as "one combine question: why does combine not see the
   dividend's sign bit clear".  The first half of the proof stands (see below);
   the recommendation and the framing do not.

   THE SIGN CORRECTION CANNOT BE REMOVED BY ANY DIVIDEND SPELLING, so the
   176-word body is NOT two words from the target -- it is unreachable.
   Measured, fifteen spellings, in five-line probes with the unit's own flags
   (`-O2 -G8'):

       (a & 0xFFFF) / 10                       mult/sra31/mfhi/sra2/subu
       (a & 0xFF) / 10                          same
       (a & 0x7FFFFFFF) / 10                    same
       (a >> 16) / 10                           same
       a / 10                                   same
       int c = h16(); c / 10                    same   (h16 returns u16)
       int c = (unsigned short)a; c / 10        same
       int c = *(unsigned short *)p; c / 10     same
       the same three inside a `while'/`for' loop, with and without a
         later use of the dividend                    same
       AND UNDER `tools/psx272gcc' AS WELL AS `tools/cdkgcc'  -- same

   CORROBORATED BY A LANDED BODY AT 0 DIFFERING, which is the part that makes
   this a fact rather than a probe: `func_s61_800246C0'
   (csrc/ovl_dng_s61.c:288) divides `(*(s16 *)(p + 0x48) << 11) / 10' and its
   listing at 80024824..80024838 is `mult $a0,$a2 / sra $a0,$a0,31 / mfhi $t0 /
   sra $v0,$t0,2 / subu $a0,$v0,$a0' -- the full five-insn correction, in a
   body that matches.  Four listings in the tree carry 0x66666667
   (func_s34_80024714, func_s37_800255B4, func_s43_80024ACC, all still parked,
   plus func_s61_800246C0); only this one and s61's are readable as C today.

   THE MECHANISM, WITH ITS WITNESS PAIR.  `simplify_shift_const' only learns
   that a value's sign bit is clear when the DEFINING EXPRESSION has been
   substituted into the shift insn; `nonzero_bits''s `reg_nonzero_bits'
   fallback is never reached for it, because combine does not re-simplify an
   insn it has not successfully combined.  Measured:

       int c = a & 0xFFFF; return (c >> 31) + c;        -> `andi' ALONE (0)
       int c = a & 0xFFFF; int d = a + 7; return d - (c >> 31);  -> 0
       int c = a & 0xFFFF; return (c * 3) - (c >> 31);  -> `sra c,31' SURVIVES

   The first two have `c' used only inside the insn combine is building, so
   the 3-insn combination reaches the `and'/`zero_extend'.  The third has `c'
   used in a different insn, so `can_combine_p' refuses and the shift is never
   looked at again.  A DIVISION ALWAYS PUTS op0 IN TWO INSNS (the
   multiply-high and the `>> 31'), so the third case is the one a division is
   always in.  That is why six dividend spellings and a dedicated single-set
   local all failed, and why no seventh would have worked.

   THE MAGIC-CONSTANT PROOF STILL STANDS AND IS NOW TIGHTER.  I enumerated
   `choose_multiplier (d, 32, precision)' for every d in 2..5000 and
   precision in {32, 31, 30}: `ml = 0x66666667 with post_shift 2' occurs for
   EXACTLY ONE pair, (d=10, precision=31).  precision `size - 1' is used only
   at expmed.c:3068 (signed TRUNC_DIV -- signed highpart, ARITHMETIC
   post-shift, plus the correction) and expmed.c:3168 (FLOOR_DIV -- `multu'
   and two `xor's).  So the target is the signed TRUNC_DIV path with the
   correction removed and the post-shift turned logical, and `u8 b' is what
   does both.

   WHAT IS LEFT -- TWO FAULTS, and all 29 rows are one or the other:

   1. AN 8-BYTE DEAD FRAME TEMP, 26 rows and 0 words.  `addiu $sp,$sp,-72'
      against the target's `-0x40', and every save/restore offset shifted by
      8.  `.frame' reads `vars= 16' where the target's frame arithmetic needs
      `vars= 8' (10 saves = 40, args = 16, buf[2] = 8 -> 64).  Nothing in the
      emitted body references 24($sp)..31($sp); the slot is allocated and
      never used.  It is NOT a spill: `.greg' prints 59 dispositions with no
      negative, and the parked body spills hard reg 8 twice exactly as this
      one does.
      IT IS THE PRICE OF THE NARROWING, measured as one event:
          u8 b = c;                 vars= 0, correction PRESENT
          u8 b = c / 10; one use    vars= 8, correction GONE
          u8 b = c / 10; two uses   vars= 0, correction PRESENT
      i.e. the frame temp appears exactly when the narrowing fires.  In the
      real unit the same pair: `u8 b' with `b = cost' in all three arms is
      `vars= 8' (170 words / 35 rows), and with `b = cost / 10' it is
      `vars= 16' (174 / 29).
      SO THE OPEN QUESTION IS NOW: how does the target get the narrowed
      divide WITHOUT the frame temp?  That is a question about which pass
      allocates the temp (I did not find the `assign_stack_temp' call site;
      the 8-byte size points at DImode, and `smulsi3_highpart' is
      `(truncate:SI (lshiftrt:DI (mult:DI (sign_extend:DI ...))))').  NOT
      ESTABLISHED: the pass.  It is not global-alloc and not reload.

   2. THE `sh' STORE'S POSITION, 3 rows and 0 words.  The target sinks
      `sh $v0, 0x4($s0)' into the DELAY SLOT of `jal func_8009A21C' and makes
      `addiu $a2,$zero,0x800' a real insn; the candidate does the reverse.
      Pre-reorg the target's order is `sb zero,7' / `lbu' / `lbu' /
      `addiu a2' / `sh', with the `sh' last, and ours is `sh' first -- so
      reorg's backward scan picks `addiu $a2' here and the `sh' there.  Both
      stores are `MEM_IN_STRUCT_P' field refs off one base at different
      offsets, so `true_dependence' lets sched transpose them and the emitted
      order is NOT the source's.
      SWAPPING THE SOURCE ORDER IS WORSE, re-measured from this body:
      `unk_07 = 0' before `unk_04 = func_800BCA68(...)' is 173 words / 34 rows
      (the parked pass measured the same change at 175/19 against the 176-word
      body; both say keep `unk_04' first).

   WHAT THIS SWEEP HELD CONSTANT: that the divide's residue is about the
   DIVIDEND.  It is about the DESTINATION'S MODE.  Three dividend-side
   spellings were re-priced from this body and all are worse:
       s16 cost                               185 words / 51
       u16 cost                               178 / 42
       s32 b with `b = (u8)(cost / 10)'       177 / 18  (adds an `andi')
   And three destination widths are IDENTICAL at 174 / 29 -- `u8 b', `s8 b',
   `u16 b', `s16 b', and `u8 b' declared next to `buf' -- so the fact is
   "narrower than int", not a particular width, and the declaration's position
   is free.

   EVERYTHING ELSE IS SETTLED AND AGREES (unchanged from the earlier passes):
   - this compiler promotes `u16' UNSIGNED, so `u16 x; x / 10' is a `multu'
     (re-confirmed: a u16-returning callee divided by 10 gives
     `multu'/`mfhi'/`srl 3');
   - the budget band is an if/else-if chain and `D_8008146C * 200' comes out
     as the target's `sll 1'/`addu'/`sll 3'/`addu'/`sll 3' by itself;
   - the +/- jitter is a two-arm `if/else' on `(rand() & 1) != 0' and `n / 2'
     is a SIGNED divide by two, so `n' is `s32' (the target's
     `srl $a1,$s3,31' / `addu' / `sra $a1,$a1,1' at 8001ECF0 is exactly that);
   - `slot = (s16)func_800A71F4()' -- the cast is the `sll 16'/`sra 16';
   - the spot scan is `for (j = 0; j < 0x40; j++) { if (...) break; }' and
     then `if (j == 0x40)';
   - UnkDungeonSpotA needs `u8 unk_07' and `u32 unk_08' carved out of its
     `pad_06[0x6]'; layout unchanged, so func_lo16_8001D328 re-verifies at 0;
   - this body addresses a constant base, `*(s32 *)0x80012090', the same as
     func_lo16_8001E660 and func_lo16_8001784C in this unit.

   DECLARATIONS
   s16 func_800A4E2C(u8 *, u8 *);
   s16 func_800A71F4(void);
   s16 func_800BCA68(u16, u16);
   u32 func_800A7A38(u8 *);
   extern UnkDungeonSlot D_800E3548_s[] __asm__("D_800E3548");
   END DECLARATIONS
*/
void func_lo16_8001EC54(void)
{
    UnkDungeonSlot *q;
    u8 buf[2];
    s32 n;
    s32 slot;
    s32 cost;
    s32 a;
    u8 b;
    s32 kind;
    s32 j;

    if (*(s32 *)0x80012090 == 2)
    {
        n = D_8008146C * 200;
    }
    else if (D_8008146C < 0xC)
    {
        n = 0x4B;
    }
    else if (D_8008146C < 0x16)
    {
        n = 0xC8;
    }
    else
    {
        n = 0x2BC;
    }
    if ((func_800A6D30() & 1) != 0)
    {
        n += func_800A6DA4(0, (u16)(n / 2)) & 0xFFFF;
    }
    else
    {
        n -= func_800A6DA4(0, (u16)(n / 2)) & 0xFFFF;
    }
    while (n >= 0)
    {
        slot = (s16)func_800A71F4();
        if (slot < 0)
        {
            return;
        }
        if (n >= 0x12D)
        {
            cost = func_800A6DA4(0xA0, 0xF0) & 0xFFFF;
            b = cost / 10;
            a = 1;
            kind = 3;
        }
        else if (n >= 0x97)
        {
            cost = func_800A6DA4(0x50, 0x78) & 0xFFFF;
            b = cost;
            a = 0;
            kind = 2;
        }
        else
        {
            cost = func_800A6DA4(0x10, 0x18) & 0xFFFF;
            b = cost;
            a = 0;
            kind = 1;
        }
        while ((s16)func_800A4E2C(&buf[0], &buf[1]) < 0)
        {
        }
        for (j = 0; j < 0x40; j++)
        {
            if (D_800E3548_s[j].unk_01 != 0 && D_800E36C8[j].unk_00 == buf[0] &&
                D_800E36C8[j].unk_01 == buf[1])
            {
                break;
            }
        }
        if (j == 0x40)
        {
            q = &D_800E3548_s[slot];
            q->unk_00 = kind;
            q->unk_01 = 0xE;
            q->unk_03 = a;
            q->unk_02 = b;
            D_800E36C8[slot].unk_00 = buf[0];
            D_800E36C8[slot].unk_01 = buf[1];
            D_800E36C8[slot].unk_04 = func_800BCA68((buf[0] << 6) | 0x20, (buf[1] << 6) | 0x20);
            D_800E36C8[slot].unk_07 = 0;
            func_8009A21C(buf[0], buf[1], 0x800);
            D_800E36C8[slot].unk_08 = func_800A7A38((u8 *)q);
        }
        n -= cost;
    }
}
