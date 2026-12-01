/* ovl_dng_lo16b -- the SECOND translation unit of the 0x80016000 segment.
 *
 * WHY THIS UNIT EXISTS, AND IT IS NOT A STYLE CHOICE. The segment owns TWO
 * compiler-emitted jump tables, at 0x80016000 (13 words, func_lo16_8001D4AC's)
 * and 0x80016034 (18 words, func_lo16_8001E824's), and they are ADJACENT in the
 * ROM. cc1psx gives every jump table `.align 3' (final.c:1518,
 * BIGGEST_ALIGNMENT 64) and for the PSY-Q 4.1 units that is CORRECT -- verified
 * in the shipped image, see docs/owning-data.md SS9.3. Nothing can make two
 * 8-aligned objects 0x34 apart relative to a common base, so the two tables
 * cannot both come from one unit's `.rodata': the second lands at offset 0x38,
 * four bytes late, and the container comes out 0x80 against the ROM's 0x7C.
 * Measured on a compile carrying both bodies.
 *
 * Each table must therefore be at offset 0 of ITS OWN `.rodata' window, where
 * the `.align 3' emits no padding. splat's output sections carry SUBALIGN(4),
 * so ld places the second window at 0x80016034 without re-aligning it -- which
 * is the fact that makes this work at all, and it was PROVED by a build before
 * this carve was attempted: func_lo16_8001E824 landed with its table at that
 * 4-mod-8 address and all four containers were byte-identical.
 *
 * The split point is func_lo16_8001E824 itself (vram 0x8001E824, rom 0x2ab824),
 * the earliest boundary that puts one table owner in each unit. Both halves stay
 * SUBSEGMENTS of the one `ovl_dng_lo16' segment, so `symbol_name_format:
 * lo16_$VRAM' and `exclusive_ram_id: dng_low' are shared and no function is
 * renamed.
 *
 * The declaration preamble below is a copy of ovl_dng_lo16.c's. It contains
 * declarations only -- checked, no definitions -- so duplicating it creates no
 * duplicate symbol.
 */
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

/* carried from ovl_dng_lo16.c: declarations that lived beside a
   function body rather than in the top block */
extern void *D_800DF258[];

void func_lo16_8001E824(u8 *p)
{
    s32 f;
    s32 g;
    s32 h;
    s32 t;
    u32 r;

    h = 0;
    g = f = 0;
    switch (p[1])
    {
    case 1:
        break;
    case 4:
        g = 1;
        if (p[0] != 0x11)
        {
            g = (func_800A6D30() & 7) | 4;
        }
        f = -0x80;
        break;
    case 15:
        if (p[0] == 9)
        {
            f |= 0x40;
        }
    case 17:
        if ((func_800A6D30() & 3) == 0)
        {
            t = (func_800A6D30() & 3) - 1;
            if (t < 0)
            {
                f |= 0x40;
            }
            g = t;
        }
    case 16:
        h = f | -0x80;
        f = h;
        if ((func_800A6D30() & 7) == 0)
        {
            g = -1;
            f = h | 0x40;
        }
        break;
    case 18:
        r = func_800A6D30();
        g = r % 0x28 + 0x3C;
        break;
    }
    p[2] = g;
    p[3] = f;
    /* Dead store, deleted by flow, emits nothing: it is a reference to `h'
       after the last reference to `f', which stops cse making `f' the
       canonical register of the f/h quantity.  Without it this body is
       79 words / 23 aligned differences.  See the header. */
    t = h;
}

/* 10 words, 0 differing.  Here the ascending subscript IS right: with one
   `sw' and a 4-byte stride loop.c reverses the loop and reduces the subscript,
   which is exactly the target's `addiu $v0, $v0, -0x4' walk down from
   D_800E3548 + 0xFC.  Same body as func_lo16_8001F32C with 0x40 for 0x20. */
void func_lo16_8001E96C(void)
{
    s32 i;

    for (i = 0; i < 0x40; i++)
    {
        D_800E3548_w[i] = 0;
    }
}

void func_lo16_8001E994(void);

