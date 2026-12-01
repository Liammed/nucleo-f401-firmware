CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# דגלי קומפילציה
CFLAGS = -mcpu=cortex-m4 -mthumb -Iinc -Wall -Wextra -O0 -g3 -fdata-sections -ffunction-sections

# דגלי לינקר
LDFLAGS = -mcpu=cortex-m4 -mthumb -Tlinker/STM32F401RETx_FLASH.ld -Wl,--gc-sections --specs=nano.specs -nostartfiles

# רשימת קבצי המקור והאובייקט
SRCS = src/startup.c src/main.c src/drivers/uart.c src/drivers/systick.c
OBJS = $(SRCS:.c=.o)

all: firmware.bin

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

firmware.elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	$(OBJCOPY) -O binary $< $@

flash: firmware.elf
	openocd -f board/st_nucleo_f4.cfg -c "program firmware.elf verify reset exit"

clean:
	rm -f src/*.o src/drivers/*.o firmware.elf firmware.bin

.PHONY: all flash clean