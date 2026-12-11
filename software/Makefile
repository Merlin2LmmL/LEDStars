CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CFLAGS = -mcpu=cortex-m0plus -mthumb -Os -Wall -ffreestanding -nostdlib
LDFLAGS = -T link.ld -Wl,--gc-sections

all: ledstars.bin

ledstars.elf: main.c link.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c -o $@

ledstars.bin: ledstars.elf
	$(OBJCOPY) -O binary $< $@
	arm-none-eabi-size ledstars.elf

clean:
	rm -f ledstars.elf ledstars.bin

.PHONY: all clean
