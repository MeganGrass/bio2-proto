/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SND.H
 */

#ifndef SND_H
#define SND_H

#include "DEF\TYPES.H"

// left and right volume, signed (LIBSND's SndVolume is unsigned)
struct tagSND_VOL
{
    SHORT left;     // left volume
    SHORT right;    // right volume
};

// BGM sequencer slot (0 = main, 1 and 2 = sub)
struct tagSEQ_CTR
{
    UCHAR Flg;      // 0 stopped, 1 playing, 2 and 4 after stop and pause commands
    UCHAR Ctrl;     // 0: Snd_bgm_play_ck resumes it; 0xFF disabled
    SCHAR Seq_no;   // SsSeqOpen number, -1 closed
    SCHAR Vab_id;   // set to -1 by Snd_sys_init_sub2
    SND_VOL Vol;    // sequence volume
};

// room BGM table entry
struct tagBGM_CTR
{
    UCHAR Main;     // 0xFF none; bits 0-5 Main_bgm index, bits 6-7 control
    UCHAR Sub;      // 0xFF none; bits 0-5 Sub_bgm index, bits 6 and 7 control
};

// one sound effect request; Entory[] holds one per sound effect channel (voices 16-23)
struct tagSE_REQ
{
    USHORT Be_flg;  // non-zero: pending
    SHORT SENo;     // sound effect number
    SHORT Vid;      // VAB id
    SHORT Pno;      // program
    SHORT Tno;      // tone
    SHORT Note;     // note passed to SsUtKeyOnV
    SHORT Fin;      // fine pitch
    SHORT Vol_l;    // left volume
    SHORT Vol_r;    // right volume
};

// entry of the effect (EDT) table of a bank
struct tagEDT_ENTRY
{
    UCHAR id_check;     // bit 7: bits 0-6 replace the VAB id
    UCHAR pan_prog;     // bits 0-6: program
    UCHAR tone_pri;     // high nibble tone, low nibble priority
    UCHAR monopoly;     // bits 0-4 voice, bits 5-7 number of further tones
};

// globals
extern UCHAR Snd_unused_data[];     // unused
extern UCHAR LRVT[];                // volume of the quieter side by angle
extern UCHAR PANVT[];               // volume taken off by distance
extern BGM_CTR Bgm_room_tbl[];      // BGM pair of every room
extern UCHAR nroom[];               // Bgm_room_tbl base index per stage
extern USHORT Door_edh[];           // file numbers of the door banks
extern USHORT Door_vbd[];           // file numbers of the door banks' sample data
extern USHORT Arms_edh[];           // file numbers of the arms banks
extern USHORT Arms_vbd[];           // file numbers of the arms banks' sample data
extern USHORT Core_edh[];           // file numbers of the core banks
extern USHORT Core_vbd[];           // file numbers of the core banks' sample data
extern USHORT Main_bgm[];           // file numbers of the main BGM banks
extern USHORT Sub_bgm[];            // file numbers of the sub BGM banks
extern SCHAR Vab_id[7];             // open VAB ids, -1 = closed
extern SND_VOL Cd_vol;              // CD volume
extern UCHAR Se_pri[8];             // priority per sound effect channel
extern SE_REQ Entory[8];            // one request per sound effect channel, voices 16-23
extern UCHAR* Seq_Data_Ptr;         // stored by the BGM loaders, not read
// VAB header of banks 0-4, indexed like Vab_id; [5] and [6] are never stored
extern ULONG* Vab_hdr[7];
extern SND_VOL Pan_vol;             // volumes of the sound effect being queued
extern SND_VOL Rev_vol;             // reverb master volume
extern BGM_CTR Bgm;                 // BGM pair that is loaded
extern UCHAR* Mbgm_vabh_adr;        // VAB header of the main BGM bank
extern UCHAR* Sbgm_vab_addr;        // VAB header of the sub BGM bank
extern SND_VOL RevD_vol;            // reverb depth
extern UCHAR Fade_rtn;              // BGM fade step, 0 = none
extern SND_VOL Main_vol;            // master volume
extern SEQ_CTR Seq_ctrl[3];         // the three sequence slots
extern UCHAR Fade_mode;             // not accessed
extern UCHAR Fade_time;             // frames left in the BGM fade
extern BGM_CTR* pBgm;               // Bgm_room_tbl entry of the current room
extern CHAR Seq_table[];            // libsnd sequence attribute table
extern ULONG MainVbSize;            // SPU bytes taken by the main BGM bank

// prototypes

/*
    initialises libsnd, the reverb and the reserved voices, then starts the sound system
 */
VOID Snd_sys_init(VOID);

/*
    stops and closes the three sequences and closes every open VAB
 */
VOID Snd_sys_init2(VOID);

/*
    resets the volumes, the fade state, the VAB ids and the priorities of sound
    effect channels 0 and 4
 */
VOID Snd_sys_init_sub(VOID);

