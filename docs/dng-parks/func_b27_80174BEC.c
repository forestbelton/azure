/* func_b27_80174BEC -- PARK.  WORD-EXACT 2026-11-30: 484/484 words, 30
   aligned differences (was 479/484, 105).  The five missing words were ONE
   decision: see "THE FIVE WORDS" below.  Residue now 29 register / 5
   immediate / 12 position rows.  Live body below is the word-exact one.

   WHAT IT IS.  The spawner for the two mover steps this agent landed in the
   same unit.  A four-state machine on p[0x9B] (a balanced compare tree over
   {0,1,2,3}; the unit owns no jump table and jtcheck agrees).  State 0 zeroes
   the UnkVec deltas, clears c + 0x14 0x6000 and FALLS THROUGH into state 1.
   State 1, gated on p + 0x96 being 0 or 7, runs two spawn loops: five 0x112
   nodes whose step is func_b27_80171040 and four 0x212 nodes whose step is
   func_b27_8017142C, each node getting a two-axis rand jitter, a table term
   out of a 0x20-byte stack copy of this unit's const D_b27_80170854, and a
   negative rand spin.  State 2 re-dresses off D_b27_801753BC.  State 3 is the
   post-decrement countdown that installs func_b27_80171E20 at p + 0x8C.

   THE STRUCTURE IS SETTLED AND IS NOT WHERE THE RESIDUE IS.  All four states,
   both loops, every call, every constant and both struct copies are read off
   the listing and agree; `relcand' is ok on the candidate (data symbols and
   call targets both audited).  The residue is FOUR allocation/placement faults
   and five missing words, listed below with what was measured.

   DONOR.  The in-unit landed func_b27_801737C8 (426 words, same file) is the
   idiom donor -- its `jx = (rand() & 0x3F) - 0x20;' pair, its
   `*(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;' read-modify-write
   spelling, its `UnkDngB27Name12' struct-copy idiom and its `>> 7 & 0x1C'
   table index all carried verbatim and none of them is in the residue.

   THE FIVE WORDS -- ONE DECISION, AND THE 105 NEVER EXISTED AS 105 FAULTS.
   Closing the length gap took the residue from 105 rows to 65 in one change,
   exactly as the batch brief predicted: aligndiff attributes a length gap, so
   the old partition (63 register rows) was an artefact.  The old FAULT 1
   (`d' reloads) and FAULT 2 (wrong loop invariant in sp + 0x38 / sp + 0x3C)
   were ONE fault, and FAULTS 3 and 4 (jx/jy and w/r exchanges) both fell to
   later changes.  Nothing in the old fault list survives.

   THE CAUSE.  `loop.c:1730' moves an invariant out of a loop only when
   `threshold * savings * m->lifetime >= insn_count', with
   `threshold = (loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)' = 29 here,
   and it processes movables in INSN ORDER with `threshold -= 3' after each
   successful move (`loop.c:1818').  The first spawn loop has two candidate
   invariants:

     * `c + 0x30', the bound of the inner 0x30-byte struct-copy loop,
       at the FIRST movable position (life 5, savings 1): 29*1*5 = 145;
     * `&tbl' = `$fp + 0x18', the table row base, LATER in the loop.

   With the park's original spelling the body read `insn_count = 142' and
   `c + 0x30' passed at 145 >= 142 BY THREE, was hoisted into the preheader
   and spilled to sp + 0x38; `&tbl' was then tested at threshold 26, failed,
   stayed in the loop, and `combine' folded `$fp + 0x18' into the table load's
   displacement (`addu $v0, $sp, $v0' / `lh $v0, 0x18($v0)').  The target has
   it the other way round.  Three consequences, all five missing words:

     * the second loop gets no preheader hoist at all (-2 words: the target's
       `addiu $t1, $sp, 0x18' / `sw $t1, 0x3C($sp)');
     * `c + 0x30' is reloaded (`lw' + `nop') instead of recomputed (+1 word);
     * and -- this is the one the park had as a separate fault -- with only
       ONE spilled pseudo in the block, reload INHERITS `d' across both table
       reads instead of reloading it, so the target's second
       `lw $t1, 0x74($sp)' + `nop' is absent in each loop (-4 words).

   TWO CHANGES FIX ALL FIVE, and neither is a spelling of the `d' reload:

   1. THE SECOND TABLE HALFWORD MUST BE REACHED THROUGH A STRUCT FIELD, NOT
      BY `+ 0x2' IN THE POINTER ARITHMETIC.  `tbl.b + idx + 0x2' and
      `((u16 *)(tbl.b + idx))[1]' both let `fold' reassociate the constants to
      `(tbl.b + 2) + idx', so expand emits `reg = $fp + 26' -- a SECOND base
      pseudo, distinct from the first read's `$fp + 24'.  Two pseudos, each
      `life 1, savings 1', and 29*1*1 = 29 < 142 so NEITHER is a movable.
      Reading the row as a struct

          typedef struct UnkDngB27Pair4 { s16 x; u16 y; } UnkDngB27Pair4;
          ((UnkDngB27Pair4 *)(tbl.b + idx))->x   -- lh  0x0(base)
          ((UnkDngB27Pair4 *)(tbl.b + idx))->y   -- lhu 0x2(base)

      puts the 2 in a COMPONENT_REF offset, which fold cannot pull into the
      pointer sum, so both reads share ONE `$fp + 24' pseudo: cse unifies it,
      it becomes `life 13, savings 1' and it is a movable.  The field widths
      also carry the target's `lh' / `lhu' split for free.
   2. THE FIRST LOOP NEEDS FOUR MORE REAL INSNS AT LOOP TIME so that
      `c + 0x30' fails its own test.  145 >= 142 is a margin of three, so
      three cancelled `v++; v--;' pairs inside the loop (free: combine folds
      the two addiu, and the word count is unchanged at every setting measured)
      raise `insn_count' to 146+, `c + 0x30' reads `not desirable', threshold
      stays 29 and `&tbl' is moved instead.  Measured: 142 (no pairs, c+0x30
      moved), 145 (2 pairs, STILL moved -- the test is `>='), 149 (3 pairs,
      not moved).  The pairs are needed only for the count: 141 combinations
      of 3 and 4 names over {n,r,e,mv,w,jx,jy,i} ALL measure 484 words, and
      every one of the nine positions tried inside the loop measures the same
      row count, so this is a pure `insn_count' device and not a reference-count
      one.  `i' in the set is 107/112 rows and `w' with no `r' is 65; any 3 of
      {n,r,e,mv,jx,jy} is the minimum.  `n,e,mv' is what the body carries.
      refsweep found the same lever independently (65 -> 60 on `r++/--').

   WHAT CLOSED THE REST, 65 -> 30, in three changes.

   3. `ax' AND `ay' LOCALS FOR THE TWO FIXED-POINT TERMS, 60 -> 46, and this
      is what fixed the park's FAULT 3 (jx/jy holding each other's register,
      24 rows, which the park had recorded as "ALLOCATION PRIORITY IS RULED
      OUT" after all three declaration permutations measured identically).
      They are not ruled out -- they were being asked of the wrong pseudos.
      Writing

          ax = jx << 12;  *(s32 *)(w + 0xA4) = ax;
          ay = jy << 12;  *(s32 *)(w + 0xA8) = ay;
          ax += <table x term>;  *(s32 *)(w + 0xA4) = ax;
          ay += <table y term>;  *(s32 *)(w + 0xA8) = ay;

      gives each shifted value a named VAR_DECL with two sets per loop, so
      neither is a local-alloc candidate (`local-alloc.c:472') and the $s0/$s1
      exchange disappears in BOTH loops.  Priced from the 60-row body with
      everything else held: this spelling 46, `ax += ...' with a single shared
      `ax' 60, `ax = (jx << 12) + term' 60, `ax = jx << 12; ax += term' with
      the plain stores still written inline 60, two locals but only the sums
      named 68.
   4. THE SECOND LOOP NEEDS ITS OWN `w' AND `r', 46 -> 32.  The target puts
      `w' in $s3 and `r' in $s4 in the second loop and the other way round in
      the first, which one VAR_DECL each cannot do: `w' with two sets is a
      global allocno and gets ONE hard register for the whole function.  With
      `w2'/`r2' declared for the second loop each name has a single set, each
      is local to its own block, and the two loops are allocated
      independently.  Measured: `w2'+`r2' 32, `r2' alone 46, `w2' alone 44,
      splitting all nine names 56, splitting `ax'/`ay' too 68.  Declaration
      position of the new pair is free (32 either way).
   5. func_800C857C TAKES TWO ARGUMENTS, 32 -> 30, AND THE PARK'S OWN
      DECLARATION WAS WRONG.  It is LANDED in csrc/ovl_dungeon_800C2824.c:3600
      as `s32 func_800C857C(u8 *p, u8 *q)'.  The park declared it
      `void func_800C857C(u8 *)' and read the target's `lw $a1, 0x60($t1)' as
      "the `!= 0' test's own load ... not evidence of a second argument".  It
      is the second argument; passing it closes rows 398 and 400.  Three
      spellings all measure 30: `*(u32 *)(d + 0x60)' with a `u32' parameter,
      `*(u8 **)(d + 0x60)' with the landed signature (KEPT, because it is the
      landed signature), and the same through a local.

   THE REMAINING 30 ROWS -- THREE FAULTS, ALL SCHEDULING/ALLOCATION, AND THE
   WHOLE SOURCE AXIS FOR EACH ONE IS PRICED BELOW AT 484 WORDS.

   RESIDUE A -- 12 ROWS, THE SUM WANTS $v1 AND A COPY TO FILL THE LOAD DELAY.
   The target emits `addu $v1, $s1, $zero' in the `lh'/`lhu' load-delay slot
   and then `addu $v1, $v1, $v0'; the candidate adds in place (`addu $s1,
   $s1, $v0') and the slot takes a `nop', so the WORD COUNT IS EQUAL and only
   the register differs.  Rows 203/205/206, 215/217/219 and the same four in
   the second loop.  The copy cannot come from a C-level copy: `combine'
   folds any `bx = ax; bx += t;' into one add (confirmed in the `.combine'
   dump -- insn 372 is a single `addsi3_internal' with `ax' REG_DEAD), so the
   target's copy is created after combine, by a pass no source spelling
   reaches from here.  SIX spellings of the addition all measure 484/30:
   shared `bx' copy-then-`+=', `bx'/`by' copy-then-`+=', shared `bx = ax +
   term', `bx'/`by' sums, the sum written straight into the store with no
   local, and `bx = term; bx += ax'.  Declaring `bx' before `ax', at the top
   of the block, and a separate `bx2' for the second loop are each also 30.
   THE .greg READ IS DONE AND IT RULES OUT THE OBVIOUS CAUSE.  With the `bx'
   spelling, `bx' is allocno 95, it is FIRST in global-alloc's sort order
   (";; 24 regs to allocate: 95 125 86 ...") and its conflict set is
   ";; 95 conflicts: 80 81 82 83 85 88 89 90 94 95 96 183 272 29" -- hard
   register 29 ($sp) and nothing else.  IT DOES NOT CONFLICT WITH $v0 OR $v1
   (ax, allocno 93, does: "2 3 16 29"), yet `find_reg' gives it $s1.  So this
   is not a conflict and not a rank: it is a PREFERENCE.  `.greg' prints
   ";; 95 preferences: 17", so `bx' asks for $s1 and `find_reg' gives it the
   preferred register before it ever walks `reg_alloc_order'.  $s1 is ax's
   register, free because ax dies at the add.  THE PREFERENCE IS NOT THE
   COPY: `bx = ax + term', which has no copy insn at all, still prints
   ";; 95 preferences: 17" and still measures 484/30, so this is not
   `set_preference' on a `(set bx ax)' and removing the copy does not remove
   it.  Nothing prefers $v0 or $v1 in this function (the only preference
   lines are 86->5, 93->17, 94->16, 95->17, 311->5).
   NEXT AXIS, TESTABLE: find in `global.c' which call sets
   `hard_reg_preferences' for an allocno whose value comes from a dying
   allocno in a `plus', and whether anything in the source can change it.  An
   instruction-free `__asm__("")' barrier between `bx = ax;' and `bx += t;',
   which should have kept the copy out of combine's reach, is 484/30 both
   plain and `__volatile__' -- the copy is still folded, so that is not a
   route either.
   RESIDUE B -- 8 ROWS, THE `-0x14' STATEMENT'S TWO LEADING INSNS ARE
   SCHEDULED LATE.  Target order is `andi $v0, $v0, 0x1F' BEFORE the two
   `sll'/`sra' pairs and `lhu $v1, 0xA($s2)' interleaved between `sll $s0'
   and `sra $s0'; the candidate emits both `sll'/`sra' pairs, then `lhu',
   then `andi'.  Rows 184/188/189 and 317/321/322.  Measured and rejected:
   swapping the addends (`(rand() & 0x1F) + (s16)(load - 0x14)') is 34;
   hoisting the rand into a local `t' in the same statement is 32, and with
   `t' assigned two statements earlier 71; moving the whole statement is
   WORSE at every position -- before `jx =' 478 words/251 rows, before `jy ='
   478/251, before the mv+0x2 store 64, before the mv+0x6 store 66, before
   `ay =' 94, and before `ax =' is the current position (30).  stmtsweep
   agrees: "no safe move helps" over its 4 movable assignments.
   ALSO MEASURED FOR B: splitting the `ax'/`ay' computations from their plain
   stores and reordering the five statements, which is what the target's
   emitted order looks like (andi, sll/sra ax, sll ay, lhu, sra ay, addiu
   -0x14, addu, sh, sw ax, sw ay).  It does not reproduce it, and three of the
   five orderings LOSE ELEVEN WORDS by flipping the loop-invariant choice back
   (see THE FIVE WORDS): computations before the `-0x14' statement 495 words /
   198 rows, computations and stores both before it 495 / 200, `ax' alone
   before it 484 / 84.  Only the current order (`-0x14' statement first, then
   compute-and-store each) is 484 / 30.  SO THE `-0x14' STATEMENT MUST STAY
   WHERE IT IS: it is load-bearing for the word count, not just for these 8
   rows.
   RESIDUE C -- 6 ROWS, THE D_8017541C `%hi'/`%lo' PAIR AND THE THIRD
   ARGUMENT.  The target emits `addu $a2, $zero, $zero' early, then
   `lui $v0, %hi' / `lbu $a1, %lo($v0)' / `addiu $v0, $v0, %lo' / `jal' with
   `sw $v0, 0x2C($s3)' in the delay slot; the candidate emits the `addiu' and
   the `sw' first, the `lbu' last, and `move $a2, $zero' in the delay slot.
   Rows 132-137.  Measured: calling before the store is 485 words / 33 rows
   (a real regression, not a tie); `*D_8017541C' for `D_8017541C[0]' is 30.
   Both statements are already in the target's order.

   ALL FIVE SWEEPS WERE RUN ON THIS EXACT 30-ROW BODY AND ALL FIVE COME BACK
   EMPTY.  refsweep "no cancelled pair helps" (16 names, 2578 insertion
   points), devsweep "no wrapper helps" (117 statements, 16 names, 1989
   candidates per round), stmtsweep "no safe move helps" (4 movable
   assignments), widthsweep "no width change helps", partsweep "no partition
   helps" (it enumerates the jx/jy, w/w2 and r/r2 partitions correctly and
   keeps the split).  Each reported `base 30 rows, 484/484 words', so none of
   them is contaminated.  This is a body for the permuter.
   The earlier-body runs of refsweep and devsweep each found a lever this body
   already has in better form -- refsweep `r++/--' for 65 -> 60 (the
   insn_count device, item 2), devsweep two `if (jx)' duplicated arms for
   60 -> 46 (the jx/jy exchange, item 3).  DO NOT ADOPT THAT devsweep FIND:
   `jx' is not assigned on the path that reaches `n = func_8003FD64(0x112,
   D_80083498);' on the first iteration of either loop, so both of its arms
   read an uninitialised local -- it is the UB class the batch brief
   describes, and item 3 gets the same 46 rows legally.

   STILL TRUE FROM THE EARLIER VISITS, and not re-measured:
     * The -0x14 narrowing needs the NARROW cast, `(s16)(load - 0x14)'.  A
       cast round the subtraction alone (`(s32)(load - 0x14)') is 2 words
       long; see the five-spelling table kept below.
     * The 0x20-byte `D_b27_80170854' copy must be a BYTE-aligned struct
       (`UnkDngB27Name32 { u8 b[0x20]; }') for the `lwl'/`lwr' + `swl'/`swr'
       groups of 3, 3 and 2 words.
     * `tbl' MUST BE DECLARED LAST (out[3] at sp + 0x10, tbl at sp + 0x18);
       declaring it first was worth 32 rows.  The new `ax', `ay', `w2' and
       `r2' all take registers and the frame is still -0x68.
     * `*(s16 *)((u8 *)n + 0x20) = 0;' rather than `*(s16 *)w = 0;', and the
       interposed `r->unk_10 = 0x60;' between the two `r->unk_14 |=' stores
       (without it gcc merges the two `|=' into one `ori').

   THE -0x14 SPELLING TABLE, kept from the earlier visit (scores are that
   body's, 479 words):
       *(s16 *)(mv+0xA) = (s16)(*(u16 *)(mv+0xA) - 0x14) + (rand()&0x1F)
                                                 479 / 105   <- KEPT
       ... = *(s16 *)(mv+0xA) - 0x14 + (rand()&0x1F)         479 / 109
       ... = *(u16 *)(mv+0xA) + (rand()&0x1F) - 0x14         479 / 109
       ... = (s32)(*(u16 *)(mv+0xA) - 0x14) + (s32)(rand()&0x1F)
                                                 481 / 113
       ... = (*(u16 *)(mv+0xA) - 0x14) + (rand()&0x1F)       481 / 113
       ... = *(u16 *)(mv+0xA) - 0x14 + (rand()&0x1F)         481 / 113

   DECLARATIONS
   u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
   u8 *func_8003DE58(u8 *, u8 *, void *, s16);
   void func_8003DB94(void *, void *, s32);
   s32 func_8004491C(UnkNode *, u32);
   s32 func_800C857C(u8 *, u8 *);
   extern const u8 D_b27_80170854[];
   extern u8 D_8017541C[];
   extern u8 D_800DE870[];
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_b27_801753BC[];
   extern s16 D_80083228;
   extern s32 D_8008346C;
   extern u32 D_800814A0;
   s32 rand(void);
   UnkNode *func_8003FC64(s32);
   UnkNode *func_8003FD64(s32, void *);
   void func_80047784(u8 *, s32, s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800AD594(u8 *, s32);
   s32 func_800A56E0(s32);
   void func_b27_80171040(u8 *, UnkVec *, u8 *);
   void func_b27_8017142C(u8 *, UnkVec *, u8 *);
   void func_b27_80171E20(u8 *, UnkVec *, u8 *, u8 *);
   typedef struct UnkDngB27Name32
   {
       u8 b[0x20];
   } UnkDngB27Name32;
   typedef struct UnkDngB27Pair4
   {
       s16 x;
       u16 y;
   } UnkDngB27Pair4;
   typedef struct UnkDngB27Word48
   {
       u32 w[0xC];
   } UnkDngB27Word48;
   END DECLARATIONS

   dngfam.py: 1 copy -- a one-member family, so landing it lands it once. */
