#include "common.h"

s32 func_lo20_800258B0(u8 *p, void *b, void *c, u8 *d);

/* TYPE ALIAS, from docs/dng-parks/func_lo20_80026EC0.c. func_lo20_80026DE0 is
   DEFINED `void' further down this file, but func_lo20_80027328 uses its return
   value -- the listing takes $v0 from the call and stores it at p + 0x8.
   Declared under a different C name so there is no conflicting type, which is
   the established pattern here (ovl_dng_s13.c, s14 and s15 each carry one). */
s32 func_lo20_80026DE0_r(s32, s32) __asm__("func_lo20_80026DE0");

u32 func_800491F4(s32, u8 *, s32);
s32 func_80049DE8(s32, s32, s32);
u8 *func_8004DC14(u8 *, s32);
void func_8004E99C(s32);
void func_lo20_80025D9C(u8 *p, u8 *b, u8 *c, u8 *d);
void func_lo20_80025E3C(u8 *, s32);
void func_lo20_80025FFC(u8 *p, s32 b, s32 c, s32 d);
void func_lo20_800267D8(u8 *p, u8 *b, u8 *c, u8 *d);
void func_lo20_80026878(u8 *p, s32 b);
void func_lo20_8002692C(u8 *p, s32 b, s32 c, s32 d);
void func_lo20_80026B44(u8 *p);
s32 func_lo20_80026C20(u8 *);
void func_lo20_80028050(u8 *, u8 *, u8 *, u8 *);
void func_lo20_800280FC(u8 *, s32);
extern char *D_8002946C[];
extern void (*D_800294D0[])(void *);
extern u8 D_800294E8[];
extern u8 D_800294F8[];
extern u8 D_80029500[];
extern u8 D_80029534[];
extern u8 D_80029544[];
extern u8 D_800789B8[];
extern u8 D_lo20_80027F34[];
extern u8 D_lo20_800287EC[];

void func_8004B1A4(s32);
void func_8004B248(u32 *);
u32 func_8004B404(s32);
u8 *func_8004EAC4(u8 *, u8 *, s32);
u8 *func_800499E8(u8 *, u8 *, u8 *);
char *func_lo20_80025040_4(char *, s32, s32, s32) __asm__("func_lo20_80025040");
/* ARITY ALIAS, same device as func_lo20_80025040_4 above.  func_lo20_800283B4
   is DEFINED with one parameter further down this file, but
   func_lo20_80025808's listing loads $a1 from `p + 0x8' before the `jal' --
   a real word, not a dead load.  Declared under a second C name so the
   landed prototype is untouched. */
void func_lo20_800283B4_2(u8 *, s32) __asm__("func_lo20_800283B4");
/* Defined further down this file; declared here because the newly-split small
   bodies at 0x800255D0..0x800257C0 call them from ABOVE their definitions, and
   without these the calls make implicit `int' declarations that then conflict
   with the real definitions (declcheck reports both halves). */
void func_lo20_8002654C(u8 *p);
void func_lo20_80026340(u8 *p);
void func_lo20_80026294(u8 *p);
void func_lo20_80026B94(u8 *p);
void func_lo20_800285B0(u8 *p);
u8 *func_lo20_80027110(s32 a, s32 j);
s32 func_lo20_80026CCC(u8 *p);
void func_lo20_800262EC(u8 *p);
void func_lo20_80028320(u8 *p, s32 b);
/* The dispatch table func_lo20_80025480 calls through: the listing builds its
   address with `lui %hi' + `addiu %lo' and indexes it `sll 2'/`addu', which is
   the same array-of-pointers shape as D_800294D0 above. */
extern s32 (*D_800294A8[])(s32, s32);
/* The second dispatch table, 0x10 further on and the same shape: the 20-word
   second body inside func_lo20_8002553C's listing builds its address with
   `lui %hi' + `addiu %lo', indexes it `sll 2' / `addu' and `jalr's the loaded
   word with one argument.  splat/dungeon.bin_undefined_syms_auto.txt:343
   carries the symbol, as it does D_800294A8 above. */
extern void (*D_800294B8[])(u8 *);
/* func_80069E58 and func_80069E68 by their splat/common_syms.txt names.
   `strcmp' is spelled with `const' to agree with gcc's built-in declaration --
   PSY-Q's strings.h:30 leaves it UNPROTOTYPED ("to avoid conflicting"), and a
   plain `char *' prototype draws `conflicting types for built-in function'.
   `strncmp' is copied verbatim from strings.h:31. */
int strcmp(const char *, const char *);
int strncmp(char *, char *, int);
s32 func_lo20_80027008(s32, s32, s32);
s32 func_lo20_8002714C(s32, s32, s32, s32);
/* `u8 *', not `void': the joined body returns p, which the listing shows as
   `addu $v0, $s0, $zero' in its epilogue. docs/dng-parks/func_lo20_80026EC0.c's
   DECLARATIONS block specifies this spelling. The unit's one caller (line
   ~1649) discards the result, so the change is expected to be codegen-neutral
   -- which the container gate, not this comment, is what establishes. */
u8 *func_lo20_80027328(u8 *, s32);
void func_lo20_80028534(u8 *p);
u8 *func_lo20_80028774(u8 *p);
extern u8 D_800294C4[];
extern u32 D_800294E4;
extern u32 D_800294FC;
extern u8 D_80029550[];
extern u8 D_lo20_80025034[];
extern u8 D_lo20_800266B0[];

extern s32 D_80029508[];
void func_8004A7D8(s32, s32);
extern u8 D_lo20_80027D7C[];
void D_lo20_80027E10(u8 *);
void D_lo20_80027E84(u8 *);
void func_lo20_800255AC(u8 *);
extern u32 D_80029548;
extern u32 D_8002954C;
void func_lo20_80028648(u8 *);
u8 *func_80049004(u8 **, s32, s32);
s32 func_80048FBC(u8 *, s32);
extern u8 D_lo20_80025BF4[];
u8 *func_80048EE4(u8 **, s32);
void func_800491CC(u32 **, u32, s32);
UnkNode *func_8003FC64(s32);
extern u8 D_8004CAA0[];
void func_lo20_80026314(u8 *);
void func_lo20_80028620(u8 *);
/* psyq/include/strings.h declares this, but nothing includes that header and
   it is not in structs.h beside strcpy, so every caller in the tree has been
   compiling it implicitly -- csrc/ovl_town.c included.  Declared here because
   an undeclared callee measures as free; func_lo20_8002714C is still
   119 words / 0 differing with this in scope. */
/* `strncpy' now comes from include/structs.h, beside strcpy and memcpy, with
   the PSY-Q header's own signature. The unit-local declaration that used to sit
   here is gone: it spelled arg 2 `const char *' where strings.h:33 has
   `char *', which is a conflicting type once both are in scope. */

/* The SPLIT spelling of the scalar at 0x80082E6A: the array declaration keeps
   the `lui'/`lbu' pair across two insns, which is what this unit's listing
   has.  csrc/unk_72A8.c:661 uses the same device for the same symbol. */
extern u8 D_80082E6Aa[] __asm__("D_80082E6A");
extern u8 *D_80029498[];
void func_800DBF38(void);
void func_800DBF5C(void);
/* EMPTY PAREN, deliberately, and the one new source fact in this landing:
   func_8004A464 is DEFINED with one parameter in csrc/unk_1C540.c:1053, but
   func_lo20_800253C0 calls it three times with TWO -- each `jal' carries an
   `addu $a1, $zero, $zero' in its delay slot, which an arity-1 call has
   nothing to put there.  docs/undeclared-callees.md's rule for exactly this
   disagreement (ovl_dng_b21's five func_800Axxxx callees) is the empty-paren
   declaration: the original source cannot have had a prototype here either,
   or it would not have compiled. */
void func_8004A464();
s32 func_8004A330(u32, s16, s16, s16, s16, s16, s32, u8 *);
void func_lo20_800250B4(u8 *, u8 *, s32);
void func_lo20_800253C0(u8 *);
UnkNode *func_lo20_80026168(s32, s32, s32);
u8 *func_lo20_80026A64(s32, s32, s32);
UnkNode *func_lo20_8002845C(u8 *, s32);
void func_8004CBFC(u32 *p, u8 *q, u32 *r);
extern u8 D_8007795C[];
extern u8 D_80078AB4[];
extern u8 D_80078AD8[];
extern u8 D_80078C10[];
extern u8 D_80079324[];
extern u8 D_80029474[];

INCLUDE_ASM("asm/nonmatchings/ovl_dng_lo20", func_lo20_8001E814);

/* 16 words, 0 differing.  First compile.
   Measured and FREE, so neither is why this lands: returning `dst' rather
   than strcpy's own result (strcpy already leaves it in $v0, so the
   `addu $v0, $s0, $zero' is not evidence either way). */
char *func_lo20_80025040(char *dst, s32 i)
{
    strcpy(dst, D_8002946C[i]);
    return dst;
}

/* 13 words, 0 differing.  First compile.
   Measured and FREE at 13/0, so it is NOT the reason this lands: the `(u32)'
   cast on strlen's result.  `strlen(...) / 2' gives the same `srl $v0, $v0, 1'
   -- strlen's declared return type already makes the divide unsigned here, so
   do not spend the narrow-call-result lever on it.  (declcheck is clean, so
   this is a real FREE and not the undeclared-callee trap.) */
s32 func_lo20_80025080(s32 i)
{
    return (u32)strlen(D_8002946C[i]) / 2;
}

u32 func_80049330(u8 *);
u8 *func_8004A784(s32, s32);
u8 *func_8004A83C(s32, s32);

void func_lo20_800250B4(u8 *p, u8 *q, s32 c)
{
    s32 v;
    u8 *d;

    if (c != 0)
    {
        *(s32 *)(p + 0x4) = c;
        return;
    }
    if (q[1] == 0x13)
    {
        v = func_80049330(q) + 0x34;
    }
    else
    {
        v = (s32)func_8004A784(q[1], q[0]);
        if (v == 0)
        {
            *(s32 *)(p + 0x8) = *(s32 *)(D_80073414[q[1]].unk_0C + q[0] * 0x14 + 0xC);
            d = func_8004A83C(q[1], q[0]);
            *(s32 *)(p + 0x4) = (s32)d;
            strncpy((char *)d, *(char **)(p + 0x8), 0xC);
            return;
        }
    }
    *(s32 *)(p + 0x4) = v;
}


/* ABSORBED into func_lo20_800250B4 (head size:0xE4, this address ignore:True in
   splat/dungeon.bin_symbol_addrs.txt). The head branches forward to two labels
   that were defined inside this listing, which is why neither half could land
   alone. The symbol no longer exists, so no guard.py entry is needed. */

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

/* 48 words, 0 differing.  First compile.  The head of what the carve merged
   into one 85-word symbol with func_lo20_80025480 (48 + 37 = 85, exactly
   0x800253C0..0x80025514); both have their own symbol and listing now, and
   THIS LISTING IS ONE FUNCTION -- one prologue, one `jr $ra', nothing past
   the delay slot.  docs/lo20-symbol-table.c's prologue census still reads
   "800253C0 (2)"; that count is from before the split and is stale.

   The teardown for the record at `p': release the three sub-objects at
   p + 0x20 / 0x24 / 0x28 through their own releasers, the three at
   p + 0x2C / 0x30 / 0x34 through the shared one, run func_800DBF5C unless
   D_80082E6A is 1, and for kind 0x13 in state 2 or 0x39 copy the name at
   p + 0x4 into the fixed buffer at 0x80010238.  func_80069E78 is `strcpy'
   (splat/common_syms.txt:217).

   0x80010238 IS AN INTEGER CONSTANT, NOT A SYMBOL, and that is byte-confirmed
   rather than inferred three ways: the pair is `lui' + `ori' and not
   `lui' + `addiu'; relcand reports ONE data symbol for the whole body
   (D_80082E6A) and eight calls; and in `ovlverify --raw' words 39 and 42
   carry no relocation and match the target unmasked.

   D_80082E6A is spelled through this unit's array alias D_80082E6Aa so the
   test emits `lui %hi' + `lbu %lo' rather than a materialised scalar address.
   That device is CITED from func_lo20_80025480, which prices it; it was not
   re-measured here.

   THE FRAME: one callee-saved ($s0) against one live parameter (`p') = no
   long-lived locals, and there are none.  Written that way first.

   NOT MEASURABLE, not free -- the control flow.  THREE spellings emit
   BYTE-IDENTICAL words (`ovlverify --raw' candidate columns diffed over all
   48, not "all three read 0"), so the 0 is NOT a witness to what the author
   wrote:
     nested `if's, `||' over the two state tests      48w / 0 aligned diffs
     the two levels joined by `&&'                   48w / 0, same bytes
     a local for the twice-read p + 0x1C             48w / 0, same bytes
   Second witness in this unit for func_lo20_80025480's three-spelling result
   and the same mechanism: the tests read different objects, so fold_truthop
   never applies and jump threading flattens all three to one CFG.

   DECLARATIONS: func_lo20_80026294, func_lo20_80026B94 and
   func_lo20_800285B0 are defined further down this unit and called from
   above it, so they need the forward declarations added to the block.
   `void func_8004A464();' is EMPTY-PAREN on purpose -- see its own note
   there.  relocheck NOT RUN, it needs a build. */
void func_lo20_800253C0(u8 *p)
{
    func_lo20_80026294(*(u8 **)(p + 0x20));
    func_lo20_800285B0(*(u8 **)(p + 0x24));
    func_lo20_80026B94(*(u8 **)(p + 0x28));
    func_8004A464(*(u8 **)(p + 0x2C), 0);
    func_8004A464(*(u8 **)(p + 0x30), 0);
    func_8004A464(*(u8 **)(p + 0x34), 0);
    if (D_80082E6Aa[0] != 1)
    {
        func_800DBF5C();
    }
    if (*(s32 *)(p + 0x14) == 0x13)
    {
        if ((*(s32 *)(p + 0x1C) == 2) || (*(s32 *)(p + 0x1C) == 0x39))
        {
            strcpy((char *)0x80010238, *(char **)(p + 0x4));
        }
    }
}

/* 37 words, 0 differing.  First compile.  One of the five symbols that
   spimdisasm merged because this unit stores its handlers as pointers rather
   than calling them; it now has its own symbol and listing.

   Its tail is the landed func_lo20_80025198's error arm verbatim -- the same
   `func_lo20_800253C0(p)' + `*(u16 *)(p - 0x2) |= 0x8000' + `D_800814A0 |=
   0x8000' three-liner, and D_80082E6A spelled through that body's array alias
   D_80082E6Aa so the test emits `lui %hi' + `lbu %lo' rather than a
   materialised scalar address.

   D_800294A8 is a dispatch table of function pointers: the listing builds its
   address with `lui %hi' + `addiu %lo', indexes it `sll 2' / `addu', and
   `jalr's the loaded word with $a0 = *(s32 *)p and $a1 = *(s32 *)(p + 0x10).
   relcand confirms the three data symbols (D_80082E6A, D_800294A8,
   D_800814A0); relocheck NOT RUN, it needs a build.

   NOT MEASURABLE, not free -- the control-flow shape.  THREE spellings emit
   BYTE-IDENTICAL words (compared with `ovlverify --raw', all 37, not just the
   masked headline), so the 0 is NOT a witness to what the author wrote:
     the early `if (p == NULL) return;' with nested ifs      37w / 0
     the same with the two tests joined by `&&'              37w / 0
     the whole body wrapped in `if (p != NULL)', the inner
       test inverted to `||' round the two flag stores       37w / 0
   The two tests read different objects and one is a call, so fold_truthop
   never applies and jump threading flattens all three to the same CFG -- the
   same reason func_lo20_80026E70's nested-`if' pair measured free. */
void func_lo20_80025480(u8 *p)
{
    if (p == NULL)
    {
        return;
    }
    func_lo20_800253C0(p);
    if (D_80082E6Aa[0] != 1)
    {
        if (D_800294A8[*(s32 *)(p + 0x18)](*(s32 *)p, *(s32 *)(p + 0x10)) == 0)
        {
            return;
        }
    }
    *(u16 *)(p - 0x2) |= 0x8000;
    D_800814A0 |= 0x8000;
}

/* 4 words, 0 differing.  First compile.  The first of the TWO frameless
   leaves that shared the 7-word symbol; the inner entry at 0x80025524 is
   referenced nowhere, so it was promoted to a plain function symbol
   (splat/dungeon.bin_symbol_addrs.txt:206-207) and each half is now an
   ordinary ovlverify measurement.

   It installs func_lo20_80025480 at p + 0x10, and that handler is a FUNCTION
   symbol rather than a `D_lo20_' data alias -- which the masked ovlverify
   row cannot see, so it is confirmed with `objdump -r': R_MIPS_HI16 and
   R_MIPS_LO16 against func_lo20_80025480 with a zero addend.
   func_lo20_80025598 below is the same store with a `p + 0x2C' clear in
   front of it, at 5 words. */
void func_lo20_80025514(u8 *p)
{
    *(u8 **)(p + 0x10) = (u8 *)func_lo20_80025480;
}

/* 3 words, 0 differing.  First compile.  The second frameless leaf, and
   func_lo20_80025530's accessor at 0x40 instead of 0x44; the `nop' in the
   delay slot is the load delay, not something to fill.  Nothing in the tree
   calls it, so the `s32' return is func_lo20_80025530's spelling and not a
   read off a caller. */
s32 func_lo20_80025524(u8 *p)
{
    return *(s32 *)(p + 0x40);
}

/* 3 words, 0 differing.  First compile.  A plain accessor; the `nop' in the
   delay slot is the load delay, not something to fill. */
s32 func_lo20_80025530(u8 *p)
{
    return *(s32 *)(p + 0x44);
}

/* 23 words over TWO C definitions, 3w + 20w, 0 differing, measured with
   `PAIRVERIFY_SPLIT=1 pairverify.py <copy> func_lo20_8002553C
   D_lo20_80025548'.

   PLAIN ovlverify CANNOT MEASURE THIS SYMBOL and does not say so: it takes
   the candidate's extent from the head symbol, so it compares 3 candidate
   words against the 23-word listing and reports "candidate 3 words, 20
   differing" however right both bodies are.  `aligndiff' and `relcand' are
   built on the same extent and are just as blind; the second half's
   relocations were audited with `objdump -r' on the object instead
   (R_MIPS_HI16/LO16 against D_800294B8, nothing else).  So this pair is NOT
   gateable by `dngland.py', whose verify_many requires one `func_...:' row
   per name with ` 0 differing ' -- it must be gated by pairverify by hand.

   The symbol stays MERGED, with two C definitions under it, because the
   second body's address is referenced from this unit, so it keeps splat's
   data-label spelling D_lo20_80025548 -- see
   splat/dungeon.bin_symbol_addrs.txt:199-205.  That name is load-bearing:
   func_lo20_80025598 installs it.

   This first half is the 3-word getter at the symbol's own address, and
   func_lo20_80025530's accessor again at 0x48. */
s32 func_lo20_8002553C(u8 *p)
{
    return *(s32 *)(p + 0x48);
}

/* The second body under func_lo20_8002553C's symbol -- 20 of its 23 words,
   measured with that pair, never alone.  It dispatches on the kind at
   p + 0xC through the table at D_800294B8, hands the handler the pointer at
   p + 0x20 + kind * 4, and then clears p - 0x10.  Same array-of-pointers
   shape as D_800294A8 in func_lo20_80025480, 0x10 further on.

   THE FRAME NAMED THE ONE FACT BEFORE A ROW WAS READ, and it is worth
   3 WORDS / 19 differing: the `p - 0x10' clear must come AFTER the call.
   One callee-saved ($s0) against one live parameter = no long-lived locals,
   so $s0 exists only because `p' is live ACROSS the call -- and the only
   thing that uses `p' after the call is that store.  Written before the call
   instead, `p' dies at the argument loads, everything stays in caller-saved
   registers and the body is 20 words with no $s0 save, restore or `addu'
   at all.

   THAT IS THE OPPOSITE DIRECTION FROM THIS UNIT'S "store before the `jal'"
   FACT (func_lo20_800262EC, 9 differences / 13 words), AND THE FRAME IS WHAT
   TELLS THEM APART: there `p' is dead after the call, so the store can only
   reach the delay slot from in front of it; here `p' is live after the call,
   so the store is what keeps it live and has to follow.  Read the frame
   first -- the direction is not a property of the unit.

   THREE spellings are BYTE-IDENTICAL (`pairverify --raw' candidate columns
   diffed, not "they all read 0"), so the 0 is NOT a witness to any of them:
     the index inline twice          against a `s32 i' local
     `*(u8 **)(p + 0x20 + i * 4)'    against `((u8 **)(p + 0x20))[i]'
     `i * 4'                         against `i << 2'
   cse unifies the two reads of p + 0xC and the shared `sll'/`addu' pair is
   not evidence of a source local -- the same retraction shape as
   func_lo20_800255FC's `o = k * 0x13'.  In particular this body does NOT
   witness the unit's "row address inline, not in a cursor local" lever: the
   index here dies before the call and spans nothing. */
void D_lo20_80025548(u8 *p)
{
    D_800294B8[*(s32 *)(p + 0xC)](*(u8 **)(p + 0x20 + *(s32 *)(p + 0xC) * 4));
    *(s32 *)(p - 0x10) = 0;
}

/* 5 words, 0 differing.  Installs the handler at 0x80025548, which is now a
   REAL C DEFINITION in this unit (D_lo20_80025548, the second body under
   func_lo20_8002553C's symbol) rather than the `extern u8 D_lo20_80025548[]
   __asm__("func_lo20_8002553C + 0xC")' alias this header used to describe.
   That alias is gone -- it would be a conflicting declaration of the name the
   definition now takes -- and the reference is the plain function cast, the
   same device as func_lo20_800274A8's store of D_lo20_80027E10.

   THE ONE CHANGE TO A LANDED BODY IN THAT LANDING, and it is a RELOCATION
   change: `objdump -r' used to show R_MIPS_HI16/LO16 against
   func_lo20_8002553C with 0xC in the immediate and now shows them against
   D_lo20_80025548 with a zero addend.  Same address either way, and the body
   re-measures at 5 words / 0 differing / 0 aligned differences with the
   whole unit's other 113 landed bodies unmoved (118 names, 118 rows, 0 rows
   changed against committed csrc). */
