







#ifndef HX_FT2_ADAPTER_H
#define HX_FT2_ADAPTER_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT(x) assert(x)
#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))

#include "FT2-Clone-Sources/src/ft2_replayer.h"
#include "FT2-Clone-Sources/src/mixer/ft2_mix.h"

enum
{
FREQ_TABLE_LINEAR = 0,
FREQ_TABLE_AMIGA = 1,
CONFIG_SCREEN_AUDIO = 0,
SB_POS_ED = 0,
SB_CHAN_SCROLL = 1,
SB_SAMPLE_LIST = 2,
PB_CHAN_SCROLL_LEFT = 0,
PB_CHAN_SCROLL_RIGHT = 1,
DONT_TRIGGER_CALLBACK = 0,
TRIGGER_CALLBACK = 1,
PRECISE_BPM = 16
};

#define BPM_FRAC_BITS 52
#define BPM_FRAC_SCALE (1ULL << BPM_FRAC_BITS)
#define BPM_FRAC_MASK (BPM_FRAC_SCALE-1)
#define TICK_TIME_FRAC_BITS 52
#define TICK_TIME_FRAC_SCALE (1ULL << TICK_TIME_FRAC_BITS)
#define TICK_TIME_FRAC_MASK (TICK_TIME_FRAC_SCALE-1)

#define SCOPE_HZ 64
#define SCOPE_FRAC_BITS 32
#define SCOPE_FRAC_SCALE ((int64_t)1 << SCOPE_FRAC_BITS)
#define SCOPE_DRAW_FRAC_BITS 16
#define SCOPE_DRAW_FRAC_SCALE ((int64_t)1 << SCOPE_DRAW_FRAC_BITS)

#define FT2_MID_C_RATE 8363
#define FT2_MID_C_AMIGA_PERIOD 1712
#define FT2_MIX_FRAC_SCALE 65536

typedef struct audio_t
{
volatile bool locked, resetSyncTickTimeFlag, volumeRampingFlag, callbackOngoing;
bool linearPeriodsFlag, sincInterpolation;
volatile uint8_t interpolationType;
uint32_t quickVolRampSamples, freq;
int32_t tickSampleCounter;
uint32_t samplesPerTickInt, samplesPerTickIntTab[(MAX_BPM-MIN_BPM)+1];
uint64_t tickSampleCounterFrac, samplesPerTickFrac, samplesPerTickFracTab[(MAX_BPM-MIN_BPM)+1];
uint32_t tickTimeIntTab[(MAX_BPM-MIN_BPM)+1];
uint64_t tickTimeFracTab[(MAX_BPM-MIN_BPM)+1];
uint64_t tickTime64, tickTime64Frac;
float *fMixBufferL, *fMixBufferR, fQuickVolRampSamplesMul, fSamplesPerTickIntMul;
} audio_t;

typedef struct voice_t
{
const int8_t *base8, *revBase8;
const int16_t *base16, *revBase16;
bool active, samplingBackwards, isFadeOutVoice, hasLooped;
uint8_t scopeVolume, mixFuncOffset, panning, loopType;
int32_t position, sampleEnd, loopStart, loopLength;
uint32_t volumeRampLength;
uint64_t positionFrac, delta, scopeDelta;
const int8_t *leftEdgeTaps8;
const int16_t *leftEdgeTaps16;
const float *fSincLUT;
float fVolume, fCurrVolumeL, fCurrVolumeR, fVolumeLDelta, fVolumeRDelta;
float fTargetVolumeL, fTargetVolumeR;
} voice_t;

typedef struct editor_t
{
volatile bool scopeThreadBusy, wavReachedEndFlag, updateWindowTitle;
bool instrBankSwapped, channelMuted[MAX_CHANNELS];
uint8_t curPlayInstr, curPlaySmp, instrBankOffset, sampleBankOffset;
uint8_t curInstr, curSmp, currConfigScreen, keyOnTab[MAX_CHANNELS];
int16_t globalVolume, songPos, row;
uint16_t tmpPattern, editPattern, BPM, speed, tick;
} editor_t;

typedef struct ui_t
{
bool configScreenShown, advEditShown, instEditorShown, patternEditorShown;
bool pattChanScrollShown, drawBPMFlag, drawGlobVolFlag, drawPattNumLenFlag;
bool drawPosEdFlag, drawReplayerPianoFlag, drawSpeedFlag;
bool updatePatternEditor, updatePosSections;
uint8_t channelOffset, numChannelsShown;
int32_t h;
} ui_t;

typedef struct cursor_t { uint8_t ch; int8_t object; } cursor_t;

