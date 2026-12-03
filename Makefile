# Fail on the first error in a pipeline. Without this, `azure shiftjis ... | as`
# reports only the assembler's status, so a crash in the first stage silently
# yields an object assembled from empty input.
SHELL := /bin/bash
.SHELLFLAGS := -o pipefail -c

# The per-unit MASPSXFLAGS override below is a target-specific variable
# assignment, and make treats the first such target as the default goal. Pin
# the goal explicitly so that a bare `make` (and decomp-permuter's import.py,
# which runs `make --dry-run` to recover the compile command) builds
# everything rather than just build/csrc/gprel_12DD4.o.
.DEFAULT_GOAL := all

SLUS = slus_006.14
TOWN = town.bin
MAIN = main.bin
DUNGEON = dungeon.bin

# GNU binutils handles the assemble/link stage: splat emits GNU-syntax asm
# (see include/macro.inc) and a GNU ld script, neither of which ASPSX or
# psylink can consume. Debian/Ubuntu ship binutils-mipsel-linux-gnu; Fedora
# ships binutils-mips64-linux-gnu, which defaults to big-endian mips64 and so
# needs an explicit little-endian/o32 selection.
MIPS_PREFIX ?= $(shell command -v mipsel-linux-gnu-as >/dev/null 2>&1 \
                 && echo mipsel-linux-gnu- || echo mips64-linux-gnu-)
AS      = $(MIPS_PREFIX)as
LD      = $(MIPS_PREFIX)ld
OBJCOPY = $(MIPS_PREFIX)objcopy

ifeq ($(MIPS_PREFIX),mips64-linux-gnu-)
# Verified with binutils 2.46.1: as emits elf32-tradlittlemips/mips:3000 and
# ld supports the elf32ltsmip emulation.
ASFLAGS   += -EL -32
ASFLAGS_C += -EL -32
LDFLAGS   += -m elf32ltsmip
endif

AZURE = uv run azure
CHECK = python tools/check.py

# The game code was built with the cc1psx from the PSY-Q 4.1 runtime disc,
# "cygnus-2.7.2-970404 SN32.3.7.0004" (a Cygnus 2.7.2 snapshot with split
# addresses, patched by SN Systems). PSY-Q 4.0's "2.7.2.SN32.3.7" compiles the
# simple functions identically but cannot emit the hoisted-lui global access
# shape the game uses everywhere; see docs/compiler-version.md. The libraries
# are still 4.0's. aspsx 2.56 and 2.67 emulations both match so far.
# tools/cdkgcc drives a NATIVE build of that same compiler. decompals/old-gcc
# builds SN Systems' own CDK release (cdk-gcc-b18) for --target=mips-sony-psx,
# and its cc1 reports the identical version string, codegen templates and pass
# list, because it is the same compiler -- compiled for Linux instead of run as
# a Windows binary under wine. Measured 2026-11-02: all 40 units in csrc/
# compile to byte-identical assembly and all four containers stay
# byte-identical, and a full rebuild is 4.9s against wine's 8.7s.
#
# The build is reproducible, which is why this is a submodule and a Dockerfile
# rather than a downloaded binary: `make -C vendor/old-gcc VERSION=2.7.2-cdk`
# produces cc1, cpp and gcc BIT-IDENTICAL to that release's own assets
# (sha256 90db2db7.../d8005743.../7a571911...), since the image pins the host
# toolchain at ubuntu:focal.
#
# The wine path is gone entirely: there is no tools/ccpsx and no prefix pool.
# psyq/ is still needed for its HEADERS, which -Ipsyq/include below feeds to
# every unit. Its libraries are NOT needed: they were never a link input (the
# retail library code is already in the containers, carved as asm) and were
# only ever an analysis input for `azure libmatch`/`libscan`, whose results are
# committed -- see docs/twin-block-libcard.md. The .exes are kept as the
# provenance reference the native build was verified against, at the three
# hashes above. tools/validate-psyq.py checks the headers and nothing else.
# See docs/compiler-version.md.
CC             = tools/cdkgcc
ASPSX_VERSION  = 2.56

CFLAGS += -O2 -Iinclude -Ipsyq/include
# decomp-permuter invokes make with PERMUTER=1. include_asm.h compiles its
# INCLUDE_ASM macros away when PERMUTER is defined, so the define has to reach
# the compiler or the permuter's build pulls in assembly it cannot handle.
ifdef PERMUTER
CFLAGS += -DPERMUTER
endif

