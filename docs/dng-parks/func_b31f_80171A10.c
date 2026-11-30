/* PARK: func_b31f_80171A10 (ovl_dng_b31f) -- 172 words / 172 words /
   2 ALIGNED DIFFERENCES.  Agent a335, 2026-11-30.  WORD-EXACT.
   Partition: 0 register-only, 0 immediate, 2 OPCODE, 0 position.  EVERY
   REGISTER IS RIGHT; the residue is TWO INSNS OF BLOCK 0 EXCHANGED.
   OWNS NO JUMP TABLE.  Re-measured on a real unit copy with aligndiff AND
   ovlverify (172/172, "2 differing (masked)"); seqcheck prints seq=FAIL on
   its DOCUMENTED benign class (length target 13 candidate 14 -- exactly the
   one intra-function `j', which target_seq does not synthesise) and
   arith=FAIL only because raw=16 = relocdump's 14 relocated words + these 2
   real rows.  Symbols checked by position: D_b31f_8016A894,
   func_b31f_801718E4 and func_b31f_80171704 sit on the same words as the
   listing, and `rand' is this unit's own declaration that every landed
   sibling already resolves to func_80069EF8.

   WAS 171 words / 40 rows (agent h186).  THREE CHANGES, in this order.

   1. THE SECOND PSEUDO FOR THE PARAMETER IS REACHABLE IN PLAIN C.  The old
      header's "I COULD NOT PRODUCE THAT SECOND PSEUDO FROM ANY PLAIN-C
      SPELLING ... do not re-sweep it" was wrong, and its own diagnosis is
      what makes it work.  `u32 f = b' plus a LATE DEAD STORE THAT READS `b':

          *(s16 *)(q + 0x14) = f;
          *(s16 *)(q + 0x32) = b;   <- dead, flow deletes it, ZERO words
          *(s16 *)(q + 0x32) = 7;

      make_regs_eqv (cse.c:838) promotes the copy's NEW register to
      qty_first_reg only when
      `uid_cuid[REGNO_LAST_UID(new)] > uid_cuid[REGNO_LAST_UID(firstr)]',
      STRICTLY.  reg_scan runs before cse, so the dead store's READ of `b'
      pushes REGNO_LAST_UID(b) PAST f's last use, the `>' fails, `b' stays
      canonical, and canon_reg can then only rewrite F's uses -- which sit in
      a LATER cse basic block, where the quantity table has been reset, so
      they are not rewritten at all.  Both pseudos survive; `b' is still live
      past the copy so they CONFLICT; the copy emits.  The old header's
      "reversing the roles loses it the other way" is true and is exactly why
      the fix is a reference on `b', not a different copy direction.
      flow deletes the dead store through `last_mem_set' (insn_dead_p), which
      matches only the IMMEDIATELY following store to the same address -- so
      it has to sit directly above `*(s16 *)(q + 0x32) = 7;'.
      171/40 -> 174/27.

   2. THE TWO TABLE ADDRESSES ARE TWO LOCALS, NOT ONE.  One `g' reused at
      both sites is set twice, so it is a GLOBAL allocno and takes $a2 at
      BOTH sites; the target uses $a0 at the first site and $a2 at the second,
      i.e. two block-local quantities.  Splitting into `g' and `g2' was
      174/27 -> 172/7 and removed the two load-delay `nop's the first site
      paid: with its own block-local pseudo the srl/andi/addu chain
      interleaves into the two mover copies' hazard slots, which is how the
      target fills them.  This is the word-count fix, not the alias.

   3. THE WHOLE REGISTER WALL IS ONE loop_depth WEIGHT.  `do { } while (0);'
      around the ENTIRE pre-branch group -- the step store, the three mover
      copies, the first table address, the two table adds, the unk_06 store
      and `q = ...' -- weights every reference inside by loop_depth 2
      (flow.c:2128) and fixes all five callee-saved registers at once:
        before  s0=n s1=p/q s2=&t s3=b  s4=e s5=f s6=c
        target  s0=n s1=p/q s2=b  s3=&t s4=e s5=f s6=c
      172/7 -> 172/2.
      IT IS THE WEIGHT, NOT THE BARRIER: `if (1)' round the same group, and
      round all 36 other ranges in 14..22, measures 7 at EVERY range.
      THE RANGE IS NOT FREE.  All 36 `do'-ranges in 14..22 measured:
        do 14..22   172 /  2   <- this body
        do 15..22   172 /  6   (registers right, schedule wrong)
        do 14..21   171 /  7     do 14..20   171 /  7
        do 15..21, 15..20, 16..21, 16..20   172 / 9
        do 18..20, 18..21, 18..22           174 / 9
        all the rest                        >= 171 / 10
      The arithmetic it solves, off `.lreg'/`.greg' of the 7-row body
      (global.c allocno_compare, floor_log2(refs)*refs/live_length*10000):
        86 n  16 refs / 79 -> 8101    80 p   5/48 -> 2083
        87 q   6 refs / 70 -> 1714    93 &t  2/24 ->  833
        81 b   3 refs / 54 ->  555    85 e   2/43 ->  465
        90 f   3 refs / 101->  297    82 c   3/234->  128
      with `;; 8 regs to allocate: 86 80 87 93 81 85 90 82' -- `&t' before
      `b', so `&t' takes the lower register.  The target needs
      pri(b) > pri(&t) > pri(e) > pri(f); `b' crossing floor_log2's 1->2 step
      delivers it.  No `preferences:' line is printed for any allocno here.

   DEAD ENDS MEASURED ON THIS BODY, ALL AT 172 WORDS UNLESS STATED
   (every one of these is a plausible next move -- do not re-measure):
   | spelling                                              | rows |
   | the park body above                                   |   2  |
   | `if (b) { f = b; } else { f = b; }' (devsweep's find)  |   5  |
   | `if (p) { f = b; } else { f = b; }' (same)             |   5  |
   | `do { } while (0)' over body lines 15..22              |   6  |
   | no device at all (change 1 + 2 only)                   |   7  |
   | `b++; b--;' after `f = b'                             |  11  |
   | `b += (u32)n; b -= (u32)n;' after `f = b'              |  11  |
   | same with addend `p', or at 3 other positions         |  12  |
   | `do { f = b; } while (0);'                      171 w |  20  |
   | arms round mov1 / mov2 / mov3 / the step store   <=171|  25+ |
   | arms round `t = *(...)'                         169 w |  31  |
   The 5-row cell is the instructive one: the duplicated arm gives `f' a
   SECOND SET, 3 refs -> 4, stepping f's floor_log2 and lifting it 297 -> 762
   past e's 444, so it trades the b/&t exchange for an e/f exchange.  Closing
   that needs pri(e) in (762, 833): at 2 refs e would need live_length 24-26,
   at 3 refs 36-39, against its actual 45 -- and e's range is pinned by the
   stream (`lw 0x60($sp)' and the `sll 16' test are both where the target has
   them).  That branch is CLOSED.  A two-name pair with `b' as ACCUMULATOR
   (`b += (u32)n; b -= (u32)n;', integer arithmetic, no UB) does raise b to 7
   refs but also SHORTENS its live length to 28, priority 5000, overshooting
   past `p' so `b' takes $s1.

   WHAT IS LEFT, DERIVED FROM THE SCHEDULER'S OWN TRACE (not modelled):
     ours    50 `addiu $s3, $sp, 0x10'   53 `addu $s5, $s2, $zero'  (slot)
     target  50 `addu $s5, $s2, $zero'   53 `addiu $s3, $sp, 0x10'  (slot)
   dbr fills the beqz slot from whichever insn sched1 leaves last before the
   branch, so this is ONE sched1 decision in block 0.  `sched.py --sched1'
   prints, for this body:

       ;; ready list at T-2: 23 (7f000001) 38 (7f000001) 35 (7f000001),
                             now 38 35 23

   23 = `addiu <&t>, $sp, 16', 35 = `n = <call result>', 38 = `f = b'.  All
   three carry adjust_priority's BIRTHING BUMP (0x7f000001; each dest is live
   and has reg_n_sets == 1), so rank_for_schedule's priority key ties.  Its
   class key also ties: both links into the beqz cost 1 (addsi3_internal and
   movsi_internal2 are `arith'/`move', result_ready_cost 1), so
   `insn_cost == 1' sends all three to class 3.  The sort therefore falls to
   `INSN_LUID(tmp) - INSN_LUID(tmp2)', which puts the HIGHEST LUID first =
   scheduled nearest the block end = EMITTED LAST.  The target needs
   23@T-2, 35@T-3, 38@T-4, i.e. ASCENDING LUID -- the exact reverse.

   SO THE TARGET'S ORDER NEEDS pri(23) > pri(35), OR LUID(23) > LUID(38).
   Both were chased and both are blocked on this body:

   * LUID(23) is low because insn 23 is NOT generated by the
     `g = &t.bb[...]' statement.  `.rtl' shows it as `(set (reg 93) (reg 77))'
     sitting between the `high' for D_b31f_8016A894 and the `movstrsi' --
     it is the BLOCK MOVE's destination-address pseudo.  cse then redirects
     the g statement's base to it (combine folds the movstrsi's MEM to
     `(plus fp 16)' directly, so reg 93's only surviving reader is the g
     statement).  Naming the base in a local assigned AFTER the call
     (`u8 *w = t.bb;', six placements incl. inside the do-while, and
     `&t.bb[0]') does NOT move it: cse equates `(plus fp 16)' with reg 93 --
     pseudos are not invalidated by a call -- and make_regs_eqv then keeps the
     SET at the block move's position.  `.sched1' of that body still prints
     `now 38 35 23'.  All six measure 2.
   * pri(35) needs reg_n_sets(n) >= 2.  Tried: `n++; n--;' at three
     positions (cse or combine removes it -- insn 35 is still 7f000001 in the
     dump), `n = n;', `n = (UnkNode *)(q - 0x20);' after `q = ...' (cse folds
     it back through q's recorded value), `n = (UnkNode *)((u8 *)n + 0x20);'
     / `- 0x20' as a pair (4 rows), and `f = f;'.  All 2 rows except where
     noted.  A second set with a DIFFERENT value is not available either:
     $s0 carries nothing before the call in the target, so any live earlier
     value for `n' would have to displace the symbol address out of $a2.

   The reachable shape, if someone wants to keep going, is: get the
   `(plus fp 16)' insn to sit between the call and `f = b' in the pre-sched
   chain AND unboost `f' (two sets).  Then T-2 sees {addiu(max),
   n=result(max)} and the addiu wins on LUID, T-3 takes n=result, T-4 takes
   f=b -- which is the target exactly.  That needs cse's merge of `w' with
   the block move's address pseudo defeated without spending a word, and I
   did not find a spelling that does it.

   ALSO MEASURED AND FLAT AT 2 ROWS (so these axes are closed on this body):
   all five mechanical sweeps (refsweep, devsweep, stmtsweep, widthsweep,
   partsweep) on BOTH this body and the `f = b'-first variant -- every one
   reports "base 2 rows" and finds nothing; `f = b' at six positions; the
   first `g' statement and `q = ...' at every safe position inside the
   do-while (90 cells); `p' and `q' merged into one variable (the ROM's
   $s1-holds-p-then-q cross-value merge -- it is free, 2 rows, and may well
   be what the original wrote); the unused fourth parameter `d' used as the
   alias instead of `f' (also 2 rows -- its dead incoming copy is deleted so
   it is still single-set); and `do { } while (0)' over every contiguous
   top-level range.

   A SECOND 2-ROW BODY WITH A DIFFERENT RESIDUE, worth keeping because the
   two faults are disjoint and a permuter may cross them: move `f = b;' to be
   the FIRST statement of the function (before `t = *(...)').  That fixes
   BOTH rows above -- `.sched1' then prints `now 38 26' at T-2 with the addiu
   winning T-3 and dbr taking it for the beqz slot -- and breaks the jal slot
   instead:
       +   47   move a1,s1                 (ours, before the jal)
       -        49 80171AD4   addu $a1, $s1, $zero   (target, jal slot)
   there, `f = b' is boosted and class-3 against the call while
   `addu $a1,$s1,$zero' is class 1, so sched1 lands `f = b' immediately
   before the jal and dbr takes IT for the delay slot (`lw $s4, 0x60($sp)'
   is ineligible -- it references memory, which the call sets).

   SHAPE FACTS FROM THE ORIGINAL PARK, ALL STILL CORRECT AND NOT TO BE
   DISTURBED: five parameters, the fourth never read; `s16 e'; the table
   local must be the byte struct UnkDngB31fName32 (lwl/lwr, alignment 1);
   offset 0 read with `*(s16 *)g' and offset 2 with `(s16) * (u16 *)(g + 2)'.

   DECLARATIONS
   extern const u8 D_b31f_8016A894[];
   s32 func_8004491C(UnkNode *, u32);
   END DECLARATIONS */
