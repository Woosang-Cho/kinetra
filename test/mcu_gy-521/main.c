
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "lcd.h"

// ========================================
// CONFIGURATION
// ========================================

#define MPU_ADDR       0x68

#define REG_PWR_MGMT   0x6B
#define REG_ACCEL_CFG  0x1C
#define REG_WHO_AM_I   0x75
#define REG_ACCEL_XOUT 0x3B

#define PI             3.14159265f
#define ALPHA          0.10f

#define SAMPLE_DELAY   50
#define TWI_TIMEOUT    60000UL

// ========================================
// GLOBAL VARIABLES
// ========================================

uint8_t twi_status = 0;
uint8_t twi_error = 0;

float roll_raw = 0.0f;
float pitch_raw = 0.0f;

float roll_filtered = 0.0f;
float pitch_filtered = 0.0f;

uint8_t filter_initialized = 0;
uint8_t page = 0;

// ========================================
// TWI / I2C
// ========================================

uint8_t twi_wait(void)
{
    uint32_t timeout = TWI_TIMEOUT;

    while (!(TWCR & (1 << TWINT)))
    {
        if (--timeout == 0)
            return 0;
    }

    return 1;
}

void twi_init(void)
{
    TWSR = 0x00;
    TWBR = 72;
    TWCR = (1 << TWEN);
}

void twi_stop(void)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN)  |
           (1 << TWSTO);

    // STOP condition 완료 대기
    uint32_t timeout = TWI_TIMEOUT;

    while (TWCR & (1 << TWSTO))
    {
        if (--timeout == 0)
            break;
    }
}

uint8_t twi_start(uint8_t repeated)
{
    TWCR = (1 << TWINT) |
           (1 << TWSTA) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (repeated)
        return (twi_status == 0x10);

    return (twi_status == 0x08);
}

uint8_t twi_send(uint8_t data, uint8_t expected_status)
{
    TWDR = data;

    TWCR = (1 << TWINT) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    return (twi_status == expected_status);
}

uint8_t twi_receive_ack(uint8_t *data)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN)  |
           (1 << TWEA);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (twi_status != 0x50)
        return 0;

    *data = TWDR;

    return 1;
}

uint8_t twi_receive_nack(uint8_t *data)
{
    TWCR = (1 << TWINT) |
           (1 << TWEN);

    if (!twi_wait())
        return 0;

    twi_status = TWSR & 0xF8;

    if (twi_status != 0x58)
        return 0;

    *data = TWDR;

    return 1;
}

// ========================================
// MPU6050 REGISTER WRITE
// ========================================

uint8_t mpu_write_reg(uint8_t reg, uint8_t value)
{
    if (!twi_start(0))
    {
        twi_error = 11;
        twi_stop();
        return 0;
    }

    // SLA + W
    if (!twi_send((MPU_ADDR << 1), 0x18))
    {
        twi_error = 12;
        twi_stop();
        return 0;
    }

    // Register address
    if (!twi_send(reg, 0x28))
    {
        twi_error = 13;
        twi_stop();
        return 0;
    }

    // Register data
    if (!twi_send(value, 0x28))
    {
        twi_error = 14;
        twi_stop();
        return 0;
    }

    twi_stop();

    return 1;
}

// ========================================
// MPU6050 REGISTER READ
// ========================================

uint8_t mpu_read_regs(uint8_t reg, uint8_t *buffer,
                      uint8_t length)
{
    if (length == 0)
        return 0;

    // START
    if (!twi_start(0))
    {
        twi_error = 21;
        twi_stop();
        return 0;
    }

    // SLA + W
    if (!twi_send((MPU_ADDR << 1), 0x18))
    {
        twi_error = 22;
        twi_stop();
        return 0;
    }

    // Register address
    if (!twi_send(reg, 0x28))
    {
        twi_error = 23;
        twi_stop();
        return 0;
    }

    // Repeated START
    if (!twi_start(1))
    {
        twi_error = 24;
        twi_stop();
        return 0;
    }

    // SLA + R
    if (!twi_send((MPU_ADDR << 1) | 1, 0x40))
    {
        twi_error = 25;
        twi_stop();
        return 0;
    }

    // Read data
    for (uint8_t i = 0; i < length; i++)
    {
        uint8_t success;

        if (i < length - 1)
            success = twi_receive_ack(&buffer[i]);
        else
            success = twi_receive_nack(&buffer[i]);

        if (!success)
        {
            twi_error = 26;
            twi_stop();
            return 0;
        }
    }

    twi_stop();

    return 1;
}

// ========================================
// MPU6050 INITIALIZATION
// ========================================

uint8_t mpu_init(void)
{
    uint8_t who;

    // Wake up MPU6050
    if (!mpu_write_reg(REG_PWR_MGMT, 0x00))
        return 1;

    _delay_ms(100);

    // Accelerometer range: +/- 2g
    if (!mpu_write_reg(REG_ACCEL_CFG, 0x00))
        return 2;

    // WHO_AM_I check
    if (!mpu_read_regs(REG_WHO_AM_I, &who, 1))
        return 3;

    if (who != 0x68)
        return 4;

    return 0;
}

// ========================================
// ACCELEROMETER
// ========================================

int16_t combine_bytes(uint8_t high, uint8_t low)
{
    return (int16_t)(((uint16_t)high << 8) | low);
}

