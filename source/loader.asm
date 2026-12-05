global loader          ; the entry symbol for ELF
extern kmain           ; define external C function

MAGIC_NUMBER equ 0x1BADB002 ; define the magic number constant
FLAGS        equ 0x0        ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER ; calculate the checksum
KERNEL_STACK_SIZE equ 4096   ; 4 KB stack size

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, stack_space + KERNEL_STACK_SIZE ; set up the stack pointer
    call kmain                              ; jump into our C kernel (kmain.c)

.loop:
    jmp .loop             ; loop forever if kmain returns

section .bss
align 4
stack_space:
    resb KERNEL_STACK_SIZE  ; reserve memory for the stack
