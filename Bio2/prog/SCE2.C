/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE2.C
 */

#define SCE2_C      // selects Psp_ctr without a parameter list and the INT Snd_se_stad
#include "DEF\TYPES.H"
#include <LIBGS.H>
#include "MAIN.H"
#include "SCE0.H"
#include "SCE2.H"
#include "SCA.H"
#include "OM.H"
#include "EM_SUB.H"
#include "ROOM.H"
#include "PLAYER.H"
#include "SPL_AUTO.H"
#include "SND.H"
#include "ESP.H"
#include "CD.H"
#include "PSP.H"
#include "SUB.H"
#include "EM_SET.H"
#include "MD_SUB.H"
#include "SABUN.H"
#include "JOINT.H"
#include "DEBUG.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

ULONG Se_on(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ULONG D0;                       // [1]: sound bank
    ULONG D1;                       // halfword [2]: sound effect number (low byte) and 3D flag (high byte)
    ULONG D2;                       // halfword [4]: what the point is relative to (low byte) and its number (high byte)
    LONG Pos_x;                     // base position
    LONG Pos_y;                     // base position
    LONG Pos_z;                     // base position
    ENEMY_WORK* pW;                 // work the point is relative to
    VECTOR Vec;                     // sound position

    pData = pSce->Data;
    D0 = pData[1];
    D1 = *(SHORT*)(pData + 2);
    D2 = *(SHORT*)(pData + 4);
    switch (D2 & 0xFF)
    {
    case WORK_TYPE_POSITION:
        Pos_x = 0;
        Pos_y = 0;
        Pos_z = 0;
        goto offset_done;
    case WORK_TYPE_PLAYER:
        pW = (ENEMY_WORK*)&G.Player;
        break;
    case WORK_TYPE_ENEMY:
        pW = &G.Enemy[D2 >> 8];
        break;
    case WORK_TYPE_OBJECT:
        pW = (ENEMY_WORK*)&Ob_model[D2 >> 8];
        break;
    case 4:
    case 5:
        break;
    }
    Pos_x = pW->Pos_x;
    Pos_y = pW->Pos_y;
    Pos_z = pW->Pos_z;
offset_done:
    Vec.vx = *(USHORT*)(pData + 6) + Pos_x;
    Vec.vy = *(USHORT*)(pData + 8) + Pos_y;
    Vec.vz = *(USHORT*)(pData + 10) + Pos_z;
    // Snd_se_stad's code: bank in bits 24-31, sound effect number in bits 16-23, 3D flag in bits
    // 0-7. D1 is sign extended and then shifted as unsigned, so a 3D flag of 0x80 or more would
    // also set bits 8-23, turning the sound effect number into 0xFF
    Snd_se_stad((D0 << 24) | ((D1 & 0xFF) << 16) | (D1 >> 8), &Vec);
    pSce->Data = pData + 12;
    return 1;
}

ULONG Sca_id_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ULONG Slot;                     // index of the collision area's entry pointer

    pData = pSce->Data;
    // seen as an array of pointers, the collision header holds Cx and Cz in word 0 and the
    // pointer to area n in word n + 1; the next two handlers index it in the same way
    Slot = pData[1] + 1;
    ((SCA_DATA**)G.pRoom->pSca)[Slot][pData[2]].Attr = pData[3];
    pSce->Data = pData + 4;
    return 1;
}

ULONG Sca_xzwd_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    SCA_DATA* pSca;                 // collision entry changed
    ULONG Slot;                     // index of the collision area's entry pointer
    ULONG No;                       // entry number
    LONG X;                         // new x
    LONG Z;                         // new z
    ULONG W;                        // new width
    ULONG D;                        // new depth

    pData = pSce->Data;
    X = *(SHORT*)(pData + 4);
    Z = *(SHORT*)(pData + 6);
    W = *(USHORT*)(pData + 8);
    Slot = pData[2] + 1;
    No = pData[3];
    pSca = &((SCA_DATA**)G.pRoom->pSca)[Slot][No];
    D = *(USHORT*)(pData + 0xA);
    pSca->W = W;
    pSca->D = D;
    pSca->X = X;
    pSca->Z = Z;
    pSce->Data = pData + 0xC;
    return 1;
}

