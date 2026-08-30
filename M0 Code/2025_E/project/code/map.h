#ifndef _MAP_H_
#define _MAP_H_
#include "zf_common_headfile.h"

#define Break_total 3
#define Break_Size 13

extern unsigned char Break_flag ;
extern float Break_dis [Break_total][Break_Size] ;
extern float Break_angle [Break_total][Break_Size] ;
extern uint8 break_point[Break_total] ;
extern uint8 b_point ;
extern uint8 breka_num  ;
extern uint8 break_gather_flag  ;
extern uint8 break_dispose_flag ;
extern int32 cut1_speed;
void Gather_menu(void);
void Gather_Break (uint8 num);
void Break_dispose (uint8 num);
extern uint16 break_number;
extern  uint16 flag_cut;
extern float Angle;
#endif