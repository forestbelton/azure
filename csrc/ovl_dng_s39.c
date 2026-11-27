#include "common.h"

s32 rand(void);

typedef struct UnkDngRoom2970
{
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 pad_0E[0x6];
} UnkDngRoom2970;
typedef struct UnkDng73E94SP
{
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    u8 pad_06[0x12];
    u8 *unk_18;
    u8 pad_1C[0x4];
    u8 *unk_20;
    u8 pad_24[0x6C];
    s32 unk_90;
    s32 unk_94;
    u8 pad_98[0x28];
    s32 unk_C0;
} UnkDng73E94SP;

typedef struct UnkDng74334SP
{
    u8 pad_00[0xC];
    Unk3DBD0W unk_0C;
    Unk3DBD0W unk_10;
    Unk3DBD0W unk_14;
    Unk3DBD0W unk_18;
    u8 pad_1C[0x8];
    u8 *unk_24;
    u16 unk_28;
    u8 pad_2A[0xA];
    VECTOR unk_34;
    u8 pad_44[0x10];
    MATRIX unk_54;
    MATRIX unk_74;
    u8 pad_94[0x10];
    SVECTOR unk_A4;
    u8 pad_AC[0x4];
    SVECTOR unk_B0[4];
    s32 unk_D0;
    s32 unk_D4;
    u8 pad_D8[0x28];
    s32 unk_100;
} UnkDng74334SP;
void func_s39_8002515C(u8 *p, UnkVec *v);

void func_s39_80025348(u8 *p);
typedef struct UnkDngS58Blk32
{
    u8 b[0x20];
} UnkDngS58Blk32;
typedef struct UnkDngS58Rec
{
    s16 a;
    u16 b;
} UnkDngS58Rec;
typedef struct UnkDngS58Blk64
{
    u8 b[0x40];
} UnkDngS58Blk64;
typedef struct UnkDngS58Name12
{
    u8 b[0xC];
} UnkDngS58Name12;
extern s16 D_800266BC;

UnkNode *func_8003FD64(s32, void *);

s32 func_800BCB04(s32, s32, s16);
typedef struct UnkDng24094SP
{
    u8 pad_00[0x8];
    Unk3DBD0W unk_08;
    Unk3DBD0W unk_0C;
    Unk3DBD0W unk_10;
    Unk3DBD0W unk_14;
    u8 pad_18[0x8];
    u8 *unk_20;
    u16 unk_24;
    u8 pad_26[0xA];
    Unk3DBD0W unk_30;
    Unk3DBD0W unk_34;
    Unk3DBD0W unk_38;
    u8 pad_3C[0x34];
    s16 unk_70;
    s16 unk_72;
    s16 unk_74;
    u8 pad_76[0x2];
    s16 unk_78;
    s16 unk_7A;
    s16 unk_7C;
    u8 pad_7E[0x2];
    s16 unk_80;
    s16 unk_82;
    s16 unk_84;
    u8 pad_86[0x2];
    s16 unk_88;
    s16 unk_8A;
    s16 unk_8C;
    u8 pad_8E[0x2];
    s32 unk_90;
    s32 unk_94;
    u8 pad_98[0x20];
    u16 unk_B8;
    u16 unk_BA;
    u8 pad_BC[0x4];
    s32 unk_C0;
    u8 pad_C4[0x20];
    s32 unk_E4;
    s32 unk_E8;
    s32 unk_EC;
    u16 unk_F0;
    u16 unk_F2;
    u16 unk_F4;
    u16 unk_F6;
    u16 unk_F8;
    u16 unk_FA;
    u16 unk_FC;
    u16 unk_FE;
    u16 unk_100;
    u16 unk_102;
    u16 unk_104;
    u16 unk_106;
    u16 unk_108;
    u16 unk_10A;
} UnkDng24094SP;

typedef struct UnkDngS39Blk8
{
    u8 b[0x8];
} UnkDngS39Blk8;
extern UnkDngS39Blk8 D_s39_80024004;
extern UnkDngS39Blk8 D_s39_8002400C;
void func_s39_8002405C(u8 *a, u8 *pp, u8 *pp2, u8 *ot, s16 d);

extern Unk6CD30 D_8006CD10;
s32 func_800644B8(s32);
void func_80067EF4(void *, s32, s32);

UnkNode *func_8003FC64(s32);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80026674[];
extern u8 D_80026680[];
extern u8 D_80026698[];
extern u8 D_800266A4[];
extern u8 D_80045340[];
extern u8 D_800DDC40[];
extern u8 D_800E3D68;
extern u8 D_s39_80024014[];
extern u8 D_s39_80026668[];
s32 func_8004491C(UnkNode *, u32);
s32 func_8009D218(u8 *, s32, u8 *);
s32 func_800A4778(u16, u16, s16, s32);
s32 func_800A56E0(s32);
s32 func_800A6D30(void);
s32 func_800C8A3C(u8 *, s16, s16);
u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
void func_800B835C(u8 *, s32 *, s32, s32);

/* This bank's room renderer: the same POLY_FT4-per-cell projection as
   csrc/ovl_dng_s37.c's func_s37_80024094, through the 0x1F800000
   scratchpad with RotTransPers4 and the view's +0xB8/+0xBA screen bias,
   but re-emitted with a RIPPLE THAT RUNS EITHER WAY. 798 words, 0
   differing, 0 aligned differences.

   TWO DELTAS AGAINST THE s37 TWIN, and they are the whole of the +172
   words. First, this bank's renderer takes FIVE arguments, not four: the
   slot and the UnkVec come off `pp2' (arg 3, which is the twin's `pp') and
   the new `pp' (arg 2) is a second payload that carries only the ripple --
   the amplitude table at +0x38, the start angle at +0x98, the step at
   +0x9A and the direction flag at +0x9C. The landed caller
   func_s39_80024CD4 passes them in that order. Second, the per-row loop
   exists TWICE under a gate on that flag: the fall-through arm jitters the
   four X corners and walks `row.y0'/`row.v0' down to `base.y2' (the twin's
   loop), and the taken arm jitters the four Y corners -- y0 and y2 on one
   angle, y1 and y3 on the next -- and walks `row.x0'/`row.u0' across to
   `base.x1'. The `i' amplitude cursor wraps at 0x60 and is shared by both.

   THE ARM ORDER WAS THE ENTIRE RESIDUE AND IT IS ONE CHARACTER. Written
   `if (*(s16 *)(pp + 0x9C) != 0) { Y arm } else { X arm }' this body is
   798 words and 321 ALIGNED DIFFERENCES: words 1..413 are already
   byte-identical, and every one of the 321 rows is the 160-word Y loop
   emitted where the X loop belongs plus the gate's `beqz' for the target's
   `bnez'. Spelled `== 0' with the X arm as the `then' it is 0. The
   discriminator is free to read off the listing: the gate's branch goes to
   the SECOND block in address order, so the `then' arm is the FIRST one.

   THREE SPELLINGS MEASURED HERE, each a single ablation off the landed
   body -- not inherited from the twin's comment.

   * `i++; if (i >= 0x60) { i = 0; }' MUST SIT BEFORE THE ROW STORES, not
     after them. Moved below the `row.v0' bytes it is 800 WORDS and 18
     aligned differences. The twin has a bare `i++' that the scheduler
     floats wherever it likes; the wrap test is a branch, so it is a
     basic-block boundary that nothing can move, and the target's merge
     label sits immediately above the first `row.y0' store.

   * THE `sp->unk_102' SUM IS TWO NAMED LOCALS, re-measured and the twin's
     fact HOLDS: as one expression it is 799 words and 6 aligned
     differences here (the twin prices its own at 20), because fold's
     associate step moves the -0x100 off the parameter and onto the masked
     sum.

   * THE AMPLITUDE INDEX IS `*(u8 *)(pp + i + 0x38)', NOT `pp[0x38 + i]'.
     The subscript form is 2 aligned differences, one per loop -- fold
     associates the constant next to the pointer and the `addu' operands
     come out reversed. The twin prices the same sentence at 1 for its
     single loop.

   Everything else is func_s37_80024094's body with `pp' -> `pp2' and the
   two offsets moved, and it landed on the first compile once the arms were
   the right way round, so the REST OF THE SPELLINGS IN HERE ARE UNMEASURED
   IN THIS BODY: the twin's `q += 0x28' before the second `ang' wrap, its
   `t20'/`t22' single reads of s->unk_20/0x22, its plain (non-volatile)
   `u8 *e' and its POLY_FT4 `base'/`row' locals are all carried over on the
   twin's own figures, not re-priced here.

   NO AGGREGATE INITIALISER and no jump table: `base' and `row' are plain
   POLY_FT4 locals assigned by statement, so gcc emits no `$LC' pool and
   this body contributes nothing to .rodata. Its only data relocations are
   8 on D_80083160 (one direct `%lo' load in the head plus three
   `lui'/`addiu' pairs) and 2 on D_8006CD10; every other address in it --
   the 0x1F8000xx scratchpad slots -- is a plain constant built with
   `lui' + a bare displacement, so no bank-local symbol is named here and
   there is no relinked-table identity to get wrong. */
