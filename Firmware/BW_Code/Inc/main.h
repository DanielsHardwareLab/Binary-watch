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
#include "stm32l0xx_hal.h"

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
#define H_3_Pin GPIO_PIN_0
#define H_3_GPIO_Port GPIOA
#define B_H_Pin GPIO_PIN_1
#define B_H_GPIO_Port GPIOA
#define B_H_EXTI_IRQn EXTI0_1_IRQn
#define B_SET_Pin GPIO_PIN_2
#define B_SET_GPIO_Port GPIOA
#define B_SET_EXTI_IRQn EXTI2_3_IRQn
#define B_M_Pin GPIO_PIN_3
#define B_M_GPIO_Port GPIOA
#define B_M_EXTI_IRQn EXTI2_3_IRQn
#define M_0_Pin GPIO_PIN_4
#define M_0_GPIO_Port GPIOA
#define M_5_Pin GPIO_PIN_5
#define M_5_GPIO_Port GPIOA
#define M_4_Pin GPIO_PIN_6
#define M_4_GPIO_Port GPIOA
#define H_2_Pin GPIO_PIN_7
#define H_2_GPIO_Port GPIOA
#define M_3_Pin GPIO_PIN_1
#define M_3_GPIO_Port GPIOB
#define M_2_Pin GPIO_PIN_9
#define M_2_GPIO_Port GPIOA
#define H_1_Pin GPIO_PIN_10
#define H_1_GPIO_Port GPIOA
#define M_1_Pin GPIO_PIN_13
#define M_1_GPIO_Port GPIOA
#define H_0_Pin GPIO_PIN_14
#define H_0_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
