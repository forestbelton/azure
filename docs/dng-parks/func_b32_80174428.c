/* PARK func_b32_80174428  (ovl_dng_b32, agents h143/h149/h309/h392, batch 35)

   340 target words, 340 candidate words, 18 ALIGNED DIFFERENCES.
   WORD-EXACT.  THE ROW COUNT WENT UP (15 -> 18) AND THAT IS DELIBERATE:
   this body is now in the TARGET'S REGISTER BASIN and the 15-row body was
   not.  h149's own closing instruction was `rank on whether the `srl' writes
   a register other than the `lhu's AND the index ending in $a0 -- not on
   score, and not on row count'.  THIS IS THE FIRST SPELLING IN FOUR AGENTS
   THAT DOES BOTH.  If you re-rank on rows you will revert it; don't.
   The 15-row spelling is recorded verbatim at the bottom of this header.

   dngfam: 1 member, 340 words.  IT OWNS jtbl_b32_801708F0 -- 6 entries,
   cases 0..5 in table order, no default among them, case 0 falls through
   into case 1.  A ZERO HERE IS NOT PROOF: settle arm order with a
   standalone `tools/cdkgcc -S' and read the .rdata labels in address order.

   ===== h392, 2026-11-26: GROUP A IS SOLVED AT THE MECHANISM LEVEL =====

   WHAT CHANGED IN THE BODY (three lines):
     * the facing halfword is read into its own `u32 fw' local, and that
       local is SHARED with case 3's three arithmetic sites;
     * `u0'/`u1' are GONE -- both lookups are MEM-form single expressions
       `*(s16 *)((s32)D_8006CCD8 + kk)'.
   Each half ALONE is a loser (fw-shared alone 340/21, MEM-form alone
   340/18, both previously rejected); TOGETHER they are 340/18 with five of
   Group A's six head register rows gone.  This is the brief's `price PAIRS'
   case exactly, and the park's own MEASURED AND REJECTED table is what hid
   it: both halves are in it, separately, as rejections.

   THE HEAD NOW EMITS THE TARGET'S REGISTERS:
     built   srl $a0, $a2, 8      target  srl $a0, $v0, 8
             andi $a0, $a0, 0xE           andi $a0, $a0, 0xE      <- MATCH
             addu $v1, $a0, $v1           addu $v1, $a0, $v1      <- MATCH
             addu $a0, $a0, $v0           addu $a0, $a0, $v0      <- MATCH
             lh   $s3, 0($v1)             lh   $s3, 0($v1)        <- MATCH
             lh   $s4, 0($a0)             lh   $s4, 0($a0)        <- MATCH
   index = $a0, base1 = $v1, base2 = $v0.  Group A's register rotation --
   the thing three agents and ~40 cells could not move -- is GONE.

   WHY IT WORKS, FROM local-alloc.c (read, not inferred):

   (1) THE CHAIN BREAK.  `combine_regs' (local-alloc.c:1791) refuses a tie
       on FOUR source-reachable conditions, and the park only ever named
       two.  The full list for a pseudo-to-pseudo tie is
         * :1831  `reg_qty[ureg] < 0'          (USED reg non-local / 2 deaths)
         * :1856  `reg_qty[sreg] == -1'        (SET reg not eligible)
         * :1860+ `reg_qty[sreg] >= -1'        (SET reg ALREADY HAS A QUANTITY)
         * :1870  no REG_DEAD note for ureg on this insn (USED reg does not
                  die here)
       h309 named only the first two and reached the second.  THE THIRD AND
       FOURTH WERE NEVER TRIED and they are the ones that keep the broken-off
       pseudo LOCAL instead of handing it to global_alloc.
       The `fw' local reaches the FIRST one (fw spans block 0 and case 3, so
       reg_basic_block < 0, so reg_qty < 0, so the lhu->srl tie is refused).

   (2) WHY THE MEM-FORM IS THE OTHER HALF -- IT IS A LIFETIME LEVER ON THE
       BASES, NOT ON THE INDEX.  `QTY_CMP_PRI' (local-alloc.c:1693) is
       confirmed verbatim as h149 states it:
         floor_log2(qty_n_refs) * qty_n_refs * qty_size / (death - birth)
       with `find_free_reg' scanning hard regs ASCENDING (no REG_ALLOC_ORDER
       on this port, verified at local-alloc.c's `#ifdef REG_ALLOC_ORDER').
       So the FIRST-allocated quantity takes $v0, the second $v1, the third
       $a0 -- and the index must be allocated THIRD.
       The park spent nineteen cells trying to LOWER the index's priority.
       The MEM-form RAISES THE BASES' instead: naming the symbol in its own
       statement (`u0 = (s32)D_8006CCD8; u0 += kk;') expands the symbol
       FIRST, giving base1 an 11-insn range and PRI 1.091; the INDIRECT_REF
       -of-a-PLUS form `*(s16 *)((s32)SYM + kk)' expands the INDEX first and
       forces the symbol LAST (the lever file's
       `(D_80086A40 + bank)->f ... life 1' fact, from expr.c's ARRAY_REF vs
       INDIRECT_REF paths), which collapses both bases' ranges and lifts
       their PRI above the index's.  Read off `.lreg' for the OLD body:
         index 7 refs / 6 insns  PRI 2.333
         base2 6 refs / 10 insns PRI 1.200
         base1 6 refs / 11 insns PRI 1.091
       -- those three numbers are reproduced exactly (regs 99+100+84,
       105+85, 96+86 in the `.lreg' dump), so h149's arithmetic is CORRECT;
       what was wrong was treating the index as the only movable term.

   (3) RETRACTED: `the index must stay LOCAL and the park's qty_compare
       arithmetic is the only road' (h309).  The index is local here and the
       road taken was the BASES' arithmetic.  h309's PROOF STANDS -- making
       the index non-local does land $a1, for the reason given (global.c's
       find_reg pass 0 excludes `regs_someone_prefers', which holds $a0) --
       it just was not the only road.
   (3b) CONFIRMED, NOT RETRACTED: MODES_TIEABLE_P on MIPS really is
       float-class equality only (mips.h:1462-1466, read this session), so
       no integer-mode spelling can break a `combine_regs' tie in this
       block.  Do not spend a cell on it.

   THE WHOLE REMAINING GROUP A RESIDUE IS ONE FAULT: `fw' IS A GLOBAL
   ALLOCNO IN $a2 AND THE TARGET'S IS A LOCAL QUANTITY IN $v0.
   Eight of the eighteen rows are downstream of that single choice:
     row  18  `lhu $a2' where the target has `lhu $v0'
     row  20  the `srl's SOURCE register
     rows 9/10 + 11/12 + 20/21 (six position/register rows)
          base2's `lui'/`addiu' float EARLY in my build and are PINNED LATE
          in the target -- and h149 (c) already explains why: with base2 in
          $v0 AND THE FACING WORD ALSO IN $v0, the output/anti dependences
          on $v0 at sched2 pin the pair between the `andi' and the `sltiu'.
          My base2 IS in $v0; my facing word is in $a2, so the dependence
          does not exist and the pair floats.  FIX THE FACING WORD'S
          REGISTER AND BASE2'S POSITION COMES FREE.
     rows 6/27  `addu $s0, $a2, $zero' (c's copy) displaced, because $a2 is
          taken.
   Rows 156/168 (2) are the PRICE of the case-3 sharing: the target's case 3
   reads the facing word FRESH into $a0 at both sites, mine reads the shared
   $a2.  So the sharing is NOT the original source -- it is a device that
   buys the chain break and costs 2 rows.

   WHAT TO TRY NEXT, in order, and the arithmetic says what is needed:
     1. THE TARGET'S FACING WORD IS LOCAL TO BLOCK 0 AND DOES NOT DIE AT THE
        `srl'.  That is the only way it can share $v0 with base2 (facing
        dies at word 17, base2 is born at word 20 -- disjoint, so
        find_free_reg can give both $v0).  A LOCAL pseudo that dies at the
        srl is always tied, so the target's facing pseudo must have a SECOND
        USE INSIDE BLOCK 0, between the `andi' and base2's `lui'.  FIND THAT
        USE.  It cannot be an arm (that makes it global: measured $a2 when
        shared with case 3, $s6 when shared with case 2).
     2. OR reach `combine_regs' condition THREE: make the `srl's DESTINATION
        a named local that is ALREADY BORN earlier in block 0.  An in-place
        `+=' adds a SET without adding a DEATH (flow emits no REG_DEAD for a
        reg that is also set in the same insn), so reg_n_deaths stays 1 and
        reg_qty stays -2/local.  I could not find a spelling where cse did
        not fold the first set away -- cse runs before flow, which is
        h309's (4) acting here too.
     3. GROUP B (5 rows, 197/198/202/222/223) IS UNTOUCHED and is the same
        shape as Group A was: state 4's two `sra' results want $a0 and get
        $v1/$v0.  Now that Group A's mechanism is known, read state 4's
        `.lreg' quantities and apply the SAME lever -- the sra's destination
        is the chain end, so ask which quantity in that block should own the
        low registers, not which site reads wrong.

   MEASURED THIS SESSION, all word-exact unless stated:
   | spelling                                                 | words | rows |
   | the body below (fw shared with case 3 + both MEM-form)   |  340  |  18  |
   | fw shared with case 3, u0/u1 KEPT                        |  340  |  21  |
   | `kk' computed before `u0' (the park's cumulative row,    |  340  |  15  |
   |    priced ALONE for the first time -- INERT)             |       |      |
   | fw shared with case 2's `&= 0xFFF' instead of case 3     |  338  |  19  |
   |    (TWO WORDS SHORT: case 2 must re-read from memory)    |       |      |
   Note `fw' must be UNSIGNED (`u32'): as `s32' the head emits `sra' where
   the target has `srl'.

   ===== EVERYTHING BELOW IS THE EARLIER PARK, STILL TRUE =====

   WHAT IT IS.  The bank's six-state "shoved along the corridor" machine.
   State 0 dresses from D_b32_80174EF8 and seeds the velocity at dx*0xC0000;
   state 1 counts p+0x96 down and reverses to -dx*0x40000; state 2 re-dresses
   from D_80174F00 and either arms state 5 or masks the facing to 0xFFF;
   state 3 steps the facing by +-0x80 until it reaches 0x400; state 4 searches
   up to 0x40 tiles with func_800A4E2C / func_800BCB04 for a landing square,
   restoring the original tile if it runs out; state 5 plays the 0x80174FC4 /
   D_80174FD4 animation pair and then does the full hand-back.

   NOT IN DOUBT, so do not re-derive: the whole switch shape and arm order,
   the fall-through from case 0 into case 1, case 2's early `p[0x9B] = 5'
   exit, state 3's `(u16)d[0x2A] >= 0x401 && <= 0xC00' range test, state 4's
   `while (1) { n--; if (n <= 0) ... }' shape with reorg stealing the
   decrement into every back branch's delay slot, and the c+0x2C RELOAD at
   state 5's dress site.  Also NOT IN DOUBT and expensive to re-learn:
     * `s16 dx'/`s16 dy' is 334 words / 53 rows -- `s32' with the `(s16 *)'
       cast in the load is right.
     * the state-0 velocity is `(dx << 19) + (dx << 18)', NOT `dx * 0xC0000'
       (expand_mult loses the `addu': 338 words / 86 rows).
     * state 4 needs POINTER LOCALS for D_80082E80 and D_80081468 assigned
       in the preheader right after `n = 0x40' (named inline: 334 / 53).
     * a dress-table `e' local shared across three switch arms is 31 rows;
       no local at all is 24 and one per arm is 24.  No local is kept.
     * a `do { } while (0)' around state 4's `n--' is 340 / 84 -- the most
       expensive single thing in this body.
     * a split assignment can NEVER buy a second death: cse runs before flow
       and folds it back.  Five spellings, all 340/15 or 340/17.
     * func_b32_80172C90's in-place-update cure (`kk &= 0xE' then
       `kk += (s32)D_8006CCE8') took that body from 19 rows to 0 and is
       16..18 here, in all four variants.  Do not re-derive it.
     * h149's `-da' reading stands: the prologue saves DO NOT EXIST at
       sched1 (they first appear in `.sched2' as insns 856..874), so no
       sched1 argument reaches the save/lui interleave.

   THE 15-ROW SPELLING, to restore if you must: replace the first four lines
   of the body with
       u0 = (s32)D_8006CCD8;
       kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
       u0 += kk;
       dx = *(s16 *)u0;
       u1 = (s32)D_8006CCE8;
       u1 += kk;
       dy = *(s16 *)u1;
   declare `s32 u0; s32 u1;' instead of `u32 fw;', and put case 3 back to
   reading `*(u16 *)(d + 0x2A)' at all three sites.  That is 340 words /
   15 aligned rows, with the head's six register rows back.

   DECLARATIONS
   extern u8 D_80174FC4[];
   extern u8 D_80174FD4[];
   extern u32 D_80081468[2];
   s32 func_800A4E2C(u8 *, u8 *);
   void func_800AA53C(u8 *);
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s16 D_80083228;
   extern u8 D_80082E80[];
   extern u8 D_b32_80174EF8[];
   extern u8 D_80174F00[];
   extern u8 D_80174F58[];
   extern Unk80083462 D_80083460;
   void func_80047784(u8 *, s32, s32);
   void func_800A56E0(s32);
   void func_8009A3D0(s32, s32, s32);
   void func_8009A21C(s32, s32, s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800AD594(u8 *, s32);
   void func_800A4ACC(u8 *);
   s16 func_800BCB04h(s32, s32, s16) __asm__("func_800BCB04");
   void func_b32_801710F4();
   END DECLARATIONS
*/
void func_b32_80174428(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 kk;
    s32 dx;
    s32 dy;
    s16 ox;
    s16 oy;
    s32 n;
    s16 r;
    u32 fw;
    u8 *g;
    u8 *q;
    u8 *t;

    fw = *(u16 *)(d + 0x2A);
    kk = (fw >> 8) & 0xE;
    dx = *(s16 *)((s32)D_8006CCD8 + kk);
    dy = *(s16 *)((s32)D_8006CCE8 + kk);
    switch (p[0x9B])
    {
    case 0:
        func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        *(u8 **)(c + 0x2C) = D_b32_80174EF8;
        func_80047784(c, D_b32_80174EF8[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        b->unk_0C = (dx << 19) + (dx << 18);
        b->unk_10 = (dy << 19) + (dy << 18);
        *(s16 *)(p + 0x96) = 4;
        func_800A56E0(0x80E);
        p[0x9B] += 1;
        /* fall through */
    case 1:
        if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            *(s16 *)(p + 0x96) -= 1;
            if (*(s16 *)(p + 0x96) > 0)
            {
                return;
            }
        }
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(u8 **)(c + 0x2C) = D_80174F58;
        func_80047784(c, D_80174F58[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0;
        b->unk_0C = -dx * 0x40000;
        b->unk_10 = -dy * 0x40000;
        p[0x9B] += 1;
        break;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(u8 **)(c + 0x2C) = D_80174F00;
        func_80047784(c, D_80174F00[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        if ((*(s32 *)(d + 0x1C) & 0x2000) != 0)
        {
            *(s16 *)(p + 0x96) = 7;
            p[0x9B] = 5;
            return;
        }
        *(u16 *)(d + 0x2A) &= 0xFFF;
        p[0x9B] += 1;
        break;
    case 3:
        if (*(s16 *)(d + 0x2A) == 0x400 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            func_80047784(c, 0x37, 0);
            p[0x9B] += 1;
        }
        else if (fw >= 0x401 && fw <= 0xC00)
        {
            *(u16 *)(d + 0x2A) -= 0x80;
        }
        else
        {
            *(u16 *)(d + 0x2A) = (fw + 0x80) & 0xFFF;
        }
        break;
    case 4:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        func_80047784(c, 0x38, 0);
        n = 0x40;
        q = D_80082E80;
        t = (u8 *)D_80081468;
        *(s16 *)(p + 0x96) = 0;
        ox = c[0x24];
        oy = c[0x25];
        while (1)
        {
            n--;
            if (n <= 0)
            {
                c[0x24] = ox;
                c[0x25] = oy;
                break;
            }
            r = (s16)func_800A4E2C(c + 0x24, c + 0x25);
            if (r < 0)
            {
                continue;
            }
            if (r == *(s8 *)(q + 0x26) && *(s16 *)(t + 0x6) >= 2)
            {
                continue;
            }
            if (func_800BCB04h((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)((u8 *)b + 0xA) - 0x80) >= 0x201)
            {
                continue;
            }
            break;
        }
        p[0x9B] += 1;
        break;
    case 5:
        *(s16 *)(c + 0x1C) = *(u16 *)(*(s16 *)(p + 0x96) * 2 + (s32)D_80174FC4);
        *(s16 *)(c + 0x1E) = *(u16 *)(*(s16 *)(p + 0x96) * 2 + (s32)D_80174FD4);
        if (*(s16 *)(p + 0x96) == 4)
        {
            func_800A56E0(0x705);
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            *(s16 *)(p + 0x96) += 1;
            if (*(s16 *)(p + 0x96) < 8)
            {
                return;
            }
        }
        g = (u8 *)&D_80083460;
        *(u16 *)(g + 0xA) -= 1;
        func_800AA53C(d);
        *(s16 *)(d + 0x88) = func_800BCB04h((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)((u8 *)b + 0xA) - 0x80);
        *(u8 **)(c + 0x2C) = D_80174F00;
        func_800AD594(d, 0x200);
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        func_8009A21C(c[0x24], c[0x25], (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_800A2B04(b, c[0x24], c[0x25]);
        *(s16 *)(c + 0x1E) = 0x1000;
        *(s16 *)(c + 0x1C) = 0x1000;
        *(s32 *)(p + 0x8C) = (s32)func_b32_801710F4;
        func_800A4ACC(d);
        d[0x6D] = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        break;
    }
}
