/* func_lo20_80025198 -- NOT PARKED FOR A RESIDUE.  THE BODIES ARE COMPLETE
   AND AT 0 DIFFERING; what blocks them is this unit's BROKEN SYMBOL CARVE.

   THREE FUNCTIONS UNDER ONE SYMBOL -- the object's top-level constructor and
   its two entry wrappers.  Agent h294, batch 36.

   This is the same defect class as func_lo20_80027A20 (three bodies, two
   missing symbols) and func_lo20_800255AC, and the fourth instance of it in
   ovl_dng_lo20.  Read docs/dng-parks/func_lo20_80026EC0.c first: it is the
   park about this unit's SYMBOL TABLE and it carries the one rule that finds
   every case.

   ---------------------------------------------------------- the split

   func_lo20_80025198's listing is 138 words and contains THREE entry
   prologues.  The three real functions are

       0x80025198..0x80025378   121 words   the constructor
       0x8002537C..0x8002539C     9 words   the 5-argument wrapper
       0x800253A0..0x800253BC     8 words   the 4-argument wrapper, passing 0

   and 121 + 9 + 8 = 138.

   THE EVIDENCE IS EXTERNAL, not just structural, and that is what makes this
   case stronger than the other three in this unit:
   splat/slus_006.14_undefined_funcs_auto.txt declares BOTH inner addresses
   as FUNCTIONS the resident executable calls --

       func_8002537C = 0x8002537C;
       func_800253A0 = 0x800253A0;

   -- and four landed resident units give their arities, which agree with the
   listing word for word:

       csrc/unk_1C540.c:1975  void func_8002537C(s32, s32, s32, s32, s32);
       csrc/unk_1C540.c:1912  void func_800253A0(s32, s32, s32, s32);

   Those names are NOT adopted here.  They come from a per-container
   undefined-call list, which records WHICH ADDRESS the resident code calls,
   not a name valid inside this overlay slot -- 115 carved objects share the
   window, so the address is different code depending on which is mapped.
   The list is used only as evidence that each address is an entry point and
   what its arity is; the bodies below are named func_lo20_*, this object's
   own convention.

   Structural evidence, independent of the above:
     * three `addiu $sp, $sp, -N' entry prologues; a function has one;
     * body 1 ends 0x80025374 `jr $ra' / 0x80025378 `nop' -- a complete
       epilogue restoring all seven callee-saved registers, so nothing falls
       through into 0x8002537C;
     * no branch anywhere in the 138 words targets 0x8002537C or 0x800253A0,
       and the listing defines no label in either range.  Both are reachable
       only by a `jal' from outside;
     * bodies 2 and 3 both `jal func_lo20_80025198' -- they CALL body 1,
       which a tail of it could not do.

   ------------------------------------------------------------ the measurement

   PAIRVERIFY_SPLIT=1 tools/decomp/pairverify.py <copy> \
       func_lo20_80025198 func_lo20_8002537C func_lo20_800253A0

       target 138 words, candidate 138 words, 0 differing (masked)

   FIRST COMPILE, so every spelling not in the priced table below was CHOSEN
   and is unmeasured.  Under --raw it reads 21 differing, and all 21 are
   relocation slots: 13 `jal' targets plus the `%hi'/`%lo' pairs for
   D_80082E6A (2), D_80029498 (3) and D_800814A0 (3).  Counted, not assumed.

   WHAT THE OTHER TOOLS READ, AND WHY EACH IS THE SPLIT'S FIGURE RATHER THAN
   THE BODY'S.  All three take the HEAD symbol's extent out of the compiled
   object, and that extent stops at `func_lo20_8002537C', so each compares
   121 candidate words against the 138-word listing:

       ovlverify   func_lo20_80025198: target 138, candidate 121, 17 differing
       aligndiff   built 121 words, target 138 words, 17 aligned differences
       relcand     CALLS the listing makes, yours does not:
                   func_lo20_80025198, func_lo20_80025198

   relcand's two "missing" calls are exactly bodies 2 and 3's `jal' back into
   body 1, so that mismatch is a WITNESS TO THE SPLIT and not a defect.
   relcand on the two wrappers by name is NOT RUN -- it reports NO LISTING,
   correctly, because their words live inside the head's listing.
   relocheck is NOT RUN: it needs a build.
   declcheck: 0 undeclared or mistyped callees, 0 warnings, with --src on the
   working copy.

   ------------------------------------------------------- the priced table

   Priced ONE CHANGE AT A TIME from the body AT 0, on a separate throwaway
   copy restored and diffed byte-identical before each edit, with every
   anchor asserted unique AND inside func_lo20_80025198's own byte span.
   The working copy was never in a restored state and is byte-identical to
   the reference afterwards.

   READ THE WORD COUNT, NOT THE ROW COUNT, ON THE FIRST TWO ROWS.
   pairverify reuses ovlverify.report, so its count is POSITIONAL: where a
   spelling changes the word count it desynchronises at the insertion and the
   number says nothing about distance.  Both one-word rows below are decisive
   on the word count alone -- a body one word short cannot land -- and their
   row figures are recorded only as "not a distance".

   LOAD-BEARING:

   1. The 0x1E halfword read-modify-write must be the PLAIN CAST
      `*(u16 *)(q - 0x2) |= 0x8000', not the array ref `((u16 *)q)[-1]'.
      Array ref: 137 words, ONE WORD SHORT (42 positional, not a distance).
      ARITHMETIC: the array ref sets MEM_IN_STRUCT_P, true_dependence then
      excuses the field against the fixed-address scalar beside it, and
      D_800814A0's `lw' hoists ABOVE the `sh' into the load-delay slot.  That
      slot is the missing word: 138 - 137 = 1 = the `nop' the target PAYS at
      0x80025324.  Read the nop, not a house style.

      THIS IS THE THIRD OUTCOME FOR THE SAME READ-MODIFY-WRITE IN THIS ONE
      UNIT, and it retracts nothing -- it completes a mechanism:
        func_lo20_80026294   wants the ARRAY REF    1 word / 14 rows
        func_lo20_80026168   FREE  ) an independent `o = 0' follows the pair,
        func_lo20_8002845C   FREE  ) so sched has a slot either way
        func_lo20_80025198   wants the PLAIN CAST   1 word / this body
      The discriminator is NOT the unit and NOT the frame: it is whether the
      D_800814A0 load has an independent statement available to fill its
      delay.  Here `n = 0' fills the D_800814A0 load's delay (0x80025334) and
      nothing is left for the `lhu''s, so the dependence must be KEPT.  Four
      witnesses, three outcomes, one rule.

   2. The gate's scalar must be declared as an ARRAY,
      `extern u8 D_80082E6Aa[] __asm__("D_80082E6A");' read as
      `D_80082E6Aa[0]'.  A plain `extern u8 D_80082E6A;' is 137 words, ONE
      WORD SHORT (110 positional, not a distance).  The array declaration
      keeps the `lui'/`lbu' SPLIT across two insns, which is what the listing
      has at 0x80025208 / 0x80025210 with a store between them; the scalar
      spelling lets the pair fold into one access.  csrc/unk_72A8.c:661 uses
      the same device on the same symbol for the same reason.

   3. `n->unk_10 = 0' must come BEFORE the D_80082E6A gate, not after:
      138 words / 15 differing the other way.  The word count does NOT move
      here, so that 15 IS a distance.  It is the statement that sits in the
      gap between the split pair's `lui' and `lbu'.

   FREE, PROVEN BY STANDALONE COMPILE -- `tools/cdkgcc -O2 -G0 -S' of both
   spellings emits BYTE-IDENTICAL assembly (only the `.file' directive
   differs).  These are facts about cc1psx, and FREE ALWAYS IMPLIES NOT A
   WITNESS: neither 0 is evidence about what the original author wrote.

   4. The loop subscript: `*(s32 *)(q + 0x20 + i * 4)' against
      `((s32 *)(q + 0x20))[i]'.  Predicted free before compiling, and the
      compile confirms it: `pointer_int_sum' builds PLUS(ptr, intop) for both
      and fold reassociates the constant, so the two are one tree.
   5. The q + 0 store written through the node, `*(u8 **)((u8 *)n + 0x20) = p'
      against `*(u8 **)q = p'.  Worth stating because the listing emits
      `sw $s0, 0x20($s3)' -- through the NODE, offset 0x20 -- while the kept
      spelling writes through `q'.  combine folds q's definition into the MEM
      either way, so THE BASE REGISTER IN THE LISTING IS NOT EVIDENCE ABOUT
      THE SOURCE'S BASE at a site whose pointer is a live pseudo.

   NOT PRICED, so unmeasured and not to be built on: the parameter types, the
   `(u32)' casts on the three sibling-call results, the three func_8004A330
   argument constants, and the `break' rather than a `goto'/return out of the
   loop.

   ------------------------------------------------------------- what it does

   Body 1 allocates a node, dresses the 0x20 payload with its four pointer
   parameters and two bytes off `d', names it through func_lo20_800250B4,
   builds three sprite handles with func_8004A330 off the D_80029498 texture
   table, then spawns three child objects (func_lo20_80026168,
   func_lo20_8002845C, func_lo20_80026A64) into q + 0x20/0x24/0x28.  If any
   of the three is null it tears the whole thing down through
   func_lo20_800253C0, sets the 0x8000 flag on the node and on D_800814A0,
   and returns 0.  It is func_lo20_80026168's shape -- the in-unit sibling
   this body CALLS -- one level up, and that sibling's comment is where the
   failure block came from.

   Bodies 2 and 3 are pure forwarders and return void; the resident callers
   discard the node.

   ------------------------------------------------------------- how to land

   Delete the ONE `INCLUDE_ASM(..., func_lo20_80025198)' line and splice all
   three definitions in its place.  No other INCLUDE_ASM is involved: bodies
   2 and 3 have no stub, because the carve never gave them symbols.  Nothing
   in ovl_dng_lo20 references either wrapper, so the link needs no new
   declaration and guard.py needs no ABSORBED entry -- this is the opposite
   of the func_lo20_800280F4 case, where a spurious EXTRA symbol had to be
   declared absorbed.  `make containers' is the only remaining gate and it is
   the dispatcher's; I did not run it.

   If the two wrapper names are unwelcome as new symbols splat does not have,
   note that splat named func_lo20_80027A20's inner entries D_lo20_*
   because they are STORED as handler pointers.  These two are CALLED, not
   stored, so there is no alabel to inherit a name from and nothing in this
   object refers to them by any name.

   DECLARATIONS
   extern u8 D_80082E6Aa[] __asm__("D_80082E6A");
   extern u8 *D_80029498[];
   void func_800DBF38(void);
   s32 func_8004A330(u32, s16, s16, s16, s16, s16, s32, u8 *);
   void func_lo20_800250B4(u8 *, u8 *, s32);
   void func_lo20_800253C0(u8 *);
   UnkNode *func_lo20_80026168(s32, s32, s32);
   u8 *func_lo20_80026A64(s32, s32, s32);
   UnkNode *func_lo20_8002845C(u8 *, s32);
   END DECLARATIONS */
