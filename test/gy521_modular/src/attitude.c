#include <math.h>

#include "config.h"
#include "attitude.h"

void attitude_calculate(int16_t ax, int16_t ay, int16_t az,
                        Attitude *attitude)
{
    float fx = (float)ax;
    float fy = (float)ay;
    float fz = (float)az;

    attitude->roll = atan2f(fy, fz) * 180.0f / PI;

    attitude->pitch = atan2f(
        -fx,
        sqrtf(fy * fy + fz * fz)
    ) * 180.0f / PI;
}
