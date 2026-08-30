/*
 * Stepping.c
 *
 *  Created on: 2025年7月21日
 *      Author: old-wood
 */

#include "zf_common_headfile.h"

//控制电机一共有三种方式,选择其中一种即可,即进行什么初始化就使用什么初始化下对应函数

/*****************************************使用软件延时控制步进电机***********************************************/

//步进电机旋转一圈所需脉冲数(此处为3200个脉冲) = 旋转一圈角度360° / 步距角(此处为1.8°) * 细分数(此处为16细分)
//步进电机转速 = 脉冲频率 * 60 / (360 / 步距角 * 细分数)  单位为RPM

/**
  *  @brief  步进电机初始化(延时)
  *  @param  无
  *  @retval 无
  *  @memo   该初始化对应使用软件延时部分代码实现调控
  **/
void Stepping_Init(void)
{
    gpio_init(EN1, GPO, 1, GPO_PUSH_PULL);             //EN使能引脚
    gpio_init(Step1, GPO, 0, GPO_PUSH_PULL);           //Step步距脉冲引脚
    gpio_init(Dir1, GPO, 0, GPO_PUSH_PULL);            //Dir方向引脚

    gpio_init(EN2, GPO, 1, GPO_PUSH_PULL);             //EN使能引脚
    gpio_init(Step2, GPO, 0, GPO_PUSH_PULL);           //Step步距脉冲引脚
    gpio_init(Dir2, GPO, 0, GPO_PUSH_PULL);            //Dir方向引脚
}

/**
  *  @brief  软件延时
  *  @param  延时时间(单片机执行代码时间)
  *  @retval 无
  *  @memo   对于该延时其依照单片机执行程序的时间位单位进行延时(内部调用)
  **/
void Delay_cnt(int32_t i32Cnt)                          //软件延时,用于产生步距脉冲
{
    while(i32Cnt > 0) { i32Cnt--; }
}

/**
  *  @brief  步进电机设置(脉冲数)
  *  @param  Motor:电机编号
  *  @param  Dir:旋转方向
  *  @param  Pulse:脉冲个数(越大角度越大)
  *  @param  Duration:高低电平持续时间(越小速度越大)
  *  @retval 无
  *  @memo   脉冲个数对应电机旋转多少角度,持续时间对应旋转速度  示例:Stepping_Set(1, 0, 1600, 12800)  控制电机1正方向旋转半圈,脉冲时间为3200个系统执行时间(此函数可以较为细致的控制角度)
  **/
void Stepping_Set(uint8 Motor, uint8 Dir, uint32 Pulse, uint32 Duration)
{
    if (Motor == 1)
    {
        if (Dir == 0)
            gpio_set_level(Dir1, 0);
        else if (Dir == 1)
            gpio_set_level(Dir1, 1);
        for (uint32 i = 0; i < Pulse; i++)
        {
            gpio_set_level(Step1, 1);
            Delay_cnt(Duration);
            gpio_set_level(Step1, 0);
            Delay_cnt(Duration);
        }
    }
    else if (Motor == 2)
    {
        if (Dir == 0)
            gpio_set_level(Dir2, 0);
        else if (Dir == 1)
            gpio_set_level(Dir2, 1);
        for (uint32 i = 0; i < Pulse; i++)
        {
            gpio_set_level(Step2, 1);
            Delay_cnt(Duration);
            gpio_set_level(Step2, 0);
            Delay_cnt(Duration);
        }
    }
}

/**
  *  @brief  步进电机设置(圈数)
  *  @param  Motor: 编号
  *  @param  Dir: 旋转方向
  *  @param  Circle: 旋转圈数
  *  @param  Duration: 高低电平持续时间(越小速度越大)
  *  @retval 无
  *  @memo   持续时间对应旋转速度                     示例:Stepping_Set_Circle(1, 0, 0.5, 12800)  控制电机1正方向旋转半圈脉,冲时间为3200个系统执行时间(此函数可以较好控制旋转距离)
  **/
void Stepping_Set_Circle(uint8 Motor, uint8 Dir, float Circle, uint32 Duration)
{
    if (Motor == 1)
    {
        if (Dir == 0)
            gpio_set_level(Dir1, 0);
        else if (Dir == 1)
            gpio_set_level(Dir1, 1);
        for (uint32 i = 0; i < Circle * 3200; i++)
        {
            gpio_set_level(Step1, 1);
            Delay_cnt(Duration);
            gpio_set_level(Step1, 0);
            Delay_cnt(Duration);
        }
    }
    else if (Motor == 2)
    {
        if (Dir == 0)
            gpio_set_level(Dir2, 0);
        else if (Dir == 1)
            gpio_set_level(Dir2, 1);
        for (uint32 i = 0; i < Circle * 3200; i++)
        {
            gpio_set_level(Step2, 1);
            Delay_cnt(Duration);
            gpio_set_level(Step2, 0);
            Delay_cnt(Duration);
        }
    }
}

