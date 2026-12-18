#include "clocks.h"
#include "motor.h"
#include "tim2.h"
#include "config.h"

static MotorDirection current_direction = MOTOR_STOP;

static uint16_t current_speed = 0;
static uint16_t target_speed = 0;

void MOTOR_INIT(void)
{
    GPIOB_ODR &= ~0x0FU;

    current_speed = 0;
    target_speed = 0;

    TIM2_SET_SPEED(0, 0);
}

void MOTOR_SET_DIRECTION(MotorDirection direction)
{
    current_direction = direction;

    if (direction == MOTOR_STOP)
    {
        target_speed = 0;
        return;
    }

    switch (direction)
    {
        case MOTOR_FORWARD:

            GPIOB_ODR &= ~0x0FU;

            GPIOB_ODR |=(1U << 0) |(1U << 2);
            target_speed = FB_SPEED;

            break;

        case MOTOR_BACKWARD:

            GPIOB_ODR &= ~0x0FU;

            GPIOB_ODR |=(1U << 1) |(1U << 3);
            target_speed = FB_SPEED;

            break;

        case MOTOR_LEFT:

            GPIOB_ODR &= ~0x0FU;

            GPIOB_ODR |=(1U << 1) |(1U << 2);
            target_speed = TRUN_SPEED;

            break;

        case MOTOR_RIGHT:

            GPIOB_ODR &= ~0x0FU;

            GPIOB_ODR |=(1U << 0) |(1U << 3);
            target_speed = TRUN_SPEED;

            break;

        default:
            break;
    }

    //target_speed = MOTOR_MAX_SPEED;
}

void MOTOR_SPEED_TASK(void)
{
    if (current_speed < target_speed)
    {
        current_speed += MOTOR_ACCEL_STEP;

        if (current_speed > target_speed)
            current_speed = target_speed;
    }
    else if (current_speed > target_speed)
    {
        if (current_speed > MOTOR_DECEL_STEP)
            current_speed -= MOTOR_DECEL_STEP;
        else
            current_speed = 0;
    }

    if (current_direction == MOTOR_STOP)
    {
        TIM2_SET_SPEED(0, 0);

        GPIOB_ODR &= ~0x0FU;
        return;
    }

    TIM2_SET_SPEED(current_speed, current_speed);
}

void MOTOR_STOP_SAFE(void)
{
    current_direction = MOTOR_STOP;
    target_speed = 0;

   // Normal command stop: speed ramps down through MOTOR_SPEED_TASK().
}

MotorDirection MOTOR_GET_DIRECTION(void)
{
    return current_direction;
}

uint16_t MOTOR_GET_SPEED(void)
{
    return current_speed;
}
