/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PLAYER.C
 */

#define _PLAYER_C_

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "ATTACK.H"
#include "CD.H"
#include "ST_SUB01.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "OM.H"
#include "OMA.H"
#include "PL_SCE.H"
#include "PL_WEP.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\SCENARIO.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
AT_POS Pl_atari_ofs_adj;    // the player's turned hit offset

static inline VOID Pl_model_load(UCHAR* pPld, INT top, UCHAR Tpage, UCHAR Clut)
{
    G.Player.pSeq_t_ptr = (ULONG*)(pPld + PLD_OFS(0));
    G.Player.pKan_t_ptr = (KAN_HEAD*)(pPld + PLD_OFS(1));
    G.Player.Clut = Clut;
    G.Player.Tpage = Tpage;
    G.Player.pTmd = (ULONG*)(pPld + PLD_OFS(2));
    G.Cclut = Clut;
    G.Ctpage = Tpage;
}

// the player's hit size
AT_SIZE Pl_at_size_data = { 0, -1530, 0, 450, 1530, 450 };

// the player's hit size
AT_SIZE* Pl_at_size = &Pl_at_size_data;

// walking, by player Id: {speed, turn rate}
UCHAR Subpl_walk[16][2] =
{
    { 0x4B, 0x30 },    // 0 //
    { 0x4B, 0x30 },    // 1 //
    { 0x4B, 0x30 },    // 2 //
    { 0x4B, 0x30 },    // 3 //
    { 0x46, 0x30 },    // 4 //
    { 0x46, 0x30 },    // 5 //
    { 0x46, 0x30 },    // 6 //
    { 0x46, 0x30 },    // 7 //
    { 0x4B, 0x30 },    // 8 //
    { 0x4B, 0x30 },    // 9 //
    { 0x4B, 0x30 },    // 10 //
    { 0x4B, 0x30 },    // 11 //
    { 0x46, 0x30 },    // 12 //
    { 0x46, 0x30 },    // 13 //
    { 0x46, 0x30 },    // 14 //
    { 0x32, 0x30 }     // 15 //
};

// walking backward, by player Id: {speed, turn rate}
UCHAR Subpl_back[16][2] =
{
    { 0x46, 0x30 },    // 0 //
    { 0x46, 0x30 },    // 1 //
    { 0x46, 0x30 },    // 2 //
    { 0x46, 0x30 },    // 3 //
    { 0x41, 0x30 },    // 4 //
    { 0x41, 0x30 },    // 5 //
    { 0x41, 0x30 },    // 6 //
    { 0x41, 0x30 },    // 7 //
    { 0x46, 0x30 },    // 8 //
    { 0x46, 0x30 },    // 9 //
    { 0x46, 0x30 },    // 10 //
    { 0x46, 0x30 },    // 11 //
    { 0x41, 0x30 },    // 12 //
    { 0x41, 0x30 },    // 13 //
    { 0x41, 0x30 },    // 14 //
    { 0x23, 0x30 }     // 15 //
};

// turning, by player Id: {speed, turn rate}
UCHAR Subpl_dir[16][2] =
{
    { 0x00, 0x60 },    // 0 //
    { 0x00, 0x60 },    // 1 //
    { 0x00, 0x60 },    // 2 //
    { 0x00, 0x60 },    // 3 //
    { 0x00, 0x60 },    // 4 //
    { 0x00, 0x60 },    // 5 //
    { 0x00, 0x60 },    // 6 //
    { 0x00, 0x60 },    // 7 //
    { 0x00, 0x60 },    // 8 //
    { 0x00, 0x60 },    // 9 //
    { 0x00, 0x60 },    // 10 //
    { 0x00, 0x60 },    // 11 //
    { 0x00, 0x60 },    // 12 //
    { 0x00, 0x60 },    // 13 //
    { 0x00, 0x60 },    // 14 //
    { 0x00, 0x50 }     // 15 //
};

// stepping backward, by player Id: {speed, turn rate}; Plc_dest reads the turn rate
UCHAR Subpl_ato[16][2] =
{
    { 0x3C, 0x30 },    // 0 //
    { 0x3C, 0x30 },    // 1 //
    { 0x3C, 0x30 },    // 2 //
    { 0x3C, 0x30 },    // 3 //
    { 0x37, 0x30 },    // 4 //
    { 0x37, 0x30 },    // 5 //
    { 0x37, 0x30 },    // 6 //
    { 0x37, 0x30 },    // 7 //
    { 0x3C, 0x30 },    // 8 //
    { 0x3C, 0x30 },    // 9 //
    { 0x3C, 0x30 },    // 10 //
    { 0x3C, 0x30 },    // 11 //
    { 0x37, 0x30 },    // 12 //
    { 0x37, 0x30 },    // 13 //
    { 0x37, 0x30 },    // 14 //
    { 0x1E, 0x28 }     // 15 //
};

// running, by player Id: {speed, turn rate}
UCHAR Subpl_run[16][2] =
{
    { 0xC8, 0x48 },    // 0 //
    { 0xC8, 0x48 },    // 1 //
    { 0xC8, 0x48 },    // 2 //
    { 0xC8, 0x48 },    // 3 //
    { 0xD2, 0x48 },    // 4 //
    { 0xD2, 0x48 },    // 5 //
    { 0xD2, 0x48 },    // 6 //
    { 0xD2, 0x48 },    // 7 //
    { 0xC8, 0x48 },    // 8 //
    { 0xC8, 0x48 },    // 9 //
    { 0xC8, 0x48 },    // 10 //
    { 0xC8, 0x48 },    // 11 //
    { 0xD2, 0x48 },    // 12 //
    { 0xD2, 0x48 },    // 13 //
    { 0xD2, 0x48 },    // 14 //
    { 0x78, 0x40 }     // 15 //
};

// unused
UCHAR Pl_unused_data0[4] = { 0 };

// player model path, unused
CHAR Pld_name[40] = "d:/bio2/psx/data/pl00.bin";

// player file number by Id
USHORT Pld_no[16] =
{
    PL00_PLD, // 0 //
    PL00_PLD, // 1 //
    PL00_PLD, // 2 //
    PL00_PLD, // 3 //
    PL04_PLD, // 4 //
    PL04_PLD, // 5 //
    PL04_PLD, // 6 //
    PL04_PLD, // 7 //
    PL00_PLD, // 8 //
    PL00_PLD, // 9 //
    PL00_PLD, // 10 //
    PL00_PLD, // 11 //
    PL00_PLD, // 12 //
    PL00_PLD, // 13 //
    PL00_PLD, // 14 //
    0         // 15 //
};

// player routines, by Routine_0
VOID (*Pl_routine_0[8])(VOID) =
{
    (VOID (*)(VOID))Pl_init,         // 0 //
    (VOID (*)(VOID))Pl_move,         // 1 //
    (VOID (*)(VOID))Pl_damage,       // 2 //
    (VOID (*)(VOID))Pl_die,          // 3 //
    (VOID (*)(VOID))Pl_Scenario,     // 4 //
    (VOID (*)(VOID))Pl_Em_damage,    // 5 //
    (VOID (*)(VOID))Pl_Em_die,       // 6 //
    (VOID (*)(VOID))Pl_dead          // 7 //
};

// pad routines, by Routine_1
VOID (*Pl_mv_pad[16])(VOID) =
{
    (VOID (*)(VOID))pl_mv00_pad,              // 0 //
    (VOID (*)(VOID))pl_mv01_pad,              // 1 //
    (VOID (*)(VOID))pl_mv02_pad,              // 2 //
    (VOID (*)(VOID))pl_mv04_pad,              // 3 //
    (VOID (*)(VOID))pl_mv03_pad,              // 4 //
    (VOID (*)(VOID))pl_mv_nop05_pad,          // 5 //
    (VOID (*)(VOID))pl_mv_nop06_pad,          // 6 //
    (VOID (*)(VOID))pl_mv05_pad,              // 7 //
    (VOID (*)(VOID))pl_mv0a_pad,              // 8 //
    (VOID (*)(VOID))pl_mv08_pad,              // 9 //
    (VOID (*)(VOID))pl_mv09_pad,              // 10 //
    (VOID (*)(VOID))pl_mv_stairs_up_pad,      // 11 //
    (VOID (*)(VOID))pl_mv_stairs_down_pad,    // 12 //
    (VOID (*)(VOID))pl_mv_step_pad,           // 13 //
    (VOID (*)(VOID))pl_mv_nop0e_pad,          // 14 //
    (VOID (*)(VOID))pl_mv_nop0f_pad           // 15 //
};

