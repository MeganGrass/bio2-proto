/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM29.H
 */

#ifndef EM29_H
#define EM29_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "STAGE.H"

// the layout of ENEMY_WORK.Free used by the character with id 0x29
struct tagEM29_FREE_WORK
{
    USHORT Sight_flg;       // EM29_SIGHT_SEE_PL
    USHORT Oba_hit;         // result of the hit test against the player; not read
    USHORT Pl_dist;         // x/z distance to the player
    USHORT Sca_hit;         // result of Sca_ck_hit; not 0 is the "wall" of the routine docs
    SHORT Work0;            // work: shadow size, sight result, hit test, jump's upward speed, motion frame
    SHORT Work1;            // work of the routines: turn, hit test
    SHORT Atck_wait;        // frames before the next attack
    USHORT Stuck_cnt;       // frames Sca_hit has been set in a row; not read
    // set from the take-off of a leap or of move 9, or by scripted routine 1, until the landing or, in
    // move 15, until the character is put back on Ground
    UCHAR Jump_flg;
    UCHAR unk11;            // set to 1 by Em29_Init; not read
    UCHAR Dm_attack_flg;    // damage routines 0 and 1 may end in move 5; stops the leap of Em29_mv04_br
    UCHAR Dm_rise_flg;      // damage routines 0 and 1 may end in move 9; takes precedence over Dm_attack_flg
    UCHAR At_no;            // index into Em29_at_size_tbl, 0 or 4
};

#define EM29_FREE(p)    ((EM29_FREE_WORK*)(p)->Free)

#define EM29_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// the body of a branch routine of the moves that leave the ground. While in_air holds, it answers
// DAMAGE_FLG_REHIT, which a weapon or blast hit on the busy character sets; such a hit takes no life, and
// DAMAGE_FLG_HEAVY and DAMAGE_FLG_BEHIND then describe it. A heavy one goes to damage routine 9: Timer0 0
// restarts the fall of Em29_Damage, and Em29_Move still runs Em29_mv09 in the same frame, which takes
// Routine_2 from 3 on to 4. Any other only clears DAMAGE_FLG_REHIT and starts the blood effect at the
// first part. The macro's locals are the offset of that effect and one that is not used
#define EM29_AIR_HIT_BR(in_air) \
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
                esp_ofs = Em29_esp_ofs[1][0]; \
                Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs); \
            } \
        } \
    }

#ifdef _EM29_C_

// prototypes

/*
    per-frame routine of the character with id 0x29. Unless STOP_ENEMY_MOVE or
    Type bit 5 is set, runs the Routine_0 routine, turns the hit offset, pushes
    the character out of the player and then of the other enemies, and collides
    it with the room (Sca_ck_hit). Without Type bit 6 it makes a shadow size,
    the hit radius plus 100 less an eighth of the height above Ground (100 when
    that is negative), and stores it in unk04, and it plus 100 in unk06, of the
    shadow work; MulKage does not read them, so the shadow keeps its size. Draws
    the shadow at Ground in every case
 */
static VOID Em29(VOID);

/*
    sets up the character in move 0, or move 1 with Type bit 0; Type 0x40 or
    0x41 starts it in scripted routine 0 or 1 instead. Type bit 1 sets
    Dm_attack_flg, bit 2 clears Dm_rise_flg and bit 3 selects At_no 4, else 0.
    The player's position is the destination; life is from Em_life_tbl and the
    model scale (4096 = 1.0) is 0x14CC, about 1.3. Sets the hit size and the
    shadow, and hangs part 18 on part 1
 */
static VOID Em29_Init(VOID);

/*
    updates the sight flag, when the sight check has a result, and the distance
    to the player, then runs the branch routine of Routine_1 and the move
    routine of Routine_1, which the branch may have changed. Marks the weapon
    aims that can hit it: level, and down within 4000; while Jump_flg is set
    only up, within 5000. Counts the timers
 */
static VOID Em29_Move(VOID);

/*
    move 0 branch: when no attack wait runs, the first of these that applies:
    starts move 3 with Routine_3 0 for a seen player within 5000; move 4 within
    6000 while the player is in his weapon routine; move 3 with Routine_3 1
    within 3000
 */
static VOID Em29_mv00_br(VOID);

/*
    move 0: waits with motion 22 for 59 to 314 frames, then starts move 3
 */
