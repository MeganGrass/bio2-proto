/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\GAME.C
 */

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGTE.H>
#include <LIBGPU.H>
// the unprototyped form of Rot_vector: see SUB.H
#define GAME_C
#include "GAME.H"
#include "CD.H"
#include "CONFIG.H"
#include "CUT.H"
#include "DEBUG.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ST_SUB01.H"
#include "JOINT.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "OM.H"
#include "PLAYER.H"
#include "PSP.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "TRANS.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
LONG Model_tr_time_hcnt[2]; // VSync(1) line count before and after the timed drawing

// 32 x 480 VRAM rectangle, unused
RECT Vram_rect_unk = { 448, 0, 32, 480 };

// check byte of each item's entry in ITPS_ITP, by item id (Cd_sum_ck)
UCHAR Item_pix_sum[0x47] =
{
    0xF3,   // 0 //
    0xF3,   // 1 //
    0xF3,   // 2 //
    0xF3,   // 3 //
    0xF3,   // 4 //
    0xF3,   // 5 //
    0xFA,   // 6 //
    0xF3,   // 7 //
    0x62,   // 8 //
    0xD2,   // 9 //
    0xC1,   // 10 //
    0xC1,   // 11 //
    0xF3,   // 12 //
    0x02,   // 13 //
    0x1C,   // 14 //
    0xF6,   // 15 //
    0xF6,   // 16 //
    0xF6,   // 17 //
    0x02,   // 18 //
    0xE8,   // 19 //
    0xF7,   // 20 //
    0xD2,   // 21 //
    0x98,   // 22 //
    0x1C,   // 23 //
    0xF3,   // 24 //
    0x19,   // 25 //
    0x30,   // 26 //
    0x6C,   // 27 //
    0x15,   // 28 //
    0xF3,   // 29 //
    0xF3,   // 30 //
    0xF3,   // 31 //
    0xF3,   // 32 //
    0x16,   // 33 //
    0xF3,   // 34 //
    0xF3,   // 35 //
    0xF3,   // 36 //
    0xF3,   // 37 //
    0xF3,   // 38 //
    0x1E,   // 39 //
    0x1E,   // 40 //
    0x1E,   // 41 //
    0x1E,   // 42 //
    0x1E,   // 43 //
    0x1E,   // 44 //
    0x1E,   // 45 //
    0x1E,   // 46 //
    0x1E,   // 47 //
    0x1E,   // 48 //
    0x1E,   // 49 //
    0x1E,   // 50 //
    0x70,   // 51 //
    0xF4,   // 52 //
    0xA6,   // 53 //
    0x80,   // 54 //
    0xA6,   // 55 //
    0xA6,   // 56 //
    0xF3,   // 57 //
    0xF3,   // 58 //
    0xF3,   // 59 //
    0xF3,   // 60 //
    0xF3,   // 61 //
    0xBB,   // 62 //
    0xF4,   // 63 //
    0xF3,   // 64 //
    0x7C,   // 65 //
    0xA6,   // 66 //
    0xF3,   // 67 //
    0xF6,   // 68 //
    0x03,   // 69 //
    0xA6    // 70 //
};

// step of the item pick-up display
UCHAR Item_get_step = 0;

// corner x of the pick-up display's quad from its centre, before scaling and turning. The corners
// are top left, top right, bottom left and bottom right: 112 by 72, the size of the item's picture
SHORT Map_quad_x[4] =
{
    -56,    // 0 //
    56,     // 1 //
    -56,    // 2 //
    56      // 3 //
};

// corner y of the pick-up display's quad before scaling and turning
SHORT Map_quad_y[4] =
{
    -36,    // 0 //
    -36,    // 1 //
    36,     // 2 //
    36      // 3 //
};

static ULONG Item_get_unused0;      // unused
static ULONG Item_get_unused1;      // unused
static POLY_FT4* pItem_get_poly;    // the pick-up display's quad, one per display buffer

