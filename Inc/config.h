#ifndef CONFIG_H
#define CONFIG_H

#define SYSCLK_HZ               16000000UL

#define UART_BAUDRATE           9600UL

#define ACCEL_PERIOD_MS         50UL
#define LDR_PERIOD_MS           100UL
#define LCD_PERIOD_MS           1UL
#define MOTOR_PERIOD_MS         10UL

#define LDR_THRESHOLD           2400U
#define ACCEL_MAG_THRESHOLD     320L

#define TRUN_SPEED         700U
#define FB_SPEED         1000U
#define MOTOR_ACCEL_STEP        10U
#define MOTOR_DECEL_STEP        10U

#define LCD_ADDR                0x27U

#endif
