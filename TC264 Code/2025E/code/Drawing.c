/*
 * Drawing.c
 *
 *  Created on: 2025年7月28日
 *      Author: old-wood
 */

#include "zf_common_headfile.h"

int start=0;
float Angle_Up, Angle_Down, Angle_Up_Now, Angle_Down_Now;
Pid_Pos CX, CY;

int recognize_mark=0;
int start_mark=0;

float max(float x,float y)
{
    if(x>y)
    {
        return x;
    }
    else
    {
        return y;
    }
}
void Get_Angle(float x,float y)
{
    float d = 1;
    Angle_Up_Now=Angle_Up;
    Angle_Down_Now=Angle_Down;
    Angle_Up = atan(y / d) / PI * 180;
    Angle_Down = atan(x / d) / PI * 180;
}

float Draw_X[Sample + 1] = {0};
float Draw_Y[Sample + 1] = {0};

void Motor_Draw(void)
{
    int dtheta;
    for(int i = 0; i <= Sample; i++)
    {
        Get_Angle(Draw_X[i], Draw_Y[i]);
        Stepping_Set_Synthesis_Angle(1, 500, Angle_Up - Angle_Up_Now);
        Stepping_Set_Synthesis_Angle(2, 500,  Angle_Down - Angle_Down_Now);
        dtheta = (int)fabs(max(Angle_Up - Angle_Up_Now, Angle_Down - Angle_Down_Now));
        system_delay_ms(100);
    }
}

void Circle(float X, float Y, float R)
{
    float Dtheta = 2 * PI / Sample;
    for(int i = 0; i <= Sample; i++)
    {
        Draw_X[i] = X + R * (float)cos(i * Dtheta);
        Draw_Y[i] = Y + R * (float)sin(i * Dtheta);
        printf("X: %f  Y: %f\n", Draw_X[i], Draw_Y[i]);
    }
}

void Sinusoid(float X, float Y, float A, float D)
{
    float Dtheta = 2 * PI / Sample;
    for(int i = 0; i <= Sample; i++)
    {
        Draw_X[i] = X + (D / Sample) * i;
        Draw_Y[i] = Y + A * sin(i * Dtheta);
        printf("X: %f  Y: %f\n", Draw_X[i], Draw_Y[i]);
    }
}

void XY_PID_Init(void)
{
    CX.P = 0.2;//0.2
    CX.I = 0.002;// 0.0015
    CX.D =0.2 ;//0.2
    CX.increment=100;


    CY.P =0.2;
    CY.I = 0.002;
    CY.D = 0.2;
    CY.increment=100;
}
int  count_i=0;

void XY_Output(float X, float Y)//图像中黑框中心x，y
{
    CX.Set = Screen_X;//设定值为屏幕中心点
    CY.Set = Screen_Y+get_motor_offset(get_dis(w,l ));//对y轴进行了补偿，看不懂可以先用下一列调
//    CY.Set = Screen_Y; // 就是这一列

    CX.Actual = X;
    CY.Actual = Y;
    Pid_Position(&CX);
    Pid_Position(&CY);

    if(flam==1)
    {
        count_i++;
        if(count_i>=5)
        recognize_mark=1;
    }
    if(recognize_mark==0)
    {
        pwm_set_frequency(Step2_PWM, 2000);
        duration2+=40;
    }
    else   {
        pwm_set_frequency(Step2_PWM, 1500);


    if(CX.Err==Screen_X&&CY.Err==Screen_Y)
    {
        pwm_set_frequency(Step2_PWM, 1500);
         duration2+=10;
    }


    if(CX.Err!=Screen_X&&CY.Err!=Screen_Y)
    {

    if (CX.Err > 0){
        Stepping_Set_Dir(2, 0);
        duration2+=abs(CX.Out);//x
    }
    else{
        Stepping_Set_Dir(2, 1);
        duration2+=abs(CX.Out);
    }
    if (CY.Err < 0){
        Stepping_Set_Dir(1, 1);
        duration1+=abs(CY.Out);
    }
    else{
        Stepping_Set_Dir(1, 0);
        duration1+=abs(CY.Out);
    }

    if(flam==0)//防止丢线乱跑
    {
        CX.Out=0;
        CY.Out=0;
    }
    if(abs(CX.Err)<=2&&abs(CY.Err)<=2&&flam==1)
            {
            jiguang_on();
            }
    }
    }
}
float get_dis(int px_w,int px_l )
{
    float width=26.4;
    float lenth=18.4;
    float f=560.0;
    float dis1,dis2;
    if(px_w!=0&&px_l!=0)
    {
    dis1 = f*width/(float)px_w;
    dis2 = f*lenth/(float)px_l;
    }
    float dis =(dis1+dis2)/2.0;
    return dis;
}
int w,l;
float get_angle()
{
    float d=4;//cm
    float D = get_dis(w,l );
    float angle = d/26.4*w;
    return angle;

}

float get_motor_offset(float dis)
{
    float jiaoju = 48;//30,偏上给大
    float d=4;
    float off = -(dis-jiaoju)*d/jiaoju;//焦点前，负数，且越来越小，焦点后正数，越来越大，set里给减
    off=off/26.4*w;
    return off;
}

void jiguang_init(void)
{
    gpio_init(jiguang, GPO, 0, GPO_PUSH_PULL);
}

void jiguang_on(void)
{
    gpio_set_level(jiguang, 1);
}
