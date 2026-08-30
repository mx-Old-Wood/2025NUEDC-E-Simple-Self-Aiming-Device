#include "zf_common_headfile.h"
uint16 phototube[11]={0};//光电管数组
int point_counter = 0;
float differ = 0;
float L_differ = 0;
float R_differ = 0;
float dif = 0;
int tingche = 0;

void phototube_return(void)
{	  
     	phototube[1] = gpio_get_level(A29);
	    phototube[2] = gpio_get_level(A28);
		phototube[3] = gpio_get_level(A0);
		phototube[4] = gpio_get_level(A1);
		phototube[5] = gpio_get_level(A26);
		phototube[6] = gpio_get_level(A25);
		phototube[7] = gpio_get_level(B6);
		phototube[8] = gpio_get_level(A16);
     	phototube[9] = gpio_get_level(A2);	
		phototube[10] = gpio_get_level(B7);
}

void phototube_test()
{   
	    display();
		ips200_show_uint(20, 0,  phototube[1],2);          
		ips200_show_uint(40, 0,  phototube[2],2); 
		ips200_show_uint(60, 0,  phototube[3],2); 
		ips200_show_uint(80, 0,  phototube[4],2); 
		ips200_show_uint(100,0,  phototube[5],2); 
		ips200_show_uint(120,0,  phototube[6],2);
		ips200_show_uint(140,0,  phototube[7],2);
		ips200_show_uint(160,0,  phototube[8],2);
	    ips200_show_uint(180,0,  phototube[9],2);
		ips200_show_uint(200,0,  phototube[10],2);
}
int16 loose_flag = 0;
int16 loose_flag1 = 0;
int16 my_distance = 0;
int16 stoop = 0;
int16 stoop_distance = 0;
int16 temp_lloo = 0;
int16 temp_dis = 0;
void car_differ(void)
{
   point_counter = 0;
   L_differ = 0;
   R_differ = 0;
   differ = 0;
   if(phototube[1] == 0)//左
   {
	  differ += 6.8;
	  point_counter++;
   }
   if(phototube[2] == 0)//左
   {
	  differ += 4;
	  point_counter++;
   }
   if(phototube[3] == 0)
   {
      differ += 3;
	  point_counter++;
   }  
   if(phototube[4] == 0)
   {
	   differ += 0.6;
	   point_counter++;
   }
   
   
   if(phototube[5] == 0)
   {
	   //differ += 0.6;
	   point_counter++;
   }
   if(phototube[6] == 0)
   {
	   //differ += 0.6;
	   point_counter++;
   }
   
//    if(phototube[5] == 0 && phototube[6] == 0)
//   {
//	   differ = 0;
//       
//	   //point_counter++;
//   }
   

   if(phototube[7] == 0)
   {   
	   differ -= 0.6;
	   point_counter++;
   }
   if(phototube[8] == 0)
   {
      differ -= 3;
	  point_counter++;
   }
   if(phototube[9] == 0)//左
   {
	  differ -= 4;
	  point_counter++;
   }
   if(phototube[10] == 0)
   {
      differ -= 6.8;
	  point_counter++;
   }
   
    if(point_counter >0)
	{
       dif = differ;
	}
	
	if(differ == 4)
   {
	   dif = 6.8;
   }
   if(differ == -7)
   {
	   dif = -3.5;
   }
	if(dif >= 6.8) 
	{
		dif = 6.8;
	}
	if(dif <= -6.8) 
	{
		dif = -6.8;
	}
	if(dif >= 6.8&&tingche==0) 
	{
		tingche = 1;
		
	}
	if(tingche == 1)
	{
		lloo++;	
		temp_lloo = lloo;
		tingche = 2;	
	}
	if(tingche == 2) 	
	{
	    my_distance += avg_encoder;
	}	
	if(my_distance <17*80 && temp_lloo < lloo) //避免多记   马：1200 2700
	{
	    lloo--;	
	}
	//减速
	if(K2 == 1)
	{
		if(dif > 6 && tingche == 2) base_speed = 12;//邹10 马13
		else base_speed = 30;	
	}
	else base_speed = 25;
		
	
	if( my_distance > 17*80)
	{
		tingche = 0;
		my_distance = 0;
	}
   //处理停车
   if(Loop_nuum * 4 == lloo) 
   {  
	  stoop = 1;
      stoop_distance += avg_encoder;
   }
   if(stoop == 1 && stoop_distance>17*50) 
   {
      stop_flag = 1;
	  stoop = 0;
      stoop_distance = 0;
   }
   
}


