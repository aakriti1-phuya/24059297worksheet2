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
    
](<Screenshot 2026-12-05 013313.png>)

## Task 4: Submission & Documentation
All source code, drivers, configuration files, and build scripts (`Makefile`) have been organized and committed to the GitHub repository.