void func_lo20_80025598(u8 *p)
{
    *(s32 *)(p + 0x2C) = 0;
    *(u8 **)(p + 0x10) = (u8 *)D_lo20_80025548;
}

/* 9 words, 0 differing.  First compile.  The FIRST half of what used to be
   the 20-word symbol func_lo20_800255AC; func_lo20_800255D0 below is the
   other 11, and each half has its own `addiu $sp, $sp, -0x18' prologue, its
   own $ra save and its own epilogue with nothing branching between -- so both
   are now separate symbols and plain ovlverify measures each.  Read a field,
   hand it to a worker: exactly the shape func_lo20_800255D0's own header
   predicted for "the 9-word wrapper above it".

   func_lo20_80026340 is defined further down this unit and called from above
   it, so it needs the forward declaration added to the declaration block. */
void func_lo20_800255AC(u8 *p)
{
    func_lo20_80026340(*(u8 **)(p + 0x40));
}

/* 11 words, 0 differing.  First compile.  The second half of what used to be
   the 20-word symbol func_lo20_800255AC (docs/lo20-symbol-table.c section C);
   it has its own `addiu $sp, $sp, -0x18' prologue and its own epilogue, so
   plain ovlverify measures it.

   func_lo20_8002553C is the 3-word getter at its own address
   (`lw $v0, 0x48($a0)'), now LANDED above as the head of its merged symbol,
   so the forward declaration that used to sit at the top of this unit for it
   is gone.  The same shape as the 9-word wrapper above it:
   read a field, hand it to a getter, hand that to a worker.  `return 1' is
   the `addiu $v0, $zero, 0x1' that reorg puts in the `jr $ra' delay slot. */
s32 func_lo20_800255D0(u8 *p)
{
    func_lo20_8002654C((u8 *)func_lo20_8002553C(*(u8 **)(p + 0x14)));
    return 1;
}

/* 80 words, 0 differing, after four spellings.  The head of what the carve
   merged into one 149-word symbol with func_lo20_8002573C /
   func_lo20_800257C0 / func_lo20_80025808; all four now have their own
   symbols and listings.  Its one caller is func_lo20_8002573C just below.

   It appends `p' to the 0x40-entry, 0x13-stride name table at 0x800157C0:
   0x12 bytes of name, a byte at +0x11, a kind byte at +0x12.  func_80069E58 /
   func_80069E68 / func_80069E88 are `strcmp' / `strncmp' / `strncpy'
   (splat/common_syms.txt).  Returns early if the name is already present.

   EVERY ADDRESS HERE IS AN INTEGER CONSTANT, NOT A SYMBOL, and this body is
   where that stops being an inference: relcand reports 0 data symbols, and
   `ovlverify --raw' is 0 differing with all four raw differences being
   unresolved `jal' targets -- so the `lui 0x8001', the `ori 0x57C0', the
   0x57D2 / 0x57D1 / 0x5C80 displacements and the 0x13 stride are
   byte-confirmed.  splat PRINTS them as %hi/%lo against D_800157D2,
   D_800157D1, D_80015C80 and even `D_80010013', and that rendering is not
   evidence of a symbol -- which is func_lo20_80026E30's committed fact, now
   with a second body behind it.

   0x80010000 costs ONE word (`lui 0x8001'), because its low half is zero;
   0x800157C0 costs two (`lui' + `ori').  That is the whole reason the two
   table pointers look different in the listing.

   FOUR facts, each priced one change at a time from the body at 0, on a
   throwaway copy keeping this basename.  Figures are aligndiff's and INCLUDE
   register-only (R) rows:

   1. Worth 3 words / 29 rows, the largest, and THE FRAME NAMED IT BEFORE A
      ROW WAS READ: the 0x80010000 base needs TWO locals, `b' for the loop and
      `t' for the tail, not one local spanning both.  With one `b' the body is
      83 words and uses SEVEN callee-saved registers against the target's six
      -- 6 saved minus 3 live parameters is 3 long-lived locals, and one `b'
      live across the loop and the tail makes 4.  With two, loop.c consumes
      `b' entirely into the biv (it has no use after the loop, so the set is
      deleted) and `t' is a fresh materialisation that reuses $s1.  This is
      the "constant materialised twice either side of a loop IS positive
      evidence that it is not one local" rule read forwards: the target
      materialises 0x80010000 twice, once as the biv init and once after.
   2. Worth 3 words / 13 rows: the counter at 0x80015C80 must be read and
      incremented through the BARE constant `*(s32 *)0x80015C80', then tested
      and cleared through `t + 0x5C80'.  Not an authoring inconsistency -- it
      is what makes the listing re-read the counter it has just written: the
      two spellings are different expressions, so cse cannot forward the
      store, and the bare one legitimizes to `lui' + `ori' into $v1 while the
      other keeps 0x5C80 as a displacement off $s1.  All four accesses through
      `t' is 77 words / 13 rows; all four bare is 79 words / 19 rows.
   3. Worth 1 word / 3 rows: the loop's base must be the pointer local `b'
      with 0x57D2 inside the subscript.  Written inline as
      `((u8 *)0x80010000)[i * 0x13 + 0x57D2]' the constants fold to 0x800157D2
      and the biv init becomes `lui' + `ori' -- 81 words.  Same direction and
      the same two-word init as the seven symbol spellings
      func_lo20_80026E30's header rejects at 17w.
   4. Worth 0 words / 4 rows: the 0x800157C0 slot address must be written
      inline as `0x800157C0 + i * 0x13', not carried in a cursor local with
      `q += 0x13'.  The cursor spelling is the right LENGTH, so the ovlverify
      headline cannot see it; only the order moves.  Fourth body for this
      lever (13, 2 and 6 rows elsewhere), and as there, the direction carries
      and the price does not.

   Measured and FREE, by identical emitted bytes and not by "both read 0":
   `o = k * 0x13' as a local against the expression written out at all three
   uses.  cse unifies them and the value lands in callee-saved $s0 either way,
   so the shared register is NOT evidence of a source local. */
void func_lo20_800255FC(char *p, s32 kind, s32 c)
{
    s32 i;
    s32 k;
    u8 *b;
    u8 *t;

    if (kind == 0x13)
    {
        for (i = 0; i < 5; i++)
        {
            if (strncmp(p, (char *)func_lo20_80027110(c, i), 0x12) == 0)
            {
                return;
            }
        }
    }
    b = (u8 *)0x80010000;
    for (i = 0; i < 0x40; i++)
    {
        if (b[i * 0x13 + 0x57D2] == kind)
        {
            if (strncmp(p, (char *)(0x800157C0 + i * 0x13), 0x12) == 0)
            {
                return;
            }
        }
    }
    k = *(s32 *)0x80015C80;
    *(s32 *)0x80015C80 = k + 1;
    t = (u8 *)0x80010000;
    if (*(s32 *)(t + 0x5C80) == 0x40)
    {
        *(s32 *)(t + 0x5C80) = 0;
    }
    strncpy((char *)(0x800157C0 + k * 0x13), p, 0x12);
    if (kind == 0x13)
    {
        t[k * 0x13 + 0x57D1] = c;
    }
    t[k * 0x13 + 0x57D2] = kind;
}

/* 33 words, 0 differing.  First compile.  The second piece of the merged
   149-word symbol, and func_lo20_800255FC's only caller -- which is what
   fixes that body's arity at three and its first parameter at `char *', since
   the same pointer goes to `strcmp' here.

   THE FRAME NAMED THE LOCALS BEFORE A ROW WAS READ: three callee-saved
   registers saved, one live parameter, so two long-lived locals -- `q' for
   the +0x20 inner record ($s2) and `r' for the name ($s0).  Written that way
   first and it compiled.

   func_80069E58 is `strcmp' (splat/common_syms.txt), declared at the top of
   this unit with `const char *' to agree with gcc's built-in; PSY-Q's
   strings.h:30 leaves it unprototyped on purpose, and a plain `char *'
   prototype draws `conflicting types for built-in function'.
   func_lo20_80025514 is the 4-word setter, now LANDED above. */
s32 func_lo20_8002573C(u8 *p)
{
    u8 *q;
    char *r;

    q = *(u8 **)(p + 0x14) + 0x20;
    r = (char *)func_lo20_80026CCC(*(u8 **)(q + 0x28));
    if (strcmp(r, (char *)(p + 0x78)) != 0)
    {
        func_lo20_800255FC(r, *(s32 *)(p + 0xC), *(s32 *)(q + 0x1C));
    }
    func_lo20_80025514(*(u8 **)(p + 0x14));
    return 1;
}

/* 18 words, 0 differing.  First compile.  The third piece of the merged
   149-word symbol, and the twin of func_lo20_80025808 just below: the two are
   the SAME 18 words apart from the final callee, which is why tiny.py put
   them in one class of two.  "Leave this state" for two different states.

   The `lw $a1, 0x8($s0)' lands after the `jal func_lo20_80025530' because the
   call is evaluated for the first argument first; the second argument's load
   is the delay-slot filler reorg had to hand.  The `(u8 *)' cast on
   func_lo20_80025530's `s32' return is the target's `addu $a0, $v0, $zero'
   and is codegen-neutral -- the landed prototype is left alone. */
s32 func_lo20_800257C0(u8 *p)
{
    func_lo20_800262EC(p - 0x20);
    func_lo20_80028320((u8 *)func_lo20_80025530(*(u8 **)(p + 0x14)),
                       *(s32 *)(p + 0x8));
    return 1;
}

/* 18 words, 0 differing.  First compile off func_lo20_800257C0 above, whose
   18 words these are with func_lo20_800283B4 for func_lo20_80028320.  The
   fourth and last piece of the merged 149-word symbol.

   AN ARITY ALIAS, AND IT IS MEASURED, NOT ASSUMED.  func_lo20_800283B4 is
   landed in this unit with ONE parameter and its body reads no second
   argument, but this listing loads $a1 from `p + 0x8' before the `jal'.
   Dropping that argument is 17 words / 1 aligned difference -- the
   `lw $a1, 0x8($s0)' simply goes missing -- so the load is a real argument
   and not a dead one.  Declared as func_lo20_800283B4_2 at the top of this
   unit, the same device the landed func_lo20_80025040_4 already uses, so the
   landed one-parameter prototype is NOT widened.

   Which of the two is right about the callee's true arity is NOT settled
   here: this call site says two, func_lo20_800283B4's own body says it reads
   one.  The alias records the disagreement instead of hiding it. */
s32 func_lo20_80025808(u8 *p)
{
    func_lo20_800262EC(p - 0x20);
    func_lo20_800283B4_2((u8 *)func_lo20_80025530(*(u8 **)(p + 0x14)),
                         *(s32 *)(p + 0x8));
    return 1;
}

/* 14 words, 0 differing.  First compile.
   NOT MEASURABLE (not free): whether `p' is passed to the table's handler.
   $a0 is never written, so a call with no arguments emits the same words. */
void func_lo20_80025850(void *p, s32 i)
{
    D_800294D0[i](p);
}

/* 10 words, 0 differing.  First compile.
   THREE spellings measured, ALL 10 words / 0 aligned differences, so the
   target does not constrain the choice here: reusing the parameter `v' as
   written, a separate `s32 k' local, and the expression `v * 16 - 0x38'
   written out at both stores.  cse unifies it either way.  Do not read the
   shared register as evidence of a source local. */
void func_lo20_80025888(u8 *p, s32 v)
{
    v = v * 16 - 0x38;
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0x4) + 0x4) + 0xA) = v;
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0x8) + 0x4) + 0xA) = v;
}

/* A stub that always reports "no": two words, `jr $ra' with
   `addu $v0, $zero, $zero' in the delay slot.  Replicated by dngclone from
   func_b55_80172328 (csrc/ovl_dng_b55.c), which is the same two words.
   2 words, 0 differing.

   Its caller here is func_lo20_80025A0C, still an INCLUDE_ASM, which is why
   the four parameters are the ones the pre-existing forward declaration in
   this unit names even though the body reads none of them.

   (The b55 original's comment cited ITS caller, func_b55_80171BE0, and
   dngclone carried that sentence over while renaming only the symbols in its
   own map -- so the replicated comment named another unit's caller as if it
   were local.  Rewritten here; see docs/matching-levers.md.) */
s32 func_lo20_800258B0(u8 *p, void *b, void *c, u8 *d)
{
    return 0;
}

/* 43 words, 0 differing, after eleven spellings.  The +0x14 record's inner
   block gets the caller's slot index published into the resident
   D_80073414 descriptor's +0x0C table (`Unk80073414' is 0x14 bytes, which is
   the listing's `sll 2'/`addu'/`sll 2'); kind 0x13 and an empty slot both
   fall out to the name copy instead.  func_80069E78 is `strcpy'
   (splat/common_syms.txt).

   THE FACT, worth 13 aligned differences, and it is a MACRO-RESIDUE
   `do { } while (0)' around the else arm.  The residue without it is a clean
   whole-body $s0/$s1 exchange with every instruction in place: `p' wants
   $s0 and gets $s1.  `-da' gives the margin outright, and it is 6%:

       p   6 refs across 28 insns   floor_log2(6)*6/28 = 4285
       q   5 refs across 22 insns   floor_log2(5)*5/22 = 4545

   so `allocno_order' comes out `81 80' (q first, q takes $s0).  The cure is
   one more reference on `p', and flow.c:2122 counts a reference once per
   ENCLOSING LOOP, so the `do'-wrapper round the two-p-reference strcpy call
   takes p to 8 refs and 24/28 = 8571.  THE SCOPE IS FORCED -- this is not a
   case where several scopes measure 0:

       do { } round the else arm (the strcpy) only      43w /  0
       do { } round the work arm instead                43w / 23
       do { } round the whole if/else                   44w / 38
       do { } round the `q = ...' assignment            44w / 42

   The last two are worse than no device at all because they also bump `q',
   which is the wrong side.  Everything plain was tried first and all of it
   leaves the identical 13 rows, which is the signature of one remaining
   fault: the gate as `||' with the arms swapped (44w/37), as `||' with an
   early return (44w/37), as two `goto's (13), the final add spelled
   int-first (13), a separate `r = *(u8 **)(p + 0x14)' local (13), and a
   local for the strcpy destination (13).  The duplicated else arm -- the
   non-device way to buy references -- is 44 words / 30 here, because jump2
   does NOT cross-join two copies that sit in different arms of an
   `else if' chain.
   Called a macro and not a device because `strcpy(*(char **)(p + 0x88),
   p + 0x78)' is a whole coherent unit of work (publish the name) and that is
   exactly the boundary a macro would have. */
void func_lo20_800258B8(u8 *p)
{
    u8 *q;

    q = *(u8 **)(p + 0x14) + 0x20;
    if (*(s32 *)(p + 0xC) != 0x13 && *(s32 *)(q + 0x8) != 0)
    {
        func_8004A7D8(*(s32 *)(p + 0xC), *(s32 *)(q + 0x1C));
        *(s32 *)(D_80073414[*(s32 *)(p + 0xC)].unk_0C + *(s32 *)(q + 0x1C) * 0x14 + 0xC) =
            *(s32 *)(q + 0x8);
    }
    else
    {
        do
        {
            strcpy(*(char **)(p + 0x88), (char *)(p + 0x78));
        } while (0);
    }
}

/* 26 words, 0 differing.  First compile.
   LOAD-BEARING and worth 1 word / 14 aligned differences: the gate is
   `if (func_lo20_80026C20(...) != 0)' with the `= 0' store as the THEN arm
   and the D_800294C4 store as the `else'.  Inverted, the whole block moves
   and the `lui' that the target lifts into the `beqz' delay slot no longer
   reaches it.
   The two arms each recompute `*(u8 **)(p + 0x54) + 0x30'; that is not a
   repetition to hoist -- an arm boundary is a new cse block, so hoisting it
   would make the body shorter than the target. */
void func_lo20_80025964(u8 *p)
{
    if (func_lo20_80026C20(*(u8 **)(*(u8 **)(p + 0x18) + 0x28)) != 0)
    {
        **(s32 **)(*(u8 **)(p + 0x54) + 0x30) = 0;
    }
    else
    {
        **(u8 ***)(*(u8 **)(p + 0x54) + 0x30) = D_800294C4;
    }
}

/* 16 words, 0 differing.  First compile.  The `sltiu $a1, $v0, 0x1' is
   `== 0' on the call's result, and the gate falls through into the then-arm,
   so the source test is `== 4' and not its inverse. */
s32 func_lo20_800259CC(u8 *p)
{
    s32 r;

    r = 0;
    if (*(s32 *)(p + 0x8) == 4)
    {
        r = func_lo20_80026C20(*(u8 **)(*(u8 **)(p + 0x18) + 0x28)) == 0;
    }
    return r;
}

/* THREE functions under one symbol, left MERGED on purpose. Its inner entries
   at 0x80025BD4 and 0x80025BF4 are stored as handler pointers by landed bodies
   in this unit, which name them D_lo20_80025BF4 -- splat's data-label spelling.
   Promoting the addresses to functions renames those symbols out from under
   working code, so the symbol stays whole and its listing keeps the alabels.
   One symbol can hold several C definitions; func_lo20_80027A20 landed that
   way. */
/* ARITY ALIAS, and it SETTLES the open question in func_lo20_800258B0's own
   comment, which says the four parameters are "the ones the pre-existing
   forward declaration in this unit names" only because its one caller --
   this function -- was still an INCLUDE_ASM.  The caller is now read:
   `jal func_lo20_800258B0' has only `addu $a0, $s1, $zero' in its delay slot,
   $a1 holds &D_80083160 at that point (so it cannot be a forwarded
   parameter), and func_lo20_80025A0C has ONE parameter, so there is nothing
   to forward.  THIS UNIT'S CALL PASSES ONE ARGUMENT.  The b55 twin is
   genuinely four-argument -- csrc/ovl_dng_b55.c:1029 forwards
   `(p, b, c, d)' and its comment prices that at 1 word -- so the landed
   4-parameter definition here is left exactly as dngclone wrote it and the
   one-argument call goes through this alias.  Spelling the call
   `func_lo20_800258B0(p, 0, 0, 0)' would cost three `addu $aN, $zero, $zero'. */
s32 func_lo20_800258B0_1(u8 *) __asm__("func_lo20_800258B0");
/* Same __asm__ device as D_lo20_800266B0_f below: keeps splat's label name on
   the object while the landed `extern u8 D_lo20_80025BF4[]' at the top of this
   file, and func_lo20_80025FFC's store of it, stay untouched. */
void D_lo20_80025BF4_f(u8 *p) __asm__("D_lo20_80025BF4");

/* 144 words over THREE C definitions, 0 differing, measured with
   `PAIRVERIFY_SPLIT=1 pairverify.py <copy> func_lo20_80025A0C
   D_lo20_80025BD4 D_lo20_80025BF4'.

   THIS PART, 114 words: the per-frame tick for the record's menu/cursor.
   Gated on D_80083160's +0x8 pad word and the record's own +0x10, it
   dispatches on the +0x10 button word -- 0x20 cancel, 0x40 confirm, 0x10
   close -- and otherwise steps the cursor by -1/+1 when a d-pad bit
   (0x1000 up / 0x4000 down) is held, clamping the +0x4 index at 9 and
   wrapping the +0x8 selection through func_80049DE8.  func_80053DA8 is the
   sound-effect call (`s16 func_80053DA8(u16)', include/structs.h:2004).
   The frame agrees: two callee-saved ($s0, $s1) against one live parameter
   (`p') = one long-lived local, the direction `d'.  `g' is not one -- its
   live range never crosses a call, so it gets the caller-saved $a1.

   THE FACT, and it is the whole residue (139 words / 92 differing without
   it): D_80083160 must be read through a STRUCT POINTER, `Unk80083160 *g',
   and NOT through a `u8 *' base with `*(u32 *)(g + 0x8)' casts.  The target
   RE-READS +0x10 and +0x8 after the `*(s32 *)(p + 0x4)' store in each
   cursor arm (`lw $v1, 0x10($a1)' at 0x80025B18, `lw $v1, 0x8($a1)' at
   0x80025B50); with the `u8 *' spelling cse keeps both values and the four
   loads become two.  THE MECHANISM IS `note_mem_written', NOT
   `true_dependence': cse.c:7585 classifies a store through a varying
   `(plus (reg) (const_int))' address as `nonscalar' but NOT `all' (:7620,
   because the address is a PLUS and the mode is not QImode), and
   `invalidate_memory' (:1713) then drops only entries that are
   `p->in_struct' or whose own address varies (:1725-1728).  A cast deref of
   a pointer that cse knows holds a constant address is NEITHER -- it
   survives.  A COMPONENT_REF sets MEM_IN_STRUCT_P, so `g->unk_10' is
   dropped and re-read.  Four words of the five missing, and the fifth plus
   the register choice follow: the extra two uses take `g' from 4 refs to 6
   and local-alloc then prefers $a1 over $v1.
   LOAD-BEARING, 3 rows measured alone from this body at 0 (144 words both
   ways): the sound-effect id is the ternary
   `*(s32 *)(p + 0x8) == 4 ? 0x503 : 0x514' in that order -- written
   `!= 4 ? 0x514 : 0x503' the `bne $v1, $v0' comes out `beq' and the two
   `addiu $a0' constants swap places. */
