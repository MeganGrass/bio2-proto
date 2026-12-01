/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM22.C
 */

#define _EM22_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "EM22.H"
#include "DEF\FLAG.H"

// apart from Em22, Em22_Move and the other routines that dispatch through a table, every routine of
// this character is empty

// routines by Routine_0
static CODE_PTR Em22_routine_0[8] =
{
    &Em22_Init,        // 0 //
    &Em22_Move,        // 1 //
    &Em22_Damage,      // 2 //
    &Em22_Die,         // 3 //
    &Em22_Scenario,    // 4 //
    &Em22_Scenario,    // 5 //
    &Em22_routine6,    // 6 //
    &Em22_Dead         // 7 //
};

// Em22_Move: branch routines by Routine_1
static CODE_PTR Em22_br_tbl[16] =
{
    &Em22_mv00_br,    // 0 //
    &Em22_mv01_br,    // 1 //
    &Em22_mv02_br,    // 2 //
    &Em22_mv03_br,    // 3 //
    &Em22_mv04_br,    // 4 //
    &Em22_mv05_br,    // 5 //
    &Em22_mv06_br,    // 6 //
    &Em22_mv07_br,    // 7 //
    &Em22_mv08_br,    // 8 //
    &Em22_mv09_br,    // 9 //
    &Em22_mv0a_br,    // 10 //
    &Em22_mv0b_br,    // 11 //
    &Em22_mv0c_br,    // 12 //
    &Em22_mv0d_br,    // 13 //
    &Em22_mv0e_br,    // 14 //
    &Em22_mv0f_br     // 15 //
};

// Em22_Move: move routines by Routine_1
static CODE_PTR Em22_mv_tbl[16] =
{
    &Em22_mv00,    // 0 //
    &Em22_mv01,    // 1 //
    &Em22_mv02,    // 2 //
    &Em22_mv03,    // 3 //
    &Em22_mv04,    // 4 //
    &Em22_mv05,    // 5 //
    &Em22_mv06,    // 6 //
    &Em22_mv07,    // 7 //
    &Em22_mv08,    // 8 //
    &Em22_mv09,    // 9 //
    &Em22_mv0a,    // 10 //
    &Em22_mv0b,    // 11 //
    &Em22_mv0c,    // 12 //
    &Em22_mv0d,    // 13 //
    &Em22_mv0e,    // 14 //
    &Em22_mv0f     // 15 //
};

// damage routines by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn)
static CODE_PTR Em22_dm_tbl[22] =
{
    &Em22_dm00,    // 0 //
    &Em22_dm00,    // 1 //
    &Em22_dm00,    // 2 //
    &Em22_dm00,    // 3 //
    &Em22_dm00,    // 4 //
    &Em22_dm00,    // 5 //
    &Em22_dm00,    // 6 //
    &Em22_dm01,    // 7 //
    &Em22_dm01,    // 8 //
    &Em22_dm02,    // 9 //
    &Em22_dm02,    // 10 //
    &Em22_dm02,    // 11 //
    &Em22_dm00,    // 12 //
    &Em22_dm01,    // 13 //
    &Em22_dm00,    // 14 //
    &Em22_dm02,    // 15 //
    &Em22_dm02,    // 16 //
    &Em22_dm02,    // 17 //
    &Em22_dm02,    // 18 //
    &Em22_dm00,    // 19 //
    &Em22_dm00,    // 20 //
    &Em22_dm01     // 21 //
};

// death routines by Routine_1
static CODE_PTR Em22_die_tbl[22] =
{
    &Em22_die00,    // 0 //
    &Em22_die00,    // 1 //
    &Em22_die00,    // 2 //
    &Em22_die00,    // 3 //
    &Em22_die00,    // 4 //
    &Em22_die00,    // 5 //
    &Em22_die00,    // 6 //
    &Em22_die01,    // 7 //
    &Em22_die01,    // 8 //
    &Em22_die02,    // 9 //
    &Em22_die02,    // 10 //
    &Em22_die02,    // 11 //
    &Em22_die00,    // 12 //
    &Em22_die01,    // 13 //
    &Em22_die00,    // 14 //
    &Em22_die02,    // 15 //
    &Em22_die02,    // 16 //
    &Em22_die02,    // 17 //
    &Em22_die02,    // 18 //
    &Em22_die00,    // 19 //
    &Em22_die00,    // 20 //
    &Em22_die00     // 21 //
};

