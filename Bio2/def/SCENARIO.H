/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\SCENARIO.H
 */

#ifndef SCENARIO_H
#define SCENARIO_H

// SCE_AOT.Id: the kind of script area. The values index Sce_at_jump_tbl (SCE_AT.C).
#define SCE_NOTHING                 0            // no event

// SCE_AOT.Type: which works trigger the area, and how it is tested
#define SCE_PLAYER                  0x01         // triggered by the player
#define SCE_ENEMY                   0x02         // triggered by an enemy
#define SCE_04                      0x04         // triggered by an object model
#define SCE_MANUAL                  0x10         // tried only when the player presses the inspect button
#define SCE_FRONT                   0x20         // tested with the point in front of the work
#define SCE_UNDER                   0x40         // tested with the work's own position
#define SCE_POINT4                  0x80         // four-point region, not a rectangle

// Flag banks: the value indexes Flg_addr[] (SCE1.C)
#define FLAG_SYSTEM                 0            // G.System_flg
#define FLAG_STATUS                 1            // G.Status_flg
#define FLAG_STOP                   2            // G.Stop_flg
#define FLAG_SCENARIO               3            // G.SaveData.Scenario_flg
#define FLAG_COMMON                 4            // G.SaveData.Common_flg
#define FLAG_ROOM                   5            // G.SaveData.Room_flg
#define FLAG_UNK274                 6            // G.SaveData.unk274
#define FLAG_ENEMY                  7            // G.SaveData.Enemy_flg
#define FLAG_ENEMY_2                8            // G.SaveData.Enemy_flg2
#define FLAG_ITEM                   9            // G.SaveData.Item_flg
#define FLAG_MAP                    10           // G.SaveData.Map_flg
#define FLAG_USE                    11           // G.Use_flg
#define FLAG_MESSAGE                12           // the word at Moji.Mess_flg: flags 24-31 are Mess_flg's own bits
#define FLAG_MAP_SCR                13           // G.SaveData.Map_scr_flg

// Comparison operators (Cmp, Member_cmp). The variable or member is the left operand.
#define CMP_EQ                      0            // equal
#define CMP_GT                      1            // greater than
#define CMP_GE                      2            // greater than or equal
#define CMP_LT                      3            // less than
#define CMP_LE                      4            // less than or equal
#define CMP_NE                      5            // not equal
#define CMP_AND                     6            // and (true when the bitwise and is not zero)

// Arithmetic operators (Calc_branch). The variable or member is the destination.
#define CALC_ADD                    0            // add
#define CALC_SUB                    1            // subtract
#define CALC_MUL                    2            // multiply
#define CALC_DIV                    3            // divide
#define CALC_MOD                    4            // modulo
#define CALC_OR                     5            // or
#define CALC_AND                    6            // and
#define CALC_XOR                    7            // xor
#define CALC_NOT                    8            // not
#define CALC_SL                     9            // shift left
#define CALC_SR_16BIT               10           // shift right, as an unsigned halfword
#define CALC_SR_32BIT               11           // shift right, with the sign

// Work kinds: the object a script operates on (Work_set, Work_set2, Se_on, Sce_espr_*)
#define WORK_TYPE_POSITION          0            // the origin (Se_on), GsIDMATRIX (Sce_espr_*)
#define WORK_TYPE_PLAYER            1            // G.Player
#define WORK_TYPE_ENEMY             2            // G.Enemy[number]
#define WORK_TYPE_OBJECT            3            // Ob_model[number]
#define WORK_TYPE_DOOR              5            // pDwork[number]

// Speed registers (SCE_TASK.Spd)
#define SPEED_SPD_X                 0            // speed, X (added to the position)
#define SPEED_SPD_Y                 1            // speed, Y
#define SPEED_SPD_Z                 2            // speed, Z
#define SPEED_DSPD_X                3            // rotation speed, X (added to Cdir)
#define SPEED_DSPD_Y                4            // rotation speed, Y
#define SPEED_DSPD_Z                5            // rotation speed, Z
#define SPEED_ASPD_X                6            // acceleration, X (added to the speed)
#define SPEED_ASPD_Y                7            // acceleration, Y
#define SPEED_ASPD_Z                8            // acceleration, Z
#define SPEED_ADSPD_X               9            // rotation acceleration, X (added to the rotation speed)
#define SPEED_ADSPD_Y               10           // rotation acceleration, Y
#define SPEED_ADSPD_Z               11           // rotation acceleration, Z

