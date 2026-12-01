/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM2B.H
 */

#ifndef EM2B_H
#define EM2B_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "STAGE.H"

// the layout of ENEMY_WORK.Free used by the character with id 0x2B
struct tagEM2B_FREE_WORK
{
    USHORT Sight_flg;     // EM2B_SIGHT_SEE_PL
    USHORT Oba_hit;       // result of the hit test against the player; not read
    USHORT Pl_dist;       // x/z distance to the player
    USHORT Sca_hit;       // result of Sca_ck_hit
    SHORT Work0;          // work: sight result, first hit test of Em2b_mv0e
    SHORT Work1;          // work: second hit test of Em2b_mv0e
    SHORT Guard_life;     // not 0 while guarding: the life a blocked hit restores. 100: see Em2b_mv07
    SHORT Atck_wait;      // frames before the next attack
    USHORT Stuck_cnt;     // frames Sca_hit has been set in a row; not read
};

#define EM2B_FREE(p)    ((EM2B_FREE_WORK*)(p)->Free)

#define EM2B_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// Type values: where the character is. EM2B_SC_WALL_UP, EM2B_SC_WALL_DOWN and EM2B_SC_CEILING
// are also tested as bits
#define EM2B_SC_FLOOR       0x00    // on the floor
#define EM2B_SC_CAME_DOWN   0x01    // on the floor after climbing down; bars a climb from there
#define EM2B_SC_WALL_UP     0x08    // on a wall, going up
#define EM2B_SC_WALL_DOWN   0x09    // on a wall, going down
#define EM2B_SC_CEILING     0x10    // on the ceiling

// Type values of the scripted appearances and the scripted burst
#define EM2B_SC_APPEAR0     0x40    // Em2b_Init: starts scripted routine 0
#define EM2B_SC_APPEAR1     0x41    // Em2b_Init: starts scripted routine 1
#define EM2B_SC_APPEAR_GO   0x42    // lets the appearance of scripted routines 0 and 1 begin
#define EM2B_SC_BURST       0x43    // Em2b_Init: starts scripted routine 2

// Type bit tests
#define EM2B_SC_WALL        0x08    // on a wall
#define EM2B_SC_NO_CLIMB    0x19    // any bit set: a wall is not climbed from the floor
#define EM2B_SC_PAUSE       0x20    // the character does not run
#define EM2B_SC_SCRIPT      0x40    // Em2b leaves the shadow's unk04 and unk06 alone

// darkens part no of G.pEm: part flag 0x80 with two black colours, which Model_color_plus averages
// into the second and third vertex colour of each polygon
#define EM2B_PARTS_CLEAR_COLOR(no) \
    { \
        PARTS_W* parts = G.pEm->pSin_parts_ptr; \
        parts[no].Be_flg |= 0x80; \
        parts[no].Free.Color.Color1 = 0; \
        parts[no].Free.Color.Color2 = 0; \
    }

#ifdef _EM2B_C_

// prototypes

/*
    per-frame routine of the character with id 0x2B. Unless STOP_ENEMY_MOVE or
    EM2B_SC_PAUSE is set, runs the Routine_0 routine, then pushes the character
    apart from the player and the other enemies and collides it with the room,
    with collision attribute 8 when Type is EM2B_SC_CEILING, else 4. Without
    EM2B_SC_SCRIPT it stores 1000 and 1100 in unk04 and unk06 of the shadow
    work, or 0 in both when the character is above the ground height. Calls
    MulKage for the shadow in every case
 */
static VOID Em2b(VOID);

/*
    sets up the character: starts move 0, or a scripted routine when Type is
    EM2B_SC_APPEAR0, EM2B_SC_APPEAR1 or EM2B_SC_BURST. Poses motion 0, takes Life
    from Em_life_tbl, and sets the hit size and the shadow
 */
static VOID Em2b_Init(VOID);

/*
    updates the sight flag and the distance to the player, then runs the branch
    routine of Routine_1, which may start another move, and the move routine of
    Routine_1. Marks the weapon aims that can hit it: none on a wall or the
    ceiling, where Weapon_at_ck therefore cannot hit it. Counts the attack wait
    and Stuck_cnt
 */
