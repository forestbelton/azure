/* PARK: func_s72_800247C0, ovl_dng_s72.  agent h178 (batch 35), REWORKED by
   agent-h295 and again by agent-h300, both 2026-11-26.

   BEST: 202 words / **2 ALIGNED DIFFERENCES**, `ovlverify' 2 differing
   (masked), with the body below.  h295's body was 202/4 and h178's 202/7.
   **THE DEVICE IS GONE** -- there is no `do { } while (0)' in this body at
   all, which is what h295's header asked for.
   dngfam: 1 member, 202 words, so nothing replicates off it.

   WHAT IT DOES.  The 0x27 flash's own driver.  Poke D_8002992E, draw three
   `(rand() & 0x3F) - 0x20' offsets, copy the owning node's vector into the
   caller's, decay the owning slot's +0x1C and +0x1E scales by 0x50 with a
   0x800 floor, and -- while the payload's +0x28 fuse is 0xB or more --
   spawn FOUR 0x212 sparks driven by func_s72_800246B0, each at the caller's
   point plus the offsets (0x10 lower in z), each with the offsets negated
   and scaled by 0x200 as its velocity, each with one of three colour bytes
   set to 0x10 on a func_s72_8002458C(3) draw, 0x7DCF at +0x12 and 0x100
   raised in +0x14, registered with func_8003DB94 against D_800DE870.  Then
   decrement the fuse and, at zero, restore it, publish the owning node in
   D_80083460 +0x10 if that slot is empty, hand the payload to
   func_800A48F0(..., 0x18, 0x14), clear its +0x28, write -1 at +0x64 and
   D_800E3D7C at +0x60, and retire the actor.

   ===================================================================
   agent-h300, 2026-11-26.  THE PASS IS NAMED, THE DEVICE IS OUT, AND THE
   REMAINING FAULT IS ONE INSN'S SLOT.

   THE ONE CHANGE, AND THE WORDS IT MOVED
   --------------------------------------
       u8 *b1;                                   // new local
       ...
       s = (u8 *)n->unk_0C;
       b1 = (u8 *)n->unk_08;                     // NEW: own statement,
                                                 // BEFORE the two $s1 stores
       *(s16 *)(s + 0x10) = 0x20;
       *(u16 *)(s + 0x14) |= 0xC;
       *(s16 *)(b1 + 0x2) = *(u16 *)((u8 *)v + 0x2) + dx;
   -- and the `do { s = (u8 *)n->unk_0C; } while (0);' device DELETED.

   That took 202/4 to 202/2 and closed BOTH of h295's register rows and
   BOTH of its position rows:
     word  96  `lw v1,8(s2)'  -> the target's `lw $a0, 0x8($s2)'
     word  98  `sh v0,2(v1)'  -> the target's `sh $v0, 0x2($a0)'
     word  99  `addiu $a0, $zero, 0x3' now PRESENT, as the target has it
     word 120  the stray `li a0,3' GONE
   h295's reading of the mechanism is confirmed exactly: once the first
   vector store's base holds $a0, the `li a0,3' for func_s72_8002458C has
   an OUTPUT dependence on it, cannot be scheduled above word 98, and --
   being a high-priority insn that with no device at all hoists 23 rows --
   is then taken at the first legal slot, 99.  **THE DEVICE EXISTED ONLY TO
   SUBSTITUTE FOR THAT REGISTER** and must come out with it; keeping both
   puts `li a0,3' back at 120.

   THE PASS, NOW ESTABLISHED (h295 marked this NOT ESTABLISHED and guessed
   reload)
   ---------------------------------------------------------------------
   Read off the `-da' dumps of this body:
     * in `.lreg' the three base pseudos are STILL PSEUDOS -- `(reg:SI
       148)', `(reg:SI 151)', `(reg:SI 154)', each reported "used 4 times
       across 6 insns in block 9".  Local-alloc does not touch them.
     * in `.greg' all three read `(reg:SI 3 v1)'.
   So they are assigned by **GLOBAL-ALLOC, `find_reg' in global.c** --
   neither local-alloc's scan nor reload's spill scan.  h295's ASSUMPTION
   that they "may be spilled and re-loaded by reload" is DISPROVED for the
   base pseudos.  Reload IS present in that window, but for something else:
   `dx' is spilled, and `.greg' carries reload's own insn

       (insn 536 (set (reg:HI 7 a3) (mem:HI (plus (reg:SI 29 sp) 24))))

   which is word 95's `lhu $a3, 0x18($sp)' -- and the target has exactly the
   same spill in the same register, so that part is already right.

   WHY $v1 AND NOT $a0, precisely.  `find_reg' runs two passes:

       COPY_HARD_REG_SET (used, used1);
       IOR_COMPL_HARD_REG_SET (used, regs_used_so_far);
       IOR_HARD_REG_SET (used, regs_someone_prefers[allocno]);

   and with no REG_ALLOC_ORDER on MIPS the inner scan is `for (i = 0; i <
   FIRST_PSEUDO_REGISTER; i++)`, so it takes the LOWEST free number.
   `regs_used_so_far' does NOT discriminate here: global.c:352 seeds it with
   every `call_used_regs[i]' ("as if they were already used since there is
   no cost in using them"), and $v1 and $a0 are both call-used.  So the only
   two things that can deny $v1 to that allocno are
   `hard_reg_conflicts[allocno]' and `regs_someone_prefers[allocno]' (built
   by `prune_preferences' from the full preferences of LOWER-priority
   CONFLICTING allocnos).

   THE CONFLICT ROUTE IS WHAT THE BODY BELOW USES, AND IT IS NOT WHAT THE
   TARGET DID
   ----------------------------------------------------------------------
   Giving the base its own local ahead of the two `$s1' stores makes its
   live range span the `li v0,0x20' value ($v0) and the `0x14 |= 0xC' value
   ($v1), so both are in `hard_reg_conflicts' and `find_reg' falls through
   to $a0.  That is the 202/2 body.  The residue it leaves is this, and
   nothing else:

       built                       target
    88 lw   $a0, 0x8($s2)          nop
    96 nop                         lw   $a0, 0x8($s2)

   i.e. ONE insn's slot: freed of the memory dependence on the two `$s1'
   stores, the base load is ready at word 88 and fills the `lw $s1, 0xC($s2)'
   load-delay nop.  That nop is a nop in the target.

   AND THE TARGET CANNOT HAVE REACHED $a0 BY A CONFLICT.  In the target the
   base load sits at word 96, i.e. AFTER `sh $v1, 0x14($s1)' at 93 -- which
   is a memory dependence the baseline's own `.sched' dump shows (insn 226's
   LOG_LINKS are `(insn_list 217 (insn_list 223 ...))', the +0x10 and +0x14
   stores).  A pseudo born at 96 cannot conflict with a value that died at
   93.  So in the target `$v1 in regs_someone_prefers[base#1]': a
   lower-priority allocno that conflicts with it prefers $v1.  **THAT
   PREFERENCE'S ORIGIN IS NOT ESTABLISHED.**  The allocnos that conflict
   with base#1 are the `lhu 0x2($s4)' value and the sum, both in $v0, plus
   the spilled `dx' in $a3 and the callee-saved longs; the sum DIES IN A
   MEMORY STORE and so inherits nothing through `expand_preferences'
   (which merges only into a register destination), and the `lhu' value
   inherits only from the sum.  The next step is a `prune_preferences' /
   `hard_reg_full_preferences' trace, not another statement sweep.

   WHAT MY OWN SWEEP HELD CONSTANT
   -------------------------------
   I varied WHERE the base's local is assigned and WHETHER the device is
   present.  I did NOT vary: the three velocity stores, the colour-byte
   block, the two 0x1000 stores' side of the call (h295 priced that), the
   prologue, or the tail.  Measured (all 202 words unless stated):

   | change                                                        | rows |
   | h295's body (device at the dz-velocity store)                 |   4  |
   | b1 assigned before the two $s1 stores, device REMOVED         |   2  | <-
   | b1 assigned before the two $s1 stores, device KEPT            |  ~4  |
   |   (`li a0,3' goes back to 120 -- the device defeats the point) |      |
   | b1 assigned BETWEEN the 0x10 and the 0x14 store, no device     |   8  |
   |   (b1 is allocated before the `0x14' value and takes $v1       |      |
   |    itself; the ori/sh pair then lands in $v0)                  |      |
   | b1 REUSING loop 1's `p'-equivalent... n/a in this body         |      |
   | `0x14 |= 0xC' SPLIT read/write around the first vector store   |   4  |
   |   with a new `u16 f14' local and no device: base#1 DOES get    |      |
   |   $a0 and `li a0,3' does land at 99, but the ori/sh pair sinks |      |
   |   to 96/99 because its LUIDs are now high and nothing depends  |      |
   |   on it, so sched2 will not lift it back to 92/93             |      |
   | `0x14 |= 0xC' moved AFTER the first vector store, no device    |  10  |

   THE LAST TWO ROWS ARE A NEW AXIS h295's TABLE DID NOT HAVE: its "MEASURED
   INERT" list covers "the +0x10 store and the +0x14 flag store in either
   order" but never the +0x14 store against the FIRST VECTOR STORE.  It is
   not inert in either direction: the +0x14 read/modify/write must complete
   BEFORE the first vector store in the source.

   STILL TRUE FROM h295 (do not undo, not re-swept by me)
   ------------------------------------------------------
   * h178's "no reordering of source statements moves an insn the compiler
     emits as part of a call's argument setup" is RETRACTED and the proof
     stands: with no device the same `addiu $a0,$zero,0x3' hoists 23 rows to
     the `lw $s1' load-delay slot, so it is an ordinary insn.
   * a `do { } while (0)' is a TOTAL TWO-SIDED SCHEDULING BARRIER, because
     `sched_analyze_insn' ends with a `loop_notes' block that anti-depends
     the note's insn on every `reg_last_uses[i]' and depends it on every
     `reg_last_sets[i]', then sets `reg_pending_sets_all' and flushes.  The
     barrier lands on the first insn AFTER each note, which is why h178's
     device -- wrapped round the call -- pinned `(set (reg:SI 4 a0)
     (const_int 3))' itself with 43 LOG_LINKS.
   * both 0x1000 stores stay BEFORE the call; the permuter's one-row win
     from moving the +0x1C store after it was itself the residue.
   * BARRIER POSITION was swept at all 27 statement positions in the spawn
     block; the two best (after the +0x14 flag store, after the dz velocity
     store) straddle the target by one insn each and none reaches row 99.
     That sweep is now moot -- the barrier was never the lever -- but do not
     redo it.
   * MEM_IN_STRUCT_P reaches NOTHING in this body: 10 array-ref vs
     cast-deref spellings across the +0x10 store, the +0x14 flag store, all
     three vector stores' LHS and RHS, the two 0x1000 stores and the three
     velocity stores are byte-identical.

   STILL TRUE FROM h178 (measured by h178, not re-swept)
   -----------------------------------------------------
   (1) THE PROLOGUE NODE AND SLOT MUST BE THE SAME LOCALS THE LOOP USES --
   separate prologue locals put them in $a1/$a2 and cost 30 aligned rows.
   NOTE that `b1' is NOT a counter-example: it is a NEW local used only by
   the first vector store, and the prologue's `m' is untouched.
   (2) THE TAIL RE-READS `*(UnkNode **)(p + 0x20)' INTO THE SAME `n'; inline
   at the func_800A48F0 argument it is 2 rows.
   (3) `*(s16 *)(g + 0x64) = -1' MUST BE AN ARRAY REF, `((s16 *)g)[0x32]',
   for the `lw %lo(D_800E3D7C)' hoist -- the same MEM_IN_STRUCT_P hoist that
   landed func_s72_80024BA0, func_s72_800246B0 and func_s72_80024398.
   (4) D_80083460 NEEDS A POINTER LOCAL (`w').
   AND THE THREE WIDTHS: dx, dy, dz are `u16'; `i' and `k' are `s16'; the
   three parameters are the handler triple.

   GATE, agent-h300, 2026-11-26: `ovlverify' over all 21 bodies this unit
   defines once the park is spliced, named explicitly, asserted that
   func_s72_800247C0 is in the named set (21 names, 21 rows) -- 20 at
   `0 differing' and only this body at 2.  The same 20 names on committed
   csrc/ovl_dng_s72.c are also all `0 differing', so the changed-row set is
   empty.  relocheck NOT RUN (it needs a build).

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
*/
void func_s72_800247C0(u8 *p, UnkVec *v, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    u8 *g;
    u8 *s;
    u8 *q;
    u8 *w;
    u8 *b1;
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
                b1 = (u8 *)n->unk_08;
                *(s16 *)(s + 0x10) = 0x20;
                *(u16 *)(s + 0x14) |= 0xC;
                *(s16 *)(b1 + 0x2) = *(u16 *)((u8 *)v + 0x2) + dx;
                *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)v + 0x6) + dy;
                *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)((u8 *)v + 0xA) + dz - 0x10;
                *(s32 *)(q + 0x88) = -((s16)dx * 0x200);
                *(s32 *)(q + 0x8C) = -((s16)dy * 0x200);
                *(s32 *)(q + 0x90) = -((s16)dz * 0x200);
                s = (u8 *)n->unk_0C;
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
