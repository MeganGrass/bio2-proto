/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM24.H
 */

#ifndef EM24_H
#define EM24_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>

// the layout of ENEMY_WORK.Free of the work with id 0x24
struct tagEM24_FREE_WORK
{
    UCHAR Timer;            // call counter of the step routines
    UCHAR unk01[3];         // unknown
    SHORT Pl_dist;          // XZ distance to the player, stored by Em24_Move; not read
};

// the position em24 places its effects at
struct tagEM24_ESP_POS
{
    VECTOR Pos;             // offset given to Esp_call, applied through the matrix of part 0
    ULONG unk10;            // not used
};

#define EM24_FREE(p)    ((EM24_FREE_WORK*)(p)->Free)

#ifdef _EM24_C_

// prototypes

/*
    per-frame routine of the work with id 0x24: runs the Routine_0 routine.
    While STOP_ENEMY_MOVE is set it does so only with Type bit 5 set
 */
static VOID Em24(VOID);

/*
    sets up the work: DAMAGE_FLG_BUSY, speed 120, motion 0, the eight words of
    Free cleared and part 0 hidden; the player's whole Neck_flg is set to
    NECK_FLG_DISABLE. Starts Routine_0 1 with the move routine whose number is
    the work's Type
 */
static VOID Em24_Init(VOID);

/*
    stores the distance to the player, runs the move routine of Routine_1,
    then raises Spd_x by 1 and moves the work by it toward -x. Below x -25000
    the work goes back to x 20000 with speed 225
 */
static VOID Em24_Move(VOID);

/*
    move routine 0: runs the step of Routine_2
 */
static VOID Em24_mv00(VOID);

/*
    on its first call spawns six effects, in two rows of three across z; after
    11 calls goes to the next step
 */
static VOID Em24_mv00_00(VOID);

/*
    as Em24_mv00_00, with 200 less in the y of both rows, other x positions and
    magnification 0x3000 throughout; after 11 calls goes back to step 0
 */
static VOID Em24_mv00_01(VOID);

/*
    move routine 1: runs the step of Routine_2
 */
static VOID Em24_mv01(VOID);

/*
    sweeps effects across a 3 x 3 grid of y 1800, 2400, 3000 and z 0, -600,
    -1200: on calls 0, 3, 6, 9 and 12 it fills the next diagonal, from the
    corner at y 1800, z 0 to the one at y 3000, z -1200, each 200 further along
    x. After 26 calls goes to the next step
 */
static VOID Em24_mv01_00(VOID);

/*
    waits 11 calls, then goes to the next step
 */
static VOID Em24_mv01_01(VOID);

/*
    as Em24_mv01_00, sweeping from z -1200 toward 0, with one effect of call 9
    at y 600, outside the grid; after 26 calls goes to the next step
 */
static VOID Em24_mv01_02(VOID);

/*
    waits 11 calls, then goes back to step 0
 */
static VOID Em24_mv01_03(VOID);

/*
    move routine 2: runs the step of Routine_2
 */
static VOID Em24_mv02(VOID);

/*
    waits 11 calls, then goes to the next step
 */
static VOID Em24_mv02_00(VOID);

/*
    as Em24_mv01_00 over z 0 to +1200, sweeping from z 0, with one effect of
    call 9 at y 600, outside the grid; after 26 calls goes to the next step
 */
static VOID Em24_mv02_01(VOID);

/*
    waits 11 calls, then goes to the next step
 */
static VOID Em24_mv02_02(VOID);

/*
    as Em24_mv02_01, sweeping from z 1200 toward 0, here with one effect of
    call 3 at y 600, outside the grid; after 26 calls goes back to step 0
 */
static VOID Em24_mv02_03(VOID);

/*
    move routine 3: runs the step of Routine_2
 */
static VOID Em24_mv03(VOID);

/*
    as Em24_mv01_00 on a grid of y 1600, 1000, 400 and z 0, -600, -1200, from
    the corner at y 1600, z 0; after 21 calls goes to the next step
 */
static VOID Em24_mv03_00(VOID);

/*
    waits 11 calls, then goes to the next step
 */
static VOID Em24_mv03_01(VOID);

/*
    as Em24_mv03_00, sweeping from z -1200 toward 0; after 21 calls goes to
    the next step
 */
static VOID Em24_mv03_02(VOID);

/*
    waits 11 calls, then goes back to step 0
 */
static VOID Em24_mv03_03(VOID);

/*
    move routine 4: runs the step of Routine_2
 */
static VOID Em24_mv04(VOID);

/*
    waits 21 calls, then goes to the next step
 */
static VOID Em24_mv04_00(VOID);

/*
    as Em24_mv03_00 over z 0 to +1200, sweeping from z 0; after 21 calls goes
    to the next step
 */
static VOID Em24_mv04_01(VOID);

/*
    waits 21 calls, then goes to the next step
 */
static VOID Em24_mv04_02(VOID);

/*
    as Em24_mv04_01, sweeping from z 1200 toward 0; after 21 calls goes back
    to step 0
 */
static VOID Em24_mv04_03(VOID);

/*
    move routines 5 to 11: does nothing
 */
static VOID Em24_mv05(VOID);

/*
    player death routine of the work with id 0x24: runs the step of the
    player's Routine_1
 */
static VOID Pldie_Em24(VOID);

/*
    does nothing
 */
static VOID Em24_pldie00(VOID);

/*
    sets the motion of G.pEm to No, from its first frame and without easing
 */
static VOID Em24_motion_set(UCHAR No);

/*
    sets the offset from part 0 at which Em24_esp_set places the next effect
 */
static VOID Em24_esp_pos_set(SHORT x, SHORT y, SHORT z);

/*
    moves that position by a random step: x by -384 to 381, y by -512 to
    508, z by -256 to 254. Not called
 */
static VOID Em24_esp_pos_rnd(VOID);

/*
    spawns effect 0x0F of this Type, magnification and heading at that offset,
    placed by the world matrix of part 0 of G.pEm
 */
static VOID Em24_esp_set(USHORT Mag, SHORT Dir_y, UCHAR Type);

#endif      // _EM24_C_

#endif      // EM24_H
