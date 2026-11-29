#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "lcd.h"
#include "twi.h"
#include "mpu6050.h"
#include "attitude.h"
#include "filter.h"
#include "button.h"
#include "display.h"
#include "config.h"

int main(void)
{
    int16_t ax, ay, az;
    uint8_t init_result;
    uint8_t page = 0;

    Attitude raw_attitude;
    Attitude filtered_attitude;
    EMAFilter angle_filter = {0.0f, 0.0f, 0};

    LCD_init();

    button_init();
    twi_init();

    _delay_ms(100);

    /* MPU6050 initialization */
    init_result = mpu_init();

    if (init_result != 0)
    {
        display_error(init_result);

        while (1)
            _delay_ms(100);
    }

    lcd_line(0, "MPU6050 READY");
    lcd_line(1, "PD7: CHANGE PAGE");

    _delay_ms(1000);

    while (1)
    {
        /* Read accelerometer */
        if (!mpu_read_accel(&ax, &ay, &az))
        {
            display_read_error();
            _delay_ms(500);
            continue;
        }

        /* Calculate Roll/Pitch from accelerometer */
        attitude_calculate(ax, ay, az, &raw_attitude);

        /* Apply EMA filter */
        ema_update(&angle_filter, &raw_attitude, &filtered_attitude);

        /* PD7 button: next page */
        if (button_pressed())
        {
            page = (page + 1) % 4;
        }

        /* Display current page */
        switch (page)
        {
            case 0:
                display_accel_xy(ax, ay);
                break;

            case 1:
                display_accel_z(az);
                break;

            case 2:
                display_roll(raw_attitude.roll, filtered_attitude.roll);
                break;

            case 3:
                display_pitch(raw_attitude.pitch, filtered_attitude.pitch);
                break;
        }

        _delay_ms(SAMPLE_DELAY);
    }

    return 0;
}
