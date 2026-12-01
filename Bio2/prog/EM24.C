/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM24.C
 */

#define _EM24_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "ESP.H"
#include "EM24.H"
#include "DEF\FLAG.H"

// routines by Routine_0
static CODE_PTR Em24_routine_0[2] = { &Em24_Init, &Em24_Move };

// Em24_Move: move routines by Routine_1
static CODE_PTR Em24_mv_tbl[12] =
{
    &Em24_mv00,    // 0 //
    &Em24_mv01,    // 1 //
    &Em24_mv02,    // 2 //
    &Em24_mv03,    // 3 //
    &Em24_mv04,    // 4 //
    &Em24_mv05,    // 5 //
    &Em24_mv05,    // 6 //
    &Em24_mv05,    // 7 //
    &Em24_mv05,    // 8 //
    &Em24_mv05,    // 9 //
    &Em24_mv05,    // 10 //
    &Em24_mv05     // 11 //
};

// Em24_mv00: steps by Routine_2
static CODE_PTR Em24_mv00_tbl[2] = { &Em24_mv00_00, &Em24_mv00_01 };

// Em24_mv01: steps by Routine_2
static CODE_PTR Em24_mv01_tbl[4] =
{
    &Em24_mv01_00,    // 0 //
    &Em24_mv01_01,    // 1 //
    &Em24_mv01_02,    // 2 //
    &Em24_mv01_03     // 3 //
};

// Em24_mv02: steps by Routine_2
static CODE_PTR Em24_mv02_tbl[4] =
{
    &Em24_mv02_00,    // 0 //
    &Em24_mv02_01,    // 1 //
    &Em24_mv02_02,    // 2 //
    &Em24_mv02_03     // 3 //
};

// Em24_mv03: steps by Routine_2
static CODE_PTR Em24_mv03_tbl[4] =
{
    &Em24_mv03_00,    // 0 //
    &Em24_mv03_01,    // 1 //
    &Em24_mv03_02,    // 2 //
    &Em24_mv03_03     // 3 //
};

// Em24_mv04: steps by Routine_2
static CODE_PTR Em24_mv04_tbl[4] =
{
    &Em24_mv04_00,    // 0 //
    &Em24_mv04_01,    // 1 //
    &Em24_mv04_02,    // 2 //
    &Em24_mv04_03     // 3 //
};

// death steps of the player, by the player's Routine_1
static CODE_PTR Pldie_Em24_tbl[1] = { &Em24_pldie00 };

static PARTS_W* Em24_parts;          // body parts, set by Em24_Init and for each effect
static EM24_ESP_POS Em24_esp_pos;    // offset of the next effect from part 0

static VOID Em24(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE) || (G.pEm->Type & 0x20))
    {
        Em24_routine_0[G.pEm->Routine_0]();
    }
}

static VOID Em24_Init(VOID)
{
    UCHAR i;    // work word counter

    G.Player.Neck_flg = NECK_FLG_DISABLE;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 0;
    G.pEm->Damage_flg = DAMAGE_FLG_BUSY;
    G.pEm->Spd_x = 120;
    Em24_motion_set(0);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    for (i = 0; i < 8; i++)
    {
        G.pEm->Free[i] = 0;
    }
    Em24_parts = G.pEm->pSin_parts_ptr;
    Em24_parts->Be_flg &= ~1;    // bit 0 clear: part 0 is not drawn
    *(ULONG*)&G.pEm->Routine_0 = 1;    // Routine_0 1, the other three 0
    G.pEm->Routine_1 = G.pEm->Type;
}

static VOID Em24_Move(VOID)
{
    LONG dx;    // distance to the player, x
    LONG dz;    // distance to the player, z

    dx = G.Player.Pos_x - G.pEm->Pos_x;
    dz = G.Player.Pos_z - G.pEm->Pos_z;
    EM24_FREE(G.pEm)->Pl_dist = SquareRoot0(dx * dx + dz * dz);
    Em24_mv_tbl[G.pEm->Routine_1]();
    G.pEm->Spd_x++;
    G.pEm->Pos_x -= G.pEm->Spd_x;
    if (G.pEm->Pos_x < -25000)
    {
        G.pEm->Pos_x = 20000;
        G.pEm->Spd_x = 225;
    }
}

static VOID Em24_mv00(VOID)
{
    Em24_mv00_tbl[G.pEm->Routine_2]();
}