// Work members (Member_set, Member_set2, Member_copy, Member_cmp, Member_calc, Member_calc2)
#define MEMBER_POS_X                0            // position, X
#define MEMBER_POS_Y                1            // position, Y
#define MEMBER_POS_Z                2            // position, Z
#define MEMBER_CDIR_X               3            // direction, X
#define MEMBER_CDIR_Y               4            // direction, Y
#define MEMBER_CDIR_Z               5            // direction, Z
#define MEMBER_BE_FLG               6            // Be_flg
#define MEMBER_WORK_NO              7            // the word at Work_no (an object's or door's Attribute)
#define MEMBER_ROUTINE0             8            // Routine_0
#define MEMBER_ROUTINE1             9            // Routine_1
#define MEMBER_ROUTINE2             10           // Routine_2
#define MEMBER_ROUTINE3             11           // Routine_3
#define MEMBER_TYPE                 12           // Type
#define MEMBER_ID                   13           // Id
#define MEMBER_AT_OBJ_NO            14           // At_obj_no
#define MEMBER_AT_SCE_NO            15           // At_sce_no
#define MEMBER_SCE_FLAG             16           // Sce_flg
#define MEMBER_STATUS_FLAG          17           // Status_flg
#define MEMBER_NFLOOR               18           // nFloor
#define MEMBER_GROUND               19           // Ground

// Character routines (Plc_dest: the routine operand, stored in Routine_1)
#define PLC_FORWARD                 4            // walk forward
#define PLC_RUN                     5            // run
#define PLC_BACKWARD                7            // walk backward
#define PLC_BACKWARD_SLOW           8            // walk backward, slow (not slower for the player)
#define PLC_DIR                     9            // turn to face the destination

// Neck mode (Plc_neck)
#define PLC_NECK_FRONT              0            // face front
#define PLC_NECK_COORD              1            // aim at a coordinate
#define PLC_NECK_ANGLE              2            // aim at an angle
#define PLC_NECK_YES                3            // nod
#define PLC_NECK_NO                 4            // shake the head

// Plc_flg operator: how the value is applied to the work's Sce_flg
#define PLC_FLG_OR                  0            // or
#define PLC_FLG_EQUAL               1            // equal
#define PLC_FLG_XOR                 2            // xor

// Plc_rot: which Sce_free word receives the value
#define PLC_ROT_SCE_FREE0           0            // Sce_free0
#define PLC_ROT_SCE_FREE1           1            // Sce_free1

// Matrix owner (Super_set, Obj_model_set). Bits 6-7 select the owner, bits 0-5 its number.
#define SUPER_WORK_TYPE_IDMATRIX    0x00         // GsIDMATRIX
#define SUPER_WORK_TYPE_PLAYER      0x40         // G.Player
#define SUPER_WORK_TYPE_ENEMY       0x80         // G.Enemy[n]
#define SUPER_WORK_TYPE_OBJECT      0xC0         // Ob_model[n]

// Bit 7 of Super_set's part operand, for the player and enemy owners: use the matrix of a body
// part (the other bits are its number) instead of the owner's own
#define SUPER_SUB_PART              0x80         // body part of the owner

// BGM operation (the command in the code given to Snd_bgm_ctr, Sce_bgm_control)
#define BGM_NOP                     0            // no operation
#define BGM_START                   1            // start
#define BGM_STOP                    2            // stop
#define BGM_REPLAY                  3            // replay
#define BGM_PAUSE                   4            // pause
#define BGM_FADEOUT                 5            // fade out

// Colour channels of a fade (Fade_set: Mask)
#define FADE_MASK_RED               4            // red channel
#define FADE_MASK_GREEN             2            // green channel
#define FADE_MASK_BLUE              1            // blue channel

// OBJ_MODEL_WORK.Id
#define OM_ID_MIZU                  3            // water (Mizu_trans)
#define OM_ID_BOX                   4            // pushable box

// OBJ_MODEL_WORK.Be_flg
#define OM_ENABLED                  (1UL << 0)   // the object is live
#define OM_NO_COLLISION             (1UL << 1)   // the player's and the enemies' collision checks skip it
#define OM_NO_HIT_TEST              (1UL << 3)   // Sca_ck_hit_om does not test it
#define OM_SKIP_OM_HIT              (1UL << 6)   // either object having this bit skips their collision check
#define OM_NO_PUSH                  (1UL << 7)   // the player cannot push it
#define OM_MV                       (1UL << 8)   // the player can get on it
#define OM_MO                       (1UL << 9)   // moved by the collision with the player, without being pushed
#define OM_SLOT_FREED               (1UL << 31)  // written over the whole word when an area's item is already taken

// Attribute bits of the model works (MD_WORK.Attribute); OBJ_MODEL_WORK's come from the attribute
// halfword of Obj_model_set
#define OM_SEMI_TRANSP              (1UL << 1)   // drawn semi-transparent
#define OM_LIGHT_OFF                (1UL << 4)   // drawn without lighting

#endif      // SCENARIO_H
