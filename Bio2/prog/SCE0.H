/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE0.H
 */

#ifndef SCE0_H
#define SCE0_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "EM_SUB.H"
#include "OM.H"

// files of one room object model (ROOM_WORK.pOmodel[])
struct tagMODEL_LINK_INFO
{
    ULONG* Tim_adr;     // the model's TIM
    ULONG* Tmd_adr;     // the model's TMD
};

// one script task. in the arrays of [4], the first index is Sub_ctr (the Gosub depth). the second
// index is the loop depth in Loop_if_class, Lstack, Lbreak and Lcnt, the if-block level in Stack
struct tagSCE_TASK
{
    UCHAR Routine0;             // cleared by Event_init, no other use found
    UCHAR Status;               // 0 = idle
    SCHAR Sub_ctr;              // Gosub depth
    UCHAR Task_level;           // the task's number
    SCHAR Ifel_ctr[4];          // if-block depth, -1 = none
    SCHAR Loop_ctr[4];          // loop depth, -1 = none
    UCHAR Loop_if_class[4][4];  // if-block depth saved by For, For2, While, Do and Switch
    UCHAR* Data;                // script read position
    UCHAR* Lstack[4][4];        // loop start
    UCHAR* Lbreak[4][4];        // loop exit
    USHORT Lcnt[4][4];          // loop and sleep counters
    UCHAR* Stack[4][8];         // if-block jump targets
    UCHAR** pS_SP;              // top of Stack[Sub_ctr]
    UCHAR* Ret_addr[4];         // Gosub return positions
    ENEMY_WORK* pWork;          // work the script drives; cast for OBJ_MODEL_WORK
    SHORT Spd[12];              // speeds, then accelerations: [0..2] position, [3..5] direction
};

// script state
struct tagSCENARIO
{
    SCE_TASK Sce_task[14];  // 0-9 room script, 10-13 when Type is not 0
    ULONG Random_base;      // script random state
    UCHAR* pCScd;           // current script
    ENEMY_WORK* pC_em;      // enemy whose model data the next one of its Id shares
    UCHAR C_id;             // Id of that model
    UCHAR C_model_type;     // its Model_type
    UCHAR Type;             // script type: 0 = the room script
    UCHAR Cut_old;          // previous cut number
    UCHAR C_kind;           // Em_kind_search result of the last enemy set up
    UCHAR unk1431[3];       // unknown
};

// script opcode handler
typedef ULONG (*SCE_JMP_FUNC)(SCE_TASK* pSce);

// globals
extern UCHAR Mizu_size_tbl[][2];    // water grid size per Sc_id: width, depth
extern UCHAR Mizu_tbl[];            // first row in Mizu_struct_tbl per Sc_id
extern USHORT Mizu_struct_tbl[];    // one bit per cell, bit 15 = first cell
extern SCE_JMP_FUNC Sce_jmp_tbl[];  // script opcode handlers
extern UCHAR Em_kind_tbl[];         // (Id, kind) byte pairs
extern SCENARIO Sce;                // script state

// prototypes

/*
    seeds the script random state, clears the script flag arrays 3 to 11 of
    Flg_addr, the work ids and the area table, and resets all 14 script tasks
 */
VOID Sce_test_init(VOID);

/*
    draws a water model, then walks its cell grid, in a direction that follows the
    quadrant of Cdir_y, and sets or clears the top byte of each cell polygon's tag:
    set when the cell's centre is inside the camera region G.Cccut
 */
VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei);

/*
    looks an enemy Id up in Em_kind_tbl; returns 0x80 when it is not found. The
    loop runs only while the first byte of the pair about to be compared is
    0xFF. The first pair's is not, so with this table every Id returns 0x80
 */
ULONG Em_kind_search(ULONG Id);

/*
    steps the script random number and stores its low halfword
 */
VOID Sce_rnd_set(VOID);

/*
    clears the room object works and loads the pictures of the room's object models
 */
VOID Sce_model_init(VOID);

/*
    sets F_atari, U_atari, Use_id and Get_id to -1 and clears the second word
    of Room_flg
 */
VOID Sce_work_clr(VOID);

/*
    resets At_obj_no and At_sce_no of the player, the live enemies and the room
    objects
 */
VOID Sce_work_clr_at(VOID);

/*
    resets for a new room: the 10 room script tasks, the script area table and
    related work
 */
VOID Sce_work_clr_set(VOID);

/*
    clears the script area pointer table
 */
VOID Sce_aot_init(VOID);

/*
    starts event Evt_no of the current script on a task
 */
VOID Event_init(SCE_TASK* pSce, ULONG Evt_no);

/*
    starts an event on task Task_level, with its speeds and Sub_ctr cleared. A
    task number of 10 or more (Sce.Type 0) or 14 or more (other types) takes the
    first idle task of 2-9 or 10-13 instead, or the last of them when none is
    idle
 */
VOID Event_exec(ULONG Task_level, ULONG Evt_no);

/*
    on room entry: resets the script work, starts event 0 of the pScdx script on
    task 0 and event 0 of the main script on task 1, clears the enemy slots, the
    enemy count and the record of the last enemy set up, runs the tasks and calls
    Col_chg_init
 */
VOID Sce_scheduler_set(VOID);

/*
    runs the scripts of a frame: starts event 1 of the main script on task 1 and
    runs tasks 0-9. Does nothing while STOP_SCE_SCHEDULER is set
 */
VOID Sce_scheduler(VOID);

/*
    runs tasks 0-9. An opcode handler returns 1 to go on and 2 to yield; any
    other value leaves the innermost if block, or yields when there is none.
    Then calls Sce_work_clr and Sce_work_clr_at
 */
VOID Sce_scheduler_main(VOID);

#endif      // SCE0_H
