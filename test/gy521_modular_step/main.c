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
#include "exercise.h"
#include "led.h"

int main(void)
{
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    int16_t cgx, cgy, cgz;
    int16_t bias_gx = 0, bias_gy = 0, bias_gz = 0;

    uint8_t init_result;

    float dt;
    float gyro_x_dps;
    float gyro_y_dps;

    Attitude accel_attitude;
    Attitude fused_attitude;

    ComplementaryFilter attitude_filter = {0.0f, 0.0f, 0};
    ExerciseCounter exercise;

    LCD_init();
    button_init();
    led_init();
    led_set_state(LED_STATE_READY);
    twi_init();
    filter_timer_init();

    /* Standalone demo: ARM exercise, target 5 repetitions. */
    exercise_init(&exercise, 5);
    exercise.exercise_type = 0;

    _delay_ms(100);

    init_result = mpu_init();

    if (init_result != 0)
    {
        display_error(init_result);
        while (1)
            _delay_ms(100);
    }

    lcd_line(0, "GYRO CALIBRATION");
    lcd_line(1, "KEEP SENSOR STILL");
    _delay_ms(1000);

    if (!mpu_calibrate_gyro(&bias_gx, &bias_gy, &bias_gz))
    {
        display_error(7);
        while (1)
            _delay_ms(100);
    }

    lcd_line(0, "CALIBRATION DONE");
    lcd_line(1, "STARTING...");
    _delay_ms(1000);

    filter_timer_reset();

    while (1)
    {
        if (!mpu_read_accel(&ax, &ay, &az))
        {
            display_read_error();
            _delay_ms(100);
            filter_timer_reset();
            continue;
        }

        if (!mpu_read_gyro(&gx, &gy, &gz))
        {
            display_read_error();
            _delay_ms(100);
            filter_timer_reset();
            continue;
        }

        mpu_apply_gyro_bias(
            gx, gy, gz,
            bias_gx, bias_gy, bias_gz,
            &cgx, &cgy, &cgz
        );

        attitude_calculate(ax, ay, az, &accel_attitude);

        dt = filter_get_dt();
        if (dt > 0.20f)
            dt = 0.0f;

        gyro_x_dps = (float)cgx / GYRO_SENSITIVITY;
        gyro_y_dps = (float)cgy / GYRO_SENSITIVITY;

        complementary_update(
            &attitude_filter,
            &accel_attitude,
            gyro_x_dps,
            gyro_y_dps,
            dt,
            &fused_attitude
        );

        exercise_update(&exercise, fused_attitude.roll);

        /* PD7 button: reset count and recalibrate the neutral angle. */
        if (button_pressed())
            exercise_reset(&exercise);

        /* LED state follows the exercise state; DONE has highest priority. */
        if (exercise.count >= exercise.target)
            led_set_state(LED_STATE_DONE);
        else if (exercise.moved)
            led_set_state(LED_STATE_MOVING);
        else
            led_set_state(LED_STATE_READY);

        /* LCD and LEDs show the same exercise state simultaneously. */
        display_exercise(
            exercise.exercise_type,
            exercise.count,
            exercise.target,
            fused_attitude.roll,
            exercise.moved
        );

        _delay_ms(SAMPLE_DELAY);
    }

    return 0;
}
