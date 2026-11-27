/* CLOSED: func_b24_80174C64 (ovl_dng_b24) MATCHES.
   530 target words, 530 candidate words, 0 differing (ovlverify, masked),
   0 aligned differences (aligndiff, R rows INCLUDED).  agent h288
   (dir agent-h310), batch 36.  The body below is the matching body; it is
   left here so the dispatcher can splice it, and this file should be
   DELETED when it lands.

   ovlverify --raw reads 52 differing on this body and every one of the 52 is
   a relocation-bearing word -- `j'/`jal' link addresses and the
   %hi/%lo pair for D_800E2468 -- which is exactly what the masking is for.
   aligndiff is the distance measure; it says 0.

   WHAT CHANGED FROM THE PARK, in one line: the INNER p[0xAC] gate gets its
   OWN load local (`h2'), instead of sharing `h' with the outer gate.

   CHECKS.  aligndiff 530/530, 0.  ovlverify 530/530, 0 masked.  declcheck
   b24 --src: 0 with an undeclared or mistyped callee.  relcand: ok
   (2 data symbols, 9 calls), 0 mismatches.  jtcheck: 0 tables reported,
   which is not informative for this unit -- the five-entry table is
   verified instead by the standalone compile, whose .rdata reads
   $L102 $L103 $L105 $L106 $L108 in strictly increasing order, the same
   shape the park recorded, and by aligndiff being 0 across the dispatch.
   UNIT GATE: a DIFFERENTIAL against committed csrc/ovl_dng_b24.c over all
   36 shared function names, each named explicitly, 36 rows for 36 names on
   both sides, diff of the two row sets EMPTY.  NOT RUN: relocheck.py (it
   needs build/csrc/ovl_dng_b24.s, i.e. a build).

   HOW IT WAS FOUND, AND WHAT THE PARK GOT WRONG.

   The park's own body scored 530/3 and the agent that parked it left a
   better base at docs/dng-parks/leads/func_b24_80174C64.sym6.c at 530/6:
   symmetric `h = X; if (h) { q = h; r = q + 0x20; ... }' in BOTH gates.
   THE LEAD WAS THE RIGHT BASE AND ITS 6 ROWS WERE ONE QUESTION.  Both
   reproduced today against the current unit: park 530/3, lead 530/6.  The
   lead's whole residue was six R rows at words 201..212 in which `q' and
   the loop.c-hoisted +0x66 invariant EXCHANGE $v1 and $a0:

       word  target                     lead candidate
       201   move  $a0 <- $v0  [t=$v1]  move  $v1 <- $v0   [q=$a0]
       202   addiu $a2, $v1, 0x20       addiu $a2, $a0, 0x20
       203   lh    $a0, 0x66($a2)       lh    $v1, 0x66($a2)
       205   bnez  $a0                  bnez  $v1
       211   addu  $a3, $a0, $zero      addu  $a3, $v1, $zero
       212   addiu $a0, $v1, 0x28       addiu $a0, $a0, 0x28

   i.e. the target wants q in $v1 and the invariant in $a0; the lead had
   them the other way round.  Both caller-saved: a wrong register WITHIN a
   class, so neither a merge nor a split.

   THE CAUSE IS A HARD-REG PREFERENCE, READ OFF gcc's OWN .greg DUMP, AND
   THE PARK'S allocno_compare ARITHMETIC IS NOT IT.  A standalone
   `tools/cdkgcc ... -dg -dl -S' of the lead reproduces the lead's
   registers exactly and prints:

       ;; 28 regs to allocate: 94 421 89 91 146 339 188 88 186 295 ...
       ;; 88 preferences: 4
       ;; 89 preferences: 2 4
       ;; 421 preferences: 4

   with 88 = q, 89 = h, 91 = r, 221 = the +0x66 invariant, 421 = the giv
   preheader `q + 0x28'.  q (88) is EIGHTH in the allocation order and the
   invariant (221) is EIGHTEENTH -- so q already sorts FIRST, and the park's
   priority margin (0.25 against 0.33) cannot be the cause: the allocno it
   predicted would lose the race wins it and still gets the wrong register.
   RETRACTED: the park's `allocno_compare' reading, and with it the whole
   "q wants 4 or more refs" direction.  This is the eighth recorded cause of
   a register residue and allocno_compare is still the answer to none.

   What actually happens is find_reg's preference step.  q has NO conflict
   with $v1 and the plain two-pass scan would hand it $v1 (lowest
   non-conflicting register, MIPS defines no REG_ALLOC_ORDER), but
   `hard_reg_preferences[88]' contains $a0, so the preference loop
   (global.c, after the scan) overrides best_reg with 4.  The invariant,
   allocated ten places later, then finds $v1 free and takes it.

   AND THE PREFERENCE TRAVELS THROUGH THE SHARED `h'.  expand_preferences
   (global.c:811) unions hard_reg_preferences across a copy, and also across
   any insn whose SET_DEST is an allocno and which carries a REG_DEAD note
   for another allocno.  With ONE `h' for both gates, pseudo 89 is the SAME
   pseudo in both, so the outer gate's chain reaches the inner gate's q:
   89 links to the outer gate's `r = h + 0x20' by its REG_DEAD note, and to
   the inner gate's q by the copy `88 = 89'.  Giving the inner gate its own
   `h2' (pseudo 90) cuts that link, and the dump then reads

       ;; 29 regs to allocate: 96 423 92 148 341 190 88 89 90 188 ...
       ;; 89 preferences: 2 4
       (no 88 line, and no 423 line)

       88 in 3     223 in 4

   -- q loses the preference entirely, takes $v1 from the plain scan, and
   the invariant falls to $a0.  That is the target, byte for byte.

   AND THE PARK'S OPEN INFERENCE -- WHY THE TARGET'S COPY EXISTS AT ALL --
   IS SETTLED, AGAINST THE PARK'S READING.  The park attributed the deleted
   copy to cse1's `make_regs_eqv' keeping the load's pseudo as qty_first_reg.
   It is NOT cse.  Dumping every stage of the lead (-ds -dL -dt -df -dc -dN
   -dl) and tracking the two copies by insn number:

       pass      outer copy (insn 493)   inner copy (insn 548)
       rtl       present                 present
       jump      present                 present
       cse       present                 present
       loop      present                 present
       cse2      present                 present
       flow      present                 present
       combine   GONE                    present

   cse1 leaves BOTH copies standing.  The pass that deletes one is COMBINE,
   and the deciding fact is how many uses the copy's destination still has.
   In the outer gate q has exactly one (`r = q + 0x20'), so combine
   substitutes h into it and deletes the copy.  In the inner gate loop.c had
   emitted the giv preheader as `423 = r + 8' (read off the .loop dump), and
   combine folds that through `r = q + 0x20' into `423 = q + 40' -- creating
   a SECOND use of q in the same pass -- after which the copy cannot be
   substituted and survives.  So the target's surviving reg-to-reg copy is
   evidence that the inner gate's pointer is a COPY of a load whose value is
   ALSO the base of a strength-reduced loop; it is not evidence about cse.

   WHY THE PARK BODY SCORED 3 AND THE LEAD 6: the park body's inner gate is
   `q = <the load>', one pseudo, so there is no copy to delete and none to
   keep -- its 3 rows contain a STRUCTURAL ABSENCE, and that is why six rows
   of one clear question were the better base.  Nothing in the park's 19-row
   priced table was wrong as a figure; what was wrong was the pass.

   WHAT THE PARK ESTABLISHED AND THIS BODY KEEPS UNCHANGED, each still
   load-bearing and none of it re-derived here: stage 1's p[0xB1] machine as
   `switch' + labels + `goto' and NOT `for (;;)' + `continue' (the loop
   spelling measured 520 words / 215 rows, three extra prologue saves);
   `goto past2' after the shared `p[0xB3] = 3; p[0xB1] = 0;' store;
   `p[0xB2] += 1' and not `p[0xB2] = 1' in stage 1 / B1 case 2 / B2 case 0;
   the node-seed store order +0x62 +0x64 +0x68 +0x66; separate `t'/`t2' and
   `tb'/`tb2' locals for the two D_800E2468 row sites; the history shift via
   `dst'/`g' pointers.  The new `h2' is the ONLY change from the lead, and
   the lead's only change from the park was the two gates' spelling.

   The unused-local question was priced, since `h2' adds a declaration:
   compiling the same body with two EXTRA unused locals emits a file
   byte-identical to the one without them (only the .file directive
   differs), so a declaration no RTL refers to is free here.

DECLARATIONS
s32 func_800D5F80(u8 *, u8 *);
extern s16 D_800E2468[][2];
extern u32 D_800E296C;
void func_8009D8A4(void);
s32 func_800A56E0(s32);
s32 func_800BCB04(s32, s32, s16);
END DECLARATIONS
*/
void func_b24_80174C64(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s16 *t;
    s16 *t2;
    s16(*tb)[2];
    s16(*tb2)[2];
    u8 *q;
    u8 *h;
    u8 *h2;
    u8 *dst;
    u8 *r;
    u8 *g;
    s32 k;
    s32 i;
    s32 ang;
    s32 e;

    k = (*(u16 *)(d + 0x2A) >> 9) & 7;
    if (p[0xB3] == 0)
    {
        switch (p[0xB1])
        {
        case 0:
            switch (p[0xB2])
            {
            case 0:
                if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
                {
                    p[0xB3] = 2;
                }
                else if (p[0xB4] >= 7)
                {
                    if ((*(u16 *)(d + 0x2A) & 0x3FF) != 0)
                    {
                        p[0xB2] = 2;
                    }
                    else
                    {
                        p[0xB1] = 1;
                        p[0xB2] = 0;
                        *(s16 *)(p + 0x96) = 0;
                    }
                }
                else if ((*(u16 *)(d + 0x2A) & 0x3FF) != 0)
                {
                    p[0xB2] = 2;
                }
                else if ((s16)func_800D5F80((u8 *)b, d) != 0)
                {
                    *(s16 *)(p + 0x96) = 0x1E;
                    p[0xB2] = 0;
                    p[0xB1] = 0;
                    p[0xB3] += 1;
                    if (*(u8 **)(p + 0xAC) != NULL)
                    {
                        r = *(u8 **)(p + 0xAC) + 0x20;
                        *(s16 *)(r + 0x62) = *(u16 *)((u8 *)b + 0x2);
                        *(s16 *)(r + 0x64) = *(u16 *)((u8 *)b + 0x6);
                        *(s16 *)(r + 0x68) = 0;
                        *(s16 *)(r + 0x66) = 0;
                    }
                }
                else
                {
                    p[0xB2] = 2;
                }
                break;
            case 1:
                if ((*(s16 *)(p + 0x96))-- <= 0)
                {
                    p[0xB2] = 0;
                }
                break;
            case 2:
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + 0x200;
                if (*(s16 *)(d + 0x2A) >= 0x1000)
                {
                    *(s16 *)(d + 0x2A) = 0;
                }
                p[0xB2] = 1;
                *(s16 *)(p + 0x96) = 1;
                p[0xB4] += 1;
                break;
            }
            break;
        case 1:
            switch (p[0xB2])
            {
            case 0:
                if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
                {
                    p[0xB3] = 2;
                    break;
                }
                if ((s16)func_800D5F80((u8 *)b, d) != 0)
                {
                    *(s16 *)(p + 0x96) = 0x1E;
                    p[0xB2] = 0;
                    p[0xB1] = 0;
                    p[0xB3] += 1;
                    break;
                }
                *(s16 *)(p + 0x96) = 3;
                p[0xB2] += 1;
                /* fallthrough */
            case 1:
                if ((*(s16 *)(p + 0x96))-- <= 0)
                {
                    p[0xB2] = 0;
                }
                tb = D_800E2468;
                t = tb[k];
                *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + t[0] * 16;
                *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + t[1] * 16;
                break;
            }
            break;
        }
    }
    if (p[0xB3] == 1)
    {
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            p[0xB3] = 2;
        }
        else if ((*(s16 *)(p + 0xA8))++ < 0x12C)
        {
            h = *(u8 **)(p + 0xAC);
            if (h != NULL)
            {
                q = h;
                r = q + 0x20;
                if ((*(s16 *)(r + 0x66) != 0 || *(s16 *)(r + 0x68) != 0) &&
                    *(s16 *)(r + 0x62) == *(s16 *)((u8 *)b + 0x2) &&
                    *(s16 *)(r + 0x64) == *(s16 *)((u8 *)b + 0x6))
                {
                    goto hit;
                }
                h2 = *(u8 **)(p + 0xAC);
                if (h2 != NULL)
                {
                    q = h2;
                    r = q + 0x20;
                    if (*(s16 *)(r + 0x66) != 0 || *(s16 *)(r + 0x68) != 0)
                    {
                        for (i = 2; i < 6; i++)
                        {
                            if (*(s16 *)(r + 0x66) == *(s16 *)(r + 0x62 + i * 4) &&
                                *(s16 *)(r + 0x68) == *(s16 *)(r + 0x64 + i * 4))
                            {
                                goto hit;
                            }
                        }
                    }
                }
            }
            switch (p[0xB1])
            {
            case 0:
            s0:
                if ((s16)func_800D5F80((u8 *)b, d) == 0)
                {
                    p[0xB1] = 2;
                    p[0xB2] = 0;
                    goto s2;
                }
                p[0xB1] = 1;
                p[0xB2] = 0;
                /* fallthrough */
            case 1:
                switch (p[0xB2])
                {
                case 0:
                s1a:
                    *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + 0x200;
                    if (*(s16 *)(d + 0x2A) >= 0x1000)
                    {
                        *(s16 *)(d + 0x2A) = 0;
                    }
                    *(s16 *)(p + 0x96) = 0;
                    p[0xB2] += 1;
                    break;
                case 1:
                    if ((*(s16 *)(p + 0x96))-- > 0)
                    {
                        break;
                    }
                    if ((*(u16 *)(d + 0x2A) & 0x3FF) != 0)
                    {
                        p[0xB2] = 0;
                        goto s1a;
                    }
                    p[0xB1] = 0;
                    p[0xB2] = 0;
                    goto s0;
                }
                break;
            case 2:
            s2:
                switch (p[0xB2])
                {
                case 0:
                    p[0xB2] += 1;
                    *(s16 *)(p + 0x96) = 3;
                    /* fallthrough */
                case 1:
                    tb2 = D_800E2468;
                    t2 = tb2[k];
                    *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + t2[0] * 16;
                    *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + t2[1] * 16;
                    if ((*(s16 *)(p + 0x96))-- > 0)
                    {
                        break;
                    }
                    if (*(u8 **)(p + 0xAC) != NULL)
                    {
                        r = *(u8 **)(p + 0xAC) + 0x20;
                        for (i = 5; i >= 2; i--)
                        {
                            dst = r + i * 4;
                            g = r + (i - 1) * 4;
                            *(s16 *)(dst + 0x62) = *(u16 *)(g + 0x62);
                            *(s16 *)(dst + 0x64) = *(u16 *)(g + 0x64);
                        }
                        *(s16 *)(r + 0x66) = *(u16 *)((u8 *)b + 0x2);
                        *(s16 *)(r + 0x68) = *(u16 *)((u8 *)b + 0x6);
                    }
                    ang = *(u16 *)(d + 0x2A);
                    *(s16 *)(d + 0x2A) = ang - 0x400;
                    if (*(s16 *)(d + 0x2A) < 0)
                    {
                        *(s16 *)(d + 0x2A) = ang + 0xC00;
                    }
                    if ((s16)func_800D5F80((u8 *)b, d) != 0)
                    {
                        p[0xB2] = 0;
                        p[0xB1] = 0;
                        *(s16 *)(d + 0x2A) = ang;
                    }
                    else
                    {
                        p[0xB1] = 3;
                        p[0xB2] = 0;
                        *(s16 *)(d + 0x2A) = ang;
                    }
                    break;
                }
                break;
            case 3:
                switch (p[0xB2])
                {
                case 0:
                s3a:
                    e = *(u16 *)(d + 0x2A);
                    *(s16 *)(d + 0x2A) = e - 0x200;
                    if (*(s16 *)(d + 0x2A) < 0)
                    {
                        *(s16 *)(d + 0x2A) = e + 0xE00;
                    }
                    *(s16 *)(p + 0x96) = 0;
                    p[0xB2] += 1;
                    break;
                case 1:
                    if ((*(s16 *)(p + 0x96))-- > 0)
                    {
                        break;
                    }
                    if ((*(u16 *)(d + 0x2A) & 0x3FF) != 0)
                    {
                        p[0xB2] = 0;
                        goto s3a;
                    }
                    p[0xB1] = 2;
                    p[0xB2] = 0;
                    goto s2;
                }
                break;
            }
        }
        else
        {
        hit:
            p[0xB3] = 3;
            p[0xB1] = 0;
            goto past2;
        }
    }
    if (p[0xB3] == 2)
    {
        *(u16 *)(d + 0x2A) &= 0xFC00;
        p[0x9B] += 1;
        *(u16 *)(c + 0x14) |= 0x80;
        *(s16 *)(p + 0x92) = 0;
        p[0xB1] = 0;
        *(s16 *)(p + 0x96) = 0;
        *(s16 *)(p + 0xA2) = 0;
        func_8009D8A4();
        D_800E296C |= 0x800000;
        func_800A56E0(0x80F);
    }
