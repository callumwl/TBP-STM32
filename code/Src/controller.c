#include "controller.h"
#include "encoder.h"
#include "tim.h"
#include "stm32f4xx_hal.h"
#include "pwm.h"
#include <math.h>
#include "uart_printf.h"

#define CONTROLLER_ZERO_OFFSET       (-5.0f)
#define ZERO_PWM                     10
#define ZERO_RPM_THRESHOLD           1.0f
#define ZERO_STABLE_TIME_MS          100
#define ZERO_START_TIMEOUT_MS        100
#define ZERO_TOTAL_TIMEOUT_MS        10000

static float pValue = 0.4f;
static float tolerance = 0.5f;

/* Raw encoder angle corresponding to the calibrated zero position */
static float zeroReferenceAngle = 0.0f;


/* Keep angles within the range 0 to 360 degrees */
static float normaliseAngle(float angle)
{
    angle = fmodf(angle, 360.0f);

    if (angle < 0.0f)
    {
        angle += 360.0f;
    }

    return angle;
}


/* Return the encoder angle relative to the calibrated zero */
float Controller_GetAngle(void)
{
    float rawAngle = Encoder_GetAngle();

    return normaliseAngle(rawAngle - zeroReferenceAngle);
}


/* Convert angular error into a PWM duty cycle */
uint8_t angleDeltaToPWM(float angleDelta)
{
    float angleAbs;
    float PWMOutput;

    angleAbs = fabsf(angleDelta);
    PWMOutput = angleAbs * pValue;

    if (PWMOutput > 100.0f)
    {
        PWMOutput = 100.0f;
    }

    PWMOutput += 10.0f;

    if (PWMOutput > 100.0f)
    {
        PWMOutput = 100.0f;
    }

    return (uint8_t)PWMOutput;
}


/* Move motor to a requested angle relative to calibrated zero */
void positionCommand(uint16_t desiredAngle)
{
    float currentAngle;
    float angleDelta;
    uint8_t PWMOutput;

    /* Keep desired angle within 0-360 degrees */
    desiredAngle = (uint16_t)normaliseAngle((float)desiredAngle);

    while (1)
    {
        currentAngle = Controller_GetAngle();

        /*
         * Calculate error without selecting the shortest path.
         * Positive error: target is ahead in the increasing direction.
         * Negative error: target is ahead in the decreasing direction.
         */
        angleDelta = (float)desiredAngle - currentAngle;

        /* Stop when target is reached */
        if (fabsf(angleDelta) <= tolerance)
        {
            break;
        }

        /*
         * Ensure movement is always away from the zero region.
         * Positive angles: direction 1
         * Negative angles: direction 0
         */
        if (angleDelta > 0.0f)
        {
            PWMSetDir(1);
        }
        else
        {
            PWMSetDir(0);
        }

        PWMOutput = angleDeltaToPWM(angleDelta);
        PWM_SetDutyCycle(PWMOutput);

        printf("PWMOutput: %u | Current angle: %.2f | Error: %.2f\r\n",
               PWMOutput, currentAngle, angleDelta);

        HAL_Delay(10);
    }

    PWM_SetDutyCycle(0);
}


/* Find the mechanical reference and establish the calibrated zero */
uint8_t Controller_Zero(void)
{
    float RPM;
    float rawAngle;
    float controllerZeroOffset = 5.0f;

    uint32_t startTime;
    uint32_t lowSpeedStartTime = 0;

    uint8_t motorStarted = 0;
    uint8_t lowSpeedTiming = 0;

    printf("Starting zeroing");

    startTime = HAL_GetTick();

    /* Always approach the reference in the same direction */
    PWMSetDir(1);
    PWM_SetDutyCycle(ZERO_PWM);

    while (1)
    {
        RPM = fabsf(Encoder_GetRPM());

        printf("RPM: %.2f\r\n",
               RPM);

        /* Confirm that the motor has actually started moving */
        if (RPM > ZERO_RPM_THRESHOLD)
        {
            motorStarted = 1;
            lowSpeedTiming = 0;
            printf("Motor moving");
        }

        /* Only look for stopping after movement has been confirmed */
        if (motorStarted && RPM < ZERO_RPM_THRESHOLD)
        {
            if (!lowSpeedTiming)
            {
                lowSpeedStartTime = HAL_GetTick();
                lowSpeedTiming = 1;
            }

            /* Require low RPM to persist for 250 ms */
            if ((HAL_GetTick() - lowSpeedStartTime) >= ZERO_STABLE_TIME_MS)
            {
            	break;
            }
        }

        /* Stop if the motor never starts */
        if (!motorStarted &&
            (HAL_GetTick() - startTime) >= ZERO_START_TIMEOUT_MS)
        {
        	/*
            PWM_SetDutyCycle(0);
            return 0;
            */
        	PWMSetDir(0);
        	controllerZeroOffset = controllerZeroOffset * -1;
        }

        /* Overall safety timeout */
        if ((HAL_GetTick() - startTime) >= ZERO_TOTAL_TIMEOUT_MS)
        {
            PWM_SetDutyCycle(0);
            return 0;
        }

        HAL_Delay(10);
    }

    /* Motor has reached the reference position */
    PWM_SetDutyCycle(0);

    /* Allow the motor to settle before taking the measurement */
    HAL_Delay(100);

    rawAngle = Encoder_GetAngle();

    /* Apply the calibration offset to establish the zero reference */
    zeroReferenceAngle = normaliseAngle(
        rawAngle + controllerZeroOffset
    );

    printf("Zeroing successful\r\n");
    printf("Raw angle: %.2f\r\n", rawAngle);
    printf("Zero reference: %.2f\r\n", zeroReferenceAngle);

    return 1;
}
