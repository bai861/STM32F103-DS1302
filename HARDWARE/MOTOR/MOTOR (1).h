#ifndef __MOTOR_H
#define __MOTOR_H
#include "sys.h"


#define IN3 PBout(12)
#define IN4 PBout(13)//13

void motor_init(void);
void TIM_PWM_Init(u16 arr,u16 psc);
void TIM_PWM_Init2(void);
void go(u8 y);
void back(u8 y);
void turn_right(u8 x,u8 y);
void turn_left(u8 x,u8 y);
void stop(void);

#endif
