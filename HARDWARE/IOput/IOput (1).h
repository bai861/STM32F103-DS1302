#ifndef __IOPUT_H 
#define __IOPUT_H  

#include "sys.h" 
#include "delay.h"
#include "lcd.h"

#define key1 PBin(5)
#define key2 PBin(6)
#define key3 PBin(7)

#define BEEP PAout(10)


extern u8 key1_flag,key2_flag,key3_flag;

void output_init(void);
void input_init(void);
void key_scan(void);
#endif

