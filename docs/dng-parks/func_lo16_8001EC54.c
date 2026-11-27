/* func_lo16_8001EC54 -- ovl_dng_lo16, 174 target words.

   BODY BELOW: 174 words / 32 ALIGNED differences (the parked figure,
   REPRODUCED by agent-h394, batch 37, 2026-11-26).
   RECOMMENDED BASE INSTEAD: change `u32 cost' to `s32 cost' -- ONE WORD of
   source -- for 176 words / 17 ALIGNED differences.  That is TWO WORDS OVER
   but HALF the residue, and it is on the compiler path the target is
   provably on.  I did not switch the body because words and rows disagree
   and the choice is the dispatcher's.

   THE PARK'S VERDICT ON THE DIVIDE IS RETRACTED.  This park lists
   `s32 cost', `cost / 10' -> "the full SIGNED sequence, 176 words / 17" as
   one of six failures and keeps the `u32' spelling because it matches the
   word count.  THE SIGNED SPELLING IS THE TARGET'S, and the 2 extra words
   are a sign correction, nothing more.  Both halves of that are measured.

   PROOF THAT THE TARGET IS THE SIGNED PATH.  `choose_multiplier (d, n,
   precision, ...)' (expmed.c:2382) is called with `precision = size' only
   from the UNSIGNED TRUNC_DIV path (expmed.c:2908) and with `size - 1' only
   from the SIGNED paths (expmed.c:3068, :3168).  Worked by hand for d = 10,
   n = 32:

       precision 32:  lgup 4, pow 36, pow2 4
                      mlow = 2^36/10        = 6871947673
                      mhigh = (2^36+2^4)/10 = 6871947675
                      reduce once -> 3435973836 / 3435973837, post_shift 3
                      ml = 0xCCCCCCCD, post_shift 3      <- THE CANDIDATE
       precision 31:  pow2 5
                      mhigh = (2^36+2^5)/10 = 6871947676
                      reduce twice -> 1717986919, post_shift 2
                      ml = 0x66666667, post_shift 2      <- THE TARGET

   The target's listing is `lui $v0, 0x6666 / ori $v0, 0x6667 / mult $s2, $v0
   / mfhi $t0 / srl $s5, $t0, 2' at 8001ED6C..8001ED88, i.e. exactly
   0x66666667 with post_shift 2.  SO THE TARGET WAS COMPILED FROM A SIGNED
   `/ 10'.  The `mult' (not `multu') agrees: expmed.c:3068 calls
   `expand_mult_highpart (..., unsignedp = 0)'.

   AND THE TWO EXTRA WORDS ARE EXACTLY THE SIGN CORRECTION.  With
   `s32 cost' the residue's only non-register rows are

       +   75   sra v0,s2,0x1f
       +   77   sra v1,t0,0x2
       X   79   subu s4,v1,v0        against target 77  srl $s5, $t0, 2

   which is expmed.c:3068's `t2 = t1 >> post_shift; t3 = op0 >> (size-1);
   quotient = t2 - t3' -- three words where the target has one.  176 - 174 =
   2.  The target has NO `t3' and NO `subu', and its surviving shift is
   LOGICAL.

   SO THE WHOLE PARK IS NOW ONE QUESTION: why does the sign correction
   survive here and not in the target?  The door is open in this compiler --
   `simplify_shift_const' (combine.c) converts ASHIFTRT to LSHIFTRT when
   `(nonzero_bits (varop, shift_mode) & sign_bit) == 0', and the target's
   dividend is `andi $s2, $v0, 0xFFFF', i.e. PROVABLY 16 BITS.  If combine
   knew that, `sra ...,0x1f' would become `srl' and then fold, and `sra 2'
   would become the target's `srl 2'.  BOTH of the candidate's shifts are
   arithmetic, so combine applied no `nonzero_bits' knowledge at all.

   WHAT I RULED OUT, each a measurement:
       `u32 cost', `b = cost / 10'            174w / 32   (parked, wrong ml)
       `s32 cost', `b = cost / 10'            176w / 17
       `u32 cost', `b = (s32)cost / 10'       176w / 17
       `u32 cost', `cost = (u16)f(...)' and
           `b = (s32)cost / 10'               176w / 17
       `u32 cost', `b = (s32)(u16)cost / 10'  175w / 35
       a DEDICATED SINGLE-SET `s32 c':
           `c = f(...) & 0xFFFF; cost = c;
            b = c / 10;'                      176w / 17
   THE LAST ONE MATTERS: it kills the obvious hypothesis.  `cost' is set in
   three arms, so I expected `reg_nonzero_bits' to be polluted -- but
   combine.c ORs `nonzero_bits' over every set (set_nonzero_bits_and_sign_copies),
   and giving the dividend its own single set with the `& 0xFFFF' as its only
   defining insn STILL emits `sra v0,s2,0x1f'.  So the multi-set reading is
   wrong and the reason combine does not see the clear sign bit is still
   OPEN.  That is the one thing to chase, and it is a combine.c question, not
   a spelling sweep.

   WHAT THIS SWEEP HELD CONSTANT: that the dividend's spelling is what tells
   combine the sign bit is clear.  Six dividend spellings and a dedicated
   single-set local all failed, which is evidence that it is NOT the
   dividend.  Next: read whether `nonzero_sign_valid' is live when these
   insns are visited, and whether `reg_nonzero_bits' is set at all for this
   pseudo (a one-line patched dump, or `-da' on `.combine').

   PAIRED WITH THE PARK'S SECOND FAULT, which the 176-word spellings
   reintroduce: `s32 cost' PLUS `unk_07 = 0' before `unk_04 = func_800BCA68(...)'
   measures 175 words / 19 -- one word nearer, two rows worse, and the
   `sb zero,7(s0)' then lands where the target has a `nop'.  So the store
   order is NOT a free pairing partner for the signed divide; keep
   `unk_04' first as the body below has it.

   STILL UNEXPLAINED AND NOT MINE: 7 of the signed spelling's 17 rows are the
   `$s4'/`$s5' exchange on `a' and `kind' (rows 73, 86, 87, 93, 94, 136,
   137).  That is a separate allocation question and it is PRESENT IN BOTH
   spellings, so it is not downstream of the divide.  It is the next thing
   after the correction.

   EVERYTHING ELSE IS SETTLED AND AGREES (unchanged from the parked pass):
   - this compiler promotes `u16' UNSIGNED, not value-preserving, so
     `u16 x; x / 10' is a `multu' -- the usual ANSI reasoning about where a
     division's signedness comes from does not apply in this tree.  Same
     thing in func_lo16_8001EAA4's `(x & 0x3000) / 0x1000'.
   - the budget band is an if/else-if chain and `D_8008146C * 200' comes out
     as the target's `sll 1'/`addu'/`sll 3'/`addu'/`sll 3' by itself.
   - the +/- jitter is a two-arm `if/else' on `(rand() & 1) != 0', with the
     shared `addu $a0, $zero, $zero' in the gate's own delay slot, and
     `n / 2' as a SIGNED divide by two, so `n' is `s32'.
   - `slot = (s16)func_800A71F4()' -- the cast is the `sll 16'/`sra 16'.
   - the spot scan is `for (j = 0; j < 0x40; j++) { if (...) break; }' and
     then `if (j == 0x40)'.
   - UnkDungeonSpotA needs `u8 unk_07' and `u32 unk_08' carved out of its
     `pad_06[0x6]'; layout unchanged, so func_lo16_8001D328 re-verifies at 0.
   - THIS BODY ADDRESSES A CONSTANT BASE: `*(s32 *)0x80012090', same as
     func_lo16_8001E660 and func_lo16_8001784C in this unit.

   PARK ROT: parksplice dropped 5 declarations the unit already has.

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
    u32 cost;
    s32 a;
    s32 b;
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
