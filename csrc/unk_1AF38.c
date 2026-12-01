#include "common.h"

/* File-scope definitions of the small-data objects this unit reaches
   $gp-relatively -- the definitions the original translation unit had. cc1psx
   emits a `.comm` for each, maspsx records it in sbss_entries, and every load
   and store of the symbol in this unit becomes %gp_rel while an address
   materialisation stays absolute. Nothing is allocated: these objects are
   already defined in asm/data/gp_data.data.s and placed by the linker script,
   and a tentative definition is a COMMON symbol, which merges with that
   definition rather than claiming storage of its own. See the $gp section of
   docs/carved-sweep.md; a definition is file-scope and changes every access to
   its symbol in this whole unit, so grep this file first.

   D_8008152C is declared `extern u8 D_8008152C[];` in structs.h, so its
   definition has to supply an extent; `[4]` is the record's old size and
   leaves the generated code unchanged. */
u8 D_8008152C[4];
u32 D_80081528;
u16 D_80080B10;
u16 D_80080B12;
u16 D_80080B14;
u16 D_80081530;

void func_80047738(u8 *p, s16 a, s16 b)
{
    u8 *q = *(u8 **)(*(u8 **)*(u8 **)*(u8 **)(p + 0x28) + a * 4) + b * 8;
    u32 v;

    *(u8 **)p = q;
    v = *(u32 *)(q + 4);
    p[4] = b;
    *(u16 *)(p + 0x14) &= 0xFFBF;
    *(u32 *)(p + 8) = v;
}

void func_80047738(u8 *, s16, s16);

/* s32 parameters with explicit `(s16)` casts at the call, because the caller
   func_80048374 already declares it that way and sign-extends its own s16s
   before passing them. The casts are the sll/sra pair here. */
void func_80047784(u8 *p, s32 b, s32 c)
{
    s32 v;

    func_80047738(p, (s16)b, (s16)c);
    v = **(u16 **)p / D_80080A84;
    *(u16 *)(p + 0x14) &= 0x9FFF;
    p[5] = v;
    func_80047694((UnkSlot *)p);
}

/* The flag word goes into a `u32` local, not a `u16`: as u16 the masked value
   and the `|=` result are two pseudos and the early-exit path needs a copy
   between them, which the target spends as a `nop` (12 DIFF). */
void func_800477F4(UnkSlot *s, s32 unused)
{
    u8 *p = (u8 *)s;
    u16 f = *(u16 *)(p + 0x14);
    u32 g;
    u8 *c;
    u8 *e;

    g = f & 0xCFFF;
    if ((f & 0x800) == 0)
    {
        p[5] = p[5] - 1;
        if ((s8)p[5] <= 0)
        {
            c = *(u8 **)p;
            if (*(s16 *)(c + 2) != 0)
            {
                e = c + 8;
                if (*(s16 *)(e + 2) == 0)
                {
                    g |= 0x5000;
                }
                else
                {
                    if (*(s16 *)(e + 2) == 1)
                    {
                        e = *(u8 **)(e + 4);
                        g |= 0x2000;
                        p[4] = 0;
                    }
                    else
                    {
                        p[4] = p[4] + 1;
                    }
                    p[5] = *(u16 *)e / D_80080A84;
                    *(u32 *)(p + 8) = *(u32 *)(e + 4);
                    g |= 0x1000;
                }
                *(u8 **)p = e;
            }
        }
    }
    *(u16 *)(p + 0x14) = g;
}

void func_800477F4(UnkSlot *, s32);

/* The second argument passes through untouched, which is invisible here and
   shows up at func_80048AC8. */
void func_800478B8(UnkSlot *s, s32 b)
{
    func_800477F4(s, b);
    func_80047694(s);
}

/* The key is `s32`, not `s16`: the listing compares the `lh` against the
   parameter register with no sign extension of its own. The outer limit is
   re-read through the whole `p + 0x28` chain by the loop condition, which is
   what the target does at the bottom of every iteration. */
