#include "adxl345.h"
#include "spi1.h"

#define ADXL345_DEVID        0x00
#define ADXL345_BW_RATE      0x2C
#define ADXL345_POWER_CTL    0x2D
#define ADXL345_DATA_FORMAT  0x31
#define ADXL345_DATA_START   0x32

#define ADXL_READ            0x80
#define ADXL_MULTI           0x40

static int16_t accel_x;
static int16_t accel_y;
static int16_t accel_z;

static void ADXL345_WRITE(uint8_t reg, uint8_t data)
{
    ADXL_CS_LOW();

    SPI1_TRANSFER(reg);
    SPI1_TRANSFER(data);

    ADXL_CS_HIGH();
}

static uint8_t ADXL345_READ(uint8_t reg)
{
    uint8_t data;

    ADXL_CS_LOW();

    SPI1_TRANSFER(reg | ADXL_READ);
    data = SPI1_TRANSFER(0x00);

    ADXL_CS_HIGH();

    return data;
}

void ADXL345_INIT(void)
{
    /* ±2g, full resolution */
    ADXL345_WRITE(
        ADXL345_DATA_FORMAT,
        0x08
    );

    /* 100 Hz output data rate */
    ADXL345_WRITE(
        ADXL345_BW_RATE,
        0x0A
    );

    /* Measurement mode */
    ADXL345_WRITE(
        ADXL345_POWER_CTL,
        0x08
    );
}

uint8_t ADXL345_READ_ID(void)
{
    return ADXL345_READ(ADXL345_DEVID);
}

void ADXL345_READ_ACCEL(
    int16_t *x,
    int16_t *y,
    int16_t *z)
{
    uint8_t xl, xh;
    uint8_t yl, yh;
    uint8_t zl, zh;

    ADXL_CS_LOW();

    SPI1_TRANSFER(
        ADXL345_DATA_START |
        ADXL_READ |
        ADXL_MULTI
    );

    xl = SPI1_TRANSFER(0);
    xh = SPI1_TRANSFER(0);

    yl = SPI1_TRANSFER(0);
    yh = SPI1_TRANSFER(0);

    zl = SPI1_TRANSFER(0);
    zh = SPI1_TRANSFER(0);

    ADXL_CS_HIGH();

    *x = (int16_t)((xh << 8) | xl);
    *y = (int16_t)((yh << 8) | yl);
    *z = (int16_t)((zh << 8) | zl);

    accel_x = *x;
    accel_y = *y;
    accel_z = *z;
}

int32_t ADXL345_GET_MAGNITUDE(void)
{
    int32_t x = accel_x;
    int32_t y = accel_y;
    int32_t z = accel_z;

    /*
       Approximate magnitude without floating point.

       sqrt(x²+y²+z²) is avoided here.
       This is suitable for threshold comparison.
    */

    int32_t ax = (x < 0) ? -x : x;
    int32_t ay = (y < 0) ? -y : y;
    int32_t az = (z < 0) ? -z : z;

    return ax + ay + az;
}
