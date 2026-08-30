/*
 * step_uart.c
 *
 *  Created on: 2025年7月24日
 *      Author: 刘某某
 */

#include "zf_common_headfile.h"

uint8 step_uart_get_data[64];   //发送数据
uint8 step_fifo_get_data[64];   //接收数据
fifo_struct step_uart_data_fifo;
uint8 step_get_data=0;
uint32 step_fifo_data_count=0;

Step_Data Step1_Data, Step2_Data;

void Step_Uart_Init(void)
{
    fifo_init(&step_uart_data_fifo, FIFO_DATA_8BIT, step_uart_get_data, 64);
    uart_init(UART_2,115200,UART2_TX_P10_5,UART2_RX_P10_6);
    uart_rx_interrupt(UART_2, 1);
}

void Step_Read_Buffer(void)
{
    step_fifo_data_count = fifo_used(&step_uart_data_fifo);                                                           // 查看 fifo 是否有数据
    if(step_fifo_data_count != 0)                                                                                     // 读取到数据了
    {
        fifo_read_buffer(&step_uart_data_fifo, step_fifo_get_data, &step_fifo_data_count, FIFO_READ_AND_CLEAN);       // 将 fifo 中数据读出并清空 fifo 挂载的缓冲
        uart_write_string(UART_2, "\r\nUART get data:");                                                            // 输出测试信息
        uart_write_buffer(UART_2, step_fifo_get_data, step_fifo_data_count);                                        // 将读取到的数据发送出去
    }
}

void Step_Uart_rx_interrupt_handler (void)
{
//    get_data = uart_read_byte(UART_INDEX);                                                                          // 接收数据 while 等待式 不建议在中断使用
    uart_query_byte(UART_2, &step_get_data);                                                                          // 接收数据 查询式 有数据会返回 TRUE 没有数据会返回 FALSE
    fifo_write_buffer(&step_uart_data_fifo, &step_get_data, 1);                                                       // 将数据写入 fifo 中
}

void Uart_Receive_Stepping(void)
{
    Step_Read_Buffer();
    switch (step_fifo_get_data[1])
    {
        case 0x1F:                      //固件硬件版本
            break;
        case 0x20:                      //相电感和相电阻
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.R = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
                Step1_Data.L = (step_fifo_get_data[4] << 8) | step_fifo_get_data[5];
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.R = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
                Step2_Data.L = (step_fifo_get_data[4] << 8) | step_fifo_get_data[5];
            }
            break;
        case 0x21:                      //位置环PID参数
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.P = (step_fifo_get_data[2] << 24) | (step_fifo_get_data[3] << 16) | (step_fifo_get_data[4] << 8) | step_fifo_get_data[5];
                Step1_Data.I = (step_fifo_get_data[6] << 24) | (step_fifo_get_data[7] << 16) | (step_fifo_get_data[8] << 8) | step_fifo_get_data[9];
                Step1_Data.D = (step_fifo_get_data[10] << 24) | (step_fifo_get_data[11] << 16) | (step_fifo_get_data[12] << 8) | step_fifo_get_data[13];
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.P = (step_fifo_get_data[2] << 24) | (step_fifo_get_data[3] << 16) | (step_fifo_get_data[4] << 8) | step_fifo_get_data[5];
                Step2_Data.I = (step_fifo_get_data[6] << 24) | (step_fifo_get_data[7] << 16) | (step_fifo_get_data[8] << 8) | step_fifo_get_data[9];
                Step2_Data.D = (step_fifo_get_data[10] << 24) | (step_fifo_get_data[11] << 16) | (step_fifo_get_data[12] << 8) | step_fifo_get_data[13];
            }
            break;
        case 0x24:                      //总线电压
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.V = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.V = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            break;
        case 0x27:                      //相电流
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.i = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.i = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            break;
        case 0x31:                      //校准后编码器值
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.Enc = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.Enc = (step_fifo_get_data[2] << 8) | step_fifo_get_data[3];
            }
            break;
        case 0x33:                      //电机目标位置
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.Loc_Set = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step1_Data.Loc_Set = -Step1_Data.Loc_Set;
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.Loc_Set = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step2_Data.Loc_Set = -Step2_Data.Loc_Set;
            }
            break;
        case 0x35:                      //电机实时转速
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.rpm = (step_fifo_get_data[3] << 8) | step_fifo_get_data[4];
                if (step_fifo_get_data[2] == 1)
                    Step1_Data.rpm = -Step1_Data.rpm;
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.rpm = (step_fifo_get_data[3] << 8) | step_fifo_get_data[4];
                if (step_fifo_get_data[2] == 1)
                    Step2_Data.rpm = -Step2_Data.rpm;
            }
            break;
        case 0x36:                      //电机实时位置
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.Loc_Now = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step1_Data.Loc_Now = -Step1_Data.Loc_Now;
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.Loc_Now = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step2_Data.Loc_Now = -Step2_Data.Loc_Now;
            }
            break;
        case 0x37:                      //电机位置误差
            if (step_fifo_get_data[0] == 1)
            {
                Step1_Data.err = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step1_Data.err = -Step1_Data.err;
            }
            else if (step_fifo_get_data[0] == 2)
            {
                Step2_Data.err = ((step_fifo_get_data[3] << 24) | (step_fifo_get_data[4] << 16) | (step_fifo_get_data[5] << 8) | step_fifo_get_data[6]) / 65536 * 360;
                if (step_fifo_get_data[2] == 1)
                    Step2_Data.err = -Step2_Data.err;
            }
            break;
        case 0x3A:                      //电机状态标志位
            break;
        case 0x3B:                      //回零状态标志位
            break;
        case 0x00:
            if (step_fifo_get_data[0] == 1)
            {
                if (step_fifo_get_data[2] == 0xEE)
                    Step1_Data.error = 1;
            }
            else if (step_fifo_get_data[0] == 2)
            {
                if (step_fifo_get_data[2] == 0xEE)
                    Step2_Data.error = 1;
            }
    }
}
