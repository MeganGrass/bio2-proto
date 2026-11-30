/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM27.H
 */

#ifndef EM27_H
#define EM27_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "STAGE.H"

// the layout of ENEMY_WORK.Free used by the character with id 0x27
struct tagEM27_FREE_WORK
{
    USHORT Sight_flg;   // EM27_SIGHT_SEE_PL
    USHORT Oba_hit;     // result of the hit test against the player; not read
    USHORT Pl_dist;     // x/z distance to the player
    USHORT Sca_hit;     // result of Sca_ck_hit
    SHORT Work0;        // work: shadow size, sight result, hit test, jump speed, motion frame
    SHORT Work1;        // work of the routines: turn, hit test
    SHORT Atck_wait;    // frames before the next attack
    USHORT Stuck_cnt;   // frames Sca_hit has been set in a row
    UCHAR Jump_flg;     // set while in a jump
    UCHAR Drop_wait;    // frames before Em27_mv03_br may start move 15
    UCHAR At_no;        // index into Em27_at_size_tbl; also raises the jump speeds
    UCHAR unk13;        // when not 0, Em27_dm00 ends in move 9; only cleared
};

#define EM27_FREE(p)    ((EM27_FREE_WORK*)(p)->Free)

#define EM27_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// the body of a branch routine of the moves that leave the ground. While in_air holds, answers a further hit:
// a heavy one goes to damage routine 9, any other only starts the blood effect at the first part. Its
// locals are the offset of that effect and one that is not used
#define EM27_AIR_HIT_BR(in_air) \
    { \
        VECTOR esp_ofs; \
        VECTOR unused; \
 \
        if ((in_air) && (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)) \
        { \
            if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY) \
            { \
                G.pEm->Timer0 = 0; \
                G.pEm->Routine_0 = 2; \
                G.pEm->Routine_1 = 9; \
                G.pEm->Routine_2 = 3; \
                G.pEm->Routine_3 = 0; \
            } \
            else \
            { \
                G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT; \
                esp_ofs = Em27_esp_ofs[1][0]; \
                Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs); \
            } \
        } \
    }

#ifdef _EM27_C_

// prototypes

/*
    per-frame routine of the character with id 0x27. Unless STOP_ENEMY_MOVE or
    Sc_id bit 5 is set, runs the Routine_0 routine and the collision work.
    Without Sc_id bit 6 it stores a size from the hit size and the height above
    the ground in unk04 and unk06 of the shadow work, then draws the shadow
 */
static VOID Em27(VOID);

/*
    sets up the character in move 0, or move 1 with Sc_id bit 0: life from
    Em_life_tbl, model scale 0x1B33, or (Sc_id bits 0-3 plus 10) tenths with
    bit 6, hit size, shadow, and part 18 hung on part 1
 */
static VOID Em27_Init(VOID);

/*
    updates the sight flag and the distance to the player, runs the branch and
    move routines of Routine_1, sets the attack flags and counts the timers
 */
static VOID Em27_Move(VOID);

/*
    move 0 branch: when no attack wait runs, starts move 3 for a seen player
    within 5000, move 4 within 6000 while the player is in his weapon routine,
    or move 3 within 3000
 */
static VOID Em27_mv00_br(VOID);

/*
    move 0: waits with motion 22 for 59 to 314 frames, then starts move 3
 */
static VOID Em27_mv00(VOID);

/*
    move 1 branch: as Em27_mv00_br, without the attack wait, always starting
    move 2
 */
static VOID Em27_mv01_br(VOID);

/*
    move 1: as Em27_mv00 with motion 0, then starts move 2
 */
static VOID Em27_mv01(VOID);

/*
    move 2 branch: empty
 */
static VOID Em27_mv02_br(VOID);

/*
    move 2: plays motion 3, 2 or 1 by Routine_3, holding foot 0 of the first
    group in place, then starts move 3 or 4
 */
static VOID Em27_mv02(VOID);

/*
    move 3 branch: when the player is not being hit and is ahead within 3000,
    and no attack wait runs, starts move 5; move 15 instead when the turn to
    him is not negative, he is ahead within 2500 and there is no wall and no
    drop wait. Else, with Routine_3 not 0, starts this move over with motion 5
    for a seen player (within 3000 while he is being hit, else within 6000);
    starts move 4 for a seen player farther than 6000 who is not being hit
 */
static VOID Em27_mv03_br(VOID);

/*
    move 3: walks toward the player with motion 5 or 4, holding a foot in place
 */
static VOID Em27_mv03(VOID);

/*
    move 4 branch: starts move 3 while a seen player is being hit, move 6 when
    he is ahead within 4000 and no attack wait runs. With At_no not 0, starts
    move 7 toward a floor entry of type 0x10 ahead (type 0x20 only while the
    player is not seen). Else starts move 7 when there is no wall, the seen
    player is ahead and farther than 6000, he does not face the way the
    character does, and either he is in his weapon routine or a random bit is
    set
 */
static VOID Em27_mv04_br(VOID);

/*
    move 4: runs at the player with motion 6 at a random speed
 */
static VOID Em27_mv04(VOID);

/*
    move 5 branch: empty
 */
static VOID Em27_mv05_br(VOID);

/*
    move 5: attack with motion 18; a hit of part 9 on frames 12-15 takes 6
    life, then starts move 3
 */
static VOID Em27_mv05(VOID);

/*
    move 6 branch: empty
 */
static VOID Em27_mv06_br(VOID);

/*
    move 6: attack with motion 19; a hit of part 6 or 10 on frames 21-24 and
    33-34 takes 12 life, then starts move 3, 4 or 5
 */
static VOID Em27_mv06(VOID);

/*
    move 7 branch: empty
 */
static VOID Em27_mv07_br(VOID);

