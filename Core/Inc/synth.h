#ifndef __SYNTH_H
#define __SYNTH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define SIN_SIZE 256
#define VOICE_COUNT 5
#define NUM_WAVE_TYPES 3
// -----typedefs----
typedef uint8_t (*fn)(uint32_t phase);

typedef float FreqType_t;

typedef struct
{
	GPIO_TypeDef* port;
	uint16_t pin;
} GPIO_t;

typedef struct
{
  uint32_t angle;
  uint32_t phase;
  int8_t key;
  //uint32_t dac_val;
} Voice;

typedef struct
{
  uint16_t bpm;
  uint32_t last_tap;
  uint32_t systicks_per_step;

  uint32_t current_tick;
  volatile uint8_t current_step;
  uint32_t sequence[16];
  uint32_t current_notes;

  bool is_rec;
  bool is_play;
  bool is_write;

  volatile bool ready;
  volatile bool display_dirty;
} Sequencer;

typedef struct
{
  bool change_wave;
  bool octave_up;
  bool octave_down;
  bool rec;
  bool start_stop;
  bool tap_tempo;
} States;

// -----DATA-----
extern uint8_t sin_arr[SIN_SIZE];
extern volatile uint32_t scan_mask;
extern volatile Voice voices[VOICE_COUNT];
extern volatile Voice seq_voices[VOICE_COUNT];
extern GPIO_t pin_cols[4];
extern GPIO_t pin_rows[6];
extern FreqType_t freqs[24];
extern fn wave_type;
extern Sequencer sequencer;
extern States states;

// ------FUNCTIONS-----
//uint8_t WaveSine(uint32_t phase);
//uint8_t WaveSquare(uint32_t phase);
void SynthInit(void);
void TestSequenceInit(void);
uint32_t ScanKey(void);
uint32_t CalculateStep(const FreqType_t freq);
void KeyPress(int8_t key, volatile Voice* v);
void KeyUp(int8_t key, volatile Voice* v);
void NextWaveType(void);
void OctaveUp(void);
void OctaveDown(void);
void SetBPM(uint16_t bpm);
void SetTap(uint32_t tick);
void SequencerAddStep(void);
void SequencerRec(void);
void SequencerStartStop(void);
void SequencerDeleteSequence(void);
void SequencerWriteMode(void);

#ifdef __cplusplus
}
#endif // extern "C"

#endif // __SYNTH_H
