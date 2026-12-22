/*
    LifeLua PS Vita
    Audio library
*/

#include <mpg123.h>
#include <vorbis/codec.h>
#include <vorbis/vorbisfile.h>
#define DR_WAV_IMPLEMENTATION
#include "include/dr_wav.h"
#include <FLAC/stream_decoder.h>
#include <FLAC/metadata.h>
#include <opus/opusfile.h>
#include <xmp.h>

#include "lj_lifeinit.h"

#define SCE_NGS_MAX_SYSTEM_CHANNELS 2
typedef SceUInt32 SceNgsParamsID;

struct SceNgsBufferInfo { void *data; SceSize size; };
struct SceNgsSystemInitParams { SceInt32 max_racks, max_voices, granularity, sample_rate, reserved; };
struct SceNgsRackDescription {
    const SceNgsVoiceDefinition *voice_definition;
    SceInt32 voice_count, channels_per_voice, max_patches_per_input, patches_per_output;
    void *user_data;
};
struct SceNgsPatchSetupInfo {
    SceNgsHVoice source_voice;
    SceInt32 source_output_index, source_output_sub_index;
    SceNgsHVoice destination_voice;
    SceInt32 destination_input_index;
};
struct SceNgsCallbackInfo {
    SceNgsHVoice voice_handle;
    SceNgsHRack rack_handle;
    SceNgsModuleID module_id;
    SceUInt32 callback_reason, callback_reason2;
    void *callback_ptr, *user_data;
};
struct SceNgsParamsDescriptor { SceNgsParamsID id; SceSize size; };
typedef struct SceNgsVolumeMatrix { SceFloat32 matrix[SCE_NGS_MAX_SYSTEM_CHANNELS][SCE_NGS_MAX_SYSTEM_CHANNELS]; } SceNgsVolumeMatrix;
typedef struct SceNgsVoiceInfo {
    SceUInt32 voice_state, num_modules, num_inputs, num_outputs, num_patches_per_output, update_passed;
} SceNgsVoiceInfo;
typedef struct SceNgsAT9SkipBufferInfo {
    SceInt32 start_byte_offset, num_bytes;
    SceInt16 start_skip, end_skip;
    SceInt32 is_super_packet;
} SceNgsAT9SkipBufferInfo;

#define SCE_NGS_ERROR_INTERNAL_ALLOC  ((int)0x804A0011)
#define SCE_NGS_VOICE_INIT_BASE       0x00000000
#define SCE_NGS_VOICE_INIT_ROUTING    0x00000001
#define SCE_NGS_VOICE_INIT_PRESET     0x00000002
#define SCE_NGS_VOICE_INIT_CALLBACKS  0x00000004
#define SCE_NGS_VOICE_INIT_ALL        0x00000007
#define SCE_NGS_VOICE_STATE_ACTIVE    0x00000001
#define SCE_NGS_VOICE_STATE_PENDING   0x00000010

