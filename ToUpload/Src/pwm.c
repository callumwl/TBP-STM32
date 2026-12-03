/*
 * pwm.c
 *
 *  Created on: 18 Nov 2026
 *      Author: clesbirel
 */


#include "pwm.h"
#include "tim.h"

#define directionPin GPIO_PIN_9

// Initialise PWM output
void PWM_Init(void)
{
    // Start PWM on TIM3 Channel 1 (PA6)
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

    // Initially set duty cycle to 0%
    PWM_SetDutyCycle(0);
}


// Set PWM duty cycle (0-100%)
void PWM_SetDutyCycle(uint8_t duty_cycle)
{
    uint32_t auto_reload;
    uint32_t pulse;

    // Limit duty cycle to 100%
    if (duty_cycle > 100)
    {
        duty_cycle = 100;
    }

    // Read timer period
    auto_reload = __HAL_TIM_GET_AUTORELOAD(&htim3);

    // Calculate compare value
    pulse = ((auto_reload + 1) * duty_cycle) / 100;

    // Update PWM duty cycle
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
}

void PWMSetDir(int direction)
{
    if (direction == 1)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
    }
    else if (direction == 0)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
    }
}
