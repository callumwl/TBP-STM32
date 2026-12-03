
#include "encoder.h"
#include "tim.h"
#include "stm32f4xx_hal.h"

// Encoder configuration
#define ENCODER_COUNTS_PER_REVOLUTION 2800

// Previous measurements, shared internally by the module
static int32_t previous_count = 0;
static uint32_t previous_time = 0;


// Read encoder position
int32_t Encoder_GetPosition(void)
{
    return (int32_t)__HAL_TIM_GET_COUNTER(&htim2);
}


// Internal function: calculate changes in count and time
static void Encoder_GetMeasurement(int32_t *count_difference,
                                   uint32_t *time_difference)
{
    int32_t current_count = Encoder_GetPosition();
    uint32_t current_time = HAL_GetTick();

    // Calculate differences
    // Unsigned subtraction also handles timer wraparound
    *count_difference = (int32_t)((uint32_t)current_count -
                                  (uint32_t)previous_count);

    *time_difference = current_time - previous_time;

    // Update previous measurements
    previous_count = current_count;
    previous_time = current_time;
}


// Initialise the encoder
void Encoder_Init(void)
{
    // Reset hardware counter
    __HAL_TIM_SET_COUNTER(&htim2, 0);

    // Start quadrature encoder
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);

    // Initialise measurement history
    previous_count = 0;
    previous_time = HAL_GetTick();
}


// Reset encoder position
void Encoder_Reset(void)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0);

    // Reset measurement history too
    previous_count = 0;
    previous_time = HAL_GetTick();
}


// Calculate motor speed in RPM
float Encoder_GetRPM(void)
{
    int32_t count_difference;
    uint32_t time_difference;

    // Get change in count and elapsed time
    Encoder_GetMeasurement(&count_difference, &time_difference);

    // Avoid division by zero
    if (time_difference == 0)
    {
        return 0.0f;
    }

    // Calculate RPM
    return ((float)count_difference * 60000.0f) /
           ((float)ENCODER_COUNTS_PER_REVOLUTION *
            (float)time_difference);
}


// Calculate current shaft angle in degrees (0 to <360)
float Encoder_GetAngle(void)
{
    int32_t current_count;
    int32_t angle_count;

    current_count = Encoder_GetPosition();

    // Find position within one revolution
    angle_count = current_count % ENCODER_COUNTS_PER_REVOLUTION;

    // Correct negative remainder
    if (angle_count < 0)
    {
        angle_count += ENCODER_COUNTS_PER_REVOLUTION;
    }

    // Convert encoder counts into degrees
    return ((float)angle_count * 360.0f) /
           (float)ENCODER_COUNTS_PER_REVOLUTION;
}
