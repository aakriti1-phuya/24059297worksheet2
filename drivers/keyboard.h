#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#define KEYBOARD_MAX_ASCII 83
#include "types.h"

u8int keyboard_read_scan_code(void);
u8int keyboard_scan_code_to_ascii(u8int);
void keyboard_buffer_push(char c);
char getc(void);
void readline(char *buf, int max_len);

#endif
