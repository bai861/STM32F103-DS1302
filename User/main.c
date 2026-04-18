#include "stm32f10x.h"                  // Device header
#include "delay.h"
#include "lcd.h"
#include "ds1302.h"
#include "IOput.h"
#include "MOTOR.h"                      // 电机控制库
#include "timer.h"
#include "jq8400.h"   

/**************************星一工作室***************************
声明：本程序只供学习使用，未经作者许可，不得用于其它任何用途
型号：STM32F103C8T6
公众号：星一电子工作室			   
B站教程号：星一工作室
***************************星一工作室***************************/ 	  



u8 show_flag, show1_flag,speed_flag,count,count1,km,shi,ge,song,close_flag=0;
extern u8 timecount;
u16 money;



void showtime(void)
{
	ds1032_read_realTime();         //??????
	OLED_ShowNum(0,4,TimeData.year,4,16);
	OLED_ShowString(35,4,"/",16);
	OLED_ShowNum(43,4,TimeData.month,2,16);
	OLED_ShowString(60,4,"/",16);

	OLED_ShowNum(70,4,TimeData.day,2,16);
	
	OLED_ShowNum(0,6,TimeData.hour,2,16);
	OLED_ShowString(20,6,":",16);

	OLED_ShowNum(30,6,TimeData.minute,2,16);
	OLED_ShowString(50,6,":",16);

	OLED_ShowNum(60,6,TimeData.second,2,16);
	
}

void show_change_time(void)
{
	OLED_ShowString(0,4,"20",16);
	OLED_ShowNum(16,4,lssj.year,2,16);
	OLED_ShowString(35,4,"/",16);
	OLED_ShowNum(43,4,lssj.month,2,16);
	OLED_ShowString(60,4,"/",16);

	OLED_ShowNum(70,4,lssj.day,2,16);
	
	OLED_ShowNum(0,6,lssj.hour,2,16);
	OLED_ShowString(20,6,":",16);

	OLED_ShowNum(30,6,lssj.minute,2,16);
	OLED_ShowString(50,6,":",16);

	OLED_ShowNum(60,6,lssj.second,2,16);
	
	Delay_50ms(2);
}