void func_s39_8002405C(u8 *a, u8 *pp, u8 *pp2, u8 *ot, s16 d)
{
    Unk80083160 *g = &D_80083160;
    UnkDng24094SP *sp = (UnkDng24094SP *)0x1F800000;
    UnkSlot *s;
    UnkVec *v;
    u8 *e;
    u8 *q;
    POLY_FT4 base;
    POLY_FT4 row;
    s32 i;
    s32 ang;
    s32 t;
    s32 t2;
    s32 u1;
    s32 u2;
    s32 c;
    s32 t20;
    s32 t22;
    s32 x18;
    s32 x38;
    u8 *(*h)(u8 *, UnkVec *, UnkSlot *, u8 *, u8 *);
    s16 a1;
    s16 a2;
    s16 b1;
    s16 b2;

    s = (UnkSlot *)*(u32 *)(pp2 - 0x14);
    v = *(UnkVec **)(pp2 - 0x18);
    e = (u8 *)*(u32 *)((u8 *)s + 0x8);
    sp->unk_EC = 0;
    sp->unk_8C = 0;
    sp->unk_84 = 0;
    sp->unk_7C = 0;
    sp->unk_74 = 0;
    q = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    sp->unk_20 = ot;
    sp->unk_C0 = 0;
    sp->unk_B8 = *(u16 *)a - 0xA0;
    sp->unk_BA = *(u16 *)(a + 0x2) - 0x78;
    if (d != 0)
    {
        func_80067EF4(q, 0, 0);
        addPrim(sp->unk_20, q);
        q += 0xC;
    }
    D_8006CD10.unk_1C = *(s32 *)((u8 *)g + 0xA0);
    PushMatrix();
    sp->unk_30.w = g->unk_C4;
    sp->unk_34.w = g->unk_C6;
    sp->unk_38.w = g->unk_C8;
    sp->unk_100 = s->unk_16;
    x38 = (sp->unk_38.h + 0x100) & 0x1FF;
    sp->unk_104 = s->unk_1A - sp->unk_34.h;
    x18 = s->unk_18 - 0x100;
    sp->unk_102 = x38 + x18;
    t20 = s->unk_20;
    sp->unk_E4 = t20;
    sp->unk_108 = t20;
    t22 = s->unk_22;
    sp->unk_E8 = t22;
    sp->unk_10A = t22;
    RotMatrix((SVECTOR *)0x1F800100, (MATRIX *)0x1F8000D0);
    sp->unk_30.w = s->unk_1C;
    sp->unk_34.w = s->unk_1E;
    sp->unk_38.w = 0x1000;
    ScaleMatrix((MATRIX *)0x1F8000D0, (VECTOR *)0x1F800030);
    CompMatrix((MATRIX *)&D_8006CD10, (MATRIX *)0x1F8000D0, (MATRIX *)0x1F800050);
    SetTransMatrix((MATRIX *)0x1F800050);
    SetRotMatrix((MATRIX *)0x1F800050);
    sp->unk_24 = s->unk_14;
    do
    {
        if ((e[0x0] & 0x20) == 0)
        {
            sp->unk_08.w = *(u8 *)(e + 0x8);
            sp->unk_0C.w = *(u8 *)(e + 0x9);
            sp->unk_10.w = *(u8 *)(e + 0xA);
            sp->unk_14.w = *(u8 *)(e + 0xB);
            if ((e[0x0] ^ sp->unk_24) & 1)
            {
                a1 = -(s8)e[0x2] - sp->unk_108;
                sp->unk_80 = a1;
                sp->unk_70 = a1;
                a1 = a1 - sp->unk_10.h;
                sp->unk_88 = a1;
                sp->unk_78 = a1;
            }
            else
            {
                a2 = (s8)e[0x2] - sp->unk_108;
                sp->unk_80 = a2;
                sp->unk_70 = a2;
                a2 = a2 + sp->unk_10.h;
                sp->unk_88 = a2;
                sp->unk_78 = a2;
            }
            if ((e[0x0] ^ sp->unk_24) & 2)
            {
                b1 = -(s8)e[0x3] - sp->unk_10A;
                sp->unk_7A = b1;
                sp->unk_72 = b1;
                b1 = b1 - sp->unk_14.h;
                sp->unk_8A = b1;
                sp->unk_82 = b1;
            }
            else
            {
                b2 = (s8)e[0x3] - sp->unk_10A;
                sp->unk_7A = b2;
                sp->unk_72 = b2;
                b2 = b2 + sp->unk_14.h;
                sp->unk_8A = b2;
                sp->unk_82 = b2;
            }
            RotTransPers4((SVECTOR *)&sp->unk_70, (SVECTOR *)&sp->unk_78, (SVECTOR *)&sp->unk_80,
                          (SVECTOR *)&sp->unk_88, (long *)&sp->unk_F0, (long *)&sp->unk_F4,
                          (long *)&sp->unk_F8, (long *)&sp->unk_FC, (long *)&sp->unk_90, (long *)&sp->unk_94);
            *(s16 *)(q + 0x8) = sp->unk_F0 + sp->unk_B8;
            *(s16 *)(q + 0xA) = sp->unk_F2 + sp->unk_BA;
            *(s16 *)(q + 0x10) = sp->unk_F4 + sp->unk_B8;
            *(s16 *)(q + 0x12) = sp->unk_F6 + sp->unk_BA;
            *(s16 *)(q + 0x18) = sp->unk_F8 + sp->unk_B8;
            *(s16 *)(q + 0x1A) = sp->unk_FA + sp->unk_BA;
            *(s16 *)(q + 0x20) = sp->unk_FC + sp->unk_B8;
            *(s16 *)(q + 0x22) = sp->unk_FE + sp->unk_BA;
            q[0x3] = 9;
            u1 = sp->unk_10.w - 1;
            t = u1 + sp->unk_08.w;
            sp->unk_10.w = t;
            if ((t & 0x100) != 0)
            {
                sp->unk_10.w = t - 1;
            }
            u2 = sp->unk_14.w - 1;
            t2 = u2 + sp->unk_0C.w;
            sp->unk_14.w = t2;
            if ((t2 & 0x100) != 0)
            {
                sp->unk_14.w = t2 - 1;
            }
            sp->unk_14.w = sp->unk_14.w << 8;
            sp->unk_0C.w = sp->unk_0C.w << 8;
            if (s->unk_12 != 0)
            {
                if ((sp->unk_24 & 0x100) != 0)
                {
                    *(s16 *)(q + 0xE) = s->unk_12;
                }
                else
                {
                    *(s16 *)(q + 0xE) = s->unk_12 + *(u16 *)(e + 0x6);
                }
            }
            else
            {
                *(s16 *)(q + 0xE) = *(u16 *)(e + 0x6);
            }
            *(s16 *)(q + 0xC) = sp->unk_0C.h + sp->unk_08.h;
            *(s16 *)(q + 0x14) = sp->unk_0C.h + sp->unk_10.h;
            if (s->unk_10 != 0)
            {
                *(s16 *)(q + 0x16) = s->unk_10 + (*(u16 *)(e + 0x4) & 0xFF9F);
            }
            else
            {
                *(s16 *)(q + 0x16) = *(u16 *)(e + 0x4);
            }
            *(s16 *)(q + 0x1C) = sp->unk_14.h | sp->unk_08.h;
            *(s16 *)(q + 0x24) = sp->unk_14.h | sp->unk_10.h;
            if (*(s16 *)(q + 0x8) > *(s16 *)(q + 0x20))
            {
                q[0x14] = q[0x24]--;
            }
            if (*(s16 *)(q + 0xA) > *(s16 *)(q + 0x22))
            {
                q[0x1D] = q[0x25]--;
            }
            c = *(u8 *)(e + 0x1);
            *((u8 *)s + 0xF) = c;
            if ((sp->unk_24 & 8) != 0)
            {
                *((u8 *)s + 0xF) = (sp->unk_24 & 4) ? (c | 2) : (c & 0xFD);
            }
            *(u32 *)(q + 0x4) = *(u32 *)((u8 *)s + 0xC);
            base = *(POLY_FT4 *)q;
            row = base;
            i = 0;
            ang = *(s16 *)(pp + 0x98);
            if (*(s16 *)(pp + 0x9C) == 0)
            {
                do
                {
                    q[0x3] = 9;
                    *(POLY_FT4 *)q = base;
                    *(s16 *)(q + 0x8) = *(u16 *)(q + 0x8) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    *(s16 *)(q + 0x10) = *(u16 *)(q + 0x10) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    ang += *(s16 *)(pp + 0x9A);
                    if (ang > 0x1000)
                    {
                        ang -= 0x1000;
                    }
                    *(s16 *)(q + 0x18) = *(u16 *)(q + 0x18) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    *(s16 *)(q + 0x20) = *(u16 *)(q + 0x20) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    i++;
                    if (i >= 0x60)
                    {
                        i = 0;
                    }
                    *(s16 *)(q + 0xA) = row.y0;
                    *(s16 *)(q + 0x12) = row.y0;
                    *(s16 *)(q + 0x1A) = row.y0 + 1;
                    *(s16 *)(q + 0x22) = row.y0 + 1;
                    q[0xD] = row.v0;
                    q[0x15] = row.v0;
                    q[0x1D] = row.v0 + 1;
                    q[0x25] = row.v0 + 1;
                    addPrim(sp->unk_20, q);
                    row = *(POLY_FT4 *)q;
                    row.y0++;
                    row.v0++;
                    q += 0x28;
                    ang += *(s16 *)(pp + 0x9A);
                    if (ang > 0x1000)
                    {
                        ang -= 0x1000;
                    }
                } while (row.y0 < base.y2);
            }
            else
            {
                do
                {
                    q[0x3] = 9;
                    *(POLY_FT4 *)q = base;
                    *(s16 *)(q + 0xA) = *(u16 *)(q + 0xA) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    *(s16 *)(q + 0x1A) = *(u16 *)(q + 0x1A) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    ang += *(s16 *)(pp + 0x9A);
                    if (ang > 0x1000)
                    {
                        ang -= 0x1000;
                    }
                    *(s16 *)(q + 0x12) = *(u16 *)(q + 0x12) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    *(s16 *)(q + 0x22) = *(u16 *)(q + 0x22) + (func_800644B8(ang) * *(u8 *)(pp + i + 0x38) >> 16);
                    i++;
                    if (i >= 0x60)
                    {
                        i = 0;
                    }
                    *(s16 *)(q + 0x8) = row.x0;
                    *(s16 *)(q + 0x18) = row.x0;
                    *(s16 *)(q + 0x10) = row.x0 + 1;
                    *(s16 *)(q + 0x20) = row.x0 + 1;
                    q[0xC] = row.u0;
                    q[0x1C] = row.u0;
                    q[0x14] = row.u0 + 1;
                    q[0x24] = row.u0 + 1;
                    addPrim(sp->unk_20, q);
                    row = *(POLY_FT4 *)q;
                    row.x0++;
                    row.u0++;
                    q += 0x28;
                    ang += *(s16 *)(pp + 0x9A);
                    if (ang > 0x1000)
                    {
                        ang -= 0x1000;
                    }
                } while (row.x0 < base.x1);
            }
        }
        else
        {
            h = *(u8 * (**)(u8 *, UnkVec *, UnkSlot *, u8 *, u8 *))(e + 0x8);
            if (h != NULL)
            {
                q = h(pp2, v, s, e, q);
            }
        }
        if (*(s8 *)e < 0)
        {
            break;
        }
        e += 0xC;
    } while (1);
    if (d != 0)
    {
        func_80067EF4(q, 0, 1);
        addPrim(sp->unk_20, q);
        q += 0xC;
    }
    PopMatrix();
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)q;
}