/*****************************************使用PWM产生步距脉冲***********************************************/

/*****************************************步进电机1参数***********************************************/
uint32 duration1 = 0;              //脉冲持续时间/ms
uint32 circle1 = 0;                //一圈脉冲持续时间/ms

/*****************************************步进电机2参数***********************************************/
uint32 duration2 = 0;              //脉冲持续时间/ms
uint32 circle2 = 0;                //一圈脉冲持续时间/ms

//不同频率一圈脉冲时间 = 不同步距角对应一圈脉冲数 / 频率 * 1000 ms

/**
  *  @brief  步进电机初始化(PWM)
  *  @param  Freq: PWM频率(此参数会控制电机转速)
  *  @retval 无
  *  @memo   该初始化对应使用PWM部分代码实现调控
  **/
void Stepping_Init_PWM(uint32 Freq)
{
    gpio_init(EN1, GPO, 1, GPO_PUSH_PULL);            //EN使能引脚
    gpio_init(Dir1, GPO, 0, GPO_PUSH_PULL);           //Dir方向引脚
    pwm_init(Step1_PWM, Freq, 0);                     //Step步距脉冲引脚
    circle1 = Num_Pulses * 1000 / Freq * (Breakdown / 16);

    gpio_init(EN2, GPO, 1, GPO_PUSH_PULL);            //EN使能引脚
    gpio_init(Dir2, GPO, 0, GPO_PUSH_PULL);           //Dir方向引脚
    pwm_init(Step2_PWM, Freq, 0);                     //Step步距脉冲引脚
    circle2 = Num_Pulses * 1000 / Freq * (Breakdown / 16);

    pit_init(Timer, 1000);
}

/**
  *  @brief  步进电机设置PWM频率
  *  @param  Motor: 编号
  *  @param  Freq: PWM频率
  *  @retval 无
  *  @memo   此设置目前仅能在电机停止旋转时设置,旋转过程中设置可能导致旋转角度出错        示例:Set_Stepper_Freq(1, 500)  设置控制电机的pwm频率为500
  **/
void Set_Stepper_Freq(uint8 Motor, uint32 Freq)
{
    if (Motor == 1)
    {
        pwm_set_frequency(Step1_PWM, Freq);
        circle1 = Num_Pulses * 1000 / Freq * (Breakdown / 16);
    }
    else if (Motor == 2)
    {
        pwm_set_frequency(Step2_PWM, Freq);
        circle2 = Num_Pulses * 1000 / Freq * (Breakdown / 16);
    }
}

/**
  *  @brief  步进电机设置旋转角度
  *  @param  Motor: 电机编号,
  *  @param  Pulse: 脉冲持续时间(最初定义的durationX为一圈所需脉冲时间,其需持续递增以维持旋转)
  *  @retval 无
  *  @memo   示例:  Stepping_Set_PWM(1, duration1)(此函数放在定时中断中,重点定时建议为1ms); 执行一次duration1= 3200;  控制电机1旋转半圈
  **/
void Stepping_Set_PWM(uint8 Motor, uint32 Pulse)
{
    if (Motor == 1)
    {
        static uint32_t i = 0;
        if (i < Pulse)
        {
            pwm_set_duty(Step1_PWM, 5000);
            i++;
        }
        else if (i >= Pulse)
        {
            pwm_set_duty(Step1_PWM, 0);
            duration1 = 0;
            i = 0;
        }
    }
    else if (Motor == 2)
    {
        static uint32_t j = 0;
        if (j < Pulse)
        {
            pwm_set_duty(Step2_PWM, 5000);
            j++;
        }
        else if (j >= Pulse)
        {
            pwm_set_duty(Step2_PWM, 0);
            duration2 = 0;
            j = 0;
        }
    }
}

void Stepping_Set_Dir(uint8 Motor, uint8 Dir)
{
    if (Motor == 1)
    {
        if (Dir == 0)
            gpio_set_level(Dir1, 0);
        else if (Dir == 1)
            gpio_set_level(Dir1, 1);
    }
    else if (Motor == 2)
    {
        if (Dir == 0)
            gpio_set_level(Dir2, 0);
        else if (Dir == 1)
            gpio_set_level(Dir2, 1);
    }
}

