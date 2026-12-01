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
    // size level, up to 48: the high byte of the effect's magnification at the spawn, stepped with it
    // except where a grow or shrink step is skipped. Sets the height of the work and, from 13 up,
    // whether it harms the player
    UCHAR Level;
    UCHAR unk01[3];     // unknown
    USHORT Timer;       // count down to the next step of Em26_mv00 and Em26_mv03, in frames
    SHORT Base_y;       // position y at set-up, from which the height is counted
    SHORT Base_x;       // position x restored every frame
    SHORT Base_z;       // position z restored every frame
};

#define EM26_FREE(p)    ((EM26_FREE_WORK*)(p)->Free)

#ifdef _EM26_C_

// prototypes

/*
    per-frame routine of the character with id 0x26, which stays at its set-up
    x and z with an effect on its first part. While STOP_ENEMY_MOVE is set it
    does nothing unless Type bit 5 is set. Runs the Routine_0 routine and turns
    the hit offset. At level 13 and above it tests the hit against the player;
    on every frame of contact it starts his damage routine when his Damage_flg
    is 0, and takes 2 from his Life while that is 4 or more. Below level 13 it
    sets Be_flg bits 1 and 6, which take it out of the collisions between works
    and with room objects; weapons can still hit it. Last it restores x and z
    and sets y to the base y less 20 per level above 1 (40 with Type bit 7); y
    points down, so a higher level puts the work higher
 */
static VOID Em26(VOID);

/*
    sets up the character in Routine_0 1: Life 100, the hit size, the first
    frame of motion 0, the shadow, the first part hidden and the base position.
    Of the player's weapon aims only the level one can hit it (blasts do not
    look at the aim). Takes Routine_1 from bits 0-6 of Type, which must be 0-4
    (not checked). Without Type bit 7 it also spawns effect 9. The neck flag it
    disables is the player's; the character's own is cleared
 */
static VOID Em26_Init(VOID);

/*
    runs the move routine of Routine_1 and draws the shadow at y -1800, whatever
    the floor of the work
 */
static VOID Em26_Move(VOID);

/*
    move routine of Type 0-2: starts at level 40 and spawns the effect. Then,
    each time the timer runs out with the level 8 to 47, it grows the effect,
    raises the level by 1 and resumes the effect in the next frame. When it
    runs out with the level below 8, it goes to step 3, which does nothing; a
    hit reaction puts the routine back at step 1. At level 48 nothing follows,
    and the timer wraps round to 0xFFFF and counts on
 */
static VOID Em26_mv00(VOID);

/*
    move routine of Type 3 and 4: as Em26_mv00 from level 44, but below level 8
    the level still rises, without the effect's grow step
 */
static VOID Em26_mv03(VOID);

/*
    damage routine, also run for Routine_0 3 and 4: runs the damage routine of
    Routine_1, which is then the number the hit stored there
 */
static VOID Em26_Damage(VOID);

/*
    damage of numbers 21-40: clears Damage_flg and goes straight back to step 1
    of the move routine of the work's Type, leaving level and effect as they are
 */
static VOID Em26_dm00(VOID);

/*
    hit reaction, one step per frame, with Damage_flg keeping further hits off
    until the end. First it runs the effect's shrink step if the level is 8 or
    more. If the level is below 8 as this hit arrives, and bits 0-6 of Type are
    below 3, it sets the room flag ROOM_EVENT_29 plus that number. Then it
    lowers the level by 1 while it is 2 or more. It resumes the effect in the
    next frame, and in the one after returns to step 1 of the move routine of
    the work's Type
 */
static VOID Em26_dm01(VOID);

/*
    switches the effect of the character (id 8 for Type 0 and 3, 0x10 for 1, 2
    and 4, by bits 0-6; other values do nothing) to routine 0x23 (Esp_23), which
    takes 0x100, one level, from its magnification each time it runs
 */
static VOID Em26_esp_shrink(VOID);

/*
    as Em26_esp_shrink with routine 0x22 (Esp_22), which adds 0x100 to the
    magnification each time it runs
 */
static VOID Em26_esp_grow(VOID);

/*
    as Em26_esp_shrink with routine 0x12 (Esp_12), which stretches the sprite
    scale back and forth and leaves the magnification alone. Then starts the
    timer at a random 16 to 79
 */
static VOID Em26_esp_resume(VOID);

/*
    spawns the effect of the character on its first part, id 8 for Type 0 and
    3, 0x10 for 1, 2 and 4, as effect type 3 with the level as the high byte of
    the magnification. Then starts the timer at a random 16 to 79
 */
static VOID Em26_esp_set(VOID);

#endif      // _EM26_C_

#endif      // EM26_H
