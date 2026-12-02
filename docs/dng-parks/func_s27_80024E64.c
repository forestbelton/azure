/* PARK: func_s27_80024E64, csrc/ovl_dng_s27.c, agent-h40, 2026-11-23.

   TARGET 650 words. LIVE BODY IS **WORD-EXACT AND EIGHT ROWS OUT**: 650
   words, **8 ALIGNED DIFFERENCES, 8 `--strict', 8 ovlverify masked** -- the
   three metrics AGREE now, which they did not before 2026-12-01's fourth
   pass (61 / 395 / 396 then). All ten `jal' indices coincide with the
   target's, every jal-bracketed region is word-exact, and the whole body
   carries exactly ONE instruction fault: case 6's missing
   `addu $a2,$s7,$zero', a `nop' here. The other six rows are ONE
   two-register rotation in the locked-on join block.
   It reproduces at 650 words / 650 target words / 8 aligned from a
   parksplice of this park into a pristine copy of committed
   csrc/ovl_dng_s27.c; `ovlverify' agrees at 8; clang-format reports no
   replacements on the spliced unit; `parkcheck.py' reports 9 parks, 0 bad.
   READ "REGION-HISTOGRAM PASS, 2026-12-01 (fourth pass)" AT THE BOTTOM
   FIRST: it is where the current body came from, it took 61 -> 8 in one
   visit, and it RETIRES essentially every diagnosis above it -- the
   "two words from identical", the "three metrics disagree", the four
   register clusters and the "one non-register fault" are all closed or
   restated there. Everything above that section is kept for its MEASURED
   NUMBERS, which still hold for the bodies they were measured on.
   1 member, 650 words (tools/decomp/dngfam.py), so no replication value -- it
   is worth its own 650 words.
   122 -> 68 on 2026-12-01 (third pass of the day) came from six plain-C
   changes, every one of them read off the listing rather than swept: the
   subtraction operand order in the two locked-on abs blocks (-4), three `s32'
   locals for the stack-target components (-2), `abs()' on two walk blocks
   paired with an in-place `aa' (-8), and then SIX NAME SPLITS (-43) -- see
   OPERAND-ORDER PASS and NAME-SPLIT PASS at the bottom. The instruction
   content is TWO WORDS from identical: the whole-body opcode histogram,
   decoded from the instruction word with `move'/`li'/`negu' folded out
   separately, reads `move -1, nop +1' and nothing else -- the target's
   `addu $a2,$s7,$zero' at 0x80025724 against a `nop' here. (At 68 rows it
   read `lui -1, nop +1'; the `ab' split moved which of the two target-only
   instructions is missing. A 650-word body with an EMPTY histogram exists at
   93 rows -- see NAME-SPLIT PASS.)
   [SUPERSEDED on 2026-12-01 by the REGION-HISTOGRAM PASS: the metrics agree
   now (8/8/8 on the live body, and already 61/63/63 at that pass's first
   stage), and the whole-body histogram reading quoted just above was hiding
   three real faults -- two surplus nops in case 6's release loop against two
   missing abssi2 template nops. Kept because the 395/396 figures are what a
   dispatcher comparing visits will have on file.]
   WARNING ON THE OTHER TWO METRICS: `--strict'/`ovlverify' move the OTHER WAY
   on this body -- 282/283 on the old park body against 395/396 on this one --
   because one displaced instruction pair offsets a long run of words. The
   instruction multiset is two words from identical and the aligned figure is
   the ranking metric; see THE THREE METRICS DISAGREE, below, before reading
   396 as a regression.
   68 -> 61 is one more PAIR, and neither half pays alone: give the b+0x16
   divide's z offset its own name `ab' (so `aa' stops conflicting with both
   $v0 and $v1) AND move the `if (...)' duplicated arm from `aa' to `dl'.
   `ab' alone with the device still on `aa' is 76; the device moved to `dl'
   with `aa' still shared is 68 (inert). Together, 61.

   THE COMPENSATION WARNING THIS PARK CARRIED IS DISCHARGED. 650 used to be
   reached with the 0x40000 window at 10/10/0 against the target's 9/8/3 --
   word-exact by compensation, not by shape. The window is now 9/8/3 and
   INSTRUCTION-FOR-INSTRUCTION IDENTICAL to the target across built 232..253,
   with arm2 (built 243..250) now REGISTER-EXACT as well. (That "rank from
   122" line is superseded: rank from 61.) See VOLATILE-DEPENDENCE PASS,
   2026-12-01 (second pass of the day), at the bottom -- it also REFUTES the stated cause the park
   gave for the tail. 139 -> 122 came from three changes, all priced there:
   the volatile tail + in-place `aa' pair (-5), an `if (aa)' duplicated arm
   (-10) and an `i++/i--' cancelled pair (-2); the word count never left 650.

   THE FUNCTION OWNS jtbl_s27_80024028, TEN ENTRIES, one per case 0..9, and
   case 0 FALLS THROUGH into case 1. Entries, in order:
   .Ls27_80024F34 .Ls27_80024FA4 .Ls27_8002551C .Ls27_80025580 .Ls27_8002566C
   .Ls27_800256C0 .Ls27_800256E0 .Ls27_80025790 .Ls27_800257C8 .Ls27_80025834

   WHAT IT DOES. The +0xA step of the scene's 10-state ten-node effect. Every
   frame it first walks the eight halfwords at p+0x1A..p+0x28 adding the step
   at p+0x18 and folding each modulo 0x80, then bumps the two counters at
   p+0x10 and p+0x16, then dispatches on p+0xA, and every path ends in the
   shared `*(s16 *)(p + 0x14) = 0;'.
   State 0 seeds: zero both counters, set the step to 4, bump the state, clear
   the eight phase halfwords and the ten pointers at p+0x2C..p+0x50, call
   func_s27_800240EC, take the caster's facing octant out of its +0x2A angle
   and set the renderable white; falls into state 1.
   State 1 re-reads the caster's node, asks func_8003DE58 for the muzzle
   offset, writes the mover to the muzzle (dropping 0x40 instead when the slot
   has 0x8000), registers func_s27_80024DF4 with func_8004491C once (guarded
   by bit 0 of p+0xC), and -- only when the caster's +0x4 record has bit 0x80
   -- picks a target. With a locked-on actor at the caster's +0x60 it takes
   the three absolute axis deltas (the Z one offset by 0x10 when the actor's
   +0x1C has 0x40000), divides the largest by 32 to get a frame count in
   p+0x12, writes the three HALFWORD velocities at b+0xE/0x12/0x16 and bumps
   the state. Otherwise it WALKS UP TO EIGHT TILES along the octant with
   func_800A44E0 and func_800BCB04 and takes the last tile that was not
   blocked, is below 0x201 and is within 0x3F of the caster, builds a target
   vector on the stack, takes the same three deltas and frame count, writes
   the three WORD velocities at b+0xC/0x10/0x14 and sets the state to 8.
   States 2 and 8 integrate the halfword velocity and call
   func_s27_800241F8; 2 also plays func_800A56E0(0x300).
   State 3 re-seeds from the actor, writes the 0x10..0x70 phase ramp and
   builds the ten nodes with func_s27_8002443C.
   States 4 and 6 add 0x40404 / 0xFFFBFBFC to each node's +0xC colour; 6 also
   fires func_s27_80024050 and then releases all ten nodes.
   State 5 waits. State 7 is the kill: clear D_8008346C, set 0x8000 on the
   node and on D_800814A0. State 9 re-arms back to state 7.

   NO TWIN ANYWHERE. xsibs.py over ovl_dng_s27 (--min-words 18 --ratio 0.70,
   3366 landed functions) finds nothing for it, and at --min-words 500
   --ratio 0.30 it still finds nothing. dngtwin.py --unit ovl_dng_s27 (2035
   carved listings, 830 landed) reports nothing above 0.21 anywhere. The
   callee-set recipe does not reach it either: func_800A44E0 is the only rare
   symbol and its two landed callers (func_800A05A4, func_800A36B4 in
   csrc/ovl_dungeon_8009F644.c) are 139- and 91-word plain line walks.
   THE BODY ABOVE WAS DERIVED FROM docs/dng-parks/func_s14_80024AE4.c, the
   438-word six-state sibling in ovl_dng_s14 -- also parked, also on this
   residue. That park's measured facts were re-measured here and three of them
   hold on this body (see below); the rest of the shape is new work.

   FIVE MEASURED FACTS THAT TOOK THIS BODY FROM 482 TO 152. Each was
   re-measured on this body, not inherited.

     EVERY LOOP IS WRITTEN `base + i * stride', NOT AS A WALKING POINTER.
     The six counted loops all index off p: `*(s16 *)(p + 0x1A + i * 2)' and
     `*(s32 *)(p + 0x2C + i * 4)'. gcc then makes the giv `p + 2*i' (or
     `p + 4*i') and leaves 0x1A / 0x2C in the load's displacement, which is
     exactly what the target does -- `addiu $a1, $s3, 0xE' then
     `lhu $v0, 0x1A($a1)'. Written as the walking pointers the s14 park uses
     (`u = (s16 *)(p + 0xE); for (...; u--) u[0xD] = ...') gcc folds the
     constant into the base instead (`addiu $a1, $s3, 0x28' / offset 0) and
     every such loop also forces ONE pseudo for all six loops, so the whole
     callee-saved file shifts: 641 words, 254 aligned.

     func_s27_8002443C's THIRD ARGUMENT IS `(s16)(i * -0x19)', NOT A RAMP
     VARIABLE. The target holds the value PRE-SHIFTED -- `lui $s1, 0xFF1F'
     before the loop, `sra $a2, $s1, 16' at the call and
     `addu $s1, $s1, $v0' with `lui $v0, 0x190000' inside it. That is gcc
     strength-reducing `(i * -25) << 16' into its own biv. Written as a ramp
     variable (`g = -0xE1; ...; g += 0x19;') gcc keeps the plain value and
     sign-extends at the call (`li $s2,-225; sll; sra; addiu $s2,$s2,25'):
     162 aligned against 153, and 2 words shorter.

     THE STACK TARGET VECTOR IS REACHED THROUGH A POINTER. `tt = (u8 *)&targ;'
     and then `*(s16 *)(tt + 0x2)' / `*(s32 *)(tt + 0x0)'. The target keeps
     `$a2 = $sp + 0x10' live into the whole .390 block and addresses every
     field off it. Written as `targ.unk_00' / `*(s16 *)((u8 *)&targ + 0x2)'
     gcc addresses them off $sp directly (`lw $v0, 16($sp)'): 170 aligned
     against 162.

     THE m+0xA VALUE IS A `u16' LOCAL, THE b+0xA READ IS NOT CSE'd FROM IT.
     `zz = *(u16 *)(m + 0xA); *(s16 *)((u8 *)b + 0xA) = zz;' and the 0x8000
     arm is `*(s16 *)((u8 *)b + 0xA) = zz - 0x40;'. Without the local, the
     arm reloads m+0xA (`lhu' + `nop') because the earlier load's register is
     dead: 170 aligned against 162. With the local spelled `s16' the OTHER
     arm then CSEs `*(u16 *)((u8 *)b + 0xA)' out of it and loses the target's
     `lhu $v0, 0xA($s6)'.

     THE 0x10 Z OFFSET IS A SEPARATE STATEMENT, NOT `- (x - 0x10)'. Written
     `aa = *(s16 *)((u8 *)b + 0xA) - 0x10;' and then used. As one expression
     `*(s16 *)(r + 0xA) - (*(s16 *)((u8 *)b + 0xA) - 0x10)' the tree folder
     reassociates it to `+ 0x10 - x' and the target's `addiu $v1, $v1, -0x10'
     disappears from both the out[2] block and the b+0x16 division.

   EVERY ONE OF THE 152 REMAINING ROWS IS THE SAME REGISTER EXCHANGE, AND IT
   IS THE s14 PARK'S WINDOW 1 VERBATIM. Instruction selection, the switch,
   the jump table, the loop trip counts, the giv shapes and all nine arms'
   control flow agree. What differs is that the six abs blocks

       d = A - B; if (d < 0) { d = -d; } out[n] = d;

   put the difference in $v1 where the target puts it in $v0, and `r' (the
   actor record) in $a1 where the target puts it in $a2. THAT PART STILL
   HOLDS on the word-exact body -- 16 of the 139 rows are the $a1/$a2 swap on
   `r' alone, and the $v0/$v1 swap on `d' is the rest of the aligned-at-0
   cluster.

   WHAT DOES NOT HOLD IS THE NEXT SENTENCE, WHICH THIS PARK CARRIED FOR A
   WEEK. It read: "The six words of shortfall are all downstream of that: two
   of the arms' tails become cross-jumpable in this body and are not in the
   target, because cross-jumping needs two IDENTICAL insns and only matching
   registers give it them." It IS cross-jumping -- that half was right, and
   proved -- but only one of the two cross-jumps is about registers. The other
   three words are a **sched1 reorder with no register in it**, and because
   the claim bundled them the park spent its passes on the allocation instead
   of on the schedule. See the 2026-12-01 section.

   THE ARITHMETIC, FROM THE `-da' DUMP. probe.c.greg says `d' is pseudo 90,
   allocated to hard reg 3 ($v1), and `;; 90 conflicts: ... 2 29' -- it
   conflicts with $v0 and so cannot have it. The two operand temps are local-
   alloc quantities, and local-alloc.c's qty_compare_1 ranks on
   floor_log2(n_refs) * n_refs * size / (death - birth) DESCENDING, so with
   equal reference counts the SHORTER-LIVED operand is allocated first and
   takes $v0. The minuend is expanded first (expand_expr's `binop:' always
   does operand 0 then operand 1), so the minuend is the longer-lived one and
   loses $v0 to the subtrahend. The target has it the other way round, which
   means the target's RTL loads the SUBTRAHEND first -- and no spelling I
   found makes gcc expand operand 1 first. `d' conflicts with $v0 because the
   WALK branch keeps the next target component live in $v0 across `d's range;
   the two allocations are therefore coupled and cannot be fixed separately.

   EVERYTHING I MEASURED, ALL ON THIS BODY:

     this body (the park's body)                                 644 w, 152
     abs written `A - B' instead of `B - A' (abs is symmetric)    644 w, 153
     three separate temps for the walk branch's abs              643 w, 153
     the same, each temp also carrying its target component       644 w, 158
     ONE extra temp shared by all three walk abs blocks           645 w, 234
     `d' declared last of the locals                              644 w, 153
     `r' declared after `tt'                                      644 w, 153
     a separate `rr' for case 3's actor record                    644 w, 153
     `s16 out[4]' instead of `s16 out[3]'                         644 w, 153
     the abs as macro residue -- the ternary with the difference
       spelled out three times, `(x<0) ? -(x) : (x)'              661 w, 161

   The four declaration-order and variable-splitting spellings are INERT to
   the row, which is the same verdict the s14 park reached after twelve
   spellings on the same window: the exchange is not decided by the order or
   the number of the C variables. What has NOT been tried here, and is the
   next move, is forcing the subtrahend to be expanded first -- it needs a
   construct that makes operand 1 of the MINUS the one gcc reaches first, and
   `-(B - A)' is not it (fold rewrites `-(a - b)' to `b - a' before expand).

   RECONCILED PROTOTYPES. Three of this body's callees landed in the same unit
   after it was parked and their real signatures are now known, so the
   declarations below are the reconciled ones: func_s27_800241F8 RETURNS the
   node it allocated (`UnkNode *', not `void'), func_s27_8002417C takes the
   dispatcher's FOUR arguments and func_s27_80024DF4 takes four and returns
   `s32'. THE BODY WAS RE-MEASURED AGAINST THEM AND DID NOT MOVE: still 644
   words, 152 aligned differences, 436 unaligned.


   DISPATCHER PASS, 2026-11-23 (batch 12): abs() ON THE FIRST TWO DELTAS IS
   WORTH 7 ROWS, AND THIS PARK'S WINDOW IS THE SAME ONE func_s14_80024AE4 HAS.

   This park says its remaining 152 rows are one register exchange and are
   "the s14 park's unsolved window verbatim". Confirmed, and the same lever
   moves both. Five `d = A - B; if (d < 0) { d = -d; }' blocks here; all 32
   combinations measured, the interesting ones:

       this park's body, all five manual          644/650 words,  152
       abs() on blocks 0 and 1                    644/650 words,  145  <-- BEST
       abs() on 0, 1 and 3                        646/650 words,  151
       abs() on 0, 1, 2                           644/650 words,  155
       abs() on all five                          646/650 words,  155

   Blocks 0 and 1 are the x and y deltas against `r'; take those to
   `out[0] = abs(...)' / `out[1] = abs(...)' and leave the other three. The
   same pattern holds on the s14 park -- abs on x and y, manual on z -- which
   is the useful part: `abs' is two words (mips.md's in-place `abssi2' arm:
   `bgez' / real `nop' / `negu') where the manual block is three, so a
   substitution the target did not make shows up as a word short, and x and y
   are the two it did make in both bodies.

   NOT SOLVED, and the route this park proposed is closed. It suggests one
   permuter run or one `-da' experiment for both bodies at once, on the theory
   that the target's RTL loads the subtrahend first. The direct test of that
   is the operand swap -- `|A - B| == |B - A|' makes it free in the source,
   and `expand_expr's `binop:' expands operand 0 first -- and on the s14 park
   all eight swap combinations are inert or worse (53 -> 55, 55, 57), never
   better. So the exchange is not reachable by operand order in either body,
   and a permuter run would be searching the same closed space.

   A WARNING ABOUT MEASURING: the figure in a park header is `aligndiff.py's
   SUMMARY LINE (`built N words, target N words, K aligned differences'), not
   a count of its `R' rows. On this park the two metrics rank the candidates
   DIFFERENTLY -- R-rows alone prefer the 0,1,3 combination, which the real
   figure scores at 151 against the 145 that R-rows rank lower. I ranked this
   sweep the wrong way round before noticing.

   CROSS-JUMPING PASS, 2026-12-01: THE SIX WORDS ARE TWO CROSS-JUMPS, ONE OF
   THEM A SCHED1 REORDER, AND THE BODY IS NOW WORD-EXACT AT 650/139.

   THE LIVE BODY IS THE 2026-11-23 abs() BODY PLUS ONE INSTRUCTION-FREE
   `__asm__("")' AT THE END OF THE `else' ARM of the 0x40000 test that writes
   b+0x16. Two changes from what was parked:

     abs() on delta blocks 0 and 1          644/650, 152 -> 644/650, 145
     + __asm__("") at the end of that else  644/650, 145 -> 650/650, 139

   The abs() change is the 2026-11-23 sweep's own BEST, which had never been
   applied -- `parkresidue' still read 152 on 2026-12-01. It reproduced at 145
   first try. It is worth no words; it is only a row win.

   WHERE THE SIX WORDS WENT, READ OFF THE STREAM. Walk the aligndiff rows and
   take (target index - built index) at each: it is 0 up to built 234, +6 by
   built 247, and the rest of the body only wobbles (+9, +13, +10, +8) and
   comes back to +6. ALL SIX WORDS ARE IN ONE WINDOW, built 234..247 against
   target 234..253 -- the 0x40000 if/else that writes b+0x16 and the three
   stores that follow it. Target 20 words, this body 14. Split:

     arm1 (the -0x10 arm)   target 9 words,  built 6   -- 3 words
     arm2 + shared tail     target 8 words,  built 8   -- 0
     the  p+0xA/p+0x10/p+0x16 tail
                            target 3 words,  built 0   -- 3 words

   CROSS-JUMP (A), WORTH 3. The built arm1 ends `j +0x3c8' and 0x3c8 is arm2's
   `lh $v1, 0x12($s3)', so arm1 and arm2 SHARE
   [lh p+0x12, subu, div, mflo, sh b+0x16] and arm1 pays a `j'+delay to get
   there. The target shares nothing: its two arms differ at the divide,
   `div $zero, $v0, $a0' in arm1 against `div $zero, $v0, $v1' in arm2,
   because the target puts p+0x12 in $a0 and the subtrahend in $v1 in arm1 and
   swaps them in arm2. THIS one is the register exchange, as the park said.

   CROSS-JUMP (B), ALSO WORTH 3, AND IT IS NOT ABOUT REGISTERS AT ALL. The
   locked-on tail is `p+0xA = p+0xA + 1; p+0x10 = 0; p+0x16 = 0;'. From the
   `-da' dumps of this body (dump.sh, AZURE_SCRATCH set; insn uids are this
   body's), `.regmove' -- the last dump before sched1 -- has it in SOURCE
   order:

     insn 650  (set (reg:HI 301) (mem:HI (plus (reg/v:SI 80) (const_int 10))))
     insn 652  (set (reg:SI 302) (plus (subreg:SI (reg:HI 301) 0) (const_int 1)))
     insn 654  (set (mem:HI (plus (reg 80) (const_int 10))) (subreg:HI (reg 302) 0))
     insn 657  (set (mem:HI (plus (reg 80) (const_int 16))) (const_int 0))
     insn 660  (set (mem:HI (plus (reg 80) (const_int 22))) (const_int 0))

   and `.sched' -- immediately after sched1 -- has 657 and 660 HOISTED above
   652 and 654, into the load delay of insn 650:

     650, 657, 660, 652, 654

   That reordered five-insn sequence is BYTE-IDENTICAL to case 8's tail
   (`p+0x10 = 0; p+0x16 = 0; p+0xA = p+0xA + 1;', which sched1 reorders the
   other way to put its load first), so jump2's find_cross_jump matches all
   five and the locked-on tail collapses to a single `j' with 0 own words.
   The target's locked-on tail instead matches only THREE -- the three stores
   -- against case 9's `.Ls27_80025848' block (`p+0xA = 7; p+0x10 = 0;
   p+0x16 = 0;'), stops at `addiu $v0,$v0,0x1' vs `addiu $v0,$zero,0x7', and
   keeps `lhu $v0,0xA($s3)' / `j' / `addiu $v0,$v0,0x1' = 3 own words.
   So the target's sched1 did NOT make that hoist and this body's did. There
   is no register in either insn 657 or insn 660: both store `(const_int 0)'.
   THIS IS A SCHEDULE FAULT WEARING A CROSS-JUMP'S CLOTHES, and no amount of
   allocation work can reach it.

   WHY `__asm__("")' IS THE RIGHT PROBE AND WHY IT LANDS. jump.c:2676-2681:

     ... its own comment says: do not allow old-style asm or volatile
     extended asms to be accepted for cross jumping purposes, because an asm
     may be emitting an assembler pseudo-op and the STATIC order matters ...
     if (GET_CODE (p1) == ASM_INPUT || GET_CODE (p2) == ASM_INPUT || ...)
       lose = 1;

   An operand-less `__asm__("")' is an ASM_INPUT, emits no instruction, and
   sets `lose' at whatever point in the backward walk it sits -- so it is an
   EXACT, PLACEABLE cross-jump blocker, and it is also a sched1 barrier.
   jump_optimize is called with cross_jump nonzero at exactly ONE place,
   toplev.c:3690 (jump2), after both allocators; the other five calls pass 0.
   Minimum is 1 for a simplejump (jump.c:2188) and 2 for a conditional
   (:2151), so a single matching insn is enough to merge an unconditional arm.

   THE SWEEP, ALL ON THIS BODY, ALL abs()-ON-0-AND-1. `armN' names an
   `__asm__("")' placed in the 0x40000 if/else; `tail' names one placed among
   the three p+ stores; `ord' names a source reordering of those stores.

     abs on 0,1, nothing else (the 11-23 best)        644 w, 145
     asm at end of the `else' arm   <-- LIVE BODY     650 w, 139
     asm at end of the `if' arm                       650 w, 149
     asm after the p+0xA store in the tail            650 w, 141
     asm after the p+0x10 store in the tail           650 w, 141
     asm before the p+0xA store (split via `h')       649 w, 144
     asm at the very end of the tail                  651 w, 146
     asm at both arm ends                             652 w, 146
     asm in `if' arm AND asm in the tail              656 w, 148
     asm before the p+0xA store, no split             646 w, 143
     `aa' updated IN PLACE (two statements)           643 w, 145
     in place + asm at end of `else'                  649 w, 140
     in place + asm at end of `if'                    649 w, 146
     tail stores reordered 0x16,0x10,0xA (no asm)     648 w, 143
     tail stores reordered 0xA,0x16,0x10 (no asm)     648 w, 143
     tail stores reordered 0x16,0xA,0x10 (no asm)     648 w, 143
     tail stores reordered 0x10,0x16,0xA (no asm)     644 w, 145
     tail stores reordered 0x10,0xA,0x16 (no asm)     644 w, 145
     asm at end of `else' + in place + split tail     652 w, 141
     asm at end of `else' + split tail (no asm)       650 w, 139
     asm at end of `else' + tail reorders             651-652 w, 140-143

   [SUPERSEDED 2026-12-01 by the VOLATILE-DEPENDENCE PASS below: the window
   described here is now 9/8/3 and the three faults named here are all fixed.
   Kept because the per-fault prices are still the measurements.]
   THE LIVE BODY IS WORD-EXACT BY COMPENSATION, NOT BY SHAPE, AND THE NEXT
   AGENT SHOULD KNOW IT. With the asm at the end of the `else' arm the window
   is arm1 10 / arm2 10 / tail 0 = 20, against the target's 9 / 8 / 3 = 20.
   The three shape faults left in that window, each priced:

     arm1 carries ONE EXTRA `nop' (`lh $v0,0xA($s6)' / nop /
     `addiu $a0,$v0,-16'). The target has no nop because it updates the
     subtrahend IN PLACE -- `addiu $v1,$v1,-0x10' -- which lets the three
     loads bunch and fill each other's delays. Spelling `aa' as two
     statements (`aa = *(s16 *)((u8 *)b + 0xA); aa -= 0x10;') REPRODUCES THE
     TARGET'S ARM1 PREFIX EXACTLY (lh b+0xA, lh r+0xA, lh p+0x12, in-place
     addiu) and costs the word: 650 -> 649. It is the right spelling waiting
     for the other two faults to be fixed; keep it in mind, do not re-measure
     it alone.

     arm2 carries its own `j' + an unfilled delay, 2 words, because the tail
     has no code of its own to fall into. In the target arm2 falls through.

     the tail has 0 own words instead of 3.

   So the shape-correct body is: in-place `aa' (arm1 -> 9) + a blocked (A)
   (arm1 and arm2 unmerged) + a tail that cross-jumps EXACTLY THREE with case
   9 (tail -> 3, arm2 -> 8, falls through). 9+8+3 = 20. Everything but the
   last clause is in hand.

   WHY THE EXACTLY-THREE TAIL RESISTED. ** THE DIAGNOSIS IN THIS PARAGRAPH IS
   WRONG. IT IS REFUTED BOTH FROM SOURCE AND BY MEASUREMENT -- SEE THE
   VOLATILE-DEPENDENCE PASS BELOW. ** Kept verbatim because it is the claim a
   later session has to not re-derive:
   Putting the `__asm__("")' between the add and the store (`h = p+0xA + 1;
   asm; p+0xA = h;') DOES stop the sched1 hoist -- the dump order comes back
   to source order -- and it SHOULD leave the walk matching exactly the three
   stores. It matches only TWO: 649 w, 144, tail = [lhu, nop, addiu, j, sh].
   The third insn does not match because this body's `p+0xA' store is
   `(set (mem:HI ...) (subreg:HI (reg:SI 302) 0))' while case 9's `p+0xA = 7'
   store is `(set (mem:HI ...) (reg:HI 624))'. In the TARGET those two match,
   so the target's two stores have the same RTX form. THAT is the question to
   take next: what spelling of either site makes the increment's store and
   the `= 7' store the same shape to rtx_renumbered_equal_p? Candidates not
   yet measured: `*(u16 *)(p + 0xA) += 1' and friends at the increment site,
   and giving case 9's `7' an SImode origin so it stores a subreg too (case 9
   currently MATCHES the target, so price any change there against the whole
   body, not just this window).

   TWO THINGS THAT ARE NOW RULED OUT FOR THE TAIL. The three stores cannot be
   made to alias the p+0xA load from C: gcc 2.7.2's memrefs_conflict_p takes
   the same base pseudo with constant offsets 10, 16 and 22 and sizes 2, and
   `c >= 0 && xsize > c' is false for every pair, so no anti-dependence is
   ever created and sched1 is always free to hoist. And source reordering of
   the three stores buys 4 of the 6 words with no asm at all (648 w, 143) but
   cannot buy the shape, because whichever order you write, sched1 puts the
   load first and the result is case 8's sequence again.

   VOLATILE-DEPENDENCE PASS, 2026-12-01 (second pass of the day):
   650/134 AND THE 0x40000 WINDOW IS NOW SHAPE-EXACT AT 9/8/3.

   Verified first: the park as it stood re-spliced from pristine committed
   `csrc/ovl_dng_s27.c' at exactly 650 words / 139 aligned, and the window at
   arm1 10 / arm2 10 / tail 0 against the target's 9 / 8 / 3. Everything
   below was measured on an `onefunc.py' standalone that reproduces the unit
   byte for byte (650/139 baseline, canary interleaved between every batch,
   every canary read 650/139), and the final body was re-measured by
   re-splicing THIS park into a fresh pristine unit copy: 650 words, 134
   aligned, ovlverify 292 masked.

   THE WHOLE RESIDUE WAS ONE SCHEDULING FACT, AND THE PARK'S STATED CAUSE WAS
   NOT IT. Two independent refutations of "the two stores have different RTX
   forms, so rtx_renumbered_equal_p rejects the third insn":

     (1) FROM SOURCE. jump.c:4233-4287 -- rtx_renumbered_equal_p's FIRST
         branch is entered when EITHER side is a REG **or a SUBREG of a REG**,
         on both sides. It then compares only GET_MODE and the renumbered
         hard register (`reg_x == reg_y && word_x == word_y'), and
         reg_renumber is -1 for a hard reg so a post-reload
         `(subreg:HI (reg:SI 2 v0) 0)' and `(reg:HI 2 v0)' BOTH reduce to
         (2, word 0) and compare EQUAL. The subreg/reg difference cannot
         reject anything.
     (2) BY MEASUREMENT, in this very body. The WALK branch's tail
         (`p+0xA = 8; p+0x10 = 0; p+0x16 = 0;') cross-jumps THREE DEEP into
         case 9 in the same compilation -- `j $L104' with `li $2,8' in the
         delay slot and $L104 sitting on case 9's `sh $2,10($19)' -- and its
         store IS `(reg:HI 2 v0)' against case 9's. Giving case 9's `7' an
         SImode origin so its store becomes a subreg too is EXACTLY INERT
         (650 w, 139, unchanged) and does not move the locked-on tail either
         (653 w, 144 with the tail barrier, same as without the c9 change).

   WHAT IT REALLY WAS: sched1's PRIORITY, read off the `.sched' dump.
   Basic block 35 (`from 646 to 661'), the locked-on tail, five insns:

     ;; insn[ 649]: priority =    1   lhu  p+0xA
     ;; insn[ 651]: priority =    2   addu +1
     ;; insn[ 653]: priority =    2   sh   p+0xA
     ;; insn[ 656]: priority =    1   sh   p+0x10 = 0
     ;; insn[ 659]: priority =    1   sh   p+0x16 = 0
     ;; ready list at T-2: 653 (2) 656 (1) 659 (1), now 653 659 656

   sched.c schedules BACKWARD, T-1 first, and at T-2 it takes the highest
   priority in the ready list. priority() (sched.c:1455) accumulates
   `priority(pred) + insn_cost(pred) - 1' over LOG_LINKS, so only a LOAD
   (cost 2) raises it: the lhu/addu/sh chain prices at 2 and the two
   constant stores, which have NO LOG_LINKS AT ALL, price at 1. So `sh p+0xA'
   is always taken at T-2 and the two zero stores always land in the load's
   delay -- forward order [lhu, sh0x10, sh0x16, addu, sh0xA], which is
   byte-identical to case 8's tail, so jump2 merges all five and the block
   keeps 0 own words. THIS IS INDEPENDENT OF THE SOURCE ORDER OF THE THREE
   STATEMENTS, which is why all five reorderings in the table above failed,
   and it is why no barrier can fix it: a barrier insn placed between the add
   and the store stops the hoist but then STOPS THE CROSS-JUMP WALK at two,
   and it also eats the load-delay fill (a real `nop', +1 word) and takes the
   `j''s delay slot, so even a three-deep merge would leave FOUR own words.

   THE FIX IS A DEPENDENCE, NOT A BARRIER. The three stores need memory
   dependences on each other so sched1 cannot reorder them at all; then the
   emitted order is the source order [lhu, addiu, sh0xA, sh0x10, sh0x16], the
   backward walk matches case 9's three stores exactly and stops at
   `addiu $v0,$v0,1' vs `addiu $v0,$zero,7', and the load-delay gap is filled
   by the `j' that cross-jumping creates. sched.c's output_dependence (and
   true_/anti_dependence, all three the same shape at sched.c:852/880/902)
   SHORT-CIRCUITS TO CONFLICT on `MEM_VOLATILE_P (x) && MEM_VOLATILE_P (mem)'
   BEFORE memrefs_conflict_p is consulted. So spelling all three stores
   `volatile' buys the dependence with NO INSN AT ALL:

     *(volatile s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
     *(volatile s16 *)(p + 0x10) = 0;
     *(volatile s16 *)(p + 0x16) = 0;

   It has to be ALL THREE. `volatile' on only the two zero stores leaves
   `sh p+0xA' independent and measures 644 w, 145 -- the pre-asm baseline.

   THIS IS A NEW CATALOGUE ENTRY AND IT IS THE CONVERSE OF ONE ALREADY THERE.
   docs/matching-levers.md:44312, "`read_dependence' NEEDS *BOTH* MEMREFS
   VOLATILE", concludes that "marking one read `volatile' does not pin it
   against the others". That is right for READS -- read_dependence
   (sched.c:825) is nothing but the conjunction. For STORES it inverts:
   output_dependence (sched.c:895) tests
   `MEM_VOLATILE_P (x) && MEM_VOLATILE_P (mem) || (memrefs_conflict_p ...)',
   so making a WHOLE GROUP of stores volatile pins them in source order
   against each other for free, whatever their offsets, and that is the only
   way found to stop sched1 reordering provably-disjoint constant stores.
   Suggested title: VOLATILE PINS STORES AGAINST EACH OTHER BUT NOT READS --
   output_dependence SHORT-CIRCUITS BEFORE memrefs_conflict_p.
   A SECOND NEW ENTRY, from the same pass: rtx_renumbered_equal_p
   (jump.c:4233) TREATS `(subreg:HI (reg:SI N) 0)' AND `(reg:HI M)' AS EQUAL
   when both renumber to the same hard register, so a subreg/reg difference
   is NEVER a reason a cross-jump stops. A park claimed it was, for a week.

   AND THE in-place `aa' SPELLING NOW PAYS, WHICH IS THE PAIRED-CHANGE SHAPE.
   The park already knew `aa = b+0xA; aa -= 0x10;' reproduces the target's
   arm1 prefix exactly and cost a word alone (650 -> 649). With the volatile
   tail it is worth 7 ROWS and is free: the tail's +3 and arm2's -2 pay for
   arm1's -1. Neither change reaches 134 without the other.

   THE SWEEP, ALL ON THE 650/139 BODY, CANARY-INTERLEAVED:

     the park's own body (baseline)                   650 w, 139
     volatile x3 + in-place aa + else-arm asm         650 w, 134  <-- LIVE
     volatile x3 + else-arm asm                       651 w, 141
     volatile x3, no asm                              647 w, 141
     volatile x3 + in-place aa, no asm                646 w, 141
     volatile on the two zero stores only             644 w, 145
     case 9's `7' given an SImode origin (alone)      650 w, 139  (inert)
     tail split via fresh `s32' + asm before store    653 w, 144
     tail split via fresh `u16' + asm before store    653 w, 144
     tail split via fresh `s16' + asm before store    653 w, 144
     tail split via `h' + asm before store            653 w, 144
     asm after the p+0xA store                        654 w, 145
     tail DUPLICATED into both arms, no asm           648 w, 145
     tail duplicated into both arms + else-arm asm    650 w, 139  (inert)
     tail duplicated + in-place aa, no asm            647 w, 142
     tail duplicated + in-place aa + else-arm asm     649 w, 140
     (control) the if/else rebuilt verbatim + asm     650 w, 139  (inert)
     (control) the if/else rebuilt verbatim, no asm   644 w, 145

   TWO OLDER FIGURES RE-MEASURED AND BOTH REPRODUCE EXACTLY, so the tables
   above them are trustworthy on this body: the 2026-11-23 "abs() on blocks 0
   and 1" best reads 644 w, 145 again (the two `no asm' controls), and the
   2026-12-01 "asm at end of the `else' arm" live body reads 650 w, 139 again.

   TAIL DUPLICATION IS NOT THE ANSWER BUT IT IS INSTRUCTIVE: putting a copy
   of the three statements in each arm does fix arm2 (10 -> 8, it no longer
   needs a `j'+delay to reach the tail) but sched1 still hoists inside each
   arm's bigger block, so both copies still merge five-deep into case 8's
   tail. The `volatile' route gets arm2's two words for free, because once
   the tail owns three words arm2 FALLS THROUGH into it exactly as the target
   does.

   THE ELSE-ARM `__asm__("")' IS STILL LOAD-BEARING and still a cross-jump
   blocker for (A): without it arm1 and arm2 merge and arm1 collapses to 6
   words (647 w, 141). Its placement is still the whole value.

   [SUPERSEDED 2026-12-01 by the OPERAND-ORDER, NAME-SPLIT and LEADS-PRICED
   sections below. The body is 61 rows now, the "register exchange" was the
   SOURCE ORDER of the subtraction, lead (a) is refuted by measurement
   (654 w/98 and 651 w/100 as single changes), lead (b) is satisfied and its
   explicit forms are inert, and lead (c) was the component store split. Kept
   because the row profile and the delta-profile reading below are still the
   method, and because the three leads' own wording is the claim a later
   session must not re-derive.]
   WHAT IS LEFT, 122 ROWS: MOSTLY THE REGISTER EXCHANGE, PLUS ONE REAL ORDER
   FAULT. The park's old "every remaining row is the same register exchange"
   is NOT true any more -- see leads (a)-(c) below, which are about values and
   positions, not registers.
   Walking the aligned rows and taking (target index - built index): 0 to
   built 177, then local wobbles that all return to 0 -- +-1 at 178..212 (the
   abs blocks), +1 at 286..321 (the D_8006CCD8/D_8006CCE8 index pairs),
   and ONE real excursion at built 336..349 / target 339..353 (deltas
   3, 4, 7, 4) in the `(bx << 16) >> 10' stack-target construction, which
   comes back to 0 by built 580. The 0x40000 window contributes NO rows of
   position at all any more -- the profile is flat from built 234 to 286.
   Row kinds: 74 R, 18 +, 16 -, 14 X.
   So the next move is either the $v0/$v1-and-$a1/$a2 exchange the park has
   always named, or the built 336..349 transposition, which is the only place
   left where the two streams disagree about ORDER rather than about
   registers.

   THREE UNMEASURED LEADS IN THAT 336..349 BLOCK, all read off the listing and
   NONE of them tried yet. They are about the stack-target construction
   (`tt = (u8 *)&targ' and the three `tt + 0x2/0x6/0xA' stores):

     (a) THE TARGET KEEPS A SECOND STACK POINTER. Target 337 is
         `addiu $a3, $sp, 0x12' -- the address of `targ + 2' -- computed
         before the first store and alongside the `$a2 = $sp + 0x10' the park
         already knows about. This body computes no such thing. That is the
         shape of a SEPARATE `s16 *' walking pointer over the three halfword
         fields, e.g. `s16 *tv = (s16 *)(tt + 0x2);' with the stores spelled
         `tv[0] / tv[2] / tv[4]'. Price it against the whole block.

     (b) THE TARGET DOES NOT RELOAD WHAT IT JUST STORED. Right after
         `sh $a1, 0x2($a2)' the target has `sll $a1,$a1,16 / sra $a1,$a1,16'
         (targets 347, 348) -- it sign-extends the value still in the
         register. This body re-reads the slot with `lh' for the following
         `d = b+0x2 - tt+0x2'. So the target's source almost certainly holds
         that component in a LOCAL and subtracts the local, not the memory.

     (c) THE TARGET READS D_8006CCD8/D_8006CCE8 WITH `lh' AND THIS BODY WITH
         `lhu' (built 337 and 350 against targets 341 and 354), inside the
         stack-target block only -- the walk loop's reads agree. The source
         here is already `*(s16 *)(k + (s32)D_8006CCD8)', so the sign
         extension is being folded away because `(x + 1) << 5' truncated to
         HImode cannot see it. This is the "A SECOND SET IS WHAT KEEPS A SIGN
         EXTENSION ALIVE" family (leverindex.py --grep "SIGN EXTENSION");
         the three entries to read first are
         `A SECOND SET IS WHAT KEEPS A SIGN EXTENSION ALIVE' (:30304),
         `A WIDE `s32' TEMPORARY KEEPS A SIGN EXTENSION force_to_mode WOULD
         OTHERWISE DELETE' (:30032) and
         `AN `s16' LOCAL WHOSE WIDENING IS ITS OWN STATEMENT PUTS THE SIGN
         EXTENSION AT THE JOIN' (:28501).
         (a), (b) and (c) may well be ONE change -- naming the component.

   SWEEPS RE-RUN THREE TIMES, AND THEY COMPOSED TWICE. Every earlier sweep
   negative in this park was scoped to a different body, so all five were
   re-run after each change until all five came back empty:

     cycle 1, on 134:  devsweep  134 -> 124   `if (aa)' duplicated arm
                       widthsweep             a WRONG find, see below
                       refsweep               CRASHED, see below
                       stmtsweep, partsweep   empty
     cycle 2, on 124:  refsweep  124 -> 122   `i++/i--' before `if (e != NULL)'
                       widthsweep             the same WRONG find
                       devsweep, stmtsweep, partsweep   empty
     cycle 3, on 122:  ALL FIVE EMPTY -- including widthsweep, which no longer
                       even proposes the `e' change, so that "find" was a
                       coincidence of the 134/124 bodies and not a lever.

   Both finds were verified serially, with a baseline canary measured
   immediately before and after each, every canary reading the body's own
   figure. Both are devices with no instruction: the word count stays 650.

   THE `if (aa)' DEVICE PASSES THE DEFINITELY-ASSIGNED GATE, which devsweep
   cannot check. It sits in the locked-on branch, after the 0x40000 if/else
   that writes b+0x16 -- and `aa' is assigned in BOTH arms of that test, which
   is unconditional on every path reaching the device. (Two of three such
   finds on func_800ADE74 read an uninitialised local; this one does not.)
   It is worth 10 rows and it is what makes arm2 register-exact.

   refsweep CRASHED IN ITS OWN ERROR PATH -- A TOOL DEFECT, NOT A PARK ONE.
   `tools/decomp/refsweep.py:237-238' prints
   `"%s: standalone measures %d/%d against the unit's %d/%d -- NOT using it"'
   with only `(orows, ow, rows, w)' -- FIVE conversions, FOUR arguments, `func'
   missing -- so when the standalone does NOT reproduce the unit it dies with
   `TypeError: not enough arguments for format string' instead of falling back
   to sweeping the unit. That branch had evidently never fired before. The fix
   is `% (func, orows, ow, rows, w)'. NOT APPLIED HERE: tools/decomp is shared
   and other agents were running sweeps out of it at the time.
   What made the branch fire was MY OWN concurrent measuring during the sweep,
   which is the hazard the brief names; re-run serially it read the base
   correctly and found the 2-row pair.

   widthsweep REPORTS A 1-ROW FIND THAT IS WRONG, AND IT IS WRONG ON
   SEMANTICS, NOT ON SCORE -- DO NOT APPLY IT. It proposes `u8 *e' -> `s32 *e'
   in case 6's release loop, and reported 133 rows / 650 words "verified
   against the real unit". `e' is only used as `*(s16 *)(e + 0x1E)', so
   changing its pointee scales the offset by 4: the body then emits
   `lhu $v0, 120($v1)' / `sh $v0, 120($v1)' where
   asm/nonmatchings/ovl_dng_s27/func_s27_80024E64.s:645 and :649 have
   `lhu $v0, 0x1E($a0)' / `sh $v0, 0x1E($a0)'. Re-measured here the same
   change reads 650 w, 138 -- not 133 -- so its row figure does not even
   reproduce; but the offset is the reason to reject it either way. This is
   the devsweep/permuter gate-2 class arriving from WIDTHSWEEP, which the
   park/brief notes had only ever recorded for the other two tools.

   THE JUMP TABLE IS UNCHANGED. `$L183' in the generated `.s' is still ten
   `.word's behind `.align 3' in `.rdata', same ten labels in the same order
   as `jtbl_s27_80024028', case 0 and case 1 distinct with case 0 falling
   through. Nothing in this pass adds rodata, so its offset cannot have moved.

   OPERAND-ORDER PASS, 2026-12-01 (third pass of the day): 650/108, AND THE
   "UNSOLVABLE REGISTER EXCHANGE" WAS THE SOURCE ORDER OF THE SUBTRACTION.

   Verified first: the park as it stood re-spliced from pristine committed
   `csrc/ovl_dng_s27.c' at exactly the stated 650 words / 122 aligned, with
   the 0x40000 window still 9/8/3 against the target's 9/8/3, instruction-for-
   instruction identical across built 232..253. Everything below
   was measured on an `onefunc.py' standalone that reproduces the unit (650/122
   baseline; devsweep independently confirmed `standalone agrees (108 rows, 650
   words)' on the final body), with a baseline canary measured before and after
   every batch; every canary read its body's own figure.

   THE BODY IS NOW 650 WORDS / 108 ALIGNED, STILL WORD-EXACT. Three changes,
   each priced alone and together:

     the park's own body (baseline)                   650 w, 122
     L0 operand swap `r - b' alone                    650 w, 120
     L1 operand swap `r - b' alone                    650 w, 120
     L0 + L1                                          650 w, 118
     + three `s32' component locals c0/c1/c2          650 w, 116
     + `abs()' on walk blocks 0 and 1, and the
       locked-on 0x40000 arm written in-place/swapped  650 w, 108  <-- LIVE

   (1) THE MINUEND OF EVERY `abs' DIFFERENCE IS THE OTHER OBJECT, NOT `b'.
   This park has said since 2026-11-23 that its remaining rows were one
   register exchange, that `d' is pseudo 90 which conflicts with $v0, and that
   "no spelling I found makes gcc expand operand 1 first". The answer was never
   to make gcc expand operand 1 first -- it was to WRITE THE OPERANDS THE
   OTHER WAY ROUND, which `abs' makes free. Read off the listing:

     target 153/154  lh $v1,0x2($s6)  / lh $v0,0x2($a2)  / subu $v0,$v0,$v1
     this body       lh $v0,2(s6)     / lh $v1,2(a2)     / subu $v0,$v0,$v1

   i.e. the target puts `b + 0x2' in $v1 and `r + 0x2' in $v0 and computes
   `r - b'; the park's body had them exactly swapped because it was written
   `b - r'. `out[0] = abs(*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2));' and
   the same for 0x6 are 2 rows each, 4 together. THE OLD TABLE ENTRY "abs
   written `A - B' instead of `B - A' (abs is symmetric) 644 w, 153" IS A
   STALE NEGATIVE: it was measured on the 152-row pre-abs() body.
   The same swap on the three WALK-branch differences (`tt - b') is EXACTLY
   INERT alone (650 w, 122 for each of W0/W1/W2 and for all three together),
   and the locked-on 0x40000 arm's swap is inert alone too -- it only pays
   paired with the in-place `aa' (see (3)).
   It also fixes the park's OTHER long-standing claim for free: `r' is now in
   $a2 where the target has it, so the 16 `$a1/$a2 on r' rows are gone.

   (2) EACH STACK-TARGET COMPONENT IS AN `s32' LOCAL, AND ITS STORE IS A
   STATEMENT OF ITS OWN -- WHICH IS THE WHOLE OF LEADS (b) AND (c).

     k = ...;  c0 = ((s32)(bx << 16) >> 10) + ((*(s16 *)(k + D) + 1) << 5);
     *(s16 *)(tt + 0x2) = c0;

   Worth 2 rows (118 -> 116) and, more importantly, it removes TWO of the four
   opcode faults at once. Inside one big `*(s16 *)(tt + 0x2) = <expr>;'
   statement the whole RHS is truncated to HImode, `force_to_mode' rewrites
   the `sign_extend' of the table read away, and both reads come out `lhu'
   where the target has `lh' (lead (c) -- and the park's guess at the cause,
   "`(x + 1) << 5' truncated to HImode cannot see it", was right). Splitting
   the store off keeps the `lh'. It ALSO removes the extra `lhu' reload of
   out[0] before `p+0x12 = out[0]' (lead (b)): with the component named, cse
   keeps the difference in a register across the three abs blocks and the
   target's `sh $a1,0x12($s3)' is reproduced.
   LEAD (a) WAS A MISREADING AND SHOULD NOT BE CHASED. Target 337's
   `addiu $a3, $sp, 0x12' is NOT a walking store pointer over the three
   halfword fields: it is the GIV BASE of the `for (i = 1; i < 3; i++)' max
   loop, which reads `out[i]' at `0x18($a3)' and bumps `addiu $a3,$a3,0x2'
   (target 397). `$sp + 0x12 + 0x18' is `&out[1]'. THIS BODY ALREADY EMITS
   THAT SHAPE -- `addiu a0,sp,18' / `lh v1,24(a0)' / `addiu a0,a0,2' -- with
   plain `s16 out[3]'; the SAME shape appears in the locked-on branch
   (target `addiu $a0,$sp,0x12' at 8002515C) where there is no `tt' at all,
   which is the proof it is not about `tt'. The only fault there is POSITION:
   the target emits the giv init and `i = 1' at the TOP of the big block and
   this body at the bottom (see (4)).
   Component-naming variants measured, all on the 118-row body:
     three `s32' c0/c1/c2, store split, diff from memory  650 w, 116  <-- kept
     the same, diff spelled `(s16)cN - b'                 650 w, 116  (same)
     c0/c1/c2 ALSO carrying the difference (one name)     650 w, 124
     three `s16' components                               653 w, 140
     components + three separate diffs d0/d1/d2           650 w, 121
     three separate diffs d0/d1/d2, no components         650 w, 121
     `d0' for out[0] only                                 649 w, 120

   (3) `abs()' ON THE WALK BRANCH IS A BLOCK-STRUCTURE LEVER, AND IT ONLY PAYS
   PAIRED WITH THE IN-PLACE `aa'. `abs()' is ONE RTL insn whose template
   carries its own branch, so it does NOT split the basic block; a hand
   `if (d < 0) { d = -d; }' does. Four of the measured combinations:

     Wabs on 0 alone                                  650 w, 118
     Wabs on 0 and 1                                  651 w, 115
     Wabs on 0, 1 and 2                               652 w, 119
     Wabs 0,1 + locked-on arm in-place+swapped        650 w, 108  <-- LIVE
     Wabs 0,1 + locked-on arm in-place (no swap)      650 w, 108  (same)
     Wabs 0,1 + locked-on arm swapped (no in-place)   651 w, 115
     Wabs 0,1 + locked-on `out[2] = abs(d)'           652 w, 113
     Wabs 0,1,2 + locked-on in-place+swap             651 w, 115
     Wabs 0,2 + locked-on in-place+swap               650 w, 110
     Wabs 1,2 + locked-on in-place+swap               650 w, 130

   The in-place `aa' in the FIRST 0x40000 test (the one computing out[2], not
   the b+0x16 one the park already fixed) is what makes the two arms share the
   `subu': the target's arm1 is [lh b+0xA, lh r+0xA, j, addiu $v1,$v1,-0x10]
   and falls into a SHARED `subu $v0,$v0,$v1', 8 words for the pair, where the
   park's body had its own `subu' in arm1's delay slot, 9 words. Alone it is
   one word SHORT (649 w, 115); with `abs()' on the walk blocks it is free.
   mips.md's `abssi2' HAS TWO ARMS AND ONLY ONE OF THEM IS 3 WORDS OF `bgez /
   nop / negu': the in-place arm (dest == src). When dest != src it emits
   `bgez %1 / move %0,%1 / negu %0,%1'. This body takes the dest != src arm
   (`move a1,a0' in the slot where the target has `nop') and every attempt to
   force the in-place arm -- `d = ...; d = abs(d); out[i] = d;' and the merged
   `cN = abs(cN);' form -- measures WORSE:
     W0 in-place-abs via `d'                          651 w, 130
     W1 in-place-abs via `d'                          650 w, 108  (inert)
     W2 in-place-abs via `d'                          651 w, 119
     all three in-place-abs via `d'                   652 w, 133
     all three in-place-abs, merged with cN           651 w, 127
     W0 only, in-place-abs merged with c0             650 w, 143

   (4) WHAT IS LEFT IS TWO WORDS AND ONE POSITION, AND ALL THREE ARE NAMED.
   An opcode histogram DECODED FROM THE INSTRUCTION WORD (folding `li' into
   `addiu', `move' into `addu' and `negu' into `subu' separately -- do NOT
   count them together, the fold hides the signal) reads, on the live body,
   exactly two entries:

     lui   built 19  target 20   delta -1
     nop   built 75  target 74   delta +1

   and NOTHING else. Every other mnemonic matches. So the instruction content
   is two words from identical and the 108 rows are position and register.
   The two faults, each localised to one instruction:

     * target 255 (0x80025260) is `lui $v0, (0x80070000 >> 16)' in the WALK
       LOOP'S PREHEADER, in the load-delay slot of `lw $v1,0xC($s1)', and it
       is DEAD -- the loop's first insn `sll $v0,$s4,16' at .Ls27_80025274
       clobbers $v0. splat prints it as a raw constant rather than `%hi(...)'
       because an unpaired `lui' cannot be matched to a symbol; 0x8007 is the
       %hi of both D_8006CCD8 and D_8006CCE8. It is a loop-invariant `(high)'
       that loop.c hoisted and that cse-after-loop then re-materialised inside
       the loop (all four in-loop address pairs are complete in BOTH streams),
       leaving the hoisted one dead. This body has a `nop' there.
     * target 560 (0x80025724) is `addu $a2, $s7, $zero' -- a COPY of `q' --
       in the delay slot of case 6's `bnez', consumed once by
       `lw $a0, 0x60($a2)'. This body has a `nop' there and reads
       `lw a0,0x60(s7)' directly.

   THEY CANCEL, which is why the body is word-exact: this body also FILLS two
   delay slots the target leaves as `nop' (the `move a1,a0' of the non-in-place
   `abssi2' at target 368, and `li s0,1' at target 382). So the park is
   word-exact by compensation at the OPCODE level now, not at the window level
   -- say so to the next agent.
   A body with ZERO extra instructions exists and is TWO WORDS SHORT: the live
   body plus `d0' for out[0] plus the in-place `aa' reads 648 w / 116 with the
   histogram `lui-1 move-1' and nothing else -- a strict subset of the target.
   It is kept here as the shape-correct reference, not as the live body,
   because `refsweep's ranking key prefers word-exact.

   SPELLINGS MEASURED FOR THOSE TWO WORDS, ALL NEGATIVE:
     cancelled pair on q/p/i/m/n/e/t before case 6's call   inert, or 167/224
       rows for q and p (both are heavily referenced; a pair moves everything)
     `do { } while (0)' around case 6's call                +2 rows
     `t = q;' / `e = q;' / `m = q;' then `*(u8**)(X+0x60)'  inert or +2
     `p[0x9]' spelled `*(u8 *)(p + 0x9)'                    inert
     cancelled pair on tx/ty/bx/by/i/m/k/q/n/p before the
       walk `do'                                            inert, or worse
     table read as `*(s16 *)((s32)D_8006CCD8 + k)' (loop)   inert
     the `if (aa)' duplicated arm REMOVED                    650 w, 121
     locked-on arm2 without `aa' (`d = r+0xA - b+0xA')      651 w, 127
     the same with the device moved to d/r/q/n/m/out[0]/zz  120..138 rows
   The `if (aa)' device is therefore STILL LOAD-BEARING on this body and worth
   13 rows, not 10. Its definitely-assigned gate still holds: `aa' is assigned
   in both arms of the first 0x40000 test, which is unconditional on every path
   that reaches it.

   THE REMAINING POSITION FAULT, worth roughly 8 rows: in the target the big
   block from .Ls27_80025390 to 0x80025468 is ONE basic block (all three walk
   abs are single `abssi2' insns) and sched1 floats `addiu $s0,$zero,0x1'
   (i = 1) and `addiu $a3,$sp,0x12' (the out[] giv init) to the TOP of it
   (targets 331 and 337). In this body the third abs is a hand-written
   `if (d < 0)', which splits the block, so those two insns stay at the bottom
   (built 379 and 381) and reorg uses them to fill the abs delay slots. Making
   the third one `abs()' too un-splits the block but costs a word and 7 rows
   (651 w, 115). That trade is the next thing to attack: find the word
   elsewhere FIRST, then re-measure Wabs012.

   ROW PROFILE OF THE LIVE BODY: 70 R, 15 `+', 14 `-', 9 X. By index/50:
   150:14  200:5  250:6  300:32  350:25  400:1  450:6  500:2  550:17.
   The 550+ cluster is almost all DERIVATIVE: five `bnez $v0, .Ls27_80025854'
   rows whose target label is the SAME absolute address in both streams and
   whose encoded offset differs only because the branch sits two words earlier
   -- they close when the two missing words land, and must not be counted as
   independent faults.
   The target's register map, for the next cross-value-merge read:
     $s7 q   $s3 p   $s6 b   $s1 n   $s0 i   $s4 tx   $s5 ty   $fp bx
     $a2 r (locked-on) AND tt (walk) -- disjoint, shared, and this body now
       agrees
     $a3 the out[] giv (walk)   $a0 the out[] giv (locked-on)
     $a1 = component0 AND difference0 (walk), $a0 = component1 AND
       difference1, $v0 = component2 AND difference2 -- i.e. the target merges
       each component with its own difference, three distinct registers. This
       body merges component0/difference0 in $a0 but puts difference1 and
       difference2 BOTH in $v1. Every spelling tried to split them (above) is
       a regression; this is where the 32 rows at index 300-349 live.


   NAME-SPLIT PASS, 2026-12-01 (same third pass): 650/104 -> 650/68, AND THE
   LEVER IS ONE SENTENCE -- EVERY VALUE SITE WANTS ITS OWN NAME.

   This is the biggest single lever ever found on this body and it is pure
   plain C: take a local that is written at several INDEPENDENT sites and give
   each site a name of its own. `partsweep' structurally cannot find it (it
   groups sites by the EXPRESSION assigned and never splits a group), and
   `refsweep'/`devsweep'/`stmtsweep'/`widthsweep' do not vary the partition at
   all. All of it was read off the residue: the target uses a DIFFERENT hard
   register at each site where this body used one.

     base after the operand-order/abs pass            650 w, 108
     locked-on out[2] difference gets its own `dl'    650 w, 104   (-4)
     the two component `k' sites get `k2'             650 w,  87   (-17)
     the walk loop's second `k' site gets `k4'        650 w,  94   (-10)
     k2 + k4 together                                650 w,  74
     + the walk branch's node pointer gets `mm'       650 w,  73   (-1)
     + the walk loop's first `k' site gets `k5'       650 w,  68   <-- LIVE

   The shared `k' was the whole of it: in the `.lreg' dump one `k' is
   "used 23 times across 36 insns" and takes $a1 for the entire function,
   while the target recomputes a fresh temp at each of the four
   `*(s16 *)(p + 0xE) * 2' sites. Splitting case 3's `k' as well, or splitting
   the two component sites into k2 AND k3, are both EXACTLY INERT (650/68) --
   once only one site is left on a name there is nothing more to win.

   `mm' IS WORTH MORE THAN ITS ROW: on the 104-row body, `mm' alone takes the
   opcode histogram to EMPTY -- every mnemonic count equal to the target's --
   where `m' reads `lui-1 nop+1'. So the walk branch's extra pointer pseudo is
   what makes gcc (a) hoist a loop-invariant `%hi' into the walk-loop
   preheader, which is the target's dead `lui $v0, 0x8007' at 0x80025260, and
   (b) emit the `addu $a2, $s7, $zero' copy of `q' in case 6 at 0x80025724.
   Both of those were named as "unexplained target-only instructions" in the
   pass above; `mm' explains and produces them. `k2' then takes them away
   again (histogram back to `move-1 nop+1') while buying 13 rows, so the live
   body keeps k2 and accepts the two-fault histogram:

     mm alone (no k2/k4/k5)                  650 w, 103, histogram EMPTY
     mm + k4                                 650 w,  93, histogram EMPTY
     mm + k2 + k4 + k5  <-- LIVE             650 w,  68, `move-1 nop+1'
     the live body with k2 folded onto an
       existing name (x / aa / d / dl / ...) 650 w, 85..98, histogram EMPTY

   SO THERE IS A ZERO-OPCODE-FAULT BODY AT 93 ROWS AND A 68-ROW BODY WITH TWO
   CANCELLING FAULTS, and the next agent should know both exist. Ranking by
   `aligndiff's summary line takes 68. If a later change makes the `move' and
   the `lui' appear for a different reason, re-measure `mm + k4' first.

   SPLITS MEASURED AND REJECTED, ALL ON THE 68-ROW BODY unless noted:
     case 3's `r' -> `rr'                              650 w, 73
     case 3's ramp-loop `i'                            650 w, 73
     the head loop's `i'                               650 w, 73
     case 4's loop `i' / case 6's loop `i'             650 w, 74 each
     case 6's release-loop `i'                         651 w, 73
     the locked-on max loop's `i'                      650 w, 89  (on 73)
     the walk max loop's `i'                           650 w, 83  (on 73)
     case 0's two loops' `i'                           650 w, 82  (on 73)
     the walk loop's counter `i'                       650 w, 139 (on 73)
     case 3's node-loop `i' / case 1's `m' / case 4's
       and case 6's `t' / the walk `x' / `n' / `zz'    650 w, 68  (inert)
     the walk out[2] difference renamed `dw'           650 w, 68  (inert --
       with `dl' taken it is already the only user of `d')
     the b+0x16 block's `aa' -> `ab'                   650 w, 112 (on 104)
     the walk out[2] difference folded onto c2 / k /
       x / aa / dl                                     650 w, 128/111/108/114/108
   So the splits that pay are exactly the ones where the target's register
   DIFFERS between the two sites; splitting a loop counter, whose register the
   target also shares, is a regression every time. THAT is the discriminator.

   ALSO MEASURED AND INERT ON THE 68-ROW BODY -- do not re-run these:
     declaration order of every scalar local, each moved to 5 positions
       (nothing in this body is spilled except `by', so `alter_reg' never
       sees them); but `s16 out[3]' BEFORE `UnkVec targ' is 650/119, because
       it moves the frame and with it the out[] giv's 0x18 displacement
     `aa'/`dl'/`k2'/`c2' declared `s16' instead of `s32'  656/81, 651/71,
       652/74, 650/68
     `*(s16 *)((s32)D_8006CCD8 + k)' and `*(s16 *)((u8 *)D_8006CCD8 + k)' at
       every table-read site, all four sites and singly                inert
     the max loop written `while' or `do ... while'                    inert
     `i = 1;' hoisted above the three walk abs blocks       651 w, 113
     `p[0x9]' as `*(u8 *)(p + 0x9)'                                    inert
     a fresh `u8 *qq = q;' in case 6, declared first or last            inert
     `e6 = *(u8 **)(q + 0x60);' then `func_s27_80024050(e6, ...)'       inert
   devsweep on the 108-row body: "no wrapper helps" -- 3926 candidates, empty.

   WHERE THE 68 ROWS ARE. Four clusters, and all four are register names:
     * the locked-on 0x40000 arm, 11 rows: `aa' is in $a1 where the target has
       it in $v1, and `dl' in $v1 where the target has $v0.
     * the b+0x16 divide, 5 rows: the same `aa' $a1/$v1, plus `p+0x12' in $v1
       against the target's $a0.
     * the stack-target construction, ~14 rows: the D_8006CC** ADDRESS is in
       $v0 and the index/value in $v1, exactly swapped from the target; plus
       the known POSITION fault -- the target floats `addiu $s0,$zero,0x1'
       (i = 1) and `addiu $a3,$sp,0x12' (the out[] giv init) to the TOP of the
       big block because all three of its abs are single `abssi2' insns and
       the block is not split, and this body emits them at the bottom.
     * case 6/7, ~15 rows, of which FIVE are derivative: the
       `bnez $v0, .Ls27_80025854' rows all branch to the SAME absolute address
       in both streams and differ only because the branch sits two words
       earlier. Do not count them as independent faults. The real ones are the
       missing `addu $a2,$s7,$zero' and D_800814A0's base in $a1 against $a2.
   So the next lever is whatever moves `aa' from $a1 to $v1 -- it is 16 of the
   68 rows and it is one allocation decision.


   SWEEP STATUS AFTER THE 61-ROW BODY, 2026-12-01 -- READ THIS BEFORE RE-RUNNING
   ANY OF THE FIVE.

   ALL FIVE SWEEPS COMPLETED ON THE 61-ROW BODY AND ALL FIVE ARE EMPTY. Every
   one was run SERIALLY, one tool at a time, each with its own AZURE_SCRATCH
   and TMPDIR, with `--body' pointing at a frozen copy of the 61-row body, and
   with NO `--jobs' flag (which is a permrun flag -- widthsweep refuses it and
   the other four silently mis-parse it, so a run carrying it is void). Every
   one exited rc=0 and every one independently re-derived the base as
   "standalone agrees (61 rows, 650 words) / base 61 rows, 650/650 words":

     refsweep    31 name(s), 8265 candidate insertion point(s)
                 -> final 61 rows, 650/650 words, "no cancelled pair helps"
     devsweep    151 statement(s), 31 name(s), 4832 candidates per round
                 -> final 61 rows, 650/650 words, "no wrapper helps"
     widthsweep  -> final 61 rows, 650/650 words, "no width change helps"
                 (and it NO LONGER proposes the `u8 *e' -> `s32 *e' change
                  that this park caught as semantically wrong twice)
     partsweep   `*(s16 *)(p + 0xE) * 2' 3 names [k2,k4,k5] 5 partitions;
                 `*(s16 *)((u8 *)b + 0xA)' 2 names [aa,ab] 2 partitions;
                 `tx' 2 names [bx,x] 2; `ty' 2 names [by,y] 2
                 -> final 61 rows, "no partition helps" -- i.e. it enumerated
                 the merges BACK of today's own splits and none of them helps,
                 which is independent confirmation that the partition is at a
                 local optimum
     stmtsweep   11 movable assignment(s) -> "no safe move helps"

   Two earlier runs of refsweep (on the 108- and 68-row bodies) were KILLED BY
   PID because the body moved underneath them; neither was contaminated (each
   had read its base correctly) and neither is quoted here. No sweep was left
   orphaned.
   * IN PLACE OF refsweep I RAN A HAND CANCELLED-PAIR SWEEP ON THE 61-ROW BODY
     AND IT IS BETTER EVIDENCE THAN refsweep's WOULD HAVE BEEN, because it is
     GATED. 227 candidates: `v++; v--;' at fourteen statement anchors in the
     locked-on branch, the walk stack-target block, case 6's call and case 7,
     with the name set at each anchor restricted to the variables DEFINITELY
     ASSIGNED on every path reaching it. Best result 61 -- i.e. every single
     one is inert or a regression, with the worst at 115 (`q' before the
     locked-on out[0]). Canary before and after, both 61.
     THE GATE MATTERS HERE AND refsweep DOES NOT APPLY IT: at the walk-branch
     anchors `h', `k4' and `k5' are assigned only AFTER the `break's that can
     leave the `do' loop on its first iteration, and at case 6's and case 7's
     anchors `n', `m', `zz', `r', `aa', `dl', `d', `tt', `c0'..`c2', `out[]'
     and every walk-branch local are not assigned on that path at all. A
     refsweep find on any of those would be a different program.
   * So on this body ALL FIVE SWEEPS AND the gated cancelled pairs are empty,
     and the partition space is where every row of today's 122 -> 61 came
     from. partsweep confirms the optimum but could not have FOUND it: it
     groups sites by the expression assigned and never splits a group, and the
     six splits that paid are all splits of ONE expression written at several
     sites (`*(s16 *)(p + 0xE) * 2' four times, `*(s16 *)((u8 *)b + 0xA)'
     twice, `*(u8 **)(n + 0x...)' twice).

   WHERE THE 61 ROWS ARE, AND THE ONE THING LEFT THAT IS NOT A REGISTER NAME:
     * the locked-on 0x40000 arm, ~11 rows: `dl' is in $a1 where the target
       has $v0, and arm2's two loads are in the other order (this body loads
       b+0xA then r+0xA; the target loads r+0xA then b+0xA). Writing arm2 as
       one expression gets the order right and measures 64.
     * the stack-target construction, ~16 rows: the D_8006CC** SYMBOL is in
       $v0 and the k2/address chain in $v1, exactly swapped from the target.
       In `.lreg' terms the symbol is a short local-alloc quantity and k2 is a
       GLOBAL allocno (two sets, one per component site), so local_alloc hands
       the symbol $v0 first and k2 must avoid it. Splitting k2 into k2/k3 to
       make each single-set is EXACTLY INERT, so that is not the whole story;
       this is the next thing to derive rather than sweep.
     * the ONE non-register fault: the target floats `addiu $s0,$zero,0x1'
       (i = 1) and `addiu $a3,$sp,0x12' (the out[] giv init) to the TOP of the
       big stack-target block (targets 331 and 337) and this body emits them
       at the bottom (built 379, 381). The cause is known and measured: the
       target's three walk abs are all single `abssi2' insns so the block is
       NOT split, and sched1 can float them; this body's third abs is a hand
       `if (d < 0)' whose branch splits the block. Making it `abs()' too costs
       a word and 7 rows (651 w, 115 at the 116 stage) -- so the word has to
       be found elsewhere first. That is the one place where a word and a
       position are coupled.
     * case 6/7, ~15 rows, of which FIVE are DERIVATIVE: the
       `bnez $v0, .Ls27_80025854' rows branch to the same absolute address in
       both streams and differ only in the encoded offset because the branch
       sits two words earlier. The real residue there is the missing
       `addu $a2,$s7,$zero' and D_800814A0's base in $a1 against $a2.
   Statement-order permutations of case 6's three-statement body (62,62,62,62,
   64) and of case 7's (68,68,72,72,78) are all measured and all worse, as are
   all 2- and 3-way combinations of the five near-miss changes above (65..81,
   none better than either half alone).


   THE THREE LEADS (a)/(b)/(c) ARE NOW ALL PRICED AS SINGLE CHANGES, NOT ONLY
   AS A GROUP -- and two of the three turn out to be worth nothing on their own.

   The park proposed that (a), (b) and (c) "may well be ONE change -- naming
   the component". They are not one change, and pricing them together hid
   that. On the 61-row body, reverting each component local to the inline
   `*(s16 *)(tt + 0xN) = <expr>;' form one at a time:

     revert c0 (the bx component) to inline     650 w, 61   -- SAME rows,
                                                   histogram gains `lh-1 lhu+1'
     revert c1 (the by component) to inline     650 w, 79   -- c1 is worth 18
     revert c2 (the b+0xA component) to inline  650 w, 61   -- histogram
                                                   UNCHANGED: c2 is INERT
     revert c0 and c1                           650 w, 61,  `lh-2 lhu+2'
     revert c0 and c2                           650 w, 61,  `lh-1 lhu+1'
     revert c1 and c2                           650 w, 79,  `lh-1 lhu+1'
     revert all three                           650 w, 61,  `lh-2 lhu+2'

   So: **c1 carries all 18 rows**, c0 carries ZERO rows and one opcode fault
   (its table read is `lhu' inline and `lh' split -- lead (c), which is real
   but costs nothing on the row metric), and **c2 is completely inert and is
   kept only for symmetry** -- a later agent may delete `c2' without
   re-measuring anything. The "worth 2 rows (118 -> 116)" figure in the body
   comment is the figure for the GROUP at the 118-row stage and is correct for
   that body; it is not the figure for any one of them now.

   LEAD (a) IS REFUTED BY MEASUREMENT AS WELL AS BY READING. As a single
   change, a `s16 *tv = (s16 *)(tt + 0x2);' walking pointer with the stores
   spelled `tv[0] / tv[2] / tv[4]' reads 654 w / 98, and the same pointer used
   for the FIRST store only reads 651 w / 100. Both are large regressions and
   both add words. Combined with the reading above -- target 337's
   `addiu $a3,$sp,0x12' is the out[] giv base, it is incremented by 2 at
   target 397, `$sp+0x12+0x18' is `&out[1]', and the same shape appears in the
   locked-on branch where there is no `tt' -- lead (a) is closed.

   LEAD (b) IS ALREADY SATISFIED AND ITS EXPLICIT FORM IS INERT. Spelling the
   difference against the LOCAL instead of re-reading the slot --
   `abs((s16)c0 - *(s16 *)((u8 *)b + 0x2))' -- measures 650 w / 61 for each of
   the three separately and for all three together: byte-identical, because
   cse already forwards the stored value. And the "a value needs its own NAME,
   not merely its own statement" form -- a fresh `d0'/`d1' holding the
   difference, so there are two names AND two statements -- is also exactly
   inert (650/61) in all three variants tried, including reading `(s16)cN'.
   So on this body the fresh-name/combine_regs lever has nothing left to buy
   at that site.


   THE THREE METRICS DISAGREE ON THIS BODY AND THE NEXT AGENT MUST NOT BE
   SURPRISED BY IT. Measured on the final body, re-spliced from pristine
   committed `csrc/ovl_dng_s27.c':

                              old park body      final body
     aligndiff (aligned)          116                61     <-- the ranking
     aligndiff --strict           282               395         metric
     ovlverify (masked)           283               396
     opcode histogram        4 faults            2 faults
                       (lhu+1 lui-1 move-1 subu+1)  (move-1 nop+1)

   The aligned count HALVES and the opcode content goes from four faults to
   two, while the positionwise counts RISE by about 113. That is the cascade
   the `aligndiff' docstring describes: the body is still exactly two
   instructions from the target's multiset, and the single displaced pair --
   the target's `addiu $s0,$zero,0x1' and `addiu $a3,$sp,0x12' floated to the
   top of the big stack-target block, which this body emits at the bottom --
   offsets a long run of words, and `--strict'/`ovlverify' count every word in
   that run. RANK FROM THE ALIGNED FIGURE (the brief and this park's own
   earlier warning both say so, and `refsweep's key uses words-then-rows, not
   the positionwise count). But say the numbers out loud rather than quoting
   only the one that improved: a dispatcher comparing 283 against 396 across
   two visits would otherwise read this as a regression.

   [SUPERSEDED: this was the third pass's final verification, at 61 aligned.
   The fourth pass's is at the end of the REGION-HISTOGRAM section and reads
   650 / 650 / 8.]
   FINAL VERIFICATION OF THIS PARK, 2026-12-01: `parksplice' of this park into
   a pristine copy of committed `csrc/ovl_dng_s27.c' gives 650 words / 650
   target words / 61 aligned differences; `ovlverify' agrees on the word count
   (650 == 650); `clang-format -style=file:.clang-format' reports no
   replacements on the spliced unit; `parkcheck.py' reports 10 parks, 0 bad.
   `csrc/` was not touched. The DECLARATIONS block below is unchanged -- every
   name added today (`mm', `dl', `ab', `k2', `k4', `k5', `c0', `c1', `c2') is a
   plain local, so there are no new externs or prototypes.
   THE DECLARATIONS BLOCK IS STILL UNCHANGED after the fourth pass too: `rr'
   (which replaced `dl') and `zg' are plain locals, `d' and `k2' were DELETED,
   and the array-ref table reads use the `extern s16 D_8006CCD8[];' /
   `D_8006CCE8[];' that are already there. No new extern, no new prototype,
   no new typedef.


   REGION-HISTOGRAM PASS, 2026-12-01 (fourth pass of the day):
   650/61 AGAIN BUT WITH `--strict' AND `ovlverify' AT 395/396 -> 63/63, AND
   THE BODY IS NOW ONE INSTRUCTION FROM THE TARGET'S STREAM.

   Verified first, from a parksplice of the park as it stood into a pristine
   copy of committed csrc/ovl_dng_s27.c: 650 words, 61 aligned, 395 strict,
   396 masked -- exactly the stated state. Everything below was measured on an
   `onefunc.py' standalone that reproduces the unit (650/61 baseline), run
   SERIALLY, one candidate at a time, each in its own directory with its own
   AZURE_SCRATCH and TMPDIR, with a no-edit canary before and after every
   batch; every canary read 650/61. The final body was re-measured in a real
   unit copy and then re-verified from a fresh pristine splice of this park.

   THE WHOLE-BODY OPCODE HISTOGRAM WAS HIDING THREE FAULTS, AND THE PARK HAD
   BEEN READING IT FOR THREE VISITS. On the old 61-row body the whole-body
   histogram read `move -1 nop +1' and the park concluded "the instruction
   content is TWO WORDS from identical". Cut at the ten `jal' boundaries it
   reads instead:

     region                       cand  tgt  net  faults
     pre-jal3 [135,270)  locked-on 135  136   -1  nop -1
     pre-jal5 [295,441)  walk      146  147   -1  nop -1
     pre-jal8 [502,561)  case 6     59   59    0  nop +1 addu -1
     pre-jal9 [561,614)  case 6/7   53   51   +2  nop +2
     every other region                       0   clean

   So the old body was word-exact by COMPENSATION ACROSS REGIONS: two words
   SHORT in the two abs regions and two words LONG in case 6's release loop.
   The total cancels and the whole-body histogram showed none of it. This is
   the brief's "take the histogram per jal-bracketed region" entry paying for
   itself; a reusable implementation is at `.agentwork/s27d/hh.py' (it reads
   an `ovlverify' dump, decodes the opcode from the 32-bit word, and prints
   the whole-body and per-region deltas), with `.agentwork/s27d/view.py' for
   a side-by-side window of the two streams.

   FAULT 1, THE TWO SURPLUS WORDS: case 6's release loop does its two
   read-modify-writes SEQUENTIALLY where the target INTERLEAVES them.
   Target 575..581:  lhu e+0x1E / lw D_800814A0 / ori / ori / sh e+0x1E /
   sw D_800814A0 / sw p+0x2C -- seven words, no nop, because each load's
   delay is filled by the other chain's `ori'. This body emitted
   lhu / nop / ori / sh / lw / nop / ori / sw / sw -- nine. sched1 will not
   interleave them itself. Hoisting the D_800814A0 read into a fresh `zg'
   above the e+0x1E read-modify-write does it in plain C:

     the park's own body (baseline)                   650 w,  61
     zg hoist alone (LIVE, `L3')                      648 w,  52
     both reads hoisted, ors separate, then stores    648 w,  55
     both reads hoisted, or-and-store each            648 w,  52
     the same with `zg' spelled `s32'                 648 w,  52
     only the e+0x1E read hoisted                     648 w,  56
     both reads, stores in the other order            648 w,  56

   FAULT 2 AND 3, THE TWO MISSING WORDS: both are the `nop' INSIDE mips.md's
   in-place `abssi2' template, and both were missing because the block was
   written as a hand `if (d < 0) { d = -d; }'. A hand block gives reorg a
   FILLABLE branch delay slot -- it put `li s0,1' there -- so it is three
   words of which one does real work, where `abssi2' is three words of which
   one is a permanent `nop'. Confirmed in the stream: the walk branch's first
   two blocks, already `abs()', emit `bgez / nop / negu' REGISTER-IDENTICAL
   to the target; only the third, the hand-written one, differed.

   SO THE THREE FAULTS ARE ONE PACKAGE AND NONE OF THEM PAYS ALONE. On the
   old body the third walk `abs()' alone is 651 w / 80 -- which is why the
   park's inherited figure for that cell, "651 w, 115 at the 116 stage", was
   stale in the wrong direction. Composed:

     L3 (zg hoist)                                    648 w,  52
     L3 + walk abs012                                 649 w,  68
     L3 + locked-on `dl = abs(dl)'                    649 w,  62
     L3 + locked-on `out[2] = abs(dl)'                651 w,  79 (dest != src:
                                                        `move', not `nop')
     L3 + both abs                                    650 w,  75
     L3 + both abs, device deleted                    650 w,  75 (inert)
     L3 + both abs + the locked-on JOIN rebuild       649 w,  84
     + a bare `__asm__("")' after the out[2] store    650 w,  73
     + a cancelled pair on `rr'      <-- LIVE         650 w,  61
     + two cancelled pairs on `rr'                    650 w,  64
     + the pair on `aa' instead                       650 w,  73

   FAULT 4, AND IT IS WHAT MADE THE LOCKED-ON abs PAY: the DIFFERENCE MUST BE
   A SINGLE-SET ANONYMOUS TEMP IN THE JOIN BLOCK. With `dl' assigned in both
   arms of the 0x40000 test, the difference has two sets, fails
   local-alloc.c:470-474, goes to global_alloc and lands in $a1/$a2. Moving
   the subtraction into the JOIN -- each arm assigns `aa' and a new `rr', the
   join computes `out[2] = abs(rr - aa)' -- makes the difference a
   single-set, single-block, single-death temp, so local_alloc takes it and,
   MIPS defining no REG_ALLOC_ORDER, it gets $v0, which is the target's
   register; the `abssi2' then takes the IN-PLACE arm and the template `nop'
   appears. This is the brief's "a fresh name is only block-local if it has
   ONE SET" correction applied in reverse: the fix was to REMOVE a name from
   the arms, not add one.

   FAULT 5, THE SCHED2 BARRIER. Once the join block holds the subtraction,
   sched2 lifts the max loop's `i = 1' and out[] giv init to the TOP of that
   block, where they fill the load-delay `nop' the target leaves standing at
   `.Ls27_8002513C' -- so the region went one word SHORT again. The target
   cannot fill it because that `nop' is the FIRST insn of the join block and
   the `lh' it shadows is in the predecessor arm. A bare `__asm__("")' placed
   AFTER the `out[2]' store is a full scheduling barrier (sched.c:1987 treats
   an ASM_INPUT as using and clobbering every register and all of memory), it
   emits nothing, and it restores the word: 649/84 -> 650/73. BEFORE the
   store it is 649/84 -- inert. Placement is the whole value, again.

   FAULT 6, THE CANCELLED PAIR ON `rr' IS AN ALLOCATION FIX, 8 ROWS. `rr' is
   a two-set global allocno and without extra references it outranks `r' for
   $a2 -- which the target keeps `r' in across case 1 AND case 3 -- pushing
   `r' to $a1 for 13 rows. `rr++; rr--;' at the join raises `rr's reference
   count, `r' goes back to $a2, 69 -> 61. Two pairs is 64; the pair on `aa'
   instead is 73. The pair is definitely assigned (both arms assign `rr').

   MEASURED AND REJECTED IN THIS PASS, ALL ON THE BODIES NAMED:
     the locked-on join with the device on `aa'              650 w,  73
     the locked-on join with the device DELETED              650 w,  69
     the locked-on arms as one expression each               650 w,  77
     the locked-on join WITHOUT `rr' (arms set `aa' only)    648 w,  85
     `rr' declared first / after `k' / last                  all inert at 61
     `tt' declared first or last, `e' declared early/late     all inert at 61
     `aa' declared first                                     inert at 61
     a second `tt2' for the walk abs reads                   650 w,  61 inert
     a third `tt3' for the b->unk_0C..14 reads               651 w,  73
     `d' declaration removed with the walk abs               inert (on 75)
   DECLARATION ORDER IS STILL INERT, which reproduces the NAME-SPLIT PASS's
   verdict on a body with a completely different allocation -- so it is the
   frame, not the tie-break, and it can be left alone.

   THE REST OF THE PASS: 61 -> 54 -> 28 -> 25 -> 14 -> 10 -> 8, SEVEN MORE
   CHANGES, EVERY ONE READ OFF THE RESIDUE AND NONE OF THEM FROM A SWEEP.
   Each is priced alone on the body that preceded it and each is commented at
   its site in the body:

     the 61-row shape-exact body (above)                    650 w,  61
     DELETE the release loop's `i++; i--;' pair             650 w,  54  (-7)
     the two component table reads as ARRAY REFS           650 w,  28  (-26)
     an instruction-free barrier after `tt = (u8 *)&targ'   650 w,  25  (-3)
     two nested `do { } while (0)' round the three
       `b->unk_*' statements                                650 w,  14  (-11)
     `out[i] > p+0x12' in BOTH max loops                    650 w,  10  (-4)
     `i = 7' before `k = 0x10' in case 3                    650 w,   8  (-2)

   THREE OF THOSE SEVEN ARE THINGS THIS PARK HAD ALREADY RECORDED AS SETTLED,
   AND THE RECORD WAS WRONG IN A DIFFERENT WAY EACH TIME:
     * the `i++; i--;' pair was a refsweep FIND (124 -> 122) and is a 7-row
       REGRESSION now. A device found by a sweep is as body-scoped as a
       sweep's negative, and this park had only ever carried the warning in
       the negative direction.
     * "the D_8006CC** SYMBOL is in $v0 and the k2 chain in $v1, exactly
        swapped" was read as an allocation problem about `k2's SETS, and
       making `k2' single-set was measured inert twice. The fault was that
       `k2' existed at all; an array ref removes the name and 26 rows go.
     * "declaration order is inert because nothing is spilled" is right about
       spill slots and was re-confirmed on three different bodies here -- but
       it is not a reason the ORDER of two insns cannot be a lever, which is
       what the `i = 7' / `k = 0x10' row turned out to be.

   WHERE THE LAST 8 ROWS ARE:
     * SIX ROWS, the locked-on join block (built 176..183). `rr' is in $a1 and
       `aa' in $v0; the target has `rr' in $v0 and `aa' in $v1. The DIFFERENCE
       is already in $v0 in both, so this is one two-register rotation between
       two global allocnos that both die at the `subu'. The difference, a
       local-alloc quantity, takes $v0 first; whichever of `aa'/`rr' outranks
       it then SHARES $v0 (both ranges are half-open at the `subu', so neither
       conflicts with it). The target shares with `rr', this body with `aa'.
       **IT IS A TRADE, AND BOTH HALVES ARE MEASURED.** Delete the `rr'
       duplicated arm and/or the `rr++; rr--;' pair and `rr' DOES take $v0 and
       `aa' $v1 -- the six rows close -- but `r' then leaves $a2 for $a1 and
       that is FOURTEEN rows (targets 152, 154, 161, 177, 180, 212, 220, 235,
       243, 467, 469, 472, 482, 485), because `r' is the actor record in case
       1 AND in case 3. 8 against 16/20. In the target $a1 is UNUSED anywhere
       in 140..250, so `find_reg' is skipping a free $a1 for `r' -- which is
       the `regs_someone_prefers' pass-0 skip, and finding what prefers $a1
       there is the next derivation. Measured and inert or worse on this body:
       `abs(aa - rr)' instead of `abs(rr - aa)', a pure-input use of `aa' or
       of `rr' at the join, a second and third `rr' pair (12, 12), a pair on
       `aa' as well, one `do { } while (0)' round the join (14) and two (14),
       `aa' or `rr' declared `s16' (652 w/14, 653 w/25), arm1 written
       `aa = b+0xA - 0x10' in one statement, the two arms' statement order
       swapped, and the duplicated arm replaced by `__asm__("" :: "r"(rr))'
       (exactly 8, i.e. the device and the pure input are interchangeable
       here).
     * TWO ROWS, case 6's missing `addu $a2,$s7,$zero' at target 560, a copy
       of `q' into a scratch register that reorg then puts in the `bnez's
       delay slot; this body has a `nop' there and loads `lw a0,0x60(s7)'
       directly. This is the ONLY instruction fault left in the whole body.
       RE-MEASURED ON THIS BODY AND ALL EXACTLY INERT: `t = q', `m = q',
       `n = q', `mm = q', a fresh `qq = q' declared first or last,
       `t = *(u8 **)(q + 0x60)', `e6 = *(u8 **)(q + 0x60)',
       `__asm__("" :: "r"(q))' before the call, the register tie
       `__asm__("" : "=r"(q) : "0"(q))', and `qq = q' plus a pure input on
       `qq'. `do { } while (0)' round the call is 10, at depth 2 also 10, and
       a cancelled pair on `q' is 112. What is needed is an RTL COPY insn, and
       every C spelling of one is deleted by cse or coalesced; the tie cannot
       make it either, because a tie is by definition the same register.

   SWEEP STATUS, 8-ROW BODY, 2026-12-01 (fourth pass). ALL FIVE RE-RUN AFTER
   THE LAST CHANGE LANDED, SERIALLY -- one tool at a time, each with its own
   AZURE_SCRATCH and TMPDIR, no `--jobs' (a permrun flag; widthsweep refuses
   it and the other four mis-parse it), nothing else compiling for the 28
   minutes they took. Every one of the five independently re-derived the base
   as "standalone agrees (8 rows, 650 words) / base 8 rows, 650/650 words",
   which is five independent confirmations that this park reproduces.

     widthsweep  -> final 8 rows, "no width change helps"
     partsweep   `*(s16 *)((u8 *)b + 0xA)' 2 names [aa, ab], 2 partitions;
                 `tx' 2 [bx, x]; `ty' 2 [by, y];
                 `*(s16 *)(p + 0xE) * 2' 2 names [k4, k5], 2 partitions
                 -> final 8 rows, "no partition helps". Note the group it used
                 to enumerate for the two COMPONENT sites is gone -- those are
                 array refs now, so there is no name to partition.
     stmtsweep   11 movable assignment(s) -> "no safe move helps"
     refsweep    30 name(s), 8014 candidate insertion point(s)
                 -> final 8 rows, "no cancelled pair helps"
     devsweep    2 device(s) already in the body; 139 statement(s), 30
                 name(s) -> 4309 candidates per round
                 -> ONE FIND, 5 rows, AND IT IS THE UB CLASS. **REJECTED.**

   THE devsweep FIND AND WHY IT IS NOT A FLOOR. It proposes
   `if (by) { aa -= 0x10; } else { aa -= 0x10; }' -- a duplicated arm in ARM1
   OF THE FIRST 0x40000 TEST, which is inside the LOCKED-ON branch. `by' is
   assigned at exactly two places in this function (`by = ty;' twice) and both
   are inside the WALK branch, which is the mutually exclusive `else' of
   `if (*(u8 **)(q + 0x60) != NULL)'. So on every path that reaches the
   device, `by' has never been written. devsweep cannot see this, because a
   duplicated arm is the identity in its object-diff model whatever the
   condition reads -- this park's own body comment already lists `by' among
   the names that are UB to read at that point.
   RE-PLACED ON EVERY DEFINITELY-ASSIGNED CONDITION AT THAT SITE, THE DEVICE
   IS WORTH NOTHING. The whole safe set measured, same position, same body:

     if (out[0]) / if (out[1]) / if (n) / if (q) / if (p) / if (b) /
       if (i) / if (r)                            650 w,  8  (all inert)
     if (m)                                       650 w, 12
     if (c)                                       650 w, 12
     if (zz)                                      650 w, 13
     if (aa)                                      654 w, 17
     if (by)   <-- devsweep's find, UB            650 w,  5

   So the three rows ARE the uninitialised read, which is the third time this
   block has produced that result (func_800ADE74, func_s62_80024DAC, here).
   **Do not record 5 as the floor and do not take devsweep's `best.c'.**

   DECLARATIONS
   u8 *func_8003DE58(u8 *, UnkSlot *, s16 *, s16);
   s32 func_8004491C(UnkNode *, u32);
   s32 func_800A44E0(s32, s32, s16, u32);
   s32 func_800A56E0(s32);
   s32 func_800BCB04(s32, s32, s16);
   void func_s27_80024050(u8 *, u8);
   void func_s27_800240EC(void);
   void func_s27_8002417C(u8 *, UnkVec *, u8 *, u8 *);
   UnkNode *func_s27_800241F8(u8 *, UnkVec *);
   UnkNode *func_s27_8002443C(u8 *v, UnkVec *q, s16 k, s16 a);
   s32 func_s27_80024DF4(u8 *, UnkVec *, u8 *, u8 *);
   extern s16 D_8006CCD8[];
   extern s16 D_8006CCE8[];
   extern u32 D_800814A0;
   extern s32 D_8008346C;
   END DECLARATIONS
*/
void func_s27_80024E64(u8 *p, UnkVec *b, u8 *c)
{
    u8 *q;
    u8 *n;
    u8 *m;
    u8 *mm;
    u8 *e;
    u8 *r;
    u8 *t;
    u8 *tt;
    UnkVec targ;
    s16 out[3];
    s32 rr;
    s32 ab;
    s32 k4;
    s32 k5;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 i;
    s32 x;
    s32 y;
    s32 k;
    s32 aa;
    s16 tx;
    s16 ty;
    u16 bx;
    u16 by;
    s16 h;
    u16 zz;
    u32 zg;

    q = *(u8 **)(p + 0x0);
    for (i = 7; i >= 0; i--)
    {
        *(s16 *)(p + 0x1A + i * 2) = *(u16 *)(p + 0x1A + i * 2) + *(u16 *)(p + 0x18);
        *(s16 *)(p + 0x1A + i * 2) = *(s16 *)(p + 0x1A + i * 2) % 0x80;
    }
    *(s16 *)(p + 0x10) = *(u16 *)(p + 0x10) + 1;
    *(s16 *)(p + 0x16) = *(u16 *)(p + 0x16) + 1;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0x16) = 0;
        *(s16 *)(p + 0x18) = 4;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        for (i = 7; i >= 0; i--)
        {
            *(s16 *)(p + 0x1A + i * 2) = 0;
        }
        for (i = 9; i >= 0; i--)
        {
            *(s32 *)(p + 0x2C + i * 4) = 0;
        }
        func_s27_800240EC();
        *(s16 *)(p + 0xE) = (*(u16 *)(q + 0x2A) >> 9) & 7;
        *(u32 *)(c + 0xC) = 0x808080;
        /* fallthrough */
    case 1:
        n = q - 0x20;
        if (func_8003DE58(*(u8 **)(*(u8 **)(n + 0xC) + 0x8), (UnkSlot *)*(u8 **)(n + 0xC), out,
                          0) == 0 &&
            (*(u16 *)(*(u8 **)(n + 0xC) + 0x14) & 0x8000) == 0)
        {
            break;
        }
        m = *(u8 **)(n + 0x8);
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)(m + 0x2);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)(m + 0x6);
        zz = *(u16 *)(m + 0xA);
        *(s16 *)((u8 *)b + 0xA) = zz;
        if ((*(u16 *)(*(u8 **)(n + 0xC) + 0x14) & 0x8000) == 0)
        {
            *(s16 *)((u8 *)b + 0x2) += out[0];
            *(s16 *)((u8 *)b + 0x6) += out[1];
            *(s16 *)((u8 *)b + 0xA) += out[2];
        }
        else
        {
            *(s16 *)((u8 *)b + 0xA) = zz - 0x40;
        }
        if ((*(u16 *)(p + 0xC) & 1) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)func_s27_80024DF4);
            *(s16 *)(p + 0xC) = *(u16 *)(p + 0xC) | 1;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if (*(u8 **)(q + 0x60) != NULL)
        {
            r = *(u8 **)(*(u8 **)(q + 0x60) - 0x18);
            /* THE MINUEND OF EVERY DIFFERENCE IS THE OTHER OBJECT, NOT `b'.
               abs() is symmetric so the source order is free, and it decides
               which operand expand_expr reaches first and therefore which of
               $v0/$v1 each side gets. `r - b' is the target's order -- it
               reads `lh $v1,0x2($s6)' / `lh $v0,0x2($a2)' /
               `subu $v0,$v0,$v1' -- and these two blocks are worth 2 rows
               each, 4 together (122 -> 118). This is the "unsolvable register
               exchange" this park carried for a week; it also puts `r' in $a2
               where the target has it. Do not write them `b - r' again. */
            out[0] = abs(*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)(r + 0x6) - *(s16 *)((u8 *)b + 0x6));
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                /* THE SUBTRACTION LIVES IN THE JOIN BLOCK, NOT IN THE ARMS.
                   Each arm loads BOTH operands into names (`aa' and `rr',
                   each therefore two sets, one per arm, hence a global
                   allocno) and the join computes `abs(rr - aa)'. That makes
                   the DIFFERENCE an anonymous single-set, single-block,
                   single-death temp, so local_alloc takes it (
                   local-alloc.c:470-474) and, MIPS defining no
                   REG_ALLOC_ORDER, it gets $v0 -- which is where the target
                   has it -- and the `abssi2' it feeds takes the IN-PLACE arm
                   (`bgez / nop / negu $v0,$v0'), which is the target's three
                   words INCLUDING the template nop. With `dl' assigned in the
                   two arms instead, the difference had two sets, went to
                   global_alloc and landed in $a1/$a2.
                   The per-arm load ORDER is the source order and the target's
                   two arms differ: arm1 loads b+0xA then r+0xA, arm2 the
                   other way round. Keep them as written.
                   `aa' is still updated IN PLACE so arm1 gets the target's
                   `addiu $v1,$v1,-0x10'. */
                aa = *(s16 *)((u8 *)b + 0xA);
                aa -= 0x10;
                rr = *(s16 *)(r + 0xA);
            }
            else
            {
                rr = *(s16 *)(r + 0xA);
                aa = *(s16 *)((u8 *)b + 0xA);
            }
            /* THE CANCELLED PAIR IS WHAT PUTS `r' BACK IN $a2, AND THE BARE
               `__asm__("")' IS WHAT BUYS THE abssi2 TEMPLATE'S nop.
               Without the pair `rr' outranks nothing and takes $a2, pushing
               `r' (which the target keeps in $a2 across case 1 AND case 3)
               out to $a1 -- 13 rows. With it: 69 -> 61. Two pairs is 64, a
               pair on `aa' instead is 73. Re-measured on the final 8-row
               body: deleting the pair is 20, deleting the pair AND the
               duplicated arm below is 16, a third pair is 12.
               The `__asm__("")' AFTER the store is a sched barrier
               (sched.c:1987 treats an ASM_INPUT as using and clobbering
               everything), and it stops sched2 lifting the max loop's
               `i = 1' / out[] giv init to the TOP of this join block, where
               they would fill the load-delay nop the target leaves standing
               at .Ls27_8002513C. Without it the region is one word SHORT and
               84 rows; with it 73 (and 61 with the pair). BEFORE the store
               instead of after is 84 -- placement is the whole value. */
            rr++;
            rr--;
            out[2] = abs(rr - aa);
            __asm__("");
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                /* `out[i] > p+0x12', NOT `p+0x12 < out[i]'. expand_expr's
                   `binop:' reaches operand 0 first, so the written order
                   decides which of the two loads comes out first, and the
                   target loads `out[i]' first (`lh $v1,0x18($a0)' at target
                   192 in the locked-on copy, `lh $v1,0x18($a3)' at 386 in the
                   walk copy). 2 rows at each of the two copies, 14 -> 10. */
                if (out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                /* DUPLICATED ARM, NOW ON `rr', AND ITS VALUE HAS SWUNG THREE
                   TIMES TODAY -- 13 rows on the old displaced-pair body,
                   EXACTLY ZERO on the 61-row shape-exact body, and 8 ROWS on
                   this one (deleting it is 16; `__asm__("" :: "r"(rr))' in
                   its place is exactly 8, so the device and a pure-input use
                   of `rr' are interchangeable here). `aa' as the condition is
                   22, `q' 18, `out[0]' 18. What it buys is `rr' a reference
                   PAST the max loop, which is what keeps `r' in $a2 -- and it
                   is also what keeps `rr' out of $v0, so it is one half of
                   the trade described at WHERE THE LAST 8 ROWS ARE.
                   `rr' is assigned in BOTH arms of the 0x40000 test above,
                   which is unconditional on every path here, so the condition
                   is definitely assigned. Most of the other candidates
                   devsweep would offer here -- tt, c0, c1, c2, mm, tx, ty,
                   bx, by, h, x, y, k2, k4, k5, d, e, ab -- are assigned ONLY
                   in the walk branch or only later, so reading them here is
                   UB; do not take a row figure for one of those as a find. */
                if (rr)
                {
                    *(s16 *)(p + 0x12) = 1;
                }
                else
                {
                    *(s16 *)(p + 0x12) = 1;
                }
            }
            *(s16 *)((u8 *)b + 0xE) =
                (*(s16 *)(r + 0x2) - *(s16 *)((u8 *)b + 0x2)) / *(s16 *)(p + 0x12);
            *(s16 *)((u8 *)b + 0x12) =
                (*(s16 *)(r + 0x6) - *(s16 *)((u8 *)b + 0x6)) / *(s16 *)(p + 0x12);
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                /* `ab', NOT `aa': the b+0x16 divide's z offset needs a name of
                   its own. Sharing `aa' with the out[2] block above gives one
                   pseudo whose `.greg' line reads
                   `;; 103 conflicts: ... 2 3 29' -- it conflicts with hard
                   $v0 AND $v1 and is forced out to $a1, where the target has
                   it in $v1. Split, it conflicts with neither. 7 rows when
                   paired with moving the duplicated arm to `dl'. */
                ab = *(s16 *)((u8 *)b + 0xA);
                ab -= 0x10;
                *(s16 *)((u8 *)b + 0x16) = (*(s16 *)(r + 0xA) - ab) / *(s16 *)(p + 0x12);
            }
            else
            {
                *(s16 *)((u8 *)b + 0x16) =
                    (*(s16 *)(r + 0xA) - *(s16 *)((u8 *)b + 0xA)) / *(s16 *)(p + 0x12);
                __asm__("");
            }
            *(volatile s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            *(volatile s16 *)(p + 0x10) = 0;
            *(volatile s16 *)(p + 0x16) = 0;
        }
        else
        {
            i = 0;
            /* `mm', NOT `m': THE WALK BRANCH'S NODE POINTER NEEDS ITS OWN
               NAME. Sharing `m' with case 1's `*(u8 **)(n + 0x8)' is 1 row
               and, on the 103-row body, the whole of the TWO MISSING WORDS --
               with `mm' the opcode histogram is EMPTY (every mnemonic count
               matches the target) where with `m' it reads `lui-1 nop+1'. */
            mm = *(u8 **)(n + 0xC);
            tx = mm[0x24];
            ty = mm[0x25];
            bx = tx;
            by = ty;
            do
            {
                x = tx;
                y = ty;
                if ((s16)func_800A44E0((x << 6) & 0xFFC0, (y << 6) & 0xFFC0, *(s16 *)(q + 0x88),
                                       (s16)(*(u16 *)(p + 0xE) << 9)) != 0)
                {
                    break;
                }
                /* EVERY `*(s16 *)(p + 0xE) * 2' SITE GETS ITS OWN NAME --
                   k5 here, k4 below, `k' only in case 3; the two COMPONENT
                   sites that used to share `k2' are array refs now and have
                   no name at all (see the component block below). One shared
                   `k' has 23 references across 36 insns in the `.lreg' dump
                   and takes $a1 for the whole function; the target recomputes
                   a FRESH temp at each site. k2 alone was 104 -> 87, k4 alone
                   104 -> 94, the pair 104 -> 73, k5 73 -> 68. Do not fold k4
                   and k5 back together -- partsweep enumerated all five
                   partitions of {k2,k4,k5} and none helped; and writing THESE
                   two reads as array refs as well is exactly inert at 28. */
                k5 = *(s16 *)(p + 0xE) * 2;
                h = func_800BCB04((((x + *(s16 *)(k5 + (s32)D_8006CCD8)) << 6) + 0x20) & 0xFFE0,
                                  (((y + *(s16 *)(k5 + (s32)D_8006CCE8)) << 6) + 0x20) & 0xFFE0,
                                  (s16)(*(u16 *)(q + 0x88) - 0x20));
                if (h >= 0x201)
                {
                    break;
                }
                if ((s16)(h - *(u16 *)(q + 0x88)) < -0x3F)
                {
                    break;
                }
                i++;
                k4 = *(s16 *)(p + 0xE) * 2;
                tx = tx + *(u16 *)(k4 + (s32)D_8006CCD8);
                ty = ty + *(u16 *)(k4 + (s32)D_8006CCE8);
                bx = tx;
                by = ty;
            } while (i < 8);
            tt = (u8 *)&targ;
            /* THE INSTRUCTION-FREE BARRIER HERE IS WORTH 3 ROWS AND IT IS A
               PURE PLACEMENT FIX: it makes `tt = (u8 *)&targ' the FIRST insn
               of the walk loop's exit join block, which is what lets reorg's
               `fill_slots_from_thread' COPY it into the delay slot of the
               `break' at .Ls27_80025390 (target 303). Without it sched1
               emits `i = 1' first, target 303 is a `nop' here, and target
               330/331 come out in the other order -- 3 rows.
               Any instruction-free asm AFTER the assignment does it and they
               all read 650/25: a bare `__asm__("")', `__asm__("" :: "r"(tt))'
               at this statement, after the c2 store, before the first abs, or
               before the p+0x12 block. BEFORE the assignment is 28 (inert),
               and a pure input on `i' before it is 28 too, so it is the
               barrier's POSITION and nothing else.
               PLAIN C WAS TRIED FIRST AND DOES NOT REACH IT. The mechanism
               looks like `birthing_insn_p' -- `tt' has exactly one set, so
               `adjust_priority' boosts its insn to LAUNCH_PRIORITY and, sched
               running backward, a boosted insn is emitted LATER -- but every
               plain-C second set is inert or worse: `tt++; tt--;' 28,
               `tt = (u8 *)&targ;' twice 28, `tt = (u8 *)&targ + 1; tt -= 1;'
               28, and the register tie `__asm__("" : "=r"(tt) : "0"(tt))' --
               the one device that really does add a set -- is 648 w / 45. So
               the barrier is NOT buying a second set; it is buying the
               scheduling boundary. */
            __asm__("");
            /* THE TABLE READ IS AN ARRAY REF, `D_8006CCD8[*(s16 *)(p+0xE)]',
               NOT `*(s16 *)(k2 + (s32)D_8006CCD8)' WITH A NAMED `k2'. THIS IS
               WORTH 26 ROWS (54 -> 28) AND IT IS THE LARGEST SINGLE CHANGE
               EVER MEASURED ON THIS BODY. c0 alone 54 -> 48, c1 alone
               54 -> 36, the two together 28.
               WHY, AND IT INVERTS THIS PARK'S OWN STANDING EXPLANATION. The
               park read the residue here as "the D_8006CC** SYMBOL is in $v0
               and the k2/address chain in $v1, exactly swapped from the
               target", and concluded that `k2' had to be made single-set.
               Making it single-set (k2/k3, one per site) is EXACTLY INERT --
               confirmed again on this body. The fault was that `k2' EXISTED:
               a named local is a pseudo that local_alloc ranks against the
               symbol's own temp, and it won $v0. An array ref gives the index
               no name at all, so each site gets an anonymous temp with the
               target's own live range, and the whole $v0/$v1 rotation and
               the component-1 $v1/$a0 rotation close together.
               `k2 = *(s16 *)(p + 0xE);' with `D_8006CCD8[k2]' -- the array
               ref but keeping a name for the unscaled index -- also reads 28,
               so it is the `* 2' plus the byte-offset add that was the
               problem, not the name as such. The declaration-free form is
               kept because it is the shorter program.
               The SAME change at the walk loop's two sites (`k5' and `k4') is
               EXACTLY INERT at 28, singly and together, so those keep the
               byte-offset spelling and `k4'/`k5' stay. `s32 k2;' and `s32 d;'
               are both deleted now and deleting them is inert.
               Swapping the c0 and c1 statement order is 66.
               WHAT THE COMPONENT LOCALS ARE STILL WORTH, re-measured on the
               28-row body's predecessor: c1 inline is 71 against 54, so c1
               still carries ~17 rows; c0 inline and c2 inline are both
               exactly inert.
               Inside one big `*(s16 *)(tt + 0xN) = ...' statement the whole
               RHS is truncated to HImode, force_to_mode rewrites the
               sign_extend of the table read away, and the read comes out
               `lhu' where the target has `lh'. Splitting the store off keeps
               the `lh'. On THIS body, reverting one at a time:
                 c1 inline -> 79 rows   (c1 carries all 18 rows)
                 c0 inline -> 61 rows, histogram gains `lh-1 lhu+1'
                                        (c0 buys the opcode, not a row)
                 c2 inline -> 61 rows, histogram UNCHANGED (c2 is INERT and
                                        may be deleted without re-measuring)
               The group was worth 2 rows at the 118-row stage, which is where
               the 118 -> 116 figure in the park header comes from. Keep c1;
               keep c0 for the opcode; c2 is symmetry only. */
            c0 = ((s32)(bx << 16) >> 10) + ((D_8006CCD8[*(s16 *)(p + 0xE)] + 1) << 5);
            *(s16 *)(tt + 0x2) = c0;
            c1 = ((s32)(by << 16) >> 10) + ((D_8006CCE8[*(s16 *)(p + 0xE)] + 1) << 5);
            *(s16 *)(tt + 0x6) = c1;
            c2 = *(u16 *)((u8 *)b + 0xA) + 0x20;
            *(s16 *)(tt + 0xA) = c2;
            /* ALL THREE ARE `abs()' NOW, AND THE THIRD ONE IS WHAT THE PARK
               SPENT TWO VISITS CALLING "the one non-register fault".
               `abs()' is ONE RTL insn whose template carries its own branch,
               so it does not split the basic block and it keeps its own
               `nop'; a hand `if (d < 0)' splits the block AND gives reorg a
               fillable delay slot, so it is one word SHORT and it leaves
               `i = 1' / the out[] giv init at the bottom of the block
               instead of floated to the top as the target has them.
               The third `abs()' alone is 651 w / 80 on the displaced-pair
               61-row body -- it only pays once the TWO SURPLUS WORDS in case
               6's release loop are gone (see the zg hoist below) and the
               locked-on join block has been rebuilt above. Reading the
               difference off the LOCAL -- `abs((s16)c0 - b+0x2)' -- was
               exactly inert on the previous body. */
            out[0] = abs(*(s16 *)(tt + 0x2) - *(s16 *)((u8 *)b + 0x2));
            out[1] = abs(*(s16 *)(tt + 0x6) - *(s16 *)((u8 *)b + 0x6));
            out[2] = abs(*(s16 *)(tt + 0xA) - *(s16 *)((u8 *)b + 0xA));
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                /* `out[i] > p+0x12', NOT `p+0x12 < out[i]'. expand_expr's
                   `binop:' reaches operand 0 first, so the written order
                   decides which of the two loads comes out first, and the
                   target loads `out[i]' first (`lh $v1,0x18($a0)' at target
                   192 in the locked-on copy, `lh $v1,0x18($a3)' at 386 in the
                   walk copy). 2 rows at each of the two copies, 14 -> 10. */
                if (out[i] > *(s16 *)(p + 0x12))
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                *(s16 *)(p + 0x12) = 1;
            }
            /* TWO NESTED `do { } while (0)' HERE ARE WORTH 11 ROWS (25 -> 14)
               AND DEPTH IS THE WHOLE PARAMETER: depth 1 is EXACTLY INERT,
               depth 2 is 14, depth 3 is 14 (saturated), depth 4 is 67.
               flow.c:2128 does `reg_n_refs += loop_depth', so nesting these
               three references to `tt' re-weights its allocno priority
               (`floor_log2(refs)*refs*10000/live_length', global.c:587) above
               the out[] giv's. That is the whole tt/out[]-giv rotation: `tt'
               takes $a2 and the giv $a3, as the target has them, and ELEVEN
               rows close at once -- targets 303, 330, 337, 346, 359, 363,
               386, 390, 397, 406, 414, 421.
               The same wrapper around the three COMPONENT stores instead is a
               27-row regression and costs a word (651 w, 52), at depth 2 it
               is 666 w / 85, and both together are 651 w / 42. So it is these
               three statements specifically. `tt++; tt--;' is inert at every
               stage, which is why a reference COUNT device could not do it:
               the pair adds refs to a quantity whose live length it also
               extends, and the loop-depth weight does not. */
            do
            {
                do
                {
                    b->unk_0C = (*(s32 *)(tt + 0x0) - b->unk_00) / *(s16 *)(p + 0x12);
                    b->unk_10 = (*(s32 *)(tt + 0x4) - b->unk_04) / *(s16 *)(p + 0x12);
                    b->unk_14 = (*(s32 *)(tt + 0x8) - b->unk_08) / *(s16 *)(p + 0x12);
                } while (0);
            } while (0);
            *(s16 *)(p + 0xA) = 8;
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
        }
        break;
    case 2:
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
        *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        func_s27_800241F8(p, b);
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            func_800A56E0(0x300);
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 3:
        if (*(s16 *)(p + 0x10) >= 8)
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            r = *(u8 **)(*(u8 **)(q + 0x60) - 0x18);
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)(r + 0x2);
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)(r + 0x6);
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)(r + 0xA) + 0x10;
            }
            else
            {
                *(s16 *)((u8 *)b + 0xA) = *(u16 *)(r + 0xA);
            }
            /* `i = 7' BEFORE `k = 0x10', WHICH THE `for' INIT CANNOT EXPRESS
               IN THAT ORDER -- so the init is hoisted out of the `for'. The
               target emits `addiu $s0,$zero,0x7' at 488 and
               `addiu $v1,$zero,0x10' at 489; written `k = 0x10;' first the
               two come out the other way round. 2 rows, 10 -> 8.
               `for (i = 7, k = 0x10; i > 0; i--)' measures the same 8 and is
               the same program; this spelling was kept as the plainer one. */
            i = 7;
            k = 0x10;
            for (; i > 0; i--)
            {
                *(s16 *)(p + 0x1A + i * 2) = k;
                k += 0x10;
            }
            *(s16 *)(p + 0x1A) = 0;
            for (i = 9; i >= 0; i--)
            {
                *(s32 *)(p + 0x2C + i * 4) =
                    (s32)func_s27_8002443C(p, b, (s16)(i * -0x19), (s16)i);
            }
        }
        break;
    case 4:
        for (i = 9; i >= 0; i--)
        {
            t = *(u8 **)(*(u8 **)(p + 0x2C + i * 4) + 0xC);
            *(u32 *)(t + 0xC) = *(u32 *)(t + 0xC) + 0x40404;
        }
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        for (i = 9; i >= 0; i--)
        {
            t = *(u8 **)(*(u8 **)(p + 0x2C + i * 4) + 0xC);
            *(u32 *)(t + 0xC) = *(u32 *)(t + 0xC) + 0xFFFBFBFC;
        }
        if (*(s16 *)(p + 0x16) >= 0x20)
        {
            func_s27_80024050(*(u8 **)(q + 0x60), p[0x9]);
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
            for (i = 9; i >= 0; i--)
            {
                e = *(u8 **)(p + 0x2C + i * 4);
                /* THE `i++; i--;' CANCELLED PAIR THAT USED TO SIT HERE IS
                   DELETED, AND DELETING IT IS WORTH 7 ROWS (61 -> 54) ON THIS
                   BODY. It was worth 2 rows when it was found (refsweep, on
                   the 124-row body) and it is a REGRESSION now: it held `i'
                   and the release loop's giv in the wrong registers, so `e'
                   sat in $a1 against the target's $a0 and the giv in $a0
                   against $a1. An `e++; e--;' pair here instead also reads
                   54, at any of four positions, and so does e-pair plus
                   i-pair; the i-pair alone is 61. Fewest devices wins, so
                   nothing is here now. `zg++; zg--;' is 64. */
                if (e != NULL)
                {
                    /* THE D_800814A0 READ IS HOISTED ABOVE THE e+0x1E
                       READ-MODIFY-WRITE, AND THAT IS THE TWO SURPLUS WORDS
                       THIS BODY CARRIED FOR THREE VISITS. The target
                       INTERLEAVES the two read-modify-writes --
                       `lhu e+0x1E / lw D / ori / ori / sh e+0x1E / sw D' --
                       so each load's delay is filled by the other chain's
                       `ori'. Written as two sequential RMWs the body emits
                       `lhu / nop / ori / sh' then `lw / nop / ori / sw': TWO
                       REAL nops, +2 words in this region, which the
                       whole-body histogram hid because the two abs template
                       nops were missing elsewhere (see THE REGION HISTOGRAM
                       at the top). Hoisting just the D_800814A0 read into a
                       fresh `zg' removes both: 650/61 -> 648/52 as a single
                       change. Five other spellings of the same hoist all give
                       648 words: both reads hoisted with the ors separate 55,
                       both reads with or-and-store 52, `zg' as `s32' 52, only
                       the e+0x1E read 56, stores in the other order 56.
                       The statement order of the three statements is still
                       right: the five other orders measured 62, 62, 62, 62,
                       64 against 61 on the previous body. */
                    zg = D_800814A0;
                    *(s16 *)(e + 0x1E) = *(u16 *)(e + 0x1E) | 0x8000;
                    D_800814A0 = zg | 0x8000;
                    *(s32 *)(p + 0x2C + i * 4) = 0;
                }
            }
        }
        break;
    case 7:
        if (*(s16 *)(p + 0x14) == 0)
        {
            /* the five other orders measured 68, 68, 72, 72, 78. */
            D_8008346C = 0;
            *(s16 *)(p - 0x2) = *(u16 *)(p - 0x2) | 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    case 8:
        *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) + *(u16 *)((u8 *)b + 0xE);
        *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) + *(u16 *)((u8 *)b + 0x12);
        *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) + *(u16 *)((u8 *)b + 0x16);
        func_s27_800241F8(p, b);
        if (*(s16 *)(p + 0x10) >= *(s16 *)(p + 0x12))
        {
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 9:
        if (*(s16 *)(p + 0x10) >= 8)
        {
            *(s16 *)(p + 0xA) = 7;
            *(s16 *)(p + 0x10) = 0;
            *(s16 *)(p + 0x16) = 0;
        }
        break;
    }
    *(s16 *)(p + 0x14) = 0;
}
