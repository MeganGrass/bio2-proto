/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\TYPES.H
 */

#ifndef TYPES_H
#define TYPES_H

#include "MEM_MAP.H"

#define TRUE 1
#define FALSE 0

#define ON 1
#define OFF 0

// forward declarations
typedef struct tagATK_ENT ATK_ENT;
typedef struct tagATK_TBL ATK_TBL;
typedef struct tagAT_POS AT_POS;
typedef struct tagAT_SIZE AT_SIZE;
typedef struct tagBGM_CTR BGM_CTR;
typedef struct tagCFILE_INFO CFILE_INFO;
typedef struct tagCD_WORK CD_WORK;
typedef struct tagCFG_POS CFG_POS;
typedef struct tagCLUT_MOVE CLUT_MOVE;
typedef struct tagCLUT_SRC CLUT_SRC;
typedef struct tagCONFIG_WORK CONFIG_WORK;
typedef struct tagDATA_POS DATA_POS;
typedef struct tagDIE_BACK DIE_BACK;
typedef struct tagDIE_FONT DIE_FONT;
typedef struct tagDIE_WORK DIE_WORK;
typedef struct tagDMENU_WORK DMENU_WORK;
typedef struct tagDOOR DOOR;
typedef struct tagDOOR_CAMERA DOOR_CAMERA;
typedef struct tagDOOR_MODEL_SET_REC DOOR_MODEL_SET_REC;
typedef struct tagDOOR_MW DOOR_MW;
typedef struct tagDOOR_WORK DOOR_WORK;
typedef struct tagEDT_ENTRY EDT_ENTRY;
typedef struct tagEM10_FREE_WORK EM10_FREE_WORK;
typedef struct tagEM10_TURN EM10_TURN;
typedef struct tagEM1A_FREE_WORK EM1A_FREE_WORK;
typedef struct tagEM20_FREE_WORK EM20_FREE_WORK;
typedef struct tagEM21_FREE_WORK EM21_FREE_WORK;
typedef struct tagEM23_FREE_WORK EM23_FREE_WORK;
typedef struct tagEM24_ESP_POS EM24_ESP_POS;
typedef struct tagEM24_FREE_WORK EM24_FREE_WORK;
typedef struct tagEM25_FREE_WORK EM25_FREE_WORK;
typedef struct tagEM26_FREE_WORK EM26_FREE_WORK;
typedef struct tagEM27_FREE_WORK EM27_FREE_WORK;
typedef struct tagEM29_FREE_WORK EM29_FREE_WORK;
typedef struct tagEM2B_FREE_WORK EM2B_FREE_WORK;
typedef struct tagEM30_FREE_WORK EM30_FREE_WORK;
typedef struct tagENEMY_WORK ENEMY_WORK;
typedef struct tagESP_ANM ESP_ANM;
typedef struct tagESP_DATA_HDR ESP_DATA_HDR;
typedef struct tagESP_MSEQ ESP_MSEQ;
typedef struct tagESP_SPRG ESP_SPRG;
typedef struct tagESP_WORK ESP_WORK;
typedef struct tagFADE FADE;
typedef struct tagFLOOR_AREA FLOOR_AREA;
typedef struct tagFPOS FPOS;
typedef struct tagGAME GAME;
typedef struct tagGLOBAL GLOBAL;
typedef struct tagHIT_BOX HIT_BOX;
typedef struct tagIN_DOOR_WORK IN_DOOR_WORK;
typedef struct tagITEM_AOT_DATA ITEM_AOT_DATA;
typedef struct tagITEM_DATA ITEM_DATA;
typedef struct tagITEM_MIX_DATA ITEM_MIX_DATA;
typedef struct tagITEM_WORK ITEM_WORK;
typedef struct tagKAGE_WORK KAGE_WORK;
typedef struct tagKAN_HEAD KAN_HEAD;
typedef struct tagLIGHT_CUT_DATA LIGHT_CUT_DATA;
typedef struct tagLINE_SCR LINE_SCR;
typedef struct tagLOADTASK LOADTASK;
typedef struct tagMAIN_WORK MAIN_WORK;
typedef struct tagMAP_AOT MAP_AOT;
typedef struct tagMD_WORK MD_WORK;
typedef struct tagMODEL_LINK_INFO MODEL_LINK_INFO;
typedef struct tagMODEL_PACKET MODEL_PACKET;
typedef struct tagMONITOR MONITOR;
typedef struct tagMOJIDISP MOJIDISP;
typedef struct tagMOVIE_BG MOVIE_BG;
typedef struct tagMOVIE_BG_TBL MOVIE_BG_TBL;
typedef struct tagMOVIE_ENV MOVIE_ENV;
typedef struct tagMOVIE_FRAME MOVIE_FRAME;
typedef struct tagMOVIE_PIC MOVIE_PIC;
typedef struct tagMOVIE_STRIP MOVIE_STRIP;
typedef struct tagMOVIE_TBL MOVIE_TBL;
typedef struct tagMOVIE_WORK MOVIE_WORK;
typedef struct tagMWORK MWORK;
typedef struct tagOBJ_MODEL_WORK OBJ_MODEL_WORK;
typedef struct tagOM_CC OM_CC;
typedef struct tagOM_CC_WORK OM_CC_WORK;
typedef struct tagOM_MOVE OM_MOVE;
typedef struct tagPARTS_BOMB_FREE_WORK PARTS_BOMB_FREE_WORK;
typedef struct tagPARTS_COLOR_CH_FREE_WORK PARTS_COLOR_CH_FREE_WORK;
typedef struct tagPARTS_HEAD PARTS_HEAD;
typedef struct tagPARTS_NECK_FREE_WORK PARTS_NECK_FREE_WORK;
typedef struct tagPARTS_RYU_FREE_WORK PARTS_RYU_FREE_WORK;
typedef struct tagPARTS_W PARTS_W;
typedef struct tagPLAYER_WORK PLAYER_WORK;
typedef struct tagPL_MOVE_PRIM PL_MOVE_PRIM;
typedef struct tagPSP PSP;
typedef struct tagRCUT RCUT;
typedef struct tagROOM_ENEMY_TBL ROOM_ENEMY_TBL;
typedef struct tagROOM_POS ROOM_POS;
typedef struct tagROOM_WORK ROOM_WORK;
typedef struct tagROOT_AREA ROOT_AREA;
typedef struct tagSAVE_DATA SAVE_DATA;
typedef struct tagSCA_DATA SCA_DATA;
typedef struct tagSCA_HEAD SCA_HEAD;
typedef struct tagSCENARIO SCENARIO;
typedef struct tagSET_EM_JMP SET_EM_JMP;
typedef struct tagSCE_AOT SCE_AOT;
typedef struct tagSCE_AOT2 SCE_AOT2;
typedef struct tagSCE_TASK SCE_TASK;
typedef struct tagSELECT_MASK SELECT_MASK;
typedef struct tagSELECT_NAME SELECT_NAME;
typedef struct tagSELECT_NAME_DATA SELECT_NAME_DATA;
typedef struct tagSELECT_NAME_ELEM SELECT_NAME_ELEM;
typedef struct tagSELECT_PANEL SELECT_PANEL;
typedef struct tagSELECT_PANEL_DATA SELECT_PANEL_DATA;
typedef struct tagSELECT_PANEL_ELEM SELECT_PANEL_ELEM;
typedef struct tagSELECT_SHADE SELECT_SHADE;
typedef struct tagSELECT_SHADE_ELEM SELECT_SHADE_ELEM;
typedef struct tagSELECT_WORK SELECT_WORK;
typedef struct tagSEQ_CTR SEQ_CTR;
typedef struct tagSE_REQ SE_REQ;
typedef struct tagSHITAI_SAVE SHITAI_SAVE;
typedef struct tagSHITAI_WORK SHITAI_WORK;
typedef struct tagSND_VOL SND_VOL;
typedef struct tagSPL_FREE_WORK SPL_FREE_WORK;
typedef struct tagST_MAP_FLOOR ST_MAP_FLOOR;
typedef struct tagST_MAP_POS ST_MAP_POS;
typedef struct tagST_SPRT_DATA ST_SPRT_DATA;
typedef struct tagST_SPRT_TBL ST_SPRT_TBL;
typedef struct tagST_WORK ST_WORK;
typedef struct tagSVECTOR3 SVECTOR3;
typedef struct tagTASK TASK;
typedef struct tagTITLE_STATE TITLE_STATE;
typedef struct tagTMD_HEAD TMD_HEAD;
typedef struct tagTMD_OBJ TMD_OBJ;
typedef struct tagTRANS_WORK TRANS_WORK;
typedef struct tagTSPRT TSPRT;
typedef struct tagVCUT VCUT;
typedef struct tagXA_WORK XA_WORK;
typedef struct tag_CARD _CARD;
typedef struct EXEC EXEC;      // the SDK's structure (KERNEL.H), which has no typedef

