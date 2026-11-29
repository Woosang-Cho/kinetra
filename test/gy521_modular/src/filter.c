#include "config.h"
#include "filter.h"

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