static VOID Em2b_Move(VOID);

/*
    move 0 branch: starts move 2 for a seen player who is not being hit
 */
static VOID Em2b_mv00_br(VOID);

/*
    move 0: waits with motion 0 for 59 to 314 frames, then starts move 1
 */
static VOID Em2b_mv00(VOID);

/*
    move 1 branch: starts move 2 for a seen player ahead within 8000 who is not
    being hit. Else starts the climb of move 11 when the collision entry hit has
    Type bit 2 or 3 and lies within 45 degrees of the heading, and no
    EM2B_SC_NO_CLIMB bit is set
 */
static VOID Em2b_mv01_br(VOID);

/*
    move 1: walks toward the player with motion 1, turning by a random 8 to 39 a
    frame. It also steps forward by a random speed, but Em2b_Foot_set then places
    the work from the planted foot, which cancels that step
 */
static VOID Em2b_mv01(VOID);

/*
    move 2 branch: empty
 */
static VOID Em2b_mv02_br(VOID);

/*
    move 2: the change into and out of the run. Plays motion 2 and starts the run
    (move 3), or, when Routine_3 is not 0, plays it backward and returns to
    move 0
 */
static VOID Em2b_mv02(VOID);

/*
    move 3 branch: does the first of these that applies. The first three need a
    player who is not being hit:
    - no attack wait, he is ahead within 3000, farther than 2500 and has 81 life
      or more: starts move 7 with Guard_life 100, which plays motion 5
    - no attack wait and he is ahead within 1800: starts the attack of move 4
    - he is not seen and farther than 7000: starts move 2 backward
    - otherwise starts the climb of move 11 as Em2b_mv01_br does
 */
static VOID Em2b_mv03_br(VOID);

/*
    move 3: runs at the player with motion 3, turning by up to 64 to 95 a frame,
    a rate picked at random at its start. Em2b_Foot_set moves it by its feet; the
    random Spd_x it stores at the start does not move it
 */
static VOID Em2b_mv03(VOID);

/*
    move 4 branch: empty
 */
static VOID Em2b_mv04_br(VOID);

/*
    move 4: attack with motion 12; makes Type EM2B_SC_FLOOR. From motion frame 10
    on, a player who is not being hit and is ahead within 2200 loses 10 life.
    With less than 50 left, the hold of move 5 starts, or that of move 9 when he
    faces within a quarter turn of the character's heading (Cdir_ck). Otherwise
    his own damage routine 2 starts (knocked back), or 3 (knocked forward) in
    that second case, adding to the damage patches on his texture. After such a
    hit, and after a miss, plays motion 13, waits and returns to move 3 with an attack
    wait of 45
 */
static VOID Em2b_mv04(VOID);

/*
    move 5 branch: empty
 */
static VOID Em2b_mv05_br(VOID);

/*
    move 5: holds the player from the front (his Routine_0 5, Routine_1 0)
    with motions 14 to 16. While motion 15 repeats, Timer0, 100 at its start,
    loses 1 a frame and 100 more for a new pad press (Gacha_ch), so the first
    press frees him: motion 16 lets him go and move 3 follows with an attack wait
    of 60. Without one, the death of move 8 starts on the 51st frame of motion
    15; when his life is below 0 it starts on the first, press or not
 */
static VOID Em2b_mv05(VOID);

/*
    move 8 branch: empty
 */
static VOID Em2b_mv08_br(VOID);

/*
    move 8: starts the player's death routine 0 and plays motion 17; the
    character stays in this move
 */
static VOID Em2b_mv08(VOID);

/*
    move 9 branch: empty
 */
static VOID Em2b_mv09_br(VOID);

/*
    move 9: the hold from behind, as Em2b_mv05 with the player's Routine_1 1
    and motions 18 to 20. The death of move 10 starts on the 51st
    frame of motion 19; his life is not tested
 */
static VOID Em2b_mv09(VOID);

/*
    move 10 branch: empty
 */
static VOID Em2b_mv0a_br(VOID);

/*
    move 10: starts the player's death routine 1 and plays motion 21; the
    character stays in this move
 */
