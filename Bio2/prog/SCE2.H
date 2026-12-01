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

// SCE0.H explains the record notation of the opcode handlers

/*
    plays a sound effect at a point given relative to the origin or to a work;
    the three offsets are read as unsigned halfwords, so none can be negative.
    Kinds 4 and 5 leave the work pointer unset, as do kinds above 5
    record, 12 bytes: [1] sound bank, [2] sound effect number, [3] non-zero to
    place the sound at the point, [4] what the point is relative to
    (WORK_TYPE_POSITION, _PLAYER, _ENEMY or _OBJECT), [5] enemy or object
    number, halfwords [6] to [0xA] offsets x, y, z
 */
ULONG Se_on(SCE_TASK* pSce);

/*
    sets the attribute byte of a collision entry
    record, 4 bytes: [1] collision area, [2] entry number, [3] value
 */
ULONG Sca_id_set(SCE_TASK* pSce);

/*
    sets the position and size of a collision entry
    record, 12 bytes: [2] collision area, [3] entry number, halfwords [4] x and
    [6] z, signed, [8] width and [0xA] depth
 */
ULONG Sca_xzwd_set(SCE_TASK* pSce);

/*
    sets the high byte of a collision entry's Type (floor and kind)
    record, 4 bytes: [1] collision area, [2] entry number, [3] value
 */
ULONG Sca_type_set(SCE_TASK* pSce);

/*
    starts an effect (Esp_call) on a parent matrix, at a position whose three
    coordinates are read as unsigned halfwords. Parent kinds other than the four
    listed leave the matrix pointer unset
    record, 0x10 bytes: [2] effect id, [3] effect type, [4] parent
    (WORK_TYPE_POSITION, _PLAYER, _ENEMY or _OBJECT), [5] enemy or object
    number, halfword [6] magnification, halfwords [8] to [0xC] position x, y, z,
    halfword [0xE] heading
 */
ULONG Sce_espr_on(SCE_TASK* pSce);

/*
    removes the effects with one id and type on a parent matrix
    record, 5 bytes: [1] effect id, [2] effect type, [3] parent and [4] number,
    as Sce_espr_on
 */
ULONG Sce_espr_kill(SCE_TASK* pSce);

/*
    sets Routine0, the number of the first update routine, of the effects with
    one id and type on a parent matrix
    record, 6 bytes: [1] effect id, [2] effect type, [3] routine, [4] parent and
    [5] number, as Sce_espr_on
 */
ULONG Sce_espr_control(SCE_TASK* pSce);

/*
    makes the script's work play a motion: puts it in routine 4 (scripted) with
    a Routine_1 value, a motion number and an initial Sce_flg
    record, 4 bytes: [1] Routine_1, [2] motion number, [3] Sce_flg
 */
ULONG Plc_motion(SCE_TASK* pSce);

/*
    sends the script's work to a destination with a scripted routine, which is
    not restarted when it is the current one and SCE_FLG_HOLD_STEP is set. Stores
    the number of the room flag to set on arrival and clears Sce_flg and
    Sce_free1. For PLC_FORWARD, PLC_RUN, PLC_BACKWARD, PLC_BACKWARD_SLOW and
    PLC_DIR, sets Sce_free0 to the turn rate in the table for the routine and the
    work's Id. An Id below 0x10 uses the player tables, any other is taken to be
    0x40 or above (not checked)
    record, 8 bytes: [2] routine (PLC_*), [3] room flag number, halfwords [4]
    and [6] destination x and z
 */
ULONG Plc_dest(SCE_TASK* pSce);

/*
    puts the script's work in a scripted routine, with Sce_free0 and Sce_free1
    cleared and Sce_flg kept
    record, 2 bytes: [1] Routine_1
 */
ULONG Plc_gun(SCE_TASK* pSce);

/*
    sets how the script's work turns its neck, with its own turn steps
    (NECK_FLG_SCE_SPEED). The three target halfwords mean: for PLC_NECK_COORD
    the point looked at; for PLC_NECK_ANGLE y the yaw and z the pitch; for
    PLC_NECK_YES and _NO x the number of swings, and z should be 0
    record, 10 bytes: [1] mode (PLC_NECK_*), halfwords [2] to [6] target x, y, z,
    [8] yaw step, [9] pitch step
 */
ULONG Plc_neck(SCE_TASK* pSce);

/*
    returns the script's work to its normal routine (routine 1). 1 byte
 */
ULONG Plc_ret(SCE_TASK* pSce);

