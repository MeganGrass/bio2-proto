/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SPL_SCE.H
 */

#ifndef SPL_SCE_H
#define SPL_SCE_H

#include "DEF\TYPES.H"

// prototypes

/*
    runs the scripted routine Spl_sce[Routine_1]; with Sce_flg 0x10 set,
    only while Sce_flg 0x20 is clear. Toggles Sce_flg 0x20 on every call, then
    holds foot 0 still (Sce_flg bit 0) and foot 1 (bit 1)
 */
VOID Spl_Scenario(VOID);

/*
    scripted: plays the current motion of the room motion data, backwards with
    Sce_flg 0x80. SCE_FLG_DUAL_MOVE advances it a second time; SCE_FLG_HOLD_STEP
    repeats it
 */
VOID Spl_sce00(VOID);

/*
    scripted: plays a motion as Spl_sce00 does, with the motion data pKan_t_ptr
 */
VOID Spl_sce01(VOID);

/*
    scripted: plays a motion as Spl_sce00 does, with the first sub motion data
 */
VOID Spl_sce02(VOID);

/*
    scripted: plays a motion as Spl_sce00 does, with the second sub motion data
 */
VOID Spl_sce03(VOID);

/*
    scripted: turns toward the destination, then walks to it. While walking,
    stores the result of the check ahead in unk09F (1 a step, 2 a drop) and
    starts routine 0x12 when it is not 0. Within 100 of the destination, sets
    the room flag Set_flg_no and goes to routine 6, or with SCE_FLG_HOLD_STEP to
    routine 4, step 2
 */
VOID Spl_sce04(VOID);

/*
    scripted: goes to the destination as Spl_sce04 does, but running: after the
    turn it plays motion 0 and moves at the running speed, still with the
    walking turn rate. It stores the result of the check ahead in unk09F, starts
    routine 0x16 when that is not 0, arrives within 300 and loops with routine 5
 */
VOID Spl_sce05(VOID);

/*
    scripted: plays motion 1, then motion 2 over and over
 */
VOID Spl_sce06(VOID);

/*
    scripted: walks backward to the destination, keeping its back to it. Within
    100 of it, sets the room flag Set_flg_no and goes to routine 6, or with
    SCE_FLG_HOLD_STEP to routine 7, step 2
 */
VOID Spl_sce07(VOID);

/*
    scripted: does what Spl_sce07 does, with the speed of Subpl_ato2, the walking
    turn rate and routine 8 as the looping end
 */
VOID Spl_sce08(VOID);

/*
    scripted: turns toward the destination. Once it faces it, sets the room flag
    Set_flg_no and goes to routine 6, or with SCE_FLG_HOLD_STEP to routine 9, step 2
 */
VOID Spl_sce09(VOID);

/*
    scripted: plays motion 0x13 once, then goes to routine 11. Holds foot 1 in
    place
 */
VOID Spl_sce_m13(VOID);

/*
    scripted: repeats motion 0x15. Holds foot 1 in place
 */
VOID Spl_sce_m15_loop(VOID);

/*
    scripted: plays motion 0x14 once, then goes to routine 11. Holds foot 1 in
    place
 */
VOID Spl_sce_m14(VOID);

/*
    scripted: plays motion 0x13 once backwards, then goes to routine 6. Holds
    foot 1 in place
 */
VOID Spl_sce_m13_rev(VOID);

/*
    scripted: repeats motion 0x17. Holds foot 1 in place
 */
VOID Spl_sce_m17_loop(VOID);

/*
    scripted: plays motion 0x16 once, then goes to routine 14. Holds foot 1 in
    place
 */
VOID Spl_sce_m16(VOID);

/*
    scripted: repeats motion 0x19. Holds foot 1 in place
 */
VOID Spl_sce_m19_loop(VOID);

/*
    scripted: plays motion 0x18 once, then goes to routine 16. Holds foot 1 in
    place
 */
VOID Spl_sce_m18(VOID);

/*
    scripted: turns until the heading is less than 0x20 above a multiple of
    0x400, then climbs one floor with motion 2 and goes to routine 4 (from
    routine 0x12) or 5. When unk09F is 2, goes to the drop routine 0x18 (from
    routine 0x12) or 0x17 instead of climbing
 */
VOID Spl_sce_climb(VOID);

/*
    scripted: turns until the heading is less than 0x20 above a multiple of
    0x400, then plays motion 0x11 and motion 0x12 until the room flag Set_flg_no
    is set, motion 0x11 backwards, and goes to routine 6
 */
VOID Spl_sce_push(VOID);

/*
    empty scripted routine
 */
VOID Spl_sce_none14(VOID);

/*
    empty scripted routine
 */
VOID Spl_sce_none15(VOID);

/*
    scripted: drops to the floor below with motions 3, 4 and 5, then goes to
    routine 4 (from routine 0x18) or 5
 */
VOID Spl_sce_drop(VOID);

#endif      // SPL_SCE_H
