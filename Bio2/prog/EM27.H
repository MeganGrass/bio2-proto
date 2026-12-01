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
    USHORT Sca_hit;     // result of Sca_ck_hit; not 0 is the "wall" of the routine docs
    SHORT Work0;        // work: shadow size, sight result, hit test, jump's upward speed, motion frame
    SHORT Work1;        // work of the routines: turn, hit test
    SHORT Atck_wait;    // frames before the next attack
    USHORT Stuck_cnt;   // frames Sca_hit has been set in a row; not read
    UCHAR Jump_flg;     // set from the take-off of a leap or of move 9 until the landing
    UCHAR Drop_wait;    // frames before Em27_mv03_br may start move 15
    UCHAR At_no;        // index into Em27_at_size_tbl, set to 4; raises the leap speeds and, when not 0,
                        // lets Em27_mv04_br leap at floor entries
    UCHAR unk13;        // when not 0, Em27_dm00 ends in move 9; only cleared
};

#define EM27_FREE(p)    ((EM27_FREE_WORK*)(p)->Free)

#define EM27_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// the body of a branch routine of the moves that leave the ground. While in_air holds, it answers
// DAMAGE_FLG_REHIT, which a weapon or blast hit on the busy character sets; such a hit takes no life, and
// DAMAGE_FLG_HEAVY and DAMAGE_FLG_BEHIND then describe it. A heavy one goes to damage routine 9: Timer0 0
// restarts the fall of Em27_Damage, and Em27_Move still runs Em27_mv09 in the same frame, which takes
// Routine_2 from 3 on to 4. Any other only clears DAMAGE_FLG_REHIT and starts the blood effect at the
// first part. The macro's locals are the offset of that effect and one that is not used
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
    Type bit 5 is set, runs the Routine_0 routine, turns the hit offset, pushes
    the character out of the player and then of the other enemies, and collides
    it with the room (Sca_ck_hit). Without Type bit 6 it makes a shadow size,
    the hit radius plus 100 less an eighth of the height above Ground (100 when
    that is negative), and stores it in unk04, and it plus 100 in unk06, of the
    shadow work; MulKage does not read them, so the shadow keeps its size. Draws
    the shadow at Ground in every case
 */
static VOID Em27(VOID);

/*
    sets up the character in move 0, or move 1 with Type bit 0, with the
    player's position as destination, At_no 4, life from Em_life_tbl and a model
    scale (4096 = 1.0) of 0x1B33, about 1.7, or with Type bit 6 of 1.0 plus 0.1
    for each count in Type bits 0-3. Sets the hit size and the shadow, and hangs
    part 18 on part 1
 */
static VOID Em27_Init(VOID);

/*
    updates the sight flag, when the sight check has a result, and the distance
    to the player, then runs the branch routine of Routine_1 and the move
    routine of Routine_1, which the branch may have changed. Marks the weapon
    aims that can hit it: level, and down within 4000; while Jump_flg is set
    only up, within 5000. Counts the timers
 */
static VOID Em27_Move(VOID);

/*
    move 0 branch: when no attack wait runs, the first of these that applies:
    starts move 3 with Routine_3 0 for a seen player within 5000; move 4 within
    6000 while the player is in his weapon routine; move 3 with Routine_3 1
    within 3000
 */
static VOID Em27_mv00_br(VOID);

/*
    move 0: waits with motion 22 for 59 to 314 frames, then starts move 3
 */
static VOID Em27_mv00(VOID);

/*
    move 1 branch: as Em27_mv00_br, without the attack wait, always starting
    move 2, with Routine_3 0, 1 or 2 for the three cases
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
    move 2: plays motion 3, 2 or 1 by Routine_3 0, 1 or 2, holding foot 0 of the
    first group (Em27_Foot_set) in place, then starts move 3 with Routine_3 0,
    move 4, or move 3 with Routine_3 1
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
    move 3: walks toward the player with motion 5, or motion 4 when Routine_3 is
    not 0, turning by a random 6 to 37 a frame. No speed is added: it moves by
    holding a foot in place
 */
static VOID Em27_mv03(VOID);

/*
    move 4 branch: the first of these that applies. Starts move 3 while a seen
    player is being hit. Starts move 6 when he is not being hit, is ahead within
    4000 and no attack wait runs. With At_no not 0, looks for a collision entry
    of its floor within its radius plus 100 whose Type low byte is 0x10, or,
    only while the player is not seen, 0x20; when the direction to it that
    Sca_ck_type stores is within 0x200 of the heading, leaps toward it (move 7
    with Routine_3 1 or 3). Else starts move 7 with Routine_3 0 when there is no
    wall, the seen player is ahead and farther than 6000, he does not face the
    way the character does, and either he is in his weapon routine or a random
    bit is set
 */
static VOID Em27_mv04_br(VOID);