/* `q = &D_80073414[i * 2 - i]' IS LOAD-BEARING AND MUST NOT BE SIMPLIFIED TO
   `&D_80073414[i]'.  Writing the index plainly costs SEVEN WORDS and 33
   aligned rows (61/68); the identity is what lands the function at 0.  Three
   passes have to disagree about it, and they do:

     * `fold' does NOT collapse `i * 2 - i', so cse1 hashes this base under a
       different value number from the first read's `D_80073414[i]' and keeps
       BOTH the `lw 0xC' and the `lhu'.  Any spelling cse1 can equate folds
       the second read away -- that is why every gate shape (two `continue's,
       one `&&'/`||', `goto'/label, do-while(0)) measured 61/26:
       `cse_end_of_basic_block's skip-blocks arm puts the gated block in the
       SAME extended basic block as the first read, so no gate cuts it.
     * `simplify_giv_expr' DOES collapse it: MINUS becomes `a + b*(-1)', a
       bare REG becomes `MULT reg 1', and the MULT+MULT arm distributes over
       the common biv, giving `i*1'.  So `q' is a giv of `i' with the same
       mult_val/add_val as the count's and the first read's DEST_ADDR givs,
       and `combine_givs' merges all three into the one reduced register the
       target has ($a3).  It must stay in `i's biv class to do that:
       `record_giv' takes `bl = reg_biv_class[REGNO (src_reg)]' and
       `combine_givs' runs per class, so a giv of a SECOND biv can never
       combine with these -- it gets its own reduced register, its own
       preheader init and its own increment, which is the +1/+2 words the
       `for (i = 1, m = 1; ...)' family measures (70/21, 69/17, 70/25).
     * THE ONE-WORD COPY IS A CONSEQUENCE OF THE HOIST.  `q = ...' is
       inner-loop invariant and loops are processed innermost-first, so
       scan_loop moves the insn to the inner preheader.  `record_giv's first
       replaceable test is `regno_first_uid[REGNO (dest_reg)] ==
       INSN_UID (insn)', whose comment in loop.c reads "Previous line always
       fails if INSN was moved by loop opt" -- so replaceable = 0 and the
       reduction's last arm runs `emit_insn_after (gen_move_insn (v->dest_reg,
       v->new_reg), v->insn)', putting the target's `addu $t2, $a3, $zero'
       there.  That is loop.c:4199 and it is the whole residue.

   The arithmetic never reaches the output: the move overwrites `q' at once,
   so the computation is dead and flow deletes it -- a two-operation device
   costing zero words.  `i * 2 - i == i' for i in 1..0x12 with no overflow, so
   it is semantics-preserving and not the uninitialised-read class.

   Three other things here are load-bearing.  `*(s32 *)0x80012090' is a
   CONSTANT ADDRESS, not the structs.h symbol: `loop.c:814' refuses to hoist
   an invariant when `(maybe_never || call_passed) && may_trap_p (src)', and
   `rtx_addr_can_trap_p' returns 0 for a SYMBOL_REF but 1 for a CONST_INT, so
   the symbol spelling is hoisted out of this arm and the constant is not
   (61/46 against 68/0).  The `(s16)' cast on the AND before the divide is
   worth +4 words -- without it `((x & 0x3000) / 0x1000)' on an `int' is a
   single `srl', where the target has the `bgez'/`addiu 0xFFF'/`sra 12' bias
   sequence.  And the gate must be two `continue' statements, not one
   `&&'/`||' expression.  */
void func_lo16_8001E994(void)
{
    Unk80073414 *q;
    s32 i;
    s32 j;
    s32 acc;
    s32 k;
    s32 a;
    u16 v;

    acc = 0;
    for (i = 1; i < 0x13; i++)
    {
        for (j = 1; j < D_80073414[i].unk_02; j++)
        {
            v = *(u16 *)(D_80073414[i].unk_0C + j * 0x14);
            if ((v & 0x10) != 0)
            {
                continue;
            }
            if ((v & 0x40) != 0)
            {
                if ((*(s32 *)0x80012090) != 2)
                {
                    continue;
                }
            }
            q = &D_80073414[i * 2 - i];
            k = (((s16)(*(u16 *)(q->unk_0C + j * 0x14) & 0x3000)) / 0x1000) & 3;
            if (k == 0)
            {
                a = 0x80;
            }
            else if (k == 1)
            {
                a = 0x55;
            }
            else if (k == 2)
            {
                a = 0x20;
            }
            else
            {
                a = 1;
            }
            acc += a;
        }
        D_8001F6F8[i] = acc;
    }
    D_8001F6F8[i] = acc;
}