// move routines, by Routine_1
VOID (*Pl_mv[16])(VOID) =
{
    (VOID (*)(VOID))pl_mv00,              // 0 //
    (VOID (*)(VOID))pl_mv01,              // 1 //
    (VOID (*)(VOID))pl_mv02,              // 2 //
    (VOID (*)(VOID))pl_mv04,              // 3 //
    (VOID (*)(VOID))pl_mv03,              // 4 //
    (VOID (*)(VOID))pl_mv_nop05,          // 5 //
    (VOID (*)(VOID))pl_mv_nop06,          // 6 //
    (VOID (*)(VOID))pl_mv05,              // 7 //
    (VOID (*)(VOID))pl_mv0a,              // 8 //
    (VOID (*)(VOID))pl_mv08,              // 9 //
    (VOID (*)(VOID))pl_mv09,              // 10 //
    (VOID (*)(VOID))pl_mv_stairs_up,      // 11 //
    (VOID (*)(VOID))pl_mv_stairs_down,    // 12 //
    (VOID (*)(VOID))pl_mv_step,           // 13 //
    (VOID (*)(VOID))pl_mv_nop0e,          // 14 //
    (VOID (*)(VOID))pl_mv_nop0f           // 15 //
};

// weapon routines, by Sc_id
VOID (*pl_mv05_w_tbl[20])(VOID) =
{
    0,                             // 0 //
    (VOID (*)(VOID))pl_mv05_w0,    // 1 //
    (VOID (*)(VOID))pl_mv05_w0,    // 2 //
    (VOID (*)(VOID))pl_mv05_w1,    // 3 //
    (VOID (*)(VOID))pl_mv05_w1,    // 4 //
    (VOID (*)(VOID))pl_mv05_w1,    // 5 //
    (VOID (*)(VOID))pl_mv05_w1,    // 6 //
    (VOID (*)(VOID))pl_mv05_w1,    // 7 //
    (VOID (*)(VOID))pl_mv05_w1,    // 8 //
    (VOID (*)(VOID))pl_mv05_w1,    // 9 //
    (VOID (*)(VOID))pl_mv05_w1,    // 10 //
    (VOID (*)(VOID))pl_mv05_w1,    // 11 //
    (VOID (*)(VOID))pl_mv05_w2,    // 12 //
    (VOID (*)(VOID))pl_mv05_w1,    // 13 //
    0,                             // 14 //
    0,                             // 15 //
    0,                             // 16 //
    0,                             // 17 //
    0,                             // 18 //
    (VOID (*)(VOID))pl_mv05_w2     // 19 //
};

// unused
ULONG Pl_unused_data1[4] = { 0 };

// by Sc_id - 1: turn rate raising, turn rate holding, frame after which firing can be left,
// foot held still with player Id bit 2 clear and set
UCHAR Pl_weapon_data[20][5] =
{
    { 0x18, 0x30, 0x00, 0x01, 0x01 },    // 0 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 1 //
    { 0x18, 0x30, 0x07, 0x01, 0x01 },    // 2 //
    { 0x18, 0x30, 0x07, 0x01, 0x01 },    // 3 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 4 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 5 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 6 //
    { 0x18, 0x30, 0x0A, 0x00, 0x01 },    // 7 //
    { 0x18, 0x30, 0x0A, 0x01, 0x00 },    // 8 //
    { 0x18, 0x30, 0x0A, 0x01, 0x00 },    // 9 //
    { 0x18, 0x30, 0x0A, 0x01, 0x00 },    // 10 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 11 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 12 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 13 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 14 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 15 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 16 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 },    // 17 //
    { 0x18, 0x30, 0x0A, 0x01, 0x01 },    // 18 //
    { 0x00, 0x00, 0x00, 0x00, 0x00 }     // 19 //
};

// weapon steps 0-2, by Routine_2; steps 3-5 are Pl_fire_rtn[0] to [2]
VOID (*pl_mv05_w1_tbl[3])(VOID) =
{
    (VOID (*)(VOID))pl_mv05_w1_t0,    // 0 //
    (VOID (*)(VOID))pl_mv05_w1_t1,    // 1 //
    (VOID (*)(VOID))pl_mv05_w1_t2     // 2 //
};

// fire routines by Sc_id; [0] to [2] are weapon steps 3 to 5
VOID (*Pl_fire_rtn[20])(VOID) =
{
    (VOID (*)(VOID))pl_mv05_w1_t3,     // 0 //
    (VOID (*)(VOID))pl_mv05_w1_t4,     // 1 //
    (VOID (*)(VOID))pl_mv05_w1_t5,     // 2 //
    (VOID (*)(VOID))pl_w03_t2_fire,    // 3 //
    (VOID (*)(VOID))pl_w03_t2_fire,    // 4 //
    (VOID (*)(VOID))pl_w05_t2_fire,    // 5 //
    (VOID (*)(VOID))pl_w05_t2_fire,    // 6 //
    (VOID (*)(VOID))pl_w07_t2_fire,    // 7 //
    (VOID (*)(VOID))pl_w08_t2_fire,    // 8 //
    (VOID (*)(VOID))pl_w09_t2_fire,    // 9 //
    (VOID (*)(VOID))pl_w0a_t2_fire,    // 10 //
    (VOID (*)(VOID))pl_w0b_t2_fire,    // 11 //
    (VOID (*)(VOID))pl_w0c_t2_fire,    // 12 //
    (VOID (*)(VOID))pl_w0d_t2_fire,    // 13 //
    0,                                 // 14 //
    0,                                 // 15 //
    0,                                 // 16 //
    0,                                 // 17 //
    0,                                 // 18 //
    (VOID (*)(VOID))pl_w13_t2_fire     // 19 //
};

// weapon steps of pl_mv05_w2, by Routine_2
VOID (*pl_mv05_w2_tbl[5])(VOID) =
{
    (VOID (*)(VOID))pl_mv05_w2_t0,    // 0 //
    (VOID (*)(VOID))pl_mv05_w2_t1,    // 1 //
    (VOID (*)(VOID))pl_mv05_w2_t2,    // 2 //
    (VOID (*)(VOID))pl_mv05_w2_t3,    // 3 //
    (VOID (*)(VOID))pl_mv05_w2_t4     // 4 //
};

// weapon steps of pl_mv05_w0, by Routine_2
VOID (*pl_mv05_w0_tbl[5])(VOID) =
{
    (VOID (*)(VOID))pl_mv05_w0_t0,    // 0 //
    (VOID (*)(VOID))pl_mv05_w0_t1,    // 1 //
    (VOID (*)(VOID))pl_mv05_w0_t2,    // 2 //
    (VOID (*)(VOID))pl_mv05_w0_t3,    // 3 //
    (VOID (*)(VOID))pl_mv05_w0_t4     // 4 //
};

// unused
ULONG Pl_unused_data2[12] = { 0 };

// damage routines, by G.Player.Routine_1
VOID (*Pl_dm[6])(VOID) =
{
    (VOID (*)(VOID))pl_dm00,      // 0 //
    (VOID (*)(VOID))pl_dm00_1,    // 1 //
    (VOID (*)(VOID))pl_dm01,      // 2 //
    (VOID (*)(VOID))pl_dm01_1,    // 3 //
    (VOID (*)(VOID))pl_dm02,      // 4 //
    (VOID (*)(VOID))pl_dm03       // 5 //
};

