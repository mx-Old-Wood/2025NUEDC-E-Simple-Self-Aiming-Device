#include "zf_common_headfile.h"
//此文件代码未使用
unsigned char Break_flag = 0;
float Break_dis [Break_total][Break_Size] = {{0},{0}};
float Break_angle [Break_total][Break_Size] = {{0},{0}};
uint8 break_point[Break_total] = {0};
uint8 breka_num  = 0;
uint8 break_gather_flag  = 0;

void Gather_menu(void)
{
   aim=1;            //指针坐标重新设置
   ips200_clear(); //清屏
   out_time = 0;
   while(1)
   {  
                         ips200_show_string(105,0,"Gather");
      ips200_show_string(0,20*1,"num");   ips200_show_float(120,20*1,breka_num,2,4);
      
      ips200_show_string(0,20*2,"0:");          ips200_show_float(120,20*2,break_point [0],2,4);
      ips200_show_string(0,20*3,"1:");          ips200_show_float(120,20*3,break_point [1],2,4);
      ips200_show_string(0,20*4,"2:");          ips200_show_float(120,20*4,break_point [2],2,4);
      
      key = key_scan();
      
      if(key==Down_)
        breka_num +=1;
      if(key==Up_)
        breka_num -=1;
      breka_num = limit_value(breka_num,2,0);
      
      if(key == ENTER_)      
         Gather_Break (breka_num);
      
      if(out_time > 0) out_time --;
      if(key == OUT_ && out_time == 0)    
        {
              ips200_clear(); //清屏
              select=0;
              aim=1;
              menu_mode=0;
              WriteFlashData();
              ReadFlashData();
              break;
        }
   }
}  

void Gather_Break (uint8 num)
{ 
  uint8 i = 0;
  out_time = 0;
  integral_avg_encoder  = 0;
//  Angle_Z = 0;
  
  break_gather_flag  =  1;
  ips200_clear(); //清屏
  
  while(1)
  {  

    ips200_show_string(0,20*0,"num");   ips200_show_float(160,20*0,breka_num,2,4);
    ips200_show_string(0,20*1,"i");     ips200_show_float(160,20*1,i,2,4);
    //ips200_show_string(0,20*2,"now:");  ips200_show_float(60,20*2,integral_avg_encoder,5,2);    ips200_show_float(160,20*2,Angle_Z,5,2);
    
    ips200_show_string(0,20*3,"0:");    ips200_show_float(60,20*3,Break_dis[num][0],5,2);    ips200_show_float(160,20*3,Break_angle [num][0],5,2);
    ips200_show_string(0,20*4,"1:");    ips200_show_float(60,20*4,Break_dis[num][1],5,2);    ips200_show_float(160,20*4,Break_angle [num][1],5,2);
    ips200_show_string(0,20*5,"2:");    ips200_show_float(60,20*5,Break_dis[num][2],5,2);    ips200_show_float(160,20*5,Break_angle [num][2],5,2);
    ips200_show_string(0,20*6,"3:");    ips200_show_float(60,20*6,Break_dis[num][3],5,2);    ips200_show_float(160,20*6,Break_angle [num][3],5,2);
    ips200_show_string(0,20*7,"4:");    ips200_show_float(60,20*7,Break_dis[num][4],5,2);    ips200_show_float(160,20*7,Break_angle [num][4],5,2);
    ips200_show_string(0,20*8,"5:");    ips200_show_float(60,20*8,Break_dis[num][5],5,2);    ips200_show_float(160,20*8,Break_angle [num][5],5,2);
    ips200_show_string(0,20*9,"6:");    ips200_show_float(60,20*9,Break_dis[num][6],5,2);    ips200_show_float(160,20*9,Break_angle [num][6],5,2);
    ips200_show_string(0,20*10,"7:");   ips200_show_float(60,20*10,Break_dis[num][7],5,2);   ips200_show_float(160,20*10,Break_angle [num][7],5,2);
    ips200_show_string(0,20*11,"8:");   ips200_show_float(60,20*11,Break_dis[num][8],5,2);   ips200_show_float(160,20*11,Break_angle [num][8],5,2);
    ips200_show_string(0,20*12,"9:");   ips200_show_float(60,20*12,Break_dis[num][9],5,2);   ips200_show_float(160,20*12,Break_angle [num][9],5,2);
    ips200_show_string(0,20*13,"10:");  ips200_show_float(60,20*13,Break_dis[num][10],5,2);  ips200_show_float(160,20*13,Break_angle [num][10],5,2);
    ips200_show_string(0,20*14,"11:");  ips200_show_float(60,20*14,Break_dis[num][11],5,2);  ips200_show_float(160,20*14,Break_angle [num][11],5,2);
    ips200_show_string(0,20*15,"12:");  ips200_show_float(60,20*15,Break_dis[num][12],5,2);  ips200_show_float(160,20*15,Break_angle [num][12],5,2);
    
    key = key_scan();
    
    if(key == ENTER_)
    {
        Break_dis [num][i]= integral_avg_encoder;
        //Break_angle [num][i] = Angle_Z;
        integral_avg_encoder  = 0;
        i ++;
    }
    else if(key == OUT_)
    { 
        if(i!= 0) break_point [num]= i-1;
        ips200_clear();
        break_gather_flag  =  0;
        out_time = 5;
        break;
    }
    
  }  
  
}


int32 cut1_speed = 0;
int32 slow_distance = 0;
uint8 slow_flag = 0;


uint8 all_light_count  = 0;
uint8 b_point = 0;
uint8 break_dispose_flag  = 0;
float Angle_K = 0;
int32 break_distance = 0;
uint16 flag_cut= 0;
float Angle = 0;
uint16 break_number= 0;
void Break_dispose (uint8 num)
{  
   if(break_dispose_flag  == 0)
   {
      //Angle_Z = 0;
      b_point = 0;
      all_light_count = 0;
      if(break_point [num]!= 0)
      {  
         break_dispose_flag  = 1;
         
      }  
      else
      {
         break_dispose_flag  = 0;
         break_distance = 0;
         flag_cut = 0;
          
      }  
   }
   
   if(break_dispose_flag  == 1)
   {  
      all_light_count += point_counter; 
      break_distance+= avg_encoder;
           
     if(break_distance  > Break_dis [num][b_point]  )//切点 可以提前
     {  
        break_distance  = 0;
        b_point ++;
        if(b_point > break_point [num])   //超越最大点数 退出
        {
         //  break_dispose_flag  = 0;
           break_distance = 0;
           flag_cut = 0;
           if(Break_flag) //测试标志位
                stop_flag = 1;  
        }
     }
     
     if(b_point + 1 <= break_point [num])
         Angle = Break_angle [num][b_point] + break_distance / Break_dis [num][b_point] * (Break_angle [num][b_point + 1] - Break_angle [num][b_point]) * 0.2;// + 前馈角度
     else
         Angle = Break_angle [num][b_point] ;
     
      if( all_light_count  >= 6 && b_point >= (break_point [num] - 1) )
      {   
          break_dispose_flag  = 0;
          break_distance = 0;
          flag_cut = 0;
          if(Break_flag)//测试标志位
              stop_flag = 1;
          else 
              break_number++;
          
      }
   }
}