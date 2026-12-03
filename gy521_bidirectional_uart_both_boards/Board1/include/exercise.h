#ifndef EXERCISE_H
#define EXERCISE_H

#include <stdint.h>

typedef struct
{
    float reference_angle;
    float max_deviation;
    uint8_t initialized;
    uint8_t moved;
    uint8_t count;
    uint8_t target;
    uint8_t exercise_type;
} ExerciseCounter;

void exercise_init(ExerciseCounter *exercise, uint8_t target);
void exercise_update(ExerciseCounter *exercise, float angle);
void exercise_reset(ExerciseCounter *exercise);
void exercise_set_config(ExerciseCounter *exercise,
                         uint8_t exercise_type,
                         uint8_t target);

#endif