VOID Player_set(VOID)
{
    UCHAR* pPld = (UCHAR*)PLD_ADDR; // the player file's load address
    INT top;                        // offset of the file's offset table
    UCHAR clut;                     // G.Cclut, kept across the model set up
    UCHAR tpage;                    // G.Ctpage, kept the same way
    ULONG* pTmd;                    // header of the player's model
    PARTS_W* pParts;               // the player's body parts

    G.Player.Poly_rgb = 0x808080;
    *(ULONG*)&G.Player.Routine_0 = 0;
    Cd_read(Pld_no[G.Player.Id], pPld, 1, "PLD");
    top = *(INT*)pPld;
    clut = G.Cclut;
    tpage = G.Ctpage;
    Pl_model_load(pPld, top, 0x17, 1);
    Mapping_tim(pPld + PLD_OFS(3));
    Mapping_tmd(2, G.Player.pTmd, 0x17, 1);
    G.Cclut = clut;
    G.Ctpage = tpage;
    pTmd = G.Player.pTmd;
    G.Player.pTmd = pTmd + 3;
    G.Player.pTmd2 = pTmd + 10;
    PartsWork_set((ENEMY_WORK*)&G.Player, pPld + PLD_OFS(3));
    PartsWork_link((ENEMY_WORK*)&G.Player, PLD_WORK_ADDR);
    G.Random = 0x1C3;
    pParts = G.Player.pSin_parts_ptr;
    gpPl_tmd_ptr = pParts[11].Model.pTmd;
    gpPl_tmd2_ptr = pParts[11].Model.pTmd2;
    gpPl_pac_ptr = pParts[11].Model.pPacket;
    gpPl_pac2_ptr = pParts[11].Model.pPacket2;
    G.Player.pAt_size = Pl_at_size;
    G.Player.pAt_pos = &Pl_atari_ofs_adj;
    G.Player.Sc_id = ((G.Player.Id & 4) >> 2) + 3;
    if (G.Player.Id == 0xF)
    {
        G.Player.Sc_id = 0;
    }
    Pl_move_vram_init();
    if (G.Player.Id == 0)
    {
        Snd_sys_core_set(0);
    }
    else
    {
        Snd_sys_core_set(1);
    }
    Pl_weapon_ch();
    Snd_sys_arms_set(G.Player.Sc_id, G.pFree_work);
    G.Player.Life = 100;
    G.Player.Status_flg = 0;
}

VOID Pl_model_reset(VOID)
{
    UCHAR* pPld = (UCHAR*)PLD_ADDR; // the player file's load address
    INT top;                        // offset of the file's offset table
    UCHAR clut;                     // G.Cclut, kept across the model set up
    UCHAR tpage;                    // G.Ctpage, kept the same way
    ULONG* pTmd;                    // header of the player's model
    PARTS_W* pParts;               // the player's body parts

    G.Player.Poly_rgb = 0x808080;
    *(ULONG*)&G.Player.Routine_0 = 0;
    top = *(INT*)pPld;
    clut = G.Cclut;
    tpage = G.Ctpage;
    Pl_model_load(pPld, top, 0x17, 1);
    Mapping_tim(pPld + PLD_OFS(3));
    Mapping_tmd(2, G.Player.pTmd, 0x17, 1);
    G.Cclut = clut;
    G.Ctpage = tpage;
    pTmd = G.Player.pTmd;
    G.Player.pTmd = pTmd + 3;
    G.Player.pTmd2 = pTmd + 10;
    // pPld moves on to the TIM data
    pPld += PLD_OFS(3);
    PartsWork_set((ENEMY_WORK*)&G.Player, pPld);
    PartsWork_link((ENEMY_WORK*)&G.Player, PLD_WORK_ADDR);
    pParts = G.Player.pSin_parts_ptr;
    gpPl_tmd_ptr = pParts[11].Model.pTmd;
    gpPl_tmd2_ptr = pParts[11].Model.pTmd2;
    gpPl_pac_ptr = pParts[11].Model.pPacket;
    gpPl_pac2_ptr = pParts[11].Model.pPacket2;
    Pl_move_vram_init();
}

VOID Pl_init(VOID)
{
    PARTS_W* pParts;               // the player's body parts (neck set up)
    PARTS_W* pBody;                // the player's body parts (extra parts set up)
    PARTS_W* pSetA;                // the body parts whose part 15 is set up for player Ids 0-2
    PARTS_W* pSetB;                // the body parts whose part 15 is set up for player Ids 4-6

    G.Player.Move_no = 0;
    *(ULONG*)&G.Player.Routine_0 = 1;
    G.Player.Neck_no = 8;
    G.Player.Move_cnt = 0;
    G.Player.unk092 = 0;
    G.Player.Damage_flg = 0;
    G.Player.Poison_down = 0;
    G.Player.Neck_flg = 0;
    G.Player.Sce_flg = 0;
    G.Player.Down_cnt = 0;
    G.Player.unk1D0 = 0;
    G.Player.unk1D1 = 0;
    G.Room_player_flg &= 0xFFFC;
    pParts = G.Player.pSin_parts_ptr;
    pParts[8].Free.Neck.N_rot_y = 0;
    pParts[8].Free.Neck.Add_dir_y = 0x60;
    pParts[8].Free.Neck.Add_dir_z = 0x60;
    pParts[8].Free.Neck.L_rot_y = 0x200;
    pParts[8].Free.Neck.N_rot_z = 0;
    pParts[8].Free.Neck.L_rot_z = 0x138;
    Kage_work_set(0, 0, 500, 600, &G.Player.Kage, 0x808080);
    if (G.Player.Id == 0 || G.Player.Id == 1 || G.Player.Id == 2)
    {
        pSetA = G.pEm->pSin_parts_ptr;
        pSetA[15].pSuper = &G.pEm->pSin_parts_ptr[2].Workm;
        pSetA[15].pOya = &G.pEm->pSin_parts_ptr[2];
        pSetA[15].M.t[0] = -9;
        pSetA[15].M.t[1] = 102;
        pSetA[15].M.t[2] = -148;
        pSetA[15].Cdir.vx = 0;
        pSetA[15].Cdir.vy = 0;
        pSetA[15].Cdir.vz = 0;
        RotMatrix(&pSetA[15].Cdir, &pSetA[15].M);
        G.pEm->pSin_parts_ptr[16].Be_flg = 0;
    }
    if (G.Player.Id == 4 || G.Player.Id == 5 || G.Player.Id == 6)
    {
        pSetB = G.pEm->pSin_parts_ptr;
        pSetB[15].Be_flg = 0;
        pSetB[15].pSuper = &G.pEm->pSin_parts_ptr[14].Workm;
        pSetB[15].pOya = &G.pEm->pSin_parts_ptr[14];
        pSetB[15].M.t[0] = -2;
        pSetB[15].M.t[1] = 340;
        pSetB[15].M.t[2] = 117;
        pSetB[15].Cdir.vx = 0;
        pSetB[15].Cdir.vy = 0;
        pSetB[15].Cdir.vz = 0;
        RotMatrix(&pSetB[15].Cdir, &pSetB[15].M);
        G.pEm->pSin_parts_ptr[16].Be_flg = 0;
        pBody = G.Player.pSin_parts_ptr;
        pBody[17].M.t[0] = -115;
        pBody[17].M.t[1] = -346;
        pBody[18].M.t[0] = -45;
        pBody[18].M.t[1] = -32;
        pBody[19].M.t[0] = -101;
        pBody[19].M.t[1] = 97;
        pBody[20].M.t[0] = -1;
        pBody[20].M.t[1] = 106;
        pBody[17].M.t[2] = 0;
        pBody[17].Free.Neck.N_rot_y = 0;
        pBody[17].Free.Neck.N_rot_z = 0;
        pBody[17].Cdir.vy = 0;
        pBody[18].M.t[2] = 0;
        pBody[18].Free.Neck.N_rot_y = 0;
        pBody[18].Free.Neck.N_rot_z = 0;
        pBody[18].Cdir.vy = 0;
        pBody[19].M.t[2] = 0;
        pBody[19].Free.Neck.N_rot_y = 0;
        pBody[19].Free.Neck.N_rot_z = 0;
        pBody[19].Cdir.vy = 0;
        pBody[20].M.t[2] = 0;
        pBody[20].Free.Neck.N_rot_y = 0;
        pBody[20].Free.Neck.N_rot_z = 0;
        pBody[17].Be_flg |= 0x40;
        pBody[18].Be_flg |= 0x40;
        pBody[19].Be_flg |= 0x40;
        pBody[20].Cdir.vy = 0;
        pBody[20].Be_flg |= 0x40;
    }
    G.Player.Move_no = 1;
    G.Player.Move_cnt = 0;
    G.Player.Hokan_flg = 0;
    Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
    Em_ck(100);
}

