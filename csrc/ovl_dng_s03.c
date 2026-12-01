#include "common.h"

s32 rand(void);

/* func_s03_80024020 takes this function's ADDRESS at its line 130, and the
   definition is below, so the unit needs the forward declaration once both
   land. Without it the spliced park reports `func_s03_800245B4' used prior to
   declaration and cannot be measured at all. */
void func_s03_800245B4(u8 *p);

INCLUDE_ASM("asm/nonmatchings/ovl_dng_s03", func_s03_80024020);

/* 282 words, 0 differing. THE WHOLE 113-ROW REGISTER RESIDUE THIS PARK
   CARRIED WAS TWO PARTITION DECISIONS IN THE `h'/`y' BLOCK, AND THE OLD
   DIAGNOSIS ("one swap of two callee-saved registers; give `y' two more
   weighted references") WAS THE WRONG AXIS.
   (1) `h' MUST HAVE EXACTLY ONE SET. `h = (y>>1) + ((y>>3)*(y>>4));' and
   then `h = -(h + j);' gave it two, and local-alloc.c:472 drops any pseudo
   with reg_n_sets != 1, so `h' became a GLOBAL allocno and global handed it
   $s3; every other callee-saved assignment cascaded off that. Split into
   `h' and `h2' and local-alloc combines the chain into ONE quantity in $s0,
   which is what the target's $s0 holds from `sra $s0,$s1,1' through
   `negu $s0,$s0'. Alone: 113 -> 106 rows.
   (2) THE CLAMP, THE func_800BCB04 RESULT, `-*(s16 *)(p + 0xE)' AND BOTH
   LOOP COUNTERS ARE ONE C VARIABLE `n' -- a cross-value partition merge, the
   one thing partsweep.py deliberately will not try. Merged, that pseudo's
   range spans the `h' chain, so it conflicts with $s0 and takes $s1; `p'
   conflicts with it and with hard reg 16, so `p' falls to $s2, which is
   where the target has it. Alone (without the split): 116 rows, WORSE than
   doing nothing. The two only pay together: 113 -> 8.
   (3) THE SECOND JITTER NEEDS ITS OWN LOCAL `j2'. Reusing `j' for both
   `(rand() & 7) + 8' values left `sra $s0,$s1,1'/`addiu $s1,$zero,3' and
   `addiu $s3,$s2,0x18' two slots late behind the jitter's `andi'/`addiu':
   8 rows -> 2.
   (4) `*(s16 *)(rec + 0xA) = 0;' PRECEDES `*(s16 *)(rec + 0x8) = 0;'. The
   target stores 0x1A($sp) before 0x18($sp); source order decides it. 2 -> 0.
   Also load-bearing, inherited and re-confirmed: `j'/`j2' must be their own
   locals rather than `h + ((rand() & 7) + 8)' inline, or fold-const
   reassociates to `(h + 8) + (rand() & 7)' at both sites and cse1 shares one
   `addiu 8' -- 281 words, one short. `func_800BCB04' returns s32 and the
   result is cast `(s16)' (the sll 16/sra 16 pair at words 155-156).
   Per-frame step of a four-corner billboard actor. `p + 0x52' is a countdown
   whose PRE-decrement value is tested, and on expiry a two-case switch on
   `p + 0x56' advances the state, case 1 falling into case 2 when
   `p + 0x54' is negative. The corners live at `p + 0x28 + i*8' as
   (dx, dy, jitter) triples; state <2 lays out a diamond of half-height
   `h = (n>>1) + ((n>>3)*(n>>4))', re-jitters each corner's third halfword
   with `rand() & 0xF', and hands func_800DBA90 a `u8 rec[0x20]' rotation
   record. State >=2 decays the p+0x48..0x4A colour by a quarter and drifts
   the corners. Rejected spellings: `i++; i--' in the second loop (29 rows on
   the parked body, 19 with the split, a regression once `n' is merged);
   `h++; h--' before the p+0x32 store (109 alone, 23 with the i pair);
   merging only `y' into `n' (106) or only the counters into `n' (10);
   `h = n >> 1; h = h + ...' split in two (8); `h2 = -h - j' (13);
   `j = rand()' with `(j & 7) + 8' inline (7). */
