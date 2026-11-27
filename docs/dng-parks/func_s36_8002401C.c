/* PARK: func_s36_8002401C, csrc/ovl_dng_s36.c, agent-h322, 2026-11-27.
   Previous park: agent (unnamed), at 478 built / 479 target, 65 aligned rows.

   TARGET 479 words.  NOW 479 BUILT, 7 ALIGNED DIFFERENCES (aligndiff.py),
   ALL SEVEN REGISTER-ONLY: 0 opcode, 0 immediate, 0 position.  aligndiff
   itself prints "STRUCTURALLY COMPLETE -- the whole residue is allocation".
   dngfam.py: 1 member, 479 words, so this is the whole yield.
   dngfam.py --landed on 2026-11-27: one family left in the whole set and it
   is func_s20_80026010, not this.

   THE LENGTH FAULT IS CLOSED.  It was never one fault, it was two of
   opposite sign, exactly as the previous park said: the spawn loop was two
   words SHORT and the velocity divide one word OVER.  Both are fixed and the
   body has been at the right length through every step since.

   PROGRESS, every figure from aligndiff.py on a onefunc.py standalone probe
   that was first confirmed to agree with the full unit (478/65 both ways):

       previous park, as inherited                478 w /  65 rows
       + jitter destination inline, `m' deleted   481 w / 206
       + ch2 base and its v+0x6 load hoisted
         above the ch1 store, via `s32 c'         480 w / 190
       + case 0's slot pointer split out to `r2'  480 w / 187
       + `q = (u8 *)np + 0x20' hoisted ABOVE
         the three rand() calls                   479 w /  35
       + `r' shared with case 0 again (r2 split
         REVERTED on top of the q hoist)          479 w /  18
       + case 0's (h - 0x14) pointer folded into
         `r', its slot pointer into `r2'          479 w /  10
       + loc[2]'s value carried in `n' instead
         of `b'                                   479 w /   7

   Confirmed in the REAL UNIT, not only the probe: 479/479, 7 rows.

   ================================================================
   RETRACTED, AND THE PROOF IS LEFT STANDING BELOW
   ================================================================

   THE PREVIOUS PARK'S CENTRAL CLAIM IS FALSE.  It said that writing the
   jitter destination inline makes "loop.c's move_movables HOIST the
   &D_800DECF8 pair out of the spawn loop", and it built its whole "narrow
   question for whoever picks this up" on that.  It does not.  I read the
   .loop dump for BOTH bodies -- the kept `m' body and the inline body -- and
   move_movables makes IDENTICAL decisions in each.  Both print exactly two
   `moved' pairs and the same five `savings 1 not desirable' lines:

       with `m'      Loop from 104 to 310: 75 real insns
                     Insn 140 regno 115 (life 2) savings 2  moved
                     Insn 142 regno 116 (life 1) forces 140  moved
                     Insn 267 regno 152 (life 2) savings 2  moved
                     Insn 269 regno 153 (life 1) forces 267  moved
       inline        Loop from 104 to 313: 77 real insns
                     Insn 140 regno 115 (life 2) savings 2  moved
                     Insn 142 regno 116 (life 1) forces 140  moved
                     Insn 270 regno 155 (life 2) savings 2  moved
                     Insn 272 regno 156 (life 1) forces 270  moved

   The two hoisted pairs are func_s36_800249DC's address and D_800DECF8's; I
   read the symbol_refs out of the preheader insns 1177..1183 rather than
   inferring them.  So loop.c hoists D_800DECF8 in the KEPT body too, and the
   previous park's threshold arithmetic (29 * savings * lifetime >= insn_count)
   is correctly quoted but decides nothing here, because it comes out the same
   both times.  Its figure `regno 154 (life 6), savings 2 moved' does not
   appear in either dump; regno 154 is the 0x101010 constant and it is
   `savings 1 not desirable'.

   WHAT ACTUALLY DIFFERS IS DOWNSTREAM OF loop, AND IT IS REGISTER PRESSURE.
   loop.c moves the pair into the preheader in both bodies.  Whether it STAYS
   there depends on whether global_alloc can afford a callee-saved register
   for a pseudo live across the whole loop, which contains five calls
   (func_8003FD64, func_8004491C and three rand()).  With `m' there is no
   callee-saved register to spare, the pseudo is rematerialised, and the `la'
   lands back inside the loop where the target has it.  Delete `m' and $s8
   comes free, the pseudo keeps it, and the preheader grows a real
   `lui'/`addiu' pair at words 47..48.

   AND THAT HOIST COSTS ONE WORD, NOT TWO, AND NOT WHERE IT LOOKS.  The
   preheader pair is two words and the in-loop pair the target has is also
   two words, so the materialisation itself is a wash.  The cost is that the
   two insns are no longer INSIDE the loop's basic block, so sched1 has two
   fewer dependency-free fillers for the load-delay slots in the q + 0x1C ..
   q + 0x3C store chain, and one slot that the target fills with the 0x101010
   `lui' becomes a nop.  Measured: the surplus word is a nop at word 100
   where the target has `lui $v1, (0x101010 >> 16)'.  A park that counts the
   preheader pair as the two words is counting the wrong thing.

   THE FIX IS TO DENY THE PSEUDO ITS REGISTER, and the cheapest way is to
   give the loop one more call-crossing local at no word cost.  Moving
   `q = (u8 *)np + 0x20' from after the three rand() calls to before them
   does it: 479 w / 35 rows from 480 / 187.  Note sched1 SINKS the `addiu'
   back below the calls anyway, so the emitted position is unchanged -- what
   changed is `reg_n_calls_crossed', which flow computes BEFORE sched1 runs,
   on the pre-schedule order.  So a local can be priced as call-crossing by
   the allocator while the final schedule never has it crossing a call.
   That is the whole lever and it is written up in docs/matching-levers.md.

   ALSO RETRACTED, AND THIS ONE WAS MINE, MADE AND DISPROVED IN THE SAME
   SESSION.  I proved that case 0's slot pointer must be a local of its own,
   because sharing `r' with the spawn loop forces `r' into a callee-saved
   register and leaves a `move $a1, $s0' copy the target does not have (the
   target loads `lw $a1, 0xC($fp)' straight into the argument register).  The
   proof is correct and the copy is real -- on the 480-word base.  On the
   479-word base it is FALSE: re-sharing `r' with case 0 goes 35 -> 18 rows
   and the copy is gone, because making `r' a global allocno is what lets `q'
   win $s0.  A correct proof applied to the wrong base.  Re-price after every
   change that moves the word count.

   ================================================================
   THE RESIDUE: ONE FAULT, 7 ROWS
   ================================================================

   Words 30, 35, 37, 41, 43, 44, 45 -- the spawn-count local `n' is in $v1
   and the target has it in $a0.  Nothing else in the body differs at all.

       built   li $v1,-1 / li $v1,8 / subu $v1,$v1,$v0 / move $s3,$v1
       target  addiu $a0,$zero,-1 / addiu $a0,$zero,8 /
               subu $a0,$v1,$v0 / addu $s3,$a0,$zero

   `n' is a global allocno: it is set in five switch arms and read once after
   the join at `for (a = n; a >= 0; a--)'.  In the target it takes $a0, the
   register that held the decremented p + 0x50 value until that value dies at
   word 28's `sll $v0, $a0, 16'.  In this build it takes $v1, the lowest-
   numbered free register at its birth, because $v1's previous tenant (the
   0x14 constant in the case-1 arm, and the dispatch selector on the paths
   that jump away) is dead by then.  Both allocations are legal; for the
   target's, `n' has to CONFLICT with $v0 and $v1, and here it conflicts with
   neither.

   Each merge of another value into `n' has moved it one register along --
   $v0 with `n' carrying only the spawn count, $v1 once loc[2] rides in it
   too -- so the direction is right and one more conflict should reach $a0.
   I did not find the one that does.

   WHAT THIS SWEEP HELD CONSTANT, so the next reader does not redo it:

     -- the p + 0x50 decrement stays `*(u16 *)(p + 0x50) -= 1;' as its own
        statement.  Merging it into `n' so that `n' chains from the
        decremented value into the switch result -- which is exactly the
        register reuse the target shows -- is 479 w / 17 rows, worse, both
        with the `(s16)n' cast on the case-1 arm and without it.
     -- the dispatch selector is one read.  Both bodies load p + 0xA once for
        the gate and the switch, so I never tried to split it, and making `n'
        conflict with the selector by keeping it live longer is untried.
     -- `for (a = n; a >= 0; a--)' with two variables is kept, on the
        previous park's measurement that one variable loses the
        `addu $s3, $a0, $zero' copy the target has.  I did not re-price it.
     -- the switch arm ORDER and the arm bodies are untouched.

   MEASURED AND REJECTED on the 479-word / 10-row base, for the loc[2] value:
       `n' (kept)                                  479 w /   7
       `a'                                         479 w /  10
       a fresh `c'                                 478 w /  35   loses a word
       `b', as inherited                           479 w /  10
   and for `n' itself on the 7-row base:
       `c' merged into `n' as well                 479 w /  44
       `n' declared after `a'                      479 w /   7   flat
       `q' given its own loop-local `qq'           480 w / 187   hoist returns

   MEASURED AND REJECTED for the D_800DECF8 hoist, all on the 479-word base
   before the q hoist was found, and all still hoisting:
       `r->unk_08 = *(u32 *)(D_800DECF8 + 0x4)'    477 w / 206
       `((UnkElem *)D_800DECF8)->unk_04'           477 w / 204
       `(UnkElem *)&D_800DECF8[0]' for the store   479 w / 206
       `|= 0xC' moved after the unk_00 store       477 w / 204
       `h = D_800DECF8' local, both uses through
         the local                                 477 w / 210
       `*(u32 *)q = (u32)p' moved between the
         unk_00 store and the read-back            479 w / 211
       `*(u16 *)(q + 0x4C) = 0' moved there        480 w / 192
       a dead self-store through np->unk_08 there  482 w / 189
   The read-back is NOT the lever: the target forwards the stored address too
   -- it reads `lw $v0, 0x4($v1)' through the copy `addu $v1, $t0, $zero',
   not from r->unk_00 -- so D_800DECF8 has two uses in the target as well.

   NO JUMP TABLE.  jtcheck reports 0 tables in ovl_dng_s36 and the seven-case
   dispatch is emit_case_nodes' balanced compare tree, so the arm-order trap
   does not apply to this body.

   PROTOTYPES AND WIDTHS THAT ARE LOAD-BEARING -- unchanged from the previous
   park, and flagged again because they are still the reason this body
   compiles as it does:
     -- func_800A3820 is LANDED in csrc/ovl_dungeon_8009F644.c as
        `u8 func_800A3820(s16)', and that prototype cannot produce this call
        site's sign extension.  The park keeps a unit-local alias
        `s32 func_800A3820_i(s16) __asm__("func_800A3820")'.  The landed
        definition is NOT touched.
     -- `(s16)' on func_800BCB04's result is load-bearing: without it the
        body is two words shorter.
   NEW IN THIS PARK, and both are mine to measure rather than the
   dispatcher's, because they are casts at a single site:
     -- case 0's `(h - 0x14)' pointer is carried in `r', a `UnkSlot *', and
        read as `*(u8 *)((u8 *)r + 0x24)'.  That is a cast at one site, not a
        shared struct field.
     -- `s32 c' is a new local, not a field or a prototype.

   ASSUMPTIONS, MARKED AS SUCH.  I have established that flow runs before
   sched1 and that `reg_n_calls_crossed' is therefore computed on the
   pre-schedule order -- that is in dump.sh's own pass table and it predicted
   the q-hoist result before I measured it.  I have NOT established WHY the
   target's `n' conflicts with $v0 and $v1; I have not read .lreg or .greg
   for the five switch-arm blocks, and the pass I have not established is
   LOCAL-ALLOC's conflict construction for a global allocno set in several
   arms.  Everything above about loop.c and about $s8 is measured from the
   dumps, not inferred.

DECLARATIONS
UnkNode *func_8003FD64(s32, void *);
s32 func_8004491C(UnkNode *, u32);
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
s32 func_800A3820_i(s16) __asm__("func_800A3820");
s32 func_800A05A4(u8 *p, s32 x, s32 y, s16 dir, s32 n);
s32 func_800BCB04(s32, s32, s16);
s32 func_800A56E0(s32);
void func_80044A50(UnkNode *);
void func_800419EC(u16, u32);
s32 func_8009D218(u8 *, s32, u8 *);
s32 func_800C8900(u8 *, s16, s16);
void func_s36_800249DC(u8 *, UnkVec *, UnkSlot *);
void func_s36_80024B60(u8 *, UnkVec *, UnkSlot *);
s32 func_s36_80024798(u8 *, UnkVec *);
s32 func_s36_80024C7C(u8 *);
void func_s36_8002506C(u8 *, s16);
extern u8 D_80083498[];
extern u8 D_80045340[];
extern u8 D_800DECF8[];
extern s32 D_8008346C;
extern u8 D_800E3D68;
END DECLARATIONS

   D_800814A0 and UnkNode/UnkSlot/UnkElem/UnkVec come from include/structs.h,
   and `rand' from common.h.  The five func_s36_* above are this unit's own
   landed bodies, all DEFINED BELOW this one in csrc/ovl_dng_s36.c, so in the
   unit they need the forward declarations listed here -- parksplice drops
   them automatically and says so, which is expected, not park rot.

   UNIT GATE, run on scratch/azure-dng/agent-h403/ovl_dng_s36.c: 6 definitions
   and 0 stubs, func_s36_8002401C IS in the named set, names 6 == rows 6, five
   matches of `\b0 differing' for the five siblings, my body 479/479.  Every
   sibling is byte-identical to the same measurement on committed
   csrc/ovl_dng_s36.c -- the changed-row set is empty.  `make' was never run
   and the permuter was never run. */