VOID Game_loop(VOID)
{
    static INT Stop_bak;            // Stop_flg saved over the fade in
    INT Pause;                      // debug toggle: non-zero stops the camera cut switching
    INT cnt;                        // active enemies still to process
    ULONG Stop;                     // G.Stop_flg on entry to the fade in
    ULONG* pSys;                    // &G.System_flg, written through in the fade_in block

    Pause = 0;
    Title_game_init();
    goto fade_in;    // the first pass starts with the fade in of the first room

    do
    {
        if (G.System_flg & SYS_DEBUG_MENU_GATE)
        {
            Debug_menu();
        }

        switch (Game.Doordemo_flg)
        {
        case DOORDEMO_FADE_OUT:
            if (Moji.Mess_flg & MESS_FLG_ACTIVE)
            {
                break;
            }
            Door_time_ctr = VSync(-1);    // start of the time that Set_door measures
            if (!(G.Status_flg & STAT_STATUS_SCREEN) && !(G.System_flg & SYS_SAVE_GAME))
            {
                // a room change. No fade is set up here: the main loop darkens the last picture
                // while SYS_FADE_OUT is set
                G.System_flg |= SYS_FADE_OUT;
                Bg_set_mode(BG_MODE_NONE, 0);
                G.Stop_flg = 0;
                G.System_flg |= SYS_DOOR_INIT;
                Set_door();
                goto fade_in;
            }
            // a menu screen: fade to black. Fade 0 subtracts a level that grows each frame, and
            // turns off when the level passes 0x7FFF
            Fade_set(0x200, 0x1800, 7, 0);
            Fade_adjust(0, 0, 0, 0);
            Game.Doordemo_flg = DOORDEMO_ROOM_SWAP;
            // falls through; the fade has only just started
        case DOORDEMO_ROOM_SWAP:
            if (!Fade_status(0))
            {
                break;
            }
            // hold the screen black: no step, full level
            Fade_set(0x200, 0, 7, 0);
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
            Task_sleep(2);
            G.Stop_flg = 0;
            G.System_flg |= SYS_DOOR_INIT;
            if (G.Status_flg & STAT_STATUS_SCREEN)
            {
                if (G.System_flg & SYS_CONFIG)
                {
                    G.System_flg &= ~SYS_CONFIG;
                    Task_execute(1, Config);
                }
                else
                {
                    Task_execute(1, Status_task);
                }
                // both screens suspend this task (slot 0) and signal it when they close, so
                // this sleep lasts as long as the screen is up
                Task_sleep(1);
                G.Status_flg &= ~STAT_PL_BUSY;
                G.Status_flg &= ~STAT_STATUS_SCREEN;
            }
            else if (G.System_flg & SYS_SAVE_GAME)
            {
                G.System_flg &= ~SYS_SAVE_GAME;
                Card_access(0, 0x80200000, 0, 0);    // mode 0: the save screen
            }
            Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
            // falls through
        case DOORDEMO_PLAYER_RESET:
        fade_in:
            // Routine_0 0 has Player_move run Pl_init. Stop_flg is set to 7, bits 0-2, which
            // stop nothing, so in this pass the player, the enemies and the scripts run a
            // frame. The old Stop_flg is kept for after the fade in
            pSys = &G.System_flg;
            G.Player.Routine_0 = 0;
            Stop = G.Stop_flg;
            G.Stop_flg = 7;
            *pSys &= ~SYS_DOOR_INIT;
            Stop_bak = Stop;
            // from black: the subtracted level falls from 0x7FFF until the fade turns off
            Fade_set(0x200, -0x1800, 7, 0);
            Fade_adjust(0, 0, 0xFFFFFF, 0);
            Game.Doordemo_flg = DOORDEMO_STOP_FLG_ONLY;
            break;
        case DOORDEMO_STOP_FLG_ONLY:
            // stop everything that bits 24-31 stop while the fade in lasts; bits set during the
            // frame just run are kept for afterwards
            Game.Doordemo_flg = DOORDEMO_FADE_IN;
            Stop_bak |= G.Stop_flg;
            G.Stop_flg |= 0xFF000000;
            break;
        case DOORDEMO_FADE_IN:
            if (Fade_status(0))
            {
                Game.Doordemo_flg = DOORDEMO_IDLE;
                G.Stop_flg = Stop_bak;
            }
            break;
        }

        if (!(G.Stop_flg & STOP_GAME_PROCESS))
        {
            // the word at Padd1 holds Padd1_trg in its high half: R2 newly pressed with L1 held
            if ((*(ULONG*)&G.Padd1 & ((PAD_R2 << 16) | PAD_L1)) == ((PAD_R2 << 16) | PAD_L1))
            {
                Pause ^= 1;
            }
            if (Pause == 0 && !(G.Status_flg & STAT_CAM_LOCK))
            {
                Cut_check(0);
            }
            if (!(G.Status_flg & STAT_PL_BUSY) && !(G.Stop_flg & STOP_PAD_LOCK))
            {
                // Select and Start held: the option screen; Start pressed: the status screen
                if ((G.Padd1 & (PAD_SELECT | PAD_START)) == (PAD_SELECT | PAD_START) && !(G.Status_flg & STAT_STATUS_SCREEN))
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
                    G.System_flg |= SYS_CONFIG;
                }
                if (G.Padd1_trg & PAD_START)
                {
                    G.Status_flg |= STAT_STATUS_SCREEN;
                }
                if (G.Status_flg & STAT_STATUS_SCREEN)
                {
                    // the flag, also set by a map screen area, waits while Damage_flg is not 0
                    if (G.Player.Damage_flg == 0)
                    {
                        G.Status_flg |= STAT_PL_BUSY;
                        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
                        G.Stop_flg |= 0xFF000000;
                    }
                }
            }
            Sce_scheduler();
            SetSpadStack();    // these run with their stack in the scratchpad, the fast RAM
            Die_demo();
            Enemy_move();
            Player_move();
            Om_move();
            Sce_at();
            ResetSpadStack();
            Esp_move();
            Item_get_move();
        }
        if (!(G.System_flg & SYS_PSP_TRANS))
        {
            Psp_trans();
        }

        // for this frame only, make light 2 of the cut a point light 1200 ahead of the player
        // along its heading and 800 above (y points down), fading to nothing at a distance of
        // 6000. The cut's lights (0x28 bytes) are saved at the free-work pointer, which is not
        // advanced, and put back below
        if (Game.Plight_flg)
        {
            Memcpy(G.pFree_work, &G.pRoom->pLight[G.SaveData.Cut_no], 0x28);
            SCRATCH_SV->vx = 0x4B0;
            SCRATCH_SV->vz = 0;
            Rot_vector(G.Player.Cdir_y, SCRATCH_SV, SCRATCH_SV);
            G.pRoom->pLight[G.SaveData.Cut_no].Mode[2] = 0;
            // each part of the light's colour is raised to at least an orange (210, 140, 80)
            if (G.pRoom->pLight[G.SaveData.Cut_no].Col[2][0] < 0xD2)
            {
                G.pRoom->pLight[G.SaveData.Cut_no].Col[2][0] = 0xD2;
            }
            if (G.pRoom->pLight[G.SaveData.Cut_no].Col[2][1] < 0x8C)
            {
                G.pRoom->pLight[G.SaveData.Cut_no].Col[2][1] = 0x8C;
            }
            if (G.pRoom->pLight[G.SaveData.Cut_no].Col[2][2] < 0x50)
            {
                G.pRoom->pLight[G.SaveData.Cut_no].Col[2][2] = 0x50;
            }
            G.pRoom->pLight[G.SaveData.Cut_no].Pos[2][0] = (USHORT)G.Player.Pos_x + SCRATCH_SV->vx;
            G.pRoom->pLight[G.SaveData.Cut_no].Pos[2][1] = (USHORT)G.Player.Pos_y - 0x320;
            G.pRoom->pLight[G.SaveData.Cut_no].Pos[2][2] = (USHORT)G.Player.Pos_z + SCRATCH_SV->vz;
            G.pRoom->pLight[G.SaveData.Cut_no].L[2] = 0x1770;
        }

        // draw the player and the enemies in use, and keep their positions in Old_x to Old_z.
        // Slots are gone through until Enemy_num works in use have been seen
        SetSpadStack();
        G.pEm = (ENEMY_WORK*)&G.Player;
        Joint_trans2(G.pEm);
        cnt = G.Enemy_num;
        G.Player.Old_x = G.Player.Pos_x;
        G.Player.Old_y = G.Player.Pos_y;
        G.Player.Old_z = G.Player.Pos_z;
        G.pEm = G.Enemy;
        do
        {
            if (G.pEm->Be_flg & 1)
            {
                Joint_trans2(G.pEm);
                cnt--;
                G.pEm->Old_x = G.pEm->Pos_x;
                G.pEm->Old_y = G.pEm->Pos_y;
                G.pEm->Old_z = G.pEm->Pos_z;
            }
            G.pEm++;
        } while (cnt != 0);

        // only the player and the enemies above are lit by the extra light
        if (Game.Plight_flg)
        {
            Memcpy(&G.pRoom->pLight[G.SaveData.Cut_no], G.pFree_work, 0x28);
            Game.Plight_flg = 0;
        }
        Shitai_trans();
        Om_trans();
        ResetSpadStack();
        Prim_trans();
        Scr_effect();
        Task_sleep(1);
    } while (G.System_flg & SYS_IN_GAME);

    Init_global();
    Task_lchain(0);
}

