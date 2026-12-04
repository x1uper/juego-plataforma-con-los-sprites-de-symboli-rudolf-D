# Simple GBA Platformer Makefile
# Requires: arm-none-eabi-gcc

TARGET   := platformer
BUILD    := build
SOURCES  := src
INCLUDES := include

# Tools
CC       := arm-none-eabi-gcc
OBJCOPY  := arm-none-eabi-objcopy
SIZE     := arm-none-eabi-size

# Flags
ARCH     := -mthumb -mthumb-interwork
CFLAGS   := $(ARCH) -O2 -Wall -fno-strict-aliasing -I$(INCLUDES)
LDFLAGS  := $(ARCH) -Wl,-Map,$(BUILD)/$(TARGET).map -specs=gba.specs
# Note: gba.specs may not exist in minimal toolchain; we use custom link

# Source files
CFILES   := $(wildcard $(SOURCES)/*.c)
OFILES   := $(patsubst $(SOURCES)/%.c,$(BUILD)/%.o,$(CFILES))

.PHONY: all clean

all: $(BUILD)/$(TARGET).gba

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: $(SOURCES)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OFILES)
	$(CC) $(OFILES) $(LDFLAGS) -o $@ || true
	# Fallback simple link if specs missing
	$(CC) $(ARCH) -nostdlib -T gba_cart.ld $(OFILES) -o $@ 2>/dev/null || $(CC) $(ARCH) -nostdlib $(OFILES) -o $@

$(BUILD)/$(TARGET).gba: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	@echo "Built $@"
	$(SIZE) $<

clean:
	rm -rf $(BUILD)

# Simple cart linker script will be provided
