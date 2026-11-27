/* PARK: func_b31f_801730AC (ovl_dng_b31f) -- 854 words built / 849 words
   target / 228 ALIGNED DIFFERENCES, of which 205 are REGISTER-ONLY (R).
   Agent h273 (dir agent-h289), batch 35.  FIRST DRAFT REACHED 849/849 WORDS.
   OWNS jtbl_b31f_8016A8B4 (21 words = 21 cases, bound 21, 19 distinct
   targets) -- the listing opens at `.section .rodata'.

   THE FIGURES IN THIS HEADER INCLUDE REGISTER-ONLY ROWS.  The 205 R rows are
   ONE fault (see CAUSE); the real structural residue is 23 rows and 5 words.

   WHAT IT DOES: the +0x10 step for the actor this bank publishes off
   D_80083498 (the spawner at csrc/ovl_dng_b31f.c sets
   `n->unk_10 = (u32)func_b31f_801730AC').  It copies this bank's 32-byte
   rodata record D_b31f_8016A894 to the stack, takes the parked payload
   pointer g = D_b31f_80174CE0 + 0x20, runs func_800478B8 on the slot, then
   dispatches on the state byte p[0x9A] through a 21-case jump table.  The
   arms are a cutscene: frame counters on +0x96, dress-table publishes to
   the slot's +0x2C with func_80047784, mover updates on b->unk_00/unk_04
   from b->unk_0C/unk_10, three `func_b31f_80172CC8' bursts, four copies of a
   20-iteration `func_b31f_80171A10' sparkle loop, and a six-way compare
   chain on +0x96 that pokes the heading g+0x2A.  The shared tail re-publishes
   the slot's facing byte when the heading's 3-bit bucket changed and sets or
   clears bit 0 of the slot's +0x14 from D_8006CCF8.

   ===================================================================
   STRUCTURE -- ALL OF THIS IS ESTABLISHED, AND THE FRAME IS FULLY EXPLAINED
   ===================================================================
   frame -0x58, saves s0 s1 s2 s3 s4 s5 ra = 7.  The first draft reproduced
   the frame, the save list, the save slots and the epilogue EXACTLY, and the
   word count exactly (849/849).  Layout:
       0x00..0x17  outgoing args -- 0x18 because func_b31f_80171A10 takes
                   FIVE arguments (`sw ..., 0x10($sp)' at four call sites)
       0x18..0x37  the 32-byte stack record
       0x38..0x53  the seven saves
   EVERY CALLEE-SAVED REGISTER IS ACCOUNTED FOR, which is why no local is
   missing:
       s0 = the sparkle-loop counter (one pseudo, shared by all four copies)
       s1 = p      s2 = b      s3 = g      s4 = c
       s5 = THE CONSTANT 1, hoisted by loop.c into a callee-saved register
            for case 15's copy of the loop.  Case 16's copy needs the same 1
            and gets $s2, because b is dead by then -- two loops, two
            pseudos, two registers, which is why the body needs a 6th
            callee-saved register at all.

   THE 32-BYTE RECORD IS UnkDngB31fName32, THE TYPEDEF `TYPES.txt' FLAGGED AS
   "declared but UNUSED HERE -- a donor lead".  The flag was right.  The
   prologue has eight `lwl'/`lwr' pairs off D_b31f_8016A894 and eight
   `swl'/`swr' pairs to $sp+0x18, i.e. 32 bytes through a type of ALIGNMENT
   1 -- the same mechanism func_b31f_8016E138 (0xC bytes) and
   func_b31f_80171168 (0x18 bytes) already record in this unit.  The typedef
   already exists in the unit and needs no change.

   ARM ORDER, SETTLED FROM THE TABLE AND NOT FROM A WORD COUNT:
   the table's entries for cases 2 and 4 point at the DEFAULT label, so those
   two cases are ABSENT from the source; gcc fills an unmentioned slot inside
   the span with the default.  Case 8 and case 13 point at ONE body, and that
   body sits in the listing BETWEEN case 12's and case 14's -- so the source
   stacks `case 8:' and `case 13:' on a single arm written at position 13.
   Source order is therefore 0 1 3 5 6 7 9 10 11 12 {8,13} 14 15 16 17 18 19
   20, which is what the body below has.  Both table entries for the stacked
   pair are the same address, so the order of the two labels cannot change a
   byte and is not a claim.

   JUMP-TABLE ORDER IS NOT MEASURED BY ovlverify, SO IT WAS MEASURED
   SEPARATELY AND IS REPORTED HERE.  A standalone `cdkgcc -S' of this body
   emits 21 `.word' entries in this order:

       $L3 $L5 $L2 $L7 $L2 $L9 $L10 $L13 $L46 $L15 $L17 $L27 $L35 $L46
       $L47 $L49 $L56 $L64 $L71 $L74 $L76

   -- 21 entries; $L2 at indices 2 and 4 (the default); $L46 at indices 8 and
   13 (the stacked pair); 19 distinct labels in ascending order,
   corresponding 1:1 with jtbl_b31f_8016A8B4's 21 addresses.  THE TABLE IS
   STRUCTURALLY CORRECT.  A zero on ovlverify would not have shown this, and
   this body is not at zero anyway.

   ===================================================================
   MEASUREMENT TABLE -- every row from a built body, one change at a time
   ===================================================================
   | spelling                                                 | words | aligned |
   | the body below                                           |  854  |   228   |
   | FIRST DRAFT: `*(s16 *)' old-value reads, one shared `h',  |       |         |
   |   folded `[i*2+1]' index, no `v', no `q'                  |  849  |   250   |
   | + u16 reads with `(s16)' casts and `h' split from the     |       |         |
   |   tail's `k'  (the three `lh $s0' faults)                 |  856  |   239   |
   | + `q = D_b31f_80174C94' and `(q + i*2)[1]' in case 10     |  854  |   230   |
   | + `s32 v = *(s16 *)e' before the << 4 store (cases 9,10)  |  854  |   228   |
   | the same `q' pointer local in CASE 9 as well              |  854  |   242   |
   | case 0 written as an early `break' instead of `if (>=)'   |  854  |   228   |

   FOUR FACTS, EACH DECIDED ON OPCODE EVIDENCE RATHER THAN ON THE SCORE:

   1. THE OLD-VALUE READS ARE `u16' WITH AN `(s16)' CAST, NOT `*(s16 *)'.
      Cases 0, 9 and 8/13 all read a counter, store value+1, and test the
      PRE-increment value.  `h = *(s16 *)(p + 0x96)' emits ONE `lh'; the
      target emits `lhu' PLUS `sll 16'/`sra 16'.  So the load is unsigned and
      the sign-extension is a separate conversion:
          h = *(u16 *)(p + 0x96);
          *(u16 *)(p + 0x96) = h + 1;
          if ((s16)h >= 0x1E)
      This is an OPCODE fact (lhu+sll+sra against lh), not a score fact --
      the change COST 7 words on its own while removing 11 rows.

   2. THE TAIL'S INDEX IS AN `s16' LOCAL, AND THAT IS WHAT PRODUCES THE
      TARGET'S SECOND PSEUDO.  The target's tail has `andi $s2, $v0, 0x7'
      followed by `addu $s0, $s2, $zero' -- two callee-saved registers
      holding one value across `jal func_80047738', with $s2 used only for
      `sh $s2, 0x94($s1)' and $s0 for the compare and both array indexes.
      Declaring the index `s16 k' reproduces that copy exactly: the `& 7'
      result is one pseudo and its (provably width-safe) s16 conversion is a
      second, which combine reduces to a plain `addu'.  A single `s32' local
      gives one register and one `andi' and is one word short.

   3. `h' MUST BE SPLIT FROM THE TAIL'S INDEX -- A MISSING SPLIT, READ OFF
      THE REGISTER CLASS.  With one shared local the pseudo is live across
      the tail's `jal func_80047738', so it is callee-saved and cases 0, 9
      and 8/13 all emit `lh $s0, ...' where the target has `lhu $v0, ...'.
      CALLEE-SAVED WHERE THE TARGET IS CALLER-SAVED = A SPLIT, which is the
      register ladder's reading, and splitting it removed all three rows.

   4. A SYMBOL ARRAY'S `+1' IS A DISPLACEMENT, NOT PART OF THE INDEX.
      `D_b31f_80174C94[i * 2 + 1]' emits `addu' then `lbu 0x0(...)': gcc
      folds the +1 into the address.  The target has `lbu 0x1(...)'.  Writing
      the +1 as pointer arithmetic on a POINTER LOCAL --
      `q = D_b31f_80174C94;' then `(q + i * 2)[1]' -- keeps it as the MEM
      displacement, because a pseudo base cannot absorb it into a `%lo'.
      Worth 2 words and 10 rows in case 10.
      THE SAME CHANGE IN CASE 9 IS WORSE (242 against 228) even though the
      target plainly materialises the symbol there too (`addiu $v1, $v1,
      %lo(D_b31f_80174C94)' at 0x8017342C).  The spelling is right and the
      PLACEMENT is wrong: as a statement the assignment is scheduled above
      the `sh $v0, 0x96($s1)' into $a2 and lives too long.  The next agent
      should get case 9's symbol into a register WITHOUT lengthening a
      pseudo -- that is a live question, not a closed one.

   MEASURED FREE, SO NOT EVIDENCE: case 0 as an early `break' instead of
   `if ((s16)h >= 0x1E) { ... }' is 854/228 both ways.

   ===================================================================
   CAUSE
   ===================================================================
   STATED AS ARITHMETIC WHERE IT CAN BE, AND THE LAST STEP IS AN INFERENCE.

   205 of the 228 rows are ONE fault: p and b are EXCHANGED between $s1 and
   $s2.  The target has p in $s1 and b in $s2; this body has b in $s1 and p
   in $s2.  Nothing else is misplaced -- g is $s3, c is $s4, the counter is
   $s0 and the hoisted 1 is $s5, all as the target has them.

   THIS IS NOT AN ALLOCATOR DISAGREEMENT ON EQUAL INPUT, and that is
   measured, not assumed:

     emitted references    target: $s1 = 114, $s2 = 78
                           built:  $s1 =  78, $s2 = 114
   -- exactly transposed, so the two bodies reference p and b the same number
   of times.  A single-function probe's `.greg' dump names the pseudos and
   the order:
       ;; 21 regs to allocate: 86 87 84 583 409 606 708 85 681 81 80 592 ...
       ;; Register dispositions: 80 in 18  81 in 17  82 in 20  83 in 19
   pseudo 80 is p, 81 is b, 82 is c, 83 is g, 87 is the counter (in 16).
   b (81) is handed a register at position 10 and p (80) at position 11, so
   b is allocated FIRST and takes the lower register.  `allocno_compare'
   sorts on floor_log2(n_refs) * n_refs / live_length, and n_refs is equal
   between the two bodies, SO THE DIFFERENCE MUST BE live_length.

   INFERENCE (this step is not measured): the five excess words below are
   five delay slots the target fills and this body does not, and each
   unfilled slot lengthens the block it sits in.  Because the priority is a
   ratio with live_length in the denominator, those five insns are enough to
   invert two allocnos whose priorities are already close -- b has 78 refs
   over a range that ends at case 18, p has 114 over a range that reaches the
   tail, so the ratio is near 1 by construction.  ON THAT READING THE
   REGISTER EXCHANGE IS DOWNSTREAM OF THE FIVE WORDS AND NOT A FAULT OF ITS
   OWN, AND THE 205 ROWS WOULD COLLAPSE WHEN THE WORDS CLOSE.  It is an
   inference because nothing here forces b's live_length to be the term that
   moved: `.flow''s printed refs and lengths are the wrong numbers to compute
   this from (global_alloc runs after regmove, sched1 and local-alloc on
   values that are never dumped), so the ratio could not be evaluated
   directly.  DO NOT SWEEP THE REGISTERS.  CLOSE THE FIVE WORDS FIRST.

   THE FIVE WORDS, ALL FIVE THE SAME KIND OF THING -- an unfilled delay slot
   where the target fills one, each costing exactly one word:
     * cases 0 and 9 (2 words): the target's `sh $v1, 0x96($s1)' sits in the
       `bnez' delay slot and the branch goes to .Lb31f_80173D34.  Here the
       store is emitted before the `sll'/`sra', reorg finds the slot empty
       and STEALS the `lui %hi(D_b31f_80174CE0)' from the branch target
       instead, so the branch goes to .Lb31f_80173D38 and the `lui' is an
       extra word.  Getting the store to be the last insn before the branch
       is a sched1 question, and the early-`break' spelling does not move it.
     * case 9 (1 word) and case 10 (1 word): the target fills the
       `lbu 0x1(...)' load-delay slot with `addiu $v1, $sp, 0x18' -- the
       stack record's base address, which depends on nothing.  Here that slot
       is a `nop' and the `addiu' is emitted later.
     * case 9 (1 word): the target fills the `lhu 0x2($v1)' load-delay slot
       with `sll $a0, $a0, 9' -- the heading value for the arm's LAST
       statement, hoisted.  Here that slot is a `nop'.
   All five are sched1 ready-list decisions, and sched1's order comes from
   the RTL order, so they are reachable from the source.  THE PASS HAS NOT
   BEEN ESTABLISHED BY A DUMP: `.sched' was not read for these blocks, so
   "sched1" is the pass the symptom points at, not one that has been shown to
   make the decision.

   ===================================================================
   THINGS THE NEXT AGENT MUST NOT RE-DERIVE
   ===================================================================
   * func_b31f_80172A14 IS CALLED WITH THREE ARGUMENTS HERE and its landed
     definition in this unit takes TWO (`void func_b31f_80172A14(u8 *p,
     UnkVec *b)').  The unit already carries the alias
     `void func_b31f_80172A14_3(u8 *, UnkVec *, UnkSlot *)
     __asm__("func_b31f_80172A14");' for exactly this, and case 18 uses it.
     Do not change the landed prototype.
   * func_b31f_80171A10 is still an INCLUDE_ASM stub in this unit and had NO
     declaration in scope at all; declcheck does not report that.  Its five
     arguments are witnessed by the four call sites.
   * D_b31f_80174C64/6C/7C/94 had no declarations either.  All four are
     INTERIOR SYMBOLS OF func_b31f_80174674, this unit's recovered DATA
     table block (docs/recovered-listings/README.md) -- not functions, and
     nothing about them needs defining here.
   * D_b31f_8016A894 is already defined `const u8 [32]' in this unit ABOVE
     this function, so no extern is needed and the definition MUST NOT MOVE.
   * func_80069EF8 is `rand', already declared `s32 rand(void);' at the top
     of the unit.
   * The magic multiply in case 8/13 is read off the shifts, not guessed:
     `sll 2; addu; sll 4; addu' is v*5 then v*5 + v*80 = v * 85 (0x55).

   ===================================================================
   DECLARATIONS -- self-contained; everything not already in the unit
   ===================================================================
   These five lines are the only additions this body needs.  The typedefs
   UnkDngB31fName32 and UnkVec and every other callee are already in scope.

       extern u8 D_b31f_80174C64[];
       extern u8 D_b31f_80174C6C[];
       extern u8 D_b31f_80174C7C[];
       extern u8 D_b31f_80174C94[];
       void func_b31f_80171A10(u8 *, s16, s32, s32, s32);
   END DECLARATIONS

   (That `END DECLARATIONS' line was MISSING until 2026-11-27, and the effect
   was silent: parkresidue's block regex needs both markers, so with only the
   opener it fell back to HARVESTING THE WHOLE HEADER PROSE and spliced 24
   declarations into the unit instead of these five -- i.e. it spliced the
   STANDALONE set listed just below, including a typedef and some nineteen
   prototypes already in scope there.  Measured before fixing it: 134 of the
   unit's 135 bodies still came out at 0, so the bug was INERT here and no
   landed function was being corrupted.  It was still worth closing, because
   a foreign prototype spliced into a unit CAN change a landed function's
   codegen and nobody would look for the fault here.)

   For a STANDALONE compile of this park the full set is:

       #include "common.h"
       typedef struct UnkDngB31fName32 { u8 bb[0x20]; } UnkDngB31fName32;
       s32 rand(void);
       extern s16 D_80083228;
       extern u8 *D_b31f_80174CE0;
       extern u8 D_8006CCF8[];
       extern const u8 D_b31f_8016A894[];
       extern u8 D_b31f_80174C64[];
       extern u8 D_b31f_80174C6C[];
       extern u8 D_b31f_80174C7C[];
       extern u8 D_b31f_80174C84[];
       extern u8 D_b31f_80174C8C[];
       extern u8 D_b31f_80174C94[];
       void func_800478B8(u8 *);
       void func_80047784(u8 *p, s32 b, s32 c);
       void func_80047738(u8 *, s16, s16);
       s32 func_800A56E0(s32);
       s32 func_800644B8(s32);
       void func_800419EC(u16, u32);
       void func_b31f_80172B00(u8 *p, UnkVec *b, u8 *c);
       void func_b31f_80171A10(u8 *, s16, s32, s32, s32);
       void func_b31f_80172CC8(UnkVec *b, s16 x, s16 y, s16 z, s16 e);
       void func_b31f_80172A14_3(u8 *, UnkVec *, UnkSlot *);
       void func_b31f_80172F44(UnkVec *b, s32 x, s32 y, s32 z);
       void func_b31f_80170C3C(void);

   NOT RUN, AND NOT CLAIMED AS PASSES: `relocheck' (needs a build this agent
   must not do), `make check' and `make containers' (never run).  `ovlverify
   --raw' is vacuous on a body that is not at 0.

   DO NOT READ ovlverify's HEADLINE ON THIS BODY.  It reports
   "849 words, candidate 854 words, 789 differing (masked)".  789 is a
   POSITIONAL count: ovlverify compares word N against target word N, so once
   the candidate is 5 words long the two streams desynchronise at the first
   insertion (row 65) and almost everything after it mismatches --
   854 - 65 = 789, which is exactly the figure.  It says nothing about how
   far apart the bodies are.  aligndiff's 228 is the figure, and it is the
   one quoted throughout this header.  (An earlier draft of this park
   explained the 789 as `j'/`jal' link-address noise from a standalone
   compile.  THAT WAS WRONG and is recorded here so the next agent does not
   re-derive it: there are nowhere near 789 jumps in this body.) */