/*
    changes the script flags (Sce_flg) of the work
    record, 4 bytes: [1] PLC_FLG_OR, _EQUAL or _XOR, halfword [2] value
 */
ULONG Plc_flg(SCE_TASK* pSce);

/*
    sets one of the two script values of the work
    record, 4 bytes: [1] PLC_ROT_SCE_FREE0 or _FREE1, halfword [2] value
 */
ULONG Plc_rot(SCE_TASK* pSce);

/*
    places one enemy. When the record has a flag and it is set (the enemy is
    dead), calls Shitai_set instead, with the Em_set_flg the enemy slot still
    holds, not the record's number. When it has a flag, the flag is clear and bit
    7 of the slot byte is set, nothing is done. The flags are bits of Enemy_flg,
    or of Enemy_flg2 when Stage_no is 3 or more. At the enemy limit the slot is
    only marked as waiting (Be_flg 0x8000), with its placement values set. The
    model is loaded when its Id differs from that of the last one loaded, and
    shared otherwise; the enemy's routine is run once, or twice when the record
    gives a motion
    record, 0x14 bytes: [1] enemy slot in bits 0-6, bit 7 as above, [2] Id,
    [3] Type (bit 6: the neck starts facing front), [4] floor, [5] non-zero sets
    Be_flg bit 0x2000 (the second set of enemy sounds), [6] Model_type, [7] flag
    number (0xFF none), halfwords [8] to [0xC] position x, y, z, halfword [0xE]
    Sce_flg for the motion, halfword [0x10] heading, halfword [0x12] motion
    (0 none): motion number in the low byte, Routine_1 + 1 in the high byte
 */
ULONG Sce_em_set(SCE_TASK* pSce);

/*
    brings in a waiting enemy: gives the first slot with Be_flg bit 0x8000 the
    Id, model, motion data, parts and other set-up of pSrc, which has just been
    removed, gives it a new shadow and counts it in Enemy_num and Em_set_num.
    Its position and other placement values are those Sce_em_set left
 */
VOID Sce_em_wait_set(ENEMY_WORK* pSrc);

/*
    shows or hides a group of priority sprites
    record, 3 bytes: [1] group, one less than the sprites' id, [2] be_flg value
    (bit 0: shown)
 */
ULONG Psp_control(SCE_TASK* pSce);

/*
    condition: tests the held game keys (G.Key) against a mask; returns [1] when
    one of them is held, else [1] with bit 0 inverted, so [1] is 1 to ask for a
    held key and 0 to ask for none
    record, 4 bytes: [1] state asked for, halfword [2] KEY_* mask
 */
ULONG Sce_key_ck(SCE_TASK* pSce);

/*
    does what Sce_key_ck does with the newly pressed game keys (G.Key_trg)
 */
ULONG Sce_trg_ck(SCE_TASK* pSce);

/*
    passes a BGM control code to Snd_bgm_ctr
    record, 6 bytes: [1] sequence slot, [2] command (BGM_*), [3] program + 1,
    [4] volume + 1, [5] pan + 1
 */
ULONG Sce_bgm_control(SCE_TASK* pSce);

/*
    passes the record's first halfword (the opcode, then byte [1]) to
    Snd_bgm_tbl_set and steps over 4 bytes; bytes [2] and [3] are not read. The
    stage and room fields are therefore 0: that halfword is stored in the entry
    for stage 0, room 0
 */
ULONG Sce_bgmtbl_set(SCE_TASK* pSce);

/*
    sets up a screen fade (Fade_set) at ordering table slot 7
    record, 6 bytes: [1] fade number, [2] semi-transparency rate, [3] colours
    (FADE_MASK_*), halfword [4] step added to the level every frame, signed
 */
ULONG Sce_fade_set(SCE_TASK* pSce);

/*
    calls Fade_adjust to set the level of a screen fade. For a fade whose step is
    not 0 the level given is ignored: it goes back to the level that its step
    starts from
    record, 4 bytes: [1] fade number, halfword [2] level
 */
ULONG Sce_fade_adjust(SCE_TASK* pSce);

/*
    sets STAT_XA_VOICE and starts an XA voice stream (Xa_play). Nothing calls
    Xa_control, so the stream's end is not watched and nothing in CD.C that runs
    clears the bit; Set_room clears it
    record, 4 bytes: [1] segment table (as Xa_play's mode), halfword [2] segment
    number
 */
ULONG Xa_on(SCE_TASK* pSce);

#endif      // SCE2_H
