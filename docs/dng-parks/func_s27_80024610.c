/* PARK: func_s27_80024610, csrc/ovl_dng_s27.c, agent-h196, 2026-11-25.
   ADVANCED 2026-11-27 by agent-h324 (working dir scratch/azure-dng/agent-h407):
   235 words / 44 ALIGNED -> 233 words / 6 ALIGNED, and the body below is
   REPLACED.

   TARGET 233 words. BEST BUILT 233 words -- WORD-EXACT -- 6 ALIGNED
   DIFFERENCES (tools/decomp/aligndiff.py --breakdown), partition

     4 register-only, 2 immediate/displacement, 0 opcode, 0 position

   and 0 branch displacements. aligndiff prints its own note on this body:
   "right word count, no opcode and no position rows -- this body is
   STRUCTURALLY COMPLETE and its whole residue is allocation."

   1 member, 233 words (dngfam.py). No jump table (JTCHECK: the only table in
   ovl_dng_s27 belongs to func_s27_80024E64). relcand.py: ok, 2 data symbols,
   4 calls. The three bodies that CALL this one -- func_s27_800249B4,
   func_s27_80024B34, func_s27_80024C84 -- all LANDED at 0 differing against
   the signature below, so the prototype is settled and only this body is
   open. NOTHING IN THE SIGNATURE WAS TOUCHED, and no declaration outside this
   park was added or changed.

   WHAT IT DOES. Sixteen semi-transparent LINE_G2 primitives, i from 0xF down
   to 0. Each takes two consecutive entries of the caller's 34-word sin/cos
   table (t[i], t[i+1] for x; t[i+17], t[i+18] for y), scales them by the s16
   `w', offsets them by the UnkVec's +0x2/+0x6, projects both endpoints
   through the 0x1F800000 scratchpad with two RotTransPers calls, colours
   both ends from D_s27_8002588C's byte ramp indexed `(i + h) % 16' and
   `(i + h + 1) % 16' scaled by `((g << 16) / 255 * ramp) >> 18', and -- when
   the averaged z is under 0x1E0 -- addPrims the line and a fresh DR_MODE
   (GetTPage(0, 1, 0, 0)) into D_80083160.unk_00 + 0xB0.

   THE SIGNATURE, which the three landed callers are built against:
     s32 func_s27_80024610(u8 *p, UnkVec *b, u8 *c, s16 w, s32 e,
                           s32 *t, u8 g, s16 h);
   Parameters 1 (`p') and 3 (`c') ARE NEVER READ -- $a0 is overwritten by
   %hi(D_80083160) in the second word and $a2 is never saved -- but all three
   callers pass their own first three parameters through unchanged, so they
   are in the list. Parameter 7 is `u8' (`lbu 0x68($sp)', then `g << 16' as a
   bare `sll'); parameter 8 is `s16' (a plain HImode load is `lhu' on this
   target whatever the sign, so the callee cannot tell you -- the USE at
   `i + h' is `sll 16' / `sra 16', and `u16' there gives `andi 0xFFFF' and
   leaves all three callers 2 words short, which is how they landed).

   ===================================================================
   WHAT IS LEFT: ONE SYMMETRIC EXCHANGE, SIX ROWS, AND NOTHING ELSE
   ===================================================================

   The entire residue at 233 / 6:

     X   12   12 80024640  ori t0,t0,0x88      | ori $t0, $t0, (0x1F800084 & 0xFFFF)
     X  124  124 80024800  addiu s0,s2,132     | addiu $s0, $s2, %lo(D_1F800088)
     R  125  125 80024804  move a2,s0          | addu $a3, $s0, $zero
     R  127  127 8002480C  lw a3,32(sp)        | lw $a2, 0x20($sp)
     R  136  136 80024830  lw a3,32(sp)        | lw $a2, 0x20($sp)
     R  137  137 80024834  move a2,s0          | addu $a3, $s0, $zero

   THE TWO SCRATCHPAD ARGUMENT ADDRESSES HAVE EXCHANGED ROLES. Both bodies do
   the same two things: one address is hoisted by loop.c into the preheader,
   materialised as an `li' (lui/ori) and SPILLED to 0x20($sp), reloaded at
   each call; the other stays block-local in $s0 and is copied into its
   argument register. They disagree about WHICH:

     target        0x1F800084 (arg3) is the hoisted-and-spilled `li';
                   &sp->unk_88 (arg4) is the $s0 block-local
     this body     0x1F800088 (arg4) is the hoisted-and-spilled `li';
                   &sp->unk_84 (arg3) is the $s0 block-local

   132 is 0x84, so the two `immediate' rows are just the two constants, and
   the four register rows are the resulting $a2/$a3 exchange at the two calls.
   SIX ROWS, ONE DECISION, NO WORD.

   AND THE SWAP IS NOT AN ALLOCATION PRIORITY. Per the brief's rule, the
   declaration order was permuted first: moving `s32 *a4;' from last in the
   declaration list to second (immediately after `sp') measures IDENTICALLY --
   233 / 6 with the same partition -- so `allocno_compare' is out and the
   cause is in the statement shape.

   WHAT DECIDES IT, AND WHY THE OBVIOUS INVERSION IS POISONED.
   THE NAMED LOCAL BECOMES THE HOISTED-AND-SPILLED ONE. `a4 = &sp->unk_88;'
   makes 0x1F800088 the loop invariant loop.c moves; the inline
   `&sp->unk_84' at both calls is then NOT a movable at all and local-alloc
   gives it $s0. So the apparent fix is to name the OTHER one -- and that
   costs 97 rows, for a reason that has nothing to do with allocation:

   | which address is the named local      | words | rows | loop dump          |
   | `a4 = &sp->unk_88;' (the body below)  |  233  |   6  | IC 176, 7 moves,   |
   |                                       |       |      | NO life-13 movable |
   | `a3 = &sp->unk_84;', arg4 inline      |  233  | 103  | IC 176, 8 moves,   |
   |                                       |       |      | insn 274 life 13   |
   |                                       |       |      | MOVED              |
   | both named, `a3' assigned first       |  233  | 103  | IC 176, 8 moves    |
   | both named, `a4' assigned first       |  233  |  99  | IC 176, 8 moves    |
   | `a3' named, arg4 as `a3 + 1'          |  233  | 103  | IC 176, 8 moves    |
   | `a3' named, `a4' named with a SECOND  |  233  | 103  | IC 176, 8 moves    |
   |   non-consecutive set (to disqualify  |       |      |                    |
   |   it from move_movables)              |       |      |                    |
   | `a4' assigned at the LOOP TOP instead |  233  |  17  | IC 176, 7 moves    |
   |   of immediately before the calls     |       |      | (12 position rows) |

   Naming `&sp->unk_84' removes ITS movable but leaves arg4's inline address
   as one, it moves, and that is the N=4 threshold cascade described below --
   72 register rows of wake. Every attempt to suppress arg4's movable while
   naming arg3 (a derived `a3 + 1', a second set, naming both) lands back on
   the same 99-103, so this is not a one-dimensional search. THE NEXT STEP IS
   TO FIND WHAT MAKES 0x1F800084 THE INVARIANT WITHOUT NAMING IT, or to accept
   that the exchange is the last fact and attack it from the argument
   EVALUATION ORDER (gcc evaluates the fourth argument first, so the named
   local's RTL position relative to the third argument's is a lever I did NOT
   sweep -- NOT ESTABLISHED, stated as the open question).

   MEASURED AND REJECTED FOR THE SPILLED CONSTANT'S SPELLING:
   | arg3 as the integer constant `(s32 *)0x1F800084', which is   | 232 |  96 |
   |   literally what the target's `li' is, arg4 inline           |     |     |
   | ... plus the `a4' local kept                                 | 232 |  96 |
   Both lose a word and 90 rows. An `li' in the listing is NOT evidence the
   source wrote an integer constant here; it is what loop.c produces when it
   hoists a `(plus (reg) (const_int))' whose base is itself a constant.

   ===================================================================
   HOW THE 38 ROWS CLOSED: TWO FAULTS, AND NEITHER WAS WHAT THE PARK
   SAID
   ===================================================================

   Each row is measured from the body on the row above it.

   | change (cumulative)                               | words | rows | partition      |
   | the park body as committed 2026-11-25             |  235  |  44  | 27r 2i 3o 12p  |
   | + m0/m1 as TWO statements each                    |  230  |  32  | 19r 2i 2o  9p  |
   |   (`m0 = u * ramp[...]; m0 = m0 >> 18;')          |       |      |                |
   | + m1 written through `u' instead of its own local |  229  |  24  | 13r 3i 2o  6p  |
   |   (`u = u * ramp[...]; m1 = u >> 18;')            |       |      |                |
   | + an explicit `uu' carrier AND an explicit        |  231  |   9  |  1r 2i 2o  4p  |
   |   `u = uu;' restore between the two multiplies    |       |      |                |
   | + `Unk80083160 *gg = &D_80083160' for the in-loop |  233  | 103  | 72r 4i 1o 26p  |
   |   reads (word-exact, allocation destroyed)        |       |      |                |
   | + `a4 = &sp->unk_88;' as a named local for the    |  233  |   6  |  4r 2i 0o  0p  |
   |   fourth RotTransPers argument                    |       |      |                |

   READ THE PARTITION, NOT THE TOTAL -- twice. The first step is worth 5 words
   and only 12 rows but it moves REGISTER rows 27 -> 19; and the fifth step
   looks catastrophic (9 -> 103) yet it is the step that fixes the WORD COUNT
   and the sixth step then collects 97 rows back. A one-at-a-time sweep that
   discards any row worsening the total cannot reach this body: steps 5 and 6
   are a CONJUNCTION, and step 5 alone is the worst figure in the table.

   FAULT 1, RETRACTED DIAGNOSIS WITH ITS PROOF LEFT STANDING: the old park's
   item 1 called `b' reloaded four times instead of once (+4 words, ~12 rows)
   an allocation fact and tried three `b'-alias spellings against it, all 44
   rows. It is a RELOAD-INHERITANCE fault whose cause is forty words earlier:

     target  `mflo $v1' / `sra $v1, $v1, 8' at all four (t[i] * w) >> 8 sites,
             so the ONE `lw $t0, 0x54($sp)' reload of `b' survives and serves
             all four `lhu';
     park    `mflo $t0' / `sra $v1, $t0, 8', so $t0 is clobbered between the
             `lhu' groups, reload cannot inherit, and `b' comes back off the
             stack three extra times (+5 words: three `lw' and two
             load-delay `nop').

   Nothing addressed to `b' can fix that. Splitting the colour statement
   denies $t0 to the multiply-result pseudos and all five words go.

   FAULT 2, THE CARRIER PAIR, and it is a conjunction with an exact signature.
   The target keeps `u' in $a0, copies it to $a3 in the `bgez' delay slot,
   lets `mflo $a0' CLOBBER $a0 after the first multiply, and restores
   `addu $a0, $a3, $zero' (target word 75) before the second. Three
   quantities, two copies. `combine_regs' can only tie the mflo output to
   $a0 if `u' DIES at the first multiply, which needs the second multiply to
   read a different variable. So both halves are required:

     uu = u;        gives the $a3 copy
     u  = uu;       gives back the dying-at-the-mult property

   and ONE half alone is worth NOTHING -- `uu = u;' with `m1 = uu * ramp[...]'
   measures 230 / 32, IDENTICAL to not writing it, because cse propagates `uu'
   back onto `u' and `u' stays live across the multiply. The restore is what
   makes the copy opaque. The old park's item 3 (the missing
   `addu $a0, $a3, $zero') was the same fault and is closed with it.

   SPELLINGS MEASURED 2026-11-27 AND FREE (so NOT reasons this body is at 6,
   and the next agent should not spend budget preserving them):
   | `s32 k' local for each (t[i] * w) >> 8, on the 235 body  | 235 | 44 | FREE |
   | `j = i + h;' moved ABOVE `u = g << 16;' on the 230 body  | 230 | 32 | FREE |
   | `D_80083160_s[0].unk_00' vs `D_80083160_s->unk_00'       | 231 |  9 | FREE |
   | `s32 *a4;' declared second rather than last              | 233 |  6 | FREE |
   AND WORSE: the two addends swapped,
   `((t[i]*w)>>8) + *(u16 *)((u8 *)b+2)', is 235 / 61 on the park body.

   ===================================================================
   THE loop.c THRESHOLD, CONFIRMED ON FRESH DUMPS -- READ THIS BEFORE
   TOUCHING ANY ADDRESS IN THIS BODY
   ===================================================================

   The old park's arithmetic is CORRECT and I re-derived it. `tools/cdkgcc -da'
   on a single-function probe (tools/decomp/onefunc.py; it reproduces the real
   unit's figure to the row -- 233 / 6 both ways) prints, for the body below:

     Loop from 53 to 498: 176 real insns.       7 moves, NO life-13 movable

   and for the 231-word body before the `gg' step:

     Loop from 50 to 504: 177 real insns.
     Insn 59:  regno 106 (life 141), move-insn savings 1  moved to 522
     Insn 121, 122, 182, 183                              moved
     Insn 272: regno 191 (life 13),  savings 1  moved to 529     <- arg3
     Insn 274: regno 192 (life 13),  savings 1 NOT DESIRABLE     <- arg4

   and for the 233-word / 103-row body:

     Loop from 53 to 499: 176 real insns.
     Insn 120, 121, 181, 182  moved        (insn 59's equivalent is ABSENT)
     Insn 271: regno 189 (life 13), moved to 522                 <- arg3
     Insn 273: regno 190 (life 13), moved to 523                 <- arg4

   move_movables' gate (2.7.2 loop.c:1730) is
   `(threshold * savings * m->lifetime) >= insn_count' with `threshold -= 3'
   after each success (loop.c:1818, :2003) from 29:

     231-word body, insn_count 177, five moves done at arg3:
       arg3 at threshold 14: 14 * 13 = 182 >= 177   moves
       arg4 at threshold 11: 11 * 13 = 143 <  177   stays     CORRECT
     233-word/103-row body, insn_count 176, four moves done:
       arg3 at threshold 17: 17 * 13 = 221 >= 176   moves
       arg4 at threshold 14: 14 * 13 = 182 >= 176   moves     WRONG

   AND INSN 59 IS NAMED. From probe.c.cse:
     (insn 59 ... (set (reg:SI 106) (high:SI (symbol_ref:SI ("*D_80083160")))))
     (insn 62 ... (set (reg:SI 107) (mem/s:SI (lo_sum:SI (reg:SI 106)
                                              (symbol_ref:SI ("*D_80083160"))))))
   The in-loop `(high D_80083160)' is a movable of life 141 and it is the
   FIFTH move. Writing `gg = &D_80083160' before the loop deletes it, because
   the `high' is then already live in the preheader and loop.c has nothing to
   hoist. That is why step 5 of the table above costs 97 rows -- and it is the
   only spelling that produces the target's three-word
   `lui' / `addiu %lo' / `lw 0x0' in-loop form instead of the folded two-word
   `lui' / `lw %lo', which is where the two missing words were.

   The `a4' local in step 6 restores the split by the OTHER route in the
   lever file: it removes arg4's movable instead of adding a fifth, so the
   count never matters. The dump confirms there is no life-13 movable left.

   Three facts about `gg' that cost real measurements, all on the 231-row-9
   body:
   | `gg' used at only ONE of the two in-loop site groups (`if')  | 232 | 128 |
   | `gg' used at only the loop-top group                          | 232 | 109 |
   | `gg' DECLARED outside, ASSIGNED INSIDE the loop               | 231 |  26 |
   The first two show the damage is `gg's EXISTENCE before the loop, not the
   number of sites. The third keeps all five moves and is the only spelling
   with ZERO register rows -- but cse1 folds it into the MEM address before
   loop.c sees a `lo_sum' insn, so it is still the two-word form.

   MEASURED AND NOT A FIFTH MOVE, 2026-11-27 (all four on the 233-word
   `gg'-before-the-loop body; all four read 233 words, 103 rows,
   `72r 4i 1o 26p' -- BIT-IDENTICAL residues, so this is ONE non-result and
   not four facts, and every loop dump said insn_count 176 with 8 moves):
     `u8 *rp;  rp = D_s27_8002588C;'  inside the loop, ramp indexed off rp
     `u8 *bb;  bb = (u8 *)b;'         inside the loop, four reads off bb
     `s32 hh;  hh = h;'               inside the loop, `j = i + hh'
     `s32 ww;  ww = w;'               inside the loop, four `t[..] * ww'
   cse1 collapses all four before loop.c, which is what happened to the old
   park's four redundant `& 0xFFFF' masks too. A plain-C local on a
   loop-invariant value is NOT a way to buy a movable or to raise insn_count
   on this body -- 5 for 5 dead.

   ===================================================================
   THE OLD PARK'S REMAINING MATERIAL, WITH ITS STATUS
   ===================================================================

   STILL TRUE AND LOAD-BEARING:
     the two-statement `u = g << 16; u = u / 255;' form. It sets `u' twice, so
     `n_times_set[u] == 2' and loop.c's `consec_sets_invariant_p' fails on
     non-consecutive sets, nothing in the /255 magic sequence is a movable,
     and it all stays in the loop where the target has it. As ONE statement
     the dump gains three more moves (insns 84, 85, 92 -- life 6, 6 and 31),
     the threshold at arg3 drops to 8 and BOTH argument addresses then fail:
     233 words, 181 rows. Note that the one-statement form is word-exact too,
     and for the wrong reason.

     the two colour locals m0/m1 as locals rather than the expression written
     out twice (247 words / 115 rows written twice, old measurement).

     `sp->unk_68 = sp->unk_70 = e;' chained, which is the order the target
     stores 0x70 before 0x68.

   RETRACTED. The array alias `extern Unk80083160 D_80083160_s[]
   __asm__("D_80083160")' is GONE from this park and the body no longer needs
   it. The old park priced it at 17 rows against the plain global on the
   235-word body and that measurement stands for that body; it is SUPERSEDED
   because the in-loop reads now go through the `gg' pointer local, which is
   what the target's three-word addressing requires. There is consequently no
   text between this comment and the definition any more.

   SUPERSEDED. The old "WHAT IS LEFT ... THREE ITEMS" list is retired in full:
   items 1 and 3 were one fault (closed by the carrier pair), item 2 was the
   two-word address fault (closed by `gg' plus the `a4' local). The old tables
   of arg3/arg4 spellings and colour chainings were priced against a body with
   the `u'/mflo fault live, so by the brief's own rule they are a record of
   WHAT WAS TRIED and not prices; kept below for exactly that purpose.

   OLD SPELLINGS, PRICED AGAINST THE 232-WORD/131-ROW BODY (tried, not
   priced -- do not act on these numbers without re-measuring):
     `q->r0 = q->b0 = m0'  (chained)                        232 w, 135
     `q->b0 = q->r0 = m0'  (chained, other way)             232 w, 131
     `q->r0 = m0; q->g0 = g; q->b0 = m0;' (setRGB0 order)   232 w, 131
     `q->g0 = g; u = (q->g0 << 16) / 255;' (colour read
       back instead of the parameter)                       234 w, 149
       with both greens stored first                        233 w, 146
       -- cse1 does NOT forward the read-back, so an `lbu 0x5($s1)' survives
          in the loop and the word count is bought the wrong way
     arg3 `(s32 *)0x1F800084' / arg4 `&sp->unk_88'          231 w, 126
     arg3 `&sp->unk_84' / arg4 `(s32 *)0x1F800088'          231 w, 123
     both as integer constants                              230 w, 164
     arg4 `&sp->unk_84 + 1'                                 232 w, 131
     arg3 and arg4 each through an `s32 *' local in the
       loop                                                 232 w, 125
     arg4 alone through an `s32 *' local in the loop         237 w,  45
     `u8 *bb = (u8 *)b' local inside the loop                235 w,  44
     the same local before the loop                          235 w,  44
     `u16 bx/by' locals for the two b fields                 228 w,  69
     `UnkDngS14LineSP *sp' declared inside the loop          235 w, 167
     `sp' re-assigned at the loop top                        234 w, 168

   NO TWIN. dngtwin.py --unit ovl_dng_s27 reports nothing above 0.62 for
   this body and xsibs.py at --min-words 18 --ratio 0.70 finds nothing. The
   tail came from a GREP: csrc/ovl_dng_s15.c's landed func_s15_800248C8 is
   the same LINE_G2-through-the-scratchpad renderer, and the UnkDngS14LineSP
   struct, the `sp->unk_18 = D_80083160.unk_00 + 0xB0' prologue, the
   `sp->unk_B4 = (sp->unk_F4 + sp->unk_F8) / 2' average and the
   `(u32)sp->unk_B4 < 0x1E0' gate are taken from it verbatim. Its own
   documented fact -- that the two INPUT addresses want `(u32)sp | 0x64' and
   not the integer constant -- is INVERTED here: this body's inputs are
   `&sp->unk_64' / `&sp->unk_D8' (plain `addiu') and the `|' form appears
   nowhere in this listing.

   NO DEVICES ARE USED BELOW. Every statement is plain C: no `__asm__', no
   phantom zero, no `do { } while (0)', no `if (1)'. The `uu' carrier with its
   `u = uu;' restore and the `a4' argument local are, I believe, MACRO
   RESIDUE in the brief's sense rather than devices -- a "scale this ramp
   entry" unit evaluated twice with its argument saved, and a named argument
   for a projection call -- but that is an inference about the original source
   and is NOT ESTABLISHED.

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
    s32 *a4;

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
        a4 = &sp->unk_88;
        sp->unk_F4 = RotTransPers((SVECTOR *)&sp->unk_64, (s32 *)&sp->unk_D8, &sp->unk_84, a4);
        sp->unk_F8 = RotTransPers((SVECTOR *)&sp->unk_6C, (s32 *)&sp->unk_DC, &sp->unk_84, a4);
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
