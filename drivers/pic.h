#ifndef PIC_H
#define PIC_H

#define PIC_1_OFFSET 0x20
#define PIC_2_OFFSET 0x28
#define PIC_1_DATA (0x20 + 1)
#define PIC_2_DATA (0xA0 + 1)

void pic_remap(int offset1, int offset2);
void pic_acknowledge(unsigned int interrupt);

#endif
