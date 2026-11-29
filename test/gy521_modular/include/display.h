#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

void lcd_line(uint8_t row, const char *text);
void display_accel_xy(int16_t ax, int16_t ay);
void display_accel_z(int16_t az);
void display_roll(float raw, float filtered);
void display_pitch(float raw, float filtered);
void display_error(uint8_t error_code);
void display_read_error(void);

#endif