SceInt32 sceNgsSystemGetRequiredMemorySize(const SceNgsSystemInitParams *synth_params, SceSize *size);
SceInt32 sceNgsSystemInit(void *synth_sys_memory, SceSize mem_size, const SceNgsSystemInitParams *synth_params, SceNgsHSynSystem *system_handle);
SceInt32 sceNgsSystemUpdate(SceNgsHSynSystem system_handle);
SceInt32 sceNgsSystemRelease(SceNgsHSynSystem system_handle);
SceInt32 sceNgsRackGetRequiredMemorySize(SceNgsHSynSystem system_handle, const SceNgsRackDescription *rack_desc, SceSize *size);
SceInt32 sceNgsRackInit(SceNgsHSynSystem system_handle, const SceNgsBufferInfo *rack_buffer, const SceNgsRackDescription *rack_desc, SceNgsHRack *rack_handle);
SceInt32 sceNgsRackGetVoiceHandle(SceNgsHRack rack_handle, SceUInt32 index, SceNgsHVoice *voice_handle);
SceInt32 sceNgsRackRelease(SceNgsHRack rack_handle, SceNgsRackReleaseCallbackFunc callback_func_ptr);
SceInt32 sceNgsVoiceInit(SceNgsHVoice voice_handle, const SceNgsVoicePreset *preset, SceUInt32 init_flags);
SceInt32 sceNgsVoicePlay(SceNgsHVoice voice_handle);
SceInt32 sceNgsVoiceKill(SceNgsHVoice voice_handle);
SceInt32 sceNgsVoicePause(SceNgsHVoice voice_handle);
SceInt32 sceNgsVoiceResume(SceNgsHVoice voice_handle);
SceInt32 sceNgsVoiceLockParams(SceNgsHVoice voice_handle, SceUInt32 module, SceNgsParamsID params_interface_id, SceNgsBufferInfo *params_buffer);
SceInt32 sceNgsVoiceUnlockParams(SceNgsHVoice voice_handle, SceUInt32 module);
SceInt32 sceNgsVoiceSetModuleCallback(SceNgsHVoice voice_handle, SceUInt32 module, SceNgsModuleCallbackFunc callback_func_ptr, void *user_data);
SceInt32 sceNgsVoiceSetFinishedCallback(SceNgsHVoice voice_handle, SceNgsCallbackFunc callback_func_ptr, void *user_data);
SceInt32 sceNgsVoiceGetStateData(SceNgsHVoice voice_handle, SceUInt32 module, void *memory, SceSize mem_size);
typedef struct SceNgsModuleParamHeader { SceInt32 module_index, channel_index; } SceNgsModuleParamHeader;
SceInt32 sceNgsVoiceSetParamsBlock(SceNgsHVoice voice_handle, const SceNgsModuleParamHeader *param_data, SceSize size, SceInt32 *error_count);
SceInt32 sceNgsModuleGetPreset(SceNgsHSynSystem system_handle, SceNgsModuleID module_id, SceUInt32 preset_index, SceNgsBufferInfo *params_buffer);
SceInt32 sceNgsVoiceBypassModule(SceNgsHVoice voice_handle, SceUInt32 module, SceUInt32 bypass_flag);
SceInt32 sceNgsVoiceGetParamsOutOfRange(SceNgsHVoice voice_handle, SceUInt32 module, char *message_buffer);
SceInt32 sceNgsVoiceGetInfo(SceNgsHVoice voice_handle, SceNgsVoiceInfo *info);
SceInt32 sceNgsPatchCreateRouting(const SceNgsPatchSetupInfo *patch_info, SceNgsHPatch *patch_handle);
SceInt32 sceNgsVoicePatchSetVolumesMatrix(SceNgsHPatch patch_handle, const SceNgsVolumeMatrix *matrix);
SceInt32 sceNgsAT9GetSectionDetails(SceInt32 start_sample_offset, SceInt32 num_samples, SceInt32 config_data, SceNgsAT9SkipBufferInfo *at9_info_buffer);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetMasterBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetSimpleVoice(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetSimpleAtrac9Voice(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetReverbBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetDelayBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetDistortionBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetPitchShiftBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetEqBuss(void);
const SceNgsVoiceDefinition *sceNgsVoiceDefGetCompressorBuss(void);
SceInt32 sceNgsPatchRemoveRouting(SceNgsHPatch patch_handle);

#define SCE_NGS_MAKE_PARAMS_ID(module_id, index, ver)  ( ((module_id) & 0x0000ffff) | (((ver) & 0x000000ff) << 16) | (((index) & 0x000000ff) << 24) )

#define SCE_NGS_PLAYER_ID                   (0x5CE6)
#define SCE_NGS_PLAYER_PARAMS_STRUCT_ID     (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_PLAYER_ID,1,1))
#define SCE_NGS_PLAYER_MAX_BUFFERS          (4)
#define SCE_NGS_PLAYER_LOOP_CONTINUOUS      (-1)
#define SCE_NGS_PLAYER_NO_NEXT_BUFFER       (-1)
#define SCE_NGS_PLAYER_MAX_PCM_CHANNELS     (2)
#define SCE_NGS_PLAYER_LEFT_CHANNEL         (0)
#define SCE_NGS_PLAYER_RIGHT_CHANNEL        (1)
#define SCE_NGS_PLAYER_TYPE_PCM             (0)
#define SCE_NGS_PLAYER_TYPE_ADPCM           (1)
#define SCE_NGS_PLAYER_END_OF_DATA          (0)
#define SCE_NGS_PLAYER_SWAPPED_BUFFER       (1)
#define SCE_NGS_PLAYER_LOOPED_BUFFER        (2)

typedef struct SceNgsPlayerBufferParams {
    const void* pBuffer;
    SceInt32 nNumBytes;
    SceInt16 nLoopCount;
    SceInt16 nNextBuff;
} SceNgsPlayerBufferParams;

typedef struct SceNgsPlayerStates {
    SceInt32 nCurrentBytePositionInBuffer;
    SceInt32 nCurrentBuffer;
    SceInt32 nSamplesGeneratedSinceKeyOn;
    SceInt32 nBytesConsumedSinceKeyOn;
    SceInt32 nSamplesGeneratedTotal;
    SceInt32 nBytesConsumedTotal;
} SceNgsPlayerStates;

typedef struct SceNgsPlayerParams {
    SceNgsParamsDescriptor    desc;
    SceNgsPlayerBufferParams  buffs[SCE_NGS_PLAYER_MAX_BUFFERS];
    SceFloat32                fPlaybackFrequency;
    SceFloat32                fPlaybackScalar;
    SceInt32                  nLeadInSamples;
    SceInt32                  nLimitNumberOfSamplesPlayed;
    SceInt32                  nStartByte;
    SceInt8                   nChannels;
    SceInt8                   nChannelMap[SCE_NGS_PLAYER_MAX_PCM_CHANNELS];
    SceInt8                   nType;
    SceInt8                   reserved;
    SceInt8                   nStartBuffer;
    SceInt8                   pad[2];
} SceNgsPlayerParams;

#define SCE_NGS_AT9_ID                      (0x5CAA)
#define SCE_NGS_AT9_PARAMS_STRUCT_ID        (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_AT9_ID,1,1))
#define SCE_NGS_AT9_MAX_BUFFERS             (4)
#define SCE_NGS_AT9_LOOP_CONTINUOUS         (-1)
#define SCE_NGS_AT9_NO_NEXT_BUFFER          (-1)
#define SCE_NGS_AT9_MAX_PCM_CHANNELS        (2)
#define SCE_NGS_AT9_LEFT_CHANNEL            (0)
#define SCE_NGS_AT9_RIGHT_CHANNEL           (1)
#define SCE_NGS_AT9_END_OF_DATA             (0)
#define SCE_NGS_AT9_SWAPPED_BUFFER          (1)
#define SCE_NGS_AT9_HEADER_ERROR            (2)
#define SCE_NGS_AT9_DECODE_ERROR            (3)
#define SCE_NGS_AT9_LOOPED_BUFFER           (4)

typedef struct SceNgsAT9BufferParams {
    const void* pBuffer;
    SceInt32 nNumBytes;
    SceInt16 nLoopCount;
    SceInt16 nNextBuff;
    SceInt16 nSamplesDiscardStart;
    SceInt16 nSamplesDiscardEnd;
} SceNgsAT9BufferParams;

typedef struct SceNgsAT9States {
    SceInt32 nCurrentBytePositionInBuffer;
    SceInt32 nCurrentBuffer;
    SceInt32 nSamplesGeneratedSinceKeyOn;
    SceInt32 nBytesConsumedSinceKeyOn;
    SceInt32 nSamplesGeneratedTotal;
    SceInt32 nBytesConsumedTotal;
} SceNgsAT9States;

typedef struct SceNgsAT9Params {
    SceNgsParamsDescriptor    desc;
    SceNgsAT9BufferParams     buffs[SCE_NGS_AT9_MAX_BUFFERS];
    SceFloat32                fPlaybackFrequency;
    SceFloat32                fPlaybackScalar;
    SceInt32                  nLeadInSamples;
    SceInt32                  nLimitNumberOfSamplesPlayed;
    SceInt8                   nChannels;
    SceInt8                   nChannelMap[SCE_NGS_AT9_MAX_PCM_CHANNELS];
    SceInt8                   reserved;
    SceInt32                  configData;
} SceNgsAT9Params;

#define SCE_NGS_PARAM_EQ_ID                 (0x5CEC)
#define SCE_NGS_PARAM_EQ_STRUCT_ID          (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_PARAM_EQ_ID,1,1))
#define SCE_NGS_MAX_EQ_FILTERS              (4)

typedef struct SceNgsParamEqFilter {
    SceUInt32  eFilterMode;
    SceFloat32 fFrequency;
    SceFloat32 fResonance;
    SceFloat32 fGain;
} SceNgsParamEqFilter;

typedef struct SceNgsParamEqParams {
    SceNgsParamsDescriptor desc;
    SceNgsParamEqFilter    filter[SCE_NGS_MAX_EQ_FILTERS];
} SceNgsParamEqParams;

#define SCE_NGS_FILTER_ID                   (0x5CE4)
#define SCE_NGS_FILTER_PARAMS_STRUCT_ID     (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_FILTER_ID,1,1))
#define SCE_NGS_FILTER_MODE_OFF                     (0)
#define SCE_NGS_FILTER_LOWPASS_RESONANT             (1)
#define SCE_NGS_FILTER_HIGHPASS_RESONANT            (2)
#define SCE_NGS_FILTER_BANDPASS_PEAK                (3)
#define SCE_NGS_FILTER_BANDPASS_ZERO                (4)
#define SCE_NGS_FILTER_NOTCH                        (5)
#define SCE_NGS_FILTER_PEAK                         (6)
#define SCE_NGS_FILTER_HIGHSHELF                    (7)
#define SCE_NGS_FILTER_LOWSHELF                     (8)
#define SCE_NGS_FILTER_LOWPASS_ONEPOLE              (9)
#define SCE_NGS_FILTER_HIGHPASS_ONEPOLE             (10)
#define SCE_NGS_FILTER_ALLPASS                      (11)
#define SCE_NGS_FILTER_LOWPASS_RESONANT_NORMALIZED  (12)

typedef struct SceNgsFilterParams {
    SceNgsParamsDescriptor desc;
    SceUInt32  eFilterMode;
    SceFloat32 fFrequency;
    SceFloat32 fResonance;
    SceFloat32 fGain;
} SceNgsFilterParams;

#define SCE_NGS_PAUSER_ID                   (0x5CE5)
#define SCE_NGS_PAUSER_PARAMS_STRUCT_ID     (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_PAUSER_ID,1,1))

typedef struct SceNgsPauserParams {
    SceNgsParamsDescriptor desc;
    SceUInt32 uPauseLeadIn;
    SceUInt32 uPauseLeadOut;
} SceNgsPauserParams;

#define SCE_NGS_REVERB_ID                   (0x5CE7)
#define SCE_NGS_REVERB_PARAMS_STRUCT_ID_V2  (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_REVERB_ID,1,2))

typedef struct SceNgsReverbParams {
    SceNgsParamsDescriptor desc;
    SceFloat32 fRoom;
    SceFloat32 fRoomHF;
    SceFloat32 fDecayTime;
    SceFloat32 fDecayHFRatio;
    SceFloat32 fReflections;
    SceFloat32 fReflectionsDelay;
    SceFloat32 fReverb;
    SceFloat32 fReverbDelay;
    SceFloat32 fDiffusion;
    SceFloat32 fDensity;
    SceFloat32 fHFReference;
    SceInt32   eEarlyReflectionPattern[SCE_NGS_MAX_SYSTEM_CHANNELS];
    SceFloat32 fEarlyReflectionScalar;
    SceFloat32 fLFReference;
    SceFloat32 fRoomLF;
    SceFloat32 fDryMB;
} SceNgsReverbParams;

#define SCE_NGS_REVERB_PRESET_DEFAULT           (0)
#define SCE_NGS_REVERB_PRESET_GENERIC           (1)
#define SCE_NGS_REVERB_PRESET_PADDED_CELL       (2)
#define SCE_NGS_REVERB_PRESET_ROOM              (3)
#define SCE_NGS_REVERB_PRESET_BATHROOM          (4)
#define SCE_NGS_REVERB_PRESET_LIVING_ROOM       (5)
#define SCE_NGS_REVERB_PRESET_STONE_ROOM        (6)
#define SCE_NGS_REVERB_PRESET_AUDITORIUM        (7)
#define SCE_NGS_REVERB_PRESET_CONCERT_HALL      (8)
#define SCE_NGS_REVERB_PRESET_CAVE              (9)
#define SCE_NGS_REVERB_PRESET_ARENA             (10)
#define SCE_NGS_REVERB_PRESET_HANGAR            (11)
#define SCE_NGS_REVERB_PRESET_CARPETED_HALLWAY  (12)
#define SCE_NGS_REVERB_PRESET_HALLWAY           (13)
#define SCE_NGS_REVERB_PRESET_STONE_CORRIDOR    (14)
#define SCE_NGS_REVERB_PRESET_ALLEY             (15)
#define SCE_NGS_REVERB_PRESET_FOREST            (16)
#define SCE_NGS_REVERB_PRESET_CITY              (17)
#define SCE_NGS_REVERB_PRESET_MOUNTAINS         (18)
#define SCE_NGS_REVERB_PRESET_QUARRY            (19)
#define SCE_NGS_REVERB_PRESET_PLAIN             (20)
#define SCE_NGS_REVERB_PRESET_PARKING_LOT       (21)
#define SCE_NGS_REVERB_PRESET_SEWER_PIPE        (22)
#define SCE_NGS_REVERB_PRESET_UNDERWATER        (23)
#define SCE_NGS_REVERB_PRESET_SMALL_ROOM        (24)
#define SCE_NGS_REVERB_PRESET_MEDIUM_ROOM       (25)
#define SCE_NGS_REVERB_PRESET_LARGE_ROOM        (26)
#define SCE_NGS_REVERB_PRESET_MEDIUM_HALL       (27)
#define SCE_NGS_REVERB_PRESET_LARGE_HALL        (28)
#define SCE_NGS_REVERB_PRESET_PLATE             (29)

#define SCE_NGS_DELAY_ID                    (0x5CEB)
#define SCE_NGS_DELAY_PARAMS_STRUCT_ID      (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_DELAY_ID,1,1))
#define SCE_NGS_DELAY_MAX_TAPS              (4)
#define SCE_NGS_DELAY_FILTER_MODE_OFF               (0)
#define SCE_NGS_DELAY_FILTER_MODE_LOWPASS_ONEPOLE   (1)
#define SCE_NGS_DELAY_FILTER_MODE_HIGHPASS_ONEPOLE  (2)
#define SCE_NGS_DELAY_FILTER_MODE_ALLPASS           (3)

typedef struct SceNgsDelayTap {
    SceFloat32 fDelayMillisecs;
    SceFloat32 fVolume;
    SceFloat32 fFeedback;
    SceUInt32  eFilterMode;
    SceFloat32 fCutoff;
    SceFloat32 fPhaseOffsetDeg;
    SceFloat32 fModWidthMillisecs;
} SceNgsDelayTap;

typedef struct SceNgsDelayParams {
    SceNgsParamsDescriptor desc;
    SceFloat32 fDryVol;
    SceFloat32 fModRate;
    SceNgsDelayTap taps[SCE_NGS_DELAY_MAX_TAPS];
} SceNgsDelayParams;

#define SCE_NGS_DELAY_PRESET_DEFAULT                (0)
#define SCE_NGS_DELAY_PRESET_MONO_CHORUS            (1)
#define SCE_NGS_DELAY_PRESET_STEREO_CHORUS_LEFT     (2)
#define SCE_NGS_DELAY_PRESET_STEREO_CHORUS_RIGHT    (3)
#define SCE_NGS_DELAY_PRESET_MONO_FLANGER           (4)
#define SCE_NGS_DELAY_PRESET_STEREO_FLANGER_LEFT    (4)
#define SCE_NGS_DELAY_PRESET_STEREO_FLANGER_RIGHT   (5)
// The stereo presets come as one per side. In Lua they're a single constant that sets both.
#define SCE_NGS_DELAY_PRESET_STEREO_CHORUS          (100)
#define SCE_NGS_DELAY_PRESET_STEREO_FLANGER         (101)

#define SCE_NGS_DISTORTION_ID               (0x5CE2)
#define SCE_NGS_DISTORTION_PARAMS_STRUCT_ID (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_DISTORTION_ID,1,1))

typedef struct SceNgsDistortionParams {
    SceNgsParamsDescriptor desc;
    SceFloat32 fA;
    SceFloat32 fB;
    SceFloat32 fClip;
    SceFloat32 fGate;
    SceFloat32 fWetGain;
    SceFloat32 fDryGain;
} SceNgsDistortionParams;

#define SCE_NGS_PITCHSHIFT_ID               (0x5CEA)
#define SCE_NGS_PITCHSHIFT_PARAMS_STRUCT_ID (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_PITCHSHIFT_ID,1,1))

typedef struct SceNgsPitchShiftParams {
    SceNgsParamsDescriptor desc;
    SceFloat32 fPitchOffsetInCents;
} SceNgsPitchShiftParams;

#define SCE_NGS_COMPRESSOR_ID                   (0x5CE1)
#define SCE_NGS_COMPRESSOR_PARAMS_STRUCT_ID_V2  (SCE_NGS_MAKE_PARAMS_ID(SCE_NGS_COMPRESSOR_ID,1,2))
#define SCE_NGS_COMPRESSOR_RMS_MODE             (0)
#define SCE_NGS_COMPRESSOR_PEAK_MODE            (1)

typedef struct SceNgsCompressorParams {
    SceNgsParamsDescriptor desc;
    SceFloat32 fRatio;
    SceFloat32 fThreshold;
    SceFloat32 fAttack;
    SceFloat32 fRelease;
    SceFloat32 fMakeupGain;
    SceInt32   nStereoLink;
    SceInt32   nPeakMode;
    SceFloat32 fSoftKnee;
} SceNgsCompressorParams;

// module index of the effect, the same in every bus: module 0 mixes the inputs
#define BUS_EFFECT_MODULE                   (1)

#define SCE_NGS_MODULE_FLAG_ON              (0)
#define SCE_NGS_MODULE_FLAG_OFF             (2) // bypassed

// the simple PCM voice and the simple AT9 voice have the same modules after the player
#define SCE_NGS_SIMPLE_VOICE_PCM_PLAYER     (0)
#define SCE_NGS_SIMPLE_VOICE_AT9_PLAYER     (0)
#define SCE_NGS_SIMPLE_VOICE_EQ             (1)
#define SCE_NGS_SIMPLE_VOICE_PAUSER         (3)
#define SCE_NGS_SIMPLE_VOICE_SEND_1_FILTER  (4)
#define SCE_NGS_SIMPLE_VOICE_SEND_2_FILTER  (5)
#define SCE_NGS_MASTER_BUSS_OUTPUT_MODULE   (1)

#define SCE_NGS_SAMPLE_OFFSET_FROM_AT9_HEADER (0x80000000)

#define NGS_GRANULARITY     512                         // samples per update (~10.7 ms at 48 kHz)
#define NGS_SAMPLE_RATE     48000
#define NGS_PORT_TYPE       SCE_AUDIO_OUT_PORT_TYPE_MAIN // change to SCE_AUDIO_OUT_PORT_TYPE_BGM to move everything onto the BGM port
#define NGS_PCM_VOICES      16                          // streamed sounds playing at once
#define NGS_PITCH_BUSSES    2                           // sounds with their own pitch at once (snd:pitch())
#define NGS_PITCH_GAIN      1.414f                      // the pitch effect makes everything quieter, this makes up for it
#define NGS_AT9_VOICES      8                           // AT9 sounds playing at once
#define RING_SLOTS          4                           // must be <= SCE_NGS_PLAYER_MAX_BUFFERS
#define PAUSE_FADE          256                         // samples of fade when pausing/resuming, so it doesn't click (~5 ms, the most the pauser accepts)
#define SPEED_MIN           0.25f
#define SPEED_MAX           4.0f                        // 2 octaves (SCE_NGS_PLAYER_MAX_OCTAVE_CHANGE)
#define SLOT_FRAMES         4096                        // stereo frames per ring slot (~85 ms at 48 kHz)
#define SLOT_BYTES          (SLOT_FRAMES * 2 * sizeof(int16_t))

// For MP3 ID3 tags
struct genre {
    int code;
    char text[112];
};

// For MP3 ID3 tags
struct genre genreList[] = {
    {0 , "Blues"}, {1 , "Classic Rock"}, {2 , "Country"}, {3 , "Dance"}, {4 , "Disco"}, {5 , "Funk"}, {6 , "Grunge"}, {7 , "Hip-Hop"}, {8 , "Jazz"}, {9 , "Metal"}, {10 , "New Age"},
    {11 , "Oldies"}, {12 , "Other"}, {13 , "Pop"}, {14 , "R&B"}, {15 , "Rap"}, {16 , "Reggae"}, {17 , "Rock"}, {18 , "Techno"}, {19 , "Industrial"}, {20 , "Alternative"},
    {21 , "Ska"}, {22 , "Death Metal"}, {23 , "Pranks"}, {24 , "Soundtrack"}, {25 , "Euro-Techno"}, {26 , "Ambient"}, {27 , "Trip-Hop"}, {28 , "Vocal"}, {29 , "Jazz+Funk"}, {30 , "Fusion"},
    {31 , "Trance"}, {32 , "Classical"}, {33 , "Instrumental"}, {34 , "Acid"}, {35 , "House"}, {36 , "Game"}, {37 , "Sound Clip"}, {38 , "Gospel"}, {39 , "Noise"}, {40 , "Alternative Rock"},
    {41 , "Bass"}, {42 , "Soul"}, {43 , "Punk"}, {44 , "Space"}, {45 , "Meditative"}, {46 , "Instrumental Pop"}, {47 , "Instrumental Rock"}, {48 , "Ethnic"}, {49 , "Gothic"}, {50 , "Darkwave"},
    {51 , "Techno-Industrial"}, {52 , "Electronic"}, {53 , "Pop-Folk"}, {54 , "Eurodance"}, {55 , "Dream"}, {56 , "Southern Rock"}, {57 , "Comedy"}, {58 , "Cult"}, {59 , "Gangsta"}, {60 , "Top 40"},
    {61 , "Christian Rap"}, {62 , "Pop/Funk"}, {63 , "Jungle"}, {64 , "Native US"}, {65 , "Cabaret"}, {66 , "New Wave"}, {67 , "Psychadelic"}, {68 , "Rave"}, {69 , "Showtunes"}, {70 , "Trailer"},
    {71 , "Lo-Fi"}, {72 , "Tribal"}, {73 , "Acid Punk"}, {74 , "Acid Jazz"}, {75 , "Polka"}, {76 , "Retro"}, {77 , "Musical"}, {78 , "Rock & Roll"}, {79 , "Hard Rock"}, {80 , "Folk"},
    {81 , "Folk-Rock"}, {82 , "National Folk"}, {83 , "Swing"}, {84 , "Fast Fusion"}, {85 , "Bebob"}, {86 , "Latin"}, {87 , "Revival"}, {88 , "Celtic"}, {89 , "Bluegrass"}, {90 , "Avantgarde"},
    {91 , "Gothic Rock"}, {92 , "Progressive Rock"}, {93 , "Psychedelic Rock"}, {94 , "Symphonic Rock"}, {95 , "Slow Rock"}, {96 , "Big Band"}, {97 , "Chorus"}, {98 , "Easy Listening"}, {99 , "Acoustic"},
    {100 , "Humour"}, {101 , "Speech"}, {102 , "Chanson"}, {103 , "Opera"}, {104 , "Chamber Music"}, {105 , "Sonata"}, {106 , "Symphony"}, {107 , "Booty Bass"}, {108 , "Primus"}, {109 , "Porn Groove"},
    {110 , "Satire"}, {111 , "Slow Jam"}, {112 , "Club"}, {113 , "Tango"}, {114 , "Samba"}, {115 , "Folklore"}, {116 , "Ballad"}, {117 , "Power Ballad"}, {118 , "Rhytmic Soul"}, {119 , "Freestyle"}, {120 , "Duet"},
    {121 , "Punk Rock"}, {122 , "Drum Solo"}, {123 , "A capella"}, {124 , "Euro-House"}, {125 , "Dance Hall"}, {126 , "Goa"}, {127 , "Drum & Bass"}, {128 , "Club-House"}, {129 , "Hardcore"}, {130 , "Terror"},
    {131 , "Indie"}, {132 , "BritPop"}, {133 , "Negerpunk"}, {134 , "Polsk Punk"}, {135 , "Beat"}, {136 , "Christian Gangsta"}, {137 , "Heavy Metal"}, {138 , "Black Metal"}, {139 , "Crossover"}, {140 , "Contemporary C"},
    {141 , "Christian Rock"}, {142 , "Merengue"}, {143 , "Salsa"}, {144 , "Thrash Metal"}, {145 , "Anime"}, {146 , "JPop"}, {147 , "SynthPop"}
};
#define GENRE_COUNT ((int)(sizeof(genreList) / sizeof(genreList[0])))

typedef enum {
    AUDIO_TYPE_RAW,
    AUDIO_TYPE_MP3,
    AUDIO_TYPE_WAV,
    AUDIO_TYPE_OGG,
    AUDIO_TYPE_FLAC,
    AUDIO_TYPE_OPUS,
    AUDIO_TYPE_XM,
    AUDIO_TYPE_AT9,
    AUDIO_TYPE_AT3
} AudioType;

typedef struct Audio Audio;

// A connection from a voice or bus to the next one
typedef struct {
    SceNgsHPatch patch;
    SceNgsHVoice to;            // 0 if not connected
} Route;

/*
    Effect busses. They're created the first time they're used, and only connected while they're on:

    sounds [-> own pitch] -> distortion -+-> pitch -> EQ -> compressor -> master
       |-> reverb -----------------------|
       |-> delay ------------------------|
*/
enum {
    FX_REVERB, FX_DELAY, FX_COUNT,      // sounds are sent to these with their own amount, next to the normal sound
    FX_DISTORTION = FX_COUNT, FX_PITCH, FX_EQ, FX_COMPRESSOR, BUS_COUNT // these process everything, in this order
};

typedef struct {
    bool created, enabled;
    SceNgsHRack rack;
    SceNgsHVoice voice;
    Route route;
    void *mem;
    SceUInt32 params[2 * 36];   // last working settings, as records for sceNgsVoiceSetParamsBlock
    SceSize params_size;
} EffectBus;

// A pitch bus that belongs to a single sound
typedef struct {
    SceNgsHVoice voice;
    Route route;
    SceNgsHPatch send[FX_COUNT];
    Audio *owner;
} PitchBus;

typedef struct {
    SceNgsHVoice handle;
    Route route;                 // the normal sound
    SceNgsHPatch send[FX_COUNT]; // to the effect busses, once they're created
    Audio *owner;
    SceUInt64 start_tick;
    bool at9;
} VoiceSlot;

typedef struct {
    int16_t *pcm;
    int frames;
    uint64_t start_frame;
    volatile bool free;
} RingSlot;

struct Audio {
    AudioType type;
    bool loop;
    volatile bool paused;
    volatile bool playing;
    int rate, channels;
    uint64_t total_frames;
    int vol_l, vol_r;
    float pitch;                            // in semitones
    PitchBus *pitch_bus;                    // reserved while pitch isn't 0
    int send[FX_COUNT];                     // how much goes to each effect, 0-100
    float speed;
    SceNgsParamEqFilter eq[SCE_NGS_MAX_EQ_FILTERS];
    SceNgsParamEqFilter filter;
    float fade_from, fade_to, fade_level;   // 0.0-1.0, multiplied with the volume
    int fade_pos, fade_len;                 // in samples at 48 kHz; fading while fade_pos < fade_len
    bool fade_pending;                      // set before play(), starts with it
    bool fade_stop;                         // stop the sound once the fade is done
    float pause_level, pause_step;          // volume while fading in or out of a pause, and its change per update
    bool voice_paused;                      // NGS has really paused it (paused is already true while it fades out)
    VoiceSlot *voice;
    volatile bool dec_busy;
    bool eof;
    uint64_t pos;
    uint64_t stop_frame;
    RingSlot ring[RING_SLOTS];
    union {
        struct {
            SceUID fd;
        } raw;
        struct {
            mpg123_handle *handle;
            mpg123_id3v1 *v1;
            mpg123_id3v2 *v2;
        } mp3;
        struct {
            drwav wav;
        } wav;
        struct {
            OggVorbis_File ogg;
            vorbis_info *info;
        } ogg;
        struct {
            FLAC__StreamDecoder *decoder;
            bool metadata_parsed;
            FLAC__uint32 sampleRate;
            FLAC__uint8 channels;
            FLAC__uint8 bps;
            FLAC__uint64 totalSamples;
            FLAC__int16 *decode_buffer;
            size_t decode_buffer_capacity;
            size_t decode_buffer_offset;
            size_t decode_buffer_samples;
        } flac;
        struct {
            OggOpusFile *opus;
        } opus;
        struct {
            xmp_context ctx;
            struct xmp_frame_info fi;
            struct xmp_module_info mi;
            int time_offset_ms;
            int last_time_ms;
        } xmp;
        struct {
            uint8_t *file;
            const uint8_t *data;
            int data_size;
            SceInt32 config;
            int skip_samples;
            uint64_t seek_sample;
            SceUInt64 play_start;
            SceUInt64 pause_start;
            SceUInt64 paused_total;
        } at9;
    };
};

static struct {
    bool ready;
    SceNgsHSynSystem sys;
    SceNgsHRack master_rack, pcm_rack, at9_rack;
    SceNgsHVoice master;
    void *sys_mem, *master_mem, *pcm_mem, *at9_mem;
    VoiceSlot pcm[NGS_PCM_VOICES];
    VoiceSlot at9[NGS_AT9_VOICES];
    EffectBus fx[BUS_COUNT];
    PitchBus pitch[NGS_PITCH_BUSSES];
    SceNgsHRack pitch_rack;
    void *pitch_mem;
    bool pitch_created;
    SceNgsParamEqFilter eq[SCE_NGS_MAX_EQ_FILTERS]; // global EQ
    bool eq_ready;
    float global_pitch;
    int port;
    SceUID out_thread, dec_thread, dec_sema;
    volatile bool running;
    SceKernelLwMutexWork lock;
    int global_l, global_r;
} ngs = { .port = -1, .out_thread = -1, .dec_thread = -1, .dec_sema = -1, .global_l = 100, .global_r = 100 };

#define NGS_LOCK()   sceKernelLockLwMutex(&ngs.lock, 1, NULL)
#define NGS_UNLOCK() sceKernelUnlockLwMutex(&ngs.lock, 1)

static const char *ngs_strerror(int err){
    switch((unsigned int)err){
        case 0x804A0001: return "NGS error";
        case 0x804A0002: return "invalid parameter";
        case 0x804A0003: return "invalid buffer alignment";
        case 0x804A0004: return "not implemented";
        case 0x804A0005: return "dependency error";
        case 0x804A0006: return "out of assets";
        case 0x804A0007: return "module not available";
        case 0x804A0008: return "resource locked";
        case 0x804A0009: return "parameter out of range";
        case 0x804A000A: return "invalid voice type";
        case 0x804A000B: return "system mismatch";
        case 0x804A000C: return "invalid handle";
        case 0x804A000D: return "size mismatch";
        case 0x804A000E: return "patch not available";
        case 0x804A000F: return "parameter type mismatch";
        case 0x804A0010: return "invalid state";
        case 0x804A0011: return "internal allocation failed";
        case 0x804A0012: return "internal processing error";
        case 0x804A0013: return "invalid buffer";
        default: return "unknown error";
    }
}

static void flac_metadata_callback(const FLAC__StreamDecoder *decoder, const FLAC__StreamMetadata *metadata, void *client_data) {
    Audio *aud = (Audio *)client_data;
    if (metadata->type == FLAC__METADATA_TYPE_STREAMINFO) {
        aud->flac.sampleRate = metadata->data.stream_info.sample_rate;
        aud->flac.channels = metadata->data.stream_info.channels;
        aud->flac.bps = metadata->data.stream_info.bits_per_sample;
        aud->flac.totalSamples = metadata->data.stream_info.total_samples;
        aud->flac.metadata_parsed = true;
    }
}

static FLAC__StreamDecoderWriteStatus flac_write_callback(const FLAC__StreamDecoder *decoder, const FLAC__Frame *frame, const FLAC__int32 * const buffer[], void *client_data) {
    Audio *aud = (Audio *)client_data;
    const size_t samples_in_frame = frame->header.blocksize;
    const size_t total_interleaved_samples = samples_in_frame * aud->flac.channels;

    if (total_interleaved_samples > aud->flac.decode_buffer_capacity) {
        free(aud->flac.decode_buffer);
        aud->flac.decode_buffer = malloc(total_interleaved_samples * sizeof(FLAC__int16));
        if (!aud->flac.decode_buffer) {
            aud->flac.decode_buffer_capacity = 0;
            return FLAC__STREAM_DECODER_WRITE_STATUS_ABORT;
        }
        aud->flac.decode_buffer_capacity = total_interleaved_samples;
    }

    aud->flac.decode_buffer_offset = 0;
    aud->flac.decode_buffer_samples = samples_in_frame;

    FLAC__int16 *out_ptr = aud->flac.decode_buffer;
    for (size_t i = 0; i < samples_in_frame; i++) {
        for (FLAC__uint8 c = 0; c < aud->flac.channels; c++) {
            FLAC__int32 pSample = buffer[c][i];
            if (aud->flac.bps > 16) *out_ptr++ = (FLAC__int16)(pSample >> (aud->flac.bps - 16));
            else *out_ptr++ = (FLAC__int16)(pSample << (16 - aud->flac.bps));
        }
    }
    return FLAC__STREAM_DECODER_WRITE_STATUS_CONTINUE;
}

static void flac_error_callback(const FLAC__StreamDecoder *decoder, FLAC__StreamDecoderErrorStatus status, void *client_data) {
    //sceClibPrintf("FLAC decoding error: %s\n", FLAC__StreamDecoderErrorStatusString[status]);
}

static void mono_to_stereo(int16_t *buf, int n){
    for (int i = n - 1; i >= 0; i--) {
        int16_t s = buf[i];
        buf[i * 2] = s;
        buf[i * 2 + 1] = s;
    }
}

static int codec_read(Audio *aud, int16_t *dst, int max_frames){
    int n = 0;
    switch (aud->type) {
        case AUDIO_TYPE_RAW: {
            int got = sceIoRead(aud->raw.fd, dst, (SceSize)max_frames * 4);
            n = got > 0 ? got / 4 : 0;
            break;
        }
        case AUDIO_TYPE_MP3: {
            size_t done = 0;
            int bpf = aud->channels * 2;
            int err;
            do {
                err = mpg123_read(aud->mp3.handle, (unsigned char *)dst, (size_t)max_frames * bpf, &done);
            } while (err == MPG123_NEW_FORMAT && done == 0);
            if (err != MPG123_OK && err != MPG123_DONE && done == 0) return 0;
            n = (int)(done / bpf);
            break;
        }
        case AUDIO_TYPE_WAV: {
            n = (int)drwav_read_pcm_frames_s16(&aud->wav.wav, (drwav_uint64)max_frames, dst);
            break;
        }
        case AUDIO_TYPE_OGG: {
            int bpf = aud->channels * 2;
            for (;;) {
                int section;
                long ret = ov_read(&aud->ogg.ogg, (char *)dst, max_frames * bpf, 0, 2, 1, &section);
                if (ret == OV_HOLE) continue; // recoverable gap in the data
                if (ret <= 0) return 0;
                n = (int)(ret / bpf);
                break;
            }
            break;
        }
        case AUDIO_TYPE_FLAC: {
            int ch = aud->flac.channels;
            while (n < max_frames) {
                size_t avail = aud->flac.decode_buffer_samples - aud->flac.decode_buffer_offset;
                if (avail == 0) {
                    if (FLAC__stream_decoder_get_state(aud->flac.decoder) == FLAC__STREAM_DECODER_END_OF_STREAM) break;
                    if (!FLAC__stream_decoder_process_single(aud->flac.decoder)) break;
                    if (aud->flac.decode_buffer_samples == aud->flac.decode_buffer_offset &&
                        FLAC__stream_decoder_get_state(aud->flac.decoder) == FLAC__STREAM_DECODER_END_OF_STREAM) break;
                    continue;
                }
                size_t copy = (size_t)(max_frames - n);
                if (copy > avail) copy = avail;
                memcpy(dst + n * ch, aud->flac.decode_buffer + aud->flac.decode_buffer_offset * ch, copy * ch * sizeof(int16_t));
                aud->flac.decode_buffer_offset += copy;
                n += (int)copy;
            }
            break;
        }
        case AUDIO_TYPE_OPUS: {
            for (;;) {
                int ret = op_read_stereo(aud->opus.opus, dst, max_frames * 2); // always stereo, always 48 kHz
                if (ret == OP_HOLE) continue;
                if (ret <= 0) return 0;
                return ret;
            }
        }
        case AUDIO_TYPE_XM: {
            // loop count: 0 = loop forever, 1 = stop after playing once
            if (xmp_play_buffer(aud->xmp.ctx, dst, max_frames * 4, !aud->loop) != 0) return 0;
            return max_frames;
        }
        default:
            return 0;
    }
    if (aud->channels == 1 && n > 0) mono_to_stereo(dst, n);
    return n;
}

static bool codec_seek(Audio *aud, uint64_t frame){
    switch (aud->type) {
        case AUDIO_TYPE_RAW:
            return sceIoLseek(aud->raw.fd, (SceOff)(frame * 4), SCE_SEEK_SET) >= 0;
        case AUDIO_TYPE_MP3:
            return mpg123_seek(aud->mp3.handle, (off_t)frame, SEEK_SET) >= 0;
        case AUDIO_TYPE_WAV:
            return drwav_seek_to_pcm_frame(&aud->wav.wav, frame);
        case AUDIO_TYPE_OGG:
            return ov_pcm_seek(&aud->ogg.ogg, (ogg_int64_t)frame) == 0;
        case AUDIO_TYPE_FLAC:
            aud->flac.decode_buffer_offset = aud->flac.decode_buffer_samples = 0;
            if (FLAC__stream_decoder_seek_absolute(aud->flac.decoder, frame)) return true;
            // a failed seek leaves the decoder in SEEK_ERROR; flush and try once more
            FLAC__stream_decoder_flush(aud->flac.decoder);
            aud->flac.decode_buffer_offset = aud->flac.decode_buffer_samples = 0;
            return FLAC__stream_decoder_seek_absolute(aud->flac.decoder, frame);
        case AUDIO_TYPE_OPUS:
            return op_pcm_seek(aud->opus.opus, (ogg_int64_t)frame) == 0;
        case AUDIO_TYPE_XM:
            if (frame == 0) {
                // restart the player, so a sound that already ended can play again
                aud->xmp.time_offset_ms = 0;
                aud->xmp.last_time_ms = 0;
                xmp_end_player(aud->xmp.ctx);
                return xmp_start_player(aud->xmp.ctx, NGS_SAMPLE_RATE, 0) == 0;
            }
        {
            int target_ms = (int)(frame * 1000 / NGS_SAMPLE_RATE);
            if (xmp_seek_time(aud->xmp.ctx, target_ms) < 0) return false;
            xmp_play_frame(aud->xmp.ctx);
            struct xmp_frame_info fi;
            xmp_get_frame_info(aud->xmp.ctx, &fi);
            int rows = 0;
            double row_ms = (double)fi.speed * fi.frame_time / 1000.0;
            if (row_ms > 0 && target_ms > fi.time) {
                rows = (int)((target_ms - fi.time) / row_ms);
                if (fi.row + rows > fi.num_rows - 1) rows = fi.num_rows - 1 - fi.row;
                if (rows < 0) rows = 0;
                if (rows > 0) xmp_set_row(aud->xmp.ctx, fi.row + rows);
            }
            aud->xmp.time_offset_ms = (int)(rows * row_ms);
            aud->xmp.last_time_ms = fi.time;
            return true;
        }
        default:
            return false;
    }
}

static void codec_close(Audio *aud){
    switch (aud->type) {
        case AUDIO_TYPE_RAW:
            if (aud->raw.fd > 0) sceIoClose(aud->raw.fd);
            break;
        case AUDIO_TYPE_MP3:
            if (aud->mp3.handle) mpg123_close(aud->mp3.handle), mpg123_delete(aud->mp3.handle);
            break;
        case AUDIO_TYPE_WAV:
            drwav_uninit(&aud->wav.wav);
            break;
        case AUDIO_TYPE_FLAC:
            if (aud->flac.decoder) FLAC__stream_decoder_finish(aud->flac.decoder), FLAC__stream_decoder_delete(aud->flac.decoder);
            free(aud->flac.decode_buffer);
            break;
        case AUDIO_TYPE_OGG:
            ov_clear(&aud->ogg.ogg);
            break;
        case AUDIO_TYPE_OPUS:
            if (aud->opus.opus) op_free(aud->opus.opus);
            break;
        case AUDIO_TYPE_XM:
            xmp_end_player(aud->xmp.ctx);
            xmp_release_module(aud->xmp.ctx);
            xmp_free_context(aud->xmp.ctx);
            break;
        case AUDIO_TYPE_AT9:
            free(aud->at9.file);
            break;
        default: break;
    }
    for (int i = 0; i < RING_SLOTS; i++) {
        free(aud->ring[i].pcm);
        aud->ring[i].pcm = NULL;
    }
}

static int stream_fill(Audio *aud, RingSlot *slot){
    slot->start_frame = aud->pos;
    if (aud->type == AUDIO_TYPE_XM) {
        struct xmp_frame_info fi;
        xmp_get_frame_info(aud->xmp.ctx, &fi);
        if (fi.time < aud->xmp.last_time_ms) aud->xmp.time_offset_ms = 0;
        aud->xmp.last_time_ms = fi.time;
        slot->start_frame = (uint64_t)(fi.time + aud->xmp.time_offset_ms) * NGS_SAMPLE_RATE / 1000;
    }
    int total = 0;
    bool rewound = false;
    while (total < SLOT_FRAMES) {
        int n = codec_read(aud, slot->pcm + total * 2, SLOT_FRAMES - total);
        if (n > 0) {
            total += n;
            aud->pos += n;
            rewound = false;
            continue;
        }
        if (aud->loop && !rewound && aud->type != AUDIO_TYPE_XM && codec_seek(aud, 0)) {
            aud->pos = 0;
            rewound = true;
            continue;
        }
        aud->eof = true;
        break;
    }
    if (total == 0) {
        memset(slot->pcm, 0, NGS_GRANULARITY * 4);
        total = NGS_GRANULARITY;
    }
    slot->frames = total;
    return total;
}

static uint32_t rd32(const uint8_t *p){ return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
static uint16_t rd16(const uint8_t *p){ return p[0] | (p[1] << 8); }

static const uint8_t at9_guid[16] = { 0xD2, 0x42, 0xE1, 0x47, 0xBA, 0x36, 0x8D, 0x4D, 0x88, 0xFC, 0x61, 0x65, 0x4F, 0x8C, 0x83, 0x6C };

static const char *at9_parse(Audio *aud, size_t size){
    const uint8_t *f = aud->at9.file;
    if (size < 12 || memcmp(f, "RIFF", 4) || memcmp(f + 8, "WAVE", 4)) return "not a RIFF/WAVE file";
    bool have_fmt = false, have_fact = false;
    size_t off = 12;
    while (off + 8 <= size) {
        const uint8_t *ck = f + off;
        uint32_t len = rd32(ck + 4);
        const uint8_t *d = ck + 8;
        if (off + 8 + len > size) len = (uint32_t)(size - off - 8);
        if (!memcmp(ck, "fmt ", 4)) {
            if (len < 52 || rd16(d) != 0xFFFE || memcmp(d + 24, at9_guid, 16)) return "not an ATRAC9 file";
            aud->channels = rd16(d + 2);
            aud->rate = (int)rd32(d + 4);
            memcpy(&aud->at9.config, d + 44, 4); // keep the file's byte order
            have_fmt = true;
        } else if (!memcmp(ck, "fact", 4)) {
            if (len >= 4) aud->total_frames = rd32(d);
            if (len >= 12) aud->at9.skip_samples = (int)rd32(d + 8);
            else if (len >= 8) aud->at9.skip_samples = (int)rd32(d + 4);
            have_fact = true;
        } else if (!memcmp(ck, "data", 4)) {
            aud->at9.data = d;
            aud->at9.data_size = (int)len;
        }
        off += 8 + len + (len & 1);
    }
    if (!have_fmt) return "missing fmt chunk";
    if (!have_fact || aud->total_frames == 0) return "missing fact chunk";
    if (!aud->at9.data) return "missing data chunk";
    if (aud->channels < 1 || aud->channels > 2) return "only mono and stereo ATRAC9 files are supported";
    return NULL;
}

static void apply_volume(Audio *aud){
    if (!aud->voice) return;
    SceNgsVolumeMatrix m;
    memset(&m, 0, sizeof(m));
    m.matrix[0][0] = (aud->vol_l / 100.0f) * (ngs.global_l / 100.0f) * aud->fade_level * aud->pause_level;
    m.matrix[1][1] = (aud->vol_r / 100.0f) * (ngs.global_r / 100.0f) * aud->fade_level * aud->pause_level;
    sceNgsVoicePatchSetVolumesMatrix(aud->voice->route.patch, &m);
    PitchBus *pb = aud->pitch_bus;
    for (int i = 0; i < FX_COUNT; i++) {
        if (!ngs.fx[i].created) continue;
        float amount = ngs.fx[i].enabled ? aud->send[i] / 100.0f : 0;
        SceNgsVolumeMatrix sm;
        memset(&sm, 0, sizeof(sm));
        if (pb) { // the effect gets the pitched sound from the pitch bus, which already has the volume applied
            sceNgsVoicePatchSetVolumesMatrix(aud->voice->send[i], &sm);
            sm.matrix[0][0] = sm.matrix[1][1] = amount;
            sceNgsVoicePatchSetVolumesMatrix(pb->send[i], &sm);
        } else {
            sm.matrix[0][0] = m.matrix[0][0] * amount;
            sm.matrix[1][1] = m.matrix[1][1] * amount;
            sceNgsVoicePatchSetVolumesMatrix(aud->voice->send[i], &sm);
        }
    }
}

static uint64_t voice_elapsed_frames(Audio *aud){
    VoiceSlot *v = aud->voice;
    if (v->at9) {
        SceUInt64 now = aud->at9.pause_start ? aud->at9.pause_start : sceKernelGetProcessTimeWide();
        SceUInt64 played = now - aud->at9.play_start - aud->at9.paused_total;
        return aud->at9.seek_sample + (uint64_t)((double)played * aud->rate * aud->speed / 1000000.0);
    }
    SceNgsPlayerStates st;
    if (sceNgsVoiceGetStateData(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER, &st, sizeof(st)) < 0 ||
        st.nCurrentBuffer < 0 || st.nCurrentBuffer >= RING_SLOTS) return aud->stop_frame;
    return aud->ring[st.nCurrentBuffer].start_frame + (uint64_t)(st.nCurrentBytePositionInBuffer / 4);
}

static uint64_t wrap_frames(Audio *aud, uint64_t frames){
    if (aud->total_frames > 0 && frames > aud->total_frames)
        frames = aud->loop ? frames % aud->total_frames : aud->total_frames;
    return frames;
}

static void reset_pause(Audio *aud){
    aud->pause_level = 1.0f;
    aud->pause_step = 0;
    aud->voice_paused = false;
}

static void voice_release(Audio *aud){
    VoiceSlot *v = aud->voice;
    if (!v) return;
    aud->stop_frame = wrap_frames(aud, voice_elapsed_frames(aud));
    sceNgsVoiceKill(v->handle);
    v->owner = NULL;
    aud->voice = NULL;
    aud->playing = false;
    aud->paused = false;
    aud->fade_stop = false;
    reset_pause(aud);
}

/*
    Per-sound effects. Everything here must be called with NGS_LOCK held.
    The settings live in the Audio, because voices are shared and get reset for every sound.
*/

// What NGS said about the last rejected parameters, for error messages
static char ngs_range_msg[128];

// A filter that's off still needs values that NGS accepts: zeros are "out of range".
static void filter_off(SceNgsParamEqFilter *f){
    f->eFilterMode = SCE_NGS_FILTER_MODE_OFF;
    f->fFrequency = 1000.0f;
    f->fResonance = 0.707f;
    f->fGain = 0.0f;
}

// Asks NGS which value it rejected, and in which range it has to be.
static void read_range_msg(SceNgsHVoice voice, SceUInt32 module, int error){
    memset(ngs_range_msg, 0, sizeof(ngs_range_msg));
    sceNgsVoiceGetParamsOutOfRange(voice, module, ngs_range_msg);
    ngs_range_msg[sizeof(ngs_range_msg) - 1] = '\0';
    sceClibPrintf("NGS module %u rejected its parameters: 0x%08X %s\n", module, error, ngs_range_msg);
}

// Writes a whole parameter struct (which must start with its SceNgsParamsDescriptor) to a module of a voice.
// This has to be done with a block for all channels: sceNgsVoiceLockParams only changes the left one.
static int set_module_params(SceNgsHVoice voice, SceUInt32 module, void *params, SceSize size){
    SceUInt32 block[36];
    SceNgsModuleParamHeader head = { module, -1 };
    if (sizeof(head) + size > sizeof(block)) return (int)0x804A000D; // size mismatch
    ((SceNgsParamsDescriptor *)params)->size = size;
    memcpy(block, &head, sizeof(head));
    memcpy((char *)block + sizeof(head), params, size);
    int ret = sceNgsVoiceSetParamsBlock(voice, (SceNgsModuleParamHeader *)block, sizeof(head) + size, NULL);
    if (ret < 0) read_range_msg(voice, module, ret);
    return ret;
}

static int apply_eq(Audio *aud){
    if (!aud->voice) return 0;
    SceNgsParamEqParams p;
    memset(&p, 0, sizeof(p));
    p.desc.id = SCE_NGS_PARAM_EQ_STRUCT_ID;
    memcpy(p.filter, aud->eq, sizeof(p.filter));
    return set_module_params(aud->voice->handle, SCE_NGS_SIMPLE_VOICE_EQ, &p, sizeof(p));
}

static int apply_filter(Audio *aud){
    if (!aud->voice) return 0;
    SceNgsFilterParams p;
    memset(&p, 0, sizeof(p));
    p.desc.id = SCE_NGS_FILTER_PARAMS_STRUCT_ID;
    p.eFilterMode = aud->filter.eFilterMode;
    p.fFrequency = aud->filter.fFrequency;
    p.fResonance = aud->filter.fResonance;
    p.fGain = aud->filter.fGain;
    int ret = set_module_params(aud->voice->handle, SCE_NGS_SIMPLE_VOICE_SEND_1_FILTER, &p, sizeof(p));
    if (ret < 0) return ret;
    return set_module_params(aud->voice->handle, SCE_NGS_SIMPLE_VOICE_SEND_2_FILTER, &p, sizeof(p)); // what goes to the effects
}

static int set_pause_fade(Audio *aud, SceUInt32 in, SceUInt32 out){
    if (!aud->voice) return 0;
    SceNgsPauserParams p;
    memset(&p, 0, sizeof(p));
    p.desc.id = SCE_NGS_PAUSER_PARAMS_STRUCT_ID;
    p.uPauseLeadIn = in;
    p.uPauseLeadOut = out;
    return set_module_params(aud->voice->handle, SCE_NGS_SIMPLE_VOICE_PAUSER, &p, sizeof(p));
}

// Changes the speed of a playing sound. Only that field is touched, the buffers keep playing.
static int apply_speed(Audio *aud, float speed){
    VoiceSlot *v = aud->voice;
    if (!v) return 0;
    SceNgsBufferInfo bi;
    int ret = sceNgsVoiceLockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER,
        v->at9 ? SCE_NGS_AT9_PARAMS_STRUCT_ID : SCE_NGS_PLAYER_PARAMS_STRUCT_ID, &bi);
    if (ret < 0) return ret;
    SceFloat32 *scalar = v->at9 ? &((SceNgsAT9Params *)bi.data)->fPlaybackScalar : &((SceNgsPlayerParams *)bi.data)->fPlaybackScalar;
    SceFloat32 old = *scalar;
    *scalar = speed;
    ret = sceNgsVoiceUnlockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER);
    if (ret < 0 && sceNgsVoiceLockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER,
            v->at9 ? SCE_NGS_AT9_PARAMS_STRUCT_ID : SCE_NGS_PLAYER_PARAMS_STRUCT_ID, &bi) >= 0) {
        *scalar = old; // refused: put the working value back
        sceNgsVoiceUnlockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER);
    }
    return ret;
}

