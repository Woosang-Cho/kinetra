#include "exercise.h"

#define MOVE_THRESHOLD_DEG   20.0f
#define RETURN_THRESHOLD_DEG  8.0f

static float angle_difference(float angle, float reference)
{
    float difference = angle - reference;

    while (difference > 180.0f)
        difference -= 360.0f;

    while (difference < -180.0f)
        difference += 360.0f;

    return difference;
}

static float absolute_float(float value)
{
    return (value < 0.0f) ? -value : value;
}

void exercise_init(ExerciseCounter *exercise, uint8_t target)
{
    exercise->reference_angle = 0.0f;
    exercise->max_deviation = 0.0f;
    exercise->initialized = 0;
    exercise->moved = 0;
    exercise->count = 0;
    exercise->target = target;
    exercise->exercise_type = 0;
}

void exercise_set_config(ExerciseCounter *exercise,
                         uint8_t exercise_type,
                         uint8_t target)
{
    exercise->exercise_type = exercise_type;
    exercise->target = target;
    exercise->count = 0;
    exercise->moved = 0;
    exercise->max_deviation = 0.0f;
    exercise->initialized = 0;
}


void exercise_reset(ExerciseCounter *exercise)
{
    /* Keep exercise type and target, but establish a new neutral angle. */
    exercise->reference_angle = 0.0f;
    exercise->max_deviation = 0.0f;
    exercise->initialized = 0;
    exercise->moved = 0;
    exercise->count = 0;
}

void exercise_update(ExerciseCounter *exercise, float angle)
{
    float deviation;

    /* The first valid fused angle becomes the neutral reference angle. */
    if (!exercise->initialized)
    {
        exercise->reference_angle = angle;
        exercise->initialized = 1;
        return;
    }

    deviation = absolute_float(
        angle_difference(angle, exercise->reference_angle)
    );

    if (!exercise->moved)
    {
        if (deviation >= MOVE_THRESHOLD_DEG)
        {
            exercise->moved = 1;
            exercise->max_deviation = deviation;
        }
    }
    else
    {
        if (deviation > exercise->max_deviation)
            exercise->max_deviation = deviation;

        /* One repetition is counted only after returning near the reference. */
        if (deviation <= RETURN_THRESHOLD_DEG)
        {
            if (exercise->count < exercise->target)
                exercise->count++;

            exercise->moved = 0;
            exercise->max_deviation = 0.0f;
        }
    }
}
