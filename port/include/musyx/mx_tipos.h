/* RKO (18/11/26 20:13) — T8.9 (orq): GENERADO por tools/musyx/cabeceras.py desde libs/musyx (AxioDL/musyx, MIT; 2.0.3,
 * MUSY_TARGET_DOLPHIN). No editar a mano: regenerar. Tipos de MusyX tal como están en la RAM de consola: DISC_STRUCT
 * (big-endian), punteros DISC_PTR (u32 de consola, DP()/DP_SET()), punteros a función gmem_u32 (GFNCALL), u64 gu64m.
 * Comprobado campo a campo contra MWCC GC/1.3.2 con `cabeceras.py sonda` (check.sh). Solo para el C del port (rama #else). */
#ifndef SCON4_MUSYX_MX_TIPOS_H
#define SCON4_MUSYX_MX_TIPOS_H

#include "game/sdk.h"

#ifndef SCON4_GU64M
#define SCON4_GU64M
/* u64 de MusyX en la RAM de consola: big-endian y alineado a 4 como en MWCC (sonda) */
typedef u64 gu64m __attribute__((aligned(4)));
typedef s64 gs64m __attribute__((aligned(4)));
#endif

#ifndef bool8
typedef u8 bool8;
#endif

#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef SND_STUDIO_MAXNUM
#define SND_STUDIO_MAXNUM 8
#endif
#ifndef SND_STUDIO_DEFAULT
#define SND_STUDIO_DEFAULT 0
#endif
#ifndef SND_STUDIO_NONE
#define SND_STUDIO_NONE 0xFF
#endif
#ifndef SYNTH_MAX_VOICES
#define SYNTH_MAX_VOICES 64
#endif
#ifndef SND_PLAYPARA_DEFAULT
#define SND_PLAYPARA_DEFAULT 0x00000000
#endif
#ifndef SND_PLAYPARA_TRACKMUTE
#define SND_PLAYPARA_TRACKMUTE 0x00000001
#endif
#ifndef SND_PLAYPARA_SPEED
#define SND_PLAYPARA_SPEED 0x00000002
#endif
#ifndef SND_PLAYPARA_VOLUME
#define SND_PLAYPARA_VOLUME 0x00000004
#endif
#ifndef SND_PLAYPARA_SEQVOLDEF
#define SND_PLAYPARA_SEQVOLDEF 0x00000008
#endif
#ifndef SND_PLAYPARA_PAUSE
#define SND_PLAYPARA_PAUSE 0x00000010
#endif
#ifndef SND_CROSSFADE_STOP
#define SND_CROSSFADE_STOP 0
#endif
#ifndef SND_CROSSFADE_PAUSE
#define SND_CROSSFADE_PAUSE 1
#endif
#ifndef SND_CROSSFADE_CONTINUE
#define SND_CROSSFADE_CONTINUE 2
#endif
#ifndef SND_CROSSFADE_START
#define SND_CROSSFADE_START 0
#endif
#ifndef SND_CROSSFADE_SYNC
#define SND_CROSSFADE_SYNC 4
#endif
#ifndef SND_CROSSFADE_PAUSENEW
#define SND_CROSSFADE_PAUSENEW 8
#endif
#ifndef SND_CROSSFADE_TRACKMUTE
#define SND_CROSSFADE_TRACKMUTE 16
#endif
#ifndef SND_CROSSFADE_SPEED
#define SND_CROSSFADE_SPEED 32
#endif
#ifndef SND_CROSSFADE_MUTE
#define SND_CROSSFADE_MUTE 64
#endif
#ifndef SND_CROSSFADE_MUTENEW
#define SND_CROSSFADE_MUTENEW 128
#endif
#ifndef SND_CROSSFADE_DEFAULT
#define SND_CROSSFADE_DEFAULT 0
#endif
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xFFFFFFFF
#endif
#ifndef SND_USERMUSIC_VOLGROUPS
#define SND_USERMUSIC_VOLGROUPS 0xFA
#endif
#ifndef SND_USERFX_VOLGROUPS
#define SND_USERFX_VOLGROUPS 0xFB
#endif
#ifndef SND_USERALL_VOLGROUPS
#define SND_USERALL_VOLGROUPS 0xFC
#endif
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xFD
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xFE
#endif
#ifndef SND_ALL_VOLGROUPS
#define SND_ALL_VOLGROUPS 0xFF
#endif
#ifndef SND_MAX_USER_VOLGROUP
#define SND_MAX_USER_VOLGROUP 20
#endif
#ifndef SND_FLAGS_DEFAULT
#define SND_FLAGS_DEFAULT 0x00000000
#endif
#ifndef SND_FLAGS_DEFAULT_STUDIO_DPL2
#define SND_FLAGS_DEFAULT_STUDIO_DPL2 0x00000001
#endif
#ifndef SND_FLAGS_EMITTERGROUPSUSEMAXVOICES
#define SND_FLAGS_EMITTERGROUPSUSEMAXVOICES 0x00000002
#endif
#ifndef SND_FLAGS_PC_USE_TIMER
#define SND_FLAGS_PC_USE_TIMER 0x00000000
#endif
#ifndef SND_FLAGS_PC_USE_THREAD
#define SND_FLAGS_PC_USE_THREAD 0x00010000
#endif
#ifndef SND_FLAGS_PC_USE_PRIMARY
#define SND_FLAGS_PC_USE_PRIMARY 0x00020000
#endif
#ifndef SND_FLAGS_PC_LATENCY0
#define SND_FLAGS_PC_LATENCY0 0x00000000
#endif
#ifndef SND_FLAGS_PC_LATENCY1
#define SND_FLAGS_PC_LATENCY1 0x10000000
#endif
#ifndef SND_FLAGS_PC_LATENCY2
#define SND_FLAGS_PC_LATENCY2 0x20000000
#endif
#ifndef SND_FLAGS_PC_LATENCY3
#define SND_FLAGS_PC_LATENCY3 0x30000000
#endif
#ifndef SND_FLAGS_PC_LATENCY4
#define SND_FLAGS_PC_LATENCY4 0x40000000
#endif
#ifndef SND_FLAGS_PC_LATENCY5
#define SND_FLAGS_PC_LATENCY5 0x50000000
#endif
#ifndef SND_FLAGS_PC_LATENCY6
#define SND_FLAGS_PC_LATENCY6 0x60000000
#endif
#ifndef SND_FLAGS_PC_LATENCY7
#define SND_FLAGS_PC_LATENCY7 0x70000000
#endif
#ifndef SND_PAUSEVOL_NORMAL
#define SND_PAUSEVOL_NORMAL 127
#endif
#ifndef SND_MIDICTRL_MODULATION
#define SND_MIDICTRL_MODULATION 0x01
#endif
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#endif
#ifndef SND_MIDICTRL_PANNING
#define SND_MIDICTRL_PANNING 0x0A
#endif
#ifndef SND_MIDICTRL_PEDAL
#define SND_MIDICTRL_PEDAL 0x40
#endif
#ifndef SND_MIDICTRL_PORTAMENTO
#define SND_MIDICTRL_PORTAMENTO 0x41
#endif
#ifndef SND_MIDICTRL_REVERB
#define SND_MIDICTRL_REVERB 0x5B
#endif
#ifndef SND_MIDICTRL_CHORUS
#define SND_MIDICTRL_CHORUS 0x5D
#endif
#ifndef SND_MIDICTRL_PITCHBEND
#define SND_MIDICTRL_PITCHBEND 0x80
#endif
#ifndef SND_MIDICTRL_SPANNING
#define SND_MIDICTRL_SPANNING 0x83
#endif
#ifndef SND_MIDICTRL_DOPPLER
#define SND_MIDICTRL_DOPPLER 0x84
#endif
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SND_SEQVOL_PAUSE
#define SND_SEQVOL_PAUSE 2
#endif
#ifndef SND_SEQVOL_MUTE
#define SND_SEQVOL_MUTE 3
#endif
#ifndef SND_SEQVOL_MODEMASK
#define SND_SEQVOL_MODEMASK 0xF
#endif
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xFFFFFFFF
#endif
#ifndef SND_MAX_SEQINSTANCES
#define SND_MAX_SEQINSTANCES 8
#endif
#ifndef SND_SEQ_ERROR_ID
#define SND_SEQ_ERROR_ID 0xFFFFFFFF
#endif
#ifndef SND_SEQ_CROSSFADE_ID
#define SND_SEQ_CROSSFADE_ID 0x80000000
#endif
#ifndef SND_PAUSEVOL_NORMAL
#define SND_PAUSEVOL_NORMAL 127
#endif
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SND_SEQVOL_PAUSE
#define SND_SEQVOL_PAUSE 2
#endif
#ifndef SND_SEQVOL_MUTE
#define SND_SEQVOL_MUTE 3
#endif
#ifndef SND_FX_DEFVOL
#define SND_FX_DEFVOL 0xFF
#endif
#ifndef SND_FX_DEFPAN
#define SND_FX_DEFPAN 0xFF
#endif
#ifndef SND_MIDICTRL_MODULATION
#define SND_MIDICTRL_MODULATION 0x01
#endif
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#endif
#ifndef SND_MIDICTRL_PANNING
#define SND_MIDICTRL_PANNING 0x0A
#endif
#ifndef SND_MIDICTRL_PEDAL
#define SND_MIDICTRL_PEDAL 0x40
#endif
#ifndef SND_MIDICTRL_PORTAMENTO
#define SND_MIDICTRL_PORTAMENTO 0x41
#endif
#ifndef SND_MIDICTRL_REVERB
#define SND_MIDICTRL_REVERB 0x5B
#endif
#ifndef SND_MIDICTRL_CHORUS
#define SND_MIDICTRL_CHORUS 0x5D
#endif
#ifndef SND_MIDICTRL_PITCHBEND
#define SND_MIDICTRL_PITCHBEND 0x80
#endif
#ifndef SND_MIDICTRL_SPANNING
#define SND_MIDICTRL_SPANNING 0x83
#endif
#ifndef SND_MIDICTRL_DOPPLER
#define SND_MIDICTRL_DOPPLER 0x84
#endif
#ifndef SND_STREAM_DEFAULT
#define SND_STREAM_DEFAULT 0x00000000
#endif
#ifndef SND_STREAM_ADPCM
#define SND_STREAM_ADPCM 0x00000001
#endif
#ifndef SND_STREAM_INACTIVE
#define SND_STREAM_INACTIVE 0x00010000
#endif
#ifndef SND_STREAM_MANUALARAMUPD
#define SND_STREAM_MANUALARAMUPD 0x00020000
#endif
#ifndef SND_STREAM_ADPCM_BLKBYTES
#define SND_STREAM_ADPCM_BLKBYTES 8
#endif
#ifndef SND_STREAM_ADPCM_BLKSIZE
#define SND_STREAM_ADPCM_BLKSIZE 14
#endif
#ifndef SND_VIRTUALSAMPLE_DEFAULT
#define SND_VIRTUALSAMPLE_DEFAULT 0x00000000
#endif
#ifndef SND_VIRTUALSAMPLE_REASON_INIT
#define SND_VIRTUALSAMPLE_REASON_INIT 0
#endif
#ifndef SND_VIRTUALSAMPLE_REASON_UPDATE
#define SND_VIRTUALSAMPLE_REASON_UPDATE 1
#endif
#ifndef SND_VIRTUALSAMPLE_REASON_STOP
#define SND_VIRTUALSAMPLE_REASON_STOP 2
#endif
#ifndef SND_VIRTUALSAMPLE_REASON_ARAMDMADONE
#define SND_VIRTUALSAMPLE_REASON_ARAMDMADONE 3
#endif
#ifndef SND_AUX_BLOCKSIZE
#define SND_AUX_BLOCKSIZE 160
#endif
#ifndef SND_AUX_REASON_BUFFERUPDATE
#define SND_AUX_REASON_BUFFERUPDATE 0
#endif
#ifndef SND_AUX_REASON_PARAMETERUPDATE
#define SND_AUX_REASON_PARAMETERUPDATE 1
#endif
#ifndef SND_MIDI_NONE
#define SND_MIDI_NONE 0xFF
#endif
#ifndef SND_AUX_NUMPARAMETERS
#define SND_AUX_NUMPARAMETERS 4
#endif
#ifndef SND_AUXA_PARAMETERS
#define SND_AUXA_PARAMETERS 0
#endif
#ifndef SND_AUXB_PARAMETERS
#define SND_AUXB_PARAMETERS 1
#endif
#ifndef SND_DOOR_A2B
#define SND_DOOR_A2B 0x00000000
#endif
#ifndef SND_DOOR_B2A
#define SND_DOOR_B2A 0x00000001
#endif
#ifndef SND_DOOR_DEFAULT
#define SND_DOOR_DEFAULT SND_DOOR_A2B
#endif
#ifndef SND_LISTENER_DEFAULT
#define SND_LISTENER_DEFAULT 0x00000000
#endif
#ifndef SND_LISTENER_DOPPLERFX
#define SND_LISTENER_DOPPLERFX 0x00000001
#endif
#ifndef SND_EMITTER_DEFAULTKEY
#define SND_EMITTER_DEFAULTKEY 0xFF
#endif
#ifndef SND_EMITTER_DEFAULTVOL
#define SND_EMITTER_DEFAULTVOL 0xFF
#endif
#ifndef SND_EMITTER_DEFAULT
#define SND_EMITTER_DEFAULT 0x00000000
#endif
#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x00000001
#endif
#ifndef SND_EMITTER_CONTINUOUS
#define SND_EMITTER_CONTINUOUS 0x00000001
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x00000002
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x00000004
#endif
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x00000008
#endif
#ifndef SND_EMITTER_ITD
#define SND_EMITTER_ITD 0x00000010
#endif
#ifndef SND_EMITTER_HARDSTART
#define SND_EMITTER_HARDSTART 0x00000020
#endif
#ifndef SND_EMITTER_NOSILENTSTART
#define SND_EMITTER_NOSILENTSTART 0x00000040
#endif
#ifndef ADSR_MODE_LINEAR
#define ADSR_MODE_LINEAR 0
#endif
#ifndef ADSR_MODE_DLS
#define ADSR_MODE_DLS 1
#endif
#ifndef ADSR_STATE_START
#define ADSR_STATE_START 0
#endif
#ifndef ADSR_STATE_ATTACK
#define ADSR_STATE_ATTACK 1
#endif
#ifndef ADSR_STATE_DECAY
#define ADSR_STATE_DECAY 2
#endif
#ifndef ADSR_STATE_SUSTAIN
#define ADSR_STATE_SUSTAIN 3
#endif
#ifndef ADSR_STATE_RELEASE
#define ADSR_STATE_RELEASE 4
#endif
#ifndef SYNTH_FLAG_MONO
#define SYNTH_FLAG_MONO 1
#endif
#ifndef SYNTH_FLAG_SURROUND
#define SYNTH_FLAG_SURROUND 2
#endif
#ifndef HW_MAX_STREAM_BUFFERS
#define HW_MAX_STREAM_BUFFERS 64
#endif
#ifndef HW_STREAM_BUFFER_INVALID
#define HW_STREAM_BUFFER_INVALID 0xFF
#endif
#ifndef HW_MESSAGE_SAMPLE_END
#define HW_MESSAGE_SAMPLE_END 0
#endif
#ifndef HW_MESSAGE_VOICE_KILL
#define HW_MESSAGE_VOICE_KILL 1
#endif
#ifndef HW_MESSAGE_VIRTUAL_SAMPLE_START
#define HW_MESSAGE_VIRTUAL_SAMPLE_START 2
#endif
#ifndef HW_MESSAGE_VIRTUAL_SAMPLE_END
#define HW_MESSAGE_VIRTUAL_SAMPLE_END 3
#endif
#ifndef SAMPLE_TYPE_ADPCM
#define SAMPLE_TYPE_ADPCM 0
#endif
#ifndef SAMPLE_TYPE_ADPCM_PLUS
#define SAMPLE_TYPE_ADPCM_PLUS 1
#endif
#ifndef SAMPLE_TYPE_PCM16
#define SAMPLE_TYPE_PCM16 2
#endif
#ifndef SAMPLE_TYPE_PCM8
#define SAMPLE_TYPE_PCM8 3
#endif
#ifndef SAMPLE_TYPE_ADPCM_STREAM
#define SAMPLE_TYPE_ADPCM_STREAM 4
#endif
#ifndef SAMPLE_TYPE_ADPCM_VIRTUAL
#define SAMPLE_TYPE_ADPCM_VIRTUAL 5
#endif
#ifndef SAMPLE_TYPE_PCM16_VIRTUAL
#define SAMPLE_TYPE_PCM16_VIRTUAL 6
#endif
#ifndef DSP_PB_STATE_STOPPED
#define DSP_PB_STATE_STOPPED 0
#endif
#ifndef DSP_PB_STATE_PLAYING
#define DSP_PB_STATE_PLAYING 1
#endif
#ifndef VS_MAX_BUFFERS
#define VS_MAX_BUFFERS 64
#endif
#ifndef VS_BUFFER_NONE
#define VS_BUFFER_NONE 0xFF
#endif
#ifndef VS_VOICE_NONE
#define VS_VOICE_NONE 0xFF
#endif
#ifndef VS_STATE_FREE
#define VS_STATE_FREE 0
#endif
#ifndef VS_STATE_STREAMING
#define VS_STATE_STREAMING 1
#endif
#ifndef VS_STATE_DRAINING
#define VS_STATE_DRAINING 2
#endif
#ifndef VS_STATE_DRAINING_ABORT
#define VS_STATE_DRAINING_ABORT 3
#endif
#ifndef DSP_VOICE_STATE_INACTIVE
#define DSP_VOICE_STATE_INACTIVE 0
#endif
#ifndef DSP_VOICE_STATE_STARTING
#define DSP_VOICE_STATE_STARTING 1
#endif
#ifndef DSP_VOICE_STATE_PLAYING
#define DSP_VOICE_STATE_PLAYING 2
#endif
#ifndef DSP_STUDIO_STATE_INACTIVE
#define DSP_STUDIO_STATE_INACTIVE 0
#endif
#ifndef DSP_STUDIO_STATE_ACTIVE
#define DSP_STUDIO_STATE_ACTIVE 1
#endif
#ifndef SAL_SRC_POLYPHASE
#define SAL_SRC_POLYPHASE 0
#endif
#ifndef SAL_SRC_LINEAR
#define SAL_SRC_LINEAR 1
#endif
#ifndef SAL_SRC_NONE
#define SAL_SRC_NONE 2
#endif
#ifndef SAL_MAX_STUDIONUM
#define SAL_MAX_STUDIONUM 8
#endif
#ifndef SEQ_STATE_FREE
#define SEQ_STATE_FREE 0
#endif
#ifndef SEQ_STATE_PLAYING
#define SEQ_STATE_PLAYING 1
#endif
#ifndef SEQ_STATE_PAUSED
#define SEQ_STATE_PAUSED 2
#endif
#ifndef STREAM_MAX_SLOTS
#define STREAM_MAX_SLOTS 64
#endif
#ifndef STREAM_UPDATE_DELAY
#define STREAM_UPDATE_DELAY 3
#endif
#ifndef STREAM_STATE_FREE
#define STREAM_STATE_FREE 0
#endif
#ifndef STREAM_STATE_STARTING
#define STREAM_STATE_STARTING 1
#endif
#ifndef STREAM_STATE_PLAYING
#define STREAM_STATE_PLAYING 2
#endif
#ifndef STREAM_STATE_INACTIVE
#define STREAM_STATE_INACTIVE 3
#endif
#ifndef STREAM_TYPE_PCM16
#define STREAM_TYPE_PCM16 0
#endif
#ifndef STREAM_TYPE_ADPCM
#define STREAM_TYPE_ADPCM 1
#endif