void func_800478E8(u8 *p, u32 v, s32 k)
{
    u32 *t = *(u32 **)*(u32 **)(p + 0x28);
    u8 *c = (u8 *)(t[0] + t[1] * 4);

    while ((u32)c < (*(u32 **)*(u32 **)(p + 0x28))[2])
    {
        if (*(s16 *)(c + 2) == 2)
        {
            u8 *e = *(u8 **)(c + 4);
            s32 g;

            do
            {
                if ((*e & 0x20) != 0 && *(s16 *)(e + 6) == k)
                {
                    *(u32 *)(e + 8) = v;
                }
                g = *e & 0x80;
                e += 0xC;
            } while (g == 0);
        }
        c += 8;
    }
}

void func_800479AC(void)
{
    bzero(D_80083D08, 0x30);
}

void func_800479D4(u8 *a, u8 *b, u16 c)
{
    s32 i = (s16)c;
    s32 *r;

    r = func_80043704(i, (s32)a);
    func_8003E4FC(6, (u8 *)r, 0);
    r = func_800437A4(i, (s32)b);
    func_8003E4FC(6, (u8 *)r, 0);
}

u8 *func_80047A44(s32 i)
{
    return &D_800FC000[i * 0xD000];
}

u8 *func_80047A44(s32);
void func_800479D4(u8 *, u8 *, u16);

void func_80047A68(s32 a, s32 b)
{
    func_800479D4(func_80047A44(a), D_80080A90, b);
}

u32 func_80047AA4(u32 a)
{
    return a + 0x8000;
}

void func_8004713C(u32 *, u16, u16);
void func_8003F80C(u32, s32, s32, s16);
void func_80047200(u32 *, s32, s32);
void func_80046F88(u8 *);
void func_80047054(u8 *, s32, s32, s32);
u32 func_80047AA4(u32);

u32 func_80047AB0(u8 *p, s32 a, s32 b, s32 c, u8 *q)
{
    s32 s = a & 0xFFFF;
    u32 buf;

    func_8004713C((u32 *)q, s, 4);
    buf = func_80047AA4((u32)q);
    func_8003F80C(buf, b, 0x10, 2);
    DrawSync(0);
    func_80047200((u32 *)buf, 0x10, 0);
    func_8003F80C(buf, b - 0x80, 0x10, 2);
    func_80046F88(p);
    func_80047054(p, s, b & 0xFFFF, c & 0xFFFF);
    return (u32)p;
}

s32 func_80047B80(void)
{
    /* The three initialisers are in source order in the listing, so the
       result and the counter are declared before the pointer. */
    s32 r = -1;
    s32 i = 0;
    u8 *p = D_80083D08;

    for (; i < 6; i++)
    {
        if (*(u32 *)p == 0)
        {
            r = i;
            break;
        }
        p += 8;
    }
    return r;
}

s32 func_80047BC0(s32 k)
{
    s32 r = -1;
    s32 i = 0;
    u8 *p = D_80083D08;

    for (; i < 6; i++)
    {
        if (*(s16 *)(p + 6) == k)
        {
            r = i;
            break;
        }
        p += 8;
    }
    return r;
}

void func_80047C00(void)
{
    s32 i = 0;
    u8 *p = D_80083D08;

    for (; i < 6; i++)
    {
        if ((*(u16 *)(p + 4) & 1) != 0)
        {
            bzero(p, 8);
        }
        p += 8;
    }
}

s32 func_80047C60(u8 *p)
{
    return (p - D_800FC000) / 0xD000;
}

s32 func_80047C8C(s32 a)
{
    s32 i = func_80047B80();

    if (i != -1)
    {
        func_80047A68(i, a);
    }
    return i;
}

s32 func_80047BC0(s32);
s32 func_80047C8C(s32);
void func_80047C00(void);
u8 *func_80047A44(s32);

