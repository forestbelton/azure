#include "common.h"

s32 rand(void);

void func_8003DB94(void *, void *, s32);
void func_80099FDC(UnkNode *n);

s32 func_800AC010();

s32 func_800AC82C();
s32 func_800AD9B4();

void func_b31f_8016F78C(u8 *p, UnkVec *b, u8 *c, u8 *d);

s32 func_800AC7EC();

s32 func_800ACE34();

s32 func_800AC5C8();

s32 func_800AC480();

s32 func_800ABDBC();
void func_b31f_8016B778();

s32 func_b31f_8016ADB8(s32 n);

s32 func_800AB778();

s32 func_800AB538();

typedef struct UnkDngRoom2970
{
    u8 pad_00[0xC];
    u16 unk_0C;
    u8 pad_0E[0x6];
} UnkDngRoom2970;
s32 func_800AB464();

typedef struct UnkDng708A4SP
{
    u8 pad_00[0x4];
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 pad_0A[0x12];
    u8 *unk_1C;
    u8 pad_20[0x4];
    u8 *unk_24;
    u8 pad_28[0xA8];
    s32 unk_D0;
    s32 unk_D4;
    u8 pad_D8[0x28];
    s32 unk_100;
} UnkDng708A4SP;
typedef struct UnkDngB09A28
{
    s16 unk_00;
    s16 unk_02;
} UnkDngB09A28;
typedef struct UnkDngB09A28Tbl
{
    UnkDngB09A28 unk_00[8];
} UnkDngB09A28Tbl;

void func_80047784(u8 *p, s32 b, s32 c);
extern s16 D_80083228;
void func_80047784(u8 *, s32, s32);
extern u8 D_b31f_801746D4[];

extern u8 D_b31f_80174A7C[];

u8 *func_800A04F0_r(u8 *p, s32 x, s32 y, s16 dir) __asm__("func_800A04F0");
s16 func_800A0134(u8 *a, u8 *b);
s32 func_b31f_8016C720(u8 *p, UnkVec *b, u8 *c, u8 *d);
s16 func_800A2CB8(u8 *a, u8 *b);
s32 func_800A2B5C(void *d);
s32 func_800C7930(u8 *a, u8 *b, s16 c, s32 e);
u8 *func_8009C93C(u8 *a, u8 *b, s32 ang, u16 dist, u8 *e);

void func_800478B8(u8 *);

s32 func_800AB378();
s32 func_800AB1C0(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_800A4ACC(u8 *p);
extern u16 D_80083462;
extern u8 D_b31f_80174674[];
void func_b31f_8016C698(u8 *p, UnkVec *b, u8 *c, u8 *d);
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern s16 D_8006CD00[];
extern u16 D_80082EA4;
extern u8 D_80082E80[];
extern u8 D_b31f_80174C64[];
extern u8 D_b31f_80174C7C[];
extern u8 D_b31f_80174C94[];
extern const u8 D_b31f_8016A894[];
/* 172 words / 0 differing.  THE FIFTH PARAMETER IS `s32', NOT `s16', AND THE
   TEST IS WRITTEN `(s16)e == 0' -- that one spelling is what lands it, and the
   ROM's four call sites agree (two `sw $zero, 0x10($sp)', two `sw $sN', no
   16-bit conversion anywhere).  Global alloc ranks allocnos by
   floor_log2(refs)*refs*10000/live_length (global.c, allocno_compare) and the
   target needs `e' allocated BEFORE `f' so that `e' takes $s4 and `f' takes
   $s5.  assign_parms attaches a REG_EQUIV note to a parameter only when its
   nominal mode equals its passed mode, so a PROMOTED `s16' stack parm gets
   none while an `s32' one does -- and update_equiv_regs (local-alloc.c:1105)
   then DOUBLES the live length of any single-set pseudo carrying that note.
   `s32 e' therefore prices `e' at 90 insns instead of 45, and with the `e'
   test at loop_depth 3 (the two `do { } while (0);' wrappers below take its
   reference count 2 -> 4) that is priority 888, which sits between `f' at 761
   and the `&t' pointer at 1250.  With `s16 e' every other spelling of this
   body reached 445, 666, 1777 or 2222 -- the window is unreachable, which is
   why the park sat at a 5-row register exchange.
   The duplicated arm `if (b) { f = b; } else { f = b; }' gives `f' a second
   set, so birthing_insn_p (sched.c:2513, gated on reg_n_sets == 1) stops
   boosting `f = b' to LAUNCH_PRIORITY; without it that insn ties with the
   other two births at the end of block 0, emission falls to INSN_LUID order,
   and `addiu $s3, $sp, 0x10' and `addu $s5, $s2, $zero' come out transposed
   (172 words / 2 aligned differences).  The `do { } while (0);' over the
   first nine statements is the loop_depth weight that fixes all five
   callee-saved registers; without it, 172 words / 7 rows.  TWO table pointers
   `g' and `g2', not one: one pointer set twice becomes a global allocno and
   takes $a2 at both sites.  The late dead store `*(s16 *)(q + 0x32) = b;' is
   what keeps `b' and `f' as two live pseudos (make_regs_eqv, cse.c:838). */
extern u8 D_80013611;
extern u32 D_800777F4[];
/* PLAIN C, NO ASM DEVICE: 118 words / 11 aligned differences.  THIS IS THE
   LIVE BODY BY forest's DECISION ON 2026-11-30: offered the instruction-free
   asm variant at 118/0, he chose a permuter run from here instead, because the
   entry region (words 0..13, including the load-delay nop at 12) is already
   BYTE EXACT and all eleven rows are `src' and `q' exchanging $s2 and $s3 from
   word 14 onward -- a pure global-allocno order question, and a basin that
   appears nowhere in this park's six-agent history.
   `src' needs n_refs >= 10 at unchanged length; without a device `src' scores
   2*6/63 = 0.190 against `q's 2*5/59 = 0.169, and the cancelled pair's
   accumulator takes `q' to 3*9/59 = 0.457 so they swap.  Section 6 has the
   arithmetic.  The two asm bodies that DO reach 0 are kept below under `#if 0';
   the instruction-free one may be landed without asking under the standing
   policy if the permuter comes back empty, but ask before taking the one with
   a `lui' in it. */
/* 118 words, 0 differing.  LANDED 2026-11-30.  THE ASM HOLDS NO INSTRUCTION:
   `__asm__("" : "=r"(g) : "0"(g0))' is a zero-word register tie, a `(set p ...)'
   with reg_n_sets == 1, so it carries adjust_priority's birthing bump and sched1
   emits the gate base AFTER `lui %hi(TABLE)' rather than ahead of it.  Landed
   under forest's ruling that an instruction-free asm is ordinary C; the variant
   that keeps the symbol name needs a real `lui' inside the asm and was not taken.
   WHY AN ASM AT ALL.  The gate load must have a MEMORY DEPENDENCE on the six
   `sw $sN,off($sp)' prologue saves, or sched2 releases them at pick(LWS)+1 and
   the `lbu' can never win T-5: `potential_hazard(store) > potential_hazard(load)'
   in this compiler -- measured off these dumps, and the opposite of what the old
   lever table said, which cost this park five visits -- and `schedule_select'
   only scans the priority group holding ready[0].  A `lo_sum'-addressed MEM
   provably cannot carry such a dependence; a register+displacement one can:
       (set r (const_int 0x80010000))              ->  lui r,0x8001
       (mem:QI (plus (reg r) (const_int 0x3611)))  ->  lbu x,0x3611(r)
   byte-identical to the target's own words 1 and 11.  The bare constant base
   re-folds -- COMBINE, not cse, propagates the single-use `(set g const)' into
   the MEM -- and only a reference to `g' still alive when combine reaches the
   load prevents it: a pair BEFORE the load is inert, one AFTER works.  The
   device must also be one-set and zero-word, or sched1 transposes the two head
   `lui's; `"+r"' on one name is two sets, loses the bump, and measures 118/2.
   COST, RECORDED DELIBERATELY: `D_80013611' is no longer named in this file.
   0x80010000 is its %hi and 0x3611 its %lo.  Its `extern' stays in the
   declarations as a breadcrumb; it is referenced nowhere else in csrc/.
   WHY NOT THE PLAIN-C BODY BELOW.  forest chose a permuter run over this asm,
   because that body's entry region is byte exact and its eleven rows are one
   `src'/`q' exchange of $s2/$s3.  THE SEARCH CAME BACK EMPTY -- 45 minutes,
   251,719 iterations, base=70 best=70, found=none -- and that is what
   authorised landing this.  If the exchange is ever closed, prefer the plain-C
   body and delete the asm. */
void func_b31f_8016ECE4(void);
extern u8 D_b31f_80174B38[];
extern u8 D_b31f_80174C58[];
typedef struct UnkDngB31fName4
{
    u8 bb[0x4];
} UnkDngB31fName4;
void func_b31f_801712C4(void);
extern u16 D_800834E2;
extern s32 D_b31f_801748C8[];
extern u8 *D_b31f_801749E0[];
void func_b31f_8016DF94(void);
extern u8 D_b31f_80174A64[];
extern u8 D_b31f_80174C6C[];
void func_b31f_8016FA84(u8 *p, UnkVec *b, u8 *c, u8 *d);
void func_b31f_8017092C(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_b31f_80170224(u8 *a, void *b, void *c, s32 d);
void func_b31f_8016B0E8(u8 *p, UnkVec *b, u8 *c);
u8 *func_b31f_8016F160_s(s16, s16, s16, s16) __asm__("func_b31f_8016F160");
s32 func_800A6DA4(u32 lo, u32 hi);
void func_80042640(Unk42710 *, s16);
extern u8 D_b31f_80174AA4[];
extern u8 D_b31f_80174AAC[];
extern u8 D_b31f_80174A9C[];
s32 func_b31f_80174320(u8 *p, UnkVec *b, u8 *c);
extern UnkDngRoom2970 D_800E2970_s[] __asm__("D_800E2970");
s16 func_8009A540(s32 a, s32 x, s32 y, s16 z);
s16 func_8009FD7C(s16 x1, s16 y1, s16 x2, s16 y2);
s32 func_8009A180(u8 *a, u8 *b);
s32 func_8009A66C(u32 f, u8 *c, u8 *d, s16 y);
s32 func_800A0818(s16 a, s16 b, s16 c, s16 d, u16 *f);
s32 func_800A0E6C(u8 *b, s16 f, u8 *c, u8 *d);
s32 func_800A19E4(s32 a, u8 *b, s16 c, s16 d, u8 *out);
s32 func_800BCB04(s32, s32, s16);
u16 func_800A6D30(void);
u8 *func_800A02AC(u8 *p, u16 x, u16 y);
void func_8009A21C(s32 a, s32 b, s32 c);
void func_8009A3D0(s32 x, s32 y, s32 f);
void func_800A9A0C(u8 *);

extern u8 D_b31f_80174A24[];
void func_b31f_80170418(u8 *p, UnkVec *b, u8 *c, u8 *d);

s32 func_800353F4(u32 v);
s32 func_80042900(s8 *, s8);
void func_80042B68(s8 *, s8);
void func_80047738(u8 *, s16, s16);
s16 func_8009FD40(u8 *, u8 *);
void func_800A020C(s32, u8 *);
void func_800A2B04(UnkVec *, s32, s32);
s32 func_800A2BDC(u8 *);
s32 func_800A2C34(u8 *);
void func_800A9A04(u8 *);
s32 func_800A9E70(u8 *, void *, u8 *, u8 *);
void func_800AA258(u8 *, void *, u8 *, u8 *);
s32 func_800AA36C(u8 *, void *, void *, u8 *);
s32 func_800AA6B4(u8 *, UnkVec *, u8 *, u8 *);
void func_800AA888(u8 *, void *, u8 *, u8 *);
s16 func_800ADDA0(void *, void *, u8 *, s16, s16, s32);
s32 func_800644B8(s32);
extern u8 D_8006CCF8[];
extern u8 *D_800E3D7C;
extern u8 D_800F8BBC[];
extern u8 D_b31f_801746A4[];
extern u8 D_b31f_801746AC[];
extern u8 D_b31f_801746C4[];
extern u8 D_b31f_8017467C[];
extern u8 D_b31f_80174684[];
extern u8 *D_b31f_80174704;
extern void (*D_b31f_80174AD4[])(u8 *, UnkVec *, u8 *, u8 *);

void func_b31f_8016FCE4(u8 *p, void *b, void *c, u8 *d);

extern u8 *D_b31f_80174CE0;

extern u8 *D_b31f_80174CDC;

extern u8 *D_b31f_80174CD8;

s32 func_b31f_80170214(u8 *p, void *b, void *c, u8 *d);
typedef struct UnkDngB01Word48
{
    u32 w[0xC];
} UnkDngB01Word48;

extern u8 D_b31f_80174A2C[];
UnkNode *func_8003FC64(s32);
extern u8 D_80045340[];
extern u8 D_b31f_80174AC8[];
void func_b31f_801723D0();
typedef struct UnkDngB31fName12
{
    u8 bb[0xC];
} UnkDngB31fName12;
UnkNode *func_8003FD64(s32, void *);
extern u8 D_80083498[];
s32 func_800A9C18(UnkNode *, UnkVec *, UnkSlot *, s16);
void func_b31f_8016F2E0(u8 *p, UnkVec *b, u8 *c);
void func_b31f_80172160(void);

/* Forward declarations added in batch 26: each of these is called ABOVE its
 * own definition in this file and had NO declaration in scope, so K&R C gave
 * it an implicit `int (...)'.  The emitted code happened to be identical --
 * all arguments are pointers and no result is used -- so ovlverify read 0 and
 * relcand read ok, which is why this went unnoticed.  tools/decomp/declcheck.py
 * finds it; see docs/matching-levers.md. */
void func_b31f_8016DAA4(u8 *p, void *b, void *c, void *d);

/* THE SECOND TINY CLASS of this unit, two members: clear the +0x6D byte, the
   +0x71 low-7 flag and the +0x46 top bit of the single argument. 8 words,
   0 differing, FIRST COMPILE, and ONE SPELLING SERVES BOTH -- 8016A908 and
   func_b31f_8016F140 below, each verified separately at 8/8/0. The two
   listings are byte-identical and neither references any symbol, so there is
   nothing dngtiny's name normalisation could have hidden.

   ARITY: one parameter. Three callers set up exactly $a0 and leave the delay
   slot a `nop' -- func_b31f_8016B0E8 at 0x8016B26C, func_b31f_8016CF30 at
   0x8016D138 and func_b31f_8016DF94 at 0x8016E0A0 for this copy, and
   func_b31f_801712C4 at 0x80171394 for 8016F140; all four load $a0 from
   `+0xAC' of a D_800E3D7C row.

   TWO SPELLINGS MEASURED, one load-bearing and one free:
   | spelling                                        | words | aligned |
   | as written below                                |   8   |    0    |
   | the +0x46 clear before the +0x71 clear          |   8   |    3    |
   | the +0x6D store LAST instead of first           |   8   |    0    |
   The two read-modify-writes must be 0x71 then 0x46, because only the second
   one's `sh' reaches the `jr' delay slot. The +0x6D store's position is FREE:
   sched sinks the independent `sb $zero' between the two hoisted loads
   whichever end of the function it is written at.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
extern s16 D_b31f_80174AB8;
extern s32 D_b31f_80174AB4;
extern s32 D_b31f_80174BEC[];
extern s32 D_b31f_801748A8[];
extern s16 D_b31f_80174CD0;
extern u8 *D_b31f_80174CCC;
extern u8 *D_b31f_801749BC[];
extern u8 D_b31f_80174928[];
extern u32 D_800E296C;
s32 func_800A56E0(s32);
s32 func_800C07AC(u8 *);
void func_800C78A0(u8 *, s32, s32, s32, s16, s32);
extern u8 *D_80083478;
void func_8009FAC4(void);
void func_b31f_8016E264(void);
u8 *func_800A32A4(u8 *);
extern s32 D_800832B4;
extern u16 D_800DCE60h[] __asm__("D_800DCE60");
extern u16 D_b31f_80174CF0[];
void func_8004D7A8(s32);
void func_8004D294(u16 *, u8 *, s32);

void func_b31f_80171F30(u8 *p, s32 b, s16 c, s16 d);
extern u8 D_800DE870[];
void func_b31f_80172274(u8 *p, UnkVec *b, u8 *c);
void func_8009A028(u8 *);
extern u8 D_80077818[];
extern u8 *D_b31f_80174CC8;
void func_b31f_8016E300();
extern u8 D_80044BB0[];
void func_b31f_8016A9FC();
void func_b31f_80173ED0(void);
void func_b31f_80170A54(u8 *p);
void func_b31f_80172874();
s32 func_80045C34(u8 *, UnkVec *, UnkSlot *);
extern u8 D_b31f_80174ABC[];
void func_b31f_8016AD00(void);
extern const u8 D_b31f_8016A858[];
void func_800489F4_4(u8 *, s32, s32, s32) __asm__("func_800489F4");
extern u16 D_80083460h[] __asm__("D_80083460");

extern const u8 D_b31f_8016A87C[];
extern u8 D_b31f_80174C74[];
extern u8 D_800DEDB0[];
extern u8 D_b31f_80174C5C[];
extern u8 D_b31f_80174C84[];
extern u8 D_b31f_80174C8C[];
extern u8 D_b31f_8016A808[];
extern s16 D_b31f_80174708[][2];
extern u8 D_800777B8[];
extern u8 D_b31f_80174B30[];
void func_800419EC(u16, u32);
void func_b31f_8016E528();
void *func_800990FC(void);
u8 *func_8009929C(s32 c, u8 *p);
void *func_80099194(u8 *, u8 *);
u8 *func_80099290(u8 *);
s32 func_800A5720(void *);
s32 func_800A152C(s16 a, s16 b);
void func_b31f_801730AC(u8 *p, UnkVec *b, u8 *c);
void func_b31f_80172A14_3(u8 *, UnkVec *, UnkSlot *) __asm__("func_b31f_80172A14");
extern s8 D_800DCECC[];
UnkNode *func_800BC26C(void *, s16, s32, s32);
void func_b31f_80172610();
typedef struct UnkDngB31fName24
{
    u8 bb[0x18];
} UnkDngB31fName24;

extern u8 D_b31f_801746CC[];
void func_800AD4D0(u8 *);
s32 func_800AAA54(u8 *, UnkVec *, u8 *, u8 *);
typedef struct UnkDngB31fName32
{
    u8 bb[0x20];
} UnkDngB31fName32;

extern u8 D_b31f_801746FC[];
extern u8 D_b31f_801746B4[];
extern u8 D_800F93AA[];
extern s32 D_8008346C;
u8 *func_8009C12C(u8 *p, u8 *q, s16 ang, s16 k);
extern u8 D_b31f_80174694[];
extern u8 D_800DF45C[];
s32 func_800BBA40(s16 x, s16 y, s16 ang, void *d, s16 e, s32 g, void *h);
s32 func_b31f_8016EF10(u8 *p, void *b, u8 *c);

extern u8 D_b31f_8017469C[];
void func_b31f_8016BF74(u8 *p, void *b, void *c, u8 *d);
void func_b31f_8016C8AC(u8 *p, UnkVec *b, u8 *c, u8 *d);
s32 func_b31f_8016C98C(u8 *a, void *b, void *c, s32 d);
extern u8 D_b31f_801746BC[];
s32 func_800AA924(u8 *, UnkVec *, u8 *, u8 *);
s32 func_800AAF00(u8 *, UnkVec *, u8 *, u8 *, u32);
s32 func_800A1C58(u8 *);
void func_b31f_8016BD14_0(void) __asm__("func_b31f_8016BD14");
s16 func_8009FB34(u16 x, u16 y);

extern u32 D_800835E4[];
extern u8 D_800F927E[];
extern u32 D_800814A0;
extern void (*D_b31f_80174728[])(u8 *, UnkVec *, u8 *, u8 *);
void func_800A1D4C(u8 *p, s16 f);
s32 func_800A7A7C(s16 x, s16 y, s16 z, s32 u, u8 *w);
s32 func_800A7234(s16 x, s16 y, s16 z, s16 *ox, s16 *oy, s16 *oz);
s16 func_800A45D8(u16 x, u16 y, s32 c);

void func_b31f_8016A908(u8 *p)
{
    p[0x6D] = 0;
    p[0x71] &= 0x7F;
    *(u16 *)(p + 0x46) &= 0x7FFF;
}

/* The octant classifier, 53 words, 0 differing: the second member of
   func_b31_801744E0's two-member clone family (csrc/ovl_dng_b31.c). Compare
   the party record D_80083780's +0x2 and +0x6 halfwords against p's and
   return a direction code -- 9 when both match, 5/3/4 when p's +0x2 is the
   greater, 7/1/0 when it is the smaller, 6/2/0 when the two are equal.
   The two listings differ ONLY in their branch and jump label addresses, and
   the symbol set of both bodies is exactly {D_80083780}, a resident symbol
   below the overlay slot, so nothing relinked and there is no per-copy table
   to get wrong. Cloned verbatim and verified against this listing.

   THE 1 AND THE 2 ARE NOT IN THE SOURCE: jump.c collapses the branch around
   a constant store, so `return 1;' before `return 0;' becomes the `slt'
   itself and `return 2;' before `return 0;' becomes that `slt' plus
   `sll $v0, $v0, 1'. The plain `return N;' chain below produces them, and
   nothing needs writing as a flag.

   b31'S ONE FACT HOLDS -- D_80083780 NEEDS TWO POINTER LOCALS, one for the
   equality gate and one for the ordering chain -- but only ONE of its two
   rejected prices reproduces, and the row that does pins down what its
   wording meant:
   | spelling                                          | words | aligned |
   | as written below, `q' and `q2'                    |   53  |    0    |
   | ONE local, assigned TWICE                         |   53  |    7    |
   | ONE local, assigned once                          |   50  |    9    |
   | no `q2', the symbol inline in the ordering chain  |   52  |    9    |
   | no locals at all, the symbol inline everywhere    |   53  |   26    |
   The 53/7 row IS b31's "one local reused for both blocks", mechanism
   included: every one of the 7 is a $a1/$a2 exchange, because one local
   makes the ordering chain reuse the equality gate's pseudo and the pointer
   lands in $a1. b31's 55/15 "symbol written inline" row does NOT reproduce
   under either reading of that phrase. One local assigned ONCE is a third
   spelling b31 never tried: this listing materialises %hi(D_80083780) THREE
   times, so dropping the second assignment costs WORDS as well as rows.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
s32 func_b31f_8016A928(u8 *p)
{
    u8 *q;
    u8 *q2;

    q = D_80083780;
    if (*(s16 *)(q + 0x2) == *(s16 *)(p + 0x2) && *(s16 *)(q + 0x6) == *(s16 *)(p + 0x6))
    {
        return 9;
    }
    q2 = D_80083780;
    if (*(s16 *)(q2 + 0x2) < *(s16 *)(p + 0x2))
    {
        if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
        {
            return 5;
        }
        if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
        {
            return 3;
        }
        return 4;
    }
    if (*(s16 *)(p + 0x2) < *(s16 *)(q2 + 0x2))
    {
        if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
        {
            return 7;
        }
        if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
        {
            return 1;
        }
        return 0;
    }
    if (*(s16 *)(q2 + 0x6) < *(s16 *)(p + 0x6))
    {
        return 6;
    }
    if (*(s16 *)(p + 0x6) < *(s16 *)(q2 + 0x6))
    {
        return 2;
    }
    return 0;
}

/* The 0x12 helper node's driver, the one func_b31f_8016AC30 above installs:
   a three-state fade of D_80083160's +0xA8/+0xA9/+0xAA grey triple.  State 0
   steps the triple DOWN by 4 a frame while +0xA8 is at least 0x65, and when
   it drops below that advances the state, clears the +0x1A frame counter and
   builds and shows the bank's message (func_800990FC, six appends, this
   bank's D_b31f_8016A808 string through func_80099194, func_80099290, then
   func_800A5720 on the handle).  State 1 counts +0x1A up and advances after
   0x3C frames.  State 2 steps the triple back UP by 4 and, once +0xA8 would
   pass 0x80, pins all three at 0x80, spends one of D_80083460's +0xA counter
   and raises 0x8000 in the node's -0x2 and in D_800814A0.
   115 words, 0 differing.

   A THREE-CASE COMPARE TREE, arms ascending, and the two fade arms SHARE
   their +0xA9/+0xAA stores through jump2's cross-join (the target's
   .Lb31f_8016AB64) -- that happens by itself, no `goto' and no device.

   THE ONE MEASURED FACT, 2 aligned differences: THE MESSAGE HANDLE IS A
   COPY OF THE APPEND CURSOR, NOT OF THE CALL RESULT.
   | spelling                                               | words | aligned |
   | `t = func_800990FC(); h = t; t = func_8009929C(0xA, t)' |  115  |    0    |
   | `h = func_800990FC(); t = func_8009929C(0xA, h)'        |  115  |    2    |
   The target has `addu $a1, $v0, $zero' and THEN `addu $s0, $a1, $zero' --
   the callee-saved handle is copied OUT OF the argument register.  Assigning
   `h' straight from the call result gives the two copies the other way round
   (`$s0 = $v0' then `$a1 = $s0').  This is the regmove tying rule the brief
   states for a dying parameter, read from the other end.  Two other
   spellings of the same thing also measure 115/0 -- `t = ...; h = (void *)t'
   and `t = func_8009929C(0xA, h = t)' -- so the target does NOT constrain
   which of the three is written, only that `h' comes off the cursor.

   TWO READINGS THE LISTING FORCES, both unmeasured because there is no
   other way to spell them:
   - state 1 tests the +0x1A counter BEFORE the increment (`lhu', `addiu +1'
     into a second register, then `sll 16'/`sra 16'/`slti 0x3C' on the
     ORIGINAL), so the counter goes through a local and the gate reads the
     local, not the field.
   - state 2's gate has an `andi $v0, $v1, 0xFF' that state 0's identical
     gate has not got, so state 2's +0xA8 byte goes through a `u8' LOCAL
     (the QImode pseudo is re-zero-extended for the compare while the `+ 4'
     uses the raw `lbu' value), where state 0 reads the field directly.
   The 0x80 pin is a chained assignment with the inner lvalue FIRST
   (`g[0xA8] = g[0xA9] = g[0xAA] = 0x80'), which gives the target's
   descending +0xAA, +0xA9, +0xA8 store order.

   `D_b31f_8016A808' is this bank's own rodata and is already defined in
   asm/data/1343000.data.s, so it needs only the `extern' declaration -- it
   must NOT be written into this file as a `const' array.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016A9FC(u8 *p)
{
    u8 *g;
    void *h;
    u8 *t;
    s32 k;
    u8 v;

    g = (u8 *)&D_80083160;
    switch (*(s16 *)(p + 0x12))
    {
    case 0:
        if (g[0xA8] >= 0x65)
        {
            g[0xA8] -= 4;
            g[0xA9] -= 4;
            g[0xAA] -= 4;
        }
        else
        {
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
            *(s16 *)(p + 0x1A) = 0;
            t = (u8 *)func_800990FC();
            h = t;
            t = func_8009929C(0xA, t);
            t = func_8009929C(0xA, t);
            t = (u8 *)func_80099194(D_b31f_8016A808, t);
            t = func_8009929C(0xA, t);
            t = func_8009929C(0xA, t);
            t = func_8009929C(0xA, t);
            t = func_8009929C(1, t);
            func_80099290(t);
            func_800A5720(h);
        }
        break;
    case 1:
        k = *(u16 *)(p + 0x1A);
        *(s16 *)(p + 0x1A) = k + 1;
        if ((s16)k >= 0x3C)
        {
            *(s16 *)(p + 0x1A) = 0;
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
        }
        break;
    case 2:
        v = g[0xA8];
        if (v < 0x80)
        {
            g[0xA8] = v + 4;
            g[0xA9] += 4;
            g[0xAA] += 4;
        }
        else
        {
            g[0xA8] = g[0xA9] = g[0xAA] = 0x80;
            D_80083460h[5] -= 1;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}

/* 26 words, 0 differing, first compile. The +0xA8/+0xA9/+0xAA triple of
   D_80083160 is advanced by 4 while the +0xA8 byte is under 0x80; otherwise
   the caller's actor gets its +0x1E bit 15 and D_800814A0 bit 15 set -- the
   same two stores as func_b31f_80170C3C's teardown.
   `v' IS A `u8' LOCAL WRITTEN TWICE (`v = g[0xA8];' then `v += 4;'), which is
   what keeps the `andi $v0, $v1, 0xFF' before the `sltiu': with two sets the
   pseudo's nonzero_bits is unknown, so the truncation for the comparison
   survives. The `+ 4' store reads the RAW `lbu' result, which is the
   `addiu $v0, $v1, 0x4' in the `beqz's delay slot. */
void func_b31f_8016ABC8(u8 *p)
{
    u8 *g;
    u8 v;

    g = (u8 *)&D_80083160;
    v = g[0xA8];
    if (v < 0x80)
    {
        v += 4;
        g[0xA8] = v;
        g[0xA9] += 4;
        g[0xAA] += 4;
    }
    else
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* func_b31f_8016AD00's 0x12 spawn with func_b31f_8016A9FC as the step and
   ONE extra statement: D_80083460's +0xA counter raised by 1 at the end.
   52 words, 0 differing -- and that one statement took four spellings, which
   is the transferable part.

   THE UNIT'S OWN `g = (u8 *)&D_80083460' IDIOM IS WRONG HERE, at the TAIL
   OF A DRESS BLOCK:
   | spelling                                               | words | aligned |
   | `extern u16 D_80083460h[] __asm__("D_80083460")', [5]  |   52  |    0    |
   | `D_80083460.unk_08 += 1' (structs.h's own struct)      |   52  |    2    |
   | `g = (u8 *)&D_80083460; *(u16 *)(g + 0xA) += 1'        |   51  |   28    |
   | the same with `g' assigned at the top of the if-body   |   53  |   51    |
   | `*(u16 *)((u8 *)&D_80083460 + 0xA) += 1'               |   50  |   24    |
   A POINTER LOCAL MAKES THE ADDRESS ITS OWN INSN, AND sched1 HOISTS IT.
   The address pair then outranks the `addiu $v0, $s0, 0x4C' publish on
   critical-path length, lands before it, fills the counter load's delay slot
   -- so the body is a word SHORT, the target's `nop' is gone, and `r' and
   the record temps rotate out of $v1/$a0/$a1/$a2. An ARRAY REFERENCE off the
   symbol generates its `lui'/`addiu' as part of the MEM at the point of use,
   which is where the target has them, and nothing moves. The structs.h
   struct gives the identical SHAPE and identical registers and differs ONLY
   in its displacement -- its `unk_08' is at symbol + 0x8, because
   `Unk80083462' is declared on D_80083460 while its first field is at
   0x80083462 -- which is why that row is 2 and not 0, and why it is the row
   that identified the mechanism. The raw cast address is two words shorter
   because gcc folds it to one MEM at `%lo(sym + 0xA)'.
   SO: use the pointer local for a block the address DOMINATES (eight landed
   bodies in this file do), and an array reference for a single access at the
   end of a block that has other work to schedule against.

   `func_b31f_8016A9FC' is still an INCLUDE_ASM here and needs only a
   declaration to have its address taken.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016AC30(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FC64(0x12);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b31f_8016A9FC;
        func_8004491C(n, (u32)D_80044BB0);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = 0;
        *(s16 *)((u8 *)m + 0x6) = 0;
        *(s16 *)((u8 *)m + 0x2) = 0;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0;
        r->unk_1C = 0;
        r->unk_0C[2] = 0;
        r->unk_0C[1] = 0;
        r->unk_0C[0] = 0;
        *(UnkDngB31fName12 *)((u8 *)n + 0x4C) = *(UnkDngB31fName12 *)D_80077818;
        r->unk_08 = (u32)((u8 *)n + 0x4C);
        D_80083460h[5] += 1;
    }
}

/* The 0x12 helper spawn: allocate the node, install func_b31f_8016ABC8 as
   its +0x10 step, hand it to func_8004491C/D_80044BB0, ZERO the mover's
   three high halfwords at +0xA, +0x6 and +0x2, zero both scale halves and
   the three colour bytes, then copy the resident 12-byte D_80077818 record
   into the node's own +0x4C and point the slot's +0x8 at it.
   46 words, 0 differing, FIRST COMPILE.

   The twin is func_b31f_8016E434 above, which is this body with a mover copy
   in place of the three zeroes and 0x1000 scales in place of the zeroes;
   8016E434's record-copy fact (the alignment-1 struct, not three word
   stores) is what makes both of them land and was priced there.
   func_b31f_8016AC30 below is this body plus one statement.

   The mover is zeroed DESCENDING, +0xA then +0x6 then +0x2, as the scale
   pair and the colour bytes are everywhere in this unit.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016AD00(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FC64(0x12);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b31f_8016ABC8;
        func_8004491C(n, (u32)D_80044BB0);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = 0;
        *(s16 *)((u8 *)m + 0x6) = 0;
        *(s16 *)((u8 *)m + 0x2) = 0;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0;
        r->unk_1C = 0;
        r->unk_0C[2] = 0;
        r->unk_0C[1] = 0;
        r->unk_0C[0] = 0;
        *(UnkDngB31fName12 *)((u8 *)n + 0x4C) = *(UnkDngB31fName12 *)D_80077818;
        r->unk_08 = (u32)((u8 *)n + 0x4C);
    }
}

/* The bank's "random value below n": six masked draws from rand, picked by
   the size of n, each retried until it falls under n. Exact dngfam clone of
   the landed func_s72_8002458C (csrc/ovl_dng_s72.c) at ratio 1.000; the masks
   and shifts (0xC>>2, 0xF0>>4, 0xFC>>2, 0xFF0>>4, 0xFFF, 0xFFFF) and the five
   `slti' bounds 5, 0x11, 0x41, 0x101, 0x1001 were re-read off this unit's own
   listing and all agree. 73 words, 0 differing, first compile. No jump table
   and no rodata of its own -- the listing opens at `glabel'. */
s32 func_b31f_8016ADB8(s32 n)
{
    s32 r;

    r = 0;
    if (n != 0)
    {
        if (n < 5)
        {
            do
            {
                r = (rand() & 0xC) >> 2;
            } while (r >= n);
            return r;
        }
        if (n < 0x11)
        {
            do
            {
                r = (rand() & 0xF0) >> 4;
            } while (r >= n);
            return r;
        }
        if (n < 0x41)
        {
            do
            {
                r = (rand() & 0xFC) >> 2;
            } while (r >= n);
            return r;
        }
        if (n < 0x101)
        {
            do
            {
                r = (rand() & 0xFF0) >> 4;
            } while (r >= n);
            return r;
        }
        if (n < 0x1001)
        {
            do
            {
                r = rand() & 0xFFF;
            } while (r >= n);
            return r;
        }
        do
        {
            r = rand() & 0xFFFF;
        } while (r >= n);
    }
    return r;
}

u8 *func_b31f_8016AEDC(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *w;
    u8 *e;
    s32 k;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        D_b31f_80174704 = (u8 *)n;
        n->unk_10 = (u32)func_b31f_8016B0E8;
        p[0x13] = 0x31;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        w = p;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        k = a & 3;
        *(u8 **)((u8 *)r + 0x2C) = D_b31f_8017467C;
        *((u8 *)r + 0x24) = b;
        *((u8 *)r + 0x25) = c;
        if (k == 1)
        {
            *(u32 *)(p + 0x14) |= 0x6000;
            *(u32 *)(p + 0x1C) |= 0x6000;
        }
        else if (k >= 2)
        {
            *(u32 *)(p + 0x14) |= 0x2000;
            *(u32 *)(p + 0x1C) |= 0x2000;
        }
        func_800A9C18(n, m, r, a);
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b31f_8016B778;
        *(s16 *)(w + 0xAE) = 0;
        w[0xB4] = 0;
        w[0xB0] = 0;
        r->unk_14 |= 0x80;
        func_800AA36C(w, m, r, p);
        p[0x49] = 0xE;
        p[0x48] = 3;
        p[0x4A] = func_800A6DA4(0x10, 0x18);
        p[0x4B] = 1;
    }
    e = func_b31f_8016F160_s(a, b + 1, c, d);
    func_800A152C(e[0x13], 1);
    func_80042640((Unk42710 *)e, e[0x13]);
    e[0x43] = 0xFF;
    e[0x12] = 0;
    return p;
}

/* The PRIMARY actor's per-frame driver (func_b31f_8016AEDC installs it as the
   node's +0x10 step), 420 words, 0 differing, 0 aligned differences.

   ITS TWIN IS IN THIS FILE AND dngtwin CANNOT SEE IT: everything from the
   `D_80083462 & 0x2000' gate to the end is func_b31f_8016F2E0 (landed above,
   299 words) statement for statement -- READ THAT COMMENT, its `h'/`h2'
   handler locals, the three narrowing copies of the `& 7' facing index
   (v/k1/k2), the `dir = (s8)q[0x6D]' re-test and the `q' alias split all
   carry here verbatim and are not repeated.  dngtwin reports "no carved
   sibling at ratio >= 0.70" for this stub because the whole-body ratio is
   diluted by a 150-word head 8016F2E0 has not got; the callee set
   (func_800A9E70 / func_800AA36C / func_800A020C / func_800478B8) finds it
   in one grep.

   THREE DELTAS FROM 8016F2E0, all in the head:
   1. the D_800835E4 LEVEL-PACING block, gated on `*(u32 *)(p + 0x18) == 0'.
      It is func_800A0B94's tail in csrc/ovl_dungeon_8009F644.c -- same
      `g = D_800835E4[k]; tb = &D_800835E4[1]; tp = tb;' shape -- with the
      level index taken from the 0x80013610/11 byte pair / 4 and clamped.
   2. the 0xB4 / D_80083460 block, which is this bank's "arm once" gate.
   3. the 0xB0 / 0xB1 countdown block.
   8016F2E0's own `*(u32 *)(p + 0x14) & 0x800000' head is ABSENT here.

   THE CONSTANT-VERSUS-SYMBOL QUESTION HAS BOTH ANSWERS IN THIS BODY, 60
   WORDS APART, AND IT IS THE WHOLE LANDING.  The +0xAC walk's gate must be
   the bare constant `*(u16 *)0x80013714'; the raise inside the 0xB4 block
   must be the declared `D_80013714'.  Mechanism, read off the residue: a
   declared symbol's `%hi' is its own `lui' insn sitting first in the
   .Lb31f_8016B2AC block, and reorg's fill_eager_delay_slots steals it into
   the delay slot of the preceding `bne $v0, $v1' and redirects that branch
   to .Lb31f_8016B2AC+4 -- one word long, five rows.  The constant form gives
   reorg nothing to take.

   MEASURED AND REJECTED, every row priced from this body at 420/0:
   | spelling                                          | words | aligned |
   | as written below                                  |  420  |    0    |
   | the walk gate as the declared D_80013714          |  421  |    5    |
   | the 0x3714 raise as *(u16 *)0x80013714            |  421  |    8    |
   | `p[0xB4] == 1' for the inner gate                 |  418  |    7    |
   | loop 1 reusing `e' instead of its own `z'         |  420  |   10    |
   | the 0xB0 block reusing `g' instead of `g2'        |  420  |    6    |
   | `(w[0x3610] << 8) | w[0x3611]' (addend order)     |  420  |    5    |
   | an `extern u8 D_80013610[]' base, no `w'          |  421  |   10    |
   | `s32 k' for the clamped level index               |  418  |   10    |
   | `s16 i' for the two loop counters                 |  428  |   30    |
   | no `tp', `tb' named inside the pacing loop        |  418  |    6    |
   | `s32 dir' with the (s8) cast at the compare       |  417  |   11    |
   MEASURED AND FREE, so NOT the reason this lands: splitting the +1 out of
   `lv = D_800835E4[k] + 1' into the store (420/0).

   FOUR FACTS WORTH CARRYING, each with its mechanism:

   1. THE INNER GATE COMPARES AGAINST THE HALFWORD, NOT AGAINST 1.
      `if (p[0xB4] == *(s16 *)(g + 0xA))' is what makes the target RELOAD
      p[0xB4] (`lbu $v0, 0xB4($s3)' at 0x8016B210).  The second reference to
      the halfword keeps the `lh' value live into the comparison, the
      intervening `lw 0xC($v1)' then takes p[0xB4]'s register, and the load
      has to be repeated.  Spelled `== 1' cse hands the constant the `lh's
      register anyway (record_jump_equiv knows it is 1 on this path), so the
      emitted comparison is IDENTICAL and the body is two words short.
      Established on a standalone probe before it was priced here.

   2. reg_n_sets IS WORTH 16 OF THE 29 ROWS THIS BODY STARTED WITH.  `e' is
      8016F2E0's local and is set twice there; adding loop 1's `*(u8 **)(... )
      - 0x20' to it makes three sets and costs 10 rows, and sharing `g'
      between the 0xB4 and 0xB0 blocks makes two sets and costs 6.  Both
      residues are pure register rotations with nothing moved, which is the
      presentation the brief warns reads as an allocation-priority fault.

   3. THE 0x80010000 BASE IS REQUIRED FOR THE BYTE PAIR, and it is this
      unit's idiom (func_b31f_8016DC8C, func_b31f_8016DF94).  `(u8 *)0x80010000'
      has a zero low half so gas' `li' is a single `lui', and both bytes then
      read off it with 0x3610/0x3611 displacements.  An `extern u8
      D_80013610[]' array is 421/10 -- gcc builds the base, then COPIES it
      (`addiu $v1, $v0, 0') for the second element.

   4. THE DIVIDE BY 4 IS A PLAIN `/ 4' AND IT EMITS `srl', NOT `sra'.  The
      `bgez' / `addiu 3' / `srl 2' sequence in the listing is cc1psx's signed
      sdiv_pow2 verbatim; nothing about it needs an unsigned spelling.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   Three parameters: nothing reads $a3, and `q' is a plain `q = p' alias. */
