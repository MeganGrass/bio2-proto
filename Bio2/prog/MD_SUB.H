/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MD_SUB.H
 */

#ifndef MD_SUB_H
#define MD_SUB_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>

// a TMD object entry as the drawing functions see it. A routine that reads triangle packets by
// halfwords casts pPrim
struct tagTMD_HEAD
{
    SVECTOR* pVert;         // vertices
    ULONG n_vert;           // number of vertices
    SVECTOR* pNorm;         // normals
    ULONG unk0C;            // not read here
    ULONG* pPrim;           // packets
    ULONG n_prim;           // number of packets
};

// the start of a model work: its two primitive lists, each a TMD object and double-buffered
// packets for GT3 or GT4
struct tagMD_WORK
{
    ULONG Attribute;        // bits 2-3: semi-transparency mode (texture page bits) of new packets;
                            // cleared by part set-up
    TMD_HEAD* pTmd;         // TMD object entry of the triangles
    POLY_GT3* pPacket;      // their packets, two per polygon, one per display buffer
    TMD_HEAD* pTmd2;        // TMD object entry of the quadrangles
    POLY_GT4* pPacket2;     // their packets, two per polygon, one per display buffer
};

// TMD object table entry
struct tagTMD_OBJ
{
    ULONG* vert_top;        // vertices
    ULONG n_vert;           // number of vertices
    ULONG* normal_top;      // normals
    ULONG n_normal;         // number of normals
    ULONG* primitive_top;   // packets
    ULONG n_primitive;      // number of packets, and of texture records
    // seventh word. In the game's models, once mapModelingData has made it an address, it points at
    // the texture records (3 or 4 words each), which Mapping_tmd moves. PresetObjectGT3_neo and
    // PresetObjectGT4_neo replace it with the address of the packets they build, tagged with 0xFF
    // in the top byte
    ULONG* scale;
};

// data of an item AOT record, after its region
struct tagITEM_AOT_DATA
{
    USHORT Item_id;         // item id
    USHORT Item_num;        // number given to Set_item with the id
    USHORT Flg_no;          // bit to set in G.SaveData.Item_flg
    UCHAR Om_no;            // Ob_model[] slot
};

// CD sector offset and size of a file inside an archive
struct tagDATA_POS
{
    ULONG Offset;           // CD sector offset
    ULONG Size;             // file size in bytes
};

// globals
extern CODE_PTR Mess_func_tbl[];    // message end routines, called by MOJIDISP
// enemy archive tables (DEF\CD_EMD.H)
extern DATA_POS cdemd0_pos[64];     // CDEMD0.EMS file index, by enemy Id - 0x10
extern UCHAR cdemd0_sum[64];        // CDEMD0.EMS checksum table
extern DATA_POS cdemd1_pos[64];     // CDEMD1.EMS file index, by enemy Id - 0x10
extern UCHAR cdemd1_sum[64];        // CDEMD1.EMS checksum table
extern UCHAR Md_unused_data0[];     // unused
extern CHAR Emd_name[];             // enemy model path, unused
extern CHAR Emd_pl_name[];          // player's enemy model path, unused
extern UCHAR Md_unused_data1[];     // unused
extern SHORT Bomb_tbl[];            // scale of a part's polygon offsets for each blast frame

// prototypes

/*
    removes the item of the AOT record at G.pAot_data: clears the record's Id
    and the Be_flg of its model, sets its flag in Item_flg and stores its id in
    Get_id
 */
VOID Item_aot_off(VOID);

/*
    moves the textured primitives of a TMD, mapping its offsets first if needed.
    Du is added to the high half of a primitive's third word and Dv, from bit
    22, to its second word: Mode 0 adds Du, 1 adds Dv, 2 both. Returns the
    first word of the file
 */
ULONG Tmd_tex_move(UCHAR Mode, ULONG* pTmd, LONG Du, LONG Dv);

/*
    maps a model's offsets, adds the texture page Ctp and CLUT row Ccl to its
    texture records (Mode 0 the page, 1 the row, 2 both) and moves the records
    to the block that ends at MD_PRIM_TOP. Returns the first word of the file
 */
ULONG Mapping_tmd(UCHAR Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/*
    reads the model file of enemy pEm->Id to Mem_top, sets the work's data
    pointers, colour, texture page and CLUT, uploads the texture, sleeps the
    task for a frame and maps the model. pEm->Model_type 1 moves the model down
    over the sub0 animation data; 2 drops the file's base animation and uses the
    player's. The arguments Id and Model_type are not read. Returns the first
    free address after the model
 */
ULONG* Emd_load(ULONG Id, ULONG Model_type, ENEMY_WORK* pEm, UCHAR* Mem_top);

/*
    builds two POLY_GT3 packets at G_packet for each raw TMD triangle packet of
    a model and stores their address in pMw->pPacket. Returns the address after
    them
 */
ULONG* PresetObjectGT3_tmd(MD_WORK* pMw, ULONG* G_packet);

/*
    builds two POLY_GT4 packets at G_packet for each raw TMD quadrangle packet
    of a model and stores their address in pMw->pPacket2; the code byte written
    is that of a triangle. Returns the address after them
 */
ULONG* PresetObjectGT4_tmd(MD_WORK* pMw, ULONG* G_packet);

/*
    turns the offsets in a model's object entries into addresses, once
 */
VOID mapModelingData(ULONG* pHead);

/*
    projects and lights the textured triangles of raw TMD packets and adds the
    facing ones with a depth of 64 or more to this buffer's Ot1. Toumei 1 makes
    them semi-transparent. Stores the packet code in pCol->cd
 */
VOID SortGT3_tmd(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei);

/*
    does what SortGT3_tmd does with textured quadrangles
 */
VOID SortGT4_tmd(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei);

/*
    composes m0 with m1 into m2; of m1's translation only the low 16 bits of
    each component are used. Leaves m0 in the GTE rotation and translation
 */
VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2);

