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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC
#define Key1_Pin GPIO_PIN_14
#define Key1_GPIO_Port GPIOC
#define Key2_Pin GPIO_PIN_15
#define Key2_GPIO_Port GPIOC
#define Encoder1A_Pin GPIO_PIN_0
#define Encoder1A_GPIO_Port GPIOA
#define Encoder1B_Pin GPIO_PIN_1
#define Encoder1B_GPIO_Port GPIOA
#define Key3_Pin GPIO_PIN_4
#define Key3_GPIO_Port GPIOA
#define Key4_Pin GPIO_PIN_5
#define Key4_GPIO_Port GPIOA
#define BMI088_SLC_Pin GPIO_PIN_14
#define BMI088_SLC_GPIO_Port GPIOB
#define BMI088_SDA_Pin GPIO_PIN_15
#define BMI088_SDA_GPIO_Port GPIOB
#define US_ECHO_Pin GPIO_PIN_8
#define US_ECHO_GPIO_Port GPIOA
#define US_ECHO_EXTI_IRQn EXTI9_5_IRQn
#define US_TRIG_Pin GPIO_PIN_12
#define US_TRIG_GPIO_Port GPIOA
#define Encoder2A_Pin GPIO_PIN_6
#define Encoder2A_GPIO_Port GPIOB
#define Encoder2B_Pin GPIO_PIN_7
#define Encoder2B_GPIO_Port GPIOB
#define OLED_SLC_Pin GPIO_PIN_8
#define OLED_SLC_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_9
#define OLED_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
