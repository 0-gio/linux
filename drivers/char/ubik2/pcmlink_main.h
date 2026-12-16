/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __pcmlink_main_h__
#define __pcmlink_main_h__

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#define MODULE_NAME     "pcmlink"
#define PCMLINK_DEBUG      

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#if defined(PCMLINK_DEBUG)
#define DEB_ERR(args...)     printk(KERN_ERR args)
/*--- #define DEB_WARN(args...)    printk(KERN_WARNING args) ---*/
#define DEB_WARN(args...) 
/*--- #define DEB_INFO(args...)    printk(KERN_INFO args) ---*/
#define DEB_INFO(args...)
/*--- #define DEB_TRC(args...)     printk(KERN_INFO args) ---*/
#define DEB_TRC(args...)
#else /*--- #if defined(PCMLINK_DEBUG) ---*/
#define DEB_ERR(args...)     printk(KERN_ERR args)
#define DEB_WARN(args...)
#define DEB_INFO(args...)
#define DEB_TRC(args...)
#endif /*--- #else ---*/ /*--- #if defined(PCMLINK_DEBUG) ---*/

extern unsigned long gPcmlink_cycle_per_usec;
#define CLK_TO_USEC(a) ((a) / gPcmlink_cycle_per_usec)
#define USEC_TO_CLK(a) (gPcmlink_cycle_per_usec * (a))

#define CLK_TO_MSEC(a) (((a) > (gPcmlink_cycle_per_usec << 9)) ? (a) / (gPcmlink_cycle_per_usec * 1000) : 0)

#if defined(CONFIG_AVM_WATCHDOG)
#define PANIC(args...) if(ar7wdt_no_reboot == 0) panic(args); else __printk(args)
#else/*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/
#define PANIC(args...) panic(args)
#endif/*--- #else ---*//*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/


#define USE_HARDIRQ
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _pcmlink_handler {
    unsigned init;
    struct _ll_link *ll_link;
};
/*--------------------------------------------------------------------------------*\
 * pcmlink_main.c
 * Auswahl ob VOIP-Only/FPGALink
\*--------------------------------------------------------------------------------*/
struct _ll_link *pcmlink_getlinktype(void);

#if defined(CONFIG_MIPS_FUSIV)
extern unsigned char adsp_file[128];
#elif defined(CONFIG_LANTIQ) 
extern unsigned char vpe_file[128];
#else
extern unsigned char c55x_hexfile[128];
#endif/*--- #if defined(CONFIG_MIPS_FUSIV) ---*/
/*--------------------------------------------------------------------------------*\
 * pcmlink_file.c
\*--------------------------------------------------------------------------------*/
int pcmlinkfile_init(void);
void pcmlinkfile_exit(void);
void pcmlinkfile_getdata(char *buffer, unsigned int length, unsigned int align);
int pcmlink_sampleload(void *ref, char *file, unsigned int smp_blksize, unsigned int *fp_startpos, unsigned int type, int (*sample_parsed)(void *ref, short *buf, unsigned smp_cnt));

/*--------------------------------------------------------------------------------*\
 * pcmlink_socket.h
\*--------------------------------------------------------------------------------*/
#if defined(PCMLINK_SOCKET)
#define MAX_PORT_INSTANCE       5
void pcmlink_socketinit(void);
void pcmlink_socketexit(void);

/*--------------------------------------------------------------------------------*\
 * Daten ueber Socket an Port 51113 + handle rausschieben
 * handle: Instanz 0 bis < MAX_PORT_INSTANCE
 * buf:    Datenbuffer (Samples)
 * smp_cnt: Laenge in Samples
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_writebuffer(unsigned int handle, const short *buf, unsigned int smp_cnt);

/*--------------------------------------------------------------------------------*\
 * Daten ueber Socket an Port 51113 + handle rausschieben
 * handle: Instanz 0 bis < MAX_PORT_INSTANCE
 * buf:    Datenbuffer (Samples)
 * smp_cnt: Laenge in Samples
 * finalize: 0 erster Buffer
 *           1 zweiter Buffer - die 2 Kanaele werden interleaved 
 *  smp_cnt von Buffer 0 und Buffer 1 MUSS die gleiche Laenge haben!
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_writedoublebuffer(unsigned int handle, const short *buf, unsigned int smp_cnt, unsigned int finalize);

/*--------------------------------------------------------------------------------*\
 * 2 Elemente  interleaved schreiben
\*--------------------------------------------------------------------------------*/
void pcmlink_socket_write_2el(unsigned int handle, short in1, short in2);
#else/*--- #if defined(PCMLINK_SOCKET) ---*/
#define pcmlink_socketinit()
#define pcmlink_socketexit()
#define pcmlink_socket_writebuffer(handle, buf, smp_cnt) 
#define pcmlink_socket_writedoublebuffer(handle, buf, smp_cnt, finalize)
#define pcmlink_socket_write_2el(handle, in1, in2)
#endif/*--- #else ---*//*--- #if defined(PCMLINK_SOCKET) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void close_bob_g722(void *handle);
void *open_bob_g722(void);
void filter_bob_g722(void *handle, unsigned short *in, unsigned char *out);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include "vpe_link.h"
#include "c55_link.h"
#include "ledctrl.h"
#include "rawdata.h"
#include "voiponly_link.h"
#include "fpga_link.h"
#include "adsp_link.h"

#endif/*--- #ifndef __pcmlink_main_h__ ---*/
