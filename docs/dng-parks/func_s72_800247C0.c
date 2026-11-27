/* PARK: func_s72_800247C0, ovl_dng_s72. agent h178 (batch 35), REWORKED by
   agent-h295 on 2026-11-26.

   BEST: 202 words / 4 ALIGNED DIFFERENCES with the body below.
   h178's own body re-measured 202/7 against today's unit, so this is -3.
   ovlverify on the same body: 202/202, 24 differing (masked).
   dngfam: 1 member, 202 words, so nothing replicates off it.

   WHAT IT DOES.  The 0x27 flash's own driver.  Poke D_8002992E, draw three
   `(rand() & 0x3F) - 0x20' offsets, copy the owning node's vector into the
   caller's, decay the owning slot's +0x1C and +0x1E scales by 0x50 with a
   0x800 floor, and -- while the payload's +0x28 fuse is 0xB or more -- spawn
   FOUR 0x212 sparks driven by func_s72_800246B0, each at the caller's point
   plus the offsets (0x10 lower in z), each with the offsets negated and
   scaled by 0x200 as its velocity, each with one of three colour bytes set to
   0x10 on a func_s72_8002458C(3) draw, 0x7DCF at +0x12 and 0x100 raised in
   +0x14, registered with func_8003DB94 against D_800DE870.  Then decrement
   the fuse and, at zero, restore it, publish the owning node in
   D_80083460 +0x10 if that slot is empty, hand the payload to
   func_800A48F0(..., 0x18, 0x14), clear its +0x28, write -1 at +0x64 and
   D_800E3D7C at +0x60, and retire the actor.

   RETRACTED, AND THE PROOF THAT REPLACES IT
   -----------------------------------------
   h178 closed with: "No reordering of source statements moves an insn the
   compiler emits as part of a call's argument setup, because the scheduler
   fixes it relative to its own call ... the next agent should read sched.c's
   treatment of CALL_INSN operand setup instead of permuting statements."

   THAT IS WRONG, and h178's own table is what disproves it: with no device
   the same `addiu $a0, $zero, 0x3' hoists 23 rows, to the `lw $s1' load-delay
   slot.  It is an ordinary insn and sched2 moves it freely.  What pinned it
   beside the call was H178'S OWN DEVICE.

   THE MECHANISM.  sched.c's `sched_analyze_insn' ends with

       if (loop_notes)
         {
           for (i = 0; i < max_reg; i++)
             { anti-dep on every reg_last_uses[i]; dep on every
               reg_last_sets[i]; }
           reg_pending_sets_all = 1;
           flush_pending_lists (insn, 0);
         }

   so a NOTE_INSN_LOOP_BEG or NOTE_INSN_LOOP_END sitting inside a basic block
   makes the insn it attaches to depend on EVERY preceding insn, and
   `reg_pending_sets_all' makes every following insn depend on IT.  A
   `do { } while (0)' is therefore a TOTAL, TWO-SIDED SCHEDULING BARRIER at
   each of its ends, and the barrier lands on the first insn AFTER each note.

   h178's device wrapped the call, so its LOOP_BEG note attached to
   `(set (reg:SI 4 a0) (const_int 3))' itself.  Read straight off the sched2
   dump of that body, insn 301 is that set and its LOG_LINKS hold 43 entries --
   every insn in the block -- including REG_DEP_ANTI on both 0x1000 stores.
   The device was the residue.

   WHAT THE SWEEP HELD CONSTANT.  h178's 17-row table varies which STATEMENTS
   a device wraps and in what order they are written.  Every row of it wraps a
   real statement, and 14 of the 17 wrap the call or something adjacent to it.
   Two axes never varied:
     * AN EMPTY `do { } while (0);' as a PURE BARRIER with no statement
       attached.  devsweep.py does not generate one either -- its two forms
       are `do { stmt } while (0)' and the duplicated `if (v)' arms -- so no
       tool had ever placed a bare barrier in this body.
     * WHICH SIDE OF THE CALL THE TWO 0x1000 STORES SIT ON, as a pair.  The
       32-minute permuter run moved the +0x1C store to AFTER the call for one
       aligned row, and that one row is what forced 0x1000 into a
       CALLEE-SAVED register.  The target keeps both stores before the call,
       holds 0x1000 in $v0, and spends the jal's delay slot on
       `sh $v0, 0x1C($s1)'.  THE PERMUTER'S WIN WAS THE RESIDUE.

   WHICH WORDS MOVED WITH WHICH CHANGE (all at 202/202, aligndiff rows):

   | change                                                        | rows |
   | h178's body as committed (1E, dev(call), 1C)                  |   7  |
   | + 0x1C store moved back BEFORE the call (1C, 1E, call+dev)    |   7  |
   | + both stores before the call, device still on the call       |   8  |
   | + device REMOVED from the call, no device at all              |  10  |
   |   (201 words: `li a0,3' fills the `lw $s1' load-delay slot)   |      |
   | + empty barrier after the dz velocity store                   |   4  |
   | = do { s = (u8 *)n->unk_0C; } while (0)  -- BYTE-IDENTICAL    |   4  |

   Moving the 0x1C store back before the call removed three register rows:
   rows 119/120/123 went from `li s0,4096' / `sh s0,30(s1)' / `sh s0,28(s1)'
   to the target's `addiu $v0,$zero,0x1000' / `sh $v0,0x1E($s1)' /
   `sh $v0,0x1C($s1)'.  Relocating the barrier from the call to the second
   `s = n->unk_0C' read moved `li a0,3' out of the jal's delay slot and let
   `sh $v0,0x1C($s1)' take it, which is 2 more rows.

   BARRIER POSITION, swept at EVERY statement in the spawn block (27
   positions, empty `do { } while (0);'), words/rows:
     after the +0x14 flag store            202 /  4
     after the first vector store          202 /  6
     after the second vector store         202 /  6
     after the dy velocity store           202 /  6
     after the dz velocity store           202 /  4   <- the body below
     after the second s = n->unk_0C        202 /  4
     after the 0x1E store                  202 /  6
     after the 0x1C store                  202 /  6
     anywhere at or before the 0x10 store  201 / 10..18
     after the call or later               198-202 / 10..47
   The three 4-row positions differ in WHERE `li a0,3' lands: 97 (barrier
   before the first vector store), 119 and 120.  The target has it at 99.

   THE REMAINING 4 ROWS, AND WHY A BARRIER CANNOT CLOSE THEM

       built                       target
    96 lw   $v1, 0x8($s2)          lw    $a0, 0x8($s2)
    98 sh   $v0, 0x2($v1)          sh    $v0, 0x2($a0)
    99 --                          addiu $a0, $zero, 0x3
   120 li   $a0, 3                 --

   Two register rows and two position rows, and they are ONE fault.  In the
   target the first vector store's base pseudo holds $a0; `li $a0,3' then has
   an output dependence on it and CANNOT be scheduled above row 99, which is
   exactly where it sits -- and the `lw $s1' load-delay nop at row 88 survives
   without any device at all.  So the target needs no device here: the whole
   202nd word and the whole position are side effects of that one register.

   A loop-note barrier cannot reproduce it.  The barrier always lands on the
   first insn after its note, so `li a0,3' can be forced to just before the
   first vector store's group (row 97) or to just after it (row 101), never to
   row 99 -- row 99 IS `li a0,3', and a barrier on that insn pins it to its
   source position next to the call, which is h178's 7-row state.

   WHAT IS NOT ESTABLISHED.  I have NOT established the pass that gives the
   target's base pseudo $a0.  MIPS REG_ALLOC_ORDER is $v0, $v1, $a0, ..., and
   $v1 is free at rows 96-98 in both (its last use is row 93), so $v1 must be
   unavailable in the target for a reason I did not find.  I did not read the
   .lreg/.greg dumps for this body; that is the next step, and the question is
   narrow: WHY DOES THE FIRST VECTOR STORE'S BASE PSEUDO NOT GET $v1?
   Note the second and third vector stores DO get $v1 in the target, so it is
   specific to the first.  ASSUMPTION, not measured: the three base pseudos
   may be spilled and re-loaded by reload rather than allocated, in which case
   the question is reload's spill-register scan and not local-alloc's.

   MEASURED INERT ON THIS BODY (all byte-identical to the body below):
     * array-ref vs cast-deref spelling -- 10 spellings across the +0x10
       store, the +0x14 flag store, all three vector stores' LHS, all three
       RHS, the two 0x1000 stores and the three velocity stores.  So
       MEM_IN_STRUCT_P reaches NOTHING in this body, which is worth knowing
       because fact (3) below is a MEM_IN_STRUCT_P fact and still holds.
     * the +0x10 store and the +0x14 flag store in either order.
     * `do { stmt } while (0)' vs an empty `do { } while (0);' immediately
       before the same statement, at the dz-velocity and 0x1E positions.

   STILL TRUE, MEASURED BY h178 AND NOT RE-SWEPT BY ME (do not undo):
   (1) THE PROLOGUE NODE AND SLOT MUST BE THE SAME LOCALS THE LOOP USES --
   separate prologue locals put them in $a1/$a2 and cost 30 aligned rows.
   (2) THE TAIL RE-READS `*(UnkNode **)(p + 0x20)' INTO THE SAME `n'; inline
   at the func_800A48F0 argument it is 2 rows.
   (3) `*(s16 *)(g + 0x64) = -1' MUST BE AN ARRAY REF, `((s16 *)g)[0x32]',
   for the `lw %lo(D_800E3D7C)' hoist -- the same MEM_IN_STRUCT_P hoist that
   landed func_s72_80024BA0, func_s72_800246B0 and func_s72_80024398.
   (4) D_80083460 NEEDS A POINTER LOCAL (`w').
   AND THE THREE WIDTHS: dx, dy, dz are `u16'; `i' and `k' are `s16'; the
   three parameters are the handler triple.

   GATE, 2026-11-26: ovlverify over all 20 bodies this unit already defines,
   named explicitly, run on committed csrc/ovl_dng_s72.c and on the working
   copy -- rows == names on both, the changed-row set is EMPTY, and all 20
   read 0 differing.  relocheck NOT RUN (it needs a build).

DECLARATIONS
void func_s72_800247C0(u8 *p, UnkVec *v, u8 *c);
void func_s72_800246B0(u8 *p, UnkVec *b, u8 *r);
s32 func_s72_8002458C(s32 n);
UnkNode *func_8003FC64(s32);
extern u8 D_80045340[];
void func_8003DB94(void *, void *, s32);
extern u8 D_800DE870[];
extern s16 D_8002992E;
s16 func_800A48F0(s8 *, s8, s8);
extern u8 *D_800E3D7C;
END DECLARATIONS

   `func_8004491C', `D_80083460', `D_800814A0', `rand' and `UnkNode' all come
   from include/structs.h and common.h and need nothing.

   THE DEVICE BELOW is a `do { } while (0)' round the second
   `s = (u8 *)n->unk_0C;' read.  Its only job is the loop-note barrier: it
   stops `li a0,3' from reaching the `lw $s1' load-delay slot, which is the
   202nd word.  It is NOT what the author wrote -- see WHAT IS NOT
   ESTABLISHED -- and it should come out the moment the $a0 question is
   answered.
*/
void func_s72_800247C0(u8 *p, UnkVec *v, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *g;
    u8 *s;
    u8 *q;
    u8 *w;
    u16 dx;
    u16 dy;
    u16 dz;
    s16 i;
    s16 k;

    D_8002992E = 1;
    dx = (rand() & 0x3F) - 0x20;
    dy = (rand() & 0x3F) - 0x20;
    dz = (rand() & 0x3F) - 0x20;
    n = *(UnkNode **)(p + 0x20);
    m = n->unk_08;
    s = (u8 *)n->unk_0C;
    g = (u8 *)n + 0x20;
    v->unk_00 = m->unk_00;
    v->unk_04 = m->unk_04;
    v->unk_08 = m->unk_08;
    if (*(u16 *)(s + 0x1C) > 0x800)
    {
        *(s16 *)(s + 0x1C) -= 0x50;
        if (*(u16 *)(s + 0x1C) < 0x800)
        {
            *(s16 *)(s + 0x1C) = 0x800;
        }
    }
    if (*(u16 *)(s + 0x1E) > 0x800)
    {
        *(s16 *)(s + 0x1E) -= 0x50;
        if (*(u16 *)(s + 0x1E) < 0x800)
        {
            *(s16 *)(s + 0x1E) = 0x800;
        }
    }
    if (*(s16 *)(p + 0x28) >= 0xB)
    {
        for (i = 0; i < 4; i++)
        {
            n = func_8003FC64(0x212);
            if (n != NULL)
            {
                q = (u8 *)n + 0x20;
                *(s16 *)(q + 0x28) = 0x14;
                n->unk_10 = (u32)func_s72_800246B0;
                func_8004491C(n, (u32)D_80045340);
                s = (u8 *)n->unk_0C;
                *(s16 *)(s + 0x10) = 0x20;
                *(u16 *)(s + 0x14) |= 0xC;
                *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)v + 0x2) + dx;
                *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)v + 0x6) + dy;
                *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)((u8 *)v + 0xA) + dz - 0x10;
                *(s32 *)(q + 0x88) = -((s16)dx * 0x200);
                *(s32 *)(q + 0x8C) = -((s16)dy * 0x200);
                *(s32 *)(q + 0x90) = -((s16)dz * 0x200);
                do
                {
                    s = (u8 *)n->unk_0C;
                } while (0);
                *(s16 *)(s + 0x1E) = 0x1000;
                *(s16 *)(s + 0x1C) = 0x1000;
                k = func_s72_8002458C(3);
                *(s8 *)(s + 0xE) = 0;
                *(s8 *)(s + 0xD) = 0;
                *(s8 *)(s + 0xC) = 0;
                if (k == 0)
                {
                    *(s8 *)(s + 0xC) = 0x10;
                }
                if (k == 1)
                {
                    *(s8 *)(s + 0xD) = 0x10;
                }
                if (k == 2)
                {
                    *(s8 *)(s + 0xE) = 0x10;
                }
                *(s16 *)(s + 0x12) = 0x7DCF;
                *(u16 *)(s + 0x14) |= 0x100;
                func_8003DB94(s, D_800DE870, 0);
            }
        }
    }
    *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) - 1;
    if (*(s16 *)(p + 0x28) <= 0)
    {
        *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) + 1;
        w = (u8 *)&D_80083460;
        if (*(u32 *)(w + 0x10) == 0)
        {
            *(u32 *)(w + 0x10) = *(u32 *)(p + 0x20);
        }
        n = *(UnkNode **)(p + 0x20);
        func_800A48F0((s8 *)((u8 *)n + 0x20), 0x18, 0x14);
        g[0x28] = 0;
        ((s16 *)g)[0x32] = -1;
        *(u32 *)(g + 0x60) = (u32)D_800E3D7C;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}
