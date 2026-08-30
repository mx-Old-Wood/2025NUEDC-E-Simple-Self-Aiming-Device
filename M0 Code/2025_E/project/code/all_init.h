#ifndef _MY_FLASH_H_
#define _MY_FLASH_H_
#include "zf_common_headfile.h"

void all_initt();
void display();
void huidu();
void key_init1(void);
int key_scan();
extern int16 key;

extern uint16 stop_flag;//停车位标志位       默认停
# define key_1 !gpio_get_level(B0)
# define key_2 !gpio_get_level(B1)
# define key_3 !gpio_get_level(A31)
# define key_4 !gpio_get_level(A30)
# define key_5 !gpio_get_level(A22)

#endif