void Stepping_Set_Synthesis(uint8 Motor, uint8 Dir, uint32 Freq, uint32 Pulse)
{
    Stepping_Set_Dir(Motor, Dir);
    Set_Stepper_Freq(Motor, Freq);
    switch (Motor)
    {
        case 1:
            duration1 = Pulse;
            Stepping_Set_PWM(1,duration1);
            break;
        case 2:
            duration2 = Pulse;
            Stepping_Set_PWM(2,duration2);
            break;
        default:
            break;
    }
}

void Stepping_Set_Synthesis_Angle(uint8 Motor, uint32 Freq, float Angle)
{
    uint8 Dir = 0;
    if (Angle < 0 && Motor == 1)
        Dir = 1;
    else if (Angle > 0 && Motor == 2)
        Dir = 1;
    Stepping_Set_Dir(Motor, Dir);
    Set_Stepper_Freq(Motor, Freq);
    switch (Motor)
    {
        case 1:
            duration1 = fabs(Angle) / 360.0 * circle1;
            break;
        case 2:
            duration2 = fabs(Angle) / 360.0 * circle2;
            break;
        default:
            break;
    }
}



void Stepping_Set_Synthesis_Angle1(uint8 Motor, uint32 Freq, float Angle)
{
    uint8 Dir = 0;
    if (Angle < 0 && Motor == 1)
        Dir = 1;
    else if (Angle > 0 && Motor == 2)
        Dir = 1;
    switch (Motor)
    {
        case 1:
            duration1 = fabs(Angle) / 360.0 * circle1;
            break;
        case 2:
            duration2 = fabs(Angle) / 360.0 * circle2;
            break;
        default:
            break;
    }
    Location_Mode(1, Dir, 1, 1, duration1, false, false);
    Location_Mode(2, Dir, 1, 1, duration2, false, false);

}

//float Draw_Line_xy(uint16 Freq_x, uint16 Freq_y, uint8 Dir_x, uint8 Dir_y, uint32 Pulse)
//{
//    Stepping_Set_Synthesis(1, Dir_y, Freq_y, Pulse);
//    Stepping_Set_Synthesis(2, Dir_x, Freq_y, Pulse);
//    return Freq_y / Freq_x;
//}

/*****************************************使用串口控制步进电机***********************************************/

//步进电机的串口控制初始化在step_uart文件中,请去其中获取串口控制初始化再使用下列函数(void Step_Uart_Init(void))

/**
  *  @brief  将当前位置清零
  *  @param  addr：电机地址
  *  @retval 无
  *  @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  **/
