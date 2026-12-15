
#include <linux/kernel.h>
#include <linux/module.h>

#include "ssd.h"
#include "ssd_debug.h"


int ssd_SD_Open(int BusWidth, int blockSize, void (*BusTxnCB)(int status, void* handler), int Timeout, int MaxClockRate)
{
	return 0;
}


void ssd_SD_Close(void)
{
}


int ssd_SD_WriteAsync(int Address, void* DataPointer, int Length)
{
	return 0;
}


int ssd_SD_ReadAsync(int Address, void* DataPointer, int Length)
{
	return 0;
}


int ssd_SD_WriteDMA_Async(int Address, void* DmaParams, int Length)
{
	return 0;
}


int ssd_SD_readDMA_Async(int Address, void* DmaParams, int Length)
{
	return 0;
}

EXPORT_SYMBOL(ssd_SD_Open);
EXPORT_SYMBOL(ssd_SD_Close);
EXPORT_SYMBOL(ssd_SD_WriteAsync);
EXPORT_SYMBOL(ssd_SD_ReadAsync);
EXPORT_SYMBOL(ssd_SD_WriteDMA_Async);
EXPORT_SYMBOL(ssd_SD_readDMA_Async);
