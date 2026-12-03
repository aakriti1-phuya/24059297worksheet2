#include "../drivers/framebuffer.h"

void terminal(void)
{
    while(1)
    {
        fb_write_string("myos> ");

        fb_write_string("help");
        fb_newline();

        fb_write_string("Commands:");
        fb_newline();

        fb_write_string("help");
        fb_newline();

        fb_write_string("version");
        fb_newline();

        while(1);
    }
}