typedef u32 SND_SEQID;

typedef u32 SND_VOICEID;

typedef u32 SND_STREAMID;

typedef u16 SND_GROUPID;

typedef u16 SND_SONGID;

typedef u16 SND_FXID;

typedef enum {
  SND_OUTPUTMODE_MONO = 0,
  SND_OUTPUTMODE_STEREO,
  SND_OUTPUTMODE_SURROUND,
  SND_OUTPUTMODE_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */
} SND_OUTPUTMODE;

typedef struct DISC_STRUCT SND_PLAYBACKINFO {
    u32 frq;
    u8 stereo;
    u8 bits;
    s8 deviceName[256];
    s8 versionText[256];
} SND_PLAYBACKINFO;

typedef struct DISC_STRUCT SND_SEQVOLDEF {
    u8 track;
    u8 volGroup;
} SND_SEQVOLDEF;

typedef struct DISC_STRUCT SND_PLAYPARA {
    u32 flags;
    u32 trackMute[2];
    u16 speed;
    struct DISC_STRUCT {
        u16 time;
        u8 target;
    } volume;
    u8 numSeqVolDef;
    DISC_PTR(SND_SEQVOLDEF) seqVolDef;
    u8 numFaded;
    DISC_PTR(u8) faded;
} SND_PLAYPARA;