void func_b31f_8016B0E8(u8 *p, UnkVec *b, u8 *c)
{
    void (*h)(u8 *, UnkVec *, u8 *, u8 *);
    void (*h2)(u8 *, UnkVec *, u8 *, u8 *);
    u8 *q;
    u8 *e;
    u8 *t;
    u8 *g;
    u8 *w;
    u8 *z;
    u8 *g2;
    u32 *tb;
    u32 *tp;
    u32 lv;
    u16 k;
    s16 dir;
    s32 r;
    s32 v;
    s16 k1;
    s16 k2;
    s32 i;

    q = p;
    if (*(u32 *)(p + 0x18) == 0)
    {
        w = (u8 *)0x80010000;
        k = (w[0x3611] | (w[0x3610] << 8)) / 4;
        if (k >= 0x1A)
        {
            k = 0x19;
        }
        lv = D_800835E4[k] + 1;
        *(u32 *)(p + 0x18) = lv;
        tb = &D_800835E4[1];
        if (lv >= tb[p[0x11]])
        {
            tp = tb;
            do
            {
                func_800A1D4C(q, 0);
            } while (tp[q[0x11]] <= *(u32 *)(q + 0x18));
        }
    }
    if (p[0xB4] != 0)
    {
        g = (u8 *)&D_80083460;
        if (*(s32 *)(g + 0xC) != 0)
        {
            return;
        }
        if (*(s16 *)(g + 0xA) != 1)
        {
            return;
        }
        if (p[0xB4] == *(s16 *)(g + 0xA))
        {
            D_80013714 |= 8;
            func_800353F4((u32)D_800F927E);
            q[0x6D] = 0;
            p[0x9B] = 0;
            p[0xB4] = 0;
            for (i = 0; i < 2; i++)
            {
                if (*(u8 **)(D_800E3D7C + i * 4 + 0xAC) != NULL)
                {
                    func_b31f_8016A908(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
                    z = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
                    *(s32 *)(z + 0x10) |= 0x80000000;
                }
            }
        }
    }
    if ((*(u16 *)0x80013714 & 8) != 0)
    {
        t = D_800E3D7C;
        for (i = 1; i >= 0; i--)
        {
            e = *(u8 **)(t + i * 4 + 0xAC);
            if (e != NULL)
            {
                *(u16 *)(*(u8 **)(e - 0x14) + 0x14) &= 0xFFBF;
            }
        }
    }
    if (p[0xB0] != 0)
    {
        p[0xB1] -= 1;
        if (p[0xB1] == 0)
        {
            *(u32 *)(q + 0x14) &= 0xFFEFFFFF;
            p[0xB0] = 0;
            g2 = (u8 *)&D_80083460;
            *(u16 *)(g2 + 0xA) -= 1;
            *(u16 *)(*(u8 **)(p + 0xA4) + 0x1E) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
    }
    if ((D_80083462 & 0x2000) != 0)
    {
        h = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
        if (h == (void (*)(u8 *, UnkVec *, u8 *, u8 *))func_b31f_8016B778)
        {
            h(p, b, c, q);
        }
        else
        {
            q[0x71] &= 0x7F;
        }
        return;
    }
    dir = (s8)q[0x6D];
    if (func_800A9E70(p, b, c, q) != 0)
    {
        return;
    }
    h2 = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
    if (h2 != NULL)
    {
        h2(p, b, c, q);
    }
    D_b31f_80174728[p[0x9A]](p, b, c, q);
    if (dir != *(s8 *)(q + 0x6D))
    {
        func_800AA36C(p, b, c, q);
    }
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        v = ((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7;
        k1 = v;
        k2 = v;
        if (*(s16 *)(p + 0x94) != k1)
        {
            e = *(u8 **)(c + 0x2C);
            if (e != NULL)
            {
                func_80047738(c, e[k1], *(s8 *)(c + 0x4));
            }
            *(s16 *)(p + 0x94) = v;
        }
        if (D_8006CCF8[k2] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
        if ((*(s32 *)(q + 0x1C) & 0x20) == 0)
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0)
            {
                func_800478B8(c);
            }
        }
        else
        {
            *(u16 *)(c + 0x14) |= 0x7000;
        }
        func_800A020C(*(s32 *)(q + 0x1C), c + 0xC);
    }
    else if ((*(u16 *)(c + 0x14) & 0x800) != 0)
    {
        *(u16 *)(c + 0x14) &= 0x8FFF;
    }
    else
    {
        *(u16 *)(c + 0x14) |= 0x7000;
    }
    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    if ((*(u16 *)(p + 0x98) & 0x8) != 0)
    {
        p[0x9D] = 0;
    }
    else
    {
        b->unk_14 += (*(s8 *)(p + 0x9D) * 5) << 14;
        p[0x9D]++;
    }
    *(s32 *)(p + 0x90) += b->unk_14;
    if ((*(u16 *)(p + 0x98) & 0x4) == 0)
    {
        r = func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(u16 *)(q + 0x88) - 0x20);
        if ((s16)r < 0x200)
        {
            if (*(s16 *)(p + 0x92) + *(s16 *)(q + 0x88) < (s16)r)
            {
                *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
            }
            else
            {
                if ((s16)r >= *(s16 *)(q + 0x88))
                {
                    *(s32 *)(p + 0x90) = 0;
                }
                else
                {
                    *(s16 *)(p + 0x92) = r - *(u16 *)(q + 0x88);
                }
                b->unk_14 = 0;
                *(u32 *)(q + 0x1C) |= 0x8000000;
                p[0x9D] = 0;
            }
            if ((*(u32 *)(q + 0x1C) & 0x40000000) != 0)
            {
                *(u32 *)(q + 0x1C) &= 0xBFFFFFFF;
                r = func_800BCB04((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)(q + 0x88) - 0x20);
                *(u16 *)(p + 0x92) += *(u16 *)(q + 0x88) - r;
                *(u16 *)(q + 0x88) = r;
            }
        }
        else
        {
            *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
        }
    }
    else
    {
        *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
    }
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)(q + 0x88) + *(u16 *)(p + 0x92);
    *(u16 *)(c + 0x14) |= 0x40;
}

void func_b31f_8016B778(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *t80;
    s16 n;
    s32 v;
    u16 x;

    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b31f_8016BD14_0();
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x200) != 0)
    {
        if (*(u8 **)(c + 0x2C) == D_b31f_801746A4)
        {
            p[0x9A] = 0xD;
            p[0x9B] = 1;
            *(u32 *)(p + 0x8C) = 0;
            *(s32 *)(d + 0x1C) &= 0xFFFBFFFF;
            return;
        }
        if (func_800AA924(p, b, c, D_b31f_8017469C) != 0)
        {
            return;
        }
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        if (p[0x9A] != 0xE)
        {
            if (p[0xB3] == 0)
            {
                if (*(u8 **)(c + 0x2C) != D_b31f_8017467C)
                {
                    *(u8 **)(c + 0x2C) = D_b31f_8017467C;
                    func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_8017467C), 0);
                }
            }
            else
            {
                if (*(u8 **)(c + 0x2C) != D_b31f_80174684)
                {
                    *(u8 **)(c + 0x2C) = D_b31f_80174684;
                    func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174684), 0);
                }
            }
            p[0x9A] = 0xE;
        }
        *(u16 *)(p + 0x98) &= 0xFFF3;
        if (p[0xB4] == 0 && (*(u16 *)0x80013714 & 8) == 0)
        {
            if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, D_b31f_801746C4) != 0)
            {
                return;
            }
        }
        else if (*(s16 *)(d + 0x64) != 0)
        {
            g = (u8 *)&D_80083460;
            if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
            {
                *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
            }
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            func_b31f_8016DAA4(p, b, c, d);
            *(u8 **)(c + 0x2C) = D_b31f_8017467C;
            func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_8017467C), 0);
            *(s32 *)(p + 0x90) = 0;
            return;
        }
        if ((s16)func_800A1C58(d) != 0)
        {
            *(s32 *)(d + 0x18) = 0;
            D_8008346C = 0;
        }
    }
    n = func_8009FB34(c[0x24], c[0x25]);
    c[0x26] = n;
    if (*(s8 *)(d + 0x6D) > 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x20) != 0)
        {
            func_800A9A0C(d);
            return;
        }
        if (*(u16 *)(c + 0x24) == D_80082EA4)
        {
            func_b31f_8016BF74(p, b, c, d);
            return;
        }
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((D_80083462 & 0x2000) != 0)
            {
                if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
                {
                    return;
                }
            }
            if ((*(u16 *)0x80013714 & 8) != 0)
            {
                func_b31f_8016EF10(p, b, c);
                d[0x71] &= 0x7F;
                func_800A9A0C(d);
                *(u16 *)(d + 0x46) &= 0x7FFF;
                return;
            }
            if ((s16)func_b31f_8016C98C(p, b, c, 0) == 0)
            {
                return;
            }
            *(u16 *)(d + 0x46) |= 0x4000;
            if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
            {
                func_b31f_8016BF74(p, b, c, d);
                return;
            }
        }
        switch (*(u16 *)(d + 0x46) & 0x3FFF)
        {
        case 8:
        case 9:
            if ((s16)func_b31f_8016C720(p, b, c, d) == 0)
            {
                func_b31f_8016C8AC(p, b, c, d);
            }
            return;
        case 5:
        case 6:
        case 7:
            ((UnkDngB09A28 *)(d + 0x28))->unk_02 = func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
            if (*(u8 *)(D_800814A8 + 0x9A) == 0x11)
            {
                func_800AAF00(p, b, c, D_b31f_801746BC, (u32)func_b31f_8016B778);
                return;
            }
        case 12:
            func_800A9A0C(d);
            return;
        case 1:
        case 2:
        case 3:
            func_800AAF00(p, b, c, D_b31f_801746BC, (u32)func_b31f_8016B778);
            return;
        default:
            func_b31f_8016BF74(p, b, c, d);
            return;
        }
    }
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x2000) == 0)
    {
        if ((*(u16 *)0x80013714 & 8) == 0)
        {
            if ((s8)n < 0 || (D_800E2970_s[(s8)n].unk_0C & 2) == 0)
            {
                if ((v & 0x430) == 0)
                {
                    t80 = D_80082E80;
                    if ((s16)func_8009FD7C(c[0x24], c[0x25], t80[0x24], t80[0x25]) != 0)
                    {
                        *(s16 *)(d + 0x2A) = func_800A0818(c[0x24], c[0x25], t80[0x24], t80[0x25], &x);
                    }
                }
            }
        }
    }
}

/* Advance the record one step along its stored 0x74/0x7C trail: the 0.956
   relink of the landed func_b25_801724B0 (csrc/ovl_dng_b25.c, 143 words).
   Read b25's comment for the shape -- the inverted func_b31f_8016C698 gate,
   `t = (s16)func_8009A66C(...)' cast AT THE ASSIGNMENT, and THE DIVISOR IN
   THE TAIL BEING `t' REUSED rather than a separate local. The merged divisor
   was RE-MEASURED on this body and holds harder here than on b25's: a
   separate `s32 n' for it is 153 words and 41 aligned differences here
   against b25's 144 / 18. The inverted gate and the cast-at-the-assignment
   were carried over unmeasured; b25 priced the cast on its own body at 8.

   FOUR DELTAS FROM b25, AND THE LAST ONE IS THE ONLY ONE THAT TOOK WORK.

   1. The facing table is the bank-local D_b31f_80174674, not the resident
      D_800E2348.
   2. b25's trailing `*(s16 *)(p + 0x9E) = 0;' after func_80047784 IS ABSENT
      here -- this listing has no `sh $zero, 0x9E($s4)'.
   3. A NEW PRE-TEST BLOCK between the two halves of b25's `&&', so the
      0x8A test is NESTED rather than `&&'-joined:
      `if (p[0x9A] != 0xF) { *(s32 *)(p + 0x90) = 0; b->unk_14 = 0;
      p[0x9D] = 0; }'. That is the `lbu $v0, 0x9A($s4)' / `addiu $s5, $zero,
      0xF' / `beq $v0, $s5' head and the three stores behind it, 7 words.
   4. THE `p[0x9A] = 0xF' ARM IS WRITTEN TWICE, under a SPLIT gate -- `if
      (t == 3) { if (gate) call; else p[0x9A] = 0xF; } else p[0x9A] = 0xF;'
      -- not once under b25's three-term `&&'. MEASURED: b25's single-arm
      spelling is 149 words and 19 aligned differences here, and every one of
      those 19 rows is this one cause. Duplicating the arm gives 0xF two
      references far apart, so allocno_compare hands the constant a
      callee-saved register of its own: the target keeps 0xF in $s5 for the
      whole body (shared with the new pre-test's compare), pushes `b' out to
      $s6, and pays the extra `sw $s5, 0x2C($sp)' / `lw $s6, 0x30($sp)'
      frame pair. Those two words plus the duplicated `sb' are exactly the
      three this body has over the single-arm spelling, and the `t != 3' arm
      is the one that gets $s5 while the inner gate's arm rematerialises 0xF
      into $v0 in its two branch delay slots. Probably macro residue: the
      three-term gate reads like a configuration macro collapsing to two
      nested tests.

   152 words, 0 differing, 0 aligned differences. No jump table and no rodata
   of its own -- the listing opens at `glabel'. The second parameter is
   written through once (b->unk_14) and otherwise only passed on. */
void func_b31f_8016BD14(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 r;
    s32 t;
    s32 x;
    s32 y;

    if (*(s8 *)(d + 0x71) > 0)
    {
        if (p[0x9A] != 0xF)
        {
            *(s32 *)(p + 0x90) = 0;
            b->unk_14 = 0;
            p[0x9D] = 0;
        }
        if (d[0x71] > *(s16 *)(d + 0x8A))
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_80174674)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174674;
                func_80047784(c, D_b31f_80174674[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            }
            x = c[0x24];
            y = c[0x25];
            func_8009A3D0(x, y, (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            r = func_800A0818(x, y, *(d + *(s16 *)(d + 0x8A) + 0x74), *(d + *(s16 *)(d + 0x8A) + 0x7C), (u16 *)(p + 0x98));
            t = (s16)func_8009A66C((s16)r, c, d, 0x20);
            c[0x24] = *(d + *(s16 *)(d + 0x8A) + 0x74);
            c[0x25] = *(d + *(s16 *)(d + 0x8A) + 0x7C);
            *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x8A) + 1;
            func_8009A21C(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            *(s16 *)(d + 0x2A) = r;
            if (t == 3)
            {
                if ((D_80083462 & 0x80) == 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
                {
                    func_b31f_8016C698(p, b, c, d);
                }
                else
                {
                    p[0x9A] = 0xF;
                }
            }
            else
            {
                p[0x9A] = 0xF;
            }
            *(s32 *)(p + 0x8C) = 0;
            *(u32 *)(d + 0x1C) |= 0x40000000;
            if ((D_80083462 & 0x80) != 0)
            {
                *(s16 *)(p + 0x96) = 0;
            }
            else
            {
                *(s16 *)(p + 0x96) = 8;
                t = d[0x71];
                if (t > 0)
                {
                    *(s16 *)(p + 0x96) = 8 / t;
                }
            }
        }
    }
}

/* The banked room script's walk step: a 457-word relink of the same source as
   the landed func_b25_801726EC (csrc/ovl_dng_b25.c, 456 words, ratio 0.997).
   READ THAT COMMENT FIRST -- the four source deltas it documents from the
   466-word variant (s32 `i', D_8006CD00[i] named inline with no `s16 *tbl'
   local, D_8006CCD8 hoisted into `tb' and indexed `*(u8 *)(kk + (s32)tb)'
   with kk first, and `i = (s16)func_800BCB04(...)') all hold here verbatim
   and are not repeated.

   LISTING-AGAINST-LISTING, THIS COPY DIFFERS FROM b25'S IN EXACTLY THREE
   PLACES and they account for the one extra word:

   1. the bank-local callee is func_b31f_8016C720, not func_b25_80172E80;
   2. func_8009A66C, not func_8009A8C0, at BOTH walk-step sites;
   3. THE ONE WORD. b25's second top-level arm tests the already-loaded
      `v' -- `andi $v0, $v1, 0x2000' -- where this copy reloads a byte from
      `p': `lbu $v0, 0xB2($s5)' plus the load-delay `nop'. So the gate is
      `p[0xB2] != 0', not `(v & 0x2000) != 0'. $v1 still carries `v' into the
      arm's `(v & 0x20000)' test below, which is why only the one word moves.

   457 words, 0 differing, on the first compile with those three changes.

   THREE OF b25'S FACTS RE-MEASURED ON THIS BODY, ONE CHANGE AT A TIME, AND
   ALL THREE HOLD: `s16 i' in place of `s32 i' is 469 words / 144 aligned
   differences; `tb[kk]' in place of `*(u8 *)(kk + (s32)tb)' is 457 words / 1
   aligned difference, the `addu $v1, $a0, $s7' coming out `addu $v1, $s7,
   $a0'; and dropping the `cc2' do-while(0) reference bump for a plain
   `*(s32 *)(d + 0x14) |= 0x80000000;' is 457 words / 4 aligned differences.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   The second parameter is never read and still has to be declared and passed
   on. */
void func_b31f_8016BF74(u8 *p, void *b, void *c, u8 *d)
{
    u8 *g;
    s32 cc2;
    u8 *g2;
    s32 e;
    u8 *t;
    u8 *t80;
    u16 *w;
    s16 f;
    s32 i;
    s16 m;
    s32 s;
    s32 v;
    s32 j;
    s32 k;
    s32 kk;
    s32 x;
    s32 y;
    u8 *tb;

    g = (u8 *)&D_80083460;
    f = 0;
    if ((*(u16 *)(g + 0x2) & 0x4000) != 0 || *(s8 *)(d + 0x71) >= 0)
    {
        if (d[0x12] >= 2 || (s16)func_b31f_8016C720(p, (UnkVec *)b, (u8 *)c, d) == 0)
        {
            func_800A9A0C(d);
            return;
        }
        if (*(u8 **)(g + 0xC) == d)
        {
            *(u16 *)(d + 0x46) = 0xC008;
        }
        return;
    }
    if ((*(u16 *)(g + 0x2) & 0x2000) == 0)
    {
        return;
    }
    func_800A19E4((s32)c, d, 3, 6, p + 0x9C);
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x410) != 0)
    {
        if ((v & 0x400) != 0)
        {
            e = (s32)func_800A02AC(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25));
            if (e != 0)
            {
                t = *(u8 **)(e - 0x14);
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t[0x24], t[0x25], (u16 *)(p + 0x98));
                d[0x71] &= 0x7F;
                return;
            }
            cc2 = 0x80000000;
            if (*(s32 *)(d + 0x14) >= 0)
            {
                do
                {
                    *(s32 *)(d + 0x14) |= cc2;
                } while (0);
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
        }
        else
        {
            if (func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A)) != NULL)
            {
                d[0x71] &= 0x7F;
                return;
            }
        }
    }
    else if (p[0xB2] != 0)
    {
        if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            if ((v & 0x20000) != 0)
            {
                k = ((d[0x45] + ((s16)(*(u16 *)(D_800814A8 + 0x2A)) >> 9)) & 7) * 2;
                x = D_80082E80[0x24] + *(u16 *)(k + (s32)D_8006CCD8);
                y = D_80082E80[0x25] + *(u16 *)(k + (s32)D_8006CCE8);
                if (*(u8 *)(c + 0x24) == (u16)x && *(u8 *)(c + 0x25) == (u16)y)
                {
                    d[0x71] &= 0x7F;
                    return;
                }
                w = (u16 *)(p + 0x98);
                m = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), x, y, w);
                *(s16 *)(d + 0x2A) = m;
                if ((s16)func_8009A66C(m, c, d, 0x20) <= 0)
                {
                    *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25], w);
                }
                if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25]) != 0)
                {
                    f = 1;
                }
            }
            else
            {
                func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
            }
        }
    }
    else
    {
        j = *(s8 *)(c + 0x26);
        if (j >= 0 && (D_800E2970_s[j].unk_0C & 2) != 0)
        {
            func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
        }
        else if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
        {
            e = (s32)func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A));
            if (e != 0 && (*(s32 *)(e + 0x1C) & 0x2000) != 0 && func_800A0134((u8 *)e, d) < 0x81 &&
                func_8009A540(((s16)(*(u16 *)(d + 0x2A)) >> 9) & 0xFFFF, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25),
                              (s16)(*(u16 *)(d + 0x88) - 0x20)) != 0)
            {
                d[0x71] &= 0x7F;
                return;
            }
            if ((*(s32 *)(d + 0x1C) & 0x20000) != 0)
            {
                t80 = D_80082E80;
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t80[0x24], t80[0x25],
                                                   (u16 *)(p + 0x98));
                if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t80[0x24], t80[0x25]) != 0)
                {
                    if (func_800A0134((u8 *)D_800814A8, d) < 0x81 &&
                        func_8009A540(((s16)(*(u16 *)(d + 0x2A)) >> 9) & 0xFFFF, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25),
                                      (s16)(*(u16 *)(d + 0x88) - 0x20)) != 0)
                    {
                        d[0x71] &= 0x7F;
                        return;
                    }
                }
            }
            else
            {
                func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
            }
        }
    }
    i = 0;
    tb = (u8 *)D_8006CCD8;
    do
    {
        e = *(s16 *)(d + 0x2A);
        if ((*(u16 *)(p + 0x98) & 2) != 0)
        {
            s = e - D_8006CD00[i];
        }
        else
        {
            s = e + D_8006CD00[i];
        }
        if ((s16)func_8009A66C((s16)s, (u8 *)c, d, 0x20) > 0)
        {
            if (i >= 3 && f != 0)
            {
                d[0x71] &= 0x7F;
                return;
            }
            *(s16 *)(d + 0x2A) = s;
            *(d + (d[0x71] & 0x7F) + 0x74) = *(u8 *)(c + 0x24);
            *(d + (d[0x71] & 0x7F) + 0x7C) = *(u8 *)(c + 0x25);
            d[0x71]++;
            func_8009A3D0(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
            *(u8 *)(c + 0x24) += *(u8 *)(kk + (s32)tb);
            *(u8 *)(c + 0x25) += *(u8 *)(kk + (s32)D_8006CCE8);
            func_8009A21C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            break;
        }
        if (i == 0 && D_80082EA4 != *(u16 *)(c + 0x24))
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
        }
        i++;
    } while (i < 8);
    if (i >= 8)
    {
        d[0x71] &= 0x7F;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A9A0C(d);
        return;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    p[0x9C] = *(u8 *)(c + 0x26);
    d[0x6D]--;
    g2 = (u8 *)&D_80083460;
    *(u16 *)(g2 + 0x8) += 1;
    if (*(s8 *)(d + 0x6D) == 0)
    {
        d[0x71] &= 0x7F;
        return;
    }
    i = (s16)func_800BCB04((*(u8 *)(c + 0x24) << 6) | 0x20, (*(u8 *)(c + 0x25) << 6) | 0x20, (s16)(*(u16 *)(d + 0x88) - 0x20));
    if (i < 0x200)
    {
        *(s16 *)(d + 0x88) = i;
    }
}

/* csrc/ovl_dng_b05.c's func_b05_80171D6C facing-table installer on the
   bank-local D_b31f_801746D4, with a *(s32 *)(p + 0x90) = 0 / b->unk_14 = 0 /
   p[0x9D] = 0 tail. The table base is a pointer local because it is used
   twice -- stored at c+0x2C and indexed. 34 words, 0 differing, first
   compile. */
void func_b31f_8016C698(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    p[0x9A] = 0x10;
    p[0x9B] = 0;
    t = D_b31f_801746D4;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    *(s32 *)(p + 0x90) = 0;
    b->unk_14 = 0;
    p[0x9D] = 0;
}

/* Can the record step onto the slot it is facing, and if so close on it:
   func_b04_80172270 (csrc/ovl_dng_b04.c) with its D_80175140 re-dress and
   func_80047784 call removed and d[0x85] set to 4 rather than 0 -- so the
   whole func_800A04F0 / func_800A2CB8 / func_800A0134 / func_800A2B5C
   interrogation, the func_800C7930 push, state 0x11 and the func_8009C93C
   re-aim are that function's verbatim. 99 words, 0 differing, first compile.
   Three of the twin's facts were carried over unmeasured because of that:
   the 8-byte `unused' local that makes the frame 0x40, the shared `-1' exit
   living in the SECOND func_800A2B5C test, and func_800A04F0 coming through
   the unit's `_r' alias with an `s16' fourth parameter.

   THIS UNIT'S FORWARD DECLARATION OF THIS FUNCTION HAD TO BE WIDENED from
   `s32 func_b31f_8016C720(u8 *p, void *b, void *c, u8 *d)' to the real
   `(u8 *p, UnkVec *b, u8 *c, u8 *d)'. Its only caller, func_b15_801721D8
   below, passes `void *' arguments that convert implicitly, so no call site
   changed; every landed body in this unit was re-verified afterwards and all
   are still 0 differing, func_b15_801721D8's 466 words included.
   THIS COPY'S OWN CONSTANT: 0x4 -> 0x6.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
s32 func_b31f_8016C720(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *t;
    s32 unused[2];

    d[0x71] &= 0x7F;
    g = (u8 *)&D_80083460;
    if ((*(u16 *)(g + 0x2) & 0x2000) != 0)
    {
        goto fail;
    }
    t = func_800A04F0_r(d, c[0x24], c[0x25], *(s16 *)(d + 0x2A));
    if ((s16)func_800A2CB8(d, t) == 0)
    {
        return 0;
    }
    if ((*(u16 *)(g + 0x2) & 0x2000) != 0)
    {
        goto fail;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0 && (*(u16 *)(g + 0x2) & 0x8) != 0)
    {
        goto fail;
    }
    if ((u16)(0x40 + -func_800A0134(t, d)) > 0x80)
    {
        return 0;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        goto fail;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
    fail:
        return -1;
    }
    p[0x9A] = 0x11;
    p[0x9B] = 0;
    *(s32 *)(p + 0x8C) = 0;
    d[0x84] = 0x7C;
    d[0x85] = 6;
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, 0);
    return 1;
}

/* State 8..10's second half, the 0.982 relink of the landed func_b01_80172548
   (csrc/ovl_dng_b01.c, 56 words) -- read that comment for the shape: the
   two func_800A2B5C tests on either side of the func_800C7930 push, both
   compared as halfwords, and the actor stores in listing order 0x8C, 0x9A,
   0x9B. Two deltas, both read off this unit's own listing:

   1. THE `*(s16 *)(p + 0x96) = 0' STORE IS ABSENT HERE. b01 emits
      `sh $zero, 0x96($s1)' after the 0x9B store; this listing goes straight
      from `sb $zero, 0x9B($s1)' to the 0x6D reload.
   2. `d[0x85] = 6', not b01's 0. The listing has
      `addiu $v0, $zero, 0x6' / `sb $v0, 0x85($s0)' where b01 has
      `sb $zero, 0x85($s0)'. 6 is this object's constant throughout --
      func_b31f_8016C720 above carries the same 0x4 -> 0x6 re-dress.

   56 words, 0 differing, on the first compile with those two changes.

   MEASURED AND FREE, so it is NOT the reason this lands: the D_80083462
   gate. Written through func_b31f_8016C720's pointer form instead,
   `*(u16 *)((u8 *)&D_80083460 + 0x2) & 0x2000', this body is also 56 words
   and 0 aligned differences -- gcc folds the two to the same `lui %hi' /
   `lhu %lo' pair, so the listing cannot tell them apart and the symbol
   spelling below is a readability choice only.

   MEASURED AND LOAD-BEARING: the two tail stores in the order 0x84 then
   0x85. Swapped they are 56 words and 4 aligned differences.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016C8AC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    d[0x71] &= 0x7F;
    if ((D_80083462 & 0x2000) != 0)
    {
        return;
    }
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    func_800C7930(d - 0x20, (u8 *)b, 8, 0x300);
    if ((s16)func_800A2B5C(d) != 0)
    {
        return;
    }
    *(s32 *)(p + 0x8C) = 0;
    p[0x9A] = 0x11;
    p[0x9B] = 0;
    d[0x6D] -= 1;
    func_8009C93C(d, c, *(s16 *)(d + 0x2A), 1, NULL);
    d[0x84] = 0x7C;
    d[0x85] = 6;
}

/* The +0x9A state dispatcher behind func_800ADDA0's answer: the 0.847 relink
   of the landed func_b57_801731CC (csrc/ovl_dng_b57.c, 81 words). 96 words,
   0 differing, on the first compile. One bank-local delta -- the arm callee
   is func_b31f_8016BF74, this unit's walk step, rather than
   func_b57_801726C8 -- and one new block:

   THE 15 EXTRA WORDS ARE AN OUTER `*(u16 *)(p + 0xAE) != 0' GATE around the
   func_800ADDA0 call and the `(s16)d' arm, with `r = 0' as its ELSE. b57
   calls func_800ADDA0 unconditionally.

   ALL THREE OF b57'S FACTS HOLD, re-measured on this body:

   | spelling                                      | words | aligned diffs |
   | as written below                              |  96   |      0        |
   | no `p = a' local, `a' at every use            |  90   |     30        |
   | `if (d != 0)' instead of `(s16)d != 0'        |  94   |      5        |
   | case 2 emitted before case 0                  |  94   |     16        |

   b57 priced those three at 8, 59 and 47 on its own body.

   TWO FACTS OF THIS COPY'S OWN, both measured:

   * THE a/p SPLIT IS WIDER THAN b57'S. b57 names `p' at every use after the
     copy; here case 0's `a[0x9A] = 0xE' and case 2's FIRST ARGUMENT name the
     PARAMETER `a' instead. That is the `sb $v0, 0x9A($s1)' and the
     `addu $a0, $s1, $zero' in the case-2 dispatch's delay slot, where every
     other reference is $s0. b57's uniform `p' at those two sites is 90 words
     and 27 aligned differences.
   * `r = 0' MUST BE THE GATE'S `else' ARM, not an initialiser above the
     gate: `r = 0;' before the `if' is 96 words and 7 aligned differences.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
s32 func_b31f_8016C98C(u8 *a, void *b, void *c, s32 d)
{
    u8 *p;
    s16 r;

    p = a;
    if (*(u16 *)(p + 0xAE) != 0)
    {
        r = func_800ADDA0(b, c, p, 3, 6, (s32)(p + 0x9C));
        if (r < 0)
        {
            return 0;
        }
        if ((s16)d != 0)
        {
            func_b31f_8016BF74(p, b, c, p);
            return 0;
        }
    }
    else
    {
        r = 0;
    }
    switch (r)
    {
    case 0:
        a[0x9A] = 0xE;
        func_800A9A0C(p);
        return 0;
    case 2:
        func_b31f_8016BF74(a, b, c, p);
        return 0;
    case 1:
        p[0x71] &= 0x7F;
        if ((s16)func_800A2BDC(p) != 0)
        {
            *(u16 *)(p + 0x46) &= 0x7FFF;
            return 0;
        }
    default:
        p[0x71] &= 0x7F;
        if ((D_80083462 & 8) == 0)
        {
            return 1;
        }
        *(u16 *)(p + 0x46) &= 0x7FFF;
        return 0;
    }
}

/* func_800D9884 (csrc/ovl_dungeon_800D50FC.c) minus its trailing D_80083462
   test, in the 29-word form: the 0.933 relink of the landed
   func_b44_8017291C (csrc/ovl_dng_b44.c, 31 words) WITH ITS
   `func_800AD594(d, 5)' CALL DROPPED. That is the whole 31-to-29 delta -- the
   listing goes straight from `beqz $v0' (with a bare `nop' in its delay slot
   where b44 sets up $a0) to `jal func_800A4ACC', so there is no 0x4/0x5
   per-object constant to re-dress in this copy at all. The outer gate's
   failure falls through to the epilogue and the inner gate's failure returns,
   so both branches land on the same word; the inner result is read as a
   halfword (`sll 16' with no `sra', then `blez').

   29 words, 0 differing, first compile.

   MEASURED AND FREE, so it is NOT the reason this lands: the handler store's
   cast. `*(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;', the spelling the
   14-word installers further down this unit use, is also 29 words and 0
   aligned differences.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   func_b31f_801703A4 below is the 1.000 dngfam clone of this body with
   func_b31f_8016F78C as the installed handler. */
void func_b31f_8016CB0C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    if (func_800AB1C0(p, b, c, d) != 0)
    {
        func_800A4ACC(d);
        if ((s16)func_800AD9B4(c, d) <= 0)
        {
            return;
        }
        *(void **)(p + 0x8C) = func_b31f_8016B778;
        *(s32 *)(p + 0x90) = 0;
    }
}

/* The banked room script's fall-and-land state machine, 213 words,
   0 differing: the 0.905 relink of the landed func_b28_801724E8
   (csrc/ovl_dng_b28.c, 218 words). Read that comment -- and through it
   func_800D991C's -- for the shape. Deltas, all read off this listing:

   1. CASE 0 HAS NO GATE AT ALL. b28's c + 0x4 / 0x1000 / 0xE000 pair is
      absent and the dispatch falls straight into the 0x98 / 0x1C / 0x9E /
      0xA0 setup.
   2. The drift shift is 10, not b28's 9: `-func_800644B8(step * 409) << 10'.
      The accumulator is p + 0xA0, as in b28.
   3. CASE 2 CARRIES NO DRESS. b28 re-dresses from D_80174520 between
      func_800A2B04 and the bump; this listing goes straight to the bump.
   4. THERE IS A CASE 3, which b28 does not have: a two-table dress picked by
      p[0xB3] -- D_b31f_8017467C when it is zero, D_b31f_80174684 otherwise
      -- each arm guarded by its own `*(u8 **)(c + 0x2C) !=' test.
   5. The shared tail has NO func_800AD594 call, and installs
      func_b31f_8016B778.

   CASE 3 IS WRITTEN AS TWO DUPLICATED ARMS, NOT A TERNARY, and that is this
   body's one real fight. As `t = p[0xB3] ? A : B;' followed by ONE dress
   block it is 213 words and 51 aligned differences: with the arms duplicated
   cross-jumping merges the two dress blocks from the `beq' onward by itself
   and leaves each arm only its own `lw $v1, 0x2C($s1)' and
   `addiu $a1, %lo(table)', which is exactly the listing, whereas the ternary
   puts that `lw' once after the join and moves everything behind it.
   Probably macro residue: a dress-if-changed macro taking the table as its
   argument.
   AND THE ARMS GO THE OTHER WAY ROUND FROM THE OBVIOUS READING: the `then'
   is `p[0xB3] == 0' with D_b31f_8017467C. Spelled `if (p[0xB3] != 0)' first
   it is 213 words and 3 aligned differences -- the two `lui's and the
   `beqz'/`bnez'.

   BOTH OF b28'S STATED FACTS HOLD, re-measured here one change at a time:
   the first numerator as THREE statements (`u = c[0x24] << 6;
   w = b + 0x2 - 0x20; u -= w;') while the second stays inline is worth 1
   aligned difference, and the tail guard as NESTED IFS rather than an `&&'
   chain is worth 10.

   THE PROLOGUE SAYS THE ALLOCATION MOVED: the same frame (-0x38) and the
   same four saves as b28, but the SAVE ORDER is $s0 $s2 $s1 $s3 against
   b28's $s0 $s1 $s2 $s3 -- `b' and `c' hold each other's callee-saved
   register. Nothing needed doing about it here, but no allocation device
   should be carried either way between these two bodies.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016CB80(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    s32 u;
    s32 w;
    s32 v;
    u16 x;

    switch (p[0x9B])
    {
    case 0:
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x8000000;
        *(s16 *)(p + 0x9E) = 5;
        *(s32 *)(p + 0xA0) = 0;
        p[0x9B] += 1;
    case 1:
        *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA0);
        if (*(s16 *)(p + 0x9E) != 0)
        {
            u = c[0x24] << 6;
            w = *(s16 *)((u8 *)b + 0x2) - 0x20;
            u -= w;
            b->unk_0C = (u << 16) / *(s16 *)(p + 0x9E);
            w = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - w) << 16) / *(s16 *)(p + 0x9E);
            *(s32 *)(p + 0xA0) = -func_800644B8(*(s16 *)(p + 0x9E) * 409) << 10;
        }
        *(s32 *)(p + 0x90) += *(s32 *)(p + 0xA0);
        if ((*(s16 *)(p + 0x9E) -= 1) < 0)
        {
            *(s32 *)(p + 0x90) = 0;
            *(u16 *)(p + 0x98) &= ~8;
            *(s32 *)(d + 0x1C) |= 0x8000000;
            p[0x9B] += 1;
        }
    case 2:
        if ((*(s32 *)(d + 0x1C) & 0x8000000) != 0)
        {
            *(u16 *)(p + 0x98) &= ~8;
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            p[0x9B] += 1;
        }
        break;
    case 3:
        if (p[0xB3] == 0)
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_8017467C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_8017467C;
                func_80047784(c, D_b31f_8017467C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            }
        }
        else
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_80174684)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174684;
                func_80047784(c, D_b31f_80174684[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            }
        }
        break;
    }

    if ((*(s16 *)(p + 0x96) -= 1) > 0)
    {
        return;
    }
    b->unk_14 = 0;
    b->unk_10 = 0;
    b->unk_0C = 0;
    func_800A2B04(b, c[0x24], c[0x25]);
    func_800A4ACC(d);
    g = (u8 *)&D_80083460;
    if (*(s16 *)(g + 0x8) != 0)
    {
        *(u16 *)(g + 0x8) -= 1;
    }
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x2000) != 0)
    {
        if ((*(u16 *)(d + 0x46) & 0x8000) != 0)
        {
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
    }
    else if ((v & 0x410) == 0)
    {
        if ((v & 0x20000) != 0)
        {
            *(s16 *)(d + 0x2A) = func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
        }
    }
    if ((s16)func_800AD9B4(c, d) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
        func_800A9A04(d);
    }
}

/* The same two-gate handler installer as func_b31f_8016DB08 above and as the
   landed func_b57_80175140 (csrc/ovl_dng_b57.c, 25 words, ratio 0.958), with
   TWO listing-measured deltas. The outer gate is func_800AB378, called with
   no arguments at all so the four incoming registers reach it untouched; and
   THE INNER RESULT IS NOT TESTED -- where b57 and 8016DB08 have
   `sll $v0, $v0, 16' / `blez' after the func_800AD9B4 call, this listing goes
   straight from the `jal' to the `lui %hi(func_b31f_8016B778)', so the two
   words of difference ARE the dropped `(s16)x > 0' gate and func_800AD9B4 is
   called for its effect only. The second parameter is never mentioned.
   23 words, 0 differing, first compile. No jump table and no rodata of its
   own -- the listing opens at `glabel'. */
