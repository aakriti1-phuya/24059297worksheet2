#include "../drivers/framebuffer.h"

void kmain()
{
    fb_clear();

    fb_write_string("Advanced Systems Programming");

    fb_move(0,2);

    fb_write_string("Worksheet 2");

    while(1)
    {
    }
}
