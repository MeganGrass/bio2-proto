/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PL_WEP.C
 */

#define PL_WEP_C
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "CD.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "VIEW.H"
#include "DEF\CONTROLLER.H"
#include "DEF\SCENARIO.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
POLY_GT3* gpPl_pac_ptr;     // triangle packets that part 11 is given when Sc_id is 1
TMD_HEAD* gpPl_tmd_ptr;     // triangle model that it is given then
POLY_GT4* gpPl_pac2_ptr;    // quadrangle packets that it is given then
TMD_HEAD* gpPl_tmd2_ptr;    // quadrangle model that it is given then
POLY_GT3* pPl_wp_pac_bak;   // pPacket of the loaded weapon hand, kept when replaced
TMD_HEAD* pPl_wp_tmd_bak;   // its pTmd
POLY_GT4* pPl_wp_pac2_bak;  // its pPacket2
TMD_HEAD* pPl_wp_tmd2_bak;  // its pTmd2

// weapon model path, unused
CHAR Plw_name[40] = "d:/bio2/psx/data/pl00w00.emd";

// file number of weapon 0, by player Id; the weapon number is added to it
USHORT Plw_no[16] =
{
    PL00W00_PLW, // 0 //
    PL00W00_PLW, // 1 //
    PL00W00_PLW, // 2 //
    PL00W00_PLW, // 3 //
    PL04W00_PLW, // 4 //
    PL04W00_PLW, // 5 //
    PL04W00_PLW, // 6 //
    PL04W00_PLW, // 7 //
    PL00W00_PLW, // 8 //
    PL04W00_PLW, // 9 //
    PL00W00_PLW, // 10 //
    PL04W00_PLW, // 11 //
    PL00W00_PLW, // 12 //
    PL04W00_PLW, // 13 //
    PL04W00_PLW, // 14 //
    PL0FW00_PLW  // 15 //
};

// by player Id: destination x, y of the eight copies in the player's texture page
UCHAR Pl_move_vram_tbl[8][8][2] =
{
    { { 0x43, 0x23 }, { 0x2B, 0x2C }, { 0x1F, 0xC0 }, { 0x42, 0xAF }, { 0x16, 0x74 }, { 0x10, 0x1A }, { 0x06, 0x66 }, { 0x00, 0x00 } },    // 0 //
    { { 0x43, 0x23 }, { 0x2B, 0x2C }, { 0x1F, 0xC0 }, { 0x42, 0xAF }, { 0x17, 0x63 }, { 0x07, 0x22 }, { 0x07, 0x73 }, { 0x18, 0x06 } },    // 1 //
    { { 0x43, 0x23 }, { 0x2B, 0x2C }, { 0x1F, 0xC0 }, { 0x5D, 0x71 }, { 0x10, 0x75 }, { 0x00, 0x28 }, { 0x00, 0x6D }, { 0x10, 0x0B } },    // 2 //
    { { 0x43, 0x23 }, { 0x30, 0x2C }, { 0x1F, 0xC0 }, { 0x16, 0x86 }, { 0x42, 0xAF }, { 0x10, 0x1A }, { 0x06, 0x66 }, { 0x00, 0x00 } },    // 3 //
    { { 0x46, 0x26 }, { 0x28, 0x77 }, { 0x30, 0x2F }, { 0x42, 0xA2 }, { 0x09, 0x4F }, { 0x0B, 0x0F }, { 0x1B, 0xBE }, { 0x2B, 0xC0 } },    // 4 //
    { { 0x46, 0x26 }, { 0x28, 0x77 }, { 0x30, 0x2F }, { 0x42, 0xA2 }, { 0x09, 0x4F }, { 0x0B, 0x0F }, { 0x1B, 0xBE }, { 0x2B, 0xC0 } },    // 5 //
    { { 0x46, 0x26 }, { 0x28, 0x77 }, { 0x30, 0x2F }, { 0x42, 0xA2 }, { 0x09, 0x4F }, { 0x04, 0x0F }, { 0x1B, 0xBE }, { 0x2B, 0xC0 } },    // 6 //
    { { 0x43, 0x23 }, { 0x30, 0x2C }, { 0x1F, 0xC0 }, { 0x16, 0x86 }, { 0x42, 0xAF }, { 0x10, 0x1A }, { 0x06, 0x66 }, { 0x00, 0x00 } }     // 7 //
};

// picture that all eight copies are given next, 1 or 2
UCHAR Pl_move_phase = 1;

// zero offset given to Esp_call
VECTOR Pl_esp_ofs = { 0, 0, 0, 0 };

