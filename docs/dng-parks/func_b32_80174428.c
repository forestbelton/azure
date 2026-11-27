/* PARK func_b32_80174428  (ovl_dng_b32, agent h143, batch 33)

   340 target words, 340 candidate words, 15 ALIGNED DIFFERENCES.
   WORD-EXACT. Every statement, every call, every constant and every branch
   shape is confirmed; the residue is TWO register/scheduling groups and
   nothing else. dngfam: 1 member, 340 words, no other park existed.

   IT OWNS jtbl_b32_801708F0.  6 words = 6 cases + 0 pad, dispatch bound 6
   (`sltiu $v0, $a1, 0x6'), 6 DISTINCT targets, and NO DEFAULT AMONG THE
   ENTRIES: the range check's `beqz $v0' goes to .Lb32_80174948, which is the
   function's shared epilogue and not a table entry. So all six `.word's are
   real arms, cases 0..5 in table order, and the arms are written in that
   order below. Entry list:
     0 -> .Lb32_801744B8   1 -> .Lb32_80174558   2 -> .Lb32_801745E8
     3 -> .Lb32_80174674   4 -> .Lb32_801746E4   5 -> .Lb32_801747C4
   Case 0 FALLS THROUGH into case 1 (no `j' at 0x80174554).

   WHAT IT IS.  The bank's six-state "shoved along the corridor" machine.
   State 0 dresses from D_b32_80174EF8 and seeds the velocity at dx*0xC0000;
   state 1 counts p+0x96 down and reverses to -dx*0x40000; state 2 re-dresses
   from D_80174F00 and either arms state 5 or masks the facing to 0xFFF;
   state 3 steps the facing by +-0x80 until it reaches 0x400; state 4 searches
   up to 0x40 tiles with func_800A4E2C / func_800BCB04 for a landing square,
   restoring the original tile if it runs out; state 5 plays the 0x80174FC4 /
   D_80174FD4 animation pair and then does the full hand-back.

   SOURCES USED.  No twin at any ratio. CALLEE.txt's row func_b41_80173E64 is
   a -0x48 ten-save body against this -0x38 nine-save one; the useful donors
   were my own unit: func_b32_80174B14 / func_b32_8017224C for the
   D_80083228 + d[0x2A] dress index, csrc/ovl_dng_b02.c:690/786 for the
   D_8006CCD8 / D_8006CCE8 index-first facing idiom, and the lever file's
   `while (1) { n--; ... }' rule for state 4's loop.

   THE RESIDUE, both groups:

   GROUP A, 10 rows -- THE SECOND FACING-TABLE BASE IS HOISTED TOO FAR.
   The target materialises %hi/%lo(D_8006CCD8) at indices 8/9 (ahead of five
   prologue saves) and %hi/%lo(D_8006CCE8) at 20/21, AFTER the first index
   `addu'. Every spelling I tried hoists BOTH pairs to 8..11, which pushes the
   five saves down two slots and renames $v1/$a0/$v0 across thirteen
   instructions. The instruction MULTISET is identical; only that pair's
   position differs.

   GROUP B, 5 rows -- the two call results inside state 4's loop.
   `sra $a0, $v0, 16' twice in the target (func_800A4E2C's and
   func_800BCB04's); mine is `sra $v1' then `sra $v0'. Both are dead argument
   registers in the target, so it looks like allocation, but all the obvious
   levers are flat (below).

   MEASURED AND REJECTED -- every figure from a 340-word candidate:

   | spelling                                          | words | rows |
   | as written below                                   |  340  |  15  |
   | second lookup inline, no `u1' local                |  340  |  18  |
   | `u1' on the FIRST lookup instead (b02's own form)  |  340  |  18  |
   | ONE base local reused for both lookups             |  340  |  23  |
   | ... + `dy' declared before `dx'                    |  340  |  23  |
   | ... + `kk' computed first                          |  340  |  23  |
   | the 0x2A load split into its own `u16' local       |  340  |  18  |
   | `dy' assigned before `dx'                          |  340  |  18  |
   | `kk' inlined at both lookup sites                  |  340  |  18  |
   | first lookup written base-first                    |  340  |  18  |
   | `kk' declared last / `dy, dx, kk'                  |  340  |  18  |
   | `r' reused for func_800BCB04's result              |  340  |  15  |
   | `s32 r' with the `(s16)' cast kept                 |  340  |  15  |
   | `s16 dx' / `s16 dy'                                |  334  |  53  |
   | `dx * 0xC0000' instead of `(dx<<19)+(dx<<18)'      |  338  |  86  |
   | no `q' / `t' table locals in state 4               |  334  |  53  |
   | one `e' dress local shared by states 0,1,2         |  340  |  31  |
   | one `e' local PER state                            |  340  |  24  |
   | plain shared `kk', both lookups inline             |  340  |  18  |
   | ... + the mask split off as `kk &= 0xE'            |  340  |  18  |
   | ... + the second lookup as `kk += (s32)D_8006CCE8' |  340  |  18  |
   | ... with `dy' first and `dx' written in place      |  340  |  18  |

   ADDED AFTER func_b32_80172C90 LANDED IN THE SAME UNIT, and it is a
   NEGATIVE result worth having: that body's head has the IDENTICAL Group A
   fingerprint -- two facing-table bases, the target materialising one early
   and one after the first index `addu' -- and there the cure was a shared
   index local plus TWO in-place updates (`kk &= 0xE' as its own statement,
   then `kk += (s32)D_8006CCE8' so combine_regs ties the second `addu' to the
   dying index).  That took 80172C90 from 19 rows to 0.  Here all four
   variants of it measure 18, worse than the 15 this park keeps.  The two
   bodies differ in one structural detail that may be the whole story:
   80172C90 has a statement (`*(u16 *)(p + 0x96) -= 1') BETWEEN the facing
   reads and the switch dispatch, and this body has nothing there, so sched1's
   ready list at clock 0 is not the same shape.  Do not spend budget
   re-deriving the in-place lever here; it has been tried.

   READ THE LAST THREE ROWS FIRST, they are the transferable part.
     * `s16 dx' makes both facing loads `lhu' instead of `lh' and adds a
       sll/sra at each use -- the same fact func_b32_80172908 prices at 2 rows
       in this unit. `s32' with the `(s16 *)' cast in the load is right.
     * the state-0 velocity is `(dx << 19) + (dx << 18)', NOT `dx * 0xC0000'.
       The lever file's "a multiply shown as sll/addu/sll wants the plain
       constant" is the WRONG WAY ROUND for 0xC0000: expand_mult turns the
       plain constant into a single `sll 19' plus a `sll 1' and loses the
       `addu'. 2 words and 33 rows.
     * state 4 needs POINTER LOCALS for D_80082E80 and D_80081468, assigned
       in the preheader right after `n = 0x40'. Named inline inside the loop,
       each access is its own `lui' and the two preheader `addiu's are absent:
       6 words short, 53 rows. This is the SYMBOL_REF/LUID fact from the brief
       and it is worth more here than anywhere else in the unit.
     * a dress-table `e' local SHARED across three switch arms is 31 rows --
       `reg_n_sets' exactly as the brief describes. One local per arm is 24
       and NO local (the symbol named at both sites in each arm) is also 24,
       so those two are not distinguishable from here. No local is kept.

   WHAT I WOULD TRY NEXT, in order.
     1. GROUP A is a sched1 ready-list question and `-da' answers it in one
        compile: dump `.sched' and compare INSN_PRIORITY on the two
        `(set pseudo (symbol_ref))' insns. If they are equal, the tie falls to
        INSN_LUID and the only lever left is which statement expands the
        second symbol -- try making state 0's and state 1's dx/dy USES fewer
        (the chain length to the block end is what sets the priority), e.g.
        by reading dy ONLY in the arms that need it.
     2. The one shape I did NOT try: dx and dy computed inside case 0 with
        case 1 reached only by fall-through, plus a SECOND pair of statements
        at the top of case 1 for the direct entry. That changes the block
        the two `lui's live in, which is the only thing Group A is about.
        It costs words if wrong, so measure the word count first.
     3. For GROUP B, `-da' `.greg's allocation-order line on the two sra
        destinations. My declaration-order sweep (6 orders, all 18 or 15) rules
        out `allocno_compare' priority, which per the brief means the cause is
        arithmetic or statement order -- the candidate I did not test is
        moving `r = (s16)func_800A4E2C(...)' to the top of the loop body
        before the `n--'/`blez' pair.
     4. The `e' row is ambiguous at 24/24. Settle it only after Group A is
        fixed; one of the two may go to 0.

   NOT IN DOUBT, so do not re-derive: the whole switch shape and arm order,
   the fall-through from case 0 into case 1, case 2's early `p[0x9B] = 5'
   exit, state 3's `(u16)d[0x2A] >= 0x401 && <= 0xC00' range test (gcc's own
   range_test turns it into the `sltiu $v0, $v0, 0x800' the listing has),
   state 4's `while (1) { n--; if (n <= 0) ... }' shape with reorg stealing
   the decrement into every back branch's delay slot, and the c+0x2C RELOAD
   at state 5's dress site (cse does not forward the stored pointer across
   the func_800AD594 call).


   ===== AGENT h149, BATCH 34 (PARKS BATCH), 2026-11-25 =====
   STILL 340 WORDS / 15 ALIGNED DIFFERENCES, body unchanged.  All THREE of
   the author's next steps are now measured and all three are NEGATIVE, and
   the Group A diagnosis is wrong in its PASS.  Everything else above holds.

   NEXT STEP 1 IS ANSWERED AND GROUP A IS NOT A SCHEDULING QUESTION.
   `-da' on the whole unit (tools/decomp/dump.sh), reading `.sched',
   `.sched2', `.lreg' and `.greg'.  Three facts, in order:

   (a) THE PROLOGUE SAVES DO NOT EXIST AT sched1.  `.sched' prints
       ";; -- basic block number 0 from 4 to 823 --" and that block holds
       only the four parameter copies, the two symbol materialisations, the
       facing read, the index chain, the two `lh's and the range check.  The
       ten saves first appear in `.sched2', as insns 856..874.  So the
       save-versus-`lui' interleave Group A measures is produced by SCHED2,
       after both allocators, and no argument about "sched1's ready list at
       clock 0" can reach it -- including the structural difference from
       func_b32_80172C90 that this park attributes it to.

   (b) THE TWO symbol_ref PRIORITIES ARE EQUAL AND CANNOT BE MADE UNEQUAL.
       `.sched' prints, for the body below:
         insn 16 (high D_8006CCD8) priority 1   insn 38 (high D_8006CCE8) 1
         insn 17 (low  D_8006CCD8) priority 1   insn 39 (low  D_8006CCE8) 1
         insn 24 srl 2   insn 28 andi 2   insn 31 addu1 2   insn 42 addu2 2
       and `.sched2' prints the same numbers.  sched.c:1456's `priority' is
       the max over LOG_LINKS of priority(pred) + insn_cost - 1, i.e. the
       longest path from the BLOCK HEAD, so both lo_sum insns are 1 in any
       spelling of the head.  The target's order requires insn 39 to be
       scheduled ahead of insn 31 -- priority 1 ahead of priority 2 -- and
       SCHED_SORT is strict on priority.  The target's layout is therefore
       unreachable by scheduling.  Do not dump `.sched' for this again.

   (c) WHAT IT IS: local-alloc's `qty_compare', and it is ONE decision.
       The three competing quantities in block 0, every figure read off
       `.lreg' for the body below:
         A  index  = (r99 lhu, r100 srl, r84 andi) tied into ONE quantity by
            local-alloc.c's `combine_regs' (each input dies at the next
            insn):  7 refs over 6 insns, floor_log2(7) x 7 = 14, PRI 2.333
         C  base2  = (r105 high, r85 low+addu):  6 refs, 10 insns, PRI 1.200
         B  base1  = (r96  high, r86 low+addu):  6 refs, 11 insns, PRI 1.091
       QTY_CMP_PRI is local-alloc.c:1693 -- floor_log2(n_refs) x n_refs x
       size, divided by (death - birth) -- highest allocated first, and
       `find_free_reg' scans ascending with no REG_ALLOC_ORDER on this port.
       So A takes $v0, C takes $v1, B takes $a0, which is exactly what the
       body emits.  The target is A in $a0, C in $v0, B in $v1: a clean
       3-cycle rotation, whose allocation order is C, B, A.  The index
       quantity has to be the LOWEST priority of the three and here it is by
       far the highest.
       AND THE TEN ROWS ARE DOWNSTREAM OF THAT ONE CHOICE.  With base2 in
       $v1 -- a register nothing else in the block wants -- sched2 is free to
       hoist its `lui'/`addiu' up beside base1's.  With base2 in $v0, the
       register the `lhu' result and the `sltiu' both use, the output and
       anti dependences on $v0 PIN the pair between the `andi' and the
       `sltiu', which is the target's layout to the word.  Group A is not ten
       faults; it is one allocation, reported ten times.

   MEASURED AND REJECTED -- eight more head spellings, all 340 words, so
   WORD-EXACT still holds for every one of them:
   | u0 in place, u1 single-assignment (dy = *(s16 *)(u1 + kk))     | 18  |
   | u0 single-assignment (dx = *(s16 *)(u0 + kk)), u1 in place     | 16  |
   | both single-assignment, both bases materialised first          | 17  |
   | u0 in place, second lookup inline off the symbol + kk          | 18  |
   | u0 in place + `kk += (s32)D_8006CCE8; dy = *(s16 *)kk'         | 18  |
   | ... + `kk' split into `>> 8' then a separate `&= 0xE'          | 18  |
   | the landed func_b32_80172C90 head verbatim (no base local)     | 18  |
   | ... + `kk' split into two statements                           | 18  |
   Not one of these changes A's 7 refs over 6 insns, which is why they all
   land in 16..18.  With the author's eleven that is NINETEEN spellings of
   the same four lines.  Stop sweeping the head.

   NEXT STEP 2 IS MEASURED AND REFUTED.  dx/dy computed inside case 0 with a
   second pair at the top of case 1 is 351 WORDS / 47 -- eleven words over.
   It could not have worked: the target's two `lh's sit BEFORE the
   `beqz'/`jr' dispatch, so they are in the entry block and cannot live in an
   arm.  That also kills next step 1's suggestion of reading dy only in the
   arms that need it: both values are computed unconditionally in the target.

   NEXT STEP 3 IS MEASURED AND REFUTED.  `r = (s16)func_800A4E2C(...)' moved
   above the `n--'/`blez' pair is 339 WORDS / 30 -- a word short and twice as
   bad.  Two further Group B spellings, both word-exact:
   | `r = func_800A4E2C(...); r = (s16)r;' as two statements        | 15  |
   | `n -= 1' with the two restore stores in the other order        | 22  |
   Group B is unmoved at 5 rows.  Note it has the SAME SHAPE as Group A: the
   target puts both sign-extend results in $a0 and this body puts them in $v1
   and $v0, so it is `find_free_reg' scanning ascending one block down, and
   the brief's "fix the occupant, not the site" is the right frame for it.

   NEW NEXT STEP, in order.
     1. Lower the INDEX quantity's QTY_CMP_PRI below both bases' -- it needs
        to go under 1.091 from 2.333.  Over a 6-insn range the only
        numerators that reach that are 3 (3 refs) and 2 (2 refs), so the
        index must be its OWN quantity rather than the three-pseudo chain.
        `combine_regs' ties them because each input DIES at the next insn,
        and local-alloc gives no quantity at all to a pseudo that "is not
        local to this block or dies more than once".  READ THIS OFF THE
        LISTING FIRST, no dump needed: the target's `srl $a0, $v0, 8' writes
        a DIFFERENT register from the `lhu $v0' it reads, so in the target
        the lhu destination is ALREADY not in the index quantity -- the chain
        is broken at its first link.  The job is to find what gives the
        facing word its second death.
     2. Do not reach for a do-while(0) bump here.  A bump RAISES references
        and the index needs FEWER; going the other way, each base would need
        9 and 8 references to overtake it (floor_log2 steps at 8), and the
        four bump variants I measured cost a word each: 341 words at 26, 29
        and 28, and 340 words at 19 for a bump on the first lookup.
     3. If this goes to the permuter, permute the FOUR HEAD LINES only -- the
        rest of the body is confirmed by this park and by nineteen measured
        spellings -- and rank the candidates by whether they emit the `srl'
        into a register other than the `lhu's, not by score.

   ===== AGENT h309, 2026-11-26.  STILL 340 WORDS / 15 ROWS, body unchanged.
   Re-measured live with parkresidue.py: 340/340, 15.  h149's Group A
   diagnosis is CORRECT and I have the compiler source for it, but its stated
   NEXT STEP is aimed at the wrong end of the chain, and one thing the park
   says about Group A is an ALIGNMENT ARTEFACT rather than a fact.

   (0) FIRST, A MASKED SYMBOL MISMATCH THE PARK READS AS A POSITION FAULT.
   aligndiff --breakdown now reports these.  The park says "the target
   materialises %hi/%lo(D_8006CCD8) at 8/9 ... Every spelling I tried hoists
   BOTH pairs to 8..11".  What the tool actually aligns is my words 10/11
   against the target's 8/9 -- and those hold DIFFERENT SYMBOLS:

     mine   8/9   = base1 D_8006CCD8 in $a0      (reported as an INSERT)
     mine  10/11  = base2 D_8006CCE8 in $v1      (compares EQUAL -- masked)
     target 8/9   = base1 D_8006CCD8 in $v1
     target 20/21 = base2 D_8006CCE8 in $v0      (reported as a DELETE)

   Because a relocated word only compares on its top 16 bits, my base2-in-$v1
   and the target's base1-in-$v1 are the SAME REGISTER and so vanish from the
   residue.  The +8/+9 and -20/-21 rows are therefore ONE pair's displacement
   reported twice, not a hoist of both pairs.  COUNT THE SYMBOLS BEFORE THE
   REGISTERS here; the instruction multiset claim in the park is still true.

   (1) THE CHAIN BREAK HAS EXACTLY TWO ESCAPES AND BOTH ARE IN THE SOURCE.
   Read off scratch/gcc-src/cdk-gcc-b18/local-alloc.c, so this is settled
   rather than inferred:

     * :472-477  a pseudo gets a local quantity (reg_qty = -2) ONLY if
       `reg_basic_block[i] >= 0 && reg_n_deaths[i] == 1'.  Otherwise -1 and
       global_alloc owns it.
     * :1831-1856 combine_regs REFUSES the tie if the USED reg has
       reg_qty < 0, or if the SET reg has reg_qty == -1.

   So the target's `srl $a0, $v0, 8' writing a different register from the
   `lhu $v0' it reads means one of those two ends is non-local or dies twice.
   h149's "find what gives the facing word its second death" names only the
   USED end; the SET end (the index itself) is the other escape and is the
   cheaper one to reach.  I reached it -- see (2) -- and it is still wrong,
   for a reason worth more than the attempt.

   (2) MEASURED, TWICE: MAKING THE INDEX NON-LOCAL BREAKS THE CHAIN AND LANDS
   $a1, NEVER $a0.  THIS IS THE RESULT THAT CLOSES THE ROUTE.

   | spelling                                              | words | rows |
   | `kk' shared with case 3's unsigned facing reads       |  339  |  33  |
   | `kk' shared with case 4's `r' (both sra sites)        |  340  |  21  |
   | ... + func_800BCB04's result also in `kk'             |  340  |  21  |

   Both DID break the chain exactly as (1) predicts -- the emitted head
   becomes `srl $v0,$v0,8' then `andi $a1,$v0,0xE', a different register from
   the one it reads.  But the broken-off pseudo takes $a1 both times, because
   once it is non-local it is global_alloc's, and global.c's find_reg pass 0
   excludes `regs_someone_prefers', which contains $a0 here: the parameter
   `p' is copied out of $a0 and conflicts with anything live in block 0.  So
   $a0 is UNREACHABLE for a global allocno in this block.

   THEREFORE the target's index is a LOCAL quantity after all, and h149's
   arithmetic is the only road: the index must be the LOWEST-priority local
   quantity of the three.  Any future attempt must keep it local.
   (The same mechanism run the other way is what landed func_b39_8017382C at
   0 the same day -- there all three residue sites wanted $a1, so making the
   chained temp non-local was exactly right.  The direction is decided by
   WHICH register the target has, and $a0 vs $a1 is the discriminator.)

   (3) A CORRECTION TO THE "MODE MISMATCH" ESCAPE: IT CANNOT WORK ON THIS
   PORT.  config/mips/mips.h:1462 defines MODES_TIEABLE_P as float-class
   equality only -- every pair of INTEGER modes is tieable.  So no `s16'/`s32'
   / HImode-vs-SImode spelling can break a combine_regs tie in a MIPS body.
   Do not spend a cell on it, here or anywhere in this block.

   (4) THE PARK'S OWN `kk'-SPLIT ROWS WERE CUMULATIVE AND THE STANDALONE
   MEASUREMENT IS DIFFERENT -- AND INERT, FOR A READABLE REASON.  The table's
   "... + `kk' split into `>> 8' then a separate `&= 0xE'" stacks on the row
   above it, so a plain split was never priced on the park body.  Priced
   standalone it is 340/15, IDENTICAL to the base, and 340/17 for the
   mask-then-shift and three-statement forms.  Why: cse runs BEFORE flow
   (toplev.c pass order), so `kk = x >> 8; kk &= 0xE;' is folded back to one
   set and reg_n_deaths is 1 again.  A split can never buy a second death.
   | `kk = x >> 8; kk &= 0xE;'                             |  340  |  15  |
   | `kk = x & 0xE00; kk >>= 8;'                           |  340  |  17  |
   | `kk = x; kk >>= 8; kk &= 0xE;'                        |  340  |  17  |
   | the split moved above `u0 ='                          |  340  |  15  |
   | split with a real use of `kk & 0xE' between the sets  |  340  |  15  |

   (5) A FREE CARRIER, IF ANYONE WANTS ONE.  Restructuring case 3 to read the
   unsigned facing word into its OWN new local and using it at all three
   arithmetic sites is 340 words / 15 rows -- byte-for-byte the base residue.
   So case 3 can host a new local at zero cost; it is only SHARING it with
   the head that costs.  Useful if a future pairing needs somewhere to stand.

   (6) MORE NEW NEGATIVES, all from the park body one change at a time:
   | both lookups as MEM-form single expressions, no u0/u1 |  340  |  18  |
   | first lookup inline with the index, second off `kk'   |  340  |  18  |
   | the facing word named as its own local (head only)    |  340  |  17  |
   | `u1 = (s32)D_8006CCE8' hoisted above `u0 += kk'       |  340  |  15  |
   | `kk' reused in case 2's `&= 0xFFF'                    |  340  |  15  |
   | `kk' reused in case 5's `&= 0x7FFF'                   |  340  |  15  |
   | `kk' reused in case 5's D_80083460 decrement          |  340  |  27  |
   | `kk' reused for case 0's dress index                  |  340  |  22  |
   | `kk' reused in case 3's `-= 0x80' arm only            |  342  |  24  |
   The 340/15 rows there are inert for the same reason as (4): a value read
   ONCE in the arm is propagated and the second reference does not survive to
   flow.  A reuse only becomes non-local if the arm reads it TWICE.

   (7) GROUP B: THE do-while DEVICE DOES NOT REACH IT EITHER.
   | `do { } while (0)' around `r = func_800A4E2C(...)'    |  340  |  15  |
   | ... + func_800BCB04's result in `r' as well           |  340  |  15  |
   | `do { } while (0)' around the `if (r < 0) continue'   |  337  |  25  |
   | an empty `do { } while (0)' before the q/t test       |  340  |  15  |
   | `do { } while (0)' around the `n--'                   |  340  |  84  |
   That last row is worth keeping: the `n--' position is the most expensive
   single thing in this body, which corroborates the park's "state 4 needs
   `while (1) { n--; ... }'" as NOT IN DOUBT.

   WHAT MY SWEEP HELD CONSTANT, stated so the next agent does not repeat it:
   every cell above keeps the index LOCAL-or-GLOBAL as a binary choice and
   never changes HOW MANY QUANTITIES COMPETE IN BLOCK 0 while keeping the
   index local.  h149 said the same thing about its own nineteen.  The three
   competing quantities are still index / base1 / base2, and I added no
   fourth and removed none.

   NEXT, in the order I would try it:
     1. The index must stay LOCAL and go UNDER base1's 1.091.  With 7 refs
        the only road left is a LONGER live range: 14/L < 1.091 needs
        L >= 13, against today's 6.  That means pushing the index's last use
        (the second `addu') about seven insns later inside block 0 without
        adding a reference.  Nothing I tried moves it, because sched1 places
        that `addu' and local-alloc prices the sched1 order.  Read `.sched'
        for the ADDU's position, not the lui's.
     2. A FOURTH quantity in block 0 that conflicts with both bases but not
        the index would change find_free_reg's scan without touching any
        priority.  Untried, and the free case-3 carrier in (5) suggests the
        shape is available somewhere.
     3. If this goes to the permuter, rank on `srl' writing a register other
        than the `lhu's AND the index ending in $a0 -- not on score, and not
        on row count.  A spelling that reaches $a1 is the WRONG basin and
        three of my cells scored better there while being further away.

   DECLARATIONS
   extern u8 D_80174FC4[];
   extern u8 D_80174FD4[];
   extern u32 D_80081468[2];
   s32 func_800A4E2C(u8 *, u8 *);
   void func_800AA53C(u8 *);
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern s16 D_80083228;
   extern u8 D_80082E80[];
   extern u8 D_b32_80174EF8[];
   extern u8 D_80174F00[];
   extern u8 D_80174F58[];
   extern Unk80083462 D_80083460;
   void func_80047784(u8 *, s32, s32);
   void func_800A56E0(s32);
   void func_8009A3D0(s32, s32, s32);
   void func_8009A21C(s32, s32, s32);
   void func_800A2B04(UnkVec *, s32, s32);
   void func_800AD594(u8 *, s32);
   void func_800A4ACC(u8 *);
   s16 func_800BCB04h(s32, s32, s16) __asm__("func_800BCB04");
   void func_b32_801710F4();
   END DECLARATIONS
*/
void func_b32_80174428(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 kk;
    s32 u1;
    s32 u0;
    s32 dx;
    s32 dy;
    s16 ox;
    s16 oy;
    s32 n;
    s16 r;
    u8 *g;
    u8 *q;
    u8 *t;

    u0 = (s32)D_8006CCD8;
    kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
    u0 += kk;
    dx = *(s16 *)u0;
    u1 = (s32)D_8006CCE8;
    u1 += kk;
    dy = *(s16 *)u1;
    switch (p[0x9B])
    {
    case 0:
        func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        *(u8 **)(c + 0x2C) = D_b32_80174EF8;
        func_80047784(c, D_b32_80174EF8[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        b->unk_0C = (dx << 19) + (dx << 18);
        b->unk_10 = (dy << 19) + (dy << 18);
        *(s16 *)(p + 0x96) = 4;
        func_800A56E0(0x80E);
        p[0x9B] += 1;
        /* fall through */
    case 1:
        if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            *(s16 *)(p + 0x96) -= 1;
            if (*(s16 *)(p + 0x96) > 0)
            {
                return;
            }
        }
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(u8 **)(c + 0x2C) = D_80174F58;
        func_80047784(c, D_80174F58[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        *(s16 *)(p + 0x96) = 0;
        b->unk_0C = -dx * 0x40000;
        b->unk_10 = -dy * 0x40000;
        p[0x9B] += 1;
        break;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(u8 **)(c + 0x2C) = D_80174F00;
        func_80047784(c, D_80174F00[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        if ((*(s32 *)(d + 0x1C) & 0x2000) != 0)
        {
            *(s16 *)(p + 0x96) = 7;
            p[0x9B] = 5;
            return;
        }
        *(u16 *)(d + 0x2A) &= 0xFFF;
        p[0x9B] += 1;
        break;
    case 3:
        if (*(s16 *)(d + 0x2A) == 0x400 || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            func_80047784(c, 0x37, 0);
            p[0x9B] += 1;
        }
        else if (*(u16 *)(d + 0x2A) >= 0x401 && *(u16 *)(d + 0x2A) <= 0xC00)
        {
            *(u16 *)(d + 0x2A) -= 0x80;
        }
        else
        {
            *(u16 *)(d + 0x2A) = (*(u16 *)(d + 0x2A) + 0x80) & 0xFFF;
        }
        break;
    case 4:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        func_80047784(c, 0x38, 0);
        n = 0x40;
        q = D_80082E80;
        t = (u8 *)D_80081468;
        *(s16 *)(p + 0x96) = 0;
        ox = c[0x24];
        oy = c[0x25];
        while (1)
        {
            n--;
            if (n <= 0)
            {
                c[0x24] = ox;
                c[0x25] = oy;
                break;
            }
            r = (s16)func_800A4E2C(c + 0x24, c + 0x25);
            if (r < 0)
            {
                continue;
            }
            if (r == *(s8 *)(q + 0x26) && *(s16 *)(t + 0x6) >= 2)
            {
                continue;
            }
            if (func_800BCB04h((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)((u8 *)b + 0xA) - 0x80) >= 0x201)
            {
                continue;
            }
            break;
        }
        p[0x9B] += 1;
        break;
    case 5:
        *(s16 *)(c + 0x1C) = *(u16 *)(*(s16 *)(p + 0x96) * 2 + (s32)D_80174FC4);
        *(s16 *)(c + 0x1E) = *(u16 *)(*(s16 *)(p + 0x96) * 2 + (s32)D_80174FD4);
        if (*(s16 *)(p + 0x96) == 4)
        {
            func_800A56E0(0x705);
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            *(s16 *)(p + 0x96) += 1;
            if (*(s16 *)(p + 0x96) < 8)
            {
                return;
            }
        }
        g = (u8 *)&D_80083460;
        *(u16 *)(g + 0xA) -= 1;
        func_800AA53C(d);
        *(s16 *)(d + 0x88) = func_800BCB04h((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)((u8 *)b + 0xA) - 0x80);
        *(u8 **)(c + 0x2C) = D_80174F00;
        func_800AD594(d, 0x200);
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        func_8009A21C(c[0x24], c[0x25], (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_800A2B04(b, c[0x24], c[0x25]);
        *(s16 *)(c + 0x1E) = 0x1000;
        *(s16 *)(c + 0x1C) = 0x1000;
        *(s32 *)(p + 0x8C) = (s32)func_b32_801710F4;
        func_800A4ACC(d);
        d[0x6D] = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        break;
    }
}