void func_lo20_80025A0C(u8 *p)
{
    Unk80083160 *g;
    s32 d;

    g = &D_80083160;
    if (g->unk_08 != 0 && *(s32 *)(p + 0x10) != 0)
    {
        if ((g->unk_10 & 0x20) != 0)
        {
            func_80053DA8(0x515);
            func_lo20_80025514(*(u8 **)(p + 0x14));
            func_lo20_800258B8(p);
        }
        else if ((g->unk_10 & 0x40) != 0)
        {
            if (func_lo20_800258B0_1(p) != 0 || func_lo20_800259CC(p) != 0)
            {
                func_80053DA8(0x506);
            }
            else
            {
                func_80053DA8(*(s32 *)(p + 0x8) == 4 ? 0x503 : 0x514);
                func_lo20_80025850(p, *(s32 *)(p + 0x8));
            }
        }
        else if ((g->unk_10 & 0x10) != 0)
        {
            *(s32 *)(p + 0x8) = 4;
            func_lo20_80025888(*(u8 **)(p + 0x54), 4);
        }
        else if ((g->unk_08 & 0x5000) != 0)
        {
            d = 0;
            if ((g->unk_10 & 0x5000) != 0)
            {
                *(s32 *)(p + 0x4) = 0;
                if ((g->unk_10 & 0x1000) != 0)
                {
                    d = -1;
                }
                else if ((g->unk_10 & 0x4000) != 0)
                {
                    d = 1;
                }
            }
            else if (*(s32 *)(p + 0x4) >= 9)
            {
                *(s32 *)(p + 0x4) -= 1;
                if ((g->unk_08 & 0x1000) != 0)
                {
                    d = -1;
                }
                else if ((g->unk_08 & 0x4000) != 0)
                {
                    d = 1;
                }
            }
            else
            {
                *(s32 *)(p + 0x4) += 1;
            }
            if (d != 0)
            {
                func_80053DA8(0x502);
                *(s32 *)(p + 0x8) = func_80049DE8(d, *(s32 *)(p + 0x8), 5);
                func_lo20_80025888(*(u8 **)(p + 0x54), *(s32 *)(p + 0x8));
            }
        }
    }
    func_lo20_80025964(p);
}

/* 8 words, the second part: a bare forwarder, same shape as D_lo20_80026690
   and the landed func_lo20_80027A68.  Named for the `alabel' this symbol's
   listing gives the address, because the third part stores it as the next
   handler. */
void D_lo20_80025BD4(u8 *p)
{
    func_lo20_80025A0C(p);
}

/* 22 words, the third part: the handler func_lo20_80025FFC installs at
   p - 0x10, and D_lo20_800266B0's exact twin with +0x48 for its +0x64 and
   this symbol's own head for its callee.  Same `* 0x400' fact -- `<< 10'
   is 1 differing here too, so the lever reproduces on a second body. */
void D_lo20_80025BF4_f(u8 *p)
{
    *(s16 *)(*(u8 **)(p + 0x48) + 0x6) = *(s32 *)p * 0x400;
    *(s32 *)p += 1;
    if (*(s32 *)p >= 5)
    {
        *(s32 *)p = 0;
        *(void (**)(u8 *))(p - 0x10) = D_lo20_80025BD4;
    }
    func_lo20_80025A0C(p);
}

/* 3 words, 0 differing.  First compile. */
void func_lo20_80025C4C(u8 *p)
{
    **(s32 **)(p + 0x4) = 0;
}

/* 5 words, 0 differing.  First compile. */
void func_lo20_80025C58(u8 *p)
{
    **(u8 ***)(p + 0x4) = D_800789B8;
}

/* 27 words, 0 differing, two compiles.  func_lo20_80025CD8's record build
   over five 0xC-byte slots, with the +0x4 word from D_800294E4 and the
   0x80 flag written to the LAST slot after the loop.

   THE FACT, worth 7 aligned differences: the slot address must be
   RECOMPUTED in the loop body as `q = p + i * 12', not carried in a cursor
   advanced by `q += 0xC'.  With the cursor, loop.c picks the giv for the
   HIGHEST offset in the body as the representative and the biv comes out
   `addiu $v1, $a0, 0xB' with every displacement 11 lower (-10, -9, -8, -7,
   -1, 0 against the target's 1, 2, 3, 4, 0xA, 0xB).
   Measured and FREE at 27/0: the post-loop store as `p[i * 12 - 12]'
   instead of `p[(i - 1) * 12]' -- the same tree after fold, and either way
   the -0xC lands in the `sb' displacement. */
u8 *func_lo20_80025C6C(u8 *p)
{
    s32 i;
    u8 *q;

    for (i = 0; i < 5; i++)
    {
        q = p + i * 12;
        q[1] = 0x28;
        *(u32 *)(q + 0x4) = D_800294E4;
        q[2] = 2;
        q[3] = i * 16 - 0x3E;
        q[0xA] = 0xC;
        q[0xB] = 0xC;
    }
    p[(i - 1) * 12] = 0x80;
    return p;
}

/* 20 words, 0 differing.  The landed func_lo20_80025D28's shape with
   different constants; its `u32 t[2]' fact reproduces here at 5 words / 20
   aligned differences (a plain `u32 t' is 15 words with no frame at all), so
   that is three bodies in this unit on the array-of-two lever.

   ONE OF ITS OWN, and it is new in this unit: `*(s8 *)(p + 0x2) = -0x18'
   rather than `p[2] = -0x18'.  Through a `u8' lvalue the constant converts to
   232 at compile time and cc1psx emits `addiu $v0, $zero, 0xE8'; the target
   has `addiu $v0, $zero, -0x18'.  1 aligned difference, and the same fact is
   priced again on func_lo20_80026708 and func_lo20_80027FF4. */
void func_lo20_80025CD8(u8 *p)
{
    u32 t[2];

    t[0] = 0;
    p[1] = 0x28;
    *(u32 *)(p + 0x4) = t[0];
    *(s8 *)(p + 0x2) = -0x18;
    p[3] = 4;
    p[0xA] = 0x30;
    p[0xB] = 0x58;
    p[0] |= 0x80;
}

/* 19 words, 0 differing, two compiles.  TWO facts, both measured here:

   1. `u32 t[2]' is load-bearing and worth 14 aligned differences / 5 words.
      The target stores 0xB8C8 to sp+0 and reads it back into a register
      before the word store, which only happens for an ADDRESSABLE local; a
      plain `u32 t' and the constant written inline both come out 14 words
      with no frame at all.  This is the "array of TWO" lever
      (docs/matching-levers.md): an array of one is register-allocated like a
      scalar.  The frame is 0x8, which is exactly two words.

   2. The word store must be the THIRD statement, right after `p[1] = 0x28'.
      The reload cannot be scheduled across the byte stores through `p' (gcc
      cannot prove the stack slot and `p' do not alias), so the `lw' sits
      where the source put it -- with the store written last it is 11
      differing.

   Measured and FREE at 19/0, so NOT why this lands: the position of
   `p[0] |= 0x80' (last, or immediately after the word store), and splitting
   the reload and the `p[0]' read into their own locals.  Three spellings,
   all 0. */
void func_lo20_80025D28(u8 *p)
{
    u32 t[2];

    t[0] = 0xB8C8;
    p[1] = 0x28;
    *(u32 *)(p + 0x4) = t[0];
    p[2] = 2;
    p[3] = 2;
    p[0xA] = 0xC;
    p[0xB] = 0xC;
    p[0] |= 0x80;
}

/* 10 words, 0 differing.  First compile.  One of four one-line wrappers round
   func_800491F4 in this unit (with func_lo20_800267B0, func_lo20_80027FA4 and
   func_lo20_80027FCC); they differ only in the string and the length.
   NOT MEASURABLE: whether the result is returned or dropped -- $v0 is already
   the callee's return register. */
u32 func_lo20_80025D74(s32 a)
{
    return func_800491F4(a, D_800294E8, 0xD);
}

/* 40 words, 0 differing.  The resident twin is csrc/ovl_town.c's
   func_800AEBC4 / func_800B1960 group -- the "template-copy constructor":
   copy the two resident GPU templates D_8002E5D8 (4 words) and D_8002E5E8
   (3 words) into the caller's two buffers, aim the pair's two prim pointers
   at them, then write the prim's own fields back THROUGH b + 0x4.
   The first parameter is untouched: $a0 is never read and the town group's
   first parameter is a separate object this member does not use.

   TWO facts, each worth 2 words / 32 aligned differences, and BOTH are
   needed -- either one alone leaves the same 42/32 residue:

   1. The destinations must be ARRAY REFS, `((u32 *)c)[1]', not plain casts
      `*(u32 *)(c + 0x4)'.  The array ref sets MEM_IN_STRUCT_P, so
      true_dependence stops the stores to c from blocking the SECOND
      template's address chain, and sched1 lifts `lui %hi(D_8002E5E8)' and
      its `lw %lo' / `addiu %lo' into the load-delay slots after
      `lw 0x8($v1)' and `lw 0xC($v1)'.  Through plain casts those three words
      sit after the whole first group and the two delays stay `nop' -- which
      is the 2 extra words.
   2. Element 0 must be read through the POINTER LOCAL, `s1[0]', not through
      the symbol `D_8002E5D8[0]'.  Both fold to `lw %lo(D_8002E5D8)($v1)',
      but through the symbol the local's own materialisation is a separate
      expansion and the same two delays go unfilled.
   Measured and FREE at 40/0: `u32 *s1 = D_8002E5D8;' as an initialiser
   against a separate `s1 = D_8002E5D8;' statement, and that statement's
   position across all five slots of the first group (flat sweep, so NOT
   MEASURABLE rather than free).
   `ovlverify --raw' is 0 differing. */
void func_lo20_80025D9C(u8 *p, u8 *b, u8 *c, u8 *d)
{
    u32 *s1 = D_8002E5D8;
    u32 *s2 = D_8002E5E8;

    ((u32 *)c)[0] = s1[0];
    ((u32 *)c)[1] = s1[1];
    ((u32 *)c)[2] = s1[2];
    ((u32 *)c)[3] = s1[3];
    ((u32 *)d)[0] = s2[0];
    ((u32 *)d)[1] = s2[1];
    ((u32 *)d)[2] = s2[2];
    *(u8 **)(b + 0x4) = c;
    *(u8 **)(b + 0x8) = d;
    *(s32 *)b = 0;
    *(s16 *)(*(u8 **)(b + 0x4) + 0x8) = 0x2C;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xA) = -0x8;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xC) = 0x200;
    *(s16 *)(*(u8 **)(b + 0x4) + 0x6) = 0;
    (*(u8 **)(b + 0x4))[0xF] = 4;
}

/* 112 words, 0 differing, FIRST COMPILE.  One of the two bodies the carve had
   split: splat carried this body's two-word epilogue as a separate symbol,
   func_lo20_80025FF4, which was "landed" as `void f(void) { }' and read
   2 words / 0 differing because an empty function IS `jr $ra' + `nop'.
   110w head + 2w tail = the 112 measured here.
   No twin: dngtwin finds no carved sibling for ANY lo20 stub at ratio >= 0.70
   (this object is outside the banked slot).  The shape came from two landed
   bodies in this same unit -- func_lo20_80027B6C for the `b + i * 4' slot
   loop and func_lo20_80026878 for the two-deep slot / one-deep prim spelling.

   What it does: dress the caller's slot table (second parameter).  Each slot
   holds a node; the node's field 0 takes a payload pointer and the node's
   +0x4 prim takes its two s16 coordinates.  Slots 0-5 are dressed one at a
   time with two interleaved calls, slots 6-0xA by the loop, slot 0xC after
   func_lo20_80025964.

   LOAD-BEARING, each priced alone from this body at 0 (aligned-difference
   counts INCLUDE register-only rows):

   1. The slot address must be written inline as `b + i * 4', not carried in
      a cursor local -- `c = b + 0x18; ... c += 4;' is 112 words / 13 aligned
      differences, 8 of them register-only, and the cursor's own init moves
      from word 73 to word 61.  loop.c reduces the inline form to exactly the
      cursor the listing shows, and it places the init later.  This
      reproduces func_lo20_80027B6C's fact 2 (6 rows there) and is priced
      again at 2 rows on func_lo20_800280FC: same direction on three bodies,
      three different prices.
   2. The `*(s16 *)(... (b + 0x8) ... + 0x8) = -0x14' store must be written
      BEFORE the func_lo20_80025888 call -- after it the body is 112 words /
      7 aligned differences, because reorg fills that `jal's delay slot with
      the `sh' and two load delays go unfilled when it cannot.  So the LISTING
      shows this store after the jal while the source has it before; the same
      mechanism is worth 22 rows on func_lo20_800280FC and is already
      recorded on func_lo20_80026878.

   Measured and FREE -- both proved by a standalone `tools/cdkgcc -S' of the
   two spellings emitting BYTE-IDENTICAL assembly, so FREE and not merely
   masked:

   - The row expression `i * 0x10 - 0x89' against the split spelling
     `(i - 0xF) * 0x10 + 0x67'.  This NARROWS func_lo20_80027B6C's fact 1,
     which prices those same two shapes at 19 words / 16 aligned differences.
     The difference is the second addend: there the row offset is summed with
     `v * 144 / d', and that sum is what leaves the folded form a one-insn giv
     loop.c declines to reduce.  Where the row expression is the WHOLE stored
     value -- here and on func_lo20_800280FC -- fold reaches the same tree
     from either spelling.  Two bodies.
   - `-0x14' written inline at its three sites against hoisting it into
     `s32 t = -0x14'.  So the callee-saved `$s0' holding that constant across
     two calls is NOT evidence of a source local: cse unifies the three
     CONST_INTs into one pseudo either way.  Same reading as
     func_lo20_8002692C's `c == 0x13' fact, now on a value live across calls.
     NOTE the limit measured on func_lo20_800280FC: this holds because all
     three sites are OUTSIDE the loop.  A constant used both outside a loop
     and inside it is two materialisations in the target, and hoisting it
     into one local costs a word.

   `ovlverify --raw' is 12 differing, every one an unresolved relocation in
   the standalone compile (four data symbols, four calls) matching the
   target's own symbol one for one; relcand ok. */
void func_lo20_80025E3C(u8 *p, s32 b)
{
    s32 i;

    **(u8 ***)b = D_80078C10;
    *(s16 *)(*(u8 **)(*(u8 **)b + 0x4) + 0xA) = 0;
    **(u8 ***)(b + 0x4) = D_800789B8;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x4) + 0x4) + 0x8) = -0x14;
    **(u8 ***)(b + 0x8) = *(u8 **)(p + 0x74) + 0xC;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x8) + 0x4) + 0x8) = -0x14;
    func_lo20_80025888((u8 *)b, 0);
    **(u8 ***)(b + 0xC) = *(u8 **)(p + 0x74);
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0xC) + 0x4) + 0xA) = -0x40;
    func_lo20_80025C6C(*(u8 **)(p + 0x74) + 0x18);
    **(u8 ***)(b + 0x10) = *(u8 **)(p + 0x74) + 0x18;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x10) + 0x4) + 0x8) = -0x14;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x10) + 0x4) + 0xA) = 0x8;
    **(u8 ***)(b + 0x14) = func_8004DC14(D_80029474, 0);
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x14) + 0x4) + 0x8) = 0x7C;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x14) + 0x4) + 0xA) = 0x48;
    for (i = 6; i < 0xB; i++)
    {
        **(u8 ***)(b + i * 4) = D_8007795C;
        *(s16 *)(*(u8 **)(*(u8 **)(b + i * 4) + 0x4) + 0x8) = -0xC;
        *(s16 *)(*(u8 **)(*(u8 **)(b + i * 4) + 0x4) + 0xA) = i * 0x10 - 0x89;
    }
    func_lo20_80025964(p);
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x30) + 0x4) + 0x8) = -0xC;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x30) + 0x4) + 0xA) = 0x17;
}

/* func_lo20_80025FF4 WAS NEVER A FUNCTION. It was defined here as
   `void f(void) { }' and read 2 words / 0 differing -- but only because an empty
   function compiles to `jr $ra' + `nop', which is exactly what a two-word
   EPILOGUE FRAGMENT is. It is the tail of func_lo20_80025E3C, now absorbed into
   it (head size:0x1C0, this address ignore:True in
   splat/dungeon.bin_symbol_addrs.txt), so the symbol no longer exists.

   Every check in this project passed on it: guard.py saw a definition,
   ovlverify saw matching words, declcheck was clean. It took reading a park's
   claim and checking it to find that the headline was counting a non-function
   as landed. See docs/dng-endgame.md. */

/* 34 words, 0 differing.  func_lo20_8002692C's constructor shape: build the
   two sub-records at p + 0x74, publish the caller's four values and install
   the handler at p - 0x10.  func_80069E78 is `strcpy'
   (splat/common_syms.txt), so the fourth parameter is a string pointer even
   though this unit's pre-existing declaration calls it `s32'.

   THE FACT, worth 7 aligned differences, and it is a STATEMENT ORDER fault
   that presents as a clean $s2/$s3 exchange with nothing moved: the
   `p + 0xC' store (c) must be written BEFORE the `p + 0x14' store (b),
   although the listing emits 0x14 first -- sched1 transposes the two
   adjacent independent stores.  All 24 permutations of the four stores were
   measured; only this one reaches 0:
     0xC, 0x14, 0x18, 0x88   0   <- as written
     0x14, 0xC, 0x18, 0x88   7      (the listing's own order)
     0xC, 0x14, 0x88, 0x18   2
     0xC, 0x88, 0x14, 0x18   2
     0xC, 0x18, 0x14, 0x88   5
     the twelve orders starting 0x18 or 0x88   7-12
   So `-da' and a reference bump were both the wrong tool here; the whole
   residue is one adjacent pair's source order.
   Measured and FREE at 34/0: strcpy's second argument as a re-read
   `*(char **)(p + 0x88)' instead of `d' (cse forwards the store either way,
   so d keeps its reference count and the register assignment does not move).
   D_lo20_80025BF4 is an alabel inside func_lo20_80025A0C's listing, the same
   device as D_lo20_800266B0. */
void func_lo20_80025FFC(u8 *p, s32 b, s32 c, s32 d)
{
    func_lo20_80025CD8(*(u8 **)(p + 0x74));
    func_lo20_80025D28(*(u8 **)(p + 0x74) + 0xC);
    *(s32 *)(p + 0xC) = c;
    *(s32 *)(p + 0x14) = b;
    *(s32 *)(p + 0x18) = b + 0x20;
    *(s32 *)(p + 0x88) = d;
    strcpy((char *)(p + 0x78), (char *)d);
    *(u8 **)(p - 0x10) = D_lo20_80025BF4;
}

/* 18 words, 0 differing.  First compile.
   LOAD-BEARING and worth 4 aligned differences / 3 words: all four parameters
   are forwarded to func_lo20_80025FFC.  That callee saves $a0..$a3 into
   $s0..$s3 in its prologue, this unit's only caller of THIS function
   (func_lo20_80026168) sets all four, and forwarding them costs no
   instruction because they are already in place -- but spelling the call with
   constants instead adds three `addiu' and rotates a register.  This is the
   call-arity fact from the brief, in the direction where the arguments are
   invisible in the listing. */
void func_lo20_80026084(u8 *p, s32 b, s32 c, s32 d)
{
    func_lo20_80025FFC(p, b, c, d);
    func_lo20_80025D9C(p, p + 0x44, p + 0x1C, p + 0x2C);
    func_lo20_80025E3C(p, *(s32 *)(p + 0x54));
}

/* 39 words, 0 differing.  First compile.  Allocates the p + 0x58 handle
   table and its 6-entry index, copies the 3-word D_8002E5E8 template to
   p + 0x38 and publishes it; returns whether both allocations succeeded.
   `u8 *func_80049004(u8 **, s32, s32)' and `s32 func_80048FBC(u8 *, s32)'
   are both landed in csrc/unk_1C540.c.

   THE FACT, worth 1 word / 32 aligned differences: func_80049004 takes
   THREE arguments and the middle one is THIS function's own second
   parameter, forwarded.  $a1 is never written before the `jal', which reads
   as no argument at all -- but an explicit constant there is 40 words and
   32 rows, because the pass-through costs no instruction.  That is what
   settles the arity: a one-parameter reading cannot produce this listing.
   Also LOAD-BEARING, 3 aligned differences: `r = 1' must come AFTER the
   func_800491CC call, the same fact func_lo20_800269E8 prices at 2.
   Measured and FREE at 39/0, so NEITHER is why this lands:
     - a `u8 *q' local for p + 0x58 against writing it inline at both call
       sites (cse unifies it, so the `addu $a0, $s1, $zero' repeated for the
       second call is not evidence of a source local);
     - the two gates as one `&&' with the assignment inside it instead of
       nested `if's.  They test different addresses, so fold_truthop never
       applies. */
s32 func_lo20_800260CC(u8 *p, s32 n)
{
    s32 r;
    u8 *q;

    r = 0;
    q = p + 0x58;
    *(u8 **)(p + 0x54) = func_80049004((u8 **)q, n, 6);
    if (*(u8 **)(p + 0x54) != NULL)
    {
        *(s32 *)(p + 0x74) = func_80048FBC(q, 6);
        if (*(s32 *)(p + 0x74) != 0)
        {
            u32 *s2 = D_8002E5E8;

            *(u32 *)(p + 0x38) = s2[0];
            *(u32 *)(p + 0x3C) = s2[1];
            *(u32 *)(p + 0x40) = s2[2];
            func_800491CC(*(u32 ***)(p + 0x54), (u32)(p + 0x38), 0xD);
            r = 1;
        }
    }
    return r;
}