/* The bank's draw bracket for this object, called by func_s39_80025398 and
   func_s39_80025648: SetDrawArea to the caller's RECT, one call of this
   object's renderer func_s39_8002405C at the position in the second RECT,
   and -- when the fifth argument's low half is set -- a 0x60000000 tint prim
   dressed from the first RECT.  130 words, 0 differing.  The twins are
   csrc/ovl_dng_s41.c's func_s41_80024B6C and csrc/ovl_dng_s37.c's
   func_s37_80024A5C, the same 126-word body at 0.922; this bank's renderer
   takes FIVE arguments where theirs take four, so there is an extra payload
   pointer parameter here and the trailing count is passed on the stack.

   THE `s32 ee = e;' COPY IS THE WHOLE OF THE +4 WORDS.  Passing `(s16)e'
   straight off the parameter is 127 words and 22 aligned differences:
   assign_parms hangs a REG_EQUIV on an SImode stack parameter whose
   nominal_mode equals its passed_mode, update_equiv_regs deletes the
   prologue load and the value is rematerialised with its own `lw' at the
   call, so there is no long-lived pseudo to compete for $s7 at all.  The
   user copy gives it one -- which is the target's `lw $s7, 0x64($sp)' at the
   top with the `sll 16'/`sra 16' left at the use -- and that makes TEN
   long-lived values for nine callee-saved registers, so `cw' is the one that
   loses and spills, which is the target's `sh $t0, 0x20($sp)' /
   `lhu $t0, 0x20($sp)' pair.

   THAT IS BOTH TWINS' `s16'-PARAMETER FACT INVERTED, and the reason is
   positional: their count is the LAST argument, mine is the SIXTH, and the
   `lw' plus `sll 16'/`sra 16' at the use says `s32' outright where an `s16'
   parameter would be a bare `lh'.

   Both twins' own facts re-measured here and both HOLD.  `u16 cw = (u16)c;'
   must be hoisted out of the `if': `if ((u16)c != 0)' with no local is 128
   words and 35 aligned differences.  The 0x8D0 store must be the array ref
   `((u32 *)X)[0x234]': as `*(u32 *)(X + 0x8D0)' it is 130 words and 29
   differing.  And their `do { } while (0)' around the renderer call is
   REMOVED here exactly as their comments say: added back it is 130 words and
   16 aligned differences.

   0x80067E2C is `SetDrawArea' in splat/common_syms.txt, so the two calls the
   listing spells `func_80067E2C' need no declaration.  Those two calls warn
   `incompatible pointer type' under declcheck, identically to the committed
   s37 and s41 twins; explicit `(DR_AREA *)' / `(RECT *)' casts are FREE
   (130 words, 0 differing) if a clean run is wanted.
   raw 10 == relocdump's 10: 1 HI16 + 4 LO16 on D_80083160, 1 + 1 on
   D_801C9E40, 2 R_MIPS_26 on SetDrawArea and 1 on func_s39_8002405C. */
void func_s39_80024CD4(u8 *p, u8 *pp, s32 *b, s32 *b2, s32 c, s32 e)
{
    Unk80083160 *g;
    u8 *q;
    u8 *r;
    u8 *u;
    s16 w[2];
    s16 lean;
    s32 t;
    u16 cw;
    s32 ee;

    ee = e;
    cw = (u16)c;
    g = &D_80083160;
    lean = D_80083160.unk_00 != D_801C9E40;
    q = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    r = D_80083160.unk_00 + 0x8B0;
    ((u32 *)D_80083160.unk_00)[0x234] = (u32)(q + 0xC);
    SetDrawArea((DR_AREA *)q, (RECT *)D_80083160.unk_00);
    addPrim(r, q);
    w[0] = *(u16 *)b2;
    t = *((s16 *)b2 + 1);
    if (lean)
    {
        t -= 0xE0;
    }
    w[1] = t;
    func_s39_8002405C((u8 *)w, p, pp, r, (s16)ee);
    if (cw != 0)
    {
        u = *(u8 **)(D_80083160.unk_00 + 0x8D0);
        *(u32 *)(D_80083160.unk_00 + 0x8D0) = (u32)(u + 0x10);
        *(u32 *)(u + 0x4) = 0x60000000;
        u[0x3] = 3;
        *(u16 *)(u + 0x8) = *(u16 *)b;
        t = *((s16 *)b + 1);
        if (lean)
        {
            t -= 0xE0;
        }
        *(s16 *)(u + 0xA) = t;
        *(u32 *)(u + 0xC) = b[1];
        addPrim(r, u);
    }
    q = *(u8 **)(g->unk_00 + 0x8D0);
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)(q + 0xC);
    SetDrawArea((DR_AREA *)q, (RECT *)b);
    addPrim(r, q);
}

/* One semi-transparent 1x1 tile and one DR_MODE per node of the tag chain,
   projected through the 0x1F800000 scratchpad, with the tile's colour word
   copied off the payload at +0x8 and then faded: each of the three bytes is
   scaled by the payload's s16 life counter at +0x32 over 0x100. The twin is
   csrc/ovl_dungeon_800D50FC.c's func_800D5AC0 (120 words, resident), which is
   this function without the fade; the relink moves every scratchpad slot down
   by 4 -- the input SVECTOR to +0x00, the OT cursor to +0x18, the OT base to
   +0x20, RotTransPers' two out-parameters to +0x90/+0x94 and the OT index to
   +0xC0 -- so the struct is this unit's own, and the input vector is the
   scratchpad base itself, which is why $a0 is a bare register copy.

   THE FADE REPLACES THE TWIN'S DEAD setRGB0 ECHO. func_800D5AC0 needs
   setRGB0(t, t->r0, t->g0, t->b0) to keep three loads whose stores cse
   strips; here the three lbu/mult/sb runs are the real work and the echo must
   NOT be written -- added in front of the tag setup it is 151 words and 76
   differing.

   `/ 0x100' AND NOT `>> 8': the bgez/addiu 0xFF pair ahead of each sra is the
   signed division's correction, and `>> 8' drops it -- 139 words, 102
   differing.

   THE SCALE FACTOR IS RE-READ AT ALL THREE CHANNELS. A local for
   *(s16 *)(p + 0x32) is 145 words and 109 differing; the target has three
   separate `lh 0x32($s3)'.

   Three orderings, every one re-measured here rather than taken from the
   twin: the colour word and its three scalings come BEFORE the tag setup
   (setTile1 first is 147 words and 111 differing); `sp->unk_18' is assigned
   BEFORE `sp->unk_20' even though the target STORES them the other way round
   (swapped, 11 differing, against the twin's 20 for the same pair); and
   `p = (u8 *)n + 0x20;' comes before `v = n->unk_08;' (swapped, 17
   differing, against the twin's 4).

   setTile1(t) plus setSemiTrans(t, 1) is the whole `sb 2, 0x3' /
   `sb 0x6A, 0x7' pair: cse folds the getcode back to the 0x68 setTile1 just
   stored and drops the dead store. `(SVECTOR *)&sp->unk_00' written for
   `(SVECTOR *)sp' is a tie at 0.

   148 words, 0 differing. raw 7 == relocdump's 7, none on a function symbol:
   1 HI16 + 2 LO16 on D_80083160, R_MIPS_26 on RotTransPers, GetTPage and
   func_80067F20, and one on .text for the loop's own backward `j'. The
   +0x90/+0x94 addresses that splat auto-names D_1F800090/D_1F800094 carry no
   relocation on this side and come out byte-identical, so seqcheck counts one
   extra entry in the target and reports seq=FAIL on that bookkeeping alone. */
s32 func_s39_80024EDC(u8 *p, UnkVec *v)
{
    UnkDng73E94SP *sp = (UnkDng73E94SP *)0x1F800000;
    Unk80083160 *g = &D_80083160;
    UnkNode *n;
    TILE_1 *t;
    DR_MODE *dm;

    sp->unk_18 = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    sp->unk_20 = D_80083160.unk_00 + 0xB0;
    while (1)
    {
        sp->unk_00 = *(u16 *)((u8 *)v + 0x2);
        sp->unk_02 = *(u16 *)((u8 *)v + 0x6);
        sp->unk_04 = *(u16 *)((u8 *)v + 0xA);
        t = (TILE_1 *)sp->unk_18;
        sp->unk_18 = (u8 *)(t + 1);
        sp->unk_C0 = RotTransPers((SVECTOR *)sp, (long *)&t->x0, (long *)&sp->unk_90, (long *)&sp->unk_94);
        if ((u32)sp->unk_C0 < 0x1E0)
        {
            *(u32 *)&t->r0 = *(u32 *)(p + 0x8);
            t->r0 = t->r0 * *(s16 *)(p + 0x32) / 0x100;
            t->g0 = t->g0 * *(s16 *)(p + 0x32) / 0x100;
            t->b0 = t->b0 * *(s16 *)(p + 0x32) / 0x100;
            setTile1(t);
            setSemiTrans(t, 1);
            addPrim(sp->unk_20 + sp->unk_C0 * 4, t);
            dm = (DR_MODE *)sp->unk_18;
            sp->unk_18 = (u8 *)(dm + 1);
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim(sp->unk_20 + sp->unk_C0 * 4, dm);
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
        v = n->unk_08;
    }
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)sp->unk_18;
    return 0;
}