// Em22_Scenario: scripted routines by Routine_1
static CODE_PTR Em22_sce_tbl[4] =
{
    &Em22_sce00,    // 0 //
    &Em22_sce01,    // 1 //
    &Em22_sce02,    // 2 //
    &Em22_sce03     // 3 //
};

// player damage routines, by G.Player.Routine_1
static CODE_PTR Pldamage_Em22_tbl[4] =
{
    &Em22_pldm00,    // 0 //
    &Em22_pldm00,    // 1 //
    &Em22_pldm01,    // 2 //
    &Em22_pldm01     // 3 //
};

// player death routines, by G.Player.Routine_1
static CODE_PTR Pldie_Em22_tbl[2] = { &Em22_pldie00, &Em22_pldie00 };

static VOID Em22(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            Em22_routine_0[G.pEm->Routine_0]();
        }
    }
}

static VOID Em22_Init(VOID)
{
}

static VOID Em22_Move(VOID)
{
    Em22_br_tbl[G.pEm->Routine_1]();
    Em22_mv_tbl[G.pEm->Routine_1]();
}

static VOID Em22_mv00_br(VOID)
{
}

static VOID Em22_mv00(VOID)
{
}

static VOID Em22_mv01_br(VOID)
{
}

static VOID Em22_mv01(VOID)
{
}

static VOID Em22_mv02_br(VOID)
{
}

static VOID Em22_mv02(VOID)
{
}

static VOID Em22_mv03_br(VOID)
{
}

static VOID Em22_mv03(VOID)
{
}

static VOID Em22_mv04_br(VOID)
{
}

static VOID Em22_mv04(VOID)
{
}

static VOID Em22_mv05_br(VOID)
{
}

static VOID Em22_mv05(VOID)
{
}

static VOID Em22_mv06_br(VOID)
{
}

static VOID Em22_mv06(VOID)
{
}

static VOID Em22_mv07_br(VOID)
{
}

static VOID Em22_mv07(VOID)
{
}

static VOID Em22_mv08_br(VOID)
{
}

static VOID Em22_mv08(VOID)
{
}

static VOID Em22_mv09_br(VOID)
{
}

static VOID Em22_mv09(VOID)
{
}

static VOID Em22_mv0a_br(VOID)
{
}

static VOID Em22_mv0a(VOID)
{
}

static VOID Em22_mv0b_br(VOID)
{
}

static VOID Em22_mv0b(VOID)
{
}

static VOID Em22_mv0c_br(VOID)
{
}

static VOID Em22_mv0c(VOID)
{
}

static VOID Em22_mv0d_br(VOID)
{
}

static VOID Em22_mv0d(VOID)
{
}

static VOID Em22_mv0e_br(VOID)
{
}

static VOID Em22_mv0e(VOID)
{
}

static VOID Em22_mv0f_br(VOID)
{
}

static VOID Em22_mv0f(VOID)
{
}

static VOID Em22_Damage(VOID)
{
    Em22_dm_tbl[G.pEm->Routine_1]();
}

static VOID Em22_dm00(VOID)
{
}

static VOID Em22_dm01(VOID)
{
}

static VOID Em22_dm02(VOID)
{
}

static VOID Em22_Die(VOID)
{
    Em22_die_tbl[G.pEm->Routine_1]();
}

static VOID Em22_die00(VOID)
{
}

static VOID Em22_die01(VOID)
{
}

static VOID Em22_die02(VOID)
{
}

static VOID Em22_Scenario(VOID)
{
    Em22_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em22_sce00(VOID)
{
}

static VOID Em22_sce01(VOID)
{
}

static VOID Em22_sce02(VOID)
{
}

static VOID Em22_sce03(VOID)
{
}

static VOID Em22_Dead(VOID)
{
}

static VOID Pldamege_Em22(VOID)
{
    Pldamage_Em22_tbl[G.Player.Routine_1]();
}

static VOID Em22_pldm00(VOID)
{
}

static VOID Em22_pldm01(VOID)
{
}

static VOID Pldie_Em22(VOID)
{
    Pldie_Em22_tbl[G.Player.Routine_1]();
}

static VOID Em22_pldie00(VOID)
{
}

static VOID Em22_routine6(VOID)
{
}
