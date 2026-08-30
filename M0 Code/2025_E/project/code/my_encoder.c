#include "zf_common_headfile.h"

volatile int encorder_l = 0;
volatile int encorder_r = 0;
int  A_l= 0;
int  B_l= 0;
int  A_2= 0;
int  B_2= 0;
int  I=0;
float avg_encoder1;
int my_encoder_r = 0,my_encoder_l = 0;
void encorder_get_left()
{  
	   A_l = gpio_get_level(B15);//右电机A相    
	   B_l = gpio_get_level(B18);//右电机B相
			 if(B_l==1)
			 {
			    encorder_l++;
			 }
			 if(B_l==0)
			 {
			   encorder_l--;
			 }
			 
}
void encorder_get_right()
{  
	   A_2 = gpio_get_level(B20);//左电机A相    
	   B_2 = gpio_get_level(B24);//左电机B相

			 if(B_2==0)
			 {
			    encorder_r++;
			 }
			 if(B_2==1)
			 {
			   encorder_r--;
			 }
			 
}


void encorder_exti_handler_right (uint32 state, void *ptr)   //外部计时回调
{
   encorder_get_right();
}

void encorder_exti_handler_left (uint32 state, void *ptr)   //外部计时回调
{
   encorder_get_left();
}

float  avg_encoder= 0;//编码器平均数据
float integral_aencoder = 0;
float lloo = 0;
void encorder_time_handler (uint32 state, void *ptr)
{
   my_encoder_l = encorder_l;
   my_encoder_r = encorder_r;
   avg_encoder = (my_encoder_l + my_encoder_r)/2.0;
   integral_aencoder += avg_encoder;
   avg_encoder1 +=avg_encoder; 
   get_distance();
   get_car_xy();
   encorder_l = 0;
   encorder_r = 0;
   phototube_return();
   car_differ();
   Servo_Ele_Out();
//   if(integral_aencoder>7200)
//   {
//     lloo++;
//     integral_aencoder = 0;
//   }
   Speed_Contorl();
   
}