typedef struct DISC_STRUCT SND_CROSSFADE {
    SND_SEQID seqId1;
    u16 time1;
    SND_SEQID seqId2;
    u16 time2;
    DISC_PTR(void) arr2;
    SND_GROUPID gid2;
    SND_SONGID sid2;
    u8 vol2;
    u8 studio2;
    u32 trackMute2[2];
    u16 speed2;
    u8 flags;
} SND_CROSSFADE;

typedef struct DISC_STRUCT SND_HOOKS {
    gmem_u32 malloc; /* función de consola: void* (*malloc)(size_t addr) */
    gmem_u32 free; /* función de consola: void (*free)(void* addr) */
} SND_HOOKS;

typedef struct DISC_STRUCT SND_HOOKS_EX {
    gmem_u32 malloc; /* función de consola: void* (*malloc)(size_t) */
    gmem_u32 mallocPhysical; /* función de consola: void* (*mallocPhysical)(size_t) */
    gmem_u32 free; /* función de consola: void (*free)(void*) */
} SND_HOOKS_EX;

typedef struct DISC_STRUCT SND_PARAMETER {
    u16 ctrl;
    union DISC_STRUCT _paraData {
        u8 value7;
        u16 value14;
    } paraData;
} SND_PARAMETER;

typedef struct DISC_STRUCT SND_PARAMETER_INFO {
    u8 numPara;
    DISC_PTR(SND_PARAMETER) paraArray;
} SND_PARAMETER_INFO;

typedef enum {
  SND_FILTER_NONE = 0,
  SND_FILTER_LOWPASS = 1,
  SND_FILTER_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */
} SND_FILTER;

typedef struct DISC_STRUCT SND_ADPCMSTREAM_INFO {
    s16 coefTab[8][2];
} SND_ADPCMSTREAM_INFO;

typedef u16 SND_VSID;

typedef u16 SND_INSTID;

