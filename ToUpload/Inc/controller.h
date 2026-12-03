/*
 * controller.h
 *
 *  Created on: 25 Nov 2026
 *      Author: clesbirel
 */

#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdint.h>

uint8_t Controller_Zero(void);

float Controller_GetAngle(void);

uint8_t angleDeltaToPWM(float angleDelta);

void positionCommand(uint16_t desiredAngle);

#endif /* INC_CONTROLLER_H_ */
