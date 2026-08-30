#include "zf_common_headfile.h"
double distance = 0;
double D = 0.065;
#define PI 3.1415826
double Pluse = 181;
double car_x,car_y;
double theita_x=48.12,theita_y=49.3;
double theita_x1=6,theita_y1=8;
double theita_x2=7,theita_y2=6;
double target_x = 0.5,target_y = -0.5,target_z = 0.2;
void get_distance(void)
{  
   distance = avg_encoder1/Pluse*D*PI/2;
}
void get_car_xy(void)
{
  if(distance<1)
	{ 
		car_y = distance;	
	}
	else if(distance>1&&distance<2)
	{
	  car_x = distance-1;
	}
	else if(distance>2&&distance<3)
	{
	  car_y = 1-(distance-2);		
	}
	else if(distance>3&&distance<4)
	{
	  car_x = 1-(distance-3);
	}

}
void get_theita(void)
{
	double  t= 50-car_x;
  if(t<0)
		t=-t;
  theita_x = atan(t/car_y)/PI*180;
	theita_x1 = (int)theita_x/10;//高两位
	theita_x2 = theita_x-theita_x1*10;//地两位 个位和小数点后一维
	theita_x2 = (int)(theita_x2*10);
	double t1 = sqrt(t*t+car_y*car_y);
	theita_y = atan(t1/target_z);
	theita_y1 = (int)theita_y/10;
	theita_y2 = theita_y-theita_y1*10;
	theita_y2 = (int)(theita_y2*10);
}