VOID Pl_weapon_ch(VOID)
{
    UCHAR* top;                     // the weapon file's load address
    LONG* dir;                      // offset table of the file
    PARTS_W* parts;                 // the player's body parts
    MD_WORK* hand;                  // the weapon-hand part's model
    ULONG adr;                      // address of the file's model
    TIM_IMAGE img;                  // TIM header of the file's picture
    TIM_IMAGE* tim;                 // ReadTIM's result

    top = PL_WEP_LOAD_TOP;
    parts = G.Player.pSin_parts_ptr;
    Cd_read(Plw_no[G.Player.Id] + G.Player.Sc_id, PL_WEP_LOAD_TOP, 0);
    dir = (LONG*)(*(LONG*)top + (ULONG)top);
    G.Player.pSub0_seq_t_ptr = (ULONG*)(dir[0] + (ULONG)top);
    G.Player.pSub0_kan_t_ptr = (KAN_HEAD*)(dir[1] + (ULONG)top);
    if (G.Player.Sc_id != 0)
    {
        OpenTIM((ULONG*)(dir[3] + (ULONG)top));
        tim = ReadTIM(&img);
        tim->prect->x = G.Player.Tpage * 0x40 - 0x39C;
        tim->prect->y = 0x1E0;
        tim->prect->w = 0x1C;
        tim->prect->h = 0x20;
        LoadImage(tim->prect, tim->paddr);
        DrawSync(0);
        tim->crect->x = 0xE0;
        tim->crect->y = G.Player.Clut + 0x1E1;
        tim->crect->w = 0x10;
        LoadImage(tim->crect, tim->caddr);
        DrawSync(0);
        hand = &parts[11].Model;
        Mapping_tmd(2, dir[2] + (ULONG)top, G.Player.Tpage, G.Player.Clut);
        adr = dir[2] + (ULONG)top;
        parts[11].Model.pTmd = (TMD_HEAD*)(adr + 0xC);
        parts[11].Model.pTmd2 = (TMD_HEAD*)(adr + 0x28);
        PresetObjectGT4_neo(hand, PresetObjectGT3_neo(hand, PL_WEP_PACKET_TOP));
        if (G.Player.Sc_id == 1)
        {
            pPl_wp_tmd_bak = parts[11].Model.pTmd;
            pPl_wp_tmd2_bak = parts[11].Model.pTmd2;
            pPl_wp_pac_bak = parts[11].Model.pPacket;
            pPl_wp_pac2_bak = parts[11].Model.pPacket2;
            parts[11].Model.pTmd = gpPl_tmd_ptr;
            parts[11].Model.pTmd2 = gpPl_tmd2_ptr;
            parts[11].Model.pPacket = gpPl_pac_ptr;
            parts[11].Model.pPacket2 = gpPl_pac2_ptr;
        }
    }
}

VOID Pl_weapon_ch_spad(VOID)
{
    UCHAR* top;                     // the weapon file's load address
    LONG* dir;                      // offset table of the file
    PARTS_W* parts;                 // the player's body parts
    MD_WORK* hand;                  // the weapon-hand part's model
    ULONG adr;                      // address of the file's model
    TIM_IMAGE img;                  // TIM header of the file's picture
    TIM_IMAGE* tim;                 // ReadTIM's result

    top = PL_WEP_LOAD_TOP;
    parts = G.Player.pSin_parts_ptr;
    SetSpadStack2();
    Cd_read(Plw_no[G.Player.Id] + G.Player.Sc_id, PL_WEP_LOAD_TOP, 0);
    ResetSpadStack2();
    dir = (LONG*)(*(LONG*)top + (ULONG)top);
    G.Player.pSub0_seq_t_ptr = (ULONG*)(dir[0] + (ULONG)top);
    G.Player.pSub0_kan_t_ptr = (KAN_HEAD*)(dir[1] + (ULONG)top);
    if (G.Player.Sc_id != 0)
    {
        OpenTIM((ULONG*)(dir[3] + (ULONG)top));
        tim = ReadTIM(&img);
        tim->prect->x = G.Player.Tpage * 0x40 - 0x39C;
        tim->prect->y = 0x1E0;
        tim->prect->w = 0x1C;
        tim->prect->h = 0x20;
        LoadImage(tim->prect, tim->paddr);
        DrawSync(0);
        tim->crect->x = 0xE0;
        tim->crect->y = G.Player.Clut + 0x1E1;
        tim->crect->w = 0x10;
        LoadImage(tim->crect, tim->caddr);
        DrawSync(0);
        hand = &parts[11].Model;
        Mapping_tmd(2, dir[2] + (ULONG)top, G.Player.Tpage, G.Player.Clut);
        adr = dir[2] + (ULONG)top;
        parts[11].Model.pTmd = (TMD_HEAD*)(adr + 0xC);
        parts[11].Model.pTmd2 = (TMD_HEAD*)(adr + 0x28);
        PresetObjectGT4_neo(hand, PresetObjectGT3_neo(hand, PL_WEP_PACKET_TOP));
        if (G.Player.Sc_id == 1)
        {
            pPl_wp_tmd_bak = parts[11].Model.pTmd;
            pPl_wp_tmd2_bak = parts[11].Model.pTmd2;
            pPl_wp_pac_bak = parts[11].Model.pPacket;
            pPl_wp_pac2_bak = parts[11].Model.pPacket2;
            parts[11].Model.pTmd = gpPl_tmd_ptr;
            parts[11].Model.pTmd2 = gpPl_tmd2_ptr;
            parts[11].Model.pPacket = gpPl_pac_ptr;
            parts[11].Model.pPacket2 = gpPl_pac2_ptr;
        }
    }
}