s32 func_80064584(s32);
s32 func_800644B8(s32);
s32 func_800BCB04(s32, s32, s16);
void func_800DBA90(u8 *);
void func_s03_800245B4(u8 *p);

void func_s03_800245B4(u8 *p)
{
    u8 rec[0x20];
    s32 n;
    s32 h;
    s32 h2;
    s32 j;
    s32 j2;
    s32 w;

    *(u16 *)(*(u8 **)p + 0x52) |= 0x8000;
    if ((s16)((*(u16 *)(p + 0x52))--) < 0)
    {
        *(s16 *)(p + 0x56) = *(u16 *)(p + 0x56) + 1;
        switch (*(s16 *)(p + 0x56))
        {
        case 1:
            *(s16 *)(p + 0x52) = 5;
            if (*(s16 *)(p + 0x54) >= 0)
            {
                break;
            }
            *(s16 *)(p + 0x56) = *(u16 *)(p + 0x56) + 1;
            /* fallthrough */
        case 2:
            *(s16 *)(p + 0x52) = 0xC;
            *(s32 *)(p + 0x10) = *(s32 *)(p + 0x10) * 2;
            *(s32 *)(p + 0x14) = *(s32 *)(p + 0x14) * 2;
            break;
        }
    }
    if (*(s16 *)(p + 0x56) == 1 && *(s16 *)(p + 0x52) < 5)
    {
        *(s16 *)(p + 0x54) = 1;
        p[0x48] += (0xFF - p[0x48]) >> 2;
        p[0x49] += (0x80 - p[0x49]) >> 2;
    }
    else if (*(s16 *)(p + 0x56) < 2)
    {
        n = (-*(s16 *)(p + 0xE) >> 2) + 0xF;
        if (n < 0x10)
        {
            n = 0x10;
        }
        p[0x48] = ((rand() & 0xF) + 0xBE) * 16 / n;
        p[0x49] = ((rand() & 0xF) + 0x91) * 16 / n;
        p[0x4A] = ((rand() & 0xF) + 0xA) * 16 / n;
    }
    *(s16 *)(p + 0x4C) = (*(u16 *)(p + 0x4C) + ((rand() & 0xFF) - *(u16 *)(p + 0xE) * 4)) & 0xFFF;
    if (*(s32 *)(p + 0xC) < -0x300000 || *(s16 *)(p + 0x56) == 3)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if (*(s16 *)(p + 0x56) == 0)
    {
        *(s32 *)(p + 0x4) += *(s32 *)(p + 0x10);
        *(s32 *)(p + 0x8) += *(s32 *)(p + 0x14);
    }
    n = (s16)func_800BCB04(*(u16 *)(p + 0x6), *(u16 *)(p + 0xA), *(u16 *)(p + 0x50) - 0x30);
    if (n < 0x200)
    {
        *(s16 *)(p + 0x50) = n;
    }
    if (*(s16 *)(p + 0x56) < 2)
    {
        w = *(s32 *)(p + 0x18) + 0x1700;
        *(s32 *)(p + 0xC) += w;
        *(s32 *)(p + 0x18) = w;
        n = -*(s16 *)(p + 0xE);
        j = (rand() & 7) + 8;
        h = (n >> 1) + ((n >> 3) * (n >> 4));
        *(s16 *)(p + 0x32) = h + j;
        *(s16 *)(p + 0x28) = *(s16 *)(p + 0x32);
        j2 = (rand() & 7) + 8;
        h2 = -(h + j2);
        *(s16 *)(p + 0x42) = h2;
        *(s16 *)(p + 0x38) = h2;
        *(s16 *)(p + 0x40) = 0;
        *(s16 *)(p + 0x3A) = 0;
        *(s16 *)(p + 0x30) = 0;
        *(s16 *)(p + 0x2A) = 0;
        *(s16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 0x100;
        for (n = 3; n >= 0; n--)
        {
            *(s16 *)(p + 0x2C + n * 8) = rand() & 0xF;
        }
        *(u8 **)rec = p + 0x28;
        *(u8 **)(rec + 0x4) = p + 0x28;
        *(s16 *)(rec + 0xA) = 0;
        *(s16 *)(rec + 0x8) = 0;
        *(s16 *)(rec + 0xC) = *(u16 *)(p + 0x4C);
        *(s16 *)(rec + 0x10) =
            *(u16 *)(p + 0x6) +
            (func_80064584(*(s16 *)(p + 0x4E) + *(s16 *)(p + 0xE) * 16) >> 8);
        *(s16 *)(rec + 0x12) =
            *(u16 *)(p + 0xA) +
            (func_800644B8(*(s16 *)(p + 0x4E) + *(s16 *)(p + 0xE) * 16) >> 8);
        *(s16 *)(rec + 0x14) = *(u16 *)(p + 0x50) + *(u16 *)(p + 0xE) * 2;
        *(s16 *)(rec + 0x18) = 4;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
    }
    else
    {
        p[0x48] -= p[0x48] >> 2;
        p[0x49] -= p[0x49] >> 2;
        p[0x4A] -= p[0x4A] >> 2;
        if (*(s16 *)(p + 0x52) < 0xA)
        {
            for (n = 3; n >= 0; n--)
            {
                *(s16 *)(p + 0x28 + n * 8) = *(u16 *)(p + 0x28 + n * 8) + *(u16 *)(p + 0x12);
                *(s16 *)(p + 0x2A + n * 8) = *(u16 *)(p + 0x2A + n * 8) + *(u16 *)(p + 0x16);
            }
        }
    }
}

/* 153 words, 0 differing. Walks a linked list of nodes at `arg0' (next at
   e-8, the successor's cursor being that pointer + 0x20) and for each one
   emits four semi-transparent POLY_F3 triangles -- one per SVECTOR in the
   0x28+i*8 array -- into D_80083160's OT, each with its own DR_MODE.
   Each triangle's three corners are the single projected point jittered by
   rand(): +1/+1, -1/+1, (rand()&4)-2 / -1.

   DERIVED FROM func_800A2AF8 (ovl_town.c), which dngcallee found at 6/7
   symbols; dngtwin found nothing at all for this unit.  That donor's frame
   (-0x38, 8 saves) is not this one's (-0x48, 10 saves), so only its
   STATEMENTS carried over: the Unk80083160 allocator pair, SetSemiTrans,
   the func_80067F20/GetTPage pair and the two addPrims.

   Three facts, each priced ALONE against the otherwise-matching body:

   * **`sxy' MUST BE A SCALAR, NOT `u16 sxy[2]'.** 36 aligned differences as
     an array.  gcc 2.7.2's assign_stack_local takes alignment from
     BIGGEST_ALIGNMENT for a BLKmode local, so u16[2] occupies EIGHT bytes
     and `vars' comes out 16 against the target's 8 -- frame -0x50, every
     save displacement shifted, and RotTransPers's third argument at
     sp+0x20 instead of sp+0x1C.  A two-field struct (DVECTOR) is BLKmode
     too and would cost the same.  Read through `((u16 *)&sxy)[k]' the slot
     is SImode, four bytes, and the frame closes.

   * **`e = arg0;' BEFORE `g = &D_80083160;' -- worth 4 rows** (7 against
     3).  Written the other way round the `lui %hi(D_80083160)' is the first
     real insn, so sched2 interleaves the prologue saves starting at $s5 and
     `sw $fp'/`addu $fp, $a0' land fourth and fifth instead of first and
     second.  Nothing else in the body moves.

   * **THE LOOP EXIT IS A `break' BEFORE THE ADVANCE, NOT A `do/while' AFTER
     IT -- worth the last 3 rows.**  Spelled
     `nxt = *(u32 *)(e - 8); e = (u8 *)(nxt + 0x20); } while (nxt != 0);'
     the load, the add and the test are ONE basic block, `nxt' is a
     block-local quantity, and local-alloc hands it $v0 -- MIPS defines no
     REG_ALLOC_ORDER, so the default ascending order reaches reg 2 before
     reg 4.  With the `break' between the test and the advance the add sits
     in its own block, `nxt' is live out of the test block, so it is a
     GLOBAL allocno and global.c gives it $a0, which is what the target has.
     dbr then pulls the advance back into the branch's delay slot either
     way, so the emitted word order is identical and only the register
     differs.  The three rows are `lw'/`bnez'/`addiu'.

   MEASURED AND FREE, so NOT reasons this lands: `nxt' declared first among
   the locals rather than last (3 rows either way); `nxt' as `u8 *' with
   pointer arithmetic rather than `u32' (3 rows either way); and reusing the
   parameter `arg0' as the temp instead of a separate `nxt', which the
   "suggested register" ladder predicts should claim $a0 and does NOT -- 7
   rows, identical to not doing it, because `arg0' is a global allocno whose
   prologue copy is in another block.

   func_80067F20 rides an implicit declaration here, as it does at the eight
   other carved call sites (ovl_dng_b06/b09/b19/b20/b23); that is what makes
   GetTPage's `u_short' return arrive as `andi $a3, $v0, 0xFFFF'. */
s32 func_s03_80024A1C(u8 *arg0)
{
    Unk80083160 *g;
    POLY_F3 *p;
    DR_MODE *dm;
    u8 *e;
    u8 *q;
    s32 i;
    s32 otz;
    s32 sxy;
    s32 pz;
    u32 nxt;

    e = arg0;
    g = &D_80083160;
    for (;;)
    {
        q = e;
        for (i = 3; i >= 0; i--)
        {
            dm = (DR_MODE *)*(u32 *)(g->unk_00 + 0x8D0);
            *(u32 *)(g->unk_00 + 0x8D0) = (u32)(dm + 1);
            p = (POLY_F3 *)*(u32 *)(g->unk_00 + 0x8D0);
            *(u32 *)(g->unk_00 + 0x8D0) = (u32)(p + 1);
            *(u32 *)&p->r0 = *(u32 *)(q + 0x48);
            SetPolyF3(p);
            SetSemiTrans(p, 1);
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, (*(s16 *)(q + 0x54) > 0) ? 1 : 3, 0, 0), 0);
            otz = RotTransPers((SVECTOR *)(q + 0x28 + i * 8), (long *)&sxy, (long *)&pz,
                               (long *)&pz) -
                  8;
            p->x0 = ((u16 *)&sxy)[0] + (rand() & 1) + 1;
            p->y0 = ((u16 *)&sxy)[1] + (rand() & 1) + 1;
            p->x1 = ((u16 *)&sxy)[0] - (rand() & 1) - 1;
            p->y1 = ((u16 *)&sxy)[1] + (rand() & 1) + 1;
            p->x2 = ((u16 *)&sxy)[0] + (rand() & 4) - 2;
            p->y2 = ((u16 *)&sxy)[1] - (rand() & 1) - 1;
            if ((u32)otz < 0x1E0)
            {
                addPrim((u32 *)(g->unk_00 + 0xB0) + otz, p);
                addPrim((u32 *)(g->unk_00 + 0xB0) + otz, dm);
            }
        }
        nxt = *(u32 *)(e - 8);
        if (nxt == 0)
        {
            break;
        }
        e = (u8 *)(nxt + 0x20);
    }
    return 0;
}
