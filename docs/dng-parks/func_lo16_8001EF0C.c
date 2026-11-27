/* func_lo16_8001EF0C -- ovl_dng_lo16, 264 target words.

   ===================================================================
   SOLVED by agent-h300, 2026-11-26.  264 WORDS / 264, **0 ALIGNED
   DIFFERENCES**, `ovlverify' 0 differing (masked).  The body below is
   word-exact and needs NO device and NO change to any shared type.
   The unit's `UnkDungeonSlot' KEEPS `u8 unk_02' -- see RETRACTION 3.

   This header keeps the whole derivation because three of its facts were
   wrong and the disproofs are the useful part.  Everything above the
   SOLVED block is history; do not re-price it.

   THE THREE CHANGES THAT CLOSED IT, and the words each one moved
   ---------------------------------------------------------------
   From the measured baseline of 264 words / 3 rows (h289's figure, which
   assumed a widened `unk_02'; as spliced against the unit's real `u8' it
   reads 264/4 with row 45 added):

   (A) `u16 kr; u8 k;'  -- the species id is held in an `u16' short-lived
       local and an `u8' long-lived one.  WAS: `u16 kr; s32 k'.
       264/4 -> 264/2.  Moved words 155 (`andi s0,a1,0xffff' -> the
       target's `addu $s0,$a1,$zero') and 157 (`andi $v1,$s0,0xFF' now on
       $s0, not $a1).  MECHANISM below.
   (B) the `D_800735C4' pointer is read into its own local `tb' in a
       statement of its own, and the table read is `*(u16 *)(tb + (k &
       0xFF) * 12)'.  264/2 -> 264/0.  Moved words 156/157: the target
       emits `lui $a0, %hi(D_800735C4)' BEFORE `andi $v1,$s0,0xFF' and
       every one-statement spelling emits it after.  MECHANISM below.
   (C) loop 1 reads the slot array through a UNIT-LOCAL SIGNED ALIAS,
       `D_800E3648_sb', whose `unk_02' is `s8'.  That is worth row 45
       (`lb' vs `lbu') WITHOUT touching the shared `UnkDungeonSlot'.
       ALL FOUR of loop 1's references must go through the alias.

   (A) WHY `u8 k' AND NOT `u16 k' -- cse's PARADOXICAL-SUBREG FOLD
   --------------------------------------------------------------
   h289 established that a NARROWING copy is free (`movhi_internal2' /
   `movqi_internal2' from a subreg print as `move') while a widening costs
   an `andi', and that with `s32 kr; u16 k;' the residue moves to the FIRST
   `& 0xFF', which cse rewrites onto `kr'.  The exact code is `fold_rtx',
   case SUBREG, cse.c:4872 in scratch/gcc-src/cdk-gcc-b18:

       if (GET_MODE_SIZE (mode) > GET_MODE_SIZE (GET_MODE (SUBREG_REG (x))))
         ...
             if (GET_CODE (elt->exp) == SUBREG
                 && GET_MODE (SUBREG_REG (elt->exp)) == mode
                 && exp_equiv_p (elt->exp, elt->exp, 1, 0))
               return copy_rtx (SUBREG_REG (elt->exp));

   A use of a narrow local in a narrow-mode arithmetic expression expands
   as a PARADOXICAL SUBREG of it -- confirmed in the `.rtl' dump:

       (insn 479 (set (reg:SI 267)
                  (and:SI (subreg:SI (reg/v:HI 89) 0) (const_int 255))))

   cse looks the inner reg up, finds `(subreg:HI (reg/v:SI 91))' in its
   class, sees `GET_MODE (SUBREG_REG (...)) == SImode == mode', and
   returns `(reg:SI 91)'.  So THE COPY'S SOURCE MODE IS THE WHOLE
   DISCRIMINATOR: with `s32 kr' the recorded subreg's inner mode is SI and
   every paradoxical SI use of `k' folds through to `kr'; with `u16 kr' the
   inner mode is HI, the test `== mode' fails, and NOTHING folds.

       u16 kr; s32 k;   widening copy              264 / 4   (as parked)
       s32 kr; u16 k;   narrow copy, SI folds      264 / 7   (h289)
       s32 kr; u8  k;   narrow copy, SI folds      264 / 3   word 155 OK,
                        at `(u8)(k - 0xF)' only              word 178 wrong
       u16 kr; u8  k;   narrow copy, HI never folds 264 / 2  <- (A)

   The `u8 k' row matters twice.  It makes the copy HI->QI, and it makes
   every ordinary use of `k' a `zero_extend' rather than a paradoxical
   subreg -- which is the target's `andi $v1, $s0, 0xFF' -- so the `& 0xFF'
   in the source is redundant and inert.  Only `(u8)(k - 0xF)' is still
   narrow QImode arithmetic and still expands as a paradoxical subreg; with
   `s32 kr' that one use folded to $a1 (word 178, `addiu v0,a1,-15' for the
   target's `addiu $v0,$s0,-0xF'), and the HI source mode is what saves it.

   (B) THE `lui'/`andi' PAIR IS A `sched2' LUID TIE-BREAK
   ------------------------------------------------------
   Words 156/157 were read for two days as a declared-shape fault (h181)
   and as "the zero high half has another cause".  BOTH WRONG: the `%hi'
   field is reloc-masked and the registers are right; only the ORDER
   differs.  From the `.sched2' dump of the body, EVERY insn in that block
   has `priority = 1' and neither of the two is dependent on the last
   scheduled insn, so `rank_for_schedule' (sched.c) falls all the way
   through to its last clause:

       // If insns are equally good, sort by INSN_LUID (original insn
       // order), so that we make the sort stable.
       return INSN_LUID (tmp) - INSN_LUID (tmp2);

   -- i.e. the EXPANSION ORDER decides.  And `expand_expr' case PLUS_EXPR
   under `EXPAND_SUM' (expr.c) expands a `MULT_EXPR' operand by returning a
   PENDING `(mult ...)' rtx after emitting only its own operand, so a
   one-statement `D_800735C4 + (k & 0xFF) * 12' emits in the order
   [index promotion] [high] [lo_sum] [mem] [the shifts] -- the promotion
   FIRST, whichever way round the `+' is written.  Reading the pointer in
   its own statement puts `high' first and the target's order follows.

   MEASURED, all at 264 words (from the 264/2 state):
     `D_800735C4 + (k & 0xFF) * 12'            2 rows
     `(k & 0xFF) * 12 + D_800735C4'            2   (operands swapped)
     `&D_800735C4[(k & 0xFF) * 12]'            2   (array ref)
     `D_800735C4 + k * 12'                     2   (the mask dropped -- it is
                                                    redundant with `u8 k')
     `tb = D_800735C4;' then `tb + ...'        0   <- (B)
     the same but REUSING `p' for the pointer  266 / 9 -- `p' is loop 1's
       and reusing it perturbs loop 1's allocation; the local must be new.
   The middle three are **FREE, not just equal-rowed**: a standalone
   `tools/cdkgcc -S' of each against the first emits byte-identical assembly
   (only the `.file' directive differs).  Equal row counts would not have
   shown that, and these three sit at 2 rows, not 0, so "both read 0" was
   never available as an argument.

   (C) RETRACTION 3: `UnkDungeonSlot.unk_02' DOES **NOT** HAVE TO BECOME
       `s8' IN THIS UNIT
   --------------------------------------------------------------------
   h181 and h231 both concluded the unit's shared typedef must be widened
   to `s8' by hand at a landing, and h231 gated that edit over 57 bodies.
   IT IS NOT NEEDED.  Loop 1 reads the field signed (`lb') and loop 2 reads
   it unsigned (`lbu'); the two loops have SEPARATE induction variables, so
   they can read the same symbol through two different array aliases and
   each still gets exactly one `lui' and one giv:

       typedef struct UnkDungeonSlotSigned { u8; u8; s8 unk_02; u8; } ...;
       extern UnkDungeonSlotSigned D_800E3648_sb[] __asm__("D_800E3648");

   Measured against the unit's own `u8 unk_02':
     body as below, all four loop-1 refs on `D_800E3648_sb'     264 / 0
     only the `unk_02' read on `_sb' (unk_00/unk_01 on `_s')     266 / 8
       -- the second giv, a ninth callee-saved register and the
          -0x38 -> -0x40 frame, which is h181's fact-3 mechanism
          reproduced exactly
     only the `*(s32 *)&...[i] = 0' store left on `_s'           268 / 6
   So the alias is load-bearing for ALL FOUR references or none.  The old
   fact is not wrong about the mechanism, only about the remedy: h181's
   `*(s8 *)&D_800E3648_s[i].unk_02' cast builds a second giv for the same
   reason a partial alias does.

   OTHER PARK ROT REPAIRED
   -----------------------
   * `extern u16 D_8008146Cu __asm__("D_8008146C")' IS NO LONGER NEEDED.
     include/structs.h now carries `extern s16 D_8008146C;' ("retyped: read
     with lh, not lhu"), and `budget = D_8008146C / 2 + ...' is
     byte-identical to the park's old `(s16)D_8008146Cu / 2'.  The splicer
     dropped the alias as already-present and the splice then would not
     compile; that is fixed by deleting it.
   * the unit declares `extern void *D_800DF258[]', so the read needs an
     explicit `(s32)'.  It only silences `assignment makes integer from
     pointer without a cast'.
   * BOTH OF THOSE ARE **FREE AND PROVED BY A COMPILE**, not by two zeroes:
     a standalone `tools/cdkgcc -S' of the body with the old spellings, with
     each change alone and with both emits byte-identical assembly (only the
     `.file' directive differs).  Both bodies also read 264/0, which on its
     own is no witness to anything.
   * the park's own `UnkDungeonSlot' copy with `s8 unk_02' is GONE.  The
     splicer matches a struct by TAG and always drops it in favour of the
     unit's, so keeping it only made the park's figures unreproducible.

   WHAT THE OLD HEADER GOT RIGHT, and must not be undone
   -----------------------------------------------------
   1. THE TWO POSITION BYTES ARE TWO SEPARATE `u8' SCALARS, NOT `u8 buf[2]'
      (6 rows; gcc 2.7.2's `true_dependence' varying-struct / fixed-scalar
      clause is guarded by `GET_MODE (mem) != QImode', and an ARRAY REF
      sets MEM_IN_STRUCT_P).  Do NOT use two one-element arrays either:
      `assign_stack_local' gives a BLKmode local BIGGEST_ALIGNMENT.
   2. the three publish stores are `unk_12', `unk_10', `unk_14' in that
      order (6 rows; all six permutations priced in the old table).
   3. `i = 0' IS A STATEMENT BEFORE THE POINTER SETUP, not the `for' init.
   4. `k1' for loop 1 is a separate `s16' local (not shared with loop 2's
      `k'); `s16' is the only width that drops it.
   5. `cost' is a local, assigned once.
   6. `s16 fl' and a plain `fl >> 10'.
   7. the inner threshold loop READS THE TABLE FIRST, and the guard above
      it is a separate expression off `d8' (two different base registers in
      the target, so both spellings are real).
   8. `w = d4[...]; *(u32 *)(m + 0x18) = w; if (w >= d8[m[0x11]])' -- the
      guard compares the STORED VALUE, unsigned.
   9. `func_800A1618(k1, 1)' once into a local; `func_800A0B94(...)(...)'
      called with no intermediate local; `(D_800E3D6C & 8) != 0 || i >= cap'
      as one `||'; the 0x840/0x940 pair reads `unk_14' ONCE into `t'; the
      `|= 0x800' in the other arm DOES reload.

   RETRACTED AND SUPERSEDED (the proofs stand, the conclusions do not)
   ------------------------------------------------------------------
   * h181: "every conversion on MIPS costs an instruction that is not
     `addu'" -- retracted by h289: a widening does, a narrowing does not.
   * h181: "the three rows are symptoms of ONE thing ... a single cause
     that puts a signed byte load, a register move and a symbol's high half
     in the target" -- WRONG, they are THREE independent faults: a shared
     field's signedness (C), a copy's mode (A) and an expansion order (B).
     Each was closed by a different change and none of the three interacts
     with the others.
   * h231: "THE cse-BLOCK AXIS IS CLOSED ... it is NOT a cse decision" --
     retracted by h289; and h231's `insert_regs'/`make_regs_eqv' mode
     argument is correct but covers only the register canonicalisation, not
     the `fold_rtx' paradoxical-subreg substitution that actually bit.
   * h231: "a landing MUST edit csrc/ovl_dng_lo16.c:38 by hand" -- see (C).
   * h289: "`s16 k' ... expect 7 again" -- not measured by me either; `u8 k'
     made it moot.
   * h289's "DO NOT go back to a same-mode pair" STANDS.  Every same-mode
     row in h231's table is one word short because cse's `make_regs_eqv'
     puts the two pseudos in one class and deletes the copy.

   HOW TO REPRODUCE
   ----------------
       uv run python tools/decomp/provision_batch.py lo16
       uv run python tools/decomp/parksplice.py func_lo16_8001EF0C <dir>/ovl_dng_lo16.c
       uv run python tools/decomp/aligndiff.py <dir>/ovl_dng_lo16.c func_lo16_8001EF0C --breakdown
   0.2 s a candidate on the whole unit; no standalone needed.

   WHAT IT DOES.  The monster repopulate, run once per floor.  Loop 1 walks
   the 0x20 D_800E3648 slots and, for every slot tagged 0x13, instantiates
   the species through func_800A1618 / func_800A0B94's returned constructor,
   wires it with func_80042640, seeds its +0x18 countdown from D_800835E4 and
   ticks it forward with func_800A1D4C until the countdown passes the
   D_800835E8 threshold, then clears the slot.  Loop 2 spends a budget --
   half D_8008146C plus a random 0..0x3F -- re-tagging up to `cap' slots with
   fresh species out of func_800A6DA4, skipping any whose 0x3000 flags are
   both set or that costs more than is left, placing each with func_800A4E2C
   and publishing height, draw flags and the func_800DF258 template word.
   No twin: dngtwin and xsibs were both run over the unit and neither finds
   a sibling at any ratio.

   DECLARATIONS
   extern u32 D_800835E4[];
   extern u32 D_800835E8[];
   extern s32 D_800DF258[];
   extern u8 *D_800735C4;
   extern s16 D_80081468h[] __asm__("D_80081468");
   extern s32 D_800E3D6C;
   extern u32 D_800E296C;
   typedef struct UnkDungeonSlot
   {
       u8 unk_00;
       u8 unk_01;
       u8 unk_02;
       u8 unk_03;
   } UnkDungeonSlot;
   extern UnkDungeonSlot D_800E3648_s[] __asm__("D_800E3648");
   typedef struct UnkDungeonSlotSigned
   {
       u8 unk_00;
       u8 unk_01;
       s8 unk_02;
       u8 unk_03;
   } UnkDungeonSlotSigned;
   extern UnkDungeonSlotSigned D_800E3648_sb[] __asm__("D_800E3648");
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
   typedef u8 *(*FnDngLo16Spawn)(s32, s32, s32, s16);
   u8 *func_800A1618(s16, s16);
   FnDngLo16Spawn func_800A0B94(s32, u8 *, s32);
   s32 func_800A152C(s16, s16);
   void func_800A1D4C(u8 *, s16);
   void func_8003DB94(u8 *, s32, s32);
   s32 func_800A6DA4(u32, u32);
   s16 func_800A4E2C(u8 *, u8 *);
   u16 func_800A6D30();
   void func_8009A21C(s32, s32, s32);
   s32 func_800BCB04(s32, s32, s16);
   END DECLARATIONS */

