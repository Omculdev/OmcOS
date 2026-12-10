CC      = clang
OBJCOPY = llvm-objcopy
DFU     = dfu-util
LD_SCRIPT = Utils/linker.ld

TARGET = firmware

SRC_DIR = Code/SourceCode
INC_DIR = Code/Headers
BUILD_DIR = Build

SRCS = $(wildcard $(SRC_DIR)/*.c)

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

DEPS = $(OBJS:.o=.d)

CFLAGS  = --target=arm-none-eabi -mcpu=cortex-m4 -mthumb -O0 -g -ffreestanding -I$(INC_DIR) -MMD -MP

LDFLAGS = --target=arm-none-eabi -mcpu=cortex-m4 -mthumb -nostdlib -fuse-ld=lld -T $(LD_SCRIPT)

all: $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@


-include $(DEPS)

flash: all
	$(DFU) -a 0 -s 0x08000000:leave -D $(BUILD_DIR)/$(TARGET).bin

clean:
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)

.PHONY: all flash clean