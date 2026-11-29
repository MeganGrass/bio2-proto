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

// the effect routines of Esp_tblj, run with pEf_work set to the slot

/*
    does nothing
 */
VOID Esp_00(VOID);

/*
    sets Be_flg to Free0 and loads the next move entry when Free3 is set
 */
VOID Esp_01(VOID);

/*
    counts Free0 down, then spawns the effect coded in Free1 with magnification
    Free2 and loads the next move entry when Free3 is set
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
    loads the next move entry over the slot's Mseq
 */
VOID Esp_07(VOID);

/*
    sets Be_flg to Free0, ORs Free1 into Tpage, spawns effect 2 of type Free2
    with magnification Free3 and loads the next move entry
 */
VOID Esp_08(VOID);

/*
    plays sound 0x1000001 at the effect, sets Game.Plight_flg and loads the
    next move entry
 */
VOID Esp_09(VOID);

/*
    takes Be_flg, Tpage bits, a CLUT offset and the animation step from
    Free0 to Free3 and loads the next move entry
 */
VOID Esp_0a(VOID);

/*
    changes Speed by random amounts, switches Routine1 to 0xC and sets Routine0
    to 0
 */
VOID Esp_0b(VOID);

/*
    bounces the effect on the ground with a sound; the second bounce frees the
    slot. When the ground height differs from the one kept in Free2, it instead
    steps x and z back and reverses and halves the z speed, with the same sound
    and without counting a bounce
 */
VOID Esp_0c(VOID);

/*
    on going below the ground, moves up to it and takes Be_flg from Free0 and a
    nonzero animation step from Free1; loads the next move entry when Free3 is
    set
 */
VOID Esp_0d(VOID);

/*
    sets Be_flg to Free0 and the animation step to Free1; loads the next move
    entry when Free3 is set
 */
VOID Esp_0e(VOID);

/*
    sets Be_flg to 0x65 and counts Free0 down, then spawns the effect coded in
    Free1 on pMat with the slot's magnification and loads the next move entry,
    or frees the slot when Free3 is 0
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
    and Free3 to 1, 10, -20 and 100
 */
VOID Esp_11(VOID);

/*
    adds Free2 and Free3 to Transx and Transy for Free1 frames, then negates
    Free0, Free2 and Free3 and restarts the count at 10
 */
VOID Esp_12(VOID);

/*
    counts Free0 down, then spawns the effect coded in Free1 with a random
    magnification and direction; loads the next move entry when Free3 is set
 */
VOID Esp_13(VOID);

/*
    picks a random shrink time and the per-frame Trans steps and switches
    Routine0 to 0x15
 */
VOID Esp_14(VOID);

/*
    shrinks Trans for Free0 frames, then frees the slot
 */
VOID Esp_15(VOID);

/*
    sets Free0 to 0x20 and Free1 and Free2 to 0x40 and switches Routine0 to 0x17
 */
VOID Esp_16(VOID);

/*
    grows Trans for Free0 frames, then sets Free0 to Free3 to 1, 10, -20 and 100
    and switches Routine0 to 0x12
 */
VOID Esp_17(VOID);

/*
    counts Free0 down, then loads the next move entry; runs Esp_19 each time
 */
VOID Esp_18(VOID);

/*
    grows Trans; on a Blast_ck hit or ground contact spawns effect 3, plays a
    sound, clears the speeds, accelerations and both routines and selects
    animation step 0xD
 */
VOID Esp_19(VOID);

/*
    plays sound 0x20A0001 at the effect, sets Game.Plight_flg and loads the
    next move entry
 */
VOID Esp_1a(VOID);

/*
    changes Speed by random amounts, sets Free0 to 1, switches Routine1 to 0x1C
    and sets Routine0 to 0
 */
VOID Esp_1b(VOID);

/*
    bounces the effect on the ground without a sound; the second bounce frees
    the slot. When the ground height differs from the one kept in Free2, it
    instead steps x and z back and reverses and halves the z speed, without
    counting a bounce
 */
VOID Esp_1c(VOID);

/*
    damped bounce when Pos_y is greater than 0, with a sound while bounces are
    left in Free3; with none left sets Be_flg to 0x63, Routine0 to 0x1F and
    Routine1 to 0. The position given to that last sound is not set
 */
VOID Esp_1d(VOID);

/*
    selects animation step 0x17, sets Be_flg to 3, Routine0 to 0, Routine1 to
    0x1D and Free2 to 0x2A, and sets the speeds and the bounce count from bits
    13-15 of the player's Status_flg (PL_STAT_AIM_*); they stay unchanged when
    none is set
 */
VOID Esp_1e(VOID);

/*
    counts Free2 down and spawns the explosion effects at counts 7, 2 and 0; at
    7 also sets Game.Plight_flg and Be_flg 0x61, does the blast check and plays
    a sound, at 0 frees the slot
 */
VOID Esp_1f(VOID);

/*
    sets Free0 to 0x20 and Free1 and Free2 to 0x40 and switches Routine0 to 0x21
 */
VOID Esp_20(VOID);

/*
    shrinks Trans for Free0 frames, then sets Free0 to Free3 to 1, 10, -20 and
    100 and switches Routine0 to 0x12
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
    on going below the ground, clears the speeds and switches Routine1 to 0x25;
    until then keeps the ground height in Free2
 */
VOID Esp_24(VOID);

/*
    once Pos_y passes the height in Free2, takes Be_flg from Free0 and the
    animation step from Free1 and loads the next move entry
 */
VOID Esp_25(VOID);

/*
    sets Free1 to 0x17 when the player's Sc_id is 8, else to 3, sets Be_flg to
    Free0 and switches Routine0 to 0x10
 */
VOID Esp_26(VOID);

/*
    burst in three steps counted in Free0: spawns effect 4 (two, three, then
    one) and sets up the new slots; the last step frees this slot
 */
VOID Esp_27(VOID);

/*
    bounces the effect on the ground with a sound; the first bounce picks a new
    random Speed, the second frees the slot. When the ground height differs from
    the one kept in Free2, it instead steps x and z back and reverses and halves
    the z speed, with the same sound and without counting a bounce
 */
VOID Esp_28(VOID);

/*
    does what Esp_10 does, and adds 0 to 3 to Add_y at random when it advances
 */
VOID Esp_29(VOID);

/*
    counts Free0 up to Free3, then restarts the effect from its first move
    entry. For effect 0xB also sets Be_flg from the result of an area check and
    grows Transy from count 16
 */
VOID Esp_2a(VOID);

/*
    counts Free0 down, then spawns another effect of the same Id, Type and
    magnification on pMat; loads the next move entry when Free3 is set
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
