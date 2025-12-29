######################################
# Makefile for STM32F103 Blue Pill
# Uses ARM GCC toolchain
######################################

######################################
# Target
######################################
TARGET = firmware

######################################
# Build paths
######################################
BUILD_DIR = build

######################################
# Source files
######################################
# C sources - Full board library with blink example
C_SOURCES =  \
bluepill_board.c \
example_blink.c

# Simple test (uncomment to test):
# C_SOURCES =  \
# test_basic.c

# ASM sources
ASM_SOURCES =  \
startup_stm32f103c6tx.s

######################################
# Binaries
######################################
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size

HEX = $(CP) -O ihex
BIN = $(CP) -O binary -S

######################################
# CMSIS and device includes
######################################
# You need to download STM32 CMSIS from ST or use STM32CubeMX
# Place CMSIS files in a "CMSIS" folder or adjust paths below

C_INCLUDES =  \
-I. \
-ICMSIS/Include \
-ICMSIS/Device/ST/STM32F1xx/Include

######################################
# Compiler flags
######################################
# CPU
CPU = -mcpu=cortex-m3

# FPU (none for Cortex-M3)
FPU =

# Float ABI
FLOAT-ABI =

# MCU
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

# AS defines
AS_DEFS =

# C defines - Using C6 variant (32KB flash, 10KB RAM)
C_DEFS =  \
-DSTM32F103x6 \
-DBOARDPINS_USE_CMSIS

# Compile flags
ASFLAGS = $(MCU) $(AS_DEFS) $(AS_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

CFLAGS += $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

# Generate dependency info
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

######################################
# Link flags
######################################
# Libraries
LIBS = -lc -lm -lnosys
LIBDIR =
LDFLAGS = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBDIR) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

# Linker script
LDSCRIPT = STM32F103C6Tx_FLASH.ld

# Optimization level
# -Og   : Optimize for debugging
# -O0   : No optimization
# -O1   : Basic optimization
# -O2   : More optimization
# -Os   : Optimize for size
# -O3   : Aggressive optimization
OPT = -Os

######################################
# Build the application
######################################
# List of objects
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))

# List of ASM program objects
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	$(AS) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(HEX) $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(BIN) $< $@

$(BUILD_DIR):
	mkdir $@

######################################
# Targets
######################################
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

clean:
	-rm -fR $(BUILD_DIR)

# Flash using ST-Link (requires st-flash tool)
flash: all
	st-flash write $(BUILD_DIR)/$(TARGET).bin 0x8000000

# Flash using OpenOCD
flash-openocd: all
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"

# Show size breakdown
size: all
	@echo "Size of sections:"
	$(SZ) $(BUILD_DIR)/$(TARGET).elf

# Disassemble
disasm: all
	$(PREFIX)objdump -D $(BUILD_DIR)/$(TARGET).elf > $(BUILD_DIR)/$(TARGET).dis

# Show detailed size
size-full: all
	@echo "Detailed size information:"
	$(PREFIX)nm --print-size --size-sort --radix=d $(BUILD_DIR)/$(TARGET).elf

.PHONY: all clean flash flash-openocd size disasm size-full

# Dependencies
-include $(wildcard $(BUILD_DIR)/*.d)