/* 58 words, 0 differing.  FIRST COMPILE, so read the priced block below
   before trusting any spelling in here: everything else was chosen, not
   measured.

   Twin: town.bin's `func_800B4F60', landed in csrc/ovl_town.c -- found by
   xsibs (0.911 against func_800B6A0C, the same family) after dngtwin returned
   nothing for every lo20 stub, this object being outside the banked slot so
   there is no carved sibling anywhere.  The twin's shape carried verbatim:
   allocate a node, dress its 0x20 payload, publish it, and on a failed
   payload allocation tear it down and return 0.  Deltas are offsets and
   callees only (0x64/0x50/0x54/0x78 and 0xD here).

   func_lo20_8002845C, 54 words, is this same routine with two parameters
   instead of three; it landed from this body with only the offsets changed.

   Arity: the landed func_lo20_80026084 three listings up records that all
   four of its arguments are forwarded and names THIS function as its only
   caller, so the three parameters are its b/c/d.  That is where they come
   from -- the listing shows $s2/$s3/$s4 set and never read before the call.

   Measured and FREE at 58/0, so NOT why this lands:
     - the 0x1E halfword read-modify-write as a plain cast
       `*(u16 *)((u8 *)o + 0x1E) |= 0x8000' instead of `o->unk_1E'.
   That matters because func_lo20_80026294 in this unit prices the same
   read-modify-write at 1 word / 14 aligned differences and says the ARRAY REF
   is load-bearing.  It does not reproduce here, and the discriminator is the
   `o = 0' that follows: it is independent of both read-modify-writes, so the
   scheduler has a slot to fill whichever way MEM_IN_STRUCT_P falls, and the
   D_800814A0 load never pays a delay.  func_lo20_80026294 has nothing after
   the pair.  Confirmed FREE on func_lo20_8002845C too, which is why this is
   stated as a mechanism rather than a one-body oddity. */
UnkNode *func_lo20_80026168(s32 b, s32 c, s32 d)
{
    UnkNode *o;
    u8 *v;

    o = func_8003FC64(0);
    if (o != 0)
    {
        v = (u8 *)o + 0x20;
        if (func_lo20_800260CC(v, 0xD) != 0)
        {
            o->unk_0C = (u32)((u8 *)o + 0x64);
            *(u32 *)(v + 0x50) = func_lo20_80025D74(*(s32 *)(v + 0x54));
            func_lo20_80026084(v, b, c, d);
            func_8004491C(o, (u32)D_8004CAA0);
            func_lo20_80026314((u8 *)o);
        }
        else
        {
            func_8004B248((u32 *)((u8 *)o + 0x78));
            o->unk_1E |= 0x8000;
            D_800814A0 |= 0x8000;
            o = 0;
        }
    }
    return o;
}

/* 17 words, 0 differing.  First compile.  The second `lw $v0, 0x14($s0)' is
   not a source repetition to avoid -- the call invalidates cse's entry, so
   one `**(s32 **)(p + 0x14)' per statement is what emits it. */
void func_lo20_80026250(u8 *p)
{
    func_8004E99C(**(s32 **)(p + 0x14));
    **(s32 **)(p + 0x14) = 0;
}

/* 22 words, 0 differing.
   THE FACT, and it is worth 1 word / 14 aligned differences, reproduced on
   func_lo20_80026B94 (15) and func_lo20_800285B0 (15): the halfword
   read-modify-write must be an ARRAY REF, `((u16 *)p)[0xF] |= 0x8000', not
   the plain cast `*(u16 *)(p + 0x1E) |= 0x8000'.  The array ref sets
   MEM_IN_STRUCT_P, true_dependence then lets the file-scope scalar
   D_800814A0's `lw' hoist ABOVE the `sh', and the two read-modify-writes
   interleave -- two loads, two `ori', two stores -- so neither pays a load
   delay.  Through the plain cast gcc cannot excuse the field against the
   fixed-address scalar, the D_800814A0 load serialises behind the `sh' and
   costs a `nop'.
   Also load-bearing, 4 aligned differences: p + 0x1E first, D_800814A0
   second. */
void func_lo20_80026294(u8 *p)
{
    if (p != NULL)
    {
        func_lo20_80026250(*(u8 **)(p + 0x74));
        func_8004B248((u32 *)(p + 0x78));
        ((u16 *)p)[0xF] |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* 10 words, 0 differing.  First compile.  TWO facts, both measured here and
   both reproduced on func_lo20_80026314 and func_lo20_80028620, which are the
   same shape:

   - the store must come BEFORE the call (9 aligned differences / 13 words
     after it).  reorg sinks it into the `jal' delay slot, so its position in
     the listing is not its position in the source -- but the direction is
     fixed, because after the call it cannot reach the delay slot at all.
   - the pointer local `q = p + 0x20' is worth 3 aligned differences against
     folding 0x20 into each displacement (`p + 0x30' / `p + 0x74'); the target
     has the `addiu $v0, $a0, 0x20'. */
void func_lo20_800262EC(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x10) = 0;
    func_lo20_80025C4C(*(u8 **)(q + 0x54));
}

/* 11 words, 0 differing.  First compile.  func_lo20_800262EC's shape with a 1
   stored instead of a 0 and a different callee; its two facts (store before
   the call, pointer local for `p + 0x20') were priced there. */
void func_lo20_80026314(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x10) = 1;
    func_lo20_80025C58(*(u8 **)(q + 0x54));
}

/* 12 words, 0 differing.  First compile.
   Measured and FREE at 12/0, so NOT why this lands: writing the constant 4
   twice against hoisting it into a local.  cse produces the
   `addu $a1, $v0, $zero' copy either way, so the shared register is not
   evidence of a source local. */
void func_lo20_80026340(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x8) = 4;
    func_lo20_80025888(*(u8 **)(q + 0x54), 4);
}

/* 6 words, 0 differing.  First compile.
   Measured and FREE at 6/0: `v * 8 - 0x18' against `(v << 3) - 0x18'.  Same
   tree for a power of two, as the brief's lever says. */
void func_lo20_80026370(u8 *p, s32 v)
{
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0x4) + 0x4) + 0x8) = v * 8 - 0x18;
}

/* 14 words, 0 differing.  First compile.  The arguments are permuted: the
   callee gets (b, a, D_800294F8[c]), which is what the three entry copies in
   the listing say. */
s32 func_lo20_80026388(s32 a, s32 b, s32 c)
{
    return func_80049DE8(b, a, D_800294F8[c]);
}

/* 19 words, 0 differing.  First compile.  func_lo20_80026B44 takes ONE
   argument: the `addu $s0, $a1, $zero' in its delay slot is this function
   saving its own second parameter, not an argument being passed.  The
   unit's other caller (func_lo20_80026B94) sets only $a0, which is what
   settles it. */
void func_lo20_800263C0(u8 *p, u8 *q)
{
    func_lo20_80026B44(p);
    **(u8 ***)(p + 0xC) = func_8004DC14(q, 0);
}

/* 63 words, 0 differing.  The carve was wrong twice here: a spurious boundary
   at 0x800264D4 (interior, now a label) and a MISSING one at 0x80026508; the
   size:0x140 of an earlier pass merged the two real functions.  This listing
   is now one function, one prologue, one `jr $ra'.

   SECOND BODY for func_lo20_80025A0C's d-pad step, and the whole shape came
   from it: same `Unk80083160 *g' struct pointer, same 0x10-held / 0x08-pressed
   pair, same `>= 9' repeat counter, same `if (d != 0)' tail.  Here the bits
   are 0xC (0x4 up / 0x8 down) rather than 0x5000, the counter lives at
   p + 0x4, and the tail is func_lo20_80026508's two statements with `d' for
   its -1.  The PARAMETER IS THE +0x20 VIEW, not the object base: the fields
   are p + 0x4/0x8/0x10/0x70 with no `q = p + 0x20', which is what both
   callers (D_lo20_80026690 and D_lo20_800266B0) pass.

   The frame agrees: two callee-saved ($s0, $s1) against one live parameter
   (`p') = one long-lived local, `d'.  `g' is not one -- its last use is
   before the first `jal', so it gets the caller-saved $a0.

   LOAD-BEARING, 1 word / 5 aligned differences (2 register-only): `d = 0'
   must be written BEFORE `if (g->unk_08 != 0)', not as the first statement
   inside it.  The target fills the `beqz $v1' delay slot with
   `addu $s0, $zero, $zero', and reorg can only take a conditional branch's
   slot from an insn that PRECEDES the branch -- there is no annulling here.
   Written inside, the slot takes a `nop' and the `move' lands one insn later
   in the next branch's slot instead.  func_lo20_80025A0C has `d = 0' inside
   its arm and matches, because there the gate it follows is
   `(g->unk_08 & 0x5000)' and the `andi' is what fills that slot.
   This is also why func_lo20_800274F0's `if (d != 0)' placement matters --
   see its header for the other half of the same question.

   NOT a volatile/mixed-spelling re-read: `g->unk_10' is read twice in the
   first arm and `g->unk_08' twice in the second, but `g->unk_08' is also
   REUSED from the gate's load for the `& 0xC' test (the `andi $v0, $v1, 0xC'
   in the first branch's delay slot).  The re-reads are the COMPONENT_REF /
   MEM_IN_STRUCT_P mechanism func_lo20_80025A0C priced: the `p + 0x4' store
   between them makes invalidate_memory drop the entry.  The gate's test has
   no store before it, so cse keeps that one. */
void func_lo20_8002640C(u8 *p)
{
    Unk80083160 *g;
    s32 d;

    g = &D_80083160;
    d = 0;
    if (g->unk_08 != 0)
    {
        if ((g->unk_10 & 0xC) != 0)
        {
            *(s32 *)(p + 0x4) = 0;
            if ((g->unk_10 & 0x4) != 0)
            {
                d = -1;
            }
            else if ((g->unk_10 & 0x8) != 0)
            {
                d = 1;
            }
        }
        else if ((g->unk_08 & 0xC) != 0)
        {
            if (*(s32 *)(p + 0x4) >= 9)
            {
                *(s32 *)(p + 0x4) -= 1;
                if ((g->unk_08 & 0x4) != 0)
                {
                    d = -1;
                }
                else if ((g->unk_08 & 0x8) != 0)
                {
                    d = 1;
                }
            }
            else
            {
                *(s32 *)(p + 0x4) += 1;
            }
        }
        if (d != 0)
        {
            func_80053DA8(0x502);
            *(s32 *)(p + 0x8) =
                func_lo20_80026388(d, *(s32 *)(p + 0x8), *(s32 *)(p + 0x10));
            func_lo20_80026370(*(u8 **)(p + 0x70), *(s32 *)(p + 0x8));
        }
    }
}

/* 17 words, 0 differing.  First compile off the landed func_lo20_800265B8
   below, whose last two statements these are with -1 for its 1.  The symbol
   was MISSING entirely until this batch -- docs/lo20-symbol-table.c records
   the carve getting this address wrong twice.

   SECOND BODY for func_lo20_800265B8's store-before-the-call mechanism, and
   it reproduces with a different price, as the lever says it should: the
   `*(s32 *)(q + 0x8) =' store of func_lo20_80026388's result must be written
   BEFORE the func_lo20_80026370 call that reads it back, so cse forwards the
   stored value into the argument copy and reorg sinks the `sw' into the
   `jal' delay slot.  Routing the result through a local `v' and storing after
   the call is 20 words / 11 aligned differences here -- three words rather
   than func_lo20_800265B8's three rows, because on a body this short the
   extra local also costs a callee-saved register ($s1 appears, and the frame
   grows from 0x18 to 0x20). */
void func_lo20_80026508(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x8) = func_lo20_80026388(-1, *(s32 *)(q + 0x8), *(s32 *)(q + 0x10));
    func_lo20_80026370(*(u8 **)(q + 0x70), *(s32 *)(q + 0x8));
}

/* ABSORBED into func_lo20_8002640C (head size:0x140, this address ignore:True
   in splat/dungeon.bin_symbol_addrs.txt). The symbol no longer exists. */

/* 27 words, 0 differing.  First compile.  func_lo20_800265B8's sibling for
   the empty case: 0x80069EE8 is `memset' (splat/common_syms.txt), so the
   first call clears q + 0x14 for `D_800294F8[q[0x10]] * 2 | 1' bytes.
   LOAD-BEARING, 2 aligned differences: the `*(s32 *)(q + 0x8) = 0' store is
   written BEFORE the func_lo20_80026370 call so reorg can sink it into the
   `jal' delay slot.
   Measured and FREE at 27/0: `* 2 + 1' instead of `* 2 | 1'.  combine knows
   the low bit of a doubled value is clear and emits `ori' for both. */
void func_lo20_8002654C(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    memset(*(u8 **)(q + 0x14), 0, D_800294F8[*(s32 *)(q + 0x10)] * 2 | 1);
    func_lo20_800263C0(*(u8 **)(q + 0x70), *(u8 **)(q + 0x14));
    *(s32 *)(q + 0x8) = 0;
    func_lo20_80026370(*(u8 **)(q + 0x70), 0);
}

/* 25 words, 0 differing.  First compile.  The pointer local `q = p + 0x20'
   is the unit's idiom (func_lo20_800262EC prices it at 3 rows).
   TWO facts of its own:
   - this function's SECOND parameter is forwarded as func_8004EAC4's second
     argument.  $a1 is never written before that `jal', which reads as no
     argument at all -- but dropping it is 1 aligned difference, because the
     pass-through is what keeps $a1 live into the call.
   - the `*(s32 *)(q + 0x8) =' store of func_lo20_80026388's result is
     written BEFORE the func_lo20_80026370 call that reads it back: 3 aligned
     differences with the call first and the store after.  cse forwards the
     stored value, so the `addu $a1, $v0, $zero' is the argument copy and not
     a reload. */
void func_lo20_800265B8(u8 *p, u8 *b)
{
    u8 *q;

    q = p + 0x20;
    func_8004EAC4(*(u8 **)(q + 0x14), b, *(s32 *)(q + 0x8));
    func_lo20_800263C0(*(u8 **)(q + 0x70), *(u8 **)(q + 0x14));
    *(s32 *)(q + 0x8) = func_lo20_80026388(1, *(s32 *)(q + 0x8), *(s32 *)(q + 0x10));
    func_lo20_80026370(*(u8 **)(q + 0x70), *(s32 *)(q + 0x8));
}

/* Declared because the INCLUDE_ASM at 0x8002640C above carries no prototype
   and the two handler bodies below call it. */
void func_lo20_8002640C(u8 *p);
/* The third part of the merged symbol keeps splat's own label name at the
   OBJECT level while leaving the landed `extern u8 D_lo20_800266B0[]' (and
   func_lo20_8002692C's use of it) untouched -- the same __asm__ renaming
   device as func_lo20_80026DE0_r at the top of this file, used in reverse:
   on the DEFINITION rather than on a second declaration. */
void D_lo20_800266B0_f(u8 *p) __asm__("D_lo20_800266B0");

/* 59 words over THREE C definitions, 0 differing, measured with
   `PAIRVERIFY_SPLIT=1 pairverify.py <copy> func_lo20_8002661C
   D_lo20_80026690 D_lo20_800266B0'.  Plain ovlverify cannot measure this
   symbol: it takes the candidate's extent from the HEAD only.

   The symbol stays MERGED because D_lo20_800266B0 is stored as a handler
   pointer by the landed func_lo20_8002692C, which names it by splat's
   data-label spelling.

   THIS PART, 29 words: func_lo20_8002654C's body with `strcpy' in place of
   its `*(s32 *)(q + 0x8) = 0' tail -- same memset of the +0x14 buffer for
   `D_800294F8[q[0x10]] * 2 | 1' bytes, same func_lo20_800263C0 publish.
   func_80069EE8 is `memset' and func_80069E78 is `strcpy'
   (splat/common_syms.txt).  First compile.
   The frame agrees: two callee-saved ($s0, $s1) against one live parameter
   (`b', which must survive the memset call) = one long-lived local, `q'. */
void func_lo20_8002661C(u8 *p, u8 *b)
{
    u8 *q;

    q = p + 0x20;
    memset(*(u8 **)(q + 0x14), 0, D_800294F8[*(s32 *)(q + 0x10)] * 2 | 1);
    strcpy((char *)*(u8 **)(q + 0x14), (char *)b);
    func_lo20_800263C0(*(u8 **)(q + 0x70), *(u8 **)(q + 0x14));
}

/* 8 words, the second part.  A bare forwarder, the same shape as the landed
   func_lo20_80027A68.  Named D_lo20_80026690 because that is the `alabel'
   func_lo20_8002661C's listing gives this address and the third part below
   stores it as the next handler; splat's dungeon.bin_undefined_syms_auto.txt
   also assigns the name absolutely, and an ld probe confirms a script
   assignment and an object definition of the same symbol coexist (the script
   value wins and it is the same address), so the definition is link-safe.
   The parameter is forwarded: `$a0' is never written before the `jal', which
   is what a pass-through looks like. */
void D_lo20_80026690(u8 *p)
{
    func_lo20_8002640C(p);
}

/* 22 words, the third part: the handler func_lo20_8002692C installs at
   p - 0x10.  Counts p[0] up to 5, publishes it scaled into the +0x64
   record's +0x6 halfword, and on the fifth tick resets the counter and
   installs the bare forwarder above as the next handler.
   The two reads of `*(s32 *)p' are both real: the intervening `sh' through
   an unrelated pointer invalidates cse's entry for the first one.

   LOAD-BEARING, 1 differing: the scale must be written `* 0x400' and NOT
   `<< 10'.  The destination is a `sh', so with a SHIFT_EXPR in the way
   force_to_mode propagates the 16-bit mask back through the chain into the
   load and the whole 32-bit read narrows to `lhu 0($a0)'; MULT_EXPR blocks
   it and the load stays `lw'.  This is the `lh'/`lhu' lever of
   docs/matching-levers.md:19188 (func_8009792C, ovl_town) firing on a FULL
   WORD load rather than a sub-word one -- same cure, one row. */
void D_lo20_800266B0_f(u8 *p)
{
    *(s16 *)(*(u8 **)(p + 0x64) + 0x6) = *(s32 *)p * 0x400;
    *(s32 *)p += 1;
    if (*(s32 *)p >= 5)
    {
        *(s32 *)p = 0;
        *(void (**)(u8 *))(p - 0x10) = D_lo20_80026690;
    }
    func_lo20_8002640C(p);
}

/* 21 words, 0 differing.  func_lo20_80025CD8's shape with the +0x4 word
   coming from the global D_800294FC instead of a stack slot, p[0] a plain
   store rather than `|= 0x80', and p itself returned.
   LOAD-BEARING, 1 aligned difference: `*(s8 *)(p + 0x2) = -0x21' -- see
   func_lo20_80025CD8's comment for the mechanism.
   Measured and FREE at 21/0: `p[0xA] = v == 1 ? 0x42 : 0x5A' instead of the
   two-armed `if'.  Neither value is 0, so jump.c's store-flag transform does
   not apply and both spellings keep the branch. */
u8 *func_lo20_80026708(u8 *p, s32 v)
{
    p[1] = 0x28;
    *(u32 *)(p + 0x4) = D_800294FC;
    *(s8 *)(p + 0x2) = -0x21;
    p[3] = 5;
    if (v == 1)
    {
        p[0xA] = 0x42;
    }
    else
    {
        p[0xA] = 0x5A;
    }
    p[0xB] = 0x16;
    p[0] = 0x80;
    return p;
}

/* 21 words, 0 differing.  func_lo20_80025CD8's shape again; the `u32 t[2]'
   addressable local is worth 5 words / 21 aligned differences here (a scalar
   `u32 t' is 16 words with no frame).  The constant needs `lui' + `ori'
   because 0x8040F0 is not an `addiu' immediate, which is the one word this
   body has over func_lo20_80025CD8. */
void func_lo20_8002675C(u8 *p)
{
    u32 t[2];

    t[0] = 0x8040F0;
    p[1] = 0x28;
    *(u32 *)(p + 0x4) = t[0];
    p[2] = 0;
    p[3] = 0x18;
    p[0xA] = 7;
    p[0xB] = 2;
    p[0] |= 0x80;
}

/* 10 words, 0 differing.  First compile.  func_lo20_80025D74's shape. */
u32 func_lo20_800267B0(s32 a)
{
    return func_800491F4(a, D_80029500, 4);
}

/* 40 words, 0 differing.  func_lo20_80025D9C's body with -0x60/-0x70 in
   place of 0x2C/-0x8; both of its facts (array-ref destinations, element 0
   through the pointer local) were priced there at 2 words / 32 rows each and
   both are needed here too -- the plain-cast form is 42/32 on this body as
   well.  `ovlverify --raw' is 0 differing. */
void func_lo20_800267D8(u8 *p, u8 *b, u8 *c, u8 *d)
{
    u32 *s1 = D_8002E5D8;
    u32 *s2 = D_8002E5E8;

    ((u32 *)c)[0] = s1[0];
    ((u32 *)c)[1] = s1[1];
    ((u32 *)c)[2] = s1[2];
    ((u32 *)c)[3] = s1[3];
    ((u32 *)d)[0] = s2[0];
    ((u32 *)d)[1] = s2[1];
    ((u32 *)d)[2] = s2[2];
    *(u8 **)(b + 0x4) = c;
    *(u8 **)(b + 0x8) = d;
    *(s32 *)b = 0;
    *(s16 *)(*(u8 **)(b + 0x4) + 0x8) = -0x60;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xA) = -0x70;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xC) = 0x200;
    *(s16 *)(*(u8 **)(b + 0x4) + 0x6) = 0;
    (*(u8 **)(b + 0x4))[0xF] = 4;
}

/* 45 words, 0 differing.  Aims the four slot pointers of the +0x10 record
   at their payloads: slot 0 gets D_80029508[p->unk_10], slots 1 and 2 get
   p + 0x2C and p + 0x20, slot 3 a handle built by func_8004DC14, and then
   the handle's prim gets its two coordinates.

   THE SHAPE FACT: each slot is TWO dereferences deep but the prim fields are
   only ONE deep off the slot -- `*(u8 **)(*(u8 **)(b + 0xC) + 0x4)', not
   `**(u8 ***)(b + 0xC) + 0x4'.  Written with the extra indirection the body
   is 49 words / 18 differing, two words per site.
   Also LOAD-BEARING, 4 aligned differences each way: the b + 0x4 store must
   PRECEDE the func_lo20_80026370 call (reorg sinks it into the `jal' delay
   slot) and the b + 0x8 store must FOLLOW it.  Written the other way round
   each is 45 words / 4 rows, so the two stores' positions relative to the
   call are both real and not a schedule to read off the listing.
   The second parameter stays `s32' because that is what this unit's
   pre-existing declaration says and what the landed caller
   func_lo20_800269A0 passes. */