/* The first call's result goes into `r` and `r` is reused for the retry: with
   the test written as `func_80047BC0(i) != -1` cse notices the value IS -1 on
   the other arm and reuses that pseudo as the constant, where the target keeps
   -1 in $s1 for both comparisons (28 words of 27). */
u8 *func_80047CD8(s32 k)
{
    s16 i = k;
    s32 r = func_80047BC0(i);

    if (r != -1)
    {
        return 0;
    }
    r = func_80047C8C(i);
    if (r == -1)
    {
        func_80047C00();
        r = func_80047C8C(i);
    }
    return func_80047A44(r);
}

u8 *func_80047D44(u16 a)
{
    func_800479D4(D_80016000, D_80023000, a);
    func_8003F320();
    D_8008152Cs = func_80047AB0(D_80016000, 0xB, 0x7900, 0xD, D_80023000);
    /* The STORE is $gp-relative and the address materialisation is not --
       maspsx rewrites loads and stores only. */
    return (u8 *)&D_8008152Cs;
}

void func_800479D4(u8 *, u8 *, u16);

u8 *func_80047DB8(s32 a)
{
    func_800479D4(D_80016000, D_80023000, a);
    /* `&D_8008152Cs`, a 4-byte scalar, and not the array D_8008152C: a small
       object's address is the one-insn `la` macro, and the target keeps the
       lui and the addiu adjacent and ahead of the epilogue. Through the
       incomplete array the compiler splits them and sinks the addiu past the
       `lw $ra`, which also lets the stack adjustment into the delay slot --
       5 DIFF. */
    return (u8 *)&D_8008152Cs;
}

u32 func_80047AB0(u8 *, s32, s32, s32, u8 *);

void func_80047DF0(void)
{
    D_8008152Cs = func_80047AB0(D_80016000, 0xB, 0x7900, 0xD, D_80023000);
}

void func_80046F88(u8 *);
void func_80047054(u8 *, s32, s32, s32);

void func_80047E30(void)
{
    func_80046F88(D_80016000);
    func_80047054(D_80016000, 0xB, 0x7900, 0xD);
    D_8008152Cs = (u32)D_80016000;
}

extern u32 D_80081528s __asm__("D_80081528");

u8 *func_80047E78(u16 a)
{
    func_800479D4(D_80119000, D_80126000, a);
    func_8003F320();
    D_80081528s = func_80047AB0(D_80119000, 0x5, 0x7F80, 0xF, D_80126000);
    return (u8 *)&D_80081528s;
}

extern u8 D_8014A000[];

/* `s32 n` and not `s16`: the listing has no sll/sra pair for it, and the three
   landed callers' prototype already says s32. */
void func_80047EEC(s32 n, u8 *p)
{
    s32 i = func_80047C60(p);

    D_80083D08s[i].unk_00 = (u32)p;
    D_80083D08s[i].unk_06 = n;
    D_80083D08s[i + 1].unk_00 = (u32)p;
    D_80083D08s[i + 1].unk_06 = n;
    D_80083D08s[i + 2].unk_00 = (u32)p;
    D_80083D08s[i + 2].unk_06 = n;
    func_80047AB0(p, i + 5, (i * 3 + 0x1D2) << 6, 0xD, D_8014A000);
}

u8 *func_80047CD8(s32);
void func_80047EEC(s32, u8 *);
void func_800481E0(void);
void func_80047C00(void);
void func_8003F320(void);

void func_80047F90(s16 a)
{
    u8 *r;

    func_800481E0();
    func_80047C00();
    r = func_80047CD8(a);
    if (r != 0)
    {
        func_8003F320();
        func_80047EEC(a, r);
    }
}

s32 func_80047C60(u8 *);
u32 func_80047AB0(u8 *, s32, s32, s32, u8 *);

/* The two slot stores go through D_80083D08s DIRECTLY, not through a pointer
   local: as COMPONENT_REFs on the array they carry MEM_IN_STRUCT_P and sched1
   leaves them after the whole argument chain, where through a local they float
   up ahead of it (12-14 DIFF, same word count). */