typedef struct DISC_STRUCT SND_VIRTUALSAMPLE_INFO {
    SND_VSID smpID;
    SND_INSTID instID;
    u32 vid;
    u32 seqID;
    union DISC_STRUCT vsData {
        struct DISC_STRUCT vsUpdate {
            u32 off1;
            u32 len1;
            u32 off2;
            u32 len2;
        } update;
        struct DISC_STRUCT vsStart {
            DISC_PTR(void) extraData;
        } start;
    } data;
} SND_VIRTUALSAMPLE_INFO;

typedef struct DISC_STRUCT SND_AUX_INFO {
    union DISC_STRUCT SND_AUX_DATA {
        struct DISC_STRUCT SND_AUX_BUFFERUPDATE {
            DISC_PTR(s32) left;
            DISC_PTR(s32) right;
            DISC_PTR(s32) surround;
        } bufferUpdate;
        struct DISC_STRUCT SND_AUX_PARAMETERUPDATE {
            u16 para[4];
        } parameterUpdate;
    } data;
} SND_AUX_INFO;

typedef enum {
  SND_STUDIO_TYPE_STD = 0,
  SND_STUDIO_TYPE_DPL2,
  SND_STUDIO_TYPE_RESERVED1,
  SND_STUDIO_TYPE_RESERVED2,
  SND_STUDIO_TYPE_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */
} SND_STUDIO_TYPE;

typedef struct DISC_STRUCT _SND_REVSTD_DELAYLINE {
    s32 inPoint;
    s32 outPoint;
    s32 length;
    DISC_PTR(f32) inputs;
    f32 lastOutput;
} _SND_REVSTD_DELAYLINE;

typedef struct DISC_STRUCT _SND_REVSTD_WORK {
    _SND_REVSTD_DELAYLINE AP[6];
    _SND_REVSTD_DELAYLINE C[6];
    f32 allPassCoeff;
    f32 combCoef[6];
    f32 lpLastout[3];
    f32 level;
    f32 damping;
    s32 preDelayTime;
    DISC_PTR(f32) preDelayLine[3];
    DISC_PTR(f32) preDelayPtr[3];
} _SND_REVSTD_WORK;

typedef struct DISC_STRUCT SND_AUX_REVERBSTD {
    _SND_REVSTD_WORK rv;
    bool8 tempDisableFX;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
} SND_AUX_REVERBSTD;

typedef gmem_u32 SND_AUX_CALLBACK; /* función de consola: typedef void (*SND_AUX_CALLBACK)(u8 reason, SND_AUX_INFO* info, void* user); */

typedef struct DISC_STRUCT _SND_REVHI_DELAYLINE {
    s32 inPoint;
    s32 outPoint;
    s32 length;
    DISC_PTR(f32) inputs;
    f32 lastOutput;
} _SND_REVHI_DELAYLINE;

typedef struct DISC_STRUCT _SND_REVHI_WORK {
    _SND_REVHI_DELAYLINE AP[9];
    _SND_REVHI_DELAYLINE C[9];
    f32 allPassCoeff;
    f32 combCoef[9];
    f32 lpLastout[3];
    f32 level;
    f32 damping;
    s32 preDelayTime;
    f32 crosstalk;
    DISC_PTR(f32) preDelayLine[3];
    DISC_PTR(f32) preDelayPtr[3];
} _SND_REVHI_WORK;

typedef struct DISC_STRUCT SND_AUX_REVERBHI {
    _SND_REVHI_WORK rv;
    bool8 tempDisableFX;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} SND_AUX_REVERBHI;

typedef struct DISC_STRUCT SND_AUX_DELAY {
    u32 currentSize[3];
    u32 currentPos[3];
    u32 currentFeedback[3];
    u32 currentOutput[3];
    DISC_PTR(s32) left;
    DISC_PTR(s32) right;
    DISC_PTR(s32) sur;
    u32 delay[3];
    u32 feedback[3];
    u32 output[3];
} SND_AUX_DELAY;

typedef struct DISC_STRUCT _SND_CHORUS_SRCINFO {
    DISC_PTR(s32) dest;
    DISC_PTR(s32) smpBase;
    DISC_PTR(s32) old;
    u32 posLo;
    u32 posHi;
    u32 pitchLo;
    u32 pitchHi;
    u32 trigger;
    u32 target;
} _SND_CHORUS_SRCINFO;

typedef struct DISC_STRUCT _SND_CHORUS_WORK {
    DISC_PTR(s32) lastLeft[3];
    DISC_PTR(s32) lastRight[3];
    DISC_PTR(s32) lastSur[3];
    u8 currentLast;
    s32 oldLeft[4];
    s32 oldRight[4];
    s32 oldSur[4];
    u32 currentPosLo;
    u32 currentPosHi;
    s32 pitchOffset;
    u32 pitchOffsetPeriodCount;
    u32 pitchOffsetPeriod;
    _SND_CHORUS_SRCINFO src;
} _SND_CHORUS_WORK;

typedef struct DISC_STRUCT SND_AUX_CHORUS {
    _SND_CHORUS_WORK work;
    u32 baseDelay;
    u32 variation;
    u32 period;
} SND_AUX_CHORUS;

typedef struct DISC_STRUCT SND_STUDIO_INPUT {
    u8 vol;
    u8 volA;
    u8 volB;
    u8 srcStudio;
} SND_STUDIO_INPUT;

typedef struct DISC_STRUCT SND_FVECTOR {
    f32 x;
    f32 y;
    f32 z;
} SND_FVECTOR;

typedef struct DISC_STRUCT SND_FMATRIX {
    f32 m[3][3];
    f32 t[3];
} SND_FMATRIX;

typedef struct DISC_STRUCT SND_ROOM {
    DISC_PTR(struct SND_ROOM) next;
    DISC_PTR(struct SND_ROOM) prev;
    u32 flags;
    SND_FVECTOR pos;
    f32 distance;
    u8 studio;
    gmem_u32 activateReverb; /* función de consola: void (*activateReverb)(u8 studio, void* para) */
    gmem_u32 deActivateReverb; /* función de consola: void (*deActivateReverb)(u8 studio) */
    DISC_PTR(void) user;
    u32 curMVol;
} SND_ROOM;

typedef struct DISC_STRUCT SND_DOOR {
    DISC_PTR(struct SND_DOOR) next;
    DISC_PTR(struct SND_DOOR) prev;
    SND_FVECTOR pos;
    f32 open;
    f32 dampen;
    u8 fxVol;
    u8 destStudio;
    DISC_PTR(SND_ROOM) a;
    DISC_PTR(SND_ROOM) b;
    u32 flags;
    s16 filterCoef[4];
    SND_STUDIO_INPUT input;
} SND_DOOR;

typedef struct DISC_STRUCT SND_LISTENER {
    DISC_PTR(struct SND_LISTENER) next;
    DISC_PTR(struct SND_LISTENER) prev;
    u32 flags;
    SND_FVECTOR pos;
    f32 volPosOff;
    SND_FVECTOR dir;
    SND_FVECTOR heading;
    SND_FVECTOR right;
    SND_FVECTOR up;
    SND_FMATRIX mat;
    f32 surroundDisFront;
    f32 surroundDisBack;
    f32 soundSpeed;
    f32 vol;
    float oneMeter;
} SND_LISTENER;

typedef struct DISC_STRUCT SND_EMITTER {
    DISC_PTR(struct SND_EMITTER) next;
    DISC_PTR(struct SND_EMITTER) prev;
    DISC_PTR(SND_PARAMETER_INFO) paraInfo;
    u32 flags;
    SND_FVECTOR pos;
    SND_FVECTOR dir;
    f32 maxDis;
    f32 maxVol;
    f32 minVol;
    f32 volPush;
    SND_VOICEID vid;
    u32 group;
    SND_FXID fxid;
    u8 studio;
    u8 maxVoices;
    u16 VolLevelCnt;
    f32 fade;
    u32 userData;
} SND_EMITTER;

