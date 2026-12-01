/* PARK -- func_s70_80024C14, ovl_dng_s70. 266 words target, 261 words built,
   101 aligned differences. Batch 45, agent h224. dngfam: ONE MEMBER, 266
   words, so nothing replicates off it.

   The other three stubs of this unit LANDED in the same run (func_s70_8002401C
   265/0, func_s70_8002466C 280/0, func_s70_80024B48 51/0), so this is the only
   thing between ovl_dng_s70 and 100%.

   NO DONOR EXISTS. dngtwin --unit reports no carved sibling at ratio >= 0.70.
   dngcallee's best overlap is 5 of 10 symbols reached by SEVEN functions, i.e.
   the noise tier, and NO landed body in the tree touches the PSX scratchpad at
   0x1F800000 at all -- a `grep -l' for D_1F80001C over every C file in csrc
   and in docs/dng-parks comes back EMPTY, which is why there is no donor row
   anywhere above. The whole body below was derived from the listing; the walk
   skeleton
   and the D_80083160 +0x8D0 cursor idiom come from the LANDED in-unit sibling
   func_s70_80024440 (csrc after integration; 139 words, 0 differing), which is
   the same tag-chain walk.

   NOT the same body as docs/dng-parks/func_s63_80024D58.c. That park is the
   s63 bank's 339-word mesh renderer with a -0x570 frame and its 16x16 grid in
   the FRAME; this one is 266 words, -0x458, and keeps its colour grid in the
   SCRATCHPAD. They are installed by the same state-3 spawn in their banks'
   dispatchers (func_s63_8002401C / func_s70_8002401C) but they are not a
   family and dngfam agrees. Its local map is still worth reading for the
   descriptor-versus-array question; its phase layout is not this one's.

   WHAT IT DOES, derived entirely from the listing. A tag-chain walk: run the
   body on p, then `n = *(UnkNode **)(p - 8)', `p = (u8 *)n + 0x20', until the
   chain ends, returning 0. The parameter is SPILLED to its incoming home slot
   at sp+0x458 and reloaded there at the top of every walk iteration and again
   in the tail, which is how you can tell `p' and the body cursor `q' are two
   locals and not one. Three phases per node:

   PHASE A seeds eight words of the scratchpad with a grey ramp:
   `(func_800644B8((i + *(s16 *)(q + 0x48)) * 1200) >> 7) + 0x20' splatted into
   all three colour bytes, i counting DOWN from 7 (the giv decrements, and i is
   used in the value so check_dbra_loop cannot have reversed it).

   PHASE B is a 16x16 projection: for j then i, build the SVECTOR
   (q+0xC + i*64, q+0xE + j*64, q+0x10), RotTransPers it into vtx[i][j],
   subtract q+0x4 / q+0x6 from the input's x and y IN PLACE, take
   func_80064710 of the sum of their squares, and write a second grey ramp into
   the scratchpad cell. The scratchpad row stride is 64 and the column stride 4,
   so the grid is u32 [16][16] at 0x1F800000 and phase A fills the first eight
   words of row 0 -- which phase B then overwrites. That is the ROM's
   behaviour, not a transcription error: both loops address 0x1F800000 + i*4
   and phase B's j = 0 pass covers phase A's range.

   PHASE C emits one semi-transparent POLY_G4 per cell over the inset square
   `m .. 14 - m', where m is `7 - *(s16 *)(q + 0x48)' clamped at 0 from below.
   Each prim takes 0x24 bytes of D_80083160's +0x8D0 cursor (sizeof POLY_G4),
   its four colours from the scratchpad corners [j][i] [j+1][i] [j][i+1]
   [j+1][i+1], its four vertices from vtx[i][j] [i][j+1] [i+1][j] [i+1][j+1] as
   WORDS, and goes on OT row 0 through addPrim with no depth index. After the
   loops one DR_MODE of 0xC bytes is cut from the same cursor and handed to
   func_80067F20 with GetTPage(0, 2, 0, 0).

   FOUR FACTS READ OFF THE LISTING THAT ARE NOT GUESSES

   * `sv' IS UNSIGNED 16-BIT, NOT AN SVECTOR. Every read of sp+0x18/0x1A is
     `lhu', and SVECTOR's vx is `short' so it would be `lh'. The sign
     extension the listing does show -- `sll 16' / `sra 16' before each
     `mult' -- is cse forwarding the stored subtraction result and widening it,
     not a reload, which is why the FIRST read after the RotTransPers call is a
     real `lhu' (the call is a cse barrier) and the second is not.
   * THE TWO `long *' OUT PARAMETERS ARE ONE REUSED LOCAL. sp+0x420 is both
     RotTransPers' third argument and the phase B scratch that gets written
     twice (`sw $v0, 0x420($sp)' then `sw $v1, 0x420($sp)'); it is
     address-taken, so each assignment is a real store and each use is the
     forwarded register. A non-address-taken local would emit neither store.
   * EVERY `* 1200' AND `* 100' IS A PLAIN CONSTANT MULTIPLY. The listing's
     sll/addu/subu/sll chains are cc1psx's synthesis of them; writing the
     decomposition is the mistake the levers file prices at 17 rows.
   * THE 0xFFFFFF addPrim MASK IS HOISTED INTO A CALLEE-SAVED REGISTER in the
     prologue (`lui'/`ori' before any save completes), as in the landed
     func_s70_80024440. That is free, not a lever.

   THE ONE FAULT, AND IT IS A loop.c GIV-COMBINATION FAULT, NOT ALLOCATION

   All 101 rows are a uniform whole-body register rename -- candidate
   s2/s3/s1/s8 against target s3/s2/s3/s6 and so on -- plus five missing words,
   and both have ONE cause. The target leaves its scratchpad addresses PARTLY
   UNREDUCED and this body reduces them completely, which costs it two
   long-lived values; with two fewer allocnos competing, every callee-saved
   name after the first sits one position early.

   Precisely, from the target listing:

     phase B store   target:  sll $a0, $s1, 2 / lui $t0, 0x1F80 /
                              addu $a0, $a0, $t0 / addu $a0, $s3, $a0
                              -- the whole address recomputed, and a `nop'
                              left in the back branch's delay slot
                     built:   one `addu' off a reduced giv plus
                              `addiu $s1, $s1, 4' in that delay slot
     phase C reads   target:  $s3 = i*4 + 0x1F800000 reduced on i only,
                              $fp = j*64 recomputed per outer iteration,
                              `addu $v1, $fp, $s3' per inner iteration, four
                              loads at 0x0/0x40/0x4/0x44 off $v1
                     built:   ONE doubly-reduced giv, +4 inner and +64 outer
     and the target SPILLS its outer loop bound to sp+0x428 (8 more bytes of
     frame, 0x458 against 0x450) and REMATERIALISES `g' as
     `lui %hi / addiu %lo / lw 0x0(reg)' at all SIX of its uses, where this
     body keeps &D_80083160 in a callee-saved register. Three symptoms, one
     pressure difference.

   THE MECHANISM, CONFIRMED FROM THE `-da' `.loop' DUMP of this body:

     Insn 401: giv reg 218 src reg 88 benefit 2 used 1 lifetime 1 mult 4 add 0
     Insn 403: giv reg 87  src reg 88 benefit 4 used 1 lifetime 7 mult 4
               add (reg:SI 215)
     Insn 406: dest address src reg 88 benefit 5 used 1 lifetime 1 mult 4
               add (reg:SI 215)
     giv at 403 combined with giv at 406
     giv of insn 401 not worth while, 0 vs 60
     giv at 406 reduced to (reg:SI 308)

   The `c' pointer giv (403) and the MEM-address giv (406) carry the SAME
   add_val, reg 215, so loop.c COMBINES them and reduces one register for
   both; in the target they must differ, so they cannot combine and the
   MEM givs are left to the runtime `addu'. reg 215 is itself
   `j*64 + reg 216', and the outer pass then reduces THAT:

     Insn 713: giv reg 215 src reg 89 benefit 4 used 1 lifetime 65 mult 64
               add (reg:SI 216)
     giv at 713 reduced to (reg:SI 312)
     giv of insn 710 not worth while, 0 vs 74      -- plain j*64, add 0
     giv of insn 714 not worth while, 0 vs 74      -- plain j*4,  add 0

   So the discriminator is ADD_VAL, not cost: a giv whose add_val is 0 is
   priced at 0 benefit and left alone (which is why the target's `sll $fp' and
   `sll $s4' survive in BOTH bodies), and a giv whose add_val is a register is
   reduced. The register in question is the hoisted 0x1F800000:

     Insn 127: regno 122 (life 65), savings 1  moved to 748

   -- `move_movables' lifts the `lui' out of BOTH loop nests, and once the
   constant is a register it becomes an add_val and the address becomes
   reducible. THE TARGET DOES NOT HOIST IT: its `lui $t0, 0x1F80' sits inside
   the phase B inner loop at 0x80024DA4. The test is loop.c:1730,
   `(threshold * savings * m->lifetime) >= insn_count' with
   `threshold = (loop_has_call ? 1 : 2) * (1 + n_non_fixed_regs)' at
   loop.c:631; the giv side is loop.c:3996,
   `v->lifetime * threshold * benefit < insn_count' with threshold from
   loop.c:3359. Both cited against scratch/gcc-src/cdk-gcc-b18/loop.c.

   SO THE THING TO TRY NEXT, and I did not reach it: a spelling in which the
   0x1F800000 constant is NOT a loop-invariant movable, so that no address giv
   acquires a register add_val. Four ways in were measured and all four made it
   worse (table below) because every one of them still leaves fold free to
   reassociate the constant out to the front of the sum. The untried route is
   to stop fold reassociating at all -- a VAR_DECL holding the grid base that
   is WRITTEN somewhere inside the walk loop, so `invariant_p' fails on it in
   the j and i loops and `simplify_giv_expr' cannot use it as an add_val. That
   is the opposite polarity of docs/matching-levers.md's "A CONSTANT INSIDE A
   HOISTED ADDRESS IS UNREACHABLE BY ANY CAST", and this park is the witness
   that the polarity exists.

   EVERY SPELLING MEASURED, all with aligndiff, all against this body

     | the scratchpad grid spelled                        | words | rows |
     | `c = (u32 *)(j * 64 + (i * 4 + 0x1F800000))' and   |  261  |  101 |
     |   c[0] c[0x10] c[1] c[0x11]              (KEPT)    |       |      |
     | the same with the addends reversed,                |  261  |  101 |
     |   `(i * 4 + 0x1F800000 + j * 64)'                  |       |      |
     |   -- NOT MEASURABLE, fold canonicalises it         |       |      |
     | no `c' at all, four inline                         |  257  |  111 |
     |   `*(u32 *)(j * 64 + (i * 4 + 0x1F8000NN))'        |       |      |
     |   -- four separate `lui'/`ori' pairs, unshared     |       |      |
     | `c = (u32 *)(i * 4 + 0x1F800000)' then             |  253  |  105 |
     |   c[j * 16] c[j * 16 + 16] c[j * 16 + 1] ...       |       |      |
     | `c = (u32 *)(i * 4 + 0x1F800000)' then             |  253  |  105 |
     |   `d = (u32 *)((u8 *)c + j * 64)', d[0] d[0x10]... |       |      |
     | phase B's store ALSO routed through `c'            |  261  |  100 |
     | `volatile' on phase B's scratchpad store           |  261  |  101 |
     |   -- NOT MEASURABLE here; it does not stop the     |       |      |
     |   reduction, because the giv is on the pointer     |       |      |
     |   and not on the MEM                               |       |      |
     | `DVECTOR vtx[16][16]' with the phase C reads as    |  258  |  119 |
     |   `*(u32 *)&vtx[i][j]'                             |       |      |

   READ THE 253/105 ROW AS THE IMPORTANT ONE. Two structurally independent
   perturbations of the phase C address -- the j term moved into the index, and
   the j term moved into a second pointer local -- give the IDENTICAL residue.
   By the brief's own rule that means the cause is not in that block, and it is
   the reason I stopped sweeping spellings there and went to the dump instead.

   The `DVECTOR' row is worth noting because it INVERTS the landed in-unit
   sibling's measured fact. func_s70_80024440's comment prices `DVECTOR xy[2]'
   against `s32 xy[2]' at 21 aligned rows in favour of DVECTOR, on a
   MEM_IN_STRUCT_P argument. Here the plain `s32' array is 101 rows and
   DVECTOR is 119, and it also comes out THREE WORDS SHORTER -- so the fact
   does not transfer from a 139-word two-element array to a 266-word 16x16
   one, and I would not try it again before the giv fault is closed.

   DECLARATIONS
   s32 func_800644B8(s32);
   s32 func_80064710(s32);
   END DECLARATIONS

   func_80067F20 is already declared in include/structs.h:2067 as
   `void func_80067F20(u32 *, s32, s32, s32, s32)' -- do NOT add a local
   declaration for it, a `void *' last parameter is a conflicting type and the
   unit will not compile. GetTPage, RotTransPers, SetPolyG4 and SetSemiTrans
   come from common.h and are the listing's func_80066460, func_80065420,
   func_80066708 and func_80066640, resolved through splat/common_syms.txt.
   `0x1F800000' and `0x1F80001C' are PLAIN CONSTANTS, not symbols: splat's
   `%hi(D_1F80001C)' / `%lo(D_1F800004)' renderings are its lui/addiu pairing
   heuristic, and the giveaway is that it calls the giv's own `addiu $s3, $s3,
   4' increment a `%lo'. Do not declare an extern for them.    *** UPDATE, batch 46, agent a70c14: 262 words / 96 rows (was 261/101). ***

   PHASE B's STORE ADDRESS IS NOW WORD-EXACT AND UNREDUCED. Two lines: a
   pointer local for the i term, with the j term added at the MEM.

       b2 = (u32 *)(i * 4 + 0x1F800000);
       *(u32 *)((u8 *)b2 + j * 64) = w0 + (w0 << 8) + (w0 << 16);

   Phase B then emits the target's `sll i*4 / lui / addu / addu j*64' with NO
   giv at all: the `lui' at word 16 matches and the spurious `move s4,s1' copy
   of j*64 is gone. 261 -> 262 words, 101 -> 96 rows. The SAME two-step in
   PHASE C is WORSE (254/97) -- `c' has four uses there, so it is reduced and
   combined.

   STILL FOUR WORDS SHORT, ALL IN PHASE C, and they are two facts:
     (1) the j-level giv `j*64 + 0x1F800000' is still REDUCED ($s5, +64 per
         outer iteration) where the target recomputes `sll $fp, $s2, 6' per
         outer iteration and adds it per INNER iteration, `addu $v1,$fp,$s3'.
         Worth 1 word.
     (2) the inner bound `15 - m' is HOISTED OUT OF THE OUTER LOOP here (one
         `move s6,v1') where the target recomputes it per outer iteration
         (`addiu $v0,0xF' / `subu $s7,$v0,$s1', off `i' not `m') and SPILLS
         the outer bound to sp+0x428 -- which is the 8 extra frame bytes,
         0x458 against 0x450. Worth 3 words.
   Re-measured ON THIS BODY, these phase C spellings are all exactly 262/96,
   fold canonicalising them to one thing: `(i*4+C) + j*64',
   `(u32 *)(i*4+C) + j*16', and `jj = j*64;' hoisted to its own statement.
   `c[j*16]'-style indexing and a b/c two-step both measure 254/97.

   *** WORD-EXACT, batch 46 agent a70c14: 266/266 words, 45 rows. ***
   devsweep found the last four words, on a body with phase B's store address
   already un-reduced. TWO DUPLICATED ARMS, both with a DEFINITELY-ASSIGNED
   condition (gate 2 checked: `m' is assigned by the if/else immediately above
   the loops, `j' is the enclosing for-init), so neither rests on UB:
       if (m) { *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x24; } else { same }
       if (j) { c = (u32 *)(j * 64 + (i * 4 + 0x1F800000)); }  else { same }
   262/96 -> 266/45. refsweep on the same body reached 266/92 with three
   cancelled pairs instead (i++/-- in phase B, w0++/--, g++/-- before `dm'),
   so there are at least two independent routes to word-exactness.

   *** 266/266 WORDS, 18 ROWS -- plain C, no devices. agent a70c14. ***
   This supersedes the devsweep body below in the same session. Three changes
   from the 261/101 park, each measured alone:

     1. PHASE B's store through a pointer local for the i term, j added at the
        MEM:  b2 = (u32 *)(i * 4 + 0x1F800000);
              *(u32 *)((u8 *)b2 + j * 64) = ...;
        Nothing is strength-reduced in phase B then, which is what the target
        does.  261/101 -> 262/96.
     2. PHASE C's grid pointer becomes a BIV, not a giv: `b' is initialised in
        the OUTER loop body and `b++' is the last statement of the inner body,
        and the j term is a named outer-body local `jj':
              jj = j * 64;
              b = (u32 *)(m * 4 + 0x1F800000);
              for (i = m; i < 15 - m; i++) { ... c = (u32 *)((u8 *)b + jj);
                                             ... b++; }
        THIS IS THE WHOLE REMAINING FAULT OF THE OLD PARK. As a giv, `c's
        add_val absorbs j*64, so one register carries i*4 + j*64 + base and
        the target's per-iteration `addu $v1, $fp, $s3' disappears; as a biv,
        `c = b + jj' is a giv with mult 1 and benefit 2, which loop.c prices
        at 0 after `benefit -= add_cost * biv_count' (loop.c:3961) and leaves
        alone -- so the add is emitted. It also restores the per-outer-
        iteration `sll $fp, $s2, 6' and the `15 - i' bound recomputation, and
        the SIX rematerialisations of &D_80083160 (which are PRESSURE-driven:
        drop one long-lived value and gcc keeps the global in a callee-saved
        register and the body loses ten words).
     3. Nothing else. The park's old `vtx'/DVECTOR and address-spelling table
        still holds.

   WHAT IS LEFT, 18 rows / 4 register, 1 immediate, 1 opcode, 12 position:
     * phase B, 4 rows: the first `sw $v0, 0x420($sp)' (the pre-division w0,
       which is address-taken so it is a real store) sits at word 89 here and
       at word 95 -- the `bgez' delay slot -- in the target, with `addiu
       $v1,$v1,0x1F' moving the other way. Scheduling, not spelling.
     * phase C, the rest: `i = m' and `b's initialisation (`sll m*4 / lui /
       addu') are HOISTED OUT of the outer loop here (words 131-134) and are
       in the outer BODY in the target (133, 138-140), because `m * 4' is
       outer-loop-invariant. Writing it as `i = m; b = (u32 *)(i * 4 + ...);
       for (; i < 15 - m; i++)' stops the hoist but costs a word: 265/21.
       A `m++; m--;' in the outer body is 268/95. The testable claim for the
       next agent: make b's initialiser read a value that is SET in the outer
       loop without adding a word.

   *** BEST: 266/266 WORDS, 15 ROWS (the body below). agent a70c14. ***
   = the 266/18 body plus ONE redundant guard around the whole phase C inner
   loop:  if (m < 15 - m) { ... }
   It is a TAUTOLOGY inside the outer loop (m <= j < 15 - m there, so
   m < 15 - m holds) and therefore costs nothing and reads nothing
   uninitialised -- but it IS a device, and the device-free body is the same
   thing without it at 266/18. 18 -> 15 rows; it is what makes the inner
   loop's entry guard the loop's FIRST insn, which dbr then steals into the
   outer back branch's delay slot (`addiu $t0,$zero,1' at target word 209)
   exactly as the target does.
   ALL FOUR SWEEPS ARE EMPTY on the 266/18 body (refsweep, devsweep,
   stmtsweep, widthsweep, two rounds each); partsweep says no two locals hold
   the same expression.

   *** BEST: 266/266 WORDS, 13 ROWS (the body below). agent a70c14. ***
   = the 266/15 body with the phase B multiply's operands SWAPPED:
       w0 = (0x20 - *(s16 *)(q + 0x48)) * w0 / 32;
   That alone is 15 -> 13 rows. It fixes `mflo' -- the target puts the product
   in $v1 and keeps w0's pre-division value in $v0 (so that value is still
   live and its `sw ... 0x420($sp)' can sit in the `bgez' delay slot); with
   the operands the other way round the product takes $v0 and the store has
   to happen before the `mult'. The cost is one register row, `mult $v1,$v0'
   against the target's `mult $v0,$v1'.
   A third local for the multiplier (`w1 = 0x20 - ...; w0 = w0 * w1 / 32;')
   is 267/17; hoisting the `lh' into `k' first is 266/20; an (s32) cast on the
   multiplier is 266/15.

   *** BEST: 266/266 WORDS, 7 ROWS -- 0 register, 0 opcode, 1 immediate,
       6 position, 0 branch displacement. ONE fault left. agent a70c14. ***

   TWO MORE CHANGES ON TOP OF THE 266/13 BODY, both worth reading:

   (a) THE MULTIPLIER'S READ MUST BE AN ARRAY REF, NOT A CAST-AND-ADD:
           w0 = w0 * (0x20 - ((s16 *)q)[0x24]) / 32;
       not `*(s16 *)(q + 0x48)'. 13 -> 7 rows, and it closed the WHOLE phase B
       residue (the `sw $v0,0x420($sp)' position, the `mult' operand order and
       the `mflo' register, five rows, which three different spellings of the
       multiply had failed to move).
       WHY: `w0' is address-taken, so `w0 = <big expr>;' is a real store to
       sp+0x420, and the next statement LOADS from q+0x48. A plain
       `*(s16 *)(q + 0x48)' is not MEM_IN_STRUCT_P, so sched.c must assume the
       store and the load may alias and cannot reorder them -- the store is
       pinned BEFORE the load, which kills w0's register at the `mult' and
       forces `mflo $v0'. An ARRAY_REF sets MEM_IN_STRUCT_P, the
       fixed-scalar-versus-varying-struct rule says no alias, and sched1 then
       sinks the store past the `mflo' exactly as the target does -- where dbr
       puts it in the `bgez' delay slot.
       Only the MULTIPLIER's read needs to change: converting all three reads
       of q+0x48 is 8 rows, converting only the multiplier's is 7.
   (b) With (a) in place the multiply goes back to the NATURAL operand order
       `w0 * (0x20 - ...)', which is what gives `mult $v0,$v1'. (The swapped
       order from the 266/13 body is 8 rows once (a) is in.)
   (c) `c = (u32 *)(jj + (u32)b)' rather than `(u32 *)((u8 *)b + jj)' -- the
       target's `addu $v1, $fp, $s3' has jj as rs. Worth 1 row.

   THE ONE REMAINING FAULT, and it is a cse canonicalisation, not allocation:
   `b's initialiser compiles to `sll $v0, $s5, 2' -- it reads $s5 = m -- and so
   has no dependence on `i = m' and sched1 floats it to the TOP of the outer
   loop body (words 133, 135, 136, with `move s1,s5' at 137). The target reads
   $s1 = i (`sll $v0, $s1, 2' at word 138) and therefore emits it LAST, after
   `i = m' (133), jj (134), j*4 (135) and the bound (136, 137).
   cse1's make_regs_eqv (cse.c) picks ONE canonical register for the {m, i}
   class and it picks m; note that the inner loop's BOUND insn in the same
   block reads $s1, so the two sites are decided at different times (the bound
   is hoisted out of the inner loop and re-canonicalised by cse2, after
   `i = m').
   MEASURED AND REJECTED against this body: writing the initialiser
   `(u32 *)(i * 4 + ...)' with `i = m;' split out of the for head (identical
   code, cse rewrites i to m); `i++; i--;' immediately after `i = m' (13 on
   the previous body, identical); `(u32 *)0x1F800000 + m' and
   `&((u32 *)0x1F800000)[m]' (identical); `b' as a reduced giv inside the
   inner loop instead of a biv (255/60); dropping `jj' (256/50);
   `m++; m--;' in the outer body (270/48).
   ALL FOUR SWEEPS ARE EMPTY ON THIS BODY -- refsweep, devsweep (680
   candidates a round), stmtsweep and widthsweep all return `final 7 rows,
   266/266 words'; partsweep says no two locals hold the same expression.
   They were also run, and were also empty, on the 266/18, 266/15 and 266/13
   bodies on the way here.

   THE TESTABLE CLAIM FOR THE NEXT AGENT, and it is a loop.c claim now, not a
   cse one. The target's `sll $v0, $s1, 2' reads the BIV REGISTER, which is
   what loop.c's own giv initialisation emits (emit_iv_add_mult with
   bl->initial_value in the inner preheader, i.e. LAST in the outer body, with
   the `addiu $s3, $s3, 4' at the loop end). So in the ROM `b' is very likely a
   REDUCED GIV, not the source-level biv it is here -- which also explains why
   the initialiser reads $s1 and why it sits last. The blocker is that as a
   giv, `c = jj + b' is derived from it (simplify_giv_expr's GENERAL_INDUCT
   case adds b's benefit and returns the combined expression), so the
   per-iteration `addu $v1, $fp, $s3' folds away and the body loses words --
   measured: `b' as an unconditional giv inside the inner loop is 255/60,
   and dropping `c' as well is 263/90.
   The lever to try is loop.c:5016 -- `if (GET_CODE (p) == CODE_LABEL &&
   ! giv->always_computable) giv->cant_derive = 1' -- which makes a
   CONDITIONALLY SET giv underivable, so `b' would still be reduced while
   `c = jj + b' stops being a giv. A duplicated arm around `b's assignment
   inside the inner loop is the obvious way in and all four conditions I tried
   come out ONE WORD SHORT, so the shape is close but something else then
   collapses: `if (j)' 265/35, `if (m)' 265/25, `if (t)' 265/35,
   `if (jj)' 265/30 (all with the outer-body `b' init and the `b++' removed).
   The 265/25 row is the one to pick apart.
   Also measured and rejected on this body: the inner bound as a shared `e'
   computed before the outer loop (266/23) or in the outer body (264/42);
   `i++; i--;' before `return 0;' and at the end of the outer body (both
   identical at 266/7); a cancelled pair on `i' between `i = m' and the
   initialiser (identical); `(u32 *)0x1F800000 + m' and
   `&((u32 *)0x1F800000)[m]' for the initialiser (both identical).

*/






