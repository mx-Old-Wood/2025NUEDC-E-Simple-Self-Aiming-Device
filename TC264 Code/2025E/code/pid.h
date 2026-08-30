/*
 * PID.h
 *
 *  Created on: 2025年2月26日
 *      Author: 28630
 */

#ifndef CODE_PID_H_
#define CODE_PID_H_

#include "zf_common_typedef.h"
#include "zf_common_headfile.h"

typedef struct Pid_Positional
{
    float P;                      //P参数
    float I;                      //I参数
    float D;                      //D参数
    float KK;                     //前馈系数
    float Err;                    //偏差值
    float Err_Next;               //定义上一个偏差值
    float Set;                    //定义设定值
    float Actual;                 //实际值
    float Out;                    //PID输出
    float increment;              //定义增量
    float proportion;             //PID比例项
    float integration;            //PID积分项
    float differential;           //PID微分项
    float Limit_increment;        //积分限幅
    float Limit_Out;                //PID输出限幅
}Pid_Pos;

typedef struct Pid_Increment
{
    float P;                        //P参数
    float I;                        //I参数
    float D;                        //D参数
    float Err;                      //偏差值
    float Err_Last;                 //定义上上个偏差值
    float Err_Next;                 //定义上一个偏差值
    float QK_k;                    //前馈控制系数
    float Set;                      //定义设定值
    float Actual;                   //实际值
    float Out;                      //电机输出
    float increment;                //定义增量
    float proportion;               //PID比例项
    float integration;              //PID积分项
    float differential;             //PID微分项
    float Limit_increment;          //积分限幅
    float Limit_Out;                //PID输出限幅
}Pid_Inc;

extern Pid_Pos CX, CY;

void Pid_Position(Pid_Pos *pid);
void Pid_Increse(Pid_Inc *pid);
float limit_value(float value,float positive_value,float negative_value);



#endif /* CODE_PID_H_ */
