/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ESP.H
 */

#ifndef ESP_H
#define ESP_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>

#define ESP_MAX 96          // effect slots

// one move-sequence entry, copied over the start of a slot (Esp_07)
struct tagESP_MSEQ
{
    USHORT Routine0;        // Esp_tblj index, first pass of Esp_move
    USHORT Routine1;        // Esp_tblj index, after the position update
    USHORT Transx;          // x scale of the sprites
    USHORT Transy;          // y scale of the sprites
    SHORT Add_x;            // added to Speed_x
    SHORT Add_y;            // added to Speed_y
    SHORT Add_z;            // added to Speed_z
    USHORT Free0;           // scratch of the effect routines
    SHORT Speed_x;          // added to Mov_x
    SHORT Speed_y;          // added to Mov_y
    SHORT Speed_z;          // added to Mov_z
    USHORT Free1;           // scratch of the effect routines
    SHORT Rot_x;            // added to Cdir_x
    SHORT Rot_y;            // added to Cdir_y
    SHORT Rot_z;            // added to Cdir_z
    USHORT Free2;           // scratch of the effect routines
    SHORT Cdir_x;           // rotation applied to Mov, x
    SHORT Cdir_y;           // rotation applied to Mov, y
    SHORT Cdir_z;           // rotation applied to Mov, z
    USHORT Free3;           // scratch of the effect routines
};

// animation step; Time 0 with pGp 0 ends the effect, Time 0xFF jumps to step pGp
struct tagESP_ANM
{
    UCHAR pGp;              // first sprite group entry of the step, or the jump target
    UCHAR nSpr;             // sprites of the step
    UCHAR Time;             // frames the step is held
    UCHAR Twh;              // texture size of one sprite
    SHORT Hotx;             // not accessed
    SHORT Hoty;             // not accessed
};

// sprite group entry
struct tagESP_SPRG
{
    UCHAR U;                // texture u
    UCHAR V;                // texture v
    SCHAR Ofsx;             // x offset of the sprite, in texels
    SCHAR Ofsy;             // y offset of the sprite, in texels
};

// head of an effect's data block; Ndat ESP_ANM steps, then Nsprg ESP_SPRG entries
struct tagESP_DATA_HDR
{
    USHORT Ndat;            // number of animation steps
    USHORT Nsprg;           // number of sprite group entries
    USHORT Clut;            // CLUT id, stored by Esp_data_set1
    USHORT Tpage;           // texture page, stored by Esp_data_set1
    ESP_ANM Anm[1];         // animation steps
};

// one effect slot
struct tagESP_WORK
{
    ESP_MSEQ Mseq;          // current move-sequence entry
    SHORT Pos_x;            // x position computed by Esp_move
    SHORT Pos_y;            // y position computed by Esp_move
    SHORT Pos_z;            // z position computed by Esp_move
    SHORT DirY;             // heading given to Esp_call
    USHORT Tpage;           // texture page
    USHORT Clut;            // CLUT id
    LONG Mov_x;             // accumulated movement x
    LONG Mov_y;             // accumulated movement y
    LONG Mov_z;             // accumulated movement z
    // origin x; Esp_call and Esp_call2 copy a VECTOR here, whose pad lands on the start of m
    LONG Hot_x;
    LONG Hot_y;             // origin y
    LONG Hot_z;             // origin z
    MATRIX m;               // matrix the effect is placed by
    // slot flags, see Esp_move and, for bits 1, 3 and 4, Eff_sprt_trans; 0 = free
    UCHAR Be_flg;
    UCHAR Anm_time;         // frames left in the animation step
    UCHAR Anm_cnt;          // animation step
    UCHAR Mov_cnt;          // move-sequence counter
    UCHAR Id;               // effect id
    UCHAR Type;             // type given to Esp_call
    USHORT Mag;             // magnification given to Esp_call
    MATRIX* pMat;           // parent matrix
    ESP_ANM* pAnmseq;       // animation steps
    ESP_SPRG* pSprg;        // sprite group entries
    ESP_MSEQ* pMoveseq;     // move sequence
};

extern VOID (*Esp_tblj[48])();   // effect routines
extern ESP_WORK Espwk[ESP_MAX];  // effect slot pool
extern USHORT EspInitReg0;       // set by Esp_init_C, otherwise unused
extern USHORT EspInitReg1;       // set by Esp_init_C, otherwise unused
extern USHORT EspInitReg2;       // set by Esp_init_C, otherwise unused
extern USHORT EspInitReg3;       // set by Esp_init_C, otherwise unused
extern ULONG* Esp_dt[32];        // data block per effect id
extern ULONG* Esp_mv[32];        // move table per effect id
extern ESP_WORK* pEf_work;       // slot being run
extern UCHAR Eff_id_buf[16];     // loaded effect ids: 0-7 core, 8-15 room, 0xFF unused

/*
    clears the effect slots and tables, reads "CORE00.ESP" and registers its
    effects
 */
VOID Esp_init_C(VOID);

/*
    frees all slots, drops the previous room's effects and loads the effects of
    the current room
    declared UCHAR but returns no value
 */
UCHAR Esp_init_R(VOID);

/*
    registers up to 8 effects into Eff_id_buf from entry type on: ids from
    ptr8 (0xFF ends), data block offsets read backwards from ptr32 and added
    to addr
    returns the number registered
 */
UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, UCHAR type);

/*
    loads the room effect TIMs (eight offsets read backwards from the word
    before plong, relative to ptr) into VRAM, stores each CLUT id and the low
    byte of the texture page in the effect's data head and moves its sprite V
    values
 */
VOID Esp_data_set1(ULONG* plong, UCHAR* ptr);

/*
    spawns an effect: bit = Id << 24 | type << 16 | Mag. type & 7 selects the
    move table and type >> 3 offsets the CLUT. One slot is taken per move group
    returns the last slot taken, or 0xFF when the pool runs out; slots already
    taken stay in use
 */
UCHAR Esp_call(ULONG bit, INT dir_y, MATRIX* pmat, VECTOR* svec);

/*
    Esp_call with Be_flg 0xA: Esp_move turns it into 3 and runs Routine0 before
    the first update
    declared as an INT function without a parameter list for ESP_R.C
 */
#ifdef ESP_R_C
INT Esp_call2();
#else
UCHAR Esp_call2(ULONG bit, INT dir_y, MATRIX* pmat, VECTOR* svec);
#endif

/*
    frees every slot with this Id and Type (and matrix, unless pmat is 0).
    Returns no value
 */
INT Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat);

/*
    sets Routine0 of every slot with this Id and Type (and matrix, unless pmat
    is 0). Returns no value
 */
INT Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat);

/*
    sets Routine0 of one slot
 */
VOID Esp_ctrl2(USHORT no, USHORT rtn);

/*
    per-frame update. The first pass runs Routine0 of running slots (Be_flg
    bit 0). The second starts new slots (bit 3, running their Routine0), places
    each running slot (bit 2 refreshes its matrix from pMat; bit 7 selects the
    transform), runs Routine1, moves it unless bit 5 is set and steps the
    animation (bit 6 holds the step). Nothing runs while STOP_ESP_FX is set
 */
VOID Esp_move(VOID);

#endif      // ESP_H
