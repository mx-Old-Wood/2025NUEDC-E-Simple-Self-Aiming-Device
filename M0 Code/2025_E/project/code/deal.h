#ifndef _DEAL_H_
#define _DEAL_H_
#include "zf_common_headfile.h"
typedef struct
{
    float P;
    float D;
    float P_2;
    float gyro_D;
    float OUT;
    float Actual;
    float Set;
}Servo_Engine;
extern Servo_Engine ele_servo;
extern Servo_Engine angle_servo;

void Servo_Ele_Out();
void Servo_Ele_Init(void);
void Angle_Ele_Out(void);
void flag_dispose();
void Break_judge();
void Spe_dispose();
#endif