static VOID Em2b_mv0a(VOID);

/*
    move 11 branch: empty
 */
static VOID Em2b_mv0b_br(VOID);

/*
    move 11: climbs one stage with motion 22: from the floor or the ceiling onto
    a wall, or from a wall onto the ceiling or the floor. Entered at step 0 it
    first turns to the wall in unk09F; Em2b_mv0c_br enters at step 2. Hits and
    blasts pass it by while motion 22 plays. At frame 35 the work is given a
    quarter turn about Cdir_z and moved onto the new surface; Type then says
    where it is, and move 1, 12 or 13 starts by that
 */
static VOID Em2b_mv0b(VOID);

/*
    move 12 branch: moves the work 60 to 75 a frame up or down the wall, and
    starts the next stage of move 11 once it is above y -3600 going up, or at y
    -1799 or below going down. These heights do not depend on the floor number
 */
static VOID Em2b_mv0c_br(VOID);

/*
    move 12: motion 1 on the wall
 */
static VOID Em2b_mv0c(VOID);

/*
    move 13 branch: starts the attack of move 14 when the x/z distance to the
    player is below 2000, he is not being hit and no attack wait runs. Else
    starts the climb of move 11 when the collision entry hit has Type bit 2 or 3
    and lies within 45 degrees of straight behind the heading
 */
static VOID Em2b_mv0d_br(VOID);

/*
    move 13: walks on the ceiling with motion 1 at a random speed each frame. It
    moves against its heading, which is where its front points once the climbs
    have given Cdir_z half a turn. Does not turn toward the player
 */
static VOID Em2b_mv0d(VOID);

/*
    move 14 branch: empty
 */
static VOID Em2b_mv0e_br(VOID);

/*
    move 14: attack from the ceiling with motion 23. From motion frame 11 on, a
    player who is not being hit loses 10 life, and the hold of move 15 starts,
    when he is within 800 in both x and z of the point 100 along x from part 3 or
    part 14; height is not tested. Else, at the end of the motion, plays it
    backward, waits and returns to move 13 with an attack wait of 30
 */
static VOID Em2b_mv0e(VOID);

/*
    move 15 branch: empty
 */
static VOID Em2b_mv0f_br(VOID);

/*
    move 15: holds the player from the ceiling (his Routine_0 5, Routine_1 2, or
    3 when Cdir_ck is not 0) with motions 24 to 26, after moving him to the point
    1644 against the character's heading. The hold of motion 25 ends when
    Timer0, which starts at 100 and loses 1 a frame and 8 more for a new pad
    press, falls below 0, or when his life does, which is then set to 0. It does
    not kill him. Returns to move 13 with an attack wait of 30
 */
static VOID Em2b_mv0f(VOID);

/*
    move 6 branch: empty
 */
static VOID Em2b_mv06_br(VOID);

/*
    move 6: guards with motion 6, keeping its life in Guard_life (see
    Em2b_Damage), until the player is more than 0x400 (a quarter turn) off its
    heading or 120 to 135 frames have passed, then starts move 7
 */
static VOID Em2b_mv06(VOID);

/*
    move 7 branch: empty
 */
static VOID Em2b_mv07_br(VOID);

/*
    move 7: when Guard_life is 100 and the player is within 0x400 of the heading,
    plays motion 5 with effect 0x0D002000 at part 0 and sets an attack wait of
    45; otherwise plays motion 4 backward, which ends the guard. Clears
    Guard_life as it starts, so no hit is blocked during it. Then starts move 3.
    Em2b_mv03_br, Em2b_dm00 and Em2b_dm01 store the 100; a life of exactly 100
    kept by move 6 passes the same test
 */
static VOID Em2b_mv07(VOID);

/*
    damage routine. The hit is blocked when all of these hold: Guard_life is not
    0; Em2b_guard_dm_flg has the weapon or blast kind in Routine_1; the hit
    height in Routine_2 is 1 (level, which a blast always stores); and it is not
    from behind. Move 6 then starts again with the life of Guard_life. Else runs
    the damage routine of Routine_1. A hit that takes Life below 0 goes to
    Em2b_Die and is not blocked
 */
