OBJECTS = \
source/loader.o \
source/kmain.o \
source/io.o \
source/terminal.o \
drivers/framebuffer.o \
drivers/hardware_interrupt_enabler.o \
drivers/interrupt_asm.o \
drivers/interrupt_handlers.o \
drivers/interrupts.o \
drivers/keyboard.o \
drivers/pic.o

CC = gcc

CFLAGS = -I. -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
-nostartfiles -nodefaultlibs -Wall -Wextra -c

LDFLAGS = -T ./source/link.ld -melf_i386

AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@
clean:
	rm -f source/*.o drivers/*.o kernel.elf
