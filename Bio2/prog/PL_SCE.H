/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PL_SCE.H
 */

#ifndef PL_SCE_H
#define PL_SCE_H

#include "DEF\TYPES.H"

// G.Player.Sce_flg
#define PLC_END_LOOP            0x0004      // at the end of the routine start its looping form
#define PLC_TWICE               0x0008      // the motion routines advance the motion a second time

// globals
extern CODE_PTR Plc_rtn_tbl[];  // script routines, by G.Player.Routine_1

// prototypes

/*
    runs the routine of Plc_rtn_tbl that G.Player.Routine_1 selects; with Sce_flg
    bit 0x10 set, only on every other call (bit 0x20 is toggled by each call).
    Then holds foot 0 (Sce_flg bit 0) and foot 1 (bit 1) in place
 */
VOID Pl_Scenario(VOID);

/*
    plays Move_no of the room motion data, backwards when Sce_flg bit 0x80 is set;
    PLC_TWICE advances it a second time in a frame. At its end the motion stops,
    or starts again with PLC_END_LOOP
 */
VOID Pl_sce00(VOID);

/*
    plays Move_no of pKan_t_ptr / pSeq_t_ptr, with the Sce_flg options of
    Pl_sce00
 */
VOID Pl_sce01(VOID);

/*
    plays Move_no of the first sub motion data, with the Sce_flg options of
    Pl_sce00
 */
VOID Pl_sce02(VOID);

/*
    plays Move_no of the second sub motion data, with the Sce_flg options of
    Pl_sce00
 */
VOID Pl_sce03(VOID);

/*
    turns toward the destination, then walks to it, with sub motion 5. Within
    100 of it, sets room flag Set_flg_no and goes to routine 6; with
    PLC_END_LOOP it goes on in the last step of this routine instead
 */
VOID Pl_sce04(VOID);

/*
    turns toward the destination with sub motion 5; once its direction is within
    0x15E of the heading, goes to it with sub motion 0 at speed 200. Arrives
    within 300 and ends as Pl_sce04 does, looping as routine 5
 */
VOID Pl_sce05(VOID);

/*
    plays sub motion 1 to its end, then keeps playing sub motion 2
 */
VOID Pl_sce06(VOID);

/*
    steps backwards, facing away from the destination point, until within 100 of
    it; then sets room flag Set_flg_no and goes to routine 6. With PLC_END_LOOP
    it stays in routine 7 with Routine_2 2, and goes on stepping
 */
VOID Pl_sce07(VOID);

/*
    does what Pl_sce07 does, looping as routine 8
 */
VOID Pl_sce08(VOID);

/*
    turns toward the destination point; once facing it, sets room flag Set_flg_no
    and goes to routine 6. With PLC_END_LOOP it goes to routine 9 with Routine_2
    2 instead, where this routine does nothing
 */
VOID Pl_sce09(VOID);

#endif      // PL_SCE_H
