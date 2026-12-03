#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>
#include "attitude.h"

typedef struct
{
    float roll;
    float pitch;
    uint8_t initialized;
} EMAFilter;

typedef struct
{
    float roll;
    float pitch;
    uint8_t initialized;
} ComplementaryFilter;

/* Existing angle EMA (kept for diagnostics/other uses). */
void ema_update(EMAFilter *filter,
                const Attitude *input,
                Attitude *output);

/* Timer1-based elapsed time measurement. Timer1 prescaler = 64. */
void filter_timer_init(void);
void filter_timer_reset(void);
float filter_get_dt(void);

/* Fuse accelerometer angles with bias-corrected gyro rates in deg/s. */
void complementary_update(ComplementaryFilter *filter,
                          const Attitude *accel,
                          float gyro_x_dps,
                          float gyro_y_dps,
                          float dt,
                          Attitude *output);

#endif
