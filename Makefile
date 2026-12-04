# Simple GBA Platformer Makefile
# Requires: devkitARM + libgba (or tonc)

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM")
endif

include $(DEVKITARM)/gba_rules

# Target
TARGET   := platformer
BUILD    := build
SOURCES  := src
INCLUDES := include
DATA     := data

# Compiler flags
ARCH     := -mthumb -mthumb-interwork
CFLAGS   := -g -Wall -O2 -mcpu=arm7tdmi -mtune=arm7tdmi $(ARCH)
CXXFLAGS := $(CFLAGS)
ASFLAGS  := $(ARCH)
LDFLAGS  := $(ARCH) -Wl,-Map,$(TARGET).map

# Libraries
LIBS     := -lgba
LIBDIRS  := $(LIBGBA)

# Source files
CFILES   := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
SFILES   := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))

export OFILES := $(CFILES:.c=.o) $(SFILES:.s=.o)
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(dir)) \
                  $(foreach dir,$(LIBDIRS),-I$(dir)/include) \
                  -I$(BUILD)

.PHONY: all clean

all: $(TARGET).gba

$(TARGET).gba: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	@echo "Built $@ successfully!"

$(TARGET).elf: $(OFILES)
	$(CC) $(LDFLAGS) -o $@ $(OFILES) $(LIBPATHS) $(LIBS)

%.o: src/%.c
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -f $(OFILES) $(TARGET).elf $(TARGET).gba $(TARGET).map

# Simple fallback if no libgba (raw mode)
raw:
	arm-none-eabi-gcc -mthumb -mthumb-interwork -mcpu=arm7tdmi -O2 \
		-nostdlib -T gba_cart.ld -o $(TARGET).elf src/main.c
	arm-none-eabi-objcopy -O binary $(TARGET).elf $(TARGET).gba
	@echo "Raw build done (no libgba)"
