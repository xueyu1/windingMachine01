#if !defined(__MY_TOUCHSCREEN_H)
#define __MY_TOUCHSCREEN_H
#include "stm32f4xx_hal.h"

#define LCD_PAGE0_DISP_ADDR1   (uint16_t)0x4100
#define LCD_PAGE0_DISP_ADDR2   (uint16_t)0x4102

#define LCD_PAGE0_DISP_MPB1    (uint16_t)0x4104
#define LCD_PAGE0_DISP_MPB2    (uint16_t)0x4106
#define LCD_PAGE0_DISP_MPB3    (uint16_t)0x4108
#define LCD_PAGE0_DISP_MPB4    (uint16_t)0x410A
#define LCD_PAGE0_DISP_MPB5    (uint16_t)0x410C
#define LCD_PAGE0_DISP_MPB6    (uint16_t)0x410E
#define LCD_PAGE0_DISP_MPB7    (uint16_t)0x4112
#define LCD_PAGE0_DISP_MPB8    (uint16_t)0x4114

#define LCD_PAGE0_DISP_ADDR3   (uint16_t)0x5100
#define LCD_PAGE0_DISP_ADDR4   (uint16_t)0x5102
#define LCD_PAGE0_DISP_ADDR5   (uint16_t)0x5104
#define LCD_PAGE0_DISP_ADDR6   (uint16_t)0x5106
#define LCD_PAGE0_DISP_ADDR5   (uint16_t)0x5104
#define LCD_PAGE0_DISP_QB1     (uint16_t)0x5108
#define LCD_PAGE0_DISP_QB2     (uint16_t)0x510A

typedef struct
{ 
 	uint8_t isNewData;//0:no, 1:yes
	uint16_t iDATA;//
 }PAGE_0_Show_DATA;

typedef struct
{
	uint8_t isNewData;//0:no, 1:yes
	uint8_t iSTATE;
}PAGE_0_STATE_DATA;

typedef struct
{
		PAGE_0_Show_DATA    DISP1_data;
		PAGE_0_Show_DATA    DISP2_data; 
	
		PAGE_0_Show_DATA    MPB1_data; 
		PAGE_0_Show_DATA    MPB2_data; 
		PAGE_0_Show_DATA    MPB3_data; 
		PAGE_0_Show_DATA    MPB4_data; 
		PAGE_0_Show_DATA    MPB5_data; 
		PAGE_0_Show_DATA    MPB6_data; 
		PAGE_0_Show_DATA    MPB7_data; 
		PAGE_0_Show_DATA    MPB8_data; 
	
		PAGE_0_Show_DATA    DISP3_data; 
		PAGE_0_Show_DATA    DISP4_data; 
		PAGE_0_Show_DATA    DISP5_data; 
		PAGE_0_Show_DATA    DISP6_data; 
		PAGE_0_Show_DATA    QB1_data; 
		PAGE_0_Show_DATA    QB2_data; 
}TOUCH_SCREEN_PAGE_0;

extern uint8_t s_TxFrame[30];

void CreateTxFrame(uint16_t lcdaddr,uint8_t instruction, uint32_t showdata, uint8_t datalen);
void LcdPage0Init(void);
static void FlushLcddata(uint16_t lcdaddr, uint16_t showdata, uint8_t datalen);
static void FlushLcdState(uint16_t lcdaddr, uint16_t showstate, uint8_t datalen);
void FlushLcdPage0(void);
void CHENG_lcdPige(uint8_t uPige);

extern void LcdPage0Init(void);
extern void FlushLcdPage0(void );
extern void CHENG_lcdPige(uint8_t uPige); 

extern volatile TOUCH_SCREEN_PAGE_0 g_page0Infos; 
#endif
