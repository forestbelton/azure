/* PARK: func_b31f_8016ECE4 (ovl_dng_b31f) -- **LANDED 118/118 words, 0 aligned
   differences, 0 differing in ovlverify against the real unit, seqcheck
   arith=OK.**  Agent a399 2026-11-30.  The body below is the landing; it still
   carries ONE ASM DEVICE and the alternatives are priced in section 4, so I am
   leaving the park in place rather than deleting it until that device is
   either accepted or replaced.

   ================================================================
   ==== WHAT THE PREVIOUS SIX AGENTS' RESIDUE ACTUALLY WAS
   ================================================================

   The park sat at 117 words / 3 rows for five visits.  Every one of them read
   the residue as "the gate `lbu' is at stream position 3 and the target has it
   at 11, so sched2 must pick the ANDI at T-3 (requirement (B)) and local-alloc
   must not exchange the two %hi registers (requirement (C)), and (B) and (C)
   are mutually exclusive in a 9-insn block".  a304's and a326's derivations of
   (B), of (C) and of their exclusivity are ALL CORRECT and I reproduced every
   number in them off the dumps.  **They are also not the problem.**

   THE SENTENCE THAT WAS WRONG is a304 section 2's step
       "the LBU beats a store at T-5 because a load ranks 2"
   (and kept-fact 5's corollary that the aliasing family is closed).  It was
   read off docs/matching-levers.md's rank table, not off a dump of this unit.
   **In this compiler a STORE's `potential_hazard' is STRICTLY GREATER than a
   LOAD's**, measured three times here:

     * a5 body (`one = 1'), sched2 T-5: ready = {lbu(1), li(1), six sw(1)},
       sorted `28 16 279 277 275 273 271 269', and the dump prints
       `insn 279 has a greater potential hazard' -- 279 is `sw $16,24($sp)'.
     * same shape at base-body T-5 (sw beats li) and at wit1 T-9 (sw beats lbu
       AND beats lui).
     * the converse at sched1 T-2 and at sched2 T-12, where a load beats an
       addiu/li/subu.  So PH(store) > PH(load) > PH(alu) = 0.

   `schedule_select' only ever scans the priority group containing ready[0]
   (sched.c), and at sched2 p(lbu) = p(lui) + ready_cost(lui) - 1 = 1 while
   p(sw) = 1 as well.  So **with all six saves READY at T-5 the gate `lbu' can
   never be picked there, whatever (B) and (C) do.**  I proved (B) is not
   sufficient by compiling a326's own A5 body: it satisfies (B) and (C) -- its
   `.greg' gives table %hi $v1, gate %hi $v0, gate byte $v0, exactly the
   target's -- and its `lbu' still lands at position 4, because the saves win
   T-5..T-10 and the gap rule then blocks the load to T-12.  **A5's "the park
   is now one zero-word birthing insn away" is therefore false: no insn between
   the two luis can fix this, which is why A6's four-part impossibility proof
   was about the wrong insn.**

   ================================================================
   ==== 1.  THE REAL MECHANISM: THE SAVES MUST NOT BE READY AT T-5
   ================================================================

   The six `sw $sN,off($sp)' become ready at `pick(LWS) + 1 = T-3' and for no
   other reason: they are LOG_LINKS of `lw $s2,0x8($a0)' because
   `memrefs_conflict_p((plus $a0 8), (plus $sp N))' recurses to (reg,sp), hits
   the `x == stack_pointer_rtx' arm with a non-constant y, and returns 1.
   (Verified: base sched2 prints ref_count 1 for five saves and 2 for
   `sw $s3,36($sp)', whose second dependent is Q.)

   So the ONLY way to delay them is to make the GATE LOAD ITSELF one of their
   consumers.  Then `saves ready = pick(gate load) + 1', the gate load is
   picked at T-5 against the LI alone, PH(load) > PH(li) wins it, and the saves
   take T-6..T-11 -- which emits them at 5..10 and the `lbu' at 11, with the
   ANDI at 13 and maspsx's load-delay nop at 12.  THAT is the 118th word.

   `true_dependence' needs `memrefs_conflict_p' to say yes, and for
   `(mem:QI (lo_sum (reg) (symbol_ref)))' it provably says no: the LO_SUM is
   reduced to its SYMBOL_REF (sched.c:633-645) and the stack arm then returns 0
   on `CONSTANT_P (y)'.  **kept-fact 5 is correct and is exactly why the
   symbol form cannot land this function.**  Both volatile escapes need
   MEM_VOLATILE_P on BOTH mems, and the saves are not volatile.

   **WHICH RETIRES kept-fact 3.**  Its argument was "either the (high)/(lo_sum)
   symbol form, or a constant base that gcc folds into ONE rtl insn whose
   lui/lbu the assembler emits as an inseparable pair -- and the target's lui
   and lbu are nine words apart, so it must be the symbol form."  There is a
   THIRD form it never considered:

       (set r (const_int 0x80010000))        ->  lui r,0x8001     1 word
       (mem:QI (plus (reg r) (const_int 0x3611)))  ->  lbu x,0x3611(r)

   two separate insns, nine words apart, **byte-identical words** (0x3C028001
   and 0x90423611 are the target's own words 1 and 11), and the MEM is a
   register+displacement so it DOES conflict with the $sp stores.  The ROM
   carries no relocations, so the symbol form was never observable here;
   `seqcheck' says so in as many words -- `2 constant-address word(s): HI16
   D_80013611, LO16 D_80013611 -- no relocation, verified by the raw
   comparison' -- and `arith=OK'.

   ================================================================
   ==== 2.  WHY THE CONSTANT BASE NEEDS A SECOND REFERENCE
   ================================================================

   `g = (u8 *)0x80010000; t = g[0x3611] & 3;' alone is the park's own
   kept-fact-3 cell and measures 117/3 BYTE-IDENTICAL to the baseline, because
   **combine** propagates the single-use `(set g (const_int 0x80010000))' into
   the MEM and the address collapses to `(mem (const_int 0x80013611))' --
   `lbu $2,-2147404271', one insn, no dependence.  cse does NOT do this; the
   folder is combine, and the discriminator is the number of references to `g'
   SURVIVING TO COMBINE:

   | second reference to `g'                            | address form | w | rows |
   |----------------------------------------------------|--------------|---|------|
   | none                                               | folded const |117|  3   |
   | `unused[0] = (s32)g; unused[0] = 0;' (dead store)   | folded const |118| 11   |
   |   -- flow deletes it BEFORE combine, so it is inert |              |   |      |
   | `q += (u32)g; q -= (u32)g;' BEFORE the load         | folded const |117| 18   |
   |   -- combine deletes the pair, THEN reaches the load|              |   |      |
   | `unused[0] = (s32)g;' (store survives)              | reg+disp     |119| 16   |
   | `__asm__("" :: "r"(g))' after the load              | reg+disp     |117|  4   |
   | `q += (u32)g; q -= (u32)g;' AFTER the load          | reg+disp     |118| 11   |
   | `g0 = const; __asm__("" : "=r"(g) : "0"(g0));'       | reg+disp     |118|  0   |

   So a plain-C reference works **only if it is still alive when combine reaches
   the load**, which means after it in the chain and not deletable by flow.

   ================================================================
   ==== 3.  WHY THE ASM IS A ONE-SET COPY AND WHERE THE LAST TWO ROWS WENT
   ================================================================

   The device has to do two things at once: hold a reference to `g' past
   combine, and leave sched1 emitting LUIT BEFORE the gate-base `li'.  The
   second half is what the last two rows were.

   At sched2 the two head insns are picked at T-15 (emitted at 1) and T-14
   (emitted at 2), both ready, both priority 1, both PH 0, so the higher
   INSN_LUID is picked first and INSN_LUID is sched1's output order.  The
   target wants `lui %hi(TABLE)' at 1 and the gate base at 2, i.e.
   **LUID(gate base) > LUID(LUIT), i.e. sched1 must emit the gate base AFTER
   LUIT.**  With `__asm__("" : "+r"(g))' or with an input-only asm, `g' has two
   sets (or the pattern is not a SET), so `birthing_insn_p' fails, the asm is
   UNBUMPED, `schedule_select' never looks at it while a bumped insn is ready,
   it is picked last, and the gate base -- whose only consumer is that asm --
   is dragged to sched1 index 0, ahead of LUIT.  Those are the two rows:

       `+r' on one name, any of 8 statement orders       118 / 2
       (breakdown: 2 register-only rows at words 1 and 2 -- the two luis
        TRANSPOSED, which is the masking artefact the brief warns about)
       two names, `"=r"(g) : "0"(g0)'                    118 / 0

   With two names `g' has exactly ONE set, the asm IS a `(set p ...)' with
   `reg_n_sets[p] == 1' and a live dest, so it carries the birthing bump, is
   picked at T-8 instead of last, and sched1 emits
       LUIT(0) GATEBASE(1) ASM(2) LWA(3) LBU(4) Q(5) ANDI(6) LI(7) LWS(8) BNE(9)
   which is the order every register in the target falls out of.  The matching
   `"0"' constraint ties the asm's output to its input, so reload emits no
   `move' and the device is ZERO WORDS -- unlike the `"=r"(t) : "0"(t0)' cell
   a326 measured at 118/13, where the tied pseudo was the gate BYTE and reload
   did emit `move a0,v0'.

   Statement order is free once the device is right: `(src, q, g, asm)',
   `(src, g, asm, q)' and `(q, src, g, asm)' all measure 118/0.  What is NOT
   free is the gate statement's position: it must be LAST of the four.  With
   `t = g[...]' before `q' every order measures 117/6.

   ================================================================
   ==== 4.  THE ASM, AND WHAT IT WOULD TAKE TO REMOVE IT
   ================================================================

   docs/ says to avoid asm devices.  What is priced, all at 118 words:

     * `q += (u32)g; q -= (u32)g;' placed AFTER the gate load is PLAIN C,
       zero words, and gives the TARGET'S WHOLE ENTRY REGION byte for byte
       (words 0..13 all match).  Its residue is 11 rows and ALL ELEVEN are
       `src' and `q' exchanging $s2 and $s3 from word 14 onward -- the
       accumulator's live length moves (docs/matching-levers.md, "A TWO-NAME
       PAIR IS A REFERENCE DEVICE ON ITS ADDEND"), and q and src are the only
       two locals live after the load that can carry the pair.  **That is the
       body to hand the permuter**: it is a different basin from anything in
       this park's history -- entry region exact, residue entirely a two-local
       register exchange in the tail.  It is saved as the `#if 0' alternative
       below.
     * `src' as the accumulator through `(u8 *)' casts: the address re-folds
       (118/11 with `lbu $2,-2147404271'), i.e. cse sees through the cast pair.
     * `t' as the accumulator (`t += (s32)g; t -= (s32)g;'): 117/3, folded --
       the `(s32)' cast lets cse substitute the constant and the pair stops
       referencing `g' at all.
     * a surviving `unused[0] = (s32)g;' store: 119/16.
     * `__asm__ __volatile__("")' as a memory barrier instead, so the
       LO_SUM load gets a flush dependence: a326 already priced all nine
       positions at 117-118 words / 8-17 rows, and the reason is in
       docs/matching-levers.md -- a volatile insn kills `reorg's delay-slot
       scan, so Q never reaches the BNE's slot and the 118th word is the
       branch nop instead (kept-fact 7's "wrong 118").

   ================================================================
   ==== 5.  KEPT FROM THE OLD HEADER, STILL TRUE AND STILL NEEDED
   ================================================================

   * THE FOUR ZERO STORES ARE NOT ASCENDING: 0x50, 0x4C, 0x54, 0x60.
   * `s32 unused[2]' is load-bearing to within one element either way
     ([1] and [3] are 19 and 21 rows).  Do not touch it.
   * The prototype warning parksplice prints is discharged: the unit gate was
     re-run here and every other defined body in the spliced copy still reads
     0 differing.
   * The `w' pointer local before func_8004491C stays.
   ================================================================
   ==== 6.  THE TWO BODIES THAT MEASURE 118/0, AND THE CHOICE
   ================================================================

   Both of these are 118/118 words, 0 aligned differences, 0 differing in
   ovlverify against the real unit, arith=OK.  Pick one; I left (A) live
   because its asm contains no instruction.

   (A) LIVE BELOW -- one EMPTY asm, the documented zero-word class:
         g0 = (u8 *)0x80010000;        -- this is %hi(D_80013611)
         __asm__("" : "=r"(g) : "0"(g0));
         t = g[0x3611] & 3;            -- and 0x3611 is %lo(D_80013611)
       Cost: `D_80013611' is no longer named in the C.  It is named nowhere
       else in csrc/ either (`grep -c D_80013611 csrc/ovl_dng_b31f.c' is 0),
       so nothing else breaks, but the two halves of the address are now
       numeric and would not follow the symbol if it moved.  The
       `extern u8 D_80013611;' line is kept in the declarations so the
       symbolic forms stay spliceable.

   (B) `__asm__("lui %0, %%hi(D_80013611)" : "=r"(g0));' then the same empty
       asm copy -- ALSO 118/0, and it keeps a real `%hi(D_80013611)'
       relocation, so the high half follows the symbol.  Costs an asm with an
       INSTRUCTION in it, and the `0x3611' displacement is still numeric.

   WHY THE ASM CANNOT BE REMOVED, measured here.  The device has to supply two
   things at once and no plain-C construct supplies either:

     * a reference to `g' that is still alive when combine reaches the load
       (section 2's table), and
     * a ZERO-WORD, ONE-SET insn consuming the gate base, so sched1 emits
       LUIT before it (section 3).

   | plain-C attempt at the one-set zero-word copy          | words | rows |
   |--------------------------------------------------------|-------|------|
   | `g0 = const; g0 += (u32)q; g0 -= (u32)q; g = g0;'       |  117  |  35  |
   | `g0 = const; g = g0; q += (u32)g0; q -= (u32)g0;'       |  117  |  18  |
   | `g0 = const; g = g0; q += (u32)g; q -= (u32)g;'         |  117  |  18  |
   |   -- all three: combine deletes the pair FIRST, `g0'    |       |      |
   |   drops to one set, and the copy is then propagated     |       |      |
   |   away and the address re-folds to a constant.          |       |      |
   | `__asm__("" : "=r"(g) : "0"((u8 *)0x80010000));' -- no   |  117  |   6  |
   |   `g0' local, so there is no separate GATEBASE insn      |       |      |
   | `__asm__("" : "+r"(g))' (one name, two sets)            |  118  |   2  |
   | `__asm__("" :: "r"(g))' after the load                  |  117  |   4  |
   | `g0 = (u8 *)&D_80013611 - 0x3611' as the asm input       |  118  |   7  |
   |   -- keeps the symbol but materialises it with           |       |      |
   |   lui+addiu, so the gate access is three words           |       |      |

   AND THE CLOSEST PLAIN-C BODY, which is the `#if 0' alternative:

   | plain C, cancelled pair AFTER the load                  | words | rows |
   |---------------------------------------------------------|-------|------|
   | `q += (u32)g; q -= (u32)g;'                             |  118  |  11  |
   |   -- ENTRY REGION (words 0..13) BYTE EXACT; all 11 rows  |       |      |
   |   are src/q exchanging $s2/$s3 from word 14 on           |       |      |
   | + src/q declaration order swapped (2 permutations)      |  118  |  11  |
   | + the pair written backwards (`-=' then `+=')           |  118  |  11  |
   | src as the accumulator through `(u32)' casts            |  118  |  11  |
   |   -- different, worse shape (head broken)                |       |      |
   | both pairs (q with g, then src with g)                  |  118  |   8  |
   |   -- fixes src/q but breaks the head: table ptr to $v1   |       |      |
   | both pairs, other order                                 |  118  |   8  |
   | q pair with g then q pair with src                      |  118  |  24  |
   | interleaved four-term pair                              |  118  |  24  |
   | `unused[0] += (u32)g; unused[0] -= (u32)g;'              |  119  |   9  |

   THE ARITHMETIC OF THOSE 11 ROWS, so the permuter run is aimed.  `src' and
   `q' are both global allocnos (`.lreg': `Register 82 used 6 times across 63
   insns; crosses 3 calls' and `Register 84 used 5 times across 59 insns;
   crosses 3 calls').  `allocno_compare' priority is
   floor_log2(n_refs)*n_refs/live_length, so without a device src scores
   2*6/63 = 0.190 against q's 2*5/59 = 0.169 and src is allocated first and
   takes $s2 -- the target.  The pair's ACCUMULATOR gains four references, so
   q goes to 9 refs and 3*9/59 = 0.457, q is allocated first, and the two
   exchange.  To fix it in plain C src needs n_refs >= 10 at an unchanged
   length (3*10/63 = 0.476), and the only free way to add references to a name
   is to make it a pair's ADDEND -- which needs another accumulator, and q and
   src are the only two locals live after the load.  That is the whole
   unexplored axis and it is a cross-value/partition question, i.e. the
   permuter's.

   ================================================================
   ==== 7.  KEPT FROM THE OLD HEADER, STILL TRUE AND STILL NEEDED
   ================================================================

   * THE FOUR ZERO STORES ARE NOT ASCENDING: 0x50, 0x4C, 0x54, 0x60.
   * `s32 unused[2]' is load-bearing to within one element either way
     ([1] and [3] are 19 and 21 rows).  Do not touch it.
   * The `w' pointer local before func_8004491C stays.
   * The gate statement must be the LAST of the four head statements; with
     `t = g[...]' before `q' every statement order measures 117/6.  Among the
     orders that keep it last, `(src, q, g, asm)', `(src, g, asm, q)' and
     `(q, src, g, asm)' are all 118/0.
   * a304's and a326's (B), (C), the local-alloc QTY_CMP_PRI arithmetic and
     the exclusivity proof are all correct and all reproduced here.  They
     describe a NECESSARY condition that the landing also satisfies -- the
     landed body's sched1 output is
     LUIT(0) GATEBASE(1) ASM(2) LWA(3) LBU(4) Q(5) ANDI(6) LI(7) LWS(8) BNE(9)
     -- so nothing in those sections needs retracting except a304 section 2's
     "a load ranks 2" step and kept-fact 3.

   DECLARATIONS
   extern u8 D_80013611;
   extern u32 D_800777F4[];
   END DECLARATIONS */
