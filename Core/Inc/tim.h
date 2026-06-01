/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.h
  * @brief   This file contains all the function prototypes for
  *          the tim.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern TIM_HandleTypeDef htim3;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_TIM3_Init(void);

/* USER CODE BEGIN Prototypes */
extern uint16_t gTimer_1ms;
extern uint16_t gTimer_xms;
extern uint16_t gTimer_200ms; 
extern uint16_t gTimer_1s;  
extern uint16_t gTimer_xs;
extern uint16_t gTimer_1mine;
extern uint16_t gTimer_xmine;
extern uint16_t gTimer_1hour; 
extern uint16_t gTimer_comup1;
extern uint16_t gTimer_comup2; 

extern FlagStatus	  F_txms;
extern FlagStatus	  F_t200ms;	
extern FlagStatus	  F_t1s;	
extern FlagStatus	  F_txs;	
extern FlagStatus	  F_t1mine;	
extern FlagStatus	  F_txmine;	
extern FlagStatus	  F_t1hour;	

extern uint16_t      gTimer_Sifu;
extern FlagStatus	   F_tSifu;	

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

