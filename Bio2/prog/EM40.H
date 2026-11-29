/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM40.H
 */

#ifndef EM40_H
#define EM40_H

#include "DEF\TYPES.H"

// overlay data, one copy per stage overlay
extern AT_SIZE* Em40_at_size;               // hit size of the character
extern VOID (*Em40_rtn0_tbl[])(VOID);       // by Routine_0
extern VOID (*Em40_think_tbl[])(VOID);      // by Sc_id & 0xF
extern VOID (*Em40_br_tbl[])(VOID);         // by Routine_1
extern VOID (*Em40_mv_tbl[])(VOID);         // by Routine_1
extern VOID (*Em40_br2_tbl[])(VOID);        // by Routine_1
extern VOID (*Em40_mv2_tbl[])(VOID);        // by Routine_1
extern VOID (*Em40_step_tbl[])(VOID);       // by Routine_2, and by Routine_1 in Em40_sce

/*
    per-frame routine of the character with id 0x40: applies falling, searches
    the route to Goal_x / Goal_z (SPL_FREE), runs the Routine_0 routine, then
    the collision, neck, sound and shadow work. While STOP_ENEMY_MOVE or Sc_id
    bit 5 is set, only the shadow is drawn
 */
VOID Em40(VOID);

/*
    sets up the character, with Life -1, and starts its first motion; with Sc_id
    bit 6 set it starts in Routine_0 4, Routine_1 6
 */
VOID Em40_init(VOID);

/*
    looks with Spl_near_em_ck for an enemy within 15000: sets the whole of Sc_id
    to 1 when one is found, else to 0. Takes the point 1500 from the player at
    the angle that gives (1500 when no enemy is found), relative to the player's
    heading, stores it in Goal_x / Goal_z (SPL_FREE) and its distance from the
    character in SPL_DIST, and runs the think routine of Sc_id
 */
VOID Em40_near_ck(VOID);

/*
    runs the br and mv routines of Routine_1
 */
VOID Em40_r1(VOID);

/*
    runs the second br and mv routines of Routine_1
 */
VOID Em40_r1b(VOID);

/*
    runs the step routine of Routine_2
 */
VOID Em40_r2(VOID);

/*
    runs the step routine of Routine_2, as Em40_r2
 */
VOID Em40_r2b(VOID);

/*
    runs the step routine of Routine_1, then holds foot 0 (Sce_flg bit 0) and
    foot 1 (bit 1) in place
 */
VOID Em40_sce(VOID);

#endif      // EM40_H
