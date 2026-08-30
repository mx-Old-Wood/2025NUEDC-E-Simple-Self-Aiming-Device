#include "zf_common_headfile.h"

int16 duty = 0;
float limit_out=7200;
# define R_Pwm PWM_TIM_G0_CH1_B11
# define L_Pwm PWM_TIM_A1_CH0_B4
# define R_Dir B8
# define L_Dir A27
void motor_init()
{
	pwm_init(R_Pwm, 17000, 0);	//右PWM引脚
    pwm_init(L_Pwm, 17000, 0);
	
    gpio_init(R_Dir, GPO, 0, GPO_PUSH_PULL);     //右方向引脚   //1为反转
	gpio_init(L_Dir, GPO, 0, GPO_PUSH_PULL);     //左
	
	gpio_init(B18, GPI, 0, GPI_PULL_UP);
	gpio_init(B24, GPI, 0, GPI_PULL_UP);
	
}

//void motor_set()
//{
//    pwm_set_duty(PWM_TIM_G7_CH1_A27,duty);	
//    pwm_set_duty(PWM_TIM_G6_CH1_B11,duty);	
//}
int16 base_speed = 25;
void Speed_Contorl(void)
{
	if(stop_flag == 1)	//丢线保护
        {
//			pwm_set_duty(L_Pwm,0);
//			pwm_set_duty(R_Pwm,0);
                Pid_Increse(&Right_Pid,my_encoder_r, 0 );//右加（确定符号）
                Pid_Increse(&Left_Pid,my_encoder_l, 0);
			    lloo = 0;
			    temp_lloo = 0;
        }
	if(stop_flag == 0)
	{
	    if(K2 == 1 )//拓展部分
		{
			if(ele_servo.OUT>0 && flag_cut == 0)//左
			{	
			  Pid_Increse(&Right_Pid,my_encoder_r, base_speed );//右加（确定符号）邹：1.7 马：1.8
			  Pid_Increse(&Left_Pid,my_encoder_l,  (base_speed - ele_servo.OUT * 1.8) < 0 ? 0 :base_speed - ele_servo.OUT* 1.7);
			}
			if(ele_servo.OUT <=0 && flag_cut  == 0)
			{
			  Pid_Increse(&Right_Pid,my_encoder_r, (base_speed + ele_servo.OUT * 1.8) < 0 ? 0 :base_speed + ele_servo.OUT* 1.7);
			  Pid_Increse(&Left_Pid,my_encoder_l,  base_speed );
			}		
		}
		
		if(K2 == 0 )
		{
			if(ele_servo.OUT>0 && flag_cut == 0)//左
			{	
			  Pid_Increse(&Right_Pid,my_encoder_r, base_speed );//右加（确定符号）
			  Pid_Increse(&Left_Pid,my_encoder_l,base_speed - ele_servo.OUT * 1.7);
			}
			if(ele_servo.OUT <=0 && flag_cut  == 0)
			{
			  Pid_Increse(&Right_Pid,my_encoder_r, base_speed + ele_servo.OUT * 1.7);
			  Pid_Increse(&Left_Pid,my_encoder_l,  base_speed );
			}		
		}
		

	}	
             motor_pwm();
}


void motor_pwm(void)
{
    if(Left_Pid.Out>0)
    {
        gpio_set_level(L_Dir,1);
//        pwm_set_duty(L_Pwm,(Left_Pid.Out)>limit_out?limit_out:(Left_Pid.Out+530));
        pwm_set_duty(L_Pwm,Left_Pid.Out);
    }
    if(Left_Pid.Out<=0)
    {
        gpio_set_level(L_Dir,0);
//        pwm_set_duty(L_Pwm,(-Left_Pid.Out)>limit_out?limit_out:(-Left_Pid.Out-530));
		pwm_set_duty(L_Pwm,-Left_Pid.Out);
    }
    if(Right_Pid.Out>0)
    {
        gpio_set_level(R_Dir,1);//zou修改原0
        pwm_set_duty(R_Pwm,(Right_Pid.Out));
    }
    if(Right_Pid.Out<=0)
    {
        gpio_set_level(R_Dir,0);
        pwm_set_duty(R_Pwm,(-Right_Pid.Out));
    }
}


