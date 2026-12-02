/* ***** CURRENT FIGURE: 873 / 873 WORDS, **2 ALIGNED DIFFERENCES**, partition
   2 register / 0 immediate / **ZERO opcode** / **ZERO position**; ovlverify 2
   differing masked.  `aligndiff --breakdown' prints its own note on it --
   right word count, no opcode and no position rows, so the body is
   STRUCTURALLY COMPLETE and its whole residue is allocation.  THE BODY BELOW
   IS THE FIFTEENTH VISIT's ITEM 99 CELL WITH THE FLAT ARM's POINTER NAMED
   (`u8 *b') AND THE k4 CONSUMER FED BOTH `k4' AND THAT NAME (agent-s65p,
   2026-12-02, SIXTEENTH visit).  **THE TWO ROWS ARE 150 AND 537** -- the two
   FLAT arms' dead `lhu 0x98' in `$v0' where the target uses `$v1' -- and
   NOTHING else in the function differs.  Read every older figure against its
   own body: "873 / 5" is the fifteenth visit's, "873 / 8" the twelfth's cell
   (A) with `dp', "873 / 9" cell (B), "873 / 10" the eleventh visit's body and
   "873 / 11" the one before it.

   ***** SIXTEENTH VISIT, 2026-12-02 (agent-s65p): THE ONE WORD IS RECOVERED
   AND THE OPCODE ROW WENT WITH IT.  **READ ITEMS 104-111 BEFORE ANYTHING
   ELSE.**  Four things to carry:
     * **THE GATE FIRES WHEN THE FLOAT ASM's OWN DEPENDENCE PUSHES THE CHAIN
       FORWARD** (item 104).  Giving the priority-(1) k4 consumer a LOG_LINK on
       the flat arm's first producer makes sched1 pick the `lui %hi' LAST in
       its backward walk, so the `high' is `next_active_insn (target_label)'
       and `relax_delay_slots' deletes it.  The fifteenth visit's two routes
       were both the wrong direction -- see item 106 for why a boost cannot
       work and a dependence can.
     * **THE POINTER HAS TO BE NAMED** (item 105).  Feeding the asm
       `D_800814A8' does fire the gate but reload splits the load and emits a
       `move', so the cell reads 874 / 11.  With `u8 *b' naming the value one
       pseudo serves the asm and both reads, and the `move' is gone.
     * **ROWS 150 AND 537 ARE NOW THE WHOLE RESIDUE AND THEY ARE PRICED THREE
       WAYS** (item 107).  The read swap closes either arm for +2 position
       rows, every in-block device closes state 3's for +2 and state 2's for
       +4, and both swaps together is 873 / 4 with ZERO register rows.  Each
       is a worse row count than the 873 / 2 below.
     * **ITEM 93's INERT LIST WAS RE-CROSSED ON THIS BODY AND IS STILL INERT**
       (item 108).  Thirteen state-2 cells, every figure item 93 recorded
       reproducing shifted by the new base's own rows.

   ***** FIFTEENTH VISIT, 2026-12-02 (agent-s65o): THE BODY IS UNCHANGED AT
   873 / 5, THE RELOAD AXIS IS CLOSED BY DUMP, AND STATE 3's THREE COLOUR ROWS
   ARE NOW CLOSED BY A MEASURED CELL -- 874 WORDS WITH THE TARGET's EXACT
   COLOUR BLOCK AND ONLY 3 INDEPENDENT ROWS.  **READ ITEMS 95-102 BEFORE
   ITEMS 86-94.**  Four things to carry:
     * **RELOAD DOES NOT REMATERIALISE THIS AND CANNOT** (item 95).  There is
       no `Spilling reg' line anywhere in this function's `.greg' section,
       reload emits no insn at all here, `reg_renumber' of the `%hi' pseudo is
       $v0, and `update_equiv_regs' is BLOCKED by its own
       `reg_basic_block < 0' gate.  Item 2 of the fourteenth visit's next step
       is answered NO, with lines.
     * **THE FOURTEENTH VISIT's MOTIVATING IMPOSSIBILITY DOES NOT EXIST**
       (item 96).  The parked body ALREADY emits words 519/520/521 byte for
       byte -- `slti $v0' / `beqz $v0' / `lui $v0,%hi' -- because 521 is the
       `beqz's DELAY SLOT.  There is no row at 519, 520 or 521 and there never
       was.  Item 88's closing sentence is wrong on the words.
     * **THE THREE COLOUR ROWS ARE A REORG DELAY-SLOT CHOICE, NOT A SCHEDULE**
       (items 97-99).  The target's arm is item 90's `anded + tie 2' arm with
       reorg taking the `high' out of the fall-through thread instead of the
       `li'.  Make cv's hard register live at the flat arm and reorg does
       exactly that: `L_out_pos1' is 874 words, 0 opcode rows, and its words
       515-533 are the TARGET's, byte for byte.
     * **WHAT IS LEFT IS ONE WORD AND IT HAS A NAMED GATE** (item 100).  The
       flat arm must keep its own `lui %hi' out of the first-active-insn slot
       at its label, because `relax_delay_slots' (reorg.c:4118) only tests
       `next_active_insn (target_label)' for redundancy.  The device's own
       consumer asm sits there and blocks it.

   ***** FOURTEENTH VISIT, 2026-12-02 (agent-s65n): THE BODY IS UNCHANGED AND
   BOTH OF THE THIRTEENTH VISIT'S NAMED PRIZES ARE NOW CLOSED BY DERIVATION
   FROM THE SCHEDULER'S OWN TRACES.  **READ ITEMS 86-94 BEFORE ANYTHING
   ELSE.**  Three things to carry before you read the older prose:
     * **THE ARM's ORDER IS DECIDED AT SCHED1, NOT SCHED2** (item 86).  Every
       sentence below that asks what sched2 did with that block is asking the
       wrong pass: on all three bodies sched2's pick order IS the pre-sched2
       chain.
     * **`adjust_priority's BIRTHING BOOST IS THE WHOLE MECHANISM** (item 87).
       The `lui %hi' and the `lw %lo' print `(7f000001)' in sched1's ready
       list because each sets a one-set expand temp; the `li' prints `(1)'
       because `cv' has many sets.  Consequence (item 88): **the `li' can be
       emitted BEFORE both or AFTER both, never BETWEEN them, which is where
       the target has it** -- and `lui %hi'/`lw %lo' are adjacent insns from
       one `movsi' expansion, so no LUID can sit between them either.  That
       closes state 3's three rows at the source level AND, through the same
       float, every instruction-free device on the two flat arms (item 93).
     * **PRIZE 2's THREE FIGURES WERE NOT STALE** (item 91): 873/6 per arm,
       873/7 both, reproduced exactly on this body.  The price of each flat
       arm's register row is -1 register / +2 position, and item 94 shows
       sched2 cannot give the +2 back.
   **THE ONE AXIS LEFT IS RELOAD** -- see the fourteenth visit's next step,
   item 2: the target's `lui $v0, %hi' holds the same register as the gate's
   `slti', which items 41 and 88 make impossible for an allocated quantity,
   and insn 1343 carries a `REG_EQUIV'.  No visit has read reload's output.

   ***** READ ITEMS 79-85 AFTER 86-94.  They retire item 78's `dp'-removal
   figure (it was measured on cell (B)'s state 3, not on the park's own),
   confirm cell (B)'s 0-opcode/0-position claim independently, record TWO
   permuter negatives, and give the delay-slot mechanism -- `mostly_true_jump' +
   `fill_eager_delay_slots' -- that says why state 2 and state 3 behave
   differently and what the last 3 rows of state 3 are.  Then read 73-78,
   then 66-72, then 57-65. *****

   WHAT CHANGED, in one place.  State 2's then arm and state 3's colour block;
   nothing else in the function moved, and the five locals `c', `e', `k2', `o',
   `h' plus two new ones (`s32 k3; u32 *dp;') are the whole declaration delta.
   State 3 now carries item 41's `dp' AND route 3's raw-condition-local tie;
   state 2 carries the same local with the tie moved INSIDE the `if' and the
   constant pair left unfed, which is the permuter's contribution (item 71).
   The one row gained over the old body is in STATE 3.

   ***** ELEVENTH VISIT, 2026-12-01 (agent-s65k).  READ THE ELEVENTH AGENT
   SECTION (items 66-70) FIRST, THEN THE TENTH (57-65).  THE TENTH VISIT'S
   ROUTE 3 IS NOW MEASURED TO ITS FLOOR AND CLOSED BY DERIVATION; ITS ROUTE 1
   IS THE ONLY ROUTE THAT CAN REPRODUCE THE TARGET'S ARM, AND ITEM 68 SAYS WHY
   FROM THE TARGET'S OWN WORDS.  Two things to carry forward before anything
   else:
     * **ROUTE 3's NAMED NEXT CELL WORKS: both ternary branches' delay slots
       carry the `ori' at 873 WORDS and the park's five opcode rows come down
       to TWO** -- `dp' (item 41) in state 3's dominator PLUS a fresh RAW
       condition local feeding an instruction-free tie in BOTH colour blocks,
       873 / 11, 5 register / 0 immediate / 2 opcode / 4 position (item 66).
       None of the three parts is worth anything alone.  It TIES the parked
       body on rows (11 = 11) and is worse positionwise (ovlverify 16 against
       12), so the body below is UNCHANGED -- but it is the residue to hand a
       permuter, ahead of the tenth visit's 873/13.
     * **THE TARGET'S nop AT WORD 137 IS THE ASSEMBLER'S LOAD-DELAY NOP, NOT AN
       EMPTY SCHEDULER SLOT** (item 68).  It follows that the target's
       pre-reorg stream IS the parked body's stream, and that the parked body
       differs from the original build in `reorg' and in nothing else.
   ***** RULING SUPERSEDED, 2026-12-01 (TENTH VISIT, agent-s65j).  READ THE
   TENTH AGENT SECTION (items 57-63) BEFORE ANY OF THE PROSE BELOW.  THE RULING
   THAT FOLLOWS RESTS ON TWO CLAIMS THAT ARE NOW MEASURED FALSE. *****

   1. "The five OPCODE rows are now a CLOSED DERIVATION on the literal-constant
      axis."  They are not.  The derivation (items 42, 45, 54, 55) rests on
      `fill_simple_delay_slots' needing the `ori' ADJACENT to the branch because
      the `volatile' reads "poison" its backward scan.  `mark_referenced_
      resources' ASSIGNS rather than ORs `res->volatil' for a MEM, so a
      non-volatile MEM CLEARS the flag and the scan passes volatile loads
      freely.  The real rule is that the `ori' is eligible iff the FIRST memory
      reference AFTER it is non-volatile -- a ONE-SLOT condition, not a pick-2
      one.  Measured, with the emitted `.s': item 58.
   2. "1 member in its family ... no carved sibling at ratio 0.30 or better
      anywhere."  `func_s66_8002401C' (`csrc/ovl_dng_s66.c') is a landed,
      byte-exact body of the same genre shape for shape, and `func_800CD474'
      (`csrc/ovl_dungeon_800CABA8.c:1593') is a landed witness for the EXACT
      colour construct whose emitted code puts the `ori' in the ternary
      branch's delay slot.  Item 54's "no priority assignment reachable from a
      literal constant puts it there" is refuted by a landed function.  Item 57.

   What is unchanged: the body below is still the best at 873 / 11, nine visits
   of spelling tables are still not worth repeating, and this is still not a
   function to hand an agent a free hand on.  What HAS changed:

     * **The contested `ori' HAS BEEN PUT IN THE TERNARY BRANCH'S DELAY SLOT, at
       873 WORDS, with both `volatile' reads intact** (item 64).  An
       instruction-free tie fed by `c' lifts `priority(ori)' to 2; the emitted
       arm ends `andi / beq / ori $4,$4,0xe080'.  The cell is 873 / 15 and its
       whole residue is that feeding the tie from `c' drags `lw -0x14' to the
       front of the arm's three memory references.  That is a load-ORDER
       question, which this park has never had to answer, and it is the lead.
     * The thing to hand a permuter is `item 41 + both ties' at **873 / 13,
       9 register / 2 immediate / 2 opcode / ZERO position** -- the only cell in
       this park with no position fault AND the displaced `high' closed.
     * There is a landed sibling and a landed witness (item 57).

   See the tenth agent's NEW NAMED NEXT STEP; it is three cells, not a sweep.

   ---------------------------------------------------------------------------
   DISPATCHER RULING, REVISED 2026-12-01: NO MORE AGENTS AND NO LONGER
   "PERMUTER ONLY" -- THE PERMUTER HAS NOW BEEN RUN AND IS A NEGATIVE TOO.
   (The 2026-11-30 ruling said PERMUTER ONLY; see the revision below it.)

   NINE agents have now visited it. The last three each paid for themselves in
   DIAGNOSIS and none moved a row: the residue has been 873/873 at 11 aligned
   differences (2 register / 0 immediate / 5 opcode / 4 position) across ~150
   measured cells, with every canary reading 873/11.

   What the ninth visit established, and it is why hand work stops here: the
   five OPCODE rows are now a CLOSED DERIVATION on the literal-constant axis,
   not an unexplored one. Items 39, 45 and 50 all read the SCHED1 trace; the
   emitted order is decided by SCHED2, where `reload_completed == 1' makes
   `birthing_insn_p' return 0, so sched2 has NO boosts at all and
   `rank_for_schedule' is priority-first. priority(ori) is 1 because a split
   CONST_INT's `lui' has no producer, while the competing `andi' is 3 because
   its operand is a LOAD. No spelling of a literal constant can put a load in
   the `ori's producer chain, so it can never reach pick 2. The genuine
   two-pseudo split was built for real -- an instruction-free asm tie defeats
   the fold and emits exactly the shape item 50 asked for -- and it measures
   874/19 with the delay slot still a nop. The assigned open question was
   closed by refuting its premise.

   THE ONE REMAINING AXIS IS NARROW AND IS STATED AS AN INEQUALITY: a condition
   read in the ternary arm that is NOT volatile, so reorg's backward scan
   passes it, but is NOT hoisted into the colour dominator, so the arm keeps
   its ninth insn and the body stays at 873 words. Dropping the `volatile'
   alone reaches the delay slot immediately and costs a word every one of the
   nine ways tried. That is a real opening and it is worth 1 opcode row per
   arm, so it has to come for free.

   THE PERMUTER WAS RUN ON THE PARKED 873/11 AND IT IS A NEGATIVE
   (2026-12-01, dispatcher).  permimport had never actually scaffolded this
   function: it reported `base=?', which this project reads as a FAILED run,
   and that failure is why the ninth visit ended in a permuter-only ruling
   rather than a measurement.  Two defects in permimport caused it, both now
   fixed -- it appended `#include "ovl_dungeon_decls.h"' to a unit that does
   not include it, which put a conflicting `extern u8 D_80082E80[]' in scope,
   and its declaration-drop loop then deleted this park's own
   `extern UnkSlot D_80082E80;' override.  With those fixed the base compiles
   and scores base=685.
   A three-minute screen reported best=645, and the candidate measures
   **874 WORDS AGAINST 873**.  One word long, so it has not been measured at
   all: the gap inflates every aligndiff bucket and its row count is not
   comparable to 11.  The permuter's objective has no length term, so a
   candidate that buys its score by changing the length means the gradient is
   pulling the wrong way, and a forty-minute run pulls the same way for longer.
   The same screen rejected b05's whole batch (six candidates, 353-354 against
   352) and b27's (two WORD-EXACT candidates that still measured 22 rows
   against a base of 20).

   SO BOTH ROUTES OUT OF THIS PARK ARE NOW MEASURED SHUT, and that is the
   status to carry forward rather than a queue entry.  Hand work: nine visits,
   ~150 cells, every one of the three fault classes closed individually and
   the reason they do not compose derived in item 50.  Permuter: screened,
   length-wrong.  The park is NOT closed on the merits -- the one remaining
   axis below is a real opening, stated as an inequality -- but nothing on the
   current tool list reaches it, and 11 rows on an 873-word body is the worst
   ratio of any park in the directory.  **Do not spend a tenth visit or a long
   search on it without a NEW mechanism first.**  If anyone does come back:
   the other three cells the ninth visit wanted screened are item 41's 873/14
   (0 position rows), the 873/17 separate-condition-locals cell (3 opcode
   rows, a residue shape this park has never had), and item 41 + K C V at
   873/46 (0 opcode rows).  Screen each in three minutes and read the WORD
   COUNT FIRST; equal length is necessary and not sufficient, so read the rows
   too before committing anything longer.

   ===================================================================
 func_s65_8002458C -- PARK.  WHAT IS KEPT, AND WHAT THE BODY BELOW MEASURES:
   873 built words against 873 target, 11 ALIGNED DIFFERENCES
   (tools/decomp/aligndiff.py; ovlverify: 12 differing masked), agent a334,
   2026-11-30.  Partition 2 register-only / 0 immediate / 5 opcode /
   4 position.  STATE 2's COLOUR BLOCK IS NOW AT 3 ROWS and its delay slot,
   its flat arm and its whole instruction order are the target's; state 3's
   block is unchanged at 8 rows.  Read the EIGHTH AGENT section at the end
   FIRST, then the SEVENTH.  The eighth measures EVERY ONE OF THE THREE FAULT
   CLASSES IN THE 11 ROWS CLOSED INDIVIDUALLY -- the `ori' into the ternary
   branch's delay slot (item 45, which REFUTES item 42), both register rows
   (item 46, which refutes their reading as an allocation fault), and zero
   opcode rows composed with item 41 -- and the reason the park is still at 11
   is that the three do not compose.  Item 50 is the arithmetic that says why,
   and item 51 names the one spelling this park has never had.  The seventh
   section remains the record of how the body got to 11 and supersedes items 32
   and 34's "no spelling can reach it" and the fifth and sixth agents'
   conclusions about which arm decides the delay slot.

   THE ONE-LINE CHANGE THAT DID IT: move the colour store *(u32 *)(c + 0xC) =
   cv; OUT of the join and INTO BOTH ARMS of STATE 2's block (item 37).  The
   SAME change in state 3 costs a word (874/22 alone, 874/17 together), because
   state 3's inner gate is a `beqz' and state 2's is a `bnez' and dbr predicts
   them opposite ways (item 38).

   PREVIOUS FIGURE, for the record: 873 / 16, batch 35/38, agents h406 / h340 /
   a315.  The FOURTH AGENT section is still the record of how the body got
   there, and supersedes the third agent's items 24 and 26.

   PREVIOUS FIGURE, for the record: 873 / 32 with three faults, batch 35,
   agent h321 -- see the THIRD AGENT section, which is still the record of
   what was tried.  Every other figure in this header
   belongs to a SUPERSEDED body: the author's was 875 / 85, the second agent's
   873 / 50, and most of the "N words / N rows" numbers below price spellings
   that were REJECTED, so do not read one as a current measurement.  Both
   earlier headers follow unchanged -- the author's 85-row breakdown and
   eleven-spelling table are still the record of what was measured first, and
   its row 1 DIAGNOSIS is overturned while its ROWS are not.  This body is the
   second agent's with TWO LINES changed, both in state 4.

   func_s65_8002458C -- PARK, 875 built words against 873 target words,
   85 aligned differences (tools/decomp/aligndiff.py).  1 member in its family
   (python3 tools/decomp/dngfam.py func_s65_8002458C), so it lands once.
   No carved sibling at ratio 0.30 or better anywhere -- dngtwin finds nothing
   at any floor -- and no resident twin either.  Every shape below came off the
   listing, off this unit's own func_s65_80024104 and func_s65_800243E4 (both
   landed, both 0 differing, and together they are the six dress blocks), off
   csrc/ovl_dng_s58.c's func_s58_8002407C, and off csrc/ovl_dng_s19.c's
   func_s19_80024050, which is the same genre of switch-driven room driver and
   is where func_8003DF74's signature comes from.

   OWNS jtbl_s65_80024048: 5 words = 5 cases + 0 pad, bound 5, 5 distinct
   targets .Ls65_800245F0 / .Ls65_80024674 / .Ls65_8002478C / .Ls65_80024D98 /
   .Ls65_8002512C for cases 0..4, with case 0 FALLING THROUGH into case 1.
   The range-check beqz lands on .Ls65_800251D8, the function's common TAIL,
   which is not a table entry -- so there is no default among the entries and
   this body carries no default label.  Checked by grep before any arm was
   written.

   WHAT IT DOES.  The 0x212 sparkle driver for this room script: tick the
   payload's +0x2A counter, then switch on the state at +0xA.  State 0
   publishes D_80025330 into the scene at +0xF4, sets the D_80082E86 mode to 6,
   whitens the D_8002536C tint record, rings it through func_800B835C over
   {0x1000340, 0x400040}, raises the D_80025384 tick and advances.  State 1
   waits on the 0x80 bit of **(u16 **)(p + 0x4), arms +0x20 to 0x14, spends one
   of the scene's +0xA6 charges, copies p[0x8] to the scene's +0xA8, zeroes
   +0x2A, records the scene's +0x2A at +0x26, calls func_s65_800243E4 and runs
   func_800B8FC8 over the two actors at +0x68 and +0x64.  States 2 and 3 are
   the burn: they tint the player prim through its -0x14 pointer, count +0x20
   down, and spawn 0x212 nodes stepped by func_s65_800244F0.  State 4 tears
   down: clears the 0x10000000 bit, greys both prims, zeroes D_80083460's +0xC
   word and the D_80082E86 mode, and raises the two 0x8000 kill bits.  The
   common tail re-tints D_8002536C twice more, at +0x2A >= 0xC and >= 0xF.

   WHAT THE RESIDUE IS, EXACTLY.  The body is word-exact apart from TWO NOPS,
   one in each colour block (target words 137 and 524).  Both are the
   load-delay slot of the volatile +0x98 read, which the TARGET fills with the
   next instruction -- the lhu 0x20($s2) feeding the colour ternary -- and
   which the BUILT version cannot fill because that load has been hoisted out
   of the arm.  Every remaining row follows from that one transform:

     * 40 rows, the two colour blocks.  gcc hoists the lhu $v0, 0x20($s2) that
       feeds the ternary condition OUT of the >= 5 / < 0xD arm into the
       dominator block that already holds that arm's lh $v1, 0x20($s2), four
       instructions and two branches earlier.  There it holds $a1 for the whole
       block, so the D_800814A8 value goes to $a0 where the target has $v1, the
       -0x14 prim pointer to $v0 where the target has $a2, and the colour
       constant to $v1 where the target has $a0.  CONFIRMED to belong to the
       condition: with a flat constant in both arms the extra load is gone and
       target word 129 is the nop it should be (847 built words, diagnostic).
     * 17 rows, the two *(u8 **)(D_800814A8 + 0x60) blocks in states 3 and 4 --
       caller-saved names only, in those same two arms, the same wake.
     * 12 rows, state 1's three argument copies.  The target fills the
       (flags & 0x80) beqz delay slot and two load-delay nops with
       addu $a0, $s2 / addu $a1, $s0 / addu $a2, $s1; the built version emits
       all three just before the call and leaves the nops, because its
       %hi(D_800814A8) pseudo takes $a1 and conflicts with the second copy --
       the target puts that %hi in $a3.
     * 3 rows, state 3's scale, register names only.
     * 2 rows, the two beqz .Ls65_800251D8 offsets, which ARE the two-word
       length difference and go with it.
     * 2 rows, the state 4 tail's -0x14 load register.

   NAMED NEXT STEP.  One transform, eleven measured spellings, none of which
   keeps the condition load in its arm.  It is NOT the volatile read: removing
   both volatile reads leaves the hoist in place.  It is NOT a missing block
   boundary: neither if (1) nor do { } while (0) moves it.  Next is
   tools/cdkgcc -da on a reduced probe of one colour block, reading .lreg and
   .greg to find which pass creates the second load -- or handing the permuter
   the colour statement alone.  Two words and 85 rows with one named cause is
   the shape a permuter run closes.

   MEASURED AND KEPT.  Every figure is built words / aligned differences on
   this function; each row is the delta from the state named beside it.

   1. THE BIGGEST FACT.  The two dress blocks whose listing reads
      sh $v0, 0x4A($s0) must still be written q = (u8 *)n + 0x20;
      *(s16 *)(q + 0x2a) = ...;  The 0x4A is combine FOLDING a q whose only use
      in that block is this one store, and the addiu goes with it.  Written as
      the folded *(s16 *)((u8 *)n + 0x4a), q loses six references,
      allocno_compare then ranks p ahead of q, and p takes $s1 with s in $s2
      where the target has s in $s1 and p in $s2 -- a rotation over all 873
      words.  A FOLDED OFFSET IN A LISTING IS NOT A SPELLING IN THE SOURCE.
          q spelling, all three blocks   884 / 148
          folded 0x4a                    890 / 243
   2. D_80083780 must be read as a SCALAR-declared struct, not off the
      tree-wide extern u8 D_80083780[].  As an incomplete array its address is
      its own quantity, gcc folds the FIRST offset into the symbol, and the
      base register holds D_80083780+0x2 with the three reads at 0/4/8 where
      the target holds D_80083780+0 and reads 0x2/0x6/0xA.  Five rows in each
      of six dress blocks.  A u8 * pointer local is NOT the fix and is far
      worse: it splits the lui and the addiu across two registers.
          UnkDngS65Pt scalar alias, field reads   876 / 111
          *(u16 *)(D_80083780 + 0x2)              876 / 141
          u8 *d = D_80083780, born after m        882 / 225
          u8 *d = D_80083780, born before m       882 / 225
   3. The prim colour store is an EXPRESSION-STATEMENT ternary with the store
      in BOTH arms.  That is what gives one -0x14 load per outer arm, one
      shared sw after the join, and the else constant in the delay slot.
          cond ? (MEM = A) : (MEM = B)              875 / 96
          MEM = cond ? A : B                        876 / 141
          MEM = cond ? A : B without the != 0       876 / 141
          MEM = cond ? A : B, if (1) wrapper        876 / 141
          cond ? (MEM = A) : (MEM = B), do-while    875 / 91
          condition through an s32 local            877 / 115
          volatile on the condition read            877 / 87
          prim-pointer local + if/else              879 / 139
          prim-pointer local + value ternary        876 / 103
          prim-pointer local + expression ternary   879 / 109
          range tests through an s32 local          876 / 100
   4. State 3's scale must be computed ONCE into its own s32 local, and that
      local must NOT be the one state 0 uses to carry p+0xA across the tick
      store.  Writing the expression twice for unk_1E and unk_1C costs SEVEN
      WORDS -- cse does not share it between the two stores.
          separate k2                    875 / 86
          k shared with state 0          875 / 96
          expression written twice       883 / 145
   5. e must not be shared between state 3 and state 4 either.
          split e / e2                   875 / 85
          one shared e                   875 / 86
   6. h = &D_80083460; as a struct-pointer local.  Same mechanism as fact 2
      with the OPPOSITE answer, and the declaration is why: D_80083460 is
      declared extern Unk80083462 D_80083460 in include/structs.h, a STRUCT,
      so the pointer local keeps the base at the symbol.  Without it the first
      reference in source order is +0xC, the base register holds
      D_80083460+0xC, and the +0xA read comes out at -0x2.
          h local             876 / 141
          direct &symbol      876 / 145
   7. D_80082E80 declared extern UnkSlot D_80082E80, with the call written
      func_8003DF74((u8 *)D_80082E80.unk_08, &D_80082E80, (s16 *)(p + 0xC), 0)
      so one materialised base serves both the +0x8 load and argument 2.
      Through extern u8 D_80082E80[] and *(u8 **)(D_80082E80 + 0x8) gcc
      materialises D_80082E80+8 for the load and then pays an
      addiu $a1, $a1, -8 to recover the base for argument 2 -- two rows at each
      of the two call sites.  Measured inside the 243 -> 148 step, not alone.
   8. The one-call conditional argument is
      func_800A56E0(func_80053EF0(4) != 2 ? 0x300 : 0x4300).  The == 2 form
      with the arms the other way round puts the wrong constant in the branch
      delay slot: two rows, measured inside the 243 -> 148 step.
   9. The four discarded reads of the scene's +0x98 are
      *(volatile u16 *)(D_800814A8 + 0x98);  -- docs/matching-levers.md:17324,
      the same field and the same idiom as func_800D1E34's.  Removing the two
      in state 2 measures 873 / 136 against 876 / 141, so they cost three words
      and buy five rows; two of those three words are the unfilled load-delay
      nops above, NOT the loads, and the target plainly has all four.
      DEVICE, labelled as one: the macro that wrapped the prim recolour is not
      recoverable, and volatile is how its discarded read survives flow.
  10. func_s65_800243E4 is called with THREE arguments here while its landed
      definition in csrc/ovl_dng_s65.c takes ONE, so this park carries a
      three-argument alias and leaves that definition alone.  MEASURED BOTH
      WAYS: widening the landed definition to (u8 *a, UnkVec *v, UnkSlot *s)
      also keeps it at 67 words / 0 differing, so either fix works.  The alias
      was chosen only because that function is a family representative the
      dispatcher replicates.
  11. func_8003DF74 is undeclared tree-wide; the signature here is
      csrc/ovl_dng_s19.c's (u8 *, UnkSlot *, s16 *, s16).

   MEASURED AND REJECTED, beyond the tables above: a volatile cast forcing
   state 1's second D_800814A8 read to reload -- 876 / 141, no change, because
   the reload is already there and only its position differs.

   NOT MEASURED: whether an explicit default: break; is free here, and the
   SVECTOR-versus-other declared type of the two func_800B8FC8 argument
   records at sp+0x20 and sp+0x28, whose four and two halfword stores are all
   the listing witnesses.

   ================  SECOND AGENT, batch 34 (h150).  WORD-EXACT NOW.  ================

   NEW FIGURE: 873 built words against 873 target, 50 aligned differences
   (ovlverify: 51 differing masked).  The park arrived at 875 / 85.  The two
   extra words are closed and 35 rows are gone.  The body below is the new one;
   the author's body is superseded, not the author's diagnosis of WHERE the
   residue is -- that was right about the blocks and wrong about the mechanism.

   THE AUTHOR'S NAMED NEXT STEP WAS RUN AND IT ANSWERED THE QUESTION.
   tools/decomp/dump.sh on a reduced probe of one colour block, reading .cse
   and .combine, overturns the park's "gcc hoists the lhu out of the arm":

     * NOTHING IS HOISTED.  cse DELETES the arm's condition load.  In .cse the
       and-with-1 reads reg:HI 81 -- the pseudo the ENTRY block's s16 gate load
       set -- so after cse there is exactly ONE load of p+0x20 in the whole
       region and it lives in the entry block.  cse_insn's lookup finds the
       identical mem:HI already in the table because the then-arm is the
       fall-through of the inner gate and therefore the SAME cse basic block
       (cse.c:8086, the block ends only at a CODE_LABEL).
     * COMBINE THEN RE-CREATES A LOAD, for the comparisons, not for the
       condition: .combine insn 12 is set reg:SI 82 (sign_extend (mem:HI ...)),
       a second reference to the same mem substituted into the sign extension.
       So the built pair is lhu-in-entry (the cse survivor, feeding the andi)
       plus lh-in-entry (combine's), and the arm has neither.
     * THE TARGET'S ARM LOAD IS A zero_extendhisi2, not a movhi.  That is what
       a u16 read promoted to int expands to when no equivalent value is
       available, and it is the shape the fix has to produce.

   THE FIX, three independent changes, each measured from the park's own body.

   12. volatile ON THE CONDITION READ is what denies cse the lookup.  cse.c:6506
       does the table lookup only when ! src_volatile, and cse.c:7226 keeps a
       volatile source out of the table, so the arm's read is forced to be its
       own zero_extendhisi2.  This is the whole of the author's row 1 of the
       85-row breakdown and it is the ONE change the eleven measured spellings
       in the park's table never made to the CONDITION as opposed to the store.
       Probe check before porting: with it, the arm's order becomes
       lhu 0x98 / lhu 0x20 / lw -0x14 / andi / beqz, which is the target's
       words 138..142 instruction for instruction.
           volatile condition read, park's store-in-both-arms   879 / 86
           park's body unchanged                                875 / 85
       On its own it is NOT an improvement.  It only pays with 13 below, which
       is why a one-change-at-a-time sweep could not find it.
   13. THE COLOUR STORE IS A VALUE TERNARY, not an expression-statement one,
       and the park's row 3 has it backwards.  The park's cond ? (MEM=A)
       : (MEM=B) evaluates the -0x14 prim-pointer load once PER ARM; the target
       has it once per OUTER arm, before the inner beqz, shared by both ternary
       arms -- target word 140 against the built's two.
           volatile cond + MEM = cond ? A : B                   877 / 76
           volatile cond + cond ? (MEM=A) : (MEM=B)             879 / 86
   14. STATE 1 IS A STATEMENT-ORDER FAULT, NOT AN ALLOCATION ONE, and this is
       the row that closes the word count.  The author's row "12 rows, state 1's
       three argument copies ... its %hi(D_800814A8) pseudo takes $a1" reads the
       symptom correctly and the cause backwards: local-alloc runs AFTER sched1
       (toplev.c:3548 against :3585), so the register cannot have caused the
       schedule.  sched1 failed to put the three argument copies in the beqz
       delay slot and the two load-delay slots, which is the +2 words, and that
       left $a1 free for the %hi.  The three statements before the call are
           A   p+0xA   increment
           B   p+0x2A  zero
           C   p+0x26 = D_800814A8's +0x2A
       and the park has them A B C.  All six orders measured, on the body that
       already had 12 and 13:
           C A B    875 / 63     <-- state 1 goes to ZERO rows
           B C A    875 / 65
           A C B    877 / 75
           C B A    876 / 75
           A B C    877 / 76     (the park's order)
           B A C    877 / 76
       C A B is the order the target's block reads bottom-up and it fills all
       three slots: addu $a0,$s2 in the beqz delay, addu $a1,$s0 after
       lhu 0xA6, addu $a2,$s1 after lbu 0x8.
   15. THE PRIM POINTER AND THE COLOUR VALUE ARE TWO LOCALS AND THE STORE IS
       ONE STATEMENT AFTER THE INNER if/else.  This is the last two words.  The
       target's single sw 0xC($a2) is reached from both outer arms with the
       same two registers, which two per-arm stores can only reach through
       jump2 cross-jumping, and cross-jumping runs after greg and so needs the
       registers to agree -- they do not.  One pseudo each makes the store one
       insn and the question disappears.
           c/cv locals, store after the if/else, C A B order    873 / 50
           same with per-block locals c2/cv2                    873 / 50
           store inside each arm, shared c/cv, C A B order      875 / 63
       The two spellings at 50 are indistinguishable, so this park keeps the
       shared pair; the split pair is equally correct and the target does not
       choose between them.

   MEASURED AND REJECTED FROM THE 873 / 50 BODY -- do not re-derive these.
       dropping the != 0 from the ternary condition          873 / 50  (free)
       (cond == 0) ? 0x80E080 : 0x709070, arms swapped       875 / 76
       the volatile 0x98 read BEFORE c = -0x14 in all four arms  875 / 61
       c and cv reused for the D_800814A8+0x60 blocks too    873 / 56
       c and cv reused for state 4's two stores only         873 / 56
       hoisting D_800814A8's +0x2A read into k before A      877 / 76  (free)
   The +0x60 result is worth keeping: the obvious unification of "every colour
   write goes through cv" is six rows WORSE, so the target does not share one
   value across the colour blocks and the +0x60 blocks.

   WHAT THE 50 ROWS ARE NOW, priced from the 873-word body.

     * 22 rows, 11 in each colour block: THE TARGET SHARES ONE
       lui %hi(D_800814A8) BETWEEN THE TWO ARMS and the built rematerialises it
       per arm.  Target word 134 is that lui, sitting in the inner gate's bnez
       DELAY SLOT, and the flat arm at word 147 reads lw %lo(D)($v0) off it.
       The built emits a high in each arm (its words 135 and 147) and in
       exchange loses the target's nop at 137 and its ori at 151, so the word
       count is unaffected -- this group cannot be found by counting words.
       For cse to share the high, the set reg (high (symbol_ref)) insn has to be
       in the DOMINATOR block: cse follows the bnez into the flat arm
       (cse.c:8150, LABEL_NUSES == 1 and a BARRIER before the label, which both
       hold here) and would then find it available.  No spelling that puts it
       there was found.  A u32 *dp = &D_800814A8 local is NOT it: that is
       lui/addiu plus lw 0($dp), a different encoding from the target's
       lw %lo(D)(reg), and costs a word.
     * 22 rows across the three D_800814A8+0x60 and state 4 blocks: caller-saved
       names only, no word delta, no instruction moved.  The target holds the
       actor pointer in $a1 where the built has $a0 or $a2, and the colour in
       $a0 where the built has $v1.  $a0 is free in the built, so the target's
       $a1 means $a0 conflicts with that range there and does not here.
     * 5 rows, state 3's scale: the target's lh $a0, 0x20($s2) and
       addiu $v1, $zero, 0x10 sit two words earlier than the built's, and the
       subu then reads $a0 against the built's $v0.  Register plus a two-word
       schedule shift, no word delta.
     * 1 row, rounding on the groups above.

   NEW NAMED NEXT STEP.  This is now a WORD-EXACT body with one named cause and
   two allocation groups, which is the shape the dispatcher's permuter closes.
   The statement to hand it is the colour block -- the eleven words from
   c = *(u8 **)(D_800814A8 - 0x14) through *(u32 *)(c + 0xC) = cv, in both
   state 2 and state 3, which are byte-identical to each other.  The specific
   question for a search is whether any spelling of those four statements puts
   the (high (symbol_ref D_800814A8)) insn in the block that holds the inner
   gate while keeping TWO lw %lo of the global, one per arm.  If it does, 22 of
   the 50 rows go with it and the +0x60 group is the author's "same wake", so it
   may follow.  Do NOT re-sweep the condition read, the ternary form or the
   state 1 order: all three are settled above with their losing scores.

   ================  THIRD AGENT, batch 35 (h321).  873 / 32.  ================

   NEW FIGURE: 873 built words against 873 target, 32 aligned differences
   (ovlverify: 35 differing masked).  The park arrived at 873 / 50.  Eighteen
   rows are gone, ONE of the two allocation groups is CLOSED OUTRIGHT, and the
   remaining 32 are three faults.  The body below is the new one and differs
   from the second agent's in TWO LINES, both in state 4.

   OWNS jtbl_s65_80024048 AND THE ARM ORDER IS NOW SETTLED BY COMPILING, not
   inferred.  jtcheck: 5 words = 5 cases + 0 pad, bound 5, 5 distinct targets,
   no disagreement.  A standalone `tools/cdkgcc -O2 -G0 -S -o out.s <copy>'
   emits the table as `.word $L28 / $L29 / $L33 / $L54 / $L72', and those five
   labels occur in the emitted text in exactly that order (asm lines 526, 565,
   666, 1175, 1516), i.e. STRICTLY ASCENDING EMITTED-ADDRESS ORDER -- which is
   what the listing's table is too (0x800245F0 < 0x80024674 < 0x8002478C <
   0x80024D98 < 0x8002512C).  So the arms are in the right order and this is a
   measurement, not a zero.  relcand: ok, 14 data symbols and 22 calls, no
   mismatch.  declcheck with --src: clean, 0 warnings.

   23. THE 22-ROW `+0x60' / STATE 4 ALLOCATION GROUP IS CLOSED, AND IT WAS NEVER
       AN ALLOCATION FAULT.  `c' -- the prim-pointer local the colour blocks
       already use -- must ALSO carry state 4's two `-0x14' dereferences.  Two
       lines, each turning `*(u32 *)(*(u8 **)(X - 0x14) + 0xC) = 0x808080;' into
       `c = *(u8 **)(X - 0x14); *(u32 *)(c + 0xC) = 0x808080;':
           park's body                                          873 /  50
           + `c' in state 4's +0x60 block                        873 /  45
           + `c' in state 4's TAIL store as well                 873 /  32
       State 4's `+0x60' block goes from eleven rows to ZERO and its tail from
       register-plus-position to position only.  The two changes are NOT
       additive-independent: the first alone is 5 rows and the second alone,
       stacked, is 13.
       **THE DISCRIMINATOR IS THAT IT MUST BE `c' AND NOT A NEW LOCAL.**  A
       FRESH pointer local at either site -- `c3'/`c4', the same two statements
       -- measures 873 / 50, i.e. NO CHANGE AT ALL, with a partition identical
       to the park's (30 register-only / 0 immediate / 6 opcode / 14 position).
       Measured three ways:
           fresh `c4' in state 4's +0x60 block                   873 /  50
           fresh `c3' in state 3's +0x60 block too               873 /  50
           fresh `c3' in state 4's tail too                      873 /  50
       So this is NOT the "one pointer local per dress site" lever and nothing
       about a pointer local is doing the work.  What pays is giving `c' MORE
       SETS AND A LONGER RANGE across the function.  The park's own rejected row
       "c and cv reused for state 4's two stores only -- 873 / 56" is the SAME
       IDEA SIX ROWS WORSE because it moved `cv' too: `cv' must NOT be shared
       (the park's +0x60 finding is confirmed -- `cv' in state 3's +0x60 block
       is 873 / 40, eight rows worse).  **`c' yes, `cv' no**, and the park's
       table had them bundled, which is why the cell that works was not in it.

   24. STATE 3's `+0x60' BLOCK IS NOT CURABLE THE SAME WAY, and I can say why
       rather than just that it is not.  Reusing `c' there is NOT MEASURABLE --
       873 / 32 with a bit-identical partition, both on top of the 45-row body
       and on top of the 32-row body.  Reading the registers says what is
       missing: the target's block uses $v0, $a0, $a1, $a2 and **never touches
       $v1**, so something is live in $v1 across it that this body does not
       have; this body uses $v0, $v1, $a0 and REUSES $a0 for the `-0x14' load
       where the target takes a fresh $a2.  That is a long-lived value absent
       from the source, not a priority question -- which is why every
       priority-shaped remedy prices flat.

   25. STATEMENT ORDER INSIDE THE `+0x60' BLOCKS IS SETTLED AND WRONG-WAY.
       Swapping the two statements (the `|=' / `&=' and the colour store) is
       worse in every combination, so the park's order is right:
           state 4's two statements swapped                      873 /  55
           state 3's two statements swapped                      873 /  57
           both swapped                                          873 /  62

   26. THE SHARED-`%hi' QUESTION: THE MECHANISM IS NOW IDENTIFIED AND NAMED, AND
       IT IS NOT WHAT THE SECOND AGENT'S NEXT STEP ASSUMED.  This is the 16-row
       group (8 in each colour block) and it is the most useful thing left here.
       The second agent asked for "any spelling that puts the
       (high (symbol_ref D_800814A8)) insn in the block that holds the inner
       gate".  Compiling both streams standalone shows the real situation:

         * THE CROSS-ARM SHARING ALREADY WORKS IN THIS BODY.  It is just
           sharing the WRONG `high'.  There are TWO independent `high' values
           in the block -- the SYMBOL's `%hi(D_800814A8)' and the CONSTANT
           0x80E080's `lui 0x80' -- and exactly one of them gets unified across
           the two arms and lifted into the gate's delay slot.
         * THE TARGET SHARES THE SYMBOL AND DUPLICATES THE CONSTANT.  Target
           0x800247A0/A4 is `bnez $v0, .Ls65_800247D8' with
           `lui $v0, %hi(D_800814A8)' in the DELAY SLOT; the then-arm's first
           insn is its own `lui $a0, 0x80' (0x800247A8) and the flat arm has a
           second one (0x800247DC), while BOTH arms reach the shared high with
           `lw $v1, %lo(D)($v0)' (0x800247AC) and `lw $v0, %lo(D)($v0)'
           (0x800247D8).
         * THIS BODY SHARES THE CONSTANT AND DUPLICATES THE SYMBOL.  Its
           `bne $2,$0,$L35' carries `li $4,0x800000' in the delay slot and each
           arm then has its own `lui $2,%hi(D_800814A8)' plus a common
           `ori $4,$4,0xe080'.
         * **THE WORD COUNT IS IDENTICAL EITHER WAY** -- one shared high plus
           two oris against two highs plus one shared ori -- which is exactly
           why the park could not find this group by counting words, and it is
           also why there is no "one word short" signal to chase.

       So the question to answer is no longer "how do I get a high into the
       dominator" but **"how do I stop the CONSTANT 0x80E080's high being the
       unified one, so the SYMBOL's is"**.  Both are unified by the same cse
       follow-jumps walk (cse.c:8139/8150 -- LABEL_NUSES == 1 and a BARRIER
       before the label, which hold in BOTH streams: in this body `$L35' is
       preceded by the `j $L38' that closes the then-arm and is the `bne''s only
       user), and only one can have the single delay slot.
       Two spellings measured against that question, both REJECTED:
           hoist `c = *(u8 **)(D - 0x14)' into the dominator of
             both colour blocks                                 869 /  55
           `cv = ...' FIRST in all four arms, before `c'         871 /  65
       The hoist is the instructive failure: it DOES put the symbol's high in
       the dominator -- the emitted block drops to ONE `lui %hi' and ONE
       `lw %lo' -- but cse then walks into the flat arm and deletes that arm's
       reload too, so each colour block loses TWO words (hence 869, four short)
       where the target keeps one `lw %lo' per arm.  **The target needs the
       high shared and the loads NOT shared, and a plain hoist cannot separate
       them.**  Do not repeat it.

   MEASURED AND REJECTED FROM THE 873 / 32 BODY -- do not re-derive these.
       fresh pointer local at any of the three `-0x14' sites   873 /  50
                                                              (from the PARK's
                                                              body: no change,
                                                              identical
                                                              partition)
       `c' reused in state 3's +0x60 block                     873 /  32
                                                              (from the 32-row
                                                              body: NOT
                                                              MEASURABLE)
       `cv' reused in state 3's +0x60 block                    873 /  40
       the two +0x60 statements swapped (either/both blocks)   873 /  55/57/62
       `cv' assigned before `c' in all four colour arms        871 /  65
       `c' hoisted to the colour blocks' dominator             869 /  55

   WHAT THE 32 ROWS ARE, priced from the 873-word body.

     * 16 rows, 8 in each colour block (target words 134..152 and 521..539):
       the shared-`%hi'-versus-shared-constant inversion of item 26.  No word
       delta, no instruction missing, and the whole group is derivative of ONE
       decision about which of two `high' values owns the gate's delay slot.
     * 8 rows, state 3's `+0x60' block (target words 713..728): caller-saved
       names only, no word delta, nothing moved.  Item 24 says what is missing
       -- a value the target keeps live in $v1 across the block.
     * 5 rows, state 3's scale (target words 605..610): the target's
       `lh $a0, 0x20($s2)' and `addiu $v1, $zero, 0x10' sit TWO WORDS EARLIER
       than this body's and the `subu' then reads $a0 against this body's $v0.
       Register plus a two-word schedule shift, no word delta.  UNTOUCHED by
       this run -- see the next step.
     * 2 rows, state 4's tail (target word 773): `lw $a2, -0x14($a0)' one slot
       earlier than this body's.  The REGISTER is now correct ($a2 both sides,
       which it was not before item 23); only the position differs.
     * 1 row, rounding on the groups above.

   NEW NAMED NEXT STEP, in the order I would take them.
     1. STATE 3's SCALE, 5 rows, and it is the cheapest thing left because
        NOBODY HAS TOUCHED IT.  Both earlier agents listed it and neither swept
        it.  `k2 = (0x10 - *(s16 *)(p + 0x20)) * 0x300 + 0xC00;' needs its two
        operand insns emitted two words earlier; by the settled LUID tie-break
        that means a LOWER LUID, i.e. earlier in source.  On the sibling park
        func_s63_80024D58 this exact shape -- an insn emitted at the wrong slot
        with every order of the surrounding statements measuring FLAT -- was
        cured by SPLITTING THE SUBEXPRESSION INTO ITS OWN STATEMENT, which is
        what changes RTL order when statement order cannot.  Try
        `k = 0x10 - *(s16 *)(p + 0x20);' then `k2 = k * 0x300 + 0xC00;' (with a
        local that is NOT one of the two already in play -- fact 4 above forbids
        sharing state 0's).
     2. STATE 3's `+0x60' BLOCK, 8 rows: find the value the target holds in $v1
        across it.  Not a priority sweep -- every priority-shaped change prices
        flat (item 24).
     3. THE COLOUR BLOCKS, 16 rows, reframed by item 26.  The search question
        for a permuter run is now specific: **a spelling in which the two arms'
        0x80E080 constants are NOT cse-equivalent while the two arms'
        D_800814A8 references ARE.**  Note the two colour blocks are
        byte-identical to each other, so whatever closes one closes both.

   ASSUMPTIONS, marked as such.  I re-derived nothing from the listing except
   the colour block's two gate bounds (`slti 0x9' / `slti 0x5' at 0x80024794
   and 0x8002479C -- they match the park's `< 9' and `>= 5' exactly) and the
   state-4 register map.  Every one of facts 1-15 above is taken on trust, and
   the only pass I have ESTABLISHED in this section is cse's cross-arm
   unification, which I read off two standalone compiles rather than off a
   `-da' dump: I have NOT established via `.cse' or `.combine' which insn cse
   actually unifies, only which one survives into the emitted stream.  A
   single-function probe would settle it and I did not build one.

   ================  FOURTH AGENT, batch 35 (h406).  873 / 16.  ================

   NEW FIGURE: 873 built words against 873 target, 16 aligned differences
   (ovlverify: 18 differing masked), partition 2 register-only / 0 immediate /
   6 opcode / 8 position.  The park arrived at 873 / 32.  TWO of the three
   faults are CLOSED OUTRIGHT and so is the state-4 tail; the whole residue is
   now the two colour blocks.  The body below is the new one and differs from
   the third agent's in FOUR places: state 3's `k2' statement moved, state 3's
   `+0x60' block rewritten, state 4's tail reordered, and the now-unused
   `u8 *e2;' declaration dropped (bit-identical, measured).

   EVERY FIGURE BELOW IS FROM THE REAL UNIT.  The sweep ran on the
   one-function probe (`onefunc.py'), whose baseline reproduced the park
   exactly (873 / 32, identical partition), and all three winning changes were
   then re-measured on the spliced `ovl_dng_s65.c': 32 -> 27 -> 18 -> 16,
   identical to the probe at every step.

   29. STATE 3's SCALE, 5 ROWS, CLOSED -- AND **NOT** BY THE SPLIT THE THIRD
       AGENT NAMED.  Its next step said to try
       `k = 0x10 - *(s16 *)(p + 0x20);' then `k2 = k * 0x300 + 0xC00;'.  That
       split alone does nothing.  What pays is MOVING THE `k2' STATEMENT ABOVE
       THE THREE `0xFF' BYTE STORES, and once it is moved the split is inert:
           park's order (k2 after the three 0xFF stores)        873 / 32
           k2 moved above the three 0xFF stores                 873 / 27  <-- kept
           split into a fresh `k3', k3 above the stores         873 / 27  (same
                                                               partition --
                                                               the split is
                                                               INERT)
           split, both statements above the stores              873 / 27  (same)
           `k3 = *(s16 *)(p + 0x20);' above, subtract later     873 / 27  (same)
           split into a fresh `k3', both statements left below  873 / 32  (no
                                                               change at all)
           split reusing state 0's `k', below the stores        873 / 39
           split reusing state 0's `k', above the stores        873 / 39
       Four distinct cells reach 27 with a BIT-IDENTICAL partition, so the
       statement's POSITION is the whole fault and the subexpression's shape is
       not part of it.  The target says so directly: 0x80024F00/04 are
       `lh $a0, 0x20($s2)' and `addiu $v1, $zero, 0x10' sitting BEFORE the three
       `sb $v0, 0xE/0xD/0xC($a3)' at 0x80024F08..0x80024F10, with the `subu' at
       0x80024F14 after them -- the load and the constant fill the slots in
       front of the stores.  **And park fact 4 still holds**: reusing state 0's
       `k' is 12 rows worse than a fresh local, so the "its own local" rule was
       right; it is the position that nobody varied.

   30. STATE 3's `+0x60' BLOCK, 9 ROWS, CLOSED -- AND IT NEEDED A **PAIR**, SO A
       ONE-AT-A-TIME SWEEP PROVABLY CANNOT REACH IT.  Two changes:
         (a) state 3's actor pointer must be the SAME local as state 4's -- `e',
             not `e2';
         (b) its `-0x14' dereference must go through `c', exactly as item 23 did
             for state 4.
           park's body                                          873 / 32
           (b) alone -- `c' in state 3's +0x60 block             873 / 32  (NOT
                                                               MEASURABLE,
                                                               confirming the
                                                               third agent)
           (a) alone -- one shared `e'                           873 / 24  (but
                                                               with EIGHT
                                                               opcode rows
                                                               where the park
                                                               has six)
           (a) + (b) together                                   873 / 18  <-- kept
           (a) + (b) + the colour value through a fresh `cv3'    873 / 34  (+2 w)
           (a) + the colour value through `cv'                   875 / 28  (+2 w)
       On top of fact 29's 27-row body the pair reads 27 -> 18.  **PARK FACT 5
       IS RETRACTED AS A CONCLUSION AND KEPT AS AN OBSERVATION.**  It says "e
       must not be shared between state 3 and state 4 either -- split e / e2
       875 / 85, one shared e 875 / 86".  That measurement is reproducible and
       the one-row penalty was real ON THAT BODY; from a body with the
       `+0x60' dereference routed through `c' the sign INVERTS and sharing is
       worth nine rows.  Its proof stands; its rule does not.

       **AND ITEM 24's STATED REASON IS FALSE -- RETRACTED WITH ITS PROOF
       STANDING.**  Item 24 says "the target's block uses $v0, $a0, $a1, $a2 and
       **never touches $v1**, so something is live in $v1 across it that this
       body does not have ... a long-lived value absent from the source".  The
       listing contradicts it: 0x800250BC is `lui $v1, (0x10000000 >> 16)' in
       the `beqz $a1' delay slot and 0x800250C8 is `or $v0, $v0, $v1', so the
       target touches $v1 twice inside the block -- it is the `|= 0x10000000'
       constant, which this body has as well.  Item 24's MEASUREMENT (reusing
       `c' alone is not measurable) is correct and reproduced above; its
       diagnosis was built on a misread register map, and the fault was an
       allocation one after all -- just one that needed `e''s range extended
       before `c''s extra set could be seen.

   31. STATE 4's TAIL, 2 ROWS, CLOSED.  `c = *(u8 **)(D_800814A8 - 0x14);' must
       come BEFORE the `*(volatile u16 *)(D_800814A8 + 0x98);' read, not after
       it.  The target emits `lw $a2, -0x14($a0)' at 0x800251A0 and the volatile
       `lhu $v0, 0x98($a0)' at 0x800251A4; a volatile MEM is never reordered by
       sched, so the source order IS the emitted order and this row was a pure
       source-order fault.
           park's order (volatile read first)                   873 / 18
           `c' assigned first, then the volatile read           873 / 16  <-- kept
           volatile read moved AFTER the store                  873 / 18
           `c' hoisted above `h = &D_80083460;'                 873 / 46
           volatile first and `c' hoisted above `h'             873 / 32
       Note the colour arms already have `c' before the volatile read, so this
       is the one site where the park was inconsistent with itself.

   32. THE COLOUR BLOCKS' 16 ROWS: THE MECHANISM IS **NOT cse**, IT IS **dbr**,
       AND THE SOURCE-LEVEL SEARCH SPACE IS CLOSED.  Item 26 attributes the
       shared-`high' inversion to "the same cse follow-jumps walk
       (cse.c:8139/8150)".  **That is wrong, and the dumps say so outright.**  I
       built the single-function probe item 26's own assumptions section says it
       did not build and read `rtl', `cse', `cse2', `combine', `regmove',
       `sched', `greg', `jump2' and `dbr' for one colour block:

         * IN `.jump2' -- i.e. after cse, cse2, combine, sched1, reload, sched2
           and jump2 have all run -- **BOTH ARMS STILL HAVE THEIR OWN COPY** of
           the constant's high.  The then-arm has `insn 2249 (set (reg a0)
           (const_int 8388608))' and the else-arm (code_label 353) has
           `insn 2253 (set (reg a0) (const_int 8388608))'.  cse unified nothing.
         * IN `.dbr' the else-arm's `insn 2253' has been MOVED INTO THE INNER
           GATE'S DELAY SLOT -- it is printed inside the `sequence' with
           `jump_insn 319' -- and the then-arm's `insn 2249' is simply GONE
           (`note 338' now points straight at `insn 322').  So the sharing is
           `dbr''s: `fill_eager_delay_slots' takes the FIRST insn of one thread
           into the slot and `redundant_insn' then deletes the other thread's
           identical copy.
         * **WHICH of the two `high' values gets shared is therefore decided by
           WHICH INSN sched1/sched2 EMITTED FIRST IN THE ARM**, and that is
           decided by `adjust_priority':

               ;; insn[2249]: priority = 1   <- NOT boosted
               ;; insn[ 322]: priority = 1   -> boosted, prints (7f000001)
               ;; insn[ 325]/[337]/[339]     -> boosted, print (7f000001)

           `insn 2249' sets `cv', and `birthing_insn_p' (sched.c:2513 in
           scratch/gcc-src/cdk-gcc-b18) returns `reg_n_sets[i] == 1' only when
           `bb_live_regs[offset] & bit' -- `cv' is set six times in this
           function, so the constant's high is the ONE unboosted insn in the
           arm, it lingers in the ready list to the last pick, and the backward
           scheduler **emits it FIRST**.  `insn 322', the symbol's high, is
           single-set and boosted, so it is emitted later.  `dbr' then takes the
           constant.  The target needs the reverse.

       **WHY NO SPELLING OF THE COLOUR STATEMENT CAN DO IT.**  To emit the
       symbol's high first, `insn 322' would have to be the lingerer -- i.e.
       the `(high (symbol_ref D_800814A8))' pseudo would have to have MORE THAN
       ONE SET, or not be live at that point.  Both are properties of a
       compiler-generated pseudo that C cannot address: the only way to give
       that `high' a second set is to have it computed in two places into one
       pseudo, which means it must live in the arms' DOMINATOR -- and the park
       already measured the only hoist that puts it there at 869 / 55, four
       words short, because cse then deletes the far arm's `lw %lo' too.
       ELEVEN further spellings were measured from the 873 / 16 body and NOT ONE
       moves a single row:
           per-block `cv' / `cv2'                               873 / 16  (same
                                                               partition)
           `if'/`else' on `cv' in the then-arm                   873 / 16  (same)
           the ternary condition through a fresh `k3' local      873 / 16  (same)
           `cv = 0x80E080;' then `if (cond) cv = 0x709070;'      873 / 16  (same)
           `((...) != 0) ? (cv = A) : (cv = B)'                  873 / 16  (same)
           the else-arm's constant via a per-block temp          873 / 16  (same)
         and these COST WORDS:
           arms swapped, `(... == 0) ? 0x80E080 : 0x709070'      875 / 42
           the volatile 0x98 read before `c' in all four arms    875 / 29
           `cv = 0x80E080;' hoisted into the dominator           875 / 23
           store duplicated into both ternary arms, no `cv'      879 / 41
           store duplicated via `if'/`else', no `cv'             879 / 41
           store in both ternary arms + a shared join store      879 / 45
           the then-arm's constant via a per-block temp          875 / 42
           both arms' constants via per-block temps             875 / 42
       The last three re-price park item 15 from a clean body: duplicating the
       store is **+6 words**, not the +2 the park estimated.

       **NEW NAMED NEXT STEP FOR THIS GROUP, and it is narrow and it is not a
       colour-statement sweep.**  The question is: what statement can be put in
       the ARMS' DOMINATOR (between `if (gate1) {' and `if (gate2)') that
       materialises `(high D_800814A8)' there and NOTHING ELSE -- no `lw %lo',
       because the moment the loaded VALUE is available in the dominator cse
       deletes both arms' reloads and the block loses two words.  The park's
       `u32 *dp = &D_800814A8' is `lui'+`addiu' and costs a word; the `c' hoist
       is the 869 / 55 failure.  Everything cheaper has to come from the
       DECLARATION of D_800814A8 (`extern u32 D_800814A8;' in
       include/structs.h), and **that is a tree-wide prototype-shaped change and
       therefore the dispatcher's call, not an agent's** -- see the loud note in
       my hand-back.  Do NOT sweep the colour statement again; the eighteen
       spellings in this park and the third agent's table have exhausted it.

   WHAT THE 16 ROWS ARE, priced from the 873-word body.

     * 16 rows, 8 in each colour block (target words 134..152 and 521..539):
       item 32.  No word delta, no instruction missing, one `dbr' decision.
       The two blocks are byte-identical to each other, so whatever closes one
       closes both.
     * Nothing else.  State 3's scale, state 3's `+0x60' block and state 4's
       tail are all at ZERO rows.

   CHECKS RUN.  `aligndiff': 873/873, 16 rows, partition 2/0/6/8.  `ovlverify':
   18 differing (masked).  `declcheck.py s65 --src <copy>': clean, 0 warnings.
   Unit gate over `ovl_dng_s65.c': 5 definitions, 0 stubs, 5 names, 5 rows, the
   four committed siblings all at `0 differing',
   `func_s65_8002458C' asserted present in the defined-body name set, and the
   differential against committed `csrc/ovl_dng_s65.c' shows NO committed body's
   row moved and this body as the only addition.
   **JUMP TABLE RE-SETTLED BY COMPILING, because a zero is not proof for a table
   owner and I changed statements inside three arms.**  A standalone
   `tools/cdkgcc -O2 -G0 -Iinclude -Ipsyq/include -Icsrc -S -o out.s <copy>'
   emits `.rdata' / `.align 3' / `.word $L28 / $L29 / $L33 / $L54 / $L72', and
   those five labels occur in the emitted text at lines 526, 565, 666, 1175 and
   1516 -- STRICTLY ASCENDING emitted-address order, which is what the listing's
   table is (0x800245F0 < 0x80024674 < 0x8002478C < 0x80024D98 < 0x8002512C).
   Five words, five distinct targets, no disagreement; identical to the third
   agent's reading, so the arm order is unchanged and still correct.

   ASSUMPTIONS, marked as such.  Facts 1-22 and item 23 are taken on trust; I
   re-derived only state 3's scale window (0x80024EFC..0x80024F2C), state 3's
   `+0x60' block (0x800250A4..0x800250F0), state 4's tail (0x80025180..0x800251AC)
   and the colour block (0x8002478C..0x800247F0) off the listing.  The passes I
   have ESTABLISHED in this section are sched1's boost (from `.sched' plus
   `birthing_insn_p' in the compiler source) and `dbr''s delay-slot fill plus
   redundant-insn deletion (from `.jump2' against `.dbr').  I have NOT
   established which pass splits the `const_int 8446080' into the
   `8388608' + `ior 57472' pair -- it is absent from `.regmove' and present in
   `.sched', so it runs between them, and I did not pin it down.

   ================  FIFTH AGENT, agent-h340, batch 38.  873 / 16.  ================

   FIGURE UNCHANGED: 873 built words against 873 target, 16 aligned differences
   (ovlverify: 18 differing masked), partition 2 register-only / 0 immediate /
   6 opcode / 8 position.  THE BODY BELOW IS UNCHANGED from h406's and I moved
   no rows.  Reproduced twice -- parksplice into the real unit and a
   tools/decomp/onefunc.py standalone -- 873/16 both ways.

   WHAT THIS SESSION ADDS: item 32's closure is REFUTED BY MEASUREMENT, its
   "whatever closes one closes both" is REFUTED, its named next step rests on a
   claim about the DECLARATION that is wrong twice, and the 16 rows are ONE
   decision per block rather than a group of four kinds.

   ==== ITEM 32's RULING-OUT SENTENCE, AND IT IS WRONG TWICE

   Item 32 ends: "Everything cheaper has to come from the DECLARATION of
   D_800814A8 (`extern u32 D_800814A8;' in include/structs.h), and that is a
   tree-wide prototype-shaped change and therefore the dispatcher's call, not an
   agent's."

   1. IT IS NOT TREE-WIDE AND NEVER WAS.  A unit-local `__asm__' alias gives any
      declared type for one unit with no effect outside it, and THIS PARK'S OWN
      declared-symbol block at the end of this header ALREADY DOES EXACTLY
      THAT, two lines from the end:
      `extern UnkDngS65Pt D_80083780p __asm__("D_80083780");'.  Facts 2, 6 and 7
      are all built on that device.  So the axis was never the dispatcher's
      call.
   2. BUT THE DECLARATION IS THE WRONG AXIS ANYWAY.  Facts 2 and 6 are about a
      symbol used as an ADDRESS, where the declared type decides whether the
      first offset folds into the symbol.  `D_800814A8' is used as a VALUE:
      `*(u8 **)(D_800814A8 - 0x14)' offsets the LOADED WORD, not the symbol.  So
      no declared type changes `lui %hi' + `lw %lo', and the whole next step
      pointed at a lever that cannot reach this residue.
      MARKED AS A READING, NOT A MEASUREMENT -- I did not compile an alias cell.

   ==== THE CLOSURE IS REFUTED: THE OTHER SIDE OF THE SAME TIE WAS NEVER TRIED

   Item 32's "WHY NO SPELLING OF THE COLOUR STATEMENT CAN DO IT" rests on
   needing the `(high (symbol_ref D_800814A8))' pseudo to have more than one set
   or not be live -- i.e. it only ever considered making the SYMBOL's high
   UNBOOSTED.  The tie has two sides.  The untried side is to make the
   CONSTANT's set BOOSTED, which needs ITS pseudo single-set.  `cv' cannot be
   single-set while a shared join store reads it -- but the FLAT ARM's constant
   can be, if that arm stores directly.

   MEASURED, from the 873/16 body: ternary arm keeps `cv' and gains its own
   store, flat arm stores the literal, the shared join store removed, in BOTH
   colour blocks:

       873 / 16   the body below, as parked
       876 / 32   that cell

   +3 words, so it is NOT a landing.  BUT THE DBR DECISION MOVES, AND THAT IS
   THE RESULT: target word 134, `lui $v0, %hi(D_800814A8)' in the inner gate's
   delay slot, NOW MATCHES.  State 2's `lui' insert/delete pair is GONE and its
   `lui 0x80' row degrades from an OPCODE row to a REGISTER row.  So a source
   change DOES reach which of the two highs owns the delay slot, item 32's
   MECHANISM is confirmed, and its CLOSURE is wrong.

   ==== AND "WHATEVER CLOSES ONE CLOSES BOTH" IS REFUTED BY THE SAME CELL

   Item 32 and the third agent both say the two colour blocks are
   byte-identical to each other so whatever closes one closes both.  In that
   cell STATE 2's `lui' pair closed and STATE 3's DID NOT -- rows
   `- 521 lui $v0, %hi(D_800814A8)' and `+ 523 lui v0,0x0' survive, with state
   3 also keeping its own `+ 536 lui v0,0x0'.  The blocks are identical in
   SOURCE and not equivalent in CONTEXT.  Price both, every time.

   ==== THE 16 ROWS ARE ONE DECISION PER BLOCK, NOT FOUR KINDS

   Grouped by address, each colour block contributes exactly four things and
   three of them are downstream of the first:
     one `lui' insert/delete PAIR          -- the displaced high (2 position)
     `ori' against `nop' at 137 / 143      -- the load-delay slot fill (2 opcode)
     `ori' against `lui 0x80' at 149 / 148 -- the same displacement (1 opcode)
     the volatile +0x98 read's DESTINATION  -- $v0 ours, $v1 target (1 register)
   Times two blocks, that is the stated 2 / 0 / 6 / 8 exactly.  The 8 position
   rows are NOT a second fault; they are the same displacement the 6 opcode rows
   are.

   ==== WHICH PASS DECIDES -- CHECKED, AND IT IS SCHED1 OR EARLIER

   The dispatcher asked for this because `adjust_priority's boost is sched1-only
   and does not reach a sched2-decided fault.  Read out of `.sched' for the
   first colour block, the constant's high is ALREADY FIRST IN BOTH ARMS at
   sched1: then-arm insn 2249 before insn 322, flat arm insn 2253 before insn
   356.  So the order is set at or before sched1 and NOT at sched2, and item 32
   is on the right pass.  Also read from `.sched', and worth having: the
   then-arm's `cv = 0x80E080' is the ternary arm gcc HOISTS above the comparison
   (insns 2249 / 2250), with `cv = 0x709070' conditional below the branch
   (2251 / 2252) -- the `jump.c:927' behaviour this park's own fact 3 records.

   ==== RULED OUT BY READING, SO DO NOT SPEND A MEASUREMENT ON IT

   The OUTER gate's sense with the arm bodies exchanged -- the brief's "check
   which arm is the `then'" one-character cell, which none of the four tables
   contains.  It cannot be right: the target's fall-through at 0x800247A8 is the
   TERNARY arm and its `bnez $v0, .Ls65_800247D8' already has that sense, which
   this body matches.  Inverting makes the flat arm the fall-through and
   relocates both blocks.

   ==== NEW NAMED NEXT STEP, AND IT IS NARROW

   The question is now "a SINGLE-SET pseudo for the flat arm's 0x80E080 at ZERO
   word cost".  The +3 words in the cell above are two duplicated
   `sw $a0, 0xC($a2)' plus one `j'.  The target has ONE `sw' reached from both
   outer arms, which jump2 can only produce by CROSS-JOINING the two copies, and
   that needs both arms' `sw' to agree on registers.  In the measured cell they
   do not: `sw v1,12(a2)' against `sw a0,12(a2)'.  So the cell to run is the
   store duplicated in BOTH arms with the two arms' value and pointer pseudos
   forced into the same registers.  Park item 15 asserts that cannot be done --
   but item 15 was priced on the 873/50 body with two other faults live, so by
   this park's own rule that a figure measured against a body with a live fault
   is not a price, IT IS DUE A RE-MEASUREMENT FROM THE 16-ROW BODY.  h406's
   eighteen colour-statement spellings are not wasted; they all kept `cv'
   multi-set, which is the one thing that has to change.

   ==== CELLS I MEASURED (each restored to byte-identical before the next)

   | spelling                                              | words | rows |
   |-------------------------------------------------------|-------|------|
   | the body below, as parked                             |  873  |  16  |
   | `cv = 0x80E080;' FIRST in the two FLAT arms only      |  873  |  16  |
   |   -- h406 measured `cv' first in ALL FOUR arms at     |       |      |
   |      871/65; the flat-arm-only variant is INERT, the  |       |      |
   |      control that shows the boost dominates source    |       |      |
   |      order here                                       |       |      |
   | flat arm stores the literal, ternary arm stores `cv', |  876  |  32  |
   |   shared join store removed, both blocks              |       |      |
   |   -- the `lui %hi' reaches the delay slot in STATE 2  |       |      |

   ==== WHAT THIS SWEEP HELD CONSTANT

   `c', the volatile reads, the `+0x60' blocks, state 3's scale, state 4's tail
   and every one of facts 1-31 are untouched in every cell.  I varied ONLY where
   the colour value is stored and how many sets its pseudo has.  I did NOT
   measure a declaration alias for D_800814A8, and I did NOT try to force the
   two arms' store registers to agree, which is the named next step.

   ==== ASSUMPTIONS AND WHAT I HAVE NOT ESTABLISHED

   Facts 1-31 are taken on trust; I re-derived only the colour block's row
   grouping off `aligndiff' and the sched1 insn order off `.sched'.  The pass I
   have ESTABLISHED is that the arms' internal order is fixed at or before
   sched1.  NOT ESTABLISHED: `reg_n_sets' for `cv' as a counter (I read the
   boost's effect, not the count); which pass splits the constant into
   0x800000 plus the `ori' -- the same gap h406 reports; and whether the
   `ori'-against-`nop' slot fill at 137 / 143 is gcc's or gas's.

   PROTOTYPE / ARITY / ALIAS / const / WIDTH: I touched NONE and added no shared
   struct field.  `func_s65_800243E4_3', `D_80083780p' and func_8003DF74's
   signature are carried unchanged.

   OWNS jtbl_s65_80024048 -- unchanged by this run.  I added, removed, reordered
   and re-gated no arm.  h321's and h406's standalone-compile reading
   (`.word $L28 / $L29 / $L33 / $L54 / $L72', strictly ascending emitted-address
   order) stands and was NOT re-run by me, because the body did not reach 0.  It
   MUST be re-run before this body is ever landed.

   ==== GATE (agent-h340, 2026-11-27)

   ovlverify over all FIVE definitions in the unit copy, named literally on the
   command line.  cfuncs describe_functions: 5 definitions; describe_stubs: 0
   stubs, so nothing is subtracted; `func_s65_8002458C' asserted present in that
   DEFINITION list by name.  5 names, 5 rows, four at 0 differing:
   func_s65_8002405C 42/0, func_s65_80024104 184/0, func_s65_800243E4 67/0,
   func_s65_800244F0 39/0, and func_s65_8002458C 873 words / 18 differing masked
   (16 aligned).  EXIT STATUS READ DIRECTLY, NOT THROUGH A PIPELINE: ovlverify
   exits 1, accounted for ENTIRELY by the parked body's non-zero count -- the
   captured output contains no refusal, no stub message and no traceback (grep
   count 0).  relocheck NOT RUN (needs a build).

   ================  SIXTH AGENT, agent-a315, 2026-11-30.  873 / 16.  ================

   FIGURE UNCHANGED: 873 built words against 873 target, 16 aligned differences
   (ovlverify: 18 differing masked), partition 2 register-only / 0
   immediate/displacement / 6 opcode / 8 position.  THE BODY BELOW IS UNCHANGED
   and I moved no rows.  Reproduced twice -- `parksplice.py' into the real unit
   and a `tools/decomp/onefunc.py' standalone -- 873/16 both ways, and the
   standalone's partition is bit-identical to the unit's.

   WHAT THIS SESSION ADDS, in order of worth:

     1. THE SYMBOL's `%hi' CAN BE PUT IN THE GATE's DELAY SLOT AT ZERO WORD
        COST.  Item 32's corollary and docs/matching-levers.md:65569's closing
        paragraph both say it cannot.  **THEY ARE REFUTED BY MEASUREMENT** --
        see item 33.
     2. AND THAT BASIN IS NEVERTHELESS CAPPED, FOR A REASON THAT IS STRUCTURAL
        AND NOT A SPELLING.  Item 34 is the proof; it is the first argument in
        this park that rules the group out on the TARGET's register map rather
        than on a sweep coming back empty.
     3. ALL FIVE MECHANICAL SWEEPS RUN ON THE 16-ROW BODY FOR THE FIRST TIME
        (item 35).  Five agents have worked this park and none of them is
        recorded as having run them from HERE.  All five are empty.
     4. 45 new cells in five families this park has never varied (item 36).

   33. `dp = &D_800814A8;' IN THE ARMS' DOMINATOR PUTS `lui %hi(D_800814A8)' IN
       THE INNER GATE's DELAY SLOT AT 873 WORDS -- TARGET WORD 134 MATCHES.
       The park's own rejected row reads "A `u32 *dp = &D_800814A8' local is NOT
       it: that is lui/addiu plus lw 0($dp), a different encoding from the
       target's `lw %lo(D)(reg)', and costs a word."  **That is true of a `dp'
       inside the ARM and false of a `dp' in the DOMINATOR**, and the park never
       tried the second.  The cell, both colour blocks, with `u32 *dp;' added to
       the local block:

           if (*(s16 *)(p + 0x20) < 9)
           {
               dp = &D_800814A8;
               if (*(s16 *)(p + 0x20) >= 5)
               {
                   c = *(u8 **)(*dp - 0x14);
                   *(volatile u16 *)(*dp + 0x98);
                   cv = ((*(volatile u16 *)(p + 0x20) & 1) != 0) ? 0x709070 : 0x80E080;
               }
               else
               {
                   c = *(u8 **)(*dp - 0x14);
                   *(volatile u16 *)(*dp + 0x98);
                   cv = 0x80E080;
               }
               *(u32 *)(c + 0xC) = cv;
           }

           the body below, as parked          873 / 16   2 reg /0/ 6 op / 8 pos
           `dp' in both colour dominators     873 / 28  16 reg /0/ 4 op / 8 pos
           `dp' inside the ARMS instead       873 / 16   BIT-IDENTICAL to parked
                                              (cse propagates `dp' away before
                                              life_analysis, so nothing of it
                                              survives into flow)
           seven declared types for `dp'      873 / 28  all BIT-IDENTICAL to
             (u8*, s32*, u16*, void*, u8**,             each other; the cast
              s16*, u32*)                               folds, the type is inert

       **WHY IT IS FREE.**  `&D_800814A8' expands (read off `.rtl') to TWO
       pseudos, not one in place:
           (insn 136 (set (reg:SI 136) (high:SI (symbol_ref "D_800814A8"))))
           (insn 137 (set (reg:SI 135) (lo_sum:SI (reg:SI 136) (symbol_ref ...))))
       `dp''s only uses are the two arms' MEMs, so combine folds the `lo_sum'
       into each MEM and **insn 137 -- the `addiu' -- is deleted**; the emitted
       dominator block holds the `lui' alone, `fill_simple_delay_slots' takes it
       as the insn immediately before the `bnez', and each arm reads
       `lw %lo(D_800814A8)($dp)'.  That is target words 134 and 136 instruction
       for instruction.  The two OPCODE rows item 32 attributes to the displaced
       `high' are GONE in this cell (4 opcode rows against the parked 6).
       **So "no spelling can reach it" was wrong: the lever is the DOMINATOR,
       which neither agent varied, and it is worth two opcode rows for free.**

   34. BUT THE CROSS-ARM `high' CAN NEVER GET `$v0', AND THAT IS WHY ITEM 33 IS
       A DEAD BASIN RATHER THAN THE LANDING.  All 16 of its register rows are
       ONE allocation decision: this cell emits `lui $a1, %hi(D)' where the
       target has `lui $v0, %hi(D)', and every later row in the block is
       downstream of that ($v1-for-$v0 on the loaded value, and so on).  The
       reason is readable off the target:

           0x80024798  beqz $v0, .Ls65_800247F0
           0x8002479C  slti $v0, $v1, 0x5     <- the GATE value, in $v0
           0x800247A0  bnez $v0, .Ls65_800247D8
           0x800247A4  lui  $v0, %hi(D_800814A8)   <- REUSES $v0, in the slot

       The gate's `slti' result is live from 0x8002479C into the `bnez'.  A
       pseudo set BEFORE the `bnez' and read in both arms therefore CONFLICTS
       with it, and greg must give it something other than `$v0' -- `$a1' here.
       The target's `lui' is in `$v0' only because it was allocated INSIDE an
       arm, where `$v0' is free, and `dbr' moved it into the slot afterwards
       (dbr runs after greg).  **So the target's `high' is a PER-ARM pseudo, and
       any source that makes it live across the arms gets the shape right and
       the register wrong.**  That is not a priority question and no wrapper,
       pair, width or partition reaches it: `devsweep' on the item-33 body found
       one 3-row wrapper (`do { } while (0)' around `*(volatile u16 *)(*dp +
       0x98);', 28 -> 25) and nothing closer, so the basin's floor is well above
       16.

       **AND THE OTHER SIDE OF THE TIE IS NOW CLOSED BY READING THE EXPANSION,
       NOT BY A SWEEP.**  To keep the `high' per-arm AND first in the arm it must
       lose `adjust_priority''s boost, i.e. `reg_n_sets' of its dest must exceed
       1.  Item 32 asserts a compiler-generated `(high)' pseudo has one set "by
       construction"; the `.rtl' quoted in item 33 is the evidence for the one
       case that looked like an exception -- the ADDRESS form `&D_800814A8' also
       gives the `high' a dest of its own (`reg 136'), with the `lo_sum' writing
       a DIFFERENT pseudo (`reg 135').  So even the address spelling cannot hand
       the `high' a second set, and the "dead second set is free because
       life_analysis runs before combine" lever has no handle here.
       And the CONSTANT's side needs `reg_n_sets[cv] == 1', which the ternary
       makes impossible: the target itself writes `$a0' three times per block
       (0x800247A8 `lui 0x80', 0x800247CC `lui 0x70', 0x800247DC `lui 0x80'), so
       the target's `cv' is multi-set too and the boost asymmetry is NOT a
       source difference in how many times the colour variable is assigned.

   35. ALL FIVE MECHANICAL SWEEPS, RUN ON THE 873/16 BODY, ARE EMPTY.  Each one
       re-measured the parked body as its own baseline and read 16 rows /
       873 words, so these are scoped to THIS body and not inherited:
           devsweep    284 statements, 15 names, 4544 candidates/round
                                                        no wrapper helps
           refsweep    15 names, 5682 insertion points  no cancelled pair helps
           stmtsweep   3 movable assignments            no safe move helps
           partsweep   partitions of the same-expression locals
                                                        no partition helps
           widthsweep  every declared width, every local
                                                        no width change helps
       devsweep's round-0 negative is the mechanical form of item 36's do-while
       table and supersedes the park's older "neither `if (1)' nor
       `do { } while (0)' moves it", which was measured on the 875/85 body.

   36. 45 CELLS IN FIVE FAMILIES THIS PARK HAS NEVER VARIED.  Every one was
       measured on the one-function probe with a BASELINE CANARY every four to
       six cells; all eleven canaries read 873 / 16, so no number here is a
       parallelism artefact.  All negative.

       (a) VOLATILE ON THE OTHER MEMS.  The park only ever put `volatile' on the
           `+0x98' read and the ternary condition.  `true_dependence' and
           friends short-circuit when BOTH mems are volatile, so the subsets are
           a real axis:
               `c = *(u8 *volatile *)(D - 0x14);'  all 4 arms   874 / 36
               `c = *(u8 **)(*(volatile u32 *)&D_800814A8 - 0x14);'
                                                   all 4 arms   876 / 56
               the join store `*(volatile u32 *)(c + 0xC) = cv;' 873 / 16 INERT
               both of the first and third together              874 / 36
           And the two park facts RE-PRICED from this body, both confirmed:
               `+0x98' read made NON-volatile                    870 / 38
               ternary condition read made NON-volatile          871 / 45
           (so park item 12's volatile condition read is still carrying its
           weight on the CURRENT body, not only on the 875/85 one).

       (b) STATEMENT ORDER RESTRICTED TO ONE ARM KIND.  Every order cell in this
           park moved all four arms together, which hides a sign difference
           between the ternary arm and the flat arm:
               `+0x98' read after `cv', THEN arms only           875 / 51
               `+0x98' read after `cv', FLAT arms only           873 / 16 INERT
               `+0x98' read after `cv', all four                 875 / 51
               `+0x98' read before `c', THEN arms only           873 / 16 INERT
               `+0x98' read before `c', FLAT arms only           875 / 29
               `cv' first, THEN arms only                        871 / 49
           Two of those six are BIT-INERT, which is the useful part: the
           then-arm does not care whether `c' or the `+0x98' read comes first,
           so that axis is settled and no further cell on it is worth a compile.

       (c) do-while AT FOUR GRANULARITIES, and ONE OF THEM TELLS YOU WHY THE
           BARRIER READING IS WRONG HERE:
               `do { c = ...; } while (0);'      then 876/47  flat 876/22
                                                 both 877/45
               `do { <all three statements> } while (0);'
                                                 then 873/16  flat 873/16
                                                 both 873/16  ALL BIT-INERT
               `do { } while (0);' EMPTY, before `c = ...'
                                                 then/flat/both 873/16 INERT
               `do { *(volatile u16 *)(D + 0x98); } while (0);'  all 4  875/35
               `do { cv = ...; } while (0);'      then 874/35  flat 876/22
           **The `sched_analyze_insn' loop-note BARRIER is NOT operative in this
           function.**  If it were, wrapping the whole arm body would pin the
           arm's first insn at the block head and change the schedule; it is
           bit-identical instead, and the EMPTY wrapper is bit-identical at
           every placement.  What the one-statement wrapper buys is
           `flow.c:2128''s loop_depth weighting of the references INSIDE it,
           which is why only the cells that wrap a PROPER SUBSET of the arm move
           at all -- and all of those cost words.

       (d) A BARE `__asm__("")' FULL SCHEDULING BARRIER (docs/matching-levers.md
           :34707), measured as a DIAGNOSTIC and rejected on words:
               head of the THEN arms                             875 / 27
               head of the FLAT arms                             875 / 29
               head of both                                      877 / 39
               after `c = ...', both                             877 / 39
               after the `+0x98' read, both                      877 / 45
           Two words every time, and the entry's own explanation covers it: the
           barrier is an insn `reorg' cannot put in a delay slot, so
           `fill_eager_delay_slots' duplicates the thread's first insn instead.
           **A barrier at the head of an arm whose gate's delay slot is the
           thing you are trying to win costs the word it was meant to buy.**

       (e) THE LOADED VALUE AS A NAMED MULTI-SET LOCAL, aimed at unboosting the
           `lw %lo' insn (325) rather than the `high' -- the derivation says
           that would make the `high' the last pick and therefore the arm's
           first emitted insn:
               fresh `o2 = (u8 *)D_800814A8;'  THEN arms only    873 / 16 INERT
               fresh `o2'                      FLAT arms only    873 / 16 INERT
               fresh `o2'                      all four          873 / 20
               fresh `o2' for the `-0x14' deref only             873 / 20
               fresh `o2' for the `+0x98' read only              873 / 20
               reusing state 1's `o'           then 873/36  flat 873/26
                                               all four 873/40
           The derivation is therefore WRONG somewhere -- `o2' in all four arms
           is genuinely multi-set and the delay slot still holds the constant's
           high (checked on the row dump: `- 134 lui $v0, %hi' survives).  I did
           NOT establish which of its steps fails; the honest statement is that
           unboosting 325 is measured not to move the delay slot, and the
           reason is not established.

       (f) GATE AND TERNARY SHAPE:
               INNER gate inverted, arm bodies exchanged          875 / 45
               ternary arms swapped, `(... == 0) ? A : B'         875 / 42
               `cv = 0x80E080;' in the arms' dominator,
                 flat arm's assignment DROPPED                    875 / 23
               same, flat arm's assignment KEPT                   875 / 23
           The first of those settles by MEASUREMENT what the fifth agent ruled
           out by reading for the OUTER gate: the inner gate's sense is right.

   WHAT THE 16 ROWS ARE -- UNCHANGED, and the fifth agent's grouping stands.
   Per colour block: one `lui' insert/delete PAIR (2 position), `ori' against
   `nop' at 137/143 (2 opcode), `ori' against `lui 0x80' at 149/148 (1 opcode),
   and the `+0x98' read's destination, $v0 ours against $v1 target (1 register).
   Times two blocks, 2 / 0 / 6 / 8.

   NEW NAMED NEXT STEP, AND IT IS A DIFFERENT QUESTION FROM THE LAST FIVE.
   Items 33 and 34 together turn the group into a single arithmetic statement:
   the target's delay-slot `lui' is a PER-ARM pseudo in `$v0' that `dbr' lifted,
   and sched1 emits a per-arm `high' first only if it is the arm's UNBOOSTED
   insn.  Both halves are now measured shut from C -- the `high' pseudo cannot
   be given a second set (item 34's `.rtl' reading) and `cv' cannot be made
   single-set (the target's own three writes to `$a0' prove it is not).  So the
   next step is NOT another spelling of the colour statement, and it is NOT the
   declaration axis the fourth agent named (the fifth agent already showed
   `D_800814A8' is used as a VALUE).  What is left, and is NOT measured:
     1. THE ITEM-33 BASIN's OWN FLOOR, which I did NOT reach.  Composing items
        33 and (e) -- `dp' in both dominators AND the two arms' `-0x14' /
        `+0x98' references routed through a fresh multi-set `o2 = (u8 *)*dp;' --
        is the best cell in that basin and the ONLY one whose then-arm `lw %lo'
        matches the target on its DESTINATION register:
            `dp' in both colour dominators                 873 / 28
                                                           16 reg /0/ 4 op /8 pos
            + `o2' in all four arms                        873 / 20   <-- best
                                                           8 reg /0/ 4 op /8 pos
            + `o2' for the `-0x14' deref only              873 / 20  same
            + reusing state 1's `o' instead of `o2'        873 / 40
            arms referencing `D_800814A8' DIRECTLY instead
              of `*dp' (dp still in the dominator)         873 / 28  BIT-IDENTICAL
              -- so cse shares the dominator's `high' into the arms whichever
              way the arm is spelled, and the `*dp' spelling is inert
            `dp' assigned in the dominator AND in the arms 873 / 28  BIT-IDENTICAL
        At 873 / 20 the whole residue is 8 register rows (all of them item 34's
        `$a1'-for-`$v0' on the shared `high'), the 4 `ori'/`nop' opcode rows and
        the flat arm's 8-row `lw %lo'/`ori' transposition.  Item 34 says the 8
        register rows cannot move, so 20 is close to that basin's floor and the
        floor is ABOVE the parked 16 -- which is why the body below is kept.
        **But 20 rows with the delay slot CORRECT is a different residue from 16
        rows with it wrong, and it is the one a permuter has never seen.**
     2. The item-33 body's rows against `refsweep'/`partsweep', which I launched
        and which had not finished when I handed back -- `devsweep' on it reached
        25 (see item 34), so that body is NOT exhausted.

   WHAT THIS SWEEP HELD CONSTANT.  Facts 1-32 and items 23-32 are untouched in
   every cell.  `c', `e', `k2', state 3's `+0x60' block, state 4's tail, state
   1's C-A-B order and the three `0xFF' store positions are byte-identical in
   all 45 cells; I varied ONLY (a) which mems are volatile, (b) statement order
   WITHIN a colour arm, (c)-(d) wrappers and barriers inside a colour arm,
   (e) whether the loaded `D_800814A8' value is a named local, (f) the two gate
   and ternary senses, and (33) where the symbol's address is materialised.
   I changed NO prototype, NO arity, NO alias, NO declared width and NO shared
   struct field; `func_s65_800243E4_3', `D_80083780p' and `func_8003DF74''s
   signature are carried unchanged.

   ASSUMPTIONS AND WHAT I HAVE NOT ESTABLISHED.  Facts 1-32 are taken on trust.
   What I have ESTABLISHED: the two-pseudo expansion of `&SYM' (read off
   `.rtl'); that combine deletes the `lo_sum' when `dp''s only uses are MEMs
   (read off the word count, 873, and the emitted `lw %lo'); the sched1 pick
   order and boost flags for the first colour block's then-arm and flat-arm
   blocks (read off `.sched': 322/325/337/339 boosted at 7f000001, 327/334 at
   priority 2, 2249/2250 at priority 1, and the pick sequence
   T-9:2249 T-8:322 T-7:325 T-6:2250 T-5:334 T-4:337 T-3:327 T-2:339 T-1:341);
   and that `(set reg93 (const_int 8446080))' is split into 2249 + 2250 by
   sched1's OWN `try_split' call at `sched.c:4999', which is the gap both the
   fourth and fifth agents report -- so the split is sched1's, and `reg_n_sets'
   was computed on the UNSPLIT insn, which is why both halves inherit `cv''s
   six-set count.  NOT ESTABLISHED: why (e)'s multi-set loaded value does not
   move the delay slot, and whether the `ori'-against-`nop' slot fill at 137 is
   gcc's or gas's (still open from the fifth agent).

   OWNS jtbl_s65_80024048 -- unchanged by this run.  I added, removed, reordered
   and re-gated no arm, and the body is byte-identical to h406's/h340's, so
   h321's and h406's standalone-compile reading of the table stands and was NOT
   re-run.  It MUST be re-run before this body is ever landed.

   GATE (agent-a315, 2026-11-30).  `parksplice.py' into
   scratch/azure-dng/agent-a315/ovl_dng_s65.c reported "873 words, 16 aligned
   differences" on the splice itself; `aligndiff.py' on that copy: 873/873,
   16 rows, partition 2/0/6/8; `ovlverify.py' on that copy:
   "func_s65_8002458C: target 873 words, candidate 873 words, 18 differing
   (masked)".  The `onefunc.py' standalone reproduces both numbers and the
   partition exactly.  csrc/ is unmodified.  NOT a landing.

   ================  SEVENTH AGENT, agent-a334, 2026-11-30.  873 / 11.  ================

   NEW FIGURE: 873 built words against 873 target, 11 aligned differences
   (ovlverify: 12 differing masked), partition 2 register-only / 0 immediate /
   5 opcode / 4 position, 11 independent and 0 branch displacements.  The park
   arrived at 873 / 16.  **STATE 2's COLOUR BLOCK IS CLOSED DOWN TO 3 ROWS**
   and target word 134 -- `lui $v0, %hi(D_800814A8)' in the inner gate's delay
   slot -- MATCHES, as do the whole of state 2's flat arm and every other word
   of that block.  State 3's block is byte-identical to the park's and is the
   remaining 8 rows.

   THE BODY BELOW differs from h406/h340/a315's in ONE place: state 2's colour
   store is in BOTH ARMS instead of at the join.  Nothing else moved.

   37. THE COLOUR STORE BELONGS IN THE ARMS, NOT AT THE JOIN -- AND IN STATE 2
       IT IS FREE, BECAUSE jump2 CROSS-JOINS THE TWO COPIES.

           if (*(s16 *)(p + 0x20) >= 5)
           {
               c = *(u8 **)(D_800814A8 - 0x14);
               *(volatile u16 *)(D_800814A8 + 0x98);
               cv = ((*(volatile u16 *)(p + 0x20) & 1) != 0) ? 0x709070 : 0x80E080;
               *(u32 *)(c + 0xC) = cv;          <-- moved in here
           }
           else
           {
               c = *(u8 **)(D_800814A8 - 0x14);
               *(volatile u16 *)(D_800814A8 + 0x98);
               cv = 0x80E080;
               *(u32 *)(c + 0xC) = cv;          <-- and here
           }
                                                <-- join store DELETED

           the park's body (store at the join)            873 / 16   2/0/6/8
           store in both arms, STATE 2 only               873 / 11   2/0/5/4  <-- KEPT
           store in both arms, STATE 3 only               874 / 22
           store in both arms, BOTH states                874 / 17   (10 indep)
           both states, store of the LITERAL (no `cv')    876 / 32
           state 3 only, flat arm stores the literal      875 / 23
           state 3 only, then arm stores the ternary      874 / 17
           state 3 only, both arms store the literal      875 / 23
           state 3 only, ternary replaced by if/else
             with a direct store in each inner arm        876 / 26
           state 3 only, own `cv3' variable, join store   873 / 11  BIT-IDENTICAL
             (so the colour variable's SET COUNT is not the lever -- see 39)

       **WHY IT IS FREE.**  Three stores exist in the source (two in state 2's
       arms, one in state 3's join).  `jump_optimize's cross-jumping merges
       state 2's two `sw $a0, 0xC($a2)' copies back into ONE at the join label,
       because both arms route the value through the SAME local `cv' and
       therefore agree on `$a0'.  THE PARK'S OWN REJECTED ROW IS WRONG ABOUT
       THIS: item 15 and h406's table price "store duplicated into both arms"
       at +6 words (879/41), but those cells duplicated it inside the TERNARY's
       two arms with no `cv', so the two copies used different registers and
       cross-jumping could not fire.  The fifth agent's named next step --
       "the cell to run is the store duplicated in BOTH arms with the two arms'
       value and pointer pseudos forced into the same registers" -- is exactly
       right, and routing both through `cv' is how you force it.  The control is
       in the table: the same duplication WITHOUT `cv' is 876/32 and reads
       `sw v1,12(a2)' against `sw a0,12(a2)'.

       **WHY IT MOVES THE DELAY SLOT.**  The store in the arm is the block's
       deepest insn (`priority()' is a FORWARD depth, so the store's priority is
       3 against the loads' 2 and the constant halves' 1); it is picked first,
       and the memory anti-dependences it carries against the arm's three loads
       take them out of the initial ready list.  `actual_hazard' then blocks one
       load for a cycle, the `ori' is picked while it is blocked, and the whole
       flat arm comes out as
           lui %hi / lw %lo / lui 0x80 / lw -0x14 / lhu 0x98 / ori / sw
       which is the TARGET's flat arm instruction for instruction.  `dbr' then
       takes its first insn -- the symbol's `%hi' -- into the gate's delay slot
       and `redundant_insn' deletes the then-arm's copy.  Read off `.sched' for
       the state-2 flat arm: insn[1390] (the sw) priority 3, 1377/1384 (the two
       loads) 2, 2265/2266 (lui/ori) 1, and the trace
       `blocking insn 1384 for 1 cycles, now 2266'.

   38. WHY THE SAME CHANGE COSTS A WORD IN STATE 3, AND IT IS **dbr's BRANCH
       PREDICTION**, NOT A DIFFERENCE IN THE BLOCKS.  This is the mechanism
       behind the fifth agent's "identical in SOURCE and not equivalent in
       CONTEXT", which nobody had named.

       `fill_eager_delay_slots' (reorg.c) asks `mostly_true_jump'; with
       `prediction > 0' it fills from the TARGET thread and otherwise from the
       FALL-THROUGH thread.  `mostly_true_jump' ends in
           case EQ: return 0;    case NE: return 1;
       ("EQ tests are usually false and NE tests are usually true").

         * STATE 2's inner gate is `bnez $v0, .Ls65_800247D8' -- NE -> 1 ->
           dbr fills from the TARGET thread, which is the FLAT arm, whose first
           insn item 37 has just made the symbol's `%hi'.  MATCHES.
         * STATE 3's inner gate is `beqz $v0, .Ls65_80024DE4' -- EQ -> 0 ->
           dbr fills from the FALL-THROUGH thread, which is the TERNARY arm,
           whose first insn is still `lui $a0, 0x80'.  The flat arm then keeps
           its own `lui %hi' and that is the +1 word.

       So **only ONE arm decides the delay slot, and which arm it is is decided
       by the branch opcode.**  For state 2 it is the flat arm (fixed); for
       state 3 it is the ternary arm (not fixed).  The target emits `beqz'
       there too, so the gate's sense is NOT the lever -- inverting it is also
       excluded by the fifth agent's reading and by the sixth agent's 875/45.

       Both `rare_destination' escapes in `mostly_true_jump' are shut here
       (both threads reach a CODE_LABEL within a few insns, so
       `rare_fallthrough - rare_dest == 0'), and `own_thread_p' returns 1 for
       the fall-through because no referenced CODE_LABEL sits at its head.
       NOTE FOR THE RECORD, NOT A RECOMMENDATION: this compiler DOES have
       `__builtin_expect' (c-decl.c:3304, expr.c:8570, rtl.def:761's EXPECT,
       `condjump_expect_p' at jump.c:3230), and it is read FIRST in
       `mostly_true_jump', so it would flip state 3's prediction.  It is a
       device with no business in this source and it also sets
       `current_function_uses_expect', which changes jump.c:188's cross-jumping
       for the WHOLE function -- i.e. it would break item 37.  I did not
       measure it.

   39. THE STATE-3 THEN-ARM's ORDER IS A PROVEN IMPOSSIBILITY FOR ANY SPELLING
       OF THE COLOUR CONSTANT.  This is the hard result of this session and it
       replaces item 32's "the source-level search space is closed" (asserted)
       and item 34's `.rtl' argument (true but about the wrong half).

       sched1 is a BACKWARD list scheduler, so EMITTED FIRST = PICKED LAST.
       `priority()' (sched.c:1455) is the longest path from the BLOCK HEAD --
       `priority(insn) = max over LOG_LINKS of priority(pred) + insn_cost(pred)
       - 1' -- so giving an insn more CONSUMERS does nothing and only a
       PREDECESSOR chain raises it.  `adjust_priority' then raises a birthing
       insn to LAUNCH_PRIORITY = 0x7f000001 (sched.c:189).

       In the then arm, `cv = 0x80E080' is hoisted above the comparison
       (jump.c:927) as ONE `(set reg93 (const_int 8446080))' and sched1's own
       `try_split' (sched.c:4999) splits it into HI = `(set reg93 (const_int
       8388608))' and LO = `(set reg93 (ior reg93 57472))'.  Then:

         * LO's ONLY dependence predecessor can be HI.  `sched_analyze_insn'
           gives a SET of reg93 that READS reg93 a dependence on
           `reg_last_sets[93]' (= HI) and on `reg_last_uses[93]', which HI's own
           set has just cleared.  Nothing else in the arm touches reg93.
         * `insn_cost(HI) = 1' -- `movsi_internal2' alternative 0 is
           `type "move"', which matches no `define_function_unit' in mips.md.
           So **priority(LO) = priority(HI) + 1 - 1 = priority(HI), EXACTLY**.
           Confirmed in every `.sched' I read: `insn[2249]: priority = 1' and
           `insn[2250]: priority = 1', and the same for 2253/2254, 2255/2256,
           2265/2266.
         * `birthing_insn_p' returns the SAME verdict for both halves: same
           `SET_DEST' pseudo, so the same `reg_n_sets', and reg93 is live at
           both `adjust_priority' calls (LO itself reads reg93, so LO's
           `sched_note_set' leaves it live when `schedule_insn(LO)' hands HI to
           `adjust_priority').  So the pair is boosted together or not at all.
         * Therefore the two halves differ only in `INSN_LUID', and LO's is
           exactly one greater.  HI becomes ready the instant LO is scheduled
           and wins the very next comparison it enters.  **THE PAIR IS ALWAYS
           PICKED CONSECUTIVELY** unless an insn of strictly greater rank is
           ready in between -- and in these blocks everything of greater rank
           (the boosted insns and the priority-2 loads) is ready from the first
           pick and is picked before LO anyway.

       The target's then arm needs HI at position 2 and LO at position 8 -- six
       picks apart.  So **no spelling of the colour statement reaches it**, and
       the two obvious escapes are shut as well:
         * making `cv' single-set boosts BOTH halves, which puts them at picks
           1-2 (the fifth agent's 876/32 and item 37's 876/32 cells);
         * giving LO a second predecessor needs an insn between HI and LO that
           READS `cv' and sits at depth >= 2.  Enumerated and all shut: a dead
           store reading `cv' is deleted by flow before sched1; a two-name
           cancelled pair (`s += cv; s -= cv;') is folded away by combine
           (:3488, before sched1 at :3548) and is in any case inert because
           `cv' is dead there; a single-name pair survives as a no-op
           `(set cv cv)' but its only predecessor is `cv's previous setter and
           `insn_cost' of a move is 1, so its depth is 1 and LO stays at 1.
           Depth only grows through a LOAD (cost 2) or imul/idiv, and a load
           writing `cv' destroys the colour while a load reading `cv' as an
           address is a real memory reference and a word.

   40. **`schedule_select's POTENTIAL-HAZARD RULE, WHICH CLOSES THE SIXTH
       AGENT's OPEN THREAD.**  Item 36(e) measured "the loaded value as a named
       multi-set local" as BIT-INERT and said "the derivation is therefore WRONG
       somewhere ... I did NOT establish which of its steps fails".  Here is the
       step, read straight off the dump.

       Unboosting the `lw %lo' DOES work: with `o2 = D_800814A8;' in the two
       flat arms, `.sched' prints `insn[1366]: priority = 1' where the parked
       body has it boosted, and the `rank_for_schedule' sort then puts the
       constant's HI ahead of it on the `INSN_LUID' tie-break:
           ;; ready list at T-4: 2253 (1) 1366 (1), now 2253 1366
       and the very next line is
           ;; insn 1366 has a greater potential hazard, now 1366 2253
       `SCHED_SORT' is not the last word: `schedule_select' (sched.c, called
       from schedule_block when MAX_BLOCKAGE > 1) walks the TOP PRIORITY GROUP
       and moves the insn with the largest `potential_hazard' to `ready[0]'.
       A load has a non-zero potential hazard and a `lui'/`ori' has zero, so
       **AT EQUAL `INSN_PRIORITY' A LOAD ALWAYS BEATS A NON-LOAD, whatever the
       LUIDs say.**  That is why every "unboost the load" cell in item 36(e)
       measured inert, and it is a general correction to this project's model of
       sched1: the LUID tie-break only decides between insns of the same
       hazard class.

   41. ITEM 34 CONFIRMED FROM THE DUMP, NOT FROM THE LISTING -- the item-33
       dominator basin really is a CONFLICT problem and no priority lever
       reaches it.  I rebuilt the 873/20 body (`dp = &D_800814A8;' in both
       colour dominators + `o2 = (u8 *)*dp;' in all four arms; reproduced
       exactly, 873/20, 8/0/4/8) and read `.greg':
           ;; 172 conflicts: 80 93 169 172 2 29
       with NO `preferences:' line for 172.  Pseudo 172 is state 2's
       `(high (symbol_ref "D_800814A8"))'.  The conflict with HARD REGISTER 2
       is the gate's `slti' quantity, exactly as item 34 argued; 169 holds $v1,
       93 (`cv') holds $a0, 80 holds $s2, so `find_reg's ascending scan reaches
       5 = $a1.  And $v0 can never be freed there: MIPS defines no
       `REG_ALLOC_ORDER', so local-alloc's `find_free_reg' scans ascending and
       SOME block-local quantity of the dominator always holds $v0 while a
       cross-arm pseudo is live across the branch.  **Item 34 stands, with
       evidence.**

       For the record, the item-33 basin composed with item 37 on state 3
       (`dp' in state 3's dominator AND the store in state 3's two arms, with
       state 2 as kept) measures **873 / 14, partition 10 register / 0 / 4
       opcode / 0 POSITION** -- word-exact and structurally complete, with the
       whole residue in registers and the two `ori'/`nop' pairs.  It is three
       rows worse than the body below so it is NOT parked, but it is a residue
       of a kind this park has never produced and it is the one I would hand a
       permuter after the body below.  The cell:
           state 3: `dp = &D_800814A8;' between `if (p20 >= 7) {' and
           `if (p20 < 0xD)', arms read `*dp', store in both arms through `cv'.
           `dp' in state 3's dominator WITHOUT the per-arm store   873 / 17
                                                                  9/0/4/4

   42. WHY THE LAST TWO ROWS OF STATE 2 ARE A **reorg** FAULT, NOT A SPELLING.
       State 2's residue is now exactly three rows:
           X 137  ori a0,a0,0xe080      against  nop
           X 143  nop                   against  ori $a0, $a0, 0xE080
           R 150  lhu v0,152(v0)        against  lhu $v1, 0x98($v0)
       The target has the `ori' in the inner `beqz's delay slot and a gas
       load-delay `nop' after the `lw %lo'; we have the `ori' filling the
       load-delay slot and a gas `nop' in the branch slot.  Same words, same
       count, two rows.

       The target can do it because its `ori' is the insn IMMEDIATELY BEFORE the
       `beqz', so `fill_simple_delay_slots's backward scan takes it on its
       second trial.  Ours is four insns earlier, and **the two VOLATILE reads
       in between poison the scan**: `resource_conflicts_p' (reorg.c) begins
           if ((res1->cc && res2->cc) || (res1->memory && res2->memory)
               || ... || res1->volatil || res2->volatil) return 1;
       so once `mark_referenced_resources' has set `needed.volatil' for the
       `+0x98' read or the ternary's condition read, EVERY later candidate
       conflicts and the scan finds nothing.  (The intervening loads are
       rejected for a second, independent reason: mips.md's `define_delay' for
       `type "branch"' requires `dslot == no', and `dslot' is yes for
       `load,xfer,hilo,fcmp'.)
       Getting the `ori' adjacent to the branch is a sched1 question, and item
       39 is the proof that it is shut.  Row 150 is downstream of the same
       order.

   43. CELLS I MEASURED ON THE NEW 873/11 BODY (each restored to byte-identical
       before the next, parked body as a canary every four to six cells).

       | spelling                                               | words | rows |
       |--------------------------------------------------------|-------|------|
       | the body below, as parked                              |  873  |  11  |
       | state 3 only, own `cv3' variable for the colour         |  873  |  11  |
       |   -- BIT-IDENTICAL, so the colour variable's set count   |       |      |
       |      is not the state-3 lever (see item 39)              |       |      |
       | `+0x98' read before `c', THEN arm of state 2 only       |  873  |  11  |
       |   -- BIT-IDENTICAL (re-confirms 36(b) on this body)      |       |      |
       | `+0x98' read before `c', BOTH state-2 arms              |  873  |  12  |
       | `+0x98' read AFTER the store, both state-2 arms         |  875  |  25  |
       | state 2's `+0x98' read made NON-volatile                |  871  |  19  |
       | state 2's ternary condition read made NON-volatile      |  872  |  21  |
       | both of those                                           |  870  |  21  |
       |   -- park fact 12 and the `+0x98' volatile are still     |       |      |
       |      carrying their weight on THIS body, measured        |       |      |
       | `o2 = D_800814A8;' in the two flat arms (36(e) again)    |  873  |  16  |
       |   -- BIT-IDENTICAL to the OLD body; item 40 is why       |       |      |
       | `cv = *(volatile u16 *)(D + 0x98);' (the discarded read  |  873  |  16  |
       |   assigned to `cv', aimed at an output dependence that   |       |      |
       |   would lift the `lui's priority to 2), all four arms    |       |      |
       |   -- BIT-IDENTICAL to the old body, and `.sched' shows   |       |      |
       |      the destination detached: 2257/2258 still priority 1 |     |      |
       | cross-value merge of the LOADED WORD into `cv'           |  877  |  45  |
       |   (`cv = (s32)D_800814A8; c = *(u8 **)((u32)cv - 0x14);  |       |      |
       |    *(volatile u16 *)((u32)cv + 0x98); cv = <colour>;')   |       |      |
       |   -- the two loads then ANTI-depend on the colour's      |       |      |
       |      `lui', leave the initial ready list, and the whole  |       |      |
       |      block re-orders.  16r/11i/2o/16p                    |       |      |
       | `dp' in both colour dominators + `o2' in all four arms   |  873  |  20  |
       |   -- a315's item-33 basin, reproduced exactly, 8/0/4/8   |       |      |

   44. MECHANICAL SWEEPS, RUN TWICE: on the NEW 873/11 body below, and on the
       873/20 item-33 body (the sixth agent's unfinished item 2).  Each tool had
       its own `AZURE_SCRATCH', and every run re-measured its own baseline and
       printed the right one, so none of these is contaminated.

       ON THE 873/11 BODY BELOW -- ALL FIVE EMPTY, scoped to THIS body:
           refsweep    15 names, 5697 insertion points   no cancelled pair helps
           devsweep    285 statements, 15 names,
                       4560 candidates/round             no wrapper helps
           stmtsweep   3 movable assignments             no safe move helps
           partsweep   partitions of same-expression
                       locals                            no partition helps
           widthsweep  every declared width, every
                       local                             no width change helps
       All five reported `base 11 rows, 873/873 words' and `final 11 rows'.

       ON THE 873/20 ITEM-33 BODY: devsweep is NOT empty -- it takes it
       20 -> 19 -> 18 with TWO `if (p)' duplicated arms around
       `o2 = (u8 *)*dp;' (one in each colour block).  `p' is the function's
       FIRST PARAMETER, so this is NOT the uninitialised-condition hazard the
       brief warns about; the devices are legal.  But 18 is still seven rows
       worse than the body below, so the basin stays closed and the finds are
       recorded rather than parked.  (That answers the sixth agent's open
       item 2 for devsweep; its refsweep on the same body was still running when
       I handed back and had printed nothing.)

   WHAT THE 11 ROWS ARE, priced from the 873-word body.
     * STATE 2 (target words 134..152): 3 rows -- items 42 and 39.  Everything
       else in that block, including the delay slot, is the target's.
     * STATE 3 (target words 521..539): 8 rows -- the park's old fault,
       unchanged, and item 38 is why item 37 does not reach it.
     * Nothing else.  State 3's scale, state 3's `+0x60' block and state 4's
       tail are still at ZERO rows.

   NEW NAMED NEXT STEP, in the order I would take it.
     1. **GIVE THE PERMUTER THIS BODY.**  It has never seen a body where state
        2's colour block is word-for-word the target's; the residue is now 3
        rows in one block and 8 in a block that is source-identical to it.  Also
        import the 873/14 cell in item 41 -- 0 position rows, 10 register rows.
     2. The one axis items 38-39 leave open: a source change that makes STATE
        3's TERNARY ARM, not its flat arm, start with the symbol's `%hi'.  By
        item 39 that cannot come from the colour statement.  It would have to
        come from the arm's OTHER insns -- i.e. from making the `lw %lo' or the
        `-0x14' load the arm's last pick, which item 40 says the
        potential-hazard rule defends.  I believe this is shut too but I have
        not proved it.
     3. Not worth a compile: anything that re-prices the colour statement
        (items 32, 36 and 39 have now exhausted it three independent ways), the
        gate senses (sixth agent's (f)), the volatile subsets (36(a)), the
        do-while granularities (36(c)) or a bare `__asm__("")' (36(d)).

   WHAT THIS SWEEP HELD CONSTANT.  Facts 1-32 and items 23-36 are untouched in
   every cell.  `c', `e', `k2', `o', `h', state 3's `+0x60' block, state 4's
   tail, state 1's C-A-B order, the three `0xFF' store positions, both volatile
   reads and the ternary's shape are byte-identical in all of them.  I varied
   ONLY (37) where the colour STORE lives, (38/41) where the symbol's address
   is materialised in state 3, and (40) whether the loaded value is a named
   local.  I changed NO prototype, NO arity, NO alias, NO declared width and NO
   shared struct field; `func_s65_800243E4_3', `D_80083780p' and
   `func_8003DF74''s signature are carried unchanged.  I added no typedef.

   ASSUMPTIONS AND WHAT I HAVE NOT ESTABLISHED.  Facts 1-32 and items 23-36 are
   taken on trust except where named above.  What I have ESTABLISHED from the
   compiler's own source and dumps: `priority()' is a forward depth from the
   block head (sched.c:1455); `insn_cost' of `movsi_internal2' alt 0 is 1;
   LO's and HI's priorities are equal and their boost verdicts identical;
   `schedule_select's potential-hazard override (item 40, with the dump line);
   `mostly_true_jump's EQ/NE rule and that it is what separates state 2 from
   state 3 (item 38); `resource_conflicts_p's `volatil' short-circuit and
   mips.md's `dslot' attribute (item 42); and pseudo 172's hard-$v0 conflict
   with no preferences line (item 41).  NOT ESTABLISHED: how the TARGET's state-3
   ternary arm comes to emit the symbol's `%hi' first -- item 39 says it cannot
   be the colour statement, so something else in that arm must be the last pick
   in the original build, and I did not find it.  Also still open from the fifth
   and sixth agents: whether the `ori'-against-`nop' fill at 137 is gcc's or
   gas's (item 42 answers it: at 137 it is GAS filling a load-delay slot, and at
   143 in the target it is gcc's `reorg').

   OWNS jtbl_s65_80024048 -- **RE-VERIFIED BY COMPILING, because I changed
   statements inside two arms of a table owner's switch.**  A standalone
   `tools/cdkgcc -O2 -G0 -Iinclude -Ipsyq/include -Icsrc -S' of the spliced unit
   copy emits `.rdata' / `.align 3' / `.word $L28 / $L29 / $L33 / $L54 / $L72',
   and those five labels occur in the emitted text at lines 526, 565, 666, 1175
   and 1516 -- STRICTLY ASCENDING emitted-address order, which is what the
   listing's table is (0x800245F0 < 0x80024674 < 0x8002478C < 0x80024D98 <
   0x8002512C).  Five words, five distinct targets, no disagreement; identical
   to h321's and h406's readings.  I added, removed, reordered and re-gated no
   arm.

   GATE (agent-a334, 2026-11-30).  `parksplice.py' into
   scratch/azure-dng/agent-a334/ovl_dng_s65.c reported "873 words, 11 aligned
   differences" on the splice itself; `aligndiff.py --breakdown' on that copy:
   873/873, 11 rows, partition 2/0/5/4, 11 independent / 0 branch displacement,
   and NO `SYMBOL MISMATCH' line (checked because this residue is on `%hi'/`%lo'
   lines, which `aligndiff' masks).  `ovlverify.py' over all FIVE definitions in
   that copy, named literally: func_s65_8002405C 42/0, func_s65_80024104 184/0,
   func_s65_800243E4 67/0, func_s65_800244F0 39/0 and func_s65_8002458C
   873 words / 12 differing (masked).  `declcheck.py s65 --src <copy>': 1 unit,
   0 warnings, 0 that failed to compile standalone.  The `onefunc.py' standalone
   reproduces 873/11 and the partition exactly.  Every cell in this section was
   measured on that standalone with the parked body interleaved as a CANARY --
   all canaries read 873/16 before item 37 and 873/11 after, so no number here
   is a parallelism artefact.  csrc/ is unmodified.  NOT a landing.

   ================  EIGHTH AGENT, agent-eb4ec0bd, 2026-11-30.  873 / 11.  ================

   FIGURE UNCHANGED: 873 built words against 873 target, 11 aligned differences
   (ovlverify: 12 differing masked), partition 2 register-only / 0 immediate /
   5 opcode / 4 position, 11 independent and 0 branch displacements.  THE BODY
   BELOW IS UNCHANGED from a334's and I moved no rows.  Reproduced twice --
   `parksplice.py' into the real unit and a `tools/decomp/onefunc.py' standalone
   -- 873/11 both ways, partition bit-identical.

   WHAT THIS SESSION ADDS, in order of worth.  **EVERY ONE OF THE THREE FAULT
   CLASSES IN THE 11 ROWS IS NOW INDIVIDUALLY CLOSABLE FROM C, AND THE REASON
   THE PARK IS STILL AT 11 IS THAT THEY DO NOT COMPOSE.**  That is a different
   kind of residue from "three mechanisms, all shut", which is what items 38-42
   leave, and two of those three closures contradict this park's own text.

     1. ITEM 42 IS REFUTED.  The colour constant's `ori' CAN be put in the
        ternary branch's delay slot from C, in either block (item 45).
     2. THE TWO REGISTER ROWS ARE A STATEMENT-POSITION FAULT, NOT AN ALLOCATION
        ONE.  `c' emitted LAST in a flat arm closes one of them, and both flat
        arms closes both (item 46).  Item 32's and the second agent's reading of
        that row as caller-saved-name allocation is wrong.
     3. AND ITEM 42's NAMED BLOCKER IS THE WRONG FIELD: `resource_conflicts_p'
        short-circuits on `memory' as well as on `volatil', so ANY of the arm's
        four memory references between the `ori' and the branch kills the scan,
        not only the two volatile ones (item 45).  That makes the requirement
        stateable as a pick position, which is what made it findable.
     4. ITEM 38's EQ/NE ASYMMETRY IS FORCED BY THE RANGE STRUCTURE and no
        spelling of either gate can reach it (item 47).  All four of
        `mostly_true_jump''s other escapes are shut BY READING (item 48).
     5. A CORRECTION TO THIS PROJECT'S sched1 MODEL: `adjust_priority's boost
        value is not a constant (item 49).
     6. AND THE ARITHMETIC THAT SAYS THE TARGET'S ARM ORDER CANNOT BE PRODUCED
        IN ONE PIECE (item 50), which is why the three closures fight.

   45. THE `ori' REACHES THE TERNARY BRANCH'S DELAY SLOT.  ITEM 42 SAYS
       "Getting the `ori' adjacent to the branch is a sched1 question, and item
       39 is the proof that it is shut."  **MEASURED OPEN.**

       THE LEVER: give the ternary CONDITION its own local and put that
       statement BEFORE the `+0x98' volatile read in the arm.  Orders are
       written K (`k3 = *(volatile u16 *)(p + 0x20) & 1;'), C (`c = ...'),
       V (the `+0x98' read), with `cv = (k3 != 0) ? 0x709070 : 0x80E080;' last:

           the body below, as parked                 873 / 11   2/0/5/4
           S3 ternary arm, order K C V               873 / 14   2/0/4/8
           S3 ternary arm, order C K V               873 / 14   2/0/4/8  (same)
           S3 ternary arm, order K V C               873 / 30  13/0/3/14
           S3 ternary arm, order C V K (K last)      873 / 11   BIT-INERT
           S3 ternary arm, order V K C               873 / 11   BIT-INERT
           S3 ternary arm, order V C K               873 / 11   BIT-INERT
           S2 ternary arm, order K C V               873 / 14   2/0/4/8
           S2 ternary arm, order C K V               873 / 14   2/0/4/8  (same)
           S2 ternary arm, order K V C               873 / 30  13/0/3/14
           S2 ternary arm, orders C V K / V K C / V C K
                                                     873 / 11   BIT-INERT
           BOTH ternary arms, order K C V            873 / 35   2/0/1/32
           BOTH ternary arms, order C K V            873 / 35   2/0/1/32
       In the K C V cell STATE 3's two `ori'-against-`nop' rows (524 and 530)
       are GONE -- the row dump shows no 524/530 pair -- and at BOTH arms the
       opcode count falls from 5 to **1**.  Composed with item 41's `dp' basin
       it reaches **ZERO opcode rows** (item 51's table).  So the `ori' position
       is a solved problem; it is only expensive.
       **THE RULE: K BEFORE V OPENS IT, V BEFORE K IS BIT-INERT.**  Three of the
       six orders are bit-identical to the park, which is the useful half: that
       axis is settled and no further cell on it is worth a compile.

       **WHY IT WORKS, AND IT IS NOT THE VOLATILE FLAG.**  `fill_simple_delay_
       slots' scans BACKWARD from the branch and `resource_conflicts_p' (reorg.c)
       begins
           if ((res1->cc && res2->cc) || (res1->memory && res2->memory)
               || ... || res1->volatil || res2->volatil) return 1;
       Item 42 names only `volatil'.  **The `memory' clause is enough on its
       own**: `mark_referenced_resources' sets `needed.memory' for ANY MEM, so
       the arm's `lw %lo', `lw -0x14' and both `lhu's each poison every earlier
       trial.  The requirement is therefore not "no volatile in between" but
       **the `ori' must be emitted after ALL FOUR of the arm's memory
       references** -- i.e. its insn must be sched1 pick 2 or 3, the only two
       positions with nothing but the `andi' (a cc conflict the scan skips)
       between it and the branch.  Moving the condition read earlier in source
       is what gets it there.  (The intervening loads are independently rejected
       by mips.md's `define_delay' for `type "branch"', which wants
       `dslot == no'; item 42 has that part right.)

   46. THE TWO REGISTER ROWS ARE `c''s POSITION IN THE FLAT ARM.  Rows
       `R 150' and `R 538/537' -- the discarded `+0x98' read's destination, $v0
       ours against the target's $v1 -- have been read as allocation since the
       second agent ("caller-saved names only, no word delta, no instruction
       moved").  They are a statement position.  Flat-arm orders, C / V / Y
       (`cv = 0x80E080;'), the store kept where the park has it:

           the body below, as parked (C V Y)          873 / 11   2/0/5/4
           S2 flat arm, order V Y C                   873 / 12   1/0/5/6  <-- one
           S2 flat arm, order Y V C                   873 / 12   1/0/5/6     reg
                                                                            row
                                                                            GONE
           S2 flat arm, order C Y V                   873 / 11   BIT-INERT
           S3 flat arm, order C Y V                   873 / 11   BIT-INERT
           S3 flat arm, order Y C V                   873 / 11   BIT-INERT
           S3 flat arm, order Y V C                   874 / 20   1/6/4/9
           S3 flat arm, order V Y C                   874 / 20   1/6/4/9
           S3 flat arm, order V C Y                   874 / 20   1/6/4/9
           BOTH flat arms, order V Y C                874 / 21   ZERO reg / 6 / 4 / 11
           BOTH flat arms, order Y V C                874 / 21   ZERO reg / 6 / 4 / 11
           S2 flat V Y C + S3 flat C Y V              873 / 12   1/0/5/6
       **`c' LAST IN THE FLAT ARM IS THE WHOLE LEVER** and it is free in state 2
       (+2 position for -1 register) and costs a word in state 3.  At both arms
       the register class is EMPTY.  So the flat arm's register row is not a
       conflict problem and nothing about caller-saved preference is doing the
       work.

   47. ITEM 38's bnez/beqz ASYMMETRY IS FORCED BY THE RANGE STRUCTURE, SO THE
       GATE IS NOT A LEVER AND NEVER COULD BE.  Item 38 establishes that the
       opcode decides which thread `dbr' fills from; the sixth agent's 875/45
       and the fifth agent's reading both say inverting is worse.  Here is WHY
       the two blocks differ, which closes the question rather than pricing it.

       `slti' only ever tests "less than", and gcc branches to the ELSE arm on
       the negation of the source condition.  **In state 2 the TERNARY arm is
       the UPPER subrange** (x in [5,9), inner source `x >= 5'), so the `slti'
       computes the FLAT arm's predicate and the branch to the flat arm is taken
       when it is TRUE -> `bnez' -> NE -> fill from the TARGET thread, which IS
       the flat arm.  **In state 3 the TERNARY arm is the LOWER subrange**
       (x in [7,0xD), inner source `x < 0xD'), so the `slti' computes the
       TERNARY arm's predicate and the branch to the flat arm is taken when it
       is FALSE -> `beqz' -> EQ -> fill from the FALL-THROUGH thread, which is
       the ternary arm.  No spelling moves which subrange the ternary arm is:
       `x <= 0xC', `0xC >= x' and `!(x >= 0xD)' all canonicalise to the same
       `slti 0xD' and the same `beqz'.  Confirmed off the listing: 0x80024794
       `slti $v0, $v1, 0x9' / 0x8002479C `slti $v0, $v1, 0x5' / 0x800247A0
       `bnez' against 0x80024DA0 `slti $v0, $v1, 0x7' / 0x80024DA8
       `slti $v0, $v1, 0xD' / 0x80024DAC `beqz'.

   48. ALL FOUR OF `mostly_true_jump''s OTHER ESCAPES ARE SHUT, READ OFF
       reorg.c RATHER THAN SWEPT.  Item 38 checks only `rare_destination' and
       `__builtin_expect'.  There are four, and they are the only way the
       EQ verdict could be flipped:
         * `rare_destination' -- confirmed shut, as item 38 says: it returns 0
           on hitting a CODE_LABEL, and both threads do (the flat arm reaches
           the join label, the ternary arm reaches its own conditional jump,
           which is not a `simplejump_p' and so also returns 0).  `switch
           (rare_fallthrough - rare_dest)' therefore `break's to the EQ/NE rule.
         * `LABEL_OUTSIDE_LOOP_P' on either arm of the IF_THEN_ELSE -> returns
           **-1**, which is the WRONG DIRECTION (still fills from the
           fall-through).  Useless even if reachable.
         * NOTE_INSN_LOOP_BEG in the notes immediately preceding the target
           label -> returns 2, which is the direction wanted.  Shut: the insn
           before the flat arm's label is the BARRIER after the ternary arm's
           `j', and that loop scans only over consecutive NOTEs.
         * NOTE_INSN_LOOP_VTOP at `NEXT_INSN (target_label)' -> returns 1, also
           the direction wanted.  Shut for TWO independent reasons.  First, that
           loop (reorg.c:1407-1410) is written
           `for (insn = NEXT_INSN (target_label); insn && GET_CODE (insn) ==
           NOTE; insn = PREV_INSN (insn))' -- NEXT then PREV, so it oscillates
           and examines exactly ONE insn.  Second, **NOTE_INSN_LOOP_VTOP is
           emitted from exactly one place in the whole compiler**,
           `jump.c:2516' inside `jump_optimize''s loop inversion, so no C
           construct can put one at the head of an arm.  That retires the
           obvious "wrap the flat arm in a loop note to flip the prediction"
           idea, which the park's 36(c) do-while table measures BIT-INERT
           without saying why.
       So `condjump_expect_p' really is the only flip, item 38's note on it
       stands, and I did not measure it either.

   49. `adjust_priority''s BOOST VALUE IS NOT THE CONSTANT LAUNCH_PRIORITY --
       A CORRECTION TO THE MODEL, NOT TO ANY MEASUREMENT.  Item 32 and
       docs/matching-levers.md say a birthing insn is "raised to LAUNCH_PRIORITY
       = 0x7f000001 (sched.c:189)".  `adjust_priority' in fact does
       `int max = max_priority; if (max > INSN_PRIORITY (prev))
       INSN_PRIORITY (prev) = max;' and `max_priority' is a FILE-STATIC set per
       launch at sched.c:2621 to `MAX (INSN_PRIORITY (ready[0]),
       INSN_PRIORITY (insn))'.  It equals 0x7f000001 only because
       `schedule_block' (sched.c:3998) temporarily assigns
       `INSN_PRIORITY (insn) = LAUNCH_PRIORITY' immediately before calling
       `schedule_insn' and restores DONE_PRIORITY after.  The effect is the
       same -- the boost is unconditional, never capped by the ready head --
       which is why no measurement in this park changes.  Record it so the next
       agent does not go looking for a block whose ready head caps the boost;
       there is none.

   50. WHY THE TARGET'S TERNARY-ARM ORDER CANNOT BE PRODUCED IN ONE PIECE.
       This is the arithmetic behind "the three closures do not compose", and it
       supersedes item 39's "the pair is ALWAYS PICKED CONSECUTIVELY" -- which
       is false in this park's own build (`lw %lo' sits between the two halves,
       emitted words 136 and 137 of state 2) while its conclusion survives for
       a stronger reason.

       Using sched.py's rule, `priority = 1 + (LOADS strictly upstream in the
       longest producer chain)', and the `.sched' figures item 39 quotes, the
       ternary arm's nine insns are
           lui %hi      boosted        lw %lo      boosted
           lhu 0x20     boosted        andi        boosted
           lw -0x14     priority 2     lhu 0x98    priority 2
           constHI      priority 1     LO          priority 1     beq
       (the mapping is item 39's own trace T-9..T-1 = 2249 322 325 2250 334 337
       327 339 341 read against the emitted stream).  The TARGET's arm is
       `lui %hi / constHI / lw %lo / nop / lhu 0x98 / lhu 0x20 / lw -0x14 /
       andi / beq / ori', i.e. pre-reorg picks beq, LO, andi, lw-0x14, lhu 0x20,
       lhu 0x98, lw %lo, constHI, lui %hi.  So **LO must be pick 2 and constHI
       pick 8** -- the pair must STRADDLE all five of the block's priority-2 and
       boosted insns.

       It cannot, because the two halves have EXACTLY EQUAL priority: they write
       the same pseudo (mips.md's `const_int' split uses `match_dup 0' for both,
       which item 34's `.rtl' reading confirms), LO's only dependence
       predecessor is HI, and `insn_cost' of a move is 1, so
       `priority(LO) = priority(HI) + 1 - 1 = priority(HI)'.  And
       `rank_for_schedule' compares INSN_PRIORITY FIRST.  Therefore:
         * leave the pair at priority 1 and BOTH lose picks 2-5 to the
           priority-2 and boosted insns -- the parked body, constHI emitted
           first and LO at word 4 of the arm;
         * raise the pair above 2 (the only route being to make `cv'
           single-set, which boosts both) and BOTH win picks 2-3 -- the fifth
           agent's 876/32 and item 37's 876/32, constHI emitted at word 7.
       There is no setting in which one half is early and the other late.
       **The target's arm therefore requires the two halves to write DIFFERENT
       pseudos** -- a single-set one for the `lui' (boosted, and with the higher
       LUID it then beats the arm's own `lui %hi' on `rank_for_schedule''s LUID
       tie-break, which is also exactly what state 3's displacement group needs)
       and `cv' for the `ori'.  The ROM cannot tell the two forms apart, because
       `combine_regs' ties the donor into `cv''s quantity and both print
       `ori $a0, $a0, 0xE080'.

       **AND THAT SHAPE WAS MEASURED, FOR THE FIRST TIME IN THIS PARK.**  Write
       the high half as its own single-set local -- `ch1 = 0x800000;' then
       `cv = (cond) ? 0x709070 : (ch1 | 0xE080);':
           S3 ternary arm only                        874 / 26   2/6/5/13
           S3 both arms (ch1 / ch2)                   874 / 26   2/6/5/13
           all four arms (ch1..ch4)                   873 / 29   2/6/7/14
       gcc does NOT fold it -- the cells move, so the two-pseudo form is really
       built -- but it backfires for a reason worth recording: **once the ELSE
       value is not a literal constant, `jump.c:927' hoists the THEN arm
       instead**, the inner ternary branch inverts (`bnez' for `beqz', visible
       as six immediate rows and `lui a0,0x70' where the target has
       `lui $a0, 0x80'), and the whole arm relocates.  So the shape item 50 says
       is needed is reachable and its cost is the hoist inversion.  **A spelling
       that gives the `lui' its own single-set pseudo WITHOUT making the else
       value a non-constant is the one thing this park has never had, and it is
       the single most specific open question left.**

   51. CELLS I MEASURED (parked body as a CANARY every three to six cells; all
       nine canaries read 873 / 11, so no number here is a parallelism
       artefact).  Beyond items 45, 46 and 50:

       | spelling                                              | words | rows |
       |-------------------------------------------------------|-------|------|
       | the body below, as parked                             |  873  |  11  |
       | S3 ternary arm: `cv = 0x80E080;' then                 |  873  |  11  |
       |   `if (cond) cv = 0x709070;' (BIT-INERT on THIS body) |       |      |
       | S3 ternary arm only: `o2 = (u8 *)D_800814A8;' for the |  873  |  11  |
       |   `-0x14' deref -- BIT-INERT (36(e) at a granularity  |       |      |
       |   it never tried: one arm of one block)               |       |      |
       | S3 ternary arm only: `o2' for BOTH `D' references     |  873  |  11  |
       |   -- BIT-INERT                                        |       |      |
       | S3 flat arm only: `+0x98' read before `c'             |  874  |  20  |
       | S3 ternary arm only: `+0x98' read AFTER `cv'          |  874  |  25  |
       | item 41's cell reproduced EXACTLY (`dp' in S3's       |  873  |  14  |
       |   dominator + the store in S3's two arms)             | 10/0/4/0     |
       | item 41's cell + order K C V on both ternary arms     |  873  |  46  |
       |                                                       | 18 reg / 0 / ZERO opcode / 28 |
       | item 41's cell + order C K V on both ternary arms     |  873  |  46  |
       | item 41's cell + order K V C on both ternary arms     |  873  |  46  |
       | both flat arms V Y C + both ternary arms K C V        |  874  |  45  |
       |                                                       | ZERO reg / 6 / ZERO opcode / 39 |
       | S2 flat V Y C + S2 ternary K C V                      |  873  |  15  |
       | S3 ternary K V C, condition through the existing `k'  |  873  |  39  |
       | S3 ternary C K V, condition through the existing `k'  |  873  |  39  |
       | S3 ternary K V C, condition through `k2'              |  873  |  39  |
       | S3 ternary C K V, condition through `k2'              |  873  |  28  |
       **THE TWO CELLS WITH AN EMPTY FAULT CLASS ARE THE RESULT.**  `item 41 +
       K C V' has ZERO opcode rows and `both flat V Y C + both ternary K C V'
       has ZERO register AND ZERO opcode rows.  Neither is a landing -- the rows
       reappear as position -- but between them they prove that nothing in the
       11 is individually hard, and that is the first time this park can say so.
       **Reusing an existing dead local for the condition is far worse than a
       fresh one** (39 and 28 against 14): `k' and `k2' are live elsewhere, the
       merge lengthens them and the register wall rotates.

   NEW NAMED NEXT STEP, in the order I would take it.
     1. **GIVE THE PERMUTER THIS BODY, AND IMPORT THREE OTHERS WITH IT**: the
        parked 873/11, item 41's 873/14 (0 position rows), and
        `item 41 + K C V on both ternary arms' at 873/46 with **0 opcode rows
        and 0 position-free structure in state 3**.  The last one is a residue
        of a kind this park has never produced -- 18 register / 28 position and
        no opcode fault at all -- and the permuter's object diff is at its best
        on register residues.
     2. THE ONE SPECIFIC OPEN QUESTION, from item 50: a spelling that gives the
        colour constant's `lui' half its own SINGLE-SET pseudo while keeping the
        ternary's ELSE value a literal constant, so `jump.c:927' still hoists
        the else arm.  Everything measured so far buys the first by giving up
        the second.  Ideas not tried: the THEN value split instead (inert by
        inspection -- it is not the hoisted one), and a `cv' whose else value is
        a literal while a separate single-set local is `| 'ed in only on the
        then path.
     3. Not worth a compile: the gate senses (item 47 closes them by
        derivation, on top of the sixth agent's 875/45); any loop-note or
        prediction device (item 48); the `o2'/loaded-value axis (36(e), item 43
        and my two one-arm cells all inert); the three V-before-K ternary-arm
        orders and the two C-before-V flat-arm orders (item 45/46, bit-inert);
        and anything that re-prices the colour statement's own shape (items 32,
        36, 39 and now 50 have exhausted it four independent ways).

   WHAT THIS SWEEP HELD CONSTANT.  Facts 1-32 and items 23-44 are untouched in
   every cell except where a cell's own row says otherwise.  `e', `k2', `o',
   `h', state 3's `+0x60' block, state 4's tail, state 1's C-A-B order, the
   three `0xFF' store positions, both volatile reads' VOLATILITY, the ternary's
   condition expression and the store's placement in state 2's two arms are
   byte-identical in all 44 cells.  I varied ONLY (45) the order of the three
   statements inside a ternary arm and whether the condition is a named local,
   (46) the order of the three statements inside a flat arm, (50) whether the
   colour constant's high half is its own local, and the compositions of those
   with item 41's `dp'.  I changed NO prototype, NO arity, NO alias, NO declared
   width and NO shared struct field; `func_s65_800243E4_3', `D_80083780p' and
   `func_8003DF74''s signature are carried unchanged.  I added no typedef.  The
   `k3', `ch1'..`ch4', `o2' and `dp' locals exist only in cells, not in the
   parked body.

   ASSUMPTIONS AND WHAT I HAVE NOT ESTABLISHED.  Facts 1-32 and items 23-44 are
   taken on trust except where named above.  What I have ESTABLISHED from the
   compiler's own source: `resource_conflicts_p''s `memory' clause (item 45);
   `mostly_true_jump''s four escapes and NOTE_INSN_LOOP_VTOP's single emission
   site, by grepping every .c in scratch/gcc-src/cdk-gcc-b18 (item 48);
   `adjust_priority'/`schedule_block''s max_priority handoff at sched.c:2585,
   2621 and 3998 (item 49); and `rank_for_schedule''s priority-first ordering
   with the LUID tie-break preferring the HIGHER LUID, read at sched.c:2429
   (item 50).  What I have ESTABLISHED by MEASUREMENT: items 45, 46, 50 and 51,
   all on the `onefunc.py' standalone with canaries, with the best cells and the
   parked body re-measured on the real unit copy.
   **NOT ESTABLISHED, and each is a real gap:**
     * I did NOT read a `.sched' dump for the K C V cell, so I have the
       mechanism of item 45 from reorg.c plus the row dumps, not from the pick
       trace.  Which pick LO reaches in that cell is unknown; item 45 says it
       must be 2 or 3 and I did not confirm which.
     * I did NOT establish why `c' LAST in the flat arm moves the discarded
       read's destination register (item 46).  I have the measurement and the
       refutation of the allocation reading, not the cause.
     * I did NOT measure `__builtin_expect' (item 48), and I agree with item
       38 that it should not be measured before everything else is exhausted.
     * The composition failures in item 51 are measured, not explained.  Why
       `item 41 + K C V' pays 28 position rows for 4 opcode rows is open.

   OWNS jtbl_s65_80024048 -- unchanged by this run.  The body is BYTE-IDENTICAL
   to a334's/h406's/h340's, I added, removed, reordered and re-gated no arm, and
   no cell I kept touched a switch arm, so h321's, h406's and a334's
   standalone-compile reading (`.word $L28 / $L29 / $L33 / $L54 / $L72', strictly
   ascending emitted-address order, matching the listing's 0x800245F0 <
   0x80024674 < 0x8002478C < 0x80024D98 < 0x8002512C) stands and was NOT re-run
   by me.  It MUST be re-run before this body is ever landed.

   GATE (agent-eb4ec0bd, 2026-11-30).  `parksplice.py' into the private copy
   reported "873 words, 11 aligned differences" on the splice itself;
   `aligndiff.py --breakdown' on that copy: 873/873, 11 rows, partition 2/0/5/4,
   11 independent / 0 branch displacement.  `ovlverify.py' over all FIVE
   definitions in that copy, named literally on the command line, exit status
   read directly: func_s65_8002405C 42/0, func_s65_80024104 184/0,
   func_s65_800243E4 67/0, func_s65_800244F0 39/0 and func_s65_8002458C
   873 words / 12 differing (masked); exit 0, no refusal, no stub line, no
   traceback.  `declcheck.py s65 --src <copy>': 1 unit, 0 warnings, 0 that
   failed to compile standalone.  The `onefunc.py' standalone reproduces 873/11
   and the partition exactly.  `csrc/ovl_dng_s65.c', include/ and splat/ are
   unmodified -- I never edited csrc/ at all and worked only in a private copy.
   (`git status --short csrc/' DID show `csrc/ovl_dng_s23.c' modified late in my
   run; that is another session's landing, not mine, and nothing in it touches
   this unit.)  NOT a landing.
   **ONE NEW CHECK, AND IT READS FAIL FOR A REASON WORTH WRITING DOWN:**
   `seqcheck.py <copy> func_s65_8002458C' prints
   `raw=143 relocdump=134 masked_words=124 on_function=12 arith=FAIL seq=FAIL',
   with "first mismatch at 2: target `HI16 jtbl_s65_80024048' candidate
   `HI16 .rodata'" and "length target 124 candidate 134".  That first mismatch
   is the FUNCTION'S OWN JUMP TABLE: a table owner compiled from source emits
   its table under a local `.rodata' label, not under the listing's named
   `jtbl_' symbol, so `seq' cannot pass on ANY body in this family.  The usable
   figure is the GAP, and `raw - relocdump' is **9** against 11 aligned rows --
   fully accounted for, so nothing is hidden behind the mask.  NOT ESTABLISHED:
   whether `seqcheck' is meaningful at all on a jump-table owner.  I could not
   build a control, because the four landed siblings in this unit no longer have
   listings (`make' deletes a landed function's nonmatchings) and `seqcheck'
   needs one.
   **AND ONE TOOLING NOTE FOR WHOEVER LANDS THIS:** `parksplice.py' strips the
   leading indentation from the park's `DECLARATIONS' typedef when it writes the
   unit copy, so `clang-format --dry-run' on a freshly spliced copy reports
   violations at the `UnkDngS65Pt' members (`u8 pad_00[0x2];' at column 1).  The
   PARK FILE's own typedef is correctly indented and the body is clang-format
   clean; the violation is the splice's, not this candidate's.  Re-indent after
   splicing rather than reformatting the park.

   ================  NINTH AGENT, agent-s65b, 2026-11-30.  873 / 11.  ================

   FIGURE UNCHANGED: 873 / 873 words, 11 aligned differences, partition 2
   register / 0 immediate / 5 opcode / 4 position.  THE BODY BELOW IS UNCHANGED
   and I moved no rows.  Reproduced twice -- `parksplice.py' into a private unit
   copy ("873 words, 11 aligned differences") and an `onefunc.py' standalone
   (873/11, partition bit-identical).  ~60 new cells, the parked body interleaved
   as a canary every three to six cells; all 22 canaries read 873 / 11, so no
   number below is a parallelism artefact.  NOT a landing.

   **I WAS SENT AT ITEM 50's OPEN QUESTION -- "a spelling that gives the `lui'
   its own single-set pseudo WHILE KEEPING THE ELSE VALUE A LITERAL".  THAT
   QUESTION IS NOW CLOSED, AND IT IS CLOSED BY REFUTING ITS PREMISE.  ITEM 50's
   TWO-PSEUDO FORM WAS NEVER BUILT IN ANY CELL THIS PARK EVER MEASURED, AND WHEN
   I DID BUILD IT THE `ori' DID NOT MOVE.**  Read 52 and 53 before spending a
   compile on anything in items 32-50 about the colour statement's shape.

   52. **gcc FOLDS `ch | 0xE080' AND ITEM 50's 874/26 CELLS ARE THE ARM SWAP,
       NOT A PSEUDO SPLIT.**  Item 50 says "gcc does NOT fold it -- the cells
       move, so the two-pseudo form is really built".  The cells move for a
       different reason, and the five cells below are the proof: every one of
       them keeps the ternary's ELSE value a literal and asks for the high half
       in its own local, and every one is **BIT-INERT at 873 / 11, partition
       2/0/5/4** -- i.e. cse folds the `or' back into one CONST_INT and the
       emitted stream is byte-identical to the parked body.

           S2t `chi = 0x800000; t1 = chi | 0xE080; cv = t1;
                if (cond) cv = 0x709070;'                   873 / 11  BIT-INERT
           ... same with `chi++; chi--;' (chi multi-set)     873 / 11  BIT-INERT
           ... same with `chi = 0x800000;' written twice     873 / 11  BIT-INERT
           S2t `chi = 0x800000; cv = chi | 0xE080;
                if (cond) cv = 0x709070;'                   873 / 11  BIT-INERT
           S2t `cv = 0x80E080; if (cond) cv = 0x709070;'     873 / 11  BIT-INERT
           S3t `cl = 0x700000; cv = cond ? (cl | 0x9070)
                                        : 0x80E080;'        873 / 11  BIT-INERT
           S3t BOTH arms through locals (`cl | 0x9070' and
               `ch | 0xE080', else still inside the ternary) 873 / 11  BIT-INERT

       **AND HERE IS WHAT ITEM 50's 874/26 CELL ACTUALLY MEASURED.**  All five
       of these read **874 / 26, partition 2/6/5/13** -- the same cell item 50
       reports for `ch1 = 0x800000; cv = cond ? 0x709070 : (ch1 | 0xE080);':

           S2t/S3t `cvE = 0x80E080; cv = cond ? 0x709070 : cvE;'
               -- NO `or' AT ALL, NO SECOND PSEUDO, just a REG else value
           S3t `cv = cond ? 0x709070 : cvE' with cvE = `cv | 0xE080',
               `ch|0xE080', `ch+0xE080', or `ch' mangled by `|=1; ^=1;'
           S3t **`cv = ((...) == 0) ? 0x80E080 : 0x709070;'** -- BOTH ARMS
               LITERAL, condition inverted, arms swapped

       The last one is decisive: it contains no local, no `or' and no second
       pseudo, and it measures item 50's cell exactly.  **So 874/26 is the
       jump.c ARM SWAP and nothing else**, and item 50's "the cells move, so the
       two-pseudo form is really built" is false.  (In state 2 the same family
       reads 872 / 20, 2/6/7/5, uniformly across all eight spellings.)

       **THE ARM RULE, WHICH IS ABSOLUTE AND ONE-SIDED:** jump.c hoists the
       ELSE arm, and only when the else value is a CONST_INT.  Make the else
       value anything else -- a REG, or the other literal with the condition
       inverted -- and the THEN arm is hoisted instead, `lui $a0, 0x70' lands
       where the target has `lui $a0, 0x80', and six immediate rows appear.
       **Inverting the condition does NOT buy the swap back**, because the
       hoisted arm is always the else arm when it is eligible; I measured both
       senses with the non-literal in each position (4 cells, all 874/26 or
       872/20).  So `0x80E080' can only be the unconditional half while it is
       written as a bare literal in the ELSE position.  That axis is now closed
       by measurement in both directions and is not worth another compile.

   53. **THE TWO-PSEUDO FORM, GENUINELY BUILT, DOES NOT MOVE THE `ori'.**  An
       instruction-free `__asm__' register tie defeats cse's fold (forest's
       2026-11-30 ruling makes an asm with no instruction ordinary C, so this
       was measurable as a landing candidate, not only as a probe):

           S2t `chi = 0x800000;
                __asm__("" : "=r"(chi) : "0"(chi));
                cv = chi | 0xE080; if (cond) cv = 0x709070;'   874 / 19  4/5/5/5
           ... same with an intermediate `t1 = chi | 0xE080; cv = t1;'
                                                               874 / 19  4/5/5/5
           ... same, ternary form with the else still literal  874 / 19  4/5/5/5
           ... ternary form with the else = t1 (REG)           875 / 26  6/5/7/8
           `__asm__("" : "=r"(cv) : "0"(cv), "r"(c));' after
                the parked ternary                             874 / 20  2/6/5/7
           a bare `__asm__("");' before the parked ternary      874 / 23  4/5/3/11
           `chi = 0x800000;
            __asm__("" : "=r"(chi) : "0"(chi), "r"(c));
            cv = chi | 0xE080; if (cond) cv = 0x709070;'       873 / 16  5/0/5/6

       The tie DOES build the two pseudos -- `ori $a0, $v0, 0xe080' against a
       separate `lui $v0, 0x80' in the 874/19 dump, which is the shape item 50
       asks for -- **and the `ori' stays at block position 4 and the delay slot
       stays a `nop'.  Five opcode rows, unchanged.**  It also duplicates the
       `lui %hi', which is where the extra word comes from.  The last cell is
       the only 873-word member of the family and it is 5 rows worse than
       parked.  **Item 50's mechanism is therefore wrong on its own terms**, and
       54 says what the mechanism actually is.

   54. **THE REAL CAUSE, OFF THE sched2 DUMP -- AND ITEMS 39, 45 AND 50 ALL READ
       THE WRONG PASS.**  `sched.py <file> FUNC --sched1' is the pass items 39
       and 50 quote; **the emitted order is decided by sched2** (`sched.py'
       with NO `--sched1'), which runs after reload, where `reload_completed`
       == 1 makes `birthing_insn_p' return 0 and `adjust_priority' a no-op, so
       **there are no boosts at all in the pass that matters.**  State 2's
       ternary-arm block, read off `sched.py' without `--sched1' (basic block
       11, parked body):

           2252  lui $a0, 0x80   priority 1      334  lhu 0x98  (V) priority 2
           322   lui %hi         priority 1      337  lhu 0x20  (K) priority 2
           325   lw %lo          priority 1      327  lw -0x14  (C) priority 2
           2253  ori $a0, 0xE080 priority 1      339  andi          priority 3
                                                 341  beqz          (jump)
           ready list at T-2: 327 (2) 2253 (1) 339 (3), now 339 327 2253
           picks T-1..T-9: 341 339 327 337 334 2253 325 322 2252

       `rank_for_schedule' compares INSN_PRIORITY first, so that pick order is
       FORCED and the `ori' is emitted 4th in the block, right after `lw %lo'.
       The priorities are not free either:
         * priority(ori) = priority(lui) + insn_cost - 1 = **1**, because the
           `lui' has no producer at all and `insn_cost' of the lui->ori
           dependence is 1.  Nothing about one pseudo or two changes this --
           which is exactly why item 53's genuine split measures 5 opcode rows.
         * priority(andi) = priority(K) + 2 - 1 = **3**, because K is a load.
           So `andi' >= 2 in every spelling and the `ori' at 1 can never be
           pick 2.  To reach pick 2 the `ori' needs a PRODUCER CHAIN WITH A LOAD
           IN IT, and a split CONST_INT has no producer.
       **That is the honest form of item 50's "it cannot".**  The target's own
       pick order must be 341, ori, andi, C, K, V, lw%lo, lui -- so the target's
       `ori' is pick 2 -- and no priority assignment reachable from a literal
       constant puts it there.

   55. **AND THE DELAY SLOT IS BLOCKED BY THE *CONDITION* READ'S VOLATILITY --
       ITEM 45 NAMED THE RIGHT CLAUSE ON THE WRONG OPERAND.**  With the `ori' at
       block position 4, `fill_simple_delay_slots' scans backward from the
       `beqz' over `andi', `lw -0x14', `lhu 0x20' and `lhu 0x98'.  Item 45 says
       the `memory' clause of `resource_conflicts_p' is what stops it.  It is
       not: the `ori' SETS a register and sets no memory, so `res1->memory &&
       res2->memory' is false.  What fires is **`res1->volatil'**, and BOTH
       intervening halfword loads are volatile -- the discarded `+0x98' read and
       **the ternary's own condition read `*(volatile u16 *)(p + 0x20)'**.

       **MEASURED, AND IT IS THE FIRST TIME THIS PARK HAS VARIED A VOLATILE
       QUALIFIER** (every previous sweep states that both reads' volatility was
       held constant).  Drop `volatile' from the CONDITION read alone and the
       `ori' reaches the delay slot immediately -- state 2's 137/143
       `ori'-against-`nop' pair is GONE from the row dump:

           S2t condition read non-volatile                    872 / 21  5/5/4/7
           S3t condition read non-volatile                    872 / 23  5/7/4/7
           both ternary arms non-volatile                     871 / 42  20/9/3/10
           S2t non-volatile through a `k3' local, order C V K 872 / 21  5/5/4/7
           S2t non-volatile + `do { } while (0)' round it     872 / 26  8/5/4/9
           S2t non-volatile + `c++; c--;' after               872 / 21  5/5/4/7
           S2t non-volatile read spelled `*(u16 *)((u8 *)p + 0x20)'
                                                              872 / 21  5/5/4/7
           S2t non-volatile, V moved AFTER the ternary        872 / 26  3/6/4/13
           S2t non-volatile, order V T C (c last)             873 / 20  3/1/6/10

       **THE WHOLE FAMILY IS A WORD SHORT, AND ALWAYS FOR THE SAME REASON:**
       the non-volatile read is MOVED OUT OF THE ARM into the colour
       dominator -- it appears at word 129 (0x80024790) as `lhu $a1, 0x20($s2)',
       filling the load-delay `nop' the target has after `lh $v1, 0x20($s2)' --
       so the arm loses its ninth insn and the dominator loses its nop.  Six
       different attempts to pin it inside the arm (a named local, a
       `do {} while (0)', a cancelled pair, a recast address, a statement
       reorder) are all 872 and all hoist it anyway.  The one cell that keeps
       873 words (order V T C) pays 6 opcode rows.

   56. NEW CELLS ON AXES THE PARK HAD ONLY PARTLY MEASURED.

       | spelling                                              | words | rows |
       |-------------------------------------------------------|-------|------|
       | item 45 reproduced: S2t K C V                         |  873  |  14  |
       |   (2/0/4/8 -- matches item 45 exactly)                |       |      |
       | item 45 reproduced: S3t K C V                         |  873  |  14  |
       | both ternary arms K C V, **SHARED** `k3'              |  873  |  35  |
       |   (2/0/1/32 -- matches item 45's "BOTH" row)          |       |      |
       | both ternary arms K C V, **SEPARATE** `k3a'/`k3b'     |  873  |  17  |
       |   (2/0/3/12)  <-- item 45 only ever measured SHARED   |       |      |
       | S2t K C V + S2 flat V Y C                             |  873  |  15  |
       | S2t K C V + S2 flat Y V C                             |  873  |  15  |
       | S3t K C V + S3 flat C Y V                             |  873  |  14  |
       | both t K C V (sep) + both flat V Y C                  |  874  |  27  |
       | both t K C V (sep) + S2 flat V Y C                    |  873  |  18  |
       | parked + S2 flat V Y C only                           |  873  |  12  |
       | parked + both flat V Y C                              |  874  |  21  |
       | **S3's store DUPLICATED into both arms, no `dp'**     |  874  |  17  |
       |   (2/7/5/3 -- only THREE position rows, but a word    |       |      |
       |    long and 7 immediate; item 41's `dp' is what makes |       |      |
       |    that basin word-exact at 873/14)                   |       |      |
       | that + S3t K C V                                      |  874  |  20  |
       | that + both t K C V (sep)                             |  874  |  23  |
       **SEPARATE CONDITION LOCALS BEAT A SHARED ONE BY 18 ROWS** (873/17
       against 873/35) and that cell is the best two-arm opcode result this park
       has at 873 words: 3 opcode rows against the parked body's 5.  It is still
       6 rows worse than parked.  Nothing composes: every pairing of items 45,
       46 and 41 pays more position rows than it saves.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-51 are untouched in every cell
   except where a cell's row says otherwise.  I varied ONLY the colour
   statement's shape (52, 53), the condition read's VOLATILITY (55), the
   ternary/flat arm statement orders and condition locals (56), and whether
   state 3's store sits in its two arms.  I changed NO prototype, NO arity, NO
   alias, NO declared width and NO shared struct field; I added no typedef.  The
   `chi', `ch', `cl', `t1', `cvE', `k3', `k3a', `k3b' locals exist only in
   cells, not in the parked body.  I did NOT re-run the five sweeps (items 36
   and 51 record all five empty on this body) and I did NOT run the permuter.

   WHAT I ESTABLISHED FROM THE COMPILER'S OWN SOURCE: `priority' at sched.c:1455
   is a maximum over LOG_LINKS **producers** of `priority(prod) + insn_cost - 1',
   floor 1, so priority counts the longest producer chain and a load contributes
   +1; `rank_for_schedule' (sched.c) compares INSN_PRIORITY, then the
   dependence class relative to `last_scheduled_insn', then prefers the HIGHER
   INSN_LUID; `adjust_priority' boosts only a PRODUCER being made ready, and
   only when `reload_completed == 0', so **sched2 has no boosts** and
   `max_priority' is LAUNCH_PRIORITY only because `schedule_block' (sched.c:3998)
   assigns it temporarily, which confirms item 49 and makes it irrelevant to the
   pass that decides the order.  WHAT I ESTABLISHED BY MEASUREMENT: items 52,
   53, 55, 56, all on the `onefunc.py' standalone with canaries.
   **NOT ESTABLISHED, and each is a real gap:**
     * WHICH PASS moves the non-volatile condition read out of the arm into the
       dominator (item 55).  I have the measurement and the destination word,
       not the pass.  It is not sched (different basic block) and there is no
       loop here.
     * Whether the target's `ori' really is sched2 pick 2.  Item 54's claim that
       it must be is read off the target's instruction order plus the pick rule,
       not off a dump of the target.
     * I did not read a sched2 dump of state 3's block, only state 2's.

   NEW NAMED NEXT STEP, and it replaces item 50's question, which is closed.
     1. **THE ONE SPECIFIC OPEN QUESTION IS NOW ITEM 55's:** a spelling in which
        the arm's condition read is NOT volatile -- so that reorg's backward
        scan can pass it and reach the `ori' -- but is NOT hoisted into the
        colour dominator, so the arm keeps its ninth insn and the body stays at
        873 words.  Nine cells say the read is hoisted whatever you wrap it in.
        Something that makes the value unavailable in the dominator is what is
        wanted; a `volatile' WRITE somewhere between, or a read whose address
        the compiler cannot prove equal to the gate's, are the two ideas I did
        not get to.  Note the trade is worth 1 opcode row per arm, so it has to
        come for free to be worth anything.
     2. Item 54 makes the priority axis a closed derivation rather than a sweep:
        the `ori' needs a LOAD in its producer chain to outrank the `andi'.  A
        colour value that is genuinely loaded rather than materialised is the
        only shape that gives it one, and this function's is a literal.  Do not
        spend compiles looking for a priority lever on a CONST_INT split.
     3. Hand the permuter the parked body, item 41's 873/14 (0 position rows),
        the 873/17 `both ternary arms K C V with SEPARATE locals' cell (item 56,
        3 opcode rows, which is a residue shape this park has not had), and
        `item 41 + K C V' at 873/46 (0 opcode rows).
     4. Not worth a compile: everything items 32, 36, 39, 50, 52 and 53 cover
        about the colour statement's shape -- six independent closures now; the
        gate senses (item 47); any loop-note or prediction device (item 48); the
        three V-before-K ternary-arm orders and the two C-before-V flat-arm
        orders (items 45/46); the shared-condition-local form of "both ternary
        arms" (item 56 dominates it by 18 rows).

   GATE (agent-s65b, 2026-11-30).  `parksplice.py' into
   /tmp/claude-1000/agent-s65b/ovl_dng_s65.c reported "873 words, 11 aligned
   differences"; `aligndiff.py --breakdown' on the `onefunc.py' standalone built
   from that copy: 873/873, 11 rows, partition 2/0/5/4, 11 independent / 0 branch
   displacement.  22 of 22 canaries read 873/11.  `csrc/' is unmodified -- I
   never edited it and worked only in a private copy with its own
   `AZURE_SCRATCH' and `TMPDIR'.  The body below is BYTE-IDENTICAL to
   eb4ec0bd's/a334's/h406's/h340's, I touched no switch arm, so the
   `.word $L28/$L29/$L33/$L54/$L72' jump-table ordering reading stands unchanged
   and un-re-run; it MUST be re-run before this body is ever landed.  NOT a
   landing.

   ================  TENTH AGENT, agent-s65j, 2026-12-01.  873 / 11.  ================

   FIGURE UNCHANGED: 873 / 873 words, 11 aligned differences, partition 2
   register / 0 immediate / 5 opcode / 4 position.  THE BODY BELOW IS UNCHANGED
   and I moved no rows.  Reproduced from a PRISTINE splice of committed
   `csrc/ovl_dng_s65.c' (`parksplice.py' printed "873 words, 11 aligned
   differences" on the splice itself) and again on an `onefunc.py' standalone
   built from it, partition bit-identical.  ~30 new cells, canaries interleaved;
   every canary read 873 / 11.  The three cells that matter were RE-MEASURED ON
   THE REAL UNIT COPY and agree with the standalone exactly.  NOT a landing.

   **I WAS SENT TO TEST THE PARK'S SUBJECT RATHER THAN ANOTHER SPELLING.  THE
   SUBJECT SURVIVES AS A DESCRIPTION OF THE CONSTRUCT AND FAILS AS A DESCRIPTION
   OF THE DECIDING MECHANISM.  ITEMS 42, 45, 54 AND 55 ARE EACH REFUTED; ITEM
   55's "NOT ESTABLISHED" PASS IS NOW ESTABLISHED; AND THE HEADER'S FAMILY CLAIM
   IS WRONG -- THERE IS A LANDED SIBLING AND A LANDED WITNESS FOR THE EXACT
   CONSTRUCT.**  Read 57-62 before spending a compile on anything in items
   32-56.

   WHAT THE PARK BELIEVED THE 11 ROWS WERE, stated so it could be tested: a
   24-bit LITERAL colour (`0x80E080') materialised as a split `CONST_INT'
   (`lui'+`ori') into ONE plain `s32 cv' local (six sets), stored once by
   `*(u32 *)(c + 0xC) = cv;', where the `ori' half is misplaced by **sched2's
   `rank_for_schedule'** (priority-first; `priority(ori) = 1' because the `lui'
   has no producer, against `andi = 3' because its operand is a load), and
   where `fill_simple_delay_slots' cannot recover it because the two
   `volatile' reads between it and the branch set
   `resource_conflicts_p's `volatil'.  Item 54's closing sentence is the
   premise: "the `ori' needs a LOAD in its producer chain to outrank the
   `andi' ... and this function's is a literal."
   **The construct is right.  Both halves of the mechanism are wrong.**

   57. THE HEADER's FAMILY CLAIM IS WRONG, AND THE SIBLING IS LANDED AND
       BYTE-EXACT.  The header says "1 member in its family
       (python3 tools/decomp/dngfam.py func_s65_8002458C), so it lands once.  No
       carved sibling at ratio 0.30 or better anywhere -- dngtwin finds nothing
       at any floor -- and no resident twin either."
       `func_s66_8002401C' in `csrc/ovl_dng_s66.c' is the same body, shape for
       shape: `g = (u8 *)&D_80083160' as the first local, `switch (*(s16 *)(p +
       0xA))' with a fall-through case 0 that publishes a table into
       `(u8 *)D_800814A8 + 0xF4', case 1 gated on `(**(u16 **)(p + 0x4) & 0x80)'
       which decrements the scene's `+0xA6', copies `p[0x8]' to `+0xA8', reads
       `+0x2A' and calls `func_800A56E0(func_80053EF0(4) != 2 ? 0x300 : 0x4300)'
       (written there as an if/else), a burn state that recolours the player prim
       through `*(u8 **)(q - 0x14)' with `*(s32 *)(q + 0x1C) |= 0x10000000', a
       teardown gated on `D_80082E94 & 0x8000' that `&= 0xEFFFFFFF's the same
       word and greys the prim to `0x808080', `h = (u8 *)&D_80083460' with
       `*(s32 *)(h + 0xC) = 0' and `*(s16 *)(h + 0xA) -= 1', and the same
       `func_800B835C' ring.  **This is the template the park says does not
       exist, and it is a tool miss worth reporting: `dngfam'/`dngtwin' return
       nothing for it at any floor.**
       Its colour statement is the one to read:
           q = *(u8 **)((u8 *)D_800814A8 + 0x60);
           *(s32 *)(q + 0x1C) |= 0x10000000;
           r = *(u8 **)(q - 0x14);
           col = (*(u16 *)(g + 0x4) & 1) ? 0x80FF80 : 0;
           col++;
           col--;
           *(s32 *)(r + 0xC) = col;
       Two differences from this park's spelling matter.  Its colour condition
       reads a DIFFERENT object from its gate (`g + 0x4' against `p + 0x18'), so
       cse has nothing to fold it into and it needs NO `volatile' at all -- this
       park's `volatile' on the condition is forced only because the target
       re-reads THE SAME halfword the outer gate read (`lh $v1, 0x20($s2)' at
       0x8002478C and `lhu $v0, 0x20($s2)' at 0x800247B8).  And it carries a
       cancelled pair BETWEEN the ternary and the store; `refsweep' is recorded
       empty on this body (items 35, 44), so the pair itself is covered here.

       **AND A SECOND WITNESS IS THE EXACT CONSTRUCT, LANDED.**
       `func_800CD474' (`csrc/ovl_dungeon_800CABA8.c:1593' and `:1597') writes
           *(u32 *)(r + 0xC) = (*(u16 *)(p + 0xC) & 1) ? 0x808080 : 0x404040;
       -- a value ternary of two 24-bit colours stored straight to MEM, with NO
       local, NO `volatile' and NO `!= 0'.  Compiled standalone
       (`onefunc.py func_800CD474 --src csrc/ovl_dungeon_800CABA8.c', then
       `tools/cdkgcc -O2 -G0 -S') it emits
           li   $3,4194304        # 0x00400000
           lhu  $2,12($16)
           #nop
           andi $2,$2,0x0001
           beq  $2,$0,$L5
           ori  $3,$3,0x4040      <-- IN THE BRANCH'S DELAY SLOT
           li   $3,8388608
           ori  $3,$3,0x8080
       **so the `ori' in the ternary branch's delay slot is the NORMAL output of
       this construct, in a body that landed with no fight at all.**  Item 54's
       "no priority assignment reachable from a literal constant puts it there"
       is refuted by a landed function.  Found by grepping the OPERATOR and the
       assignment FORM (`? 0x<6 hex> : 0x<6 hex>') across `csrc/', not the
       operands: `0x80E080' and `0x709070' return nothing, and `0xC) = 0x<6 hex>'
       returns 235 colour stores.
       WHAT IT DOES NOT SETTLE: that witness's arm holds ONE memory reference
       and no inner gate, so it does not test the four-MEM arm here.  Ported
       literally it is a REGRESSION (see 62).

   58. ITEMS 42, 45 AND 55 NAME THE WRONG RULE, AND THE RIGHT ONE IS A
       ONE-CHARACTER FACT IN reorg.c.  All three say the `volatile' reads
       "poison" `fill_simple_delay_slots's backward scan so that every earlier
       candidate conflicts.  `mark_referenced_resources' does
           case MEM:
             ... res->memory = 1;
             res->volatil = MEM_VOLATILE_P (x);
       -- an **ASSIGNMENT, NOT AN `|='**.  `fill_simple_delay_slots' accumulates
       into ONE `needed' struct as it walks back, so each MEM it passes
       OVERWRITES `needed.volatil', and a NON-volatile MEM CLEARS the flag a
       volatile one set.  The scan therefore walks past volatile loads freely.
       The operative rule is:
         **the `ori' is eligible for the slot iff the FIRST memory reference
         AFTER it in the emitted stream is NON-volatile.**
       (`needed.memory' cannot block it either, because `resource_conflicts_p'
       wants `res1->memory && res2->memory' and the `ori' references no memory
       -- so item 45's `memory' clause is a second wrong blocker.)
       MEASURED, NOT READ.  In the non-volatile-condition cell (872 / 21) the
       emitted state-2 then arm is
           li $4,0x800000 / lw %lo / #nop / lw -20($2) / lhu 152($2) [volatile]
           / #nop / andi $2,$5,1 / beq / ori $4,$4,0xe080
       -- **the `ori' reached the delay slot WITH A VOLATILE LOAD STILL BETWEEN
       IT AND THE BRANCH**, because the non-volatile `lw -20' sits after it and
       cleared the flag.  In the parked body the first MEM after the `ori' is the
       volatile `lhu 0x98', and that single adjacency is the whole blockage.
       CONSEQUENCE: item 45's "its insn must be sched1 pick 2 or 3" and item 54's
       "the target's `ori' is pick 2" are both derived from an ADJACENCY
       requirement that does not exist.  Arm positions 2, 5, 6 and 7 all qualify:
         pos 2 (next MEM `lw %lo')      OK      pos 3 (next MEM `lhu 0x98') blocked
         pos 4 (next MEM `lhu 0x20')    blocked while that read is volatile
         pos 5 (next MEM `lw -0x14')    OK      pos 6, 7 (no MEM after)      OK
       and the parked body sits at pos 3, ONE SLOT from pos 2 and one from pos 4.

   59. ITEM 55's UNESTABLISHED PASS IS cse, AND IT IS NOT A MOVE.  Item 55 lists
       as a real gap: "WHICH PASS moves the non-volatile condition read out of
       the arm into the dominator.  I have the measurement and the destination
       word, not the pass.  It is not sched (different basic block) and there is
       no loop here."  Read off `tools/decomp/dump.sh' for that cell: in `.rtl'
       the arm holds
           (insn 337 (set (reg:HI 182)
                      (mem:HI (plus:SI (reg/v:SI 80) (const_int 32)))))
       immediately after the volatile `+0x98' read (insn 334, `mem/v:HI');
       in `.cse' **insn 337 is GONE** and insn 338's `and' reads
       `(subreg:SI (reg:HI 166) 0)' -- the pseudo the DOMINATOR's gate load set.
       So cse DELETES it (cse.c:6506's `! src_volatile' lookup), exactly as the
       SECOND agent said, and the extra `lhu $a1, 0x20($s2)' at word 129 is NOT
       the moved read: it is the price of keeping the RAW halfword live across
       the branch, which stops combine fusing the gate's
       `(set (reg:HI) (mem:HI))' + `sign_extend' into a single `lh'.  The -1 word
       is "the dominator grows a second load", not "the arm's read is hoisted",
       and no wrapper can pin a read that no longer exists -- which is why all
       nine of item 55's attempts read 872.

   60. WHY THE `ori' SITS AT ARM POSITION 3 -- sched2 READ ON THE PARKED BODY
       FOR THE FIRST TIME, AND IT IS A HAZARD GAP, NOT A RANK.  Basic block 11
       (state 2's ternary arm), parked body, `sched2':
           ;; insn[2252] lui $a0,0x80  priority 1   ;; insn[334] lhu 0x98  2
           ;; insn[ 322] lui %hi       priority 1   ;; insn[337] lhu 0x20  2
           ;; insn[ 325] lw  %lo       priority 1   ;; insn[327] lw -0x14  2
           ;; insn[2253] ori 0xE080    priority 1   ;; insn[339] andi      3
           ;; ready list at T-2: 327 (2) 2253 (1) 339 (3), now 339 327 2253
           ;; ready list at T-4: 2253 (1) 337 (2), now 337 2253
           ;; ready list at T-5: 2253 (1) 334 (2), now 334 2253
           ;; ready list at T-6: 2253 (1), now 2253
           ;; launching 325 before 2253 with no stalls at T-7
           ;; ready list at T-7: 2252 (1) 325 (1), now 325 2252
       picks T-1..T-9 = 341 339 327 337 334 2253 325 322 2252, i.e. emitted
       `lui 0x80 / lui %hi / lw %lo / ori / lhu 0x98 / lhu 0x20 / lw -0x14 /
       andi / beqz' (dbr then lifts 322 into the gate's slot).
       **At T-6 the `ori' is the ONLY ready insn**, and the "launching 325 ...
       at T-7" line says `lw %lo' was still held by the load-use hazard.  So the
       `ori' is emitted 4th because it FILLS THE LOAD-USE GAP between `lw %lo'
       and `lhu 0x98'.  **Target word 137 is that gap left EMPTY** -- which is
       the sharpest thing this park can say about the original build: its `ori'
       was not available to fill the gap.

   61. A NEW CELL, WORD-EXACT, AND THE FIRST IN THIS PARK IN WHICH TARGET WORD
       137 MATCHES.  State 2's then arm, `c' and the volatile `+0x98' read
       untouched:
           cv = 0x800000;
           __asm__("" : "=r"(cv) : "0"(cv));
           if ((*(volatile u16 *)(p + 0x20) & 1) != 0)
           {
               cv = 0x709070;
           }
           else
           {
               cv |= 0xE080;
           }
           *(u32 *)(c + 0xC) = cv;

           the body below, as parked              873 / 11   2 reg /0/ 5 op / 4 pos
           S2 then arm, the cell above            873 / 11   2 reg /1/ 4 op / 4 pos
           same, condition `== 0' and arms swapped 873 / 11  2 reg /1/ 4 op / 4 pos
           S3 then arm, the cell                  875 / 20
           BOTH then arms                         875 / 20
       Same row COUNT, different residue: `X 137 ori against nop' is GONE and
       state 2's three rows are now `R 142' (a branch displacement),
       `X 143 nop against ori' (the slot) and `R 150' (the register row).
       **WHY IT WORKS.**  Plain C cannot build it -- `cv = 0x800000; ... else
       cv |= 0xE080;' WITHOUT the tie is BIT-INERT at 873 / 11 in state 2, in
       state 3 and in both, because cse folds the pair back into one
       `CONST_INT' across the else block (item 52's fold, now also shown to
       cross a basic-block boundary).  The instruction-free tie defeats the
       fold, the `ori' becomes the else BLOCK's own insn, and the load-use gap
       at word 137 is left empty exactly as in the target.  Read off the
       emitted `.s', `jump2' then CROSS-JUMPS that `ori' with the flat arm's at
       a shared label:
           $L10:  lw %lo / li $4,0x800000 / lw -20 / lhu 152
           $L62:  ori $4,$4,0xe080
           $L60:  sw $4,12($6)
       which is why the word count is unchanged AND why the slot cannot be
       filled: the `ori' block is entered from two places, so `own_thread_p' is
       0.  (Per forest's 2026-11-30 ruling the tie is instruction-free and
       therefore ordinary C for landing purposes.)

       **COMPOSED WITH ITEM 41's `dp', THIS IS THE BEST OPCODE-AND-POSITION
       SHAPE THIS PARK HAS EVER HAD AT 873 WORDS:**
           item 41's S3 cell alone, reproduced EXACTLY   873 / 14  10/0/4/0
           item 41 + the tie in S2                      873 / 14  10/1/3/0
           item 41 + the tie in S3                      873 / 13   9/1/3/0
           item 41 + the tie in BOTH                    873 / 13   9/2/2/0
       At 873 / 13 the ONLY opcode rows left are the two unfilled delay slots
       (143 and 530); every `ori'-against-`nop' and every displaced-`high' row
       is closed, and there are ZERO position rows.  It is two rows worse than
       parked and the whole gap is item 34/41's nine PROVEN-immovable register
       rows (`$a1' for `$v0' on the cross-arm `high', pseudo 172's hard-$v0
       conflict).  **That is a residue of a kind this park has never produced
       and it is the one I would hand a permuter**, ahead of item 41's 873/14.
       RE-MEASURED ON THE REAL UNIT: parked 873/11 2/0/5/4, the S2 tie
       873/11 2/1/4/4, item 41 + both ties 873/13 9/2/2/0 -- all three identical
       to the standalone.

   62. WHY THE ELSE-BLOCK `ori' CANNOT REACH THE SLOT, DERIVED RATHER THAN
       SWEPT.  gcc lays out `if (E) T else F' as "branch-if-`!E' to F's label,
       T falls through".  So the `ori' arm is the FALL-THROUGH when the branch
       is `beqz' (source `if ((x & 1) != 0) ... else cv |= ...') and the BRANCH
       TARGET when it is `bnez' (source `if ((x & 1) == 0) cv |= ... else ...').
       `mostly_true_jump' returns 0 for EQ (fill from the fall-through) and 1
       for NE (fill from the target) -- so **reorg chooses the `lui 0x70' thread
       in BOTH senses**, and the `lui' is then rejected because it sets `$a0',
       which the taken path needs.  Both senses measured 873 / 11, 2/1/4/4,
       identically (item 61's table).  Only `condjump_expect_p' would flip it,
       which items 38 and 48 already set aside.
       **AND BLOCKING THE CROSS-JUMP IS NOT THE FIX.**  A bare `__asm__("")' is
       the documented cross-jump blocker (jump.c:2676-2681), and it costs the
       word the cross-jump was saving, every placement:
           tie + `__asm__("")' at the end of S2's FLAT arm    875 / 23
           tie + `__asm__("")' after the else arm's `|='      876 / 19
           tie + both                                         876 / 24

   63. CELLS I MEASURED, beyond items 57-62.  (Standalone with canaries; all
       canaries 873 / 11.)

       | spelling                                              | words | rows |
       |-------------------------------------------------------|-------|------|
       | the body below, as parked                             |  873  |  11  |
       | the landed witness's shape ported LITERALLY: no `cv',  |       |      |
       |   `*(u32 *)(c + 0xC) = (cond) ? A : B;' in BOTH S2     |       |      |
       |   arms, volatile condition kept                       |  874  |  23  |
       |   -- +1 word: without `cv' the two arms' stores read   |       |      |
       |      `sw v1,12(a2)' against `sw a0,12(a2)' and the     |       |      |
       |      cross-join of item 37 cannot fire.  Confirms      |       |      |
       |      item 37's control from the other direction.       |       |      |
       | same, condition NON-volatile                          |  872  |  28  |
       | `cv = 0x800000; ... else cv |= 0xE080;' NO tie,        |       |      |
       |   S2 / S3 / both                                      |  873  |  11  |
       |   -- BIT-INERT all three; cse folds it (see 61)        |       |      |
       | `cv = 0x80E080;' FIRST in the arm, then C, V, then     |       |      |
       |   `if (cond) cv = 0x709070;'  S2 / S3 / both          |  873  |  11  |
       |   -- BIT-INERT all three, so the LUID-of-the-hoisted-  |       |      |
       |      const axis is dead: the const insn ends up in     |       |      |
       |      the same place whether it is a statement or       |       |      |
       |      `jump.c:927's hoist                               |       |      |
       | S2 then-arm statement order V T C (c LAST)            |  874  |  22  |
       | S2 then-arm statement order T V C                     |  876  |  27  |
       | S2 then-arm statement order T C V                     |  876  |  27  |
       |   -- these three are the {C,V,T} orders with the       |       |      |
       |      PARKED all-volatile ternary, which no table in    |       |      |
       |      this park contained (item 45's orders all split   |       |      |
       |      the condition into `k3' and kept `cv' last).  All |       |      |
       |      three grow SIX immediate rows: the jump.c arm     |       |      |
       |      swap of item 52, triggered by moving the ternary  |       |      |
       |      off the end of the arm.                           |       |      |
       | S2 then-arm condition NON-volatile, `cv' kept          |  872  |  21  |
       |   (5/5/4/7) -- item 43 reproduced; word 137 closes,    |       |      |
       |   word 129 grows the second dominator load (see 59)    |       |      |
       | aimed at item 54's "the `ori' needs a LOAD in its      |       |      |
       |   producer chain": a tie fed by `c', which IS loaded   |       |      |
       |   -- `cv = 0x800000;                                   |       |      |
       |       __asm__("" : "=r"(cv) : "0"(cv), "r"(c));        |       |      |
       |       cv |= 0xE080; if (cond) cv = 0x709070;'          |  873  |  15  |
       |   same with the ternary instead of the `if'            |  873  |  15  |
       |   same without the `"r"(c)' input                      |  874  |  17  |
       |   -- 5 opcode rows unchanged in all three: the `ori'   |       |      |
       |      does not move, so either the priority did not     |       |      |
       |      lift or it lost the LUID tie-break.  NOT          |       |      |
       |      ESTABLISHED which.  Note `c' must be assigned     |       |      |
       |      BEFORE the tie or the tie reads an uninitialised  |       |      |
       |      `cv' -- the brief's gate-2 rule applies to a tie  |       |      |
       |      input exactly as it does to a duplicated arm.     |       |      |
       | KEEPING THE DEAD `+0x98' LOAD WITHOUT `volatile':      |       |      |
       |   `__asm__("" ::"r"(*(u16 *)(D_800814A8 + 0x98)));'    |       |      |
       |   in S2's THEN arm                                     |  873  |  23  |
       |   (2/0/3/18)  <-- **873 WORDS AND 3 OPCODE ROWS**      |       |      |
       |   in S2's FLAT arm                                     |  874  |  20  |
       |   in both S2 arms                                      |  874  |  32  |
       |   -- the pure input DOES keep the dead load at ZERO    |       |      |
       |      word cost and the slot DOES fill (opcode 5 -> 3), |       |      |
       |      and it costs 18 position rows because a no-output |       |      |
       |      asm is a FULL scheduling barrier (sched.c:1987)   |       |      |
       |      and reorders the whole arm.  This is the first    |       |      |
       |      cell in this park that keeps the discarded read   |       |      |
       |      without `volatile'.                               |       |      |
       | the same read folded into the TIE as a second input    |       |      |
       |   (an output makes it non-volatile, so NOT a barrier): |       |      |
       |   `cv = 0x800000;                                      |       |      |
       |    __asm__("" : "=r"(cv) : "0"(cv),                    |       |      |
       |             "r"(*(u16 *)(D_800814A8 + 0x98)));         |       |      |
       |    cv |= 0xE080; if (cond) cv = 0x709070;'             |  872  |  18  |
       |   same with the `|=' moved into an `else'              |  872  |  20  |
       |   -- -1 word: the `+0x98' load lands in `$t2' and       |       |      |
       |      moves past `lw -0x14', so the load-shadow `nop'   |       |      |
       |      at 137 is no longer printed.  The IDEA is right   |       |      |
       |      (non-volatile, non-dead, no barrier, and it gives |       |      |
       |      the `ori' a load in its producer chain); the      |       |      |
       |      placement is what costs.                          |       |      |

   64. **ROUTE 3 IS OPEN, AND IT IS MEASURED, NOT ARGUED: THE `ori' CAN BE PUT
       IN THE TERNARY BRANCH'S DELAY SLOT AT 873 WORDS WITH BOTH `volatile'
       READS INTACT.**  This is the cell item 63 lists at 873 / 15 and I went
       back and read its `sched2' and its `.s' rather than leaving it as a
       number.  S2's then arm:
           c = *(u8 **)(D_800814A8 - 0x14);
           *(volatile u16 *)(D_800814A8 + 0x98);
           cv = 0x800000;
           __asm__("" : "=r"(cv) : "0"(cv), "r"(c));
           cv |= 0xE080;
           if ((*(volatile u16 *)(p + 0x20) & 1) != 0)
           {
               cv = 0x709070;
           }
           *(u32 *)(c + 0xC) = cv;
       `sched2', basic block 11:
           ;; insn[337] lui 0x80   priority 1    ;; insn[327] lw -0x14  2
           ;; insn[339] the tie    priority 2    ;; insn[334] lhu 0x98  2
           ;; insn[341] ori 0xE080 priority 2    ;; insn[344] lhu 0x20  2
           ;; insn[346] andi       priority 3
           ;; ready list at T-2: 341 (2) 346 (3), now 346 341
           ;; ready list at T-3: 341 (2), now 341
           picks T-1..T-10 = 348 346 341 344 334 339 327 337 325 322
       **`priority(ori)' IS 2, exactly as item 54's own arithmetic predicts it
       would have to be**: the tie reads `c', which comes from the LOAD
       `lw -0x14', so the dump prints `priority(tie) = 2' and
       `priority(ori) = priority(tie) + insn_cost - 1 = 2'.  Note the `lui 0x80'
       is now the priority-1 insn and the `ori' outranks it, because the tie --
       not the `lui' -- is the `ori''s dependence predecessor.  The `ori' is picked at
       T-3 with the highest LUID of the priority-2 group and the emitted arm is
           lw %lo / li 0x800000 / lw -20($2) / #APP #NO_APP / lhu 152($2) /
           #nop / lhu 32($18) / #nop / andi / beq / **ori $4,$4,0xe080**
       -- the `ori' in the delay slot, BOTH volatile reads still present, 873
       words.  **So item 54's "a split CONST_INT has no producer, therefore the
       `ori' can never reach the slot" is wrong twice over: it can be given a
       producer, and it does not need pick 2 anyway (item 58).**
       WHAT IT COSTS, AND IT IS NOW A SMALL, NAMED THING: the tie reads `c', so
       `c' must be computed before it, and `lw -0x14' is emitted FIRST of the
       three memory references where the TARGET emits it LAST
           target  lhu 0x98 (138) / lhu 0x20 (139) / lw -0x14 (140)
           cell    lw -0x14       / lhu 0x98       / lhu 0x20
       which is the 6 position rows and the second load-shadow `#nop'.
       **THE NEXT CELL IS THEREFORE: FEED THE TIE FROM A LOADED VALUE THAT THE
       TARGET ALSO PLACES EARLY, SO `c' IS NOT DRAGGED FORWARD.**  My two
       attempts at that both cost a word, and the reason is the same both times
       -- naming the discarded read is not free:
           `vq = *(volatile u16 *)(D + 0x98);' feeding the tie,
             `c' first as parked                               874 / 20  2/5/4/9
           same with `c' assigned AFTER the tie                874 / 20  2/5/4/9
       Both lose the arm's `lui $a0, 0x80' from word 135 and the condition read
       from 139.  Untried, and each is one splice: a FRESH condition local
       feeding the tie (`k3 = *(volatile u16 *)(p + 0x20) & 1;' above the tie,
       the `if' reading `k3'), which is the one input the target computes at
       position 5; and the tie fed by `c' with the three statements reordered so
       that `lw -0x14' keeps the highest LUID of the group.

   65. **AND THE SAME ARITHMETIC SAYS WHY ITEM 63's PURE-INPUT CELL IS THE OTHER
       HALF.**  `__asm__("" ::"r"(*(u16 *)(D_800814A8 + 0x98)));' replacing the
       volatile read is 873 / 23 with THREE opcode rows, i.e. it closes both
       `ori'-against-`nop' rows at zero word cost -- because it does two things
       at once: it keeps the dead load live without `volatile' (so item 58's
       rule is satisfied: the first MEM after the `ori' is now non-volatile) AND
       it gives the `ori' chain a load.  The 18 position rows are the full
       scheduling barrier, which is unavoidable for a no-output asm
       (`sched.c:1987').  Item 64's tie is the SAME mechanism with the barrier
       removed, which is why it is the lead.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-56 are untouched in every cell
   except where a cell's own row says otherwise.  `c', `e', `k2', `o', `h',
   state 3's `+0x60' block, state 4's tail, state 1's C-A-B order, the three
   `0xFF' store positions and state 2's store-in-both-arms are byte-identical in
   all of them.  I varied ONLY the colour statement's control shape and constant
   split (61, 63), the two reads' volatility and how a non-volatile read is kept
   alive (58, 63), the three statement orders inside S2's then arm (63), and the
   composition of those with item 41's `dp' (61).  I changed NO prototype, NO
   arity, NO alias, NO declared width and NO shared struct field;
   `func_s65_800243E4_3', `D_80083780p' and `func_8003DF74''s signature are
   carried unchanged.  The `dp' local exists only in cells.  I did NOT re-run
   the five sweeps (items 35, 44, 51 record all five empty on this body) and I
   did NOT run the permuter.

   WHAT I ESTABLISHED FROM THE COMPILER'S OWN SOURCE: `mark_referenced_resources'
   assigns rather than ORs `res->volatil' for a MEM, and `resource_conflicts_p'
   needs `res1->memory && res2->memory' (item 58, `reorg.c' in
   scratch/gcc-src/cdk-gcc-b18); gcc's `if/else' layout plus
   `mostly_true_jump's EQ/NE verdicts make both senses choose the wrong thread
   (item 62).  WHAT I ESTABLISHED FROM DUMPS: cse deletes the arm's
   non-volatile condition read, with the `.rtl'/`.cse' insn numbers (item 59);
   the sched2 ready-list trace and the T-6 hazard gap (item 60).  WHAT I
   ESTABLISHED BY MEASUREMENT: items 61, 62, 63, plus the landed witness's
   emitted `ori'-in-delay-slot (item 57).
   Item 64 closes the gap I had first written here (it is the sched2 dump for
   the tie-fed-by-`c' cell): `priority(ori)' DID reach 2, the `ori' IS in the
   delay slot, and the residue is the load ORDER, not the slot.
   **NOT ESTABLISHED, and each is a real gap:**
     * Whether a non-barrier, non-volatile spelling of the discarded `+0x98'
       read exists at all in plain C.  I found none; the tie-input form is the
       only non-barrier carrier I measured and its placement cost a word.
     * I did not read `.greg' for any cell in item 61, so the 9 register rows
       there are assumed to be item 41's (the row texts match, the derivation
       is not re-run).

   NEW NAMED NEXT STEP.  Item 55's question is RETIRED -- it asked for a
   non-volatile condition read that is not hoisted, and item 59 shows the read
   is DELETED, not hoisted, so there is nothing to pin.  The question is now
   item 58's rule, and it has exactly three routes with their costs measured:
     1. **Keep the discarded `+0x98' read WITHOUT `volatile'** -- then the first
        MEM after the `ori' is non-volatile and the slot fills for free.  The
        pure-input asm does this at 873 words and 3 opcode rows and pays 18
        position rows ONLY because it is a full scheduling barrier.  **A carrier
        that keeps that load live without a barrier is the single highest-value
        thing left in this park**, and the tie-input form (item 63, 872/18) is
        one placement away.  Vary WHERE the tie sits and WHICH value it carries;
        do not vary the colour statement again.
     2. The condition read non-volatile (872/21), -1 word by item 59's second
        dominator load.  Closed unless something gives the dominator's gate load
        back its fused `lh'.
     3. **THE LEAD, AND IT IS OPEN BY MEASUREMENT (item 64).**  Give the `ori'
        a load in its producer chain with an instruction-free TIE, which lifts
        `priority(ori)' to 2 and puts the `ori' IN THE DELAY SLOT at 873 words
        with both volatile reads intact (873 / 15, 4 reg / 0 / 5 op / 6 pos --
        the opcode rows there are state 3's, state 2's slot is FILLED).  The
        whole remaining cost is that feeding the tie from `c' drags `lw -0x14'
        to the front of the three memory references.  **Vary WHAT THE TIE
        CARRIES, not the colour statement**: a fresh condition local is the
        untried input the target computes late enough, and naming the `+0x98'
        read costs a word (item 64's two cells).  Then apply the same cell to
        state 3 and compose with item 41's `dp'.
     4. **Hand the permuter item 41 + both ties at 873 / 13 (9 register / 2
        immediate / 2 opcode / 0 POSITION)** rather than item 41's 873/14.  Its
        whole residue is register, which is where the permuter's object diff is
        strongest, and no cell in this park has ever had zero position rows AND
        the displaced `high' closed at the same time.
     5. Not worth a compile: anything about the colour statement's own SHAPE
        (items 32, 36, 39, 50, 52, 53 and now 61/63 -- eight independent
        closures); the gate senses (items 47, 62); loop-note or prediction
        devices (item 48); the `o2'/loaded-value axis (36(e), 43, 51); the
        V-before-K and C-before-V arm orders (items 45, 46); a bare
        `__asm__("")' anywhere (36(d), item 62).

   OWNS jtbl_s65_80024048 -- unchanged by this run.  The body below is
   BYTE-IDENTICAL to s65b's/eb4ec0bd's/a334's/h406's/h340's, I added, removed,
   reordered and re-gated no arm, and no cell I kept touched a switch arm, so
   h321's/h406's/a334's standalone-compile reading
   (`.word $L28 / $L29 / $L33 / $L54 / $L72', strictly ascending emitted-address
   order, matching 0x800245F0 < 0x80024674 < 0x8002478C < 0x80024D98 <
   0x8002512C) stands and was NOT re-run.  It MUST be re-run before this body is
   ever landed.

   GATE (agent-s65j, 2026-12-01).  `parksplice.py func_s65_8002458C' into a
   private copy of committed `csrc/ovl_dng_s65.c' reported "873 words, 11 aligned
   differences" (22 declaration lines, placement 1 of 1);
   `aligndiff.py <copy> func_s65_8002458C --breakdown': 873/873, 11 rows,
   partition 2/0/5/4, 11 independent / 0 branch displacement.  `ovlverify.py'
   over all FIVE definitions in that copy, named literally, exit status read
   directly (exit 0): func_s65_8002405C 42/0, func_s65_80024104 184/0,
   func_s65_800243E4 67/0, func_s65_800244F0 39/0 and func_s65_8002458C
   873 words / 12 differing (masked).  The `onefunc.py' standalone reproduces
   873/11 and the partition exactly.  `csrc/', `include/' and `splat/' are
   unmodified -- `git status --short' over all three is empty, I never edited
   csrc/ and worked only in a private copy under `.agentwork/' with its own
   `AZURE_SCRATCH' and `TMPDIR'.  I ran no build.  NOT a landing.

   ================  ELEVENTH AGENT, agent-s65k, 2026-12-01.  873 / 11.  ================

   FIGURE UNCHANGED: 873 / 873 words, 11 aligned differences, partition 2
   register / 0 immediate / 5 opcode / 4 position (ovlverify 12 differing
   masked).  THE BODY BELOW IS UNCHANGED and I moved no rows.  Reproduced from
   a PRISTINE splice of committed `csrc/ovl_dng_s65.c' (`parksplice.py' printed
   "873 words, 11 aligned differences") and again on an `onefunc.py' standalone
   built from it, partition bit-identical.  ~35 new cells, a canary in every
   batch, every canary 873 / 11 with partition 2/0/5/4.  The four cells that
   matter were RE-MEASURED ON THE REAL UNIT COPY and agree with the standalone
   exactly.  NOT a landing.

   I WAS SENT TO RUN THE TENTH VISIT'S NAMED CELL (route 3, a fresh condition
   local feeding the tie).  **IT WORKS, AND IT TAKES THE PARK TO A RESIDUE SHAPE
   IT HAS NEVER HAD; IT ALSO TURNS OUT TO HAVE A FLOOR, WHICH I CAN DERIVE
   RATHER THAN SWEEP.**  Along the way the target's own listing settled which of
   the two routes is the real one.

   66. **ROUTE 3's NAMED CELL: BOTH DELAY SLOTS CARRY THE `ori' AT 873 WORDS,
       AND THE PARK's FIVE OPCODE ROWS BECOME TWO.**  Three conditions, and NO
       TWO OF THEM PAY WITHOUT THE THIRD:
         (a) the condition local must be the RAW read, `k3 = *(volatile u16 *)
             (p + 0x20);', with the `if' testing `(k3 & 1)'.  Anding into `k3'
             (`k3 = ... & 1;', `if (k3 != 0)') is ONE WORD SHORT -- see item 67.
         (b) it must be in BOTH colour blocks, not one.
         (c) it must be composed with item 41's `dp' in state 3's dominator.
       The cell, state 2's then arm (state 3's is the same with `*dp' for
       `D_800814A8', and state 3 also gets item 41's `dp = &D_800814A8;' between
       `if (p20 >= 7) {' and `if (p20 < 0xD)' with the store moved INTO both
       arms, exactly as item 41 specifies):

           c = *(u8 **)(D_800814A8 - 0x14);
           *(volatile u16 *)(D_800814A8 + 0x98);
           k3 = *(volatile u16 *)(p + 0x20);
           cv = 0x800000;
           __asm__("" : "=r"(cv) : "0"(cv), "r"(k3));
           cv |= 0xE080;
           if ((k3 & 1) != 0)
           {
               cv = 0x709070;
           }
           *(u32 *)(c + 0xC) = cv;

       `u32 *dp;' and `s32 k3;' are the only new declarations.  The `else' arms
       of both colour blocks are UNTOUCHED (`*(volatile u16 *)(D + 0x98);' and
       `cv = 0x80E080;'); in the composed cell they come out with no rows at all
       except registers, so do not touch them.

           parked body                                  873 / 11   2/0/5/4
           item 41's `dp' in S3 alone                   873 / 14  10/0/4/0
             (reproduced EXACTLY, including the partition)
           k3 cell, S2 only                             873 / 12   2/0/4/6
           k3 cell, S3 only                             873 / 11   2/0/3/6
           k3 cell, BOTH                                873 / 12   2/0/2/8
           `dp' + k3 in S2 only                         873 / 15  10/0/3/2
           `dp' + k3 in S3 only                         873 / 15  10/0/3/2
           **`dp' + k3 in BOTH**                        873 / 11   5/0/2/4
           `dp' in BOTH dominators + k3 in both         873 / 14   8/0/2/4
           `dp' + item 61's tie in both (tenth visit's
             handoff cell)                              873 / 13   9/2/2/0
             (reproduced EXACTLY)

       At `dp' + k3 in BOTH the emitted arm of each colour block ends
       `... / andi / beq / ori $4,$4,0xe080' -- **the first cell in this park's
       history with BOTH `ori'-against-`nop' pairs closed at 873 words**, with
       the symbol's `%hi' in the gate's delay slot in both blocks as the target
       has it, and the state-3 flat arm's displaced `high' closed as well.  Its
       whole residue is five register rows (150, 521, 522, 534, 537) plus ONE
       three-row fault repeated per block: target 135/522's `lui $a0, 0x80E080
       >> 16' one word early, built's `lui a0,0x80' against the target's `nop'
       at 137/524, and an inserted `andi v0,v0,0xffff' at 140/527.
       **IT DOES NOT BEAT THE PARKED BODY.**  11 rows against 11, and
       positionwise it is WORSE (ovlverify 16 differing against 12) because the
       `lui'/`lw %lo' transposition misses twice.  So the body below stays.  But
       it is the better permuter handoff: two rows and four register rows fewer
       than the 873/13 cell the tenth visit named, and the delay slots are
       already right.

   67. **WHY THE k3 CELL STOPS AT TWO OPCODE ROWS -- READ OFF sched2, AND IT
       CLOSES ROUTE 3 THE WAY ITEM 54 TRIED TO.**  `sched2' for state 2's arm in
       the ANDED variant (the 872-word one), basic block 11:
           ;; insn[322] lui %hi        priority 1
           ;; insn[325] lw %lo         priority 1
           ;; insn[342] li 0x800000    priority 1    <-- the colour's own `lui'
           ;; insn[334] lhu 0x98       priority 2
           ;; insn[337] lhu 0x20       priority 2
           ;; insn[327] lw -0x14       priority 2
           ;; insn[339]/[344]/[346]    priority 3
           ;; ready list at T-4: 327 (2) 339 (3) 342 (1), now 339 327 342
           ;; ready list at T-5: 327 (2) 342 (1), now 327 342
           ;; launching 337 before 327 with no stalls at T-6
           ;; ready list at T-6: 342 (1) 337 (2), now 337 342
           ;; ready list at T-7: 342 (1) 334 (2), now 334 342
           ;; ready list at T-8: 342 (1), now 342
           ;; launching 325 before 342 with no stalls at T-9
           ;; ready list at T-9: 325 (1), now 325
           ;; ready list at T-10: 322 (1), now 322
       Emitted (picks reversed, `dbr' then lifts 322 into the gate's slot):
       `lw %lo / li 0x800000 / lhu 0x98 / lhu 0x20 / lw -0x14 / andi / beq /
       ori' -- the `ori' IS in the slot and the arm is EIGHT words where the
       target has NINE.
       **The missing word is the target's `nop' at 137, and `li 0x800000' is
       sitting in it.**  Once the tie gives the `ori' a producer the `ori' is no
       longer the priority-1 lingerer, so the load-use gap between `lw %lo' and
       `lhu 0x98' is filled by the NEXT priority-1 insn in the block -- and that
       is the colour constant's own `lui'.  **`priority(li 0x800000) = 1' is not
       a spelling.**  `priority' accumulates over LOG_LINKS, i.e. over an insn's
       PRODUCERS, and a CONST_INT insn has none, so no C spelling can raise it
       and the constant's `lui' is ALWAYS available to fill that gap the moment
       the `ori' leaves it.  That is why the raw-read spelling is needed: the
       `andi 0xffff' it adds (the zero-extend of a volatile `u16' MEM named into
       a wider local -- combine will not substitute a volatile MEM into the
       `zero_extend', so it stays two insns) buys the lost word back.  So the
       k3 cell's remaining per-block fault is ONE derived thing with three
       faces, and **route 3's floor is two opcode rows and four position rows.**
       This is item 54's closure moved one insn to the left: there, no literal
       could give the `ori' a producer; here, nothing can take the `lui's
       priority-1 away.

   68. **TARGET WORD 137 IS THE ASSEMBLER's LOAD-DELAY NOP, WHICH SHARPENS
       ITEM 60 AND MAKES ROUTE 1 THE ONLY EXACT ROUTE.**  Target 0x800247A8..
       0x800247C8 reads
           lui $a0, (0x80E080 >> 16) / lw $v1, %lo(D_800814A8)($v0) / nop /
           lhu $v0, 0x98($v1) / lhu $v0, 0x20($s2) / lw $a2, -0x14($v1) /
           andi $v0, $v0, 0x1 / beqz / ori  [slot]
       and that `nop' is NOT a slot the scheduler left empty on purpose:
       `lhu 0x98' READS `$v1', which `lw %lo' loads one instruction earlier, so
       gas inserts it whatever the compiler emitted.  Therefore the target's
       pre-reorg stream is
           lui 0x80 / lw %lo / ori / lhu 0x98 / lhu 0x20 / lw -0x14 / andi /
           beqz
       -- **the parked body's stream exactly** (item 60's picks) -- and `reorg'
       MOVED the `ori' out of the gap into the delay slot, which is what leaves
       137 to the assembler.  **The parked body differs from the original build
       in `reorg' and in NOTHING ELSE.**  Item 60 said "its `ori' was not
       available to fill the gap"; the truth is the opposite and better: the
       `ori' DID fill the gap and was then taken out of it.
       Consequence, and it is the whole park now: by item 58's rule the `ori'
       is eligible iff the first MEM after it is non-volatile, and in that
       stream the first MEM after it is the volatile `lhu 0x98'.  So **route 1
       -- a non-volatile, live, position-pinned `+0x98' read -- is the only
       route that reproduces the target's arm instead of trading it for
       another**, and route 3 (item 66) reaches the delay slot by changing the
       stream, which is why it pays three rows per block to get there.
       The same reading rules out the one remaining reorg-side dodge: for the
       `ori' to be eligible with the `+0x98' read still volatile, sched2 would
       have to emit it AFTER `lhu 0x20' and BEFORE `lw -0x14', i.e. pick it at
       T-3 against priority-2 and priority-3 insns.  At priority 1 it cannot.

   69. **ROUTE 1 CELLS, AND THE SOURCE FACT ABOUT WHICH ASMS ARE BARRIERS.**
       `sched_analyze_2' (sched.c:1973 in scratch/gcc-src/cdk-gcc-b18) flushes
       every reg and all memory when `code != ASM_OPERANDS || MEM_VOLATILE_P
       (x)'.  gcc sets that volatile bit on any extended asm with NO OUTPUT
       OPERANDS, which is exactly why item 63's pure-input asm is a full
       barrier and a tie WITH an output is not.  **But an asm whose outputs are
       all DEAD is deleted, and its input load goes with it** -- that is a
       second trap on the same lever and it cost two of the cells below.
           read into a dead local, tie on it:
             `d = *(u16 *)(D + 0x98); __asm__("" : "=r"(d) : "0"(d));'  872 / 18
             -- `d' dead after the tie, so asm + load are both deleted
           **read INLINE in a tie on `c' (the only word-exact carrier found):
             `c = *(u8 **)(D - 0x14);
              __asm__("" : "=r"(c) : "0"(c), "r"(*(u16 *)(D + 0x98)));'
              with the parked ternary after it                        873 / 14
              (2/0/4/8)**
             -- the read is now free to move and sched puts it LAST of the
                arm's three MEMs where the target has it FIRST.  Emitted:
                `li 0x800000 / ori / lw %lo / lhu 0x20 / lw -0x14 / lhu 0x98 /
                <tie> / andi / beq / li 0x700000'.  The `ori' IS eligible (the
                first MEM after it is the non-volatile `lw %lo') but it is now
                two insns from the block head, and `fill_eager_delay_slots'
                takes the OTHER thread's `li 0x700000' into the slot instead.
           same with the constant split by hand, no `k3'                873 / 14
           read named into `d' first, tie on `c'                        874 / 20
           read named into `d' before `c', tie on `c'                   874 / 20
           read named into `d', tie on `cv' after the ternary           874 / 23
           tie on `cv' carrying the read, `c' LAST in the arm           873 / 17
           tie on `cv' carrying the read, `c' between tie and `if'      872 / 18
       **Naming the discarded read cost a word in all five namings**, which
       reproduces item 64's two cells from a different direction.  The open
       question route 1 leaves is one sentence: pin that non-volatile read at
       MEM position 1 of the arm's three.  Its only consumer is the tie, the
       tie's priority is 2, and a priority-2 MEM is scheduled as late as its
       consumer allows -- so the handle is the tie's own position, and every
       position I could give it either names the read (a word) or puts the tie
       in the join block.

   70. OTHER CELLS, all negative, all with a canary in the batch.
           k3 ANDED (`k3 = read & 1;', `if (k3 != 0)'), S2            872 / 16
             -- item 67's eight-word arm; 5 of the 16 rows are the branch
                displacements the lost word creates
           `u16 k3' instead of `s32 k3', S2                           872 / 16
             -- bit-identical partition to the anded cell: the tie's `"r"'
                promotes it anyway, the zero-extend is still paid, the word is
                still lost.  So the declared width is NOT the handle.
           tie fed by `c' (item 64's cell), S2, reproduced            873 / 15
             (4/0/5/6, identical to item 64)
           same with the volatile `+0x98' read moved BEFORE `c'       873 / 15
             (4/0/5/6) -- item 64's second untried cell, "reorder so `lw -0x14'
             keeps the highest LUID", is measured and INERT: the two volatile
             MEMs hold source order and `lw -0x14' floats either way
           tie fed by the LOADED GLOBAL VALUE -- `"r"(D_800814A8)' or
             `"r"(*dp)', which is the one load the target places FIRST in the
             arm, and the obvious reading of item 64's "feed the tie from a
             loaded value that the target also places early":
               S2 only                                               874 / 18
               `dp' + S3 only                                         874 / 22
               `dp' + both                                            875 / 26
               both, no `dp'                                          875 / 24
             -- the `"r"' forces the global's VALUE into a register of its own
                and gcc materialises a SECOND `lw %lo' for it.  A word-cost
                family, not a lead.
           `dp' + k3 in S2 + tie-fed-by-`c' in S3                     873 / 13
             (6/0/3/4)
           `dp' + tie-fed-by-`c' in S2 + k3 in S3                     873 / 19
             (12/0/3/4)
           `dp' + tie-fed-by-`c' in both                              873 / 28
             (20/0/4/4)

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-65 are untouched in every cell
   except where a cell's own row says otherwise.  `c', `e', `k2', `o', `h',
   state 3's `+0x60' block, state 4's tail, state 1's C-A-B order, the three
   `0xFF' store positions, state 2's store-in-both-arms and BOTH colour blocks'
   `else' arms are byte-identical in all of them.  I varied ONLY: which value an
   instruction-free tie carries and where the tie sits (66, 69, 70), the
   volatility and the carrier of the `+0x98' read (69), the declared width and
   the anded-versus-raw form of the condition local (66, 70), and the
   composition of those with item 41's `dp' in one or both dominators (66).  I
   changed NO prototype, NO arity, NO alias, NO declared width of anything
   shared and NO struct field; `func_s65_800243E4_3', `D_80083780p' and
   `func_8003DF74''s signature are carried unchanged.  `dp' and `k3' exist only
   in cells.  Per the dispatcher's instruction I did NOT re-run the five sweeps
   and did NOT run the permuter -- **but note that items 35/44/51's five empty
   sweeps are scoped to the PARKED body, and item 66's cell is a new body with a
   new residue shape, so refsweep/devsweep/stmtsweep/partsweep on IT are
   genuinely unmeasured.**

   WHAT I ESTABLISHED FROM THE COMPILER's OWN SOURCE: `sched_analyze_2's barrier
   test is `code != ASM_OPERANDS || MEM_VOLATILE_P (x)', so only an output-less
   asm is a full barrier (item 69); `priority' accumulates over LOG_LINKS, i.e.
   producers, so a CONST_INT insn is priority 1 and no spelling changes that
   (item 67).  WHAT I ESTABLISHED FROM DUMPS: the full sched2 ready-list trace
   for the anded cell's basic block 11, and the emitted arm for five cells
   (items 67, 69).  WHAT I ESTABLISHED FROM THE TARGET's OWN LISTING: word 137
   is a load-delay nop forced by `lhu 0x98' reading `lw %lo's result, so the
   target's pre-reorg stream is the parked body's (item 68).
   **NOT ESTABLISHED, and each is a real gap:**
     * I did not read `.greg' for item 66's cell, so its five register rows are
       assumed to be a subset of item 34/41's nine (the row texts are 150, 521,
       522, 534, 537 and four of item 41's ten carry the same texts).
     * Why `dp' + k3 is worth four rows in BOTH blocks and MINUS four in either
       one alone.  The non-additivity is reproduced on the unit and on the
       standalone, and I have no mechanism for it.

   NEW NAMED NEXT STEP.
     1. **Route 3 is CLOSED at 873/11, 5/0/2/4 (items 66, 67).**  Do not look
        for a spelling that empties the gap: the colour constant's `lui' is
        priority 1 by construction and will always fill it.
     2. **Route 1 is the only exact route (item 68), and its question is one
        line: pin the non-volatile `+0x98' read at MEM position 1 of the arm's
        three MEMs.**  The word-exact carrier exists (the read inline in a tie
        on `c', 873/14); it is the read's POSITION that is left, and the handle
        is the tie's position, not the read's spelling.  Naming the read is
        closed (seven cells across visits ten and eleven).
     3. **Hand the permuter item 66's cell -- `dp' + the raw-k3 tie in BOTH
        colour blocks -- at 873 / 11, 5 register / 0 immediate / 2 opcode / 4
        position**, not the tenth visit's 873/13.  Both delay slots are filled,
        both `high's are placed as the target places them, and the residue is
        five register rows plus one derived three-row fault per block.
        **DONE, AND IT PAID: SEE ITEM 71.  The park is now 873 / 10.**
     4. Before that, run the four sweeps ON ITEM 66's BODY: every recorded
        sweep negative in this park belongs to the parked body.
        **DONE on the 873/10 body: see item 72.**
     5. Not worth a compile: naming the discarded read; feeding a tie from the
        loaded global; the declared width of the condition local; anything
        about the colour statement's own SHAPE (now nine independent closures);
        plus everything item 65 lists.

   ---------------------------------------------------------------------------
   THE PERMUTER RUN, AND THE ROW IT FOUND.  873 / 10.
   ---------------------------------------------------------------------------

   71. **THE PERMUTER WAS RUN ON ITEM 66's CELL AND IT MOVED A ROW -- THE FIRST
       ROW THIS BODY HAS MOVED SINCE THE SEVENTH VISIT.**  The body above IS the
       find, reconstructed in house style and re-measured.

       THE RUN, figures verbatim from `nonmatchings/permlog.tsv':
           permimport --source <item 66's cell, the whole unit copy>
             -> "permsafe: 0 gte operand(s) hoisted", scaffolded clean
           permrun --minutes 3 --jobs 6
             -> 3m, 4654 iterations, **base=545, best=345**, rate=25.8/s,
                found = output-345-1, output-405-1, **output-405-2**,
                        output-445-1, output-450-1, output-470-1
       `base=545' is a REAL base, not `?', so the run is a measurement.  Note
       this base is NOT comparable to the 2026-12-01 dispatcher screen's
       `base=685': that one imported the 873/11 park, this one imported item
       66's cell, and permuter scores are only valid against their own base.

       GATE 1, MEASURE IT (`measure_finds.py func_s65_8002458C 6'; the park
       baseline it printed was the OLD 873/11 body):
           output-345-1   871 words   18 rows    <- best SCORE, one word short
           output-405-1   871 words   27 rows
           **output-405-2  873 words   10 rows**  <- the only improvement
           output-445-1   873 words   15 rows
           output-450-1   873 words   16 rows
           output-470-1   874 words   20 rows
       **The best-scoring find is a word short and 18 rows; the find that pays
       scored FOURTH.**  That is the two-condition screening rule doing its job
       in both directions at once -- score ordering and row ordering disagree
       completely here, and three of the four word-exact finds are worse than
       the base they came from.

       GATE 2, READ WHAT IT MEANS.  The find's ONE change from item 66's cell is
       in state 2's then arm: **the tie moves INSIDE the `if', ahead of
       `cv = 0x709070;', and `cv |= 0xE080;' is left unfed.**
           c = *(u8 **)(D_800814A8 - 0x14);
           *(volatile u16 *)(D_800814A8 + 0x98);
           k3 = *(volatile u16 *)(p + 0x20);
           cv = 0x800000;
           cv |= 0xE080;
           if ((k3 & 1) != 0)
           {
               __asm__("" : "=r"(cv) : "0"(cv), "r"(k3));
               cv = 0x709070;
           }
           *(u32 *)(c + 0xC) = cv;
       Semantics: `cv' is 0x80E080, becomes 0x709070 when the bit is set, and is
       stored -- IDENTICAL to the ternary the park carried for ten visits.  The
       tie reads `cv' and `k3', both assigned on the only path that reaches it,
       so the brief's gate-2 rule is satisfied; its OUTPUT `cv' is then
       overwritten, which is the one thing to notice (see below).  Both volatile
       reads are present exactly once, unconditionally within the arm, in the
       parked order.  No uninitialised read, no conditional volatile read made
       unconditional, no store/read-back, nothing moved past its initialising
       store.  State 3 is item 66's cell unchanged.

       GATE 3, SPLIT IT -- and the split is the interesting part, because **the
       permuter's change is INERT ON ITS OWN AND BIT-INERT AT THAT**:
           old parked body                              873 / 11   2/0/5/4
           item 66's cell (`dp' + k3 tie in both)       873 / 11   5/0/2/4
           **the find = item 66 with S2's tie moved in  873 / 10   5/0/3/2**
           S2's change ALONE on the old parked body     873 / 11   2/0/5/4
             -- **partition BIT-IDENTICAL to parked.**  With no tie between
                them `cv = 0x800000; cv |= 0xE080;' is folded back into one
                CONST_INT (item 52/61's fold) and the tie, whose only output is
                immediately overwritten, is DELETED (item 69's rule).  So state
                2 reverts exactly to the parked shape and the change is worth
                nothing by itself.
           S2's change + the k3 tie in S3, NO `dp'       873 / 11   2/0/3/6
           the find's S2 shape in BOTH arms + `dp'       873 / 14  10/0/4/0
       **So the row is a three-way coincidence: it needs `dp' in state 3, route
       3's tie in state 3, and state 2 REVERTED to the parked shape by a device
       that compiles to nothing.**  Changes that only pay together, for the
       third time on this park (items 30, 66, 71).

       WHAT THE 10 ROWS ARE, priced from the 873-word body:
         * 3 rows, state 2 (target words 137, 143, 150): the parked body's own
           state-2 residue, unchanged -- `ori' against `nop' at 137, `nop'
           against `ori' at 143, and the `lhu 0x98' register row at 150.  State
           2's delay slot is NOT filled in this body; item 66's cell fills it
           and pays four rows elsewhere for it.
         * 7 rows, state 3 (521, 522, 522/523, 523/524, 527, 534, 537): route
           3's shape -- the `lui 0x80' one word early, the `lui' against the
           target's `nop', the inserted `andi 0xffff', and four register rows.
           Item 67 derives why those three cannot be removed.
       The old body's state 3 was EIGHT rows, so the whole gain is there.

       FOR THE RECORD, THE TRADE THE PARK NOW MAKES.  Item 66's cell fills BOTH
       delay slots (2 opcode rows) and this body fills only state 3's (3 opcode
       rows), but this body is one row better overall and FOUR rows better on
       ovlverify's positionwise count (12 against 16, the old body's 12).  If a
       later visit closes state 2 by route 1, item 66's cell is the body to put
       it on, not this one.

   72. THE FIVE SWEEPS, RE-RUN ON THE 873/10 BODY -- because items 35/44/51's
       five empty sweeps belong to the OLD body and a sweep's negative is scoped
       to the body it was swept on.  Each sweep's own reported base was checked
       against the measured 10 rows before its result was believed, which is the
       contamination test the brief requires.
           partsweep   base 10 rows, 873/873; final 10 rows -- "no partition
                       helps".  Standalone agreement checked by the tool itself
                       ("standalone agrees (10 rows, 873 words) -- sweeping
                       there").
           refsweep    base 10, final 10 -- "no cancelled pair helps"
           devsweep    base 10, final 10 -- "no wrapper helps".  It reports
                       "295 statement(s), 17 name(s) -> 5310 candidates per
                       round", so this is a wide negative, not a thin one.
                       **It also reports "0 device(s) already in the body",
                       i.e. devsweep does NOT see the two instruction-free
                       `__asm__' ties as devices** -- worth knowing before
                       reading any future devsweep result on this body.
           stmtsweep   base 10, final 10 -- "no safe move helps", over
                       "8 movable assignment(s)"
           widthsweep  base 10, final 10 -- "no width change helps"
       **ALL FIVE EMPTY, and every one of the five printed its own base as 10
       rows / 873 words**, matching the measured figure, so none of the five is
       contaminated.  Three of them also printed "standalone agrees (10 rows,
       873 words) -- sweeping there".  So items 35/44/51's finding survives the
       body change: the sweep space is closed on the 873/10 body as well, and
       the empty results are now scoped to THIS body rather than the old one.

   WHAT THE NEXT VISIT SHOULD DO, FROM THE 873/10 BODY.
     * **State 2 is the whole opening and it is worth 3 rows.**  Its residue is
       the ORIGINAL three rows this park has carried since the seventh visit
       (137, 143, 150) and item 68 says exactly what is wrong: the first MEM
       after the `ori' is the volatile `lhu 0x98', so reorg will not lift the
       `ori' into the slot.  Route 1 -- a non-volatile, live, position-pinned
       `+0x98' read -- is the only fix that does not trade rows elsewhere, and
       its one open question is the read's POSITION (item 69).
     * **If route 1 is solved, put it on ITEM 66's CELL, not on this body.**
       Item 66's cell already fills state 2's slot and differs only in paying
       four rows elsewhere for it; if state 2's slot comes free, that cell's S2
       spelling becomes redundant and this body's S2 becomes the right base.
       Measure both.
     * State 3's 7 rows are closed by derivation (item 67) except for four
       register rows, which is what a permuter is for -- but note this run
       already screened state 3: the find it returned changed only state 2.
     * A SECOND permuter run on THIS body is worth three minutes and no more.
       Import it fresh (`permimport --source' a copy carrying it): permuter
       scores are only valid against their own base, and this base is not the
       545 recorded in item 71.


   ================  TWELFTH AGENT, agent-s65l, 2026-12-01.  873 / 8.  ================

   FIGURE: 873 / 873 words, **8 aligned differences**, partition 5 register /
   0 immediate / 1 opcode / 2 position, ovlverify **10 differing masked**.
   Reproduced from a PRISTINE `parksplice' of committed `csrc/ovl_dng_s65.c'
   (the eleventh visit's body measured 873 / 10 there before I touched
   anything) and on an `onefunc' standalone built from it, partition
   bit-identical.  ~90 cells, a canary in every batch, every canary 873 / 10
   with partition 5/0/3/2.  The two cells that matter were RE-MEASURED ON THE
   REAL UNIT COPY and agree with the standalone exactly.  NOT a landing.

   I WAS SENT TO CLOSE STATE 2's THREE ROWS BY ROUTE 1 -- "pin the non-volatile
   `+0x98' read at MEM position 1 of the arm's three MEMs; the handle is the
   TIE'S POSITION".  **Route 1 is CLOSED, and not because the carrier is
   missing: the handle named in item 69 cannot exist, for a reason in
   `reorg.c' that no visit had read.  State 2's rows then came down anyway, by
   a DIFFERENT mechanism that item 67 had already half-derived.**

   73. **`stop_search_p' (reorg.c:684) ENDS `fill_simple_delay_slots'' BACKWARD
       SCAN AT ANY ASM INSN, SO NO INSTRUCTION-FREE ASM CAN EVER SIT BETWEEN A
       BRANCH AND THE `ori' IT IS MEANT TO RELEASE.**  Verbatim:

           case INSN:
             return (GET_CODE (PATTERN (insn)) == SEQUENCE
                     || GET_CODE (PATTERN (insn)) == ASM_INPUT
                     || asm_noperands (PATTERN (insn)) >= 0);

       `asm_noperands' returns >= 0 for an EXTENDED asm too, so a tie
       `__asm__("" : "=r"(x) : "0"(x))' stops the scan exactly as a bare
       `__asm__("")' does.  This is a FOURTH cost of an instruction-free asm,
       alongside the three the brief lists, and it is the one that bit here.
       MEASURED, twice, before I read the source: a tie whose only effect was
       to sit between `lw %lo' and the loads moved the `ori' to arm position 2
       -- where item 58's own table says it is eligible, the next MEM being the
       non-volatile `lw %lo' -- and **the slot was still not filled**, because
       the scan stopped at the tie.  Cells, all with `base' a fresh `u32'
       holding `D_800814A8' and the tie on it:
           tie on `base', `c' and the `+0x98' read both through `base'  873 / 12
             (5/0/3/4) -- the tie lands BETWEEN `lw %lo' and the constant pair
             and pushes `li 0x800000' into the load-use gap
           same with the colour constant moved above the loads (so the tie
             outranks the `ori' on LUID)                                874 / 15
             (5/5/2/3) -- the `ori' reaches arm position 2, the gap becomes
             a `nop' (+1 word), and the slot stays EMPTY: this is the cell
             that made me read `stop_search_p'
           tie on `base' with `c' kept on `D_800814A8' (two live copies)
             873 / 14 (7/0/3/4), 874 / 17 and 875 / 21 across three placements
             -- the two 874/875 cells grow a SECOND `lw %lo'
           tie on the PARAMETER `p', two placements                     874 / 118
             -- a tie on a parameter used in every arm of the switch wrecks
                the whole allocation; 105 of the 118 rows are register
       **CONSEQUENCE FOR THE WHOLE PARK: an asm device can only ever help the
       delay slot from BEFORE the released insn, or from a block the scan does
       not enter (after the branch).**  Item 69's "the handle is the tie's own
       position" asked for the one placement that is unreachable.

   74. **ROUTE 1's CARRIER EXISTS AND IS WORD-EXACT, AND IT IS STILL NOT THE
       ANSWER -- ITS RESIDUE IS THE LOAD ORDER, AND THE LOAD ORDER IS NOT A
       SOURCE-ORDER LEVER.**  Per item 73 the tie has to live after the branch.
       The inner `if' arm (`cv = 0x709070;') is such a block, and the only
       live-out value there is `c', so:

           vq = *(u16 *)(D_800814A8 + 0x98);      <-- NON-volatile, NAMED
           c = *(u8 **)(D_800814A8 - 0x14);
           k3 = *(volatile u16 *)(p + 0x20);
           cv = 0x800000;
           cv |= 0xE080;
           if ((k3 & 1) != 0)
           {
               __asm__("" : "=r"(c) : "0"(c), "r"(vq));
               cv = 0x709070;
           }
           *(u32 *)(c + 0xC) = cv;

       **873 WORDS, 13 rows, 5 register / 0 immediate / 2 opcode / 6 position,
       with the `ori' IN STATE 2's DELAY SLOT** -- so route 1 does work, at
       zero word cost, and naming the read is NOT the thing that costs a word
       (item 69's five namings cost one for a different reason: they all put
       the tie in the arm).  Two traps on the way, both from item 69's own
       rule that a dead-output asm is deleted with its input load:
           tie output `cv', overwritten by `cv = 0x709070'    872 / 17
           a separate tie whose output is `vq' itself          872 / 17
           `s32 vq' instead of `u32 vq'                        872 / 17
             -- all three DELETE the asm and the `lhu 0x98' with it; the arm
                is eight words and the `ori' is in the slot anyway
           the tie AFTER `cv = 0x709070;' (so `cv' is live)    874 / 22
             -- now the tie is the first insn the `j'-slot scan meets, so the
                `ori 0x9070' never reaches the `j' delay slot: item 73 again
       **AND THE READ's POSITION IS NOT REACHABLE FROM SOURCE ORDER.  All
       TWENTY-FOUR orders -- the six permutations of the three reads crossed
       with the four positions of the `cv' constant pair -- measure
       IDENTICALLY at 873 / 13**, with a canary every six cells.  So item 69's
       open question has an answer and the answer is "no spelling": the three
       MEMs are placed by sched2 and not by you.
       WHY, off the two sched2 dumps (block 11, the parked body and this cell).
       In the target BOTH halfword loads land in `$v0' -- `lhu $v0,0x98($v1)'
       then `lhu $v0,0x20($s2)', the first one dead -- so there is a HARD-REG
       output dependence between them, which is what pins their order and what
       makes `priority(lhu 0x20) = 2' and `priority(andi) = 3' in the parked
       body.  A carrier that keeps the `+0x98' value LIVE cannot share `$v0'
       with the load that overwrites it, so it loses that dependence and the
       load floats.  **"Live" and "position-pinned" are mutually exclusive
       here**, which is the real closure of route 1.

   75. **ITEM 68 IS WRONG, AND DERIVABLY SO: THE PARKED STREAM CANNOT PRODUCE
       THE TARGET UNDER `reorg' AT ALL.**  Item 68 concluded "the parked body
       differs from the original build in `reorg' and in NOTHING ELSE".  Walk
       `fill_simple_delay_slots' backward from state 2's `beqz' over the parked
       stream `li / lui %hi / lw %lo / ori / lhu 0x98 / lhu 0x20 / lw -0x14 /
       andi / beqz', keeping `needed' and `set' as the code does:
           andi      sets $v0, which the branch NEEDS            rejected
                     set += $v0,  needed += $v0
           lw -0x14  resource test PASSES but it is a load, and
                     `dslot' is "yes" for type `load' while
                     `define_delay' for `branch' demands
                     `dslot = no' and `length = 1' (mips.md)     not eligible
                     set += $a2,  needed += $v1, volatil = 0
           lhu 0x20  sets $v0, now IN `set'                      rejected
                     needed.volatil = 1
           lhu 0x98  sets $v0, in `set'                          rejected
                     needed.volatil = 1
           ori       `insn_sets_resource_p (ori, &needed)' ->
                     `resource_conflicts_p' -> `res2->volatil'   rejected
       -- and the insn before `li' is the gate's JUMP_INSN, so the scan stops
       with the slot EMPTY.  That is exactly what the parked body emits.  **So
       the original build's pre-reorg stream was NOT the parked body's**, and
       item 68's "the target's pre-reorg stream IS this body's stream" is
       false.  What IS true from item 68 is the smaller half: word 137 is the
       assembler's load-delay `nop', forced by `lhu 0x98' reading `lw %lo''s
       `$v1'.
       The positive form, and it is what item 77's cell satisfies: the `ori'
       must be emitted AFTER the volatile `lhu 0x98' (arm position 7, 8 or 9,
       so that the last MEM the backward scan overwrites `volatil' with is the
       non-volatile `lw -0x14' or none at all) **while the load-use gap after
       `lw %lo' stays EMPTY**.  Two insns want that gap: the `ori' (priority 1
       in the parked body, hence item 60's reading) and the colour constant's
       own `li 0x800000', also priority 1 and, by item 67, unraisable.  Item 66
       moved the `ori' out and the `li' moved in.  **The missing piece was never
       the `ori' -- it was a way to keep the `li' OUT.**

   76. **THE LEVER: A SECOND, PRIORITY-1 TIE ON `cv' BETWEEN `cv = 0x800000;'
       AND ROUTE 3's TIE.  IT KEEPS THE `li' UNREADY AT THE GAP, AND IT IS
       LEGAL AND INSTRUCTION-FREE.**

           cv = 0x800000;
           __asm__("" : "=r"(cv) : "0"(cv));             <-- tie 2, NEW
           __asm__("" : "=r"(cv) : "0"(cv), "r"(k3));    <-- route 3's tie
           cv |= 0xE080;

       Mechanism, and it is the mirror image of item 67's closure rather than a
       counter-example to it.  sched2 runs backward and an insn is ready only
       when all its in-block CONSUMERS are scheduled.  In item 66's cell the
       `li''s only consumer is route 3's tie, whose priority is 2 because it
       reads `k3' off a load, so the tie is picked early among the priority-2
       group, the `li' becomes ready well before the load-use gap, and -- being
       the only priority-1 insn still ready there -- it takes the gap.  Tie 2
       inserts a priority-1 consumer between them: it is picked AT the gap
       step, it emits nothing, and the `li' is not ready until one step later,
       by which time `lw %lo' and `lui %hi' outrank it.  The `li' lands at word
       135 where the target has it and the gap is left to the assembler.
       Tie 2 is emitted BETWEEN `lw %lo' and the loads, i.e. BEFORE the `ori',
       so item 73's scan reaches the `ori' first and never sees it.
       **PRICED ALONE, ON THE RAW-READ (item 66) ARM, TIE 2 IS A ONE-WORD
       REGRESSION, AND THAT IS THE WHOLE REASON IT HAD TO BE PAIRED:**
           item 66's arm in state 2, no tie 2                  873 / 11  5/0/2/4
             (reproduces item 66's cell on this body EXACTLY)
           + tie 2 in state 2                                  874 / 14  5/5/1/3
           + tie 2 in state 3                                  874 / 15  5/7/2/1
           + tie 2 in BOTH                                     875 / 16  5/9/ZERO/2
       Zero opcode rows at 875 words: tie 2 closes every `ori'-against-`nop'
       and every displaced-`high' row this park has ever carried, and costs one
       word per block.  **The word it costs is the word item 67's `andi 0xffff'
       was buying back.**  Item 67: the RAW read spelling is needed "because
       the `andi 0xffff' it adds buys the lost word back".  With tie 2 the word
       is no longer lost, so the compensation is surplus -- and the partner is
       the ANDED spelling item 70 had rejected at 872 / 16 for being one word
       SHORT.  Changes that only pay together, for the fourth time on this park
       (items 30, 66, 71, 76).

   77. **THE TWO CELLS.  ANDED CONDITION LOCAL + TIE 2.**  The anded spelling is
       `k3 = *(volatile u16 *)(p + 0x20) & 1;' with the `if' reading
       `if (k3 != 0)'; route 3's tie still carries `k3'.

         (A) **THE BODY ABOVE -- anded + tie 2 in STATE 2 ONLY, state 3 left as
             the eleventh visit's raw item-66 arm with item 41's `dp':
             873 / 873, 8 rows, 5 register / 0 immediate / 1 opcode / 2
             position, ovlverify 10 masked.**  state 2's THEN arm is now row-free:
             words 137 and 143 -- the `ori'-against-`nop' pair this park has
             carried since its seventh visit -- are BOTH closed, and nothing
             between words 135 and 146 differs any more.  **Note while reading
             the older prose that the third of state 2's "three rows", row 150,
             is NOT in the then arm at all**: the then arm is words 135-146
             (0x800247A4-0x800247D4) and row 150 is 0x800247E4, the FLAT arm's
             dead `lhu 0x98'.  So the 8 rows are row 150 plus state 3's seven:
             150, 521, 522(-), 523, 524, 527(+), 534, 537.
         (B) **THE PERMUTER HANDOFF -- anded + tie 2 in BOTH colour blocks:
             873 / 873, 9 rows, 9 register / 0 immediate / 0 opcode / 0
             POSITION, ovlverify 9 masked.**  `aligndiff --breakdown' prints
             its own note on this one: "right word count, no opcode and no
             position rows -- this body is STRUCTURALLY COMPLETE and its whole
             residue is allocation.  A rank by row count understates it."  No
             cell in this park's twelve visits has been structurally complete
             before.  Its nine rows are 150 and 537 (the two flat arms' dead
             `lhu 0x98' in `$v0' where the target uses `$v1') plus state 3's
             then-arm as one block with `$v0'/`$v1' transposed and the `%hi' in
             `$a1' instead of `$v0' (521, 523, 525, 526, 527, 528, 534) -- item
             34/41's cluster, unchanged in kind.
         THE FULL TABLE (standalone, canary every two or three cells, every
         canary 873 / 10):
           the eleventh visit's body                           873 / 10  5/0/3/2
           (A) anded + tie 2, state 2 only                     873 /  8  5/0/1/2
           (B) anded + tie 2, BOTH                             873 /  9  9/0/0/0
           anded + tie 2 state 3 only                          873 / 12 10/0/2/0
           anded, NO tie 2, state 2 only                       872 / 15  5/5/2/3
           anded, NO tie 2, both                               871 / 22  9/9/2/2
           anded state 2 + RAW state 3, tie 2 both             874 / 13  5/7/0/1
           RAW state 2 + anded state 3, tie 2 both             874 / 15  9/5/0/1
           tie 2 placed AFTER route 3's tie, state 2           872 / 15  5/5/2/3
           tie 2 DOUBLED in state 2                            874 / 14  5/5/1/3
         Both (A) and (B) are legal C: `k3' and `cv' are assigned on the only
         path that reaches either tie, and tie 2's output `cv' is read by
         `cv |= 0xE080'.  Per forest's 2026-11-30 ruling both ties are
         instruction-free and therefore ordinary C for landing purposes.

   78. **ITEM 41's `dp' IS NOW A LIABILITY IN STATE 3, BUT ONLY IN A BODY THAT
       READS `*dp' IN BOTH ARMS -- AND MY FIRST MEASUREMENT OF THAT WAS A
       DIFFERENT PROGRAM.  RECORDED BECAUSE THE TRAP IS THE PARK's OWN.**
       Deleting `dp = &D_800814A8;' and the then-arm's `*dp' while leaving the
       FLAT arm reading `*dp' measured **873 / 6, 3 register / 0 immediate /
       1 opcode / 2 position** -- which would have been the best figure in this
       park's history and is undefined behaviour: `dp' is then read
       uninitialised on the flat path.  The legal version, with BOTH state-3
       arms on `D_800814A8' directly and `u32 *dp;' dropped, is **874 / 13,
       2/7/1/3**.  The brief's rule holds exactly as written: an unsafe find is
       not a lower bound on what safe C can do, and 6 is not "the floor".
       Two legal `dp' cells for the record, both on cell (A)'s state 2:
           `dp' in state 3 only (cells A and B above)          873 / 8, 873 / 9
           `dp' in state 2's dominator as well, `*dp' in all
             four colour arms                                  873 / 18 18/0/0/0
             -- also structurally complete, and eighteen register rows
       And three flat-arm variations, none of which moves row 150 or 537:
           state 2's flat arm, volatile read BEFORE `c'        873 /  9  4/0/1/4
           state 3's flat arm, volatile read BEFORE `c'        873 /  9  4/0/1/4
           flat arm constant split with a tie (item 61's shape) 874-875, 16-23

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-72 are untouched in every cell
   except where a cell's own row says otherwise.  `c', `e', `k2', `o', `h',
   state 3's `+0x60' block, state 4's tail, state 1's C-A-B order, the three
   `0xFF' store positions, state 2's store-in-both-arms and (except in item
   78's three explicitly-labelled cells) BOTH colour blocks' `else' arms are
   byte-identical in all of them.  I varied ONLY: the presence and placement of
   a SECOND instruction-free tie on `cv' (76, 77); the anded-versus-raw form of
   the condition local (77); the carrier, volatility and declared width of the
   `+0x98' read and the block its tie sits in (73, 74); the source order of the
   arm's three reads and of the constant pair (74, all 24 cells); and the
   presence of item 41's `dp' in one, both or neither dominator (78).  I changed
   NO prototype, NO arity, NO alias, NO declared width of anything shared and NO
   struct field; `func_s65_800243E4_3', `D_80083780p' and `func_8003DF74''s
   signature are carried unchanged.  **The DECLARATIONS block is unchanged: the
   body above needs no new declaration at all** -- `k3' and `dp' were already
   there and `vq'/`base' exist only in rejected cells.

   WHAT I ESTABLISHED FROM THE COMPILER's OWN SOURCE: `stop_search_p'
   (reorg.c:684) stops the delay-slot scan at any asm, extended ones included
   (item 73); `define_delay' for `branch' in `config/mips/mips.md' demands
   `dslot = no' and `length = 1', and `dslot' is "yes" for type `load', so no
   load in the arm is ever a delay-slot candidate (item 75); the
   `mark_referenced_resources' ASM_OPERANDS case assigns `res->volatil =
   MEM_VOLATILE_P (x)' just as the MEM case does, so an asm would clear the
   flag if it could be reached at all -- which item 73 says it cannot;
   `rank_for_schedule' is priority, then class-relative-to-the-last-scheduled-
   insn, then INSN_LUID.  WHAT I ESTABLISHED FROM DUMPS: the full sched2
   ready-list trace of block 11 for the eleventh visit's body and for item 74's
   cell, including the hard-reg output dependence between the two `lhu's that
   pins their order (item 74).  WHAT I ESTABLISHED BY DERIVATION: item 75's
   backward walk, which refutes item 68.
   **NOT ESTABLISHED, and each is a real gap:**
     * I did not read `.greg' for cell (A) or cell (B), so cell (B)'s nine
       register rows are ASSUMED to be item 34/41's cluster from their row
       texts, not re-derived.  Cell (B) is the body on which that derivation
       should be re-run, because it is the first one whose residue is nothing
       else.
     * WHY tie 2 is worth 2 rows in state 2 and MINUS 3 in state 3 (cell (A)
       against cell (B)) is not explained.  The same non-additivity item 66
       recorded for `dp' + k3, one block over.
     * **ITEM 76's MECHANISM IS DERIVED, NOT DUMPED.**  I read the `sched2'
       ready-list trace of block 11 for the ELEVENTH VISIT's body and for item
       74's cell, and the readiness model in item 76 is what those two traces
       plus `rank_for_schedule' imply.  I did NOT dump `sched2' for cell (A) or
       cell (B), so "tie 2 is the insn picked at the gap step" is a prediction
       that happens to produce the right stream, not a line I read.  It is one
       `dump.sh' run to settle, and the check is whether tie 2 appears in the
       pick sequence immediately before `lw %lo' with the `li' after it.
       **What IS measured is the whole point regardless: tie 2 alone costs one
       word per block and closes every opcode row, and paired with the anded
       condition local it costs nothing** (item 76's and item 77's tables).
     * Whether cell (B)'s `$v0'/`$v1' transposition is reachable at all.  Item
       34 says the cross-arm `high' can never get `$v0'; that was measured on a
       body six visits old and cell (B) is a new allocation.

   NEW NAMED NEXT STEP.
     1. **Hand the permuter CELL (B) -- 873 / 9, 9 register / 0 immediate /
        0 opcode / 0 position.**  Its residue is entirely allocation, which is
        where the permuter's object diff is strongest, and this is the first
        structurally complete body this function has had.  Import it fresh;
        the bases recorded in item 71 (545, 685) belong to other bodies.
     2. **Read `.greg' for cell (B)** and compute `allocno_compare' over its
        own `;; Function' section, scoped per the brief.  Read `;; N conflicts:'
        FIRST: item 34's claim is a conflict claim and it has never been
        re-tested on a body whose stream is right.
     3. Rows 150 and 537 are one fault twice: both flat arms load the dead
        `+0x98' halfword into `$v0' where the target uses `$v1'.  The target's
        choice means its dead pseudo CONFLICTS with the base pseudo that
        `$v0' holds; ours does not.  That is a conflict question, not an order
        one, and it is worth 2 rows in both cells.
     4. Not worth a compile: any asm device BETWEEN a branch and the insn it
        is meant to release (item 73 -- this closes item 69's named handle and
        every "vary the tie's position" cell with it); naming the `+0x98' read
        (item 74 plus item 69's five); the source order of state 2's three
        reads or of its constant pair (item 74, all 24 orders bit-identical);
        the declared width of the condition local (item 70); anything about the
        colour statement's own SHAPE (now ten independent closures).

   GATE (agent-s65l, 2026-12-01).  BEFORE: `parksplice.py func_s65_8002458C'
   into a private copy of committed `csrc/ovl_dng_s65.c' reported "873 words,
   10 aligned differences" and `aligndiff --breakdown' 873/873, 10 rows,
   partition 5/0/3/2, 10 independent / 0 branch displacement -- the eleventh
   visit's figure, reproduced before anything was changed.  The `onefunc'
   standalone built from that splice reproduced 873 / 10 and the partition
   exactly.  AFTER: cell (A), the body now in this file, measures 873/873 at
   **8 aligned differences**, partition **5 register / 0 immediate / 1 opcode /
   2 position**, 8 independent / 0 branch displacement, on the standalone AND
   on a real unit copy; `ovlverify' over all FIVE definitions in that unit copy,
   named literally (exit 0): func_s65_8002405C 42/42 0 differing,
   func_s65_80024104 184/184 0, func_s65_800243E4 67/67 0, func_s65_800244F0
   39/39 0, func_s65_8002458C 873 words / **10 differing (masked)**.  Cell (B)
   on its own real unit copy: 873/873, **9 rows, 9/0/0/0**, four siblings
   0 differing, func_s65_8002458C 873 / **9 differing (masked)**.
   `csrc/', `include/', `splat/' and `tools/' are unmodified -- `git status
   --short' over all four is empty, I never edited csrc/ and worked only in
   private copies under `.agentwork/s65l/' with their own `AZURE_SCRATCH' and
   `TMPDIR'.  I ran no build and I did not run the permuter.
   **NOT a landing: 8 rows, not 0.**

   OWNS jtbl_s65_80024048 -- **RE-SETTLED BY COMPILING AGAIN for the twelfth
   visit's body, because it changes statements inside switch arm 2 (cell (A))
   and arms 2 AND 3 (cell (B)).**  A standalone `tools/cdkgcc -O2 -G0 -Iinclude
   -Ipsyq/include -Icsrc -S' emits `.rdata / .align 3 / .word $L3 / $L4 / $L8 /
   $L28 / $L45' for BOTH cells, and those five labels occur in the emitted text
   at lines 65, 104, 205, 724 and 1073 (cell (A)) and 65, 104, 205, 724 and
   1075 (cell (B)) -- STRICTLY ASCENDING emitted-address order in both, which
   is what the listing's table is (0x800245F0 < 0x80024674 < 0x8002478C <
   0x80024D98 < 0x8002512C).  5 words = 5 cases + 0 pad, 5 distinct targets,
   case 0 falling through into case 1, no default among the entries.  (The
   label NUMBERS differ from earlier visits' because the arms' statement count
   changed; the ORDER is what the check is about.)  It must be re-run again if
   any arm's contents change.

   PREVIOUS VISIT's SETTLEMENT, for the eleventh visit's body:
   OWNS jtbl_s65_80024048 -- **RE-SETTLED BY COMPILING, because this body
   changes statements inside switch arms 2 AND 3.**  A standalone
   `tools/cdkgcc -O2 -G0 -Iinclude -Ipsyq/include -Icsrc -S' emits
   `.rdata / .align 3 / .word $L28 / $L29 / $L33 / $L53 / $L70', and those five
   labels occur in the emitted text at lines 526, 565, 666, 1175 and 1524 --
   STRICTLY ASCENDING emitted-address order, which is what the listing's table
   is (0x800245F0 < 0x80024674 < 0x8002478C < 0x80024D98 < 0x8002512C).  5 words
   = 5 cases + 0 pad, 5 distinct targets, case 0 falling through into case 1, no
   default among the entries.  (The label NUMBERS differ from h321's/h406's
   `$L54/$L72' because the arms' statement count changed; the ORDER is what the
   check is about.)  It must be re-run again if any arm's contents change.

   GATE (agent-s65k, 2026-12-01), covering BOTH halves of this visit.

   FIRST HALF, against the OLD 873/11 body.  `parksplice.py' into a private copy
   of committed `csrc/ovl_dng_s65.c' reported "873 words, 11 aligned
   differences" (22 declaration lines, placement 1 of 1); `aligndiff
   --breakdown' 873/873, 11 rows, partition 2/0/5/4, 11 independent / 0 branch
   displacement; `ovlverify' over all FIVE definitions, named literally (exit
   0): func_s65_8002405C 42/42 0 differing, func_s65_80024104 184/184 0,
   func_s65_800243E4 67/67 0, func_s65_800244F0 39/39 0, func_s65_8002458C
   873 words / 12 differing masked.  The same five with item 66's cell: four
   siblings 0 differing, func_s65_8002458C 873 / 16 masked, aligndiff 873/11
   5/0/2/4.  The `onefunc.py' standalone reproduced 873/11 and the partition
   exactly, and item 66's four headline cells measured identically on the
   standalone and on the real unit copy.

   SECOND HALF, against the BODY NOW IN THIS FILE (the permuter find).  Item
   66's cell was rebuilt from a FRESH pristine splice at the new HEAD and
   re-measured 873/11 5/0/2/4 before import.  After writing the find into this
   park, `parksplice.py func_s65_8002458C' into a private copy of committed
   `csrc/ovl_dng_s65.c' reports **"873 words, 10 aligned differences"**;
   `aligndiff --breakdown' 873/873, **10 rows, partition 5 register / 0
   immediate / 3 opcode / 2 position, 10 independent / 0 branch displacement**.
   `ovlverify' over all FIVE definitions in a copy carrying it (exit 0):
   func_s65_8002405C 42/42 0 differing, func_s65_80024104 184/184 0,
   func_s65_800243E4 67/67 0, func_s65_800244F0 39/39 0, and
   func_s65_8002458C 873 words / **12 differing (masked)** -- the same
   positionwise count as the old body, so this is an improvement on BOTH
   metrics.  Jump table re-settled by compiling (see OWNS, above).
   `clang-format -style=file:.clang-format' on the spliced unit copy makes NO
   replacements.  `parkcheck.py': 10 parks checked, 0 bad.

   `csrc/', `include/' and `splat/' are unmodified -- `git status --short' over
   all three is empty, I never edited csrc/ and worked only in private copies
   under `.agentwork/s65k/' with their own `AZURE_SCRATCH' and `TMPDIR'.  I ran
   no build.  I ran the permuter ONCE (3 minutes, 6 jobs, after the dispatcher
   asked for it) and the five sweeps ONCE, serially, after the permuter had
   finished -- never a sweep and a permuter on this park at the same time, and
   never two sweeps of one tool at once.  All five sweeps ran to completion
   (`rc=0' each) and are recorded in item 72; nothing was left running.
   **NOT a landing: 10 rows, not 0.**

   ================  THIRTEENTH AGENT, agent-s65m, 2026-12-02.  873 / 5.  ================

   FIGURE: 873 / 873 words, **5 aligned differences**, partition 2 register /
   0 immediate / 1 opcode / 2 position, ovlverify **8 differing masked**.  The
   body is the twelfth visit's cell (A) with item 41's `dp' DELETED from state
   3: no `dp = &D_800814A8;', both state-3 arms on `D_800814A8' directly, and
   `u32 *dp;' dropped from the declarations.  NOTHING ELSE CHANGED.  The five
   rows are 150, 522(-), 523(X), 527(+) and 537.  ~95 cells, a canary in every
   batch, every canary on its own base.  NOT a landing.

   I was sent to reproduce cell (B), permute it, and re-run the sweeps.  All
   three are done and all three are negatives; the three rows came from a
   deletion the park had already measured ON THE WRONG BODY.

   79. **ITEM 78's `dp'-REMOVAL FIGURE BELONGS TO CELL (B)'s STATE 3, NOT TO
       THE PARK's OWN.  ON CELL (A)'s STATE 3, DELETING `dp' IS WORTH THREE
       ROWS: 873 / 8 -> 873 / 5.**  Item 78 reads "the legal version, with BOTH
       state-3 arms on `D_800814A8' directly and `u32 *dp;' dropped, is 874/13,
       2/7/1/3".  I reproduce that number exactly -- but only on a state 3 that
       carries the ANDED condition local AND tie 2, i.e. cell (B)'s state 3.
       The park's live body (cell (A)) has the RAW condition local and ONE tie
       in state 3, and there the same deletion is word-exact and three rows
       better.  The four-cell table, all on cell (A)'s state 2, canary 873/8:
           `dp' in state 3 only (= cell (A), the old body)      873 /  8  5/0/1/2
           **no `dp' anywhere, state 3 RAW + 1 tie (THIS BODY)  873 /  5  2/0/1/2**
           no `dp', state 3 ANDED + tie 2 (= item 78's cell)    874 / 13  2/7/1/3
           `dp' in state 2's dominator only, state 3 direct     874 / 20  9/7/1/3
           `dp' in BOTH dominators (= item 78's second cell)    873 / 18 18/0/0/0
       **The lesson is the park's own rule about stale tables, in a new shape:
       a measurement of REMOVING a device is scoped to the body it was removed
       from just as tightly as a measurement of adding one.** Item 78 varied
       `dp' while holding cell (B)'s state 3 fixed and wrote the result as a
       fact about `dp'; it is a fact about `dp' + anded + tie 2.

   80. **CELL (B) REPRODUCED AND ITS 0-OPCODE / 0-POSITION CLAIM CONFIRMED
       INDEPENDENTLY OF `aligndiff's PARTITION.**  Cell (B) (anded + tie 2 in
       both colour blocks, `dp' in state 3) measures 873 / 873, 9 rows,
       9 register / 0 immediate / 0 opcode / 0 position on a pristine
       `parksplice' of committed `csrc/ovl_dng_s65.c', on an `onefunc'
       standalone built from it, and on a real unit copy (ovlverify 9 masked,
       four siblings 0 differing) -- the twelfth visit's figures exactly.
       I then re-derived the split from the instruction WORDS rather than from
       the partition: decode both streams with `asmlib.Insn' (which reads the
       32-bit word), slice the candidate to the function's own symbol range as
       `aligndiff' does, cut BOTH streams at their `jal's -- 22 each, so the
       regions pair -- and histogram inside each region.  **All 23 regions have
       zero opcode delta AND an identical opcode SEQUENCE, and the whole
       reloc-masked key stream (opcode + masked immediate, `aligndiff's own
       `key') is identical word for word.**  That is stronger than the printed
       partition: it says no opcode is missing, misplaced or compensated
       anywhere, per region, so cell (B)'s entire residue is register naming.
       For contrast the same script on cell (A) names its one opcode fault in
       ONE region (region 15: `nop' -1, `andi' +1) and its first masked-key
       mismatch at word 522.
   81. **TWO PERMUTER RUNS, BOTH `found=none', BOTH WITH A REAL BASE.**
           cell (B), fresh `permimport --source', 3 min, 4 jobs:
             `base=55 best=55 rate=29.2/s found=none', 5251 iterations
           THIS BODY, fresh import, 4 min, 4 jobs:
             `base=270 best=270 rate=23.4/s found=none', 5614 iterations
       Neither is a `base=?' failure.  So the structurally-complete handoff the
       twelfth visit named has now been tried and did not move: cell (B)'s nine
       register rows survived 5251 permutations, which is evidence about the
       cell rather than about the permuter, because its residue is exactly the
       kind the permuter is supposed to be good at.
   82. **THE FIVE SWEEPS ON CELL (B): ALL EMPTY, EVERY BASE 9 ROWS / 873 WORDS.**
           partsweep  base 9, final 9 -- no partition helps
           refsweep   base 9, final 9 -- no cancelled pair helps
                      (17 names, 6746 insertion points; 11 minutes)
           devsweep   base 9, final 9 -- no wrapper helps
                      (297 statements, 17 names -> 5346 candidates per round)
           stmtsweep  base 9, final 9 -- no safe move helps (8 movable)
           widthsweep base 9, final 9 -- no width change helps
       Three of the five also printed "standalone agrees (9 rows, 873 words)".
       Run serially under their own `AZURE_SCRATCH'; `rc=0' each.
   83. **AND ON THIS BODY, under a SECOND, separately scoped `AZURE_SCRATCH':**
           partsweep  base 5, final 5 -- no partition helps
           refsweep   base 5, final 5 -- no cancelled pair helps
                      (16 names, 6309 insertion points; 11 minutes)
           devsweep   base 5, final 5 -- no wrapper helps
                      (295 statements, 16 names -> 5015 candidates per round,
                      and again "0 device(s) already in the body": devsweep
                      still does not see the instruction-free `__asm__' tie)
           stmtsweep  base 5, final 5 -- no safe move helps (7 movable)
           widthsweep base 5, final 5 -- no width change helps
       **ALL FIVE EMPTY, all five printed their own base as 5 rows / 873 words,
       and ALL FIVE printed "standalone agrees (5 rows, 873 words) -- sweeping
       there"**, so none is contaminated -- which matters here because the two
       chains ran CONCURRENTLY in separately scoped scratch directories, one
       per the brief's "or give each a separately scoped `AZURE_SCRATCH'".
       Every base in both chains read its own body's figure (9 and 5), which is
       the contamination test.  So the sweep space is closed on this body too,
       for the third body in a row (items 35/44/51, 72, 82, 83).

   84. **WHY STATE 2 AND STATE 3 BEHAVE DIFFERENTLY, FROM `reorg.c': THE
       DELAY-SLOT FILL IS CHOSEN BY A BRANCH PREDICTION THAT READS THE
       CONDITION's CODE, AND IT IS `NE' IN STATE 2 AND `EQ' IN STATE 3.**
       This is the mechanism behind every cell in items 73-79 and it is the
       frame for the last three rows.  Three facts, the first two read off the
       compiler's own source (`scratch/gcc-src/cdk-gcc-b18/reorg.c').

       (i) `mostly_true_jump', after the branch-probability and rarity tests,
           ends in a switch on the CODE of the condition under which the branch
           reaches its label: `case EQ: return 0; case NE: return 1;'.
       (ii) `fill_eager_delay_slots' calls it and fills the slot from the TAKEN
           thread when the prediction is positive and from the FALL-THROUGH
           thread otherwise.
       (iii) An insn moved into the slot executes on BOTH paths, so the OTHER
           arm's identical copy of it becomes redundant and `relax_delay_slots'
           deletes it.  That deletion is what makes a single `lui %hi' serve
           both colour arms, and it is worth the word.

       Both colour blocks are `if (cond) { colour } else { flat }' with the
       flat arm as the branch target, so the branch-to-label condition is
       `!cond':
           state 2  `if (p+0x20 >= 5)'   -> `slt t,x,5; bne t,0' -> NE -> 1
           state 3  `if (p+0x20 < 0xD)'  -> `slt t,x,13; beq t,0' -> EQ -> 0
       **So state 2's slot is filled from the FLAT arm and state 3's from the
       COLOUR arm, and the park's two blocks have never been the same problem.**
       In state 2 the flat arm's first insn IS the `lui %hi', so the slot gets
       it for free whatever sched2 did inside the colour arm -- which is why
       state 2 has been row-free since the twelfth visit and why `dp' only ever
       hurt there.  In state 3 the slot gets the colour arm's FIRST insn, so
       sched2's order inside that arm decides everything.  Measured, all on the
       dp-free state 3, with the emitted `.s' read for each:
           anded + tie 2   arm order [li, high, lw %lo]   -> slot = `li'
                           both arms keep a `lui %hi'            874 / 13
           anded, no tie 2 arm order [high, lw %lo, li]   -> slot = `high',
                           flat arm's `high' deleted, and the `li' then fills
                           the `lw %lo' load-use gap so the assembler's `nop'
                           is NOT emitted                        872 / 11
           RAW,  no tie 2  same order; the RAW spelling's extra `andi 0xffff'
                           buys the lost word back      **873 / 5, THIS BODY**
       The target's order is `high / li / lw %lo / nop' -- exactly BETWEEN the
       two orders this body can produce, and that one displacement is all three
       of state 3's remaining rows (the missing `lui $a0' at 522, the `nop' at
       524, and the compensating `andi 0xffff' at 527).
       **COROLLARY, and it reverses item 67's sign:** item 67 says the RAW
       spelling is needed "because the `andi 0xffff' it adds buys the lost word
       back", and item 76 says tie 2 makes that compensation surplus.  Both are
       true, per block: state 2 keeps ANDED + tie 2 and state 3 needs RAW with
       NO tie 2, and the body in this file is the first to use a different
       spelling in each colour block.  Items 70 and 77 had both rejected
       mixed-spelling cells -- on bodies that still carried `dp'.

   85. **CELLS MEASURED AND REJECTED ON THE DP-FREE STATE 3.**  All on an
       `onefunc' standalone, canary every 6-12 cells, every canary on its base.
       * The ARM's STATEMENT ORDER IS CLOSED, again and more widely than item
         74's 24 cells: **all 60 topological orders** of the colour arm's six
         statements (`c' load, volatile `+0x98' read, condition local,
         `cv = 0x800000', the tie, `cv |= 0xE080', with the tie after both its
         operands and the `|=' after the tie) measure 872 / 11 when the `c'
         load precedes the condition local and 874 / 20 or 874 / 23 when it
         does not.  **Not one order reaches 873**, and the two attractors are
         exactly the two slot picks of item 84.
       * tie 2 doubled 874/13, tripled 874/13, after the tie 872/11, after
         `cv |= 0xE080' **873 / 7** (2/0/1/4), at both ends 875/16.
       * tie inputs: `"r"(k3), "r"(c)' 872/11; `"r"(c)' alone 873/8 (4/0/2/2);
         no tie at all 874/15 (anded) and 874/15 (raw).
       * cancelled pairs (refsweep's device, by hand because this body is not
         the one refsweep swept): `cv++; cv--;' after the constant, after the
         tie and before the volatile read, `c++; c--;', `k3++; k3--;' -- ALL
         INERT, each one reading its base's words, rows and partition exactly
         (873/5 on this body, 872/11 on the anded one).  `k3++; k3--;' on the RAW body is 872/11, i.e. it destroys
         the RAW spelling's `andi'.
       * `do { } while (0);' around the constant block: 874/16 on the raw body,
         **873 / 9 (7/0/0/2)** on the anded one -- structurally complete and
         four rows worse.
       * the colour constant HOISTED to state 3's dominator (shared by both
         arms, each arm doing `cv |= 0xE080'): 874/18; with a tie on it in the
         dominator 873/11 (7/1/1/2).
       * flat-arm read order, on THIS body: volatile read before the `c' load
         in state 2 only **873 / 6** (1/0/1/4), in state 3 only **873 / 6**
         (1/0/1/4), in BOTH **873 / 7 (0 register / 0 immediate / 1 opcode /
         6 position)**.  So the swap really does close row 150 / row 537 -- the
         dead `lhu 0x98' lands in `$v1' as the target has it -- but it then
         emits that `lhu' one insn EARLY, ahead of `lw $a2,-0x14', and buys two
         position rows for each register row.  Constant-first in both flat arms
         is 873/5, bit-identical to this body.
       * **Rows 150 and 537 are therefore an ORDER-AT-ALLOCATION-TIME question,
         not a conflict-graph one as item 3 of the twelfth visit's next step
         assumed:** the register follows the dead read's position relative to
         `lw -0x14' (local-alloc sees sched1's order), and the emitted position
         follows sched2's.  A cell needs the read EARLY for the allocator and
         LATE for the scheduler, and source order gives both at once.
       * **AND THE BRANCH-SENSE LEVER ITEM 84 SUGGESTS IS CLOSED BY
         MEASUREMENT: INVERTING STATE 3's INNER CONDITION DOES NOT BUY STATE
         2's PREDICTION, IT MOVES THE WHOLE BLOCK.**  Writing it as
         `if (p+0x20 >= 0xD) { flat } else { colour }' makes the branch-to-
         label test NE, as state 2's is -- but the arms swap PHYSICALLY, the
         flat arm becomes the fall-through, and the layout no longer matches:
         873 / 27 (2/0/1/24) on this body, 872 / 24 on the anded one, 873 / 15
         (1/1/1/12) on the anded + tie 2 one.  `cc1psx' does not re-invert the
         branch to restore the source layout, so the EQ sense is forced by the
         target's own block order and state 3 can never be given state 2's
         fill.  **That is why state 3 is the harder of the two blocks, and it
         is a property of the function, not of any spelling.**
       * **NAMING THE DEAD `+0x98' READ IS INERT ON THIS BODY -- not a cost,
         which is what items 69/74 record, and not a gain either.**  `u16 vq;'
         with `vq = *(volatile u16 *)(D_800814A8 + 0x98);' in state 2's two
         arms, in state 3's two arms, in all four, in the two FLAT arms only
         and in state 2's flat arm only: **all five read 873 / 5 with partition
         2/0/1/2, i.e. bit-identical to this body.**  The reason matters for
         anyone trying to use the name: `vq' is still DEAD, so flow deletes the
         SET, the volatile MEM survives on its own and the destination is the
         same temp with the same register.  **A name does not make a quantity;
         a live range does.**  So the dispatcher's two-set lever -- one name
         with a set in each of two mutually exclusive arms, which
         `local-alloc.c:470-474' would disqualify from block-local allocation
         -- cannot be reached through a DEAD assignment at all.
       * And making it live with an instruction-free tie in the flat arm
         (`__asm__("" : "=r"(c) : "0"(c), "r"(vq));' after both loads, and
         after the constant) does NOT fix the register either: 873 / 9
         (2/0/1/6) in state 2 alone, 873 / 9 in state 3 alone, 873 / 13
         (2/0/1/10) in both, with each placement of the tie identical.  It
         keeps BOTH register rows and buys four position rows per block, so it
         is strictly worse than the source swap above, which at least closes
         the register row.  **Route 1's device does not transfer from the
         colour arm to the flat arm.**
       * **A SECOND NAMED LOCAL FOR THE COLOUR CONSTANT -- so the `li' and the
         `ori' are different quantities, which is the candidate the next-step
         list below would otherwise still carry -- IS CLOSED.**  `s32 cv2;`
         with `cv2 = 0x800000; <tie on cv2>; cv = cv2 | 0xE080;' in state 3's
         colour arm: 874 / 21 on this body and 872 / 20 on the anded one; with
         no tie 874 / 15 both; with tie 2 as well 875 / 19 and 874 / 17.  Every
         one of the six is a word off and seven to eleven rows worse, and the
         two that are word-exact-adjacent grow 7-11 REGISTER rows, because the
         second quantity does not share `$a0' with `cv'.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-78 are untouched in every
   cell except where a cell's own row says otherwise.  `c', `e', `k2', `o',
   `h', state 3's `+0x60' block, state 4's tail, state 1's C-A-B order, the
   three `0xFF' store positions, state 2's store-in-both-arms, **state 2's
   WHOLE colour block (anded condition local + tie 2 + direct `D_800814A8'
   reads, which is cell (A)'s and is row-free in its then arm)** and both
   `else' arms' contents are byte-identical in all of them.  I varied ONLY:
   the presence of `dp' in one, both or neither dominator (79); the
   anded-versus-raw condition local and the presence, count and placement of
   the ties IN STATE 3 (84, 85); the statement order of state 3's colour arm
   (all 60 orders) and of both flat arms (85); cancelled pairs and a
   do-while(0) in state 3 (85); and the colour constant's block (85).  I
   changed NO prototype, NO arity, NO alias, NO declared width and NO struct
   field; `func_s65_800243E4_3', `D_80083780p' and `func_8003DF74''s signature
   are carried unchanged.  **The DECLARATIONS block is unchanged, and the body
   now needs one declaration FEWER: `u32 *dp;' is gone.**

   NEW NAMED NEXT STEP.  Two faults, both stated as an ORDER, and 3 + 2 rows.
     1. **State 3's colour arm: get sched2 to emit `high / li / lw %lo' with
        the ANDED condition local, and the arm is row-free and the body is
        873 / 2.**  Item 84 has the two orders this body can produce and why
        each costs what it costs.  What is NOT yet read: the sched2 ready-list
        trace of that block for the anded-no-tie-2 cell and for the anded-tie-2
        cell, side by side (`tools/decomp/dump.sh' + `sched.py --sched1' off
        a standalone; the twelfth visit dumped only the eleventh visit's body
        and item 74's cell).  The question is arithmetic once those two traces
        are in hand: `priority(li)' is 3 without tie 2 and 4 with it, and the
        target needs whatever sits between.  Candidates NOT tried: a tie whose
        chain adds a step that the `ori' does not (an asm with two outputs); a
        second NAMED local for the colour constant so the `li' and the `ori'
        are different quantities; anything that lowers `priority(lw %lo)'.
     2. **Rows 150 and 537, one fault twice, and item 85 reframes it:** the
        flat arms' dead `lhu 0x98' needs to be EARLY for local-alloc (so it
        conflicts with the pointer and takes `$v1', as the target has) and LATE
        for sched2 (so it is emitted after `lw $a2,-0x14'), and the two source
        orders give one or the other (873/5 and 873/7 in item 85).  A device
        that separates the two -- anything that changes sched1's order without
        changing sched2's, or a conflict the allocator can see without a
        position change -- is worth 2 rows.
     3. Not worth a compile, in addition to the twelfth visit's list: any
        statement order in state 3's colour arm (85, all 60); any cancelled
        pair anywhere in state 3 (85); `dp' in any placement (79, five cells);
        the permuter on cell (B) or on this body without a new mechanism first
        (81, two `found=none' runs at a real base); any of the five sweeps on
        cell (B) (82) or on this body (83).

   OWNS jtbl_s65_80024048 -- **RE-SETTLED BY COMPILING AGAIN, because this body
   changes statements inside switch arm 3.**  A standalone `tools/cdkgcc -O2
   -G0 -Iinclude -Ipsyq/include -Icsrc -S' emits `.rdata / .align 3 / .word
   $L3 / $L4 / $L8 / $L28 / $L45', and those five labels are defined at emitted
   lines 65, 104, 205, 724 and 1073 -- STRICTLY ASCENDING, which is what the
   listing's table is (0x800245F0 < 0x80024674 < 0x8002478C < 0x80024D98 <
   0x8002512C).  5 words = 5 cases + 0 pad, 5 distinct targets, case 0 falling
   through into case 1, no default among the entries.  (Same five labels and
   the same five lines as cell (A), because deleting `dp' does not change any
   arm's statement COUNT.)  It must be re-run again if any arm's contents
   change.

   GATE (agent-s65m, 2026-12-02).  BEFORE: `parksplice.py func_s65_8002458C'
   into a private copy of committed `csrc/ovl_dng_s65.c' reported "873 words,
   8 aligned differences" and `aligndiff --breakdown' 873/873, 8 rows,
   partition 5/0/1/2 -- the twelfth visit's figure, reproduced before anything
   was changed; the `onefunc' standalone built from that splice reproduced
   873 / 8 and the partition exactly.  Cell (B), rebuilt on a second copy,
   reproduced 873 / 9 and 9/0/0/0 on both.  AFTER: the body now in this file
   measures 873/873 at **5 aligned differences**, partition **2 register /
   0 immediate / 1 opcode / 2 position**, 5 independent / 0 branch
   displacement, on the standalone AND on a real unit copy; `ovlverify' over
   all FIVE definitions in that unit copy, named literally (exit 0):
   func_s65_8002405C 42/42 0 differing, func_s65_80024104 184/184 0,
   func_s65_800243E4 67/67 0, func_s65_800244F0 39/39 0, and
   func_s65_8002458C 873 words / **8 differing (masked)**.  A FRESH
   `parksplice' of the park AS WRITTEN, into a pristine `git show
   HEAD:csrc/ovl_dng_s65.c', reports "873 words, 5 aligned differences".
   `clang-format -style=file:.clang-format --output-replacements-xml' on that
   spliced copy: 0 replacements.  `parkcheck.py': 6 parks checked, 0 bad.
   `csrc/', `include/', `splat/' and `tools/' are unmodified -- `git status
   --short' over all four is empty, I never edited csrc/ and worked only in
   private copies under `.agentwork/s65m/' with their own `AZURE_SCRATCH' and
   `TMPDIR' (a second, separately scoped one for the second sweep chain).  I
   ran no build.  I ran the permuter TWICE (item 81) and the five sweeps TWICE
   (items 82, 83), each chain serial, never two sweeps of one tool at once and
   never a sweep and a permuter on the same body at the same time; `rc=0' for
   every sweep and nothing was left running.
   **NOT a landing: 5 rows, not 0.**

   ================  FOURTEENTH AGENT, agent-s65n, 2026-12-02.  873 / 5.  ================

   FIGURE: UNCHANGED.  873 / 873 words, 5 aligned differences, partition
   2 register / 0 immediate / 1 opcode / 2 position, ovlverify 8 differing
   masked, rows 150, 522(-), 523(X), 527(+), 537.  ~40 cells, a canary every
   three to six cells, every canary 873 / 5 with partition 2/0/1/2.  NOT a
   landing, and the body below is byte-identical to the thirteenth visit's.

   I was sent after the two named prizes -- state 3's three rows and the two
   flat-arm register rows.  **BOTH ARE NOW CLOSED BY DERIVATION, from the
   scheduler's own traces, and the two derivations share ONE mechanism:
   sched1's `adjust_priority' birthing boost, which makes the `li' the
   lowest-priority insn in its block and therefore unable to sit anywhere but
   the two ends of the emitted order.**  Prize 2's three recorded figures are
   NOT stale -- they reproduce exactly on this body.

   86. **THE ORDER IS DECIDED AT SCHED1, NOT SCHED2.  THE THIRTEENTH VISIT's
       NAMED NEXT STEP POINTED AT THE WRONG PASS.**  I dumped both scheduler
       traces for state 3's colour block on three bodies -- this one (RAW +
       one tie), `anded, no tie 2' and `anded + tie 2' -- and in all three
       **sched2's pick order equals the pre-sched2 insn chain exactly: sched2
       reorders nothing in that block.**  `.combine' (pre-sched1) is the
       source order; `.sched', `.lreg' and `.greg' agree with each other and
       with sched2's output.
           source (.combine)      high, lw %lo, lw -0x14, lhu 0x98, lhu 0x20,
                                  <k3 arith>, li, <ties>, ori, beq
           after sched1, RAW      high, lw %lo, **li**, lhu 0x98, lhu 0x20,
                                  lw -0x14, andi 0xffff, tie, ori, andi 1, beq
           after sched1, anded    high, lw %lo, **li**, lhu 0x98, lhu 0x20,
                                  lw -0x14, andi 1, tie, ori, beq   (872/11)
           after sched1, +tie 2   **li**, high, lw %lo, tie 2, lhu 0x98,
                                  lhu 0x20, lw -0x14, andi 1, tie, ori, beq
                                                                    (874/13)
       So the question the park wanted sched2's ready list to answer is
       answered by sched1's, and the two anded cells' sched1 traces differ in
       exactly one place.
   87. **WHY, AND IT IS THE SAME SENTENCE FOR BOTH PRIZES: `adjust_priority'
       (sched.c:2551) GIVES THE `high' AND THE `lw %lo' LAUNCH_PRIORITY
       0x7f000001 AND GIVES THE `li' 1.**  `adjust_priority' runs only while
       `reload_completed == 0', i.e. at sched1; with `n_deaths == 0' (and the
       compiler's own comment says REG_DEAD notes are gone by then, so it is
       always 0) it calls `birthing_insn_p', which returns `reg_n_sets[i] == 1'
       for a live destination.  In the dump, for state 3's colour block:
           insn[1343] `(set (reg 458) (high (symbol_ref "D_800814A8")))'
                      -> ready list prints **(7f000001)**   458 has ONE set
           insn[1346] `(set (reg 456) (mem (lo_sum (reg 458) ...)))'
                      -> ready list prints **(7f000001)**   456 has ONE set
           insn[1363] `(set (reg/v 93) (const_int 8388608))'  -- `cv'
                      -> ready list prints **(1)**           93 has MANY sets
       Both boosted insns are EXPAND TEMPS with exactly one assignment; `cv'
       is assigned by the `li', by every tie, by the `|= 0xE080' and by
       `cv = 0x709070', so it can never pass that test.  At sched2
       `reload_completed == 1', `adjust_priority' returns immediately, every
       insn in the block prints (1) or (2), and `rank_for_schedule' falls
       through to `INSN_LUID' -- which IS the post-sched1 order.  **That is
       the whole reason sched2 is a no-op here: it inherits sched1's answer.**
   88. **THE DERIVATION: THE `li' CAN BE EMITTED BEFORE BOTH OR AFTER BOTH,
       NEVER BETWEEN, SO `high / li / lw %lo' IS UNREACHABLE WITH THE `high'
       INSIDE THE ARM.**  sched runs backward, so the pick at the LARGEST T is
       emitted first and the target's arm needs the picks `lw %lo', then `li',
       then `high'.  `high' becomes ready one cycle after `lw %lo' is picked
       (cost 1), so at the cycle where the `li' must win, `high' is in the
       ready list at 0x7f000001 and `rank_for_schedule's FIRST key is the raw
       priority -- the `li' at (1) loses, every time.  The four ways out and
       why each is shut:
         (a) **Boost the `li' too** (a single-set local for the constant).
             Then at the EARLIER cycle it also outranks the `lw %lo', because
             a priority tie falls to LUID and the higher LUID is picked first,
             so the `li' is emitted LAST instead.  Item 85's six `cv2' cells
             are the measurement (872-875 words, 7-11 register rows).
         (b) **Give the `li' a LUID between the two.**  Impossible: `high' and
             `lw %lo' are ADJACENT insns emitted by one `movsi' expansion of
             `(set (reg) (mem (symbol_ref)))' -- `.combine' prints
             `(insn 1343 1342 1346)' then `(insn 1346 1343 1348)' -- so no
             insn can carry a LUID strictly between them.
         (c) **Delay the `li's readiness to that one cycle.**  An insn becomes
             ready the cycle after its last consumer is picked, or is QUEUED
             when the dependence cost exceeds 1.  The cycle before the one we
             need is taken by `lw %lo', which cannot consume the `li'; and the
             cost can never exceed 1, because `insn_cost' (sched.c:1394) takes
             `result_ready_cost' of the PRODUCER and mips.md's only
             `define_function_unit's with a ready delay above 1 are `memory'
             (load, 2 on the r3000) and `imuldiv' -- a `lui' of a constant
             matches neither -- while an `asm' consumer sets
             `LINK_COST_FREE' and forces cost 1 outright.
         (d) **De-boost the `high'.**  This is the ONE case that works on
             paper: with `high' at (1) and `lw %lo' still at (7f000001) the
             picks come out `lw %lo', `li', `high' and the arm is the
             target's.  It needs `reg_n_sets >= 2' on a pseudo the EXPANDER
             creates for a symbol's `%hi' and assigns exactly once.  No C
             spelling reaches it, and the brief's own rule says a cancelled
             pair does not buy a second set either.
       **The fifth way out is to take the `high' OUT of the arm -- which is
       item 41's `dp', i.e. CELL (B) -- and that is exactly why cell (B) is
       word-exact with ZERO opcode and ZERO position rows (item 77).  Cell (B)
       HAS the target's instruction order.  What cell (B) cannot have is the
       target's REGISTER: with `dp' in the dominator the `%hi' quantity is
       born between the gate's `slti' and its `beqz', so it overlaps the
       `slti' quantity that holds $v0 and `find_free_reg's ascending scan
       walks past to $a1 (item 41, with the conflict set).  The target has the
       `%hi' in $v0 AND the `slti' in $v0 at word 519, which is only possible
       if the two never overlap.  So the park's two best cells are the two
       halves of one shape and neither half can be bought from the other --
       see the next step, item 2, for the one reading that reconciles them.**
   89. **CONTROL CELLS THAT CONFIRM 87-88, AND THEY EXTEND ITEM 85's SIXTY
       ORDERS TO THE TIE-2 BODY.**  Item 85 enumerated all 60 topological
       orders of the colour arm WITHOUT tie 2.  Moving `cv = 0x800000;' (and
       tie 2 with it) to be the FIRST statement of the arm, so that the `li's
       LUID is below the `high's instead of above it, is bit-identical to
       leaving it last:
           anded + tie 2, constant statement LAST (= item 84's cell)
                                              874 / 13  2/7/1/3
           anded + tie 2, constant statement FIRST
                                              874 / 13  2/7/1/3, same arm words
                                              `lui a0,0x80 / lui v0,%hi /
                                               lw v1,%lo / nop'
           anded, no tie 2, constant LAST     872 / 11  2/7/1/1
           anded, no tie 2, constant FIRST    872 / 11  2/7/1/1
       **Source order of the constant is irrelevant while the `high' is
       boosted**, which is what 88(a)/(b) says, and it is why no further
       statement-order cell in that arm is worth a compile.
   90. **`anded + tie 2' IS ONE TRANSPOSITION FROM THE TARGET, AND THE WORD IT
       COSTS IS IN THE FLAT ARM.**  Its colour block is
           521 lui a0,0x80   522 lui v0,%hi   523 lw v1,%lo   524 nop
           525 lhu 0x98      526 lhu 0x20     527 lw -0x14    528 andi 1
           529 beqz          530 ori a0,0xe080
       against the target's identical ten words with **521 and 522 SWAPPED**.
       521 is the `beqz's delay slot, and whichever of {`high', `li'} reorg
       puts there is the one the FLAT arm no longer needs: with `li' in the
       slot the flat arm keeps its own `lui %hi' AND a load-delay `nop',
       seven words where the target has six.  That is the whole 874.
       **I tried to make reorg REJECT the `li' for the slot.**
       `fill_slots_from_thread' (reorg.c:3515ff) walks the thread and keeps
       walking when a candidate loses -- it owns the fall-through thread -- so
       a rejected `li' would hand the slot to the `high'.  The gate is
       `insn_sets_resource_p (trial, &opposite_needed, 1)', i.e. $a0 must be
       LIVE at the flat arm, which the flat arm's `cv = 0x80E080' prevents.
       Cell: `cv = 0x800000;' in state 3's dominator, the `anded + tie 2' arm
       unchanged, flat arm `cv |= 0xE080;' in place of `cv = 0x80E080;'
       (word-neutral on paper).  **874 / 13 (2/7/1/3), and the colour block is
       byte-identical to the cell above**: cse merges the dominator's constant
       with the arm's, so the `li' BECOMES the shared constant, reorg's slot
       choice is then correct for that shape, and the flat arm loses its
       `lui a0' instead of its `lui %hi'.  Three variants:
           + a tie before the arm's constant, to defeat cse   874 / 13  2/7/1/3
           with `anded, no tie 2' in the arm                  874 / 18  7/7/1/3
           with the arm left as the park's RAW                875 / 19  6/8/1/4
   91. **PRIZE 2: ITEM 85's THREE FLAT-ARM FIGURES REPRODUCE EXACTLY ON THIS
       BODY -- THEY ARE NOT STALE.**  I was told to treat them as suspect and
       re-derive them; they had already been measured here.
           volatile read before the `c' load, state 2's flat arm  873 / 6  1/0/1/4
           the same in state 3's flat arm                         873 / 6  1/0/1/4
           both                                                   873 / 7  0/0/1/6
       Each arm's swap closes THAT arm's register row and opens exactly TWO
       position rows in that arm -- `lw $a2,-0x14' and `lhu 0x98' transposed,
       e.g. state 2 emits `149 lhu v1,152(v0) / 150 lw a2,-20(v0)' against the
       target's `149 lw $a2,-0x14($v0) / 150 lhu $v1,0x98($v0)' -- so the
       printed 4 and 6 are those plus state 3's unchanged pair.  **Price:
       -1 register, +2 position, per arm.**
   92. **WHAT THE REGISTER ROW IS AT THE INSN LEVEL, AND WHY THE COLOUR ARMS
       DO NOT HAVE IT.**  The emitted flat arm reads `lhu v0,152(v0)' against
       the target's `lhu $v1,0x98($v0)': base and destination share a register
       in ours and do not in the target.  `local_alloc' sees SCHED1's order,
       and there the base's last use IS the dead `lhu' -- `.greg' prints
       `REG_DEAD (reg/v:SI 2 v0)' on that very insn -- so the base dies at the
       same insn at which the dead temp is born, the two ranges do not
       overlap, nothing conflicts, and `find_free_reg's ascending scan hands
       the temp the base's $v0.  Swap the two statements and the base's last
       use becomes the `lw -0x14' AFTER the `lhu', the ranges overlap, and the
       temp takes $v1 -- the target's.  **The colour arms need no swap because
       sched1 ALREADY moves their `lw -0x14' to after the volatile read**
       (item 86's third line), which is why only the two FLAT arms carry this
       row, and the colour arms' `lhu' is correct for free.  So rows 150/537
       are one fault twice and the fault is a LIVE-RANGE END -- not a conflict
       graph, and not a scheduling preference.
   93. **TWENTY-THREE CELLS ON THE FLAT ARMS.  EVERY DEVICE THAT BUYS THE
       REGISTER WITHOUT THE SWAP COSTS THE SAME FOUR POSITION ROWS, AND THE
       REASON IS ITEM 87 AGAIN.**  The flat arm's block is SEVEN insns in
       SEVEN cycles with no stall (sched1, `total time = 7').  Any device that
       extends the base's live range past the dead read is an extra INSN, an
       extra insn is an extra CYCLE, and the priority-(1) `li' floats into it
       exactly as in state 3: the arm becomes `lui a0 / lw %lo / ori /
       lw -0x14 / lhu v1' against the target's `lw %lo / lui a0 / lw -0x14 /
       lhu v1 / ori'.  All of these add `u8 *b;' (and `u16 vq;' where used)
       and route both reads through `b = (u8 *)D_800814A8;':
         INERT -- 873 / 5, partition 2/0/1/2, the base's own rows:
           `b' named, both reads through it, no device, state 2
           the same in state 3
           + `__asm__("" : : "r"(b));' after both reads, state 2
           the same in state 3, and both arms
           + `__asm__("" : "=r"(b) : "0"(b), "r"(vq));', state 2
           the same in state 3
           `cv2 = 0x800000; cv = cv2 | 0xE080;' in state 2's flat arm
         REGISTER ROW CLOSED, FOUR POSITION ROWS -- 873 / 8, 1/0/1/6:
           + `__asm__("" : : "r"(b), "r"(vq));' after both reads, state 2
           the same in state 3
           + the same asm placed after `cv = 0x80E080;', state 2
           the same in state 3
           + `__asm__("" : "=r"(cv) : "0"(cv), "r"(b), "r"(vq));' before the
             store, state 2
           the same in state 3
           + the same cv-tie reading only `b', state 2
           + `__asm__("" : "=r"(c) : "0"(c), "r"(vq), "r"(b));', state 2
           + `__asm__("" : : "r"(b), "r"(vq));' AFTER the store, state 2
           + `cv2' split AND the cv-tie reading `b', state 2
           the same in state 3
         REGISTER ROW KEPT AND FOUR POSITION ROWS -- 873 / 9, 2/0/1/6:
           + the cv-tie reading only `vq', state 2
           + `__asm__("" : : "r"(vq));' alone, state 2
         A WORD LONG:
           + `__asm__ __volatile__("" : : "r"(b));' after both reads, state 2
                                                              874 / 11  1/5/2/3
           the same in state 3                                874 / 13  1/7/2/3
       Two readings worth carrying forward.  **A plain `"r"(b)' asm does not
       extend the range at all** -- `.greg' shows it scheduled immediately
       after the base load and BEFORE the dead read, so `b' still dies there;
       the device bites only when something forces it AFTER the `lhu', and
       naming the dead read and feeding `vq' to the same asm is what does
       that.  (This is not a counter-example to item 85's "a name does not
       make a quantity", which prices the name ALONE; the name plus a
       consumer is a different device, and it works -- it just costs more than
       the swap.)  And **splitting the flat arm's constant into a single-set
       local does NOT boost its `li', because cse folds
       `cv2 = 0x800000; cv = cv2 | 0xE080;' straight back to one
       `(const_int 8446080)' whose `movsi' emits two insns that BOTH set the
       same pseudo** -- `reg_n_sets' is 2 whatever the local is called, so the
       float cannot be stopped from the source.
   94. **AND sched2 CANNOT UNDO THE SWAP's TRANSPOSITION, SO THE TWO HALVES OF
       PRIZE 2 CANNOT BE HELD AT ONCE.**  With the swapped source, sched1
       emits `lhu 0x98' (insn 372, dest $v1, `REG_UNUSED') then `lw -0x14'
       (insn 379, carrying the base's `REG_DEAD') -- the allocator's order,
       which is what we want -- and sched2 keeps it.  Its ready list reads
       `;; ready list at T-3: 2269 (1) 372 (2) 379 (2), now 379 372 2269':
       EQUAL priority, because `priority = 1 + loads
       strictly upstream' and each has exactly the base load above it.
       `rank_for_schedule's second key never fires (neither is in `LOG_LINKS'
       of the insn scheduled before them, and even an anti- or output-link
       would score class 3, because mips.h's `ADJUST_COST' zeroes such a cost
       and `insn_cost' then clamps it to 1), so the choice falls to LUID,
       which is sched1's order.  Raising the dead read's priority to 3 would
       need a SECOND load in its address chain and there is only one
       (`D_800814A8' itself).  There is no memory dependence to lean on in
       either direction either: `read_dependence' (sched.c:820) is
       `MEM_VOLATILE_P (x) && MEM_VOLATILE_P (mem)' and the `lw -0x14' is not
       volatile, so the two loads are freely reorderable and nothing but LUID
       separates them.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-85 are untouched in every
   cell except where a cell's own row says otherwise.  `c', `e', `k2', `o',
   `h', state 3's `+0x60' block, state 4's tail (including its OWN
   `c'/`+0x98' pair, which is not a row and was not touched), state 1's C-A-B
   order, the three `0xFF' store positions, state 2's store-in-both-arms and
   state 2's WHOLE colour block are byte-identical in all of them except
   where item 90's or item 93's row says otherwise.  I varied ONLY: state 3's
   colour arm (the anded-versus-raw local, tie 2, and the constant statement's
   position); state 3's dominator and flat arm in item 90's four cells; and
   the two FLAT arms' read order, base naming and instruction-free devices in
   items 91-93.  I changed NO prototype, NO arity, NO alias, NO declared width
   and NO struct field.  Every `__asm__' I measured is instruction-free, so no
   asm-with-an-instruction decision is owed.  **The body below and the
   park's declaration block are byte-identical to the thirteenth visit's**,
   so no arm's statement count moved: the jtbl note below stands unchanged and
   `linkcheck' is not owed.

   NEW NAMED NEXT STEP -- AND IT IS NOT A CELL LIST.
     1. **Do not spend another visit on state 3's three rows at the source
        level.**  Items 86-90 are a derivation, not a sweep: the only
        unblocked route is `reg_n_sets >= 2' on the expander's `%hi' temp, and
        if you think you have a C spelling for it, CHECK IT IN THE DUMP
        FIRST -- the whole test is whether insn 1343 prints `(7f000001)' or
        `(1)' in sched1's ready list for that block, which costs one
        `dump.sh' and no measurement.  The same one-line check settles any
        `li'-placement idea, because item 89 shows source order is inert.
     2. **THE ONE AXIS ITEMS 86-94 DO NOT CLOSE IS RELOAD, AND NOTHING IN
        FOURTEEN VISITS HAS READ RELOAD's OWN OUTPUT.**  The target's
        `lui $v0, %hi(D_800814A8)' at word 521 holds the SAME register as the
        gate's `slti' at 519.  Items 41 and 88 together say that is
        impossible for an ALLOCATED quantity either way round: in the
        dominator (cell B) it overlaps the `slti' and goes to $a1, and in the
        arm (this body) it gets $v0 but then the `li' cannot be emitted after
        it.  Insn 1343 carries `REG_EQUIV (high (symbol_ref "D_800814A8"))'.
        **So ask whether the target's `lui %hi' is a REMATERIALISATION emitted
        by reload rather than a scheduled insn at all.**
        `update_equiv_regs' (local-alloc.c) can delete such an insn and let
        reload re-emit the address where it is needed, and a reload-emitted
        insn is in no sched2 block, so none of items 86-89 applies to it.  The
        brief's reload lever ("reload takes the lowest unoccupied general
        register as its spill register") is the right frame.  The test is a
        DUMP question, not a cell: find the `%hi' pseudo in `.lreg'/`.greg' on
        a body where it is NOT assigned a register and see whether `.greg'
        reports it as equivalent or spilled rather than allocated.
     3. **Rows 150/537 are now priced exactly: -1 register, +2 position, per
        arm (item 91).**  If item 2 moves the allocation at all, RE-PRICE them
        before anything else -- item 92 says they are a live-range END, so
        they move whenever the base's last use moves.
     4. Not worth a compile, in addition to the thirteenth visit's list -- any
        statement order in state 3's colour arm with OR without tie 2 (85, 89)
        -- any single-set local for the colour constant (85, 88a) -- any
        instruction-free device in either flat arm, twenty-three of them (93)
        -- making $a0 live at the flat arm to steal the delay slot (90) --
        a `cv2' split of either flat arm's constant (93).

   GATE (agent-s65n, 2026-12-02).  BEFORE: `parksplice.py func_s65_8002458C'
   into a private copy of `git show HEAD:csrc/ovl_dng_s65.c' reported
   "873 words, 5 aligned differences", and `aligndiff --breakdown' on the
   `onefunc' standalone built from that splice reported 873/873, 5 rows,
   partition 2/0/1/2 with rows 150, 522(-), 523(X), 527(+), 537 -- the
   thirteenth visit's figure, reproduced before anything was changed.  AFTER:
   the body in this file is BYTE-IDENTICAL to the thirteenth visit's, so the
   same splice is the after-measurement; `ovlverify' over all FIVE
   definitions in that unit copy, named literally (exit 0):
   func_s65_8002405C 42/42 0 differing, func_s65_80024104 184/184 0,
   func_s65_800243E4 67/67 0, func_s65_800244F0 39/39 0, and
   func_s65_8002458C 873 words / **8 differing (masked)**.  A FRESH
   `parksplice' of the park AS WRITTEN reports "873 words, 5 aligned
   differences".  `clang-format -style=file:.clang-format
   --output-replacements-xml' on that spliced copy: 0 replacements.
   `parkcheck.py': 0 bad.  `csrc/', `include/', `splat/' and `tools/' are
   unmodified -- I never edited them and worked only in private copies under
   `.agentwork/s65n/' with their own `AZURE_SCRATCH' and `TMPDIR'.  I ran no
   build, no sweep and no permuter (items 82/83 closed the sweep space on this
   body and item 81 the permuter; nothing I found reopens either).
   **NOT a landing: 5 rows, not 0.**


   ================  FIFTEENTH AGENT, agent-s65o, 2026-12-02.  873 / 5.  ================

   FIGURE: UNCHANGED.  873 / 873 words, 5 aligned differences, partition
   2 register / 0 immediate / 1 opcode / 2 position, rows 150, 522(-), 523(X),
   527(+), 537.  The body below is BYTE-IDENTICAL to the thirteenth and
   fourteenth visits'.  18 cells, canary 873 / 5 with partition 2/0/1/2.

   I was sent after the ONE axis items 86-94 left open -- reload.  **Reload is
   closed, and the hypothesis that motivated it rests on a misreading of which
   words are faulted.  The real mechanism for state 3's three rows is reorg's
   delay-slot thread walk, and a cell now holds the target's entire colour
   block with 0 opcode rows.**

   95. **RELOAD DOES NOT REMATERIALISE THE `%hi', AND IT CANNOT.  FIVE DUMP
       FACTS, EVERY ONE SCOPED TO THIS FUNCTION's OWN `;; Function' SECTION
       (five definitions in the unit copy, one in the `onefunc' standalone --
       both agree line for line).**
         (a) `update_equiv_regs' DID run on insn 1343.  `.sched' carries
             `(expr_list:REG_EQUAL (high:SI (symbol_ref:SI ("D_800814A8")))'
             and `.lreg'/`.greg' carry the SAME note as **`REG_EQUIV'** (3
             REG_EQUAL in `.combine'/`.sched', 298 REG_EQUIV in
             `.lreg'/`.greg').  So the pass saw it and set
             `reg_equiv_replacement'.
         (b) It cannot DELETE it.  `.lreg' prints
             `Register 458 used 2 times across 4 insns in block 39'.
             `reg_n_refs == 2' passes, but `in block 39' means
             `reg_basic_block[458] >= 0', and local-alloc.c's gate for
             `reg_equiv_replace[regno] = 1' is
             `reg_n_refs[regno] == 2 && reg_basic_block[regno] < 0
              && rtx_equal_p (XEXP (note, 0), SET_SRC (set))'.  Without
             `reg_equiv_replace' the `validate_replace_rtx' / delete /
             move-the-init loop never runs on 458.  The compiler's own comment
             at that gate says why: "If the register is only used in one basic
             block, this can't succeed or combine would have done it."
             The `across 4 insns' is itself the fingerprint of the pass --
             `reg_live_length[regno] *= 2' doubled a live length of 2.
         (c) Reload cannot delete it either.  `.greg's `Register dispositions'
             line reads **`458 in 2'**, i.e. `reg_renumber[458] = $v0 >= 0', so
             reload1.c:2062's
             `if (reg_renumber[i] < 0 && reg_equiv_init[i] != 0 ...)
              delete_dead_insn (reg_equiv_init[i])' does not fire.  Post-reload
             `.greg' shows it intact and still adjacent:
             `(insn 1343 1342 1346 (set (reg:SI 2 v0)
               (high:SI (symbol_ref:SI ("D_800814A8")))))' then
             `(insn 1346 1343 1362 (set (reg:SI 3 v1) (mem:SI (lo_sum:SI
               (reg:SI 2 v0) (symbol_ref:SI ("D_800814A8"))))))'.
         (d) **Reload emits NO insn in this function.**  The largest insn uid
             is 2290 in `.lreg' AND in `.greg' (reload would number new insns
             above it); the insn count falls 788 -> 759, all deletions.
         (e) **THE A768 QUESTION: there is NO `Spilling reg N.' line in this
             function's `.greg' section at all** (reload1.c:2389 is the only
             place that string is printed, and `global_alloc' hands reload the
             greg dump file).  Nothing is spilled, so no register is being
             held open for reload and the A768 frame has no purchase here.
             The brief's lever is sound; this body is not a case of it.
       For completeness, the route is real in the source -- `(high (symbol_ref))'
       IS `CONSTANT_P' (rtl.h:207 lists HIGH) and passes mips.h:2607's
       `LEGITIMATE_CONSTANT_P', so reload1.c:670 WOULD set
       `reg_equiv_constant[458]' if the pseudo ever went unallocated.  It needs
       `reg_renumber < 0' on a 2-reference block-local quantity, which neither
       allocator can fail to place.  And it would not help: reload emits an
       input reload immediately before the insn that needs it, so the
       rematerialised `lui' would be adjacent to the `lw %lo' exactly as the
       scheduled one is.
   96. **THE IMPOSSIBILITY ITEM 88 CLOSES WITH IS NOT A ROW -- THE PARKED BODY
       ALREADY MATCHES IT.**  Read the words, not the derivation:
           519  slti v0,v1,13        =  slti $v0, $v1, 0xD
           520  beqz v0,.L           =  beqz $v0, .Ls65_80024DE4
           521  lui  v0,%hi          =  lui  $v0, %hi(D_800814A8)
       all three byte-identical, and `aligndiff's row list (150, 522, 523, 527,
       537) has nothing at 519, 520 or 521.  **Word 521 is the `beqz's DELAY
       SLOT**, so the `%hi' quantity is born after the branch has already read
       the `slti's result and `find_free_reg's half-open `[birth, death)' sees
       no overlap.  There was never an allocation to explain, and that is why
       no reload reading was needed.  Item 88's last three sentences, and the
       whole of the fourteenth visit's next step item 2, were built on it.
   97. **WHAT THE THREE ROWS ACTUALLY ARE, FROM THE TWO WORD STREAMS.**  The
       faulted words are only 522/523/527, and the flat arm's length is part of
       the same fault:
           parked  521 lui v0,%hi | 522 lw v1,%lo | 523 lui a0,0x80 |
                   524 lhu 0x98   | ... | 527 andi 0xffff | 528 andi 1
           target  521 lui $v0,%hi| 522 lui $a0    | 523 lw $v1,%lo  |
                   524 nop        | 525 lhu 0x98   | ... | 528 andi 1
       The parked arm fills the `lw %lo's load delay with the `lui a0' and pays
       for it with the extra `andi 0xffff'; the target puts the `lui a0' BEFORE
       the `lw %lo' and takes the assembler's `nop'.  The two changes are
       exactly word-neutral together, which is why item 86's `anded' cell reads
       872 alone.
   98. **THE ARM ORDER IS DECIDED BY REORG, NOT BY sched1, AND ITEM 90's CELL
       IS ONE REORG DECISION FROM THE TARGET.**  Word 521 is the delay slot,
       filled by `fill_slots_from_thread' from the FALL-THROUGH thread (the
       colour arm), because `mostly_true_jump' returns 0 for this gate's `EQ'
       condition and `fill_eager_delay_slots' (reorg.c:3905) then tries the
       fall-through first.  So the emitted 521 is whichever insn reorg lifts
       out of the arm, and 522/523 are what is left behind IN THE ARM's OWN
       ORDER.  Reproduced item 90's `anded + tie 2' cell exactly -- 874 / 873,
       13 rows, 2/7/1/3 -- and read its words:
           cell A  521 lui a0,0x80 | 522 lui v0,%hi | 523 lw v1,%lo | 524 nop
                   flat arm 534 lui v0,%hi | 535 lw v0,%lo | 536 nop |
                            537 lw a2,-0x14 | 538 lhu 0x98 | 539 ori | 540 sw
           target  521 lui $v0,%hi| 522 lui $a0    | 523 lw $v1,%lo| 524 nop
                   flat arm 534 lw $v0,%lo($v0) | 535 lui $a0 |
                            536 lw $a2 | 537 lhu $v1,0x98 | 538 ori | 539 sw
       **The arm order in cell A is `li, high, lw %lo' -- the `li' IS between
       the two in the pre-reorg stream, which is what item 88 says sched1
       cannot produce, and it does not have to: the TIE-2 BOOST puts the `li'
       FIRST and reorg then removes it.**  Take the `high' instead and (i) the
       arm reads `li, lw %lo, nop' -- the target's 522/523/524 -- and (ii) the
       flat arm's own `lui %hi' becomes redundant with a delay-slot insn that
       runs on both paths and goes away, which is the ONE word that makes 874
       into 873.  So cell A's whole residue is a single `if' in reorg.
   99. **THE GATE, AND THE CELL THAT PASSES IT.**  reorg.c:3533-3545 rejects a
       thread candidate only on `insn_sets_resource_p (trial, &opposite_needed,
       1)' or `may_trap_p' -- `set' and `needed' are empty for the FIRST
       candidate so they cannot reject it, and MIPS defines NEITHER
       `ANNUL_IFTRUE_SLOTS' nor `ANNUL_IFFALSE_SLOTS' so the annulling branch
       is dead code.  After a candidate loses the walk CONTINUES, because the
       loop condition is `(! lose || own_thread)' and `own_fallthrough' is 1
       for an arm reached only by falling through -- so the `high' is tried
       next and wins.  `opposite_needed' is `mark_target_live_regs (flat arm)',
       which starts from **`basic_block_live_at_start[b]' -- the FLOW-time
       pseudo set, with `reg_renumber' applied** -- so ANY pseudo live into the
       flat arm's block that lands in cv's hard register rejects the `li'.
       **MEASURED, and it is the best cell this park has had on these rows:**
           + `s32 k4;' and `__asm__("" : "=r"(k4));' as the first statement of
             `case 3:', `__asm__("" : : "r"(k4));' after the flat arm's
             `c = ...' load, state 3's arm = item 90's `anded + tie 2'
                               874 / 873, 10 rows, 3 register / 7 immediate /
                               **0 OPCODE** / 1 position -- **3 INDEPENDENT**
       k4 is live from the dominator, dies at the flat arm's head, shares $a0
       with cv because cv is born later, and $a0 is therefore live at the flat
       arm -- so the `li' loses and the `high' takes the slot.  **Words 515-533
       are then the TARGET's, byte for byte**, including `521 lui $v0,%hi /
       522 lui $a0,0x80 / 523 lw $v1,%lo / 524 nop'.  All three asm are
       instruction-free.  The seven immediate rows are branch displacements of
       the one-word gap and the independent three are 150, 534(+), 537.
       **THE CELL IN FULL, as a diff against the body below** -- four hunks,
       and `anded + tie 2' is just state 2's own arm spelling:
           declarations   + `    s32 k4;' after `    s32 k3;'
           `case 3:'      + `        __asm__("" : "=r"(k4));' as its FIRST
                            statement, above `if (*(s16 *)(p + 0x20) >= 7)'
           colour arm     `k3 = *(volatile u16 *)(p + 0x20) & 1;' for
                            `k3 = *(volatile u16 *)(p + 0x20);'
                          + `__asm__("" : "=r"(cv) : "0"(cv));' above the
                            existing `"0"(cv), "r"(k3)' tie
                          `if (k3 != 0)' for `if ((k3 & 1) != 0)'
           flat arm       + `__asm__("" : : "r"(k4));' immediately after
                            `c = *(u8 **)(D_800814A8 - 0x14);'
  100. **THE LAST WORD, AND ITS GATE IS ALSO NAMED.**  The 874 is the flat
       arm's own `lui %hi' at 534, which the target does not have.  It is
       deleted by `relax_delay_slots' (reorg.c:4118):
       `trial = next_active_insn (target_label); if (trial && ... &&
        redundant_insn (trial, insn, 0))'.  **Only the FIRST ACTIVE INSN at the
       label is tested**, and in the winning cell the k4 consumer asm is that
       insn, so the `high' is never offered.  Read it straight off `.dbr':
           L_out_pos1  (code_label 1387) (note 1389 DELETED)
                       (insn 1397 ... (asm_operands ("") ("") 0[(reg/v:SI 4 a0)]
                       (insn 1390 ... (set (reg:SI 2 v0) (high:SI ...)))
           a cv-live-in cell (code_label 1385) (note 1387 DELETED)
                       (insn 1391 ... (set (reg:SI 2 v0) (mem:SI (lo_sum:SI
                                        (reg:SI 2 v0) (symbol_ref ...)))))
       -- the second has no `high' at all, because there the flat arm's first
       active insn WAS the `high' and the redundancy fired.  So the next cell
       needs the device's consumer to sit strictly BETWEEN the flat arm's
       `high' and cv's definition, and that is a sched1 placement problem: the
       asm has no consumer, so it is priority (1) and FLOATS to the front of
       the block exactly as the `li' does in item 87.  Giving it a data
       dependence moves it the other way and costs the register:
           consumer asm reads `k4' and `c'          873 / 7  2/0/1/4
           consumer asm reads `k4' and `D_800814A8' 874 / 11 3/7/0/1
       -- in both, k4 outlives cv's birth and loses $a0, and the slot goes back
       to the `li'.  **The boundary is exactly whether k4 dies before cv is
       born**: consumer at flat-arm statement 0, 1 or 2 gives 874 / 10 with the
       target's colour block, and at statement 3 or 4 gives 873 / 7 with the
       `li' back in the slot and the flat arm sharing $a0 instead.
  101. **THE STRUCTURAL WITNESS, AND IT IS WHY STATE 2 MATCHES AND STATE 3 DOES
       NOT.**  State 2's inner gate is `>= 5', so gcc emits `slti / bnez' -- an
       `NE' condition -- and `mostly_true_jump' returns 1 for `NE', so
       `fill_eager_delay_slots' fills from the TARGET thread first.  The slot
       then takes the FLAT arm's `lui %hi', the COLOUR arm's own copy is the
       redundant one, and state 2 emits
           133 bnez v0 | 134 lui $v0,%hi | 135 lui $a0,0x80 | 136 lw $v1,%lo |
           137 nop
       byte-identical to the target -- the same ten-word shape state 3 is
       missing.  State 3's gate is `< 0xD', `slti / beqz', an `EQ' condition,
       `mostly_true_jump' 0, fill from the fall-through.  **The target's own
       state 3 is a `beqz' too, so the original also filled from the
       fall-through and its `li' was rejected -- item 99's cell is the right
       shape and not a coincidence.**  And state 3 cannot be given state 2's
       route: `rare_destination' is 0 on both sides (each walk reaches a
       CODE_LABEL, and the colour arm's walk stops at its own conditional
       jump), the loop-note tests cannot fire, and `condjump_expect_p' has no C
       spelling -- so `prediction' is structurally 0 for this gate.
  102. NOT WORTH A COMPILE, in addition to the fourteenth visit's list.  An
       instruction-free self-tie on `cv' at the head of state 3's FLAT arm, at
       two positions, on the parked body and on cell A -- all four
       bit-identical to their bases (873 / 5 and 874 / 13), because the tie's
       output is immediately overwritten by `cv = 0x80E080' and the insn is
       deleted as dead.  `.greg' shows the flat arm's block going straight
       `(code_label 1385) (note NOTE_INSN_DELETED) (note NOTE_INSN_DELETED)
        (insn 1390 (set (reg:SI 2 v0) (high:SI ...)))'.  **A tie whose output
       is dead cannot make a register live** -- the device needs the flat arm
       to CONSUME an incoming value, and `cv' cannot be that value because the
       target's own flat arm emits the constant itself (words 535 and 538).
       Also measured and inert: making `cv' itself live into the flat arm with
       `__asm__("" : "=r"(c) : "0"(c), "r"(cv));' -- it DOES reject the `li'
       and DOES share the `%hi' (the only cell that has both), but cv leaves
       $a0 and the cell reads 874 / 24, 15 register rows.

  103. **ONE TOOLING NOTE, AND IT COST ME A SPLICE.**  `parkresidue.py:89'
       locates the park's declaration block with
       `r"^\s*DECLARATIONS\b[^\n]*\n(.*?)^\s*END DECLARATIONS\s*$"', and
       `\s*' matches LEADING INDENTATION -- so **a prose line whose first word
       is `DECLARATIONS' opens the block early** and every later prose line is
       then offered to the declaration filter.  The fourteenth visit's
       "WHAT I HELD CONSTANT" wrapped exactly that way and was harmless only
       because nothing followed it; inserting this section after it made
       `parksplice' emit ~40 lines of prose into the unit and die on
       "unterminated character constant".  Both sentences are reworded now.
       Add it to the header hazards next to the `*' + `/' rule: never let a
       prose line BEGIN with that word.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-94 are untouched except where
   item 95-102's own row says otherwise.  Every cell varied ONLY state 3: its
   colour arm (the `anded' local and tie 2, i.e. item 90's spelling), its flat
   arm's statement list, and one instruction-free asm at the head of `case 3:'.
   State 1, state 2, state 4, state 3's `+0x60' block, the three `0xFF' store
   positions and state 2's whole colour block are byte-identical in all of
   them.  I changed NO prototype, NO arity, NO alias, NO declared width and NO
   struct field.  Every `__asm__' I measured is instruction-free, so no
   asm-with-an-instruction decision is owed.  **The body below and the
   park's declaration block are byte-identical to the fourteenth visit's**,
   so no arm's statement count moved: the jtbl note below stands unchanged and
   `linkcheck' is NOT owed.

   NEW NAMED NEXT STEP -- ONE WORD, ONE GATE, AND IT IS A PLACEMENT PROBLEM.
     1. **Start from item 99's cell, not from the parked body.**  It is 874
        words with 3 independent rows and 0 opcode rows, and its words 515-533
        are the target's.  The parked 873 / 5 is kept below only because it is
        word-exact.
     2. **The whole job is to get the flat arm's own `lui %hi' to be
        `next_active_insn (target_label)' while k4 still dies before cv is
        born.**  The k4 consumer asm is priority (1) with no consumer of its
        own, so sched1 floats it to the front of the flat arm's block -- item
        87's float, in a new place.  What is NOT tried: raising that asm's
        sched1 priority without lengthening k4 (a single-set destination for it
        would boost it by `birthing_insn_p', which is item 88(a) run the OTHER
        way and is the one direction that helps here), and a device whose
        consumer is an EXISTING flat-arm insn rather than an added one.
     3. **If item 2 lands, re-price rows 150/537 before anything else.**  Item
        91's -1 register / +2 position per arm reproduces on the new base:
        item 99's cell plus state 3's flat-arm read swap is 874 / 11,
        1 register / 3 position.
     4. Do NOT spend another visit on reload (item 95), on an allocation story
        for words 519-521 (item 96), on `mostly_true_jump' for state 3's gate
        (item 101), or on a `cv' tie in either flat arm (item 102).

   GATE (agent-s65o, 2026-12-02).  BEFORE: `parksplice.py func_s65_8002458C'
   into a private copy of `git show HEAD:csrc/ovl_dng_s65.c' reported
   "873 words, 5 aligned differences", and `aligndiff --breakdown' on the
   `onefunc' standalone built from that splice reported 873/873, 5 rows,
   partition 2/0/1/2 with rows 150, 522(-), 523(X), 527(+), 537 -- the parked
   figure, reproduced before anything was changed.  AFTER: the body in this
   file is BYTE-IDENTICAL to the fourteenth visit's, so the same splice is the
   after-measurement; `ovlverify' over all FIVE definitions in that unit copy,
   named literally (exit 0): func_s65_8002405C 42/42 0 differing,
   func_s65_80024104 184/184 0, func_s65_800243E4 67/67 0,
   func_s65_800244F0 39/39 0, and func_s65_8002458C 873 words /
   **8 differing (masked)**.  A FRESH `parksplice' of the park AS WRITTEN
   reports "873 words, 5 aligned differences".  `clang-format
   -style=file:.clang-format --output-replacements-xml' on that spliced copy:
   0 replacements.  `parkcheck.py': 0 bad.  `csrc/', `include/', `splat/' and
   `tools/' are unmodified -- I never edited them and worked only in private
   copies under `.agentwork/s65o/' with their own `AZURE_SCRATCH' and `TMPDIR'.
   I ran no build, no sweep and no permuter.
   **NOT a landing: 5 rows, not 0.**

  104. **THE WORD IS RECOVERED, AND THE GATE IS OPENED BY A DEPENDENCE RATHER
       THAN BY A PRIORITY.  873 / 873, 2 ROWS, 2 register / 0 immediate / ZERO
       opcode / ZERO position.**  The cell is item 99's, plus two edits in
       state 3's FLAT arm only -- name the pointer and feed the k4 consumer
       that name:
           `b = (u8 *)D_800814A8;'
           `__asm__("" : : "r"(k4), "r"(b));'
           `c = *(u8 **)(b - 0x14);'
           `*(volatile u16 *)(b + 0x98);'
           `cv = 0x80E080;'
           `*(u32 *)(c + 0xC) = cv;'
       Why it works, read off `.sched' for that block.  sched1 schedules a
       block BACKWARD, so the pick at the LARGEST T is the insn emitted FIRST,
       and `relax_delay_slots' only tests the first one.  The k4 consumer has
       no consumer of its own, so `INSN_REF_COUNT' is 0, it is in the ready
       list from T-1, it loses every sort at priority (1), and it is picked
       LAST.  Reading `b' makes it a CONSUMER of the `lw %lo', so the `lw %lo'
       is not ready until the asm is picked and the `lui %hi' not until one
       step after that -- the two boosted insns are driven to the END of the
       walk, i.e. to the FRONT of the block:
           ready list at T-6: 1395 (1), now 1395       <- the asm
           ready list at T-7: 1393 (7f000001), now 1393 <- lw %lo
           ready list at T-8: 1390 (7f000001), now 1390 <- lui %hi
       so the emitted arm is `lui %hi / lw %lo / <asm> / li / lw -0x14 /
       lhu 0x98 / ori / sw', `next_active_insn (1387)' IS the `high', and
       reorg.c:4118 deletes it against the delay slot's copy.  The arm emits
       SIX words and they are the target's but for row 537.
  105. **THE POINTER MUST BE NAMED, AND THE CELL THAT PROVES IT IS THE
       FIFTEENTH VISIT's OWN 874 / 11.**  Item 100's "consumer asm reads `k4'
       and `D_800814A8'" cell is the same device with the value spelled as the
       global rather than as a local pointer.  **It fires the gate too** -- its
       `.greg' flat arm opens `(note DELETED) (note DELETED) (note DELETED)'
       and the `high' is gone -- but reload serves the asm's input out of `$t2'
       and then copies, so the block reads
           lui %hi / lw t2,%lo / <asm> / move v0,t2 / li / lw -0x14 / lhu / ori
       and the `move' is the word the `high' gave back.  Naming the value
       `u8 *b' puts ONE pseudo (`reg/v 97') under the asm and both reads, the
       copy disappears, and the arm is six words.  The lesson is general for
       this unit: a device that has to consume a global's VALUE should consume
       a named local that holds it, not the global.
  106. **WHY THE FIFTEENTH VISIT's TWO NAMED ROUTES ARE BOTH SHUT, AND WHY
       THIS ONE IS NOT.**  Route 1 was "raise that asm's sched1 priority
       without lengthening `k4'".  It cannot be reached at all:
       `schedule_insn' (sched.c:2616) returns before touching the ready list
       when `LOG_LINKS (insn) == 0', and `adjust_priority' is only ever called
       on a `prev' reached THROUGH those links -- so an insn with no consumer
       in the block is never offered the `birthing_insn_p' boost, whatever its
       destination.  And the boost would be the wrong direction anyway: a
       boosted insn WINS its sorts, is picked at a SMALL T, and is therefore
       emitted LATE, which is the opposite of what the gate needs.  Measured
       as a control, with a single-set `s32 k5' output on the consumer and a
       second input-only asm reading `k5' to give it a consumer:
           `"=r"(k5) : "r"(k4)' + `"" : : "r"(k5)', flat statement 1
                                              874 / 10  2/7/0/1 -- BIT-IDENTICAL
                                                        to item 99's cell
           the same pair at flat statement 2  874 / 10  2/7/0/1
           the same with the second asm also reading the global
                                              875 / 12  3/7/0/2
       The chain floats as ONE unit: the no-consumer tail is picked last, the
       boosted head one step after it, and BOTH land ahead of the `high'.
       Route 2 was "a device whose consumer is an EXISTING flat-arm insn".
       That is shut from the other side -- an asm whose output is tied to `c'
       or to `cv' has the STORE as its consumer, so it is picked at T-2 and
       emitted next to the store, k4 then outlives `cv''s birth, and the cell
       is item 100's 873 / 7:
           `"=r"(c) : "0"(c), "r"(k4)', flat statement 1   873 / 7  2/0/1/4
           the same at statement 2                         873 / 7  2/0/1/4
           `"=r"(cv) : "0"(cv), "r"(k4), "r"(b)' before the store
                                                           873 / 6  1/0/1/4
       **The route that works is neither: keep the consumer a pure float and
       give it a LOG_LINK on the block's first producer.**  A float with a
       producer is pushed backward through the walk and DRAGS its producers
       with it, which is the only motion that puts a boosted insn first.
  107. **WHAT ROWS 150 AND 537 ARE WORTH ON THIS BODY -- THREE PRICES, ALL
       WORSE THAN 873 / 2.**  Both rows are item 92's one fault twice: `b'
       dies AT the dead `lhu' in sched1's order (`.sched' prints
       `REG_DEAD (reg/v:SI 97)' on that insn), the temp is born there, the
       ranges do not overlap and `find_free_reg' hands the temp the base's
       `$v0'.  Measured on this base:
           state 3's flat arm, volatile read before the `c' load
                                              873 / 3  1 register / 2 position
           state 2's flat arm, same swap      873 / 3  1 register / 2 position
           BOTH swaps                         873 / 4  **ZERO register** /
                                                       4 position
           state 3, any in-block device that holds `b' live past the dead read
                                              873 / 3  1 register / 2 position
           state 2, the same                  873 / 5  1 register / 4 position
       The swap's two rows are the `lw -0x14' and the `lhu' transposed (item
       91's price, unchanged).  The DEVICE's two rows are different and worth
       knowing: they are the `ori' displaced to word 536 from the target's 538,
       because the device is an eighth insn in a seven-insn, seven-cycle block
       and the priority-(1) `ori' floats into the slack -- item 93's mechanism,
       in its new place.  Eight separate devices were measured and ALL EIGHT
       print the same two rows:
           `"" : : "r"(b)' after `cv = 0x80E080'            873 / 3  1/0/0/2
           the same after the store                         873 / 3  1/0/0/2
           the same also reading `c', `cv', or both         873 / 3  1/0/0/2 x4
           `"=r"(c) : "0"(c), "r"(b)' after the volatile read
                                                            873 / 3  1/0/0/2
           `"=r"(cv) : "0"(cv), "r"(b)' before the store    873 / 3  1/0/0/2
  108. **ITEM 93's INERT LIST, RE-CROSSED AGAINST THIS BODY: STILL INERT, AND
       ITS 873 / 8 FAMILY STILL COSTS FOUR POSITION ROWS.**  Thirteen cells on
       STATE 2's flat arm, with `u8 *b2' naming the pointer and `u16 vq2' the
       dead read, state 3 left as the body above.  Base is 873 / 2.
         INERT -- 873 / 2, bit-identical to the base:
           `b2' named, both reads through it, no device
           + `__asm__("" : : "r"(b2));' after both reads
           + `__asm__("" : "=r"(b2) : "0"(b2), "r"(vq2));'
           `cv2 = 0x800000; cv = cv2 | 0xE080;'
         REGISTER ROW 150 CLOSED, FOUR POSITION ROWS -- 873 / 5, 1/0/0/4:
           + `__asm__("" : : "r"(b2), "r"(vq2));' after both reads
           + the same after `cv = 0x80E080'
           + the same AFTER the store
           + `__asm__("" : "=r"(cv) : "0"(cv), "r"(b2), "r"(vq2));'
           + the same cv-tie reading only `b2'
           + `__asm__("" : "=r"(c) : "0"(c), "r"(vq2), "r"(b2));'
           + the `cv2' split AND the cv-tie reading `b2'
         ROW 150 KEPT AND FOUR POSITION ROWS -- 873 / 6, 2/0/0/4:
           + the cv-tie reading only `vq2'
           + `__asm__("" : : "r"(vq2));' alone
       Every figure item 93 recorded reproduces, shifted only by the base's own
       rows (its 873 / 5 base became 873 / 2, its 873 / 8 became 873 / 5, its
       873 / 9 became 873 / 6).
       **ONE REFINEMENT, AND IT IS A PAIR: item 93's "four position rows" for
       state 2 becomes TWO when state 2's arm ALSO carries a float asm.**  With
       `b2' named, `__asm__("" : : "r"(b2));' as the arm's second statement AND
       a second `"r"(b2)' asm after `cv = 0x80E080', after the store, or a
       `c'-tie reading `b2' after the volatile read, row 150 closes at
       873 / 3, 1 register / 2 position -- the same price state 3 pays.  Three
       cells, all three the same figure.  Neither half is worth anything alone
       (the float alone is inert, the device alone costs four), which is this
       park's fifth paired change.  It still does not beat 873 / 2, and state 2
       and state 3 closed together is 873 / 4 either way.
       **So the re-cross is a clean NEGATIVE for state 2** -- there is no inert entry in item 93 that this body turns
       into a find.  The park's other two re-cross candidates: the second tie's
       `cv'-input variants were re-crossed by item 90's own table and by
       `H.raw.arm' below, and the park has no `txc' spelling to re-cross.
  109. **THE SWAP's TWO POSITION ROWS CANNOT BE GIVEN BACK BY sched2, AND THE
       ONE EXIT IS NOW NAMED AND UNREACHABLE.**  Item 94 said this from the old
       base; here is the trace on the new one.  With the volatile read first in
       SOURCE, sched1 emits `lhu' then `lw -0x14', `local_alloc' sees `b' live
       past the dead read and hands the temp `$v1' -- the target's register --
       and sched2's own ready list then reads
           ready list at T-3: 2276 (1) 1398 (2) 1401 (2), now 1401 1398 2276
       with 1398 the `lhu' and 1401 the `lw -0x14'.  EQUAL priority (each has
       exactly one load above it), so the choice falls through
       `rank_for_schedule's class test to `INSN_LUID', which IS sched1's order,
       and 1401 is picked first and therefore emitted LAST.  **The class test
       is the only exit and it is unreachable from C**: class 1 needs
       `insn_cost (candidate, link, last_scheduled_insn) != 1', i.e. the last
       scheduled insn must be a NON-ASM consumer of the `lw -0x14' -- and
       `mips.h's `ADJUST_COST' plus `insn_cost's clamp make every anti- and
       output-link cost 1 (class 3), while an ASM consumer sets
       `LINK_COST_FREE' and forces cost 1 outright.  The only non-asm consumer
       of `c' in that block is the STORE, and the store is what occupies T-1,
       so it can never be `last_scheduled_insn' when the two loads are sorted.
       Adding an asm after the store does not help for exactly that reason, and
       the cell says so: 874 / 12, 1/6/0/5.
  110. **CELLS MEASURED AND REJECTED ON THIS BODY, beyond items 106-108.**  All
       on the standalone, base 873 / 2 re-confirmed between groups.
           colour arm left RAW, flat arm as item 104          873 / 5  2/0/1/2
             (that is the FIFTEENTH visit's figure exactly -- `anded + tie 2'
              is still load-bearing, and the pair is still a pair)
           flat arm's asm reading only `b', no `k4'           874 / 12  2/7/0/3
           the asm at flat statement 2 or 3 instead of 1      873 / 2 both
           `__asm__("" : "=r"(b) : "0"(b), "r"(k4));' at statement 1
                                                              873 / 2
           the same tie at statement 2, 3 or 4                874 / 13  2/7/1/3
           `b' made live OUT of the arm (`"" : : "r"(b)' after the `if')
                                                              873 / 4  4/0/0/0
             -- `b' leaves `$v0' for `$a3' and takes the whole arm with it
           the same with a tie instead of an input asm        873 / 2 (the
             tie's output is dead and the insn is deleted, item 102's rule)
           volatile read through the global, `c' load through `b'
                                                              873 / 2
           `c' load through the global, volatile read through `b'
                                                              873 / 2
           `b' declared `u16 *' with both reads cast          873 / 2
           `b++; b--;' after the volatile read, and after the store
                                                              873 / 2 both
           volatile read moved after `cv = 0x80E080'          873 / 2
           volatile read moved after the STORE                874 / 14  1/8/0/5
           naming the dead read `u16 vq' in state 3 and feeding it INSIDE the
             arm                                              873 / 4 to 873 / 6
             (2 to 4 register rows -- feeding it inside the arm COSTS rows,
              unlike in state 2 where the same devices are free)
           swapped arm + a `b' self-tie BETWEEN the volatile read and the `c'
             load, to drop the `c' load's sched2 priority to 1
                                                              873 / 3  1/0/0/2
             -- the tie does NOT drop it: `.sched2' prints the tie at
             priority 2 and the `c' load at 2 + 1 - 1 = 2, and worse, the tie
             SERIALISES the two loads so they are never sorted against each
             other at all (`lhu' T-5, tie T-4, `c' load T-3).  The same tie
             before the volatile read is the same figure, and the same tie also
             carrying `k4' is 874 / 14.
  111. NOT WORTH A COMPILE, in addition to the fifteenth visit's list.  Any
       further asm device inside state 3's flat arm: the block is seven insns
       in seven cycles, an eighth adds a cycle, and the only insn that can
       occupy the step after the `lhu' is one whose `INSN_LUID' is above the
       `ori''s, which displaces the `ori' -- that is items 107's eight cells
       and it is a derivation, not a sample.  Any attempt to raise the `ori''s
       priority from C: `priority' (sched.c) walks LOG_LINKS, i.e. PRODUCERS,
       and the `ori''s only producer is the `li' of a constant, which has none
       of its own, so the `ori' is priority 1 in every spelling of
       `cv = 0x80E080'.  And any attempt to reach `$v1' for the dead read
       without a live-range overlap: `$v0' is held in that block by `b' and by
       nothing else, so the overlap IS the only lever.

   WHAT I HELD CONSTANT.  Facts 1-32 and items 23-103 are untouched except
   where an item above says otherwise.  Every cell varied ONLY state 3's flat
   arm, state 2's flat arm, and one instruction-free asm at the head of
   `case 3:'.  State 1, state 4, state 3's `+0x60' block, state 3's and state
   2's colour blocks, the three `0xFF' store positions and every prototype,
   arity, alias, declared width and struct field are byte-identical to the
   fifteenth visit's.  Every `__asm__' in the body and in every cell is
   instruction-free, so no asm-with-an-instruction decision is owed.
   **TWO THINGS DID MOVE AND BOTH NEED SAYING OUT LOUD.**  The function's
   declaration block gained `u8 *b;' and `s32 k4;' (after `s32 k3;'), and
   state 3 gained TWO statements -- the `__asm__("" : "=r"(k4));' at the head
   of `case 3:' and the `b = (u8 *)D_800814A8;' plus its consumer asm in the
   flat arm, against one statement removed there.  **STATE 3's ARM STATEMENT
   COUNT HAS CHANGED, so `linkcheck' IS OWED** on this body even though the
   word count is unchanged at 873 and `jtbl_s65_80024048' is still five
   entries.

   NEW NAMED NEXT STEP -- TWO ROWS, ONE FAULT, AND IT IS AN ALLOCATION
   QUESTION ONLY.
     1. **Do not look for another device in either flat-arm block.**  Item 111
        is a derivation over the whole device class, and items 107 and 108
        between them measure twenty-one of them.  The two rows need `b' and the
        dead read's temp to OVERLAP without a transposition, and nothing inside
        those blocks can do both.
     2. **MAKING THE DEAD READ's TEMP NON-LOCAL IS ALREADY MEASURED AND IT IS
        INERT.**  I tried it before writing this: name the dead read `u16 vq'
        in state 3's flat arm and consume it in the SUCCESSOR block, so
        `global_alloc' prices it with `b' already holding `$v0' from
        `local_alloc'.  Four cells, every one BIT-IDENTICAL to the body above
        at 873 / 2 with rows 150 and 537 unchanged -- `vq' named and never
        consumed, `vq' consumed by an input asm after the `if', the same by a
        tie also reading `b', and both arms' reads named at once.  The temp
        takes `$v0' whichever allocator hands it out.  So the axis is closed
        and the remaining lever really is only the live-range overlap.
     3. **If 2 fails, hand the permuter THIS body.**  The fifteenth visit's two
        permuter runs were on the 873 / 5 and on cell (B); neither had zero
        opcode and zero position rows, and the permuter's whole value is on a
        residue that is purely allocation.
     4. **ALL FOUR SWEEPS HAVE NOW BEEN RUN ON THIS BODY AND ALL FOUR ARE
        EMPTY AT A CONFIRMED BASE.**  Each one re-measured the standalone and
        agreed with the unit at 2 rows / 873 words before sweeping, and each
        printed "final 2 rows, 873/873 words":
          `devsweep'    0 devices already present, 5681 candidates per round
                        over 299 statements and 18 names -- "no wrapper helps"
          `refsweep'    "no cancelled pair helps"
          `stmtsweep'   "no safe move helps"
          `widthsweep'  "no width change helps"
        So the sweep axis is closed on the 873 / 2 body as well as on the two
        older ones.  Do not re-run any of the four.
     5. Do NOT re-run items 106-108, the five sweeps on the OLD bodies, reload
        (item 95), `mostly_true_jump' for state 3's gate (item 101), or a `cv'
        tie in either flat arm (item 102).

   GATE (agent-s65p, 2026-12-02).  BEFORE: `parksplice.py func_s65_8002458C'
   into a private copy of `git show HEAD:csrc/ovl_dng_s65.c' reported
   "873 words, 5 aligned differences", and `aligndiff --breakdown' on the
   `onefunc' standalone built from that splice reported 873/873, 5 rows,
   partition 2/0/1/2 with rows 150, 522(-), 523(X), 527(+), 537 -- the parked
   figure, reproduced before anything was changed.  Item 99's cell was then
   reproduced exactly on it (874/873, 10 rows, 3 independent, rows 150, 534(+),
   537) before any new cell was measured.  AFTER: a FRESH `parksplice' of the
   park AS WRITTEN into a second pristine copy reports "873 words, 2 aligned
   differences", and `aligndiff --breakdown' on that unit copy reports 873/873,
   2 rows, partition 2 register / 0 immediate / 0 opcode / 0 position, rows 150
   and 537, with the breakdown's own STRUCTURALLY COMPLETE note.  `ovlverify'
   over all FIVE definitions in that unit copy, named literally (exit 0):
   func_s65_8002405C 42/42 0 differing, func_s65_80024104 184/184 0,
   func_s65_800243E4 67/67 0, func_s65_800244F0 39/39 0, and
   func_s65_8002458C 873 words / **2 differing (masked)**, down from 8.
   `clang-format -style=file:.clang-format --output-replacements-xml' on that
   spliced copy: 0 replacements.  `csrc/', `include/', `splat/' and `tools/'
   are unmodified -- I never edited them and worked only in private copies
   under `.agentwork/s65p/' with their own `AZURE_SCRATCH' and `TMPDIR'.
   I ran no build and no permuter.
   **NOT a landing: 2 rows, not 0.  Word-exact, zero opcode, zero position.**


DECLARATIONS
typedef struct UnkDngS65Pt
{
    u8 pad_00[0x2];
    u16 unk_02;
    u8 pad_04[0x2];
    u16 unk_06;
    u8 pad_08[0x2];
    u16 unk_0A;
} UnkDngS65Pt;
extern UnkDngS65Pt D_80083780p __asm__("D_80083780");
extern u8 D_80025330[];
extern u8 D_80025348[];
extern u8 D_80025360[];
extern u8 D_8002536C[];
extern UnkSlot D_80082E80;
extern s16 D_80082E86;
extern u16 D_80082E94;
void func_800B835C(u8 *, s32 *, s32, s32);
s32 func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
s32 func_80053EF0(s32);
s32 func_800A56E0(s32);
void func_s65_800243E4_3(u8 *, UnkVec *, UnkSlot *) __asm__("func_s65_800243E4");
END DECLARATIONS
*/
void func_s65_8002458C(u8 *p, UnkVec *v, UnkSlot *s)
{
    Unk80083160 *g = &D_80083160;
    UnkNode *n;
    u8 *q;
    u8 *e;
    u8 *o;
    UnkVec *m;
    UnkSlot *r;
    Unk80083462 *h;
    u8 *c;
    s32 cv;
    s32 k;
    s32 k2;
    s32 k3;
    u8 *b;
    s32 k4;
    s32 arr[2];
    SVECTOR a;
    SVECTOR w;

    *(s16 *)(p + 0x2A) = *(u16 *)(p + 0x2A) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)(D_800814A8 + 0xF4) = (u32)D_80025330;
        D_80082E86 = 6;
        D_8002536C[0x10] = 0;
        D_8002536C[0x11] = 0;
        D_8002536C[0x12] = 0;
        D_8002536C[0x14] = 0xFF;
        D_8002536C[0x15] = 0xFF;
        D_8002536C[0x16] = 0xFF;
        arr[0] = 0x1000340;
        arr[1] = 0x400040;
        func_800B835C(D_8002536C, arr, 1, 0);
        k = *(u16 *)(p + 0xA);
        D_80025384 = 1;
        *(s16 *)(p + 0xA) = k + 1;
        /* fall through */
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        o = (u8 *)D_800814A8;
        *(s16 *)(p + 0x20) = 0x14;
        *(s16 *)(o + 0xA6) = *(u16 *)(o + 0xA6) - 1;
        o[0xA8] = p[0x8];
        *(s16 *)(p + 0x26) = *(u16 *)(D_800814A8 + 0x2A);
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0x2A) = 0;
        func_s65_800243E4_3(p, v, s);
        if (*(u8 **)(p + 0x68) != NULL)
        {
            a.vx = 0x340;
            a.vy = 0x100;
            a.vz = 0x40;
            a.pad = 0x40;
            w.vx = 0x360;
            w.vy = 0x120;
            func_800B8FC8(*(u8 **)(p + 0x68), (s32 *)&a, (s32 *)&w, 0, 1);
        }
        if (*(u8 **)(p + 0x64) != NULL)
        {
            a.vx = 0x340;
            a.vy = 0x100;
            a.vz = 0x40;
            a.pad = 0x40;
            w.vx = 0x360;
            w.vy = 0x120;
            func_800B8FC8(*(u8 **)(p + 0x64), (s32 *)&a, (s32 *)&w, 1, 1);
        }
        break;
    case 2:
        if (*(s16 *)(p + 0x20) < 9)
        {
            if (*(s16 *)(p + 0x20) >= 5)
            {
                c = *(u8 **)(D_800814A8 - 0x14);
                *(volatile u16 *)(D_800814A8 + 0x98);
                k3 = *(volatile u16 *)(p + 0x20) & 1;
                cv = 0x800000;
                __asm__("" : "=r"(cv) : "0"(cv));
                __asm__("" : "=r"(cv) : "0"(cv), "r"(k3));
                cv |= 0xE080;
                if (k3 != 0)
                {
                    cv = 0x709070;
                }
                *(u32 *)(c + 0xC) = cv;
            }
            else
            {
                c = *(u8 **)(D_800814A8 - 0x14);
                *(volatile u16 *)(D_800814A8 + 0x98);
                cv = 0x80E080;
                *(u32 *)(c + 0xC) = cv;
            }
        }
        *(s16 *)(p + 0x20) = *(u16 *)(p + 0x20) - 1;
        if (*(s16 *)(p + 0x20) <= 0)
        {
            *(s16 *)(p + 0x20) = 0x10;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        if (*(s16 *)(p + 0x20) == 0x11)
        {
            func_800A56E0(func_80053EF0(4) != 2 ? 0x300 : 0x4300);
        }
        if (*(s16 *)(p + 0x20) < 9)
        {
            if (func_8003DF74((u8 *)D_80082E80.unk_08, &D_80082E80, (s16 *)(p + 0xC), 0) != 0)
            {
                if (*(s16 *)(p + 0x20) >= 7)
                {
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        q = (u8 *)n + 0x20;
                        *(s16 *)(q + 0x2a) = 1;
                        n->unk_10 = (u32)func_s65_800244F0;
                        func_8004491C(n, (u32)D_80045340);
                        r = (UnkSlot *)n->unk_0C;
                        r->unk_10 = 0x20;
                        r->unk_14 |= 0xC;
                        m = n->unk_08;
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                        *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                        *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                        *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                        r->unk_1E = 0xC00;
                        r->unk_1C = 0xC00;
                        *((u8 *)r + 0xE) = 0xFF;
                        *((u8 *)r + 0xD) = 0xFF;
                        *((u8 *)r + 0xC) = 0xFF;
                        *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025348;
                        r->unk_08 = (u32)((u8 *)n + 0x92);
                        q[0x7a] = 0x40;
                        q[0x7b] = 0x40;
                    }
                    if ((*(u16 *)(p + 0x20) & 1) == 0)
                    {
                        n = func_8003FC64(0x212);
                        if (n != NULL)
                        {
                            q = (u8 *)n + 0x20;
                            *(s16 *)(q + 0x2a) = 1;
                            n->unk_10 = (u32)func_s65_800244F0;
                            func_8004491C(n, (u32)D_80045340);
                            r = (UnkSlot *)n->unk_0C;
                            r->unk_10 = 0x20;
                            r->unk_06 = -4;
                            r->unk_14 |= 0xC;
                            m = n->unk_08;
                            *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                            *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                            *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                            *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                            *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                            *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                            r->unk_1E = 0xC00;
                            r->unk_1C = 0xC00;
                            *((u8 *)r + 0xE) = 0x80;
                            *((u8 *)r + 0xD) = 0x80;
                            *((u8 *)r + 0xC) = 0x80;
                            *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025360;
                            r->unk_08 = (u32)((u8 *)n + 0x92);
                        }
                    }
                }
                else
                {
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        q = (u8 *)n + 0x20;
                        *(s16 *)(q + 0x2a) = 0xC;
                        n->unk_10 = (u32)func_s65_800244F0;
                        func_8004491C(n, (u32)D_80045340);
                        r = (UnkSlot *)n->unk_0C;
                        r->unk_10 = 0x20;
                        r->unk_14 |= 0xC;
                        m = n->unk_08;
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                        *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                        *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                        *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                        r->unk_1E = 0xC00;
                        r->unk_1C = 0xC00;
                        *((u8 *)r + 0xE) = 0xFF;
                        *((u8 *)r + 0xD) = 0xFF;
                        *((u8 *)r + 0xC) = 0xFF;
                        *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025348;
                        r->unk_08 = (u32)((u8 *)n + 0x92);
                        q[0x7a] = 0;
                        q[0x7b] = 0;
                    }
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        q = (u8 *)n + 0x20;
                        *(s16 *)(q + 0x2a) = 1;
                        n->unk_10 = (u32)func_s65_800244F0;
                        func_8004491C(n, (u32)D_80045340);
                        r = (UnkSlot *)n->unk_0C;
                        r->unk_10 = 0x20;
                        r->unk_06 = -4;
                        r->unk_14 |= 0xC;
                        m = n->unk_08;
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                        *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                        *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                        *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                        r->unk_1E = 0xC00;
                        r->unk_1C = 0xC00;
                        *((u8 *)r + 0xE) = 0x80;
                        *((u8 *)r + 0xD) = 0x80;
                        *((u8 *)r + 0xC) = 0x80;
                        *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025360;
                        r->unk_08 = (u32)((u8 *)n + 0x92);
                    }
                }
                if (*(s16 *)(p + 0x20) < 4)
                {
                    *(s16 *)(p + 0x18) = (*(s16 *)(p + 0xC) + *(s16 *)(p + 0x12)) / 2;
                    *(s16 *)(p + 0x1A) = (*(s16 *)(p + 0xE) + *(s16 *)(p + 0x14)) / 2;
                    *(s16 *)(p + 0x1C) = (*(s16 *)(p + 0x10) + *(s16 *)(p + 0x16)) / 2;
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        q = (u8 *)n + 0x20;
                        *(s16 *)(q + 0x2a) = 0xC;
                        n->unk_10 = (u32)func_s65_800244F0;
                        func_8004491C(n, (u32)D_80045340);
                        r = (UnkSlot *)n->unk_0C;
                        r->unk_10 = 0x20;
                        r->unk_14 |= 0xC;
                        m = n->unk_08;
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0x18);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0x1A);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x1C);
                        *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                        *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                        *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                        r->unk_1E = 0xC00;
                        r->unk_1C = 0xC00;
                        *((u8 *)r + 0xE) = 0xFF;
                        *((u8 *)r + 0xD) = 0xFF;
                        *((u8 *)r + 0xC) = 0xFF;
                        *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025348;
                        r->unk_08 = (u32)((u8 *)n + 0x92);
                        q[0x7a] = 0;
                        q[0x7b] = 0;
                    }
                }
                *(s16 *)(p + 0x12) = *(u16 *)(p + 0xC);
                *(s16 *)(p + 0x14) = *(u16 *)(p + 0xE);
                *(s16 *)(p + 0x16) = *(u16 *)(p + 0x10);
            }
        }
        break;
    case 3:
        __asm__("" : "=r"(k4));
        if (*(s16 *)(p + 0x20) >= 7)
        {
            if (*(s16 *)(p + 0x20) < 0xD)
            {
                c = *(u8 **)(D_800814A8 - 0x14);
                *(volatile u16 *)(D_800814A8 + 0x98);
                k3 = *(volatile u16 *)(p + 0x20) & 1;
                cv = 0x800000;
                __asm__("" : "=r"(cv) : "0"(cv));
                __asm__("" : "=r"(cv) : "0"(cv), "r"(k3));
                cv |= 0xE080;
                if (k3 != 0)
                {
                    cv = 0x709070;
                }
                *(u32 *)(c + 0xC) = cv;
            }
            else
            {
                b = (u8 *)D_800814A8;
                __asm__("" : : "r"(k4), "r"(b));
                c = *(u8 **)(b - 0x14);
                *(volatile u16 *)(b + 0x98);
                cv = 0x80E080;
                *(u32 *)(c + 0xC) = cv;
            }
        }
        if (*(s16 *)(p + 0x20) >= 0xD)
        {
            if (func_8003DF74((u8 *)D_80082E80.unk_08, &D_80082E80, (s16 *)(p + 0xC), 0) != 0)
            {
                n = func_8003FC64(0x212);
                if (n != NULL)
                {
                    q = (u8 *)n + 0x20;
                    *(s16 *)(q + 0x2a) = 0xC;
                    if (*(s16 *)(p + 0x20) != 0xD)
                    {
                        *(s16 *)(q + 0x2a) = 1;
                    }
                    n->unk_10 = (u32)func_s65_800244F0;
                    func_8004491C(n, (u32)D_80045340);
                    r = (UnkSlot *)n->unk_0C;
                    r->unk_10 = 0x20;
                    r->unk_14 |= 0xC;
                    m = n->unk_08;
                    *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                    *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                    *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                    *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                    *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                    *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                    k2 = (0x10 - *(s16 *)(p + 0x20)) * 0x300 + 0xC00;
                    *((u8 *)r + 0xE) = 0xFF;
                    *((u8 *)r + 0xD) = 0xFF;
                    *((u8 *)r + 0xC) = 0xFF;
                    r->unk_1E = k2;
                    r->unk_1C = k2;
                    *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025348;
                    r->unk_08 = (u32)((u8 *)n + 0x92);
                    q[0x7a] = 0x40;
                    q[0x7b] = 0x40;
                }
                if ((*(u16 *)(p + 0x20) & 1) == 0)
                {
                    n = func_8003FC64(0x212);
                    if (n != NULL)
                    {
                        q = (u8 *)n + 0x20;
                        *(s16 *)(q + 0x2a) = 1;
                        n->unk_10 = (u32)func_s65_800244F0;
                        func_8004491C(n, (u32)D_80045340);
                        r = (UnkSlot *)n->unk_0C;
                        r->unk_10 = 0x20;
                        r->unk_06 = -4;
                        r->unk_14 |= 0xC;
                        m = n->unk_08;
                        *(s16 *)((u8 *)m + 0x2) = *(u16 *)(p + 0xC);
                        *(s16 *)((u8 *)m + 0x6) = *(u16 *)(p + 0xE);
                        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(p + 0x10);
                        *(s16 *)((u8 *)m + 0x2) += D_80083780p.unk_02;
                        *(s16 *)((u8 *)m + 0x6) += D_80083780p.unk_06;
                        *(s16 *)((u8 *)m + 0xA) += D_80083780p.unk_0A;
                        r->unk_1E = 0xC00;
                        r->unk_1C = 0xC00;
                        *((u8 *)r + 0xE) = 0x80;
                        *((u8 *)r + 0xD) = 0x80;
                        *((u8 *)r + 0xC) = 0x80;
                        *(UnkDngS58Name12 *)((u8 *)n + 0x92) = *(UnkDngS58Name12 *)D_80025360;
                        r->unk_08 = (u32)((u8 *)n + 0x92);
                    }
                }
            }
        }
        e = *(u8 **)(D_800814A8 + 0x60);
        if (e != NULL)
        {
            *(u32 *)(e + 0x1C) |= 0x10000000;
            c = *(u8 **)(e - 0x14);
            *(u32 *)(c + 0xC) = ((g->unk_04 & 1) != 0) ? 0x80FF80 : 0;
        }
        if ((D_80082E94 & 0x8000) == 0)
        {
            *(s16 *)(p + 0x20) = *(u16 *)(p + 0x20) - 1;
            if (*(s16 *)(p + 0x20) < 0)
            {
                *(s16 *)(p + 0xA) = 4;
            }
        }
        else
        {
            *(s16 *)(p + 0xA) = 4;
        }
        break;
    case 4:
        if (D_80025384 == 0)
        {
            e = *(u8 **)(D_800814A8 + 0x60);
            if (e != NULL)
            {
                *(u32 *)(e + 0x1C) &= 0xEFFFFFFF;
                c = *(u8 **)(e - 0x14);
                *(u32 *)(c + 0xC) = 0x808080;
            }
            h = &D_80083460;
            *(u32 *)((u8 *)h + 0xC) = 0;
            D_80082E86 = 0;
            *(s16 *)((u8 *)h + 0xA) = *(u16 *)((u8 *)h + 0xA) - 1;
            c = *(u8 **)(D_800814A8 - 0x14);
            *(volatile u16 *)(D_800814A8 + 0x98);
            *(u32 *)(c + 0xC) = 0x808080;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        else
        {
            D_80025384 = 0;
        }
        break;
    }
    if (*(s16 *)(p + 0xA) >= 2)
    {
        if (*(s16 *)(p + 0x2A) >= 0xC)
        {
            if ((*(u16 *)(p + 0x20) & 1) == 0)
            {
                D_8002536C[0x10] = 0;
                D_8002536C[0x11] = 0;
                D_8002536C[0x12] = 0;
                D_8002536C[0x14] = 0xFF;
                D_8002536C[0x15] = 0xFF;
                D_8002536C[0x16] = 0xFF;
            }
            else
            {
                D_8002536C[0x10] = 0x60;
                D_8002536C[0x11] = 0x60;
                D_8002536C[0x12] = 0x60;
                D_8002536C[0x14] = 0x20;
                D_8002536C[0x15] = 0x20;
                D_8002536C[0x16] = 0x20;
            }
            arr[0] = 0x1400380;
            arr[1] = 0x400040;
            func_800B835C(D_8002536C, arr, 1, 0);
            if (*(s16 *)(p + 0x2A) >= 0xF)
            {
                if ((*(u16 *)(p + 0x20) & 1) == 0)
                {
                    D_8002536C[0x10] = 0;
                    D_8002536C[0x11] = 0;
                    D_8002536C[0x12] = 0;
                    D_8002536C[0x14] = 0x50;
                    D_8002536C[0x15] = 0x50;
                    D_8002536C[0x16] = 0x50;
                }
                else
                {
                    D_8002536C[0x10] = 0x50;
                    D_8002536C[0x11] = 0x50;
                    D_8002536C[0x12] = 0x50;
                    D_8002536C[0x14] = 0;
                    D_8002536C[0x15] = 0;
                    D_8002536C[0x16] = 0;
                }
                arr[0] = 0x1800380;
                arr[1] = 0x400040;
                func_800B835C(D_8002536C, arr, 1, 0);
            }
        }
    }
}
