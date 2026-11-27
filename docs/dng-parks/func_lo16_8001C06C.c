/* func_lo16_8001C06C -- ovl_dng_lo16, 350 target words.

   BEST, UNCHANGED: 350 words / 16 ALIGNED DIFFERENCES (98 differing under
   ovlverify -- positional inflation, `aligndiff' is the number).  The body
   below is agent-h394's, reproduced by agent-h335 (batch 38, 2026-11-27) in
   the real unit with all 63 of ovl_dng_lo16's defined bodies at 0 differing
   afterwards; relcand ok (4 data symbols, 4 calls).  Nothing in this pass beat
   it: 25 cells over two namings, eight pair positions, two devices, two
   pair-splits and a declaration permutation, and 350/16 is the floor of all
   of them.

   WHAT THE 16 ROWS ARE -- re-read off the residue and unchanged from the
   earlier pass's reading: SIX for the `dir' pair's POSITION (built has
   `lhu s7,6(a0)' at word 70 and `sh s7,32(sp)' at 73, target has them at 16
   and 26) and TEN around the GATE, where built reads the SLOT at loop 1's
   preheader (`lhu t4,32(sp)' word 159 + `sll v1,t4,0x10' word 162) and the
   REGISTER at the gate (`sll v0,s7,0x10' word 203) while the target does the
   opposite (`sll $v1,$s7,16' at 159; `lhu $t4,0x20($sp)' at 208).

   THE PARK'S RETRACTION IS CONFIRMED BY A SECOND, INDEPENDENT WITNESS.  The
   earlier pass retracted "the memory read is chosen by the source NAME" from
   one pair of cells at the LATE pair position.  I built the fully opposite
   naming at the EARLY position -- loop 1 reading `dir', the gate reading
   `dir2[0]', the two arms reading `dir' -- and the EMITTED SPLIT IS
   IDENTICAL: still `lhu' of the slot at word 159 and `sll' of the register at
   word 203, i.e. the exact inverse of what the source says at both sites.  So
   the split is naming-invariant at BOTH pair positions, in four cells.

   AND BOTH LOCALS ARE LOAD-BEARING: loop 1 and the gate must name DIFFERENT
   variables or the body loses TWO WORDS.  Measured:
       loop 1 = dir2[0], gate = dir     350w / 16   <- KEPT
       loop 1 = dir,     gate = dir2[0] 350w / 31   (pair early)
       loop 1 = dir,     gate = dir     348w / 48 and 58
       loop 1 = dir2[0], gate = dir2[0] 348w / 58
   When both sites name one variable the other is written and never read, the
   store dies, and two words go with it.  The parked assignment is the only
   word-correct one.

   MEASURED AND FREE -- BYTE-IDENTICAL under `tools/cdkgcc -S', so NOT the
   reason this body is where it is:
   * all EIGHT `D_8006CCD8/E8[dir2[0]]' sites inside the two `if (f != 0)'
     arms spelled `dir' instead.  350/16, byte for byte.  Those sites are
     cse-unified into one sign-extend per arm and carry no naming evidence.
   * `s16 dir2[1];' moved to the END of the declaration block.  Byte-identical
     in the kept body, and it reproduces 350/21 and 350/31 exactly in the two
     pair-early bodies as well.  **DECLARATION ORDER IS INERT HERE**, which by
     the standing rule rules allocation priority out as the cause of the slot
     permutation described below.
   * `if (1) { dir2[0] = dir; }' -- byte-identical apart from gcc's internal
     label numbers, and the SAME 16 rows (I diffed the two residues line by
     line rather than comparing counts).

   MEASURED AND WORSE: `do { dir2[0] = dir; } while (0);' is 350 words / 18
   rows.  A reference bump on the STORE moves the wrong way, which is
   consistent with the earlier pass's finding that the device adds no
   reference to `dir' at all.

   THE PARK'S OWN NAMED NEXT AXIS IS NOW CLOSED, and it was the right axis to
   name.  "Vary what makes the stored copy unavailable to cse at the
   preheader."  The productive form of that is to move the STORE down to just
   before loop 1, leaving the birth early, so that the store and loop 1's
   preheader sit in ONE cse block (cse.c:8086 -- a block ends only at a
   CODE_LABEL) and cse forwards the register there while the gate, past the
   loop's labels, has to reload.  That is exactly the target's split.  IT DOES
   NOT WORK:
       birth after `g = ...', store before loop 1, parked naming   347w / 56
       birth after the `sy' clamp, store before loop 1, parked     347w / 61
       the same two with the opposite naming                  349w / 49 and 50
   One to three words short every time.

   AN EIGHT-SLOT POSITION CURVE UNDER THE OPPOSITE NAMING, which nobody had
   run (the earlier curve was run under the parked naming):
       after `rx = abs(q[0] - x) - 4;'            350w / 31
       after `b = (u8 *)&D_80083160;'             350w / 43
       after `g = (UnkDngLo16Grid *)(b + 0x1DC);' 350w / 31
       after `tx[0] = (u16)q[0];'                 350w / 31
       after the `sx' clamp                       349w / 25
       after the `rx = rx - sx' clamp             348w / 40
       after the `ry' clamp                       349w / 26
       after the `sy' clamp (the kept position)   350w / 26
   Minimum 350/26 at the kept position -- so the opposite naming is uniformly
   worse and no position rescues it.  Compare the parked naming's curve, whose
   minimum is the kept 350/16.

   WHY THE PAIR CANNOT SIMPLY MOVE EARLY, which is new and is a HARD
   constraint rather than a price.  Moving the pair to the target's own
   position does fix its six position rows, and it breaks two other things at
   once:
   1. it RE-OPENS the $s7/$fp exchange the earlier pass closed.  `-da' on the
      pair-early body: `g' = pseudo 87, 13 refs / 530 insns -> 3*13/530 =
      .0736; `dir' = pseudo 93, 5 refs / 146 -> 2*5/146 = .0685.  `g' wins by
      7% and takes $s7; the target has `dir' in $s7 and `g' in $fp.
   2. it PERMUTES THE THREE 2-BYTE STACK SLOTS.  Built becomes
      dir2@0x10, tx@0x18, ty@0x20 against the target's tx@0x10, ty@0x18,
      dir2@0x20 -- and the earlier pass established that the parked mapping IS
      the target's.  Six rows.
   The kept (late) position is the only one that gets both right, so its six
   position rows are the price of a correct register map AND a correct slot
   map, not a free choice.

   AND THE `g' SIDE OF THE FRACTION IS NOW CLOSED TOO.  The earlier pass left
   a door open: "`g' needs 11 refs, not 12", i.e. dropping two of `g''s
   weighted references would flip the comparison.  IT CANNOT BE DONE -- the
   TARGET EMITS SIX `lh $v1, 0x14($fp)' LOADS (8001C314, 8001C338, 8001C440,
   8001C464, 8001C53C, 8001C560), two per loop in all three loops.  So the two
   `g->unk_14' reads per loop are real in the ROM, cse does not unify them,
   and hoisting one into a local would delete a load the target has.  13
   references are forced.  The only movable term left is `dir''s live_length,
   and the position curve is the only thing that moves it.

   WHAT THIS SWEEP HELD CONSTANT: that the loop-1/gate memory-register split
   is reachable from the SOURCE AT ALL.  Twenty-five cells -- two namings x
   eight positions, two devices, two pair-splits, a declaration permutation --
   all leave the `lhu' at loop 1's preheader and the register at the gate.
   The one thing not varied is **the number of CSE BASIC BLOCKS between
   `dir2[0] = dir' and loop 1**, which is what cse's store-forwarding
   actually depends on.  The two-armed `if (f != 0)' puts at least one
   CODE_LABEL between them in every cell above, so cse's equivalence is dead
   at the preheader in every cell above.  The untried shape is one with NO
   label there -- the arms merged, or `f' tested so that the fall-through
   carries the store.  That is a SHAPE change, not a naming or position one,
   and it is the next thing to try.

   ASSUMPTION, MARKED AS ONE AND STILL UNTESTED: that the target's `dir' also
   has 5 references.  If it does, no reference or live-length spelling can
   explain the target and the cause is upstream of global-alloc.
   NOT ESTABLISHED: which pass places the preheader's memory read.  I read
   `.greg' and `.lreg' for the pair-early body but not `.loop' or `.cse2', and
   loop.c's invariant motion is as good a candidate as cse2.
   NOTE THAT EVERY FIGURE IN THIS FILE IS A MID-FIGHT FIGURE: this body is at
   16 rows, not 0, so by the standing rule each price is of its spelling AND
   whatever else is still wrong.  The three FREE verdicts above are the
   exception, because they are byte-identity under a standalone compile.

   UNCHANGED AND STILL TRUE from the earlier passes: the three `[1]' arrays
   are reload spills and plain scalars measure byte-identical; the struct
   reconciliation for `p'/`q' is free; the goto-back-edge lever is shut; the
   body needs no return-type alias; the gate's two `lui %hi(D_8006CCD8)' at
   8001C394 and 8001C3A8 are DELAY-SLOT FILLS for a short-circuit pair, not a
   `(high)' lifetime question; and `(UnkDngLo16Grid *)D_8008333C' -- this
   unit's own idiom for the grid pointer, which is the same address without
   `b' -- is still 349w/33 here, so this body wants the two-pointer form.

   DECLARATIONS
   s16 func_800A07D0(s16, s16, s16, s16);
   END DECLARATIONS */

