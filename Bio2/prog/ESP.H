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

// one entry of a move sequence: an effect's routines, motion and routine parameters. A slot works on
// a copy (ESP_WORK.Mseq), which Esp_07 replaces with the next entry. Unless slot flag 0x20 is set,
// Esp_move adds Rot, Speed and Add once a frame; angles are 4096 to a turn
struct tagESP_MSEQ
{
    USHORT Routine0;        // Esp_tblj index, run in the first pass of Esp_move and when a slot starts
    USHORT Routine1;        // Esp_tblj index, run after the position update
    USHORT Transx;          // x scale of the sprites (see Esp_trans_main)
    USHORT Transy;          // y scale of the sprites
    SHORT Add_x;            // added to Speed_x
    SHORT Add_y;            // added to Speed_y
    SHORT Add_z;            // added to Speed_z
    USHORT Free0;           // parameter or counter of the effect routines
    SHORT Speed_x;          // added to Mov_x
    SHORT Speed_y;          // added to Mov_y
    SHORT Speed_z;          // added to Mov_z
    USHORT Free1;           // parameter or counter of the effect routines
    SHORT Rot_x;            // added to Cdir_x
    SHORT Rot_y;            // added to Cdir_y
    SHORT Rot_z;            // added to Cdir_z
    USHORT Free2;           // parameter or counter of the effect routines
    SHORT Cdir_x;           // rotation applied to Mov, x
    SHORT Cdir_y;           // rotation applied to Mov, y
    SHORT Cdir_z;           // rotation applied to Mov, z
    USHORT Free3;           // parameter or counter of the effect routines
};

// animation step; Time 0 with pGp 0 ends the effect, Time 0xFF jumps to step pGp
struct tagESP_ANM
{
    UCHAR pGp;              // first sprite group entry of the step, or the jump target
    UCHAR nSpr;             // sprites of the step
    UCHAR Time;             // frames the step is held
    UCHAR Twh;              // width and height of one sprite's texture, in texels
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

// head of an effect's data block; Ndat ESP_ANM steps, then Nsprg ESP_SPRG entries, then the
// move tables (Esp_mv)
struct tagESP_DATA_HDR
{
    USHORT Ndat;            // number of animation steps
    USHORT Nsprg;           // number of sprite group entries
    USHORT Clut;            // CLUT id, stored by Esp_data_set1
    USHORT Tpage;           // texture page, stored by Esp_data_set1
    ESP_ANM Anmseq[1];      // animation steps
};

// one effect slot
struct tagESP_WORK
{
    ESP_MSEQ Mseq;          // current move-sequence entry
    SHORT Pos_x;            // x position computed by Esp_move, the point that is drawn
    SHORT Pos_y;            // y position computed by Esp_move
    SHORT Pos_z;            // z position computed by Esp_move
    SHORT DirY;             // heading given to Esp_call
    USHORT Tpage;           // texture page
    USHORT Clut;            // CLUT id
    LONG Mov_x;             // accumulated movement x, before the rotation by Mseq.Cdir
    LONG Mov_y;             // accumulated movement y
    LONG Mov_z;             // accumulated movement z
    // Esp_call and Esp_call2 copy a VECTOR over Hot_x to Hot_z. Its pad lands on the start of m,
    // which is set afterwards
    LONG Hot_x;             // origin x, in the coordinates of m
    LONG Hot_y;             // origin y
    LONG Hot_z;             // origin z
    MATRIX m;               // matrix the effect is placed by
    // slot flags, 0 = free (see Esp_move and Eff_sprt_trans):
    //   0x01  running: updated each frame
    //   0x02  drawn, when also running
    //   0x04  m is copied from *pMat each frame
    //   0x08  waiting to start: Esp_move clears it and flips bit 0. A slot that is drawn with it
    //         set gets its sprites built twice
    //   0x10  the sprites are semi-transparent
    //   0x20  Cdir, Mov and Speed stand still
    //   0x40  the animation step is not advanced
    //   0x80  m also turns the movement, and DirY is not used (see Esp_move)
    UCHAR Be_flg;           // slot flags, listed above
    UCHAR Anm_time;         // frames left in the animation step
    UCHAR Anm_cnt;          // animation step
    UCHAR Mov_cnt;          // index of the current entry of the move sequence
    UCHAR Id;               // effect id
    UCHAR Type;             // type given to Esp_call: bits 0-2 move table, bits 3-7 CLUT line offset
    USHORT Mag;             // magnification of the sprites, given to Esp_call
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
extern UCHAR Esp_unk_aa[8];      // unknown; no code names it
extern UCHAR Esp_unk_ao[0x10];   // unknown; no code names it
extern UCHAR Esp_unk_at[0x88];   // unknown; no code names it
extern UCHAR Esp_unk_tz9[4];     // unknown; no code names it

/*
    one-time set-up: frees the effect slots, empties the tables, reads
    "CORE00.ESP" (the effects that stay loaded in every room) and registers its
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
    registers up to 8 effects of an effect file: records their ids in
    Eff_id_buf from entry type on and sets their Esp_dt and Esp_mv. The ids are
    the bytes at ptr8 (0xFF ends them, and is recorded too). The offsets of the
    data blocks are words read backwards from ptr32, first the first effect's,
    and are added to addr
    returns the number registered
 */
UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, UCHAR type);

/*
    loads the textures of the room's effects (Eff_id_buf[8] on, up to 0xFF)
    into VRAM. Their TIMs are given by eight offsets from ptr, read backwards
    from the word before plong. For each, stores the CLUT id and the low byte
    of the texture page in the effect's data head and adds the texture's y in
    its page to the V of every sprite group entry. Changes the TIMs' VRAM
    places and the effect data where they lie
 */
VOID Esp_data_set1(ULONG* plong, UCHAR* ptr);

/*
    spawns an effect: bit = Id << 24 | type << 16 | Mag. type & 7 selects the
    move table and type >> 3 moves the CLUT down that many VRAM lines. pmat is
    the parent matrix: it is copied now and its address kept (pMat). svec is
    the origin under it, or 0 for none; dir_y is the effect's heading (4096 =
    one turn). One slot is taken for each move group of the table, running and
    drawn. Id is not checked for being loaded
    returns the slot taken last, which has the table's first group, or 0xFF
    when the pool runs out; slots already taken stay in use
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
    per-frame update of the effects, in two passes over the slots. The first
    runs Routine0 of each running slot (Be_flg bit 0). The second starts a
    waiting slot (bit 3, running its Routine0) and then, for a running one:
    refreshes its matrix from pMat (bit 2), computes its position (bit 7
    selects the transform), runs Routine1, advances rotation, movement and
    speed unless bit 5 is set, and counts down the animation step (bit 6 holds
    the step). What Routine1 does to the movement shows in the position from
    the next call. Nothing runs while STOP_ESP_FX is set
 */
VOID Esp_move(VOID);

#endif      // ESP_H
