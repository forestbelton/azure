#include "common.h"

s32 rand(void);

/* Called at line 485 with nothing in scope -- the structural gap declcheck
   exists for, since an undeclared callee measures as FREE. Defined
   `void func_8004AB7C(void)' at csrc/unk_1C540.c:1460; unambiguous, so taken
   from the definition rather than guessed. */
void func_8004AB7C(void);
/* Also implicit here. NOT in include/structs.h, because the tree holds two
   incompatible declarations of bzero and the one that cannot move is in a
   COMPLETE block -- see the note beside strncpy in structs.h. This is
   ovl_town.c:2349's spelling, which is the one the tree actually builds with;
   psyq/include/memory.h:33 disagrees with it. */
void bzero(void *, s32);
extern u8 D_80080AA0;
extern u8 D_800E3D20;
extern u8 D_800E03EC[];
void func_lo16_80018A70(void);
void func_80099188(s32);
void func_lo16_800161D8(void);
extern Unk80083178 D_80083178;
extern u16 D_80013714;
s32 func_80064584(s32);
s32 func_800644B8(s32);
void func_lo16_800172A0(u8 *p, s32 n);

void func_800C7B38(u8 *);
extern u8 D_80077E00[];
extern u8 D_80077DE8[];
extern u32 D_8001F5B4[];
extern u16 D_8001F6F8[];

/* Same function as `func_800A07D0' above; func_lo16_8001C5E4 uses the result
   as a u32 (`(a >> 10) & 3'), and the declared return type decides whether
   the caller emits the mask. An alias rather than a changed prototype, so no
   landed caller moves. */
u32 func_800A07D0_u(s16, s16, s16, s16) __asm__("func_800A07D0");

extern u8 D_800DCF5A;
extern s32 D_8008346C;
extern s8 D_80012D52;
extern s8 D_800E3DA0[];
extern u8 D_800E3DB0[];
extern s16 D_80083350;
extern u8 D_8001F660[];
extern u8 D_8001F6A0;
extern u8 D_8001F6A4[];
extern u8 D_8001F6E8[];
extern s16 D_8001F668;
extern u8 D_8001F6A8[];
typedef struct UnkDungeonSlot
{
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkDungeonSlot;
extern UnkDungeonSlot D_800E3548_s[] __asm__("D_800E3548");
extern s32 D_800E3548_w[] __asm__("D_800E3548");
extern s32 D_800E3648_w[] __asm__("D_800E3648");
typedef struct UnkDungeonSpotA
{
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    u16 unk_04;
    u8 pad_06[0x1];
    u8 unk_07;
    u32 unk_08;
} UnkDungeonSpotA;
extern UnkDungeonSpotA D_800E36C8[];
typedef struct UnkDungeonCell
{
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
} UnkDungeonCell;
extern UnkDungeonCell D_800EA000_s[] __asm__("D_800EA000");
typedef struct UnkDngLo16Grid
{
    UnkDungeonCell *unk_00;
    u8 pad_04[0x10];
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    s16 unk_1C;
    s16 unk_1E;
} UnkDngLo16Grid;
typedef struct UnkDngLo16Rec8
{
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
} UnkDngLo16Rec8;
extern UnkDngLo16Rec8 D_80083CE8_s[4] __asm__("D_80083CE8");
typedef struct UnkDngRoom2970
{
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    u16 unk_0C;
    s16 unk_0E;
    void *unk_10;
} UnkDngRoom2970;
extern UnkDngRoom2970 D_800E2970_s[] __asm__("D_800E2970");
typedef struct UnkDngMark2C40
{
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
} UnkDngMark2C40;
extern UnkDngMark2C40 D_800E2C40_s[][0x10] __asm__("D_800E2C40");
typedef struct UnkDungeonMark
{
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} UnkDungeonMark;
extern UnkDungeonMark D_800E3CD8[];
s32 func_80033BC0();
s16 func_800A6928(u8, u8);
void func_8009A21C(s32, s32, s32);
void func_lo16_80016BF0(s16 x, s16 y, s16 w, s16 h);
void func_lo16_80017480(s16 x, s16 y, s16 w, s16 h, u16 mask);
s16 func_lo16_80017BEC(s16);
void func_lo16_8001D4AC(s16 *p, s16 x);
void func_lo16_8001D5D8(s16 *, s16);

extern s16 D_8008146E;
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern u8 D_80044BB0[];
UnkNode *func_8003FC64(s32);
s32 func_8004491C(UnkNode *, u32);
void func_800A5AF0(void);
s16 func_80053DA8(u16);
void func_800542BC(void);
void func_8003F320(void);
void func_8003F5E0(u32);
s16 func_8005405C(s16);
s32 func_800A6DA4(u32, u32);
extern u8 *D_80083478;
s16 func_8009A540(s32, s32, s32, s16);
s16 func_8009A350(s16, s16, s32, u16 *);
s32 func_800BCB04(s32, s32, s16);
void func_8003F6D4(s32, s32, s32 *, s32);
extern u8 D_8014A000[];
extern u8 D_800DDC9C[];
extern u8 D_lo16_8001F584;
s32 func_lo16_8001E660(u8 *a, u8 *b, s32 c, s32 d);
u16 func_800A6D30();

extern s32 D_8001F670;
void func_lo16_8001CFB8(s16 *p, s16 b);
void func_lo16_8001D0F4(s16 *p, s16 b);
extern u16 D_80083460h[] __asm__("D_80083460");
extern s16 D_80081468h[] __asm__("D_80081468");
extern s32 D_800E3D70_w[] __asm__("D_800E3D70");
extern u16 D_800DCE68;
extern u8 D_800E3E40;
extern u32 D_800E296C;
extern s16 D_800E3CCC;
extern s16 D_800E3CCE;
extern u8 D_800DCF4F;
extern u8 *D_80080A90;
extern u8 D_800DCF58;
extern u8 D_800DCF5B;
extern u8 D_80082E6B;
extern u32 D_80012D60;
extern s8 D_800DCF4E;
extern u32 D_80080A80;
extern Unk41284 D_80080AE0;
extern Unk41284 D_80080AE8;
extern Unk41284 D_80080E18;
extern Unk41284 D_80080E20;
extern Unk41284 D_80080EE8;
extern Unk41284 D_80080E30;
u32 func_80048D00(void);
extern u8 D_8001F6F0;
extern u8 *D_800E3D7C;
s16 func_800A697C(u8, u8);
s32 func_lo16_8001EAA4(u8 *, u8 *);
extern s32 D_8001022C;
extern s32 D_80082EB8;
extern s16 D_8008347E;
extern s32 D_800E3D1C;
extern u8 D_800E3CD0;
void func_8004A918(void);
void func_800A9024(s32);
void func_80040AA0(s32);
void func_8009FAC4(void);
void func_lo16_80016EC0(void);
void func_lo16_80017018(void);
void func_lo16_80017068(void);
s16 func_800A4E2C(u8 *, u8 *);
void func_lo16_8001E108(s32 x, s32 y, UnkDungeonCell *c, s32 base, s32 k);
typedef struct UnkDungeonSpotB
{
    u8 pad_00[0x6];
    u8 unk_06;
    u8 unk_07;
    s32 unk_08;
    void *unk_0C;
    s16 unk_10;
    s16 unk_12;
    u16 unk_14;
    u8 pad_16[0x2];
} UnkDungeonSpotB;
extern UnkDungeonSpotB D_800E39C8[];
extern UnkDungeonSlot D_800E3648_s[] __asm__("D_800E3648");

void func_80044698(void);
s32 func_8004450C(s16);
s32 func_lo16_80019894(s16 i);
void func_80041E28(s32 *, s32 *);
extern s32 D_800E3D6C;
s32 func_800422A8(s32, s32, s32, s32);
extern s32 D_800E3DF0w[] __asm__("D_800E3DF0");
s16 func_800A71F4(void);
s16 func_800BCA68(u16, u16);
u32 func_800A7A38(u8 *);
void func_lo16_8001E824(u8 *);
void func_lo16_8001EC54(void);
extern u8 D_801C9E40[];
extern u8 D_801DA714_b[] __asm__("D_801DA714");
extern u8 D_800DDC7C[];
void func_80064624(s32, s32);
typedef struct UnkDngLo16Save4
{
    u8 unk_00[0x4];
} UnkDngLo16Save4;

/* 87 words, 0 differing.  LANDED out of agent h172's park by agent h181.
   THE WHOLE FIGHT WAS ONE MECHANISM: cse unifies two identical constants only
   within ONE MACHINE MODE, so the way to make gcc re-materialise a constant it
   already has in a register is to give the second group of stores an `s32'
   TEMP while the first group keeps the bare constant.  The target fills the
   light matrix with SIX halfword stores of two values and FOUR
   materialisations; every spelling that stores the bare constants six times
   gets TWO, and the body is two words short at 85 / 5 aligned rows.  Written
   ASCENDING with the mode boundary after 0x3C -- the first three stores bare,
   then `t1 = 0x800; t2 = -0x800;' and the last three through the temps -- it is
   87 / 0.  Measured: the same temps with the stores in the order the listing
   EMITS (0x38, 0x3C, 0x3A, ...) is 87 words / 5, so the ascending source order
   is load-bearing and the emitted grouping is the scheduler's; one temp for
   0x800 only is 86 / 8.  The park's own guess -- a `volatile' store -- is not
   needed and would have been a device.
   The FIRST matrix is the opposite: its nine stores are GROUPED BY VALUE in
   the source (0x58/0x5E/0x64, then 0x5A/0x60/0x66, then the zeros) and
   ascending is 9 aligned rows, which is h172's measurement and still holds.
   `b = (u8 *)&D_80083160' then `q = b + 0x18' is the unit's two-pointer-locals
   idiom -- three insns, `lui %hi' / `addiu %lo' / `addiu 0x18' -- and the last
   four stores go through `b' while everything else goes through `q'.
   Six of the seven callees have real names out of splat/common_syms.txt. */
void func_lo16_8001607C(void)
{
    u8 *b;
    u8 *q;
    s32 n;
    s32 t1;
    s32 t2;

    b = (u8 *)&D_80083160;
    q = b + 0x18;
    n = 0x200;
    *(s32 *)(q + 0x88) = n;
    SetGeomScreen(0x200);
    *(s32 *)(q + 0x78) = 0;
    *(s32 *)(q + 0x7C) = 0;
    *(s32 *)(q + 0x80) = 0;
    SetFarColor(0, 0, 0);
    *(s16 *)(q + 0x58) = n;
    *(s16 *)(q + 0x5E) = n;
    *(s16 *)(q + 0x64) = n;
    *(s16 *)(q + 0x5A) = -0x100;
    *(s16 *)(q + 0x60) = -0x100;
    *(s16 *)(q + 0x66) = -0x100;
    *(s16 *)(q + 0x5C) = 0;
    *(s16 *)(q + 0x62) = 0;
    *(s16 *)(q + 0x68) = 0;
    SetColorMatrix((MATRIX *)(b + 0x70));
    *(s16 *)(q + 0x38) = -0x800;
    *(s16 *)(q + 0x3A) = 0x800;
    *(s16 *)(q + 0x3C) = -0x800;
    t1 = 0x800;
    t2 = -0x800;
    *(s16 *)(q + 0x3E) = t1;
    *(s16 *)(q + 0x40) = t2;
    *(s16 *)(q + 0x42) = t1;
    *(s16 *)(q + 0x44) = 0;
    *(s16 *)(q + 0x46) = 0;
    *(s16 *)(q + 0x48) = 0;
    SetLightMatrix((MATRIX *)(b + 0x50));
    *(s32 *)(q + 0x84) = 0x1000;
    func_80064624(0x1000, *(s32 *)(q + 0x88));
    SetBackColor(0xA0, 0xA0, 0xA0);
    D_801C9E40[0x19] = 0;
    D_801C9E40[0x1A] = 0;
    D_801C9E40[0x1B] = 0;
    D_801DA714_b[0x19] = 0;
    D_801DA714_b[0x1A] = 0;
    D_801DA714_b[0x1B] = 0;
    SetGeomOffset(0xA0, 0x78);
    *(s16 *)(b + 0x18) = -0xBC;
    *(s16 *)(b + 0x1A) = -0x88;
    *(s16 *)(b + 0x1C) = 0x172;
    *(s16 *)(b + 0x1E) = 0x19A;
    D_80083478 = D_800DDC7C;
}

/* 33 words, 0 differing.  Parked by h163 and advanced by h181 to 33 / 9;
   docs/dng-parks/func_lo16_800161D8.c carried the table.  TWO FACTS, and the
   second is only reachable on top of the first -- a linear sweep cannot get
   here, which is why the park sat at 9 rows across roughly eighty measured
   points.
   1. `s32 t1' CARRIES THE SECOND 6 (h181's fact, kept): cse unifies identical
      constants only within ONE machine mode, so `g->unk_14 = 6' (HImode) plus
      `t1 = 6; g->unk_16 = t1' (SImode) survives as the target's TWO
      `addiu $v0, $zero, 0x6' insns.  One bare 6 for both stores is 32 words.
   2. THE 0x3F PAIR IS INTERLEAVED WITH THE 6 PAIR, store order
      14, 18, 16, 1A, 1C, 1E.  That is what puts `addiu $a1, $zero, 0x3F' in
      the prologue group at word 7 and keeps 0x3F live in its own register
      across the 0x180 stores and the D_800EA000 address, which is the fifth
      live value h163 identified as the whole residue.  ASCENDING order
      14, 16, 18, 1A, 1C, 1E -- the parked body -- is 33 / 9, and so is every
      other grouping of the three pairs; it is flat under store order, under
      an `s32' local for 0x3F or 0x180 or 0x2C808080 (all 33 / 9 or worse),
      under chained `a = b = const' assignments (32 / 10), and under the
      MEM_IN_STRUCT_P distinction (all eight combinations of struct refs
      versus `*(s16 *)((u8 *)g + off)' casts measure 33 / 9).  Interleaving is
      the one axis that moves it, and h163 priced an interleaving at 32 / 31
      BEFORE fact 1 existed -- the device that is worse alone and necessary in
      combination.  Other interleavings measured: 14, 16, 18, 1C, 1A, 1E is
      33 / 2; 18, 1A, 14, 16, 1C, 1E is 33 / 2; 14, 1C, 16, 1E, 18, 1A is
      33 / 12.  unk_A8 BEFORE unk_1DC is load-bearing in all of them (the
      reverse costs 4).
   The three-insn address shape still needs TWO POINTER LOCALS,
   `b = (u8 *)&D_80083160' then `g = b + 0x1DC' -- naming 0x1DC inside the
   address expression folds it into the R_MIPS_LO16 addend and loses a word.
   That is the unit's central addressing idiom; it also landed
   func_lo16_80016E6C. */
void func_lo16_800161D8(void)
{
    u8 *b;
    UnkDngLo16Grid *g;
    s32 t1;

    b = (u8 *)&D_80083160;
    g = (UnkDngLo16Grid *)(b + 0x1DC);
    g->unk_14 = 6;
    g->unk_18 = 0x3F;
    t1 = 6;
    g->unk_16 = t1;
    g->unk_1A = 0x3F;
    g->unk_1C = 0x180;
    g->unk_1E = 0x180;
    D_80083160.unk_A8 = 0x2C808080;
    D_80083160.unk_1DC = (u32)D_800EA000_s;
    func_lo16_80018A70();
    D_80080AA0 = 0;
    D_800E3D20 = 0;
    func_80099188((s32)D_800E03EC);
}

/* 102 words, 0 differing.  FIRST COMPILE.  ONE MEASURED FACT and it is the
   nine D_80083460 stores' ORDER: it is the order the LISTING stores in --
   0x08, 0x0A, 0x14, 0x0C, 0x10, 0x00, 0x02, 0x1C, 0x04 -- and sched1 does
   NOT transpose them.  Ascending (0x00 first) is 102 words / 10 aligned
   differences and the listing order REVERSED is 102 / 16.  That is worth
   recording because this unit's smaller clearers go the other way
   (func_lo16_8001DD48: "the order the listing STORES in is the scheduler's"):
   with NINE independent stores off one base the list scheduler leaves source
   order alone, with three it transposes two of them.
   D_80083460 is reached through ONE `u16 []' alias with casts for the two
   word stores, not a second `extern' -- the func_lo16_8001A710 rule -- and
   plain subscripts give the split-at-index-0 shape by themselves
   (`sh $v1, %lo(D_80083460)($a0)' off the `lui' with every other offset off
   the `addiu %lo' base), as in func_lo16_8001703C.  D_800E3D70 is the same
   shape.  D_800DCF4E is `s8' (`lb' into a `bnez'); D_80012D60 is `u32', which
   is what makes the clamp compare `sltu'.  func_80069EC8 is `bzero' out of
   splat/common_syms.txt and func_80041284 takes structs.h's `Unk41284 *'. */
void func_lo16_8001625C(void)
{
    bzero((u8 *)D_800E3548_s, 0x100);
    bzero((u8 *)D_800E36C8, 0x300);
    D_80083460h[4] = 0;
    D_80083460h[5] = 0;
    D_80083460h[10] = 0;
    *(s32 *)&D_80083460h[6] = 0;
    *(s32 *)&D_80083460h[8] = 0;
    D_80083460h[0] = 0x100;
    D_80083460h[1] = 0;
    D_80083460h[14] = 0;
    D_80083460h[2] = 0;
    D_800DCE68 = 0;
    D_800E3E40 = 0;
    D_800E296C = 0;
    D_800E3CCC = 0;
    D_800E3CCE = 0;
    D_800DCF4F = 0;
    D_80080A90 = D_8014A000;
    D_800E3D70_w[0] = 0;
    D_800E3D70_w[1] = 0;
    D_800E3D70_w[2] = 0;
    D_800DCF58 = 1;
    D_800DCF5B = 0;
    if (D_80082E6B != 5)
    {
        if (D_80081468h[2] >= 0x64)
        {
            D_80081468h[2] = 0x63;
        }
        if (D_80012D60 < D_80081468h[2])
        {
            D_80012D60 = D_80081468h[2];
        }
    }
    if (D_800DCF4E == 0)
    {
        func_80041284(&D_80080AE0);
        func_80041284(&D_80080AE8);
        func_80041284(&D_80080E18);
        func_80041284(&D_80080E20);
        func_80041284(&D_80080EE8);
        func_80041284(&D_80080E30);
        D_80080A80 = func_80048D00();
        D_800DCF4E = 1;
    }
}

/* 113 words, 0 differing.  THE STARTUP RESET.  FOUR MEASURED FACTS, all
   about how the 0x8001xxxx out-of-image globals are addressed, and they are
   NOT all the same:
   - the three STORES and two LOADS in the second D_80013714 gate go through
     ONE POINTER LOCAL `b = (u8 *)0x80010000', materialised just before that
     gate.  cc1psx cannot store to a bare constant address off a shared base:
     `*(s32 *)0x80013628 = ...' comes out as the gas macro
     `lui $at, 0x8001' / `sw $v0, 0x3628($at)' per store and the body is 122
     words / 22 differing.  A load CAN (`lui $reg' / `lX off($reg)'), which is
     why the two reads in that block look the same either way.
   - `b' must be assigned THERE and not at the top of the function: assigned
     at function scope it is one callee-saved register for the whole body,
     the early D_80013714 read goes through it too, and the body is 110 words
     / 15 differing with three of the target's `lui's missing.
   - `*(u16 *)0x80010234' is the CONSTANT ADDRESS and `D_80013714' /
     `D_8008146C' / `D_800DCF4E' are the declared SYMBOLS.  The discriminator
     is the one csrc/ovl_dungeon_800A4B88.c's func_800A9230 records and it is
     exactly 2 aligned differences: a declared symbol gives
     `lui $v0' / `lhu $v1, %lo($v0)' -- two registers -- where a constant
     address gives `lui $v1' / `lhu $v1, 0x234($v1)', the same register
     twice.  Read the two registers in the listing, not the symbol name.
   - the last `|= 5' is `*(u16 *)(b + 0x3714)', through `b' and not through
     the symbol; the symbol spelling costs the extra `lui' and takes the
     body to 114 words.
   `func_80040AA0(0x11)' is called in BOTH arms of the D_80082E60.unk_0B
   test, which is why `addiu $a0, $zero, 0x11' sits in the gate's own delay
   slot; one call before the `if' would be a single `jal'.  The 0x12 test is
   UNSIGNED (`sltiu') because unk_0B is `u8', and unk_0B is read TWICE -- the
   test and `n = unk_0B - 0x12'.  func_80069EC8/func_80069EF8 are
   `bzero'/`rand' out of splat/common_syms.txt. */
void func_lo16_800163F4(void)
{
    u8 *b;
    s32 buf[2];
    s32 n;

    func_lo16_80016EC0();
    func_lo16_80017018();
    bzero((u8 *)D_800E3E48, 0xAF0);
    D_80082EB8 = 0;
    D_8008347E = 0;
    D_80080A88 = 0;
    if ((D_80013714 & 3) == 0)
    {
        D_8008146C = 1;
        D_8001022C = D_8001022C + 1;
        func_lo16_80017068();
        func_8004A918();
    }
    else
    {
        D_8008146C = *(u16 *)0x80010234;
    }
    if (D_800DCF4E == 0)
    {
        D_80080A80 = func_80048D00();
        D_800DCF4E = 1;
    }
    b = (u8 *)0x80010000;
    if ((*(u16 *)(b + 0x3714) & 3) == 0)
    {
        *(s32 *)(b + 0x3628) = rand();
        *(s16 *)(b + 0x3624) = rand() & 0xFF;
        *(s16 *)(b + 0x209C) = rand() & 0xFF;
        func_800A9024(*(s32 *)(b + 0x2090));
    }
    func_8004AB7C();
    if (D_80082E60.unk_0B >= 0x12)
    {
        n = D_80082E60.unk_0B - 0x12;
        func_80040AA0(0x11);
        func_8003F6D4(0xC, 0x80010000, buf, n * 12 + 0x399D);
        func_8003E4FC(6, (u8 *)buf, 0);
        func_8003F320();
        D_800E3D1C = 0x384;
        *(u16 *)(b + 0x3714) |= 5;
    }
    else
    {
        func_80040AA0(0x11);
        D_800E3D1C = 0;
    }
    func_8009FAC4();
    func_800499BC();
    D_800E3CD0 = 0;
}

extern u8 D_80083498[];
extern u8 D_80045340[];
extern u8 D_80082E80[];
/* func_lo16_80019AF8 -- ovl_dng_lo16, 774 target words.  THE LARGEST SINGLE
   BODY LEFT IN THIS UNIT.
   PARKED by agent h191, batch 35, 2026-11-25.
   *** VISIT 10, 2026-12-02 -- LIVE BODY: 774 words / 774 target / 84 ALIGNED
   ROWS.  TWO ONE-STATEMENT CHANGES against the 774/85 body, a PAYER and a
   PAYEE, each written up at its own site in the body:
       words / rows   change
       ------------   ---------------------------------------------------
       774 /  85      the visit 9b body -- re-measured from a pristine
                      splice AND as an `onefunc' standalone, both 774/85
       773 /  83      + `nr = *cc;' hoisted above the `if (y)' arm, with
                        `*cc = *cc - 1;' -> `*cc = nr - 1;'       -- PAYER
       774 /  84      + `(u16)' on the subscript of
                        `D_8001F6A8[D_8001F668 * 2] = idx;'       -- PAYEE
   READ 84 FOR WHAT IT IS.  The payer is worth two rows and gives back a
   `nop'; the payee is ONE INSERTED WORD THE TARGET DOES NOT HAVE (an `andi')
   and costs one row.  It is compensation, it passes every gate this park
   states, and it is one row.  Nothing here closes a region.
   VERIFIED FROM A PRISTINE SPLICE AFTER PLACING THE BODY: 774 words / 84
   aligned differences in the real unit and 774/84 as a standalone;
   `ovlverify' target 774 / candidate 774, 142 differing (masked) against 140
   at 85; `relcand' ok, 4 data symbols, 31 calls, 0 mismatch; `parkcheck' 0
   bad; `braceaudit' all balanced; `clang-format' clean.  Decoded census:
   `subu' 0/0, `or' 0/0, `lui' 57/57, `nop' 73/74, `addu' 85/84, and the
   histogram `addu +1  andi +1  lhu -1  lw +3  nop -1  sh -1  sll -1  sra -1'
   -- ten units against the 85 body's eight, the two extra being the payer's
   `nop' and the payee's `andi'.
   The bare `__asm__("")' still sits between `rc->unk_00 = cx;' and
   `rc->unk_02 = cy;'.
   THE PAYER IS ONE ATOM, NOT TWO.  It was preserved as a pair -- the hoist
   plus a `do'-`while (0)' round `D_8001F664 = 2;' -- and the wrapper is
   EXACTLY INERT: all 32 subsets of the two atoms and the three payee sites
   were measured, 0 non-compiling, and the wrapper changes no cell.
       cell (hoist = the `nr = *cc;' atom)            words / rows
       -------------------------------------------   ------------
       neither atom                                     774 /  85
       the wrapper alone                                774 /  85
       the hoist alone                                  773 /  83
       both                                             773 /  83
       any ONE payee alone                              775 /  86
       the hoist + any ONE payee                        774 /  84
       the hoist + any TWO payees                       775 /  85
       the hoist + all three                            776 /  86
   THE PAYEE CLASS IS WHAT VISIT 9 SAID IT WOULD BE, AND THE SWEEP THAT FOUND
   IT IS ONLY VISIBLE FROM THE PAYING SIDE.  A cast sweep over every rvalue
   expression node in the body -- 504 sites x `s16'/`u16'/`s8'/`u8'/`s32',
   2520 cells, 279 non-compiling, canary 14 of 14 held at 773/83, 200
   distinct outcomes -- has SIX cells at 774/84 and none below.  The six are
   three sites, each in two widths:
       site                                          legal because
       ------------------------------------------   ------------------------
       `D_8001F6A8[(u16)(D_8001F668 * 2)] = idx;'    0..0x802: zeroed here,
         (also `(u8)', NOT taken: needs < 0x100)     +1 per outer pass, and
                                                     `lim' bounds the passes
       `idx = (s16)nxt;'                             `nxt' is `j' (< 16) or
         (also `(s8)', NOT taken)                    an `(s16)' call result
       `while ((s16)lim >= 0)'                       `lim' is 0x400 .. -1
         (also `(s8)', ILLEGAL: 0x400 does not fit)
   None truncates a pointer or the -1 sentinel.  The rows tie, so the site
   was picked on the positional count: 142 here against 193 and 195.  The
   same sweep re-run on a 774/84 composition (2525 cells, 279 non-compiling,
   canary 14 of 14) has no word-exact cell below 84; it was run on the
   `idx = (s16)nxt;' composition, NOT on this one.
   THE PERMUTER WAS IMPORTED AT 773/83 AND SCREENED ON (WORDS, ROWS): 30
   minutes, 4 jobs, 73 finds, 73 measured, 0 non-compiling, its own `base.c'
   reading 773/83 through the same path.  Sixteen are word-exact.  ONE is
   774/83 and it is ILLEGAL -- `lim = y; if (lim)', an assignment to the
   outer loop's own counter; the same test through `j', `nn', `rx', `ry',
   `rh', `cx', `cy', `x' or a fresh `s32' or `s16' local is exactly inert
   at 773/83, i.e. the word is the store into `lim's stack slot.  One is 774/84, a `do'-`while (0)' round the `lim' pair, a
   tie with this body.  The score winner is 774/93.
   *** AND THE PER-SYMBOL "SURPLUS" THIS HEADER CARRIES BELOW IS A TOOL
   ARTEFACT.  RETRACT IT.  `shape2.py' reads the target listing with
   `%hi\((\w+)\)', which does not match `%hi(D_8001F668 + 0x2)', so the
   target's four references to the SECOND counter -- one `lui', one `lhu',
   two `sh', listing lines 779/782/795/798 -- are never counted, while the
   candidate's object relocations for the same four are.  Counted by hand the
   target has 57 `lui', 56 of them `%hi' and one the `0x1010101' constant,
   and `D_8001F668' reads HI 3, 2 x `lh', 2 x `lhu', 4 x `sh' ON BOTH SIDES.
   The census is EXACT per symbol on the 85 body and on this one.  So "the
   target holds the second counter in a register" is false -- it increments
   it in memory at 0x8001A6A0..0x8001A6AC exactly as this body does -- and
   the six source forms priced against that reading were priced against
   nothing.  `shape2.py' was not changed here; do not gate this park on its
   `D_8001F668' line until it is.
   *** WHAT THE TARGET SAYS ABOUT THE RESIDUE, READ OFF THE TWO STREAMS AND
   `loop.c', NOT SWEPT.  Each is a statement about the target, with the
   measurement that goes with it; none is in the live body.
   (1) `&cnt' IS A NAMED LOCAL IN THE ORIGINAL.  The target materialises
       `addiu $s6, $sp, 0x30' at word 553, INSIDE the outer loop and above
       the inner one.  `loop.c:794-799' refuses to move a set out of a loop
       only when the set is past a conditional exit AND the register is a
       USER VARIABLE used in another block; a compiler temporary is always
       movable, which is exactly why this body's unnamed address goes all
       the way out and is spilled at 0xA0.  So route 1's `cb' is not a
       device, it is the original's shape.  On the 774/85 body `cb = cnt;'
       at the inner loop's top is 772/91, and 772/87 with `nxt = idx;' as
       well, where words 498..550 carry two branch-displacement rows and
       nothing else.
   (2) THE TARGET'S SLOT 0xA0 HOLDS `&base[idx]' (`sw $v1, 0xA0($sp)' at
       word 560, read back at 617).  Slots are monotone in pseudo number, so
       that pointer is NOT one of the outer declarations -- it is a block
       local or a temporary created inside the outer loop.  This body keeps
       it in $s0 and spills the `&cnt' address there instead.
   (3) THE TARGET NEVER HOLDS AN EXTENDED `y' IN A REGISTER.  It stores `y'
       as a halfword at word 561 and re-extends it at the call (575, 581,
       582), exactly as both bodies already do for `x'.  The `if (y)' arm is
       what creates the hoisted extension here.  Dropping the arm with `cb'
       in, `nxt = idx;' and no `lim' pair is 774/121 -- word-exact with
       three devices fewer -- but with a 0xD8 frame.
   (4) THE TARGET KEEPS A SIGN-EXTENDED COPY OF `d' IN $s5 ACROSS BOTH CALLS
       (`sra $s5, $v0, 16' in the delay slot at 569, `addu $a0, $s5, $zero'
       at 590) and that is the extra callee-saved demand that puts (2) on
       the stack.  With an `s32' local assigned from `d' at the inner
       loop's top and passed to func_lo16_8001AC4C, on the 774/121 cell
       above, the frame is 0xE0 again and the body is 776/99; what is left
       there is the `sll'/`srl 17' pair at 563/564 (this body folds it to
       one `srl'), `%hi(D_8001F668)' re-materialised at each use in the
       decrement block, and the room/`&cb[idx]' spill choice of (2).
   (5) THE `lui' RE-MATERIALISATION IN (4) IS `loop.c' DECIDING TO HOIST.
       The `.loop' dump prints the `%hi(D_8001F668)' and `D_8001F6A8'
       address sets as "not desirable" in the 774/85 body's inner loop,
       which it counts at 101 real insns, and as moved in the 776/99 cell
       of (4), which it counts at 95.  Two bodies, so a number and a tell
       rather than a cause -- but it reads as the `if (y)' arm and the
       `lim' pair buying LOOP SIZE, which would be the first mechanism this
       park has for why instruction-free devices pay here at all.
   (6) `nxt = idx;' WITH NO CAST is the target's word 551
       (`addu $s0, $s2, $zero', with the `(s16)idx' argument computed
       separately at 555/556).  On the 774/85 body it is 774/88.
   NONE OF (1)-(6) IS A ROW RESULT.  They say which statements are
   compensation -- the `if (y)' arm, the `lim' pair, the unnamed `&cnt', the
   `(s16)' on the seed, and now this visit's payer and payee -- and what
   replaces them. ***
   *** THE 774/85 AND 774/89 BODIES, SUPERSEDED BY VISIT 10 ABOVE.  THE BLOCK
   BELOW IS THEIR HEADER, KEPT AS WRITTEN:
   774 words / 774 target / 89 ALIGNED ROWS, AND THE CENSUS IS
   EXACT ON EVERY CLASS THE PARK TRACKS -- `subu' 0/0, `or' 0/0, `lui' 57/57
   and `nop' 74/74.  THREE CHANGES against the committed 774/102 body, each
   one statement:
       words / rows   change                                      visit
       ------------   ------------------------------------------   -----
       774 / 102      committed, re-measured from a pristine
                      splice                                         8
       775 / 102      + `(s16)' on func_lo16_8001A768's RETURN
                        -- PAYEE                                      9
       774 / 101      + visit 8's `do'-`while (0)' on the `lim'
                        pair REPLACED by the bare pair -- PAYER       9
       774 /  89      + `s8 *pc' MOVED OUT OF THE OUTER
                        DECLARATION BLOCK into a nested block
                        opened AFTER `idx = y * W + x;'             9b
   READ THESE TWO SECTIONS FIRST: VISIT 9b (the twelve-row scope change, from
   a concurrent agent, with its own full write-up committed at
   `docs/dng-parks/bodies/func_lo16_80019AF8_scope_774_89.NOTES.txt') and
   VISIT 9 (the cast and the nine axes swept around it).  Both are below and
   both were re-verified here from a pristine splice.
   THE TWO LEVERS ARE INDEPENDENT AND NEITHER IS SEARCHED BY ANY TOOL.
   The cast is the extension the target performs: region 26's rows had the
   target doing `sll $v0,$v0,16' / `sra $s0,$v0,16' before the `bltz' where we
   emitted a bare `move'.  Commit 6de4cb1d landed that callee with an `s32'
   return where this park declared `s16', so the extension stopped being
   reachable through the prototype -- PARK ROT that cost a ROW as well as the
   word visit 8 found.  **REGION 26 IS CLOSED** by it.
   The scope change is DECLARATION SCOPE, which is a different lever from
   DECLARATION ORDER: stack slot offset is strictly monotone in pseudo number
   (`reload1.c:759'), so permuting the declaration list only redistributes
   pseudos within the declared range and can never carry a declared local
   across a BODY TEMP -- and two of the three slots in the fault it closes are
   the sign-extension temps of `x' and `y' created by expanding the `idx'
   statement.  That is why this park's 1584-cell declaration-order fixed point
   was real and useless for it, and why the wider permutation re-based on this
   body (10912 cells) is a fixed point too.
   RESIDUE: net zero words; regions 23/24/25 are UNTOUCHED by the scope change
   and still read +2 (`addiu +1  sw +1'), -1 and -1; the twelve spill-slot
   rotation rows at candidate words 107/110/118/122/146/169/256/267/275/288/
   328/341 are CLOSED, 0 of 12 still differing.  What is left is concentrated
   in words ~500-620 (slots 0xA0/0xA8, the `&fl'/`&cnt' address temps) and is
   displacement-and-schedule shaped rather than a clean permutation.
   VERIFIED HERE FROM A PRISTINE SPLICE AFTER PLACING THE BODY: 774 words /
   **85 aligned differences** in the real unit; `ovlverify' target 774 /
   candidate 774, 140 differing (masked) against 144 at 89, 156 at 101 and 158
   at 102; `relcand' ok, 4 data symbols, 31 calls, 0 mismatch; `parkcheck' 0
   bad; `braceaudit' 36 comments in span, all balanced; `clang-format' clean.
   The standalone agrees at 774/85.  Class partition at 85: 36 register-only,
   10 immediate/displacement, 9 opcode, 30 position; 81 independent, 4 branch
   displacements.  The four rows 89 -> 85 came off REGISTER-ONLY (38 -> 36) and
   POSITION (32 -> 30), NOT the displacement class, so they are not the
   spill-slot renumbering that closed the twelve rows earlier. ***
   *** AND A GATE CORRECTION THE DISPATCHER OWES THIS PARK: EVERY `lui' FIGURE
   BELOW IS AN OPCODE TOTAL, WHICH IS NECESSARY AND NOT SUFFICIENT.  Opcode
   0x0F totals 57 against 57 -- exact -- while `shape2.py' PER SYMBOL reads
   total symbol-HI 56 against the target's 55, with `D_8001F668' at **HI 3
   against 2**, 2 folded-lhu against 1 and 4 folded-sh against 2.  Both are
   true at once: a plain constant materialisation is a `lui' that is not a
   symbol `%hi', so one of the target's two non-symbol `lui' became a symbol HI
   here and the total still balanced.  THIS SURPLUS IS PRE-EXISTING -- the 85
   body's census is byte-identical to the 89 body's -- and it is A LEAD, not
   just a gate failure: three more lo-carrying accesses to one global than the
   target, four words paid for elsewhere on a word-exact body, which names the
   statement to attack.  The target keeps that value in a register across the
   region where this body reloads and restores it.  Gate PER SYMBOL from here
   on. ***
   *** THE CENSUS AND THE SHAPE DECIDED THIS BODY, NOT THE ROW COUNT, and the
   numbers are on the record.  Decoded from the 32-bit words inside the
   function's symbol range, candidate against target:
       body                 words / rows   subu   addu   or    lui   nop
       ------------------   ------------   ----   ----   ---   ---   ---
       TARGET                       774      0     84     0     57    74
       LIVE (visit 9b)          774 /  89    0     85     0     57    74
       visit 9's cast body      774 / 101    0     85     0     57    74
       visit 8's body           774 / 102    0     86     0     57    75
       measured, NOT taken      774 / 100    1     86     0     57    75
       REJECTED on census       774 / 101    0     86     0     58    75
   THE CAST BODY WAS THE FIRST IN THIS PARK WITH NO SURPLUS `nop', AND THE
   SCOPE CHANGE IS CENSUS-NEUTRAL ON TOP OF IT.  Both read `addu +1  lhu -1
   lw +3  sh -1  sll -1  sra -1' -- eight units of mismatch against visit 8's
   twelve -- and 108 positional mnemonic mismatches against visit 8's 109,
   decoded word by word.  So the twelve rows the scope change closes are
   pure DISPLACEMENT: not one of the 774 decoded words changes class.
       aligndiff's partition      visit 8   the cast   LIVE (89)
       ------------------------   -------   --------   ---------
       register-only                  37        38         38
       immediate/displacement         23        22         10
       opcode                          8         9          9
       position (insert/delete)       34        32         32
       independent                    98        97         85
       branch displacements            4         4          4
   -- the scope change takes thirteen rows off the IMMEDIATE/DISPLACEMENT
   class and nothing else, which is what a stack-slot renumbering looks like.
   The one metric that moved the wrong way is the OPCODE class, 8 -> 9 at the
   cast; that is a re-pairing artefact and not a new wrong instruction,
   because the candidate still has NO mnemonic class the target lacks, the
   whole-body delta is strictly smaller in every class, and the body gains an
   aligned run at words 584..600 that visit 8's did not have.
   The 774/100 body is one row better than the live one and emits ONE `subu'
   where the target has NONE anywhere in this function; at zero aligned rows
   every opcode must match, so an opcode class the target has nowhere is a
   word that can never match -- a known-wrong instruction rather than an
   unexplained row.  That is this park's own precedent: VISIT 7 deleted the
   `cn' pair at EQUAL rows because it carried the body's only `or'.  The
   774/101 cell in the last row is a DIFFERENT 101 from the live one and is
   rejected for a different reason: 58 `lui' against 57, i.e. it deletes an
   address materialisation the target performs.  Rows are the proxy; shape and
   census are the constraint.  Both rejected bodies are written out in VISIT 8
   and either is a four-line edit away. ***
   ===================================================================
   VISIT 9b, 2026-12-02 -- 101 -> 89 ON ONE SCOPE CHANGE, AND DECLARATION
   SCOPE IS A DIFFERENT LEVER FROM DECLARATION ORDER
   ===================================================================
   THIS CHANGE CAME FROM A CONCURRENT AGENT AND ITS FULL WRITE-UP IS COMMITTED
   SEPARATELY at `docs/dng-parks/bodies/func_lo16_80019AF8_scope_774_89.c' and
   its `.NOTES.txt' (commit fa015c0b).  Read those for the slot table and the
   legality screen.  What is recorded here is the change, the mechanism, and
   the re-verification done when the body was placed in this park.
   THE CHANGE IS ONE EDIT on the 774/101 body: `s8 *pc' is DELETED from the
   outer declaration block and re-declared in a NESTED BLOCK that opens AFTER
   `idx = y * *(s32 *)D_8001F660 + x;', with the `if (*pc > 0) ... else ...'
   region re-indented into it.  The bare `__asm__("")' stays exactly where it
   was, inside the moved region.  774/101 -> **774/89**, ZERO words.
   THE MECHANISM, AND IT RETIRES A CLAIM THIS PARK MADE TWICE.  Stack slot
   offset is STRICTLY MONOTONE IN PSEUDO NUMBER -- `reload1.c:759' walks
   `alter_reg (i, -1)' over the pseudos ASCENDING, before any spilling -- and
   all eleven slots in this function obey it with no exception:
       slot   pseudo   what it is
       ----   ------   ----------------------------------------
       0x78      81    `s16 x'
       0x80      82    `s16 y'
       0x88      96    `s32 lim'
       0x8C      97    `s8 *pc'          <- the only DECLARED one of the three
       0x90     182    sign-extension temp of `s16 y'
       0x94     188    sign-extension temp of `s16 x'
       0x98     222    body temp
       0x9C     252    body temp
       0xA0     613    `&fl' / `&cnt' address temp
       0xA4     796    body temp
       0xA8     799    body temp
   Pseudos 182 and 188 are created by EXPANDING the `idx' statement, so NO
   DECLARATION LIST CAN REACH THEM.  Permuting the outer block only
   redistributes the numbers 80..110 among themselves; narrowing a SCOPE
   creates the pseudo later and carries it ACROSS a body temp.  The candidate
   had `pc'(97) < sx(y)(182) < sx(x)(188) and the target has
   sx(y) < sx(x) < `pc' -- so the twelve rows were never a 3-cycle of
   declarations, they are ONE DISPLACEMENT of `pc' from below the two temps to
   above them, which only APPEARS as a 3-cycle of offsets.
   THE GUARD WAS WATCHED FIRING: the same block opened ONE STATEMENT EARLIER,
   above `idx = ...', reads **774/101 -- exactly the old base**.  So the lever
   is not "a narrower block" but "a pseudo created after the sign-extend
   temps".  `s8 *pc = &fl[idx];' as an initialiser instead of a separate
   assignment is also 774/89.
   RE-VERIFIED HERE AFTER PLACING THE BODY: pristine `parksplice' -> 774 words
   / 89 aligned differences; `ovlverify' 774/774, 144 differing (masked);
   `relcand' 0 mismatch; the comment-stripped body measures 774/89 too, so no
   park comment is load-bearing.  Census unchanged from the cast body on every
   class (`subu' 0, `or' 0, `lui' 57/57, `nop' 74/74, histogram `addu +1
   lhu -1  lw +3  sh -1  sll -1  sra -1'), and the twelve rows come entirely
   off `aligndiff's IMMEDIATE/DISPLACEMENT class, 23 -> 10.
   WHAT IT DOES NOT TOUCH: regions 23, 24 and 25 are unchanged, so everything
   VISIT 9 records about them still stands, and route 1 is still the only
   change ever measured here that closes region 23.
   AND EVERY AXIS VISIT 9 SWEPT WAS RE-PRICED ON THIS BODY -- see the
   RE-PRICED ON 89 rows in the tables below.  The answer did not move on any
   of them, which is itself the result worth carrying: a sibling park had a
   split swing from +9 rows to -13 across four allocation moves, and this
   allocation move is a twelve-row one.
   ===================================================================
   VISIT 9, 2026-12-02 -- 102 -> 101, AND THE ROW CAME OFF THE RESIDUE'S OWN
   ROWS AFTER FOUR AXES WERE SWEPT TO EXHAUSTION AND CAME BACK EMPTY
   ===================================================================
   THIS VISIT'S OWN BODY: 774 words, 774 target, 101 ALIGNED ROWS, two changes,
   written out in the top block; visit 9b then took it to 89.  The visit ran
   **51,391 measured cells across ten axes** with 733 non-compiling (all of
   them type-incompatible merges, malformed casts, and pairs or splits of `pc'
   outside its new nested block), a canary re-read after every name of every
   sweep, and **NOT ONE of the four axes it was dispatched on produced a cell
   that beats its base, on any of the three bodies**.  The row came from
   reading region 26's two instruction streams side by side.
   ===================================================================
   THE CHANGE: A CAST AT A USE, WHICH NO TOOL IN `tools/decomp' SWEEPS
   ===================================================================
   REGION 26 WAS -1 WORD WITH `addu +1  sll -1  sra -1' AND THE ROWS SAY WHY.
   Target words 586 and 587 are `sll $v0, $v0, 16' and `sra $s0, $v0, 16',
   and 589 is `bltz $s0'; the candidate had `move s3,v0' and `bltz s3'.  So
   the target SIGN-EXTENDS func_lo16_8001A768's return before testing it, and
   that extension is the whole of region 26.  Commit 6de4cb1d landed that
   callee as `s32 func_lo16_8001A768(...)' where this park had declared `s16',
   so the extension stopped being reachable through the prototype -- the same
   park rot visit 8 recorded as one word and two rows, which also cost THIS
   row and was not noticed because the park had no cast axis.
   THE PLACEMENT IS THE WHOLE LEVER, and a narrowed declaration is nowhere
   near it:
       spelling                                       words / rows
       --------------------------------------------   ------------
       `(s16)' on the RETURN                 <- KEPT    775 / 102
       `(s16)' at the `nxt >= 0' test                   775 / 104
       `(s16)' in the func_lo16_8001AC4C argument       775 / 104
       return + test                                    775 / 102
       return + AC4C argument                           775 / 102
       test + AC4C argument                             775 / 106
       all three                                        775 / 105
       `s16 nxt' AT THE DECLARATION                     779 / 309
       `s16 nxt' + the cast on the return               779 / 309
       `s16 nxt' + dropping the `(s16)' on the seed     779 / 309
   -- the brief's "a narrowed declaration and a cast at a use are not
   interchangeable" at its widest spread yet: five words and 207 rows between
   the two spellings of the same narrowing.
   AND THE PAYER IS A DELETION.  Visit 8's `do'-`while (0)' round the `lim'
   pair was its +1-word payer for the `q2' split; the cast pays that word
   instead, so the wrapper has nothing left to buy.  Measured on the cast
   body:
       payer                                       words / rows
       -----------------------------------------   ------------
       the wrapper KEPT + a second bare pair below   774 / 101
       a bare pair below `cc = &cnt[idx][...]'       774 / 101
       the wrapper REPLACED by the bare pair <- KEPT 774 / 101
       no pair here at all                           774 / 111
       a second pair INSIDE the wrapper              775 / 102
       the wrapper nested to depth 2                 775 / 102
       a pair on `nr' at the same anchor             775 / 102
       a pair on `d'                                 781 / 127
       a pair on `idx'                               780 / 302
   **THE THREE 774/101 SPELLINGS WERE DECODED WORD BY WORD AND ARE ONE BODY:
   774 words EQUAL, 0 DIFFERING.**  So the wrapper is pure source noise on
   this body and the spelling to keep is the one carrying ONE device instead
   of two -- this park's own precedent for preferring the cell that REMOVES a
   device at equal rows, now with byte equality behind it rather than a
   histogram.
   ===================================================================
   VISIT 9's LEAVE-ONE-OUT ON THE 774/101 BODY
   ===================================================================
       dropped                            on the live body
       --------------------------------   ---------------------------
       the `nn' hoist                     774 / 112   (worth 11)
       the `lim' PAIR                     774 / 111   (worth 10)
       the `q' pair                       774 / 107   (worth 6)
       the `nr' carrier on `*cn'          774 / 106   (worth 5)
       the `(s16)' cast on the `idx' seed 774 / 104   (worth 3)
       the `i = 4' move                   774 / 104   (worth 3)
       `pm'                               774 / 103   (worth 2)
       the `mm' hoist                     774 / 101   EXACTLY INERT
       the bare `__asm__("")'             774 / 101   INERT -- kept
       the `(s16)' cast on the RETURN     773 / 103   one word SHORT
       the `q2' SPLIT                     775 / 106   one word LONG
       the 16-bit `rh'                    771 / 111
       BOTH hoists (`nn' and `mm')        774 / 115
       either `nr' pair                   765 / 301
       both `nr' pairs                    764 / 300
   **`mm' IS EXACTLY INERT ALONE AND WORTH 3 ROWS ONCE `nn' IS GONE** -- the
   brief's contingent-device shape, on this park, in the direction that says
   do not delete it: it is also the only reference to `pm', which is worth 2.
   Every other inherited device still pays and none of them moved more than a
   row from visit 8's figures.
   ===================================================================
   JOB 1 -- THE NAME-SPLIT AXIS, SWEPT TO EXHAUSTION AND CLOSED.  4539 CELLS,
   0 NON-COMPILING, NOT ONE CELL BEATS THE BASE AT ANY WORD COUNT
   ===================================================================
       sweep                                 base       cells  result
       -----------------------------------   ---------   -----  ------------
       single split, EVERY split point of
         EVERY local, suffix AND prefix      774 / 102     414  min = BASE
         re-priced on the cast body          774 / 101     414  min = BASE
         RE-PRICED ON 89                     774 /  89     412  min = BASE
       3-way split of one local (all
         ordered pairs of split points)      774 / 102    1315  min = BASE
         re-priced on the cast body          774 / 101    1315  min = BASE
         RE-PRICED ON 89                     774 /  89    1318  min = BASE
       CROSS-LOCAL composition of splits     774 / 102    2198  min = BASE
         RE-PRICED ON 89                     774 /  89    2206  min = BASE
       the NEW declaration's SLOT: the 9
         distinct inert splits x 34 slots    774 / 102     612  min = BASE
   **AND THE AXIS IS INSENSITIVE TO THE TWELVE-ROW ALLOCATION MOVE.**  On the
   89 body the sweep returns the SAME SEVENTEEN inert cells in the same order,
   the same -1-word floor (`dd' k=1 at 773, now 91), the same +1-word floor
   (`i' k=1 at 775, now 103), and the same deepest losses.  That matters
   because the brief's standing warning is that a split's sign can invert
   across an allocation move -- here a twelve-row move left every cell's
   RELATIVE position unchanged, so the negative is a property of the body's
   partition structure and not of one allocation.  The four non-compiling
   cells on the 89 body are prefix-form splits of `pc', whose declaration is
   now inside a nested block that the fresh outer declaration cannot serve.
   31 splittable locals (`fl' and `cnt' excluded -- a "split" of an array is a
   second ARRAY, not a second pseudo), every occurrence boundary, in BOTH the
   suffix form (occurrences k..n renamed) and the prefix form (1..k-1), which
   give the same partition with the two pseudos declared the other way round.
   **THE EIGHT NAMES VISIT 8 NAMED AS NEVER SPLIT ARE ALL IN IT** -- `idx',
   `x', `y', `i', `j', `cc', `cn', `base' -- and so is every other local.
   Canary after each of the 31 names, 0 non-compiling in 4539 cells.
   SEVENTEEN CELLS ARE EXACTLY INERT AND THEY ARE EXACTLY THE NATURAL
   DISJOINT-REGION SPLITS: `cx', `cy' and `rc' at the boundary between the two
   mutually exclusive arms of `if (*pc > 0)'; `r' at the second
   `r = func_800A6D30()'; `i' at three of its loops; `q' at the counting loop;
   `y' at its last region.  So the compiler ALREADY hands those regions
   separate quantities and a fresh name buys nothing there.  Everything else
   is far worse -- the best cell one word SHORT is 773/104 (and that cell is
   ILLEGAL: it drops `dd = d;' before `&dd' is passed), the best one word LONG
   is 775/116, and the deepest cells lose 26 words.
   AND THE NEW DECLARATION'S SLOT IS FLAT WHERE THE SPLIT IS INERT.  612 cells
   produce only FOUR distinct outcomes (101, 116, 122, 173) and every inert
   split is inert at all 34 slots.  Visit 8 closed declaration order to a
   fixed point for the 33 declarations the body HAS; this closes it for the
   34th that a split would add.
   **SO THE AXIS SATURATES AT THE ONE SPLIT THE BODY ALREADY CARRIES, AND IT
   SATURATES FOR A REASON RATHER THAN BY COINCIDENCE.**  Re-priced on the new
   allocation it is the same answer, which is the sibling park's "re-price
   after every allocation move" run and come back negative -- worth recording
   as such, because a negative measured on ONE allocation is what that sibling
   showed to be worthless.
   ===================================================================
   JOB 2 -- THE MERGE MIRROR: THE FULL CROSS, SAME-TYPE AND CROSS-TYPE IN ONE
   SWEEP, AND IT IS A CLEAN NEGATIVE ON BOTH BODIES
   ===================================================================
       cross                            base       ordered  compiled  result
       ------------------------------   ---------   -------  --------  -----
       every ordered pair A -> B        774 / 102      930       488   = BASE
       re-priced on the cast body       774 / 101      930       488   = BASE
       RE-PRICED ON 89                  774 /  89      930       480   = BASE
   Delete local A, rename its references into B, keep B's declaration and
   type.  The 442 that do not compile are the type-incompatible half, which is
   the cross-type space the brief says to run rather than shortlist.
   THE SHORTLIST THE BRIEF ASKS FOR, read off THIS function's own `;; Function
   func_lo16_80019AF8' section of `.lreg'/`.greg', with `Register N used'
   CHECKED TO EXIST so a zero is "crosses no call" and not "no allocno":
       local  pseudo  refs  crosses  hard reg
       -----  ------  ----  -------  --------------------------------
       rc       86     18      0     3  $v1   <- caller-saved, no call
       cn       90      9      0     3  $v1   <-
       rn       92      9      0     5  $a1   <-
       j       100     28      0     7  $a3   <-
       nn      103      2      0     3  $v1   <-
       mm      104      2      0     2  $v0   <-
       r       109      6      0     3  $v1   <-
       q        87     10      1    16  $s0
       nxt     102     29      1    19  $s3
       rh      108     12      2    21  $s5
       base     85     16      3     8  $t0
       cc       89     12      3    21  $s5
       d        95     18      3    30  $fp
       rw      107      9      3    30  $fp
       room     84     23      4    16  $s0
       i        99     73      5    17  $s1
       pc       97     12      7    --  SPILLED (no disposition)
       idx     101     83     13    18  $s2
       y        82     19     15    --  SPILLED
       x        81     27     16    --  SPILLED
       nr       98     40     18    23  $s7
       g        83      9     18    --  SPILLED
       lim      96     23     25    --  SPILLED
       dd, qq, pm, cx, cy, rx, ry, q2      NO ALLOCNO AT ALL
   SEVEN of the 23 register locals are the shortlist and every one of their
   2 x 22 merges was measured.  The eight with no allocno are the warning the
   brief records: `pm' is deleted because cse propagates `&g->unk_16' into its
   one use, `cx'/`cy'/`rx'/`ry' are carried by post-cse block temps, `dd' is
   address-taken, and `q2' and `qq' never become quantities -- a `crosses 0'
   read off any of them would have been a fabricated row in the table.
   Five locals are allocnos that got NO hard register -- `x', `y', `g', `lim'
   and `pc' have no `Register N in ...' disposition, so global_alloc failed to
   place them.  (This sentence originally added "which is the same fact as
   `greg's `Spilling reg 9.' / `10.' / `65.''.  It is NOT: those are reload
   choosing the HARD registers $t1, $t2 and $lo, all below
   FIRST_PSEUDO_REGISTER, and there is no `Register N now on stack.' line in
   the dump at all.  Corrected in the DECLARATION ORDER section.)
   The best +1-word merge is 775/104 (`nn' -> `dd') and the best -1-word is
   773/122 (`nr' -> `cn'), so no merge composes with anything.  **`q2' -> `q'
   reads 775/107, which reproduces visit 8's own leave-one-out figure for the
   `q2' split TO THE ROW** -- the cross's own check that this visit's harness
   measures what the park measured.
   AND THE MIRROR THE PARK ASKED FOR IS ALREADY MAXIMALLY APPLIED: the body
   ALREADY shares `cx', `cy' and `rc' across the two mutually exclusive arms
   of `if (*pc > 0)', and `rn' across both arms of `if (y)'.  There is no
   arm-pair in this body holding two different values under two names.
   ===================================================================
   JOB 3 -- THE TWO-SIDED PAIR GRID: 5611 CELLS WITH `(words, rows)' KEPT,
   3612 COMPOSITIONS, AND THE MINIMUM IS ONE ROW WORSE THAN THE BASE
   ===================================================================
       grid                              base       cells  result
       ------------------------------   ---------   -----  -----------------
       every cancelled pair at every
         statement anchor               774 / 102    5611  min 101, see below
         re-priced on the cast body     774 / 101    5549  min 100, see below
         RE-PRICED ON 89                774 /  89    5441  min  88, see below
       `+k'-word x `-k'-word pair
         compositions, k = 1, 2, 3      774 / 102    2499  min 103
         re-priced on the cast body     774 / 101    2707  min 111
         RE-PRICED ON 89                774 /  89    2707  min  99
       pair x a `-k'-word change from
         OUTSIDE the pair axis          774 / 102    1113  min 105
         re-priced on the cast body     774 / 101    1220  min 104
         RE-PRICED ON 89                774 /  89    1180  min  92
   -- 10286 two-sided compositions over three bodies, 0 non-compiling, and the
   minimum on every one of them is WORSE than its own base.  On the 89 body
   the k=1 grid cannot even start well, because the -1-word pair cell that
   paid at 101 (`lim++; lim--;' before `cc = ...') is now IN the body and the
   best remaining -1-word cell is 109.
   181 anchors x 31 names (179 on the new body), the anchors derived from the
   text so a pair is never inserted between a controlling expression and its
   block, canary after each of the 31 names, 0 non-compiling in 11160 cells.
   THE ONLY SUB-BASE SINGLE CELL ON ANY OF THE THREE BODIES IS `refsweep's
   ROUND-0 FIND, REPRODUCED AND REJECTED FOR THE FIFTH TIME: `cn++; cn--;'
   between `cn = &cnt[nxt][...]' and `if (y)' is 774/101 on visit 8's body,
   **774/100 on the cast body and 774/88 on the 89 body**, and censused all
   three times it carries **`or' 1 against the target's 0**.  On the new body its histogram is otherwise the
   best this park has seen -- `lhu -1  lw +3  or +1  sh -1  sll -1  sra -1' --
   which makes it the sharpest form of the rule: a cell can improve six
   classes and still be unadoptable because of a seventh the target has
   NOWHERE.  The only other sub-base cells are `dd++; dd--;' above
   `room->unk_0C = 1;' at 776/100 and above `rn = &base[nxt];' at 775/101,
   both census-clean and both off-word, with no partner on either side (the
   best -1-word cell on the new body is 773/121 and the best -2 is 772/118,
   because the `lim' pair that used to be the -1-word payer is now IN the
   body).
   THE TWO-SIDED RESULT IS THE STRONGEST STATEMENT THE AXIS HAS PRODUCED HERE:
   2450 of the 2499 compositions land WORD-EXACT and the minimum is **103, one
   row WORSE than the base**.  The best available two-sided pair is
   `dd++; dd--;' before `rn->unk_0C = 1;' (775/102) composed with
   `lim++; lim--;' before `cc = &cnt[idx][...]' (773/103) -- and that `lim'
   cell is the SAME -1-word cell the cast composes with at 101.  **So the pair
   axis HAD the payer and no winner to spend it on; what it was missing was a
   +1-word change costing ZERO rows, and a cancelled pair cannot be one.**
   That is the precise shape of why refsweep could come back empty eight
   visits running on a body with a row available.
   AND THE PARK'S STANDING 776/98 OFFER IS CLOSED.  The near-miss -- a `dd'
   pair immediately above `room->unk_0C = 1;', 776/98 on the old-unit 774/99
   body -- re-measures **776/101** here, and the "-2-word change from OUTSIDE
   the pair axis" it asked for now exists and was run: route 1 in the outer
   `do' is 772/116 and the composition is **774/116**.  The offer does not pay.
   ===================================================================
   THE OTHER SIX AXES VISIT 9 RAN
   ===================================================================
       axis                                     base      cells  nc  result
       --------------------------------------   ---------  -----  --  -------
       `constsweep.py', NEVER RUN ON THIS PARK  774 / 102     36   0  negative
       the same axis WIDENED: every literal,
         every occurrence-suffix, six anchors,
         three carrier widths                   774 / 102   1731   0  = BASE
       the WRAPPER axis on a NEW one-word-short
         body (`lim' pair alone, 773/103)       773 / 103   4124   1  floor
                                                                      774/103
       CAST AT A USE: every assignment's RHS
         and every call expression, six widths  774 / 101    756  60  min 100,
                                                                      ILLEGAL
         the same on visit 8's body             774 / 102    756  60  see below
       CAST AT AN ARGUMENT or a binary OPERAND
         (26 argument + 78 operand positions
         x six widths) -- the form that reaches
         regions 24 and 25's fault class        774 / 101    624   0  min 100,
                                                                      ILLEGAL
       BOTH cast forms RE-PRICED ON 89           774 /  89   1380  60  min 88,
                                                                      ILLEGAL
       STATEMENT PLACEMENT across the 23/24/25
         boundary: all 120 orders of the five
         statements between the search loop and
         the inner `do', x 4 slots for
         `base = D_800E2970_s;'                 774 / 102    480   0  = BASE,
                                                                      20-way
       route 1 RE-BASED on the new unit: the
         `cb = cnt;' SET POSITION at every
         statement anchor                       774 / 102    181   0  773/109
       the TWO-POINTER route-1 space            774 / 102     24   0  777/171
   THE WRAPPER SWEEP IS THE ONE WORTH READING, because it is the comparison
   that decided the payer.  A wrapper is a +1-word payer, so the body to sweep
   it on is one word SHORT -- and the pair grid produced a NEW one with a clean
   census (`lim++; lim--;' before `cc = ...', 773/103, `lui' 57/57, no alien
   mnemonic, `nop' already back to parity).  4124 cells over 129 statements x
   (one `do'-`while (0)' + the duplicated arm over 31 locals) later, its floor
   is **774/103, TWO ROWS WORSE THAN THE CAST**.  `break;' statements were
   excluded from the `do'-`while (0)' form, where a `break' would leave the
   wrapper instead of the enclosing loop.
   THE CAST SWEEP'S OWN FLOOR FAILS A TEST ITS SWEEP DOES NOT APPLY -- AND FOR
   A FOURTH KIND OF REASON.  Visits 7 and 8 rejected three sweep floors on the
   CENSUS (a `subu', a 58th `lui', an `or').  This one fails on LEGALITY: its
   best cells are 776/100 and 775/101 and every one of them casts the RHS of
   `cn = &cnt[nxt][((dd + 4) & 7) >> 1];' to `(s8)', `(s16)' or `(u8)' --
   **TRUNCATING A POINTER**.  The next is `(u8)' on the A768 return at
   773/103, which truncates the -1 "not found" sentinel so `if (nxt >= 0)' can
   never be false.  **A cast sweep's floor is SYSTEMATICALLY illegal in a way
   a cancelled-pair sweep's is not, because narrowing is a semantic change and
   a cancelled pair is not.**  Run on visit 8's body the same sweep has a
   word-exact floor of 774/101 at `y = (s8)(idx / *(s32 *)D_8001F660);', whose
   census is CLEAN (`lui' 57/57, no alien) but whose histogram is visit 8's --
   twelve units of mismatch and `nop +1' -- and whose legality rests on `y'
   being at most 3 at run time rather than on the program.  Composed onto the
   visit-9 body it is EXACTLY INERT (774/101), so the two routes to 101 are
   the same row reached differently, and the one taken is the one that does
   not narrow a value.
   **AND THE SWEEP FOUND THE ADOPTED CELL TOO**: `(s16)' on the A768 call is
   775/102 in its own table on visit 8's body, ranked below the illegal cells
   by a row-first ordering.  So the cast axis IS mechanisable; it had simply
   never been swept, and its floor needs a legality screen the way a
   word-exact body needs a census.
   THE ARGUMENT/OPERAND FORM BEHAVES THE SAME WAY AND IS THE ONE THAT MATTERS
   FOR WHAT IS STILL OPEN: 624 cells, 0 non-compiling, and its only sub-base
   cells are `(s8)'/`(s16)' on `cnt[0]' in the func_lo16_8001A768 argument at
   776/100 -- a pointer truncation again.  The useful negative in it is that
   `(s16)' on the `0' arguments of func_800A6DA4 is 773/107, a clean -1-word
   cell at six rows' cost, which is the only payer the axis offers and has no
   winner to spend it on.
   STATEMENT PLACEMENT IS A 20-WAY PLATEAU, NOT A POINT.  20 of the 120 orders
   read 774/102 and the rest 105 or worse; the whole lever is that `i = 4;'
   must sit ABOVE `nxt = (s16)idx;', and `base = D_800E2970_s;' is flat across
   all four of its slots.  So the park's "the `i = 4' move, worth 3 rows" is a
   THRESHOLD like the `pc' relocation and nothing finer is reachable.  The two
   `func_800A6D30' calls were NOT transposed: that would change the RNG
   sequence and is not a placement question.
   ===================================================================
   ROUTE 1 RE-BASED, AND THE TWO-POINTER SPACE THAT REGION 23 ACTUALLY WANTS
   ===================================================================
   ROUTE 1 IS A DIFFERENT CHANGE ON THE NEW UNIT THAN THE PARK RECORDS: it is
   now ONE word short, not two, and FLAT in the number of uses.
       `cb = cnt;' position                      1 use    2 uses   3 uses
       ---------------------------------------  --------  -------  -------
       top of the inner `do' (4 anchors, all)   773/109   773/109  773/109
       the outer `do', after `room = &base[idx]' 774/112  772/163  772/116
       set and NEVER USED                       774/102   --       --
       the `nr < 2' arm                         771/156   --       --
   Its census at 773/109 is `addu +2  lhu -1  lw +1  nop +2  sh -1  sll -2
   sra -2': **REGION 23 IS CLOSED**, exactly as the park says, and the surplus
   `lw' falls from +3 to +1 -- but regions 24/25/26/27 open to +3/-2/-1/-1 and
   it is eight rows behind.  Composed with the cast it is 774/107.
   AND THE TWO-POINTER SPACE IS REFUTED ON PRICE, WHICH MATTERS BECAUSE IT IS
   THE SHAPE REGION 23 ACTUALLY WANTS.  Read off the rows: target word 553 is
   `addiu $s6, $sp, 0x30' and 554 is `addu $s7, $s6, $v1', so the target forms
   `&cnt[0][0]' INSIDE the outer loop and keeps it in a CALLEE-SAVED register,
   then forms `&cnt[idx][0]' from it.  Our build HOISTS `&cnt[0][0]' to the
   loop preheader -- which IS region 23 -- and SPILLS it (`addiu t2,sp,48' +
   `sw t2,160(sp)', which is region 23's entire `addiu +1  sw +1'), then
   RELOADS it at each use (`lw t1,160(sp)', `lw t2,160(sp)'), which is the
   whole-body `lw +3'.  **The park's route 1 only ever varied ONE pointer.**
   Writing BOTH -- `u8 (*cb)[4] = cnt' and `u8 *cr = cb[idx]' -- over three
   `cb' positions x two `cr' positions x four use subsets is **777 to 779
   words and 167 to 317 rows**: the second pointer costs four to six words.
   So the mechanism is read correctly and no C spelling of it is affordable.
   What the residue wants is for the hoisted address to have a SHORTER live
   range, so its priority clears a callee-saved register; neither naming it
   nor referencing it more does that, which is exactly what route 1's
   flatness in the number of uses says.
   ===================================================================
   AND ALL THREE REMAINING REGIONS ARE ONE DIAGNOSIS: `loop.c' CARRIES AN
   INVARIANT OUT OF THE INNER `do' THAT THE TARGET RECOMPUTES INSIDE IT
   ===================================================================
   REGION 23 is `&cnt[0][0]', hoisted to the loop preheader and spilled where
   the target forms it inside the outer loop and keeps it in $s6 (above).
   REGIONS 24 AND 25 ARE THE SAME SHAPE WITH A SIGN EXTENSION.  Candidate
   words 562/563 are `sll a0,a0,0x10' / `sra s6,a0,0x10' -- the `s16'-to-`s32'
   conversion of `y' for the func_lo16_8001A768 argument -- and they sit in
   REGION 24, before the `jal func_lo16_8001A710'.  The target's are words
   581/582, `sll $a2, $t2, 16' / `sra $a2, $a2, 16', in REGION 25, and they
   operate on a value it has just RELOADED NARROW: target 561/562 `sh $a0,
   0x80($sp)' / `sh $a1, 0x78($sp)' spill both halfwords and 575 `lhu $t2,
   0x80($sp)' brings one back.  So the target spills `y' narrow and
   re-extends at the use, we extend once into a callee-saved register and
   `move a2,s6' at the use.  That is region 24's `sh -1  lw +2' and region
   25's `lhu -1  lw +1  sll -1  sra -1' together, and it is the same fault
   class region 26 had before the cast closed it.
   `(s32)y' IS LOOP-INVARIANT IN THE INNER `do', WHICH IS WHY IT IS HOISTED,
   AND DE-INVARIANTING IT IS MEASURED AND CATASTROPHIC.  `loop_invariant_p'
   refuses to move anything whose source register is SET inside the loop, so a
   cancelled pair on `y' inside the inner `do' would stop the hoist -- and the
   two-sided grid measured exactly that at every anchor in the loop:
       `y++; y--;' anchor inside the inner `do'     words / rows
       -----------------------------------------   ------------
       before `cc = &cnt[idx][...]'                  780 / 285
       before the func_lo16_8001A768 call            781 / 271
       before `cn = &cnt[nxt][...]'                  776 / 122
       anywhere in the `if (nxt >= 0)' tail          779 / 269
       before `i--' / `d = (d + 2) & 6'              780 / 272
   five to seven words LONG and 20 to 220 rows worse, because the same set
   also de-invariants the `y * (0x40 / D_8001F664)' arithmetic and the arm
   test.  The park's route 2 (`y' recomputed inside the inner `do', 782/281)
   is the explicit form of the same thing and is already refuted.  **So the
   mechanism behind the whole remaining residue is read and BOTH source-level
   handles on it -- naming the value, and giving it a second set -- are priced
   and unaffordable.  What is not tried is reaching `move_movables' any other
   way.**
   ===================================================================
   VISIT 8, 2026-12-02 -- THE UNIT CHANGED UNDER THIS VISIT, AND THE BODY IS
   774/102 ON TWO AXES NO TOOL SEARCHES
   ===================================================================
   READ THIS FIRST: EVERY FIGURE IN THIS PARK ABOVE THIS SECTION IS SCOPED TO
   A UNIT THAT NO LONGER EXISTS.  Commit 6de4cb1d landed `func_lo16_8001A768'
   as
       s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4,
                              s32 n, s16 k)
   where this park's declaration block said `s16 func_lo16_8001A768(s16 *,
   s16, s16, s8 *, u8 *, s32, s16);' -- a different return width and a
   POINTER where the landed definition takes an `s32'.  `parksplice' now DROPS
   that line (the park's declaration has been deleted, since keeping a wrong
   prototype is a landing hazard), the carve loop's call compiles against the
   landed prototype, and the committed park body measures **773 words / 109
   rows** -- one word SHORT and two rows worse.  Everything visit 8 measured
   before that landing was on the old context; those figures are kept below
   under OLD-UNIT FIGURES because they are what establish the two new axes,
   and every one of them was RE-MEASURED on the new unit afterwards.
   LIVE BODY ON THE UNIT AS IT STANDS: 774 words, 774 target, 102 ALIGNED
   ROWS.  Four changes against the committed body:
       words / rows   change
       ------------   -------------------------------------------------
       773 / 109      committed, re-measured on the NEW unit
       773 / 106      + `s8 *pc' moved BELOW `s32 lim'    DECLARATION ORDER
       772 / 101      + a fresh `q2' for the DC34 tail loop    NAME SPLIT
       773 / 100      + a `do'-`while (0)' on the `lim' pair   PAYER 1
       774 / 102      + visit 6's `ncc' hoist DROPPED          PAYER 2  LIVE
   VERIFIED FROM A PRISTINE SPLICE at the start and the end.  On the way in
   (before the landing) `parksplice' read 774 words / 107 aligned differences;
   after it, 773/109.  The final body in the REAL UNIT -> 774 words, 102
   aligned differences; `ovlverify' -> target 774, candidate 774; `relcand' ok
   (0 mismatch); 57 `lui' decoded from opcode 0x0F against the target's 57.
   ===================================================================
   WHY 102 AND NOT THE 100 THIS VISIT ALSO MEASURED -- THE CENSUS
   ===================================================================
   THE SECOND WORD-PAYER WAS A CHOICE AMONG FIVE CELLS AND THE ROW COUNT
   PICKED THE WRONG ONE.  All five are word-exact on the new unit with the
   `pc' relocation, the `q2' split and the `lim' wrapper already in place;
   what differs is only the second payer.  Decoded from the 32-bit words
   inside the function's symbol range, candidate against target:
       second payer                            words/rows  subu  addu  lui
       -------------------------------------   ----------  ----  ----  ---
       TARGET                                     774        0    84    57
       drop visit 6's `ncc' hoist      <- LIVE    774/102    0    86    57
       an empty `do'-`while (0)'                  774/102    0    86    57
       a wrapper on the four `D_8001F6A8' stores  774/102    0    86    57
       a duplicated `if (dd)' arm on              774/101    0    86  **58**
         `r = func_800A6D30();'                              REJECTED
       an `s32 one' carrier on the `*cn' store    774/100  **1**  86    57
                                                           NOT TAKEN
   **THE 774/100 CELL IS TWO ROWS BETTER AND IT IS NOT TAKEN.**  `*cn = nr -
   one' is emitted as a `subu', and the target has NO `subu' ANYWHERE in this
   function -- it spells the same decrement `addiu ...,-1'.  At zero aligned
   rows every opcode must match, so an opcode class the target has nowhere is
   a word that can NEVER match: a known-wrong instruction rather than an
   unexplained row.  That is this park's own precedent -- VISIT 7 deleted the
   `cn' pair at EQUAL rows precisely because it carried the body's only `or',
   and recorded it as a shape improvement.  Every 99/100-row spelling of that
   carrier emits the `subu'; the one spelling that does not (`one = -1;
   *cn = nr + one;') was two rows worse again.
   **THE 774/101 CELL IS REJECTED FOR A DIFFERENT REASON AND THE DISTINCTION
   MATTERS**: its opcode classes are all ones the target has, but it has 58
   `lui' against 57, i.e. it DELETES an address materialisation the target
   performs.  On a body word-exact by compensation the relocation census is
   the hard constraint and the row count only a proxy, so a row bought by
   losing census is a debt.  It was also the best cell the wrapper sweep
   found, which is the warning worth carrying: a sweep's floor cell can fail
   a test the sweep does not apply.
   THE LIVE BODY PAYS ITS WORD WITH A `nop' -- 75 against the target's 74 --
   which is an extra instance of a class the target HAS, and it is the only
   one of the three 774/102 spellings that also REMOVES devices rather than
   adding one (see below), so it is the cleanest of three cells that are
   otherwise byte-identical on the histogram.
   AND DROPPING THE HOIST PAYS A THIRD TIME, IN STRUCTURE.  Visit 6 added the
   `*cc' load hoist in `u8 ncc' to BALANCE region 27; dropping it CLOSES
   region 27 outright, takes the opcode-class row count from 10 to 8, and
   leaves `ncc' with no reference but the `if (y)' arm's cancelled pair.  That
   pair then measures EXACTLY INERT (774/102 either way), so it and
   `u8 ncc;' are both deleted -- **which removes the park's only
   uninitialised-read device.**  The live body now has no local that is read
   before it is assigned on any path.
   ===================================================================
   DECLARATION ORDER, THE FIRST SWEEP OF IT ON THIS PARK: 3 ROWS
   ===================================================================
   THE PRECONDITION IS MET, BUT **NOT FOR THE REASON THIS SECTION ORIGINALLY
   GAVE, AND THE WRONG REASON WAS ASSERTED TWICE.**  This paragraph used to
   read `Spilling reg 9.', `Spilling reg 10.' and `Spilling reg 65.' in the
   `.greg' as THREE SLOTS SPILLING.  It is not: each triple follows
   `;; Need 2 regs of class GR_REGS', `;; Need 1 reg of class LO_REG' and
   `;; Need 1 reg of class MD_REGS', and 9, 10 and 65 are HARD registers
   ($t1, $t2, $lo), all three below FIRST_PSEUDO_REGISTER (80 here), so they
   cannot be pseudos.  There is NO `Register N now on stack.' line anywhere
   in the dump -- 0 in `greg', 0 in `lreg'.  That is reload CHOOSING its
   reload registers.
   The precondition is nevertheless met, from the right line: `alter_reg'
   hands out ELEVEN stack slots in this function (0x78, 0x80, 0x88, 0x8C,
   0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xA8), and the five declared locals
   with no `Register N in ...' disposition -- `x', `y', `g', `lim' and `pc' --
   are the quantities global_alloc failed to place.  `alter_reg' walks the
   pseudos in CREATION order and `allocno_compare' (global.c:587) breaks a
   priority tie on the allocno INDEX, which is that same order.  Reordering
   uninitialised block-scope declarations cannot change what the function
   computes, so there is nothing to gate and no device to price.
   **AND THE SWEEP BELOW IS A REAL FIXED POINT THAT CANNOT REACH THE BIGGEST
   SLOT FAULT IN THIS FUNCTION.**  Stack slot offset is strictly monotone in
   pseudo number (`reload1.c:759'), so permuting this list only redistributes
   pseudo numbers within the declared range -- it can never carry a declared
   local across a BODY TEMP.  Declaration SCOPE can, and that is the twelve
   rows 774/101 -> 774/89.  See the superseded comment above `s32 nr'.
   THE SWEEP, over single relocations AND transpositions, to a fixed point:
       body / unit                 round   cells   result
       -------------------------   -----   -----   -----------------------
       774/107, OLD unit               0    1584   TAKE `pc' 10 -> 21, 104
       774/104, OLD unit               1    1584   FIXED POINT
       773/109, NEW unit               0    1584   TAKE `pc' 10 -> 21, 106
       774/102, NEW unit (the LIVE)    0    1584   FIXED POINT
       774/100, NEW unit               0    1785   FIXED POINT
   Every cell measured, 0 non-compiling, a canary re-read every 256 cells and
   at the end of every round.  **IT IS A THRESHOLD, NOT A POINT, exactly as
   the sibling park's was, and it survived the unit change unchanged.**  On
   the old unit thirty-seven word-exact cells beat 107 and every one read
   774/104; on the new unit 1519 cells land on 773 words and the best is the
   same relocation at 106:
       cell                                       OLD unit     NEW unit
       ----------------------------------------   ----------   ----------
       `s8 *pc' to ANY slot from 21 to 33         774 / 104    773 / 106
       `s32 lim' up to any slot from 5 to 10      774 / 104    773 / 106
       `lim' transposed with g, room, base, rc    774 / 104    773 / 106
       `pc' transposed with nr, i, j, idx, nxt    774 / 104    773 / 106
       `s16 y' up to slot 1                       774 / 127
       `s8 fl[0x10]' down to slots 2..9           772 / 229
   -- so the lever is that `pc' sits BELOW the `s32' group and nothing finer.
   The old unit's round 1 best cells were ties from relocating
   `u8 cnt[0x10][4]', which is the aggregate-slot half of the same mechanism
   surfacing as a tie; and moving the `fl' array off the front of the block is
   -2 words at 229 rows, so aggregate slot order IS reachable from C and ours
   is nowhere near the target's.  It also ran on both route-1 bodies, paying
   the same 3 to 4 rows through the same relocation (774/111 -> 774/108,
   774/115 -> 774/112).
   ===================================================================
   THE NAME SPLIT -- A NEW AXIS, 5 ROWS FOR A WORD, AND ORTHOGONAL TO THE
   WHOLE PERMUTER SPACE
   ===================================================================
   `q' HAD THREE DISJOINT LIVE REGIONS and one allocno spanned all three: the
   `nr < 2' fallback, the DC34 tail loop and the counting loop.  A FRESH
   one-set name in the DC34 loop gives `local-alloc.c:470-474' its
   `reg_n_deaths == 1' and hands `global_alloc' two quantities instead of one.
   Five rows, one word short, on both units.
       split                                       OLD unit     NEW unit
       -----------------------------------------   ----------   ---------
       fresh `q2' in the DC34 tail loop  <- KEPT    773 /  99   772 / 101
       fresh `q3' in the counting loop instead      773 /  99
       BOTH loops split                             773 /  99
       fresh `qf' in the `nr < 2' fallback          774 / 105
       that `qf' crossed with `q2'                  773 /  99
       fresh `rf' for `room' in the placement       767 / 201
       fresh `rca' at the first `rc' site           770 / 181
       fresh `nj' for `nxt = j;'                    773 / 169
       fresh `i2' in the DC34 loop                  774 / 104   inert
       fresh `i3' in the counting loop              774 / 110
       a fresh one-set `qd' in the 2nd double loop  774 / 104   inert
   **SO IT SATURATES AT ONE SPLIT AND IT IS ONE WORD, NOT TWO** -- both loops
   split is the same figure, so do not stack them.  `partsweep' cannot reach
   this at all: by design it MERGES sites holding one value and never splits a
   name, which is the mirror the brief records as closing 42 rows elsewhere.
   AND IT IS ORTHOGONAL TO EVERYTHING THE PERMUTER CAN PROPOSE.  All 64 finds
   of the 774/104 run were printed through the permuter's own pycparser
   printer, had the split applied to the printed text and were re-measured:
   **minus one word and minus five rows in all 64 cases, 0 anchor failures.**
   That is what turned the run's rejected +1-word cluster into payers:
       find        as found     with `q2'   what it is
       ---------   ----------   ---------   -------------------------------
       4715-2      775 / 104    774 /  99   `one = 1; *cn = nr - one'  subu
       4860-1      775 / 104    774 /  99   `lim = y; if (lim)'  ILLEGAL
       4800-3      775 / 105    774 / 100   `do'-`while (0)' on `lim'  LIVE
       4590-1      775 / 106    774 / 101   an empty `do'-`while (0)'
       4650-1      775 / 106    774 / 101
       4770-1      775 / 107    774 / 102   a wrapper on the four-store block
       4790-1      775 / 107    774 / 102   `(unsigned)' on the `idx' seed
       4810-1/2    775 / 107    774 / 102
       4600-1      775 / 108    774 / 103
       4780-1      775 / 109    774 / 104
       4425-1      775 / 114    774 / 109
   The live body's `lim' wrapper is row three of that table; its second payer
   is not in it at all, because dropping an existing device is outside the
   permuter's space as much as it is outside every sweep's.
   ===================================================================
   VISIT 8's ROW CLASSES, REGIONS AND LEAVE-ONE-OUT
   ===================================================================
       class                      116   109   107   104   100(new)  102(LIVE)
       ------------------------   ---   ---   ---   ---   -------   -------
       register-only               42    42    41    41        39        37
       immediate/displacement      33    27    28    28        23        23
       opcode                       9    10    10    10        10         8
       position (insert/delete)    32    30    28    25        28        34
       independent                105   103   101    98        96        98
       branch displacements        11     6     6     6         4         4
   **THE OPCODE CLASS IS THE ONE TO WATCH AND IT IS THE LOWEST IT HAS EVER
   BEEN**: 8 rows against 10 on every body since the 127 one.  The 102 body
   trades 6 position rows for 2 register and 2 opcode rows against the 100
   one, which is the shape the census argument predicts.
   REGIONS of the LIVE body, each stream cut at its OWN `jal' indices.
   **REGION 27 IS CLOSED** -- the first body in this park with regions 8, 26's
   partner and 27 all absent at once:
       whole body   addu +2  lhu -1  lw +3  nop +1  sh -1  sll -2  sra -2
       region 23    +2   addiu +1  sw +1
       region 24    +0   addiu -1  lw +2  nop +1  sh -1  sw -1
       region 25    -1   addu +1  lhu -1  lw +1  sll -1  sra -1
       region 26    -1   addu +1  sll -1  sra -1
   LEAVE-ONE-OUT ON THE LIVE 774/102 BODY -- every inherited device still pays
   and the two new changes are a two-sided pair:
       dropped                      on the live body
       --------------------------   ---------------------------------
       the `do'-`while (0)'         774 / 114   (worth 12)
       the `nn' hoist               774 / 113   (worth 11)
       the `q' pair                 774 / 108   (worth 6)
       the `nr' carrier on `*cn'    774 / 107   (worth 5)
       the `(s16)' cast on `nxt'    774 / 105   (worth 3)
       the `i = 4' move             774 / 105   (worth 3)
       `pm'                         774 / 104   (worth 2)
       the bare `__asm__("")'       774 / 102   INERT -- kept, see the body
       the `q2' SPLIT               775 / 107   one word LONG
       the `lim'-pair WRAPPER       773 / 103   one word SHORT
       RESTORING the `ncc' hoist    775 / 102   one word LONG
       the 16-bit `rh'              773 / 110
       either `nr' pair             765 / 302
       both `nr' pairs              764 / 301
       the `if (y)' arm             775 / 138
   **NOTE WHAT THE `rh' ROW SAYS.**  VISIT 6 recorded `s16 rh' as paying only
   PAIRED with the `ncc' hoist.  With the hoist gone it pays EIGHT ROWS BY
   ITSELF (`s32 rh' is 773/110), so that pairing was a property of the 774/116
   body and not of the width -- the brief's "re-price after the removal, not
   before" in its clearest form, and the body comment is corrected.
   THE ARM CONDITION RE-SWEPT ON THE LIVE BODY, 17 conditions: `if (y)' and
   `if (y == 0)' tie at 774/102, `if (x)' is 774/107 and everything else is
   off-word -- `if (rh)' worst at 765/358.  The arm itself still pays 36 rows.
   ===================================================================
   OLD-UNIT FIGURES -- EVERY SWEEP VISIT 8 RAN BEFORE THE LANDING
   ===================================================================
   These were measured against the pre-6de4cb1d unit, with a standalone that
   reproduced it exactly (774/107 in and 774/99 out, both confirmed against
   the real unit).  They are kept because they are the EVIDENCE for the two
   new axes and for what is closed; read any of them as a claim about the old
   context unless it says otherwise.
     * **THE CANCELLED-PAIR AXIS, CLOSED TWO-SIDEDLY ON TWO BODIES.**  On the
       774/100 body: 206 anchors x 32 names = 6592 single cells with
       `(words, rows)' kept, canary after each of the 32 names, 5697 cells on
       774 words and **not one beats the base**; then 1142 compositions over
       four groups (`+1/-1' 324/323 best 100, `+2/-2' 220/218 best 114,
       `+1/-2' 434/5 best 117, `+2/-1' 164/0).  On the 774/99 body: 6831
       cells, 5858 on 774 words, none beating the base, plus 1170
       compositions whose best word-exact cell is **105, six rows WORSE**.
       The near-miss worth carrying: a `dd' pair immediately above
       `room->unk_0C = 1;' is **776 / 98**, one row better than that body and
       two words long, and no single -2 cell composes it onto 774 -- what it
       wants is a -2-word change from OUTSIDE the pair axis.
     * **A WRAPPER SWEEP, written here because `devsweep' COULD NOT RUN ON
       THIS PARK** (see PARK ROT).  111 wrappable statements x (one
       `do'-`while (0)' + the duplicated arm over 31 locals), run on the
       one-word-short body where a wrapper is a PAYER: 3519 of 3552 cells
       measured, canary held, 330 cells on 774 words.  Its floor was 774/100
       on the old unit and **774/101 on the new one -- and that floor cell is
       the `lui'-58 cell rejected above**, which is the sharpest reason to run
       a census on a sweep's own best answer.  The 33 that did not compile are
       arms over names not in scope at that statement.
     * THE `do'-`while (0)' DEPTH AXIS IS CLOSED.  Depths 0 to 4 on
       `q->unk_00 = 2;': 119/107/107/107/107 on the 107 body,
       116/104/104/104/104 on the 104 body, 123/111/111/111/111 on the
       route-1 body; and depths 1 to 4 of the `lim' wrapper all agree.  Both
       SATURATE at depth 1 -- no peak.
     * THE PERMUTER ON THE 774/104 BODY, 30 minutes at 4 jobs, 77078
       iterations, base 4900 -> best 4425, base confirmed at 774/104 through
       `aligndiff' on the permuter's own `base.c'.  **64 finds, ALL screened on
       words and rows and ALL read as C.  Nothing adoptable as found -- 18 are
       word-exact and the best is a TIE -- and THREE ARE SEMANTICALLY WRONG,
       two of them among the four ties:**
         - `output-4855-1', exactly level with the base, reuses `s16 *pm' as
           the counter pointer, so `*pm = nr - 1' is a 16-bit store into
           `u8 cnt[0x10][4]' and clobbers the neighbour.  The SAME fault the
           brief already records from this park, reached from a different
           angle -- the third time.
         - `output-4860-1' writes `lim = y;' before `if (lim)', and `lim' is
           the enclosing do-while's own counter, so the trip count changes.
           It is ALSO one of the two cells that cross to 774/99, which is
           exactly why the crossing had to be read as C and not as numbers.
         - `output-4835-1' writes `D_8001F6A8[0 * 2] = idx;'.
       Two more ties are legal and merely inert (`output-4820-1' and
       `output-4820-4' assign `d' inside an expression in the FIRST double
       loop, where `d' is dead until `d = func_800A6D30() & 6;' below), and
       `output-4895-2' adds an empty `if' on a triply-repeated condition.
       **The value of the run was entirely in its REJECTED finds**, 20 of the
       64 being one word long, and the live body's `lim' wrapper is one of
       them.  A numbers-only screen closes this run as a tie.
   ===================================================================
   VISIT 8's ROUTE-1 WORK -- THE 774/115 BODY IS REALLY 774/108, AND THE
   CAST IS A REGRESSION ON IT  (OLD-UNIT FIGURES)
   ===================================================================
   ROUTE 1 REPRODUCES EXACTLY from the park's four-edit recipe: edits 1 to 3
   are 772/113, all four are 774/115, and the region map comes back word for
   word (23 ABSENT, 24 +1, 25 -2, 26 +0, 27 +1, whole body `addu +2  lh -1
   lw +1  nop -1  sh -1').  **BUT THE PARK PRICED IT WITH A DEVICE THAT IS A
   REGRESSION ON IT.**  Leave-one-out on the 774/115 body: dropping the
   `(s16)' cast on `nxt' -- worth 3 rows on the main line -- is **774 / 111**,
   four rows BETTER, with the SAME region map.  With the declaration-order
   relocation on top that is **774 / 108**, so route 1's price against the
   main line was never eight rows:
       route-1 cell                                   words / rows
       ------------------------------------------     ------------
       edits 1-3, cast kept                            772 / 113
       all four edits, cast kept (the park's cell)      774 / 115
       all four edits, CAST DROPPED                    774 / 111
       edits 1-3, cast dropped                         772 / 109
       the same with the `pc' relocation               772 / 106
       all four edits, cast dropped, `pc' relocated    774 / 108
       all four edits, cast kept, `pc' relocated       774 / 112
   AND THE PAIR AXIS IS CLOSED ON THE ROUTE-1 BODY TOO.  A two-sided sweep on
   the 772/109 body -- 207 anchors x 32 names, 6417 of 6624 cells measured,
   canary re-read after each of the 32 names and 772/109 every time -- gives a
   best WORD-EXACT cell of **774 / 110**: a `dd' pair at a DIFFERENT anchor
   from the one the recipe uses, one row better than the recipe's 774/111.
   There is also a 773/108 cluster one word short.  So no single cancelled
   pair brings route 1 below 110, and the recipe's own `dd' pair is one row
   off the best pair available on that body.
   ROUTES 2 AND 4 ARE STILL REFUTED ON PRICE, re-measured on BOTH the 774/104
   body and the dord'd route-1 body -- the first time either has been priced
   on a route-1 base:
       spelling                             on 774/104   on route-1 774/108
       ----------------------------------   ----------   ------------------
       `if (y)' -> `if (idx >= cols)'       778 / 128    778 / 145
       `y' recomputed inside the inner do   782 / 281    782 / 125
       fresh `s16 ya = y' passed instead    780 / 281    780 / 119
       `pz = &y' -- `y' forced to memory    753 / 336    753 / 323
       route 4: `pz = (s16 *)&room'         778 / 158    778 / 204
   Every spelling is between four and twenty-one words off.  Note that the ROW
   costs collapse on the route-1 base (281 -> 119) while the WORD costs do not
   move at all, which is the clean form of "refuted on price": the allocation
   argument is right and the materialisations are unaffordable.
   ===================================================================
   PARK ROT -- TWICE OVER: THE UNIT'S PROTOTYPE, AND THE FIVE TOOL SWEEPS
   ===================================================================
   FIRST, THE ONE THAT COST A WORD.  Commit 6de4cb1d landed
   `func_lo16_8001A768' as `s32 func_lo16_8001A768(s16 *p, s32 x, s32 y,
   s8 *map, s32 arg4, s32 n, s16 k)'.  This park declared it
   `s16 func_lo16_8001A768(s16 *, s16, s16, s8 *, u8 *, s32, s16);' --
   different return width and a POINTER where the landed definition takes an
   `s32' -- and `parksplice' now drops the park's line, so the carve loop's
   call compiles against the landed prototype.  **That is one word and two
   rows: the committed body goes from 774/107 to 773/109.**  The park's own
   declaration is now unusable and the body must carry TWO word-payers.
   The lesson for the next park in this unit: a sibling landing can change
   this function's word count through nothing but a prototype, so re-measure
   the committed body from a pristine splice BEFORE trusting the top block --
   which is what caught it here, on the closing verification rather than the
   opening one.
   SECOND, AND IT IS WHY THIS VISIT WROTE ITS OWN SWEEPS.  The same landing
   gave the unit the park's four `void' prototypes as well, so the park's
   declaration block now contributes exactly one line to the unit:
   `extern s32 D_8001F664;'  That line is spliced BELOW the unit's top
   declaration block -- there is only one placement candidate, so `--alt' does
   not help -- and `onefunc.py' keeps only the top block, so the standalone it
   writes does not compile:
       one/ovl_dng_lo16.c:384: `D_8001F664' undeclared (first use this
       function)
   `refsweep', `devsweep', `stmtsweep', `widthsweep' and `partsweep' all build
   that standalone and fall back to a 25-second whole-unit splice per
   candidate when it disagrees, which is 45 hours for one `refsweep' round.
   And `devsweep' does not even say so: its "NOT using it" branch at
   `devsweep.py:282' has five format specifiers and four arguments, so it dies
   with `TypeError: not enough arguments for format string' instead of
   printing the mismatch.  **A fix belongs in `tools/', so it was reported and
   not applied here**; it is fixed in 5da5e79a, along with a third instance of
   the same fault in `stmtsweep.py' that an AST audit of every sweep's format
   strings turned up.  The workaround this visit used while the sweeps were
   unusable is to carry the missing declarations by hand in the standalone's
   preamble, which reproduces the unit exactly -- 774/107 in and 774/99 out on
   the old unit, 773/109 in and 774/102 out on the new one, each confirmed
   against the real unit.
   *** AND THE STANDALONE FAILURE IS ALREADY GONE, FIXED BY THE SAME LANDING
   THAT CAUSED THE OTHER HALF OF THIS SECTION.  `func_lo16_8001A768''s landing
   also put `extern s32 D_8001F664;' into the unit's own top declaration block
   (csrc/ovl_dng_lo16.c:527), which is exactly the block `onefunc.py' keeps.
   `parksplice' now drops FIVE of the park's declarations including that
   extern, the standalone compiles, and all five sweeps print `standalone
   agrees (102 rows, 774 words)'.  Verified by running them on the live body:
       sweep        on the LIVE 774/102 body
       ----------   --------------------------------------------------
       stmtsweep    base 102, **0 movable assignments**, no safe move helps
       widthsweep   base 102, skipping `fl' and `dd' (addresses taken),
                    no width change helps
       partsweep    base 102, three expression groups (`&D_800E2970_s[idx]'
                    over rc/room, `0' over i/nr, `D_800E2970_s' over
                    base/q), no partition helps
       devsweep     base 102, 2 devices already in the body, 116 statements
                    / 29 names -> 3480 candidates a round, `final 102 rows,
                    774/774', **no wrapper helps**
       refsweep     base 102, 29 names / 6478 insertion points, and round 0
                    FOUND A CELL -- see below, it is REJECTED ON SHAPE
   So the park is NOT blocked on tooling any more, and the figure to quote for
   the standalone is 774/102 on both paths.  Four of the five sweeps are clean
   negatives on the live body. ***
   *** AND `refsweep's FIND IS THE THIRD CELL THIS VISIT REJECTED ON A TEST
   ITS OWN SWEEP DOES NOT APPLY -- AND IT IS THE `or' VISIT 7 DELETED, COMING
   BACK.**  Round 0 of 6478 insertion points reports `101 rows, 774 words' for
   `cn++; cn--;' immediately after `cn = &cnt[nxt][...]'.  Re-measured by
   hand: 774/101, one row better than the live body.  Censused:
       body                  words/rows   subu   addu   or    lui
       -------------------   ----------   ----   ----   ---   ---
       TARGET                     774       0     84     0     57
       LIVE                   774 / 102     0     86     0     57
       `refsweep' round 0     774 / 101     0     85   **1**   57
   **It emits exactly the `or' that VISIT 7 deleted this park's `cn' pair to
   get rid of**, and region 27 -- which the live body CLOSES -- reopens to
   carry it.  The row and the `or' are inseparable: all 31 locals were swept
   as the carrier at that anchor and `cn' is the ONLY one that reads 774/101
   (next best `nxt' 775/105, `lim' 775/107, `dd' 775/106, `cc' 774/110), so
   there is no spelling of that row without the alien mnemonic.
   `refsweep' then TAKES its round-0 cell as the base for round 1, so
   **everything that run prints after round 0 is scoped to a body this park
   rejects and its `final' figure is not usable here.**
   So three different searches each beat the live body by a row or two and
   each fails one of the two shape tests: the permuter's payer by a `subu',
   the wrapper sweep's floor cell by a 58th `lui', and `refsweep's round 0 by
   an `or'.  That is the strongest form of the rule this park has produced:
   **on a word-exact body, run the census and the alien-mnemonic check on a
   sweep's own best answer before adopting it.** ***
   ===================================================================
   VISIT 7, 2026-12-02 -- 109 -> 107, ALL FIVE SWEEPS RE-RUN, A TWO-SIDED
   CANCELLED-PAIR SWEEP, AND THE $s6 DISPUTE RE-PRICED
   ===================================================================
   LIVE BODY: 774 words, 774 target, 107 ALIGNED ROWS.  Three changes against
   the committed 774/109 body, two of them deletions:
       words / rows   change
       ------------   ------------------------------------------------
       774 / 109      committed
       774 / 109      - `cn++; cn--;'      BYTE-IDENTICAL STREAM, deleted
       774 / 109      - `room++; room--;'  BYTE-IDENTICAL STREAM, deleted
       774 / 107      + `ncc++; ncc--;' INSIDE the `if (y)' arm   <-- LIVE
   VERIFIED FROM A PRISTINE SPLICE of committed csrc: `parksplice' -> 774
   words, 109 aligned differences on the way in; the final body -> 774 words,
   107 aligned differences; `ovlverify' -> target 774 words, candidate 774
   words; `relcand' ok (4 data symbols, 31 calls, 0 mismatch).
   THE TWO DELETIONS ARE NOT EQUAL-SCORING, THEY ARE BYTE-IDENTICAL, AND ONE
   OF THEM IMPROVES THE SHAPE.  Both pairs were checked with `aligndiff -v',
   whose output is the whole side-by-side stream, and the diff against the
   109 body is empty for each pair and for both together.  But the `cn' pair
   was the body's only `or':
       region 27 with the `cn' pair     net +0   nop -1  or +1
       region 27 without it             net +0   addu +1  nop -1
       whole body with the pair         addu +1  lhu -1  lw +3  nop -1  or +1
                                        sh -1  sll -1  sra -1
       whole body without it            addu +2  lhu -1  lw +3  nop -1
                                        sh -1  sll -1  sra -1
   -- so the `or v1,v1,v0' that visit 4b recorded as "an ENCODING difference,
   not a word" is simply GONE, and the mnemonic class the target has nowhere
   in this body went with it.  The park's own honest note about the moved
   `if (y)' arm paying one row back as a register-move encoding is now
   obsolete.  A deletion that is byte-identical on the metric can still be
   the right change on the SHAPE test.
   THE `ncc' PAIR, AND THE POSITION IS THE WHOLE LEVER.  `refsweep' round 0
   on the 109 body reported it as the only improvement in 6512 insertion
   points; split out and re-measured by hand:
       position                                     words / rows
       ------------------------------------------   ------------
       inside the `if (y)' then-arm      <-- KEPT    774 / 107
       inside the `else' arm                         774 / 107
       in BOTH arms                                  774 / 107
       two pairs in the then-arm                     774 / 107
       `ncc--; ncc++;'                               774 / 107
       `ncc += 1; ncc -= 1;'                         774 / 107
       ABOVE the arm, next to `ncc = *cc;'           774 / 109   inert
       BELOW the arm, next to `*cc = ncc - 1;'       774 / 109   inert
   **IT IS NOT A REFERENCE COUNT ON `ncc', BECAUSE THE SAME FOUR REFERENCES
   TWO LINES HIGHER BUY NOTHING.**  The arm is a conditional block, so the
   references inside it are weighted where the ones outside are not -- the
   do-while lever's weighting, reached without a do-while.  And the NAME is
   the measurement, exactly as visit 5 found for the `nr' carrier: at this
   anchor TWENTY-TWO of the body's locals are EXACTLY INERT (774/109) and
   only `ncc' pays.  The full column, from the two-sided sweep below:
       ncc 774/107   x g room rc q pc qq cn pm rn cx cy nr i j nn mm rx ry
                     rw rh r  all 774/109   dd 775/110   lim 776/116
       d 776/117     cc 774/143   nxt 774/158..778/162   y 780/275
       base 773/284  idx 780/306
   `ncc' IS THE LOCAL VISIT 6 CREATED.  The four sweeps that came back empty
   on the 149, 140, 130 and 127 bodies had never seen it, which is the whole
   reason this re-run was not a repeat.
   ROW CLASSES AT 774 / 107, from `aligndiff --breakdown':
       class                      127   119   116   109   107
       ------------------------   ---   ---   ---   ---   ---
       register-only               46    42    42    42    41
       immediate/displacement      32    32    33    27    28
       opcode                       9     7     9    10    10
       position (insert/delete)    40    38    32    30    28
       independent                116   108   105   103   101
       branch displacements        11    11    11     6     6
   THE REGION MAP AT 107, cut with each stream at its OWN `jal' indices.
   Region 8 and region 27 stay closed and the whole residue is the 23/24/25
   cluster, which nets ZERO WORDS:
       WHOLE   +0   addu +2  lhu -1  lw +3  nop -1  sh -1  sll -1  sra -1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1  lw +2  sh -1  sw -1
       region 25   -1   addu +1  lhu -1  lw +1  sll -1  sra -1
       region 27   +0   addu +1  nop -1
   LEAVE-ONE-OUT ON THE 107 BODY.  Every inherited device still pays except
   the two that were deleted, and the table is printed against this body
   because the allocation has moved since visit 6 printed it against 109:
       dropped                      on 107
       --------------------------   ---------------------------------
       the `nn' hoist               774 / 118   (worth 11)
       the `do { } while (0)'       774 / 119   (worth 12)
       the `lim' pair               774 / 117   (worth 10)
       the `q' pair                 774 / 113   (worth 6)
       the `nr' carrier on `*cn'    774 / 112   (worth 5)
       the `i = 4' move             774 / 110   (worth 3)
       the `(s16)' cast on `nxt'    774 / 110   (worth 3)
       the `ncc' pair               774 / 109   (worth 2)
       `pm'                         774 / 109   (worth 2)
       the `room' pair              774 / 107   INERT -- DELETED
       the bare `__asm__("")'       774 / 107   INERT -- see the body note
       the `ncc' hoist              775 / 109
       the 16-bit `rh'              773 / 115
       either `nr' pair             765 / 307
       both `nr' pairs              764 / 306
       the `if (y)' arm             776 / 147
   THE BARE `__asm__("")' IS NOW INERT TOO AND IT IS KEPT ANYWAY.  Removing
   it is byte-identical at 774/107, but visit 1 records that removing it was
   worth MINUS 52 WORDS (738 against 790) because cross-jumping then merged
   about fifty insns of the two `rc->unk_00'/`rc->unk_02' copies.  The cliff
   has not been proved gone, only proved not to fire on THIS allocation, so
   the statement stays as a guard with that reading written next to it.  It is
   flagged for a decision rather than deleted.
   ===================================================================
   VISIT 7's SWEEP STATUS -- ALL FIVE RE-RUN, AND ONE OF THEM PAID
   ===================================================================
   THE FOUR SUCCESSIVE NEGATIVES DID NOT PREDICT THIS ONE.  The sweeps were
   complete negatives on the 149, 140, 130 and 127 bodies; on the 109 body
   `refsweep' found the only improvement in the park's last two visits that a
   tool found by itself.  Each sweep printed `standalone agrees' and its own
   base before anything was read off it, each ran with its own `AZURE_SCRATCH'
   and `TMPDIR', and a base canary was measured between every pair:
     * `refsweep'   -- base 109 rows, 774/774, 29 names / 6512 insertion
       points.  Round 0: `ncc++/--' before `rn = &base[nxt];' at 107 rows,
       774 words, which it then VERIFIED against the real unit at 107 rows
       774/774.  Round 1, swept from the 107 body, found nothing; `final 107
       rows, 774/774'.  For the second time in this park `refsweep's final
       answer is usable as given, and it is the only sweep that has ever paid
       here.
     * `devsweep'   -- base 107 rows, 774/774, 1 device already in the body,
       134 statements / 31 names -> 4288 candidates a round.  `final 107 rows,
       774/774', **no wrapper helps**.  No uninitialised-condition basin this
       time, which is the first body of this park where its round-0 best was
       not a different program.
     * `stmtsweep'  -- base 107 rows, 774/774, **0 movable assignments**, "no
       safe move helps".  Fourth body in a row with zero.
     * `widthsweep' -- base 107 rows, 774/774, skipping `fl' and `dd' because
       their addresses are taken.  **No width change helps** -- and note it no
       longer proposes anything on `rh', which is now `s16'.
     * `partsweep'  -- base 107 rows, 774/774, THREE expression groups
       (`&D_800E2970_s[idx]' over rc and room, `0' over i and nr,
       `D_800E2970_s' over base and q), **no partition helps**.  The `% N'
       group is still absent, as it has been since the update was split.
   Every canary between them read 774 words / 107 aligned differences.
   ===================================================================
   VISIT 7's TWO-SIDED CANCELLED-PAIR SWEEP -- THE AXIS IS CLOSED, TWICE
   ===================================================================
   WHY IT WAS RUN AT ALL: `refsweep' accepts only word-exact SINGLE
   insertions, and BOTH of this park's last two landings were pairs of
   off-word halves, so its 6512 points can never see such a cell.  The fix is
   to record `(words, rows)' for EVERY cell and then compose across the sign
   of the word gap.  Anchors are LINE INDICES, not unique line texts, so a
   statement that appears twice is swept at both positions and a
   block-opening line is an anchor too -- the same legality rule
   `refsweep's own `positions()' uses, which is why the grid is 189 anchors
   rather than the 101 a unique-text filter gives.
   RUN ON THE 109 BODY: 189 anchors x 31 names = 5859 cells, base 774/109,
   canary re-measured after each of the 31 names and 774/109 all 31 times.
       words   cells   best rows
       -----   -----   --------------------------------------------
       774     5108    107  (`ncc', 4 cells -- THE ONLY SUB-109 CELL
                             IN THE WHOLE GRID, at any word count)
       775      194    110
       776      156    109
       773       91    129
       772       14    126
       771       12    132
   RUN AGAIN ON THE 107 BODY: 5859 cells, base 774/107, canary 774/107 all 31
   times.
       words   cells   best rows
       -----   -----   ---------
       774     5126    107  (nothing beats the base)
       775      229    108
       776      156    108
       773       92    127
       772       14    124
       771       12    130
   THE COMPOSITION STEP, which is the part `refsweep' cannot do.  One
   representative per contiguous anchor run was taken from every `+1' and
   `+2' word cell at 112 rows or better and crossed with EVERY `-1' and `-2'
   word cell.  Clustering by name is what the near-miss clusters actually
   look like here:
     * the `+1' cluster is almost entirely `dd', which is `s16' and costs
       exactly one word for its truncating store wherever the pair goes,
       and its best is 775/108 -- one row better than the base, one word
       long.
     * the `-1' cluster is only two sites -- `y' at the second double loop's
       `func_lo16_8001CE44' call (773/127) and `lim' at the search loop's
       test (773/129) -- and both are twenty rows worse.
     * so unlike visit 6's permuter clusters, the two signs here are NOT in
       different regions holding one word each; the `+1' side is one name's
       width and the `-1' side is two unrelated sites.
       group     compositions   word-exact   best cell
       -------   ------------   ----------   ---------------------------
       +1 / -1           2166         2155   774 / 124
       +2 / -2             56           56   774 / 125
       +1 / -2            399            0   (none lands on 774)
       +2 / -1            304            0   (none lands on 774)
   **SO THE CANCELLED-PAIR AXIS IS CLOSED TWO-SIDEDLY ON THIS BODY: 5859
   single cells and 2925 compositions, and the best word-exact cell anywhere
   in it is the base.**  The canary was 774/107 after every group.  That is a
   much stronger statement than "refsweep came back empty", and it is the
   claim to make before spending another visit on pairs.  `refsweep' was also
   run on the route-1 774/115 body below -- base confirmed at 115 rows
   774/774, 31 names / 6956 insertion points -- and it reports `final 115
   rows, 774/774', no cancelled pair helps, so that body is not reachable
   below 107 by a pair either.
   ===================================================================
   VISIT 7's RE-PRICING OF THE $s6 DISPUTE -- ROUTE 1 IS WORD-EXACT FOR THE
   FIRST TIME, CLOSES REGION 23, AND IS 8 ROWS WORSE
   ===================================================================
   READ THE REGION DUMP FIRST; it says the dispute in nine words.  Region 23,
   candidate 15 words against the target's 13:
       addiu t1,sp,32        |  addiu $t1, $sp, 0x20     (&fl)
       addiu t2,sp,48        |  (nothing)                (&cnt)
       sw    t1,168(sp)      |  (nothing)
   and the tail of region 24:
       addu  s0,t0,v0        |  addu  $s0, $s2, $zero
       lw    t1,160(sp)      |  addiu $s6, $sp, 0x30     (&cnt KEPT in $s6)
       addu  s7,t1,v1        |  addu  $s7, $s6, $v1
       sra   s6,a0,0x10      |  sw    $v1, 0xA0($sp)     (`room' SPILLED)
                             |  sh    $a0, 0x80($sp)     (y stored and re-read)
   -- the candidate materialises TWO stack addresses and spills one, keeps
   `room' in a register and RELOADS the `cnt' base, and gives $s6 to the
   sign-extended `y'.  One allocation decision, zero words.
   ROUTE 1, A NAMED `cnt' BASE WITH A SECOND SET.  `u8 (*cb)[4]' with
   `cb[idx]', `cb[nxt]' and `cb[0]' written through it.  Re-priced on 107,
   and the price depends almost entirely on WHERE THE SET GOES:
       set position                               no pair     WITH pair
       ----------------------------------------   ----------  ----------
       top of the outer `do', 3 uses              778 / 303   778 / 303
       above the inner `do', 3 uses               771 / 120   771 / 120
       top of the inner `do', 3 uses              772 / 113   772 / 113
       top of the inner `do', 2 uses              772 / 113   (not run)
       inside `if (*cc != 0)', 3 uses             778 / 178   (not run)
       only ONE use through it, any of the three   776 / 167   (not run)
       set and NEVER USED                          774 / 107   774 / 107
       `u8 *cr = cnt[idx]' per outer iteration     778 / 276   778 / 276
       `cr = cnt[idx]' inside the inner `do'       774 / 107   (not run)
   **THE CANCELLED PAIR IS EXACTLY INERT IN EVERY ONE OF SIX PLACEMENTS, SO
   ROUTE 1's STATED MECHANISM IS REFUTED BY ROUTE 2's STATED CAUSE.**  The
   park said route 1 would work through `loop.c:804' and that route 2 failed
   because cse deleted the carrier before `loop.c' saw the second set.
   Measured here, `loop.c:804' never fires for route 1 either: every
   `cb'-with-pair cell equals its own no-pair cell to the row.  cse runs
   before loop in this pass order, so a cancelled pair can never reach that
   gate on this body, whatever it is written on.  The two routes now have ONE
   refutation, not two.
   AND THE TWO EXACTLY-INERT CELLS SAY THE NAME IS NOT THE LEVER.  `cb' set
   and never used is 774/107, and `cr = cnt[idx]' recomputed inside the inner
   loop -- which is the shape the park said to preserve, the target's $s7 --
   is ALSO 774/107 with the subscript read off it.  Naming the value at the
   position the target computes it changes nothing.
   BUT THE MECHANISM ITSELF IS REAL, AND COMPOSED BACK TO WORD-EXACT IT IS
   774 / 115.  The 772/113 cell is TWO WORDS SHORT because the named base wins
   a register and the reloads disappear, so it was paired with the two-sided
   sweep's `+1'-word cells:
       772 / 113   `cb = cnt;' at the top of the inner `do', 3 uses
       774 / 115   + a `dd++; dd--;' pair before `cn = &cb[nxt][...]'
       774 / 115   + a `d++; d--;' pair at the same anchor
       774 / 115   + a `d' pair inside the `if (y)' arm instead
       773 / 118   + a `dd' pair AFTER the `cn' assignment
       773 / 118   + a `lim' pair before it
       772 / 162   + an `nxt' pair       776 / 204  + a `cb' pair
       776 / 152   + a `y' pair          776 / 189  + an `idx' pair
   and the 774/115 body is the first word-exact cell route 1 has ever had.
   **REGION 23 IS CLOSED IN IT** and the surplus `lw' falls from +3 to +1:
       body        whole-body histogram
       ---------   ----------------------------------------------------
       774 / 107   addu +2  lhu -1  lw +3  nop -1  sh -1  sll -1  sra -1
       774 / 115   addu +2  lh -1  lw +1  nop -1  sh -1
       774 / 115 regions:  24 +1  `lw +2  sh -1'
                           25 -2  `addu +1  lhu -1  sll -1  sra -2  sw +1'
                           26 +0  `sra +1  sw -1'
                           27 +1  `addu +1  lh -1  lhu +1  lw -1  nop -1
                                   sll +1  sra +1'
   So route 1 is no longer refuted on price: it is refuted on ROWS, 115
   against 107, and it buys the named fault at the cost of opening three
   regions that were clean.  That cell is the park's best lead and the reason
   to keep reading region 23 as the fault: it is the only change ever measured
   on this body that removes the `addiu +1  sw +1'.
   THE 774 / 115 BODY WRITTEN OUT, so visit 8 does not have to re-derive it.
   Four edits to the live body and nothing else:
       1.  add  `u8 (*cb)[4];'  to the declaration block, next to `u8 ncc;'
       2.  `cb = cnt;'  as the FIRST statement of the inner `do', immediately
           above `cc = &cnt[idx][(u16)d >> 1];' and BELOW the `lim' pair
       3.  rewrite the three `cnt' references in the carve loop through it:
               cc = &cb[idx][(u16)d >> 1];
               nxt = func_lo16_8001A768(&dd, x, y, fl, cb[0], 1, idx);
               cn = &cb[nxt][((dd + 4) & 7) >> 1];
       4.  a cancelled pair immediately above that `cn' assignment:
               dd++;
               dd--;
   Edits 1 to 3 alone are 772/113 and edit 4 is the word-exactness.  `d' in
   place of `dd' at edit 4 is the same 774/115, and so is a `d' pair inside
   the `if (y)' arm instead.  Leaving edit 2 above the inner `do' instead of
   inside it is 771/120, and moving it to the top of the outer `do' is
   778/303, so edit 2's position is the whole price.
   ROUTE 2, MAKING `(s16)y' LOSE $s6.  Re-priced on 107 and every spelling is
   long or catastrophically short:
       `s16 ya; ya = y;' above the inner `do', pass `ya'   780 / 281
       the same with `pm = &ya;' so `ya' must be memory    776 / 139
       `pm = &y;' -- `y' itself forced to memory           750 / 291
       `y = idx / cols' recomputed inside the inner `do'   781 / 282
       `y' taken out of the loop entirely (see below)      779 / 136
       `y' kept, the division recomputed at the call       781 / 142
       `if (y)' rewritten as `if (idx >= cols)' alone      778 / 131
       route 1 at the inner `do' crossed with `ya'         775 / 167
   The `if (idx >= *(s32 *)D_8001F660)' rewrite is EXACTLY EQUIVALENT to
   `if (y)' -- `y' is `idx / cols' and cols is positive -- so it is a legal
   way to delete `y's last reference in the carve loop, and it is four words
   long by itself.  Taking `y' out of the loop altogether (that rewrite plus
   `(s16)(idx / cols)' at the call and the assignment deleted) is 779/136.
   Route 2 is refuted on PRICE on this body, not on inertness, which is the
   opposite of what the 130-body table said.
   ROUTE 4, THE SAME DISPUTE FROM THE OTHER END -- MAKE `room' THE MEMORY
   ALLOCNO instead of making the `cnt' base a register one.  The target
   spills `room' to 0xA0($sp); forcing that is between six and eight words:
       `pm = (s16 *)&room;' after `room = &base[idx];'     768 / 190
       the same, and `room->unk_0C' read back through `pm'  770 / 212
       control: `s8 *fp = fl;' named and passed instead     776 / 177
   AND THE DUPLICATED ARM'S CONDITION WAS RE-SWEPT ON 107, because the park's
   table for it was measured on the 130 body.  `if (y)' still stands and it
   has an exact tie:
       if (y)      774 / 107   <-- KEPT      if (y == 0)  774 / 107   tie
       if (x)      774 / 112                 if (g)       778 / 131
       if (lim)    777 / 130                 if (idx)     776 / 135
       if (i)      776 / 135                 if (ncc)     776 / 135
       if (cc)     776 / 135                 if (cn)      776 / 135
       if (room)   776 / 135                 if (*cc)     776 / 135
       if (dd)     776 / 138                 if (nxt)     779 / 138
       if (base)   780 / 141                 if (fl[idx]) 769 / 151
       if (r)      780 / 211                 if (nr)      771 / 318
       if (d)      780 / 271
   and MOVING A NEIGHBOURING STATEMENT INTO BOTH ARMS, which is the position
   the `ncc' pair just paid in, is worse everywhere:
       `*cc = ncc - 1;' into both arms     774 / 111
       `nr = *cn;' into both arms          774 / 111
       `ncc = *cc;' into both arms         775 / 111
       `D_8001F6A8[..*2] = idx;'           776 / 126
       `room->unk_0C = 1;'                 781 / 124
       `cn = &cnt[nxt][...];'              781 / 130
       `*cn = nr - 1;'                     766 / 306
   So the arm interior pays for a CANCELLED PAIR on one particular name and
   for nothing else.
   ===================================================================
   VISIT 6, 2026-12-02 -- 116 -> 109, THE PERMUTER ON THE 116 BODY, AND THE
   PAIR THAT CLOSES REGION 8 AND BALANCES REGION 27
   ===================================================================
   LIVE BODY: 774 words, 774 target, **109 ALIGNED ROWS**.  ONE change
   against the committed 774/116 body, and it is a PAIR -- neither half is
   adoptable alone and each half is a regression on the gate:
       words / rows   change
       ------------   ------------------------------------------------
       774 / 116      committed
       775 / 108      `s16 rh;' instead of `s32 rh;'      (+1 word, -8 rows)
       773 / 117      `ncc = *cc;' hoisted above `if (y)' (-1 word, +1 row)
       774 / 109      BOTH                                      <-- LIVE
   VERIFIED FROM A PRISTINE SPLICE of committed csrc: `parksplice' -> 774
   words, 116 aligned differences on the way in; the final body -> 774 words,
   109 aligned differences; `ovlverify' -> target 774 words, candidate 774
   words; `relcand' ok (4 data symbols, 31 calls, 0 mismatch).
   LEAVE-ONE-OUT ON THE 109 BODY -- every inherited change still pays except
   one, and **the `cn++; cn--;' pair has gone EXACTLY INERT**:
       dropped                      on 109
       --------------------------   ---------------------------------
       the `nr' carrier on `*cn'    774 / 114   (worth 5, unchanged)
       `pm'                         774 / 111   (worth 2, unchanged)
       the `i = 4' move             774 / 112   (worth 3, unchanged)
       the `(s16)' cast on `nxt'    774 / 112   (worth 3, unchanged)
       the `lim' pair               774 / 119   (worth 10, unchanged)
       the `cn' pair                774 / 109   **INERT** (was worth 1)
       the 16-bit `rh'              773 / 117
       the `ncc' hoist              775 / 108
   The `cn' pair is LEFT IN THE BODY because removing it is also 774/109 and
   the minimal change is the one that was measured end to end; it is recorded
   here so the next visit can delete it as a dead device rather than
   re-measuring it as a live one.  Note what it means: the pair was worth 1
   row on the 155 body and the thing it was buying has now been bought by
   something else.
   *** THE TWO HALVES ARE THE PARK'S OWN TWO NAMED SINGLE-WORD FAULTS, AND
   THEY CANCEL AS A PAIR.  See AND THE TWO REMAINING SINGLE WORDS further
   down: region 8 was the target's COPY of `ret + 5' that combine deletes on
   the candidate side, and region 27 was the candidate's `nop' in the `*cc'
   load shadow against the target's `addu'.  The 16-bit `rh' closes region 8,
   the `*cc' hoist balances region 27, and the two words net to zero. ***
   WHY THE FOUR EXPLICIT CARRIERS FOR REGION 8 WERE INERT AND THIS IS NOT.
   Every carrier tried before (`nb', `cy', `cx', `rw') made a SECOND NAME FOR
   THE SAME VALUE, and combine deleted the copy because the two were
   interchangeable.  A 16-bit `rh' has to be STORED truncated, so `ret + 5'
   and `rh' are genuinely two different values and the copy is not a copy any
   more.  That is also exactly why a cast at a USE is inert in every
   combination (774/116 at the definition, at `unk_06', at either call, and
   at all of them together): a cast truncates the READ and creates no second
   value.  **A 16-bit DECLARATION and a 16-bit CAST are not the same change,
   and here the brief's entry runs the other way round from the `nxt' one --
   on `nxt' the cast at the use paid and the declaration was five words long,
   on `rh' the declaration pays and every cast is inert.**
   THE REGION MAP, cut with each stream at its OWN `jal' indices (the method
   reproduces the park's 116 map exactly, which is the check that makes the
   109 one trustworthy):
       region    at 116                  at 109
       ------    ---------------------   ---------------------
          8      -1  `addu -1'           **ABSENT**
         23      +2  `addiu +1  sw +1'   +2  `addiu +1  sw +1'
         24      -1  `addiu -1  lw +2    -1  same
                      sh -1  sw -1'
         25      -1  `addu +1  lhu -1    -1  same
                      lw +1  sll -1
                      sra -1'
         27      +1  `or +1'             **+0**  `nop -1  or +1'
   -- so the five nonzero regions are down to THREE, and the three that are
   left are the 23/24/25 $s6 dispute, which nets zero words and is where
   the remaining share of the rows lives.  Single-change region maps attribute
   it cleanly: `rh' ALONE (775) has region 8 absent, region 27 back at +1 and
   a new `nop -1' in region 31; `ncc' ALONE (773) still has region 8 at -1,
   region 27 already at net 0 and a `nop +1' in region 31.  The two region-31
   `nop' effects cancel in the pair.  THE WHOLE-BODY HISTOGRAM HAS MOVED FOR
   THE FIRST TIME SINCE THE 127 BODY: `addu +1  lhu -1  lw +3  nop -1  or +1
   sh -1  sll -1  sra -1', against the 116/127 body's `lhu -1  lw +3  or +1
   sh -1  sll -1  sra -1'.  The new `addu +1' is region 25's, which region 8
   used to cancel, and the new `nop -1' is region 27's.
   ROW CLASSES AT 774 / 109, from `aligndiff --breakdown', and **the branch
   displacements moved for the first time in four bodies**:
       class                      127   119   116   109
       ------------------------   ---   ---   ---   ---
       register-only               46    42    42    42
       immediate/displacement      32    32    33    27
       opcode                       9     7     9    10
       position (insert/delete)    40    38    32    30
       independent                116   108   105   103
       branch displacements        11    11    11     6
   THE PERMUTER RUN, AND THE RANKING DID NOT MERELY INVERT THIS TIME -- THE
   ADOPTABLE CHANGE WAS NOT IN A SURVIVING FIND AT ALL.  Re-imported from the
   116 body (`permimport --source' on an `onefunc' standalone) and run **30
   minutes** at 4 jobs, which is the long run the park asked for: **base=5145**,
   79336 iterations, 44.1/s, best=4470, **85 finds** (the FIRST of visit 6's
   two runs; the second, on the 109 body, is below and is a clean negative).
   All 85 screened on
   words and rows in under a minute through the standalone path, with the
   permuter's own `base.c' measuring 774/116 first.
       screen of all 85 finds        count
       ---------------------------   -----
       word-exact (774)                19
       word-exact AND under 116         0
       word-exact ties at 116           2
       771..773 words                  26
       775..779 words                  37
       765 / 776 / 777 / 778 outliers   (in the 37)
   **SO THE NUMBERS SCREEN ALONE WOULD HAVE CLOSED THIS RUN AS A NEGATIVE.**
   Both halves of the pair came out of finds that FAILED the gate: three of
   the four best-scoring-by-rows finds in the whole run were 775-word bodies
   at 108, 110 and 111 rows, and all three were `rh' rewrites.  Reading the
   finds that lose a word is what produced the only change in the run.
       find             words / rows   what it is
       --------------   ------------   ----------------------------------
       output-5035-2     775 / 108     `unsigned short rh;'  <- HALF 1
       output-5045-1     775 / 110     the same + a `cc' carrier
       output-5050-2     775 / 111     `nn = rh; if ((s16)nn < 5)'
       output-5050-1     775 / 111     `i = f(...) + 5; rh = i;' -- and `i'
                                       IS LIVE, so this one is also wrong
       output-5110-1     775 / 113     `if (((s16)rh - 1) < (5 - 1))'
       output-4885-2     773 / 117     `u8 new_var = *cc;' hoist  <- HALF 2
       output-5020-1     773 / 117     the same hoist through the dead `nn'
       output-5105-1     773 / 117     `nr = *cn;' moved above the `*cc' store
   -- five independent finds in the `rh' region, every one of them one word
   long, and three independent finds at the `*cc' store, every one of them one
   word short.  **A region that the permuter hits five times from five
   different angles and always one word off the gate is telling you there is a
   pair, not that the region is closed.**
   THE TWO WORD-EXACT TIES AT 116, READ AS C, AND ONE OF THEM IS THE SAME
   WRONG BODY VISIT 5 CAUGHT.  `output-5100-1' **deletes `u8 *cn' and reuses
   the `s16 *pm' as the `cnt' pointer** -- `pm = &cnt[nxt][...]' then
   `nr = *pm; *pm = nr - 1;' -- a 16-bit load and a 16-bit STORE into a
   `u8 cnt[0x10][4]', clobbering the neighbouring counter.  That is
   byte-for-byte visit 5's `output-5235-1', found again, again at exact
   parity with the park it was found on.  **Two runs, two bodies, the same
   wrong program at 774 and the park's own row count.**  `output-5065-2' is
   an embedded `d = 0x40 / D_8001F664' inside the `cy' expression plus a
   `u8 *' carrier on `cn'; SPLIT, both halves are 774/116 and so is the
   combination, i.e. exactly inert, and the embedded assignment to the live
   `d' is a hazard for nothing.
   THE SECOND RUN, ON THE 109 BODY, IS A CLEAN NEGATIVE AND IT CLOSES THE
   AXIS.  Re-imported from the 109 body and run another **30 minutes** at 4
   jobs: **base=4775**, 79731 iterations, 44.3/s, best=4360, **70 finds**,
   with the permuter's own `base.c' measuring 774/109 first.  17 word-exact.
   **NOTHING UNDER 109 ROWS AT ANY WORD COUNT** -- the whole distribution's
   minimum is 109, where the first run's had a 775/108 in it, so there is no
   second pair visible from this body either:
       774 / 109  x2 (ties)    775 / 110  (best one word long)
       774 / 110, 111, 112     773 / 111  (best one word short)
       774 / 112, 113, 113     772 / 112  (best two words short)
       774 / 116 and up        776 / 113   777 / 113   780 / 183
   BOTH TIES READ AS C AND BOTH ARE INERT DEVICES, which is the third and
   fourth tie this park has had to reject by reading rather than by number.
   `output-4770-1' hoists the shift constant into `int new_var = 1;' and
   writes the `cn' subscript as `>> new_var' -- semantically identical, zero
   rows, a device for nothing.  `output-4695-1' embeds
   `cy = 0x40 / D_8001F660' inside the `rx' expression, where `cy' is written
   again a few statements later and read in the marker copies -- a liveness
   hazard, also for zero rows.
   THE WIDTH SWEEP DONE BY HAND ON THE 773-WORD `ncc' BODY -- `rh' IS THE
   UNIQUE DECLARATION NARROWING THAT PAYS AND THE ONLY ONE THAT IS ONE WORD
   LONG, so there is no second pair of this shape to find.  Every local,
   every plausible width, measured on the `ncc' body (773/117 base):
       rh   s32 -> u16     774 / 109   <-- the only word-exact cell
       rh   s32 -> s16     774 / 109   <-- KEPT (makes the cast redundant)
       d    s16 -> u16     773 / 117   inert      nn  s32 -> u16  773 / 117
       rx   s16 -> u16     773 / 117   inert      nn  s32 -> s16  773 / 117
       ry   s16 -> u16     773 / 117   inert      mm  s32 -> u16  773 / 117
       rw   s32 -> u16     773 / 117   inert      mm  s32 -> s16  773 / 117
       rw   s32 -> s16     773 / 117   inert      r   u16 -> u8   773 / 117
       r    u16 -> s16     773 / 117   inert      d   s16 -> s32  773 / 118
       r    u16 -> s32     773 / 119              rx  s16 -> s32  773 / 120
       cx   s16 -> u8      773 / 139              cx  s16 -> u16  773 / 145
       cy   s16 -> u16     773 / 157              ry  s16 -> s32  773 / 170
       j    s32 -> u16     776 / 126              j   s32 -> s16  778 / 132
       lim  s32 -> s16     775 / 162              nxt s32 -> u16  770 / 161
       -- and x, y, nr, i, idx all lose 5 to 300 words at any other width.
   WHAT IS FREE IN THE PAIR AND WHAT IS NOT:
     * `rh' as `u16', `s16' or `unsigned short' are all 774/109; `u32' is
       exactly inert.  `s16' is KEPT because it makes the `(s16)' cast on the
       `rh < 5' test redundant, and dropping that cast is free.  `u16' with
       the cast dropped is an UNSIGNED compare, 772/119, a different program.
     * `ncc's declared width is free -- `s8', `u32' and `s32' are all
       774/109 -- so the carrier is a POSITION lever, not a width lever.  Its
       declaration position is free too.
     * `ncc's LOAD position is free over exactly two places, above or below
       `cn = &cnt[nxt][...]', both 774/109.  Left immediately above the store
       it is 775/108 -- the bare `rh' figure, i.e. the carrier is inert there
       and the HOIST ABOVE THE `if (y)' ARM is the whole lever.
     * The other two spellings of the same word (`nn = *cc' above `cn', and
       `nr = *cn;' moved above the `*cc' store) are each 773/117 too, and
       stacking two of them is still 773/117 -- one word, not two.  With `rh'
       on top, all three give 774/109.  **They are the same word; do not
       stack them.**
   VISIT 2, 2026-12-01: the 36-word gap is CLOSED AND OVERSHOT.  Read the new
   header; most of visit 1's residue table below is now stale and is marked.
   VISIT 2b, 2026-12-01 (same day): the permuter found one more change on the
   committed 774/233 body and it is reconstructed below in plain C.
   774/233 -> **774/204**.
   VISIT 3, 2026-12-01: **THE FORK IS RESOLVED, ALL FOUR WORDS ARE CLOSED,
   AND THE BODY IS WORD-EXACT WITHOUT THE COMPENSATION.**
   *** SUPERSEDED: the body is now **774/149** (visit 3c).  The 183 figure in
   this section is visit 3's hand-work result, which is what the permuter was
   then run on; visit 3b took it to 155 and visit 3c to 149.  Progress across
   the three: 778/176 -> 774/183 -> 774/155 -> 774/149, word-exact from 183
   on and with no compensation in any of them. ***
   BEST (visit 3): **774 candidate words -- WORD-EXACT -- 183 ALIGNED
   differences**, on
   the SHAPE-HONEST (`s16 cx') line.  That is four rows better than visit 2's
   774/187 AND it no longer carries the `s32 cx' compensation, so the two
   marker copies have their `sll 16'/`sra 16' pairs back: the whole-body
   histogram is now `addiu -1  addu +1  lhu -1  lw +3  sh -1  sra -1' with
   **no `nop' imbalance and no `sll' imbalance at all**, against the 774/187
   body's `addu +2  lhu -1  lw +2  nop +2  sll -2  sra -3'.
       778 / 176   the fork body visit 2 recommended  (`s16 cx')
       776 / 193   + `rn = &base[nxt];' assigned EARLY          (-2 words)
       775 / 192   + `__asm__("")' moved ABOVE the EA000 store  (-1 word)
       774 / 186   + ONE cancelled `i++; i--;' in the init loop (-1 word)
       774 / 183   + ONE cancelled `q++; q--;' after the do-while
                                                              <-- LIVE
   The first three are plain C or pure placement; all three are SHAPE fixes
   rather than compensation (each removes an instruction class the target does
   not have); and the rows moved the WRONG way on the first of them -- which is
   why they were taken on the gap and not on the row count, per the brief's
   "rank by gap-to-prize" rule.  Had the row count decided, `rn' would have
   been rejected at 193 and the other three would never have been reachable:
   the two cancelled pairs came out of a `refsweep' run that only existed
   because the body had got to 775 words.
   THE FRAME AND THE WHOLE STACK SLOT LAYOUT MATCH THE TARGET OFFSET FOR
   OFFSET (0xE0, and the same 26 `($sp)' displacements) and all 31 `jal's
   pair with zero offset, so nothing structural is missing.
   ===================================================================
   VISIT 3b, 2026-12-01 -- THE PERMUTER ON THE 774/183 BODY: 183 -> **155**
   ===================================================================
   The 774/183 body was committed (286fbd8c) and then permuted for the first
   time -- base=6445, best=5945, 9288 iterations, 22 finds.  **The find to
   adopt scored THIRTEENTH of 22 by the permuter's own metric** (`output-6335-2',
   6335 against the best 5945) because the best-scoring find is ONE WORD
   SHORT.  That is the two-condition screening rule inverting the permuter's
   ranking again; its own metric is an object diff and does not know about
   words.
   Four changes came out of that run, and ALL FOUR ARE IN THE LIVE BODY.
   Measured one at a time on the committed 774/183 body, then composed, all
   serially with the 183 body interleaved as a canary:
       change                                         alone      composed
       ------------------------------------------     ---------  --------
       (1) drop `q = &D_800E2970_s[idx];' in the
           CE44 double loop, bare subscript twice     774 / 173   (= `+1')
       (2) hoist `(1 << g->unk_14) - 4' into `nn'     774 / 176   774 / 166
       (3) hoist `(1 << g->unk_16) - 4' into `mm'     774 / 178   773 / 158
       (4) the real `nr++' BELOW `room->unk_08 = ...' **775** / 180  774 / 155
   so the four of them are 183 -> **155**, 28 rows, no words.  Reading that
   table is the whole story of the visit:
     * **(1) IS THE PERMUTER'S OWN FIND AND IT IS A NAME DELETED, NOT A DEVICE
       ADDED.**  It is strongly positive alone (-10 rows), unlike visit 2b's
       arm swap which was -37 alone and -29 composed; this one is -10 alone
       and -10 composed, i.e. exactly independent of everything else.
     * **(2) AND (3) ONLY COST A WORD TOGETHER.**  Each is word-exact alone
       (774/176, 774/178) and the PAIR is 773 -- one SHORT -- because the
       second hoist fills region 18's load-shadow `nop'.  Neither a word
       count nor a row count on either one alone predicts that.
     * **(4) IS A REGRESSION ALONE -- 775 words, one LONG -- AND IT IS
       EXACTLY THE WORD (2)+(3) GIVE AWAY.**  So (2), (3) and (4) are ONE
       change in three statements and there is no order in which any two of
       them are word-exact and better.  This is the brief's "changes that only
       pay together" with a measured example on each side in the same body.
     * The three hand-found changes of visit 3 (`rn', the asm move, the two
       cancelled pairs) all survive untouched; (1)..(4) are additive with
       them.
   WHAT (4) IS, MECHANICALLY: the target emits `addiu $s7,$s7,0x1' at
   0x80019EEC -- region 11, AFTER the `jal func_800A6D30' that computes
   `unk_08'.  Above the call the candidate's `nr++' instead lands in region
   10's load shadow, which the target fills with a `nop'.  Moving the ONE real
   increment below the call closes regions 10 AND 11 at once.  The two
   cancelled `nr' pairs must STAY ABOVE the call -- moving the whole group down
   is 774/165 against 774/155 -- so the pairs and the increment are separate
   levers on the same name, which is worth knowing before sweeping either.
   THE PER-REGION HISTOGRAM IS THE CLEANEST IT HAS EVER BEEN: nine nonzero
   regions, down from thirteen, and they cancel in pairs.
       WHOLE   +0   addiu -1  lhu -1  lw +3  nop +1  sh -1  sra -1
       region  3   -1   addu -1       }  the `cnt[i]' giv: the target
       region  4   +1   addiu -1  addu +1  sll +1   }  strength-reduces, the
                                  }  candidate recomputes.  NETS ZERO.
       region  8   -1   addu -1       the `rh' copy the target has
       region 16   +1   sh +1         }  a `sh' placement shift.
       region 17   -1   sh -1         }  NETS ZERO.
       region 23   +2   addiu +1  sw +1          }  the $s6 dispute
       region 24   -1   addiu -1  lw +2  sh -1  sw -1  }  (see below).
       region 25   -1   addu +1  lhu -1  lw +1  sll -1  sra -1  }  NETS ZERO.
       region 27   +1   nop +1        the `*cc' load shadow
   Regions 10, 11, 14 and 18 are now CLEAN -- all four were nonzero at 183.
   THE OTHER 21 FINDS, CLASSIFIED (token diff of each `source.c' against
   `base.c' with the permuter's reformatting and its `asm' spelling folded
   out, so these are semantic changes only).  **Four of the 22 are the SAME
   IDEA at four different strengths** -- the `g->unk_16' hoist -- which is
   what pointed at change (3) and at its untried twin (2):
       output-5945-1   773/171   `nxt' carries `(1 << g->unk_16) - 4'
       output-6395-1   773/180   fresh `int' carries `1 << g->unk_16'
       output-6405-1   773/181   `rx' carries `g->unk_16'
       output-6175-1   774/181   fresh `long' carries `1 << g->unk_16'
   The strength that matters is the CARRIER, not the sub-expression: a FRESH
   name with ONE SET is word-exact where the dead `nxt' costs a word.  On the
   774/173 body the four variants measure
       fresh `nn'  carries `(1 << g->unk_16) - 4'    774 / 168
       fresh `nn'  carries `1 << g->unk_16'          774 / 168
       `nxt'       carries `(1 << g->unk_16) - 4'    773 / 171
       `nxt'       carries `1 << g->unk_16'          773 / 163
   -- and NO find proposed the `g->unk_14' twin at all, which alone is
   774/176 and is the better of the two.  So the permuter found the site and
   hand work found the spelling and the second site.
   The remaining seventeen are genuinely different routes, none adopted:
   `nr' reused as a carrier for `y * cols' (6415-1, 774/178 -- legal, `nr' is
   dead there, but 23 rows worse than (1)); naming `(dd + 4) & 7' (6250-1,
   774/179); three restructurings of `*cc = *cc - 1' through a `new_var' with
   an `if (1)' arm (6240-1, 6390-1, 6400-1); `x = i' and `y = i' cross-value
   merges (6390-2, 6275-1); `room = &base[idx]' and `room->unk_0C = 1' moved
   (6295-1, 6390-3); `i++' moved out of the init loop (6340-1); a chained
   `new_var = q->unk_00 = 2' plus a write to the dead `rx' (6265-1); two empty
   `do { } while (0)' insertions (6200-2, 6435-1); a `char' cast (6200-1); an
   `s32 -> unsigned short' width (6335-1, 775 words); and 6425-1, which is
   change (4) plus three unrelated moves.
   ===================================================================
   VISIT 3c, 2026-12-02 -- THE SWEEPS RE-RUN ON 155: 155 -> **149**
   ===================================================================
   All five sweeps were re-run on the 774/155 body because the allocation had
   moved 28 rows, and three of them were complete negatives while the other
   two each found something SAFE.  Every cell below was split out and
   re-measured by hand on 774/155 with the base interleaved as a canary;
   neither tool's final answer was adopted as given.
       change                                            alone     with the rest
       -----------------------------------------------   --------  -------------
       (C) `cn++; cn--;' after `cn = &cnt[nxt][...]'      774/154   -1 row
       (D) `idx++; idx--;' after the search loop's
           `idx = (idx + 1) % ...'                        774/154   -1 row
       (A) `if (y)' duplicated arm around
           `rn = &base[nxt];'                             774/153   -2 rows
       (B) the `if (y)' arm REMOVED from `*cc = *cc - 1;'
                                        776 words / 164 rows (!)       -2 rows
       ------------------------------------------------------------------------
       (A)+(B) = the arm MOVED, devsweep's answer          774/151
       (C)+(D) = refsweep's answer                         774/153
       all four                                  <- LIVE   774 / 149
   **(B) IS THE INTERESTING ONE AND IT IS A DEVICE RELOCATED, NOT ADDED.**
   Removing the `*cc' duplicated arm on its own is a 2-WORD, 9-ROW
   REGRESSION -- so that device is still doing real work -- yet with the arm
   re-placed on `rn = &base[nxt];' instead, removing it is worth a further 2
   rows.  Having the arm at BOTH sites is 774/151, i.e. **2 rows WORSE than
   having it only at the new site**.  So the four subsets of {A, B} read
   155 / 153 / 164 / 149 and only the full move is right; the tool reported
   it as two separate round finds and either one alone is the wrong answer.
   `if (x)' at the new site instead of `if (y)' is 774/153.
   Both cancelled pairs SATURATE AT ONE (two pairs each also measure 149).
   HONEST NOTE ON THE MOVED ARM'S SHAPE: it makes gcc spell the `rn' copy as
   `or $x, $y, $zero' where the target has `addu $x, $y, $zero' -- region 27
   reads `addu -1 or +1' -- so one of the six rows it buys is paid back as a
   register-move ENCODING difference.  Both are `move' aliases, it is not a
   word, and it is the only `or' in the body.
   PROCESS NOTE, because it cost a parkcheck failure here and the brief's
   existing warning does not name this spelling: **bold markup around a
   NUMBER breaks the header.**  Putting a star-star emphasis immediately
   before a slash closes the comment, and putting one immediately after a
   slash reads as an inner comment opener.  Both happened in this section.  Keep
   scores as plain `774 / 149' inside a park header and run `parkcheck' after
   every header edit -- it caught both.
   Row classes at 774/149: **48 X, 16 +, 18 -, 67 R**.  `R' has fallen
   109 -> 103 -> 94 -> 67 across the four visits, so for the first time the
   register cascade is genuinely shrinking rather than being re-shuffled.
   VERIFIED FROM A PRISTINE SPLICE OF COMMITTED `csrc/' (visit 3c, 2026-12-02):
   `parksplice' -> **774 words, 149 aligned differences**; `ovlverify' ->
   target 774 words, candidate 774 words; `relcand' ok (4 data symbols, 31
   calls, 0 mismatch); `parkcheck' 0 bad; `clang-format' no replacements.
   (Visit 3b's verification, for the record:)
   `parksplice' -> **774 words, 155 aligned differences**; `ovlverify' ->
   target 774 words, candidate 774 words; `relcand' ok (4 data symbols, 31
   calls, 0 mismatch); `parkcheck' 9 parks, 0 bad; `clang-format' no
   replacements.  The visit-2 body was re-verified from the same pristine
   splice at 774/187 FIRST, and the fork body at 778/176, before anything was
   changed -- both reproduced exactly.
   **THE LAST WORD WAS A LOAD-SHADOW `nop' AND IT CLOSED WITH A CANCELLED
   PAIR, NOT WITH A SCHED ARGUMENT.**  THE ONE REMAINING WORD below derives
   it: on the 775-word body the surplus was +3 nops (regions 4, 18, 27) and +2
   in region 23 against -1 in each of regions 8, 10/11, 24 and 25, and because
   the 23/24/25 cluster NETS ZERO WORDS only a nop could be the word.  That
   derivation is what made `refsweep's find believable on sight -- its one
   safe round-0 improvement is a pair in the init loop, which is region 4's
   nop exactly.  **The remaining 183 rows are register assignment and
   instruction order only**: 23/24/25 is the $s6 dispute (worth rows, zero
   words) and regions 18 and 27 still hold one nop each against region 10 and
   region 20 holding one fewer, so the nops now CANCEL instead of summing.
   THE WHOLE 36-WORD GAP CLOSED IN ONE VISIT, IN SEVEN CHANGES:
       738 / 423   park, visit 1
       790 / 390   + bare `__asm__("")' blocking the cross-jump   (+52 words)
       787 / 376   + `room' assigned AFTER the 80017668 call       (-3)
       778 / 286   + TWO cancelled `nr++; nr--;' pairs            (-9)
       778 / 278   + `s16 rx' and `s16 ry' (they only pay as a PAIR)
       774 / 283   + `s32 cx' (COMPENSATION -- word-exact, 5 rows worse)
       774 / 251   + `s16 x; s16 y;' DECLARED ABOVE THE POINTERS
                     (frame 0xD8 -> 0xE0, slot layout now exact, -32 rows)
       774 / 244   + bare `do { q->unk_00 = 2; } while (0);'  (-7 rows)
       774 / 233   + `if (y)' duplicated arm on `*cc = *cc - 1;' (-11 rows)
       774 / 204   + THE `if (i > 0)' ARMS SWAPPED, condition negated (-29)
       774 / 203   + `s16 d' instead of `s32 d'                     (-1)
       774 / 197   + ONE cancelled `room++; room--;' pair           (-6)
       774 / 187   + ONE cancelled `lim++; lim--;' pair             (-10)
   SO: 36 words SHORT and 423 rows IN, WORD-EXACT AND 197 ROWS OUT -- the
   whole word gap and 226 rows.
   THE LAST TWO BOTH CAME FROM RE-RUNNING SWEEPS AFTER THE PERMUTER'S CHANGE
   LANDED, and both had been clean negatives one body earlier.  `refsweep's
   `room++/--' find arrived STACKED on its uninitialised-`dd' round-0 best
   (199 -> 198); split out onto the 203-row body it is **774/197** on its
   own, so the UB half contributed nothing again.  TWO CANCELLED PAIRS IN ONE
   BODY WITH OPPOSITE COUNT BEHAVIOUR: `nr' needs exactly TWO pairs (one is a
   literal zero) and `room' SATURATES AT ONE (one, two and three pairs all
   measure 774/197).  So "sweep the count" is not a rule, it is a
   per-site question -- and `refsweep', which only ever inserts one pair,
   finds the `room' lever and cannot find the `nr' one.
   RE-RUNNING THE SWEEPS ON THE 204-ROW BODY PAID, WHICH IS THE BODY-SCOPING
   RULE AGAIN.  `widthsweep' had come back with nothing safe on the 233-row
   body; on the 204-row body it FINISHED at 203 with the single change
   `s32 -> s16 d', and a hand re-measurement agrees exactly.  Note what the
   stale entry actually said: visit 1 priced **`u16 d'** and **`s32 d'** as
   identical and never tried `s16' at all, so this is an untested width
   rather than a contradicted negative -- worth distinguishing, because the
   two call for different amounts of suspicion.  GATE: `d' holds 0..7 only
   (`rand() & 6', then `(d + 2) & 6' / `(dd + 2) & 7'), every use goes through
   `(u16)d >> 1', `(s16)d' or a mask, and `dd' is already `s16', so the
   narrowing is range-safe and witnessed.  SHAPE: it is an improvement there
   too, not compensation -- the histogram loses the spurious `lh +1' the
   candidate had and the target does not (774/204 reads
   `addu +3 lh +1 lhu -2 lw +2 nop +1 sll -2 sra -3'; 774/203 reads
   `addu +3 lhu -1 lw +2 nop +1 sll -2 sra -3').
   ===================================================================
   THE PERMUTER'S FIND, RECONSTRUCTED: ARM ORDER, NOT A DEVICE
   ===================================================================
   On the committed 774/233 body the permuter ran base=9295 -> best=7965 in
   three minutes (7481 iterations, 52 finds) and forty more minutes found
   nothing better.  Six finds screened to 774 words / 204 rows.  Diffing
   `output-7965-1/source.c' against `base.c' through `cfuncs' -- the rest of
   the textual diff is the permuter's own reformatting -- the whole semantic
   change is ONE THING:
       the two arms of `if (i > 0)' after the four-directions `do' loop are
       EXCHANGED and the condition negated.
   That is all of it.  No device, no cast, no width, no new local: the
   all-directions-failed search becomes the THEN arm and the success path the
   ELSE arm.  Reconstructed in house style it measures **774 words / 204
   rows**, exactly the permuter's screened number.
   TWO SPELLINGS, ONE STREAM.  `if (i <= 0)' and the permuter's own
   `if (!(i > 0))' both read 774/204, and their `out.s' files are
   BYTE-IDENTICAL apart from the `.file' directive -- checked, not assumed,
   because "same score" is not "same stream" in this project.  The house
   spelling is therefore free and is what the body carries.
   ALL SIX 204-ROW FINDS ARE THE SAME CHANGE.  `output-7965-1', `-2' and `-3'
   are byte-identical source files -- the permuter reported one find three
   times.  `output-8105-1' differs from them by `*cn = (*cn) + -1;' against
   `*cn = (*cn) - 1;', the same expression.  `output-8165-1' carries the arm
   swap plus four inert-or-worse extras (a `new_var` alias for `(s16 *)q', a
   split of `room->unk_08 = rand() & 0x60' into two statements,
   `D_8001F668 += 1', and -- note -- `*D_8001F660' with the `(s32 *)' cast
   DROPPED, which is a `u8' read and a different program).  `output-8135-1'
   is the 775-word one the dispatcher already rejected: it is the arm swap
   plus a `new_var = &D_8001F668' alias that costs the word.  So the clean
   expression is the bare swap, and that is what is in the body.
   IT IS NOT BIT-INERT, AND THE COMPOSITION IS MEASURED IN FULL.  Every cell
   below is a serial measurement with a canary; all are 774 words except the
   last row:
       devices present                             rows
       ---------------------------------------     ----
       none (the 774/251 body)                      251
       do-while                                     244
       if (y)                                       240
       do-while + if (y)        (committed 9495353d) 233
       SWAP                                         214
       SWAP + do-while                              207
       SWAP + if (y)                                211
       SWAP + do-while + if (y)   <-- LIVE          204
       SWAP, on the shape-honest `s16 cx' body       201  (778 words)
   Reading it: **the do-while is exactly independent -- it is -7 in all four
   places it appears** (251->244, 240->233, 214->207, 211->204).  The swap is
   -37 without `if (y)' and -29 with it; `if (y)' is -11 without the swap and
   -3 with it.  So the swap and the duplicated arm OVERLAP by 8 rows (they
   close some of the same rows) while neither is inert and neither subsumes
   the other.  The naive sum of the three changes is -55 and the measured
   total is -47; that 8-row gap is the overlap, not an error.
   And the `s16 cx' advantage SURVIVES the swap unchanged: 230 -> 201, the
   same -29.
   ===================================================================
   THE FORK -- RESOLVED IN VISIT 3 IN FAVOUR OF THE HONEST SHAPE
   ===================================================================
   *** VISIT 3 TOOK THE `s16 cx' SIDE AND IT WAS RIGHT.  The honest body's
   four words were real and three of them closed with two changes that the
   compensating body could not have shown, because on the word-exact body the
   same two changes read as a REGRESSION: they take it to 771 words, three
   SHORT.  The fork is no longer a choice and no longer one token wide.  The
   old word-exact body is `live body + s32 cx, MINUS `rn', MINUS the asm move'
   -- three changes, not one.  Measured on 2026-12-01:
       778 / 176   fork body (visit 2's recommendation)
       776 / 193   + `rn'                                   <-- 2 words
       775 / 192   + `rn' + asm moved
       774 / 186   + `rn' + asm moved + `i' pair
       774 / 183   + `rn' + asm moved + `i' pair + `q' pair <-- LIVE
       772 / 204   + `rn' + `s32 cx'                        (2 SHORT)
       774 / 187   visit 2's word-exact body (no `rn', asm last, `s32 cx')
   So `s32 cx' is still worth exactly -4 words on every body it has been
   measured on, and it now OVERSHOOTS.  Do not re-apply it. ***
   The visit-2 reading of the fork, kept because the trend argument is what
   justified spending visit 3 here:
       774 words / 187 rows   `s32 cx'   <-- was LIVE, word-exact, COMPENSATING
       778 words / 176 rows   `s16 cx'   <-- shape-honest, 4 words long
   One token apart.  When the swap landed the gap was 3 rows (204 vs 201); at
   the end of this visit it is **11** (197 vs 186), because every later change
   paid more on the honest body.  That trend is the argument for switching,
   and it is measured rather than assumed.
   AND `widthsweep' CANNOT CLOSE THE FOUR WORDS.  Run on the 778/186 body (an
   earlier revision of it) it
   finishes by proposing `s16 -> s32 cx' and landing back on 774/197 -- i.e.
   it rediscovers the compensation and nothing else (its other two round-0
   candidates, `s8 -> s32 fl[0x10]' at 771/384 and `s16 -> u16 x' at 771/256,
   are both a word SHORT and far worse).  Its key `(abs(words - target), rows)'
   forces that: a 774-word candidate beats a 778-word one at any row count.
   **So no width reaches word-exactness honestly, and the four words are a
   register-pressure question** -- regions 4 and 18 (a load-shadow `nop'
   each, a sched2 matter), region 23 (`addiu'+`sw': the target spills `&fl' to
   0xA8 and the candidate spills `&cnt' to 0xA0), and regions 8/11/24.
   VISIT 2's RECOMMENDATION -- **keep 774/197 live for now, but start visit 3
   on the 778/176 body** -- was taken, and closing the words is what removed
   the choice, exactly as it predicted.
   ===================================================================
   VISIT 3: THE FOUR WORDS, AND THE TWO THAT WERE ONE NAME
   ===================================================================
   Per-`jal'-region opcode histogram decoded from the instruction WORD (never
   from objdump text), on the 778/176 body as spliced from committed `csrc/':
       WHOLE   +4   addu +2  lhu -1  lw +3  nop +1  sra -1
       region  4   +1   nop +1
       region  8   -1   addu -1
       region 11   -1   addiu -1
       region 14   +1   sh +1
       region 18   +1   nop +1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1  lw +2  sh -1  sw -1
       region 25   -1   addu +1  lhu -1  lw +1  sll -1  sra -1
       region 27   +3   addu +1  nop +1  sll +1
   (Region boundaries, read off the listing: region 23 is
   0x8001A29C..0x8001A2D4, region 24 0x8001A2D4..0x8001A3E4, region 25
   0x8001A3E4..0x8001A418, region 27 0x8001A444..0x8001A634.  Regions that
   net 0 with an empty histogram are omitted here and below.)
   **1. REGION 27's THREE WORDS WERE ONE MISSING NAME, AND THEY CLOSED ON THE
   FIRST TRY.**  The target computes `nxt * 4' ONCE and uses it for BOTH
   addresses it needs -- `&cnt[nxt]' and `&base[nxt]' (the struct is 0x14, so
   `nxt*20' is `((nxt*4) + nxt) * 4') -- and it spreads the second chain
   across the two byte-RMW load shadows:
       8001A458 sll  $v1, $s0, 2        nxt*4            (branch delay slot)
       8001A45C addu $a0, $s6, $v1      &cnt[nxt]
       8001A460 lbu  $v0, 0x0($s3)      *cc
       8001A464 addu $v1, $v1, $s0      nxt*5      <-- fills the load shadow
       8001A468 addiu $v0, $v0, -0x1
       8001A46C sb   $v0, 0x0($s3)
       8001A470 lh   $v0, 0x70($sp)     dd
       8001A474 sll  $v1, $v1, 2        nxt*20
       ...
       8001A484 addu $a0, $a0, $v0      cn
       8001A488 lbu  $v0, 0x0($a0)      *cn
       8001A48C addu $v1, $v1, $t0      &base[nxt] <-- fills the load shadow
   THE FIRST TWO VISIT-3 CHANGES ARE INDEPENDENTLY POSITIVE AND ADDITIVE ON
   WORDS, which is worth stating because this park carries a measured instance
   of the opposite (`if (pc)' stacked on the `lim' pair, 21 rows worse).
   Every cell measured serially with the previous body interleaved as a canary:
       fork body                              778 / 176
       + asm moved ALONE                      777 / 175   (-1 word, -1 row)
       + `rn' ALONE                           776 / 193   (-2 words, +17 rows)
       + both                                 775 / 192   (-3 words, +16 rows)
       + both + the `i' pair                  774 / 186   (-4 words, +10 rows)
       + both + `i' pair + `q' pair <- LIVE   774 / 183   (-4 words,  +7 rows)
   So the words add exactly and the rows are almost entirely `rn's.  `rn' is
   kept on the GAP, not on the rows -- it is two words from the prize against
   four -- and that is the brief's "rank by gap-to-prize" rule being applied
   with the row count pointing the other way.  **If `rn' had been priced on
   rows it would have been rejected at 193, and the asm move and the `i' pair
   would both have been out of reach: `refsweep' only offered the `i' pair at
   all because it was run on the 775-word body.**
   Written `base[nxt].unk_0C = 1;' the candidate computed that address AFTER
   both RMWs, so it (a) re-did the `sll' for `nxt*4', (b) had nothing for the
   first load shadow and paid a `nop', and (c) needed an extra `addu'.  Naming
   it `rn = &base[nxt];' and assigning it EARLY -- immediately after `cn', so
   the two address chains are adjacent and cse can share the `sll' -- takes
   region 27 from +3 to +1 and the body from 778/176 to **776/193**.
   POSITION IS THE WHOLE VALUE, and the three positions measured are:
       rn assigned after `cn' (before the `if (y)' arm)   776 / 193  <-- KEPT
       rn assigned after the `if (y)' arm                 777 / 188
       rn assigned immediately before `rn->unk_0C = 1;'   778 / 176  (INERT --
                                        byte-for-byte the un-named body)
   The last cell is the useful one: a name that is not EARLY buys nothing at
   all, so "a fresh local for `base[nxt]' was tried" is not a finding unless
   the position is stated with it.
   **2. REGION 14's SURPLUS `sh' WAS THE ASM BLOCKER STANDING ON THE ONE INSN
   THE TARGET DOES MERGE.**  The target cross-jumps EXACTLY ONE insn of the
   two 51-insn marker copies -- `sh $v0, 0x2($v1)' at `.Llo16_8001A0CC', the
   `D_800EA000_s[...].unk_02 = ...' store -- and keeps the other fifty (the
   reload $t1/$t2 rotation stops the rest; see VISIT 1 below).  With
   `__asm__("")' as the LAST statement of the second copy that one `sh' cannot
   merge either, so the candidate carried two of them.  Moved ABOVE the
   `D_800EA000_s' statement the merge covers that `sh' and then hits the asm:
   **776/193 -> 775/192**, and the histogram's `sh +1' in region 14 becomes
   `sh +1' in region 16 against `sh -1' in region 17 -- a placement shift that
   nets zero.  The 52-word block merge stays blocked: all 31 `jal's still pair
   with zero offset.
   **This is a SHAPE fix, not compensation** -- the merge it allows is a merge
   the target performs -- and it is the second measured instance on this park
   of the brief's rule that the PLACEMENT of an instruction-free asm is its
   whole value.
   ===================================================================
   THE LAST WORD -- A LOAD-SHADOW `nop', LOCALISED BY ELIMINATION AND THEN
   CLOSED BY A CANCELLED PAIR  *** SOLVED ***
   ===================================================================
   *** SOLVED.  The derivation below localised the last word to one of three
   load-shadow `nop's (regions 4, 18, 27) by PROVING the 23/24/25 cluster nets
   zero.  `refsweep', re-run on the 775-word body because the allocation had
   moved, offered `i++; i--;' before `fl[i] = ...' -- the first statement of
   the init loop, i.e. region 4 -- at **774 words / 186 rows**, and it
   reproduces serially with a canary.  The pair emits no instruction (the loop
   still has one `addu $17,$17,1') and what it buys is the SCHEDULE: region 4's
   `#nop' becomes a real insn.  `i' is assigned `i = 0;' on the statement
   immediately above the loop, so it passes the gate, and `i' runs 0..15 so the
   increment cannot overflow.
   THREE THINGS WORTH CARRYING AWAY FROM THIS ONE:
     * A CANCELLED PAIR IS A SCHED LEVER AS WELL AS AN ALLOCATION LEVER.  This
       park's other three pairs (`nr' x2, `room', `lim') were all priced
       through `allocno_compare'.  This one closed a LOAD SHADOW, which the
       settled mechanism says only sched2 can fill -- and a pair that emits
       nothing still changes the dependence graph sched sees.
     * THE REGION HISTOGRAM IS WHAT MADE THE FIND BELIEVABLE ON SIGHT.
       `refsweep' offered five round-0 cells and four of them were 774-word
       too (309, 263 and 200 rows, plus the usual UB `dd' pair at 775/187).
       Knowing in advance that the word had to be a nop in region 4, 18 or 27
       is what identified which one to measure first.
     * IT IS THE FOURTH TIME ON THIS PARK THAT A SWEEP PAID ONLY AFTER A
       CHANGE MOVED THE ALLOCATION, and the first time its round-0 best was
       the SAFE find rather than the uninitialised-`dd' one.
   Histogram of the 775/192 body (the one the derivation was done on), same
   method:
       WHOLE   +1   addu +1  lhu -1  lw +3  nop +1  sh -1  sll -1  sra -1
       region  4   +1   nop +1
       region  8   -1   addu -1
       region 10   +0   addiu +1  nop -1
       region 11   -1   addiu -1
       region 16   +1   sh +1
       region 17   -1   sh -1
       region 18   +1   nop +1
       region 20   +0   addu +1  nop -1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1  lw +2  sh -1  sw -1
       region 25   -1   addu +1  lhu -1  lw +1  sll -1  sra -1
       region 27   +1   nop +1
   **REGIONS 23/24/25 ARE ONE PRESSURE TRADE AND IT NETS ZERO WORDS, SO IT IS
   A ROW LEVER AND NOT THE WORD.**  This corrects visit 2, which named region
   23 as one of the four words.  Read off the two streams:
     * the TARGET keeps `&cnt' (`$sp+0x30') in **$s6**, rematerialised INSIDE
       the outer 0x400 loop (`addiu $s6, $sp, 0x30' at 0x8001A39C), and spills
       `y' to 0x80($sp), reloading and re-sign-extending it at the
       `func_lo16_8001A768' call site (`lhu'/`sll'/`sra', 0x8001A3F4..0x8001A410);
     * the CANDIDATE does the exact opposite: it keeps `(s16)y' in $s6
       (`sra $22, $2, 16' in the loop preheader, then `move $6, $22' at the
       call) and HOISTS `&cnt' out of the whole loop, where it becomes a
       memory allocno -- `addu $10, $sp, 48' + `sw $10, 0xA0($sp)' in region
       23 and a `lw $9, 0xA0($sp)' reload per use.
   So region 23 is +2 (the extra `addiu' and the extra `sw') and regions 24
   and 25 are -1 each (the three words the target spends re-deriving `(s16)y'
   minus the candidate's one `move').  +2 -1 -1 = 0.  **$s6 is the whole
   dispute: the target gives it to `&cnt' and the candidate to `(s16)y'.**
   That is worth chasing for ROWS -- it is upstream of a large part of the 103
   register-name rows -- but it cannot be the missing word.
   WHAT IS LEFT, THEN, IS EXACTLY: +3 `nop' (regions 4, 18, 27), -1 `addu'
   (region 8), -1 `nop' (regions 10/11, where the candidate FILLS a shadow the
   target leaves empty and the target's `nr++' sits one region later than the
   candidate's).  +3 -1 -1 = +1.
   AND THE HISTOGRAM OF THE LIVE 774/183 BODY, for comparison -- region 4 is
   the only one that changed and it no longer holds a `nop'.  (The 774/186 and
   774/183 bodies have the IDENTICAL histogram region for region: the `q' pair
   moves three rows and not one word, so it is purely a register/order change.)
       WHOLE   +0   addiu -1  addu +1  lhu -1  lw +3  sh -1  sra -1
       region  3   -1   addu -1
       region  4   +1   addiu -1  addu +1  sll +1
       region  8   -1   addu -1
       region 10   +0   addiu +1  nop -1
       region 11   -1   addiu -1
       region 16   +1   sh +1
       region 17   -1   sh -1
       region 18   +1   nop +1
       region 20   +0   addu +1  nop -1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1  lw +2  sh -1  sw -1
       region 25   -1   addu +1  lhu -1  lw +1  sll -1  sra -1
       region 27   +1   nop +1
   Region 4's remaining +1 is NOT in the init loop -- that loop is now 14 words
   against the target's 14 -- it is the loop's SHAPE: the target
   strength-reduces `cnt[i]' to a giv (`sw $zero,0x10($s0)' with
   `addiu $s0,$s0,4' in the `bgez' delay slot) and leaves the `jal' delay slot
   empty, while the candidate recomputes `sll $4,$17,2' / `addu $4,$4,$16' and
   fills the `jal' slot with `addu $5,$16,$17'.  Same count, different two
   words, which is why it shows as `addiu -1 addu +1 sll +1' and why the `sll'
   cancels against region 25's.
   The three sites, with what the target puts in each shadow:
     1. **Region 4**, the `fl'/`cnt' init loop.  Target
        `lhu $t1,0x80($sp)' / `addiu $s2,$s2,0x1' (`i++') / `addiu $v1,$t1,-0x1'
        / `sh $v1,0x80($sp)'; candidate emits `i++' BEFORE the `lhu' and pays a
        `nop'.  Same five-vs-four instructions, pure sched2 order.  The brief's
        counter-side lever does NOT apply: `i' is read in both subscripts in
        the loop body, so the precondition fails.
     2. **Region 18**, the `nr < 2' single-room fallback.  The target loads
        BOTH `lh $v1,0x14($t2)' (g->unk_14) and `lh $a0,0x16($t2)' (g->unk_16)
        early and fills each one's shadow with the other's consumer plus the
        `sh $v0,0xA($s0)' store; the candidate serialises
        `lh 0x14' ... `sh' ... `lh 0x16' / `nop' / `sllv'.  The STORE order is
        already the target's (unk_00, unk_02, unk_0A, unk_04, unk_06 = source
        order), so a store reorder is the wrong lever here -- what differs is
        only where the two `lh's sit.
     3. **Region 27**, the `*cc = *cc - 1;' byte RMW.  Closing (a) and (c) of
        item 1 above moved the whole `rn' chain in FRONT of the `lbu', which is
        why its shadow is now empty: the candidate has no independent real insn
        left at that clock, while the target still has `addu $v1,$v1,$s0'.
        Splitting the `rn' chain so half of it lands after the `lbu' is the
        obvious next probe and the two positions already measured (777/188 and
        778/176) say the naive statement moves do not do it.
   **AND THE TARGET FILLS THREE CONSECUTIVE LOAD SHADOWS IN REGION 27 WITH
   THE THREE INSNS OF THE `rn' CHAIN, WHICH IS WHY THAT ONE IS HARD.**  After
   the shared `nxt*4' the chain is exactly three insns -- `addu $v1,$v1,$s0',
   `sll $v1,$v1,2', `addu $v1,$v1,$t0' -- and the target drops one into each
   of the `lbu *cc' shadow (0x8001A464), the `lh dd' shadow (0x8001A474) and
   the `lbu *cn' shadow (0x8001A48C).  The live body fills TWO of those three
   (the `lh dd' shadow with `addu $4,$10,$2' and the `lbu *cn' shadow with
   `lui %hi(D_8001F668)') and has nothing left for the first, because sched
   emitted the whole chain ahead of the `lbu'.  So the deficit is one
   independent insn at one clock, and every insn that could serve has already
   been issued -- which is a sched tie, not a missing operation.  **The
   775/192 body has never been permuted and this is the kind of residue the
   permuter has closed on this park before** (the arm swap in visit 2b).
   **The settled mechanism applies to all three and bounds the search:** the
   `nop' is printed by `final_prescan_insn' (`config/mips/mips.c:4498',
   emitted at `:4514') at assembly-output time, so no cast and no width change
   removes one; an instruction-free `__asm__' can NEVER fill one, because
   `length == 0' is itself a trigger; and reorg cannot reach it, since
   `mips.md:115-133' has three `define_delay's only (branch, jump, call) and
   `reorg.c' enqueues an insn only when `num_delay_slots > 0'.  **The only
   pass that can put a real insn in a load shadow is sched2, and the lever is
   to make an INDEPENDENT real insn available at that clock.**
   Every number above was re-measured serially with the previous body
   interleaved as a canary, and the live body re-verified by `parksplice' from
   committed `csrc/' (774 words, 197 rows, `parkcheck' 0 bad, `relcand' ok --
   4 data symbols, 31 calls, 0 mismatch -- `clang-format' no replacements).
   The shape-honest (`s16 cx') track runs 778/278 -> 778/248 (declaration
   move) -> 778/230 (the two gated devices) -> 778/201 (the arm swap) ->
   778/186 (`s16 d' and the `room' pair) -> 778/176 (the `lim' pair).
   ===================================================================
   VISIT 2 (2026-12-01) -- WHAT CLOSED THE 36 WORDS
   ===================================================================
   Visit 1's diagnosis was CORRECT and its conclusion about the remedy was
   WRONG.  The 45-word fault really is cross-jumping merging the two copies of
   the "scatter a decorative marker" block, and the target really does keep
   both copies because reload's spill-register rotation exchanges $t1/$t2.
   Visit 1 then set the next agent the task of "making some insn need TWO
   reloads" so the rotation reappears.  THAT IS NOT NECESSARY.  A bare
   `__asm__("")' is an ASM_INPUT, `jump.c:2676-2681' sets `lose = 1' on one, so
   `find_cross_jump' refuses to match across it -- and it emits no instruction.
   Placed as the LAST statement of the `else' of `if (*pc > 0)' (i.e. at the end
   of the SECOND of the two copies) it blocks the merge outright:
       738 words / 423 rows   park (visit 1 best)
       791 words / 391 rows   bare __asm__("") at end of the FIRST copy
                              (the `else' of the func_lo16_80017584 gate)
       790 words / 390 rows   bare __asm__("") at end of the SECOND copy
                              (the `else' of `if (*pc > 0)')  <-- KEPT
   One word and one row better in the second arm, which is the placement
   caution in the brief holding exactly as written.  After the block all 31
   `jal's pair with zero offset (they were +0..+10 before), so `relcand's three
   missing `func_800a6d30' calls -- visit 1's own corroboration -- are gone.
   THE SECOND CHANGE IS A ROW VISIT 1 MEASURED AND REJECTED.  Its table said
       "`D_800E2970_s[idx].unk_0A = 1;' through the bare subscript with
        `room = &D_800E2970_s[idx];' moved AFTER the func_lo16_80017668 call
        ... is 735 words / 411 rows but 66 X against 51, so it is worse where
        it counts.  REJECTED."
   On the blocked body it is 787 words / 376 rows against 790 / 390: THREE
   WORDS AND FOURTEEN ROWS BETTER.  Nothing about the spelling changed; the
   allocation it interacts with did.  This is the stale-rejected-row rule in
   the brief, and it is now measured twice on this park.
       790 / 390   blocked, room = &D_800E2970_s[idx] before the call
       787 / 376   blocked, bare subscript + room assigned after    <-- KEPT
   ===================================================================
   THE RESIDUE NOW: +13 WORDS, AND ~10 OF THEM ARE ONE CAUSE
   ===================================================================
   Opcode histogram decoded from the instruction WORD (not objdump's mnemonic
   text), per `jal'-bracketed region.  Whole body:
       addiu +1  bgtz -1  blez +1  lh +1  lui +1  lw +1  nop +8
       sh +1  sll -1  sra -1  sw +2
   and per region (candidate minus target; regions that net 0 omitted):
       region  3   +1   sw +1
       region  4   +1   nop +2  sw -1
       region 10   +4   addiu +1  lw +1  nop +1  sw +1
       region 11   -1   addiu -1
       region 14   +1   sh +1
       region 17   +1   nop +1
       region 18   +5   lhu +1  lw +1  nop +3
       region 23   +2   addiu +1  sw +1
       region 24   -2   addiu -1  lui +1  lw +1  sll -1  sra -1  sw -1
       region 25   +1   lw +1
   `lw'/`sw' with `nop' is a SPILL/RELOAD difference, and regions 3, 10 and 18
   are ALL THE SAME ONE: **`nr' lives in MEMORY at 0x8C($sp) in the candidate
   and in $s7 in the target.**  Priced site by site off the listing:
       nr = 1       cand `li'+`sw' 2 words; target `addiu $s7,$zero,1' in the
                    `j .Llo16_8001A120' DELAY SLOT, 1 word          region 3
       nr++         cand `lw'/`nop'/`addiu'/`sw' 4 words; target
                    `addiu $s7,$s7,1' at 0x80019EEC, 1 word         region 10
       h[3] = nr    cand `lhu'/`nop'/`sh' 3 words; target
                    `sh $s7, 0x6($v1)' in the `beqz' delay slot at
                    0x8001A140, 1 word                              region 18
       (s16)nr < 2  cand reloads first (`lw'/`nop'); target
                    `sll $s7,16'/`sra'/`slti' straight off $s7      region 18
   against which the target pays `sw $s7, 0xD4($sp)' in the prologue and
   `addu $s7,$zero,$zero' for `nr = 0'.  Net about -7 words if `nr' gets a
   callee-saved register, which would leave about +6.
   *** READ THE PSEUDO NUMBERS BELOW AS BODY-SCOPED.  The MECHANISM is
   confirmed and the numbering is not: on the final 774/203 body `nr' is
   pseudo **96**, not 95, and pseudo 95 is a different quantity that happens
   to have a near-identical signature (7 refs / 511 insns, in MEMORY).  Do
   not carry a pseudo number between bodies -- identify it from the dump each
   time. ***
   WHY IT DOES NOT GET ONE, FROM THE `.lreg'/`.greg' DUMPS OF THE 787-WORD
   BODY (so this is arithmetic, not a guess).  `nr' is pseudo 95 THERE:
       Register 95 used 7 times across 510 insns; crosses 25 calls
   `allocno_compare's key `floor_log2(refs)*refs*10000/live_length' is
   2*7*10000/510 = 274, which is DEAD LAST of the 77 allocnos -- it is literally
   the last name in `;; 77 regs to allocate'.  All nine callee-saved registers
   ($s0..$s7, $fp) are taken, and the LOWEST-priority allocno that holds one is
   pseudo 524 (4 refs / 72 insns, key ~1111).  So `nr' needs
       floor_log2(r) * r * 10000 / 510 > 1111   ->   floor_log2(r)*r > 57
   i.e. r >= 16 weighted references against the 7 it has.  `nr++' sits at loop
   depth 2, and `flow.c:2128' does `reg_n_refs += loop_depth', so a cancelled
   `nr++; nr--;' there is worth 4 references x depth 2 = 8.
   THE ARITHMETIC IS RIGHT AND IT NEEDS **TWO** PAIRS, WHICH IS WHY THE
   ONE-PAIR SWEEP READS AS A CLEAN NEGATIVE.  Measured, all at the same site
   (immediately after `nr++' inside the generation double loop):
       1 pair    787 words / 376 rows   EXACTLY INERT, byte-identical to base
       2 pairs   778 words / 286 rows   <-- KEPT
       3 pairs   778 words / 294 rows
       4 pairs   778 words / 297 rows
       2 pairs, moved to the END of the same arm (after
       `*(s32 *)cnt[idx] += 0x1010101;')
                 778 words / 286 rows   identical to the above
   So the lever SATURATES at two and then decays slightly, and the one-pair
   measurement is not a weak negative -- it is a *zero*.  **This is the reason
   to price a device at more than one copy before recording a negative for
   it**, and `refsweep' only ever inserts one pair, so its negative on `nr'
   was true and useless.  Position within the arm is inert; the COUNT is the
   whole lever.
   *** AND THE REFERENCE-COUNT-ONLY MODEL OF WHY WAS HALF WRONG.  CORRECTED
   FROM THE `.greg'/`.lreg' OF THE FINAL BODY. ***  This park previously
   predicted the threshold from `reg_n_refs' alone (7 -> ~15 -> ~23).  On the
   774/203 body `nr' is pseudo 96 and the dumps say:
       before (787-word body)   used  7 times across 511 insns   key   273
       after  (two pairs)       used 34 times across 299 insns   key  5685
   so the pairs do TWO things, not one: they take the weighted reference count
   from 7 to **34** (five increment/decrement statements, each a read and a
   write, all at loop depth 2 under `flow.c:2128's `reg_n_refs += loop_depth')
   AND they CUT THE LIVE LENGTH from 511 to **299**, because the extra sets
   break the range up.  The denominator halving is worth about as much as the
   numerator, and a model that watches only the refs underestimates the
   device by roughly 2x.  The key goes up 21x and clears the lowest
   callee-saved holder -- pseudo 514 on the final body, `used 4 times across
   72', key **exactly 1111**, which is the same number the 787-word body's
   pseudo 524 gave, so that part of the old arithmetic held.
   THE PRIORITY FORMULA IS VALIDATED ON THIS BODY, NOT INHERITED.  Sorting
   `.greg's `;; 77 regs to allocate' list by
   `floor_log2(refs) * refs * 10000 / live_length', with refs and
   live_length read from `.lreg' (whose `dump_flow_info' runs AFTER
   `local_alloc', so its numbers ARE `allocno_n_refs'/`allocno_live_length'),
   reproduces the printed order with **0 violations across all 77 allocnos**.
   Never take these from `.flow': those are pre-doubling and can order two
   allocnos the opposite way.
   THE `REG_EQUIV' PARAMETER-DOUBLING LEVER DOES NOT APPLY TO THIS FUNCTION
   AT ALL, and that is worth writing down so nobody spends a visit on it.
   `update_equiv_regs' doubles `reg_live_length' only for a single-set pseudo
   carrying a `REG_EQUIV (mem <incoming arg slot>)' note, and only
   `assign_parms' attaches that note.  `func_lo16_80019AF8' is
   `(void)' -- it has NO parameters -- so no pseudo in it can carry the note,
   nothing is being doubled, and the related trick (a cancelled pair REMOVING
   the doubling by making `reg_n_sets != 1', which `local-alloc.c:1042'
   `continue's on before the `*= 2' at `:1101') has nothing to act on here.
   Both of this body's cancelled pairs are on `nr', a plain local, and what
   they buy is the refs-and-live-length change measured above.
   With `nr' in a register regions 3 and 10 go CLEAN and region 18 falls from
   +5 to +1, exactly as the site-by-site pricing above predicted, and all 31
   `jal' deltas sit in [-1, +4].  New histogram at 778 words:
       whole body:  addiu +1  addu +2  bgtz -1  blez +1  lh +1  lhu -1
                    lui +1  lw +2  nop -1  sh +1  sll -1  sra -1
       region  4   +1   nop +1
       region  8   -1   addu -1
       region 11   -1   addiu -1
       region 14   +1   sh +1
       region 18   +1   nop +1
       region 23   +2   addiu +1  sw +1
       region 24   -1   addiu -1 lui +1 lw +1 nop +1 sll -1 sra -1 sw -1
       region 25   +1   lw +1
       region 27   +1   addiu +1 addu +2 bgtz -1 blez +1 lh +1 lhu -1 nop -2
   Regions 23/24/25 are visit 1's item 2 -- the `%hi(D_8001F668)' loop hoist
   that costs phase 2 a register, with the missing `sll 16'/`sra 16' sitting
   in the same place.  That is where the next visit should start.
   ===================================================================
   WIDTHS -- `widthsweep' ON THE 778-WORD BODY, AND ITS OWN BEST IS A
   DIFFERENT PROGRAM
   ===================================================================
   `widthsweep' had never been run on this park and it is where the last
   words are.  Its finished answer is **277 rows / 774 words** from four
   changes, and ONE OF THEM IS NOT THIS FUNCTION:
       s16 -> s32 cx       safe, and COMPENSATION -- see below
       u8  -> s32 *cn      *** WRONG PROGRAM.  REJECT. ***
       s32 -> s16 rx       safe
       s32 -> s16 ry       safe
   `cn = &cnt[nxt][((dd + 4) & 7) >> 1];' then `*cn = *cn - 1;'.  As `u8 *'
   that is a BYTE decrement of one lane of the four-byte `cnt' row, which is
   what the target does -- 0x8001A4A4 region reads `lbu'/`addiu -1'/`sb'.  As
   `s32 *' it decrements the whole word and writes four bytes.  The tool's
   object diff cannot see it; `s16 -> s32 dd' (which it also offered, twice)
   is the same class, since `&dd' is passed to
   `func_lo16_8001A768(s16 *, ...)' and the target does `sh $fp, 0x70($sp)' /
   `lh' on that slot.  Neither is in the live body.
   SPLIT, the three safe ones measure (all on the 778/286 body):
       s16 rx alone                      778 / 283
       s16 ry alone                      778 / 332   <-- 46 rows WORSE
       s16 rx + s16 ry                   778 / 278   <-- best shape-honest
       s32 cx + s16 rx + s16 ry          774 / 283   <-- LIVE, word-exact
       s32 cx alone                      774 / 291
   `ry' ALONE IS A 46-ROW REGRESSION AND THE PAIR IS A 5-ROW WIN, so this is
   the brief's "changes that only pay together" shape -- do not price either
   narrowing on its own.  Both are safe on range (`rx', `ry' are
   `rand(0, 0x40/dim/2 - 1) + x * (0x40/dim)', so at most ~63) and both feed
   `s16' call arguments and `s16' struct fields, so the narrowing is witnessed.
   `s32 cx' IS COMPENSATION AND MUST NOT BE READ AS SHAPE.  The target
   sign-extends BOTH `cx' and `cy' from 16 bits in each of the two marker
   copies -- 0x8001A08C/0x8001A098 `sll $s0,16'/`sra $s0,16' for `cy' and
   0x8001A09C/0x8001A0A0 for `cx', feeding `(cy << g->unk_14) + cx' -- so
   `s16 cx' is the honest declaration.  Widening it DELETES three `sll'/`sra'
   pairs the target has and the four words it saves come back as
   `lui +1 / lw +2 / addu +2 / addiu +1' elsewhere.  The histogram is the
   proof: the honest 778-word body reads `sll -1 / sra -1' and the word-exact
   one reads `sll -3 / sra -3', with regions 14 and 17 flipping from +1/0 to
   -1/-2.  **So the four words are still unexplained; `s32 cx' only moves
   them.**  Revert that one token to get the shape back.
   ===================================================================
   THE FRAME WAS 8 BYTES SHORT -- CLOSED, AND IT WAS WORTH 32 ROWS
   ===================================================================
   *** SOLVED: move `s16 x; s16 y;' ABOVE the pointer declarations.  774/283
   with a 0xD8 frame becomes 774/251 with a 0xE0 frame and a slot layout
   identical to the target's.  The diagnosis below is kept because it is what
   predicted the lever and the precondition it had to satisfy. ***
   Candidate `.frame $sp,216' (0xD8); target `addiu $sp, $sp, -0xE0' (224).
   Every one of the ten callee-saved stores and ten restores therefore has a
   displacement 8 lower than the target's, which is twenty `R'/`X' rows plus
   the two `addiu $sp' words, for free, the moment the frame size matches.
   `relcand' is already CLEAN on this body (4 data symbols, 31 calls, 0
   mismatch), so nothing structural is missing -- this is purely slot layout.
   The two layouts, read off `out.s' and the listing:
       candidate spills   0x70 0x74 0x78 0x80 0x88 0x8C 0x90 0x94 0x98
                          0x9C 0xA0 0xA4 0xA8        (ends 0xAC)
                 saves    0xB0 .. 0xD4
       target    spills   0x70      0x78 0x80 0x88 0x8C 0x90 0x94 0x98
                          0x9C 0xA0 0xA4 0xA8 0xB0   (ends 0xB4)
                 saves    0xB8 .. 0xDC
   Thirteen slots each.  TWO differences, 4 bytes apiece: the candidate FILLS
   the 4-byte hole at 0x74 that `dd' (the declared `s16' local at 0x70) leaves
   and the target does not, and the target's 0xA8 slot has an 8-byte stride to
   0xB0 where the candidate's has 4.  `reload1.c alter_reg' passes align = -1
   when total_size != inherent_size, which gives a HImode spill
   BIGGEST_ALIGNMENT (8), and `alter_reg' walks pseudos in REGNO order, which
   is declaration order for locals -- so DECLARATION ORDER is the lever here
   and the precondition the brief asks for (is a slot actually in the wrong
   place?) is SATISFIED, unlike the parks where it measured inert.
   AND THE MECHANISM IS EXACTLY THAT.  `x' and `y' are the two HImode reload
   spills.  Declared BELOW the pointers they get HIGHER regnos, so `alter_reg'
   reaches a pointer first, gives it the 4-byte hole at 0x74, and `x'/`y' then
   take 0x78/0x80 -- thirteen slots in 60 bytes.  Declared ABOVE the pointers
   they are reached first, each demands BIGGEST_ALIGNMENT, the 0x74 hole is
   SKIPPED and every later slot shifts up 4; the top slot then lands at 0xB0
   exactly as in the target and the frame rounds to 0xE0 -- thirteen slots in
   68 bytes.  One declaration move, 32 rows, 0 words.
   **The 8 bytes are not "one more spilled pseudo" -- they are the same
   thirteen slots laid out with two alignment holes instead of none**, which
   is why counting spilled pseudos was the wrong way to look for it.
   AND THE SPACE IS NOW EXHAUSTED, which is the brief's expected result once a
   layout matches: `s16 cy' hoisted up beside `x'/`y' is 774/251 and `x'/`y'
   moved ABOVE `dd' is 774/251 -- both EXACTLY INERT.  Do not sweep
   declaration order again on this body; the thirteen slots are in the
   target's thirteen places and there is nothing left to permute.
   ===================================================================
   WHAT THE 197 ROWS WERE, AND THE ARITHMETIC FOR THEM
   ===================================================================
   *** This section is about visit 2's 774/197 body, not the live 774/186 one.
   Its arithmetic and its CAUTION about the priority formula both still hold;
   only the row counts are superseded. ***
   Row classes on the then-live 774/197 body: **48 X, 22 +, 24 -, 103 R.**  The
   `+'/`-' rows have more than halved since 233 (52/43 -> 22/24), so the
   insertion/deletion residue is genuinely going away; `R' (same instruction,
   different register) is 103 and has barely moved (109 -> 103).  **The
   remaining residue is a register-assignment cascade and nothing else.**
   Histogram: `addu +2  lhu -1  lw +2  nop +2  sll -2  sra -3', and the
   `sll -2 / sra -3' is entirely the `s32 cx' compensation (regions 14 and 17).
   THE PRIORITY FORMULA IS A CALCULATION -- BUT IT PREDICTS THE ORDER, NOT
   THE OUTCOME, AND THAT DISTINCTION IS LOAD-BEARING HERE.  Validated on this
   body: sorting `.greg's 77 allocnos by
   `floor_log2(refs)*refs*10000/live_length' from `.lreg's numbers reproduces
   the printed `;; regs to allocate' order with **0 violations**.  But the
   lowest-priority allocno that actually HOLDS a callee-saved register is
   pseudo 514 (`used 4 times across 72', key 1111, in $s4) and **eleven
   MEMORY allocnos outrank it** -- pseudo 183 at 5421, 247 at 4736, 81 at
   4354, 217 at 3970, 88 at 3461, 82 at 2835, 781 at 2278, 177 at 2164, 219
   at 1747, 798 at 1722, 594 at 1719.  They were tried FIRST and failed, and
   514 succeeded later because its 72-insn / 1-call range is disjoint from
   whatever holds $s4 elsewhere.
   **So "raise X's key above Y's and X takes Y's register" is only valid when
   X and Y actually compete over an overlapping range.**  That is why it
   worked for `nr', which spans nearly the whole function and conflicts with
   everything, and it is why a short-lived quantity will not move by reference
   count however much weight it is given.  Before spending a visit on this
   lever, read the conflict sets for the specific pair, not just the keys.
   ===================================================================
   WHAT THE 251 ROWS WERE (one body earlier)
   ===================================================================
   On the 774/251 body (one do-while before the live 774/244 one, so these
   proportions are the right order): 47 X, 52 +, 43 -, 109 R.  **109 of 251 are
   register NAMES only** and there is no systematic permutation to undo -- the
   twenty commonest pairs are
   v0/v1 x11, v0/s1 x10, t2/t1 x8, a3/s7 x7, t1/t2 x6, s3/s0 x6, a0/v1 x6,
   s1/s2 x4, s3/s1 x4, s4/s3 x4, s6/fp x4, t2/v1 x4, s2/s1 x3, v1/v0 x3,
   s7/a0 x3 ... i.e. a cascade, not one swap.  (`$fp' IS `$s8'/`$30'; objdump
   prints `s8' where the listing prints `$fp', and the s6/fp pairs above are
   real, not that alias.)  The +4-word regional faults listed earlier --
   region 4 and region 18 each a load-shadow `nop', region 23 an
   `addiu'+`sw' pair, regions 8/11/24 each -1 -- are the places to aim at;
   everything else is downstream of them.
   ===================================================================
   ALL THREE SWEEPS RE-RUN ON THE WORD-EXACT 774/251 BODY, AND EVERY
   ONE OF THEIR BEST FINDS READS AN UNINITIALISED LOCAL
   ===================================================================
   This is worth stating as a group because it is three tools failing gate 2
   the same way on one body, and all three bases confirmed 251 rows / 774
   words first:
   - `widthsweep' final **244 rows / 774 words**, changes `u8 -> s32 *cn' and
     `s16 -> s32 dd'.  BOTH ARE DIFFERENT PROGRAMS, for the reasons above
     (`*cn = *cn - 1' must be a BYTE decrement -- the target reads
     `lbu'/`addiu -1'/`sb' -- and `&dd' is passed to
     `func_lo16_8001A768(s16 *, ...)' with the target doing `sh'/`lh' on
     0x70($sp)).  REJECTED.  With both removed `widthsweep' has nothing left:
     every safe width is already in the live body.
   - `refsweep' round 0 best **246 rows**, `dd++; dd--;' before
     `*(s32 *)cnt[i] = 0;'.  That statement is in the FIRST init loop and `dd'
     is assigned only inside the 0x400 carve loop (`dd = d;'), so the pair
     reads an indeterminate value.  It is milder than the devsweep class --
     a cancelled pair has no control effect and `dd' is dead until `dd = d;'
     -- but it is still a read of an uninitialised local for 5 rows, so it is
     recorded here in prose and deliberately NOT in the body.  `refsweep'
     swept all 26 names at that position and `dd' is the only one that
     improves, so there is no safe substitute at that site.
   - `devsweep' round 0 **249, 248 then 247 rows**, `if (cc)' duplicated arms
     around `qq[1] = 0;', around `*(s32 *)cnt[i] = 0;' and around `i++;'.
     `cc' is assigned only as `cc = &cnt[idx][(u16)d >> 1];' inside the carve
     loop, hundreds of instructions later.  Every one of the three is the
     brief's documented devsweep UB class exactly.  REJECTED.
   - `devsweep', SAME ROUND, ALSO OFFERED A SAFE ONE AND SPLITTING WAS WORTH
     ALL OF IT: `do { q->unk_00 = 2; } while (0);' in the `nr < 2' fallback,
     at 244 rows stacked on the three UB arms.  **Measured ALONE on the
     774/251 body it is 774/244 -- the entire 7 rows are the safe device and
     the three uninitialised-read arms contribute NOTHING.**  It is in the
     live body.  It has no condition variable at all, so there is nothing to
     gate; `q = D_800E2970_s;' is the statement immediately above it.  Depth
     sweep: depth 2 is 244 (inert, so it SATURATES at 1, unlike the
     `func_s03_80024020' case where depth 2 paid a further 8), and extending
     the wrapper to cover `q->unk_02 = 2;' as well is 245, one row WORSE.
   - `devsweep', SAME ROUND AGAIN: `if (x)' and then `if (y)' duplicated arms
     around `*cc = *cc - 1;' in the carve loop, 242 and 240 stacked.  **THESE
     TWO PASS THE GATE.**  `y = idx / *(s32 *)D_8001F660;' and
     `x = idx % *(s32 *)D_8001F660;' are executed immediately above the `do'
     loop on every path that reaches the statement, so neither reads an
     uninitialised local.  Split and measured alone on the 774/244 body:
     `if (y)' is **774/233** (11 rows) and `if (x)' is 774/235 (9).  `if (y)'
     is in the live body.
   - `devsweep', `do-while around q->unk_0A = 1;' at 243 stacked: ALONE on
     774/244 it is **774/245, one row WORSE**.  A device that only looks good
     on top of three uninitialised reads.  REJECTED.
   - `devsweep' RE-RUN A THIRD TIME on the final 774/233 body (base
     confirmed, "2 device(s) already in the body"): its round-0 finds are
     `if (cc)' duplicated arms again -- around `qq[1] = 0;' (227),
     `*(s32 *)cnt[i] = 0;' (225) and `i++;' (224) -- i.e. the SAME three
     uninitialised-`cc' sites it has offered on every body.  `cc' is assigned
     only inside the carve loop.  All three REJECTED again.  The tool has one
     persistent false basin on this function and it is worth knowing that
     before spending a visit on its numbers.
   **SO NEITHER TOOL'S FINAL ANSWER IS USABLE ON THIS BODY** -- each stacks
   later rounds ON TOP of its round-0 best, so both `best.c' files are built
   on an uninitialised read -- **and splitting EVERY find individually is what
   separated 18 real rows from the noise.**  Of devsweep's six reported finds
   on this body, two are genuine and safe (-7 and -11 rows, both in the live
   body), one is a 1-row REGRESSION that only read as a win while stacked on
   UB, and three are the uninitialised-condition class.  That is the brief's
   gate 3 paying in both directions in one run.
   ===================================================================
   THE SWEEPS RE-RUN AGAIN ON THE 204- AND 197-ROW BODIES
   ===================================================================
   Worth recording because it is three more data points for "a sweep's price
   is body-scoped", and because the UB basins are now a documented constant
   of this function rather than a surprise.
   On the 204-row body (the permuter's change just applied):
   - `widthsweep' FINISHED at 203, one change, `s32 -> s16 d'.  SAFE, kept.
     It had nothing on the 233-row body.
   - `refsweep' round 0: `dd++/--' at 199 (UB, `dd' unassigned there) and then
     `room++/--' before `room->unk_00 = rx + 1;' at 198, STACKED on it.
     Split onto the 203-row body the `room' pair alone is **774/197**.  SAFE
     -- `room' is assigned on the line above -- and kept.
   - `devsweep' round 0: the same three `if (cc)' sites, 198/196/195.  UB,
     rejected for the fourth time.
   On the 197-row body (the live one):
   - `widthsweep' FINISHED: **no width change helps.**  Every safe width is
     in the body.
   - `refsweep' best: `dd++/--' again, 192.  Still the uninitialised read,
     still rejected -- and note it is worth 5 rows here and was worth 5 on the
     251-row body, so unlike the others this one is NOT growing.
   - `devsweep': `if (cn)' around `*(s32 *)D_8001F660 = 4;' (196), then
     `if (q)' around `D_8001F668 = 0;' (194) and around `i++;' (193).
     **ALL THREE UB**: `cn' and `q' are first assigned inside the carve loop
     and the `nr < 2' branch respectively, hundreds of instructions after
     these statements, which sit in the opening dimension draws and the
     D_8001F6A8 init loop.  Rejected.
   *** BOTH WERE RE-RUN TO COMPLETION AFTERWARDS AND BOTH PAID.  SEE THE NEXT
   SECTION; the caveat below is kept only as the record of why they had to be
   re-run. ***
   **HONEST CAVEAT ON THOSE LAST TWO: I STOPPED THEM part-way through ROUND
   0** -- neither printed a `final' line -- so they are not complete negatives
   on the 197-row body, only the best each had found when it was killed.
   `widthsweep' DID finish there.
   (And the reason they were stopped early is itself worth one line, because
   it is the brief's waiter trap wearing new clothes: my wait loop,
   `while ...; if ! ps -eo args | grep -F PAT | grep -v grep >/dev/null',
   printed "BOTH DONE" while both were demonstrably still running, and a
   `ps -eo pid,args' a minute later listed six live processes.  **A waiter
   that reports completion is a measurement like any other -- check it against
   the process list before believing it.**  Nothing was mis-measured as a
   result, because every number in this park came from an explicit
   `aligndiff' with a canary rather than from a sweep's log.
   I could NOT reproduce the false negative afterwards and therefore do not
   claim a cause -- but one plausible one is ELIMINATED: `ps -eo args' is not
   truncating on this machine (its longest line measured 1147 characters), so
   the pattern was not being cut off past column 80.  The `| grep -v grep'
   guard was present and did its job.  **The remedy is not a better pattern,
   it is not polling at all:** the completed runs recorded below were launched
   as background jobs whose EXIT the harness reports, so no shell of mine
   decides whether they finished.  Use that, or wait on a captured PID with
   `kill -0`; do not hand-roll a `ps | grep` loop.)
   A later round-0 candidate is exactly where the two safe devices came from
   on an earlier body, so this is the cheapest unfinished work in the park:
   re-run `refsweep' and `devsweep' on the live body with a longer timeout.
   AND THE UB IS DOING THE WORK, PROVED RATHER THAN ASSUMED.  `devsweep's
   best UB arm on the 197-row body is `if (q)' around `D_8001F668 = 0;' at
   194.  Re-placing the SAME duplicated arm at the SAME statement on
   definitely-assigned conditions instead:
       if (lim)   775 words / 305 rows
       if (qq)    775 words / 211 rows
       if (g)     776 words / 307 rows
   -- every one a regression AND a word long, where the uninitialised `q'
   version is word-exact and -3.  So the three rows are the uninitialised
   read, not the device, which is the brief's own finding on `func_800ADE74'
   reproduced here.  **A duplicated arm is not generally free on this body**;
   only the `*cc = *cc - 1;' site is, and that one is gated on `y'.
   THE PATTERN IS STABLE AND IS THIS FUNCTION'S SIGNATURE: `devsweep' has
   offered an uninitialised-condition arm as its round-0 best on every one of
   the SIX bodies it has been run on here, cycling through `cc', `cn' and `q'
   -- the three pointers assigned latest in the function.  Two safe devices
   have ever come out of it (the `do-while' and `if (y)'), both found further
   down a round, both still in the body.  **Read past round 0.**
   ===================================================================
   THE TWO PARTIAL RUNS FINISHED -- AND FINISHING THEM WAS WORTH 10 ROWS
   ===================================================================
   Re-run on the 197-row body as BACKGROUND jobs with a 5400s timeout, so
   nothing of mine had to decide when they ended.  Both COMPLETED (each
   printed its `final' line).  Both of their final answers are contaminated
   and both contained one real find, so the split is the whole story:
   `refsweep' final **182 rows**, two devices:
       `lim++/--' before `cc = &cnt[idx][(u16)d >> 1];'   SAFE
       `dd++/--'  before `*(s32 *)cnt[i] = 0;'            UB -- REJECTED
     Split: the `lim' pair ALONE on the 197-row body is **774/187**, ten rows,
     zero words.  `lim' is assigned `lim = 0x400;' unconditionally at the top
     of the function, so it is nowhere near the uninitialised class.  It
     SATURATES AT ONE -- two and three pairs both measure 774/187.  KEPT.
   `devsweep' final **190 rows**, three devices:
       `if (q)'   arm around `i++;'                       UB -- REJECTED
       `if (nxt)' arm around `D_8001F668 = 0;'            UB -- REJECTED
       `if (pc)'  arm around `idx = (idx + 1) % (...)'     safe but see below
     `pc' IS definitely assigned there -- `pc = &fl[idx];' is unconditional in
     the generation double loop, both dimension loops always run at least once
     (dims are 2..4), and the carve loop is only reachable with `nr >= 2',
     which requires that body to have executed.  So this one passes gate 2.
     **It still does not go in.**  Split: `if (pc)' ALONE is 774/196, worth
     ONE row; stacked on the `lim' pair it is **774/208, twenty-one rows WORSE
     than the `lim' pair by itself**.  So devsweep's apparent 7-row gain at
     that site was almost entirely its two uninitialised reads, and the one
     legitimate device in its answer is actively harmful in combination.
     REJECTED on the composition, not on the gate.
   **THAT IS THE REVERSE OF "changes that only pay together", and it is worth
   naming: two individually-POSITIVE changes that are strongly NEGATIVE in
   combination.** The brief has the forward case (inert or worse alone,
   good together); this is the same warning read backwards, and the only way
   to see either is to measure every subset rather than the tool's answer.
   So the tally for the whole sweep cycle on this park: of the eleven distinct
   finds the two tools have reported across all bodies, THREE were real and
   safe (`do-while', `if (y)', and now the `lim' pair -- 7, 11 and 10 rows,
   all in the body), one was safe-but-anti-synergistic (`if (pc)'), one was a
   1-row regression that only read as a win on top of UB, and six were the
   uninitialised-condition class.
   `stmtsweep': 0 movable assignments, final 286/778 -- genuinely empty.
   `partsweep': 4 expression groups (`&D_800E2970_s[idx]' over {q, rc, room},
   `0' over {i, nr}, `D_800E2970_s' over {base, q},
   `(idx + 1) % (...)' over {idx, j}), 11 partitions, NO partition helps.
   `refsweep' on the 778-word body: nothing better than the base at gap 4 --
   every find traded words for rows (776/398, 776/327, 775/310, 774/314) and
   its key took them because `abs(words - 774)' dominates, which is the key
   inversion the brief warns about, seen directly.
   `refsweep' RE-RUN on the WORD-EXACT 774/251 body, where the key IS correct:
   its only round-0 improvement is the uninitialised `dd' pair at 246 (above).
   So on a word-exact body `refsweep' has nothing safe for this function, and
   `stmtsweep', `partsweep' and `widthsweep' are all genuinely empty as well.
   Every one of the five sweeps has now been run on a word-exact body; the
   only safe finds in the whole cycle were devsweep's two, and both are in the
   live body.
   MEASURED AND REJECTED ON THE 787/778-WORD BODIES:
   - `y++; y--;' BEFORE `rh = 5;' -- `refsweep's own best find, and it is a
     TRAP.  On the 787-word body it is **775 words / 368 rows**, i.e. a gap of
     +1, and `refsweep's ranking key `(abs(words - target), rows)' therefore
     prefers it to everything else and swept two more rounds from it.  Its
     histogram is `addu +8 / lhu -6 / sh -6': the pair pushes `y' OUT of the
     target's 0x80($sp) slot and into a callee-saved register, so twelve
     `lhu'/`sh' pairs the target really has disappear and eight `addu' copies
     the target does not have appear.  The word count moved 12 the right way
     while the SHAPE got further from the target -- the brief's
     "new nonzero mnemonic class the target does not have" test, failing.
     Stacked on the two `nr' pairs it is **771 words / 374 rows**: three words
     SHORT and 88 rows worse than 778/286.  REJECTED on shape, twice.
   - `nr' pair counts other than 2: see the saturation table above.
   - TWO MORE SAFE DUPLICATED ARMS, BY HAND, on definitely-assigned `x' in the
     carve loop, to see whether a second one compounds: `if (x)' around
     `room->unk_0C = 1;' is **783 words / 290 rows** and `if (x)' around
     `D_8001F668 = D_8001F668 + 1;' is **783 words / 423 rows**.  Both are
     NINE words long -- unlike the `*cc = *cc - 1;' site, these statements
     store through a pointer/symbol and the duplicated arm emits real code
     rather than collapsing.  So the device is NOT free wherever it is placed
     on this body; the `*cc' site is special and placement is the whole value,
     exactly as the brief says.  REJECTED.
   - `insn_count' DOUBLING VIA `base = D_800E2970_s;'.  The brief's free
     `move_movables' budget doubling -- take a statement sitting just above the
     outer loop and write it as the first statement of the inner loop -- aimed
     at visit 1's item 2 (the candidate hoists `%hi(D_8001F668)' out of the
     0x400 loop and the target does not).  Moving `base = D_800E2970_s;' from
     above the `do' into the `for (i = 0; ...)' search loop is
     **796 words / 491 rows**: 9 words and 115 rows WORSE.  The precondition
     fails -- `base' is READ inside that loop, so this is not the free
     statement move the lever wants.  REJECTED.
   ===================================================================
   VISIT 3's SWEEP STATUS -- WHAT WAS RUN, ON WHICH BODY, AND WHAT IS NOT
   ===================================================================
   READ THE BODY A SWEEP NUMBER BELONGS TO.  Visit 3 produced five distinct
   bodies (778/176, 776/193, 775/192, 774/186, 774/183) and a sweep on one
   says nothing about the others -- which is exactly how the `i' pair was
   found, after four bodies of clean negatives on the same tool.
   `refsweep' ON THE 775/192 BODY -- RUN TO COMPLETION (both rounds, `final'
   line printed), and this is where the last word AND three more rows came
   from.  Base confirmed at 192 rows / 775 words by the tool and independently
   by hand, so the run is not contaminated.  Round 0 reported five cells:
       775 / 187   `dd++/--' before `*(s32 *)cnt[i] = 0;'   UB -- REJECTED
       774 / 309   `x++/--'  before `D_800E2970_s[idx].unk_0A = 1;'
       774 / 263   `y++/--'  before the init loop's `}'
       774 / 200   `y++/--'  before `func_lo16_8001CE44((s16 *)q, idx);'
       774 / 186   `i++/--'  before `fl[i] = ...'           SAFE -- KEPT
   The `dd' cell is the SAME uninitialised-`dd' basin this tool has offered on
   every body of this park (`dd' is assigned only inside the carve loop, and
   that statement is in the FIRST init loop); it is now the seventh time.  The
   three other 774-word cells are safe but far worse, and the `y' ones are
   worth recording as evidence AGAINST route 2 of the $s6 dispute below: more
   references on `y' is the wrong direction.
   Round 1, swept from the 774/186 body it had just reached:
       774 / 183   `q++/--' before `q->unk_02 = 2;'          SAFE -- KEPT
   and its final answer was 774/183 with those two devices.  **FOR ONCE
   `refsweep's FINAL ANSWER WAS USABLE AS GIVEN** -- both of its devices pass
   the gate and both are in the live body -- which is the first time either
   sweep has managed that on this park in eight runs.  It was still split and
   re-measured cell by cell rather than taken from `best.c':
       `i' pair alone (on 775/192)        774 / 186
       `q' pair alone (on 774/186)        774 / 183
       `q' pair x2                        774 / 183   SATURATES AT ONE
       `q' pair moved BELOW `q->unk_02'   774 / 186   exactly INERT
       do-while REMOVED, `q' pair kept    774 / 193   so the do-while is
                                                      still worth 10 rows
   ALL FIVE SWEEPS WERE THEN RUN TO COMPLETION ON THE LIVE 774/183 BODY, each
   with its base confirmed at 183 rows / 774 words by the tool itself:
     * `widthsweep'  -- **"no width change helps"**.  Note what it did NOT
       offer this time: `s16 -> s32 cx', which it proposed on every earlier
       body, is gone from its answer, because on a word-exact body it would
       make the candidate 4 words SHORT.  That is the ranking-key inversion
       correcting itself once the body is word-exact, exactly as the brief
       predicts.
     * `stmtsweep'   -- **0 movable assignments**, "no safe move helps".
     * `partsweep'   -- 4 expression groups, 11 partitions
       (`&D_800E2970_s[idx]' over {q, rc, room}, `0' over {i, nr},
       `D_800E2970_s' over {base, q},
       `(idx + 1) % (...)' over {idx, j}): **no partition helps**.
     * `refsweep'    -- complete, and its two finds are both in the body
       (above).  A further round has nothing.
     * `devsweep'    -- complete (one round, 3348 candidates, `final' printed),
       ONE find: `if (nxt)' duplicated arm around `qq[1] = 0;' at 774/181.
       **IT IS THE UB BASIN AGAIN AND THE PROOF IS MEASURED, NOT ASSUMED.**
       `qq[1] = 0;' is in the FIRST D_8001F6A8 init loop; `nxt' is first
       assigned `nxt = idx;' inside the carve loop, hundreds of instructions
       later, so the condition reads an indeterminate value.  Re-placing the
       SAME duplicated arm at the SAME statement on a definitely-assigned
       condition:
           if (qq)   774 / 183   EXACTLY INERT  (`qq' assigned on the line above)
           if (i)    774 / 183   EXACTLY INERT  (`i' is the loop counter)
       so all two rows are the uninitialised read and none of them is the
       device.  REJECTED.  That is the **eighth** body on which `devsweep's
       round-0 best here has been an uninitialised condition, now cycling
       through `cc', `cn', `q' and `nxt'; its `best.c' is a different program
       for the eighth time.
   **SO ALL FIVE SWEEPS ARE NOW COMPLETE NEGATIVES ON A WORD-EXACT BODY WITH
   NO COMPENSATION IN IT.**  By the brief's own rule that is the point at
   which cross-loop-boundary statement placement and the permuter are the
   remaining spaces -- and the one named, derived, unmeasured placement target
   is the $s6 dispute below, which NO sweep can reach because its carrier does
   not exist as a name yet.
   ===================================================================
   VISIT 4b, 2026-12-02 -- 140 -> 127, ALL OF IT PLAIN C
   ===================================================================
   LIVE BODY: 774 words, 774 target, 127 ALIGNED ROWS.  Three changes against
   the committed 774 / 140 body, no device added, no new local, no cast, no
   width, and one device DELETED:
       140 / 774   committed
       130 / 774   + `rn->unk_0C = 1;' moved ONE statement later       (-10)
       128 / 774   + the first search loop's `idx' update split in two  (-2)
       127 / 774   + the second search loop's `j' update split in two   (-1)
       127 / 774   + the `idx++; idx--;' pair DELETED (byte-identical)
   All three are derived from the target's own stream and each is written up
   at its site in the body.  VERIFIED FROM A PRISTINE SPLICE of committed
   `csrc/': `parksplice' -> 774 words, 127 aligned differences; `ovlverify'
   -> target 774 words, candidate 774 words; `relcand' ok (4 data symbols, 31
   calls, 0 mismatch); `parkcheck' 6 parks 0 bad; `clang-format' no
   replacements.
   THE TWO SPLITS ARE THE SAME LEVER TWICE, AND IT IS THE HOLE THE BRIEF
   NAMES.  `x = (x + 1) % N;' makes gcc compute the sum into a TEMP
   (`addiu $v0,$s2,0x1' / `div $zero,$v0,$v1' / `mfhi $s2'); written as
   `x = x + 1; x = x % N;' it updates IN PLACE, which is the target's stream
   exactly (`addiu $s2,$s2,0x1' at 0x8001A344, `div $zero,$s2,$v1' at
   0x8001A34C).  **`stmtsweep' reports ZERO movable assignments in this entire
   body** -- every assignment in it carries a `[', a `->', a deref or a call,
   which are exactly what it skips -- and it does not consider a chained or
   compound assignment at all, so no sweep in the toolbox can reach either
   split.  THIRTEEN OTHER SPLITS WERE MEASURED ON THE 127 BODY AND NONE PAYS:
   `d = (d + 2) & 6', `d = (dd + 2) & 7', `D_8001F668 += 1', `fl[idx] -= 1',
   `*cc -= 1', `*cn -= 1', `nn = 1 << g->unk_14' then `- 4', the two
   `func_800A6DA4' sums for `rx'/`ry' and the one for `rh' are all EXACTLY
   INERT at 774 / 127; `mm' split is 774 / 130, the initial
   `idx = (rand & 0xFFFF) % N' split is 774 / 132 and the `cx' split is
   776 / 187.  So the lever is specifically the IN-PLACE increment of a value
   the loop carries, not "split any expression".
   AND THE `idx++; idx--;' PAIR HAS GONE STALE, which is the brief's
   re-price-every-kept-device rule paying in the inert direction.  It was
   worth 1 row at 774/155.  On the 127 body the two bodies with and without it
   are not merely equal-scoring -- their 774-word instruction streams are
   BYTE-IDENTICAL (same md5) -- so it is deleted.
   THE MOVE'S MECHANISM, AND IT IS ONE FAULT WEARING TWO FACES -- A MISSING
   REGISTER MOVE AND A SURPLUS LOAD-SHADOW `nop'.  The target materialises
   the constant 1 ONCE and then COPIES IT between the two halfword stores:
       8001A4A4  addiu $t2, $zero, 0x1
       8001A4A8  sh    $t2, 0xC($t1)        room->unk_0C = 1
       8001A4AC  addu  $t1, $t2, $zero      <-- the copy
       8001A4B0  sh    $t1, 0xC($v1)        rn->unk_0C = 1
   With the two stores ADJACENT in the source the candidate gave both of them
   ONE register (`li v0,1' then `sh v0,12(s0)' / `sh v0,12(a0)'), so it was
   short exactly that `addu' -- the whole-body histogram's `addu -1'.  Across
   the same stretch it carried TWO `nop's where the target has one real insn
   and one `nop': the target fills the `lbu' shadow at 0x8001A48C with the
   `rn' chain's `addu $v1, $v1, $t0' and then pays its own `nop' at
   0x8001A4CC, while the candidate padded BOTH -- the `nop +1'.  Separating
   the two stores with the unrelated `D_8001F6A8' store splits the live range
   of the constant, gcc emits the copy, and THE COPY TAKES THE SLOT THE
   SECOND `nop' WAS PADDING (it comes out as `move t1,t2' at 0x8001A4CC).  So
   one change supplies the missing instruction and consumes the surplus one.
   The 0x8001A48C shadow is still a `nop' on the candidate side and still the
   `addu' on the target's -- that row is not closed, it is only no longer a
   WORD, because the two `nop' counts now balance.  Measured, whole-body:
       774 / 140   addu -1  lhu -1  lw +3  nop +1  or +1  sh -1  sll -1  sra -1
       774 / 130   lhu -1  lw +3  or +1  sh -1  sll -1  sra -1
   -- `addu -1' and `nop +1' close TOGETHER, which is what says they are one
   fault.  Per region the five nonzero regions and their nets are UNCHANGED
   (8 at -1, 23 at +2, 24 at -1, 25 at -1, 27 at +1); what changes is region
   27's composition, from `addu -1  nop +1  or +1' to `or +1' alone.  Region
   27 is now ONE ROW: the candidate spells the `cnt[nxt]' subscript add as
   `or v1,v1,v0' where the target has `addu $a0,$a0,$v0'.  Both are legal (the
   base is 4-aligned and the subscript is 0..3, so combine proves the bits
   disjoint); it is not a word.
   HONEST NOTE ON THE MOVE'S SHAPE, because the brief's store-order rule cuts
   the other way here.  In the TARGET the two `unk_0C' stores ARE adjacent
   (0x8001A4A8 and 0x8001A4B0) and the `D_8001F6A8' store comes after them at
   0x8001A4C4.  The 130 body emits `sh' room, `sb' D_8001F6A8, `sh' rn -- so
   the move buys the copy and the `nop' at the cost of a store ORDER that the
   target does not have, and those are position rows inside the 130.  It is
   still the right trade by both tests: the gate is words and the body stays
   774 with a cleaner histogram, and the metric is rows and it is ten better.
   The reason the order does not have to match is also in the brief: one base
   here is a SYMBOL (`D_8001F6A8') and the other a POINTER (`rn'), and sched
   disambiguates that pair and will move one across the other, so the target's
   listing order is no evidence about the target's source order.  **No
   adjacent-stores order reaches 130**: every permutation with
   `room->unk_0C' immediately followed by `rn->unk_0C' measures 132 or worse,
   and `refsweep' on the 140 body had already shown that a pure REFERENCE
   inserted between them (a cancelled pair) buys nothing -- it takes a real
   statement with a real effect to split the live range.
   THE RECORDED LEAD -- `sh1 = 1;' NAMED INSIDE THE CARVE LOOP -- IS REFUTED,
   AND THE WAY IT IS REFUTED IS THE POINT.  It was recorded at 776 / 128 on
   the 140 body: twelve rows better, two words long, both words landing in
   region 27 as `nop +2'.  On the MOVED body it is EXACTLY INERT:
       body                                   words / rows
       ------------------------------------   ------------
       committed                              774 / 140
       + `sh1' alone                           776 / 128
       + the statement move alone              774 / 130   <-- LIVE
       + both                                  774 / 130
   So `sh1' was never a twelve-row lever.  Ten of its twelve rows ARE the
   statement move's ten -- it reached them by giving the scheduler a spare
   insn inside the loop, at two words -- and the other two cost the two words.
   With the move in place it buys nothing at any price.  **A two-word price on
   a recorded lead is a reason to look for the SAME ROWS somewhere free, not
   only for a partner that pays the price.**  `sh1' was never in the park
   body -- it lived only in the previous visit's working copy -- and it should
   not be added now.
   THE 776 / 128 CELL IS A BASIN, NOT A SPELLING, AND THAT IS WORTH KNOWING
   IF A FREE WORD EVER TURNS UP.  With the two `unk_0C' stores ADJACENT (the
   140 order) and ANY redundant second set of a pointer inserted between them
   or just above them, the body lands on exactly 776 words / 128 rows:
       `rn = &base[nxt];' repeated between the two stores      776 / 128
       `cn = &cnt[nxt][...]' repeated there                    776 / 128
       `room = &base[idx];' repeated there                     776 / 128
       `sh1 = 1;' named in the loop (the recorded lead)        776 / 128
   -- four unrelated spellings, one cell.  So 128 rows is reachable at a
   fixed price of two words, and nothing found so far buys those two words
   back for less than eight rows (`devsweep's three wrappers, 774 / 136, and
   that cell is compensation).  Stacking any of those redundant sets ON TOP of
   the move is 774 / 130 (inert) or 774 / 141, and putting one after the
   `D_8001F6A8' store is 777 or 778 words -- so the move and the basin are
   alternatives, not a pair.  `cx = 1;' used as a carrier for the second store
   with the stores adjacent is 774 / 140, i.e. exactly the committed body.
   HOW THE MOVE WAS FOUND, because no sweep offers it.  The success block's
   nine statements were enumerated exhaustively: all 360 legal permutations of
   the six statements from `cn = &cnt[nxt][...]' to `rn->unk_0C = 1' (times
   duplicated-arm / plain `rn'), then a local search over all nine with the
   `D_8001F6A8' stores included.  Best word-exact cells:
       774 / 130   S1 S2 S3 S4 S5 S7 S6 S8 S9     <-- LIVE, and it is the move
       774 / 131   S2 S6 S3 S1 S4 S5              (a four-statement rotation)
       (the same single-move-and-swap search was RE-RUN on the 127 body after
       the two splits landed and the live order is still the local optimum)
       774 / 132   best cell with PLAIN `rn' and no duplicated arm
       774 / 136   best cell inside the six-statement space alone
   (S1 `cn' assign + its pair, S2 the `if (y)' arm, S3 `*cc = *cc - 1',
   S4 `*cn = *cn - 1', S5 `room->unk_0C', S6 `rn->unk_0C', S7/S8 the two
   `D_8001F6A8' stores, S9 the counter bump.  The constraint set is S1 before
   S4, S2 before S6, S9 after S7 and S8; every other order is legal because
   `cnt' is a local array, `base[]' and `D_8001F6A8' are distinct globals, and
   both `unk_0C' stores write the same constant so even an idx == nxt alias
   is order-insensitive.)  `stmtsweep' moves a simple ASSIGNMENT in its block;
   `rn->unk_0C = 1' is a store through a pointer, so it is outside that space,
   and it is outside every other sweep's space too.
   THE TWO SWEEPS LEFT RUNNING ON THE 776 / 128 BODY BOTH FINISHED AND BOTH
   ARE SUPERSEDED.  `refsweep' paid the two words back with an `rx++; rx--;'
   pair at 774 / 139; `devsweep' paid them with three `do { } while (0)'
   wrappers at 774 / 136 -- and that cell is COMPENSATION: its region 20 reads
   `addiu -1  j -1', i.e. it buys region 27's two `nop's by DELETING two words
   the target has.  Both are worse than 130 and neither is in the body.  The
   full subset table of devsweep's three devices plus refsweep's pair on the
   776 / 128 body, for the record, is 775 / 135, 775 / 138, 776 / 134,
   774 / 139 alone and 774 / 136 for all three devices; every cell that
   includes the `rx' pair with any device is 772 or 773 words.
   A THIRD $s6 ROUTE, MEASURED AND REFUTED ON THE 130 BODY -- AND IT IS THE
   ONE THE CLUSTER'S SHAPE ASKS FOR.  The 23/24/25 histogram says the target
   re-reads `y' (`lhu 0x80($sp)') and re-extends it (`sll'/`sra') inside the
   inner loop while the candidate keeps the extended value in $s6 and reloads
   the `cnt' base from a spill slot instead.  The extension is a LOOP
   INVARIANT in the candidate, and `loop.c:804' only makes a movable of a
   pseudo with `n_times_set == 1' -- so giving `y' a SECOND SET inside the
   carve `do' loop should stop the hoist outright, and unlike the park's
   refuted route 2 it does not need the carrier to survive cse, because the
   extension stays anonymous.  It does stop it and it costs SIX WORDS:
       `y++; y--;' after the `lim' pair, in the loop     780 / 306
       `y++; y--;' after `cc = &cnt[idx][...]'           780 / 337
       `y++; y--;' just above `i--;'                     780 / 294
       `x++; x--;' after the `lim' pair                  777 / 198
       both `x' and `y' pairs after the `lim' pair       784 / 341
   So the hoist is not a defect the candidate can simply give up: un-hoisting
   the extension costs three words per coordinate.  **Route 3 is refuted on
   PRICE, which is a different refutation from routes 1 and 2** (route 1 cost
   five words on the carrier, route 2 was inert because cse deleted the
   carrier before `loop.c' saw the second set).  Whatever closes 23/24/25 has
   to move `room' into the 0xA0 spill slot and `cnt + idx*4' into a register
   -- which is what the target does at 0x8001A3B4..0x8001A3B8 (`addu $v1' then
   `sw $v1, 0xA0($sp)' for `room', keeping `$s7' for the `cnt' base) and the
   candidate does exactly backwards (`addu $s0' keeps `room' in a register and
   `lw $t1, 0xA0($sp)' reloads the `cnt' base).  That is the pair to price
   next, and it is an allocation decision about `room', not about `y'.
   Region 23 says the same thing from the other end: the target emits ONE
   `addiu $t1, $sp, 0x20' (`&fl') and spills only that, to 0xA8; the candidate
   emits that AND `addiu $t2, $sp, 0x30' (`&cnt') and spills BOTH, which is
   the `addiu +1  sw +1'.
   AND THE OBVIOUS WAY TO FREE THAT REGISTER IS CLOSED: `room' CANNOT BE
   DELETED.  Its carve-loop role is a single read (`room->unk_0C = 1'), so the
   brief's "sometimes the name IS the fault" lever applies on its face -- and
   it is seven or eight words SHORT every way it is spelled, because the live
   name across the two calls is what stops the address being recomputed:
       `base[idx].unk_0C = 1' and the set deleted        767 / 168
       `D_800E2970_s[idx].unk_0C = 1' and the set deleted 769 / 175
       the set MOVED to immediately above its own use     766 / 181
   So the 0x8001A3B4 `addu' plus its spill is a shape the candidate has to
   KEEP; what has to change is which of the two values ends up in 0xA0($sp).
   AND THE `move_movables' insn_count DOUBLING IS REFUTED AT A SECOND
   POSITION, not just the one visit 3 tried.  The brief's free doubling wants a
   statement that already sits above the outer loop written as the first
   statement of an INNER loop, and it only works when the emitted code comes
   out BYTE-IDENTICAL.  `base = D_800E2970_s;' is still the only candidate
   (`idx' and `d' are both re-assigned inside the loop, so neither is a
   movable at all).  Visit 3 measured it inside the `for (i = 0; ...)' search
   loop at 796 / 491; inside the carve `do' loop it is 785 / 337 at the top of
   the body and 785 / 337 one statement lower.  Eleven words either way, so
   the inner hoist is not giving the pointer back unchanged and the doubling
   is unreachable on this body.
   WIDTHS RE-PRICED ON THE 130 BODY, because `s16 d' was taken at 204 rows and
   the allocation has moved 74 since: `s16 d' 774 / 130, `u16 d' 774 / 130
   (identical), `s32 d' 774 / 131 -- and `s32' is worse in SHAPE too, moving
   region 27 to `lh +1  lhu -1  or +1'.  `s16' stands.  Four spellings of the
   `cn' address were also measured and three are exactly inert
   (`cnt[nxt] + k', `&cnt[nxt][0] + k', `(u8 *)cnt + nxt * 4 + k' all
   774 / 130; `&cnt[0][nxt * 4 + k]' is 774 / 132), so region 27's `or' is not
   reachable by re-spelling the subscript.
   LEAVE-ONE-OUT, RUN TWICE -- ON THE 130 BODY AND AGAIN ON THE 127 BODY.
   Every remaining device still pays on both; the `idx' pair is the only one
   that went inert, and it is deleted:
       device dropped              on 130      on 127
       -------------------------   ---------   ---------
       the `room' pair             774 / 140   774 / 137
       the `lim' pair              774 / 140   774 / 137
       the `q' pair                774 / 136   774 / 133
       the `cn' pair               774 / 131   774 / 128
       the `idx' pair              774 / 131   774 / 127  <-- INERT, DELETED
       either `nr' pair            764 / 318   764 / 315
       both `nr' pairs             763 / 317   763 / 314
       `if (y)' arm -> plain `rn'  775 / 161   (not re-run)
   The arm's condition was swept on the 130 body: `if (x)' is the next best at
   774 / 135 and the other twelve names measure 775 to 779 words, so `if (y)'
   stands.
   ===================================================================
   VISIT 5, 2026-12-02 -- 127 -> 119, THE PERMUTER ON THE 127 BODY, AND THE
   CALLS-CROSSED LEVER REFUTED ON PRICE WITH THE MECHANISM CONFIRMED
   ===================================================================
   LIVE BODY: 774 words, 774 target, **116 ALIGNED ROWS**.  FOUR changes
   against the committed 774/127 body, all four from permuter runs and all
   four in plain C -- no device added, no cast but one, no width change:
       127 / 774   committed
       122 / 774   + `*cn = *cn - 1;' carried through the DEAD `nr'    (-5)
       120 / 774   + `s16 *pm = &g->unk_16;' dereferenced in `nr < 2'  (-2)
       119 / 774   + `i = 4;' moved two statements earlier             (-1)
       116 / 774   + `nxt = (s16)idx;' instead of `nxt = idx;'         (-3)
   The first three came from a run on the 127 body, the fourth from a second
   run on the 119 body.  Each is written up at its site in the body with its
   own measured table.  VERIFIED FROM A PRISTINE SPLICE of committed `csrc/':
   `parksplice' -> 774 words, 116 aligned differences; `ovlverify' -> target
   774 words, candidate 774 words; `relcand' ok (4 data symbols, 31 calls, 0
   mismatch); `parkcheck' 5 parks 0 bad; `clang-format --dry-run --Werror'
   clean; no trailing whitespace.
   LEAVE-ONE-OUT ON THE 116 BODY -- every change and every inherited pair
   still pays, and TWO OF THEM PAY MORE THAN WHEN THEY WERE TAKEN:
       dropped                      on 116
       --------------------------   ---------
       the `nr' carrier on `*cn'    774 / 121   (worth 5, unchanged)
       `pm'                         774 / 118   (worth 2, unchanged)
       the `i = 4' move             774 / 119   (worth 3, was 1)
       the `(s16)' cast on `nxt'    774 / 119   (worth 3)
       the `lim' pair               774 / 126   (worth 10)
       the `cn' pair                774 / 117   (worth 1)
   And the rows visit 5 REJECTED were re-crossed on the 116 body and all three
   are still rejected: `base[idx]' -> `D_800E2970_s[idx]' is 774/124,
   `base[j]' -> `D_800E2970_s[j]' is 776/120, and the calls-crossed `j' lever
   is 777/139.
   THE PERMUTER RUN, AND ITS RANKING INVERTED FOR THE SIXTH TIME ON THIS
   PROJECT AND THE SECOND TIME ON THIS FUNCTION.  Re-imported from the 127
   body (`permimport --source' on an `onefunc' standalone) and run 5 minutes
   at 4 jobs: **base=5490**, 12913 iterations, 43.0/s, best=4670, 45 finds.
       the find's own score    its words / rows      rank by score
       -------------------     ----------------      -------------
       4670  (best score)      773 / 129             1 of 45
       5455-4                  774 / 122  <- ADOPTED 41 of 45
       5455-3                  774 / 124             42 of 45
       5430-1                  774 / 125  <- ADOPTED 37 of 45
       5375-2                  774 / 126  <- ADOPTED 22 of 45
   -- the adoptable find ranked **41st of 45 by score**, and the top-scoring
   find LOSES A WORD.  Of the 45 finds only **15 are word-exact**; the other
   30 run 772 to 782 words.  Screening cost nothing: each find's own
   `source.c' under its `output-NNNN-N' directory is a ONE-FUNCTION file,
   because the import source was a standalone, so `aligndiff` runs on each in
   **0.11 s** -- all 45 screened on words and rows in under a minute, against
   `measure_finds.py`'s whole-unit splice.  **And the permuter's own base.c
   measures 774/127 through that same path, which is what makes the screen
   trustworthy.**
   (DO NOT write that directory glob in park prose with a star immediately
   followed by a slash: those two characters end this comment, and `parkcheck'
   then reports the file's real terminator hundreds of lines later as a stray
   one.  It cost a round trip here.  Spell the directory out, as above.)
   READING THE FINDS AS C IS NOT OPTIONAL AND IT PAID AGAIN.  `output-5325-2',
   774/130, had **DELETED THE ENTIRE CARVE BLOCK** -- the `do' loop, the
   direction search, both `D_8001F6A8' stores and the `i <= 0' arm, about 60
   lines -- and was still word-exact and only 3 rows worse than the park.  A
   screen on numbers alone would have ranked it sixth of the word-exact finds.
   `output-4930-1' (774/129) only moves `*cn = *cn - 1;' up four statements and
   is a legitimate but worse placement.
   HOW TO READ A FIND AS C AT ALL, because this cost half an hour.  The
   permuter reprints the whole function with its own pycparser printer (2-space
   indent, `*((s32 *) X)' for `*(s32 *)X', comments GONE), so `diff' against
   the park body is pure formatting noise and `permcheck.py's normalised
   statement diff drowns in it too.  **Print the BASE through the same
   printer** and the diffs come out one hunk each:
       import sys; sys.path.insert(0, 'vendor/decomp-permuter')
       from src import ast_util            # cwd must be vendor/decomp-permuter
       ast_util.to_c(ast_util.parse_c(open('nonmatchings/FUNC/base.c').read()))
   1. THE `*cn' DECREMENT THROUGH `nr' -- 5 ROWS, AND THE CARRIER'S IDENTITY
   IS THE ENTIRE LEVER.  `nr = *cn; *cn = nr - 1;' in place of
   `*cn = *cn - 1;'.  This looks like visit 4b's in-place-split lever and it
   is NOT: every other carrier for exactly the same two statements is
   **EXACTLY INERT**.  A fresh `s32'/`s16'/`u8' local, and the dead-here `cy',
   `cx', `rx', `ry', `r', are all 774/124 on the pm/i4 body -- as are
   `*cn = *cn; *cn = *cn - 1;', `*cn -= 1;' and `(*cn)--;'.  `mm' and `rh' are
   774/130, `pc' 774/142, `rw' 774/148, `q' 774/196, `y' 779/285, `x' 772/250,
   and `nn', `j', `rc' and `dd' lose word-exactness outright.  `nr' pays in
   either statement order.  So what moved is **`nr's own allocno**, not the
   shape of the decrement, and the honest generalisation is the brief's
   cross-value-merge one: **a DEAD local used as scratch inside a loop is a
   register lever, and which dead local you pick is the whole measurement.**
   An `nr++; nr--;' pair added in the same loop on top of this is exactly
   inert, which says `nr' already has everything that loop can give it.
   GATE: `nr's last read is `D_80081468h[3] = nr;' / `if ((s16)nr < 2)' above
   the whole arm and nothing below reads it, so this is legal.  `*cn' is
   `u8 *' and `nr' is `s32'; `*cn - 1' promotes to int and truncates on store
   exactly as `nr - 1' does.
   2. `pm' -- 2 ROWS, AND IT HAS TO BE A DEREFERENCED POINTER.  The permuter
   produced it as `s16 *new_var = &g->unk_16;' hoisted above
   `func_lo16_80017560()' with `mm = (1 << *new_var) - 4;'.  Characterised on
   the cn/i4 body (774/121 without it):
       `s16 *pm;' declared, never set or used            774 / 121  inert
       `pm = &g->unk_16;' set, `*pm' never used          774 / 121  inert
       `gm = g->unk_16; mm = (1 << gm) - 4;' (s32 temp)  774 / 121  inert
       `u16 *pm' set and dereferenced                    774 / 120
       the dead `s8 *pc' cast and dereferenced           774 / 120
       the dead `u8 *qq' cast and dereferenced           774 / 120
       `s16 *pm' set and dereferenced          <- KEPT   774 / 119
   So it is not "an extra local" and not "a temp for the field read": it is a
   live `s16 *' whose deref is what the loads get re-ordered around.  POSITION
   is free over a RANGE -- above `nn', above `mm', and hoisted clear out of the
   arm above `func_lo16_80017560()' are all 774/119 -- but at the top of the
   function beside `g = (UnkDngLo16Grid *)D_8008333C;' it is 776/135, so the
   range has an edge.  The DECLARATION's position is free (last in the block is
   also 774/119).  Also measured: a second pointer `pn = &g->unk_14' for `nn'
   on top of `pm' is exactly inert at 774/119, and `pn' INSTEAD of `pm' (i.e.
   the same device on `unk_14') is 774/121 -- `unk_16' specifically.
   THE SECOND RUN, ON THE 119 BODY -- base=5280, 15242 iterations, 42.3/s,
   best=4605, 34 finds, 6 minutes at 4 jobs.  **Only FIVE of the 34 finds are
   word-exact**, and the one that pays ranked 14th of 34 by score:
       output-5145-1   774 / 116  <- ADOPTED, as `nxt = (s16)idx;'
       output-5235-1   774 / 119  SEMANTICALLY WRONG -- see below
       output-4720-1   774 / 129
       output-5240-2   774 / 129
       output-5255-1   774 / 129
   AND THE SECOND RUN PRODUCED THE SECOND WRONG BODY OF THE DAY, THIS ONE
   SCORING EXACTLY LEVEL WITH THE PARK.  `output-5235-1' (774/119, the same
   as the base it was found on) **deletes `u8 *cn' and reuses the `s16 *pm'
   from change 2 as the `cnt' pointer**: `pm = &cnt[nxt][((dd + 4) & 7) >> 1];'
   then `nr = *pm; *pm = nr - 1;'.  That is a 16-bit load and a 16-bit STORE
   into a `u8 cnt[0x10][4]' array -- it clobbers the neighbouring counter.  A
   screen on numbers alone would have read it as "equal to the park and
   therefore harmless"; it is a different program.  Together with visit 5's
   first run (`output-5325-2' had deleted the whole carve block) that is two
   wrong bodies out of 79 finds in one visit, one of them at parity.
   3. `i = 4;' MOVED TWO STATEMENTS EARLIER -- 1 ROW WHEN TAKEN, 3 ON THE
   116 BODY, AND THE LEVER IS ONLY
   "NOT ADJACENT TO THE LOOP HEADER".  Above `y = idx / ...', between `y' and
   `x', and between `x' and `nxt' are all 774/119; after `nxt = idx;' and at
   its old place immediately above the `do' are 774/120.
   THE THREE ARE NOT INDEPENDENT AND THE FULL SUBSET TABLE SAYS SO -- one
   pair is ANTI-additive and a fourth find is only good ALONE:
       change(s)                      words / rows
       ----------------------------   ------------
       (committed)                    774 / 127
       cn-via-nr                      774 / 122
       base[idx] -> D_800E2970_s[idx] 774 / 124   (`output-5455-3')
       pm                             774 / 125
       i = 4 moved                    774 / 126
       cn + pm                        774 / 120
       cn + i4                        774 / 121
       cn + bare-subscript            774 / 124   <- 2 rows WORSE than cn alone
       bare + pm                      774 / 122
       bare + i4                      774 / 122
       pm + i4                        774 / 124
       cn + pm + i4         <- LIVE   774 / 119
       bare + pm + i4                 774 / 120
       cn + bare + pm                 774 / 122
       cn + bare + i4                 774 / 122
       all four                       774 / 120
   **`output-5455-3' is a real 3-row find on the committed body and a 1-row
   REGRESSION on the live one.**  It replaces `base[idx].unk_0A' with
   `D_800E2970_s[idx].unk_0A' in the first search loop -- the same
   delete-the-name lever as visit 3b's `q' find, at a second site, and legal
   because `base = D_800E2970_s;' is unconditional above it.  It and the
   `cn'-via-`nr' change are competing for the same thing; **do not stack them,
   and re-cross `output-5455-3' if the `cn' change is ever dropped.**  On the
   live body `base[j]' -> `D_800E2970_s[j]' in the SECOND search loop is
   776/123, i.e. two words long.
   ===================================================================
   JOB 2 -- VISIT 4b's CALLS-CROSSED LEVER: MECHANISM CONFIRMED OFF THE
   DUMP, REFUTED ON PRICE AT THREE WORDS
   ===================================================================
   Visit 4b's register reading said the second search loop's index sits in
   caller-saved `$a3' where the target uses `$s7', and that `global.c:927's
   calls-crossed gate is binary, so the question is whether that index can be
   made to cross a call.  **BOTH HALVES ARE NOW ANSWERED AND THEY ANSWER
   DIFFERENTLY: it CAN, and it costs words.**
   FIRST, THE READING IS CONFIRMED OFF THE `.lreg'/`.greg' DUMP OF THE LIVE
   BODY, not inferred.  `j' is pseudo **99**: `Register 99 used 28 times
   across 18 insns; GR_REGS or none' -- **NO `crosses N calls' clause at all**
   -- and `;; Register dispositions:' reads `99 in 7', i.e. `$a3'.  That is
   exactly the gate: zero calls crossed, `used1' comes from `fixed_reg_set',
   and `find_reg's ascending scan takes the lowest free caller-saved register.
   SECOND, A LIVE RANGE THAT CROSSES THE CALLS WAS CONSTRUCTED WITHOUT
   CHANGING SEMANTICS, AND IT FIRES.  Write `j = idx;' above the direction-
   search `do' loop and the arm's initialiser as `j = (j + 1) % N;': `idx' is
   not touched between, so the value is identical, nothing is hoisted, and
   only a COPY is added -- but `j' is now live across
   `func_lo16_8001A710', `func_lo16_8001A768' and `func_lo16_8001AC4C'.  On
   that body the dump reads `Register 100 used 32 times across 103 insns;
   dies in 2 places; **crosses 3 calls**' and `100 in 19' -- **$s3, a
   callee-saved register.**  The gate did exactly what `global.c:927' says.
   THIRD, EVERY ROUTE TO IT IS WORDS LONG:
       `j = idx;' after `nxt = idx;'                      777 / 143
       `j = idx;' after `room = &base[idx];'              777 / 142
       `j = idx;' after `i = 4;'                          777 / 143
       `j = idx;' after `y = idx / ...'                   777 / 144
       `j = idx;' as the first statement of the `do'      777 / 142
       the same with the arm's update ALSO split in two   777 / 144
       the FULL hoist `j = (idx + 1) % N;' above the `do' 775 / 150 (two posns)
       --- control ---
       `j = idx;' above the `do' with the arm's init
         LEFT ALONE (a dead store, no range extension)    774 / 119  INERT
   **The control is what makes this a mechanism result rather than a price
   result.** The extra statement by itself is exactly inert; the three words
   appear only when the range actually spans the calls.  So the cost is the
   calls-crossed range, not the statement.
   AND EVEN WHEN IT FIRES IT TAKES THE WRONG REGISTER.  The target wants
   `$s7' (regno 23); the lever delivers `$s3' (regno 19), because there is no
   `REG_ALLOC_ORDER' on MIPS and `find_reg' scans ASCENDING, so `j' gets the
   lowest callee-saved register not already held across its range.  Reaching
   `$s7' would need the four below it occupied as well -- a second, separate
   condition that nothing here tests.  **So this is the same shape of
   refutation as the park's $s6 route 3: the mechanism is right, the price is
   three words, and it is three words in the direction that loses
   word-exactness.**  Do not re-derive the gate; it is settled.  The merge
   with `nxt' (774/132) and this (777/142) are now the two measured routes.
   ===================================================================
   WHERE VISIT 6 SHOULD START -- *** DONE.  SEE VISIT 6 AT THE TOP. ***
   ===================================================================
   ## THE PER-SYMBOL CENSUS SURPLUS ON `D_8001F668' IS EXPLAINED, PRICED, AND
   ## A DEAD END -- BUT IT YIELDS THE PARK'S LARGEST PAYER
   ## (dispatcher, 2026-12-02, measured on the 774/85 body)
   THE SURPLUS, from `shape2.py' per symbol: candidate `D_8001F668' HI 3
   against the target's 2, with 2 folded-lhu against 1 and 4 folded-sh against
   2 -- three extra lo-carrying accesses and one extra HI.  Found only because
   the gate was run PER SYMBOL; opcode 0x0F totals 57 against 57 and hides it.
   THE MECHANISM, and it is the obvious one: the second counting loop
   increments the global IN MEMORY on every iteration --
       (&D_8001F668)[1] = 0;
       for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
           if (q->unk_0C == 0 && q->unk_0A != 0)
               (&D_8001F668)[1] = (&D_8001F668)[1] + 1;
   -- where the target keeps the count in a register.  The loop body contains
   NO CALL and writes a different global from the one it reads, so a local
   counter is semantics-neutral here: nothing can observe the intermediate
   values.
   PREDICTION AND MEASUREMENT AGREED ON THE WORDS AND THE LEVER IS STILL
   UNAFFORDABLE.  I predicted the surplus was worth about three words; the
   local-counter form reads exactly three fewer.  Every form measured on the
   85 body, control re-measured at 774/85 each time:
       form                                            words / rows
       base                                              774 / 85
       local counter, store after the loop (s16)          771 / 99
       the same with an `s32' local                       771 / 98
       keep the zero-store, local, store after            773 / 98
       local initialised FROM the global, store after     773 / 98
       local, stored inside at the end of the arm         771 / 100
       carrier = the existing dead `dd' instead of a new
         local                                            775 / 94
   SO THE WHOLE FAMILY IS A PAYER, NOT A WIN: -1 to -3 words at +13 to +15
   rows.  Do not re-open it as a row lever.
   *** BUT THE -3-WORD CELL IS THE LARGEST PAYER THIS PARK HAS EVER HELD, and
   *** payers are what it has always lacked -- its two-sided grid found a payer
   *** and no payee over 16,833 + 11,426 cells.  Inventory as it stands:
   ***     `u8 nv = *cc;' hoist          -1 word at ZERO rows   (the best)
   ***     this family                   -1 .. -3 words at +13 .. +15 rows
   *** A -3-word payer is only worth spending if a payee costing three words
   *** buys MORE than fourteen rows.  The known payees do not: the cast at a
   *** use is +1 word at ZERO rows, so three of them land back at 774 words and
   *** 99 rows, worse than 85.  RECORDED SO THE ARITHMETIC IS NOT REDONE.
   ## THE PAYER IS REAL AND NO PAYEE IN THIS PARK CONVERTS IT
   ## (dispatcher, 2026-12-02, run 2 harvested and two axes swept on it)
   RUN 2's 42 FINDS, ALL SCREENED ON (words, rows): NO WORD-EXACT CELL BEATS
   85 -- the best 774 cells are two ties at 774/85.  The run's entire value is
   one payer.
   *** THE PAYER: 773 words / 83 ROWS.  One word SHORT and TWO ROWS BETTER
   *** than the live body.  Every earlier payer here cost rows or at best broke
   *** even (the `nv' hoist is -1 word at ZERO rows), so a payer that BUYS rows
   *** is new to this park.  Body and the permuter's own diff are preserved at
   ***   docs/dng-parks/bodies/func_lo16_80019AF8_payer_773_83.unit.c
   ***   docs/dng-parks/bodies/func_lo16_80019AF8_payer_773_83.diff.txt
   *** Two atoms: `D_8001F664 = 2;' wrapped in an instruction-free
   *** do-while(0), and `nr = *cc;' hoisted above the identical-armed `if (y)'
   *** with `*cc = (*cc) - 1;' becoming `*cc = nr - 1;'.  LEGAL: `nr' is
   *** already dead across that window because the ORIGINAL clobbers it two
   *** lines later with `nr = *cn;'; the if/else arms are identical and write
   *** only `rn'; nothing writes `*cc' between the hoist and its use.
   AND TWO PAYEE AXES SWEPT ON THAT BASE, BOTH NEGATIVE, BOTH WITH THE CANARY
   HELD AT 773/83 THROUGHOUT:
   * CANCELLED PAIRS -- 19 scalar locals x 16 sampled anchors, COVERAGE 304 of
     304 measured, 0 did not compile.  Best word-exact cell 774 / 85, a TIE
     with the live body (`dd' at one anchor), then 86, 87, 87, 87, 88...
     **The cheapest pair recovers the word and eats EXACTLY the two rows the
     payer bought.**  That is this park's standing rule measured one more time:
     a cancelled pair always costs rows, so it can never be the payee for a
     row-buying payer.
   * VALUE-PRESERVING CASTS -- every `name = RHS;' assignment to an `s16'
     local, rewritten `name = (s16)(RHS);'.  That class is semantics-neutral
     because the store already truncates.  9 s16 locals, 15 sites, COVERAGE 15
     of 15, and **ALL FIFTEEN ARE EXACTLY INERT at 773/83** -- one distinct
     outcome across the whole sweep.
   *** AND THAT INERTNESS IDENTIFIES THE PAYING CLASS, WHICH I HAD WRONG.  The
   *** cast that took 102 -> 101 is on `nxt', and `nxt' IS NOT AN `s16' LOCAL
   *** -- so that cast TRUNCATES rather than preserving, and that is why it
   *** changed codegen at all.  The free-word payee is therefore a TRUNCATING
   *** cast on a wider local, legal only where the value provably fits, which
   *** is exactly the class whose sweep floors are "systematically illegal"
   *** (they truncate a pointer or the -1 sentinel).  A value-preserving cast
   *** buys nothing.  SO THE NEXT PAYEE MUST BE FOUND SITE BY SITE WITH A
   *** LEGALITY ARGUMENT, NOT BY A SWEEP.
   WHAT WOULD CLOSE IT: a +1-word payee costing FEWER THAN TWO ROWS, composed
   with the 773/83 payer, lands 774 / <85.  Known payees: a truncating cast at
   a use is +1 word at ZERO rows (one is already spent in the live body); a
   cancelled pair is +1 word at +2 rows and therefore exactly breaks even.
   A SECOND truncating cast, legality-proved, is the shape of the next win.
   *** WHERE VISIT 10 SHOULD START.  The live body is 774/89 ON THE UNIT AS
   IT STANDS AFTER COMMIT 6de4cb1d; if another sibling lands in `ovl_dng_lo16'
   first, re-measure the committed body from a pristine splice before trusting
   any figure here -- that is how visit 8's base moved under it and how visit
   9 found its row.  Residue: net zero words, 85 independent rows, 4 branch
   displacements, `lui' 57 against 57, no `subu', no `or', and `nop' EXACT at
   74/74.  REGIONS 8, 26 AND 27 ARE CLOSED and the twelve-row spill-slot
   rotation is closed; regions 23 at +2 (`addiu +1  sw +1'), 24 at -1
   (`addiu -1  lw +2  sh -1  sw -1') and 25 at -1 (`addu +1  lhu -1  lw +1
   sll -1  sra -1') are UNTOUCHED by visit 9b and are what is left, together
   with a displacement-and-schedule residue in words ~500-620 (slots
   0xA0/0xA8, the `&fl'/`&cnt' address temps, pseudos 613/796/799).
   THE TWO LOWER-ROW CELLS STILL ON THE RECORD AND NOT TAKEN are in WHY 102
   AND NOT THE 100 in visit 8: a 774/100 emitting a `subu' the target has
   nowhere, and a 774/101 with 58 `lui' against 57.  Do not re-derive either.
   WHAT VISIT 9 CLOSED AND MUST NOT BE RE-RUN -- **51,391 measured cells
   across ten axes**, each measured on the base it is quoted against, and the
   six biggest measured AGAIN on the 774/89 body, where every one returned the
   same answer with the same internal ordering:
     * the NAME-SPLIT axis, EXHAUSTIVELY: every split point of every one of
       the 31 splittable locals in both the suffix and the prefix form, 3-way
       splits, cross-local compositions, and the new declaration's slot --
       4539 cells, 0 non-compiling, minimum = the base at every word count,
       and the same answer re-priced on the 774/101 allocation.  Seventeen
       cells are exactly inert and they are the natural disjoint-region
       splits; the axis saturates at the one split the body carries.
     * the MERGE MIRROR, the FULL ordered cross, same-type AND cross-type:
       930 pairs, 488 compiling, minimum = the base on both bodies.  The
       `crosses N call(s)' shortlist is tabulated in VISIT 9 with the
       no-allocno locals called out, so do not rebuild it.
     * the TWO-SIDED PAIR GRID: 5611 cells on visit 8's body and 5549 on this
       one with `(words, rows)' kept for every cell, plus 3612 compositions
       over k = 1, 2, 3 whose minimum is ONE ROW WORSE than the base.  Its
       only sub-base single cell is `refsweep's `cn' pair, rejected on the
       `or' for the fourth time.
     * `constsweep.py' and a widened version of its axis (1767 cells).
     * the WRAPPER axis on a new, clean-census one-word-short body (4124
       cells, floor 774/103 -- two rows worse than the cast that was taken).
     * the CAST-AT-A-USE axis, on both bodies and in two forms: assignment
       RHS and whole call expression (756 cells each), then argument and
       operand positions (624 cells).  **Its floor is systematically ILLEGAL**
       -- pointer truncations and a truncated -1 sentinel -- which is the
       fourth distinct kind of test a sweep floor fails in this park.
     * STATEMENT PLACEMENT across the 23/24/25 boundary, 480 cells: a 20-way
       plateau at the base, the lever being only that `i = 4;' sits above
       `nxt = (s16)idx;'.
     * ROUTE 1 re-based on the new unit (set position at all 181 anchors) and
       the TWO-POINTER route-1 space (24 cells) -- refuted on price, 773/109
       and 777 to 779 words respectively.
     * the park's standing 776/98 OFFER: it is 776/101 here and the -2-word
       change from outside the pair axis that it asked for composes to
       774/116.
     * AND THE 89 RE-PRICING IS ITSELF A RESULT.  Six axes were re-run on the
       774/89 body -- single splits (412 cells), 3-way splits (1318),
       cross-local split compositions (2206), the full merge cross (480
       compiling of 930), both cast forms (1380) and the whole pair grid
       (5441 compiling of 5611) -- **and every one returned the base as its
       minimum, with the same internal ordering it had on the 102 and 101
       bodies**: the same 17 inert splits, the same `dd' k=1 floor one word
       short, the same illegal pointer-truncation cast floor, the same
       `refsweep' `or' cell as the only sub-base pair cell.  A twelve-row
       allocation move did not move any of them.  That is worth recording in
       the direction the brief does NOT usually warn about: the standing rule
       is that a negative can invert after an allocation move, and here six
       negatives measured on three different allocations did not.
   WHAT IS OPEN, in order:
   (1) REGIONS 24 AND 25 ARE THE SAME CLASS OF FAULT REGION 26 WAS, AND THAT
       ONE FELL TO ONE CAST.  Both are -1 word with a sign-extension deficit.
       Read the rows: target 575 is `lhu $t2, 0x80($sp)' and 581/582 are
       `sll $a2, $t2, 16' / `sra $a2, $a2, 16', so the target SPILLS `y' as a
       halfword and RE-EXTENDS it at the func_lo16_8001A768 argument, where we
       emit `move a2,s6' from one extended copy kept in a callee-saved
       register.  Region 24's `sh -1' is the matching store.  The cast sweep
       as written reaches an assignment's RHS, a whole call expression, an
       argument and a binary operand -- it does NOT reach a cast INSIDE a
       subscript or a field store, and it cannot express "do not let cse keep
       one extended copy".  That is where the next row is.
   (2) REGION 23's SPILL OF `&cnt[0][0]' -- the mechanism is now READ and both
       source routes are refuted on price (VISIT 9's last section).  What is
       untried is shortening the hoisted address's live range WITHOUT naming
       it, i.e. stopping `loop.c's `move_movables' from carrying it to the
       preheader at all.  Priority is
       `floor_log2(refs)*refs*10000/live_length' and the hoist makes
       live_length the whole outer loop; route 1's flatness in the number of
       uses says refs is not the lever.  No axis this park has swept touches
       that decision.
   (3) **DECLARATION SCOPE ON EVERY OTHER LOCAL.**  Visit 9b's lever is new to
       this project and only ONE name has been tried with it, because `pc' was
       the only spilled declared local that CAN be narrowed (`x', `y', `lim'
       and `g' are live function-wide).  But the lever is not confined to
       spilled locals: narrowing any local's scope moves its pseudo across
       whatever body temps the intervening statements create, so it reorders
       stack slots AND allocno indices.  The displacement residue in words
       ~500-620 sits on slots 0xA0 and 0xA8 (pseudos 613, 796, 799 -- the
       `&fl'/`&cnt' address temps), and no declared local currently sorts
       above them; a scope narrowing is the only source-level way to put one
       there.  Nothing in this park has tried it.
   (4) The permuter has NEVER been imported on a body below 774/104, and the
       live body is FIFTEEN rows below that one.  Visit 8's run was worth
       nothing as found and everything in its rejected +1-word cluster, which
       is exactly where the cast would have shown up had the printer been able
       to emit it.
   (5) The route-1 line composed with the cast is 774/107 (pre-9b), and route
       1 is still the only change ever measured here that CLOSES REGION 23.
       It has NOT been re-based on the 89 body, and since 9b changed the slot
       layout rather than regions 23/24/25, route 1's own region map on the
       new base is unknown.
   AND TWO THINGS NOT TO UNDO: the bare `__asm__("")' is INERT and STAYS (the
   -52-word cross-jumping cliff is only proved not to fire on this
   allocation, and 9b moved the block it sits in without moving it), and
   nothing in this body reads an uninitialised local -- re-read why the `ncc'
   pair went before reintroducing one.
   AND ONE AXIS THAT IS NOW GENUINELY SPENT: the wider DECLARATION-ORDER
   permutation, re-based on the 89 body's 32 outer declarations -- 992 single
   relocations plus 9920 3-cycles, 10912 cells, 0 non-compiling, no
   word-exact cell below 89.  Do not spend anything there. ***
   SUPERSEDED BY VISIT 9, KEPT FOR THE 102 FIGURES:
   *** WHERE VISIT 9 SHOULD START.  The live body is 774/102 ON THE UNIT AS IT
   STANDS AFTER COMMIT 6de4cb1d; if another sibling lands in `ovl_dng_lo16'
   first, re-measure the committed body from a pristine splice before reading
   any figure here, because that is exactly how this visit's base moved under
   it.  Residue: FOUR regions, 23 at +2 (`addiu +1  sw +1'), 24 at +0, 25 at
   -1, 26 at -1, net zero words, 98 independent rows, only 8 opcode-class
   rows, 57 `lui' against 57, no `subu' and no `or'.  REGION 27 IS CLOSED.
   THE TWO LOWER-ROW CELLS THIS VISIT MEASURED AND DID NOT TAKE are written
   out in WHY 102 AND NOT THE 100 above, with their census: 774/100 emits a
   `subu' the target has nowhere, 774/101 has 58 `lui' against 57.  Do not
   re-derive either; either is a four-line edit if the rule ever changes.
   WHAT VISIT 8 CLOSED AND MUST NOT BE RE-RUN: the DECLARATION-ORDER axis, to
   a fixed point on SIX bodies and on BOTH units (3168 cells on the first
   alone, 0 non-compiling, canary every 256 -- and the find is the same
   relocation on both units); the `do'-`while (0)' DEPTH axis on both
   wrappers; the arm-condition sweep, re-run on the live body (17 conditions,
   `if (y)' still ties `if (y == 0)'); the WRAPPER axis on the one-word-short
   body (3552 cells, floor 774/100 old / 774/101 new, and that floor cell
   fails the census); the CANCELLED-PAIR axis two-sidedly on two bodies (6592
   and 6831 single cells plus 1142 and 1170 compositions, best cell the base
   both times); routes 2 and 4 of the $s6 dispute on both the main and the
   route-1 base (every spelling 4 to 21 words off); and the permuter on the
   774/104 body (64 finds, all read as C, three semantically wrong, nothing
   adoptable as found -- but the live body's `lim' wrapper came out of its
   rejected +1-word cluster).
   WHAT IS OPEN, in order:
   (1) THE NAME-SPLIT AXIS IS NEW AND IT PAID ON ITS FIRST SWEEP -- 5 rows for
       a word, and minus one word / minus five rows on all 64 permuter finds
       alike, with zero anchor failures.  Only `q', `room', `rc', `nxt' and
       the two tail-loop indices were tried.  `idx', `x', `y', `i', `j', `cc',
       `cn' and `base' all have sets in disjoint regions and NONE of them has
       been split, and the mirror -- MERGING a name across mutually exclusive
       arms, which the brief records as 6 rows elsewhere -- has not been tried
       here at all.  IT IS ALSO WHERE THE 776/98 CELL'S MISSING TWO WORDS
       SHOULD BE SOUGHT: the pair axis cannot pay for that cell, while a split
       is a word with rows attached.
   (2) The TWO-SIDED pair axis on the LIVE body.  `refsweep' has now been run
       there and its only find is shape-rejected (the `or'), and `devsweep',
       `stmtsweep', `widthsweep' and `partsweep' are clean negatives there --
       but `refsweep' sees only word-exact SINGLE insertions, so the two-sided
       grid is still open on this body; it was closed on old-unit bodies that
       carried the `ncc' hoist, and dropping that hoist moved the allocation
       and closed a region.  THE TOOL SWEEPS RUN AGAIN, so use them.
   (3) The route-1 line, 774/108 on the old unit -- four rows behind rather
       than eight, and still the only change that CLOSES REGION 23 and cuts
       the surplus `lw' from +3 to +1.  Its pair axis is closed (best
       word-exact cell 774/110) but the NAME-SPLIT axis on it is untried, and
       it has not been re-based on the new unit at all.
   (4) Statement placement across the 23/24/25 boundary, which no sweep
       expresses and which no visit has attacked.
   AND NOTE THE ONE DEVICE CLASS THE BODY NO LONGER HAS: nothing in it reads
   an uninitialised local.  Do not reintroduce one without re-reading why the
   `ncc' pair went. ***
   SUPERSEDED BY VISIT 8, KEPT FOR THE 107 FIGURES:
   *** WHERE VISIT 8 SHOULD START -- DONE, SEE VISIT 8 AT THE TOP.  The live body is 774/107.  Regions 8 and
   27 are closed, the body's only `or' is gone with the `cn' pair, and the
   whole residue is the 23/24/25 cluster at zero net words -- 101 independent
   rows.  WHAT IS CLOSED AND MUST NOT BE RE-RUN: all five sweeps on the 107
   body (one of them paid, the `ncc' pair; the other four are clean negatives
   with their bases printed in VISIT 7's SWEEP STATUS), the cancelled-pair
   axis in BOTH directions (5859 single cells plus 2925 two-sided
   compositions, best cell is the base), route 2 and route 4 of the $s6
   dispute at every spelling tried, and the permuter on the 109 body.  WHAT
   IS OPEN, in order: (1) the 774/115 ROUTE-1 BODY, which is the only change
   ever measured here that CLOSES REGION 23 and which cuts the surplus `lw'
   from +3 to +1 -- its own regions 24/25/26/27 have never been worked, and a
   permuter import from it has never been run; (2) the permuter on the 107
   body, which has never been imported; (3) statement placement across the
   23/24/25 boundary, which no sweep expresses.  The arm-condition sweep, the
   statements-into-the-arm sweep and the leave-one-out are all re-run against
   107 in VISIT 7, so those tables are current.  DO NOT re-derive route 1
   through `loop.c:804': the cancelled pair is exactly inert in six
   placements because cse folds it before loop runs, which is now a measured
   fact and not a reading. ***
   SUPERSEDED BY VISIT 7, KEPT FOR THE 109 FIGURES:
   *** WHERE VISIT 7 SHOULD START.  The live body is 774/109.  Regions 8 and
   27 are CLOSED and only the 23/24/25 $s6 dispute is nonzero (net zero
   words, and it owns the largest share of the 103 independent rows), so the
   whole remaining residue is now ONE named mechanism instead of three.  The
   two routes into it are in THE $s6 DISPUTE below: a NAMED `cnt' base
   written as `cnt[idx]'/`cnt[nxt]' through that name, and making `(s16)y'
   lose $s6.  Neither has been tried since the 130 body and both predate two
   whole-body histogram changes, so the figures in that section are the ones
   most likely to be stale.  Also free: delete the now-inert `cn++; cn--;'
   pair.  The permuter has now been run on 183, 149, 140, 127, 119, 116 and
   109; it has paid on five of the seven, and visit 6's run is the first on
   this function where the adoptable change was in NO surviving find -- it
   came out of the five `rh'-region finds that each lost a word.  **The
   sweeps remain untried on the 109 body, and unlike the four bodies they
   came back empty on, this one has a DIFFERENT whole-body histogram and a
   16-bit local they have never seen.** ***
   SUPERSEDED, KEPT FOR THE 116 FIGURES:
   **The live body is WORD-EXACT at 774/116 and carries NO compensation, AND
   THE ELEVEN ROWS VISIT 5 TOOK OFF MOVED NO REGION.  Re-measured on the 116
   body, the whole-body histogram is still `lhu -1  lw +3  or +1  sh -1
   sll -1  sra -1' -- byte-identical to the 127 one, no `nop' and no `addu'
   imbalance anywhere -- and the five nonzero regions are still 8 at -1, 23 at
   +2, 24 at -1, 25 at -1, 27 at +1.  Their compositions at 116 are
   8 `addu -1'; 23 `addiu +1  sw +1'; 24 `addiu -1  lw +2  sh -1  sw -1';
   25 `addu +1  lhu -1  lw +1  sll -1  sra -1'; 27 `or +1'.  So 23/24/25 is
   still the $s6 dispute (zero words net, a large share of the rows), region 8
   is still the missing copy and region 27 is still the one `or'/`addu'
   encoding row.  Visit 5's eleven rows all came out of the register-assignment
   and position classes without touching the five faults.**
   CUT THE REGIONS AT EACH SIDE'S OWN `jal's, NOT AT THE TARGET'S INDICES.
   There is no region tool in `tools/decomp'; cutting both streams at the
   TARGET's jal positions pairs misaligned words and printed **every region at
   net +0** on this body, which reads like a clean cancellation and is an
   artefact.  Cut candidate at the candidate's jals and target at the
   target's, region k to region k, and the park's map comes back exactly.
   ROW CLASSES AT 774 / 116, from `aligndiff --breakdown': **42 register-only,
   33 immediate/displacement, 9 opcode, 32 position**, and of the 116 rows
   **105 are independent and 11 are branch displacements** -- derivative of
   the position rows, not faults of their own.  So the honest residue is 105.
   The three tracks across visit 5 (127 -> 119 -> 116):
       class                      127   119   116
       ------------------------   ---   ---   ---
       register-only               46    42    42
       immediate/displacement      32    32    33
       opcode                       9     7     9
       position (insert/delete)    40    38    32
       independent                116   108   105
       branch displacements        11    11    11
   **The 11 branch displacements have not moved in three bodies**, which is
   what they are supposed to do -- they are derivative.  Note that the last
   change traded 6 POSITION rows for 2 opcode and 1 immediate rows: a step
   that is 3 rows better overall can be worse in a class, so do not read any
   single class as a target.
   THE PERMUTER HAS NOW BEEN RUN ON 183, 149, 140, 127 AND 119, and **it has
   paid on four of those five** (visit 2b's arm swap 29 rows, visit 3b's four
   changes 28 rows, visit 5's three changes 8 rows, visit 5b's cast 3 rows;
   only the 140 run came back with nothing adoptable, out of 55 finds).  THE
   116 BODY HAS NEVER BEEN PERMUTED and that is the cheapest unfinished work
   in the park; both of visit 5's runs were 5-6 minutes at 4 jobs, so a longer
   one is untried too.  Screen the way visit 5 did: `permimport --source' an
   `onefunc' file, and then every find's own `source.c' is a one-function file
   that `aligndiff' measures in **0.11 s**, so all of them can be screened on
   WORDS AND ROWS in under a minute.  **Screen ALL of them, never the top N by
   score**: on this function the adoptable find has now ranked 13th of 22,
   41st of 45 and 14th of 34, and the two runs in visit 5 produced 79 finds of
   which only 20 were word-exact at all.
   ALL FIVE SWEEPS ARE COMPLETE NEGATIVES ON THE 130 BODY, run serially in one
   chain, every one printing base 130 rows / 774 words: `refsweep' 28 names /
   6146 insertion points, "no cancelled pair helps"; `devsweep' 124 statements
   / 3596 candidates a round, "no wrapper helps"; `stmtsweep' **0 movable
   assignments**; `widthsweep' "no width change helps"; `partsweep' four
   same-expression groups (`&D_800E2970_s[idx]' over rc/room, `0' over i/nr,
   `D_800E2970_s' over base/q, and the `% N' expression over idx/j), "no
   partition helps".
   AND ALL FIVE ARE COMPLETE NEGATIVES ON THE 127 BODY AS WELL, re-run in a
   second serial chain after the two splits and the pair deletion, every one
   printing base 127 rows / 774 words: `refsweep' 28 names / 6146 points, "no
   cancelled pair helps"; `devsweep' 125 statements / 3625 candidates a round,
   "no wrapper helps"; `stmtsweep' **0 movable assignments** again;
   `widthsweep' "no width change helps" (and it now SKIPS `fl' and `dd'
   outright because their addresses are taken); `partsweep' three groups --
   the `(idx + 1) % N' group is gone from its list, because splitting the
   update changed the expression text it groups on, which is a small warning
   about reading its group list as the partition space.  **So the sweeps have
   now returned nothing on four successive word-exact bodies of this function
   (149, 140, 130, 127), and all three of visit 4b's changes came from outside
   their space.**  That is the measured case for not spending another visit on
   them before a permuter run or more hand placement.
   SO THE SPACE THAT IS LEFT IS THE ONE THE BRIEF NAMES FOR THIS EXACT
   SITUATION: with every sweep empty on a word-exact body, what remains is
   placement a sweep cannot express.  Visit 4b's three changes were all in
   that space (a store moved past another store, and two compound assignments
   split), and the register reading below says where the rest of it is.
   THE REGISTER RESIDUE, READ THE WAY THE BRIEF PRESCRIBES -- by which hard
   register the TARGET keeps each value in, taken off the aligned dump rather
   than guessed.  The dominant map is an IDENTITY on three registers and a
   permutation on four:
       target $s0 <- candidate $s0   (44 agreements)
       target $s1 <- candidate $s1   (48)
       target $s2 <- candidate $s2   (23)
       target $fp <- candidate $s7   (`d')
       target $s7 <- candidate $a3   (the SECOND search loop's index)
       target $s3 <- candidate $s5   (`cc')
       target $s6 <- candidate $t1   (a RELOAD: the `cnt' base)
   TWO READINGS FALL OUT OF THAT, AND ONE OF THEM IS ALREADY MEASURED:
     * **The second search loop's index is in a CALLER-SAVED register in the
       candidate and a callee-saved one in the target.**  `j' is local to the
       `if (i <= 0)' arm and crosses no call, and `global.c:927' makes that
       gate BINARY -- zero calls crossed means the caller-saved set is
       available, and `find_reg's ascending scan then takes $a3.  For the
       target to hold the same index in $s7 its live range must cross a call,
       which is what a CROSS-VALUE MERGE with `nxt' would give (`nxt = j;' is
       the arm's last statement, so `nxt' is the obvious partner and it is
       legal -- the merged name's first appearance in its new role is a WRITE
       on every path).  MEASURED: 774 / 132, five rows worse, with or without
       the now-dead `s32 j;' declaration.  So the merge is REFUTED, but the
       calls-crossed reading is not -- what is wanted is a live range that
       crosses a call, and `nxt' is not the only way to get one.
       *** CLOSED IN VISIT 5.  The reading is CONFIRMED off the `.lreg'/`.greg'
       dump (`j' is pseudo 99, no `crosses' clause, `99 in 7' = $a3) and the
       gate FIRES when the range is extended (`j = idx;' above the `do' plus
       `j = (j + 1) % N;' in the arm puts it in $s3, `crosses 3 calls'), but
       every route costs words: 777/142..144 for the semantics-preserving copy
       at five positions, 775/150 for the full hoist, against a CONTROL (the
       same statement with no range extension) that is exactly inert at
       774/119.  Refuted on PRICE.  See JOB 2 in VISIT 5. ***
     * **The $s6 dispute is really a `room'-versus-`cnt-base' dispute** and
       the three refutations above (named carrier, lost register, second set)
       are all about the wrong value.  See the section above it.
   (The visit-3 text below is kept as written; its live-body figures are two
   bodies stale.)
   **The live body is WORD-EXACT at 774/149 and carries NO compensation.  All
   149 remaining rows are register assignment and instruction order, and the
   per-region histogram is down to NINE nonzero regions that cancel in four
   groups (see VISIT 3b).**  Its histogram at 149 is the 155 one with region
   27 reading `addu -1  nop +1  or +1' instead of `nop +1' -- see the honest
   note in VISIT 3c about the moved arm's register-move encoding.
   Row classes at 774/183, one body back: 49 X, 19 +, 21 -, 94 R (visit 2's
   774/197 was 48 X, 22 +, 24 -, 103 R).  `R' -- same instruction, different
   register -- was 94 of the 183 and has moved only 109 -> 103 -> 94 across
   three visits, which is the same reading visit 2 recorded: a
   register-assignment CASCADE, not a permutation to undo.  There is no
   contiguous run of four or
   more `-' rows anywhere in the diff, so nothing is a deleted basic block.
   THE ONE NAMED, PRICED STRUCTURAL FAULT LEFT IS THE $s6 DISPUTE (regions
   23/24/25, zero words and a large share of the rows).  It is derived in full
   under THE ONE REMAINING WORD above: the target keeps `&cnt' (`$sp+0x30') in
   $s6, rematerialised INSIDE the outer 0x400 loop, and spills `y' to
   0x80($sp); the candidate does the opposite, holding `(s16)y' in $s6 and
   HOISTING `&cnt' out of the loop where it becomes a memory allocno
   (`addu $10,$sp,48' + `sw $10,0xA0($sp)' in region 23, three `lw' reloads
   after).  Two routes, BOTH NOW MEASURED IN VISIT 7 AT THE TOP -- route 1 is
   word-exact at 774/115 and closes region 23, route 2 is two to twenty-four
   words off at every spelling, and route 1's `loop.c:804' mechanism is
   refuted outright because the cancelled pair is exactly inert in six
   placements.  The two descriptions below are kept because they are still
   the right reading of the fault; their claim that neither is measured is
   not:
     1. **Stop the hoist with `loop.c:804'.**  `scan_loop' only makes a
        movable of a pseudo with `n_times_set == 1`.  A NAMED pointer for the
        `cnt' base, assigned inside the outer loop and given a SECOND SET
        there (a cancelled `cb++; cb--;'), is not a movable and stays inside
        the loop, which is where the target computes it.  **No sweep can find
        this**: `refsweep' can only add a pair to a local that already exists,
        and the `cnt' base is a compiler temp with no name.  The cost to watch
        is the one the brief names -- a fresh carrier can itself be desirable
        to hoist -- and the shape to preserve is `cnt base + idx*4' computed
        once per outer iteration ($s7 in the target), so write `cnt[idx]' /
        `cnt[nxt]' through the named base rather than re-associating the index
        arithmetic.
     2. **Make `(s16)y' lose $s6** so `&cnt' can have it.  `y' is assigned
        once above the inner loop and read once inside it, so its sign
        extension is an inner-loop invariant the candidate keeps in a register;
        the target re-reads 0x80($sp) and re-extends at the call site.  Note
        `refsweep' DID sweep `y' pairs on this body and its best `y' cell is
        774/200 -- 14 rows WORSE -- so a reference-count change on `y' is not
        the route; what is wanted is the opposite direction.
   AND THE TWO REMAINING SINGLE WORDS THAT DO NOT CANCEL AS A PAIR, both
   named and both derived:
     *** BOTH OF THESE ARE CLOSED IN VISIT 6, AND THEY CLOSED AS A PAIR.
     A 16-bit `rh' declaration makes region 8's copy survive cse (it is no
     longer a copy of the same value) and the `*cc' load hoisted above the
     `if (y)' arm removes region 27's `nop'.  Each is one word off the gate
     alone; together they are 774/109.  Read VISIT 6 at the top.  The two
     entries below are kept for the FOUR INERT CARRIER SPELLINGS they record,
     which is what told visit 6 that a name for the same value was never
     going to do it. ***
     * **region 8, a missing COPY.**  The target computes `rh = ret + 5' in
       $v0 and then COPIES it (`addu $s5, $v0, $zero' at 0x80019E08) before
       sign-extending $v0 for the `(s16)rh < 5' test, i.e. it keeps TWO
       pseudos where the candidate keeps one.  The obvious spelling --
       `nb = func_800A6DA4(...) + 5; rh = nb; if ((s16)nb < 5) { rh = 5; }' --
       is **EXACTLY INERT**, measured on both the 773/158 and the 774/166
       bodies (combine deletes the copy).  MEASURED AND REJECTED; the copy
       needs a reason to survive cse, not just a name.
       VISIT 4b re-measured it on the 127 body with two MORE carriers, both
       chosen so the test reads the CARRIER and not `rh' (the brief's
       `use_crosses_set_p' shape): `cy = rh; if ((s16)cy < 5)' and
       `cx = f(...) + 5; rh = cx; if (cx < 5)' are BOTH 774 / 127 with a
       BYTE-IDENTICAL per-region histogram, so region 8 is unmoved, not
       merely equal-scoring.  Carrying it in the live `rw' instead is
       774 / 151.  Four spellings now, same answer.
     * **region 27 is down to ONE ROW and it is an ENCODING difference.**
       Since visit 4b's statement move the region reads `or +1' alone: the
       candidate spells the `cnt[nxt]' subscript add as `or v1,v1,v0' where
       the target has `addu $a0,$a0,$v0'.  Four spellings of the `cn' address
       do not move it.  The `*cc' load shadow is still a `nop' on the
       candidate side and the `rn' chain's `addu' on the target's, but the two
       bodies' `nop' COUNTS now balance, so that row is no longer a word.
   AFTER THAT: **the 774/149 body has never been permuted** -- the run that
   produced visit 3b's four changes was on the 774/183 body, and its own base
   (6445) is now stale by 34 rows.  Re-import and run it again; that is the
   cheapest unfinished work in the park, and on this park a permuter run has
   paid on both occasions it has been tried (visit 2b's arm swap, 29 rows;
   visit 3b's four changes, 28 rows).  See VISIT 3's SWEEP STATUS above for
   exactly which sweep has been run on which body.
   VISIT 2's four targets are below.  TARGET 1 IS SUPERSEDED (region 23 nets
   zero words with 24/25 -- it is a row lever, not the word) and TARGET 4 IS
   CLOSED (the fork is resolved; do not re-widen `cx').  Targets 2 and 3 are
   still open and still correct.
   1. *** SUPERSEDED BY VISIT 3 -- region 23 is +2 and regions 24/25 are -1
      each, so the cluster is 0 words.  Keep reading it as a ROW lever: $s6 is
      the dispute and the target gives it to `&cnt' where the candidate gives
      it to `(s16)y'. ***
      **Region 23, the one remaining 2-word fault.**  The target spills `&fl'
      (`addiu $t1, $sp, 0x20' at 0x8001A2BC) to 0xA8($sp) in the
      `jal func_800A6D30' delay slot at 0x8001A2D8, and uses it as the base
      for `fl[idx]' in the search loop (`lw $t1,0xA8($sp)' /
      `addu $v0,$t1,$s2' / `lb').  The candidate spills `&cnt' (`$sp+0x30')
      to 0xA0($sp) instead and pays an extra `addiu'+`sw'.  Two DIFFERENT
      pointers chosen as the thing to keep; that is a placement/pressure
      question about the search loop, not a width.
   2. **Regions 4 and 18, one load-shadow `nop' each.**  In the init loop the
      target fills the `lhu $t1,0x80($sp)' shadow with `addiu $s2,$s2,0x1'
      (`i++') and puts the `cnt' giv increment `addiu $s0,$s0,4' in the
      `bgez' DELAY SLOT; the candidate does the opposite -- `addu $16,$16,4'
      ahead of the `lhu', `#nop' in the shadow, `addu $17,$17,1' in the delay
      slot.  The two increments are simply SWAPPED between the two slots.
      A load shadow is a sched2 decision (`mips.md' has no load
      `define_delay', so no asm and no reorg can reach it), and the brief's
      counter-side lever does NOT apply here because its precondition fails:
      `i' is read in the loop body, in both subscripts.
   3. **Visit 1's item 2 is still open and is regions 24/25.**  The candidate
      hoists `%hi(D_8001F668)' out of the 0x400 loop; the target materialises
      `lui $a0, %hi(D_8001F668)' inside the join block at 0x8001A498 and
      spends that register on `cnt + idx*4' ($s7 at 0x8001A3A0) instead.  The
      free `move_movables' budget-doubling route to stopping that hoist is
      REJECTED (see above) because the only statement above the loop that
      could carry it, `base = D_800E2970_s;', is read inside the loop.
   4. *** CLOSED IN VISIT 3.  `s16 cx' is live, the two marker copies have
      their `sll 16'/`sra 16' pairs back, and re-widening `cx' now overshoots
      to 771 words.  Do not re-apply it. ***
      **Then `s32 cx'.**  It is the last compensation in the body.  Closing
      the four real words lets it go back to `s16 cx' and the two marker
      copies get their `sll 16'/`sra 16' pairs back.
   It was a good permuter candidate and that paid: the run on the committed
   774/233 body is what found the arm swap (see above).  **The permuter has
   now been spent on THIS body and plateaued** -- base=9295 -> best=7965 in
   three minutes, and forty more minutes found nothing better -- so re-import
   it only after a change has moved the allocation, which is the same rule as
   for the sweeps.  The 778/176 shape-honest body has never been permuted.
   ===================================================================
   VISIT 1's TABLE BELOW -- STILL TRUE unless marked STALE
   ===================================================================
   An earlier agent was assigned this body and was killed by a usage limit
   before writing any C at all, so nothing was inherited.  dngtwin finds no
   carved sibling at ratio >= 0.70 and every callee but
   func_800A6D30/func_800A6DA4 is in this unit, so there is no twin.
   WHAT IT IS: the dungeon GENERATOR.  It picks a room grid of
   cols x rows (each independently 2, 3 or 4 from one rand draw), marks
   roughly three quarters of the cells as wanted, tries to place a rectangular
   room in each wanted cell, then runs a 0x400-iteration randomised
   depth-first carve that joins rooms through the four directions, recording
   each join as a byte pair in D_8001F6A8 and counting the joins in
   D_8001F668.  It returns 1 if func_lo16_8001AC4C refuses a corridor and 0
   otherwise.  cols is `*(s32 *)D_8001F660', rows is `D_8001F664' and EVERY
   product in the body is `D_8001F664 * *(s32 *)D_8001F660' -- rows first,
   written INLINE at all eight sites, never through a local: a local keeps the
   product live and the target recomputes the two `lw's and the `mult' after
   every loop exit, which is cse's extended-basic-block boundary.
   STALE -- THE 45-WORD BLOCK IS CLOSED.  Visit 1's analysis of it is kept
   because it is correct and it is what made the device placeable:
   Words 270..320 and 321..372 of the target are TWO COPIES of the same
   "scatter a decorative marker in this cell" block -- the `else' of the
   `fl[idx] > 0' gate and the `else' of the func_lo16_80017584 gate.  I
   normalised both and diffed them: they are instruction-for-instruction,
   immediate-for-immediate IDENTICAL for 49 of 51 insns, and the ONLY
   difference is that $t1 and $t2 are EXCHANGED at every single reload point:
       copy 1   lui $t1 F660 / lw 0x90($sp)->$t2 / mflo $t1 / lui $t2 F664 /
                lw 0x8C->$t1 / lui $t2 E2970 / lui $t2 333C / lui $t1 EA000
       copy 2   lui $t2 F660 / lw 0x90($sp)->$t1 / mflo $t2 / lui $t1 F664 /
                lw 0x8C->$t2 / lui $t1 E2970 / lui $t1 333C / lui $t2 EA000
   cross-jumping is `jump_optimize (insns, 1, 1, 0)' at toplev.c:3142, which
   runs AFTER reload and sched2 and compares with `rtx_renumbered_equal_p',
   i.e. on HARD registers.  The exchange therefore limits the match to the one
   final `sh $v0, 0x2($v1)' -- which IS merged, at .Llo16_8001A0CC -- and the
   other 50 insns of copy 2 survive.  The exchange exists because reload
   rotates its spill registers (`last_spill_reg') and copy 1 contains exactly
   ONE MORE RELOAD than copy 2: the `lw $t2, 0x94($sp)' that reloads the `pc'
   pointer for copy 1's extra `*pc = 0;'.  One extra reload shifts the phase by
   one and the whole block comes out with the two names swapped.
   MY BUILD HAS ONLY ONE SPILL REGISTER, so the two copies came out
   byte-identical and cross_jump merged all 50 insns.  Visit 2 did not have to
   recreate the rotation: the ASM_INPUT blocker above makes the merge illegal
   whatever the register names are.
   STALE -- re-measure before trusting.  Visit 1's remaining residue table,
   all of it allocation.  Every row was measured on the 738-word MERGED body
   and the allocation has moved comprehensively since (one of its REJECTED
   rows is now +3 words / +14 rows, see above):
   1. GENERATION PHASE, 2 values on the wrong side.  The target holds `nr'
      in $s7 and `rw' in $fp and SPILLS `(s32)x' to 0x90($sp).  I hold
      `(s32)x' in $s0 and `room' in $s5 and spill `nr' (0x8C) and `rw'
      (0x98).  My ten callee-saved demands are {(s32)x, idx, 4 args, room, rh,
      0x40} against the target's nine {nr, 0x40, rw, rh, idx, 4 args}: the
      target REUSES the two dead argument registers $s1 and $s0 for `idx * 4'
      and `room' immediately after copying the four arguments into $a0..$a3,
      while my build computes `room' BEFORE the argument copies and so needs
      a tenth register.  VISIT 2: this is the one that paid -- moving `room'
      after the call is the 787/376 change above -- and the `nr' half is still
      open, now with the priority arithmetic that prices it.
   2. PHASE 2, one wasted register.  My build hoists `%hi(D_8001F668)' out of
      the 0x400 loop into $s7; the target does not hoist it at all (it
      materialises `lui $a0, %hi(D_8001F668)' inside the join block and shares
      it across all four accesses) and spends $s7 on `cnt + idx * 4' instead,
      which my build spills to 0xA0($sp).  VISIT 2: this is regions 23/24,
      +2 and -2.  The `move_movables' budget route to it is REJECTED above.
   3. The A-init loop's `y--' is read late in my build (`lhu' + `nop' where
      the target fills the load delay with `idx++'), 4 words.  VISIT 2: the
      loop is now the SAME LENGTH as the target's (14 insns each) -- the
      candidate fills the `jal' delay slot with `&fl[i]' and pays a `#nop'
      after the `lhu', the target leaves the `jal' slot empty and fills the
      load shadow with `i++'.  A load shadow is a sched2 question and no asm
      can fill one (mips.md has no load `define_delay').
   4. The `nr < 2' single-room fallback is ~6 words short.  VISIT 2: it is now
      +5 words LONG and it is the `nr' spill, region 18.
   FACTS MEASURED IN VISIT 1 (against the 738 / 423 body):
   - THE TWO 2/3/4 DIMENSION DRAWS MUST STORE INSIDE EACH ARM.  Written
     `if ((r & 0x7F) == 0) { *(s32 *)D_8001F660 = 2; } else if ...' the three
     arms each end `lui'/`li'/`sw', cross-jumping merges only the `sw', and
     the target's shape falls out exactly -- a `lui' in arm 1, a second `lui'
     in arm 2's `bnez' DELAY SLOT serving arms 2 and 3, one `sw' at the join.
     Hoisting the store out (`i = 2/3/4;' then one `*(s32 *)D_8001F660 = i;')
     is 732 words / 449 rows: 6 WORDS AND 26 ROWS.  This is the cheapest
     measured fact in the body and it generalises to any n-way constant store.
   - `s8 fl[0x10];' and `u8 cnt[0x10][4];' as TWO SEPARATE LOCALS, declared in
     that order, NOT as one struct.  As a single
     `struct { s8 unk_00[0x10]; u8 unk_10[0x10][4]; }' reached through its
     members the body is 736 words / 473 rows (76 +, 118 -, 218 R, 61 X): the
     struct folds phase 2's `&cnt[0]' into `&gen + 0x10' and loses the
     target's separate `addiu $s6, $sp, 0x30' base entirely.  Two locals is
     738 / 423 with 51 X.  BOTH FORMS still give the generation phase's
     `addu $s1, $s1, $t1' + `lw 0x10($s1)' -- i.e. the +0x10 displacement off
     the hoisted `&fl' base -- so that shape does NOT prove a struct, which is
     what I first concluded from it.
   - `UnkDngRoom2970 *base = D_800E2970_s;' assigned once, after the
     `d = rand() & 6' draw and before the 0x400 loop, and used for every
     D_800E2970 access INSIDE that loop and in the following
     func_lo16_8001DC34 sweep -- but NOT in the func_lo16_8001CE44 double loop
     before it and NOT in the final count loop, both of which take the bare
     symbol.  Worth 4 words and 77 rows (742 / 521 -> 738 / 444) and it is
     what brings the FRAME to the target's 0xE0: the pointer is the pseudo
     the target puts in $t0 with a caller-save slot at 0xB0($sp), and without
     it the frame is 0xD8.
   - A SEPARATE POINTER FOR THE MARKER BLOCK'S ROOM.  The two copies of the
     common block must use a DIFFERENT variable (`rc') from the place-a-room
     arm's `room'; sharing one variable makes the allocno cross a call and
     forces it callee-saved.  21 rows (444 -> 423), 0 words.
   - `u16 r' for the two rand draws, not `s32 r': 2 rows (423 -> 425).  Nearly
     free -- the `andi 0xFFFF' combine removes anyway.
   - `u16 d' and `s32 d' with explicit `(u16)d >> 1' / `(s16)d' casts are
     IDENTICAL, 738 / 423 both ways.  So the target's `sll 16'/`sra 16' before
     the func_lo16_8001AC4C call is NOT reachable by the cast; gcc proves the
     range either way.  That missing sign-extension is one of the target's ten
     phase-2 register demands and I could not create it.
   - `D_800E2970_s[idx].unk_0A = 1;' through the bare subscript with
     `room = &D_800E2970_s[idx];' moved AFTER the func_lo16_80017668 call --
     an attempt at the argument-register reuse in item 1 -- is 735 words /
     411 rows but 66 X against 51, so it is worse where it counts.  REJECTED.
     *** VISIT 2: THIS ROW IS WRONG ON THE CURRENT BODY. It is 787 / 376
     against 790 / 390 and it is KEPT. ***
   FACTS THAT ARE NOT LEVERS BUT COST HOURS TO ESTABLISH:
   - EVERY 0x8001xxxx ADDRESS IN THIS BODY IS A REAL RELOCATED SYMBOL, not a
     constant address.  D_8001F660, D_8001F664, D_8001F668 and D_8001F6A8 all
     pair `lui 0x8002' with an `addiu'/`%lo' displacement, which is what a
     reloc looks like; gas' `li' macro for a CONST_INT would emit lui/ori.
     The batch brief's blanket "every 0x8001xxxx in this unit is a plain
     CONSTANT" is about the OUT-OF-IMAGE ones and must not be applied to this
     unit's own 0x8001F5B4..0x8001F6E8 data, which 53 landed bodies already
     reach as symbols.
   - D_8001F664 IS ITS OWN SYMBOL and is read with `lw': `extern s32
     D_8001F664'.  D_8001F660 is the unit's existing `extern u8
     D_8001F660[]' reached as `*(s32 *)D_8001F660', the idiom
     func_lo16_8001A710 already uses -- a second extern under the same
     assembler name is two symbols and a second `lui'.
   - THE SECOND HALFWORD AT D_8001F66A IS `(&D_8001F668)[1]'.  splat renders
     it `%lo(D_8001F668 + 0x2)', so it is an addend on D_8001F668 and not a
     symbol; the subscript off `&D_8001F668' gives exactly that.
   - THE FRAME'S THREE DECLARED LOCALS ARE `fl' (0x20), `cnt' (0x30) and
     `dd' (0x70), in that declaration order; everything from 0x78 up is a
     reload spill slot.  0x78 and 0x80 are HImode spills at EIGHT-byte
     alignment, which is reload1.c `alter_reg' passing align = -1 when
     total_size != inherent_size, so do not try to pack them.
   - THE FIRST `fl'/`cnt' INIT LOOP GENUINELY COUNTS DOWN IN THE SOURCE.  It
     has a down-counter in the 0x80($sp) slot (the same `s16 y' the generation
     loops use) and a separate up-counter `i' for the two subscripts.
     check_dbra_loop cannot be the cause: `i' is used in both addresses, so
     the comparison biv is not dead, and a reversed loop would run the
     addresses DOWN.  Written `for (y = rows * cols - 1; y >= 0; y--)' with
     `i++' in the body it reproduces the target's entry guard, both bivs and
     the giv.
   - THE 0x40-DIVISION CONSTANT IS A HOISTED LOOP INVARIANT, `0x40 / cols'
     and `0x40 / rows' written inline at all six sites off a `0x40' that
     loop.c puts in a callee-saved register ($s6 in the target).
   - THE SEARCH LOOPS' GATES ARE NOT SYMMETRIC, which is easy to get backwards
     off the listing: the FIRST search breaks on
     `fl[idx] > 0 && base[idx].unk_0A != 0' and the SECOND (the
     all-four-directions-failed fallback) breaks on
     `base[j].unk_0C != 0 && fl[j] > 0'.
   - func_lo16_8001A768 TAKES SEVEN ARGUMENTS and func_lo16_8001AC4C FIVE;
     both are still INCLUDE_ASM in this unit so the declarations below are new
     and nothing had to be reconciled.  No alias was needed anywhere in this
     body and no already-landed prototype was touched.
   - jtcheck: this function owns NO jump table, so ovl_dng_lo16's missing
     rodata support does not apply to it.
   - VISIT 2: `parksplice' now drops four of the park's declarations as park
     rot -- func_lo16_8001A710, func_lo16_8001CE44, func_lo16_8001DC34 and
     func_lo16_8001DE2C are all DEFINED in the unit below this splice, so it
     synthesises prototypes from the definitions.  That is correct and
     expected; the declarations are kept below as a breadcrumb.
   *** THE TYPEDEF CHANGE VISIT 1 ASKED FOR IS ALREADY IN COMMITTED csrc/ --
   NO SHARED CHANGE IS OUTSTANDING. ***  Visit 1 required UnkDngRoom2970's
   `u8 pad_08[0x2]' to become `s16 unk_08' (the room record's 0x8 halfword
   takes `rand() & 0x60') and re-verified all 53 landed bodies in
   ovl_dng_lo16 with it.  `csrc/ovl_dng_lo16.c:98-109' now reads `s16 unk_08'
   already, so the live body compiles against committed `csrc/' with no
   header or typedef edit at all -- which is why `parksplice' reproduces
   774/251 straight from it.  This body needs NOTHING outside itself: no new
   typedef, no prototype change, no alias, and the seven declarations below
   are what `parksplice' places (it correctly drops four of them as park rot,
   since func_lo16_8001A710, _8001CE44, _8001DC34 and _8001DE2C are DEFINED
   in the unit below the splice and it synthesises prototypes from those).
   DEVICES IN THE LIVE BODY -- ALL INSTRUCTION-FREE, ALL DECLARED, ALL GATED:
     1. ONE bare `__asm__("")' in the `else' of `if (*pc > 0)', ABOVE the
        `D_800EA000_s' store -- the cross-jump blocker, detailed below.  This
        is the only asm.  ITS POSITION IN THAT ARM IS WORTH A WORD; see
        VISIT 3 item 2.
     2. SIX cancelled pairs over FIVE names: TWO `nr++; nr--;' after the
        two remaining `nr' pairs' site, ONE `room++; room--;', ONE
        `lim++; lim--;', ONE `q++; q--;' after the `do { } while (0)' and ONE
        `cn++; cn--;' after `cn = &cnt[nxt][...]'.  Every carrier is assigned
        by a statement that dominates its pair -- `nr' in the same block
        above, `room', `q' and `cn' two statements or fewer above, `lim' at
        the top of the function -- so none of them is the
        uninitialised-read class.  Four of the five SATURATE AT ONE pair and
        `nr' needs exactly TWO; see the saturation table below.
        *** TWO PAIRS HAVE BEEN DELETED AND NEITHER SHOULD COME BACK.  The
        `i++; i--;' at the top of the init loop made `bl->biv_count' 3 and
        `loop.c:3961' then refused the target's strength-reduced `cnt[i]' giv
        (see the comment on the init loop in the body).  The
        `idx++; idx--;' in the first search loop went EXACTLY INERT under
        visit 4b's three changes -- byte-identical streams, not just equal
        scores.  Visit 4b's leave-one-out re-priced every surviving pair on
        BOTH the 130 and the 127 body and all of them still pay; the table is
        in VISIT 4b. ***
     3. ONE bare `do { q->unk_00 = 2; } while (0);' and ONE `if (y)'
        duplicated arm -- on `rn = &base[nxt];' since visit 3c, NOT on
        `*cc = *cc - 1;' -- plain C, both gated (the do-while has no
        condition at all; `y' is definitely assigned).
     4. ONE fresh pointer local `rn' for `&base[nxt]', not a device as such
        but kept for its position: see VISIT 3 item 1.
     5. VISIT 3b, three more placement facts rather than devices: `nn' and
        `mm', two fresh ONE-SET locals carrying the two `(1 << g->unk_1x) - 4'
        values in the `nr < 2' fallback; the real `nr++' moved BELOW the
        `room->unk_08' call; and the CE44 double loop's `q' local DELETED.
        All four are priced in VISIT 3b in the header -- in particular the
        `nr++' move is 775 words, a REGRESSION, on its own.
   Nothing else in the body is a device.
   THE ASM DEVICE: ONE bare `__asm__("")', INSTRUCTION-FREE, in the
   `else' of `if (*pc > 0)'.  It is a cross-jump blocker (jump.c:2676-2681)
   and under the 2026-11-30 ruling it is ordinary C for landing purposes.
   It is also a full sched1 barrier (sched.c:1987, ASM_INPUT takes the
   `code != ASM_OPERANDS' disjunct); its word count is COMPENSATION for a
   reload-spill-register rotation the candidate does not have, not shape, and
   that is said here deliberately.
   DECLARATIONS
   extern s32 D_8001F664;
   END DECLARATIONS
*/
void func_lo16_8001A710(void);
void func_lo16_8001CE44(s16 *p, s16 x);
void func_lo16_8001DC34(s16 *p);
void func_lo16_8001DE2C(void);
typedef struct UnkDngLo16Walk
{
    s16 unk_00;
    u16 unk_02;
    u8 pad_04[0x2];
    u16 unk_06;
} UnkDngLo16Walk;
void func_lo16_800177D8_h(s16, s16, s16, s16) __asm__("func_lo16_800177D8");
u32 func_800A07D0u(s32, s32, s32, s32) __asm__("func_800A07D0");
void func_800A6D60(s32);
void func_lo16_8001CCEC(s16 d, s16 *ox, s16 *oy, s16 *p);
s32 func_lo16_8001CE14(s16 a, s16 b, s16 c);
s16 func_lo16_8001AC4C(s16 d, s16 e, s16 r1, s16 r2, u8 *flags);
extern s32 D_8001F664;
extern s8 D_8001F66C[];
s32 func_lo16_8001ABC8(s16 x, s16 y);
/* 280 words, 0 differing.  THE WHOLE RESIDUE WAS FOUR DECLARATION WIDTHS --
   no statement, no device, no asm, no merge.  `e' is s16 and the three
   accumulators are 16-bit; eight spellings of that combination all measure
   280/0, so it is not a knife edge.

   MECHANISM.  Six visits read the target correctly -- its two `lhu $t2'
   words are RELOADS and it allocates nothing to the extension -- and could
   not reach that state, because each tried to make an SImode extension
   PSEUDO go unallocated.  That is impossible here: five general registers
   are used by no allocno, so local-alloc cannot fail, and global's `used1'
   starts from `fixed_reg_set' for a quantity crossing no call.  A 16-bit `e'
   REMOVES THE PSEUDO instead of allocating it -- `e = lx' becomes a HImode
   copy of a HImode pseudo, cse folds it, and the surviving operand is `lx'
   itself, already spilled, which reload materialises in $t2 exactly as the
   target does.  Alone that is 284 words, a `sll'/`sra' pair at each site;
   carrying the add chain in HImode lets `force_to_mode' drop both
   extensions and the four words come back.

   WHY NO SWEEP FOUND IT: IT IS ORDER-FOUR "PAYS ONLY TOGETHER".  Every
   single narrowing is word-long or exactly inert, every pair and every
   triple is word-long or exactly inert, and only the quadruple pays:
       e 284/9   t 281/8   tx 280/4   ty 280/4
       e+t 283/7   e+ty 282/6   t+tx 280/4   tx+ty 280/4
       e+t+ty 281/4   t+tx+ty 280/4   e+t+tx+ty  280/0
   `widthsweep' is greedy and word-gated, so it drops `e' at +4 and `t' at
   +1 and keeps neither zero-gain name.

   The narrowing is value-identical, by type rather than by range: every
   consumer of the three accumulators depends only on their low 16 bits --
   both guards are `(s16)tx >= 0 && (s16)tx < N' and the one bare use sits
   inside an explicit `(s16)(...)'.  */
s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4, s32 n, s16 k);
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
void func_800489F4_4(u8 *, s32, s32, s32) __asm__("func_800489F4");
UnkNode *func_8003FE78(s32, UnkNode *, s16);
s32 func_80042900(s8 *, s8);
void func_80089AA0(u8 *, UnkVec *, u8 *);
void func_80094988(u8 *, u8 *, s16, s16);
void func_80096088(u8 *, u8 *);
void func_800A2B04(UnkVec *, s32, s32);
s16 func_8009FB34(u16, u16);
void func_8009D380(void);
UnkNode *func_800A6C00(void);
UnkNode *func_800BC26C(void *, s16, s32, s32);
/* 398 words, 0 differing.  `g = (u8 *)&D_80083160;' MUST be the function's
   FIRST statement, and the final `if' MUST carry one bare
   `func_800A6C00();'.  The two edits are worth NOTHING APART and everything
   together: the move alone is a word long, deleting the wrapper alone is ten
   rows worse.

   `g' MUST NOT BE ALLOCATED A REGISTER AT ALL.  Its set is a constant, so
   `update_equiv_regs' promotes the REG_EQUAL note to REG_EQUIV and then
   doubles `reg_live_length'.  Set at the top, `g' is live across twenty
   calls, the doubling makes it the worst allocation candidate in the
   function, global alloc declines it, and RELOAD REMATERIALISES the symbol
   -- into $t0, because `order_regs_for_reload' (reload1.c:3925) offers the
   call-used registers with `uses == 0' first in ascending order, and an
   unallocated `g' leaves reg 8 in that group.  Reload INHERITANCE then
   serves both uses from the one materialisation, so the `lui'/`addiu' land
   once, in $t0, at the tail block's positions 3 and 5.  The two do-while
   address reloads keep $t0 and keep matching, because nothing is allocated
   there to evict reg 8.

   Allocating `g' instead costs $t0 to those two reloads AND puts the
   `lui'/`addiu' after the 0x8001020C block copy, because `g''s `high' temp
   then shares that copy's $a2 scratch -- which is the REG_DEP_OUTPUT that
   pins it.  Set where the uses are: 398/17.  An `if (g)' wrapper on the
   final call, to buy a third reference so the address is materialised once:
   398/7 there, 399/3 with the set at the top -- reload inheritance already
   does that for free, so the wrapper is pure cost and forces a SECOND
   rematerialisation after three calls.

   The `__asm__("")' in the x/y search loop IS LOAD-BEARING -- it stops
   reorg's fall-through scan and is worth 8 rows.  Do not remove it.  */
void func_lo16_800165B8(void);

void func_lo16_800165B8(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *m2;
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

    g = (u8 *)&D_80083160;
    D_800DCF5A = 1;
    n = func_8003FE78(0, (UnkNode *)D_80083498, 0x53);
    n->unk_10 = (u32)func_80089AA0;
    func_8004491C(n, (u32)D_80045340);
    m2 = (UnkVec *)D_80083780;
    n->unk_08 = m2;
    m = m2;
    func_8003DB4C((int *)m, 6);
    r = (UnkSlot *)D_80082E80;
    n->unk_0C = (u32)r;
    func_8003DB4C((int *)r, 0xC);
    D_800814A8 = (u32)(p = (u8 *)n + 0x20);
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
            __asm__("");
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
    n++;
    n--;
    b = (u8 *)0x80010000;
    *(u16 *)(p + 0xA2) |= 0x10;
    *(s32 *)(q + 0x14) |= 0x4000;
    *(UnkDngLo16Name13 *)(q + 0x34) = *(UnkDngLo16Name13 *)0x8001020C;
    *(s8 *)(q + 0x42) = 0;
    *(s8 *)(q + 0x41) = 0;
    *(u32 *)(p + 0xDC) = 0x2C808080;
    *(u32 *)(p + 0xE0) = 0x2C808080;
    k = D_800DD264[(s16)(*(u16 *)(b + 0x20A2))];
    *(s16 *)(g + 0xC4) = k;
    D_800DCE60[0] = k;
    D_800DCE60[3] = D_800DD26C[(s16)(*(u16 *)(b + 0x20A0))];
    D_800DCE60[2] = 0;
    D_800DCE60[1] = *(u16 *)(g + 0xC6);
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
        func_800A6C00();
    }
}

/* 159 words, 0 differing.  The map-reveal pass: for every cell in the
   rectangle, look its tile id up in the byte table at g + 0x10 and OR the
   reveal bits into the cell and (for the 0x2 tile class) its four
   neighbours.  FOUR MEASURED FACTS:
   - `s32 k' for the tile id, NOT `u16'.  As a `u16' the body is 159 words /
     2 aligned differences and the two rows are `tbl' and `k' exchanged
     between $t4 and $a2 in both `addu $v1, $t4, $a2' -- a clean two-register
     exchange with nothing moved, and FOUR declaration permutations all give
     the same 2, so the brief's rule holds: declaration order is not the
     lever and the width is.
   - `y + i' MUST BE WRITTEN INLINE at all three sites.  Hoisted into an
     `ry' local before the inner loop the body is 159 / 9: the three
     parameter sign extensions come out in the order y, w, x instead of the
     target's w, y, x, the inner loop's guard moves a word and reorg
     duplicates `j = 0' into the outer back branch where the target has a
     `nop'.  Putting the same assignment INSIDE the inner loop also reaches
     159 / 2, so what matters is that loop.c, not the source, decides where
     the sum lives.
   - THERE IS NO `if (h <= 0) return;'.  The `for (i = 0; i < h; i++)' guard
     IS that test, and gcc tests it as `sll $v0, $a3, 16' / `blez $v0' with
     no `sra' -- the shifted value's sign is enough.  Written as an explicit
     early return the body is 161 words / 27 with the redundant `sra' and a
     `nop'.
   - THE NULL TEST READS THE MEMORY AND `tbl' IS ASSIGNED AFTERWARDS.  With
     `tbl = *(u8 **)((u8 *)g + 0x10); if (tbl == NULL) return;' the body is
     158 words -- ONE SHORT -- because the loaded pseudo serves both the test
     and the loop and the target's `addu $t4, $v1, $zero' copy never exists.
     Testing the MEM first and assigning `tbl' from the same expression after
     makes cse turn the second read into exactly that copy.  This is the
     brief's parameter-dies-at-its-copy rule, here on a global read.
   `b' and `g' are the unit's two pointer locals (`b = (u8 *)&D_80083160;
   g = b + 0x1DC'), and the CELL BASE is read as `*(UnkDungeonCell **)
   (b + 0x1DC)' through `b' -- the same address as `g->unk_00', spelled the
   other way, which is what gives the target TWO base registers for one
   struct.  All four parameters are `s16'; the declaration this unit carried
   said `(s32, s32, s16, s16)' and both callers pass 0 for the first two, so
   widening it to four `s16' moves nothing -- func_lo16_80016E6C and
   func_lo16_80017530 re-verified at 0 differing. */
void func_lo16_80016BF0(s16 x, s16 y, s16 w, s16 h)
{
    u8 *b;
    UnkDngLo16Grid *g;
    u8 *tbl;
    UnkDungeonCell *cb;
    UnkDungeonCell *c;
    s32 i;
    s32 j;
    s32 k;

    b = (u8 *)&D_80083160;
    g = (UnkDngLo16Grid *)(b + 0x1DC);
    if (*(u8 **)((u8 *)g + 0x10) == NULL)
    {
        return;
    }
    tbl = *(u8 **)((u8 *)g + 0x10);
    cb = *(UnkDungeonCell **)(b + 0x1DC);
    for (i = 0; i < h; i++)
    {
        for (j = 0; j < w; j++)
        {
            c = &cb[((y + i) << g->unk_14) + x + j];
            k = c->unk_00;
            if ((tbl[k] & 1) != 0)
            {
                c->unk_04 |= 1;
            }
            if ((tbl[k] & 4) != 0)
            {
                c->unk_04 |= 4;
            }
            if ((tbl[k] & 8) != 0)
            {
                c->unk_04 |= 8;
            }
            if ((tbl[k] & 0x20) != 0)
            {
                c->unk_04 |= 0x400;
            }
            if ((tbl[k] & 2) != 0)
            {
                if (j + x > 0)
                {
                    c[-1].unk_04 |= 1;
                }
                if (j + x < (1 << g->unk_14) - 1)
                {
                    c[1].unk_04 |= 1;
                }
                if (y + i > 0)
                {
                    c[-(1 << g->unk_14)].unk_04 |= 1;
                }
                if (y + i < (1 << g->unk_16) - 1)
                {
                    c[1 << g->unk_14].unk_04 |= 1;
                }
            }
            if ((tbl[k] & 0x80) != 0)
            {
                c->unk_04 |= 0x8000;
            }
            if ((tbl[k] & 0x40) != 0)
            {
                c->unk_04 |= 0x40;
            }
        }
    }
}

/* 21 words, 0 differing.  TWO POINTER LOCALS, and this is the unit's central
   addressing fact: `&D_80083160' into `b' and then `g = b + 0x1DC' gives the
   target's THREE-insn shape (`lui %hi' / `addiu %lo' / `addiu 0x1DC').  Any
   spelling that names the offset inside the address expression --
   `(u8 *)&D_80083160.unk_1DC', `(u8 *)&D_80083160 + 0x1DC' -- folds 0x1DC into
   the R_MIPS_LO16 addend and is 20 words / 18 differing.  The `sll 16'/`sra 16'
   pairs on the two `1 << s' values are func_lo16_80016BF0's `s16' parameters,
   not casts in this body. */
void func_lo16_80016E6C(void)
{
    u8 *b;
    u8 *g;

    b = (u8 *)&D_80083160;
    g = b + 0x1DC;
    func_lo16_80016BF0(0, 0, 1 << *(s16 *)(g + 0x14), 1 << *(s16 *)(g + 0x16));
}

/* 44 words, 0 differing.  First compile, as func_lo16_80016F70 plus
   `*(s32 *)(p + 4) = 0' in each loop body -- which moves the giv's bias from
   +3 to +4, since the bias follows the LAST subscript in the body.  Every
   spelling fact priced on func_lo16_80016F70 carries here unmeasured. */
void func_lo16_80016EC0(void)
{
    u8 *p;
    s16 i;
    s16 n;

    p = D_800E3DB0;
    n = i = 0;
    do
    {
        i++;
        p[0] = 1;
        p[1] = 0;
        p[2] = 0;
        p[3] = n;
        n++;
        *(s32 *)(p + 4) = 0;
        p += 8;
    } while (i < 4);
    i = 0;
    do
    {
        i++;
        p[0] = 3;
        p[1] = 0;
        p[2] = 0;
        p[3] = n;
        n++;
        *(s32 *)(p + 4) = 0;
        p += 8;
    } while (i < 2);
    p[0] = 2;
    p[1] = 0;
    p[2] = 0;
    p[3] = n;
    *(s32 *)(p + 4) = 0;
}

/* 42 words, 0 differing.  Three measured facts, and the giv one is the
   expensive one:
   - the store order is p[0], p[1], p[2], p[3].  loop.c's combine_givs takes
     the giv at the HEAD of bl->giv -- the LAST one discovered -- as the
     representative, so the giv's bias is the offset of the last subscript in
     the body.  Target bias is +3; with p[3] stored second the bias is +2 and
     it is 10 differing;
   - `n' is `s16', and `p[3] = n; n++;' SPLIT.  `p[3] = n++' with `s16 n' puts
     the increment ahead of the stores with a copy (44 words / 43), and with
     `s32 n' the init copy below folds;
   - `n = i = 0' and not `i = 0; n = 0' or `n = 0; i = 0': the target's second
     zero is `addu $a1, $a2, $zero', a copy of the counter.  With `s32 n' the
     s16 -> s32 conversion insn is constant-folded by cse and the copy becomes
     `addu $a1, $zero, $zero' -- 1 differing. */
void func_lo16_80016F70(void)
{
    u8 *p;
    s16 i;
    s16 n;

    p = D_800E3DB0;
    n = i = 0;
    do
    {
        i++;
        p[0] = 1;
        p[1] = 0;
        p[2] = 0;
        p[3] = n;
        n++;
        p += 8;
    } while (i < 4);
    i = 0;
    do
    {
        i++;
        p[0] = 3;
        p[1] = 0;
        p[2] = 0;
        p[3] = n;
        n++;
        p += 8;
    } while (i < 2);
    p[0] = 2;
    p[1] = 0;
    p[2] = 0;
    p[3] = n;
    *(s32 *)(p + 4) = 0;
}

/* 9 words, 0 differing.  THE SOURCE LOOP COUNTS DOWN: the array ref stays an
   `addu $v0, $v1, $a0' per iteration, which is what an unreduced subscript on
   the counter looks like.  Written ascending (`for (i = 0; i < 7; i++)')
   loop.c reverses it AND strength-reduces the subscript into a decrementing
   pointer -- 10 words, 8 differing. */
void func_lo16_80017018(void)
{
    s32 i;

    for (i = 6; i >= 0; i--)
    {
        D_800E3DA0[i] = 0;
    }
}

/* 11 words, 0 differing.  Plain subscripts of a declared array reproduce the
   split-at-index-0 shape by themselves: element 0's word goes symbolic off the
   `lui' (`sw $zero, %lo(D_80083CE8)($v0)') and every nonzero offset goes
   through the `addiu %lo' base.  No device. */
void func_lo16_8001703C(void)
{
    D_80083CE8_s[0].unk_00 = 0;
    D_80083CE8_s[0].unk_04 = 0;
    D_80083CE8_s[1].unk_00 = 0;
    D_80083CE8_s[1].unk_04 = 0;
    D_80083CE8_s[2].unk_00 = 0;
    D_80083CE8_s[2].unk_04 = 0;
    D_80083CE8_s[3].unk_00 = 0;
    D_80083CE8_s[3].unk_04 = 0;
}

/* 139 words, 0 differing.  THE NEW-GAME RESET; func_lo16_800163F4 calls it.
   EVERY 0x8001xxxx ADDRESS IN THIS BODY IS A CONSTANT, NOT A SYMBOL, and
   `ovlverify --raw' proves it: the target's only relocated fields are the two
   `jal's and the six D_800E3DF0/D_800E3E48 `%hi'/`%lo' halves (12 raw
   differences, all of them link-time).  So the `%lo(D_80012194)' and
   `%lo(D_800121E0)' splat prints are FICTION -- splat names whatever address a
   bare `lui 0x8001' pairs with -- and the stores are plain displacements off
   a register holding 0x80010000.
   TWO MEASURED FACTS, and both are about keeping the displacement OUT of the
   giv:
   - the three straight-line blocks need THREE pointer locals (`b', `c', `d'),
     each assigned where its block is -- the func_lo16_800163F4 rule.  The
     target materialises `lui $v0, 0x8001' three times.
   - BOTH LOOPS OVER A CONSTANT-ADDRESS ARRAY MUST BE SUBSCRIPTED OFF A
     POINTER LOCAL, NOT OFF THE FOLDED ADDRESS.  `*(u8 *)(0x800121C0 + i * 2)'
     makes loop.c fold the whole address into the giv -- `lui'/`ori 0x21C6'
     with a ZERO displacement, and one giv per address, so the four-element
     clear got two of them: 151 words / 31 aligned differences for the body.
     Written `b[0x21C0 + i * 2]' the giv is `b + i * 2' (init `lui'/`ori
     0x80010006') and 0x21C0/0x21C1 stay as `sb' displacements, which is also
     what combines the two stores onto ONE register.  The same rewrite on the
     20-iteration loop gives its three givs -- stride 1 at 0x80010013, stride 4
     at 0x8001004C, stride 0x8C at 0x80010A64 -- off the single `q'.
   The 4-byte copy at +0x21E8 is `lwl'/`lwr' + `swl'/`swr', so its record type
   must have ALIGNMENT 1: UnkDngLo16Save4 is `u8 unk_00[4]'.  The 0x8C-byte
   copy is the aligned `lw'/`sw' block move, which is why it reuses
   Unk800E3E48 (a `u32' member, align 4) -- see matching-levers, "A WHOLE-STRUCT
   ASSIGNMENT's copy expansion is picked by ALIGNMENT".
   The 0x800102F0 argument stays a `lui'/`ori' INSIDE the loop with
   `addu $a1, $s2, $a1' because it is an ARGUMENT and not a MEM address, so
   there is no displacement for the low half to go into; its giv is the bare
   `i * 0x54'. */
void func_lo16_80017068(void)
{
    u8 *b;
    u8 *c;
    u8 *d;
    u8 *q;
    s32 i;

    b = (u8 *)0x80010000;
    b[0x2194] = 5;
    b[0x21BA] = 5;
    b[0x2195] = 4;
    b[0x21BB] = 4;
    b[0x2196] = 4;
    b[0x2197] = 0x64;
    b[0x2199] = 0x10;
    b[0x21BC] = 0x10;
    *(s16 *)(b + 0x219A) = 0x10;
    b[0x21A5] = 1;
    *(s32 *)(b + 0x21A8) = 0x6000;
    *(s32 *)(b + 0x21B0) = 0x6000;
    b[0x21A7] = 0;
    *(s32 *)(b + 0x21AC) = 0;
    *(s16 *)(b + 0x21B4) = 0;
    *(s16 *)(b + 0x21B6) = 0;
    *(s16 *)(b + 0x21BE) = 0x400;
    for (i = 3; i >= 0; i--)
    {
        b[0x21C0 + i * 2] = 0;
        b[0x21C1 + i * 2] = 0;
    }
    c = (u8 *)0x80010000;
    c[0x21E0] = 0xFF;
    c[0x21E1] = 0xFF;
    *(s32 *)(c + 0x21E4) = 0;
    for (i = 19; i >= 0; i--)
    {
        func_80041E28((s32 *)&D_800E3E48[i], (s32 *)(0x800102F0 + i * 0x54));
        D_800E3DF0w[i] = (s32)&D_800E3E48[i];
    }
    q = (u8 *)0x80010000;
    for (i = 19; i >= 0; i--)
    {
        *(UnkDngLo16Save4 *)(q + 0x21E8 + i * 4) = *(UnkDngLo16Save4 *)(q + 0x248 + i * 4);
        q[0x2238 + i] = func_800422A8(*(s32 *)(q + 0x29C + i * 4), 0x80010248, 4, 0x14);
        *(Unk800E3E48 *)(q + 0x2260 + i * 0x8C) = D_800E3E48[i];
        q[0x224C + i] = func_800422A8(D_800E3DF0w[i], (s32)D_800E3E48, 0x8C, 0x14);
    }
    d = (u8 *)0x80010000;
    *(s32 *)(d + 0x2D58) = 0;
    *(s16 *)(d + 0x2D50) = 0;
}

/* 3 words, 0 differing. */
void func_lo16_80017294(void)
{
    D_800DCF5A = 0;
}

/* 107 words, 0 differing.  Parked by h176 at 107 / 4 aligned differences;
   docs/dng-parks/func_lo16_800172A0.c carried its measured table and all six
   of its facts below still hold.  WHAT CLOSED IT was THREE SHORT-LIVED LOCALS
   HOISTED ABOVE THE REFERENCE-BUMP LOOP, and the mechanism is that a
   `do { } while (0)' is a sched1 BARRIER as well as an allocation device:
   the bump is needed (without it the body is 107 / 10, every row the $s4/$s5
   exchange), but it also stops the three address materialisations the target
   schedules ABOVE the r + 0xC / r + 0x18 / r + 0x26 stores from crossing it,
   and those three cannot be reached from any statement order.  Computing them
   into locals BEFORE the device puts them in the device's own basic block:

       fp = (u32)func_800C7B38;      the %hi/%lo pair, target words 76-77
       g  = D_80083460h;             the %hi/%lo pair, target words 78, 80
       c  = *(s16 *)(r + 0x24);      the read-back `lh', target word 79

   All three are LOAD-BEARING and measured: no `fp' is 107 / 7, no `g' is
   107 / 5, no device at all is 107 / 10, and the device alone (the parked
   body) is 107 / 4.  `c' MUST BE `s32': as `s16' the read is `lhu' plus a
   sll/sra pair and the body is 109 / 4.  `c' must also be read AFTER the
   0xC and 0x18 stores -- read immediately after its own store, cse folds the
   constant 0x40 and the body is 102 words / 7 with the multiply collapsed to
   `addiu $v0, $s4, 0x3120'.
   STATEMENT ORDER, measured: the device must sit after the 0xC/0x18 stores
   and before the 0xB4 store.  The device before the whole r-record block is
   107 / 4 with only the 0x26 store misplaced, and at the very END of the
   if-body it is 107 / 2 -- the best figure reachable without the locals.
   MEASURED AND FREE, so NOT the reason this lands: writing the r-record
   stores as array refs (`((s16 *)r)[19] = n' etc.) is 107 / 0 as well, so
   MEM_IN_STRUCT_P is not involved here.
   The six facts from the park that this body still relies on: `s32 a' for the
   angle (as `s16' it is 110 / 52); the b + 0xA8 store BEFORE the b + 0xAC
   store (the other order is 108 / 14); the 0xB0 sign as a TWO-ARM if/else
   (the `v = -0x800; if (...) v = 0x800;' form is 110 / 52); the clamp reading
   q + 0x1C once signed (`lh') and once unsigned (`lhu'); and three pointer
   locals off ONE `lui' -- b = &D_80083178, q = b + 0x1C4 (the grid descriptor
   at 0x8008333C, a FIFTH way this unit reaches it) and r = b + 0xB8. */
void func_lo16_800172A0(u8 *p, s32 n)
{
    u8 *b;
    u8 *q;
    u8 *r;
    s32 a;
    s16 t;
    s16 k;
    s16 v;
    s32 c;
    u32 fp;
    u16 *g;

    b = (u8 *)&D_80083178;
    q = b + 0x1C4;
    r = b + 0xB8;
    a = (rand() & 0x1FFF) - 0x1000;
    if ((D_80013714 & 2) == 0)
    {
        t = *(u16 *)(p + 0x2) + (func_80064584(a) << 1);
        *(s16 *)(b + 0xA4) = t;
        if (t < 0)
        {
            *(s16 *)(b + 0xA4) = 0;
        }
        else if (t >= *(s16 *)(q + 0x1C))
        {
            *(s16 *)(b + 0xA4) = *(u16 *)(q + 0x1C) - 1;
        }
        t = *(u16 *)(p + 0x6) + (func_800644B8(a) << 1);
        *(s16 *)(b + 0xA6) = t;
        if (t < 0)
        {
            *(s16 *)(b + 0xA6) = 0;
        }
        else if (t >= *(s16 *)(q + 0x1E))
        {
            *(s16 *)(b + 0xA6) = *(u16 *)(q + 0x1E) - 1;
        }
        *(s16 *)(b + 0xA8) = *(u16 *)(p + 0xA) - 0x400;
        *(s16 *)(b + 0xAC) = 0;
        if ((rand() & 1) != 0)
        {
            v = 0x800;
        }
        else
        {
            v = -0x800;
        }
        *(s16 *)(b + 0xB0) = v;
        *(u8 **)(r + 0x0) = r + 4;
        *(s32 *)(r + 0x14) = 1;
        *(s16 *)(r + 0x24) = 0x40;
        *(u8 **)(r + 0xC) = p;
        *(s32 *)(r + 0x18) = 0;
        fp = (u32)func_800C7B38;
        g = D_80083460h;
        c = *(s16 *)(r + 0x24);
        do
        {
            *(s16 *)(r + 0x26) = n;
        } while (0);
        *(u32 *)(b + 0xB4) = fp;
        k = n + (c + 1) * 48;
        *(s16 *)(b + 0x98) = k;
        *(s32 *)(r + 0x10) = k;
        g[5]++;
    }
}

/* 13 words, 0 differing.  The counter decrement is the FIRST statement of the
   body, not the `for' increment: as the increment it is 13 words / 5 differing,
   every row being `addiu $a0, $a0, -0x1' after the three stores instead of
   before them.  The three `sh's come out on TWO base registers (the cell and
   the cell + 2) because loop.c reduces the three subscripts into two givs; the
   flat three-halfword UnkDungeonCell gives that with no device. */
void func_lo16_8001744C(void)
{
    UnkDungeonCell *p;
    s32 i;

    p = D_800EA000_s;
    i = 0x1000;
    do
    {
        i--;
        p->unk_00 = 0;
        p->unk_04 = 0;
        p->unk_02 = 0;
        p++;
    } while (i > 0);
}

/* 44 words, 0 differing.  func_lo16_80017668's loop with bounds instead of
   counts.  `i < y + h' must be written INLINE: hoisting it into a local
   (`e = y + h; i < e') loses the target's `addu $t2, $v1, $zero' copy of the
   bound -- 43 words / 34 differing.  The cell base is an `s32' for the same
   reason as in func_lo16_80019A84, and it ALSO keeps the `lui'/`addiu' pair
   ahead of the outer gate, which is why the `beqz' delay slot is a `nop'; left
   to loop.c the pair lands in the delay slot and the body is 42 / 40.
   Subscript `(i << g->unk_14) + j' as in func_lo16_80017668. */
void func_lo16_80017480(s16 x, s16 y, s16 w, s16 h, u16 mask)
{
    UnkDngLo16Grid *g;
    s32 c;
    s32 i;
    s32 j;

    g = (UnkDngLo16Grid *)D_8008333C;
    c = (s32)D_800EA000_s;
    for (i = y; i < y + h; i++)
    {
        for (j = x; j < x + w; j++)
        {
            ((UnkDungeonCell *)((j + (i << g->unk_14)) * 6 + c))->unk_04 &= mask;
        }
    }
}

/* 12 words, 0 differing. */
void func_lo16_80017530(void)
{
    func_lo16_80017480(0, 0, 0x40, 0x40, 0);
}

/* 9 words, 0 differing.  Counter down, cursor UP, so the two are separate
   induction variables and the source cannot be an ascending subscript:
   `for (i = 0; i < 0x24; i++) D_800E2970_s[i].unk_0C = 0;' is reversed by
   loop.c into a bgez countdown with a DECREMENTING pointer -- 10 words, 10
   differing. */
void func_lo16_80017560(void)
{
    UnkDngRoom2970 *p;
    s32 i;

    p = D_800E2970_s;
    for (i = 0x24; i > 0; i--)
    {
        p->unk_0C = 0;
        p++;
    }
}

/* 57 words, 0 differing.  TWO FACTS, and the second is a device-shaped one.
   - `cy = y' into an `s32' LOCAL, not the `s16' parameter.  The target
     sign-extends y IN PLACE (`sll $a1, $a1, 16' / `sra $a1, $a1, 16') and then
     increments and shifts that register with no further extension; using the
     parameter directly keeps the raw y alive in a second register and
     re-extends it inside the loop -- 60 words / 28 aligned differences, of
     which the extra `move $t2, $a1' and the in-loop `sll'/`sra' pair are three.
     x and w stay as the parameters, where the target keeps `x << 16' in $a0
     and re-`sra's it per outer iteration.
   - gates 2, 3 and 4 are ONE `if' with two `||', and `g' is materialised
     inside the second term with a COMMA EXPRESSION.  That is ugly and it is
     the only spelling that puts `lui %hi(D_8008333C)' after the `blez $t0'
     so reorg can take it into that branch's delay slot: the same three gates
     written separately with `g = ...' before them is 58 words with a `nop'
     in the slot (3 aligned rows), `g' before the y gate is 57 words / 13, the
     cast inlined at all three use sites is 58 / 17, and gates 3||4 combined
     with gate 2 separate is 58 / 53.  Call it macro residue rather than a
     device: a comma in a condition is what a bounds-check macro collapses to.
   The subscript is `(cy << g->unk_14) + cx', shift first, as in
   func_lo16_80017668.  The return is `s16' -- `return v' on a `u16' local is
   the `sll 16'/`sra 16' pair at .Llo16_800175F4. */
s16 func_lo16_80017584(s16 x, s16 y, s16 w, s16 h)
{
    UnkDngLo16Grid *g;
    u16 v;
    s32 i;
    s32 j;
    s32 cx;
    s32 cy;

    cy = y;
    if (cy <= 0)
    {
        return -1;
    }
    if (x <= 0 || (g = (UnkDngLo16Grid *)D_8008333C, cy + h >= (1 << g->unk_16)) ||
        x + w >= (1 << g->unk_14))
    {
        return -1;
    }
    for (i = h; i > 0; i--)
    {
        for (j = w, cx = x; j > 0; j--, cx++)
        {
            v = D_800EA000_s[(cy << g->unk_14) + cx].unk_04;
            if (v != 0)
            {
                return v;
            }
        }
        cy++;
    }
    return 0;
}

/* 33 words, 0 differing.  UnkDngLo16Grid, as in func_lo16_80019A84: a `u8 *'
   grid pointer lets loop.c hoist the shift read out of the inner loop, 33
   words / 12 differing.  The subscript is `(y << g->unk_14) + j' -- the
   shift FIRST; `j + (y << ...)' is 1 differing, the one `addu' with its
   operands exchanged.  func_lo16_80017480 is this body with a bound-tested
   loop and `&=' for `=', and there the subscript is the other way round. */
void func_lo16_80017668(s16 x, s16 y, s16 w, s16 h, u16 v)
{
    UnkDngLo16Grid *g;
    s32 i;
    s32 j;

    g = (UnkDngLo16Grid *)D_8008333C;
    for (; h > 0; h--)
    {
        for (i = w, j = x; i > 0; i--, j++)
        {
            D_800EA000_s[(y << g->unk_14) + j].unk_04 = v;
        }
        y++;
    }
}

/* 47 words, 0 differing.  FIRST COMPILE, so every spelling in it is a choice
   and not a measurement; what follows is what the listing dictated, not what
   was priced.  The compaction loop keeps TWO cursors into D_800E2970 -- the
   source `p' and the destination `q = p' -- and `k = i' rather than `k = 0',
   because the target's second zero is `addu $t1, $a3, $zero', a copy of the
   counter, exactly as in func_lo16_80016F70; with `s32' on both, cse.c:1355
   prefers the register already holding 0 and `k = 0' gives the same copy, so
   this one is NOT MEASURABLE rather than free.  `*q = *p' is a 0x14-byte
   struct assignment and comes out as the target's five aligned word moves.
   The second loop is plain ascending `D_800E2970_s[i]' subscripts that loop.c
   strength-reduces into the +0x14 cursor; it is NOT reversed because `k' is a
   variable, which is what distinguishes it from func_lo16_800177A8. */
void func_lo16_800176EC(void)
{
    UnkDngRoom2970 *p;
    UnkDngRoom2970 *q;
    s32 i;
    s32 k;

    i = 0;
    k = i;
    p = D_800E2970_s;
    q = p;
    for (; i < 0x24; i++)
    {
        if (p->unk_0A != 0)
        {
            if (i != k)
            {
                *q = *p;
            }
            q++;
            k++;
        }
        p++;
    }
    for (i = k; i < 0x24; i++)
    {
        D_800E2970_s[i].unk_0A = 0;
        D_800E2970_s[i].unk_0E = 0;
        D_800E2970_s[i].unk_10 = 0;
    }
    D_8008146E = k;
}

/* 12 words, 0 differing.  Descending subscript, as in func_lo16_80017018 --
   ascending is 12 words / 9 differing, every row being the reversal's
   forward-walking pointer against the target's backward one. */
void func_lo16_800177A8(void)
{
    s32 i;

    for (i = 0x23; i >= 0; i--)
    {
        D_800E2970_s[i].unk_0A = 0;
        D_800E2970_s[i].unk_0E = 0;
        D_800E2970_s[i].unk_10 = 0;
    }
}

/* 29 words, 0 differing.  Three facts, each measured:
   - the room base is a pointer local assigned BEFORE the subscript, which is
     what puts `lui'/`addiu %lo(D_800E2970)' ahead of the index arithmetic;
   - `s16 n = p->unk_0E' is read ONCE and reused for both the subscript and the
     bump -- reading the field twice is `lhu' + `lh' and 29 words / 20
     differing;
   - the mark address associates as (n * 4 + r * 0x40) + base.  `&D_800E2C40_s[r][n]'
     reassociates to (n * 4 + base) + r * 0x40 (5 differing) and the flat
     `&D_800E2C40_s[r * 0x10 + n]' is 30 words / 23, so the integer form is
     written out. */
void func_lo16_800177D8(s16 r, u8 a, u8 b, s16 c)
{
    UnkDngRoom2970 *base;
    UnkDngRoom2970 *p;
    UnkDngMark2C40 *m;
    s16 n;

    base = D_800E2970_s;
    p = &base[r];
    if (p->unk_0A != 0)
    {
        n = p->unk_0E;
        p->unk_10 = D_800E2C40_s[r];
        m = (UnkDngMark2C40 *)(n * 4 + (r << 6) + (s32)D_800E2C40_s);
        p->unk_0E = n + 1;
        m->unk_02 = c;
        m->unk_00 = a;
        m->unk_01 = b;
    }
}

/* 148 words, 0 differing.  The four-spot placement: draw a random free cell,
   reject it against both occupancy tables, stamp it into D_800E3CD8 and stop
   on a 1-in-64 roll.  THREE MEASURED FACTS:
   - D_800E3CD8 IS SUBSCRIPTED, NOT REACHED THROUGH A POINTER LOCAL.  With
     `m = &D_800E3CD8[i]' and `m->unk_00' the body is 148 words / 12 aligned
     differences: `m' and the second buf[1] copy exchange $a3 and $t0 and the
     `sll $s0, 3' moves two words early.  Four other spellings (the `m'
     assignment before the two reads, after them, declared first, declared
     last) all measure the same 12, so this is a PSEUDO-COUNT fault and not
     a priority one -- the same shape as func_lo16_8001D9CC's 52 rows in this
     unit, and the same cure.
   - buf[0] and buf[1] ARE READ INTO TWO SEPARATE PAIRS OF LOCALS: `bx'/`by'
     for the D_800E3CD8 stores and the func_8009A21C arguments, and
     `cx'/`cy' for the three cell-address computations.  One pair used for
     everything is 147 words / 21; reading buf directly at the store and call
     sites with one pair for the addresses is 152 / 31.  The target's four
     `lbu's say it plainly: `buf' is a stack array whose address escaped into
     func_800A4E2C, so every intervening store through a register invalidates
     cse's record of it and only a LOCAL carries a value across one.
   - the cell base is an `s32' (`(index * 6) + cb'), which is what puts the
     index first in the final `addu' -- func_lo16_80019A84's rule -- and the
     cell address is written out THREE times rather than through `c',
     because the target recomputes it after each store.
   The retry on a collision is a `goto' back to the top of the loop body;
   both scans' hit arms share it and jump2 does not need any help.  The
   stray `i++' between the two loops is real: the target's exit block
   increments before the clear loop's guard, so the fall-out at i == 4 goes
   to 5 and the clear loop is skipped, while a `break' lands on i + 1.
   D_80012090 is the CONSTANT ADDRESS here (`lui $v1' / `lw $v1, %lo($v1)',
   one register), as in func_lo16_8001E660 -- SO THIS BODY ADDRESSES A
   CONSTANT BASE and the masked verifier cannot see that displacement. */
void func_lo16_8001784C(void)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    u8 buf[2];
    s32 bx;
    s32 by;
    s32 cx;
    s32 cy;
    s32 cb;
    s32 i;
    s32 j;

    g = (UnkDngLo16Grid *)D_8008333C;
    cb = (s32)D_8008333C[0];
    if (*(s32 *)0x80012090 != 2 && D_8008146C == 0x28)
    {
        return;
    }
    for (i = 0; i < 4; i++)
    {
    retry:
        while ((s16)func_800A4E2C(&buf[0], &buf[1]) < 0)
        {
        }
        for (j = 0; j < 0x40; j++)
        {
            if (D_800E3548_s[j].unk_01 != 0 && D_800E36C8[j].unk_00 == buf[0] &&
                D_800E36C8[j].unk_01 == buf[1])
            {
                goto retry;
            }
        }
        for (j = 0; j < 0x20; j++)
        {
            if (D_800E3648_s[j].unk_01 != 0 && D_800E39C8[j].unk_06 == buf[0] &&
                D_800E39C8[j].unk_07 == buf[1])
            {
                goto retry;
            }
        }
        bx = buf[0];
        by = buf[1];
        D_800E3CD8[i].unk_00 = 2;
        D_800E3CD8[i].unk_02 = bx;
        D_800E3CD8[i].unk_04 = by;
        cx = buf[0];
        cy = buf[1];
        c = (UnkDungeonCell *)((cx + (cy << g->unk_14)) * 6 + cb);
        c->unk_02 -= 0x20;
        D_800E3CD8[i].unk_06 = ((UnkDungeonCell *)((cx + (cy << g->unk_14)) * 6 + cb))->unk_02;
        ((UnkDungeonCell *)((cx + (cy << g->unk_14)) * 6 + cb))->unk_00 = 1;
        func_8009A21C(bx, by, 0x20);
        if ((func_800A6D30() & 0x3F) != 0)
        {
            break;
        }
    }
    i++;
    for (; i < 4; i++)
    {
        D_800E3CD8[i].unk_00 = 0;
    }
}

/* 84 words, 0 differing.  ONE MEASURED FACT, and it is the far-column index
   in loop 1: it must be `(i << g->unk_14) + (1 << g->unk_14) - 1', NOT
   `((i + 1) << g->unk_14) - 1'.  Both are the same value and the second is
   the natural spelling; it is 84 words / 16 aligned differences, every row a
   register permutation.  Mechanism: with `i + 1' written as an addition, cse
   unifies it with the loop's own `i = i + 1' increment, so the increment is
   emitted EARLY (word 26, in the `lh 0x14' load-delay slot) and the far index
   reuses the incremented biv -- no register ever holds the constant 1 inside
   the body, so loop.c has no movable to hoist and the 1 appears only at the
   bottom test, which cse2 materialises AFTER the strength-reduced bases.
   Distributing the shift puts a `1 << g->unk_14' in the body, the literal 1
   becomes a loop.c MOVABLE, and the preheader comes out in the target's order
   `3 / 0x400 / 1 / lui / addiu base / addiu base - 6'.
   MEASURED AND FREE, so NOT the reason this lands: `((1 + i) << ...) - 1' and
   `((i + 1) << ...) + -1' are both 84 / 16 like the parked form, and
   `(i << g->unk_14) + ((1 << g->unk_14) - 1)' -- the same distribution with
   the constant folded -- is 86 / 13.  MEASURED AND WORSE: the far-edge cell
   stored first (84 / 40), both cell pointers computed at the top of the body
   (83 / 35), a function-scope `s32 w = 1' for every literal 1 (82 / 15, it
   collapses two of the target's four materialisations of 1), `w = 1' assigned
   inside either loop body (84 / 16..29), and the bound written `(1 <<
   g->unk_16) > i' (84 / 16, free).  Parked by h172 and h181 at 84 / 16;
   docs/dng-parks/func_lo16_80017A9C.c has their full table. */
void func_lo16_80017A9C(void)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    s32 i;

    g = (UnkDngLo16Grid *)D_8008333C;
    for (i = 0; i < (1 << g->unk_16); i++)
    {
        c = &D_800EA000_s[i << g->unk_14];
        c->unk_00 = 3;
        c->unk_02 = 0x400;
        c->unk_04 |= 0x8001;
        c = &D_800EA000_s[(i << g->unk_14) + (1 << g->unk_14) - 1];
        c->unk_00 = 3;
        c->unk_02 = 0x400;
        c->unk_04 |= 0x8001;
    }
    for (i = 0; i < (1 << g->unk_16); i++)
    {
        c = &D_800EA000_s[i];
        c->unk_00 = 3;
        c->unk_02 = 0x400;
        c->unk_04 |= 0x8001;
        c = &D_800EA000_s[(((1 << g->unk_16) - 1) << g->unk_14) + i - 1];
        c->unk_00 = 3;
        c->unk_02 = 0x400;
        c->unk_04 |= 0x8001;
    }
}

s16 func_lo16_80017F88(s16, s16 *, s16 *, s16);
s16 func_lo16_8001816C_4(s16, s16 *, s16 *, s16) __asm__("func_lo16_8001816C");
s16 func_lo16_80017EBC(s16 r);
s32 func_lo16_80018304(s16 x, s16 y, s16 z, s16 d);

s16 func_lo16_80017BEC(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    UnkDungeonCell *c3;
    s16 *bd;
    s16 *be;
    s16 *p1;
    s16 *p2;
    s32 cb;
    s16 ox;
    s16 oy;
    u16 sr;
    s16 best;
    s16 h;
    s16 cnt;
    s32 found;
    s32 i;
    u16 v;
    s32 tx;

    cb = (s32)D_8008333C[0];
    g = (UnkDngLo16Grid *)D_8008333C;
    sr = r;
    h = func_lo16_80017F88(r, &ox, &oy, 0);
    if (h >= 0x200)
    {
    fail:
        return 0;
    }
    {
        tx = ox + (oy << g->unk_14);
        c1 = (UnkDungeonCell *)(tx * 6 + cb);
        c1->unk_04 |= 0x100;
        cnt = func_lo16_80017EBC(r);
        bd = D_8006CCE8;
        be = D_8006CCD8;
        for (;;)
        {
            best = -1;
            found = 0;
            i = 7;
            p2 = bd + 7;
            p1 = be + 7;
            for (; i >= 0; i--)
            {
                if ((s16)func_lo16_80018304(ox, oy, h, i) != 0)
                {
                    tx = (ox + *p1) + ((oy + *p2) << g->unk_14);
                    c = (UnkDungeonCell *)(tx * 6 + cb);
                    v = c->unk_04;
                    if ((v & 0x100) == 0)
                    {
                        c->unk_04 = v | 0x200;
                        best = i;
                    }
                    found++;
                }
                p2--;
                p1--;
            }
            if (found == 0)
            {
                goto fail;
            }
            if (best >= 0)
            {
                ox = (u16)ox + (u16)be[best];
                oy = (u16)oy + (u16)bd[best];
                tx = ox + (oy << g->unk_14);
                c2 = (UnkDungeonCell *)(tx * 6 + cb);
                cnt--;
                c2->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
                h = (s16)func_800BCB04((ox * 64 + 0x20) & 0xFFE0,
                                       (oy * 64 + 0x20) & 0xFFE0, -0x400);
            }
            else
            {
                h = func_lo16_8001816C_4((s16)sr, &ox, &oy, 1);
                if (h >= 0x200)
                {
                    goto fail;
                }
                tx = ox + (oy << g->unk_14);
                c3 = (UnkDungeonCell *)(tx * 6 + cb);
                cnt--;
                c3->unk_04 |= 0x100;
                if (cnt <= 0)
                {
                    return 1;
                }
            }
        }
    }
}

/* 51 words, 0 differing.  THE IN-LOOP ROOM POINTER IS A SECOND `&base[r]'
   WRITTEN INSIDE THE LOOP, and that is the whole fight -- loop.c hoists the
   invariant address into the preheader, cse2 then finds `base + r * 0x14'
   already live in the entry block (the preheader is the blez's fall-through,
   so it is the SAME cse block) and rewrites it as `addu $t0, $v1, $zero'
   AFTER the gate.  Figures, all mid-fight and taken while the head was still
   wrong, so read them as directions: one pointer and no alias at all is 50
   words / 49; `q = p' before the loop puts the copy BEFORE the gate and makes
   the pre-gate reads go through the copy's register, 51 / 10; `q = p' as the
   first loop-body statement is coalesced away, 50 / 42.
   `base = D_800E2970_s; p = &base[r]' as in func_lo16_800177D8 -- off the bare
   symbol the lui/addiu lands after the index arithmetic, 51 / 17.
   The cell base is `D_8008333C[0]' SUBSCRIPTED OFF THE DECLARED ARRAY, which
   is what gives `lw $t2, %lo(D_8008333C)($t1)' symbolic off the lui while
   `g->unk_14' goes through the `addiu %lo' base -- the split-at-index-0 shape
   of func_lo16_8001703C, here with the two halves of one symbol in two
   registers at once.  `g->unk_00' puts that load at 0($a0) instead.
   The shift read is NOT hoisted out of either loop even though nothing in the
   loop stores: `g->unk_14' through UnkDngLo16Grid is MEM_IN_STRUCT_P and the
   target reads it once in the preheader, which the struct form gives. */
s16 func_lo16_80017EBC(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *base;
    UnkDngRoom2970 *p;
    UnkDngRoom2970 *q;
    UnkDungeonCell *c;
    s16 n;
    s16 i;
    s16 j;
    s16 y;

    n = 0;
    base = D_800E2970_s;
    p = &base[r];
    g = (UnkDngLo16Grid *)D_8008333C;
    y = p->unk_02;
    for (i = p->unk_06; i > 0; i--)
    {
        q = &base[r];
        c = (UnkDungeonCell *)D_8008333C[0] + (y << g->unk_14) + q->unk_00;
        for (j = q->unk_04; j > 0; j--)
        {
            if ((c->unk_04 & 0x8500) == 0)
            {
                n++;
            }
            c++;
        }
        y++;
    }
    return n;
}

extern u32 D_8008333C[];
extern UnkDngLo16Grid D_8008333C_g __asm__("D_8008333C");
s16 func_lo16_80017F88(s16 r, s16 *ox, s16 *oy, s16 f);

s16 func_lo16_80017F88(s16 r, s16 *ox, s16 *oy, s16 f)
{
    UnkDungeonCell *c;
    s32 cb;
    s16 y;
    s16 n;
    s16 x;
    s16 w;
    s16 h;
    s16 best;
    u16 v;
    u16 t;
    s32 fl;

    best = -0x200;
    cb = (s32)D_8008333C[0];
    y = D_800E2970_s[r].unk_02;
    for (n = D_800E2970_s[r].unk_06; n > 0; n--)
    {
        x = D_800E2970_s[r].unk_00;
        fl = f;
        for (w = D_800E2970_s[r].unk_04; w > 0; w--)
        {
            c = (UnkDungeonCell *)((x + (y << D_8008333C_g.unk_14)) * 6 + cb);
            v = c->unk_04;
            if ((v & 0x8400) == 0)
            {
                if (fl == 0 || (v & 0x300) == 0x200)
                {
                    t = y * 64 + 0x20;
                    h = func_800BCB04((x * 64 + 0x20) & 0xFFE0, t, -0x400);
                    if (h < 0x200 && best < h)
                    {
                        *ox = x;
                        *oy = y;
                        best = h;
                    }
                }
            }
            x++;
        }
        y++;
    }
    if (best == -0x200)
    {
        best = 0x200;
    }
    return best;
}

/* 102 words, 0 differing.  func_lo16_80017EBC's room walk with a height
   probe in the inner loop.  ONE MEASURED FACT and it is the brief's
   fold_truthop precondition firing exactly as stated: the two cell-flag
   tests must be NESTED `if's.  Written
   `if ((v & 0x8400) == 0 && (v & 0x300) == 0x200)' fold_truthop merges them
   into a single `andi $v0, $v0, 0x8700' against 0x200 -- two BIT TESTS ON
   ONE LOCAL, which is the one case where it fires -- and the body comes out
   99 words / 12 aligned differences, three words SHORT.
   The room record is re-read off the BARE SYMBOL inside the outer loop
   (`D_800E2970_s[r].unk_00' etc.), not through a `base' local as in
   func_lo16_80017EBC: the `lui'/`addiu %lo(D_800E2970)' pair is inside the
   loop in this listing.  The cell pointer is TWO pointer additions --
   `g->unk_00 + (y << g->unk_14) + x', which is the target's two separate
   *6 multiplies; one subscript `[(y << g->unk_14) + x]' would be one.
   `u16 t' is what gives the `andi $a1, $s4, 0xFFFF' on the second argument
   where the first is masked 0xFFE0 in the source.  `y' is `s16' off the u16
   field, which is why its load is `lhu' and the three loop counters' are
   `lh' -- the same split func_lo16_80017EBC has. */
s16 func_lo16_8001816C(s16 r, s16 *ox, s16 *oy)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    s16 y;
    s16 n;
    s16 x;
    s16 w;
    s16 h;
    u16 v;
    u16 t;

    g = (UnkDngLo16Grid *)D_8008333C;
    y = D_800E2970_s[r].unk_02;
    for (n = D_800E2970_s[r].unk_06; n > 0; n--)
    {
        x = D_800E2970_s[r].unk_00;
        c = g->unk_00 + (y << g->unk_14) + x;
        for (w = D_800E2970_s[r].unk_04; w > 0; w--)
        {
            v = c->unk_04;
            if ((v & 0x8400) == 0)
            {
                if ((v & 0x300) == 0x200)
                {
                    t = y * 64 + 0x20;
                    h = (s16)func_800BCB04((x * 64 + 0x20) & 0xFFE0, t, -0x400);
                    if (h < 0x200)
                    {
                        *ox = x;
                        *oy = y;
                        return h;
                    }
                }
            }
            x++;
            c++;
        }
        y++;
    }
    return 0x200;
}

/* 88 words, 0 differing.  THE WHOLE FIGHT WAS GATE SHAPE, and it is three
   facts about where a shared `return 0' comes from:
   - the first two gates are ONE `if' with `||'.  Written as two separate
     `if's the second one's `return 0' is not cross-joined with the others and
     costs a duplicated `j'/`move $v0, $zero' -- 87 words / 13 aligned rows.
   - the 0x200 gate must be an `if (h < 0x200) { ... }' WRAPPING the tail with
     the final `return 0' as its fall-through, not `if (h >= 0x200) return 0;'.
     The latter duplicates the return-0 block again: 87 / 11.
   - with that wrapping, `if (z >= h) return 2;' is right and
     `if (z < h) {...} return 2;' is 87 / 11.
   `nx' and `ny' are `s16' locals: that is what turns `(x + dx[d]) * 64' into
   the target's single `sll 16'/`sra 10' pair.  The `& 0xFFE0' is in the
   source -- a u16 parameter would have masked with 0xFFFF.  The step tables
   are read `(u16)D_8006CCD8[d]' because the listing uses `lhu' and the
   project declares them `s16 []'.  `(s16)' on func_800BCB04's result is real:
   its declaration returns `s32' and the listing sign-extends. */
s32 func_lo16_80018304(s16 x, s16 y, s16 z, s16 d)
{
    u16 buf[4];
    s16 nx;
    s16 ny;
    s16 h;

    if (func_8009A540((u16)d, x, y, z - 0x20) == 0 || func_8009A350(x, y, d, buf) == 0)
    {
        return 0;
    }
    nx = x + (u16)D_8006CCD8[d];
    ny = y + (u16)D_8006CCE8[d];
    if ((buf[0] & 0x8400) != 0)
    {
        return 0;
    }
    h = (s16)func_800BCB04((nx * 64 + 0x20) & 0xFFE0, (ny * 64 + 0x20) & 0xFFE0, z - 0x20);
    if (h < 0x200)
    {
        if (z >= h)
        {
            return 2;
        }
        if (h - z < 0x21)
        {
            return 1;
        }
    }
    return 0;
}

extern u8 *D_8001F604[];
extern s16 D_lo16_8001F586;
extern void *D_800DF258[];
u8 *func_8004068C(u8 *, u8 *);
s32 func_lo16_800199C8(s16 r);
void func_lo16_80018464(s16 r);

void func_lo16_80018464(s16 r)
{
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *room;
    UnkDngRoom2970 *r2;
    UnkDungeonCell *c;
    u8 *p;
    u8 *q;
    u8 *b;
    s32 cb;
    s32 n;
    s32 i;

    b = (u8 *)D_8008148C;
    D_80081480 = D_8008148C;
    cb = (s32)D_8008333C[0];
    g = (UnkDngLo16Grid *)D_8008333C;
    func_8003E4FC(6, D_8001F604[(s16)(r - 1)], 0);
    func_8003F320();
    p = b + 4;
    g->unk_14 = *(u16 *)b;
    g->unk_18 = (1 << g->unk_14) - 1;
    g->unk_16 = *(u16 *)(b + 2);
    g->unk_1C = 0x40 << g->unk_14;
    g->unk_1A = (1 << g->unk_16) - 1;
    g->unk_1E = 0x40 << g->unk_16;
    n = 0;
    while (*(u16 *)(p + 4) != 0)
    {
        q = p;
        q = p + 8;
        room = &D_800E2970_s[n];
        room->unk_0A = 1;
        room->unk_00 = *(u16 *)p;
        room->unk_02 = *(u16 *)(p + 2);
        room->unk_04 = *(u16 *)(p + 4);
        room->unk_06 = *(u16 *)(p + 6);
        room->unk_0E = 0;
        while (*q != 0)
        {
            r2 = &D_800E2970_s[n];
            r2->unk_10 = (void *)((n << 6) + (s32)D_800E2C40_s);
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_00 = *q++;
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_01 = *q++;
            ((UnkDngMark2C40 *)(r2->unk_0E * 4 + (n << 6) + (s32)D_800E2C40_s))->unk_02 = *q;
            q += 2;
            r2->unk_0E++;
        }
        n++;
        q += 2;
        p = q;
    }
    q = p;
    q = p + 8;
    D_8008146E = n;
    n = 0;
    while (*q != 0)
    {
        D_800E3CD8[n].unk_00 = q[2] + 2;
        D_800E3CD8[n].unk_02 = q[0];
        D_800E3CD8[n].unk_04 = q[1];
        c = (UnkDungeonCell *)((q[0] + (q[1] << g->unk_14)) * 6 + cb);
        c->unk_02 -= 0x20;
        D_800E3CD8[n].unk_06 = c->unk_02;
        if (D_800E3CD8[n].unk_00 == 2)
        {
            ((UnkDungeonCell *)((q[0] + (q[1] << g->unk_14)) * 6 + cb))->unk_00 = 1;
        }
        func_8009A21C(q[0], q[1], 0x20);
        n++;
        q += 4;
    }
    if (func_lo16_800199C8((s16)n) != 0)
    {
        n++;
    }
    D_lo16_8001F586 = 1;
    n++;
    for (; n < 4; n++)
    {
        D_800E3CD8[n].unk_00 = 0;
    }
    q += 2;
    n = 0;
    while (*q != 0)
    {
        if (*q == 0x63)
        {
            D_800E3D6C |= 2;
            q += 6;
            break;
        }
        D_800E36C8[n].unk_00 = *q++;
        D_800E36C8[n].unk_01 = *q++;
        D_800E3548_s[n].unk_00 = *q++;
        D_800E3548_s[n].unk_01 = *q++;
        D_800E3548_s[n].unk_03 = *q++;
        D_800E3548_s[n].unk_02 = *q++;
        D_800E36C8[n].unk_08 = func_800A7A38((u8 *)&D_800E3548_s[n]);
        n++;
    }
    for (; n < 0x40; n++)
    {
        D_800E3548_s[n].unk_01 = 0;
        D_800E3548_s[n].unk_00 = 0;
    }
    q += 2;
    n = 0;
    while (*q != 0)
    {
        if (*q == 0x63)
        {
            D_800E3D6C |= 8;
            q += 6;
            break;
        }
        D_800E39C8[n].unk_06 = *q++;
        D_800E39C8[n].unk_07 = *q++;
        D_800E3648_s[n].unk_00 = *q++;
        D_800E3648_s[n].unk_01 = *q++;
        D_800E3648_s[n].unk_03 = *q++;
        D_800E3648_s[n].unk_02 = *q++;
        D_800E39C8[n].unk_08 = (s32)D_800DF258[D_800E3648_s[n].unk_00];
        func_8009A21C(D_800E39C8[n].unk_06, D_800E39C8[n].unk_07, 0x20);
        n++;
    }
    q += 2;
    while (*q != 0)
    {
        D_800E296C |= 0x10000000;
        D_800E39C8[n].unk_06 = *q++;
        D_800E39C8[n].unk_07 = *q++;
        D_800E3648_s[n].unk_00 = *q++;
        D_800E3648_s[n].unk_01 = *q++;
        D_800E3648_s[n].unk_03 = *q++;
        D_800E3648_s[n].unk_02 = *q++;
        n++;
    }
    q += 2;
    for (; n < 0x20; n++)
    {
        D_800E3648_s[n].unk_01 = 0;
        D_800E3648_s[n].unk_00 = 0;
    }
    func_8004068C(q, (u8 *)D_800EA000_s);
    for (i = 0; D_800E3548_s[i].unk_01 != 0; i++)
    {
        D_800E36C8[i].unk_04 = func_800BCA68(D_800E36C8[i].unk_00 << 6, D_800E36C8[i].unk_01 << 6);
        D_800E36C8[i].unk_02 = D_800E36C8[i].unk_04;
    }
}

extern u8 D_80083780[];
extern Unk80083160 D_80083160;
extern u16 D_80082E76;
extern u8 D_8001F62C[];
extern Unk41284 *D_8001F594[];
extern Unk41284 *D_lo16_8001F588[];
extern u8 D_800F0000[];
void func_800A6D98(u32);
void func_800A0E44(void);
void func_800B0544(s16);
void func_80041284(Unk41284 *);
void func_80046E38(s16, u8 *);
void func_800C7D54(s16);
void func_800BC228(s16);
void func_8004D0C8(u32);
s16 func_lo16_80019AF8(void);
void func_lo16_8001E96C(void);
void func_lo16_8001F32C(void);

void func_lo16_80018A70(void)
{
    u8 *r;
    u8 *b;
    u8 *b2;
    u8 *q;
    u8 *tb;
    UnkDungeonMark *base;
    u16 f;
    s32 n;
    s32 t;
    s32 u;
    s32 t2;
    s32 t3;
    s32 *pub;
    s32 k;
    s32 j;
    s32 i;

    r = (u8 *)0x80013710;
    b = (u8 *)&D_80083160;
    f = *(u16 *)(r + 4);
    if ((f & 2) != 0)
    {
        func_800A6D98(*(u32 *)r);
        n = *(s32 *)r + func_800A6D30();
        *(u16 *)(r + 8) = 0;
        *(u16 *)(r + 0xA) = 0;
        *(u16 *)(r + 6) = 0;
        *(s32 *)r = n;
        *(s32 *)D_80081468h = *(s32 *)r;
        D_80081468h[2] = *(u16 *)0x80010234;
        *(u16 *)(r + 4) &= 0xFFFC;
        func_8004D0C8((u32)D_80083780);
        bzero((u8 *)0x80013720, 0x2000);
    }
    else if ((f & 1) != 0)
    {
        *(u16 *)(r + 8) = 0;
        *(u16 *)(r + 0xA) = 0;
        *(s32 *)D_80081468h = *(s32 *)r;
        D_80081468h[2] = *(u16 *)0x80010234;
        func_8004D0C8((u32)D_80083780);
    }
    else
    {
        *(u16 *)(r + 4) = 0;
        t = rand();
        pub = (s32 *)D_80081468h;
        u = rand() << 16;
        *(u16 *)(r + 8) = 0;
        *(u16 *)(r + 6) = 0;
        r[0x11] = 0;
        r[0x10] = 0;
        t2 = t | u;
        t3 = t2 ^ *(u16 *)(b + 4);
        *pub = t3;
        *(s32 *)r = t3;
        func_8004D0C8((u32)D_80083780);
        bzero((u8 *)0x80013720, 0x2000);
    }
    srand(*(s32 *)D_80081468h);
    func_800A6D98(*(u32 *)D_80081468h);
    func_800A0E44();
    D_80082E76 = 0;
    D_800E3D6C = 0;
    func_lo16_8001F32C();
    func_lo16_8001E96C();
    base = D_800E3CD8;
    for (i = 3; i >= 0; i--)
    {
        base[i].unk_00 = 0;
    }
    b2 = (u8 *)0x80010000;
    if (*(u32 *)(b2 + 0x234) >= 0x64)
    {
        *(u32 *)(b2 + 0x234) = 0x63;
    }
    k = func_lo16_80018E80();
    if (k != 0)
    {
        k--;
        func_lo16_80017560();
        tb = D_8001F62C;
        q = &tb[k * 5];
        func_800B0544(q[2]);
        func_80041284(D_lo16_8001F588[q[3]]);
        func_80046E38(q[0], D_800F0000);
        func_lo16_8001744C();
        func_lo16_800177A8();
        if (q[1] != 0)
        {
            func_lo16_80018464(q[1]);
        }
        if (q[4] != 0)
        {
            func_800C7D54(q[4] - 1);
        }
        D_800E296C &= 0xDFFFFFFF;
    }
    else
    {
        if (*(s32 *)(b2 + 0x2090) != 2)
        {
            func_800B0544((u8)(D_lo16_8001F584 % 24) + 3);
            func_80041284(D_8001F594[(u8)(D_lo16_8001F584 % 24)]);
        }
        else
        {
            j = func_800A6D30();
            j = j % 24;
            func_800B0544(j + 3);
            func_80041284(D_8001F594[j]);
        }
        D_800E296C |= 0x20000000;
        func_80046E38(0x29, D_800F0000);
        func_800BC228(2);
        do
        {
            func_lo16_8001744C();
            func_lo16_800177A8();
        } while (func_lo16_80019AF8() != 0 || D_80081468h[3] == 0);
    }
    func_lo16_80016E6C();
    if (D_lo16_8001F586 == 0)
    {
        func_lo16_8001784C();
    }
    func_lo16_80017A9C();
}

void func_lo16_80019648(void);
void func_lo16_80019A74(void);
s32 func_lo16_80019684(s16 arg0, s16 arg1, s16 arg2);
void func_lo16_800194C4(s16 n);
void func_80048088(s16);
s32 func_lo16_80018E80(void);

/* 401 words, 0 differing.  Closed by agent-h283 from a park that stood at
   401 words / ONE differing through three agents and two `-da' dump readings.

   THE ONE WORD was 80018FCC: the target's `bne $a1, $v0' -- the `k == 2' test
   reading k -- against our `bne $v1, $v0', reading q.  `q = k' is a reg-reg
   copy, so cse's `insert' (cse.c:1044) calls `make_regs_eqv' (cse.c:838), q
   wins the canonical slot (its last use is in the `q != 0' arm, past every
   block end, and later than k's), and cse1 rewrites the `k == 2' test onto q.

   THE CURE IS ON THE COPY'S SOURCE -- not on any test, not on statement
   order, and not on cse's block reach:

       q = (s16)k;

   k is `(s16)(u16)D_8008146C', so `(s16)k' is a value no-op; but it is a
   NARROWING cast, so the SET_SRC is an RTL extension and not a REG.  `insert'
   calls `make_regs_eqv' only for a same-mode REG in the destination's class,
   so the two pseudos NEVER share a quantity -- `.cse', `.loop' and `.cse2'
   all still read `(reg/v:SI 84)' at the test.  It costs nothing because
   combine proves the extension redundant (k already carries 17 sign-bit
   copies): `.jump' has insn 136 `(set (reg 125) (ashift (reg 84) 16))' and
   insn 137 `(set (reg 83) (ashiftrt (reg 125) 16))', and `.combine' has insn
   136 as NOTE_INSN_DELETED and insn 137 as the plain `(set (reg 83)
   (reg 84))' movsi.  So ONE source token beats BOTH cse passes at zero words.

   `q = (s32)k' measures 401/1 -- flat -- and that near miss is what closed
   the park's sweep: an identity or widening cast is folded in the front end
   and leaves a plain copy, and only a NARROWING cast becomes an extension
   insn.  Same family as `A u8 destination makes a register copy INVISIBLE to
   cse' in docs/matching-levers.md, from the source side, and it is the form
   to reach for when the destination has to stay s32 (here `s16 q' would
   re-extend at every later read: the park measured that shape at 402w/17).

   The park's three earlier findings all stand and are still load-bearing:
   `s32 k' and NOT `s16 k'; `q = k' ONCE after the `>= 0x28' gate and not one
   per arm (both-arms is 400w/16, and the target's two `addu $v1, $a1, $zero'
   copies fall out of reorg); and BOTH 0x80010000 bases as CONSTANT-address
   `u8 *' locals, NOT the structs.h symbols -- the symbol spelling is 405w/45,
   so splat's `%hi(D_80012090)' here is its inference and not a relocation,
   as func_lo16_8001784C and func_lo16_8001E660 already record. */
s32 func_lo16_80018E80(void)
{
    u8 *b;
    u8 *c;
    s16 *rp;
    s32 q;
    s32 k;
    s32 m;
    s32 ret;
    s32 flag;
    s32 v;
    s32 t;
    s32 i;
    s32 h;

    ret = 0;
    flag = 0;
    b = (u8 *)0x80010000;
    if (*(s32 *)(b + 0x22C) == 1)
    {
        if (D_8008146C < 2)
        {
            *(s32 *)(b + 0x2090) = 1;
            func_lo16_80019648();
        }
        else if (*(s32 *)(b + 0x2090) == 1)
        {
            *(s32 *)(b + 0x2090) = 0;
        }
    }
    t = D_80082E6B;
    if (t < 0x16)
    {
        if (t >= 0x12)
        {
            ret = 0;
            goto done;
        }
    }
    {
        c = (u8 *)0x80010000;
        q = *(s32 *)(c + 0x2090);
        if (q == 0)
        {
            k = (s16)(u16)D_8008146C;
            m = (s16)(k / 5);
            if (k >= 0x28)
            {
                flag = 1;
                D_800E296C |= 0x10000000;
            }
            q = (s16)k;
            if (q == 0x28)
            {
                ret = 1;
                if (func_80033BC0(0xA2) != 0)
                {
                    m = 7;
                }
                else
                {
                    m = -1;
                    func_lo16_80019A74();
                }
                flag = 1;
            }
            else if (q < 2)
            {
                ret = (func_800A6D30() & 3) + 3;
            }
            else if (k == 2 && *(s32 *)(c + 0x22C) != 1)
            {
                ret = 2;
                D_800E296C |= 0x10000000;
            }
            else if (D_8008146C == 0x1F && func_80033BC0(0x1389) == 0)
            {
                D_800E39C8[0].unk_06 = 1;
                D_800E39C8[0].unk_07 = 1;
                D_800E3648_s[0].unk_00 = 0x37;
                D_800E3648_s[0].unk_01 = 0x13;
                D_800E3648_s[0].unk_03 = 0;
                D_800E3648_s[0].unk_02 = 0x63;
                D_800E296C |= 0x10000000;
            }
            if (m >= 0)
            {
                m = func_lo16_80019684(m + 1, 1, 1);
                if (m == 0)
                {
                    D_80080A88 = 0;
                }
                if (D_80080A88 == 0)
                {
                    func_80044698();
                    D_80080A88 = 1;
                    func_80053DA8(0x200);
                    func_800542BC();
                }
                if (m == 0)
                {
                    func_lo16_80019684(0, 1, 0);
                }
            }
            else
            {
                func_lo16_80019684(0, 1, 0);
                func_lo16_80019684(0x29, 1, 1);
                func_80053DA8(0x200);
                func_800542BC();
                func_80048088(0x38);
            }
            if (flag == 0)
            {
                func_lo16_800194C4(D_8008146C);
            }
        }
        else
        {
            flag = 1;
            if (q == 1)
            {
                ret = 9;
                D_800E296C |= 0x10000000;
                func_lo16_80019684(1, 1, 1);
                func_80053DA8(0x200);
                func_800542BC();
                func_lo16_80019684(0, 1, 0);
            }
            else if (q == 2)
            {
                v = func_800A6D30() & 7;
                if (func_lo16_80019684(v + 1, 1, 1) == 0)
                {
                    func_80044698();
                    func_80053DA8(0x200);
                    func_800542BC();
                    func_lo16_80019684(0, 1, 0);
                }
                rp = D_80081468h;
                if (rp[2] == 1)
                {
                    {
                        u8 *bb;
                        u8 *pa;

                        v = func_800A6DA4(3, 0x2D) & 0xFFFF;
                        h = rp[2] + (func_800A6D30() & 1);
                        if (h >= 0x64)
                        {
                            h = 0x63;
                        }
                        i = 0;
                        bb = (u8 *)D_80083460h;
                        for (; i < 4; i++)
                        {
                            pa = &D_800DDC9C[i * 2 + 0x0];
                            *(u8 *)(i * 2 + *(s32 *)(bb + 0x18)) = v;
                            *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 1) = h;
                            D_800DDC9C[i * 2 + 1] = v;
                            *pa = v;
                        }
                    }
                    {
                        u8 *bb;
                        u8 *pa;

                        v = func_800A6DA4(3, 0x2D) & 0xFFFF;
                        h = D_8008146C + (func_800A6D30() & 1);
                        if (h >= 0x64)
                        {
                            h = 0x63;
                        }
                        i = 0;
                        bb = (u8 *)D_80083460h;
                        for (; i < 4; i++)
                        {
                            pa = &D_800DDC9C[i * 2 + 0x8];
                            *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x8) = v;
                            *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x9) = h;
                            D_800DDC9C[i * 2 + 0x9] = v;
                            *pa = v;
                        }
                    }
                }
                else
                {
                    memcpy(D_80083478, D_80083478 + 0x10, 0x10);
                    memcpy(D_800DDC9C, D_800DDC9C + 0x10, 0x10);
                }
                {
                    u8 *bb;
                    u8 *pa;

                    v = func_800A6DA4(3, 0x2D) & 0xFFFF;
                    h = D_8008146C + (func_800A6D30() & 1);
                    i = 0;
                    bb = (u8 *)D_80083460h;
                    for (; i < 4; i++)
                    {
                        pa = &D_800DDC9C[i * 2 + 0x10];
                        *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x10) = v;
                        *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x11) = h;
                        D_800DDC9C[i * 2 + 0x11] = v;
                        *pa = v;
                    }
                }
                {
                    u8 *bb;
                    u8 *pa;

                    v = func_800A6DA4(3, 0x2D) & 0xFFFF;
                    h = D_8008146C + (func_800A6D30() & 1);
                    i = 0;
                    bb = (u8 *)D_80083460h;
                    for (; i < 4; i++)
                    {
                        pa = &D_800DDC9C[i * 2 + 0x18];
                        *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x18) = v;
                        *(u8 *)(i * 2 + *(s32 *)(bb + 0x18) + 0x19) = h;
                        D_800DDC9C[i * 2 + 0x19] = v;
                        *pa = v;
                    }
                }
            }
        }
    }
done:
    *(s32 *)0x80010234 = D_8008146C;
    return ret;
}

/* 97 words, 0 differing.  FIRST COMPILE.  The two 0x20-byte block copies are
   `memcpy' with `u8 *' pointers, which is where the lwl/lwr/swl/swr pairs come
   from -- the alignment comes off the pointer type, as docs/matching-levers.md
   records, and nothing else in the project's vocabulary produces an unaligned
   inline block move.  The two source spellings are deliberately different:
   the first copy names the bare symbol `D_8014A000' and the second goes
   through the `b' local, which is what gives the target TWO `addiu %lo'
   registers off ONE `lui' ($s0 at insn 5 and $a2 at insn 16).  Spelling both
   through `b' or both bare was not measured. */
void func_lo16_800194C4(s16 n)
{
    u8 *b;
    s32 buf[2];

    b = D_8014A000;
    func_8003F6D4(1, (s32)b, buf, n + 0x3F5E);
    func_8003E4FC(6, (u8 *)buf, 0);
    func_8003F320();
    memcpy(D_80083478, D_8014A000, 0x20);
    memcpy(D_800DDC9C, b + 0x20, 0x20);
    D_lo16_8001F584 = b[0x40];
}

/* 15 words, 0 differing.  0x800121E8 arrives as `lui'/`ori', which is the
   constant-address spelling -- it is NOT a declared symbol, so it is written
   as the integer.  D_80012D52 is, and is `s8' (`lb' straight into a `bltz'). */
void func_lo16_80019648(void)
{
    u8 *p;

    if (D_80012D52 >= 0)
    {
        p = (u8 *)(D_80012D52 * 4 + 0x800121E8);
        if (*p == 2)
        {
            *p = 0x39;
        }
    }
}

/* 132 words, 0 differing.  The twin is the RESIDENT func_8004437C in
   csrc/gprel_17B7C.c (100 words) and the delta is additive: a third parameter
   `arg2' gating the tail, `if ((s16) func_lo16_80019894(1) != 0)
   func_8004425C(0xC);' in place of the twin's `func_800542BC()', and the
   saved-slot restore in the `arg2 == 0' arm.
   ONE MEASURED FACT: the `(s16)' cast on the func_lo16_80019894 result.  It is
   the `sll $v0, $v0, 16' before the `beqz'; without it the body is 131 words
   with exactly 1 aligned difference, which is that instruction.  The callee is
   declared `s32' here because that is how it is DEFINED two listings down, so
   the narrowing has to be at the call site.
   THE TWIN'S DOUBLE-ALIAS DEVICE FOR D_80080AF4 IS *NOT* NEEDED HERE and the
   tell is in the listing: this body's first D_80080AF4 address is
   `lui $v1, %hi' / `addiu $s4, $v1, %lo' -- TWO registers, i.e. gcc's own
   (high)/(lo_sum) pair -- where func_8004437C's target has the adjacent
   single-register `la' expansion that forced the 8-byte/16-byte alias pair.
   structs.h's plain incomplete `extern u32 *D_80080AF4[]' is right, and so is
   its `s16 D_80080AFC' with the one `(u16)' cast at the xor. */
s32 func_lo16_80019684(s16 arg0, s16 arg1, s16 arg2)
{
    s16 saved;

    saved = 0;
    if (D_8006E704[arg0] == D_80080AF4[D_80080AFC])
    {
        return 1;
    }
    if ((s16)func_lo16_80019894(1) != 0)
    {
        func_8004425C(0xC);
    }
    if (arg2 == 0)
    {
        saved = D_80080AFC;
    }
    D_80080AFC = (u16)D_80080AFC ^ 1;
    if (D_8006E704[arg0] != D_80080AF4[D_80080AFC])
    {
        if ((s8)D_80080AF3 != arg1)
        {
            func_80044698();
        }
        *D_8006E704[arg0] &= 0xFF800000;
        *D_8006E704[arg0] |=
            (D_80080AFC != 0) ? ((u32)D_801C4640 & 0x7FFFFF) : ((u32)D_801BEE40 & 0x7FFFFF);
        func_8003E4FC(6, (u8 *)D_8006E704[arg0], 0);
        D_80080AF4[D_80080AFC] = D_8006E704[arg0];
        func_8003F320();
    }
    func_8004450C(arg1);
    if (arg2 != 0)
    {
        func_80053DA8(D_80080AFC != 0 ? 0x22 : 0x21);
    }
    else
    {
        D_80080AFC = saved;
    }
    return 0;
}

/* 77 words, 0 differing.  ONE FACT and it is one character: the gate is
   `if (*q == i + 1) return 0;' -- the EQUAL case is the early exit.  Spelled
   `!=' the body is 77 words with 1 aligned difference, the `beq'/`bne' with
   the same operands, which is the whole residue and is exactly the brief's
   "check which arm is the then".
   `n = r->unk_00 - 1' is `s16' and both its uses -- `&D_80080AF0[n]' and
   `2 << n' -- need the sign extension, so cse emits `sra $s3' once and shares
   it; that is why the value survives in a callee-saved register across six
   calls.  func_80067014 and func_8005FE18 are DrawSync and VSync out of
   splat/common_syms.txt.  `func_80053DA8((2 << n) | 0x10)' gets its
   `andi $a0, $a0, 0xFFFF' free from the `u16' parameter in the project's
   existing declaration.  The loop is `while (func_8005405C(r->unk_00) != 1)'
   with the comparison constant hoisted into $s0. */
s32 func_lo16_80019894(s16 i)
{
    Unk8006E61C *r;
    u8 *q;
    s16 n;

    r = &D_8006E61C[i];
    n = r->unk_00 - 1;
    q = &D_80080AF0[n];
    if (*q == i + 1)
    {
        return 0;
    }
    func_80053DA8(0x72);
    func_800542BC();
    *q = i + 1;
    DrawSync(0);
    VSync(0);
    D_80081480 = D_8008148C;
    func_8003E4FC(6, r->unk_08, 0);
    func_8003E4FC(6, r->unk_04, 0);
    func_8003F320();
    func_8003F5E0(D_8008148C);
    func_80053DA8((2 << n) | 0x10);
    func_800542BC();
    while (func_8005405C(r->unk_00) != 1)
    {
    }
    return 1;
}

/* 43 words, 0 differing.  The D_800E3CD8 base is a pointer local assigned
   before the subscript, as in func_lo16_800177D8 -- `&D_800E3CD8[r]' off the
   bare symbol puts the `sll'/`sra' ahead of the `lui'/`addiu' and is 43 words
   / 11 differing.  `(s16)r * 8' is the `sll 16'/`sra 13' pair.  func_80033BC0
   is `void' where it is defined, so it needs the unit-local alias form. */
s32 func_lo16_800199C8(s16 r)
{
    UnkDungeonMark *base;
    UnkDungeonMark *m;

    if (D_80012090 != 0)
    {
        return 0;
    }
    if (D_8008146C != 2)
    {
        return 0;
    }
    if (func_80033BC0(0xA2) == 0)
    {
        return 0;
    }
    if (func_800A6928(0xC, 8) == 0)
    {
        return 0;
    }
    base = D_800E3CD8;
    m = &base[r];
    m->unk_00 = 4;
    m->unk_02 = 8;
    m->unk_04 = 8;
    m->unk_06 = 0;
    func_8009A21C(8, 8, 0x20);
    return 1;
}

/* 4 words, 0 differing. */
void func_lo16_80019A74(void)
{
    D_8008346C = 1;
}

/* 29 words, 0 differing.  The grid descriptor must be a STRUCT pointer, not a
   `u8 *': `*(s16 *)(g + 0x14)' is a non-struct MEM that loop.c's invariant_p
   can disambiguate from the struct store, so the shift read is HOISTED out of
   the inner loop -- 27 words / 26 differing.  Reaching it as `g->unk_14'
   through UnkDngLo16Grid sets MEM_IN_STRUCT_P on both and the read stays in
   the loop.  The cell base is an `s32' so that the final `addu' is
   (index * 6) + base; `&D_800EA000_s[idx]' off a UnkDungeonCell * local puts
   the base first (1 differing) and off the bare symbol loop.c hoists it after
   the `y = 1' init (3 differing). */
void func_lo16_80019A84(s16 v)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *p;
    s32 c;
    s32 x;
    s32 y;

    g = (UnkDngLo16Grid *)D_8008333C;
    c = (s32)D_800EA000_s;
    for (y = 1; y < 0x3F; y++)
    {
        for (x = 1; x < 0x3F; x++)
        {
            p = (UnkDungeonCell *)((x + (y << g->unk_14)) * 6 + c);
            if (p->unk_00 == 0)
            {
                p->unk_02 = v;
            }
        }
    }
}

s16 func_lo16_80019AF8(void)
{
    s8 fl[0x10];
    u8 cnt[0x10][4];
    s16 dd;
    s16 x;
    s16 y;
    UnkDngLo16Grid *g;
    UnkDngRoom2970 *room;
    UnkDngRoom2970 *base;
    UnkDngRoom2970 *rc;
    UnkDngRoom2970 *q;
    u8 *qq;
    u8 *cc;
    u8 *cn;
    s16 *pm;
    UnkDngRoom2970 *rn;
    s16 cx;
    s16 cy;
    s16 d;
    UnkDngRoom2970 *qd;
    s32 lim;
    s32 nr;
    s32 i;
    s32 idx;
    s32 nxt;
    s32 nn;
    s32 mm;
    s16 rx;
    s16 ry;
    s32 rw;
    s16 rh;
    u16 r;
    UnkDngRoom2970 *q2;
    u8(*cb)[4];
    s32 off;
    nr = 0;
    lim = 0x400;
    g = (UnkDngLo16Grid *)D_8008333C;
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        *(s32 *)D_8001F660 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        *(s32 *)D_8001F660 = 3;
    }
    else
    {
        *(s32 *)D_8001F660 = 4;
    }
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        D_8001F664 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        D_8001F664 = 3;
    }
    else
    {
        D_8001F664 = 4;
    }
    for (i = 0x20; i > 0; i--)
    {
        qq = &D_8001F6A8[i * 2];
        qq[1] = 0;
        qq[0] = 0;
    }
    D_8001F668 = 0;
    if ((s16)func_800A6DA4(0, 0x200) < 2)
    {
        nr = 1;
    }
    else
    {
        idx = 0;
        y = D_8001F664 * *(s32 *)D_8001F660 - 1;
        while (y >= 0)
        {
            fl[idx] = (func_800A6D30() & 3) != 0;
            *(s32 *)cnt[idx] = 0;
            y--;
            idx++;
        }
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                {
                    s8 *pc;
                    pc = &fl[idx];
                    if (*pc > 0)
                    {
                        rx = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1)) +
                             x * (0x40 / *(s32 *)D_8001F660);
                        ry = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + y * (0x40 / D_8001F664);
                        rw = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1));
                        rh = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + 5;
                        if (rh < 5)
                        {
                            rh = 5;
                        }
                        if (func_lo16_80017584(rx - 2, ry - 2, rw + 9, rh + 4) == 0)
                        {
                            D_800E2970_s[idx].unk_0A = 1;
                            func_lo16_80017668(rx - 2, ry - 2, rw + 9, rh + 4, (u16)(idx + 1));
                            room = &D_800E2970_s[idx];
                            room->unk_00 = rx + 1;
                            room->unk_02 = ry + 1;
                            room->unk_04 = rw + 3;
                            room->unk_06 = rh - 2;
                            room->unk_08 = func_800A6D30() & 0x60;
                            nr++;
                            *pc = 2;
                            *(s32 *)cnt[idx] += 0x1010101;
                        }
                        else
                        {
                            *pc = 0;
                            cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                            cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                            rc = &D_800E2970_s[idx];
                            rc->unk_00 = cx;
                            rc->unk_02 = cy;
                            D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                        }
                    }
                    else
                    {
                        cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                        cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                        rc = &D_800E2970_s[idx];
                        rc->unk_00 = cx;
                        __asm__("");
                        rc->unk_02 = cy;
                        D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                    }
                }
            }
        }
    }
    func_lo16_80017560();
    D_80081468h[3] = nr;
    if ((s16)nr < 2)
    {
        qd = D_800E2970_s;
        D_80081468h[3] = 1;
        q = qd;
        do
        {
            q->unk_00 = 2;
        } while (0);
        q++;
        q--;
        q->unk_02 = 2;
        pm = &g->unk_16;
        nn = (1 << g->unk_14) - 4;
        mm = (1 << *pm) - 4;
        q->unk_0A = 1;
        q->unk_04 = nn;
        q->unk_06 = mm;
        q->unk_08 = func_800A6D30() & 0x60;
        func_lo16_8001CE44((s16 *)q, 0);
    }
    else
    {
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                if (D_800E2970_s[idx].unk_0A != 0)
                {
                    func_lo16_8001CE44((s16 *)&D_800E2970_s[idx], idx);
                }
            }
        }
        func_lo16_80019A84(0x4000);
        idx = (func_800A6D30() & 0xFFFF) % (D_8001F664 * *(s32 *)D_8001F660);
        d = func_800A6D30() & 6;
        base = D_800E2970_s;
        while (1)
        {
            for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
            {
                if (fl[idx] > 0 && base[idx].unk_0A != 0)
                {
                    break;
                }
                idx = idx + 1;
                idx = idx % (D_8001F664 * *(s32 *)D_8001F660);
            }
            if (i >= D_8001F664 * *(s32 *)D_8001F660)
            {
                break;
            }
            y = idx / *(s32 *)D_8001F660;
            i = 4;
            x = idx % *(s32 *)D_8001F660;
            nxt = idx;
            do
            {
                off = idx * 4;
                cb = cnt;
                cc = (u8 *)cb + off + (d >> 1);
                if (*cc != 0)
                {
                    dd = d;
                    func_lo16_8001A710();
                    nxt = (s16)func_lo16_8001A768(&dd, x, y, fl, cb[0], 1, idx);
                    if (nxt >= 0)
                    {
                        if (func_lo16_8001AC4C(d, dd, idx, nxt, fl) != 0)
                        {
                            return 1;
                        }
                        (*cc)--;
                        cn = &cb[nxt][((dd + 4) & 7) >> 1];
                        *cn = *cn - 1;
                        base[idx].unk_0C = 1;
                        base[nxt].unk_0C = 1;
                        D_8001F6A8[D_8001F668 * 2] = idx;
                        qq = &D_8001F6A8[D_8001F668 * 2];
                        qq[1] = nxt;
                        D_8001F668 = D_8001F668 + 1;
                        break;
                    }
                }
                i--;
                d = (d + 2) & 6;
            } while (i > 0);
            if (i <= 0)
            {
                nr = (idx + 1) % (D_8001F664 * *(s32 *)D_8001F660);
                for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
                {
                    if (base[nr].unk_0C != 0 && fl[nr] > 0)
                    {
                        break;
                    }
                    nr = nr + 1;
                    nr = nr % (D_8001F664 * *(s32 *)D_8001F660);
                }
                nxt = nr;
            }
            else
            {
                d = (dd + 2) & 7;
                fl[idx] = fl[idx] - 1;
                if (fl[idx] <= 0)
                {
                    fl[idx] = -1;
                }
            }
            idx = nxt;
            lim--;
            if (lim < 0)
            {
                for (i = D_8001F664 * *(s32 *)D_8001F660 - 1; i >= 0; i--)
                {
                    q2 = &base[i];
                    if (q2->unk_0C == 0 && q2->unk_0A != 0)
                    {
                        func_lo16_8001DC34((s16 *)q2);
                    }
                }
                break;
            }
        }
        (&D_8001F668)[1] = 0;
        for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
        {
            q = &D_800E2970_s[i];
            if (q->unk_0C == 0 && q->unk_0A != 0)
            {
                (&D_8001F668)[1] = (&D_8001F668)[1] + 1;
            }
        }
    }
    func_lo16_800176EC();
    func_lo16_80017530();
    func_lo16_8001DE2C();
    return 0;
}

/* 22 words, 0 differing.  D_8001F660 is read as a WORD and as a BYTE off ONE
   `lui', so it is ONE declaration reached through a cast and not two
   `extern's: declaring it twice under one assembler name is two symbols and a
   second `lui' -- 25 words / 18 differing.  The D_8001F6A4 clear comes FIRST
   (its `lui' is first in the target); with the count read first the two `lui's
   are exchanged, 22 words / 2 differing.  The `q = &D_8001F6E8[i]' cursor is
   what keeps +0 and +4 as displacements off ONE giv -- `D_8001F6E8[i]' and
   `D_8001F6E8[i + 4]' are two givs and two `addu's. */
void func_lo16_8001A710(void)
{
    u8 *q;
    s32 n;
    s32 i;

    D_8001F6A4[3] = 0;
    D_8001F6A4[2] = 0;
    D_8001F6A4[1] = 0;
    D_8001F6A4[0] = 0;
    n = *(s32 *)D_8001F660;
    D_8001F6A0 = D_8001F660[0];
    for (i = n - 1; i >= 0; i--)
    {
        q = &D_8001F6E8[i];
        q[0] = 0;
        q[4] = 0;
    }
}

s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4, s32 n, s16 k)
{
    u8 lo;
    u16 lx;
    u16 ly;
    u16 ln;
    u16 lk;
    s16 d;
    s32 cnt;
    s32 nx;
    s32 ny;
    s32 c;
    s32 m;
    s32 i;
    s32 j;
    s32 par;
    s32 step;
    s32 dir2;
    s32 q0;
    s32 q1;
    s32 q2;
    s32 q3;
    u8 *f;
    s16 e;
    u16 t;
    u16 tx;
    u16 ty;
    s8 *g;
    s8 *gb;

    lx = x;
    ly = y;
    ln = n;
    lk = k;
    cnt = 0;
    d = p[0];
    d++;
    d--;
    nx = x + (u16)D_8006CCD8[d] * n;
    ny = y + (u16)D_8006CCE8[d] * n;
    if ((s16)nx >= 0 && (s16)nx < *(s32 *)D_8001F660 && (s16)ny >= 0 &&
        (s16)ny < D_8001F664 && ((s8 *)D_8001F6A4)[d >> 1] == 0)
    {
        e = (s16)(nx + (s16)ny * *(s32 *)D_8001F660);
        c = map[e];
        if (c > 0)
        {
            if (func_lo16_8001ABC8(e, (s16)lk) == 0)
            {
                return e;
            }
            cnt++;
        }
        else if (c < 0)
        {
            cnt++;
        }
    }
    else
    {
        cnt++;
    }
    if (cnt != 0)
    {
        f = D_8001F6A4;
        d = p[0];
        __asm__("");
        __asm__("" ::"r"(f), "r"(f), "r"(f), "r"(f));
        f[d >> 1] = 1;
        if ((s16)ln < *(s8 *)&D_8001F6A0)
        {
            D_8001F6A0 = ln;
        }
    }
    lo = D_8001F6A0;
    if ((s16)ln > (s8)lo)
    {
        m = (s8)lo;
    }
    else
    {
        m = (s16)ln;
    }
    for (i = 1; i < (s16)ln; i++)
    {
        if (i >= m)
        {
            cnt++;
        }
        else
        {
            step = 2;
            j = (s16)ln - i;
            par = func_800A6D30() & 1;
            for (; step > 0; step--, par ^= 1)
            {
                dir2 = (p[0] + D_8001F66C[par]) & 6;
                q0 = D_8006CCD8[p[0]] * i;
                q1 = D_8006CCD8[dir2] * j;
                q2 = D_8006CCE8[p[0]] * i;
                q3 = D_8006CCE8[dir2] * j;
                e = lx;
                t = e + q0;
                e = ly;
                tx = t + q1;
                ty = e + q2 + q3;
                if ((s16)tx >= 0 && (s16)tx < *(s32 *)D_8001F660 &&
                    (s16)ty >= 0 && (s16)ty < D_8001F664)
                {
                    gb = (s8 *)D_8001F6E8;
                    g = gb + par * 4;
                    if (g[i] == 0)
                    {
                        e = (s16)(tx + (s16)ty * *(s32 *)D_8001F660);
                        c = map[e];
                        if (c == 0)
                        {
                            continue;
                        }
                        if (c > 0 && func_lo16_8001ABC8(e, (s16)lk) == 0)
                        {
                            goto found;
                        }
                        g[i] = 1;
                    }
                }
                cnt++;
            }
        }
    }
    if (cnt >= 3)
    {
        return -1;
    }
    goto recurse;
found:
    p[0] = dir2;
    return e;
recurse:
    return (s16)func_lo16_8001A768(p, (s16)lx, (s16)ly, map, arg4,
                                   (s16)(ln + 1), (s16)lk);
}

/* 33 words, 0 differing.  `q = &D_8001F6A8[i * 2]' then `q[0]'/`q[1]':
   subscripting the byte array directly (`D_8001F6A8[i * 2]',
   `D_8001F6A8[i * 2 + 1]') makes loop.c build a SECOND giv biased +1 and is 36
   words / 22 differing.  The gate is the four-way
   (a == x || a == y) && (b == x || b == y). */
s32 func_lo16_8001ABC8(s16 x, s16 y)
{
    u8 *q;
    s32 i;

    for (i = D_8001F668 - 1; i >= 0; i--)
    {
        q = &D_8001F6A8[i * 2];
        if ((q[0] == x || q[0] == y) && (q[1] == x || q[1] == y))
        {
            return 1;
        }
    }
    return 0;
}

s16 func_lo16_8001AC4C(s16 d, s16 e, s16 r1, s16 r2, u8 *flags)
{
    UnkDngLo16Walk a;
    UnkDngLo16Walk b;
    UnkDngLo16Walk cc;
    s16 ox1;
    s16 oy1;
    s16 ox2;
    s16 oy2;
    s16 dx;
    s16 dy;
    s32 h0;
    s32 hs;
    s32 h1;
    UnkDngRoom2970 *p2;
    UnkDungeonCell *c1;
    UnkDungeonCell *c2;
    /* `ex', `ey' ABOVE `k': the target's slots run ex 0x68, ey 0x6C, k 0x70,
       p1 0x78.  With `k' declared first the three slots come out in the
       other order and every `p1' reload is four bytes off (6 rows). */
    s32 ex;
    s32 ey;
    s16 k;
    s16 w;
    s32 by;
    /* `bx' IS A NAME OF ITS OWN: the first grid block's base x, $s2 in the
       target.  The neighbour cell and the whole second block are NOT new
       names: they are the walk's own `cx' / `cy' ($s4 / $s3), reused between
       the two loops.  The park's `nx' / `ny' were those two all along, and
       its 2026-12-02d merge of `bx' into `cx' was the wrong direction. */
    s32 bx;
    UnkDngRoom2970 *p1;
    s16 cnt;
    /* `sv' IS THE SAVED DIRECTION AND `d' IS THE RUNNING ONE.  The target
       keeps the parameter's own HImode pseudo in $s7 through both loops and
       spills a LATER-NUMBERED s16 (slot 0x88, above `p1' at 0x78 and `cnt' at
       0x80) that it reloads into $s7 after loop 1 and again before loop 2.
       Declared here, directly below `cnt', because spill slots are handed
       out in pseudo-number order and the slot order is how this was read. */
    s16 sv;
    s32 cx;
    s32 cy;
    s32 tx;
    s32 ty;
    s16 i;
    s32 hb;
    s32 t;
    s32 tx2;
    s32 ty2;
    s32 kt;
    UnkDngLo16Grid *g;
    /* `ax', `ay': the start cell of BOTH loops, 16 bits wide.  Block-local
       sums the target holds in $a0 / $a1 (loop 1) and $a1 / $a2 (loop 2).
       As part of `cx' / `by' they took callee-saved registers and pushed
       `d' onto the stack; as `s32' they add in the other operand order,
       which is what the park's `sx' / `sy' / `sxn' wrappers and its
       store-and-read-back split were repairing. */
    s16 ax;
    s16 ay;
    u16 *pz;
    /* `ha': room 1's floor height.  A temporary in $a2 in the target, not
       the grid `ny'.  `h1' stays `s32', is merged with nothing, and is still
       the object `&h1' names. */
    s32 ha;
    g = (UnkDngLo16Grid *)D_8008333C;
    p1 = &D_800E2970_s[r1];
    p2 = &D_800E2970_s[r2];
    cnt = 0;
    func_lo16_8001CCEC(d, &ox1, &oy1, (s16 *)p1);
    func_lo16_8001CCEC((e + 4) & 6, &ox2, &oy2, (s16 *)p2);
    /* Saved once, below the two calls and above the first branch -- the
       target's `sh $s2, 0x88($sp)' sits in the function's first block. */
    sv = d;
    if (p1->unk_0A != 0)
    {
        func_lo16_800177D8_h(r1, p1->unk_00 + (u16)ox1, p1->unk_02 + (u16)oy1, 0);
    }
    if (p2->unk_0A != 0)
    {
        func_lo16_800177D8_h(r2, p2->unk_00 + (u16)ox2, p2->unk_02 + (u16)oy2, 0);
    }
    func_800A6D60(1);
    ax = p1->unk_00 + (u16)ox1;
    a.unk_00 = ax;
    ay = p1->unk_02 + (u16)oy1;
    a.unk_02 = ay;
    a.unk_06 = d;
    if (p1->unk_0A != 0)
    {
        a.unk_00 = ax + (u16)D_8006CCD8[d];
        a.unk_02 = ay + (u16)D_8006CCE8[d];
    }
    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[d];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[d];
    tx = r2 % *(s32 *)D_8001F660;
    ty = r2 / *(s32 *)D_8001F660;
    while (1)
    {
        if (cx == (s16)tx && cy == (s16)ty)
        {
            if (D_800E2970_s[r2].unk_0A != 0)
            {
                b.unk_00 = p2->unk_00 + (u16)ox2;
                b.unk_02 = p2->unk_02 + (u16)oy2;
            }
            else
            {
                b.unk_00 = p2->unk_00;
                b.unk_02 = p2->unk_02;
            }
            b.unk_00 -= (u16)D_8006CCD8[e];
            b.unk_02 -= (u16)D_8006CCE8[e];
            cnt += func_lo16_8001C06C(&a, &b, 1, &dx, &dy);
            a.unk_00 += (u16)D_8006CCD8[(d + 2) & 7];
            a.unk_02 += (u16)D_8006CCE8[(d + 2) & 7];
            b.unk_00 += (u16)D_8006CCD8[(e + 2) & 7];
            b.unk_02 += (u16)D_8006CCE8[(e + 2) & 7];
            dx -= (u16)D_8006CCD8[d];
            dy -= (u16)D_8006CCE8[d];
            func_lo16_8001C06C(&a, &b, 0, &dx, &dy);
            break;
        }
        i = (s16)(cy * *(s32 *)D_8001F660 + cx);
        flags[i] = 2;
        b.unk_00 = D_800E2970_s[i].unk_00;
        b.unk_02 = D_800E2970_s[i].unk_02;
        cnt += func_lo16_8001C06C(&a, &b, 1, &dx, &dy);
        cc = a;
        cc.unk_00 += (u16)D_8006CCD8[(d + 2) & 7];
        cc.unk_02 += (u16)D_8006CCE8[(d + 2) & 7];
        dx -= (u16)D_8006CCD8[d];
        dy -= (u16)D_8006CCE8[d];
        func_lo16_8001C06C(&cc, &b, 0, &dx, &dy);
        a.unk_00 = b.unk_00;
        a.unk_02 = b.unk_02;
        if (D_8006CCD8[d] != 0)
        {
            if (cx == (s16)tx)
            {
                a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty) >> 9) & 6;
            }
        }
        else if (cy == (s16)ty)
        {
            a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, (s16)tx, cy) >> 9) & 6;
        }
        /* THE STEP READS `a.unk_06' SIGNED AND COMES BEFORE `d = a.unk_06;'.
           Target: `lh $v1, 0x26($sp)' then `lhu $s7, 0x26($sp)' -- two loads.
           MEASURED: with `d = a.unk_06;' first the two collapse into one
           load and a move, 46 rows worse; the cast on the park's
           `u16 unk_06' and an `s16 unk_06' typedef without the cast measure
           the same.  Why the order keeps both loads was not traced. */
        cx += D_8006CCD8[(s16)a.unk_06];
        cy += D_8006CCE8[(s16)a.unk_06];
        d = a.unk_06;
    }
    /* Restore the direction loop 1 walked off with.  Everything from here to
       loop 2 reads `d'; none of it may read `sv' or a copy -- every copy
       device the park carried here (`dd', and three more found on
       2026-12-02h) was standing in for this one statement. */
    d = sv;
    k = (d + 4) & 7;
    bx = p1->unk_00 + ox1;
    by = p1->unk_02 + oy1;
    c1 = (UnkDungeonCell *)(((by << g->unk_14) + bx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((by + D_8006CCE8[k]) << g->unk_14) + bx + D_8006CCD8[k]) * 6 +
                            (s32)D_800EA000_s);
    ex = p2->unk_00 + ox2;
    ey = p2->unk_02 + oy2;
    if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
    {
        c1->unk_00 = (c2->unk_04 >> 1) + d / 2 * 5 + 0x4F;
        c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
        if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c1->unk_02 += 0x60;
        }
    }
    if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
    }
    else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
        c2->unk_02 += 0x60;
    }
    cx = bx + D_8006CCD8[(d + 2) & 7];
    cy = by + D_8006CCE8[(d + 2) & 7];
    c1 = (UnkDungeonCell *)(((cy << g->unk_14) + cx) * 6 + (s32)D_800EA000_s);
    c2 = (UnkDungeonCell *)((((cy + D_8006CCE8[k]) << g->unk_14) + cx + D_8006CCD8[k]) * 6 +
                            (s32)D_800EA000_s);
    if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
    {
        c1->unk_00 = (c2->unk_04 >> 1) + d / 2 * 5 + 0x4F;
        c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
        if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c1->unk_02 += 0x60;
        }
    }
    if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
    }
    else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
    {
        c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
        c2->unk_02 += 0x60;
    }
    if (D_800E2970_s[r2].unk_0A != 0)
    {
        k = e;
        /* The target copies the two spilled sums into $s4 / $s3 here and
           adds the `k' step to them IN PLACE before `c2'. */
        cx = ex;
        cy = ey;
        c1 = (UnkDungeonCell *)(((cy << g->unk_14) + cx) * 6 + (s32)D_800EA000_s);
        cx += D_8006CCD8[k];
        cy += D_8006CCE8[k];
        c2 = (UnkDungeonCell *)(((cy << g->unk_14) + cx) * 6 + (s32)D_800EA000_s);
        w = (e + 4) & 6;
        if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
        {
            c1->unk_00 = (c2->unk_04 >> 1) + w / 2 * 5 + 0x4F;
            c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
            if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
            {
                c1->unk_02 += 0x60;
            }
        }
        if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
        {
            c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
        }
        else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
            c2->unk_02 += 0x60;
        }
        cx = ex + D_8006CCD8[(w - 2) & 7];
        cy = ey + D_8006CCE8[(w - 2) & 7];
        c1 = (UnkDungeonCell *)(((cy << g->unk_14) + cx) * 6 + (s32)D_800EA000_s);
        c2 = (UnkDungeonCell *)((((cy + D_8006CCE8[k]) << g->unk_14) + cx +
                                 D_8006CCD8[k]) *
                                    6 +
                                (s32)D_800EA000_s);
        if (func_lo16_8001CE14(c1->unk_00, 0xF, 0x12) != 0)
        {
            c1->unk_00 = (c2->unk_04 >> 1) + w / 2 * 5 + 0x4F;
            c1->unk_02 = c2->unk_02 - ((c2->unk_04 & 1) << 5);
            if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
            {
                c1->unk_02 += 0x60;
            }
        }
        if (func_lo16_8001CE14(c2->unk_00, 0x13, 0x1C) != 0)
        {
            c2->unk_00 = c2->unk_04 + w / 2 * 10 + 0x27;
        }
        else if (func_lo16_8001CE14(c2->unk_00, 0x63, 0x67) != 0)
        {
            c2->unk_00 = c2->unk_04 + d / 2 * 10 + 0x27;
            c2->unk_02 += 0x60;
        }
    }
    func_800A6D60(0);
    /* The second restore.  `d' already equals `sv' here; the target reloads
       it anyway (`lhu $s7, 0x88($sp)'), which is what an explicit statement
       compiles to and a propagated copy does not. */
    d = sv;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        ha = (s16)D_800EA000_s[((p1->unk_02 + oy1) << g->unk_14) + p1->unk_00 + ox1].unk_02;
    }
    else
    {
        ha = (s16)D_800EA000_s[(p1->unk_02 << g->unk_14) + p1->unk_00].unk_02;
    }
    if (D_800E2970_s[r2].unk_0A != 0)
    {
        hb = (s16)D_800EA000_s[((p2->unk_02 + oy2) << g->unk_14) + p2->unk_00 + ox2].unk_02;
    }
    else
    {
        hb = (s16)D_800EA000_s[(p2->unk_02 << g->unk_14) + p2->unk_00].unk_02;
    }
    if (cnt == 0)
    {
        cnt = 1;
    }
    /* `abs', NOT THE TERNARY.  `t = hb - ha; t = t < 0 ? -t : t;' compiles
       to ONE register (subu $a0 / bgez $a0 / negu $a0) in every spelling
       measured -- `if' form, second result name, fifteen names for the
       difference.  `abs(hb - ha)' leaves the difference in $v0, copies it
       to $a0 in the branch's delay slot and negates $a0: the target's three
       instructions and the last three rows of this function.  MEASURED;
       the mechanism was not traced in a dump. */
    t = abs(hb - ha);
    kt = (t + 31) / 32;
    if (cnt < kt)
    {
        return 1;
    }
    hs = (t << 16) / cnt;
    if (hb < ha)
    {
        hs = -hs;
    }
    h1 = ha << 16;
    h0 = ha << 16;
    /* DEVICE, KEPT, UNEXPLAINED: `p1->unk_00' read through `pz'.  MEASURED:
       without it the two `h' stores above are emitted BELOW these loads and
       fill a load-delay `nop' the target has -- 1287 / 14.  READ, NOT
       TRACED: a load through an unnamed pointer conflicts with the stores
       for the scheduler and a load through `p1' does not.  A second
       `p1 = &D_800E2970_s[r1];' is 1289 / 76. */
    pz = &p1->unk_00;
    ax = *pz + (u16)ox1;
    a.unk_00 = ax;
    ay = p1->unk_02 + (u16)oy1;
    a.unk_02 = ay;
    a.unk_06 = d;
    if (D_800E2970_s[r1].unk_0A != 0)
    {
        a.unk_00 = ax + (u16)D_8006CCD8[d];
        a.unk_02 = ay + (u16)D_8006CCE8[d];
    }
    cx = (s16)(r1 % *(s32 *)D_8001F660) + D_8006CCD8[d];
    cy = (s16)(r1 / *(s32 *)D_8001F660) + D_8006CCE8[d];
    tx2 = r2 % *(s32 *)D_8001F660;
    ty2 = r2 / *(s32 *)D_8001F660;
    while (1)
    {
        if (cx == (s16)tx2 && cy == (s16)ty2)
        {
            if (D_800E2970_s[r2].unk_0A != 0)
            {
                b.unk_00 = p2->unk_00 + (u16)ox2;
                b.unk_02 = p2->unk_02 + (u16)oy2;
            }
            else
            {
                b.unk_00 = p2->unk_00;
                b.unk_02 = p2->unk_02;
            }
            b.unk_00 -= (u16)D_8006CCD8[e];
            b.unk_02 -= (u16)D_8006CCE8[e];
            /* `(s16)' ON ALL FOUR CALLS: the target has `sll $v0, $v0, 16'
               in front of each `bltz', i.e. its prototype returns s16.  The
               unit declares `s32', so the cast spells it here.  VALUE-
               IDENTICAL: the callee returns -1 or its own `s16 n'. */
            if ((s16)func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, &h0, &hs) < 0)
            {
                return 1;
            }
            a.unk_00 += (u16)D_8006CCD8[(d + 2) & 7];
            a.unk_02 += (u16)D_8006CCE8[(d + 2) & 7];
            b.unk_00 += (u16)D_8006CCD8[(e + 2) & 7];
            b.unk_02 += (u16)D_8006CCE8[(e + 2) & 7];
            dx -= (u16)D_8006CCD8[d];
            dy -= (u16)D_8006CCE8[d];
            if ((s16)func_lo16_8001C5E4(&a, &b, 0, &dx, &dy, &h1, &hs) < 0)
            {
                return 1;
            }
            /* DEVICE, KEPT, UNEXPLAINED: an empty `do / while (0)' in front
               of the `break'.  Without it the `return 1' / `return 0' tail
               is laid out the other way round: 1289 / 4.  `return 0;' here
               and a `goto' were measured on the 3-row body: 1283 / 333 and
               1289 / 7. */
            do
            {
            } while (0);
            break;
        }
        i = (s16)(cy * *(s32 *)D_8001F660 + cx);
        flags[i] = 2;
        b.unk_00 = D_800E2970_s[i].unk_00;
        b.unk_02 = D_800E2970_s[i].unk_02;
        if ((s16)func_lo16_8001C5E4(&a, &b, 1, &dx, &dy, &h0, &hs) < 0)
        {
            return 1;
        }
        cc = a;
        cc.unk_00 += (u16)D_8006CCD8[(d + 2) & 7];
        cc.unk_02 += (u16)D_8006CCE8[(d + 2) & 7];
        dx -= (u16)D_8006CCD8[d];
        dy -= (u16)D_8006CCE8[d];
        if ((s16)func_lo16_8001C5E4(&cc, &b, 0, &dx, &dy, &h1, &hs) < 0)
        {
            return 1;
        }
        a.unk_00 = b.unk_00;
        a.unk_02 = b.unk_02;
        if (D_8006CCD8[d] != 0)
        {
            if (cx == (s16)tx2)
            {
                a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, cx, (s16)ty2) >> 9) & 6;
            }
        }
        else if (cy == (s16)ty2)
        {
            a.unk_06 = (func_800A07D0u((s16)cx, (s16)cy, (s16)tx2, cy) >> 9) & 6;
        }
        cx += D_8006CCD8[(s16)a.unk_06];
        cy += D_8006CCE8[(s16)a.unk_06];
        d = a.unk_06;
    }
    return 0;
}

s16 func_800A07D0(s16, s16, s16, s16);
s16 func_lo16_8001C06C(s16 *p, s16 *q, s16 f, s16 *ox, s16 *oy);

s16 func_lo16_8001C06C(s16 *p, s16 *q, s16 f, s16 *ox, s16 *oy)
{
    u8 *b;
    UnkDngLo16Grid *g;
    s16 y;
    s16 x;
    s16 dir;
    s16 tx[1];
    s16 ty[1];
    s16 dir2[1];
    s16 rx;
    s16 ry;
    s16 sx;
    s16 sy;
    s16 n;
    s32 t;
    s32 d;

    n = 0;
    y = (u16)p[1];
    x = p[0];
    dir = (u16)p[3];
    dir2[0] = dir;
    rx = abs(q[0] - x) - 4;
    b = (u8 *)&D_80083160;
    g = (UnkDngLo16Grid *)(b + 0x1DC);
    ty[0] = (u16)q[1];
    tx[0] = (u16)q[0];
    if (rx <= 0)
    {
        rx = 1;
    }
    sx = rx;
    if (sx > 4)
    {
        sx = 4;
    }
    rx = rx - sx;
    if (rx <= 0)
    {
        rx = 1;
    }
    ry = abs(ty[0] - y) - 4;
    if (ry <= 0)
    {
        ry = 1;
    }
    sy = ry;
    if (sy > 4)
    {
        sy = 4;
    }
    ry = ry - sy;
    if (ry <= 0)
    {
        ry = 1;
    }
    if (f != 0)
    {
        t = func_800A6D30() % rx;
        *ox = t;
        sx = x + t * (u16)D_8006CCD8[dir2[0]] + (u16)D_8006CCD8[dir2[0]] * (u16)sx;
        t = func_800A6D30() % ry;
        *oy = t;
        sy = y + t * (u16)D_8006CCE8[dir2[0]] + (u16)D_8006CCE8[dir2[0]] * (u16)sy;
    }
    else
    {
        sx = x + (u16)*ox * (u16)D_8006CCD8[dir2[0]] + (u16)D_8006CCD8[dir2[0]] * (u16)sx;
        sy = y + (u16)*oy * (u16)D_8006CCE8[dir2[0]] + (u16)D_8006CCE8[dir2[0]] * (u16)sy;
    }
    do
    {
        D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
        D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
        if (x != sx || y != sy)
        {
            n++;
            x += (u16)D_8006CCD8[dir];
            y += (u16)D_8006CCE8[dir];
        }
        else
        {
            break;
        }
    } while (1);
    if (sx != tx[0] || sy != ty[0])
    {
        if (D_8006CCD8[dir2[0]] != 0)
        {
            sy = ty[0];
        }
        else
        {
            sx = tx[0];
        }
        d = func_800A07D0(x, y, sx, sy);
        do
        {
            D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
            D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
            if (x != sx || y != sy)
            {
                n++;
                x += (u16)D_8006CCD8[(d >> 9) & 6];
                y += (u16)D_8006CCE8[(d >> 9) & 6];
            }
            else
            {
                break;
            }
        } while (1);
    }
    if (sx != tx[0] || sy != ty[0])
    {
        d = func_800A07D0(x, y, tx[0], ty[0]);
        do
        {
            D_800EA000_s[(y << g->unk_14) + x].unk_00 = 0x68;
            D_800EA000_s[(y << g->unk_14) + x].unk_04 = 1;
            if (x != tx[0] || y != ty[0])
            {
                n++;
                x += (u16)D_8006CCD8[(d >> 9) & 6];
                y += (u16)D_8006CCE8[(d >> 9) & 6];
            }
            else
            {
                break;
            }
        } while (1);
    }
    dir2[0] = dir;
    return n;
}

s32 func_lo16_8001C5E4(s16 *p0, s16 *p1, s16 flag, s16 *ox, s16 *oy, s32 *acc, s32 *delta);

s32 func_lo16_8001C5E4(s16 *p0, s16 *p1, s16 flag, s16 *ox, s16 *oy, s32 *acc, s32 *delta)
{
    u8 *b;
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    UnkDungeonCell *c2;
    UnkDungeonCell *c3;
    s32 ang;
    s32 ang2;
    s32 ang3;
    s16 ex;
    s16 ey;
    s32 d;
    s16 d2;
    s16 n;
    s16 nx;
    s16 ny;
    s16 tx;
    s16 ty;
    s16 x;
    s16 y;
    s32 r;
    u32 a;

    b = (u8 *)&D_80083160;
    g = (UnkDngLo16Grid *)(b + 0x1DC);
    n = 0;
    y = (u16)p0[1];
    x = p0[0];
    d = (u16)p0[3];
    d2 = d;
    ex = (u16)p1[0];
    ey = (u16)p1[1];
    nx = abs(p1[0] - p0[0]) - 4;
    if (nx <= 0)
    {
        nx = 1;
    }
    tx = nx;
    if (tx >= 5)
    {
        tx = 4;
    }
    nx -= tx;
    if (nx <= 0)
    {
        nx = 1;
    }
    ny = abs(ey - y) - 4;
    if (ny <= 0)
    {
        ny = 1;
    }
    ty = ny;
    if (ty >= 5)
    {
        ty = 4;
    }
    ny -= ty;
    if (ny <= 0)
    {
        ny = 1;
    }
    if (flag != 0)
    {
        r = func_800A6D30() % nx;
        *ox = r;
        tx = x + r * *(u16 *)((s16)d * 2 + (s32)D_8006CCD8) + *(u16 *)((s16)d * 2 + (s32)D_8006CCD8) * (u16)tx;
        r = func_800A6D30() % ny;
        *oy = r;
        ty = y + r * *(u16 *)((s16)d * 2 + (s32)D_8006CCE8) + *(u16 *)((s16)d * 2 + (s32)D_8006CCE8) * (u16)ty;
    }
    else
    {
        tx = x + (u16)*ox * *(u16 *)((s16)d * 2 + (s32)D_8006CCD8) + *(u16 *)((s16)d * 2 + (s32)D_8006CCD8) * (u16)tx;
        ty = y + (u16)*oy * *(u16 *)((s16)d * 2 + (s32)D_8006CCE8) + *(u16 *)((s16)d * 2 + (s32)D_8006CCE8) * (u16)ty;
    }
    for (;;)
    {
        ang = ((u16 *)acc)[1] & 0xFFE0;
        c = (UnkDungeonCell *)(((y << g->unk_14) + x) * 6 + (s32)D_800EA000_s);
        if (*(s16 *)&c->unk_02 != 0x4000 && abs(*(s16 *)&c->unk_02 - (s16)ang) >= 0x21)
        {
            return -1;
        }
        *(s16 *)&c->unk_02 = ang;
        if (x == tx && y == ty)
        {
            break;
        }
        *acc += *delta;
        n++;
        x += *(u16 *)((s16)d * 2 + (s32)D_8006CCD8);
        y += *(u16 *)((s16)d * 2 + (s32)D_8006CCE8);
    }
    if (tx != ex || ty != ey)
    {
        if (*(s16 *)(d2 * 2 + (s32)D_8006CCD8) != 0)
        {
            ty = ey;
        }
        else
        {
            tx = ex;
        }
        a = func_800A07D0_u(x, y, tx, ty);
        for (;;)
        {
            ang2 = ((u16 *)acc)[1] & 0xFFE0;
            c2 = (UnkDungeonCell *)(((y << g->unk_14) + x) * 6 + (s32)D_800EA000_s);
            if (*(s16 *)&c2->unk_02 != 0x4000 && abs(*(s16 *)&c2->unk_02 - (s16)ang2) >= 0x21)
            {
                return -1;
            }
            *(s16 *)&c2->unk_02 = ang2;
            if (x == tx && y == ty)
            {
                break;
            }
            *acc += *delta;
            n++;
            x += *(u16 *)(((a >> 10) & 3) * 4 + (s32)D_8006CCD8);
            y += *(u16 *)(((a >> 10) & 3) * 4 + (s32)D_8006CCE8);
        }
    }
    if (tx != ex || ty != ey)
    {
        a = func_800A07D0_u(x, y, ex, ey);
        for (;;)
        {
            ang3 = ((u16 *)acc)[1] & 0xFFE0;
            c3 = (UnkDungeonCell *)(((y << g->unk_14) + x) * 6 + (s32)D_800EA000_s);
            if (*(s16 *)&c3->unk_02 != 0x4000 && abs(*(s16 *)&c3->unk_02 - (s16)ang3) >= 0x21)
            {
                return -1;
            }
            *(s16 *)&c3->unk_02 = ang3;
            if (x == ex && y == ey)
            {
                break;
            }
            *acc += *delta;
            n++;
            x += *(u16 *)(((a >> 10) & 3) * 4 + (s32)D_8006CCD8);
            y += *(u16 *)(((a >> 10) & 3) * 4 + (s32)D_8006CCE8);
        }
    }
    return n;
}

s16 func_lo16_8001CBD4(s16 x, s16 y, s16 d);

s16 func_lo16_8001CBD4(s16 x, s16 y, s16 d)
{

    s32 sh;
    s32 i;
    s16 *dx;
    s16 *dy;
    s16 nx;
    s16 ny;
    s32 k;

    sh = D_80083350;
    i = d;
    dx = D_8006CCD8;
    nx = x + (u16)dx[i];
    dy = D_8006CCE8;
    ny = y + (u16)dy[i];
    if (D_800EA000_s[(ny << sh) + nx].unk_04 != 0)
    {
        for (k = 2; k < 7; k += 4)
        {
            nx = x + (u16)dx[(d + k) & 6];
            ny = y + (u16)dy[(d + k) & 6];
            if (D_800EA000_s[(ny << D_80083350) + nx].unk_04 == 0)
            {
                return (d + k) & 6;
            }
        }
    }
    return d;
}

/* 74 words, 0 differing.  FIRST COMPILE.  A compare-chain `switch' on the
   direction with cases 0, 2, 4 and `default' -- three real labels plus a
   default, so it stays under gcc 2.7.2's case_values_threshold and emits the
   balanced tree the listing shows rather than a jump table (which this unit
   could not have held).  The arms are written ASCENDING, which is their
   source order: the four arm blocks' addresses are strictly increasing, and
   case 0's two-insn block is jump2 cross-joining its tail onto case 4's,
   which is why case 0 ends in `j .Llo16_8001CDA0'.
   `func_800A6D30() % ((u16)p[2] - 2) + 1' is a SIGNED `div' because both
   operands promote to `int'; the `andi $v0, $v0, 0xFFFF' is the u16 return
   value being widened, which comes free from `u16 func_800A6D30()'.
   p[2] and p[3] are read `(u16)' because the listing uses `lhu'. */
void func_lo16_8001CCEC(s16 d, s16 *ox, s16 *oy, s16 *p)
{
    if (p[5] == 0)
    {
        *ox = 0;
        *oy = 0;
        return;
    }
    switch (d)
    {
    case 0:
        *ox = (u16)p[2];
        *oy = func_800A6D30() % ((u16)p[3] - 2) + 1;
        break;
    case 2:
        *ox = func_800A6D30() % ((u16)p[2] - 2) + 1;
        *oy = (u16)p[3];
        break;
    case 4:
        *ox = -1;
        *oy = func_800A6D30() % ((u16)p[3] - 2) + 1;
        break;
    default:
        *ox = func_800A6D30() % ((u16)p[2] - 2) + 1;
        *oy = -1;
        break;
    }
}

/* 12 words, 0 differing.  `b <= a' and not `a >= b': the sll/sra pair is
   emitted for the comparison's op0 FIRST, so the spelling decides whether $a1
   or $a0 is extended first -- `a >= b && c >= a' is 12 words / 2 differing,
   the two `sll's exchanged.  One `&&' expression and not an early `return 0',
   which is what puts the zero in the `bnez' delay slot and shares the `jr'. */
s32 func_lo16_8001CE14(s16 a, s16 b, s16 c)
{
    return b <= a && c >= a;
}

/* 31 words, 0 differing.  First compile.  Measured and FREE, so neither is the
   reason it lands: `while (func_lo16_80017BEC(x) == 0)' as a do/while tail
   rather than a head test, and the `s16 *' parameter spelled `p[0]..p[3]'
   rather than a struct.  func_lo16_80017BEC returns `s16', which is the
   `sll 16' with no `sra' before the `beqz'. */
void func_lo16_8001CE44(s16 *p, s16 x)
{
    do
    {
        func_lo16_8001D5D8(p, x);
        func_lo16_8001D4AC(p, x);
    } while (func_lo16_80017BEC(x) == 0);

    func_lo16_80017480(p[0], p[1], p[2], p[3], 0xF);
}

/* 62 words, 0 differing.  ONE MEASURED FACT: the store order inside the gated
   block is unk_00, unk_02, unk_04, and the EMITTED order is the reverse of the
   source order for the last two.  Written unk_00, unk_04, unk_02 -- the order
   the listing appears to show -- it is 62 words / 6 aligned differences, and
   those six rows are the unk_02 load and the unk_04 reload exchanged between
   the two scheduler slots either side of the unk_00 store.  sched1 transposes
   the two independent loads, so this is an order to PRICE and not to read.
   The two `lhu 0x4($v1)' reads are both real: the unk_00 store between them
   is a struct ref, so true_dependence does not excuse the in-struct reload and
   it survives.
   The bounds are `(u16)p[0] + (u16)p[2]' and `(u16)p[1] + (u16)p[3]' computed
   before the loops -- they cannot be inline, because the inner loop stores to
   cells and loop.c will not hoist a MEM out of a loop with unknown stores,
   and the target holds both sums in registers across both loops.  The inner
   loop's init, by contrast, RE-READS `(u16)p[0]' every outer iteration, which
   is what `for (j = (u16)p[0]; ...)' gives.  `(i & 1) == t && (j & 1) == t'
   with t = `func_800A6D30() & 1'; the i-parity is loop-invariant and hoisted
   into the preheader by itself. */
void func_lo16_8001CEC0(s16 *p, s16 b)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    s32 t;
    s32 xe;
    s32 ye;
    s32 i;
    s32 j;

    g = (UnkDngLo16Grid *)D_8008333C;
    t = func_800A6D30() & 1;
    xe = (u16)p[0] + (u16)p[2];
    ye = (u16)p[1] + (u16)p[3];
    for (i = (u16)p[1]; i < ye; i++)
    {
        for (j = (u16)p[0]; j < xe; j++)
        {
            if ((j & 1) == t && (i & 1) == t)
            {
                c = &D_800EA000_s[(i << g->unk_14) + j];
                c->unk_00 = (c->unk_04 >> 1) + 0x63;
                c->unk_02 -= 0x60;
                c->unk_04 |= 0x8000;
            }
        }
    }
}

void func_lo16_8001CFB8(s16 *p, s16 b)
{
    s32 i;
    s16 n;
    s32 r;
    s32 r2;

    if ((D_800E296C & 0x10000000) != 0)
    {
        return;
    }
    n = (((u16)p[3] * (u16)p[2]) >> 2) + (func_800A6D30() & 7);
    if (n >= 0x1D)
    {
        n = 0x1C;
    }
    i = 0;
    do
    {
        if (D_800E3648_s[i].unk_01 == 0)
        {
            r = func_800A6DA4(0, (u16)((u16)p[2] - 1)) & 0xFFFF;
            r2 = func_800A6DA4(0, (u16)((u16)p[3] - 1)) & 0xFFFF;
            D_800E39C8[i].unk_06 = p[0] + r;
            D_800E39C8[i].unk_07 = p[1] + r2;
            D_800E3648_s[i].unk_00 = 0x13;
            D_800E3648_s[i].unk_01 = 0x15;
            D_800E3648_s[i].unk_03 = 0xC0;
            D_800E3648_s[i].unk_02 = n;
            D_800E39C8[i].unk_08 = 0;
            return;
        }
        i++;
    } while (i < 0x20);
}

/* 141 words, 0 differing.  FIRST COMPILE, off the landed func_lo16_8001D328
   in this unit -- the same `k' clamp, the same two func_800A6DA4 draws and
   the same func_8009A350 probe, with a kind/flag publish instead of the
   func_lo16_8001E660 call.  Every spelling here is therefore a CHOICE and
   not a measurement; what follows is what the listing dictated.
   `p' is `s16 *' but the two record stores read it as BYTES
   (`*(u8 *)p' and `*((u8 *)p + 2)', the target's `lbu 0x0' and `lbu 0x2'),
   while the func_8009A350 arguments read the same two offsets as HALFWORDS
   -- so the same address is read both ways and both are real.
   D_800E39C8 and D_800E3648 are STRUCT ARRAYS subscripted on the loop
   counter, which is what loop.c reduces into the target's -0x18 and -0x4
   cursors; csrc/ovl_dungeon_decls.h records why a `u8 *' walk loses the
   base.  The 0x3000 test's index is `func_800A6D30() % 19 + 1' held in an
   `s16' -- the 0xAF286BCB magic with the extra add is the unsigned divide
   by 19, and the `s16' is what gives the `sll 16'/`sra 16' before the *12
   while the `unk_00' store uses the raw value. */
void func_lo16_8001D0F4(s16 *p, s16 b)
{
    u16 buf[4];
    s16 k;
    s16 j;
    s32 i;
    s32 f;
    s32 r;
    s32 r2;

    f = func_800A6D30() & 0xFF;
    k = ((u16)p[3] * (u16)p[2] >> 3) + (func_800A6D30() & 7);
    if (k >= 0x1D)
    {
        k = 0x1C;
    }
    for (i = k; i >= 0; i--)
    {
        r = func_800A6DA4(0, (u16)((u16)p[2] - 1)) & 0xFFFF;
        r2 = func_800A6DA4(0, (u16)((u16)p[3] - 1)) & 0xFFFF;
        func_8009A350((u16)p[0] + r - 1, (u16)p[1] + r2, 0, buf);
        if ((buf[0] & 0x8820) == 0)
        {
            D_800E39C8[i].unk_06 = *(u8 *)p + r;
            D_800E39C8[i].unk_07 = *((u8 *)p + 2) + r2;
            if (f == 0)
            {
                D_800E3648_s[i].unk_00 = 7;
            }
            else
            {
                j = func_800A6D30() % 19 + 1;
                if ((*(u16 *)((u8 *)D_80073414[0x15].unk_0C + j * 12) & 0x3000) == 0x3000)
                {
                    continue;
                }
                D_800E3648_s[i].unk_00 = j;
            }
            D_800E3648_s[i].unk_01 = 0x15;
            D_800E3648_s[i].unk_03 = 0x80;
            D_800E3648_s[i].unk_02 = 0;
            func_8009A21C(D_800E39C8[i].unk_06, D_800E39C8[i].unk_07, 0x20);
        }
    }
}

/* 97 words, 0 differing.  TWO FACTS, and the second one is the general lesson
   of this batch:
   - both func_800A6DA4 calls come BEFORE both stores.  With the first store
     between them the first random value never has to survive the second call,
     the body saves one fewer callee-saved register and it is 94 words / 43
     aligned differences (six saves against the target's seven).
   - `s32 r = func_800A6DA4(...) & 0xFFFF' and NOT `u16 r = (u16)func_...'.
     The `u16' spelling lets combine delete the mask -- the value's only use is
     an `addu' feeding an `sb', so eight bits are provably enough -- and the
     candidate comes out `move $s0, $v0' where the target has
     `andi $s0, $v0, 0xFFFF': 96 words / 7.  The explicit `&' on an `s32' local
     keeps it.  This is worth remembering outside this body; it is the one
     change that separated a 96-word near miss from the landing.
   `k' is `s16' and `i' is `s32': the clamp compares `(s16)' values (the
   `sll'/`sra' pair is duplicated into both arms of the 0x3D test and merged at
   `.Llo16_8001D394'), while the loop's `bgez $s2' and `addiu $s2, -0x1' carry
   no extension at all, which only an `s32' counter gives.
   Every record reference is a plain subscript on `i'; loop.c reduces the three
   of them into the target's three cursors (-4, -4, -0xC), including deriving
   `&D_800E3548_s[i]' from `&D_800E3548_s[i].unk_01' with `addiu $a0, $v0,
   -0x1' rather than a second `addiu %lo'. */
void func_lo16_8001D328(s16 *p, s16 b)
{
    u16 buf[4];
    s16 k;
    s32 i;
    s32 r;
    s32 r2;

    k = (((u16)p[3] * (u16)p[2]) >> 6) + (func_800A6D30() & 7) + 4;
    if (k >= 0x3D)
    {
        k = 0x3C;
    }
    for (i = k; i >= 0; i--)
    {
        r = func_800A6DA4(0, (u16)((u16)p[2] - 1)) & 0xFFFF;
        r2 = func_800A6DA4(0, (u16)((u16)p[3] - 1)) & 0xFFFF;
        D_800E36C8[i].unk_00 = p[0] + r;
        D_800E36C8[i].unk_01 = p[1] + r2;
        if (func_8009A350(D_800E36C8[i].unk_00 - 1, D_800E36C8[i].unk_01, 0, buf) == 0 ||
            (buf[0] & 0xFF20) == 0)
        {
            func_8009A21C(D_800E36C8[i].unk_00, D_800E36C8[i].unk_01, 0x800);
            func_lo16_8001E660(&D_800E3548_s[i].unk_01, &D_800E3548_s[i].unk_00, 0, 1);
        }
    }
}

void func_lo16_8001D4AC(s16 *p, s16 x)
{
    p[5] = 1;
    switch (func_800A6D30() & 0xFF)
    {
    case 0:
        p[5] = 2;
        break;
    case 1:
        if (D_8001F670 == 0)
        {
            p[5] = 3;
            D_8001F670 = 1;
            func_lo16_8001CFB8(p, x);
        }
        break;
    case 2:
        if (D_8001F670 == 0)
        {
            D_8001F670 = 1;
            p[5] = 2;
            func_lo16_8001D328(p, x);
        }
        break;
    case 4:
        if (D_8001F670 == 0)
        {
            D_8001F670 = 1;
            p[5] = 4;
            func_lo16_8001D0F4(p, x);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
        func_lo16_8001CEC0(p, x);
        break;
    }
}

void func_lo16_8001D9CC(s16 x0, s16 y0, s16 x1, s16 y1, s32 v);
void func_lo16_8001DD08(s16 *p, s16 b);
void func_lo16_8001DD48(s16 *p, s16 b);

/* 253/253 words, 0 differing.  FOUR DEVICES, each needed and each measured --
   none of them is tidy and deleting any one costs words or rows.

   `g' AS A LOCAL is what leaves the target's DEAD `lui $v0, 0x8008' at word 1.
   loop runs before cse2, so a local gives the loop body a pseudo to read and
   cse2 then rematerialises the address INSIDE each loop, leaving the entry
   block's `lui' with its `addiu' deleted.  Written inline, the address is
   hoisted to each preheader instead and that word does not exist.
   `(s32)D_800EA000_s' must stay INLINE, because the target hoists that one.

   `ww'/`hh' MUST NOT BE LOCALS.  Spelled `(s16)w' / `(s16)h' at every use
   they are loop invariants whose hoisted copy IS the preheader's
   `sw $s0,0x58($sp)'.  As `s32' locals each is one spilled global allocno, so
   reload stores at the set and must reload to form `ww + hh', and the `sw' of
   `hh' eats the `bgez' delay slot -- two words.

   `q' GIVES `n' ONE SET, so its single spill store lands in the guard's delay
   slot.  On a body where `n' still held a register this device measured a
   FALSE +1, emitting a real `move $fp,$a1'; it only pays once `n' spills.

   `xs++; xs--;' GOES AFTER `m = bw;' AND NOWHERE ELSE.  There it is +3
   loop-depth-weighted references to `xs' (flow.c:442 starts depth = 1, so a
   reference there counts 3), which lifts `xs' past `n' in `allocno_compare'
   and is what finally spills `n'.  THE SAME PAIR ONE STATEMENT EARLIER IS
   COMPLETELY INERT, because cse runs before flow and folds `(xs+1)-1' into a
   deleted no-op copy -- `.lreg' still reads `xs' at 5 refs.  Position is the
   whole lever, and a cancelled pair is NOT universally a free reference.

   THE PAINT LOOP REUSES `y'/`xs' RATHER THAN FRESH `i'/`j', and that is worth
   93 rows.  The target's paint cursors are $s5/$s4, the same registers that
   later hold `y'/`xs'; separate cursors took $t0/$a1, pushed every $t
   assignment up one, and made reload pick $t7 for its spill register where
   the target uses $t5.

   `bw, t, kind' DECLARATION ORDER sets the halfword spill slots
   (0x40/0x48/0x50) -- spill-slot order is declaration order, through
   alter_reg and expand_decl.  All six permutations measured 2/6/6/6/8/8 rows.

   `bh++; bh--;' AFTER `kind' moves the `bh' truncation copy past the call so
   dbr fills the delay slot with `addiu $s1,$s1,-0x4' as the target does.

   WRONG SPELLINGS, with their cost: `ww'/`hh' as locals 250/188; no `q'
   253/154; the pair before `bw' inert; separate `i'/`j' 253/101;
   `t,kind,bw' order 253/8; no `bh' pair 253/2.

   TWO THINGS A SWEEP PROPOSED THAT MUST NOT BE TAKEN.  devsweep's `if (bh)'
   around `n >>= 2;' wins 6 rows and `bh' is assigned only INSIDE the n loop,
   so the condition reads an uninitialised local -- the win IS the UB, and ten
   definitely-assigned conditions in the same place measure 181-184 where the
   body was 174.  widthsweep's `u16 n' / `u16 xs' reaches 253/156 and is a
   SEMANTIC change: the target's `bgez'/`addiu 3' bias proves the compiler
   thinks the quotient can be negative, and truncating a negative quotient to
   `u16' turns a zero-trip loop into a ~65535-trip one.  */
void func_lo16_8001D5D8(s16 *p, s16 b)
{
    UnkDungeonCell *c;
    UnkDngLo16Grid *g;
    u16 v;
    s16 z;
    u16 x0;
    u16 y0;
    s16 xe;
    s16 ye;
    u16 w;
    u16 h;
    s32 n;
    s32 q;
    s16 bw;
    s16 t;
    s16 kind;
    s16 bh;
    s16 xs;
    s16 x;
    s16 y;
    s16 m;

    g = (UnkDngLo16Grid *)D_8008333C;
    v = p[4];
    z = v - 0x80;
    y0 = p[1];
    x0 = p[0];
    w = p[2];
    h = p[3];
    xe = x0 + w;
    ye = y0 + h;
    for (y = y0; y < ye; y++)
    {
        for (xs = x0; xs < xe; xs++)
        {
            c = (UnkDungeonCell *)(((y << g->unk_14) + xs) * 6 +
                                   (s32)D_800EA000_s);
            c->unk_00 = 0x19;
            c->unk_02 = z;
            c->unk_04 = 6;
        }
    }
    if (w)
    {
        t = func_800A6D30() & 1;
    }
    else
    {
        t = func_800A6D30() & 1;
    }
    q = ((s16)w + (s16)h) / 4;
    if (D_8008146E < 5)
    {
        q >>= 2;
    }
    n = q;
    while (n > 0)
    {
        xs = x0 + func_800A6D30() % (s16)w;
        y = y0 + func_800A6D30() % (s16)h;
        do
        {
            bw = ((s16)w - (xs - (s16)x0)) / 2 + (func_800A6D30() & 7) - 4;
        } while (0);
        bh = ((s16)h - (y - (s16)y0)) / 2 + (func_800A6D30() & 7) - 4;
        kind = (func_800A6D30() & 7) != 0;
        bh++;
        bh--;
        while (bh > 0)
        {
            if (y < ye)
            {
                x = xs;
                m = bw;
                xs++;
                xs--;
                while (m > 0)
                {
                    if (x < xe)
                    {
                        c = (UnkDungeonCell *)(((y << g->unk_14) +
                                                x) *
                                                   6 +
                                               (s32)D_800EA000_s);
                        if (t != 0)
                        {
                            if (kind != 0)
                            {
                                func_lo16_8001DD08((s16 *)c, v - 0x40);
                            }
                            else
                            {
                                func_lo16_8001DD48((s16 *)c, v - 0xC0);
                            }
                        }
                        else
                        {
                            if (kind != 0)
                            {
                                func_lo16_8001DD48((s16 *)c, v - 0xC0);
                            }
                            else
                            {
                                func_lo16_8001DD08((s16 *)c, v - 0x40);
                            }
                        }
                    }
                    m--;
                    x++;
                }
            }
            bh--;
            y++;
        }
        n--;
    }
    func_lo16_8001D9CC((s16)x0, (s16)y0, xe, ye, (s16)v);
}

/* 154 words, 0 differing.  The room-border stamp: four corner cells, then
   the top/bottom edge run, then the left/right edge run.  THREE MEASURED
   FACTS, and the first is the brief's "two locals that must be ONE":
   - ONE cell pointer local is shared between the four corner stores AND the
     top/left cursor of both loops.  With a second local for the loops it is
     154 words / 52 ALIGNED DIFFERENCES -- every row a pure register rename,
     no instruction moved -- because the target packs both into $t7.  That
     residue shape is exactly what the brief says to look for: a clean
     whole-body rotation with nothing moved is a pseudo-count fault, not an
     allocno_compare one.
   - BOTH loops are `while' loops with the counter INCREMENT AS THE FIRST
     STATEMENT of the body, not `for (x = x0; x < x1; x++)'.  As a `for'
     increment the body is 148 words / 97 differing: gcc puts the `addiu'
     after the six stores and loses the target's `sll 16'/`sra 16' pair on
     the loop test.  The counters are `s16', which is what that pair is.
     Same rule as func_lo16_8001744C and func_lo16_8001DC34 in this unit.
   - THE EDGE CURSORS ARE POINTER LOCALS, not subscripts on the counter.
     Written as `D_800EA000_s[((y0 - 1) << g->unk_14) + x]' the address is
     recomputed in full every iteration and the body is 203 words / 228.
     loop.c only reduces the +0x6 and `6 << g->unk_14' strides out of an
     explicit cursor here.
   `&D_800EA000_s[...] - 1' folds the -6 into the symbol
   (`addiu $t4, %lo(D_800E9FFA)') and D_800EA000 itself comes out as
   `$t4 + 6' by cse -- the func_lo16_8001DC34 rule.  `g' is a STRUCT pointer
   so the `g->unk_14' read stays inside the second loop, which is what the
   `sllv $v1, $a2, $v1' stride recomputation is. */
void func_lo16_8001D9CC(s16 x0, s16 y0, s16 x1, s16 y1, s32 v)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    UnkDungeonCell *cb;
    s16 w;
    s16 x;
    s16 y;

    g = (UnkDngLo16Grid *)D_8008333C;
    w = v + 0x40;
    c = &D_800EA000_s[((y0 - 1) << g->unk_14) + x0] - 1;
    c->unk_00 = 0xE;
    c->unk_02 = w;
    c->unk_04 = 9;
    c = &D_800EA000_s[((y0 - 1) << g->unk_14) + x1];
    c->unk_00 = 0xB;
    c->unk_02 = w;
    c->unk_04 = 9;
    c = &D_800EA000_s[(y1 << g->unk_14) + x0] - 1;
    c->unk_00 = 0xD;
    c->unk_02 = w;
    c->unk_04 = 9;
    c = &D_800EA000_s[(y1 << g->unk_14) + x1];
    c->unk_00 = 0xC;
    c->unk_02 = w;
    c->unk_04 = 9;
    c = &D_800EA000_s[((y0 - 1) << g->unk_14) + x0];
    cb = &D_800EA000_s[(y1 << g->unk_14) + x0];
    x = x0;
    while (x < x1)
    {
        x++;
        c->unk_00 = 0x12;
        cb->unk_00 = 0x10;
        cb->unk_02 = w;
        c->unk_02 = w;
        cb->unk_04 = 9;
        c->unk_04 = 9;
        c++;
        cb++;
    }
    c = &D_800EA000_s[(y0 << g->unk_14) + x0] - 1;
    cb = &D_800EA000_s[(y0 << g->unk_14) + x1];
    y = y0;
    while (y < y1)
    {
        y++;
        c->unk_00 = 0x11;
        cb->unk_00 = 0xF;
        cb->unk_02 = w;
        c->unk_02 = w;
        cb->unk_04 = 9;
        c->unk_04 = 9;
        c += 1 << g->unk_14;
        cb += 1 << g->unk_14;
    }
}

/* 53 words, 0 differing.  FIRST COMPILE, off func_lo16_8001744C's loop shape
   plus this unit's documented grid-pointer rule, so the spellings below are
   assertions and not prices.
   The row base is `&D_800EA000_s[(i << g->unk_14) + (u16)p[0]] - 1': the `- 1'
   folds into the symbol and gives the target's hoisted
   `addiu %lo(D_800E9FFA)' -- D_800EA000 less one cell -- which an `s32' cell
   base could not, because the -6 cannot fold into a register.
   The inner counter's DECREMENT is the first statement of the body, as in
   func_lo16_8001744C, and the three cell stores are 00, 02, 04 (that unit's
   other clearer is 00, 04, 02).  `e = i + (u16)p[3] + 2' reads the raw
   `(u16)p[1] - 1' value a second time rather than reading `i', which is why
   there is no sign extension between the two `addiu's.  g is a STRUCT pointer:
   the shift read stays inside the loop. */
void func_lo16_8001DC34(s16 *p)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    s16 i;
    s16 e;
    s16 j;

    g = (UnkDngLo16Grid *)D_8008333C;
    p[5] = 0;
    i = (u16)p[1] - 1;
    e = i + (u16)p[3] + 2;
    for (; i < e; i++)
    {
        c = &D_800EA000_s[(i << g->unk_14) + (u16)p[0]] - 1;
        j = (u16)p[2] + 2;
        while (j > 0)
        {
            j--;
            c->unk_00 = 0;
            c->unk_02 = 0;
            c->unk_04 = 0;
            c++;
        }
    }
}

/* 16 words, 0 differing.  func_lo16_8001DD48 with the three fields bumped the
   other way.  The gate is UNSIGNED: `(u16)p[2] < 9' gives `lhu'/`sltiu', and
   without the cast it is `slti' -- 16 words / 2 differing.  Statement order
   00, 02, 04 as in func_lo16_8001DD48. */
void func_lo16_8001DD08(s16 *p, s16 b)
{
    if ((u16)p[2] < 9)
    {
        p[0]++;
        p[1] += 0x20;
        p[2]++;
    }
}

/* 15 words, 0 differing.  Statement order 00, 02, 04 -- the order the listing
   STORES in (00, 04, 02) is the scheduler's, and writing that order is 15
   words / 6 differing.  The parameter is `s16 *' rather than a struct: the
   second, unused parameter is in the prototype because func_lo16_8001D5D8
   passes one, and it costs nothing. */
void func_lo16_8001DD48(s16 *p, s16 b)
{
    if (p[2] > 0)
    {
        p[0]--;
        p[1] -= 0x20;
        p[2]--;
    }
}

/* 42 words, 0 differing.  Two facts:
   - the first cell goes through the same `p' the loop uses.  Reading it as
     `D_800EA000_s[...].unk_02' without the pointer local is one pseudo too
     many and costs a `move $t0, $a0' copy of the x cursor, with every later
     register displaced -- 42 words / 31 differing;
   - the subscript is `(y << D_80083350) + x', shift first; `x + (y << ...)' is
     2 differing, the two `addu's with their operands exchanged.
   The `(s16)' on the compared field is real: `p->unk_02 < best' on a `u16'
   field is unsigned and 40 words / 30 differing.  D_80083350 is 0x8008333C's
   +0x14 under its own symbol, which is why the shift read is `lui %hi'/`lh
   %lo' here and `g->unk_14' off a register in the three grid walkers. */
s16 func_lo16_8001DD84(s32 x, s32 y, s32 n, s16 dx, s16 dy)
{
    UnkDungeonCell *p;
    s16 best;

    p = &D_800EA000_s[(y << D_80083350) + x];
    best = p->unk_02;
    x += dx;
    y += dy;
    for (n--; n > 0; n--)
    {
        p = &D_800EA000_s[(y << D_80083350) + x];
        if ((s16)p->unk_02 < best)
        {
            best = p->unk_02;
        }
        x += dx;
        y += dy;
    }
    return best;
}

/* 183 words, 0 differing.  The post-generation tile pass: for every live
   room, walk its rectangle and dispatch each cell's tile id through nine
   range tests.  THREE MEASURED FACTS:
   - `g = (UnkDngLo16Grid *)D_8008333C' AT FUNCTION SCOPE, even though the
     target re-materialises the `lui'/`addiu %lo' pair INSIDE the inner loop
     (the `lui' is in the back branch's delay slot).  That is reload
     rematerialising a constant-valued pseudo under pressure, not a
     per-iteration source expression: assigned inside the inner loop, or the
     cast inlined at the use site, combine folds `%lo + 0x14' into the `lh's
     displacement and the body is 182 words / 10 with the `addiu' gone.
     Assigning it in the MIDDLE loop also measures 0, so the two are NOT
     distinguishable -- call the function-scope form the one that reads as
     source.  This is the brief's "a constant inside a hoisted address is
     unreachable by any cast; only a VAR_DECL keeps the addiu", with the
     extra condition that the VAR_DECL must outlive the loop.
   - THE PARITY TEST IS A NESTED `if/else if', NOT `(y & 1) == (x & 1)'.
     The equality form is `andi'/`andi'/`bne' -- three words -- against the
     target's six, and the body is 177 / 18.  Written as
     `if ((y & 1) != 0) { if ((x & 1) != 0) ... } else if ((x & 1) == 0) ...'
     the `andi $v0, $s1, 0x1' is computed ONCE in the outer test's delay slot
     and shared by both arms, and jump2 cross-joins the two `+= 0xA' blocks
     with no goto in the source.
   - the nine range tests are an `if / else if' CHAIN on
     func_lo16_8001CE14 (this unit's landed `b <= a && c >= a'), and the
     fifth argument to func_lo16_8001E108 is 0x20 for the first five arms
     and 0x100 for the last four -- the target holds both constants in
     $s4 and $s5 across the whole function.
   PROTOTYPE CHANGE: func_lo16_8001E108 was landed in this unit as
   `void func_lo16_8001E108(void)' and is called here with FIVE arguments.
   Its definition is empty, so the five parameters cost nothing -- it
   re-verifies at 2 words / 0 differing -- but the arity change is real and
   has to ride along with this body. */
void func_lo16_8001DE2C(void)
{
    UnkDngLo16Grid *g;
    UnkDungeonCell *c;
    s32 r;
    s32 x;
    s32 y;
    s32 xe;
    s32 ye;

    g = (UnkDngLo16Grid *)D_8008333C;
    for (r = 0; r < 0x24; r++)
    {
        if (D_800E2970_s[r].unk_0A != 0)
        {
            y = D_800E2970_s[r].unk_02;
            xe = D_800E2970_s[r].unk_00 + D_800E2970_s[r].unk_04;
            ye = y + D_800E2970_s[r].unk_06;
            for (; y < ye; y++)
            {
                for (x = D_800E2970_s[r].unk_00; x < xe; x++)
                {
                    c = &D_800EA000_s[(y << g->unk_14) + x];
                    if (func_lo16_8001CE14(c->unk_00, 0x13, 0x1C) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x13, 0x20);
                        if ((y & 1) != 0)
                        {
                            if ((x & 1) != 0)
                            {
                                c->unk_00 += 0xA;
                            }
                        }
                        else if ((x & 1) == 0)
                        {
                            c->unk_00 += 0xA;
                        }
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x27, 0x30) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x27, 0x20);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x31, 0x3A) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x31, 0x20);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x3B, 0x44) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x3B, 0x20);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x45, 0x4E) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x45, 0x20);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x6B, 0x6F) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x6B, 0x100);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x70, 0x74) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x70, 0x100);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x75, 0x79) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x75, 0x100);
                    }
                    else if (func_lo16_8001CE14(c->unk_00, 0x7A, 0x7E) != 0)
                    {
                        func_lo16_8001E108(x, y, c, 0x7A, 0x100);
                    }
                }
            }
        }
    }
}

void func_lo16_8001E108(s32 x, s32 y, UnkDungeonCell *c, s32 base, s32 k)
{
}

/* 31 words, 0 differing.  First compile, off the landed func_800CDE40 in
   csrc/ovl_dungeon_800CABA8.c -- the same two-table walk with the i == n slot
   skipped and an early `return 1'.  The gate's operand order is load-bearing:
   `n != i' is 0 and `i != n' is 1 differing (`beq $a0, $a3' with the operands
   exchanged). */
s32 func_lo16_8001E110(s32 n, s16 x, s16 y)
{
    s32 i;

    for (i = 0; i < 0x40; i++)
    {
        if (n != i && D_800E3548_s[i].unk_01 != 0 && D_800E36C8[i].unk_00 == x &&
            D_800E36C8[i].unk_01 == y)
        {
            return 1;
        }
    }
    return 0;
}

/* 309 words, 0 differing.  SIX MEASURED FACTS; the last one is a named
   compiler mechanism that is worth carrying out of this body.
   - THE TWO STACK BYTE PAIRS ARE FOUR SEPARATE `u8' SCALARS, NOT `u8 x[4]'.
     As one 4-byte array the body is 309 words / 3 ALIGNED DIFFERENCES: the
     `sh $v0, 0x4($s0)' of `D_800E36C8[i].unk_04 = func_800BCA68(...)' stays
     where the source puts it instead of sinking into func_8009A21C's delay
     slot.  The cause is gcc 2.7.2's `true_dependence' varying-struct /
     fixed-scalar clause, which is GUARDED BY `GET_MODE (mem) != QImode':
     the HImode unk_04 store loses its memory dependence on the
     fixed-address stack loads only when those loads are not
     MEM_IN_STRUCT_P, which only separate scalars give, while the QImode
     `unk_07 = 0' store keeps its dependence either way.  That is exactly
     the target's order -- `sb $zero, 0x7($s0)' pinned in front of the two
     `lbu's, the `sh' sunk past them into the jal.  Rejected for those same
     three rows: `unk_07 = 0' written first, 4 rows; the call result through
     a temp with the `sh' after the `sb', 3 rows; and
     `*(u16 *)((u8 *)&D_800E36C8[i] + 4) =', 316 words / 53, because the
     cast destroys the loop-reduced cursor.  Two `u8 x[2]' arrays instead of
     one are also wrong for a different reason: assign_stack_local gives a
     BLKmode local BIGGEST_ALIGNMENT, so they land EIGHT BYTES APART and the
     frame comes out -0x48 instead of -0x40.
   - THE 0x8001xxxx BLOCKS ARE TWO `u8 *' POINTER LOCALS AND THE LOOP'S ONE
     IS ASSIGNED INSIDE THE LOOP.  Every `0x8001xxxx' here is a plain
     CONSTANT -- proved with `--raw': the only raw differences in this body
     are unresolved relocation fields and the `j' displacements, and the
     `lui $s0, 0x8001' / `lui $s3, 0x8001' words match exactly, so splat's
     `%lo(D_80013624)' and `%lo(D_8001209E)' renderings are FICTION.  Spelt
     as bare `*(u16 *)0x8001209E' the body is 316 words / 63: LEGITIMIZE_-
     ADDRESS does NOT split a CONST_INT address into high + displacement, it
     forces the whole constant into a register, so each site costs a
     `lui'/`ori' pair with a zero displacement.  The loop's local is
     assigned as the first statement of the loop BODY so that loop.c hoists
     it to the END of the preheader, after the `for' init; assigned before
     the `for' its `lui' comes out AHEAD of the target's `addu $s2, $zero,
     $zero'.
   - `s16 f5, f4' FOR THE TWO FLAGS, NOT `s32'.  The target reads each one
     through `addu $v0, $s5, $zero' / `beqz $v0'; an `s32' branches on the
     callee-saved register directly and the two `move's go missing.  The
     brief's "a missing move can be a narrow declaration", priced here:
     s32 = 7 rows, u16 = 5, u8 = 5, s16 = 3, s8 = 3.  s16 chosen over s8
     only because the flag is set from a `> 0x100' test on an `s16'.
   - THE 0x33 BIAS NEEDS A TEMP.  `d = (func_800A6D30() & 3) + 0x33;'
     followed by `*(u16 *)(b + 0x3626) += d;'.  As one expression, fold
     reassociates `x + ((r & 3) + 0x33)' into `(x + 0x33) + (r & 3)' and
     both `addiu's land on the loaded value instead of on the random one:
     6 rows.
   - `k = 1' MUST FALL AFTER THE func_800A6D30 CALL, so the call's result
     goes through its own local: `r = func_800A6D30() & 0xF; k = 1;
     if (r == 0) { k = 2; }'.  Written `k = 1; if ((func_800A6D30() & 0xF)
     == 0) { k = 2; }' the pseudo is live across the call, takes a NINTH
     callee-saved register, the frame grows to -0x48 and the body is
     310 words / 105 rows.
   - the main loop's two-arm gate is `if (D_800E3548_s[i].unk_01 == 0)
     { spawn } else { reuse }', the slot-free arm first; this and the two
     pointer locals and `D_8001F6F0 = 0' ahead of the two copies were
     measured TOGETHER as 312 words / 132 rows down to 310 / 105, so none of
     the three is priced on its own.
   Settled and uncontested: `D_800E3548_w[n] = 0x603' is ONE `sw' through
   the existing `s32' alias; `D_80081468h[3] / 2' needs no cast and gives
   the target's `lhu'/`sll 16'/`sra 16'/`srl 31'/`addu'/`sra 1' by itself;
   `D_80073414[0x12].unk_0C' and `[0x13]' are the 0x174 and 0x188 loads off
   the loop-hoisted `&D_80073414' (stride 0x14 out of structs.h); the tail
   from `unk_04 =' to `unk_08 = func_800A7A38(...)' is the same four
   statements in the same order as docs/dng-parks/func_lo16_8001EC54.c;
   and both `while (... < 0)' spins and the `|| func_lo16_8001E110(...)'
   one come out as the target's bottom-test loops with no entry jump. */
void func_lo16_8001E18C(void)
{
    u8 px;
    u8 py;
    u8 kind;
    u8 val;
    u8 *b;
    u8 *b2;
    s32 i;
    s32 n;
    s32 lim;
    s16 f5;
    s16 f4;
    s32 k;
    s32 r;
    s32 d;

    if ((D_800E3D6C & 2) != 0)
    {
        for (i = 0; i < 0x40; i++)
        {
            if (D_800E3548_s[i].unk_00 != 0)
            {
                func_8009A21C(D_800E36C8[i].unk_00, D_800E36C8[i].unk_01, 0x800);
            }
        }
        return;
    }
    b = (u8 *)0x80010000;
    D_8001F6F0 = 0;
    *(u16 *)(b + 0x3626) = *(u16 *)(b + 0x3624);
    *(u16 *)(b + 0x209E) = *(u16 *)(b + 0x209C);
    d = (func_800A6D30() & 3) + 0x33;
    *(u16 *)(b + 0x3626) += d;
    d = (func_800A6D30() & 3) + 0x33;
    *(u16 *)(b + 0x209E) += d;
    if (D_80081468h[3] == 1)
    {
        f5 = 0;
        lim = (func_800A6D30() & 7) + 8;
    }
    else
    {
        f5 = 0;
        lim = D_80081468h[3] / 2 + (func_800A6D30() & 3);
    }
    if ((func_800A6D30() & 3) == 0)
    {
        f5 = *(s16 *)0x8001209E > 0x100;
    }
    f4 = 0;
    if ((func_800A6D30() & 3) == 0)
    {
        f4 = *(s16 *)0x80013626 > 0x100;
    }
    if (*(s32 *)0x80012090 == 0 && func_800A6928(6, 3) < 2 && (func_800A6D30() & 3) == 0)
    {
        n = (s16)func_800A71F4();
        if (n >= 0)
        {
            while ((s16)func_800A4E2C(&px, &py) < 0 ||
                   func_lo16_8001E110(n, px, py) != 0)
            {
            }
            D_800E3548_w[n] = 0x603;
            D_800E36C8[n].unk_00 = px;
            D_800E36C8[n].unk_01 = py;
            func_8009A21C(D_800E36C8[n].unk_00, D_800E36C8[n].unk_01, 0x800);
        }
    }
    for (i = 0; i < 0x40; i++)
    {
        b2 = (u8 *)0x80010000;
        if (D_800E3548_s[i].unk_01 == 0)
        {
            if (i >= lim)
            {
                break;
            }
            if ((s16)func_lo16_8001E660(&kind, &val, 0, 0) == 0)
            {
                if (kind == 0)
                {
                    continue;
                }
                if (f5 != 0)
                {
                    r = func_800A6D30() & 0xF;
                    k = 1;
                    if (r == 0)
                    {
                        k = 2;
                    }
                    f5 = 0;
                    val = k;
                    kind = 2;
                    *(u16 *)(b2 + 0x209E) &= 0xF;
                }
                else if (f4 != 0)
                {
                    kind = 0x12;
                    val = D_800DDC9C[func_800A6D30() & 0x1F];
                    if ((*(u16 *)(D_80073414[0x12].unk_0C + val * 0x14) & 0x10) != 0 &&
                        (*(u16 *)(D_80073414[0x13].unk_0C + val * 0x14) & 0x80) != 0 &&
                        val >= 2)
                    {
                        val = val + 1;
                    }
                    f4 = 0;
                    *(u16 *)(b2 + 0x3626) &= 0x3F;
                }
            }
            D_800E3548_s[i].unk_01 = kind;
            D_800E3548_s[i].unk_00 = val;
            func_lo16_8001E824((u8 *)&D_800E3548_s[i]);
            while ((s16)func_800A4E2C(&px, &py) < 0)
            {
            }
            if (func_lo16_8001E110(i, px, py) != 0)
            {
                D_800E3548_s[i].unk_01 = 0;
                continue;
            }
            D_800E36C8[i].unk_00 = px;
            D_800E36C8[i].unk_01 = py;
        }
        else
        {
            px = D_800E36C8[i].unk_00;
            py = D_800E36C8[i].unk_01;
            func_lo16_8001E824((u8 *)&D_800E3548_s[i]);
        }
        D_800E36C8[i].unk_04 = func_800BCA68((px << 6) | 0x20, (py << 6) | 0x20);
        D_800E36C8[i].unk_07 = 0;
        func_8009A21C(px, py, 0x800);
        D_800E36C8[i].unk_08 = func_800A7A38((u8 *)&D_800E3548_s[i]);
    }
    for (; i < 0x40; i++)
    {
        D_800E3548_s[i].unk_01 = 0;
        D_800E3548_s[i].unk_00 = 0;
    }
    func_lo16_8001EC54();
}

/* 113 words, 0 differing.  TWO MEASURED FACTS.
   - D_80012090 IS THE CONSTANT ADDRESS `*(s32 *)0x80012090', not the
     structs.h symbol.  As the symbol the body is 112 words / 3 aligned
     differences: the `lui %hi' moves up into the `bnez $a3' delay slot that
     the target leaves as a `nop'.  This is the same verdict
     csrc/ovl_dungeon_800A4B88.c's func_800A9230 records ("D_80012090 IS THE
     CONSTANT ADDRESS, as it is everywhere else in this unit"), reproduced
     here on a relink.  THIS BODY THEREFORE ADDRESSES A CONSTANT BASE and
     the masked verifier cannot see the displacement -- `--raw' is the check.
   - `s32 k', NOT `s16'.  `s16 k = D_8008146C' makes gcc keep TWO pseudos
     for it -- an `lh' for the four compares and an `lhu' for the `a[0] = k'
     byte store -- and the body is 114 words / 16 differing.  The target
     loads once with `lh' and stores that register.  The brief's "narrow
     signed call result cuts both ways" rule, here on a global read: narrow
     and wide uses together want the WIDE local.
   The four-way test on D_8008146C is an if/else-if CHAIN, not a `switch':
   the target's compares are strictly linear (0xC, 0xF, 0x1C, 0x14 in that
   order, each `bne' falling to the next), where four case nodes would have
   given expand_end_case's BALANCED tree.  `a[0] = k' in the 0xC arm reuses
   the compared value, which is the target's `sb $v1, 0x0($s0)'.
   `func_800A697C' needs no cast: csrc/ovl_dungeon_800A4B88.c declares it
   `s16 func_800A697C(u8, u8)' and the `sll 16'/`bnez' is that return type.
   The shared `b[0] = X; D_8001F6F0 = 1; return 1;' tail is cross-joined by
   jump2 between the 0xC and 0x14 arms with no goto in the source. */
s32 func_lo16_8001E660(u8 *a, u8 *b, s32 c, s32 d)
{
    s32 k;

    if (D_8001F6F0 == 0 && d == 0 && *(s32 *)0x80012090 == 0)
    {
        k = D_8008146C;
        if (k == 0xC)
        {
            if (D_800E3D7C[0xFB] == 0)
            {
                a[0] = k;
                b[0] = 4;
                D_8001F6F0 = 1;
                return 1;
            }
        }
        else if (k == 0xF)
        {
            if (func_80033BC0(0x145E) != 0 && func_80033BC0(0x1460) == 0 &&
                func_800A697C(0xD, 1) == 0)
            {
                a[0] = 0xD;
                b[0] = 1;
                D_8001F6F0 = 1;
                return 1;
            }
        }
        else if (k == 0x1C)
        {
            if (func_80033BC0(0xFC3) != 0 && func_80033BC0(0xFAD) == 0 &&
                func_800A697C(1, 8) == 0)
            {
                a[0] = 1;
                b[0] = 8;
                D_8001F6F0 = 1;
                return 1;
            }
        }
        else if (k == 0x14)
        {
            if (func_80033BC0(0xAC) != 0 && func_80033BC0(0x12C6) == 0 &&
                func_800A697C(0xD, 6) == 0)
            {
                a[0] = 0xD;
                b[0] = 6;
                D_8001F6F0 = 1;
                return 1;
            }
        }
    }
    func_lo16_8001EAA4(a, b);
    return 0;
}