s32 func_lo16_8001EAA4(u8 *a, u8 *b)
{
    u16 rh;
    u32 r;
    u16 acc;
    u16 v;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 w;
    Unk80073414 *q;
    Unk80073414 *qb;

    rh = (u32)func_800A6D30() % D_8001F6F8[0x13];
    r = rh;
    for (i = 1; i < 0x13; i++)
    {
        if (D_8001F6F8[i] >= r)
        {
            break;
        }
    }
    j = 1;
    acc = D_8001F6F8[i - 1];
    qb = D_80073414;
    for (; j < D_80073414[i].unk_02; j++)
    {
        v = *(u16 *)(D_80073414[i].unk_0C + j * 0x14);
        do
        {
        } while (0);
        if ((v & 0x10) == 0)
        {
            if ((v & 0x40) == 0 || *(s32 *)0x80012090 == 2)
            {
                q = &D_80073414[i];
                m = *(u16 *)(q->unk_0C + j * 0x14) & 0x3000;
                k = m / 0x1000 & 3;
                if (k == 0)
                {
                    w = 0x80;
                }
                else if (k == 1)
                {
                    w = 0x55;
                }
                else if (k == 2)
                {
                    w = 0x20;
                }
                else
                {
                    w = 1;
                }
                acc += w;
                if (acc > rh)
                {
                    a[0] = i;
                    b[0] = j;
                    return (s16)i;
                }
            }
        }
    }
    a[0] = 0;
    b[0] = 0;
    return 0;
}

void func_lo16_8001EC54(void)
{
    UnkDungeonSlot *q;
    u8 bx;
    u8 by;
    s32 n;
    s32 slot;
    s32 cost;
    s32 a;
    u8 b;
    s32 kind;
    s32 j;

    if (*(s32 *)0x80012090 == 2)
    {
        n = D_8008146C * 200;
    }
    else if (D_8008146C < 0xC)
    {
        n = 0x4B;
    }
    else if (D_8008146C < 0x16)
    {
        n = 0xC8;
    }
    else
    {
        n = 0x2BC;
    }
    if ((func_800A6D30() & 1) != 0)
    {
        n += func_800A6DA4(0, (u16)(n / 2)) & 0xFFFF;
    }
    else
    {
        n -= func_800A6DA4(0, (u16)(n / 2)) & 0xFFFF;
    }
    while (n >= 0)
    {
        slot = (s16)func_800A71F4();
        if (slot < 0)
        {
            return;
        }
        if (n >= 0x12D)
        {
            cost = func_800A6DA4(0xA0, 0xF0) & 0xFFFF;
            b = cost / 10;
            a = 1;
            kind = 3;
        }
        else if (n >= 0x97)
        {
            cost = func_800A6DA4(0x50, 0x78) & 0xFFFF;
            b = cost;
            a = 0;
            kind = 2;
        }
        else
        {
            cost = func_800A6DA4(0x10, 0x18) & 0xFFFF;
            b = cost;
            a = 0;
            kind = 1;
        }
        while ((s16)func_800A4E2C(&bx, &by) < 0)
        {
        }
        for (j = 0; j < 0x40; j++)
        {
            if (D_800E3548_s[j].unk_01 != 0 && D_800E36C8[j].unk_00 == bx &&
                D_800E36C8[j].unk_01 == by)
            {
                break;
            }
        }
        if (j == 0x40)
        {
            q = &D_800E3548_s[slot];
            q->unk_00 = kind;
            q->unk_01 = 0xE;
            q->unk_03 = a;
            q->unk_02 = b;
            D_800E36C8[slot].unk_00 = bx;
            D_800E36C8[slot].unk_01 = by;
            D_800E36C8[slot].unk_04 = func_800BCA68((bx << 6) | 0x20, (by << 6) | 0x20);
            D_800E36C8[slot].unk_07 = 0;
            func_8009A21C(bx, by, 0x800);
            D_800E36C8[slot].unk_08 = func_800A7A38((u8 *)q);
        }
        n -= cost;
    }
}

