#include "terminal.h"
#include "../drivers/framebuffer.h"

#define INPUTBUFFERSIZE 256

extern unsigned char inputbuffer[INPUTBUFFERSIZE];
extern unsigned int head;
extern unsigned int tail;

char getc(void)
{
    if(head == tail)
    {
        return 0;
    }

    char c = inputbuffer[tail];

    tail = (tail + 1) % INPUTBUFFERSIZE;

    return c;
}

void readline(char *buffer, int maxlen)
{
    int i = 0;

    while(i < maxlen - 1)
    {
        char c = getc();

        if(c == 0)
        {
            continue;
        }

        if(c == '\n')
        {
            break;
        }

        buffer[i] = c;
        i++;
    }

    buffer[i] = '\0';
}

void terminal(void)
{
    char line[128];

    while(1)
    {
        fb_write_string("myos> ");

        readline(line, 128);

        fb_write_string("\n");
        fb_write_string(line);
        fb_write_string("\n");
    }
}