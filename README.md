# UFCFWK-15-2 Operating Systems - Worksheet 2 (Part 1)

* **Student Name:** Aakriti Phuyal
* **Student Number:** 24059297
* **Module:** UFCFWK-15-2 Operating Systems

---

## Part 1 - Bootloader, C Integration & Framebuffer

### Task 1: Bootloader & Kernel Setup
We booted our custom operating system from scratch using GRUB Legacy, a multiboot-compliant assembly loader (`loader.asm`), and a custom linker script (`link.ld`) that loads the kernel at physical memory address `0x00100000` (1 MB). Verification was performed by inspecting the GRUB bootloader execution menu and checking QEMU CPU logs (`logQ.txt`) to confirm the expected `0xCAFEBABE` signature in the `eax` register.

<img width="480" height="504" alt="Screenshot 2026-12-02 001301" src="https://github.com/user-attachments/assets/62d9d347-4281-4095-a5ab-904c53ea6978" />

<img width="960" height="504" alt="Screenshot 2026-12-02 141523" src="https://github.com/user-attachments/assets/c5b0f113-db1d-415f-a9e7-e168e0894d60" />


### Task 2: Calling C from Assembly
Since no standard library, runtime environment, or C stack exists when booting a bare-metal kernel from scratch, we configured a dedicated 4KB kernel stack in assembly (`loader.asm`) and transferred execution control safely into our C kernel entry point (`kmain`). We also implemented initial test functions to verify argument passing and return values, such as `sum_of_three`, `multiply_values`, and `absolute_difference`.
<img width="960" height="504" alt="Screenshot 2026-12-05 012926" src="https://github.com/user-attachments/assets/e0c1da4b-601d-411f-ab25-16938dfa4d9f" />



### Task 3: Framebuffer Driver & I/O
Implemented a 2D text-mode framebuffer driver interacting via memory-mapped I/O at address `0x000B8000`. The driver provides core terminal display features, including clearing the screen buffer (`fb_clear`), writing individual characters and strings (`fb_write_string`), handling carriage returns and newlines (`fb_newline`), automated text scrolling, and hardware cursor positioning (`fb_move_cursor`).

<img width="960" height="504" alt="Screenshot 2026-12-02 123411" src="https://github.com/user-attachments/assets/57ff4e57-f56a-403c-b3ff-ce68f5baeb21" />

<img width="960" height="504" alt="Screenshot 2026-12-03 125637" src="https://github.com/user-attachments/assets/eeff47a7-5d92-4441-88ab-d3e6303e2f39" />


---

## Reflection (Part 1)
Part 1 successfully established the foundational core of our custom operating system. By writing a custom assembly boot loader, linking the kernel binary using a precise linker script, initializing a valid C stack, and developing a memory-mapped framebuffer driver, we bridged low-level hardware bootstrapping with high-level modular C programming.




# UFCFWK-15-2 Operating Systems - Worksheet 2 (Part 2)

* **Student Name:** Aakriti Phuyal
* **Student Number:** 24059297
* **Module:** UFCFWK-15-2 Operating Systems

---

## Part 2 - Inputs & Interrupts

### Task 1 - Keyboard Input and Interrupts
This task introduced hardware interrupt handling and asynchronous keyboard input processing:
* **I/O Ports:** Read raw hardware input data bytes using low-level `inb()` port communication from I/O port `0x60`.
* **Scan Codes:** Implemented `keyboard_read_scan_code()` and keyboard scan-code-to-ASCII translation tables handling both key press and release events.
* **Programmable Interrupt Controller (PIC) & IDT:** Configured the PIC with `pic_remap()` and `pic_acknowledge()`, and registered the Interrupt Descriptor Table (IDT) with `interrupt_handler_33` to handle IRQ1 hardware keyboard interrupts.
<img width="960" height="504" alt="Screenshot 2026-12-03 135140" src="https://github.com/user-attachments/assets/00ff947f-bbcb-43bb-a363-ff4916113c57" />



Task 2 - Keyboard Input Processing

Keyboard interrupt handling was extended to process user key presses. Raw scan codes are read from I/O port 0x60 and converted into ASCII characters using a scan-code lookup table. Special keys such as backspace and enter are handled appropriately, while regular characters are displayed to the screen through the framebuffer driver.

This implementation demonstrates successful communication between the keyboard driver, programmable interrupt controller (PIC), interrupt descriptor table (IDT), and framebuffer output system.


