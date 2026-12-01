/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ATTACK.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <ABS.H>
#include "ATTACK.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"          // pEf_work: Blast_ck skips the part the running effect is attached to
#include "MAIN.H"
#include "OBA.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"

UCHAR Atk_unk_ad[0xCC];             // unknown; no code names it
UCHAR Atk_unk_ah[4];                // unknown; no code names it

// an absolute value, but without parentheses around the negated argument: given a difference
// written a - b that is not positive, it yields -a - b instead of b - a. (A product whose
// first factor is in parentheses, or is a single name, is negated correctly)
#define ABS_(x) ((x) > 0 ? (x) : -x)

// hit test of each weapon; several weapons share one
INT (*Atk_ck_tbl[22])() =
{
    Atk_w00,    //  0 // W00
    Atk_w01,    //  1 // W01
    Atk_w01,    //  2 // W02
    Atk_w00,    //  3 // W03
    Atk_w00,    //  4 // W04
    Atk_w00,    //  5 // W05
    Atk_w00,    //  6 // W06
    Atk_w00,    //  7 // W07
    Atk_w00,    //  8 // W08
    Atk_w09,    //  9 // W09
    Atk_w09,    // 10 // W0A
    Atk_w09,    // 11 // W0B
    Atk_w00,    // 12 // W0C
    Atk_w00,    // 13 // W0D
    Atk_w09,    // 14 // W0E
    Atk_w09,    // 15 // W0F
    Atk_w09,    // 16 // W10
    Atk_w09,    // 17 // W11
    Atk_w09,    // 18 // W12
    Atk_w00,    // 19 // W13
    Atk_w09,    // 20 // W14
    Atk_w00     // 21 // W15
};

#include "DEF\ATK_TBL.H"    // Atk_range_tbl and Atk_dmg_tbl, which lie here in the data

// the hit enemy's Routine_2 (height of the hit), by G.Player.Be_flg >> 29: aiming down (1)
// gives 0 low, level (2) gives 1, up (4) gives 2
UCHAR Atk_rtn2_tbl[8] = { 7, 0, 1, 7, 2, 0, 0, 0 };

// damage of each blast kind, to the player as to an enemy
USHORT Blast_damage[11] = { 10, 20, 1000, 1000, 1000, 50, 100, 200, 300, 1000, 0 };

// the hit enemy's Routine_1 for each blast kind
UCHAR Blast_rtn[11] = { 3, 3, 9, 10, 11, 14, 15, 16, 17, 18, 20 };

static ULONG Blast_range;   // distance of the nearest enemy a hit test has accepted; the radius of a blast
static SVECTOR Atk_vec;     // set by Atk_w00: the point 650 ahead of the player, relative to him
static ULONG Atk_unused;    // unused