/*
    projects a model's textured triangles without lighting, from records of six
    halfwords, gives the first vertex of each facing one the colour pCol and
    adds those with a depth of 64 or more to this buffer's Ot1. Toumei 1 makes
    them semi-transparent. Stores the packet code in pCol->cd
 */
VOID SortGT3_lno(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei);

/*
    does what SortGT3_lno does for textured quadrangles, from records of eight
    halfwords
 */
VOID SortGT4_lno(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei);

/*
    moves a model's packets to another texture page and texture position: adds U
    and V to the texture coordinates and replaces the low five bits of the
    texture page by Tpage. The new CLUT id is the old row advanced by Clut,
    ORed with the old row bits; its x bits are lost.
 */
VOID Texture_Move(MD_WORK* pW, USHORT Tpage, USHORT U, USHORT V, USHORT Clut);

/*
    draws a blown apart part's triangles unlit in the part's colour, without a
    facing test, queuing those with a depth of 64 or more. Each is offset by its
    second vertex, scaled by Bomb_tbl of the blast frame Free.Bomb.Cnt0: x and z
    by 1/32, y, after adding 300, by 1/64
 */
VOID Bomb_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, PARTS_W* pP);

/*
    draws a blown apart part's quadrangles as Bomb_Parts_SortGT3 draws triangles
    and advances the blast frame
 */
VOID Bomb_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, PARTS_W* pP);

/*
    draws a part's lit triangles with the first vertex of each moved by the
    height offset Free.Ryu.Gt3_y, which takes one step of Gt3_gy per call. The
    offset is cut so that the part's world y plus the vertex's model y plus the
    offset is at most 0. Culling uses the unmoved vertex. Queues those with a
    depth of 64 or more and stores the packet code in pCol->cd
 */
VOID Ryu_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, CVECTOR* pCol, PARTS_W* pP);

/*
    does what Ryu_Parts_SortGT3 does for lit quadrangles, moving the fourth
    vertex by Gt4_y, which takes one step of Gt4_gy
 */
VOID Ryu_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, CVECTOR* pCol, PARTS_W* pP);

/*
    makes every packet of a model semi-transparent and sets bit 5 of its
    texture page
 */
VOID Late_set(MD_WORK* pMw);

/*
    averages the second and third vertex colours of this buffer's packets with
    Pluscolor_1 and Pluscolor_2
 */
VOID Model_color_plus(MD_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2);

/*
    moves G.pEm in x and z by the distance Spd_x along its direction turned by
    Dir

    declared without a parameter list outside MD_SUB.C: those callers pass their
    arguments unconverted (SCE_AT a LONG direction, EM20 an INT expression)
 */
#ifdef MD_SUB_C
VOID Add_speedXZ(SHORT Dir);
#else
VOID Add_speedXZ();
#endif

/*
    projects and lights the textured triangles of raw TMD packets into packets
    pPk and queues the facing ones with a depth of 64 or more, setting each
    queued one semi-transparent. Stores the packet code in pCol->cd
 */
VOID SortGT3_tmd_semi(TMD_HEAD* pTmd, POLY_GT3* pPk, CVECTOR* pCol);

/*
    does what SortGT3_tmd_semi does for textured quadrangles
 */
VOID SortGT4_tmd_semi(TMD_HEAD* pTmd, POLY_GT4* pPk, CVECTOR* pCol);

/*
    swings the four hair parts, parts 17 to 20, which hang in a chain from part
    8. Rebuilds pEm->M and part 8's world matrix first and reduces part 0's
    Cdir.vz to 0-0xFFF
 */
VOID Op_PartsSort05(ENEMY_WORK* pEm);

/*
    swings one hanging part under the parent matrix opw. Two points below its
    old position (distance jyu and jyu_x, shifted down by mg and mg_x) lag
    behind its new position and give the angles about Z and X. Each of the two
    spring angles kept in Free.Neck is damped by 1 / air_u (air_u_x) and pulled
    toward z_under (x_under) with strength ow (ow_x). Sets the part's world
    position from M.t under opw, and its Cdir and world rotation from the two
    new angles and the heading now_y.
 */
VOID Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw, SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under,
                SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y);

/*
    returns the angle about Z of a lagging part from its offset (rxz sideways,
    ry vertical)
 */
SHORT W_rot(SHORT rxz, SHORT ry);

/*
    returns the angle about X of a lagging part from its offset
 */
SHORT W_rot_x(SHORT rxz, SHORT ry);

/*
    projects and lights a model's textured triangles, from records of six
    halfwords, and adds the facing ones with a depth of 64 or more to this
    buffer's Ot1. Toumei 1 makes them semi-transparent. Stores the packet code
    in pCol->cd
 */
VOID SortGT3_neo(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei);

/*
    does what SortGT3_neo does for textured quadrangles, from records of eight
    halfwords
 */
VOID SortGT4_neo(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei);

/*
    builds both buffers' POLY_GT3 packets of a model at G_packet and stores
    their address in pMw->pPacket. The model's object entry is tagged with their
    address, and packets for an entry already tagged are copied from there.
    Returns the address after the packets
 */
ULONG* PresetObjectGT3_neo(MD_WORK* pMw, ULONG* G_packet);

/*
    builds or copies POLY_GT4 packets as PresetObjectGT3_neo does and stores
    their address in pMw->pPacket2; the code byte written is that of a triangle
 */
ULONG* PresetObjectGT4_neo(MD_WORK* pMw, ULONG* G_packet);

#endif      // MD_SUB_H
