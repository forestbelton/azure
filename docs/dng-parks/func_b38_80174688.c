/* LANDED.  func_b38_80174688, csrc/ovl_dng_b38.c, agent-h333 (after
   agent-h399, after agent-h225), 2026-11-27.

   TARGET 245 words, CANDIDATE 245 words, 0 DIFFERING, `aligndiff
   --breakdown' 0 register-only, 0 immediate/displacement, 0 opcode,
   0 position, 0 branch displacement.  Was 245 / 27 on arrival (and
   244 / 33 before that).  1 member, 245 words (dngfam.py).  NOT a table
   owner.  This park is kept as the record of the closure; the body below is
   the landed one and splices clean.

   TWO INDEPENDENT FAULTS, AND THE PAIR PRICES ADDITIVELY.  Measured on the
   one-function standalone (onefunc.py) and every figure re-measured in the
   real unit:

       | body as h399 parked it                              | 245 | 27 |
       | + the block move spelled `memcpy', nothing else      | 245 |  2 |
       | + `i = 1' hoisted above `hy', nothing else           | 245 | 25 |
       | + BOTH                                               | 245 |  0 |

   FAULT 1 -- 25 ROWS.  THE WHOLE-STRUCT ASSIGNMENT GIVES THE COPY'S SOURCE
   `MEM_IN_STRUCT_P', WHICH TURNS OFF THE ALIAS CHECK AGAINST EVERY `rec'
   STORE AND LETS THE MOVE FLOAT TO THE TOP OF THE BLOCK.  `memcpy' DOES NOT.
   One line:

       *(SVECTOR *)(rec + 0x10) = *(SVECTOR *)(q + 0xC);     245 / 27
       memcpy(rec + 0x10, q + 0xC, 8);                       245 /  2

   Both emit the IDENTICAL eight-instruction unaligned `movstrsi'
   (`lwl'/`lwr' x2 + `swl'/`swr' x2 -- `rec' is a `u8' array, alignment 1),
   so this is not an alignment or expansion difference.  It is a DEPENDENCE
   difference, and it is read off the compiler, not inferred:

     * cdk-gcc-b18/sched.c:835 `true_dependence' returns a conflict only if
       `memrefs_conflict_p' says so AND NEITHER of two escapes fires.  The
       second escape is

           ! (MEM_IN_STRUCT_P (x) && rtx_addr_varies_p (x)
              && GET_MODE (x) != QImode
              && GET_CODE (XEXP (x, 0)) != AND
              && ! MEM_IN_STRUCT_P (mem) && ! rtx_addr_varies_p (mem))

     * with the struct assignment, `x' is the copy's source
       `*(SVECTOR *)(q + 0xC)'.  cdk-gcc-b18/expr.c:5343-5351 sets
       `MEM_IN_STRUCT_P' on an INDIRECT_REF when the address tree's top node
       is a PLUS_EXPR **or `AGGREGATE_TYPE_P (TREE_TYPE (exp))'** -- and
       SVECTOR is an aggregate, so the flag is set NO MATTER how the cast is
       spelled.  `q' is a pointer local, so `rtx_addr_varies_p (x)' is 1, and
       the mode is BLKmode, not QImode.  `mem' is a pending write
       `*(s16 *)(rec + 0x8)': a cast INDIRECT_REF with a NOP_EXPR on top, so
       the flag is CLEAR, and a frame-based address, so it does not vary.
       Every clause holds -- THE ESCAPE FIRES AND THERE IS NO DEPENDENCE.
     * `memcpy''s MEMs are not `MEM_IN_STRUCT_P' (the corpus already had this
       from func_s67_80024C50), so the escape's first clause fails,
       `memrefs_conflict_p' decides, the two bases are the frame and a
       pseudo, that is a conflict, and the copy is PINNED after every `rec'
       store that precedes it.

   AND THAT IS WHY h399's FOUR STATEMENT-ORDER PERTURBATIONS WERE ALL INERT.
   With no dependence the five preceding stores and the copy are ranked by
   PRIORITY, which statement order does not change.  With the dependence they
   all feed the copy, their priorities tie, and `rank_for_schedule' falls
   through to `INSN_LUID' -- so source order becomes load-bearing and the
   target's stores come out in EXACT source order (0x32, 0x30, 0x28, 0x2C,
   0x34, copy, 0x40, 0x42).  The park's own listing transcription already
   showed that and it is the tell: a block whose stores are in exact source
   order is a block whose stores are dependence-chained.

   FAULT 2 -- 2 ROWS, AND IT IS THE SAME LUID RULE.  `i = 1' and
   `hy = mx.h.vy' are independent and adjacent, and the target emits `i = 1'
   FIRST.  Higher LUID is picked first and emitted LAST, so the target's
   `i = 1' must be EARLIER in its source than `hy'.  Hoisting the for-init
   out of the `for' closes it:

       hy = mx.h.vy;  for (i = 1; i >= 0; i--)        245 /  2 (with memcpy)
       i = 1;  hy = mx.h.vy;  for (; i >= 0; i--)     245 /  0

   RETRACTED from this park, with its proofs left standing:

     * "WHAT IS LEFT: 27 ROWS, ONE FAULT, AND IT IS THE BLOCK MOVE'S
       POSITION" -- it was TWO faults, 25 + 2, and the second is 60 words
       away in the emit-loop preheader.  The 13-deletion/13-insertion count
       and the one opcode row were correct readings of fault 1 alone.
     * "THE UNTRIED CLASS ... give the move's DESTINATION or `q' a base whose
       value `memrefs_conflict_p' cannot resolve -- the corpus's A SECOND SET
       ON A POINTER LOCAL ... composition".  The direction was RIGHT and the
       lever was one step off: the escape is checked BEFORE
       `memrefs_conflict_p' matters, so the thing to change was not the
       address but `MEM_IN_STRUCT_P' on one side of it.  NOT TRIED, so not
       disproved.
     * the ASSUMPTION "the target's position is plausibly a SCHED2
       consequence of the allocation rather than a sched1 choice, and h225's
       whole `-da' .sched analysis of insn 116 may be about the wrong pass"
       is WRONG IN ITS CONCLUSION: the fault is a sched1 dependence and the
       `$t0'-carries-three-values reading was a post-allocation symptom of
       it, not a cause.  The `$t0' reading itself stands as a reading.
     * h399's re-priced table (all four perturbations 245 / 27) stands, and
       so does its conclusion that the cause is not in those six statements'
       ORDER.  It was in one statement's SPELLING.

   STILL STANDING, all re-confirmed at 245 / 0: the third union view as plain
   `u16' members buying the `lhu' for the two vy inserts (the one-word fault
   h399 closed; the bit-field spelling is 248 / 41); the `s32' bit-field view
   plus the `s32 w' whole-word view for the compares, the seed and the
   whole-half stores; `hy = mx.h.vy' as an explicit local; `Unk80083160 *g =
   &D_80083160' as a VAR_DECL; the emit loop's arm 1 writing the COLOUR pair
   before the ZERO pair while arm 0 keeps the opposite order; `q = p' being
   load-bearing; and the BLKmode reconciliation (a two-halfword struct is
   forced into memory as a STANDALONE type, not as a view inside a union
   whose other member sets the alignment).

   WHAT I DID NOT ESTABLISH.  I did not read a `.sched' dump for this body at
   all: the mechanism above is from the compiler SOURCE plus the 2x2
   measurement, and the claim that the five stores' priorities TIE under the
   new dependence is an INFERENCE from the emitted source order, not
   something I read out of a ready list.  The pass is sched1 because
   `true_dependence' is sched's and the escape is in sched.c, but I did not
   confirm from a dump that sched1 rather than sched2 is where the order is
   fixed.

   UNIT GATE (agent h333): 30 definitions and 1 INCLUDE_ASM stub
   (func_b38_80172494, not this one), the two sets disjoint,
   func_b38_80174688 asserted present in the DEFINITION list by name;
   ovlverify over all 30 names written literally on the command line -> 30
   rows, ALL 30 at `0 differing' with candidate words == target words.
   `ovlverify --raw' on this body: every masked word is a relocation -- four
   `lui'/`addiu' pairs for the one data symbol D_80083160, six `jal's and two
   local `j's -- which matches relcand.py's `ok (1 data symbols, 6 calls)',
   so `memcpy' did NOT become a call.  declcheck: clean.  clang-format:
   0 replacements.

   DONORS, unchanged: csrc/ovl_dng_s68.c func_s68_80024B20 supplied the chain
   walk, the `u8 rec[0x20]' record type and the `q = p' alias split;
   csrc/ovl_dungeon_800D50FC.c func_800D5AC0 supplied the DR_MODE idiom.  AND
   THE DECISIVE SPELLING WAS IN THIS UNIT ALL ALONG: the landed 122-word
   func_b38_80173F0C builds the same func_800DBA90 record and writes both its
   8-byte copies as `memcpy(rec + 0x10, p + 0xC, 8)'.  Reading the in-unit
   sibling for spellings, which the brief says to do, was worth 25 rows here.

   RESOLVED NAMES (splat/common_syms.txt): func_80065420 is RotTransPers,
   func_80066708 is SetPolyG4, func_80066640 is SetSemiTrans, func_80066460
   is GetTPage.  func_80067F20 has no library name and is declared in
   include/structs.h:2067.  `addPrim' is psyq/include/libgpu.h:246.

   DECLARATIONS
   typedef union UnkDngB38XY
   {
       s32 w;
       struct
       {
           s32 vx : 16;
           s32 vy : 16;
       } h;
       struct
       {
           u16 vx;
           u16 vy;
       } u;
   } UnkDngB38XY;
   END DECLARATIONS

   func_8004491C, func_80067F20, D_80083160 and `memcpy' all come from
   include/structs.h / common.h and need no unit-local declaration; the
   landed func_b38_80173F0C in this unit already calls `memcpy'.  SetPolyG4,
   SetSemiTrans, GetTPage, RotTransPers, POLY_G4, DR_MODE and SVECTOR come
   from the psyq headers through common.h. */
