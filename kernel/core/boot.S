.section .multiboot
.align 4
.long 0x1BADB002
.long 0x00
.long -(0x1BADB002 + 0x00)

.section .text
.global _start
_start:
    # Setup stack
    mov $stack_top, %esp

    # Call kernel main
    call kernel_main

    # Hang
    cli
1:  hlt
    jmp 1b

.section .bss
.align 16
stack_bottom:
.skip 16384 # 16KB stack
stack_top:
