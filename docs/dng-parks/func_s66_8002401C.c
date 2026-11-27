/* func_s66_8002401C -- ovl_dng_s66 -- PARK, agent-h391 (brief h313), batch 36.
   Previous park: agent-h237, batch 35, at 174/22.

   174 words target, 174 words candidate, 13 ALIGNED DIFFERENCES
   (was 22; tools/decomp/aligndiff.py --breakdown). ovlverify reports 16
   differing unaligned. Partition: 9 register-only, 0 immediate, 0 opcode,
   4 position. dngfam: 1 member -- this body lands once.

   WHAT CHANGED, AND IT IS ONE LINE. The half-2 `*(u8 **)(q2 - 0x14)' read
   is now stored into the EXISTING local `g' instead of being an anonymous
   temporary:

       g = *(u8 **)(q2 - 0x14);
       *(s32 *)(g + 0xC) = 0x808080;

   That is the brief's "merge two locals with disjoint live ranges" lever,
   and it took 22 rows to 13. The previous park tried the opposite -- it
   added NEW locals (`r'/`r2') for those reads and measured 22 -- so the
   lever is REUSING an allocno that already exists, not naming the value.

   WHAT IT BOUGHT, exactly: case 3's ENTIRE SECOND HALF is now byte-exact
   (rows 110-121 all gone -- q2 in $a1, the mask in $v0, the colour in $a0,
   the 0x1C value in $v1, the q2-0x14 pointer in $a2, every one the
   target's), AND `g' itself moved from $a1 to the target's $a2, which also
   fixed row 9 and row 87.

   THE PARK'S OWN "CAUSE: UNKNOWN" IS NOW SETTLED FOR THE GLOBAL HALF, from
   the `.greg' dump (tools/decomp/dump.sh; this body is the FIRST function in
   the unit, so a whole-unit `-da' compile dumps it and no probe is needed).

       ;; 7 regs to allocate: 83 84 134 175 80 133 81

   | allocno | what it is              | refs/len | allocno_compare | cand | TARGET |
   |---------|-------------------------|----------|-----------------|------|--------|
   | 83      | `q'  (half 1 r+0x60)    | 5/10     | 2*5/10  = 1.000 | $a0  | $a1    |
   | 84      | `q2' (half 2 r+0x60)    | 5/10     | 2*5/10  = 1.000 | $a2  | $a1    |
   | 134     | the half-1 colour       | 3/7      | 1*3/7   = 0.429 | $v1  | $a0    |
   | 175     | the SWITCH SELECTOR     | 3/7      | 1*3/7   = 0.429 | $v1  | $v1    |
   | 80      | `p'  (crosses 4 calls)  | 26/256   | 4*26/256= 0.406 | $s0  | $s0    |
   | 133     | the half-1 q-0x14 ptr   | 2/5      | 1*2/5   = 0.400 | $a0  | $a2    |
   | 81      | `g'                     | 2/38     | 1*2/38  = 0.053 | $a1  | $a2    |

   `floor_log2(refs) * refs / live_length' reproduces the printed order
   EXACTLY, all seven, so the ranking is not in doubt.

   RETRACTED, WITH ITS DISPROOF: the previous park's "the candidate allocates
   colour($v1), q($a0), g($a1)" named pseudo 175 as the colour. **175 is the
   SWITCH SELECTOR** -- insn 326 is `(set (reg:SI 175) (sign_extend (mem:HI
   (plus (reg 16 s0) (const_int 10)))))', i.e. `*(s16 *)(p + 0xA)', and it is
   consumed by the `ltu' range check and the `ashift 2' table index. The
   colour is allocno 134 (built by a `high' plus an `ior'). 175 is the one
   allocno with a `;; 175 preferences: 3' line and it keeps $v1 in BOTH
   bodies, so it is not part of the residue at all. The colour's $v1 is a
   separate fact that happens to use the same register later.

   ALSO RETRACTED: "allocation PRIORITY is not the lever. Every permutation
   of the local declaration order measures IDENTICALLY at 22." The
   measurement stands; the INFERENCE does not. Declaration order cannot
   change `floor_log2(refs)*refs/live_length' for any allocno, so those rows
   never varied priority and cannot rule it out. What DID vary priority --
   giving `g' a second set and two more refs -- is the change that took 22 to
   13. Treat "declaration order is flat" as evidence about declaration order
   only.

   THE REMAINING 13 ROWS, named, in two independent groups.

   (a) 9 REGISTER ROWS, all in case 3's FIRST half, and they are one
   three-way rotation: `q'($a0 -> $a1), the q-0x14 pointer($a0 -> $a2) and
   the colour($v1 -> $a0). The arithmetic says what is needed and why no
   spelling tried reaches it:

     * For 83 (`q') to get $a1, $a0 must already be taken when 83 is
       allocated -- and 83 is allocated FIRST of all seven (priority 1.000).
       So the colour (134) must be allocated BEFORE `q' AND land in $a0.
     * 134 before 83 needs priority > 1.000, i.e. FOUR refs at length 7
       (2*4/7 = 1.14). Three refs cannot do it at any length.
     * AND 134 must be barred from $v1. Its conflict set is
       `80 83 133 134 2 29' -- hard reg 2 ($v0) but NOT 3 ($v1) -- so even
       allocated first it takes $v1. Nothing in the candidate's $v1 is live
       across rows 91-94: the 0x10000000 constant dies at row 85 and the
       selector dies at the dispatch.
     * So the close needs BOTH, together: a fourth reference on the colour
       AND a $v1 conflict for it. That is a PAIR, and every row below is a
       single. THIS IS THE AXIS I DID NOT RUN.

   (b) 4 POSITION ROWS: `g''s `lui'/`addiu' pair now emits at words 3-4
   instead of the target's 8-9. This is NEW and is the price of the one-line
   win -- the second set raised 81's refs from 2 to 4 and its sched1
   placement with it. NOT YET DIAGNOSED. Per the batch brief this is the
   `(high)' row with TWO DOORS: ask `tools/decomp/sched.py --insn N' for the
   `high' insn's `ref_count' FIRST -- ref_count 0 means a hole filler whose
   position no lifetime spelling touches; ref_count > 0 means the hoist/cse2
   door. I DID NOT RUN THAT CHECK; it is the cheapest thing left.

   EVERY SPELLING MEASURED BY ME, from the 174/22 parked body, one change at
   a time (all 174 words unless stated; `aligndiff --breakdown'):

     the body as parked by h237                                 174 /  22
     half-2 q2-0x14 read into the EXISTING `g'          KEPT    174 /  13
     half-2 q2-0x14 read into the existing `h'                  174 /  22
     half-1 q-0x14 read into the existing `n'                   174 /  20
     half-1 q-0x14 read into the existing `h'                   174 /  22
     half-1's two statements swapped (colour store first)       174 /  29
     half-2's two statements swapped (colour store first)       174 /  24
     ... both halves swapped                                    174 /  31
     the colour named as an `s32 col' local                     176 /  27

   AND ON TOP OF THE KEPT CHANGE (base 174/13), all flat or worse:

     + half-1 q-0x14 into `n'                                   174 /  13
     + half-1 q-0x14 into `q2'                                  174 /  13
     + half-1 q-0x14 into `h'                                   174 /  15
     + half-1 q-0x14 into `n' loaded BEFORE the |= store        174 /  13
     + half-1 q-0x14 into `h' loaded BEFORE the |= store        174 /  15

   WHAT THAT SWEEP HELD CONSTANT, and it is the honest limit of it: the
   colour's REFERENCE COUNT. Every one of the fourteen rows leaves the half-1
   colour at three references, and three references cannot outrank `q' at any
   live length. The sweep varied WHICH LOCAL holds a pointer and WHERE a
   statement sits; it never varied the number that decides the order.

   CARRIED FROM h237 AND NOT RE-MEASURED: the jump-table arm order (settled
   two ways there, including a standalone `tools/cdkgcc -O2 -G0 -S' reading
   `.word $L3, $L4, $L8, $L10, $L17' with no pad); the `?:' being
   load-bearing (the if/else form measured 178/35 there); the u16 ARRAY REF
   state bumps; and the case-1 cue gate. I did not re-price any of them.

   STILL TRUE AND STILL WORTH THE WARNING: rewriting all of case 3's loads
   and stores as array refs gave the IDENTICAL 22 rows row-for-row, so this
   body says NOTHING about MEM_IN_STRUCT_P in either direction. NOT
   MEASURABLE, not FREE.

   THIS FUNCTION OWNS jtbl_s66_80024008 and NOTHING I CHANGED TOUCHES IT --
   no arm was added, removed, reordered or re-gated, and the word count is
   unchanged at 174, so h237's arm-order proof still applies verbatim.

   GATE: ovlverify over all FOUR definitions in the unit (describe_stubs
   reports one remaining stub, func_s66_800242D4, which is subtracted):
   func_s66_8002401C 174/174/16, func_s66_800246F4 36/36/0,
   func_s66_80024784 104/104/0, func_s66_80024924 80/80/0. 4 names, 4 rows,
   and func_s66_8002401C IS in the named definition set.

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
    u8 *h;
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
            *(s32 *)(*(u8 **)(q - 0x14) + 0xC) = (*(u16 *)(g + 0x4) & 1) ? 0x80FF80 : 0;
        }
        if ((D_80082E94 & 0x8000) != 0 || (*(s16 *)(p + 0x18) -= 1) < 0)
        {
            q2 = *(u8 **)((u8 *)D_800814A8 + 0x60);
            if (q2 != NULL)
            {
                *(s32 *)(q2 + 0x1C) &= 0xEFFFFFFF;
                g = *(u8 **)(q2 - 0x14);
                *(s32 *)(g + 0xC) = 0x808080;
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