past2:
    if (p[0xB3] == 3)
    {
        switch (p[0xB1])
        {
        case 0:
            *(s16 *)(p + 0x96) = 0xA;
            p[0xB1] += 1;
            /* fallthrough */
        case 1:
            if ((*(s16 *)(p + 0x96))-- > 0)
            {
                break;
            }
            p[0xB1] += 1;
            break;
        case 2:
            *(u16 *)(c + 0x14) |= 0x80;
            *(s16 *)(p + 0x96) = 0x14;
            p[0xB1] += 1;
            break;
        case 3:
            if ((*(s16 *)(p + 0x96))-- > 0)
            {
                break;
            }
            *(s16 *)(p + 0x96) = 0x14;
            p[0xB1] += 1;
            break;
        case 4:
            if ((*(s16 *)(p + 0x96))-- > 0)
            {
                break;
            }
            *(u16 *)(d + 0x2A) &= 0xFC00;
            p[0x9B] += 1;
            *(u16 *)(c + 0x14) |= 0x80;
            *(s16 *)(p + 0x92) = 0;
            p[0xB1] = 0;
            *(s16 *)(p + 0x96) = 0;
            *(s16 *)(p + 0xA2) = 0;
            func_8009D8A4();
            D_800E296C |= 0x800000;
            func_800A56E0(0x80F);
            break;
        }
    }
    *(s16 *)(d + 0x88) = func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6),
                                       (s16)(*(u16 *)((u8 *)b + 0xA) - 0x20));
}
