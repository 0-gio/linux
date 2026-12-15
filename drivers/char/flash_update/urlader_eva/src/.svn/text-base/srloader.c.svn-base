/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "support.h"
#include "srloader.h"
#include "memory.h"
#include "shell.h"
#include "urlader_config.h"
#include "LzmaDecode.h"
#include "hw.h"
#include "errors.h"
#include "flash16.h"
#include "crc32-8.h"

#ifndef NDEBUG
#define DEBUG_SRLOADER
#define DBG_LOADER(args...)    DebugPrintf(args)
#define DBG_MKCRC(args...)     DebugPrintf(args)
#else
#define DBG_LOADER(args...)
#define DBG_MKCRC(args...)     /*--- DebugPrintf(args) ---*/
#endif

extern struct _Flash_Functions_     *Flash;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int get32(unsigned char *p) {

    return ( p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24) );

}

/*------------------------------------------------------------------------------------------*\
 * läd den Kernel von der angegebenen Adresse in den Speicher, berechnet eine Checksumme 
 * und gibt die Startadresse zurück
\*------------------------------------------------------------------------------------------*/
unsigned int TotalBytes = 0;

static unsigned int recState = REC_GET_TAG;
static unsigned int recLen, recAddr, recChecksum;

/*------------------------------------------------------------------------------------------*\
 * wenn test != 0 wird nur die Checksumme des Images überprüft
\*------------------------------------------------------------------------------------------*/
unsigned int imageloader(unsigned char *dp, unsigned int len, unsigned int test) {

	unsigned int    recTag, newChecksum;
    unsigned int    start_address = 0;
    unsigned short  compressed = FALSE;

    DBG_LOADER("load Image len %d  reclen %d ", len, recLen);
	while (len) {
		switch (recState) {
			case REC_GET_TAG:
                recTag = get32(dp);
                recChecksum = recLen = recAddr = 0;
                start_address = 0;
                len -= 4;
                dp += 4;                
                switch (recTag) {
                    case TAG_WANTED:
                    case TAG_PRE_IPTYPE:
                        recState = REC_GET_LEN;
	                    break;
                    case TAG_COMPRESSED:
                        recState = REC_GET_LEN;
                        compressed = TRUE;
                        break;
                    default:
                        DBG_LOADER("recTag failed 0x%x\n", recTag);
                        recState = REC_GET_ABORT;
                        break;
                }
                break;

			case REC_GET_LEN:
                recLen = get32(dp);
                recChecksum = recLen;
                recState = REC_GET_ADDR;
				len -= 4;
				dp += 4;
				break;
				
			case REC_GET_ADDR:
                recAddr = get32(dp);
                if (recLen == 0) {
                    start_address = recAddr;
                    recState = REC_GET_DONE;
                    break;                          /*--- hier ist len = 4 ---*/ 
                }
                else {
                    recChecksum += recAddr;
                    recState = REC_GET_DATA;
                }
				len -= 4;
				dp += 4;
				break;
				
			case REC_GET_DATA:
                if (compressed) {
#if !defined(FLASH_UPDATE_DRIVER)
                    if (decompress_kernel(recAddr, dp, recLen)) {
                        dp += recLen + 4;           /*--- wir überspringen die Checksumme ---*/
                        len -= recLen + 4;
                        recState = REC_GET_LEN;
                    } else {
                        DBG_LOADER("decompress failed\n");
                        recState = REC_GET_ABORT;
                    }
#endif
                } else {
                    while ((recLen != 0) && (len != 0))	{
                        recChecksum += ((unsigned int)*dp)&0x0ff;
                        if (test)
                            dp++;
                        else
                            *(char *)recAddr++ = *dp++;
                        recLen--;
                        len--;
                        if ((TotalBytes++ % (INDICATE_WRITE * 1024)) == 0)
                            DebugPrintf(".");
                    }
                    if (recLen == 0) {
                        recState = REC_GET_CHECKSUM;
                    }
                }
				break;
				
			case REC_GET_CHECKSUM:
                newChecksum = get32(dp);
                recChecksum += newChecksum;
                if (recChecksum != 0) {
                    DBG_LOADER("checksum failed\n");
                    recState = REC_GET_ABORT;
                }
                else
                    recState = REC_GET_LEN;
				dp += 4;
				len -= 4;
				break;
				
			case REC_GET_ABORT:				
                recState = REC_GET_TAG; 
                DBG_LOADER("return false\n");
                return FALSE;

			case REC_GET_DONE:
                recState = REC_GET_TAG; 
                DBG_LOADER("all done start_address 0x%x\n", start_address);
                return start_address;
		}
	}

    DBG_LOADER("return true reclen %d\n", recLen);
	return TRUE;
}