INT Gacha_ch(VOID)
{
    return (G.Padd1_trg & (PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)) != 0;
}

INT Em_ck(ULONG range)
{
    ENEMY_WORK* pEm;                // enemy being tested
    ULONG near_dead;                // distance of the nearest enemy with negative Life
    ULONG near1;                    // distance of the nearest living enemy with Sc_id bit 7 clear
    ULONG near2;                    // distance of the nearest living enemy with Sc_id bit 7 set
    ULONG dist;                     // distance from the player to the enemy
    UCHAR no1;                      // slot + 1 of the enemy at near1, 0 = none
    UCHAR no2;                      // slot + 1 of the enemy at near2, 0 = none
    UCHAR no_dead;                  // slot + 1 of the enemy at near_dead, 0 = none
    UCHAR n;                        // active enemies not yet seen
    INT no;                         // slot + 1 of the chosen enemy
    UCHAR i;                        // enemy slot

    i = 0;
    no1 = 0;
    no2 = 0;
    no_dead = 0;
    near1 = near2 = near_dead = range;
    n = ((UCHAR*)&G.Enemy_num)[0];
    pEm = G.Enemy;
    while (n != 0)
    {
        if (!(pEm->Be_flg & 1))
        {
            i++;
            pEm++;
            continue;
        }
        dist = SquareRoot0((pEm->Pos_x - (&G.Player.Pos_x)[0]) * (pEm->Pos_x - (&G.Player.Pos_x)[0])
            + (pEm->Pos_z - (&G.Player.Pos_x)[2]) * (pEm->Pos_z - (&G.Player.Pos_x)[2]));
        if (!(pEm->Sc_id & 0x60))
        {
            if (pEm->Life >= 0)
            {
                if (!(pEm->Sc_id & 0x80))
                {
                    if (dist < near1)
                    {
                        near1 = dist;
                        no1 = i + 1;
                    }
                }
                else if (dist < near2)
                {
                    near2 = dist;
                    no2 = i + 1;
                }
            }
            else if (dist < near_dead)
            {
                near_dead = dist;
                no_dead = i + 1;
            }
        }
        i++;
        pEm++;
        n--;
    }
    no = no1;
    if (no)
    {
        goto set;
    }
    no = no2;
    if (no)
    {
        goto set;
    }
    G.Player.pEnemy_ptr = &G.Enemy[no_dead - 1];
    if (no_dead == 0)
    {
        G.Player.pEnemy_ptr = &G.Enemy[0];
        return 0;
    }
    return 2;
set:
    G.Player.pEnemy_ptr = &G.Enemy[no - 1];
    return 1;
}

UCHAR Em_ck_next(VOID)
{
    ENEMY_WORK* pEm;                // enemy being tested
    UCHAR i;                        // enemy slot
    UCHAR n;                        // active enemies not yet seen
    UCHAR no;                       // slot + 1 of the enemy found, 0 = none

    n = G.Enemy_num;
    pEm = G.Enemy;
    i = ((INT)G.Player.pEnemy_ptr - (INT)pEm) / (INT)sizeof(ENEMY_WORK);
    no = 0;
    pEm += i;
    while (n != 0)
    {
        i++;
        pEm++;
        if (i >= 20)
        {
            i = 0;
            pEm = G.Enemy;
        }
        if (pEm->Be_flg & 1)
        {
            if (pEm->Life >= 0 && !(pEm->Sc_id & 0x60))
            {
                no = i + 1;
                break;
            }
            n--;
        }
    }
    if (no)
    {
        G.Player.pEnemy_ptr = &G.Enemy[no - 1];
    }
    return no;
}