/*
    move 4: runs at the player with motion 6, with a random speed of 180 to 211
    and a turn of 64 to 95 (24 more within 2000), both picked each frame
 */
static VOID Em27_mv04(VOID);

/*
    move 5 branch: empty
 */
static VOID Em27_mv05_br(VOID);

/*
    move 5: attack with motion 18. On motion frames 12-15, a player whose
    Damage_flg is 0 and who is within 1000 in x and z of the point 100 along x
    of part 9 loses 6 life and goes to his damage routine, or to his death
    routine when that leaves it below 0; the hit sets an attack wait of 45. Then
    starts move 3, setting a wait of 20 if none is left
 */
static VOID Em27_mv05(VOID);

/*
    move 6 branch: empty
 */
static VOID Em27_mv06_br(VOID);

/*
    move 6: attack with motion 19. As in Em27_mv05, but on motion frames 21-24
    and 33-34, within 800 in x and z of part 6 or 10, for 12 life, with damage
    routine 4 or 5. At the end, for a player not being hit and ahead within
    4000, it starts move 5, or move 3 while an attack wait runs. Else it starts
    move 4, setting a wait of 20, or move 3 while a wait runs
 */
static VOID Em27_mv06(VOID);

/*
    move 7 branch: empty
 */
static VOID Em27_mv07_br(VOID);

/*
    move 7: leaps with motion 20, taking off on motion frame 10, and after
    landing starts move 4. With Routine_3 not 0 it turns to the direction stored
    in unk09F and takes off exactly that way, with nFloor 1 while in the air, so
    that Sca_ck_hit tests the entries of floor 1; landing sets nFloor 0.
    Routine_3 3 takes off at speed 810. A DAMAGE_FLG_HEAVY hit in the air with
    Routine_3 0 sends it to Routine_0 2, damage routine 9; other hits only start
    the blood effect. On motion frame 19 it starts move 8 when the player's life
    is below 50, he is not being hit and is ahead within 5000, and no attack
    wait runs
 */
static VOID Em27_mv07(VOID);

/*
    move 8 branch: empty
 */
static VOID Em27_mv08_br(VOID);

/*
    move 8: the leap of move 7 goes on, with its Spd_x and Timer0, in motion 21;
    after landing starts move 4. On motion frames 8-10, a player whose
    Damage_flg is 0, within 800 of part 6 or 10, loses 600 life and goes to his
    death routine (his Routine_0 6, Pldie_Em27) whatever life is left. A
    DAMAGE_FLG_HEAVY hit in step 1 with Routine_3 0 sends the character to
    Routine_0 3, death routine 9
 */
static VOID Em27_mv08(VOID);

/*
    move 9 branch: from step 2 on, answers a hit as EM27_AIR_HIT_BR describes
 */
static VOID Em27_mv09_br(VOID);

/*
    move 9: jumps straight up with motion 12, taking off on motion frame 16 with
    the next hit size of Em27_at_size_tbl, to 2700 above the ground, then starts
    move 12. It sets DAMAGE_FLG_BUSY, which moves 11-14 leave set, so hits take
    no life until it is cleared; up to the take-off DAMAGE_FLG_REHIT is set too,
    and weapons and blasts pass over it
 */
static VOID Em27_mv09(VOID);

/*
    move 10 branch: as Em27_mv09_br, before step 3
 */
static VOID Em27_mv0a_br(VOID);

/*
    move 10: falls back to the ground with motion 13, which waits at frame 23
    for the landing. Landing clears Jump_flg and Damage_flg and restores the hit
    size. At the end of the motion it starts move 4
 */
static VOID Em27_mv0a(VOID);

/*
    move 11 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0b_br(VOID);

/*
    move 11: turns toward the player with motion 27, on motion frames 1-7 and
    17-20 by a random 80 to 111. Once he is within that turn of the heading it
    starts move 12, or move 10 when he is not seen or farther than 5000
 */
static VOID Em27_mv0b(VOID);

/*
    move 12 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0c_br(VOID);

/*
    move 12: plays motion 15 up to frame 50, holding foot 0 of the second group
    (Em27_Foot_set2) in place, then starts move 13. Em27_mv0d_br enters it at
    step 2, which plays motion 15 on from frame 50 holding foot 1, or at step 5,
    which plays motion 25 holding foot 0; both then start move 11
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
    move 13: crawls toward the player with motion 24, moving by holding a foot
    of the second group in place. On motion frames 5-12 and 33-37 it turns
    toward him by a random 48, 64, 80 or 96 (24 more within 2000). The random
    Spd_x it stores on those frames is not added to the position
 */
static VOID Em27_mv0d(VOID);

/*
    move 14 branch: as Em27_mv09_br at any step
 */
static VOID Em27_mv0e_br(VOID);

