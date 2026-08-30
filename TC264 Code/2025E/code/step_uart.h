/*
 * step_uart.h
 *
 *  Created on: 2025年7月24日
 *      Author: 刘某某
 */

#ifndef CODE_STEP_UART_H_
#define CODE_STEP_UART_H_

#include "zf_common_headfile.h"

typedef struct Step_Data
{
        uint16 R;               //相电阻
        uint16 L;               //相电感
        uint16 P;               //pid参数
        uint16 I;               //pid参数
        uint16 D;               //pid参数
        uint16 V;               //总线电压
        uint16 i;               //相电流
        uint16 Enc;             //校准后编码器值
        float Loc_Set;          //电机目标位置
        float Loc_Now;          //电机实时位置
        uint16 rpm;             //电机实时转速
        float err;              //电机实时转速
        uint8 Motor_Flag;       //电机状态标志位
        uint8 Trigger_Flag;     //电机状态标志位
        uint8 error;            //错误标志位

}Step_Data;

extern uint8 step_uart_get_data[64];
extern uint8 step_fifo_get_data[64];
extern fifo_struct step_uart_data_fifo;
extern uint8 step_get_data;
extern uint32 step_fifo_data_count;
extern Step_Data Step1_Data, Step2_Data;

void Step_Uart_Init(void);
void Step_Read_Buffer(void);
void Step_Uart_rx_interrupt_handler (void);
void Uart_Receive_Stepping(void);

#endif /* CODE_STEP_UART_H_ */
