#ifndef CONFIG_H
#define CONFIG_H

#define MPU_ADDR       0x68

#define REG_PWR_MGMT   0x6B
#define REG_ACCEL_CFG  0x1C
#define REG_WHO_AM_I   0x75
#define REG_ACCEL_XOUT 0x3B

#define PI             3.14159265f
#define ALPHA          0.10f

#define SAMPLE_DELAY   50
#define TWI_TIMEOUT    60000UL

#endif