static VOID Em29_mv00(VOID);

/*
    move 1 branch: as Em29_mv00_br, without the attack wait, always starting
    move 2, with Routine_3 0, 1 or 2 for the three cases
 */
static VOID Em29_mv01_br(VOID);

/*
    move 1: as Em29_mv00 with motion 0, then starts move 2
 */
static VOID Em29_mv01(VOID);

/*
    move 2 branch: empty
 */
static VOID Em29_mv02_br(VOID);

/*
    move 2: plays motion 3, 2 or 1 by Routine_3 0, 1 or 2, holding foot 0 of the
    first group (Em29_Foot_set) in place, then starts move 3 with Routine_3 0,
    move 4, or move 3 with Routine_3 1
 */
static VOID Em29_mv02(VOID);

/*
    move 3 branch: when the player is not being hit and is ahead within 3000,
    and no attack wait runs, starts move 5. Else, while he is not being hit,
    for a seen player: within 6000 and with Routine_3 not 0, starts this move
    over with motion 5; farther than 6000, starts move 4
 */
static VOID Em29_mv03_br(VOID);

/*
    move 3: walks toward the player with motion 5, or motion 4 when Routine_3 is
    not 0, turning by a random 6 to 37 a frame. No speed is added: it moves by
    holding a foot in place
 */
static VOID Em29_mv03(VOID);

/*
    move 4 branch: starts move 6 when the player is not being hit, is ahead
    within 4000 and no attack wait runs. Else starts move 7 when Dm_attack_flg
    is 0, there is no wall, the seen player is ahead and farther than 6000, he
    does not face the way the character does, and either he is in his weapon
    routine or a random bit is set
 */
static VOID Em29_mv04_br(VOID);

/*
    move 4: runs at the player with motion 6, with a random speed of 180 to 211
    and a turn of 64 to 95 (24 more within 2000), both picked each frame
 */
static VOID Em29_mv04(VOID);

/*
    move 5 branch: empty
 */
static VOID Em29_mv05_br(VOID);

/*
    move 5: attack with motion 18. On motion frames 12-15, a player whose
    Damage_flg is 0 and who is within 1000 in x and z of the point 100 along x
    of part 9 loses 5 life and goes to his damage routine, or to his death
    routine when that leaves it below 0; the hit sets an attack wait of 45. Then
    starts move 3, setting a wait of 20 if none is left
 */
static VOID Em29_mv05(VOID);

/*
    move 6 branch: empty
 */
static VOID Em29_mv06_br(VOID);

/*
    move 6: attack with motion 19. As in Em29_mv05, but on motion frames 21-24
    and 33-34, within 800 in x and z of part 6 or 10, for 10 life, with damage
    routine 4 or 5. Then starts move 5 when the player is not being hit, is
    ahead within 4000 and no attack wait runs, else move 3; for a player being
    hit or not ahead it also sets a wait of 20 if none is left
 */
static VOID Em29_mv06(VOID);

/*
    move 7 branch: empty
 */
static VOID Em29_mv07_br(VOID);

/*
    move 7: leaps with motion 20, taking off on motion frame 10, and after
    landing starts move 4. A DAMAGE_FLG_HEAVY hit in the air sends it to
    Routine_0 2, damage routine 9; other hits only start the blood effect. On
    motion frame 19 it starts move 8 when the player's life is below 50, he is
    not being hit and is ahead within 5000, and no attack wait runs
 */
static VOID Em29_mv07(VOID);

/*
    move 8 branch: empty
 */
static VOID Em29_mv08_br(VOID);

/*
    move 8: the leap of move 7 goes on, with its Spd_x and Timer0, in motion 21.
    On motion frames 8-10, a player whose Damage_flg is 0, within 800 of part 6
    or 10, loses 500 life and goes to his death routine (his Routine_0 6,
    Pldie_Em29) whatever life is left, adding to the damage patches on his
    texture (Pl_move_vram_add). After landing starts move 4, or goes on in step 1 of
    move 2 when his life is below 0. A DAMAGE_FLG_HEAVY hit in step 1 sends the
    character to Routine_0 3, death routine 9
 */
static VOID Em29_mv08(VOID);

/*
    move 9 branch: from step 2 on, answers a hit as EM29_AIR_HIT_BR describes
 */
static VOID Em29_mv09_br(VOID);

