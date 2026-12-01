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

// a TMD object entry as the drawing functions see it. In the game's models a packet at prim_top
// is index words only, 3 for a triangle or 4 for a quadrangle, each a normal number (low half)
// and a vertex number (high half); the texture words are kept apart (see tagTMD_OBJ). The Sort
// and PresetObject functions with _tmd in their names, and Tmd_tex_move, read standard TMD
// packets instead, where a header word and the texture words come before the index words
struct tagTMD_HEAD
{
    SVECTOR* ver_top;       // vertices
    ULONG n_ver;            // number of vertices
    SVECTOR* nor_top;       // normals
    ULONG unk0C;            // not read here
    ULONG* prim_top;        // packets
    ULONG n_poly;           // number of packets
};

// the start of a model work: its two primitive lists, each a TMD object and double-buffered
// packets, GT3 for the first and GT4 for the second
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

// data of an item AOT record, after its region (SCE_AOT or SCE_AOT2)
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
extern CODE_PTR Mess_func_tbl[];    // routines that messages call (Mess_branch_exec)
// enemy archive tables (DEF\CD_EMD.H)
extern DATA_POS cdemd0_pos[64];     // CDEMD0.EMS file index, by enemy Id - 0x10
extern UCHAR cdemd0_sum[64];        // check byte of each CDEMD0.EMS file
extern DATA_POS cdemd1_pos[64];     // CDEMD1.EMS file index, by enemy Id - 0x10
extern UCHAR cdemd1_sum[64];        // check byte of each CDEMD1.EMS file
extern UCHAR Md_unused_data0[];     // unused
extern CHAR Emd_name[];             // enemy model path, unused
extern CHAR Emd_pl_name[];          // player's enemy model path, unused
extern UCHAR Md_unused_data1[];     // unused
extern SHORT Bomb_tbl[];            // scale of a part's polygon offsets for each blast frame

// prototypes

/*
    takes away the item of the AOT record at G.pAot_data: clears the record's Id
    (switching the area off) and the Be_flg of the item's model
    Ob_model[Om_no] (Om_no is not checked), sets its flag in Item_flg and stores
    its id in Get_id. A message routine (Mess_func_tbl)
 */
VOID Item_aot_off(VOID);

/*
    shifts the textures that a standard TMD's textured primitives use, mapping
    its offsets first if needed: adds Du to each texture page and Dv to each
    CLUT row. Mode 0 adds Du, 1 adds Dv, 2 both. Returns the first word of the
    TMD. Unused
 */
ULONG Tmd_tex_move(UCHAR Mode, ULONG* pTmd, LONG Du, LONG Dv);

/*
    prepares a game model's TMD for the textures' place in VRAM: maps its
    offsets, adds the texture page Ctp and CLUT row Ccl to its texture records
    (Mode 0 the page, 1 the row, 2 both) and moves the records to the block that
    ends at MD_PRIM_TOP. Returns the first word of the TMD (Emd_load puts the
    model data's size there)
 */
ULONG Mapping_tmd(UCHAR Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl);

/*
    loads the model file of enemy pEm->Id from the player's enemy archive to
    Mem_top: sets the work's data pointers, colour, texture page and CLUT,
    uploads the texture, sleeps the task for a frame and maps the model.
    pEm->Model_type 1 moves the model down over the sub0 and sub1 motion data
    (Sce_em_set then points the sub pointers at an earlier enemy's); 2 drops
    the file's main motion data and uses the player's. The arguments Id and
    Model_type are not read. Returns the first free address after the model
 */
ULONG* Emd_load(ULONG Id, ULONG Model_type, ENEMY_WORK* pEm, UCHAR* Mem_top);

/*
    builds two POLY_GT3 packets (one per display buffer), mid grey, at G_packet
    for each standard TMD triangle packet of pMw's first object and stores their
    address in pMw->pPacket. Returns the address after them. Unused
 */
ULONG* PresetObjectGT3_tmd(MD_WORK* pMw, ULONG* G_packet);

/*
    does what PresetObjectGT3_tmd does for quadrangles, with the second object
    and pMw->pPacket2; the code byte written is that of a triangle. Unused
 */
ULONG* PresetObjectGT4_tmd(MD_WORK* pMw, ULONG* G_packet);

/*
    turns the offsets in a TMD's object entries into addresses, once; pHead
    points at the TMD's second word, its flags
 */
VOID mapModelingData(ULONG* pHead);

/*
    projects and lights the textured triangles of standard TMD packets and adds
    the facing ones with a depth of 64 or more to this buffer's Ot1. bp is this
    buffer's first packet. The GTE matrices must already be set. pCol is the
    base colour. Toumei 1 makes the triangles semi-transparent. Stores the
    packet code in pCol->cd
 */
VOID SortGT3_tmd(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei);

/*
    does what SortGT3_tmd does with textured quadrangles
 */
VOID SortGT4_tmd(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei);

/*
    composes two transforms into m2: m1 applied first, then m0. Of m1's
    translation only the low 16 bits (signed) of each component are used. m2 may
    be m1. Leaves m0 in the GTE rotation and translation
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
    shifts the textures of a model's built packets: adds U and V to the texture
    coordinates and replaces the low five bits of the texture page (the page
    number) by Tpage. It also adds Clut to the CLUT row, but then ORs the old
    row bits, not the x bits, into the new id: the rows get mixed and the CLUT's
    x is lost. Unused
 */
