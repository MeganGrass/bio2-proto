/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OM.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "CUT.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "ROOM.H"
#include "SCA.H"
#include "SCE0.H"
#include "SND.H"
#include "VIEW.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\SCENARIO.H"

// globals without an initialiser
OM_CC Cc_work;                  // the colour-change work
SHORT Om_fall_old_dir_x;        // the box's rotation when its fall was set up, x; not read
SHORT Om_fall_old_dir_y;        // not accessed
SHORT Om_fall_old_dir_z;        // the box's rotation when its fall was set up, z; not read
OBJ_MODEL_WORK Ob_model[32];    // the room object works
SHORT Om_fall_dir_x;            // direction the box falls along x: -1, 0 or +1
SHORT Om_fall_dir_y;            // not accessed
SHORT Om_fall_dir_z;            // direction the box falls along z: -1, 0 or +1
UCHAR Ob_unk_c[4];              // unknown; no code names it
UCHAR Om_unk_o[8];              // unknown; no code names it

// {object Id, frames per colour set, colour sets} of the colour-change objects, 0xFF ends. Id 3 is
// OM_ID_MIZU
UCHAR Om_cc_tbl[7] =
{
    0x03,    // 0 //
    0x04,    // 1 //
    0x07,    // 2 //
    0x05,    // 3 //
    0x06,    // 4 //
    0x08,    // 5 //
    0xFF     // 6 //
};

// object routines, by object Id - 1
VOID (*Om_move_tbl[5])(OBJ_MODEL_WORK*) =
{
    (VOID (*)(OBJ_MODEL_WORK*))Om_move00,    // 0 //
    (VOID (*)(OBJ_MODEL_WORK*))Om_move01,    // 1 //
    (VOID (*)(OBJ_MODEL_WORK*))Om_move02,    // 2 //
    (VOID (*)(OBJ_MODEL_WORK*))Om_move03,    // 3 //
    (VOID (*)(OBJ_MODEL_WORK*))Om_move04     // 4 //
};

VOID Om_init(UCHAR Om_no, ULONG* pTmd_adr)
{
    OBJ_MODEL_WORK* pOm;            // the object slot

    pOm = &Ob_model[Om_no];
    if (G.pOld_tmd != pTmd_adr)
    {
        G.pOld_tmd = pTmd_adr;
        Mapping_tmd(2, pTmd_adr, pOm->Tpage, pOm->Clut);
    }
    // the TMD's object entries follow its three-word head, seven words each: the first holds
    // the triangles, the second the quadrangles
    pOm->pTmd = pTmd_adr + 3;
    pOm->Routine_0 = 0;
    pOm->Routine_1 = 0;
    pOm->pTmd2 = pTmd_adr + 10;
    *(ULONG*)&pOm->Poly_rgb = 0x808080;
    G.pFree_work = (UCHAR*)PresetObjectGT3_neo((MD_WORK*)&pOm->Attribute, (ULONG*)G.pFree_work);
    G.pFree_work = (UCHAR*)PresetObjectGT4_neo((MD_WORK*)&pOm->Attribute, (ULONG*)G.pFree_work);
}

