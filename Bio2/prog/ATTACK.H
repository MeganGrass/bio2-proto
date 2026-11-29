/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ATTACK.H
 */

#ifndef ATTACK_H
#define ATTACK_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// the enemy Id of Atk_dmg_tbl's first record
#define ATK_DMG_ID0     0x10

// one weapon entry of a range or damage table
struct tagATK_ENT
{
    USHORT Num;             // size given to the hit test (range table) or damage (damage table)
    USHORT unk2;            // not read here
};

// one weapon table: an entry per weapon
struct tagATK_TBL
{
    ATK_ENT Wep[22];        // by weapon number
};

extern ATK_TBL Atk_dmg_tbl[40];     // damage, by enemy Id - ATK_DMG_ID0
extern INT (*Atk_ck_tbl[22])();     // hit test, by weapon
extern ATK_TBL Atk_range_tbl[2];    // size given to the hit test, by (G.Player.Id & 4) != 0
extern UCHAR Atk_rtn2_tbl[8];       // the hit enemy's Routine_2, by G.Player.Be_flg >> 29
extern USHORT Blast_damage[11];     // damage, by blast kind
extern UCHAR Blast_rtn[11];         // the hit enemy's Routine_1, by blast kind

/*
    the weapon's attack on the enemies. First clears bits 29-31 of the player's
    Be_flg and ORs in his Status_flg << 16. Of the active enemies that share one
    of bits 29-31 with him and do not have Damage_flg bits 0 and 1 both set,
    picks the nearest the weapon's hit test accepts. Returns 0 when there is
    none, when the line to it is blocked, when its Id is 0x40 or more or when,
    with heights more than 500 apart, the line over the collision entry in the
    way is blocked. For an enemy with DAMAGE_FLG_BUSY set it sets bit 1, calls
    itself and returns 1 whatever that call finds; else it applies the damage
    and returns 1
 */
INT Weapon_at_ck(UCHAR Wep, SVECTOR* pPos);

/*
    hit test ahead of G.Player: two strips along his heading, both starting 650
    ahead and with no far end of their own. The half width of the first is r +
    200 and of the second r + Range, r being pEm's hit radius. Returns 1 when
    Atk_ck_strip accepts pEm in either
 */
INT Atk_ck_front(INT Range, ENEMY_WORK* pEm);

/*
    returns 1 when pEm lies between the edges that run along Atk_vec through pA
    and pB, on or beyond the end line through the point Atk_vec (the side away
    from the player), and is nearer than Blast_range, which then takes its
    distance; else 0. The points are relative to the player
 */
INT Atk_ck_strip(SVECTOR* pA, SVECTOR* pB, ENEMY_WORK* pEm);

/*
    hit test of a circle round pPos: returns 1 when pEm is inside it and nearer
    than Blast_range, which then takes its distance
 */
INT Atk_ck_circle(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos);

/*
    hit test of a circle round pPos, as Atk_ck_circle
 */
INT Atk_ck_circle2(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos);

/*
    returns ax * by - ay * bx
 */
INT Atk_cross(INT ax, INT ay, INT bx, INT by);

/*
    returns ax * by + ay * bx
 */
INT Atk_cross_add(INT ax, INT ay, INT bx, INT by);

/*
    returns the x/z distance from G.pEm to the player; sets bit 29 of
    G.pEm->Be_flg when it is below Len
 */
ULONG Em_atk_flg_set29(ULONG Len);

/*
    returns the x/z distance from G.pEm to the player; sets bit 31 of
    G.pEm->Be_flg when it is below Len
 */
ULONG Em_atk_flg_set31(ULONG Len);

/*
    returns the x/z distance from G.pEm to the player and rewrites bits 29-31 of
    G.pEm->Be_flg. With n = (player y - enemy y) / 1800, bit 30 is set when n is
    0 or 1. When the distance is above |n| * 1000 and below |n| * 1000 + Len,
    bit 29 is set for n of 0 or less and bit 31 for n above 0
 */
ULONG Em_atk_flg_set(INT Len);

/*
    returns 1 when the player is inside the blast of radius "range" at pos, and
    damages him unless he is already marked as hit; returns 0 otherwise
 */
INT Blast_player_ck(ULONG range, VECTOR* pos);

/*
    returns 1 when the work's x/z position is nearer to pos than Blast_range and
    the height of its hit cylinder's centre differs from pos by less than its
    half height plus Blast_range, else 0. The work's radius is not added
 */
UCHAR Blast_in_range(ENEMY_WORK* em, VECTOR* pos);

/*
    applies a blast of kind "kind" at pos to the player and the enemies it
    reaches, leaving out an enemy whose first part matrix the running effect is
    attached to and enemies with Damage_flg bits 0 and 1 both set. Returns the
    number reached, counting those with DAMAGE_FLG_BUSY set, which take no
    damage
    declared as an INT function without a parameter list for ESP_R.C
 */
#ifdef ESP_R_C
INT Blast_ck();
#else
UCHAR Blast_ck(USHORT r, VECTOR* pos, UCHAR kind);
#endif

#endif      // ATTACK_H