INT Weapon_at_ck(UCHAR Wep, SVECTOR* pPos)
{
    ENEMY_WORK* pHit = 0;           // enemy chosen by the hit test, 0 if none
    UCHAR list[20];                 // indices of the enemies in use
    SVECTOR Ofs = { 0, 0, 0, 0 };   // zero offset for the quarter test
    ENEMY_WORK* pT;                 // enemy being looked at
    UCHAR i;                        // slot in G.Enemy
    UCHAR n;                        // entries of list still to test
    UCHAR cnt;                      // active enemies still to find
    INT bit;                        // bit 2 of the player's Id
    INT type;                       // range table index, 0 or 1
    ATK_ENT* pTbl;                  // range table entries of the player's type
    ATK_ENT* pDmg;                  // damage table entries of the hit enemy's Id
    VECTOR* pHitPos;                // position of the chosen enemy
    INT dy;                         // height difference to the chosen enemy, as ABS_ gives it
    LONG* pPlY;                     // pointer to G.Player.Pos_y; pPlY[-1] is Pos_x
    USHORT range;                   // size given to this weapon's hit test
    INT side;                       // offset from the player to the enemy along the axis across the entry's near edge
    INT width;                      // offset from the player to that edge along the same axis
    UCHAR k;                        // factor of the slope comparison: 1, or -1 (stored as 255) for a higher enemy

    G.Player.Be_flg &= 0x1FFFFFFF;
    G.Player.Be_flg |= G.Player.Status_flg << 16;
    if (G.Enemy_num == 0)
    {
        return 0;
    }
    // list the slots in use, filling the list from its end
    pT = G.Enemy;
    n = cnt = G.Enemy_num;
    for (i = 0; i < 20; i++, pT++)
    {
        if (pT->Be_flg & 1)
        {
            list[--cnt] = i;
        }
        if (cnt == 0)
        {
            break;
        }
    }
    // a hit test accepts only an enemy nearer than the last one accepted, so the last accepted
    // is the nearest. The loop takes list[0] first and then the rest from the end
    Blast_range = 0x7FFFFFFF;
    pT = &G.Enemy[list[0]];
    bit = G.Player.Id & 4;
    {
        ATK_TBL* pBase = Atk_range_tbl;  // base of the table
        type = bit != 0;
        pTbl = pBase[type].Wep;
    }
    range = pTbl[Wep].Num;
    while (n-- != 0)
    {
        if (pT->Be_flg & G.Player.Be_flg & 0xE0000000)
        {
            // the word from Sca_info; its top byte is Damage_flg
            if ((*(ULONG*)&pT->Sca_info & 0x03000000) != 0x03000000)
            {
                if (Atk_ck_tbl[Wep](range, pT, pPos))
                {
                    pHit = pT;
                }
            }
        }
        pT = &G.Enemy[list[n]];
    }
    if (pHit != 0)
    {
        pHitPos = (VECTOR*)&pHit->Pos_x;
        if (Line_ck_pos(pHitPos))
        {
            return 0;
        }
        if (pHit->Id >= 0x40)
        {
            return 0;
        }
        // shooting up or down: an entry with Type bit 10 on the line from the player to a point
        // 5000 past the enemy (Line_ck_ahead, which stores it) can hide him. bug: when the
        // enemy is not below the player, ABS_ gives minus the sum of the two heights instead of
        // their difference
        pPlY = &G.Player.Pos_y;
        dy = ABS_(pHit->Pos_y - *pPlY);
        if (dy > 500 && Line_ck_ahead(pHitPos))
        {
            // pick the edge of the entry by the direction from the player toward it. The case
            // for 0 also serves 0xF00, a player inside the entry's x and z ranges
            switch ((SHORT)Sca_get_side_dir((VECTOR*)(pPlY - 1), &Ofs, G.pEm->pSca_hit_data))
            {
            case 0x800:
                width = G.pEm->pSca_hit_data->W + G.pEm->pSca_hit_data->X;
                width -= G.Player.Pos_x;
                side = pHit->Pos_x - G.Player.Pos_x;
                break;
            case 0x400:
                width = G.pEm->pSca_hit_data->D + G.pEm->pSca_hit_data->Z;
                width -= G.Player.Pos_z;
                side = pHit->Pos_z - G.Player.Pos_z;
                break;
            case 0xC00:
                width = G.pEm->pSca_hit_data->Z;
                width -= G.Player.Pos_z;
                side = pHit->Pos_z - G.Player.Pos_z;
                break;
            case 0:
            case 0xF00:
                width = G.pEm->pSca_hit_data->X;
                width -= pPlY[-1];
                side = pHit->Pos_x - pPlY[-1];
                break;
            }
            // width / side is the part of the way to the enemy at which a straight line to him
            // passes the edge, so |height difference * width / side| is how far that line has
            // risen or dropped there; both sides of the comparison are multiplied by |side|.
            // For an enemy not above, the hit is refused when that exceeds 2500. For a higher
            // one h is the ABS_ value (wrong as above) less 3420. bug: k is unsigned, so -1
            // is 255 and does not reverse the comparison. It multiplies both sides by 255
            // (which can overflow), and the hit is refused when the rise at the edge
            // exceeds |h|
            {
                INT h;              // height limit of the sight line
                INT a;              // left side of the comparison

                h = 2500;
                k = 1;
                if (pHit->Pos_y < G.Player.Pos_y)
                {
                    h = ABS_(pHit->Pos_y - G.Player.Pos_y) - 3420;
                    k = -1;
                }
                if ((a = k * ABS_((pHit->Pos_y - G.Player.Pos_y) * width)) > k * ABS_(h * side))
                {
                    return 0;
                }
            }
        }
        // keep only BUSY of the flags; Blast_range now holds the distance of this enemy
        pHit->Damage_flg &= DAMAGE_FLG_BUSY;
        if ((Wep == 8 && Blast_range < 3000) || Wep == 7)
        {
            pHit->Damage_flg |= DAMAGE_FLG_HEAVY;
        }
        if (Wep == 1)
        {
            Snd_se_stad(0x1080001, &G.Player.Pos_x);
        }
        if (Cdir_ck(pHit))
        {
            pHit->Damage_flg |= DAMAGE_FLG_BEHIND;
        }
        if (pHit->Damage_flg & DAMAGE_FLG_BUSY)
        {
            pHit->Damage_flg |= DAMAGE_FLG_REHIT;
            Weapon_at_ck(Wep, pPos);
            return 1;
        }
        pHit->Routine_3 = 0;
        pHit->Routine_2 = Atk_rtn2_tbl[G.Player.Be_flg >> 29];
        // a low hit on an enemy below the player, or a high hit on one above, counts as level
        // (y points down)
        if (G.Player.Pos_y < pHit->Pos_y && pHit->Routine_2 == 0)
        {
            pHit->Routine_2 = 1;
        }
        if (pHit->Pos_y < G.Player.Pos_y && pHit->Routine_2 == 2)
        {
            pHit->Routine_2 = 1;
        }
        pHit->Routine_1 = Wep;
        {
            ATK_TBL* pBase = Atk_dmg_tbl - ATK_DMG_ID0;  // where the record of Id 0 would be

            pDmg = pBase[pHit->Id].Wep;
        }
        pHit->Life -= pDmg[Wep].Num;
        pHit->Damage_flg |= DAMAGE_FLG_BUSY;
        if (pHit->Damage_flg & DAMAGE_FLG_HEAVY)
        {
            if (pHit->Id < 0x20)
            {
                pHit->Life = -1;
            }
        }
        pHit->Routine_0 = 2;
        if (pHit->Life < 0)
        {
            pHit->Routine_0 = 3;
        }
        return 1;
    }
    return 0;
}

