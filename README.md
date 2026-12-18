# STM32-Based Smart Vehicle Control and Monitoring System

## Project Overview

This project implements a Smart Vehicle Control and Monitoring System using the STM32F446RE microcontroller.

The system is developed using Bare-Metal Embedded C programming with direct register-level access, without relying on STM32 HAL libraries.

It integrates Bluetooth communication, motor control, accelerometer-based monitoring, automatic headlights, turn indicators, and an LCD display.

## Hardware Components

- STM32F446RE Nucleo Board
- HC-06 Bluetooth Module
- ADXL345 Accelerometer
- L298N Motor Driver
- DC Motors
- LDR Sensor
- I2C 20x4 LCD
- LEDs
- Power Supply

## Technologies Used

- Embedded C
- Bare-Metal Programming
- STM32F446RE
- ARM Cortex-M4
- STM32CubeIDE
- GPIO
- ADC
- UART
- SPI
- I2C
- Timer and PWM
- SysTick

## Features

### 1. Bluetooth-Based Vehicle Control
- Communicates with the vehicle using the HC-06 Bluetooth module.
- Supports forward, backward, left, and right movement commands.
- Implements controlled stopping and starting.

### 2. Motor Control
- Controls DC motors through the L298N motor driver.
- Uses TIM2 PWM for motor speed control.
- Implements gradual motor acceleration and deceleration.

### 3. Accelerometer-Based Monitoring
- Uses the ADXL345 accelerometer.
- Communicates through SPI.
- Monitors acceleration changes and provides warning indications.

### 4. Automatic Headlight Control
- Uses an LDR sensor.
- Adjusts the headlight according to ambient light conditions.

### 5. Turn Indicators
- Controls left and right indicator LEDs based on vehicle direction.

### 6. LCD Monitoring
- Uses a 20x4 LCD with I2C communication.
- Displays vehicle operating status.

## Peripheral Configuration

| Peripheral | Function |
|---|---|
| GPIO | Motor direction and LED control |
| ADC1 | LDR sensor reading |
| USART3 | Bluetooth communication |
| SPI1 | ADXL345 communication |
| I2C1 | LCD communication |
| TIM2 | PWM motor speed control |
| SysTick | Timing and delays |

## STM32F446RE Pin Configuration

| Peripheral | Function | STM32 Pin |
|---|---|---|
| USART3 | HC-06 Bluetooth TX | PC10 |
| USART3 | HC-06 Bluetooth RX | PC11 |
| I2C1 | LCD SCL | PB6 |
| I2C1 | LCD SDA | PB7 |
| SPI1 | ADXL345 SCK | PA5 |
| SPI1 | ADXL345 MISO | PA6 |
| SPI1 | ADXL345 MOSI | PA7 |
| SPI1 | ADXL345 Chip Select | PC3 |
| TIM2 CH1 | Motor PWM (ENA) | PA0 |
| GPIO | Motor direction control | PB0–PB3 |
| GPIO | Right indicator | PC12 |
| GPIO | Left indicator | PC13 |
| GPIO | Headlight | PC1 |

## Software Architecture

The project follows a modular programming approach. Each peripheral and functional module is implemented using separate C source and header files.

- `main.c` – Main application logic
- `gpio.c` – GPIO configuration
- `adc1.c` – ADC configuration
- `uart3.c` – UART communication
- `spi1.c` – SPI communication
- `adxl345.c` – Accelerometer driver
- `i2c1.c` – I2C communication
- `lcd_i2c.c` – LCD driver
- `motor.c` – Motor control
- `tim2.c` – Timer and PWM configuration
- `systick.c` – System tick timing

## Programming Approach

- Direct register-level peripheral configuration.
- Modular Embedded C programming.
- No STM32 HAL libraries.
- Direct control of STM32F446RE hardware peripherals.

## Applications

- Embedded Vehicle Automation
- Smart Transportation Systems
- Automotive Embedded Systems
- Microcontroller-Based Vehicle Control

## Future Enhancements

- Obstacle detection and automatic braking.
- Advanced vehicle diagnostics.
- Wireless vehicle monitoring.
- Additional automotive safety features.

## Project Information

**Microcontroller:** STM32F446RE

**Processor:** ARM Cortex-M4

**Programming Language:** Embedded C

**Development Environment:** STM32CubeIDE

**Architecture:** Bare-Metal / Register-Level Programming

**Project Type:** Embedded Systems


## 👨‍💻 Author Details

**Narasimha Reddy Lingamdinne**

🎓**B.Tech** – Electrical & Electronics Engineering (EEE) Graduated

💻 **Current Learning**: Embedded System Design

📫 **Connect With Me LinkedIn**: www.linkedin.com/in/narasimha-reddy-lingamdinne-3770b5334
