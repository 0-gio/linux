#ifndef _NAND_H_
#define _NAND_H_

enum ecc_calculation {
    SOFTWARE_ECC,
    HARDWARE_ECC
};

enum ecc_errors {
    no,
    onebit,
    multibit
};

/*------------------------------------------------------------------------------------------*\
 * Manufacture Codes
\*------------------------------------------------------------------------------------------*/
#define MANUFACTURE_SAMSUNG     0xec  /*--- Samsung ---*/
#define MANUFACTURE_MICRON      0x2c  /*--- Micron ---*/
#define MANUFACTURE_NUMONYX     0x20  /*--- Numonyx ---*/
#define MANUFACTURE_HYNIX       0xAD  /*--- HYNIX ---*/

/*------------------------------------------------------------------------------------------*\
 * NAND Devices
\*------------------------------------------------------------------------------------------*/
#define SAMSUNG_K9F1G08R0A_ID		0xa1  /* part # */
#define SAMSUNG_K9F64G08R0A_ID		0xd7  /* part # */
#define SAMSUNG_K9F_ID		        0x79  /* part # */

#define MICRON_29F1G_ID_3_3	        0xf1  /* x8, 1GiB, 3.3V */
#define MICRON_29F1G_ID		        0xa1  /* x8, 1GiB, 1.8V */
#define MICRON_29F2G_ID             0xba  /* x16, 2GiB */
#define MICRON_29F4G_ID             0xbc  /* x16, 4GiB */
#define MICRON_29F16G_ID            0xd5  /*--- x8, 16GiB ---*/
#define MICRON_29F64G_ID            0xd7  /*--- x8, 64GiB ---*/

#define NUMONYX_08GW3x_ID           0xD3  /*--- x8, 8GiB ---*/
#define NUMONYX_04GW3B_ID           0xDC  /*--- x8, 2GiB ---*/
#define NUMONYX_01GW3B_ID           0xF1  /*--- x8, 1GiB ---*/

#define NAND_CMD_READ		    0x00
#define NAND_CMD_READOOB	    0x01
#define NAND_CMD_PROGRAM	    0x80
#define NAND_CMD_PROGRAMOOB	    0x02
#define NAND_CMD_ERASE		    0x60
#define NAND_CMD_STATUS		    0x70
#define NAND_CMD_READID		    0x90
#define NAND_CMD_RESET		    0xff

#define NAND_CMD_READ_START	    0x30 /* Extended Commands for Large page devices */
#define NAND_CMD_ERASE_START    0xD0
#define NAND_CMD_PROGRAM_START  0x10

#define NAND_STATUS_WRITE_PROT  (1<<7)
#define NAND_STATUS_PER_READY   ((1<<6)|(1<<5))
#define NAND_STATUS_ERROR       (1<<0)
#define NAND_STATUS_MASK_ERROR  (NAND_STATUS_WRITE_PROT|NAND_STATUS_ERROR)
#define NAND_STATUS_MASK_BUSY   NAND_STATUS_PER_READY

struct nand_Geometry {
    unsigned int    blocksize;
    unsigned short  pagesize;
    unsigned short  oobsize;
    unsigned short  eccsize;
    unsigned short  eccblocksize;
    unsigned short  blk_num;
    unsigned char   interface_size;
    unsigned char   chipcnt;
    unsigned char   pageshift;
    unsigned char  *ecc_layout;
};

#define NAND_BUFFER_SIZE    (128*1024)                  /*--- Blocksize ---*/

/*------------------------------------------------------------------------------------------*\
 * Funktionen
\*------------------------------------------------------------------------------------------*/
void nand_set_ecc(enum ecc_calculation hw);

int nand_erase(unsigned int page);
int nand_block_is_bad(unsigned int page);
void nand_force_erase(unsigned int on_off);
int nand_read(unsigned int page, unsigned char *buffer, unsigned int len);
int nand_mark_badblock(unsigned int page);

void ecc_enable_hw(unsigned int chipselect);
void nand_print_flash_info(void);
unsigned int nand_init_flash_device(void);

#endif /*--- #ifndef _NAND_H_ ---*/