/* A random sign: rand() & 1, with the zero case turned into -1. 12 words,
   0 differing. ONE LOCAL CARRIES BOTH VALUES, not two `return's: the target
   reuses the `andi' result on the taken path and only materialises
   `addiu $v0, $zero, -0x1' on the fall-through. As
   `if ((rand() & 1) == 0) return -1; return 1;' it is 12 words and 4
   differing -- the taken path gets its own `li 1'. 0x80069EF8 is `rand' in
   splat/common_syms.txt, so the call needs no declaration.
   raw 1 == relocdump's 1, the R_MIPS_26 on rand. */
s32 func_s39_8002512C(void)
{
    s32 r;

    r = rand() & 1;
    if (r == 0)
    {
        r = -1;
    }
    return r;
}

/* One frame of the 0x211 spark func_s37_80024FA0 spawns: pin D_800266BC to 1,
   and while the mover's +0xA is still below the ground height func_800BCB04
   reports two units above it, climb +0x8 by 0x20000 plus a fresh
   rand() & 0xFFF; the payload's +0x32 countdown falls by 8 a frame and raises
   the node's redraw bit and D_800814A0's at zero. 51 words, 0 differing.

   THE THREE ARGUMENT LOADS ARE THREE LOCALS, ASSIGNED BEFORE THE D_800266BC
   STORE, IN THE ORDER +0xA, +0x2, +0x6. Written with the loads inside the
   call it is 51 words and 6 differing, every row the `li 1' / `sh' pair and
   the three `lhu's trading places: gcc 2.7.2 cannot disambiguate the
   `mem:HI (lo_sum D_800266BC)' store from `mem:HI ($s0 + 10)', so each
   argument load carries the store in its dependency list, and calls.c emits
   a call's argument register loads at the very END of its expansion -- the
   only way to get them above the store is to evaluate them in an earlier
   statement. The shape is csrc/ovl_dng_s18.c's func_s18_80024FF0, which
   documents it for the 48-word relative of this family; the bearing test
   itself is csrc/ovl_dungeon_800CABA8.c's func_800CAED0 (67 words) with a
   one-axis rand() climb in place of its three-axis glide and 8 for its 4.
   raw 7 == relocdump's 7: 2 on D_800266BC, 3 on D_800814A0, 2 R_MIPS_26. */