CFLAGS_G0 := $(CFLAGS) -G0
CFLAGS += -G8
# The DEFAULT flags under a name, so the one overlay unit that wants them --
# main.bin's debug twin at 0x80400000, which is the live overlay's source built
# the other way -- can opt back in past the `ovl_%` -G0 pattern rule below.
# This is NOT a reintroduction of the removed MASPSXFLAGS_G8 escape hatch (see
# the note further down): nothing here changes what -G the hatch changed, it
# just names the resident default so a pattern rule can be stepped around.
CFLAGS_DEFAULT := $(CFLAGS)

# -G8 is the compiler's default and the game uses small-data addressing: 245
# genuine $gp-relative loads/stores in the game's own code, against
# $gp = 0x80080994 (set by crt0 at 0x800339ac, not by the PS-EXE header, whose
# gp0 field is 0). Getting -G wrong mismatches every small-data access.

# maspsx emulates aspsx's behaviour (nop placement, div/rem expansion, the
# mflo/mfhi gap, small-.comm-to-.sbss, $gp small-data access) on top of modern
# binutils. ASPSX 2.56 is one of the versions it models explicitly.
#
# maspsx is a checkout, not a pip package: https://github.com/mkst/maspsx
MASPSX_DIR   ?= vendor/maspsx
MASPSX       ?= python3 $(MASPSX_DIR)/maspsx.py
#
# It reads the assembly on stdin, forwards any flags it does not recognise to
# GNU as, and with --run-assembler invokes as itself (reading from "-").
#   --force-stdin      fail loudly instead of silently falling back to a file
#   -G8                maspsx's own small-data limit; it emits explicit
#                      %gp_rel for symbols it knows are small
#   --use-comm-section put common symbols in .comm, the compiler's behaviour
#
# Do NOT add --dont-force-G0 here. maspsx forces -G0 on GNU as by default and
# that is what the bulk of the game wants, because at a nonzero -G gas emits
# GPREL16 for any symbol whose `.extern SYM,size` gives a size in (0, G] -- and
# cc1psx emits that `.extern` from the declared type, so every small extern
# would go $gp-relative. ASPSX instead expands lui/%hi + %lo for an import.
# Verified, back when tools/ccpsx existed, by assembling the same compiler
# output with the real ASPSX 2.56 via `ccpsx -c`: it produces the lui/%lo pair,
# and so does maspsx once gas is left at -G0. maspsx still emits %gp_rel where it belongs, so nothing is lost.
#
# (An earlier version of this comment said gas "assumes an undefined symbol is
# small data". It does not -- with no `.extern` record at all the access comes
# out absolute. The size record was the whole mechanism, and it is what made
# the per-unit -G8/-G2 escape hatches work before they were removed; see the
# note below.)
MASPSXFLAGS += --aspsx-version=$(ASPSX_VERSION) \
				--force-stdin \
                --run-assembler \
				--gnu-as-path=$(AS) \
                --use-comm-section

MASPSXFLAGS_G0 := $(MASPSXFLAGS) -G0
MASPSXFLAGS += -G8
# As with CFLAGS_DEFAULT above: the default, named, for the 0x80400000 twin.
MASPSXFLAGS_DEFAULT := $(MASPSXFLAGS)

# THERE IS NO LONGER A PER-FILE -G ESCAPE HATCH, and that is the point. Two
# variables used to live here, MASPSXFLAGS_G8 and MASPSXFLAGS_G2, which left
# gas at a nonzero -G for eleven carved `gprel_*` units so that their globals
# would come out $gp-relative. Both are gone as of 2026-11-03: a unit that
# reaches an object $gp-relatively is a unit that DEFINED that object, and a
# file-scope tentative definition says so directly -- cc1psx emits `.comm`,
# maspsx files it under `sbss_entries`, and `_uses_gp` rewrites that unit's
# accesses at the forced -G0 above. Nothing is allocated, because every one of
# these objects is already a GLOBAL dlabel in asm/data/gp_data.data.s and a
# COMMON merges with it. All eleven units converted with .text byte-identical
# and all four containers byte-identical.
#
# The one case a definition cannot cover is an ADDEND access (`SYM+N`), which
# maspsx's `_uses_gp` refuses for a symbol in `comm_symbols`. Those use a bare
# `.size` record inside `.sdata`, which populates `sdata_entries` instead;
# there are exactly two left in the tree, in csrc/unk_264E0.c and
# csrc/gprel_17B7C.c. See docs/addressing-and-translation-units.md.

