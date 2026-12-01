BOARD 1 UPDATE - EXERCISE COUNTER + USART0 RX
================================================

1. Added modules
---------------
include/uart.h, src/uart.c
    USART0 setup and non-blocking one-byte receive.
    9600 bps, asynchronous, 8 data bits, even parity, 1 stop bit.

include/exercise.h, src/exercise.c
    Simple repetition counter based on fused roll angle.

2. Board 2 packet format
------------------------
One byte per setting:
    upper nibble: exercise type
        0 = ARM
        1 = LEG
    lower nibble: target code
        0 = 5 repetitions
        1 = 10 repetitions

Examples:
    0x00 = ARM, 5 reps
    0x01 = ARM, 10 reps
    0x10 = LEG, 5 reps
    0x11 = LEG, 10 reps

Board 1 ignores other values.

3. UART wiring
--------------
Board 2 TXD0 (PE1) -> Board 1 RXD0 (PE0)
Board 2 RXD0 (PE0) <- Board 1 TXD0 (PE1)  [not needed for one-way settings]
Board 2 GND        -- Board 1 GND

For the current Board 2 -> Board 1 settings flow, TXD0, RXD0, and GND
are sufficient; Board 1 only receives the setting byte. Both boards must
use compatible logic voltage levels.

4. Counter operation
--------------------
The first fused roll angle after startup is stored as the reference angle.
A movement of 20 degrees or more sets the "moved" state.
Returning within 8 degrees of the reference increments the repetition
count once and rearms the detector.

The thresholds are intentionally simple demonstration values.
If the count does not trigger reliably, adjust MOVE_THRESHOLD_DEG and
RETURN_THRESHOLD_DEG in src/exercise.c.

5. LCD
------
The existing pages remain. Press the existing PD7 page button to cycle
through six pages; the new final page shows exercise type, count/target,
fused roll angle, and READY/MOVING status.

6. Build
--------
Run:
    make clean
    make

The Makefile automatically includes the new src/*.c files.
This archive intentionally excludes old .o/.elf/.hex build artifacts.
