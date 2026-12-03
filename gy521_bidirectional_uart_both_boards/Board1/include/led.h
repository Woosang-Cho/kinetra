#ifndef LED_H
#define LED_H

#include <stdint.h>

typedef enum
{
    LED_READY = 0,
    LED_MOVING,
    LED_DONE
} LedState;

void led_init(void);
void led_set_state(LedState state);

#endif
