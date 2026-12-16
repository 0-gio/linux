/*
 * Include Files
 */
#include <hal/chipdef/chip.h>


/*
 * Symbol Definition
 */

/*
 * Macro Definition
 */
void
mac_probe_tool_cid_get(uint32 *pChip_id, uint32 *pChip_rev_id)
{
    *pChip_id = RTL9602C_CHIP_ID;
    *pChip_rev_id = CHIP_REV_ID_C;
}

