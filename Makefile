# ==========================================
# Makefile cho STM32F103 Fire Guard AI
# Toolchain: arm-none-eabi-gcc
# ==========================================

TARGET = fire_guard

# GCC Path (Bo trong neu da export PATH)
CC = arm-none-eabi-gcc
CP = arm-none-eabi-objcopy
SZ = arm-none-eabi-size

# Dinh nghia cac thu muc
CORE_DIR = Core
APP_DIR = App
EDGEAI_DIR = EdgeAI
MODULES_DIR = Modules

# File nguon (.c)
C_SOURCES = \
$(wildcard $(CORE_DIR)/Src/*.c) \
$(wildcard $(APP_DIR)/*.c) \
$(wildcard $(EDGEAI_DIR)/Inference/*.c) \
$(wildcard $(EDGEAI_DIR)/Preprocessing/*.c) \
$(wildcard $(EDGEAI_DIR)/PostProcessing/*.c) \
$(wildcard $(EDGEAI_DIR)/Diagnostics/*.c) \
$(wildcard $(MODULES_DIR)/**/*.c)

# File Hop ngu (Startup)
ASM_SOURCES = startup_stm32f103xb.s

# Include Paths
C_INCLUDES = \
-I$(CORE_DIR)/Inc \
-I$(APP_DIR) \
-I$(EDGEAI_DIR)/Inference \
-I$(EDGEAI_DIR)/Preprocessing \
-I$(EDGEAI_DIR)/PostProcessing \
-I$(EDGEAI_DIR)/Diagnostics \
-I$(MODULES_DIR)/DHT22 \
-I$(MODULES_DIR)/MQ2 \
-I$(MODULES_DIR)/LCD_I2C

# Compiler Flags (Toi uu AI voi -O2, float support)
CFLAGS = -mcpu=cortex-m3 -mthumb -O2 -Wall -fdata-sections -ffunction-sections
CFLAGS += -DSTM32F103xB -DUSE_HAL_DRIVER $(C_INCLUDES)

# Linker Flags
LDFLAGS = -mcpu=cortex-m3 -mthumb -specs=nano.specs -T STM32F103C8Tx_FLASH.ld -Wl,--gc-sections -lm

# Build rules
all: $(TARGET).bin $(TARGET).hex

$(TARGET).elf: $(C_SOURCES) $(ASM_SOURCES)
	$(CC) $(C_SOURCES) $(ASM_SOURCES) $(CFLAGS) $(LDFLAGS) -o $@
	$(SZ) $@

$(TARGET).bin: $(TARGET).elf
	$(CP) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(CP) -O ihex $< $@

clean:
	rm -rf $(TARGET).elf $(TARGET).bin $(TARGET).hex
