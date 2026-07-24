NAME := kfs.iso
KERNEL := kernel.bin

# Libraries
LIBC := library/libc/libc.a

# Compilers
CC := gcc
ASM := nasm

# Flags
CFLAGS := -m32 -fno-builtin -fno-stack-protector -nostdlib -nodefaultlibs
ASMFLAGS := -f elf32
LD_FLAGS := $(LIBC)

# Source
C_SRCS := source/kernel.c \
	source/timer.c \
	source/scheduler.c \
	source/register.c \
	source/stack.c \
	source/exception.c \
	source/console/console.c \
	source/console/input.c \
	source/console/keyboard.c \
	source/console/display.c \
	source/console/command/help.c \
	source/console/command/clear.c \
	source/console/command/shutdown.c \
	source/console/command/time.c \
	source/console/command/stack.c \
	source/console/command/ascii.c \
	source/console/command/listen_key.c \
	source/console/command/layout_qwerty.c \
	source/console/command/layout_azerty.c \
	source/console/command/scheduler.c \
	source/utils/queue.c \
	source/display/vga/screen.c \
	source/display/vga/cursor.c \
	source/gdt/gdt.c \
	source/idt/idt.c \
	source/idt/handler.c \
	source/idt/irq.c \
	source/device/keyboard/layout/layout.c \
	source/device/keyboard/layout/qwerty.c \
	source/device/keyboard/layout/azerty.c \
	source/syscall/handler.c \
	source/syscall/hello_world.c\
	source/memory/phys.c\

ASM_SRCS := source/boot.asm \
	source/cpu.asm \
	source/gdt/gdt.asm \
	source/idt/idt.asm \
	source/idt/handler.asm \
	source/console/command/divide_zero.asm \
	source/console/command/syscall.asm

# Include
INCLUDES := include/ \
	library/libc/include
INCLUDES := $(addprefix -I, $(INCLUDES))

# Config
LINKER := config/linker.ld
GRUB_CFG := config/grub.cfg

BUILD_DIR := .build

# Objects
OBJ_DIR := $(BUILD_DIR)/obj
C_OBJS := $(C_SRCS:%.c=$(OBJ_DIR)/%_c.o)
ASM_OBJS := $(ASM_SRCS:%.asm=$(OBJ_DIR)/%_asm.o)

all: $(NAME)

$(NAME): $(C_OBJS) $(ASM_OBJS) $(LIBC)
	@ld -m elf_i386 -T $(LINKER) -o $(BUILD_DIR)/$(KERNEL) $(C_OBJS) $(ASM_OBJS) $(LD_FLAGS)
	@mkdir -p $(BUILD_DIR)/iso/boot/grub
	@cp $(BUILD_DIR)/$(KERNEL) $(BUILD_DIR)/iso/boot/
	@cp $(GRUB_CFG) $(BUILD_DIR)/iso/boot/grub/
	@grub-mkrescue -o $(NAME) $(BUILD_DIR)/iso/

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(OBJ_DIR)/%_c.o: %.c
	@mkdir -p $(dir $@)
	@echo Compiling $@
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/%_asm.o: %.asm
	@mkdir -p $(dir $@)
	@echo Compiling $@
	@$(ASM) $(ASMFLAGS) $< -o $@

$(LIBC):
	$(MAKE) -C library/libc

re: fclean all

fclean: clean
	@echo Removed $(NAME)
	@rm -rf $(NAME)
	@$(MAKE) -C library/libc fclean

clean:
	@echo Removed $(BUILD_DIR)
	@rm -rf $(BUILD_DIR)
	@$(MAKE) -C library/libc clean

run: $(NAME)
	@qemu-system-i386 -serial stdio --kernel $(BUILD_DIR)/$(KERNEL)

.PHONY: all clean fclean re run