VOID Player_move(VOID)
{
    OBJ_MODEL_WORK* pOb;            // object under the player

    G.pEm = (ENEMY_WORK*)&G.Player;
    G.SaveData.Player_life = G.Player.Life;
    if (!(G.Stop_flg & STOP_PLAYER_MOVE))
    {
        G.Room_player_flg &= ~ROOM_PF_FIRE;
        Pl_routine_0[G.Player.Routine_0]();
        Oba_ck_em();
        G.pOn_om = 0;
        G.Status_flg &= ~STAT_ON_OBJ;
        pOb = Oma_get_in_om(OM_PL, 0x12);
        if (pOb != 0 && pOb->nFloor + 1 == G.Player.nFloor)
        {
            G.pOn_om = pOb;
            G.Status_flg |= STAT_ON_OBJ;
        }
        Oma_pl_step_ck((ENEMY_WORK*)&G.Player);
        if (!(G.Status_flg & STAT_ON_OBJ))
        {
            Oba_set_ofs((ENEMY_WORK*)&G.Player);
            Sca_ck_hit(&G.Player.Pos_x, G.Player.pAt_size->W, 1);
        }
        Rot_neck();
        if (G.Player.Id & 4)
        {
            Op_PartsSort05((ENEMY_WORK*)&G.Player);
        }
        G.Player.Water = 0;
    }
    if (!(G.Player.Be_flg & 0x400))
    {
        MulKage(&G.Player.Kage, G.Player.Ground);
    }
}

VOID Pl_move(VOID)
{
    G.Player.Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    if (G.Player.Routine_1 != 7)
    {
        if ((UCHAR)Em_ck(4000))
        {
            G.Player.Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
    }
    if (G.Player.Status_flg & 7)
    {
        UCHAR cnt = G.Player.Poison_down;  // timer of the periodic damage

        G.Player.Poison_down = cnt - 1;
        if (cnt == 0)
        {
            G.Player.Poison_down = 0x78;
            if (G.Player.Status_flg & 4)
            {
                G.Player.Poison_down = 8;
            }
            G.Player.Life -= 2;
            if (G.Player.Life < 0 && !(G.Player.Status_flg & 4))
            {
                G.Player.Life = 1;
            }
        }
    }
    Pl_mv_pad[G.Player.Routine_1]();
    Pl_mv[G.Player.Routine_1]();
}

// copied to an unused local by two of the pad routines
static const SVECTOR Pl_svec = { 630, 0, 0, 0 };

VOID pl_mv00_pad(VOID)
{
    SVECTOR vec = Pl_svec;          // not used after the copy of Pl_svec
    VECTOR pos;                     // unused

    if (G.Key & KEY_UP)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x101;
        if (G.Key & KEY_RUN)
        {
            *(ULONG*)&G.Player.Routine_0 = 0x201;
        }
    }
    else if (G.Key & KEY_DOWN)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x401;
    }
    else if (G.Key & (KEY_RIGHT | KEY_LEFT))
    {
        *(ULONG*)&G.Player.Routine_0 = 0x301;
    }
    else
    {
        if (G.Key_trg & KEY_INSPECT)
        {
            if (Oma_pl_updown_ck())
            {
                return;
            }
            if (Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL))
            {
                return;
            }
        }
        if (G.Key & KEY_AIM)
        {
            if (G.Player.Sc_id != 0)
            {
                *(ULONG*)&G.Player.Routine_0 = 0x701;
            }
        }
    }
}

VOID pl_mv00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 3;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Timer0 = (Rnd() & 0x1F) + 0x5A;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        // fall through
    case 1:
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if ((USHORT)G.Player.Timer0-- == 0)
        {
            G.Player.Routine_2 = 2;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 1;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        // fall through
    case 3:
        G.Player.Routine_2 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 2;
        G.Player.Hokan_flg = 7;
        G.Player.Timer0 = Rnd() + 0x3C;
        if (G.Player.Life < 0x32)
        {
            G.Player.Routine_2 = 9;
        }
        break;
    case 5:
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if ((USHORT)G.Player.Timer0-- == 0)
        {
            G.Player.Routine_2 = 6;
        }
        break;
    case 6:
        G.Player.Routine_2 = 7;
        G.Player.Move_no = 4;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 7:
        G.Player.Routine_2 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 8:
        G.Player.Routine_2 = 4;
        break;
    case 9:
        G.Player.Routine_2 = 10;
        G.Player.Move_no = 0x16;
        G.Player.Hokan_flg = 0xF;
        if (G.Player.Life < 0x1E)
        {
            G.Player.Move_no = 0x17;
        }
        // fall through
    case 10:
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x100);
        break;
    }
}

VOID pl_mv01_pad(VOID)
{
    SVECTOR vec = Pl_svec;          // not used after the copy of Pl_svec
    VECTOR pos;                     // unused

    if (!(G.Key & (KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT)))
    {
        *(ULONG*)&G.Player.Routine_0 = 1;
        return;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += Subpl_walk[G.Player.Id][1];
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= Subpl_walk[G.Player.Id][1];
    }
    if (G.Status_flg & STAT_PUSH_OBJ)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x801;
        return;
    }
    if (G.Key_trg & KEY_INSPECT)
    {
        if (Oma_pl_updown_ck())
        {
            return;
        }
        if (Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL))
        {
            return;
        }
    }
    if ((G.Key & KEY_AIM) && G.Player.Sc_id != 0)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x701;
    }
    else if ((G.Key & (KEY_UP | KEY_RUN)) == (KEY_UP | KEY_RUN))
    {
        *(ULONG*)&G.Player.Routine_0 = 0x201;
    }
    else if (G.Key & KEY_DOWN)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x401;
    }
    else if (!(G.Key & KEY_UP))
    {
        if (G.Key & (KEY_RIGHT | KEY_LEFT))
        {
            *(ULONG*)&G.Player.Routine_0 = 0x301;
        }
    }
}

VOID pl_mv01(VOID)
{
    if (G.Player.Routine_2 == 0)
    {
        UCHAR spd = Subpl_walk[G.Player.Id][0];  // walking speed of the player Id

        G.Player.Routine_2 = 1;
        G.Player.Move_no = 5;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Player.Spd_x = spd;
    }
    if (*G.Player.pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
    if (G.Player.Id != 0xF)
    {
        if (*G.Player.pNow_seq & 0x2000)
        {
            Foot_set_pl(1, 1);
        }
        else
        {
            Foot_set_pl(1, 0);
        }
        G.Player.Spd_x = (G.Player.Spd_x >> 1) + 0x32;
    }
    Add_speedXZ(0);
}

VOID pl_mv02_pad(VOID)
{
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += Subpl_run[G.Player.Id][1];
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= Subpl_run[G.Player.Id][1];
    }
    if (G.Key_trg & KEY_INSPECT)
    {
        if (Oma_pl_updown_ck())
        {
            return;
        }
        if (Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL))
        {
            return;
        }
    }
    if (G.Player.Routine_2 < 2)
    {
        if ((G.Key & (KEY_UP | KEY_RUN)) != (KEY_UP | KEY_RUN))
        {
            G.Player.Routine_2 = 2;
        }
        else if ((G.Key & KEY_AIM) && G.Player.Sc_id != 0)
        {
            G.Player.Routine_2 = 2;
        }
    }
    else if (G.Key & KEY_UP)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x101;
    }
    else if (G.Key & KEY_DOWN)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x401;
    }
    else if (G.Key & (KEY_RIGHT | KEY_LEFT))
    {
        *(ULONG*)&G.Player.Routine_0 = 0x301;
    }
}

VOID pl_mv02(VOID)
{
    UCHAR spd;                      // running speed of the player Id

    switch (G.Player.Routine_2)
    {
    case 0:
        spd = Subpl_run[G.Player.Id][0];
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Player.Spd_x = spd;
        // fall through
    case 1:
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(1, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if (G.Player.Id != 0xF)
        {
            if (*G.Player.pNow_seq & 0x2000)
            {
                Foot_set_pl(1, 0);
            }
            else
            {
                Foot_set_pl(1, 1);
            }
            G.Player.Spd_x = (G.Player.Spd_x >> 2) + 0x96;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 3;
        G.Player.Hokan_flg = 7;
        // fall through
    case 3:
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        G.Player.Spd_x -= 0x28;
        if (G.Player.Spd_x < 0)
        {
            *(ULONG*)&G.Player.Routine_0 = 1;
        }
        break;
    }
    Add_speedXZ(0);
}

VOID pl_mv04_pad(VOID)
{
    if (!(G.Key & (KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT)))
    {
        *(ULONG*)&G.Player.Routine_0 = 1;
        return;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += Subpl_dir[G.Player.Id][1];
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= Subpl_dir[G.Player.Id][1];
    }
    if (G.Key_trg & KEY_INSPECT)
    {
        if (Oma_pl_updown_ck())
        {
            return;
        }
        if (Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL))
        {
            return;
        }
    }
    if ((G.Key & KEY_AIM) && G.Player.Sc_id != 0)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x701;
    }
    else if (G.Key & KEY_UP)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x101;
        if (G.Key & KEY_RUN)
        {
            *(ULONG*)&G.Player.Routine_0 = 0x201;
        }
    }
    else if (G.Key & KEY_DOWN)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x401;
    }
}

