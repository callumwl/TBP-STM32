/*
 * pwm.h
 *
 *  Created on: 18 Nov 2026
 *      Author: clesbirel
 */


#ifndef PWM_H
#define PWM_H

#include <stdint.h>

void PWM_Init(void);
void PWM_SetDutyCycle(uint8_t duty_cycle);
void PWMSetDir(int direction);

#endif