/*
    move 14: attack while crawling with motion 26, moving as move 13 does and
    turning on motion frames 5-17 and 40-52. A player whose Damage_flg is 0,
    within 800 of part 6 on frames 8-13 or of part 10 on frames 43-48, loses 12
    life, with the same results as in Em27_mv05. Then starts move 13
 */
static VOID Em27_mv0e(VOID);

/*
    move 15 branch: answers a hit on the busy character. With DAMAGE_FLG_HEAVY
    it puts the work on Ground in damage routine 7, and Em27_Move still runs
    Em27_mv07 in the same frame, at step 1; any other hit only starts the blood
    effect
 */
static VOID Em27_mv0f_br(VOID);

/*
    move 15: sets y to Ground + 1600 (y points down) and plays motion 28. It
    catches a player whose Damage_flg is 0 on motion frame 4, when he does not
    face about the way the character does and is ahead within 3000, or on frame
    15, when he does and is within 800 of part 5. It then puts him into his
    Routine_0 5 (Pldamege_Em27), turns to him, finishes motion 28 along its null
    point, plays motion 3 on the ground and goes on in step 1 of move 2, with an
    attack wait of 60 and a drop wait of 255. It takes no life. Without a catch
    it plays motion 28 backward and starts move 3, with waits of 30 and 90
 */
static VOID Em27_mv0f(VOID);

/*
    damage routine: while Jump_flg is set, lets the work fall, and on landing
    clears the flag and restores the hit size. Runs the damage routine of
    Routine_1 (the weapon of the hit, Blast_ck's code, the byte of a script
    damage area (Sce_Damage), or 7 or 9 as a routine of the character set it)
 */
static VOID Em27_Damage(VOID);

/*
    damage: flinches with motion 7, then starts move 7, or 9 when unk13 is set
 */
static VOID Em27_dm00(VOID);

/*
    damage: flinches with motion 8, or 9 when hit from behind, holding a foot,
    then starts move 7
 */
static VOID Em27_dm01(VOID);

/*
    damage: knocked back with motion 10, or 11 when hit from behind, then gets
    up with motion 16 or 17 and starts move 7. During motion 10 or 11 a step of
    80 - Timer0 * 4 backward is taken each frame; when hit from behind an equal
    step forward follows, so the two cancel apart from rounding. Timer0 counts
    only while the fall of Em27_Damage runs
 */
static VOID Em27_dm02(VOID);

/*
    death routine: ends a leap or drop as Em27_Damage does, then runs the death
    routine of Routine_1
 */
static VOID Em27_Die(VOID);

/*
    death: sets the enemy flag of Em_set_flg, plays motion 14 holding a foot,
    then goes to Routine_0 7
 */
static VOID Em27_die00(VOID);

/*
    as Em27_die00 with motion 10, or 11 when hit from behind, holding no foot;
    the last effect is at part 3
 */
static VOID Em27_die01(VOID);

/*
    as Em27_die01 with the steps of Em27_dm02: it slides backward, but when hit
    from behind the two opposite steps cancel apart from rounding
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
    dead body: sets Be_flg bits 1 and 6, which take it out of the collisions
    between works and with room objects. For 91 frames recolours the shadow to
    that of a pool of blood and widens its half sizes by 8 a frame, then idles
 */
static VOID Em27_Dead(VOID);

/*
    for the first group of feet: moves G.pEm in x and z so that part
    14 + 3 * Foot_no, the end of a chain of three parts on part 0, keeps in the
    new pose its world position of the last frame. Mode is not used
 */
static VOID Em27_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    as Em27_Foot_set for the second group: part 6 + 4 * Foot_no, the end of a
    chain of three parts on part 1
 */
static VOID Em27_Foot_set2(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character, entered in G.pPldamage_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldamege_Em27(VOID);

/*
    the player grabbed by the character (Em27_mv0f): turns him to the
    character's heading and plays motion 1 of the sub motion data; with
    Routine_1 not 0 (he faced about the way the character did) from frame 12.
    Then plays motion 16, and motion 11 backward, of his own data and returns
    him to Routine_0 1. STAT_PL_BUSY and STAT_BG_HOLD are set until then
 */
static VOID Em27_pldm00(VOID);

/*
    empty; not called, as Pldamage_Em27_tbl holds only Em27_pldm00
 */
static VOID Em27_pldm01(VOID);

/*
    player death routine of the character, entered in G.pPldie_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldie_Em27(VOID);

/*
    the player's death by the character: plays motion 0 of the sub motion data,
    with the blood effect at part 8 at the start and at motion frame 60, then
    adds to the damage patches on his texture (Pl_move_vram_add) and goes to
    Routine_0 7
 */
static VOID Em27_pldie00(VOID);

/*
    Routine_0 6: empty
 */
static VOID Em27_routine6(VOID);

#endif      // _EM27_C_

#endif      // EM27_H
