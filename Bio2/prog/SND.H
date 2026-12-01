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
    UCHAR Flg;      // 0 stopped, 1 playing, 2 after BGM_STOP, 4 after BGM_PAUSE
    UCHAR Ctrl;     // 0: Snd_bgm_play_ck resumes it; 0xFF: none loaded
    SCHAR Seq_no;   // SsSeqOpen number, -1 closed
    SCHAR Vab_id;   // set to -1 by Snd_sys_init_sub2; not read
    SND_VOL Vol;    // sequence volume; left is used for both sides, right is not read
};

// room BGM table entry
struct tagBGM_CTR
{
    UCHAR Main;     // 0xFF none; bits 0-5 Main_bgm index, bits 6-7 sequence 0's Ctrl
    UCHAR Sub;      // 0xFF none; bits 0-5 Sub_bgm index, bit 6 sequence 1's Ctrl, bit 7 sequence 2's
};

// one sound effect request, mostly SsUtKeyOnV's arguments. Snd_se_call keys Entory[i] on voice 16 + i
struct tagSE_REQ
{
    USHORT Be_flg;  // non-zero: pending
    SHORT SENo;     // sound effect number; not read
    SHORT Vid;      // VAB id
    SHORT Pno;      // program
    SHORT Tno;      // tone
    SHORT Not;      // note passed to SsUtKeyOnV
    SHORT Fin;      // fine pitch
    SHORT Vol;      // left volume
    SHORT Vor;      // right volume
};

// entry of the effect (EDT) table of a bank, indexed by sound effect number
struct tagEDT_ENTRY
{
    UCHAR id_check;     // bit 7: bits 0-6 replace the VAB id
    UCHAR pan_prog;     // bits 0-6: program
    UCHAR tone_pri;     // high nibble tone, low nibble priority (see Snd_se_pri_ck)
    UCHAR monopoly;     // bits 0-4 voice (16-23: a sound effect channel), bits 5-7 number of further tones
};

// globals
extern UCHAR Snd_unused_data[];     // unused
extern UCHAR LRVT[];                // volume of the quieter side by angle off the camera's front-back axis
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
// open VAB id of each bank, -1 = closed: [0] door, [1] arms, [2] room, [3] enemy, [4] core, [5] main
// BGM, [6] sub BGM
extern SCHAR Vab_id[7];
extern SND_VOL Cd_vol;              // CD volume
extern UCHAR Se_pri[8];             // priority (0-7) per sound effect channel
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
extern UCHAR Snd_unk_b[8];          // unknown; no code names it

// prototypes

/*
    resets the sound settings (Snd_sys_init_sub), initialises libsnd, the reverb
    and the reserved voices, then starts the sound system
 */
VOID Snd_sys_init(VOID);

/*
    shuts down what is loaded: stops and closes the three sequences, closes
    every open VAB and clears MainVbSize
 */
VOID Snd_sys_init2(VOID);

/*
    resets the volumes, the fade state, the VAB ids and the priorities of sound
    effect channels 0 and 4
 */
VOID Snd_sys_init_sub(VOID);

/*
    sets the loaded BGM pair to none, clears MainVbSize and resets the three
    sequence slots; it closes nothing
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
    loads a door sound bank (EDH, then VB) into VAB slot 0, reading the VB
    through RDTFile; a failed open or transfer is tried again. Nothing calls it
 */
VOID Snd_sys_door_set(UCHAR door_type_no);

/*
    loads the sound bank of an arms type into VAB slot 1, reading the VB
    through buf. Does not sleep; a failed open or transfer is tried again
 */
VOID Snd_sys_arms_set(UCHAR arms_type_no, UCHAR* buf);

/*
    opens the room's first sound bank (VAB slot 2) from the room file in memory,
    sleeping until the transfer is done. A VAB header starting with -1 leaves
    the slot as it is; one starting with 0 closes the old bank and opens none
 */
VOID Snd_sys_room_set(VOID);

/*
    opens the room's enemy sound bank (VAB slot 3), as Snd_sys_room_set does
 */
VOID Snd_sys_enem_set(VOID);

/*
    loads core sound bank core_type_no (0 or 1) into VAB slot 4, reading the VB
    through free work and sleeping until the transfer is done
 */
VOID Snd_sys_core_set(UCHAR core_type_no);

/*
    loads the current room's music: points pBgm at its entry and copies it to
    Bgm. A new main track waits for a running fade, then loads the main and sub
    banks; otherwise a new sub track reloads the sub bank. The Ctrl bytes are
    set for the sequences loaded. May sleep
 */
VOID Snd_bgm_set(VOID);

/*
    prepares the sound for a room being set up: keys off the sound effect voices
    (16-23), points pBgm at the room's entry and starts a 60 frame BGM fade when
    its main track differs from the loaded one
 */
VOID Snd_bgm_ck(VOID);

