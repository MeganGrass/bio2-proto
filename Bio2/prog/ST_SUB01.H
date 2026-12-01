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
    its item. Later empty slots stay empty. A double width item moves by one
    slot like any other, so it can end up with its halves on different rows.
    Does nothing when no slot is empty
 */
VOID Sort_item(VOID);

/*
    puts num of item id into the list and loads its picture from adr. Ids 0x0E
    to 0x13, the double width items, take the first two slots: slots 0 to 7
    move up by two, over whatever slots 8 and 9 held, and the equipped slot
    number is raised by two, even when it is 0x80. Any other id goes into the
    first empty slot, which is not checked to exist.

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
    St.Mixed_pix_no the number of its picture; unless type or that number is 0,
    the result pictures are read into St_load_buf. "first" and "second" are the
    slots under the first and second cursor, a double width item's being its
    left half. Does not close up an emptied slot.

    0   nothing
    1   the earlier of the two slots gets the result and both counts, and the
        other is emptied
    2   the counts go into the first slot. When they fit its item's largest
        count, it takes the result's id and the other slot is emptied;
        otherwise it is filled to that count and the rest stays in the second
        slot, both keeping their ids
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
    St.Mixed_id and its picture number in St.Mixed_pix_no and returns the way
    of mixing (see Mix_item). Returns 0, storing nothing, when it is not, when
    the second slot is empty or both cursors are on one item, and when the
    first entry's partner id is 0.
 */
UCHAR Check_item_mix(VOID);

/*
    returns 1 when an item is equipped and its count is not 0, 0 otherwise. A
    double width item's count is read from its left half
 */
INT Equip_item_ck(VOID);

/*
    takes one from the equipped item's count (a double width item's left half);
    returns 0 when the count was already 0, 1 otherwise. Does not check that an
    item is equipped
 */
INT Equip_item_decrease(VOID);

/*
    returns 1 when the first mix partner of the equipped item (its
    ammunition) is found and the first slot holding it is not slot 0, 0
    otherwise. An item with no mix entries has partner 0, which an empty slot
    matches
 */
INT Tama_reload_ck(VOID);

/*
    reloads: moves ammunition from its slot into slot St.Equip_item_no itself
    (for a double width item, whichever half that is). When the ammunition slot
    holds more than the weapon's largest count, that many are added, without
    counting what the weapon already holds; otherwise all are added and the
    ammunition slot is emptied. Does not check that there is ammunition
 */
VOID Tama_reload(VOID);

/*
    returns the player's condition, which picks the status screen's condition
    sprite, wave and wave colour: 3 when PL_STAT_POISON is set, otherwise 0 for
    life of 80 or more, 1 for 20 or more and 2 below that
 */
UCHAR Life_status_ck(VOID);

#ifdef _ST_SUB01_C_

/*
    returns the sum of the two slot counts of a mix
 */
static inline INT Item_num_sum(UCHAR a, UCHAR b);
#endif

#endif      // ST_SUB01_H
