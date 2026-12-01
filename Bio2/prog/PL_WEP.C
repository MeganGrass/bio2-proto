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
POLY_GT3* gpPl_pac_ptr;     // the player's own part 11: triangle packets
TMD_HEAD* gpPl_tmd_ptr;     // its triangle model
POLY_GT4* gpPl_pac2_ptr;    // its quadrangle packets
TMD_HEAD* gpPl_tmd2_ptr;    // its quadrangle model
POLY_GT3* pPl_wp_pac_bak;   // pPacket of the weapon file's hand, set aside when Type is 1
TMD_HEAD* pPl_wp_tmd_bak;   // its pTmd
POLY_GT4* pPl_wp_pac2_bak;  // its pPacket2
TMD_HEAD* pPl_wp_tmd2_bak;  // its pTmd2
UCHAR Pl_wp_unk_an[8];      // unknown; no code names it
UCHAR Pl_wp_unk_ar[0xA0];   // unknown; no code names it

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

// by player Id (rows for 0-7 only): destination x, y of the eight copies, from the top left of
// the player's texture page, in VRAM halfwords and lines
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

// picture that Pl_move_vram_cycle gives all copies next, 1 or 2
UCHAR Pl_move_phase = 1;

// zero offset of pl_mv09's water effects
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
    Cd_read(Plw_no[G.Player.Id] + G.Player.Type, PL_WEP_LOAD_TOP, 0);
    // the file's first word is the offset of its offset table: 0 sequence data and 1 skeleton
    // data of the weapon's motions, 2 the hand's TMD, 3 its TIM; all from the file's start
    dir = (LONG*)(*(LONG*)top + (ULONG)top);
    G.Player.pSub0_seq_t_ptr = (ULONG*)(dir[0] + (ULONG)top);
    G.Player.pSub0_kan_t_ptr = (KAN_HEAD*)(dir[1] + (ULONG)top);
    if (G.Player.Type != 0)
    {
        // the picture goes to x 100, y 224 of the player's texture page (28 halfwords by 32
        // lines; Tpage * 0x40 - 0x39C is (Tpage - 16) * 64 + 100), and its colours to 16
        // entries from x 0xE0 of VRAM line 0x1E1 + Clut, the line after the one where
        // Mapping_tim starts the player's CLUTs (0x1E0 + Clut)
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
        // the TMD's two object entries, after its 12-byte header and 28 bytes apart:
        // triangles, then quadrangles
        parts[11].Model.pTmd = (TMD_HEAD*)(adr + 0xC);
        parts[11].Model.pTmd2 = (TMD_HEAD*)(adr + 0x28);
        PresetObjectGT4_neo(hand, PresetObjectGT3_neo(hand, PL_WEP_PACKET_TOP));
        if (G.Player.Type == 1)
        {
            // weapon 1 starts out of the hand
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
    Cd_read(Plw_no[G.Player.Id] + G.Player.Type, PL_WEP_LOAD_TOP, 0);
    ResetSpadStack2();
    dir = (LONG*)(*(LONG*)top + (ULONG)top);
    G.Player.pSub0_seq_t_ptr = (ULONG*)(dir[0] + (ULONG)top);
    G.Player.pSub0_kan_t_ptr = (KAN_HEAD*)(dir[1] + (ULONG)top);
    if (G.Player.Type != 0)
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
        if (G.Player.Type == 1)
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
    ULONG near1;                    // distance of the nearest living enemy with Type bit 7 clear
    ULONG near2;                    // distance of the nearest living enemy with Type bit 7 set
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
    // walk the slots until Enemy_num slots in use have been seen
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
        if (!(pEm->Type & 0x60))
        {
            if (pEm->Life >= 0)
            {
                if (!(pEm->Type & 0x80))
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
    // with no_dead 0 this points before the first slot until it is replaced below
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
    // step round the 20 slots from the target until one qualifies or Enemy_num slots in use
    // have been passed over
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
            if (pEm->Life >= 0 && !(pEm->Type & 0x60))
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
    SHORT Hani;                     // turn limit, then the angle still to turn plus a step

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
    // Rot is the wanted rotation: vy a yaw in the heading's terms (the body faces
    // Sin_y + *pDir), vz the pitch. The flags below replace it
    Neck_Dir_ZY((VECTOR*)pP->Workm.t, &V_point, &Rot, Sin_y + pPm->Cdir_y);
    // here Neck_point_y is a yaw from the way the body faces
    if (G.pEm->Neck_flg & NECK_FLG_FIXED_ANGLE)
    {
        Rot.vx = 0;
        Rot.vy = Sin_y + (G.pEm->Neck_point_y + pPm->Cdir_y);
        Rot.vz = G.pEm->Neck_point_z;
    }
    // shaking the head: on the first call aim for the limit on one side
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

    // yaw: first keep the wanted angle within the limit either side of the way the body
    // faces. The turn from there lies outside -limit..+limit when (turn + limit), taken in
    // 0-0xFFF, is above twice the limit; bit 11 of the turn then gives the side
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
    // move the added turn one step toward the wanted angle the short way round: a step back,
    // or, with bit 11 of (angle still to turn + step) clear, a step forward. Within a step of
    // the goal, set it exactly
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
            // each swing that arrives mirrors the wanted yaw to the other side of the way the
            // body faces: new = 2 * (Sin_y + heading) - old
            {
                INT y;              // Sin_y, then the new yaw's offset from the way the body faces
                INT d;              // the work's heading

                d = *pDir;
                y = Sin_y;
                y -= G.pEm->Neck_point_y - d;
                G.pEm->Neck_point_y = Sin_y + (y + d);
            }
        }
    }
    pP->Cdir.vy += *pNow;

    // pitch, handled the same way. The angle is the part's total rotation about z (positive
    // is downward). Nodding first aims for the limit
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
        // a nod: on arrival at the limit, count it and go back to level; on arrival at level,
        // aim for the limit again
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
    // the added turns go into the matrix only; Cdir is restored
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
    // yaw as Direction_ck gives it: 0x400 or 0xC00 for a target due along z; otherwise from
    // the arctangent of z over x (catan takes the ratio with 4096 = 1.0)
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
        // the sign bit of x, moved to bit 11: half a turn for a target toward -x
        ang -= ((ULONG)x >> 20) & 0x800;
        pRot->vy = ang & 0xFFF;
    }
    // pitch: the angle of the height difference over the horizontal distance, negated. The
    // values set here first remain only when that distance is 0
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
    // The pictures lie in VRAM from 0x80 halfwords right of the player's texture page
    // ((Tpage - 0x10) * 0x40 is the page's x). Each is 64 halfwords by 128 lines, cut into
    // four 16 x 64 tiles for copies 0-3 and four below them for copies 4-7. Picture 1 starts
    // at line 0x100 and picture 2 at line 0x180. Src_y is set when a copy is used.
    // SetDrawMove takes only the packet: positions and size are the members after Code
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
        // i counts down, so this is reached at copy 4: the lower row of tiles from here on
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
    case 0:     // start the turn
        G.Player.Spd_x = 75;
        PL_ROUTINE(3) = 1;
        G.Player.Move_no = 5;
        PL_CNT = 0;
        G.Player.Hokan_flg = 7;
    case 1:     // turn, walking in place
        // frame word bit 14: a footstep; bit 12 picks the foot, giving its part number, 4 or 7
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        // each frame, turn by a quarter of the heading's offset above a multiple of 0x400
        // ((UCHAR)(dir >> 2) is the low 10 bits / 4): upward to the next multiple when the
        // offset is 0x200 or more, else downward. An upward turn that passes the multiple
        // then comes back down. Done once the offset is below 0x20; clearing the low byte
        // then leaves the exact multiple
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
    case 2:     // start the climb
        PL_ROUTINE(3) = 3;
        G.Player.Move_no = 2;
        PL_CNT = 0;
        G.Player.Hokan_flg = 7;
    case 3:     // climb; frame numbers are those of motion 2
        pCnt = &G.Player.Move_cnt;
        if (*pCnt == 0x11)
        {
            G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        }
        // on one frame the player moves forward 0x47C and up one floor at once. Player Id 15
        // does so at frame 0x63, the others at 0x1D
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
        // for every Id, so for Id 15 before its move
        if (G.Player.Move_cnt == 0x25)
        {
            G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        }
        PL_ROUTINE(3) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 4:     // finish
        // climbed onto an object: with the old position set to its centre, Oma_pull brings
        // the player back inside its top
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
    case 0:     // start motion 3
        PL_ROUTINE(3) = 1;
        G.Player.Move_no = 3;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 1:     // play it up to frame 13
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt == 0xD)
        {
            PL_ROUTINE(3) = 2;
        }
        break;
    case 2:     // leave the edge: forward 800 and down 500 at once, then find the landing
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
        // mode 1: where an object and the player overlap, the object is the one moved
        for (i = 0; i < G.pRoom->nOmodel; i++)
        {
            pOm = &Ob_model[i];
            if (pOm->Be_flg & OM_ENABLED)
            {
                Oma_ck_oba(OM_PL, pOm, 1);
            }
        }
        // Oma_get_in_om gives at most one object whose floor rectangle, widened by 450, holds
        // the player. If its top (1800 above its position) lies between the player and the
        // floor, it becomes the landing place, and Oma_pull brings the player onto it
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
    case 3:     // fall: 90 a frame at first, 50 more each frame, to within 800 of the ground
        ((LONG*)&G.Player.Pos_y)[0] += 90 + G.Player.Timer0++ * 50;
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Ground - 800 < ((LONG*)&G.Player.Pos_y)[0])
        {
            PL_ROUTINE(3) = 4;
        }
        break;
    case 4:     // land
        PL_ROUTINE(3) = 5;
        G.Player.Move_no = 5;
        // true when bit 3 is set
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
            // two fans of five water effects, ahead and behind, from -45 to +45 degrees in
            // steps of 22.5
            i = 4;
            do
            {
                Esp_call(0x6033000, G.pEm->Cdir_y + ((i - 2) << 8), G.Player.M, &Pl_esp_ofs);
                Esp_call(0x6033000, G.pEm->Cdir_y + ((i - 2) << 8) + 0x800, G.Player.M, &Pl_esp_ofs);
            } while (i-- != 0);
        }
    case 5:     // play the landing motion to its end
        PL_ROUTINE(3) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 6:     // back to normal control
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
    case 0:     // start the turn
        G.Player.Spd_x = 75;
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 1:     // turn, walking in place
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        // the step is as in pl_mv08, but its direction comes from bit 10, which tells the
        // odd quarter turns from the even ones. So the heading is drawn to a multiple of
        // 0x800 (along x), or, with bit 7 of unk09E, to an odd multiple of 0x400 (along z)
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
    case 2:     // start climbing
        G.Player.Routine_3 = 3;
        G.Player.Move_no = 0x14;
        G.Player.Hokan_flg = 7;
        // nFloor stays 7 on the stairs; the end sets it from the height
        G.Player.nFloor = 7;
        G.Player.Spd_x = 10;
        G.Player.Move_cnt = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        // Timer0 holds the height at which the current floor's cycle started
        G.Player.Timer0 = G.Player.Pos_y;
    case 3:     // climb, one cycle of the motion per floor
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        // the player is carried by the foot that is held in place: foot 0 on frames 12-26,
        // foot 1 on the others
        if ((ULONG)(G.Player.Move_cnt - 12) < 15)
        {
            Foot_set_pl_xyz(0, 0);
        }
        else
        {
            Foot_set_pl_xyz(0, 1);
        }
        // on two frames of the cycle the height also goes up 150 outright (y points down)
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
        // end of a cycle: put the height exactly one floor up; for another floor, go back to
        // frame 3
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
    case 4:     // pose with the first frame of motion 2 and return to normal control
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
    case 0:     // start, with nFloor and Timer0 as in pl_mv_stairs_up
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 0x15;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 10;
        G.Player.nFloor = 7;
        G.Player.Move_cnt = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.Player.Timer0 = G.Player.Pos_y;
    case 1:     // walk down; here foot 1 is held on frames 11-25
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if ((ULONG)(G.Player.Move_cnt - 11) < 15)
        {
            Foot_set_pl_xyz(0, 1);
        }
        else
        {
            Foot_set_pl_xyz(0, 0);
        }
        // on two frames of the cycle the height also goes down 150 outright, the counterpart of
        // the two steps on the way up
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
        // end of a cycle: one floor down exactly; another cycle starts at frame 2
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
    case 2:     // end as pl_mv_stairs_up does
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
    case 0:     // runs on into step 2, which replaces the motion and speed set here
        G.Player.Spd_x = 75;
        G.Player.Routine_3 = 2;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 2:     // start the step
        G.Player.Routine_3 = 3;
        G.Player.Move_no = 0x13;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 0x3A9;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
    case 3:     // play the motion up to frame 19
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt == 0x13)
        {
            G.Player.Routine_3 = 4;
        }
        break;
    case 4:     // one call: move forward by Spd_x and finish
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
    // compose the chain work, part 0, part 1, then the leg's three parts, which end in the
    // foot: parts 2-4 for foot 0, 5-7 for foot 1. pP->Workm still holds the foot as drawn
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
