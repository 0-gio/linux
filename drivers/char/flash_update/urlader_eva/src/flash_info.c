#include "_stdio.h"
#include "hw.h"
#include "urlader_config.h"
#include "flash16.h"


extern struct _Flash_Functions_            *Flash;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_flash_info(void) {

    char *manufacturer;
    char *flash = "[FLASH:]";
    char *geometry;
    unsigned int i;

    if (Flash->Device.Manufacturer) {
        switch (Flash->Device.Manufacturer) {
            case INTEL_MANUFACTURE_ID:
                manufacturer = "INTEL";
                break;
            case MX_MANUFACTURE_ID:
                manufacturer = "MACRONIX";
                break;
            case SPANSION_MANUFACTURE_ID:
                manufacturer = "SPANSION";
                break;
            case ST_MANUFACTURE_ID:
                manufacturer = "ST";
                break;
            default:
                manufacturer = 0;
        }
        
        switch (Flash->Device.Organisation) {
            case TOP_FLASH:
                geometry = "Top";
                break;
            case BOTTOM_FLASH:
                geometry = "Bottom";
                break;
            case UNIFORM_FLASH:
                geometry = "Uniform";
                break;
            default:
                geometry = "Unknown";
        }
        
        if (Flash->Device.Size >> 20)
            DebugPrintf("\n%s %s %s-Flash %dMB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry, Flash->Device.Size>>20);
        else
            DebugPrintf("\n%s %s %s-Flash %dkB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry, Flash->Device.Size>>10);
        if (Flash->Device.Blockmode)
            DebugPrintf("%d Bytes WriteBuffer", Flash->Device.Geometry.writeBuffer_size);
        if (!manufacturer)
            DebugPrintf("\n%s Manufacturer ID 0x%x Device ID 0x%x\n", flash, Flash->Device.Manufacturer, Flash->Device.ID);
        for (i=0;i<Flash->Device.Geometry.num_erase_regions;i++) {
            DebugPrintf("\n%s(Eraseregion [%d] %d sectors a %dkB) ",flash, i, 
                                                     Flash->Device.Geometry.erase_regions[i].blk_num,
                                                     Flash->Device.Geometry.erase_regions[i].blk_size>>10);
        }
    }
}


