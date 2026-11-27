/* PARKED: func_b24_801717D0 (ovl_dng_b24), 172 target words.
   BEST: 172 candidate words, 10 aligned differences (aligndiff --breakdown:
   6 register-only, 0 immediate/displacement, 0 opcode, 4 position, 0 branch
   displacement).  Was 26 on arrival.  1 copy (dngfam.py --landed: ONE family
   is left in the whole carved set and it is not this one, so this body is
   worth its own 172 words).  No jump table, no rodata of its own.
   dngtwin: no carved sibling at 0.70.  agent h398, batch 35, continuing
   agent h170's park.

   WHAT IT IS.  Unchanged from h170 and still correct: the banked room
   script's state-0x12 installer, reached from func_b24_801723F8 with the
   bank-local D_800E2418 facing table and func_b24_80171A80 as the +0x8C
   continuation.  Past the record's +0x71 bump it either takes the
   D_800E3D7C "party member 2" hand-off (the engine 0x2000 flag plus a +0x46
   room id of 5 or more) or runs the ordinary D_80083462 & 8 /
   func_800A2B5C / func_800C77D0 / func_800A2B5C gate chain, then publishes
   state 0x12, dresses the slot and bumps D_80083460 + 0xA.

   THREE OF h170's FOUR FAULTS ARE CLOSED, 26 -> 10 ROWS, ALL THREE FROM THE
   LEVERS CORPUS RATHER THAN FROM A SWEEP.  In order, with the figure after
   each:

   (1) 26 -> 22.  h170's fault (3), the four-row `*(u32 *)(w + 0x14) |=
   0x80000000' gate, is the corpus's SOLVED `|= 0x80000000' LOCALITY entry
   verbatim (docs/matching-levers.md, "THE `|= 0x80000000' GATE IS A LOCALITY
   PROBLEM, NOT UNREACHABLE"): split the `&&' into nested ifs, assign the
   constant to a `u32 cc' in the block that holds the `>= 0' TEST, and give
   it a second reference with a `do { } while (0)' round the store.  h170 had
   priced only respellings of the `or' itself (`0x80000000 | *(...)', the
   same 4 rows) -- the constant is what has to move, and moving it is free.
   Our listing matched the entry's recorded "mine" line (`lw $v1' / `bltz
   $v1' / `lui $v0' / `or $v0, $v1, $v0') insn for insn.

   (2) 22 -> 12.  h170's fault (2), the 12-row D_8006DE24 index block, is a
   `combine_regs' TIE and the cure is ONE LOCAL FEWER: write the index and
   the byte it fetches into the SAME variable -- `n = (*(u16 *)(w + 0x46) &
   0x3FFF) - 1;' then `n = w[n * 3 + 8];' where h170 had `i = w[n * 3 + 8];'.

   local-alloc.c:1830-1918 is decisive and was read rather than guessed:
   `combine_regs' refuses the tie when `reg_qty[sreg] >= -1', and
   `local-alloc.c:472' gives a pseudo a quantity only when
   `reg_basic_block >= 0 && reg_n_deaths == 1'.  Two sets means two deaths,
   so `n' is not a local quantity, the `addiu' is not tied to the `andi',
   and global_alloc hands `n' $a0 while local-alloc keeps the lhu/andi and
   the three address temps in $v0 and the %hi/%lo pair in $v1 -- the
   target's assignment exactly.  This is the corpus entry "A LOCAL-ALLOC TIE
   CHAIN PUTS A WHOLE ADDRESS COMPUTATION IN THE INDEX'S REGISTER" with a
   second, cheaper route to the same break: h170's separate `j' local was
   the opposite move and could not work, because a THIRD local keeps every
   pseudo single-death.  Note the target reuses one hard register ($a0) for
   `n' and then for the byte, which is the tell that the source has one
   variable, not two.

   (3) 12 -> 11.  THE SECOND `lhu $v0, 0x46($s0)' IS A `volatile' READ, and
   h170's whole "no spelling here reproduces it" paragraph is retracted
   below.  Both of the target's +0x46 loads go through `w'/$s0; h170 bought
   the word by reading one through `p' instead, which cost the base-register
   row at 80171994.  cse deletes the duplicate because -- corpus entry "A
   cse BASIC BLOCK ENDS ONLY AT A `CODE_LABEL'" -- the gate's fall-through
   arm is the gate's own cse block, and the same entry names the cure:
   `cse.c:6506' skips a volatile MEM and `:7226' keeps it out of the table.
   Measured here, all three at 172 words unless stated:

       | gate read `volatile', index read through `w'   | 172 | 11 |
       | index read `volatile', gate read plain         | 172 | 11 |
       | both plain, both through `w'                   | 171 | 22 |

   Either placement works; the body below makes the GATE volatile, which
   leaves the index load free to schedule.

   (4) 11 -> 10.  `addu $v0, $v0, $s0' against the target's
   `addu $v0, $s0, $v0' is NOT an operand-order spelling, and five
   permutations of the address prove it (`w[n*3+8]', `*(u8*)(w+n*3+8)',
   `w[8+n*3]', `w[n+n+n+8]', `*(u8*)(n*3+8+(s32)w)' -- all 11, all with the
   row).  `expr.c''s `both_summands' is the cause and it is read off the
   source: when the index arrives as a sum WITH A CONSTANT, the comment
   "Ensure that MULT comes first if there is one" rebuilds the address as
   `(plus mult base)'.  The `.rtl' dump confirms it is already transposed at
   expand (`(set (reg 160) (plus (reg 159) (reg/v 86)))').  So the cure is
   to take the add OUT of the MEM address, where the `mode == ptr_mode'
   branch sends it to `binop' instead -- `q = w + n * 3;' then `n = q[8];'.
   A FRESH local is needed; reusing `e' for it (two sets on `e') is 12.

   WHAT IS LEFT: ONE FAULT, 10 ROWS, AND IT IS `c''s live_length -- THE
   SHAPE, THE SCHEDULE, EVERY OTHER REGISTER AND ALL 172 WORDS ARE THE
   TARGET'S.  The rows are the 4 prologue positions (`sw $s3' / `addu $s3,
   $a1' against our `move s4,a1' / `sw s3') and 6 uses: `b' and `c' exchange
   $s3 and $s4 and nothing else differs anywhere in the body.

   THE ARITHMETIC IS SETTLED AND THE TOLERANCE IS KNOWN.  From `.lreg' on a
   single-function probe of the body below:

       80 (p)  6 refs / 226 insns   floor_log2(6)*6/226 *10000 = 531
       82 (c)  5 refs / 226 insns              2*5/226 *10000 = 442
       81 (b)  2 refs /  46 insns              1*2/ 46 *10000 = 434
       83 (t)  4 refs / 236 insns              2*4/236 *10000 = 339

   and `;; 12 regs to allocate: ... 80 82 81 83' in `.greg'.  `allocno_compare'
   needs `b' at or above `c', and a TIE suffices (it falls through to
   `v1 - v2' and 81 < 82).  So EITHER `b' at live_length <= 45 -- and it must
   also stay BELOW `p', which bounds it at >= 38 -- OR `c' at live_length
   >= 230 (10/230 = 434, an exact tie with 2/46).  Four more insns of `c'.

   PROOF, and it is now a ONE-ROW proof rather than h170's nine.  Moving
   `*(u8 **)(c + 0x2C) = t' to AFTER the func_80047784 call takes `c' from
   226 to 242 insns, `.greg' prints `... 80 81 82 83', and the body measures
   172 words / 2 ALIGNED DIFFERENCES -- both of them the one displaced store.
   h170 measured that same move as 18 rows and rejected it; from the cleaned
   body it buys ten rows and sells two, so the REJECTION was sound but its
   figure was an artefact of the three other live faults.  It is still not
   the answer: the listing puts the store in the `lh %lo(D_80083228)'
   load-delay slot at 80171A10, before the `jal', and sched cannot move a
   store across a call.

   WHERE THE FOUR INSNS MUST COME FROM, measured, not reasoned:
   `b' IS NOT LIVE IN THE 0x2000 THEN-ARM.  One extra statement
   (`w[0x6E] = 0;') inside that arm moves `c' 226 -> 228 and `p' 226 -> 228
   and leaves `b' at 46.  So the then-arm -- and everything after the
   .Lb24_80171934 join -- is `c'-live and `b'-dead, and ANY two words added
   there closes the fault.  They have to be free, and that is the whole
   remaining problem.

   AND THE DENOMINATOR IS DOUBLED, WHICH NARROWS THE SEARCH.  Every one of
   these four is a PARAMETER, so each carries the `REG_EQUIV (mem (plus $0
   N))' note `function.c' attaches to the incoming stack slot, and
   `update_equiv_regs' does `reg_live_length *= 2' (local-alloc.c:1105) --
   the corpus entry "A `REG_EQUIV' NOTE DOUBLES A PSEUDO'S `live_length'".
   So `c''s true length is 113 and `b''s is 23, and the target needs `c' at
   TRUE 115: TWO pre-combine insns, not four.  The doubling also kills the
   obvious lever in both directions: a SECOND SET skips the doubling
   (local-alloc.c:1043) and adds a reference, which takes `b' to 3/23 = 1304
   or `c' to 6/113 = 1062 -- both far past `p''s 531.

   MEASURED AND NOT IT, this agent, each from the 10-row body:

   | change                                                  | words | rows |
   | `& 0xFFFF' on the g2 +0xA store (then-arm)               |  172  |  10  |
   | `& 0xFFFF' on the g +0xA store too (two sites)           |  172  |  10  |
   | `& 0xFFFF' on the +0x2A store (after the join)           |  172  |  10  |
   | `bb = (u8 *)b' copied at the top, call takes `bb'        |  173  |  24  |
   |   (and at three other positions -- all 173 / 24)         |       |      |
   | `k = 0' moved into the else arm after the call           |  169  |  32  |

   The masks were the deliberate attempt at "two pre-combine insns, free in
   words": they ARE free in words, and `.lreg' shows `c' STILL at 226, so
   fold or cse removes them before flow counts.  That reproduces the
   corpus's own recorded failure under "A `REG_EQUIV' NOTE DOUBLES ..." --
   "no spelling was found that survives cse and dies in combine" -- now
   witnessed on live_length as well as on reg_n_refs.  The `bb' copy is the
   corpus's "A NEVER-REASSIGNED PARAMETER ... COPY IT TO WIN IT A REGISTER";
   here the copy does NOT coalesce into the prologue's `addu $sN, $aN,
   $zero' (b's only use is through `bb', so both insns survive) and it costs
   a word.  It is one word LONG, so by the batch rule it deserves pairing
   with anything that comes out one word SHORT -- nothing here does.

   WHAT THE NEXT AGENT SHOULD DO, and what this sweep HELD CONSTANT.  Held
   constant: the parameter list, the statement set, and the position of
   every statement except the +0x2C store and `k = 0'.  The open question is
   narrow and arithmetical -- "two pre-combine insns inside the 0x2000
   then-arm or the post-join region, at zero emitted words" -- and the three
   classes not yet tried are (a) a statement SPLIT that cse leaves alone and
   combine merges (the mask route failed because fold/cse eat it; an operand
   that is not constant-foldable and whose insn combine merges into a MEM
   displacement or a store is the shape to look for), (b) a pointer local in
   the then-arm whose `addiu' combine folds away, and (c) `c' at 4
   references, which is 2*4/226 = 354 and wins outright -- that needs one of
   c's four uses (c[0x24], c[0x25], the +0x2C store, the call argument) to go
   through something else without adding an allocno, and it was NOT swept.

   RETRACTED, with the proof that replaced it: h170's "one row of it is a
   SECOND LOAD the target has and no spelling here reproduces" and the
   reading-through-`p' device built on it.  The second load is reproducible
   through `w' with `volatile', which is why the base-register row is gone.
   h170's measured table for that paragraph (array ref 171, `(s16)' read
   171, empty-then-arm gate 171) stands -- none of those makes cse keep the
   load; they were simply not the lever.

   STILL STANDING from h170, re-measured or re-derived here: the
   func_800A4ACC arm is the `else' (the target branches FORWARD to it); the
   `(s16)' cast on the `>= 5' gate is worth the `slti'/`sltiu' word at
   8017182C and is free in words; and `c' lengthened is the whole cause of
   the exchange.

   PROTOTYPE CHECKED BY GREP, NOT BY SWEEP: func_800C77D0 takes FOUR
   arguments in 13 landed declarations and the exact call
   `func_800C77D0(d - 0x20, (u8 *)b, 8, 0x300)' appears in ELEVEN landed
   carved units (b04 b06 b08 b10 b12 b14 b16 b18 b20 b29 b44), so the park's
   arity and its `(u8 *)' cast are both confirmed.

   UNIT GATE (agent h398): 38 definitions, 0 INCLUDE_ASM stubs, definitions
   and stubs disjoint, func_b24_801717D0 asserted present in the definition
   list; ovlverify over all 38 names passed literally via xargs -> 38 rows,
   37 at `0 differing', the one non-zero being this body (172/172, 9 masked).
   Differential against committed csrc/ovl_dng_b24.c over the other 37:
   byte-identical row sets, changed-row set EMPTY.

DECLARATIONS
s32 func_800C77D0(void *, u8 *, s16, s32);
END DECLARATIONS

   The unit already declares func_800A4ACC, func_800A2B5C, func_800A6D30,
   func_80047784, func_800A05A4, func_800A56E0, D_80083228, D_800E3D7C,
   D_8006DE24 and this function's own 5-parameter prototype; D_80083460 and
   D_800814A0 come from structs.h.  (h170's block also listed func_800A05A4,
   D_8006DE24 and func_800A56E0; parksplice drops all three as park rot from
   a sibling landing, so they have been removed here.) */
