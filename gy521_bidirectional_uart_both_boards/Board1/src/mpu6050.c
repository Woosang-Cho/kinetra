#define GYRO_CALIBRATION_SAMPLES 1000

#include <util/delay.h>
#include <stdint.h>

#include "config.h"
#include "twi.h"
#include "mpu6050.h"

static uint8_t mpu_write_reg(uint8_t reg, uint8_t value)
{
    if (!twi_start(0))
    {
        twi_error = 11;
        twi_stop();
        return 0;
    }

    /* SLA + W */
    if (!twi_send((MPU_ADDR << 1), 0x18))
    {
        twi_error = 12;
        twi_stop();
        return 0;
    }

    /* Register address */
    if (!twi_send(reg, 0x28))
    {
        twi_error = 13;
        twi_stop();
        return 0;
    }

    /* Register data */
    if (!twi_send(value, 0x28))
    {
        twi_error = 14;
        twi_stop();
        return 0;
    }

    twi_stop();
    return 1;
}

static uint8_t mpu_read_regs(uint8_t reg, uint8_t *buffer, uint8_t length)
{
    if (length == 0)
        return 0;

    /* START */
    if (!twi_start(0))
    {
        twi_error = 21;
        twi_stop();
        return 0;
    }

    /* SLA + W */
    if (!twi_send((MPU_ADDR << 1), 0x18))
    {
        twi_error = 22;
        twi_stop();
        return 0;
    }

    /* Register address */
    if (!twi_send(reg, 0x28))
    {
        twi_error = 23;
        twi_stop();
        return 0;
    }

    /* Repeated START */
    if (!twi_start(1))
    {
        twi_error = 24;
        twi_stop();
        return 0;
    }

    /* SLA + R */
    if (!twi_send((MPU_ADDR << 1) | 1, 0x40))
    {
        twi_error = 25;
        twi_stop();
        return 0;
    }

    /* Read data: ACK all bytes except the final byte */
    for (uint8_t i = 0; i < length; i++)
    {
        uint8_t success;

        if (i < length - 1)
            success = twi_receive_ack(&buffer[i]);
        else
            success = twi_receive_nack(&buffer[i]);

        if (!success)
        {
            twi_error = 26;
            twi_stop();
            return 0;
        }
    }

    twi_stop();
    return 1;
}

static int16_t combine_bytes(uint8_t high, uint8_t low)
{
    return (int16_t)(((uint16_t)high << 8) | low);
}

uint8_t mpu_init(void)
{
    uint8_t who;

    /* Wake up MPU6050 */
    if (!mpu_write_reg(REG_PWR_MGMT, 0x00))
        return 1;

    _delay_ms(100);

    /* Digital Low Pass Filter: ~42Hz gyro bandwidth */
    if (!mpu_write_reg(REG_CONFIG, 0x03))
        return 2;

    /* Accelerometer range: +/- 2g */
    if (!mpu_write_reg(REG_ACCEL_CFG, 0x00))
        return 3;

    /* Gyroscope range: +/- 250 degrees/second */
    if (!mpu_write_reg(REG_GYRO_CFG, 0x00))
        return 4;

    /* WHO_AM_I check */
    if (!mpu_read_regs(REG_WHO_AM_I, &who, 1))
        return 5;

    if (who != 0x68)
        return 6;

    return 0;
}

uint8_t mpu_read_accel(int16_t *ax, int16_t *ay, int16_t *az)
{
    uint8_t data[6];

    if (!mpu_read_regs(REG_ACCEL_XOUT, data, 6))
        return 0;

    *ax = combine_bytes(data[0], data[1]);
    *ay = combine_bytes(data[2], data[3]);
    *az = combine_bytes(data[4], data[5]);

    return 1;
}


uint8_t mpu_read_gyro(int16_t *gx, int16_t *gy, int16_t *gz)
{
    uint8_t data[6];

    if (!mpu_read_regs(REG_GYRO_XOUT, data, 6))
        return 0;

    *gx = combine_bytes(data[0], data[1]);
    *gy = combine_bytes(data[2], data[3]);
    *gz = combine_bytes(data[4], data[5]);

    return 1;
}


uint8_t mpu_calibrate_gyro(
    int16_t *bias_gx,
    int16_t *bias_gy,
    int16_t *bias_gz
)
{
    int32_t sum_gx = 0;
    int32_t sum_gy = 0;
    int32_t sum_gz = 0;

    int16_t gx, gy, gz;

    for (uint16_t i = 0; i < GYRO_CALIBRATION_SAMPLES; i++)
    {
        if (!mpu_read_gyro(&gx, &gy, &gz))
        {
            return 0;
        }

        sum_gx += gx;
        sum_gy += gy;
        sum_gz += gz;

        _delay_ms(2);
    }

    *bias_gx = (int16_t)(
        sum_gx / GYRO_CALIBRATION_SAMPLES
    );

    *bias_gy = (int16_t)(
        sum_gy / GYRO_CALIBRATION_SAMPLES
    );

    *bias_gz = (int16_t)(
        sum_gz / GYRO_CALIBRATION_SAMPLES
    );

    return 1;
}


void mpu_apply_gyro_bias(
    int16_t gx,
    int16_t gy,
    int16_t gz,
    int16_t bias_gx,
    int16_t bias_gy,
    int16_t bias_gz,
    int16_t *corrected_gx,
    int16_t *corrected_gy,
    int16_t *corrected_gz
)
{
    *corrected_gx = gx - bias_gx;
    *corrected_gy = gy - bias_gy;
    *corrected_gz = gz - bias_gz;
}
