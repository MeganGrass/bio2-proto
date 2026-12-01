/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ESP_R.H
 */

#ifndef ESP_R_H
#define ESP_R_H

#include "DEF\TYPES.H"

// the effect routines of Esp_tblj, run with pEf_work set to the slot. A routine's number is its
// index there, and a move entry's Routine0 and Routine1 hold such numbers. Free0 to Free3 are the
// parameters and counters of the routines, so what each one means depends on the routine. "Loads
// the next move entry" is what Esp_07 does; "when Free3 is set" means when it is not 0. A spawn
// code, kept in Free1, has the effect id in its high byte and the type in its low byte. Be_flg
// values are the slot flags listed with ESP_WORK

/*
    does nothing; a routine switches Routine0 or Routine1 off by storing 0
 */
VOID Esp_00(VOID);

/*
    sets Be_flg to Free0 and loads the next move entry when Free3 is set
 */
VOID Esp_01(VOID);

/*
    counts Free0 down, then spawns the effect coded in Free1 with magnification
    Free2, with this slot's own matrix m as the parent and its heading and
    origin. Then loads the next move entry when Free3 is set; when it is not,
    spawns again on every later call
 */
VOID Esp_02(VOID);

/*
    counts Free1 down, then sets Be_flg to Free0 and loads the next move entry
    when Free3 is set
 */
VOID Esp_03(VOID);

/*
    sets Be_flg to Free0 while it counts Free1 down, then sets it to Free2 and
    loads the next move entry when Free3 is set
 */
VOID Esp_04(VOID);

/*
    sets the animation step to Free0 and loads the next move entry when Free3
    is set
 */
VOID Esp_05(VOID);

/*
    moves the origin by Free0, Free1 and Free2, taken as unsigned, and loads the
    next move entry when Free3 is set
 */
VOID Esp_06(VOID);

/*
    loads the next move entry: copies the entry after the current one in the
    move sequence over the slot's Mseq, which replaces the routines, the motion
    and the Free words. The end of the sequence is not checked
 */
VOID Esp_07(VOID);

/*
    sets Be_flg to Free0, ORs Free1 into Tpage, spawns effect 2 of type Free2
    with magnification Free3, placed as Esp_02 places its effect, and loads the
    next move entry
 */
VOID Esp_08(VOID);

/*
    plays sound 0x1000001 at the effect, sets Game.Plight_flg (a light ahead of
    the player for one frame) and loads the next move entry
 */
VOID Esp_09(VOID);

/*
    sets Be_flg to Free0, ORs Free1 into Tpage, moves the CLUT down Free2 VRAM
    lines, sets the animation step to Free3 and loads the next move entry
 */
VOID Esp_0a(VOID);

/*
    prepares a bouncing effect: lowers Speed_x by 0, 2, 8 or 10 and Speed_y by
    0, 4, 16 or 20 and raises Speed_z by 0, 4, 16 or 20, each at random, then
    switches Routine1 to 0xC and sets Routine0 to 0
 */
VOID Esp_0b(VOID);

/*
    bounce on the floor surface that Sca_get_ground finds, with a sound
    (0x1090001 for Type 3, else 0x1020001). On going below it, the first time
    moves up onto it, halves the x and z speeds and turns the y speed round at a
    third; the second time frees the slot, without a sound (Free3 records the
    first bounce). Free2 keeps the surface height of the last call: when the
    effect is below a surface of another height, it instead steps x and z back
    and reverses and halves the z speed, with the same sound and without
    counting a bounce
 */
VOID Esp_0c(VOID);

/*
    on going below the floor surface, moves up to it, takes Be_flg from Free0
    and a nonzero animation step from Free1, and loads the next move entry when
    Free3 is set
 */
VOID Esp_0d(VOID);

/*
    sets Be_flg to Free0 and the animation step to Free1; loads the next move
    entry when Free3 is set
 */
VOID Esp_0e(VOID);

/*
    delayed spawn by a slot that stays hidden and still: sets Be_flg to 0x65
    and counts Free0 down, then spawns the effect coded in Free1 with pMat as
    the parent and the slot's magnification, heading and origin, and loads the
    next move entry, or frees the slot when Free3 is 0
 */
VOID Esp_0f(VOID);

/*
    sets Be_flg to Free0 while it counts Free1 down, then sets it to Free2 and
    the animation step to Free3 and loads the next move entry
 */
VOID Esp_10(VOID);

/*
    takes Be_flg and Tpage bits from Free0 and Free1, picks animation step 0 or
    4 at random, loads the next move entry, then sets its Free0, Free1, Free2
    and Free3 to 1, 10, -20 and 100, the values Esp_17 and Esp_21 give Esp_12
 */
VOID Esp_11(VOID);

/*
    swings the size of the sprites back and forth: adds Free2 to Transx and
    Free3 to Transy for Free1 frames, then takes a call to negate Free0, Free2
    and Free3 and to restart the count at 10
 */
VOID Esp_12(VOID);

/*
    counts Free0 down, then spawns the effect coded in Free1 with pMat as the
    parent, the slot's origin, a magnification of 0xC00 to 0xCFF and a random
    heading. Then loads the next move entry when Free3 is set; when it is not,
    spawns again on every later call
 */
VOID Esp_13(VOID);

/*
    starts a shrink: picks a time of 60 to 160 frames at random, sets the
    per-frame steps to Transx and Transy divided by it, and switches Routine0
    to 0x15
 */
VOID Esp_14(VOID);

/*
    takes Free1 from Transx and Free2 from Transy on each of Free0 frames, then
    frees the slot
 */
VOID Esp_15(VOID);

/*
    starts a growth of 0x40 a frame for 0x20 frames: sets Free0 to 0x20 and
    Free1 and Free2 to 0x40 and switches Routine0 to 0x17
 */
