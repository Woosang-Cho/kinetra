#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

uint8_t mpu_init(void);
uint8_t mpu_read_accel(int16_t *ax, int16_t *ay, int16_t *az);

#endif