static void fade_start(Audio *aud, float from, float to, float seconds){
    if (seconds > 3600) seconds = 3600;
    aud->fade_from = from;
    aud->fade_to = to;
    aud->fade_pos = 0;
    aud->fade_len = (int)(seconds * NGS_SAMPLE_RATE);
    aud->fade_level = aud->fade_len > 0 ? from : to;
    apply_volume(aud);
}

// Really pauses or resumes a voice. The clock for AT9's elapsed() stops with it.
static void voice_pause(Audio *aud){
    if (aud->voice_paused) return;
    sceNgsVoicePause(aud->voice->handle);
    aud->voice_paused = true;
    if (aud->type == AUDIO_TYPE_AT9) aud->at9.pause_start = sceKernelGetProcessTimeWide();
}

static void voice_resume(Audio *aud){
    if (!aud->voice_paused) return;
    sceNgsVoiceResume(aud->voice->handle);
    aud->voice_paused = false;
    if (aud->type == AUDIO_TYPE_AT9 && aud->at9.pause_start) {
        aud->at9.paused_total += sceKernelGetProcessTimeWide() - aud->at9.pause_start;
        aud->at9.pause_start = 0;
    }
}

// Moves a sound's fade forward by one update. Called by the output thread.
static void fade_step(Audio *aud){
    if (aud->voice_paused) return;
    if (aud->pause_step != 0) {
        aud->pause_level += aud->pause_step;
        if (aud->pause_level <= 0 || aud->pause_level >= 1) {
            aud->pause_level = aud->pause_step < 0 ? 0 : 1;
            aud->pause_step = 0;
        }
        apply_volume(aud);
    } else if (aud->paused) { // the silent end of the pause fade has already been played
        voice_pause(aud);
        return;
    }
    if (aud->fade_pos >= aud->fade_len) {
        if (aud->fade_stop) voice_release(aud); // the silent end of the fade has already been played
        return;
    }
    aud->fade_pos += NGS_GRANULARITY;
    if (aud->fade_pos >= aud->fade_len) aud->fade_level = aud->fade_to;
    else aud->fade_level = aud->fade_from + (aud->fade_to - aud->fade_from) * ((float)aud->fade_pos / aud->fade_len);
    apply_volume(aud);
}