/*
    resumes the sequences whose control byte is 0. Sequences 1 and 2 are tested
    only when the control byte of sequence 1 is not 0xFF
 */
VOID Snd_bgm_play_ck(VOID);

/*
    loads the main BGM bank (VAB slot 5) through free work and opens its
    sequence paused (Snd_bgm_play_ck resumes it if its control byte is 0),
    sleeping until the transfer is done. Returns 0, or -1 when the room has none
 */
INT Snd_bgm_main(VOID);

/*
    loads the sub BGM bank (VAB slot 6) through free work, after the main one in
    SPU memory, and opens its two sequences paused (see Snd_bgm_play_ck),
    sleeping until the transfer is done. Returns 0, or -1 when the room has
    none
 */
INT Snd_bgm_sub(VOID);

/*
    starts a fade over time frames: a decrescendo on each playing sequence, and
    the steps of Snd_bgm_fade
 */
VOID Snd_bgm_fade_ON(UCHAR time);

/*
    runs one frame of the BGM fade: ramps down the volumes of voices 0-15; the
    last frame stops the sequences instead
 */
VOID Snd_bgm_fade(VOID);

/*
    applies a BGM control code: bits 28-31 sequence slot, 24-27 command (BGM_*),
    16-23 program + 1 (0: the whole bank), 8-15 volume + 1 and 0-7 pan + 1
    (0: unchanged). Volume and pan go into the VAB header of the main bank for
    slot 0, else of the sub bank. BGM_START plays the sequence once;
    BGM_FADEOUT fades all of them, over 60 frames

    declared INT, but returns no value
 */
INT Snd_bgm_ctr(ULONG code);

/*
    patches one room BGM table entry: bits 24-31 stage, 16-23 room, 0-15 the new
    entry (Main in bits 0-7, Sub in bits 8-15). Stage and room are not checked

    declared INT, but returns no value
 */
INT Snd_bgm_tbl_set(ULONG code);

/*
    plays a sound effect. bits: 24-31 bank (index of Vab_id), 16-23 sound effect
    number, 0-7 non-zero to position it at pVec as heard from the camera;
    otherwise both sides get the tone's volume. The effect table's entry gives
    the program, tone, voice and priority, may replace the VAB id, and may add
    further tones for the channels that follow. A voice below 16 is keyed on at
    once, and the request is then stored at that index of Entory as well; the
    others are queued by priority. Does nothing for a closed bank, a bank above
    5, a number above the bank's limit (32, enemy 24, none for bank 5) or a
    refused priority. Bank 5 takes the room's first effect table

    declared INT in SCE2, VOID elsewhere; returns no value
 */
#ifdef SCE2_C
INT Snd_se_stad(ULONG bits, VECTOR* pVec);
#else
VOID Snd_se_stad(ULONG bits, VECTOR* pVec);
#endif

/*
    queues sound effect se_no of the enemy bank at the position of G.pEm; when
    its Be_flg bit 0x2000 is set, 12 is added to the number (the second set of
    sounds). The entry's further tones go to the channels that follow, up to the
    last one. Does nothing for a number above 24, a closed bank or a refused
    priority
 */
VOID Snd_se_enem(UCHAR se_no);

/*
    queues footstep sound no of G.pEm from the room bank, at G.pEm's position,
    with its note raised by 0 or 2 at random. lr is the part number of the foot;
    any part but 4 uses the next channel. The low 7 bits of the floor value
    (Floor_check) at G.pEm are added to no. When the value's bit 7 is set, an
    effect is called at the foot; otherwise, when Water is not 0, the value is
    first lowered by 3 and another effect is called at the part before lr. Then,
    for Id 0x40 and up, 8 is subtracted from no; for the others STAT_ON_OBJ
    replaces no with 9. A refused priority queues no sound; any effect has been
    called by then

    the parameter types are declared for SND only; the other callers pass whole
    words
 */
#ifdef SND_C
VOID Snd_se_walk(USHORT no, USHORT lr);
#else
VOID Snd_se_walk();
#endif

/*
    runs the sound system's step of the main loop: keys on the pending requests
    on voices 16-23, clears the priority of each channel whose voice is off,
    then runs the BGM fade
 */
VOID Snd_se_call(VOID);

/*
    returns nonzero when a request of priority Sv_pri must be refused on channel
    Sv_ch: bits 0-2 of Sv_pri are below the channel's priority, or equal to it
    with Sv_pri above 7
 */
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri);

/*
    sets Pan_vol for a source heard from the camera of the current cut: the pan
    from the source's angle to the view direction (one side at 0x89, the other
    from LRVT; both at 0x89 straight ahead or behind), then the attenuation by
    distance (PANVT), and masks both to 7 bits
 */
VOID Snd_se_3D(VECTOR* pVec);

/*
    returns the direction angle (0..0xFFF, 4096 = one turn) from B to T in the
    x/z plane: 0 towards +x, 0x400 towards -z. Equal points give 0x400
 */
SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);

#endif      // SND_H