void func_b31f_801730AC(u8 *p, UnkVec *b, u8 *c)
{
    UnkDngB31fName32 t;
    u8 *g;
    u8 *e;
    s32 a;
    s32 h;
    s32 i;
    s16 k;
    u8 *q;
    s32 v;

    t = *(UnkDngB31fName32 *)D_b31f_8016A894;
    g = D_b31f_80174CE0 + 0x20;
    func_800478B8(c);
    switch (p[0x9A])
    {
    case 0:
        h = *(u16 *)(p + 0x96);
        *(u16 *)(p + 0x96) = h + 1;
        if ((s16)h >= 0x1E)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0xFFF80000;
        }
        break;
    case 1:
        b->unk_00 += b->unk_0C;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x28)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 3:
        *(u16 *)(c + 0x14) &= 0xFF7F;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 5:
        *(u8 **)(c + 0x2C) = D_b31f_80174C8C;
        func_80047784(c, D_b31f_80174C8C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800A56E0(0x801);
        *(s16 *)(p + 0x96) = 0;
        p[0x9A] += 1;
        break;
    case 6:
        if (*(u16 *)(c + 0x14) & 0x6000)
        {
            p[0xB6] = 0;
            *(u16 *)(g + 0x88) = *(u16 *)((u8 *)b + 0xA);
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
                func_b31f_80172B00(p, b, c);
            }
        }
        break;
    case 7:
        *(u16 *)((u8 *)b + 0xA) -= 8;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x4)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0xA2) = 0;
            *(s16 *)(p + 0x92) = -0x20;
        }
        break;
    case 9:
        h = *(u16 *)(p + 0x96);
        *(u16 *)(p + 0x96) = h + 1;
        if ((s16)h >= 0x7)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            b->unk_0C = 0xFFF80000;
            *(s16 *)(p + 0xB4) = 5;
            *(s16 *)(p + 0x96) = 0x10;
            a = (D_b31f_80174C94 + *(s16 *)(p + 0xB4) * 2)[1] & 7;
            e = &t.bb[a * 4];
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            *(s16 *)(g + 0x2A) = a << 9;
        }
        break;
    case 10:
        if (*(s16 *)(p + 0x96) <= 0)
        {
            q = D_b31f_80174C94;
            *(s16 *)(p + 0x96) = q[*(s16 *)(p + 0xB4) * 2] * 4 + 1;
            a = (q + *(s16 *)(p + 0xB4) * 2)[1] & 7;
            e = &t.bb[a * 4];
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            if ((a << 9) == *(s16 *)(g + 0x2A))
            {
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
                *(u16 *)(p + 0x96) -= 1;
            }
            *(s16 *)(g + 0x2A) = a << 9;
            if (((q + *(s16 *)(p + 0xB4) * 2)[1] & 0xF8) == 0xF8)
            {
                *(s16 *)(p + 0x96) = 0x13;
                p[0x9A] += 1;
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
            }
            *(u16 *)(p + 0xB4) += 1;
        }
        else
        {
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
        }
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        break;
    case 11:
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x2E;
            p[0x9A] += 1;
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            }
        }
        break;
    case 12:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x6;
            if (*(s16 *)(g + 0x2A) < 0x800)
            {
                *(u16 *)(g + 0x2A) += 0x200;
            }
            else
            {
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
            }
        }
        if (*(s16 *)(p + 0x96) == 0x28)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0x1E)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x1D)
        {
            *(s16 *)(g + 0x2A) = 0x200;
        }
        if (*(s16 *)(p + 0x96) == 0x12)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x11)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0xA)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        break;
    case 8:
    case 13:
        h = *(u16 *)(p + 0x9E);
        *(u16 *)(p + 0x9E) = h + 1;
        *(s32 *)(p + 0xA0) += func_800644B8((s16)h * 85) << 4;
        *(u16 *)((u8 *)b + 0xA) = (*(u16 *)(g + 0x88) + *(u16 *)(p + 0x92)) - *(u16 *)(p + 0xA2);
        break;
    case 14:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 15:
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x19)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = -0x10;
            *(s16 *)((u8 *)b + 0x12) = 0;
        }
        break;
    case 16:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = 4;
            *(s16 *)((u8 *)b + 0x12) = 0;
            func_b31f_80172CC8(b, -0x50, 0, -0x10, 0);
            func_b31f_80172CC8(b, -0x28, 0, -0x8, 0);
            func_b31f_80172CC8(b, -0x1C, 0, -0x1E, 0);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        if (*(s16 *)(p + 0x96) == 0x8)
        {
            func_b31f_80172CC8(b, -0x30, 0, -0xA, 1);
            func_b31f_80172CC8(b, -0x18, 0, -0x18, 1);
            func_b31f_80172CC8(b, 0, 0, -0x10, 1);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                i += 1;
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
            } while (i < 0x14);
        }
        break;
    case 17:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) < 0xE)
        {
            if ((*(s16 *)(p + 0x96) & 1) == 0)
            {
                *(u16 *)(g + 0x2A) += 0x200;
                if (*(s16 *)(g + 0x2A) >= 0x1000)
                {
                    *(u16 *)(g + 0x2A) -= 0x1000;
                }
            }
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s16 *)((u8 *)b + 0xA) < *(s16 *)(g + 0x88))
        {
            *(u16 *)((u8 *)b + 0xA) += 0x6;
        }
        if (*(s16 *)(p + 0x96) >= 0x13)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0x12) = 0;
            *(s16 *)((u8 *)b + 0xE) = 0;
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 18:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3C)
        {
            *(s16 *)(p + 0x96) = 0x4;
            p[0x9A] += 1;
            func_b31f_80172A14_3(p, b, (UnkSlot *)c);
            *(u8 **)(c + 0x2C) = D_b31f_80174C7C;
            func_80047784(c, D_b31f_80174C7C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x800);
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 19:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C84;
            func_80047784(c, D_b31f_80174C84[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 20:
        func_b31f_80170C3C();
        break;
    }
    if (D_b31f_80174CE0 != NULL)
    {
        k = ((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7;
        if (*(s16 *)(p + 0x94) != k)
        {
            func_80047738(c, (*(u8 **)(c + 0x2C))[k], *(s8 *)(c + 0x4));
            *(s16 *)(p + 0x94) = k;
        }
        if (D_8006CCF8[k])
        {
            *(u16 *)(c + 0x14) |= 0x1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
    }
}
