/*
 * maxicam_uart.h
 *
 *  Created on: 2025年7月25日
 *      Author: ZhouChuangzheng
 */

#ifndef CODE_MAXICAM_UART_H_
#define CODE_MAXICAM_UART_H_
#include "zf_common_headfile.h"

void maxicam_uart_init(void);

#define UART_INDEX              (UART_3   )                           // 默认 UART_0
#define UART_BAUDRATE           (115200)                              // 默认 115200
#define UART_TX_PIN             (UART3_TX_P15_6  )
#define UART_RX_PIN             (UART3_RX_P15_7  )
extern uint8 uart_get_data[64];                                                        // 串口接收数据缓冲区
extern uint8 fifo_get_data[64];                                                        // fifo 输出读出缓冲区
extern uint8  get_data;                                                            // 接收数据变量
extern uint32 fifo_data_count;                                                     // fifo 数据个数
extern fifo_struct uart_data_fifo;

extern int center_x , last_center_x;
extern int center_y ,last_center_y;
extern uint8 flam;

void uart_data_rx_deal(void);
void uart_rx_interrupt_handler(void);
void recieve_data(void);

#endif /* CODE_MAXICAM_UART_H_ */