VOID Title_game_init(VOID)
{
    InitGeom();
    SetGeomOffset(160, 120);
    Bg_set_mode(BG_MODE_CLEAR, 0);
    Bg_image_set(320, 240, 0);
    Main.Vloop = 0;
    Fade_off(0);
    *(USHORT*)&G.Ctpage = 0x80F;    // Ctpage = texture page 15, Cclut = CLUT row 8

    if (G.System_flg & SYS_NEW_GAME)
    {
        // the start of each player; its x, z and floor are overwritten from Room_pos below
        if (!(G.Status_flg & STAT_PLAYER))
        {
            G.SaveData.Room_no = 0x17;
            G.Player.Pos_x = G.Player.Old_x = 0x952;
            G.Player.Pos_z = G.Player.Old_z = 0x35B1;
            G.Player.Cdir_y = -0xB58;
            G.Player.nFloor = 4;
            G.Player.Ground = -7200;
            G.SaveData.Stage_no = 0;
            G.Player.Pos_y = -7200;
        }
        else
        {
            G.SaveData.Room_no = 3;
            G.Player.Pos_x = G.Player.Old_x = -0x22B8;
            G.Player.Pos_z = G.Player.Old_z = -0x32BD;
            G.SaveData.Stage_no = 0;
            G.Player.Cdir_y = -0xB90;
            G.Player.nFloor = 0;
            G.Player.Ground = 0;
            G.Player.Pos_y = 0;
        }
        G.Player.Pos_x = Room_pos[G.SaveData.Stage_no][G.SaveData.Room_no].X;
        G.Player.Old_x = Room_pos[G.SaveData.Stage_no][G.SaveData.Room_no].X;
        G.Player.Pos_z = Room_pos[G.SaveData.Stage_no][G.SaveData.Room_no].Z;
        G.Player.Old_z = Room_pos[G.SaveData.Stage_no][G.SaveData.Room_no].Z;
        G.Player.nFloor = Room_pos[G.SaveData.Stage_no][G.SaveData.Room_no].nFloor;
        G.Player.Ground = -(G.Player.nFloor * 1800);    // floors are 1800 apart; y points down
        G.Player.Pos_y = G.Player.Ground;
    }
    else
    {
        G.Player.Id = G.SaveData.Pl_id;
        G.Player.Pos_x = G.SaveData.Pl_pos_x;
        G.Player.Pos_y = G.Player.Ground = G.SaveData.Pl_pos_y;
        G.Player.Pos_z = G.SaveData.Pl_pos_z;
        G.Player.nFloor = G.SaveData.Pl_pos_y / -1800;
    }

    G.Next_cut_no = 0;
    G.SaveData.Cut_no = 0;
    G.Stop_flg = 0;
    G.Status_flg &= STAT_PLAYER;
    G.SaveData.Change_player = G.Player.Id;
    G.System_flg |= SYS_IN_GAME;
    Snd_sys_init_sub2();
    Sce_test_init();
    Status_init();
    Esp_init_C();
    Set_stage();
    G.pFree_work = G.pFree_work_head;
    Player_set();
    Set_room();
    Die_demo_init();
    Main.Bg_chg_flg = 1;
    Bg_set_mode(BG_MODE_PICTURE, 0);
    Snd_bgm_play_ck();
    Task_sleep(1);
    Main.Vloop = 2;
}

