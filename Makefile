CC      = clang
OBJCOPY = llvm-objcopy
DFU     = dfu-util
LD_SCRIPT = Utils/linker.ld

TARGET = firmware

SRC_DIR = Code/SourceCode
INC_DIR = Code/Headers
BUILD_DIR = Build

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
SRCS = $(call rwildcard,Code/SourceCode,*.c)
INC_DIRS = $(INC_DIR) $(sort $(dir $(call rwildcard,$(INC_DIR),*.h)))


OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(notdir $(SRCS)))

DEPS = $(OBJS:.o=.d)
vpath %.c $(sort $(dir $(SRCS)))

CFLAGS  = --target=arm-none-eabi -mcpu=cortex-m4 -mthumb -O0 -g -ffreestanding $(addprefix -I,$(INC_DIRS)) -MMD -MP

LDFLAGS = --target=arm-none-eabi -mcpu=cortex-m4 -mthumb -nostdlib -fuse-ld=lld -T $(LD_SCRIPT)

all: $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: %.c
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