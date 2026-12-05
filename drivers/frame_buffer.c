#include "frame_buffer.h"
#include "../io.h"

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

char *fb = (char *) 0x000B8000;
unsigned int cursor_position = 0;

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg)
{
    fb[i * 2] = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
    cursor_position = pos;
}

void fb_write_char(char c)
{
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    fb_write_cell(cursor_position, c, 15, 0);
    cursor_position++;
    if (cursor_position >= 80 * 25) {
        cursor_position = 80 * 24;
    }
    fb_move_cursor(cursor_position);
}

void fb_write(char *buf, unsigned int len)
{
    unsigned int i;
    for (i = 0; i < len; i++) {
        fb_write_char(buf[i]);
    }
}

void fb_write_string(char *str)
{
    unsigned int i = 0;
    while (str[i] != '\0') {
        fb_write_char(str[i]);
        i++;
    }
}

void fb_newline(void)
{
    unsigned int row = cursor_position / 80;
    row++;
    if (row >= 25) {
        row = 24;
    }
    cursor_position = row * 80;
    fb_move_cursor(cursor_position);
}

void fb_backspace(void)
{
    if (cursor_position > 0) {
        cursor_position--;
        fb_write_cell(cursor_position, ' ', 15, 0);
        fb_move_cursor(cursor_position);
    }
}

void fb_clear(void)
{
    unsigned int i;
    for (i = 0; i < 80 * 25; i++) {
        fb_write_cell(i, ' ', 15, 0);
    }
    cursor_position = 0;
    fb_move_cursor(cursor_position);
}
