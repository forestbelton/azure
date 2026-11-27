/* PARK: func_b38_80174688, csrc/ovl_dng_b38.c, agent-h399 (after
   agent-h225), 2026-11-26.

   TARGET 245 words.  BEST BUILT 245 WORDS -- THE MISSING WORD IS FOUND --
   27 ALIGNED DIFFERENCES (was 244 / 33 on arrival).  `aligndiff
   --breakdown': 0 register-only, 0 immediate/displacement, 1 opcode,
   26 position, 0 branch displacement.  1 member, 245 words (dngfam.py;
   `--landed' says ONE family is left in the whole carved set and it is not
   this one).  dngtwin: no carved sibling at 0.70.  NOT a table owner
   (MYTABLES.txt and JTCHECK.txt agree the unit's stubs own no jump table),
   so there is no arm order to settle and the zero-register residue is not
   masking one.

   VERDICT, REVISED.  h225 called this "ALLOC is wrong and SHAPE is wrong".
   Neither is now true: the word count is exact, and the partition has ZERO
   register rows and ZERO immediate rows.  Every register, every save, the
   frame and all 245 words are the target's.  What is left is ONE fault --
   the POSITION of the `rec' setup block relative to the unaligned block
   move -- expressed as 13 deletions and 13 insertions of the same insns
   plus one opcode row.

   WHAT THIS BODY IS.  Unchanged from h225 and still correct: the draw/step
   callback func_b38_80174260 installs on its 0x201 node through
   func_8004491C.  It walks the node tag chain, and per node seeds a
   two-element SVECTOR array with (+-w, 0, 0), rotates it about the record's
   +0xC centre by the negated D_80083160.unk_C8 camera angle through
   func_800DBA90's 0x20-byte record, projects both vectors with RotTransPers,
   accumulates a screen-space min/max box, and hangs TWO semi-transparent
   POLY_G4 gradient quads (0x24 bytes each off D_80083160.unk_00 + 0x8D0) on
   the OT row at the last projection's depth, plus one DR_MODE.  Returns 0.

   THE MISSING WORD: THE TARGET LOADS EACH SCREEN HALF TWICE, ONCE SIGNED
   FOR THE COMPARE AND ONCE *UNSIGNED* FOR THE INSERT, AND THE UNION NEEDS A
   PLAIN-`u16' VIEW.  This is the whole of h225's fault (4) and it is one
   line.  Read it straight off the listing, at both halves:

       801747CC  lh  $a0, 0x48($sp)     <- vx, for the two `slt'
       801747D0  lhu $v1, 0x48($sp)     <- vx, for the two inserts
       80174808  lh  $a0, 0x4A($sp)     <- vy, for the two `slt'
       8017480C  lhu $v1, 0x4A($sp)     <- vy, for the two inserts

   The two loads are not one load reused: they differ in SIGNEDNESS, which
   is why cse cannot equate them -- `sign_extend' against `zero_extend' --
   and why no `volatile' or statement-order device is needed.  The vx pair
   already came out right from the bit-field view, because inserting into
   the LOW 16-bit field needs the value clean and gcc emits its own `lhu';
   the vy insert is `sll $v0, $v1, 16' followed by an `or', and the shift
   discards the high bits, so with a SIGNED source combine happily reuses
   the `lh' and the body is one word short.  Writing the two vy inserts as
   `xy.u.vy', where `u' is a THIRD union view spelled

       struct { u16 vx; u16 vy; } u;

   buys the `lhu' and nothing else: 245 words, 27 rows, and no `andi'.

   AND THE VIEW'S SPELLING IS THE WHOLE POINT, WHICH IS WHY h225 PRICED THIS
   AT 248 / 41 AND WROTE IT OFF.  Measured here, from the same body:

       | third view as `u32 vx : 16; u32 vy : 16' bit-fields, vy inserts  | 248 | 41 |
       | the same, all FOUR inserts                                       | 248 | 41 |
       | third view as plain `u16 vx; u16 vy', vy inserts                 | 245 | 27 |

   The first row reproduces h225's figure exactly, so its measurement was
   sound; the diagnosis attached to it ("it does buy the second load but
   costs three `andi' masks") was a fact about the BIT-FIELD view only.  A
   `u32:16' bit-field read is an `extzv' that needs masking; a plain `u16'
   member at an aligned halfword offset is just an `lhu'.

   THE BLKmode WORRY IS SETTLED BY MEASUREMENT, and it is the reason this
   was not tried: h225's own DVECTOR result (`struct { s16 vx, vy; }' is
   forced BLKmode by stor-layout.c because STRICT_ALIGNMENT holds and
   TYPE_ALIGN 16 is below TYPE_SIZE 32) predicts that a plain 16-bit pair
   cannot sit in a register.  IT STILL CANNOT -- but it does not have to.
   Inside a union whose `s32 w' member sets the union's own alignment to 4,
   the union keeps SImode, `mn' and `mx' stay in $s2/$s3 exactly as before,
   the frame does not grow, and the sub-struct's BLKmode is irrelevant
   because `xy' is address-taken (it is RotTransPers' out-parameter) and
   lives in memory anyway.  So the recorded DVECTOR fact is about a
   STANDALONE type, not about a view inside a union -- a distinction worth
   carrying.

   WHAT IS LEFT: 27 ROWS, ONE FAULT, AND IT IS THE BLOCK MOVE'S POSITION.
   The target's order before the `jal func_800DBA90', with the frame's `rec'
   at 0x28($sp):

       35  addiu $a0, $sp, 0x28          the call's own argument
       36  andi  $s3, $s3, 0xFFFF
       37  andi  $s2, $s2, 0xFFFF
       38  lui   $t0, %hi(D_80083160)
       39  addiu $t0, $t0, %lo(D_80083160)
       40  lhu   $v0, 0xC8($t0)          the angle, READ EARLY
       41  lw    $t0, 0x58($sp)          v's address, reloaded
       42  addiu $s1, $zero, 0x1         i = 1
       43  sh    $zero, 0x32($sp)        rec+0xA
       44  sh    $zero, 0x30($sp)        rec+0x8
       45  sw    $t0, 0x28($sp)          rec+0x0
       46  sw    $t0, 0x2C($sp)          rec+0x4
       47  lw    $t0, 0x50($sp)          q reloaded -- $t0's THIRD value
       48  negu  $v0, $v0
       49  sh    $v0, 0x34($sp)          rec+0xC
       50..57  lwl/lwr/lwl/lwr + swl/swr/swl/swr   the block move
       58  addiu $v0, $zero, 0x2
       59  sh    $v0, 0x40($sp)          rec+0x18
       60  jal   func_800DBA90
       61  sh    $zero, 0x42($sp)        rec+0x1A, in the delay slot

   Ours emits the block move at 39..46, i.e. FIRST in the block, and then
   everything else; our jal's delay slot carries `sh rec+0xC' where the
   target's carries `sh rec+0x1A'.  The source statement order is therefore
   RIGHT (the last `rec' statement is the one that gets stolen into the
   slot) -- only the move's slot is wrong.

   TWO NEW FACTS ABOUT THAT FAULT, both read off the listing:

   * THE MOVE IS UNALIGNED (`lwl'/`lwr'/`swl'/`swr', not `lw'/`sw'), because
     `q' is a `u8 *' of unknown alignment.  Any future attempt to respell it
     as a field-by-field copy has to reproduce eight insns, not four.
   * `$t0' CARRIES THREE DIFFERENT VALUES ON DISJOINT RANGES -- the
     D_80083160 address (38-40), `v''s address (41-46) and `q' (47-57) --
     and `q' is RELOADED from its spill slot at 47, immediately before the
     move.  So in the target the move cannot be hoisted above the 0x28/0x2C
     stores: its base register is not free until they are done.  That is a
     register anti-dependence, which sched1 (before allocation) cannot see,
     so the target's position is plausibly a SCHED2 consequence of the
     allocation rather than a sched1 choice, and h225's whole `-da' .sched
     analysis of insn 116 may be about the wrong pass.  MARKED AS AN
     ASSUMPTION -- it is read from the listing, and the pass has NOT been
     established from a dump.

   h225's FOUR PERTURBATIONS RE-PRICED FROM THE 245-WORD BODY.  Its table
   read 245 / 40 for all four; from here they all read 245 / 27, so the
   CONCLUSION it drew ("four independent perturbations give the identical
   residue, so by the levers file's own rule the cause is NOT in the block")
   SURVIVES the re-pricing, with a smaller number:

       | the six rec statements as written below                 | 245 | 27 |
       | the angle read hoisted into an `s16 a' local (s68's)    | 245 | 27 |
       | the angle NEGATED early into the local as well          | 245 | 27 |
       | the block move written LAST (A B C E F D)               | 245 | 27 |

   So: the move's position is not reachable from the order of those six
   statements, confirmed twice now at two different baselines.  WHAT THIS
   SWEEP HELD CONSTANT: the pointer `q' and its single set, the `rec'
   accesses all being casts off the array name (so every address is a
   constant frame offset that `memrefs_conflict_p' can separate), and the
   fact that `rec' is a local array rather than a pointer local.  THE
   UNTRIED CLASS, named here because it follows from the $t0 reading: give
   the move's DESTINATION or `q' a base whose value `memrefs_conflict_p'
   cannot resolve -- the corpus's "A SECOND SET ON A POINTER LOCAL TURNS ITS
   STORES INTO ALIASING STORES" composition (create the base local AND give
   it a cancelled pair, as ONE change, because neither half does anything
   alone).  The cost to watch is that a surviving base register turns the
   `N($sp)' displacements into `N($base)' and buys a word for the `addiu'.

   STILL STANDING from h225, all re-confirmed at 245 words: the `s32'
   BIT-FIELD view plus the `s32 w' whole-word view is the right pair for the
   compares, the seed and the whole-half stores; `hy = mx.h.vy' as an
   explicit local before the emit loop (6 words and 50 rows without it);
   `Unk80083160 *g = &D_80083160' as a VAR_DECL (exactly 3 words); the emit
   loop's arm 1 writing the COLOUR pair before the ZERO pair while ARM 0
   keeps the opposite order; and `q = p' being load-bearing (243 / 86
   without it).

   RETRACTED: h225's "a `(u16)' cast on the vy insert value -- folded away,
   244 / 33 either way, so it is NOT the way to buy fault (4)'s second
   load".  The measurement stands (a cast between two 16-bit things is
   folded); the inference that no source spelling buys the load does not --
   a `u16' MEMBER, not a cast, is the lever.  Also retracted: the framing of
   the residue as "ALLOC is wrong and SHAPE is wrong".

   DONORS, unchanged: csrc/ovl_dng_s68.c func_s68_80024B20 (203 words,
   landed) supplied the chain walk, the `u8 rec[0x20]' record type for
   func_800DBA90 and the `q = p' alias split;
   csrc/ovl_dungeon_800D50FC.c func_800D5AC0 supplied the
   `func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0)' DR_MODE idiom.
   s68's own priced fact (`*(s16 *)(rec + 0x1A) = 0' before
   `*(s16 *)(rec + 0x18) = 1', ascending being 2 rows) is NOT MEASURABLE
   here, because reorg puts whichever store is last into the `jal''s delay
   slot either way.

   RESOLVED NAMES (splat/common_syms.txt): func_80065420 is RotTransPers,
   func_80066708 is SetPolyG4, func_80066640 is SetSemiTrans, func_80066460
   is GetTPage.  func_80067F20 has no library name and is declared in
   include/structs.h:2067.  `addPrim' is psyq/include/libgpu.h:246.

   relcand.py: ok, 1 data symbol and 6 calls.  declcheck.py: clean.

   UNIT GATE (agent h399): 30 definitions and 1 INCLUDE_ASM stub
   (func_b38_80172494, not this one), the two sets disjoint,
   func_b38_80174688 asserted present in the DEFINITION list; ovlverify over
   all 30 names passed literally via xargs -> 30 rows, 29 at `0 differing',
   the one non-zero being this body (245/245, 28 masked).  Differential
   against committed csrc/ovl_dng_b38.c over the other 29: byte-identical
   row sets, changed-row set EMPTY.

   DECLARATIONS
   typedef union UnkDngB38XY
   {
       s32 w;
       struct
       {
           s32 vx : 16;
           s32 vy : 16;
       } h;
       struct
       {
           u16 vx;
           u16 vy;
       } u;
   } UnkDngB38XY;
   END DECLARATIONS

   func_8004491C, func_80067F20 and D_80083160 all come from
   include/structs.h and need no unit-local declaration; SetPolyG4,
   SetSemiTrans, GetTPage, RotTransPers, POLY_G4, DR_MODE and SVECTOR come
   from the psyq headers through common.h.  (h225's block also listed
   D_80083498, D_80045340, func_800DBA90 and this function's own prototype;
   parksplice drops all four as park rot from a sibling landing, so they have
   been removed here.) */