void func_b31f_8016CED4(u8 *p, void *b, void *c, void *d)
{
    if (func_800AB378() != 0)
    {
        func_800AD9B4(c, d);
        *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
    }
}

void func_b31f_8016CF30(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *e;
    u8 *r;
    s16 n;
    s32 i;

    switch (p[0x9B])
    {
    case 0:
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        *(s16 *)(p + 0x96) = 0;
        p[0x9B] += 1;
        if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
        {
            break;
        }
    case 1:
        *(s16 *)(p + 0x96) = 0;
        p[0x9B] += 1;
        *(u8 **)(c + 0x2C) = D_b31f_801746B4;
        func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_801746B4), 0);
    case 2:
        n = *(u16 *)(p + 0x96) + 1;
        *(s16 *)(p + 0x96) = n;
        if (n == 0xA || (*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            func_8009C12C(d, c, *(s16 *)(d + 0x2A), 1);
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
        }
        if (*(s16 *)(p + 0x96) == 8)
        {
            func_800A56E0(0x804);
        }
        break;
    case 3:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            break;
        }
        if (D_800E3D7C[0x28] < 2)
        {
            func_b31f_8016AD00();
            *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
            g = (u8 *)&D_80083460;
            *(u16 *)(g + 0xA) += 1;
            *(s32 *)(g + 0xC) = 0;
            *(u16 *)(d + 0x46) &= 0x7FFF;
            D_80013714 |= 8;
            func_800353F4((u32)D_800F93AA);
            d[0x6D] = 0;
            p[0x9B] = 0;
            for (i = 0; i < 2; i++)
            {
                e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC);
                if (e != NULL)
                {
                    func_b31f_8016A908(e);
                    r = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
                    *(u32 *)(r + 0x10) |= 0x80000000;
                }
            }
        }
        else
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
            D_8008346C = 0;
            func_800A4ACC(d);
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
        break;
    }
}

/* Install func_b31f_8016B778, decrement D_80083460's +0xA counter and clear
   the +0x46 re-facing bit of the fourth argument. 14 words, 0 differing,
   first compile. The `(u8 *)&D_80083460' pointer local is this unit's idiom
   (func_b31f_801704A0 and six other landed bodies here). Same four-parameter
   signature and same +0x46 clear as the thirteen-copy class below, so the
   arity evidence there covers this one too. */
void func_b31f_8016D1CC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;

    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    g = (u8 *)&D_80083460;
    *(u16 *)(g + 0xA) -= 1;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

void func_b31f_8016D204(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *t;
    u8 *q;
    s16 n;
    s32 goal;
    s32 now;

    switch (p[0x9B])
    {
    case 0:
        func_800AD4D0(d);
        *(s16 *)(p + 0x96) = 0xC;
        p[0x9B] += 1;
        if (d[0x28] == 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            if (p[0xB4] != 0)
            {
                p[0x9B] = 0;
                *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
                return;
            }
            p[0x9B] = 0;
            func_800AAA54(p, b, c, D_b31f_801746CC);
            return;
        }
        if (*(u16 *)(c + 0x14) & 0x8000)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] = 3;
        }
        return;
    case 1:
        n = *(u16 *)(p + 0x96) - 1;
        *(s16 *)(p + 0x96) = n;
        if (n >= 0xB)
        {
            b->unk_0C = *(s16 *)(((*(u16 *)(d + 0x6A) >> 8) & 0xE) + (s32)D_8006CCD8) << 20;
            b->unk_10 = *(s16 *)(((*(u16 *)(d + 0x6A) >> 8) & 0xE) + (s32)D_8006CCE8) << 20;
            *(u16 *)(c + 0x14) |= 0x800;
        }
        else if (n >= 7)
        {
            b->unk_0C /= 4;
            b->unk_10 /= 4;
        }
        else if (n >= 2)
        {
            b->unk_10 = 0;
            b->unk_0C = 0;
        }
        else if (n == 1)
        {
            *(u16 *)(c + 0x14) &= 0xF7FF;
        }
        else if (n == 0)
        {
            *(s16 *)(p + 0x96) = 4;
            p[0x9B] += 1;
        }
        return;
    case 2:
        if (*(s16 *)(p + 0x96) != 0)
        {
            goal = c[0x24] << 6;
            now = *(s16 *)((u8 *)b + 0x2) - 0x20;
            goal -= now;
            b->unk_0C = (goal << 16) / *(s16 *)(p + 0x96);
            now = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - now) << 16) / *(s16 *)(p + 0x96);
        }
        if ((*(s16 *)(p + 0x96))-- > 0)
        {
            return;
        }
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        p[0x9B] += 1;
        return;
    case 3:
        b->unk_14 = 0;
        b->unk_10 = 0;
        b->unk_0C = 0;
        func_800A2B04(b, c[0x24], c[0x25]);
        if (d[0x28] == 0)
        {
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            if (p[0xB4] == 0)
            {
                p[0x9B] = 0;
                func_800AAA54(p, b, c, D_b31f_801746CC);
                return;
            }
            p[0x9B] = 0;
            *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
            return;
        }
        q = *(u8 **)(c + 0x2C);
        if (q == D_b31f_801746C4)
        {
            if (p[0xB3] == 0)
            {
                t = D_b31f_8017467C;
            }
            else
            {
                t = D_b31f_80174684;
            }
            if (q != t)
            {
                *(u8 **)(c + 0x2C) = t;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)t), 0);
            }
        }
        g = (u8 *)&D_80083460;
        if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
        {
            *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
        }
        *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
        return;
    }
}

/* The +0x8C handler's frame counter: bump the payload's +0x9B state byte; on
   the FIRST frame drop the top bit of D_80083460's +0x10 word if it still
   names this handler's own actor, and from the FIFTH frame on -- while
   D_80083460's +0xA counter is clear -- spawn the 0x12 helper through
   func_b31f_8016AD00, set the payload's +0xB4, raise that counter, reset
   +0x9B and hand the actor to func_b31f_8016B778. 49 words, 0 differing.

   TWO FACTS, both about DECLARATIONS rather than statements:
   | spelling                                               | words | aligned |
   | `u8 v' and TWO pointer locals, as written below        |   49  |    0    |
   | ONE pointer local assigned in both arms                |   49  |    3    |
   | `s32 v'                                                |   48  |   40    |
   1. THE STATE BYTE MUST BE A `u8' LOCAL. As an `s32' the `andi $v0, 0xFF'
      after the increment disappears -- the value is only ever stored back
      through an `sb' -- and with it the `== 1' and `< 5' tests change shape
      and the body is a word short. The truncation survives on ONE set here,
      without the two-sets rule, because `(plus (zero_extend lbu) 1)' has
      nonzero_bits 0x1FF and both tests need the low byte.
   2. D_80083460 NEEDS TWO POINTER LOCALS, one per arm. This is
      func_b31f_8016A928's fact above at a third of the price: with one local
      covering both arms, global-alloc sees a range that crosses the
      func_b31f_8016AD00 call and gives it $s0 for BOTH arms, where the
      target's first arm -- which contains no call -- uses the caller-saved
      $a0. All three rows are that register. The constant 1 is SHARED
      between the two blocks and the target keeps it in $s2, which happens by
      itself from writing `1' in the test and in the +0xB4 store.

   `p[0x9B] = v - 1' in the second arm emits no arithmetic: combine folds
   `(lbu + 1) - 1' back to the raw `lbu' result, which is the `sb $v1' the
   listing shows.

   ARITY: four parameters and the FOURTH is the one that is used --
   `addiu $v0, $a3, -0x20' in the first arm -- so this is the standard
   (p, b, c, d) handler shape with the middle two unused, as in
   func_b31f_8016D1CC above.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016D5B4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *g2;
    u8 v;

    v = p[0x9B] + 1;
    p[0x9B] = v;
    if (v == 1)
    {
        g2 = (u8 *)&D_80083460;
        if (*(s32 *)(g2 + 0x10) == (s32)(d - 0x20))
        {
            *(s32 *)(g2 + 0x10) &= 0x7FFFFFFF;
        }
    }
    else if (v >= 5)
    {
        g = (u8 *)&D_80083460;
        p[0x9B] = v - 1;
        if (*(s16 *)(g + 0xA) == 0)
        {
            func_b31f_8016AD00();
            p[0xB4] = 1;
            *(u16 *)(g + 0xA) += 1;
            p[0x9B] = 0;
            *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
        }
    }
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB538's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b31f_8016D678(void)
{
    func_800AB538();
}

/* A bare forwarder: one call, nothing in the delay slot, no argument set up
   at all. The empty-paren declaration is what lets it pass its own incoming
   $a0..$a3 through untouched -- func_800AB778's landed definition is K&R with
   four parameters (csrc/ovl_dungeon_800A4B88.c:5506) and every call site in
   the project disagrees with it. 8 words, 0 differing. */
void func_b31f_8016D698(void)
{
    func_800AB778();
}