static VOID Em2b_Damage(VOID);

/*
    damage: flinches with motion 4, or 7 while guarding; hits pass it by
    meanwhile. Then starts the guard of move 6, or, when it was guarding, move 7
    with Guard_life 100
 */
static VOID Em2b_dm00(VOID);

/*
    damage: flinches with motion 8, or 9 when hit from behind; hits pass it by
    meanwhile. Then starts move 7 with Guard_life 100
 */
static VOID Em2b_dm01(VOID);

/*
    death routine: runs the death routine of Routine_1
 */
static VOID Em2b_Die(VOID);

/*
    death: sets the enemy flag of Em_set_flg and plays motion 8, or 9 when hit
    from behind, up to frame 24, then motion 10 or 11. Ends with an effect and
    goes to the dead body routine, Routine_0 7
 */
static VOID Em2b_die00(VOID);

/*
    scripted routine: runs the scripted routine of Routine_1
 */
static VOID Em2b_Scenario(VOID);

/*
    scripted routine 0, an appearance: takes the character out of the collisions
    between works and with room objects, hides its shadow and parts, and waits
    for Type to become EM2B_SC_APPEAR_GO. Plays motion 28 (29 if Type is
    EM2B_SC_APPEAR1 as it starts), showing the parts on frame 6. On frame 50 the
    collisions and the shadow come back and Type becomes EM2B_SC_FLOOR; at the
    end of the motion starts move 1
 */
static VOID Em2b_sce00(VOID);

/*
    scripted routine 1: as Em2b_sce00, but on frame 33 where that has frame 50
 */
static VOID Em2b_sce01(VOID);

/*
    scripted routine 2, the burst of EM2B_SC_BURST, done in one call: poses the
    last frame of motion 10, spawns eight effects at the parts of a random row of
    Em2b_sce02_parts_tbl, darkens eight parts, makes hits pass it by and goes to
    the dead body routine, Routine_0 7
 */
static VOID Em2b_sce02(VOID);

/*
    scripted routine 3: empty
 */
static VOID Em2b_sce03(VOID);

/*
    dead body: sets Be_flg bits 1 and 6, which take it out of the collisions
    between works and with room objects. For 91 frames gives the shadow the blood
    colour and widens it by 8 a frame, then idles
 */
static VOID Em2b_Dead(VOID);

/*
    keeps a foot planted: places G.pEm in x and z so that part 21 + 3 * Foot_no,
    in the new pose, is where its world matrix still has it from the last frame.
    The new x and z do not depend on any movement already made in this frame.
    Mode is not used
 */
static VOID Em2b_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character, entered in G.pPldamage_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldamege_Em2b(VOID);

/*
    the player held by Em2b_mv05 or Em2b_mv09 (his Routine_1 0 or 1): turns him
    to face away from the character and plays sub motions 0 and 1, or 4 and 5.
    When the character sets step 4, spawns an effect, adds to the damage patches
    on his texture, plays sub motion 2 or 6 and returns him to normal control (Routine_0 1);
    with Routine_1 0 he is then turned half a turn again, to face the character
 */
static VOID Em2b_pldm00(VOID);

/*
    the player held by Em2b_mv0f (his Routine_1 2 or 3): as Em2b_pldm00 with sub
    motions 8 to 10, without turning him or placing him by the motion's null
    point
 */
static VOID Em2b_pldm01(VOID);

/*
    player death routine of the character, entered in G.pPldie_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldie_Em2b(VOID);

/*
    the player's death by Em2b_mv08 (his Routine_1 0), with sub motion 3: his
    part 12 comes off on frame 29 and part 8 on frame 60, when his part 0 is also
    reddened. At the end adds to the damage patches on his texture and goes to
    player routine 7.
    Nothing here sets step 3, which widens his shadow
 */
static VOID Em2b_pldie00(VOID);

/*
    the player's death by Em2b_mv0a (his Routine_1 1): as Em2b_pldie00 with sub
    motion 7, only part 8 coming off, on frame 40
 */
static VOID Em2b_pldie01(VOID);

#endif      // _EM2B_C_

#endif      // EM2B_H
