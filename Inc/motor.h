/*
 * motor.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>

typedef enum
{
    MOTOR_STOP,
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_LEFT,
    MOTOR_RIGHT
} MotorDirection;

void MOTOR_INIT(void);
void MOTOR_SET_DIRECTION(MotorDirection direction);
void MOTOR_STOP_SAFE(void);
void MOTOR_SPEED_TASK(void);

MotorDirection MOTOR_GET_DIRECTION(void);
uint16_t MOTOR_GET_SPEED(void);

#endif /* MOTOR_H_ */