VOID Set_door(VOID)
{
    IN_DOOR_WORK* pAot;             // door record used

    if (G.pSce_aot_on == 0)
    {
        // a jump from the debug menu
        Bg_set_mode(BG_MODE_CLEAR, 0);
        G.SaveData.Room_no_old = G.SaveData.Room_no;
        G.SaveData.Room_no = DbgMenu_wk.J_room[DbgMenu_wk.J_stage];
        G.Player.Pos_x = Room_pos[DbgMenu_wk.J_stage][G.SaveData.Room_no].X;
        G.Player.Old_x = Room_pos[DbgMenu_wk.J_stage][G.SaveData.Room_no].X;
        G.Player.Pos_z = Room_pos[DbgMenu_wk.J_stage][G.SaveData.Room_no].Z;
        G.Player.Old_z = Room_pos[DbgMenu_wk.J_stage][G.SaveData.Room_no].Z;
        G.Player.nFloor = Room_pos[DbgMenu_wk.J_stage][G.SaveData.Room_no].nFloor;
        G.Player.Pos_y = -(G.Player.nFloor * 1800);
        G.Player.Ground = G.Player.Old_y = G.Player.Pos_y;
        if (G.SaveData.Stage_no != DbgMenu_wk.J_stage)
        {
            G.SaveData.Stage_no = DbgMenu_wk.J_stage;
            Set_stage();
        }
        G.Next_cut_no = 0;
        G.SaveData.Cut_no = 0;
    }
    else
    {
        Bg_set_mode(BG_MODE_CLEAR, 0);
        Door_texture_load();
        Task_execute(1, Door_main);    // the door animates in slot 1 while this task loads
        do
        {
            Task_sleep(1);
        } while (G.System_flg & SYS_FADE_OUT);
        pAot = G.pSce_aot_on;
        G.Player.Pos_x = pAot->Next_pos_x;
        G.Player.Old_x = pAot->Next_pos_x;
        G.Player.Pos_y = pAot->Next_pos_y;
        G.Player.Old_y = pAot->Next_pos_y;
        G.Player.Pos_z = pAot->Next_pos_z;
        G.Player.Old_z = pAot->Next_pos_z;
        G.Player.Cdir_y = pAot->Next_cdir_y;
        G.Player.nFloor = pAot->Next_nfloor;
        G.Player.Ground = -(G.Player.nFloor * 1800);
        G.SaveData.Cut_no = G.Next_cut_no = pAot->Next_cut;
        G.SaveData.Room_no_old = G.SaveData.Room_no;
        G.SaveData.Room_no = pAot->Next_room;
        if (G.SaveData.Stage_no != pAot->Next_stage)
        {
            G.SaveData.Stage_no = pAot->Next_stage;
            Set_stage();
        }
    }

    Set_room();
    if (G.System_flg & SYS_DOOR_PROCESS)
    {
        // read the cut's background now, and have Bg_draw skip its own read. The room's
        // background file comes just before its first room file; each cut takes 32 sectors
        G.System_flg |= SYS_BS_READ_SKIP;
        Cd_rd_ctrl.Check_sum_flg = 2;    // bit 1: check against the background check sums
        Cd_rd_ctrl.Fsize = pBs_size[G.SaveData.Room_no][G.SaveData.Cut_no];
        Cd_rd_ctrl.Fno = Rdt_tbl[G.SaveData.Stage_no][G.SaveData.Room_no] - 1;
        Cd_rd_ctrl.Fsector = (floc[Cd_rd_ctrl.Fno].sec_high << 16) + floc[Cd_rd_ctrl.Fno].sector
                            + G.SaveData.Cut_no * 32;
        Cd_read_adr((ULONG*)BG_BS_BUF, 2, "BS");
        Cd_rd_ctrl.Check_sum_flg = 0;
    }
    Door_time_ctr = VSync(-1) - Door_time_ctr;
    while (G.System_flg & SYS_DOOR_PROCESS)
    {
        Task_sleep(1);
    }
    Bg_set_mode(BG_MODE_PICTURE, 0);
    Main.Bg_chg_flg = 1;
    Snd_bgm_play_ck();
    Task_sleep(1);
    Door_time_disp = 60;
}

