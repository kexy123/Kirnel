#include "master.h"
#include "structure.h"
#include "utils/portcall.h"
#include <stdint.h>

/// @brief The port registers of the PIC.
typedef enum
{
    /// @brief The master port of the PIC.
    PICR_MASTER = 0x20,

    /// @brief The master data port of the PIC.
    PICR_MASTER_DATA = 0x21,

    /// @brief The slave port of the PIC.
    PICR_SLAVE = 0xA0,

    /// @brief The slave data port of the PIC.
    PICR_SLAVE_DATA = 0xA1,
} PICRegisters;

/// @brief Loads the given interrupt descriptor table with the given address to the descriptor.
/// @param descriptor The address of the IDTDescriptor.
__attribute__((__cdecl__)) extern void load_idt(IDTDescriptor *descriptor);

void init_idt()
{
    interruptDescriptor.Limit = sizeof(IDTEntry) * 256 - 1;
    interruptDescriptor.Base = (uint32_t)&idtTable;

    // Initialise the Programmable Interrupt Controller for hardware interrupts: https://wiki.osdev.org/8259_PIC#Initialisation
    port_call(PICR_MASTER, 0x11);
    port_call(PICR_SLAVE, 0x11);

    port_call(PICR_MASTER_DATA, INTERRUPT_REQUEST_START);       // Start first 8 interrupt requests at 0x20 (0 to 7).
    port_call(PICR_SLAVE_DATA, INTERRUPT_REQUEST_START + 0x08); // Start next 8 interrupt requests at 0x28 (8 to 15).

    port_call(PICR_MASTER_DATA, 0x04);
    port_call(PICR_SLAVE_DATA, 0x02);

    port_call(PICR_MASTER_DATA, 0x01);
    port_call(PICR_SLAVE_DATA, 0x01);

    // Setup masking of the interrupts.
    port_call(PICR_MASTER_DATA, 0b10111101);
    port_call(PICR_SLAVE_DATA, 0b11111111);

    make_gates();

    load_idt(&interruptDescriptor);
}