// Fades a sound out and stops it afterwards, or stops it right away if there's nothing to fade.
static void stop_fading(Audio *aud, float seconds){
    if (!aud->voice) return;
    if (seconds <= 0 || aud->paused) { voice_release(aud); return; }
    fade_start(aud, aud->fade_level, 0, seconds);
    aud->fade_stop = true;
}

static void wait_decoder(Audio *aud){
    while (aud->dec_busy) {
        NGS_UNLOCK();
        sceKernelDelayThread(500);
        NGS_LOCK();
    }
}

static VoiceSlot *voice_acquire(bool at9){
    VoiceSlot *pool = at9 ? ngs.at9 : ngs.pcm;
    int count = at9 ? NGS_AT9_VOICES : NGS_PCM_VOICES;
    VoiceSlot *oldest = NULL;
    for (int i = 0; i < count; i++) {
        if (!pool[i].owner) return &pool[i];
        if (!oldest || pool[i].start_tick < oldest->start_tick) oldest = &pool[i];
    }
    voice_release(oldest->owner);
    return oldest;
}

static void player_callback(const SceNgsCallbackInfo *info){
    VoiceSlot *v = (VoiceSlot *)info->user_data;
    Audio *aud = v->owner;
    if (!aud) return;
    if (info->callback_reason == SCE_NGS_PLAYER_SWAPPED_BUFFER) {
        int i = (int)info->callback_reason2; // the buffer that just finished
        if (i >= 0 && i < RING_SLOTS && !aud->eof) {
            aud->ring[i].free = true;
            sceKernelSignalSema(ngs.dec_sema, 1);
        }
    }
}

static void finished_callback(const SceNgsCallbackInfo *info){
    VoiceSlot *v = (VoiceSlot *)info->user_data;
    Audio *aud = v->owner;
    if (!aud) return;
    SceNgsVoiceInfo vi;
    if (sceNgsVoiceGetInfo(v->handle, &vi) == 0 && (vi.voice_state & (SCE_NGS_VOICE_STATE_ACTIVE | SCE_NGS_VOICE_STATE_PENDING)))
        return;
    aud->stop_frame = aud->total_frames;
    v->owner = NULL;
    aud->voice = NULL;
    aud->playing = false;
    aud->paused = false;
    aud->fade_stop = false;
    reset_pause(aud);
}

static int16_t ngs_out_buf[2][NGS_GRANULARITY * 2] __attribute__((aligned(64)));

static int ngs_output_thread(SceSize args, void *argp){
    int cur = 0;
    while (ngs.running) {
        NGS_LOCK();
        for (int i = 0; i < NGS_PCM_VOICES; i++) if (ngs.pcm[i].owner) fade_step(ngs.pcm[i].owner);
        for (int i = 0; i < NGS_AT9_VOICES; i++) if (ngs.at9[i].owner) fade_step(ngs.at9[i].owner);
        sceNgsSystemUpdate(ngs.sys); // also runs the player/finished callbacks
        sceNgsVoiceGetStateData(ngs.master, SCE_NGS_MASTER_BUSS_OUTPUT_MODULE, ngs_out_buf[cur], sizeof(ngs_out_buf[cur]));
        NGS_UNLOCK();
        sceAudioOutOutput(ngs.port, ngs_out_buf[cur]); // blocks until the port can take more
        cur ^= 1;
    }
    sceAudioOutOutput(ngs.port, NULL); // wait for the last buffer to finish
    return sceKernelExitThread(0);
}

// Refills the ring slots that NGS has finished with, for every playing stream.
static int ngs_decoder_thread(SceSize args, void *argp){
    while (ngs.running) {
        SceUInt timeout = 100000;
        sceKernelWaitSema(ngs.dec_sema, 1, &timeout);
        bool did_work = true;
        while (did_work && ngs.running) {
            did_work = false;
            for (int n = 0; n < NGS_PCM_VOICES && ngs.running; n++) {
                NGS_LOCK();
                VoiceSlot *v = &ngs.pcm[n];
                Audio *aud = v->owner;
                int i = -1;
                if (aud && !aud->eof) {
                    for (int k = 0; k < RING_SLOTS; k++)
                        if (aud->ring[k].free) { i = k; break; }
                }
                if (i < 0) { NGS_UNLOCK(); continue; }
                aud->dec_busy = true; // from here, only this thread touches aud's decoder
                NGS_UNLOCK();

                int frames = stream_fill(aud, &aud->ring[i]); // decode without holding the lock

                NGS_LOCK();
                aud->dec_busy = false;
                if (aud->voice == v) { // still playing on the same voice: hand the slot back to NGS
                    SceNgsBufferInfo bi;
                    if (sceNgsVoiceLockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER, SCE_NGS_PLAYER_PARAMS_STRUCT_ID, &bi) >= 0) {
                        SceNgsPlayerParams *p = (SceNgsPlayerParams *)bi.data;
                        p->buffs[i].nNumBytes = frames * 4;
                        p->buffs[i].nNextBuff = aud->eof ? SCE_NGS_PLAYER_NO_NEXT_BUFFER : (SceInt16)((i + 1) % RING_SLOTS);
                        sceNgsVoiceUnlockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER);
                    }
                    aud->ring[i].free = false;
                }
                NGS_UNLOCK();
                did_work = true;
            }
        }
    }
    return sceKernelExitThread(0);
}

static void ngs_free_all(void){
    if (ngs.at9_rack) { sceNgsRackRelease(ngs.at9_rack, NULL); ngs.at9_rack = 0; }
    if (ngs.pcm_rack) { sceNgsRackRelease(ngs.pcm_rack, NULL); ngs.pcm_rack = 0; }
    if (ngs.pitch_rack) { sceNgsRackRelease(ngs.pitch_rack, NULL); ngs.pitch_rack = 0; }
    for (int i = 0; i < BUS_COUNT; i++) if (ngs.fx[i].rack) sceNgsRackRelease(ngs.fx[i].rack, NULL);
    if (ngs.master_rack) { sceNgsRackRelease(ngs.master_rack, NULL); ngs.master_rack = 0; }
    if (ngs.sys) { sceNgsSystemRelease(ngs.sys); ngs.sys = 0; }
    free(ngs.at9_mem); free(ngs.pcm_mem); free(ngs.master_mem); free(ngs.sys_mem);
    ngs.at9_mem = ngs.pcm_mem = ngs.master_mem = ngs.sys_mem = NULL;
    for (int i = 0; i < BUS_COUNT; i++) free(ngs.fx[i].mem);
    memset(ngs.fx, 0, sizeof(ngs.fx));
    free(ngs.pitch_mem);
    ngs.pitch_mem = NULL;
    memset(ngs.pitch, 0, sizeof(ngs.pitch));
    ngs.pitch_created = false;
    if (ngs.port >= 0) { sceAudioOutReleasePort(ngs.port); ngs.port = -1; }
    if (ngs.dec_sema >= 0) { sceKernelDeleteSema(ngs.dec_sema); ngs.dec_sema = -1; }
}

static int ngs_rack_init(const SceNgsVoiceDefinition *def, int voices, int max_patches_in, int patches_out, void **mem, SceNgsHRack *rack){
    SceNgsRackDescription desc;
    memset(&desc, 0, sizeof(desc));
    desc.voice_definition = def;
    desc.voice_count = voices;
    desc.channels_per_voice = 2;
    desc.max_patches_per_input = max_patches_in;
    desc.patches_per_output = patches_out;

    SceSize size;
    int ret = sceNgsRackGetRequiredMemorySize(ngs.sys, &desc, &size);
    if (ret < 0) return ret;
    *mem = memalign(16, size);
    if (!*mem) return SCE_NGS_ERROR_INTERNAL_ALLOC;
    SceNgsBufferInfo buf = { *mem, size };
    return sceNgsRackInit(ngs.sys, &buf, &desc, rack);
}

// most connections a bus can get: every sound, every effect, and spare ones for changing connections
#define BUS_INPUTS (NGS_PCM_VOICES + NGS_AT9_VOICES + BUS_COUNT + NGS_PITCH_BUSSES + 4)

static int ngs_connect(SceNgsHVoice from, int output, SceNgsHVoice to, SceNgsHPatch *handle){
    SceNgsPatchSetupInfo patch;
    memset(&patch, 0, sizeof(patch));
    patch.source_voice = from;
    patch.source_output_index = output;
    patch.source_output_sub_index = -1;
    patch.destination_voice = to;
    patch.destination_input_index = 0;
    return sceNgsPatchCreateRouting(&patch, handle);
}

static int ngs_voice_pool_init(VoiceSlot *pool, int count, SceNgsHRack rack, bool at9){
    for (int i = 0; i < count; i++) {
        int ret = sceNgsRackGetVoiceHandle(rack, i, &pool[i].handle);
        if (ret < 0) return ret;
        ret = sceNgsVoiceInit(pool[i].handle, NULL, SCE_NGS_VOICE_INIT_ALL);
        if (ret < 0) return ret;
        ret = ngs_connect(pool[i].handle, 0, ngs.master, &pool[i].route.patch);
        if (ret < 0) return ret;
        pool[i].route.to = ngs.master;
        pool[i].owner = NULL;
        pool[i].at9 = at9;
    }
    return 0;
}

static int ngs_init(void){
    if (ngs.ready) return 0;
    int ret;

    SceNgsSystemInitParams sp;
    memset(&sp, 0, sizeof(sp));
    sp.max_racks = 3 + BUS_COUNT + 1;
    sp.max_voices = 1 + NGS_PCM_VOICES + NGS_AT9_VOICES + BUS_COUNT + NGS_PITCH_BUSSES;
    sp.granularity = NGS_GRANULARITY;
    sp.sample_rate = NGS_SAMPLE_RATE;
    sp.reserved = 16; // nMaxModules in the SCE SDK; ignored on FW 3.60, but must not be negative

    SceSize size;
    if ((ret = sceNgsSystemGetRequiredMemorySize(&sp, &size)) < 0) goto fail;
    if (!(ngs.sys_mem = memalign(16, size))) { ret = SCE_NGS_ERROR_INTERNAL_ALLOC; goto fail; }
    if ((ret = sceNgsSystemInit(ngs.sys_mem, size, &sp, &ngs.sys)) < 0) goto fail;

    // master buss: one voice, every playing voice patches into its input
    if ((ret = ngs_rack_init(sceNgsVoiceDefGetMasterBuss(), 1, BUS_INPUTS, 0, &ngs.master_mem, &ngs.master_rack)) < 0) goto fail;
    if ((ret = sceNgsRackGetVoiceHandle(ngs.master_rack, 0, &ngs.master)) < 0) goto fail;
    if ((ret = sceNgsVoiceInit(ngs.master, NULL, SCE_NGS_VOICE_INIT_ALL)) < 0) goto fail;
    if ((ret = sceNgsVoicePlay(ngs.master)) < 0) goto fail;

    if ((ret = ngs_rack_init(sceNgsVoiceDefGetSimpleVoice(), NGS_PCM_VOICES, 0, FX_COUNT, &ngs.pcm_mem, &ngs.pcm_rack)) < 0) goto fail;
    if ((ret = ngs_voice_pool_init(ngs.pcm, NGS_PCM_VOICES, ngs.pcm_rack, false)) < 0) goto fail;
    if ((ret = ngs_rack_init(sceNgsVoiceDefGetSimpleAtrac9Voice(), NGS_AT9_VOICES, 0, FX_COUNT, &ngs.at9_mem, &ngs.at9_rack)) < 0) goto fail;
    if ((ret = ngs_voice_pool_init(ngs.at9, NGS_AT9_VOICES, ngs.at9_rack, true)) < 0) goto fail;

    if ((ret = sceAudioOutOpenPort(NGS_PORT_TYPE, NGS_GRANULARITY, NGS_SAMPLE_RATE, SCE_AUDIO_OUT_MODE_STEREO)) < 0) goto fail;
    ngs.port = ret;
    int vol[2] = { SCE_AUDIO_OUT_MAX_VOL, SCE_AUDIO_OUT_MAX_VOL };
    sceAudioOutSetVolume(ngs.port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vol);

    if ((ret = sceKernelCreateSema("LifeLua NGS Decoder Sema", 0, 0, 1000, NULL)) < 0) goto fail;
    ngs.dec_sema = ret;
    sceKernelCreateLwMutex(&ngs.lock, "LifeLua NGS Mutex", 0, 0, NULL);

    ngs.running = true;
    ngs.out_thread = sceKernelCreateThread("LifeLua NGS Output", ngs_output_thread, 65, 0x4000, 0, 0, NULL);
    ngs.dec_thread = sceKernelCreateThread("LifeLua NGS Decoder", ngs_decoder_thread, 100, 0x40000, 0, 0, NULL);
    if (ngs.out_thread < 0 || ngs.dec_thread < 0) {
        ret = ngs.out_thread < 0 ? ngs.out_thread : ngs.dec_thread;
        ngs.running = false;
        if (ngs.out_thread >= 0) sceKernelDeleteThread(ngs.out_thread);
        if (ngs.dec_thread >= 0) sceKernelDeleteThread(ngs.dec_thread);
        ngs.out_thread = ngs.dec_thread = -1;
        sceKernelDeleteLwMutex(&ngs.lock);
        goto fail;
    }
    sceKernelStartThread(ngs.out_thread, 0, NULL);
    sceKernelStartThread(ngs.dec_thread, 0, NULL);
    ngs.ready = true;
    return 0;

fail:
    ngs_free_all();
    return ret;
}

