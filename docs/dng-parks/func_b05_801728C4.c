/* PARK CLOSED: func_b05_801728C4, csrc/ovl_dng_b05.c, agent-h322, 2026-11-26.
   509 words / 509 target / 0 ALIGNED DIFFERENCES (tools/decomp/aligndiff.py);
   ovlverify "0 differing (masked)". THE BODY BELOW IS THE MATCHING BODY.
   It is not landed: this agent may not commit under csrc/. Splice it and land
   it -- parksplice.py func_b05_801728C4 <dir>/ovl_dng_b05.c then measure.

   THE CHANGE, and it is seven lines. The local `q' was DELETED and its role
   given to `r', the pointer case 2 already uses for `(u8 *)n->unk_0C':

       -    u8 *q;
       -    q = *(u8 **)(D_800814A8 - 0x14);   +    r = *(u8 **)(...)
       -    d[0x72] = q[0x24]; d[0x73] = q[0x25];   (both tails, both arms)
       -    q = *(u8 **)(d + 0x60); if (q != NULL) { q = *(u8 **)(q - 0x14);

   Nothing else moved. The six rows -- words 91, 105, 107, 109, 111, 114 --
   were the only differences and all six are now $a0.

   WHY, READ OFF THE COMPILER'S OWN DUMP, not inferred. `tools/decomp/dump.sh'
   on the matching copy, `;; Function func_b05_801728C4' in `greg':

       ;; 20 regs to allocate: 90 85 112 ...        <- the merged local is 90,
                                                       and it is now FIRST
       ;; 90 conflicts: 80 81 82 83 86 90 93 94 268 2 5 6 7 29
       ;; 90 preferences: 4                         <- THIS LINE IS THE PARK
       90 in 4

   `q' alone had NO preferences line at all. `r' is copied into $a0 for both
   `func_80047784(r, 0x2D, 0)' and `func_80047784(r, 0x2F, 0)', so the insn
   `(set (reg:SI 4 a0) (reg/v:SI 91))' exists; global.c:1545 set_preference
   sees a bare-REG src, so copy = 1 and $a0 enters BOTH
   hard_reg_copy_preferences and hard_reg_preferences. Merge the two locals
   and that preference is on the SAME allocno as the slot pointer.

   THE PASS IS THE COPY-PREFERENCE POST-PASS, global.c:1004-1038. The pass-0
   scan is UNCHANGED by the fix: $zero/$at fixed, $v0 conflicting, $v1 free,
   so best_reg is still 3 when the loop ends. Then
   `AND_COMPL_HARD_REG_SET (hard_reg_copy_preferences[allocno], used)' leaves
   {4} -- because $a0 is not in q's conflicts, not in used1, and not in
   regs_someone_prefers[90] (every conflicting lower-priority allocno crosses
   calls, so prune_preferences stripped call_used_reg_set from all of them) --
   and the loop moves best_reg from 3 to 4. Measured, not argued: `90 in 4'.

   THE 2026-11-26 RETRACTION OF THIS PARAGRAPH IS ITSELF RETRACTED, and its
   proof still stands. It said the post-pass "cannot be the route anyway: it
   runs AND_COMPL(hard_reg_copy_preferences, used) first, so it can only move
   best_reg to a register that pass 0 already left available". Every word of
   that is true, and it is the wrong conclusion: $a0 WAS already available --
   pass 0 never excluded it, it merely never reached it, because the scan
   stops at the first free register. The post-pass is exactly the route; what
   was missing was not availability but A PREFERENCE, and the reading error
   was treating "q has no preferences" as a fact about the compiler rather
   than as the one thing the C could change. The retraction's other half
   stands: a permuter would not have found this, because what had to change
   was which VARIABLE holds the value, not how the statements are spelled.

   THE GENERAL LEVER, with the figure: a function-scope local reused at two
   sites is ONE allocno and therefore ONE preference chain. Closing a 6-row
   residue today needed the chain SPLICED (merge the two locals); another
   residue closed the same day needed it CUT (give the second site its own
   local). Both directions are live and both are free -- a rename plus a
   deleted declaration emits no instruction. When a register residue sits on a
   value with no `;; preferences:' line, look for a local elsewhere in the
   function that is already copied into the register you want, and check
   whether the two live ranges are disjoint; if they are, they can be one
   variable. See docs/matching-levers.md.

   WHAT ELSE WAS PRICED HERE (agent-h322, all against the current unit):
   | spelling                                                    | words | aligned |
   | `q' merged into `r' -- THE MATCH                            |  509  |    0    |
   | two u8 temps in the tail, both loads before both stores     |  505  |   18    |
   | tail temps are `x'/`y' (the __builtin_abs locals), seq.     |  506  |   30    |
   | tail temp is `x' alone, reused for both bytes               |  506  |   26    |
   | `q' load hoisted above `if (e2[0x12] == 2)', below `e2'     |  508  |   15    |

   AND THE CONSTRAINT THOSE FOUR FAILURES SHARE, which is worth more than the
   rows: the two `lw -0x14' loads MUST END UP WITH DIFFERENT BASE REGISTERS.
   jump2's cross-jumping runs AFTER global-alloc, so it folds the k != 0
   arm's `lw -0x14' into the shared tail exactly when allocation gives both
   arms the same base -- and the park loses THREE words (506) with the first
   `lw -0x14' simply absent from the aligndiff. That is the same 506 the
   donor's transplant produced, and it is now a MECHANISM and not a number.
   In the target, arm A's base is $v0 and arm B's is $a0; in the body below,
   $v0 and $a0. Any spelling that frees $v0 for the slot pointer -- which is
   what the `x'/`y' tail temps do, by turning the byte temp into a global
   allocno that takes some other register -- merges the arms and costs 3.

   `q' REUSED TO HOLD `&tbl[g[0]]' (509/8) NOW HAS A CAUSE TOO, and it is not
   a near miss: reusing the pointer for the address makes its live range END
   at `lbu $v1, 0x12(e2)', whose DEST reuses the dying source rather than
   conflicting with it. No conflict is created at all, and the pointer stays
   in $v1 while two intermediate rows move. Do not re-try it.

   WHAT THE EARLIER SWEEP HELD CONSTANT (twenty-one priced spellings, kept
   here because it is still the right diagnosis of a flat sweep): every one
   left the pointer's live range the same shape -- set in each arm from
   `(mem (plus X -20))', used by the two tail loads, nothing else alive
   beside it. It varied the tests, the declaration positions, the casts, the
   MEM_IN_STRUCT_P spelling of the tail stores and goto-vs-duplicate tail.
   The axis it never varied is WHICH LOCAL holds the value.

   MEASURED AND LOAD-BEARING (all from this body, 509 words unless stated):

   | spelling                                                    | words | aligned |
   | as written below                                            |  509  |    0    |
   | `*(u16 *)(c + 0x14) |= 0x800' AFTER the two p-stores         |  509  |   16    |
   | ... and `p + 0x96 = 6' before `p + 0x98 |= 0x80' (ascending) |  508  |   22    |
   | `p + 0x96 = 6' moved ABOVE the c + 0x14 store               |  508  |   25    |
   | the three `k != 0' arms with `i = g[0]' as a local           |  505  |  143    |
   | one `e' local for BOTH the D_800814A8 value and &tbl[g[0]]   |  509  |    8    |
   | `e' kept in the k != 0 arm (b42's spelling)                  |  509  |    8    |
   | `e3' separate from `q' in the e[0x12]==2 arm                 |  509  |    8    |
   | `s32 k' instead of `s16 k'                                   |  508  |   14    |
   | `if (k == 1)' instead of `if (k != 0)'                       |  509  |   10    |
   | the `k != 0' arms EXCHANGED (`if (k == 0)' first)            |  510  |   34    |
   | the three `vec' stores moved ABOVE the `if (k != 0)'         |  512  |   27    |
   | `x'/`y' reused as one local for __builtin_abs               |  515  |   32    |
   | __builtin_abs written as two `if (v < 0) v = -v'            |  508  |   20    |
   | `tbl = D_8006DE24' dropped (inline &D_8006DE24[g[0]])        |  506  |   38    |
   | the NULL-test pointer inlined twice instead of in `q'        |  506  |   14    |
   | `j = e2[0x12]' hoisted above the d + 0x60 read               |  508  |   15    |
   | the LANDED DONOR's own spelling, transplanted whole         |  506  |  107    |
   | the donor's `e' intermediate only                           |  506  |   14    |

   THE OTHER ONE THAT MATTERS, a cse-aliasing fact worth reusing: the STORE TO
   p + 0x96 MUST COME AFTER the `p + 0x98 |= 0x80', because that store is what
   stops cse carrying p + 0x98's value past the `(c + 0x14 & 0x8000)' gate.
   With 0x96 written first, cse knows p + 0x98 == orig | 0x80 and combine
   folds the second `|= 0x8000' into one `ori 0x8080' -- 509 words, 16 aligned
   differences, and the target's re-read `lhu $v0, 0x98($s5)' disappears.

   THE DONOR DOES NOT TRANSFER, AND THAT IS STILL A RESULT.
   csrc/ovl_dng_b42.c's landed func_b42_801730E4 writes this block with a
   separate `e' for the intermediate, the NULL test on `e', and `q' only ever
   the `-0x14' result. Compiled, b42's own code cross-joins at a SHARED
   `lw -20($v0)' with its `q' in $v1 -- and it matches, because b42's target
   has that shape. b05's target has the `lw -0x14' TWICE (words 91 and 109).
   Do not re-import the donor's shape for this block.

   IT OWNS A JUMP TABLE AND THE TABLE IS SETTLED.
   jtbl_b05_80170858 sits at 0x80170858, which is 0 MOD 8, so `.align 3' is
   satisfied and a C `switch' can produce it. 7 words = 7 cases + 0 pad
   (tools/decomp/jtcheck.py), dispatch bound 7, 7 distinct targets.
   MINVAL IS 1: the listing has `addiu $v1, $v0, -0x1' before the
   `sltiu $v0, $v1, 0x7', so entry k is case k+1. Entries:
     1 -> g = d + 0x8    2 -> g = d + 0xB    3 -> g = d + 0xE
     4 -> .Lb05_801729F4, which is ALSO the range check's `beqz' target, so
          case 4 is NOT written and `default:' IS REAL.
     5 -> k = 1 then d + 0x8   6 -> k = 1 then d + 0xB
     7 -> k = 1 then d + 0xE
   ARM ORDER WAS MEASURED, not assumed: the fall-through order written below
   (7/3, 6/2, 5/1, default) reproduces the listing's block layout exactly.

   ONE WART LEFT ALONE DELIBERATELY: `u8 *e3;' is declared and never used,
   and was already so before this change. An unreferenced local makes no
   pseudo, the body measures 0, and removing it would need a re-measure for
   no gain. Remove it with a measurement, not on sight.

   UNIT GATE (agent-h322, 2026-11-26): all 30 named bodies in the spliced
   copy measured EXPLICITLY, 30 rows for 30 names, all 30 at 0 differing;
   differential against committed csrc/ovl_dng_b05.c over the 29 shared
   names (the 30th is this stub, which ovlverify correctly refuses), changed
   row set EMPTY. declcheck b05 --src <copy>: 0 warnings, 0 that failed to
   compile standalone. relocheck: NOT RUN -- it needs a build, and this agent
   may not run make.

   DECLARATIONS
   s32 func_80042900(s8 *, s8);
   void func_80042B68(s8 *, s8);
   s16 func_8009FD40(u8 *, u8 *);
   void func_8009A028(u8 *);
   void func_800A2FE0(u8 *);
   void func_800A32A4(u8 *);
   void func_800ACF88(u8 *);
   void func_800B8FC8(u8 *, s32 *, s32 *, s32, s32);
   s32 func_8004491C(UnkNode *, u32);
   void func_800DA840(u8 *, s16);
   s32 func_800A94A0(u8 *, u8 *, s32, u8 *);
   s32 func_800A05A4(u8 *, s32, s32, s16, s32);
   u8 *func_8003DE58(u8 *, u8 *, void *, s16);
   s32 func_8003F270(void);
   extern u8 D_80174850[];
   extern s16 D_8008346A;
   s32 rand(void);
   END DECLARATIONS
*/
void func_b05_801728C4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    Unk8006DE24 *tbl;
    UnkNode *n;
    SVECTOR vec;
    SVECTOR out;
    u8 *g;
    u8 *e;
    u8 *e2;
    u8 *e3;
    u8 *r;
    u8 *w;
    u8 *h;
    s16 k;
    s32 i;
    s32 x;
    s32 y;

    k = 0;
    switch (p[0x9B])
    {
    case 0:
        if ((*(u32 *)(d + 0x1C) & 0x2000) != 0)
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 7:
                k = 1;
            case 3:
                g = d + 0xE;
                break;
            case 6:
                k = 1;
            case 2:
                g = d + 0xB;
                break;
            case 5:
                k = 1;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        else
        {
            switch (*(u16 *)(d + 0x46) & 0x3FFF)
            {
            case 3:
                g = d + 0xE;
                break;
            case 2:
                g = d + 0xB;
                break;
            case 1:
                g = d + 0x8;
                break;
            default:
                g = NULL;
                break;
            }
        }
        if (g[0] != 0)
        {
            *(u16 *)(p + 0x98) &= 0xFF7F;
            if (k != 0)
            {
                *(s32 *)(d + 0x60) = D_800814A8;
                r = *(u8 **)(D_800814A8 - 0x14);
                d[0x72] = r[0x24];
                d[0x73] = r[0x25];
            }
            else
            {
                tbl = D_8006DE24;
                e2 = (u8 *)&tbl[g[0]];
                if (e2[0x12] == 2)
                {
                    r = *(u8 **)(d + 0x60);
                    if (r != NULL)
                    {
                        r = *(u8 **)(r - 0x14);
                        d[0x72] = r[0x24];
                        d[0x73] = r[0x25];
                    }
                }
                else
                {
                    *(s32 *)(d + 0x60) =
                        func_800A05A4(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A), 0x10);
                    x = *(s8 *)(d + 0x72);
                    y = *(s8 *)(d + 0x73);
                    d[0x72] = __builtin_abs(x);
                    d[0x73] = __builtin_abs(y);
                }
            }
            vec.vx = *(u16 *)((u8 *)b + 0x2);
            vec.vy = *(u16 *)((u8 *)b + 0x6);
            vec.vz = *(u16 *)((u8 *)b + 0xA);
            if (func_800A94A0(d, g, k, p + 0x98) != 0)
            {
                *(u16 *)(c + 0x14) &= 0xF7FF;
                func_800A56E0(0x703);
                func_800DA840((u8 *)&vec, (g[0] - 1) % 3);
                *(s16 *)(p + 0x96) = 0x7530;
                p[0x9B]++;
            }
        }
        else
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            D_8008346C = 0;
            *(u16 *)(D_800814A8 + 0xA6) -= 1;
            func_800A4ACC(d);
            d[0x6D] -= 1;
            *(s32 *)(p + 0x8C) = (s32)func_b05_80170E84;
            d[0x73] = 0;
            d[0x72] = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        break;
    case 1:
        if (func_8003F270() != 0)
        {
            *(u16 *)(c + 0x14) |= 0x800;
            break;
        }
        *(u16 *)(c + 0x14) &= 0xF7FF;
        p[0x9B]++;
    case 2:
        if (func_8003DE58(*(u8 **)(c + 0x8), c, &out, 0) == NULL)
        {
            out.vx = out.vy = out.vz = 0;
        }
        if ((*(s8 *)(c + 0x4) == 3 && (*(u16 *)(c + 0x14) & 0x1000) != 0) ||
            (*(u16 *)(c + 0x14) & 0xE000) != 0)
        {
            *(u16 *)(c + 0x14) |= 0x800;
            *(u16 *)(p + 0x98) |= 0x80;
            *(s16 *)(p + 0x96) = 6;
            if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
            {
                *(u16 *)(p + 0x98) |= 0x8000;
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    func_8004491C(n, (u32)D_80045340);
                    w = (u8 *)n + 0x20;
                    n->unk_10 = (u32)func_b05_801740FC;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)b + 0x2) + (u16)out.vx;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)b + 0x6) + (u16)out.vy;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)((u8 *)b + 0xA) + (u16)out.vz;
                    *(s32 *)(w + 0xA4) = 0;
                    *(s16 *)(w + 0x96) = 4;
                    r = (u8 *)n->unk_0C;
                    *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
                    *(s16 *)(r + 0x1C) = *(s16 *)(r + 0x1E) = 0x1000;
                    *(u16 *)(r + 0x14) = *(u16 *)(c + 0x14);
                    *(s16 *)(r + 0x12) = *(u16 *)(c + 0x12);
                    *(s32 *)(r + 0xC) = *(s32 *)(c + 0xC);
                    func_80047784(r, 0x2D, 0);
                }
            }
        }
        if ((s16)(--*(u16 *)(p + 0x96)) <= 0)
        {
            *(u16 *)(p + 0x98) &= 0x7FFF;
            *(u16 *)(c + 0x14) &= 0xF7FF;
        }
        if ((*(u16 *)(p + 0x98) & 0x8000) != 0)
        {
            for (i = 7; i >= 0; i--)
            {
                n = func_8003FD64(0x112, D_80083498);
                if (n != NULL)
                {
                    func_8004491C(n, (u32)D_80045340);
                    n->unk_10 = (u32)func_b05_801740FC;
                    *(s16 *)((u8 *)n->unk_08 + 0x2) =
                        *(u16 *)((u8 *)b + 0x2) + (u16)out.vx + (rand() & 0xF) - 8;
                    *(s16 *)((u8 *)n->unk_08 + 0x6) =
                        *(u16 *)((u8 *)b + 0x6) + (u16)out.vy + (rand() & 0xF) - 8;
                    *(s16 *)((u8 *)n->unk_08 + 0xA) =
                        *(u16 *)((u8 *)b + 0xA) + (u16)out.vz + (rand() & 0xF) - 8;
                    *(s32 *)((u8 *)n->unk_08 + 0xC) = ((rand() & 0xFF) - 0x80) << 11;
                    *(s32 *)((u8 *)n->unk_08 + 0x10) = ((rand() & 0xFF) - 0x80) << 11;
                    *(s32 *)((u8 *)n->unk_08 + 0x14) = -(rand() & 0xFF) << 12;
                    w = (u8 *)n + 0x20;
                    *(s32 *)(w + 0xA4) = 0;
                    *(s16 *)(w + 0x96) = 7;
                    r = (u8 *)n->unk_0C;
                    *(s32 *)(r + 0x28) = *(s32 *)(c + 0x28);
                    *(s16 *)(r + 0x1C) = *(s16 *)(r + 0x1E) = 0x1000;
                    *(u16 *)(r + 0x14) = *(u16 *)(c + 0x14);
                    *(s16 *)(r + 0x12) = *(u16 *)(c + 0x12) - 0x80;
                    *(s16 *)(r + 0x10) = 0x60;
                    *(s32 *)(r + 0xC) = 0x808080;
                    *(u16 *)(r + 0x14) |= 0xC;
                    func_80047784(r, 0x2F, 0);
                }
            }
        }
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        *(u16 *)(c + 0x14) &= 0xF7FF;
        *(u8 **)(c + 0x2C) = D_80174850;
        func_80047784(c, D_80174850[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        p[0x9B]++;
        break;
    case 3:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        e = D_80174820;
        if (*(u8 **)(c + 0x2C) != e)
        {
            *(u8 **)(c + 0x2C) = e;
            func_80047784(c, e[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        h = (u8 *)&D_80083460;
        if (*(s32 *)(h + 0xC) != 0)
        {
            break;
        }
        *(u16 *)(h + 0xA) -= 1;
        *(u16 *)(c + 0x14) &= 0xF7FF;
        *(s32 *)(p + 0x8C) = (s32)func_b05_80170E84;
        func_800A4ACC(d);
        if (*(s8 *)(d + 0x6D) > 0)
        {
            d[0x6D] -= 1;
        }
        d[0x73] = 0;
        d[0x72] = 0;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A56E0(0xB4);
        break;
    }
}