ULONG Sca_type_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ULONG Slot;                     // index of the collision area's entry pointer

    pData = pSce->Data;
    Slot = pData[1] + 1;
    ((UCHAR*)&((SCA_DATA**)G.pRoom->pSca)[Slot][pData[2]].Type)[1] = pData[3];
    pSce->Data = pData + 4;
    return 1;
}

ULONG Sce_espr_on(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ULONG D0;                       // halfword [2]: effect id (low byte) and type (high byte)
    ULONG D1;                       // halfword [4]: parent kind and number; then halfword [6], the magnification
    MATRIX* pMat;                   // parent matrix
    VECTOR Vec;                     // position under the parent

    pData = pSce->Data;
    D0 = *(USHORT*)(pData + 2);
    D1 = *(USHORT*)(pData + 4);
    switch (D1 & 0xFF)
    {
    case WORK_TYPE_POSITION:
        pMat = &GsIDMATRIX;
        break;
    case WORK_TYPE_PLAYER:
        pMat = (MATRIX*)G.Player.M;
        break;
    case WORK_TYPE_ENEMY:
        pMat = (MATRIX*)G.Enemy[D1 >> 8].M;
        break;
    case WORK_TYPE_OBJECT:
        pMat = &Ob_model[D1 >> 8].M;
        break;
    case 4:
    case 5:
        break;
    }
    D1 = *(USHORT*)(pData + 6);
    Vec.vx = *(USHORT*)(pData + 8);
    Vec.vy = *(USHORT*)(pData + 0xA);
    Vec.vz = *(USHORT*)(pData + 0xC);
    // Esp_call's code: id in bits 24-31, type in bits 16-23, magnification in bits 0-15
    Esp_call((D0 << 24) | ((D0 >> 8) << 16) | D1, *(USHORT*)(pData + 0xE), pMat, &Vec);
    pSce->Data = pData + 0x10;
    return 1;
}

ULONG Sce_espr_kill(SCE_TASK* pSce)
{
    MATRIX* pMat;                   // parent matrix

    switch (pSce->Data[3])
    {
    case WORK_TYPE_POSITION:
        pMat = &GsIDMATRIX;
        break;
    case WORK_TYPE_PLAYER:
        pMat = (MATRIX*)G.Player.M;
        break;
    case WORK_TYPE_ENEMY:
        pMat = (MATRIX*)G.Enemy[pSce->Data[4]].M;
        break;
    case WORK_TYPE_OBJECT:
        pMat = &Ob_model[pSce->Data[4]].M;
        break;
    }
    Esp_kill(pSce->Data[1], pSce->Data[2], pMat);
    pSce->Data += 5;
    return 1;
}

ULONG Sce_espr_control(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    MATRIX* pMat;                   // parent matrix

    pData = pSce->Data;
    switch (pData[4])
    {
    case WORK_TYPE_POSITION:
        pMat = &GsIDMATRIX;
        break;
    case WORK_TYPE_PLAYER:
        pMat = (MATRIX*)G.Player.M;
        break;
    case WORK_TYPE_ENEMY:
        pMat = (MATRIX*)G.Enemy[pData[5]].M;
        break;
    case WORK_TYPE_OBJECT:
        pMat = &Ob_model[pData[5]].M;
        break;
    }
    Esp_ctrl(pData[1], pData[2], pData[3], pMat);
    pSce->Data = pData + 6;
    return 1;
}

ULONG Plc_motion(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ENEMY_WORK* pW;                 // the script's work
    UCHAR Mode;                     // Routine_1 value
    USHORT Motion;                  // low byte: motion number, high byte: initial Sce_flg

    pData = pSce->Data;
    Mode = pData[1];
    Motion = *(USHORT*)(pData + 2);
    pW = pSce->pWork;
    pW->Move_no = Motion;
    pW->Routine_0 = 4;
    pW->Routine_1 = Mode;
    pW->Routine_2 = 0;
    pW->Routine_3 = 0;
    pW->Sce_free0 = 0;
    pW->Sce_free1 = 0;
    pW->Sce_flg = Motion >> 8;
    pSce->Data += 4;
    return 1;
}

