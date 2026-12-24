/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	___SRLOADER_H___
#define	___SRLOADER_H___

#define TAG_LITTLE      0xFEEDFA42
#define TAG_COMPRESSED  0xFEED1281
#define TAG_BIG         0xDEADBE42
#define TAG_PRE_IPTYPE  0xFEED4950

#define TAG_WANTED TAG_LITTLE
#define SQUASHFS_MAGIC  0x73717368

#define REC_GET_TAG			0
#define REC_GET_LEN			1
#define REC_GET_ADDR		2
#define REC_GET_DATA		3
#define REC_GET_CHECKSUM	4
#define REC_GET_ABORT		5
#define REC_GET_DONE		6

#define NO_TEST_IMAGE       0
#define TEST_IMAGE          1
#define CHECK_CRC           0
#define WRITE_CRC           1

unsigned int imageloader(unsigned char *address, unsigned int len, unsigned int test);
unsigned int make_checksum(unsigned int start_address, unsigned int size, unsigned write);

#endif