typedef gmem_u32 SND_S3D_OCCLUSION_CALLBACK; /* función de consola: typedef void* (*SND_S3D_OCCLUSION_CALLBACK)(SND_EMITTER* emitter, const SND_FVECTOR* listenerPos, const SND_FVECTOR* listenerHeading, const SND_FVECTOR* listenerUp, const SND_FVECTOR* emitterPos, const SND_FVECTOR* emitterHeading, f32* volOcclusionFactor, f32* frqOcclusionFactor); */

typedef struct DISC_STRUCT SND_LISTENER_EXPARAMETER {
    float oneMeter;
} SND_LISTENER_EXPARAMETER;

typedef struct DISC_STRUCT SND_3DINFO {
    u8 vol;
    u8 pan;
    u8 span;
    u16 doppler;
    u16 lpfFactor;
} SND_3DINFO;

typedef struct DISC_STRUCT ADSR_INFO {
    union DISC_STRUCT ai_data {
        struct DISC_STRUCT {
            s32 atime;
            s32 dtime;
            u16 slevel;
            u16 rtime;
            s32 ascale;
            s32 dscale;
        } dls;
        struct DISC_STRUCT {
            u16 atime;
            u16 dtime;
            u16 slevel;
            u16 rtime;
        } linear;
    } data;
} ADSR_INFO;

typedef struct DISC_STRUCT ADSR_VARS {
    u8 mode;
    u8 state;
    u32 cnt;
    s32 currentVolume;
    s32 currentIndex;
    s32 currentDelta;
    union DISC_STRUCT data {
        struct DISC_STRUCT _dls {
            u32 aTime;
            u32 dTime;
            u16 sLevel;
            u32 rTime;
            u16 cutOff;
            u8 aMode;
        } dls;
        struct DISC_STRUCT _linear {
            u32 aTime;
            u32 dTime;
            u16 sLevel;
            u32 rTime;
        } linear;
    } data;
} ADSR_VARS;

typedef enum {
  MAC_STATE_RUNNABLE = 0,
  MAC_STATE_YIELDED,
  MAC_STATE_STOPPED,
  MAC_STATE_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */
} MAC_STATE;

typedef struct DISC_STRUCT MSTEP {
    u32 para[2];
} MSTEP;

typedef struct DISC_STRUCT CALLSTACK {
    DISC_PTR(MSTEP) addr;
    DISC_PTR(MSTEP) curAddr;
} CALLSTACK;

typedef struct DISC_STRUCT SYNTH_VOICELIST {
    u8 prev;
    u8 next;
    u16 user;
} SYNTH_VOICELIST;

typedef struct DISC_STRUCT SYNTH_ROOTLIST {
    u16 next;
    u16 prev;
} SYNTH_ROOTLIST;

typedef struct DISC_STRUCT synthInfo {
    u32 mixFrq;
    u32 numSamples;
    SND_PLAYBACKINFO pbInfo;
    u8 voiceNum;
    u8 maxMusic;
    u8 maxSFX;
    u8 studioNum;
} SynthInfo;

typedef struct DISC_STRUCT VID_LIST {
    DISC_PTR(struct VID_LIST) next;
    DISC_PTR(struct VID_LIST) prev;
    u32 vid;
    u32 root;
} VID_LIST;

typedef struct DISC_STRUCT SYNTH_QUEUE {
    DISC_PTR(struct SYNTH_QUEUE) next;
    DISC_PTR(struct SYNTH_QUEUE) prev;
    u8 voice;
    u8 jobTabIndex;
} SYNTH_QUEUE;

typedef enum {
  SYNTH_JOBTYPE_LOW = 0,
  SYNTH_JOBTYPE_ZERO = 1,
  SYNTH_JOBTYPE_EVENT = 2,
  SYNTH_JOBTYPE_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */
} SYNTH_JOBTYPE;

typedef struct DISC_STRUCT {
    DISC_PTR(SYNTH_QUEUE) lowPrecision;
    DISC_PTR(SYNTH_QUEUE) event;
    DISC_PTR(SYNTH_QUEUE) zeroOffset;
} SYNTH_JOBTAB;

typedef struct DISC_STRUCT SYNTH_LFO {
    u32 time;
    u32 period;
    s16 value;
    s16 lastValue;
} SYNTH_LFO;

typedef struct DISC_STRUCT SYNTHMasterFader {
    f32 volume;
    f32 target;
    f32 start;
    f32 time;
    f32 deltaTime;
    f32 pauseVol;
    f32 pauseTarget;
    f32 pauseStart;
    f32 pauseTime;
    f32 pauseDeltaTime;
    u32 seqId;
    u8 seqMode;
    u8 type;
} SYNTHMasterFader;

typedef struct DISC_STRUCT CTRL_SOURCE {
    u8 midiCtrl;
    u8 combine;
    s32 scale;
} CTRL_SOURCE;

typedef struct DISC_STRUCT CTRL_DEST {
    CTRL_SOURCE source[4];
    u16 oldValue;
    u8 numSource;
} CTRL_DEST;

#pragma pack(push, 4)

typedef struct DISC_STRUCT SYNTH_VOICE {
    SYNTH_QUEUE lowPrecisionJob;
    SYNTH_QUEUE zeroOffsetJob;
    SYNTH_QUEUE eventJob;
    gu64m lastLowCallTime;
    gu64m lastZeroCallTime;
    DISC_PTR(MSTEP) addr;
    DISC_PTR(MSTEP) curAddr;
    DISC_PTR(struct SYNTH_VOICE) nextMacActive;
    DISC_PTR(struct SYNTH_VOICE) prevMacActive;
    DISC_PTR(struct SYNTH_VOICE) nextTimeQueueMacro;
    DISC_PTR(struct SYNTH_VOICE) prevTimeQueueMacro;
    MAC_STATE macState;
    DISC_PTR(MSTEP) trapEventAddr[3];
    DISC_PTR(MSTEP) trapEventCurAddr[3];
    u8 trapEventAny;
    CALLSTACK callStack[4];
    u8 callStackEntryNum;
    u8 callStackIndex;
    gu64m macStartTime;
    gu64m wait;
    gu64m waitTime;
    u8 timeUsedByInput;
    u16 loop;
    s32 local_vars[16];
    u32 child;
    u32 parent;
    u32 id;
    DISC_PTR(VID_LIST) vidList;
    DISC_PTR(VID_LIST) vidMasterList;
    u32 allocId;
    u16 macroId;
    u8 keyGroup;
    u32 lastVID;
    u8 prio;
    u16 ageSpeed;
    u32 age;
    gu64m cFlags;
    u8 block;
    u8 fxFlag;
    u8 vGroup;
    u8 studio;
    u8 track;
    u8 midi;
    u8 midiSet;
    u8 section;
    u32 sInfo;
    u32 playFrq;
    u16 sampleId;
    u16 curNote;
    s8 curDetune;
    u8 orgNote;
    u8 lastNote;
    u8 portType;
    u16 portLastCtrlState;
    u32 portDuration;
    u32 portCurPitch;
    u32 portTime;
    u8 vibKeyRange;
    u8 vibCentRange;
    u32 vibPeriod;
    u32 vibCurTime;
    s32 vibCurOffset;
    s16 vibModAddScale;
    u32 volume;
    u32 orgVolume;
    float lastVolFaderScale;
    u32 lastPan;
    u32 lastSPan;
    float treCurScale;
    u16 treScale;
    u16 treModAddScale;
    u32 panning[2];
    s32 panDelta[2];
    u32 panTarget[2];
    u32 panTime[2];
    u8 revVolScale;
    u8 revVolOffset;
    u8 volTable;
    u8 itdMode;
    s32 envDelta;
    u32 envTarget;
    u32 envCurrent;
    u32 sweepOff[2];
    s32 sweepAdd[2];
    s32 sweepCnt[2];
    u8 sweepNum[2];
    SYNTH_LFO lfo[2];
    u8 lfoUsedByInput[2];
    u8 pbLowerKeyRange;
    u8 pbUpperKeyRange;
    u16 pbLast;
    u32 lpfLowerFrqBoundary;
    u32 lpfUpperFrqBoundary;
    ADSR_VARS pitchADSR;
    s16 pitchADSRRange;
    u16 curPitch;
    struct DISC_STRUCT setup {
        u8 vol;
        u8 pan;
        u8 midi;
        u8 midiSet;
        u8 section;
        u8 track;
        u8 vGroup;
        u8 studio;
        u8 itdMode;
    } setup;
    u32 midiDirtyFlags;
    CTRL_DEST inpVolume;
    CTRL_DEST inpPanning;
    CTRL_DEST inpSurroundPanning;
    CTRL_DEST inpPitchBend;
    CTRL_DEST inpDoppler;
    CTRL_DEST inpModulation;
    CTRL_DEST inpPedal;
    CTRL_DEST inpPortamento;
    CTRL_DEST inpPreAuxA;
    CTRL_DEST inpReverb;
    CTRL_DEST inpPreAuxB;
    CTRL_DEST inpPostAuxB;
    CTRL_DEST inpTremolo;
    CTRL_DEST inpFilterSwitch;
    CTRL_DEST inpFilterParameter;
    u8 mesgNum;
    u8 mesgRead;
    u8 mesgWrite;
    s32 mesgQueue[4];
    u16 curOutputVolume;
} SYNTH_VOICE;