VOID pl_mv04(VOID)
{
    if (G.Player.Routine_2 == 0)
    {
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 5;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
    if (*G.Player.pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
}

VOID pl_mv03_pad(VOID)
{
    if (!(G.Key & (KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT)))
    {
        *(ULONG*)&G.Player.Routine_0 = 1;
        return;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += Subpl_back[G.Player.Id][1];
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= Subpl_back[G.Player.Id][1];
    }
    if (G.Key_trg & KEY_INSPECT)
    {
        if (Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL))
        {
            return;
        }
    }
    if ((G.Key & KEY_AIM) && G.Player.Sc_id != 0)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x701;
    }
    else if (G.Key & KEY_UP)
    {
        *(ULONG*)&G.Player.Routine_0 = 0x101;
        if (G.Key & KEY_RUN)
        {
            *(ULONG*)&G.Player.Routine_0 = 0x201;
        }
    }
    else if (!(G.Key & KEY_DOWN))
    {
        if (G.Key & (KEY_RIGHT | KEY_LEFT))
        {
            *(ULONG*)&G.Player.Routine_0 = 0x301;
        }
    }
}

VOID pl_mv03(VOID)
{
    if (G.Player.Routine_2 == 0)
    {
        UCHAR spd = Subpl_back[G.Player.Id][0];  // backward speed of the player Id

        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Player.Spd_x = spd;
    }
    Add_speedXZ(0x800);
    if (*G.Player.pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
}

VOID pl_mv_nop05_pad(VOID)
{
}

VOID pl_mv_nop05(VOID)
{
}

VOID pl_mv_nop06_pad(VOID)
{
}

VOID pl_mv_nop06(VOID)
{
}

VOID pl_mv05_pad(VOID)
{
}

VOID pl_mv05(VOID)
{
    G.Player.Be_flg |= 0x40000000;
    pl_mv05_w_tbl[G.Player.Sc_id]();
}

VOID pl_mv05_w1(VOID)
{
    pl_mv05_w1_tbl[G.Player.Routine_2]();
    Foot_set_pl(0, Pl_weapon_data[G.Player.Sc_id - 1][3 + ((G.Player.Id & 4) >> 2)]);
}

VOID pl_mv05_w1_t0(VOID)
{
    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.unk09F = Em_ck(30000);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        if (G.Player.unk09F & 1)
        {
            Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 200);
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        G.Player.Routine_3 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt >= 7 && (G.Key & KEY_AIM_DOWN))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
            G.Player.Status_flg = (G.Player.Status_flg & 0xBFFF) | PL_STAT_AIM_DOWN;
        }
        if (G.Player.Move_cnt >= 8 && (G.Key & KEY_AIM_UP))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
            G.Player.Status_flg = (G.Player.Status_flg & 0xBFFF) | PL_STAT_AIM_UP;
        }
        break;
    case 2:
        *(USHORT*)&G.Player.Routine_2 = 1;
        break;
    }
}

VOID pl_mv05_w1_t1(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Hokan_flg = 7;
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Move_no = ((G.Player.Status_flg >> 15) << 1) + 8 + ((G.Player.Status_flg >> 11) & 4);
    }
    if (!(G.Key & KEY_AIM))
    {
        *(USHORT*)&G.Player.Routine_2 = 3;
    }
    else if ((G.Key & KEY_AIM_UP) && !(G.Player.Status_flg & PL_STAT_AIM_UP))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_UP;
    }
    else if ((G.Key & KEY_AIM_DOWN) && !(G.Player.Status_flg & PL_STAT_AIM_DOWN))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_DOWN;
    }
    else if (!(G.Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && !(G.Player.Status_flg & PL_STAT_AIM_LEVEL))
    {
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.Routine_3 = 0;
    }
    else
    {
        if (G.Padd1_trg & PAD_L1)
        {
            *(USHORT*)&G.Player.Routine_2 = 5;
        }
        if (G.Key & KEY_AIM_FIRE)
        {
            if (Equip_item_ck())
            {
                *(USHORT*)&G.Player.Routine_2 = 2;
                return;
            }
            if (G.Key_trg & KEY_AIM_FIRE)
            {
                if (Tama_reload_ck() && G.Player.Sc_id < 9)
                {
                    *(USHORT*)&G.Player.Routine_2 = 4;
                }
                else
                {
                    Snd_se_stad(0x1010001, &G.Player.Pos_x);
                }
            }
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][1];
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][1];
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
    }
}

