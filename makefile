## Resident Evil 2 Prototype (1996.11.06)
## Complete Decompilation (MIPS R3000A ASM -> C)
##
## Sony PlayStation (1994)
## PSX.EXE
##
## The build uses make, batch and the C tools in tools\ (each .exe lies beside its source); nothing in it needs Python.
## See tools\link.txt for the link.

## tools\sdkroot.ini defines local PSY-Q SDK paths and DOSBox
## tools\ccps.exe, tools\sdklibbuild.exe and tools\doslink.exe read sdkroot.ini
-include tools/sdkroot.ini
$(foreach v,PSYQ_4_0 PSYQ_3_5 DOSBOX,$(if $($(v)),,$(error $(v) is not set -- add it to tools\sdkroot.ini)))

## location of the custom PSY-Q libraries that setup.bat builds ("make sdklib"). Every other SDK file is used where
## it is installed.
CUSTOM_SDK	=tools\custom-sdk
SHELL		:=C:/Windows/System32/cmd.exe

## The devkitPro make is an MSYS program (MAKE_HOST x86_64-pc-msys). MSYS rewrites a lone "/c" argument into the
## path "C:/" before it starts cmd.exe, so cmd.exe gets no /c switch and runs nothing. "//c" reaches cmd.exe as "/c".
## A native Windows make passes "/c" unchanged.
ifneq ($(findstring msys,$(MAKE_HOST))$(findstring cygwin,$(MAKE_HOST)),)
.SHELLFLAGS	:=//c
else
.SHELLFLAGS	:=/c
endif
PATH		:=$(PSYQ_4_0)\PSYQ;$(PATH)
CC			=tools\ccps.exe
## The main executable and the overlays are linked in one run by PSY-Q 3.5 PSYLINK 2.37 under DOSBox
## (makefile.link, tools\doslink.c).
CPE			=tools\cpe2exe.exe

## makefile.link names files under this directory (@OUT@)
OUT			=OBJ\PSX
EXE_NAME	=PSX.EXE
## first address after the main image: the overlays load here
OVL_ADDR	=80100000
## Each overlay is one unit, Bio2\prog\NAME.C: a stage's unit #includes the sources of its enemies, and TITLE.C
## #includes SELECT.C; an #included source has no compile line of its own. OVL_NAMES lists the enemy sources that no
## stage includes yet: they are compiled and linked by nothing. tools\gen_linkscript.exe requires every other source
## to be included by makefile.link or #included by a source that is.
OVL_NAMES	=

## Commandline ##
CCOPT		=-c
## -Wa,sNAME gives an overlay object its own NAME.* sections, which makefile.link puts in the overlay's group
OVLOPT		=-Wa,s

## tools\ccps.exe compiles with GCC 2.6.3 (tools\gcc-2.6.3-psx); the flags are CCFLAGS below, passed to it in
## CCPS_FLAGS. The code needs -O2: -O1 does not give the original's code.
CCFLAGS		=-O2 -G 0 -membedded-data -Wall -comments-c++

## Project ##
## Catches "forgot to run setup.bat" up front with a clear message, instead of a confusing failure
## deep in the PSYLINK step. Skipped for the "sdklib", "clean" and "checkproj" targets themselves, since none
## needs the custom libraries or the compiler to already exist.
ifeq ($(filter sdklib clean checkproj,$(MAKECMDGOALS)),)
ifeq ($(wildcard tools/gcc-2.6.3-psx/cc1.exe),)
$(error tools\gcc-2.6.3-psx\cc1.exe not found -- run setup.bat once to build the compiler)
endif
ifeq ($(wildcard $(subst \,/,$(CUSTOM_SDK))/LIBSND.LIB),)
$(error $(CUSTOM_SDK)\LIBSND.LIB not found -- run setup.bat once to build the custom PSY-Q libraries)
endif
endif
all: build

## tools\projcheck.exe lists the files that bio2-proto.vcxproj / .filters are missing or list in error and exits
## nonzero if there are any ("make checkproj"). The build runs it first but only prints its report (the leading "-"
## ignores its exit code), so a stale project file never stops a build.
checkproj:
	tools\projcheck.exe

## Every object is recompiled each run. The recipe first deletes the outputs and objects of the last run, so a build
## that stops anywhere leaves no PSX.EXE that looks current and no old object to link.
build:
	-tools\projcheck.exe
	if not exist $(OUT) mkdir $(OUT)
	del /q $(OUT)\*.OBJ $(OUT)\*.EXE $(OUT)\*.CPE $(OUT)\*.MAP $(OUT)\*.SYM $(OUT)\*.BIN $(OUT)\*.s $(OUT)\*.tmp.i $(OUT)\*.LNK $(OUT)\*.LOG $(OUT)\*.CFG 2>nul & if exist $(OUT)\$(EXE_NAME) exit 1
	if exist $(OUT)\fill rmdir /s /q $(OUT)\fill
	mkdir $(OUT)\fill