s32 func_s70_80024C14(u8 *p)
{
    Unk80083160 *g = &D_80083160;
    u8 *q;
    UnkNode *n;
    POLY_G4 *t;
    u32 *dm;
    u32 *c;
    u32 *b;
    s32 jj;
    u32 *b2;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u16 sv[4];
    s32 vtx[16][16];
    s32 w0;
    s32 w1;

    while (1)
    {
        q = p;
        for (i = 7; i >= 0; i--)
        {
            k = (func_800644B8((i + *(s16 *)(q + 0x48)) * 1200) >> 7) + 0x20;
            *(u32 *)(i * 4 + 0x1F800000) = k + ((k << 8) + (k << 16));
        }
        for (j = 0; j < 16; j++)
        {
            for (i = 0; i < 16; i++)
            {
                sv[0] = *(u16 *)(q + 0xC) + i * 64;
                sv[1] = *(u16 *)(q + 0xE) + j * 64;
                sv[2] = *(u16 *)(q + 0x10);
                RotTransPers((SVECTOR *)sv, (long *)&vtx[i][j], (long *)&w0, (long *)&w1);
                sv[0] = sv[0] - *(u16 *)(q + 0x4);
                sv[1] = sv[1] - *(u16 *)(q + 0x6);
                w0 = (func_800644B8((func_80064710((s16)sv[0] * (s16)sv[0] +
                                                   (s16)sv[1] * (s16)sv[1]) >>
                                     2) *
                                        100 -
                                    (*(s16 *)(q + 0x48) << 8)) >>
                      7) +
                     0x20;
                w0 = w0 * (0x20 - ((s16 *)q)[0x24]) / 32;
                b2 = (u32 *)(i * 4 + 0x1F800000);
                *(u32 *)((u8 *)b2 + j * 64) = w0 + (w0 << 8) + (w0 << 16);
            }
        }
        if (*(s16 *)(q + 0x48) < 7)
        {
            m = 7 - *(s16 *)(q + 0x48);
        }
        else
        {
            m = 0;
        }
        for (j = m; j < 15 - m; j++)
        {
            if (m < 15 - m)
            {
                jj = j * 64;
                b = (u32 *)(m * 4 + 0x1F800000);
                for (i = m; i < 15 - m; i++)
                {
                    t = (POLY_G4 *)*(u32 *)(g->unk_00 + 0x8D0);
                    *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x24;
                    c = (u32 *)(jj + (u32)b);
                    *(u32 *)&t->r0 = c[0];
                    *(u32 *)&t->r1 = c[0x10];
                    *(u32 *)&t->r2 = c[1];
                    *(u32 *)&t->r3 = c[0x11];
                    SetPolyG4(t);
                    SetSemiTrans((u8 *)t, 1);
                    *(u32 *)&t->x0 = vtx[i][j];
                    *(u32 *)&t->x1 = vtx[i][j + 1];
                    *(u32 *)&t->x2 = vtx[i + 1][j];
                    *(u32 *)&t->x3 = vtx[i + 1][j + 1];
                    addPrim((u32 *)(g->unk_00 + 0xB0), t);
                    b++;
                }
            }
        }
        dm = (u32 *)*(u32 *)(g->unk_00 + 0x8D0);
        *(u32 *)(g->unk_00 + 0x8D0) = (u32)dm + 0xC;
        func_80067F20(dm, 0, 0, GetTPage(0, 2, 0, 0), 0);
        addPrim((u32 *)(g->unk_00 + 0xB0), dm);
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
