/* func_lo16_80019AF8 -- 774 words / 774 target / 89 ALIGNED ROWS, 2026-12-02.
   MEASURED FROM A PRISTINE `parksplice' ON THE UNIT AS IT STANDS (base body
   774/101 at 189d28eb).  The standalone agrees: `onefunc.py' on this spliced
   unit also reads 774/89.

   ONE CHANGE against the 774/101 live body, and it closes the TWELVE-ROW
   SPILL-SLOT ROTATION at candidate words 107/110/118/122/146/169/256/267/
   275/288/328/341 for ZERO words:

     * `s8 *pc' is DELETED from the outer declaration block and re-declared in
       a NESTED BLOCK that opens AFTER `idx = y * *(s32 *)D_8001F660 + x;'.

   WHY, and the position is the whole device.  Stack slot offsets are strictly
   monotone in PSEUDO NUMBER -- reload1.c:759 walks `alter_reg (i, -1)' over
   the pseudos ASCENDING before any spilling, and all eleven slots in this
   function obey it (0x78=81 `x', 0x80=82 `y', 0x88=96 `lim', 0x8C=97 `pc',
   0x90=182, 0x94=188, 0x98=222, 0x9C=252, 0xA0=613, 0xA4=796, 0xA8=799).
   0x90 and 0x94 are the sign-extension temps of `y' and `x' that
   `idx = y * W + x' creates, numbered 182 and 188; `pc' as an OUTER-BLOCK
   declaration is numbered 97, so it always sorts BELOW them.  The target has
   the two temps at 0x8C/0x90 and `pc' at 0x94 -- i.e. `pc' numbered ABOVE
   188.  Declared in a block entered after that statement, `pc' gets a pseudo
   above 188 and the three slots come out in the target's order.

   DECLARATION ORDER CANNOT DO THIS, which is why the park's 1584-cell sweep
   could not see it: permuting the outer block only redistributes the numbers
   80..110 and never crosses a body temp.  Both 3-cycles of (`x', `y', `pc')
   measured WORSE (774/125 and 774/116) and in both the twelve rows SURVIVE
   unchanged -- 0x90/0x94 stay put and `pc' moves DOWN, to 0x80 and 0x74.

   THE GUARD, WATCHED FIRING: open the same block ONE STATEMENT EARLIER, above
   `idx = ...', and the body reads 774/101 again -- the base.  `s8 *pc =
   &fl[idx];' as an initialiser instead of a separate assignment is 774/89,
   identical.

   LEGALITY.  `pc' has exactly five references in the function and all five
   are inside the new block; it is never address-taken (`&pc' zero times), it
   is assigned before every read on every path, and the function has no
   `goto' and no labels.  A narrowed scope on a never-address-taken local
   whose uses are all inside it is semantics-neutral.

   GATES.  `lui' decoded from opcode 0x0F: 57, the target's 57.  `subu' 0 and
   `or' 0, both of which the target has NOWHERE.  No mnemonic class present in
   the candidate and absent from the target.  The whole-body histogram is
   BYTE-FOR-BYTE the 774/101 body's: addu 85 (target 84), nop 74 (target 74),
   delta `lw +3  addu +1  sll -1  sra -1  lhu -1  sh -1'.
   ovlverify masked words 144 against the 101 body's 156 -- minus twelve.
   relcand ok, 4 data symbols, 31 calls, 0 mismatch.  braceaudit 0 unbalanced.
   clang-format clean over the edited region.

   THE STALE COMMENT: the VISIT 8 block above `s32 nr' still describes `s8
   *pc''s position in the outer block as a 3-row lever.  `pc' is no longer in
   that block; that note needs re-pricing or deleting when this is placed. */