UnkNode *func_lo20_80025198(u8 *p, u8 *b, u8 *c, u8 *d, s32 e)
{
    UnkNode *n;
    u8 *q;
    s32 i;

    n = func_8003FC64(0);
    if (n != 0)
    {
        q = (u8 *)n + 0x20;
        *(u8 **)q = p;
        *(u8 **)(q + 0x10) = b;
        *(s32 *)(q + 0x14) = d[1];
        *(u8 **)(q + 0x18) = c;
        *(s32 *)(q + 0x1C) = d[0];
        func_lo20_800250B4(q, d, e);
        n->unk_10 = 0;
        if (D_80082E6Aa[0] != 1)
        {
            func_800DBF38();
        }
        *(u32 *)(q + 0x2C) =
            func_8004A330(8, 0xEC, 0x64, 0xEC, 0x64, 0x50, 1, D_80029498[0]);
        *(u32 *)(q + 0x30) =
            func_8004A330(4, 0xEC, 0x64, 0xEC, 0x74, 0x50, 1, D_80029498[1]);
        *(u32 *)(q + 0x34) =
            func_8004A330(0x10, 0xEC, 0x64, 0xEC, 0x84, 0x50, 1, D_80029498[2]);
        *(u32 *)(q + 0x20) = (u32)func_lo20_80026168(
            (s32)n, *(s32 *)(q + 0x14), *(s32 *)(q + 0x4));
        *(u32 *)(q + 0x24) =
            (u32)func_lo20_8002845C((u8 *)n, *(s32 *)(q + 0x14));
        *(u32 *)(q + 0x28) = (u32)func_lo20_80026A64(
            (s32)n, *(s32 *)(q + 0x14), *(s32 *)(q + 0x4));
        for (i = 0; i < 3; i++)
        {
            if (*(s32 *)(q + 0x20 + i * 4) == 0)
            {
                func_lo20_800253C0(q);
                *(u16 *)(q - 0x2) |= 0x8000;
                D_800814A0 |= 0x8000;
                n = 0;
                break;
            }
        }
    }
    return n;
}

void func_lo20_8002537C(u8 *p, u8 *b, u8 *c, u8 *d, s32 e)
{
    func_lo20_80025198(p, b, c, d, e);
}

void func_lo20_800253A0(u8 *p, u8 *b, u8 *c, u8 *d)
{
    func_lo20_80025198(p, b, c, d, 0);
}