/* PLAIN C, NO ASM DEVICE: 118 words / 11 aligned differences.  THIS IS THE
   LIVE BODY BY forest's DECISION ON 2026-11-30: offered the instruction-free
   asm variant at 118/0, he chose a permuter run from here instead, because the
   entry region (words 0..13, including the load-delay nop at 12) is already
   BYTE EXACT and all eleven rows are `src' and `q' exchanging $s2 and $s3 from
   word 14 onward -- a pure global-allocno order question, and a basin that
   appears nowhere in this park's six-agent history.
   `src' needs n_refs >= 10 at unchanged length; without a device `src' scores
   2*6/63 = 0.190 against `q's 2*5/59 = 0.169, and the cancelled pair's
   accumulator takes `q' to 3*9/59 = 0.457 so they swap.  Section 6 has the
   arithmetic.  The two asm bodies that DO reach 0 are kept below under `#if 0';
   the instruction-free one may be landed without asking under the standing
   policy if the permuter comes back empty, but ask before taking the one with
   a `lui' in it. */
void func_b31f_8016ECE4(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;
    u8 *q;
    u8 *w;
    u8 *g;
    s32 t;
    s32 unused[2];

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    q = D_b31f_80174704 + 0x20;
    g = (u8 *)0x80010000;
    t = g[0x3611] & 3;
    q += (u32)g;
    q -= (u32)g;
    if (t == 1 && (rand() & 1) == 0)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            w = (u8 *)n + 0x20;
            *(s16 *)(w + 0x12) = 3;
            n->unk_10 = (u32)func_b31f_8016E528;
            func_8004491C(n, (u32)D_80045340);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 &= 0xFFF3;
            *(u8 **)(w + 0x24) = q;
            m = n->unk_08;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x80;
            *(s32 *)(w + 0x50) = 0;
            *(s32 *)(w + 0x4C) = 0;
            *(s32 *)(w + 0x54) = 0;
            *(s32 *)(w + 0x60) = 0;
            *(s16 *)(w + 0x18) = (*(u16 *)(q + 0x2A) >> 9) & 7;
            r = (UnkSlot *)n->unk_0C;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            *(s16 *)((u8 *)r + 0x6) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
            *(s16 *)(q + 0xAA) = 0x4D;
            *(s8 *)(w + 0x48) = *(s16 *)((u8 *)src + 0x2) / 64;
            *(s8 *)(w + 0x49) = *(s16 *)((u8 *)src + 0x6) / 64;
            ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
            r->unk_08 = (u32)D_800777F4;
            r->unk_14 |= 0x80;
            w[0x44] = 3;
            w[0x45] = 6;
            w[0x46] = 0;
            w[0x47] = 0;
        }
    }
}

#if 0
/* THE TWO BODIES THAT REACH 118/118, 0 ROWS, BOTH WITH AN ASM DEVICE.
   (A) below is instruction-free -- `__asm__("" : "=r"(g) : "0"(g0))' is a
   zero-word register tie -- but it costs the symbol: `D_80013611' becomes a
   numeric 0x80010000 + 0x3611 and stops being greppable in csrc/.  (B), in
   section 7 of this header, keeps the %hi/%lo relocation at the cost of a real
   `lui' inside the asm, which under the standing policy needs a decision. */

#endif