void func_lo20_80026878(u8 *p, s32 b)
{
    **(s32 **)b = D_80029508[*(s32 *)(p + 0x10)];
    **(u8 ***)(b + 0x4) = p + 0x2C;
    func_lo20_80026370((u8 *)b, 0);
    **(u8 ***)(b + 0x8) = p + 0x20;
    **(u8 ***)(b + 0xC) = func_8004DC14(*(u8 **)(p + 0x14), 0);
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0xC) + 0x4) + 0x8) = 0x68;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0xC) + 0x4) + 0xA) = 0x88;
}

/* 29 words, 0 differing.  First compile.  func_lo20_80028210's shape: the
   record's own fields, two sub-records built by func_lo20_80026708 and
   func_lo20_8002675C, and the handler installed at p - 0x10.
   D_lo20_800266B0 is an `alabel' inside func_lo20_8002661C's listing, the
   same device as D_lo20_80027F34; relcand confirms the symbol.
   Measured and FREE at 29/0: `c == 0x13' written twice (once for the p +
   0x10 store, once as func_lo20_80026708's argument) against hoisting it
   into a local.  cse unifies it either way, so the shared `$a1' is not
   evidence of a source local -- and note the flag really is one `xori' +
   `sltiu', which is the store-flag transform this unit fights elsewhere
   working for us. */
void func_lo20_8002692C(u8 *p, s32 b, s32 c, s32 d)
{
    *(s32 *)(p + 0xC) = c;
    *(s32 *)(p + 0x10) = c == 0x13;
    func_lo20_80026708(p + 0x20, c == 0x13);
    func_lo20_8002675C(p + 0x2C);
    *(s32 *)(p + 0x14) = d;
    *(s32 *)(p + 0x1C) = b;
    *(u8 **)(p - 0x10) = D_lo20_800266B0;
}

/* 18 words, 0 differing.  First compile.  func_lo20_80026084's shape; its
   four-argument forwarding fact (4 rows / 3 words) was priced there, and
   func_lo20_8002692C likewise saves $a0..$a3. */
void func_lo20_800269A0(u8 *p, s32 b, s32 c, s32 d)
{
    func_lo20_8002692C(p, b, c, d);
    func_lo20_800267D8(p, p + 0x60, p + 0x38, p + 0x48);
    func_lo20_80026878(p, *(s32 *)(p + 0x70));
}

/* 31 words, 0 differing.  Allocates the p + 0x74 handle table, and on
   success copies the 3-word D_8002E5E8 template to p + 0x54 and publishes it
   through func_800491CC.  Returns whether the allocation succeeded.

   TWO facts:
   1. There must be NO pointer local for the call's result -- the test and
      the p + 0x70 store both read `*(u8 **)(p + 0x70)' and cse forwards the
      stored value.  With a `u8 *q' holding it, the `addu $a0, $v0, $zero'
      moves ahead of the `beqz' and the branch tests $a0: 10 aligned
      differences.  func_800491CC's first argument is that same forwarded
      read, which is where the target's `addu $a0, $v0, $zero' comes from.
   2. `r = 1' must be the LAST statement of the arm, after the
      func_800491CC call -- 2 aligned differences at every one of the other
      four slots (a flat sweep: 2, 2, 2, 2, 0), which is the signature of a
      position that only the last slot satisfies rather than a curve.
   Here the plain cast `*(u32 *)(p + 0x54)' is what lands and the array-ref
   form func_lo20_80025D9C needs is not required: there is only one template
   symbol, so nothing has to be lifted past the stores. */
s32 func_lo20_800269E8(u8 *p)
{
    s32 r;

    r = 0;
    *(u8 **)(p + 0x70) = func_80048EE4((u8 **)(p + 0x74), 4);
    if (*(u8 **)(p + 0x70) != NULL)
    {
        u32 *s2 = D_8002E5E8;

        *(u32 *)(p + 0x54) = s2[0];
        *(u32 *)(p + 0x58) = s2[1];
        *(u32 *)(p + 0x5C) = s2[2];
        func_800491CC(*(u32 ***)(p + 0x70), (u32)(p + 0x54), 4);
        r = 1;
    }
    return r;
}

s32 func_8004491C(UnkNode *, u32);

u8 *func_lo20_80026A64(s32 b, s32 c, s32 d)
{
    u8 *p;
    u8 *q;

    p = (u8 *)func_8003FC64(0);
    if (p != NULL)
    {
        q = p + 0x20;
        if (func_lo20_800269E8(q) != 0)
        {
            *(u8 **)(p + 0xC) = p + 0x80;
            *(s32 *)(q + 0x6C) = func_lo20_800267B0(*(s32 *)(q + 0x70));
            func_lo20_800269A0(q, b, c, d);
            func_8004491C((UnkNode *)p, (u32)D_8004CAA0);
            return p;
        }
        func_8004B1A4(*(s32 *)(q + 0x74));
        ((u16 *)p)[0xF] |= 0x8000;
        D_800814A0 |= 0x8000;
        p = NULL;
    }
    return p;
}


/* ABSORBED into func_lo20_80026A64 (head size:0xE0, this address ignore:True in
   splat/dungeon.bin_symbol_addrs.txt). The carve cut the constructor four words
   in: the head sets up the 0x28 frame this half saves $ra into, which is why
   this listing had no `addiu $sp' of its own. */

/* 20 words, 0 differing.  First compile.  func_lo20_80026250's two
   statements under a gate on the same value; the gate's arm is a
   fall-through, so it is the same cse block and the second read of p + 0xC
   collapses into the branch's own register, which is why the body reads the
   expression three times and the listing loads it twice.
   Measured and FREE at 20/0: an `s32 v' local for the gated value instead of
   writing `**(s32 **)(p + 0xC)' at all three sites. */
void func_lo20_80026B44(u8 *p)
{
    if (**(s32 **)(p + 0xC) != 0)
    {
        func_8004E99C(**(s32 **)(p + 0xC));
        **(s32 **)(p + 0xC) = 0;
    }
}

/* 26 words, 0 differing.  func_lo20_80026294's teardown with a `q = p +
   0x20' indirection on the two callees and `p' itself still used for the
   +0x1E halfword.  Its array-ref fact reproduces at 1 word / 15 aligned
   differences; see func_lo20_80026294's comment for the mechanism.
   func_lo20_80026B44 takes ONE argument (func_lo20_800263C0's comment
   settles that). */
void func_lo20_80026B94(u8 *p)
{
    u8 *q;

    if (p != NULL)
    {
        q = p + 0x20;
        func_lo20_80026B44(*(u8 **)(q + 0x70));
        func_8004B1A4(*(s32 *)(q + 0x74));
        ((u16 *)p)[0xF] |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* 9 words, 0 differing.  Resurrects docs/dng-parks/func_lo20_80026BFC.c
   (agent-h161, 9 words / 3 aligned differences); the park's diagnosis was
   right and its remedy was one spelling short.

   THE FACT: the `return 1' arm must be an EARLY RETURN and the zero arm a
   LABELLED FALL-OUT.  jump.c's store-flag transform (jump.c:1139-1200, and
   the park proved it fires here despite BRANCH_COST 1 because
   HAVE_conditional_move is defined) needs the insn right after the condjump
   to be a lone `SET x, const' whose block then reaches the condjump's OWN
   label.  An early `return 1' makes the taken arm a value-plus-jump-to-
   epilogue, and the trailing `zero: return 0;' makes the fall-through block
   start with a CODE_LABEL, so `next_nonnote_insn (insn)' is not an INSN at
   all.  reorg then builds the target: it steals `addiu $v0, 1' out of the
   return-1 block into the branch's delay slot, the block dies, and
   relax_delay_slots inverts the branch over the `j' that is left.

   Priced on this body, all comparable because at 9 words the gate IS the
   body:

     as written                                             9w /  0
     `if (X != 0) goto zero; return 1; zero: return 0;'     9w /  0
     park's kept body (r pre-set, `else return 1')          9w /  3
     `goto zero'/`goto one' with BOTH arms as stores        9w /  4
     the same with the zero arm labelled inside the `if'    9w /  4
     `r = 0' PRE-SET plus any both-arms-store form          7w /  7
     `r = 0' pre-set plus a label on the zero arm           7w /  7

   So the park's own observation that a pre-set `r' is what puts the load in
   $v1 is true and is a DEAD END: every pre-set form hands jump.c its `x = a'
   and collapses to the 7-word `sltiu'.  The load lands in $v1 for free once
   the arms are right. */
s32 func_lo20_80026BFC(u8 *p)
{
    if (p == NULL)
    {
        goto zero;
    }
    if (*(s32 *)(p + 0x28) == 0)
    {
        return 1;
    }
zero:
    return 0;
}

extern u8 D_80029510[];

s32 func_lo20_80026C20(u8 *p)
{
    s32 r;
    s32 n;
    s32 j;
    u8 *c;
    s32 x;

    r = 0;
    if (p != NULL)
    {
        p += 0x20;
        if (*(s32 *)(p + 0xC) == 0x13)
        {
            n = 6;
        }
        else
        {
            n = 9;
        }
        for (j = 0; j < n * 2; j += 2)
        {
            c = *(u8 **)(p + 0x14) + j;
            x = c[0];
            if (x == 0)
            {
                break;
            }
            if (!((x == D_80029510[0] && c[1] == D_80029510[1]) ||
                  (x == 0x20 && c[1] == 0x20)))
            {
                r = 1;
            }
        }
    }
    return r;
}


/* ABSORBED into func_lo20_80026C20, whose listing now runs to the real end of
   the function (size:0xAC in splat/dungeon.bin_symbol_addrs.txt, this address
   ignore:True). The symbol no longer exists, so no guard.py ABSORBED entry is
   needed -- unlike func_lo20_800280F4, where splat still emits it. */

/* 3 words, 0 differing.  First compile. */
s32 func_lo20_80026CCC(u8 *p)
{
    return *(s32 *)(p + 0x34);
}

/* 6 words, 0 differing.  First compile. */
void func_lo20_80026CD8(u8 *p)
{
    **(s32 **)(p + 0xC) = 0;
    **(s32 **)(p + 0x10) = 0;
}

/* 7 words, 0 differing.  First compile.  func_lo20_80026CD8's two indirect
   stores with real values; func_lo20_80025C58 supplies the D_800789B8 half. */
void func_lo20_80026CF0(u8 *p, s32 v)
{
    **(u8 ***)(p + 0xC) = D_800789B8;
    **(s32 **)(p + 0x10) = v;
}

/* 53 words, 0 differing, after four spellings.  No twin: dngtwin finds no
   carved sibling for ANY lo20 stub (this object is outside the banked slot),
   and xsibs' best resident offer was town.bin's func_800B47BC at 0.759, which
   is a different routine.  Written from the listing.

   The magic multiply, read off the raw hex rather than guessed:
   0x38E38E39 with `sra 4' after `mfhi' is /72, and with `sra 1' it is /9.
   So the source is `n %= 72' then `n / 9' and `n % 9', one `mult' each --
   cse shares each quotient with its remainder.

   THREE facts, each priced from this body AT 0, one change at a time:

   1. Worth 1 word / 25 aligned differences -- the convert.c narrowing trap.
      The constant must sit on the addend that is NOT the unsigned byte load:
      `(cx - 0x29) + (byte >> 1)', never `cx + ((byte >> 1) - 0x29)'.
      Written the second way the whole sum is narrowed to the s16 store, trunc1
      takes `typex = unsigned_type (short)', fold rewrites MINUS(byte, 41) as
      PLUS(byte, 65495) and cc1psx emits `ori $v1, $zero, 0xFFD7' plus a
      register `addu' where the target has one `addiu $v0, $v0, -0x29'.
      Diagnostic: an `ori reg, zero, 0xFFxx' against an `addiu' with a negative
      immediate.  The same applies to the `+ 0xF' pair at 0xA.
      Note the FIRST store, `cx - 0x2B', has no load in its sum and is immune.
   2. Worth 11 aligned differences: the parameter `n' is reused as the running
      remainder (`n %= 72'), not copied into a fresh local.  With `i = n % 72'
      the whole division chain shifts register: `mfhi $t0' where the target has
      `mfhi $a3', and the remainder lands in $v1 instead of back in $a1.
   3. Worth 3 aligned differences: TWO pointer locals, `q' and `r', one per
      p + 0x10 read.  Reusing one `q' for both statements puts two sets on the
      pseudo and costs 3 rows (reg_n_sets, not allocation priority).

   The two p + 0xC reads are written out inline twice on purpose -- the `sh'
   between them invalidates the load, so the target's reload is what plain C
   gives and no local is wanted there. */
void func_lo20_80026D0C(u8 *p, s32 n)
{
    s32 cx;
    s32 cy;
    u8 *q;
    u8 *r;

    n %= 72;
    cy = (n / 9) * 16;
    cx = (n % 9) * 11;
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0xC) + 0x4) + 0x8) = cx - 0x2B;
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0xC) + 0x4) + 0xA) = cy + 0xF;
    q = *(u8 **)(p + 0x10);
    *(s16 *)(*(u8 **)(q + 0x4) + 0x8) = (cx - 0x29) + ((*(u8 **)q)[0xA] >> 1);
    r = *(u8 **)(p + 0x10);
    *(s16 *)(*(u8 **)(r + 0x4) + 0xA) = (cy + 0xF) + ((*(u8 **)r)[0xB] >> 1);
}

/* 20 words, 0 differing.  First compile.
   THE CALL IS FOUR ARGUMENTS TO A LANDED TWO-PARAMETER FUNCTION.  The
   listing sets $a0..$a3 before `jal func_lo20_80025040', and that body is
   already landed here as `char *func_lo20_80025040(char *dst, s32 i)'.  The
   three entry copies are real -- they are dead after the call and computed
   only for it -- so this unit declares the arity-4 alias
   func_lo20_80025040_4 rather than widening the landed prototype.  Spelled
   with two arguments the body is three words short. */
void func_lo20_80026DE0(s32 a, s32 b)
{
    char *r;

    r = (char *)func_8004B404(0x91);
    if (r != NULL)
    {
        func_lo20_80025040_4(r, a, b, 0x48);
    }
}

/* 16 words, 0 differing, after seven spellings.  THE FACT, and it generalises
   to every walk of this 0x13-stride table in the bank:

   The base must be a CONSTANT POINTER LOCAL holding 0x80010000, loop-invariant,
   with the stride AND the 0x57D2 inside the subscript.  Then loop.c reduces
   `i * 0x13' onto the base register and leaves 0x57D2 as the load's
   displacement, which is the target's `lui $v1, 0x8001' + `lbu 0x57D2($v1)'
   + `addiu $v1, $v1, 0x13' -- 16 words, one address instruction.

   splat prints those two words as `%hi(D_800157D2)' / `%lo(D_800157D2)', and
   that rendering is NOT evidence of a symbol: the identical instruction words
   appear in func_lo20_80026F04/func_lo20_80026F1C, where splat prints them as
   the constant `(0x80010000 >> 16)' and `0x57D2'.  Rejected, all 17 words
   (one address word too many) and 2-3 aligned differences:

     D_800157D2[i * 0x13]                                17w / 3
     u8 *q = D_800157D2, *q, q += 0x13                   17w / 3
     the same with `extern u8 D_800157D2[0x4C0]'         17w / 3
     the same with `extern u8 D_800157D2[][0x13]'        17w / 3
     the same with `extern u8 D_800157D2' (scalar)       17w / 3
     u8 *q = (u8 *)0x800157D2, *q, q += 0x13             17w / 2 (lui+ori)
     u8 *q = (u8 *)0x80010000, q[0x57D2], q += 0x13      17w / 2 (lui+ori)
     s32 k, D_800157D2[k], k += 0x13                     19w / 12

   Why no symbol spelling can reach it, checked with a standalone
   tools/cdkgcc probe: cc1psx materialises a SYMBOL's address with
   `lui %hi' + `addiu %lo' whenever the address goes into a register, and
   folds `%lo' into a MEM only for a single loop-invariant access.  And once
   the pointer is a biv, loop.c folds a constant subscript into its INIT
   (`lui' + `ori'), so the displacement only survives when the base register
   is loop-INVARIANT and the index is the giv. */
s32 func_lo20_80026E30(s32 a)
{
    s32 n;
    s32 i;
    u8 *b;

    n = 0;
    b = (u8 *)0x80010000;
    for (i = 0; i < 0x40; i++)
    {
        if (b[i * 0x13 + 0x57D2] == 0)
        {
            break;
        }
        if (b[i * 0x13 + 0x57D2] == a)
        {
            n++;
        }
    }
    return n;
}

/* 20 words, 0 differing.  First compile off the landed func_lo20_80026E30,
   whose constant-base fact carries verbatim: the base must be a
   loop-INVARIANT pointer local holding 0x80010000 with the 0x13 stride and
   the 0x57D2 inside the subscript, so loop.c reduces `i * 0x13' onto the
   base register and leaves the displacement in the `lbu'.  See
   func_lo20_80026E30's comment for the seven rejected symbol spellings.
   `ovlverify --raw' is 0 differing too, so the 0x57D2/0x57D1 displacements
   and the 0x13 stride are byte-confirmed and not masked relocations.
   Measured and FREE at 20/0: the two byte tests as nested `if's instead of
   `&&'.  They read different addresses, so fold_truthop never applies. */
s32 func_lo20_80026E70(s32 a, s32 b)
{
    s32 n;
    s32 i;
    u8 *q;

    n = 0;
    q = (u8 *)0x80010000;
    for (i = 0; i < 0x40; i++)
    {
        if (q[i * 0x13 + 0x57D2] == 0)
        {
            break;
        }
        if (q[i * 0x13 + 0x57D2] == a && q[i * 0x13 + 0x57D1] == b)
        {
            n++;
        }
    }
    return n;
}

/* JOINED func_lo20_80026EC0 + func_lo20_80026ED0 -- 17 words, 0 differing.
   splat/dungeon.bin_symbol_addrs.txt declares this head size:0x44 and
   0x80026ED0 ignore:True, so the tail symbol no longer exists. Returns the
   index of the (m + 1)-th table entry whose byte equals `a', or -1.
   From docs/dng-parks/func_lo20_80026EC0.c, spliced BY HAND at this head's own
   position: parksplice places that multi-body park's three bodies as one block
   and inverts two of them. */
s32 func_lo20_80026EC0(s32 a, s32 m)
{
    s32 n;
    s32 i;
    u8 *b;

    n = 0;
    b = (u8 *)0x80010000;
    for (i = 0; i < 0x40; i++)
    {
        if (b[i * 0x13 + 0x57D2] == a)
        {
            if (n == m)
            {
                return i;
            }
            n++;
        }
    }
    return -1;
}

/* ABSORBED into func_lo20_80026EC0 (head size:0x44, this address ignore:True
   in splat/dungeon.bin_symbol_addrs.txt). The symbol no longer exists. */

/* JOINED func_lo20_80026F04 + func_lo20_80026F1C -- 20 words, 0 differing, and
   0 under --raw too. Head size:0x50, 0x80026F1C ignore:True. Returns the index
   of the first entry at or after `start' whose byte equals `a', or -1.
   THE BASE IS ASSIGNED INSIDE THE LOOP BODY ON PURPOSE: loop.c hoists it into
   the preheader, which is after the entry guard that a runtime start index
   forces. From docs/dng-parks/func_lo20_80026EC0.c. */
s32 func_lo20_80026F04(s32 a, s32 start)
{
    s32 i;
    u8 *q;

    for (i = start; i < 0x40; i++)
    {
        q = (u8 *)0x80010000;
        if (q[i * 0x13 + 0x57D2] == a)
        {
            return i;
        }
    }
    return -1;
}

/* ABSORBED into func_lo20_80026F04 (head size:0x50, this address ignore:True
   in splat/dungeon.bin_symbol_addrs.txt). The symbol no longer exists. */

/* 21 words, 0 differing.  First compile.  func_lo20_80026E70's table walk
   with a match COUNTER and an early return of the index: same constant base,
   same 0x13 stride, no zero terminator test.  `ovlverify --raw' is 0 too. */
s32 func_lo20_80026F54(s32 a, s32 b, s32 c)
{
    s32 n;
    s32 i;
    u8 *q;

    n = 0;
    q = (u8 *)0x80010000;
    for (i = 0; i < 0x40; i++)
    {
        if (q[i * 0x13 + 0x57D2] == a && q[i * 0x13 + 0x57D1] == b)
        {
            if (n == c)
            {
                return i;
            }
            n++;
        }
    }
    return -1;
}

/* 24 words, 0 differing, after fifteen spellings.  THE FACT, and it is the
   one thing that separates this from func_lo20_80026E70/func_lo20_80026F54:
   because the loop starts at a RUNTIME index, gcc emits an entry guard, and
   the constant base must be materialised INSIDE the loop body (loop.c hoists
   it) rather than before the loop.

     base assigned inside the loop body               24w /  0
     base assigned before the loop                    23w / 24
     base assigned after an explicit `if (c < 0x40)'  24w /  0
     base written inline at both subscripts           30w / 28
     a cursor `q = base + c * 0x13', `q += 0x13'      25w / 24
     an `s32 k' offset local, base invariant          23w / 24

   Two things go wrong with the base before the loop, and the hoist fixes
   both.  The entry guard splits the preheader off, so `i = c' and the giv's
   init land in different basic blocks and the copy `addu $a3, $a2, $zero'
   survives -- with the base before the loop cse propagates the constant into
   the giv init, the copy is folded away and the body is a word short.  And
   the lui's LUID then falls AFTER the whole `* 0x13' shift-add chain, so
   sched1 (equal costs, tie broken on INSN_LUID) emits it at word 7 where the
   target has it at word 4.
   Measured and FREE at 24/0: reusing the parameter `c' as the counter
   instead of a separate `i'.  `ovlverify --raw' is 0 differing. */
