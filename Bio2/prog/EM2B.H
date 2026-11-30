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
    SHORT Work0;          // work: sight result, hit test of Em2b_mv0e
    SHORT Work1;          // work: second hit test of Em2b_mv0e
    SHORT Guard_life;     // not 0 while guarding: the life a blocked hit restores
    SHORT Atck_wait;      // frames before the next attack
    USHORT Stuck_cnt;     // frames Sca_hit has been set in a row
};

#define EM2B_FREE(p)    ((EM2B_FREE_WORK*)(p)->Free)

#define EM2B_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// Sc_id values: where the character is. EM2B_SC_WALL_UP, EM2B_SC_WALL_DOWN and EM2B_SC_CEILING
// are also tested as bits
#define EM2B_SC_FLOOR       0x00    // on the floor
#define EM2B_SC_CAME_DOWN   0x01    // on the floor after climbing down; no further climb
#define EM2B_SC_WALL_UP     0x08    // on a wall, going up
#define EM2B_SC_WALL_DOWN   0x09    // on a wall, going down
#define EM2B_SC_CEILING     0x10    // on the ceiling

// Sc_id values of the scripted appearances and the scripted burst
#define EM2B_SC_APPEAR0     0x40    // Em2b_Init: starts scripted routine 0
#define EM2B_SC_APPEAR1     0x41    // Em2b_Init: starts scripted routine 1
#define EM2B_SC_APPEAR_GO   0x42    // lets the appearance of scripted routines 0 and 1 begin
#define EM2B_SC_BURST       0x43    // Em2b_Init: starts scripted routine 2

// Sc_id bit tests
#define EM2B_SC_WALL        0x08    // on a wall
#define EM2B_SC_NO_CLIMB    0x19    // any bit set: a wall is not climbed from the floor
#define EM2B_SC_PAUSE       0x20    // the character does not run
#define EM2B_SC_SCRIPT      0x40    // Em2b leaves the shadow's unk04 and unk06 alone

// has part no of G.pEm mix two black colours into its packets; parts points at the body parts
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
    EM2B_SC_PAUSE is set, runs the Routine_0 routine and the collision work, with
    collision attribute 8 on the ceiling, else 4. Without EM2B_SC_SCRIPT it
    stores 1000 and 1100 in unk04 and unk06 of the shadow work, or 0 when the
    character is above the ground height, then draws the shadow
 */
static VOID Em2b(VOID);

/*
    sets up the character: the scripted routine by Sc_id 0x40, 0x41 or 0x43,
    life from Em_life_tbl, hit size and shadow
 */
static VOID Em2b_Init(VOID);

/*
    updates the sight flag and the distance to the player, runs the branch and
    move routines of Routine_1, sets the attack flags and counts the timers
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
    Type bit 2 or 3 and lies ahead, and no EM2B_SC_NO_CLIMB bit is set
 */
static VOID Em2b_mv01_br(VOID);

/*
    move 1: walks toward the player with motion 1 at random speeds
 */
static VOID Em2b_mv01(VOID);

/*
    move 2 branch: empty
 */
static VOID Em2b_mv02_br(VOID);

/*
    move 2: plays motion 2, backward when Routine_3 is not 0, then starts move 3,
    or move 0 when Routine_3 is not 0
 */
static VOID Em2b_mv02(VOID);

/*
    move 3 branch: for a player who is not being hit: with no attack wait, starts
    the guard of move 7 when he is ahead within 3000, farther than 2500 and has
    81 life or more, else move 4 when he is ahead within 1800; starts move 2
    backward when he is not seen and farther than 7000. Else starts the climb of
    move 11 as Em2b_mv01_br does
 */
static VOID Em2b_mv03_br(VOID);

/*
    move 3: runs at the player with motion 3 at a random speed
 */
static VOID Em2b_mv03(VOID);

/*
    move 4 branch: empty
 */
static VOID Em2b_mv04_br(VOID);

/*
    move 4: attack with motion 12. From frame 10 on, a player who is not being
    hit and is ahead within 2200 loses 10 life. With less than 50 left, starts
    the hold of move 5, or of move 9 when Cdir_ck is not 0. Else puts him into
    his Routine_0 2, the general damage routine 2, or 3 when Cdir_ck is not 0,
    plays motion 13 and returns to move 3
 */
static VOID Em2b_mv04(VOID);

/*
    move 5 branch: empty
 */
static VOID Em2b_mv05_br(VOID);

/*
    move 5: holds the player (his Routine_0 5, Routine_1 0) with motions 14 to
    16. Starts move 8 after 51 frames of motion 15 or when his life is below 0.
    Before that, a new pad press (Gacha_ch) takes 100 from Timer0, which starts
    at 100: motion 16 lets him go and move 3 follows
 */
static VOID Em2b_mv05(VOID);

/*
    move 8 branch: empty
 */
static VOID Em2b_mv08_br(VOID);

/*
    move 8: motion 17 while the player runs death routine 0
 */
static VOID Em2b_mv08(VOID);

/*
    move 9 branch: empty
 */
static VOID Em2b_mv09_br(VOID);

/*
    move 9: as Em2b_mv05 with the player's Routine_1 1 and motions 18 to 20.
    Starts move 10 after 51 frames of motion 19; his life is not tested
 */
static VOID Em2b_mv09(VOID);

/*
    move 10 branch: empty
 */
static VOID Em2b_mv0a_br(VOID);

/*
    move 10: motion 21 while the player runs death routine 1
 */
static VOID Em2b_mv0a(VOID);

/*
    move 11 branch: empty
 */
static VOID Em2b_mv0b_br(VOID);