/* 14 words, 0 differing. */
void func_b31f_8016D6B8(u8 *p)
{
    if (func_800ABDBC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

/* The banked room script's three-state tail, switching on the state index at
   p + 0x9B: the 0.907 relink of the landed func_b42_80173A90
   (csrc/ovl_dng_b42.c, 228 words). Read that comment for the shape. The
   bank-local deltas are the two facing tables (D_b31f_801746A4 in state 0,
   D_b31f_801746AC in state 1's re-dress), func_b31f_8016B778 as the
   installed handler and func_b31f_8016DAA4 in place of b42's
   func_b42_8017412C. 235 words, 0 differing.

   THE WHOLE LANDING IS ONE SPELLING, AND IT IS THE SYMBOL-VERSUS-CONSTANT
   ONE: the new test reads `(*(u16 *)0x80013714 & 8)', NOT the declared
   `D_80013714'. On the declared symbol reorg lifts `lui %hi(D_80013714)'
   into the delay slot of the preceding `bnez $v0, .Lb31f_8016D844' where the
   target leaves a `nop': 234 words, 1 aligned difference. A constant
   address's two words are ONE rtl insn, so reorg has nothing separately
   movable to lift. That is the measured entry "reorg WILL LIFT A DECLARED
   SYMBOL'S %hi INTO A BRANCH DELAY SLOT AND WILL NOT LIFT A CONSTANT
   ADDRESS'S" in docs/matching-levers.md, on the same symbol, a second time.
   NOTE THAT SPLAT STILL PRINTS `%hi(D_80013714)' in the listing: it infers
   the symbol from the lui/lhu pair, and 0x80013714 is outside the loaded
   image, so the listing's name is not evidence of a declaration.

   STATE 1'S DELTAS FROM b42, all read off this listing:
   1. b42's `g = (u8 *)&D_80083460' 0x1000 gate is the scalar D_80083462
      here, since nothing else in this arm uses the base.
   2. A NEW TWO-TEST SPLIT replaces b42's `d[0x64] && func_800AA6B4(p, b, c,
      NULL)': when `p[0xB4] == 0 && (*(u16 *)0x80013714 & 8) == 0' the
      func_800AA6B4 call happens and takes the bank-local D_b31f_801746C4 as
      its FOURTH argument, not NULL; otherwise the d[0x64] test instead
      clears 0x80000000 in D_80083460 + 0x10 when that field equals
      `d - 0x20'. As the inverted `||' with the two arms swapped it is 234
      words / 33 aligned differences.
   3. b42's `d[0x25] == 0' block -- the 0x2008 gate and the func_800AA79C
      call -- IS ABSENT here.

   MEASURED AND FREE, so it is NOT the reason this lands: b42's
   `do { } while (0)' reference bump around state 0's `p[0x9B] += 1'. This
   body is 235 words and 0 aligned differences with it and without it, so the
   device is stripped. b42 priced it at 228 / 18 on its own body, where it
   was what put p in $s2 ahead of b; this copy's extra `p' references in
   state 1 do that work for free. b42's other two facts hold and were not
   re-measured: the per-arm `p[0x9B] += 1' (jump2 cross-joins the single copy
   back, which this listing shows at .Lb31f_8016DA34), and the FOUR separate
   `&D_80083460' pointer locals -- four %hi/%lo pairs in the listing, four in
   the build.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016D6F0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *h;
    u8 *k;
    u8 *m;
    u8 *e;
    s32 v;

    switch (p[0x9B])
    {
    case 0:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        *(u8 **)(c + 0x2C) = D_b31f_801746A4;
        func_80047784(c, D_b31f_801746A4[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        h = (u8 *)&D_80083460;
        *(u16 *)(h + 0xA) -= 1;
        p[0x9B] += 1;
        return;
    case 1:
        if ((s16)func_80042900((s8 *)d, 1) != 0)
        {
            if ((D_80083462 & 0x1000) != 0)
            {
                return;
            }
            if (p[0xB4] == 0 && (*(u16 *)0x80013714 & 8) == 0)
            {
                if (*(s16 *)(d + 0x64) != 0 && func_800AA6B4(p, b, c, D_b31f_801746C4) != 0)
                {
                    return;
                }
            }
            else if (*(s16 *)(d + 0x64) != 0)
            {
                g = (u8 *)&D_80083460;
                if (*(s32 *)(g + 0x10) == (s32)(d - 0x20))
                {
                    *(s32 *)(g + 0x10) &= 0x7FFFFFFF;
                }
            }
            if ((s16)func_800A2C34(d) != 0)
            {
                return;
            }
            v = *(s32 *)(d + 0x1C);
            if ((v & 0x100) != 0)
            {
                func_800AA258(p, b, c, d);
                return;
            }
            if ((v & 0x80000) != 0)
            {
                func_800AA888(p, b, c, d);
                func_b31f_8016DAA4(p, b, c, d);
                return;
            }
            if (*(s8 *)(d + 0x6D) == 0)
            {
                return;
            }
            if ((s16)func_800A2C34(d) != 0 && (s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
            func_800A9A0C(d);
            func_800A9A04(d);
            if ((s16)func_80042900((s8 *)d, 1) != 0)
            {
                e = D_80082E80;
                if (*(s8 *)(c + 0x26) != *(s8 *)(e + 0x26) || *(s8 *)(c + 0x26) < 0)
                {
                    if ((s16)func_8009FD40(e, c) >= 2)
                    {
                        goto again;
                    }
                }
                if ((func_800A6D30() & 7) == 0)
                {
                    func_80042B68((s8 *)d, 1);
                }
            }
        again:
            if ((s16)func_80042900((s8 *)d, 1) != 0)
            {
                return;
            }
        }
        *(u8 **)(c + 0x2C) = D_b31f_801746AC;
        func_80047784(c, D_b31f_801746AC[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
            return;
        }
        k = (u8 *)&D_80083460;
        *(u16 *)(k + 0xA) += 1;
        p[0x9B] += 1;
        return;
    case 2:
        if ((*(u16 *)(c + 0x14) & 0xE000) == 0)
        {
            return;
        }
        m = (u8 *)&D_80083460;
        *(u16 *)(m + 0xA) -= 1;
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
        return;
    }
}

void func_b31f_8016DA9C(void)
{
}

/* A two-gate handler installer: the outer gate is called with no arguments at
   all -- no instruction sets up $a0..$a3 before it -- so the four incoming
   registers reach it untouched, and the inner gate is handed the third and
   fourth parameters. The second parameter is never mentioned. The inner
   result is read as a halfword: `sll 16` with no `sra` and a `blez` is
   `(s16)x > 0`. Same shape as the landed func_800D9C18 in
   csrc/ovl_dungeon_800D50FC.c. 25 words, 0 differing.

   The handler field is written through a `u8 *` rather than UnkDungeonActor,
   whose typedef lives in csrc/ovl_dungeon_decls.h and is not in this unit's
   context; `*(u32 *)(p + 0x8C) = (u32)f` is the spelling the landed
   func_800D991C tail already uses for the same store. */
void func_b31f_8016DAA4(u8 *p, void *b, void *c, void *d)
{
    if (func_800AC82C() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
        }
    }
}

/* A two-gate handler installer: the outer gate is called with no arguments at
   all -- no instruction sets up $a0..$a3 before it -- so the four incoming
   registers reach it untouched, and the inner gate is handed the third and
   fourth parameters. The second parameter is never mentioned. The inner
   result is read as a halfword: `sll 16` with no `sra` and a `blez` is
   `(s16)x > 0`. Same shape as the landed func_800D9C18 in
   csrc/ovl_dungeon_800D50FC.c. 25 words, 0 differing.

   The handler field is written through a `u8 *` rather than UnkDungeonActor,
   whose typedef lives in csrc/ovl_dungeon_decls.h and is not in this unit's
   context; `*(u32 *)(p + 0x8C) = (u32)f` is the spelling the landed
   func_800D991C tail already uses for the same store. */
void func_b31f_8016DB08(u8 *p, void *b, void *c, void *d)
{
    if (func_800AC010() != 0)
    {
        if ((s16)func_800AD9B4(c, d) > 0)
        {
            *(u32 *)(p + 0x8C) = (u32)func_b31f_8016B778;
        }
    }
}

/* 14 words, 0 differing. */
void func_b31f_8016DB6C(u8 *p)
{
    if (func_800AC480(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

/* 14 words, 0 differing. */
void func_b31f_8016DBA4(u8 *p)
{
    if (func_800AC5C8(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

/* 14 words, 0 differing. */
void func_b31f_8016DBDC(u8 *p)
{
    if (func_800ACE34(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

/* 14 words, 0 differing. */
void func_b31f_8016DC14(u8 *p)
{
    if (func_800AB464(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

/* 14 words, 0 differing. */
void func_b31f_8016DC4C(u8 *p)
{
    if (func_800AC7EC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016B778;
    }
}

void func_b31f_8016DC84(void)
{
}

/* Set bits 0 and 3 and clear bit 4 of the 0x80013714 word, zero the three
   halfwords after it, and publish a table row at 0x8001371C. 15 words,
   0 differing -- and the two facts below are the most transferable thing in
   this unit's batch, because both are about ADDRESSING, not about this body.

   1. THE 0x8001xxxx BLOCK IS REACHED THROUGH A CONSTANT BASE WHOSE LOW HALF
      IS ZERO. Five accesses at five different addresses share ONE `lui` in
      the target with no `addiu` anywhere. Measured:
      | spelling                                          | words | aligned |
      | `g = (u8 *)0x80010000' + displacements            |  15   |    0    |
      | a 5-field struct alias at D_80013714              |  16   |    5    |
      | `extern u16 D_80013714a[]' indexed 0..4           |  16   |    5    |
      | five separate declared symbols                    |  19   |   13    |
      | five raw constant addresses                       |  21   |   21    |
      The struct and array forms are one word long for the same reason: gcc
      2.7.2 will not put `%lo(sym + K)' in a MEM, so for every nonzero offset
      it emits `addiu $a1, $v1, %lo(sym)' and uses plain displacements off
      that. Five separate symbols give five independent `(high)' insns -- cse
      cannot common them, which is the other half of the "A SYMBOL PLUS A
      CONSTANT OFFSET IS ONE %hi TO cse; TWO SYMBOLS ARE TWO" entry. Five raw
      constants each become the assembler's absolute macro (`lui $at`).
      This is docs/matching-levers.md's "TWO CONSTANT ADDRESSES WITH THE SAME
      %hi SHARE ONE lui ONLY THROUGH AN EXPLICIT BASE POINTER", on the same
      0x80010000 base that lever used.

   2. THE TABLE ROW IS READ AS A POINTER VALUE, NOT AS A MEM. Written
      `*(s32 *)(g + 0x371C) = D_b31f_801748A8[i];' this is 15 words / 18
      aligned differences: the symbol's `lui`/`addiu` pair comes out FIRST and
      sched interleaves the whole table chain into the 0x8001 chain's
      load-delay holes. Hoisting the indexed ADDRESS into its own statement
      (`t = &D_b31f_801748A8[i];`) emits the `sll` first and leaves the pair
      where the target has it, at the end. That is exactly
      docs/matching-levers.md's "A SYMBOL ARRAY REFERENCE EMITS ITS lui FIRST
      AS A MEM, ITS sll FIRST AS A POINTER VALUE".

   STATEMENT ORDER IS NOT MEASURABLE HERE for the read-modify-write: before or
   after the three zero stores it is 15 words / 0 either way.

   BUT THE THREE ZERO STORES' ORDER IS LOAD-BEARING, and this comment used to
   claim the opposite -- that they "come out 0x371A, 0x3718, 0x3716 whichever
   order they are written in". That claim was produced by a blind instrument
   and it is false. `ovlverify' MASKED cannot see a displacement off a
   CONSTANT BASE: the mask exists to ignore %hi/%lo relocation words, and a
   `sh $zero, 0x371A($v1)' off `g = (u8 *)0x80010000' carries its displacement
   in that same field, so the mask ignores it. All six permutations read 15
   words / 0 differing, and the ascending spelling put the WRONG BYTES IN THE
   IMAGE -- `make containers' failed by 2 bytes at 0x8016DC98, built
   A4603716 against target A460371A.

   The stores must be written DESCENDING, 0x371A then 0x3718 then 0x3716, as
   below. A sibling body in ovl_dng_b55 is byte-exact with the same descending
   order. For any body addressing a constant base a masked `0 differing' is
   NOT sufficient -- only `make containers' sees the displacement.
   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016DC8C(s32 i)
{
    u8 *g;
    s32 *t;

    g = (u8 *)0x80010000;
    *(u16 *)(g + 0x3714) = (*(u16 *)(g + 0x3714) | 9) & ~0x10;
    *(s16 *)(g + 0x371A) = 0;
    *(s16 *)(g + 0x3718) = 0;
    *(s16 *)(g + 0x3716) = 0;
    t = &D_b31f_801748A8[i];
    *(s32 *)(g + 0x371C) = *t;
}

/* The bank's re-entry: spawn the 0x12 helper through func_b31f_8016AC30,
   clear the parked actor's +0x46 re-facing bit and bits 0 and 3 of the
   0x80013714 word, run func_8009FAC4, put 1 in the payload's +0xB3 and 0 in
   its +0xB2, re-dress the slot from this bank's D_b31f_80174684 byte table
   if it is not already on it, and finally walk the engine's two +0xAC slots
   into func_80099FDC. 60 words, 0 differing, FIRST COMPILE.

   The head and the walk are func_b31f_8016DE1C's above -- read that comment
   for the two addressing facts, both of which hold here, and the +0xAC
   walk's price (a `t = D_800E3D7C' local is 59 words / 21 aligned
   differences) was measured on THIS body. The re-dress is
   func_b31_801716F4's idiom from csrc/ovl_dng_b31.c, the
   `((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7' index included.

   ONE NEW FACT AND TWO MEASURED FREES:
   | spelling                                               | words | aligned |
   | as written below                                       |   60  |    0    |
   | the `r' load AFTER the +0x46 clear                     |   59  |   52    |
   | the +0x2C gate inverted, the re-dress in an `else'     |   60  |    0    |
   | the +0xB2 store before the +0xB3 store                 |   60  |    0    |
   THE SLOT POINTER MUST BE LOADED BEFORE THE +0x46 CLEAR, next to the `q'
   computation off the same `lw D_b31f_80174704': written after it, the
   payload pointer and the slot pointer no longer share one load of the
   parking slot, the body is a word short and 52 of its 59 rows move. The
   gate's polarity and the two payload bytes' order are both FREE, so neither
   is evidence about the source.

   The re-dress names D_b31f_80174684 three times -- the compare, the store
   and the index -- and cse materialises its address ONCE; nothing needs a
   local. The symbol is this bank's own table, so check it against the
   listing rather than against a sibling's: `ovlverify' masks the relocation
   and reads 0 differing with the wrong table of the same kind.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016DCC8(void)
{
    u8 *q;
    u8 *r;
    u8 *e;
    s32 i;

    func_b31f_8016AC30();
    q = D_b31f_80174704 + 0x20;
    r = *(u8 **)(D_b31f_80174704 + 0xC);
    *(u16 *)(q + 0x46) &= 0x7FFF;
    D_80013714 &= ~9;
    func_8009FAC4();
    q[0xB3] = 1;
    q[0xB2] = 0;
    if (*(u8 **)(r + 0x2C) != D_b31f_80174684)
    {
        *(u8 **)(r + 0x2C) = D_b31f_80174684;
        func_80047784(r, D_b31f_80174684[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
    }
    for (i = 0; i < 2; i++)
    {
        e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC);
        if (e != NULL)
        {
            func_80099FDC((UnkNode *)(e - 0x20));
        }
    }
}

/* 25 words, 0 differing. THE CONSTANT BASE'S ASSIGNMENT MUST COME FIRST:
   with `g = (u8 *)0x80010000;' written just before the 0x80013714 statement
   instead of at the top it is 25 words / 2 aligned differences -- the two
   `lui's trade POSITIONS (the registers stay right), because sched breaks the
   tie between two independent address insns on `INSN_LUID'. Writing the
   0x80013714 statement before the D_800E296C one instead trades the STORES as
   well. Both luis land correctly only with the base assigned first. */
void func_b31f_8016DDB8(void)
{
    u8 *q;
    u8 *g;

    g = (u8 *)0x80010000;
    q = D_b31f_80174704 + 0x20;
    *(u16 *)(q + 0x46) &= 0x7FFF;
    D_800E296C &= ~0x8000000;
    *(u16 *)(g + 0x3714) &= ~9;
    func_8009FAC4();
    func_b31f_8016E264();
}

/* The bank's full teardown: clear the parked actor's +0x46 re-facing bit,
   drop 0x8000000 from D_800E296C and bits 0 and 3 from the 0x80013714 word,
   run func_8009FAC4 and func_b31f_8016E264, then walk the engine's two
   +0xAC actor slots and hand each live one to func_80099FDC.
   44 words, 0 differing.

   The donor is func_b31f_8016DDB8 above (25 words) -- the same four-statement
   head verbatim -- plus func_b31f_8016F2E0's +0xAC walk. The walk's
   statements carried; ITS ONE FACT INVERTED, see below.

   1. 8016DDB8'S CONSTANT-BASE POSITION FACT INVERTED, AND BOTH SPELLINGS
      REACH 0. 8016DDB8 records that `g = (u8 *)0x80010000' must be assigned
      FIRST, at the top, or the two `lui's trade positions for 2 aligned
      differences. Here that is backwards:
      | spelling                                            | words | aligned |
      | the declared `D_80013714', as written below         |   44  |    0    |
      | `g = (u8 *)0x80010000' just before its statement    |   44  |    0    |
      | `g = (u8 *)0x80010000' at the top of the body       |   44  |    2    |
      With ONE access to the 0x8001 block the constant base buys nothing --
      both spellings emit `lui' + `lhu %lo' -- so what 8016DDB8 priced is not
      the base but WHERE THE ADDRESS INSN IS BORN relative to D_800E296C's,
      which sched breaks on INSN_LUID. The declared symbol is kept here
      because a constant base that measures identically is a liability: see
      func_b31f_8016DC8C above, where a masked `0 differing' hid two wrong
      bytes because the mask ignores a displacement off a constant base.
      func_b31f_8017105C below is the same 44-word body and its target wants
      the OTHER lui order, so it does need the base -- the two copies of this
      routine genuinely differ in one statement's position.

   2. THE +0xAC WALK IS INDEXED STRAIGHT OFF THE SYMBOL, and this too is the
      inverse of a fact in this file. func_b31f_8016F2E0 records that the
      pair "must be read off a POINTER LOCAL (`t = D_800E3D7C;')" or loop.c
      gets no giv. Here a `t' local is 43 words / 21 aligned differences: the
      target's `lw %lo(D_800E3D7C)' IS inside the loop, only the `lui' is
      hoisted, and a local removes the reload. Read the loop body in your own
      listing before taking either spelling -- the discriminator is whether
      the symbol load sits inside the loop or above it, and it is visible at
      a glance. (Measured on func_b31f_8016DCC8 below, which carries the same
      walk: 59 words / 21.)

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016DE1C(void)
{
    u8 *q;
    u8 *e;
    s32 i;

    q = D_b31f_80174704 + 0x20;
    *(u16 *)(q + 0x46) &= 0x7FFF;
    D_800E296C &= ~0x8000000;
    D_80013714 &= ~9;
    func_8009FAC4();
    func_b31f_8016E264();
    for (i = 0; i < 2; i++)
    {
        e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC);
        if (e != NULL)
        {
            func_80099FDC((UnkNode *)(e - 0x20));
        }
    }
}

/* Reset the actor at D_b31f_80174704 + 0x20: clear its +0x9B state byte and
   its +0x96 countdown, with the `sh' in the `jr's delay slot. 7 words,
   0 differing, first compile. Too short for a dngtwin row -- read straight
   off the listing, which took a minute. 4 copies in this unit (dngfam.py).

   Both spellings that could matter were measured and both are load-bearing:
   the `+ 0x20' goes through a POINTER LOCAL (indexed off the symbol as
   `D_b31f_80174704[0x20 + 0x9B]' it is 7 words / 4 aligned differences, the
   `addiu' folded into the two displacements), and the stores must be 0x9B
   then 0x96 (swapped, 7 words / 4 aligned differences -- only the second
   store reaches the delay slot).

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016DECC(void)
{
    u8 *t;

    t = D_b31f_80174704 + 0x20;
    t[0x9B] = 0;
    *(s16 *)(t + 0x96) = 0;
}

/* A bare forwarder onto func_b31f_8016ADB8: one call, a bare nop in the
   delay slot, no argument set up and no `move $v0' after the call. That is
   the PASS-THROUGH -- $a0 already holds n and $v0 already holds the result,
   so the compiler emits nothing for either. 8 words, 0 differing. */
s32 func_b31f_8016DEE8(s32 n)
{
    return func_b31f_8016ADB8(n);
}

void func_b31f_8016DF08(void)
{
}

/* 16 words, 0 differing. THE +0x20 POINTER MUST BE COMPUTED BEFORE THE TABLE
   ROW IS PUBLISHED: with `q = D_b31f_80174704 + 0x20;' after the
   `D_b31f_80174CCC = D_b31f_801749BC[i];' statement it is 16 words / 10
   aligned differences, every row a $v1/$a1 exchange -- the table value and
   the record pointer hold each other's register, because whichever is born
   first takes the lower one. Nothing moves; only the names. */
void func_b31f_8016DF10(s32 i)
{
    u8 *q;

    D_b31f_80174CD0 = 0;
    q = D_b31f_80174704 + 0x20;
    D_b31f_80174CCC = D_b31f_801749BC[i];
    q[0xB2] = 1;
    *(s16 *)(q + 0xAC) = i;
}

/* 17 words, 0 differing, first compile. The null test is on the pointer
   BEFORE the `+ 0x20' -- the `addiu $v1, $v1, 0x20' sits in the `beqz's delay
   slot. The two `addiu $v0, $zero, 0x1' are not a duplicated source constant:
   one feeds a `sb' and one a `sh', so cse keeps a pseudo per mode. */
void func_b31f_8016DF50(void)
{
    u8 *q;

    if (D_b31f_80174704 != NULL)
    {
        q = D_b31f_80174704 + 0x20;
        q[0xB2] = 1;
        *(s16 *)(q + 0xAE) = 1;
        D_b31f_80174CCC = D_b31f_80174928;
        D_b31f_80174CD0 = 0;
    }
}

/* func_b31f_8016DF94: 99 words / 0 differing.  Was a PARK at 15 aligned rows
   (agents h173, h308); landed by h339 (batch 37).

   THE LANDING IS A FOUR-SITE CONJUNCTION, AND NO SINGLE MEMBER IS WORTH
   ANYTHING ALONE.  Four MEMs in the entry block must be ARRAY REFS through a
   cast pointer rather than plain `*(T *)(g + K)' casts, and the 0x371C publish
   must read the table INLINE rather than through a hoisted `s32 *t'.  Priced
   one at a time FROM THIS BODY AT 0, each member flipped back alone:
       the 0x371C publish through `t' instead of inline        8 rows
       the 0x371C store as `*(s32 *)(g + 0x371C)'              7 rows
       the three zero stores as `*(s16 *)(g + 0x371x)'        14 rows
       the 0x3714 read-modify-write as `*(u16 *)(g + 0x3714)' 23 rows
   The park's 24-spelling sweep held all four constant, which is why it read
   15 as a floor.  Only the whole conjunction reaches 0: with the hoisted `t'
   and all three array refs the residue is 8 rows, all of them the park's
   fault C; with the inline table and plain casts it is 25.

   MECHANISM: NAMED FOR THE SIBLING, NOT ESTABLISHED FOR THIS BODY.  The
   array-ref form sets MEM_IN_STRUCT_P, and true/anti/output_dependence
   (sched.c:854-911, cdk-gcc-b18) all excuse a conflict when one MEM is a
   non-struct FIXED address and the other an in_struct VARYING one.  That is
   the proved mechanism on func_b31f_801712C4 in this unit.  HERE IT IS NOT
   THE CAUSE OF THE PARK'S FAULT B: measured from the sched1 dump, the
   `lw %lo(D_b31f_80174704)' reload has LOG_LINKS {the (high), the +0xD2 `sb'}
   in BOTH the parked and the landed body -- byte for byte the same -- so the
   constant-base stores never aliased it either way.  That half of the park's
   reading STANDS (re-taken after the 2026-11-27 dump-directory fix).
   AND THE ESCAPE IS ELIMINATED HERE, NOT MERELY UNPROVEN: the four flags
   change NO sched1 dependence edge at all.  The table-row load keeps
   LOG_LINKS {18, 21, 24, 27, 38, 47, 67} in the parked body, in the
   `t'-hoisted cell and in the landed body alike -- only `mem' versus `mem/s'
   differs -- and the whole block's PRIORITY MULTISET is identical both ways
   (59 insns: 16 at 1, 10 at 2, 12 at 3, 3 at 4, 3 at 5, 14 at 6, 1 at 7),
   which is a function of nothing but the LOG_LINKS graph and the insn costs.
   The one figure that moves is a `ref_count' 4 -> 3, which is the `s32 *t'
   local disappearing.  Every site flagged in THIS body is a FIXED address at
   sched1, so the escape has no varying partner to fire against.  The insn
   numbering shifts between the two bodies, so the difference is already in the
   RTL BEFORE sched1.  THE PASS I HAVE NOT CHECKED IS cse -- see the levers
   entry "MEM_IN_STRUCT_P AGAINST fixed_scalar_and_varying_struct_p -- WHY A
   CAST LOSES A RELOAD", which records this same flag changing what cse may
   prove.

   RE-PRICED FROM THIS BODY AT 0 -- park facts that HELD:
     `i' must be `s16': `s32' is 98 words / 28 rows (the park's fact C).
     the RMW as `(x & ~0x10) | 9' instead of `(x | 9) & ~0x10': 2 rows
       (the park priced the same fact at 17 against a body with live faults).
     statement order: D_800DCF4D raised before the slot read 13; the `r'/`q'
       block early 28; `D_80083460h[5]' last 31.  The kept order is the floor.
   RE-PRICED AND NOW FREE (measured 0, so NOT A WITNESS about the original):
     the three zero stores written ASCENDING instead of descending -- 0.
       The descending requirement inherited from func_b31f_8016DC8C does not
       reach this body once the stores are array refs.
     the index as `(u16)m >> 9'; the loop as `i = 0; do { } while (i < 2)'.
     `D_b31f_80174704[0xD2] = 1' as `*(u8 *)(D_b31f_80174704 + 0xD2) = 1' -- 0,
       because the excusing side must not be QImode (sched.c:856) so a `sb'
       can never carry this lever.
     `*(s16 *)(q + 0x2A) = m' as `((s16 *)q)[0x15] = m' -- 0.
   RETRACTED: the park's three-line DELTA (one pointer `p' SET TWICE, an
     in-place `p += 0x20') is NOT needed and is now HARMFUL -- 20 rows added
     to this body.  Its stated gain was closing fault A, and the array refs
     close A, B and C together.  `D_80083460h[5] -= 1' through a pointer cast
     is 98 words / 25, so that array ref IS load-bearing.

   The constant base is a bare `lui' (raw word 3C058001 on both sides) and
   every displacement -- 0xD2, 0xA, 0x371A, 0x3718, 0x3716, 0x3714, 0x371C --
   was read against the listing with `ovlverify --raw': all identical.
   Owns no jump table (jtcheck: 0 tables).  One-member family. */
void func_b31f_8016DF94(void)
{
    u8 *g;
    u8 *q;
    u8 *r;
    u8 *e;
    u16 m;
    u16 x;
    s16 i;

    g = (u8 *)0x80010000;
    D_b31f_80174704[0xD2] = 1;
    ((s16 *)g)[0x1B8D] = 0;
    ((s16 *)g)[0x1B8C] = 0;
    ((s16 *)g)[0x1B8B] = 0;
    D_80083460h[5] -= 1;
    ((u16 *)g)[0x1B8A] = (((u16 *)g)[0x1B8A] | 9) & ~0x10;
    ((s32 *)g)[0xDC7] = D_b31f_801748C8[(D_800834E2 >> 9) & 7];
    r = *(u8 **)(D_b31f_80174704 + 0xC);
    q = D_b31f_80174704 + 0x20;
    D_800DCF4D = -1;
    m = func_800A0818(r[0x24], r[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
    *(s16 *)(q + 0x2A) = m;
    D_b31f_80174CD0 = 0;
    D_b31f_80174CCC = D_b31f_801749E0[(m >> 9) & 7];
    for (i = 0; i < 2; i++)
    {
        if (*(u8 **)(D_800E3D7C + i * 4 + 0xAC) != NULL)
        {
            func_b31f_8016A908(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            func_8009A028(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
            *(s32 *)(e + 0x10) |= 0x80000000;
        }
    }
}

/* Is the actor record's +0xD2 byte zero? 6 words, 0 differing, first compile.
   `sltiu $v0, $v0, 0x1' is the `== 0'. */
s32 func_b31f_8016E120(void)
{
    return D_b31f_80174704[0xD2] == 0;
}

/* Nudge the parked actor by one of the pairs in this bank's own rodata: take
   a LOCAL COPY of the 12-byte D_b31f_8016A858 record, clear 0x80 in the
   slot's +0x14, report the current cell to func_8009A3D0 with the
   0x300/0x3000 pick, add the i'th pair of that record to D_80082E80's
   +0x24/+0x25 cell, store it back into the slot, publish it through
   func_800A2B04 and report it again through func_8009A21C.
   75 words, 0 differing.

   The 0x300/0x3000 pick is func_b31f_8016E264's above, both times, and its
   facts were priced there.

   ONE FACT, worth one word's operand order: THE INDEXED ADDRESS MUST BE
   HOISTED INTO ITS OWN STATEMENT.
   | spelling                                               | words | aligned |
   | `e = &t.bb[i * 2];' then `e[0]' and `e[1]'             |   75  |    0    |
   | `t.bb[i * 2]' and `t.bb[i * 2 + 1]' inline             |   75  |    1    |
   | `e = t.bb;' then `e[i * 2]' and `e[i * 2 + 1]'         |   75  |    1    |
   | `j = i * 2;' then `t.bb[j]' and `t.bb[j + 1]'          |   76  |   34    |
   The single difference in the two 1-row spellings is the `addu' that forms
   the address: the target has `addu $a0, $s1, $a0', base then index, and
   both inline forms give `addu $a0, $a0, $s1'. Hoisting the whole address
   into a pointer statement builds the `plus' with the base as its first
   operand and the order survives to the insn. This is the pointer-value
   half of docs/matching-levers.md's "A SYMBOL ARRAY REFERENCE EMITS ITS lui
   FIRST AS A MEM, ITS sll FIRST AS A POINTER VALUE", on a stack array
   instead of a symbol. An index local is a different thing entirely and
   costs a word.

   THE RECORD IS COPIED TO THE STACK, not read in place: the listing's three
   `lwl'/`lwr' pairs load from D_b31f_8016A858 and three `swl'/`swr' pairs
   store to `$sp + 0x10', and `$s1' holds that address across the first call.
   Only the first 12 of the record's 0x10 bytes are copied, and the copy goes
   through UnkDngB31fName12 for its alignment of 1 -- the same type and the
   same reason as func_b31f_8016E434's record copy above.
   `const u8 D_b31f_8016A858[]' is already defined in this file, AFTER this
   function, so this body needs the `extern' declaration and MUST NOT MOVE
   the definition -- cc1psx emits rodata in function order.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016E138(s32 i)
{
    UnkDngB31fName12 t;
    u8 *q;
    u8 *r;
    u8 *g;
    u8 *e;
    UnkVec *m;

    t = *(UnkDngB31fName12 *)D_b31f_8016A858;
    q = D_b31f_80174704 + 0x20;
    r = *(u8 **)(D_b31f_80174704 + 0xC);
    m = *(UnkVec **)(D_b31f_80174704 + 0x8);
    *(u16 *)(r + 0x14) &= 0xFF7F;
    func_8009A3D0(r[0x24], r[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
    g = D_80082E80;
    e = &t.bb[i * 2];
    r[0x24] = g[0x24] + e[0];
    r[0x25] = g[0x25] + e[1];
    func_800A2B04(m, r[0x24], r[0x25]);
    func_8009A21C(r[0x24], r[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
}

/* Tear down the actor this bank parked at D_b31f_80174704: run
   func_800A32A4 over its payload, report the slot's +0x24/+0x25 cell to
   func_8009A3D0 with 0x300 when the payload's +0x1C carries 0x2000 and
   0x3000 when it does not, run func_8009A028, then raise 0x8000 in the
   node's -0x2 and in D_800814A0 and drop the parking slot.
   39 words, 0 differing, FIRST COMPILE. func_b31f_80173ED0 below is the same
   body on D_b31f_80174CD8.

   TWO SPELLINGS, BOTH LOAD-BEARING:
   | spelling                                               | words | aligned |
   | as written below                                       |   39  |    0    |
   | the 0x300/0x3000 pick through an `s32' local           |   39  |   12    |
   | `D_b31f_80174704 = NULL' before the two 0x8000 raises  |   40  |   17    |
   THE PICK MUST BE INLINE IN THE CALL. Through a local the two `addiu's
   land before the two `lbu's that fetch the cell, where the target has the
   `lbu's first and the losing arm's `addiu' in the `beqz' delay slot: the
   local's store makes the pick a value computed for itself rather than an
   argument, and sched can no longer sink either arm into the delay slot.
   THE NULL STORE MUST COME LAST. Written first it costs a word as well as
   the rows -- the `sw $zero' no longer fits between the `lw' and the `ori'
   of D_800814A0's read-modify-write, which is the only hole it has.

   `if (c) x = A; else x = B;' with A and B both non-zero is NOT the
   `sltiu' case: jump.c's store-flag transform only fires for 1/0, so the
   ternary really does emit the branch the listing shows.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016E264(void)
{
    u8 *p;
    u8 *c;

    if (D_b31f_80174704 != NULL)
    {
        p = D_b31f_80174704 + 0x20;
        c = *(u8 **)(D_b31f_80174704 + 0xC);
        func_800A32A4(p);
        func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(p + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_8009A028(p);
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        D_b31f_80174704 = NULL;
    }
}

/* The three-state driver for the actor this bank parks at
   D_b31f_80174704: state 0 waits for the record's +0xAC to reach 0x11 and
   then advances the state and clears the +0x1A frame counter; state 1 pulls
   the mover 0x80000 back and, after 0xB frames, advances the state and
   plays 0x516; state 2 pulls it 0x20000 back and, after 0x14 frames, raises
   0x8000 in the OTHER parked actor's node (-0x2 off D_b31f_80174CC8 + 0x20)
   and in D_800814A0 and drops that parking slot.  77 words, 0 differing,
   FIRST COMPILE.

   A THREE-CASE COMPARE TREE, NOT A JUMP TABLE -- three case nodes is under
   gcc 2.7.2's `case_values_threshold', and the arms emit in SOURCE order
   (0, 1, 2 ascending, which is the order of the target's blocks at
   0x8016E350, 0x8016E36C and 0x8016E3C0).

   THREE SPELLINGS PRICED FROM THE LANDED BODY:
   | spelling                                               | words | aligned |
   | as written below                                       |   77  |    0    |
   | `g' assigned inside case 0 instead of before the switch|   77  |   14    |
   | the +0xAC read written inline, with no `g' at all      |   77  |   14    |
   | the D_b31f_80174CC8 = NULL store written FIRST         |   77  |    4    |
   | the +0x1A zero AFTER the +0x12 bump in case 1          |   77  |    0    |
   THE +0x20 POINTER MUST BE COMPUTED BEFORE THE SWITCH even though only
   case 0 uses it: the target's `addiu $a3, $v0, 0x20' sits in the dispatch
   block, next to the `lw' of the parking slot it comes off, and moving it
   into the arm costs 14 rows without changing the word count.  This is the
   same shape func_b31f_8016DF10 above records for its own +0x20 pointer.
   THE NULL STORE COMES LAST, which is func_b31f_8016E264's priced fact in
   this file (the `sw $zero' only fits in the hole between D_800814A0's
   `lw' and its `ori'); here it is 4 rows rather than its 17.
   The +0x1A zero's position in case 1 is FREE, so it is not evidence: the
   target's `sh $zero, 0x1A' is in the `lhu 0x12' load-delay slot either
   way.

   `func_b31f_8016E300' already had a K&R `void func_b31f_8016E300();'
   declaration in this unit's block (its address is taken by
   func_b31f_8016E264's spawner above); the four-parameter definition is
   compatible with it and the declaration is left alone.  The arity is the
   house +0x10-step shape -- only $a0 and $a1 are read.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016E300(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    u8 *q;

    g = D_b31f_80174704 + 0x20;
    switch (*(s16 *)(p + 0x12))
    {
    case 0:
        if (*(s16 *)(g + 0xAC) == 0x11)
        {
            *(u16 *)(p + 0x12) += 1;
            *(s16 *)(p + 0x1A) = 0;
        }
        break;
    case 1:
        b->unk_08 -= 0x80000;
        *(u16 *)(p + 0x1A) += 1;
        if (*(s16 *)(p + 0x1A) >= 0xB)
        {
            *(s16 *)(p + 0x1A) = 0;
            *(u16 *)(p + 0x12) += 1;
            func_800A56E0(0x516);
        }
        break;
    case 2:
        b->unk_08 -= 0x20000;
        *(u16 *)(p + 0x1A) += 1;
        if (*(s16 *)(p + 0x1A) >= 0x14)
        {
            q = D_b31f_80174CC8 + 0x20;
            *(u16 *)(q - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            D_b31f_80174CC8 = NULL;
        }
        break;
    }
}

/* The 0x212 spawn for the mote that sits 0x400000 below the parked actor:
   allocate the node, install func_b31f_8016E300 as its +0x10 step, hand it
   to func_8004491C/D_80045340, copy the mover of the actor at
   D_b31f_80174704 + 0x8 with the first component pulled 0x400000 back, set
   both scale halves to 0x1000 and the three colour bytes to 0x80, copy the
   resident 12-byte D_80077818 record into the node's own +0x4C, point the
   slot's +0x8 at it and publish the node in D_b31f_80174CC8.
   61 words, 0 differing, FIRST COMPILE.

   The twin is the landed func_b31f_801724D4 in this file. Deltas: no payload
   pair, no `r->unk_06', no flag raise, ONE read of n->unk_0C rather than two,
   the record at +0x4C from the resident D_80077818 rather than +0x48 from
   this bank's table, and the D_b31f_80174CC8 publish at the end.

   801724D4'S RECORD-COPY FACT HOLDS, near 801724D4's own figure:
   | spelling                                               | words | aligned |
   | the 12 bytes through UnkDngB31fName12, as below        |   61  |    0    |
   | the record copy as three aligned word stores           |   57  |   33    |
   The `lwl'/`lwr' and `swl'/`swr' pairs come from the struct's ALIGNMENT 1;
   spelled as three `lw'/`sw' pairs the body is four words short. 801724D4
   records 67/31 for the same change on its copy.

   The 0xFFC00000 is one `lui' with no `addiu', so the constant is exactly
   -0x400000 and the subtraction is on the WORD at +0x0, not on a halfword.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016E434(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b31f_8016E300;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        m->unk_00 = src->unk_00 - 0x400000;
        m->unk_04 = src->unk_04;
        m->unk_08 = src->unk_08;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        r->unk_0C[2] = 0x80;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        *(UnkDngB31fName12 *)((u8 *)n + 0x4C) = *(UnkDngB31fName12 *)D_80077818;
        r->unk_08 = (u32)((u8 *)n + 0x4C);
        D_b31f_80174CC8 = (u8 *)n;
    }
}

/* 0x10 bytes of this bank's own rodata, between its jump tables,
   read by func_b31f_8016E138. Spelled as BYTES because that is all the
   reference witnesses, and `const' because without it the array
   goes to .data and the linker puts it outside this segment's
   declared .rodata. */
const u8 D_b31f_8016A858[] = {
    0x01,
    0xF4,
    0x08,
    0xF8,
    0x08,
    0xF9,
    0x06,
    0x07,
    0xF8,
    0xF8,
    0x01,
    0xF2,
    0x00,
    0x00,
    0x00,
    0x00,
};

/* The 0x12 helper node's step: a four-state machine on the payload's +0x12,
   driven by func_b31f_8016EB14 and func_b31f_8016ECE4 (both install this as
   the node's +0x10 and seed +0x4C/+0x50/+0x54/+0x60, +0x18, +0x48/+0x49 and
   +0x44..+0x47 -- READ func_b31f_8016EB14 ABOVE for the payload map).
   State 3 is a 0x38-frame wait, state 1 eases the mover onto its +0xE/+0x12/
   +0x16 target over a +0x1A countdown and reports arrival through
   func_800A7A7C, state 2 falls under gravity until func_800BCB04's ground
   height catches it, state 0 integrates the three 16.16 channels and steps
   the +0x48/+0x49 cell along this bank's 0x80174708 octant table.
   379 words, 0 differing, 0 aligned differences.

   OWNS jtbl_b31f_8016A868: 5 entries, minval 0, cases 0..4, no pad.  Entry 4
   IS the range-check target .Lb31f_8016E638, so the source has
   `case 4: default:' SHARING one arm -- without the `case 4:' label the table
   is 4 entries and the body is 381 words / 23 rows.  The four real arms are
   each `j' + one `addiu' and they DIFFER in that immediate (4 / 8 / 0xC /
   0xE), so the order IS measurable: ascending by case value is 0 rows and
   descending 3,2,1,0 is 379 / 6.  Entry-address order and case-value order
   coincide here.

   NO TWIN.  dngtwin finds nothing at 0.60 and dngcallee's best overlap is
   3 of 6 symbols.  The donor for the IDIOMS (not the shape) is
   func_800A871C in csrc/ovl_dungeon_800A4B88.c -- the three 16.16
   integrations, the `(*(u16 *)(p - 0x2) |= 0x8000; D_800814A0 |= 0x8000;)'
   publish, the `x = ...' assignment pinned inside a subtraction, and the
   func_800A7A7C / func_800A7234 arities all come from there.

   THE FOUR FACTS THAT LAND IT, each measured from this body at 379/0:

   1. THE THREE STATE LOOPS MUST BE `label:' + `goto', NOT `while'.  Written
      as `while (*(s16 *)(p + 0x12) == N) { ...; if (!flag) break; }' the body
      is 399 words / 61 rows: a `goto' back edge emits no NOTE_INSN_LOOP_BEG/
      END, so loop.c hoists NOTHING out of the three bodies, and the target
      materialises `%hi(jtbl_b31f_8016A868)', the 0x14900 constant and
      `%lo(D_b31f_80174708)' INSIDE them.  Twenty of the twenty extra words
      are those hoists and their preheaders.  (Lever supplied by the batch
      coordinator mid-run; this is its second measurement and the first on a
      word count rather than an allocation.)

   2. THE TWO DISTANCES ARE A TERNARY, AND THE SENSE MATTERS.
      `x = x >= 0 ? x : -x;' fires mips.md's `abssi2', which is ONE rtl insn,
      so the whole distance expression is a single basic block and sched1
      hoists the second difference's two loads above the first `bgez'.
      `if (x < 0) { x = -x; }' is 381 words / 18 rows and
      `x = x < 0 ? -x : x;' is also 381 / 18 -- both emit real branches and
      split the block.  Note this CORRECTS func_800A0B94's comment, which
      records the `if' form and the `< 0 ?' form as equivalent to
      `__builtin_abs': they are equivalent in WORD COUNT at the site and not
      in basic-block structure.  `__builtin_abs(x)' measures 379 / 0, i.e.
      identical to the kept `>= 0 ?' form.

   3. THE COUNTDOWN'S GATE MUST READ A LOCAL, NOT RE-READ +0x1A.  With
      `*(s16 *)(p + 0x1A) = *(u16 *)(p + 0x1A) - 1; if (*(s16 *)(p + 0x1A) !=
      0)' the body is 379 words and ONE row: gcc proves that on the `== 0'
      path the later `if (*(s16 *)(p + 0x1A) <= 0)' is true and redirects the
      `beqz' past the reload straight into the arrival block, so the branch
      displacement is 4 words long.  Latching the decrement in `s16 n' and
      gating on `n != 0' breaks that.  Using `n' as the FIRST division's
      divisor as well is FREE (379/0 either way), so it is not the reason --
      only the gate is.  `s32 n' is 374 words / 15.

   4. EACH OF THE TWO GROUND-HEIGHT TAILS NEEDS ITS OWN `h'.  One local
      shared between the state-2 and the state-0 tail is 379 words and 88
      ALIGNED ROWS -- a whole-body $s0/$s1 exchange with nothing moved.  Two
      sets put the pseudo outside local-alloc's block-local test
      (local-alloc.c:1759), so it goes to global_alloc and takes $s1 ahead of
      the first parameter; with one set per block local-alloc gives it $s0
      and `p' then takes $s1, which is the target.  This is the largest
      single fact on the body and it is NOT an allocation-priority fault.

   MEASURED AND REJECTED, all from the landed body:
   | spelling                                            | words | aligned |
   | as written below                                    |  379  |    0    |
   | the three loops as `while' + `break'                |  399  |   61    |
   | the distances as `if (x < 0) { x = -x; }'           |  381  |   18    |
   | the distances as `x = x < 0 ? -x : x'               |  381  |   18    |
   | no `u'/`w' pin inside the two subtractions          |  378  |   30    |
   | one `h' for both ground-height tails                |  379  |   88    |
   | the cell gate as `&&' with the arms the other way   |  379  |   32    |
   | the countdown gate re-reading +0x1A                 |  379  |    1    |
   | `s32 n' for the countdown latch                     |  374  |   15    |
   | no `case 4:' sharing the default arm                |  381  |   23    |
   | the switch arms descending 3,2,1,0                  |  379  |    6    |
   | +0x49's table byte as `*(u8 *)&tbl[i][1]'           |  379  |    1    |
   MEASURED AND FREE, so NOT the reason this lands: `__builtin_abs' in place
   of the ternary (379/0); the first divisor re-read from +0x1A instead of
   `n' (379/0); +0x48's table byte as `*(u8 *)&tbl[i][0]' (379/0).

   TWO SMALLER THINGS WORTH KEEPING:
   -- The two scaled subtrahends MUST be pinned by an assignment inside the
      expression (`(... << 6) - (u = *(s16 *)((u8 *)b + 0x2) - 0x20)').
      Written plainly, fold moves the -0x20 onto the shifted addend and emits
      `addiu $v0, $v0, 0x20' where the target has `-0x20': 378 / 30.  This is
      func_800A871C's device and it reproduces here.
   -- The +0x49 octant byte is `(u8)D_b31f_80174708[i][1]', a TRUNCATION of
      the halfword, not `*(u8 *)&...[1]'.  combine narrows it to the same
      `lbu' either way, but only the truncation form builds the address with
      the index as the `addu's FIRST operand, which is what the target has.
      The +0x48 site is free in both spellings.

   Three parameters: nothing reads $a3, and the four payload bytes handed to
   func_800A7A7C live in a 4-byte stack array at $sp+0x18 (the only addressed
   local; the frame's 0x18 of outgoing argument space is func_800A7234's six
   arguments). */
void func_b31f_8016E528(u8 *p, UnkVec *b, u8 *c)
{
    u8 t[4];
    s32 x;
    s32 y;
    s32 v;
    s32 u;
    s32 w;
    s16 n;
    s32 h;
    s32 h2;

    if (*(s16 *)(p + 0x12) == 3)
    {
        n = *(u16 *)(p + 0x1A);
        *(s16 *)(p + 0x1A) = n + 1;
        if (n >= 0x38)
        {
            *(s16 *)(p + 0x12) = 0;
            *(u16 *)(c + 0x14) &= 0xFF7F;
            *(s16 *)(p + 0x1A) = 0;
            *(s32 *)(p + 0x60) = 0x14900;
        }
    }
again1:
    if (*(s16 *)(p + 0x12) == 1)
    {
        if (*(s16 *)(p + 0x14) == 0)
        {
            *(s16 *)(p + 0x14) = *(u16 *)(p + 0x14) + 1;
            x = *(s16 *)((u8 *)b + 0xE) - *(s8 *)(p + 0x48);
            x = x >= 0 ? x : -x;
            y = *(s16 *)((u8 *)b + 0x12) - *(s8 *)(p + 0x49);
            y = y >= 0 ? y : -y;
            switch (x + y)
            {
            case 0:
                v = 4;
                break;
            case 1:
                v = 8;
                break;
            case 2:
                v = 0xC;
                break;
            case 3:
                v = 0xE;
                break;
            case 4:
            default:
                v = 0x10;
                break;
            }
            *(s16 *)(p + 0x1A) = v;
        }
        n = *(u16 *)(p + 0x1A) - 1;
        *(s16 *)(p + 0x1A) = n;
        if (n != 0)
        {
            *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)b + 0x2) +
                                      ((*(s16 *)((u8 *)b + 0xE) << 6) - (u = *(s16 *)((u8 *)b + 0x2) - 0x20)) / n;
            *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)b + 0x6) +
                                      ((*(s16 *)((u8 *)b + 0x12) << 6) - (w = *(s16 *)((u8 *)b + 0x6) - 0x20)) / *(s16 *)(p + 0x1A);
            *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)b + 0xA) +
                                      (*(s16 *)((u8 *)b + 0x16) - *(s16 *)((u8 *)b + 0xA)) / *(s16 *)(p + 0x1A);
        }
        if (*(s16 *)(p + 0x1A) <= 0)
        {
            t[0] = p[0x44];
            t[1] = p[0x45];
            t[2] = p[0x46];
            t[3] = p[0x47];
            func_800A7A7C(*(s16 *)((u8 *)b + 0xE), *(s16 *)((u8 *)b + 0x12), *(s16 *)((u8 *)b + 0x16), *(s32 *)(c + 0x8), t);
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again1;
        }
    }
again2:
    if (*(s16 *)(p + 0x12) == 2)
    {
        b->unk_08 += *(s32 *)(p + 0x54);
        *(s32 *)(p + 0x54) += *(s32 *)(p + 0x60);
        *(s16 *)(c + 0x1C) = *(s16 *)(c + 0x1E) = *(u16 *)(c + 0x1E) - 0xC8;
        h = *(s16 *)((u8 *)b + 0xA);
        if ((s16)func_800BCB04(((*(s8 *)(p + 0x48) << 6) & 0xFFC0), ((*(s8 *)(p + 0x49) << 6) & 0xFFC0),
                               *(u16 *)((u8 *)b + 0xA) - 0x20) -
                7 <
            h)
        {
            *(s16 *)((u8 *)b + 0xA) = func_800BCB04(((*(s8 *)(p + 0x48) << 6) & 0xFFC0), ((*(s8 *)(p + 0x49) << 6) & 0xFFC0),
                                                    *(u16 *)((u8 *)b + 0xA) - 0x20);
            *(s16 *)((u8 *)b + 0x8) = 0;
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
            return;
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again2;
        }
    }
again3:
    if (*(s16 *)(p + 0x12) == 0)
    {
        b->unk_00 += *(s32 *)(p + 0x4C);
        *(s32 *)(p + 0x4C) += *(s32 *)(p + 0x58);
        b->unk_04 += *(s32 *)(p + 0x50);
        *(s32 *)(p + 0x50) += *(s32 *)(p + 0x5C);
        if (*(s8 *)(p + 0x48) + D_b31f_80174708[*(s16 *)(p + 0x18)][0] == *(s16 *)((u8 *)b + 0x2) / 64 &&
            *(s8 *)(p + 0x49) + D_b31f_80174708[*(s16 *)(p + 0x18)][1] == *(s16 *)((u8 *)b + 0x6) / 64)
        {
            if (func_800A45D8(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA)) != 0 ||
                (s16)func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(s16 *)((u8 *)b + 0xA)) >= 0x200)
            {
                b->unk_00 -= *(s32 *)(p + 0x4C);
                *(s32 *)(p + 0x4C) = 0;
                *(s32 *)(p + 0x58) = 0;
                b->unk_04 -= *(s32 *)(p + 0x50);
                *(s32 *)(p + 0x50) = 0;
                *(s32 *)(p + 0x5C) = 0;
            }
            else
            {
                p[0x48] += (u8)D_b31f_80174708[*(s16 *)(p + 0x18)][0];
                p[0x49] += (u8)D_b31f_80174708[*(s16 *)(p + 0x18)][1];
            }
            *(s16 *)(c + 0x6) = 0;
        }
        b->unk_08 += *(s32 *)(p + 0x54);
        *(s32 *)(p + 0x54) += *(s32 *)(p + 0x60);
        h2 = *(s16 *)((u8 *)b + 0xA);
        if ((s16)func_800BCB04((((*(s8 *)(p + 0x48) << 6) + 0x20) & 0xFFE0), (((*(s8 *)(p + 0x49) << 6) + 0x20) & 0xFFE0), h2) - 0x10 < h2)
        {
            *(s16 *)((u8 *)b + 0xA) = func_800BCB04((((*(s8 *)(p + 0x48) << 6) + 0x20) & 0xFFE0),
                                                    (((*(s8 *)(p + 0x49) << 6) + 0x20) & 0xFFE0), *(s16 *)((u8 *)b + 0xA));
            *(s16 *)((u8 *)b + 0x8) = 0;
            *(s32 *)(p + 0x5C) = 0;
            *(s32 *)(p + 0x50) = 0;
            *(s32 *)(p + 0x58) = 0;
            *(s32 *)(p + 0x4C) = 0;
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
            if ((s16)func_800A7234(*(s8 *)(p + 0x48), *(s8 *)(p + 0x49), *(u16 *)((u8 *)b + 0xA) - 0x20, (s16 *)((u8 *)b + 0xE),
                                   (s16 *)((u8 *)b + 0x12), (s16 *)((u8 *)b + 0x16)) == 0)
            {
                *(s16 *)(p + 0x12) = 2;
                *(s32 *)(p + 0x54) = 0xFFF80000;
            }
        }
        if ((*(u16 *)(c + 0x14) & 0x8000) != 0)
        {
            goto again3;
        }
    }
}

/* The 0x12 helper node for the parked actor at D_b31f_80174704: a kind-0x12
   node with this unit's table-owning func_b31f_8016E528 as its +0x10 driver,
   the parking slot's +0x20 record parked at the new payload's +0x24, the
   actor's mover copied across with +0xA pulled 0x20 back, the +0x4C/+0x50
   pair seeded from this bank's 0x80174708 octant table scaled by 1 << 18,
   -0x80000 at +0x54 and 0x14900 at +0x60, the octant itself at +0x18, 0x1000
   scale halves, the slot's +0x6 at six times the table's second column, 0x4D
   in the record's +0xAA, the actor's +0x2/+0x6 divided by 64 into the
   payload's +0x48/+0x49, the grey triple at 0x80, D_800777B8 at the slot's
   +0x8 and the +0x44..+0x47 quad set to 0xF/1/0/0.  116 words, 0 differing.

   TWO MEASURED FACTS, and they are the whole fight:
   | spelling                                               | words | aligned |
   | as written below                                       |  116  |    0    |
   | the +0x54 and +0x60 stores BEFORE the +0x50 store      |  116  |   24    |
   | the +0x60 store first of the four                      |  117  |   14    |
   | `w' computed AFTER func_8004491C                       |  114  |   59    |
   | `r' read before func_8004491C                          |  115  |   38    |
   | `m' read before func_8004491C                          |  115  |   61    |
   | the table as `s16 []' with `[i * 2]' and `[i * 2 + 1]' |  116  |   25    |
   1. THE FOUR +0x4C..+0x60 STORES ARE WRITTEN IN ASCENDING OFFSET ORDER.
      The listing interleaves them -- its emitted order is 0x4C, 0x54, 0x60,
      0x50 -- and transcribing that is 24 rows.  This is the brief's "a
      store's position inside a block is not readable"; the ascending source
      order is what sched1 turns into the listing's order.
   2. `w = (u8 *)n + 0x20' MUST BE WRITTEN BEFORE func_8004491C, and that is
      worth the body's last TWO WORDS: written after the call the pseudo does
      not cross it, takes $a2 instead of a callee-saved register, and the
      frame comes out -0x20 with three saves where the target has -0x28 with
      four.  The target's `addiu $s0, $s1, 0x20' is EMITTED after the call
      (sched1 moves it; a pseudo-only add has no hard-register dependence on
      a CALL_INSN), so the listing cannot be read directly here -- only the
      SAVE COUNT says where the statement goes.
   3. The octant table is a 2-COLUMN array, `extern s16 D_b31f_80174708[][2]',
      indexed `[i][0]' and `[i][1]'.  Spelled as a flat `s16 []' with
      `[i * 2 + 1]' the +1 folds into the base (`addiu $a0, $a0, 0x2') where
      the target keeps it in the MEM displacement (`lh $v1, 0x2($v0)').

   MEASURED AND FREE, so NOT the reason this lands: a `tbl' pointer local for
   the three table references instead of naming the symbol (116/24 either
   way -- cse commons the address regardless, so this body is no evidence
   about that lever); `+ -0x20' instead of `- 0x20' on the mover's +0xA.
   The index is recomputed at all four sites because the intervening stores
   invalidate cse's entry for the +0x2A halfword; no local is involved.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016EB14(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;
    u8 *q;
    u8 *w;

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    q = D_b31f_80174704 + 0x20;
    n = func_8003FC64(0x12);
    if (n != NULL)
    {
        w = (u8 *)n + 0x20;
        n->unk_10 = (u32)func_b31f_8016E528;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_14 &= 0xFFF3;
        *(u8 **)(w + 0x24) = q;
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x20;
        *(s32 *)(w + 0x4C) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][0] << 18;
        *(s32 *)(w + 0x50) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] << 18;
        *(s32 *)(w + 0x54) = -0x80000;
        *(s32 *)(w + 0x60) = 0x14900;
        *(s16 *)(w + 0x18) = (*(u16 *)(q + 0x2A) >> 9) & 7;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        *(s16 *)((u8 *)r + 0x6) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
        *(s16 *)(q + 0xAA) = 0x4D;
        *(s8 *)(w + 0x48) = *(s16 *)((u8 *)src + 0x2) / 64;
        *(s8 *)(w + 0x49) = *(s16 *)((u8 *)src + 0x6) / 64;
        ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
        r->unk_08 = (u32)D_800777B8;
        w[0x44] = 0xF;
        w[0x45] = 1;
        w[0x46] = 0;
        w[0x47] = 0;
    }
}

void func_b31f_8016ECE4(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;
    u8 *q;
    u8 *w;
    u8 *g;
    u8 *g0;
    s32 t;
    s32 unused[2];

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    q = D_b31f_80174704 + 0x20;
    g0 = (u8 *)0x80010000;
    __asm__("" : "=r"(g) : "0"(g0));
    t = g[0x3611] & 3;
    if (t == 1 && (rand() & 1) == 0)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            w = (u8 *)n + 0x20;
            *(s16 *)(w + 0x12) = 3;
            n->unk_10 = (u32)func_b31f_8016E528;
            func_8004491C(n, (u32)D_80045340);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 &= 0xFFF3;
            *(u8 **)(w + 0x24) = q;
            m = n->unk_08;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x80;
            *(s32 *)(w + 0x50) = 0;
            *(s32 *)(w + 0x4C) = 0;
            *(s32 *)(w + 0x54) = 0;
            *(s32 *)(w + 0x60) = 0;
            *(s16 *)(w + 0x18) = (*(u16 *)(q + 0x2A) >> 9) & 7;
            r = (UnkSlot *)n->unk_0C;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            *(s16 *)((u8 *)r + 0x6) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
            *(s16 *)(q + 0xAA) = 0x4D;
            *(s8 *)(w + 0x48) = *(s16 *)((u8 *)src + 0x2) / 64;
            *(s8 *)(w + 0x49) = *(s16 *)((u8 *)src + 0x6) / 64;
            ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
            r->unk_08 = (u32)D_800777F4;
            r->unk_14 |= 0x80;
            w[0x44] = 3;
            w[0x45] = 6;
            w[0x46] = 0;
            w[0x47] = 0;
        }
    }
}

#if 0
/* THE PLAIN-C BODY, 118 words / 11 aligned differences.  Entry region
   (words 0..13, nop included) BYTE EXACT; all eleven rows are `src' and `q'
   exchanging $s2/$s3 from word 14 on.  `src' would need n_refs >= 10 at
   unchanged length: without a device `src' scores 2*6/63 = 0.190 against
   `q's 2*5/59 = 0.169, and the cancelled pair's accumulator takes `q' to
   3*9/59 = 0.457, so they swap.  Permuter: base=70 best=70 found=none. */
void func_b31f_8016ECE4_PLAIN(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;
    u8 *q;
    u8 *w;
    u8 *g;
    s32 t;
    s32 unused[2];

    src = *(UnkVec **)(D_b31f_80174704 + 0x8);
    q = D_b31f_80174704 + 0x20;
    g = (u8 *)0x80010000;
    t = g[0x3611] & 3;
    q += (u32)g;
    q -= (u32)g;
    if (t == 1 && (rand() & 1) == 0)
    {
        n = func_8003FC64(0x12);
        if (n != NULL)
        {
            w = (u8 *)n + 0x20;
            *(s16 *)(w + 0x12) = 3;
            n->unk_10 = (u32)func_b31f_8016E528;
            func_8004491C(n, (u32)D_80045340);
            r = (UnkSlot *)n->unk_0C;
            r->unk_14 &= 0xFFF3;
            *(u8 **)(w + 0x24) = q;
            m = n->unk_08;
            *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)src + 0x2);
            *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)src + 0x6);
            *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)src + 0xA) - 0x80;
            *(s32 *)(w + 0x50) = 0;
            *(s32 *)(w + 0x4C) = 0;
            *(s32 *)(w + 0x54) = 0;
            *(s32 *)(w + 0x60) = 0;
            *(s16 *)(w + 0x18) = (*(u16 *)(q + 0x2A) >> 9) & 7;
            r = (UnkSlot *)n->unk_0C;
            r->unk_1E = 0x1000;
            r->unk_1C = 0x1000;
            *(s16 *)((u8 *)r + 0x6) = D_b31f_80174708[(*(u16 *)(q + 0x2A) >> 9) & 7][1] * 6;
            *(s16 *)(q + 0xAA) = 0x4D;
            *(s8 *)(w + 0x48) = *(s16 *)((u8 *)src + 0x2) / 64;
            *(s8 *)(w + 0x49) = *(s16 *)((u8 *)src + 0x6) / 64;
            ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = 0x80;
            r->unk_08 = (u32)D_800777F4;
            r->unk_14 |= 0x80;
            w[0x44] = 3;
            w[0x45] = 6;
            w[0x46] = 0;
            w[0x47] = 0;
        }
    }
}
#endif

/* 21 words, 0 differing, first compile. The result is 1 or 0, NOT the callee's
   return value: `addiu $v0, $zero, 0x1' overwrites $v0 after the `beqz', and
   the `addu $v1, $v0, $zero' copy is regmove carrying that 1 to the `sb'. */
s32 func_b31f_8016EEBC(void)
{
    u8 *q;
    s32 r;

    q = D_b31f_80174704 + 0x20;
    r = func_800C07AC(D_b31f_80174704);
    *(s32 *)(q + 0xA4) = r;
    if (r == 0)
    {
        return 0;
    }
    q[0xB0] = 1;
    q[0xB1] = 0x3C;
    return 1;
}

s32 func_b31f_8016EF10(u8 *p, void *b, u8 *c)
{
    u16 k;
    s32 v;

    if ((*(u16 *)(c + 0x14) & 0x40) != 0)
    {
        return 0;
    }
    k = D_b31f_80174CCC[1];
    v = k;
    if (v == 0)
    {
        p[0xB2] = 0;
    }
    else
    {
        if (D_b31f_80174CCC[0] < ++D_b31f_80174CD0)
        {
            D_b31f_80174CCC += 2;
            D_b31f_80174CD0 = 0;
        }
        *(s16 *)(p + 0x2A) = (k & 7) << 9;
        *(u16 *)(p + 0x46) |= 0x8000;
        switch (v & 0xF8)
        {
        case 8:
            func_b31f_8016BF74(p, b, c, p);
            return 0;
        case 0x10:
            if (*(u8 **)(c + 0x2C) != D_b31f_8017467C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_8017467C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_8017467C), 0);
            }
            break;
        case 0xF8:
            if (*(u8 **)(c + 0x2C) != D_b31f_801746FC)
            {
                *(u8 **)(c + 0x2C) = D_b31f_801746FC;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_801746FC), 0);
            }
            break;
        case 0xF0:
            if (p[0x9B] != 0)
            {
                break;
            }
            *(s16 *)(p + 0x2A) = func_b31f_8016A928((u8 *)b) << 9;
            if (*(u8 **)(c + 0x2C) != D_b31f_80174694)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174694;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174694), 0);
            }
            if (func_800BBA40(c[0x24], c[0x25], *(s16 *)(p + 0x88), D_800DF45C, 0x2800, 0x208020, func_b31f_8016EEBC) == 0)
            {
                return 0;
            }
            *(s16 *)(p + 0x96) = 0;
            p[0x9B] += 1;
            D_80083460h[5] += 2;
            break;
        }
    }
    func_800A9A0C(p);
    return 0;
}

/* Second member of the +0x6D/+0x71/+0x46 pair -- see func_b31f_8016A908 near
   the top of this file for the class, its arity evidence and its two priced
   spellings. 8 words, 0 differing, first compile. */
void func_b31f_8016F140(u8 *p)
{
    p[0x6D] = 0;
    p[0x71] &= 0x7F;
    *(u16 *)(p + 0x46) &= 0x7FFF;
}