ULONG Plc_dest(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work
    ULONG Mode;                     // Routine_1 value
    UCHAR Set_no;                   // flag number stored in Set_flg_no

    pW = pSce->pWork;
    Mode = pSce->Data[2];
    Set_no = pSce->Data[3];
    if (!(pW->Sce_flg & 4) || pW->Routine_1 != Mode)
    {
        pW->Routine_0 = 4;
        pW->Routine_1 = Mode;
        pW->Routine_2 = 0;
        pW->Routine_3 = 0;
    }
    pW->Set_flg_no = Set_no;
    pW->Dest_x = *(USHORT*)(pSce->Data + 4);
    pW->Dest_z = *(USHORT*)(pSce->Data + 6);
    pW->Sce_flg = 0;
    if (pW->Id < 0x10)
    {
        switch (Mode)
        {
        case PLC_FORWARD:
            pW->Sce_free0 = Subpl_walk[pW->Id][1];
            break;
        case PLC_RUN:
            pW->Sce_free0 = Subpl_run[pW->Id][1];
            break;
        case PLC_BACKWARD:
            pW->Sce_free0 = Subpl_back[pW->Id][1];
            break;
        case PLC_BACKWARD_SLOW:
            pW->Sce_free0 = Subpl_ato[pW->Id][1];
            break;
        case PLC_DIR:
            pW->Sce_free0 = Subpl_dir[pW->Id][1];
            break;
        case 6:
            break;
        }
    }
    else
    {
        switch (Mode)
        {
        case PLC_FORWARD:
            pW->Sce_free0 = Subpl_walk2[pW->Id - 0x40][1];
            break;
        case PLC_RUN:
            pW->Sce_free0 = Subpl_run2[pW->Id - 0x40][1];
            break;
        case PLC_BACKWARD:
            pW->Sce_free0 = Subpl_back2[pW->Id - 0x40][1];
            break;
        case PLC_BACKWARD_SLOW:
            pW->Sce_free0 = Subpl_ato2[pW->Id - 0x40][1];
            break;
        case PLC_DIR:
            pW->Sce_free0 = Subpl_dir2[pW->Id - 0x40][1];
            break;
        case 6:
            break;
        }
    }
    pW->Sce_free1 = 0;
    pSce->Data += 8;
    return 1;
}

ULONG Plc_gun(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work

    pW = pSce->pWork;
    pW->Routine_0 = 4;
    pW->Routine_1 = pSce->Data[1];
    pW->Routine_2 = 0;
    pW->Routine_3 = 0;
    pW->Sce_free0 = 0;
    pW->Sce_free1 = 0;
    pSce->Data += 2;
    return 1;
}

ULONG Plc_neck(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work
    ULONG D0;                       // neck mode, then the two turn steps (halfword [8])

    pW = pSce->pWork;
    D0 = pSce->Data[1];
    pW->Neck_flg = NECK_FLG_SCE_SPEED;
    switch (D0)
    {
    case PLC_NECK_FRONT:
        pW->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        break;
    case PLC_NECK_COORD:
        pW->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
        break;
    case PLC_NECK_ANGLE:
        pW->Neck_flg |= NECK_FLG_FIXED_ANGLE;
        break;
    case PLC_NECK_YES:
        pW->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FIXED_ANGLE | NECK_FLG_PITCH_TURN_AWAY;
        break;
    case PLC_NECK_NO:
        pW->Neck_flg |= NECK_FLG_FIXED_ANGLE | NECK_FLG_FREEZE_PITCH | NECK_FLG_YAW_TURN_AWAY;
        break;
    }
    pW->Neck_point_x = *(USHORT*)(pSce->Data + 2);
    pW->Neck_point_y = *(USHORT*)(pSce->Data + 4);
    pW->Neck_point_z = *(USHORT*)(pSce->Data + 6);
    D0 = *(SHORT*)(pSce->Data + 8);
    // with NECK_FLG_SCE_SPEED, Rot_neck steps the yaw by unk09E and the pitch by unk09F
    pW->unk09E = D0;
    pW->unk09F = D0 >> 8;
    pSce->Data += 10;
    return 1;
}

ULONG Plc_ret(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work

    pW = pSce->pWork;
    pW->Routine_0 = 1;
    pW->Routine_1 = 0;
    pW->Routine_2 = 0;
    pW->Routine_3 = 0;
    pSce->Data++;
    return 1;
}