VOID Item_get_move(VOID)
{
    static SCHAR Item_get_slot;     // item slot found, or -1
    static USHORT Item_get_cnt;     // frame count of the step
    static USHORT Item_get_dir;     // angle of the quad
    RECT Rect;                      // VRAM rectangle
    USHORT Col;                     // white CLUT entry
    UINT i;                         // quad
    USHORT Stop_save;               // stored to Stop_flg in step 5 without having been set
    INT y;                          // half height of the flipping quad

    switch (Item_get_step)
    {
    case 0:
        break;
    case 1:
        // the quad starts flat, though it is a textured one: its four corners all sample texel
        // (112, 0) of the 8-bit page at VRAM (960, 0). That texel, at VRAM x 1016, is cleared to
        // colour index 0, and entry 0 of the CLUT on line 489 is set to 0xFFFF, white with the
        // semi-transparency bit. So the quad shows half of what is behind it plus half of that
        // white shaded by the quad's colour (0x80 = unchanged): with the colour black, as it is
        // first drawn, it just halves the brightness of what is behind it
        Rect.x = 0x3F8;
        Rect.y = 0;
        Rect.w = 1;
        Rect.h = 1;
        G.Stop_flg |= 0xFF000000;
        pItem_get_poly = (POLY_FT4*)G.pFree_work;
        G.pFree_work += 0x140;
        ClearImage(&Rect, 0, 0, 0);
        Col = 0xFFFF;
        Rect.x = 0;
        Rect.y = 0x1E9;
        Rect.w = 1;
        Rect.h = 1;
        LoadImage(&Rect, (ULONG*)&Col);
        DrawSync(0);
        for (i = 0; i < 2; i++)
        {
            *(USHORT*)&pItem_get_poly[i].u0 = 0x70;
            *(USHORT*)&pItem_get_poly[i].u1 = 0x70;
            *(USHORT*)&pItem_get_poly[i].u2 = 0x70;
            *(USHORT*)&pItem_get_poly[i].u3 = 0x70;
            pItem_get_poly[i].clut = GetClut(0, 0x1E9);
            pItem_get_poly[i].tpage = getTPage(1, 0, 0x3C0, 0);
            SetPolyFT4(&pItem_get_poly[i]);
            SetSemiTrans(&pItem_get_poly[i], 1);
        }
        Task_execute(1, Item_get_pix_load);
        Item_get_step = 2;
        Item_get_cnt = 0;
        Item_get_dir = 0x800;
        break;
    case 2:
        // counts 0 to 16: the angle goes from half a turn to a full one, the size from 17 times
        // to 1
        Item_get_poly_set(Item_get_cnt, Item_get_dir, 0, 0);
        Item_get_dir += 0x80;
        if (++Item_get_cnt >= 0x11)
        {
            Item_get_step = 3;
            Item_get_cnt = 0;
            Item_get_dir = 0;
        }
        AddPrim(&G.Ot0[G.Cbuf_id][7], &pItem_get_poly[G.Cbuf_id]);
        break;
    case 3:
        AddPrim(&G.Ot0[G.Cbuf_id][7], &pItem_get_poly[G.Cbuf_id]);
        if (Monitor.Task[1].Tcb_status == 0)
        {
            Item_get_step = 4;
        }
        break;
    case 4:
        // half a turn about the horizontal middle line, a sixteenth of a turn a frame: the half
        // height goes from 36 through 0 to -36. A positive value puts the top corners below the
        // bottom ones, so the flip ends upright
        y = rcos(Item_get_dir) * 36 / 4096;
        Item_get_dir += 0x100;
        for (i = 0; i < 2; i++)
        {
            pItem_get_poly[i].y0 = y + 108;
            pItem_get_poly[i].y1 = y + 108;
            pItem_get_poly[i].y2 = 108 - y;
            pItem_get_poly[i].y3 = 108 - y;
        }
        // edge on: map the picture's TIM to texture page 15 (the page at (960, 0)) and CLUT row 9
        // (line 489), and give the quad its 112 by 72 texels. A texture halfword is u | v << 8.
        // The TIM is mapped once per quad, to the same place both times
        if (Item_get_cnt == 4)
        {
            for (i = 0; i < 2; i++)
            {
                *(USHORT*)&pItem_get_poly[i].u1 = 0x70;
                *(USHORT*)&pItem_get_poly[i].u2 = 0x4800;
                *(USHORT*)&pItem_get_poly[i].u0 = 0;
                *(USHORT*)&pItem_get_poly[i].u3 = 0x4870;
                pItem_get_poly[i].r0 = pItem_get_poly[i].g0 = pItem_get_poly[i].b0 = 0x80;
                SetSemiTrans(&pItem_get_poly[i], 0);
                *(USHORT*)&G.Ctpage = 0x90F;
                Mapping_tim(G.pFree_work);
            }
        }
        AddPrim(&G.Ot0[G.Cbuf_id][7], &pItem_get_poly[G.Cbuf_id]);
        if (++Item_get_cnt < 9)
        {
            break;
        }
        // falls through when the flip is over
    case 5:
        Item_get_slot = Search_item();
        G.Stop_flg = Stop_save;
        // ids 0x0E to 0x13 are double width: there is room only when the first empty slot is
        // not the last one
        if ((UCHAR)(Moji.Mess_item - 0xE) < 6)
        {
            if (Item_get_slot < (UINT)(G.SaveData.Max_item_num - 1))
            {
                Moji.Mess_item = G.Get_item_id;
                Mess_set(0, 0x100, 0, 0xFF000000);
            }
            else
            {
                Mess_set(0, 0x100, 1, 0xFF000000);
                Item_get_slot = -1;
            }
        }
        else if (Item_get_slot >= 0)
        {
            Moji.Mess_item = G.Get_item_id;
            Mess_set(0, 0x100, 0, 0xFF000000);
        }
        else
        {
            Mess_set(0, 0x100, 1, 0xFF000000);
        }
        Item_get_step = 6;
        break;
    case 6:
        AddPrim(&G.Ot0[G.Cbuf_id][7], &pItem_get_poly[G.Cbuf_id]);
        if (Moji.Mess_flg & MESS_FLG_ACTIVE)
        {
            break;
        }
        // falls through when the message has ended
    case 7:
        // bit 0 of Mess_flg is the answer, 1 = No. On Yes the message has already run
        // Item_aot_off, which hides the item's model and has done part of what is done here
        if (Item_get_slot >= 0 && !(Moji.Mess_flg & 1))
        {
            SCE_AOT* pAot = G.pAot_data;        // the item's AOT record
            ITEM_AOT_DATA* pData;   // its item data
            UCHAR Sat = pAot->Type; // the record's type byte

            pAot->Id = 0;
            // the item data follows the area's region, which is longer in a four-point record
            if (Sat & 0x80)
            {
                pData = (ITEM_AOT_DATA*)((UCHAR*)pAot + 0x14);
            }
            else
            {
                pData = (ITEM_AOT_DATA*)((UCHAR*)pAot + 0xC);
            }
            G.SaveData.Get_id = pData->Item_id;
            // the item list picture comes after the TIM in the entry that was read
            Set_item(G.Get_item_id, pData->Item_num, G.pFree_work + 0x21A0);
            Flg_on(G.SaveData.Item_flg, pData->Flg_no);
            *(USHORT*)&pData->Om_no = 0;    // one halfword store: clears Om_no and the byte after it
            Item_get_step = 0;
        }
        else
        {
            Item_get_cnt = 0;
            Item_get_dir = 0;
            Item_get_step = 8;
        }
        break;
    case 8:
        // the size goes from 16/16 to 0, upright and at the texture's own brightness.
        // Item_get_dir counts on but is not used
        Item_get_poly_set(0x10 - Item_get_cnt, 0, 1, 0x80);
        Item_get_dir += 0x80;
        if (++Item_get_cnt >= 0x11)
        {
            Item_get_step = 0;
        }
        AddPrim(&G.Ot0[G.Cbuf_id][7], &pItem_get_poly[G.Cbuf_id]);
        break;
    }
}

