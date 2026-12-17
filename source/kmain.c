#include "drivers/frame_buffer.h"
#include "drivers/keyboard.h"
#include "interrupts.h"

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

void cmd_help(char *args) {
    (void)args;
    fb_write_string("Available commands:\n");
    fb_write_string("  help     - Display this help menu\n");
    fb_write_string("  echo     - Print text back (e.g. echo hello)\n");
    fb_write_string("  clear    - Clear the screen\n");
    fb_write_string("  version  - Display OS version\n");
    fb_write_string("  shutdown - Halt the system\n");
}

void cmd_echo(char *args) {
    if (args && *args) {
        fb_write_string(args);
        fb_write_string("\n");
    } else {
        fb_write_string("\n");
    }
}

void cmd_clear(char *args) {
    (void)args;
    fb_clear();
}

void cmd_version(char *args) {
    (void)args;
    fb_write_string("Tiny OS v2.0 - Operating Systems Worksheet 2\n");
}

void cmd_shutdown(char *args) {
    (void)args;
    fb_write_string("System halted. You may close the window.\n");
    while(1) {
        asm volatile("hlt");
    }
}

void kmain()
{
    fb_clear();
    fb_write_string("=== Tiny OS Shell (Worksheet 2 Part 3) ===\n");
    fb_write_string("Type 'help' for a list of commands.\n\n");

    interrupts_install_idt();
    asm volatile("sti");

    char input_buf[128];

    while (1) {
        fb_write_string("myos> ");
        readline(input_buf, 128);

        char *cmd = input_buf;
        char *args = 0;

        for (int i = 0; input_buf[i] != '\0'; i++) {
            if (input_buf[i] == ' ') {
                input_buf[i] = '\0';
                args = &input_buf[i + 1];
                break;
            }
        }

        if (strcmp(cmd, "help") == 0) {
            cmd_help(args);
        } else if (strcmp(cmd, "echo") == 0) {
            cmd_echo(args);
        } else if (strcmp(cmd, "clear") == 0) {
            cmd_clear(args);
        } else if (strcmp(cmd, "version") == 0) {
            cmd_version(args);
        } else if (strcmp(cmd, "shutdown") == 0) {
            cmd_shutdown(args);
        } else if (cmd[0] != '\0') {
            fb_write_string("Unknown command: ");
            fb_write_string(cmd);
            fb_write_string("\nType 'help' for assistance.\n");
        }
    }
}
