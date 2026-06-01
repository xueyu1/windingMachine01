/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "i2c.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Myconfg.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

volatile uint32_t s_Rouat1Vdata;
volatile uint32_t s_Rouat2Vdata;

volatile EC11_Info_TypeDef  g_EC1_Info;
volatile EC11_Info_TypeDef  g_EC2_Info;
volatile EC11_Info_TypeDef  g_EC3_Info;
volatile EC11_Info_TypeDef  g_EC4_Info;
volatile EC11_Info_TypeDef  g_EC5_Info;
volatile EC11_Info_TypeDef  g_EC6_Info;
volatile EC11_Info_TypeDef  g_EC7_Info;
volatile EC11_Info_TypeDef  g_EC8_Info;
volatile EC11_Info_TypeDef  g_EC9_Info;
volatile EC11_Info_TypeDef  g_EC10_Info;

volatile uint16_t  temp_EC1_data;
volatile uint16_t  temp_EC2_data;
volatile uint16_t  temp_EC3_data;
volatile uint16_t  temp_EC4_data;
volatile uint16_t  temp_EC5_data;
volatile uint16_t  temp_EC6_data;
volatile uint16_t  temp_EC7_data;
volatile uint16_t  temp_EC8_data;
volatile uint16_t  temp_EC9_data;
volatile uint16_t  temp_EC10_data;

volatile uint16_t  CIFEI_OUT_A[8];

volatile uint16_t s_SifuON_time;
volatile uint16_t s_SifuOFF_time;
volatile uint32_t s_SifuPUL_num;

FlagStatus F_SifuWork; 
FlagStatus F_SifuDir; 
FlagStatus F_Sifu_PulsON; 
FlagStatus F_shneng; 

FlagStatus F_ZhuraoWork; 
FlagStatus F_ZhuraoDir; 
FlagStatus F_Zhuraoshneng; 

FlagStatus F_QBWork; 
//*******************************************  
uint8_t    I2Cdata[8];   
uint16_t   VoutData[8];  

HAL_StatusTypeDef ret; 

uint8_t    START_NEW;   
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_UART4_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_USART6_UART_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
	START_NEW = 0;
	gTimer_xms = 2;
	GP8403_INI(); 
	//HAL_Delay(500);
	//GP8403_INI(); 
	SiFu_CRT(0);
  MX_IWDG_Init();
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}
//************************************************************************************
void MainRoat_data_send(uint8_t comdata ,uint16_t HDReg , uint16_t RegData)
{      
	  uint16_t temp,temp1,i;
    uint8_t COUNT=0;     
		g_USART2_Info.Tstream[COUNT]=0x01;COUNT+=1;
		g_USART2_Info.Tstream[COUNT]=comdata;COUNT+=1;		
		g_USART2_Info.Tstream[COUNT]= HDReg>>8;COUNT+=1;
		g_USART2_Info.Tstream[COUNT]= HDReg &0x00ff;COUNT+=1;	
		g_USART2_Info.Tstream[COUNT]= RegData>>8;COUNT+=1;
		g_USART2_Info.Tstream[COUNT]= RegData &0x00ff;COUNT+=1;		
		g_USART2_Info.tempcksum = cup_ComCrc16(g_USART2_Info.Tstream,COUNT);
		g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum>>8;COUNT+=1;
		g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum&0x00ff;COUNT+=1;
		HAL_UART_Transmit(&huart2,(uint8_t*)g_USART2_Info.Tstream,COUNT,600);	
 }   
