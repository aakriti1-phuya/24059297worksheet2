#include "drivers/frame_buffer.h"
#include "interrupts.h"
#include "io.h"

void serial_write_char(char c) {
    outb(0x3F8, c);
}

void serial_write_string(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        serial_write_char(str[i]);
        i++;
    }
}

void kmain()
{
    fb_clear();
    char *msg = "Hello from Tiny OS C Kernel!\nType something:\n";
    fb_write_string(msg);
    serial_write_string(msg);
    
    interrupts_install_idt();
    
    // Enable CPU interrupts
    asm volatile("sti");

    while (1) {
        // Keep CPU alive and listening for keyboard interrupts
    }
}
