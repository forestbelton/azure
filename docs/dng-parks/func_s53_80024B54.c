/* PARK: func_s53_80024B54, csrc/ovl_dng_s53.c, agent-h322, 2026-11-27.
   Previous park: agent-h194, 2026-11-25, at 507 built / 506 target, 65 rows.

   DISPATCHER'S ANSWER on the prototype h322 flagged as mine: IT IS NOT THE
   FAULT, and the partition is what settles it. h322 wrote that
   `func_s53_80024494''s third parameter type is my call and that "if it is
   wrong, s53's last 5 rows are a prototype fault, not a scheduling one.
   Untested." Right to flag it; here is the answer, 2026-11-27.

   1. It is DEFINED IN THIS UNIT at csrc/ovl_dng_s53.c:219 as
      `void func_s53_80024494(u8 *p, u8 *q, u32 r)', ABOVE this body in source
      order, so the caller sees the definition as its declaration -- and that
      definition is a landed body measuring 0 differing in h322's own gate
      (8 names, 7 of them at 0, this park the only non-zero). parksplice
      dropping the park's own declaration in favour of it is therefore correct.
   2. **The residue's partition is `3r 0i 0o 2p` -- ZERO immediate and ZERO
      opcode rows.** A wrong parameter signedness changes how the CALLER
      extends a narrower argument: it adds or removes an `andi' / `sll'+`sra',
      which shows up as an OPCODE row (a different mnemonic at the same index)
      or as a length fault. Neither exists here, and the body is at the exact
      word count. So no extension instruction differs anywhere in this body and
      the third parameter's type CANNOT be the cause of the five rows.

   The residue stands as h322 described it: two transpositions with the same
   word multiset, which is a scheduling shape. Do not spend a cell on the
   prototype. (And h322's own LUID argument for it is marked as inference, not
   measurement -- sched1 was not re-dumped for that block after the final
   change, so that is the thing to measure, with a -da probe.)

   TARGET 506 words.  NOW 506 BUILT, 5 ALIGNED DIFFERENCES (aligndiff.py):
   3 register-only, 2 position, 0 opcode, 0 immediate.  1 member, 506 words
   (dngfam.py), no replication value beyond its own body.  dngfam.py --landed
   on 2026-11-27: one family left in the whole set and it is
   func_s20_80026010, not this.

   THE LENGTH FAULT IS CLOSED and it was agent-h194's SITE B, correctly
   located: the surplus word was the nop at word 54 where the target has
   `addiu $a0, $zero, 0x4'.  h194's chain was right too -- sched1 places the
   argument setup late, so local-alloc is free to give the high(D_800814A8)
   pseudo $a0, and sched2 then cannot hoist `$a0 = 4' past it.  What h194
   could not find, and said so, was the spelling; it also said "I did NOT
   read the .sched dump, and that is the one thing that would settle it".
   That was exactly right.  I read it.

   PROGRESS, every figure from aligndiff.py.  The first four steps were
   measured on the full unit; from the 55-row base onward on a onefunc.py
   standalone probe, first confirmed to agree with the full unit (506/55
   both ways).  The final body is re-confirmed in the full unit at 506/5.

       previous park, as inherited                507 w /  65 rows
       + case 1's p+0xE store split into a load
         ABOVE the p+0xA bump and a store below,
         through a fresh `s32 t'                  506 w /  55
       + case 3's teardown (w - 0x14) pointer
         carried in `m'                           506 w /  23
       + `s16 ang' instead of `s32 ang'           506 w /   8
       + case 0's D_800814A8 pointer hoisted into
         a fresh `u8 *h0' before the two p stores 506 w /   5

   ================================================================
   HOW THE WORD WAS REMOVED -- READ sched.py, NOT THE SCORE
   ================================================================

   `sched.py --sched1' on this body prints, for case 1's block (insns 76..123):

       ready list at T-4: 113 (6) 116 (1), now 113 116
       ready list at T-5: 116 (1), now 116
       launching 111 before 116 with no stalls at T-6

   and `--insn 116' gives `(set (reg:SI 4 a0) (const_int 4))'.

   THE MECHANISM, and it generalises: every other insn in that block prints
   `(7f000001)' in the ready list and insn 116 prints `(1)'.  That marker is
   adjust_priority's boost, which is gated on the destination being a PSEUDO
   set once.  An argument setup writes a HARD register, so it NEVER gets the
   boost, sits at priority 1, and loses every contest -- it is picked only
   when nothing else is ready, i.e. it lands in whatever hole the schedule
   happens to leave.  Stores do not get the boost either, for the same
   reason: no REG destination.

   So the question is not "how do I move `$a0 = 4'", it is "where is the hole".
   The scheduler runs backward, so a pick at T-n is emitted (n-th from the
   END): insn 116 picked at T-5 is emitted 14th of this block's 17 insns,
   which is the slot just before the jal, and that is exactly where this
   build puts `li $a0, 4'.  The target's hole is instead the 1-cycle stall at
   T-12 -- the load-delay slot after `lbu $v0, 0x8($s2)', emitted 9th -- and
   the trace prints that stall explicitly:
   `launching 94 before 96 with 1 stalls at T-12'.  Same insn, same priority
   of 1, different hole.

   WHAT MADE THE HOLE MOVE.  Reading the dep lists, the target emits insn 111
   (`lhu $v1, 0x2A($v1)') BEFORE insn 108 (`sh $v0, 0xA($s2)'), and this
   build cannot, because insn 111's dep list contains 108 -- a load after a
   store on a base the compiler cannot disambiguate, so RTL order forces
   store-before-load.  The target therefore has the 0x2A LOAD above the p+0xA
   bump while the 0xE STORE stays below it.  In C that is one statement split
   in two across the statement between them:

       h2 = (u8 *)D_800814A8;
       t = *(u16 *)(h2 + 0x2A);
       *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
       *(s16 *)(p + 0xE) = t;

   This costs NO words -- the temp is a register -- and it moved the whole
   length fault.  h194's sweep could not reach it because that sweep held
   each STATEMENT ATOMIC: it ran "case 1's five statements, all 60 orders",
   and the answer is not an order of five statements, it is six statements.

   THE SAME DEVICE CLOSED TWO MORE SITES, which is why it is in
   docs/matching-levers.md rather than only here.  Case 0's remaining rows
   went the same way -- the D_800814A8 pointer LOAD had to rise above the
   `p + 0x10' and `p + 0xA' stores while its own `sw $zero, 0xF4' stayed
   below them, which is a `u8 *h0' assigned first (506 w / 5 rows from 8).
   And on the sibling park func_s36_8002401C the velocity divide's surplus
   nop went the same way.

   ================================================================
   RETRACTED, AND THE PROOF IS LEFT STANDING
   ================================================================

   h194's SITE D claim is FALSE: "THIS ONE IS A KNOCK-ON OF SITE B, PROVEN:
   any variant that builds 506 words makes every one of these rows disappear
   (measured on two separate 506-word variants)."  My first 506-word variant
   kept all 34 of SITE D's rows -- the body read 506 w / 55 rows with case 1
   exact and case 3 untouched.  So SITE D is its own fault, not a knock-on.
   h194's two witnesses were presumably variants that broke case 1 internally
   (it records that the twelve 506-word orders "all break case 1 internally"),
   which would move case 3's allocation for a different reason.  The
   observation that a 506-word build changes those rows is real; the
   inference that fixing the length fixes them is not.

   SITE D's real cause, and it is measured: case 3's `m' is allocno 87 in
   .greg, the FIRST entry in `;; 16 regs to allocate', conflicting only with
   pseudo 80 (`p'), and `.greg' prints NO preferences line for it.  So
   global_alloc's find_reg takes the first non-conflicting register in
   reg_alloc_order and that is $a0, where the target has $a2.  Reading
   global.c: find_reg's pass 0 computes
   `used = used1 | ~regs_used_so_far | regs_someone_prefers[allocno]', and
   `regs_someone_prefers' is the union of the hard_reg_full_preferences of
   every LOWER-PRIORITY CONFLICTING allocno.  `m' conflicts with only one
   allocno, `p', and `p' crosses calls -- so prune_preferences ORs
   call_used_reg_set into the mask it subtracts and strips $a0 from `p's
   preferences entirely.  That is why `.greg' shows `p' with no preferences
   line at all, and why nothing holds $a0 back.  For the target's $a2 the
   allocno needs a real CONFLICT, and the fix supplies one: carrying case 3's
   teardown `*(u8 **)(w - 0x14)' in `m' extends `m' into the block that holds
   the two colour constants, which local-alloc has ALREADY placed in $a0 and
   $a1 before global_alloc runs.  A pseudo local-alloc has placed counts as a
   hard register, so `m' is pushed to $a2.  23 rows from 55.

   h194 recorded that whole area as "NOT MEASURABLE. All of these are 507 w /
   65 or 67", including "a separate `w2'/`m2' for the teardown".  That was
   true on the 507-word base.  It is a re-price, not a contradiction.

   ================================================================
   THE RESIDUE: ONE FAULT, 5 ROWS, words 26..29
   ================================================================

       built    26 lui $v0, %hi(D_800814A8)   target  26 lui $a2, %hi(D_800DE5DC)
                27 lui $a2, %hi(D_800DE5DC)           27 lui $v1, %hi(D_800814A8)
                28 lw  $v1, %lo(...)($v0)             28 lhu $v0, 0xA($s2)
                29 lhu $v0, 0xA($s2)                  29 lw  $v1, %lo(...)($v1)

   Nine words, same multiset, two transpositions: the two `lui's are swapped,
   and the `lhu' and the `lw' are swapped.  Words 30..38 and everything after
   are EXACT.  Note the target materialises high(D_800814A8) INTO $v1 and
   then loads over it in place; this build uses $v0 for the high and $v1 for
   the loaded value.

   Both transpositions point the same way under the settled LUID rule (higher
   LUID is picked first and emitted LAST, so among simultaneously-ready
   boosted insns the emitted order is ASCENDING LUID): the target needs
   high(D_800DE5DC) to have a LOWER LUID than high(D_800814A8), i.e. the
   call's third argument must be materialised EARLIER IN RTL than the
   D_800814A8 pointer load.  Putting it in a local does exactly that and
   costs 2 words, because the copy into $a2 is not deleted -- measured three
   ways, all 508 w.  I did not find a spelling that reorders them for free.

   WHAT THIS SWEEP HELD CONSTANT:

     -- the third argument stays written at the call site as
        `(u32)D_800DE5DC'.  Every variant that names it in a local is 508 w.
     -- `func_s53_80024494's prototype is NOT touched.  It is a LANDED
        sibling in this unit and parksplice drops the park's own declaration
        of it, so its third parameter's type comes from the landed
        definition.  If that type is wrong, this fault is a prototype fault
        and not a scheduling one -- I did not test that, and it is the
        dispatcher's call, not mine.  FLAGGING IT LOUDLY.
     -- the p+0xA bump in case 0 stays one statement.  Splitting it the way
        case 1's p+0xE store was split -- which is the obvious next guess and
        was my own first one -- is 506 w / 7 rows through `t' and 9 through a
        statement reorder, i.e. WORSE.  The device does not apply here.
     -- h0's declaration POSITION is flat: first in the block, last in the
        block, and between g2 and ang all read 506 w / 5 rows.

   MEASURED AND REJECTED on the 5-row base, all 506 words unless noted:
       h0 first, two p stores after (kept)          506 w /   5
       `h2' reused instead of a fresh `h0'          506 w /   5   equal
       `h' reused (case 1's local)                  506 w /  12
       `n' reused, so the pointer is an s32         507 w /  13
       h0 after the p+0x10 store                    506 w /   6
       h0 after both p stores                       506 w /   8
       D_800814A8 statement first, no local         506 w /  18
       `((s32 *)h0)[0x3D] = 0' array ref            506 w /   5   flat
       `&D_800DE5DC[0]' at the call site            506 w /   5   flat
       h0 declared last among the locals            506 w /   5   flat
       the two p stores swapped                     506 w /   5   flat
       `g2 = D_800DE5DC' local, three positions     508 w /  13..15
       p+0xA bump split through `t'                 506 w /   7
       p+0xA bump split through `k'                 506 w /   5   flat
   Singles priced flat at 5 in six cells, so I priced the pairs that the
   mechanism predicts (the bump split crossed with each h0 position); none
   beat 5.

   And for the case-1 temp, on the 65-row base, which is where the local's
   IDENTITY turned out to matter more than its existence:
       fresh `s32 t'                                506 w /  55  KEPT
       `k' reused                                   506 w /  57
       `i' reused                                   506 w /  63
       `n' reused                                   507 w /  64
   so a FRESH local beat every reuse here by 2 to 9 rows -- the opposite of
   the recorded "merging a read into an EXISTING local beats naming it in a
   new one", and worth knowing that the rule has both signs.

   And for `ang', on the 23-row base:
       `s16 ang'                                    506 w /   8  KEPT
       `u16 ang'                                    506 w /   8  equal
       `s32 ang', as inherited                      506 w /  23
       `i = rand(); ang = i % 0x1000'               506 w /  27
       `k = rand(); ang = k % 0x1000'               506 w /  25
       `ang = rand(); ang %= 0x1000'                506 w /  29
       `n = rand() % 0x1000; ang = n'               507 w /  34
       the modulo moved below one or two of the
         b->unk_* stores                            504 w /  31..39

   WHY `s16 ang' IS 15 ROWS, and it is a mechanism, not a coincidence.  The
   target computes `sra $v0 / sll $v0 / subu $s7' -- the signed-modulo
   expansion with ONE temp in $v0 and `ang' ($s7) written once.  This build
   wrote `sra $s7 / sll $v1 / subu $s7': the QUOTIENT lands in `ang's own
   pseudo, which therefore has TWO sets, loses adjust_priority's boost, and
   is emitted EARLY instead of late.  expmed.c's expand_divmod says exactly
   when that happens:

       if (target && GET_MODE (target) == compute_mode)
         tquotient = target;
       else
         tquotient = gen_reg_rtx (compute_mode);

   `compute_mode' is SImode, and store_expr passes the lhs's rtl as `target'.
   A `s32 ang' matches the mode and donates its pseudo to the quotient; a
   NARROWER `ang' does not match, so the quotient gets a fresh pseudo, keeps
   its single set, keeps the boost, and is emitted where the target has it.
   This is a load-bearing WIDTH on a LOCAL, not on a shared struct field, so
   it is mine -- but flagging it because it is the kind of change that reads
   as cosmetic.  `ang' is passed to func_s53_800249E4's `s16 d' parameter and
   added to 0x555 and 0xAAA, which the target renders as
   `addiu $a3, $s7, 0xAAA / sll 16 / sra 16', so a 16-bit `ang' is consistent
   with the listing and not merely cheaper.

   ================================================================
   JUMP TABLE -- A ZERO WOULD NOT HAVE BEEN PROOF, SO I COMPILED IT
   ================================================================

   This body OWNS jtbl_s53_80024008: 5 words, 5 cases, no pad, bound 5,
   minval 0, arms 0..4 (jtcheck agrees: 1 table, 0 where the dispatch bound
   disagrees with the label count).  ovlverify cannot see arm order at all,
   so per the brief I settled it by STANDALONE COMPILE
   (`tools/cdkgcc -O2 -G0 ... -S -o out.s <unit>') and read the emitted
   .rdata table's labels in EMITTED-ADDRESS order:

       emitted   $L37  $L38  $L42  $L56  $L70
                 at ascending addresses in that order
       target    .Ls53_80024BBC  .Ls53_80024BF0  .Ls53_80024C7C
                 .Ls53_800250E8  .Ls53_800252C0
                 0x80024BBC < 0x80024BF0 < 0x80024C7C
                 < 0x800250E8 < 0x800252C0

   Both sequences are strictly ascending, so entry k is case k for k = 0..4
   and the arm order in this body is CORRECT.  Case 0 still falls through
   into case 1 and case 3's retire tail is still cross-joined with case 4's,
   as h194 recorded.

   ================================================================

   UNIT GATE, run on scratch/azure-dng/agent-h405/ovl_dng_s53.c: 8 definitions
   and 0 stubs, func_s53_80024B54 IS in the named set, names 8 == rows 8,
   seven matches of `\b0 differing' for the seven siblings, my body 506/506.
   Every sibling is byte-identical to the same measurement on committed
   csrc/ovl_dng_s53.c -- the changed-row set is empty.  `make' was never run
   and the permuter was never run (h194 never ran it either).

   ASSUMPTIONS, MARKED AS SUCH.  The adjust_priority reading is measured: the
   `(7f000001)' marker is in sched.py's own output and it partitions exactly
   into pseudo-destination-set-once against hard-register and store
   destinations, across two blocks of this body and one of s36's.  The
   expand_divmod quotation is from expmed.c in scratch/gcc-src/cdk-gcc-b18
   and it PREDICTED the `s16 ang' result before I measured it.  The find_reg
   and prune_preferences quotations are from global.c in the same tree.  What
   I have NOT established is the pass that decides the two `lui's order in
   words 26..27: I read it through the settled LUID tie-break, but I did not
   dump sched1 for case 0's block after the final change, so the LUID
   argument for the remaining 5 rows is INFERENCE, not measurement.

DECLARATIONS
UnkNode *func_8003FD64(s32, void *);
extern u8 D_80083498[];
void func_s53_800240F0(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_8004491C(UnkNode *, u32);
extern u8 D_80045340[];
u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
extern u32 D_800814A8;
extern u8 D_80082E80[];
extern s16 D_80083228;
extern u8 *D_800E3D18;
s32 func_800644B8(s32);
extern u32 D_800814A0;
UnkNode *func_8003FC64(s32);
void func_s53_80024918(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s53_80024700(u8 *p);
void func_s53_8002455C(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern u8 D_800DE938[];
void func_8003DB94(void *, void *, s32);
s32 func_80064584(s32);
void func_800478B8(u8 *);
extern u8 D_800DE5DC[];
s32 func_80053EF0(s32);
void func_800A56E0(s32);
s32 func_800A05A4(u8 *, s32, s32, s16, s32);
extern u8 D_8006CCD8[];
extern u8 D_8006CCE8[];
s16 func_800BCAD0(u8 *);
s16 func_800A45D8(u16, u16, s32);
extern u16 D_80082E94;
void func_8009CE1C(u8 *, s16, s16, s16, s16, u32, s16);
void func_s53_80024B54(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_s53_8002401C(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, s16 *out);
void func_s53_80024494(u8 *p, u8 *q, u32 r);
void func_s53_800249E4(u8 *a, UnkVec *b, UnkVec *c, s16 d, MATRIX m, SVECTOR r);
END DECLARATIONS
   D_80083460 is `extern Unk80083462 D_80083460;' in include/structs.h and is
   reached as `(u8 *)&D_80083460' the way csrc/ovl_dng_b08.c spells it;
   D_80083780 and D_800814A8 are already in include/structs.h too.
   parksplice now drops 23 of the declarations above as already present in
   the unit, which is expected -- six siblings landed since h194 wrote them. */