uint8_t mpu_read_accel(int16_t *ax, int16_t *ay,
                       int16_t *az)
{
    uint8_t data[6];

    if (!mpu_read_regs(REG_ACCEL_XOUT, data, 6))
        return 0;

    *ax = combine_bytes(data[0], data[1]);
    *ay = combine_bytes(data[2], data[3]);
    *az = combine_bytes(data[4], data[5]);

    return 1;
}

// ========================================
// ANGLE CALCULATION
// ========================================

void calculate_angles(int16_t ax, int16_t ay, int16_t az)
{
    float fx = (float)ax;
    float fy = (float)ay;
    float fz = (float)az;

    roll_raw = atan2f(fy, fz) * 180.0f / PI;

    pitch_raw = atan2f(
        -fx,
        sqrtf(fy * fy + fz * fz)
    ) * 180.0f / PI;
}

// ========================================
// EMA FILTER
// ========================================

void apply_filter(void)
{
    if (!filter_initialized)
    {
        roll_filtered = roll_raw;
        pitch_filtered = pitch_raw;

        filter_initialized = 1;
    }
    else
    {
        roll_filtered =
            ALPHA * roll_raw +
            (1.0f - ALPHA) * roll_filtered;

        pitch_filtered =
            ALPHA * pitch_raw +
            (1.0f - ALPHA) * pitch_filtered;
    }
}

// ========================================
// LCD HELPERS
// ========================================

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

// ========================================
// ANGLE FORMAT
// ========================================

void format_angle(char *buffer, float angle)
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

// ========================================
// DISPLAY PAGE 0: ACCEL X / Y
// ========================================

void display_accel_xy(int16_t ax, int16_t ay)
{
    char line[17];

    snprintf(line, sizeof(line), "X:%+6d", ax);
    lcd_line(0, line);

    snprintf(line, sizeof(line), "Y:%+6d", ay);
    lcd_line(1, line);
}

// ========================================
// DISPLAY PAGE 1: ACCEL Z
// ========================================

void display_accel_z(int16_t az)
{
    char line[17];

    lcd_line(0, "ACCEL Z AXIS");

    snprintf(line, sizeof(line), "Z:%+6d", az);
    lcd_line(1, line);
}

// ========================================
// DISPLAY PAGE 2: ROLL RAW / FILTERED
// ========================================

void display_roll(float raw, float filtered)
{
    char line[17];
    char raw_value[8];
    char filt_value[8];

    format_angle(raw_value, raw);
    format_angle(filt_value, filtered);

    lcd_line(0, "ROLL RAW/FILT");

    // 16 characters maximum
    snprintf(line, sizeof(line), "R:%sF:%s",
             raw_value, filt_value);

    lcd_line(1, line);
}

// ========================================
// DISPLAY PAGE 3: PITCH RAW / FILTERED
// ========================================

void display_pitch(float raw, float filtered)
{
    char line[17];
    char raw_value[8];
    char filt_value[8];

    format_angle(raw_value, raw);
    format_angle(filt_value, filtered);

    lcd_line(0, "PITCH RAW/FILT");

    // 16 characters maximum
    snprintf(line, sizeof(line), "R:%sF:%s",
             raw_value, filt_value);

    lcd_line(1, line);
}

// ========================================
// BUTTON: PD7
// PULL-UP: PRESSED = LOW
// ========================================

void button_init(void)
{
    DDRD &= ~(1 << PD7);   // PD7 입력
    PORTD &= ~(1 << PD7); // 내부 풀업 비활성화
}

uint8_t button_pressed(void)
{
    static uint8_t latched = 0;

    // 버튼을 누른 상태: LOW
    if (!(PIND & (1 << PD7)))
    {
        if (!latched)
        {
            _delay_ms(20);

            if (!(PIND & (1 << PD7)))
            {
                latched = 1;
                return 1;
            }
        }
    }
    else
    {
        // 버튼에서 손을 뗀 상태: HIGH
        if (latched)
        {
            _delay_ms(20);

            if (PIND & (1 << PD7))
            {
                latched = 0;
            }
        }
    }

    return 0;
}

// ========================================
// ERROR DISPLAY
// ========================================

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

// ========================================
// MAIN
// ========================================

int main(void)
{
    int16_t ax, ay, az;
    uint8_t init_result;

    LCD_init();

    button_init();
    twi_init();

    _delay_ms(100);

    // MPU6050 initialization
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
        // Read accelerometer
        if (!mpu_read_accel(&ax, &ay, &az))
        {
            char line[17];

            lcd_line(0, "MPU READ ERROR");

            snprintf(line, sizeof(line), "E:%u ST:%02X",
                     twi_error, twi_status);

            lcd_line(1, line);

            _delay_ms(500);
            continue;
        }

        // Calculate angles
        calculate_angles(ax, ay, az);

        // Apply EMA filter
        apply_filter();

        // PD7 button: next page
        if (button_pressed())
        {
            page = (page + 1) % 4;
        }

        // Display current page
        switch (page)
        {
            case 0:
                display_accel_xy(ax, ay);
                break;

            case 1:
                display_accel_z(az);
                break;

            case 2:
                display_roll(roll_raw, roll_filtered);
                break;

            case 3:
                display_pitch(pitch_raw, pitch_filtered);
                break;
        }

        _delay_ms(SAMPLE_DELAY);
    }

    return 0;
}
