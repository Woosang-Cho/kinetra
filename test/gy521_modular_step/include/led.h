#ifndef LED_H
#define LED_H

#include <stdint.h>

/* Board LEDs are assumed to be active-low (LOW = ON). */
typedef enum
{
    LED_STATE_READY = 0,
    LED_STATE_MOVING,
    LED_STATE_DONE
} LedState;

void led_init(void);
void led_set_state(LedState state);

#endif
