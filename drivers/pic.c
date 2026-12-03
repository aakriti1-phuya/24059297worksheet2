#include "pic.h"
#include "../source/io.h"

void pic_remap(s32int offset1, s32int offset2)
{
    outb(PIC1_COMMAND, 0x11);
    outb(PIC2_COMMAND, 0x11);

    outb(PIC1_DATA, offset1);
    outb(PIC2_DATA, offset2);

    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);

    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);

    outb(PIC1_DATA, 0x00);
    outb(PIC2_DATA, 0x00);
}

void pic_acknowledge(u32int interrupt)
{
    if(interrupt >= 40)
    {
        outb(PIC2_COMMAND, 0x20);
    }

    outb(PIC1_COMMAND, 0x20);
}