s32 func_lo20_80026FA8(s32 a, s32 b, s32 c)
{
    s32 i;
    u8 *q;

    for (i = c; i < 0x40; i++)
    {
        q = (u8 *)0x80010000;
        if (q[i * 0x13 + 0x57D2] == a && q[i * 0x13 + 0x57D1] == b)
        {
            return i;
        }
    }
    return -1;
}

s32 func_lo20_80026EC0(s32, s32);
s32 func_lo20_80026F04(s32, s32);

s32 func_lo20_80027008(s32 a, s32 b, s32 c)
{
    s32 k;
    s32 i;
    u8 *t;
    u8 *base;

    b = b / 72;
    t = (u8 *)func_8004B404(0x91);
    if (t != NULL)
    {
        c -= b * 8;
        if (c >= 9)
        {
            c = 8;
        }
        k = func_lo20_80026EC0(a, b * 8);
        for (i = 0; i < c; i++)
        {
            base = (u8 *)0x800157C0;
            strncpy((char *)(t + i * 0x12), (char *)(k * 0x13 + (s32)base), 0x12);
            k = func_lo20_80026F04(a, k + 1);
        }
    }
    return (s32)t;
}


/* ABSORBED into func_lo20_80027008 (size:0x108 in
   splat/dungeon.bin_symbol_addrs.txt, this address ignore:True). The symbol no
   longer exists, so no guard.py entry is needed. */

/* 15 words, 0 differing, after eleven spellings.  THREE facts:

   1. The gate is written `if (a != 0x39) k = a; else k = 2;'.  Written the
      other way round the then-arm becomes the fall-through, regmove folds
      `k = a' into $a0 and `k' loses its own register: 13 aligned differences.
      Priced: `!=' form 12, `==' form 13, ternary 13 (before fact 2 was
      found, so these are mid-fight figures -- see below).
   2. TWO locals, `o' for `k * 65' and `q' for `&D_lo20_800287EC[j * 13]',
      and `o' MUST be assigned first: 8 aligned differences with the two
      assignments swapped.  Without the locals fold reassociates the symbol
      onto `k * 65' instead of onto `j * 13' and the two `addu' take each
      other's operands -- every inline spelling is 11 or 12 rows:
        &D[k * 65 + j * 13]                         12
        &D[j * 13] + k * 65                         11
        D + j * 13 + k * 65                         11
        (u8 *)(k * 65 + (s32)&D[j * 13])            12
        (u8 *)(k * 65 + ((s32)D + j * 13))          12
        o = k * 65; (u8 *)(o + (s32)&D[j * 13])     12
        o = k * 65; &D[j * 13] + o                   8
   3. The final add is spelled INT FIRST, `(u8 *)(o + (s32)q)', worth exactly
      1 aligned difference against `q + o'.  pointer_int_sum always builds
      PLUS(ptr, intop), and the target's `addu $v0, $v1, $v0' has the index in
      $v1 as rs. */
u8 *func_lo20_80027110(s32 a, s32 j)
{
    s32 k;
    s32 o;
    u8 *q;

    if (a != 0x39)
    {
        k = a;
    }
    else
    {
        k = 2;
    }
    o = k * 65;
    q = &D_lo20_800287EC[j * 13];
    return (u8 *)(o + (s32)q);
}

/* 119 words, 0 differing, after three spellings.  No twin (see
   func_lo20_80026D0C's note: lo20 has no carved sibling at any ratio).
   Arity and types were already fixed by the landed caller
   func_lo20_800273E4, which calls `func_lo20_8002714C(*(s32 *)p, b, n, c)'
   against the declaration at the top of this unit.

   func_80069E88 is `strncpy' -- taken from splat/common_syms.txt, not written
   as an address.  0x800157C0 is OUTSIDE the loaded image and arrives as
   `lui' + `ori', i.e. gas' `li' macro and a CONST_INT, so it is an integer
   constant in the C and not a symbol; loop.c then hoists it into $s5 in each
   loop.  The same 0x38E38E39/`sra 4' pair as func_lo20_80026D0C is /72.

   FOUR facts, each priced from this body AT 0, one change at a time:

   1. Worth 24 words / 67 aligned differences, the largest: the tail loop is
      written out TWICE, once in each arm of `if (b == 0)'.  Shared as one loop
      after the if/else the body is 95 words -- jump2 does NOT rebuild the two
      copies, because each arm's entry test is specialised differently (the
      `b != 0' arm knows i == 0 and emits `blez $s3', the other enters with
      i == 5 and emits `slt').  Two preheaders, two loops.
   2. Worth 1 word / 9 aligned differences: the parameter `b' is reused
      (`b /= 72'), not copied into a `rows' local.  `b' is then live across the
      func_8004B404 call, so it needs a callee-saved register and the target's
      `addu $s0, $a1, $zero' parameter copy survives; with a `rows' local the
      quotient goes straight from $v1 to $s0 and that `move' is gone, which
      also pushes `sw $s0, 0x10($sp)' 14 words down the prologue.
   3. Worth 1 word / 6 aligned differences: the first loop passes `i | j' with
      `j = i = 0', not a bare `i'.  The chained assignment is what the listing
      shows -- `addu $s1, $zero, $zero' then `addu $s2, $s1, $zero', a COPY
      from i rather than a second zero -- and the `or $a1, $s1, $s2' is the
      missing word.  `j' is dead afterwards.
   4. Measured and FREE at 119/0, so NOT why this lands: `0x800157C0 + t * 19'
      against `t * 19 + 0x800157C0'.  Both operands are integers, so
      pointer_int_sum never runs and there is no PLUS(ptr, intop) to order.
      This NARROWS func_lo20_80027110's 1-row operand-order fact three
      listings up: that one has a real relocated symbol on one side, and the
      lever needs one. */
s32 func_lo20_8002714C(s32 a, s32 b, s32 c, s32 d)
{
    u8 *buf;
    s32 i;
    s32 j;
    s32 t;

    b /= 72;
    buf = (u8 *)func_8004B404(0x91);
    if (buf != NULL)
    {
        c -= b * 8;
        if (c >= 9)
        {
            c = 8;
        }
        if (b == 0)
        {
            j = i = 0;
            for (; i < 5; i++)
            {
                strncpy((char *)(buf + i * 0x12),
                        (char *)func_lo20_80027110(d, i | j), 0x12);
            }
            t = func_lo20_80026F54(a, d, 0);
            for (; i < c; i++)
            {
                strncpy((char *)(buf + i * 0x12),
                        (char *)(t * 19 + 0x800157C0), 0x12);
                t = func_lo20_80026FA8(a, d, t + 1);
            }
        }
        else
        {
            t = func_lo20_80026F54(a, d, b * 8 - 5);
            for (i = 0; i < c; i++)
            {
                strncpy((char *)(buf + i * 0x12),
                        (char *)(t * 19 + 0x800157C0), 0x12);
                t = func_lo20_80026FA8(a, d, t + 1);
            }
        }
    }
    return (s32)buf;
}

/* JOINED func_lo20_80027328 + func_lo20_80027368 -- 23 words, 0 differing.
   Head size:0x5C, 0x80027368 ignore:True. Suppressing that tail's listing also
   removed the labels D_80027374 and D_80027380, which ovl_dng_s56 references;
   they are in splat/dungeon.bin_extra_syms.txt now, because that range is a
   seven-word epilogue and those addresses are s56's own data in the shared RAM
   window. From docs/dng-parks/func_lo20_80026EC0.c. */
u8 *func_lo20_80027328(u8 *p, s32 q)
{
    func_8004B1A4(*(s32 *)(p + 0x8));
    *(s32 *)(p + 0x4) = func_lo20_80025080(*(s32 *)p);
    *(s32 *)(p + 0x8) = func_lo20_80026DE0_r(*(s32 *)p, q);
    return p;
}

/* ABSORBED into func_lo20_80027328 (head size:0x5C, this address ignore:True
   in splat/dungeon.bin_symbol_addrs.txt). The symbol no longer exists, and its
   two incidental data labels now live in extra_syms. */

/* 24 words, 0 differing.  First compile.
   LOAD-BEARING and worth 3 words / 24 aligned differences: the
   `*(s32 *)(p + 0x4) = n' store is written BEFORE the func_lo20_80027008
   call.  reorg sinks it into the `jal' delay slot, so its position in the
   listing is not its position in the source -- but written after the call it
   cannot reach the slot at all.  Third time this unit has priced that one
   (see func_lo20_800262EC). */
u8 *func_lo20_80027384(u8 *p, s32 b)
{
    s32 n;

    func_8004B1A4(*(s32 *)(p + 0x8));
    n = func_lo20_80026E30(*(s32 *)p);
    *(s32 *)(p + 0x4) = n;
    *(s32 *)(p + 0x8) = func_lo20_80027008(*(s32 *)p, b, n);
    return p;
}

/* 28 words, 0 differing.  First compile.  func_lo20_80027384's shape with
   a third parameter, func_lo20_80026E70 in place of func_lo20_80026E30 and a
   `+ 5' on its result; its store-before-the-call fact was priced there.
   func_lo20_8002714C takes four arguments and the third is that `+ 5'
   value, which is also what reaches p + 0x4. */
u8 *func_lo20_800273E4(u8 *p, s32 b, s32 c)
{
    s32 n;

    func_8004B1A4(*(s32 *)(p + 0x8));
    n = func_lo20_80026E70(*(s32 *)p, c) + 5;
    *(s32 *)(p + 0x4) = n;
    *(s32 *)(p + 0x8) = func_lo20_8002714C(*(s32 *)p, b, n, c);
    return p;
}

/* 21 words, 0 differing.  A three-way dispatcher.
   LOAD-BEARING and worth 3 aligned differences: the inner gate is written
   `if (*(s32 *)p != 0x13) func_lo20_80027384(...) else
   func_lo20_800273E4(...)', i.e. the 80027384 call is the THEN arm and the
   fall-through.  With the arms the other way round the target's
   `beq $v1, $v0' comes out `bne' and the two `addu' entry copies take each
   other's places. */
void func_lo20_80027454(u8 *p, s32 b, s32 c, s32 d)
{
    if (b == 0)
    {
        func_lo20_80027328(p, c);
    }
    else if (*(s32 *)p != 0x13)
    {
        func_lo20_80027384(p, c);
    }
    else
    {
        func_lo20_800273E4(p, c, d);
    }
}

/* 18 words, 0 differing.  First compile.  The "cancel" entry for the
   0x800274F0/0x800277A8 pair: install the hold handler at p - 0x10, republish
   p[0] from p[4], and run the two teardown calls.  The stale
   "Two functions under one symbol" note that used to sit here was from the
   bad carve -- this listing has one prologue and one `jr $ra'.

   D_lo20_80027E10 is the FIFTH part of func_lo20_80027BBC's merged symbol and
   keeps splat's data-label name; its own header predicted this landing would
   need that spelling ("parts 5 and 6 are referenced by the three
   still-stubbed func_lo20_800274A8 / ... listings, so their names are
   load-bearing for a later landing").  It is a real function there, so the
   reference is a plain `void D_lo20_80027E10(u8 *)' forward declaration and
   NOT the `extern u8 ...[]' spelling the other parts use.

   The frame agrees: one callee-saved ($s0) against one live parameter (`p')
   = no long-lived locals, and there are none.

   Measured and FREE at 18 words / 0 aligned differences: the `p - 0x10'
   handler store and `*(s32 *)p = *(s32 *)(p + 0x4)' in EITHER order.  The
   listing emits the handler store first and puts the p[0] store in the
   func_lo20_80025598 `jal' delay slot, which looks like this unit's
   store-before-the-call fact -- it is NOT, and the 0 is not a witness to what
   the author wrote.  Both stores are SImode at non-overlapping constant
   displacements off one base, so memrefs_conflict_p resolves them and sched
   is free to order them either way; reorg then takes whichever ends up last.
   Written in source order here.
*/
void func_lo20_800274A8(u8 *p)
{
    *(void (**)(u8 *))(p - 0x10) = D_lo20_80027E10;
    *(s32 *)p = *(s32 *)(p + 0x4);
    func_lo20_80025598(*(u8 **)(p + 0x44));
    func_lo20_80028620(p - 0x20);
}

/* 174 words, 0 differing.  The head of the chain the symbol table was fixed
   for this morning: a prologue at 0x800274F0 with its return at 0x800277A0,
   running through the former symbols 0x80027534 and 0x8002773C (now labels).
   174w + 158w = 332 = 17 + 130 + 46 + 139, exactly the four old symbols.

   func_lo20_80025A0C's per-frame tick at full size: the same `Unk80083160 *g'
   struct pointer, the same 0x20 cancel / 0x10 confirm / 0x40 open ladder on
   the +0x10 pressed word, and the same held-repeat counter, here at p + 0xC
   with FOUR directions (0x8000 -1, 0x2000 +1, 0x1000 -9, 0x4000 +9) over a
   72-cell page.  func_lo20_800277A8 below is its twin.

   The frame agrees and it is what found the one residue: two callee-saved
   ($s0, $s1) against one live parameter (`p') = ONE long-lived local, `d'.
   `g' takes the caller-saved $a1 and `n' the caller-saved $a1 again later;
   neither crosses a call.

   THE FACT, 2 words / 13 aligned differences (11 of them register-only):
   `if (d != 0)' must sit inside a FINAL `else' together with the
   `(g->unk_08 & 0xF000)' test, NOT as a sibling statement after the whole
   if/else-if chain.  Semantically identical -- `d' is 0 on every other arm --
   but as a sibling it is LIVE on all four arms, and $s0 is then no longer
   free in the 0x40 arm for the 0x38E38E39 division magic, so a third
   callee-saved register appears and the frame grows by its save/restore pair.
   Written in the final `else', flow sees no use of `d' reachable from the
   0x20/0x10/0x40 arms (each ends in a jump to the epilogue) and $s0 is
   reused for the magic, which is exactly what the listing's
   `lui $s0, (0x38E38E39 >> 16)' at 0x80027570 says.
   THE FRAME NAMED THE FAULT BEFORE A ROW WAS READ, for the fifth time in
   this unit -- 3 callee-saved against 1 parameter = 2 long-lived locals, and
   there was only ever one.

   LOAD-BEARING, measured on the twin (1 word / 33 aligned differences here,
   13 register-only): the page-change test is `(n - d) / 72 == n / 72' with
   the func_lo20_80026D0C arm FIRST.  func_lo20_800277A8 needs the OPPOSITE
   spelling of the same test; see its header for the mechanism and the figure
   in the other direction.

   `(n - d)' really is in the source and not a lost register: there is no
   reload of p + 0x8 and no spill, and `n - d' is the only way the listing's
   `subu $v0, $a1, $s0' at 0x80027720 arises.  The `*(s32 *)(p + 0x8) = n'
   store lands in the `bne' delay slot -- the store-before-a-CONDITIONAL-branch
   half of this unit's delay-slot fact, not measured alone here.
   func_lo20_80026D0C's second argument is spelled `*(s32 *)(p + 0x8)' and cse
   forwards the value just stored, the same as D_lo20_80027D7C_f.

   The range test is written as the DIFFERENCE, `lim - n > 0 && lim - n <= lim'
   rather than `0 <= n && n < lim': the listing computes `subu $v0, $v1, $a1'
   once and then compares the limit against that same difference
   (`slt $v0, $v1, $v0'), which only the difference spelling produces. */
void func_lo20_800274F0(u8 *p)
{
    Unk80083160 *g;
    s32 d;
    s32 n;

    g = &D_80083160;
    d = 0;
    if (g->unk_08 != 0)
    {
        if ((g->unk_10 & 0x20) != 0)
        {
            func_80053DA8(0x515);
            func_lo20_800274A8(p);
        }
        else if ((g->unk_10 & 0x10) != 0)
        {
            func_80053DA8(0x503);
            func_lo20_800274A8(p);
            func_lo20_800255AC(*(u8 **)(p + 0x44));
        }
        else if ((g->unk_10 & 0x40) != 0)
        {
            func_80053DA8(0x503);
            func_lo20_80027454(p + 0x38, *(s32 *)(p + 0x14),
                               *(s32 *)(p + 0x8) / 72 * 72,
                               *(s32 *)(p + 0x28));
            func_lo20_800265B8((u8 *)func_lo20_8002553C(*(u8 **)(p + 0x44)),
                               *(u8 **)(p + 0x40) +
                                   *(s32 *)(p + 0x8) % 72 * 2);
            if (*(s32 *)(p + 0x14) == 1 ||
                func_lo20_80026BFC(*(u8 **)(*(u8 **)(p + 0x48) + 0x28)) != 0)
            {
                func_lo20_800274A8(p);
                func_lo20_800255AC(*(u8 **)(p + 0x44));
            }
        }
        else
        {
            if ((g->unk_08 & 0xF000) != 0)
            {
                if ((g->unk_10 & 0xF000) != 0)
                {
                    *(s32 *)(p + 0xC) = 0;
                    if ((g->unk_10 & 0x8000) != 0)
                    {
                        d = -1;
                    }
                    else if ((g->unk_10 & 0x2000) != 0)
                    {
                        d = 1;
                    }
                    else if ((g->unk_10 & 0x1000) != 0)
                    {
                        d = -9;
                    }
                    else if ((g->unk_10 & 0x4000) != 0)
                    {
                        d = 9;
                    }
                }
                else if (*(s32 *)(p + 0xC) >= 9)
                {
                    *(s32 *)(p + 0xC) -= 1;
                    if ((g->unk_08 & 0x8000) != 0)
                    {
                        d = -1;
                    }
                    else if ((g->unk_08 & 0x2000) != 0)
                    {
                        d = 1;
                    }
                    else if ((g->unk_08 & 0x1000) != 0)
                    {
                        d = -9;
                    }
                    else if ((g->unk_08 & 0x4000) != 0)
                    {
                        d = 9;
                    }
                }
                else
                {
                    *(s32 *)(p + 0xC) += 1;
                }
            }
            if (d != 0)
            {
                func_80053DA8(0x502);
                n = *(s32 *)(p + 0x8) + d;
                if (*(s32 *)(p + 0x3C) - n > 0 &&
                    *(s32 *)(p + 0x3C) - n <= *(s32 *)(p + 0x3C))
                {
                    *(s32 *)(p + 0x8) = n;
                    if ((n - d) / 72 == n / 72)
                    {
                        func_lo20_80026D0C(*(u8 **)(p + 0x88),
                                           *(s32 *)(p + 0x8));
                    }
                    else
                    {
                        func_lo20_80026CD8(*(u8 **)(p + 0x88));
                        *(void (**)(u8 *))(p - 0x10) = D_lo20_80027E84;
                        *(s32 *)p = *(s32 *)(p + 0x4);
                    }
                }
            }
        }
    }
}

/* 158 words, 0 differing.  FIRST COMPILE off func_lo20_800274F0 above, whose
   twin this is: the entry was hidden inside the former 0x8002773C symbol and
   its return sat in the former 0x800277F4, both now labels.

   The same four-arm ladder with three differences, all of them in the
   listing: the +0x40 arm hands its buffer to func_lo20_8002661C (the `strcpy'
   sibling) instead of func_lo20_800265B8 and has no `p + 0x14 == 1' tail; the
   held bits are 0x5000 with only TWO directions (0x1000 -9, 0x4000 +9), i.e.
   this body moves whole rows of 9; and the range test divides --
   `*(s32 *)(p + 0x3C) - n / 9', which is the row index against a row count,
   where the 174-word twin compares cells directly.

   THE 0x20 ARM IS func_lo20_800274A8's FOUR STATEMENTS WRITTEN OUT, NOT A
   CALL TO IT, and the order of the two calls is REVERSED: 80028620 then
   80025598 here, 80025598 then 80028620 there.  That is what makes it a
   separate body rather than a `func_lo20_800274A8(p)' -- the 0x10 arm below
   DOES call it, in the same listing, which is what settles the reading.

   The frame agrees: two callee-saved ($s0, $s1) against one live parameter
   (`p') = one long-lived local, `d'; `g' and `n' are caller-saved.
   `if (d != 0)' sits inside the final `else' for the reason priced on
   func_lo20_800274F0 (there, 2 words / 13 rows).

   LOAD-BEARING, 1 word / 28 aligned differences (14 register-only): the
   page-change test must be `n / 72 != (n - d) / 72' with the
   func_lo20_80026CD8 arm FIRST -- the OPPOSITE of func_lo20_800274F0's
   `(n - d) / 72 == n / 72', which costs 2 words / 33 rows there if written
   this way.  Same mechanism, opposite answer, and the range test is why:
   here `n / 9' already needs `mult $a1, $a3' on n, and the page test's
   `n / 72' reuses that very `mfhi' (`sra 1' for /9 at 0x80027998,
   `sra 4' for /72 at 0x800279B8 off the same $v1).  Putting `n / 72' first
   keeps `mult n' first and the share intact; putting `(n - d) / 72' first
   emits `mult (n - d)' first and breaks it.  func_lo20_800274F0's range test
   has NO division, so there is no `mfhi' to share and the natural
   `(n - d)'-first order is what matches there.
   The mechanism is a reading of the listing; the two figures are measured. */
