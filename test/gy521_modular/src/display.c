#include <stdio.h>
#include <stdint.h>

#include "lcd.h"
#include "twi.h"
#include "display.h"

void lcd_line(uint8_t row, const char *text)
{
    char buffer[17];
    uint8_t i = 0;

    while (i < 16 && text[i] != '\0')
    {
        buffer[i] = text[i];
        i++;
    }

    while (i < 16)
    {
        buffer[i] = ' ';
        i++;
    }

    buffer[16] = '\0';

    LCD_gotoxy(row, 0);
    LCD_string(buffer);
}

static void format_angle(char *buffer, float angle)
{
    int16_t value = (int16_t)(angle * 10.0f);
    char sign = '+';

    if (value < 0)
    {
        sign = '-';
        value = -value;
    }

    snprintf(buffer, 8, "%c%03d.%d",
             sign, value / 10, value % 10);
}

void display_accel_xy(int16_t ax, int16_t ay)
{
    char line[17];

    snprintf(line, sizeof(line), "X:%+6d", ax);
    lcd_line(0, line);

    snprintf(line, sizeof(line), "Y:%+6d", ay);
    lcd_line(1, line);
}

void display_accel_z(int16_t az)
{
    char line[17];

    lcd_line(0, "ACCEL Z AXIS");

    snprintf(line, sizeof(line), "Z:%+6d", az);
    lcd_line(1, line);
}

void display_roll(float raw, float filtered)
{
    char line[17];
    char raw_value[8];
    char filt_value[8];

    format_angle(raw_value, raw);
    format_angle(filt_value, filtered);

    lcd_line(0, "ROLL RAW/FILT");

    snprintf(line, sizeof(line), "R:%sF:%s",
             raw_value, filt_value);

    lcd_line(1, line);
}

void display_pitch(float raw, float filtered)
{
    char line[17];
    char raw_value[8];
    char filt_value[8];

    format_angle(raw_value, raw);
    format_angle(filt_value, filtered);

    lcd_line(0, "PITCH RAW/FILT");

    snprintf(line, sizeof(line), "R:%sF:%s",
             raw_value, filt_value);

    lcd_line(1, line);
}

void display_error(uint8_t error_code)
{
    char line[17];

    snprintf(line, sizeof(line),
             "INIT E:%u T:%u",
             error_code, twi_error);

    lcd_line(0, line);

    snprintf(line, sizeof(line),
             "STATUS: %02X",
             twi_status);

    lcd_line(1, line);
}

void display_read_error(void)
{
    char line[17];

    lcd_line(0, "MPU READ ERROR");

    snprintf(line, sizeof(line), "E:%u ST:%02X",
             twi_error, twi_status);

    lcd_line(1, line);
}
