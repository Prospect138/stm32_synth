#include "max7219.h"

/*
 * Распиновка по synth.ioc:
 *   PB5 -> DIN
 *   PB6 -> CLK
 *   PB9 -> CS / LOAD
 *
 * Если на плате CLK и CS физически поменяны местами — достаточно
 * поменять два define ниже, остальной код трогать не нужно.
 */
#define MAX_DIN_PIN   GPIO_PIN_5
#define MAX_CLK_PIN   GPIO_PIN_6
#define MAX_LOAD_PIN  GPIO_PIN_9
#define MAX_PORT      GPIOB

#define STEP_LINE 0x01

static inline void clk_pulse(void)
{
  HAL_GPIO_WritePin(MAX_PORT, MAX_CLK_PIN, GPIO_PIN_SET);
  __NOP(); __NOP(); __NOP();
  HAL_GPIO_WritePin(MAX_PORT, MAX_CLK_PIN, GPIO_PIN_RESET);
  __NOP(); __NOP(); __NOP();
}

void MaxSend(uint8_t addr, uint8_t data)
{
  uint16_t frame = (uint16_t)(addr << 8) | data;
  HAL_GPIO_WritePin(MAX_PORT, MAX_LOAD_PIN, GPIO_PIN_RESET);
  for (int i = 15; i >= 0; i--)
  {
    HAL_GPIO_WritePin(MAX_PORT, MAX_DIN_PIN, (frame >> i) & 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    clk_pulse();
  }
  HAL_GPIO_WritePin(MAX_PORT, MAX_LOAD_PIN, GPIO_PIN_SET);
}

void MaxClear(void)
{
  for (uint8_t i = 1; i < 9; i++)
  {
    MaxSend(i, 0);
  }
}

void MaxClearField(void)
{
  for (uint8_t i = 3; i < 9; i++)
  {
    MaxSend(i, 0);
  }
}

void MaxClearSequencer(void)
{
  for (uint8_t i = 1; i < 3; i++)
  {
    MaxSend(i, 0);
  }
}

void MaxInit(void)
{
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 1. сначала уровни в ODR: LOAD idle high, CLK idle low */
  HAL_GPIO_WritePin(MAX_PORT, MAX_LOAD_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(MAX_PORT, MAX_CLK_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(MAX_PORT, MAX_DIN_PIN, GPIO_PIN_RESET);

  /* 2. потом режим */
  GPIO_InitTypeDef g = {0};
  g.Pin   = MAX_DIN_PIN | MAX_CLK_PIN | MAX_LOAD_PIN;
  g.Mode  = GPIO_MODE_OUTPUT_PP;
  g.Pull  = GPIO_NOPULL;
  g.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(MAX_PORT, &g);

  HAL_GPIO_WritePin(MAX_PORT, MAX_LOAD_PIN, GPIO_PIN_SET);

  MaxSend(0x0C, 0x00); /* shutdown — сброс состояния */
  MaxSend(0x0F, 0x00); /* display test off */
  MaxSend(0x09, 0x00); /* no decode — режим 8x8 матрицы */
  MaxSend(0x0B, 0x07); /* scan limit — все 8 строк */
  MaxSend(0x0A, 0x04); /* intensity */
  MaxSend(0x0C, 0x01); /* normal operation */
  MaxClear();
}

void MaxSetStep(uint8_t step)
{
  if (step > 15) step = 15;
  MaxClearSequencer();
  MaxSend(STEP_LINE + (step & 1), 0b00000001 << (step >> 1));
}

void MaxDrawWriteMode(void)
{
  MaxClearField();
  MaxSend(0x07, 0b00011000);
  MaxSend(0x06, 0b00111100);
  MaxSend(0x05, 0b00111100);
  MaxSend(0x04, 0b00011000);
}
