/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define tap_Pin GPIO_PIN_1
#define tap_GPIO_Port GPIOA
#define delete_sequence_Pin GPIO_PIN_2
#define delete_sequence_GPIO_Port GPIOA
#define change_wave_Pin GPIO_PIN_8
#define change_wave_GPIO_Port GPIOA
#define change_wave_EXTI_IRQn EXTI9_5_IRQn
#define octave_up_Pin GPIO_PIN_9
#define octave_up_GPIO_Port GPIOA
#define octave_up_EXTI_IRQn EXTI9_5_IRQn
#define octave_down_Pin GPIO_PIN_10
#define octave_down_GPIO_Port GPIOA
#define octave_down_EXTI_IRQn EXTI15_10_IRQn
#define max_din_Pin GPIO_PIN_5
#define max_din_GPIO_Port GPIOB
#define max_clk_Pin GPIO_PIN_6
#define max_clk_GPIO_Port GPIOB
#define rec_Pin GPIO_PIN_7
#define rec_GPIO_Port GPIOB
#define start_stop_Pin GPIO_PIN_8
#define start_stop_GPIO_Port GPIOB
#define max_cs_Pin GPIO_PIN_9
#define max_cs_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