/*
    move 9: jumps straight up with motion 12, taking off on motion frame 16 with
    the next hit size of Em29_at_size_tbl, to 2700 above the ground, then starts
    move 12. It sets DAMAGE_FLG_BUSY, which moves 11-15 leave set until the
    character lands, so hits take no life meanwhile; up to the take-off
    DAMAGE_FLG_REHIT is set too, and weapons and blasts pass over it
 */
static VOID Em29_mv09(VOID);

/*
    move 10 branch: as Em29_mv09_br, before step 3
 */
static VOID Em29_mv0a_br(VOID);

/*
    move 10: falls back to the ground with motion 13, which waits at frame 23
    for the landing. Landing clears Jump_flg and Damage_flg and restores the hit
    size. At the end of the motion it starts move 4
 */
static VOID Em29_mv0a(VOID);

/*
    move 11 branch: as Em29_mv09_br at any step
 */
static VOID Em29_mv0b_br(VOID);

/*
    move 11: turns toward the player with motion 27, on motion frames 1-7 and
    17-20 by a random 80 to 111. Once he is within that turn of the heading it
    starts move 12, or move 10 when he is not seen or farther than 5000
 */
static VOID Em29_mv0b(VOID);

/*
    move 12 branch: as Em29_mv09_br at any step
 */
static VOID Em29_mv0c_br(VOID);

/*
    move 12: plays motion 15 up to frame 50, holding foot 0 of the second group
    (Em29_Foot_set2) in place, then starts move 13. Em29_mv0d_br enters it at
    step 2, which plays motion 15 on from frame 50 holding foot 1, or at step 5,
    which plays motion 25 holding foot 0; both then start move 11
 */
static VOID Em29_mv0c(VOID);

/*
    move 13 branch: answers a hit as Em29_mv09_br at any step. Starts move 15
    when the player is within 2000, faces about the way the character does, is
    not being hit and no attack wait runs. On frames 49 and 0 starts move 14
    when he is ahead within 5000, is not being hit and no attack wait runs. On
    frames 24, 49 and 0 returns to move 12 when he is farther than 4000 and not
    seen, at step 5 on frames 1-25, else at step 2
 */
static VOID Em29_mv0d_br(VOID);

/*
    move 13: crawls toward the player with motion 24, moving by holding a foot
    of the second group in place. On motion frames 5-12 and 33-37 it turns
    toward him by a random 48, 64, 80 or 96 (24 more within 2000). The random
    Spd_x it stores on those frames is not added to the position
 */
static VOID Em29_mv0d(VOID);

/*
    move 14 branch: as Em29_mv09_br at any step
 */
static VOID Em29_mv0e_br(VOID);

/*
    move 14: attack while crawling with motion 26, moving as move 13 does and
    turning on motion frames 5-17 and 40-52. A player whose Damage_flg is 0,
    within 800 of part 6 on frames 8-13 or of part 10 on frames 43-48, loses 10
    life, with the same results as in Em29_mv05. Then starts move 13
 */
static VOID Em29_mv0e(VOID);

/*
    move 15 branch: empty. DAMAGE_FLG_BUSY is still set from the jump, so a hit
    takes no life and is not answered
 */
static VOID Em29_mv0f_br(VOID);

/*
    move 15: sets y to Ground + 400 (y points down) and catches the player with
    no further test. His position becomes the base of both null point motions,
    and the character takes his heading. He gets its sub motion data and enters
    his Routine_0 5 (Pldamege_Em29). Plays motion 28, then holds him with motion
    29: Timer0 starts at 100 and loses 1 a frame, or 101 on a frame with a new
    pad press (Gacha_ch), which lets him go at once. Below 0 it moves him to
    step 4 and plays motion 30; then it goes to Ground, ends Jump_flg, restores
    the hit size, clears Damage_flg, plays motion 3 and goes on in step 1 of
    move 2 with an attack wait of 60. It takes no life
 */
static VOID Em29_mv0f(VOID);

/*
    damage routine: while Jump_flg is set, lets the work fall, and on landing
    clears the flag and restores the hit size. Runs the damage routine of
    Routine_1 (the weapon of the hit, Blast_ck's code, the byte of a script
    damage area (Sce_Damage), or 9 as a routine of the character set it)
 */
static VOID Em29_Damage(VOID);

