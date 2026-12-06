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



### Task 2 - Input Buffer API
To support reliable terminal input and handle fast user typing efficiently without dropping characters, a circular input buffer was implemented:
* Maintained circular buffer pointers (`head` and `tail`) inside `drivers/keyboard.c` to safely queue incoming scan codes.
* Implemented `getc()` to retrieve single characters from the circular queue.
* Implemented `readline()` to read complete user input strings, featuring support for backspace (`\b`) editing and newline (`\n`) submission.

<img width="480" height="504" alt="Screenshot 2026-12-03 235232" src="https://github.com/user-attachments/assets/ed74ddd9-9c5d-45b5-a429-e5b90e700d9b" />


### Task 3 - Terminal Implementation (Unix-Style Shell)
A basic command-line interface was implemented in `kmain.c` to parse user input strings and execute shell commands interactively:
* **Prompt:** Displays an interactive `myos>` command line prompt.
* **Commands Implemented:**
  * `help`: Displays the comprehensive list of available shell commands.
  * `version`: Displays current operating system version details.
  * `clear`: Clears the framebuffer screen buffer.
  * `echo [text]`: Echoes text back to the console window.
  * `shutdown`: Safely halts CPU execution.

<img width="960" height="504" alt="Screenshot 2026-12-03 141748" src="https://github.com/user-attachments/assets/b7658e86-bb1a-44bd-a9f9-60064bf71caf" />


### Task 4 - Project Structure & Build Verification
All header files, drivers, and kernel source modules (`types.h`, `pic.c`, `keyboard.c`, etc.) were organized cleanly and built using the `Makefile` build system, with all progress tracked and verified via Git version control.

<img width="480" height="504" alt="Screenshot 2026-12-05 021423" src="https://github.com/user-attachments/assets/8f8ff66c-5064-4b52-bb35-57fb8873820d" />


---

## Reflection (Part 2)
Part 2 successfully introduced asynchronous hardware event handling through the PIC and IDT, transforming our static bootable kernel into an interactive operating system environment. By pairing hardware interrupt management with circular input buffering and a fully functional command-line shell, we established robust foundations for modern device driver design and user process interaction.