s32 func_lo16_80019AF8(void)
{
    s8 fl[0x10];
    u8 cnt[0x10][4];
    s16 dd;
    /* `s16 x; s16 y;' MUST SIT HERE, ABOVE THE POINTERS.  This is the whole
       frame-size lever: it is what makes the frame 0xE0 and the stack slot
       layout identical to the target's.  See the FRAME section in the header.
       Moved below the pointers it is 774 words / 283 rows and a 0xD8 frame. */
    s16 x;
    s16 y;
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *room;
    UnkDngRoom2970 *base;
    UnkDngRoom2970 *rc;
    UnkDngRoom2970 *q;
    u8 *qq;
    u8 *cc;
    u8 *cn;
    /* VISIT 5: `pm' IS THE THIRD CHANGE AND IT IS A POINTER, NOT A TEMP.  It
       is set and dereferenced inside the `nr < 2' arm below (see its site) and
       it is worth 2 rows.  The declaration's POSITION here is free -- declared
       last in the block instead it is the same 774/119 -- but the TYPE and the
       deref are not: `u16 *pm' is 774/120, an `s32' value temp
       (`gm = g->unk_16; mm = (1 << gm) - 4;') is EXACTLY INERT at 774/121, and
       declaring or even assigning `pm' without dereferencing it is inert too.
       See VISIT 5 in the header. */
    s16 *pm;
    /* `rn' is VISIT 3's first change and it is worth TWO WORDS.  It must be
       assigned EARLY -- immediately after `cn', BEFORE the `if (y)' arm -- so
       that cse shares the `nxt * 4' it computes with the one `cnt[nxt]' needs.
       Assigned immediately before its use instead it is exactly inert (778
       words again); assigned between the `if (y)' arm and `*cn = *cn - 1;' it
       is 777/188.  See THE FOUR WORDS in the header. */
    UnkDngRoom2970 *rn;
    s16 cx; /* HONEST SHAPE: the target sign-extends cx from 16 bits in both
               marker copies.  `s32 cx' here is -4 words of COMPENSATION and on
               THIS body it overshoots to 771.  Do not widen it. */
    s16 cy;
    s16 d; /* NOT s32 -- 1 row.  See WIDTHS: visit 1 priced `u16' and `s32'
              and never tried `s16'.  RE-PRICED on visit 4b's 130 body:
              `u16' is identical at 774/130, `s32' is 774/131 AND worse in
              shape (region 27 gains `lh +1  lhu -1'). */
    s32 lim;
    /* VISIT 8: THIS DECLARATION'S POSITION IS WORTH 3 ROWS AND IT IS THE
       FIRST DECLARATION-ORDER FIND IN THIS PARK.  `alter_reg' hands out stack
       slots walking the pseudos in CREATION order and `allocno_compare'
       (global.c:587) breaks a priority tie on the allocno INDEX, which is
       that same order -- so the declaration list is an allocation lever, and
       reordering uninitialised block-scope declarations cannot change what
       the function computes.  Precondition confirmed from this function's own
       `greg' section: three slots spill, `Spilling reg 9.', `Spilling reg
       10.' and `Spilling reg 65.'
       IT IS A THRESHOLD, NOT A POINT.  Declared where it used to be, between
       `UnkDngRoom2970 *q' and `u8 *qq', the body is 773/109; moved to ANY
       slot from here to last in the block it is 773/106, and the mirror move
       of `s32 lim' up above the pointers, plus six transpositions of `pc'
       against an `s32', read the same.  Thirty-seven cells beat the base in
       round 0 on the old unit and they are ONE equivalence class: what the
       allocation cares about is that `pc' sits BELOW the `s32' group, not
       where exactly.  The sweep reached a fixed point on six bodies and on
       BOTH units, always through this same relocation.  See DECLARATION
       ORDER in the header. */
    s32 nr;
    s32 i;
    s32 j;
    s32 idx;
    s32 nxt;
    /* VISIT 3b: `nn' and `mm' are the two hoist carriers in the `nr < 2'
       fallback.  ONE SET EACH, which is the point -- `local-alloc.c:470-474'
       only hands a pseudo to LOCAL alloc when it is block-local with one
       death, and one name covering both hoists is not that.  A FRESH name is
       also what keeps the body word-exact: carried by the dead `nxt' instead
       (which is what the permuter's 773/171 find does) the same hoist is ONE
       WORD SHORT.  See THE PERMUTER'S SECOND VISIT in the header. */
    s32 nn;
    s32 mm;
    s16 rx;
    s16 ry;
    s32 rw;
    /* VISIT 6: `s16 rh' -- NOT `s32' -- AND THIS IS WHAT CLOSES REGION 8.
       The region-8 fault is the target's COPY of `ret + 5' that combine
       deletes on the candidate side (four explicit carriers were measured
       exactly inert; see AND THE TWO REMAINING SINGLE WORDS in the header).
       A 16-bit `rh' has to be STORED truncated, so the untruncated int and
       `rh' are genuinely two values and the copy is no longer a copy -- it
       survives cse.  Region 8 goes from `addu -1' to absent.
       The change was ONE WORD LONG alone (775/108) on the 774/116 body and
       paid only paired with the `ncc' hoist, which VISIT 8 has since removed;
       re-priced on the live body it pays 8 rows BY ITSELF (`s32 rh' is
       773/110), so that pairing was a property of the old body and not of
       this width.  `u16 rh' and `unsigned short rh' were the same 774/109 and
       `u32 rh' exactly inert; EVERY cast at a USE instead of
       the declaration is exactly inert too (774/116 at the definition, at
       `unk_06', at either call, and in all combinations) -- the truncation
       has to happen on the STORE to make the second value.
       GATE: unconditional.  Every read of `rh' is 16-bit -- both calls take
       `s16' parameters, `unk_06' is `u16', and the test is on `(s16)rh' --
       so `s32', `s16' and `u16' agree on every value.  The `(s16)' cast on
       the test below is therefore REDUNDANT with `s16 rh' and removing it is
       free, while `u16 rh' with the cast removed is an UNSIGNED compare,
       772/119 and a different program. */
    s16 rh;
    u16 r;
    /* VISIT 8: `q2' IS A NAME SPLIT, NOT A NEW VALUE, AND IT IS FIVE ROWS
       FOR ONE WORD.  `q' had three disjoint live regions -- the `nr < 2'
       fallback, the DC34 tail loop below and the counting loop after it --
       and one allocno spanned all three.  A FRESH ONE-SET name in the DC34
       loop gives `local-alloc.c:470-474' its `reg_n_deaths == 1' and hands
       `global_alloc' two quantities instead of one.  Five rows, ONE WORD
       SHORT, and the two payers are the `lim' wrapper below and the dropped
       `ncc' hoist -- this unit needs TWO of them, see THE UNIT CHANGED UNDER
       THIS VISIT in the header.  Leave-one-out: 775/107 without `q2'.
       SATURATES AT ONE SPLIT: splitting the counting loop instead reads the
       same and both together STILL read the same, so it is one word and not
       two.  The same split elsewhere is much worse -- `room' 767/201, `rc'
       770/181, the `nr < 2' arm's own `q' 774/105, `nxt = j' 773/169 -- and a
       fresh INDEX is inert in this loop and 774/110 in the counting one, so
       it is the POINTER's live range and not the loop.
       `partsweep' cannot propose this: by design it MERGES sites that hold
       one value and never splits a name.  AND IT IS ORTHOGONAL TO THE WHOLE
       PERMUTER SPACE: applied to each of the run's 64 finds it is minus one
       word and minus five rows in all 64 cases, with no anchor failures.
       See THE NAME SPLIT in the header. */
    UnkDngRoom2970 *q2;

    nr = 0;
    lim = 0x400;
    g = (UnkDngLo16Grid *)D_8008333C;
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        *(s32 *)D_8001F660 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        *(s32 *)D_8001F660 = 3;
    }
    else
    {
        *(s32 *)D_8001F660 = 4;
    }
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        D_8001F664 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        D_8001F664 = 3;
    }
    else
    {
        D_8001F664 = 4;
    }
    for (i = 0x20; i > 0; i--)
    {
        qq = &D_8001F6A8[i * 2];
        qq[1] = 0;
        qq[0] = 0;
    }
    D_8001F668 = 0;
    if ((s16)func_800A6DA4(0, 0x200) < 2)
    {
        nr = 1;
    }
    else
    {
        i = 0;
        /* THE CANCELLED PAIR THAT USED TO BE HERE MUST NOT COME BACK, AND
           THE LOOP MUST STAY IN THIS `while' FORM WITH `y--' BEFORE `i++'.
           This closes regions 3 AND 4 together: the target STRENGTH-REDUCES
           `cnt[i]' (`addiu $s0,$s0,0x4' in the `bgez' delay slot, store at
           `0x10($s0)') where the candidate used to recompute it with
           `sll'+`addu'.

           The pair was costing the giv.  `loop.c:3961' does
           `benefit -= add_cost * bl->biv_count' before `loop.c:3996' tests
           `v->lifetime * threshold * benefit < insn_count', and three
           increments in the loop (`i++', `i--', `i++') made `biv_count' 3,
           which drove the benefit NEGATIVE -- the dump prints
           `giv of insn 239 not worth while, -62 vs 19.'  With one increment
           the same giv scores 62 >= 19 and the dump reads `giv at 239 reduced
           to (reg:SI 892)'.  Those printed numbers pin THIS loop's constants
           at threshold 31, add_cost 2, copy_cost 4, insn_count 19 -- read them
           off your own dump rather than quoting them, they are per-loop.

           And `y--' has to be BEFORE `i++': after it is 775/155, which is the
           `for' loop again.  Dropping the pair ALONE is also 775/155, one word
           LONG, because sched2 does put `i++' in the `lhu 0x80($sp)' shadow and
           then `fill_simple_delay_slots'' backward scan takes the NEAREST
           eligible insn and steals `i++' for the `bgez' slot.  Writing `y--'
           in the body puts the y load/decrement/store ahead of the two stores
           in RTL, so sched2 can leave the giv increment last and reorg takes
           IT -- leaving `i++' in the shadow, and region 4 then matches the
           target instruction for instruction.  `y = y - 1' is byte-identical;
           every position between the `fl' store and `i++' is 774/142.

           Trip count, `i' range and `y''s exit value (-1) are identical to the
           `for'. */
        y = D_8001F664 * *(s32 *)D_8001F660 - 1;
        while (y >= 0)
        {
            fl[i] = (func_800A6D30() & 3) != 0;
            *(s32 *)cnt[i] = 0;
            y--;
            i++;
        }
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                {
                    s8 *pc;

                    pc = &fl[idx];
                    if (*pc > 0)
                    {
                        rx = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1)) +
                             x * (0x40 / *(s32 *)D_8001F660);
                        ry = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + y * (0x40 / D_8001F664);
                        rw = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1));
                        rh = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + 5;
                        /* VISIT 6: no `(s16)' cast -- `rh' IS `s16' now, so the
                           cast the body carried here is redundant and dropping it
                           is free (774/109 either way).  Do NOT widen `rh' and
                           keep the cast instead: that is the 774/116 body. */
                        if (rh < 5)
                        {
                            rh = 5;
                        }
                        if (func_lo16_80017584(rx - 2, ry - 2, rw + 9, rh + 4) == 0)
                        {
                            D_800E2970_s[idx].unk_0A = 1;
                            func_lo16_80017668(rx - 2, ry - 2, rw + 9, rh + 4, (u16)(idx + 1));
                            room = &D_800E2970_s[idx];
                            /* VISIT 7: THE `room++; room--;' PAIR THAT USED TO BE
                               HERE IS GONE.  It was worth 6 rows on the 774/197
                               body and it is EXACTLY INERT on the 107 one -- and
                               not merely equal-scoring: with it removed the whole
                               instruction stream is BYTE-IDENTICAL, so `aligndiff
                               -v' output diffs clean against the body that keeps
                               it.  Deleted rather than kept with a note, the same
                               way visit 5 deleted the `idx' pair and visit 7 the
                               `cn' one. */
                            room->unk_00 = rx + 1;
                            room->unk_02 = ry + 1;
                            room->unk_04 = rw + 3;
                            room->unk_06 = rh - 2;
                            nr++;
                            nr--;
                            nr++;
                            nr--;
                            room->unk_08 = func_800A6D30() & 0x60;
                            /* THE REAL `nr++' GOES BELOW THIS CALL, NOT ABOVE IT,
                               AND IT IS THE WORD THE TWO HOISTS GIVE AWAY.  The
                               target emits `addiu $s7,$s7,0x1' at 0x80019EEC --
                               region 11, i.e. AFTER the `jal func_800A6D30' for
                               `unk_08' -- and above the call the candidate's
                               `nr++' instead fills region 10's load shadow, which
                               the target leaves as a `nop'.  Moving it closes both
                               regions 10 and 11.
                               ALONE THIS IS A REGRESSION: 775 words / 180 rows on
                               the 183 body -- ONE WORD LONG -- so it is only ever
                               takeable with the two hoists.  The two cancelled
                               pairs STAY ABOVE the call: moving the whole group
                               down is 774/165 against 774/155. */
                            nr++;
                            *pc = 2;
                            *(s32 *)cnt[idx] += 0x1010101;
                        }
                        else
                        {
                            *pc = 0;
                            cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                            cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                            rc = &D_800E2970_s[idx];
                            rc->unk_00 = cx;
                            rc->unk_02 = cy;
                            D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                        }
                    }
                    else
                    {
                        cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                        cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                        rc = &D_800E2970_s[idx];
                        rc->unk_00 = cx;
                        /* THE BLOCKER SITS ONE STATEMENT EARLIER THAN IT USED TO,
                           AND THAT IS WORTH A WORD OF SHAPE.  The target
                           cross-jumps EXACTLY ONE insn of these two copies -- the
                           final `sh $v0, 0x2($v1)' at .Llo16_8001A0CC -- and keeps
                           the other 50.  With the `__asm__("")' as the LAST
                           statement of this arm that one `sh' cannot merge either,
                           so the body carried two of them (region 14 read `sh +1').
                           Moved ABOVE the D_800EA000_s store the merge covers that
                           one `sh' and stops at the asm: 776/193 -> 775/192.
                           VISIT 7: ON THE 107 BODY THIS DEVICE IS EXACTLY INERT
                           AND THE STREAM IS BYTE-IDENTICAL WITHOUT IT -- 774/107
                           either way, same whole-body and per-region histograms,
                           `aligndiff -v' output diffs clean.  It is KEPT anyway,
                           as a GUARD rather than as a device: the park's own
                           visit-1 line says removing it was worth MINUS 52 WORDS
                           (738 against 790) because cross-jumping then merged
                           about fifty insns of these two copies.  What has changed
                           is that the two copies' register allocation has diverged
                           far enough that `jump.c' no longer finds an identical
                           insn run to merge, which is the allocation-moved rule
                           cutting the other way.  Re-converge the two copies and
                           the 52-word cliff is back, so this one is not safely
                           deletable on the strength of one inert measurement.
                           FLAGGED FOR A DECISION, not deleted. */
                        __asm__("");
                        rc->unk_02 = cy;
                        D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                    }
                }
            }
        }
    }
    func_lo16_80017560();
    D_80081468h[3] = nr;
    if ((s16)nr < 2)
    {
        D_80081468h[3] = 1;
        q = D_800E2970_s;
        /* This bare `do { } while (0)' is worth 7 rows and 0 words.  It has
           NO condition variable, so there is nothing to gate -- it is a pure
           identity wrapper.  Depth 2 is inert (244) and wrapping `q->unk_02'
           as well is one row worse (245), so one statement at depth 1 is the
           whole lever. */
        do
        {
            q->unk_00 = 2;
        } while (0);
        /* Cancelled pair, 3 rows and 0 words: 774/186 -> 774/183.  GATED:
           `q = D_800E2970_s;' is unconditional two statements above.
           SATURATES AT ONE (two pairs also 183) and POSITION IS THE LEVER --
           moved BELOW `q->unk_02 = 2;' it is 186, i.e. exactly inert.  Found
           by `refsweep' round 1 on the 774/186 body; the `do { } while (0)'
           above is STILL worth 10 rows on this body (removing it is 193), so
           the two are independent and both stay. */
        q++;
        q--;
        q->unk_02 = 2;
        /* TWO HOISTS, AND THEY ONLY COST A WORD TOGETHER.  Each one alone is
           WORD-EXACT (774/176 for `nn', 774/178 for `mm' on the 183 body);
           the PAIR is 773 -- one SHORT -- because the second one fills
           region 18's load-shadow `nop'.  That is the word the `nr++' move
           below gives back, so the three of them are one change.
           POSITION IS THE LEVER: here (between `q->unk_02' and `q->unk_0A')
           is 774/166 for `nn' alone against 774/174 one statement later and
           774/171 one statement earlier. */
        /* VISIT 5: `pm' -- A POINTER TO `g->unk_16', SET AND DEREFERENCED, AND
           IT IS WORTH 2 ROWS (774/121 -> 774/119).  Found by the permuter on
           the 127 body as `new_var' and then characterised: what pays is a
           fresh `s16 *' that is DEREFERENCED.  `s16 *pm;' declared and never
           set, set and never dereferenced, or replaced by an `s32' value temp
           are all EXACTLY INERT at 774/121; `u16 *pm' is 774/120; reusing the
           dead `s8 *pc' or `u8 *qq' with a cast is 774/120.  POSITION is free
           over a range -- here, one statement lower immediately above `mm',
           and hoisted right out of the arm above `func_lo16_80017560()' are
           all 774/119 -- but NOT at the top of the function next to
           `g = (UnkDngLo16Grid *)D_8008333C;', which is 776/135. */
        pm = &g->unk_16;
        nn = (1 << g->unk_14) - 4;
        mm = (1 << *pm) - 4;
        q->unk_0A = 1;
        q->unk_04 = nn;
        q->unk_06 = mm;
        q->unk_08 = func_800A6D30() & 0x60;
        func_lo16_8001CE44((s16 *)q, 0);
    }
    else
    {
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                /* THE PERMUTER'S FIND (`output-6335-2'), AND IT IS A NAME
                   DELETED RATHER THAN A DEVICE ADDED: this loop used to run
                   through `q = &D_800E2970_s[idx];'.  Dropping the local and
                   taking the bare subscript TWICE is 774/183 -> 774/173.
                   Legal because every later read of `q' is preceded by its own
                   assignment (`q = D_800E2970_s;' in the `nr < 2' arm,
                   `q = &base[i];' and `q = &D_800E2970_s[i];' in the two tail
                   loops), so removing this set changes nothing observable.
                   `partsweep' cannot find it: it enumerates PARTITIONS of the
                   (region, local) sites and never considers deleting a site. */
                if (D_800E2970_s[idx].unk_0A != 0)
                {
                    func_lo16_8001CE44((s16 *)&D_800E2970_s[idx], idx);
                }
            }
        }
        func_lo16_80019A84(0x4000);
        idx = (func_800A6D30() & 0xFFFF) % (D_8001F664 * *(s32 *)D_8001F660);
        d = func_800A6D30() & 6;
        base = D_800E2970_s;
        do
        {
            for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
            {
                if (fl[idx] > 0 && base[idx].unk_0A != 0)
                {
                    break;
                }
                /* VISIT 4b: THIS UPDATE IS TWO STATEMENTS, NOT ONE, AND THE
                   SPLIT IS TWO ROWS.  Written `idx = (idx + 1) % N;' gcc
                   computes the sum into a TEMP (`addiu $v0,$s2,0x1' then
                   `div $zero,$v0,$v1'); split in two it updates IN PLACE,
                   which is the target's shape exactly -- `addiu $s2,$s2,0x1'
                   at 0x8001A344 then `div $zero,$s2,$v1' at 0x8001A34C.  The
                   same split on the second search loop's `j' is one more row
                   and the two together are 774/130 -> 774/127.  `stmtsweep'
                   reports ZERO movable assignments in this whole body and
                   does not consider a chained or compound assignment at all,
                   so this is outside every sweep's space; the thirteen other
                   splits in the body were measured and are inert or worse
                   (table in VISIT 4b). */
                idx = idx + 1;
                idx = idx % (D_8001F664 * *(s32 *)D_8001F660);
                /* THE `idx++; idx--;' PAIR THAT USED TO BE HERE IS GONE.  It
                   was worth 1 row at 774/155 and it is EXACTLY INERT on the
                   127 body -- and not merely equal-scoring: the two bodies'
                   instruction streams are BYTE-IDENTICAL (774 words, same
                   md5).  A device with nothing left to buy does not belong in
                   the source, so it is deleted rather than kept with a
                   note. */
            }
            if (i >= D_8001F664 * *(s32 *)D_8001F660)
            {
                break;
            }
            y = idx / *(s32 *)D_8001F660;
            /* VISIT 5: `i = 4;' SITS HERE, NOT IMMEDIATELY ABOVE THE `do'
               LOOP, AND THE MOVE IS 1 ROW.  Found by the permuter on the 127
               body.  Measured on the cn/pm body: here, one line lower (after
               `x = idx % ...') and one line HIGHER (above `y = ...') are all
               774/119; after `nxt = idx;' and at its old place immediately
               above the `do' is 774/120.  So the lever is only "not adjacent
               to the loop header", and `stmtsweep' cannot offer it -- the
               statement it would have to move past carries a `/' on a deref
               and the whole body reports ZERO movable assignments. */
            i = 4;
            x = idx % *(s32 *)D_8001F660;
            /* VISIT 5b: THE `(s16)' CAST HERE IS 3 ROWS AND IT IS FREE OF
               WORDS -- it adds no `sll'/`sra' pair, so combine folds the
               extension and only the allocation moves.  SAFE: `idx' is a grid
               index in [0, 15] on every path (N = D_8001F664 * D_8001F660 is
               at most 4*4, `idx' is always `% N' or a callee's grid index), so
               the truncation is lossless.
               The permuter found this as a fresh `short new_var;' with
               `new_var = idx; nxt = new_var;', and the CARRIER IS NOT THE
               LEVER: `nxt = (s16)idx;' with no new local is the same 774/116,
               as is `(s32)(s16)idx', as is carrying it through the dead `cx',
               `cy', `rx' or `ry'.  What does NOT work: `nxt = idx; nxt = nxt;'
               is exactly inert at 774/119, a `u8'/`s8' carrier and `dd' lose
               word-exactness, and `s16 nxt;' in the declaration block -- the
               width change `widthsweep' would have to propose -- is 779/323.
               So this is a 16-bit truncation on ONE assignment, not a width.
               THE CAST PAYS AT THIS ASSIGNMENT ONLY: `idx = (s16)nxt;' at the
               tail of the carve loop is 775/117, `nxt = (s16)j;' in the
               `i <= 0' arm is 775/120, and either without this one is 775/120.
               */
            nxt = (s16)idx;
            room = &base[idx];
            do
            {
                /* Cancelled pair, 10 rows and 0 words.  GATED: `lim' is
                   assigned `lim = 0x400;' unconditionally at the top of the
                   function.  SATURATES AT ONE (two and three pairs are both
                   774/187).  DO NOT also add devsweep's `if (pc)' arm around
                   the search loop's `idx = (idx + 1) % ...': alone that is
                   774/196, but stacked on this pair it is 774/208 -- 21 rows
                   WORSE than this pair by itself. */
                /* VISIT 9: VISIT 8's `do'-`while (0)' WRAPPER ROUND THIS PAIR
                   IS GONE AND THE BODY IS BYTE-IDENTICAL WITHOUT IT.  The
                   wrapper was visit 8's +1-word payer for the `q2' split
                   (permuter find `output-4800-3'); the `(s16)' cast on
                   func_lo16_8001A768's return pays that word instead, so the
                   wrapper has nothing left to buy.  Measured three ways on
                   the cast body -- wrapper plus a second bare pair below it,
                   a bare pair below `cc = ...', and this, the wrapper
                   REPLACED by the bare pair -- all three are 774/101 and all
                   774 decoded words are EQUAL, 0 differing.  So take the one
                   that carries one device instead of two.
                   Still worth 10 rows: without any pair here, 774/111.
                   SATURATES AT ONE; a second pair anywhere in this block, and
                   the wrapper at depths 1 to 4, are all 775/102.  DO NOT also
                   add devsweep's `if (pc)' arm around the search loop's
                   `idx = (idx + 1) % ...': alone that is 774/196, but stacked
                   on this pair it is 774/208. */
                lim++; lim--;
                cc = &cnt[idx][(u16)d >> 1];
                if (*cc != 0)
                {
                    dd = d;
                    func_lo16_8001A710();
                    /* VISIT 9: THE `(s16)' CAST ON THIS RETURN IS THE
                       EXTENSION THE TARGET PERFORMS, AND IT CLOSES REGION 26.
                       Target words 586/587 are `sll $v0, $v0, 16' and
                       `sra $s0, $v0, 16' before the `bltz'; we emitted a bare
                       `move', which was region 26's whole `-1 word /
                       addu +1  sll -1  sra -1'.  Commit 6de4cb1d landed this
                       callee with an `s32' return where this park had declared
                       `s16', so the extension is no longer reachable through
                       the prototype -- it has to be written at the USE.
                       Alone: 775/102, one word LONG at ZERO row cost, with
                       `addu' +2 -> +1 and `sll'/`sra' -2 -> -1.  The bare
                       `lim' pair above pays the word and the two together are
                       774/101.  Leave-one-out: 773/103 without the cast.
                       The cast at the `nxt >= 0' test instead is 775/104, in
                       the func_lo16_8001AC4C argument instead 775/104, and all
                       three casts together 775/105, so it is THIS site; and
                       `s16 nxt' at the declaration is 779/309, which is the
                       brief's "a narrowed declaration and a cast at a use are
                       not interchangeable" at its widest. */
                    nxt = (s16)func_lo16_8001A768(&dd, x, y, fl, cnt[0], 1, idx);
                    if (nxt >= 0)
                    {
                        if (func_lo16_8001AC4C((s16)d, dd, idx, nxt, fl) != 0)
                        {
                            return 1;
                        }
                        cn = &cnt[nxt][((dd + 4) & 7) >> 1];
                        /* VISIT 8: THE `*cc' LOAD IS NO LONGER HOISTED
                           AND `u8 ncc' IS GONE WITH IT.  Visit 6 carried the
                           load above the `if (y)' arm in `ncc' to balance
                           region 27, and it was worth 2 rows on the 774/107
                           body.  On this body DROPPING it is the +1-word
                           payer the `q2' split needs, which is why it is
                           gone rather than kept: it closes region 27 outright
                           instead of balancing it, and it took the park's
                           only uninitialised-read device with it (see the
                           `if (y)' arm below).  Re-priced here, restoring the
                           hoist is 775/102, one word LONG.
                           The three other word-short spellings of the same
                           statement that visit 6's run found are also gone and
                           should not come back -- `nn = *cc' above `cn' and
                           `nr = *cn;' moved above the store were the SAME
                           word, not additional ones. */
                        /* VISIT 7: THE `cn++; cn--;' PAIR THAT USED TO BE HERE
                           IS GONE.  It was worth 1 row on the 774/155 body,
                           visit 6 measured it exactly inert at 774/109, and
                           removing it is not merely equal-scoring: it turns
                           the body's ONLY `or' into an `addu'.  Region 27 read
                           `nop -1  or +1' with the pair and reads
                           `addu +1  nop -1' without it, and the whole-body
                           histogram loses `or +1' for a second `addu'.  So the
                           deletion is a SHAPE improvement at equal rows -- the
                           `or' was a mnemonic class the target has nowhere in
                           this body. */
                        /* VISIT 3c: THE `if (y)' DUPLICATED ARM MOVED HERE
                           FROM `*cc = *cc - 1;', AND THE MOVE IS WORTH 6
                           ROWS -- but only as a move, which is why it took a
                           `devsweep' re-run plus a subset split to see.
                           GATED either way: `y = idx / *(s32 *)D_8001F660;'
                           is executed immediately above this `do' loop on
                           every path that reaches here.  Measured on the
                           774/155 body:
                             arm at `*cc' only (as it was)        774 / 155
                             arm at BOTH sites                    774 / 151
                             arm HERE only               <- KEPT  774 / 149
                             arm at NEITHER site                  776 / 164
                           so the `*cc' arm alone is worth 9 rows AND 2 words,
                           and this site is worth 6 more than that -- while
                           having the device at both sites is 2 rows WORSE
                           than having it only here.  `if (x)' here instead of
                           `if (y)' is 774/153.  (The old note said `if (x)'
                           at the `*cc' site was 774/235 and the arm at both
                           sites 775/237; those were measured on the 774/244
                           body and the two-site figure no longer holds.) */
                        if (y)
                        {
                            /* VISIT 8: THE `ncc++; ncc--;' PAIR THAT
                               VISIT 7 PUT HERE IS GONE, AND THAT IS WHY
                               NOTHING IN THIS BODY READS AN UNINITIALISED
                               LOCAL ANY MORE.  With the `*cc' hoist dropped
                               above, `ncc' had no reference left but this
                               pair; the pair then measured EXACTLY INERT at
                               774/102, so it and `u8 ncc;' were deleted
                               together rather than kept with a note.
                               Visit 7's reading of it stands as history and
                               is in VISIT 7 in the header: the position was
                               the whole lever, the name was the measurement,
                               and it was one cell in 5859. */
                            rn = &base[nxt];
                        }
                        else
                        {
                            rn = &base[nxt];
                        }
                        *cc = *cc - 1;
                        /* VISIT 5: THE DECREMENT GOES THROUGH `nr', AND THE
                           CARRIER'S IDENTITY IS THE WHOLE LEVER -- 5 ROWS.
                           GATED: `nr' is DEAD from here on.  Its last read is
                           `D_80081468h[3] = nr;' / `if ((s16)nr < 2)' above
                           this whole arm, and nothing below reads it, so the
                           carve block may use it as scratch.  `*cn' is `u8 *'
                           and `nr' is `s32', and the arithmetic is identical:
                           `*cn - 1' promotes to int and truncates on store
                           exactly as `nr - 1' does.
                           THIS IS NOT THE EXPRESSION SPLIT.  Every OTHER
                           carrier for the same two statements is EXACTLY
                           INERT -- a fresh `s32'/`s16'/`u8' local, and the
                           live-but-dead-here `cy', `cx', `rx', `ry', `r' are
                           all 774/124 on the pm/i4 body, as are
                           `*cn = *cn; *cn = *cn - 1;', `*cn -= 1;' and
                           `(*cn)--;' -- while `mm' and `rh' are 774/130, `pc'
                           774/142, `rw' 774/148, `q' 774/196, and `nn', `j',
                           `rc' and `dd' lose word-exactness.  Only `nr' pays,
                           in either statement order (`nr = *cn - 1; *cn = nr;'
                           is also 774/119), so what moved is `nr's own
                           allocno, not the shape of the decrement.  An
                           `nr++; nr--;' pair added in this loop ON TOP of
                           this is exactly inert, which says `nr' already has
                           everything the loop can give it. */
                        nr = *cn;
                        *cn = nr - 1;
                        room->unk_0C = 1;
                        /* VISIT 4b: `rn->unk_0C = 1;' SITS BELOW THE FIRST
                           `D_8001F6A8' STORE, NOT ABOVE IT, AND THE ONE PLACE
                           IS TEN ROWS -- 774/140 with the two `unk_0C' stores
                           adjacent, 774/130 with this one statement between
                           them.  Adjacent, gcc gives both stores the SAME
                           register for the constant 1 (`li v0,1' then two
                           `sh v0'), so the body was short the target's
                           `addu $t1,$t2,$zero' at 0x8001A4AC -- the copy that
                           gives the second store its own register -- and it
                           padded TWO slots with `nop' across that stretch
                           where the target pays only one.  Split, gcc emits
                           the copy AND the copy takes the second slot
                           (`move t1,t2' at 0x8001A4CC): the whole-body
                           histogram loses `addu -1' and `nop +1' in the same
                           step, which is what proves they were one fault.
                           Region 27 goes from
                           `addu -1  nop +1  or +1' to `or +1' alone.  Legal:
                           `D_8001F6A8' and `D_800E2970_s' are distinct
                           globals, so the two stores cannot alias.  The
                           exhaustive permutation table for this block is in
                           the header (VISIT 4b); no sweep can offer this
                           move, because `stmtsweep' varies the position of a
                           simple ASSIGNMENT and this is a store through a
                           pointer. */
                        D_8001F6A8[D_8001F668 * 2] = idx;
                        rn->unk_0C = 1;
                        D_8001F6A8[D_8001F668 * 2 + 1] = nxt;
                        D_8001F668 = D_8001F668 + 1;
                        break;
                    }
                }
                i--;
                d = (d + 2) & 6;
            } while (i > 0);
            /* ARM ORDER IS A 29-ROW LEVER AND IT IS NOT A DEVICE.  Written the
               other way round -- `if (i > 0)' with the `d = (dd + 2) & 7;'
               arm first -- this body is 774/233.  The all-directions-failed
               search has to be the THEN arm and the success path the ELSE
               arm.  `i <= 0' and `!(i > 0)' emit byte-identical assembly
               (only the `.file' directive differs), so the house spelling is
               free. */
            if (i <= 0)
            {
                j = (idx + 1) % (D_8001F664 * *(s32 *)D_8001F660);
                for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
                {
                    if (base[j].unk_0C != 0 && fl[j] > 0)
                    {
                        break;
                    }
                    /* VISIT 4b: split in two, same lever as the first search
                       loop's `idx' update above -- one row.  The INITIAL
                       `j = (idx + 1) % N;' must NOT be split the same way
                       (774/132), and merging `j' into `nxt' so the index
                       lands in a callee-saved register the way the target's
                       does is 774/132 as well. */
                    j = j + 1;
                    j = j % (D_8001F664 * *(s32 *)D_8001F660);
                }
                nxt = j;
            }
            else
            {
                d = (dd + 2) & 7;
                fl[idx] = fl[idx] - 1;
                if (fl[idx] <= 0)
                {
                    fl[idx] = -1;
                }
            }
            idx = nxt;
            lim--;
        } while (lim >= 0);
        for (i = D_8001F664 * *(s32 *)D_8001F660 - 1; i >= 0; i--)
        {
            q2 = &base[i];
            if (q2->unk_0C == 0 && q2->unk_0A != 0)
            {
                func_lo16_8001DC34((s16 *)q2);
            }
        }
        (&D_8001F668)[1] = 0;
        for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
        {
            q = &D_800E2970_s[i];
            if (q->unk_0C == 0 && q->unk_0A != 0)
            {
                (&D_8001F668)[1] = (&D_8001F668)[1] + 1;
            }
        }
    }
    func_lo16_800176EC();
    func_lo16_80017530();
    func_lo16_8001DE2C();
    return 0;
}
