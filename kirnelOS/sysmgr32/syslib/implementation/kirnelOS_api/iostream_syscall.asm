[BITS 32]

section .text

global __SyscallIOStreamOut

__SyscallIOStreamOut:
    mov edx, [esp + 4] ; The reference to KirnelOS::String.

    mov ebx, [edx] ; The address of the string to output.
    mov ecx, [edx + 4] ; The length to output.

    mov eax, 0x0001 ; System call: output to stream.
    int 0x80

    ret