void func_s36_8002401C(u8 *p, UnkVec *v, UnkSlot *s)
{
    u8 *e;
    u8 *f;
    UnkNode *g;
    UnkNode *np;
    UnkSlot *r;
    UnkSlot *r2;
    u8 *q;
    u8 *h;
    s32 n;
    s32 a;
    s32 b;
    s32 c;
    s16 loc[3];

    e = *(u8 **)p;
    f = *(u8 **)(e - 0x14);
    g = (UnkNode *)(e - 0x20);
    *(u16 *)(p + 0x50) -= 1;
    if (*(s16 *)(p + 0xA) > 0)
    {
        switch (*(s16 *)(p + 0xA))
        {
        case 1:
            n = 0x14 - *(s16 *)(p + 0x50);
            break;
        case 2:
            n = 8;
            break;
        case 0xF0:
        case 0xF1:
            n = 8;
            break;
        default:
            n = -1;
            break;
        }
        for (a = n; a >= 0; a--)
        {
            np = func_8003FD64(0x312, D_80083498);
            if (np != NULL)
            {
                func_8004491C(np, (u32)D_80045340);
                r = (UnkSlot *)np->unk_0C;
                np->unk_10 = (u32)func_s36_800249DC;
                q = (u8 *)np + 0x20;
                *(s16 *)((u8 *)np->unk_08 + 0x2) = *(u16 *)((u8 *)v + 0x2) + (rand() & 0x1FF) - 0x100;
                *(s16 *)((u8 *)np->unk_08 + 0x6) = *(u16 *)((u8 *)v + 0x6) + (rand() & 0x1FF) - 0x100;
                *(s16 *)((u8 *)np->unk_08 + 0xA) = *(u16 *)((u8 *)v + 0xA) + (rand() & 0xF) - 0x8;
                *(s32 *)(q + 0x1C) = v->unk_00;
                *(s32 *)(q + 0x20) = v->unk_04;
                *(s32 *)(q + 0x24) = v->unk_08;
                *(s32 *)(q + 0x34) = v->unk_0C;
                *(s32 *)(q + 0x38) = v->unk_10;
                *(s32 *)(q + 0x3C) = v->unk_14;
                *(u16 *)(q + 0x48) = *(u16 *)(p + 0x50);
                r->unk_1E = 0x1000;
                r->unk_1C = 0x1000;
                r->unk_10 = 0x20;
                *(u32 *)r->unk_0C = 0x101010;
                r->unk_00 = (UnkElem *)D_800DECF8;
                r->unk_14 |= 0xC;
                r->unk_08 = r->unk_00->unk_04;
                r->unk_04 = 0;
                r->unk_05 = 0;
                *(u32 *)q = (u32)p;
                *(u16 *)(q + 0x4C) = 0;
            }
        }
    }
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        r2 = (UnkSlot *)g->unk_0C;
        if (func_8003DE58((u8 *)r2->unk_08, r2, loc, 0) == NULL)
        {
            loc[1] = 0;
            loc[0] = 0;
            if ((*(u16 *)(f + 0x14) & 0x8000) != 0)
            {
                n = -0x30;
            }
            else
            {
                n = 0;
            }
            loc[2] = n;
        }
        h = (u8 *)func_800A05A4(e, *(u8 *)(f + 0x24), *(u8 *)(f + 0x25), *(s16 *)(e + 0x2A),
                                (s16)func_800A3820_i(0x24));
        *(u32 *)(e + 0x60) = (u32)h;
        if (h == NULL)
        {
            *(u8 *)(e + 0x72) = *(u8 *)(f + 0x24);
            *(u8 *)(e + 0x73) = *(u8 *)(f + 0x25);
        }
        else
        {
            r = (UnkSlot *)*(u8 **)(h - 0x14);
            if ((*(u16 *)((u8 *)r + 0x14) & 0x8000) != 0 && (s->unk_14 & 0x8000) != 0)
            {
                *(u16 *)(p + 0xA) = 0xF0;
                break;
            }
            *(u8 *)(e + 0x72) = *(u8 *)((u8 *)r + 0x24);
            *(u8 *)(e + 0x73) = *(u8 *)((u8 *)r + 0x25);
        }
        v->unk_00 = ((UnkVec *)g->unk_08)->unk_00 + (loc[0] << 16);
        v->unk_04 = ((UnkVec *)g->unk_08)->unk_04 + (loc[1] << 16);
        v->unk_08 = ((UnkVec *)g->unk_08)->unk_08 + (loc[2] << 16);
        func_8004491C((UnkNode *)(p - 0x20), (u32)func_s36_80024798);
        a = __builtin_abs(*(s8 *)(e + 0x72) - *(u8 *)(f + 0x24));
        b = __builtin_abs(*(s8 *)(e + 0x73) - *(u8 *)(f + 0x25));
        if (a < b)
        {
            a = b;
        }
        if (a < 4)
        {
            a = 4;
        }
        *(u16 *)(p + 0x50) = a * 4;
        a = *(s8 *)(e + 0x72) * 0x40 + 0x20;
        b = *(s8 *)(e + 0x73) * 0x40 + 0x20;
        c = *(s16 *)((u8 *)v + 0x6);
        v->unk_0C = ((a - *(s16 *)((u8 *)v + 0x2)) / *(s16 *)(p + 0x50)) << 16;
        v->unk_10 = ((b - c) / *(s16 *)(p + 0x50)) << 16;
        a = (s16)func_800BCB04(*(s8 *)(e + 0x72) * 0x40 & 0xFFC0, *(s8 *)(e + 0x73) * 0x40 & 0xFFC0,
                               *(u16 *)((u8 *)g->unk_08 + 0xA) - 0x30) -
            0xC0;
        v->unk_14 = ((a - *(s16 *)((u8 *)v + 0xA)) / *(s16 *)(p + 0x50)) << 16;
        *(u16 *)(p + 0x52) = 0;
        func_800A56E0(0x300);
        *(u16 *)(p + 0xA) += 1;
        break;
    case 1:
        if (*(s16 *)(p + 0x50) >= 0)
        {
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
        }
        *(u16 *)(p + 0x52) += 1;
        if (*(s16 *)(p + 0x52) >= 8)
        {
            *(u16 *)(p + 0x52) = 4;
        }
        if (*(s16 *)(p + 0x50) <= 0 && *(s16 *)(p + 0x52) == 7)
        {
            *(u16 *)(p + 0x50) = 8;
            *(u16 *)(p + 0xA) += 1;
        }
        break;
    case 2:
        *(u16 *)(p + 0x52) += 1;
        if (*(s16 *)(p + 0x50) == 2 && *(u32 *)(e + 0x60) != 0)
        {
            np = func_8003FD64(0x302, D_80083498);
            if (np != NULL)
            {
                func_8004491C(np, (u32)func_s36_80024C7C);
                np->unk_10 = (u32)func_s36_80024B60;
                q = (u8 *)np + 0x20;
                *(u16 *)(q + 0xC) = *(s8 *)(e + 0x72) * 0x40;
                *(u16 *)(q + 0xE) = *(s8 *)(e + 0x73) * 0x40;
                *(u16 *)(q + 0x10) = *(u16 *)((u8 *)v + 0xA);
                *(u32 *)q = (u32)p;
                *(u16 *)(q + 0x4C) = 0;
            }
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            if (*(u32 *)(e + 0x60) != 0)
            {
                *(u16 *)(p + 0xA) = 0xF0;
            }
            else
            {
                func_80044A50((UnkNode *)(p - 0x20));
                *(u16 *)(p + 0xA) = 0xFF;
            }
        }
        break;
    case 0xF0:
        func_80044A50((UnkNode *)(p - 0x20));
        *(u16 *)(p + 0x50) = 0xA;
        func_800419EC(8, 0x10);
        *(u16 *)(p + 0xA) += 1;
        break;
    case 0xF1:
        func_s36_8002506C(*(u8 **)(e + 0x60), *(s16 *)(p + 0x50));
        if (*(s16 *)(p + 0x50) == 6 && func_8009D218(*(u8 **)(e + 0x60), 4, e) == 0 &&
            *(u8 **)(e + 0x60) != NULL)
        {
            func_800C8900(*(u8 **)(e + 0x60), D_800E3D68 == 0xFF ? 0xFF : 0x10, 4);
        }
        if (*(s16 *)(p + 0x50) <= 0)
        {
            func_80044A50((UnkNode *)(p - 0x20));
            *(u16 *)(p + 0xA) = 0xFF;
        }
        break;
    case 0xFF:
        if ((*(u32 *)(p + 0x10) & 0x8000) != 0)
        {
            *(u32 *)(p + 0x10) &= ~0x8000;
        }
        else
        {
            *(u16 *)(p + 0x50) = 0xA;
            *(u16 *)(p + 0xA) += 1;
        }
        break;
    case 0x100:
        if (*(s16 *)(p + 0x50) < 0)
        {
            D_8008346C = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}