extern u32 D_800835E4[];
extern u32 D_800835E8[];
extern u8 *D_800735C4;
typedef struct UnkDungeonSlotSigned
{
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    u8 unk_03;
} UnkDungeonSlotSigned;
extern UnkDungeonSlotSigned D_800E3648_sb[] __asm__("D_800E3648");
typedef u8 *(*FnDngLo16Spawn)(s32, s32, s32, s16);
u8 *func_800A1618(s16, s16);
FnDngLo16Spawn func_800A0B94(s32, u8 *, s32);
s32 func_800A152C(s16, s16);
void func_800A1D4C(u8 *, s16);
void func_8003DB94(u8 *, s32, s32);
void func_lo16_8001EF0C(void);

void func_lo16_8001EF0C(void)
{
    u8 px;
    u8 py;
    u32 *d4;
    u32 *d8;
    u8 *p;
    u8 *m;
    u8 *tb;
    s32 i;
    s32 cap;
    s32 budget;
    u8 k;
    s32 cost;
    u16 kr;
    s16 k1;
    s16 a;
    s16 bb;
    s16 h;
    s16 fl;
    u16 t;
    u32 w;
    s32 v;

    i = 0;
    d4 = D_800835E4;
    d8 = d4 + 1;
    for (; i < 0x20; i++)
    {
        if (D_800E3648_sb[i].unk_01 == 0x13)
        {
            k1 = D_800E3648_sb[i].unk_00;
            p = func_800A1618(k1, 1);
            if (p != NULL)
            {
                m = func_800A0B94(k1, p, 1)(0, D_800E39C8[i].unk_06, D_800E39C8[i].unk_07,
                                            -0x400);
                if (m != NULL)
                {
                    func_800A152C(k1, 1);
                    func_80042640((Unk42710 *)m, k1);
                    m[0x43] = 0xFF;
                    m[0x12] = 0;
                    w = d4[D_800E3648_sb[i].unk_02];
                    *(u32 *)(m + 0x18) = w;
                    if (w >= d8[m[0x11]])
                    {
                        do
                        {
                            func_800A1D4C(m, 0);
                        } while (D_800835E8[m[0x11]] <= *(u32 *)(m + 0x18));
                    }
                    m[0x43] = func_800A6D30();
                }
            }
            *(s32 *)&D_800E3648_sb[i] = 0;
        }
    }
    if (D_80081468h[3] == 1)
    {
        cap = (func_800A6D30() & 3) + 4;
    }
    else
    {
        cap = (s16)(u16)D_80081468h[3] / 2 + (func_800A6D30() & 3);
    }
    if (cap >= 0x21)
    {
        cap = 0x20;
    }
    budget = D_8008146C / 2 + (func_800A6D30() & 0x3F);
    for (i = 0; i < 0x20; i++)
    {
        if (D_800E3648_s[i].unk_01 == 0x15)
        {
            px = D_800E39C8[i].unk_06;
            py = D_800E39C8[i].unk_07;
            k = D_800E3648_s[i].unk_00;
            a = (u8)D_800E3648_s[i].unk_02;
            bb = D_800E3648_s[i].unk_03;
        }
        else
        {
            if ((D_800E3D6C & 8) != 0 || i >= cap)
            {
                continue;
            }
            D_800E3648_s[i].unk_01 = 0;
            D_800E3648_s[i].unk_00 = 0;
            budget += func_800A6D30() & 0xF;
            kr = func_800A6DA4(1, 0x13);
            k = kr;
            tb = D_800735C4;
            fl = *(u16 *)(tb + (k & 0xFF) * 12) & 0x3000;
            if (fl == 0x3000)
            {
                continue;
            }
            cost = (fl >> 10) + 4;
            if (budget < cost)
            {
                continue;
            }
            budget -= cost;
            if ((D_800E296C & 0x20000000) == 0 && (u8)(k - 0xF) < 2)
            {
                continue;
            }
            D_800E3648_s[i].unk_01 = 0x15;
            D_800E3648_s[i].unk_00 = kr;
            while ((s16)func_800A4E2C(&px, &py) < 0)
            {
            }
            D_800E39C8[i].unk_06 = px;
            D_800E39C8[i].unk_07 = py;
            a = (func_800A6D30() & 7) | 4;
            bb = 0x80;
        }
        D_800E3648_s[i].unk_02 = a;
        D_800E3648_s[i].unk_03 = bb;
        h = func_800BCB04((px << 6) | 0x20, (py << 6) | 0x20, -0x400);
        D_800E39C8[i].unk_12 = h;
        D_800E39C8[i].unk_10 = h;
        D_800E39C8[i].unk_14 = 0;
        func_8009A21C(px, py, 0x20);
        v = (s32)D_800DF258[k & 0xFF];
        if (v < 0)
        {
            func_8003DB94((u8 *)&D_800E39C8[i], v, 0);
            t = D_800E39C8[i].unk_14;
            D_800E39C8[i].unk_14 = t | 0x840;
            if ((v & 0x20000000) != 0)
            {
                D_800E39C8[i].unk_14 = t | 0x940;
            }
        }
        else
        {
            if (v != 0)
            {
                D_800E39C8[i].unk_08 = v | 0x80000000;
            }
            D_800E39C8[i].unk_14 |= 0x800;
        }
        D_800E39C8[i].unk_0C = NULL;
    }
}