typedef struct DISC_STRUCT synthITDInfo {
    u8 music;
    u8 sfx;
} synthITDInfo;

#pragma pack(pop)

typedef gmem_u32 SYNTH_MESSAGE_CALLBACK; /* función de consola: typedef void (*SYNTH_MESSAGE_CALLBACK)(u32, s32); */

typedef struct DISC_STRUCT DSPADPCMblock {
    signed short Y0;
    signed short Y1;
    unsigned char PS;
    unsigned char reserved;
} DSPADPCMblock;

typedef struct DISC_STRUCT DSPADPCMplusInfo {
    unsigned short numCoef;
    unsigned char initialPS;
    unsigned char loopPS;
    signed short loopY0;
    signed short loopY1;
    signed short coefTab[8][2];
    DSPADPCMblock blk[1];
} DSPADPCMplusInfo;

typedef struct DISC_STRUCT ARAMInfo {
    u32 aramBase;
    u32 aramTop;
    u32 aramWrite;
} ARAMInfo;

typedef gmem_u32 ARAMUploadCallback; /* función de consola: typedef void* (*ARAMUploadCallback)(u32, u32); */

typedef gmem_u32 SND_MESSAGE_CALLBACK; /* función de consola: typedef u32 (*SND_MESSAGE_CALLBACK)(u32, u32); */

typedef struct DISC_STRUCT SAMPLE_INFO {
    u32 info;
    DISC_PTR(void) addr;
    DISC_PTR(void) extraData;
    u32 offset;
    u32 length;
    u32 loop;
    u32 loopLength;
    u8 compType;
} SAMPLE_INFO;

typedef struct DISC_STRUCT GROUP_DATA {
    u32 nextOff;
    u16 id;
    u16 type;
    u32 macroOff;
    u32 sampleOff;
    u32 curveOff;
    u32 keymapOff;
    u32 layerOff;
    union DISC_STRUCT {
        struct DISC_STRUCT fx {
            u32 tableOff;
        } fx;
        struct DISC_STRUCT song {
            u32 normpageOff;
            u32 drumpageOff;
            u32 midiSetupOff;
        } song;
    } data;
} GROUP_DATA;

typedef struct DISC_STRUCT SAMPLE_HEADER {
    u32 info;
    u32 length;
    u32 loopOffset;
    u32 loopLength;
} SAMPLE_HEADER;

typedef struct DISC_STRUCT SDIR_DATA {
    u16 id;
    u16 ref_cnt;
    u32 offset;
    DISC_PTR(void) addr;
    SAMPLE_HEADER header;
    u32 extraData;
} SDIR_DATA;

typedef struct DISC_STRUCT SDIR_DATA_INTER {
    u16 id;
    u16 ref_cnt;
    u32 offset;
    u32 addr;
    SAMPLE_HEADER header;
    u32 extraData;
} SDIR_DATA_INTER;

typedef struct DISC_STRUCT SDIR_TAB {
    DISC_PTR(SDIR_DATA) data;
    DISC_PTR(void) base;
    u16 numSmp;
    u16 res;
} SDIR_TAB;

typedef struct DISC_STRUCT DATA_TAB {
    DISC_PTR(void) data;
    u16 id;
    u16 refCount;
} DATA_TAB;

typedef struct DISC_STRUCT LAYER_TAB {
    DISC_PTR(void) data;
    u16 id;
    u16 num;
    u16 refCount;
    u16 reserved;
} LAYER_TAB;

typedef struct DISC_STRUCT MAC_MAINTAB {
    u16 num;
    u16 subTabIndex;
} MAC_MAINTAB;

typedef struct DISC_STRUCT MAC_SUBTAB {
    DISC_PTR(void) data;
    u16 id;
    u16 refCount;
} MAC_SUBTAB;

typedef struct DISC_STRUCT GSTACK {
    DISC_PTR(GROUP_DATA) gAddr;
    DISC_PTR(SDIR_DATA) sdirAddr;
    DISC_PTR(void) prjAddr;
} GSTACK;

typedef struct DISC_STRUCT GSTACK_INST {
    DISC_PTR(struct GSTACK_INST) next;
    u32 id;
    signed short sp;
    struct GSTACK gs[128];
    struct ARAMInfo aramInfo;
} GSTACK_INST;

typedef struct DISC_STRUCT LAYER {
    u16 id;
    u8 keyLow;
    u8 keyHigh;
    s8 transpose;
    u8 volume;
    s16 prioOffset;
    u8 panning;
    u8 reserved[3];
} LAYER;

typedef struct DISC_STRUCT KEYMAP {
    u16 id;
    s8 transpose;
    u8 panning;
    s16 prioOffset;
    u8 reserved[2];
} KEYMAP;

typedef struct DISC_STRUCT MEM_DATA {
    u32 nextOff;
    u16 id;
    u16 reserved;
    union DISC_STRUCT {
        struct DISC_STRUCT {
            u32 num;
            LAYER entry[1];
        } layer;
        KEYMAP map[128];
        u8 tab[1];
        MSTEP cmd[1][2];
    } data;
} MEM_DATA;

typedef struct DISC_STRUCT POOL_DATA {
    u32 macroOff;
    u32 curveOff;
    u32 keymapOff;
    u32 layerOff;
} POOL_DATA;

typedef struct DISC_STRUCT FX_TAB {
    u16 id;
    u16 macro;
    u8 maxVoices;
    u8 priority;
    u8 volume;
    u8 panning;
    u8 key;
    u8 vGroup;
} FX_TAB;

typedef struct DISC_STRUCT FX_DATA {
    u16 num;
    u16 reserverd;
    FX_TAB fx[1];
} FX_DATA;

typedef struct DISC_STRUCT FX_GROUP {
    u16 gid;
    u16 fxNum;
    u16 refCount;
    u16 reserved;
    DISC_PTR(FX_TAB) fxTab;
} FX_GROUP;

