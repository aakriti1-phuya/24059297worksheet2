#include "../drivers/framebuffer.h"

void terminal(void);

void kmain()
{
    fb_clear();

    terminal();

    while(1)
    {
    }
}
