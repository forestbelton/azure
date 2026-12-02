/* func_lo16_800165B8 -- ovl_dng_lo16, 398 target words.
   WORD-EXACT, **34 aligned differences** (was 50 for two visits).
   Worked by agent lo16-65b8 (2026-11-30), lo16-65b8-b, lo16-65b8-c and
   lo16-65b8-d (all 2026-12-01).

   MEASURED, in a PRISTINE copy of committed csrc/ + parksplice of THIS park:

       built 398 words, target 398 words, 34 aligned differences

   Remaining 34, as clusters:
     (A)  5 rows  28/29/30 + 40   the missing `addu $fp,$v0,$zero' copy of `m'
     n    1 row   131             the `n++; n--;' word (`addiu s7,s5,-32')
     (C)  6 rows  50/51 65/66 67 70/72 (+94/96 122/124 derivative)
     (E) 22 rows  296..353        the tail block's schedule
   (B) and (D) ARE CLOSED.  (D) was 9 rows and (B) 4.

   ==========================================================================
   AGENT lo16-65b8-d, 2026-12-01.  50 -> 34.  FIVE CHANGES, AND BOTH BIG ONES
   CAME FROM RETIRING A "PROVED UNREACHABLE" CLAIM IN THIS HEADER.

   BASELINE CONFIRMED FIRST: pristine `git show HEAD:csrc/ovl_dng_lo16.c' +
   parksplice of the park as it stood = 398 words / 50 rows, and `onefunc.py'
   reproduced 398/50 at 0.1 s a candidate.  csrc/, include/ and splat/
   untouched.  Every number below was measured with a 398/50 (then /46, /44)
   canary interleaved; every canary read its base.

   ----- CHANGE 10.  (B) IS CLOSED.  50 -> 46, AND THE HEADER'S STRUCTURAL
   ----- REJECTION OF THE free-doubling RECIPE WAS WRONG.

       do
       {
           m = (UnkVec *)D_80083780;        <- duplicate of the statement
       } while (func_800A4E2C(&x, &y) < 0);    above the outer loop

   The previous visit proved "(B) needs THREE extra `moved_once' movables
   ahead of insn 1037 and the carrier CANNOT be a named C variable", because
   loop.c:794 only admits a user variable when `! maybe_never', and
   `maybe_never' is set by the outer loop body's FIRST label or jump -- which
   is the `do { } while (func_800A4E2C(...))' loop at the very top.

   THAT IS TRUE FOR A CARRIER HOISTED TO A POSITION AFTER THE do-while AND
   FALSE FOR ONE HOISTED OUT OF THE do-while ITSELF.  An invariant written
   inside the do-while is moved by the do-while's own scan_loop pass into the
   do-while's PREHEADER -- which sits BEFORE the outer loop body's first label
   or jump, so `maybe_never' is still 0 there and loop.c:794 clause (a)
   applies to a user variable.  The previous visit measured the recipe only in
   the inner `for (i = -1; i < 2; i++)' loop, which IS past `maybe_never'.

   THE -dL DUMP, with the duplicate in place (the body's own numbers):
     Loop from 108 to 136: 10 real insns.            <- the do-while
     Insn 112: regno 119 (life 433), move-insn savings 2  moved to 1049
     Insn 113: regno 81  (life 432), global move-insn forces 112  moved to 1051
     Loop from 104 to 335: 94 real insns.            <- the outer for(;;)
     Insn 1049: regno 119 ... halved since already moved  moved to 1053
     Insn 1051: regno 81  ... halved since already moved  moved to 1055
     Insn  139: regno 125 (life 1) ... not desirable
     Insn  167: regno 129 (life 1) ... not desirable
     Insn  174: regno 133 (life 1) ... not desirable
     Insn 1041: regno 159 (life 65) ... halved  moved to 1057
     Insn 1043: regno 158 (life 65) ... halved  not desirable
     Insn 1045: regno 171 (life 65) ... halved  not desirable
     Insn 1047: regno 170 (life 65) ... halved  not desirable
   TWO doublings is enough: both %hi/%lo pairs end up in the INNER preheader,
   adjacent, exactly as the target has them at 0x80016704/08 and 0x8001670C/10.

   EIGHT CARRIER SETS WERE PRICED AND ALL EIGHT ARE **BYTE-IDENTICAL** (the
   emitted `.s' was diffed, not just the score) -- 398/46 every time:
     `p = (u8 *)n + 0x20;' alone                              398/50 (1 doubling,
                                                               NOT enough)
     `m = (UnkVec *)D_80083780;' alone                        398/46  <- in body
     `p' + `m' / `m' + `p' / `p' + `b' / `p' + `g'            398/46
     `p' + `b' + `g' / `p' + `m' + `b'                        398/46
     `p' + `q = p;'                                           398/70  (BAD)
     `p' + `r = (UnkSlot *)D_80082E80;'                       399/138 (BAD)
   So the minimum is in the body: ONE duplicated statement, one line.  The
   three compiler-temp movables already ahead of 1041 (139/167/174 -- 
   `high(D_80012090)', `high(D_8008146C)' and `const 31') are NOT `moved_once'
   and contribute nothing; that is the derivation the old header wanted and
   the answer is that you do not need them.
   NOTE the duplicate gives `m' a second set, which costs `m' its
   `init_alias_analysis' constant address (sched.c:440) -- but the `p'+`g'
   carrier set, which never touches `m', is byte-identical, so it costs
   nothing here.

   ----- CHANGE 11.  THE `n++; n--;' PAIR MOVES TO THE ELSE ARM.  46 -> 45.
   refsweep re-run on the 397-word body (the n pair REMOVED) ranked
   `n++/n--' before `x = D_80082E60.unk_10;' at 398/45 against 398/46 for its
   old site before the `for (;;)'.  `n' is assigned by func_8003FE78 long
   before the `if', so the gate holds on the else path too.  refsweep's other
   round-0 sites: before `n->unk_10 = ...' 397/46, before `D_800814A8 = (u32)p'
   398/47, before `for (;;)' 398/46.

   ----- CHANGE 12.  devsweep's DUPLICATED ARM, AND THIS ONE IS SAFE.  45 -> 44.

       if (g) { func_800A6C00(); } else { func_800A6C00(); }

   *** AND AFTER CHANGE 13 IT IS WORTH SIXTEEN ROWS, NOT ONE.  Re-measured on
   the 398/34 body: deleting the arms is 398/50, and replacing `if (g)' with
   `if (b)' is ALSO 398/50.  So the whole 16 rows are the `g' REFERENCE, not
   the duplicated arm: it sits OUTSIDE the tail block, which makes `g' a
   two-block pseudo (flow.c:2561) and a GLOBAL allocno, and that is what
   lands its address in `$s2' instead of `$v1'.  This is the single biggest
   lever in the body now and it was a one-row devsweep find two changes ago --
   the clearest case on this park of "a sweep's price is scoped to the body it
   was measured on".
   The second-block reference is SATURATED: adding more is inert.  `g++; g--;'
   moved into the final `if' as well, 398/34; the pair placed INSIDE both arms
   of the device, 398/34.  And a device in the TAIL block costs words --
   `if (g) {D_80082A3B = -0x24;} else {same;}' is 400/42.
   NOR DOES ANY OTHER NAME WANT A SECOND-BLOCK REFERENCE: a cancelled pair on
   `k', `b', `p', `q', `n', `i' and `v' placed inside BOTH arms of the device
   -- so the reference lands in the post-tail block, exactly like `g''s --
   measures 398/34 for all seven.  `g' is the only quantity in this body
   whose allocation class is worth changing.
   *** AND HERE IS THE TENSION THE NEXT AGENT HAS TO BREAK.  `.lreg' now says
   `Register 86 used 8 times across 50 insns; crosses 3 calls', so `g' is a
   GLOBAL allocno that crosses calls and therefore MUST have a callee-saved
   register -- which is why it gets `$s2'.  The target's `g' is in `$t0', a
   CALLER-saved temp, so the original's `g' crosses ZERO calls.  The device
   buys 16 rows by making `g' two-block and simultaneously makes it cross the
   three calls after it (func_8009FB34, func_8009D380, func_lo16_800172A0),
   which is the one thing that forbids `$t0'.  A second-block reference
   placed BEFORE those calls -- i.e. a device inside the tail block, after
   `g''s last use -- is what would give both, and it costs THREE WORDS every
   time, because splitting that block loses the cross-jumping:
     `if (g) {D_800E4938[0] = 0;} else {same;}'      401/48
     `if (g) {D_80083460h[1] |= 2;} else {same;}'    401/52
     `if (g) {D_800DCE60[3] = ...;} else {same;}'    401/59
   (each one REPLACING the final-`if' device, so `g' no longer crosses the
   calls).  So: 22 of the 34 remaining rows hang on finding a block boundary
   inside the tail block, after `*(u16 *)(g + 0xC6)' and before
   `func_8009FB34', that costs nothing.  That is the sharpest statement of (E)
   this park has had.
   THE OTHER WAY ROUND IS ALSO MEASURED AND ALSO WORSE: make `g' global by
   putting its SET in an EARLIER block instead of a use in a later one, so it
   crosses no calls.  `g = (u8 *)&D_80083160;' moved up (the `g++; g--;' pair
   left where it is in the tail):
     before `r->unk_14 |= 0x8000;'          398/40
     before `func_80096088(p, q);'          398/39
     before `for (i = 0; i < 2; i++)'       398/40
   and each of the three measures EXACTLY THE SAME with the final-`if' device
   kept as without it (40/39/40) -- which is the clean confirmation that the
   device's only job is making `g' two-block, since once the set is in another
   block `g' is global already and the device adds nothing.
   AND MOVING `g''s USES EARLIER DOES NOT LENGTHEN ITS RANGE EITHER.  The
   target's `g' is a LOCAL quantity with a long range (block positions 6..54
   of 67) and gets `$t0' because regs 2-7 are busy across it; ours is local
   and short (337..346) and gets `$v1'.  Relocating the whole
   `k = D_800DD264[...]' / `g+0xC4' / `g++;g--;' / `D_800DCE60[0..2]' GROUP
   earlier in the tail block -- legal, because `D_800DCE60' is a symbol base
   and the p/q stores are pointer bases, so sched disambiguates them and the
   relative order is not recoverable:
     to just above `*(u16 *)(p + 0xA2) |= 0x10;'     399/56
     to just above `*(s32 *)(q + 0x14) |= 0x4000;'   398/53
     to just above `*(s8 *)(q + 0x41) = 0;'          398/65
     to just above `*(u32 *)(p + 0xDC) = ...;'       398/66
   The group is where it wants to be. ***
   **Unlike the
   devsweep find this park has rejected five times, `g' IS definitely assigned
   here** -- `g = (u8 *)&D_80083160;' is ~30 statements earlier on every path,
   and it is the address of a static, so the test is always true and both arms
   are identical.  Word-neutral at 398.  (The rejected one gates on `g' at
   `p = (u8 *)n + 0x20;', where `g' is still uninitialised.  Check WHICH
   statement a devsweep find wraps before reusing this park's rejection.)

   ----- CHANGE 13.  (D) IS CLOSED: 9 ROWS.  44 -> 35.  SIX STORES REWRITTEN
   ----- AS STRUCT MEMBER REFERENCES.  THIS IS THE RESULT WORTH CARRYING AWAY.

   *** A `*(T *)(ptr + off)' STORE AND A `ptr->field' STORE ARE NOT THE SAME
       PROGRAM TO THE SCHEDULER.  `true_dependence' (cdk-gcc-b18 sched.c:
       835-862) DISCARDS a store/load dependence when
         MEM_IN_STRUCT_P(store) && rtx_addr_varies_p(store)
           && GET_MODE(store) != QImode && GET_CODE(addr) != AND
           && ! MEM_IN_STRUCT_P(load) && ! rtx_addr_varies_p(load)
       and `MEM_IN_STRUCT_P' is set by expand_expr for a COMPONENT_REF,
       an ARRAY_REF on a real array and an aggregate-typed INDIRECT_REF --
       and NOT for `*(s16 *)(q + 0x88)'.  So every cast-pointer store in a
       park body is a FALSE MEMORY DEPENDENCE that pins every later
       stack-slot load behind it. ***

   HOW IT WAS FOUND, and this is the cheap route: the `.sched' dump's LOG_LINKS
   line for the pinned load.  func_80094988's two argument loads are

     (insn 463 ... (set (reg:SI 6 a2) (zero_extend (mem:QI (plus (reg 30 $fp)
                                                           (const_int 16))))))
        deps: 410 413 416 422 430 433 + REG_DEP_ANTI 405

   i.e. it depended on SIX stores, and the dump prints `mem/s:' for exactly
   the ones it did NOT depend on (438/443/450 = `r->unk_1E', `r->unk_1C',
   `r->unk_28').  `mem/s' IS `MEM_IN_STRUCT_P'.  Read that flag in the dump;
   it names the lever directly.

   *** AND NO STRUCT TYPE IS NEEDED TO GET `MEM_IN_STRUCT_P'.  THIS IS THE
       PART TO REUSE.  `expr.c:5332-5350', the INDIRECT_REF case, sets it
       whenever **the deref's operand is a PLUS_EXPR** ("if address was
       computed by addition, mark this as an element of an aggregate"), as
       well as for an aggregate type or `&aggregate'.  So the flag turns on
       the CAST'S POSITION and nothing else:
         *(s16 *)(q + 0x88)   operand is a NOP_EXPR (the cast) -> plain `mem'
         *((s16 *)q + 0x44)   operand is a PLUS_EXPR          -> `mem/s'
       Moving the cast from the whole address onto the BASE is the entire
       device.  It is also why `*((u8 *)r + 0x24)' was ALREADY `mem/s' in the
       dump while every `*(T *)(q + off)' in the same body was not -- a
       difference that looks like nothing in the C and decides the schedule.
       Both spellings were measured and are BYTE-IDENTICAL at 398/35 (emitted
       `.s' diffed), so the body keeps the pointer form and the park now
       invents NO struct at all. ***

   The six that had to change, ALL SIX TOGETHER (the dependence set has to be
   emptied -- any subset leaves the load pinned).  Index units are the cast
   type's, so the byte offset is the index times the element size:
     *(s16 *)((u8 *)m + 0xA) = v;    -> *((s16 *)m + 0x5) = v;
     *(s16 *)(q + 0x88) = v;         -> *((s16 *)q + 0x44) = v;
     *(s16 *)(q + 0x8A) = v;         -> *((s16 *)q + 0x45) = v;
     *(u16 *)(p + 0xA2) |= 0x10;     -> *((u16 *)p + 0x51) |= 0x10;
       (the FIRST of the two, above `*(u32 *)((u8 *)r + 0xC) = ...')
     *(s32 *)(q + 0x5C) = (s32)n;    -> *((s32 *)q + 0x17) = (s32)n;
     *(s32 *)(q + 0x58) = (s32)n;    -> *((s32 *)q + 0x16) = (s32)n;
   `*(u32 *)((u8 *)r + 0xC)' is deliberately LEFT as a whole-address cast: 463
   never depended on it, because `r' has a one-set symbol address and
   init_alias_analysis already disambiguates it.  The equivalent struct-member
   spelling, through two park-local typedefs with explicit `u8 pad' arrays
   (`UnkDngLo16Q' for the five q/p offsets and `UnkDngLo16M' for m+0xA), was
   how this was found and measures the same 398/35 byte for byte; so does a
   full-width `UnkDngLo16Q' covering every q/p offset the body touches
   (0x13..0x118).  All three spellings are one program.  The pointer form is
   in the body because it claims nothing about either object's layout.

   THE SUBSET TABLE (each on the 398/44 body; b1 = m+0xA, b2 = q+0x88/0x8A,
   b3 = p+0xA2, b4 = q+0x5C/0x58):
     b1 44   b2 44   b3 43   b4 41
     b2+b4 41   b1+b2+b4 41   b1+b3+b4 39   b2+b3+b4 37
     b1+b2+b3+b4 (= the body)  **35**
   So it is strictly all-or-nothing and the full set is 6 rows better than the
   best subset.  THAT IS THE SHAPE TO EXPECT from this lever: a half-applied
   alias fix looks like a 1-3 row nudge.

   AND CONVERSION IS NOT FREE EVERYWHERE -- measured on the 35-row body, the
   same rewrite applied to other sites is INERT or WORSE:
     the SECOND `*(u16 *)(p + 0xA2) |= 0x10;' (tail block)      398/45
       and in any combination with the four below it costs the word: 399/46
     `*(s8 *)(q + 0x41)' + `*(s8 *)(q + 0x42)'                  398/35 (inert)
     `*(u32 *)(p + 0xDC)' + `*(u32 *)(p + 0xE0)'                398/35 (inert)
     `*(s32 *)(q + 0x14) |= 0x4000'                             398/35 (inert)
     `*(s32 *)(q + 0x14) &=' + `*(s32 *)(q + 0x1C) &='          398/35 (inert)
     `*((u8 *)r + 0x24/0x25)' stores, and the func_8009FB34 reads 398/35 (inert)
     `p[0x13]', `p+0x94', `p+0x118', `p[0x9A]', `p+0x9C'        398/43
     `*(s16 *)(q + 0x2A)' read and write                        397/45
     `*(u32 *)((u8 *)r + 0xC)'                                  398/41
     `*(u8 **)((u8 *)r + 0x2C)' (both arms + the `(s32)&' arg)  398/39
     ALL of the above together (the "convert everything" body)   398/64
   So this is a PER-SITE lever, not a style: convert the set that pins the
   load you are trying to free, and nothing else.  The all-in body is 29 rows
   WORSE than the six.

   *** FOR THE DISPATCHER: `UnkSlot' (include/structs.h) already has
   `u8 pad_24[0x4]' covering r+0x24/0x25/0x26 and stops at 0x2C, so
   `r->pad_24[0]' etc. would give the same MEM_IN_STRUCT_P without a new type
   -- and r+0x2C needs the struct extended.  Both are include/ changes, which
   this agent must not make; and measured here they are inert (r24/r26) or a
   regression (r2c, 39), so there is no reason to make them for THIS function. ***

   ----- CHANGE 14.  THE `g++; g--;' PAIR MOVES TO JUST ABOVE
   ----- `D_800DCE60[0] = k;'.  35 -> 34.  AND IT RETIRES THE PARK'S
   ----- "POSITION-INSENSITIVE" CLAIM FOR THE THIRD TIME.
   The park had 306 whole-group relocations of `g = ...; g++; g--;' measured
   on the 398/50 body with "every position inside the tail block is exactly
   50".  Separating the PAIR from its assignment -- which that sweep never
   did, because it moved the three statements as a GROUP -- is worth a row
   once (D) is closed.  Found by `refsweep --body' on a 46-row body with the
   `g' pair REMOVED, and re-measured by hand at 398/34.

   AND ALL THREE PAIR SITES ARE NOW RE-SWEPT ON THE 34-ROW BODY, 98 top-level
   statement boundaries each, control-flow statements and declarations
   excluded.  Each pair removed and re-inserted at every position, the other
   two left where they are:
     `g' pair: 34 is the best, and SIX positions tie at 34 -- before
       `D_800DCE60[0] = k;' (in the body), `D_800DCE60[1] = ...',
       `D_80083460h[1] |= 2;', `D_80082A3B = -0x24;', `D_80081484 = 0;' and
       `D_80081470 = 0;'.  All six are in the tail block, after `g''s first
       use; nothing earlier reaches 34.
     `n' pair: 34 is the best and the body's own site (before
       `x = D_80082E60.unk_10;') is one of the two that reach it.
     `x' pair: 34 is the best VALID score.  ** THE 33 IS UNDEFINED BEHAVIOUR.
       `x++; x--;' before `m = (UnkVec *)D_80083780;' measures 398/33, and
       that statement is ABOVE the `if' that assigns `x' on both paths, so it
       reads an uninitialised local.  It is the devsweep trap in refsweep
       clothing -- a HAND sweep found it, so the gate is not devsweep's
       problem, it is any sweep's.  DO NOT LAND IT.  The next-best valid x
       sites are 34: before `b = (u8 *)0x80010000;' (the body's own),
       `g = (u8 *)&D_80083160;' and `*(u16 *)(p + 0xA2) |= 0x10;'. **

   ----- WHAT I RE-MEASURED FROM THE OLD TABLES, BECAUSE THE ALLOCATION MOVED.
   The brief's rule paid: half the park's prices changed.  On the 398/46 body:
     remove `n++; n--;'                      397/62  (was "397/50, ZERO rows")
     remove `g++; g--;'                      398/60  (was 398/87)
     remove `x++; x--;'                      397/71  (was 397/76)
     `__asm__("" ::"r"(g));' after `g--;'    398/58  (was 398/62)
     `__asm__("" : "=r"(g) : "0"(g));' same  399/60  (was 399/64)
     pure use REPLACING `g++; g--;'          398/60  (was 398/64)
     change 9 REVERTED                       398/48  (+2, same sign as before)
   On the 398/44 body: x pair worth a word + 25 rows, g pair 11 rows, n pair a
   word + 17 rows.  **THE n PAIR IS NO LONGER FREE IN ROWS**, so the old
   advice "pair any (A)/(C) attempt with removing `n++; n--;'" now costs 16-17
   rows before the fix has bought anything.  Any (A) or (C) fix has to beat
   that, or find a different word.

   ----- (A): FOUR MORE SPELLINGS, ALL DEAD.  The target materialises
   `&D_80083780' into $v0 and COPIES it (`addiu $v0,$v0,%lo' /
   `addu $fp,$v0,$zero' / `addu $a0,$fp,$zero'); the candidate lands the %lo
   straight in $s8 and has no copy -- one RTL insn fewer.  The previous visit
   proved the copy dies in **cse1**, not combine.  I tried using an EXISTING
   local as the lo_sum's destination, reassigned LATER so cse1 cannot
   propagate it past that point -- `p' (reassigned 6 statements later), `q',
   `g', `b':
     `p = (u8 *)D_80083780; m = (UnkVec *)p;'             398/46 (identical)
     same with `n++; n--;' removed                        397/62 (= no change)
     `q' as the intermediate, n pair removed              397/62 (= no change)
     `g' as the intermediate, n pair removed              397/62 (= no change)
     `b' as the intermediate, n pair removed              401/70
   The reassignment does not save the copy: no extra word appears in any of
   them.  (A) still needs a real BASIC-BLOCK boundary between the `lo_sum' and
   the copy, and nothing instruction-free makes one -- jump1 runs before cse1
   and deletes an empty `do { } while (0)' and a jump-to-next-insn, so the
   label is gone before cse1 sees it.

   ----- (C): THE reorg MECHANISM IS NOW FULLY DERIVED.  Read this before
   spending anything on it.  The target's four slots are
     0x800166B4  bnez -> .L167D8, slot `addu $a0,$fp,$zero'   (break 1)
     0x800166C4  bnez -> .L167D8, slot `addu $a0,$fp,$zero'   (break 2)
     0x800166D8  bne  -> .L167DC, slot `addiu $s1,$zero,0x7'  (break 3)
     0x800167C0  j    -> .L167DC, slot `addiu $s1,$zero,0x7'  (loop exit)
   and the candidate's are
     break 1  -> $L35, slot `move $4,$fp'          same as the target
     break 2  -> $L21, slot `lui $2,%hi(D_8008146C)'   <- THE ONE FAULT
     break 3  -> $L35, slot `move $4,$fp'          target has `li $17,7'
     loop exit-> $L39, slot `li $17,7'             same as the target
   Delay slots execute unconditionally, so break 2's slot setting $a0 is what
   makes `addu $a0,$fp,$zero' REDUNDANT at break 3 (reorg.c's
   `redundant_insn' check inside `fill_slots_from_thread'); reorg then skips
   it, takes the NEXT thread insn (`i = 7') and redirects break 3 past it.
   Break 3 is therefore a CONSEQUENCE of break 2, not a separate fault, and
   break 1 is fine in both because its own fall-through insn is a `jal', which
   cannot go in a slot.  **So (C) is ONE question: why does break 2 take its
   fall-through `lui' instead of the target thread?**  `fill_eager_delay_slots'
   (reorg.c:3870-3955) tries the target thread first only when
   `mostly_true_jump' > 0 and otherwise tries the FALL-THROUGH first.
   **AND `fill_simple_delay_slots' IS RULED OUT**, which halves the search:
   its forward scan can only steal when `target == 0' (reorg.c:3236), and for
   a conditional jump with a label `target = JUMP_LABEL (insn)' is non-zero
   (:3186).  So break 2's `lui' came from `fill_eager_delay_slots' and from
   nowhere else, and (C) reduces to `mostly_true_jump' (reorg.c:1345-1465)
   for break 2 against break 3.
   Read the evidence carefully: break 1 gets a target-thread insn only
   because its own fall-through insn is a `jal', which `eligible_for_delay'
   refuses, so break 1 says NOTHING about its own prediction.  break 3's
   fall-through insn (`li $6,-1024') IS eligible and was NOT taken, so break 2
   and break 3 genuinely differ -- and all three are `NE'-shaped forward
   branches out of the same loop, so `LABEL_OUTSIDE_LOOP_P' alone cannot be
   the discriminator.  The next step is a hand-trace of `mostly_true_jump'
   (`rare_destination' and the `condition' switch) for break 2 and break 3,
   plus `fill_slots_from_thread's `opposite_needed' test for break 3's
   fall-through steal.  The insn stream from break 1 to break 2 is identical
   to the target's, so nothing in the C before that point is implicated.
   Closing (C) adds a word.
   AND IT IS NOT A SPELLING OF THE CONDITIONS -- five tried on the 398/34
   body, four of them byte-identical:
     `if (0x1F != D_8008146C)'                       398/34 (identical)
     `if ((s16)D_8008146C != 0x1F)'                  398/34 (identical)
     `if (func_80033BC0(0x1389))' without the `!= 0' 398/34 (identical)
     `if (D_80012090)' without the `!= 0'            398/34 (identical)
     `v = D_8008146C; if (v != 0x1F)'                399/40
   The `lui $2,%hi(D_8008146C)' that break 2 steals is the first insn of test
   3 under every spelling of test 3 that compiles to the same code, so the
   lever is not in the source text of the tests.

   ----- (E), 22 rows, UNMOVED.  The MEM_IN_STRUCT_P lever does NOT reach it:
   the tail block's pinned load pair (`lbu $a0,0x24($s6)' / `lbu $a1,0x25($s6)'
   at target 330/332, candidate 339/340) has the same shape as (D)'s, but
   every combination of tail-block store conversions is inert at 35 or costs
   the word (table above).  The previous visit's sched1 derivation still
   stands on this body, with the insn numbers renamed: 806 = `high(D_80083160)',
   813 = `lo_sum' -> reg/v 86 = `g', block total time 75.
     ;; ready list at T-49: 813 (1), now 813          <- 813 is ALONE, forced
     ;; ready list at T-50..T-55: 806 (7f000001) + one other each time
     ;; ready list at T-56: 806 (7f000001), now 806
   813 becomes ready at T-49 because its last consumer went at T-48; 806 then
   loses six tie-breaks.  The target's `addiu $t0' is at block position 6 of
   67 with uses at 44 and 54, i.e. it becomes ready EARLY and loses ~37
   tie-breaks.  One datum the previous visit did not have: the two (D)-style
   argument loads 463/465 print INSN_PRIORITY **5** against their competitors'
   4, 4 and 1, so they WIN on the first key and never reach the LUID
   tiebreak -- they are not boosted (no 7f000001) and the fix is not a second
   set.  Lowering a priority means shortening the longest downstream chain.

   THE (E) LOADS CANNOT BE FREED BY THE (D) LEVER, AND THE SOURCE SAYS WHY.
   The tail block's pinned pair is insns 930/932,
     (set (reg:SI 4 a0) (zero_extend (mem/s:QI (plus (reg/v:SI 82)
                                                     (const_int 36)))))
   depending on stores 819/825/833/836/841/846/849/865/790 -- and the loads
   are themselves **`mem/s' AND QImode**.  Both of `true_dependence's discard
   disjuncts need the load to be a non-struct scalar, and the second also
   needs `GET_MODE (x) != QImode'.  A `u8' read through a struct pointer fails
   both, whatever the stores look like.  That is the whole reason every
   tail-block conversion measures inert, and it is a structural NO, not a
   tuning: don't re-price it.

   ANY DEVICE PLACED INSIDE THE TAIL BLOCK DESTROYS IT, measured five ways on
   the 398/35 body.  The tail block's 22 rows are ONE list-scheduling decision
   over ONE basic block (no label 0x80016A5C..0x80016B60), and a duplicated
   arm -- the only instruction-free way to give `g' an early READ without the
   barrier the pure-input asm brings -- splits that block:
     `if (g) {S;} else {S;}' around `*(u16 *)(p + 0xA2) |= 0x10;'   399/92
     ... around `*(s32 *)(q + 0x14) |= 0x4000;'                     399/64
     ... around the `UnkDngLo16Name13' block copy                   398/61
     ... around `k = D_800DD264[...];'                              399/58
     ... around `*(s8 *)(q + 0x41) = 0;'                            398/56
   Change 12's arm works precisely because it is OUTSIDE this block, in the
   final `if'.  An early use of `g' is still the right idea for (E); there is
   no instruction-free, block-preserving way to spell one found so far.

   RE-MEASURED ON THE 398/35 BODY (the g-address and store-order entries,
   because change 13 moved `g' from $v1 to $s2 and closed the lui->addiu gap
   from 13 insns to 8 against the target's 2):
     change 9 REVERTED                                              398/37
     `__asm__("" ::"r"(g));' after `g--;'                           399/37
     pure use REPLACING `g++; g--;'                                 398/45
     remove `n++; n--;' / `g++; g--;' / `x++; x--;'    397/52 / 398/46 / 397/60
     `*(s16 *)(g + 0xC4) = k;' as a struct ref                      398/35
     `D_800DCE60[1] = *(u16 *)(g + 0xC6);' as a struct ref          398/35
     both of those together                                         398/35
   WHERE THE TWO COMPENSATION WORDS ARE, which the park had never located:
   the `x' pair's word is `lbu $2,16($sp)' at the TOP of the tail block (the
   target has no such load there) and the `n' pair's is `addiu s7,s5,-32'.
   The target's two words we lack are (A)'s `addu $fp,$v0,$zero' and (C)'s
   second `addu $a0,$fp,$zero'.  So (A) and (C) are a MATCHED PAIR: closing
   both lets BOTH cancelled pairs go, and that is 5 + 6 + 1 + 1 = 13 rows,
   not 11.  Closing only one of them cannot be measured at 398 words without
   paying 17 rows for the `n' pair or 25 for the `x' pair.

   ==========================================================================
   EARLIER VISITS' MEASUREMENTS.  **EVERY SCORE BELOW WAS TAKEN ON A BODY
   THAT NO LONGER EXISTS** (the 398/50 one, four changes ago), so treat each as
   a direction and not a price -- seven of the ones I re-measured had moved.

   WHAT LANDED THE WORDS AND THE FIRST NINE CHANGES (agent -b, 2026-11-30/-12-01)

   1. `(s16)' ON func_8009A350's THIRD ARGUMENT.  396 -> 397 words, 92 -> 88.
      The target sign-extends `i' at the call (`sll $a2,$s1,16 / sra $a2,$a2,16'
      at 0x80016714/18).  DO NOT TOUCH the `s16 func_8009A350(s16, s16, s32,
      u16 *);' prototype: csrc/ovl_dng_lo16.c:1665 is a landed caller passing
      an s32.  The cast at this call site is the whole fix.
   2. CANCELLED PAIRS -- 397 -> 398 words, 88 -> 76.  WORD-EXACT.  Three pairs;
      all three must read a DEFINITELY-ASSIGNED name.  (`n' pair re-sited by
      change 11.)
   3. `xx'/`yy' -- load x and y ONCE for the func_800A2B04 block.  76 -> 73.
      `x'/`y' are address-taken (&x,&y -> func_800A4E2C) so every read is a
      fresh `lbu'; the target has ONE pair feeding both the r+0x24/0x25 stores
      and the call.  The LATER `func_8009A21C(x, y, 0x300)' must keep reading
      `x'/`y' directly -- the target reloads there (0x800167F8/FC).
   4. `ex'/`ey' -- SPLIT `(x << 6) + 0x20' out of the inner address.  73 -> 66.
      `fold' reassociates `a + CONST + b' so the constant attaches to the LAST
      operand and parentheses do not stop it; only a separate statement does.
   5. `i = 7;' MOVED BELOW func_800A2B04.  66 -> 63.  Delay slots; see (C).
   6. SWAPPED `r->unk_1E/unk_1C = 0x1000' WITH `*(s32 *)(q + 0x5C/0x58) = n'.
      63 -> 55.  Two POINTER bases sched cannot disambiguate keep their source
      order, so for THAT KIND OF PAIR the target's store order is the source
      order.  *** Change 13 adds the condition the old note missed: this is
      only true while BOTH stores are plain casts.  A `mem/s' store is
      disambiguated from a scalar load -- that is (D). ***
   7. `*((u8 *)0x80012D6C + i)' INSTEAD OF `D_80012D6C[i]'.  55 -> 52, as a
      PAIR with a cancelled pair, because the constant form is one word
      shorter (397/53 alone).  The symbol spelling materialises the full
      address out of the loop; the target keeps only the high half out and
      folds the low half into the `lbu'.  `extern u8 D_80012D6C[];' is kept as
      a breadcrumb; it is no longer referenced.  Declaring a size changes
      nothing (398/55 for `[2]' and `[4]').
   8. `*(u16 *)(p + 0xA2) |= 0x10;' SWAPPED ABOVE `*(u32 *)((u8 *)r + 0xC) =
      0x2C808080;'.  52 -> 51.  `r' has a SYMBOL base and `p' a pointer base,
      so init_alias_analysis disambiguates them and the target's own stream
      puts `sw $v1,0xC($s6)' BETWEEN the `lhu' and the `sh' of the p+0xA2 RMW.
   9. `*(s8 *)(q + 0x42) = 0;' MOVED DOWN below `*(u32 *)(p + 0xE0) = ...'.
      52 -> 51 alone, 50 paired with 8.  Re-measured TWICE as a 2-row cost to
      revert (398/52 at base 50, 398/48 at base 46), so it stays -- but it
      makes the source DISAGREE with `sb $zero,0x42($s3)' at 0x80016AD0 and
      the row it saves is difflib re-aligning, not a fault closed.

   THE SWEEPS.  All five were empty at 52, 51, 50 AND -- re-run by agent -d
   after each of its changes -- at **46**, at **35** and at **34**.  Every one
   of the fifteen runs reported the body's own base, so none was contaminated.
   The 34-row cycle in full: refsweep 2812 points "no cancelled pair helps";
   devsweep 105 statements x 19 names = 2100/round, "no wrapper helps";
   stmtsweep "2 movable assignment(s)", "no safe move helps"; widthsweep "no
   width change helps"; partsweep "no partition helps".  The two finds this
   visit took from them (changes 12 and 14) both came from a run on a
   DIFFERENT body -- devsweep at base 46 and refsweep at base 46 with the `g'
   pair removed -- which is the whole argument for re-running them after every
   change rather than once.  At base 34 they are genuinely exhausted:
     refsweep 2736 insertion points "no cancelled pair helps"
     stmtsweep "2 movable assignment(s)" -- structurally blind here, because
       almost every statement is a store through a cast pointer and its model
       only moves `name = <expr>;'
     widthsweep / partsweep  no change (partsweep now says "no partition
       helps" rather than "no two locals hold the same expression", because
       change 10's duplicate gives it two sites to look at)
     devsweep  the one find that matters is change 12, above.
   Also exhausted on the 398/50 body and NOT re-run since: 2075 single
   statement moves/adjacent swaps; 4962 pairs of non-overlapping adjacent
   swaps; 2404 pair re-sites (3 pairs x 15 names x 100 positions); 306
   whole-group relocations of `g = ...; g++; g--;', `b = (u8 *)0x80010000;'
   and `x++; x--;' to every statement boundary in the function.  Those three
   statements were position-insensitive at 50.  THE PAIR RE-SITE SPACE IS NOW
   KNOWN TO BE STALE -- change 11 found a better site for the `n' pair at base
   46 -- so the `x' and `g' pair sites are worth re-running too.

   REJECTED, with the body each was measured on (all pre-change-10):
     396/92: m++/m-- after `m = ...'                          397/99
     396/92: func_8003DB4C((int *)D_80083780, 6)              397/88 (identical)
     396/92: `n->unk_08 = m;' below func_8003DB4C             397/91
     55: `D_800DCE60[3] = ...' moved up after `[0]'           398/56
     55: `g = (u8 *)&D_80083160;' moved down to `k ='         398/55 (no change)
     55: `t = *(u16*)(b+0x20A2); k = D_800DD264[(s16)t]'      399/64
     53: symbol in place of `m' at the DB4C call / the store  397/53 (identical)
     53: `extern UnkVec D_80083780s __asm__("D_80083780");'   397/53 (identical)
     52: g / x pair doubled or tripled                        398/52 (saturated)
     52: do { g++; g--; } while (0) / do { x++; x--; } ...    398/56 / 398/54
     52: D_800DCE60[3] split value/store, 20 placements  398/52 best, 78 worst
     50: func_8009FB34's args in locals `rx'/`ry', 4 anchors  398/58 -- all
         four anchors score the same, so NAMING the loads is the cost
     50: `g' declared `s16 *', `g[0x62]'/`g[0x63]'            398/50 (identical)
     50: `*(u16 *)0x800120A2'/`0x800120A0' in place of `b'    398/83 -- this is
         what PROVES `b = (u8 *)0x80010000'; two constant addresses do not
         share a `lui' and the target feeds both `lhu's off one `$s1'.
     50: each pair REVERSED, alone and in all 7 combinations: g and x reversed
         are 398/50 (identical); anything containing `n--; n++;' is 397/50 --
         the pair's word needs the increment FIRST.  (And `n--' first is
         pointer-underflow UB.)
     50: (A) condition 1 and 2 reached instruction-free --
         `m2 = D_80083780; m = m2; __asm__("" ::"r"(m2));'    398/50
         `m2 = D_80083780; m = m2; __asm__("" : "=r"(m) : "0"(m));'  398/50
         both BYTE-IDENTICAL (emitted `.s' diffed).  The copy dies in cse1.
     50: the whole (A) family with `n++; n--;' removed        397/50 (all)
     50: SPLITTING `g' or `b' into two names (4 ways)         398/50 (identical)
     50: duplicate `p = (u8 *)n + 0x20;' in the INNER for     399/98 -- the
         free-doubling shape in the WRONG loop; see change 10.
     50: `__asm__("" ::"r"(g));' at top AND mid-block         399/61

   REJECTED AS UNSAFE -- DO NOT RE-MEASURE INTO THE BODY: devsweep's find at
   the 66/55/52/51/50 bases is `if (g) { p = (u8 *)n + 0x20; } else { same; }',
   one row, and `g' is uninitialised there.  Change 12 is a DIFFERENT site
   where `g' is assigned; do not confuse them.

   A SWEEP HAZARD, recorded so it is not rediscovered: a hand double-swap
   sweep over "statements ending in `;'" reported 398/49 by swapping `break;'
   with `retry:;' -- which makes `goto retry' LEAVE the outer `for (;;)'.
   `break;', `continue;', `goto X;' and `LABEL:;' all end in a semicolon and
   all change control flow when moved.  It was the only find in 4962 pairs.

   DO NOT USE THE `do {...i--;} while (i >= 0)' LOOP TO PIN loop.c's
   `threshold'.  At 45 real insns, 477/493/505 (life 2, savings 2) are MOVED
   and 521/533/549 (life 2, savings 2) are REFUSED, no `halved' line between
   them and `already_moved' is per-call (loop.c:1643-1645), so insn_count is
   constant at 45 across all six.  Unexplained.  `insn_count' IS the dump's
   "N real insns" (filled loop.c:690, printed :699).  After change 10 the
   threshold question is moot for this body: the dump shows all four refused.

   ==========================================================================
   NEXT AGENT, IN ORDER (agent lo16-65b8-d).

   WHAT IS CLOSED -- DO NOT SPEND IT AGAIN:
     * (B) and (D).  Both are in the body.
     * The free-doubling carrier space: 8 sets priced, all byte-identical.
     * The MEM_IN_STRUCT_P conversion of every OTHER site in the body: 11
       groups priced, all inert or worse (table above).
     * (A) conditions 1 and 2, and the four reassigned-intermediate spellings.
     * All five sweeps at base 46.

     1. (E), 22 rows, THE ONLY BIG ONE LEFT.  `g' must become a long-lived
        quantity so ascending allocation reaches $t0 (reg 8).  Two concrete
        openings this visit found and did not spend:
        (a) the two (D)-style argument loads in the tail block print
            INSN_PRIORITY 5 against competitors at 4/4/1, so they win on
            sched's FIRST key.  `priority()' is the longest downstream chain,
            so SHORTENING what those loads feed is the lever -- not a second
            set, not a device: they carry no 7f000001 boost to remove.
        (b) the pair-re-site spaces are now DONE on the 34-row body (see
            change 14) -- all three pairs are at a best-scoring site and the
            only better number is undefined behaviour.  Do not re-sweep them
            until something else moves the allocation again.
     2. (C), 6 rows, and it is now ONE question (above): why does break 2 fill
        from its fall-through?  Read `fill_simple_delay_slots''s forward scan
        and `mostly_true_jump' for that branch.  It adds a word, and the `n'
        pair now costs 17 rows to give back, so price the word first.
     3. (A), 5 rows.  Needs a real basic block between the `lo_sum' and the
        copy and nothing instruction-free survives jump1.  Lowest value.
     4. All five sweeps were re-run EMPTY on the 398/35 body (refsweep 2812
        points, devsweep 2100/round "no wrapper helps", stmtsweep,
        widthsweep, partsweep), and again on the 398/34 body -- see the
        sweeps section.  Every run reported its own base, so none was
        contaminated.

   DECLARATIONS
   extern u8 D_80083498[];
   extern u8 D_80045340[];
   extern u8 D_80082E80[];
   extern s16 D_80083228;
   extern u8 D_80012D6C[];
   extern s16 D_800DCE60[];
   extern s32 D_800E4938[];
   extern s32 D_800E3540;
   extern s32 D_80081484;
   extern s32 D_80081470;
   extern s8 D_80082A3B;
   extern u8 *D_800E3D18;
   extern s32 D_800E3D80[];
   extern s32 D_800E3CF8[];
   extern s32 D_800E3D48[];
   extern u8 D_800DD078[];
   extern u8 D_800DD090[];
   extern u8 D_800DD0A8[];
   extern u8 *D_800DD274[];
   extern u8 *D_800DCFB0[];
   extern u16 D_800DD264[];
   extern u16 D_800DD26C[];
   typedef struct UnkDngLo16Name13
   {
       u8 unk_00[0xD];
   } UnkDngLo16Name13;
   UnkNode *func_8003FE78(s32, UnkNode *, s16);
   s32 func_80042900(s8 *, s8);
   void func_80089AA0(u8 *, UnkVec *, u8 *);
   void func_80094988(u8 *, u8 *, s16, s16);
   void func_800489F4_4(u8 *, s32, s32, s32) __asm__("func_800489F4");
   void func_80096088(u8 *, u8 *);
   void func_800A2B04(UnkVec *, s32, s32);
   s16 func_8009FB34(u16, u16);
   void func_8009D380(void);
   UnkNode *func_800A6C00(void);
   UnkNode *func_800BC26C(void *, s16, s32, s32);
   END DECLARATIONS */