void func_s53_80024B54(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    UnkVec loc;
    SVECTOR rot;
    MATRIX mtx;
    s16 out[4];
    UnkVec *q;
    u8 *r;
    u8 *w;
    u8 *m;
    u8 *g;
    u8 *h;
    u8 *h2;
    u8 *g2;
    u8 *h0;
    s16 ang;
    s32 n;
    s32 k;
    s32 i;
    s32 t;

    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        h0 = (u8 *)D_800814A8;
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s32 *)(h0 + 0xF4) = 0;
        func_s53_80024494(*(u8 **)p - 0x20, *(u8 **)(p + 0x4), (u32)D_800DE5DC);
        /* fallthrough */
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        h = (u8 *)D_800814A8;
        *(s16 *)(p + 0x18) = 0xA;
        *(s16 *)(h + 0xA6) = *(u16 *)(h + 0xA6) - 1;
        h[0xA8] = p[0x8];
        h2 = (u8 *)D_800814A8;
        t = *(u16 *)(h2 + 0x2A);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0xE) = t;
        if (func_80053EF0(4) != 2)
        {
            func_800A56E0(0x300);
        }
        else
        {
            func_800A56E0(0x4300);
        }
        break;
    case 2:
        *(s16 *)(p + 0x18) = *(u16 *)(p + 0x18) - 1;
        if (*(s16 *)(p + 0x18) > 0)
        {
            break;
        }
        ang = rand() % 0x1000;
        b->unk_00 = ((s32 *)D_80083780)[0];
        b->unk_04 = ((s32 *)D_80083780)[1];
        b->unk_08 = (*(s16 *)(D_800814A8 + 0x88) - 0x50) << 16;
        r = D_80082E80;
        i = ((D_80083228 + *(s16 *)(D_800814A8 + 0x2A) + 0x100) >> 9) & 7;
        if (func_8003DE58(((u8 **)D_800E3D18)[i], (UnkSlot *)r, out, 0) != 0)
        {
            b->unk_00 += out[0] << 16;
            b->unk_04 += out[1] << 16;
            b->unk_08 += out[2] << 16;
        }
        n = func_800A05A4((u8 *)D_800814A8, r[0x24], r[0x25], *(s16 *)(D_800814A8 + 0x2A), 8);
        *(s32 *)(p + 0x14) = n;
        if (n != 0)
        {
            q = *(UnkVec **)((u8 *)n - 0x18);
        }
        else
        {
            q = &loc;
            *(s16 *)((u8 *)q + 0x2) = (r[0x24] * 0x40) + 0x20;
            *(s16 *)((u8 *)q + 0x6) = (r[0x25] * 0x40) + 0x20;
            for (k = 0; k < 8; k++)
            {
                *(s16 *)((u8 *)q + 0x2) =
                    *(u16 *)((u8 *)q + 0x2) + (((s16 *)D_8006CCD8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x40);
                *(s16 *)((u8 *)q + 0x6) =
                    *(u16 *)((u8 *)q + 0x6) + (((s16 *)D_8006CCE8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x40);
                *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                *(s16 *)((u8 *)q + 0xA) = func_800BCAD0((u8 *)q);
                if (*(s16 *)((u8 *)q + 0xA) > 0x200)
                {
                    *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                }
                if (func_800A45D8(*(u16 *)((u8 *)q + 0x2), *(u16 *)((u8 *)q + 0x6),
                                  *(s16 *)((u8 *)q + 0xA)) != 0)
                {
                    *(s16 *)((u8 *)q + 0x2) =
                        *(u16 *)((u8 *)q + 0x2) - (((s16 *)D_8006CCD8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x20);
                    *(s16 *)((u8 *)q + 0x6) =
                        *(u16 *)((u8 *)q + 0x6) - (((s16 *)D_8006CCE8)[(*(u16 *)(D_800814A8 + 0x2A) >> 9) & 7] * 0x20);
                    *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                    *(s16 *)((u8 *)q + 0xA) = func_800BCAD0((u8 *)q);
                    if (*(s16 *)((u8 *)q + 0xA) > 0x200)
                    {
                        *(s16 *)((u8 *)q + 0xA) = *(u16 *)(D_800814A8 + 0x88);
                    }
                    break;
                }
            }
        }
        func_s53_8002401C(*(s16 *)((u8 *)b + 0x2), *(s16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA),
                          *(s16 *)((u8 *)q + 0x2), *(s16 *)((u8 *)q + 0x6),
                          *(s16 *)((u8 *)q + 0xA), (s16 *)&rot);
        RotMatrix(&rot, &mtx);
        func_s53_800249E4(p, b, q, ang, mtx, rot);
        func_s53_800249E4(p, b, q, ang + 0x555, mtx, rot);
        func_s53_800249E4(p, b, q, ang + 0xAAA, mtx, rot);
        *(s16 *)(p + 0x18) = 0x18;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        break;
    case 3:
        if (*(u8 **)(p + 0x14) != NULL)
        {
            *(u32 *)(*(u8 **)(p + 0x14) + 0x1C) |= 0x10000000;
            m = *(u8 **)(*(u8 **)(p + 0x14) - 0x14);
            if (*(s16 *)(p + 0x18) >= 0xC)
            {
                m[0xC] += 8;
                m[0xD] -= 8;
                m[0xE] -= 8;
                if (m[0xC] > 0xE0)
                {
                    m[0xC] = 0xE0;
                }
                if (m[0xD] < 0x20)
                {
                    m[0xD] = 0x20;
                }
                if (m[0xE] < 0x20)
                {
                    m[0xE] = 0x20;
                }
            }
            else
            {
                m[0xC] -= 8;
                m[0xD] += 8;
                m[0xE] += 8;
                if (m[0xC] < 0x80)
                {
                    m[0xC] = 0x80;
                }
                if (m[0xD] > 0x80)
                {
                    m[0xD] = 0x80;
                }
                if (m[0xE] > 0x80)
                {
                    m[0xE] = 0x80;
                }
            }
        }
        if ((D_80082E94 & 0x8000) == 0)
        {
            *(s16 *)(p + 0x18) = *(u16 *)(p + 0x18) - 1;
            if (*(s16 *)(p + 0x18) >= 0)
            {
                break;
            }
        }
        if (*(s32 *)(p + 0x14) != 0)
        {
            func_8009CE1C(*(u8 **)(p + 0x14), 0xA, p[0x9], 9,
                          (*(u16 *)(p + 0xE) << 9) + 0x800, (u32) * (u8 **)p, 1);
            w = *(u8 **)(p + 0x14);
            *(u32 *)(w + 0x1C) &= 0xEFFFFFFF;
            m = *(u8 **)(w - 0x14);
            *(u32 *)(m + 0xC) = 0x808080;
        }
        if (*(s16 *)(p + 0x1A) != 0)
        {
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            break;
        }
        g = (u8 *)&D_80083460;
        *(u16 *)(g + 0xA) -= 1;
        *(u32 *)(g + 0xC) = 0;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        return;
    case 4:
        if (*(s16 *)(p + 0x1A) != 0)
        {
            break;
        }
        g2 = (u8 *)&D_80083460;
        *(u16 *)(g2 + 0xA) -= 1;
        *(u32 *)(g2 + 0xC) = 0;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        return;
    }
    *(s16 *)(p + 0x1A) = 0;
}
