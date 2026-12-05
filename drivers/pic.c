#include "pic.h"
#include "../io.h"

#define PIC_1 0x20
#define PIC_2 0xA0
#define PIC_1_COMMAND PIC_1
#define PIC_2_COMMAND PIC_2
#define PIC_ACKNOWLEDGE 0x20

#define ICW1_ICW4 0x01
#define ICW1_INIT 0x10

void pic_remap(int offset1, int offset2)
{
    unsigned char a1, a2;

    a1 = inb(PIC_1_DATA);
    a2 = inb(PIC_2_DATA);

    outb(PIC_1_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC_2_COMMAND, ICW1_INIT | ICW1_ICW4);

    outb(PIC_1_DATA, offset1);
    outb(PIC_2_DATA, offset2);

    outb(PIC_1_DATA, 4);
    outb(PIC_2_DATA, 2);

    outb(PIC_1_DATA, 1);
    outb(PIC_2_DATA, 1);

    outb(PIC_1_DATA, a1);
    outb(PIC_2_DATA, a2);
}

void pic_acknowledge(unsigned int interrupt)
{
    if (interrupt >= PIC_1_OFFSET && interrupt < PIC_1_OFFSET + 8) {
        outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
    }
    if (interrupt >= PIC_2_OFFSET && interrupt < PIC_2_OFFSET + 8) {
        outb(PIC_2_COMMAND, PIC_ACKNOWLEDGE);
        outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
    }
}