/*
    damage: flinches with motion 7, then starts move 7; move 5 instead with
    Dm_attack_flg, or move 9, which takes precedence, with Dm_rise_flg
 */
static VOID Em29_dm00(VOID);

/*
    damage: flinches with motion 8, or 9 when hit from behind, holding a foot,
    then starts move 3. With life below 50 it starts the move Em29_dm00 would
    instead
 */
static VOID Em29_dm01(VOID);

/*
    damage: knocked back with motion 10, or 11 when hit from behind, then gets
    up with motion 16 or 17 and starts move 4. During motion 10 or 11 a step of
    80 - Timer0 * 4 backward is taken each frame; when hit from behind an equal
    step forward follows, so the two cancel apart from rounding. Timer0 counts
    only while the fall of Em29_Damage runs
 */
static VOID Em29_dm02(VOID);

/*
    death routine: ends a leap or drop as Em29_Damage does, then runs the death
    routine of Routine_1
 */
static VOID Em29_Die(VOID);

/*
    death: sets the enemy flag of Em_set_flg, in Enemy_flg while Stage_no is
    below 3, else in Enemy_flg2; plays motion 14 holding a foot, then goes to
    Routine_0 7
 */
static VOID Em29_die00(VOID);

/*
    as Em29_die00 with motion 10, or 11 when hit from behind, holding no foot;
    the last effect is at part 3
 */
static VOID Em29_die01(VOID);

/*
    as Em29_die01 with the steps of Em29_dm02: it slides backward, but when hit
    from behind the two opposite steps cancel apart from rounding
 */
static VOID Em29_die02(VOID);

/*
    scripted routine: runs the scripted routine of Routine_1
 */
static VOID Em29_Scenario(VOID);

/*
    scripted routine 0: plays motion 31, then clears Type bit 6 and goes on in
    step 1 of move 2, from frame 29 of motion 3
 */
static VOID Em29_sce00(VOID);

/*
    scripted routine 1, run for one frame: clears Type bit 6 and starts move 10
    at step 2, its fall, off the ground with the hit size after At_no and motion
    13 at frame 20. It sets DAMAGE_FLG_BUSY and DAMAGE_FLG_REHIT, and
    Em29_mv0a_br then answers the latter on the next frame as a hit: with no
    DAMAGE_FLG_HEAVY it starts the blood effect
 */
static VOID Em29_sce01(VOID);

/*
    scripted routine 2: empty
 */
static VOID Em29_sce02(VOID);

/*
    scripted routine 3: empty
 */
static VOID Em29_sce03(VOID);

/*
    dead body: sets Be_flg bits 1 and 6, which take it out of the collisions
    between works and with room objects. For 91 frames recolours the shadow to
    that of a pool of blood and widens its half sizes by 8 a frame, then idles
 */
static VOID Em29_Dead(VOID);

/*
    for the first group of feet: moves G.pEm in x and z so that part
    14 + 3 * Foot_no, the end of a chain of three parts on part 0, keeps in the
    new pose its world position of the last frame. Mode is not used
 */
static VOID Em29_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    as Em29_Foot_set for the second group: part 6 + 4 * Foot_no, the end of a
    chain of three parts on part 1
 */
static VOID Em29_Foot_set2(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character, entered in G.pPldamage_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldamege_Em29(VOID);

/*
    the player held by the character (Em29_mv0f): plays motion 1 of the sub
    motion data, then repeats motion 2 until the character moves him to step 4.
    Then plays motion 3, started with the blood effect at part 8, then motion
    16, and motion 11 backward, of his own data, and returns him to Routine_0 1.
    STAT_PL_BUSY and STAT_BG_HOLD are set until then
 */
static VOID Em29_pldm00(VOID);

/*
    empty; entry 1 of Pldamage_Em29_tbl. The character starts the player
    routine only with Routine_1 0
 */
static VOID Em29_pldm01(VOID);

/*
    player death routine of the character, entered in G.pPldie_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldie_Em29(VOID);

/*
    the player's death by the character: plays motion 0 of the sub motion data,
    with the blood effect at part 8 at the start and at motion frame 60, then
    adds to the damage patches on his texture (Pl_move_vram_add) and goes to
    Routine_0 7
 */
static VOID Em29_pldie00(VOID);

/*
    Routine_0 6: empty
 */
static VOID Em29_routine6(VOID);

#endif      // _EM29_C_

#endif      // EM29_H