static void refresh_volumes(void){
    for (int i = 0; i < NGS_PCM_VOICES; i++) if (ngs.pcm[i].owner) apply_volume(ngs.pcm[i].owner);
    for (int i = 0; i < NGS_AT9_VOICES; i++) if (ngs.at9[i].owner) apply_volume(ngs.at9[i].owner);
}

static int set_patch_volume(SceNgsHPatch patch, float volume){
    SceNgsVolumeMatrix m;
    memset(&m, 0, sizeof(m));
    m.matrix[0][0] = m.matrix[1][1] = volume;
    return sceNgsVoicePatchSetVolumesMatrix(patch, &m);
}

// Connects something to another destination. The old connection stays if it fails.
static int reroute(Route *r, SceNgsHVoice from, SceNgsHVoice to, float volume){
    if (r->to != to) {
        SceNgsHPatch patch;
        int ret = ngs_connect(from, 0, to, &patch);
        if (ret < 0) return ret;
        set_patch_volume(patch, 0);
        if (r->to) sceNgsPatchRemoveRouting(r->patch);
        r->patch = patch;
        r->to = to;
    }
    if (set_patch_volume(r->patch, volume) < 0 && volume > 1) set_patch_volume(r->patch, 1);
    return 0;
}

// The first effect that is on, starting from the given one, or the master
static SceNgsHVoice next_bus(int from){
    for (int i = from; i < BUS_COUNT; i++) if (ngs.fx[i].created && ngs.fx[i].enabled) return ngs.fx[i].voice;
    return ngs.master;
}

// Connects a sound's voice to its own pitch bus or to the effects. Its volume has to be set with apply_volume() afterwards.
static int route_voice(VoiceSlot *v){
    PitchBus *pb = v->owner ? v->owner->pitch_bus : NULL;
    return reroute(&v->route, v->handle, pb ? pb->voice : next_bus(FX_DISTORTION), 0);
}

// Updates all the connections after an effect was turned on or off. Needs NGS_LOCK.
static int route_all(void){
    int err = 0, ret;
    for (int i = 0; i < BUS_COUNT; i++) {
        EffectBus *fx = &ngs.fx[i];
        if (!fx->created) continue;
        float volume = i < FX_COUNT && !fx->enabled ? 0 : i == FX_PITCH ? NGS_PITCH_GAIN : 1;
        if ((ret = reroute(&fx->route, fx->voice, next_bus(i < FX_COUNT ? FX_PITCH : i + 1), volume)) < 0) err = ret;
    }
    for (int i = 0; ngs.pitch_created && i < NGS_PITCH_BUSSES; i++)
        if ((ret = reroute(&ngs.pitch[i].route, ngs.pitch[i].voice, next_bus(FX_DISTORTION), NGS_PITCH_GAIN)) < 0) err = ret;
    for (int i = 0; i < NGS_PCM_VOICES; i++) if ((ret = route_voice(&ngs.pcm[i])) < 0) err = ret;
    for (int i = 0; i < NGS_AT9_VOICES; i++) if ((ret = route_voice(&ngs.at9[i])) < 0) err = ret;
    refresh_volumes();
    return err;
}

static const SceNgsVoiceDefinition *bus_definition(int i){
    switch (i) {
        case FX_REVERB: return sceNgsVoiceDefGetReverbBuss();
        case FX_DELAY: return sceNgsVoiceDefGetDelayBuss();
        case FX_DISTORTION: return sceNgsVoiceDefGetDistortionBuss();
        case FX_PITCH: return sceNgsVoiceDefGetPitchShiftBuss();
        case FX_EQ: return sceNgsVoiceDefGetEqBuss();
        default: return sceNgsVoiceDefGetCompressorBuss();
    }
}

static int connect_send(SceNgsHVoice from, int output, int fx, SceNgsHPatch *patch){
    int ret = ngs_connect(from, output, ngs.fx[fx].voice, patch);
    if (ret >= 0) set_patch_volume(*patch, 0);
    return ret;
}

// Creates an effect's bus the first time it's used, because it needs its own memory. Needs NGS_LOCK.
static int fx_create(int i){
    EffectBus *fx = &ngs.fx[i];
    if (fx->created) return 0;
    if (fx->rack) return (int)0x804A0010; // creating it failed before
    int ret = ngs_rack_init(bus_definition(i), 1, BUS_INPUTS, 2, &fx->mem, &fx->rack);
    if (ret < 0) {
        free(fx->mem);
        fx->mem = NULL;
        fx->rack = 0;
        return ret;
    }
    if ((ret = sceNgsRackGetVoiceHandle(fx->rack, 0, &fx->voice)) < 0) return ret;
    if ((ret = sceNgsVoiceInit(fx->voice, NULL, SCE_NGS_VOICE_INIT_ALL)) < 0) return ret;
    if ((ret = reroute(&fx->route, fx->voice, ngs.master, 0)) < 0) return ret;
    if (i < FX_COUNT) {
        for (int k = 0; k < NGS_PCM_VOICES + NGS_AT9_VOICES; k++) {
            VoiceSlot *v = k < NGS_PCM_VOICES ? &ngs.pcm[k] : &ngs.at9[k - NGS_PCM_VOICES];
            if ((ret = connect_send(v->handle, 1, i, &v->send[i])) < 0) return ret;
        }
        for (int k = 0; ngs.pitch_created && k < NGS_PITCH_BUSSES; k++)
            if ((ret = connect_send(ngs.pitch[k].voice, 0, i, &ngs.pitch[k].send[i])) < 0) return ret;
    }
    if ((ret = sceNgsVoicePlay(fx->voice)) < 0) return ret;
    fx->created = true;
    return 0;
}

static void fx_disable(int i){
    EffectBus *fx = &ngs.fx[i];
    if (!fx->created || !fx->enabled) return;
    fx->enabled = false;
    route_all();
    sceNgsVoiceBypassModule(fx->voice, BUS_EFFECT_MODULE, SCE_NGS_MODULE_FLAG_OFF);
}

// Writes settings to the effect of a bus: one struct for both sides, or one for each side.
// The records are built in block, which needs space for both.
static int bus_set_params(SceNgsHVoice voice, const void *left, const void *right, SceSize size, SceUInt32 *block, SceSize *total){
    *total = 0;
    for (int side = 0; side < (right ? 2 : 1); side++) {
        SceNgsModuleParamHeader head = { BUS_EFFECT_MODULE, right ? side : -1 };
        memcpy((char *)block + *total, &head, sizeof(head));
        memcpy((char *)block + *total + sizeof(head), side ? right : left, size);
        *total += sizeof(head) + size;
    }
    ngs_range_msg[0] = '\0';
    int ret = sceNgsVoiceSetParamsBlock(voice, (SceNgsModuleParamHeader *)block, *total, NULL);
    if (ret < 0) read_range_msg(voice, BUS_EFFECT_MODULE, ret);
    return ret;
}

// Turns an effect on with new settings. Needs NGS_LOCK.
static int fx_enable(int i, const void *left, const void *right, SceSize size){
    EffectBus *fx = &ngs.fx[i];
    ngs_range_msg[0] = '\0';
    int ret = fx_create(i);
    if (ret < 0) return ret;
    SceUInt32 block[2 * 36];
    SceSize total;
    ret = bus_set_params(fx->voice, left, right, size, block, &total);
    if (ret < 0) {
        if (fx->params_size > 0) sceNgsVoiceSetParamsBlock(fx->voice, (SceNgsModuleParamHeader *)fx->params, fx->params_size, NULL);
        return ret;
    }
    memcpy(fx->params, block, total);
    fx->params_size = total;
    sceNgsVoiceBypassModule(fx->voice, BUS_EFFECT_MODULE, SCE_NGS_MODULE_FLAG_ON);
    if (fx->enabled) return 0;
    fx->enabled = true;
    ret = route_all();
    if (ret < 0) fx_disable(i);
    return ret;
}

// Creates the pitch busses for single sounds. Needs NGS_LOCK.
static int pitch_create(void){
    if (ngs.pitch_created) return 0;
    if (ngs.pitch_rack) return (int)0x804A0010; // creating it failed before
    int ret = ngs_rack_init(sceNgsVoiceDefGetPitchShiftBuss(), NGS_PITCH_BUSSES, 4, 2 + FX_COUNT, &ngs.pitch_mem, &ngs.pitch_rack);
    if (ret < 0) {
        free(ngs.pitch_mem);
        ngs.pitch_mem = NULL;
        ngs.pitch_rack = 0;
        return ret;
    }
    for (int i = 0; i < NGS_PITCH_BUSSES; i++) {
        PitchBus *pb = &ngs.pitch[i];
        if ((ret = sceNgsRackGetVoiceHandle(ngs.pitch_rack, i, &pb->voice)) < 0) return ret;
        if ((ret = sceNgsVoiceInit(pb->voice, NULL, SCE_NGS_VOICE_INIT_ALL)) < 0) return ret;
        if ((ret = reroute(&pb->route, pb->voice, next_bus(FX_DISTORTION), NGS_PITCH_GAIN)) < 0) return ret;
        for (int k = 0; k < FX_COUNT; k++)
            if (ngs.fx[k].created && (ret = connect_send(pb->voice, 0, k, &pb->send[k])) < 0) return ret;
        if ((ret = sceNgsVoicePlay(pb->voice)) < 0) return ret;
    }
    ngs.pitch_created = true;
    return 0;
}

static int pitch_set(SceNgsHVoice voice, float semitones){
    SceNgsPitchShiftParams p;
    memset(&p, 0, sizeof(p));
    p.desc.id = SCE_NGS_PITCHSHIFT_PARAMS_STRUCT_ID;
    p.desc.size = sizeof(p);
    p.fPitchOffsetInCents = semitones * 100.0f;
    SceUInt32 block[2 * 36];
    SceSize total;
    int ret = bus_set_params(voice, &p, NULL, sizeof(p), block, &total);
    if (ret >= 0) ret = sceNgsVoiceBypassModule(voice, BUS_EFFECT_MODULE, SCE_NGS_MODULE_FLAG_ON);
    return ret;
}

// Gives a sound's pitch bus back. Needs NGS_LOCK.
static void pitch_release(Audio *aud){
    PitchBus *pb = aud->pitch_bus;
    if (!pb) return;
    aud->pitch_bus = NULL;
    aud->pitch = 0;
    if (aud->voice) {
        route_voice(aud->voice);
        apply_volume(aud);
    }
    pb->owner = NULL;
    sceNgsVoiceBypassModule(pb->voice, BUS_EFFECT_MODULE, SCE_NGS_MODULE_FLAG_OFF);
    for (int i = 0; i < FX_COUNT; i++) if (ngs.fx[i].created) set_patch_volume(pb->send[i], 0);
}

// Copies one of NGS's presets into params. Needs NGS_LOCK.
static int fx_preset(SceNgsModuleID module_id, int preset, void *params, SceSize size){
    SceUInt32 buf[64];
    memset(buf, 0, sizeof(buf));
    SceNgsBufferInfo bi = { buf, sizeof(buf) };
    ngs_range_msg[0] = '\0';
    int ret = sceNgsModuleGetPreset(ngs.sys, module_id, preset, &bi);
    if (ret >= 0) memcpy(params, buf, size);
    return ret;
}

void audio_stopall(void){
    if (!ngs.ready) return;
    NGS_LOCK();
    for (int i = 0; i < NGS_PCM_VOICES; i++) if (ngs.pcm[i].owner) voice_release(ngs.pcm[i].owner);
    for (int i = 0; i < NGS_AT9_VOICES; i++) if (ngs.at9[i].owner) voice_release(ngs.at9[i].owner);
    NGS_UNLOCK();
}

void audio_shutdown(void){
    if (!ngs.ready) return;
    audio_stopall();
    ngs.running = false;
    sceKernelSignalSema(ngs.dec_sema, 1);
    sceKernelWaitThreadEnd(ngs.dec_thread, NULL, NULL);
    sceKernelWaitThreadEnd(ngs.out_thread, NULL, NULL);
    sceKernelDeleteThread(ngs.dec_thread);
    sceKernelDeleteThread(ngs.out_thread);
    ngs.dec_thread = ngs.out_thread = -1;
    ngs_free_all();
    sceKernelDeleteLwMutex(&ngs.lock);
    ngs.ready = false;
}

// Starts a stopped sound from its decoder's current position. The sound must not have a voice.
// Returns 0 or a negative error code.
static int start_playback(Audio *aud){
    bool at9 = aud->type == AUDIO_TYPE_AT9;
    int filled = 0;

    if (!at9) {
        // fill the ring before taking a voice; nothing else touches aud while it has no voice
        aud->eof = false;
        for (int k = 0; k < RING_SLOTS; k++) aud->ring[k].free = false;
        while (filled < RING_SLOTS && !aud->eof) {
            stream_fill(aud, &aud->ring[filled]);
            filled++;
        }
    }

    NGS_LOCK();
    VoiceSlot *v = voice_acquire(at9);
    int ret = sceNgsVoiceInit(v->handle, NULL, SCE_NGS_VOICE_INIT_BASE | SCE_NGS_VOICE_INIT_PRESET | SCE_NGS_VOICE_INIT_CALLBACKS);
    if (ret < 0) { NGS_UNLOCK(); return ret; }

    SceNgsBufferInfo bi;
    if (!at9) {
        ret = sceNgsVoiceLockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER, SCE_NGS_PLAYER_PARAMS_STRUCT_ID, &bi);
        if (ret < 0) { NGS_UNLOCK(); return ret; }
        SceNgsPlayerParams *p = (SceNgsPlayerParams *)bi.data;
        memset(p, 0, sizeof(*p));
        p->desc.id = SCE_NGS_PLAYER_PARAMS_STRUCT_ID;
        p->desc.size = sizeof(*p);
        for (int k = 0; k < filled; k++) {
            p->buffs[k].pBuffer = aud->ring[k].pcm;
            p->buffs[k].nNumBytes = aud->ring[k].frames * 4;
            p->buffs[k].nLoopCount = 0;
            p->buffs[k].nNextBuff = (aud->eof && k == filled - 1) ? SCE_NGS_PLAYER_NO_NEXT_BUFFER : (SceInt16)((k + 1) % RING_SLOTS);
        }
        p->fPlaybackFrequency = (SceFloat32)aud->rate;
        p->fPlaybackScalar = aud->speed;
        p->nChannels = 2;
        p->nChannelMap[0] = SCE_NGS_PLAYER_LEFT_CHANNEL;
        p->nChannelMap[1] = SCE_NGS_PLAYER_RIGHT_CHANNEL;
        p->nType = SCE_NGS_PLAYER_TYPE_PCM;
        p->nStartBuffer = 0;
        ret = sceNgsVoiceUnlockParams(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER);
        if (ret < 0) { NGS_UNLOCK(); return ret; }
        sceNgsVoiceSetModuleCallback(v->handle, SCE_NGS_SIMPLE_VOICE_PCM_PLAYER, player_callback, v);
    } else {
        int start = (int)aud->at9.seek_sample;
        SceNgsAT9SkipBufferInfo first, whole;
        ret = sceNgsAT9GetSectionDetails(aud->at9.skip_samples + start, (int)aud->total_frames - start, aud->at9.config, &first);
        if (ret < 0) { NGS_UNLOCK(); return ret; }
        if (aud->loop) {
            ret = sceNgsAT9GetSectionDetails(aud->at9.skip_samples, (int)aud->total_frames, aud->at9.config, &whole);
            if (ret < 0) { NGS_UNLOCK(); return ret; }
        }
        ret = sceNgsVoiceLockParams(v->handle, SCE_NGS_SIMPLE_VOICE_AT9_PLAYER, SCE_NGS_AT9_PARAMS_STRUCT_ID, &bi);
        if (ret < 0) { NGS_UNLOCK(); return ret; }
        SceNgsAT9Params *p = (SceNgsAT9Params *)bi.data;
        memset(p, 0, sizeof(*p));
        p->desc.id = SCE_NGS_AT9_PARAMS_STRUCT_ID;
        p->desc.size = sizeof(*p);
        // buffer 0: from the seek point to the end; buffer 1 (looping only): the whole sound, forever
        p->buffs[0].pBuffer = aud->at9.data + first.start_byte_offset;
        p->buffs[0].nNumBytes = first.num_bytes;
        p->buffs[0].nLoopCount = 0;
        p->buffs[0].nNextBuff = aud->loop ? 1 : SCE_NGS_AT9_NO_NEXT_BUFFER;
        p->buffs[0].nSamplesDiscardStart = first.start_skip;
        p->buffs[0].nSamplesDiscardEnd = first.end_skip;
        if (aud->loop) {
            p->buffs[1].pBuffer = aud->at9.data + whole.start_byte_offset;
            p->buffs[1].nNumBytes = whole.num_bytes;
            p->buffs[1].nLoopCount = SCE_NGS_AT9_LOOP_CONTINUOUS;
            p->buffs[1].nNextBuff = SCE_NGS_AT9_NO_NEXT_BUFFER;
            p->buffs[1].nSamplesDiscardStart = whole.start_skip;
            p->buffs[1].nSamplesDiscardEnd = whole.end_skip;
        }
        p->fPlaybackFrequency = (SceFloat32)aud->rate;
        p->fPlaybackScalar = aud->speed;
        p->nChannels = (SceInt8)aud->channels;
        p->nChannelMap[0] = SCE_NGS_AT9_LEFT_CHANNEL;
        p->nChannelMap[1] = aud->channels == 2 ? SCE_NGS_AT9_RIGHT_CHANNEL : SCE_NGS_AT9_LEFT_CHANNEL; // mono: both outputs get channel 0
        p->configData = aud->at9.config;
        ret = sceNgsVoiceUnlockParams(v->handle, SCE_NGS_SIMPLE_VOICE_AT9_PLAYER);
        if (ret < 0) { NGS_UNLOCK(); return ret; }
    }

    sceNgsVoiceSetFinishedCallback(v->handle, finished_callback, v);
    v->owner = aud;
    v->start_tick = sceKernelGetProcessTimeWide();
    if (at9) {
        aud->at9.play_start = v->start_tick;
        aud->at9.pause_start = 0;
        aud->at9.paused_total = 0;
    }
    aud->voice = v;
    aud->playing = true;
    aud->paused = false;
    reset_pause(aud);
    route_voice(v);
    apply_volume(aud);
    // always written, also when off, so nothing is left over from the voice's previous sound
    // voices skip (bypass) these modules by default
    sceNgsVoiceBypassModule(v->handle, SCE_NGS_SIMPLE_VOICE_EQ, 0);
    sceNgsVoiceBypassModule(v->handle, SCE_NGS_SIMPLE_VOICE_PAUSER, 0);
    sceNgsVoiceBypassModule(v->handle, SCE_NGS_SIMPLE_VOICE_SEND_1_FILTER, 0);
    sceNgsVoiceBypassModule(v->handle, SCE_NGS_SIMPLE_VOICE_SEND_2_FILTER, 0);
    apply_eq(aud);
    apply_filter(aud);
    set_pause_fade(aud, PAUSE_FADE, PAUSE_FADE);
    ret = sceNgsVoicePlay(v->handle);
    if (ret < 0) {
        v->owner = NULL;
        aud->voice = NULL;
        aud->playing = false;
    }
    NGS_UNLOCK();
    return ret < 0 ? ret : 0;
}

