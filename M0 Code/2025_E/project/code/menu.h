#ifndef _AUTO_MENU_H
#define _AUTO_MENU_H
#include "zf_common_headfile.h"

#define SON_NUM				(8)  //推荐为2的整数倍
extern int16 page_menu;//页
extern int16 aim;
extern int16 menu_mode;
extern int8  select;
extern float K_P,K_I;
extern int32 b_distance;
extern int16 out_time;
extern float Loop_nuum;
extern float K2;
//菜单
void menu(void);

void set_PID_data(void);
void WriteFlashData(void);
void ReadFlashData(void);
void set_SPEED_data(void);
#define Up_      1
#define Down_    2
#define OUT_     3
#define ENTER_   4
#define Mid_     5

#define PID_sector 1
#define B_PID_sector 0

#define PID_Size 20
extern float PID_data[PID_Size];

#define B_PID_Size 40 //12段路
extern float B_PID_DATA[B_PID_Size];

void clear_row(int16 row,int16 column);
int8 Pointer_scrolling(void);

extern uint8 car_flag;
extern int32 integral_avg_encoder;
#define Line       20
#endif /* CODE_MENU_H_ */
