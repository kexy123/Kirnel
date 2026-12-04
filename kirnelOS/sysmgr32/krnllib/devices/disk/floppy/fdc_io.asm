[BITS 32]

section .text

global send_fdc_command
global read_fdc_command

extern port_call
extern port_read

send_fdc_command:
    ; https://wiki.osdev.org/Floppy_Disk_Controller#MSR_bitflag_definitions
    mov dx, 0x3F4 ; The x86 in function only accepts an immediate 8-bit value, so 0x3F4 cannot be substituted.

    xor ecx, ecx
_send_fdc_command_loop:
    inc ecx
    cmp ecx, 100000 ; May only iterate 100,000 times.
    jge _send_fdc_command_exit

    in al, dx ; Main status register.

    ; Check if RQM (request for master) is set, so we can communicate to it.
    test al, 0b1000_0000
    jz _send_fdc_command_loop

    ; Check the direction of information. It must be 0 for CPU sending data to the FDC.
    test al, 0b0100_0000
    jnz _send_fdc_command_loop

    jmp port_call

_send_fdc_command_exit:
    ; UNHANDLED ERROR
    ret


read_fdc_command:
    mov dx, 0x3F4
    in al, dx

    xor ecx, ecx
_read_fdc_command_loop:
    inc ecx
    cmp ecx, 100000 ; May only iterate 100,000 times.
    jge _read_fdc_command_exit

    test al, 0b1000_0000
    jz _read_fdc_command_loop

    ; Check the direction of information. It must be 1 for FDC sending data to the CPU.
    test al, 0b0100_0000
    jz _read_fdc_command_loop

    jmp port_read

_read_fdc_command_exit:
    ; UNHANDLED ERROR
    ret