VOID pl_mv05_w1_t2(VOID)
{
    VECTOR vec;                     // effect position at the hand part

    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = ((G.Player.Status_flg >> 15) << 1) + 7 + ((G.Player.Status_flg >> 11) & 4);
        Pl_fire_rtn[G.Player.Sc_id]();
        G.Player.unk1D0 = 0x5A;
        G.Room_player_flg |= ROOM_PF_FIRE;
    }
    if (G.Player.Sc_id == 8 && (G.Player.Move_cnt == 3 || G.Player.Move_cnt == 5 || G.Player.Move_cnt == 7))
    {
        Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][1] >> 1;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][1] >> 1;
    }
    if (!(G.Key & KEY_AIM) && G.Player.Move_cnt > Pl_weapon_data[G.Player.Sc_id - 1][2])
    {
        *(USHORT*)&G.Player.Routine_2 = 3;
        return;
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200))
    {
        *(USHORT*)&G.Player.Routine_2 = 1;
    }
    if (G.Player.Sc_id == 9)
    {
        if (G.Player.Move_cnt == 0x13 && (G.Player.Status_flg & PL_STAT_AIM_UP))
        {
            vec.vx = 0;
            vec.vy = 300;
            vec.vz = 800;
            Esp_call(0x40D1000, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
        }
        if (G.Player.Move_cnt == 0x16 && (G.Player.Status_flg & PL_STAT_AIM_LEVEL))
        {
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 500;
            Esp_call(0x40D1000, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
        }
        if (G.Player.Move_cnt == 0x18 && (G.Player.Status_flg & PL_STAT_AIM_DOWN))
        {
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 300;
            Esp_call(0x40D1000, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
        }
    }
}

VOID pl_w03_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat = &G.Player.pSin_parts_ptr[11].Workm;  // world matrix of the weapon-hand part

    vec.vx = 140;
    vec.vy = 605;
    vec.vz = 0;
    Esp_call(0x2000800, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 145;
    vec.vy = 500;
    vec.vz = -25;
    Esp_call(0x3000C00, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 145;
    vec.vy = 265;
    vec.vz = -50;
    Esp_call(0x4000800, G.Player.Cdir_y, pMat, &vec);
    Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    Equip_item_decrease();
}

VOID pl_w05_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat = &G.Player.pSin_parts_ptr[11].Workm;  // world matrix of the weapon-hand part

    vec.vx = 140;
    vec.vy = 605;
    vec.vz = 0;
    Esp_call(0x2020800, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 145;
    vec.vy = 500;
    vec.vz = -25;
    Esp_call(0x3020C00, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 145;
    vec.vy = 265;
    vec.vz = -50;
    Esp_call(0x4020800, G.Player.Cdir_y, pMat, &vec);
    Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    Equip_item_decrease();
    Equip_item_decrease();
    Equip_item_decrease();
}

VOID pl_w07_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat = &G.Player.pSin_parts_ptr[11].Workm;  // world matrix of the weapon-hand part

    vec.vx = 140;
    vec.vy = 605;
    vec.vz = 0;
    Esp_call(0x2000E00, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 145;
    vec.vy = 500;
    vec.vz = -25;
    Esp_call(0x3001000, G.Player.Cdir_y, pMat, &vec);
    Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    Equip_item_decrease();
}

VOID pl_w08_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat = &G.Player.pSin_parts_ptr[11].Workm;  // world matrix of the weapon-hand part

    vec.vx = 160;
    vec.vy = 1320;
    vec.vz = 3;
    Esp_call(0x2030F00, G.Player.Cdir_y, pMat, &vec);
    vec.vy = 1280;
    Esp_call(0x3001400, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 160;
    vec.vy = 520;
    vec.vz = 80;
    Esp_call(0x4030920, G.Player.Cdir_y, pMat, &vec);
    Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    Equip_item_decrease();
}

VOID pl_w09_t2_fire(VOID)
{
    Equip_item_decrease();
}

VOID pl_w0a_t2_fire(VOID)
{
    Equip_item_decrease();
}

VOID pl_w0b_t2_fire(VOID)
{
    Equip_item_decrease();
}

VOID pl_w0d_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat = &G.Player.pSin_parts_ptr[11].Workm;  // world matrix of the weapon-hand part

    vec.vx = 380;
    vec.vy = 1590;
    vec.vz = -420;
    Esp_call(0x2030F00, G.Player.Cdir_y, pMat, &vec);
    vec.vy = 1490;
    Esp_call(0x3001400, G.Player.Cdir_y, pMat, &vec);
    vec.vx = 280;
    vec.vy = 400;
    vec.vz = -160;
    Esp_call(0x4030920, G.Player.Cdir_y, pMat, &vec);
    Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
    Equip_item_decrease();
}

VOID pl_mv05_w1_t3(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Status_flg &= 0x1FFF;
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= 0x18;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += 0x18;
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 1, 0x200))
    {
        G.Player.Routine_1 = 0;
        *(USHORT*)&G.Player.Routine_2 = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
}

VOID pl_mv05_w1_t4(VOID)
{
    VECTOR vec;                     // effect position

    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 0xD;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= 0x18;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += 0x18;
    }
    if (G.Player.Sc_id == 7 && G.Player.Move_cnt == 10)
    {
        vec.vx = 145;
        vec.vy = 500;
        vec.vz = -25;
        Esp_call(0x4060800, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200))
    {
        *(USHORT*)&G.Player.Routine_2 = 1;
        Tama_reload();
        Snd_se_stad(0x1030001, &G.Player.Pos_x);
    }
}

VOID pl_mv05_w1_t5(VOID)
{
    SCHAR ok;                       // next target's slot + 1, or 0

    if (G.Player.Routine_3 == 0)
    {
        G.Player.Hokan_flg = 7;
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Move_no = ((G.Player.Status_flg >> 15) << 1) + 8 + ((G.Player.Status_flg >> 11) & 4);
        ok = Em_ck_next(30000);
        G.Player.unk09F = ok;
        if (ok == 0)
        {
            *(USHORT*)&G.Player.Routine_2 = 0x101;
            G.Player.Hokan_flg = 0;
            return;
        }
    }
    Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 200);
    if (!(G.Key & KEY_AIM))
    {
        *(USHORT*)&G.Player.Routine_2 = 3;
    }
    else
    {
        if (Goto00_ck((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 100) == 0)
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
    }
}

VOID pl_mv05_w2(VOID)
{
    pl_mv05_w2_tbl[G.Player.Routine_2]();
    Foot_set_pl(0, 1);
}

VOID pl_mv05_w2_t0(VOID)
{
    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.unk09F = Em_ck(30000);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        if (G.Player.unk09F & 1)
        {
            Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0xC0);
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= 0x18;
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += 0x18;
        }
        G.Player.Routine_3 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if (G.Player.Move_cnt >= 8 && (G.Key & KEY_AIM_DOWN))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
            G.Player.Status_flg = (G.Player.Status_flg & 0xBFFF) | PL_STAT_AIM_DOWN;
        }
        if (G.Player.Move_cnt >= 9 && (G.Key & KEY_AIM_UP))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
            G.Player.Status_flg = (G.Player.Status_flg & 0xBFFF) | PL_STAT_AIM_UP;
        }
        break;
    case 2:
        *(USHORT*)&G.Player.Routine_2 = 1;
        break;
    }
}

VOID pl_mv05_w2_t1(VOID)
{
    INT low;                        // 1 while PL_STAT_AIM_DOWN is set
    INT no;                         // base motion number

    if (G.Player.Routine_3 == 0)
    {
        G.Player.Hokan_flg = 7;
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        no = (G.Player.Status_flg >> 15) * 3 + 9;
        if (G.Player.Status_flg & PL_STAT_AIM_DOWN)
        {
            low = 1;
        }
        else
        {
            low = 0;
        }
        G.Player.Move_no = no + low * 6;
    }
    if (!(G.Key & KEY_AIM))
    {
        *(USHORT*)&G.Player.Routine_2 = 3;
    }
    else if ((G.Key & KEY_AIM_UP) && !(G.Player.Status_flg & PL_STAT_AIM_UP))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_UP;
    }
    else if ((G.Key & KEY_AIM_DOWN) && !(G.Player.Status_flg & PL_STAT_AIM_DOWN))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_DOWN;
    }
    else if (!(G.Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && !(G.Player.Status_flg & PL_STAT_AIM_LEVEL))
    {
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.Routine_3 = 0;
    }
    else
    {
        if (G.Key & KEY_AIM_FIRE)
        {
            if (Equip_item_ck())
            {
                *(USHORT*)&G.Player.Routine_2 = 2;
                G.Player.Move_cnt = 0;
                G.Player.unk09E = 0;
                return;
            }
            if ((G.Key_trg & KEY_AIM_FIRE) && G.Player.Sc_id == 0x12)
            {
                if (Tama_reload_ck())
                {
                    *(USHORT*)&G.Player.Routine_2 = 4;
                }
                else
                {
                    Snd_se_stad(0x1010001, &G.Player.Pos_x);
                }
            }
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= 0x30;
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += 0x30;
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
    }
}

VOID pl_mv05_w2_t2(VOID)
{
    switch (G.Player.Routine_3)
    {
    case 0:
        {
            INT low;                    // 1 while PL_STAT_AIM_DOWN is set
            INT no;                     // base motion number

            G.Player.Routine_3 = 1;
            G.Player.Hokan_flg = 7;
            no = (G.Player.Status_flg >> 15) * 3 + 7;
            if (G.Player.Status_flg & PL_STAT_AIM_DOWN)
            {
                low = 1;
            }
            else
            {
                low = 0;
            }
            G.Player.Move_no = no + low * 6;
        }
        // fall through
    case 1:
        G.Player.unk1D0 = 0x5A;
        G.Room_player_flg |= ROOM_PF_FIRE;
        Pl_fire_rtn[G.Player.Sc_id]();
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= 0x18;
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += 0x18;
        }
        if (!(G.Key & KEY_AIM))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
            break;
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if ((G.Key & KEY_AIM_UP) && !(G.Player.Status_flg & PL_STAT_AIM_UP))
        {
            G.Player.Routine_3 = 0;
            G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_UP;
        }
        else if ((G.Key & KEY_AIM_DOWN) && !(G.Player.Status_flg & PL_STAT_AIM_DOWN))
        {
            G.Player.Routine_3 = 0;
            G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_DOWN;
        }
        else if (!(G.Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && !(G.Player.Status_flg & PL_STAT_AIM_LEVEL))
        {
            G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
            G.Player.Routine_3 = 0;
        }
        else if (!(G.Key & KEY_AIM_FIRE))
        {
            G.Player.Routine_3 = 2;
        }
        break;
    case 2:
        {
            INT low;                    // 1 while PL_STAT_AIM_DOWN is set
            INT no;                     // base motion number

            G.Player.Routine_3 = 3;
            G.Player.Move_cnt = 0;
            G.Player.Hokan_flg = 7;
            no = (G.Player.Status_flg >> 15) * 3 + 8;
            if (G.Player.Status_flg & PL_STAT_AIM_DOWN)
            {
                low = 1;
            }
            else
            {
                low = 0;
            }
            G.Player.Move_no = no + low * 6;
        }
        // fall through
    case 3:
        if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200))
        {
            *(USHORT*)&G.Player.Routine_2 = 1;
        }
        break;
    }
}