/* The bank's 0x112 actor spawner, and the one function in this unit that
   PUBLISHES the actor it makes: it parks the node in D_b31f_80174CD8, which
   func_b31f_801724D4 and func_b31f_80172160 read back. Allocate the node off
   D_80083498, install func_b31f_8016F2E0 as the node's +0x10 driver, put
   0x32 in the payload's +0x13 state, dress the slot from this bank's
   D_b31f_80174A2C facing table, arm the two 0x14/0x1C flag words from the
   low two bits of the first parameter, hand the node to func_800A9C18 and
   arm the +0x8C continuation func_b31f_8016F78C. Returns the payload.
   96 words, 0 differing, two compiles.

   The twin is the landed func_b44_801708BC (csrc/ovl_dng_b44.c, 114 words,
   dngtwin 0.800) -- read its comment and, through it, func_800B23F8's.
   DELTAS: the D_b31f_80174CD8 publish, which b44 has no analogue for; +0x13
   takes 0x32, not 0x2c; THERE IS NO `(a & ~3) == 0' THIRD ARM, which is the
   whole 18-word gap; and the tail gains three stores b44 has not got --
   `w[0x9B] = 0', `*(s16 *)(w + 0xB0) = 0' and `r->unk_14 |= 0x80' -- between
   the +0x8C install and the func_800AA36C call.

   THE ONE FACT THAT IS THIS BODY'S OWN, and it follows from that missing
   third arm: THE `c' STORE AT r+0x25 GOES AFTER THE r+0x2C DRESS, where b44
   writes it before. Spelled b44's way it is 96 words and 9 aligned
   differences with every row an $s4/$s5 exchange -- `a' and the `c'/`w' pair
   holding each other's callee-saved register. MECHANISM, confirmed in the
   `-da' .greg dump: with no `(a & ~3)' test the incoming-`a' pseudo has
   THREE references where b44's has four, so allocno_compare's numerator is
   floor_log2(3)*3 = 3 instead of floor_log2(4)*4 = 8 and `a' loses to `c';
   moving the `c' store one statement later lengthens `c' live range enough
   to reverse the ranking. Rejected on the way:
   | `(a & 3)' inlined at both tests instead of `k'       | 96 |  9 |
   | a do-while(0) reference bump round `k = a & 3'       | 96 | 12 |
   | `k = a & 3' hoisted to the top of the block          | 98 | 47 |
   | `w = p' moved below the r+0x25 store                 | 96 |  9 |
   This is a STATEMENT-ORDER fact, the class that follows neither shape nor
   frame, so no twin could have predicted it; `-da' found it in one compile.

   ALL FOUR OF b44'S OWN PRICED FACTS HOLD HERE, two of them to the digit:
   | `s32 a' with `(s16)a' at the func_800A9C18 call  | 93 | 23 | b44 111/30
   | no `w', the three late stores through `p'        | 95 | 31 | b44 113/8
   | `w[0x9C] = 0xFF' for `*(s8 *)(w + 0x9C) = -1'    | 95 |  2 | b44 113/2
   | `func_800AA36C(w, m, r, w)'                      | 96 |  1 | b44     1
   b44's `b'/`c' WIDTH fact is CARRIED UNMEASURED and declared so: this
   listing emits the parameter copies in the same a0, a1, a3, a2 order b44
   names as the tell for u16/u16, so the widths were written from that and
   never flipped.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
u8 *func_b31f_8016F160(s16 a, u16 b, u16 c, s16 d)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *p;
    u8 *w;
    s32 k;

    p = NULL;
    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        p = (u8 *)n + 0x20;
        w = p;
        D_b31f_80174CD8 = (u8 *)n;
        n->unk_10 = (u32)func_b31f_8016F2E0;
        p[0x13] = 0x32;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = d;
        r = (UnkSlot *)n->unk_0C;
        *(u8 **)((u8 *)r + 0x2C) = D_b31f_80174A2C;
        *((u8 *)r + 0x25) = c;
        k = a & 3;
        *((u8 *)r + 0x24) = b;
        if (k == 1)
        {
            *(u32 *)(p + 0x14) |= 0x6000;
            *(u32 *)(p + 0x1C) |= 0x6000;
        }
        else if (k >= 2)
        {
            *(u32 *)(p + 0x14) |= 0x2000;
            *(u32 *)(p + 0x1C) |= 0x2000;
        }
        func_800A9C18(n, m, r, a);
        w[0x9A] = 0xFF;
        *(s8 *)(w + 0x9C) = -1;
        *(u32 *)(w + 0x8C) = (u32)func_b31f_8016F78C;
        w[0x9B] = 0;
        *(s16 *)(w + 0xB0) = 0;
        r->unk_14 |= 0x80;
        func_800AA36C(w, m, r, p);
    }
    return p;
}

/* The banked room script's per-frame actor driver, 299 words, 0 differing:
   the 0.905 relink of the landed func_b34_801718E0 (csrc/ovl_dng_b34.c, 258
   words). READ THAT COMMENT for the shape -- its `h'/`h2' handler locals,
   the three narrowing copies of the `& 7' facing index (`v', `k1', `k2'),
   the ground-height tail written ONCE and the `q' alias all hold here and
   are not repeated. The bank-local deltas are the +0x8C gate's handler
   (func_b31f_8016F78C) and the facing table (D_b31f_80174AD4).

   THIS COPY IS 41 WORDS LONGER THAN b34'S AND THE WHOLE DELTA IS A NEW HEAD,
   two blocks ahead of b34's first statement:

   1. `if ((*(u32 *)(p + 0x14) & 0x800000) != 0)' -- clear that bit, call
      func_800353F4(&D_800F8BBC), then p[0x6D] = 0, p[0x9B] = 0 and
      p[0x71] &= 0x7F. 17 words.
   2. `if ((D_80013714 & 8) != 0)' -- a two-pass DESCENDING walk over the
      engine's +0xAC pointer pair, clearing 0x40 in the +0x14 halfword of
      whatever each slot's -0x14 back-pointer names. 22 words.

   THE ONE THING THAT TOOK WORK is the base of that walk: the +0xAC pair must
   be read off a POINTER LOCAL (`t = D_800E3D7C;' before the loop). Indexed
   straight off the symbol -- `*(u8 **)(i * 4 + D_800E3D7C + 0xAC)' -- the
   `lw %lo(D_800E3D7C)' cannot leave the loop, because the stores inside it
   may alias the symbol, so loop.c gets no giv at all: 300 words and 11
   aligned differences, every row inside the loop.

   WHICH OF b34'S FACTS INVERTED, AND THE PROLOGUE SAID SO. Same frame
   (-0x30) and the same six saves, but a different SAVE ORDER -- b34 stores
   $s1 first, this copy $s2 -- so b34 has p = $s1 / q = $s2 and this copy has
   p = $s2 / q = $s1, and THE ALIAS SPLIT INVERTS WITH IT. b34 names `q' only
   at +0x1C and +0x88; here +0x71, the +0x6D read, +0x2A and the FOURTH
   ARGUMENT of all five handler calls are `q' as well, and only +0x8C, +0x9A,
   +0x94, +0x98, +0x9D, +0x90, +0x92 and the new head are `p'. Written b34's
   way -- `p' at those nine sites -- this body is 299 words and 53 aligned
   differences, and the residue is the whole $s1/$s2 assignment exchanged.
   Dropping the alias altogether is 296 words / 104 (b34 priced that same
   change at 255 / 120 on its own body).

   MEASURED AND FREE, so neither is the reason this lands: the head's three
   stores written 0x71, 0x6D, 0x9B rather than 0x6D, 0x9B, 0x71 (299 / 0);
   and `(*(u16 *)0x80013714 & 8)' in place of the declared symbol (299 / 0).
   The CONSTANT form is not free in func_b31f_8016D6F0 below, where it is the
   whole landing, so the two spellings of this one test in this one file are
   deliberate rather than an oversight.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8016F2E0(u8 *p, UnkVec *b, u8 *c)
{
    void (*h)(u8 *, UnkVec *, u8 *, u8 *);
    void (*h2)(u8 *, UnkVec *, u8 *, u8 *);
    u8 *q;
    u8 *e;
    u8 *t;
    s16 dir;
    s32 r;
    s32 v;
    s16 k1;
    s16 k2;
    s32 i;

    q = p;
    if ((*(u32 *)(p + 0x14) & 0x800000) != 0)
    {
        *(u32 *)(p + 0x14) &= 0xFF7FFFFF;
        func_800353F4((u32)D_800F8BBC);
        p[0x6D] = 0;
        p[0x9B] = 0;
        p[0x71] &= 0x7F;
    }
    if ((D_80013714 & 8) != 0)
    {
        t = D_800E3D7C;
        for (i = 1; i >= 0; i--)
        {
            e = *(u8 **)(t + i * 4 + 0xAC);
            if (e != NULL)
            {
                *(u16 *)(*(u8 **)(e - 0x14) + 0x14) &= 0xFFBF;
            }
        }
    }
    if ((D_80083462 & 0x2000) != 0)
    {
        h = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
        if (h == (void (*)(u8 *, UnkVec *, u8 *, u8 *))func_b31f_8016F78C)
        {
            h(p, b, c, q);
        }
        else
        {
            q[0x71] &= 0x7F;
        }
        return;
    }
    dir = (s8)q[0x6D];
    if (func_800A9E70(p, b, c, q) != 0)
    {
        return;
    }
    h2 = *(void (**)(u8 *, UnkVec *, u8 *, u8 *))(p + 0x8C);
    if (h2 != NULL)
    {
        h2(p, b, c, q);
    }
    D_b31f_80174AD4[p[0x9A]](p, b, c, q);
    if (dir != *(s8 *)(q + 0x6D))
    {
        func_800AA36C(p, b, c, q);
    }
    if ((*(u16 *)(c + 0x14) & 0x8000) == 0)
    {
        v = ((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7;
        k1 = v;
        k2 = v;
        if (*(s16 *)(p + 0x94) != k1)
        {
            e = *(u8 **)(c + 0x2C);
            if (e != NULL)
            {
                func_80047738(c, e[k1], *(s8 *)(c + 0x4));
            }
            *(s16 *)(p + 0x94) = v;
        }
        if (D_8006CCF8[k2] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
        if ((*(s32 *)(q + 0x1C) & 0x20) == 0)
        {
            if ((*(u16 *)(c + 0x14) & 0x40) == 0)
            {
                func_800478B8(c);
            }
        }
        else
        {
            *(u16 *)(c + 0x14) |= 0x7000;
        }
        func_800A020C(*(s32 *)(q + 0x1C), c + 0xC);
    }
    else if ((*(u16 *)(c + 0x14) & 0x800) != 0)
    {
        *(u16 *)(c + 0x14) &= 0x8FFF;
    }
    else
    {
        *(u16 *)(c + 0x14) |= 0x7000;
    }
    b->unk_00 += b->unk_0C;
    b->unk_04 += b->unk_10;
    if ((*(u16 *)(p + 0x98) & 0x8) != 0)
    {
        p[0x9D] = 0;
    }
    else
    {
        b->unk_14 += (*(s8 *)(p + 0x9D) * 5) << 14;
        p[0x9D]++;
    }
    *(s32 *)(p + 0x90) += b->unk_14;
    if ((*(u16 *)(p + 0x98) & 0x4) == 0)
    {
        r = func_800BCB04(*(u16 *)((u8 *)b + 0x2), *(u16 *)((u8 *)b + 0x6), *(u16 *)(q + 0x88) - 0x20);
        if ((s16)r < 0x200)
        {
            if (*(s16 *)(p + 0x92) + *(s16 *)(q + 0x88) < (s16)r)
            {
                *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
            }
            else
            {
                if ((s16)r >= *(s16 *)(q + 0x88))
                {
                    *(s32 *)(p + 0x90) = 0;
                }
                else
                {
                    *(s16 *)(p + 0x92) = r - *(u16 *)(q + 0x88);
                }
                b->unk_14 = 0;
                *(u32 *)(q + 0x1C) |= 0x8000000;
                p[0x9D] = 0;
            }
            if ((*(u32 *)(q + 0x1C) & 0x40000000) != 0)
            {
                *(u32 *)(q + 0x1C) &= 0xBFFFFFFF;
                r = func_800BCB04((c[0x24] << 6) | 0x20, (c[0x25] << 6) | 0x20, *(u16 *)(q + 0x88) - 0x20);
                *(u16 *)(p + 0x92) += *(u16 *)(q + 0x88) - r;
                *(u16 *)(q + 0x88) = r;
            }
        }
        else
        {
            *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
        }
    }
    else
    {
        *(u32 *)(q + 0x1C) &= 0xF7FFFFFF;
    }
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)(q + 0x88) + *(u16 *)(p + 0x92);
    *(u16 *)(c + 0x14) |= 0x40;
}

void func_b31f_8016F78C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 k;
    u16 x;

    (void)&x;
    if ((D_80083462 & 0x1000) != 0)
    {
        p[0x9A] = 0xE;
        func_b31f_8016FA84(p, b, c, d);
        return;
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        if ((*(s32 *)(d + 0x1C) & 0x100) != 0)
        {
            func_800AA258(p, b, c, d);
            return;
        }
        k = 0xE;
        if (p[0x9A] != k)
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A2C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A2C), 0);
            }
            p[0x9A] = k;
        }
        *(u16 *)(p + 0x98) &= 0xFFF3;
        if (*(s16 *)(d + 0x64) != 0)
        {
            if (func_800AA6B4(p, b, c, D_b31f_80174A64) != 0)
            {
                return;
            }
        }
        if ((*(s32 *)(d + 0x1C) & 0x80000) != 0)
        {
            func_800AA888(p, b, c, d);
            func_b31f_8017092C(p, b, c, d);
            *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
            func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A2C), 0);
            *(s32 *)(p + 0x90) = 0;
            return;
        }
    }
    c[0x26] = func_8009FB34(c[0x24], c[0x25]);
    if (*(s8 *)(d + 0x6D) <= 0)
    {
        return;
    }
    if ((*(s32 *)(d + 0x1C) & 0x20) != 0)
    {
        func_800A9A0C(d);
        return;
    }
    if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
    {
        if ((D_80083462 & 0x2000) != 0)
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
        }
        if ((*(u16 *)0x80013714 & 8) != 0)
        {
            func_b31f_80174320(p, b, c);
            d[0x71] &= 0x7F;
            func_800A9A0C(d);
            *(u16 *)(d + 0x46) &= 0x7FFF;
            return;
        }
        if ((s16)func_b31f_80170224(p, b, c, 0) == 0)
        {
            return;
        }
        *(u16 *)(d + 0x46) |= 0x4000;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    d[0x71] &= 0x7F;
    func_800A9A0C(d);
    func_b31f_8016FCE4(p, b, c, d);
}

/* Advance the record one step along its stored 0x74/0x7C trail: the 0.956
   relink of the landed func_b25_801724B0 (csrc/ovl_dng_b25.c, 143 words).
   Read b25's comment for the shape -- the inverted func_b31f_80170418 gate,
   `t = (s16)func_8009A66C(...)' cast AT THE ASSIGNMENT, and THE DIVISOR IN
   THE TAIL BEING `t' REUSED rather than a separate local. The merged divisor
   was RE-MEASURED on this body and holds harder here than on b25's: a
   separate `s32 n' for it is 153 words and 41 aligned differences here
   against b25's 144 / 18. The inverted gate and the cast-at-the-assignment
   were carried over unmeasured; b25 priced the cast on its own body at 8.

   FOUR DELTAS FROM b25, AND THE LAST ONE IS THE ONLY ONE THAT TOOK WORK.

   1. The facing table is the bank-local D_b31f_80174A24, not the resident
      D_800E2348.
   2. b25's trailing `*(s16 *)(p + 0x9E) = 0;' after func_80047784 IS ABSENT
      here -- this listing has no `sh $zero, 0x9E($s4)'.
   3. A NEW PRE-TEST BLOCK between the two halves of b25's `&&', so the
      0x8A test is NESTED rather than `&&'-joined:
      `if (p[0x9A] != 0xF) { *(s32 *)(p + 0x90) = 0; b->unk_14 = 0;
      p[0x9D] = 0; }'. That is the `lbu $v0, 0x9A($s4)' / `addiu $s5, $zero,
      0xF' / `beq $v0, $s5' head and the three stores behind it, 7 words.
   4. THE `p[0x9A] = 0xF' ARM IS WRITTEN TWICE, under a SPLIT gate -- `if
      (t == 3) { if (gate) call; else p[0x9A] = 0xF; } else p[0x9A] = 0xF;'
      -- not once under b25's three-term `&&'. MEASURED: b25's single-arm
      spelling is 149 words and 19 aligned differences here, and every one of
      those 19 rows is this one cause. Duplicating the arm gives 0xF two
      references far apart, so allocno_compare hands the constant a
      callee-saved register of its own: the target keeps 0xF in $s5 for the
      whole body (shared with the new pre-test's compare), pushes `b' out to
      $s6, and pays the extra `sw $s5, 0x2C($sp)' / `lw $s6, 0x30($sp)'
      frame pair. Those two words plus the duplicated `sb' are exactly the
      three this body has over the single-arm spelling, and the `t != 3' arm
      is the one that gets $s5 while the inner gate's arm rematerialises 0xF
      into $v0 in its two branch delay slots. Probably macro residue: the
      three-term gate reads like a configuration macro collapsing to two
      nested tests.

   152 words, 0 differing, 0 aligned differences. No jump table and no rodata
   of its own -- the listing opens at `glabel'. The second parameter is
   written through once (b->unk_14) and otherwise only passed on. */