void func_lo16_800165B8(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *q;
    u8 *b;
    u8 *g;
    s32 i;
    s32 d;
    s32 v;
    s32 k;
    u8 c;
    u8 x;
    u8 y;
    u16 t;
    u8 xx;
    u8 yy;
    s32 ex;
    s32 ey;

    D_800DCF5A = 1;
    n = func_8003FE78(0, (UnkNode *)D_80083498, 0x53);
    n->unk_10 = (u32)func_80089AA0;
    func_8004491C(n, (u32)D_80045340);
    m = (UnkVec *)D_80083780;
    n->unk_08 = m;
    func_8003DB4C((int *)m, 6);
    r = (UnkSlot *)D_80082E80;
    n->unk_0C = (u32)r;
    func_8003DB4C((int *)r, 0xC);
    p = (u8 *)n + 0x20;
    D_800814A8 = (u32)p;
    D_800E3D7C = p;
    p[0x13] = 0;
    q = p;
    if ((D_80082E60.unk_16 & 1) == 0)
    {
        for (;;)
        {
            do
            {
                m = (UnkVec *)D_80083780;
            } while (func_800A4E2C(&x, &y) < 0);
            if (D_80012090 != 0)
            {
                break;
            }
            if (func_80033BC0(0x1389) != 0)
            {
                break;
            }
            if (D_8008146C != 0x1F)
            {
                break;
            }
            d = func_800BCB04((x << 6) | 0x20, (y << 6) | 0x20, -0x400);
            for (i = -1; i < 2; i++)
            {
                func_8009A350(x, y, (s16)i, &t);
                if ((t & 0x8000) != 0)
                {
                    goto retry;
                }
                ex = (x << 6) + 0x20;
                ey = (y << 6) + 0x20;
                if (abs((func_800BCB04((ex + (D_8006CCD8[i & 7] << 6)) & 0xFFE0,
                                       (ey + (D_8006CCE8[i & 7] << 6)) & 0xFFE0,
                                       -0x400) &
                         0xFF) -
                        (d & 0xFF)) >= 0x21)
                {
                    goto retry;
                }
            }
            break;
        retry:;
        }
    }
    else
    {
        n++;
        n--;
        x = D_80082E60.unk_10;
        y = D_80082E60.unk_12;
    }
    xx = x;
    yy = y;
    *((u8 *)r + 0x24) = xx;
    *((u8 *)r + 0x25) = yy;
    func_800A2B04(m, xx, yy);
    i = 7;
    func_8009A21C(x, y, 0x300);
    v = func_800BCB04(*(u16 *)((u8 *)m + 0x2), *(u16 *)((u8 *)m + 0x6), -0x400);
    *((s16 *)m + 0x5) = v;
    *((s16 *)q + 0x44) = v;
    *((s16 *)q + 0x45) = v;
    *((u16 *)p + 0x51) |= 0x10;
    *(u32 *)((u8 *)r + 0xC) = 0x2C808080;
    *((s32 *)q + 0x17) = (s32)n;
    *((s32 *)q + 0x16) = (s32)n;
    r->unk_1E = 0x1000;
    r->unk_1C = 0x1000;
    r->unk_28 = D_80080A80;
    func_80094988(p, q, x, y);
    *(s32 *)(q + 0x14) &= 0xFFEFFFFF;
    do
    {
        func_800489F4_4((u8 *)r, D_800DD078[i], 0, 0);
        D_800E3D80[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD0A8[i], 0, 0);
        D_800E3CF8[i] = r->unk_08;
        func_800489F4_4((u8 *)r, D_800DD090[i], 0, 0);
        D_800E3D48[i] = r->unk_08;
        i--;
    } while (i >= 0);
    D_800E3D18 = (u8 *)D_800E3CF8;
    if ((s16)func_80042900((s8 *)q, 0xA) != 0)
    {
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DD274;
        func_8003DB94((u8 *)r, (s32)D_800DD274[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
    }
    else
    {
        func_800489F4_4((u8 *)r, 0xB0, 0, 1);
        *(u8 **)((u8 *)r + 0x2C) = (u8 *)D_800DCFB0;
    }
    *(s16 *)(p + 0x94) = -1;
    *(s16 *)(p + 0x118) = 0;
    *(s16 *)(q + 0x2A) = 0x400 - (((u16)D_80083228 + 0x100) & 0xE00);
    func_800BC26C(D_80083498, 1, (s32)((u8 *)r + 0x2C), (s32)(p + 0x2A));
    p[0x9A] = 0xFF;
    *(s32 *)(q + 0x1C) &= 0xFFEFFFFF;
    func_80096088(p, q);
    r->unk_14 |= 0x8000;
    for (i = 0; i < 2; i++)
    {
        c = *((u8 *)0x80012D6C + i);
        *(p + i + 0xFA) = c;
        if (c == 2)
        {
            *(p + i + 0xFA) = 1;
        }
    }
    x++;
    x--;
    b = (u8 *)0x80010000;
    g = (u8 *)&D_80083160;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x14) |= 0x4000;
    *(UnkDngLo16Name13 *)(q + 0x34) = *(UnkDngLo16Name13 *)0x8001020C;
    *(s8 *)(q + 0x41) = 0;
    *(u32 *)(p + 0xDC) = 0x2C808080;
    *(u32 *)(p + 0xE0) = 0x2C808080;
    *(s8 *)(q + 0x42) = 0;
    k = D_800DD264[(s16)(*(u16 *)(b + 0x20A2))];
    *(s16 *)(g + 0xC4) = k;
    g++;
    g--;
    D_800DCE60[0] = k;
    D_800DCE60[2] = 0;
    D_800DCE60[1] = *(u16 *)(g + 0xC6);
    D_800DCE60[3] = D_800DD26C[(s16)(*(u16 *)(b + 0x20A0))];
    D_800E4938[0] = 0;
    D_800E4938[1] = (s32)n;
    D_800E4938[2] = 0;
    D_80083460h[1] |= 2;
    *((u8 *)r + 0x26) = func_8009FB34(*((u8 *)r + 0x24), *((u8 *)r + 0x25));
    *(s8 *)(p + 0x9C) = -2;
    func_8009D380();
    D_800E3540 = 0;
    D_80081484 = 0;
    D_80081470 = 0;
    func_lo16_800172A0(m, D_800DCE60[3]);
    D_80082A3B = -0x24;
    if ((*(u16 *)(b + 0x3714) & 4) != 0)
    {
        if (g)
        {
            func_800A6C00();
        }
        else
        {
            func_800A6C00();
        }
    }
}
