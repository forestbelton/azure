/* PARK: func_b28_801720EC, csrc/ovl_dng_b28.c.
   agent-h132 2026-11-24, agent-h147 2026-11-25, agent-h395 2026-11-26,
   agent-a316 2026-11-30.

   TARGET 160 words.  BEST BUILT 160 words, **2 ALIGNED DIFFERENCES**
   (tools/decomp/aligndiff.py --breakdown):

     partition: 0 register-only, 2 immediate/displacement, 0 opcode,
                0 position.  2 independent, 0 branch displacement.
     X   42   42  sw t0,32(sp)      vs  sw $t0, 0x10($sp)
     X  140  140  lw a0,32(sp)      vs  lw $a0, 0x10($sp)

   THOSE TWO ROWS ARE ONE FAULT: the frame OFFSET of `t's reload spill slot,
   0x20 where the ROM has 0x10.  Every register, every instruction position
   and every opcode in the body now agrees with the listing.  This is the
   ideal permuter residue -- 1 member / 160 words (dngfam.py), owns no jump
   table, relcand.py ok (5 data symbols, 10 calls).

   ===============  WHAT agent-a316 CHANGED (23 rows -> 2)  ===============

   The park arrived at 23 rows: 10 register-only, 1 immediate, 2 opcode,
   10 position.  FIVE changes closed 21 of them, and every one of them was
   behind a stale negative in this header.  Measured in order, on a
   onefunc.py standalone that reproduces the unit exactly (0.09 s/candidate),
   with the park body interleaved as a canary in every batch:

     park body (the 2026-11-26 best)                   160 / 23
   1 `q1' -- D_8006CCD8's BASE SPLIT OUT into a local  160 / 21
   2 + `do { q1 = ...; } while (0);'   (devsweep)      160 / 20
   3 + `if (c) {func_800A4ACC(d);} else {same}'        160 / 14  (devsweep)
   4 + `s16 x' / `s16 y' (was s32)     (widthsweep)    160 / 11
   5 + `d[0x6D] -= 1;' MOVED BEFORE func_800C77D0      160 /  4
   6 + `kk = k * 2' INSIDE the do-while, AFTER `q1'    160 /  2

   1. THE BASE ADDRESS SPLIT.  `t1 = &D_8006CCD8[k]' in ONE statement always
      emits `sll' BEFORE `lui/addiu' (fold moves the TREE_CONSTANT operand
      right; docs/matching-levers.md "A STATEMENT SPLIT, NOT A SPELLING").
      The ROM has `lui/addiu' first.  `q1 = D_8006CCD8; t1 = &q1[k];' fixes
      it.  The INTERLEAVING matters and is not symmetric:
        q1 = ..; t1 = &q1[k]; q2 = ..; t2 = &q2[k];   160 / 21  <- keep
        q1 = ..; q2 = ..; t1 = &q1[k]; t2 = &q2[k];   160 / 50
        q1 = ..; t1 = q1 + k; q2 = ..; t2 = q2 + k;   160 / 21
      and WITHOUT the split, `t1 = D_8006CCD8; t1 += k;' (two sets of t1)
      is 160 / 41 -- it puts the base straight into t1's own register and
      rotates `d'/`x' through $s1/$s2.

   3. `if (c)' IS SAFE: `c' is a PARAMETER, so the condition is definitely
      assigned on every path.  This is NOT the uninitialised-condition class
      the batch brief warns about.

   5. THE PARK'S STALEST NEGATIVE.  This header said `d[0x6D] -= 1' moved
      before func_800C77D0 "costs a WORD" (161 / 26).  Re-measured: it does
      cost a word on the park's own body (161 / 25) AND on the body with
      change 1 only (161 / 23) -- the extra word is a `j' to the epilogue
      plus a shared `move v0,zero', because ONE of the six `return 0'
      branches stops stealing `(set v0 0)' out of its target thread
      (reorg.c fill_eager_delay_slots).  On the body with changes 1-4 it is
      FREE and worth SEVEN rows: it is what puts `lbu 0x6D' / `addiu -1'
      among the call's argument setup and the `sb' in the jal's delay slot,
      which is the only way the ROM's tail can be reached (sched1 cannot
      hoist a load across a call -- flush_pending_lists).

   6. THE LAST FIVE ROWS, AND THE MECHANISM WORTH KEEPING.
      `do { } while (0);' leaves NOTE_INSN_LOOP_END, and sched_analyze_insn's
      `if (loop_notes)' arm attaches it to the NEXT REAL INSN, which becomes
      a two-sided barrier pinned at the head of its block.  With the device
      wrapping only `q1 = D_8006CCD8;' the barrier landed on `sll v1,s0,1'
      (the first insn of `t1 = &q1[k]'), so the pre-barrier group was
      {lui, addiu} and `move a0,s1' -- which has priority 1 and loses every
      comparison, so it is chosen LAST and emitted FIRST of the post-barrier
      group -- came out one slot too early:

        ours    lui  addiu  sll  move a0,s1  addu s2       (4 rows)
        ROM     lui  addiu  sll  addu s2     move a0,s1

      `addu s2' is a BIRTHING INSN (sched.c adjust_priority -> priority =
      max_priority, gated on reg_n_sets[dest] == 1 in birthing_insn_p), so
      it beats `move a0,s1' every time.  Stripping that with a cancelled
      pair `t1++; t1--;' DOES fix the order -- and swaps t1/t2's registers,
      because the pair takes t1 to 7 refs / 18 insns and global.c's
      allocno_compare then ranks it FIRST (2*7/18 -> 7777 against t2's
      1*3/16 -> 1875).  160 / 8.  Dead second sets (`t1 = NULL;' anywhere)
      are BYTE-IDENTICAL to no change: flow deletes them before reg_n_sets
      is read.

      The answer is to move the BARRIER onto `addu s2' instead, which needs
      the `sll' already emitted.  Naming the scaled index in a local and
      putting that statement LAST inside the do-while does both:

        do { q1 = D_8006CCD8; kk = k * 2; } while (0);
        t1 = (s16 *)((u8 *)q1 + kk);
        t2 = (s16 *)((u8 *)D_8006CCE8 + kk);

      Now the pre-barrier group is {lui, addiu, sll} and the barrier is
      `addu s2'; `move a0,s1' is first of the post-barrier group, i.e.
      immediately after it.  The ORDER INSIDE the do-while is the whole
      lever -- rank_for_schedule's last key is INSN_LUID and the HIGHER LUID
      is chosen first, and in a backward scheduler "chosen first" means
      "emitted last", so the `sll' must be the LAST of the three in RTL
      order to be emitted THIRD:

        do { q1 = ...; kk = k * 2; } while (0);   160 / 2   <- the body below
        do { kk = k * 2; q1 = ...; } while (0);   160 / 4   (sll emitted 1st)
        kk = k*2; do { q1 = ...; } while (0);     160 / 4   (sll emitted 1st)
        q1 = ...; do { kk = k*2; } while (0);     160 / 2   (identical output)
      `kk = k << 1' measures the same as `kk = k * 2'.  Dropping `q1' and
      writing `(u8 *)D_8006CCD8 + kk' inline is 160 / 8.

   ==========  THE REMAINING FAULT, AND WHY IT IS NOT A SPELLING  ==========

   `t' IS A SPILLED PSEUDO, not a declared local and not a caller-save.
   .lreg: "Register 80 used 4 times across 180 insns; crosses 7 calls;
   pointer"; it is ABSENT from .greg's `Register dispositions', so
   reg_renumber < 0 and reload's `alter_reg' gives it a stack slot.  The
   three emitted insns are exactly that mechanism: reload emits
   `addiu $t0,$s1,-0x20' + `sw $t0,slot' at the def, `lw $a0,slot' at the
   first use which `reload_cse_regs' rewrites to `addu $a0,$t0,$zero', and a
   real `lw $a0,slot' at the second use.  The ROM's tail position is only
   reachable this way: a reload-inserted `lw' is placed AFTER sched1, so it
   lands between `addiu $a3,0x300' and `lbu 0x6D' exactly as the listing has
   it, while a declared local's `lw' is a pre-sched1 insn that sched1 moves
   (every declared-local variant below gets the tail wrong).

   THE OFFSET IS ARITHMETIC, AND IT HAS NO SOLUTION IN THE DECLARED LOCAL.
   mips.h:1827 leaves FRAME_GROWS_DOWNWARD undefined and :1833 sets
   STARTING_FRAME_OFFSET = current_function_outgoing_args_size (0x10 here),
   so frame objects grow UPWARD from 0x10 in `assign_stack_local' CALL
   ORDER.  expand_decl runs in expand; alter_reg runs in reload
   (reload1.c:759) and setup_save_areas later still (:1576) -- so a DECLARED
   local always gets a LOWER offset than a spill slot.  `t's slot takes
   `align == -1' (alter_reg passes it whenever inherent_size != total_size),
   which on MIPS is BIGGEST_ALIGNMENT: EIGHT bytes, EIGHT-aligned.  Measured
   across the declared size, on this body:

     declared   var  t's slot  frame    rows
     none         8  0x10      -0x40      35
     s32 zz[1]    8  0x10      -0x40      35   (a 1-element array gets NO
                                                slot at all -- it is not
                                                BLKmode-on-stack here)
     s32 zz[2]   16  0x18      -0x48      33
     s32 zz[3]   24  0x20      -0x50       2
     s32 zz[4]   24  0x20      -0x50       2   <- the body below
     s32 zz[5]   32  0x28      -0x58      33

   slot = CEIL_ROUND(declared bytes, 8), frame = 0x38 + MIPS_STACK_ALIGN(
   slot + 8).  So `sw $t0, 0x10($sp)' with a -0x50 frame needs ZERO declared
   bytes AND SIXTEEN more bytes allocated AFTER the slot -- i.e. two more
   8-byte alter_reg slots (pseudos numbered above `t', since alter_reg walks
   pseudos in number order and `t' is the lowest), or four setup_save_areas
   slots.  Neither is reachable for free:
     * TWO EXTRA PHANTOM PSEUDOS (free sets: `w1 = d[0x71] & 0x7F;
       d[0x71] = w1;' and `w2 = D_80083462 & 0x2000; if (w2 != 0)', each with
       a 3-read identically-zero tail on the func_800C77D0 argument) DO add
       the slots -- one phantom took the frame from -0x40 to -0x48 -- but
       cost FOUR WORDS each once spilled: 164 / 67 and 165 / 72.
     * caller-save slots need four call-clobbered hard registers holding
       call-crossing pseudos, and each of those pays its own save/restore.

   THE DECLARED-LOCAL ROUTE IS MEASURED AND REJECTED, all on this body:
     u8 *zz[6], zz[0] = t, func_800C77D0(zz[0],..)   159 / 12
        -- slot 0x10 and frame -0x50 CORRECT, but the pseudo coalesces into
        $a0 (`addiu $a0,$s1,-32' / `sw $a0,0x10($sp)') and the
        `addu $a0,$t0,$zero' word is GONE; the tail also reorders.
     u8 *volatile tv; s32 zz[4]; tv = t;             160 / 12
        -- slot 0x10 CORRECT and the word count right, but a volatile store
        cannot go in the jal's delay slot, so word 42 is a `nop'.
     u8 *tp[1]; s32 zz[4]; tp[0] = t;                160 /  2
        -- identical to the body below: a 1-element array gets no slot, so
        this changes nothing at all.
     zz[1] = t; zz[0] = t; (two stores)              160 / 12
     zz[0] = t; t++; t--;                            160 / 18
        -- recovers the 3-insn shape but in $v0, with the store before the
        copy.
   The declaration ORDER of the array against the other locals is not a
   lever: tp-then-zz, zz-then-tp and tp-declared-first all measure the same.

   ===============  SWEEPS: ALL EMPTY ON THIS BODY  ===============

   On the 4-row body and again on the 2-row body below:
     devsweep   no wrapper helps (2 devices already in the body)
     widthsweep no width change helps
     stmtsweep  no safe move helps (3 movable assignments)
     refsweep   no cancelled pair helps (16 names, 1042 points)
     partsweep  no two locals hold the same expression
     constsweep no constant hoist helps
   Hand-swept in addition, all worse: 9 do-while scopes and placements
   (7..34 rows), 8 single- and two-name cancelled pairs on t1/t2/q1
   (8..31 rows), 9 block rearrangements (4..16 rows), 5 dead second sets
   (byte-identical).

   ================  STILL TRUE FROM THE EARLIER SESSIONS  ================

   THE PHANTOM IS UNCHANGED AND STILL REQUIRED.  `0x300 + ((rz - (rz + rz))
   + rz)' with `rz = c[0x24] >> 8' is the body's ninth long-lived pseudo:
   fold-const.c does not cancel a THREE-read identically-zero form, cse
   cannot fold it, FLOW COUNTS ITS READS (which is what reg_n_refs and the
   allocation ranking use) and COMBINE then deletes it.  On THIS body it
   reaches `addu $s7, $zero, $zero' at word 23 with rz in $s7, x2 in $s5 and
   y2 in $s6 -- all correct -- so the 2026-11-26 arithmetic about needing
   L > 93 at r = 4 no longer applies: .lreg now reads "Register 95 used 4
   times across 107 insns", and 2*4/107 -> 747 ranks BELOW x2's 1*3/33 ->
   909 and y2's 1*3/35 -> 857 on its own.  WHAT MOVED L FROM 82 TO 107 WAS
   NOT THE PHANTOM: it was changes 1-5 above.  Do not disturb the phantom's
   spelling; do not disturb `zz[4]' (it is what sets var_size); do not
   re-measure three-reference phantom associations, two-read phantoms
   (fold() cancels every one), phantoms on x2/y2 (163 / 49), the 5-argument
   func_800C7930 device (deleted, not needed), `reload_cse' as the $s7
   mechanism (refuted), or the permuter's pre-phantom 740 verdict.

   WHAT IT IS.  The actor's "can I step onto this tile" test, the relinked
   and extended cousin of the resident func_800CA788
   (csrc/ovl_dungeon_800C2824.c:4893, 109 words, 0 differing).

   THE REGISTER MAP, as this body now emits it and as the ROM has it:
       $s1 = d (param 4)      $s3 = x       $s5 = x2     $s0 = k, then t2
       $fp = c (param 3)      $s4 = y       $s6 = y2     $s2 = t1
       $v1 = h                $t0 = reload reg for `t', spilled, reloaded
       $a0/$a1 = p/b, spilled to their home slots 0x50/0x54($sp)
       $s7 = rz, set to 0 at word 23 in the first gate's delay slot, saved
             at 0x44($sp), restored at word 158, NEVER READ.

   DECLARATIONS
   s32 func_800A44E0(u16, u16, s16, u32);
   u8 *func_8009B4B0(u8 *, u16, u16);
   s32 func_800A5690(void);
   s32 func_800C77D0(void *, u8 *, s16, s32);
   END DECLARATIONS

   `func_800C7930' is ALREADY DECLARED in ovl_dng_b28.c with its real
   4-argument prototype, and so are func_800A2B5C, func_800BCB04,
   func_80047784, func_800A4ACC, D_80083462, D_80083228, D_80174558,
   D_8006CCD8 and D_8006CCE8.  NO prototype change is needed; with this body
   spliced, the other 37 functions in ovl_dng_b28.c all still measure
   0 differing (ovlverify.py, whole unit).
*/
s32 func_b28_801720EC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;
    s16 *t2;
    s16 *q1;
    s16 *t1;
    s16 x;
    s16 y;
    u8 x2;
    u8 y2;
    s32 k;
    s32 h;
    s32 rz;
    s32 kk;
    s32 zz[4];

    rz = c[0x24] >> 8;
    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        goto fail;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0 && (D_80083462 & 8) != 0)
    {
        goto fail;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        goto fail;
    }
    t = d - 0x20;
    func_800C7930(t, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
    fail:
        return -1;
    }
    x = c[0x24];
    y = c[0x25];
    x2 = x;
    y2 = y;
    k = (*(u16 *)(d + 0x2A) >> 9) & 7;
    if ((s16)func_800A44E0(x2 << 6, y2 << 6, *(s16 *)(d + 0x88), k << 9) != 0)
    {
        return 0;
    }
    do
    {
        q1 = D_8006CCD8;
        kk = k * 2;
    } while (0);
    t1 = (s16 *)((u8 *)q1 + kk);
    t2 = (s16 *)((u8 *)D_8006CCE8 + kk);
    if (func_8009B4B0(d, x + *t1, y + *t2) != NULL)
    {
        return 0;
    }
    if ((s16)func_800A5690() == 0)
    {
        return 0;
    }
    h = func_800BCB04((((x2 + *t1) << 6) + 0x20) & 0xFFE0, (((y2 + *t2) << 6) + 0x20) & 0xFFE0,
                      *(u16 *)(d + 0x88) - 0x20);
    if ((s16)h >= 0x201)
    {
        return 0;
    }
    if ((s16)(h - *(u16 *)(d + 0x88)) < -0x3F)
    {
        return 0;
    }
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    p[0x9A] = 0x17;
    *(u8 **)(c + 0x2C) = D_80174558;
    func_80047784(c, D_80174558[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    if (c)
    {
        func_800A4ACC(d);
    }
    else
    {
        func_800A4ACC(d);
    }
    d[0x6D] -= 1;
    func_800C77D0(t, (u8 *)b, 8, 0x300 + ((rz - (rz + rz)) + rz));
    return 1;
}