INT Atk_w00(INT Range, ENEMY_WORK* pEm)
{
    SVECTOR v0;                     // point on one side line of the first strip
    SVECTOR v1;                     // point on its other side line
    SVECTOR v2;                     // point on one side line of the second strip
    SVECTOR v3;                     // point on its other side line
    INT r;                          // the enemy's hit radius
    SHORT* pDir;                    // the player's heading

    pDir = &G.Player.Cdir_y;
    r = pEm->pAt_size->W;
    // each strip is given by one point on either side line: (ahead, sideways) = (50, +-(r + 200))
    // and (650, +-(r + Range)), turned to the heading. The side lines run along the heading, so
    // only the sideways values count; the strip's near end is at Atk_vec, 650 ahead
    Atk_vec.vx = 50;
    Atk_vec.vy = 0;
    Atk_vec.vz = r + 200;
    Rot_vector(*pDir, &Atk_vec, &v0);
    Atk_vec.vz = -r - 200;
    Rot_vector(*pDir, &Atk_vec, &v1);
    Atk_vec.vx = 650;
    Atk_vec.vz = r + Range;
    Rot_vector(*pDir, &Atk_vec, &v2);
    Atk_vec.vz = -r - Range;
    Rot_vector(*pDir, &Atk_vec, &v3);
    Atk_vec.vz = 0;
    Rot_vector(*pDir, &Atk_vec, &Atk_vec);
    if (Atk_ck_strip(&v0, &v1, pEm) == 0)
    {
        return Atk_ck_strip(&v2, &v3, pEm) != 0;
    }
    return 1;
}

