/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE2.H
 */

#ifndef SCE2_H
#define SCE2_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "SCE0.H"

// prototypes

/*
    plays a sound effect at a point given relative to the world or to a work;
    the three offsets are read as unsigned halfwords
 */
ULONG Se_on(SCE_TASK* pSce);

/*
    sets the attribute byte of a collision entry
 */
ULONG Sca_id_set(SCE_TASK* pSce);

/*
    sets the position and size of a collision entry
 */
ULONG Sca_xzwd_set(SCE_TASK* pSce);

/*
    sets the high byte of a collision entry's type
 */
ULONG Sca_type_set(SCE_TASK* pSce);

/*
    starts an effect on a parent matrix, at a position whose three coordinates
    are read as unsigned halfwords
 */
ULONG Sce_espr_on(SCE_TASK* pSce);

/*
    kills the effects of one kind on a parent matrix
 */
ULONG Sce_espr_kill(SCE_TASK* pSce);

/*
    sends a control command to the effects on a parent matrix
 */
ULONG Sce_espr_control(SCE_TASK* pSce);

/*
    puts the script's work in a script routine with a motion number and initial
    Sce_flg
 */
ULONG Plc_motion(SCE_TASK* pSce);

/*
    sends the script's work to a destination with a script routine, which is not
    restarted when it is the current one and SCE_FLG_HOLD_STEP is set. Stores
    the flag number and clears Sce_flg and Sce_free1. For PLC_FORWARD, PLC_RUN,
    PLC_BACKWARD, PLC_BACKWARD_SLOW and PLC_DIR, takes Sce_free0 from the table
    of the routine and the work's Id
 */
ULONG Plc_dest(SCE_TASK* pSce);

/*
    puts the script's work in a script routine, with its script values cleared
 */
ULONG Plc_gun(SCE_TASK* pSce);

/*
    sets the neck mode, the neck target and the turn speeds of the script's work
 */
ULONG Plc_neck(SCE_TASK* pSce);

/*
    returns the script's work to its normal routine
 */
ULONG Plc_ret(SCE_TASK* pSce);

/*
    ORs (0), sets (1) or XORs (2) the script flags of the work
 */
ULONG Plc_flg(SCE_TASK* pSce);

/*
    sets one of the two script values of the work
 */
ULONG Plc_rot(SCE_TASK* pSce);

/*
    sets up one enemy from the script record. When the record has a flag and it
    is set, calls Shitai_set instead, with the Em_set_flg the enemy slot still
    holds, not the record's number. When the flag is clear and bit 7 of the slot
    number is set, the record is skipped. At the enemy limit the slot is only
    marked as waiting (Be_flg 0x8000). The model is loaded when its Id differs
    from the last one, and shared otherwise; the enemy's routine is run once, or
    twice when the record gives a motion
 */
ULONG Sce_em_set(SCE_TASK* pSce);

/*
    fills the first enemy slot that has Be_flg bit 0x8000 with a new enemy that
    shares the model data of pSrc, and counts it in Enemy_num and Em_set_num
 */
VOID Sce_em_wait_set(ENEMY_WORK* pSrc);

/*
    sets the state of a group of priority sprites
 */
ULONG Psp_control(SCE_TASK* pSce);

/*
    tests the held game keys (G.Key) against a mask; returns the record's second
    byte when one of them is held, else that byte with bit 0 inverted
 */
ULONG Sce_key_ck(SCE_TASK* pSce);

/*
    does what Sce_key_ck does with the newly pressed game keys (G.Key_trg)
 */
ULONG Sce_trg_ck(SCE_TASK* pSce);

/*
    passes a BGM control code to Snd_bgm_ctr
 */
ULONG Sce_bgm_control(SCE_TASK* pSce);

/*
    passes the record's first halfword (the opcode byte, then the second byte)
    to Snd_bgm_tbl_set and skips the other two bytes. The stage and room fields
    are therefore 0: that halfword is stored in the entry for stage 0, room 0
 */
ULONG Sce_bgmtbl_set(SCE_TASK* pSce);

/*
    starts a screen fade
 */
ULONG Sce_fade_set(SCE_TASK* pSce);

/*
    sets the level of a screen fade
 */
ULONG Sce_fade_adjust(SCE_TASK* pSce);

/*
    sets STAT_XA_VOICE and plays an XA stream
 */
ULONG Xa_on(SCE_TASK* pSce);

#endif      // SCE2_H
