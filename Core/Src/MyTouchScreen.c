/*********************************************************
  * @file    IO_Toggle/MyTouchScreen.c 
  * @author  ∆’ À∑≤
  * @version V1.0.0
  * @date    3-April-2014
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  
  */ 

/* Includes ------------------------------------------------------------------*/   
#include "MyTouchScreen.h"
#include "Myconfg.h"
volatile TOUCH_SCREEN_PAGE_0 g_page0Infos;  
uint8_t s_TxFrame[30];
//*****************************************************************************
void CreateTxFrame(uint16_t lcdaddr,uint8_t instruction, uint32_t showdata, uint8_t datalen)
{
	int i;	
	i=0;
	s_TxFrame[i] = 0x5A; i++;
	s_TxFrame[i] = 0xA5; i++;
	s_TxFrame[i] = datalen; i++;
	s_TxFrame[i] = instruction;	 i++;
	s_TxFrame[i] = (uint8_t)(lcdaddr>>8); i++;
	s_TxFrame[i] = (uint8_t)(lcdaddr & 0xff); i++;
	if(datalen==5)
	 { 
		s_TxFrame[i] = (uint8_t)(showdata >>8); i++;
		s_TxFrame[i] = (uint8_t)(showdata & 0x00ff);	 i++;			
	 }
	else
	 {
	  s_TxFrame[i] = (uint8_t)(showdata >>24); i++;
	  s_TxFrame[i] = (uint8_t)(showdata >>16); i++;
	  s_TxFrame[i] = (uint8_t)(showdata >>8); i++;
	  s_TxFrame[i] = (uint8_t)(showdata & 0x000000ff);	 i++;		
	 }
}
//****************************************************************************
void LcdPage0Init(void)
{		  
	g_page0Infos.DISP1_data.isNewData=1;
	g_page0Infos.DISP1_data.iDATA=g_EC1_Info.EC11_data;
	
	g_page0Infos.DISP2_data.isNewData=1;
	g_page0Infos.DISP2_data.iDATA=g_EC2_Info.EC11_data;
	
	g_page0Infos.DISP3_data.isNewData=1;
	g_page0Infos.DISP3_data.iDATA=2;
	g_page0Infos.DISP4_data.isNewData=1;
	g_page0Infos.DISP4_data.iDATA=1;
	g_page0Infos.DISP5_data.isNewData=1;
	g_page0Infos.DISP5_data.iDATA=2;
	g_page0Infos.DISP6_data.isNewData=1;
	g_page0Infos.DISP6_data.iDATA=1;
	
	g_page0Infos.QB1_data.isNewData=1;
	g_page0Infos.QB1_data.iDATA=1;
	g_page0Infos.QB2_data.isNewData=1;
	g_page0Infos.QB2_data.iDATA=1;
	
	g_page0Infos.MPB1_data.isNewData=1;
	g_page0Infos.MPB1_data.iDATA = CIFEI_OUT_A[0];
	g_page0Infos.MPB2_data.isNewData=1;
	g_page0Infos.MPB2_data.iDATA = CIFEI_OUT_A[1];
	g_page0Infos.MPB3_data.isNewData=1;
	g_page0Infos.MPB3_data.iDATA = CIFEI_OUT_A[2];
	g_page0Infos.MPB4_data.isNewData=1;
	g_page0Infos.MPB4_data.iDATA = CIFEI_OUT_A[3];
	g_page0Infos.MPB5_data.isNewData=1;
	g_page0Infos.MPB5_data.iDATA = CIFEI_OUT_A[4];
	g_page0Infos.MPB6_data.isNewData=1;
	g_page0Infos.MPB6_data.iDATA = CIFEI_OUT_A[5];
	g_page0Infos.MPB7_data.isNewData=1;
	g_page0Infos.MPB7_data.iDATA = CIFEI_OUT_A[6];	
	g_page0Infos.MPB8_data.isNewData=1;
	g_page0Infos.MPB8_data.iDATA = CIFEI_OUT_A[7];	
	//**************************************************	
}
//**************************************************
static void FlushLcddata(uint16_t lcdaddr, uint16_t showdata, uint8_t datalen)
{
	CreateTxFrame(lcdaddr,0X82,showdata, datalen);	
	if(datalen==5)
		 { 
			HAL_UART_Transmit(&huart5,(uint8_t*)s_TxFrame,8,80); 		
		 }
	else
		 {
			HAL_UART_Transmit(&huart5,(uint8_t*)s_TxFrame,10,80); 			
		 }		
}
//*************************************************************************
//static void FlushLcdState(uint16_t lcdaddr, uint16_t showstate, uint8_t datalen)
//{
//	 CreateTxFrame(lcdaddr,0X82,showstate, datalen);		
//   HAL_UART_Transmit(&huart3,(uint8_t*)s_TxFrame,8,60); 	
//}
//*************************************************************************
void FlushLcdPage0(void)
{	
//***********************************************************************************
	if(g_page0Infos.DISP1_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR1, g_page0Infos.DISP1_data.iDATA, 7);
			g_page0Infos.DISP1_data.isNewData = 0;
		}
	if(g_page0Infos.DISP2_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR2, g_page0Infos.DISP2_data.iDATA, 7);
			g_page0Infos.DISP2_data.isNewData = 0;
		}
  //*********************************************************************
	if(g_page0Infos.QB1_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_QB1, g_page0Infos.QB1_data.iDATA, 5);
			g_page0Infos.QB1_data.isNewData = 0;
		}
	if(g_page0Infos.QB2_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_QB2, g_page0Infos.QB2_data.iDATA, 5);
			g_page0Infos.QB2_data.isNewData = 0;
		}
  //*********************************************************************
	if(g_page0Infos.DISP3_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR3, g_page0Infos.DISP3_data.iDATA, 5);
			g_page0Infos.DISP3_data.isNewData = 0;
		}
	if(g_page0Infos.DISP4_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR4, g_page0Infos.DISP4_data.iDATA, 5);
			g_page0Infos.DISP4_data.isNewData = 0;
		}
	if(g_page0Infos.DISP5_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR5, g_page0Infos.DISP5_data.iDATA, 5);
			g_page0Infos.DISP5_data.isNewData = 0;
		}
	if(g_page0Infos.DISP6_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_ADDR6, g_page0Infos.DISP6_data.iDATA, 5);
			g_page0Infos.DISP6_data.isNewData = 0;
		}
  //*********************************************************************
	if(g_page0Infos.MPB1_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB1, g_page0Infos.MPB1_data.iDATA, 7);
			g_page0Infos.MPB1_data.isNewData = 0;
		}
	if(g_page0Infos.MPB2_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB2, g_page0Infos.MPB2_data.iDATA, 7);
			g_page0Infos.MPB2_data.isNewData = 0;
		}
	if(g_page0Infos.MPB3_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB3, g_page0Infos.MPB3_data.iDATA, 7);
			g_page0Infos.MPB3_data.isNewData = 0;
		}
	if(g_page0Infos.MPB4_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB4, g_page0Infos.MPB4_data.iDATA, 7);
			g_page0Infos.MPB4_data.isNewData = 0;
		}
	if(g_page0Infos.MPB5_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB5, g_page0Infos.MPB5_data.iDATA, 7);
			g_page0Infos.MPB5_data.isNewData = 0;
		}
	if(g_page0Infos.MPB6_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB6, g_page0Infos.MPB6_data.iDATA, 7);
			g_page0Infos.MPB6_data.isNewData = 0;
		}
	if(g_page0Infos.MPB7_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB7, g_page0Infos.MPB7_data.iDATA, 7);
			g_page0Infos.MPB7_data.isNewData = 0;
		}
	if(g_page0Infos.MPB8_data.isNewData>0)
		{
			FlushLcddata(LCD_PAGE0_DISP_MPB8, g_page0Infos.MPB8_data.iDATA, 7);
			g_page0Infos.MPB8_data.isNewData = 0;
		}
  //*********************************************************************
}              
//*********************************************************************
void CHENG_lcdPige(uint8_t uPige)
{  //A5 5A 04 80 03 00 08
	uint8_t i,j;
  j=uPige;  
	i=0;
	s_TxFrame[i] = 0xA5; i++;
	s_TxFrame[i] = 0x5A; i++;
	s_TxFrame[i] = 0x04; i++;
	s_TxFrame[i] = 0x80; i++;
	s_TxFrame[i] = 0x03; i++;
	s_TxFrame[i] = 0x00; i++;
	s_TxFrame[i] = j; i++;	
  HAL_UART_Transmit(&huart5,(uint8_t*)s_TxFrame,7,60); 	
 }       