# The OVERLAYS are built at cc1psx -G0, not the -G8 the resident executable
# uses, and that is a measurement rather than a guess. There are 0 $gp-relative
# refs across ~200K instructions of split overlay code, and there could not be
# any: main.bin's overlay keeps its data at 0x80027E20 and town's and
# dungeon's live at 0x80088760+, all far outside $gp's +/-32K window around
# 0x80080994, so psylink would have rejected a GPREL16 there.
#
# What -G actually changes, measured on set_card_slot (24 words): at -G8
# cc1psx records `.extern SYM,4` and a global access comes out as the
# assembler-expanded `lui $at` + `%lo` pair, giving 26 words; at -G0 cc1psx
# emits its own `%hi`/`%lo` split address into a general register -- the
# hoisted-lui shape -- giving 24. maspsx gets -G0 too, so it makes no
# small-data decisions of its own on a unit that has no small data.
#
# Worth knowing: main.bin's DEBUG TWIN at 0x80400000 is the SAME SOURCE built
# at -G8. One C source reproduces both blocks byte-for-byte (set_card_slot at
# -G0 and its twin func_804008A0 at -G8, 0 differing words each), which gives
# every function in this overlay two independent targets. See
# docs/overlays.md.

# EVERY overlay translation unit is -G0, so this is a PATTERN rule rather than
# one pair of lines per unit. It used to be per-unit, and carving ovl_town into
# three units on 2026-11-03 showed why that is a trap: the two new units
# silently inherited the default (resident) flags, the container came out 0xC0
# bytes long, and the first symptom was a landed 27-word function compiling to
# 29 words -- with cc1psx's own output IDENTICAL in both contexts, because the
# difference was entirely in CFLAGS/MASPSXFLAGS. carve.py printed "the new unit
# needs NO Makefile change", which is true for a resident unit and wrong for an
# overlay one; it now says so.
build/csrc/ovl_%.o: CFLAGS := $(CFLAGS_G0)
build/csrc/ovl_%.o: MASPSXFLAGS := $(MASPSXFLAGS_G0)

# csrc/main/ holds the 0x80020000 overlay's own translation units as they are
# carved out of csrc/ovl_main_80020000.c, and they do NOT match the `ovl_%`
# pattern above, so they need their own. This is the trap the comment above
# describes, one directory over: without these two lines csrc/main/c_server.c
# would silently build at the resident -G8 and the container would come out
# the wrong length.
# `-Icsrc` is for `#include "main.h"`: a quoted include resolves against the
# INCLUDING file's directory first, which is csrc/main/ here, not csrc/.
build/csrc/main/%.o: CFLAGS := $(CFLAGS_G0) -Icsrc
build/csrc/main/%.o: MASPSXFLAGS := $(MASPSXFLAGS_G0)

# csrc/str/ holds the string pools: data-only units, no code, one per pool, each
# placed by a `.rodata` subsegment. THEY ARE -G0 FOR A REASON THAT HAS NOTHING TO
# DO WITH ADDRESSING. At the resident default of -G8 cc1psx puts any object of 8
# bytes or fewer in .sdata, and these pools are full of them -- every name in
# csrc/str/names.c is six bytes of full-width Shift-JIS plus a terminator, and
# options.c has fifteen single characters. Half of each pool would land in
# .sdata and the `.rodata` the linker script asks for would come out short. At
# -G0 every object goes to .rdata and the pool is one contiguous run, which is
# what it is in the ROM. Nothing else about -G can reach these units: they hold
# no code, so there is no access for a $gp-relative shape to apply to.
build/csrc/str/%.o: CFLAGS := $(CFLAGS_G0)
build/csrc/str/%.o: MASPSXFLAGS := $(MASPSXFLAGS_G0)

# csrc/gp_data.c is -G0 for a different reason, and it is the one top-level
# unit that is. It holds slus_006.14's small-data run above _gp -- 287 objects
# in one subsegment -- and that run interleaves objects of 8 bytes and fewer
# with 24 larger ones. At the -G8 the original used, those two groups go to
# .sdata and .data: two sections, which one `.data` subsegment cannot place.
# At -G0 every object goes to .data and the run is contiguous, which is what
# it is in the ROM. The unit holds no code, so -G reaches nothing else in it.
# csrc/game_gp.c, the 60 bytes at _gp itself, is NOT in this rule: every one
# of its objects is 8 bytes or fewer, so it stays -G8 and `.sdata` like the
# original. See the header of each file.
build/csrc/gp_data.o: CFLAGS := $(CFLAGS_G0)
build/csrc/gp_data.o: MASPSXFLAGS := $(MASPSXFLAGS_G0)

# csrc/game_data.c is -G0 for the same reason and one more: the region it
# holds starts 0x16154 below _gp, so a GPREL16 could not reach it even if -G8
# asked for one. It holds no code either.
build/csrc/game_data.o: CFLAGS := $(CFLAGS_G0)
build/csrc/game_data.o: MASPSXFLAGS := $(MASPSXFLAGS_G0)

