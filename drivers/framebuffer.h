#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

void fb_write_cell(
    unsigned int i,
    char c,
    unsigned char fg,
    unsigned char bg);

void fb_clear(void);

void fb_write_char(char c);

void fb_write_string(char *str);

void fb_newline(void);

void fb_backspace(void);

void fb_move(
    unsigned short x,
    unsigned short y);

#endif
