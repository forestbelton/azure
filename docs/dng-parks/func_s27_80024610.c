/* PARK CLOSED -- func_s27_80024610 LANDED AT 233/233, 0 DIFFERING.
   agent-h328, 2026-11-27.  The body below IS the landing and is the one in
   the agent's unit copy; this file is kept only so the measurement history
   is not lost, and it can be deleted once the body is integrated into
   csrc/ovl_dng_s27.c.  Park history: agent-h196 at 235 words / 44 aligned,
   agent-h324 at 233 / 6, closed here at 233 / 0.

   GATE: ovlverify over all ELEVEN definitions in ovl_dng_s27, named literally
   on the command line (cfuncs describe_functions: 11 definitions;
   describe_stubs: 1 remaining stub, func_s27_80024E64, which is not mine and
   is subtracted), with `func_s27_80024610' asserted present in that
   DEFINITION list by name.  11 names, 11 rows, every row 0 differing:
   func_s27_80024050 39/0, func_s27_800240EC 36/0, func_s27_8002417C 31/0,
   func_s27_800241F8 58/0, func_s27_800242E0 87/0, func_s27_8002443C 117/0,
   func_s27_80024610 233/0, func_s27_800249B4 96/0, func_s27_80024B34 84/0,
   func_s27_80024C84 92/0, func_s27_80024DF4 28/0.  aligndiff 233/233, 0
   aligned differences, 0 in every partition.  relcand ok (2 data symbols, 4
   calls).  jtcheck 0 tables for this function -- it owns no jump table, the
   unit's only table belongs to the still-stubbed func_s27_80024E64, so the
   table-owner rule does not apply and no standalone arm-order compile was
   needed.  declcheck 0 warnings.  clang-format leaves the file untouched.
   relocheck NOT RUN (it needs a build).

   ==== THE ONE LINE THAT CLOSED IT

       a5 = (long *)&sp->unk_DC;

   a named local for the SECOND RotTransPers call's second argument.  It is
   not an allocation fact and it buys no movable: `a5' never appears in
   loop.c's movable list at all, and the hoisted set in the preheader is
   unchanged, which is why the word count stays 233.  What it does is take ONE
   INSN OUT OF THE SPAN between the FOURTH argument's address set and that
   pseudo's last use, so its `m->lifetime' drops from 13 to 12 and it fails
   move_movables' gate (loop.c:1730)

       threshold * savings * m->lifetime  >=  insn_count

   at 14 * 1 * 12 = 168 < 176, where before it passed at 14 * 1 * 13 = 182.
   The third argument's named local `a4' keeps lifetime 15 and still passes at
   17 * 1 * 15 = 255 >= 176.  Net: 0x1F800084 is hoisted and spilled to
   0x20($sp) and reloaded at both calls, and 0x1F800088 stays in the loop in
   $s0 -- which is the ROM's assignment and the exact inverse of what
   agent-h324's 6-row body produced.  Dump-verified on a onefunc probe:
   `Insn 267: regno 103 (life 15), savings 1  moved to 522' and
   `Insn 277: regno 191 (life 12), savings 1 not desirable'.

   The gate's own constants, read from this compiler rather than assumed:
   `threshold = (loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)' (loop.c:631)
   which is 29 here because the loop contains calls, `threshold -= 3' after
   each success (loop.c:1818, :2003), `m->savings = n_times_used[regno]'
   (loop.c:893) and `m->lifetime = uid_luid[regno_last_uid] -
   uid_luid[regno_first_uid]' (loop.c:891).

   ==== WHY agent-h324's SIX ROWS WERE ONE LUID AND NOT AN ALLOCATION

   This answers the question that park left open, which it framed as
   "NOT ESTABLISHED: which pass decides the exchange", and it also answers the
   cell it named as the obvious next one ("I did not sweep the ARGUMENT
   EVALUATION ORDER").  The answer is that argument order matters, but through
   LIFETIME rather than through RTL position:

   argument register $a3 is loaded AFTER $a2 (`load_register_parameters' walks
   the arguments in ascending index), so the pseudo holding an INLINE FOURTH
   argument address always lives exactly ONE LUID longer than an inline THIRD
   argument's would -- its last use is the `(set (reg $a3) ...)' of the second
   call instead of the `(set (reg $a2) ...)' one insn earlier.  Measured on
   this body, from the loop dumps of four spellings:

       named as arg3   life 15      named as arg4   life 16
       inline as arg3  life 12      inline as arg4  life 13

   and at the threshold the address reaches, 14 * 13 = 182 >= 176 MOVES while
   14 * 12 = 168 < 176 STAYS.  That one LUID is the whole of the park's
   residue.  It is also why the park's asymmetry looked inexplicable: naming
   `a4 = &sp->unk_88' leaves the inline arg3 at life 12 so it never moves
   (6 rows, the right structure and the wrong roles), while naming
   `a4 = &sp->unk_84' leaves the inline arg4 at life 13 so it DOES move
   (103 rows, both addresses hoisted).  The deciding pass is loop.c's
   `move_movables' -- not `allocno_compare', not local-alloc and not the
   scheduler.  The park was right to rule allocation priority out on the
   declaration-permutation test.

   ==== A DEDUCTION THAT WAS WRONG, WITH ITS PROOF LEFT STANDING

   RETRACTED: mid-session I deduced that the original must have had
   `insn_count >= 183', on the grounds that any extra movable would add an
   instruction to the preheader while the park's 233/6 body's preheader is
   byte-identical to the ROM's (its only non-loop row is word 12's immediate).
   The PREMISE is correct and useful -- it is what ruled out the
   buy-a-fifth-movable route below, which does cost a preheader word -- but
   the CONCLUSION was wrong, because I had assumed the gate could only be
   failed through `threshold' or `insn_count'.  It can be failed through
   `m->lifetime', and that is source-reachable.  `insn_count' is 176 and did
   NOT move under any of the seven spellings measured here, so had the
   deduction been right the body would have been unreachable.

   ==== MEASURED AND REJECTED, all from the park's 233-word body

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | the park's body (`a4 = &sp->unk_88', arg3 inline)     |  233  |   6  |
   | `a4 = &sp->unk_84', arg4 inline, nothing else         |  233  | 103  |
   | + `s32 gw = g' read at the shift and both colour       |  234  |  13  |
   |   stores.  This DOES flip the roles, by the other      |       |      |
   |   route: it gives insn 84's `zero_extend(g)' -- a      |       |      |
   |   LONE movable with no `forces' partner -- a lifetime  |       |      |
   |   of 41, so it moves, arg3 then moves at threshold 14  |       |      |
   |   and arg4 fails at threshold 11 (11*13 = 143 < 176).  |       |      |
   |   Costs one word: the hoisted zero_extend becomes a    |       |      |
   |   real `andi $s7, $v0, 0xff' in the preheader, where   |       |      |
   |   combine folds it into the `sll' if it stays in the   |       |      |
   |   loop.  Residue moves entirely into words 7..34.      |       |      |
   | + the same with `gw' at the colour stores only         |  234  |  13  |
   |   -- BIT-IDENTICAL to the row above: ONE non-result    |       |      |
   | + `u8 gw' instead of `s32 gw'                          |  237  |  68  |
   | + both call results carried in locals and stored after |  234  |   5  |
   |   the second call.  Reaches lifetime 12 the same way   |       |      |
   |   `a5' does and has ZERO register rows, but the        |       |      |
   |   carrier costs a `move s0,v0' because the first       |       |      |
   |   result then lives across the second call.           |       |      |
   | + only the first result carried                        |  234  |   5  |
   | + `s32 k0..k3' locals for the four (t[i] * w) >> 8     |  232  | 147  |

   MEASURED AND FREE, so NOT a reason this lands: `(long *)' casts rather than
   `(s32 *)' on all four RotTransPers pointer arguments -- 233 / 0 either way.
   `(long *)' is kept because it is the house idiom (85 call sites in csrc/
   against 15) and because it clears declcheck's six `incompatible pointer
   type' warnings against psyq's
   `long RotTransPers(SVECTOR *, long *, long *, long *)'.

   THE MOVABLE LIST, for the next body in this family.  From
   tools/cdkgcc -da on a onefunc probe of the landed body:

     Loop from 53 to 499: 176 real insns.
     Insn  75: regno 112 (life  1) li 4, setlen            not desirable
     Insn  80: regno 113 (life  1) li 0x52, setcode        not desirable
     Insn  84: regno 114 (life  1) zero_extend(g)          not desirable
     Insn  88: regno 117 (life  1) li 0x80808081, the /255 not desirable
     Insn 102: regno 122 (life  2) (s32)w, sll 16          not desirable
     Insn 103: regno 121 (life  1) (s32)w, sra 16          not safe
     Insn 120: regno 129 (life 18) high(D_s27_8002588C)    MOVED
     Insn 121: regno 128 (life 17) lo_sum, forces 120      MOVED
     Insn 181: regno 146 (life 21) (s32)h, sll 16          MOVED
     Insn 182: regno 145 (life 20) (s32)h, sra 16          MOVED
     Insn 267: regno 103 (life 15) a4 = &sp->unk_84        MOVED
     Insn 277: regno 191 (life 12) inline &sp->unk_88      not desirable
     Insn 367: regno 218 (life 49) li 0x00FFFFFF, addPrim  MOVED
     Insn 375: regno 223 (life 47) li 0xFF000000, addPrim  MOVED

   Note that a movable printed with a `forces' partner moves as a PAIR, so any
   attempt to buy exactly one extra move has to pick a LONE insn: the
   zero_extend at 84 is the only reachable one here, and two extra moves would
   drop arg3's threshold to 11 where 11 * 15 = 165 < 176 and arg3 fails too
   (which is what the park's one-statement `u = (g << 16) / 255' row at 233 /
   181 is: three extra moves, threshold 8, both addresses fail).

   ==== CARRIED FROM THE PARK UNCHANGED AND NOT RE-MEASURED HERE

   The `uu = u' carrier with its `u = uu' restore (the conjunction that gives
   the `$a3' copy AND the dying-at-the-multiply property `combine_regs' needs);
   the two-statement `u = g << 16; u = u / 255;' form; the `gg = &D_80083160'
   pointer local before the loop, which deletes insn 59's `high' movable and
   is what produces the ROM's three-word in-loop `lui'/`addiu %lo'/`lw 0x0'
   addressing instead of the folded two-word form; `m0'/`m1' as locals with
   the multiply and the shift split into two statements each; the chained
   `sp->unk_68 = sp->unk_70 = e;'; and the signature, which the three landed
   callers func_s27_800249B4, func_s27_80024B34 and func_s27_80024C84 are
   built against.  I touched no prototype, no arity, no alias, no `const', no
   width and no shared struct field; the only type change is the `(long *)'
   casts and the two locals' `long *' declarations, which are local to this
   body and measured free.

   NO DEVICES.  Every statement is plain C: no `__asm__', no phantom zero, no
   `do { } while (0)', no `if (1)'.  I would call `a5' plain source rather
   than a device or macro residue -- naming the second projection's output
   vector is the more natural C of the two -- but that is an inference about
   the original and is NOT ESTABLISHED.

   DECLARATIONS
   typedef struct UnkDngS14LineSP
   {
       u8 pad_00[0x18];
       u8 *unk_18;
       u8 pad_1C[0x48];
       u16 unk_64;
       u16 unk_66;
       u16 unk_68;
       u8 pad_6A[0x2];
       u16 unk_6C;
       u16 unk_6E;
       u16 unk_70;
       u8 pad_72[0x12];
       s32 unk_84;
       s32 unk_88;
       u8 pad_8C[0x28];
       s32 unk_B4;
       u8 pad_B8[0x20];
       u16 unk_D8;
       u16 unk_DA;
       u16 unk_DC;
       u16 unk_DE;
       u8 pad_E0[0x14];
       s32 unk_F4;
       s32 unk_F8;
   } UnkDngS14LineSP;
   void func_80067F20(u32 *, s32, s32, s32, s32);
   extern u8 D_s27_8002588C[];
   END DECLARATIONS
*/
s32 func_s27_80024610(u8 *p, UnkVec *b, u8 *c, s16 w, s32 e, s32 *t, u8 g, s16 h)
{
    UnkDngS14LineSP *sp = (UnkDngS14LineSP *)0x1F800000;
    Unk80083160 *gg = &D_80083160;
    LINE_G2 *q;
    u8 *dm;
    s32 i;
    s32 j;
    s32 u;
    s32 uu;
    s32 m0;
    s32 m1;
    long *a5;
    long *a4;

    sp->unk_18 = D_80083160.unk_00 + 0xB0;
    sp->unk_68 = sp->unk_70 = e;
    for (i = 0xF; i >= 0; i--)
    {
        q = *(LINE_G2 **)(gg->unk_00 + 0x8D0);
        *(LINE_G2 **)(gg->unk_00 + 0x8D0) = q + 1;
        setlen(q, 4);
        setcode(q, 0x52);
        u = g << 16;
        u = u / 255;
        uu = u;
        j = i + h;
        u = u * D_s27_8002588C[j % 16];
        m0 = u >> 18;
        q->g0 = g;
        q->r0 = m0;
        q->b0 = m0;
        u = uu;
        u = u * D_s27_8002588C[(j + 1) % 16];
        m1 = u >> 18;
        q->g1 = g;
        q->r1 = m1;
        q->b1 = m1;
        sp->unk_64 = *(u16 *)((u8 *)b + 0x2) + ((t[i] * w) >> 8);
        sp->unk_6C = *(u16 *)((u8 *)b + 0x2) + ((t[i + 1] * w) >> 8);
        sp->unk_66 = *(u16 *)((u8 *)b + 0x6) + ((t[i + 17] * w) >> 8);
        sp->unk_6E = *(u16 *)((u8 *)b + 0x6) + ((t[i + 18] * w) >> 8);
        a4 = (long *)&sp->unk_84;
        a5 = (long *)&sp->unk_DC;
        sp->unk_F4 = RotTransPers((SVECTOR *)&sp->unk_64, (long *)&sp->unk_D8, a4,
                                  (long *)&sp->unk_88);
        sp->unk_F8 = RotTransPers((SVECTOR *)&sp->unk_6C, a5, a4, (long *)&sp->unk_88);
        q->x0 = sp->unk_D8;
        q->y0 = sp->unk_DA;
        q->x1 = sp->unk_DC;
        q->y1 = sp->unk_DE;
        sp->unk_B4 = (sp->unk_F4 + sp->unk_F8) / 2;
        if ((u32)sp->unk_B4 < 0x1E0)
        {
            addPrim(sp->unk_18 + sp->unk_B4 * 4, q);
            dm = *(u8 **)(gg->unk_00 + 0x8D0);
            *(u32 *)(gg->unk_00 + 0x8D0) = (u32)dm + 0xC;
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim(sp->unk_18 + sp->unk_B4 * 4, dm);
        }
    }
    return 0;
}