static VOID Em24_mv00_00(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(-1000, 2700, -1200);
        Em24_esp_set(0x4000, 0, 7);
        Em24_esp_pos_set(-2000, 2700, 1200);
        Em24_esp_set(0x4000, 0, 7);
        Em24_esp_pos_set(-1000, 2700, 0);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-2000, 1300, -1200);
        Em24_esp_set(0x4000, 0, 7);
        Em24_esp_pos_set(-1000, 1300, 1200);
        Em24_esp_set(0x4000, 0, 7);
        Em24_esp_pos_set(-2000, 1300, 0);
        Em24_esp_set(0x4000, 0, 7);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv00_01(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(-2000, 2500, -1200);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-1000, 2500, 1200);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-2000, 2500, 0);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-1000, 1100, -1200);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-2000, 1100, 1200);
        Em24_esp_set(0x3000, 0, 7);
        Em24_esp_pos_set(-1000, 1100, 0);
        Em24_esp_set(0x3000, 0, 7);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em24_mv01(VOID)
{
    Em24_mv01_tbl[G.pEm->Routine_2]();
}

static VOID Em24_mv01_00(VOID)
{
    // the sweeps of moves 1 to 4: Timer 0, 3, 6, 9 and 12 fill the five diagonals of a 3 x 3 grid
    // in y and z, holding 1, 2, 3, 2 and 1 effects, while x steps from 200 to 1000
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1800, 0);
        Em24_esp_set(0x2000, -200, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1800, -600);
        Em24_esp_set(0x2600, -100, 0);
        Em24_esp_pos_set(400, 2400, 0);
        Em24_esp_set(0x2600, -100, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 1800, -1200);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(600, 2400, -600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(600, 3000, 0);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 2400, -1200);
        Em24_esp_set(0x3200, 0, 0);
        Em24_esp_pos_set(800, 3000, -600);
        Em24_esp_set(0x3200, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 3000, -1200);
        Em24_esp_set(0x3800, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 25)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv01_01(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv01_02(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1800, -1200);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1800, -600);
        Em24_esp_set(0x2600, 100, 0);
        Em24_esp_pos_set(400, 2400, -1200);
        Em24_esp_set(0x2600, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 1800, 0);
        Em24_esp_set(0x2000, 200, 0);
        Em24_esp_pos_set(600, 2400, -600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(600, 3000, -1200);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 600, 0);    // y 600 where the grid's diagonal has 2400
        Em24_esp_set(0x3200, 100, 0);
        Em24_esp_pos_set(800, 3000, -600);
        Em24_esp_set(0x3200, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 3000, 0);
        Em24_esp_set(0x3800, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 25)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv01_03(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em24_mv02(VOID)
{
    Em24_mv02_tbl[G.pEm->Routine_2]();
}

static VOID Em24_mv02_00(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv02_01(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1800, 0);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1800, 600);
        Em24_esp_set(0x2600, 100, 0);
        Em24_esp_pos_set(400, 2400, 0);
        Em24_esp_set(0x2600, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 1800, 1200);
        Em24_esp_set(0x2000, 200, 0);
        Em24_esp_pos_set(600, 2400, 600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(600, 3000, 0);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 600, 1200);    // y 600 where the grid's diagonal has 2400
        Em24_esp_set(0x3200, 100, 0);
        Em24_esp_pos_set(800, 3000, 600);
        Em24_esp_set(0x3200, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 3000, 1200);
        Em24_esp_set(0x3800, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 25)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv02_02(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv02_03(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1800, 1200);
        Em24_esp_set(0x2000, 200, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1800, 600);
        Em24_esp_set(0x2600, 100, 0);
        Em24_esp_pos_set(400, 600, 1200);    // y 600 where the grid's diagonal has 2400
        Em24_esp_set(0x2600, 100, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 1800, 0);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(600, 2400, 600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(600, 3000, 1200);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 2400, 0);
        Em24_esp_set(0x3200, 0, 0);
        Em24_esp_pos_set(800, 3000, 600);
        Em24_esp_set(0x3200, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 3000, 0);
        Em24_esp_set(0x3800, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 25)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em24_mv03(VOID)
{
    Em24_mv03_tbl[G.pEm->Routine_2]();
}

static VOID Em24_mv03_00(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1600, 0);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1600, -600);
        Em24_esp_set(0x2000, 0, 0);
        Em24_esp_pos_set(400, 1000, 0);
        Em24_esp_set(0x2600, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 1600, -1200);
        Em24_esp_set(0x2000, 0, 0);
        Em24_esp_pos_set(600, 1000, -600);
        Em24_esp_set(0x2600, 0, 0);
        Em24_esp_pos_set(600, 400, 0);
        Em24_esp_set(0x3000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 400, -600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(800, 1000, -1200);
        Em24_esp_set(0x2600, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 400, -1200);
        Em24_esp_set(0x3000, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv03_01(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv03_02(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1600, -1200);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1000, -1200);
        Em24_esp_set(0x2400, 0, 0);
        Em24_esp_pos_set(400, 1600, -600);
        Em24_esp_set(0x2400, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 400, -1200);
        Em24_esp_set(0x2800, 0, 0);
        Em24_esp_pos_set(600, 1000, -600);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(600, 1600, 0);
        Em24_esp_set(0x2800, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 400, -600);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(800, 1000, 0);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 400, 0);
        Em24_esp_set(0x3000, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv03_03(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 10)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em24_mv04(VOID)
{
    Em24_mv04_tbl[G.pEm->Routine_2]();
}

static VOID Em24_mv04_00(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv04_01(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1600, 0);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1000, 0);
        Em24_esp_set(0x2600, 0, 0);
        Em24_esp_pos_set(400, 1600, 600);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 400, 0);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(600, 1000, 600);
        Em24_esp_set(0x2600, 0, 0);
        Em24_esp_pos_set(600, 1600, 1200);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 400, 600);
        Em24_esp_set(0x3000, 0, 0);
        Em24_esp_pos_set(800, 1000, 1200);
        Em24_esp_set(0x2600, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 400, 1200);
        Em24_esp_set(0x3000, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv04_02(VOID)
{
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2++;
    }
}

static VOID Em24_mv04_03(VOID)
{
    if (EM24_FREE(G.pEm)->Timer == 0)
    {
        Em24_esp_pos_set(200, 1600, 1200);
        Em24_esp_set(0x2000, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 3)
    {
        Em24_esp_pos_set(400, 1000, 1200);
        Em24_esp_set(0x2400, 0, 0);
        Em24_esp_pos_set(400, 1600, 600);
        Em24_esp_set(0x2400, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 6)
    {
        Em24_esp_pos_set(600, 400, 1200);
        Em24_esp_set(0x2800, 0, 0);
        Em24_esp_pos_set(600, 1000, 600);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(600, 1600, 0);
        Em24_esp_set(0x2800, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 9)
    {
        Em24_esp_pos_set(800, 400, 600);
        Em24_esp_set(0x2C00, 0, 0);
        Em24_esp_pos_set(800, 1000, 0);
        Em24_esp_set(0x2C00, 0, 0);
    }
    if (EM24_FREE(G.pEm)->Timer == 12)
    {
        Em24_esp_pos_set(1000, 400, 0);
        Em24_esp_set(0x3000, 0, 0);
    }
    EM24_FREE(G.pEm)->Timer++;
    if (EM24_FREE(G.pEm)->Timer > 20)
    {
        EM24_FREE(G.pEm)->Timer = 0;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em24_mv05(VOID)
{
}

static VOID Pldie_Em24(VOID)
{
    Pldie_Em24_tbl[G.Player.Routine_1]();
}

static VOID Em24_pldie00(VOID)
{
}

static VOID Em24_motion_set(UCHAR No)
{
    G.pEm->Move_no = No;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
}

static VOID Em24_esp_pos_set(SHORT x, SHORT y, SHORT z)
{
    Em24_esp_pos.Pos.vx = x;
    Em24_esp_pos.Pos.vy = y;
    Em24_esp_pos.Pos.vz = z;
}

static VOID Em24_esp_pos_rnd(VOID)
{
    Em24_esp_pos.Pos.vx += Rnd() * 3 - 384;
    Em24_esp_pos.Pos.vy += Rnd() * 4 - 512;
    Em24_esp_pos.Pos.vz += Rnd() * 2 - 256;
}

static VOID Em24_esp_set(USHORT Mag, SHORT Dir_y, UCHAR Type)
{
    Em24_parts = G.pEm->pSin_parts_ptr;
    // Esp_call packs the effect id, type and magnification into one word
    Esp_call(0x0F000000 | (Type << 16) | Mag, Dir_y, &Em24_parts->Workm, &Em24_esp_pos.Pos);
}