## tools\gen_serial.exe rewrites Bio2\def\SERIAL.H with the date and time of this build, ahead of every compile
	tools\gen_serial.exe
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ATTACK.C -o$(OUT)\ATTACK.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CD.C -o$(OUT)\CD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CLUT.C -o$(OUT)\CLUT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CONFIG.C -o$(OUT)\CONFIG.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CUT.C -o$(OUT)\CUT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DEBUG.C -o$(OUT)\DEBUG.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DIEDEMO.C -o$(OUT)\DIEDEMO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DOOR.C -o$(OUT)\DOOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SET.C -o$(OUT)\EM_SET.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB.C -o$(OUT)\EM_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB2.C -o$(OUT)\EM_SUB2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP.C -o$(OUT)\ESP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP_R.C -o$(OUT)\ESP_R.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\GAME.C -o$(OUT)\GAME.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\JOINT.C -o$(OUT)\JOINT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\LINE_SCR.C -o$(OUT)\LINE_SCR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MAIN.C -o$(OUT)\MAIN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MD_SUB.C -o$(OUT)\MD_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MEM_CARD.C -o$(OUT)\MEM_CARD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\def\MEM_OVL.C -o$(OUT)\MEM_OVL.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOJIDISP.C -o$(OUT)\MOJIDISP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MONITOR.C -o$(OUT)\MONITOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOVIE.C -o$(OUT)\MOVIE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OBA.C -o$(OUT)\OBA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OM.C -o$(OUT)\OM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OMA.C -o$(OUT)\OMA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PAD.C -o$(OUT)\PAD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PL_SCE.C -o$(OUT)\PL_SCE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PL_WEP.C -o$(OUT)\PL_WEP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PLAYER.C -o$(OUT)\PLAYER.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PSP.C -o$(OUT)\PSP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOM.C -o$(OUT)\ROOM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOT_CK.C -o$(OUT)\ROOT_CK.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SABUN.C -o$(OUT)\SABUN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCA.C -o$(OUT)\SCA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE0.C -o$(OUT)\SCE0.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE1.C -o$(OUT)\SCE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE2.C -o$(OUT)\SCE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE_AT.C -o$(OUT)\SCE_AT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SND.C -o$(OUT)\SND.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_AUTO.C -o$(OUT)\SPL_AUTO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_SCE.C -o$(OUT)\SPL_SCE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\STATUS.C -o$(OUT)\STATUS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB00.C -o$(OUT)\ST_SUB00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB01.C -o$(OUT)\ST_SUB01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB04.C -o$(OUT)\ST_SUB04.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SUB.C -o$(OUT)\SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\TRANS.C -o$(OUT)\TRANS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\VIEW.C -o$(OUT)\VIEW.OBJ
## The hand-written assembly is LF (project source standard); ASPSX 2.56 rejects a bare LF line, so
## tools\lf2crlf.exe makes a CRLF build-only copy first (never written back to the source).
	tools\lf2crlf.exe Bio2\prog\ASM.S $(OUT)\ASM_crlf.s
	aspsx -q -G0 $(OUT)\ASM_crlf.s -o$(OUT)\ASM.OBJ
	tools\lf2crlf.exe Bio2\def\SBSS.S $(OUT)\SBSS_crlf.s
	aspsx -q -G0 $(OUT)\SBSS_crlf.s -o$(OUT)\SBSS.OBJ
## The stand-ins: the commons that hold the .bss no source defines (Bio2\config\bssfill.txt), in two objects,
## because the linker's order of two names of one bucket depends on which object it reads first (makefile.link)
	tools\bssfill.exe gen Bio2\config\bssfill.txt $(OUT)\fill
	aspsx -q -G0 $(OUT)\fill\HOLDA.s -o$(OUT)\fill\HOLDA.OBJ
	aspsx -q -G0 $(OUT)\fill\HOLDZ.s -o$(OUT)\fill\HOLDZ.OBJ
## The ID words: every overlay file starts with its ID. tools\gen_overlay_id.exe writes one NAME_id.s per overlay;
## the object is named NAMEID.OBJ, because the linker takes 8.3 names only
	tools\gen_overlay_id.exe $(OUT)
	aspsx -q -G0 $(OUT)\TITLE_id.s -o$(OUT)\TITLEID.OBJ
	aspsx -q -G0 $(OUT)\STAGE1_id.s -o$(OUT)\STAGE1ID.OBJ
	aspsx -q -G0 $(OUT)\STAGE2_id.s -o$(OUT)\STAGE2ID.OBJ
	aspsx -q -G0 $(OUT)\STAGE3_id.s -o$(OUT)\STAGE3ID.OBJ
	aspsx -q -G0 $(OUT)\STAGE4_id.s -o$(OUT)\STAGE4ID.OBJ
	aspsx -q -G0 $(OUT)\STAGE5_id.s -o$(OUT)\STAGE5ID.OBJ
	aspsx -q -G0 $(OUT)\STAGE6_id.s -o$(OUT)\STAGE6ID.OBJ
