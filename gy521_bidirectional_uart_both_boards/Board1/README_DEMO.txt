GY-521 Standalone Demo (Board 1 only)
=====================================

LCD
---
The LCD now has one fixed exercise screen. The accelerometer/gyro diagnostic
pages and page switching have been removed.

Button
------
PD7 is now a reset button (active LOW, matching the existing button wiring).
Pressing it:
- resets the repetition count to zero;
- clears the current movement state;
- captures a new neutral/reference angle from the next sensor sample;
- preserves exercise type and target count.

Standalone defaults
-------------------
- Exercise type: ARM
- Target: 5 repetitions

Movement counting
-----------------
A repetition is counted after the fused roll angle moves at least 20 degrees
away from the reference angle and then returns within 8 degrees of it.

Build
-----
make clean
make

Keep the MPU6050 still during startup gyro calibration. After startup, press
PD7 once while the sensor is in its desired neutral position to reset the
counter and establish the reference angle.
