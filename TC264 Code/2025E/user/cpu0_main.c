/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/
#include "zf_common_headfile.h"
#include "Step_uart.h"
#include "Stepping.h"
#include "Drawing.h"
#include "Key.h"
#pragma section all "cpu0_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中

int Freq;
Freq=1500;//3000很快，可以第三问，1500已经够了
// **************************** 代码区域 ****************************

int core0_main(void)
{
    clock_init();                   // 获取时钟频率<务必保留>
    debug_init();                   // 初始化默认调试串口
    // 此处编写用户代码 例如外设初始化代码等
//    Stepping_Init();
    Stepping_Init_PWM(Freq);//200稳。频率越高，反应越快   步进电机初始化
    maxicam_uart_init();//     调用maixcam视觉模块时，使用其串口通信初始化
    Key_Init();
    tft180_init();
    XY_PID_Init();//云台x，y轴电机pid初始化
    jiguang_init();//红外激光初始化
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();         // 等待所有核心初始化完毕


    uint8 KeyNum = 10;


    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        KeyNum = Key();//按键扫描
//        jiguang_on();

//duration增加越大，步进电机移动幅度越大，移动幅度和其duration本身大小无关，只和增量有关。运动方向参考类似于8701，给某个引脚高低电平以确定方向
//此处通过按键可以验证duration1，duration2，对应的是哪个电机，以及给什么电平，往哪个方向走，可以参考stepping.h文件里的宏定义
/*中断函数1里面有
        Stepping_Set_PWM(1, duration1);
        Stepping_Set_PWM(2, duration2);
*/

        //注意，中断1里面的是根据图像进行pid循迹，目前已经打开，不需要再关闭
        //对应步进电机接线参照stepping.h文件中
/*
 * #define EN1 P20_0
#define EN2 P20_8
#define Dir1 P22_3//控制上下 可换P21_7
#define Dir2 P22_1//控制左右 可换P20_9
#define Step1 P21_5
#define Step2 P20_7
#define Step1_PWM ATOM1_CH3_P21_5
#define Step2_PWM ATOM2_CH7_P20_7
 */

//        if(KeyNum==1)//xia
//        {
//            gpio_set_level(P21_7, 1);
//            duration1 += 10;//给增量才会动，一直赋值的话是不会动的
//        }
//
//        //右，x减小，errx变大，方向向左
//        //上，y加，erry变小，方向向上
//
//        if(KeyNum==2)//shang
//               {
//                   gpio_set_level(P21_7, 0);//
//                   duration1 += 10;
//               }
//        if(KeyNum==3)//you
//               {
//                   gpio_set_level(P20_9, 1);
//                   duration2 += 10;
//               }
//        if(KeyNum==4)//zuo
//               {
//                   gpio_set_level(P20_9, 0);
//                   duration2 += 10;
//               }
        if(KeyNum==0)//zuo
                  {
            start_mark=1;
                  }

        tft180_show_string(0, 0, "Hello, World!!");


        tft180_show_string(0, 20, "dis:");
        tft180_show_string(0, 40, "off");
        tft180_show_string(0, 60, "du2:");
        tft180_show_string(0, 80, "CYE:");
        tft180_show_string(0, 100, "CX_E:");
        tft180_show_string(0, 120, "CY_E:");
        tft180_show_string(0, 140, "dur2");

        tft180_show_float(60, 20,  get_dis(w,l ), 3,2);
        tft180_show_float(60, 40, get_motor_offset(get_dis(w,l)),3,2);
        tft180_show_int(60, 60, duration2, 5);
        tft180_show_int(60, 80, l, 3);
        tft180_show_float(0, 100, CX.Err, 3, 2);
        tft180_show_float(60, 120, CY.Err, 3, 2);
        tft180_show_int(60, 140, duration2, 3);


        // 此处编写需要循环执行的代码
//        float angle;
//        //y 上电机
//        Stepping_Set_Synthesis(1,0,500,circle1*angle/360);
    }
}

#pragma section all restore
// **************************** 代码区域 ****************************

