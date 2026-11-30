/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM26.H
 */

#ifndef EM26_H
#define EM26_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// the layout of ENEMY_WORK.Free used by the character with id 0x26
struct tagEM26_FREE_WORK
{
    UCHAR Level;        // level of the effect, up to 48; sets the height of the work
    UCHAR unk01[3];     // unknown
    USHORT Timer;       // frames until the next step of Em26_mv00 and Em26_mv03
    SHORT Base_y;       // position y at set-up, from which the height is counted
    SHORT Base_x;       // position x restored every frame
    SHORT Base_z;       // position z restored every frame
};

#define EM26_FREE(p)    ((EM26_FREE_WORK*)(p)->Free)

#ifdef _EM26_C_

// prototypes

/*
    per-frame routine of the character with id 0x26, skipped while
    STOP_ENEMY_MOVE is set unless Sc_id bit 5 is set: runs the Routine_0
    routine and turns the hit offset. At level 13 and above it tests the hit
    against the player; a contact starts the player's damage routine when his
    Damage_flg is 0 and takes 2 from his Life while it is 4 or more. Below
    that level Be_flg bits 1 and 6 are set. Last it restores x and z from the
    base position and sets y 20 per level above 1 (40 with Sc_id bit 7) above
    the base
 */
static VOID Em26(VOID);

/*
    sets up the character: disables the player's neck turning, starts its
    motion, hides the first part, stores the base position and takes Routine_1
    from bits 0-6 of Sc_id. Without Sc_id bit 7 it also spawns effect 9
 */
static VOID Em26_Init(VOID);

/*
    runs the move routine of Routine_1 and draws the shadow at height -1800
 */
static VOID Em26_Move(VOID);

/*
    starts at level 40 and spawns the effect; then each time the timer runs
    out, raises the level by 1 while it is below 48, and restarts the effect
    in the next frame. Below level 8 it goes to a step that does nothing
 */
static VOID Em26_mv00(VOID);

/*
    as Em26_mv00 from level 44, but below level 8 the level still rises,
    without the effect's grow step
 */
static VOID Em26_mv03(VOID);

/*
    damage routine, also run for Routine_0 3 and 4: runs the damage routine of
    Routine_1
 */
static VOID Em26_Damage(VOID);

/*
    returns to the move routine of Sc_id without any effect
 */
static VOID Em26_dm00(VOID);

/*
    hit reaction: while the level is 8 or more, runs the effect's shrink step.
    When the level is below 8 and bits 0-6 of Sc_id are below 3, sets room flag
    0x1D plus that number. Lowers the level by 1 while it is 2 or more, resumes
    the effect in the next frame and then returns to the move routine of Sc_id
 */
static VOID Em26_dm01(VOID);

/*
    sets routine 0x23 in the effect of the character: id 8 for Sc_id 0 and 3,
    id 0x10 for 1, 2 and 4
 */
static VOID Em26_esp_shrink(VOID);

/*
    as Em26_esp_shrink with routine 0x22
 */
static VOID Em26_esp_grow(VOID);

/*
    as Em26_esp_shrink with routine 0x12, then starts the timer with 16 to 79
    frames
 */
static VOID Em26_esp_resume(VOID);

/*
    spawns the effect of the character at its first part, id 8 for Sc_id 0 and
    3, id 0x10 for 1, 2 and 4, with the level as the high byte of the
    magnification, then starts the timer with 16 to 79 frames
 */
static VOID Em26_esp_set(VOID);

#endif      // _EM26_C_

#endif      // EM26_H
