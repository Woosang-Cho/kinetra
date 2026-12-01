#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

uint8_t mpu_init(void);

uint8_t mpu_read_accel(
    int16_t *ax,
    int16_t *ay,
    int16_t *az
);

uint8_t mpu_read_gyro(
    int16_t *gx,
    int16_t *gy,
    int16_t *gz
);

/* Measure gyro bias */
uint8_t mpu_calibrate_gyro(
    int16_t *bias_gx,
    int16_t *bias_gy,
    int16_t *bias_gz
);

/* Apply gyro bias correction */
void mpu_apply_gyro_bias(
    int16_t gx,
    int16_t gy,
    int16_t gz,
    int16_t bias_gx,
    int16_t bias_gy,
    int16_t bias_gz,
    int16_t *corrected_gx,
    int16_t *corrected_gy,
    int16_t *corrected_gz
);

#endif