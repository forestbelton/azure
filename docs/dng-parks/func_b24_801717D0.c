/* LANDED: func_b24_801717D0 (ovl_dng_b24), 172 target words, 172 candidate
   words, 0 differing under ovlverify and 0 aligned differences under
   aligndiff.  agent h337, 2026-11-27, closing agent h398's park, which closed
   agent h170's.  Was 10 rows on arrival, 26 for h398, and this file is kept
   because the MECHANISM that closed it is general and two of h398's stated
   facts are retracted by it.  1 copy (dngfam.py).  No jump table.

   WHAT IT IS.  Unchanged from h170 and still correct: the banked room script's
   state-0x12 installer, reached from func_b24_801723F8 with the bank-local
   D_800E2418 facing table and func_b24_80171A80 as the +0x8C continuation.

   THE LAST FAULT WAS `b' AND `c' EXCHANGING $s3 AND $s4 -- 4 prologue
   positions plus 6 uses, nothing else differing in 172 words.  h398's
   diagnosis was right: it is `allocno_compare's order.  Mine allocates
   80(p) 82(c) 81(b) 83(t); the target needs 80 81 82 83, and a TIE is enough
   because `allocno_compare' falls through to `v1 - v2' and 81 < 82.

   ------------------------------------------------------------------
   THE FIX, AND IT IS A GENERAL LEVER: A SINGLE-USE CONSTANT LOCAL WHOSE
   ASSIGNMENT IS IN A *DIFFERENT BASIC BLOCK* FROM ITS USE COSTS NO WORDS AND
   ADDS EXACTLY ONE INSN TO THE LIVE LENGTH OF EVERY REGISTER LIVE THERE.
   ------------------------------------------------------------------

   Two of them, at the top of the `if (k == 0)' block, each used once in a
   later block: `cc2 = 0x4000' for the +0x46 gate's mask and `cc3 = 0x3FFF'
   for the index mask.

   Why it is free: `combine' cannot fold a constant into a use in another
   basic block -- `update_equiv_regs's own comment in local-alloc.c says "If
   the register is only used in one basic block, this can't succeed or combine
   would have done it" -- so the `addiu $reg, $zero, K' is still in the insn
   stream at sched1 and is counted in every live register's length.  Then
   local-alloc's `update_equiv_regs' folds the constant into the use and the
   init insn goes.  Net: +1 insn of live length, +0 words.

   THE MEASURED LADDER, every row at 172 words, `c' true length read off
   `.shorten':

       | both masks written as literals (h398's park body)  | 10 rows | c 113 |
       | `cc2' only                                         | 10 rows | c 114 |
       | `cc2' and `cc3'  <- LANDED                          |  0 rows | c 115 |
       | both locals, each assigned IN THE BLOCK OF ITS USE  | 10 rows | c 113 |
       | `cc2 = 0x3FFF' plus `cc3 = 7' for the shift mask    | 10 rows | c 114 |

   The fourth row is the mechanism's control: same two locals, same two uses,
   assignments moved into the using block, and the length does not move at all
   -- combine folds them before anything counts.  The fifth row says the lever
   is NOT simply "one local per constant": that pair bought only one insn, so
   the use's position matters and each candidate has to be measured.

   THE ARITHMETIC, and it is exact.  `allocno_compare' computes
   `(int)((floor_log2(refs) * refs / length) * 10000)' with the four parameter
   lengths DOUBLED by `update_equiv_regs' (local-alloc.c:1105):

       81 (b)  2 refs / 46   -> 1*2/46  * 10000 = 434
       82 (c)  5 refs / 226  -> 2*5/226 * 10000 = 442   loses to nothing, wins
       82 (c)  5 refs / 228  -> 438                      still ahead of b
       82 (c)  5 refs / 230  -> 434                      EXACT TIE, b wins
       80 (p)  6 refs / 226  -> 2*6/226 * 10000 = 531    must stay above b
       94 (k)  5 refs / 57   -> 2*5/57  * 10000 = 877    must stay above p

   so `b' has to land in [442, 531) or `c' at or below 434, and the usable
   window is tiny.  At the landing `.greg' prints
   `;; 12 regs to allocate: 143 93 90 86 95 91 94 109 80 81 82 83' and
   `80 in 18  81 in 19  82 in 20  83 in 21' -- $s2 $s3 $s4 $s5, the target's
   prologue exactly.

   ------------------------------------------------------------------
   RETRACTED FROM h398, WITH ITS MEASUREMENTS LEFT STANDING
   ------------------------------------------------------------------

   (A) "the three classes not yet tried are ... (c) `c' at 4 references, which
   is 2*4/226 = 354 and wins outright".  THAT AXIS IS IMPOSSIBLE, and the
   proof is one read of the target's own listing: $s4 is referenced FIVE times
   there -- the prologue `addu $s4, $a2, $zero' at 801717E8, `lbu $a1,
   0x24($s4)' at 801719D8, `lbu $a2, 0x25($s4)' at 801719DC, `sw $s5,
   0x2C($s4)' at 80171A10 and `addu $a0, $s4, $zero' at 80171A1C.  The target's
   `c' has the same five references this body has, so no source that emits
   these 172 words can give it four.  GENERALISE IT: when two streams agree
   word for word except in registers, every REFERENCE COUNT is pinned by the
   listing and only the LIVE LENGTHS are free -- and they are free only through
   an insn that is deleted after local-alloc.

   (B) "the real deficit is TWO PRE-COMBINE INSNS".  Right number, wrong pass,
   and the pass model this project has been carrying is wrong in two places:

     * `flag_shorten_lifetimes' is 0 on this target.  Only
       `config/pa/pa.h:166' sets it, so the Cygnus-local `shorten_lifetimes'
       pass (toplev.c:3568, guarded by `optimize && flag_shorten_lifetimes')
       NEVER RUNS here.  The `.shorten' dump is still written, because
       toplev.c:3570 guards the DUMP on `shorten_lifetimes_dump' alone -- so a
       non-empty `.shorten' is not evidence the pass ran.
     * what actually recomputes the lengths between `.flow' and `.lreg' is
       `sched.c:5116' (`reg_live_length[regno] = sched_reg_live_length[regno]'),
       from the POST-SCHED1 insn stream, accumulated per block at
       `sched.c:3953' as one count per scheduled insn while the reg is live.

   Witness, all four dumps of this one body:

       reg   .flow   .shorten   .lreg
        80    133      113       226     p
        81     32       23        46     b
        82    141      113       226     c
        83    138      118       236     t
        86    133      116       116     w (a local: no doubling)

   So `.shorten' is a FREE READOUT OF THE TRUE PRE-DOUBLING LENGTHS -- read it
   instead of halving `.lreg' and guessing.  And the right statement of the
   requirement is: an insn must survive cse, combine, regmove AND sched1 to be
   counted, and must be deleted AFTER local-alloc to cost no words.  That is
   why h398's three mask spellings were inert (fold removes them at tree level)
   and why the cross-block constant local works.

   (C) h398's hypothesis (b), "a pointer local in the then-arm whose `addiu'
   combine folds away", was tried as `tbl = D_8006DE24' hoisted above the
   +0x4000 gate: 173 words / 19 rows, `c' STILL 113, and a 13TH allocno.
   MOVING an insn within `c's live range changes no count -- only ADDING one
   does -- and hoisting it across the func_800A6D30 call made `tbl' a global
   allocno that cost a word.

   (D) h398 did not try a reference bump on `b', and it is now priced: a
   `do { } while (0)' round the func_800C77D0 call is FREE IN WORDS (172) and
   takes `b' to 3 refs, `w' to 25.  `b' then scores 1*3/46 = 652, which
   OVERSHOOTS `p's 531, and the order comes out `;; ... 81 80 82 83' with
   `80 in 19  81 in 18' -- p and b exchange instead, 11 rows.  So the
   reference lever cannot reach b's [442, 531) window at all: at 2 refs it
   would need length 38..45 and at 3 refs 58..66.

   ------------------------------------------------------------------
   h398's THREE CLOSED FAULTS, RE-PRICED FROM THE BODY AT 0
   ------------------------------------------------------------------

       | the `do { } while (0)' round `*(u32 *)(w + 0x14) |= cc' removed | 172 |  4 |
       | the `volatile' on the +0x46 gate read removed                   | 171 | 21 |
       | `cc2' removed (0x4000 written literally)                        | 172 | 10 |
       | `cc3' removed (0x3FFF written literally)                        | 172 | 10 |

   Both of h398's devices HOLD.  The `do'-wrapper is worth 4 rows, the same
   figure h398 recorded for it; the `volatile' read is worth the missing word
   and 21 rows.  h398's `n'-reused-for-index-and-byte fix, its `q = w + n * 3'
   split and its `(s16)' cast on the `>= 5' gate were not re-priced
   individually this round -- they were inherited untouched and the body is at
   0, so they are consistent but unmeasured HERE.

   WHAT THE TWO NEW LOCALS ARE, HONESTLY.  They are a DEVICE by the brief's
   taxonomy, and the mechanism is exact while the SPELLING IS NOT WITNESSED:
   any pair of single-use cross-block constant locals in that region buys the
   same two insns, so this measurement does not say the original author wrote
   two mask variables.  The most likely real shape is macro residue -- a mask
   passed through a temporary by a flag-test macro -- and that is
   unrecoverable in principle.  Do not read `cc2'/`cc3' as a claim about the
   source; read the mechanism.

   PROTOTYPE CHECKED BY GREP, NOT BY SWEEP (h398, re-confirmed): func_800C77D0
   takes FOUR arguments in 13 landed declarations and the exact call appears in
   eleven landed carved units, so the arity and the `(u8 *)' cast are both
   confirmed.  NO prototype, arity, alias, `const' or width was changed this
   round, and no shared struct field was touched; the only declaration change
   is the ADDITION of two of this body's own locals, `u32 cc2;' and `u32 cc3;'.

   UNIT GATE (agent h337): cfuncs reports 38 definitions and 0 INCLUDE_ASM
   stubs, func_b24_801717D0 asserted present in the definition list by name;
   ovlverify over all 38 names written literally on the command line gives 38
   rows, all 38 at `0 differing' with candidate words == target words checked
   per row.  declcheck --src: 0 undeclared or mistyped callees.  relcand: ok,
   5 data symbols and 7 calls.  clang-format leaves the file untouched.  csrc/
   is unmodified.

   DECLARATIONS
   s32 func_800C77D0(void *, u8 *, s16, s32);
   END DECLARATIONS

   The unit already declares func_800A4ACC, func_800A2B5C, func_800A6D30,
   func_80047784, func_800A05A4, func_800A56E0, D_80083228, D_800E3D7C,
   D_8006DE24 and this function's own 5-parameter prototype; D_80083460 and
   D_800814A0 come from structs.h. */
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
    u32 cc2;
    u32 cc3;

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
        cc2 = 0x4000;
        cc3 = 0x3FFF;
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
        if ((*(volatile u16 *)(w + 0x46) & cc2) == 0)
        {
            tbl = D_8006DE24;
            n = (*(u16 *)(w + 0x46) & cc3) - 1;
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