/* 10 words, 0 differing.  func_lo16_8001E96C with 0x20 words of D_800E3648. */
void func_lo16_8001F32C(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++)
    {
        D_800E3648_w[i] = 0;
    }
}

/* 63 words, 0 differing.  ONE MEASURED FACT: `t = x' is assigned BEFORE the
   func_8003FC64 call, outside the `if'.  Inside the `if' the copy is sunk past
   func_8004491C by sched1, `t' never has to live across a call, the body saves
   six registers instead of seven and it is 61 words / 22 aligned differences.
   Hoisting it to the top of the function pins it to a callee-saved register
   and gives the target's `addu $s4, $s1, $zero' in the `beqz' delay slot.
   Otherwise this is csrc/ovl_dng_s69.c's func_s69_80025FCC skeleton: the node
   header's unk_08 vector block, the `r = n->unk_0C' payload and the
   `q = (u8 *)n + 0x20' tail base, with a different allocation size (2 rather
   than 0x202), a data symbol where that body passes a function address, and a
   two-way colour word instead of a straight store. */
void func_lo16_8001F354(s16 x, s16 y, s16 f, u32 v)
{
    UnkNode *n;
    UnkVec *m;
    u8 *r;
    u8 *q;
    s16 t;

    t = x;
    n = func_8003FC64(2);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_800A5AF0;
        func_8004491C(n, (u32)D_80044BB0);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0x2) = x + 0x280;
        *(s16 *)((u8 *)m + 0x6) = y;
        *(s16 *)((u8 *)m + 0xA) = 1;
        r = (u8 *)n->unk_0C;
        *(s16 *)(r + 0x1C) = 0x2000;
        *(s16 *)(r + 0x1E) = 0x1000;
        *(u32 *)(r + 0x8) = v;
        if (f != 0)
        {
            *(u32 *)(r + 0xC) = 0x202080;
        }
        else
        {
            *(u32 *)(r + 0xC) = 0x808080;
        }
        *(s16 *)(r + 0x10) = 0x20;
        *(u16 *)(r + 0x14) |= 0xC;
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x6) = 0x18;
        *(s16 *)(q + 0x8) = t;
    }
}

void func_lo16_8001F450(void)
{
    u8 buf[8];
    u8 *b;
    s16 x;
    s16 y;
    s32 f;
    int new_var;
    u8 *t;
    int new_var2;

    new_var = 2;
    t = NULL;
    new_var2 = 0xAA;
    if (D_80012090 != new_var)
    {
        if (D_8008146C == 0x28)
        {
            t = D_80077E00;
        }
        f = 0;
    }
    else
    {
        f = 1;
    }
    if (t != NULL)
    {
        func_lo16_8001F354(0xAA, 0x78, 0, (u32)t);
        return;
    }
    func_lo16_8001F354(new_var2, 0x78, f, (u32)D_80077DE8);
    b = buf;
    func_8004E634(D_8008146C, b);
    if (buf[1] == 0)
    {
        x = 0xDA;
    }
    else
    {
        x = 0xC8;
    }
    if (buf[0] == 0)
    {
        return;
    }
    y = 0x78;
    while (*b != 0)
    {
        if (*b != 0x20)
        {
            func_lo16_8001F354(x, y, f, D_8001F5B4[*b]);
        }
        b++;
        x += 0x12;
    }
}
