extern interrupt_handler

global interrupt_handler33

interrupt_handler33:

    push dword 0
    push dword 33

    call interrupt_handler

    add esp, 8

    iret