void func_80047FF4(s32 k, u8 *p)
{
    s32 i;

    if (k == 0x38)
    {
        func_80047EEC(0x38, p);
        return;
    }
    i = func_80047C60(p);
    D_80083D08s[i].unk_00 = (u32)p;
    D_80083D08s[i].unk_06 = k;
    func_80047AB0(p, i + 5, (i * 3 + 0x1D2) << 6, 0xD, D_80080A90);
}

void func_8003F320(void);
void func_80047FF4(s32, u8 *);

/* The 0x38 in the second test is the same literal as the first, which is what
   puts it in a callee-saved register across the calls -- and func_80047EEC
   gets the LITERAL, not `k`, which is why its $a0 is materialised again where
   the other arm has `k` already in the delay slot. */
void func_80048088(s16 k)
{
    u8 *r;

    if (k == 0x38)
    {
        func_800481E0();
        func_80047C00();
    }
    r = func_80047CD8(k);
    if (r != 0)
    {
        func_8003F320();
        if (k == 0x38)
        {
            func_80047EEC(0x38, r);
        }
        else
        {
            func_80047FF4(k, r);
        }
    }
}

u8 *func_80047CD8(s32);
void func_800499DC(s32 *);

u8 *func_80048118(s16 k, s32 *out)
{
    u8 *r;

    if (k == 0x38)
    {
        func_800481E0();
        func_80047C00();
    }
    r = func_80047CD8(k);
    if (r != 0)
    {
        *out = 0;
        func_8003E4FC(0xFF, (u8 *)func_800499DC, (s32)out);
    }
    return r;
}

s32 func_80047BC0(s32);

void func_80048190(s16 k)
{
    s32 i = func_80047BC0(k);

    if (i != -1)
    {
        D_80083D08s[i].unk_04 |= 1;
    }
}

void func_800481E0(void)
{
    s32 i = 0;

    /* Indexed through the struct array, not a walked `u8 *`: two accesses at
       different offsets off a walked pointer become TWO induction variables
       (one for +0, one for +4), where the struct's COMPONENT_REFs leave
       loop.c one pointer with both offsets as displacements. 18 DIFF. */
    for (; i < 6; i++)
    {
        if (D_80083D08s[i].unk_00 != 0)
        {
            D_80083D08s[i].unk_04 |= 1;
        }
    }
}

s32 func_80047BC0(s32);

s32 func_80048224(s16 k)
{
    s32 i = func_80047BC0(k);

    if (i != -1)
    {
        D_80083D08s[i].unk_04 &= 0xFFFE;
        return 1;
    }
    return 0;
}

/* Returns its own pointer argument: the target's `addu $v0, $s0, $zero` is the
   return-value copy, scheduled into the slot after `sll $a0, $v0, 3` where the
   call's return value has just died. No caller declares this function, so the
   value is unused -- but without the `return p` the copy is absent and every
   register from the shift onwards shifts down one (18 of 19 words, 12 DIFF).
   Also tried at 18/12: the address as `(u8 *) D_80083D08 + k * 8`, a `u8 *`
   local for the loaded pointer, `u8 **` / struct-pointer parameters, the call
   inline in the store, and `q = p` (a no-op move, deleted before flow). */
u8 *func_8004827C(u8 *p, s16 i)
{
    s32 k = func_80047BC0(i);

    *(u32 *)(*(u8 **)(p + 0xC) + 0x28) = (u32)&D_80083D08s[k];
    return p;
}

void func_80047468(Unk800777AC *, u32, u32);
void func_80047338(Unk800777AC *, u32, u32);

/* func_800488F0's walk with a flag test instead of two. D_80082E60 is read as
   a STRUCT FIELD, not through a pointer local: the local makes loop.c hoist
   the constant 1 of the comparison as well as the address, which costs a
   fifth callee-saved register and three words. */
