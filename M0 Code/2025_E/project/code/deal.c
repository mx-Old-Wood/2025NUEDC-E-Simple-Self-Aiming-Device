#include "zf_common_headfile.h"

Servo_Engine ele_servo;
Servo_Engine angle_servo;
float Angle_differ = 0;
float Angle_last_differ = 0;
float Differ_temp = 0;
float  last_differ=0;
float  l_last_differ=0;
void Servo_Ele_Init(void)
{
  ele_servo.P = 0.0;
  ele_servo.D = 0;
  ele_servo.OUT = 0;
  angle_servo.P = 0;
  angle_servo.D = 0;
  angle_servo.OUT = 0;
}

void Servo_Ele_Out(void)//方向环误差参数PID处理
{
        Differ_temp = fabsf(dif);	
//      if(Differ_temp < 14.0)
//      ele_servo.P = Base_P * 14 / 8.0;
	
        ele_servo.P = 1.5;//-1.4;ele_servo_P	//-1.7
        ele_servo.D=  10; //20 
	    ele_servo.OUT = dif * ele_servo.P + ele_servo.D *(dif - last_differ);
        //ele_servo.OUT = limit_value(ele_servo.OUT , 120 , -120);     
        l_last_differ = last_differ;
        last_differ = dif;
}
void Angle_Ele_Out(void)//方向环误差参数PID处理
{
		
	angle_servo.Actual = Yaw;
    angle_servo.Set = Angle;
    Angle_differ = angle_servo.Set - angle_servo.Actual;        
	angle_servo.P = 0.2;
	angle_servo.D = 1.0;
    angle_servo.OUT = Angle_differ * angle_servo.P + angle_servo.D *(Angle_differ - Angle_last_differ);      
    //angle_servo.OUT = limit_value(angle_servo.OUT , 160 , -160);      
    Angle_last_differ = Angle_differ;
}
void flag_dispose()
{
   if (flag_cut)
   {  
	   
      if(Break_flag) 
          Break_dispose(Break_flag - 1);
      else
          Break_dispose(break_number);
   }
}
int b_distance = 0;
int break_L = 0;
int break_R = 0;
 void Break_judge()
 {

   if(point_counter == 0)
   {      
      break_L+= my_encoder_l;
      break_R+= my_encoder_r;
      
      if( break_L > break_R)
        b_distance = 1.0 * break_R + 0.0 * break_L;
      else
        b_distance = 1.0 * break_L + 0.0 * break_R;
      
        if(b_distance> CM_1 * 3 )
        {
           flag_cut=1;     
           b_distance=0;
        }
    }
   else 
   {
      b_distance=0;
      break_L = 0;
      break_R = 0;
     
   }  
   
}
void Spe_dispose()
{
 if( point_counter  >= 1)
      {   
          flag_cut = 0;  
      }
}