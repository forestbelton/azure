/* func_s66_8002401C -- ovl_dng_s66 -- LANDED, agent-a317, 2026-11-30.
   174 words / 174 target / **0 ALIGNED DIFFERENCES**, 0 differing (masked)
   on the real unit copy, over all FIVE definitions in the unit.
   Previous parks: h237 (174/22), h391 (174/13), h320 (HELD at 174/13,
   "cannot reach 0").

   THE HOLD WAS WRONG, AND BOTH OF ITS HALVES CAME DOWN TO ONE LEVER EACH.
   h320's argument -- that the colour can never leave $v1 because
   `set_preference' cannot fire on a value built from two CONST_INTs and
   consumed by a store -- is CORRECT AND IRRELEVANT. The colour never needed a
   preference: it needed to be ALLOCATED FIRST, and allocation ORDER is
   `floor_log2(refs)*refs/live_length', which a cancelled pair moves for free.
   h320 ruled out the preference axis and then concluded the whole register
   half was closed; the park's own retracted note ("a fourth reference on the
   colour") had named the live axis two revisions earlier and h391/h320 both
   wrote it off as unreachable without measuring a cancelled pair on it.

   WHAT LANDED IT, three changes, each measured alone (all 174 words):

   1. THE HALF-1 `-0x14' POINTER GETS ITS OWN FRESH LOCAL `r', SHARED WITH
      HALF 2.  h391's one-line win put the half-2 pointer into the EXISTING
      `g' (the D_80083160 base), which bought nine rows and cost four
      position rows, because `g' then had two sets and lost
      `birthing_insn_p''s sched1 boost (reg_n_sets != 1) -- h320 diagnosed
      that exactly right.  A FRESH local takes the pointer out of `g'
      altogether: `g' is back to ONE set, insn 18 is boosted again and its
      lui/addiu pair goes back to words 8-9, AND the pointer allocno still
      gets the target's $a2.  Measured, from the final body:
          pointer in a fresh `r' (both halves)        174 /  0
          pointer in the existing `n'                 174 /  3   (`n' is case
                                                                  1's own
                                                                  local; the
                                                                  3 rows are
                                                                  in CASE 1)
          pointer in the existing `g' (h391's shape)  174 / 13
          pointer in `h'                              174 / 13
          pointer in `q' / in `q2'                    174 /  8

   2. THE COLOUR GETS A NAMED LOCAL `col'.  Zero rows on its own (the
      register is decided by order, not by naming), but it is what the
      cancelled pair needs something to attach to:
          the `?:' stored directly, no `col'          175 / 17

   3. `col++; col--;' BETWEEN THE `?:' AND THE STORE.  This is the whole
      register half.  Without it the same body is 174/9 and every one of the
      nine rows is the q/colour register exchange.
          with the pair                               174 /  0
          without the pair                            174 /  9
          pair reversed (`col--; col++;')             174 /  0
          two pairs on `col'                          174 /  0
          pair AFTER the store (dead there)           174 /  9
          pair on `r' instead                         174 / 17
          pair on `q' instead                         174 /  9
          pair on the flag temp instead               174 /  9

      So it is `col' specifically, and it must sit where `col' is LIVE --
      which is the brief's third cancelled-pair behaviour ("a pair whose name
      is DEAD where it sits is fully inert"), confirmed here by the
      after-the-store cell.

   THE ARITHMETIC, off `.greg'/`.lreg' (tools/decomp/dump.sh), which is why
   this is a mechanism and not a lucky spelling.  On the 174/9 body (change 1
   and 2 applied, no pair) the allocnos are

     | allocno | what it is   | refs/len | floor_log2(r)*r/len | got  | TARGET |
     |---------|--------------|----------|---------------------|------|--------|
     | 83      | `q'          | 5/9      | 2*5/9  = 1.111      | $a0  | $a1    |
     | 84      | `q2'         | 5/10     | 2*5/10 = 1.000      | $a1  | $a1    |
     | 80      | `p'          | 26/256   | 4*26/256 = 0.406    | $s0  | $s0    |
     | 173     | the selector | 3/8      | 1*3/8  = 0.375      | $v1  | $v1    |
     | 81/`r'  | the pointer  | 4..6/34  | --                  | $a2  | $a2    |
     | 87      | the COLOUR   | 3/12     | 1*3/12 = 0.250      | $a1  | $a0    |

   `q'(83) and the colour(87) have IDENTICAL conflict sets --
   `80 81 83 87 2 3 29', i.e. both barred from $v0 and $v1 and from each
   other -- so whichever is allocated FIRST takes $a0 and the other takes
   $a1.  `q' is allocated first at 1.111 against the colour's 0.250, which is
   the entire nine-row residue: a two-way exchange, not h391's three-way
   rotation.  To invert it the colour needs priority > 11111, and with 3 refs
   (1*3/L) no live length can reach it.  `col++; col--;' adds FOUR references
   to one name at zero words (combine folds the two addiu), taking the colour
   to 7 refs at length 12: floor_log2(7)*7/12 = 1.1667 > 1.1111.  It wins by
   ONE ALLOCNO POSITION and everything else falls out: colour $a0, `q' $a1,
   `q2' $a1 (83 and 84 do not conflict), `r' $a2 (barred from $a0 by its own
   hard conflict on reg 4), selector $v1.

   WHY NO PREFERENCE WAS EVER NEEDED, i.e. where h320's reasoning went wrong:
   it is all true (set_preference needs a hard reg or a locally-renumbered
   pseudo on one side of a SET; the colour is two CONST_INTs into a store) and
   it bears only on `hard_reg_preferences'.  `find_reg''s pass-1 scan reaches
   $a0 for the colour on its own as soon as $a0 is still free when the colour
   is allocated.  The park spent two agents' budgets on the preference door
   while the order door was one cancelled pair wide.  The brief's warning that
   "`regs_someone_prefers' DEFEATS THE ALLOCNO-ORDER ARGUMENT" does NOT apply
   here, and it is worth saying why: that warning is about promoting an
   allocno whose conflicting rival HAS preferences, and in this body
   `.greg' prints a `preferences:' line for the SELECTOR ONLY.  Both
   exchanging allocnos have empty preference sets, so promoting one really
   does hand it the register.  CHECK THE `preferences:' LINES BEFORE
   BELIEVING EITHER RULE.

   ALSO MEASURED AND REJECTED (all from the 174/13 parked body):
     half-1 pointer merged into `g' + flag held in a new `s32' local
       (h320's cell (D), re-measured)                 176 / 18
     ... flag held and the `?:' stored directly        175 / 19
     ... flag held, `?:' into `col', pointer into `g'  174 / 13
     the half-1 flag read BEFORE the `|=' store        173 / 20
     `q' and `q2' MERGED into one local (a cross-value
       partition merge -- legal, ranges disjoint)      176 / 29
     ... plus `col' shared across both halves          176 / 29
     `col' shared across both halves, `q'/`q2' split   176 / 29
     the pointer loaded AFTER the `?:'                 176 / 22
     `col = 0;' pre-set and `?: col' as the else arm   174 / 13

   THE CROSS-VALUE MERGE IS NEGATIVE HERE AND THE REASON IS WORTH KEEPING.
   The target's $a1 holds `q' in half 1 and `q2' in half 2 and its $a0 holds
   both colours, so merging each pair looks like the brief's
   func_s72_800247C0 lever.  It is legal (the ranges are provably disjoint:
   `q''s last read is the `-0x14' load, `q2' is set after it) and it is
   TWO WORDS WORSE.  83 and 84 do not conflict, so they can share $a1 as two
   allocnos; merging them makes ONE allocno of 10 refs across ~19 insns,
   priority 3*10/19 = 1.58, which is allocated even earlier and takes $a0
   harder.  Sharing a register is not the same thing as sharing a NAME, and
   on this body the two-allocno form is what the target has.

   STILL TRUE AND CARRIED FORWARD, not re-measured by me: the jump-table arm
   order (h237, settled two ways); the `?:' being load-bearing (the if/else
   form measured 178/35 there); the u16 ARRAY REF state bumps; the case-1 cue
   gate; and h391's note that rewriting all of case 3 as array refs gives
   IDENTICAL rows, so this body says nothing about MEM_IN_STRUCT_P.

   THE JUMP TABLE: unchanged.  `jtbl_s66_80024008' is at 0x80024008, 0 mod 8,
   so `cc1psx''s `.align 3' costs nothing; the compiled rodata is
   `.word $L3, $L4, $L8, $L10, $L17' -- five words, no pad -- matching the
   listing's five arms in order, and this function is not one of the seven
   4-mod-8 table owners.

   GATE, on the real unit copy (scratch/azure-dng/agent-a317/ovl_dng_s66.c),
   FIVE definitions now -- func_s66_800242D4 is NO LONGER A STUB, so the old
   park header's "four definitions" gate line is stale:
     func_s66_8002401C 174/174/0   func_s66_800242D4 264/264/0
     func_s66_800246F4  36/36/0    func_s66_80024784 104/104/0
     func_s66_80024924  80/80/0
   And because ovlverify and aligndiff both MASK the relocated word:
   relocdump counts 39 relocation words, `ovlverify --raw' reports exactly
   39 differing, and the ORDERED sequence of (jal symbol, %hi/%lo symbol)
   off the listing is byte-identical to the candidate's -- so no `%lo' is
   pointing at the wrong symbol behind the mask.  (seqcheck.py cannot be used
   on this unit: it parses the address out of `func_<hex>' and dies on the
   carved `func_s66_' prefix -- `int("s66", 16)'.  Worth fixing.)

   NO PROTOTYPE CHANGE and NO NEW DECLARATION.  The block below is h237's
   verbatim; parksplice reports that six of its lines are already in
   csrc/ovl_dng_s66.c and drops them.

   DECLARATIONS
   UnkNode *func_8003FD64(s32, void *);
   extern u32 D_800814A8;
   extern s16 D_80024A70;
   extern u32 D_800814A0;
   extern u16 D_80082E94;
   extern u8 D_s66_80024A64[];
   extern u8 D_80024A74[];
   void func_800B835C(u8 *, s32 *, s32, s32);
   s32 func_80053EF0(s32);
   s32 func_800A56E0(s32);
   void func_s66_800246F4(u8 *p, u8 *b);
   extern s16 D_80083228;
   END DECLARATIONS
*/