//***********************************************************************	
void Write_VoutData(void) 
{  
  volatile uint16_t i,d1;  
  volatile float     tempVO;
  for(i=0;i<4;i++)
    {                
      tempVO = (float)CIFEI_OUT_A[i*2]/50.0;
      tempVO = (tempVO*4095)/10.0;
      d1 = (uint16_t)tempVO;
      d1 = d1<<4;
			I2Cdata[0] = d1&0x00ff;
			I2Cdata[1] = (d1>>8)&0x00ff;
      tempVO = (float)CIFEI_OUT_A[i*2+1]/50.0;
      tempVO = (tempVO*4095)/10;
      d1 = (uint16_t)tempVO;
      d1 = d1<<4;
			I2Cdata[2] = d1&0x00ff;
			I2Cdata[3] = (d1>>8)&0x00ff;
			ret = HAL_I2C_Mem_Write(&hi2c1, 0xb0|(i<<1), 0x02,I2C_MEMADD_SIZE_8BIT,I2Cdata, 4, 200); 
      __HAL_IWDG_RELOAD_COUNTER(&hiwdg);   
     }
}      
//***********************************************************************	
void GP8403_INI(void) 
{  
  volatile uint16_t i;  
	I2Cdata[0] = 0x11;
	ret = HAL_I2C_Mem_Write(&hi2c1, 0xb0, 0x01,I2C_MEMADD_SIZE_8BIT,I2Cdata, 1, 200); 
	__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
	osDelay(10);  
	ret = HAL_I2C_Mem_Write(&hi2c1, 0xb2, 0x01,I2C_MEMADD_SIZE_8BIT,I2Cdata, 1, 200); 
	__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
	osDelay(10);  
	ret = HAL_I2C_Mem_Write(&hi2c1, 0xb4, 0x01,I2C_MEMADD_SIZE_8BIT,I2Cdata, 1, 200); 
	__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
	osDelay(10);  
	ret = HAL_I2C_Mem_Write(&hi2c1, 0xb6, 0x01,I2C_MEMADD_SIZE_8BIT,I2Cdata, 1, 200); 
	__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
	osDelay(10);  
	
  for(i=0;i<4;i++)
    {                
      CIFEI_OUT_A[i*2] = 25+i*80;
      CIFEI_OUT_A[i*2+1] = 75+i*80;
     }
	temp_EC1_data = g_EC1_Info.EC11_data = 1;
	temp_EC2_data = g_EC2_Info.EC11_data = 1;
	temp_EC3_data = g_EC3_Info.EC11_data = 8;
	temp_EC4_data = g_EC4_Info.EC11_data = 8;
	temp_EC5_data = g_EC5_Info.EC11_data = 8;
	temp_EC6_data = g_EC6_Info.EC11_data = 8;
	temp_EC7_data = g_EC7_Info.EC11_data = 8;
	temp_EC8_data = g_EC8_Info.EC11_data = 8;
	temp_EC9_data = g_EC9_Info.EC11_data = 8;
	temp_EC10_data = g_EC10_Info.EC11_data = 8;
}      
//***********************************************************************	
void Read_IOinput(void)
{  
	volatile FlagStatus F_TEMP_shneng = RESET;
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)  == GPIO_PIN_RESET)  //控制主绕电机停止
	{
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)  == GPIO_PIN_RESET)
		 {     			 
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	  
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	
			  MainRoat_data_send(0x06 , 0x2000 , 0x0001);	//停止主绕电机
				F_ZhuraoWork = RESET;         //设置停止主绕电机 
				F_Zhuraoshneng = RESET; //设置主绕电机反转标志
				osDelay(100);
				g_page0Infos.DISP4_data.isNewData=1;
				g_page0Infos.DISP4_data.iDATA=1;     //主绕电机停止 
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(10);  
				    }
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)  == GPIO_PIN_RESET)  //控制主绕电机反转
	{
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)  == GPIO_PIN_RESET)
		 {     			 
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	  
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	//停止主绕电机
//				F_ZhuraoWork = RESET;         //设置停止主绕电机 
//				osDelay(200);
				F_ZhuraoDir = RESET; //设置主绕电机反转标志
				g_page0Infos.DISP4_data.isNewData=1;
				g_page0Infos.DISP4_data.iDATA=0;     //主绕电机工作 
				g_page0Infos.DISP3_data.isNewData=1;
				g_page0Infos.DISP3_data.iDATA=3;  
			  F_Zhuraoshneng = SET;	
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0022);	
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0022);	
			  MainRoat_data_send(0x06 ,0x2000 , 0x0022);	//主绕电机反转
				F_ZhuraoWork = SET;         //设置主绕电机工作标志 
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(10);  
				    }
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)  == GPIO_PIN_RESET)  //控制主绕电机正转
	{
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)  == GPIO_PIN_RESET)
		 {     			 
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	  
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0001);	//停止主绕电机
//				F_ZhuraoWork = RESET;         //设置停止主绕电机 
//				osDelay(200);
				F_ZhuraoDir = SET; //设置主绕电机正转标志
				g_page0Infos.DISP4_data.isNewData=1;
				g_page0Infos.DISP4_data.iDATA=0;     //主绕电机工作 
				g_page0Infos.DISP3_data.isNewData=1;
				g_page0Infos.DISP3_data.iDATA=2;  
			  F_Zhuraoshneng = SET;	
				F_ZhuraoWork = SET;         //设置主绕电机工作标志 
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0012);	
//			  MainRoat_data_send(0x06 ,0x2000 , 0x0012);	
			  MainRoat_data_send(0x06 ,0x2000 , 0x0012);	//主绕电机正转
				while(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(10);  
				    }
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)  == GPIO_PIN_RESET)  //伺服电机上行方向控制
	{
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)  == GPIO_PIN_RESET)
		 {     			 
				F_SifuWork = RESET;         //停止伺服电机  
				osDelay(100);
				__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
				SiFu_PulsOUT(1);
				F_SifuDir = SET; //设置伺服电机上行标志
				SiFu_DIR(1);     //伺服电机上行
				g_page0Infos.DISP6_data.isNewData=1;
				g_page0Infos.DISP6_data.iDATA=0;     //伺服电机工作 
				g_page0Infos.DISP5_data.isNewData=1;
				g_page0Infos.DISP5_data.iDATA=2;  
			  F_shneng = SET;
				SiFu_CRT(0);
				osDelay(100);
				__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
				F_SifuWork = SET;         //启动伺服电机 	
				while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(10);  
				    }
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)  == GPIO_PIN_RESET)  //伺服电机下行方向控制
	{
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)  == GPIO_PIN_RESET)
		 {     
				F_SifuWork = RESET;         //停止伺服电机  
				osDelay(100);
				SiFu_PulsOUT(1);
				F_SifuDir = RESET; //设置伺服电机下行标志
				SiFu_DIR(0);     //伺服电机下行
				g_page0Infos.DISP6_data.isNewData=1;
				g_page0Infos.DISP6_data.iDATA=0;     //伺服电机工作	
				g_page0Infos.DISP5_data.isNewData=1;
				g_page0Infos.DISP5_data.iDATA=3; 			
				F_shneng = SET;
			  SiFu_CRT(0);
				osDelay(100);
				F_SifuWork = SET;         //启动伺服电机 
				__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 	
				while(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
					}
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_11)  == GPIO_PIN_RESET)  //停止伺服电机
	{									
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_11)  == GPIO_PIN_RESET)
		 { 
				F_SifuWork = RESET;         //停止伺服电机  
				osDelay(10);
				SiFu_PulsOUT(1);
				F_shneng = RESET;
				g_page0Infos.DISP6_data.isNewData=1;
				g_page0Infos.DISP6_data.iDATA=1;     //伺服电机停止		
				while(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_11) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
				 }
		  }
	  }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14)  == GPIO_PIN_RESET)  //启动气泵
	{									
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14)  == GPIO_PIN_RESET)
		 { 
				F_QBWork = SET;         //启动气泵  
				QB1_ON(1); 
				QB2_ON(1); 
				g_page0Infos.QB1_data.isNewData=1;
				g_page0Infos.QB1_data.iDATA=0;     //显示气泵1工作	
				g_page0Infos.QB2_data.isNewData=1;
				g_page0Infos.QB2_data.iDATA=0;     //显示气泵2工作			
				while(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
				 }
		  }
	  }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13)  == GPIO_PIN_RESET)  //停止气泵
	{									
	  osDelay(10);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13)  == GPIO_PIN_RESET)
		 { 
				F_QBWork = RESET;         //停止气泵  
				QB1_ON(0); 
				QB2_ON(0); 
				g_page0Infos.QB1_data.isNewData=1;
				g_page0Infos.QB1_data.iDATA=1;     //显示气泵1停止
				g_page0Infos.QB2_data.isNewData=1;
				g_page0Infos.QB2_data.iDATA=1;     //显示气泵2停止			
				while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
				 }
		  }
	  }
}			
//***********************************************************************	
void BMQ_PRO(void)
{ 	
	uint16_t  d;	
	//*****************************************************************************
	if(temp_EC1_data != g_EC1_Info.EC11_data)  	
		{	
			temp_EC1_data = g_EC1_Info.EC11_data;
			g_page0Infos.DISP1_data.isNewData=1;
			g_page0Infos.DISP1_data.iDATA= g_EC1_Info.EC11_data;
			d = g_EC1_Info.EC11_data*10;
			MainRoat_data_send(0x06 ,0x2001 , d);	  
//			MainRoat_data_send(0x2001 , d);	
//			MainRoat_data_send(0x2001 , d);	//发送频率数据			
		 }	
	//*****************************************************************************
	if(temp_EC2_data != g_EC2_Info.EC11_data)  	
		{	
			temp_EC2_data = g_EC2_Info.EC11_data;
			g_page0Infos.DISP2_data.isNewData=1;
			g_page0Infos.DISP2_data.iDATA= g_EC2_Info.EC11_data;
			s_SifuON_time=2;
			if(g_EC2_Info.EC11_data<10){d=g_EC2_Info.EC11_data;}
			else if(g_EC2_Info.EC11_data<20){d=g_EC2_Info.EC11_data*6+109;}//229-409
			else if(g_EC2_Info.EC11_data<60){d=g_EC2_Info.EC11_data*5+164;}//464-509
			else if(g_EC2_Info.EC11_data<70){d=g_EC2_Info.EC11_data*4+229;}//509-545
			else if(g_EC2_Info.EC11_data<80){d=g_EC2_Info.EC11_data*3+305;}//545-572
			else if(g_EC2_Info.EC11_data<90){d=g_EC2_Info.EC11_data*2+412;}//572-590
			else if(g_EC2_Info.EC11_data<=100){d=g_EC2_Info.EC11_data*1+500;}//591-600
			s_SifuOFF_time=602-d;      
		 }		
	//*****************************************************************************
	if(temp_EC3_data != g_EC3_Info.EC11_data)  	
		{	
			temp_EC3_data = g_EC3_Info.EC11_data;
		  CIFEI_OUT_A[6] = g_EC3_Info.EC11_data * 5;
			g_page0Infos.MPB1_data.isNewData=1;
			g_page0Infos.MPB1_data.iDATA= CIFEI_OUT_A[6];
		 }			
	//*****************************************************************************
	if(temp_EC4_data != g_EC4_Info.EC11_data)  	
		{	
			temp_EC4_data = g_EC4_Info.EC11_data;
		  CIFEI_OUT_A[7] = g_EC4_Info.EC11_data * 5;
			g_page0Infos.MPB2_data.isNewData=1;
			g_page0Infos.MPB2_data.iDATA= CIFEI_OUT_A[7];
		 }				
	//*****************************************************************************
	if(temp_EC5_data != g_EC5_Info.EC11_data)  	
		{	
			temp_EC5_data = g_EC5_Info.EC11_data;
		  CIFEI_OUT_A[2] = g_EC5_Info.EC11_data * 5;
			g_page0Infos.MPB3_data.isNewData=1;
			g_page0Infos.MPB3_data.iDATA= CIFEI_OUT_A[2];
		 }					
	//*****************************************************************************
	if(temp_EC6_data != g_EC6_Info.EC11_data)  	
		{	
			temp_EC6_data = g_EC6_Info.EC11_data;
		  CIFEI_OUT_A[3] = g_EC6_Info.EC11_data * 5;
			g_page0Infos.MPB4_data.isNewData=1;
			g_page0Infos.MPB4_data.iDATA= CIFEI_OUT_A[3];
		 }							
	//*****************************************************************************
	if(temp_EC7_data != g_EC7_Info.EC11_data)  	
		{	
			temp_EC7_data = g_EC7_Info.EC11_data;
		  CIFEI_OUT_A[4] = g_EC7_Info.EC11_data * 5;
			g_page0Infos.MPB5_data.isNewData=1;
			g_page0Infos.MPB5_data.iDATA= CIFEI_OUT_A[4];
		 }						
	//*****************************************************************************
	if(temp_EC8_data != g_EC8_Info.EC11_data)  	
		{	
			temp_EC8_data = g_EC8_Info.EC11_data;
		  CIFEI_OUT_A[5] = g_EC8_Info.EC11_data * 5;
			g_page0Infos.MPB6_data.isNewData=1;
			g_page0Infos.MPB6_data.iDATA= CIFEI_OUT_A[5];
		 }							
	//*****************************************************************************
	if(temp_EC9_data != g_EC9_Info.EC11_data)  	
		{	
			temp_EC9_data = g_EC9_Info.EC11_data;
		  CIFEI_OUT_A[0] = g_EC9_Info.EC11_data * 5;
			g_page0Infos.MPB7_data.isNewData=1;
			g_page0Infos.MPB7_data.iDATA= CIFEI_OUT_A[0];
		 }								
	//*****************************************************************************
	if(temp_EC10_data != g_EC10_Info.EC11_data)  	
		{	
			temp_EC10_data = g_EC10_Info.EC11_data;
		  CIFEI_OUT_A[1] = g_EC10_Info.EC11_data * 5;
			g_page0Infos.MPB8_data.isNewData=1;
			g_page0Infos.MPB8_data.iDATA= CIFEI_OUT_A[1];
		 }					
	//*****************************************************************************
}
//***********************************************************************	
void BMQ_GPI_READ(void)
{ 		
		//************************ 1 *****************************************************
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15) == GPIO_PIN_RESET)	
			 {
				 g_EC1_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC1_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == GPIO_PIN_RESET)	
			 {
				 g_EC1_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC1_Info.EC11_B = SET;
				}	
		//*********************** 2 ******************************************************
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_2) == GPIO_PIN_RESET)	
			 {
				 g_EC2_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC2_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_3) == GPIO_PIN_RESET)	
			 {
				 g_EC2_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC2_Info.EC11_B = SET;
				}			
		//*********************** 3 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET)	
			 {
				 g_EC3_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC3_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) == GPIO_PIN_RESET)	
			 {
				 g_EC3_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC3_Info.EC11_B = SET;
				}		
		//*********************** 4 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) == GPIO_PIN_RESET)	
			 {
				 g_EC4_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC4_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_5) == GPIO_PIN_RESET)	
			 {
				 g_EC4_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC4_Info.EC11_B = SET;
				}	
		//*********************** 5 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET)	
			 {
				 g_EC5_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC5_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == GPIO_PIN_RESET)	
			 {
				 g_EC5_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC5_Info.EC11_B = SET;
				}	
		//*********************** 6 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8) == GPIO_PIN_RESET)	
			 {
				 g_EC6_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC6_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10) == GPIO_PIN_RESET)	
			 {
				 g_EC6_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC6_Info.EC11_B = SET;
				}	
		//*********************** 7 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_12) == GPIO_PIN_RESET)	
			 {
				 g_EC7_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC7_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_13) == GPIO_PIN_RESET)	
			 {
				 g_EC7_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC7_Info.EC11_B = SET;
				}	
		//*********************** 8 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_15) == GPIO_PIN_RESET)	
			 {
				 g_EC8_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC8_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET)	
			 {
				 g_EC8_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC8_Info.EC11_B = SET;
				}	
		//*********************** 9 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET)	
			 {
				 g_EC9_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC9_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_RESET)	
			 {
				 g_EC9_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC9_Info.EC11_B = SET;
				}	
		//*********************** 10 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_9) == GPIO_PIN_RESET)	
			 {
				 g_EC10_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC10_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10) == GPIO_PIN_RESET)	
			 {
				 g_EC10_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC10_Info.EC11_B = SET;
				}	
		//*****************************************************************************	
}	
//***********************************************************************	
void BMQ_JUST(void)
{
  //****************************** 1 *****************************************************	
		if ((g_EC1_Info.EC11_A != g_EC1_Info.EC11_B) && (g_EC1_Info.EC11_A_flag==SET))
			{
				if ((g_EC1_Info.EC11_A == RESET) && (g_EC1_Info.EC11_B == SET))
				 {
					 g_EC1_Info.EC11_data +=1;
					 if (g_EC1_Info.EC11_data >= 100)
						{
							g_EC1_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC1_Info.EC11_data <= 1)
							{
							 g_EC1_Info.EC11_data = 1;
							 }
						else
							{
								g_EC1_Info.EC11_data -=1;
							 }
					}
					g_EC1_Info.EC11_A_flag = RESET;
				}
		if (g_EC1_Info.EC11_A == g_EC1_Info.EC11_B)
			{
				if (g_EC1_Info.EC11_A == RESET)
				 {
					 g_EC1_Info.EC11_B_flag = SET;
					 g_EC1_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC1_Info.EC11_A != g_EC1_Info.EC11_B) && (g_EC1_Info.EC11_B_flag == SET))
			{
				if ((g_EC1_Info.EC11_B == RESET) && (g_EC1_Info.EC11_A == SET))
					{
						g_EC1_Info.EC11_data +=1;
						if (g_EC1_Info.EC11_data >= 100)
						{
						 g_EC1_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC1_Info.EC11_data <= 1)
						{
						 g_EC1_Info.EC11_data = 1;
						 }
					else
						{
							g_EC1_Info.EC11_data -=1;
						 }
				 }
			 g_EC1_Info.EC11_B_flag = RESET;
			 }
		if (g_EC1_Info.EC11_A == g_EC1_Info.EC11_B)
			{
				if (g_EC1_Info.EC11_A == SET)
				 {
					 g_EC1_Info.EC11_B_flag = RESET;
					 g_EC1_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 2 *****************************************************	
		if ((g_EC2_Info.EC11_A != g_EC2_Info.EC11_B) && (g_EC2_Info.EC11_A_flag==SET))
			{
				if ((g_EC2_Info.EC11_A == RESET) && (g_EC2_Info.EC11_B == SET))
				 {
					 g_EC2_Info.EC11_data +=1;
					 if (g_EC2_Info.EC11_data >= 100)
						{
							g_EC2_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC2_Info.EC11_data <= 1)
							{
							 g_EC2_Info.EC11_data = 1;
							 }
						else
							{
								g_EC2_Info.EC11_data -=1;
							 }
					}
					g_EC2_Info.EC11_A_flag = RESET;
				}
		if (g_EC2_Info.EC11_A == g_EC2_Info.EC11_B)
			{
				if (g_EC2_Info.EC11_A == RESET)
				 {
					 g_EC2_Info.EC11_B_flag = SET;
					 g_EC2_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC2_Info.EC11_A != g_EC2_Info.EC11_B) && (g_EC2_Info.EC11_B_flag == SET))
			{
				if ((g_EC2_Info.EC11_B == RESET) && (g_EC2_Info.EC11_A == SET))
					{
						g_EC2_Info.EC11_data +=1;
						if (g_EC2_Info.EC11_data >= 100)
						{
						 g_EC2_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC2_Info.EC11_data <= 1)
						{
						 g_EC2_Info.EC11_data = 1;
						 }
					else
						{
							g_EC2_Info.EC11_data -=1;
						 }
				 }
			 g_EC2_Info.EC11_B_flag = RESET;
			 }
		if (g_EC2_Info.EC11_A == g_EC2_Info.EC11_B)
			{
				if (g_EC2_Info.EC11_A == SET)
				 {
					 g_EC2_Info.EC11_B_flag = RESET;
					 g_EC2_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 3 *****************************************************	
		if ((g_EC3_Info.EC11_A != g_EC3_Info.EC11_B) && (g_EC3_Info.EC11_A_flag==SET))
			{
				if ((g_EC3_Info.EC11_A == RESET) && (g_EC3_Info.EC11_B == SET))
				 {
					 g_EC3_Info.EC11_data +=1;
					 if (g_EC3_Info.EC11_data >= 100)
						{
							g_EC3_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC3_Info.EC11_data <= 1)
							{
							 g_EC3_Info.EC11_data = 1;
							 }
						else
							{
								g_EC3_Info.EC11_data -=1;
							 }
					}
					g_EC3_Info.EC11_A_flag = RESET;
				}
		if (g_EC3_Info.EC11_A == g_EC3_Info.EC11_B)
			{
				if (g_EC3_Info.EC11_A == RESET)
				 {
					 g_EC3_Info.EC11_B_flag = SET;
					 g_EC3_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC3_Info.EC11_A != g_EC3_Info.EC11_B) && (g_EC3_Info.EC11_B_flag == SET))
			{
				if ((g_EC3_Info.EC11_B == RESET) && (g_EC3_Info.EC11_A == SET))
					{
						g_EC3_Info.EC11_data +=1;
						if (g_EC3_Info.EC11_data >= 100)
						{
						 g_EC3_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC3_Info.EC11_data <= 1)
						{
						 g_EC3_Info.EC11_data = 1;
						 }
					else
						{
							g_EC3_Info.EC11_data -=1;
						 }
				 }
			 g_EC3_Info.EC11_B_flag = RESET;
			 }
		if (g_EC3_Info.EC11_A == g_EC3_Info.EC11_B)
			{
				if (g_EC3_Info.EC11_A == SET)
				 {
					 g_EC3_Info.EC11_B_flag = RESET;
					 g_EC3_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 4 *****************************************************	
		if ((g_EC4_Info.EC11_A != g_EC4_Info.EC11_B) && (g_EC4_Info.EC11_A_flag==SET))
			{
				if ((g_EC4_Info.EC11_A == RESET) && (g_EC4_Info.EC11_B == SET))
				 {
					 g_EC4_Info.EC11_data +=1;
					 if (g_EC4_Info.EC11_data >= 100)
						{
							g_EC4_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC4_Info.EC11_data <= 1)
							{
							 g_EC4_Info.EC11_data = 1;
							 }
						else
							{
								g_EC4_Info.EC11_data -=1;
							 }
					}
					g_EC4_Info.EC11_A_flag = RESET;
				}
		if (g_EC4_Info.EC11_A == g_EC4_Info.EC11_B)
			{
				if (g_EC4_Info.EC11_A == RESET)
				 {
					 g_EC4_Info.EC11_B_flag = SET;
					 g_EC4_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC4_Info.EC11_A != g_EC4_Info.EC11_B) && (g_EC4_Info.EC11_B_flag == SET))
			{
				if ((g_EC4_Info.EC11_B == RESET) && (g_EC4_Info.EC11_A == SET))
					{
						g_EC4_Info.EC11_data +=1;
						if (g_EC4_Info.EC11_data >= 100)
						{
						 g_EC4_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC4_Info.EC11_data <= 1)
						{
						 g_EC4_Info.EC11_data = 1;
						 }
					else
						{
							g_EC4_Info.EC11_data -=1;
						 }
				 }
			 g_EC4_Info.EC11_B_flag = RESET;
			 }
		if (g_EC4_Info.EC11_A == g_EC4_Info.EC11_B)
			{
				if (g_EC4_Info.EC11_A == SET)
				 {
					 g_EC4_Info.EC11_B_flag = RESET;
					 g_EC4_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 5 *****************************************************	
		if ((g_EC5_Info.EC11_A != g_EC5_Info.EC11_B) && (g_EC5_Info.EC11_A_flag==SET))
			{
				if ((g_EC5_Info.EC11_A == RESET) && (g_EC5_Info.EC11_B == SET))
				 {
					 g_EC5_Info.EC11_data +=1;
					 if (g_EC5_Info.EC11_data >= 100)
						{
							g_EC5_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC5_Info.EC11_data <= 1)
							{
							 g_EC5_Info.EC11_data = 1;
							 }
						else
							{
								g_EC5_Info.EC11_data -=1;
							 }
					}
					g_EC5_Info.EC11_A_flag = RESET;
				}
		if (g_EC5_Info.EC11_A == g_EC5_Info.EC11_B)
			{
				if (g_EC5_Info.EC11_A == RESET)
				 {
					 g_EC5_Info.EC11_B_flag = SET;
					 g_EC5_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC5_Info.EC11_A != g_EC5_Info.EC11_B) && (g_EC5_Info.EC11_B_flag == SET))
			{
				if ((g_EC5_Info.EC11_B == RESET) && (g_EC5_Info.EC11_A == SET))
					{
						g_EC5_Info.EC11_data +=1;
						if (g_EC5_Info.EC11_data >= 100)
						{
						 g_EC5_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC5_Info.EC11_data <= 1)
						{
						 g_EC5_Info.EC11_data = 1;
						 }
					else
						{
							g_EC5_Info.EC11_data -=1;
						 }
				 }
			 g_EC5_Info.EC11_B_flag = RESET;
			 }
		if (g_EC5_Info.EC11_A == g_EC5_Info.EC11_B)
			{
				if (g_EC5_Info.EC11_A == SET)
				 {
					 g_EC5_Info.EC11_B_flag = RESET;
					 g_EC5_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 6 *****************************************************	
		if ((g_EC6_Info.EC11_A != g_EC6_Info.EC11_B) && (g_EC6_Info.EC11_A_flag==SET))
			{
				if ((g_EC6_Info.EC11_A == RESET) && (g_EC6_Info.EC11_B == SET))
				 {
					 g_EC6_Info.EC11_data +=1;
					 if (g_EC6_Info.EC11_data >= 100)
						{
							g_EC6_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC6_Info.EC11_data <= 1)
							{
							 g_EC6_Info.EC11_data = 1;
							 }
						else
							{
								g_EC6_Info.EC11_data -=1;
							 }
					}
					g_EC6_Info.EC11_A_flag = RESET;
				}
		if (g_EC6_Info.EC11_A == g_EC6_Info.EC11_B)
			{
				if (g_EC6_Info.EC11_A == RESET)
				 {
					 g_EC6_Info.EC11_B_flag = SET;
					 g_EC6_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC6_Info.EC11_A != g_EC6_Info.EC11_B) && (g_EC6_Info.EC11_B_flag == SET))
			{
				if ((g_EC6_Info.EC11_B == RESET) && (g_EC6_Info.EC11_A == SET))
					{
						g_EC6_Info.EC11_data +=1;
						if (g_EC6_Info.EC11_data >= 100)
						{
						 g_EC6_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC6_Info.EC11_data <= 1)
						{
						 g_EC6_Info.EC11_data = 1;
						 }
					else
						{
							g_EC6_Info.EC11_data -=1;
						 }
				 }
			 g_EC6_Info.EC11_B_flag = RESET;
			 }
		if (g_EC6_Info.EC11_A == g_EC6_Info.EC11_B)
			{
				if (g_EC6_Info.EC11_A == SET)
				 {
					 g_EC6_Info.EC11_B_flag = RESET;
					 g_EC6_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 7 *****************************************************	
		if ((g_EC7_Info.EC11_A != g_EC7_Info.EC11_B) && (g_EC7_Info.EC11_A_flag==SET))
			{
				if ((g_EC7_Info.EC11_A == RESET) && (g_EC7_Info.EC11_B == SET))
				 {
					 g_EC7_Info.EC11_data +=1;
					 if (g_EC7_Info.EC11_data >= 100)
						{
							g_EC7_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC7_Info.EC11_data <= 1)
							{
							 g_EC7_Info.EC11_data = 1;
							 }
						else
							{
								g_EC7_Info.EC11_data -=1;
							 }
					}
					g_EC7_Info.EC11_A_flag = RESET;
				}
		if (g_EC7_Info.EC11_A == g_EC7_Info.EC11_B)
			{
				if (g_EC7_Info.EC11_A == RESET)
				 {
					 g_EC7_Info.EC11_B_flag = SET;
					 g_EC7_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC7_Info.EC11_A != g_EC7_Info.EC11_B) && (g_EC7_Info.EC11_B_flag == SET))
			{
				if ((g_EC7_Info.EC11_B == RESET) && (g_EC7_Info.EC11_A == SET))
					{
						g_EC7_Info.EC11_data +=1;
						if (g_EC7_Info.EC11_data >= 100)
						{
						 g_EC7_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC7_Info.EC11_data <= 1)
						{
						 g_EC7_Info.EC11_data = 1;
						 }
					else
						{
							g_EC7_Info.EC11_data -=1;
						 }
				 }
			 g_EC7_Info.EC11_B_flag = RESET;
			 }
		if (g_EC7_Info.EC11_A == g_EC7_Info.EC11_B)
			{
				if (g_EC7_Info.EC11_A == SET)
				 {
					 g_EC7_Info.EC11_B_flag = RESET;
					 g_EC7_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 8 *****************************************************	
		if ((g_EC8_Info.EC11_A != g_EC8_Info.EC11_B) && (g_EC8_Info.EC11_A_flag==SET))
			{
				if ((g_EC8_Info.EC11_A == RESET) && (g_EC8_Info.EC11_B == SET))
				 {
					 g_EC8_Info.EC11_data +=1;
					 if (g_EC8_Info.EC11_data >= 100)
						{
							g_EC8_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC8_Info.EC11_data <= 1)
							{
							 g_EC8_Info.EC11_data = 1;
							 }
						else
							{
								g_EC8_Info.EC11_data -=1;
							 }
					}
					g_EC8_Info.EC11_A_flag = RESET;
				}
		if (g_EC8_Info.EC11_A == g_EC8_Info.EC11_B)
			{
				if (g_EC8_Info.EC11_A == RESET)
				 {
					 g_EC8_Info.EC11_B_flag = SET;
					 g_EC8_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC8_Info.EC11_A != g_EC8_Info.EC11_B) && (g_EC8_Info.EC11_B_flag == SET))
			{
				if ((g_EC8_Info.EC11_B == RESET) && (g_EC8_Info.EC11_A == SET))
					{
						g_EC8_Info.EC11_data +=1;
						if (g_EC8_Info.EC11_data >= 100)
						{
						 g_EC8_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC8_Info.EC11_data <= 1)
						{
						 g_EC8_Info.EC11_data = 1;
						 }
					else
						{
							g_EC8_Info.EC11_data -=1;
						 }
				 }
			 g_EC8_Info.EC11_B_flag = RESET;
			 }
		if (g_EC8_Info.EC11_A == g_EC8_Info.EC11_B)
			{
				if (g_EC8_Info.EC11_A == SET)
				 {
					 g_EC8_Info.EC11_B_flag = RESET;
					 g_EC8_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 9 *****************************************************	
		if ((g_EC9_Info.EC11_A != g_EC9_Info.EC11_B) && (g_EC9_Info.EC11_A_flag==SET))
			{
				if ((g_EC9_Info.EC11_A == RESET) && (g_EC9_Info.EC11_B == SET))
				 {
					 g_EC9_Info.EC11_data +=1;
					 if (g_EC9_Info.EC11_data >= 100)
						{
							g_EC9_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC9_Info.EC11_data <= 1)
							{
							 g_EC9_Info.EC11_data = 1;
							 }
						else
							{
								g_EC9_Info.EC11_data -=1;
							 }
					}
					g_EC9_Info.EC11_A_flag = RESET;
				}
		if (g_EC9_Info.EC11_A == g_EC9_Info.EC11_B)
			{
				if (g_EC9_Info.EC11_A == RESET)
				 {
					 g_EC9_Info.EC11_B_flag = SET;
					 g_EC9_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC9_Info.EC11_A != g_EC9_Info.EC11_B) && (g_EC9_Info.EC11_B_flag == SET))
			{
				if ((g_EC9_Info.EC11_B == RESET) && (g_EC9_Info.EC11_A == SET))
					{
						g_EC9_Info.EC11_data +=1;
						if (g_EC9_Info.EC11_data >= 100)
						{
						 g_EC9_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC9_Info.EC11_data <= 1)
						{
						 g_EC9_Info.EC11_data = 1;
						 }
					else
						{
							g_EC9_Info.EC11_data -=1;
						 }
				 }
			 g_EC9_Info.EC11_B_flag = RESET;
			 }
		if (g_EC9_Info.EC11_A == g_EC9_Info.EC11_B)
			{
				if (g_EC9_Info.EC11_A == SET)
				 {
					 g_EC9_Info.EC11_B_flag = RESET;
					 g_EC9_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 10 *****************************************************	
		if ((g_EC10_Info.EC11_A != g_EC10_Info.EC11_B) && (g_EC10_Info.EC11_A_flag==SET))
			{
				if ((g_EC10_Info.EC11_A == RESET) && (g_EC10_Info.EC11_B == SET))
				 {
					 g_EC10_Info.EC11_data +=1;
					 if (g_EC10_Info.EC11_data >= 100)
						{
							g_EC10_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC10_Info.EC11_data <= 1)
							{
							 g_EC10_Info.EC11_data = 1;
							 }
						else
							{
								g_EC10_Info.EC11_data -=1;
							 }
					}
					g_EC10_Info.EC11_A_flag = RESET;
				}
		if (g_EC10_Info.EC11_A == g_EC10_Info.EC11_B)
			{
				if (g_EC10_Info.EC11_A == RESET)
				 {
					 g_EC10_Info.EC11_B_flag = SET;
					 g_EC10_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC10_Info.EC11_A != g_EC10_Info.EC11_B) && (g_EC10_Info.EC11_B_flag == SET))
			{
				if ((g_EC10_Info.EC11_B == RESET) && (g_EC10_Info.EC11_A == SET))
					{
						g_EC10_Info.EC11_data +=1;
						if (g_EC10_Info.EC11_data >= 100)
						{
						 g_EC10_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC10_Info.EC11_data <= 1)
						{
						 g_EC10_Info.EC11_data = 1;
						 }
					else
						{
							g_EC10_Info.EC11_data -=1;
						 }
				 }
			 g_EC10_Info.EC11_B_flag = RESET;
			 }
		if (g_EC10_Info.EC11_A == g_EC10_Info.EC11_B)
			{
				if (g_EC10_Info.EC11_A == SET)
				 {
					 g_EC10_Info.EC11_B_flag = RESET;
					 g_EC10_Info.EC11_A_flag = SET;
					} 
			 }
  //***********************************************************************************			
}
/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM2 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//  /* USER CODE BEGIN Callback 0 */

//  /* USER CODE END Callback 0 */
//  if (htim->Instance == TIM2)
//  {
//    HAL_IncTick();
//  }
//  /* USER CODE BEGIN Callback 1 */

//  /* USER CODE END Callback 1 */
//}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
