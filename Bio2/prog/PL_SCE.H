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

// G.Player.Sce_flg. The bits without a name here:
//   0x0001, 0x0002  Pl_Scenario then holds foot 0, foot 1 in place
//   0x0010          half speed: the routine runs only on calls that find 0x0020 clear
//   0x0020          toggled by every call of Pl_Scenario
//   0x0040          the motion playing routines (Spl_sce00-03, Pl_sce00-03) start without easing
//   0x0080          the same routines play backwards
// For other works, EM_SUB.H names the two bits defined here SCE_FLG_HOLD_STEP and SCE_FLG_DUAL_MOVE
#define PLC_END_LOOP            0x0004      // at the end of the routine start its looping form
#define PLC_TWICE               0x0008      // the motion routines advance the motion a second time

// globals
extern CODE_PTR Plc_rtn_tbl[];  // script routines, by G.Player.Routine_1

// prototypes

/*
    player routine 4, the player under script control (entered through the script
    opcodes Plc_motion, Plc_dest and Plc_gun, and from the end of one of EM21's
    player damage routines): runs the routine of Plc_rtn_tbl that
    G.Player.Routine_1 selects; with Sce_flg bit 0x10 set, only on every other
    call. Then holds foot 0 (Sce_flg bit 0) and foot 1 (bit 1) in place
 */
VOID Pl_Scenario(VOID);

/*
    plays Move_no of the room motion data, backwards when Sce_flg bit 0x80 is set;
    PLC_TWICE advances it a second time in a frame. At its end the motion stops,
    or starts again with PLC_END_LOOP. Not called
 */
VOID Pl_sce00(VOID);

/*
    plays Move_no of pKan_t_ptr / pSeq_t_ptr, with the Sce_flg options of
    Pl_sce00. Not called
 */
VOID Pl_sce01(VOID);

/*
    plays Move_no of the first sub motion data, with the Sce_flg options of
    Pl_sce00. Not called
 */
VOID Pl_sce02(VOID);

/*
    plays Move_no of the second sub motion data, with the Sce_flg options of
    Pl_sce00. Not called
 */
VOID Pl_sce03(VOID);

/*
    script walk to Dest_x, Dest_z (PLC_FORWARD): turns toward it, then walks
    there, with sub motion 5. Within 100 of it, sets room flag Set_flg_no and
    goes to routine 6 (Spl_sce06, standing); with PLC_END_LOOP it stays in this
    routine's walking step instead
 */
VOID Pl_sce04(VOID);

/*
    script run to Dest_x, Dest_z (PLC_RUN): turns with sub motion 5 until the
    direction there is within 0x15E of the heading (4096 = one turn), then runs
    there with sub motion 0 at speed 200. Arrives within 300 and ends as
    Pl_sce04 does, looping as routine 5
 */
VOID Pl_sce05(VOID);

/*
    plays sub motion 1 to its end, then keeps playing sub motion 2. Not called
    (routine 6 of Plc_rtn_tbl is Spl_sce06)
 */
VOID Pl_sce06(VOID);

/*
    script walk backwards (PLC_BACKWARD): walks to Dest_x, Dest_z facing away
    from it, with motion 0 of pKan_t_ptr, until within 100 of it; then sets room
    flag Set_flg_no and goes to routine 6. With PLC_END_LOOP it stays in routine
    7 with Routine_2 2, and goes on walking
 */
VOID Pl_sce07(VOID);

/*
    the slow script walk backwards (PLC_BACKWARD_SLOW): for the player it does
    what Pl_sce07 does, at the same speed, looping as routine 8
 */
VOID Pl_sce08(VOID);

/*
    script turn (PLC_DIR): turns on the spot to face Dest_x, Dest_z, playing sub
    motion 5; then sets room flag Set_flg_no and goes to routine 6. With
    PLC_END_LOOP it goes to routine 9 with Routine_2 2 instead, where this
    routine does nothing
 */
VOID Pl_sce09(VOID);

#endif      // PL_SCE_H