void func_b31f_8016FA84(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    s32 r;
    s32 t;
    s32 x;
    s32 y;

    if (*(s8 *)(d + 0x71) > 0)
    {
        if (p[0x9A] != 0xF)
        {
            *(s32 *)(p + 0x90) = 0;
            b->unk_14 = 0;
            p[0x9D] = 0;
        }
        if (d[0x71] > *(s16 *)(d + 0x8A))
        {
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A24)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A24;
                func_80047784(c, D_b31f_80174A24[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
            }
            x = c[0x24];
            y = c[0x25];
            func_8009A3D0(x, y, (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            r = func_800A0818(x, y, *(d + *(s16 *)(d + 0x8A) + 0x74), *(d + *(s16 *)(d + 0x8A) + 0x7C), (u16 *)(p + 0x98));
            t = (s16)func_8009A66C((s16)r, c, d, 0x20);
            c[0x24] = *(d + *(s16 *)(d + 0x8A) + 0x74);
            c[0x25] = *(d + *(s16 *)(d + 0x8A) + 0x7C);
            *(s16 *)(d + 0x8A) = *(u16 *)(d + 0x8A) + 1;
            func_8009A21C(c[0x24], c[0x25], (*(u32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            *(s16 *)(d + 0x2A) = r;
            if (t == 3)
            {
                if ((D_80083462 & 0x80) == 0 && (*(u16 *)(c + 0x14) & 0x8000) == 0)
                {
                    func_b31f_80170418(p, b, c, d);
                }
                else
                {
                    p[0x9A] = 0xF;
                }
            }
            else
            {
                p[0x9A] = 0xF;
            }
            *(s32 *)(p + 0x8C) = 0;
            *(u32 *)(d + 0x1C) |= 0x40000000;
            if ((D_80083462 & 0x80) != 0)
            {
                *(s16 *)(p + 0x96) = 0;
            }
            else
            {
                *(s16 *)(p + 0x96) = 8;
                t = d[0x71];
                if (t > 0)
                {
                    *(s16 *)(p + 0x96) = 8 / t;
                }
            }
        }
    }
}

/* 332 words, 0 differing.  The bank's walk step -- a reduction of
   func_b31f_8016BF74 above (read that comment first for the shared text).

   THE ONE SPELLING FACT: `s += e; s -= e;' after the two arms.  A CANCELLED
   REGISTER PAIR, and it is the whole landing.  Without it the loop heading
   lands in $a0 where the target has $v1, three rows (332/3), and that park
   survived five agents.

   WHY IT WORKS, read off the dumps.  `s' is seeded a hard-$a0 preference by
   global.c's set_preference off `(set (reg 273) (ashift (reg s) 16))' -- the
   `sll $a0, $s0, 16' at 8016FFC0, whose temp local-alloc ties to $a0 -- and
   expand_preferences (global.c:523) then DONATES that preference to `e',
   because `e' dies in the arm insn that sets `s' and the two do not conflict.
   prune_preferences strips $a0 from `s' (it crosses the call) and KEEPS it on
   `e' (which crosses none), and `e' is allocated first, so find_reg honours
   $a0 over the scan's $v1.
   The pair makes `e' live past the arms into the join block where `s' is
   live, so CONFLICTP(e, s) holds and expand_preferences' fourth gate fails:
   the donation never happens.  `.greg' goes from
   `;; 86 conflicts: ... 90 98 380 2 29' + `;; 86 preferences: 4' -> `86 in 4'
   to `;; 86 conflicts: ... 90 92 98 380 2 29' with NO preferences line at all
   -> `86 in 3'.  With no preference, find_reg's pass-0 scan walks hard
   registers from 0: $zero/$at fixed, $v0 is a conflict, $v1 is the first fit.

   AND IT IS FREE: flow runs before combine, so flow's liveness sees both
   insns (`.flow' carries the `(plus:SI (reg/v:SI 92) ...)'), and combine then
   folds the addu against the subu to a no-op move and deletes both
   (`.combine' carries neither).  332 words either way.

   WHAT THE PARK HAD RULED OUT, AND WHY IT WAS WRONG.  The park closed this
   very axis -- "make `e' conflict with `s'" -- on the grounds that `e' live
   past the arms must cost a real instruction, because the target carries two
   UNFILLED delay slots there (8016FFA4, 8016FFB8) and so emitted nothing dbr
   or the scheduler could have used.  That reasoning is sound for a real
   instruction and does not apply to a device that exists only between flow
   and combine.  A cancelled pair on ONE name (`e++; e--;') is NOT a
   substitute: it is a dead store, flow deletes it, and it measures 332/3.
   The pair has to be the two-name form so the store is live.
   All four spellings measure 332/0: `s += e; s -= e;', `s -= e; s += e;',
   `s ^= e; s ^= e;', `s = s + e; s = s - e;'.

   Also measured flat at 332/3 on this body, all five mechanical sweeps, first
   run on this park: refsweep (20 names x 2264 positions, single-name pairs
   only), devsweep (1239 wrappers), widthsweep, stmtsweep, partsweep. */
void func_b31f_8016FCE4(u8 *p, void *b, void *c, u8 *d)
{
    s32 cc2;
    u8 *g2;
    s32 e;
    u8 *t;
    u16 *w;
    s16 f;
    s32 i;
    s16 m;
    s32 s;
    s32 v;
    s32 k;
    s32 kk;
    s32 x;
    s32 y;
    u8 *tb;
    s32 e2;

    f = 0;
    if ((D_80083462 & 0x4000) != 0 || *(s8 *)(d + 0x71) >= 0)
    {
        func_800A9A0C(d);
        return;
    }
    if ((D_80083462 & 0x2000) == 0)
    {
        return;
    }
    func_800A19E4((s32)c, d, 3, 6, p + 0x9C);
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x410) != 0)
    {
        if ((v & 0x400) != 0)
        {
            e2 = (s32)func_800A02AC(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25));
            if (e2 != 0)
            {
                t = *(u8 **)(e2 - 0x14);
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), t[0x24], t[0x25], (u16 *)(p + 0x98));
                d[0x71] &= 0x7F;
                return;
            }
            cc2 = 0x80000000;
            if (*(s32 *)(d + 0x14) >= 0)
            {
                do
                {
                    *(s32 *)(d + 0x14) |= cc2;
                } while (0);
                *(s16 *)(d + 0x2A) = *(u16 *)(d + 0x2A) + ((func_800A6D30() & 7) << 9);
            }
        }
        else
        {
            if (func_800A04F0_r(d, *(u8 *)(c + 0x24), *(u8 *)(c + 0x25), *(s16 *)(d + 0x2A)) != NULL)
            {
                d[0x71] &= 0x7F;
                return;
            }
        }
    }
    else if ((*(u16 *)(d + 0x46) & 0x8000) == 0)
    {
        if ((v & 0x20000) != 0)
        {
            k = ((d[0x45] + ((s16)(*(u16 *)(D_800814A8 + 0x2A)) >> 9)) & 7) * 2;
            x = D_80082E80[0x24] + *(u16 *)(k + (s32)D_8006CCD8);
            y = D_80082E80[0x25] + *(u16 *)(k + (s32)D_8006CCE8);
            if (*(u8 *)(c + 0x24) == (u16)x && *(u8 *)(c + 0x25) == (u16)y)
            {
                d[0x71] &= 0x7F;
                return;
            }
            w = (u16 *)(p + 0x98);
            m = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), x, y, w);
            *(s16 *)(d + 0x2A) = m;
            if ((s16)func_8009A66C(m, (u8 *)c, d, 0x20) <= 0)
            {
                *(s16 *)(d + 0x2A) = func_800A0818(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25], w);
            }
            if (func_8009FD7C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), D_80082E80[0x24], D_80082E80[0x25]) != 0)
            {
                f = 1;
            }
        }
        else
        {
            func_800A0E6C((u8 *)c, *(s8 *)(p + 0x9C), d, p + 0x98);
        }
    }
    i = 0;
    tb = (u8 *)D_8006CCD8;
    do
    {
        e = *(s16 *)(d + 0x2A);
        if ((*(u16 *)(p + 0x98) & 2) != 0)
        {
            s = e - D_8006CD00[i];
        }
        else
        {
            s = e + D_8006CD00[i];
        }
        s += e;
        s -= e;
        if ((s16)func_8009A66C((s16)s, (u8 *)c, d, 0x20) > 0)
        {
            if (i >= 3 && f != 0)
            {
                d[0x71] &= 0x7F;
                return;
            }
            *(s16 *)(d + 0x2A) = s;
            *(d + (d[0x71] & 0x7F) + 0x74) = *(u8 *)(c + 0x24);
            *(d + (d[0x71] & 0x7F) + 0x7C) = *(u8 *)(c + 0x25);
            d[0x71]++;
            func_8009A3D0(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            kk = (*(u16 *)(d + 0x2A) >> 8) & 0xE;
            *(u8 *)(c + 0x24) += *(u8 *)(kk + (s32)tb);
            *(u8 *)(c + 0x25) += *(u8 *)(kk + (s32)D_8006CCE8);
            func_8009A21C(*(u8 *)(c + 0x24), *(u8 *)(c + 0x25), (*(s32 *)(d + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            break;
        }
        if (i == 0 && D_80082EA4 != *(u16 *)(c + 0x24))
        {
            if ((s16)func_8009A180(d, *(u8 **)(D_800814A8 + 0x58) + 0x20) != 0)
            {
                return;
            }
        }
        i++;
    } while (i < 8);
    if (i >= 8)
    {
        d[0x71] &= 0x7F;
        *(u16 *)(d + 0x46) &= 0x7FFF;
        func_800A9A0C(d);
        return;
    }
    *(u16 *)(d + 0x46) &= 0x7FFF;
    p[0x9C] = *(u8 *)(c + 0x26);
    d[0x6D]--;
    g2 = (u8 *)&D_80083460;
    *(u16 *)(g2 + 0x8) += 1;
    if (*(s8 *)(d + 0x6D) == 0)
    {
        d[0x71] &= 0x7F;
        return;
    }
    i = (s16)func_800BCB04((*(u8 *)(c + 0x24) << 6) | 0x20, (*(u8 *)(c + 0x25) << 6) | 0x20, (s16)(*(u16 *)(d + 0x88) - 0x20));
    if (i < 0x200)
    {
        *(s16 *)(d + 0x88) = i;
    }
}

/* A stub that always reports "no": two words, `jr $ra' with
   `addu $v0, $zero, $zero' in the delay slot. The forward declaration and
   the sole call site -- func_b55_80171BE0's
   `(s16)func_b31f_80170214(p, b, c, d) == 0' -- were already in this unit, so
   the four parameters are the ones that declaration names even though the
   body reads none of them. 2 words, 0 differing. */
s32 func_b31f_80170214(u8 *p, void *b, void *c, u8 *d)
{
    return 0;
}

void func_b31f_8017021C(void)
{
}

/* The +0x9A state dispatcher behind func_800ADDA0's answer: the 0.847 relink
   of the landed func_b57_801731CC (csrc/ovl_dng_b57.c, 81 words). 96 words,
   0 differing, on the first compile. One bank-local delta -- the arm callee
   is func_b31f_8016FCE4, this unit's walk step, rather than
   func_b57_801726C8 -- and one new block:

   THE 15 EXTRA WORDS ARE AN OUTER `*(u16 *)(p + 0xAE) != 0' GATE around the
   func_800ADDA0 call and the `(s16)d' arm, with `r = 0' as its ELSE. b57
   calls func_800ADDA0 unconditionally.

   ALL THREE OF b57'S FACTS HOLD, re-measured on this body:

   | spelling                                      | words | aligned diffs |
   | as written below                              |  96   |      0        |
   | no `p = a' local, `a' at every use            |  90   |     30        |
   | `if (d != 0)' instead of `(s16)d != 0'        |  94   |      5        |
   | case 2 emitted before case 0                  |  94   |     16        |

   b57 priced those three at 8, 59 and 47 on its own body.

   TWO FACTS OF THIS COPY'S OWN, both measured:

   * THE a/p SPLIT IS WIDER THAN b57'S. b57 names `p' at every use after the
     copy; here case 0's `a[0x9A] = 0xE' and case 2's FIRST ARGUMENT name the
     PARAMETER `a' instead. That is the `sb $v0, 0x9A($s1)' and the
     `addu $a0, $s1, $zero' in the case-2 dispatch's delay slot, where every
     other reference is $s0. b57's uniform `p' at those two sites is 90 words
     and 27 aligned differences.
   * `r = 0' MUST BE THE GATE'S `else' ARM, not an initialiser above the
     gate: `r = 0;' before the `if' is 96 words and 7 aligned differences.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   THIS COPY'S OWN CONSTANT: 0xae -> 0xb0.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
s32 func_b31f_80170224(u8 *a, void *b, void *c, s32 d)
{
    u8 *p;
    s16 r;

    p = a;
    if (*(u16 *)(p + 0xb0) != 0)
    {
        r = func_800ADDA0(b, c, p, 3, 6, (s32)(p + 0x9C));
        if (r < 0)
        {
            return 0;
        }
        if ((s16)d != 0)
        {
            func_b31f_8016FCE4(p, b, c, p);
            return 0;
        }
    }
    else
    {
        r = 0;
    }
    switch (r)
    {
    case 0:
        a[0x9A] = 0xE;
        func_800A9A0C(p);
        return 0;
    case 2:
        func_b31f_8016FCE4(a, b, c, p);
        return 0;
    case 1:
        p[0x71] &= 0x7F;
        if ((s16)func_800A2BDC(p) != 0)
        {
            *(u16 *)(p + 0x46) &= 0x7FFF;
            return 0;
        }
    default:
        p[0x71] &= 0x7F;
        if ((D_80083462 & 8) == 0)
        {
            return 1;
        }
        *(u16 *)(p + 0x46) &= 0x7FFF;
        return 0;
    }
}

/* func_800D9884 (csrc/ovl_dungeon_800D50FC.c) minus its trailing D_80083462
   test, in the 29-word form: the 0.933 relink of the landed
   func_b44_8017291C (csrc/ovl_dng_b44.c, 31 words) WITH ITS
   `func_800AD594(d, 5)' CALL DROPPED. That is the whole 31-to-29 delta -- the
   listing goes straight from `beqz $v0' (with a bare `nop' in its delay slot
   where b44 sets up $a0) to `jal func_800A4ACC', so there is no 0x4/0x5
   per-object constant to re-dress in this copy at all. The outer gate's
   failure falls through to the epilogue and the inner gate's failure returns,
   so both branches land on the same word; the inner result is read as a
   halfword (`sll 16' with no `sra', then `blez').

   29 words, 0 differing, first compile. No jump table and no rodata of its
   own -- the listing opens at `glabel'.
   The 1.000 dngfam clone of func_b31f_8016CB0C above -- listing against
   listing the only difference is the installed handler, func_b31f_8016F78C
   here against func_b31f_8016B778 there. */
void func_b31f_801703A4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    if (func_800AB1C0(p, b, c, d) != 0)
    {
        func_800A4ACC(d);
        if ((s16)func_800AD9B4(c, d) <= 0)
        {
            return;
        }
        *(void **)(p + 0x8C) = func_b31f_8016F78C;
        *(s32 *)(p + 0x90) = 0;
    }
}

/* csrc/ovl_dng_b05.c's func_b05_80171D6C facing-table installer on the
   bank-local D_b31f_80174A7C, with a *(s32 *)(p + 0x90) = 0 / b->unk_14 = 0 /
   p[0x9D] = 0 tail. The table base is a pointer local because it is used
   twice -- stored at c+0x2C and indexed. 34 words, 0 differing, first
   compile. */
void func_b31f_80170418(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *t;

    p[0x9A] = 0x10;
    p[0x9B] = 0;
    t = D_b31f_80174A7C;
    *(u8 **)(c + 0x2C) = t;
    func_80047784(c, t[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
    *(s32 *)(p + 0x90) = 0;
    b->unk_14 = 0;
    p[0x9D] = 0;
}

/* The banked room script's fall-and-land state machine, 205 words,
   0 differing, FIRST COMPILE: the 0.933 relink of the landed
   func_b31f_8016CB80 above (213 words). Read that comment and, through it,
   func_b28_801724E8's, for the shape. Four deltas, all read off this
   listing:

   1. THE DRIFT ACCUMULATOR IS p + 0xA4, not 8016CB80's p + 0xA0. All four
      sites move: the case 0 clear, the two p + 0x90 adjustments and the
      func_800644B8 store.
   2. CASE 3 IS A SINGLE DRESS FROM ONE TABLE, this bank's D_b31f_80174A2C.
      8016CB80's p[0xB3] gate and its two duplicated dress arms are absent,
      which is where the 8-word gap goes -- so its fact about those arms
      being duplicated rather than a ternary, and about the `then' being
      `p[0xB3] == 0', is NOT APPLICABLE here.
   3. The tail installs func_b31f_8016F78C, not func_b31f_8016B778.
   4. Everything else is 8016CB80 verbatim: case 0 with no gate at all, the
      drift shift of 10, case 2 carrying no dress, and a tail with no
      func_800AD594 call.

   BOTH OF 8016CB80'S PRICED FACTS HOLD AND REPRODUCE ITS FIGURES TO THE
   DIGIT, re-measured here one change at a time:
   | spelling                                            | words | aligned |
   | as written below                                    |  205  |    0    |
   | first numerator inline like the second              |  205  |    1    |
   | tail guard as an `&&' chain, not nested ifs         |  205  |   10    |
   The first numerator stays THREE statements (`u = c[0x24] << 6;
   w = b + 0x2 - 0x20; u -= w;') while the second is inline; written inline
   too, the one row is the `addiu $v1, $v1, -0x20' coming out
   `addiu $v0, $v0, 32'. The tail guard's two tests are BIT TESTS ON THE ONE
   LOCAL `v', which is exactly fold_truthop's precondition, so nesting them
   is load-bearing where two tests on different symbols would be free.

   THE PROLOGUE SAYS THE ALLOCATION MOVED and nothing needed doing about it:
   the same frame (-0x38) and the same four saves as 8016CB80, but in the
   order $s0 $s1 $s3 $s2 against its $s0 $s2 $s1 $s3, so `b' and `c' hold
   each other's callee-saved register between the two bodies. No allocation
   device should be carried either way.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801704A0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *g;
    s32 u;
    s32 w;
    s32 v;
    u16 x;

    switch (p[0x9B])
    {
    case 0:
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x8000000;
        *(s16 *)(p + 0x9E) = 5;
        *(s32 *)(p + 0xA4) = 0;
        p[0x9B] += 1;
    case 1:
        *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA4);
        if (*(s16 *)(p + 0x9E) != 0)
        {
            u = c[0x24] << 6;
            w = *(s16 *)((u8 *)b + 0x2) - 0x20;
            u -= w;
            b->unk_0C = (u << 16) / *(s16 *)(p + 0x9E);
            w = *(s16 *)((u8 *)b + 0x6) - 0x20;
            b->unk_10 = (((c[0x25] << 6) - w) << 16) / *(s16 *)(p + 0x9E);
            *(s32 *)(p + 0xA4) = -func_800644B8(*(s16 *)(p + 0x9E) * 409) << 10;
        }
        *(s32 *)(p + 0x90) += *(s32 *)(p + 0xA4);
        if ((*(s16 *)(p + 0x9E) -= 1) < 0)
        {
            *(s32 *)(p + 0x90) = 0;
            *(u16 *)(p + 0x98) &= ~8;
            *(s32 *)(d + 0x1C) |= 0x8000000;
            p[0x9B] += 1;
        }
    case 2:
        if ((*(s32 *)(d + 0x1C) & 0x8000000) != 0)
        {
            *(u16 *)(p + 0x98) &= ~8;
            b->unk_14 = 0;
            b->unk_10 = 0;
            b->unk_0C = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            p[0x9B] += 1;
        }
        break;
    case 3:
        if (*(u8 **)(c + 0x2C) != D_b31f_80174A2C)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
            func_80047784(c, D_b31f_80174A2C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    }

    if ((*(s16 *)(p + 0x96) -= 1) > 0)
    {
        return;
    }
    b->unk_14 = 0;
    b->unk_10 = 0;
    b->unk_0C = 0;
    func_800A2B04(b, c[0x24], c[0x25]);
    func_800A4ACC(d);
    g = (u8 *)&D_80083460;
    if (*(s16 *)(g + 0x8) != 0)
    {
        *(u16 *)(g + 0x8) -= 1;
    }
    v = *(s32 *)(d + 0x1C);
    if ((v & 0x2000) != 0)
    {
        if ((*(u16 *)(d + 0x46) & 0x8000) != 0)
        {
            *(u16 *)(d + 0x46) &= 0x7FFF;
        }
    }
    else if ((v & 0x410) == 0)
    {
        if ((v & 0x20000) != 0)
        {
            *(s16 *)(d + 0x2A) = func_800A0818(c[0x24], c[0x25], D_80082E80[0x24], D_80082E80[0x25], &x);
        }
    }
    if ((s16)func_800AD9B4(c, d) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
        func_800A9A04(d);
    }
}

/* THE THIRTEEN-COPY CLASS of this unit: arm the +0x8C continuation and clear
   the +0x46 "needs re-facing" flag on the fourth argument. 8 words,
   0 differing, FIRST COMPILE, and ONE SPELLING SERVES ALL THIRTEEN --
   801707D4 801707F4 80170814 80170834 80170854 80170874 80170894 801708EC
   8017090C 8017092C 8017094C 801709A4 801709C4, each verified separately
   against its own listing at 8/8/0.

   The thirteen listings are byte-identical INCLUDING the installed handler
   symbol func_b31f_8016F78C, so dngtiny's name normalisation hid nothing
   here: I re-read all thirteen `%hi'/`%lo' pairs and every one names
   func_b31f_8016F78C.

   ARITY: the body writes through $a0 and $a3 and never reads $a1 or $a2, so
   the listing alone cannot settle it. The CALLER does:
   asm/nonmatchings/ovl_dng_b31f/func_b31f_8016F78C.s at 0x8016F8D4 calls
   func_b31f_8017092C with all four of $a0..$a3 set from $s2/$s3/$s1/$s0, the
   same (p, b, c, d) quadruple it hands func_800AA888 one instruction earlier.
   So the signature is four parameters with the middle two unused.

   The handler store is the unit's established idiom
   `*(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C' (func_b31f_801708B4,
   func_b31f_8017096C, func_b31f_801709E4, func_b31f_80170A1C all landed with
   it); the `(void **)' spelling at func_b31f_801703A4 emits the same two
   words. The `nop' between the `lhu' and the `andi' is the plain load-use
   hazard of a single read-modify-write, not a device.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801707D4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_801707F4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_80170814(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_80170834(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_80170854(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_80170874(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_80170894(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* 14 words, 0 differing. */
void func_b31f_801708B4(u8 *p)
{
    if (func_800ABDBC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    }
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_801708EC(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_8017090C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_8017092C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_8017094C(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* 14 words, 0 differing. */
void func_b31f_8017096C(u8 *p)
{
    if (func_800AC480(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    }
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_801709A4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* Member of this unit's thirteen-copy +0x8C/+0x46 class -- see
   func_b31f_801707D4 above for the whole class and its arity evidence.
   8 words, 0 differing, first compile. */
void func_b31f_801709C4(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    *(u16 *)(d + 0x46) &= 0x7FFF;
}

/* 14 words, 0 differing. */
void func_b31f_801709E4(u8 *p)
{
    if (func_800AB464(p) > 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    }
}

/* 14 words, 0 differing. */
void func_b31f_80170A1C(u8 *p)
{
    if (func_800AC7EC(p) != 0)
    {
        *(s32 *)(p + 0x8C) = (s32)func_b31f_8016F78C;
    }
}

/* The step func_b31f_80170AEC installs: when D_80082E80's +0x4 byte reads 2,
   re-dress that record from its own +0x2C byte table at the party's facing
   through func_800489F4 and then raise 0x8000 in the node's -0x2 and in
   D_800814A0 to reap the node. 38 words, 0 differing.

   The facing index is func_b31f_8016DCC8's above, the `>> 9 & 7' form on
   D_80083228 plus the party record's +0x2A.

   ONE FACT, worth 9 aligned differences: THE TWO POINTER LOCALS MUST BE
   ASSIGNED D_800814A8 FIRST, THEN D_80082E80.
   | spelling                                               | words | aligned |
   | `d = D_800814A8;' then `g = D_80082E80;', as below     |   38  |    0    |
   | `g = D_80082E80;' then `d = D_800814A8;'               |   38  |    9    |
   Both are 38 words; the whole residue is the two address insns in each
   other's slots and the two `lh's that follow them. D_800814A8 is a POINTER
   variable (one `lui' + one `lw') and D_80082E80 is an ARRAY (one `lui' +
   one `addiu'), so the two are different shapes, cse cannot merge them, and
   the order they are born in is the order they are emitted in.

   func_800489F4's landed definition (csrc/unk_1AF38.c:714) is K&R with
   THREE parameters and this call site sets four, so it is declared here
   through the project's unit-local alias, `func_800489F4_4', which leaves
   that definition alone. The arity is from this listing's `$a0..$a3' and
   agrees with csrc/ovl_town_800BF3F0.c:4443's four-parameter declaration.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80170A54(u8 *p)
{
    u8 *g;
    u8 *d;

    d = D_800814A8;
    g = D_80082E80;
    if (*(s8 *)(g + 0x4) == 2)
    {
        func_800489F4_4(g, (*(u8 **)(g + 0x2C))[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7],
                        4, 1);
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The 0x212 spawn for the mote seeded from the PARTY record: allocate the
   node, arm the payload's +0x16/+0x18 pair at 0x1E, install
   func_b31f_80170A54 as the node's +0x10 step, hand it to
   func_8004491C/D_80045340, clear the slot's +0x6, copy D_80083780's first
   three words into the node's mover, then 0x1000 as both scale halves,
   zeroed colour bytes, 0x80 raised in the flags and the record registered
   with func_8003DB94 against D_800DE870. 48 words, 0 differing.

   The skeleton is func_b31f_801722F0 above; the only delta is the mover
   source -- the fixed symbol D_80083780 rather than the parked actor's
   mover -- and that delta is where the fact is.

   THE MOVER SOURCE MUST BE READ AS A STRUCT, NOT AS CASTS OFF THE ARRAY:
   | spelling                                                | words | aligned |
   | `src = (UnkVec *)D_80083780;' then `src->unk_00' ...    |   48  |    0    |
   | `((UnkVec *)D_80083780)->unk_00' inline, no local       |   48  |    0    |
   | `*(s32 *)(D_80083780 + 0x0)' ...                        |   48  |   11    |
   | the same with `m = n->unk_08' hoisted above `r->unk_06' |   49  |   32    |
   | `n->unk_08->unk_00 = ...' with no `m' at all            |   50  |   31    |
   THIS IS MEM_IN_STRUCT_P AS A DEPENDENCE, NOT AN ALLOCATION. The target
   emits the three copies strictly load, store, load, store, load, store with
   no reordering. A COMPONENT_REF sets MEM_IN_STRUCT_P on the load, which
   makes gcc 2.7.2 treat it as possibly conflicting with the store through
   `m', so sched1 cannot hoist the loads; cast through `s32 *' off the array
   it can, and all three loads come out ahead of all three stores -- 11 rows,
   and $v1/$a0/$a1 rotate. Whether the struct pointer goes through a LOCAL is
   free, so the target does not say; `src' is kept for consistency with the
   three sibling spawners in this file.

   D_80083780's offset-0 word uses `%lo' in the MEM and the other two a
   `%lo' base register, which is gcc 2.7.2 declining to put `%lo(sym + K)' in
   a MEM -- the same behaviour priced in func_b31f_8016DC8C above.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80170AEC(void)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x16) = 0x1E;
        *(s16 *)(q + 0x18) = 0x1E;
        n->unk_10 = (u32)func_b31f_80170A54;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_06 = 0;
        src = (UnkVec *)D_80083780;
        m = n->unk_08;
        m->unk_00 = src->unk_00;
        m->unk_04 = src->unk_04;
        m->unk_08 = src->unk_08;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        r->unk_0C[2] = 0;
        r->unk_0C[1] = 0;
        r->unk_0C[0] = 0;
        r->unk_14 |= 0x80;
        func_8003DB94(r, D_800DE870, 0);
    }
}

/* Test bit 4 of 0x80013714. 6 words, 0 differing.
   THE MASKED VALUE GOES THROUGH A LOCAL, and that is load-bearing:
   `return (*(u16 *)0x80013714 & 0x10) != 0;' written directly is 6 words /
   2 aligned differences, because `do_store_flag' recognises a comparison of a
   single-bit mask against zero and emits `srl $v0, $v0, 0x4' / `andi $v0, 1'
   where the target has `andi $v0, 0x10' / `sltu $v0, $zero, $v0'. Assigning
   the AND to a local first makes the compared operand a VAR_DECL, which that
   optimisation does not fire on.
   The address is the CONSTANT, following this unit's measured convention for
   0x80013714 (see func_b31f_8016D204's comment); unindexed, the constant and
   the declared symbol are byte-identical, so this is not measurable here. */
s32 func_b31f_80170BAC(void)
{
    s32 v;

    v = *(u16 *)0x80013714 & 0x10;
    return v != 0;
}

/* 24 words, 0 differing, first compile. Six arguments, so slots 5 and 6 go on
   the stack at 0x10 and 0x14 -- which is where the frame's extra 8 bytes go.
   The two coordinates are `| 0x20', not `+ 0x20': gcc emits `ori' for the sum
   because the `sll 6' has cleared the low bits, so either spelling would do,
   but `ori' is what the listing shows. */
void func_b31f_80170BC4(void)
{
    func_800C78A0((u8 *)&D_80083478, (D_80082E80[0x24] << 6) | 0x20, (D_80082E80[0x25] << 6) | 0x20,
                  *(s16 *)(D_800E3D7C + 0x88), 1, 0x400);
}

/* Set bit 6 of D_800E296C. 6 words, 0 differing, first compile. */
void func_b31f_80170C24(void)
{
    D_800E296C |= 0x40;
}

/* Tear down the actor the D_b31f_80174CE0 slot points at: ask
   func_800A32A4 to release it, set its +0x1E bit 15, clear the slot and set
   bit 15 of D_800814A0. 25 words, 0 differing, first compile.
   The +0x1E halfword is written as `q - 0x2' off the +0x20 pointer, which is
   what gives `sh $v0, -0x2($s0)'. func_b31f_80170CE0 below is the same body
   on D_b31f_80174CDC. */
void func_b31f_80170C3C(void)
{
    u8 *q;

    if (D_b31f_80174CE0 != NULL)
    {
        q = D_b31f_80174CE0 + 0x20;
        func_800A32A4(q);
        *(u16 *)(q - 0x2) |= 0x8000;
        D_b31f_80174CE0 = NULL;
        D_800814A0 |= 0x8000;
    }
}

/* Reset the actor at D_b31f_80174CE0 + 0x20: clear its +0x9B state byte and
   its +0x96 countdown, with the `sh' in the `jr's delay slot. 7 words,
   0 differing, first compile. Too short for a dngtwin row -- read straight
   off the listing, which took a minute. 4 copies in this unit (dngfam.py).

   Both spellings that could matter were measured and both are load-bearing:
   the `+ 0x20' goes through a POINTER LOCAL (indexed off the symbol as
   `D_b31f_80174CE0[0x20 + 0x9B]' it is 7 words / 4 aligned differences, the
   `addiu' folded into the two displacements), and the stores must be 0x9B
   then 0x96 (swapped, 7 words / 4 aligned differences -- only the second
   store reaches the delay slot).

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   THIS COPY'S OWN CONSTANT: 0x9b -> 0x9a.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b31f_80170CA0(void)
{
    u8 *t;

    t = D_b31f_80174CE0 + 0x20;
    t[0x9a] = 0;
    *(s16 *)(t + 0x96) = 0;
}

/* Bump the +0x9A counter of the D_b31f_80174CE0 record's +0x20 actor and
   clear its +0x96 countdown. 9 words, 0 differing, first compile.
   The `+ 0x20' goes through a POINTER LOCAL, as in the landed
   func_b31f_80170CA0 below. Measured and FREE, so it is not why this lands:
   the two stores in the other order (0x96 before 0x9A) is also 9 words /
   0 aligned differences -- sched places the independent `sh' between the
   `lbu' and the `sb' either way. */
void func_b31f_80170CBC(void)
{
    u8 *t;

    t = D_b31f_80174CE0 + 0x20;
    t[0x9A] += 1;
    *(s16 *)(t + 0x96) = 0;
}

/* The same teardown as func_b31f_80170C3C above, on the D_b31f_80174CDC slot;
   the two listings differ only in that symbol. 25 words, 0 differing. */
void func_b31f_80170CE0(void)
{
    u8 *q;

    if (D_b31f_80174CDC != NULL)
    {
        q = D_b31f_80174CDC + 0x20;
        func_800A32A4(q);
        *(u16 *)(q - 0x2) |= 0x8000;
        D_b31f_80174CDC = NULL;
        D_800814A0 |= 0x8000;
    }
}

/* Reset the actor at D_b31f_80174CDC + 0x20: clear its +0x9B state byte and
   its +0x96 countdown, with the `sh' in the `jr's delay slot. 7 words,
   0 differing, first compile. Too short for a dngtwin row -- read straight
   off the listing, which took a minute. 4 copies in this unit (dngfam.py).

   Both spellings that could matter were measured and both are load-bearing:
   the `+ 0x20' goes through a POINTER LOCAL (indexed off the symbol as
   `D_b31f_80174CDC[0x20 + 0x9B]' it is 7 words / 4 aligned differences, the
   `addiu' folded into the two displacements), and the stores must be 0x9B
   then 0x96 (swapped, 7 words / 4 aligned differences -- only the second
   store reaches the delay slot).

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80170D44(void)
{
    u8 *t;

    t = D_b31f_80174CDC + 0x20;
    t[0x9B] = 0;
    *(s16 *)(t + 0x96) = 0;
}

/* 27 words, 0 differing. */
/* The 0x312 spark's own step function: hand the renderable to func_800478B8,
   and when its +0x14 reports 0x6000 mark the owning actor retired and set the
   same bit in D_800814A0. No xsibs twin at ratio 0.40; written from the
   listing. D_800814A0 is the PLAIN scalar here, not ovl_main_8008A288's
   `D_800814A0_a[0]` array alias -- the `lui`/`lw %lo` pair is what the
   non-array spelling emits. 27 words, 0 differing, first compile. */
void func_b31f_80170D60(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    func_800478B8(c);
    if ((*(u16 *)(c + 0x14) & 0x6000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The 0x212 spawn for the mote offset from the CALLER'S mover: allocate the
   node, install func_b31f_80170D60 as its +0x10 step, hand it to
   func_8004491C/D_80045340, put 0x20 in the slot's +0x10 and 6 in its +0x6
   and raise 0xC in its flags, copy the caller's mover with +0x0 pushed
   0x180000 out and +0x8 pulled 0x100000 back, then 0x1400 as both scale
   halves, 0x80/0x80/0x80 over +0xC..+0xE, and register the record with
   func_8003DB94 against D_800DE870. 53 words, 0 differing, FIRST COMPILE.

   The skeleton is func_b31f_801722F0 above. The mover copy is written as
   struct field assignments on both sides, which is what func_b31f_80170AEC's
   comment above measured at 11 aligned differences to get wrong -- the same
   MEM_IN_STRUCT_P dependence, and the reason the three copies are not
   reordered here either. That fact was priced on 80170AEC, not re-measured
   here.

   MEASURED AND FREE, so NOT the reason this lands: `r->unk_06 = 6' written
   after the `r->unk_14 |= 0xC' raise instead of before it -- 53 words /
   0 aligned differences. (func_s46_80024D34 records 2 words and 48 rows for
   moving a store out from BETWEEN TWO flag raises; with only one raise here
   there is no dead-store elimination to defeat, so that fact does not
   apply.)

   ARITY FROM THE CALLER: func_b31f_80170EA0 at 0x80170F5C sets $a0, $a1 and
   $a2 and nothing else, so three parameters. The first is unused in the
   body.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80170DCC(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b31f_80170D60;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_10 = 0x20;
        r->unk_06 = 6;
        r->unk_14 |= 0xC;
        m = n->unk_08;
        m->unk_00 = b->unk_00 + 0x180000;
        m->unk_04 = b->unk_04;
        m->unk_08 = b->unk_08 - 0x100000;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1400;
        r->unk_1C = 0x1400;
        r->unk_0C[2] = 0x80;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        func_8003DB94(r, D_800DE870, 0);
    }
}

/* The driver for the actor this bank parks at D_b31f_80174CDC: a three-state
   machine on the payload's +0x9A.  State 0 arms the state and clears the
   +0x96 counter and FALLS THROUGH into state 1, which counts +0x96 up and,
   after 0x24 frames, re-arms +0x96 and +0x9E at 0x14, advances the state,
   plays func_800419EC(6, 0xC), spawns the mote through this unit's
   func_b31f_80170DCC, cues 0x601, drops the mover's +0xC to -0x200000 and
   re-dresses the slot off this bank's D_b31f_80174B30 table.  State 2
   integrates +0xC into the mover, halves it, counts +0x96 back down with the
   grey triple ramped from it against +0x9E, and calls func_b31f_80170CE0
   when it runs out.  Every path ends in func_800478B8 on the slot.
   111 words, 0 differing.

   THREE MEASURED FACTS:
   | spelling                                               | words | aligned |
   | as written below                                       |  111  |    0    |
   | the `t' alias dropped, `q' at the +0x2A index          |  108  |    9    |
   | case 0 with `break' instead of falling through         |  109  |   10    |
   | the grey triple written +0xE first                     |  111  |    4    |
   1. THERE IS AN ALIAS LOCAL AND IT IS WORTH THREE WORDS.  The target copies
      the +0x20 payload pointer into a SECOND callee-saved register
      (`addu $s3, $s0, $zero', in the dispatch `beq's delay slot) and uses it
      at exactly ONE site -- the `lh $v1, 0x2A($s3)' inside the re-dress
      index.  Naming `q' there instead loses the copy, the save/restore pair
      and one more word.  This is the brief's alias-local lever at its
      smallest: one site out of eleven.
   2. STATE 0 FALLS THROUGH INTO STATE 1.  With a `break' the body is two
      words short and ten rows out -- jump.c folds state 0's tail into the
      common exit instead of letting it run on into state 1's counter test.
   3. The grey triple is a chain with the inner lvalue FIRST
      (`r[0xC] = r[0xD] = r[0xE] = v'), giving the target's descending +0xE,
      +0xD, +0xC store order -- the same sign func_b31f_80172B00 needs in
      this batch and the OPPOSITE of func_b31f_80172874's.  The sign is per
      body; read the `sb' order.

   TWO READINGS THE LISTING FORCES: the +0x96 counter is INCREMENTED FIRST
   and the gate tests the PRE-INCREMENT value through a local (the
   `sh $v1, 0x96' sits in the `bnez's delay slot, so it runs on both paths
   and state 1's arm then overwrites it with 0x14); and the re-dress table is
   a POINTER LOCAL because it is used twice, which is func_b31f_8016C698's
   idiom in this file.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80170EA0(void)
{
    u8 *q;
    u8 *t;
    UnkVec *m;
    UnkSlot *r;
    u8 *tbl;
    s32 k;

    q = D_b31f_80174CDC + 0x20;
    m = *(UnkVec **)(D_b31f_80174CDC + 0x8);
    r = (UnkSlot *)*(u32 *)(D_b31f_80174CDC + 0xC);
    t = q;
    switch (q[0x9A])
    {
    case 0:
        q[0x9A] = 1;
        *(s16 *)(q + 0x96) = 0;
        /* fall through */
    case 1:
        k = *(u16 *)(q + 0x96);
        *(s16 *)(q + 0x96) = k + 1;
        if ((s16)k >= 0x24)
        {
            *(s16 *)(q + 0x96) = 0x14;
            *(s16 *)(q + 0x9E) = 0x14;
            q[0x9A] += 1;
            func_800419EC(6, 0xC);
            func_b31f_80170DCC(q, m, (u8 *)r);
            func_800A56E0(0x601);
            m->unk_0C = -0x200000;
            r->unk_10 = 0x20;
            tbl = D_b31f_80174B30;
            *(u8 **)((u8 *)r + 0x2C) = tbl;
            r->unk_14 |= 0xC;
            func_80047784((u8 *)r, tbl[((D_80083228 + *(s16 *)(t + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 2:
        m->unk_00 += m->unk_0C;
        m->unk_0C = m->unk_0C / 2;
        *(s16 *)(q + 0x96) = *(u16 *)(q + 0x96) - 1;
        ((u8 *)r)[0xC] = ((u8 *)r)[0xD] = ((u8 *)r)[0xE] = *(s16 *)(q + 0x96) * 128 / *(s16 *)(q + 0x9E);
        if (*(s16 *)(q + 0x96) <= 0)
        {
            func_b31f_80170CE0();
        }
        break;
    }
    func_800478B8((u8 *)r);
}

/* func_b31f_8016DE1C's teardown on D_b31f_80174CD8, with
   func_b31f_80173ED0 as the reaper. 44 words, 0 differing.

   READ 8016DE1C'S COMMENT FIRST; this copy differs from it in ONE SPELLING
   and that is the whole point of having both.

   THIS BODY ADDRESSES A CONSTANT BASE AND NEEDS IT:
   | spelling                                            | words | aligned |
   | `g = (u8 *)0x80010000' at the top, as written below |   44  |    0    |
   | the declared `D_80013714'                           |   44  |    2    |
   The two aligned differences are the `lui %hi(D_80013714)' and the
   `lui %hi(D_800E296C)' trading positions. 8016DE1C's target emits
   D_800E296C's first and this one emits the 0x8001 base's first, from the
   same statement order -- so the base's own assignment is the statement
   whose position differs between the two copies, which is exactly what
   func_b31f_8016DDB8 priced at 2 rows on a third copy of this head.

   THE DISPLACEMENT WAS CHECKED BY EYE AND NOT ONLY BY THE MASK. The access
   emits `94A33714', byte-identical to the target: `ovlverify' cannot see a
   displacement off a constant base (it masks the field a `%lo' would
   occupy), so for this body the raw word is the authority. There is only one
   such access here, so there is no store ORDER to get wrong -- which is the
   trap that cost func_b31f_8016DC8C two wrong bytes at `0 differing'.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8017105C(void)
{
    u8 *q;
    u8 *g;
    u8 *e;
    s32 i;

    g = (u8 *)0x80010000;
    q = D_b31f_80174CD8 + 0x20;
    *(u16 *)(q + 0x46) &= 0x7FFF;
    D_800E296C &= ~0x8000000;
    *(u16 *)(g + 0x3714) &= ~9;
    func_8009FAC4();
    func_b31f_80173ED0();
    for (i = 0; i < 2; i++)
    {
        e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC);
        if (e != NULL)
        {
            func_80099FDC((UnkNode *)(e - 0x20));
        }
    }
}

/* Reset the actor at D_b31f_80174CD8 + 0x20: clear its +0x9B state byte and
   its +0x96 countdown, with the `sh' in the `jr's delay slot. 7 words,
   0 differing, first compile. Too short for a dngtwin row -- read straight
   off the listing, which took a minute. 4 copies in this unit (dngfam.py).

   Both spellings that could matter were measured and both are load-bearing:
   the `+ 0x20' goes through a POINTER LOCAL (indexed off the symbol as
   `D_b31f_80174CD8[0x20 + 0x9B]' it is 7 words / 4 aligned differences, the
   `addiu' folded into the two displacements), and the stores must be 0x9B
   then 0x96 (swapped, 7 words / 4 aligned differences -- only the second
   store reaches the delay slot).

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_8017110C(void)
{
    u8 *t;

    t = D_b31f_80174CD8 + 0x20;
    t[0x9B] = 0;
    *(s16 *)(t + 0x96) = 0;
}

void func_b31f_80171128(void)
{
}

/* 14 words, 0 differing, first compile. */
void func_b31f_80171130(s32 i)
{
    D_b31f_80174AB8 = 0;
    D_b31f_80174AB4 = D_b31f_80174BEC[i];
    *(u16 *)(D_b31f_80174CD8 + 0xD2) = 1;
}

/* func_b31f_8016E138's nudge on the OTHER parked actor: the same body with
   D_b31f_80174CD8 for D_b31f_80174704 and this bank's 0x18-byte
   D_b31f_8016A87C record for the 0xC-byte D_b31f_8016A858 one.
   87 words, 0 differing.

   The record copy is 0x18 bytes here, not 0xC -- the listing has SIX
   `lwl'/`lwr' pairs and six `swl'/`swr' pairs covering $sp+0x10..0x27 --
   so it needs its own 0x18-byte name type rather than UnkDngB31fName12.
   Every other fact is func_b31f_8016E138's, priced there: the indexed
   address hoisted into its own `e' statement (1 aligned difference inline,
   because the target's `addu $a0, $s1, $a0' is base-then-index), and the
   0x300/0x3000 pick inline in both calls.

   `const u8 D_b31f_8016A87C[]' is defined in this file BELOW this function,
   so this body needs the `extern' declaration and the definition MUST NOT
   MOVE -- cc1psx emits rodata in function order.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80171168(s32 i)
{
    UnkDngB31fName24 t;
    u8 *q;
    u8 *r;
    u8 *g;
    u8 *e;
    UnkVec *m;

    t = *(UnkDngB31fName24 *)D_b31f_8016A87C;
    q = D_b31f_80174CD8 + 0x20;
    r = *(u8 **)(D_b31f_80174CD8 + 0xC);
    m = *(UnkVec **)(D_b31f_80174CD8 + 0x8);
    *(u16 *)(r + 0x14) &= 0xFF7F;
    func_8009A3D0(r[0x24], r[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
    g = D_80082E80;
    e = &t.bb[i * 2];
    r[0x24] = g[0x24] + e[0];
    r[0x25] = g[0x25] + e[1];
    func_800A2B04(m, r[0x24], r[0x25]);
    func_8009A21C(r[0x24], r[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
}

/* func_b31f_801712C4: 82 words / 0 differing.  Was a PARK at 16 aligned rows
   (agents h173, h308); landed by h339 (batch 37).

   THE LANDING IS A FOUR-SITE CONJUNCTION AND THE MECHANISM IS
   `fixed_scalar_and_varying_struct' ALIAS ESCAPE.  All four of the +0xB2/+0xB0
   pair, the 0x3714 read-modify-write, the three zero stores and the 0x371C
   publish must be ARRAY REFS through a cast pointer, not plain
   `*(T *)(p + K)' casts.  Priced one at a time FROM THIS BODY AT 0, flipping
   one member back:
       the +0xB2/+0xB0 pair as `*(s16 *)(q + 0xB2)'            16 rows
       the three zero stores as `*(s16 *)(g + 0x371x)'         19 rows
       the 0x371C publish as `*(s32 *)(g + 0x371C)'            36 rows
       the 0x3714 RMW as `*(u16 *)(g + 0x3714)'                26 rows
   And on the way up from the parked body: the +0xB2 pair alone is 35 -- WORSE
   than the park's 16 -- so a one-at-a-time sweep discards the one member that
   matters at step one.  The park's 30-order sweep held all four constant.

   WHY, from the compiler source.  `true_dependence', `anti_dependence' and
   `output_dependence' (sched.c:854-911, cdk-gcc-b18) each drop a conflict when
   one MEM has MEM_IN_STRUCT_P set with a VARYING address and the other has it
   clear with a FIXED one.  `rtx_varies_p' treats a LO_SUM's operand 0 as
   constant (rtlanal.c:104), so `D_800E296C's load and store are FIXED
   non-struct scalars, while the +0xB2/+0xB0 stores go through a pointer loaded
   from D_b31f_80174CD8 and so VARY.  Making that pair array refs therefore
   excuses the `D_800E296C' group against them -- the park's whole residue --
   and the witness is direct: with only that one change, F's source position
   becomes NOT MEASURABLE, 35 rows in all eight slots.  The g-block has to be
   flagged too, and the reason is the OPPOSITE of a varying base: at sched1 it
   is FIXED.  `true_dependence' reassigns both MEMs from `canon_rtx' before it
   calls `rtx_addr_varies_p', and `canon_rtx' substitutes `reg_known_value[]'
   for a REG only when REGNO >= FIRST_PSEUDO_REGISTER (sched.c:374-381), that
   table being filled from REG_EQUAL notes by `init_alias_analysis'.  So
   `(plus (pseudo carrying REG_EQUAL (const_int -2147418112)) K)' folds to a
   bare CONST_INT and the g-block is a FIXED address at sched1 -- while at
   sched2 the same base is a HARD register, canon_rtx skips it, and the
   identical MEM VARIES.  Left as plain casts the g-block is therefore the
   `fixed non-struct scalar' the +0xB2 pair gets excused against, and the whole
   0x3714/0x371A/0x371C block floats to the top of the function; flagged, it is
   fixed AND in_struct, which is neither side of the escape, so the conflict
   stands -- read off the dump, the 0x3714 load keeps LOG_LINKS on all three of
   the +0xB2/+0xB0 stores and the record copy.  THE PASS IS SCHED1: with the
   four sites flagged the F group is already in its target position in the
   sched1 output, and in the parked body it is already displaced there, so
   sched2 only shuffles inside what sched1 chose.  The excusing side must not
   be QImode (sched.c:856), so no `sb' site can ever carry this lever.

   RE-PRICED FROM THIS BODY AT 0:
     `i' must be `s32' here: `s16' is 83 words / 24 rows (the park's fact 4,
       HELD).  func_b31f_8016DF94's otherwise identical walk wants `s16'.
     the RMW as `(x & ~0x10) | 9' instead of `(x | 9) & ~0x10': 3 rows, HELD.
     `q = D_b31f_80174CD8; q += 0x20' (the pointer SET TWICE): 7 rows, so the
       park's rejection HELD in direction; it priced the same change at 22.
   RETRACTED -- the park's "F's position swept across all nine slots:
     16, 16, 16, 16, 28, 28, 23, 23, 23 ... 16 is the floor".  First, the
     re-measured sweep is TEN slots and reads 16, 16, 16, 16, 16, 28, 28, 23,
     23, 23: F before the 0x3714 RMW is also 16 and F AFTER THE COPY is 28,
     not 23.  Second, and the point: from THIS body the same sweep is
     0, 0, 0, 0, 0, 0, 0, 0, 16, 28 -- F's position is FREE anywhere up to the
     zero stores, so the park's whole order table was pricing one live fault
     and not a shape.  The body below is therefore the PLAIN SOURCE READING,
     which the park priced at 28.
   RE-PRICED AND NOW FREE (so NOT A WITNESS about the original): the three
     zero stores written ASCENDING -- 0 rows.  The descending requirement
     inherited from func_b31f_8016DC8C does not reach this body.

   The constant base is a bare `lui' and 0x80013720 a separate lui/ori pair,
   both raw-identical; every displacement -- 0xB2, 0xB0, 0x3720, 0x3714,
   0x371A, 0x3718, 0x3716, 0x371C -- was read with `ovlverify --raw'.
   Owns no jump table (jtcheck: 0 tables).  One-member family. */
void func_b31f_801712C4(void)
{
    u8 *g;
    u8 *q;
    u8 *e;
    s32 i;

    g = (u8 *)0x80010000;
    D_b31f_80174AB4 = (s32)D_b31f_80174B38;
    q = D_b31f_80174CD8 + 0x20;
    D_b31f_80174AB8 = 0;
    ((s16 *)q)[0x59] = 1;
    ((s16 *)q)[0x58] = 1;
    *(UnkDngB31fName4 *)0x80013720 = *(UnkDngB31fName4 *)D_b31f_80174C58;
    D_800E296C |= 0x8000000;
    ((u16 *)g)[0x1B8A] = (((u16 *)g)[0x1B8A] | 9) & ~0x10;
    ((s16 *)g)[0x1B8D] = 0;
    ((s16 *)g)[0x1B8C] = 0;
    ((s16 *)g)[0x1B8B] = 0;
    ((s32 *)g)[0xDC7] = (s32)D_b31f_80174C58;
    for (i = 0; i < 2; i++)
    {
        if (*(u8 **)(D_800E3D7C + i * 4 + 0xAC) != NULL)
        {
            func_b31f_8016F140(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            func_8009A028(*(u8 **)(D_800E3D7C + i * 4 + 0xAC));
            e = *(u8 **)(D_800E3D7C + i * 4 + 0xAC) - 0x20;
            *(s32 *)(e + 0x10) |= 0x80000000;
        }
    }
}

/* 25 words, 0 differing. D_800DCE60 IS READ THROUGH A `u16' ARRAY ALIAS:
   as the declared `extern u8 D_800DCE60[]' with `*(u16 *)D_800DCE60' and
   `*(u16 *)&D_800DCE60[2]' it is 25 words / 2 aligned differences, the +0
   `lhu' scheduled three slots early. The halfword array makes the index a
   scaled subscript rather than a byte-offset cast, which is a different tree
   and a different LUID order, and sched then issues the `addiu' base for the
   +2 element before the +0 load, as the target does. Both spellings emit the
   same `lui %hi' plus one `addiu' base, so this is a scheduling fact, not an
   addressing one. */
void func_b31f_8017140C(void)
{
    D_b31f_80174CF0[2] = 0;
    D_b31f_80174CF0[0] = D_800DCE60h[0];
    D_b31f_80174CF0[1] = D_800DCE60h[1];
    D_800832B4 = 0;
    func_8004D7A8(1);
    func_8004D294(NULL, (u8 *)D_b31f_80174CF0, 0xA);
}

/* Is the +0xD2 halfword of the D_b31f_80174CD8 record zero? 6 words,
   0 differing, first compile. The sibling func_b31f_8016E120 above reads the
   same field of a different record as a BYTE -- `lbu' there, `lhu' here. */
s32 func_b31f_80171470(void)
{
    return *(u16 *)(D_b31f_80174CD8 + 0xD2) == 0;
}

/* 10 words, 0 differing, first compile. */
void func_b31f_80171488(void)
{
    func_800A56E0(0xB4);
    D_800DCF4D = -1;
}

/* The +0x10 step func_b31f_80171594 installs: hand the slot to
   func_800478B8, and if the actor parked at D_b31f_80174CDC is still there,
   compute its facing octant, re-dress the slot from its own +0x2C byte table
   when the facing has changed from the +0x94 the caller remembers, and raise
   or clear bit 0 of the slot's +0x14 according to D_8006CCF8 at that octant.
   57 words, 0 differing.

   ONE FACT, worth a word and 35 aligned differences: THE OCTANT LOCAL MUST
   BE DECLARED `s16'.
   | spelling                                               | words | aligned |
   | `s16 k', as written below                              |   57  |    0    |
   | `s32 k'                                                |   56  |   35    |
   The missing word is the `addu $s0, $s2, $zero' AFTER the `andi $s2, 7',
   and with it every later register sits one position early. A narrow local
   used as an `int' -- in the `!=' against an `lh', and as the index of two
   byte tables -- needs an integral promotion at each of those three sites,
   and combine collapses the promotion to a plain COPY because `nonzero_bits'
   of the `andi' result is 7. The HImode pseudo survives alongside it because
   the `*(s16 *)(p + 0x94) = k' store uses it unpromoted, so the two overlap
   and local-alloc cannot coalesce them. This is the brief's "a narrow
   declaration is how a conversion SURVIVES" with the conversion being an
   ordinary promotion rather than a load: the value is PRODUCED narrow (by
   the `andi') and CONSUMED wide, so the narrow declaration is right.

   READ THE RESIDUE BEFORE REACHING FOR A DEVICE. An extra or missing `move'
   with every later register displaced is a WRONG PSEUDO COUNT, and the fix
   here costs no statement and invents nothing -- it is three characters in a
   declaration.

   D_b31f_80174CDC IS READ TWICE on purpose: once before func_800478B8 for
   the payload pointer and once after it for the NULL test, because the call
   may clear it.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801714B0(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    u8 *q;
    s16 k;

    q = D_b31f_80174CDC + 0x20;
    func_800478B8(c);
    if (D_b31f_80174CDC != NULL)
    {
        k = ((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7;
        if (*(s16 *)(p + 0x94) != k)
        {
            func_80047738(c, (*(u8 **)(c + 0x2C))[k], *(s8 *)(c + 0x4));
            *(s16 *)(p + 0x94) = k;
        }
        if (D_8006CCF8[k] != 0)
        {
            *(u16 *)(c + 0x14) |= 1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= ~1;
        }
    }
}

/* The bank's SECOND 0x112 actor spawner, parked in D_b31f_80174CDC: a 0x112
   node off D_80083498 with func_b31f_801714B0 as its +0x10 driver, 0x15 in
   the payload's +0x13 state, the mover's +0xA set from the third parameter
   less 0x18, the slot dressed from this bank's D_b31f_80174C5C table with
   the first two parameters as its +0x24/+0x25 cell and -4 in its +0x6, then
   handed to func_800A9C18, armed at 0x200 facing, re-dressed through
   func_80047784, given 0x1800 scale halves, its mover pulled 0x10 back on
   both axes, reported through func_8009A3D0 and func_8009A028, published in
   D_b31f_80174CDC and finally marked with 0x80000000 in the node's +0x10.
   92 words, 0 differing.

   THE WIDTHS OF THE FIRST TWO PARAMETERS ARE THE WHOLE FIGHT, and this is
   the second body in this batch where that is true (see
   func_b31f_80171F30 above):
   | signature                                              | words | aligned |
   | `(s16 a, s16 b, s32 c)', as below                      |   92  |    0    |
   | `(s32 a, s32 b, s32 c)'                                |   92  |    5    |
   | `(u8 a, u8 b, s32 c)'                                  |   92  |    5    |
   | `(s32 a, s32 b, s16 c)'                                |   92  |    5    |
   | `(u8 a, u8 b, s16 c)'                                  |   92  |    5    |
   | `(u8 a, s32 b, s32 c)'                                 |   92  |    5    |
   The residue is NOT at the two `sb' stores -- those are byte-identical in
   every spelling -- it is the ORDER OF THE PROLOGUE'S PARAMETER COPIES: the
   target copies $a2 FIRST ($s0), then $a0 ($s4), then $a1 ($s5), and only
   `s16 a, s16 b' gives that.  sched1 is bottom-up and ties on dependence
   path length, so narrowing a and b shortens their chains, their copies get
   picked first and are therefore PLACED LAST.  `u8' is not the same as
   `s16' here even though both stores are `sb': the figure is 5 either way,
   so the fact is "narrow AND signed AND exactly these two", not "narrow".

   The arity is from the listing alone (nothing in this unit calls it; the
   three incoming registers are all copied to callee-saved registers).

   The dress index is the unit's idiom,
   `((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7', and cse folds it
   to `+ 0x300' because the +0x2A store of 0x200 is three statements above
   it -- that constant in the listing is NOT a source constant.  The table
   is RE-READ out of r+0x2C rather than kept in a local, because the
   func_800A9C18 call between the store and the index invalidates cse's
   entry; func_b31f_8016C698 in this file keeps a local for the same pair of
   uses and has no call between them.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80171594(s16 a, s16 b, s32 c)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *q;

    n = func_8003FD64(0x112, D_80083498);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        q[0x13] = 0x15;
        n->unk_10 = (u32)func_b31f_801714B0;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = c - 0x18;
        r = (UnkSlot *)n->unk_0C;
        *(u8 **)((u8 *)r + 0x2C) = D_b31f_80174C5C;
        *((u8 *)r + 0x24) = a;
        *((u8 *)r + 0x25) = b;
        r->unk_06 = -4;
        func_800A9C18(n, m, r, 0);
        *(s16 *)(q + 0x2A) = 0x200;
        func_80047784((u8 *)r, (*(u8 **)((u8 *)r + 0x2C))[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
        r->unk_1E = 0x1800;
        r->unk_1C = 0x1800;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) - 0x10;
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) - 0x10;
        func_8009A3D0(((u8 *)r)[0x24], ((u8 *)r)[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_8009A028(q);
        D_b31f_80174CDC = (u8 *)n;
        n->unk_10 |= 0x80000000;
    }
}

/* func_800D5AC0 (csrc/ovl_dungeon_800D50FC.c), byte for byte: one
   semi-transparent 1x1 tile and one DR_MODE per node of the tag chain,
   projected through the 0x1F800000 scratchpad, whose layout here is the
   twin's exactly (+0x1C cursor, +0x24 OT base, +0xD0/+0xD4 out-parameters,
   +0x100 index). The three dead lbu's at +0x4/+0x5/+0x6 are the
   setRGB0(t, t->r0, t->g0, t->b0) echo of the colour word just copied in;
   the twin's own comment carries the measurements for that and for its three
   load-bearing orderings, which were not re-measured here because the first
   compile of the twin's body landed. 120 words, 0 differing. */
s32 func_b31f_80171704(u8 *p, UnkVec *v)
{
    UnkDng708A4SP *sp = (UnkDng708A4SP *)0x1F800000;
    Unk80083160 *g = &D_80083160;
    UnkNode *n;
    TILE_1 *t;
    DR_MODE *dm;

    sp->unk_1C = *(u8 **)(D_80083160.unk_00 + 0x8D0);
    sp->unk_24 = D_80083160.unk_00 + 0xB0;
    while (1)
    {
        sp->unk_04 = *(u16 *)((u8 *)v + 0x2);
        sp->unk_06 = *(u16 *)((u8 *)v + 0x6);
        sp->unk_08 = *(u16 *)((u8 *)v + 0xA);
        t = (TILE_1 *)sp->unk_1C;
        sp->unk_1C = (u8 *)(t + 1);
        sp->unk_100 = RotTransPers((SVECTOR *)&sp->unk_04, (long *)&t->x0, (long *)&sp->unk_D0, (long *)&sp->unk_D4);
        if ((u32)sp->unk_100 < 0x1E0)
        {
            *(u32 *)&t->r0 = *(u32 *)(p + 0x8);
            setTile1(t);
            setSemiTrans(t, 1);
            setRGB0(t, t->r0, t->g0, t->b0);
            addPrim(sp->unk_24 + sp->unk_100 * 4, t);
            dm = (DR_MODE *)sp->unk_1C;
            sp->unk_1C = (u8 *)(dm + 1);
            func_80067F20((u32 *)dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
            addPrim(sp->unk_24 + sp->unk_100 * 4, dm);
        }
        n = *(UnkNode **)(p - 0x8);
        if (n == NULL)
        {
            break;
        }
        p = (u8 *)n + 0x20;
        v = n->unk_08;
    }
    *(u32 *)(g->unk_00 + 0x8D0) = (u32)sp->unk_1C;
    return 0;
}

/* One frame of a fading burst, and a leaf: func_800D5CA0
   (csrc/ovl_dungeon_800D50FC.c) byte for byte, with nothing relinked -- the
   only symbol it touches outside itself is D_800814A0, which is resident.
   Integrate the mover, halve each of its three velocities, scale the three
   colour bytes by the remaining life over the original life, copy the colour
   word forward, and when the life runs out raise the node's and the engine's
   0x8000 flags. The three `srl 31'/`addu'/`sra 1' triples are the signed
   `/= 2'; `>>= 1' would drop the correction. 75 words, 0 differing, first
   compile. func_b15_80170F2C below installs it as its step function. */
void func_b31f_801718E4(u8 *p, UnkVec *v)
{
    v->unk_00 += v->unk_0C;
    v->unk_04 += v->unk_10;
    v->unk_08 += v->unk_14;
    v->unk_0C /= 2;
    v->unk_10 /= 2;
    v->unk_14 /= 2;
    p[4] = p[0] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[5] = p[1] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[6] = p[2] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    *(s32 *)(p + 0x8) = *(s32 *)(p + 0x4);
    if (--*(s16 *)(p + 0x32) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

void func_b31f_80171A10(u8 *p, u32 b, s32 c, s32 d, s32 e)
{
    UnkDngB31fName32 t;
    UnkNode *n;
    u8 *q;
    u8 *g;
    u8 *g2;
    u32 f;

    t = *(UnkDngB31fName32 *)D_b31f_8016A894;
    n = func_8003FD64(0x211, p);
    if (b)
    {
        f = b;
    }
    else
    {
        f = b;
    }
    if (n != NULL)
    {
        do
        {
            n->unk_10 = (u32)func_b31f_801718E4;
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)(*(u8 **)(p + 0x8) + 0x2);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)(*(u8 **)(p + 0x8) + 0x6);
            *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)(*(u8 **)(p + 0x8) + 0xA) - 0x14;
            g = &t.bb[((b >> 9) & 7) * 4];
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)n->unk_08 + 0x2) + *(s16 *)g * 16;
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)n->unk_08 + 0x6) + (s16) * (u16 *)(g + 2) * 16;
            ((UnkSlot *)n->unk_0C)->unk_06 = 6;
            q = (u8 *)n + 0x20;
        } while (0);
        do
        {
            do
            {
                if ((s16)e == 0)
                {
                    n->unk_08->unk_0C = ((rand() & 0x7FFF) - 0x4000) << 7;
                    n->unk_08->unk_10 = ((rand() & 0x7FFF) - 0x4000) << 7;
                }
                else
                {
                    n->unk_08->unk_0C = ((rand() & 0x7FFF) - 0x4000) << 6;
                    n->unk_08->unk_10 = ((rand() & 0x7FFF) - 0x4000) << 6;
                }
            } while (0);
        } while (0);
        n->unk_08->unk_14 = ((rand() & 0x7FFF) - 0x4000) << 5;
        g2 = &t.bb[((f >> 9) & 7) * 4];
        n->unk_08->unk_0C += *(s16 *)g2 * 0x160000;
        n->unk_08->unk_10 += (s16) * (u16 *)(g2 + 2) * 0x160000;
        *(s16 *)(q + 0x14) = f;
        *(s16 *)(q + 0x32) = b;
        *(s16 *)(q + 0x32) = 7;
        *(s16 *)(q + 0x34) = 7;
        func_8004491C(n, (u32)func_b31f_80171704);
        *(s32 *)q = c;
        *(s32 *)(q + 0x8) = c;
    }
}

/* One frame of the particle fade, 52 words, 0 differing, FIRST COMPILE: push
   the renderable 0x10000 further out in b->unk_08, scale the three colour
   bytes at +0x4..+0x6 by the +0x32 counter over its +0x34 limit, back the
   result up into the word at +0x8, and when the counter runs out raise
   0x8000 in the node's -0x2 and in D_800814A0 so the engine reaps it.
   func_b31f_80171F30 installs this and func_b31f_80171D90 below.

   THE TWIN IS NOT dngtwin's ROW. Its best carved hit is func_s67_80024834
   (csrc/ovl_dng_s67.c, 57 words, 0.716), and s67's own comment names the
   right body: the resident overlay's func_800D6804
   (csrc/ovl_dungeon_800D50FC.c, 60 words), which is this same fade over the
   same ONE colour at the same +0x32/+0x34 pair with the same kill tail.
   s67 is the FOUR-colour loop relink, and BOTH of its facts -- the
   decrement split around a global store, and an indexed loop rather than a
   walking pointer -- are NOT APPLICABLE here, because this body has neither
   a loop nor a store inside the counter update. func_800D6804's body
   transcribes line for line; the only delta is the b->unk_08 bump in place
   of its two q+0x8 / q+0x14 statements.

   | spelling                                               | words | aligned |
   | as written below                                       |   52  |    0    |
   | `--*(s16 *)(p + 0x32) <= 0', func_800D6804's spelling  |   52  |    0    |
   | the three scalings through locals, then three stores   |   50  |   30    |
   | the two 0x8000 raises in the other order               |   53  |   12    |
   THE THREE SCALINGS MUST STORE DIRECTLY, as func_800D6804 writes them: each
   `div' is a cse barrier, so every scaling reloads +0x32 and +0x34 and its
   quotient goes straight to its byte. Through locals the body is two words
   SHORT and 30 rows out. The kill tail's two raises are ordered the same way
   as in func_b31f_80172274 above, the node's -0x2 first, worth 12 rows.
   func_800D6804's own `--*(s16 *)' form measures free against the
   `(s16)(--*(u16 *))' form written below, so that choice is NOT a fact.

   CLONE FAMILY, 3 MEMBERS: func_b31f_80171D90 below and func_b31f_80171E60.
   A normalised listing diff puts the WHOLE difference between the three in
   ONE IMMEDIATE, the b->unk_08 bump -- 0x10000 here, 0x20000 in 80171D90 and
   0xFFFE0000 in 80171E60. No symbol differs between them, so nothing
   relinked.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80171CC0(u8 *p, UnkVec *b)
{
    b->unk_08 += 0x10000;
    p[4] = p[0] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[5] = p[1] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[6] = p[2] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    *(s32 *)(p + 0x8) = *(s32 *)(p + 0x4);
    if ((s16)(--*(u16 *)(p + 0x32)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The 0x20000 member of func_b31f_80171CC0's three-member clone family,
   52 words, 0 differing, FIRST COMPILE. Read 80171CC0's comment above: the
   two listings are word-for-word identical apart from the b->unk_08 bump's
   immediate and the branch label address, and the two bodies name the same
   symbols, so nothing relinked. Every spelling fact and price in that
   comment was measured on 80171CC0; nothing here was priced separately.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80171D90(u8 *p, UnkVec *b)
{
    b->unk_08 += 0x20000;
    p[4] = p[0] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[5] = p[1] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[6] = p[2] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    *(s32 *)(p + 0x8) = *(s32 *)(p + 0x4);
    if ((s16)(--*(u16 *)(p + 0x32)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* One frame of the particle fade, 52 words, 0 differing, FIRST COMPILE: push
   the renderable 0x10000 further out in b->unk_08, scale the three colour
   bytes at +0x4..+0x6 by the +0x32 counter over its +0x34 limit, back the
   result up into the word at +0x8, and when the counter runs out raise
   0x8000 in the node's -0x2 and in D_800814A0 so the engine reaps it.
   func_b31f_80171F30 installs this and func_b31f_80171D90 below.

   THE TWIN IS NOT dngtwin's ROW. Its best carved hit is func_s67_80024834
   (csrc/ovl_dng_s67.c, 57 words, 0.716), and s67's own comment names the
   right body: the resident overlay's func_800D6804
   (csrc/ovl_dungeon_800D50FC.c, 60 words), which is this same fade over the
   same ONE colour at the same +0x32/+0x34 pair with the same kill tail.
   s67 is the FOUR-colour loop relink, and BOTH of its facts -- the
   decrement split around a global store, and an indexed loop rather than a
   walking pointer -- are NOT APPLICABLE here, because this body has neither
   a loop nor a store inside the counter update. func_800D6804's body
   transcribes line for line; the only delta is the b->unk_08 bump in place
   of its two q+0x8 / q+0x14 statements.

   | spelling                                               | words | aligned |
   | as written below                                       |   52  |    0    |
   | `--*(s16 *)(p + 0x32) <= 0', func_800D6804's spelling  |   52  |    0    |
   | the three scalings through locals, then three stores   |   50  |   30    |
   | the two 0x8000 raises in the other order               |   53  |   12    |
   THE THREE SCALINGS MUST STORE DIRECTLY, as func_800D6804 writes them: each
   `div' is a cse barrier, so every scaling reloads +0x32 and +0x34 and its
   quotient goes straight to its byte. Through locals the body is two words
   SHORT and 30 rows out. The kill tail's two raises are ordered the same way
   as in func_b31f_80172274 above, the node's -0x2 first, worth 12 rows.
   func_800D6804's own `--*(s16 *)' form measures free against the
   `(s16)(--*(u16 *))' form written below, so that choice is NOT a fact.

   CLONE FAMILY, 3 MEMBERS: func_b31f_80171D90 below and func_b31f_80171E60.
   A normalised listing diff puts the WHOLE difference between the three in
   ONE IMMEDIATE, the b->unk_08 bump -- 0x10000 here, 0x20000 in 80171D90 and
   0xFFFE0000 in 80171E60. No symbol differs between them, so nothing
   relinked.

   No jump table and no rodata of its own -- the listing opens at `glabel'.
   THIS COPY'S OWN CONSTANT: 0x10000 -> 0xfffe0000.
   The rest of this comment is the family representative's and its other
   numbers are its own.
*/
void func_b31f_80171E60(u8 *p, UnkVec *b)
{
    b->unk_08 += 0xfffe0000;
    p[4] = p[0] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[5] = p[1] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    p[6] = p[2] * *(s16 *)(p + 0x32) / *(s16 *)(p + 0x34);
    *(s32 *)(p + 0x8) = *(s32 *)(p + 0x4);
    if ((s16)(--*(u16 *)(p + 0x32)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The 0x211 particle spawn this bank fires for its bursts: allocate the node
   off the caller's own record, pick one of three per-frame drivers by the
   fourth parameter, copy the caller's mover's three position halfwords,
   jitter the +0x2 and +0x6 pair by -4 + (rand() & 7) for kind 0 and by
   -0xC + (rand() & 0xF) for every other kind, clear the slot's +0x6, put
   the third parameter in the payload's +0x32 and +0x34, hand the node to
   func_8004491C with this unit's func_b31f_80171704 as its step, and put
   the second parameter in the node's +0x20 and the payload's +0x8.
   104 words, 0 differing.

   PROTOTYPE CHANGE, SAID LOUDLY: the declaration in this unit's block was
   `void func_b31f_80171F30(u8 *, s32, s32, s16)' and the third parameter is
   `s16', not `s32'.  THAT ONE WIDTH IS THE WHOLE OF THIS BODY'S FIGHT:
   | spelling                                               | words | aligned |
   | `(u8 *p, s32 b, s16 c, s16 d)', as below               |  104  |    0    |
   | `(u8 *p, s32 b, s32 c, s16 d)' (the old declaration)   |  104  |    4    |
   | `(u8 *p, s16 b, s32 c, s16 d)'                         |  106  |   17    |
   | all three wide, `s32 d'                                |   97  |   37    |
   The 4-row residue is NOT where the width is used -- the two `sh' stores
   of `c' are byte-identical either way -- it is the PROLOGUE: with `s32 c'
   the entry copies come out $a0, $a1, $a2, $a3 and the target has
   $a0, $a1, [the call's arguments], $a3, $a2.  The narrow pseudo shortens
   `c's dependence chain to the end of the block, so sched1 (which is
   bottom-up) picks its entry copy FIRST and therefore PLACES IT LAST.
   All five callers in this unit pass literals (0x8080/8/0, 0x8080/0x1C/1,
   0x8080/0x1C/2), so the narrowing is safe and all of them were
   re-verified after the change.

   Thirteen other spellings measured FLAT at 4 while the width was wrong, so
   none of them is evidence: the handler choice through an `f' local or
   stored in each arm; the `else if' chain nested; `q' computed before `r';
   both `b' stores off `q' instead of one off the node; the `c' and `b'
   pairs as chained assignments; an `(s16)' cast at the `c' stores; the
   mover source read through a struct member instead of a cast.
   LOAD-BEARING AND MEASURED: the jitter gate must be `if (d == 0)' with the
   7/4 arm FIRST (inverted, 37 rows); the +0x32 store before the +0x34 store
   (swapped, 8 rows); the jitter written `load + ((rand() & M) - K)' so the
   `addiu -K' lands on the loaded halfword, which is
   func_b31f_80172160's priced fact in this file; and the three-way handler
   pick must be an `if'/`else if' chain and NOT a `switch' (106 words / 13).

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80171F30(u8 *p, s32 b, s16 c, s16 d)
{
    UnkNode *n;
    u8 *q;
    UnkSlot *r;
    u32 f;

    n = func_8003FD64(0x211, p);
    if (n != NULL)
    {
        if (d == 0)
        {
            f = (u32)func_b31f_80171CC0;
        }
        else if (d == 1)
        {
            f = (u32)func_b31f_80171D90;
        }
        else
        {
            f = (u32)func_b31f_80171E60;
        }
        n->unk_10 = f;
        *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)(*(u8 **)(p + 0x8) + 0x2);
        *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)(*(u8 **)(p + 0x8) + 0x6);
        *(s16 *)((u8 *)n->unk_08 + 0xA) = *(u16 *)(*(u8 **)(p + 0x8) + 0xA);
        if (d == 0)
        {
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)n->unk_08 + 0x2) + ((rand() & 0x7) - 0x4);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)n->unk_08 + 0x6) + ((rand() & 0x7) - 0x4);
        }
        else
        {
            *(s16 *)((u8 *)n->unk_08 + 0x2) = *(u16 *)((u8 *)n->unk_08 + 0x2) + ((rand() & 0xF) - 0xC);
            *(s16 *)((u8 *)n->unk_08 + 0x6) = *(u16 *)((u8 *)n->unk_08 + 0x6) + ((rand() & 0xF) - 0xC);
        }
        r = (UnkSlot *)n->unk_0C;
        q = (u8 *)n + 0x20;
        r->unk_06 = 0;
        *(s16 *)(q + 0x32) = c;
        *(s16 *)(q + 0x34) = c;
        func_8004491C(n, (u32)func_b31f_80171704);
        *(s32 *)((u8 *)n + 0x20) = b;
        *(s32 *)(q + 0x8) = b;
    }
}

/* The step func_b31f_80172160 installs at its node's +0x10: pull the mover's
   +0xA back by 4, and while bit 0 of the payload's +0x16 countdown is clear
   spawn a 0x8080/8 particle off the node head through func_b31f_80171F30;
   then spend one frame of that counter and, when it runs out, raise 0x8000 in
   the node's -0x2 and in D_800814A0 so the engine reaps it. 36 words,
   0 differing, FIRST COMPILE.

   THE TWIN IS IN THIS FILE: the landed func_b31f_80172274 below is this body
   with the gated call going to func_b31f_80172160 instead of
   func_b31f_80171F30 and with no mover update. Its whole comment applies;
   only the two rows below were re-measured here, and the FIRST ONE IS NEW:
   | spelling                                               | words | aligned |
   | as written below                                       |   36  |    0    |
   | the +0xA pull AFTER the gated call                     |   40  |   40    |
   | the two 0x8000 raises in the other order               |   36  |    6    |
   THE +0xA PULL MUST COME FIRST, before the gate, and it is the most
   expensive spelling in this batch for its size: written after the call `b'
   has to survive it, so it takes a second callee-saved register, the frame
   grows and the body is FOUR WORDS LONG. Nothing in the listing says so --
   sched puts the `lhu 0xA($a1)' after the `addu $s0, $a0' either way.
   The raise order costs 6 here where 80172274 and func_b31f_80171CC0 both
   record 12 for it; the node's -0x2 first, as everywhere in this unit.

   func_b31f_80171F30 takes FOUR parameters and the arity is settled from
   THIS CALLER: $a0..$a3 are all set up (p - 0x20, 0x8080, 8, 0) and nothing
   is in the delay slot but the `addiu $a0'. func_b31f_801723D0 below sets
   the same four. The 0x8080 comes out `ori' rather than `addiu' because
   0x8080 does not fit a signed 16-bit field, not because the parameter is
   unsigned.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801720D0(u8 *p, UnkVec *b)
{
    *(s16 *)((u8 *)b + 0xA) -= 4;
    if (!(*(u16 *)(p + 0x16) & 1))
    {
        func_b31f_80171F30(p - 0x20, 0x8080, 8, 0);
    }
    if ((s16)(--*(u16 *)(p + 0x16)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* This bank's 0x212 spawn for the drifting mote: allocate the node, arm the
   payload's +0x16/+0x18 pair at 0x1E, install func_b31f_801720D0 as the
   node's +0x10 step, hand it to func_8004491C/D_80045340, clear the slot's
   +0x6, seed the node's mover from the mover of the actor this bank parked at
   D_b31f_80174CD8, JITTER its +0x2 and +0x6 halfwords by -0x20 + (rand()&3F),
   then -- through a re-read of n->unk_0C -- 0x1000 as both scale halves,
   0x80/0x80/0x80 over +0xC..+0xE, 0x80 raised in the flags and the record
   registered with func_8003DB94 against the resident D_800DE870.
   69 words, 0 differing, FIRST COMPILE.

   TWO DONORS, both landed, and each supplied exactly one half:
   the skeleton is func_b31f_801724D4 in this file (71 words) -- same
   allocation, same D_b31f_80174CD8 + 0x8 mover source, same `q' and two-`r'
   shape -- and the JITTER is func_s46_80024D34's (csrc/ovl_dng_s46.c).
   Deltas from 801724D4: no `r->unk_10' store, `|= 0x80' in place of its
   `|= 0xC' and AFTER the colour bytes rather than before the mover, 0x1000
   scale instead of 0x400, and the func_8003DB94 registration in place of its
   +0x48 record copy.

   s46'S FAULT 1 REPRODUCES HERE EXACTLY, at a different constant:
   | spelling                                               | words | aligned |
   | `load + ((rand() & 0x3F) - 0x20)', as written below    |   69  |    0    |
   | `load - 0x20 + (rand() & 0x3F)'                        |   70  |   45    |
   fold's `associate:' swaps which operand carries the additive constant, so
   the natural reading puts the `addiu -0x20' on the rand value where the
   target has it on the loaded halfword, and the whole add narrows to HImode.
   s46 priced its own at 74/68; 70/45 here is the same fault on a body with
   one fewer jittered channel.

   NOTE WHAT IS JITTERED: the +0x2 and +0x6 HALFWORDS OF THE DESTINATION, read
   back out of `m' after the three word copies -- not out of `src'. s46 reads
   its source vector. Two channels here, not three.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172160(void)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;

    src = *(UnkVec **)(D_b31f_80174CD8 + 0x8);
    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x16) = 0x1E;
        *(s16 *)(q + 0x18) = 0x1E;
        n->unk_10 = (u32)func_b31f_801720D0;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_06 = 0;
        m = n->unk_08;
        m->unk_00 = src->unk_00;
        m->unk_04 = src->unk_04;
        m->unk_08 = src->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) + ((rand() & 0x3F) - 0x20);
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) + ((rand() & 0x3F) - 0x20);
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        r->unk_0C[2] = 0x80;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        r->unk_14 |= 0x80;
        func_8003DB94(r, D_800DE870, 0);
    }
}

/* The node driver func_b31f_801722F0 installs at its node's +0x10: when bit
   0 of the payload's +0x16 countdown is clear run func_b31f_80172160, then
   spend one frame of that same counter and, when it runs out, raise 0x8000
   in the node's -0x2 and in D_800814A0 so the engine reaps it. 31 words,
   0 differing, FIRST COMPILE.

   The twin is the landed func_b18_80173FF4 (csrc/ovl_dng_b18.c, 30 words,
   dngtwin 0.820): the same decrement-and-kill tail with the counter at +0x16
   instead of +0x1A, and the func_800478B8 call replaced by a GATED call to
   this unit's func_b31f_80172160 -- gated on bit 0 of the counter itself,
   which is why the counter is loaded twice and why there is no cse across
   the call. func_b31f_80172160 takes no arguments at all, reading its actor
   out of D_b31f_80174CD8, and the listing sets none up.

   b18'S ONE LOAD-BEARING FACT IS NOT APPLICABLE: there is no b->unk_08 bump
   here to order against the call. Both of its MEASURED-FREE rows reproduce
   as free here, and so does a third spelling it did not try:
   | spelling                                               | words | aligned |
   | as written below                                       |   31  |    0    |
   | the countdown split into a store and a separate test   |   31  |    0    |
   | `--*(s16 *)(p + 0x16) <= 0' for the u16-plus-cast form |   31  |    0    |
   | the two 0x8000 raises in the other order               |   31  |   12    |
   THE ORDER OF THE TWO 0x8000 RAISES IS THE ONLY THING HERE THAT MATTERS:
   the node's -0x2 first, then D_800814A0. Swapped it is 12 aligned
   differences. Neither twin priced that.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172274(u8 *p, UnkVec *b, u8 *c)
{
    if (!(*(u16 *)(p + 0x16) & 1))
    {
        func_b31f_80172160();
    }
    if ((s16)(--*(u16 *)(p + 0x16)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The same 0x212 spawn as func_b31f_80172160 above with the jitter dropped,
   func_b31f_80172274 as the node's step and a func_800A56E0(0x703) sound cue
   at the end. 56 words, 0 differing, FIRST COMPILE: 80172160's body with the
   two rand() statements deleted and one call added, so every spelling fact in
   that comment and in func_b31f_801724D4's carries and none was re-priced on
   this copy. The three mover words copy plainly, src to m, because with no
   jitter there is nothing to read back.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801722F0(void)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;

    src = *(UnkVec **)(D_b31f_80174CD8 + 0x8);
    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x16) = 0x1E;
        *(s16 *)(q + 0x18) = 0x1E;
        n->unk_10 = (u32)func_b31f_80172274;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_06 = 0;
        m = n->unk_08;
        m->unk_00 = src->unk_00;
        m->unk_04 = src->unk_04;
        m->unk_08 = src->unk_08;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        r->unk_0C[2] = 0x80;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        r->unk_14 |= 0x80;
        func_8003DB94(r, D_800DE870, 0);
        func_800A56E0(0x703);
    }
}

/* The step func_b31f_801722F0's sibling spawner installs: push the mover's
   +0x2 on by 0x10 and the caller's +0x1A on by 0x1F4, fire SIX 0x8080/0x1C
   particles through func_b31f_80171F30 -- three of kind 1 then three of
   kind 2 -- and then spend one frame of the payload's +0x16 countdown with
   this unit's standard kill tail. 65 words, 0 differing, FIRST COMPILE.

   The tail is func_b31f_80172274's verbatim. The six calls are written out,
   not looped: a loop would emit a loop, and the listing has six consecutive
   `jal' sites with the kind in `$a3' as an immediate.

   MEASURED AND FREE, so NOT the reason this lands: the `q = p - 0x20' local
   -- `p - 0x20' written inline at all six call sites is also 65 words /
   0 aligned differences. cse commons the `addiu' into one pseudo and
   global-alloc gives it $s0 either way, so the target does not say whether
   the source had the local. (Contrast func_b31f_8016D5B4 below, where a
   SECOND pointer local is worth 3 rows, and func_b31f_8016DCC8, where
   removing one is worth 21: a pointer local is only free when its value
   crosses no call it would otherwise have to survive.)

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801723D0(u8 *p, UnkVec *b, u8 *c)
{
    u8 *q;

    q = p - 0x20;
    *(s16 *)((u8 *)b + 0x2) += 0x10;
    *(s16 *)(c + 0x1A) += 0x1F4;
    func_b31f_80171F30(q, 0x8080, 0x1C, 1);
    func_b31f_80171F30(q, 0x8080, 0x1C, 1);
    func_b31f_80171F30(q, 0x8080, 0x1C, 1);
    func_b31f_80171F30(q, 0x8080, 0x1C, 2);
    func_b31f_80171F30(q, 0x8080, 0x1C, 2);
    func_b31f_80171F30(q, 0x8080, 0x1C, 2);
    if ((s16)(--*(u16 *)(p + 0x16)) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The bank's 0x212 node spawn, fired by func_b31f_80174320: allocate the
   node, arm the payload's +0x36/+0x38 pair at 0x1E, install
   func_b31f_801723D0 as the node's +0x10 step, hand it to
   func_8004491C/D_80045340, put 0x20 in the slot's +0x10, clear its +0x6 and
   raise +0x14's 0xC bits, seed the node's own mover from the mover of the
   actor this bank parked at D_b31f_80174CD8 with the third component pulled
   0x380000 back, set the scale pair to 0x400 and the colour bytes at +0xD
   and +0xC to 0x80 with +0xE cleared, then copy the 12-byte D_b31f_80174AC8
   record into the node's own +0x48 and point the slot's +0x8 at it.
   71 words, 0 differing, FIRST COMPILE.

   The twin is the landed func_b22_80171928 (csrc/ovl_dng_b22.c, 68 words,
   dngtwin 0.906) -- read its comment and, through it, func_s65_800243E4's.
   DELTAS, all read off this listing: it takes NO PARAMETERS, the caller's
   `jal' having a bare `nop' in its delay slot, and the mover source is
   `D_b31f_80174CD8 + 0x8' read BEFORE the allocation rather than a
   parameter; the payload pair is +0x36/+0x38 at 0x1E, not +0x38/+0x3A at
   0x1C; there IS an `r->unk_06 = 0' store, which b22 lacks and s65 has; the
   slot's +0x10 takes 0x20, not 0x60; the third mover component is pulled
   0x380000, not 0x500000; the scale is 0x400, not 0x190; +0xE is cleared
   where b22 writes 0x80; and the record lands at +0x48 from this bank's
   D_b31f_80174AC8.

   ALL THREE OF b22'S STATED FACTS HOLD, re-measured here one change at a
   time, and all three land within one row of its figures:
   | spelling                                          | words | aligned |
   | as written below                                  |   71  |    0    |
   | one `r', not re-reading n->unk_0C                 |   70  |   28    |
   | no `q' local, the pair written off `n' directly   |   70  |    4    |
   | the record copy as three aligned word stores      |   67  |   31    |
   b22 records 27, 4 and 30 for those three. The record copy goes through a
   struct whose type has ALIGNMENT 1, which is what forces the `lwl'/`lwr'
   and `swl'/`swr' pairs.

   MEASURED AND FREE, so NOT the reason this lands: the three colour-byte
   stores written in the order the listing EMITS them, +0xD then +0xC then
   +0xE, instead of descending from +0xE -- 71 words, 0 aligned differences.
   The `sb $zero, 0xE' lands between the table address's `lui' and `addiu'
   by scheduling, not by source order, so the emission order is no evidence
   about the source here.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_801724D4(void)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkVec *src;
    UnkSlot *r;

    src = *(UnkVec **)(D_b31f_80174CD8 + 0x8);
    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x16) = 0x1E;
        *(s16 *)(q + 0x18) = 0x1E;
        n->unk_10 = (u32)func_b31f_801723D0;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_10 = 0x20;
        r->unk_06 = 0;
        r->unk_14 |= 0xC;
        m = n->unk_08;
        m->unk_00 = src->unk_00;
        m->unk_04 = src->unk_04;
        m->unk_08 = src->unk_08 - 0x380000;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x400;
        r->unk_1C = 0x400;
        r->unk_0C[2] = 0;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        *(UnkDngB31fName12 *)((u8 *)n + 0x48) = *(UnkDngB31fName12 *)D_b31f_80174AC8;
        r->unk_08 = (u32)((u8 *)n + 0x48);
    }
}

/* Is the +0xBA byte of the D_b31f_80174CE0 record at least n? 8 words,
   0 differing, first compile. `slt' + `xori 1' is the `>='. */
s32 func_b31f_801725F0(s32 n)
{
    return D_b31f_80174CE0[0xBA] >= n;
}

void func_b31f_80172610(u8 *p, UnkVec *b, u8 *c)
{
    u8 *n;
    u8 *q;
    u8 *q2;
    u8 *r;
    UnkVec *m;
    u8 *g;
    s32 k;
    u8 k2;
    s32 j;
    s32 i2;

    n = *(u8 **)(p + 0xAC);
    q = n + 0x20;
    q2 = q;
    r = *(u8 **)(n + 0xC);
    m = *(UnkVec **)(n + 0x8);
    if (p[0x9A] != 0)
    {
        return;
    }
    func_800A020C(*(s32 *)(q + 0x1C), c + 0xC);
    if (!(*(s32 *)(q + 0x1C) & 0x20))
    {
        func_800478B8(c);
    }
    if (*(u8 **)(r + 0x2C) == D_b31f_80174C6C)
    {
        func_800478B8(c);
        func_800478B8(c);
    }
    i2 = *(s16 *)(p + 0x2A);
    j = *(s16 *)(q + 0x2A);
    if (i2 != j)
    {
        *(s16 *)(p + 0x2A) = *(u16 *)(q + 0x2A);
        func_80047784(c, (*(u8 **)(c + 0x2C))[((D_80083228 + j + 0x100) >> 9) & 7], 0);
    }
    g = (u8 *)&D_80083160;
    k = ((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7;
    k2 = k;
    if (*(s16 *)(p + 0x94) != k2)
    {
        func_80047784(c, (*(u8 **)(c + 0x2C))[k2], 0);
        *(s16 *)(p + 0x94) = k;
    }
    *(s16 *)(c + 0x14) = *(u16 *)(r + 0x14);
    *(s16 *)((u8 *)b + 0x2) = *(u16 *)((u8 *)m + 0x2);
    *(s16 *)((u8 *)b + 0x6) = *(u16 *)((u8 *)m + 0x6);
    *(s16 *)((u8 *)b + 0xA) = *(u16 *)((u8 *)m + 0xA);
    *(s16 *)(c + 0x6) = *(s8 *)((((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7) + (s32)D_800DCECC) * 4;
    *(s16 *)(c + 0x1C) = *(u16 *)(r + 0x1C);
    *(s16 *)(c + 0x1E) = *(u16 *)(r + 0x1E);
    *(s16 *)(c + 0x12) = *(u16 *)(r + 0x12);
    if (*(u16 *)(n + 0x1E) & 0x8000)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if (q2[0x9A] == 0x13)
    {
        p[0x9A] += 1;
        *(u16 *)(p - 0x2) |= 0x8000;
        ((s16 *)p)[0x4B] = 0;
        D_800814A0 |= 0x8000;
    }
}

/* csrc/ovl_dng_b24.c's func_b24_80170A84 relinked into this bank, with
   three states instead of six: a LEAF per-frame driver that eases the
   renderable's +0x1A by 0x190 a frame modulo 0x1000, copies the parked
   record's +0x6 into the view, and then runs a three-state fade on the
   payload's +0x12 -- state 0 ramps the grey triple up from the +0x16
   counter against the +0x38-equivalent +0x18 span and advances after five
   frames; state 1 advances (and arms the counter pair at 0x14) when the
   D_b31f_80174CE0 slot has been dropped OR when the parked record's +0x2C
   table is this bank's D_b31f_80174C8C, then copies the parked mover's
   three position words into the view; state 2 ramps the triple back down
   and raises 0x8000 in the node's -0x2 and in D_800814A0 when it runs out.
   104 words, 0 differing, FIRST COMPILE.  A LEAF -- no frame at all, the
   listing opens with `addu $a3, $a0, $zero'.

   DELTAS from func_b24_80170A84: the two parked pointers are at +0x20/+0x24
   (b24's +0x40/+0x44), the state is +0x12 (b24's +0x2C) and the counter
   pair +0x16/+0x18 (b24's +0x36/+0x38), there are three states and not six
   -- so this is a COMPARE TREE and not b24's jump table -- and state 1's
   two gates are this bank's own.

   B24'S GREY-TRIPLE FACT HOLDS HERE AT ITS OWN SIGN, which is worth saying
   because func_b31f_80172B00 in this same batch needed it INVERTED:
   | spelling                                               | words | aligned |
   | `c[0xE] = c[0xD] = c[0xC] = v', as below               |  104  |    0    |
   | `c[0xC] = c[0xD] = c[0xE] = v'                         |  104  |    4    |
   The chain emits inner-lvalue-FIRST, and this target stores +0xC, +0xD,
   +0xE, which is b24's order.

   TWO MORE MEASURED, BOTH LOAD-BEARING:
   | the parked record WITHOUT the `w' local, read inline   |  109  |   13    |
   | `v' read in state 1 instead of at the top              |  104  |    7    |
   | the +0x6 store after the +0x1A ease                    |  106  |   11    |
   Both pointers are locals assigned BEFORE the ease, even though `v' is
   used only in state 1: the target loads +0x20, +0x24 and the -0x14
   indirection as the first three instructions of the function.
   MEASURED AND FREE, so NOT the reason this lands: the ramp written
   `(x << 7) / y' instead of `x * 128 / y' (104/0 -- `sll 16'/`sra 9' is the
   s16 sign extension folded with the shift either way, and the divisor is a
   variable so the `div' is real).

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172874(u8 *p, UnkVec *b, u8 *c)
{
    u8 *w;
    UnkVec *v;

    w = *(u8 **)(*(u8 **)(p + 0x20) - 0x14);
    v = *(UnkVec **)(p + 0x24);
    *(s16 *)(c + 0x6) = *(u16 *)(w + 0x6);
    *(s16 *)(c + 0x1A) = *(u16 *)(c + 0x1A) + 0x190;
    if (*(u16 *)(c + 0x1A) > 0x1000)
    {
        *(s16 *)(c + 0x1A) = *(u16 *)(c + 0x1A) - 0x1000;
    }
    switch (*(s16 *)(p + 0x12))
    {
    case 0:
        *(s16 *)(p + 0x16) = *(u16 *)(p + 0x16) + 1;
        c[0xE] = c[0xD] = c[0xC] = *(s16 *)(p + 0x16) * 128 / *(s16 *)(p + 0x18);
        if (*(s16 *)(p + 0x16) >= 5)
        {
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
        }
        break;
    case 1:
        if (D_b31f_80174CE0 == NULL)
        {
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
            *(s16 *)(p + 0x18) = 0x14;
            *(s16 *)(p + 0x16) = 0x14;
        }
        if (*(u8 **)(w + 0x2C) == D_b31f_80174C8C)
        {
            *(s16 *)(p + 0x18) = 0x14;
            *(s16 *)(p + 0x16) = 0x14;
            *(s16 *)(p + 0x12) = *(u16 *)(p + 0x12) + 1;
        }
        b->unk_00 = v->unk_00;
        b->unk_04 = v->unk_04;
        b->unk_08 = v->unk_08;
        break;
    case 2:
        *(s16 *)(p + 0x16) = *(u16 *)(p + 0x16) - 1;
        c[0xE] = c[0xD] = c[0xC] = *(s16 *)(p + 0x16) * 128 / *(s16 *)(p + 0x18);
        if (*(s16 *)(p + 0x16) <= 0)
        {
            *(u16 *)(p - 0x2) |= 0x8000;
            D_800814A0 |= 0x8000;
        }
        break;
    }
}

/* The 0x12 child spawn for the caller's actor: allocate the node UNDER
   p - 0x20 through func_8003FD64, publish it in the caller's +0xAC, install
   func_b31f_80172874 as its +0x10 step, hand it to
   func_8004491C/func_80045C34, put 5 in the payload's +0x18 and the caller's
   p and b in its +0x20 and +0x24, 0x40 in the slot's +0x10 with 0xC raised
   in its flags, copy the caller's mover high halfwords into the child's,
   then 0xA00 as both scale halves, zeroed colour bytes and this bank's
   D_b31f_80174ABC as the slot's +0x8 record.
   59 words, 0 differing, FIRST COMPILE.

   The skeleton is func_b31f_801724D4's, with func_8003FD64 (two arguments,
   the parent) in place of func_8003FC64 and a FUNCTION ADDRESS,
   func_80045C34, where the siblings pass the data table D_80045340.

   ONE FACT AND ONE FREE:
   | spelling                                               | words | aligned |
   | as written below                                       |   59  |    0    |
   | the p+0xAC publish after the func_8004491C call        |   59  |    5    |
   | `r->unk_10 = 0x40' after the `r->unk_14' 0xC raise     |   59  |    0    |
   THE +0xAC PUBLISH MUST COME FIRST, before the step install: the target
   emits its `sw $s0, 0xAC($s1)' in the dress block ahead of the
   func_8004491C call, and moving it after costs 5 rows with no word change.
   The flag/0x10 order is free here because there is only one 0x14 raise --
   func_s46_80024D34's 48-row fault needs TWO adjacent raises for flow.c's
   dead-store elimination to have anything to delete.

   The three mover halfwords copy +0x2, +0x6, +0xA ASCENDING, which is the
   opposite of func_b31f_8016AD00's descending zeroes above; both were
   written off their own listings.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172A14(u8 *p, UnkVec *b)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FD64(0x12, p - 0x20);
    if (n != NULL)
    {
        *(s32 *)(p + 0xAC) = (s32)n;
        n->unk_10 = (u32)func_b31f_80172874;
        func_8004491C(n, (u32)func_80045C34);
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x18) = 5;
        *(s32 *)(q + 0x20) = (s32)p;
        *(s32 *)(q + 0x24) = (s32)b;
        r = (UnkSlot *)n->unk_0C;
        r->unk_10 = 0x40;
        r->unk_14 |= 0xC;
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)b + 0x2);
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)b + 0x6);
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)b + 0xA);
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0xA00;
        r->unk_1C = 0xA00;
        r->unk_0C[2] = 0;
        r->unk_0C[1] = 0;
        r->unk_0C[0] = 0;
        r->unk_08 = (u32)D_b31f_80174ABC;
    }
}

/* csrc/ovl_dng_b24.c's func_b24_801708B8 relinked into this bank: the
   kind-0x112 ECHO node, with this unit's func_b31f_80172610 as the
   per-frame driver, this bank's D_b31f_80174C74 for the facing table, and
   the caller's record parked at the new slot's +0xAC.  114 words,
   0 differing, FIRST COMPILE.

   THE ONE REAL DELTA, and it is why this body is a word SHORTER than its
   115-word twin: the second argument of func_8003FD64 is `p - 0x20', not
   the twin's D_80083498, and it is the SAME value the +0xAC publish stores
   -- so one `addiu $s0, $s4, -0x20' serves both where the twin pays a
   `lui'/`addiu' pair for the symbol plus its own `addiu'.  Written as a
   local `q' it holds $s0 across the call, which is what the target does.

   Every other fact is func_b24_801708B8's and carried unchanged at its
   recorded price:
   - the 0x30-byte slot copy is a `u32 w[0xC]' struct assignment, and this
     unit ALREADY DECLARES that struct as UnkDngB01Word48 (it was an unused
     typedef in this unit's block -- the donor lead the brief describes).
     UnkSlot is 0x2C and emits a two-iteration loop plus a 12-byte tail
     where the target has one three-iteration loop and the
     `addiu $t0, $s5, 0x30' bound.
   - the D_800DCECC entry is `* 4', not `<< 2'.
   THE TWIN'S GREY-TRIPLE FACT INVERTS HERE, priced 2 aligned differences.
   func_b24_801708B8 records the chain with the inner lvalue LAST
   (`r[0xE] = r[0xD] = r[0xC] = v') because that gives ITS +0xC, +0xD, +0xE
   store order; this target stores +0xE, +0xD, +0xC, so the chain has to be
   `r[0xC] = r[0xD] = r[0xE] = v' -- gcc emits a chain inner-lvalue-FIRST,
   and the two spellings are 2 rows apart (the +0xC and +0xE `sb's
   transposed, the +0xD one in place, nothing else moving).
   - `g = (u8 *)&D_80083160' with +0xC8: the target hoists that base into
     $s0 and uses the 0xC8 displacement twice.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172B00(u8 *p, UnkVec *b, u8 *c)
{
    UnkNode *n;
    UnkVec *v;
    u8 *q;
    u8 *w;
    u8 *r;
    u8 *g;

    q = p - 0x20;
    n = func_8003FD64(0x112, q);
    if (n != NULL)
    {
        w = (u8 *)n + 0x20;
        *(s16 *)(w + 0x96) = 0x78;
        n->unk_10 = (u32)func_b31f_80172610;
        *(u8 **)(w + 0xAC) = q;
        *(s16 *)(w + 0x94) = *(u16 *)(p + 0x2A);
        *(s16 *)(w + 0x2A) = *(u16 *)(p + 0x2A);
        r = (u8 *)n->unk_0C;
        *(UnkDngB01Word48 *)r = *(UnkDngB01Word48 *)c;
        func_8004491C(n, (u32)D_80045340);
        *(u8 **)(r + 0x2C) = D_b31f_80174C74;
        g = (u8 *)&D_80083160;
        func_80047784(r, D_b31f_80174C74[((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7], 0);
        v = n->unk_08;
        *(s16 *)((u8 *)v + 0x2) = *(u16 *)((u8 *)b + 0x2);
        *(s16 *)((u8 *)v + 0x6) = *(u16 *)((u8 *)b + 0x6);
        *(s16 *)((u8 *)v + 0xA) = *(u16 *)((u8 *)b + 0xA);
        *(s16 *)(r + 0x1C) = *(u16 *)(c + 0x1C);
        *(s16 *)(r + 0x1E) = *(u16 *)(c + 0x1E);
        r[0xC] = r[0xD] = r[0xE] = 0x80;
        *(s16 *)(r + 0x6) = D_800DCECC[((*(s16 *)(g + 0xC8) + *(s16 *)(p + 0x2A) + 0x100) >> 9) & 7] * 4;
        p[0xB0] += 1;
        func_800BC26C(n, 0, (s32)(r + 0x2C), (s32)(w + 0x2A));
    }
}

/* func_b31f_80170DCC's 0x212 spawn with the mover copied VERBATIM and
   jittered by three parameters, and the registration table picked by a
   FIFTH: allocate the node, install func_b31f_80170D60 as its +0x10 step,
   hand it to func_8004491C/D_80045340, put 0x20 in the slot's +0x10 and 6 in
   its +0x6 and raise 0xC in its flags, copy the caller's mover and add the
   three offsets into its +0x2, +0x6 and +0xA halfwords, then 0x1400 as both
   scale halves, 0x80/0x80/0x80 over +0xC..+0xE, and register the record with
   func_8003DB94 against D_800DEDB0 when the fifth parameter is non-zero and
   D_800DE870 when it is not.  77 words, 0 differing.

   Skeleton and every spelling in the first half are func_b31f_80170DCC's
   (53 words, in this file): same `r->unk_10'/`unk_06'/`unk_14 |= 0xC'
   prologue, same two-`r' shape, same struct-field mover copy.  The jitter
   triple is func_b31f_80172F44's below.

   ARITY FROM THE LISTING: $a0..$a3 are copied to callee-saved registers and
   a FIFTH argument is read with `lw $s5, 0x40($sp)' -- the outgoing slot 5
   of the caller's frame -- so five parameters.

   TWO MEASURED FACTS, and both are about how the five parameters compete:
   | spelling                                               | words | aligned |
   | all four offsets `s16', two separate calls             |   77  |    0    |
   | `s32 x, y, z' with `s16 e'                             |   77  |   12    |
   | the table pick as a ternary in ONE call                |   77  |   17    |
   1. ALL FOUR OFFSET PARAMETERS ARE `s16'.  With `s32 x, y, z' the residue
      is 12 rows and every one of them is the SAME parameter rotation:
      `e' takes $s2 and x/y/z slide up to $s3/$s4/$s5, where the target has
      x/y/z in $s2/$s3/$s4 and `e' in $s5.  Five parameters with one
      reference each all score 0 in `allocno_compare'
      (`floor_log2(1) * 1 == 0'), so the order is the allocno order, which is
      the pseudo order -- and a MIXED width list does not give the pseudos
      in declaration order.  Nothing sign-extends x/y/z in the listing
      because only the low half of each sum reaches its `sh', so the width
      is invisible from the instructions and visible only here.
      (func_b31f_80172F44 below has the same three offsets declared `s32'
      and lands at 0: with four parameters instead of five there is no
      fifth allocno to displace, so that body does not price this.)
   2. THE TWO TABLES ARE TWO SEPARATE CALLS, NOT A TERNARY ARGUMENT.  The
      ternary is 5 rows worse than the two calls on top of fault 1: it
      inverts the gate (`beqz' for the target's `bnez') and it gives
      `lui $v0' / `addiu $a1, $v0' where the target has the TIED
      `lui $a1' / `addiu $a1, $a1' at both arms -- the `reg_n_sets'
      signature.  Written as two calls, each arm sets the argument register
      itself, jump2 cross-joins the `jal' and its `addu $a2, $zero, $zero'
      into the shared tail, and the word count is unchanged.  The gate is
      `if (e == 0)' with the D_800DE870 arm FIRST, which is what puts
      D_800DEDB0 at the `bnez' target.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172CC8(UnkVec *b, s16 x, s16 y, s16 z, s16 e)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        n->unk_10 = (u32)func_b31f_80170D60;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_10 = 0x20;
        r->unk_06 = 6;
        r->unk_14 |= 0xC;
        m = n->unk_08;
        m->unk_00 = b->unk_00;
        m->unk_04 = b->unk_04;
        m->unk_08 = b->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) + x;
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) + y;
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)m + 0xA) + z;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x1400;
        r->unk_1C = 0x1400;
        r->unk_0C[2] = 0x80;
        r->unk_0C[1] = 0x80;
        r->unk_0C[0] = 0x80;
        if (e == 0)
        {
            func_8003DB94(r, D_800DE870, 0);
        }
        else
        {
            func_8003DB94(r, D_800DEDB0, 0);
        }
    }
}

/* csrc/ovl_dng_s31.c's func_s31_80024124 relinked into this bank: integrate
   the three +0x64..+0x6C accelerations into the +0x58..+0x60 velocities and
   those into the mover, bump the payload's +0x18 phase and refresh the
   renderable on even phases only, lift both scale halves by 0x28 a frame,
   then the same two kill gates as its donor.  82 words, 0 differing.

   THE DONOR'S ONE FACT IS VACUOUS HERE, which is why this is a word shorter
   than its 83-word twin: func_s31_80024124 needs the phase bump through an
   `s32' local with the bank-tick store between the read and the write-back,
   because the target fills the `lhu's load-delay slot with the tick store's
   `addiu'.  This bank's step RAISES NO TICK -- the listing has no such store
   and leaves that slot a `nop' -- so the plain
   `*(u16 *)(p + 0x18) += 1' with the gate re-reading the field is what
   matches, and the local has nothing to separate.  Deltas from the donor:
   phase at +0x18 (donor +0x4), kill counter at +0x16 (donor +0x2), scale
   lift 0x28 (donor 0xC8), no tick store.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172DFC(u8 *p, UnkVec *v, UnkSlot *c)
{
    *(s32 *)(p + 0x58) += *(s32 *)(p + 0x64);
    *(s32 *)(p + 0x5C) += *(s32 *)(p + 0x68);
    *(s32 *)(p + 0x60) += *(s32 *)(p + 0x6C);
    v->unk_00 += *(s32 *)(p + 0x58);
    v->unk_04 += *(s32 *)(p + 0x5C);
    v->unk_08 += *(s32 *)(p + 0x60);
    *(u16 *)(p + 0x18) += 1;
    if ((*(u16 *)(p + 0x18) & 0x1) == 0)
    {
        func_800478B8((u8 *)c);
    }
    c->unk_1C += 0x28;
    c->unk_1E += 0x28;
    *(u16 *)(p + 0x16) -= 1;
    if (*(s16 *)(p + 0x16) <= 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
    if ((c->unk_14 & 0x8000) != 0)
    {
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
    }
}

/* The 0x212 spawn for the ACCELERATED flare: allocate the node, arm the
   payload's +0x16 counter at 0x1A, install this unit's func_b31f_80172DFC
   (the accelerated mover step, just above) at the node's +0x10, hand it to
   func_8004491C/D_80045340, put 0x40 in the slot's +0x10 and 6 in its +0x6
   and raise 0xC in its flags, copy the caller's mover and jitter its +0x2,
   +0x6 and +0xA halfwords by the three parameters, seed the payload's
   +0x58..+0x60 velocities with `rand() - 0x8000' twice and
   `rand() - 0x40000' once, then -- through a re-read of n->unk_0C -- 0x400
   as both scale halves, 0x16 over +0xC..+0xE, 0x7DCF in +0x12, 0x100 raised
   in the flags and the record registered with func_8003DB94 against
   D_800DE870.  90 words, 0 differing, FIRST COMPILE.

   The skeleton is func_b31f_80170DCC in this file (53 words): same
   allocation, same `r->unk_10'/`unk_06'/`unk_14 |= 0xC' prologue, same
   two-`r' shape with the second read before the scale pair.  dngtwin's
   carved lead (func_s59_80024DD4, 0.741) was not needed.

   ARITY FROM THE LISTING: $a0..$a3 are all copied to callee-saved registers
   in the prologue, so four parameters -- a mover to copy from and the three
   halfword offsets added into the copy.  They are `s32': nothing
   sign-extends them, so they are not narrow.

   THE THIRD VELOCITY IS `- 0x40000', NOT `+ 0xFFFC0000'.  The additive hex
   form would make the whole expression unsigned (no `int' holds it); the
   subtraction gives the same `lui $v1, 0xFFFC' / `addu' and keeps it signed.

   Nothing in this body was measured against an alternative, so nothing in it
   is claimed to be load-bearing.  In particular the three mover copies as
   struct field assignments carry func_b31f_80170AEC's 11-row
   MEM_IN_STRUCT_P fact and were not re-priced here.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80172F44(UnkVec *b, s32 x, s32 y, s32 z)
{
    UnkNode *n;
    u8 *q;
    UnkVec *m;
    UnkSlot *r;

    n = func_8003FC64(0x212);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        *(s16 *)(q + 0x16) = 0x1A;
        n->unk_10 = (u32)func_b31f_80172DFC;
        func_8004491C(n, (u32)D_80045340);
        r = (UnkSlot *)n->unk_0C;
        r->unk_10 = 0x40;
        r->unk_06 = 6;
        r->unk_14 |= 0xC;
        m = n->unk_08;
        m->unk_00 = b->unk_00;
        m->unk_04 = b->unk_04;
        m->unk_08 = b->unk_08;
        *(s16 *)((u8 *)m + 0x2) = *(u16 *)((u8 *)m + 0x2) + x;
        *(s16 *)((u8 *)m + 0x6) = *(u16 *)((u8 *)m + 0x6) + y;
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)((u8 *)m + 0xA) + z;
        *(s32 *)(q + 0x58) = rand() - 0x8000;
        *(s32 *)(q + 0x5C) = rand() - 0x8000;
        *(s32 *)(q + 0x60) = rand() - 0x40000;
        r = (UnkSlot *)n->unk_0C;
        r->unk_1E = 0x400;
        r->unk_1C = 0x400;
        r->unk_0C[2] = 0x16;
        r->unk_0C[1] = 0x16;
        r->unk_0C[0] = 0x16;
        r->unk_12 = 0x7DCF;
        r->unk_14 |= 0x100;
        func_8003DB94(r, D_800DE870, 0);
    }
}

/* 0x18 bytes of this bank's own rodata, between its jump tables,
   read by func_b31f_80171168. Spelled as BYTES because that is all the
   reference witnesses, and `const' because without it the array
   goes to .data and the linker puts it outside this segment's
   declared .rodata. */
const u8 D_b31f_8016A87C[] = {
    0x00,
    0xF5,
    0x00,
    0xF5,
    0x01,
    0xF5,
    0x0B,
    0xF5,
    0xF5,
    0xFD,
    0x08,
    0xF8,
    0x00,
    0xF2,
    0x08,
    0xF2,
    0xF8,
    0xF5,
    0xFD,
    0xEB,
    0xFF,
    0xF4,
    0xFA,
    0x08,
};

/* 0x20 bytes of this bank's own rodata, between its jump tables,
   read by func_b31f_80171A10, func_b31f_801730AC. Spelled as BYTES because that is all the
   reference witnesses, and `const' because without it the array
   goes to .data and the linker puts it outside this segment's
   declared .rodata. */
const u8 D_b31f_8016A894[] = {
    0x01,
    0x00,
    0x00,
    0x00,
    0x01,
    0x00,
    0x01,
    0x00,
    0x00,
    0x00,
    0x01,
    0x00,
    0xFF,
    0xFF,
    0x01,
    0x00,
    0xFF,
    0xFF,
    0x00,
    0x00,
    0xFF,
    0xFF,
    0xFF,
    0xFF,
    0x00,
    0x00,
    0xFF,
    0xFF,
    0x01,
    0x00,
    0xFF,
    0xFF,
};

/* 849/849 words, 0 differing. Landed 2026-12-01 from 849w/9 aligned. TWO
   changes, and NEITHER is visible as a missing operation -- the body was
   already word-exact and multiset-correct, so both are placement only.

   1. THE COUNTER INCREMENT GOES AFTER THE CALL, AT ALL FOUR SITES. The
      sparkle loop appears four times (cases 10, 11, 15, 16) as
          i = 0; do { f(...); i += 1; } while (i < 0x14);
      Written with `i += 1' FIRST, each site emits `andi $v0,$v0,0xFF ;
      lh $a1,0x2A($s3) ; ori $a3,$v0,0x80' where the target has the `ori'
      before the `lh' -- one displaced word per site, two aligndiff rows each,
      eight of the nine. `i' is in no argument and is read nowhere else in the
      loop, so the swap cannot change the call count (20), the arguments, or
      the exit value of `i': it only moves the increment out from between the
      `andi' and the `ori' that feed $a3. The park's standing proposal was to
      "fold the lh into $a1" and that was the wrong lever on a correct
      diagnosis.

   2. CASE 9 NEEDS ITS OWN POINTER LOCAL, AND IT MEASURED WORSE UNTIL (1) WAS
      IN. The read is `(f + *(s16 *)(p + 0xB4) * 2)[1]' off a FRESH `u8 *f',
      not the bare symbol: with a symbol base gcc folds the `+1' into the
      `%lo' addend and loads at displacement 0, where the target keeps the
      addend at 0 and puts 1 in the displacement (`lbu $a0, 0x1($v0)').
      Case 10 does the same read through `q' and is correct, so the asymmetry
      is the base, not the arm. THIS SPELLING WAS MEASURED AND RETIRED AT
      849/19 against the 13-row body and is 849/0 here -- re-measure a retired
      spelling after the allocation moves, which (1) does in four blocks.
      Reusing `q' instead of a fresh `f' is 849/15, and `q = sym + i*2' with
      `q[1]' is 849/14; the index form `sym[i*2 + 1]' is inert at 849/1.

   NOTE FOR ANYONE MOVING RODATA IN THIS UNIT: this function owns
   jtbl_b31f_8016A8B4, 21 entries at .rodata offset 0x8C, which is 4 mod 8.
   The Makefile runs tools/decomp/jtbl_align.py over this object for that
   reason; without it the link is +0x10 while every per-function measurement
   still reads 0. aligndiff, ovlverify AND landgate all pass on the padded
   build -- only `make containers' sees it. */
void func_b31f_801730AC(u8 *p, UnkVec *b, u8 *c)
{
    UnkDngB31fName32 t;
    u8 *g;
    u8 *e;
    s32 a;
    s32 h;
    s32 i;
    s16 k;
    u8 *q;
    u8 *f;
    s32 v;
    s32 w;

    t = *(UnkDngB31fName32 *)D_b31f_8016A894;
    g = D_b31f_80174CE0 + 0x20;
    func_800478B8(c);
    switch (p[0x9A])
    {
    case 0:
        h = *(u16 *)(p + 0x96);
        w = h + 1;
        *(u16 *)(p + 0x96) = w;
        if ((s16)h >= 0x1E)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0xFFF80000;
        }
        break;
    case 1:
        b->unk_00 += b->unk_0C;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x28)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 3:
        *(u16 *)(c + 0x14) &= 0xFF7F;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
        }
        break;
    case 5:
        *(u8 **)(c + 0x2C) = D_b31f_80174C8C;
        func_80047784(c, D_b31f_80174C8C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        func_800A56E0(0x801);
        *(s16 *)(p + 0x96) = 0;
        p[0x9A] += 1;
        break;
    case 6:
        if (*(u16 *)(c + 0x14) & 0x6000)
        {
            p[0xB6] = 0;
            *(u16 *)(g + 0x88) = *(u16 *)((u8 *)b + 0xA);
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
                func_b31f_80172B00(p, b, c);
            }
        }
        break;
    case 7:
        *(u16 *)((u8 *)b + 0xA) -= 8;
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x4)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            b->unk_0C = 0;
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0xA2) = 0;
            *(s16 *)(p + 0x92) = -0x20;
        }
        break;
    case 9:
        h = *(u16 *)(p + 0x96);
        w = h + 1;
        *(u16 *)(p + 0x96) = w;
        if ((s16)h >= 0x7)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            b->unk_0C = 0xFFF80000;
            *(s16 *)(p + 0xB4) = 5;
            *(s16 *)(p + 0x96) = 0x10;
            f = D_b31f_80174C94;
            a = (f + *(s16 *)(p + 0xB4) * 2)[1];
            a &= 7;
            e = t.bb;
            e += a * 4;
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            a <<= 9;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            *(s16 *)(g + 0x2A) = a;
        }
        break;
    case 10:
        if (*(s16 *)(p + 0x96) <= 0)
        {
            q = D_b31f_80174C94;
            *(s16 *)(p + 0x96) = q[*(s16 *)(p + 0xB4) * 2] * 4 + 1;
            a = (q + *(s16 *)(p + 0xB4) * 2)[1];
            a &= 7;
            e = t.bb;
            e += a * 4;
            v = *(s16 *)e;
            *(s16 *)((u8 *)b + 0xE) = v << 4;
            *(s16 *)((u8 *)b + 0x12) = *(u16 *)(e + 2) << 4;
            if ((a << 9) == *(s16 *)(g + 0x2A))
            {
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
                *(u16 *)(p + 0x96) -= 1;
            }
            *(s16 *)(g + 0x2A) = a << 9;
            if (((q + *(s16 *)(p + 0xB4) * 2)[1] & 0xF8) == 0xF8)
            {
                *(s16 *)(p + 0x96) = 0x13;
                p[0x9A] += 1;
                b->unk_00 += b->unk_0C;
                b->unk_04 += b->unk_10;
            }
            *(u16 *)(p + 0xB4) += 1;
        }
        else
        {
            b->unk_00 += b->unk_0C;
            b->unk_04 += b->unk_10;
        }
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
                i += 1;
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        break;
    case 11:
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 0);
                i += 1;
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x2E;
            p[0x9A] += 1;
            if (*(u8 **)(c + 0x2C) != D_b31f_80174C64)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174C64;
                func_80047784(c, D_b31f_80174C64[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            }
        }
        break;
    case 12:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            *(s16 *)(p + 0x96) = 0x6;
            if (*(s16 *)(g + 0x2A) < 0x800)
            {
                *(u16 *)(g + 0x2A) += 0x200;
            }
            else
            {
                *(s16 *)(p + 0x96) = 0;
                p[0x9A] += 1;
            }
        }
        if (*(s16 *)(p + 0x96) == 0x28)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0x1E)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x1D)
        {
            *(s16 *)(g + 0x2A) = 0x200;
        }
        if (*(s16 *)(p + 0x96) == 0x12)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        if (*(s16 *)(p + 0x96) == 0x11)
        {
            *(s16 *)(g + 0x2A) = 0xE00;
        }
        if (*(s16 *)(p + 0x96) == 0xA)
        {
            *(s16 *)(g + 0x2A) = 0;
        }
        break;
    case 8:
    case 13:
        do
        {
            *(s32 *)(p + 0xA0) += func_800644B8((s16)(*(u16 *)(p + 0x9E))++ * 85) << 4;
        } while (0);
        *(u16 *)((u8 *)b + 0xA) = (*(u16 *)(g + 0x88) + *(u16 *)(p + 0x92)) - *(u16 *)(p + 0xA2);
        break;
    case 14:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 15:
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
                i += 1;
            } while (i < 0x14);
        }
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x19)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = -0x10;
            *(s16 *)((u8 *)b + 0x12) = 0;
        }
        break;
    case 16:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0xA)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0xE) = 4;
            *(s16 *)((u8 *)b + 0x12) = 0;
            func_b31f_80172CC8(b, -0x50, 0, -0x10, 0);
            func_b31f_80172CC8(b, -0x28, 0, -0x8, 0);
            func_b31f_80172CC8(b, -0x1C, 0, -0x1E, 0);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        if (*(s16 *)(p + 0x96) == 0x8)
        {
            func_b31f_80172CC8(b, -0x30, 0, -0xA, 1);
            func_b31f_80172CC8(b, -0x18, 0, -0x18, 1);
            func_b31f_80172CC8(b, 0, 0, -0x10, 1);
            func_800419EC(6, 0xC);
            func_800A56E0(0x601);
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s8 *)(c + 0x4) == 5)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174C6C;
            func_80047784(c, D_b31f_80174C6C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x706);
            i = 0;
            do
            {
                func_b31f_80171A10(p - 0x20, *(s16 *)(g + 0x2A), 0x8080FF, (rand() & 0xFF) | 0x80, 1);
                i += 1;
            } while (i < 0x14);
        }
        break;
    case 17:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) < 0xE)
        {
            if ((*(s16 *)(p + 0x96) & 1) == 0)
            {
                *(u16 *)(g + 0x2A) += 0x200;
                if (*(s16 *)(g + 0x2A) >= 0x1000)
                {
                    *(u16 *)(g + 0x2A) -= 0x1000;
                }
            }
        }
        b->unk_00 += b->unk_0C;
        b->unk_04 += b->unk_10;
        if (*(s16 *)((u8 *)b + 0xA) < *(s16 *)(g + 0x88))
        {
            *(u16 *)((u8 *)b + 0xA) += 0x6;
        }
        if (*(s16 *)(p + 0x96) >= 0x13)
        {
            *(s16 *)(p + 0x96) = 0;
            p[0x9A] += 1;
            *(s16 *)((u8 *)b + 0x12) = 0;
            *(s16 *)((u8 *)b + 0xE) = 0;
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 18:
        *(u16 *)(p + 0x96) += 1;
        if (*(s16 *)(p + 0x96) >= 0x3C)
        {
            *(s16 *)(p + 0x96) = 0x4;
            p[0x9A] += 1;
            func_b31f_80172A14_3(p, b, (UnkSlot *)c);
            *(u8 **)(c + 0x2C) = D_b31f_80174C7C;
            func_80047784(c, D_b31f_80174C7C[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
            func_800A56E0(0x800);
        }
        if ((*(u16 *)(p + 0x96) & 3) == 1)
        {
            func_b31f_80172F44(b, -0x10, 0, -0x4);
            func_b31f_80172F44(b, 0xC, 0, -0xC);
        }
        break;
    case 19:
        *(u16 *)(p + 0x96) -= 1;
        if (*(s16 *)(p + 0x96) <= 0)
        {
            p[0x9A] += 1;
            *(u8 **)(c + 0x2C) = D_b31f_80174C84;
            func_80047784(c, D_b31f_80174C84[((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    case 20:
        func_b31f_80170C3C();
        break;
    }
    if (D_b31f_80174CE0 != NULL)
    {
        k = ((D_80083228 + *(s16 *)(g + 0x2A) + 0x100) >> 9) & 7;
        if (*(s16 *)(p + 0x94) != k)
        {
            func_80047738(c, (*(u8 **)(c + 0x2C))[k], *(s8 *)(c + 0x4));
            *(s16 *)(p + 0x94) = k;
        }
        if (D_8006CCF8[k])
        {
            *(u16 *)(c + 0x14) |= 0x1;
        }
        else
        {
            *(u16 *)(c + 0x14) &= 0xFFFE;
        }
    }
}

/* Increment a byte of the 0x8001360C table. 7 words, 0 differing.
   Constant address, not a declared symbol -- see func_b31f_80173E0C above;
   the declared-symbol form is 8 words / 1 aligned difference. */
void func_b31f_80173DF0(s32 i)
{
    ((u8 *)0x8001360C)[i] += 1;
}

/* Store a byte into the 0x8001360C table. 4 words, 0 differing.
   THE ADDRESS IS A CONSTANT, NOT A DECLARED SYMBOL, and that is the whole
   function: `extern u8 D_8001360C[];' with `D_8001360C[i] = v;' is 5 words /
   1 aligned difference -- an extra `addiu $v0, $v0, %lo' materialising the
   address, where the constant form leaves the low half in the store's
   displacement. `ovlverify --raw' is 0 differing on the constant form, so the
   bytes are identical and only the relocation count differs; 0x8001360C is
   outside the loaded image, so splat's `%hi(D_8001360C)' is its own inference
   and not evidence of a declaration. Same fact on func_b31f_80173DF0 and
   func_b31f_80173E1C below.
   The `v' parameter is `s32': unobservable here (the `sb' truncates) but
   forced on func_b31f_80173E1C, so it is spelled the same way in all three.
   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80173E0C(s32 i, s32 v)
{
    ((u8 *)0x8001360C)[i] = v;
}

/* Does a byte of the 0x8001360C table differ from v? 7 words, 0 differing.
   `xor' + `sltu $v0, $zero, $v0' is the `!='.
   THE SECOND PARAMETER MUST BE `s32', NOT `u8': declared `u8' it is 7 words /
   1 aligned difference, an `andi $a1, $a1, 0xff' truncation standing where
   the target has the `lbu's load-delay `nop'. Constant address as in
   func_b31f_80173E0C above. */
s32 func_b31f_80173E1C(s32 i, s32 v)
{
    return ((u8 *)0x8001360C)[i] != v;
}

/* The six-digit counter at 0x80013610: read the two bytes as a big-endian
   16-bit value, and when the flag argument is zero and the value is under
   0x270F bump the low byte (carrying into the high byte at 0xFF) and write
   both back. 19 words, 0 differing. Its twin func_b31f_80173E84 below is the
   same body on 0x80013612 and lands on the identical spelling.

   TWO FACTS, both measured from this body at 0:

   1. `v' MUST BE DECLARED `u16' AND THE BOUND WRITTEN UNSIGNED. As
      `u32 v' with `return v & 0xFFFF;' this is 19 words / 1 aligned
      difference: combine proves the OR of two `lbu' results cannot exceed
      0xFFFF and deletes the mask, leaving a `move' where the target has
      `andi $v0, $a2, 0xFFFF'. A `u16' local is a HImode pseudo whose return
      needs a zero-extension combine cannot elide. The `u' on `0x270Fu` is
      then required to keep `sltiu' rather than `slti', since a `u16'
      promotes to signed `int'.
   2. THE CONSTANT BASE IS RE-STATED IN THE STORE BLOCK. One
      `g = (u8 *)0x80010000' covering both blocks is 18 words -- one short --
      because a single pseudo live across the join needs only one `lui`,
      while the target has two (the one at 0x80173E70 plus reorg's copy of it
      in the `beqz's delay slot at 0x80173E58). cse commons a `high` only
      within the block it reaches, so re-stating the base in the store block
      is what produces the second one. Measured and NOT distinguishable:
      re-assigning `g' and declaring a second local `h' are both 19 / 0, so
      the target does not say which the source had.
   `hi' and `lo' are `u32': as `u8' they cost an `andi $v1, $a1, 0xff'.
   No jump table and no rodata of its own -- the listing opens at `glabel'. */
s32 func_b31f_80173E38(s32 flag)
{
    u8 *g;
    u8 *h;
    u32 hi;
    u32 lo;
    u16 v;

    g = (u8 *)0x80010000;
    hi = g[0x3610];
    lo = g[0x3611];
    v = lo | (hi << 8);
    if (flag == 0)
    {
        if (v < 0x270Fu)
        {
            if (lo < 0xFF)
            {
                lo += 1;
            }
            else
            {
                lo = 0;
                hi += 1;
            }
        }
        h = (u8 *)0x80010000;
        h[0x3611] = lo;
        h[0x3610] = hi;
    }
    return v;
}

/* The same counter body as func_b31f_80173E38 above, on 0x80013612 instead of
   0x80013610 -- the two listings differ only in those displacements. Read that
   comment for the `u16 v' and re-stated-base facts; both were priced there and
   this body lands on the identical spelling. 19 words, 0 differing. */
s32 func_b31f_80173E84(s32 flag)
{
    u8 *g;
    u8 *h;
    u32 hi;
    u32 lo;
    u16 v;

    g = (u8 *)0x80010000;
    hi = g[0x3612];
    lo = g[0x3613];
    v = lo | (hi << 8);
    if (flag == 0)
    {
        if (v < 0x270Fu)
        {
            if (lo < 0xFF)
            {
                lo += 1;
            }
            else
            {
                lo = 0;
                hi += 1;
            }
        }
        h = (u8 *)0x80010000;
        h[0x3613] = lo;
        h[0x3612] = hi;
    }
    return v;
}

/* func_b31f_8016E264's body on D_b31f_80174CD8 instead of D_b31f_80174704.
   39 words, 0 differing, FIRST COMPILE. The two listings are word-for-word
   identical apart from that one %lo and the branch label, so both of
   8016E264's priced facts -- the inline 0x300/0x3000 pick and the NULL store
   last -- were taken from there and not re-measured here.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80173ED0(void)
{
    u8 *p;
    u8 *c;

    if (D_b31f_80174CD8 != NULL)
    {
        p = D_b31f_80174CD8 + 0x20;
        c = *(u8 **)(D_b31f_80174CD8 + 0xC);
        func_800A32A4(p);
        func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(p + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_8009A028(p);
        *(u16 *)(p - 0x2) |= 0x8000;
        D_800814A0 |= 0x8000;
        D_b31f_80174CD8 = NULL;
    }
}

/* The bank's THIRD 0x112 actor spawner, parked in D_b31f_80174CE0: a 0x112
   node off D_80083498 with the table-owning func_b31f_801730AC as its +0x10
   driver, 0x18 in the payload's +0x13 state and its +0x9A/+0x96 cleared,
   the mover's +0xA copied from the +0xA of whatever D_80083498 + 0x8 points
   at, the slot's +0x24/+0x25 cell offset +9/-9 from D_80082E80's and dressed
   from this bank's D_b31f_80174C84 table, handed to func_800A9C18, armed at
   0x800 facing with 1 in the payload's +0xB6, re-dressed through
   func_80047784, given 0x1000 scale halves, reported through func_8009A3D0
   and func_8009A028, marked with 0x80000000, run once through this unit's
   func_b31f_80172A14, published in D_b31f_80174CE0 and finished with
   `r->unk_14 |= 0x80' and func_800A152C(0x18, 1).  99 words, 0 differing.

   TWO STATEMENT POSITIONS, BOTH MEASURED:
   | spelling                                               | words | aligned |
   | as written below                                       |   99  |    0    |
   | the +0x2C dress BETWEEN the +0x24 and +0x25 stores     |   99  |    7    |
   | the +0x2C dress BEFORE the +0x24 store                 |   99  |   12    |
   | the +0x10 driver install before the +0x9A/+0x96 clears |   99  |   13    |
   | `r' read before the mover's +0xA store                 |   99  |   17    |
   | the mover's +0xA store after the +0x24 store           |  101  |   28    |
   THE SLOT DRESS COMES AFTER BOTH CELL BYTES.  Written between them -- the
   order func_b31f_8016F160 and func_b31f_80171594 in this file both use --
   the `lbu' of D_80082E80's +0x25 and the func_800A9C18 third-argument copy
   each land one slot late, 7 rows.  Two bodies in this unit want opposite
   answers for the same three statements, so "what the rest of the unit
   does" is not evidence here.
   THE +0x10 DRIVER INSTALL IS THE LAST STATEMENT BEFORE func_8004491C,
   which is what puts its `sw $v0, 0x10($s2)' in the `jal's delay slot.

   MEASURED AND FREE, so NOT the reason this lands: D_80082E80 read through
   a pointer local instead of twice off the symbol (99/0 -- cse commons the
   address either way); `9 + load' and `-9 + load' instead of `load + 9' and
   `load - 9' (99/0); `D_80083498' passed to func_8003FD64 inline with `g'
   assigned after (99/0 -- the symbol still ends up in a callee-saved
   register because it is read again after the call).

   ARITY OF func_b31f_80172A14: the landed definition in this file takes TWO
   parameters and this call sets $a0, $a1 AND $a2, with $a2 dead after the
   call and computed only for it.  It is therefore called with THREE here,
   through a unit-local alias declaration
   (`func_b31f_80172A14_3 ... __asm__("func_b31f_80172A14")') so the landed
   definition and its other callers are untouched.

   The dress index is the unit's idiom with cse folding the +0x2A store of
   0x800 into it, so the listing's `+ 0x900' is not a source constant.

   No jump table and no rodata of its own -- the listing opens at `glabel'. */
void func_b31f_80173F6C(void)
{
    UnkNode *n;
    UnkVec *m;
    UnkSlot *r;
    u8 *q;
    u8 *g;

    g = D_80083498;
    n = func_8003FD64(0x112, g);
    if (n != NULL)
    {
        q = (u8 *)n + 0x20;
        q[0x13] = 0x18;
        q[0x9A] = 0;
        *(s16 *)(q + 0x96) = 0;
        n->unk_10 = (u32)func_b31f_801730AC;
        func_8004491C(n, (u32)D_80045340);
        m = n->unk_08;
        *(s16 *)((u8 *)m + 0xA) = *(u16 *)(*(u8 **)(g + 0x8) + 0xA);
        r = (UnkSlot *)n->unk_0C;
        *((u8 *)r + 0x24) = D_80082E80[0x24] + 9;
        *((u8 *)r + 0x25) = D_80082E80[0x25] - 9;
        *(u8 **)((u8 *)r + 0x2C) = D_b31f_80174C84;
        func_800A9C18(n, m, r, 0);
        q[0xB6] = 1;
        *(s16 *)(q + 0x2A) = 0x800;
        func_80047784((u8 *)r, (*(u8 **)((u8 *)r + 0x2C))[((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7], 0);
        r->unk_1E = 0x1000;
        r->unk_1C = 0x1000;
        func_8009A3D0(((u8 *)r)[0x24], ((u8 *)r)[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
        func_8009A028(q);
        n->unk_10 |= 0x80000000;
        func_b31f_80172A14_3(q, m, r);
        D_b31f_80174CE0 = (u8 *)n;
        r->unk_14 |= 0x80;
        func_800A152C(0x18, 1);
    }
}

/* The four-state drift handler for this bank's actor: state 0 re-dresses the
   slot from D_b31f_80174A7C if it is not already on it, raises bit 3 of the
   payload's +0x98, drops 0x8000000 from the mover record's +0x1C, arms the
   +0x9E countdown at 5 and clears the +0xA4 drift; state 1 takes the drift
   back out of +0x90, recomputes it as
   `-func_800644B8(countdown * 409) << 10', puts it back in and spends one
   frame, and when the countdown goes negative zeroes +0x90, clears bit 3,
   raises 0x8000000 back in +0x1C and advances; state 2 waits for that
   0x8000000 and then clears bit 3, zeroes the view's +0xC/+0x10/+0x14 and
   republishes the slot's cell through func_800A2B04; state 3 re-dresses from
   D_b31f_80174A2C.  STATE 0 FALLS THROUGH INTO 1 AND 1 INTO 2.
   138 words, 0 differing, FIRST COMPILE.

   THREE MEASURED FACTS:
   | spelling                                               | words | aligned |
   | as written below                                       |  138  |    0    |
   | case 0 with `break' instead of falling through         |  139  |   24    |
   | case 1 with `break' instead of falling through         |  131  |   30    |
   | the view's three zero stores written +0x14 first       |  138  |    4    |
   Both fall-throughs are load-bearing and they fail in OPPOSITE directions:
   breaking case 0 makes the body a word LONGER (its tail can no longer run
   on into state 1's drift arithmetic), while breaking case 1 makes it SEVEN
   words shorter (state 2's whole gate stops being reachable from it, so
   jump.c folds the arm into the exit).
   The three zero stores are ONE CHAINED ASSIGNMENT with the inner lvalue
   FIRST (`b->unk_0C = b->unk_10 = b->unk_14 = 0'), which gives the target's
   descending +0x14, +0x10, +0xC order.

   The `* 409' is the plain constant, not the `sll'/`addu'/`sll' chain the
   listing shows -- func_b31f_8016D6F0's comment in this file already records
   the same `-func_800644B8(step * 409) << 10' drift with the shift of 10, so
   that spelling is carried rather than re-measured here.
   The two re-dress sites name their table THREE times each (the compare, the
   store and the index) and cse materialises each address once; no pointer
   local is involved, which is func_b31f_8016DCC8's recorded reading.

   No jump table and no rodata of its own -- the listing opens at `glabel',
   and the four-case dispatch is a COMPARE TREE (four case nodes is under
   gcc 2.7.2's `case_values_threshold'). */
void func_b31f_801740F8(u8 *p, UnkVec *b, u8 *c, u8 *d)
{
    switch (p[0x9B])
    {
    case 0:
        if (*(u8 **)(c + 0x2C) != D_b31f_80174A7C)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174A7C;
            func_80047784(c, D_b31f_80174A7C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        *(u16 *)(p + 0x98) |= 8;
        *(s32 *)(d + 0x1C) &= ~0x8000000;
        *(s16 *)(p + 0x9E) = 5;
        *(s32 *)(p + 0xA4) = 0;
        p[0x9B] += 1;
        /* fall through */
    case 1:
        *(s32 *)(p + 0x90) -= *(s32 *)(p + 0xA4);
        if (*(s16 *)(p + 0x9E) != 0)
        {
            *(s32 *)(p + 0xA4) = -func_800644B8(*(s16 *)(p + 0x9E) * 409) << 10;
        }
        *(s32 *)(p + 0x90) += *(s32 *)(p + 0xA4);
        *(u16 *)(p + 0x9E) -= 1;
        if (*(s16 *)(p + 0x9E) < 0)
        {
            *(s32 *)(p + 0x90) = 0;
            *(u16 *)(p + 0x98) &= 0xFFF7;
            *(s32 *)(d + 0x1C) |= 0x8000000;
            p[0x9B] += 1;
        }
        /* fall through */
    case 2:
        if ((*(s32 *)(d + 0x1C) & 0x8000000) != 0)
        {
            *(u16 *)(p + 0x98) &= 0xFFF7;
            b->unk_0C = b->unk_10 = b->unk_14 = 0;
            func_800A2B04(b, c[0x24], c[0x25]);
            p[0x9B] += 1;
        }
        break;
    case 3:
        if (*(u8 **)(c + 0x2C) != D_b31f_80174A2C)
        {
            *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
            func_80047784(c, D_b31f_80174A2C[((D_80083228 + *(s16 *)(d + 0x2A) + 0x100) >> 9) & 7], 0);
        }
        break;
    }
}

s32 func_b31f_80174320(u8 *p, UnkVec *b, u8 *c)
{
    u8 k;
    s32 v;
    u8 *q;

    q = p;
    if ((*(u16 *)(c + 0x14) & 0x40) != 0)
    {
        return 0;
    }
    if (D_b31f_80174AB4 == 0)
    {
        return 0;
    }
    k = ((u8 *)D_b31f_80174AB4)[1];
    v = k;
    if (v == 0)
    {
        *(s16 *)(q + 0xB2) = 0;
    }
    else
    {
        if (((u8 *)D_b31f_80174AB4)[0] < ++D_b31f_80174AB8)
        {
            D_b31f_80174AB4 += 2;
            D_b31f_80174AB8 = 0;
            q[0x9B] = 0;
        }
        *(s16 *)(q + 0x2A) = (k & 7) << 9;
        *(u16 *)(q + 0x46) |= 0x8000;
        switch (v & 0xF8)
        {
        case 8:
            func_b31f_8016FCE4(q, b, c, q);
            return 0;
        case 0xC0:
            q[0x9B] = 0;
        case 0xC8:
            func_b31f_801740F8(p, b, c, q);
            break;
        case 0x10:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A2C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A2C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A2C), 0);
            }
            break;
        case 0xF8:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174AA4)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174AA4;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174AA4), 0);
            }
            break;
        case 0xF0:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174AAC)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174AAC;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174AAC), 0);
            }
            break;
        case 0xE8:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A9C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A9C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A9C), 0);
                func_b31f_80171594(c[0x24], c[0x25], *(s16 *)((u8 *)b + 0xA));
                func_800A152C(0x15, 1);
            }
            break;
        case 0xD8:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A9C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A9C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A9C), 0);
                *(u16 *)(c + 0x14) |= 0x800;
            }
            break;
        case 0xD0:
            *(u16 *)(c + 0x14) &= 0x800;
            if (*(u16 *)(c + 0x14) != 0)
            {
                *(u16 *)(c + 0x14) = 0;
            }
            break;
        case 0xE0:
            if (*(u8 **)(c + 0x2C) != D_b31f_80174A7C)
            {
                *(u8 **)(c + 0x2C) = D_b31f_80174A7C;
                func_80047784(c, *(u8 *)((((D_80083228 + *(s16 *)(q + 0x2A) + 0x100) >> 9) & 7) + (s32)D_b31f_80174A7C), 0);
                func_b31f_801724D4();
                func_8009A3D0(c[0x24], c[0x25], (*(s32 *)(q + 0x1C) & 0x2000) ? 0x300 : 0x3000);
            }
            break;
        }
    }
    func_800A9A0C(q);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/ovl_dng_b31f", func_b31f_80174674);