s32 func_b38_80174688(u8 *p)
{
    Unk80083160 *g = &D_80083160;
    SVECTOR v[2];
    u8 rec[0x20];
    UnkDngB38XY xy;
    s32 w;
    u8 *q;
    UnkNode *n;
    POLY_G4 *t;
    DR_MODE *dm;
    UnkDngB38XY mn;
    UnkDngB38XY mx;
    s32 hy;
    s32 dep;
    s32 i;

    while (1)
    {
        q = p;
        w = 8;
        for (i = 1; i >= 0; i--)
        {
            v[i].vx = w;
            if (i != 0)
            {
                v[i].vx = -w;
            }
            v[i].vy = v[i].vz = 0;
        }
        *(s16 *)(rec + 0x8) = *(s16 *)(rec + 0xA) = 0;
        *(u8 **)(rec + 0x4) = *(u8 **)rec = (u8 *)v;
        *(s16 *)(rec + 0xC) = -g->unk_C8;
        memcpy(rec + 0x10, q + 0xC, 8);
        *(s16 *)(rec + 0x18) = 2;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
        mn.h.vx = mn.h.vy = 30000;
        mx.h.vx = mx.h.vy = -30000;
        for (i = 1; i >= 0; i--)
        {
            dep = RotTransPers(&v[i], (long *)&xy, (long *)&w, (long *)&w) - 4;
            if (mx.h.vx < xy.h.vx)
            {
                mx.h.vx = xy.h.vx;
            }
            if (xy.h.vx < mn.h.vx)
            {
                mn.h.vx = xy.h.vx;
            }
            if (mx.h.vy < xy.h.vy)
            {
                mx.h.vy = xy.u.vy;
            }
            if (xy.h.vy < mn.h.vy)
            {
                mn.h.vy = xy.u.vy;
            }
        }
        if ((u32)dep < 0x1E0)
        {
            w = (mx.h.vx + mn.h.vx) >> 1;
            i = 1;
            hy = mx.h.vy;
            for (; i >= 0; i--)
            {
                t = (POLY_G4 *)*(u32 *)(g->unk_00 + 0x8D0);
                *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x24;
                if (i != 0)
                {
                    *(u32 *)&t->r0 = *(u32 *)&t->r1 = *(u32 *)(q + 0x58);
                    *(u32 *)&t->r2 = *(u32 *)&t->r3 = 0;
                    t->x2 = t->x3 = mx.w;
                    t->x0 = t->x1 = w;
                }
                else
                {
                    *(u32 *)&t->r0 = *(u32 *)&t->r1 = 0;
                    *(u32 *)&t->r2 = *(u32 *)&t->r3 = *(u32 *)(q + 0x58);
                    t->x0 = t->x1 = mn.w;
                    t->x2 = t->x3 = w;
                }
                SetPolyG4(t);
                SetSemiTrans((u8 *)t, 1);
                t->y0 = t->y2 = 0;
                t->y1 = t->y3 = hy;
                addPrim((u32 *)(g->unk_00 + 0xB0) + dep, t);
            }
            dm = (DR_MODE *)*(u32 *)(g->unk_00 + 0x8D0);
            *(u32 *)(g->unk_00 + 0x8D0) = (u32)dm + 0xC;
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim((u32 *)(g->unk_00 + 0xB0) + dep, dm);
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