# THE ONE OVERLAY UNIT THAT IS -G8: main.bin's debug twin at 0x80400000. It is
# the same source as the live overlay built the other way, and -G is the whole
# difference in shape -- at -G8 cc1psx records `.extern SYM,4` and a global
# access comes out as the assembler-expanded `lui $at` + `%lo` pair, which is
# what this block uses, against the hoisted-lui split the live block uses at
# -G0. set_card_slot/func_804008A0 is the pair that shows it: 24 words at -G0,
# 26 at -G8, and the 26 match this block instruction for instruction.
#
# An exact target name beats the `ovl_%` pattern above in GNU make, which is
# the only reason this works as two lines rather than a rewrite of the pattern.
build/csrc/ovl_main_80400000.o: CFLAGS := $(CFLAGS_DEFAULT)
build/csrc/ovl_main_80400000.o: MASPSXFLAGS := $(MASPSXFLAGS_DEFAULT)

# AND IT IS ALSO THE ONE UNIT BUILT BY A DIFFERENT COMPILER. The -G8 above is
# real -- at -G0 this block loses four of its matched functions -- but it was
# never the whole story about the `lui $at` shape. That shape needs a compiler
# WITHOUT split addresses, and 4.1's has them unconditionally
# (`override_options` sets mips_split_addresses from TARGET_GAS && optimize,
# and -mno-gas leaves codegen byte-identical).
#
# PSY-Q 4.0's cc1psx is `2.7.2.SN32.3.7 Build 0001`; 4.1's is
# `cygnus-2.7.2-970404 SN32.3.7.0004`, which is cdk-gcc-b18's version.c
# exactly. So 4.0 is SN's build of FSF 2.7.2 and 4.1 is SN's build of a
# Cygnus snapshot, and every pass that separates the two blocks --
# split addresses and reload_cse_regs -- is a Cygnus/SN addition that FSF
# 2.7.2 does not have. SN never released Build 0001's source, so FSF 2.7.2
# is the closest buildable thing and tools/psx272gcc drives it.
#
# MEASURED 2026-11-11 before switching: 105 of the 106 functions landed under
# the 4.1 compiler stay byte-identical under 2.7.2, the 106th matches once a
# frame-padding DEVICE is deleted, and four such devices come out of the
# source altogether (see csrc/ovl_main_80400000.c's header).
build/csrc/ovl_main_80400000.o: CC := tools/psx272gcc

# AND IT IS THE ONE UNIT WHOSE ASSEMBLER EXPANDS DIVISION. The whole binary
# holds exactly four `div` instructions: two in the live block at 0x80023280
# and 0x800232D4, bare `div`/`mflo`, and two in func_804034D8 at 0x80403500
# and 0x80403578, each followed by the full aspsx check sequence --
# `bnez`/`break 0x7` for the zero divisor and `bne`/`lui 0x8000`/`bne`/
# `break 0x6` for 0x80000000 / -1. maspsx models that as --expand-div, and
# it is off by default because the rest of the game wants it off. The two
# blocks were therefore assembled by different aspsx settings, which is the
# same story as the compiler above: this one came out of the 4.0 SDK.
build/csrc/ovl_main_80400000.o: MASPSXFLAGS += --expand-div

# csrc/main/debug/ holds the DEBUG TWIN's own translation units, carved out of
# csrc/ovl_main_80400000.c on 2026-11-13 -- the same nine units as csrc/main/
# beside it, built the other way. They need EVERY override the parent unit
# has: the -G8 default flags, the 4.0-era compiler, --expand-div and the
# jump-table alignment filter.
#
# THESE FOUR LINES MUST WIN AGAINST `build/csrc/main/%.o` ABOVE, which is -G0
# and which `build/csrc/main/debug/cardbk.o` ALSO matches, with the longer
# stem `debug/cardbk`. GNU make breaks that tie by stem length, so the more
# specific pattern here takes precedence. That is a tie being broken, not an
# exclusive match: MEASURED on the rename, with these lines still saying
# `main_twin`, cardbk.c compiled as `tools/cdkgcc ... -G0`, the wrong compiler
# at the wrong -G, and the only symptom was a wrong-length container. If these
# move, or the directory is renamed again, read the compile line back.
# `-Icsrc` is for `#include "main_twin.h"`: a quoted include resolves against
# the INCLUDING file's directory first, which is csrc/main/debug/ here.
build/csrc/main/debug/%.o: CFLAGS := $(CFLAGS_DEFAULT) -Icsrc
build/csrc/main/debug/%.o: MASPSXFLAGS := $(MASPSXFLAGS_DEFAULT) --expand-div
build/csrc/main/debug/%.o: CC := tools/psx272gcc
build/csrc/main/debug/%.o: ASFILTER := python3 tools/decomp/jtbl_align.py

