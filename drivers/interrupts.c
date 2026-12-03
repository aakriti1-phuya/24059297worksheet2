#include "interrupts.h"
#include "keyboard.h"
#include "pic.h"
#include "framebuffer.h"
#include "../source/io.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define INPUT_BUFFER_SIZE 256

unsigned char inputbuffer[INPUT_BUFFER_SIZE];

unsigned int head = 0;
unsigned int tail = 0;

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

void interrupts_init_descriptor(int index, unsigned int address)
{
    idt_descriptors[index].offset_low = address & 0xFFFF;
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;

    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0;
    idt_descriptors[index].type_and_attr = 0x8E;
}

void interrupts_install_idt(void)
{
    interrupts_init_descriptor(
        INTERRUPTS_KEYBOARD,
        (unsigned int)interrupt_handler33
    );

    idt.address = (unsigned int)&idt_descriptors;

    idt.size =
        sizeof(struct IDTDescriptor)
        * INTERRUPTS_DESCRIPTOR_COUNT;

    load_idt((unsigned int)&idt);

    pic_remap(PIC1_OFFSET, PIC2_OFFSET);

    outb(0x21, inb(0x21) & ~(1 << 1));
}

void interrupt_handler(
    struct cpu_state cpu,
    u32int interrupt,
    struct stack_state stack
)
{
    unsigned char scan;
    unsigned char ascii;

    (void)cpu;
    (void)stack;

    if(interrupt == INTERRUPTS_KEYBOARD)
    {
        scan = keyboard_read_scan_code();

        ascii =
            keyboard_scan_code_to_ascii(scan);

        if(ascii != 0)
        {
            fb_write_char(ascii);
        }

        pic_acknowledge(interrupt);
    }
}