void func_800482C8(Unk800777AC *p, u32 *q)
{
    u32 *r = (u32 *)p;
    s32 t;

    do
    {
        if ((p->unk_00 & 0x60) == 0)
        {
            r--;
            if (D_80082E60.unk_0A == 1)
            {
                func_80047468(p, *q, *r);
            }
            else
            {
                func_80047338(p, *q, *r);
            }
        }
        t = p->unk_00 & 0x80;
        p++;
    } while (t == 0);
}

void func_80047784(u8 *, s32, s32);

void func_80048374(u8 *p, s16 b, s16 c)
{
    *(u16 *)(p + 0x14) |= 0x400;
    func_80047784(p, b, c);
}

extern RECT D_800710DC[];
extern RECT D_800710D4[];
u32 *func_80040574(s32);
void func_8003F80C(u32, s32, s32, s16);

void func_800483AC(s16 f)
{
    u8 *b = (u8 *)func_80040574(0x2000);

    bzero(b, 0x2000);
    if (f != 0)
    {
        LoadImage(D_800710DC, (u32 *)b);
        func_8003F80C((u32)b, 0x7A40, 1, 2);
        func_8003F80C((u32)b, 0x79C0, 1, 2);
    }
    else
    {
        LoadImage(D_800710D4, (u32 *)b);
        func_8003F80C((u32)b, 0x7A41, 1, 2);
        func_8003F80C((u32)b, 0x79C1, 1, 2);
    }
    DrawSync(0);
}

void func_80047200(u32 *, s32, s32);

/* The VRAM read-back: a four-halfword RECT on the stack ahead of the 0x20-byte
   buffer StoreImage fills. */
void func_8004846C(s32 k)
{
    RECT r;
    u32 buf[8];

    setRECT(&r, (k & 0x3F) << 4, k >> 6, 0x10, 1);
    StoreImage(&r, buf);
    DrawSync(0);
    func_80047200(buf, 1, 0);
    func_8003F80C((u32)buf, k - 0x80, 1, 2);
    DrawSync(0);
}

void func_8004846C(s32);

void func_80048500(s32 a, s32 b)
{
    /* s32, not s16: as an s16 local the halfword comes out `lhu` plus an
       sll/sra pair at the call instead of the target's single `lh`. */
    s32 v;

    func_80041284((Unk41284 *)(D_800710E4[b] + a * 8));
    func_8003F320();
    v = *(s16 *)(D_80081480 + 0x18);
    DrawSync(0);
    func_8004846C(v);
}

void func_80048500(s32, s32);

void func_80048568(s16 a)
{
    func_80048500(a, 0);
}

void func_80048500(s32, s32);

void func_80048590(s16 a)
{
    func_80048500(a, 1);
}

void func_80048500(s32, s32);

void func_800485B8(s16 a)
{
    func_80048500(a, 2);
}

/* The triple dereference is written out again after the if rather than reusing
   `t`, because the arms leave cse nothing in common -- and it is read into a
   local BEFORE `e -= 8`, so the join starts with a load. With the subtraction
   first, reorg copies it into the `j`'s delay slot and the function carries two
   of them (18 DIFF). */
u8 *func_800485E0(u8 *p, s16 i, s16 x, s16 y)
{
    u8 *t = *(u8 **)*(u8 **)(p + 0x28);
    u8 *e;
    u32 v;

    if ((u32)(i + 1) < *(u32 *)(t + 4))
    {
        e = *(u8 **)(*(u8 **)t + i * 4 + 4);
    }
    else
    {
        e = *(u8 **)(t + 8);
    }
    v = *(u32 *)(*(u8 **)*(u8 **)*(u8 **)(p + 0x28) + x * 4);
    e -= 8;
    *(s16 *)(e + 2) = 1;
    *(u32 *)(e + 4) = v + y * 8;
    return e;
}

extern u16 D_80080B10;
extern u16 D_80080B12;
extern u16 D_80080B14;
extern u16 D_80081530;

/* $gp group: all four of its cursors are in this unit's .sdata size records
   at the top of the file, so it was verified in a scratch file carrying that
   block. The atlas cursor: D_80081530 holds the frame the three cursors were
   last reset for. */
