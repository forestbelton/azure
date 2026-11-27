/* func_lo16_8001C06C -- ovl_dng_lo16, 350 target words.

   BEST: 350 words / 16 ALIGNED DIFFERENCES.  ADVANCED by agent-h394,
   batch 37, 2026-11-26, from 350/21.  The parked 350/21 was REPRODUCED
   first, in the real unit and in a `onefunc' standalone (both 350/21), and
   the final 350/16 is confirmed in the REAL UNIT, not only the standalone.

   THE $s7/$fp EXCHANGE IS CLOSED.  It was 12 of the parked 21 rows and it
   was this park's entire stated mechanism.  The body now has ONE
   register-only row and that row is a branch displacement, i.e. derivative.

   HOW, AND THE ARITHMETIC IS EXACT.  `allocno_compare' (global.c:587-608) is
   `(double)(floor_log2(n_refs) * n_refs) / live_length * 10000 * size',
   truncated to int, ties on ascending pseudo number.  From `-da' on a
   `onefunc' probe of the parked body:

       87 = `g'    13 refs / 528 insns   ->  3*13/528 * 10000 = 738
       90 = `dir'   5 refs / 149 insns   ->  2* 5/149 * 10000 = 671

   738 > 671 so 87 sorts first, and 87 and 90 are ADJACENT at positions 35
   and 36 of the `;; 45 regs to allocate' list.  For a clique of callee-saved
   allocnos the sort order IS the register numbering, so swapping just those
   two swaps $s7/$fp and moves nothing else.  Checked by computing all nine
   clique scores: 95(.389) 89(.352) 88(.348) 94(.286) 97(.219) 96(.204)
   98(.151) 87(.0739) 90(.0671) -- the printed order exactly.

   SO THE REQUIREMENT IS A NUMBER, NOT A SPELLING: make `dir' score above
   738.  Two ways only:
       dir at 6 refs          2*6/149 = 805  ok
       dir live_length <=135  2*5/135 = 740  ok
   NOTE THE floor_log2 CLIFF, which the earlier arithmetic here missed: `g'
   at 12 refs is 3*12/528 = 681, STILL ABOVE 671, so 12 refs is NOT enough
   and 11 (625) is.  Any "drop one reference" remedy has to drop two.

   WHAT CLOSED IT: MOVE `dir = (u16)p[3]; dir2[0] = dir;' DOWN, to just after
   the `sy' clamp (`if (sy > 4) sy = 4;') and before `ry = ry - sy;'.  That
   cuts dir's live_length 149 -> 123 and gives `87 in 30' ($fp) and
   `90 in 23' ($s7) -- the target's assignment.  The position is not free to
   choose; the measured curve is

       pair left where parked (after `y = (u16)p[1]')     350w / 21
       pair after `tx[0] = (u16)q[0]'                     350w / 21
       pair after the `rx' clamp                          348w / 31
       pair after `ry = abs(ty[0]-y)-4; if (ry<=0)'       349w / 16
       pair after the `sy' clamp  <- KEPT                 350w / 16
       pair after the `ry = ry - sy' clamp                351w / 19
       pair just before `if (f != 0)'                     351w / 19

   The two 16-row cells are the only ones that clear the threshold; the kept
   one is the 350-word member of that pair.  `-da' for the kept body:
   87 = 13 refs/532 insns, 90 = 5 refs/123 insns.

   LIVE LENGTH IS THE AXIS THIS PARK NEVER CONSIDERED.  Every cell in the
   earlier table varies a REFERENCE COUNT (and the `do { } while (0)' device
   adds no reference at all -- it is a loop note, which is why every such
   cell priced flat).  `live_length' is movable by statement position and it
   is the cheaper side of the same fraction.

   RETRACTED -- THE dir/dir2 SPLIT DOES NOT CONTROL WHICH SITE READS MEMORY.
   The earlier section "THE dir/dir2 CHOICE IS A TWO-SITE QUESTION" states
   that `loop 1 = dir2, gate = dir' makes the preheader read the slot and the
   gate the register, and that swapping them buys the target's split at the
   price of permuting the stack slots.  THE FIRST HALF IS WRONG.  I built
   `loop 1 = dir, gate = dir2[0]' and measured 350w / 31 -- reproducing the
   figure -- but its residue STILL shows `lhu t4,16(sp)' in the preheader and
   `sll v0,s8,0x10' at the gate.  The emitted split is IDENTICAL to the kept
   body's; only the slot NUMBERS moved.  `-da' says why: the two spellings
   merely EXCHANGE THE IDENTITIES of two pseudos --

       parked   90 = 5 refs/149 (register role)   93 = 2 refs/104 (slot role)
       swapped  93 = 5 refs/149 (register role)   90 = 2 refs/104 (slot role)

   -- so the arithmetic is unchanged and so is the exchange.  The slots moved
   because the three spilled 2-byte pseudos are {91,92,93} parked and
   {90,91,92} swapped, and reload hands slots out in ASCENDING PSEUDO NUMBER
   (reload1.c:759).  The parked mapping 91=tx@0x10, 92=ty@0x18, 93=dir2@0x20
   is ALREADY the target's.  So the four distinct scores in the 16-cell sweep
   are four pseudo-identity permutations, not four emitted splits.
   PROOF LEFT STANDING: all four figures re-measure exactly as recorded.

   ALSO RETRACTED: the gate's TWO `lui %hi(D_8006CCD8)' (8001C394 and
   8001C3A8) are not a cse2 or `(high)'-lifetime question.  THEY ARE BOTH
   DELAY-SLOT FILLS -- 8001C390 is `bne', 8001C3A4 is `beq', and the `lui' is
   duplicated into both slots of that short-circuit pair because both paths
   reach .Llo16_8001C3AC.  No lifetime spelling touches it.

   WHAT THE REMAINING 15 INDEPENDENT ROWS ARE, in two clusters:

     (a) THE PRICE OF THE FIX.  The moved pair emits `lhu s7,6(a0)' at word
         70 and `sh s7,32(sp)' at 73 where the target has them at 16 and 26.
         5 rows.  The target reaches a SHORT live range with an EARLY birth;
         this body buys the short range by moving the birth.
     (b) THE PREHEADER/GATE SPLIT, unchanged, and now the only real fault:
         built reads the slot at loop 1's preheader (`lhu t4,32(sp)' +
         `sll v1,t4,0x10') and the register at the gate; the target reads
         `sll $v1,$s7,16' at the preheader and `lhu $t4,0x20($sp)' at the
         gate.  Word-neutral (2+3 against 1+4).  About 8 rows.

   (a) AND (b) ARE PROBABLY ONE PROBLEM, and that is the next agent's axis:
   if the GATE read memory, `dir' would die at the preheader, which shortens
   the live range WITHOUT moving the birth -- buying the allocation for free
   and leaving the loads in place.  Measured on top of the kept body, all
   worse, so it is not the source name:
       kept + loop 1 reads `dir'                        348w / 48
       kept + gate reads `dir2[0]'                      348w / 48
       kept + both                                      349w / 26
   WHAT THAT SWEEP HELD CONSTANT: that the memory read at either site is
   chosen by the source NAME.  It is not -- see the retraction.  The thing to
   vary is what makes the stored copy UNAVAILABLE to cse at the preheader (a
   barrier between `dir2[0] = dir' and loop 1 that cse cannot see through),
   not which name is written where.

   RE-PRICED FROM THE 350/21 BODY AND UNCHANGED, so the park's table is sound
   where it is about figures: `b' dropped with `g' off the symbol directly
   349w/33; `do { } while (0)' around `dir = (u16)p[3]' 351w/20; `dir' as
   `s32' 349w/22; as `u16' 349w/22.  PAIRS of those, which were never priced:
       `b' dropped + the do-while(0) bump           350w / 33
       `dir' s32 + the do-while(0) bump             350w / 21
       `dir' u16 + the do-while(0) bump             350w / 21
   All three fix the word count and none fixes the exchange.  `-da' on the
   `b'-dropped cell gives 86 = 13/528 and 89 = 5/148: the same 738-vs-676
   inversion with every pseudo renumbered by one.  So dropping `b' is NOT the
   local-set lever it looks like, and the one-word deficit there is unrelated.

   THE UNIT'S OWN IDIOM FOR THE GRID POINTER IS `(UnkDngLo16Grid *)D_8008333C'
   (three landed bodies: func_lo16_80017EBC, func_lo16_80019A84 and the
   183-word tile pass), and 0x80083160 + 0x1DC == 0x8008333C, so that is the
   same address spelled without `b'.  It is still 349w/33 here, i.e. this
   body wants the two-pointer form; worth knowing before trying it again.

   ASSUMPTION, MARKED AS ONE: that the target's `dir' also has 5 refs and a
   ~149 live_length.  If it does, no reference or live-length spelling can
   explain the target and the cause is upstream of global-alloc.  NOT
   ESTABLISHED: which pass places the preheader's memory read.  cse2 and
   loop.c are both candidates and I read neither dump for it.

   UNCHANGED AND STILL TRUE from the earlier passes: the three `[1]' arrays
   are reload spills and plain scalars measure byte-identical; the struct
   reconciliation for `p'/`q' is free; `g' needs 11 refs, not 12; the
   goto-back-edge lever is shut; the body needs no return-type alias.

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
