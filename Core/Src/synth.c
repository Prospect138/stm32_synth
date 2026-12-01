#include "synth.h"
#include "main.h"
#include "helper.h"
#include "max7219.h"

uint8_t sin_arr[SIN_SIZE];
volatile uint32_t scan_mask;
volatile Voice voices[VOICE_COUNT];
volatile Voice seq_voices[VOICE_COUNT];
fn CurType;
GPIO_t pin_cols[4] = {{GPIOA, GPIO_PIN_4}, {GPIOA, GPIO_PIN_5}, {GPIOA, GPIO_PIN_6}, {GPIOA, GPIO_PIN_7}};
GPIO_t pin_rows[6] = {{GPIOB, GPIO_PIN_0}, {GPIOB, GPIO_PIN_1},
		              {GPIOB, GPIO_PIN_12}, {GPIOB, GPIO_PIN_13},
					  {GPIOB, GPIO_PIN_14}, {GPIOB, GPIO_PIN_15}};
FreqType_t freqs[24] = {261.63f, 277.18f, 293.66f, 311.13f, 329.63f, 349.23f,
		 	          369.99f, 392.00f, 415.30f, 440.00f, 466.16f, 493.88f,
					  523.25f, 554.37f, 587.33f, 622.25f, 659.26f, 698.46f,
					  739.99f, 783.99f, 830.61f, 880.00f, 932.22f, 987.77f};

uint8_t WaveSine(uint32_t phase) {return (uint8_t)sin_arr[phase >> 24];}
uint8_t WaveSquare(uint32_t phase) {return (uint8_t)((phase >> 24) > 127 ? 255 : 0);}
uint8_t WaveSaw(uint32_t phase) {uint8_t dac_val = (phase >> 24); return dac_val > 127 ? dac_val : dac_val - 255;}

fn wave_types[NUM_WAVE_TYPES] = {WaveSine, WaveSquare, WaveSaw};
uint8_t counter;
fn wave_type;
float octave;
Sequencer sequencer;
States states;

void NextWaveType(void)
{
  counter++;
  wave_type = wave_types[counter % NUM_WAVE_TYPES];
}

void SynthInit(void)
{
  for (int i = 0; i < 256; i++)
  {
    sin_arr[i] = (uint8_t)(128 + 127 * sinf(2.0f * M_PI * i / 256.0f));
  }
  for (int i = 0; i < VOICE_COUNT; i++)
  {
	voices[i].key = -1;
	voices[i].phase = 0;
	voices[i].angle = 0;

	seq_voices[i].key = -1;
	seq_voices[i].phase = 0;
	seq_voices[i].angle = 0;
  }
  counter = 0;
  wave_type = wave_types[counter];
  octave = 1.0f;

  SetBPM(120);

  sequencer.last_tap = 0;
  sequencer.current_step = 1;
  sequencer.current_tick = 0;
  sequencer.is_rec = false;
  sequencer.is_play = false;
  sequencer.is_write = false;

  sequencer.ready = false;
  sequencer.display_dirty = false;

  states.change_wave = false;
  states.octave_up = false;
  states.octave_down = false;
  states.rec = false;
  states.start_stop = false;
}

void TestSequenceInit(void)
{
  int8_t notes[16] = {5, -1, 5, -1, 5, -1, 7, 7, 8, 8, 10, 10, 5, -1, 5, -1};
  uint32_t test_sequence[16];
  for (int i = 0; i < 16; i++)
  {
	test_sequence[i] = KeyToMask(notes[i]);
  }
  memcpy(sequencer.sequence, test_sequence, sizeof(test_sequence));
}

uint32_t ScanKey(void)
{
  scan_mask = 0;
  for (int c = 0; c < 4; c++)
  {
	for (int i = 0; i < 4; i++)
	{
	  HAL_GPIO_WritePin(pin_cols[i].port, pin_cols[i].pin, c == i ? GPIO_PIN_SET : GPIO_PIN_RESET);
	}
	for (int r = 0; r < 6; r++)
	{
	  if (HAL_GPIO_ReadPin(pin_rows[r].port, pin_rows[r].pin) == GPIO_PIN_SET)
		scan_mask |= (1U << (6 * c + r));
	}
  }
  for (int i = 0; i < 4; i++)
    HAL_GPIO_WritePin(pin_cols[i].port, pin_cols[i].pin, GPIO_PIN_RESET);
  return scan_mask;
}

uint32_t CalculateStep(const FreqType_t freq)
{
  return (uint32_t)(4294967296ULL * (freq * octave) / 36000.0f);
}

