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
extern UCHAR Atk_unk_ad[0xCC];      // unknown; no code names it
extern UCHAR Atk_unk_ah[4];         // unknown; no code names it

/*
    the attack of weapon Wep on the enemies, made by the player, who must be
    G.pEm. pPos goes to the hit test: the centre of the circle for Atk_w01 and
    Atk_w09; Atk_w00 does not read it. First clears bits 29-31 of the player's
    Be_flg and ORs in his Status_flg << 16, which puts his aim (PL_STAT_AIM_*)
    there. Of the active enemies that share one of those bits (the aims that
    can hit them) and do not have Damage_flg bits 0 and 1 both set, takes the
    one the weapon's hit test accepts at the smallest distance. Returns 0 when
    there is none, when a sight blocking entry lies between them (Line_ck_pos),
    when its Id is 0x40 or more or when, with a height difference of more than
    500 (measured wrongly when the enemy is not below him), an entry's edge
    hides it (see the body). No other enemy is tried then.
    Of the chosen enemy's Damage_flg only BUSY is kept; weapon 7, or weapon 8
    within 3000, sets HEAVY, and Cdir_ck sets BEHIND. A hit by weapon 1 plays a
    sound. HEAVY on a damaged enemy with an Id below 0x20 sets Life to -1.
    An enemy with DAMAGE_FLG_BUSY set gets bit 1 (REHIT) as well and no damage;
    the function calls itself, which now passes over that enemy, and returns 1
    whatever that call finds. Any other enemy starts its damage routine
    (Routine_0 2) or, when its Life falls below 0, its death (3), with
    Routine_1 the weapon and Routine_2 the height of the hit (0 low, 1 level,
    2 up), loses Life by Atk_dmg_tbl and gets DAMAGE_FLG_BUSY; returns 1
 */
INT Weapon_at_ck(UCHAR Wep, SVECTOR* pPos);

/*
    hit test of weapons W00, W03-W08, W0C, W0D, W13 and W15, ahead of
    G.Player: two strips along his heading, both starting 650 ahead and with no
    far end of their own. The half width of the first is r + 200 and of the
    second r + Range, r being pEm's hit radius W (with the Atk_range_tbl values
    the second holds the first). Returns 1 when Atk_ck_strip accepts pEm in
    either
 */
INT Atk_w00(INT Range, ENEMY_WORK* pEm);

/*
    returns 1 when pEm lies between the edges that run along Atk_vec through pA
    and pB, on or beyond the end line through the point Atk_vec (the side away
    from the player), and is nearer than Blast_range, which then takes its
    distance; else 0. The points are relative to the player
 */
INT Atk_ck_strip(SVECTOR* pA, SVECTOR* pB, ENEMY_WORK* pEm);

/*
    hit test of weapons W01 and W02, a circle in x/z round pPos: returns 1 when
    pEm's position is nearer to pPos than Range plus its radius W, and nearer
    than Blast_range, which then takes that distance
 */
INT Atk_w01(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos);

/*
    hit test of weapons W09-W0B, W0E-W12 and W14, a circle round pPos, as
    Atk_w01
 */
INT Atk_w09(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos);

/*
    returns ax * by - ay * bx, the cross product of (ax, ay) and (bx, by): its
    sign tells on which side of the first vector the second points
 */
INT Atk_cross(INT ax, INT ay, INT bx, INT by);

/*
    returns ax * by + ay * bx. Not called
 */
INT Atk_cross_add(INT ax, INT ay, INT bx, INT by);

// bits 29-31 of an enemy's Be_flg say which aims can hit it: 29 down, 30 level, 31 up
// (Weapon_at_ck). The enemy routines set them with the three functions below

/*
    returns the x/z distance from G.pEm to the player; sets bit 29 of
    G.pEm->Be_flg (a weapon aimed down can hit it) when it is below Len
 */
ULONG Em_atk_flg_set29(ULONG Len);

/*
    returns the x/z distance from G.pEm to the player; sets bit 31 of
    G.pEm->Be_flg (a weapon aimed up can hit it) when it is below Len
 */
ULONG Em_atk_flg_set31(ULONG Len);

/*
    returns the x/z distance from G.pEm to the player and rewrites bits 29-31 of
    G.pEm->Be_flg from where he is. n = (player y - enemy y) / 1800, rounded
    toward 0, counts how many floor heights he is below the enemy (y points
    down). Level (bit 30) is set when n is 0 or 1. When the distance is above
    |n| * 1000 and below |n| * 1000 + Len, down (bit 29) is set for n of 0 or
    less and up (bit 31) for n above 0
 */
ULONG Em_atk_flg_set(INT Len);

/*
    returns 1 when the player is inside the blast of radius "range" at pos
    (Blast_in_range), and, unless DAMAGE_FLG_BUSY is set, takes 5 off his Life
    and starts his damage or death routine; returns 0 otherwise. Not called
 */
INT Blast_player_ck(ULONG range, VECTOR* pos);

/*
    returns 1 when the work's x/z position is nearer to pos than Blast_range and
    the height of its hit cylinder's centre differs from pos by less than its
    half height plus Blast_range, else 0. The work's radius is not added
 */
UCHAR Blast_in_range(ENEMY_WORK* em, VECTOR* pos);

/*
    applies a blast of kind "kind" (index of Blast_damage and Blast_rtn) with
    radius r at pos to the player and the enemies it reaches (Oba_ck_at),
    leaving out an enemy whose first part matrix the running effect is attached
    to and enemies with Damage_flg bits 0 and 1 both set. Kinds 0 and 1 also
    play enemy sound 10 and may poison the player (when two random bits are
    both 1). A work that is not busy loses Life by Blast_damage and starts its
    damage or death routine; an enemy takes Routine_1 from Blast_rtn, the
    player one by whether the blast is behind him. Returns the number reached,
    counting those with DAMAGE_FLG_BUSY set, which take no damage
    declared as an INT function without a parameter list for ESP_R.C
 */
#ifdef ESP_R_C
INT Blast_ck();
#else
UCHAR Blast_ck(USHORT r, VECTOR* pos, UCHAR kind);
#endif

#endif      // ATTACK_H