VOID Item_get_poly_set(USHORT Scale, USHORT Dir, INT Mode, INT Col)
{
    LONG Xy[2][4];                  // screen x and y of the four corners
    SVECTOR Sv;                     // corner being rotated
    UINT i;                         // corner or buffer

    for (i = 0; i < 4; i++)
    {
        if (Mode == 0)
        {
            Sv.vx = Map_quad_x[i] * 17 / (Scale + 1);
            Sv.vz = Map_quad_y[i] * 17 / (Scale + 1);
        }
        else
        {
            Sv.vx = Map_quad_x[i] * Scale / 16;
            Sv.vz = Map_quad_y[i] * Scale / 16;
        }
        // screen x and y are turned as vx and vz, since Rot_vector turns about the y axis
        Rot_vector(Dir, &Sv, &Sv);
        Xy[0][i] = Sv.vx + 160;
        Xy[1][i] = Sv.vz + 108;
    }
    for (i = 0; i < 2; i++)
    {
        pItem_get_poly[i].x0 = Xy[0][0];
        pItem_get_poly[i].y0 = Xy[1][0];
        pItem_get_poly[i].x1 = Xy[0][1];
        pItem_get_poly[i].y1 = Xy[1][1];
        pItem_get_poly[i].x2 = Xy[0][2];
        pItem_get_poly[i].y2 = Xy[1][2];
        pItem_get_poly[i].x3 = Xy[0][3];
        pItem_get_poly[i].y3 = Xy[1][3];
        pItem_get_poly[i].r0 = pItem_get_poly[i].g0 = pItem_get_poly[i].b0 = Col;
    }
}

VOID Item_get_pix_load(VOID)
{
    Cd_rd_ctrl.Fno = ITPS_ITP;
    Cd_rd_ctrl.Fsize = 0x3000;
    Cd_rd_ctrl.Fsector = (floc[ITPS_ITP].sec_high << 16) + floc[ITPS_ITP].sector;
    Cd_rd_ctrl.Fsector += G.Get_item_id * 6;    // six 0x800 byte sectors per item
    floc[ITPS_ITP].sum = Item_pix_sum[G.Get_item_id];    // Cd_sum_ck checks what was read against it
    Cd_read_adr(G.pFree_work, 1, "GET ITEM PIX");    // the third argument is not read
    Task_exit();
}

VOID Model_trans_time(MODEL_PACKET* pM)
{
    Model_tr_time_hcnt[0] = VSync(1);
    SortGT3_tmd(pM->pTmd, pM->pPacket + G.Cbuf_id, &pM->Poly_rgb, 0);
    SortGT4_tmd(pM->pTmd2, pM->pPacket2 + G.Cbuf_id, &pM->Poly_rgb, 0);
    Model_tr_time_hcnt[1] = VSync(1);
}
