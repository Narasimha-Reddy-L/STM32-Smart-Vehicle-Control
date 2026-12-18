#include <stdint.h>
#include <stdio.h>

#include "clocks.h"
#include "config.h"

#include "gpio.h"
#include "systick.h"
#include "uart3.h"
#include "adc1.h"
#include "tim2.h"
#include "motor.h"
#include "spi1.h"
#include "adxl345.h"
#include "lcd_i2c.h"

static uint32_t last_accel_tick = 0;
static uint32_t last_ldr_tick = 0;
static uint32_t last_motor_tick = 0;
static uint32_t last_lcd_tick = 0;

static uint8_t system_active = 0;

static uint16_t ldr_value = 0;
static int32_t accel_magnitude = 0;
static uint8_t ldr_conversion_running = 0;

static char lcd_buffer[21];

static void PROCESS_UART(void)
{
    char cmd;

    if (!UART3_DATA_AVAILABLE())
        return;

    cmd = UART3_READ();

    switch (cmd)
    {
        case 'S':
        case 's':

            system_active = 1;

            UART3_SEND_STRING("SYSTEM ACTIVE\r\n");

            break;

        case 'D':
        case 'd':

            system_active = 0;

            MOTOR_STOP_SAFE();

            UART3_SEND_STRING("STANDBY\r\n");

            break;

        case '2':

            if (system_active)
                MOTOR_SET_DIRECTION(MOTOR_FORWARD);

            break;

        case '4':

            if (system_active)
                MOTOR_SET_DIRECTION(MOTOR_BACKWARD);

            break;

        case '3':

            if (system_active)
                MOTOR_SET_DIRECTION(MOTOR_LEFT);

            break;

        case '1':

            if (system_active)
                MOTOR_SET_DIRECTION(MOTOR_RIGHT);

            break;

        case '0':

            MOTOR_STOP_SAFE();

            break;

        default:
            break;
    }
}

static void ACCEL_TASK(void)
{
    int16_t x;
    int16_t y;
    int16_t z;

    ADXL345_READ_ACCEL(&x,&y,&z);

    accel_magnitude =ADXL345_GET_MAGNITUDE();

      // Automatic slow down

    if (accel_magnitude >ACCEL_MAG_THRESHOLD)
    {
        // Reduce motor target speed.
        TIM2_SET_SPEED(100, 100);
    }
}

static void LDR_TASK(void)
{
    if (!ldr_conversion_running)
    {
        ADC1_START();
        ldr_conversion_running = 1;
    }
    else if (ADC1_DATA_READY())
    {
        ldr_value = ADC1_GET_VALUE();
        ldr_conversion_running = 0;

        if (ldr_value > LDR_THRESHOLD)
            HEADLIGHT_ON();
        else
            HEADLIGHT_OFF();
    }
}

static void LED_TASK(void)
{
    MotorDirection direction;

    direction =MOTOR_GET_DIRECTION();

    LED_LEFT_OFF();
    LED_RIGHT_OFF();

    if (direction == MOTOR_LEFT)
    {
        LED_LEFT_ON();
    }
    else if (direction == MOTOR_RIGHT)
    {
        LED_RIGHT_ON();
    }
}

static void LCD_TASK(void)
{
    MotorDirection direction;

    direction =MOTOR_GET_DIRECTION();

    // Row 0
    LCD_SET_CURSOR(0, 0);

    if (system_active)
        LCD_PRINT("ACTIVE              ");
    else
        LCD_PRINT("STANDBY             ");

    // Row 1

    LCD_SET_CURSOR(1, 0);

    switch (direction)
    {
        case MOTOR_FORWARD:
            LCD_PRINT("FORWARD             ");
            break;

        case MOTOR_BACKWARD:
            LCD_PRINT("BACKWARD            ");
            break;

        case MOTOR_LEFT:
            LCD_PRINT("LEFT                ");
            break;

        case MOTOR_RIGHT:
            LCD_PRINT("RIGHT               ");
            break;

        default:
            LCD_PRINT("STOP                ");
            break;
    }

    // Row 2

    LCD_SET_CURSOR(2, 0);

    snprintf(lcd_buffer,sizeof(lcd_buffer),"ACC:%ld             ",accel_magnitude);

    LCD_PRINT(lcd_buffer);

    // Row 3

    LCD_SET_CURSOR(3, 0);

    if (accel_magnitude >ACCEL_MAG_THRESHOLD)
    {
        LCD_PRINT("SLOW DOWN           ");
    }
    else
    {
        LCD_PRINT("NORMAL              ");
    }
}

int main(void)
{
    uint32_t now;

    GPIO_INIT();

    SYSTICK_INIT();

    UART3_INIT();

    ADC1_INIT();

    TIM2_INIT();

    MOTOR_INIT();

    SPI1_INIT();

    ADXL345_INIT();

    LCD_INIT();


    // Fail-safe startup

    MOTOR_STOP_SAFE();

    TIM2_SET_SPEED(0, 0);

    GPIOB_ODR &= ~0x0FU;

    UART3_SEND_STRING("\r\nVehicle System Ready\r\n");

    while (1)
    {
        now = SYSTICK_GET();


        // UART command processing checked continuously

        PROCESS_UART();


        // Motor smooth acceleration/deceleration

        if ((now - last_motor_tick) >=MOTOR_PERIOD_MS)
        {
            last_motor_tick = now;

            MOTOR_SPEED_TASK();
        }


        // Accelerometer every 50 ms

        if ((now - last_accel_tick) >=ACCEL_PERIOD_MS)
        {
            last_accel_tick = now;

            if (system_active)
            {
                ACCEL_TASK();
            }
        }


         // LDR every 100 ms

        if ((now - last_ldr_tick) >=LDR_PERIOD_MS)
        {
            last_ldr_tick = now;

            LDR_TASK();
        }

        // LEDs
        LED_TASK();

        //* LCD every 1000 ms

        if ((now - last_lcd_tick) >=LCD_PERIOD_MS)
        {
            last_lcd_tick = now;

            LCD_TASK();
        }
    }
}
