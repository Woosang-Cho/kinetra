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

    /* Accelerometer range: +/- 2g */
    if (!mpu_write_reg(REG_ACCEL_CFG, 0x00))
        return 2;

    /* WHO_AM_I check */
    if (!mpu_read_regs(REG_WHO_AM_I, &who, 1))
        return 3;

    if (who != 0x68)
        return 4;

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
