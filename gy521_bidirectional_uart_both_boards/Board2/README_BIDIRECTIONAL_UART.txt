Board 2 - Bidirectional UART update
===================================

Existing behavior retained:
- Board 2 sends exercise setting packets to Board 1:
  0x00 = ARM / 5 reps
  0x01 = ARM / 10 reps
  0x10 = LEG / 5 reps
  0x11 = LEG / 10 reps

Added behavior:
- Board 2 polls USART0 RX.
- 0xF0 from Board 1: clear completion display and return to selection screen.
- 0xF1 from Board 1: show "EXERCISE DONE" / "TARGET REACHED".

USART0 settings:
- 9600 bps, asynchronous, 8E1
- RXEN0 and TXEN0 are both enabled.

Wiring between ATmega128 boards:
- Board 2 PE1 (TXD0) -> Board 1 PE0 (RXD0)
- Board 1 PE1 (TXD0) -> Board 2 PE0 (RXD0)
- Board 1 GND <-> Board 2 GND

Important:
- Do not connect TX-to-TX or RX-to-RX.
- Both boards must share GND.
- Board 1 sends 0xF1 only once when the repetition target is first reached.
- A new setting or PD7 reset on Board 1 sends 0xF0.
