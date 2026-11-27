
MCU = atmega128
F_CPU = 16000000UL

TARGET = main

CC = avr-gcc
OBJCOPY = avr-objcopy

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -I. -Og -g3 -Wall
LDFLAGS = -mmcu=$(MCU)

LDLIBS = -lm

SRCS = main.c lcd.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET).hex

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).hex

.PHONY: all clean
