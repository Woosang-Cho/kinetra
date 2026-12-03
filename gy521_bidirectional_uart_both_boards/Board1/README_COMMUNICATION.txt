GY-521 BOARD 1 - COMMUNICATION INTEGRATION
==========================================

This folder is the communication-enabled Board 1 firmware, based on the
uploaded gy521_modular_step4 source. The original project archive is not
modified; keep it as the standalone backup.

BOARD 2 PACKET FORMAT
---------------------
One byte is sent from Board 2 to Board 1:
  upper nibble: exercise type (0=ARM, 1=LEG)
  lower nibble: target code (0=5 reps, 1=10 reps)

  0x00 = ARM, 5 reps
  0x01 = ARM, 10 reps
  0x10 = LEG, 5 reps
  0x11 = LEG, 10 reps

All other values are ignored. Before a valid packet arrives, Board 1 uses
the standalone default ARM / 5 setting. Receiving a valid new setting resets
the repetition count and makes the next fused-angle sample the new neutral
reference.

USART0
------
ATmega128, 16 MHz, asynchronous normal speed, 9600 bps, 8E1.
The firmware polls RXC0 without blocking the sensor loop. UART receive errors
(parity, framing, or overrun) are discarded by uart_read_byte().

WIRING (BOARD 2 -> BOARD 1)
---------------------------
Board 2 TXD0 (PE1) -> Board 1 RXD0 (PE0)
Board 2 GND         -- Board 1 GND
A return TX wire is not required for this one-way settings transfer.

LEDs
----
PB0 = READY, PB1 = MOVING, PB2 = DONE. Active LOW. Only the LED matching
the current state is turned on. DONE has priority once count reaches target
and remains displayed until reset or a new valid setting is received.

BUTTON
------
PD7 resets the count and captures a new neutral reference on the next sample.
The current exercise type and target are preserved.

BUILD
-----
  make clean
  make

The Makefile includes all src/*.c files, including uart.c and led.c.
The MPU6050 thresholds (20 degrees out, 8 degrees return) are simple demo
settings, not clinically validated rehabilitation criteria.

\nBIDIRECTIONAL UART UPDATE
-------------------------
Board 2 -> Board 1: existing setting packets 0x00..0x01 and 0x10..0x11.
Board 1 -> Board 2:
  0xF0 = new setting accepted or local reset
  0xF1 = target repetition count reached (sent once per completion)
Wiring:
  Board 2 PE1/TXD0 -> Board 1 PE0/RXD0
  Board 1 PE1/TXD0 -> Board 2 PE0/RXD0
  GND <-> GND
UART format remains 9600 bps, 8E1.