VOID Esp_16(VOID);

/*
    adds Free1 to Transx and Free2 to Transy on each of Free0 frames, then
    starts Esp_12: sets Free0 to Free3 to 1, 10, -20 and 100 and switches
    Routine0 to 0x12
 */
VOID Esp_17(VOID);

/*
    runs Esp_19 each time, after counting Free0 down; once the count is 0, loads
    the next move entry
 */
VOID Esp_18(VOID);

/*
    adds 0x1E to Transx and Transy and does a blast check (Blast_ck, radius
    500, kind 0), which can damage what it reaches. When that reaches something or
    the effect is at or below the floor surface: spawns effect 3, type 0xC, with
    magnification Mag + 500, plays a sound, clears the speeds, accelerations
    and both routines and selects animation step 0xD
 */
VOID Esp_19(VOID);

/*
    plays sound 0x20A0001 at the effect, sets Game.Plight_flg and loads the
    next move entry
 */
VOID Esp_1a(VOID);

/*
    does what Esp_0b does, but switches Routine1 to 0x1C, and also sets Free0
    to 1
 */
VOID Esp_1b(VOID);

/*
    does what Esp_0c does, without the sounds
 */
VOID Esp_1c(VOID);

/*
    the bounces of the effect that Esp_1e launches, off height 0 (below it is
    Pos_y greater than 0). While Free3 counts bounces left, each one moves the
    effect up to 0, takes a third off the x speed, turns the y speed round at a
    third and plays a sound. The next time down, plays a sound, sets Be_flg to
    0x63 (it stays drawn but no longer moves), Routine0 to 0x1F (Esp_1f) and
    Routine1 to 0. The position given to that last sound is not set
 */
VOID Esp_1d(VOID);

/*
    launches the effect that Esp_1d bounces and Esp_1f blows up: selects
    animation step 0x17, sets Be_flg to 3, Routine0 to 0, Routine1 to 0x1D and
    Esp_1f's countdown Free2 to 0x2A, and sets the speeds, Add_x and the bounce
    count Free3 by whether the player aims up, level or down (PL_STAT_AIM_* of
    the player's Status_flg); they stay unchanged when none is set
 */
VOID Esp_1e(VOID);

/*
    the explosion, timed by the countdown in Free2; it spawns explosion effects
    500 above the slot at counts 7, 2 and 0. At 7 it also sets
    Game.Plight_flg, hides the slot (Be_flg 0x61), does a blast check
    (Blast_ck, radius 500, kind 2) at that point and plays a sound; at 0 it
    frees the slot
 */
VOID Esp_1f(VOID);

/*
    starts a shrink of 0x40 a frame for 0x20 frames: sets Free0 to 0x20 and
    Free1 and Free2 to 0x40 and switches Routine0 to 0x21
 */
VOID Esp_20(VOID);

/*
    takes Free1 from Transx and Free2 from Transy on each of Free0 frames, then
    starts Esp_12 as Esp_17 does
 */
VOID Esp_21(VOID);

/*
    adds 0x100 to Mag
 */
VOID Esp_22(VOID);

/*
    subtracts 0x100 from Mag
 */
VOID Esp_23(VOID);

/*
    on going below the floor surface, clears the speeds (not the
    accelerations) and switches Routine1 to 0x25; until then keeps the surface
    height in Free2
 */
VOID Esp_24(VOID);

/*
    once the effect is below the height in Free2 (Pos_y greater), takes Be_flg
    from Free0 and the animation step from Free1 and loads the next move entry
 */
VOID Esp_25(VOID);

/*
    sets up the delayed change of Esp_10 with a delay that depends on the
    player's weapon: sets Free1 to 0x17 when the player's Type is 8, else to 3,
    sets Be_flg to Free0 and switches Routine0 to 0x10
 */
VOID Esp_26(VOID);

/*
    a burst of six pieces over three calls, counted in Free0: spawns effect 4
    two, three, then one time, with this slot's matrix as the parent and
    headings 0x2B0 apart. After each spawn, the slot that Esp_call2 returns is
    set drawn at once, with a Trans of 0x1000, an Add_y of 8 to 12 (y points
    down) and Routine1 0x28 (Esp_28). The first call hides this slot and the
    last frees it. The returned slot number is not checked
 */
VOID Esp_27(VOID);

/*
    does what Esp_0c does, with two differences: the first bounce picks a new
    random Speed instead (x and z 0 to 60, y -30 to 0), and the sound for Type
    3 is 0x1080001
 */
VOID Esp_28(VOID);

/*
    does what Esp_10 does, and adds 0 to 3 to Add_y at random when it advances
 */
VOID Esp_29(VOID);

/*
    repeats an effect: counts Free0 up to Free3, then restarts the slot from
    its first move entry (clearing Free1 in the slot's copy) with no movement
    and at animation step 1. For effect 0xB, while counting: stops the effect
    moving (Be_flg bit 5) while it touches an active enemy or the player
    (Oba_ck_em_at, radius 45) and sets Be_flg to 0x13 otherwise; from count 16
    on, also adds 0x300 to Transy each call
 */
VOID Esp_2a(VOID);

/*
    counts Free0 down, then spawns another effect of the same Id, Type and
    magnification, with the same parent pMat, heading and origin. Then loads
    the next move entry when Free3 is set; when it is not, spawns again on
    every later call
 */
VOID Esp_2b(VOID);

/*
    does nothing
 */
VOID Esp_2c(VOID);

/*
    does nothing
 */
VOID Esp_2d(VOID);

/*
    does nothing
 */
VOID Esp_2e(VOID);

/*
    does nothing
 */
VOID Esp_2f(VOID);

#endif      // ESP_R_H
