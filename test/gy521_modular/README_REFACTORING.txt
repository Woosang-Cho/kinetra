GY-521 modular refactoring notes

Directory layout expected:

gy521/
  Makefile
  main.c
  main.elf       (generated)
  main.hex       (generated)
  src/
    attitude.c
    button.c
    display.c
    filter.c
    mpu6050.c
    twi.c
    lcd.c        <-- move your existing LCD driver source here
  include/
    attitude.h
    button.h
    config.h
    display.h
    filter.h
    lcd.h         <-- move your existing LCD driver header here
    mpu6050.h
    twi.h

Important:
1. The original LCD driver implementation was not part of the supplied main.c.
   Preserve your existing lcd.c and lcd.h; move them into src/ and include/.
2. This Makefile compiles main.c plus every .c file directly inside src/.
3. Header lookup includes include/ via -Iinclude.
4. main.elf and main.hex remain in the project root, matching the current
   avr-debug extension's expected output location.
5. Before testing, back up or commit the original working version.

Build:
  make clean
  make

This refactor preserves the existing accelerometer-only behavior:
- MPU6050 address 0x68
- accelerometer range +/-2g
- same WHO_AM_I check and TWI error codes
- same Roll/Pitch formulas
- same EMA alpha 0.10
- same PD7 active-low button and 20 ms debounce
- same four LCD pages
- same 50 ms delay in the main loop