VOID Col_chg_init(VOID)
{
    OBJ_MODEL_WORK* pOm;            // object being looked at
    OBJ_MODEL_WORK* pEnd;           // end of the room's objects
    OM_CC_WORK* pCc;                // colour-change slot being set up
    OM_MOVE* pMove;                 // its VRAM move packet
    ULONG* p;                       // polygon whose CLUT is replaced
    ULONG* pPkt;                    // first polygon of the part
    ULONG Poly_num;                 // polygons of the part
    ULONG i;                        // polygon index, then display buffer
    ULONG D0;                       // index in Om_cc_tbl, then the row of the model's CLUT
    ULONG No;                       // entry number in Om_cc_tbl
    ULONG Clut;                     // CLUT id of the object's own row

    pOm = Ob_model;
    pEnd = &Ob_model[G.pRoom->nOmodel];
    for (; pOm < pEnd; pOm++)
    {
        if (pOm->Be_flg & OM_ENABLED)
        {
            for (D0 = 0; Om_cc_tbl[D0] != 0xFF; D0 += 3)
            {
                if (Om_cc_tbl[D0] == pOm->Id)
                {
                    goto found;
                }
            }
            goto next;
found:
            No = D0 / 3;
            Clut = GetClut(0x130, Cc_work.Ccol_no + 0x1E0);

            // put the new CLUT id in both buffers' packets (word 5 of an object entry is its
            // primitive count; the top half of a packet's word 3 is its CLUT id). D0 takes the
            // old CLUT's VRAM line, bits 6 and up of the id, from the first packet of each part;
            // the quadrangles' line, when there are any, is the one kept
            Poly_num = pOm->pTmd[5];
            pPkt = pOm->pPacket;
            p = pPkt;
            if (Poly_num)
            {
                D0 = pPkt[3] >> 22;
            }
            for (i = 0; i < Poly_num * 2; i++)
            {
                p[3] = (p[3] & 0xFFFF) | (Clut << 16);
                p += sizeof(POLY_GT3) / sizeof(ULONG);
            }

            Poly_num = pOm->pTmd2[5];
            pPkt = pOm->pPacket2;
            p = pPkt;
            if (Poly_num)
            {
                D0 = pPkt[3] >> 22;
            }
            for (i = 0; i < Poly_num * 2; i++)
            {
                p[3] = (p[3] & 0xFFFF) | (Clut << 16);
                p += sizeof(POLY_GT4) / sizeof(ULONG);
            }

            pCc = &Cc_work.Cc_parts[Cc_work.Ccol_no];
            pCc->Ctr = 0;
            pCc->Cc_wait = Om_cc_tbl[No + 1];
            pCc->Cc_num = Om_cc_tbl[No + 2];
            pCc->Cc_cnt = 0;
            // each move copies 16 colours from the model's CLUT line to the object's own CLUT;
            // Tex_ctr sets the source x
            for (i = 0; i < 2; i++)
            {
                pMove = &pCc->Cc_dr_move[i];
                SetDrawMove((DR_MOVE*)pMove);
                pMove->sx = 0;
                pMove->sy = D0;
                pMove->x0 = 0x130;
                pMove->y0 = Cc_work.Ccol_no + 0x1E0;
                pMove->w = 0x10;
                pMove->h = 1;
            }
            Cc_work.Ccol_no++;
        }
next:
        ;
    }
}

VOID Tex_ctr(VOID)
{
    OM_CC_WORK* pCc;                // colour-change slot
    ULONG i;                        // its index

    for (i = 0; i < Cc_work.Ccol_no; i++)
    {
        pCc = &Cc_work.Cc_parts[i];
        // colour set number times 16 colours
        pCc->Cc_dr_move[G.Cbuf_id].sx = (pCc->Cc_cnt / pCc->Cc_wait) << 4;
        pCc->Cc_cnt++;
        if (pCc->Cc_cnt == pCc->Cc_num * pCc->Cc_wait)
        {
            pCc->Cc_cnt = 0;
        }
        addPrim(G.Ot2[G.Cbuf_id], &pCc->Cc_dr_move[G.Cbuf_id]);
    }
}

