/* func_lo16_800165B8 -- ovl_dng_lo16, 398 target words.
   WORD-EXACT, 52 aligned differences.  Worked by agent lo16-65b8, 2026-11-30.

   MEASURED, in a PRISTINE copy of committed csrc/ + parksplice of THIS park:

       built 398 words, target 398 words, 52 aligned differences

   The park arrived at 396 words / 92 rows.  THE 92 WAS MOSTLY A LENGTH
   ARTEFACT, exactly as the brief predicted: two words were missing, and the
   row count fell 92 -> 76 the moment it went word-exact, then 76 -> 52 on six
   more changes.  Never price anything on this body against the old 92.

   HOW THE TWO MISSING WORDS WERE FOUND -- REUSE THIS, IT IS THE CHEAPEST STEP
   IN THE WHOLE RUN.  aligndiff's "60 position rows" said nothing useful.  What
   localised everything in two commands was:

     1. The OPCODE-MAJOR HISTOGRAM of both streams (candidate minus target).
        At 396 words it read  addiu +2 / addu -5 / lbu +2 / sra -1  -- four
        localised faults netting -2.  `sra -1' pointed straight at a missing
        sign extension; `lbu +2 / addu -2' at a value re-read where the target
        keeps it.
     2. PAIRING THE `jal' INDICES of the two streams.  The running delta
        (0,0,-1,-1,+1,+1,0,-2,-2,...) brackets each fault between two calls,
        which turns a 398-word diff into four 15-word regions to read.

   WHAT LANDED THE WORDS AND THE ROWS (each measured alone, in this order)

   1. `(s16)' ON func_8009A350's THIRD ARGUMENT.  396 -> 397 words, 92 -> 88.
      The target sign-extends `i' at the call -- `sll $a2,$s1,16 /
      sra $a2,$a2,16' at 0x80016714/18 -- where the park passed it bare.  The
      unit declares `s16 func_8009A350(s16, s16, s32, u16 *);' and DO NOT TOUCH
      THAT PROTOTYPE: csrc/ovl_dng_lo16.c:1665 is a landed caller passing an
      s32.  The cast at the call site is the whole fix.

   2. CANCELLED PAIRS (refsweep) -- 397 -> 398 words, 88 -> 76.  WORD-EXACT.
      The body now carries three, two of them re-sited later (see 7):
        n++/n-- before the `for (;;)'
        x++/x-- before `b = (u8 *)0x80010000;'
        g++/g-- before the second `*(u16 *)(p + 0xA2) |= 0x10;'
      ALL THREE READ A DEFINITELY-ASSIGNED NAME.  The first version of this
      body used `x++/x--' before the `for (;;)', where `x' is not yet assigned;
      re-sweeping with that pair REMOVED found `n++/n--' at the same statement,
      same 52 rows, same 398 words, and `n' is assigned by func_8003FE78 two
      statements earlier.  If you perturb this body, re-check that gate: the
      word is load-bearing (dropping the pair costs it) but its NAME is not.

   3. `xx'/`yy' -- LOAD x AND y ONCE FOR THE func_800A2B04 BLOCK.  76 -> 73.
      The target has ONE pair of loads feeding both the r+0x24/0x25 stores and
      the call's arguments:
        lbu $v0,0x10($sp) / lbu $v1,0x11($sp) / addu $a1,$v0,$zero /
        addu $a2,$v1,$zero / sb $v0,0x24($s6) / jal / sb $v1,0x25($s6)
      `x' and `y' are address-taken (&x,&y go to func_800A4E2C), so a store
      through `r' invalidates them for cse and every read becomes a fresh
      `lbu' -- the park had FOUR.  Two plain non-address-taken locals fix it.
      The LATER `func_8009A21C(x, y, 0x300)' must keep reading `x'/`y'
      directly: the target reloads there (0x800167F8/FC).

   4. `ex'/`ey' -- SPLIT `(x << 6) + 0x20' OUT OF THE INNER ADDRESS.  73 -> 66.
      fold reassociates `(x << 6) + 0x20 + (D_8006CCD8[i & 7] << 6)' so the
      constant attaches to the LAST operand (`sll a0 / sll v0 / addiu v0,32 /
      addu'), while the target adds it to the x term:
        sll $a0,$a0,6 / addiu $a0,$a0,0x20 / sll $v0,$v0,6 / addu $a0,$a0,$v0
      Parentheses do NOT stop the reassociation; only a separate statement
      does.  `ex'/`ey' are recomputed per iteration (not hoisted) because they
      read the address-taken x,y across a call.  SEVEN ROWS.

   5. `i = 7;' MOVED BELOW func_800A2B04 (stmtsweep).  66 -> 63.
      This is really about DELAY SLOTS.  The join block after the retry loop
      must BEGIN with the `a0 = m' argument setup, because reorg's
      fill_slots_from_thread steals the thread's first insn into each `bnez'
      slot and -- the label not being owned by one branch -- COPIES it: the
      target has `addu $a0,$fp,$zero' four times for one call.  With `i = 7'
      first the candidate duplicated `li s1,7' instead and the whole region
      misaligned.

   6. SWAPPED `r->unk_1E/unk_1C = 0x1000' WITH `*(s32 *)(q + 0x5C/0x58) = n'.
      63 -> 55.  EIGHT ROWS, AND IT IS DERIVED, NOT SWEPT.  Stores sched
      cannot disambiguate keep their source order in the stream, so the
      TARGET'S STORE ORDER IS THE SOURCE ORDER.  The target runs
        sw $v1,0xC($s6) / sh $v0,0xA2($s5) / sw $s7,0x5C($s3) /
        sw $s7,0x58($s3) / sh $v0,0x1E($s6) / sh $v0,0x1C($s6)
      -- the two `q' word stores BEFORE the two 0x1000 halfword stores.  On a
      body this store-heavy, read the store order off the listing before
      touching anything else.

   7. `*((u8 *)0x80012D6C + i)' INSTEAD OF `D_80012D6C[i]'.  55 -> 52, AND IT
      HAD TO BE MEASURED AS A PAIR.  The symbol spelling makes cc1psx
      materialise the FULL address out of the loop (`lui' + `addiu', then
      `lbu $v0,0x0($v0)'); the target keeps only the high half out of the loop
      and folds the low half into the load:
        lui $a2,%hi(D_80012D6C) ... addu $v0,$s1,$a2 /
        lbu $v0,%lo(D_80012D6C)($v0)
      The constant form is ONE WORD SHORTER, so ALONE it reads 397/53 -- a
      regression on the only metric that matters.  Re-running refsweep ON THAT
      397-word body found the cancelled pair that buys the word back at 398/52.
      0x80012D6C is outside the loaded image (0x8002d000..0x8008875f), which is
      where the constant-address spelling is expected; `b = (u8 *)0x80010000'
      in this same body already does it for 0x800120A0/A2 and 0x80013714.
      `extern u8 D_80012D6C[];' is KEPT in the declarations as a breadcrumb so
      the symbol stays greppable -- it is no longer referenced.
      Declaring a size (`[2]', `[4]') changes nothing: 398/55 both times.

   MEASURED AND REJECTED (with the body each was measured on)

     396/92: m++/m-- after `m = (UnkVec *)D_80083780;'       397 / 99
     396/92: func_8003DB4C((int *)D_80083780, 6)             397 / 88 (identical; cse)
     396/92: `n->unk_08 = m;' moved below func_8003DB4C      397 / 91
     55:     `D_800DCE60[3] = ...' moved up after `[0]'      398 / 56
     55:     `g = (u8 *)&D_80083160;' moved down to `k ='    398 / 55 (no change)
     55:     `t = *(u16*)(b+0x20A2); k = D_800DD264[(s16)t]' 399 / 64
     53:     m++/m-- after `m = ...' (retested, paired)      397 / 69
     53:     symbol at the func_8003DB4C call instead of `m' 397 / 53 (identical; cse)
     53:     symbol at the `n->unk_08' store instead of `m'  397 / 53 (identical; cse)
     53:     `extern UnkVec D_80083780s __asm__("D_80083780");'
             plus `m = &D_80083780s;' -- the SCALAR spelling 397 / 53 (identical)

   ALL FIVE SWEEPS ARE EMPTY ON THE 55-ROW PREDECESSOR OF THIS BODY:
     refsweep (2679 insertion points), stmtsweep, widthsweep, partsweep -- no
     find; devsweep -- see below.  They have NOT been re-run on this 52-row
     body, so RE-RUN THEM FIRST: every one of changes 2,5,7 came out of a sweep
     re-run after someone else's change landed.

   REJECTED AS UNSAFE, NOT AS SLOW -- DO NOT RE-MEASURE IT INTO THE BODY:
     devsweep's only find, at both the 66 and the 55 base, is
     `if (g) { p = (u8 *)n + 0x20; } else { p = (u8 *)n + 0x20; }' -- 65 and 54
     rows.  `g' is assigned only at `g = (u8 *)&D_80083160;', MUCH later, so
     the condition reads an uninitialised local.  One row, and it is undefined
     behaviour: the exact class the brief's gate 2 names.

   DECLARATIONS BLOCK WAS STALE AND HAS BEEN REPAIRED.  Two lines were dropped
   because sibling landings moved them into the unit:
     - `void func_8003DB94(u8 *, s32, s32)'
     - `void func_lo16_800172A0(UnkVec *, s16)'
   The unit's spelling of the second is `void func_lo16_800172A0(u8 *p, s32 n);'
   and THE UNIT IS RIGHT: the target passes `D_800DCE60[3]' with a bare
   `lh $a1,0x6($s0)' at 0x80016B7C and no sll/sra, which is the s32 parameter.
   parksplice no longer reports a prototype conflict for this park.

   THE RESIDUE THAT IS LEFT, as five clusters, biggest last

   (A) rows 28/29/30 + 40, 4 rows, AND IT IS A ONE-WORD DEBT.  The target
       materialises `&D_80083780' into $v0 and then COPIES it:
         addiu $v0,$v0,%lo(D_80083780) / addu $fp,$v0,$zero / addu $a0,$fp,$zero
       The candidate lands the %lo addiu straight in $s8 (= $fp, the same
       register the target ends up using) and has no copy -- ONE RTL INSN
       FEWER.  So in the original, `m''s pseudo is NOT the destination of the
       `lo_sum'; it is a copy, and a copy only survives combine when the source
       pseudo has more than one use, the destination has more than one set, or
       the two are in different basic blocks.  The four spellings tried for
       those three cases are in the rejected table and all three cse-collapse.
       NOTE the sibling `r = (UnkSlot *)D_80082E80' has NO such copy in the
       target (0x80016640/44/48), so whatever makes it is specific to `m'.
       Since this body is already word-exact, closing (A) will ADD a word and
       has to be paired with something that gives one back -- same discipline
       as change 7.

   (B) rows 52/53/54 vs 83/84, 5 rows.  The candidate hoists `&D_8006CCD8' out
       of the OUTER `for (;;)'; the target hoists it only into the INNER loop's
       preheader, at 0x80016704/08, after the func_800BCB04 call.  A loop.c
       hoist-level difference (`maybe_never'), plus a stray
       `lbu v1,0x10($sp)' at candidate 53.

   (C) rows 67/72/73, 3 rows.  One more `addu $a0,$fp,$zero' duplicated into
       the delay slot of the second `bnez' (0x800166C4), where the candidate's
       reorg filled that slot from the FALL-THROUGH
       (`lui $v0,%hi(D_8008146C)') instead -- a mostly_true_jump prediction
       difference.  Change 5 fixed three of the four copies; this is the last.

   (D) rows ~154/155/157/162/165-168, 8 rows.  Pure schedule: the target puts
       func_80094988's `lbu $a2,0x10($sp)' / `lbu $a3,0x11($sp)' at 154/155,
       the candidate ten insns later.  Same words, same store order.

   (E) rows ~297-353, ~22 rows and THE BIGGEST SINGLE CLUSTER.  The tail
       block's interleaving: same instructions, same store order, different
       schedule, and it is ONE basic block (no label between 0x80016A5C and
       0x80016B60), so it is one list-scheduling decision.  Two things worth
       knowing before spending compiles:
         * `priority = 1 + (LOADS strictly upstream in the longest producer
           chain)' -- see tools/decomp/sched.py's docstring.  An ALU chain does
           not raise it, so the `g' address pair and both constant
           materialisations are all priority 1, and the order inside a priority
           group is potential_hazard then INSN_LUID.  A statement MOVE is
           therefore the only lever here, not a width or a device.
         * the one structural tell: the target's `g' address pair is ADJACENT,
           EARLY and in ONE register -- `lui $t0,%hi(D_80083160)' /
           `addiu $t0,$t0,%lo' at 0x80016A68/A70 -- while the candidate splits
           it across thirteen insns and two registers (`lui a0' then
           `addiu v1,a0,0').  `D_80083160' already IS declared
           `extern Unk80083160 D_80083160;' and moving the `g =' statement is
           worth 0 rows, so this is schedule, not declaration.

   NEXT AGENT, IN ORDER: re-run all five sweeps on this body (nothing has been
   swept at 52), then (E) by statement moves inside that one block, then (D),
   then the (A)+word-giver pair.

   DECLARATIONS
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_80082E80[];
   extern s16 D_80083228;
   extern u8 D_80012D6C[];
   extern s16 D_800DCE60[];
   extern s32 D_800E4938[];
   extern s32 D_800E3540;
   extern s32 D_80081484;
   extern s32 D_80081470;
   extern s8 D_80082A3B;
   extern u8 *D_800E3D18;
   extern s32 D_800E3D80[];
   extern s32 D_800E3CF8[];
   extern s32 D_800E3D48[];
   extern u8 D_800DD078[];
   extern u8 D_800DD090[];
   extern u8 D_800DD0A8[];
   extern u8 *D_800DD274[];
   extern u8 *D_800DCFB0[];
   extern u16 D_800DD264[];
   extern u16 D_800DD26C[];
   typedef struct UnkDngLo16Name13
   {
       u8 unk_00[0xD];
   } UnkDngLo16Name13;
   UnkNode *func_8003FE78(s32, UnkNode *, s16);
   s32 func_80042900(s8 *, s8);
   void func_80089AA0(u8 *, UnkVec *, u8 *);
   void func_80094988(u8 *, u8 *, s16, s16);
   void func_800489F4_4(u8 *, s32, s32, s32) __asm__("func_800489F4");
   void func_80096088(u8 *, u8 *);
   void func_800A2B04(UnkVec *, s32, s32);
   s16 func_8009FB34(u16, u16);
   void func_8009D380(void);
   UnkNode *func_800A6C00(void);
   UnkNode *func_800BC26C(void *, s16, s32, s32);
   END DECLARATIONS */