void func_b27_80174BEC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    UnkNode *n;
    UnkSlot *r;
    UnkSlot *e;
    UnkVec *mv;
    u8 *w2;
    UnkSlot *r2;
    u8 *w;
    s16 jx;
    s16 jy;
    s32 ax;
    s32 ay;
    s16 i;
    u16 out[3];
    UnkDngB27Name32 tbl = *(UnkDngB27Name32 *)D_b27_80170854;

    switch (p[0x9B])
    {
    case 0:
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        *(s16 *)(p + 0x96) = 0;
        p[0x9B] += 1;
        *(u16 *)(c + 0x14) &= 0x9FFF;
    case 1:
        if (*(s16 *)(p + 0x96) == 0 || *(s16 *)(p + 0x96) == 7)
        {
            if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
            {
                func_800A56E0(0x80D);
            }
            for (i = 0; i < 5; i++)
            {
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    w = (u8 *)n + 0x20;
                    w[0x9B] = 0;
                    *(s16 *)(w + 0x96) = 0x28 - *(u16 *)(p + 0x96);
                    r = (UnkSlot *)n->unk_0C;
                    n->unk_10 = (u32)func_b27_80171040;
                    *(UnkDngB27Word48 *)r = *(UnkDngB27Word48 *)c;
                    r->unk_14 &= 0xFFFC;
                    func_8004491C(n, (u32)D_80045340);
                    *(u8 **)((u8 *)r + 0x2C) = D_8017541C;
                    func_80047784((u8 *)r, D_8017541C[0], 0);
                    mv = n->unk_08;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)b + 0x2);
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)b + 0x6);
                    *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)b + 0xA);
                    e = *(UnkSlot **)(p - 0x14);
                    if (func_8003DF74((u8 *)e->unk_08, e, (s16 *)out, 1) != NULL)
                    {
                        *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + out[0];
                        *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + out[1];
                        *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)mv + 0xA) + out[2];
                    }
                    jx = (rand() & 0x1F) - 0x10;
                    jy = (rand() & 0x1F) - 0x10;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + jy;
                    *(s16 *)((u8 *)mv + 0xA) = (s16)(*(u16 *)((u8 *)mv + 0xA) - 0x14) + (rand() & 0x1F);
                    n++;
                    n--;
                    e++;
                    e--;
                    mv++;
                    mv--;
                    ax = jx << 12;
                    *(s32 *)(w + 0xA4) = ax;
                    ay = jy << 12;
                    *(s32 *)(w + 0xA8) = ay;
                    ax += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->x << 19);
                    *(s32 *)(w + 0xA4) = ax;
                    ay += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->y << 19);
                    *(s32 *)(w + 0xA8) = ay;
                    *(s32 *)(w + 0xAC) = -((rand() & 0x7FFF) << 1);
                    *(s32 *)(w + 0xB0) = 0x1000;
                    r->unk_1E = 0x1000;
                    r->unk_1C = 0x1000;
                    r->unk_0C[2] = 0x80;
                    r->unk_0C[1] = 0x80;
                    r->unk_0C[0] = 0x80;
                }
            }
            for (i = 0; i < 4; i++)
            {
                n = func_8003FC64(0x212);
                if (n != NULL)
                {
                    w2 = (u8 *)n + 0x20;
                    *(s16 *)(w2 + 0x24) = 0x19 - *(u16 *)(p + 0x96);
                    *(s16 *)((u8 *)n + 0x20) = 0;
                    n->unk_10 = (u32)func_b27_8017142C;
                    func_8004491C(n, (u32)D_80045340);
                    r2 = (UnkSlot *)n->unk_0C;
                    r2->unk_14 |= 0xC;
                    r2->unk_10 = 0x60;
                    r2->unk_14 |= 0x2;
                    mv = n->unk_08;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)b + 0x2);
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)b + 0x6);
                    *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)b + 0xA);
                    e = *(UnkSlot **)(p - 0x14);
                    if (func_8003DE58((u8 *)e->unk_08, (u8 *)e, out, 1) != NULL)
                    {
                        *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + out[0];
                        *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + out[1];
                        *(s16 *)((u8 *)mv + 0xA) = *(u16 *)((u8 *)mv + 0xA) + out[2];
                    }
                    jx = (rand() & 0x1F) - 0x10;
                    jy = (rand() & 0x1F) - 0x10;
                    *(s16 *)((u8 *)mv + 0x2) = *(u16 *)((u8 *)mv + 0x2) + jx;
                    *(s16 *)((u8 *)mv + 0x6) = *(u16 *)((u8 *)mv + 0x6) + jy;
                    *(s16 *)((u8 *)mv + 0xA) = (s16)(*(u16 *)((u8 *)mv + 0xA) - 0x14) + (rand() & 0x1F);
                    ax = jx << 12;
                    *(s32 *)(w2 + 0x60) = ax;
                    ay = jy << 12;
                    *(s32 *)(w2 + 0x64) = ay;
                    ax += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->x << 19);
                    *(s32 *)(w2 + 0x60) = ax;
                    ay += (((UnkDngB27Pair4 *)(tbl.b + ((*(u16 *)(d + 0x2A) >> 7) & 0x1C)))->y << 19);
                    *(s32 *)(w2 + 0x64) = ay;
                    *(s32 *)(w2 + 0x68) = -((rand() & 0x7FFF) << 1);
                    *(s32 *)(w2 + 0x74) = 0x400;
                    r2->unk_1C = 0x800;
                    r2->unk_1E = 0x800;
                    r2->unk_0C[1] = 0x80;
                    r2->unk_0C[0] = 0x80;
                    r2->unk_0C[2] = 0;
                    r2->unk_12 = 0x7DCF;
                    r2->unk_14 |= 0x100;
                    func_8003DB94(r2, D_800DE870, 0);
                }
            }
        }
        *(u16 *)(p + 0x96) += 1;
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        p[0x9B] += 1;
        if (*(u8 **)(d + 0x60) == NULL)
        {
            break;
        }
        func_800C857C(d, *(u8 **)(d + 0x60));
        break;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        *(s32 *)((u8 *)b + 0x14) = 0;
        *(s32 *)((u8 *)b + 0x10) = 0;
        *(s32 *)((u8 *)b + 0xC) = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        if (*(u8 **)(c + 0x2C) == D_b27_801753BC)
        {
            break;
        }
        *(u8 **)(c + 0x2C) = D_b27_801753BC;
        *(u16 *)(c + 0x14) &= 0xF7FF;
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0x14;
        p[0x9B] += 1;
        break;
    case 3:
        if ((s16)((*(u16 *)(p + 0x96))--) > 0)
        {
            if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
            {
                break;
            }
        }
        func_800AD594(d, 0x1000);
        *(u32 *)(p + 0x8C) = (u32)func_b27_80171E20;
        D_8008346C = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        break;
    }
}
