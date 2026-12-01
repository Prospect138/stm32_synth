#ifndef __MAX7219_H
#define __MAX7219_H
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include <stdint.h>

void MaxInit(void);
void MaxSend(uint8_t addr, uint8_t data);
void MaxClear(void);
void MaxClearField(void);
void MaxClearSequencer(void);
void MaxSetIntensity(int8_t intensity);
void MaxRefresh(uint16_t bpm, uint8_t step);

void MaxSetStep(uint8_t step);
void MaxDrawWriteMode(void);

#ifdef __cplusplus
}
#endif
#endif