void func_s66_8002401C(u8 *p)
{
    u8 *g;
    u8 *n;
    u8 *q;
    u8 *q2;
    u8 *r;
    u8 *h;
    s32 col;
    s32 arr[2];

    ((u16 *)p)[0xB] = ((u16 *)p)[0xB] + 1;
    g = (u8 *)&D_80083160;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)((u8 *)D_800814A8 + 0xF4) = (u32)D_s66_80024A64;
        func_s66_800246F4(*(u8 **)(p + 0x0) - 0x20, *(u8 **)(p + 0x4));
        ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
    case 1:
        if ((**(u16 **)(p + 0x4) & 0x80) != 0)
        {
            n = (u8 *)D_800814A8;
            *(s16 *)(p + 0x18) = 0x12;
            *(s16 *)(n + 0xA6) -= 1;
            if (func_80053EF0(4) != 2)
            {
                func_800A56E0(0x300);
            }
            else
            {
                func_800A56E0(0x4300);
            }
            *(u8 *)((u8 *)D_800814A8 + 0xA8) = p[0x8];
            *(s16 *)(p + 0x14) = *(u16 *)((u8 *)D_800814A8 + 0x2A);
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 2:
        if ((*(s16 *)(p + 0x18) -= 1) <= 0)
        {
            *(s16 *)(p + 0x18) = 0x10;
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 3:
        q = *(u8 **)((u8 *)D_800814A8 + 0x60);
        if (q != NULL)
        {
            *(s32 *)(q + 0x1C) |= 0x10000000;
            r = *(u8 **)(q - 0x14);
            col = (*(u16 *)(g + 0x4) & 1) ? 0x80FF80 : 0;
            col++;
            col--;
            *(s32 *)(r + 0xC) = col;
        }
        if ((D_80082E94 & 0x8000) != 0 || (*(s16 *)(p + 0x18) -= 1) < 0)
        {
            q2 = *(u8 **)((u8 *)D_800814A8 + 0x60);
            if (q2 != NULL)
            {
                *(s32 *)(q2 + 0x1C) &= 0xEFFFFFFF;
                r = *(u8 **)(q2 - 0x14);
                *(s32 *)(r + 0xC) = 0x808080;
            }
            ((u16 *)p)[5] = ((u16 *)p)[5] + 1;
        }
        break;
    case 4:
        if (D_80024A70 == 0)
        {
            h = (u8 *)&D_80083460;
            *(s32 *)(h + 0xC) = 0;
            *(s16 *)(h + 0xA) -= 1;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
    if (*(s16 *)(p + 0xA) >= 2)
    {
        arr[0] = 0x1000360;
        arr[1] = 0x200020;
        func_800B835C(D_80024A74, arr, 1, 0);
        D_80024A74[8] += 0x10;
    }
    D_80024A70 = 0;
}
