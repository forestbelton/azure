/* func_s72_800251F4 -- ovl_dng_s72 -- PARKED at 277 words / 18 aligned rows.

   WHAT IT DOES.  The thrown object's impact burst: four times over, allocate a
   0x212 node driven by func_s72_80025088 and registered against
   func_s72_80025034, seed its payload's 0x78-tick fuse and a rand()&1 phase,
   dress the slot (0x20 at +0x10, 0xC raised in +0x14, 0x1000 scales), publish
   (x, y, z) jittered by rand()&0x3F into the new node's vector, cast the
   ground record under (x, y) with this unit's func_s72_80024064 and copy that
   0x18-byte polygon record into the node at +0x52, then pick a random quarter
   of the record's UV rectangle (a min/max over u0/u2 and v0/v1, a rand()&3
   quadrant index, a signed /4 step), write the four corner SVECTORs at
   +0x4A..+0x60 as rand()&3 plus a per-axis bias, paint the four colour words
   0x80808080, seed the +0x16/+0x18/+0x1A rotation from rand()&0xFFF and the
   +0x7C..+0x84 velocity from scaled rand()&0x7FFF draws, and hand the slot to
   func_8003DB94 against D_800DE870.

   NO TWIN.  dngcallee and dngtwin find nothing; written from the listing with
   this unit's own landed func_s72_8002626C (the n->unk_08-read-inline fact),
   func_s72_800244BC (the 0x212 spawn head) and func_s72_80025CE8 (the
   s16-loop-counter idiom) as the sources of spelling.

   ===================================================================
   agent-h312, 2026-11-26.  STILL 277 / 18, BODY UNCHANGED.  **MECHANISM (a)
   IS RETRACTED -- `adjust_priority' NEVER FIRES ON THAT SUBTRACTION -- AND
   THE "ONE CAUSE WITH TWO PRESENTATIONS" IS RETRACTED TOO: THE POSITION ROW
   AND THE 16 REGISTER ROWS ARE INDEPENDENT.**  Every measurement in this
   header stands; three of its conclusions do not.  Read this first.

   (1) RETRACTED: "the subtraction's destination is a single-set pseudo that is
   still live, so `adjust_priority' boosts it to max_priority".  **The
   subtraction's destination has TWO SETS, so `birthing_insn_p' returns 0 and
   `adjust_priority' cannot reach the boost at all.**  `birthing_insn_p'
   (sched.c) returns `reg_n_sets[i] == 1' and nothing else, and the `n_deaths'
   switch above it is dead code (its own comment says REG_DEAD notes are
   removed before it runs), so `case 0' + `birthing_insn_p' is the only path.
   Proof, from `-da' on a single-function probe of THIS body:
     * `.regmove' (the dump sched1 reads) has exactly two sets of the axis-2
       dividend, `(insn 294 (set (reg:SI 172) (minus 94 95)))' and
       `(insn 300 (set (reg:SI 172) (plus (reg 172) 3)))';
     * the second set is `expand_inc (t1, abs_d - 1)' from `expand_divmod'
       (expmed.c:3021) -- `copy_to_mode_reg' then `expand_inc' means the
       dividend temp is ALWAYS multi-set for a signed power-of-two divide, in
       every spelling, so this retraction is not specific to the park body.

   (2) WHAT THE POSITION ROW REALLY IS, read off the scheduler's own trace.
   Both insns are at PRIORITY 1 and the choice is the LUID tie-break, settled
   in the batch brief.  `.sched' block 10 prints:

       ;; insn[ 247]: priority = 1   (the `b = lo' copy)
       ;; insn[ 294]: priority = 1   (the axis-2 `subu')
       ;; ready list at T-9: 294 (1) 247 (1), now 294 247

   `rank_for_schedule' therefore falls through priority (equal) and class
   (both are class 3 against insn 259, which is `b + jp*w' and has no link to
   294) to `INSN_LUID (tmp) - INSN_LUID (tmp2)'.  `.regmove' has 247 at line
   585 and 294 at line 660, so LUID(294) > LUID(247): 294 sorts to `ready[0]',
   is picked first, becomes the tail, and is EMITTED LAST.  **To get the
   target's order the `b = lo' copy must have the HIGHER LUID, i.e. the axis-2
   subtraction must come EARLIER in the RTL than `b = lo'.**  Neither priority
   nor class can be used instead: max class is 3 and 294 has no dependence on
   anything scheduled before it.

   (3) THE HOIST AXIS IS MEASURED AND CLOSED -- TWO SPELLINGS, BOTH
   BYTE-IDENTICAL TO THE PARK.  This is the axis the park's table never had:
   it varied WHICH locals carry the dividend, never WHERE the subtraction is
   written.

   | cell                                                        |  w  | rows |
   | PARK                                                        | 277 |  18  |
   | A: per-axis `dv'/`dv2', `dv2 = hi2 - lo2' hoisted above     | 277 |  18  |
   |    `b = lo' (`w2 = dv2 / 4' left at the axis-2 position)    |     |      |
   |    -- BYTE-IDENTICAL to PARK                                |     |      |
   | B: one shared `d' (the park's "shared dividend" row)        | 278 |  14  |
   | C: shared `d' AND `d = hi2 - lo2' hoisted above `b = lo'    | 278 |  14  |
   |    -- BYTE-IDENTICAL to B                                   |     |      |

   **The hoist is inert because the subtraction is RE-SITED back down to the
   divide.**  `expand_divmod' emits `t1 = copy_to_mode_reg (op0)' immediately
   before the compare, and the dividend's setter is then folded into that copy
   -- so the `minus' ends up wherever the DIVISION statement is, not where the
   assignment is written.  Cell A shows this for a single-set local (combine
   substitutes), cell C shows it still happens for a MULTI-SET shared local
   (visible in `.flow': axis 2's `(set 103 (minus 94 95))' is gone, `(insn 295
   (set (reg:SI 171) (minus 94 95)))' is in the copy's place, and the copy
   itself is `(note 298 NOTE_INSN_DELETED)').  There is no basic-block boundary
   available between the two -- the only label in that window is the axis-1
   divide's, and putting the subtraction above it emits the `subu' around word
   114 instead of 126 -- so **hoisting cannot lower that LUID and the axis is
   spent.**

   (4) RETRACTED: "all 18 rows are ONE cause with two presentations".  **Cell
   B closes 14 of the 16 register rows WHILE THE POSITION ROW REMAINS** (the
   `subu' is still emitted after `b = lo', at built 128 against target 126).
   With a shared dividend, `j' = `$a0', `jp' = `$v1', `w'/`w2' = `$v0' and
   `k2' = `$a2' all become the target's -- the entire 118-125 / 135-145 block
   of register rows disappears -- and the transposition is untouched.  So the
   register permutation does NOT follow from the transposition, and a future
   agent can work the two halves separately.

   (5) AND THE PARK OVERSTATES CELL B.  "the four SCRATCH registers then match
   the target exactly" is not what it measures.  Cell B is 278 / 14 and its
   residue is:
     * ONE extra word, `move a1,v1' at 115 -- the surviving
       `copy_to_mode_reg';
     * the dividend's own register still wrong (`subu v1,...' + `addiu a1,v1,3'
       against the target's `subu $a1,...' + `addiu $a1,$a1,3');
     * **THREE CALLEE-SAVED REGISTERS PERMUTED**, which the park does not
       mention at all: `hi'/`hi2'/`lo2' come out `$s5'/`$s6'/`$s4' where the
       target has `$s6'/`$s4'/`$s5' (rows 94, 97, 105, 109, 111, 147).
   So cell B trades 14 register rows for 1 word + 6 callee-saved rows + the
   same position row.  It is a better STARTING POINT than the park body but it
   is not "registers correct, one word long".

   (6) WHERE CELL B's EXTRA WORD COMES FROM, exactly, because it is the one
   word between 278 and 277.  Axis 2 costs nothing and axis 1 costs one word,
   and the asymmetry is already present in `.flow' -- i.e. BEFORE combine runs:
   for axis 1, cse has propagated the shared local `(reg 103)' into the `bgez'
   AND into the `+3' insn (both read 103, not the divide temp 157), so 103 and
   157 are live simultaneously over [236,240] and the copy `(insn 236 (set
   (reg:SI 157) (reg/v:SI 103)))' can never be tied away; for axis 2 the same
   pass instead rewrote the `minus' to set the divide temp directly and deleted
   the copy.  **So the word is not `expand_divmod's fault but cse's choice of
   which member of the equivalence class to propagate, and it is decided before
   combine.**  If that one word can be removed, cell B is the 277-word body to
   work from.

   WHAT MY SWEEP HELD CONSTANT.  I varied only (i) whether the dividend is a
   named local, (ii) per-axis vs shared, and (iii) WHERE the dividend
   assignment is written relative to `b = lo'.  I did NOT vary: the two
   `volatile' gates (both kept -- and note the park never priced ONE gate
   volatile and the other not, which would be 276 words, so that cell is still
   open), the `(s16)' cast, the `j'/`b' copies, the `jp'/`w' sharing, the
   declaration order, the four corner stores, the colour block, the velocity
   stores, the prologue or the tail.

   GATE, agent-h312, 2026-11-26: `cfuncs' reports 21 DEFINITIONS and 1 stub
   (func_s72_800247C0, the unit's other park) in the spliced copy, and
   func_s72_800251F4 IS in the named set.  `ovlverify' over all 21 names
   written literally on the command line -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800251F4 at 18 (masked).  The same 20 names
   on committed `csrc/ovl_dng_s72.c' are 20 rows all `0 differing', so the
   CHANGED-ROW SET IS EMPTY apart from the body under test.  The standalone
   `onefunc' probe reproduces 277 / 18 with the same partition and the same
   rows as the real unit, so every dump cited above is from the compilation
   being matched.  No prototype, arity, alias, `const' or width was touched,
   and no shared struct field.  relocheck NOT RUN (it needs a build).
   `parkcheck.py --splice' NOT RUN at the time of writing; see the hand-back.

   ===================================================================

   THE WORD COUNT IS EXACT.  277 candidate words against 277 target words, and
   every instruction outside a 30-word window (rows 114..146, the two UV-axis
   arithmetic blocks) is bit-identical.  relcand: ok, 1 data symbol, 27 calls.
   declcheck: clean.

   | spelling                                              | words | rows |
   | as written below                                       |  277  |  18  |
   | the two min/max gates read NON-volatile                |  275  |  26  |
   | one shared dividend local `d = hi - lo; w = d / 4'     |  278  |  14  |
   | per-axis `dv'/`dv2' dividend locals                    |  277  |  18  |
   | no `jp' local, `(j + 1)' inline, `w' per axis           |  277  |  29  |
   | no `jp', `w' SHARED between the axes                    |  277  |  21  |
   | `jp' per axis instead of shared                        |  277  |  29  |
   | `w' shared and `jp' shared                             |  277  |  21  |
   | no `j' copy and no `b' copy (b2/j2 per axis)           |  273  |  35  |
   | `b' single-set with a second local for the accumulate   |  275  |  32  |
   | `hi'/`lo' updated in place instead of `b'               |  271  |  73  |
   | `b = lo' before `j = k'                                |  277  |  18  |
   | `w' computed after `j'/`b'                             |  277  |  89  |
   | `b' then `w' then `j'                                  |  278  |  44  |
   | `j'/`b'/`w' last                                       |  277  |  97  |
   | lo2/hi2 declaration order swapped                      |  277  |  25  |
   | k/k2 as `s16'                                          |  277  |  18  |
   | `jp' as `s16'                                          |  277  |  29  |
   | `b' as `s16'                                           |  273  |  64  |
   | the first gate as `q[0x44] < q[0x3A]'                  |  277  |  22  |
   | `x - 0x20 + (rand() & 0x3F)' without the `(s16)' cast  |  277  |  28  |
   | the min/max arms reached by explicit `goto'            |  275  |  26  |
   | a `uv = q + 0x3A' pointer local for the gates          |  278  |  25  |

   FOUR MEASURED FACTS THAT HOLD.

   (1) THE `(s16)' CAST ON `x - 0x20' IS LOAD-BEARING, 10 ROWS.  The target
   emits `addiu $v1, $fp, -0x20' BEFORE the `andi' that masks the rand draw,
   i.e. the tree is PLUS(PLUS(x, -32), r).  Written `x - 0x20 + (rand() &
   0x3F)' fold's associate rule (fold-const.c, the PLUS arm) rewrites it as
   PLUS(PLUS(x, r), -32) and the constant folds into the LAST addiu instead of
   the first.  `(s16)(x - 0x20) + (rand() & 0x3F)' blocks the association and
   the narrowing costs nothing because the result is stored as a halfword.

   (2) BOTH MIN/MAX GATES MUST BE WRITTEN `q[hi_off] > q[lo_off]', NOT
   `q[lo_off] < q[hi_off]' -- 4 rows.  Same `sltu', but the operands are
   evaluated in SOURCE order, so the `>' form loads +0x3A first, which is what
   the target does.

   (3) `jp = j + 1' MUST BE A SEPARATE SHARED LOCAL AND `w' MUST BE PER AXIS.
   This is a CONJUNCTION and a one-at-a-time sweep cannot find it: w-shared /
   no-jp is 21, w-per-axis / no-jp is 29, w-per-axis / jp-per-axis is 29, and
   only w-per-axis / jp-SHARED reaches 18.  The mechanism is sched.c's
   `adjust_priority': a single-set pseudo whose dest is still live gets
   `birthing_insn_p' and its priority raised to max_priority, and because
   sched1 builds the block backwards that means it is EMITTED LAST.  With `w'
   per axis the `sra' is boosted and lands after the `move'/`addiu' pair the
   way the target has it; with `jp' shared its `addiu' is NOT boosted and so
   does not overtake the `sra'.

   (4) THE `j = k' AND `b = lo' COPIES ARE REQUIRED AND THEY COST TWO WORDS
   EACH.  `j' and `b' must be SHARED across the two axes, i.e. multi-set, so
   local-alloc.c's `combine_regs' refuses to tie them (a pseudo that "dies more
   than once" has reg_qty -1) and the `addu $a0, $s1, $zero' / `addu $v1, $s3,
   $zero' copies the target has survive.  Written per axis they are single-set,
   cse propagates through them and the body comes out FOUR WORDS SHORT at 273.

   WHAT IS LEFT, AND THE DIAGNOSIS.  All 18 rows are inside the two UV
   arithmetic blocks and they are ONE cause with two presentations:

     (a) a single sched1 TRANSPOSITION.  The target emits the second axis's
         `subu $a1, $s4, $s5' BEFORE the first axis's `addu $v1, $s3, $zero'
         (`b = lo'); this body emits them the other way round.  Mechanism,
         read off sched.c: the subtraction's destination is a single-set pseudo
         that is still live, so `adjust_priority' boosts it to max_priority and
         the backward scheduler places it first, i.e. emits it LAST.  `b' is
         multi-set (fact 4) so its copy is never boosted.  THE ONLY SPELLING
         THAT UN-BOOSTS THE SUBTRACTION IS A SHARED DIVIDEND LOCAL, and that
         costs exactly one word: `expand_divmod' (expmed.c:3021) does
         `t1 = copy_to_mode_reg (compute_mode, op0)' unconditionally for a
         signed power-of-two divide, and with a multi-set `op0' the copy is in
         a different basic block from one of its sets, so combine_regs cannot
         tie it and the `move' survives.  That branch measures 278 / 14 -- the
         four SCRATCH registers then match the target exactly and the body is
         one word long.  Read it as evidence that the mechanism is right and
         the spelling is not.

     (b) a four-register SCRATCH permutation that follows from (a).  This body
         puts (hi-lo) in $v1, jp in $a0, j in $a1, (hi2-lo2) in $a2 and k2 in
         $a3 -- six scratch quantities.  The target puts jp in $v1, j in $a0,
         k2 in $a2 and BOTH subtraction temps in $a1 -- five, because its two
         dividend ranges are disjoint and get the same register.  Every
         callee-saved register already matches (q=$s0, r/k=$s1, n=$s2, lo=$s3,
         hi2=$s4, lo2=$s5, hi=$s6, 0x80=$s7, x=$fp) and so does the frame.

     DECLARATION ORDER IS EXHAUSTED AS AN AXIS: five permutations (w/b/j, jp
     first, w2 adjacent, k2 before k, lo2/hi2) all measure identically at 18,
     which by docs/matching-levers.md's rule puts allocation priority out and
     the cause in the arithmetic or the statement order.

   THE `volatile' GATE IS A DEVICE AND IT IS WORTH TWO WORDS.  The target
   reloads BOTH bytes inside the fall-through arm of each min/max gate even
   though the gate's own loads are still available; this body cannot reproduce
   that without stopping cse from recording them.  cse1's basic block ends only
   at a CODE_LABEL (cse.c, `cse_end_of_basic_block') or a NOTE_INSN_LOOP_END,
   and the fall-through arm has neither, so with plain reads cse rewrites the
   arm's `lbu' as a `move' and reorg then fills the branch's delay slot with
   it: 275 words / 26 rows.  Ruled out as legal spellings, all measured:
   `*(u8 *)(q + K)' against `q[K]' (identical trees -- build_array_ref on a
   pointer is build_indirect_ref of a PLUS, so MEM_IN_STRUCT_P is not set
   either way and cse's exp_equiv_p compares addresses only); the arms reached
   by an explicit `goto' with a `<=' gate (275 / 26, cse still unifies); and a
   `uv = q + 0x3A' pointer local for the gate, which DOES defeat cse1 -- both
   arms reload -- but combine then folds `uv' through `q = (u8 *)n + 0x20' to
   base $s2 where the target has base $s0, and the surviving `addiu' makes it
   278 words / 25 rows.  If a legal spelling exists it has to keep base $s0.

DECLARATIONS
s32 rand(void);
UnkNode *func_8003FC64(s32);
void func_8003DB94(void *, void *, s32);
extern u8 D_800DE870[];
typedef struct UnkDngS72Poly
{
    s16 m[12];
} UnkDngS72Poly;
END DECLARATIONS
*/
void func_s72_800251F4(u8 *p, s16 x, s16 y, s16 z)
{
    UnkNode *n;
    u8 *q;
    u8 *r;
    u8 *e;
    s16 i;
    s32 lo;
    s32 hi;
    s32 hi2;
    s32 lo2;
    s32 k;
    s32 k2;
    s32 w;
    s32 b;
    s32 j;
    s32 w2;
    s32 jp;

    for (i = 0; i < 4; i++)
    {
        n = func_8003FC64(0x212);
        if (n != NULL)
        {
            q = (u8 *)n + 0x20;
            *(s16 *)(q + 0x28) = 0x78;
            *(s16 *)(q + 0x2C) = rand() & 0x1;
            n->unk_10 = (u32)func_s72_80025088;
            func_8004491C(n, (u32)func_s72_80025034);
            r = (u8 *)n->unk_0C;
            *(s16 *)(r + 0x10) = 0x20;
            *(u16 *)(r + 0x14) |= 0xC;
            *(s16 *)((u8 *)n->unk_08 + 0x2) = (s16)(x - 0x20) + (rand() & 0x3F);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = (s16)(y - 0x20) + (rand() & 0x3F);
            *(s16 *)((u8 *)n->unk_08 + 0xA) = z;
            e = func_s72_80024064((u16)x, (u16)y, z);
            *(UnkDngS72Poly *)((u8 *)n + 0x52) = *(UnkDngS72Poly *)e;
            /* DEVICE: the two `volatile' reads keep cse1 from recording the
               gate's bytes, so both arms reload them the way the target does.
               Worth 2 words -- without it the body is 275 / 26.  The legal
               spellings ruled out are listed in the header. */
            if (*(volatile u8 *)(q + 0x3A) > *(volatile u8 *)(q + 0x44))
            {
                lo = q[0x44];
                hi = q[0x3A] + 1;
            }
            else
            {
                lo = q[0x3A];
                hi = q[0x44] + 1;
            }
            if (*(volatile u8 *)(q + 0x3B) > *(volatile u8 *)(q + 0x3F))
            {
                lo2 = q[0x3F];
                hi2 = q[0x3B] + 1;
            }
            else
            {
                lo2 = q[0x3B];
                hi2 = q[0x3F] + 1;
            }
            k = rand() & 0x3;
            k2 = rand() & 0x3;
            w = (hi - lo) / 4;
            j = k;
            b = lo;
            jp = j + 1;
            q[0x3E] = b + jp * w - 1;
            q[0x3A] = b + jp * w - 1;
            b = b + j * w;
            q[0x46] = b;
            q[0x44] = b;
            w2 = (hi2 - lo2) / 4;
            j = k2;
            b = lo2;
            jp = j + 1;
            q[0x47] = b + jp * w2 - 1;
            q[0x3F] = b + jp * w2 - 1;
            b = b + j * w2;
            q[0x45] = b;
            q[0x3B] = b;
            r = (u8 *)n->unk_0C;
            *(s16 *)(r + 0x1E) = 0x1000;
            *(s16 *)(r + 0x1C) = 0x1000;
            *(s16 *)(q + 0x4A) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x4C) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x4E) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x50) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x52) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x54) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x56) = (rand() & 0x3) - 5;
            *(s16 *)(q + 0x58) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x5A) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x5C) = (rand() & 0x3) + 1;
            *(s16 *)(q + 0x5E) = (rand() & 0x3) - 2;
            *(s16 *)(q + 0x60) = (rand() & 0x3) + 1;
            q[0xE] = 0x80;
            q[0xD] = 0x80;
            q[0xC] = 0x80;
            q[0x12] = 0x80;
            q[0x11] = 0x80;
            q[0x10] = 0x80;
            q[0x16] = 0x80;
            q[0x15] = 0x80;
            q[0x14] = 0x80;
            q[0x1A] = 0x80;
            q[0x19] = 0x80;
            q[0x18] = 0x80;
            *(s16 *)(r + 0x16) = rand() & 0xFFF;
            *(s16 *)(r + 0x18) = rand() & 0xFFF;
            *(s16 *)(r + 0x1A) = rand() & 0xFFF;
            *(s32 *)(q + 0x7C) = ((rand() & 0x7FFF) - 0x4000) * 32;
            *(s32 *)(q + 0x80) = ((rand() & 0x7FFF) - 0x4000) * 32;
            *(s32 *)(q + 0x84) = ((rand() & 0x7FFF) - 0x6000) * 64 - 0x20000;
            *(s32 *)(q + 0x90) = 0x10000;
            r[0xE] = 0x80;
            r[0xD] = 0x80;
            r[0xC] = 0x80;
            func_8003DB94(r, D_800DE870, 0);
        }
    }
}
