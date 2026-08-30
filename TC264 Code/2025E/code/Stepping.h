/*
 * Stepping.h
 *
 *  Created on: 2025年7月21日
 *      Author: old-wood
 */

#ifndef CODE_STEPPING_H_
#define CODE_STEPPING_H_

#include "zf_common_headfile.h"

typedef enum {
    S_VER   = 0,            /* 读取固件版本和对应的硬件版本 */
    S_RL    = 1,            /* 读取读取相电阻和相电感 */
    S_PID   = 2,            /* 读取PID参数 */
    S_VBUS  = 3,            /* 读取总线电压 */
    S_CPHA  = 5,            /* 读取相电流 */
    S_ENCL  = 7,            /* 读取经过线性化校准后的编码器值 */
    S_TPOS  = 8,            /* 读取电机目标位置角度 */
    S_VEL   = 9,            /* 读取电机实时转速 */
    S_CPOS  = 10,           /* 读取电机实时位置角度 */
    S_PERR  = 11,           /* 读取电机位置误差角度 */
    S_FLAG  = 13,           /* 读取使能/到位/堵转状态标志位 */
    S_Conf  = 14,           /* 读取驱动参数 */
    S_State = 15,           /* 读取系统状态参数 */
    S_ORG   = 16,     /* 读取正在回零/回零失败状态标志位 */
}SysParams_t;

#define EN1 P20_0
#define EN2 P20_8
#define Dir1 P22_3//shangxia P21_7 P22_3
#define Dir2 P20_9//P20_9  P22_1
#define Step1 P21_5
#define Step2 P20_7
#define Step1_PWM ATOM1_CH3_P21_5
#define Step2_PWM ATOM2_CH7_P20_7

//激光笔20_1


#define Timer CCU61_CH1

//步进角为1.8°
#define Step_Corner 1.8
#define Num_Pulses 3200
#define Breakdown 32

//步进角为0.9°
//#define Step_Corner 0.9
//#define Num_Pulses 6400
//#define Breakdown 32

//以下三种方式旋转一种使用即可

/*****************************************使用软件延时控制步进电机***********************************************/
void Stepping_Init(void);
void Stepping_Set(uint8 Motor, uint8 Dir, uint32 pulse, uint32 Duration);
void Stepping_Set_Circle(uint8 Motor, uint8 Dir, float Circle, uint32 Duration);

/*****************************************使用PWM控制步进电机***********************************************/
void Stepping_Init_PWM(uint32 Freq);
void Set_Stepper_Freq(uint8 Motor, uint32 Freq);
void Stepping_Set_PWM(uint8 Motor, uint32 Pulse);
void Stepping_Set_Dir(uint8 Motor, uint8 Dir);
void Stepping_Set_Synthesis(uint8 Motor, uint8 Dir, uint32 Freq, uint32 Pulse);
void Stepping_Set_Synthesis_Angle(uint8 Motor, uint32 Freq, float Angle);

/*****************************************使用串口控制步进电机***********************************************/
void Reset_PosZero(uint8 addr);
void Remove_Blocking_Protection(uint8 addr);
void Read_Parameters(uint8 addr, SysParams_t s);
void Modify_Control_Mode(uint8 addr, bool svF, uint8 ctrl_mode);
void En_Control(uint8 addr, bool state, bool snF);
void Speed_Mode(uint8 addr, uint8 dir, uint16 speed, uint8 acc, bool snF);
void Location_Mode(uint8 addr, uint8 dir, uint16 speed, uint8 acc, uint32 clk, bool raF, bool snF);
void Stop_Immediately(uint8 addr, bool snF);
void Machine_Synchronization(uint8 addr);
void Trigger_Return(uint8 addr, uint8 mode, bool snF);
void Interrupt_Trigger_Return(uint8 addr);

extern uint32 duration1, duration2;
extern uint32 circle1, circle2;
extern uint32 H_circle1, H_circle2;
extern uint32 Q_circle1, Q_circle2;
#endif /* CODE_STEPPING_H_ */
