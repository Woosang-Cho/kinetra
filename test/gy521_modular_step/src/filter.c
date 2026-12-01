#include <avr/io.h>

#include "config.h"
#include "filter.h"

static uint16_t previous_ticks = 0;

void ema_update(EMAFilter *filter,
                const Attitude *input,
                Attitude *output)
{
    if (!filter->initialized)
    {
        filter->roll = input->roll;
        filter->pitch = input->pitch;
        filter->initialized = 1;
    }
    else
    {
        filter->roll =
            ALPHA * input->roll +
            (1.0f - ALPHA) * filter->roll;

        filter->pitch =
            ALPHA * input->pitch +
            (1.0f - ALPHA) * filter->pitch;
    }

    output->roll = filter->roll;
    output->pitch = filter->pitch;
}

void filter_timer_init(void)
{
    /* Timer1 normal mode, prescaler 64: 4 us per tick at 16 MHz. */
    TCCR1A = 0x00;
    TCCR1B = (1 << CS11) | (1 << CS10);
    TCNT1 = 0;
    previous_ticks = 0;
}

void filter_timer_reset(void)
{
    previous_ticks = TCNT1;
}

float filter_get_dt(void)
{
    uint16_t current_ticks = TCNT1;
    uint16_t elapsed_ticks = (uint16_t)(current_ticks - previous_ticks);

    previous_ticks = current_ticks;

    /* 16 MHz / 64 = 250 kHz, so one tick is 4 microseconds. */
    return (float)elapsed_ticks * 0.000004f;
}

void complementary_update(ComplementaryFilter *filter,
                          const Attitude *accel,
                          float gyro_x_dps,
                          float gyro_y_dps,
                          float dt,
                          Attitude *output)
{
    if (!filter->initialized)
    {
        filter->roll = accel->roll;
        filter->pitch = accel->pitch;
        filter->initialized = 1;
    }
    else
    {
        float gyro_roll = filter->roll + gyro_x_dps * dt;
        float gyro_pitch = filter->pitch + gyro_y_dps * dt;

        filter->roll =
            COMPLEMENTARY_ALPHA * gyro_roll +
            (1.0f - COMPLEMENTARY_ALPHA) * accel->roll;

        filter->pitch =
            COMPLEMENTARY_ALPHA * gyro_pitch +
            (1.0f - COMPLEMENTARY_ALPHA) * accel->pitch;
    }

    output->roll = filter->roll;
    output->pitch = filter->pitch;
}