// Stops the sound (if playing) and waits until the decoder thread has let go of it,
// so the caller can safely use the decoder. Returns whether it was playing.
static bool detach(Audio *aud){
    if (!ngs.ready) return false;
    NGS_LOCK();
    bool was_playing = aud->voice != NULL;
    voice_release(aud);
    wait_decoder(aud);
    NGS_UNLOCK();
    return was_playing;
}

static int audio_load(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);

    Audio *aud = (Audio *)lua_newuserdata(L, sizeof(Audio));
    memset(aud, 0, sizeof(Audio));
    aud->vol_l = aud->vol_r = 100;
    for (int i = 0; i < FX_COUNT; i++) aud->send[i] = 100;
    aud->speed = 1.0f;
    aud->fade_level = 1.0f;
    aud->pause_level = 1.0f;
    for (int i = 0; i < SCE_NGS_MAX_EQ_FILTERS; i++) filter_off(&aud->eq[i]);
    filter_off(&aud->filter);

    if (string_ends_with(path, ".mp3")) {
        mpg123_init();
        mpg123_handle *mh = mpg123_new(NULL, NULL);
        if (!mh) return luaL_error(L, "Failed to create MP3 decoder");
        mpg123_param(mh, MPG123_FLAGS, MPG123_FORCE_SEEKABLE | MPG123_FUZZY | MPG123_SEEKBUFFER | MPG123_GAPLESS, 0.0);
        mpg123_param(mh, MPG123_INDEX_SIZE, -1, 0.0);
        mpg123_param(mh, MPG123_ADD_FLAGS, MPG123_PICTURE, 0.0);
        if (mpg123_open(mh, path) != MPG123_OK) { mpg123_delete(mh); return luaL_error(L, "Failed to open MP3"); }

        mpg123_seek(mh, 0, SEEK_SET);
        if (mpg123_meta_check(mh) & MPG123_ID3) mpg123_id3(mh, &aud->mp3.v1, &aud->mp3.v2);

        long rate;
        int channels, encoding;
        if (mpg123_getformat(mh, &rate, &channels, &encoding) != MPG123_OK) { mpg123_close(mh); mpg123_delete(mh); return luaL_error(L, "Unsupported MP3 format"); }
        // lock the output format to 16-bit at the file's rate, so it can't change mid-stream
        mpg123_format_none(mh);
        mpg123_format(mh, rate, channels, MPG123_ENC_SIGNED_16);

        aud->type = AUDIO_TYPE_MP3;
        aud->mp3.handle = mh;
        aud->rate = (int)rate;
        aud->channels = channels;
        off_t len = mpg123_length(mh);
        aud->total_frames = len > 0 ? (uint64_t)len : 0;
    } else if (string_ends_with(path, ".wav")) {
        if (!drwav_init_file(&aud->wav.wav, path, NULL)) return luaL_error(L, "Failed to load WAV file: %s", path);
        aud->type = AUDIO_TYPE_WAV;
        aud->rate = (int)aud->wav.wav.sampleRate;
        aud->channels = aud->wav.wav.channels;
        aud->total_frames = aud->wav.wav.totalPCMFrameCount;
    } else if (string_ends_with(path, ".ogg")) {
        if (ov_fopen(path, &aud->ogg.ogg) < 0) return luaL_error(L, "Failed to open OGG file");
        aud->type = AUDIO_TYPE_OGG;
        aud->ogg.info = ov_info(&aud->ogg.ogg, -1);
        aud->rate = (int)aud->ogg.info->rate;
        aud->channels = aud->ogg.info->channels;
        ogg_int64_t total = ov_pcm_total(&aud->ogg.ogg, -1);
        aud->total_frames = total > 0 ? (uint64_t)total : 0;
    } else if (string_ends_with(path, ".flac")) {
        aud->type = AUDIO_TYPE_FLAC;
        aud->flac.decoder = FLAC__stream_decoder_new();
        if (aud->flac.decoder == NULL) return luaL_error(L, "Failed to create FLAC decoder instance");

        FLAC__stream_decoder_set_md5_checking(aud->flac.decoder, false);
        FLAC__stream_decoder_set_metadata_ignore_all(aud->flac.decoder);
        FLAC__stream_decoder_set_metadata_respond(aud->flac.decoder, FLAC__METADATA_TYPE_STREAMINFO);

        FLAC__StreamDecoderInitStatus init_status = FLAC__stream_decoder_init_file(
            aud->flac.decoder, path, flac_write_callback, flac_metadata_callback, flac_error_callback, aud);
        if (init_status != FLAC__STREAM_DECODER_INIT_STATUS_OK) {
            FLAC__stream_decoder_delete(aud->flac.decoder);
            aud->flac.decoder = NULL;
            return luaL_error(L, "Failed to initialize FLAC decoder: %s", FLAC__StreamDecoderInitStatusString[init_status]);
        }
        if (!FLAC__stream_decoder_process_until_end_of_metadata(aud->flac.decoder) || !aud->flac.metadata_parsed) {
            FLAC__stream_decoder_finish(aud->flac.decoder);
            FLAC__stream_decoder_delete(aud->flac.decoder);
            aud->flac.decoder = NULL;
            return luaL_error(L, "Failed to read the .FLAC STREAMINFO block");
        }
        aud->rate = (int)aud->flac.sampleRate;
        aud->channels = aud->flac.channels;
        aud->total_frames = aud->flac.totalSamples;
    } else if (string_ends_with(path, ".opus")) {
        if ((aud->opus.opus = op_open_file(path, NULL)) == NULL) return luaL_error(L, "Failed to load OPUS file: %s", path);
        aud->type = AUDIO_TYPE_OPUS;
        aud->rate = 48000; // opusfile always decodes at 48 kHz
        aud->channels = 2;  // read with op_read_stereo
        ogg_int64_t total = op_pcm_total(aud->opus.opus, -1);
        aud->total_frames = total > 0 ? (uint64_t)total : 0;
    } else if (string_ends_with(path, ".at9")) {
        SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
        if (fd < 0) return luaL_error(L, "Failed to open AT9 file: %s", path);
        SceOff size = sceIoLseek(fd, 0, SCE_SEEK_END);
        sceIoLseek(fd, 0, SCE_SEEK_SET);
        aud->at9.file = size > 0 ? memalign(16, (size_t)size) : NULL;
        if (!aud->at9.file || sceIoRead(fd, aud->at9.file, (SceSize)size) != (int)size) {
            sceIoClose(fd);
            free(aud->at9.file);
            return luaL_error(L, "Failed to read AT9 file: %s", path);
        }
        sceIoClose(fd);
        aud->type = AUDIO_TYPE_AT9;
        const char *err = at9_parse(aud, (size_t)size);
        if (err) {
            free(aud->at9.file);
            return luaL_error(L, "Failed to load AT9 file (%s): %s", err, path);
        }
    } else if (string_ends_with(path, ".at3")) {
        return luaL_error(L, "AT3 files aren't supported yet");
    } else {
        aud->xmp.ctx = xmp_create_context();
        if (xmp_load_module(aud->xmp.ctx, path) < 0) {
            xmp_free_context(aud->xmp.ctx);
            SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
            if (fd < 0) return luaL_error(L, "Failed to open audio file");
            aud->type = AUDIO_TYPE_RAW; // raw 48 kHz stereo 16-bit PCM
            aud->raw.fd = fd;
            aud->rate = 48000;
            aud->channels = 2;
            SceOff size = sceIoLseek(fd, 0, SCE_SEEK_END);
            sceIoLseek(fd, 0, SCE_SEEK_SET);
            aud->total_frames = size > 0 ? (uint64_t)size / 4 : 0;
        } else {
            xmp_get_module_info(aud->xmp.ctx, &aud->xmp.mi);
            xmp_start_player(aud->xmp.ctx, NGS_SAMPLE_RATE, 0);
            xmp_get_frame_info(aud->xmp.ctx, &aud->xmp.fi);
            aud->type = AUDIO_TYPE_XM;
            aud->rate = NGS_SAMPLE_RATE;
            aud->channels = 2;
            aud->total_frames = (uint64_t)aud->xmp.fi.total_time * NGS_SAMPLE_RATE / 1000;
        }
    }

    if (aud->type != AUDIO_TYPE_AT9) {
        if (aud->channels < 1 || aud->channels > 2 || aud->rate <= 0) {
            codec_close(aud);
            return luaL_error(L, "Unsupported audio format (%d channels, %d Hz): only mono and stereo are supported", aud->channels, aud->rate);
        }
        for (int i = 0; i < RING_SLOTS; i++) {
            aud->ring[i].pcm = memalign(16, SLOT_BYTES);
            if (!aud->ring[i].pcm) {
                codec_close(aud);
                return luaL_error(L, "Out of memory for audio buffers");
            }
        }
    }

    luaL_getmetatable(L, "audio");
    lua_setmetatable(L, -2);
    return 1;
}

static int audio_play(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    int ret = ngs_init();
    if (ret < 0) return luaL_error(L, "Failed to start audio: %s (0x%08X)", ngs_strerror(ret), ret);

    detach(aud); // playing again restarts from the beginning
    aud->loop = lua_toboolean(L, 2);
    if (aud->type == AUDIO_TYPE_AT9) aud->at9.seek_sample = 0;
    else codec_seek(aud, 0);
    aud->pos = 0;
    aud->stop_frame = 0;
    if (aud->fade_pending) { // set with fade() before playing
        aud->fade_pos = 0;
        aud->fade_level = aud->fade_len > 0 ? aud->fade_from : aud->fade_to;
        aud->fade_pending = false;
    } else {
        aud->fade_pos = aud->fade_len = 0;
        aud->fade_level = 1.0f;
    }

    ret = start_playback(aud);
    if (ret < 0) return luaL_error(L, "Failed to play audio: %s (0x%08X)", ngs_strerror(ret), ret);
    return 0;
}

static int audio_seek(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    double seconds = luaL_checknumber(L, 2);
    if (seconds < 0) seconds = 0;
    uint64_t frame = (uint64_t)(seconds * aud->rate);
    if (aud->total_frames > 0 && frame > aud->total_frames) frame = aud->total_frames;
    if (aud->type == AUDIO_TYPE_AT9 && frame >= aud->total_frames) frame = aud->total_frames - 1; // AT9 needs at least one sample left

    bool was_paused = aud->paused;
    bool was_stopping = aud->fade_stop; // fading out because of stop(seconds)
    bool was_playing = detach(aud);

    if (aud->type == AUDIO_TYPE_AT9) aud->at9.seek_sample = frame;
    else if (codec_seek(aud, frame)) aud->pos = frame;
    aud->stop_frame = aud->type == AUDIO_TYPE_AT9 ? frame : aud->pos;

    if (was_playing) {
        int ret = start_playback(aud);
        if (ret < 0) return luaL_error(L, "Failed to resume audio after seeking: %s (0x%08X)", ngs_strerror(ret), ret);
        aud->fade_stop = was_stopping;
        if (was_paused) {
            NGS_LOCK();
            set_pause_fade(aud, PAUSE_FADE, 0); // pause immediately, or a bit of the new position would be heard
            if (aud->voice) {
                voice_pause(aud);
                aud->paused = true;
            }
            NGS_UNLOCK();
        }
    }
    return 0;
}

static int audio_stop(lua_State *L) {
    if (lua_isnoneornil(L, 1)) {
        audio_stopall();
        return 0;
    }
    if (lua_type(L, 1) == LUA_TNUMBER) { // audio.stop(seconds): fade everything out
        float seconds = lua_tonumber(L, 1);
        if (ngs.ready) {
            NGS_LOCK();
            for (int i = 0; i < NGS_PCM_VOICES; i++) if (ngs.pcm[i].owner) stop_fading(ngs.pcm[i].owner, seconds);
            for (int i = 0; i < NGS_AT9_VOICES; i++) if (ngs.at9[i].owner) stop_fading(ngs.at9[i].owner, seconds);
            NGS_UNLOCK();
        }
        return 0;
    }
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    float seconds = luaL_optnumber(L, 2, 0);
    if (ngs.ready) {
        NGS_LOCK();
        stop_fading(aud, seconds);
        NGS_UNLOCK();
    }
    return 0;
}

static int audio_pause(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    bool paused = lua_toboolean(L, 2);
    double seconds = luaL_optnumber(L, 3, 0);
    luaL_argcheck(L, seconds >= 0 && seconds <= 3600, 3, "the time must be from 0 to 3600 seconds");
    if (!ngs.ready) return 0;
    NGS_LOCK();
    if (aud->voice && paused != aud->paused) {
        float step = seconds > 0 ? (float)(NGS_GRANULARITY / (seconds * NGS_SAMPLE_RATE)) : 0;
        aud->paused = paused;
        if (paused) {
            aud->pause_step = -step; // fade_step() pauses it once it's silent
            if (step == 0) {
                set_pause_fade(aud, PAUSE_FADE, PAUSE_FADE);
                voice_pause(aud);
            }
        } else {
            if (step == 0) aud->pause_level = 1.0f;
            else if (aud->voice_paused) aud->pause_level = 0;
            // otherwise it's still fading out: turn around from the current level
            aud->pause_step = step;
            apply_volume(aud);
            voice_resume(aud);
        }
    }
    NGS_UNLOCK();
    return 0;
}

static int audio_playing(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    lua_pushboolean(L, aud->playing);
    return 1;
}

static int audio_paused(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    lua_pushboolean(L, aud->paused);
    return 1;
}

static int audio_duration(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    if (aud->total_frames > 0 && aud->rate > 0) lua_pushnumber(L, (double)aud->total_frames / aud->rate);
    else lua_pushnil(L);
    return 1;
}

static int audio_elapsed(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    uint64_t frames = aud->stop_frame;
    if (ngs.ready) {
        NGS_LOCK();
        if (aud->voice) frames = wrap_frames(aud, voice_elapsed_frames(aud));
        else frames = aud->stop_frame;
        NGS_UNLOCK();
    }
    lua_pushnumber(L, aud->rate > 0 ? (double)frames / aud->rate : 0.0);
    return 1;
}

static int audio_gc(lua_State *L) {
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    detach(aud); // stop it and make sure the decoder thread is done with it before freeing anything
    if (ngs.ready) {
        NGS_LOCK();
        pitch_release(aud);
        NGS_UNLOCK();
    }
    codec_close(aud);
    return 0;
}

static int audio_volume(lua_State *L){
    if (lua_type(L, 1) == LUA_TNUMBER || lua_isnoneornil(L, 1)) {
        if (lua_isnoneornil(L, 1)) {
            lua_pushinteger(L, ngs.global_l);
            lua_pushinteger(L, ngs.global_r);
            return 2;
        }
        int l = luaL_checkinteger(L, 1);
        int r = luaL_optinteger(L, 2, l);
        ngs.global_l = CLAMP(l, 0, 100);
        ngs.global_r = CLAMP(r, 0, 100);
        if (ngs.ready) {
            NGS_LOCK();
            refresh_volumes();
            NGS_UNLOCK();
        }
        return 0;
    }
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    if (lua_isnoneornil(L, 2)) {
        lua_pushinteger(L, aud->vol_l);
        lua_pushinteger(L, aud->vol_r);
        return 2;
    }
    int l = luaL_checkinteger(L, 2);
    int r = luaL_optinteger(L, 3, l);
    aud->vol_l = CLAMP(l, 0, 100);
    aud->vol_r = CLAMP(r, 0, 100);
    if (ngs.ready) {
        NGS_LOCK();
        apply_volume(aud);
        NGS_UNLOCK();
    }
    return 0;
}

