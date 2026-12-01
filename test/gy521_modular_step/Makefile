MCU = atmega128
F_CPU = 16000000UL

TARGET = main

CC = avr-gcc
OBJCOPY = avr-objcopy

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -I. -Iinclude -Og -g3 -Wall
LDFLAGS = -mmcu=$(MCU)
LDLIBS = -lm

# main.c stays in the project root; module sources are in src/
SRCS = main.c $(wildcard src/*.c)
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