void func_80048660(u8 *p, u8 *q)
{
    u16 h = D_80083160.unk_04;
    s32 a;
    s32 b;

    if (h != D_80081530)
    {
        D_80080B14 = 0;
        D_80080B12 = 0;
        D_80080B10 = 0;
        D_80081530 = h;
    }
    a = (p[0xA] + 1) >> 1;
    b = p[0xB] + 1;
    if (D_80080B12 + b >= 0x100)
    {
        D_80080B12 = 0;
        D_80080B10 = D_80080B10 + D_80080B14;
    }
    if (D_80080B10 + a >= 0x20)
    {
        D_80080B10 = 0;
        D_80080B12 = 0;
        D_80080B14 = 0;
    }
    p[8] = D_80080B10 << 1;
    p[9] = D_80080B12;
    if (D_80080B14 < a)
    {
        D_80080B14 = a;
    }
    D_80080B12 = D_80080B12 + b;
}

/* The RLE expander: the top two bits of each byte are a repeat count and the
   low six the value, and a byte of 1 twice over ends it.

   `n` and `k` are two variables with the MASK BETWEEN them, which is what
   keeps the `addu $v1, $v0, $zero` copy the target spends: the counter is
   written in place by `k--`, so the copy has two sets and combine cannot
   substitute it away -- but only in this order. Shifting straight into the
   counter (`k = c >> 6;`) is one word short, and so is masking into a separate
   variable; `k = n;` written before the mask folds the copy away again. */
void func_80048734(u8 *src, u8 *dst)
{
    u32 c;
    s32 n;
    s32 k;

    while (c = *src, c != 1 || src[1] != c)
    {
        n = c >> 6;
        c &= 0x3F;
        k = n;
        while (k != -1)
        {
            *dst++ = c;
            k--;
        }
        src++;
    }
}

u8 *func_8004068C(u8 *, u8 *);
void func_80048734(u8 *, u8 *);

void func_8004878C(u32 a, s16 *r)
{
    s32 n = r[2] * r[3];
    s32 n2 = n * 2;
    u32 lim = D_8008148C + D_80080A7C;

    if (D_80081480 + n * 4 + 2 >= lim)
    {
        D_80081480 = D_8008148C;
        DrawSync(0);
    }
    func_8004068C((u8 *)a, (u8 *)(D_80081480 + n2));
    func_80048734((u8 *)(D_80081480 + n2), (u8 *)D_80081480);
    LoadImage((RECT *)r, (u_long *)D_80081480);
    D_80081480 += n2;
}

void func_8004878C(u32, s16 *);

/* `(p[0xA] + 1) >> 1` is an `sra` (the sum is an int) where `p[8] >> 1` is an
   `srl` (a u8 stays unsigned). */
void func_80048870(u8 *p, u8 *q, s32 c)
{
    s16 t[4];

    t[2] = (p[0xA] + 1) >> 1;
    t[3] = p[0xB] + 1;
    t[0] = (p[8] >> 1) + ((*(u16 *)(p + 4) << 6) & 0x3C0);
    t[1] = p[9] + ((*(u16 *)(p + 4) << 4) & 0x100);
    func_8004878C(*(u32 *)(q + 0xC) + c, t);
}

void func_80048660(u8 *, u8 *);

void func_800488F0(u32 a, u32 b, s32 f)
{
    u8 *p = (u8 *)a;
    u8 **q = (u8 **)b;
    u8 *r = p;
    s32 c = f & 2;
    s32 d = f & 1;
    s32 t;

    do
    {
        if ((*p & 0x60) == 0)
        {
            r -= 4;
            if (c != 0)
            {
                func_80048660(p, *q);
            }
            if (d != 0)
            {
                func_80048870(p, *q, *(s32 *)r);
            }
        }
        t = *p & 0x80;
        p += 0xC;
    } while (t == 0);
}

