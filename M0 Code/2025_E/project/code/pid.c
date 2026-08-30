#include "zf_common_headfile.h"
Pid_Inc Right_Pid;
Pid_Inc Left_Pid;
void PID_init()
{
	Right_Pid.Kp = 0;//150
    Right_Pid.Ki = 15;                       //I参数
    Right_Pid.Kd = 0;                       //D参数
    Right_Pid.Err = 0;;                      //偏差值
    Right_Pid.Err_Last = 0;                //定义上上个偏差值
    Right_Pid.Err_Next = 0;                 //定义上一个偏差值
    Right_Pid.Out = 0;                      //电机输出
	Right_Pid.OutputMax= 5000;                //位置式PID输出最大值，用于限幅
	Right_Pid.OutputMin = -5000; 
    Right_Pid.increment= 0;                //定义增量
    Right_Pid.Limit_increment= 5000;          //增量限幅
    Right_Pid.proportion= 0;               //PID比例项
    Right_Pid.integration= 0;              //PID积分项
    Right_Pid.differential= 0;             //PID微分项
	
	
	Left_Pid.Kp = 0;//200
    Left_Pid.Ki = 15;  //45                     //I参数
    Left_Pid.Kd = 0;                       //D参数
    Left_Pid.Err = 0;;                      //偏差值
    Left_Pid.Err_Last = 0;                //定义上上个偏差值
    Left_Pid.Err_Next = 0;                 //定义上一个偏差值
    Left_Pid.Out = 0;                      //电机输出
	Left_Pid.OutputMax= 5000;                //位置式PID输出最大值，用于限幅
	Left_Pid.OutputMin = -5000; 
    Left_Pid.increment= 0;                //定义增量
    Left_Pid.Limit_increment= 5000;          //增量限幅
    Left_Pid.proportion= 0;               //PID比例项
    Left_Pid.integration= 0;              //PID积分项
    Left_Pid.differential= 0;             //PID微分项
	
}

float PID_pos(PID_Pos* pid,float present, float aim)      //////位置式
{

	pid->error = aim - present;

	pid->increment += pid->error;

    pid->increment = limit_value(pid->increment,pid->Limit_increment,(-pid->Limit_increment));

    pid->Last_Error= pid->error;

	pid->output =  pid->Kp * pid->error + pid->Ki * pid->increment + (pid->error - pid->Last_Error) * pid->Kd;
	
	pid->output = pid->output > pid->OutputMax ? pid->OutputMax : pid->output;      

	pid->output = pid->output < pid->OutputMin ? pid->OutputMin : pid->output; 
	
	return pid->output;
	
}

float Pid_Increse(Pid_Inc *pid,float present, float aim)
{
    pid->Err = aim - present;

    pid->proportion = pid->Kp * (pid->Err - pid->Err_Next);

    pid->integration = pid->Ki * pid->Err;

    pid->differential = pid->Kd * (pid->Err - 2*pid->Err_Next + pid->Err_Last);

    pid->increment = pid->proportion + pid->integration + pid->differential;

    pid->increment = limit_value(pid->increment,pid->Limit_increment,(-pid->Limit_increment));

    pid->Out += pid->increment;
	
	pid->Out = pid->Out > pid->OutputMax ? pid->OutputMax : pid->Out;      

	pid->Out = pid->Out < pid->OutputMin ? pid->OutputMin : pid->Out; 

    pid->Err_Last = pid->Err_Next;

    pid->Err_Next = pid->Err;
	
	return pid->Out;
}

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
