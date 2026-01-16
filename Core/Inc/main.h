/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32f4xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC
#define KEY1_Pin GPIO_PIN_0
#define KEY1_GPIO_Port GPIOC
#define KEY2_Pin GPIO_PIN_1
#define KEY2_GPIO_Port GPIOC
#define KEY3_Pin GPIO_PIN_2
#define KEY3_GPIO_Port GPIOC
#define KEY4_Pin GPIO_PIN_3
#define KEY4_GPIO_Port GPIOC
#define channel22_Pin GPIO_PIN_0
#define channel22_GPIO_Port GPIOA
#define channel21_Pin GPIO_PIN_1
#define channel21_GPIO_Port GPIOA
#define channel20_Pin GPIO_PIN_4
#define channel20_GPIO_Port GPIOA
#define channel19_Pin GPIO_PIN_4
#define channel19_GPIO_Port GPIOC
#define channel18_Pin GPIO_PIN_5
#define channel18_GPIO_Port GPIOC
#define channel17_Pin GPIO_PIN_0
#define channel17_GPIO_Port GPIOB
#define channel16_Pin GPIO_PIN_1
#define channel16_GPIO_Port GPIOB
#define channel15_Pin GPIO_PIN_2
#define channel15_GPIO_Port GPIOB
#define channel14_Pin GPIO_PIN_10
#define channel14_GPIO_Port GPIOB
#define channel13_Pin GPIO_PIN_12
#define channel13_GPIO_Port GPIOB
#define channel12_Pin GPIO_PIN_13
#define channel12_GPIO_Port GPIOB
#define channel11_Pin GPIO_PIN_14
#define channel11_GPIO_Port GPIOB
#define channel10_Pin GPIO_PIN_15
#define channel10_GPIO_Port GPIOB
#define channel9_Pin GPIO_PIN_8
#define channel9_GPIO_Port GPIOC
#define channel8_Pin GPIO_PIN_9
#define channel8_GPIO_Port GPIOC
#define channel7_Pin GPIO_PIN_8
#define channel7_GPIO_Port GPIOA
#define channel6_Pin GPIO_PIN_9
#define channel6_GPIO_Port GPIOA
#define channel5_Pin GPIO_PIN_10
#define channel5_GPIO_Port GPIOA
#define channel4_Pin GPIO_PIN_11
#define channel4_GPIO_Port GPIOA
#define channel3_Pin GPIO_PIN_12
#define channel3_GPIO_Port GPIOA
#define channel2_Pin GPIO_PIN_15
#define channel2_GPIO_Port GPIOA
#define channel1_Pin GPIO_PIN_10
#define channel1_GPIO_Port GPIOC
#define DP_Pin GPIO_PIN_11
#define DP_GPIO_Port GPIOC
#define G_Pin GPIO_PIN_12
#define G_GPIO_Port GPIOC
#define F_Pin GPIO_PIN_2
#define F_GPIO_Port GPIOD
#define E_Pin GPIO_PIN_3
#define E_GPIO_Port GPIOB
#define D_Pin GPIO_PIN_4
#define D_GPIO_Port GPIOB
#define C_Pin GPIO_PIN_5
#define C_GPIO_Port GPIOB
#define B_Pin GPIO_PIN_6
#define B_GPIO_Port GPIOB
#define A_Pin GPIO_PIN_7
#define A_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