void func_800488F0(u32, u32, s32);

void func_80048998(u8 *p, s32 n)
{
    if (n != 0)
    {
        /* `n -= 1` as its own statement: written `D_80083110[n - 1]` the -1
           folds into the base (`addiu %lo(D_80083110)-4`) and the function is
           a word short. */
        n -= 1;
        D_80083110[n] = (u32)p;
        func_800488F0(*(u32 *)(p + 0x8), *(u32 *)(p + 0x28), 2);
    }
    else
    {
        func_800488F0(*(u32 *)(p + 0x8), *(u32 *)(p + 0x28), 3);
    }
}

void func_800489F4(u8 *p, s16 a, s16 b)
{
    u8 *q = *(u8 **)(*(u8 **)*(u8 **)*(u8 **)(p + 0x28) + a * 4) + b * 8;
    u32 v;

    *(u8 **)p = q;
    v = *(u32 *)(q + 4);
    p[4] = b;
    *(u16 *)(p + 0x14) = (*(u16 *)(p + 0x14) & 0xFFBF) | 0x20;
    *(u32 *)(p + 8) = v;
}

void func_800489F4(u8 *, s16, s16);
void func_80048998(u8 *, s32);

void func_80048A44(u8 *p, s32 b, s32 c, s32 d)
{
    s32 v;

    func_800489F4(p, (s16)b, (s16)c);
    func_80048998(p, d);
    v = **(u16 **)p / D_80080A84;
    *(u16 *)(p + 0x14) &= 0x9FFF;
    p[5] = v;
}

void func_80048998(u8 *, s32);

void func_80048AC8(u8 *p, s32 b)
{
    func_800477F4((UnkSlot *)p, b);
    if ((*(u16 *)(p + 0x14) & 0x1220) != 0)
    {
        func_80048998(p, b);
        *(u16 *)(p + 0x14) &= 0xFFDF;
    }
}

void func_800488F0(u32, u32, s32);

void func_80048B28(void)
{
    u8 **p = (u8 **)D_80083110;
    s32 i = 4;

    do
    {
        if (*p != 0)
        {
            func_800488F0(*(u32 *)(*p + 0x8), *(u32 *)(*p + 0x28), 1);
            *p = 0;
        }
        i--;
        p++;
    } while (i > 0);
}

/* The flag byte at q[0] and the masked halfword at w[0] are ONE function-scope
   variable, and that is the whole 12-word allocation fix. One variable
   referenced in two basic blocks is not block-local, so global-alloc sees it
   instead of local-alloc, and local-alloc's combine_regs then refuses to tie
   the `and`'s result to the `lhu`'s register (it bails when the register being
   set has no quantity). The inner temporaries therefore occupy $v0 AND $v1,
   which keeps $v1 away from w and gives the target's assignment: the first
   flag read in $v1, w in $a1, q in $a2, e in $a0, p in $t0. Separate
   per-scope locals are 14 DIFF no matter how the inner body is spelled --
   measured there: one `u32 v`, a `u32 t` plus `u32 v`, the mask folded into
   the load, all five declarations hoisted to function scope, and `f` as u32
   with the 0x80 test pre-masked. `*q |= 8` before w's initialiser with
   per-scope locals is 23 DIFF: it gets the flag read into $v1 but then w and
   it share $v1 and everything below shifts down a register.

   `volatile u16 *w` is not a device. gcc deletes the first `sh` as dead
   without it: `*w = f; *w = f + 0xE;` on a plain pointer is 43 words / 26
   DIFF, and both updates in place (`*w &= ~0x3F; *w += 0xE;`) is 42 words /
   36 DIFF. A plain `w` with the qualifier on the first store alone
   (`*(volatile u16 *)w = f`) scores the same 2 DIFF as the pointer-qualified
   form did before the wrapper below went in, so it may sit on either.

   DEVICE: the do/while(0) is a degenerate loop whose NOTE_INSN_LOOP_BEG
   splits the inner body between the two stores, which stops sched1 hoisting
   `addiu $v0, $v1, 0xE` above the first `sh` -- without it the two come out
   swapped. Worth 2 differing words; the word count is 44 either way. Ruled
   out, both 2 DIFF: `if (1) { ... }` and `switch (1) { case 1: ... }`, neither
   of which is a loop note. Also MATCH, i.e. the note's exact placement inside
   the body does not matter: `while (1) { ...; break; }` here, the wrapper
   around both stores, and the wrapper around the whole tail of the body.
   `f += 0xE` in place fixes the order by anti-dependence instead, but then
   the sum lands in f's own register (`addiu $v1, $v1, 0xE`) -- 2 DIFF. Also
   ruled out: the second store through `q` instead of `w` (11 DIFF), the
   `g = *q` read moved between the two stores (43 words, 34 DIFF), and the
   chained `*w = (*w = f) + 0xE;` (46 words, 27 DIFF). Nothing here is
   uninitialised, so -Wall is quiet on it. */
