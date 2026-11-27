/* func_s56_8002616C -- ovl_dng_s56, 218 words.
   NOW 218 WORDS / 9 ALIGNED DIFFERENCES (agent-h311, 2026-11-26).  Was
   216 words (TWO SHORT) / 21 rows.  **BOTH MISSING WORDS ARE FOUND AND THE
   WORD COUNT IS NOW EXACT.**  One source change did it; the body below is
   that body.  dngfam: one-member family.

   GATE, 2026-11-26: ovlverify over all 21 bodies this unit defines, named
   explicitly on the command line, with this body spliced -- 21 names, 21
   rows, `func_s56_8002616C' asserted present in the DEFINITION list by name,
   every other body 0 differing.  The unit's other two parks (func_s56_8002401C,
   func_s56_80025AD8) were NOT touched and are still INCLUDE_ASM stubs in that
   copy.  relocheck NOT RUN (it needs a build).  Arm order: this body owns no
   jump table, so the table caveat does not apply.

   *** USES CONSTANT-BASE ADDRESSING: the 0x1F800000 scratchpad throughout,
   and `*(u32 *)0x1F800020 = (u32)ot' is an ABSOLUTE store that gas expands
   through $at.  ovlverify's masked mode cannot see a displacement off a
   constant base, so every figure below is from aligndiff; ovlverify reads
   218/218 with 11 masked for the same body. ***

   ==== THE CHANGE, AND WHY IT IS ONE CHANGE AND NOT THREE

   THE SetPolyFT4 ARGUMENT GOES THROUGH THE SAME `u8 *d' THAT CARRIES THE
   ARM-2 UV BASE, ASSIGNED `d = t' AT THE END OF **BOTH** ARMS, WITH
   `SetPolyFT4(d)' IN THE JOIN BLOCK.

   That single spelling closes three of the four clusters the old header
   listed, because it does three things at once:

   (a) `addu $a0, $s0, $zero' IS DUPLICATED INTO BOTH ARMS (target rows 82 and
       127) and the merged `jal' in the join block gets a NOP delay slot
       (target row 137).  In arm 1 the duplicate costs NOTHING -- it displaces
       a load-delay `nop' the candidate had at row 76 -- and in arm 2 it is a
       real extra word.  That is the FIRST missing word.
       **cse CANNOT FORWARD `t' INTO THE CALL because the join block has two
       predecessors and therefore starts a new cse extended basic block.**
       Measured both ways, AND PROVEN FREE BY A COMPILE rather than by a
       matching row count: `d = t; SetPolyFT4(d);' written INSIDE each arm is
       **BYTE-IDENTICAL to plain `SetPolyFT4(t);' duplicated in both arms**
       -- a standalone `tools/cdkgcc -O2 -G8 -Iinclude -Ipsyq/include -Icsrc
       -S' of the two emits the same 267 lines for this function, md5
       c30f85ef30bf913dbebc1d86cd4d4920 both ways, where the old park body is
       272 lines / b59ef8f1 and the kept body 268 / 45ba6153.  So cse really
       does forward `t' into the call and the copy really does die: both cells
       are 217 words / 16 rows and they are the SAME 217 words.  With the call
       in the JOIN block it is 218 / 9.
       The old header's reading of this cluster as "the prologue/arm-1
       scheduling of the 0x808080 constant" was a symptom, not the cause.

   (b) `d' now has THREE SETS (arm 1 `d = t', arm 2 `d = D_80027374', arm 2
       `d = t'), so `reg_n_sets[d] != 1' and **`init_alias_analysis' refuses to
       record a `reg_known_value' for it** (sched.c:414 wants a REG_EQUAL note
       AND `reg_n_sets == 1').  `canon_rtx' therefore leaves `d' a REGISTER
       instead of folding it to `(symbol_ref "D_80027374")', and
       `memrefs_conflict_p' can no longer prove the arm-2 UV loads disjoint
       from the four `sp->unk_70[k]' corner stores.  The true dependence comes
       back, the first `lhu 0x4($a0)' is pinned BELOW all four stores, its
       load-delay slot has nothing left to fill it, and that `nop' is the
       SECOND missing word (target row 97).

   (c) The five register rows and four insert/delete rows of the old cluster 3
       were all derivative of (b): with the `lhu' hoisted, its result lived
       across two stores and pushed the 0x400040 constant out of $v1 into $a1.

   **THE MECHANISM IN (b), STATED SO IT TRANSFERS.**  A load off a pointer
   local whose only set is a symbol address is a CONSTANT address as far as
   `memrefs_conflict_p' is concerned, and the last clause of that function --
   `if (CONSTANT_P (y)) return rtx_equal_for_memref_p (x, y) && ...' -- proves
   a CONST_INT base and a SYMBOL_REF base DISJOINT.  So a scratchpad store at
   a fixed numeric address and a load off a single-set symbol pointer have NO
   dependence, in either direction, no matter how they are spelled.  This is
   NOT the `MEM_IN_STRUCT_P' / `fixed_scalar_and_varying_struct' escape; both
   exclusion clauses of `true_dependence' fail here (neither MEM is in a
   struct, both addresses canonicalise to constants) and `memrefs_conflict_p'
   is the whole gate.
   **RETRACTED, with its proof left standing:** the old header's "I could not
   find a spelling that stops the scheduler hoisting arm 2's `lhu 0x4($a0)'
   -- `((u16 *)d)[0x2]' (array ref, MEM_IN_STRUCT_P) measures the identical 21
   rows, so `true_dependence' is not the handle".  `true_dependence' IS the
   handle; the array-ref measurement is correct and inert because
   MEM_IN_STRUCT_P is the wrong conjunct.  **The handle is `reg_n_sets' on the
   BASE, not the flag on the MEM.**  Verified against the `.sched' dump: in
   the old body the `lhu' insn's LOG_LINKS are `(insn_list 198 (nil))' -- the
   address insn ONLY, with no edge to the four corner stores.
   Why arm 1 always matched: its equivalent base is the PARAMETER `b', which
   has no REG_EQUAL note, so it was varying all along.

   ==== WHAT IS LEFT -- 9 ROWS, 0 WORDS, TWO CLUSTERS, BOTH SCHEDULE

   partition: 1 register-only, 0 immediate, 0 opcode, 8 position.

   (1) THE PROLOGUE PARAMETER-COPY ORDER -- 5 rows (built 3, 4; target 6, 7;
       row 19).  The target copies $a1->$s4 (row 4), $a2->$s2 (row 6) and
       sinks the $a0->$s5 copy into PushMatrix's delay slot (row 19); the
       candidate copies $a0 first and sinks $a2.  CONFIRMED from the listing
       that $s4 = w, $s2 = b, $s5 = yoff.
       MECHANISM, as far as I established it: at sched2 each parameter copy
       anti-depends on its own prologue save, so the three copies are a
       priority-2 group while the saves are priority 1; within the group
       `rank_for_schedule' falls through to INSN_LUID, which is the PARAMETER
       DECLARATION ORDER (yoff, w, b).  The HIGHEST LUID is picked first and
       therefore EMITTED LAST, which puts `b' in the delay slot -- the
       candidate's behaviour.  The target needs `yoff' to outrank the other
       two, and the parameter order (a0=yoff) forbids giving it the highest
       LUID.  **NOT ESTABLISHED: whether the target gets there through
       `rank_for_schedule's CLASS test against `last_scheduled_insn' or
       through a priority I have not accounted for.  I did not read .sched2
       for block 0.  Treat the LUID account above as an ASSUMPTION.**
       NOT the parameter order, NOT allocation (the assignment is identical in
       both streams), NOT a source-text question I could find.

   (2) THE D_80027374 ADDRESS PAIR'S POSITION -- 4 rows (built 88, 89; target
       91, 92).  A pure rotation: built emits
         [lui $a0, addiu $a0] [li 0x40, sw 0x78, lui 0x400000] sw 0x70 sw 0x80 sw 0x88
       and the target
         [li 0x40, sw 0x78, lui 0x400000] [lui $a0, addiu $a0] sw 0x70 sw 0x80 sw 0x88
       -- the pair three slots later, nothing else moved.
       MECHANISM: read off the `.sched' trace for this body.  The pair and the
       four corner stores are ALL priority 1, so they are ONE group, and
       `schedule_select' picks within a group by LARGEST `potential_hazard'
       (sched.c), which for the r3000 `memory' unit is 2 for a load, 1 for a
       store and 0 for ALU.  **AN ALU INSN THEREFORE CAN NEVER BE PICKED
       AHEAD OF A READY STORE IN THE SAME PRIORITY GROUP, whatever its LUID**
       -- the trace shows the pair sorted to `ready[0]' by LUID at T-51 and
       then losing to `insn 188 has a greater potential hazard'.  So the pair
       can only be picked earlier if it is in a HIGHER priority group, or if
       the stores are not ready.  Its priority is 1 because `lui'->`addiu'
       costs 0 on this machine.
       **NOT ESTABLISHED: how the target gets the stores out of the way at
       that cycle.  I did not find it.  This is the honest open question.**

   ==== CELLS MEASURED THIS PASS (aligndiff; built/target words)

   | cell                                                    | w   | rows |
   |---------------------------------------------------------|-----|------|
   | the old park body                                       | 216 |  21  |
   | +  `SetPolyFT4(t)' written at the end of BOTH arms      | 217 |  16  |
   | +  `d = t; SetPolyFT4(d);' INSIDE each arm (cse kills)   | 217 |  16  |
   | +  `d = t' in both arms, `SetPolyFT4(d)' in the JOIN     | 218 |   9  |

   The middle two rows are the same 16 and the same 5 fixed rows: both get the
   duplicated `addu' (word 1) and NEITHER gets the dependence (word 2).  Only
   the join-block call gets both, because only it keeps the copy alive.

   ==== WHAT THIS PARK'S OLD SWEEP HELD CONSTANT

   Every one of the old header's 14 facts varies the TEXT of an address or a
   statement's position.  All of them hold fixed the one thing that mattered:
   **that each pointer local has exactly ONE set.**  `reg_n_sets' is the axis,
   and it is invisible to a spelling sweep because it is a property of the
   whole function, not of the expression under test.  The old header's own
   closing line -- "`-da' on arm 2, or the permuter" -- named the dump but not
   the quantity to read in it.

   ==== FACTS THAT HOLD (all from the old header, none re-swept, do not undo)
   * `verts = *(u32 *)((u8 *)g + 0x1E4)' AS A PLAIN CAST, not `g->unk_1E4': 15 rows.
   * THE MATRIX TRANSLATION ZEROS FIRST, THE ROTATION VECTOR SECOND AND
     DESCENDING.  Part of the same 15.
   * THE PRIM IS A `u8 *t' WITH PLAIN CASTS AND BYTE ARRAY REFS, NOT A
     `POLY_FT4 *': 215 words / 65 rows through members.
   * `*(u32 *)(t + 0x4) = 0x808080' IS THE LAST STORE OF ARM 1: ~10 rows.
   * EACH COORDINATE FIXUP'S SUBTRACTION NEEDS ITS OWN BLOCK-SCOPE `s32 k':
     one expression is 8 rows AND 2 extra words; a function-scope `k' reused
     eight times exchanges $v0/$v1 across sixteen rows.
   * `t = t + 0x28;' MUST BE ITS OWN STATEMENT after PopMatrix: 5 rows.
   * the four corner vz seeds are written DESCENDING (unk_70[3] first).

   ==== NEXT STEPS, IN ORDER
   * Cluster (2) first: it is 4 rows and one rotation.  Read `.sched' for
     block 2 of THIS body and find why the target's four corner stores are not
     ready (or are blocked) at the cycle the address pair is emitted.  Do NOT
     sweep the sum's spelling or the stores' order -- the stores already come
     out in the target's order.
   * Cluster (1): read `.sched2' for block 0 before writing any C, and settle
     whether the three parameter copies differ in PRIORITY or only in LUID.
   * Do NOT re-measure: MEM_IN_STRUCT_P on the arm-2 UV loads, the arm-2
     corner-store order, the sum groupings, or `SetPolyFT4' duplicated inside
     the arms.  All four are in the table above or retracted.

   DECLARATIONS
   typedef struct UnkDng2616CSP
   {
       u8 pad_00[0x20];
       u8 *unk_20;
       u8 pad_24[0x4];
       SVECTOR unk_28;
       u8 pad_30[0x34];
       s32 unk_64;
       s32 unk_68;
       s32 unk_6C;
       SVECTOR unk_70[4];
       s32 unk_90;
       s32 unk_94;
   } UnkDng2616CSP;
   extern u8 D_80027374[];
   extern u32 D_800273A8;
   END DECLARATIONS
*/
void func_s56_8002616C(s32 yoff, u8 *w, u8 *b, u8 *ot)
{
    UnkDng2616CSP *sp = (UnkDng2616CSP *)0x1F800000;
    Unk80083160 *g = &D_80083160;
    u8 *t;
    u8 *d;
    u32 verts;

    t = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    *(u32 *)0x1F800020 = (u32)ot;
    verts = *(u32 *)((u8 *)g + 0x1E4);
    PushMatrix();
    sp->unk_6C = 0;
    sp->unk_68 = 0;
    sp->unk_64 = 0;
    sp->unk_28.vz = 0;
    sp->unk_28.vy = 0;
    sp->unk_28.vx = 0;
    RotMatrix(&sp->unk_28, (MATRIX *)0x1F800050);
    SetTransMatrix((MATRIX *)0x1F800050);
    SetRotMatrix((MATRIX *)0x1F800050);
    sp->unk_70[3].vz = 0x800;
    sp->unk_70[2].vz = 0x800;
    sp->unk_70[1].vz = 0x800;
    sp->unk_70[0].vz = 0x800;
    if (b != NULL)
    {
        *(u32 *)&sp->unk_70[0] = *(u32 *)(*(u16 *)(b + 0x0) * 8 + verts);
        *(u32 *)&sp->unk_70[1] = *(u32 *)(*(u16 *)(b + 0x2) * 8 + verts);
        *(u32 *)&sp->unk_70[2] = *(u32 *)(*(u16 *)(b + 0x4) * 8 + verts);
        *(u32 *)&sp->unk_70[3] = *(u32 *)(*(u16 *)(b + 0x6) * 8 + verts);
        *(u32 *)(t + 0xC) = *(u32 *)(b + 0x8);
        *(u32 *)(t + 0x14) = *(u32 *)(b + 0xC);
        *(s16 *)(t + 0x1C) = *(u16 *)(b + 0x12);
        *(s16 *)(t + 0x24) = *(u16 *)(b + 0x14);
        *(u32 *)(t + 0x4) = 0x808080;
        d = t;
    }
    else
    {
        *(u32 *)&sp->unk_70[0] = 0;
        *(u32 *)&sp->unk_70[1] = 0x40;
        *(u32 *)&sp->unk_70[2] = 0x400000;
        *(u32 *)&sp->unk_70[3] = 0x400040;
        d = D_80027374;
        *(s16 *)(t + 0x16) = *(u16 *)(d + 0x4);
        *(s16 *)(t + 0xE) = *(u16 *)(d + 0x6);
        t[0xC] = t[0x1C] = d[0x8];
        t[0x14] = t[0x24] = d[0x8] + d[0xA];
        t[0xD] = t[0x15] = d[0x9];
        t[0x1D] = t[0x25] = d[0x9] + d[0xB];
        t[0x5] = t[0x6] = t[0x4] = *(u8 *)&D_800273A8 * 0x80 / 0xF0;
        d = t;
    }
    SetPolyFT4(d);
    RotTransPers4(&sp->unk_70[0], &sp->unk_70[1], &sp->unk_70[2], &sp->unk_70[3],
                  (s32 *)(t + 0x8), (s32 *)(t + 0x10), (s32 *)(t + 0x18),
                  (s32 *)(t + 0x20), &sp->unk_90, &sp->unk_94);
    {
        s32 k;

        k = *(u16 *)(t + 0x8) - 0xA0;
        *(s16 *)(t + 0x8) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x18) - 0xA0;
        *(s16 *)(t + 0x18) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x10) - 0xA0;
        *(s16 *)(t + 0x10) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x20) - 0xA0;
        *(s16 *)(t + 0x20) = *(u16 *)w + k;
    }
    {
        s32 k;

        k = *(u16 *)(t + 0xA) - 0x78;
        *(s16 *)(t + 0xA) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x12) - 0x78;
        *(s16 *)(t + 0x12) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x1A) - 0x78;
        *(s16 *)(t + 0x1A) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    {
        s32 k;

        k = *(u16 *)(t + 0x22) - 0x78;
        *(s16 *)(t + 0x22) = k + (*(u16 *)(w + 0x2) + yoff);
    }
    AddPrim(sp->unk_20, t);
    PopMatrix();
    t = t + 0x28;
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)t;
}
