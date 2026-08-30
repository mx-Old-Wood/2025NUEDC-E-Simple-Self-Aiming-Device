#include "zf_common_headfile.h"

#define UART_PRIORITY           (UART2_INT_IRQn)  // UART2 中断号
#define UART_BAUDRATE           115200            // 波特率
#define UART_TX_PIN             (UART2_TX_B17  )                           // 默认 UART0_TX_A10
#define UART_RX_PIN             (UART2_RX_B16  )                           // 默认 UART1_RX_A11
#define UART_Type               UART_2            //串口号
uint8 uart_get_data[64];        // 串口接收缓冲区
uint8 fifo_get_data[64];        // FIFO 读取缓冲区
uint8 get_data = 0;             // 单字节接收变量
uint32 fifo_data_count = 0;     // 接收数据长度

fifo_struct uart_data_fifo;     // FIFO 数据结构

// 串口接收中断回调
void uart_rx_interrupt_handler(uint32 state, void *ptr) 
{ 
    if (uart_query_byte(UART_Type, &get_data)) 		
		{  // 查询方式读取数据
        fifo_write_buffer(&uart_data_fifo, &get_data, 1);  // 写入 FIFO
    }
}

// UART 初始化
void Uart_Init() 
{
//    fifo_init(&uart_data_fifo, FIFO_DATA_8BIT, uart_get_data, 64);  // 初始化 FIFO
    uart_init(UART_Type, UART_BAUDRATE, UART_TX_PIN, UART_RX_PIN);    // 初始化 UART
    uart_set_interrupt_config(UART_Type, UART_INTERRUPT_CONFIG_RX_ENABLE);  // 使能接收中断
//    interrupt_set_priority(UART_PRIORITY, 0);  // 设置中断优先级
//    uart_set_callback(UART_Type, uart_rx_interrupt_handler, NULL);  // 绑定中断回调
}

// 接收并处理数据
void Uart_Receive() 
{
    fifo_data_count = fifo_used(&uart_data_fifo);  // 检查 FIFO 数据长度
    if (fifo_data_count > 0)
		{
        // 读取 FIFO 数据
        fifo_read_buffer(&uart_data_fifo, fifo_get_data, &fifo_data_count, FIFO_READ_AND_CLEAN);
        uart_write_string(UART_Type, "Received: ");
////        uart_write_buffer(UART_Type, fifo_get_data, fifo_data_count);
////        uart_write_string(UART_Type, "\r\n"); 
    }
    system_delay_ms(10);
}
uint8_t send_arry[]={0xa3,0,0,0xb3};
void uart_send(void)
{
	send_arry[1] = (int)distance;
	send_arry[2] = (int)(distance * 100) % 100;
	uart_write_buffer (UART_Type , (uint8_t*)send_arry, sizeof(send_arry));
	
}