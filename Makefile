CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE    = arm-none-eabi-size

# Target MCU flags (RP2040 = ARM Cortex-M0+)
CFLAGS  = -mcpu=cortex-m0plus -mthumb -O0 -g3 -Wall -Wextra \
          -ffreestanding -nostdlib -Idrivers

LDFLAGS = -T linker/memmap.ld -nostdlib -Wl,--gc-sections

SRCS    = src/startup.c src/main.c drivers/gpio.c
TARGET  = build/firmware.elf

all: $(TARGET)

$(TARGET): $(SRCS) linker/memmap.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $(TARGET)
	$(SIZE) $(TARGET)

clean:
	del /Q build\* 2>nul || true

.PHONY: all clean