VOID pl_w0c_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat;                   // world matrix of the weapon-hand part
    INT side;                       // 1 when player Id bit 2 is set
    INT side2;                      // the same, for the third effect

    if (G.Player.Move_cnt % 3 == 0)
    {
        pMat = &G.Player.pSin_parts_ptr[11].Workm;
        side = G.Player.Id;
        if (side & 4)
        {
            side = 1;
        }
        else
        {
            side = 0;
        }
        vec.vx = 70 - side * 10;
        vec.vy = 1050 - side * 30;
        vec.vz = -60 - side * 30;
        Esp_call(0x2010800, G.Player.Cdir_y, pMat, &vec);
        if (G.Player.Move_cnt % 6 == 0)
        {
            Esp_call(0x3000B00, G.Player.Cdir_y, pMat, &vec);
        }
    }
    if ((SCHAR)((SCHAR)G.Player.unk09E % 7) == 0)
    {
        vec.vy = 100;
        if (G.Player.Id & 4)
        {
            side2 = 1;
        }
        else
        {
            side2 = 0;
        }
        vec.vx = 200 - side2 * 40;
        vec.vz = -20 - side2 * 40;
        Esp_call(0x4000800, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
    }
    G.Player.unk09E++;
    if (!(G.Player.Move_cnt & 4))
    {
        if (Equip_item_decrease())
        {
            Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
        }
        else
        {
            G.Player.Routine_3 = 2;
            Snd_se_stad(0x1010001, &G.Player.Pos_x);
        }
    }
}

VOID pl_w13_t2_fire(VOID)
{
    VECTOR vec;                     // effect position
    MATRIX* pMat;                   // world matrix of the weapon-hand part
    INT side;                       // 1 when player Id bit 2 is set

    if (G.Player.Move_cnt % 3 == 0)
    {
        pMat = &G.Player.pSin_parts_ptr[11].Workm;
        vec.vx = 65;
        vec.vy = 1300;
        if (G.Player.Id & 4)
        {
            side = 1;
        }
        else
        {
            side = 0;
        }
        vec.vz = 90 - side * 160;
        Esp_call(0x2010800, G.Player.Cdir_y, pMat, &vec);
        if (G.Player.Move_cnt % 6 == 0)
        {
            vec.vx = 65;
            vec.vy = 1300;
            if (G.Player.Id & 4)
            {
                side = 1;
            }
            else
            {
                side = 0;
            }
            vec.vz = 90 - side * 160;
            Esp_call(0x3000B00, G.Player.Cdir_y, pMat, &vec);
        }
    }
    if ((SCHAR)((SCHAR)G.Player.unk09E % 7) == 0)
    {
        vec.vx = 145;
        vec.vy = 530;
        vec.vz = 25;
        Esp_call(0x4000800, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[11].Workm, &vec);
    }
    G.Player.unk09E++;
    if (!(G.Player.Move_cnt & 4))
    {
        if (Equip_item_decrease())
        {
            Weapon_at_ck(G.Player.Sc_id, (SVECTOR*)G.pEm->pAt_pos);
        }
        else
        {
            G.Player.Routine_3 = 2;
            Snd_se_stad(0x1010001, &G.Player.Pos_x);
        }
    }
}

VOID pl_mv05_w2_t3(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= 0x18;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += 0x18;
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 1, 0x200))
    {
        G.Player.Routine_1 = 0;
        *(USHORT*)&G.Player.Routine_2 = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
}

VOID pl_mv05_w2_t4(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 0xF;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= 0x18;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += 0x18;
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200))
    {
        *(USHORT*)&G.Player.Routine_2 = 1;
        Tama_reload();
        Snd_se_stad(0x1030001, &G.Player.Pos_x);
    }
}

VOID pl_mv05_w0(VOID)
{
    if (*(USHORT*)&G.Player.Routine_2 == 0)
    {
        if (!(G.Player.Be_flg & 0x4000))
        {
            G.Player.Routine_2 = 4;
        }
    }
    pl_mv05_w0_tbl[G.Player.Routine_2]();
}

VOID pl_mv05_w0_t0(VOID)
{
    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.unk09F = Em_ck(5000);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        if (G.Player.unk09F & 1)
        {
            Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0xC0);
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        G.Player.Routine_3 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(USHORT*)&G.Player.Routine_2 = 1;
        break;
    }
    Foot_set_pl(0, 0);
}

VOID pl_mv05_w0_t1(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Hokan_flg = 7;
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Move_no = ((G.Player.Status_flg >> 15) << 1) + 8 + ((G.Player.Status_flg >> 11) & 4);
    }
    if (!(G.Key & KEY_AIM))
    {
        *(USHORT*)&G.Player.Routine_2 = 3;
    }
    else if ((G.Key & KEY_AIM_UP) && !(G.Player.Status_flg & PL_STAT_AIM_UP))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_UP;
    }
    else if ((G.Key & KEY_AIM_DOWN) && !(G.Player.Status_flg & PL_STAT_AIM_DOWN))
    {
        G.Player.Routine_3 = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_DOWN;
    }
    else if (!(G.Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && !(G.Player.Status_flg & PL_STAT_AIM_LEVEL))
    {
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.Routine_3 = 0;
    }
    else if (G.Key & KEY_AIM_FIRE)
    {
        *(USHORT*)&G.Player.Routine_2 = 2;
    }
    else
    {
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][1];
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][1];
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        Foot_set_pl(0, 0);
    }
}

VOID pl_mv05_w0_t2(VOID)
{
    SVECTOR pos;                    // position of the weapon-hand part, for the hit test

    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = ((G.Player.Status_flg >> 15) << 1) + 7 + ((G.Player.Status_flg >> 11) & 4);
        Snd_se_stad(0x1050001, &G.Player.Pos_x);
    }
    if ((ULONG)(G.Player.Move_cnt - 6) < 6)
    {
        pos.vx = G.Player.pSin_parts_ptr[11].Workm.t[0];
        pos.vy = G.Player.pSin_parts_ptr[11].Workm.t[1];
        pos.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
        Weapon_at_ck(G.Player.Sc_id, &pos);
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200))
    {
        *(USHORT*)&G.Player.Routine_2 = 1;
    }
    Foot_set_pl(0, 1);
}

VOID pl_mv05_w0_nop(VOID)
{
}

VOID pl_mv05_w0_t3(VOID)
{
    if (G.Player.Routine_3 == 0)
    {
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 6;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Status_flg &= 0x1FFF;
    }
    if (G.Key & KEY_LEFT)
    {
        G.Player.Cdir_y -= 0x18;
    }
    if (G.Key & KEY_RIGHT)
    {
        G.Player.Cdir_y += 0x18;
    }
    if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 1, 0x200))
    {
        G.Player.Routine_1 = 0;
        *(USHORT*)&G.Player.Routine_2 = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
    }
    Foot_set_pl(0, 0);
}

VOID pl_mv05_w0_t4(VOID)
{
    PARTS_W* parts;                // the player's body parts

    switch (G.Player.Routine_3)
    {
    case 0:
        G.Player.Routine_3 = 1;
        G.Player.Move_no = 0xD;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Status_flg = (G.Player.Status_flg & 0x1FFF) | PL_STAT_AIM_LEVEL;
        G.Player.unk09F = Em_ck(2000);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        Snd_se_stad(0x1080001, &G.Player.Pos_x);
    case 1:
        if (G.Player.unk09F & 1)
        {
            Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0xC0);
        }
        if (G.Key & KEY_LEFT)
        {
            G.Player.Cdir_y -= Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        if (G.Key & KEY_RIGHT)
        {
            G.Player.Cdir_y += Pl_weapon_data[G.Player.Sc_id - 1][0];
        }
        G.Player.Routine_3 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        if (*G.Player.pNow_seq & 0x10000)
        {
            parts = G.Player.pSin_parts_ptr;
            parts[11].Model.pTmd = pPl_wp_tmd_bak;
            parts[11].Model.pTmd2 = pPl_wp_tmd2_bak;
            parts[11].Model.pPacket = pPl_wp_pac_bak;
            parts[11].Model.pPacket2 = pPl_wp_pac2_bak;
            G.Player.Be_flg |= 0x4000;
            G.pEm->pSin_parts_ptr[15].Be_flg = 0;
        }
        break;
    case 2:
        *(USHORT*)&G.Player.Routine_2 = 1;
        break;
    }
    Foot_set_pl(0, 0);
}