VOID Rot_neck(VOID)
{
    ENEMY_WORK* pPm;                // the current work
    ENEMY_WORK* pTgt;               // the work it looks at
    PARTS_W* pP;                   // its neck part
    PARTS_W* pTgt_p;               // the target's neck part
    SHORT* pDir;                    // &pPm->Cdir_y
    SHORT* pNow;                    // &pP->Free.Neck.N_rot_y, then &pP->Free.Neck.N_rot_z
    SVECTOR Rot;                    // wanted neck angles
    VECTOR V_point;                 // the point looked at
    SVECTOR unused;                 // unused
    SHORT Sin_y;                    // yaw of the first body part
    SHORT Add_dir;                  // turn step per frame
    SHORT Hani;                     // turn limit, then the angle still to turn

    if (G.pEm->Neck_flg & NECK_FLG_DISABLE)
    {
        return;
    }
    pTgt = G.pEm->pEnemy_ptr;
    pPm = G.pEm;
    pDir = &pPm->Cdir_y;
    pTgt_p = &pTgt->pSin_parts_ptr[pTgt->Neck_no];
    pP = &G.pEm->pSin_parts_ptr[G.pEm->Neck_no];
    Sin_y = G.pEm->pSin_parts_ptr->Cdir.vy;
    V_point = *(VECTOR*)pTgt_p->Workm.t;
    if (G.pEm->Neck_flg & NECK_FLG_CUSTOM_TARGET)
    {
        V_point.vx = G.pEm->Neck_point_x;
        V_point.vy = G.pEm->Neck_point_y;
        V_point.vz = G.pEm->Neck_point_z;
    }
    Neck_Dir_ZY((VECTOR*)pP->Workm.t, &V_point, &Rot, Sin_y + pPm->Cdir_y);
    if (G.pEm->Neck_flg & NECK_FLG_FIXED_ANGLE)
    {
        Rot.vx = 0;
        Rot.vy = Sin_y + (G.pEm->Neck_point_y + pPm->Cdir_y);
        Rot.vz = G.pEm->Neck_point_z;
    }
    if (G.pEm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
    {
        if (G.pEm->Neck_point_z == 0)
        {
            G.pEm->Neck_point_z = 1;
            G.pEm->Neck_point_y = Sin_y + (pP->Free.Neck.L_rot_y + pPm->Cdir_y);
        }
        Rot.vy = G.pEm->Neck_point_y;
    }
    if (G.pEm->Neck_flg & NECK_FLG_LOCK_BODY_YAW)
    {
        Rot.vy = Sin_y + (*pDir + pP->Cdir.vy);
    }
    if (G.pEm->Neck_flg & NECK_FLG_FREEZE_PITCH)
    {
        Rot.vz = 0;
    }

    Add_dir = pP->Free.Neck.Add_dir_y;
    Hani = pP->Free.Neck.L_rot_y;
    if (G.pEm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = G.pEm->unk09E;
    }
    if (((Rot.vy - *pDir - Sin_y + Hani) & 0xFFF) > Hani * 2)
    {
        if ((Rot.vy - *pDir - Sin_y) & 0x800)
        {
            Rot.vy = (Sin_y + *pDir) - Hani;
        }
        else
        {
            Rot.vy = Hani + (Sin_y + *pDir);
        }
    }
    pNow = &pP->Free.Neck.N_rot_y;
    Hani = (Add_dir + (Rot.vy - (Sin_y + (*pDir + pP->Cdir.vy) + *pNow))) & 0xFFF;
    *pNow -= Add_dir;
    if (!(Hani & 0x800))
    {
        *pNow += Add_dir << 1;
    }
    if (Hani < Add_dir * 2)
    {
        *pNow = Rot.vy - (Sin_y + (*pDir + pP->Cdir.vy));
        if (G.pEm->Neck_flg & NECK_FLG_YAW_TURN_AWAY)
        {
            if (--G.pEm->Neck_point_x == 0)
            {
                G.pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            }
            {
                INT y;              // the turned yaw relative to the body
                INT d;              // the work's heading

                d = *pDir;
                y = Sin_y;
                y -= G.pEm->Neck_point_y - d;
                G.pEm->Neck_point_y = Sin_y + (y + d);
            }
        }
    }
    pP->Cdir.vy += *pNow;

    if (G.pEm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
    {
        if (G.pEm->Neck_point_z == 0)
        {
            G.pEm->Neck_point_z = 1;
            G.pEm->Neck_point_y = pP->Free.Neck.L_rot_z;
        }
        Rot.vz = G.pEm->Neck_point_y;
    }
    Add_dir = pP->Free.Neck.Add_dir_z;
    Hani = pP->Free.Neck.L_rot_z;
    if (G.pEm->Neck_flg & NECK_FLG_SCE_SPEED)
    {
        Add_dir = G.pEm->unk09F;
    }
    if (((Rot.vz + Hani) & 0xFFF) > Hani * 2)
    {
        if (Rot.vz & 0x800)
        {
            Rot.vz = -Hani;
        }
        else
        {
            Rot.vz = Hani;
        }
    }
    pNow = &pP->Free.Neck.N_rot_z;
    Hani = (Add_dir + (Rot.vz - (pP->Cdir.vz + *pNow))) & 0xFFF;
    *pNow -= Add_dir;
    if (!(Hani & 0x800))
    {
        *pNow += Add_dir << 1;
    }
    if (Hani < Add_dir * 2)
    {
        *pNow = Rot.vz - pP->Cdir.vz;
        if (G.pEm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY)
        {
            if (Rot.vz)
            {
                if (--G.pEm->Neck_point_x == 0)
                {
                    G.pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                }
                G.pEm->Neck_point_y = 0;
            }
            if ((G.pEm->Neck_flg & NECK_FLG_PITCH_TURN_AWAY) && Rot.vz == 0)
            {
                G.pEm->Neck_point_y = pP->Free.Neck.L_rot_z;
            }
        }
    }
    pP->Cdir.vz += *pNow;
    RotMatrix(&pP->Cdir, &pP->M);
    pP->Cdir.vy -= pP->Free.Neck.N_rot_y;
    pP->Cdir.vz -= *pNow;
}

VOID Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y)
{
    LONG x;                         // x distance to the target point
    ULONG Dz;                       // z distance to the target point
    ULONG Dy;                       // source y less target y
    LONG Dist;                      // horizontal distance
    LONG ang;                       // yaw from catan
    ULONG side;                     // 1 when Dz, and later Dy, is not negative

    x = pSv1->vx - pSv0->vx;
    Dz = pSv1->vz - pSv0->vz;
    Dy = pSv0->vy - pSv1->vy;
    Dist = SquareRoot0(x * x + Dz * Dz);
    if (Dz != 0)
    {
        if (Dz & 0x80000000)
        {
            side = 0;
        }
        else
        {
            side = 1;
        }
        pRot->vy = side * 0x800 + 0x400;
    }
    if (x != 0)
    {
        ang = catan((LONG)(Dz << 12) / x);
        ang = 0x1000 - ang;
        ang -= ((ULONG)x >> 20) & 0x800;
        pRot->vy = ang & 0xFFF;
    }
    if (Dy != 0)
    {
        if (Dy & 0x80000000)
        {
            side = 0;
        }
        else
        {
            side = 1;
        }
        pRot->vz = side * 0x800 + 0xC00;
    }
    if (Dist != 0)
    {
        pRot->vz = (0x1000 - catan((LONG)(Dy << 12) / Dist)) & 0xFFF;
    }
}

VOID Pl_parts_trans(PARTS_W* pP, INT mode)
{
    PARTS_W* parts;                // the player's first body part
    MATRIX Mat;                     // light matrix, then the view matrix of the part

    parts = (&G.Player.pSin_parts_ptr)[0];
    RotMatrix((SVECTOR*)&G.Player.Cdir_x, (MATRIX*)G.Player.M);
    CompM((MATRIX*)G.Player.M, &parts->M, &Mat);
    CompM(&Mat, &pP->M, &pP->Workm);
    Set_light(&G.pEm->Pos_x);
    SetColorMatrix(&Shitai_color_mat);
    MulMatrix0(&Shitai_light_mat, &pP->Workm, &Mat);
    SetLightMatrix(&Mat);
    CompM(&GsWSMATRIX, &pP->Workm, &Mat);
    SetRotMatrix(&Mat);
    SetTransMatrix(&Mat);
    if (mode == 0)
    {
        SortGT3_tmd_semi(pP->Model.pTmd, pP->Model.pPacket + G.Cbuf_id, (CVECTOR*)&pP->Poly_rgb);
        SortGT4_tmd_semi(pP->Model.pTmd2, pP->Model.pPacket2 + G.Cbuf_id, (CVECTOR*)&pP->Poly_rgb);
    }
    else
    {
        SortGT3_tmd(pP->Model.pTmd, pP->Model.pPacket + G.Cbuf_id, (CVECTOR*)&pP->Poly_rgb, 0);
        SortGT4_tmd(pP->Model.pTmd2, pP->Model.pPacket2 + G.Cbuf_id, (CVECTOR*)&pP->Poly_rgb, 0);
    }
}

VOID Pl_move_vram_init(VOID)
{
    UCHAR i;                        // copy number
    PL_MOVE_PRIM* p;                // copy being set up

    i = 0;
    p = G.SaveData.Pl_move_prim;
    for (; i < 8; i++)
    {
        p->No = 0;
        p->Src_x = (G.Player.Tpage - 0x10) * 0x40 + ((i % 4) * 0x10 + 0x80);
        p->W = 0x10;
        p->H = 0x40;
        p->Dst_x = (G.Player.Tpage - 0x10) * 0x40 + Pl_move_vram_tbl[G.Player.Id][i][0];
        p->Dst_y = Pl_move_vram_tbl[G.Player.Id][i][1] + 0x100;
        SetDrawMove((DR_MOVE*)&p->Tag);
        p->Cnt = 0;
        p++;
    }
}

VOID Pl_move_vram_redraw(VOID)
{
    UCHAR i;                        // copies left
    INT ofs;                        // source y offset of the second half
    PL_MOVE_PRIM* p;                // copy being added

    i = 8;
    ofs = 0;
    p = G.SaveData.Pl_move_prim;
    for (; i != 0; i--)
    {
        if (i == 4)
        {
            ofs = 0x40;
        }
        if (p->No == 0)
        {
            p++;
            continue;
        }
        p->Src_y = p->No * 0x80 + 0x80 + ofs;
        addPrim(PL_OT_CUR, &p->Tag);
        p++;
    }
}

VOID Pl_move_vram_cycle(VOID)
{
    UCHAR i;                        // copies left
    INT ofs;                        // source y offset of the second half
    PL_MOVE_PRIM* p;                // copy being set

    i = 8;
    ofs = 0;
    p = G.SaveData.Pl_move_prim;
    for (; i != 0; i--)
    {
        p->No = Pl_move_phase;
        if (i == 4)
        {
            ofs = 0x40;
        }
        p->Src_y = p->No * 0x80 + 0x80 + ofs;
        addPrim(PL_OT_CUR, &p->Tag);
        p++;
    }
    Pl_move_phase++;
    if (Pl_move_phase >= 3)
    {
        Pl_move_phase = 1;
    }
}

VOID Pl_move_vram_add(SCHAR no, UCHAR add)
{
    INT ofs;                        // source y offset of the second half
    PL_MOVE_PRIM* p;                // the copy being stepped

    p = &G.SaveData.Pl_move_prim[no];
    p->Cnt += add;
    if (p->Cnt >= 120)
    {
        p->Cnt = 0;
        p->No++;
        ofs = (no >= 4) << 6;
        if (p->No >= 3)
        {
            p->No = 2;
        }
        p->Src_y = p->No * 0x80 + 0x80 + ofs;
        addPrim(PL_OT_CUR, &p->Tag);
    }
}

VOID pl_mv08_pad(VOID)
{
}

VOID pl_mv08(VOID)
{
    USHORT dir;                     // the player's direction, turned toward a quarter
    UCHAR* pCnt;                    // &G.Player.Move_cnt

    switch (PL_ROUTINE(3))
    {
    case 0:
        G.Player.Spd_x = 75;
        PL_ROUTINE(3) = 1;
        G.Player.Move_no = 5;
        PL_CNT = 0;
        G.Player.Hokan_flg = 7;
    case 1:
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        dir = G.Player.Cdir_y;
        if (dir & 0x200)
        {
            G.Player.Cdir_y = dir + (UCHAR)(dir >> 2);
        }
        else
        {
            G.Player.Cdir_y = dir - (UCHAR)(dir >> 2);
        }
        if (!(((USHORT*)&G.Player.Cdir_y)[0] & 0x3E0))
        {
            ((USHORT*)&G.Player.Cdir_y)[0] &= 0xFF00;
            PL_ROUTINE(3) = 2;
            if (PL_ROUTINE(2) & 2)
            {
                PL_ROUTINE(1) = 10;
                PL_ROUTINE(3) = 0;
            }
        }
        break;
    case 2:
        PL_ROUTINE(3) = 3;
        G.Player.Move_no = 2;
        PL_CNT = 0;
        G.Player.Hokan_flg = 7;
    case 3:
        pCnt = &G.Player.Move_cnt;
        if (*pCnt == 0x11)
        {
            G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        }
        // player 15 steps up at another frame
        if (G.Player.Id != 15)
        {
            if (*pCnt == 0x1D)
            {
                G.Player.Spd_x = 0x47C;
                Add_speedXZ(0);
                G.Player.Pos_y -= 1800;
                G.Player.Ground -= 1800;
                G.Player.nFloor++;
                G.Player.Old_x = G.Player.Pos_x;
                G.Player.Old_z = G.Player.Pos_z;
                G.Player.Old_y = G.Player.Pos_y;
            }
        }
        else
        {
            if (*pCnt == 0x63)
            {
                G.Player.Spd_x = 0x47C;
                Add_speedXZ(0);
                G.Player.Pos_y -= 1800;
                G.Player.Ground -= 1800;
                G.Player.nFloor++;
                G.Player.Old_x = G.Player.Pos_x;
                G.Player.Old_z = G.Player.Pos_z;
                G.Player.Old_y = G.Player.Pos_y;
            }
        }
        if (G.Player.Move_cnt == 0x25)
        {
            G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        }
        PL_ROUTINE(3) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        if (PL_ROUTINE(2) & 0x80)
        {
            G.Player.Old_x = G.pGet_on_om->M.t[0];
            G.Player.Old_z = G.pGet_on_om->M.t[2];
            Oma_pull(OM_PL, G.pGet_on_om);
        }
        PL_ROUTINE(1) = 0;
        PL_ROUTINE(2) = 0;
        PL_ROUTINE(3) = 0;
        break;
    }
}

VOID pl_mv09_pad(VOID)
{
}

VOID pl_mv09(VOID)
{
    OBJ_MODEL_WORK* pOm;            // object being tested
    SHORT ground;                   // floor height below the player
    INT y;                          // height of the object's top
    UCHAR i;                        // object index; later the count of the effect pairs
    UCHAR* pFlg;                    // &G.Player.Damage_flg

    switch (PL_ROUTINE(3))
    {
    case 0:
        PL_ROUTINE(3) = 1;
        G.Player.Move_no = 3;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 1:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt == 0xD)
        {
            PL_ROUTINE(3) = 2;
        }
        break;
    case 2:
        pFlg = &G.Player.Damage_flg;
        G.Player.Routine_3 = 3;
        G.Player.Move_no = 4;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Timer0 = 0;
        G.Player.Spd_x = 800;
        *pFlg |= DAMAGE_FLG_BUSY;
        Add_speedXZ(0);
        G.Player.Pos_y += 500;
        ground = Sca_get_ground(&G.Player.Pos_x, 0, G.Player.nFloor, 0x100);
        G.Player.Old_x = G.Player.Pos_x;
        G.Player.Ground = ground;
        G.Player.Old_z = G.Player.Pos_z;
        G.Player.Old_y = G.Player.Pos_y;
        G.Player.nFloor = ground / -1800;
        Sca_ck_hit(&G.Player.Pos_x, G.Player.pAt_size->W, 1);
        for (i = 0; i < G.pRoom->nOmodel; i++)
        {
            pOm = &Ob_model[i];
            if (pOm->Be_flg & OM_ENABLED)
            {
                Oma_ck_oba(OM_PL, pOm, 1);
            }
        }
        pOm = Oma_get_in_om(OM_PL, 0x1C2);
        if (pOm != 0)
        {
            y = pOm->M.t[1] - 1800;
            if (G.Player.Ground >= y && y >= G.Player.Pos_y)
            {
                ground = pOm->M.t[1] - 1800;
                G.Player.Ground = ground;
                G.Player.nFloor = ground / -1800;
                G.Player.Old_x = pOm->M.t[0];
                G.Player.Old_z = pOm->M.t[2];
                Oma_pull(OM_PL, pOm);
            }
        }
        G.Player.Old_x = G.Player.Pos_x;
        G.Player.Old_z = G.Player.Pos_z;
        G.Player.Old_y = G.Player.Pos_y;
    case 3:
        ((LONG*)&G.Player.Pos_y)[0] += 90 + G.Player.Timer0++ * 50;
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Ground - 800 < ((LONG*)&G.Player.Pos_y)[0])
        {
            PL_ROUTINE(3) = 4;
        }
        break;
    case 4:
        PL_ROUTINE(3) = 5;
        G.Player.Move_no = 5;
        if ((PL_ROUTINE(2) & 0xC) > 4)
        {
            G.Player.Move_no = 6;
        }
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.pEm->Pos_y = G.pEm->Ground;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        if (G.Player.Water < G.Player.Pos_y)
        {
            i = 4;
            do
            {
                Esp_call(0x6033000, G.pEm->Cdir_y + ((i - 2) << 8), G.Player.M, &Pl_esp_ofs);
                Esp_call(0x6033000, G.pEm->Cdir_y + ((i - 2) << 8) + 0x800, G.Player.M, &Pl_esp_ofs);
            } while (i-- != 0);
        }
    case 5:
        PL_ROUTINE(3) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        PL_ROUTINE(1) = 0;
        PL_ROUTINE(2) = 0;
        PL_ROUTINE(3) = 0;
        break;
    }
}