typedef struct DISC_STRUCT _PBMIX {
    u16 vL;
    u16 vDeltaL;
    u16 vR;
    u16 vDeltaR;
    u16 vAuxAL;
    u16 vDeltaAuxAL;
    u16 vAuxAR;
    u16 vDeltaAuxAR;
    u16 vAuxBL;
    u16 vDeltaAuxBL;
    u16 vAuxBR;
    u16 vDeltaAuxBR;
    u16 vAuxBS;
    u16 vDeltaAuxBS;
    u16 vS;
    u16 vDeltaS;
    u16 vAuxAS;
    u16 vDeltaAuxAS;
} _PBMIX;

typedef struct DISC_STRUCT _PBITD {
    u16 flag;
    u16 bufferHi;
    u16 bufferLo;
    u16 shiftL;
    u16 shiftR;
    u16 targetShiftL;
    u16 targetShiftR;
} _PBITD;

typedef struct DISC_STRUCT _PBUPDATE {
    u16 updNum[5];
    u16 dataHi;
    u16 dataLo;
} _PBUPDATE;

typedef struct DISC_STRUCT _PBDPOP {
    u16 aL;
    u16 aAuxAL;
    u16 aAuxBL;
    u16 aR;
    u16 aAuxAR;
    u16 aAuxBR;
    u16 aS;
    u16 aAuxAS;
    u16 aAuxBS;
} _PBDPOP;

typedef struct DISC_STRUCT _PBVE {
    u16 currentVolume;
    u16 currentDelta;
} _PBVE;

typedef struct DISC_STRUCT _PBFIR {
    u16 numCoefs;
    u16 coefsHi;
    u16 coefsLo;
} _PBFIR;

typedef struct DISC_STRUCT _PBADDR {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
} _PBADDR;

typedef struct DISC_STRUCT _PBADPCM {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
} _PBADPCM;

typedef struct DISC_STRUCT _PBSRC {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
} _PBSRC;

typedef struct DISC_STRUCT _PBADPCMLOOP {
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
} _PBADPCMLOOP;

typedef struct DISC_STRUCT _PBLPF {
    unsigned short flag;
    unsigned short yn1;
    unsigned short a0;
    unsigned short b0;
} _PBLPF;

typedef struct DISC_STRUCT _PB {
    u16 nextHi;
    u16 nextLo;
    u16 currHi;
    u16 currLo;
    u16 srcSelect;
    u16 coefSelect;
    u16 mixerCtrl;
    u16 state;
    u16 loopType;
    _PBMIX mix;
    _PBITD itd;
    _PBUPDATE update;
    _PBDPOP dpop;
    _PBVE ve;
    _PBFIR fir;
    _PBADDR addr;
    _PBADPCM adpcm;
    _PBSRC src;
    _PBADPCMLOOP adpcmLoop;
    _PBLPF lpf;
    u16 streamLoopCnt;
} _PB;

typedef struct DISC_STRUCT VSampleInfo {
    DISC_PTR(void) loopBufferAddr;
    u32 loopBufferLength;
    u8 inLoopBuffer;
} VSampleInfo;

typedef struct DISC_STRUCT VS_BUFFER {
    u8 state;
    u8 hwId;
    u8 smpType;
    u8 voice;
    u32 last;
    u32 finalGoodSamples;
    u32 finalLast;
    SND_VIRTUALSAMPLE_INFO info;
} VS_BUFFER;

typedef struct DISC_STRUCT _VS {
    u8 numBuffers;
    u32 bufferLength;
    VS_BUFFER streamBuffer[64];
    u8 voices[64];
    u16 nextInstID;
    gmem_u32 callback; /* función de consola: u32 (*callback)(u8, const SND_VIRTUALSAMPLE_INFO*) */
} VS;

typedef struct DISC_STRUCT _SPB {
    u16 dpopLHi;
    u16 dpopLLo;
    u16 dpopLDelta;
    u16 dpopRHi;
    u16 dpopRLo;
    u16 dpopRDelta;
    u16 dpopSHi;
    u16 dpopSLo;
    u16 dpopSDelta;
    u16 dpopALHi;
    u16 dpopALLo;
    u16 dpopALDelta;
    u16 dpopARHi;
    u16 dpopARLo;
    u16 dpopARDelta;
    u16 dpopASHi;
    u16 dpopASLo;
    u16 dpopASDelta;
    u16 dpopBLHi;
    u16 dpopBLLo;
    u16 dpopBLDelta;
    u16 dpopBRHi;
    u16 dpopBRLo;
    u16 dpopBRDelta;
    u16 dpopBSHi;
    u16 dpopBSLo;
    u16 dpopBSDelta;
} _SPB;

typedef struct DISC_STRUCT FILTERInfo {
    u8 on;
    u16 coefA;
    u16 coefB;
} FILTERInfo;

typedef struct DISC_STRUCT DSPvoice {
    DISC_PTR(_PB) pb;
    DISC_PTR(void) patchData;
    DISC_PTR(void) itdBuffer;
    DISC_PTR(struct DSPvoice) next;
    DISC_PTR(struct DSPvoice) prev;
    DISC_PTR(struct DSPvoice) nextAlien;
    u32 mesgCallBackUserValue;
    u32 prio;
    u32 currentAddr;
    u32 changed[5];
    u32 pitch[5];
    u16 volL;
    u16 volR;
    u16 volS;
    u16 volLa;
    u16 volRa;
    u16 volSa;
    u16 volLb;
    u16 volRb;
    u16 volSb;
    u16 lastVolL;
    u16 lastVolR;
    u16 lastVolS;
    u16 lastVolLa;
    u16 lastVolRa;
    u16 lastVolSa;
    u16 lastVolLb;
    u16 lastVolRb;
    u16 lastVolSb;
    u16 smp_id;
    SAMPLE_INFO smp_info;
    VSampleInfo vSampleInfo;
    u8 streamLoopPS;
    ADSR_VARS adsr;
    u16 srcTypeSelect;
    u16 srcCoefSelect;
    u16 itdShiftL;
    u16 itdShiftR;
    FILTERInfo filter;
    u8 singleOffset;
    struct DISC_STRUCT {
        u32 posHi;
        u32 posLo;
        u32 pitch;
    } playInfo;
    struct DISC_STRUCT {
        u8 pitch;
        u8 vol;
        u8 volA;
        u8 volB;
    } lastUpdate;
    u32 virtualSampleID;
    u8 state;
    u8 postBreak;
    u8 startupBreak;
    u8 studio;
    u32 flags;
} DSPvoice;

typedef struct DISC_STRUCT DSPhostDPop {
    s32 l;
    s32 r;
    s32 s;
    s32 lA;
    s32 rA;
    s32 sA;
    s32 lB;
    s32 rB;
    s32 sB;
} DSPhostDPop;

typedef struct DISC_STRUCT DSPinput {
    u8 studio;
    u16 vol;
    u16 volA;
    u16 volB;
    DISC_PTR(SND_STUDIO_INPUT) desc;
} DSPinput;

typedef struct DISC_STRUCT DSPstudioinfo {
    DISC_PTR(_SPB) spb;
    DSPhostDPop hostDPopSum;
    DISC_PTR(s32) main[2];
    DISC_PTR(s32) auxA[3];
    DISC_PTR(s32) auxB[3];
    DISC_PTR(DSPvoice) voiceRoot;
    DISC_PTR(DSPvoice) alienVoiceRoot;
    u8 state;
    u8 isMaster;
    u8 numInputs;
    SND_STUDIO_TYPE type;
    DSPinput in[7];
    SND_AUX_CALLBACK auxAHandler;
    SND_AUX_CALLBACK auxBHandler;
    DISC_PTR(void) auxAUser;
    DISC_PTR(void) auxBUser;
} DSPstudioinfo;

