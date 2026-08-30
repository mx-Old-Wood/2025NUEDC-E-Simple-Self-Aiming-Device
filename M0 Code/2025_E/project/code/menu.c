
#include "zf_common_headfile.h"
float K1 = 0;
float K2 = 0;
float K3 = 0;
float Base_P = 0;
float ele_D = 0;

float Dir_P = 0;
float Dir_D = 0;
uint8 button1=0,button2=0,button3=0,button4=0;
uint8 first_in_page_flag = 0;
uint8 is_clear_flag=0;

uint8* p_index_xy_dad,*p_index_xy_son;

uint8 DAD_NUM=1;

float PID_data[PID_Size];
float B_PID_DATA[B_PID_Size];

int16 menu_mode=0;            //模式
int8  select=0;
int16 aim=1;            //指针的行数
int16 mode_aim=1;
int8 mode_select=0;

int16 page_menu=1;
uint16 delt=0,last_delt=0;    //流水屏用

int16 out_time=0;



int8 scrolling;
float K_P,K_I;

uint8 car_flag = 1;//写菜单

//积分变量
int32 integral_avg_encoder=0;//编码器平均数据积分
float integral_L_encoder =0;//左编码器数据积分
float integral_R_encoder=0;//右编码器平均数据积分
float integral_imu660ra_gyro_z=0;//陀螺仪y角速度积分
void menu()
{
    ips200_clear(); //清屏
    aim=1;   //箭头坐标初始化
    menu_mode=0;
    ReadFlashData();
    while(1)
    {    
        key = key_scan();
        if(key == OUT_)   { ips200_clear();   break;}
        if(menu_mode==0)
        {
        /***************显示第一级菜单**************/
            ips200_show_string(105,0,"MENU");
            ips200_show_string(0,20*1,"PID_Set");                //PID调节
            //ips200_show_string(0,20*2,"Gather");                //元素
//            ips200_show_string(0,20*3,"Special");                //speed调节
//            ips200_show_string(0,20*4,"RACE");                //GPS
//            ips200_show_string(0,20*5,"RTK2");                //GPS
//            ips200_show_string(0,20*6,"Reset");            //重置

            ips200_show_string(220,(uint16)aim*20,"<<");        //显示箭头
        /************上下移动箭头,选择功能************/
        }
       
       scrolling=Pointer_scrolling();
       if(key == Up_ ||scrolling==1)
       {
           scrolling=0;
           if(--aim <1 )
           {
               aim = 6;
           }
           if(aim == 6)clear_row(1,220);
           else clear_row(aim+1,220);
       }
       else if(key == Down_||scrolling==-1)
       {
           scrolling=0;
           if(++aim >6 )
           {
               aim = 1;
            }
           if(aim == 1)clear_row(6,220);
           else clear_row(aim-1,220);
       }
       /***************进入第二级菜单*************/
       if(key == ENTER_ && aim == 1)    //PID设置
       {menu_mode=1;set_PID_data();}
//       else if(key == ENTER_ && aim == 2)    //Gather
//       {menu_mode=2;Gather_menu();}
//       else if(key == ENTER_ && aim == 3)    //Special
//       {menu_mode=3;set_STREE_data();}
//       else if(key == ENTER_ && aim == 4 )    //FLAG设置
//        {menu_mode=4;FLAG_set();}
//       else if(key == ENTER_ && aim == 5)    //FLAG设置
//        {menu_mode=5;exist_point();}
//       else if(key == ENTER_ && aim == 6)    //RESET设置
//        {menu_mode=5;Reset_data();}
      }
}

