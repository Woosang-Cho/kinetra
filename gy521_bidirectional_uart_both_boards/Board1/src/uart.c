#include <avr/io.h>
#include <stdint.h>
#include "uart.h"

/*
 * ATmega128 USART0
 * 16 MHz, asynchronous normal speed, 9600 bps
 * 8 data bits, even parity, 1 stop bit
 */
void uart_init(void)
{
    // 9600 baud, 16MHz, normal speed
    UBRR0H = 0;
    UBRR0L = 103;

    // RX, TX enable
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // 8 data bits, even parity, 1 stop bit (8E1)
    UCSR0C = (1 << UPM01) |
             (1 << UCSZ01) |
             (1 << UCSZ00);
}

uint8_t uart_available(void)
{
    return (UCSR0A & (1 << RXC0)) != 0;
}

/* Returns 1 only when a valid byte was received. */
uint8_t uart_read_byte(uint8_t *data)
{
    uint8_t status;

    if (!uart_available())
        return 0;

    status = UCSR0A;

    /* Discard bytes with parity, framing, or overrun errors. */
    if (status & ((1 << FE0) | (1 << DOR0) | (1 << UPE0)))
    {
        (void)UDR0;
        return 0;
    }

    *data = UDR0;
    return 1;
}


/* Send one byte through USART0 TXD0. */
void uart_send_byte(uint8_t data)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
        /* Wait until the transmit data register is empty. */
    }

    UDR0 = data;
}