void func_80048B8C(u8 *p)
{
    u8 *e;
    u8 *q;
    volatile u16 *w;
    u32 f;
    u8 g;

    e = (u8 *)(*(u32 *)p + *(u32 *)(p + 4) * 4);
    while ((u32)e < *(u32 *)(p + 8))
    {
        if (*(s16 *)(e + 2) == 2)
        {
            q = *(u8 **)(e + 4);
            f = *q;
            if ((f & 8) == 0)
            {
                *q = f | 8;
                w = (volatile u16 *)(q + 4);
                do
                {
                    f = *w & ~0x3F;
                    *w = f;
                    /* DEVICE: see the header comment -- this degenerate loop
                       is a block boundary, not dead code. */
                    do
                    {
                        *w = f + 0xE;
                    } while (0);
                    w += 6;
                    g = *q;
                    q += 0xC;
                } while ((g & 0x80) == 0);
            }
        }
        e += 8;
    }
}

extern u32 D_80071210[];

void func_8003F320(void);
void func_8003F80C(u32, s32, s32, s16);
void func_80047200(u32 *, s32, s32);
void func_80046F88(u8 *);
void func_80048B8C(u8 *);

/* The pair at D_80071210[i * 2] is {source, dest}; the function returns a
   pointer to the second slot. Spelling that as a second pointer -- `n = &e[1]`,
   dereferenced for the body and returned -- is what the target's two closing
   words are: `addiu $s1, $s1, 0x4` for `n` (scheduled after its own last use as
   a load base) and `addu $v0, $s1, $zero` for the return. Fold the two into one
   variable (`q = (u8 *) e[1]` plus `e++; return e`) and regmove merges the add
   into the return-value move: 48 of 49 words, 15 DIFF, and the prologue's
   `addiu $a0, $zero, 0x6` moves below the %hi/%lo pair as well. Also measured
   at 48/15: `e += 1`, `return ++e`, the store before the increment,
   `e = &e[1]`, `(u32 *) ((u8 *) e + 4)`, `&D_80071210[i * 2]` as an array ref,
   a split `k = i * 8`, and hoisting `e[0]` into a local. */
u32 *func_80048C3C(s32 i)
{
    u32 *e;
    u32 *n;
    u8 *q;
    u8 *r;

    e = (u32 *)((u8 *)D_80071210 + i * 8);
    func_8003E4FC(6, (u8 *)e[0], 0);
    func_8003F320();
    n = &e[1];
    q = (u8 *)*n;
    r = q + *(u32 *)(q + 0x1C);
    func_8003F80C((u32)r, 0x7A00, *(u32 *)(q + 0x20), 2);
    DrawSync(0);
    func_80047200((u32 *)r, 1, 1);
    func_8003F80C((u32)r, 0x7980, *(u32 *)(q + 0x20), 2);
    func_80046F88(q);
    func_80048B8C(q);
    D_80080A89 = 0;
    return n;
}

void func_80048D00(void)
{
    func_80048C3C(0);
}