ULONG Plc_flg(SCE_TASK* pSce)
{
    ULONG Op;                       // 0 OR, 1 set, 2 XOR
    ULONG Val;                      // operand

    Op = pSce->Data[1];
    Val = *(USHORT*)(pSce->Data + 2);
    switch (Op)
    {
    case PLC_FLG_OR:
        pSce->pWork->Sce_flg |= Val;
        break;
    case PLC_FLG_EQUAL:
        pSce->pWork->Sce_flg = Val;
        break;
    case PLC_FLG_XOR:
        pSce->pWork->Sce_flg ^= Val;
        break;
    }
    pSce->Data += 4;
    return 1;
}

ULONG Plc_rot(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode

    pData = pSce->Data;
    switch (pData[1])
    {
    case PLC_ROT_SCE_FREE0:
        pSce->pWork->Sce_free0 = *(USHORT*)(pData + 2);
        break;
    case PLC_ROT_SCE_FREE1:
        pSce->pWork->Sce_free1 = *(USHORT*)(pData + 2);
        break;
    }
    pSce->Data += 4;
    return 1;
}

ULONG Sce_em_set(SCE_TASK* pSce)
{
    ENEMY_WORK* pEm;                // enemy slot being set up
    UCHAR* pData;                   // the record from byte [2]: pData[n] is record byte [n + 2]
    ULONG* pFlg;                    // flag bank of the enemies already killed (by stage)
    ULONG D0;                       // enemy slot number, later Type bit 0x20
    UCHAR* pScd;                    // the opcode
    LONG Motion;                    // motion word of the record, 0 = none
    ULONG D1;                       // bit 7 of the slot byte, then the enemy kind, free-work top, motion word

    DbgMenu_wk.Mem[0] = (ULONG)G.pFree_work;
    pScd = pSce->Data;
    pData = pScd + 2;
    D0 = pScd[1] & 0x7F;
    D1 = pScd[1] & 0x80;
    pEm = &G.Enemy[D0];
    pFlg = G.SaveData.Enemy_flg;
    if (G.SaveData.Stage_no >= 3)
    {
        pFlg = G.SaveData.Enemy_flg2;
    }
    if (pData[5] != 0xFF)
    {
        if (Flg_ck(pFlg, pData[5]))
        {
            Shitai_set(pEm->Em_set_flg);
            goto exit;
        }
        if (D1)
        {
            goto exit;
        }
    }
    pEm->Type = pData[1];
    pEm->Em_set_flg = pData[5];
    pEm->Sce_flg = 0;
    pEm->Pos_x = *(SHORT*)(pData + 6);
    pEm->Pos_y = *(SHORT*)(pData + 8);
    pEm->Pos_z = *(SHORT*)(pData + 0xA);
    pEm->Old_x = *(USHORT*)(pData + 6);
    pEm->Old_y = *(USHORT*)(pData + 8);
    pEm->Old_z = *(USHORT*)(pData + 0xA);
    pEm->Cdir_x = 0;
    pEm->Cdir_y = *(USHORT*)(pData + 0xE);
    pEm->Cdir_z = 0;
    // floors are 1800 apart, and up is negative y
    pEm->nFloor = pData[2];
    pEm->Ground = pData[2] * -1800;
    *(ULONG*)&pEm->Routine_0 = 0;
    pEm->unk092 = 0;
    pEm->Damage_flg = 0;
    pEm->Status_flg = 0;
    pEm->unk08E = 0;
    pEm->Down_cnt = 0;
    if (G.SaveData.Em_set_num >= G.SaveData.Em_set_max)
    {
        pEm->Be_flg = 0x8000;
        goto exit;
    }
    G.SaveData.Em_set_num++;
    // Root_ck searches for a route when this count runs out; starting it from the slot number
    // spreads the enemies' searches over different frames
    pEm->Root_ck_cnt = D0 & 7;
    // Model_type bit 0 is kept only when the enemy set up before is of the same kind
    D1 = Em_kind_search(pData[0]);
    pEm->Model_type = pData[4];
    if (pData[4] & 1)
    {
        if (Sce.C_kind != D1)
        {
            pEm->Model_type = 0;
        }
    }
    Sce.C_kind = D1;
    pEm->Be_flg = 1;
    if (pData[3])
    {
        pEm->Be_flg = 0x2001;
    }
    pEm->Id = pData[0];
    // D1 is now the top of free work: first the AT_POS, then a new model and the body parts
    D1 = (ULONG)G.pFree_work;
    pEm->pAt_size = &Em_at_size_dmy;
    pEm->pAt_pos = (AT_POS*)D1;
    Memclr((VOID*)D1, sizeof(AT_POS) / 4);
    D1 += sizeof(AT_POS);
    if (pEm->Id != Sce.C_id)
    {
        Sce.C_id = pData[0];
        Sce.C_model_type = pEm->Model_type;
        D1 = (ULONG)Emd_load(Sce.C_id, Sce.C_model_type, pEm, (UCHAR*)D1);
        // Emd_load sleeps for a frame; select the room's main script again
        Sce.Type = 0;
        Sce.pCScd = G.pRoom->pScd;
        // with Model_type 1 Emd_load has put the model over the file's sub motion data: use that of
        // the enemy loaded before
        if (pEm->Model_type == 1)
        {
            pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
        }
        // Ids 0x1C to 0x1F take all their motion data from the enemy loaded before
        if ((ULONG)(pEm->Id - 0x1C) < 4)
        {
            pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
            pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
            pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
        }
        Sce.pC_em = pEm;
    }
    else
    {
        pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
        pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
        pEm->pTmd = Sce.pC_em->pTmd;
        pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
        pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
        pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
        pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
    }
    D1 = (ULONG)PartsWork_set(pEm, D1);
    D1 = (ULONG)PartsWork_link(pEm, (ULONG*)D1);
    Sa_dat_set(pEm, pEm->pSa_dat);
    G.pFree_work = (UCHAR*)D1;
    G.Enemy_num++;
    // run the enemy's routine with Type bit 5 clear, and put the bit back afterwards
    D0 = pEm->Type & 0x20;
    pEm->Type &= 0xDF;
    G.pEm = pEm;
    Em_move_tbl[pEm->Id - 0x10]();
    // a motion then puts the enemy in the scripted routine, as Plc_motion does; the record's
    // Routine_1 byte is one more than the value
    Motion = *(SHORT*)(pData + 0x10);
    if (Motion)
    {
        D1 = Motion;
        pEm->Routine_0 = 4;
        pEm->Routine_1 = (D1 >> 8) - 1;
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        pEm->Move_no = D1;
        pEm->Sce_flg = *(USHORT*)(pData + 0xC);
        Em_move_tbl[pEm->Id - 0x10]();
    }
    pEm->Type |= D0;
    if (pEm->Type & 0x40)
    {
        pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    }
exit:
    pSce->Data += 0x14;
    // the free work this enemy used, added to the debug display's total
    DbgMenu_wk.Mem[4] += G.pFree_work - (UCHAR*)DbgMenu_wk.Mem[0];
    return 1;
}

