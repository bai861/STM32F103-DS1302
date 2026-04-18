#include "IOput.h"
#include "lcd.h"
/**************************星一工作室***************************
声明：本程序只供学习使用，未经作者许可，不得用于其它任何用途
型号：STM32F103C8T6
公众号：星一电子工作室			   
B站教程号：星一工作室
***************************星一工作室***************************/ 	  

u8 key1_flag,key2_flag,key3_flag;

void output_init()//????I/O??????
{
GPIO_InitTypeDef GPIO_InitStructure;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
////GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE); //禁用JTAG
//GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE); //禁用JTAG
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; //PC.10  DATA
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_Init(GPIOA, &GPIO_InitStructure);//???GPIOA.10
GPIO_SetBits(GPIOA,GPIO_Pin_10);
}

void input_init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}
void key_scan(void)
{
	if(key1==0)
	{
		delay_ms(50);
		if(key1==0)	
			while(!key1);
		key1_flag=1;
		OLED_Clear();
	}
	if(key2==0)
	{
		delay_ms(50);
		if(key2==0)
			while(!key2);
		key2_flag=1;
	}
	if(key3==0)
	{
		delay_ms(50);
		if(key3==0)	
			while(!key3);
		key3_flag=1;
	}
}