#include <SYS/TYPES.H>
#include <LIBGTE.H>
#include <LIBGPU.H>

// base types. plain char is unsigned; SCHAR is signed
typedef char CHAR;
typedef signed char SCHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int INT;
typedef unsigned int UINT;
typedef long long LONGLONG;
typedef unsigned long long ULONGLONG;
typedef void (*CODE_PTR)();     // pointer to a function without a parameter list, as in jump tables
typedef long int LONG;
typedef unsigned long int ULONG;

typedef void VOID;

typedef UINT BOOL;

// a 16-bit value that can also be reached as its low and high bytes
typedef union WORK_LH
{
    USHORT l;           // full 16-bit value
    struct
    {
        UCHAR low;      // low byte
        UCHAR h;        // high byte
    } hi;               // low/high byte view of the same value
} WORK_LH;

// a draw mode packet followed by a sprite (the background priority sprites, PSP.C)
struct tagTSPRT
{
    DR_MODE mode;       // primitive draw-mode header
    SPRT sprt;          // sprite primitive
};

// memory card file header (the first 0x200 bytes of the save data block)
struct tag_CARD
{
    UCHAR magic[2];     // block header magic ("SC")
    UCHAR type;         // block type
    UCHAR blockEntry;   // number of card blocks the file takes
    UCHAR title[64];    // save title text
    UCHAR reserve[28];  // reserved
    UCHAR clut[32];     // icon clut data
    UCHAR icon[3][128]; // icon pixel data, up to 3 frames
};

#endif      // TYPES_H