VOID Sce_em_wait_set(ENEMY_WORK* pSrc)
{
    ENEMY_WORK* pEm;                // slot being filled
    ULONG i;                        // slot number

    for (i = 0; i < 0x14; i++)
    {
        pEm = &G.Enemy[i];
        if (pEm->Be_flg & 0x8000)
        {
            G.Enemy_num++;
            G.SaveData.Em_set_num++;
            pEm->Be_flg = 1;
            // Shitai_save_set, the only caller, clears pSrc->Be_flg first, so this test is false there
            if (pSrc->Be_flg & 0x2000)
            {
                pEm->Be_flg = 0x2001;
            }
            pEm->Model_type = pSrc->Model_type;
            pEm->Id = pSrc->Id;
            pEm->pAt_size = pSrc->pAt_size;
            pEm->pAt_pos = pSrc->pAt_pos;
            Memclr(pEm->pAt_pos, sizeof(AT_POS) / 4);
            pEm->Root_ck_cnt = pSrc->Root_ck_cnt;
            pEm->pSub0_kan_t_ptr = pSrc->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = pSrc->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = pSrc->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = pSrc->pSub1_seq_t_ptr;
            pEm->pSeq_t_ptr = pSrc->pSeq_t_ptr;
            pEm->pKan_t_ptr = pSrc->pKan_t_ptr;
            pEm->Tpage = pSrc->Tpage;
            pEm->Clut = pSrc->Clut;
            pEm->Parts_num = pSrc->Parts_num;
            *(ULONG*)&pEm->Work_no = *(ULONG*)&pSrc->Work_no;
            pEm->pTmd = pSrc->pTmd;
            pEm->pPacket = pSrc->pPacket;
            pEm->pTmd2 = pSrc->pTmd2;
            pEm->pPacket2 = pSrc->pPacket2;
            pEm->Poly_rgb = pSrc->Poly_rgb;
            pEm->pSuper = pSrc->pSuper;
            pEm->pRoom_kan_t_ptr = pSrc->pRoom_kan_t_ptr;
            pEm->pRoom_seq_t_ptr = pSrc->pRoom_seq_t_ptr;
            pEm->pSin_parts_ptr = pSrc->pSin_parts_ptr;
            pEm->pSin_parts_ptr->pSuper = (MATRIX*)pEm->M;
            pEm->unk18C[0] = pSrc->unk18C[0];
            pEm->unk18C[1] = pSrc->unk18C[1];
            pEm->unk18C[2] = pSrc->unk18C[2];
            pEm->unk18C[3] = pSrc->unk18C[3];
            pEm->unk18C[4] = pSrc->unk18C[4];
            pEm->unk18C[5] = pSrc->unk18C[5];
            pEm->unk18C[6] = pSrc->unk18C[6];
            pEm->pEnemy_ptr = pSrc->pEnemy_ptr;
            pEm->pAt_hit_em = pSrc->pAt_hit_em;
            pEm->pSa_dat = pSrc->pSa_dat;
            pEm->pSca_hit_data = pSrc->pSca_hit_data;
            Kage_work_set(0, 0, 0x258, 0x2BC, &pEm->Kage, 0x808080);
            break;
        }
    }
}

