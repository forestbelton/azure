/* PARK: func_b28_801720EC, csrc/ovl_dng_b28.c.
   agent-h132 2026-11-24, agent-h147 2026-11-25, agent-h395 2026-11-26.

   TARGET 160 words.  BEST BUILT 160 words, 23 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py --breakdown).  1 member, 160 words
   (tools/decomp/dngfam.py), so no replication value beyond its own body.
   Owns NO jump table: its listing has no `.section .rodata' block.
   tools/decomp/relcand.py: ok, 5 data symbols and 10 calls agreeing with the
   listing.  NOT RUN this session: relocheck.py, which needs `make check'.

   WHAT THE 2026-11-26 SESSION CHANGED, read this before spending anything.

   * THE NINTH PSEUDO NOW EXISTS **IN THE RIGHT REGISTER**.  One body reaches
     `addu $s7, $zero, $zero' at word 23 with only THREE register-only rows
     left in the whole function.  That has never happened on this park before.
   * THE 5-ARGUMENT `func_800C7930' DEVICE IS GONE and the `__asm__' alias
     declaration is DELETED.  The body below calls the real 4-argument
     `func_800C7930' that ovl_dng_b28.c already declares, and still reaches
     160 words.  Nothing in this park needs a prototype device any more.
   * THE REMAINING QUESTION IS NOW ONE SENTENCE OF ARITHMETIC (below).
   * TWO OF THE PARK'S OWN GROUPS WERE BRANCH DISPLACEMENTS.  The earlier
     24-row figure was never partitioned; `--breakdown' did not exist when it
     was written.

   ========================  THE DEVICE THAT WORKS  ========================

   THE WALL THIS PARK RECORDED WAS: "the ROM reads $s7 nowhere, so every read
   must be gone by the assembler, yet flow must have seen one to give the
   pseudo a long live range... Nothing between flow and the assembler can
   delete a CROSS-BLOCK read and keep the set."  That wall is real and the
   reasoning behind it is correct.  What it missed is that COMBINE RUNS AFTER
   FLOW and deletes a read it can prove is not a read of the value at all.

   The device is the PHANTOM REFERENCE already in docs/matching-levers.md as
   "A PHANTOM ZERO: `+ ((v + v) - v - v)` is three references on ONE value, no
   insn, no tie", landed on func_8004E4C0 on 2026-10-31 -- i.e. the answer was
   in the corpus for most of a month, filed under a heading nobody here
   searched.  An identically-zero expression in `rz':

     * fold-const.c does not cancel it, so it reaches RTL;
     * cse does not fold it, because no step has two equal operands and
       `simplify_binary_operation' will not fold a shift of a non-constant;
     * FLOW COUNTS ITS READS -- which is the whole point, because `reg_n_refs'
       and the allocation ranking come from flow;
     * COMBINE then deletes it, via the `(minus (ashift X 1) X) -> X' rule
       (cse.c:3785-3789, called from combine) followed by `(minus X X) -> 0';
     * and it cannot be folded against `rz's own definition, because combine's
       LOG_LINKS are intra-block and the definition is in another block.
       That is this park's own observation, working FOR the device.

   Combined with agent-h147's `rz = c[0x24] >> 8' -- a zero cse cannot prove
   and combine can, which is what makes the SET survive as one word -- the
   ninth long-lived pseudo is fully constructible.

   ===================  THE ARITHMETIC, NOW EXACT  ===================

   `global.c' ranks allocnos on `floor_log2(n_refs) * n_refs / live_length'.
   From `-da' on a `tools/decomp/onefunc.py' probe (a whole-unit `-da' dumps
   only the first function in the file, so the probe is required):

       Register 89 = x2:  3 refs across 33 insns  ->  1*3/33 = 0.0909
       Register 90 = y2:  3 refs across 35 insns  ->  1*3/35 = 0.0857
       Register 93 = rz:  the contested one

   rz must rank BELOW BOTH to be allocated last and take `$s7', so it needs
   `floor_log2(r) * r / L < 0.0857'.  Measured, with the `;; N regs to
   allocate:' line read off `.greg' each time:

       r   L     score    order                        result
       4   82    0.0976   ... 93 89 90 ...   rz FIRST  -> $s5   WRONG
       5   82    0.1220   ... 93 89 90 ...   rz FIRST  -> $s5   WRONG
       4  106    0.0755   ... 89 90 93 ...   rz LAST   -> $s7   RIGHT
       3   82    0.0366   (not reachable -- see below)          would be RIGHT

   So: **r = 4 needs L > 93, and r = 3 needs nothing at all.**

   AND `.lreg's LIVE LENGTH IS POST-COMBINE.  L is 82 for every phantom that
   folds COMPLETELY and 106 for the one that leaves a single insn at the tail.
   `.lreg' is local-alloc's dump and local-alloc runs after combine, regmove
   and sched1, so a surviving insn genuinely lengthens the range -- while
   `reg_n_refs' still carries flow's pre-combine count.  That split is the
   whole tension: the length is bought with the word the fold was supposed to
   save.

   ====================  THE TWO HALVES, MEASURED  ====================

   Both are in this session's working copies; neither is a landing.

   | body                                              | words | rows | ind |
   | phantom `0x300 + ((rz - (rz+rz)) + rz)' at the    |  160  |  23  |  23 |
   |   func_800C77D0 argument  -- THE BODY BELOW       |       |      |     |
   |   folds completely, r=4, L=82, rz gets $s5        |       |      |     |
   | phantom `0x300 + ((rz + rz) - rz - rz)' at the    |  161  |  23  |  16 |
   |   same site -- combine stops at `-rz' and leaves  |       |      |     |
   |   `negu $a3, $s7'; r=4, L=106, **rz gets $s7**    |       |      |     |
   |   and only 3 register rows remain in 160 words    |       |      |     |

   `ind' is `--breakdown's independent count: the 161-word body's 23 rows
   include 7 BRANCH DISPLACEMENTS that are derivative of its one extra word,
   so its real fault count is 16 against the other's 23.  It is the better
   body on structure and the worse one on every ranking, which is exactly the
   shape this batch's brief warns about.

   ================  WHAT IS CLOSED, WITH FIGURES  ================

   THREE-REFERENCE PHANTOMS ARE CLOSED BY fold-const.c.  r = 3 means exactly
   TWO reads of rz, and every identically-zero two-read form in C is cancelled
   by `fold()' before it reaches RTL.  Measured -- all three lose the SET as
   well (`update_equiv_regs' deletes a 2-reference pseudo's init,
   local-alloc.c:1120) and then lose the `sw $a0, 0x50($sp)' parameter spill
   on top:

       0x300 + (rz & ~rz)                      158 words / 37 rows
       0x300 + ((rz | ~rz) + 1)                158        / 37
       0x300 + ((rz << 1) - (rz + rz))         158        / 36

   So a two-read phantom is not a gap in the search -- `fold()' knows `x & ~x',
   `x | ~x', `x ^ x' and `x - x', and canonicalises `rz + rz' and `rz << 1' to
   the same thing.  Anything that is zero only for rz == 0 (`rz * rz',
   `rz & rz') cannot be folded by combine at all and emits real words.

   PHANTOM PLACEMENT DOES NOT MOVE L.  Three sites, identical results, all
   with r=4 and L=82 confirmed from `.lreg':

       at the func_800C77D0 argument                 160 / 23
       at `d[0x6D] = d[0x6D] - 1 + phantom'          160 / 23
       at `return 1 + phantom'                       160 / 23

   The `.cse2' dump shows the chain sitting at the very tail in all three, so
   this is not a case of a pass hoisting it: the length simply is not a
   function of where the phantom is written.

   PHANTOM ON `x2'/`y2' INSTEAD OF `rz' -- the "raise the others" route -- IS
   REJECTED.  `(((x2 + *t1) << 6) + 0x20 + ((x2 - (x2 + x2)) + x2)) & 0xFFE0'
   and the same on y2: **163 words / 49 rows.**  The copies are `u8', the
   phantom promotes to int, and the identity is not recognised, so it emits
   real words.

   `zz' IS REQUIRED, AND agent-h147's READING (2) IS RETRACTED.  That update
   concluded "there are NO declared locals in this function and 0x14 more
   bytes of SPILL".  Measured: deleting `s32 zz[4]' gives `addiu $sp, $sp,
   -0x40' instead of `-0x50' and 60 aligned differences, from both halves:

       161-word body without zz                 161 / 60   frame -0x40
       160-word body without zz                 160 / 60   frame -0x40

   So a declared local IS what sets var_size, and the proof stands that it is
   needed.  What remains unexplained is the ORDER: a declared local takes the
   LOW slot (zz at 0x10..0x1F, the `t' spill pushed to 0x20) while the ROM has
   the spill at 0x10.  That is the `sw t0,32(sp)' row, and it is the one fault
   in this body that neither half improves.  Do not resolve it by inventing
   another outgoing-argument device until the ninth register is settled; the
   two interact, as this park has said since 2026-11-24.

   STILL CLOSED FROM EARLIER SESSIONS, do not re-run:
     * THE PERMUTER.  Two independent runs (75 minutes / 532,033 candidates,
       and 300 minutes / 178 saved candidates across 64 scores) both converged
       on 740 and never went below it.  Note this verdict was reached BEFORE
       the phantom device existed, so it says the permuter's move set cannot
       express the device -- not that the device does not work.
     * reload_cse AS THE MECHANISM.  Refuted: `reload_cse_regs' clears
       `reg_values[]' at every CODE_LABEL ("we don't try to do anything clever
       around jumps") and `reload_cse_noop_set_p' deletes no-op sets, so it
       can neither carry `$s7 == 0' past a label nor leave a dead word.
     * ALL NINE EARLIER ZERO SPELLINGS (five `return r', two definitions, a
       `func_80047784' argument, a NULL pointer local, a third byte copy, a
       call result through `record_jump_equiv').  Every one folds at cse and
       never reaches the allocator: 160 / 24 or worse.

   =============  WHAT TO TRY NEXT, in this order  =============

   1. A THREE-READ PHANTOM THAT FOLDS COMPLETELY AND STILL LEAVES L > 93.
      This is the whole remaining problem and it is one measurement per shape.
      `((rz + rz) - rz - rz)' has the length and leaves a word;
      `((rz - (rz + rz)) + rz)' folds and loses the length;
      `((rz + rz) - rz - rz + rz)' folds but is r=5, which needs L > 116.
      Vary the ASSOCIATION, not the site -- the site provably does not matter.
   2. PRICE THE 161-WORD BODY'S REMAINING 16 AS A PAIR WITH THE SPILL OFFSET.
      Its three register rows and the `sw t0,0x10($sp)' row are the only
      non-derivative faults left; the 7 branch rows go the moment the word
      does.
   3. A LANDED SIBLING'S VAR AREA.  The spill-at-0x10-with-a-declared-local
      contradiction is a general question about this compiler's frame layout,
      not about this body.  Grep the landed carved bodies for a frame with a
      spill below a declared local before theorising about this one.

   =====================  WHAT IT IS  =====================

   The actor's "can I step onto this tile" test, the relinked and extended
   cousin of the resident func_800CA788 (csrc/ovl_dungeon_800C2824.c:4893,
   109 words, 0 differing).  It clears d[0x71]'s 0x80, refuses on D_80083462's
   0x2000, on D_80083462's 8 unless d + 0x46 has 0x8000, and on func_800A2B5C
   either side of func_800C7930 -- all four with -1.  Then it asks
   func_800A44E0 whether the cell at the facing index (d + 0x2A bits 9..11) is
   passable, func_8009B4B0 whether anything occupies it, func_800A5690 whether
   the move is allowed at all, and func_800BCB04 for the floor height there,
   refusing with 0 unless the height is under 0x201 and within 0x3F of
   d + 0x88.  On success it puts the actor into state 0x17 with a null +0x8C,
   points the slot's +0x2C at this bank's D_80174558 facing table, re-dresses
   through func_80047784, runs func_800A4ACC and func_800C77D0 and drops
   d[0x6D].

   THE REGISTER MAP, read off the 160-word listing:
       $s1 = d (param 4)      $s3 = x       $s5 = x2     $s0 = k, then t2
       $fp = c (param 3)      $s4 = y       $s6 = y2     $s2 = t1
       $v1 = h                $t0 = t, spilled to 0x10($sp), reloaded at 148
       $a0/$a1 = p/b, spilled to their home slots 0x50/0x54($sp)
       $s7 = THE NINTH VALUE: set to 0 at word 23 in the first gate's branch
             delay slot, saved at 0x44($sp), restored at word 158, NEVER READ.
   Eight callee-saved registers carry live values; $s7 is a ninth that does
   not.  Its presence is what denies `t' a callee-saved register, and `t's
   spill is what frees `reorg' to fill the word-15 load-delay slot with the
   `c' parameter copy instead of a `nop'.

   MEASURED ON THIS BODY FROM EARLIER SESSIONS.  None is a price from a clean
   body -- the fault is live in all of them, so re-price anything kept.
     | `s16 *t1' DECLARED BEFORE `s16 *t2'                   | 160 |  29 |
     | x and y declared before their copies (y, x, y2, x2)   | 160 |  32 |
     | ONE local per c byte -- no `x2'/`y2' at all           | 160 |  68 |
     | `s32 x2'/`s32 y2' instead of `u8'                     | 155 |  87 |
     |   -- a WIDE copy is propagated away entirely; cse's   |     |     |
     |   make_regs_eqv never equates a subreg set, so only   |     |     |
     |   a NARROWING copy survives to the allocator          |     |     |
     | `s16 x2'/`s16 y2'                                     | 155 |  87 |
     | `u16 x2'/`u16 y2'                                     | 159 |  93 |
     | `u8 x'/`u8 y' with `s32 x2'/`s32 y2'                  | 158 |  77 |
     | `zz' as 24 bytes instead of 16                        | 160 |  60 |
     | `zz' as 8 bytes                                       | 160 |  64 |
     | `d[0x6D] -= 1' moved BEFORE func_800C77D0             | 161 |  26 |
     |   -- costs a WORD, so the decrement is after the call |     |     |
     |   and reorg lifts its `sb' into the delay slot        |     |     |
     | NOT MEASURABLE: `t' dropped, `d - 0x20' written       | 160 |  24 |
     |   inline at both calls -- cse keeps one pseudo either |     |     |
     |   way                                                 |     |     |
     | NOT MEASURABLE: func_8009B4B0's addends swapped to    | 160 |  24 |
     |   `*t1 + x' -- the emitted `addu' operand order does  |     |     |
     |   not follow the source here, and the target's        |     |     |
     |   `addu $a1, $s3, $a1' is still 2 rows                |     |     |

   DECLARATIONS
   s32 func_800A44E0(u16, u16, s16, u32);
   u8 *func_8009B4B0(u8 *, u16, u16);
   s32 func_800A5690(void);
   s32 func_800C77D0(void *, u8 *, s16, s32);
   END DECLARATIONS

   `func_800C7930' is ALREADY DECLARED in ovl_dng_b28.c with its real
   4-argument prototype, and so are func_800A2B5C, func_800BCB04,
   func_80047784, func_800A4ACC, D_80083462, D_80083228, D_80174558,
   D_8006CCD8 and D_8006CCE8.  The `func_800C7930_5' alias this park used to
   declare is DELETED -- removing it leaves all 37 other bodies in the unit at
   0 differing, verified.
*/
s32 func_b28_801720EC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;
    s16 *t2;
    s16 *t1;
    s32 x;
    s32 y;
    u8 x2;
    u8 y2;
    s32 k;
    s32 h;
    s32 rz;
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
    t1 = &D_8006CCD8[k];
    t2 = &D_8006CCE8[k];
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
    func_800A4ACC(d);
    func_800C77D0(t, (u8 *)b, 8, 0x300 + ((rz - (rz + rz)) + rz));
    d[0x6D] -= 1;
    return 1;
}
