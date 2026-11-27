/* PARKED: func_b55_80170F84 -- ovl_dng_b55, 106 target words, 106 candidate
   words (SEE THE 2026-11-26 UPDATE -- the length is now RIGHT and the whole
   residue is ONE ADJACENT TRANSPOSITION, 2 aligned rows).

   HELD: those two rows are one adjacent store/ALU transposition, and that is a
   dead end. rank_for_schedule already ranks the ALU insn first; schedule_select
   overrides it, and for this pair the override is unconditional -- a store's
   potential_hazard is nonzero where a unitless insn's is 0; every "memory" unit
   has issue-delay 0, so actual_hazard never queues the store; and the two
   cannot be split into different priority groups, because both hang off the
   same lhu through a data edge of the same cost and neither edge can be moved.
   Ten in-unit spellings are 106/2 with a bit-identical residue.

   SCOPE: the measuring agent marked this a PROOF SKETCH -- it read insn_unit
   and blockage_range off mips.md, not off a dump of this unit's own
   potential_hazard values. It also recorded that dropping the first store gives
   105 words / 2 rows with the move at the target's OWN index, so the move's
   position is already right and only the store's is wrong.
   The figures in the body of this header are h?'s 105-word measurements and
   are kept because their table is what bracketed the answer.
   1 copy (dngfam.py: one-member family).
   No jump table and no rodata of its own -- the listing opens at `glabel'.

   WHAT IT IS. The banked room script's SPAWNER for this bank's 0x112 actor:
   allocate the node off D_80083498, publish it in D_80174710, install
   func_b55_8017112C as the node's +0x10 driver, stamp the kind byte 0x37,
   hand it to func_8004491C/D_80045340, seed the mover's +0xA heading from
   the fourth parameter and the slot's +0x24/+0x25 cell from the second and
   third, point the slot's +0x2C dress at the bank-local D_b55_80173E8C,
   raise the actor through func_800A9C18, arm +0x8C with
   func_b55_80171514, add 0x40000 to +0x1C, publish through func_800AA36C,
   then reseat the mover from D_8008378A, stash and zero the slot's
   +0x1C/+0x1E scale pair across two func_b55_80170B50 calls (1 then 2),
   restore the pair and reset the engine through func_b55_80173C30.
   Returns the payload pointer, NULL when the allocation fails.

   THE DONOR is the landed func_b57_801708AC (csrc/ovl_dng_b57.c, 104 words),
   found by the CALLEE-SET grep on func_8003FD64 / func_8004491C /
   func_800A9C18 / func_800AA36C / D_80083498 -- dngtwin finds NOTHING for
   this body at ratio 0.70. b57's own donor chain reaches func_b09_80171158.
   Three of b57's four stated facts were taken over unmeasured and the body
   is at 0 everywhere except the D_8008378A block, so they are not in doubt:
   `s16 a' as the first parameter, `u16 b, u16 c', and
   `*(s8 *)(p + 0x9C) = -1' rather than `p[0x9C] = 0xFF'.

   THE WHOLE RESIDUE IS ONE MISSING WORD IN THE D_8008378A BLOCK, and it is
   an absent register-to-register COPY, not an absent statement. Target:

       801710A4  sh    $v0, 0xA($s1)
       801710A8  addu  $v1, $v0, $zero
       801710AC  addiu $v0, $v0, -0x20
       801710B0  addiu $v1, $v1, -0x190
       801710B4  sh    $v0, 0x16($s1)
       801710B8  sh    $v1, 0xA($s1)

   Candidate:

       addiu $v1, $v0, -0x20
       sh    $v0, 0xA($s1)
       addiu $v0, $v0, -0x190
       sh    $v1, 0x16($s1)
       sh    $v0, 0xA($s1)

   MECHANISM, read off `tools/cdkgcc -da'. The three statements give RTL
   pseudo 94 (reg/v:HI, the `lhu') with three uses: the unpromoted store to
   m+0xA, and `plus (subreg:SI 94) -32' and `plus (subreg:SI 94) -400'.
   local-alloc.c's `combine_regs' ties an output to a DYING input, and 94
   dies at the -400 insn (it is the last use), so the -400 result is tied in
   place in 94's register and the -32 result takes a fresh one. The target
   has the OPPOSITE tie -- -0x20 in place on 94's register -- which is only
   reachable if 94 DIES AT THE -0x20 INSN, i.e. the -0x190 operand is a
   THIRD pseudo copied from 94 earlier. That copy is the missing word.

   EVERY ATTEMPT TO MAKE THAT COPY SURVIVE, with the pass that removes it:

   | spelling                                                 | words | rows |
   | the three statements as written below                     |  105  |  8   |
   | `s16 h' instead of `u16 h'                                |  105  |  8   |
   | `u16 g = h;' before the stores, `g - 0x190' last          |  105  |  8   |
   | the same, with `g = h;' after the m+0xA store             |  105  |  8   |
   | `u16 g = h;' plus `h -= 0x20;' and `g -= 0x190;' in place |  105  |  8   |
   | `g = h - 0x190;' precomputed before the stores            |  105  |  8   |
   | `s32 g = h;' before the stores, `g - 0x190' last          |  105  |  8   |
   | the same, with `g = h;' after the m+0xA store             |  105  |  8   |
   | `s32 g = h;' plus `g -= 0x190;' -- two SETS on g          |  105  |  6   |
   | `s32 g = h;' with BOTH subtractions off g (two USES)      |  106  |  8   |
   | `g = h - 0x20;' then `g = h - 0x190;' (one local, 2 sets) |  106  |  9   |
   | the two subtraction statements swapped                     |  104  |  7   |

   READ THE LAST THREE ROWS TOGETHER -- THEY BRACKET THE ANSWER. Two USES of
   an `s32 g' do keep the promotion insn alive (106 words, the right count),
   but it comes out `andi $v0, $a3, 0xffff' -- the zero_extend pattern -- not
   `addu'. One use lets combine substitute the promotion into its single
   consumer and delete it (confirmed in the dumps: insn 158 is present in
   `.cse' and NOTE_INSN_DELETED in `.combine'), which is the 105-word column.
   Same mode on both locals (`u16 g') is folded earlier still, by cse's
   `canon_reg', because the two pseudos land in one quantity.
   So the target's word is a promotion that combine kept AND simplified to a
   plain move. Neither two-sets nor two-uses reaches that, and the swapped
   order loses a store to flow instead.

   WHAT I WOULD TRY NEXT. The surviving-copy class is real -- the same
   mechanism landed the `addu $a0, $v0, $zero' in func_b55_8017112C in this
   unit, where a NARROW declaration on a CALL RESULT (`s16 r' rather than
   `s32 r' with an `(s16)' cast) keeps the raw result beside the
   sign-extended one. The difference here is that the value comes from an
   `lhu' of a symbol rather than from `$v0' at a call, so there is no
   hard-register copy to anchor the second pseudo. The two unexplored
   directions are: a spelling that makes `nonzero_bits' of the loaded value
   NOT provably 16-bit, so that combine cannot rewrite
   `plus (zero_extend ...)' into `plus (subreg ...)' and must keep the
   promotion as a move; and a cse basic-block break between the copy and its
   use, which needs a CODE_LABEL this straight-line block does not have.

   THREE MORE SPELLINGS MEASURED, and READ THEM WITH THE CAVEAT that this
   body never reaches 0, so each figure prices the spelling AND the live
   copy fault together and must be re-priced from a clean body:

   | the first parameter as `s32 a' with `(s16)a' at func_800A9C18 |  8  |
   | `u' and `v' as `s16' rather than `u16'                        |  8  |
   | `*(s16 *)(p + 0x9E) = 0' moved AFTER the func_800A9C18 call   | 11  |

   The first two do not move the row count and the residue is the same eight
   rows, so they look free; the +0x9E store's POSITION is load-bearing at 3
   rows and belongs before the call, which is where the `sh' reaches that
   call's delay slot.

   STUB STATE: reverted to INCLUDE_ASM in the working copy, and the other
   twelve functions of this batch's b55 list all verify at 0 differing with
   it stubbed.

   ===================================================================
   UPDATE, agent-h296, 2026-11-26.  THE MISSING WORD IS FOUND AND THE BODY
   BELOW IS 106 WORDS AGAINST A 106-WORD TARGET, 2 ALIGNED ROWS.  Nothing
   above is retracted; the table above is sound and its LAST THREE ROWS
   really do bracket the answer -- what it never varied is named below.

   THE AXIS THE TABLE HELD CONSTANT: every row either put ONE set on `g'
   and left `h' with a SINGLE set, or put TWO sets on `g'.  No row gave
   `h' A SECOND SET SITTING BETWEEN THE COPY AND `g''s USE.  That is the
   whole mechanism, and it is combine.c's, not cse's:

       can_combine_p (combine.c):
         || (! all_adjacent
             && (((GET_CODE (src) != MEM || ! find_reg_note (insn, REG_EQUIV, src))
                  && use_crosses_set_p (src, INSN_CUID (insn)))
                 ...

   For the copy i2 = `(set g h)' with its single consumer i3 = `(plus g -400)',
   combine substitutes h for g and deletes i2 -- UNLESS `h' is SET between
   i2 and i3, which is exactly `use_crosses_set_p'.  Write the -0x20 as an
   IN-PLACE decrement of `h' and the copy survives as a real `movsi'.

   AND IT NEEDS BOTH HALVES.  Measured in a standalone probe with
   `tools/cdkgcc -O2 -G0 -S' (five insns is the baseline, six is the target):

   | locals     | the -0x20 written as          | words | the extra insn   |
   | `u16 h,g'  | `h -= 0x20;' (clobber)        |   5   | none             |
   | `u16 h; s32 g' | `h -= 0x20;'              |   5   | none             |
   | `s16 h,g'  | `h -= 0x20;'                  |   5   | none             |
   | `s32 h,g'  | NO clobber, `h - 0x20' inline |   5   | none             |
   | `s32 h,g'  | `h -= 0x20;' (clobber)        | **6** | `move $3,$2'     |
   | `u32 h,g'  | `h -= 0x20;'                  | **6** | `move $3,$2'     |

   So the WORD-MODE declaration makes the copy a plain `movsi' (a `u16'
   source gives `zero_extendhisi2' -> `andi', which is the table's
   two-uses/106-word row), and the SECOND SET ON `h' is what stops combine
   deleting it.  Either alone is five words.  The same six variants all hold
   with `g -= 0x190;' in place or `g - 0x190' inline, and with the copy
   before or after the first store.

   IN THE UNIT, the body below gives

       built 106 words, target 106 words, 2 aligned differences
       72/73   built  `move $v1,$v0' then `sh $v0,0xA($s1)'
               target `sh $v0,0xA($s1)' then `addu $v1,$v0,$zero'

   -- the SAME TWO INSTRUCTIONS, TRANSPOSED, and nothing else.  Register
   assignment, opcodes and every other word match: `addiu $v0,$v0,-0x20' is
   in place on the load's register and `addiu $v1,$v1,-0x190' is on the
   copy, which is the tie the original header said was unreachable.
   Residue split: 0 register-only, 0 opcode, 2 POSITION.

   WHY THE TRANSPOSITION IS NOT A SOURCE QUESTION -- read off the dumps and
   then off sched.c.  `tools/decomp/sched.py' on this body:

       sched1  ;; ready list at T-22: ... 158 (6) 161 (6), now 161 158 ...
               ;; insn 158 has a greater potential hazard, now 158 161 ...
       sched2  ;; ready list at T-22: ... 158 (6) 161 (6), now 161 158 ...
               ;; insn 158 has a greater potential hazard, now 158 161 ...

   158 is the `sh' and 161 the `move'.  `rank_for_schedule' ALREADY ranks the
   move first; `schedule_select' then overrides it, and that override is
   unconditional for this pair:

     * `potential_hazard' (sched.c:1349) returns 0 for an insn that uses no
       function unit and a nonzero cost for one that does.  mips.md gives
       `(define_function_unit "memory" 1 0 (eq_attr "type" "store") 1 0)',
       so EVERY store beats EVERY ALU insn inside one priority group.
     * `actual_hazard' cannot save it: all four "memory" units have
       ISSUE-DELAY 0, so a store is never queued.
     * the two cannot be split into different priority groups.  `priority'
       (sched.c:1456) is the longest path from the block START, anti/output
       edges contribute `priority(x) - 1' because mips.h's ADJUST_COST zeroes
       them, and BOTH insns hang off the same `lhu' (priority 5) through a
       data edge of cost 2.  Both are therefore exactly 6 and no spelling of
       the three statements moves either: the store's value IS the loaded
       value, so its edge cannot be made cheaper, and the move's only data
       predecessor is that same `lhu', so its priority cannot be raised.
     * and they cannot be made dependent on each other: in the backward pass
       the store would have to be a DEPENDENT of the move, which for a
       reg-reg `addu' means the store must write a register the move reads --
       the target's store writes memory and reads `$v0'/`$s1'.

   MEASURED IN THE UNIT, all 106 words / 2 rows with a BIT-IDENTICAL residue,
   so they are ONE fact and not eight:

   | `s32 h,g', store/copy/`h-=`/`g-=`/store/store  (the body below) | 2 |
   | copy BEFORE the first store                                     | 2 |
   | `g - 0x190' inline instead of `g -= 0x190'                      | 2 |
   | `g -= 0x190' before `h -= 0x20'                                 | 2 |
   | the copy between the two subtractions                           | 2 |
   | `u32 h,g'                                                       | 2 |
   | `g' declared before `h'                                         | 2 |
   | `h = (s32)D_8008378A;'                                          | 2 |
   | the first store as `*(u16 *)' instead of `*(s16 *)'             | 2 |
   | `h' and `g' renamed so the lhu lands in the other local         | 2 |

   AND TWO THAT MOVE IT, both worse:
   | the two m+0xA stores swapped (`g' stored first)   | 105 words, 9 rows |
   | the first m+0xA store DROPPED, `= g' moved later  | 105 words, 2 rows |

   The second of those is the informative one: gcc DELETES the earlier of two
   stores to the same address with no intervening read, and with the
   competitor gone the `move' lands at the target's index 73 and EVERY other
   word aligns.  So the move's own position is right; only the store's is.

   NOT ESTABLISHED, and it is where a permuter run belongs: whether the ROM's
   order is reachable at all from this compiler.  I could not construct a
   dependence or a priority split that yields it, and the three bullets above
   are a proof sketch, not a proof -- `blockage_range'/`insn_unit' for
   `movhi_internal2' versus `movsi_internal2' were read from mips.md, not
   from a dump of the unit's own `potential_hazard' values.

DECLARATIONS
extern u8 D_80083498[];
extern u8 D_80045340[];
extern u8 D_b55_80173E8C[];
extern u8 *D_80174710;
extern u16 D_8008378A;
UnkNode *func_8003FD64(s32, void *);
s32 func_8004491C(UnkNode *, u32);
s32 func_800A9C18(UnkNode *, UnkVec *, UnkSlot *, s16);
s32 func_800AA36C(u8 *, void *, void *, u8 *);
void func_b55_80171514(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b55_8017112C(u8 *p, UnkVec *b, u8 *c);
void func_b55_80170B50(u8 *p, u8 *b, u8 *c, s16 d);
void func_b55_80173C30(void);
END DECLARATIONS
*/
u8 *func_b55_80170F84(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u16 u;
    u16 v;
    s32 h;
    s32 g;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        D_80174710 = (u8 *)n;
        n->unk_10 = (u32)func_b55_8017112C;
        p[0x13] = 0x37;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        *((u8 *)r + 0x24) = b;
        *((u8 *)r + 0x25) = c;
        *(u8 **)((u8 *)r + 0x2C) = D_b55_80173E8C;
        *(s16 *)(p + 0x9E) = 0;
        func_800A9C18(n, m, r, a);
        p[0x9A] = 0xFF;
        *(s8 *)(p + 0x9C) = -1;
        *(u32 *)(p + 0x8C) = (u32)func_b55_80171514;
        *(u32 *)(p + 0x1C) |= 0x40000;
        *(s16 *)((u8 *)r + 0x10) = 0x20;
        *(u16 *)((u8 *)r + 0x14) |= 0xC;
        func_800AA36C(p, m, r, p);
        h = D_8008378A;
        *(s16 *)((u8 *)m + 0xA) = h;
        g = h;
        h -= 0x20;
        g -= 0x190;
        *(s16 *)((u8 *)m + 0x16) = h;
        *(s16 *)((u8 *)m + 0xA) = g;
        u = *(u16 *)((u8 *)r + 0x1C);
        v = *(u16 *)((u8 *)r + 0x1E);
        *(s16 *)((u8 *)r + 0x1C) = 0;
        *(s16 *)((u8 *)r + 0x1E) = 0;
        *(u16 *)((u8 *)r + 0x14) |= 0x80;
        func_b55_80170B50(p, (u8 *)m, (u8 *)r, 1);
        func_b55_80170B50(p, (u8 *)m, (u8 *)r, 2);
        *(s16 *)((u8 *)r + 0x1C) = u;
        *(s16 *)((u8 *)r + 0x1E) = v;
        func_b55_80173C30();
    }
    return p;
}