void func_lo20_800277A8(u8 *p)
{
    Unk80083160 *g;
    s32 d;
    s32 n;

    g = &D_80083160;
    d = 0;
    if (g->unk_08 != 0)
    {
        if ((g->unk_10 & 0x20) != 0)
        {
            func_80053DA8(0x515);
            *(void (**)(u8 *))(p - 0x10) = D_lo20_80027E10;
            *(s32 *)p = *(s32 *)(p + 0x4);
            func_lo20_80028620(p - 0x20);
            func_lo20_80025598(*(u8 **)(p + 0x44));
        }
        else if ((g->unk_10 & 0x10) != 0)
        {
            func_80053DA8(0x503);
            func_lo20_800274A8(p);
            func_lo20_800255AC(*(u8 **)(p + 0x44));
        }
        else if ((g->unk_10 & 0x40) != 0)
        {
            func_80053DA8(0x503);
            func_lo20_80027454(p + 0x38, *(s32 *)(p + 0x14),
                               *(s32 *)(p + 0x8) / 72 * 72,
                               *(s32 *)(p + 0x28));
            func_lo20_8002661C((u8 *)func_lo20_8002553C(*(u8 **)(p + 0x44)),
                               *(u8 **)(p + 0x40) +
                                   *(s32 *)(p + 0x8) % 72 * 2);
        }
        else
        {
            if ((g->unk_08 & 0x5000) != 0)
            {
                if ((g->unk_10 & 0x5000) != 0)
                {
                    *(s32 *)(p + 0xC) = 0;
                    if ((g->unk_10 & 0x1000) != 0)
                    {
                        d = -9;
                    }
                    else if ((g->unk_10 & 0x4000) != 0)
                    {
                        d = 9;
                    }
                }
                else if (*(s32 *)(p + 0xC) >= 9)
                {
                    *(s32 *)(p + 0xC) -= 1;
                    if ((g->unk_08 & 0x1000) != 0)
                    {
                        d = -9;
                    }
                    else if ((g->unk_08 & 0x4000) != 0)
                    {
                        d = 9;
                    }
                }
                else
                {
                    *(s32 *)(p + 0xC) += 1;
                }
            }
            if (d != 0)
            {
                func_80053DA8(0x502);
                n = *(s32 *)(p + 0x8) + d;
                if (*(s32 *)(p + 0x3C) - n / 9 > 0 &&
                    *(s32 *)(p + 0x3C) - n / 9 <= *(s32 *)(p + 0x3C))
                {
                    *(s32 *)(p + 0x8) = n;
                    if (n / 72 != (n - d) / 72)
                    {
                        func_lo20_80026CD8(*(u8 **)(p + 0x88));
                        *(void (**)(u8 *))(p - 0x10) = D_lo20_80027E84;
                        *(s32 *)p = *(s32 *)(p + 0x4);
                    }
                    else
                    {
                        func_lo20_80026D0C(*(u8 **)(p + 0x88),
                                           *(s32 *)(p + 0x8));
                    }
                }
            }
        }
    }
}

extern void (*D_80029514[])(void);
s32 func_8004CB2C(u8 *);
void func_lo20_80027A68(u8 *);
void func_lo20_80027A20(u8 *p);

void func_lo20_80027A20(u8 *p)
{
    if (*(s32 *)(p + 0x20) != 0)
    {
        D_80029514[*(s32 *)(p + 0x14)]();
    }
}

/* The bare forwarder, 8 words. Named func_lo20_* rather than the park's
   D_lo20_* because splat now has these as FUNCTION symbols: once the head is
   sized to 18 words splat starts a function here of its own accord, and
   func_lo20_80027BBC's listing reaches the next one by name. */
void func_lo20_80027A68(u8 *p)
{
    func_lo20_80027A20(p);
}

/* The guarded entry, 18 words. The stored pointer is this unit's own forwarder
   above -- a handler slot, which is why splat first classified both as data. */
void func_lo20_80027A88(u8 *p)
{
    if (func_8004CB2C(p + 0x2C) != 0)
    {
        *(void **)(p - 0x10) = func_lo20_80027A68;
        *(s32 *)p = 0;
    }
    func_lo20_80027A20(p);
}


/* 29 words, 0 differing.  First compile.  Copies the 8-byte D_lo20_80025034
   descriptor onto the stack, overwrites its +0x6 halfword with
   `v * 144 / d + 4' and hands it to func_800499E8, whose landed definition
   (csrc/unk_1C540.c, `u8 *func_800499E8(u8 *p, u8 *s, u8 *c)') reads s[0],
   s[2], s[4] and *(s16 *)(s + 6) -- so the +0x6 store is this body setting
   that field.  `v * 144' is the plain constant: the listing's
   `sll 3'/`addu'/`sll 4' is what cc1psx makes of it, and the `div' is a real
   variable divisor.
   Measured and FREE at 29/0: `u32 t[2]' instead of `u8 t[8]' for the stack
   copy.  THE ALIGNMENT-1 LEVER DOES NOT APPLY TO THE DESTINATION HERE --
   gcc's block move takes the MINIMUM of the two alignments and the SOURCE
   symbol D_lo20_80025034 is already alignment 1, so the `lwl'/`lwr' +
   `swl'/`swr' pairs come out either way.  Do not pay for the `u8' local in
   this shape; it only matters when both ends are 4-aligned. */
void func_lo20_80027AD0(u8 *p, s32 v, s32 d)
{
    u8 t[8];

    memcpy(t, D_lo20_80025034, 8);
    *(s16 *)(t + 0x6) = v * 144 / d + 4;
    func_800499E8(*(u8 **)(p + 0x4C) + 0x18, t, D_80080B54);
}

/* 10 words, 0 differing.  First compile.
   Measured and FREE at 10/0: `v * 144' against `(v * 9) << 4'.  The listing's
   `sll 3' / `addu' / `sll 4' is what cc1psx makes of the plain constant, so
   do not transcribe the decomposition.
   The `div' is a real variable divisor -- a literal one never reaches `div'
   (expand_divmod strength-reduces it four passes before cse). */
void func_lo20_80027B44(u8 *p, s32 v, s32 d)
{
    *(s16 *)(*(u8 **)(*(u8 **)(p + 0x4) + 0x4) + 0xA) = v * 144 / d;
}

/* 20 words, 0 differing, three compiles.  func_lo20_80027B44's store over
   eight slots of the p + 0x18 pointer array.  TWO facts:

   1. The row offset must be spelled `(i - 0xF) * 0x10 + 0x90', NOT
      `i * 16 - 0x60' -- 19 words / 16 aligned differences.  Both are
      16 * (i - 6), but fold does not distribute a constant multiply over
      `i - 0xF', so the giv reaching loop.c is `16i - 0xF0' with the +0x90 a
      separate PLUS.  loop.c then initialises the biv to -0x90 (= 16*6-0xF0)
      and emits the +0x90 as its own `addiu'; written `i * 16 - 0x60' the
      single constant folds into the giv's init, loop.c declines to reduce a
      one-insn giv at all, and the `i * 16' stays an in-loop `sll'.  The
      target's `addiu $a1, $zero, -0x90' plus `addiu $v0, $v0, 0x90' is the
      whole tell.
   2. The slot address must be written inline as `p + i * 4', not hoisted
      into a cursor local -- 6 aligned differences with a cursor, which puts
      its `addiu $a0, $a0, 0x18' at word 0 where the target has it at word 5,
      after the `v * 144' multiply and the row biv's init. */
void func_lo20_80027B6C(u8 *p, s32 v, s32 d)
{
    s32 i;

    for (i = 6; i < 0xE; i++)
    {
        *(s16 *)(*(u8 **)(*(u8 **)(p + i * 4) + 0x4) + 0xA) =
            v * 144 / d + (i - 0xF) * 0x10 + 0x90;
    }
}

/* SEVEN functions under one symbol -- a HANDLER TABLE, left merged. Two of its
   inner entries (0x80027D7C, 0x80027F34) are stored as handler pointers by
   landed bodies under their D_lo20_ names, so promoting the addresses would
   rename those symbols out from under working code. That is this unit's whole
   carve story: these merged symbols hold functions that are STORED rather than
   called, which is why spimdisasm never started a function at them. */
char *strncat(char *, char *, int);
extern u32 D_lo20_8002503C;
extern void (*D_8002951C[])(void);
extern void (*D_80029524[])(void);
extern void (*D_8002952C[])(void);
/* Same __asm__ device as D_lo20_800266B0_f: these two keep splat's label name
   on the object while the landed `extern u8 D_lo20_80027D7C[]' /
   `extern u8 D_lo20_80027F34[]' at the top of this file, and
   func_lo20_80028320 / func_lo20_800283B4 / func_lo20_80028210's stores of
   them, stay untouched. */
void D_lo20_80027D7C_f(u8 *p) __asm__("D_lo20_80027D7C");
void D_lo20_80027F34_f(u8 *p) __asm__("D_lo20_80027F34");

/* 250 words over SEVEN C definitions, 0 differing, measured with
   `PAIRVERIFY_SPLIT=1 pairverify.py <copy> func_lo20_80027BBC
   func_lo20_80027C94 func_lo20_80027D08 D_lo20_80027D7C D_lo20_80027E10
   D_lo20_80027E84 D_lo20_80027F34'.  Parts 2 and 3 carry no label of any
   kind in the listing -- not even an `alabel' -- so they take func_lo20_
   names; nothing in THIS unit references either address.  (There IS a
   `D_80027C94 = 0x80027C94' in dungeon.bin_undefined_syms_auto.txt, but its
   one user is csrc/ovl_dng_s62.c -- a different overlay loaded at the same
   RAM address, not a reference to this function.)  Parts 4..7 are
   `alabel's and keep those names (parts 5 and 6 are referenced by the three
   still-stubbed func_lo20_800274A8 / func_lo20_8002773C / func_lo20_800277F4
   listings, so their names are load-bearing for a later landing).

   THIS PART, 54 words: refresh the eight name labels in slots 6..0xD of the
   caller's slot table.  For each slot, if the slot's prim is at least 0x79
   high it builds the label -- the 4-byte D_lo20_8002503C prefix, then up to
   0x12 characters of the i'th 0x12-byte name out of `b' -- and hands it to
   func_8004DC14; below 0x79 it releases the existing one.  func_80069E48 is
   `strncat' (splat/common_syms.txt:214) and the prototype is copied verbatim
   from PSY-Q's strings.h:29, like `strncmp' at the top of this file.
   The frame agrees: four callee-saved against one live parameter (`b' in
   $s3) = three long-lived values, which are `i' and loop.c's two induction
   variables for `p + i * 4' and `(i - 6) * 0x12'.

   TWO LOCALS, each priced alone from the body at 0, and the direction of
   both is the opposite of this unit's usual "no cursor local" advice --
   these are not cursors, they are values that must outlive a store:

   1. `h', the prim height, must be read into a local BEFORE
      `t[0] = D_lo20_8002503C' -- 252 words / 230 rows with the test written
      inline.  `t' is a local array, so `t[0] =' is an IN_STRUCT MEM at a
      frame-pointer (STABLE) address while the node loads are plain derefs at
      varying addresses; sched.c's dependence test therefore pins the loads
      after the store and reorg can no longer put the `sw' in the
      `bnez's delay slot.  Writing the condition first lets the three loads
      schedule into each other's delay slots and leaves the `sw' as the last
      insn before the branch, which is where reorg takes it from.
      THE EMITTED ORDER IS NOT THE SOURCE ORDER: the listing shows the `sw'
      after the branch.
   2. `n', the node pointer, must be a local -- 254 words / 222 rows with
      `**(s32 **)(p + i * 4)' spelled out at each use, because the
      `t[0] =' store wipes cse's entry for the slot read (its address varies,
      so `invalidate_memory' drops it even though the store is a scalar
      write to the frame) and both arms then reload the slot AND the node.
      Each of the two arms pays 2 words.
      The slot IS re-read after the calls, by `**(u8 ***)(p + i * 4)' and
      `**(s32 **)(p + i * 4)', which is why `n' does not need a callee-saved
      register and gets $a1.
   Both locals together with the store written FIRST is 254 / 224, so the
   two facts are about ORDER as much as about the locals. */
void func_lo20_80027BBC(u8 *p, u8 *b)
{
    u32 t[8];
    s32 i;
    u8 *n;
    s32 h;

    for (i = 6; i < 0xE; i++)
    {
        n = *(u8 **)(p + i * 4);
        h = *(s16 *)(*(u8 **)(n + 0x4) + 0xA);
        t[0] = D_lo20_8002503C;
        if (h >= 0x79)
        {
            if (*(s32 *)n == 0)
            {
                strncat((char *)t, (char *)(b + (i - 6) * 0x12), 0x12);
                **(u8 ***)(p + i * 4) = func_8004DC14((u8 *)t, 1);
            }
        }
        else if (*(s32 *)n != 0)
        {
            func_8004E99C(*(s32 *)n);
            **(s32 **)(p + i * 4) = 0;
        }
    }
}

/* 29 words, the second part, and func_lo20_80027D08 below is its EXACT
   DUPLICATE -- 29 identical words at 0x80027C94 and 0x80027D08, two copies of
   the same function in the image.  Both rebuild the whole view from the
   record's own +0x0/+0x4 pair and re-dress the name labels, then poll the
   +0x2C input block.  Neither address is referenced from anywhere, so they
   are named func_lo20_* and the pair is kept as two definitions rather than
   one, because the bytes are there twice.
   First compile, both. */
