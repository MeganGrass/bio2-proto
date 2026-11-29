/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ST_SUB01.H
 */

#ifndef ST_SUB01_H
#define ST_SUB01_H

#include "DEF\TYPES.H"
#include "STATUS.H"

// prototypes

/*
    closes the first empty item slot by moving every later slot and its picture
    down by one, then empties the last slot; the equipped slot number follows
    its item
 */
VOID Sort_item(VOID);

/*
    puts an item into the list and loads its picture. Ids 0x0E to 0x13 take the
    first two slots: slots 0 to 7 move up by two, over whatever slots 8 and 9
    held, and the equipped slot number is raised by two, even when it is 0x80.
    Any other id goes into the first empty slot, which is not checked to exist.

    Declared without a parameter list outside ST_SUB01.C: the item pick-up
    display in GAME passes num as a whole halfword
 */
#ifdef ST_SUB01_C
VOID Set_item(UCHAR id, UCHAR num, ULONG* adr);
#else
VOID Set_item();
#endif

/*
    returns the first empty item slot, or -1
 */
SCHAR Search_item(VOID);

/*
    returns the number of empty item slots
 */
UCHAR Count_item_space(VOID);

/*
    returns the first slot holding item id, or -1
 */
SCHAR Search_item_id(UCHAR id);

/*
    combines the items under the two cursors in the way type says, as reported
    by Check_item_mix. St.Mixed_id holds the id of the resulting item and
    St.mix_pix_no the number of its picture. "first" and "second" are the
    slots under the first and second cursor.

    0   nothing
    1   the earlier of the two slots gets the result and both counts, and the
        other is emptied
    2   the counts go into the first slot. When they fit its item's largest
        count, it takes the result's id and the other slot is emptied;
        otherwise it is filled and the rest stays in the second slot
    3   the same into the second slot
    4   the second slot gets the result with the first slot's count, and the
        first slot gets what the second held, but not its picture
    5   as 2 when the first slot is the earlier one, otherwise as 3
    6   the result goes into the earlier slot with the smaller of the two
        counts, and what is left over stays in the later slot

    returns type; for a type above 6 no return value is set
 */
UCHAR Mix_item(UCHAR type);

/*
    looks for the item under the second cursor among the mix entries of the
    item under the first. When it is there, stores the result's item id in
    St.Mixed_id and its picture number in St.mix_pix_no and returns the way
    of mixing (see Mix_item); returns 0 otherwise.
 */
UCHAR Check_item_mix(VOID);

/*
    returns 1 when an item is equipped and its slot's count is not 0, 0
    otherwise
 */
INT Equip_item_ck(VOID);

/*
    takes one from the equipped slot; returns 0 when it was already empty,
    1 otherwise
 */
INT Equip_item_decrease(VOID);

/*
    returns 1 when the first mix partner of the equipped item (its
    ammunition) is in a slot other than the first, 0 otherwise
 */
INT Tama_reload_ck(VOID);

/*
    moves ammunition from its slot into the equipped slot. When the ammunition
    slot holds more than the weapon's largest count, that many are added,
    without counting what the weapon already holds; otherwise all are added
    and the ammunition slot is emptied.
 */
VOID Tama_reload(VOID);

/*
    returns the player's condition: 3 when PL_STAT_POISON is set,
    otherwise 0 for life of 80 or more, 1 for 20 or more and 2 below that
 */
UCHAR Life_status_ck(VOID);

#ifdef _ST_SUB01_C_

/*
    returns the sum of the two slot counts of a mix
 */
static inline INT Item_num_sum(UCHAR a, UCHAR b);
#endif

#endif      // ST_SUB01_H
