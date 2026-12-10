#include "structure.h"
#include "handles.h"
#include "interrupts/interrupt_state.h"
#include "interrupts/interrupts.h"
#include "utils/bitfield.h"
#include <stdint.h>

BITFIELD(idtEntryFlagsGateType, 0, 4);
// Bit 4 is reserved and always zero.
BITFIELD(idtEntryFlagsPrivilegeLevel, 5, 2);
BITFIELD(idtEntryFlagsPresent, 7, 1);

IDTEntry idtTable[256];

IDTDescriptor interruptDescriptor;

/// @brief Creates an interrupt descriptor entry at the given interruptCode in the idtTable.
/// @param interruptCode The location to create the entry at.
/// @param offset The address to where the interrupt handler is.
/// @param handle The interrupt handle to install.
/// @param segmentSelector The segment selector of this entry.
/// @param flags The flags of this interrupt entry.
void create_idt_gate(uint8_t interruptCode, uint32_t offset, InterruptHandle handle, uint16_t segmentSelector, IDTEntryFlags flags)
{
    IDTEntry *entry = &idtTable[interruptCode];

    entry->OffsetLow = (uint16_t)offset;
    entry->OffsetHigh = (uint16_t)(offset >> 16);

    entry->Reserved = 0x00;
    entry->SegmentSelector = segmentSelector;

    entry->Flags = flags;

    if (handle)
    {
        install_handle(interruptCode, handle);
    }
}

void make_gates()
{
    create_idt_gate(0x08, (uint32_t)service8, double_fault_handle, 0x08, 0b10001110); // Interrupt 8 (#DF): double fault.

    create_idt_gate(0x0E, (uint32_t)service14, page_fault_handle, 0x08, 0b10001110); // Interrupt 14 (#PF): page fault.

    create_idt_gate(0x21, (uint32_t)irq1, keyboard_handle, 0x08, 0b10001110); // IRQ1: keyboard.

    create_idt_gate(0x26, (uint32_t)irq6, fdc_interrupt_handle, 0x08, 0b10001110); // IRQ6: floppy disk controller.

    create_idt_gate(0x80, (uint32_t)service128, syscall_handle, 0x08, 0b11101110); // Interrupt 128: user process system call.
}