s16 func_lo16_8001C06C(s16 *p, s16 *q, s16 f, s16 *ox, s16 *oy)
{
    u8 *b;
    UnkDngLo16Grid *g;
    s16 y;
    s16 x;
    s16 dir;
    s16 tx[1];
    s16 ty[1];
    s16 dir2[1];
    s16 rx;
    s16 ry;
    s16 sx;
    s16 sy;
    s16 n;
    s32 t;
    s32 d;

    n = 0;
    y = (u16)p[1];
    x = p[0];
    rx = abs(q[0] - x) - 4;
    b = (u8 *)&D_80083160;
    g = (UnkDngLo16Grid *)(b + 0x1DC);
    ty[0] = (u16)q[1];
    tx[0] = (u16)q[0];
    if (rx <= 0)
    {
        rx = 1;
    }
    sx = rx;
    if (sx > 4)
    {
        sx = 4;
    }
    rx = rx - sx;
    if (rx <= 0)
    {
        rx = 1;
    }
    ry = abs(ty[0] - y) - 4;
    if (ry <= 0)
    {
        ry = 1;
    }
    sy = ry;
    if (sy > 4)
    {
        sy = 4;
    }
    dir = (u16)p[3];
    dir2[0] = dir;
    ry = ry - sy;
    if (ry <= 0)
    {
        ry = 1;
    }
    if (f != 0)
    {
        t = func_800A6D30() % rx;
        *ox = t;
        sx = x + t * (u16)D_8006CCD8[dir2[0]] + (u16)D_8006CCD8[dir2[0]] * (u16)sx;
        t = func_800A6D30() % ry;
        *oy = t;
        sy = y + t * (u16)D_8006CCE8[dir2[0]] + (u16)D_8006CCE8[dir2[0]] * (u16)sy;
    }
    else
    {
        sx = x + (u16)*ox * (u16)D_8006CCD8[dir2[0]] + (u16)D_8006CCD8[dir2[0]] * (u16)sx;
        sy = y + (u16)*oy * (u16)D_8006CCE8[dir2[0]] + (u16)D_8006CCE8[dir2[0]] * (u16)sy;
    }
    do
    {
        D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
        D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
        if (x != sx || y != sy)
        {
            n++;
            x += (u16)D_8006CCD8[dir2[0]];
            y += (u16)D_8006CCE8[dir2[0]];
        }
        else
        {
            break;
        }
    } while (1);
    if (sx != tx[0] || sy != ty[0])
    {
        if (D_8006CCD8[dir] != 0)
        {
            sy = ty[0];
        }
        else
        {
            sx = tx[0];
        }
        d = func_800A07D0(x, y, sx, sy);
        do
        {
            D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
            D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
            if (x != sx || y != sy)
            {
                n++;
                x += (u16)D_8006CCD8[(d >> 9) & 6];
                y += (u16)D_8006CCE8[(d >> 9) & 6];
            }
            else
            {
                break;
            }
        } while (1);
    }
    if (sx != tx[0] || sy != ty[0])
    {
        d = func_800A07D0(x, y, tx[0], ty[0]);
        do
        {
            D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
            D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
            if (x != tx[0] || y != ty[0])
            {
                n++;
                x += (u16)D_8006CCD8[(d >> 9) & 6];
                y += (u16)D_8006CCE8[(d >> 9) & 6];
            }
            else
            {
                break;
            }
        } while (1);
    }
    return n;
}
