GY521 modular - Step 2: complementary filter

Changes:
- Added Timer1-based dt measurement in src/filter.c.
- Added ComplementaryFilter API in include/filter.h.
- Complementary filter fuses accelerometer Roll/Pitch with bias-corrected gyro X/Y rates.
- main.c now orchestrates calibration, sensor reads, dt measurement, and fusion.
- The existing 10-sample gyro moving average remains only for the LCD diagnostic page.
  The complementary filter integrates bias-corrected gyro samples directly to avoid
  the additional latency of a 10-sample moving average.
- Roll/Pitch LCD pages compare accelerometer-only angles with fused angles.

Timer assumptions:
- ATmega128 at 16 MHz.
- Timer1 is configured in normal mode with prescaler 64.
- Timer tick = 4 us; unsigned 16-bit subtraction handles wraparound if calls are
  less than one timer overflow apart (~262 ms).
- Timer1 must remain unused by other project modules while this implementation is active.

Build on the user's AVR toolchain:
  make clean
  make

Hardware validation required:
- Check roll/pitch sign while rotating the sensor around each axis.
- Check fused angle stability and response.
- If board mounting axes differ from the assumed mapping, adjust gyro axis/sign mapping.