INT Atk_ck_strip(SVECTOR* pA, SVECTOR* pB, ENEMY_WORK* pEm)
{
    INT x;                          // enemy relative to the player, x
    INT z;                          // enemy relative to the player, z
    ULONG d;                        // distance in x/z

    x = pEm->Pos_x - G.Player.Pos_x;
    z = pEm->Pos_z - G.Player.Pos_z;
    // the first two tests are the side lines through pA and pB, the third the near end line
    // through Atk_vec, parallel to pA - pB
    if (Atk_cross(Atk_vec.vx, Atk_vec.vz, x - pA->vx, z - pA->vz) > 0)
    {
        return 0;
    }
    if (Atk_cross(Atk_vec.vx, Atk_vec.vz, x - pB->vx, z - pB->vz) < 0)
    {
        return 0;
    }
    if (Atk_cross(pA->vx - pB->vx, pA->vz - pB->vz, x - Atk_vec.vx, z - Atk_vec.vz) > 0)
    {
        return 0;
    }
    d = SquareRoot0(x * x + z * z);
    if (d < Blast_range)
    {
        Blast_range = d;
        return 1;
    }
    return 0;
}

INT Atk_w01(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos)
{
    VECTOR Vec[2];                  // unused
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z
    ULONG r;                        // radius that counts as a hit

    x = pEm->Pos_x - pPos->vx;
    z = pEm->Pos_z - pPos->vz;
    r = pEm->pAt_size->W + Range;
    d = SquareRoot0(x * x + z * z);
    if (d < r)
    {
        if (d < Blast_range)
        {
            Blast_range = d;
            return 1;
        }
    }
    return 0;
}

INT Atk_w09(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z
    ULONG r;                        // radius that counts as a hit

    x = pEm->Pos_x - pPos->vx;
    z = pEm->Pos_z - pPos->vz;
    r = pEm->pAt_size->W + Range;
    d = SquareRoot0(x * x + z * z);
    if (d < r)
    {
        if (d < Blast_range)
        {
            Blast_range = d;
            return 1;
        }
    }
    return 0;
}

INT Atk_cross(INT ax, INT ay, INT bx, INT by)
{
    return ax * by - ay * bx;
}

INT Atk_cross_add(INT ax, INT ay, INT bx, INT by)
{
    return ax * by + ay * bx;
}

ULONG Em_atk_flg_set29(ULONG Len)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z

    x = G.Player.Pos_x - G.pEm->Pos_x;
    z = G.Player.Pos_z - G.pEm->Pos_z;
    d = SquareRoot0(x * x + z * z);
    if (d < Len)
    {
        G.pEm->Be_flg |= 0x20000000;
    }
    return d;
}

ULONG Em_atk_flg_set31(ULONG Len)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z

    x = G.Player.Pos_x - G.pEm->Pos_x;
    z = G.Player.Pos_z - G.pEm->Pos_z;
    d = SquareRoot0(x * x + z * z);
    if (d < Len)
    {
        G.pEm->Be_flg |= 0x80000000;
    }
    return d;
}

ULONG Em_atk_flg_set(INT Len)
{
    ENEMY_WORK* pEm;                // the current enemy
    INT n;                          // height difference in floors of 1800
    INT x;                          // x difference to the player
    INT y;                          // height difference to the player
    INT z;                          // z difference to the player
    ULONG d;                        // distance in x/z

    pEm = G.pEm;
    y = G.Player.Pos_y - pEm->Pos_y;
    x = G.Player.Pos_x - pEm->Pos_x;
    z = G.Player.Pos_z - pEm->Pos_z;
    pEm->Be_flg &= 0x1FFFFFFF;
    n = y / 1800;
    // n of 0 or 1 (one unsigned comparison)
    if ((UINT)n < 2)
    {
        G.pEm->Be_flg |= 0x40000000;
    }
    d = SquareRoot0(x * x + z * z);
    if (d < Len + ABS(n) * 1000 && ABS(n) * 1000 < (INT)d)
    {
        if (n <= 0)
        {
            G.pEm->Be_flg |= 0x20000000;
        }
        else
        {
            G.pEm->Be_flg |= 0x80000000;
        }
    }
    return d;
}

