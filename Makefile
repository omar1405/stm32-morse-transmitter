# Firmware build for the STM32F407G-DISC1 board with the GNU Arm toolchain,
# as an alternative to STM32CubeIDE (which uses the .project/.cproject files).
#
#   make            build/morse.elf, build/morse.bin, build/morse.hex
#   make test       host unit tests of the Morse encoder (any C compiler)
#   make flash      program the board with st-flash (stlink tools)

TARGET  := morse
BUILD   := build
PREFIX  ?= arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size

MCU  := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFS := -DUSE_HAL_DRIVER -DSTM32F407xx
INCS := -ICore/Inc \
        -IDrivers/STM32F4xx_HAL_Driver/Inc -IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy \
        -IDrivers/CMSIS/Device/ST/STM32F4xx/Include -IDrivers/CMSIS/Include \
        -IUSB_HOST/App -IUSB_HOST/Target \
        -IMiddlewares/ST/STM32_USB_Host_Library/Core/Inc \
        -IMiddlewares/ST/STM32_USB_Host_Library/Class/CDC/Inc

C_SRCS := $(wildcard Core/Src/*.c) \
          $(wildcard Drivers/STM32F4xx_HAL_Driver/Src/*.c) \
          $(wildcard USB_HOST/App/*.c) $(wildcard USB_HOST/Target/*.c) \
          $(wildcard Middlewares/ST/STM32_USB_Host_Library/Core/Src/*.c) \
          $(wildcard Middlewares/ST/STM32_USB_Host_Library/Class/CDC/Src/*.c)
S_SRCS := Core/Startup/startup_stm32f407vgtx.s
OBJS   := $(addprefix $(BUILD)/,$(C_SRCS:.c=.o) $(S_SRCS:.s=.o))

CFLAGS  := $(MCU) $(DEFS) $(INCS) -std=gnu11 -Os -g3 -Wall -ffunction-sections -fdata-sections $(CFLAGS_EXTRA)
LDFLAGS := $(MCU) -TSTM32F407VGTX_FLASH.ld --specs=nano.specs -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--print-memory-usage

.PHONY: all test flash clean
all: $(BUILD)/$(TARGET).bin $(BUILD)/$(TARGET).hex

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(MCU) -x assembler-with-cpp -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

test:
	$(MAKE) -C tests test

flash: $(BUILD)/$(TARGET).bin
	st-flash --reset write $< 0x08000000

clean:
	rm -rf $(BUILD)
	$(MAKE) -C tests clean
