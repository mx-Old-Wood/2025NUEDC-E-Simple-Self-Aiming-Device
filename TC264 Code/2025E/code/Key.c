/*
 * Key.c
 *
 *  Created on: 2025Äê7ÔÂ22ÈÕ
 *      Author: old-wood
 */

#include "zf_common_headfile.h"

void Key_Init(void)
{
    gpio_init(P11_3, GPI, 1, GPI_PULL_UP);
    gpio_init(P13_1, GPI, 1, GPI_PULL_UP);
    gpio_init(P13_2, GPI, 1, GPI_PULL_UP);
    gpio_init(P11_2, GPI, 1, GPI_PULL_UP);
    gpio_init(P13_3, GPI, 1, GPI_PULL_UP);
    system_delay_init();
}

uint8 Key(void)
{
    uint8 KeyNum = 10;
    if (gpio_get_level(P11_3) == 0)
    {
        system_delay_ms(20);
        while (gpio_get_level(P11_3) == 0);
        system_delay_ms(20);
        KeyNum = 0;
    }
    if (gpio_get_level(P13_1) == 0)
    {
        system_delay_ms(20);
        while (gpio_get_level(P13_1) == 0);
        system_delay_ms(20);
        KeyNum = 1;
    }
    if (gpio_get_level(P13_2) == 0)
    {
        system_delay_ms(20);
        while (gpio_get_level(P13_2) == 0);
        system_delay_ms(20);
        KeyNum = 2;
    }
    if (gpio_get_level(P11_2) == 0)
    {
        system_delay_ms(20);
        while (gpio_get_level(P11_2) == 0);
        system_delay_ms(20);
        KeyNum = 3;
    }
    if (gpio_get_level(P13_3) == 0)
    {
        system_delay_ms(20);
        while (gpio_get_level(P13_3) == 0);
        system_delay_ms(20);
        KeyNum = 4;
    }
    return KeyNum;
}
