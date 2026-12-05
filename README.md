# UFCFWK-15-2 Operating Systems - Worksheet 2 Part 1
Student Name: Aakriti Phuyal  
Student Number: 24059297  

## Task 1: Bootloader & Kernel Setup
We booted our custom operating system from scratch using GRUB Legacy, a multiboot-compliant assembly loader, and a custom linker script (`link.ld`) that loads the kernel at memory address `0x00100000` (1 MB). Verification was performed by checking QEMU CPU logs (`logQ.txt`) for the `0xCAFEBABE` signature in the `eax` register.

## Task 2: Calling C from Assembly
Since no standard library or C stack exists when booting from scratch, we configured a 4KB kernel stack in `loader.asm` and transferred execution control into our C kernel entry point (`kmain`). We also implemented test functions including `sum_of_three`, `multiply_two`, and `absolute_value`.

## Task 3: Framebuffer Driver & I/O
Implemented a 2D framebuffer driver interacting via memory-mapped I/O at address `0x000B8000`. The driver supports clearing the screen, writing characters/strings, handling newlines, and moving the cursor.

![Framebuffer Output](screenshots/framebuffer-output.png)
![
    


## Task 4: Submission & Documentation
All source code, drivers, configuration files, and build scripts (`Makefile`) have been organized and committed to the GitHub repository.
<img width="960" height="504" alt="Screenshot 2026-12-03 125637" src="https://github.com/user-attachments/assets/376ce509-56af-493c-9b6b-e666c6900e11" />

<img width="480" height="504" alt="Screenshot 2026-12-03 235232" src="https://github.com/user-attachments/assets/b809461e-870b-4a0e-9c92-d86b010debf8" />



Worksheet 2 Part 2 - Inputs & Interrupts
Student Details
Name: Aakriti Phuyal

Student Number: 24059297

Task 1 - Keyboard Input and Interrupts
This task introduced interrupt handling and keyboard input in a simple operating system.

The following components were implemented:

I/O port input using inb()
Keyboard driver (keyboard.c)
Keyboard scan code reading from port 0x60
Scan code to ASCII conversion
Programmable Interrupt Controller (PIC)
Interrupt Descriptor Table (IDT)
Keyboard interrupt handler
Interrupt installation routines
Files used:

drivers/keyboard.c
drivers/keyboard.h
drivers/pic.c
drivers/pic.h
drivers/interrupts.c
drivers/interrupts.h
drivers/interrupt_asm.s
drivers/interrupt_handlers.s
The keyboard driver converts hardware scan codes to ASCII characters and the interrupt system provides the mechanism for handling keyboard events.

Screenshot
<img width="960" height="504" alt="Screenshot 2026-12-03 135140" src="https://github.com/user-attachments/assets/edfac2e9-fd0c-4e87-9189-60804f5f5732" />


Task 2 - Input Buffer API
To support terminal input, an input buffer was implemented.

The following functionality was added:

Keyboard input buffer
Head and tail buffer pointers
getc() for reading individual characters
readline() for reading complete user input lines
The buffer stores keyboard input before it is processed by higher level terminal functions.

Files used:

source/terminal.c
source/terminal.h
drivers/interrupts.c



Task 3 - Terminal Implementation
A simple terminal interface was implemented.

Features:

Terminal prompt
Command processing
User interaction
Command display
Commands implemented:

help
version
clear
echo
Example:

myos> help

<img width="960" height="504" alt="Screenshot 2026-12-03 141003" src="https://github.com/user-attachments/assets/60988b25-77d4-4266-971f-6105917f5cad" />


Reflection

This worksheet introduced low-level hardware interaction through interrupts and keyboard input handling. The implementation required the use of assembly language, the PIC, the IDT, keyboard scan code processing, buffering of user input, and the development of a simple command-line terminal. These concepts provide a foundation for later operating system development including device drivers, process management and system calls.


Then save and push:


git add README.md
git commit -m "Add Worksheet 2 Part 2 README"
git push