void func_lo16_8001EF0C(void)
{
    u8 px;
    u8 py;
    u32 *d4;
    u32 *d8;
    u8 *p;
    u8 *m;
    u8 *tb;
    s32 i;
    s32 cap;
    s32 budget;
    u8 k;
    s32 cost;
    u16 kr;
    s16 k1;
    s16 a;
    s16 bb;
    s16 h;
    s16 fl;
    u16 t;
    u32 w;
    s32 v;

    i = 0;
    d4 = D_800835E4;
    d8 = d4 + 1;
    for (; i < 0x20; i++)
    {
        if (D_800E3648_sb[i].unk_01 == 0x13)
        {
            k1 = D_800E3648_sb[i].unk_00;
            p = func_800A1618(k1, 1);
            if (p != NULL)
            {
                m = func_800A0B94(k1, p, 1)(0, D_800E39C8[i].unk_06, D_800E39C8[i].unk_07,
                                           -0x400);
                if (m != NULL)
                {
                    func_800A152C(k1, 1);
                    func_80042640((Unk42710 *)m, k1);
                    m[0x43] = 0xFF;
                    m[0x12] = 0;
                    w = d4[D_800E3648_sb[i].unk_02];
                    *(u32 *)(m + 0x18) = w;
                    if (w >= d8[m[0x11]])
                    {
                        do
                        {
                            func_800A1D4C(m, 0);
                        } while (D_800835E8[m[0x11]] <= *(u32 *)(m + 0x18));
                    }
                    m[0x43] = func_800A6D30();
                }
            }
            *(s32 *)&D_800E3648_sb[i] = 0;
        }
    }
    if (D_80081468h[3] == 1)
    {
        cap = (func_800A6D30() & 3) + 4;
    }
    else
    {
        cap = (s16)(u16)D_80081468h[3] / 2 + (func_800A6D30() & 3);
    }
    if (cap >= 0x21)
    {
        cap = 0x20;
    }
    budget = D_8008146C / 2 + (func_800A6D30() & 0x3F);
    for (i = 0; i < 0x20; i++)
    {
        if (D_800E3648_s[i].unk_01 == 0x15)
        {
            px = D_800E39C8[i].unk_06;
            py = D_800E39C8[i].unk_07;
            k = D_800E3648_s[i].unk_00;
            a = (u8)D_800E3648_s[i].unk_02;
            bb = D_800E3648_s[i].unk_03;
        }
        else
        {
            if ((D_800E3D6C & 8) != 0 || i >= cap)
            {
                continue;
            }
            D_800E3648_s[i].unk_01 = 0;
            D_800E3648_s[i].unk_00 = 0;
            budget += func_800A6D30() & 0xF;
            kr = func_800A6DA4(1, 0x13);
            k = kr;
            tb = D_800735C4;
            fl = *(u16 *)(tb + (k & 0xFF) * 12) & 0x3000;
            if (fl == 0x3000)
            {
                continue;
            }
            cost = (fl >> 10) + 4;
            if (budget < cost)
            {
                continue;
            }
            budget -= cost;
            if ((D_800E296C & 0x20000000) == 0 && (u8)(k - 0xF) < 2)
            {
                continue;
            }
            D_800E3648_s[i].unk_01 = 0x15;
            D_800E3648_s[i].unk_00 = kr;
            while ((s16)func_800A4E2C(&px, &py) < 0)
            {
            }
            D_800E39C8[i].unk_06 = px;
            D_800E39C8[i].unk_07 = py;
            a = (func_800A6D30() & 7) | 4;
            bb = 0x80;
        }
        D_800E3648_s[i].unk_02 = a;
        D_800E3648_s[i].unk_03 = bb;
        h = func_800BCB04((px << 6) | 0x20, (py << 6) | 0x20, -0x400);
        D_800E39C8[i].unk_12 = h;
        D_800E39C8[i].unk_10 = h;
        D_800E39C8[i].unk_14 = 0;
        func_8009A21C(px, py, 0x20);
        v = (s32)D_800DF258[k & 0xFF];
        if (v < 0)
        {
            func_8003DB94((u8 *)&D_800E39C8[i], v, 0);
            t = D_800E39C8[i].unk_14;
            D_800E39C8[i].unk_14 = t | 0x840;
            if ((v & 0x20000000) != 0)
            {
                D_800E39C8[i].unk_14 = t | 0x940;
            }
        }
        else
        {
            if (v != 0)
            {
                D_800E39C8[i].unk_08 = v | 0x80000000;
            }
            D_800E39C8[i].unk_14 |= 0x800;
        }
        D_800E39C8[i].unk_0C = NULL;
    }
}
