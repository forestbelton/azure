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

INCLUDE_ASM("asm/nonmatchings/ovl_dng_lo16", func_lo16_80019AF8);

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
