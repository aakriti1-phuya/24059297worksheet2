#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_write_char(char c);
void fb_write(char *buf, unsigned int len);
void fb_write_string(char *str);
void fb_move_cursor(unsigned short pos);
void fb_backspace(void);
void fb_newline(void);
void fb_clear(void);

#endif
