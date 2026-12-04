#include "fdc_location.h"
#include "devices/disk/structure.h"
#include <stdint.h>

void lba_to_chs(LogicalBlockAddress address, uint8_t *cylinder, uint8_t *head, uint8_t *sector)
{
    *cylinder = address / (2 * SECTORS_PER_CYLINDER);
    uint8_t remainder = address % (2 * SECTORS_PER_CYLINDER);

    *head = remainder / SECTORS_PER_CYLINDER;

    *sector = remainder % SECTORS_PER_CYLINDER + 1; // Sectors are 1-indexed.
}