void func_s39_8002515C(u8 *p, UnkVec *v)
{
    s32 x;
    s32 y;
    s32 z;
    s16 r;

    z = *(u16 *)((u8 *)v + 0xA);
    x = *(u16 *)((u8 *)v + 0x2);
    y = *(u16 *)((u8 *)v + 0x6);
    D_800266BC = 1;
    r = func_800BCB04(x, y, z + 2);
    if (*(s16 *)((u8 *)v + 0xA) < r)
    {
        v->unk_08 += 0x20000 + (rand() & 0xFFF);
    }
    if ((*(s16 *)(p + 0x32) -= 8) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* A 0x211 spawner: seed the new node's mover from the parent `a`'s, jitter
   each axis by a fresh rand() & 0x1F and the caller's own offset
   less 0x10, then park func_s39_8002515C as the step and
   func_s39_80024EDC as the draw, with `b` at the payload's +0x14, `d` at
   +0x32 and `c` at +0x8.  72 words, 0 differing.  The twin is
   csrc/ovl_dungeon_800D50FC.c's func_800D6AD4 -- the same 0x211 spawner
   without the jitter.

   THE THREE STACK OFFSETS ARE `s16` AND THE SUBTRACTION WEARS AN `(s16)`
   CAST, and both halves of that are load-bearing:

   * `s32 dx/dy/dz` is 66 words and 71 differing.  An `s32` stack parameter
     keeps its incoming MEM as its rtl and is rematerialised with a
     `lw 0x48($sp)` at its single use; the promoted `s16` goes through a
     pseudo, which register allocation then parks in $s2/$s3/$s4.  The six
     missing words are those three registers' save/restore pairs.  (Same
     mechanism, opposite sign, as func_800D6AD4's own note.)
   * `s16` with a bare `(dx - 0x10)` is 74 words and 20 aligned differences:
     fold's associate step splits `(X + jitter) + (dx + -0x10)` into
     `(X + jitter + dx) + -0x10` and the `addiu` lands on the running sum
     instead of on the parameter.  The NOP_EXPR the cast leaves blocks that
     split, which is the whole of the remaining 20 rows -- with it the
     `andi` falls into the `lhu`'s load-delay slot and the destination's
     `lw 0x8($s0)` moves ahead of the first `addu` on its own. */
void func_s39_80025228(UnkNode *a, s16 b, u32 c, s16 d, s16 dx, s16 dy, s16 dz)
{
    UnkNode *n;
    u8 *p;

    n = func_8003FD64(0x211, a);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_s39_8002515C;
        *(s16 *)((u8 *)n->unk_08 + 0x2) =
            *(u16 *)((u8 *)a->unk_08 + 0x2) + (rand() & 0x1F) + (s16)(dx - 0x10);
        *(s16 *)((u8 *)n->unk_08 + 0x6) =
            *(u16 *)((u8 *)a->unk_08 + 0x6) + (rand() & 0x1F) + (s16)(dy - 0x10);
        *(s16 *)((u8 *)n->unk_08 + 0xA) =
            *(u16 *)((u8 *)a->unk_08 + 0xA) + (rand() & 0x1F) + (s16)(dz - 0x10);
        p = (u8 *)n + 0x20;
        *(s16 *)(p + 0x14) = b;
        *(s16 *)(p + 0x32) = d;
        func_8004491C(n, (u32)func_s39_80024EDC);
        *(u32 *)(p + 0x8) = c;
    }
}

/* Spend 8 of the payload's +0x32 life counter, raise the engine's D_800266BC
   tick, and when the counter runs out set the 0x8000 kill bit in the node's
   -0x2 flags and in D_800814A0.  20 words, 0 differing.  The shape is
   func_800999D4 (csrc/ovl_dungeon.c) plus the D_800266BC store.

   THE DECREMENT MUST BE READ INTO AN `s16` LOCAL *BEFORE* THE D_800266BC
   STORE.  Every folded spelling -- `if ((*(s16 *)(p + 0x32) -= 8) <= 0)`
   with the store first, the early-return form, the counter behind a
   `s16 *` local, a `do { } while (0)` around the store, and the
   decrement/test split into two statements -- is 20 words and 11 differing,
   and the same local written AFTER the store is 11 too.  The eleven rows are
   one allocation: with the load after the store, the constant 1 is the only
   block-local quantity alive over $v0, so local-alloc hands it $v0 and
   global-alloc then gives `p` its incoming $a0; reading the counter first
   keeps $v0/$v1 busy across the constant's range, so the constant takes $a0
   and `p` is copied to $a1 by the target's entry `addu`.  That also buys the
   schedule: `addiu $a0, $zero, 1` fills the `lhu`'s load-delay slot, where
   the store-first forms spend a `nop` there.  Hoisting the result into an
   `s32` instead loses the `sll 16`/`bgtz` pair: 19 words, 19 differing.
   THIS COPY'S OWN CONSTANT: 0x32 -> 0x2 at all 2 sites, -0x8 -> -0x1.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_s39_80025348(u8 *p)
{
    s16 t;

    t = *(s16 *)(p + 0x2) - 1;
    D_800266BC = 1;
    *(s16 *)(p + 0x2) = t;
    if (t <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The state 0/1 frame of the banked actor drawn by func_s39_80024CD4: copy
   this bank's 8-byte draw RECT D_s39_80024004 to the stack, pin D_800266BC,
   fade the slot's greys as `n * 128 / limit' and push its scale pair out by
   0x50, wrap the +0x98 heading by 0x1000 after taking 0x28 off it, refill the
   0x60-byte strip at +0x38 with 0x46 while the counter is still under 0x32,
   and on state 0 or 1 draw through func_s39_80024CD4 at the RECT's own centre
   and reap the node when +0x4 reaches +0x2.  125 words, 0 differing,
   0 aligned differences.

   NO TWIN AT ANY RATIO; the donors are the two landed in-unit siblings
   func_s39_8002515C and func_s39_8002558C, which dngcallee named off the
   D_800266BC / D_800814A0 callee set, plus csrc/ovl_dng_b01.c's
   func_b01_801708E8 for the grey chain.  func_s39_80024CD4 landing an hour
   earlier in this same file is what fixed the six-argument call.

   THE 0x60-BYTE FILL COUNTS UP.  `for (i = 0; i < 0x60; i++)' is the target;
   written DESCENDING -- which is what the emitted loop looks like, a counter
   from 0x5F and a pointer walked down -- it is 124 words and 4 aligned
   differences.  loop.c reverses the ascending loop in `check_dbra_loop', and
   a reversed biv is the one case where loop.c:3996 reduces an address giv
   whose benefit is 0 anyway, which is where the target's separate
   `addiu $v0, $v0, -0x1' pointer and its `addiu $v0, $s0, 0x5F' preheader
   init come from.  Written descending the giv is never reduced and the
   address is an `addu' recomputed inside the loop.  The init ORDER is the
   tell: the 0x46 movable lands before the giv's init and after the source
   counter's.

   `w = *(u16 *)p;' IS HOISTED ABOVE THE SWITCH AND THE `+ 1' STAYS IN THE
   ARM.  `w = *(u16 *)p + 1;' with `*(s16 *)p = w;' is 126 words and 3 aligned
   differences and `(*(u16 *)p)++;' left inside case 0 is 126 and 7.  With the
   add in the arm the pre-dispatch block is one insn shorter and sched1 puts
   the `lh' that feeds the `beqz' first instead of last; both rejected forms
   spend the saved word on a `nop' in the load-delay slot before the branch.

   A `switch', NOT `if' / `else if': the chain is 124 words and 10 aligned
   differences, because the switch lays case 0's block out AFTER the `j' to
   the default arm and the `if' makes it the fall-through.

   TWO LOCALS FOR THE TWO ARMS' QUOTIENTS.  One shared local is 116 words and
   28 aligned differences: the arms become identical and jump2 cross-joins the
   0x1C/0x1E bumps and the grey triple into one copy, where the target has
   them twice.

   The two loads before the `D_800266BC = 1' store: store first is 126 words
   and 5 aligned differences, the same fact and the same price as
   func_s39_8002558C's.

   MEASURED AND FREE, so it is NOT the reason this lands: `a * 128 / b' in
   place of `(a << 7) / b' (125 words, 0 differing -- the power-of-two
   multiply is the same tree, reproducing b01's finding).

   THE RECT COPY IS A BYTE-ALIGNED STRUCT.  `UnkDngS39Blk8 area =
   D_s39_80024004;' is what gives the target's `lwl'/`lwr' + `swl'/`swr'
   unaligned word moves out of a symbol that is in fact 4-aligned; the
   declared alignment, not the address, is what picks them.
   raw 10 == relocdump's 10: 2 on D_s39_80024004, 2 on D_800266BC, 3 on
   D_800814A0, 1 R_MIPS_26 on func_s39_80024CD4 and 2 on .text for the two
   `j's.  THE SYMBOL IS D_s39_80024004 AND NOT D_s39_8002400C -- the sibling
   twelve listings down loads the other one, both are 8-byte RECTs four bytes
   apart, and the relocation COUNT is identical, so neither ovlverify nor
   --raw can tell them apart. */
void func_s39_80025398(u8 *p, UnkVec *v, u8 *q)
{
    UnkDngS39Blk8 area;
    s16 pos[2];
    s32 a;
    s32 b;
    s32 c;
    s32 t;
    s32 u;
    s32 h;
    s32 st;
    s32 w;
    s32 i;

    area = D_s39_80024004;
    a = *(s16 *)(p + 0x4);
    b = *(s16 *)(p + 0xA);
    D_800266BC = 1;
    if (a < b)
    {
        t = (a << 7) / b;
        *(s16 *)(q + 0x1C) = *(u16 *)(q + 0x1C) + 0x50;
        *(s16 *)(q + 0x1E) = *(u16 *)(q + 0x1E) + 0x50;
        q[0xC] = q[0xD] = q[0xE] = t;
    }
    else
    {
        c = *(s16 *)(p + 0x2);
        u = ((c - a) << 7) / (c - b);
        *(s16 *)(q + 0x1C) = *(u16 *)(q + 0x1C) + 0x50;
        *(s16 *)(q + 0x1E) = *(u16 *)(q + 0x1E) + 0x50;
        q[0xC] = q[0xD] = q[0xE] = u;
    }
    h = *(u16 *)(p + 0x98);
    *(s16 *)(p + 0x98) = h - 0x28;
    if ((s16)(h - 0x28) < 0)
    {
        *(s16 *)(p + 0x98) = h - 0x28 + 0x1000;
    }
    if (*(s16 *)(p + 0x4) < 0x32)
    {
        for (i = 0; i < 0x60; i++)
        {
            p[i + 0x38] = 0x46;
        }
    }
    st = *(s16 *)p;
    *(s16 *)(p + 0x9A) = 0x64;
    w = *(u16 *)p;
    switch (st)
    {
    case 0:
        *(s16 *)p = w + 1;
        *(u16 *)(q + 0x14) &= 0xFF7F;
        break;
    case 1:
        break;
    default:
        return;
    }
    pos[0] = *(u16 *)&area.b[0] + ((s16)(*(u16 *)&area.b[4]) >> 1);
    pos[1] = *(u16 *)&area.b[2] + 0x3C;
    func_s39_80024CD4(p, *(u8 **)(p + 0x34), (s32 *)&area, (s32 *)pos, 1, 1);
    if ((s16)(++*(u16 *)(p + 0x4)) == *(s16 *)(p + 0x2))
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* One frame of the simple grey fade: pin D_800266BC, set the slot's three
   greys from the +0x4 frame counter -- rising as `n * 96 / limit' while it is
   under the +0xA threshold and falling as the complement against +0x2 after
   it -- then bump the counter and raise the 0x8000 kill bit in the node's
   -0x2 and in D_800814A0 when it reaches the +0x2 limit.  47 words,
   0 differing, 0 aligned differences.

   NO TWIN AT ANY RATIO.  Built from two donors, neither of them a shape
   match: the in-unit landed sibling func_s39_8002515C for the spellings, and
   csrc/ovl_dng_b01.c's func_b01_801708E8 for the grey chain.

   `s32 a/b/c', NOT `s16': as `s16' it is 51 words and 22 aligned
   differences, because an HImode local is loaded `lhu' and then sign-extended
   `sll 16'/`sra 16' at every int use, where the target's `lh' loads straight
   into an SImode pseudo.  func_s39_8002515C declares the same three loads
   `s32' and that is where this came from.

   THE TWO LOADS GO BEFORE THE `D_800266BC = 1' STORE, which is
   func_s39_8002515C's documented fact and HOLDS here: the store first is 48
   words and 5 aligned differences (6 on the sibling, same mechanism -- gcc
   cannot disambiguate the `mem:HI (lo_sum D_800266BC)' store from
   `mem:HI ($a3 + 4)').

   THE CHAIN GOES INSIDE EACH ARM WITH THE QUOTIENT INLINE, not into one
   local with the chain after the `if': one local `t' is 47 words and 6
   aligned differences, every row $v1 where the target has $v0, because a
   local set in both arms is not a single-set pseudo and loses
   adjust_priority's `birthing_insn_p' boost.  Written per arm the two
   quotients are two single-set pseudos, they land in the same register, and
   jump2 cross-joins the three stores for free -- the target's one copy of
   `sb 0xE' with reorg stealing it into the arm's delay slot.

   `q[0xC] = q[0xD] = q[0xE] = ...' (inner lvalue first), which is b01's
   measured fact: reversed to `q[0xE] = q[0xD] = q[0xC] = ...' it is 50 words
   and 4 aligned differences.
   raw 6 == relocdump's 6: 2 on D_800266BC, 3 on D_800814A0 and 1 on .text
   for the first arm's own `j'. */
void func_s39_8002558C(u8 *p, UnkVec *v, u8 *q)
{
    s32 a;
    s32 b;
    s32 c;

    a = *(s16 *)(p + 0x4);
    b = *(s16 *)(p + 0xA);
    D_800266BC = 1;
    if (a < b)
    {
        q[0xC] = q[0xD] = q[0xE] = a * 96 / b;
    }
    else
    {
        c = *(s16 *)(p + 0x2);
        q[0xC] = q[0xD] = q[0xE] = (c - a) * 96 / (c - b);
    }
    if ((s16)(++*(u16 *)(p + 0x4)) >= *(s16 *)(p + 0x2))
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The state 0/1 frame of the other banked actor drawn by func_s39_80024CD4,
   the same shape as func_s39_80025398 with its own RECT D_s39_8002400C: step
   the +0x38 strip up by one a byte at a time while the counter is under 0x32
   and down by one after that, ramp the greys as a two-sided `n * 6' fade on
   +0x2, advance +0x98 by 0xC8 and +0x9A by 4, seed the caller's mover from
   the owner parked at +0x2C, and on state 0 or 1 borrow the owner slot's
   scale pair at 0x1000 across the draw and put it back.  185 words,
   0 differing, 0 aligned differences.

   NO TWIN AT ANY RATIO; donors as for func_s39_80025398, which is this
   body's real source -- it landed first in this same file and every spelling
   below except the `addu' carried over to the first compile.

   `(p + i)[0x38]' AND NOT `p[i + 0x38]' IN BOTH STRIP LOOPS.  The plain index
   form is 185 words and 4 aligned differences, all four rows the loops' own
   `addu' with its two operands exchanged.  Neither loop is strength-reduced
   here -- both count up, neither biv is reversed, and the address giv's
   benefit is 0 -- so the address is recomputed in the loop from the giv
   expression, and `(p + i)' is what makes `pointer_int_sum' put the POINTER
   first.  `p[i + 0x38]' associates the constant into the index and the sum
   comes out `addu $v0, $a0, $s3' where the target has `addu $v0, $s3, $a0'.
   Note the contrast with func_s39_80025398, whose loop IS reduced and where
   the same two spellings therefore measure the same.

   THE q+0x1E STORE RE-READS THE SLOT.  `*(s16 *)(q + 0x1E) = sy;' with the
   value already in a callee-saved register is 184 words and 8 aligned
   differences.  The `sh $s0, 0x1C($a3)' store two lines above invalidates
   cse's copy of `s + 0x1E' -- q and s are unrelated pointers -- so the
   target reloads it, and the register form loses that word.  The 0x1C store
   two lines up has no store before it and does reuse its register, which is
   why the two look inconsistent in the listing.

   THE q+0x14 MASK AND THE OR ARE TWO STATEMENTS: as one expression it is 182
   words and 5 aligned differences.

   `*(s16 *)(s + 0x1C) = *(s16 *)(s + 0x1E) = 0x1000;' -- inner lvalue first,
   so 0x1E is stored before 0x1C.  Reversed it is 185 words and 2 aligned
   differences.  MEASURED AND FREE: the same pair written as two separate
   statements in that order, 185 words and 0 differing, so the chain is a
   style choice and only the ORDER is a fact.

   MEASURED AND FREE, and THE CONTRAST WITH func_s39_80025398 IS THE POINT:
   `(*(u16 *)p)++;' left inside case 0 instead of the hoisted
   `w = *(u16 *)p;' is 185 words and 0 differing HERE, where the same change
   costs func_s39_80025398 a word and 7 aligned differences.  The hoist buys
   nothing without the `sh 0x9A' store sitting in the pre-dispatch block and
   competing with the `lh' for the schedule.  A twin's statement-order fact
   priced on one body is worth re-pricing on the next even inside one unit.

   THE `D_800266BC = 1' STORE COMES FIRST HERE, before the +0x98 read -- the
   opposite of func_s39_8002558C's and func_s39_80025398's order, and it
   matches, because the loads it would be hoisted above are not call
   arguments and carry no dependency on it.
   raw 11 == relocdump's 11: 2 on D_s39_8002400C, 2 on D_800266BC, 3 on
   D_800814A0, 1 R_MIPS_26 on func_s39_80024CD4 and 3 on .text.
   D_s39_8002400C, not D_s39_80024004 -- see func_s39_80025398's note. */
void func_s39_80025648(u8 *p, u8 *b, u8 *q)
{
    UnkDngS39Blk8 area;
    s16 pos[2];
    u8 *m;
    u8 *r;
    u8 *s;
    s32 a;
    s32 i;
    s32 st;
    s32 w;
    s32 sx;
    s32 sy;

    area = D_s39_8002400C;
    D_800266BC = 1;
    *(s16 *)(p + 0x98) = *(u16 *)(p + 0x98) + 0xC8;
    if (*(s16 *)(p + 0x2) < 0x32)
    {
        for (i = 0; i < 0x60; i++)
        {
            (p + i)[0x38]++;
        }
    }
    else
    {
        for (i = 0; i < 0x60; i++)
        {
            if ((p + i)[0x38] != 0)
            {
                (p + i)[0x38]--;
            }
        }
    }
    a = *(s16 *)(p + 0x2);
    if (a < 0x15)
    {
        q[0xC] = q[0xD] = q[0xE] = a * 6 - 0x79;
    }
    else if (a >= 0x50)
    {
        q[0xC] = q[0xD] = q[0xE] = (0x64 - a) * 6 - 0x80;
    }
    *(s16 *)(p + 0x9A) = *(u16 *)(p + 0x9A) + 0x4;
    m = *(u8 **)(p + 0x2C);
    r = *(u8 **)(m - 0x18);
    s = *(u8 **)(m - 0x14);
    *(u32 *)b = *(u32 *)r;
    *(u32 *)(b + 0x4) = *(u32 *)(r + 0x4);
    *(u32 *)(b + 0x8) = *(u32 *)(r + 0x8);
    st = *(s16 *)p;
    w = *(u16 *)p;
    switch (st)
    {
    case 0:
        *(s16 *)p = w + 1;
        *(u16 *)(q + 0x14) &= 0xFF7F;
        *(u16 *)(q + 0x14) |= *(u16 *)(s + 0x14) & 0xC;
        *(u16 *)(q + 0x10) = *(u16 *)(s + 0x10);
        q[0xC] = s[0xC];
        q[0xD] = s[0xD];
        q[0xE] = s[0xE];
        *(u16 *)(s + 0x14) |= 0x80;
        break;
    case 1:
        break;
    default:
        return;
    }
    pos[0] = *(u16 *)&area.b[0] + ((s16)(*(u16 *)&area.b[4]) >> 1);
    pos[1] = *(u16 *)&area.b[2] + 0x48;
    sx = *(u16 *)(s + 0x1C);
    sy = *(u16 *)(s + 0x1E);
    *(s16 *)(q + 0x1C) = sx;
    *(s16 *)(q + 0x1E) = *(u16 *)(s + 0x1E);
    *(s16 *)(s + 0x1C) = *(s16 *)(s + 0x1E) = 0x1000;
    func_s39_80024CD4(p, *(u8 **)(p + 0x2C), (s32 *)&area, (s32 *)pos, 1, 1);
    *(s16 *)(s + 0x1C) = sx;
    *(s16 *)(s + 0x1E) = sy;
    if ((s16)(++*(u16 *)(p + 0x2)) >= 0x65)
    {
        *(s16 *)(p + 0x2) = 0;
        (*(u16 *)p)++;
        *(u16 *)(s + 0x14) &= 0xFF7F;
        *(s16 *)(*(u8 **)(p + 0x30) + 0x9C) = 1;
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s32 D_8008346C;
extern u8 D_80026674[];
extern u8 D_80026680[];
extern u8 D_80026698[];
extern u8 D_800266A4[];
extern u8 D_80045340[];
extern u8 D_800DDC40[];
extern u8 D_800E3D68;
extern u8 D_s39_80024014[];
extern u8 D_s39_80026668[];
UnkNode *func_8003FC64(s32);
s32 func_8004491C(UnkNode *, u32);
s32 func_8009D218(u8 *, s32, u8 *);
s32 func_800A4778(u16, u16, s16, s32);
s32 func_800A56E0(s32);
s32 func_800A6D30(void);
s32 func_800C8A3C(u8 *, s16, s16);
u8 *func_8003DF74(u8 *, UnkSlot *, s16 *, s16);
void func_800B835C(u8 *, s32 *, s32, s32);
void func_s39_8002592C(u8 *p, UnkVec *v, u8 *c);

/* This bank's nine-state boss/event driver: state 0 dresses the caller's
   slot and the D_800266A4 prim, state 1 reads the owner's bone through
   func_8003DF74 and sets up the glide, state 2 sprays eight 0x211 sparks a
   frame while walking the mover down and spawns the two 0x212 followers at
   arrival, state 3 spawns the func_s39_80025648 actor, state 4 throws four
   more spawns with rand()-jittered velocities and then calls func_8009D218
   / func_800C8A3C, states 5, 6 and 8 run the teardown.  847 words,
   0 differing, 0 aligned differences.  The donor is the landed
   func_s38_80024FA4 (csrc/ovl_dng_s38.c, 627 words); dngtwin found nothing
   at 0.70 and dngcallee named s38 alone at 17 of 24 symbols.

   THE v+0xA GROUP IS A STORE IN EACH ARM, NOT ONE STORE AFTER THE MERGE,
   and that is the whole of the last two words.  Written the s38 way --
   `yv' assigned in both arms and stored once at the merge -- this body is
   847 words and 2 ALIGNED DIFFERENCES, the two loads at 80025B8C/80025B90
   transposed:

     target   lhu $v0,0xA($fp)   lhu $v1,0x24($sp)
     built    lhu $v1,0x24($sp)  lhu $v0,0xA($fp)

   It is NOT a scheduling tie (sched.py shows sched2 emitting that block in
   RTL order untouched); it is local-alloc.  `block_alloc' combines an
   insn's destination with a source that dies in it, so when the sum IS
   stored in the same block the {v-side load, sum} pair is ONE quantity --
   4 refs over a 3-insn span = 106666 against the out[] load's 2 refs over
   1 insn = 40000 -- and the v-side load wins $v0 and is born first.  That
   is exactly what the v+0x2 and v+0x6 groups above do, and the target's
   third group has the same shape.  With the merged store `yv' outlives the
   block, is a global allocno, cannot be tied, and the two bare loads are
   then priced alone: the SECOND-BORN always wins, so the registers and the
   order cannot both be right.  Naming the sum in a local does not help --
   combine folds `kv = A + B; yv = kv;' back into `yv = A + B'.
   jump2 cross-joins the two arms' stores into the one `sh $v0, 0xA($fp)'
   at .Ls39_80025BA0, which is why the listing shows a single store.

   `o++; o--;' IS A DEVICE AND IT IS LOAD-BEARING -- DO NOT DELETE IT.  The
   two-store spelling costs one extra `v' reference, and that one reference
   inverts the two callee-saved pointers.  From the .lreg dump without the
   pair: v is 33 refs / 756 insns -> 165/756 = 2182 and o is 24 / 442 ->
   96/442 = 2171, so global.c's `allocno_compare' allocates v first, v takes
   $s7 and o is pushed to $fp -- 847 words and 58 rows, every one of them
   that swap and nothing else.  The cancelled pair takes o to 28 refs / 443
   -> 2528, the `;; 32 regs to allocate:' line moves 86 ahead of 81, and the
   body is 0.  combine cancels the two `addiu's so the word count never
   moves (847 with and without), while flow keeps all four references.
   Device-free alternatives priced on THIS body: `o = *(u8 **)p' moved below
   the table copy is 847 words / 59 rows (it only reaches o 441 -> 2176,
   still under v, and costs a row); `*(s16 *)(p + 0x8A)' moved above the
   v->unk_0C/10/14 group does flip the allocation but is 848 WORDS / 26
   rows.  There is no free reference to add to `o' by a statement split --
   its only set is a memory load -- and no free `v' reference to remove.

   THREE WORD-COUNT SPELLINGS, each measured as a single ablation:
   * `(D_800DDC40[...] << 15)', NOT `(D_800DDC40[...] >> 1) << 16'.  The
     shift pair is `srl 1' + `sll 16' = 2 words where the target has one
     `sll $v1, $v1, 15', and gcc will not fuse them because the operand is a
     zero-extended QImode and bit 0 survives `<< 15' but not `>> 1 << 16' --
     the two spellings are DIFFERENT VALUES.  s38 writes the `>> 1 << 16'
     form at its own site and it does not transfer.  Worth 1 word.
   * case 4's `*(u8 **)(*(u8 **)(o + 0x60) - 0x14)' must go through `x'.
     Inline at both the +0x1C and the +0x1E store it is 4 words of re-loads,
     because the `*(s16 *)(r + 0x1C)' store between them is through a
     pointer gcc cannot disambiguate from `o + 0x60'.
   * the 0x1A wrap goes through `y' with ONE store after the if/else, and
     the load is SPLIT from the `y += 0x400'.  Two stores re-read
     `*(u16 *)(c + 0x1A)' and give `sh' + `andi 0xffff' + `sltiu 0x1001'
     where the target has a bare signed `slti $v0, $v1, 0x1001' on the
     unstored sum; as one expression the load and the add are two
     quantities, `lhu $a0' / `addiu $v1,$a0' for the target's `lhu $v1' /
     `addiu $v1,$v1'.

   Also load-bearing: case 4 re-reads `r = (u8 *)n3->unk_0C' after the
   rand() / func_s39_8002512C calls (without it `r' spans calls, wants a
   tenth callee-saved register and spills `v', which is a 0x80 frame against
   the target's 0x78), and case 1's `c[0xD] = 0xE0' sits BELOW the
   `*(u16 *)(c + 0x14) |= 0xC'.

   THE JUMP TABLE'S ARM ORDER, established with a standalone
   `tools/cdkgcc -O2 -G0 -Iinclude -Ipsyq/include -Icsrc -S': jtbl_s39_
   80024038, 9 words = 9 cases + 0 pad, bound `sltiu $v0, $v1, 0x9' with no
   minval subtraction, and exactly ONE .rdata object with zero `$LC' pools.
   The table is $L134 $L135 $L146 $L168 $L177 $L186 $L188 $L133 $L190, whose
   emitted addresses run 0 < 1 < 2 < 3 < 4 < 5 < 6 < 8 < 7 with case 7's
   entry ($L133) pointing at the FUNCTION EPILOGUE.  So there is no
   `default:' and no `case 7:' label, case 7 falls out of the switch, and
   the eight real arms are written 0,1,2,3,4,5,6,8 in ascending order, which
   is the listing's address order.  Case 0 falls through into case 1, and
   cases 4 and 5 share a two-store tail that jump2 cross-joins at
   .Ls39_80026588, so both arms spell it out.

   s38's own facts re-measured and holding here: the table copy before
   `n'/`m', case 0's +0xA bump as `((s16 *)p)[0x5]', `z' for m+0xA assigned
   after the +0x6 store, the 0x8000 gate with the out[] arm as the `then',
   `k' for o+0x88 in the t == NULL arm, case 1's +0xA store before the +0x88
   store, the 0x7B gate as `<= 0' with the integrate block as the ELSE, and
   case 4's argument as the two locals `j' and `h'.  0x80069EF8 is `rand' in
   splat/common_syms.txt.  No rodata object is hand-placed and no landed
   prototype is changed by this body. */
void func_s39_8002592C(u8 *p, UnkVec *v, u8 *c)
{
    u16 out[3];
    s32 arr[2];
    UnkDngS58Rec tbl[8];
    UnkNode *n;
    UnkNode *n2;
    UnkNode *n3;
    u8 *o;
    u8 *m;
    u8 *e;
    u8 *t;
    u8 *u;
    u8 *q;
    u8 *r;
    u8 *w;
    u8 *x;
    s32 i;
    s32 k;
    s32 z;
    s32 j;
    s32 h;
    s32 y;

    o = *(u8 **)p;
    /* DEVICE: a reference bump, two references and no words. See the header --
       it inverts which of the two callee-saved pointers allocno_compare takes
       first (o 24 refs/442 -> 28/443, which moves it ahead of v), and combine
       cancels both addiu so the word count never changes. Device-free
       alternatives are priced in the header and all insufficient. */
    o++;
    o--;
    *(UnkDngS58Blk32 *)tbl = *(UnkDngS58Blk32 *)D_s39_80024014;
    n = (UnkNode *)(o - 0x20);
    m = (u8 *)n->unk_08;
    switch (*(s16 *)(p + 0xA))
    {
    case 0:
        *(u32 *)(c + 0xC) = 0x808080;
        *(UnkDngS58Name12 *)(p + 0xA2) = *(UnkDngS58Name12 *)D_80026698;
        *(u32 *)(c + 0x8) = (u32)(p + 0xA2);
        *(s16 *)(p + 0x7E) = (((u16 *)o)[0x15] >> 9) & 0x7;
        D_800266A4[0x10] = 0x80;
        D_800266A4[0x11] = 0x80;
        D_800266A4[0x12] = 0x80;
        D_800266A4[0x14] = 4;
        D_800266A4[0x15] = 4;
        D_800266A4[0x16] = 4;
        arr[0] = 0x1400340;
        arr[1] = 0x400040;
        func_800B835C(D_800266A4, arr, 1, 0);
        D_800266BC = 1;
        ((s16 *)p)[0x5] = ((u16 *)p)[0x5] + 1;
        /* fallthrough */
    case 1:
        if (func_8003DF74((u8 *)((UnkSlot *)n->unk_0C)->unk_08, (UnkSlot *)n->unk_0C, (s16 *)out, 0) ==
            NULL)
        {
            if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
            {
                break;
            }
        }
        *(s16 *)((u8 *)v + 0x2) = *(u16 *)(m + 0x2);
        *(s16 *)((u8 *)v + 0x6) = *(u16 *)(m + 0x6);
        z = *(u16 *)(m + 0xA);
        *(s16 *)((u8 *)v + 0xA) = z;
        if ((((UnkSlot *)n->unk_0C)->unk_14 & 0x8000) == 0)
        {
            *(s16 *)((u8 *)v + 0x2) = *(u16 *)((u8 *)v + 0x2) + out[0];
            *(s16 *)((u8 *)v + 0x6) = *(u16 *)((u8 *)v + 0x6) + out[1];
            *(s16 *)((u8 *)v + 0xA) = *(u16 *)((u8 *)v + 0xA) + out[2];
        }
        else
        {
            *(s16 *)((u8 *)v + 0xA) = z - 0x40;
        }
        if ((**(u16 **)(p + 0x4) & 0x80) == 0)
        {
            break;
        }
        if ((p[0x7A] & 0x4) == 0)
        {
            func_8004491C((UnkNode *)(p - 0x20), (u32)D_80045340);
            *(s16 *)(c + 0x10) = 0x20;
            c[0xE] = 0x20;
            c[0xC] = 0x20;
            *(u16 *)(c + 0x14) |= 0xC;
            c[0xD] = 0xE0;
            *(s16 *)(c + 0x1E) = 0x7D0;
            *(s16 *)(c + 0x1C) = 0x7D0;
            *(u16 *)(c + 0x14) &= 0xFFFC;
            p[0x7A] |= 0x4;
        }
        t = *(u8 **)(o + 0x60);
        if (t != NULL)
        {
            u = *(u8 **)(t - 0x18);
            *(s16 *)(p + 0x78) = *(u16 *)(u + 0xA) - (D_800DDC40[t[0x13]] >> 1);
            e = *(u8 **)(o - 0x14);
            p[0xBA] = e[0x24] + *(u8 *)&D_8006CCD8[*(s16 *)(p + 0x7E)];
            p[0xBB] = e[0x25] + *(u8 *)&D_8006CCE8[*(s16 *)(p + 0x7E)];
            p[0x7B] = __builtin_abs(*(s8 *)(o + 0x72) == e[0x24] ? *(s8 *)(o + 0x73) - e[0x25]
                                                                 : *(s8 *)(o + 0x72) - e[0x24]) *
                          2 -
                      1;
        }
        else
        {
            k = *(u16 *)(o + 0x88) - 0x50;
            p[0x7B] = 0x20;
            *(s16 *)(p + 0x78) = k;
        }
        v->unk_0C = tbl[*(s16 *)(p + 0x7E)].a << 16;
        v->unk_10 = tbl[*(s16 *)(p + 0x7E)].b << 16;
        v->unk_14 = ((*(s16 *)(p + 0x78) << 16) - v->unk_08) / *(s8 *)(p + 0x7B);
        *(s16 *)(p + 0x8A) = *(s8 *)(p + 0x7B) * *(s8 *)(p + 0x7B);
        *(s16 *)(p + 0x82) = 0;
        *(s16 *)(p + 0x90) = 0;
        *(s16 *)(p + 0x92) = 0;
        *(s16 *)(p + 0x94) = 5;
        *(s16 *)(p + 0x96) = 0xC8;
        *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        *(s16 *)(p + 0x88) = *(s8 *)(p + 0x7B);
        break;
    case 2:
        for (i = 0; i < 8; i++)
        {
            func_s39_80025228((UnkNode *)(p - 0x20), *(s16 *)(p + 0x7E), 0x40E020,
                              (rand() & 0xFF) | 0x80, 0, 0, 0);
        }
        if ((s16)func_800A4778(*(u16 *)((u8 *)v + 0x2), *(u16 *)((u8 *)v + 0x6),
                               *(s16 *)((u8 *)v + 0xA), *(s32 *)(o + 0x60)) != 0)
        {
            *(s16 *)(p + 0xA) = 8;
            *(s16 *)(p + 0x82) = 0;
            c[0xE] = 0;
            c[0xD] = 0;
            c[0xC] = 0;
            break;
        }
        y = *(u16 *)(c + 0x1A);
        y += 0x400;
        if (y > 0x1000)
        {
            y -= 0x1000;
        }
        *(s16 *)(c + 0x1A) = y;
        if (*(s16 *)(p + 0x90) == 0)
        {
            *(s16 *)(c + 0x1C) = *(u16 *)(c + 0x1C) + *(u16 *)(p + 0x96);
            *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) + *(u16 *)(p + 0x96);
        }
        else
        {
            *(s16 *)(c + 0x1C) = *(u16 *)(c + 0x1C) - *(u16 *)(p + 0x96);
            *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) - *(u16 *)(p + 0x96);
        }
        *(s16 *)(p + 0x92) = *(u16 *)(p + 0x92) + 1;
        if (*(s16 *)(p + 0x92) >= *(s16 *)(p + 0x94))
        {
            *(s16 *)(p + 0x92) = 0;
            *(s16 *)(p + 0x90) = *(u16 *)(p + 0x90) ^ 1;
        }
        p[0x7B] = p[0x7B] - 1;
        if (*(s8 *)(p + 0x7B) <= 0)
        {
            if (*(u8 **)(o + 0x60) != NULL)
            {
                *(s16 *)(p + 0xA) = 3;
                *(s16 *)(p + 0x82) = 0;
                u = *(u8 **)(*(u8 **)(o + 0x60) - 0x18);
                *(s16 *)((u8 *)v + 0x2) = *(u16 *)(u + 0x2);
                *(s16 *)((u8 *)v + 0x6) = *(u16 *)(u + 0x6);
                *(s16 *)((u8 *)v + 0xA) =
                    *(u16 *)(u + 0xA) - D_800DDC40[(*(u8 **)(o + 0x60))[0x13]];
                func_800A56E0(0x300);
                n2 = func_8003FC64(0x212);
                if (n2 != NULL)
                {
                    *(s16 *)((u8 *)n2 + 0x22) = 0x78;
                    n2->unk_10 = (u32)func_s39_80025348;
                    func_8004491C(n2, (u32)D_80045340);
                    r = (u8 *)n2->unk_0C;
                    *(u16 *)(r + 0x14) |= 0xC;
                    *(s16 *)(r + 0x10) = 0;
                    *(s16 *)(r + 0x6) = 0;
                    *(u16 *)(r + 0x14) |= 0x80;
                    u = *(u8 **)(*(u8 **)(o + 0x60) - 0x18);
                    w = (u8 *)n2->unk_08;
                    *(s32 *)(w + 0x0) = *(s32 *)(u + 0x0);
                    *(s32 *)(w + 0x4) = *(s32 *)(u + 0x4);
                    *(s32 *)(w + 0x8) = *(s32 *)(u + 0x8);
                    r = (u8 *)n2->unk_0C;
                    *(s16 *)(r + 0x1E) = 0x1000;
                    *(s16 *)(r + 0x1C) = 0x1000;
                    r[0xE] = 0x80;
                    r[0xD] = 0x80;
                    r[0xC] = 0x80;
                    *(UnkDngS58Name12 *)((u8 *)n2 + 0x3A) = *(UnkDngS58Name12 *)D_80026680;
                    *(u32 *)(r + 0x8) = (u32)((u8 *)n2 + 0x3A);
                }
                n3 = func_8003FC64(0x212);
                if (n3 != NULL)
                {
                    q = (u8 *)n3 + 0x20;
                    *(s16 *)(q + 0x2) = 0x50;
                    *(s16 *)(q + 0xA) = 0x14;
                    *(s16 *)(q + 0x4) = 0;
                    *(u32 *)(q + 0x28) = (u32)o;
                    *(u32 *)(q + 0x2C) = *(u32 *)(o + 0x60);
                    *(u32 *)(q + 0x30) = (u32)p;
                    *(u32 *)(q + 0x34) = (u32)((u8 *)n2 + 0x20);
                    for (i = 0; i < 0x60; i++)
                    {
                        q[0x38 + i] = 0;
                    }
                    *(s16 *)(q + 0x9A) = 0;
                    n3->unk_10 = (u32)func_s39_80025398;
                    func_8004491C(n3, (u32)D_80045340);
                    r = (u8 *)n3->unk_0C;
                    *(u16 *)(r + 0x14) = 0xC;
                    *(s16 *)(r + 0x10) = 0x60;
                    *(s16 *)(r + 0x6) = 6;
                    *(u16 *)(r + 0x14) |= 0x80;
                    w = (u8 *)n3->unk_08;
                    *(s32 *)(w + 0x0) = v->unk_00;
                    *(s32 *)(w + 0x4) = v->unk_04;
                    *(s32 *)(w + 0x8) = v->unk_08 + 0x400000;
                    r = (u8 *)n3->unk_0C;
                    *(s16 *)(r + 0x1C) = 0x2000;
                    *(s16 *)(r + 0x1E) = 0x1800;
                    r[0xE] = 0;
                    r[0xD] = 0;
                    r[0xC] = 0;
                    *(UnkDngS58Name12 *)(q + 0x1A) = *(UnkDngS58Name12 *)D_80026674;
                    *(u32 *)(r + 0x8) = (u32)(q + 0x1A);
                }
            }
            else
            {
                *(s16 *)(p + 0xA) = 8;
                *(s16 *)(p + 0x82) = 0;
            }
            c[0xE] = 0;
            c[0xD] = 0;
            c[0xC] = 0;
            *(s16 *)(c + 0x1E) = 0;
            *(s16 *)(c + 0x1C) = 0;
        }
        else
        {
            v->unk_00 += v->unk_0C;
            v->unk_04 += v->unk_10;
            v->unk_08 += v->unk_14;
        }
        break;
    case 3:
        *(s16 *)(p + 0x82) = *(u16 *)(p + 0x82) + 1;
        if (*(s16 *)(p + 0x82) == 4)
        {
            n3 = func_8003FC64(0x212);
            if (n3 != NULL)
            {
                q = (u8 *)n3 + 0x20;
                *(u32 *)(q + 0x28) = (u32)o;
                *(u32 *)(q + 0x2C) = *(u32 *)(o + 0x60);
                *(u32 *)(q + 0x30) = (u32)p;
                for (i = 0; i < 0x60; i++)
                {
                    q[0x38 + i] = 0;
                }
                *(s16 *)(q + 0x9A) = 0;
                n3->unk_10 = (u32)func_s39_80025648;
                func_8004491C(n3, (u32)D_80045340);
                r = (u8 *)n3->unk_0C;
                *(u16 *)(r + 0x14) &= 0xFFF3;
                *(s16 *)(r + 0x10) = 0x20;
                *(u16 *)(r + 0x14) |= 0x80;
                u = *(u8 **)(*(u8 **)(o + 0x60) - 0x18);
                w = (u8 *)n3->unk_08;
                *(s32 *)(w + 0x0) = *(s32 *)(u + 0x0);
                *(s32 *)(w + 0x4) = *(s32 *)(u + 0x4);
                *(s32 *)(w + 0x8) = *(s32 *)(u + 0x8);
                r = (u8 *)n3->unk_0C;
                *(s16 *)(r + 0x1E) = 0x1000;
                *(s16 *)(r + 0x1C) = 0x1000;
                r[0xE] = 0x80;
                r[0xD] = 0x80;
                r[0xC] = 0x80;
                *(UnkDngS58Name12 *)(q + 0x1A) = *(UnkDngS58Name12 *)D_s39_80026668;
                *(u32 *)(r + 0x8) = (u32)(q + 0x1A);
            }
        }
        if (*(s16 *)(p + 0x82) == 4)
        {
            *(s16 *)(p + 0xA) = 4;
            *(s16 *)(p + 0x82) = 0;
            *(s16 *)(p + 0x9C) = 0;
        }
        break;
    case 4:
        *(s16 *)(p + 0x82) = *(u16 *)(p + 0x82) + 1;
        if ((*(s16 *)(p + 0x82) & 3) == 0)
        {
            if (*(s16 *)(p + 0x82) < 0x50)
            {
                n3 = func_8003FC64(0x212);
                if (n3 != NULL)
                {
                    q = (u8 *)n3 + 0x20;
                    *(s16 *)(q + 0x2) = 0x14;
                    *(s16 *)(q + 0xA) = 0xA;
                    *(s16 *)(q + 0x4) = 0;
                    n3->unk_10 = (u32)func_s39_8002558C;
                    func_8004491C(n3, (u32)D_80045340);
                    r = (u8 *)n3->unk_0C;
                    *(s16 *)(r + 0x10) = 0x20;
                    *(u16 *)(r + 0x14) |= 0xC;
                    u = *(u8 **)(*(u8 **)(o + 0x60) - 0x18);
                    w = (u8 *)n3->unk_08;
                    *(s32 *)(w + 0x0) =
                        *(s32 *)(u + 0x0) + (((rand() & 0x1F) + 0x10) * func_s39_8002512C() << 16);
                    *(s32 *)(w + 0x4) =
                        *(s32 *)(u + 0x4) + (((rand() & 0x1F) + 0x10) * func_s39_8002512C() << 16);
                    *(s32 *)(w + 0x8) = *(s32 *)(u + 0x8) -
                                        (D_800DDC40[(*(u8 **)(o + 0x60))[0x13]] << 15) -
                                        ((rand() & 0x1F) << 16);
                    x = *(u8 **)(*(u8 **)(o + 0x60) - 0x14);
                    r = (u8 *)n3->unk_0C;
                    *(s16 *)(r + 0x1C) = *(u16 *)(x + 0x1C) >> 1;
                    *(s16 *)(r + 0x1E) = *(u16 *)(x + 0x1E) >> 1;
                    r[0xE] = 0;
                    r[0xD] = 0;
                    r[0xC] = 0;
                    *(UnkDngS58Name12 *)((u8 *)n3 + 0x3A) = *(UnkDngS58Name12 *)D_s39_80026668;
                    *(u32 *)(r + 0x8) = (u32)((u8 *)n3 + 0x3A);
                }
            }
        }
        if (*(s16 *)(p + 0x82) == 0x50)
        {
            if (func_8009D218(*(u8 **)(o + 0x60), 4, o) == 0)
            {
                j = (func_800A6D30() & 3) + 4;
                h = (p[0x9] >> 2) + j;
                func_800C8A3C(*(u8 **)(o + 0x60), D_800E3D68 == 0xFF ? 0xFF : 0x10, h);
            }
        }
        if (*(s16 *)(p + 0x82) >= 0x78)
        {
            *(s16 *)(p + 0x82) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 5:
        if (*(s16 *)(p + 0x9C) != 0)
        {
            *(s16 *)(p + 0x82) = 0;
            *(s16 *)(p + 0xA) = *(u16 *)(p + 0xA) + 1;
        }
        break;
    case 6:
        *(s16 *)(p + 0x82) = *(u16 *)(p + 0x82) + 1;
        if (*(s16 *)(p + 0x82) >= 0xB)
        {
            *(s16 *)(p + 0xA) = 8;
            *(s16 *)(p + 0x82) = 0x1E;
        }
        break;
    case 8:
        *(s16 *)(p + 0x82) = *(u16 *)(p + 0x82) + 1;
        if (*(s16 *)(p + 0x82) >= 0x1F)
        {
            ((s16 *)p)[0x41] = ((u16 *)p)[0x41] - 1;
            if (D_800266BC == 0)
            {
                D_8008346C = 0;
                *(u16 *)(p - 0x2) |= 0x8000;
                D_800814A0 |= 0x8000;
            }
            else
            {
                D_800266BC = 0;
            }
        }
        break;
    }
}