# AND IT IS THE ONE UNIT WHOSE JUMP TABLE IS NOT 8-ALIGNED. gcc gives every
# jump table `.align 3` (final.c:1518, BIGGEST_ALIGNMENT 64), and for the 4.1
# units that is correct -- csrc/main/c_server.c's table is at rodata offset
# 0x60 behind four bytes of pad at 0x5C, and that pad is in the shipped image.
# This block's table is at 0x8040007C, 4 mod 8, behind 0x7C of c_server.c's
# own rodata, which an 8-aligning toolchain cannot produce. Same story as the
# compiler and --expand-div above: the 4.0 SDK did it differently. The filter
# rewrites that ONE directive and leaves every other `.align` alone; without
# it, 0x269000 needs a third C unit purely to put the table at offset 0 of a
# section. See tools/decomp/jtbl_align.py and docs/owning-data.md SS9.3.
ASFILTER ?= true
build/csrc/ovl_main_80400000.o: ASFILTER := python3 tools/decomp/jtbl_align.py

# AND ONE CARVED DUNGEON UNIT NEEDS IT TOO -- FOR A DIFFERENT REASON THAN THE
# ONE ABOVE, AND THE DIFFERENCE IS THE WHOLE POINT.
#
# jtbl_b31f_8016A8B4 (func_b31f_801730AC, 21 entries) is at 4 mod 8, and it is
# the LAST object in ovl_dng_b31f.c's .rodata: offsets 0x8C..0xDF, with 0x8C of
# the unit's other rodata in front. Landing the function without this filter
# puts gcc's `.align 3' pad at 0x8C, and `make containers' reports
# `dungeon.bin size differs by +0x10' -- +4 in the object, rounded up by the
# overlay's padding.
#
# THE 0x80400000 CASE ABOVE RESTS ON PROVENANCE: that block came out of the 4.0
# SDK, so its compiler demonstrably did not 8-align. THAT ARGUMENT IS NOT
# AVAILABLE HERE -- this is an ordinary 4.1 overlay. Two layouts fit the image
# equally well and it cannot distinguish them:
#   (a) this block's compiler also wrote `.align 2'; or
#   (b) the original translation unit held the table at offset 0 of a section
#       the linker placed at 0x8016A8B4, and the 0x8C in front of it lived in
#       other units.
# Under (b) the 4-mod-8 OFFSET is an artifact of OUR carve -- csrc/ovl_dng_b31f.c
# is 140 bodies in one file and nothing like an original unit -- and the filter
# reproduces by directive a layout the original got from unit boundaries. Under
# (a) it is simply correct. Either way the authoritative gate passes: all four
# containers are byte-identical, which is why this is the fix taken rather than
# splitting 0x8C of rodata into a unit of its own to put the table at offset 0.
# Do NOT cite this as evidence that 4.1 jump tables are 4-aligned; they are not
# (see c_server.c above), and dropping the directive globally breaks three
# containers.
#
# SCOPE AND FAILURE MODE. This rewrites all three of the unit's jump-table
# `.align 3's. The other two are at 0-mod-8 offsets today, where `.align 2' and
# `.align 3' are both no-ops -- confirmed by the byte-identical build, not
# assumed. If a later change shifts one of them onto 4 mod 8 where the image
# does have the pad, this filter removes a pad that belongs there; the symptom
# is a container a few bytes short, which is loud. See docs/owning-data.md SS9.3
# and docs/dungeon-sweep.md.
build/csrc/ovl_dng_b31f.o: ASFILTER := python3 tools/decomp/jtbl_align.py

# Assembling splat's output: keep -G0 here. splat emits %gp_rel relocations
# explicitly, so the assembler must not make its own small-data decisions.
# This is independent of the -G8 used for C above.
ASFLAGS  += -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0
# For C, maspsx supplies the -G value, so leave -G off here.
ASFLAGS_C += -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1

SPLATFILES := $(shell find splat -type f -name '*.yaml')

BINFILES := $(shell find assets -type f -name '*.bin' 2>/dev/null)

