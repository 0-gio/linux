/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _flash_update_h_
#define _flash_update_h_

#include <linux/version.h>

enum sort {
    firmware,
    urlader_eva,
    urlader_adam2
};

#define MAX_HANDLE_LEDS 5
#define MAX_ALL_LEDS    5

#define HANDLE_POWER    0
#define HANDLE_INFO     1
#define HANDLE_ERROR    2
#define HANDLE_ERROR1   3
#define HANDLE_UPDATE   4


struct _flash_update_parameter_ {
    char            *file;              /*--- filename ---*/
    unsigned char   *filebuffer;        /*--- pointer auf den Speicher des files ---*/
    unsigned char   *pfilebuffer;       /*--- pointer auf aktuell verwendeten Speicher des files ---*/
    unsigned int    filelen;            /*--- länge des files ---*/
    unsigned int    address;            /*--- startadresse ---*/
    unsigned int    len;                /*--- laenge des flash-segments ---*/
    unsigned int    crc;                /*--- crc vorhanden / crc-Wert ---*/
    enum sort       fw_sort;
    int             info_led_handle;    /*--- Handle der "INFO"-led ---*/
    int             all_leds[MAX_ALL_LEDS];        /*--- Handle aller LEDs - speziell W503V ---*/
};

int flash_file(struct _flash_update_parameter_ *parameter);
void flash_update_reboot(void);
int flash_timing(void);
int set_new_flash_timing(unsigned char *buffer, unsigned int size);
void delay(unsigned int units);
int detect_hardware(void);
void dump_parameter(struct _flash_update_parameter_ *p);
enum sort test_for_urlader(char *filename); 
int patch_dspfw(struct _flash_update_parameter_ *parameter);
int make_firmware_crc(struct _flash_update_parameter_ *parameter);

int handle_led(struct _flash_update_parameter_ *parameter, unsigned int led_status);

void flash_info(void);
int platform_init(unsigned int value);
int platform_exit(unsigned int value);
int platform_exec(unsigned int value);
/*--------------------------------------------------------------------------------*\
 * licence.c
\*--------------------------------------------------------------------------------*/
void ConditionalWriteCodecLicence(void);

#endif /*--- #ifndef _flash_update_h_ ---*/
