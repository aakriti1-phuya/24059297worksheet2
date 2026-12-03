UFCFWK-15-2 Advanced Systems Programming
Worksheet 2 Part 1 - Starting a Tiny OS
Student
Name: Aakriti Phuyal

Student Number: 24059297

Task 1 - Bootloader and Kernel Setup
For this task I created the basic operating system structure using:

GRUB bootloader
loader.asm
link.ld
Makefile
ISO image generation
The kernel is loaded using GRUB and linked to start at memory address 0x00100000.

Files used:

source/loader.asm
source/link.ld
Makefile
Testing:

The operating system successfully booted inside QEMU.

(Screenshot: GRUB boot screen)

Task 2 - Calling C from Assembly
The bootloader transfers control from assembly code to a C kernel.

The kernel entry point is:

void kmain()