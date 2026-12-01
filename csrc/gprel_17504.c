/* A carved-out translation unit: these four functions reach D_80081500
 * $gp-relatively, which is the same as saying this unit DEFINED it. The
 * tentative definition below is that statement, and all this unit needs:
 * cc1psx emits `.comm`, maspsx's `--use-comm-section` files it under
 * `sbss_entries`, and `_uses_gp` rewrites this unit's loads and stores of the
 * symbol to %gp_rel at the project default gas -G0.
 *
 * They are one original translation unit on the evidence: of the 38
 * $gp-relative symbols in the game, 36 are referenced from exactly one of the
 * project's units, and within unk_14934 they cluster into runs of CONSECUTIVE
 * functions -- D_80081500 is reached by exactly these four and by nothing
 * else, and they sit between two decompiled functions that touch no $gp
 * symbol at all. A $gp-relative reference means the function was compiled in
 * the unit that defined the global, so this run was its own file.
 *
 * Carving it is what makes these matchable. The unit needs BOTH addressing
 * modes only because unk_14934 lumps several original units together; split
 * out, this one needs only $gp-relative for D_80081500, which the definition
 * states directly. Nothing is allocated and nothing has to be placed: the
 * object is already a GLOBAL dlabel in asm/data/gp_data.data.s and a C
 * tentative definition is a COMMON, which merges with it.
 *
 * It used to be built at -G2, for the same reason gprel_152E4 was -- it also
 * reaches a u32 absolutely in the bare-symbol form, which a nonzero -G would
 * have made $gp-relative. Asking for the one symbol by defining it makes the
 * -G value irrelevant; see the history in gprel_152E4.c.
 */
#include "common.h"

void func_80043EB8(void);
void func_80043E60(void);
void func_80043E04(void);
void func_80040A88(void (*)(void));
void func_80040B88(void);
s32 func_8003F794(s16, s16);
void func_8003D92C(void);
void func_80043DB8(void);
void func_8003E2D8(void);
void func_80040FDC(u16);
void func_80041038(u16);
void func_800411FC(u16);
s32 func_80040F2C(u16);

u16 D_80081500;

/* func_80041AE4's twin for this mode, and the difference is load-bearing: the
 * `D_80082E60.unk_00 &= ~1;` comes AFTER the func_8003F794 call here where the
 * twin has it before, worth 9 words in each direction (measured both ways).
 * `D_80082E60.unk_0B` is re-read at all four uses; caching it costs 33. */
void func_80043D04(void)
{
    D_80081480 = D_8008148C;
    func_8003E2D8();
    func_80040FDC(D_80082E60.unk_0B);
    func_80041038(D_80082E60.unk_0B);
    func_800411FC(D_80082E60.unk_0B);
    if (func_80040F2C(D_80082E60.unk_0B) != 0)
    {
        func_80040B88();
    }
    else
    {
        D_80081500 = func_8003F794(5, 8);
        D_80082E60.unk_00 &= ~1;
        func_80040A88(func_80043DB8);
    }
}

void func_80043DB8(void)
{
    func_80043EB8();
    if (D_80083120[(s16)D_80081500].unk_00 == 0)
    {
        func_80040A88(func_80043E04);
    }
}

/* D_80082E6E is reached as its own symbol rather than through Unk80082E60, and
 * is declared an INCOMPLETE ARRAY in structs.h so cc1psx compiler-splits the
 * address itself: this unit is built at -G8, where gas would otherwise make it
 * $gp-relative, since it sits inside the $gp window even though the target
 * reaches it absolutely. That costs a word. The same hazard applies to any
 * absolute-reached symbol within gp +/- 0x8000 in a carved unit. */
void func_80043E04(void)
{
    func_80043EB8();
    if (D_80082E6E[0] != 0)
    {
        D_80081500 = func_8003F794(6, 8);
        func_80040A88(func_80043E60);
    }
    else
    {
        func_8003D92C();
    }
}

void func_80043E60(void)
{
    func_80043EB8();
    if (D_80083120[(s16)D_80081500].unk_00 == 0)
    {
        D_80082E60.unk_00 |= 1;
        func_80040B88();
    }
}