INT Blast_player_ck(ULONG range, VECTOR* pos)
{
    ENEMY_WORK* pl;                 // the player's work when it is inside the blast, else 0

    Blast_range = range;
    pl = Blast_in_range((ENEMY_WORK*)&G.Player, pos) ? (ENEMY_WORK*)&G.Player : 0;

    if (pl != 0)
    {
        if (!(pl->Damage_flg & DAMAGE_FLG_BUSY))
        {
            pl->Routine_0 = 2;
            pl->Life -= 5;
            pl->Routine_1 = Cdir_ck(pl) + 2;
            pl->Routine_2 = 0;
            pl->Damage_flg |= DAMAGE_FLG_BUSY;

            if (pl->Life < 0)
            {
                pl->Routine_0 = 3;
                pl->Routine_1 = 0;
                pl->Routine_2 = 0;
            }
        }

        return 1;
    }

    return 0;
}

UCHAR Blast_in_range(ENEMY_WORK* em, VECTOR* pos)
{
    LONG x = em->Pos_x - pos->vx;    // x difference to pos
    LONG z = em->Pos_z - pos->vz;    // z difference to pos

    if (SquareRoot0(x * x + z * z) < Blast_range)
    {
        INT h = em->pAt_size->At_h + Blast_range;  // half height that counts as a hit
        INT y = em->pAt_pos->y + em->Pos_y - pos->vy;  // height difference to pos

        if (-h < y && y < h)
        {
            return 1;
        }
    }

    return 0;
}

UCHAR Blast_ck(USHORT r, VECTOR* pos, UCHAR kind)
{
    ENEMY_WORK* list[20];           // enemies the blast reaches
    ENEMY_WORK* em;                 // work being damaged
    ENEMY_WORK* pw;                 // work being tested
    UCHAR n;                        // active enemies still to find
    UCHAR num = 0;                  // entries in list
    UCHAR hit = 0;                  // number of works hit

    pw = G.Enemy;
    n = G.Enemy_num;
    while (n != 0)
    {
        if (pw->Be_flg & 1)
        {
            n--;

            if (Oba_ck_at(pw, pos, r))
            {
                list[num++] = pw;
            }
        }

        pw++;
    }

    // the player first: his damage routine (Routine_1) is 2, or 3 with the blast behind him
    pw = (ENEMY_WORK*)&G.Player;
    if (Oba_ck_at(pw, pos, r))
    {
        em = (ENEMY_WORK*)&G.Player;
        if (!(G.Player.Damage_flg & DAMAGE_FLG_BUSY))
        {
            G.Player.Life -= Blast_damage[kind];

            if (kind < 2)
            {
                Snd_se_enem(10);

                if ((Rnd() & 1) * (Rnd() & 1))
                {
                    G.Player.Status_flg |= PL_STAT_POISON;
                }
            }

            em->Routine_0 = 2;
            em->Routine_1 = Cdir_ck2(em, pos->vx, pos->vz) + 2;
            em->Routine_2 = 0;
            em->Damage_flg |= DAMAGE_FLG_BUSY;

            if (em->Life < 0)
            {
                em->Routine_0 = 3;
                em->Routine_1 = 0;
                em->Routine_2 = 0;
            }
        }

        hit++;
    }

    while (num != 0)
    {
        em = list[--num];

        // skip the enemy whose first part's matrix is the running effect's parent
        if (&em->pSin_parts_ptr->Workm == pEf_work->pMat)
        {
            continue;
        }

        // the word from Sca_info; its top byte is Damage_flg
        if ((*(ULONG*)&em->Sca_info & 0x3000000) == 0x3000000)
        {
            continue;
        }

        if (kind < 2)
        {
            Snd_se_enem(10);
        }

        em->Damage_flg &= DAMAGE_FLG_BUSY;

        if (Cdir_ck2(em, pos->vx, pos->vz))
        {
            em->Damage_flg |= DAMAGE_FLG_BEHIND;
        }

        if (em->Damage_flg & DAMAGE_FLG_BUSY)
        {
            em->Damage_flg |= DAMAGE_FLG_REHIT;
            hit++;
        }
        else
        {
            em->Routine_3 = 0;
            em->Routine_2 = 1;
            em->Routine_1 = Blast_rtn[kind];
            em->Life -= Blast_damage[kind];
            em->Damage_flg |= DAMAGE_FLG_BUSY;
            em->Routine_0 = 2;

            if (em->Life < 0)
            {
                em->Routine_0 = 3;
            }

            hit++;
        }
    }

    return hit;
}