# asm/nonmatchings/ holds per-function assembly that C files pull in via
# INCLUDE_ASM. Those files have no macro.inc of their own, so they must not be
# assembled standalone.
#
# EVERY OTHER .s IS SPLAT'S, regenerated on every split and deleted by `clean`.
# There is no hand-owned assembly tree any more: `asrc/` and the `hrodata`
# subsegment type that seeded it went away on 2026-11-14 with the string pools,
# which are C in csrc/str/ now. Hand-owned DATA goes in a C unit placed by a
# dotted `.rodata` subsegment -- docs/owning-data.md SS4.6.
#
# asm/ does not exist in a fresh checkout until the first split, which is what
# the 2>/dev/null covers.
SFILES := $(shell find asm -type f -name '*.s' \
            -not -path 'asm/nonmatchings/*' 2>/dev/null)
CFILES := $(shell find csrc -type f -name '*.c' 2>/dev/null)
OFILES := $(BINFILES:%.bin=build/%.o) $(SFILES:%.s=build/%.o) \
          $(CFILES:%.c=build/%.o)

# Coarse header dependency: the compiler is too old to emit .d files
# conveniently, so rebuild every C object when any header changes. Without
# this, editing include/common.h leaves stale objects behind and the build
# silently keeps using them.
HEADERS := $(wildcard include/*.h) $(wildcard include/*.inc) $(wildcard csrc/*.h)
$(CFILES:%.c=build/%.o): $(HEADERS)

# The compiler itself, built on demand from the vendor/old-gcc submodule. It
# lives under scratch/ rather than build/ because `clean` wipes build/ and a
# Docker rebuild is 20s of churn for something that only changes when the
# submodule pin moves.
CDK_DIR := scratch/cdk-gcc
CDK_CC1 := $(CDK_DIR)/cc1
$(CFILES:%.c=build/%.o): $(CDK_CC1)

$(CDK_CC1):
	$(MAKE) -C vendor/old-gcc VERSION=2.7.2-cdk
	@mkdir -p $(CDK_DIR)
	cp vendor/old-gcc/build-gcc-2.7.2-cdk/* $(CDK_DIR)/

cdk-gcc: $(CDK_CC1)

# The SECOND compiler, FSF gcc 2.7.2 for mips-sony-psx, which stands in for
# PSY-Q 4.0's cc1psx for the 0x80400000 twin only -- see the CC override
# above and tools/psx272gcc's header. Same submodule, same Dockerfile
# machinery, a different VERSION.
PSX272_DIR := scratch/psx272-gcc
PSX272_CC1 := $(PSX272_DIR)/cc1
build/csrc/ovl_main_80400000.o: $(PSX272_CC1)

$(PSX272_CC1):
	$(MAKE) -C vendor/old-gcc VERSION=2.7.2-psx
	@mkdir -p $(PSX272_DIR)
	cp vendor/old-gcc/build-gcc-2.7.2-psx/* $(PSX272_DIR)/

psx272-gcc: $(PSX272_CC1)

.PHONY: all containers clean splat check expected ctx ghidra-syms extract \
        cdk-gcc psx272-gcc

all: build/$(SLUS) build/$(TOWN) build/$(MAIN)

# Every container, not just the two in `all`. main.bin and dungeon.bin are
# 26 MB and 16 MB, so relinking them on every build is not worth it -- but
# their code overlays ARE split now, so there has to be one command that
# proves all four still come out byte-identical.
containers: build/$(SLUS) build/$(TOWN) build/$(MAIN) build/$(DUNGEON)

# TODO: Probably want to use .d files generated from `splat` here
# splat generates the linker script into build/, so it is a real prerequisite
# of every link below -- all four of them. `rm -rf build` otherwise leaves the
# project unlinkable until `make splat` is run again.
build/%.ld: splat/%.yaml
#	uv run, NOT bare `splat split'. make runs under the SYSTEM python, where
#	splat is not installed -- it lives in the project venv. A bare invocation
#	dies with ModuleNotFoundError the moment any splat/*.yaml is edited, and
#	the failure reads as a broken repo rather than a missing interpreter. Cost
#	an hour on 2026-12-02 after a one-line yaml COMMENT made this target stale.
	uv run splat split $<

build/$(SLUS): $(OFILES) build/$(SLUS).ld
	$(LD) $(LDFLAGS) \
		--script=build/$(SLUS).ld \
		--script=splat/$(SLUS)_undefined_funcs_auto.txt \
		--script=splat/$(SLUS)_undefined_syms_auto.txt \
		-Map=build/$(SLUS).map \
		--output=build/$(SLUS).elf
	$(OBJCOPY) -O binary build/$(SLUS).elf build/$(SLUS)
	@echo ""
	@$(CHECK) build/$(SLUS) data/$(SLUS) --yaml splat/$(SLUS).yaml

# town.bin takes one extra, HAND-MAINTAINED linker script. It defines
# func_800A652C, which is an interior address of func_800A64C0 rather than a
# function of its own and so has no defining `glabel` anywhere now that those
# 113 words are landed as one C function -- see the file's own header and
# splat/town.bin_symbol_addrs.txt.
#
# --no-check-sections, 2026-12-02, for the same reason dungeon.bin needs it
# (see that rule's note): this container's tier-2 overlays SHARE RAM BY
# DESIGN. Eight of them load at 0x80016000 and three at 0x80020000, so their
# VMA ranges genuinely overlap -- `section .ovl_town_4360 VMA
# [80019250,8001e94f] overlaps section .ovl_town_12f8 VMA [8001616c,8001ddcf]`
# is the game's own layout, not a mistake. Nothing about the output depends on
# VMA: every section is placed by LMA through splat's AT(..._ROM_START), and
# `objcopy -O binary` lays the file out by LMA. tools/check.py still compares
# the result to data/town/town.bin byte for byte, so the authority is
# unchanged.
build/$(TOWN): $(OFILES) build/$(TOWN).ld splat/$(TOWN)_extra_syms.txt
	$(LD) $(LDFLAGS) --no-check-sections \
		--script=build/$(TOWN).ld \
		--script=splat/$(TOWN)_undefined_funcs_auto.txt \
		--script=splat/$(TOWN)_undefined_syms_auto.txt \
		--script=splat/$(TOWN)_extra_syms.txt \
		--script=splat/common_syms.txt \
		--output=build/$(TOWN).elf
	$(OBJCOPY) -O binary build/$(TOWN).elf build/$(TOWN)
	@echo ""
	@$(CHECK) build/$(TOWN) data/town/$(TOWN) --yaml splat/$(SLUS).yaml

build/$(MAIN): $(OFILES) build/$(MAIN).ld
	$(LD) $(LDFLAGS) \
		--script=build/$(MAIN).ld \
		--script=splat/$(MAIN)_undefined_funcs_auto.txt \
		--script=splat/$(MAIN)_undefined_syms_auto.txt \
		--script=splat/common_syms.txt \
		--output=build/$(MAIN).elf
	$(OBJCOPY) -O binary build/$(MAIN).elf build/$(MAIN)
	@echo ""
	@$(CHECK) build/$(MAIN) data/main/$(MAIN) --yaml splat/$(SLUS).yaml

# --no-check-sections, 2026-11-22. This container's code is 116 objects that
# SHARE RAM BY DESIGN: 47 of them load at 0x80170800 (func_800A0B94's slot 0)
# and 66 at 0x80024000 (func_800A982C's fixed destination), so their VMA ranges
# genuinely overlap and ld's default check is a false alarm -- the same thing
# an OVERLAY block would say, except splat generates the script. The first one
# split tripped it against the preceding `bin` segment, which has no VMA of its
# own and so runs on from the overlay's end across 27 MB.
#
# Nothing about the output depends on VMA: every section is placed by LMA
# through splat's AT(..._ROM_START), and `objcopy -O binary` lays the file out
# by LMA. The authority is unchanged -- tools/check.py still compares the
# result to data/dungeon/dungeon.bin byte for byte.
build/$(DUNGEON): $(OFILES) build/$(DUNGEON).ld splat/$(DUNGEON)_extra_syms.txt
	$(LD) $(LDFLAGS) --no-check-sections \
		--script=build/$(DUNGEON).ld \
		--script=splat/$(DUNGEON)_undefined_funcs_auto.txt \
		--script=splat/$(DUNGEON)_undefined_syms_auto.txt \
		--script=splat/$(DUNGEON)_extra_syms.txt \
		--script=splat/common_syms.txt \
		--output=build/$(DUNGEON).elf
	$(OBJCOPY) -O binary build/$(DUNGEON).elf build/$(DUNGEON)
	@echo ""
	@$(CHECK) build/$(DUNGEON) data/dungeon/$(DUNGEON) --yaml splat/$(SLUS).yaml

build/%.o: %.s
	@mkdir -p $(shell dirname $@)
	$(AS) $(ASFLAGS) -o $@ $<

# C goes compiler -S -> maspsx -> GNU as, so that aspsx's quirks are
# reproduced while still using modern binutils for the actual assembly.
build/%.o: %.c
	@mkdir -p $(shell dirname $@)
	$(CC) $(CFLAGS) -S -o $(@:.o=.s) $<
	$(ASFILTER) $(@:.o=.s)
	$(MASPSX) $(MASPSXFLAGS) $(ASFLAGS_C) -o $@ < $(@:.o=.s)

build/%.o: %.bin
	@mkdir -p $(shell dirname $@)
	$(LD) $(LDFLAGS) --relocatable --format=binary -o $@ $<

# Report where the build diverges from the original, and which subsegment
# owns that offset. A whole-file checksum cannot tell you that.
check: build/$(SLUS)
	@$(CHECK) build/$(SLUS) data/$(SLUS) --yaml splat/$(SLUS).yaml
#	A unit's .text is emitted in FILE ORDER, so the container requires every
#	emitted item -- INCLUDE_ASM or definition -- to be in ascending address
#	order. Nothing checked that until 2026-11-26, and the gap cost a day:
#	parksplice placed a multi-body park's three bodies together as one block,
#	inverting two of them, and the dungeon container came out with 250
#	differing words while THE PARK MEASURED 0, parkcheck --splice was clean,
#	declcheck was clean and make check was clean -- because a per-function
#	comparison is placement-independent and only the container is not.
#
#	It is cheap, needs no build, and is clean across all 176 units and 5,424
#	emitted items, so it runs here where a landing cannot miss it. Ascending
#	order is NECESSARY, not sufficient -- the container is still the authority.
	@uv run python tools/decomp/ordercheck.py | tail -1

# Symbol table for tools/ghidra/ImportAzureSymbols.py.
ghidra-syms:
	python3 tools/ghidra_syms.py

# Regenerate the m2c/decomp-permuter type context from include/*.h.
ctx: ctx.c
ctx.c: $(HEADERS)
	python3 tools/m2ctx.py

# asm-differ's -o mode diffs objects against a known-good copy under
# expected/. Only ever populate it from a build that `make check` passes,
# since it becomes the reference everything is judged against.
expected: check
	rm -rf expected/build
	@mkdir -p expected
	cp -r build expected/build
	@echo "expected/ populated from a byte-identical build"

clean:
	rm -rf asm assets build

# THE WHOLE asm/ TREE is cleared first, not just asm/nonmatchings. splat only
# ADDS files, so every subsegment that is renamed, retyped or deleted leaves
# its old output behind -- and an orphan in asm/ is worse than one in
# asm/nonmatchings, because SFILES globs asm/ (excluding nonmatchings) and the
# orphan is assembled into an object with a full set of duplicate symbol
# definitions. It is only unlinked for as long as no linker script happens to
# name it.
#
# This was not hypothetical. Converting main.bin's 0x80088760 overlay from
# `asm` to `c` on 2026-11-11 orphaned asm/ovl_main_80088760.s, 2,870 lines
# defining all 26 of that overlay's functions; it survived every `make splat`
# that day and was still being assembled hours later.
#
# Clearing asm/ entirely is safe: git tracks nothing in it, `clean` already
# deletes it outright, splat regenerates all of it, and nothing hand-owned
# lives there -- see the SFILES comment above.
# build/asm goes with it, because it mirrors asm/ one-to-one and an orphaned
# OBJECT carries the same duplicate definitions as the source it came from.
# Note this is `build/asm`, never `build`: splat writes the linker scripts
# into build/, so removing the whole directory leaves the project unlinkable
# until the next `make splat` -- see the build/%.ld rule.
splat: $(SPLATFILES)
	rm -rf asm build/asm
	@for SPLATFILE in $(SPLATFILES); do \
		echo "=== $$SPLATFILE === "; \
		uv run splat split $$SPLATFILE; \
	done
#	RESTORE THE RECOVERED LISTINGS. `rm -rf asm' above deletes them and splat
#	does not put them back: they are listings for two symbols splat emits
#	nothing for (a 26668-byte data blob in ovl_dng_lo20's c subsegment, and
#	ovl_dng_b31f's 0x208C-byte table block). Without them NOTHING in either
#	unit can be compiled or measured -- ovlverify dies on the missing file --
#	so an agent handed either unit loses its entire run.
#
#	That has now happened at least twice, most recently because I ran `make
#	splat' twice today for an unrelated experiment and did not re-check.
#	docs/recovered-listings/README.md asks the reader to remember to restore
#	them; remembering is what failed, so the target does it instead.
#
#	asm/ is gitignored, so this is the only thing that keeps them present.
	@for f in docs/recovered-listings/func_*.s; do \
		b=$$(basename $$f .s); \
		case $$b in \
			func_lo20_*) u=ovl_dng_lo20 ;; \
			func_b31f_*) u=ovl_dng_b31f ;; \
			*) echo "   recovered listing $$b has no unit mapping -- SKIPPED"; continue ;; \
		esac; \
		mkdir -p asm/nonmatchings/$$u; \
		cp $$f asm/nonmatchings/$$u/$$b.s; \
		echo "   restored $$u/$$b.s"; \
	done
	@uv run python tools/decomp/lstcheck.py | tail -1

extract:
	$(AZURE) spec spec.yaml
