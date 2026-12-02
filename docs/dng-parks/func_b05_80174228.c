/* LANDED: func_b05_80174228, csrc/ovl_dng_b05.c, agent-b05-4228c, 2026-12-01.
   **352 / 352 WORDS, 0 ALIGNED DIFFERENCES, ovlverify 0 differing.**

   (visit 1: agent-h202, 2026-11-25 -- INHERITED NOTES below, still load-bearing.
    visit 2: agent-b05-4228, 2026-12-01 -- eleven changes, 355/122 -> 352/12.
    visit 3: agent-b05-4228b, 2026-12-01 -- 352/12 -> 352/5, L2 closed.
    visit 4: THIS ONE -- 352/5 -> 352/0.  ONE STATEMENT MOVED.)

   Verified from a PRISTINE copy of committed `csrc/' via parksplice:
   aligndiff 352 words / 0 differences, ovlverify 352/352 words / 0 differing.

   ===================================================================
   THE LANDING -- ONE LINE, AND IT IS A LOOP-PASS BUDGET LEVER
   ===================================================================

   `svp = sv;' MOVES FROM ABOVE THE `while' TO THE FIRST STATEMENT OF THE
   SEEDING `for' BODY.  Nothing else changes.  352/5 -> **352/0**.

       -   svp = sv;
           while (1)
           {
               e = p;
               w = 0x40;
               for (i = 3; i >= 0; i--)
               {
       +           svp = sv;
                   svp[i].vx = w;

   It is semantically the identity: `sv' is a fixed stack array, `svp' is not
   modified anywhere in the `for', the `for' always executes (i = 3), and
   `svp == sv' both during and after it on every path.  No UB, no condition,
   no device, no asm, no extra instruction.

   WHY IT WORKS -- IT PAYS THE `insn_count' DOUBLING THAT VISIT 3 PROVED WAS
   THE ONLY ROUTE, AND IT PAYS IT FOR FREE.

   Visit 3 derived the whole of L1 correctly and its arithmetic was right:
   `move_movables' (loop.c:1730) moves m when
       already_moved[regno] || threshold * savings * m->lifetime >= insn_count
   with `insn_count *= 2' at loop.c:1709 for every `moved_once' movable it
   REACHES, cumulatively; `threshold = 35'.  In the 352/5 body the outer
   (`while') movable list began

       Loop from 30 to 864: 306 real insns.
       Insn  43: regno 143 (life  1)  not desirable        <- NOT moved_once
       Insn 974: regno 127 (life 30)  halved -> MOVED to 987    <- THE FAULT
       Insn 976: regno 131 (life 30)  halved -> not desirable

   so 974 (the `-0xA0') was the FIRST `moved_once' movable reached: insn_count
   306 -> 612, and 35*1*30 = 1050 >= 612, so it hoisted out of the `while',
   crossed five calls, and reload rematerialised it as `li $t0,-160' inside
   the loop.  Visit 3's conclusion -- that the only escape is ONE MORE
   `moved_once' movable reached BEFORE 974, which doubles 974's insn_count to
   1224 > 1050 and leaves BOTH constants before the `for' -- is exactly right.
   What was wrong was "there is no such movable".

   `svp = sv' is one.  Measured, from the `-dL' dump of the landed body:

       Loop from 44 to 132: 19 real insns.                 <- the seeding `for'
       Insn  54: regno  88 (life 60), global savings 1  moved to 971   <- svp
       Insn 215: regno 144 (life  6), savings 2         moved to 972
       Insn  76: regno 119 (life  1), cond forces 215   moved to 973
       Insn 101: regno 127 (life  1), move-insn         moved to 975   <- -0xA0
       Insn 116: regno 131 (life  1), move-insn         moved to 977   <- 0x10

       Loop from 27 to 884: 307 real insns.               <- the `while'
       Insn  40: regno 143 (life  1)  not desirable        (not moved_once)
       Insn 971: regno  88 (life 63)  halved -> moved to 987
       Insn 975: regno 127 (life 31)  halved -> NOT DESIRABLE
       Insn 977: regno 131 (life 31)  halved -> not desirable

   Reading it as arithmetic:
     * the INNER pass hoists `svp = sv' out of the `for' (insn 54 -> 971) and
       therefore sets `moved_once[88]';
     * because the statement is FIRST in the `for' body it is FIRST in the
       inner movable list, so `emit_insn_before (.., loop_start)' puts it at
       the HEAD of the hoisted block -- i.e. before 975/977 in stream order,
       which is what puts it before them in the OUTER list.  Position is the
       whole lever: the doubling only helps a movable that comes AFTER it;
     * at the outer level `svp' is reached first: insn_count 307 -> **614**.
       35 * 1 * 63 = 2205 >= 614, so it is MOVED -- out of the `while', to
       immediately before it.  **THAT IS WHERE THE STATEMENT ORIGINALLY WAS,
       so the move costs nothing at all**; the emitted code is identical;
     * the `-0xA0' (975) is reached second: insn_count 614 -> **1228**, against
       35 * 1 * 31 = **1085**.  1085 < 1228, so NOT DESIRABLE -- it stays
       before the `for', as `addiu $a3, $zero, -0xA0' at word 26;
     * the `0x10' (977) is reached third at insn_count 2456 and stays too, as
       `$a2 = 0x10'.  Both constants before the `for' is the target exactly,
       and all five L1 rows close at once.

   **THE GENERAL SHAPE, AND IT IS THE PART WORTH REUSING.** `insn_count' in
   `move_movables' is a BUDGET that each `moved_once' movable halves for
   everything after it, and the cheapest way to spend one doubling is to take
   a statement that ALREADY SITS JUST ABOVE THE LOOP and write it INSIDE AN
   INNER LOOP instead.  The inner pass hoists it (setting `moved_once'), the
   outer pass hoists it straight back to where you took it from, the emitted
   code is byte-identical -- and everything later in the outer movable list
   now sees twice the `insn_count'.  A free doubling.  The candidate has to
   be loop-invariant at BOTH levels and set exactly once in the outer loop,
   which an initialisation above the loop usually is.

   ===================================================================
   THE IDEA THAT GOT HERE -- AN ASM PURE-INPUT.  IT WORKS, AND IT IS
   3 WORDS, SO IT IS NOT THE LANDING.  RECORDED BECAUSE IT CLOSES L1's
   FOURTH BLOCKER AND VISIT 3's "UNREACHABLE" VERDICT WAS WRONG.
   ===================================================================

   Visit 3 closed route (d) -- a FRESH local set inside the seeding `for'
   from a while-invariant register -- with "the set is then DEAD, and cse1
   deletes a set whose destination is never used.  A fresh holder therefore
   needs a USE, the use must be free, and there is none."  **A use does not
   have to COMPUTE anything.  An extended asm with a pure input is a use and
   ONLY a use, and it emits no instruction:**

       s32 tz;
       ...
       for (i = 3; i >= 0; i--)
       {
           tz = (s32)svp + 1;
           ...
       }
       __asm__("" ::"r"(tz));

   Measured on the 352/5 body: **355 words / 7 aligned differences** ("cand A").
   All five L1 rows CLOSE.  Its `-dL' dump is the proof the route is sound:

       Loop from 30 to 889: 308 real insns.
       Insn  43: regno 144 (life  1)  not desirable
       Insn 976: regno 107 (life 32)  halved -> moved to 992   <- tz
       Insn 980: regno 128 (life 31)  halved -> NOT DESIRABLE  <- -0xA0 STAYS
       Insn 982: regno 132 (life 31)  halved -> not desirable  <- 0x10 stays

   i.e. insn_count 308 -> 616 at `tz' -> **1232** at the `-0xA0', against
   35*1*31 = 1085.  Exactly the predicted 4 x base > 1050.  The three extra
   words are NOT the asm, which emits nothing: they are `tz' ITSELF being
   hoisted out of the `while' (35*1*32 = 1120 >= 616, so it is desirable),
   living across five calls, finding no free callee-saved register and
   spilling --

       +  24   addiu t0,sp,25        (= (s32)&sv[0] + 1, hoisted before the loop)
       +  26   sw t0,152(sp)         (the spill)
       +  50   lw t0,152(sp)         (the reload at the asm's use)
       X 166/249  two derivative spill-slot rows at 0x98($sp)

   So THREE things are now measured facts rather than conjecture:
     1. an `__asm__("" ::"r"(x))' pure input IS a free RTL use -- it defeats
        cse1's dead-set deletion and costs zero instructions.  It is NOT the
        instruction-free register TIE (`__asm__("" : "=r"(x) : "0"(x))') this
        project uses to reach sched1: a tie is a second SET and would
        reintroduce loop.c:804's `n_times_set != 1' failure that kills route
        (c).  A pure input is a use and nothing else, so all four of route
        (d)'s conditions hold at once.
     2. the volatile flag is a red herring.  An extended asm with no outputs
        is implicitly volatile, so `volatile_refs_p' (rtlanal.c, ASM_OPERANDS
        + MEM_VOLATILE_P) returns 1 and `prescan_loop' sets
        `loop_has_volatile = 1' (loop.c:2308) -- but that variable is READ IN
        EXACTLY ONE PLACE in all of loop.c, line 6156, inside
        `check_dbra_loop' (the loop-REVERSAL test, which also requires
        `!loop_has_call' and so cannot fire on a `while' with five calls).
        It appears NOWHERE in `scan_loop''s movable machinery or in
        `move_movables'.  Verified by grep: the only hits are the declaration
        at :158, the comment at :2253, the reset at :2265, the set at :2308
        and the one read at :6156.  A volatile asm does not block hoisting.
        (A BASIC `__asm__("")' is ASM_INPUT, for which `volatile_refs_p'
        returns 0 -- but it has no operands and so cannot be a use at all.)
     3. **L1 WAS NOT UNREACHABLE.**  Visit 3's three-term arithmetic was
        right in every number and its term-3 route was right; only the claim
        "there is no free use" was wrong, and it was wrong because it looked
        for a use that COMPUTES.  The park said "do not spend a visit on L1
        without a new idea for (d)'s free use"; the asm pure-input was that
        idea, it closed all five rows on the first measurement, and once the
        mechanism was visible in the dump the free CARRIER (`svp') followed
        immediately.

   **AND THE CARRIER, NOT THE USE, WAS THE REAL PROBLEM.** The lesson for
   the next park of this shape: once you know you need one more `moved_once'
   movable before insn N, do not reach for a fresh local -- a fresh local
   must be kept alive and will usually be hoisted out of the outer loop and
   spill.  Look for a statement already sitting above the outer loop that
   you can write inside the inner loop instead.  Its outer hoist returns it
   to its own original position and the doubling is free.

   ===================================================================
   LADDER -- this visit.  Base is visit 3's 352/5 live body.
   ===================================================================

   | change                                                  |words|rows|
   | visit 3's body (re-measured from a pristine splice)      | 352 |  5 |
   | + `s32 tz = (s32)svp + 1' in the `for' + asm pure input  |     |    |
   |   after the `for'                                ("cand A")| 355 |  7 |
   |   (all 5 L1 rows closed; +3 words are tz's own spill)     |     |    |
   | + `svp = sv;' moved into the `for' body    ("THE LANDING")| 352 |  0 |

   Visit 3's ladder and sweep tables are NOT repeated; they were measured on
   bodies this one supersedes and the landing did not need any of them.
   Note for the record that visit 3's SWEEPS table showed all five sweeps
   empty on the 352/5 body, each reporting `base 5 rows, 352/352 words'.
   That was true and it was not the end: the residue was a LOOP-PASS BUDGET
   fact, and no sweep in the toolbox varies statement placement ACROSS a
   loop boundary -- `stmtsweep' moves a statement within its own block only.
   **When every sweep is empty on a word-exact body, the remaining variable
   is usually which LOOP a statement sits in, and that is not in any sweep's
   space.**

   ===================================================================
   INHERITED NOTES from agent-h202 -- structural, still load-bearing
   ===================================================================

     NO TWIN. dngtwin finds nothing at 0.70; xsibs lists this stub not at
     all. dngcallee.py gives func_s68_80024B20 and func_s36_80024798 at 5 of
     7 symbols; func_s36_80024798 (csrc/ovl_dng_s36.c) is the right SKELETON
     -- the chain walk off p - 8, the +0x8D0 prim cursor and the inlined
     addPrim come from it. func_800DBA90's record layout came from
     csrc/ovl_dungeon_800D50FC.c and from the landed func_b04_801743EC.

     WHAT IT DOES. A 23-segment semi-transparent beam, drawn once per node of
     the tag chain off p - 8. Per node: seed four SVECTORs as a 0x80-wide,
     0xB0-deep quad (vx +/-0x40, vy 0, vz 0x10 or -0xA0 by parity), rotate
     them in place through func_800DBA90 with the view's -0x80083160+0xC8 yaw
     and the node's first 8 bytes as the translation, RotTransPers all four
     while accumulating (z - 8) and tracking a packed min/max xy box, average
     the depth by 4, build a 23-entry symmetric half-width taper from the
     node's +0xE halfword, and if the averaged depth is under 0x1E0 emit 23
     POLY_FT4s whose grey ramps with the taper, whose u-span is i/23 of the
     texture width and whose x-span interpolates the box, inserting each on
     OT row `depth'.

     THE MIN/MAX BOX IS NOT A DVECTOR. The target keeps both halves of each
     corner in ONE REGISTER ($s2 = min, $s3 = max) and inserts the halves
     with `and'/`or'. A psyq DVECTOR (two shorts, align 2) is BLKmode here --
     layout_type refuses a non-BLK mode for a RECORD whose TYPE_ALIGN is
     under its size with STRICT_ALIGNMENT on -- so `DVECTOR mn' goes on the
     STACK. The same fact puts `xy' at a 4-byte slot: as a `DVECTOR' it is a
     BLKmode temp that assign_stack_temp rounds to BIGGEST_ALIGNMENT = 8, so
     the frame comes out 0xD8 instead of 0xC8. `s32 xy' read through
     `*(s16 *)&xy' lands at 0x88 with `w' at 0x8C, the target's frame exactly.

     FRAME, read off the listing and reproduced: 0x10 outgoing args, `u16
     tex[4]' at 0x10, `SVECTOR sv[4]' at 0x18, `u8 rec[0x20]' at 0x38,
     `u16 arr[0x18]' at 0x58, `s32 xy' at 0x88, `s32 w' at 0x8C (both
     address-taken via RotTransPers), THREE SPILL SLOTS at 0x90/0x94/0x98,
     and ten saves at 0xA0..0xC4.

     (1) AN 8-BYTE `memcpy' FROM A NAMED ARRAY COMES OUT ALIGNED.
     `memcpy(dst, D_b05_8017087C, 8)' emits `lw'/`sw', not the target's
     `lwl'/`lwr', while the SAME call at 0x20 bytes emits `lwl'/`lwr'.
     expr.c's `emit_block_move' takes the `move_by_pieces' path when
     `move_by_pieces_ninsns(size, align) < MOVE_RATIO', and that function
     RAISES align to MOVE_MAX. Routing the source through a `u8 *' LOCAL
     (`s = (u8 *)D_b05_8017087C; memcpy(tex, s, 8);') forces
     get_pointer_alignment to 1 and restores the unaligned pair.

     (2) THE `while' BODY MUST READ THE PARAMETER INTO ITS OWN CURSOR
     (`e = p'). Without it `p' stays in a callee-saved register: 341 / 237.

     (3) THE SVECTOR ARRAY IS REACHED THROUGH ONE POINTER LOCAL (`svp').
     Indexing the array directly makes two pseudos and two spill slots.
     **STILL TRUE, AND THE LANDING DOES NOT WEAKEN IT** -- `svp' is still
     the one pointer local and still the only way the array is reached; only
     the POSITION of its initialisation moved, into the seeding `for'.

     (4) THE mn/mx SEEDING IS AFTER func_800DBA90(rec). $s2/$s3 are
     callee-saved so the `andi' halves hoist across the call on their own;
     seeding before the call puts all six words before it.

     (5) THE +0x25 V GATE IS ASSIGN-THEN-OVERWRITE, not if/else. The
     target's `addiu $a0, $v1, 0x2' sits in the `bnez' DELAY SLOT.

   ===================================================================
   THE THIRTEEN EARLIER CHANGES -- IN THE BODY, DO NOT "SIMPLIFY" THEM
   ===================================================================
   (A) hold `*(u8 *)&tex[3]' in a local and compare it UNSIGNED
       (`sltiu'), 3 rows.  THE HOLDER IS A FRESH `u8 tv', not `ux'.
   (B) `k' must NOT be updated by the second division: write
       `t->u2 = t->u3 = k + (s16)tex[2] / 0x17;' and leave `k' dead.
       2 words -- a `sll 16'/`sra 16' pair otherwise.
   (C) `s32 z;' declared ABOVE `SVECTOR *svp;' -- the spill-slot order is
       the declaration order (reload1's alter_reg walks pseudos in regno
       order; expand_decl fixes a local's regno by where it is declared).
       6 rows.
   (D) NO `do { } while (0)' around the `addPrim' -- the device OVERSHOOTS
       the `z'/`z*4' priority window.  Removing it was 30 rows.
   (E) `s16 j', not `s32 j' -- 51 rows.
   (F) `t->v0 = t->v2 = 0;' AFTER `t->u2 = t->u3 = ...', not before.
       2 rows AND it is what puts the two `sb $zero' at words 226/227.
       The zero store's position is separately pinned: put it before
       `t->u2 = t->u3 = ...' and sched drops the two `sb $zero' into the
       FIRST division's mult gap at 214/215 instead of the second's
       (measured, 4 rows).
   (G) `m = t->v0 + 2;' BELOW `t->v3 = tv;' -- the store above the read
       un-folds `t->v0'.  13 rows, and it only holds with the fresh `tv'
       holding the allocation in place.
       THE FOLD'S MECHANISM, named in `note_mem_written' (cse.c): for a
       store to a MEM whose address VARIES (every `t->x' here),
           if (! (... && GET_MODE (written) != QImode && ...))
             writes_ptr->all = 1;
       so ANY BYTE STORE THROUGH A POINTER sets `all' and
       `invalidate_memory' wipes every `in_memory' entry -- not just an
       overlapping one.  It is the QImode escape hatch that does it, and it
       is why `t->v3 = tv' kills the cached `(mem:QI t+13) == 0'.  The fold
       is therefore free to block: no local, no second read, no word.
       `t->u0 = t->u1 = k;' moved below the zero store to invalidate
       instead costs a word (353/44).
   (H) widths: `u16 ux', `u16 uy', `s16 k' -- 11 rows (widthsweep).
   (I) no `j' temp in the taper loop: `arr[0xB-i] = arr[0xB+i] =
       (s16)arr[0xC-i] >> 1;' -- 5 rows (expand_assignment expands the
       LVALUE address first, so `0xB' is materialised before `0xC').
   (J) `(arr[i] - abs(0xB-i)) * 2' hoisted into a FRESH `na' -- 10 rows,
       and the cut point and the holder both matter.
   (K) `(e[0x18] << 2) + 0x5C' split into a FRESH `nb' -- 4 rows; `fold'
       reassociates `q + (X + 0x5C)' and only a separate statement stops it.
       (J) and (K) are a PAIR: each is wrong alone in the other's absence.
   (L) a FRESH `u8 tv' for the tex[3] byte, and an `if (t)' DUPLICATED ARM
       around that read.  The fresh local is what fixes the register pair --
       `tv' takes $v0 and the `t->v0' read takes $v1 -- and the arm is
       devsweep's, worth 2 rows.  The arm is SAFE: both arms are identical,
       so the program does not depend on the condition, and `t' is assigned
       UNCONDITIONALLY ten statements above it on every path.
   (M) the gate's compare hoisted into its OWN STATEMENT, in a FRESH `tc'.
       Which holder is worth 26 rows: `tc', `j', `k', `uy' and `ux' all
       measure 5 (identical streams), while `ax' 12, `nb' 18, `q' 25,
       `na' 28, `ay' 31, and `span' 9.  `tc' is in the body because it is a
       fresh name that overloads nothing.

   DECLARATIONS
   void func_800DBA90(u8 *);
   extern const u8 D_b05_8017087C[];
   END DECLARATIONS
*/
s32 func_b05_80174228(u8 *p, UnkVec *vv)
{
    Unk80083160 *g;
    u16 tex[4];
    SVECTOR sv[4];
    u8 rec[0x20];
    u16 arr[0x18];
    s32 xy;
    s32 w;
    POLY_FT4 *t;
    UnkNode *n;
    s32 z;
    SVECTOR *svp;
    u8 *e;
    u8 *s;
    s32 mn;
    s32 mx;
    s32 i;
    s16 j;
    s16 k;
    s32 m;
    s32 ax;
    u16 ux;
    s32 ay;
    u16 uy;
    u8 tv;
    s32 tc;
    s32 span;
    s32 q;
    s32 na;
    s32 nb;

    s = (u8 *)D_b05_8017087C;
    memcpy(tex, s, 8);
    g = &D_80083160;
    z = 0;
    while (1)
    {
        e = p;
        w = 0x40;
        for (i = 3; i >= 0; i--)
        {
            svp = sv;
            svp[i].vx = w;
            if (i < 2)
            {
                svp[i].vx = -w;
            }
            svp[i].vy = 0;
            if ((i & 1) != 0)
            {
                svp[i].vz = -0xA0;
            }
            else
            {
                svp[i].vz = 0x10;
            }
        }
        *(s16 *)(rec + 0x8) = *(s16 *)(rec + 0xA) = 0;
        *(u8 **)rec = (u8 *)svp;
        *(u8 **)(rec + 0x4) = (u8 *)svp;
        *(s16 *)(rec + 0xC) = -*(u16 *)((u8 *)g + 0xC8);
        memcpy(rec + 0x10, e, 8);
        *(s16 *)(rec + 0x18) = 4;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
        mn &= 0xFFFF;
        mn |= 0x75300000;
        mn &= 0xFFFF0000;
        mn |= 0x7530;
        mx &= 0xFFFF;
        mx |= 0x8AD00000;
        mx &= 0xFFFF0000;
        mx |= 0x8AD0;
        for (i = 3; i >= 0; i--)
        {
            z += RotTransPers(&svp[i], &xy, (long *)&w, (long *)&w) - 8;
            ax = *(s16 *)&xy;
            ux = *(u16 *)&xy;
            if ((s16)mx < ax)
            {
                mx &= 0xFFFF0000;
                mx = ux | mx;
            }
            else if (ax < (s16)mn)
            {
                mn &= 0xFFFF0000;
                mn = ux | mn;
            }
            ay = *(s16 *)((u8 *)&xy + 0x2);
            uy = *(u16 *)((u8 *)&xy + 0x2);
            if ((mx >> 16) < ay)
            {
                mx &= 0xFFFF;
                mx |= uy << 16;
            }
            else if (ay < (mn >> 16))
            {
                mn &= 0xFFFF;
                mn |= uy << 16;
            }
        }
        z >>= 2;
        arr[0xB] = *(u16 *)(e + 0xE);
        for (i = 1; i < 0xC; i++)
        {
            arr[0xB - i] = arr[0xB + i] = (s16)arr[0xC - i] >> 1;
        }
        if ((u32)z < 0x1E0)
        {
            for (i = 0; i < 0x17; i++)
            {
                t = (POLY_FT4 *)*(u32 *)(g->unk_00 + 0x8D0);
                *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x28;
                na = (*(s16 *)&arr[i] - __builtin_abs(0xB - i)) * 2;
                nb = (*(s16 *)(e + 0x18) << 2) + 0x5C;
                w = na + nb;
                if (w < 0)
                {
                    w = 0;
                }
                t->r0 = t->g0 = t->b0 = *(u8 *)&w;
                SetPolyFT4(t);
                SetSemiTrans((u8 *)t, 1);
                t->tpage = GetTPage(2, 1, 0x340, 0x100);
                k = i * (s16)tex[2] / 0x17;
                t->u0 = t->u1 = k;
                t->u2 = t->u3 = k + (s16)tex[2] / 0x17;
                t->v0 = t->v2 = 0;
                if (t)
                {
                    tv = *(u8 *)&tex[3];
                }
                else
                {
                    tv = *(u8 *)&tex[3];
                }
                t->v3 = tv;
                tc = (u32)tv < 2;
                m = t->v0 + 2;
                if (!tc)
                {
                    m = t->v0 + t->v3;
                }
                t->v1 = t->v3 = m;
                span = (s16)mx - (s16)mn;
                q = span * i / 0x17;
                w = q;
                if (i < 0xB)
                {
                    w = q + *(s16 *)(e + 0xA);
                    if ((span >> 1) < w)
                    {
                        w = span >> 1;
                    }
                }
                else if (i >= 0xC)
                {
                    w = q - *(s16 *)(e + 0xA);
                    if (w < (span >> 1))
                    {
                        w = span >> 1;
                    }
                }
                j = w + mn;
                t->x0 = t->x1 = j;
                j += span / 0x17;
                t->x2 = t->x3 = j;
                t->y0 = t->y2 = arr[i] + (mn >> 16);
                t->y1 = t->y3 = arr[i] + (mx >> 16);
                addPrim((u32 *)(g->unk_00 + 0xB0) + z, t);
            }
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