int main (void)
{
	delay_init();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	OLED_Init();
	delay_ms(1);
	OLED_Clear();
	motor_init();                       // 初始化电机
	TIM_PWM_Init(100, 8);
	TIM2_Int_Init(71,9999);
	ds1302_gpio_init();
	input_init();
	USART_Config();
	playsong(1);
	while(1)
	{
		if(timecount>=100)
		{
			timecount=0;
			count++;
			if(count>=10)
			{
				count=0;
				count1++;
			}
				
		}
		key_scan();
		if (key1_flag == 1 && show_flag == 0) 
        {
            key1_flag = 0;
            show1_flag++;
            if (show1_flag >= 3)
                show1_flag = 0;
        }

        // 时间修改页面
        if (show1_flag == 1) 
        {
            if (key2_flag == 1)
            {
                key2_flag = 0;
                show_flag++;
            }
            if (show_flag == 7)
            {
                show_flag = 0;
                lssj.month = (lssj.month / 10 * 16) + (lssj.month % 10);
                lssj.day = (lssj.day / 10 * 16) + (lssj.day % 10);
                lssj.hour = (lssj.hour / 10 * 16) + (lssj.hour % 10);
                lssj.minute = (lssj.minute / 10 * 16) + (lssj.minute % 10);
                lssj.second = (lssj.second / 10 * 16) + (lssj.second % 10);
                lssj.year = lssj.year;
                ds1032_init();
            }

            // 显示和修改时间各部分
            switch (show_flag)
            {
                case 0:
                    showtime();
                    lssj.year = TimeData.year - 2000;
                    lssj.month = TimeData.month;
                    lssj.day = TimeData.day;
                    lssj.hour = TimeData.hour;
                    lssj.minute = TimeData.minute;
                    lssj.second = TimeData.second;
                    lssj.week = TimeData.week;
                    break;
                case 1:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.year++;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.year--;
                    }
                    if (lssj.year > 100)
                        lssj.year = 0;
                    OLED_ShowChar(24, 4, '_', 16);
                    Delay_50ms(2);
                    break;
                case 2:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.month++;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.month--;
                    }
                    if (lssj.month > 12)
                        lssj.month = 1;
                    if (lssj.month < 1)
                        lssj.month = 12;
                    OLED_ShowChar(51, 4, '_', 16);
                    Delay_50ms(2);
                    break;
                case 3:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.day++;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.day--;
                    }
                    if (lssj.day > 31)
                        lssj.day = 1;
                    if (lssj.day < 1)
                        lssj.day = 31;
                    OLED_ShowChar(78, 4, '_', 16);
                    Delay_50ms(2);
                    break;
                case 4:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.hour++;
                        if (lssj.hour > 23)
                            lssj.hour = 0;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.hour--;
                        if (lssj.hour > 200)
                            lssj.hour = 23;
                    }
                    OLED_ShowChar(8, 6, '_', 16);
                    Delay_50ms(2);
                    break;
                case 5:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.minute++;
                        if (lssj.minute > 59)
                            lssj.minute = 0;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.minute--;
                        if (lssj.minute > 200)
                            lssj.minute = 59;
                    }
                    OLED_ShowChar(38, 6, '_', 16);
                    Delay_50ms(2);
                    break;
                case 6:
                    show_change_time();
                    if (key1_flag == 1)
                    {
                        key1_flag = 0;
                        lssj.second++;
                        if (lssj.second > 59)
                            lssj.second = 0;
                    }
                    if (key3_flag == 1)
                    {
                        key3_flag = 0;
                        lssj.second--;
                        if (lssj.second > 200)
                            lssj.second = 59;
                    }
                    OLED_ShowChar(68, 6, '_', 16);
                    Delay_50ms(2);
                    break;
                default:
                    break;
            }
        }

        // 显示信息界面
        if (show1_flag == 0)
				{
					showtime();
					OLED_ShowCH(0,0," 出租车计价系统 ");
					OLED_ShowCH(0,2,"状态:");//空档
					OLED_ShowCH(80,2,"KM:");//空档
					OLED_ShowNum(104,2,count1,2,16);
					if(key2_flag==1)
					{
						speed_flag++;
						key2_flag=0;
						if(speed_flag>=5)
							speed_flag=0;
						close_flag=1;
					}
					if(speed_flag==0)
					{
						
						count1=0;
						OLED_ShowCH(40,2,"休息");
						go(0);
					}
					else if(speed_flag==1)
					{
						if(close_flag==1)
						{
							playsong(2);
							close_flag=0;
						}
						count1=0;
						OLED_ShowCH(40,2,"空档");
						go(80);
					}
					else if(speed_flag==2)
					{
						if(close_flag==1)
						{
							playsong(3);
							close_flag=0;
						}
						OLED_ShowCH(40,2,"低速");
						go(90);
					}
					else if(speed_flag==3)
					{
						if(close_flag==1)
						{
							playsong(4);
							close_flag=0;
						}
						OLED_ShowCH(40,2,"高速");
						go(100);
					}
					else if(speed_flag==4)
					{
						km=count1;
						count1=0;
						OLED_ShowCH(40,2,"结算");
						go(0);
						OLED_Clear();
						show1_flag=2;
						speed_flag=0;
						if((TimeData.hour>=22  && TimeData.hour<=23) || (TimeData.hour>=0 && TimeData.hour<4))
						{
							if(km>=2)
							{
								money=7+(km-2)*4;
							}
							else
							{
								money=7;
							}
						}
						else
						{
							if(km>=2)
							{
								money=5+(km-2)*3;
							}
							else
							{
								money=5;
							}
						}
						shi=money/10;
						ge =money%10;
						song=money+5;
						if(money<10)
						{
							playsong(15);
							Delay_50ms(2000);
							playsong(song);
							Delay_50ms(1000);
							playsong(16);
						}
						if(money>=10 && money<100)
						{
							playsong(15);
							Delay_50ms(2000);
							playsong(shi+5);
							Delay_50ms(1000);
							playsong(5);
							Delay_50ms(1000);
							playsong(ge+5);
							Delay_50ms(1000);
							playsong(16);
						}
						if(money>=100)
						{
							playsong(17);
						}
					}
					
				}
				if(show1_flag==2)
				{
					OLED_ShowCH(0,0,"   结 算 页 面  ");
					
					if(key3_flag==1)
					{
						key3_flag=0;
						show1_flag=0;
						money=0;
						count1=0;
					}
					OLED_ShowCH(0,2,"金额:");
					OLED_ShowNum(40,2,money,3,16);
				}
	}
}
/*
while(key2_flag)
		{
			playsong(1);
			Delay_50ms(6000);
			//温度播报
			if(0<temp && temp<10)
			{
			playsong(wen_ge1);
			Delay_50ms(2000);
			}
			if(10<=temp && temp<20)
			{
			playsong(10);
			Delay_50ms(2000);
			playsong(wen_ge1);
			Delay_50ms(2000);
			}
			if(20<=temp)
			{
			playsong(wen_shi1);
			Delay_50ms(2000);
			playsong(10);
			Delay_50ms(2000);
			playsong(wen_ge1);
			Delay_50ms(2000);
			}
			
			playsong(3);
			Delay_50ms(2000);
			//湿度播报
			if(0<humi && humi<10)
			{
			playsong(shi_ge1);
			Delay_50ms(2000);
			}
			if(10<=humi && humi<20)
			{
			playsong(10);
			Delay_50ms(2000);
			playsong(shi_ge1);
			Delay_50ms(2000);
			}
			if(20<=humi)
			{
			playsong(shi_fen1);
			Delay_50ms(2000);
			playsong(10);
			Delay_50ms(2000);
			playsong(shi_ge1);
			Delay_50ms(2000);
			}
			playsong(2);
//			if(30<=temp<40){
//			playsong(wen_shi);
//			Delay_50ms(2000);
//			playsong(10);
//			Delay_50ms(2000);
//			playsong(wen_ge+10);
//			Delay_50ms(2000);
//			}
//			if(10<=temp<20){
//			playsong(wen_shi);
//			Delay_50ms(2000);
//			playsong(10);
//			Delay_50ms(2000);
//			playsong(wen_ge+10);
//			Delay_50ms(2000);
//			}
	
			
			
			Delay_50ms(4000);
			//推荐穿衣播报
			playsong(4);
			Delay_50ms(4000);
			if(0<temp && temp<=10 && humi>=60){
			playsong(8);
			}
			if(0<temp && temp<=10 && humi<=60){
			playsong(7);
			}
			if(20<temp && temp<=30 ){
			playsong(6);
			}
			if(20<temp && temp<=30 ){
			playsong(5);
			}
			if(30<temp ){
			playsong(9);
			}			
			
			
			key2_flag=0;
		}
*/