## The overlays, one unit each
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)TITLE Bio2\prog\TITLE.C -o$(OUT)\TITLE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE1 Bio2\prog\STAGE1.C -o$(OUT)\STAGE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE2 Bio2\prog\STAGE2.C -o$(OUT)\STAGE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE3 Bio2\prog\STAGE3.C -o$(OUT)\STAGE3.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE4 Bio2\prog\STAGE4.C -o$(OUT)\STAGE4.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE5 Bio2\prog\STAGE5.C -o$(OUT)\STAGE5.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE6 Bio2\prog\STAGE6.C -o$(OUT)\STAGE6.OBJ
## The link of the main executable and the overlays. tools\gen_linkscript.exe resolves makefile.link's placeholders
## into $(OUT)\PSX.LNK, checking it against the sources; tools\doslink.exe runs PSY-Q 3.5's PSYLINK 2.37 under
## DOSBox and fails unless the linker's log reports no error and the outputs, the overlays' .BIN files included, exist;
## tools\bssfill.exe checks that every uninitialised global and stand-in is where bssfill.txt says, that .bss ends
## where it says and that no game object uses a stand-in's name; cpe2exe writes the PS-X EXE header. Nothing is
## patched after the link.
	tools\gen_linkscript.exe $(OUT) -x $(OVL_NAMES)
	tools\doslink.exe $(OUT)
	tools\bssfill.exe check Bio2\config\bssfill.txt $(OUT)\PSX.MAP $(OUT)
	$(CPE) $(OUT)\PSX.CPE $(OUT)\$(EXE_NAME) $(OVL_ADDR)

## Builds the custom PSY-Q libraries into $(CUSTOM_SDK) (tools\sdk_order.txt, tools\sdklibbuild.c) -- run this via
## setup.bat, not as part of a normal build. Needs DOSBox: PSY-Q 3.5's PSYLIB, which moves the members, is a DOS
## program.
sdklib:
	$(if $(word 2,$(PSYQ_3_5)),$(error PSYQ_3_5 in tools\sdkroot.ini may not hold a space: the copies below take the path as it stands))
	if not exist $(CUSTOM_SDK) mkdir $(CUSTOM_SDK)
## LIBSND.LIB is removed first and made by the last step, so a build that stops anywhere leaves none behind,
## and "make" then asks for setup.bat instead of linking against partly built libraries.
	if exist $(CUSTOM_SDK)\LIBSND.LIB del $(CUSTOM_SDK)\LIBSND.LIB
	if not exist $(PSYQ_3_5)\PSX\LIB\LIBSND.LIB echo There is no PSY-Q 3.5 library under PSYQ_3_5 of tools\sdkroot.ini&& exit 1
## The stock libraries whose members tools\sdk_order.txt moves or removes, and no other. LIBSND's copy has another
## name until tools\sdklibbuild.exe has checked it.
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBSPU.LIB $(CUSTOM_SDK)\LIBSPU.LIB
	attrib -R $(CUSTOM_SDK)\LIBSPU.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBSND.LIB $(CUSTOM_SDK)\SNDWORK.LIB
	attrib -R $(CUSTOM_SDK)\SNDWORK.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBETC.LIB $(CUSTOM_SDK)\LIBETC.LIB
	attrib -R $(CUSTOM_SDK)\LIBETC.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBCD.LIB $(CUSTOM_SDK)\LIBCD.LIB
	attrib -R $(CUSTOM_SDK)\LIBCD.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBGTE.LIB $(CUSTOM_SDK)\LIBGTE.LIB
	attrib -R $(CUSTOM_SDK)\LIBGTE.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBGPU.LIB $(CUSTOM_SDK)\LIBGPU.LIB
	attrib -R $(CUSTOM_SDK)\LIBGPU.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBCARD.LIB $(CUSTOM_SDK)\LIBCARD.LIB
	attrib -R $(CUSTOM_SDK)\LIBCARD.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBAPI.LIB $(CUSTOM_SDK)\LIBAPI.LIB
	attrib -R $(CUSTOM_SDK)\LIBAPI.LIB
	copy /Y $(PSYQ_3_5)\PSX\LIB\LIBC.LIB $(CUSTOM_SDK)\LIBC.LIB
	attrib -R $(CUSTOM_SDK)\LIBC.LIB
## tools\sdklibbuild.exe moves the members with PSY-Q 3.5's PSYLIB under DOSBox, checks every library against the
## stock one, writes the stub objects and, last, names SNDWORK.LIB to LIBSND.LIB
	tools\sdklibbuild.exe

rebuild: clean all

clean:
	if exist $(OUT) rmdir /s /q $(OUT)