void KeyPress(int8_t key, volatile Voice* v)
{
  if (key < 0 || key >= 24) return;
  for (int i = 0; i < VOICE_COUNT; i++)
    if (v[i].key == key) return;
  int idx = -1;
  for (int i = 0; i < VOICE_COUNT; i++)
	if (v[i].key == -1) {idx = i; break;}
  if (idx < 0)
	idx = VOICE_COUNT - 1;
  v[idx].angle = CalculateStep(freqs[key]);
  v[idx].key = key;
}

void KeyUp(int8_t key, volatile Voice* v)
{
  if (key < 0 || key >= 24) return;
  for (int i = 0; i < VOICE_COUNT; i++)
  {
    if (v[i].key == key) {v[i].key = -1; v[i].angle = 0;}
  }
}

void SetOctave(void)
{
  for (int i = 0; i < VOICE_COUNT; i++)
  {
    voices[i].angle = CalculateStep(freqs[voices[i].key] * octave);
  }
}

void OctaveUp(void)
{
  if (octave < 2.1f) octave *= 2;
  SetOctave();
}

void OctaveDown(void)
{
  if (octave > 0.21f) octave *= 0.5;
  SetOctave();
}

void SetBPM(uint16_t bpm)
{
  sequencer.bpm = bpm;
  sequencer.systicks_per_step = 15000u / bpm;
}

void SetTap(uint32_t tick)
{
  if (sequencer.last_tap == 0) { sequencer.last_tap = tick; return; }
  sequencer.systicks_per_step = (tick - sequencer.last_tap) / 4;
  sequencer.last_tap = tick;
  SetBPM(15000u / sequencer.systicks_per_step);
}

void SequencerAddStep(void)
{
  if (sequencer.is_rec)
  {
	sequencer.sequence[sequencer.current_step] = scan_mask == 0 ? sequencer.sequence[sequencer.current_step] : scan_mask;
  }
  sequencer.current_step++;
  if (sequencer.current_step > 15) sequencer.current_step = 0;
  sequencer.current_tick = 0;
  if (sequencer.is_play)
  {
	uint32_t mask = sequencer.sequence[sequencer.current_step];
	uint32_t prev = sequencer.current_notes;
	uint32_t seq_change = mask ^ prev;
	for (int8_t i = 0; i < 24; i++)
	{
	  if (seq_change >> i & 1U) mask >> i & 1U ? KeyPress(i, seq_voices) : KeyUp(i, seq_voices);
	}
	sequencer.current_notes = mask;
  }
  if (!sequencer.is_rec) HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
  /* MAX7219 трогаем только из главного цикла, не из прерывания */
  sequencer.display_dirty = true;
}

void SequencerRec(void)
{
  if (sequencer.is_rec)
  {
    sequencer.is_rec = false;
  }
  else
  {
	sequencer.is_rec = true;
	sequencer.is_play = true;
	sequencer.is_write = false;
  }
  //if (sequencer.is_rec) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}

void SequencerStartStop(void)
{
  if (sequencer.is_play) sequencer.is_play = false;
  else if (!sequencer.is_play) { sequencer.is_write = false; sequencer.is_play = true; }
}

void SequencerDeleteSequence(void)
{
  for (int i = 0; i < 16; i++)
  {
    sequencer.sequence[i] = 0;
  }
  scan_mask = 0u;
}

void SequencerWriteMode(void)
{
  sequencer.is_write = true;
  sequencer.is_rec = false;
  sequencer.is_play = false;
  SequencerDeleteSequence();
  sequencer.current_step = 0;
  sequencer.current_notes = 0;
  for (int i = 0; i < VOICE_COUNT; i++)
  {
    seq_voices[i].key = -1;
    seq_voices[i].phase = 0;
    seq_voices[i].angle = 0;
  }
  MaxClear();
  MaxSend(0x02, 0b00000001);
  MaxDrawWriteMode();
  uint32_t prev = scan_mask;
  while (sequencer.current_step < 16 && sequencer.is_write)
  {
	if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET) break;
    uint32_t current_mask = scan_mask;
    uint32_t ch = current_mask ^ prev;
    prev = current_mask;
    if (ch != 0U && current_mask != 0U)
    {
      sequencer.sequence[sequencer.current_step] = current_mask;
      sequencer.current_step++;
      MaxSetStep(sequencer.current_step);
      for (int i = 0; i < 24; i++)
      {
        current_mask >> i & 1U ? KeyPress(i, voices) : KeyUp(i, voices);
      }
      HAL_Delay(80);
    }
    else
    {
      HAL_Delay(20);
    }
  }
  scan_mask = 0u;
  sequencer.is_write = false;
  sequencer.current_step = 0;
  sequencer.display_dirty = false;
  MaxClear();
  return;
}