VOID Om_move(VOID)
{
    OBJ_MODEL_WORK* pOm;            // object being run
    OBJ_MODEL_WORK* pOm2;           // another object
    ENEMY_WORK* pEm;                // enemy being tested
    ULONG n;                        // object index, counted down
    ULONG i;                        // index of the other object
    ULONG Num;                      // active enemies not yet seen
    SHORT Bak_x;                    // the object's x as saved to undo a refused push
    SHORT Bak_z;                    // the object's z, likewise

    n = G.pRoom->nOmodel;
    if (n)
    {
        G.Status_flg &= ~STAT_PUSH_OBJ;
        Tex_ctr();
        do
        {
            n--;
            pOm = &Ob_model[n];
            if (pOm->Be_flg & OM_ENABLED)
            {
                if (pOm->Id)
                {
                    Om_move_tbl[pOm->Id - 1](pOm);
                }
                // the enemies give way to the object
                Num = G.Enemy_num;
                pEm = G.Enemy;
                while (Num)
                {
                    if (pEm->Be_flg & 1)
                    {
                        Num--;
                        Oma_ck_oba((OBJ_MODEL_WORK*)pEm, pOm, 0);
                    }
                    pEm++;
                }
                // and the object to the other objects
                for (i = 0; i < G.pRoom->nOmodel; i++)
                {
                    pOm2 = &Ob_model[i];
                    if (pOm != pOm2 && (pOm2->Be_flg & OM_ENABLED))
                    {
                        Oma_ck_om(pOm2, pOm);
                    }
                }
                // Bak_x and Bak_z are what the labels below put back: for an OM_MO object,
                // taken after the player has moved it, so only the walls move it back
                if (pOm->Be_flg & OM_MO)
                {
                    Oma_ck_oba(OM_PL, pOm, 1);
                    Bak_x = pOm->M.t[0];
                    Bak_z = pOm->M.t[2];
                    goto restore;
                }
                Bak_x = pOm->M.t[0];
                Bak_z = pOm->M.t[2];
                if (pOm == G.pOn_om)
                {
                    Oma_pull(OM_PL, pOm);
                    goto moved;
                }
                if (pOm->Id == OM_ID_BOX && (G.Key & KEY_UP) && G.Player.nFloor == pOm->nFloor
                    && Oma_ck_front(OM_PL, pOm, 0))
                {
                    pOm->Push_cnt++;
                }
                else
                {
                    pOm->Push_cnt = 0;
                }
                // a push starts when the count reaches 9. While it goes on, the count is put
                // back to 8, to reach 9 again next frame. A refused push leaves 10, so the
                // count goes on past 9 and the push is not tried again until the count has
                // restarted (or has wrapped round)
                if (!(pOm->Be_flg & OM_NO_PUSH) && pOm->Push_cnt == 9)
                {
                    // the player's overlap moves the object; a wall refuses the push
                    Oma_ck_oba(OM_PL, pOm, 1);
                    if (Sca_ck_hit_om(pOm, 2))
                    {
                        pOm->Push_cnt = 10;
                        goto restore;
                    }
                    pOm->Push_cnt = 8;
                    G.Status_flg |= STAT_PUSH_OBJ;
                    // the box stays put until the player is in the push routine
                    if (G.Player.Routine_1 != 8)
                    {
                        goto restore;
                    }
                    // an enemy in the way moves the object off it; a move in x or z refuses the push
                    Num = G.Enemy_num;
                    pEm = G.Enemy;
                    while (Num)
                    {
                        if (pEm->Be_flg & 1)
                        {
                            Num--;
                            if (Oma_ck_oba((OBJ_MODEL_WORK*)pEm, pOm, 1))
                            {
                                pOm->Push_cnt = 10;
                            }
                        }
                        pEm++;
                    }
                    for (i = 0; i < G.pRoom->nOmodel; i++)
                    {
                        pOm2 = &Ob_model[i];
                        if (pOm != pOm2 && (pOm2->Be_flg & OM_ENABLED))
                        {
                            if (Oma_ck_om(pOm2, pOm))
                            {
                                pOm->Push_cnt = 10;
                                goto restore;
                            }
                        }
                    }
                    goto pushed;
                }
                // restore: put the object back and keep it out of the walls. pushed: push the
                // player out of it. moved: remember where it is, for next frame
restore:
                pOm->M.t[0] = Bak_x;
                pOm->M.t[2] = Bak_z;
                Sca_ck_hit_om(pOm, 2);
pushed:
                Oma_ck_oba(OM_PL, pOm, 0);
moved:
                pOm->Old_x = pOm->M.t[0];
                pOm->Old_y = pOm->M.t[1];
                pOm->Old_z = pOm->M.t[2];
                if (pOm->Id == OM_ID_BOX && pOm->Routine_0 == 0
                    && (Sca_get_floor_type(OM_POS(pOm), 450, pOm->nFloor) & 2))
                {
                    Om_set_fall_dir(pOm);
                    pOm->Routine_0 = 1;
                    pOm->Routine_1 = 0;
                }
            }
            pOm->Water = 0;
        } while (n);
    }
}