typedef struct config_t
{
uint8_t specialFlags2, killNotesOnStopPlay;
int16_t stdEnvPoints[6][2][12][2];
uint16_t stdVolEnvLength[6], stdVolEnvSustain[6], stdVolEnvLoopStart[6], stdVolEnvLoopEnd[6];
uint16_t stdPanEnvLength[6], stdPanEnvSustain[6], stdPanEnvLoopStart[6], stdPanEnvLoopEnd[6];
uint16_t stdFadeout[6], stdVibRate[6], stdVibDepth[6], stdVibSweep[6], stdVibType[6];
uint16_t stdVolEnvFlags[6], stdPanEnvFlags[6];
} config_t;

typedef struct hpcFreq_t { uint64_t freq64; double dFreqMulMicro, dFreqMulMs; } hpcFreq_t;
typedef struct lastChInstr_t { uint8_t smpNum, instrNum; } lastChInstr_t;

typedef struct syncedChannel_t_hx
{
uint8_t status, pianoNoteNum, smpNum, instrNum, scopeVolume;
uint16_t period;
int32_t smpStartPos;
} syncedChannel_t_hx;

typedef struct pattSyncData_t
{
uint8_t pattNum, globalVolume, songPos, tick, speed, row, BPM;
uint64_t timestamp;
} pattSyncData_t;

typedef struct chSyncData_t
{
syncedChannel_t channels[MAX_CHANNELS];
uint64_t timestamp;
} chSyncData_t;

typedef struct HxFt2State
{
audio_t audio;
editor_t editor;
ui_t ui;
cursor_t cursor;
config_t config;
hpcFreq_t hpcFreq;
lastChInstr_t lastChInstr[MAX_CHANNELS];
voice_t voice[MAX_CHANNELS * 2];

int8_t playMode;
bool songPlaying, audioPaused, musicPaused;
volatile bool replayerBusy;
const uint16_t *note2PeriodLUT;
int16_t patternNumRows[MAX_PATTERNS];
channel_t channel[MAX_CHANNELS];
song_t song;
instr_t *instr[MAX_INST + 4];
note_t *pattern[MAX_PATTERNS];

uint32_t logTab[4 * 12 * 16], frequencyMulFactor, frequencyDivFactor;
uint64_t songTickDuration52fp[(MAX_BPM - MIN_BPM) + 1];
double dDeltaMul, dScopeDeltaMul, dScopeDrawDeltaMul;
bool bxxOverflow;
} HxFt2State;

extern HxFt2State hx_ft2_playback_state;
extern _Thread_local HxFt2State *hx_ft2_thread_state;



static inline HxFt2State *hx_ft2_current_state(void)
{
return hx_ft2_thread_state != NULL ? hx_ft2_thread_state : &hx_ft2_playback_state;
}

#define HX_FT2 (*hx_ft2_current_state())

extern const uint8_t arpeggioTab[32];
extern const int8_t autoVibSineTab[256];
extern const uint8_t vibratoTab[32];
extern const uint16_t linearPeriodLUT[MAX_NOTES];
extern const uint16_t amigaPeriodLUT[MAX_NOTES];

extern float *fSinc[3], *fSinc8[3], *fSinc16[3];
extern uint64_t sincRatio1, sincRatio2;

void lockAudio(void);
void unlockAudio(void);
void lockMixerCallback(void);
void unlockMixerCallback(void);
void pauseAudio(void);
void resumeAudio(void);
void resetAudioDither(void);
void calcPanningTable(void);
void setMixerBPM(int32_t bpm);
void stopVoice(int32_t i);
void stopAllScopes(void);
void resetPlaybackTime(void);
void freeWindowedSincTables(void);
void showErrorMsgBox(const char *fmt, ...);
void checkMarkLimits(void);
void updateSampleEditorSample(void);
void drawSampleC4Hz(void);
void updateAdvEdit(void);
void updateNewInstrument(void);
void updateNewSample(void);
void updateTextBoxPointers(void);
void setConfigAudioRadioButtonStates(void);
void setScrollBarEnd(uint16_t id, uint32_t end);
void setScrollBarPageLength(uint16_t id, uint32_t length);
void setScrollBarPos(uint16_t id, uint32_t pos, bool triggerCallback);
void showScrollBar(uint16_t id);
void hideScrollBar(uint16_t id);
void showPushButton(uint16_t id);
void hidePushButton(uint16_t id);
uint8_t getMaxVisibleChannels(void);
void pbSwapInstrBank(void);
void silenceMixRoutine(voice_t *v, int32_t numSamples);
void killPatternIfUnused(uint16_t pattNum);
void freeSmpData(sample_t *s);
void resetReplayerState(void);
void startPlayingLocked(int8_t mode, int16_t row);

#endif
