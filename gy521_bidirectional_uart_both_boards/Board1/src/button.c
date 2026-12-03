#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "button.h"

void button_init(void)
{
    DDRD &= ~(1 << PD7);   /* PD7 input */
    PORTD &= ~(1 << PD7);  /* Internal pull-up disabled */
}

uint8_t button_pressed(void)
{
    static uint8_t latched = 0;

    /* Button pressed: LOW */
    if (!(PIND & (1 << PD7)))
    {
        if (!latched)
        {
            _delay_ms(20);

            if (!(PIND & (1 << PD7)))
            {
                latched = 1;
                return 1;
            }
        }
    }
    else
    {
        /* Button released: HIGH */
        if (latched)
        {
            _delay_ms(20);

            if (PIND & (1 << PD7))
            {
                latched = 0;
            }
        }
    }

    return 0;
}
