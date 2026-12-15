#ifndef URLADER_LOADER_H
#define URLADER_LOADER_H


/*--- COMMANDS ---*/
#define     CMD_DATA            1
#define     CMD_FLASH           2

/*--- ERRORS ---*/
#define     NO_ERROR            0
#define     ERASE_FLASH_ERROR   1
#define     CHECKSUM_ERROR      2
#define     CMD_ERROR           3
#define     FLASH_ERROR         4       /*--- in urlader_Header->crc32 steht die fehlerhafte Adresse ---*/
#define     REBOOT              5
#define     IGNORE              6

#define     ETH_TYPE            0x8e
#define     ETH_TYPE_II         0x8000

typedef struct __attribute__ ((packed)) {
    unsigned char   cmd;
    unsigned char   index;
    union __attribute__ ((packed)) {
        unsigned short  len;
        unsigned short  status;
    } len_stat;
    unsigned int    crc32;
} urlader_Header;

#endif /*--- #ifndef URLADER_LOADER_H ---*/
