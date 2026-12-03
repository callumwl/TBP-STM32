/*
 * uart_printf.c
 *
 *  Created on: 23 Nov 2026
 *      Author: clesbirel
 */


#include "uart_printf.h"
#include "usart.h"
#include "stm32f4xx_hal.h"

int __io_putchar(int ch)
{
    uint8_t character = (uint8_t)ch;

    HAL_UART_Transmit(&huart2, &character, 1, HAL_MAX_DELAY);

    return ch;
}
