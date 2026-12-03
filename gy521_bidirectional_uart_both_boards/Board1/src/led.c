#include <avr/io.h>
#include "led.h"

/* PB0=READY, PB1=MOVING, PB2=DONE. LEDs are active LOW. */
#define LED_MASK ((1 << PB0) | (1 << PB1) | (1 << PB2))

void led_init(void)
{
    DDRB |= LED_MASK;
    PORTB |= LED_MASK; /* HIGH turns all LEDs off. */
}

void led_set_state(LedState state)
{
    uint8_t output = PORTB | LED_MASK; /* Start with all LEDs off. */

    switch (state)
    {
        case LED_READY:
            output &= ~(1 << PB0);
            break;

        case LED_MOVING:
            output &= ~(1 << PB1);
            break;

        case LED_DONE:
            output &= ~(1 << PB2);
            break;

        default:
            break;
    }

    PORTB = output;
}