VOID Om_trans(VOID)
{
    MATRIX M;                       // light matrix, then the view matrix of the object
    OBJ_MODEL_WORK* pOm;            // object being drawn
    ULONG Cnt;                      // object index
    UCHAR nOmodel;                  // objects in the room
    ULONG Toumei;                   // 1 to draw semi-transparent

    nOmodel = G.pRoom->nOmodel;
    if (!(G.System_flg & SYS_GAME_OVER))
    {
        Cnt = 0;
        while (Cnt < nOmodel)
        {
            pOm = &Ob_model[Cnt];
            Cnt++;
            if (pOm->Be_flg & OM_ENABLED)
            {
                RotMatrix(&pOm->Cdir, &pOm->M);
                CompM(pOm->pSuper, &pOm->M, &pOm->Workm);
                // the box's position is its base: its model is drawn 900 higher (y points down)
                if (pOm->Id == OM_ID_BOX)
                {
                    pOm->Workm.t[1] -= 900;
                }
                Set_light((VECTOR*)pOm->Workm.t);
                SetColorMatrix(&Shitai_color_mat);
                // the light matrix turned into the object's own coordinates
                MulMatrix0(&Shitai_light_mat, &pOm->Workm, &M);
                SetLightMatrix(&M);
                CompM(&GsWSMATRIX, &pOm->Workm, &M);
                SetRotMatrix(&M);
                SetTransMatrix(&M);

                Toumei = 0;
                if (pOm->Attribute & OM_SEMI_TRANSP)
                {
                    Toumei = 1;
                }
                if (pOm->Id == OM_ID_MIZU)
                {
                    Mizu_trans(pOm, Toumei);
                }
                else if (Hit_ck_point4(pOm->Workm.t, G.Cccut))
                {
                    if (pOm->Attribute & OM_LIGHT_OFF)
                    {
                        SortGT3_lno((TMD_HEAD*)pOm->pTmd, (POLY_GT3*)pOm->pPacket + G.Cbuf_id,
                                     &pOm->Poly_rgb, Toumei);
                        SortGT4_lno((TMD_HEAD*)pOm->pTmd2, (POLY_GT4*)pOm->pPacket2 + G.Cbuf_id,
                                     &pOm->Poly_rgb, Toumei);
                    }
                    else
                    {
                        SortGT3_neo((TMD_HEAD*)pOm->pTmd, (POLY_GT3*)pOm->pPacket + G.Cbuf_id,
                                     &pOm->Poly_rgb, Toumei);
                        SortGT4_neo((TMD_HEAD*)pOm->pTmd2, (POLY_GT4*)pOm->pPacket2 + G.Cbuf_id,
                                     &pOm->Poly_rgb, Toumei);
                    }
                }
            }
        }
    }
}

VOID Om_move00(VOID)
{
}

VOID Om_move01(VOID)
{
}

VOID Om_move02(VOID)
{
}

VOID Om_move03(OBJ_MODEL_WORK* pOm)
{
    switch (pOm->Routine_0)
    {
    case 0:
        break;
    case 1:
        Om_move_box(pOm);
        break;
    }
}

