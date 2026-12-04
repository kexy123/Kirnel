#include "fdc_interrupts.h"
#include <stdbool.h>

volatile bool fdc_op_complete = false;

void fdc_interrupt_handle(InterruptCPUState *state)
{
    fdc_op_complete = true;
}
