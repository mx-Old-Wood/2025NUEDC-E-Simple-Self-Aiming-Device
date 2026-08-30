/*
 * maxicam_uart.c
 *
 *  Created on: 2025年7月25日
 *      Author: ZhouChuangzheng
 */

#include "zf_common_headfile.h"


uint8 uart_get_data[64];                                                        // 串口接收数据缓冲区
uint8 fifo_get_data[64];                                                        // fifo 输出读出缓冲区

uint8  get_data = 0;                                                            // 接收数据变量
uint32 fifo_data_count = 0;                                                     // fifo 数据个数

fifo_struct uart_data_fifo;

// 全局变量存储解析后的 center_x 和 distance
int center_x = 0;
int center_y = 0;
int last_center_x = 0;
int last_center_y = 0;

// 字符串缓冲区用于累积接收数据
#define MAX_BUFFER_SIZE 64
static char rx_buffer[MAX_BUFFER_SIZE];
static uint8_t rx_index = 0;
static bool message_complete = false;


void maxicam_uart_init(void)
{
    // Initialize FIFO buffer
    fifo_init(&uart_data_fifo, FIFO_DATA_8BIT, uart_get_data, 64);

    // Initialize UART_3
    uart_init(UART_INDEX, UART_BAUDRATE, UART_TX_PIN, UART_RX_PIN);
    uart_rx_interrupt(UART_INDEX, 1);   // Enable UART_3 receive interrupt
}
/*
 // Check if data is available in FIFO
        fifo_data_count = fifo_used(&uart_data_fifo);
        if (fifo_data_count != 0)
        {
            // Read and clear FIFO buffer
            fifo_read_buffer(&uart_data_fifo, fifo_get_data, &fifo_data_count, FIFO_READ_AND_CLEAN);

            // Echo received data back
            uart_write_buffer(UART_INDEX, fifo_get_data, fifo_data_count);
        }

        system_delay_ms(10);            // Short delay to prevent busy looping
*/

// UART_3 receive interrupt handler
void uart_rx_interrupt_handler(void)
{
    // Query received data
    if (uart_query_byte(UART_INDEX, &get_data))
    {
//         直接回传接收到的字节
//         uart_write_byte(UART_INDEX, get_data);
//         Write received byte to FIFO
        fifo_write_buffer(&uart_data_fifo, &get_data, 1);
    }
}

void uart_data_rx_deal(void)
{
    // 检查 FIFO 是否有数据
           fifo_data_count = fifo_used(&uart_data_fifo);
           if (fifo_data_count != 0)
           {
               // 读取并清除 FIFO 缓冲区
               fifo_read_buffer(&uart_data_fifo, fifo_get_data, &fifo_data_count, FIFO_READ_AND_CLEAN);

               // 回显接收到的数据
//               uart_write_buffer(UART_INDEX, fifo_get_data, fifo_data_count);

               // 处理接收到的数据，累积到 rx_buffer
               for (uint32_t i = 0; i < fifo_data_count; i++)
               {
                   if (rx_index < MAX_BUFFER_SIZE - 1)
                   {
                       rx_buffer[rx_index++] = (char)fifo_get_data[i];

                       // 检查是否收到完整消息 (\r\n)
                       if (rx_index >= 2 && rx_buffer[rx_index - 2] == '\r' && rx_buffer[rx_index - 1] == '\n')
                       {
                           rx_buffer[rx_index - 2] = '\0'; // 在 \r\n 前添加空字符
                           message_complete = true;
                           rx_index = 0; // 重置缓冲区索引
                       }
                   }
                   else
                   {
                       // 缓冲区溢出，重置
                       rx_index = 0;
                       message_complete = false;
                   }
               }
           }

           // 处理完整的消息
           if (message_complete)
           {
               // 检查是否为 "No red object found"
               if (strncmp(rx_buffer, "No red object found", strlen("No red object found")) == 0)
               {
                   // 设置默认值
                   center_x = 160;
                   center_y = 0;
               }
               else
               {
                   // 解析格式为 "center_x,distance" 的字符串
                   int parsed_center_x, parsed_center_y;
                   if (sscanf(rx_buffer, "%d,%d", &parsed_center_x, &parsed_center_y) == 2)
                   {
                       // 成功解析两个整数，更新全局变量
                       center_x = parsed_center_x;
                       center_y = parsed_center_y;
                   }
                   // 无效格式，保持原有值
               }
               message_complete = false; // 重置标志，准备接收下一条消息
           }
}

uint8_t recieve_arry[6];
uint8 flam = 0;

void recieve_data(void)//使用串口接收maixcam数据
{
    uint8_t dat;
    static int i=0;
    uart_query_byte(UART_3, &dat);
    if(dat==0xa3||i>0)
    {
        recieve_arry[i]=dat;
        i++;
        if(dat==0xb3)
        {
            i=6;
            recieve_arry[i]=dat;
            i=0;
        }
    }
    last_center_x = center_x;
    last_center_y = center_y;
    center_x = recieve_arry[1] * 2;
    center_y = recieve_arry[2] * 2;
    w = recieve_arry[3] * 2;
    l = recieve_arry[4] * 2;
    flam = recieve_arry[5];
}