/*------------------------------------------------------------------------------------------*\
 * berechnet die CRC32 des filesystem
 * die Startadresse und Länge des filesystems wird aus dem Kernel + Squashfs ermittelt
\*------------------------------------------------------------------------------------------*/
unsigned int make_checksum(unsigned int start_address, unsigned int size, unsigned write) {

    unsigned int kernel_len; 
    unsigned int *filesystem_start, *filesystem_end, filesystem_len;
    unsigned char buffer[2*sizeof(unsigned int *)];
    unsigned int *p = (unsigned int *)buffer;
    unsigned int crc32, fw_crc, magic;

    if (get32((unsigned char *)(start_address + sizeof(unsigned int))) != (-1)) {
        kernel_len = get32((unsigned char *)(start_address + sizeof(unsigned int)));
        kernel_len = ((kernel_len + 3)>>2)<<2;      /*--- align ---*/
        DBG_MKCRC("[make_checksum] kernel_len 0x%x\n",kernel_len);

        filesystem_start = (unsigned int *)(start_address + kernel_len + (2*3*sizeof(unsigned int)));
        filesystem_end   = (unsigned int *)(start_address + size);      /*--- Ende des mtd1 ---*/

        DBG_MKCRC("[make_checksum] filesystem_start 0x%x filesystem_end 0x%x\n",filesystem_start, filesystem_end);
        while ((*(filesystem_start) != SQUASHFS_MAGIC) && (filesystem_start < filesystem_end))              
            filesystem_start++;                                         /*--- auf der Suche nach dem Squashfs ---*/

        filesystem_len = *(unsigned int *)(filesystem_start + 2);   /*--- entspricht bytes_used aus struct squashfs_super_block ---*/

        DBG_MKCRC("[make_checksum] filesystem_start 0x%x len 0x%x\n", filesystem_start, filesystem_len);
        if ((*(filesystem_start) == SQUASHFS_MAGIC) && (filesystem_start != filesystem_end)) {
            crc32 = crc32_check((unsigned char *)filesystem_start, (unsigned char *)filesystem_start+filesystem_len);
            DBG_MKCRC("[make_checksum] crc32 0x%x %d\n", crc32, write);
    
            if (write) {
                *p++ = CRC32_MAGIC_NUMBER;
                *p   = crc32;
                DBG_MKCRC("call FWBWrite 0x%x 0x%x\n", filesystem_start - 2, *(filesystem_start - 2));
                if ((*(filesystem_start - 2) == (-1)) && (*(filesystem_start -1) == (-1))) {
                    DBG_MKCRC("write CRC\n");
                    return Flash->Write((unsigned int)(filesystem_start - 2), buffer, 2*sizeof(unsigned int *));
                } else
                    DBG_MKCRC("do not write CRC\n");
            } else {
                DBG_MKCRC("[make_checksum] magic filesystem_start 0x%x\n", filesystem_start);
                fw_crc = *(--filesystem_start);
                magic  = *(--filesystem_start);

                DBG_MKCRC("[make_checksum] magic 0x%x fw_crc 0x%x\n", magic, fw_crc);
                /*--- falls wir kein magic finden booten wir trotzdem - es kann eine alte FW sein ---*/
                if ((magic == (0)) || (magic == (-1)) || ((magic == CRC32_MAGIC_NUMBER) && (crc32 == fw_crc))) {
                    return SUCCESS;
                }
            }
        }
    }
    return 1;   

}