/*
    move 7: leaps with motion 20; with Routine_3 not 0 toward the side stored
    in unk09F, onto floor 1. A DAMAGE_FLG_HEAVY hit in the air with Routine_3 0
    sends it to Routine_0 2, damage routine 9. May start move 8 in the air
 */
static VOID Em27_mv07(VOID);

/*
    move 8 branch: empty
 */
static VOID Em27_mv08_br(VOID);

/*
    move 8: leaps with motion 21; when part 6 or 10 reaches the player on
    frames 8-10, takes 600 life and starts his death routine (his Routine_0 6,
    Pldie_Em27). A DAMAGE_FLG_HEAVY hit in step 1 with Routine_3 0 sends the
    character to Routine_0 3, death routine 9
 */
static VOID Em27_mv08(VOID);

/*
    move 9 branch: from step 2 on, answers a hit: with DAMAGE_FLG_HEAVY it goes
    to damage routine 9, else it only spawns the effect
 */
static VOID Em27_mv09_br(VOID);

/*
    move 9: jumps straight up with motion 12 to 2700 above the ground, then
    starts move 12
 */
static VOID Em27_mv09(VOID);

/*
    move 10 branch: as Em27_mv09_br, before step 3
 */
static VOID Em27_mv0a_br(VOID);

/*
    move 10: falls back to the ground with motion 13, then starts move 4
 */
static VOID Em27_mv0a(VOID);

/*
    move 11 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0b_br(VOID);

/*
    move 11: turns toward the player with motion 27, then starts move 12, or
    move 10 when he is not seen or farther than 5000
 */
static VOID Em27_mv0b(VOID);

/*
    move 12 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0c_br(VOID);

/*
    move 12: plays motions 15 and 25 while holding a foot of the second group
    in place, then starts move 13 or 11
 */
static VOID Em27_mv0c(VOID);

/*
    move 13 branch: answers a hit as Em27_mv09_br at any step. On frames 49 and
    0 starts move 14 when the player is ahead within 5000, is not being hit and
    no attack wait runs. On frames 24, 49 and 0 returns to move 12 when he is
    farther than 4000 and not seen, at step 5 on frames 1-25, else at step 2
 */
static VOID Em27_mv0d_br(VOID);

/*
    move 13: crawls toward the player with motion 24 at random speeds
 */
static VOID Em27_mv0d(VOID);

/*
    move 14 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0e_br(VOID);

/*
    move 14: attack while crawling with motion 26; a hit of part 6 or 10 takes
    12 life, then starts move 13
 */
static VOID Em27_mv0e(VOID);

/*
    move 15 branch: answers a hit; with DAMAGE_FLG_HEAVY it drops to the ground
    into damage routine 7
 */
static VOID Em27_mv0f_br(VOID);

/*
    move 15: starts at Ground + 1600 with motion 28. When it reaches the player
    it puts him into his Routine_0 5, plays the grab and goes on in step 1 of
    move 2; else it plays the motion back and returns to move 3
 */
static VOID Em27_mv0f(VOID);

/*
    damage routine: ends a jump, then runs the damage routine of Routine_1
 */
static VOID Em27_Damage(VOID);

/*
    damage: flinches with motion 7, then returns to move 7, or 9 when unk13 is
    set
 */
static VOID Em27_dm00(VOID);

/*
    damage: flinches with motion 8, or 9 when hit from behind, holding a foot,
    then returns to move 7
 */
static VOID Em27_dm01(VOID);

/*
    damage: knocked back with motion 10 or 11, then gets up with motion 16 or
    17 and returns to move 7
 */
static VOID Em27_dm02(VOID);

/*
    death routine: ends a jump, then runs the death routine of Routine_1
 */
static VOID Em27_Die(VOID);

/*
    death: sets the enemy flag of Em_set_flg, plays motion 14, then goes to
    Routine_0 7
 */
static VOID Em27_die00(VOID);

/*
    as Em27_die00 with motion 10 or 11 by the side hit; the last effect is at
    part 3
 */
static VOID Em27_die01(VOID);

/*
    as Em27_die01 while sliding backward, forward when hit from behind
 */
static VOID Em27_die02(VOID);

/*
    scripted routine: runs the scripted routine of Routine_1
 */
static VOID Em27_Scenario(VOID);

/*
    scripted routine 0: empty
 */
static VOID Em27_sce00(VOID);

/*
    scripted routine 1: empty
 */
static VOID Em27_sce01(VOID);

/*
    scripted routine 2: empty
 */
static VOID Em27_sce02(VOID);

/*
    scripted routine 3: empty
 */
static VOID Em27_sce03(VOID);

/*
    dead body: for 91 frames recolours the shadow and widens it, then idles
 */
static VOID Em27_Dead(VOID);

/*
    moves G.pEm in x and z so that part 14 + 3 * Foot_no keeps its world position of
    the last frame, walking its chain of parts. Mode is not used
 */
static VOID Em27_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    as Em27_Foot_set for part 6 + 4 * Foot_no, a chain that hangs on part 1
 */
static VOID Em27_Foot_set2(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldamege_Em27(VOID);

/*
    the player grabbed by the character: plays the sub motion, the release and
    the get-up motions, then returns the player to Routine_0 1
 */
static VOID Em27_pldm00(VOID);

/*
    empty; not called, as Pldamage_Em27_tbl holds only Em27_pldm00
 */
static VOID Em27_pldm01(VOID);

/*
    player death routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldie_Em27(VOID);

/*
    the player's death by the character: effects at part 8, the death motion,
    then the VRAM copies and Routine_0 7
 */
static VOID Em27_pldie00(VOID);

/*
    Routine_0 6: empty
 */
static VOID Em27_routine6(VOID);

#endif      // _EM27_C_

#endif      // EM27_H
