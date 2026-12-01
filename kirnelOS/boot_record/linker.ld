OUTPUT_FORMAT(elf32-i386)
ENTRY(krnl_boot)

SECTIONS
{
    . = 0x8000;

    .text :
    {
        KEEP(*(.text.krnl_boot))
        *(.text.*)
    }

    .rodata :
    {
        *(.rodata)
        *(.rodata.*)
    }

    .data :
    {
        *(.data)
        *(.data.*)
    }

    .bss :
    {
        *(.bss)
        *(.bss.*)
    }
}