void func_b31f_80171A10(u8 *p, u32 b, s32 c, s32 d, s16 e)
{
    UnkDngB31fName32 t;
    UnkNode *n;
    u8 *q;
    u8 *g;
    u8 *g2;
    u32 f;

    t = *(UnkDngB31fName32 *)D_b31f_8016A894;
    n = func_8003FD64(0x211, p);
    f = b;
    if (n != NULL)
    {
        do
        {
            n->unk_10 = (u32)func_b31f_801718E4;
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)(*(u8 **)(p + 0x8) + 0x2);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)(*(u8 **)(p + 0x8) + 0x6);
            *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)(*(u8 **)(p + 0x8) + 0xA) - 0x14;
            g = &t.bb[((b >> 9) & 7) * 4];
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)n->unk_08 + 0x2) + *(s16 *)g * 16;
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)n->unk_08 + 0x6) + (s16) * (u16 *)(g + 2) * 16;
            ((UnkSlot *)n->unk_0C)->unk_06 = 6;
            q = (u8 *)n + 0x20;
        } while (0);
        if (e == 0)
        {
            n->unk_08->unk_0C = ((rand() & 0x7FFF) - 0x4000) << 7;
            n->unk_08->unk_10 = ((rand() & 0x7FFF) - 0x4000) << 7;
        }
        else
        {
            n->unk_08->unk_0C = ((rand() & 0x7FFF) - 0x4000) << 6;
            n->unk_08->unk_10 = ((rand() & 0x7FFF) - 0x4000) << 6;
        }
        n->unk_08->unk_14 = ((rand() & 0x7FFF) - 0x4000) << 5;
        g2 = &t.bb[((f >> 9) & 7) * 4];
        n->unk_08->unk_0C += *(s16 *)g2 * 0x160000;
        n->unk_08->unk_10 += (s16) * (u16 *)(g2 + 2) * 0x160000;
        *(s16 *)(q + 0x14) = f;
        *(s16 *)(q + 0x32) = b;
        *(s16 *)(q + 0x32) = 7;
        *(s16 *)(q + 0x34) = 7;
        func_8004491C(n, (u32)func_b31f_80171704);
        *(s32 *)q = c;
        *(s32 *)(q + 0x8) = c;
    }
}
