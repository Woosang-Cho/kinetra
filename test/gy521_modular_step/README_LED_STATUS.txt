LED STATUS INDICATORS
=====================

LCD and LEDs operate simultaneously. The LCD continues to show the exercise
count, target, angle, and current state. Three LEDs provide a quick state cue.

PB0: READY  - waiting for the movement / after reset
PB1: MOVING - the measured angle has crossed the movement threshold
PB2: DONE   - the target repetition count has been reached

The implementation assumes active-low LEDs (LOW = ON, HIGH = OFF).
Exactly one of PB0~PB2 is ON during normal operation. DONE takes priority and
remains displayed until the PD7 reset button is pressed. Reset clears the
repetition count and makes the next valid angle the new neutral reference.

Only PB0~PB2 are configured/changed by the LED module; other PORTB pins are
left untouched. If the board LEDs turn out to be active-high, invert the
ON/OFF logic in src/led.c.