void func_lo20_80027C94(u8 *p)
{
    func_lo20_80027B44(*(u8 **)(p + 0x88), *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027AD0(p, *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027B6C(*(u8 **)(p + 0x88), *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027BBC(*(u8 **)(p + 0x88), *(u8 **)(p + 0x40));
    func_8004CB2C(p + 0x2C);
}

/* 29 words, the third part: byte-for-byte func_lo20_80027C94 above.  See its
   comment. */
void func_lo20_80027D08(u8 *p)
{
    func_lo20_80027B44(*(u8 **)(p + 0x88), *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027AD0(p, *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027B6C(*(u8 **)(p + 0x88), *(s32 *)p, *(s32 *)(p + 0x4));
    func_lo20_80027BBC(*(u8 **)(p + 0x88), *(u8 **)(p + 0x40));
    func_8004CB2C(p + 0x2C);
}

/* 37 words, the fourth part: the scroll-in handler func_lo20_80028320 and
   func_lo20_800283B4 install at p - 0x10.  Runs the per-kind step out of the
   D_8002951C table -- the same array-of-pointers shape as D_80029514 in the
   landed func_lo20_80027A20 -- counts p[0] up against the p + 0x4 limit, and
   on arrival republishes the two sub-records and hands the slot back to
   func_lo20_80027A88.  First compile.
   `*(s32 *)p += 1' followed by `if (*(s32 *)p > *(s32 *)(p + 0x4))' matched
   as written and the alternatives were NOT measured, so this is not a priced
   fact.  Noted only as a reading: the listing loads p[0] and p + 0x4 next to
   each other ahead of the `sw', which the plain spelling produces because
   cse keeps the value it has just stored for p[0] and the p + 0x4 load
   schedules up beside it.  ASSUMPTION, not established. */
void D_lo20_80027D7C_f(u8 *p)
{
    D_8002951C[*(s32 *)(p + 0x14)]();
    *(s32 *)p += 1;
    if (*(s32 *)p > *(s32 *)(p + 0x4))
    {
        func_lo20_80026CF0(*(u8 **)(p + 0x88), *(s32 *)(p + 0x4C));
        func_lo20_80026D0C(*(u8 **)(p + 0x88), *(s32 *)(p + 0x8));
        *(void (**)(u8 *))(p - 0x10) = func_lo20_80027A88;
    }
    func_lo20_80027A20(p);
}

/* 29 words, the fifth part: the hold handler, installed by the three
   still-stubbed listings that reference this address.  Steps the D_80029524
   table entry for the record's kind and counts p[0] DOWN; at -1 it zeroes the
   counter and hands the slot back to func_lo20_80027A88.
   LOAD-BEARING, 2 rows: `*(s32 *)p = 0' must be written BEFORE the
   `p - 0x10' handler store.  Note this is the OPPOSITE order from the landed
   func_lo20_80027A88, which writes the handler first and matches.  Why they
   differ is NOT established -- the one visible difference is that here p[0]
   has just been decremented and stored, so a reason has to be looked for in
   the store's interaction with that, not in the pair of stores alone.  The same
   2 rows recur on D_lo20_80027F34 below, which is where the pair was
   measured (4 differing with both swapped, at the correct 250 words). */
void D_lo20_80027E10(u8 *p)
{
    D_80029524[*(s32 *)(p + 0x14)]();
    *(s32 *)p -= 1;
    if (*(s32 *)p < 0)
    {
        *(s32 *)p = 0;
        *(void (**)(u8 *))(p - 0x10) = func_lo20_80027A88;
    }
    func_lo20_80027A20(p);
}

/* 44 words, the sixth part: D_lo20_80027E10's twin for the kinds that also
   rebuild the page on expiry.  Steps the D_8002952C entry, counts p[0] down,
   and at -1 zeroes it and re-runs func_lo20_80027454 for the page the +0x8
   row belongs to -- `*(s32 *)(p + 0x8) / 72 * 72', the same 0x38E38E39 /
   `sra 4' magic pair as func_lo20_80026D0C's /72 -- then installs
   D_lo20_80027D7C.  First compile.
   The `*(s32 *)p = 0' store is written before the func_lo20_80027454 call
   and the listing emits it before the `jal' too (0x80027EE8), NOT in its
   delay slot -- the slot takes the `sll $a2, $a2, 3' of the page argument.
   So this is NOT an instance of the unit's store-before-the-call delay-slot
   fact; it matched first compile and the other order was not measured. */
void D_lo20_80027E84(u8 *p)
{
    D_8002952C[*(s32 *)(p + 0x14)]();
    *(s32 *)p -= 1;
    if (*(s32 *)p < 0)
    {
        *(s32 *)p = 0;
        func_lo20_80027454(p + 0x38, *(s32 *)(p + 0x14),
                           *(s32 *)(p + 0x8) / 72 * 72, *(s32 *)(p + 0x28));
        *(void (**)(u8 *))(p - 0x10) = D_lo20_80027D7C;
    }
    func_lo20_80027A20(p);
}

/* 28 words, the seventh part: the sweep handler func_lo20_80028210 installs
   at p - 0x10 under its D_lo20_80027F34 name.  Publishes the progress
   fraction `0x400 - (p[0] << 10) / p[4]' into the +0x80 prim's +0x2
   halfword, counts p[0] up past p + 0x4 and then hands the slot to
   func_lo20_80027A68.  First compile apart from the store order.
   This is the one body in the symbol with NO callee-saved register: its only
   call is the last statement, so `p' lives in $a1 across the divide and the
   frame is just `sw $ra'.
   `<< 10' IS CORRECT HERE, unlike D_lo20_800266B0 and D_lo20_80025BF4 above
   where it had to be `* 0x400': the destination is a `sh' in all three, but
   here a `div' and a subtraction sit between the load and the narrowing
   store, and force_to_mode does not propagate the 16-bit mask back through
   them -- the `lw $v1, 0x0($a1)' stays wide with the shift spelling.
   LOAD-BEARING, 2 rows: `*(s32 *)p = 0' before the handler store, as on
   D_lo20_80027E10. */
void D_lo20_80027F34_f(u8 *p)
{
    *(s16 *)(*(u8 **)(p + 0x80) + 0x2) =
        0x400 - (*(s32 *)p << 10) / *(s32 *)(p + 0x4);
    *(s32 *)p += 1;
    if (*(s32 *)p > *(s32 *)(p + 0x4))
    {
        *(s32 *)p = 0;
        *(void (**)(u8 *))(p - 0x10) = func_lo20_80027A68;
    }
    func_lo20_80027A20(p);
}

/* 10 words, 0 differing.  First compile.  func_lo20_80025D74's shape.
   Byte-identical to func_lo20_80027FCC after normalising the string symbol --
   dngtiny's one multi-member class in this unit -- and both were verified
   separately, which is the point: the tool normalises a per-copy symbol
   rename and the compiler does not. */
u32 func_lo20_80027FA4(s32 a)
{
    return func_800491F4(a, D_80029534, 0xF);
}

/* 10 words, 0 differing.  First compile.  func_lo20_80027FA4's twin with
   D_80029544 in place of D_80029534; verified separately, and relcand
   confirms each names its own string. */
u32 func_lo20_80027FCC(s32 a)
{
    return func_800491F4(a, D_80029544, 0xF);
}

/* 23 words, 0 differing.
   LOAD-BEARING, 1 aligned difference: the two -0x31 stores go through
   `*(s8 *)' -- see func_lo20_80025CD8.  The 0x63 pair needs no cast because
   it is positive.
   func_lo20_80028774 is called with ONE argument: it clobbers $a1 as a
   block-move temp, and the `addu $s0, $a1, $zero' in the `jal' delay slot is
   this function saving its own second parameter across the call, not an
   argument being passed.  NOT MEASURABLE either way -- $a1 already holds v
   at the call site, so a second argument would emit no instruction. */
u8 *func_lo20_80027FF4(u8 *p, s32 v)
{
    func_lo20_80028774(p);
    if (v == 1)
    {
        *(s8 *)(p + 0x2) = -0x31;
        *(s8 *)(p + 0xE) = -0x31;
        p[0xA] = 0x63;
        p[0x16] = 0x63;
    }
    return p;
}

void func_lo20_80028050(u8 *p, u8 *b, u8 *c, u8 *d)
{
    u32 *s1 = D_8002E5D8;
    u32 *s2 = D_8002E5E8;

    ((u32 *)c)[0] = s1[0];
    ((u32 *)c)[1] = s1[1];
    ((u32 *)c)[2] = s1[2];
    ((u32 *)c)[3] = s1[3];
    ((u32 *)d)[0] = s2[0];
    ((u32 *)d)[1] = s2[1];
    ((u32 *)d)[2] = s2[2];
    *(u8 **)(b + 0x4) = c;
    *(u8 **)(b + 0x8) = d;
    *(s32 *)b = 0;
    *(s16 *)(*(u8 **)(b + 0x4) + 0x8) = -0x58;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xA) = -0x40;
    *(s16 *)(*(u8 **)(b + 0x4) + 0xC) = 0x200;
    *(s16 *)(*(u8 **)(b + 0x8) + 0x2) = 0x400;
    *(s16 *)(*(u8 **)(b + 0x8) + 0x6) = -0x50;
    (*(u8 **)(b + 0x4))[0xF] = 4;
}

/* 69 words, 0 differing, FIRST COMPILE.  The second body the carve had split:
   func_lo20_80028208 was this body's two-word epilogue fragment, "landed" as
   `void f(void) { }' for the same reason as func_lo20_80025FF4 above.
   67w head + 2w tail = 69.  This is func_lo20_80025E3C's shape with a
   different payload set, slots 6-0xD in the loop and slot 0xE as the tail, so
   it is also the second witness for both of that body's load-bearing facts.

   LOAD-BEARING, each priced alone from this body at 0 (aligned-difference
   counts INCLUDE register-only rows):

   1. The `**(u8 ***)(b + 0x14) = *(u8 **)(p + 0x4C) + 0x18' store must be
      written BEFORE the func_lo20_80027AD0 call -- after it the body is
      69 words / 22 aligned differences, 15 of them register-only: reorg sinks
      that store's `sw' into the `jal' delay slot, and when it cannot the
      three words move below the call and every register in the loop rotates.
      The listing shows the `sw' IN the delay slot, so the emitted order is
      not the source's.  Worth 7 rows in the same shape on
      func_lo20_80025E3C.
   2. `0x58' must be written inline at BOTH of its sites -- the b + 0x10 prim
      and the loop body.  Hoisted into one `s32 x = 0x58' the body is
      68 words / 5 aligned differences: ONE WORD SHORT, because the single
      pseudo takes a callee-saved register and the loop's own materialisation
      disappears.  The target really does materialise 0x58 twice, since
      loop.c hoists the in-loop constant into the preheader, which is a
      different cse basic block (cse.c:8086 ends one only at a CODE_LABEL) so
      cse never unifies it with the earlier one.  This is the measured LIMIT
      on func_lo20_80025E3C's free `-0x14' hoist, where all three sites are
      outside the loop.
   3. The slot address inline as `b + i * 4' rather than a cursor local --
      69 words / 2 aligned differences with the cursor, whose
      `addiu $v1, $s1, 0x18' lands at word 35 where the target has it at 38.
      Same direction as func_lo20_80025E3C's 13 rows and
      func_lo20_80027B6C's 6; the direction carries between bodies, the price
      does not.

   Measured and FREE, byte-identical from a standalone `tools/cdkgcc -S':
   the row expression `i * 0x10 + 0x30' against `(i - 0xF) * 0x10 + 0x120'.
   See func_lo20_80025E3C's comment for why func_lo20_80027B6C's fact 1 does
   not reach either of these two loops.

   `ovlverify --raw' is 8 differing, every one an unresolved relocation in the
   standalone compile (three data symbols, two calls); relcand ok. */
void func_lo20_800280FC(u8 *p, s32 b)
{
    s32 i;

    **(u8 ***)b = D_80078AB4;
    **(u8 ***)(b + 0x4) = D_80078AD8;
    func_8004CBFC((u32 *)(p + 0x2C), D_80079324, *(u32 **)(b + 0x8));
    **(s32 **)(b + 0xC) = 0;
    **(s32 **)(b + 0x10) = 0;
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x10) + 0x4) + 0x8) = 0x58;
    **(u8 ***)(b + 0x14) = *(u8 **)(p + 0x4C) + 0x18;
    func_lo20_80027AD0(p, 0, 1);
    for (i = 6; i < 0xE; i++)
    {
        **(s32 **)(b + i * 4) = 0;
        *(s16 *)(*(u8 **)(*(u8 **)(b + i * 4) + 0x4) + 0x8) = 0x58;
        *(s16 *)(*(u8 **)(*(u8 **)(b + i * 4) + 0x4) + 0xA) = i * 0x10 + 0x30;
    }
    *(s16 *)(*(u8 **)(*(u8 **)(b + 0x38) + 0x4) + 0x8) = 0x4C;
    **(s32 **)(b + 0x38) = 0;
}

/* func_lo20_80028208 WAS NEVER A FUNCTION EITHER -- the same two-word epilogue
   fragment shape as func_lo20_80025FF4 above, and the second of the two fake
   landings. It is the tail of func_lo20_800280FC, now absorbed into it (head
   size:0x114, this address ignore:True), so the symbol no longer exists. */

/* 11 words, 0 differing, two compiles.
   LOAD-BEARING and worth 3 aligned differences: the `p + 0x48' store must be
   written BEFORE the `p + 0x4' store.  With `= 4' second the `addiu $v0, 4'
   that feeds it is scheduled to the top of the body and the first three words
   come out transposed.  Measured FREE on top of that: the order of the
   `p + 0x4' and `p + 0x18' stores (0 either way).
   The handler stored at `p - 0x10' is D_lo20_80027F34, an alabel inside
   func_lo20_80027BBC's listing; relcand confirms the symbol. */
void func_lo20_80028210(u8 *p, u8 *q, s32 c)
{
    *(u8 **)(p + 0x44) = q;
    *(u8 **)(p + 0x48) = q + 0x20;
    *(s32 *)(p + 0x4) = 4;
    *(s32 *)(p + 0x18) = c;
    *(s32 *)p = 0;
    *(u8 **)(p - 0x10) = D_lo20_80027F34;
}

/* 18 words, 0 differing.  First compile.  func_lo20_80026084's shape with
   three parameters rather than four -- func_lo20_80028210, which it lands
   above, reads exactly $a0/$a1/$a2, and the call site in
   func_lo20_8002845C sets three.  That is how the arity was settled; the
   forwarding costs no instruction. */
void func_lo20_8002823C(u8 *p, u8 *q, s32 c)
{
    func_lo20_80028210(p, q, c);
    func_lo20_80028050(p, p + 0x78, p + 0x50, p + 0x60);
    func_lo20_800280FC(p, *(s32 *)(p + 0x88));
}

/* 39 words, 0 differing.  First compile off func_lo20_800260CC, which lands
   just above: the identical body with p + 0x8C/0x88/0x4C/0x6C in place of
   p + 0x58/0x54/0x74/0x38 and 8/8/0xF for 6/6/0xD.  Its three-argument
   func_80049004 fact (1 word / 32 rows) and its `r = 1'-last fact (3 rows)
   were priced there. */
s32 func_lo20_80028284(u8 *p, s32 n)
{
    s32 r;
    u8 *q;

    r = 0;
    q = p + 0x8C;
    *(u8 **)(p + 0x88) = func_80049004((u8 **)q, n, 8);
    if (*(u8 **)(p + 0x88) != NULL)
    {
        *(s32 *)(p + 0x4C) = func_80048FBC(q, 8);
        if (*(s32 *)(p + 0x4C) != 0)
        {
            u32 *s2 = D_8002E5E8;

            *(u32 *)(p + 0x6C) = s2[0];
            *(u32 *)(p + 0x70) = s2[1];
            *(u32 *)(p + 0x74) = s2[2];
            func_800491CC(*(u32 ***)(p + 0x88), (u32)(p + 0x6C), 0xF);
            r = 1;
        }
    }
    return r;
}

/* 37 words, 0 differing.  First compile.  The 0x8002845C object's "enter
   state 0" entry: reset the +0x20 record's counters, clear the +0x80 prim's
   +0x02 halfword, publish the caller's value at +0x38 and run the four
   rebuild calls, then install the handler at p + 0x10.
   D_lo20_80027D7C is an alabel inside func_lo20_80027BBC's listing, the same
   device as D_lo20_80027F34 (func_lo20_80028210's comment).

   LOAD-BEARING: `*(s32 *)(q + 0x8) = 0' is written BEFORE the
   func_lo20_80027454 call -- reorg sinks it into the `jal' delay slot, and
   after the call it cannot reach the slot at all.  Fourth body in this unit
   on that one (func_lo20_800262EC prices it at 9 rows).
   NOT MEASURABLE (not free -- the tools cannot see the difference): whether
   func_lo20_80027454's first argument is spelled `p + 0x58' or `q + 0x38',
   and whether func_lo20_80028648's is `p' or `q - 0x20'.  Both are the same
   tree after fold and both read 37/0; `p'-relative is kept because the
   listing computes them off $s1, which holds the parameter.
   The `*(s32 *)(q + 0x14)' read passed to both callees is a real reload
   each time: the `sh' through the +0x80 prim and then the calls invalidate
   cse's entry, which is why the body reads it three times and the listing
   loads it three times. */
void func_lo20_80028320(u8 *p, s32 b)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x14) = 0;
    *(s16 *)(*(u8 **)(q + 0x80) + 0x2) = 0;
    *(s32 *)(q + 0x38) = b;
    *(s32 *)(q + 0x8) = 0;
    func_lo20_80027454(p + 0x58, *(s32 *)(q + 0x14), 0, *(s32 *)(q + 0x28));
    func_lo20_80027FF4(*(u8 **)(q + 0x4C), *(s32 *)(q + 0x14));
    *(s32 *)(q + 0x84) = func_lo20_80027FA4(*(s32 *)(q + 0x88));
    func_lo20_80028534(*(u8 **)(q + 0x88));
    func_lo20_80028648(p);
    *(u8 **)(q - 0x10) = D_lo20_80027D7C;
}

/* 42 words, 0 differing.  First compile.  func_lo20_80028320's "enter state
   1" twin: one parameter instead of two, `= 1' at +0x14 rather than 0, and
   two extra stores feeding func_lo20_80027454's fourth argument.  Its
   store-before-the-call fact was priced there.

   TWO facts of its own:
   1. func_lo20_80027454's fourth argument must be READ BACK from q + 0x28,
      not re-derived from `*(u8 **)(q + 0x48) + 0x1C' -- 43 words / 29
      aligned differences re-derived.  cse forwards the store it has just
      made, which is the target's `addu $a3, $v1, $zero' sharing the
      register with the `sw $v1, 0x28($s0)' beside it.
   2. The q + 0x28 store must come BEFORE the q + 0x38 store: swapped, the
      body is 41 words / 31 rows, because the forwarded value no longer
      reaches the argument copy. */
void func_lo20_800283B4(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x14) = 1;
    *(s16 *)(*(u8 **)(q + 0x80) + 0x2) = 0;
    *(s32 *)(q + 0x8) = 0;
    *(s32 *)(q + 0x28) = *(s32 *)(*(u8 **)(q + 0x48) + 0x1C);
    *(s32 *)(q + 0x38) = *(s32 *)(q + 0x18);
    func_lo20_80027454(p + 0x58, *(s32 *)(q + 0x14), 0, *(s32 *)(q + 0x28));
    func_lo20_80027FF4(*(u8 **)(q + 0x4C), *(s32 *)(q + 0x14));
    *(s32 *)(q + 0x84) = func_lo20_80027FA4(*(s32 *)(q + 0x88));
    func_lo20_80028534(*(u8 **)(q + 0x88));
    func_lo20_80028648(p);
    *(u8 **)(q - 0x10) = D_lo20_80027D7C;
}

/* 54 words, 0 differing.  FIRST COMPILE, off func_lo20_80026168 above: the
   identical body with 0x98/0x84/0x88/0xAC in place of 0x64/0x50/0x54/0x78,
   0xF for 0xD, and TWO parameters rather than three.  Read that function's
   header for the twin (town.bin's func_800B4F60) and for the one priced fact.

   Arity: the landed func_lo20_8002823C just above already settled it -- its
   header records that it reads exactly $a0/$a1/$a2 and that "the call site in
   func_lo20_8002845C sets three", the third being this function's own `c'
   forwarded.  So (u8 *q, s32 c), and its own types come from that callee's
   landed signature rather than from a guess here.

   Measured and FREE at 54/0, so NONE of these is why this lands:
     - `((u16 *)o)[0xF] |= 0x8000' (array ref) for the 0x1E read-modify-write;
     - `*(u16 *)((u8 *)o + 0x1E) |= 0x8000' (plain cast) for the same;
     - D_800814A0 updated BEFORE the 0x1E halfword instead of after.
   All three are three-way free here.  func_lo20_80026294 in this unit prices
   the first at 14 aligned differences and the ordering at 4; see
   func_lo20_80026168's header for why neither bites on this shape. */
UnkNode *func_lo20_8002845C(u8 *q, s32 c)
{
    UnkNode *o;
    u8 *v;

    o = func_8003FC64(0);
    if (o != 0)
    {
        v = (u8 *)o + 0x20;
        if (func_lo20_80028284(v, 0xF) != 0)
        {
            o->unk_0C = (u32)((u8 *)o + 0x98);
            *(u32 *)(v + 0x84) = func_lo20_80027FCC(*(s32 *)(v + 0x88));
            func_lo20_8002823C(v, q, c);
            func_8004491C(o, (u32)D_8004CAA0);
            func_lo20_80028620((u8 *)o);
        }
        else
        {
            func_8004B248((u32 *)((u8 *)o + 0xAC));
            o->unk_1E |= 0x8000;
            D_800814A0 |= 0x8000;
            o = 0;
        }
    }
    return o;
}

/* 31 words, 0 differing.  func_lo20_80026250's release-and-clear over the
   eight pointer slots at p + 0x18..p + 0x34, then slot 0xE (p + 0x38) once
   more WITHOUT the zero store.  The re-read of the slot after the call is
   not a source repetition to avoid -- the call invalidates cse's entry (see
   func_lo20_80026250).

   THE FACT, worth 4 aligned differences: the counter and the cursor must be
   initialised in ONE `for' initialiser with a comma, counter FIRST --
   `for (i = 6, q = p + 0x18; ...)'.  Written as a separate `q = p + 0x18;'
   statement before the loop, the two prologue saves and their two
   initialising `addiu's come out in the opposite order ($s0 before $s1).
   A cursor is right here and NOT the inline `p + i * 4' that
   func_lo20_80027B6C needs: this listing has both a `addiu $s0, $s0, 4' and
   a separate `addiu $s1, $s1, 1', i.e. two inductions. */
void func_lo20_80028534(u8 *p)
{
    s32 i;
    u8 *q;

    for (i = 6, q = p + 0x18; i < 0xE; i++)
    {
        func_8004E99C(**(s32 **)q);
        **(s32 **)q = 0;
        q += 4;
    }
    func_8004E99C(**(s32 **)(p + 0x38));
}

/* 28 words, 0 differing.  func_lo20_80026B94's teardown with three callees;
   the array-ref fact on p + 0x1E reproduces at 1 word / 15 aligned
   differences (see func_lo20_80026294).  Note the func_8004B248 argument is
   `p + 0xAC' off the PARAMETER, not `q + 0x8C' off the +0x20 local -- that
   is what the listing's `addiu $a0, $s1, 0xAC' says. */
void func_lo20_800285B0(u8 *p)
{
    u8 *q;

    if (p != NULL)
    {
        q = p + 0x20;
        func_lo20_80028534(*(u8 **)(q + 0x88));
        func_8004B1A4(*(s32 *)(q + 0x40));
        func_8004B248((u32 *)(p + 0xAC));
        ((u16 *)p)[0xF] |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* 10 words, 0 differing.  First compile.  func_lo20_800262EC's shape; its two
   facts were priced there. */
void func_lo20_80028620(u8 *p)
{
    u8 *q;

    q = p + 0x20;
    *(s32 *)(q + 0x20) = 0;
    func_lo20_80026CD8(*(u8 **)(q + 0x88));
}

/* TWO FUNCTIONS UNDER THIS ONE SYMBOL, 75 words together, 0 differing,
   measured with
   `PAIRVERIFY_SPLIT=1 pairverify.py <copy> func_lo20_80028648
   func_lo20_80028654'.
   The symbol table is still wrong HERE and this is the one place in my batch
   where it is: the listing carries a `jr $ra' at its SECOND word (0x8002864C,
   delay slot 0x80028650) and a fresh frameless entry at 0x80028654 that
   nothing branches to.  Plain `ovlverify' takes the candidate's extent from
   the head symbol, so it reports "target 75 words, candidate 3 words,
   72 differing" however right both bodies are -- and `relcand' and
   `aligndiff' have the same head-extent limit, which is why the second half's
   relocations were audited with `objdump -r' instead (six R_MIPS_HI16/LO16
   against D_8002954C/D_80029548 at +0x10/+0x14/+0x54 and +0x90/+0x9c/+0xe0,
   matching the listing exactly).

   0x80028654 is in NO symbol file -- not dungeon.bin_symbol_addrs.txt, not
   dungeon.bin_undefined_syms_auto.txt -- and nothing in the tree references
   it, so the second half takes a plain func_lo20_ name and no name here is
   load-bearing.  A SPLIT of this symbol would be the clean fix and is left
   for whoever owns the yaml.

   THIS PART, 3 words: the "enter" flag for the 0x8002845C object, called by
   the landed func_lo20_80028320 and func_lo20_800283B4 with the OBJECT BASE
   (p + 0x40 is their `q + 0x20').  First compile.  Frameless: the whole body
   is `addiu $v0, $zero, 0x1' plus the `sw' that reorg puts in the `jr $ra'
   delay slot. */
void func_lo20_80028648(u8 *p)
{
    *(s32 *)(p + 0x40) = 1;
}

/* 72 words, the second function under func_lo20_80028648's symbol -- see its
   header for how this is measured and why the name is free.  Fills four
   0xC-byte records at p, p + 0xC, p + 0x18 and p + 0x24 from the 8-byte
   source `s': the +0x1 code byte 0x48 in all four, the +0x4 word from
   D_8002954C for the first two and D_80029548 for the last two, s[0]/s[2]
   into +0x2/+0x3, s[4]/s[6] into +0xA/+0xB with a +1 on records 1 and 3, and
   +0x0 = 3 on records 2 and 3.  Frameless leaf, no callee-saved register, so
   the frame rule says nothing here.

   TWO facts, each priced alone from a body at 0 on a throwaway copy:

   1. IT RETURNS p, 1 word / 74 words against 75 spelled `void'.  SECOND BODY
      for func_lo20_80028774's fact ("The return value pins p into $v0 before
      the move starts, which is the target's opening `addu $v0, $a0, $zero'"),
      and here that opening copy is the whole price.  `p' is the BUMPED
      pointer, so the value returned is the original p + 0x24, the address of
      the LAST record -- odd, but it is what the listing says and no caller
      exists to contradict it.  A separate local cursor (`u8 *q = p;', void
      return) is NOT the same thing: it reaches the right 75 words but 71
      differ, because the copy it produces does not force $v0.

   2. THE GLOBAL MUST BE READ BEFORE THE BYTE STORES in each record:
      `*(u32 *)(p + 0x4) = D_...;' FIRST, then `p[1] = 0x48;' -- 79 words
      against 75 with the byte store written first, four extra `nop's, one per
      record.  A QImode store through a varying `(plus (reg) (const_int))'
      address is classified `all' by cse.c (the mode test at :7620 is exactly
      QImode), so sched's dependence test will not hoist a constant-address
      `lw' above it and the load-delay slot has nothing to fill it; the
      0x48 constant fills it when the `lw' comes first.  THIS IS THE SAME
      cse.c SITE func_lo20_80025A0C's header cites for the opposite outcome
      there -- the mechanism is one lever with two faces, and the mode of the
      intervening store is what picks the face.
      The byte stores at +0x1/+0x2/+0x3/+0xA/+0xB and the word store at +0x4
      are all at resolvable non-overlapping displacements off one base, so
      their order among THEMSELVES is a scheduling outcome, not source order:
      the listing emits `sb +0x1' before `sw +0x4' even though the source
      writes +0x4 first. */
u8 *func_lo20_80028654(u8 *p, u8 *s)
{
    *(u32 *)(p + 0x4) = D_8002954C;
    p[1] = 0x48;
    p[2] = s[0];
    p[3] = s[2];
    p[0xA] = s[4];
    p[0xB] = s[6];
    p += 0xC;
    *(u32 *)(p + 0x4) = D_8002954C;
    p[1] = 0x48;
    p[2] = s[0];
    p[3] = s[2];
    p[0xA] = s[4] + 1;
    p[0xB] = s[6] + 1;
    p += 0xC;
    *(u32 *)(p + 0x4) = D_80029548;
    p[1] = 0x48;
    p[2] = s[0];
    p[3] = s[2];
    p[0xA] = s[4];
    p[0xB] = s[6];
    p[0] = 3;
    p += 0xC;
    *(u32 *)(p + 0x4) = D_80029548;
    p[1] = 0x48;
    p[2] = s[0];
    p[3] = s[2];
    p[0xA] = s[4] + 1;
    p[0xB] = s[6] + 1;
    p[0] = 3;
    return p;
}

/* 30 words, 0 differing, three compiles.  Copies the 0x18-byte D_80029550
   record onto p.  TWO facts, both measured here:

   1. It must be TWO 12-byte copies, not one 0x18-byte copy -- 29 words / 15
      aligned differences as a single `memcpy(p, D_80029550, 0x18)'.  One
      copy gives gcc's block mover a single expansion, so it emits six
      unaligned word pairs off ONE source base with displacements 0..0x17.
      The target materialises the source address TWICE off one shared `lui'
      (`addiu $a3, $v1, %lo' then `addiu $v1, $v1, %lo', with the second
      group's displacements 0xC..0x17 folded into the MEM), which is two
      separate expansions of `+ 0xC' apart.
   2. It RETURNS p -- 29 words / 30 differing as `void'.  The return value
      pins p into $v0 before the move starts, which is the target's opening
      `addu $v0, $a0, $zero' and the reason $a0 is free to be the move's
      first temp.  Spelled `void', regmove folds the copy away, p stays in
      $a0 and the temps rotate to $v1/$a1/$a2.
      Its only caller here, func_lo20_80027FF4, drops the result. */
u8 *func_lo20_80028774(u8 *p)
{
    memcpy(p, D_80029550, 0xC);
    memcpy(p + 0xC, D_80029550 + 0xC, 0xC);
    return p;
}