VOID Texture_Move(MD_WORK* pW, USHORT Tpage, USHORT U, USHORT V, USHORT Clut);

/*
    draws a blown apart part's triangles unlit in the part's colour, without a
    facing test, queuing those with a depth of 64 or more. The GTE must hold
    the part's screen transform. Each triangle is displaced in model space by
    (x / 32, (y + 300) / 64, z / 32) * Bomb_tbl[Free.Bomb.Cnt0], where x, y, z
    is its second vertex, so the pieces fly apart as the blast frame advances
 */
VOID Bomb_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, PARTS_W* pP);

/*
    draws a blown apart part's quadrangles as Bomb_Parts_SortGT3 draws triangles
    and advances the blast frame
 */
VOID Bomb_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, PARTS_W* pP);

/*
    draws a part's lit triangles with the first vertex of each moved along the
    world y axis by Free.Ryu.Gt3_y, which takes one step of Gt3_gy per call.
    The offset is cut so that the part's world y plus the vertex's model y plus
    the offset is at most 0 (y points down). Culling uses the unmoved vertex.
    Queues those with a depth of 64 or more and stores the packet code in
    pCol->cd
 */
VOID Ryu_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, CVECTOR* pCol, PARTS_W* pP);

/*
    does what Ryu_Parts_SortGT3 does for lit quadrangles, moving the fourth
    vertex by Gt4_y, which takes one step of Gt4_gy
 */
VOID Ryu_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, CVECTOR* pCol, PARTS_W* pP);

/*
    sets every packet of a model, in both buffers, semi-transparent and sets
    bit 5 of its texture page (a bit of the semi-transparency mode). The drawing
    functions write the packet code again. Unused
 */
VOID Late_set(MD_WORK* pMw);

/*
    tints this buffer's packets of a model: averages each polygon's second vertex
    colour with Pluscolor_1 and its third with Pluscolor_2 (0x00BBGGRR). The lit
    drawing functions write these colours anew, so it is applied after them
 */
VOID Model_color_plus(MD_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2);

/*
    moves G.pEm one step in x and z: the distance Spd_x, in the direction of its
    heading turned by Dir (4096 = one turn; 0x800 moves backwards)

    declared without a parameter list outside MD_SUB.C: those callers pass their
    arguments unconverted (SCE_AT a LONG direction, EM20 an INT expression)
 */
#ifdef MD_SUB_C
VOID Add_speedXZ(SHORT Dir);
#else
VOID Add_speedXZ();
#endif

/*
    projects and lights the textured triangles of standard TMD packets into
    packets pPk and queues the facing ones with a depth of 64 or more, setting
    each queued one semi-transparent. Stores the packet code in pCol->cd
 */
VOID SortGT3_tmd_semi(TMD_HEAD* pTmd, POLY_GT3* pPk, CVECTOR* pCol);

/*
    does what SortGT3_tmd_semi does for textured quadrangles
 */
VOID SortGT4_tmd_semi(TMD_HEAD* pTmd, POLY_GT4* pPk, CVECTOR* pCol);

/*
    swings the four hair parts, parts 17 to 20, which hang in a chain from part
    8 (the neck part that Rot_neck turns), for one frame. Rebuilds pEm->M and
    part 8's world matrix first and reduces part 0's Cdir.vz to 0-0xFFF
 */
VOID Op_PartsSort05(ENEMY_WORK* pEm);

/*
    swings one hanging part under the parent matrix opw, one frame of a damped
    pendulum about Z and about X.
    jyu, jyu_x: length of the pendulum for the angle about Z and about X
    mg, mg_x: extra drop of its lag point along the world y axis
    ow, ow_x: strength of the pull toward the rest angle z_under, x_under
    air_u, air_u_x: damping; each speed loses 1 / air_u of itself per frame
    now_y: heading of the part this frame
    The speeds are kept in Free.Neck, the angles in Cdir. Sets the part's world
    position (M.t under opw), its Cdir and its world rotation
 */
VOID Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw, SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under,
                SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y);

/*
    returns the angle about Z of a hanging part from (rxz, ry), its offset from
    its lag point (sideways, and down the y axis): atan2(rxz, -ry), 4096 = one
    turn, the turn about Z that points the part's +y axis at the lag point
 */
SHORT W_rot(SHORT rxz, SHORT ry);

/*
    returns the angle about X of a hanging part: atan(rxz / |ry|), within a
    quarter turn either way, where rxz is the z offset from its lag point
    negated and ry the y offset. For ry = 0 it returns the quarter turn of the
    opposite sign
 */
SHORT W_rot_x(SHORT rxz, SHORT ry);

/*
    projects and lights a game model's textured triangles, from records of six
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
    builds both buffers' POLY_GT3 packets of a game model, mid grey, at
    G_packet from its texture records and stores their address in pMw->pPacket.
    The object entry's seventh word, the records' address, is then replaced by
    the packets' address tagged with 0xFF in the top byte; for an entry already
    tagged, the packets are copied from there instead. Returns the address after
    the packets
 */
ULONG* PresetObjectGT3_neo(MD_WORK* pMw, ULONG* G_packet);

/*
    builds or copies POLY_GT4 packets as PresetObjectGT3_neo does and stores
    their address in pMw->pPacket2; the code byte written is that of a triangle
 */
ULONG* PresetObjectGT4_neo(MD_WORK* pMw, ULONG* G_packet);

#endif      // MD_SUB_H