void Reset_PosZero(uint8 addr)
{
    uint8 CMD[4] = {0};

    //装载命令
    CMD[0] = addr;                      //地址
    CMD[1] = 0x0A;                      //功能码
    CMD[2] = 0x6D;                      //辅助码
    CMD[3] = 0x6B;                      //校验字节

    //发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  *  @brief  解除堵转保护
  *  @param  addr：电机地址
  *  @retval 无
  *  @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  **/
void Remove_Blocking_Protection(uint8 addr)
{
    uint8 CMD[4] = {0};

    //装载命令
    CMD[0] = addr;                      //地址
    CMD[1] = 0x0E;                      //功能码
    CMD[2] = 0x52;                      //辅助码
    CMD[3] = 0x6B;                      //校验字节

    //发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  *  @brief  读取系统参数
  *  @param  addr：电机地址
  *  @param  s：系统参数类型
  *  @retval 无
  *  @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  **/
void Read_Parameters(uint8 addr, SysParams_t s)
{
    uint8 i = 0;
    uint8 CMD[3] = {0};

    // 装载命令
    CMD[i] = addr; ++i;                   // 地址

    switch(s)                             // 功能码
    {
      case S_VER  : CMD[i] = 0x1F; ++i; break;                          //读取固件硬件版本
      case S_RL   : CMD[i] = 0x20; ++i; break;                          //读取相电感和相电阻
      case S_PID  : CMD[i] = 0x21; ++i; break;                          //读取位置环PID参数
      case S_VBUS : CMD[i] = 0x24; ++i; break;                          //读取总线电压
      case S_CPHA : CMD[i] = 0x27; ++i; break;                          //读取相电流
      case S_ENCL : CMD[i] = 0x31; ++i; break;                          //读取校准后编码器值
      case S_TPOS : CMD[i] = 0x33; ++i; break;                          //读取电机目标位置
      case S_VEL  : CMD[i] = 0x35; ++i; break;                          //读取电机实时转速
      case S_CPOS : CMD[i] = 0x36; ++i; break;                          //读取电机实时位置
      case S_PERR : CMD[i] = 0x37; ++i; break;                          //读取电机位置误差
      case S_FLAG : CMD[i] = 0x3A; ++i; break;                          //读取电机状态标志位
      case S_ORG  : CMD[i] = 0x3B; ++i; break;                          //读取回零状态标志位
      default: break;
    }

    CMD[i] = 0x6B; ++i;                   // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  *  @brief  修改开环/闭环控制模式
  *  @param  addr：电机地址
  *  @param  svF：是否存储标志，false为不存储，true为存储
  *  @param  ctrl_mode：控制模式（对应屏幕上的P_Pul菜单），0是关闭脉冲输入引脚，1是开环模式，2是闭环模式，3是让En端口复用为多圈限位开关输入引脚，Dir端口复用为到位输出高电平功能
  *  @retval 无
  *  @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  **/
void Modify_Control_Mode(uint8 addr, bool svF, uint8 ctrl_mode)
{
    uint8 CMD[6] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0x46;                       // 功能码
    CMD[2] =  0x69;                       // 辅助码
    CMD[3] =  svF;                        // 是否存储标志，false为不存储，true为存储
    CMD[4] =  ctrl_mode;                  // 控制模式（对应屏幕上的P_Pul菜单），0是关闭脉冲输入引脚，1是开环模式，2是闭环模式，3是让En端口复用为多圈限位开关输入引脚，Dir端口复用为到位输出高电平功能
    CMD[5] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  *  @brief  使能信号控制
  *  @param  addr:电机地址
  *  @param  state：使能状态，true为使能电机，false为关闭电机
  *  @param  snF：多机同步标志 ，false为不启用，true为启用
  *  @retval 无
  *  @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  **/
void En_Control(uint8 addr, bool state, bool snF)
{
    uint8 CMD[6] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0xF3;                       // 功能码
    CMD[2] =  0xAB;                       // 辅助码
    CMD[3] =  (uint8_t)state;             // 使能状态
    CMD[4] =  snF;                        // 多机同步运动标志
    CMD[5] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  速度模式
  * @param  addr：电机地址
  * @param  dir ：方向       ，0为CW，其余值为CCW
  * @param  speed ：速度       ，范围0 - 5000RPM
  * @param  acc ：加速度     ，范围0 - 255，注意：0是直接启动
  * @param  snF ：多机同步标志，false为不启用，true为启用
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Speed_Mode(uint8 addr, uint8 dir, uint16 speed, uint8 acc, bool snF)
{
    uint8 CMD[8] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0xF6;                       // 功能码
    CMD[2] =  dir;                        // 方向
    CMD[3] =  (uint8_t)(speed >> 8);      // 速度(RPM)高8位字节
    CMD[4] =  (uint8_t)(speed >> 0);      // 速度(RPM)低8位字节
    CMD[5] =  acc;                        // 加速度，注意：0是直接启动
    CMD[6] =  snF;                        // 多机同步运动标志
    CMD[7] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  位置模式
  * @param  addr：电机地址
  * @param  dir ：方向        ，0为CW，其余值为CCW
  * @param  speed ：速度(RPM)   ，范围0 - 5000RPM
  * @param  acc ：加速度      ，范围0 - 255，注意：0是直接启动
  * @param  clk ：脉冲数      ，范围0- (2^32 - 1)个
  * @param  raF ：相位/绝对标志，false为相对运动，true为绝对值运动
  * @param  snF ：多机同步标志 ，false为不启用，true为启用
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Location_Mode(uint8 addr, uint8 dir, uint16 speed, uint8 acc, uint32 clk, bool raF, bool snF)
{
    uint8 CMD[13] = {0};

    // 装载命令
    CMD[0]  =  addr;                      // 地址
    CMD[1]  =  0xFD;                      // 功能码
    CMD[2]  =  dir;                       // 方向
    CMD[3]  =  (uint8_t)(speed >> 8);     // 速度(RPM)高8位字节
    CMD[4]  =  (uint8_t)(speed >> 0);     // 速度(RPM)低8位字节
    CMD[5]  =  acc;                       // 加速度，注意：0是直接启动
    CMD[6]  =  (uint8_t)(clk >> 24);      // 脉冲数(bit24 - bit31)
    CMD[7]  =  (uint8_t)(clk >> 16);      // 脉冲数(bit16 - bit23)
    CMD[8]  =  (uint8_t)(clk >> 8);       // 脉冲数(bit8  - bit15)
    CMD[9]  =  (uint8_t)(clk >> 0);       // 脉冲数(bit0  - bit7 )
    CMD[10] =  raF;                       // 相位/绝对标志，false为相对运动，true为绝对值运动
    CMD[11] =  snF;                       // 多机同步运动标志，false为不启用，true为启用
    CMD[12] =  0x6B;                      // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  立即停止（所有控制模式都通用）
  * @param  addr  ：电机地址
  * @param  snF   ：多机同步标志，false为不启用，true为启用
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Stop_Immediately(uint8 addr, bool snF)
{
    uint8 CMD[5] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0xFE;                       // 功能码
    CMD[2] =  0x98;                       // 辅助码
    CMD[3] =  snF;                        // 多机同步运动标志
    CMD[4] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  多机同步运动
  * @param  addr  ：电机地址
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Machine_Synchronization(uint8 addr)
{
    uint8 CMD[4] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0xFF;                       // 功能码
    CMD[2] =  0x66;                       // 辅助码
    CMD[3] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  触发回零
  * @param  addr   ：电机地址
  * @param  o_mode ：回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  * @param  snF   ：多机同步标志，false为不启用，true为启用
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Trigger_Return(uint8 addr, uint8 mode, bool snF)
{
    uint8 CMD[5] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0x9A;                       // 功能码
    CMD[2] =  mode;                       // 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
    CMD[3] =  snF;                        // 多机同步运动标志，false为不启用，true为启用
    CMD[4] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

/**
  * @brief  强制中断并退出回零
  * @param  addr  ：电机地址
  * @retval 无
  * @memo   串口返回:地址 + 功能码 + 命令状态 + 校验字节
  */
void Interrupt_Trigger_Return(uint8 addr)
{
    uint8 CMD[4] = {0};

    // 装载命令
    CMD[0] =  addr;                       // 地址
    CMD[1] =  0x9C;                       // 功能码
    CMD[2] =  0x48;                       // 辅助码
    CMD[3] =  0x6B;                       // 校验字节

    // 发送命令
    uart_write_buffer(UART_2, CMD, sizeof(CMD));
}

//未完成移植,仅做占位使用

void draw_xie(float x1,float y1,float x2,float y2)//输入的是脉冲坐标
{
    float static diff_x;
    float static diff_y;
    float static k;
    int measure=2;
    int delaytime=10;//10ms已经合适了


    //duration2是y  duration1是x
    diff_x=x1-x2;
    diff_y=y1-y2;

    k=diff_y/diff_x;

    Set_Stepper_Freq(1, 50);
    Set_Stepper_Freq(2, 50);

    if(diff_x>=0)
    Stepping_Set_Dir(1, 0);
    else
    Stepping_Set_Dir(1, 1);

    if(diff_y>=0)
    Stepping_Set_Dir(2, 1);
    else
    Stepping_Set_Dir(2, 0);

    if(diff_x!=0&&diff_y!=0){
        if(abs(diff_y)>abs(diff_x)){
            if(x2>x1){
            for(int i=x1;i<=x2;i+=measure){
            duration1 += measure;
            duration2 +=abs(k)*measure;
            system_delay_ms(delaytime);
                }
            }

            if(x2<x1){
            for(int i=x2;i<=x1;i+=measure){
            duration1 += measure;
            duration2 +=abs(k)*measure;
            system_delay_ms(delaytime);
                }
            }
        }

        if(abs(diff_y)<abs(diff_x)){
            if(y2>y1){
            for(int i=y1;i<=y2;i+=measure){
            duration2 += measure;
            duration1 +=measure/abs(k);
            system_delay_ms(delaytime);
                }
            }

            if(y1>y2){
            for(int i=y2;i<=y1;i+=measure){
            duration2 += measure;
            duration1 +=measure/abs(k);
            system_delay_ms(delaytime);
                }
            }
        }
    }

    if(diff_x==0){
            if(y2>y1){
            for(int i=y1;i<=y2;i+=measure){
            duration2 += measure;
            system_delay_ms(delaytime);
                }
            }

            if(y2<y1){
            for(int i=y2;i<=y1;i+=measure){
            duration2 += measure;
            system_delay_ms(delaytime);
                }
            }
        }


    if(diff_y==0){
            if(x2>=x1){
            for(int i=x1;i<=x2;i+=measure){
            duration1 += measure;
            system_delay_ms(delaytime);
                }
            }

            if(x2<x1){
            for(int i=x2;i<=x1;i+=measure){
            duration1 += measure;
            system_delay_ms(delaytime);
                }
            }
    }
}