s32 func_b38_80174688(u8 *p)
{
    Unk80083160 *g = &D_80083160;
    SVECTOR v[2];
    u8 rec[0x20];
    UnkDngB38XY xy;
    s32 w;
    u8 *q;
    UnkNode *n;
    POLY_G4 *t;
    DR_MODE *dm;
    UnkDngB38XY mn;
    UnkDngB38XY mx;
    s32 hy;
    s32 dep;
    s32 i;

    while (1)
    {
        q = p;
        w = 8;
        for (i = 1; i >= 0; i--)
        {
            v[i].vx = w;
            if (i != 0)
            {
                v[i].vx = -w;
            }
            v[i].vy = v[i].vz = 0;
        }
        *(s16 *)(rec + 0x8) = *(s16 *)(rec + 0xA) = 0;
        *(u8 **)(rec + 0x4) = *(u8 **)rec = (u8 *)v;
        *(s16 *)(rec + 0xC) = -g->unk_C8;
        *(SVECTOR *)(rec + 0x10) = *(SVECTOR *)(q + 0xC);
        *(s16 *)(rec + 0x18) = 2;
        *(s16 *)(rec + 0x1A) = 0;
        func_800DBA90(rec);
        mn.h.vx = mn.h.vy = 30000;
        mx.h.vx = mx.h.vy = -30000;
        for (i = 1; i >= 0; i--)
        {
            dep = RotTransPers(&v[i], (long *)&xy, (long *)&w, (long *)&w) - 4;
            if (mx.h.vx < xy.h.vx)
            {
                mx.h.vx = xy.h.vx;
            }
            if (xy.h.vx < mn.h.vx)
            {
                mn.h.vx = xy.h.vx;
            }
            if (mx.h.vy < xy.h.vy)
            {
                mx.h.vy = xy.u.vy;
            }
            if (xy.h.vy < mn.h.vy)
            {
                mn.h.vy = xy.u.vy;
            }
        }
        if ((u32)dep < 0x1E0)
        {
            w = (mx.h.vx + mn.h.vx) >> 1;
            hy = mx.h.vy;
            for (i = 1; i >= 0; i--)
            {
                t = (POLY_G4 *)*(u32 *)(g->unk_00 + 0x8D0);
                *(u32 *)(g->unk_00 + 0x8D0) = (u32)t + 0x24;
                if (i != 0)
                {
                    *(u32 *)&t->r0 = *(u32 *)&t->r1 = *(u32 *)(q + 0x58);
                    *(u32 *)&t->r2 = *(u32 *)&t->r3 = 0;
                    t->x2 = t->x3 = mx.w;
                    t->x0 = t->x1 = w;
                }
                else
                {
                    *(u32 *)&t->r0 = *(u32 *)&t->r1 = 0;
                    *(u32 *)&t->r2 = *(u32 *)&t->r3 = *(u32 *)(q + 0x58);
                    t->x0 = t->x1 = mn.w;
                    t->x2 = t->x3 = w;
                }
                SetPolyG4(t);
                SetSemiTrans((u8 *)t, 1);
                t->y0 = t->y2 = 0;
                t->y1 = t->y3 = hy;
                addPrim((u32 *)(g->unk_00 + 0xB0) + dep, t);
            }
            dm = (DR_MODE *)*(u32 *)(g->unk_00 + 0x8D0);
            *(u32 *)(g->unk_00 + 0x8D0) = (u32)dm + 0xC;
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim((u32 *)(g->unk_00 + 0xB0) + dep, dm);
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
    }
    return 0;
}