ULONG Psp_control(SCE_TASK* pSce)
{
    Psp_ctr(pSce->Data[1] + 1, pSce->Data[2]);
    pSce->Data += 3;
    return 1;
}

ULONG Sce_key_ck(SCE_TASK* pSce)
{
    ULONG Ret;                      // value expected from the test
    USHORT Key;                     // game key bits tested

    Ret = pSce->Data[1];
    Key = *(USHORT*)(pSce->Data + 2);
    pSce->Data += 4;
    if (Key & G.Key)
    {
        return Ret;
    }
    return Ret ^ 1;
}

ULONG Sce_trg_ck(SCE_TASK* pSce)
{
    ULONG Ret;                      // value expected from the test
    USHORT Key;                     // game key bits tested

    Ret = pSce->Data[1];
    Key = *(USHORT*)(pSce->Data + 2);
    pSce->Data += 4;
    if (Key & G.Key_trg)
    {
        return Ret;
    }
    return Ret ^ 1;
}

ULONG Sce_bgm_control(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode

    pData = pSce->Data;
    Snd_bgm_ctr((pData[1] << 28) | (pData[2] << 24) | (pData[3] << 16) | (pData[4] << 8) | pData[5]);
    pSce->Data = pData + 6;
    return 1;
}

ULONG Sce_bgmtbl_set(SCE_TASK* pSce)
{
    Snd_bgm_tbl_set(*(USHORT*)pSce->Data);
    pSce->Data += 4;
    return 1;
}

ULONG Sce_fade_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode

    pData = pSce->Data;
    // Fade_set takes the fade number and the semi-transparency rate in one halfword; 7 is the
    // ordering table slot
    Fade_set(pData[1] | (pData[2] << 8), *(SHORT*)(pData + 4), pData[3], 7);
    pSce->Data = pData + 6;
    return 1;
}

ULONG Sce_fade_adjust(SCE_TASK* pSce)
{
    Fade_adjust(pSce->Data[1], *(USHORT*)(pSce->Data + 2), 0, 0);
    pSce->Data += 4;
    return 1;
}

ULONG Xa_on(SCE_TASK* pSce)
{
    G.Status_flg |= STAT_XA_VOICE;
    Xa_play(pSce->Data[1], *(USHORT*)(pSce->Data + 2));
    pSce->Data += 4;
    return 1;
}
