BOARD 1 STANDALONE DEMO
=======================

Board 2 is not required. Board 1 runs independently with these defaults:
- Exercise: ARM
- Target: 5 repetitions
- Sensor: GY-521 / MPU6050
- Display page: press the PD7 button until page 6 (exercise counter) appears

Demo procedure
---------------
1. Connect the GY-521 to Board 1 and power the board.
2. Keep the sensor still during gyro calibration.
3. After startup, press PD7 repeatedly until the LCD shows DEMO ARM 0/5.
4. Keep the sensor in its initial position briefly; this becomes the reference angle.
5. Tilt the sensor until the fused roll angle differs from the reference by at least
   about 20 degrees, then return it close to the starting angle (within about 8 degrees).
6. Each completed out-and-back movement increments the counter once. At 5/5,
   the LCD displays ARM DONE.

PD7 remains a display-page button. It does not change the exercise configuration.
Board 2 UART reception is intentionally not used in this standalone build.

Build
-----
make clean
make

The movement thresholds are simple demonstration thresholds, not clinical
rehabilitation criteria.

LED status indicators are also enabled: PB0=READY, PB1=MOVING, PB2=DONE.
The code assumes active-low LEDs (LOW turns an LED on). LCD continues to show
the exercise state and angle at the same time.
