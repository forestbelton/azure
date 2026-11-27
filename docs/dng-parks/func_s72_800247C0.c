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
   agent-h312, 2026-11-26.  STILL 202 / 2, BODY UNCHANGED.  **h302's "ONLY
   AXIS LEFT" IS NOW A PROOF WITH THREE BRANCHES, ALL THREE BLOCKED FOR ONE
   STRUCTURAL REASON -- AND THE CONJUNCTION IS NO LONGER UNSATISFIABLE: CELL
   E4 REACHES THE RIGHT REGISTER *AND* THE RIGHT POSITION AT 202 / 4.**
   Read this before h302's section.  Every h302 and h300 MEASUREMENT stands;
   what I retract is the claim that the register half is unreachable at A1's
   placement, and I sharpen h302's counting argument into something that also
   covers the sched1/sched2 gap it left open.

   (0) WHAT THE RESIDUE ACTUALLY IS, read off `aligndiff -v' rather than the
   partition.  There are TWO load-delay slots in that window, not one:

       87  lw   $s1, 0xC($s2)      <- 89 uses $s1, so 88 is a delay slot
       95  lhu  $a3, 0x18($sp)     <- 97 uses $a3, so 96 is a delay slot

   and there is exactly ONE insn that can fill either -- the base load.  The
   target fills 96 and nops 88; this body fills 88 and nops 96.  **That is
   why both spellings are 202 words:** one nop is needed either way, so the
   word count can never discriminate between them and h300's/h302's "201 vs
   202" framing is about a *different* insn (`li a0,3'), not this one.

   (1) THE PROOF THAT THE BASE CANNOT BE A LOCAL QUANTITY IN THE TARGET.
   h302 argued from the target listing that only TWO values are live at words
   96-98, so no liveness conflict can exclude `$v1'.  That argument has a hole
   -- local-alloc reads the *sched1* order and sched2 reorders afterwards, so
   the final listing need not show what local-alloc saw.  **The hole closes:**
   `anti_dependence' (sched.c) has two escape clauses and both require
   `! MEM_IN_STRUCT_P (m) && ! rtx_addr_varies_p (m)'; at sched2 every address
   in this block is a hard register, so `rtx_addr_varies_p' is 1 and no escape
   fires (h302's point 7, now applied at sched2 as well as sched1).  **Hence
   the relative order of every MEMORY operation in this block is identical in
   sched1's output and in the final words.**  The base load, the `lhu
   0x14($s1)' and the `sh 0x14($s1)' are all memory operations, so the target's
   89 / 93 / 96 order IS the order local-alloc saw, and `$v1' is provably free
   over [96,98) in local-alloc's own view.  `find_free_reg' builds `used' only
   from `fixed_reg_set' plus `regs_live_at[born..dead)' (local-alloc.c), so the
   ascending scan must hand that quantity `$v1'.  **The target's base is not a
   local quantity allocated by the scan.**

   (2) THE SUGGESTION BRANCH IS DEAD, with the line.  `qty_phys_sugg' is set
   in `combine_regs' ONLY in the arm guarded by `if (ureg <
   FIRST_PSEUDO_REGISTER)' -- i.e. the *used* operand must be a HARD register
   and the *set* operand the pseudo.  So a suggestion needs an insn whose
   `recog_operand[0]' is the base and some other operand is hard `$a0'.  No
   legal spelling of this body creates one (h302's half of this is right; this
   is the other half, the hard-register requirement).

   (3) THE GLOBAL-PREFERENCE BRANCH IS DEAD TWICE OVER, and this is the new
   part.  Three mechanisms, all in global.c:
     * `set_preference' (:1545) is called from `mark_reg_store' for EVERY
       register set, with `src = SET_SRC', and it unwraps ONE level
       (`if (GET_RTX_FORMAT (GET_CODE (src))[0] == 'e') src = XEXP (src, 0)').
       It seeds a preference when, after that unwrap, one side is a hard
       register OR a pseudo that LOCAL-ALLOC renumbered (`reg_renumber >= 0').
       In this body it seeds `$a0' on `n' (from `(set (reg 4 a0) (reg n))',
       func_8004491C's first argument) and on `s' (func_8003DB94's).
     * `expand_preferences' (:783) merges `hard_reg_preferences' BOTH WAYS --
       not only for copies -- across any insn whose `single_set' dest is an
       allocno and which carries a REG_DEAD note for another allocno,
       PROVIDED `! CONFLICTP' both ways.
     * `prune_preferences' (:836) then strips the WHOLE of
       `call_used_reg_set' from any allocno with `allocno_calls_crossed != 0'.
   The order is expand (:523) -> qsort (:546) -> prune (:548) -> find_reg
   (:564), so an inheritor that crosses no call KEEPS what a call-crossing
   donor loses.  **`dump_conflicts' prints `hard_reg_preferences' AFTER
   pruning, which is exactly why `.greg' shows no `;; preferences:' line for
   `n' or `s' even though both are seeded with `$a0'.**  So the donors exist
   and h302's "there is no preference anywhere" is a dump artefact, not a fact.
   BUT the inheritance cannot land:
     (a) the base's SET is `(set 89 (mem (plus (reg n) 8)))' -- `n' does not
         die there, and the one-level unwrap reaches `(plus ...)', not a REG;
     (b) the base's only USE is the address inside `(set (mem (plus 89 2))
         ...)', whose dest is a MEM, so `mark_reg_store' is never called for it
         and the insn is invisible to BOTH `set_preference' and
         `expand_preferences';
     (c) `n' and `s' are both LIVE at words 96-98, so `! CONFLICTP' fails even
         if (a) were arranged;
     (d) for the other direction, `regs_someone_prefers[base]' is the union of
         `hard_reg_full_preferences' over LOWER-priority CONFLICTING allocnos
         -- and **every allocno live at words 96-98 (`n', `s', `v', `q', `dx',
         `dy', `dz') crosses a call**, so prune has already emptied all of them
         of `$v1' and `$a0' alike.
   **So the base participates in no preference merge in either direction, and
   the one structural reason is that everything alive beside it crosses a
   call.**  That is what a source change has to break: either give the base an
   insn in which it DIES INTO A REG DESTINATION, or put a NON-call-crossing
   allocno live across words 96-98.

   (4) CELL E4 DOES THE SECOND OF THOSE, AND IT IS A NEW BRANCH AT 202 / 4.
   This is h300's rejected `0x14 |= 0xC' SPLIT -- which h300 priced at 4 rows
   in the PARK placement and set aside -- PAIRED WITH A1's placement, which
   h300 and h302 never tried together:

       u16 f14;                                  // new local
       ...
       s = (u8 *)n->unk_0C;
       f14 = *(u16 *)(s + 0x14) | 0xC;           // read+or EARLY
       *(s16 *)(s + 0x10) = 0x20;
       b1 = (u8 *)n->unk_08;                     // A1: after the 0x10 store
       *(s16 *)(b1 + 0x2) = *(u16 *)((u8 *)v + 0x2) + dx;
       *(u16 *)(s + 0x14) = f14;                 // store AFTER the +0x2 store

   | cell                                               |  w  | rows |
   | PARK (b1 before both $s1 stores, no split)         | 202 |   2  |
   | A1   (b1 after both $s1 stores, no split)          | 201 |  10  |
   | E4   (A1 + the 0x14 split, store after +0x2)       | 202 |   4  |
   | E5   (A1 + the 0x14 split, store BEFORE +0x2)      | 201 |  12  |

   WHICH WORDS MOVED, FOR E4, AND WITH WHAT:
     word 88  nop                       RESTORED (the base load no longer fills it)
     word 96  `lw $a0, 0x8($s2)'        the target's word, IN $a0 AND AT 96
     word 99  `addiu $a0, $zero, 0x3'   present, as the target has it
     words 92/93 `ori'/`sh 0x14($s1)'   MOVED OUT, to 96/99 -- the whole residue
   i.e. E4 closes BOTH of the park's rows and both of h302's halves at once.
   `f14' is live from the `lhu' to its store, which spans the base load's
   birth, so `regs_live_at' holds `$v1' over the base's range and the ascending
   scan falls through to `$a0'; and with the base in `$a0', `li a0,3' has the
   output dependence h295 described and lands at 99.  **The conjunction h302
   called unsatisfiable is satisfiable; what is left is a two-insn position
   fault, not a register fault.**

   (5) AND THE E4 FAMILY'S FLOOR IS PROVED, so do not sweep its placements.
   `f14' dies at its own store, so `f14' can only be live at the base load if
   the `sh 0x14($s1)' FOLLOWS the base load.  Both are memory operations, so by
   (1) that order is preserved into the final words -- the `sh' can therefore
   NEVER sit at word 93 in any member of this family.  E5 is the measurement of
   the other horn: moving the store before the +0x2 store does put the `sh' at
   93, and the base immediately falls back to `$v1' with `li a0,3' hoisting
   again (201 / 12).  **It is a strict either/or, and 202 / 4 is the family's
   best.**  Any further progress needs a DIFFERENT value held live across words
   96-98 -- one whose last use is NOT a memory operation, so that sched2 is
   free to lift the `ori'/`sh' pair back to 92/93.  I could not find one in
   this body: the only candidates are the three `v->unk_0X' reads and the
   +0x6/+0xA base reads, and hoisting any of them moves words 100-105, which
   already match.

   WHAT MY SWEEP HELD CONSTANT.  I varied only (i) where the base's local is
   assigned, (ii) whether the `0x14' read/modify/write is split into a named
   `u16 f14', and (iii) where that split's STORE goes.  I did NOT vary: the
   three velocity stores, the colour block, the two 0x1000 stores, the
   prologue, the tail, the +0x6/+0xA inline re-reads, the declaration order of
   `b1' or `f14', or the widths.  I did NOT re-run h302's barrier sweep, the
   struct-flag spelling sweep, `shorten_lifetimes', or cells C8/D2.

   GATE, agent-h312, 2026-11-26: `cfuncs' reports 21 DEFINITIONS and 1 stub
   (func_s72_800251F4, the unit's other park) in the spliced copy, and
   func_s72_800247C0 IS in the named set.  `ovlverify' over all 21 names
   written literally on the command line -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800247C0 at 2 (masked).  The same 20 names
   on committed `csrc/ovl_dng_s72.c' are 20 rows all `0 differing', so the
   CHANGED-ROW SET IS EMPTY apart from the body under test.  No prototype,
   arity, alias, `const' or width was touched, and no shared struct field.
   relocheck NOT RUN (it needs a build, and I must not run `make').
   `parkcheck.py --splice' NOT RUN at the time of writing; see the hand-back.

   ===================================================================
   agent-h302, 2026-11-26.  STILL 202 / 2, BODY UNCHANGED.  **h300's PASS IS
   RETRACTED -- IT IS LOCAL-ALLOC, NOT GLOBAL-ALLOC -- AND THE RESIDUE IS A
   CONJUNCTION WHOSE TWO HALVES ARE NOW BOTH PRICED.**  Read this before
   h300's section; it replaces h300's "THE PASS, NOW ESTABLISHED" and its
   "WHY $v1 AND NOT $a0" paragraph, and leaves every h300 MEASUREMENT standing.

   (1) RETRACTED: "assigned by GLOBAL-ALLOC, `find_reg' in global.c".  The
   inference was "in `.lreg' the three base pseudos are STILL PSEUDOS, in
   `.greg' all three read `(reg:SI 3 v1)'".  **THAT TEST CANNOT DISTINGUISH
   THE TWO ALLOCATORS.**  `local_alloc' only fills `reg_renumber'; the RTL is
   rewritten by `reload', which toplev.c:3617 runs INSIDE `global_alloc'.  So
   EVERY locally-allocated pseudo is "still a pseudo in .lreg and a hard
   register in .greg".  The test that does discriminate is already in the
   dumps:
     * `.lreg' carries `dump_local_alloc' (local-alloc.c:2450), i.e. its own
       `;; Register N in M.' lines -- LOCAL-ALLOC'S RESULT, printed in `.lreg';
     * `.greg' opens with `;; 17 regs to allocate: ...' -- GLOBAL-ALLOC'S
       allocno list.
   For this body the base pseudo is listed in the FIRST and absent from the
   SECOND.  Local-alloc.

   (2) RETRACTED: the base pseudos are NOT 148 / 151 / 154.  **THE BASE OF THE
   FIRST VECTOR STORE IS PSEUDO 89.**  Proof: 148, 151 and 154 are `->3' in
   `.lreg' in the park body AND in every cell below, so they cannot be the
   value whose register moves; 89 is `89->4' ($a0) in the park body and
   `89->3' ($v1) in the cell that moves it, and nothing else differs.
   (148/151/154 are three other $v1 values.)

   (3) THE TWO HALVES, BOTH MEASURED.  **A1 -- the one placement h300's table
   does not have: `b1 = (u8 *)n->unk_08;' as its own statement AFTER BOTH
   `$s1' STORES** (h300 priced "before" and "between", never "after"):

       | cell                                                  |  w  | rows |
       | PARK (b1 before the two $s1 stores)                   | 202 |   2  |
       | A1  (b1 AFTER both $s1 stores)                        | 201 |  10  |
       |      -- 7 independent + 3 branch displacements        |     |      |
       | C8  (the base through the TAIL's `w', ranges merged)  | 202 |  14  |
       | D2  (A1 + a SECOND set of b1 for the +0x6 store)      | 201 |  10  |
       |      -- byte-identical to A1                          |     |      |

   A1 puts the base load on **word 96, THE TARGET'S OWN INDEX**, and closes
   both of the park's rows -- but in `$v1', and then `li a0,3' has no output
   dependence left, fills the `lhu 0x14($s1)' load-delay slot at word 90, and
   the target's `nop' at 88 disappears: 201 words.  So:

       the POSITION half  = the statement after both stores (A1)
       the REGISTER half  = the statement before them       (PARK)

   and no single placement gives both.  h300's and h295's mechanism is
   confirmed a third time from the other side: with the base in `$v1', `li
   a0,3' IS free and does hoist.

   (4) WHY A1 CANNOT REACH $a0, read off the dumps rather than argued.
   In A1's `.sched' (sched1's output, which is what local-alloc reads) the
   block runs
       212 lw 86=0xC(83) | 220 lhu 147=0x14(86) | 215 li 146=32 |
       217 sh 0x10(86)   | 221 ior 148=147|0xC  | 223 sh 0x14(86)=148 |
       229 lhu 149=0x2(81) | **226 lw 89=0x8(83)** | 231 addu 150=149+90 |
       233 sh 0x2(89)=150
   and insn 226's LOG_LINKS are `(insn_list 217 (insn_list 223 ...))' -- it
   depends on BOTH `$s1' stores, so sched1 cannot lift it and pseudo 89 is
   born AFTER the ori value (quantity {147,148}, `$v1') has died in insn 223.
   Over 89's whole range [226,233] the ONLY other quantity is {149,150} --
   tied by `combine_regs' because 149 dies in the `addu' -- and it holds
   `$v0'.  `find_free_reg's scan is plain ascending (no `REG_ALLOC_ORDER'), so
   `$v0' is excluded and `$v1' is taken.
   **AND THERE IS NO SUGGESTION ROUTE.**  `qty_phys_sugg' /
   `qty_phys_copy_sugg' are only set by `combine_regs', which block_alloc
   offers only operands of an insn whose `recog_operand[0]' is a REG or
   SUBREG (local-alloc.c:1392).  Pseudo 89's only use is the ADDRESS inside
   insn 233, whose operand 0 is a MEM -- so 89's quantity is never offered to
   `combine_regs' at all and can never carry a suggestion.

   (5) THE SHARP STATEMENT OF WHAT IS LEFT, and it is a counting argument.
   `$a0' on the base needs BOTH `$v0' and `$v1' excluded over its range, i.e.
   THREE values live at once at words 96-98.  **The target's own listing shows
   TWO**: `$v0' = the `0x2($s4)' sum, `$a0' = the base ($a3 at 95 is reload's
   `dx' reload, created after local-alloc; `$s1'/`$s2'/`$s4' are callee-saved
   globals).  So the exclusion CANNOT come from a live value, in either
   allocator.  What is left is a hard-register PREFERENCE -- and
   **`.greg' prints NO `;; preferences:' LINE FOR ANY ALLOCNO IN THIS
   FUNCTION**, so there is no preference anywhere to prune, inherit or
   exclude with.  Creating one is the only axis left, and it is the one
   `docs/matching-levers.md' heading "A `$a0' PREFERENCE ON A GLOBAL ALLOCNO
   IS SEEDED BY *local-alloc*" describes: a copy `(set (reg A) (reg B))' where
   one side already has a hard number from `reg_renumber'.  This body has no
   such copy in that block.

   (6) THE GLOBAL-ALLOCNO ROUTE IS MEASURED AND NEGATIVE, so h300's named
   next step (`prune_preferences' / `hard_reg_full_preferences') is spent.
   Cell D2 gives b1 a second set, so `local_alloc's `reg_n_deaths[i] == 1'
   gate (local-alloc.c:472) rejects it and **it becomes a global allocno** --
   confirmed: `.greg' reads `;; 18 regs to allocate: 89 86 ...' and 89 is
   absent from `.lreg'.  Its dump line is
       ;; 89 conflicts: 80 81 83 85 89 90 91 92 93 143 162 178  2 16 29
   -- hard conflicts `$v0', `$s0', `$sp' only; `$v1' and `$a0' are both FREE,
   `regs_someone_prefers' is empty (no preferences exist), so `find_reg's
   ascending scan takes 3 = `$v1' and the stream is BYTE-IDENTICAL to A1.
   **Globalness alone does not move this register.**

   (7) TWO PASSES CLEARED AS AXES, both by reading the dump rather than
   guessing.
     * `shorten_lifetimes' (toplev.c:3568) is a Cygnus-local pass that runs
       BETWEEN sched1 and local-alloc and is dumped as `.shorten'.  Nobody in
       this project had established it.  **It does not reorder this block**:
       `.shorten's insn sequence is identical to `.sched's.
     * `anti_dependence' (sched.c) has two escape clauses and BOTH require one
       side to be `! MEM_IN_STRUCT_P (m) && ! rtx_addr_varies_p (m)'.  Every
       store in this block has a PSEUDO base, so `rtx_addr_varies_p' is 1 and
       no escape can fire.  Hence **the relative order of every memory
       operation in the block is fixed by the source chain**, which is why the
       position half is reachable ONLY by A1's placement and why the base load
       can never be both above the stores and emitted below them.

   WHAT MY SWEEP HELD CONSTANT.  I varied only WHERE the base's local is
   assigned (after both stores), WHICH local carries it (`b1', the tail's
   `w'), and HOW MANY SETS it has (one, two).  I did NOT vary: the `0x14 |=
   0xC' split (h300 priced it at 4), the three velocity stores, the colour
   block, the two 0x1000 stores, the prologue or the tail.

   GATE, agent-h302, 2026-11-26: `ovlverify' over all 21 bodies this unit
   defines with the park spliced, named explicitly, with the body asserted
   present in the named set and names == rows -- 21 names, 21 rows, 20 at
   `0 differing' and only func_s72_800247C0 at 2 (masked).  The same 20 names
   on committed `csrc/ovl_dng_s72.c' are also 20 rows all `0 differing', so
   the CHANGED-ROW SET IS EMPTY apart from the body under test.  relocheck
   NOT RUN (it needs a build, and I must not run `make').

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
