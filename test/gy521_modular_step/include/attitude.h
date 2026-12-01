#ifndef ATTITUDE_H
#define ATTITUDE_H

#include <stdint.h>

typedef struct
{
    float roll;
    float pitch;
} Attitude;

void attitude_calculate(int16_t ax, int16_t ay, int16_t az,
                        Attitude *attitude);

#endif
