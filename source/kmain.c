#include "drivers/framebuffer.h"

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int multiply_two(int a, int b) {
    return a * b;
}

int absolute_value(int n) {
    if (n < 0) return -n;
    return n;
}

void kmain(void) {
    fb_clear();
    fb_write_string("Hello from Tiny OS C Kernel!\n");
    
    sum_of_three(10, 20, 30);
    multiply_two(5, 6);
    absolute_value(-42);
}
