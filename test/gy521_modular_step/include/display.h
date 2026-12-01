#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

void lcd_line(uint8_t row, const char *text);
void display_exercise(uint8_t exercise_type,
                      uint8_t count,
                      uint8_t target,
                      float angle,
                      uint8_t moved);
void display_error(uint8_t error_code);
void display_read_error(void);

#endif