void func_lo16_800165B8(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *q;
    u8 *b;
    u8 *g;
    s32 i;
    s32 d;
    s32 v;
    s32 k;
    u8 c;
    u8 x;
    u8 y;
    u16 t;
    u8 xx;
    u8 yy;
    s32 ex;
    s32 ey;

    D_800DCF5A = 1;
    n = func_8003FE78(0, (UnkNode *)D_80083498, 0x53);
    n->unk_10 = (u32)func_80089AA0;
    func_8004491C(n, (u32)D_80045340);
    m = (UnkVec *)D_80083780;
    n->unk_08 = m;
    func_8003DB4C((int *)m, 6);
    r = (UnkSlot *)D_80082E80;
    n->unk_0C = (u32)r;
    func_8003DB4C((int *)r, 0xC);
    p = (u8 *)n + 0x20;
    D_800814A8 = (u32)p;
    D_800E3D7C = p;
    p[0x13] = 0;
    q = p;
    if ((D_80082E60.unk_16 & 1) == 0)
    {
        n++;
        n--;
        for (;;)
        {
            do
            {
            } while (func_800A4E2C(&x, &y) < 0);
            if (D_80012090 != 0)
            {
                break;
            }
            if (func_80033BC0(0x1389) != 0)
            {
                break;
            }
            if (D_8008146C != 0x1F)
            {
                break;
            }
            d = func_800BCB04((x << 6) | 0x20, (y << 6) | 0x20, -0x400);
            for (i = -1; i < 2; i++)
            {
                func_8009A350(x, y, (s16)i, &t);
                if ((t & 0x8000) != 0)
                {
                    goto retry;
                }
                ex = (x << 6) + 0x20;
                ey = (y << 6) + 0x20;
                if (abs((func_800BCB04((ex + (D_8006CCD8[i & 7] << 6)) & 0xFFE0,
                                       (ey + (D_8006CCE8[i & 7] << 6)) & 0xFFE0,
                                       -0x400) &
                         0xFF) -
                        (d & 0xFF)) >= 0x21)
                {
                    goto retry;
                }
            }
            break;
        retry:;
        }
    }
    else
    {
        x = D_80082E60.unk_10;
        y = D_80082E60.unk_12;
    }
    xx = x;
    yy = y;
    *((u8 *)r + 0x24) = xx;
    *((u8 *)r + 0x25) = yy;
    func_800A2B04(m, xx, yy);
    i = 7;
    func_8009A21C(x, y, 0x300);
    v = func_800BCB04(*(u16 *)((u8 *)m + 0x2), *(u16 *)((u8 *)m + 0x6), -0x400);
    *(s16 *)((u8 *)m + 0xA) = v;
    *(s16 *)(q + 0x88) = v;
    *(s16 *)(q + 0x8A) = v;
    *(u32 *)((u8 *)r + 0xC) = 0x2C808080;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x5C) = (s32)n;
    *(s32 *)(q + 0x58) = (s32)n;
    r->unk_1E = 0x1000;
    r->unk_1C = 0x1000;
    r->unk_28 = D_80080A80;
    func_80094988(p, q, x, y);
    *(s32 *)(q + 0x14) &= 0xFFEFFFFF;
    do
    {
        func_800489F4_4((u8 *)r, D_800DD078[i], 0, 0);
        D_800E3D80[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD0A8[i], 0, 0);
        D_800E3CF8[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD090[i], 0, 0);
        D_800E3D48[i] = r->unk_08;
        i--;
    } while (i >= 0);
    D_800E3D18 = (u8 *)D_800E3CF8;
    if ((s16)func_80042900((s8 *)q, 0xA) != 0)
    {
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DD274;
        func_8003DB94((u8 *)r, (s32)D_800DD274[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
    }
    else
    {
        func_800489F4_4((u8 *)r, 0xB0, 0, 1);
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DCFB0;
    }
    *(s16 *)(p + 0x94) = -1;
    *(s16 *)(p + 0x118) = 0;
    *(s16 *)(q + 0x2A) = 0x400 - (((u16)D_80083228 + 0x100) & 0xE00);
    func_800BC26C(D_80083498, 1, (s32)((u8 *)r + 0x2C), (s32)(p + 0x2A));
    p[0x9A] = 0xFF;
    *(s32 *)(q + 0x1C) &= 0xFFEFFFFF;
    func_80096088(p, q);
    r->unk_14 |= 0x8000;
    for (i = 0; i < 2; i++)
    {
        c = *((u8 *)0x80012D6C + i);
        *(p + i + 0xFA) = c;
        if (c == 2)
        {
            *(p + i + 0xFA) = 1;
        }
    }
    x++;
    x--;
    b = (u8 *)0x80010000;
    g = (u8 *)&D_80083160;
    g++;
    g--;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x14) |= 0x4000;
    *(UnkDngLo16Name13 *)(q + 0x34) = *(UnkDngLo16Name13 *)0x8001020C;
    *(s8 *)(q + 0x42) = 0;
    *(s8 *)(q + 0x41) = 0;
    *(u32 *)(p + 0xDC) = 0x2C808080;
    *(u32 *)(p + 0xE0) = 0x2C808080;
    k = D_800DD264[(s16)(*(u16 *)(b + 0x20A2))];
    *(s16 *)(g + 0xC4) = k;
    D_800DCE60[0] = k;
    D_800DCE60[2] = 0;
    D_800DCE60[1] = *(u16 *)(g + 0xC6);
    D_800DCE60[3] = D_800DD26C[(s16)(*(u16 *)(b + 0x20A0))];
    D_800E4938[0] = 0;
    D_800E4938[1] = (s32)n;
    D_800E4938[2] = 0;
    D_80083460h[1] |= 2;
    *((u8 *)r + 0x26) = func_8009FB34(*((u8 *)r + 0x24), *((u8 *)r + 0x25));
    *(s8 *)(p + 0x9C) = -2;
    func_8009D380();
    D_800E3540 = 0;
    D_80081484 = 0;
    D_80081470 = 0;
    func_lo16_800172A0(m, D_800DCE60[3]);
    D_80082A3B = -0x24;
    if ((*(u16 *)(b + 0x3714) & 4) != 0)
    {
        func_800A6C00();
    }
}
