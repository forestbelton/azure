/* func_s51_80024B38 -- the object's master state machine, a five-way jump
   table on the node's +0xA.  LANDED, agent-h341, batch 35.
   746 words target, 746 words candidate, 0 DIFFERING (ovlverify, masked) and
   0 aligned differences.  Was parked at 746/746, 95 differing (ovlverify),
   94 aligned (92 register-only + one insert/delete pair).
   Family: ONE member, so nothing replicates off it.

   THE 94 ROWS WERE FOUR DECISIONS, NOT NINETY-FOUR, AND THREE OF THE FOUR
   WERE ALREADY IN THE PARK'S OWN MEASUREMENT TABLE -- TWO OF THEM UNDER
   `WRONG' OR `WORSE' LABELS.  The closing set, in the order it was found:

     1. q's allocation rank, lifted above n's            94 -> 31
     2. the 0xB block's -0x18 pointer as its OWN local   31 -> 27
     3. g1/g2 merged AND case 4's -0x14 pointer given
        the SAME local as case 3's e1                    27 ->  8
     4. the 10 loop-note levels moved OFF the statement
        that abuts func_8004491C's call setup             8 ->  0

   (1) THE RANK, AND THE PARK'S ARITHMETIC WAS RIGHT BY LUCK.  The park priced
   from `.flow' (q 10/51, n 58/271) and concluded q needs 16 references.  The
   dump global_alloc actually prices is `.lreg' -- calibrated on this body's
   24 allocnos and on func_s66_800242D4's 13, both printed `;; regs to
   allocate:' orders reproduce EXACTLY from
   `(int)((floor_log2(refs) * refs / length) * 10000)' over `.lreg''s
   `used N times across M insns', and from no other dump.  `.lreg' gives
   q 10/52 -> 5769 and n 58/249 -> 11646, so q needs floor_log2(r)*r > 60.6 at
   length 52, i.e. r >= 16 -- the same answer the park reached from different
   numbers.  Use `.lreg', not `.flow', and note that `.lreg' DOUBLES a
   PARAMETER's length (p prints 118/1264 here) while leaving others alone.

   THE RANK IS THE WHOLE REGISTER RESIDUE.  Needed order is q > n > i; this
   body had n > i > q.  Lifting q alone gives q=$s2, n=$s3, i=$s4, p=$s5 --
   the target's six callee-saved assignments exactly -- and the two hoisted
   0x80 constants follow into $s2 through find_reg's pass 0 with no rank of
   their own, as the park predicted.  So all 92 register-only rows were ONE
   decision.  Lowering n instead is unreachable: it needs <= 31 references
   against 58, or length > 502 against 249.

   (2) and (3) ARE "WORSE ALONE, NECESSARY IN COMBINATION", MEASURED BOTH
   WAYS.  From the 94-row body the park measured the 0xB-block local at 179
   and the g/e merge at 747 words / 107, and recorded the merge as costing a
   word.  Both figures are real and both are about the WRONG BASE.  Re-priced
   from the 31-row body: the 0xB local is 746 / 27 and the merge is 746 / 8 --
   NO WORD COST.  And the device-free trio on its own, with no rank lift at
   all, is 746 / 160 -- SIXTY-SIX ROWS WORSE THAN THE PARKED BODY.  A linear
   sweep cannot reach this body from any direction.

   The split halves q's weighted references (10 -> 6, because the four 0xB
   refs sat at depth 1 while case 3's three sit at depth 2 inside the `for'),
   so the wrapper count must rise with it -- which is exactly the park's own
   observation that "5 wrappers on q + a separate 0xB-block local" measured 27.

   (4) THE INSERT/DELETE PAIR WAS NEVER A sched1 SOURCE-ORDER FAULT, AND THE
   PARK'S OPEN QUESTION IS ANSWERED NO.  The park asked whether case 3's
   `addiu $s2, $s3, 0x20' schedule "could be a cause of" the register residue,
   on the ground that sched1 runs before local-alloc.  It is not a cause: the
   register residue closed with NO statement reorder whatsoever.  And the
   position rows are not a property of the source order either --
   the device-free body above has 158 register rows and ZERO position rows.
   What decides them is WHERE THE LOOP NOTES SIT.  Measured:

     wrappers immediately before `n->unk_10 = ...; func_8004491C(...)'   8
     wrappers after `n->unk_10 = ...', still before the call             7
     the q store moved to AFTER the call                                 4
     wrappers on the FAR q store in the `i != 0' arm                     0

   That is `docs/matching-levers.md''s LOOP_BEG lever holding again: a loop
   note attaches to the first insn AFTER it, and with the wrapper abutting the
   call the barrier lands on the call's own argument setup, so the target's
   `addu $a0 / lui $a1 / addiu $a1' triple cannot be hoisted above the q
   store.  Put the notes where nothing needs to move across them.
   Mark as NOT ESTABLISHED: which pass actually places the three-insn q-store
   group between the setup and the `jal' -- sched1, sched2 and the delay-slot
   filler were not separated here, only the note placement was.

   THE DEVICE IS 10 NESTING LEVELS AND THAT IS THE POINT, NOT AN EMBARRASSMENT.
   q needs 16 weighted references, the split leaves it 6, and the only far q
   reference is the single `*(s16 *)(q + 0x2A) = 8;' store, so each level buys
   exactly 1.  A `do { } while (0)' emits nothing; at 746 words exact no word
   is available; and `flow.c:2122' adds `loop_depth' per reference.  So the
   honest reading is the park's own: the body's SHAPE is the target's (0
   opcode, 0 immediate rows at the exact word count) and the residue was a
   reference WEIGHT, which means the original very likely had these stores
   inside a macro or loop nest that the emitted stream cannot show.

   WHAT WAS SWEPT AND DID NOT MOVE, from the 27-row body (all 746 words):
     case 4's 0x808080 store before the `&= 0xEFFFFFFF'           29
     case 4's -0x14 pointer given its own NEW local               27  FREE
     case 3's `k = ...' before the e1[0xC] store              745 /  41  short
     case 3's `e1 = ...' before the `|= 0x10000000'               27  FREE
     g1/g2 merged, e's left separate                              27
     only the e's merged, g1/g2 left separate                     13
   and after landing: dropping the now-unused `u8 *g2;' declaration is FREE.

   THE JUMP TABLE, RE-CHECKED ON THE LANDED BODY.  `tools/cdkgcc -O2 -G0 -S'
   emits `.rdata / .align 3 / $L110: .word $L3, $L4, $L8, $L49, $L106' with
   those five labels at ascending positions in the text (lines 68, 120, 220,
   793, 1053 of the .s), five entries, NO pad word, and `grep -c '$LC'' is
   ZERO -- no literal pool anywhere in the body.  That is the same ascending
   case-value == ascending entry-address order as jtbl_s51_80024048.
   `ovlverify' cannot see this, so the zero above is not proof for it; this
   compile is.

   EVERYTHING THE PARK SETTLED THAT IS STILL LOAD-BEARING, UNCHANGED:
   * THE convert.c CAST AT SEVEN SITES -- every jitter store is
     `*(s16 *)dst = (s16)(*(u16 *)src - K) + (rand() & M)', the cast around
     the SUBTRACTION.  Without it `convert_to_integer' takes the narrowed
     type's signedness from the u16 operand, -0x10 becomes 0xFFF0, and
     ori+addu replaces addiu with a negative immediate.  K/M are 0x10/0x1F,
     then 0x8/0xF for x,y and 0x10/0x1F for z, then 0x20/0x3F in case 3.
   * THE ARITY ALIAS IS REQUIRED.  func_s51_800243D8 is DEFINED in this unit
     with one parameter, above this body, so its prototype is in scope; case
     1's site sets $a0, $a1 AND $a2, all dead after the call and computed only
     for it.  The DECLARATIONS block carries
     `void func_s51_800243D8_3(u8 *, UnkVec *, u8 *) __asm__("func_s51_800243D8");'
     and the landed one-parameter definition is left alone.
   * THE TYPEDEF `UnkDngS58Name12' (u8 b[0xC], alignment 1) IS DELIBERATELY
     NOT IN THE DECLARATIONS BLOCK.  The landed func_s51_800243D8 in this unit
     already uses it, so a copy in the block is a redefinition that stops the
     unit compiling.  `parkcheck --splice' passes either way, so it is not
     checking the splice against the committed unit's declarations -- that gap
     is still there.
   * The donor is the landed func_s58_80025D68 (csrc/ovl_dng_s58.c); its eight
     SELECTION facts are all in this body and its BUDGET facts are void here
     (donor eight saves, this body ten).  dngtwin found no carved sibling at
     ratio >= 0.70.
   * The three RotTransPers declcheck warnings for this unit are pre-existing
     in csrc/ovl_dng_s51.c inside the landed func_s51_800244E4.

   GATE: `ovlverify' over every real definition in the unit copy --
   11 names, 11 rows, every row `0 differing', exit status 0, zero stubs left
   in the unit, and func_s51_80024B38 present in the name list by name.
   `relocheck' was NOT run: it requires a built tree and this agent does not
   run `make', so the %hi/%lo SYMBOL IDENTITIES in this body are unverified by
   that tool and remain the dispatcher's to check.

DECLARATIONS
extern s16 D_80082E86;
extern u16 D_80082E94;
extern u8 D_80082E80[];
extern u8 D_800256EC[];
extern u8 D_80025704[];
extern u8 D_80025710[];
extern u8 D_800DE870[];
extern u8 D_800DEB28[];
extern u8 D_800DED28[];
extern s16 D_8002571C;
extern u8 D_80045340[];
UnkNode *func_8003FC64(s32);
s32 func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
void func_8003DB94(void *, void *, s32);
void func_800A56E0(s32);
s32 func_80053EF0(s32);
void func_800B8FC8(u8 *, s32 *, s32 *, s32, s32);
s32 rand(void);
u8 *func_s51_800249F0(u8 *p, UnkVec *b, u8 *c, u8 *s, s32 e, s32 f, s32 g, s32 col);
void func_s51_80024798(UnkNode *a, s16 b, u32 c, s16 d, s16 dx, s16 dy, s16 dz);
void func_s51_800248B8(u8 *p, u8 *b, u8 *c);
void func_s51_8002492C(u8 *p, u8 *b, u8 *c);
void func_s51_800243D8_3(u8 *, UnkVec *, u8 *) __asm__("func_s51_800243D8");
END DECLARATIONS
*/
void func_s51_80024B38(u8 *p, UnkVec *b, u8 *c)
{
    RECT r;
    DVECTOR w;
    UnkNode *n;
    u8 *q;
    u8 *o;
    u8 *d1;
    u8 *d2;
    u8 *d3;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *g1;
    u8 *e1;
    u8 *e2;
    UnkVec *m;
    UnkSlot *s;
    s32 i;
    s32 k;
    s16 t;

    *(s16 *)(p + 0x2A) = *(u16 *)(p + 0x2A) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(s32 *)(D_800814A8 + 0xF4) = 0;
        D_80082E86 = 6;
        *(u8 **)(p + 0x64) = func_s51_800249F0(p, b, c, D_80025704, 1, 0x1000, 0x1000, 0x808080);
        *(u8 **)(p + 0x68) = func_s51_800249F0(p, b, c, D_80025710, 2, 0xE00, 0xE00, 0xE0E0E0);
        t = *(u16 *)(p + 0xA) + 1;
        D_8002571C = 1;
        *(s16 *)(p + 0xA) = t;
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        ((s16 *)p)[0x10] = 0x14;
        *(s16 *)(D_800814A8 + 0xA6) = *(u16 *)(D_800814A8 + 0xA6) - 1;
        *(u8 *)(D_800814A8 + 0xA8) = p[0x8];
        ((s16 *)p)[0x13] = *(u16 *)(D_800814A8 + 0x2A);
        ((s16 *)p)[0x5] = ((u16 *)p)[0x5] + 1;
        func_s51_800243D8_3(p, b, c);
        if (*(u8 **)(p + 0x68) != NULL)
        {
            r.x = 0x340;
            r.y = 0x100;
            r.w = 0x40;
            r.h = 0x40;
            w.vx = 0x360;
            w.vy = 0x120;
            func_800B8FC8(*(u8 **)(p + 0x68), (s32 *)&r, (s32 *)&w, 0, 1);
        }
        if (*(u8 **)(p + 0x64) != NULL)
        {
            r.x = 0x340;
            r.y = 0x100;
            r.w = 0x40;
            r.h = 0x40;
            w.vx = 0x360;
            w.vy = 0x120;
            func_800B8FC8(*(u8 **)(p + 0x64), (s32 *)&r, (s32 *)&w, 1, 1);
        }
        break;
    case 2:
        if (--*(s16 *)(p + 0x20) <= 0)
        {
            *(s16 *)(p + 0x20) = 0x10;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        if (*(s16 *)(p + 0x20) == 0x13)
        {
            func_800A56E0(func_80053EF0(4) != 2 ? 0x300 : 0x4300);
        }
        if (*(s16 *)(p + 0x20) < 0xB)
        {
            h1 = D_80082E80;
            if (func_8003DF74(*(u8 **)(h1 + 0x8), (UnkSlot *)h1, (s16 *)(p + 0xC), 0) != 0)
            {
                for (i = 0; i < 4; i++)
                {
                    func_s51_80024798((UnkNode *)(D_800814A8 - 0x20), *(s16 *)(p + 0x26), 0x2020F0,
                                      (rand() & 0x7F) | 0x60, *(s16 *)(p + 0xC), *(s16 *)(p + 0xE),
                                      *(s16 *)(p + 0x10));
                }
                for (i = 0; i < 4; i++)
                {
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        *(s16 *)((u8 *)n + 0x4A) = 8;
                        n->unk_10 = (u32)func_s51_8002492C;
                        func_8004491C(n, (u32)D_80045340);
                        s = (UnkSlot *)n->unk_0C;
                        s->unk_14 |= 0xC;
                        m = n->unk_08;
                        if ((rand() & 1) == 0)
                        {
                            s->unk_14 |= 1;
                        }
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                        d1 = D_80083780;
                        *(s16 *)((u8 *)m + 0x2) += *(u16 *)(d1 + 0x2);
                        *(s16 *)((u8 *)m + 0x6) += *(u16 *)(d1 + 0x6);
                        *(s16 *)((u8 *)m + 0xA) += *(u16 *)(d1 + 0xA);
                        if (i != 0)
                        {
                            *(s16 *)((u8 *)m + 0x2) =
                                (s16)(*(u16 *)((u8 *)m + 0x2) - 0x10) + (rand() & 0x1F);
                            *(s16 *)((u8 *)m + 0x6) =
                                (s16)(*(u16 *)((u8 *)m + 0x6) - 0x10) + (rand() & 0x1F);
                            *(s16 *)((u8 *)m + 0xA) =
                                (s16)(*(u16 *)((u8 *)m + 0xA) - 0x10) + (rand() & 0x1F);
                        }
                        s = (UnkSlot *)n->unk_0C;
                        if (i != 0)
                        {
                            s->unk_10 = 0x20;
                            s->unk_1E = 0x1000;
                            s->unk_1C = 0x1000;
                            func_8003DB94(s, D_800DED28, 0);
                            *((u8 *)s + 0xE) = 0x80;
                            *((u8 *)s + 0xD) = 0x80;
                            *((u8 *)s + 0xC) = 0x80;
                        }
                        else
                        {
                            s->unk_1E = 0x2000;
                            s->unk_1C = 0x2000;
                            s->unk_10 = 0x20;
                            func_8003DB94(s, D_800DEB28, 0);
                            *((u8 *)s + 0xE) = 0x80;
                            *((u8 *)s + 0xD) = 0x80;
                            *((u8 *)s + 0xC) = 0x80;
                        }
                    }
                }
                if (*(s16 *)(p + 0x20) < 6)
                {
                    *(s16 *)(p + 0x18) = (*(s16 *)(p + 0xC) + *(s16 *)(p + 0x12)) / 2;
                    *(s16 *)(p + 0x1A) = (*(s16 *)(p + 0xE) + *(s16 *)(p + 0x14)) / 2;
                    *(s16 *)(p + 0x1C) = (*(s16 *)(p + 0x10) + *(s16 *)(p + 0x16)) / 2;
                    for (i = 0; i < 4; i++)
                    {
                        func_s51_80024798((UnkNode *)(D_800814A8 - 0x20), *(s16 *)(p + 0x26),
                                          0x2020F0, (rand() & 0x7F) | 0x60, *(s16 *)(p + 0x18),
                                          *(s16 *)(p + 0x1A), *(s16 *)(p + 0x1C));
                    }
                    for (i = 0; i < 4; i++)
                    {
                        n = func_8003FC64(0x212);
                        if (n != NULL)
                        {
                            *(s16 *)((u8 *)n + 0x4A) = 8;
                            n->unk_10 = (u32)func_s51_8002492C;
                            func_8004491C(n, (u32)D_80045340);
                            s = (UnkSlot *)n->unk_0C;
                            s->unk_14 |= 0xC;
                            m = n->unk_08;
                            if ((rand() & 1) == 0)
                            {
                                s->unk_14 |= 1;
                            }
                            *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0x18);
                            *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0x1A);
                            *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x1C);
                            d2 = D_80083780;
                            *(s16 *)((u8 *)m + 0x2) += *(u16 *)(d2 + 0x2);
                            *(s16 *)((u8 *)m + 0x6) += *(u16 *)(d2 + 0x6);
                            *(s16 *)((u8 *)m + 0xA) += *(u16 *)(d2 + 0xA);
                            if (i != 0)
                            {
                                *(s16 *)((u8 *)m + 0x2) =
                                    (s16)(*(u16 *)((u8 *)m + 0x2) - 0x8) + (rand() & 0xF);
                                *(s16 *)((u8 *)m + 0x6) =
                                    (s16)(*(u16 *)((u8 *)m + 0x6) - 0x8) + (rand() & 0xF);
                                *(s16 *)((u8 *)m + 0xA) =
                                    (s16)(*(u16 *)((u8 *)m + 0xA) - 0x10) + (rand() & 0x1F);
                            }
                            s = (UnkSlot *)n->unk_0C;
                            if (i != 0)
                            {
                                s->unk_10 = 0x20;
                                s->unk_1E = 0x1000;
                                s->unk_1C = 0x1000;
                                *((u8 *)s + 0xE) = 0x80;
                                *((u8 *)s + 0xD) = 0x80;
                                *((u8 *)s + 0xC) = 0x80;
                                func_8003DB94(s, D_800DED28, 0);
                            }
                            else
                            {
                                s->unk_1E = 0x2000;
                                s->unk_1C = 0x2000;
                                s->unk_10 = 0x20;
                                *((u8 *)s + 0xE) = 0x80;
                                *((u8 *)s + 0xD) = 0x80;
                                *((u8 *)s + 0xC) = 0x80;
                                func_8003DB94(s, D_800DEB28, 0);
                            }
                        }
                    }
                }
                *(s16 *)(p + 0x12) = *(u16 *)(p + 0xC);
                *(s16 *)(p + 0x14) = *(u16 *)(p + 0xE);
                *(s16 *)(p + 0x16) = *(u16 *)(p + 0x10);
            }
        }
        if (*(s16 *)(p + 0x20) == 0xB)
        {
            n = func_8003FC64(0x212);
            if (n != NULL)
            {
                *(s16 *)((u8 *)n + 0x4A) = 6;
                n->unk_10 = (u32)func_s51_800248B8;
                func_8004491C(n, (u32)D_80045340);
                s = (UnkSlot *)n->unk_0C;
                s->unk_10 = 0x20;
                s->unk_06 = 8;
                s->unk_14 |= 0xC;
                o = *(u8 **)(D_800814A8 - 0x18);
                m = n->unk_08;
                *(s32 *)((u8 *)m + 0x0) = *(s32 *)(o + 0x0);
                *(s32 *)((u8 *)m + 0x4) = *(s32 *)(o + 0x4);
                *(s32 *)((u8 *)m + 0x8) = *(s32 *)(o + 0x8);
                h2 = D_80082E80;
                if (func_8003DF74(*(u8 **)(h2 + 0x8), (UnkSlot *)h2, (s16 *)(p + 0xC), 0) != 0)
                {
                    *(s32 *)((u8 *)m + 0x0) += *(s16 *)(p + 0xC) << 16;
                    *(s32 *)((u8 *)m + 0x4) += *(s16 *)(p + 0xE) << 16;
                    *(s32 *)((u8 *)m + 0x8) += *(s16 *)(p + 0x10) << 16;
                }
                s = (UnkSlot *)n->unk_0C;
                s->unk_1E = 0x80;
                s->unk_1C = 0x80;
                *((u8 *)s + 0xE) = 0x80;
                *((u8 *)s + 0xD) = 0x80;
                *((u8 *)s + 0xC) = 0x80;
                *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_800256EC;
                s->unk_08 = (u32)((u8 *)n + 0x92);
            }
        }
        break;
    case 3:
        if (*(s16 *)(p + 0x20) >= 0xD)
        {
            for (i = 0; i < 4; i++)
            {
                n = func_8003FC64(0x212);
                if (n != NULL)
                {
                    q = (u8 *)n + 0x20;
                    *(s16 *)(q + 0x2A) = 0xC;
                    n->unk_10 = (u32)func_s51_8002492C;
                    func_8004491C(n, (u32)D_80045340);
                    s = (UnkSlot *)n->unk_0C;
                    s->unk_10 = 0x60;
                    s->unk_14 |= 0xC;
                    if ((rand() & 1) == 0)
                    {
                        s->unk_14 |= 1;
                    }
                    m = n->unk_08;
                    h3 = D_80082E80;
                    if (func_8003DF74(*(u8 **)(h3 + 0x8), (UnkSlot *)h3, (s16 *)(p + 0xC), 0) != 0)
                    {
                        d3 = D_80083780;
                        *(s16 *)(p + 0xC) = *(u16 *)(p + 0xC) + *(u16 *)(d3 + 0x2);
                        *(s16 *)(p + 0xE) = *(u16 *)(p + 0xE) + *(u16 *)(d3 + 0x6);
                        *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + *(u16 *)(d3 + 0xA);
                        if (i != 0)
                        {
                            do
                            {
                                do
                                {
                                    do
                                    {
                                        do
                                        {
                                            do
                                            {
                                                do
                                                {
                                                    do
                                                    {
                                                        do
                                                        {
                                                            do
                                                            {
                                                                do
                                                                {
                                                                    *(s16 *)(q + 0x2A) = 8;
                                                                } while (0);
                                                            } while (0);
                                                        } while (0);
                                                    } while (0);
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                            s->unk_10 = 0x20;
                            *(s16 *)(p + 0xC) = (s16)(*(u16 *)(p + 0xC) - 0x20) + (rand() & 0x3F);
                            *(s16 *)(p + 0xE) = (s16)(*(u16 *)(p + 0xE) - 0x20) + (rand() & 0x3F);
                            *(s16 *)(p + 0x10) =
                                (s16)(*(u16 *)(p + 0x10) - 0x20) + (rand() & 0x3F);
                        }
                    }
                    *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                    *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                    *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                    s = (UnkSlot *)n->unk_0C;
                    s->unk_1E = 0x1000;
                    s->unk_1C = 0x1000;
                    *((u8 *)s + 0xE) = 0x80;
                    *((u8 *)s + 0xD) = 0x80;
                    *((u8 *)s + 0xC) = 0x80;
                    if (i != 0)
                    {
                        func_8003DB94(s, D_800DEB28, 0);
                    }
                    else
                    {
                        func_8003DB94(s, D_800DE870, 0);
                    }
                }
            }
        }
        g1 = *(u8 **)(D_800814A8 + 0x60);
        if (g1 != NULL)
        {
            *(s32 *)(g1 + 0x1C) |= 0x10000000;
            e1 = *(u8 **)(g1 - 0x14);
            e1[0xC] = *(s16 *)(p + 0x20) * 127 / 16 - 0x80;
            k = (0x10 - *(s16 *)(p + 0x20)) * 8;
            e1[0xE] = k;
            e1[0xD] = k;
        }
        if ((D_80082E94 & 0x8000) != 0 || --*(s16 *)(p + 0x20) < 0)
        {
            *(s16 *)(p + 0xA) = 4;
        }
        break;
    case 4:
        if (D_8002571C == 0)
        {
            g1 = *(u8 **)(D_800814A8 + 0x60);
            if (g1 != NULL)
            {
                *(s32 *)(g1 + 0x1C) &= 0xEFFFFFFF;
                e1 = *(u8 **)(g1 - 0x14);
                *(s32 *)(e1 + 0xC) = 0x808080;
            }
            e2 = (u8 *)&D_80083460;
            *(s32 *)(e2 + 0xC) = 0;
            D_80082E86 = 0;
            *(s16 *)(e2 + 0xA) = *(u16 *)(e2 + 0xA) - 1;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        else
        {
            D_8002571C = 0;
        }
        break;
    }
}
