/* func_lo16_80017F88 -- ovl_dng_lo16, 121 target words.

   MATCHED by agent h330, batch 37, 2026-11-26.  121 words, 0 aligned
   differences, 0 differing under ovlverify, and the differential unit gate
   over all 58 landed bodies of ovl_dng_lo16 reports 0 changed rows with the
   new declaration in place.  DELETE THIS PARK WHEN THE BODY LANDS.

   IT NEEDS ONE NEW DECLARATION -- A SECOND ALIAS OF D_8008333C:

       extern UnkDngLo16Grid D_8008333C_g __asm__("D_8008333C");

   That is the whole first half of the fix and it is LOUD on purpose.  The
   unit already carries a two-alias pair for one address (`D_800E3548_s` as
   `UnkDungeonSlot[]` and `D_800E3548_w` as `s32[]`), so the idiom is house
   style here, but this is the first place in the unit where the SECOND alias
   is load-bearing for the CODE rather than for the types.

   THE PARK'S OWN HEADLINE WAS WRONG, AND ITS PROOF STANDS.  It said:

     "NEXT AGENT: a `-da` `.sched`/`.lreg` pair is the only thing left; do not
      re-sweep the fl position (closed above), the cb position, or the store
      order."

   The `.lreg` pair was the right instrument and the wrong conclusion: the
   residue is NOT below the C level.  It is TWO INDEPENDENT source changes,
   and they separate exactly:

     parked body                                            121w / 11
     the alias alone (`fl = f` still at the top of the
       outer loop body)                                     121w /  2
     the `fl = f` move alone (no alias)                     121w /  9
     both                                                   121w /  0
     the alias on the `cb` SIDE instead (`extern s32
       D_8008333C_c[] __asm__("D_8008333C")`, loop keeps
       `((UnkDngLo16Grid *)D_8008333C)->unk_14`)            121w /  0

   9 + 2 = 11 with no interaction.  The last row ALSO MATCHES, so WHICH of
   the two reads gets the alias is NOT MEASURABLE -- what the words require is
   only that the two reads of D_8008333C go through DIFFERENT DECLS.  The grid
   side is kept here because `cb = (s32)D_8008333C[0]` off the declared array
   is the unit's established spelling (see func_lo16_8001816C's header).

   PART 1, NINE ROWS: THE TWO READS OF D_8008333C SHARED ONE `(high)`, AND
   SHARING IT COSTS AN ARGUMENT REGISTER.  `.lreg` on the parked body:

       (insn 23  (set (reg:SI 98) (high:SI (symbol_ref:SI ("D_8008333C")))))
       (insn 26  (set (reg/v:SI 87) (mem/s:SI (lo_sum:SI (reg:SI 98)
                                     (symbol_ref:SI ("D_8008333C"))))))
       ... gate, preheader ...
       (insn 312 (set (reg:SI 144) (lo_sum:SI (reg:SI 98)
                                     (symbol_ref:SI ("D_8008333C"))))
                 (REG_DEAD (reg:SI 98)))

   insn 312 is loop.c's hoist of the inlined `g` address into the OUTER
   preheader, and cse2 rewrote it off the ENTRY BLOCK's `(high)` -- the
   preheader is the gate's fall-through, so it is the same cse block.  Pseudo
   144 is then SPILLED and rematerialised per use as the `lui`/`addiu %lo`
   pair the target has, so insn 312 emits NOTHING.  It costs nothing in words
   and everything in registers: 98 is now a GLOBAL allocno live from insn 23
   all the way to the preheader, where the target's `(high)` dies one insn
   after it is born.

   `.greg` on the parked body, and this is what to read rather than infer:

       ;; 22 regs to allocate: 94 174 173 140 90 91 101 88 93 142 165 98 89
                               122 96 85 87 99 144 82 83 120
       ;; 98 conflicts: 82 83 85 87 88 89 93 96 98 99 101 120 122 2 3 29
       ;; 99 conflicts: 82 83 85 87 88 89 93 96 98 99 101 2 3 4 29
       ;; 98 in 5   99 in 6

   98 is allocated ELEVENTH and 99 (the D_800E2970 address) EIGHTEENTH, so 98
   takes $a1 first and 99 is pushed to $a2.  $a1 is `ox`'s incoming register,
   so `ox` has to go home EARLY to free it -- that is the `sw $a1, 0x44($sp)`
   / `sw $a2, 0x48($sp)` pair coming out in the opposite order and at words
   12/4 instead of 4/21 -- and the `lui` lands at word 13 in $a1 instead of
   word 24 in $v0.  All nine rows are that one allocno's lifetime.

   With the alias the two symbol_refs are `D_8008333C` and `*D_8008333C` --
   gcc prefixes an `__asm__` name with `*` -- so cse2 cannot match them, the
   entry `(high)` stays local to its block, local-alloc gives it the $v0 that
   the row address frees at word 23, and 99 gets $a1.  THE `*` IS WHY THIS
   WORKS; the emitted relocation is `%hi(D_8008333C)` either way.

   SO THE RULE, which is the inverse of func_lo16_8001CBD4's in this same
   unit: cse2 SHARING A `(high)` ACROSS A GATE IS A LIFETIME YOU MAY NOT WANT.
   8001CBD4 needs that sharing (it is the preheader copy that supplies its
   missing word); this body needs it broken.  Two aliases break it; nothing
   about statement position does, which is why the park's cb-position sweep
   was flat at 11 for eight spellings.  WHAT THAT SWEEP HELD CONSTANT: every
   row of it had both reads going through the SAME DECL, so every row had
   pseudo 98 living into the preheader.

   PART 2, TWO ROWS: `fl = f` GOES BELOW `x = D_800E2970_s[r].unk_00;`, NOT
   ABOVE IT.  The remaining pair was `addu $s7, $a0, $zero` at the target's
   word 29 against word 31 in the candidate -- the preheader's copy of
   `(s16)r` (insn 308) scheduled after `f`'s sign extension (insns 301/302)
   instead of before it.  Both are loop.c hoists out of the OUTER loop and
   loop.c emits them in the order it meets them in the body, so the order of
   the two STATEMENTS that need them is the order of the two hoists.  h176's
   and h197's position sweep moved `fl = f` all over the FUNCTION (before the
   `for`, after `y = ...`, first, into the inner loop) and never moved it
   WITHIN the outer loop body -- that is the second thing their table held
   constant.  `fl = f` back above `x = ...` is 121w / 2.

   FACTS CARRIED FORWARD FROM h176/h197, all still measured and load-bearing:

   1. `s32 fl` assigned at the top of the OUTER loop body is what gets
      `(s16)f` into a callee-saved register with `cb` spilled.  loop.c hoists
      it into the outer preheader and flow.c:2122 counts the hoisted
      definition once per ENCLOSING loop, so `fl` scores 5 weighted
      references against `cb`'s 4 in `allocno_compare`, takes $fp, and `cb`
      spills to 0x10($sp).  At function scope the two TIE at 4 and the tie
      breaks on allocno number, which `cb` wins; `s16 fl` is 124w / 17, no
      `fl` at all is 124w / 17, `s32 fl = (s16)f` is 122w / 22.
   2. THE CELL BASE IS AN `s32`, NOT A `UnkDungeonCell *`.  The target's final
      add is `addu $v0, $v0, $t0` -- INDEX FIRST -- and `pointer_int_sum`
      always builds PLUS(ptr, intop), so the pointer form transposes it.
   3. `g` MUST NOT BE A LOCAL.  As a local assigned in the inner loop it is
      hoisted to the outer preheader, needs a register the body has not got,
      and spills across the func_800BCB04 call: 123w / 46 with
      `sw a3,24(sp)`.  This INVERTS func_lo16_8001816C 500 words away in the
      same unit, where `g` as a function-scope local is what lands; the
      discriminator is the frame.
   4. The subscript operand order is `x + (y << ...)`, index first.
   5. `best` is `s16` and takes the RAW call result; `h` is `s16` and keeps
      two pseudos.
   6. The two cell-flag tests are NESTED `if`s with the `f` gate an `||`
      INSIDE the second, in that order; swapping the `||` operands is
      125w / 22.
   7. `u16 t = y * 64 + 0x20` as a local; inlining it at the call was NOT
      MEASURABLE and an explicit outer-loop statement is 124w / 25.
   8. The reference devices do not work here: a `do { } while (0)` round
      either gate is 122w / 65, because a wrapper inside the inner loop
      raises BOTH allocnos' counts and adds a sched barrier in the hot block.

   DECLARATIONS
   extern u32 D_8008333C[];
   extern UnkDngLo16Grid D_8008333C_g __asm__("D_8008333C");
   END DECLARATIONS
*/
s32 func_lo16_80017F88(s16 r, s16 *ox, s16 *oy, s16 f)
{
    UnkDungeonCell *c;
    s32 cb;
    s16 y;
    s16 n;
    s16 x;
    s16 w;
    s16 h;
    s16 best;
    u16 v;
    u16 t;
    s32 fl;

    best = -0x200;
    cb = (s32)D_8008333C[0];
    y = D_800E2970_s[r].unk_02;
    for (n = D_800E2970_s[r].unk_06; n > 0; n--)
    {
        x = D_800E2970_s[r].unk_00;
        fl = f;
        for (w = D_800E2970_s[r].unk_04; w > 0; w--)
        {
            c = (UnkDungeonCell *)((x + (y << D_8008333C_g.unk_14)) * 6 + cb);
            v = c->unk_04;
            if ((v & 0x8400) == 0)
            {
                if (fl == 0 || (v & 0x300) == 0x200)
                {
                    t = y * 64 + 0x20;
                    h = func_800BCB04((x * 64 + 0x20) & 0xFFE0, t, -0x400);
                    if (h < 0x200 && best < h)
                    {
                        *ox = x;
                        *oy = y;
                        best = h;
                    }
                }
            }
            x++;
        }
        y++;
    }
    if (best == -0x200)
    {
        best = 0x200;
    }
    return best;
}
