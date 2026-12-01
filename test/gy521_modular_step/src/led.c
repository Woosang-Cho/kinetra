#include <avr/io.h>
#include "led.h"

#define LED_READY_MASK  (1 << PB0)
#define LED_MOVING_MASK (1 << PB1)
#define LED_DONE_MASK   (1 << PB2)
#define LED_MASK        (LED_READY_MASK | LED_MOVING_MASK | LED_DONE_MASK)

void led_init(void)
{
    /* Configure PB0~PB2 as outputs without changing other PORTB pins. */
    DDRB |= LED_MASK;

    /* Active-low LEDs: HIGH means OFF. */
    PORTB |= LED_MASK;
}

void led_set_state(LedState state)
{
    uint8_t on_mask = 0;

    switch (state)
    {
        case LED_STATE_READY:
            on_mask = LED_READY_MASK;
            break;

        case LED_STATE_MOVING:
            on_mask = LED_MOVING_MASK;
            break;

        case LED_STATE_DONE:
            on_mask = LED_DONE_MASK;
            break;

        default:
            on_mask = LED_READY_MASK;
            break;
    }

    /* Turn all three LEDs OFF, then turn ON exactly one LED (LOW). */
    PORTB = (PORTB & (uint8_t)~LED_MASK) | LED_MASK;
    PORTB &= (uint8_t)~on_mask;
}
