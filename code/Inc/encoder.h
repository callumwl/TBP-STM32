
#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

// Initialise and start the encoder
void Encoder_Init(void);

// Return the current encoder position
int32_t Encoder_GetPosition(void);

// Reset the encoder position to zero
void Encoder_Reset(void);

// Calculate motor speed in RPM
float Encoder_GetRPM(void);

// Calculate the motor angle in degrees
float Encoder_GetAngle(void);

#endif