<img width="960" height="504" alt="Screenshot 2026-12-03 135140" src="https://github.com/user-attachments/assets/8f9cad05-d1a7-4f5b-8897-8c411a47c469" />



Task 3 - Interrupt-Driven User Interaction

The operating system was extended to support interactive keyboard input through hardware interrupts. User key presses generate IRQ1 keyboard interrupts which are processed through the IDT and PIC infrastructure.

The keyboard driver converts scan codes into ASCII characters and displays them through the framebuffer driver. Additional functionality was added to support newline handling, cursor movement, and basic backspace editing.

<img width="960" height="504" alt="Screenshot 2026-12-04 004504" src="https://github.com/user-attachments/assets/50152a0e-7491-4d39-82f1-5953616a7072" />



### Task 4 - Project Structure & Build Verification
All header files, drivers, and kernel source modules (`types.h`, `pic.c`, `keyboard.c`, etc.) were organized cleanly and built using the `Makefile` build system, with all progress tracked and verified via Git version control.

<img width="480" height="504" alt="Screenshot 2026-12-05 021423" src="https://github.com/user-attachments/assets/8f8ff66c-5064-4b52-bb35-57fb8873820d" />


---

## Reflection (Part 2)
Part 2 successfully introduced asynchronous hardware event handling through the PIC and IDT, transforming our static bootable kernel into an interactive operating system environment. By integrating hardware interrupt management, keyboard input processing, scan-code translation and framebuffer output, we developed a stronger understanding of low-level device communication and operating system development.

Part 3 - Interactive Operating System Shell
Overview
After implementing the bootloader, framebuffer driver, keyboard input and hardware interrupts, I extended my operating system with an interactive command-line interface.

The operating system displays the prompt:

myos>
Users can enter commands using the keyboard and receive output through the framebuffer display.
<img width="960" height="504" alt="Screenshot 2026-12-17 012243" src="https://github.com/user-attachments/assets/923413ee-f157-49ed-b623-e481b9d354b5" />

Task 1 - Help Command
Command:

help
The help command displays the available operating system commands.

Supported commands:

help
echo
clear
version
shutdown
Screenshot - Help Command
<img width="960" height="504" alt="Screenshot 2026-12-17 012406" src="https://github.com/user-attachments/assets/0f1d6066-7cf2-4ad7-a019-b3a0ec5ea590" />

Task 2 - Echo Command
Command:

echo Hello Aakriti
The echo command displays the text entered by the user.

This demonstrates keyboard input processing and framebuffer output.

Screenshot - Echo Command
<img width="960" height="504" alt="Screenshot 2026-12-17 012529" src="https://github.com/user-attachments/assets/bc5b90bc-cb33-49f3-aacc-6f82af0854ba" />

Task 3 - Clear Command
Command:

clear
The clear command clears the terminal display.

Screenshot - Clear Command
<img width="960" height="504" alt="Screenshot 2026-12-17 024959" src="https://github.com/user-attachments/assets/b149e414-d27e-4f25-85bf-2d4d3a33012c" />

Task 4 - Version Command
Command:

version
The version command displays information about the operating system.

Screenshot - Version Command
<img width="960" height="504" alt="Screenshot 2026-12-17 025011" src="https://github.com/user-attachments/assets/0b9a1caf-1843-4bd9-8e19-0b8c356fac10" />

Task 5 - Shutdown Command
Command:

shutdown
The shutdown command ends the operating system session according to the implemented shutdown behaviour.

Screenshot - Shutdown Command
<img width="960" height="504" alt="Screenshot 2026-12-17 012700" src="https://github.com/user-attachments/assets/d0070dec-9d43-49ea-a613-6efe5dd82a43" />

Building and Running the Operating System
The operating system was tested using QEMU.

The command used to launch the operating system was:

qemu-system-i386 -display curses -boot d -cdrom os.iso -m 32
This launches a 32-bit virtual machine using the bootable operating system ISO with 32 MB of memory.

Testing
The following commands were demonstrated successfully:

help - Display available commands.
echo - Display user-entered text.
clear - Clear the screen.
version - Display operating system information.
shutdown - End the operating system session.
Reflection
Implementing the interactive shell allowed me to combine the bootloader, kernel, framebuffer driver, keyboard input and interrupt handling into a working operating system.

This improved my understanding of how an operating system processes user commands and communicates with hardware.
