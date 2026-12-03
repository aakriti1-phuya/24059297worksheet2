#include "framebuffer.h"

char *fb = (char *)0x000B8000;
unsigned int cursor = 0;

void fb_write_cell(unsigned int i, char c,
                   unsigned char fg,
                   unsigned char bg)
{
    fb[i * 2] = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_clear(void)
{
    unsigned int i;

    for(i = 0; i < 80 * 25; i++)
    {
        fb_write_cell(i, ' ', 15, 0);
    }

    cursor = 0;
}

void fb_write_char(char c)
{
    fb_write_cell(cursor, c, 15, 0);
    cursor++;
}

void fb_write_string(char *str)
{
    while(*str)
    {
        fb_write_char(*str);
        str++;
    }
}

void fb_newline(void)
{
    cursor = ((cursor / 80) + 1) * 80;
}

void fb_backspace(void)
{
    if(cursor > 0)
    {
        cursor--;
        fb_write_cell(cursor, ' ', 15, 0);
    }
}

void fb_move(unsigned short x, unsigned short y)
{
    cursor = y * 80 + x;
}