void func_b24_801717D0(u8 *p, UnkVec *b, u8 *c, u8 *t, void (*h)())
{
    Unk8006DE24 *tbl;
    u8 *w;
    u8 *g;
    u8 *g2;
    u8 *g3;
    u8 *m;
    u8 *e;
    u8 *q;
    s32 n;
    s32 k;
    u32 cc;

    k = 0;
    w = p;
    w[0x71] &= 0x7F;
    if ((*(u32 *)(w + 0x1C) & 0x2000) != 0 && (s16)(*(u16 *)(w + 0x46) & 0x3FFF) >= 5)
    {
        k = 1;
        if (*(u16 *)(D_800E3D7C + 0xA6) == 2)
        {
            g = (u8 *)&D_80083460;
            *(s16 *)(g + 0xA) = *(u16 *)(g + 0xA) - 1;
        }
        m = D_800E3D7C;
        if ((*(u32 *)(m + 0x98) & 0x3000) == 0x2000 && *(u16 *)(m + 0xA6) != k)
        {
            *(s16 *)(m + 0xA6) = k;
            *(u16 *)(m + 0x98) |= 0x1000;
            g2 = (u8 *)&D_80083460;
            *(s16 *)(g2 + 0xA) = *(u16 *)(g2 + 0xA) + 1;
        }
        else
        {
            func_800A4ACC(w);
            w[0x6D] -= 1;
            *(u32 *)(p + 0x8C) = (u32)h;
            return;
        }
    }
    else
    {
        if ((D_80083462 & 8) != 0)
        {
            return;
        }
        if ((s16)func_800A2B5C(w) != 0)
        {
            return;
        }
        func_800C77D0(w - 0x20, (u8 *)b, 8, 0x300);
        if ((s16)func_800A2B5C(w) != 0)
        {
            return;
        }
    }
    if (k == 0)
    {
        if ((*(u32 *)(w + 0x1C) & 0x400) != 0)
        {
            cc = 0x80000000;
            if (*(s32 *)(w + 0x14) >= 0)
            {
                do
                {
                    *(u32 *)(w + 0x14) |= cc;
                } while (0);
                *(s16 *)(w + 0x2A) = *(u16 *)(w + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
        }
        if ((*(volatile u16 *)(w + 0x46) & 0x4000) == 0)
        {
            tbl = D_8006DE24;
            n = (*(u16 *)(w + 0x46) & 0x3FFF) - 1;
            q = w + n * 3;
            n = q[8];
            e = (u8 *)&tbl[n];
            if (e[0x12] == 2)
            {
                *(s32 *)(w + 0x60) = func_800A05A4(w, c[0x24], c[0x25], *(s16 *)(w + 0x2A), e[0x13]);
            }
        }
    }
    p[0x9A] = 0x12;
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    if (t != NULL)
    {
        *(u8 **)(c + 0x2C) = t;
        func_80047784(c, t[((D_80083228 + *(s16 *)(w + 0x2A) + 0x100) >> 9) & 7], 0);
    }
    g3 = (u8 *)&D_80083460;
    *(s16 *)(g3 + 0xA) = *(u16 *)(g3 + 0xA) + 1;
}