VOID pl_mv0a_pad(VOID)
{
    if (!(G.Key & 0x10) || !(G.Status_flg & STAT_PUSH_OBJ))
    {
        if (G.Player.Routine_2 == 5)
        {
            G.Player.Routine_2 = 6;
            G.Player.Move_no = 0x11;
            G.Player.Move_cnt = 0;
            G.Player.Hokan_flg = 7;
        }
    }
}

VOID pl_mv0a(VOID)
{
    ULONG flg;                      // sequence flag word of this frame
    USHORT dir;                     // heading before the step toward a multiple of 0x400, in step 3

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
    case 1:
        flg = *G.Player.pNow_seq;
        if (flg & 0x4000)
        {
            Snd_se_walk(0, 7 - ((flg & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        {
            USHORT d = G.Player.Cdir_y;  // heading before this step toward a multiple of 0x400

            if (d & 0x200)
            {
                G.Player.Cdir_y = d + (UCHAR)(d >> 2);
            }
            else
            {
                G.Player.Cdir_y = d - (UCHAR)(d >> 2);
            }
        }
        if (!(G.Player.Cdir_y & 0x3E0))
        {
            G.Player.Routine_2 = 2;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 0x11;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 3:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        dir = G.Player.Cdir_y;
        if (dir & 0x3E0)
        {
            if (dir & 0x200)
            {
                G.Player.Cdir_y = dir + (UCHAR)(dir >> 2);
            }
            else
            {
                G.Player.Cdir_y = dir - (UCHAR)(dir >> 2);
            }
        }
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 0x12;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 5:
        if (G.Player.Move_cnt == 1)
        {
            Snd_se_stad(0x2070000, &G.Player.Pos_x);
        }
        Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (*G.pEm->pNow_seq & 0x2000)
        {
            Foot_set_pl(0, 0);
        }
        break;
    case 6:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x200);
        break;
    case 7:
        *(ULONG*)&G.Player.Routine_0 = 1;
        break;
    }
}

VOID pl_mv_nop0e_pad(VOID)
{
}

VOID pl_mv_nop0e(VOID)
{
}

VOID pl_mv_nop0f_pad(VOID)
{
}

VOID pl_mv_nop0f(VOID)
{
}

VOID Pl_damage(VOID)
{
    if (G.Player.Routine_2 == 0)
    {
        G.Player.Kage.unk00 = 0;
        G.Player.Ground = G.Player.nFloor * -1800;
    }
    Pl_dm[G.Player.Routine_1]();
}

VOID pl_dm00(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 10;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Spd_x = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4000001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    case 1:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

VOID pl_dm00_1(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 10;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Spd_x = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4000001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    case 1:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

VOID pl_dm01(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 8;
        G.Player.Spd_x = 200;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.unk09E = 50;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4010001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    case 1:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
    Add_speedXZ(0x800);
    G.Player.Spd_x -= *(SCHAR*)&G.Player.unk09E;
    if (G.Player.Spd_x < 0)
    {
        G.Player.Spd_x = 0;
    }
}

VOID pl_dm01_1(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 9;
        G.Player.Spd_x = 200;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.unk09E = 50;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4020001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    case 1:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
    Add_speedXZ(0);
    G.Player.Spd_x -= *(SCHAR*)&G.Player.unk09E;
    if (G.Player.Spd_x < 0)
    {
        G.Player.Spd_x = 0;
    }
}

VOID pl_dm02(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 0xD;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 1000;
        G.Player.unk09E = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4010001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY;
    case 1:
        G.Player.Spd_x -= G.Player.Move_cnt * 15;
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0x800);
        Floor_high_ck(&G.Player.Pos_x, G.Player.pAt_size->W, &G.Player.unk09E);
        if (*(SCHAR*)&G.Player.unk09E)
        {
            PL_ROUTINE(2) = 5;
        }
        break;
    case 2:
        PL_ROUTINE(2) = 3;
        G.Player.Move_no = 0xE;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        Snd_se_stad(0x4010001, &G.Player.Pos_x);
    case 3:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0x800);
        G.Player.Spd_x -= 15;
        if (G.Player.Spd_x < 0)
        {
            G.Player.Spd_x = 0;
        }
        break;
    case 4:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_flg = 0;
        break;
    case 5:
        PL_ROUTINE(2) = 6;
        G.Player.Move_no = 0xF;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        Snd_se_stad(0x4010001, &G.Player.Pos_x);
        G.Status_flg |= STAT_BG_HOLD;
    case 6:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 7:
        PL_ROUTINE(2) = 8;
        G.Player.Move_no = 0x10;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 8:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 9:
        PL_ROUTINE(2) = 10;
        G.Player.Move_no = 0xB;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 10:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x200);
        break;
    case 11:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_flg = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

VOID pl_dm03(VOID)
{
    UCHAR* pCnt;                    // &G.Player.Move_cnt

    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 0xC;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 500;
        G.Player.unk09E = 0;
        G.Player.unk09F = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4010001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY;
    case 1:
        pCnt = &G.Player.Move_cnt;
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        if (*pCnt < 0xF)
        {
            G.Player.Spd_x -= *(SCHAR*)&G.Player.unk09F * 5;
            G.Player.unk09F++;
            Floor_high_ck(&G.Player.Pos_x, G.Player.pAt_size->W, &G.Player.unk09E);
            if (*(SCHAR*)&G.Player.unk09E)
            {
                G.Player.Spd_x = 0;
            }
            Add_speedXZ(0);
        }
        break;
    case 2:
        PL_ROUTINE(2) = 3;
        G.Player.Move_no = 0x10;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Status_flg |= STAT_BG_HOLD;
    case 3:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        PL_ROUTINE(2) = 5;
        G.Player.Move_no = 0xB;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    case 5:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x200);
        break;
    case 6:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_flg = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

VOID Pl_die(VOID)
{
    if (G.Player.Routine_2 == 0)
    {
        G.Player.Kage.unk00 = 0;
        G.Player.Ground = G.Player.nFloor * -1800;
    }
    pl_die00();
}

VOID pl_die00(VOID)
{
    switch (PL_ROUTINE(2))
    {
    case 0:
        PL_ROUTINE(2) = 1;
        G.Player.Move_no = 7;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Spd_x = 0;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4030001, &G.Player.Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
    case 1:
        PL_ROUTINE(2) += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        Snd_se_walk(2, 0);
        *(USHORT*)&G.Player.Routine_0 = 7;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Pl_Em_damage(VOID)
{
    if (PL_ROUTINE(2) == 0)
    {
        G.Player.Kage.unk00 = 0;
        G.Player.Ground = G.Player.nFloor * -1800;
    }
    G.pPldamage_Em[G.Player.pEnemy_ptr->Id - 0x10]();
}

VOID Pl_Em_die(VOID)
{
    if (PL_ROUTINE(2) == 0)
    {
        G.Player.Kage.unk00 = 0;
        G.Player.Ground = G.Player.nFloor * -1800;
    }
    G.pPldie_Em[G.Player.pEnemy_ptr->Id - 0x10]();
}

VOID Pl_dead(VOID)
{
    KAGE_WORK* pK;                  // the player's shadow
    UCHAR* pRtn;                    // &G.Player.Routine_1
    INT n;                          // frames left (unk09E)

    pRtn = &G.Player.Routine_1;
    switch (*pRtn)
    {
    case 0:
        pK = &G.Player.Kage;
        G.Player.unk09E = 120;
        *(ULONG*)&G.Player.Kage.Prim[0].r0 = (*(ULONG*)&G.Player.Kage.Prim[0].r0 & 0xFF000000) | 0xFFFF38;
        *(ULONG*)&G.Player.Kage.Prim[1].r0 = (*(ULONG*)&G.Player.Kage.Prim[1].r0 & 0xFF000000) | 0xFFFF38;
    case 1:
        pK->Half_x += 12;
        pK->Half_z += 12;
        n = ((UCHAR*)&G.Player.unk09E)[0];
        ((UCHAR*)&G.Player.unk09E)[0] = n - 1;
        if (n == 0)
        {
            *pRtn = 2;
        }
        break;
    case 2:
        break;
    }
}

VOID Foot_set_pl(ULONG Mode, ULONG Foot_no)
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
    }
    else
    {
        x = Mat.t[0] - pP->Workm.t[0];
        z = Mat.t[2] - pP->Workm.t[2];
        G.pEm->Spd_x = SquareRoot0(x * x + z * z);
    }
}