/*
    move 11: turns to the wall, then climbs one stage with motion 22: from the
    floor or the ceiling onto the wall, or from the wall onto the ceiling or the
    floor. Then starts move 1, 12 or 13 by where it is
 */
static VOID Em2b_mv0b(VOID);

/*
    move 12 branch: moves up or down the wall, and starts the second half of
    move 11 near the ceiling or the floor
 */
static VOID Em2b_mv0c_br(VOID);

/*
    move 12: motion 1 on the wall
 */
static VOID Em2b_mv0c(VOID);

/*
    move 13 branch: starts move 14 when the player is within 2000, is not being
    hit and no attack wait runs. Else starts the climb of move 11 when the
    collision entry hit has Type bit 2 or 3 and lies behind
 */
static VOID Em2b_mv0d_br(VOID);

/*
    move 13: walks backward on the ceiling with motion 1 at random speeds
 */
static VOID Em2b_mv0d(VOID);

/*
    move 14 branch: empty
 */
static VOID Em2b_mv0e_br(VOID);

/*
    move 14: attack from the ceiling with motion 23. From frame 11 on, when part
    3 or 14 reaches a player who is not being hit, takes 10 life and starts move
    15. Else, at the end of the motion, plays it back and returns to move 13
 */
static VOID Em2b_mv0e(VOID);

/*
    move 15 branch: empty
 */
static VOID Em2b_mv0f_br(VOID);

/*
    move 15: holds the player from the ceiling (his Routine_0 5, Routine_1 2, or
    3 when Cdir_ck is not 0) with motions 24 to 26. The hold ends when Timer0,
    which loses 1 a frame and 8 more for a new pad press, falls below 0, or when
    his life does, which is then set to 0
 */
static VOID Em2b_mv0f(VOID);

/*
    move 6 branch: empty
 */
static VOID Em2b_mv06_br(VOID);

/*
    move 6: guards with motion 6, keeping its life in Guard_life, until the
    player is more than 0x400 off its heading or 120 to 135 frames have passed,
    then starts move 7
 */
static VOID Em2b_mv06(VOID);

/*
    move 7 branch: empty
 */
static VOID Em2b_mv07_br(VOID);

/*
    move 7: ends the guard with motion 4 played backward, then starts move 3.
    When Guard_life is 100 and the player is within 0x400 of the heading, plays
    motion 5 forward with an effect and sets the attack wait instead. 100 is what
    Em2b_mv03_br and the damage routines store there
 */
static VOID Em2b_mv07(VOID);

/*
    damage routine: while guarding, a hit from the front in a guarded damage
    number with Routine_2 1 is blocked: move 6 starts again with the guard's
    life. Else runs the damage routine of Routine_1
 */
static VOID Em2b_Damage(VOID);

/*
    damage: flinches with motion 4, or 7 while guarding, then starts move 6, or
    move 7 with the guard kept
 */
static VOID Em2b_dm00(VOID);

/*
    damage: flinches with motion 8, or 9 when hit from behind, then starts move 7
 */
static VOID Em2b_dm01(VOID);

/*
    death routine: runs the death routine of Routine_1
 */
static VOID Em2b_Die(VOID);

/*
    death: sets the enemy flag of Em_set_flg and plays motion 8, or 9 when hit
    from behind, up to frame 24, then motion 10 or 11; ends with an effect and
    Routine_0 7
 */
static VOID Em2b_die00(VOID);

/*
    scripted routine: runs the scripted routine of Routine_1
 */
static VOID Em2b_Scenario(VOID);

/*
    scripted appearance: hides the parts, waits for EM2B_SC_APPEAR_GO, plays
    motion 28 or 29 and shows the parts on frame 6; on frame 50 it becomes a
    floor character, and at the end it starts move 1
 */
static VOID Em2b_sce00(VOID);

/*
    as Em2b_sce00, becoming a floor character on frame 33
 */
static VOID Em2b_sce01(VOID);

/*
    scripted burst: eight effects at the parts of one row of
    Em2b_sce02_parts_tbl, eight parts turned black, then Routine_0 7
 */
static VOID Em2b_sce02(VOID);

/*
    scripted routine 3: empty
 */
static VOID Em2b_sce03(VOID);

/*
    dead body: for 91 frames recolours the shadow and widens it, then idles
 */
static VOID Em2b_Dead(VOID);

/*
    moves G.pEm in x and z so that part 21 + 3 * Foot_no keeps its world position
    of the last frame, walking its chain of parts. Mode is not used
 */
static VOID Em2b_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldamege_Em2b(VOID);

/*
    the player held by Em2b_mv05 or Em2b_mv09 (his Routine_1 0 or 1): turns him
    by the character and plays sub motions 0 and 1, or 4 and 5. When the
    character sets step 4, spawns an effect, plays sub motion 2 or 6 and returns
    him to Routine_0 1
 */
static VOID Em2b_pldm00(VOID);

/*
    the player held by Em2b_mv0f (his Routine_1 2 or 3): as Em2b_pldm00 with sub
    motions 8 to 10, without turning him
 */
static VOID Em2b_pldm01(VOID);

/*
    player death routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldie_Em2b(VOID);

/*
    the player's death by Em2b_mv08 (his Routine_1 0): with sub motion 3, his
    parts 12 and 8 come off and his part 0 is recoloured, then the VRAM copies
    and Routine_0 7. Nothing here sets step 3, which widens his shadow
 */
static VOID Em2b_pldie00(VOID);

/*
    the player's death by Em2b_mv0a (his Routine_1 1): as Em2b_pldie00 with sub
    motion 7, only part 8 coming off
 */
static VOID Em2b_pldie01(VOID);

#endif      // _EM2B_C_

#endif      // EM2B_H
