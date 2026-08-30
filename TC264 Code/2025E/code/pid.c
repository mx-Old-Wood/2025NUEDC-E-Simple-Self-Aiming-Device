/*
 * pid.c
 *
 *  Created on: 2025年7月22日
 *      Author: Mr.X
 */
/*
 * PID.c
 *
 *  Created on: 2025年2月26日
 *      Author: 28630
 */
#include "zf_common_typedef.h"
#include "zf_common_headfile.h"

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     位置式PID
// 参数说明     void
// 返回参数     void
// 使用示例
// 备注信息    这个函数只是一个模板，使用需要 Pid_Pos 来定义一个结构体，只要是所有的使用位置式PID都可以使用这个函数
//---------------------------------------------------------------------------------------------------------------
void Pid_Position(Pid_Pos *pid)
{
    pid->Err = pid->Set - pid->Actual;

    pid->increment += pid->Err;

    pid->increment = limit_value(pid->increment,pid->Limit_increment,(-pid->Limit_increment));

    pid->proportion =  pid->P * pid->Err;

    pid->integration = pid->I * pid->increment;

    pid->differential = (pid->Err - pid->Err_Next) * pid->D;

    pid->Err_Next= pid->Err;

    pid->Out = pid->proportion  + pid->integration + pid->differential + pid->KK * pid->Set;
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     增量式PID
// 参数说明     void
// 返回参数     void
// 使用示例
// 备注信息    这个函数只是一个模板，使用需要 Pid_Pos 来定义一个结构体，只要是所有的使用增量式PID都可以使用这个函数
//---------------------------------------------------------------------------------------------------------------
void Pid_Increse(Pid_Inc *pid)
{
    pid->Err = pid->Set - pid->Actual;

    pid->proportion = pid->P * (pid->Err - pid->Err_Next);

    pid->integration = pid->I * pid->Err;

    pid->differential = pid->D * (pid->Err - 2*pid->Err_Next + pid->Err_Last);

    pid->increment = pid->proportion + pid->integration + pid->differential;

    pid->Out += pid->increment;

    pid->Out = limit_value(pid->Out , pid->Limit_increment , -pid->Limit_increment);

    pid->Err_Last = pid->Err_Next;

    pid->Err_Next = pid->Err;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     限幅函数
// 参数说明     void
// 返回参数     void
// 使用示例
// 备注信息
//---------------------------------------------------------------------------------------------------------------
float limit_value(float value,float positive_value,float negative_value)
{
    if(value>positive_value)
    {
        value=positive_value;
    }
    if(value<negative_value)
    {
        value=negative_value;
    }
    return value;
}





