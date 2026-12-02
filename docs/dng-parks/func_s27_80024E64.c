/* PARK: func_s27_80024E64, csrc/ovl_dng_s27.c, agent-h40, 2026-11-23.

   TARGET 650 words. LIVE BODY IS **WORD-EXACT**: 650 words, 122 ALIGNED
   DIFFERENCES (tools/decomp/aligndiff.py; ovlverify reports 287 masked on the
   same body, which is the same body with words transposed inside three arms).
   1 member, 650 words (tools/decomp/dngfam.py), so no replication value -- it
   is worth its own 650 words.

   THE COMPENSATION WARNING THIS PARK CARRIED IS DISCHARGED. 650 used to be
   reached with the 0x40000 window at 10/10/0 against the target's 9/8/3 --
   word-exact by compensation, not by shape. The window is now 9/8/3 and
   INSTRUCTION-FOR-INSTRUCTION IDENTICAL to the target across built 232..253,
   with arm2 (built 243..250) now REGISTER-EXACT as well. Rank from 122, not
   from 139, 152 or 145. See VOLATILE-DEPENDENCE PASS, 2026-12-01 (second pass
   of the day), at the bottom -- it also REFUTES the stated cause the park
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
    u8 *e;
    u8 *r;
    u8 *t;
    u8 *tt;
    UnkVec targ;
    s16 out[3];
    s32 d;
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
            out[0] = abs(*(s16 *)((u8 *)b + 0x2) - *(s16 *)(r + 0x2));
            out[1] = abs(*(s16 *)((u8 *)b + 0x6) - *(s16 *)(r + 0x6));
            if ((*(u32 *)(*(u8 **)(q + 0x60) + 0x1C) & 0x40000) != 0)
            {
                aa = *(s16 *)((u8 *)b + 0xA) - 0x10;
                d = aa - *(s16 *)(r + 0xA);
            }
            else
            {
                aa = *(s16 *)((u8 *)b + 0xA);
                d = aa - *(s16 *)(r + 0xA);
            }
            if (d < 0)
            {
                d = -d;
            }
            out[2] = d;
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                if (*(s16 *)(p + 0x12) < out[i])
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                /* `if (aa)' duplicated arm: a free reference on `aa', worth
                   10 rows. `aa' is assigned in BOTH arms of the 0x40000 test
                   above, which is unconditional on every path here, so the
                   condition is definitely assigned -- devsweep cannot check
                   that and two of three such finds on another park were UB. */
                if (aa)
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
                aa = *(s16 *)((u8 *)b + 0xA);
                aa -= 0x10;
                *(s16 *)((u8 *)b + 0x16) = (*(s16 *)(r + 0xA) - aa) / *(s16 *)(p + 0x12);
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
            m = *(u8 **)(n + 0xC);
            tx = m[0x24];
            ty = m[0x25];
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
                k = *(s16 *)(p + 0xE) * 2;
                h = func_800BCB04((((x + *(s16 *)(k + (s32)D_8006CCD8)) << 6) + 0x20) & 0xFFE0,
                                  (((y + *(s16 *)(k + (s32)D_8006CCE8)) << 6) + 0x20) & 0xFFE0,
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
                k = *(s16 *)(p + 0xE) * 2;
                tx = tx + *(u16 *)(k + (s32)D_8006CCD8);
                ty = ty + *(u16 *)(k + (s32)D_8006CCE8);
                bx = tx;
                by = ty;
            } while (i < 8);
            tt = (u8 *)&targ;
            k = *(s16 *)(p + 0xE) * 2;
            *(s16 *)(tt + 0x2) =
                ((s32)(bx << 16) >> 10) + ((*(s16 *)(k + (s32)D_8006CCD8) + 1) << 5);
            k = *(s16 *)(p + 0xE) * 2;
            *(s16 *)(tt + 0x6) =
                ((s32)(by << 16) >> 10) + ((*(s16 *)(k + (s32)D_8006CCE8) + 1) << 5);
            *(s16 *)(tt + 0xA) = *(u16 *)((u8 *)b + 0xA) + 0x20;
            d = *(s16 *)((u8 *)b + 0x2) - *(s16 *)(tt + 0x2);
            if (d < 0)
            {
                d = -d;
            }
            out[0] = d;
            d = *(s16 *)((u8 *)b + 0x6) - *(s16 *)(tt + 0x6);
            if (d < 0)
            {
                d = -d;
            }
            out[1] = d;
            d = *(s16 *)((u8 *)b + 0xA) - *(s16 *)(tt + 0xA);
            if (d < 0)
            {
                d = -d;
            }
            out[2] = d;
            *(s16 *)(p + 0x12) = out[0];
            for (i = 1; i < 3; i++)
            {
                if (*(s16 *)(p + 0x12) < out[i])
                {
                    *(s16 *)(p + 0x12) = out[i];
                }
            }
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x12) >> 5;
            if (*(s16 *)(p + 0x12) == 0)
            {
                *(s16 *)(p + 0x12) = 1;
            }
            b->unk_0C = (*(s32 *)(tt + 0x0) - b->unk_00) / *(s16 *)(p + 0x12);
            b->unk_10 = (*(s32 *)(tt + 0x4) - b->unk_04) / *(s16 *)(p + 0x12);
            b->unk_14 = (*(s32 *)(tt + 0x8) - b->unk_08) / *(s16 *)(p + 0x12);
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
            k = 0x10;
            for (i = 7; i > 0; i--)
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
                /* cancelled pair: combine folds the two addiu, so it costs no
                   instruction (650 words either way) and buys `i' two more
                   references here -- 2 rows. `i' is the loop variable, so the
                   references are always on a defined value. */
                i++;
                i--;
                if (e != NULL)
                {
                    *(s16 *)(e + 0x1E) = *(u16 *)(e + 0x1E) | 0x8000;
                    D_800814A0 |= 0x8000;
                    *(s32 *)(p + 0x2C + i * 4) = 0;
                }
            }
        }
        break;
    case 7:
        if (*(s16 *)(p + 0x14) == 0)
        {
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