// Reads mode, frequency, q and gain, starting at argument i. `false` as the mode means off.
static void check_filter(lua_State *L, int i, SceNgsParamEqFilter *f){
    filter_off(f);
    if (lua_isboolean(L, i) && !lua_toboolean(L, i)) return; // SCE_NGS_FILTER_MODE_OFF
    int mode = luaL_checkint(L, i);
    luaL_argcheck(L, mode >= SCE_NGS_FILTER_MODE_OFF && mode <= SCE_NGS_FILTER_LOWPASS_RESONANT_NORMALIZED, i, "invalid filter mode");
    if (mode == SCE_NGS_FILTER_MODE_OFF) return;
    double freq = luaL_checknumber(L, i + 1);
    luaL_argcheck(L, freq >= 20 && freq <= 20000, i + 1, "the frequency must be between 20 and 20000 Hz");
    double q = luaL_optnumber(L, i + 2, 0.707);
    luaL_argcheck(L, q > 0, i + 2, "q must be bigger than 0");
    f->eFilterMode = mode;
    f->fFrequency = freq;
    f->fResonance = q;
    f->fGain = luaL_optnumber(L, i + 3, 0);
}

// audio.eq(snd, band, mode, frequency [, q [, gain]]), audio.eq(snd, band, false), audio.eq(snd, false)
// Without snd, it's the global EQ.
static int audio_eq(lua_State *L){
    bool global = !lua_isuserdata(L, 1);
    Audio *aud = global ? NULL : (Audio *)luaL_checkudata(L, 1, "audio");
    int arg = global ? 1 : 2;
    if (!ngs.eq_ready) {
        for (int i = 0; i < SCE_NGS_MAX_EQ_FILTERS; i++) filter_off(&ngs.eq[i]);
        ngs.eq_ready = true;
    }
    SceNgsParamEqFilter old[SCE_NGS_MAX_EQ_FILTERS], eq[SCE_NGS_MAX_EQ_FILTERS];
    memcpy(old, global ? ngs.eq : aud->eq, sizeof(old));
    memcpy(eq, old, sizeof(eq));
    if (lua_isboolean(L, arg) && !lua_toboolean(L, arg)) for (int i = 0; i < SCE_NGS_MAX_EQ_FILTERS; i++) filter_off(&eq[i]);
    else {
        int band = luaL_checkint(L, arg);
        luaL_argcheck(L, band >= 1 && band <= SCE_NGS_MAX_EQ_FILTERS, arg, "the band must be from 1 to 4");
        check_filter(L, arg + 1, &eq[band - 1]);
    }
    int ret = 0;
    if (global) {
        bool on = false;
        for (int i = 0; i < SCE_NGS_MAX_EQ_FILTERS; i++) if (eq[i].eFilterMode != SCE_NGS_FILTER_MODE_OFF) on = true;
        if (on && (ret = ngs_init()) < 0) return luaL_error(L, "Failed to start audio for the EQ: %s (0x%08X)", ngs_strerror(ret), ret);
        if (ngs.ready) {
            SceNgsParamEqParams p;
            memset(&p, 0, sizeof(p));
            p.desc.id = SCE_NGS_PARAM_EQ_STRUCT_ID;
            p.desc.size = sizeof(p);
            memcpy(p.filter, eq, sizeof(p.filter));
            NGS_LOCK();
            if (on) ret = fx_enable(FX_EQ, &p, NULL, sizeof(p));
            else fx_disable(FX_EQ);
            NGS_UNLOCK();
        }
        if (ret >= 0) memcpy(ngs.eq, eq, sizeof(eq));
    } else {
        if (ngs.ready) NGS_LOCK();
        memcpy(aud->eq, eq, sizeof(eq));
        if (ngs.ready) {
            ret = apply_eq(aud);
            if (ret < 0) { memcpy(aud->eq, old, sizeof(old)); apply_eq(aud); }
            NGS_UNLOCK();
        }
    }
    if (ret < 0) return luaL_error(L, "Failed to set the EQ: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

// audio.filter(snd, mode, frequency [, q [, gain]]), audio.filter(snd, false)
static int audio_filter(lua_State *L){
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    SceNgsParamEqFilter old = aud->filter, f;
    check_filter(L, 2, &f);
    int ret = 0;
    if (ngs.ready) NGS_LOCK();
    aud->filter = f;
    if (ngs.ready) {
        ret = apply_filter(aud);
        if (ret < 0) { aud->filter = old; apply_filter(aud); }
        NGS_UNLOCK();
    }
    if (ret < 0) return luaL_error(L, "Failed to set the filter: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

// audio.fade(snd, from, to, seconds), audio.fade(snd, false)
// Before play(), the fade starts together with the sound.
static int audio_fade(lua_State *L){
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    float from = 1.0f, to = 1.0f, seconds = 0;
    bool off = lua_isboolean(L, 2) && !lua_toboolean(L, 2);
    if (!off) {
        from = CLAMP(luaL_checknumber(L, 2), 0, 100) / 100.0f;
        to = CLAMP(luaL_checknumber(L, 3), 0, 100) / 100.0f;
        double sec = luaL_checknumber(L, 4);
        luaL_argcheck(L, sec >= 0 && sec <= 3600, 4, "the time must be from 0 to 3600 seconds");
        seconds = sec;
    }
    if (ngs.ready) NGS_LOCK();
    fade_start(aud, from, to, seconds);
    aud->fade_stop = false; // a new fade replaces the one from stop(seconds)
    aud->fade_pending = !off && !aud->voice;
    if (ngs.ready) NGS_UNLOCK();
    return 0;
}

// audio.speed(snd, factor), audio.speed(snd, false); returns the current speed if there's no factor
static int audio_speed(lua_State *L){
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    if (lua_isnoneornil(L, 2)) {
        lua_pushnumber(L, aud->speed);
        return 1;
    }
    float speed = 1.0f;
    if (!lua_isboolean(L, 2) || lua_toboolean(L, 2)) speed = luaL_checknumber(L, 2);
    luaL_argcheck(L, speed >= SPEED_MIN && speed <= SPEED_MAX, 2, "the speed must be from 0.25 to 4");
    int ret = 0;
    if (ngs.ready) NGS_LOCK();
    if (aud->voice) ret = apply_speed(aud, speed);
    if (ret >= 0) {
        if (aud->voice && aud->type == AUDIO_TYPE_AT9) {
            // elapsed() is clock based for AT9: continue counting from here with the new speed
            aud->at9.seek_sample = voice_elapsed_frames(aud);
            aud->at9.play_start = sceKernelGetProcessTimeWide();
            aud->at9.paused_total = 0;
            if (aud->at9.pause_start) aud->at9.pause_start = aud->at9.play_start;
        }
        aud->speed = speed;
    }
    if (ngs.ready) NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to set the speed: %s (0x%08X)", ngs_strerror(ret), ret);
    return 0;
}

// snd:reverb(amount), snd:delay(amount): how much of a sound goes to the effect
static int audio_send(lua_State *L, int fx){
    Audio *aud = (Audio *)luaL_checkudata(L, 1, "audio");
    if (lua_isnoneornil(L, 2)) {
        lua_pushinteger(L, aud->send[fx]);
        return 1;
    }
    int amount = lua_isboolean(L, 2) ? (lua_toboolean(L, 2) ? 100 : 0) : luaL_checkint(L, 2);
    aud->send[fx] = CLAMP(amount, 0, 100);
    if (ngs.ready) {
        NGS_LOCK();
        apply_volume(aud);
        NGS_UNLOCK();
    }
    return 0;
}

// Reads a number from the table at index t, multiplied by scale. Leaves *out alone if it isn't there.
static void table_number(lua_State *L, int t, const char *key, float scale, SceFloat32 *out){
    lua_getfield(L, t, key);
    if (!lua_isnil(L, -1)) {
        if (!lua_isnumber(L, -1)) luaL_error(L, "'%s' must be a number", key);
        *out = (SceFloat32)(lua_tonumber(L, -1) * scale);
    }
    lua_pop(L, 1);
}

static int table_preset(lua_State *L, int t, int def){
    lua_getfield(L, t, "preset");
    if (!lua_isnil(L, -1)) {
        if (!lua_isnumber(L, -1)) luaL_error(L, "'preset' must be one of the preset constants");
        def = lua_tointeger(L, -1);
    }
    lua_pop(L, 1);
    return def;
}

// The start of audio.reverb(), audio.delay(), audio.distortion() and audio.compressor(). Returns true if the call is already done.
static bool fx_common(lua_State *L, int fx, const char *what, int *results){
    if (lua_isuserdata(L, 1)) { *results = audio_send(L, fx); return true; }
    *results = 0;
    if (lua_isnoneornil(L, 1)) { // audio.reverb() tells if it's on
        lua_pushboolean(L, ngs.ready && ngs.fx[fx].enabled);
        *results = 1;
        return true;
    }
    if (lua_isboolean(L, 1) && !lua_toboolean(L, 1)) {
        if (ngs.ready) {
            NGS_LOCK();
            fx_disable(fx);
            NGS_UNLOCK();
        }
        return true;
    }
    if (!lua_istable(L, 1)) luaL_checkint(L, 1);
    int ret = ngs_init();
    if (ret < 0) luaL_error(L, "Failed to start audio for the %s: %s (0x%08X)", what, ngs_strerror(ret), ret);
    return false;
}

// audio.reverb(preset), audio.reverb(table), audio.reverb(false), snd:reverb(amount)
static int audio_reverb(lua_State *L){
    int results;
    if (fx_common(L, FX_REVERB, "reverb", &results)) return results;
    bool table = lua_istable(L, 1);
    int preset = table ? table_preset(L, 1, SCE_NGS_REVERB_PRESET_GENERIC) : lua_tointeger(L, 1);
    luaL_argcheck(L, preset >= 0 && preset <= SCE_NGS_REVERB_PRESET_PLATE, 1, "invalid reverb preset");

    SceNgsReverbParams p;
    NGS_LOCK();
    int ret = fx_preset(SCE_NGS_REVERB_ID, preset, &p, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to get the reverb preset: %s (0x%08X)", ngs_strerror(ret), ret);
    p.desc.id = SCE_NGS_REVERB_PARAMS_STRUCT_ID_V2; // same struct, with Sony's fixes
    p.desc.size = sizeof(p);
    if (table) { // dB are given to NGS in mB
        table_number(L, 1, "room", 100, &p.fRoom);
        table_number(L, 1, "roomhf", 100, &p.fRoomHF);
        table_number(L, 1, "roomlf", 100, &p.fRoomLF);
        table_number(L, 1, "decay", 1, &p.fDecayTime);
        table_number(L, 1, "decayhf", 1, &p.fDecayHFRatio);
        table_number(L, 1, "reflections", 100, &p.fReflections);
        table_number(L, 1, "reflectionsdelay", 1, &p.fReflectionsDelay);
        table_number(L, 1, "reflectionsspread", 1, &p.fEarlyReflectionScalar);
        table_number(L, 1, "reverb", 100, &p.fReverb);
        table_number(L, 1, "reverbdelay", 1, &p.fReverbDelay);
        table_number(L, 1, "diffusion", 1, &p.fDiffusion);
        table_number(L, 1, "density", 1, &p.fDensity);
        table_number(L, 1, "hfreference", 1, &p.fHFReference);
        table_number(L, 1, "lfreference", 1, &p.fLFReference);
    }
    p.fDryMB = -10000.0f; // the normal sound doesn't go through here

    NGS_LOCK();
    ret = fx_enable(FX_REVERB, &p, NULL, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to set the reverb: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

static void check_tap(lua_State *L, int t, SceNgsDelayTap *tap){
    table_number(L, t, "time", 1000, &tap->fDelayMillisecs);
    tap->fVolume = 0.5f;
    table_number(L, t, "volume", 0.01f, &tap->fVolume);
    table_number(L, t, "feedback", 0.01f, &tap->fFeedback);
    if (tap->fFeedback >= 1.0f) luaL_error(L, "'feedback' must be less than 100, or the echo would never stop");
    SceFloat32 mode = tap->eFilterMode;
    table_number(L, t, "filter", 1, &mode);
    if (mode < SCE_NGS_DELAY_FILTER_MODE_OFF || mode > SCE_NGS_DELAY_FILTER_MODE_ALLPASS) luaL_error(L, "invalid delay filter mode");
    tap->eFilterMode = (SceUInt32)mode;
    table_number(L, t, "frequency", 1, &tap->fCutoff);
    table_number(L, t, "phase", 1, &tap->fPhaseOffsetDeg);
    table_number(L, t, "width", 1000, &tap->fModWidthMillisecs);
}

// audio.delay(preset), audio.delay(table), audio.delay(false), snd:delay(amount)
static int audio_delay(lua_State *L){
    int results;
    if (fx_common(L, FX_DELAY, "delay", &results)) return results;
    bool table = lua_istable(L, 1);
    int preset = table ? SCE_NGS_DELAY_PRESET_DEFAULT : lua_tointeger(L, 1);
    int right_preset = -1;
    if (preset == SCE_NGS_DELAY_PRESET_STEREO_CHORUS) {
        preset = SCE_NGS_DELAY_PRESET_STEREO_CHORUS_LEFT;
        right_preset = SCE_NGS_DELAY_PRESET_STEREO_CHORUS_RIGHT;
    } else if (preset == SCE_NGS_DELAY_PRESET_STEREO_FLANGER) {
        preset = SCE_NGS_DELAY_PRESET_STEREO_FLANGER_LEFT;
        right_preset = SCE_NGS_DELAY_PRESET_STEREO_FLANGER_RIGHT;
    }
    luaL_argcheck(L, preset >= 0 && preset <= SCE_NGS_DELAY_PRESET_STEREO_FLANGER_RIGHT, 1, "invalid delay preset");

    SceNgsDelayParams p, r;
    NGS_LOCK();
    int ret = fx_preset(SCE_NGS_DELAY_ID, preset, &p, sizeof(p));
    if (ret >= 0 && right_preset >= 0) ret = fx_preset(SCE_NGS_DELAY_ID, right_preset, &r, sizeof(r));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to get the delay preset: %s (0x%08X)", ngs_strerror(ret), ret);
    if (right_preset < 0) r = p;
    p.desc.id = r.desc.id = SCE_NGS_DELAY_PARAMS_STRUCT_ID;
    p.desc.size = r.desc.size = sizeof(p);
    if (table) {
        for (int i = 0; i < SCE_NGS_DELAY_MAX_TAPS; i++) { // start with four silent echoes
            p.taps[i].fVolume = p.taps[i].fFeedback = p.taps[i].fModWidthMillisecs = p.taps[i].fPhaseOffsetDeg = 0;
            p.taps[i].eFilterMode = SCE_NGS_DELAY_FILTER_MODE_OFF;
        }
        table_number(L, 1, "rate", 1, &p.fModRate);
        int count = lua_rawlen(L, 1);
        if (count == 0) check_tap(L, 1, &p.taps[0]); // {time = 0.3, volume = 50}
        else { // {{time = 0.3, volume = 50}, {time = 0.6, volume = 25}}
            luaL_argcheck(L, count <= SCE_NGS_DELAY_MAX_TAPS, 1, "there can be at most 4 echoes");
            for (int i = 0; i < count; i++) {
                lua_rawgeti(L, 1, i + 1);
                if (!lua_istable(L, -1)) return luaL_error(L, "every echo must be a table");
                check_tap(L, lua_gettop(L), &p.taps[i]);
                lua_pop(L, 1);
            }
        }
    }
    p.fDryVol = r.fDryVol = 0; // the normal sound doesn't go through here

    NGS_LOCK();
    ret = fx_enable(FX_DELAY, &p, right_preset >= 0 ? &r : NULL, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to set the delay: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

// audio.pitch(semitones), audio.pitch(false): pitch of everything
// snd:pitch(semitones), snd:pitch(false): pitch of one sound; returns false if all the pitch busses are in use
static int audio_pitch(lua_State *L){
    bool global = !lua_isuserdata(L, 1);
    Audio *aud = global ? NULL : (Audio *)luaL_checkudata(L, 1, "audio");
    int arg = global ? 1 : 2;
    if (lua_isnoneornil(L, arg)) {
        lua_pushnumber(L, global ? ngs.global_pitch : aud->pitch);
        return 1;
    }
    float semitones = 0;
    if (!lua_isboolean(L, arg) || lua_toboolean(L, arg)) semitones = luaL_checknumber(L, arg);
    int ret = 0;
    if (semitones != 0 && (ret = ngs_init()) < 0) return luaL_error(L, "Failed to start audio for the pitch: %s (0x%08X)", ngs_strerror(ret), ret);
    bool found = true;
    if (ngs.ready) {
        NGS_LOCK();
        ngs_range_msg[0] = '\0';
        if (global) {
            if (semitones == 0) fx_disable(FX_PITCH);
            else {
                SceNgsPitchShiftParams p;
                memset(&p, 0, sizeof(p));
                p.desc.id = SCE_NGS_PITCHSHIFT_PARAMS_STRUCT_ID;
                p.desc.size = sizeof(p);
                p.fPitchOffsetInCents = semitones * 100.0f;
                ret = fx_enable(FX_PITCH, &p, NULL, sizeof(p));
            }
            if (ret >= 0) ngs.global_pitch = semitones;
        } else if (semitones == 0) pitch_release(aud);
        else if ((ret = pitch_create()) >= 0) {
            PitchBus *pb = aud->pitch_bus;
            for (int i = 0; !pb && i < NGS_PITCH_BUSSES; i++) if (!ngs.pitch[i].owner) pb = &ngs.pitch[i];
            if (!pb) found = false;
            else if ((ret = pitch_set(pb->voice, semitones)) < 0) {
                if (aud->pitch_bus) pitch_set(pb->voice, aud->pitch); // rejected: keep the old one
            } else {
                aud->pitch = semitones;
                if (!aud->pitch_bus) {
                    aud->pitch_bus = pb;
                    pb->owner = aud;
                    if (aud->voice) ret = route_voice(aud->voice);
                    if (ret < 0) pitch_release(aud);
                    apply_volume(aud);
                }
            }
        }
        NGS_UNLOCK();
    }
    if (ret < 0) return luaL_error(L, "Failed to set the pitch: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    if (global) return 0;
    lua_pushboolean(L, found);
    return 1;
}

// audio.distortion(table), audio.distortion(false)
static int audio_distortion(lua_State *L){
    int results;
    luaL_argcheck(L, !lua_isuserdata(L, 1), 1, "distortion is only available for everything, not for one audio");
    if (lua_gettop(L) > 0 && !lua_isboolean(L, 1)) luaL_checktype(L, 1, LUA_TTABLE);
    if (fx_common(L, FX_DISTORTION, "distortion", &results)) return results;
    NGS_LOCK();
    int ret = fx_create(FX_DISTORTION);
    SceNgsDistortionParams p;
    memset(&p, 0, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to create the distortion: %s (0x%08X)", ngs_strerror(ret), ret);
    p.desc.id = SCE_NGS_DISTORTION_PARAMS_STRUCT_ID;
    p.desc.size = sizeof(p);
    // output = clip(input * A - input * |input| * B). B isn't used: with any value other than 0,
    // NGS calculates only every other pair of samples correctly, which adds loud noise.
    p.fB = 0.0f;
    p.fA = 10.0f;
    p.fClip = 0.5f;
    p.fGate = 0.0f;
    p.fWetGain = 1.0f; // NGS only plays the normal sound by default
    p.fDryGain = 0.0f;
    table_number(L, 1, "drive", 1, &p.fA);
    table_number(L, 1, "clip", 0.01f, &p.fClip);
    table_number(L, 1, "gate", 0.01f, &p.fGate);
    table_number(L, 1, "wet", 0.01f, &p.fWetGain);
    table_number(L, 1, "dry", 0.01f, &p.fDryGain);
    NGS_LOCK();
    ret = fx_enable(FX_DISTORTION, &p, NULL, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to set the distortion: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

static bool table_bool(lua_State *L, int t, const char *key, bool def){
    lua_getfield(L, t, key);
    bool value = lua_isnil(L, -1) ? def : lua_toboolean(L, -1);
    lua_pop(L, 1);
    return value;
}

// audio.compressor(table), audio.compressor(false)
static int audio_compressor(lua_State *L){
    int results;
    luaL_argcheck(L, !lua_isuserdata(L, 1), 1, "the compressor is only available for everything, not for one audio");
    if (lua_gettop(L) > 0 && !lua_isboolean(L, 1)) luaL_checktype(L, 1, LUA_TTABLE);
    if (fx_common(L, FX_COMPRESSOR, "compressor", &results)) return results;
    SceNgsCompressorParams p;
    memset(&p, 0, sizeof(p));
    p.desc.id = SCE_NGS_COMPRESSOR_PARAMS_STRUCT_ID_V2;
    p.desc.size = sizeof(p);
    p.fThreshold = -20.0f;
    p.fAttack = 0.01f;
    p.fRelease = 0.2f;
    p.fSoftKnee = 6.0f;
    table_number(L, 1, "threshold", 1, &p.fThreshold);
    SceFloat32 ratio = 4.0f; // the usual "4:1"
    table_number(L, 1, "ratio", 1, &ratio);
    if (ratio < 1) return luaL_error(L, "'ratio' must be at least 1");
    p.fRatio = 1.0f / ratio; // NGS wants how much of what's above the threshold is left, from 0 to 1
    table_number(L, 1, "attack", 1, &p.fAttack);
    table_number(L, 1, "release", 1, &p.fRelease);
    table_number(L, 1, "gain", 1, &p.fMakeupGain);
    table_number(L, 1, "knee", 1, &p.fSoftKnee);
    p.nStereoLink = table_bool(L, 1, "link", true);
    p.nPeakMode = table_bool(L, 1, "peak", false) ? SCE_NGS_COMPRESSOR_PEAK_MODE : SCE_NGS_COMPRESSOR_RMS_MODE;
    NGS_LOCK();
    int ret = fx_enable(FX_COMPRESSOR, &p, NULL, sizeof(p));
    NGS_UNLOCK();
    if (ret < 0) return luaL_error(L, "Failed to set the compressor: %s (0x%08X)\n%s", ngs_strerror(ret), ret, ngs_range_msg);
    return 0;
}

static void lua_pushtablestring(lua_State *L, const char *s, const char *field){
    if(s != NULL){
        lua_pushstring(L, s);
        lua_setfield(L, -2, field);
    }
}

static int audio_id3v1(lua_State *L){
    Audio *audio = (Audio *)luaL_checkudata(L, 1, "audio");
    if(audio->type == AUDIO_TYPE_MP3 && audio->mp3.v1 != NULL){
        lua_newtable(L);
        lua_pushtablestring(L, audio->mp3.v1->title, "title");
        lua_pushtablestring(L, audio->mp3.v1->artist, "artist");
        lua_pushtablestring(L, audio->mp3.v1->album, "album");
        lua_pushtablestring(L, audio->mp3.v1->comment, "comment");
        lua_pushtablestring(L, audio->mp3.v1->year, "year");
        lua_pushtablestring(L, audio->mp3.v1->tag, "tag");
        if(audio->mp3.v1->genre < GENRE_COUNT)
            lua_pushtablestring(L, genreList[audio->mp3.v1->genre].text, "genre");
    }else lua_pushnil(L);
    return 1;
}

static const char *id3_str(mpg123_string *s){
    return (s != NULL && s->fill > 0) ? s->p : NULL;
}

static int audio_id3v2(lua_State *L){
    Audio *audio = (Audio *)luaL_checkudata(L, 1, "audio");
    if(audio->type != AUDIO_TYPE_MP3 || audio->mp3.v2 == NULL)
        return lua_pushnil(L), 1;
    mpg123_id3v2 *v2 = audio->mp3.v2;
    lua_newtable(L);
    lua_pushtablestring(L, id3_str(v2->title), "title");
    lua_pushtablestring(L, id3_str(v2->artist), "artist");
    lua_pushtablestring(L, id3_str(v2->album), "album");
    lua_pushtablestring(L, id3_str(v2->comment), "comment");
    lua_pushtablestring(L, id3_str(v2->year), "year");
    lua_pushtablestring(L, id3_str(v2->genre), "genre");

    mpg123_picture *pic = NULL;
    for(size_t i = 0; i < v2->pictures; i++){
        if(pic == NULL || v2->picture[i].type == 3) pic = &v2->picture[i];
        if(pic->type == 3) break;
    }
    if(pic != NULL && pic->data != NULL && pic->size > 0){
        const char *mime = id3_str(&pic->mime_type);
        vita2d_texture *tex = NULL;
        if(mime && (!strcmp(mime, "image/jpeg") || !strcmp(mime, "image/jpg")))
            tex = vita2d_load_JPEG_buffer(pic->data, pic->size);
        else if(mime && !strcmp(mime, "image/png"))
            tex = vita2d_load_PNG_buffer(pic->data);
        if(tex != NULL){
            Image *image = (Image *)lua_newuserdata(L, sizeof(Image));
            memset(image, 0, sizeof(Image));
            image->tex = tex;
            luaL_getmetatable(L, "image");
            lua_setmetatable(L, -2);
            lua_setfield(L, -2, "cover");
        }
    }
    return 1;
}

static int audio_comment(lua_State *L){
    Audio *audio = (Audio *)luaL_checkudata(L, 1, "audio");
    if(audio->type == AUDIO_TYPE_OGG){
        vorbis_comment *comment = ov_comment(&audio->ogg.ogg, -1);
        if(comment == NULL) return lua_pushnil(L), 1;
        lua_newtable(L);
        lua_pushtablestring(L, vorbis_comment_query(comment, "title", 0), "title");
        lua_pushtablestring(L, vorbis_comment_query(comment, "album", 0), "album");
        lua_pushtablestring(L, vorbis_comment_query(comment, "artist", 0), "artist");
        lua_pushtablestring(L, vorbis_comment_query(comment, "year", 0), "year");
        lua_pushtablestring(L, vorbis_comment_query(comment, "comment", 0), "comment");
        lua_pushtablestring(L, vorbis_comment_query(comment, "genre", 0), "genre");
    }else lua_pushnil(L);
    return 1;
}

static int audio_tags(lua_State *L){
    Audio *audio = (Audio *)luaL_checkudata(L, 1, "audio");
    if(audio->type == AUDIO_TYPE_OPUS){
        lua_newtable(L);
        const OpusTags *tags = op_tags(audio->opus.opus, 0);
        lua_pushtablestring(L, opus_tags_query(tags, "title", 0), "title");
        lua_pushtablestring(L, opus_tags_query(tags, "album", 0), "album");
        lua_pushtablestring(L, opus_tags_query(tags, "artist", 0), "artist");
        lua_pushtablestring(L, opus_tags_query(tags, "date", 0), "date");
        lua_pushtablestring(L, opus_tags_query(tags, "comment", 0), "comment");
        lua_pushtablestring(L, opus_tags_query(tags, "genre", 0), "genre");
        const char* metadata_block = opus_tags_query(tags, "METADATA_BLOCK_PICTURE", 0);
        if(metadata_block != NULL){
            OpusPictureTag picture_tag;
            opus_picture_tag_init(&picture_tag);
            if (opus_picture_tag_parse(&picture_tag, metadata_block) == 0 && picture_tag.type == 3) {
                vita2d_texture *tex = NULL;
                if (picture_tag.format == OP_PIC_FORMAT_JPEG)
                    tex = vita2d_load_JPEG_buffer(picture_tag.data, picture_tag.data_length);
                else if (picture_tag.format == OP_PIC_FORMAT_PNG)
                    tex = vita2d_load_PNG_buffer(picture_tag.data);
                if (tex != NULL) {
                    Image *image = (Image *)lua_newuserdata(L, sizeof(Image));
                    memset(image, 0, sizeof(Image));
                    image->tex = tex;
                    luaL_getmetatable(L, "image");
                    lua_setmetatable(L, -2);
                    lua_setfield(L, -2, "image");
                }
            }
            opus_picture_tag_clear(&picture_tag);
        }
    }else lua_pushnil(L);
    return 1;
}

static int audio_trackerinfo(lua_State *L){
    Audio *audio = (Audio *)luaL_checkudata(L, 1, "audio");
    if(audio->type == AUDIO_TYPE_XM){
        lua_newtable(L);
        lua_pushtablestring(L, audio->xmp.mi.comment, "comment");
        lua_pushinteger(L, audio->xmp.mi.vol_base); lua_setfield(L, -2, "vol_base");
        lua_pushinteger(L, audio->xmp.mi.num_sequences); lua_setfield(L, -2, "nsequences");
        lua_pushtablestring(L, audio->xmp.mi.mod->name, "title");
        lua_pushtablestring(L, audio->xmp.mi.mod->type, "format");
        lua_pushinteger(L, audio->xmp.mi.mod->pat); lua_setfield(L, -2, "patterns");
        lua_pushinteger(L, audio->xmp.mi.mod->trk); lua_setfield(L, -2, "tracks");
        lua_pushinteger(L, audio->xmp.mi.mod->chn); lua_setfield(L, -2, "tracksperpattern");
        lua_pushinteger(L, audio->xmp.mi.mod->ins); lua_setfield(L, -2, "instruments");
        lua_pushinteger(L, audio->xmp.mi.mod->smp); lua_setfield(L, -2, "samples");
        lua_pushinteger(L, audio->xmp.mi.mod->spd); lua_setfield(L, -2, "speed");
        lua_pushinteger(L, audio->xmp.mi.mod->bpm); lua_setfield(L, -2, "bpm");
        lua_pushinteger(L, audio->xmp.mi.mod->len); lua_setfield(L, -2, "length");
        lua_pushinteger(L, audio->xmp.mi.mod->rst); lua_setfield(L, -2, "restartpos");
        lua_pushinteger(L, audio->xmp.mi.mod->gvl); lua_setfield(L, -2, "volume");
    } else lua_pushnil(L);
    return 1;
}

static const luaL_Reg audio_lib[] = {
    {"load", audio_load},
    {"play", audio_play},
    {"pause", audio_pause},
    {"paused", audio_paused},
    {"playing", audio_playing},
    {"duration", audio_duration},
    {"elapsed", audio_elapsed},
    {"seek", audio_seek},
    {"id3v1", audio_id3v1},
    {"id3v2", audio_id3v2},
    {"comment", audio_comment},
    {"tags", audio_tags},
    {"trackerinfo", audio_trackerinfo},
    {"volume", audio_volume},
    {"eq", audio_eq},
    {"filter", audio_filter},
    {"fade", audio_fade},
    {"speed", audio_speed},
    {"reverb", audio_reverb},
    {"delay", audio_delay},
    {"pitch", audio_pitch},
    {"distortion", audio_distortion},
    {"compressor", audio_compressor},
    {"stop", audio_stop},
    {NULL, NULL}
};

static const luaL_Reg audio_methods[] = {
    {"play", audio_play},
    {"pause", audio_pause},
    {"paused", audio_paused},
    {"playing", audio_playing},
    {"duration", audio_duration},
    {"elapsed", audio_elapsed},
    {"seek", audio_seek},
    {"id3v1", audio_id3v1},
    {"id3v2", audio_id3v2},
    {"comment", audio_comment},
    {"tags", audio_tags},
    {"trackerinfo", audio_trackerinfo},
    {"volume", audio_volume},
    {"eq", audio_eq},
    {"filter", audio_filter},
    {"fade", audio_fade},
    {"speed", audio_speed},
    {"reverb", audio_reverb},
    {"delay", audio_delay},
    {"pitch", audio_pitch},
    {"stop", audio_stop},
    {"__gc", audio_gc},
    {NULL, NULL}
};

LUALIB_API int luaL_openaudio(lua_State *L) {
    luaL_newmetatable(L, "audio");
    lua_pushstring(L, "__index");
    lua_pushvalue(L, -2);  /* pushes the metatable */
    lua_settable(L, -3);  /* metatable.__index = metatable */

    luaL_register(L, NULL, audio_methods);

    luaL_register(L, "audio", audio_lib);
    luaL_pushglobalint(L, SCE_NGS_FILTER_MODE_OFF);
    luaL_pushglobalint(L, SCE_NGS_FILTER_LOWPASS_RESONANT);
    luaL_pushglobalint(L, SCE_NGS_FILTER_HIGHPASS_RESONANT);
    luaL_pushglobalint(L, SCE_NGS_FILTER_BANDPASS_PEAK);
    luaL_pushglobalint(L, SCE_NGS_FILTER_BANDPASS_ZERO);
    luaL_pushglobalint(L, SCE_NGS_FILTER_NOTCH);
    luaL_pushglobalint(L, SCE_NGS_FILTER_PEAK);
    luaL_pushglobalint(L, SCE_NGS_FILTER_HIGHSHELF);
    luaL_pushglobalint(L, SCE_NGS_FILTER_LOWSHELF);
    luaL_pushglobalint(L, SCE_NGS_FILTER_LOWPASS_ONEPOLE);
    luaL_pushglobalint(L, SCE_NGS_FILTER_HIGHPASS_ONEPOLE);
    luaL_pushglobalint(L, SCE_NGS_FILTER_ALLPASS);
    luaL_pushglobalint(L, SCE_NGS_FILTER_LOWPASS_RESONANT_NORMALIZED);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_DEFAULT);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_GENERIC);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_PADDED_CELL);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_BATHROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_LIVING_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_STONE_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_AUDITORIUM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_CONCERT_HALL);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_CAVE);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_ARENA);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_HANGAR);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_CARPETED_HALLWAY);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_HALLWAY);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_STONE_CORRIDOR);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_ALLEY);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_FOREST);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_CITY);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_MOUNTAINS);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_QUARRY);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_PLAIN);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_PARKING_LOT);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_SEWER_PIPE);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_UNDERWATER);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_SMALL_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_MEDIUM_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_LARGE_ROOM);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_MEDIUM_HALL);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_LARGE_HALL);
    luaL_pushglobalint(L, SCE_NGS_REVERB_PRESET_PLATE);
    luaL_pushglobalint(L, SCE_NGS_DELAY_PRESET_DEFAULT);
    luaL_pushglobalint(L, SCE_NGS_DELAY_PRESET_MONO_CHORUS);
    luaL_pushglobalint(L, SCE_NGS_DELAY_PRESET_STEREO_CHORUS);
    luaL_pushglobalint(L, SCE_NGS_DELAY_PRESET_MONO_FLANGER);
    luaL_pushglobalint(L, SCE_NGS_DELAY_PRESET_STEREO_FLANGER);
    luaL_pushglobalint(L, SCE_NGS_DELAY_FILTER_MODE_OFF);
    luaL_pushglobalint(L, SCE_NGS_DELAY_FILTER_MODE_LOWPASS_ONEPOLE);
    luaL_pushglobalint(L, SCE_NGS_DELAY_FILTER_MODE_HIGHPASS_ONEPOLE);
    luaL_pushglobalint(L, SCE_NGS_DELAY_FILTER_MODE_ALLPASS);
    return 1;
}