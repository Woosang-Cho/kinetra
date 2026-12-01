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
    int32_t value = (int32_t)(angle * 10.0f);
    uint16_t magnitude;
    uint16_t whole;

    char sign = '+';

    if (value < 0)
    {
        sign = '-';
        value = -value;
    }

    /* Roll/Pitch range protection */
    if (value > 1800)
        value = 1800;

    magnitude = (uint16_t)value;
    whole = magnitude / 10;

    buffer[0] = sign;
    buffer[1] = '0' + (whole / 100) % 10;
    buffer[2] = '0' + (whole / 10) % 10;
    buffer[3] = '0' + whole % 10;
    buffer[4] = '.';
    buffer[5] = '0' + magnitude % 10;
    buffer[6] = '\0';
}

void display_exercise(uint8_t exercise_type,
                     uint8_t count,
                     uint8_t target,
                     float angle,
                     uint8_t moved)
{
    char line[17];
    char angle_value[7];

    format_angle(angle_value, angle);

    if (count >= target)
    {
        if (exercise_type == 0)
            snprintf(line, sizeof(line), "ARM DONE %u/%u", count, target);
        else
            snprintf(line, sizeof(line), "LEG DONE %u/%u", count, target);

        lcd_line(0, line);
    }
    else
    {
        if (exercise_type == 0)
            snprintf(line, sizeof(line), "DEMO ARM %u/%u",
                     count, target);
        else
            snprintf(line, sizeof(line), "DEMO LEG %u/%u",
                     count, target);

        lcd_line(0, line);
    }

    if (count >= target)
        snprintf(line, sizeof(line), "F%s DONE", angle_value);
    else
        snprintf(line, sizeof(line), "F%s %s",
                 angle_value, moved ? "MOVING" : "READY");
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
