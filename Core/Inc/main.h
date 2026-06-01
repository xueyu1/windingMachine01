/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#define SiFu_PulsOUT(n)        (n?  HAL_GPIO_WritePin(GPIOE,GPIO_PIN_9,GPIO_PIN_SET)  : HAL_GPIO_WritePin(GPIOE,GPIO_PIN_9,GPIO_PIN_RESET));  //PE9
#define SiFu_DIR(n)            (n?  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_4,GPIO_PIN_SET)  : HAL_GPIO_WritePin(GPIOD,GPIO_PIN_4,GPIO_PIN_RESET));  //PD4
#define SiFu_CRT(n)            (n?  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_5,GPIO_PIN_SET)  : HAL_GPIO_WritePin(GPIOD,GPIO_PIN_5,GPIO_PIN_RESET));  //PD5
	
#define QB1_ON(n)              (n?  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_SET)  : HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_RESET));  //PC9
#define QB2_ON(n)              (n?  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET)  : HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET));  //PC8
	 

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
typedef struct _USART_Info_TypeDef
{  
  uint8_t      streams[30];
  uint8_t      Tstream[30];   
  uint8_t      satue;  
  uint16_t     Indx;    
  uint16_t     datalen;  
  uint16_t     Start_Addr;
  uint16_t     DataNum;
  FlagStatus   F_bvale;
  uint16_t     rchecksum;
  uint16_t     tempcksum;  
} USART_Info_TypeDef;   
//***********************************************
//***********************************************
typedef struct _EC11_Info_TypeDef
{  
	FlagStatus  EC11_A;
	FlagStatus  EC11_B;
	FlagStatus  EC11_A_flag;
	FlagStatus  EC11_B_flag; 
	uint16_t EC11_data;
} EC11_Info_TypeDef;	   

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void Read_IOinput(void);
void BMQ_GPI_READ(void);
void BMQ_JUST(void);
void BMQ_PRO(void);
void Write_VoutData(void);
void GP8403_INI(void); 	
void MainRoat_data_send(uint8_t comdata ,uint16_t HDReg , uint16_t RegData);

extern void Read_IOinput(void);
extern void BMQ_GPI_READ(void);
extern void BMQ_JUST(void);
extern void BMQ_PRO(void);
extern void Write_VoutData(void);
extern void GP8403_INI(void); 
extern void MainRoat_data_send(uint8_t comdata ,uint16_t HDReg , uint16_t RegData);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
extern volatile uint32_t s_Rouat1Vdata;
extern volatile uint32_t s_Rouat2Vdata;

extern volatile EC11_Info_TypeDef  g_EC1_Info;
extern volatile EC11_Info_TypeDef  g_EC2_Info;
extern volatile EC11_Info_TypeDef  g_EC3_Info;
extern volatile EC11_Info_TypeDef  g_EC4_Info;
extern volatile EC11_Info_TypeDef  g_EC5_Info;
extern volatile EC11_Info_TypeDef  g_EC6_Info;
extern volatile EC11_Info_TypeDef  g_EC7_Info;
extern volatile EC11_Info_TypeDef  g_EC8_Info;
extern volatile EC11_Info_TypeDef  g_EC9_Info;
extern volatile EC11_Info_TypeDef  g_EC10_Info;

extern FlagStatus F_SifuWork;
extern FlagStatus F_SifuDir; 
extern FlagStatus F_Sifu_PulsON; 

extern FlagStatus F_ZhuraoWork; 
extern FlagStatus F_ZhuraoDir; 
extern FlagStatus F_Zhuraoshneng;

extern FlagStatus F_QBWork; 

extern volatile uint16_t s_SifuON_time;
extern volatile uint16_t s_SifuOFF_time;
extern volatile  uint32_t s_SifuPUL_num;

extern volatile uint16_t  temp_EC1_data;
extern volatile uint16_t  temp_EC2_data;
extern volatile uint16_t  temp_EC3_data;
extern volatile uint16_t  temp_EC4_data;
extern volatile uint16_t  temp_EC5_data;
extern volatile uint16_t  temp_EC6_data;
extern volatile uint16_t  temp_EC7_data;
extern volatile uint16_t  temp_EC8_data;
extern volatile uint16_t  temp_EC9_data;
extern volatile uint16_t  temp_EC10_data;

extern volatile uint16_t  CIFEI_OUT_A[8];
extern uint8_t  START_NEW; 

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
