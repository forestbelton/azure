/* func_lo16_80018464 -- ovl_dng_lo16, 387 target words.

   CLOSED AT 0 by agent-h291, 2026-11-26. 387 built / 387 target,
   0 aligned differences (aligndiff), 0 differing masked (ovlverify). The
   body below IS the closing version; hand it to the dispatcher as written.

   THE CHANGE WAS ONE STATEMENT MOVE, AND IT IS THE AXIS THE HEADER HAD
   ALREADY NAMED BUT NOT TRIED. The six remaining rows were the outer room
   loop's latch, target words 105..111. In the latch

       q += 2;  p = q;  n++;          <-  as parked, 387 / 6
       n++;  q += 2;  p = q;          <-  387 / 0   KEPT

   and that is the whole fix. Nothing else in the body changed.

   WHY IT IS WORTH SIX ROWS, stated as mechanism and marked as a reading of
   ONE body. `n' is the outer biv; `room = &D_800E2970_s[n]' is strength-
   reduced by loop.c into an $a1 cursor whose `addiu $a1, $a1, 0x14' is
   emitted IMMEDIATELY BEFORE the biv's own `addiu $s3, $s3, 0x1' (loop.c
   emits a giv update before the biv insn it is tied to). So the pair
   a1 += 20 / s3 += 1 travels with `n++' and lands wherever `n++' is written.

       target  (105..111)  a1+=20  s3+=1  s0+=2  lhu 4(s0)  bnez  [move a2,s0]
       as parked           s0+=2  [move a2,s0]  a1+=20  lhu 4(a2)  bnez  [s3+=1]

   Both are SEVEN words and the SAME seven insns; only the order and the
   lhu's base register differ. With `n++' last, the latch is
   q+=2 / p=q / a1+=20 / s3+=1, so the `move a2,s0' sits before the test and
   the bottom test reads through `p' ($a2); reorg then finds `s3+=1' as the
   nearest branch-independent insn and fills the delay slot with it. With
   `n++' FIRST the latch is a1+=20 / s3+=1 / q+=2 / p=q, the test still reads
   `q' ($s0) because the copy has not yet been scheduled ahead of it, and
   reorg fills the slot with `move a2,s0' -- which is exactly the target's
   `addu $a2, $s0, $zero' at word 111. So the counter-increment POSITION
   decides both the slot's occupant and the test's base register. One body;
   not promoted to a mechanism.

   THE TWO DEAD `q = p;' STORES ARE STILL LOAD-BEARING -- RE-PRICED ON THE
   FINISHED BODY, which is the check the brief asks for:

       body as kept (both dead stores present)            387 / 0
       BOTH dead `q = p;' deleted                         387 / 7

   The 7 rows are the two sites the header already attributes to them: the
   in-loop cursor at target words 67..74 (`addiu $s0, $a2, 0x8' sinking into
   the `beqz's delay slot, with `lbu 0x8($a2)' for `lbu 0x0($s0)') and the
   post-loop reads at words 115 and 119 (`lbu 0x8($a2)', `addiu $s2, $a2,
   0x9'). So the dead store and the `n++' position are ORTHOGONAL causes:
   together 0, dead stores alone 6, `n++' alone 7. Note the figure is 7 and
   not the 13 the old header recorded for the no-dead-store body, because
   that 13 was measured with `n++' still last.

   WHAT THE OLD SWEEP HELD CONSTANT, for the record: it varied the POSITION
   and SPELLING of `q = p + 8', the number of cursors, the room-mark base,
   the declared type of `b' and `p', and the loop's while-vs-do-while shape
   -- and in every one of those it left `q += 2; p = q; n++;' in that order
   at the latch. The one axis it never moved was the one that closed it.
   The old header's own last line said so (a counter-increment position
   question inside the scan, "and it is the one axis left") and then did not
   run it.

   RETRACTED: the old header's "A CANDIDATE MECHANISM TO TEST" paragraph
   proposed that the dead `q = p;' works by changing the BLOCK'S INSN COUNT,
   and asked for some other single-insn change to reproduce the 13-to-6. That
   test is now moot: the residue was never in that block. The dead stores'
   own measured effect (7 rows, re-priced above) stands; the insn-count story
   for it is neither confirmed nor needed.

   FACTS WORTH KEEPING THAT ARE NOT LEVERS HERE:
   - the unit defines its OWN UnkDungeonSpotA, incompatible with the one in
      csrc/ovl_dungeon_decls.h (same 12 bytes, different breakdown) and does
      not include that header. Its `u8 pad_02[0x2]' was renamed to
      `u16 unk_02' IN csrc/ovl_dng_lo16.c on 2026-11-25 and that change is
      already committed; the splice depends on it.
   - the stream is a byte walk with THREE cursors: `b' (the 4-byte header),
      `p' (the 8-byte room record, read as four u16 at 0/2/4/6 with the
      +4 halfword as the terminator) and `q' (everything else). Each room is
      8 bytes + 4-byte marks + a 2-byte terminator; after the room loop the
      next section starts at `p + 8'.
   - ONE cursor (`p += 8', the inner loop on `p', no `q') is 387 / 28, so the
      target really does hold TWO pointers with a copy each way.
   - `r2 = &D_800E2970_s[n]' AS A SECOND ROOM POINTER WRITTEN INSIDE THE
      INNER LOOP is func_lo16_80017BEC's rule and is worth 1 word plus the
      whole inner loop's register assignment: `room->' for the inner loop too
      is 386 / 56; bare subscripts are 388 / 67.
   - `n++' AFTER the func_8009A21C call in the D_800E3CD8 loop, not before:
      before the call is 388 / 67, before the `if' is 393 / 103.
   - A SEPARATE `b' FOR THE GRID-HEADER READS, distinct from the walker `q':
      one variable for both is 387 / 38.
   - routing all four mark addresses through ONE multiply-set
      `UnkDngMark2C40 *m' is 387 words but merges two allocnos into one
      (387 / 63 with the second room pointer present) and must not be used.
   - writing the cell address expression out again for `unk_06' costs 9
      words: the store through the cell invalidates cse's record of q[0],
      q[1] and g->unk_14, so all three are reloaded.
   - D_8001F604 IS A REAL RELOCATED SYMBOL, not a constant address, even
      though it is a 0x8001xxxx address out of
      dungeon.bin_undefined_syms_auto: the target pairs `lui 0x8002' with
      `addiu -0x9FC', and gas' li macro for a CONST_INT emits lui/ori. Same
      for D_lo16_8001F586.
   - `D_8001F604[(s16)(r - 1)]' needs the inner `(s16)' cast: that is the
      target's `sll 16'/`sra 14' pair. Without it the index is a plain
      `sll 2'.
   - func_800A7A38 is `u32 func_800A7A38(u8 *)' from csrc/ovl_dng_b30.c,
      func_8004068C is `u8 *func_8004068C(u8 *, u8 *)' from csrc/unk_12DEC.c,
      func_800BCA68 is `s16 func_800BCA68(u16, u16)' from
      csrc/ovl_dungeon_800B6AC4.c.
   - jtcheck reports 0 tables for this function.

   UNIT GATE AT THE CLOSE (agent-h291, 2026-11-26): all 58 named bodies in
   the spliced copy measured explicitly with ovlverify, 58 rows for 58 names,
   every one 0 differing; differential against committed csrc/ovl_dng_lo16.c
   over the 57 shared names: 0 changed rows. declcheck lo16: the one
   deliberate pre-existing `implicit declaration of func_8004E634' warning
   and nothing else. relocheck: NOT RUN (needs a build).

   DECLARATIONS
   extern u8 *D_8001F604[];
   extern s16 D_lo16_8001F586;
   extern void *D_800DF258[];
   u8 *func_8004068C(u8 *, u8 *);
   END DECLARATIONS
*/
void func_lo16_80018464(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *room;
    UnkDngRoom2970 *r2;
    UnkDungeonCell *c;
    u8 *p;
    u8 *q;
    u8 *b;
    s32 cb;
    s32 n;
    s32 i;

    b = (u8 *)D_8008148C;
    D_80081480 = D_8008148C;
    cb = (s32)D_8008333C[0];
    g = (UnkDngLo16Grid *)D_8008333C;
    func_8003E4FC(6, D_8001F604[(s16)(r - 1)], 0);
    func_8003F320();
    p = b + 4;
    g->unk_14 = *(u16 *)b;
    g->unk_18 = (1 << g->unk_14) - 1;
    g->unk_16 = *(u16 *)(b + 2);
    g->unk_1C = 0x40 << g->unk_14;
    g->unk_1A = (1 << g->unk_16) - 1;
    g->unk_1E = 0x40 << g->unk_16;
    n = 0;
    while (*(u16 *)(p + 4) != 0)
    {
        q = p;
        q = p + 8;
        room = &D_800E2970_s[n];
        room->unk_0A = 1;
        room->unk_00 = *(u16 *)p;
        room->unk_02 = *(u16 *)(p + 2);
        room->unk_04 = *(u16 *)(p + 4);
        room->unk_06 = *(u16 *)(p + 6);
        room->unk_0E = 0;
        while (*q != 0)
        {
            r2 = &D_800E2970_s[n];
            r2->unk_10 = (void *)((n << 6) + (s32)D_800E2C40_s);
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_00 = *q++;
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_01 = *q++;
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_02 = *q;
            q += 2;
            r2->unk_0E++;
        }
        n++;
        q += 2;
        p = q;
    }
    q = p;
    q = p + 8;
    D_8008146E = n;
    n = 0;
    while (*q != 0)
    {
        D_800E3CD8[n].unk_00 = q[2] + 2;
        D_800E3CD8[n].unk_02 = q[0];
        D_800E3CD8[n].unk_04 = q[1];
        c = (UnkDungeonCell *)((q[0] + (q[1] << g->unk_14)) * 6 + cb);
        c->unk_02 -= 0x20;
        D_800E3CD8[n].unk_06 = c->unk_02;
        if (D_800E3CD8[n].unk_00 == 2)
        {
            ((UnkDungeonCell *)((q[0] + (q[1] << g->unk_14)) * 6 + cb))->unk_00 = 1;
        }
        func_8009A21C(q[0], q[1], 0x20);
        n++;
        q += 4;
    }
    if (func_lo16_800199C8((s16)n) != 0)
    {
        n++;
    }
    D_lo16_8001F586 = 1;
    n++;
    for (; n < 4; n++)
    {
        D_800E3CD8[n].unk_00 = 0;
    }
    q += 2;
    n = 0;
    while (*q != 0)
    {
        if (*q == 0x63)
        {
            D_800E3D6C |= 2;
            q += 6;
            break;
        }
        D_800E36C8[n].unk_00 = *q++;
        D_800E36C8[n].unk_01 = *q++;
        D_800E3548_s[n].unk_00 = *q++;
        D_800E3548_s[n].unk_01 = *q++;
        D_800E3548_s[n].unk_03 = *q++;
        D_800E3548_s[n].unk_02 = *q++;
        D_800E36C8[n].unk_08 = func_800A7A38((u8 *)&D_800E3548_s[n]);
        n++;
    }
    for (; n < 0x40; n++)
    {
        D_800E3548_s[n].unk_01 = 0;
        D_800E3548_s[n].unk_00 = 0;
    }
    q += 2;
    n = 0;
    while (*q != 0)
    {
        if (*q == 0x63)
        {
            D_800E3D6C |= 8;
            q += 6;
            break;
        }
        D_800E39C8[n].unk_06 = *q++;
        D_800E39C8[n].unk_07 = *q++;
        D_800E3648_s[n].unk_00 = *q++;
        D_800E3648_s[n].unk_01 = *q++;
        D_800E3648_s[n].unk_03 = *q++;
        D_800E3648_s[n].unk_02 = *q++;
        D_800E39C8[n].unk_08 = (s32)D_800DF258[D_800E3648_s[n].unk_00];
        func_8009A21C(D_800E39C8[n].unk_06, D_800E39C8[n].unk_07, 0x20);
        n++;
    }
    q += 2;
    while (*q != 0)
    {
        D_800E296C |= 0x10000000;
        D_800E39C8[n].unk_06 = *q++;
        D_800E39C8[n].unk_07 = *q++;
        D_800E3648_s[n].unk_00 = *q++;
        D_800E3648_s[n].unk_01 = *q++;
        D_800E3648_s[n].unk_03 = *q++;
        D_800E3648_s[n].unk_02 = *q++;
        n++;
    }
    q += 2;
    for (; n < 0x20; n++)
    {
        D_800E3648_s[n].unk_01 = 0;
        D_800E3648_s[n].unk_00 = 0;
    }
    func_8004068C(q, (u8 *)D_800EA000_s);
    for (i = 0; D_800E3548_s[i].unk_01 != 0; i++)
    {
        D_800E36C8[i].unk_04 = func_800BCA68(D_800E36C8[i].unk_00 << 6, D_800E36C8[i].unk_01 << 6);
        D_800E36C8[i].unk_02 = D_800E36C8[i].unk_04;
    }
}