typedef gmem_u32 SND_SOME_CALLBACK; /* función de consola: typedef void (*SND_SOME_CALLBACK)(); */

typedef struct DISC_STRUCT SAL_VOLINFO {
    f32 volL;
    f32 volR;
    f32 volS;
    f32 volAuxAL;
    f32 volAuxAR;
    f32 volAuxAS;
    f32 volAuxBL;
    f32 volAuxBR;
    f32 volAuxBS;
} SAL_VOLINFO;

typedef struct DISC_STRUCT SAL_PANINFO {
    u32 pan_i;
    u32 pan_im;
    u32 span_i;
    u32 span_im;
    u32 rpan_i;
    u32 rpan_im;
    f32 pan_f;
    f32 pan_fm;
    f32 span_f;
    f32 span_fm;
    f32 rpan_f;
    f32 rpan_fm;
} SAL_PANINFO;

typedef struct DISC_STRUCT PAGE {
    u16 macro;
    u8 prio;
    u8 maxVoices;
    u8 index;
    u8 reserved;
} PAGE;

typedef struct DISC_STRUCT ARR {
    u32 tTab;
    u32 pTab;
    u32 tmTab;
    u32 mTrack;
    u32 info;
    u32 loopPoint[16];
    u32 tsTab;
} ARR;

typedef struct DISC_STRUCT TENTRY {
    u32 time;
    u8 prgChange;
    u8 velocity;
    u8 res[2];
    u16 pattern;
    s8 transpose;
    s8 velocityAdd;
} TENTRY;

typedef struct DISC_STRUCT TRACK {
    DISC_PTR(struct TENTRY) base;
    DISC_PTR(struct TENTRY) addr;
} TRACK;

typedef struct DISC_STRUCT NOTE {
    DISC_PTR(struct NOTE) next;
    DISC_PTR(struct NOTE) prev;
    u32 id;
    s32 endTime;
    u8 section;
    u8 timeIndex;
    u8 reserved[2];
} NOTE;

typedef struct DISC_STRUCT NOTE_DATA {
    u16 time;
    u8 key;
    u8 velocity;
    u16 length;
} NOTE_DATA;

typedef struct DISC_STRUCT PRG_STATE {
    u16 macId;
    u8 priority;
    u8 maxVoices;
    u8 program;
} PRG_STATE;

typedef struct DISC_STRUCT SEQ_STREAM {
    DISC_PTR(u8) nextAddr;
    u16 value;
    s16 nextDelta;
    u32 nextTime;
} SEQ_STREAM;

typedef struct DISC_STRUCT CPAT {
    u32 lTime;
    u32 baseTime;
    DISC_PTR(NOTE_DATA) addr;
    DISC_PTR(TENTRY) patternInfo;
    SEQ_STREAM pitchBend;
    SEQ_STREAM modulation;
    u8 midi;
} CPAT;

typedef struct DISC_STRUCT SEQ_EVENT {
    DISC_PTR(struct SEQ_EVENT) next;
    DISC_PTR(struct SEQ_EVENT) prev;
    u32 time;
    union DISC_STRUCT evInfo {
        DISC_PTR(TENTRY) trackAddr;
        struct DISC_STRUCT {
            DISC_PTR(NOTE_DATA) addr;
            DISC_PTR(CPAT) base;
        } pattern;
    } info;
    u8 type;
    u8 trackId;
} SEQ_EVENT;

typedef struct DISC_STRUCT MTRACK_DATA {
    u32 time;
    u32 bpm;
} MTRACK_DATA;

typedef struct DISC_STRUCT MTRACK {
    DISC_PTR(MTRACK_DATA) base;
    DISC_PTR(MTRACK_DATA) addr;
} MTRACK;

typedef struct DISC_STRUCT TICKS {
    u32 low;
    s32 high;
} TICKS;

typedef struct DISC_STRUCT SEQ_SECTION {
    MTRACK mTrack;
    u32 bpm;
    TICKS tickDelta[2];
    DISC_PTR(SEQ_EVENT) globalEventRoot;
    TICKS time[2];
    u8 timeIndex;
    u16 speed;
    u16 loopCnt;
    u8 loopDisable;
} SEQ_SECTION;

typedef struct DISC_STRUCT SEQ_INSTANCE {
    DISC_PTR(struct SEQ_INSTANCE) next;
    DISC_PTR(struct SEQ_INSTANCE) prev;
    u8 state;
    u8 index;
    u16 groupID;
    u32 publicId;
    DISC_PTR(PAGE) normtab;
    u8 normTrans[128];
    DISC_PTR(PAGE) drumtab;
    u8 drumTrans[128];
    DISC_PTR(ARR) arrbase;
    u32 trackMute[2];
    TRACK track[64];
    u8 trackVolGroup[64];
    CPAT pattern[64];
    DISC_PTR(NOTE) noteUsed[2];
    DISC_PTR(NOTE) noteKeyOff;
    PRG_STATE prgState[16];
    u8 defVGroup;
    SND_CROSSFADE syncCrossInfo;
    DISC_PTR(u32) syncSeqIdPtr;
    u8 syncActive;
    u8 defStudio;
    u8 keyOffCheck;
    SEQ_EVENT event[64];
    DISC_PTR(u8) trackSectionTab;
    SEQ_SECTION section[16];
} SEQ_INSTANCE;

typedef struct DISC_STRUCT SEQ_PATTERN {
    u32 headerLen;
    u32 pitchBend;
    u32 modulation;
    u32 noteData;
} SEQ_PATTERN;

#pragma pack(push, 1)

typedef struct DISC_STRUCT CHANNEL_DEFAULTS {
    u8 pbRange;
    u32 lpfLowerFrqBoundary;
    u32 lpfUpperFrqBoundary;
} CHANNEL_DEFAULTS;

#pragma pack(pop)

typedef struct DISC_STRUCT MIDI_CHANNEL_SETUP {
    u8 program;
    u8 volume;
    u8 panning;
    u8 reverb;
    u8 chorus;
} MIDI_CHANNEL_SETUP;

typedef struct DISC_STRUCT MIDISETUP {
    u16 songId;
    u16 reserved;
    MIDI_CHANNEL_SETUP channel[16];
} MIDISETUP;

typedef gmem_u32 SND_STREAM_UPDATE_CALLBACK; /* función de consola: typedef u32 (*SND_STREAM_UPDATE_CALLBACK)(void* buffer1, u32 len1, void* buffer2, u32 len2, u32 user); */

typedef struct DISC_STRUCT SNDADPCMinfo {
    u16 numCoef;
    u8 initialPS;
    u8 loopPS;
    s16 loopY0;
    s16 loopY1;
    s16 coefTab[8][2];
} SNDADPCMinfo;

typedef struct DISC_STRUCT STREAM_INFO {
    SND_STREAMID nextStreamHandle;
    SND_STREAMID stid;
    u32 flags;
    u8 state;
    u8 type;
    u8 hwStreamHandle;
    u8 lastPSFromBuffer;
    SND_STREAM_UPDATE_CALLBACK updateFunction;
    DISC_PTR(s16) buffer;
    u32 size;
    u32 bytes;
    u32 last;
    SNDADPCMinfo adpcmInfo;
    SND_VOICEID voice;
    u32 user;
    u32 frq;
    u8 prio;
    u8 vol;
    u8 pan;
    u8 span;
    u8 auxa;
    u8 auxb;
    u8 orgPan;
    u8 orgSPan;
    u8 studio;
    u8 lpfEnable;
    u16 lpfA0;
    u16 lpfB0;
} STREAM_INFO;

struct DISC_STRUCT streamDefaults {
    unsigned char lpfEnable;
    u32 lpfFrq;
};

typedef gmem_u32 SND_COMPARE; /* función de consola: typedef s32 (*SND_COMPARE)(void*, void*); */

#endif