VOID Om_move_box(OBJ_MODEL_WORK* pOm)
{
    static SHORT Pos_spd;           // horizontal speed along the fall direction
    static SHORT Pos_spd_add;       // horizontal acceleration per frame (zero once the drop starts)
    static SHORT Dir_spd;           // tilt speed of the box
    static SHORT Dir_spd_add;       // tilt acceleration per frame
    static SHORT Fall_spd;          // vertical fall speed
    static SHORT Dir_sum;           // tilt total; the step passing 0x400 (a quarter turn) is trimmed
    static SHORT Ground;            // ground height under the box, read once, on the drop's first frame
    static SVECTOR Add_dir;         // rotation added to the box this frame
    static UCHAR In_water_flg;      // set once the box has entered the water
    VECTOR Water_pos;               // position of a splash effect

    switch (pOm->Routine_1)
    {
    case 0:     // set up the fall
        Pos_spd = Pos_spd_add = 13;
        Dir_spd_add = 8;
        Dir_sum = 0;
        Dir_spd = 0;
        Add_dir.vx = 0;
        Add_dir.vy = 0;
        Add_dir.vz = 0;
        Fall_spd = 0;
        In_water_flg = 0;
        pOm->Routine_1 = 1;
        pOm->Routine_2 = 0;
        // fall through
    case 1:     // slide and tip; from the 13th frame (counted in Routine_2) also drop
        pOm->M.t[0] += Pos_spd * Om_fall_dir_x;
        pOm->M.t[2] += Pos_spd * Om_fall_dir_z;

        // tip about the level axis across the way it goes, top foremost, up to a quarter turn
        if (Dir_sum < 0x400)
        {
            Dir_sum += Dir_spd;
            if (Dir_sum > 0x400)
            {
                Dir_spd += 0x400 - Dir_sum;
            }
            Add_dir.vx = Dir_spd * -Om_fall_dir_z;
            Add_dir.vz = Om_fall_dir_x * Dir_spd;
        }
        else
        {
            Add_dir.vx = Add_dir.vz = 0;
        }
        Dir_spd += Dir_spd_add;
        Pos_spd += Pos_spd_add;

        pOm->Routine_2++;
        if (pOm->Routine_2 >= 13)
        {
            Pos_spd_add = 0;
            pOm->M.t[1] += Fall_spd;
            Fall_spd += 160;

            if (pOm->Routine_2 == 13)
            {
                Ground = Sca_get_ground(OM_POS(pOm), 0, 8, 0x200);
                pOm->Old_x = pOm->M.t[0];
                pOm->Old_z = pOm->M.t[2];
                pOm->nFloor = Ground / -1800;
            }

            if (In_water_flg == 0 && pOm->Water)
            {
                if (pOm->Water < pOm->M.t[1])
                {
                    In_water_flg = 1;
                    Snd_se_stad(0x2080000, OM_POS(pOm));

                    // twelve splashes (effect 6, type 2) round the edge of a square of side
                    // 1800 about the box. The heading of each goes with its place: 0 on the
                    // +z side, 0x400 on +x, 0x800 on -z, 0xC18 on -x, and between these at
                    // the corners
                    Water_pos.vy = pOm->M.t[1];
                    Water_pos.vx = pOm->M.t[0] + 900;
                    Water_pos.vz = pOm->M.t[2] + 900;
                    Esp_call(0x06022000, 0x200, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] + 225;
                    Esp_call(0x06022000, 0x400, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 225;
                    Esp_call(0x06022000, 0x400, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 900;
                    Esp_call(0x06022000, 0x600, &GsIDMATRIX, &Water_pos);
                    Water_pos.vx = pOm->M.t[0] + 225;
                    Water_pos.vz = pOm->M.t[2] + 900;
                    Esp_call(0x06022000, 0, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 900;
                    Esp_call(0x06022000, 0x800, &GsIDMATRIX, &Water_pos);
                    Water_pos.vx = pOm->M.t[0] - 225;
                    Water_pos.vz = pOm->M.t[2] + 900;
                    Esp_call(0x06022000, 0, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 900;
                    Esp_call(0x06022000, 0x800, &GsIDMATRIX, &Water_pos);
                    Water_pos.vx = pOm->M.t[0] - 900;
                    Water_pos.vz = pOm->M.t[2] + 900;
                    Esp_call(0x06022000, 0xE18, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] + 225;
                    Esp_call(0x06022000, 0xC18, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 225;
                    Esp_call(0x06022000, 0xC18, &GsIDMATRIX, &Water_pos);
                    Water_pos.vz = pOm->M.t[2] - 900;
                    Esp_call(0x06022000, 0xA00, &GsIDMATRIX, &Water_pos);
                }
            }

            if (Ground < pOm->M.t[1])
            {
                pOm->M.t[1] = Ground;
                pOm->Routine_1 = 2;
            }
        }
        else
        {
            // before the drop, sink a little while tipping
            pOm->M.t[1] += (SHORT)(Pos_spd / 3);
        }
        break;

    case 2:     // landed: hop up and on, tipping a little further
        if (pOm->Water == 0)
        {
            Snd_se_stad(0x2060000, OM_POS(pOm));
        }
        pOm->M.t[1] -= 30;
        pOm->M.t[0] += Om_fall_dir_x * 20;
        pOm->M.t[2] += Om_fall_dir_z * 20;
        Add_dir.vx = -(Om_fall_dir_z * 30);
        Add_dir.vz = Om_fall_dir_x * 30;
        pOm->Routine_1++;
        break;

    case 3:     // come down again, tipping back, and end the fall
        pOm->M.t[1] += 30;
        pOm->M.t[0] += Om_fall_dir_x * 20;
        pOm->M.t[2] += Om_fall_dir_z * 20;
        Add_dir.vx = Om_fall_dir_z * 30;
        Add_dir.vz = -(Om_fall_dir_x * 30);
        pOm->Routine_0 = 0;
        break;
    }

    Rot_add_matrix(pOm, &Add_dir);
}

VOID Om_move04(VOID)
{
}
