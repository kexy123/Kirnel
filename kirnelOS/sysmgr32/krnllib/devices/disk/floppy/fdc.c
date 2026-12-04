#include "fdc.h"
#include "interrupts/handle/fdc_interrupts.h"
#include "utils/flow.h"
#include "utils/portcall.h"
#include <stdbool.h>
#include <stdint.h>

void yield_fdc_finish(bool senseInterrupt)
{
    while (!fdc_op_complete)
    {
        halt();
    }

    fdc_op_complete = 0;

    if (senseInterrupt)
    {
        send_fdc_command(FDR_DATA_FIFO, FDC_SENSE_INTERRUPT);
    }
}

// FDC INITIALIZATION

/// @brief Resets the floppy disk controller's configurations.
void reset_fdc()
{
    // https://wiki.osdev.org/Floppy_Disk_Controller#DOR_bitflag_definitions
    port_call(FDR_DIGITAL_OUTPUT_REGISTER, 0b00000000); // Enter reset mode.
    port_call(FDR_DIGITAL_OUTPUT_REGISTER, 0b00011100); // Enable the IRQ and DMA.
    yield_fdc_finish(0);

    // Clear the FDC results of each drive from 0 to 3.
    for (int i = 0; i < 4; i++)
    {
        send_fdc_command(FDR_DATA_FIFO, FDC_SENSE_INTERRUPT);

        read_fdc_command(FDR_DATA_FIFO); // The status of the drive.
        read_fdc_command(FDR_DATA_FIFO); // The present cylinder of the drive.
    }
}

/// @brief Initialises part of the floppy disk controller to allow interrupt requests and the DMA.
void specify_fdc()
{
    // https://wiki.osdev.org/Floppy_Disk_Controller#Specify
    send_fdc_command(FDR_DATA_FIFO, FDC_SPECIFY); // Specify command.
    send_fdc_command(FDR_DATA_FIFO, 0b11011111);

    send_fdc_command(FDR_DATA_FIFO, FDC_GEN_IRQ);
}

/// @brief Calibrates the floppy disk controller's by their cylinder.
void calibrate_fdc()
{
    send_fdc_command(FDR_DATA_FIFO, FDC_RECALIBRATE);
    send_fdc_command(FDR_DATA_FIFO, 0x00); // Drive 0.
    yield_fdc_finish(1);

    // uint8_t status = read_fdc_command(FDR_DATA_FIFO);
    read_fdc_command(FDR_DATA_FIFO); // TODO: Use status variable.
    uint8_t presentCylinder = read_fdc_command(FDR_DATA_FIFO);

    if (presentCylinder != 0)
    {
        // Calibration failed; TODO: undefined behavior.
        panic();
    }
}

void init_fdc()
{
    reset_fdc();
    specify_fdc();
    calibrate_fdc();
}
