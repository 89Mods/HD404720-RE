CC_FLAGS        = -O2 -mmcu=atmega2560 -DEMBEDDED -ffunction-sections -DAVR_ASM -O2
LD_FLAGS        = -O2 -mmcu=atmega2560 -Wl,--gc-sections
CC              = avr-gcc
LD              = avr-gcc
EXTRA           = avr-size -Ax main && avr-objcopy -j .text -j .data -O ihex main main.hex

LDFLAGS = $(LD_FLAGS) -Wall -Wextra
CCFLAGS = $(CC_FLAGS) -Wall -Wextra

OBJS	= main.o

all:	out

main.o: main.c
	$(CC) $(CCFLAGS) -o main.o -c main.c

out: $(OBJS)
	$(LD) -o main $(OBJS) $(LDFLAGS)
	$(EXTRA)

flash: out
	avrdude -p atmega2560 -P /dev/ttyUSB0 -b115200 -D -c wiring -U flash:w:main.hex:i

clean:
	rm *.o
