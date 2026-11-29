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

void ema_update(EMAFilter *filter,
                const Attitude *input,
                Attitude *output);

#endif
