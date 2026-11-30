/* func_lo16_8001D4AC -- ovl_dng_lo16, 75 target words.
   LANDED 75/75, 0 aligned differences, 0 differing (masked), arith=OK
   (raw=20 == relocdump=20).  Measured by agent a336, 2026-11-30, in a real
   unit copy at scratch/azure-dng/agent-a336/ovl_dng_lo16.c.

   SECOND COMPILE.  Kept here rather than closed because the unit's .rodata
   subsegment is still missing from splat/dungeon.bin.yaml, so this body
   cannot be linked yet -- see func_lo16_8001D4AC.NOTES.txt for the yaml
   shape.  aligndiff/ovlverify compare TEXT only and are unaffected by it.

   THE NOTES FILE'S DISPATCH READING WAS WRONG IN ONE PLACE, and it is the
   whole residue of the first compile.  The notes read

       jal   func_800A6D30
       sh    $v0, 0xA($s1)          p[5] = rand()

   but the `sh' is in the jal's DELAY SLOT, so the $v0 it stores is the value
   from BEFORE the call -- the `addiu $v0, $zero, 0x1' three insns earlier,
   which the notes had down as an unexplained dead constant.  The statement is
   `p[5] = 1;' BEFORE the call, and the return value is used for the switch
   only and never stored.  Spelled the notes' way
   (`u16 t = func_800A6D30(); p[5] = t; switch (t & 0xFF)') the body is
   74 words / 4 aligned differences -- one word short, with the prologue
   constant missing and the `sh' displaced out of the delay slot.  Written
   `p[5] = 1;' it is 75/75 at 0.  Nothing else changed between the two.

   THE SWITCH SHAPE, confirmed against jtcheck (13 words = 13 cases + 0 pad,
   bound 13, 6 distinct targets).  minval is 0 because case 0 is real, so
   there is no subtraction and no empty low case to write out.  Case 3 is
   NOT written: the ROM's fourth table entry is the default/epilogue label
   (0x8001D5C0), which is exactly what an absent case inside the 0..0xC range
   emits.  Cases 5..0xC all fall into the one func_lo16_8001CEC0 arm, which
   is what makes the table 13 entries wide with 6 distinct targets.

   THE JUMP TABLE IS BYTE-EXACT, checked standalone with
   `tools/cdkgcc -O2 -Iinclude -Ipsyq/include -G0 -S' on an onefunc.py file
   and again on the whole unit copy:
     * 13 `.word's, no pad, in ascending arm order
       ($L3, $L4, $L6, $L2, $L8, $L17 x8);
     * the only .rdata object the unit emits, at offset 0 of .rodata, so the
       `.align 3' cc1psx writes is already satisfied and costs nothing;
     * .rodata is 0x34 bytes, 8-aligned, nothing after it -- matching the
       ROM's 0x2A3000..0x2A3034 exactly;
     * the 13 R_MIPS_32 addends against .text are 0x7480, 0x748C, 0x74C4,
       0x7544, 0x74FC, 0x7534 x8, and with this object's text start at
       0x8001607C those resolve to 0x8001D4FC, 0x8001D508, 0x8001D540,
       0x8001D5C0, 0x8001D578, 0x8001D5B0 x8 -- the ROM's jtbl_lo16_80016000
       word for word.
   seqcheck reads `seq=FAIL' on the two documented benign classes only:
   `target HI16 jtbl_lo16_80016000 / candidate HI16 .rodata' and a length
   difference equal to the body's four local `j's.

   PROTOTYPE CHANGE REQUIRED -- REPORTED, NOT MADE IN csrc/.
   The call in case 1 passes `(s16)x' in $a1 (`sll $a1, $s0, 16' /
   `sra $a1, $a1, 16' before the jal), but the unit declares and defines
   func_lo16_8001CFB8 with ONE parameter.  The family convention is two --
   func_lo16_8001D0F4 and func_lo16_8001D328 are both `(s16 *p, s16 b)' with
   `b' unused -- so the honest fix is the same for CFB8:

       csrc/ovl_dng_lo16.c:153   void func_lo16_8001CFB8(s16 *p, s16 b);
       csrc/ovl_dng_lo16.c:2833  void func_lo16_8001CFB8(s16 *p, s16 b)

   MEASURED SAFE: with both lines changed, func_lo16_8001CFB8 stays at
   79/79, 0 aligned differences, and this body is 75/75 at 0.  CFB8 has
   exactly one caller in the tree (this function), so nothing else moves.
   The alias spelling
   `void func_lo16_8001CFB8_2(s16 *, s16) __asm__("func_lo16_8001CFB8");'
   also measures 75/75 at 0 if the definition must be left alone.

   DECLARATIONS: none new.  `extern s32 D_8001F670;' is already at
   csrc/ovl_dng_lo16.c:152, and the forward declaration
   `void func_lo16_8001D4AC(s16 *p, s16 x);' at :125 matches the prologue. */
void func_lo16_8001D4AC(s16 *p, s16 x)
{
    p[5] = 1;
    switch (func_800A6D30() & 0xFF)
    {
    case 0:
        p[5] = 2;
        break;
    case 1:
        if (D_8001F670 == 0)
        {
            p[5] = 3;
            D_8001F670 = 1;
            func_lo16_8001CFB8(p, x);
        }
        break;
    case 2:
        if (D_8001F670 == 0)
        {
            D_8001F670 = 1;
            p[5] = 2;
            func_lo16_8001D328(p, x);
        }
        break;
    case 4:
        if (D_8001F670 == 0)
        {
            D_8001F670 = 1;
            p[5] = 4;
            func_lo16_8001D0F4(p, x);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
        func_lo16_8001CEC0(p, x);
        break;
    }
}