int8 number=0;
float Loop_nuum = 0;
void set_PID_data()
{
       aim=1;            //指针坐标重新设置
       ips200_clear(); //清屏
       while(1)
       {
                                 ips200_show_string(95,0,"PID_set");

         ips200_show_string(0,20*1,"Loop_num:");            ips200_show_float(120,20*1,PID_data[0],2,4);
         ips200_show_string(0,20*2,"mode:");            ips200_show_float(120,20*2,PID_data[1],2,4);
         ips200_show_string(0,20*3,"K3:");            ips200_show_float(120,20*3,PID_data[2],3,2);
         ips200_show_string(0,20*4,"Base_P:");            ips200_show_float(120,20*4,PID_data[3],3,3);///
         ips200_show_string(0,20*5,"ele_D:");            ips200_show_float(120,20*5,PID_data[4],3,2);
         ips200_show_string(0,20*6,"Dir_P:");         ips200_show_float(120,20*6,PID_data[5],2,3);
         ips200_show_string(0,20*7,"Dir_D:");                 ips200_show_float(120,20*7,PID_data[6],3,3);
         ips200_show_string(0,20*8,"Break_Flag:");             ips200_show_int(120,20*8,PID_data[7],2);   ips200_show_int(160,20*8,(PID_data[7] - 1),2);
         //ips200_show_string(0,20*8,"Break_Flag:");                 ips200_show_float(120,20*8,PID_data[7],5,3);
         ips200_show_string(0,20*9,"flag_cut:");                 ips200_show_float(120,20*9,PID_data[8],5,4);
         ips200_show_string(0,20*10,"RTK_D:");                 ips200_show_float(120,20*10,PID_data[9],5,3);
         ips200_show_string(0,20*11,"RTK_gD:");                 ips200_show_float(120,20*11,PID_data[10],5,3);
         
              if(select==0)
                  ips200_show_string(220,(uint16)aim*20,"<<");                      //显示箭头
              if(select==1)
                  ips200_show_string(220,(uint16)aim*20,"~*");                      //显示选中箭头

               key = key_scan();
               scrolling=Pointer_scrolling();
          if(select==0)
          {
              if(key == Up_||scrolling==1)
               {
                   scrolling=0;
                   if(--aim <1 )
                   {
                       aim = 11;
                   }
                   if(aim == 11)clear_row(1,220);
                   else clear_row(aim+1,220);
               }
               else if(key == Down_||scrolling==-1)
               {
                   scrolling=0;
                   if(++aim >11 )
                   {
                       aim = 1;
                    }
                   if(aim == 1) clear_row(11,220);
                   else clear_row(aim-1,220);
               }
               if((key == ENTER_ && aim == 12)||(select==0&&key == OUT_ ))    //箭头位于第一行时，按中间键时回到主菜单
                {
                    ips200_clear(); //清屏
                    aim=1;
                    menu_mode=0;
                    WriteFlashData();
                    ReadFlashData();
                    break;
                }
               if(key == ENTER_ && aim !=12) {select=1;out_time=1;}
          }

              if(select==1)
              {//左减右加
               if(aim==1)
               {
                   if(key==Down_)
                    PID_data[0]-=1;
                    if(key==Up_)
                    PID_data[0]+=1;
                    //PID_data[0]+=((int)R_encoder/50)*0.001;
               }
               else if(aim==2)
               {
                   if(key==Down_)
                   PID_data[1]-=1;
                   if(key==Up_)
                   PID_data[1]+=1;
                   //PID_data[1]+=((int)R_encoder/50)*0.001;
               }
               else if(aim==3)
               {
                   if(key==Down_)
                   PID_data[2]-=0.01;

                   if(key==Up_)
                   PID_data[2]+=0.01;
                   //PID_data[2]+=((int)R_encoder/50)*0.01;

               }
               else if(aim==4)
               {

                   if(key==Down_)
                   PID_data[3]-=0.001;

                   if(key==Up_)
                   PID_data[3]+=0.001;
                   //PID_data[3]+=((int)R_encoder/50)*0.001;
               }
               else if(aim==5)
               {
                   if(key==Down_)
                   PID_data[4]-=0.01;

                   if(key==Up_)
                   PID_data[4]+=0.01;

                   //PID_data[4]+=((int)R_encoder/50)*0.01;
               }
               else if(aim==6)
                 {
                     if(key==Down_)
                     PID_data[5]-=0.01;

                     if(key==Up_)
                     PID_data[5]+=0.01;

                     //PID_data[5]+=((int)R_encoder/50)*0.01;
                 }
               else if(aim==7)
                 {
                     if(key==Down_)
                     PID_data[6]-=0.01;
                     if(key==Up_)
                     PID_data[6]+=0.01;
                    // PID_data[6]+=((int)R_encoder/50)*0.01;
                 }
             else if(aim==8)
               {   
                   if(key==Down_)
                   PID_data[7]-=1;
                   if(key==Up_)
                   PID_data[7]+=1;
                   //PID_data[7]+=((int)R_encoder/50)*0.01;
               }
             else if(aim==9)
               {            
                   if(key==Down_)
                   PID_data[8]-=1;
                   if(key==Up_)
                   PID_data[8]+=1;
                   //PID_data[8]+=((int)R_encoder/50)*0.001;
               }
               else if(aim==10)
               {  
                   if(key==Down_)
                   PID_data[9]-=0.01;
                   if(key==Up_)
                   PID_data[9]+=0.01;
                   //PID_data[9]+=((int)R_encoder/50)*0.01;
               }
               else if(aim==11)
               {     
                   if(key==Down_)
                   PID_data[10]-=0.01;
                   if(key==Up_)
                   PID_data[10]+=0.01;
                   //PID_data[10]+=((int)R_encoder/50)*0.01;
               }
               
               if(out_time>0) out_time++;
              }
              if(key == OUT_ ||(key == ENTER_&&out_time>5) ){select=0; ips200_clear();out_time=0;}
           }
}
void ReadFlashData()
{
    int16 i;
    int8 flag=0;
       //读PID参数
           /* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
            * PID_data[0]                →
            * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
           flag=0;
           //查询扇区是否有数据
           if(!flash_check(1, PID_sector))
                       {flag=1;}
           //如果有数据则将数据提取出来
           flash_buffer_clear();
           if(flag==0)
           {
               flash_read_page_to_buffer(1, PID_sector );
               for(i=0;i<PID_Size;i++)
               {   
                   PID_data[i] = flash_union_buffer[i].float_type;
                   
               }
           }
           //若没有数据则将原始数据保存到扇区
           else
           {
               PID_data[0]=0;
               PID_data[1]=0.0;
               PID_data[2]=0;
               PID_data[3]=0;
               PID_data[4]=0.00;
               PID_data[5]=0;
               PID_data[6]=0;
               PID_data[7]=0;
               PID_data[8]=0;
               PID_data[9]=0;
               PID_data[10]=0;
               for(i=0;i<PID_Size;i++)
               {
                   flash_union_buffer[i].float_type=PID_data[i];
               }
               flash_write_page_from_buffer (1, PID_sector);
           }
           //将flash内的值取出
           Loop_nuum=PID_data[0];
           K2=PID_data[1];
           K3=PID_data[2];
           Base_P=PID_data[3];
           ele_D=PID_data[4];
           Dir_P=PID_data[5];
           Dir_D =PID_data[6]; 
           Break_flag = PID_data[7]; 
		   flag_cut= PID_data[8];           
               
}

void WriteFlashData()
{
    int16 i;

   //读PID参数
       /* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
        * PID_data[0]                →
        * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
          flash_erase_page(1,PID_sector);    //擦除扇区
          flash_buffer_clear();              //清空数据缓冲区
          for(i=0;i<PID_Size;i++)
          {
              flash_union_buffer[i].float_type=PID_data[i];
          }
          //将flash内的值取出
         flash_write_page_from_buffer (1, PID_sector);  //向指定 FLASH 的扇区的指定页码写入缓冲区的数据

           Loop_nuum=PID_data[0];
           K2=PID_data[1];
           K3=PID_data[2];
           Base_P=PID_data[3];
           ele_D=PID_data[4];
           Dir_P=PID_data[5];
           Dir_D =PID_data[6];
		   Break_flag = PID_data[7]; 
		   flag_cut= PID_data[8];
         
}

float scrolling_count=0;
int8 Pointer_scrolling()
{
    //scrolling_count+=((int)R_encoder/50)*1;
    if(scrolling_count>1) {scrolling_count=0;return 1;}
    else if(scrolling_count<-1) {scrolling_count=0;return -1;}
    else return 0;
}

void clear_row(int16 row,int16 column)
{
    uint16 i,j;
    for (i=row*20;i<(row+1)*20-1;i++)
        for (j=column;j<240;j++)
            ips200_draw_point(j,i,RGB565_BLACK);
}




