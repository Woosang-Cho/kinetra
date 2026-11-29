#include <avr/io.h>
#include <stdint.h>

#include "config.h"
#include "twi.h"

uint8_t twi_status = 0;
uint8_t twi_error = 0;

static uint8_t twi_wait(void)
{
    uint32_t timeout = TWI_TIMEOUT;

    while (!(TWCR & (1 << TWINT)))
    {
        if (--timeout == 0)
            return 0;
    }

    return 1;
}

void twi_init(void)
{
    TWSR = 0x00;
    TWBR = 72;
    TWCR = (1 << TWEN);
}

void twi_stop(void)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN)  |
           (1 << TWSTO);

    /* Wait for STOP condition to complete */
    uint32_t timeout = TWI_TIMEOUT;

    while (TWCR & (1 << TWSTO))
    {
        if (--timeout == 0)
            break;
    }
}

uint8_t twi_start(uint8_t repeated)
{
    TWCR = (1 << TWINT) |
           (1 << TWSTA) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (repeated)
        return (twi_status == 0x10);

    return (twi_status == 0x08);
}

uint8_t twi_send(uint8_t data, uint8_t expected_status)
{
    TWDR = data;

    TWCR = (1 << TWINT) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    return (twi_status == expected_status);
}

uint8_t twi_receive_ack(uint8_t *data)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN)  |
           (1 << TWEA);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (twi_status != 0x50)
        return 0;

    *data = TWDR;
    return 1;
}

uint8_t twi_receive_nack(uint8_t *data)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (twi_status != 0x58)
        return 0;

    *data = TWDR;
    return 1;
}