/*
    sets the playing BGM pair to none and resets the three sequence slots
 */
VOID Snd_sys_init_sub2(VOID);

/*
    starts libsnd when ck is not 0, applies the master, reverb and CD volumes
    and turns the mixing of the CD input off
 */
VOID Snd_sys_start(UCHAR ck);

/*
    selects stereo (sorm not 0) or mono output for libsnd and the CD mixer
 */
VOID Snd_sys_stereo(UCHAR sorm);

/*
    loads a door sound bank (EDT, then VB) into VAB slot 0, reading the VB
    through RDTFile
 */
VOID Snd_sys_door_set(UCHAR door_type_no);

/*
    loads an arms sound bank into VAB slot 1, reading the VB through buf
 */
VOID Snd_sys_arms_set(UCHAR arms_type_no, UCHAR* buf);

/*
    opens the room's first sound bank (VAB slot 2) from the room file in memory
 */
VOID Snd_sys_room_set(VOID);

/*
    opens the room's enemy sound bank (VAB slot 3) from the room file in memory
 */
VOID Snd_sys_enem_set(VOID);

/*
    loads core sound bank core_type_no into VAB slot 4, reading the VB through free work
 */
VOID Snd_sys_core_set(UCHAR core_type_no);

/*
    looks up the BGM entry of the current room and reloads the tracks that changed
 */
VOID Snd_bgm_set(VOID);

/*
    keys off voices 16-23, and starts a fade when the room's main track differs from
    the one playing
 */
VOID Snd_bgm_ck(VOID);

/*
    resumes the sequences whose control byte is 0. Sequences 1 and 2 are tested
    only when the control byte of sequence 1 is not 0xFF
 */
VOID Snd_bgm_play_ck(VOID);

/*
    loads the main BGM bank (VAB slot 5) through free work and opens its
    sequence paused (Snd_bgm_play_ck resumes it), sleeping until the transfer is
    done. Returns 0, or -1 when the room has none
 */
INT Snd_bgm_main(VOID);

/*
    loads the sub BGM bank (VAB slot 6) through free work, after the main one in
    SPU memory, and opens its two sequences paused (Snd_bgm_play_ck resumes
    them), sleeping until the transfer is done. Returns 0, or -1 when the room
    has none
 */
INT Snd_bgm_sub(VOID);

/*
    starts a fade of the playing sequences over time frames
 */
VOID Snd_bgm_fade_ON(UCHAR time);

/*
    runs one frame of the BGM fade: ramps down voices 0-15, then stops the sequences
 */
VOID Snd_bgm_fade(VOID);

/*
    applies a BGM control code: bits 28-31 sequence slot, 24-27 command, 16-23
    program + 1, 8-15 volume + 1, 0-7 pan + 1

    the INT result is never set; SCE2 needs a result type
 */
INT Snd_bgm_ctr(ULONG code);

/*
    patches one room BGM table entry: bits 24-31 stage, 16-23 room, 0-15 the entry

    the INT result is never set
 */
INT Snd_bgm_tbl_set(ULONG code);

/*
    plays sound effect bits 16-23 of the effect table of bank bits 24-31, at pVec
    when bits 0-7 are not 0. A voice below 16 is keyed on at once, and the request
    is then stored at that index as well; the others are queued by priority

    SCE2 sees an INT result; the function itself returns nothing
 */
#ifdef SCE2_C
INT Snd_se_stad(ULONG bits, VECTOR* pVec);
#else
VOID Snd_se_stad(ULONG bits, VECTOR* pVec);
#endif

/*
    queues sound effect se_no (+12 when Be_flg bit 0x2000 is set) of the enemy bank
    at the position of G.pEm
 */
VOID Snd_se_enem(UCHAR se_no);

/*
    queues footstep no of G.pEm; lr is the part number of the foot, and any part
    but 4 uses the next channel. The low 7 bits of the floor value under the
    work are added to no. Bit 7 calls an effect at the foot; without it, when
    Water is not 0, the value is first lowered by 3 and another effect is
    called at the part before the foot. For Id 0x40 and up 8 is subtracted from
    no; for the others STAT_ON_OBJ replaces no with 9

    the parameter types are declared for SND only; the other callers pass whole
    words
 */
#ifdef SND_C
VOID Snd_se_walk(USHORT no, USHORT lr);
#else
VOID Snd_se_walk();
#endif

/*
    keys on the pending requests on voices 16-23, releases idle channels, then runs
    the BGM fade
 */
VOID Snd_se_call(VOID);

/*
    returns nonzero when a request of priority Sv_pri must be refused on channel Sv_ch
 */
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri);

/*
    sets Pan_vol for a source heard from the camera of the current cut: the pan from
    the angle, then the attenuation by distance
 */
VOID Snd_se_3D(VECTOR* pVec);

/*
    returns the direction angle (0..0xFFF) from B to T in the x/z plane
 */
SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);

#endif      // SND_H