VOID pl_mv_stairs_up_pad(VOID)
{
}

VOID pl_mv_stairs_up(VOID)
{
    UCHAR* pCnt;                    // &G.Player.Move_cnt
    INT n;                          // motion cycles left (unk09E)
    USHORT dir;                     // the player's direction, turned toward a quarter

    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Spd_x = 75;
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 1:
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if (*(SCHAR*)&G.Player.unk09E & 0x80)
        {
            dir = G.Player.Cdir_y;
            if (dir & 0x400)
            {
                G.Player.Cdir_y = dir - (UCHAR)(dir >> 2);
            }
            else
            {
                G.Player.Cdir_y = dir + (UCHAR)(dir >> 2);
            }
        }
        else
        {
            dir = G.Player.Cdir_y;
            if (dir & 0x400)
            {
                G.Player.Cdir_y = dir + (UCHAR)(dir >> 2);
            }
            else
            {
                G.Player.Cdir_y = dir - (UCHAR)(dir >> 2);
            }
        }
        if (!(((USHORT*)&G.Player.Cdir_y)[0] & 0x3E0))
        {
            ((USHORT*)&G.Player.Cdir_y)[0] &= 0xFF00;
            G.Player.Routine_3 = 2;
            G.Player.unk09E &= 7;
            G.Player.unk09E--;
            if (G.Player.Routine_2 & 2)
            {
                G.Player.Routine_1 = 12;
                G.Player.Routine_3 = 0;
            }
        }
        break;
    case 2:
        G.Player.Routine_3 = 3;
        G.Player.Move_no = 0x14;
        G.Player.Hokan_flg = 7;
        G.Player.nFloor = 7;
        G.Player.Spd_x = 10;
        G.Player.Move_cnt = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.Player.Timer0 = G.Player.Pos_y;
    case 3:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if ((ULONG)(G.Player.Move_cnt - 12) < 15)
        {
            Foot_set_pl_xyz(0, 0);
        }
        else
        {
            Foot_set_pl_xyz(0, 1);
        }
        pCnt = &G.Player.Move_cnt;
        if (*pCnt == 0xC)
        {
            G.Player.Pos_y -= 150;
        }
        if (*pCnt == 0x1C)
        {
            G.Player.Pos_y -= 150;
        }
        if (*pCnt < 0x1F)
        {
            Add_speedXZ(0);
        }
        G.Player.Ground = G.Player.Pos_y;
        if (*pCnt == 0x21)
        {
            G.Player.Pos_y = G.Player.Timer0 - 1800;
            G.Player.Timer0 = G.Player.Ground = G.Player.Pos_y;
            n = G.Player.unk09E;
            G.Player.unk09E = n - 1;
            if (n != 0)
            {
                *pCnt = 3;
            }
            else
            {
                G.Player.Routine_3 = 4;
            }
        }
        break;
    case 4:
        G.Player.Move_no = 2;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        G.Player.nFloor = -G.Player.Ground / 1800;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Routine_3 = 0;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

VOID pl_mv_stairs_down_pad(VOID)
{
}

VOID pl_mv_stairs_down(VOID)
{
    UCHAR* pCnt;                    // &G.Player.Move_cnt
    INT n;                          // motion cycles left (unk09E)

    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 0x15;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 10;
        G.Player.nFloor = 7;
        G.Player.Move_cnt = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.Player.Timer0 = G.Player.Pos_y;
    case 1:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if ((ULONG)(G.Player.Move_cnt - 11) < 15)
        {
            Foot_set_pl_xyz(0, 1);
        }
        else
        {
            Foot_set_pl_xyz(0, 0);
        }
        pCnt = &G.Player.Move_cnt;
        if (*pCnt == 0xB)
        {
            G.Player.Pos_y += 150;
        }
        if (*pCnt == 0x1B)
        {
            G.Player.Pos_y += 150;
        }
        if (*pCnt < 0x1F)
        {
            Add_speedXZ(0);
        }
        G.Player.Ground = G.Player.Pos_y;
        if (*pCnt == 0x20)
        {
            G.Player.Pos_y = G.Player.Timer0 + 1800;
            G.Player.Timer0 = G.Player.Pos_y;
            G.Player.Ground = G.Player.Pos_y;
            n = G.Player.unk09E;
            G.Player.unk09E = n - 1;
            if (n != 0)
            {
                *pCnt = 2;
            }
            else
            {
                G.Player.Routine_3 = 2;
            }
        }
        break;
    case 2:
        G.Player.Move_no = 2;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        G.Player.nFloor = -G.Player.Ground / 1800;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Routine_3 = 0;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

VOID pl_mv_step_pad(VOID)
{
}

VOID pl_mv_step(VOID)
{
    OBJ_MODEL_WORK* pOm;            // the object being climbed (G.pGet_on_om)

    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Spd_x = 75;
        G.Player.Routine_3 = 2;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 2:
        G.Player.Routine_3 = 3;
        G.Player.Move_no = 0x13;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 0x3A9;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
    case 3:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt == 0x13)
        {
            G.Player.Routine_3 = 4;
        }
        break;
    case 4:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        G.Player.Old_x = G.Player.Pos_x;
        G.Player.Old_z = G.Player.Pos_z;
        G.Player.Old_y = G.Player.Pos_y;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        if (G.Player.Routine_2)
        {
            pOm = G.pGet_on_om;
            G.Player.Old_x = pOm->M.t[0];
            G.Player.Old_z = pOm->M.t[2];
            Oma_pull(OM_PL, pOm);
        }
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Routine_3 = 0;
        break;
    }
}

VOID Foot_set_pl_xyz(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* pP;                   // the current work's body part of the foot
    MATRIX Mat;                     // world matrix of the foot in the new pose
    SHORT x;                        // x distance the foot moved
    SHORT z;                        // z distance the foot moved

    pP = G.pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&G.pEm->Cdir_x, (MATRIX*)G.pEm->M);
    CompM((MATRIX*)G.pEm->M, &pP->M, &Mat);
    CompM(&Mat, &pP[1].M, &Mat);
    pP += Foot_no * 3 + 4;
    CompM(&Mat, &pP[-2].M, &Mat);
    CompM(&Mat, &pP[-1].M, &Mat);
    CompM(&Mat, &pP->M, &Mat);
    if (Mode == 0)
    {
        G.pEm->Pos_x -= Mat.t[0] - pP->Workm.t[0];
        G.pEm->Pos_z -= Mat.t[2] - pP->Workm.t[2];
        G.pEm->Pos_y -= Mat.t[1] - pP->Workm.t[1];
    }
    else
    {
        x = Mat.t[0] - pP->Workm.t[0];
        z = Mat.t[2] - pP->Workm.t[2];
        G.pEm->Spd_x = SquareRoot0(x * x + z * z);
    }
}
