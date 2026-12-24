/*--------------------------------------------------------------------------------*\
 * Plattformunabhaengiger DECT-Loader fuer 14488 und 14441
 * Hardware-Zugriff komplett in dect_if<platfrom>.h ausgelagert
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#if defined(CONFIG_AVM_PIGLET_DECT)
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/avm_event.h>
#include <linux/delay.h>
#include <linux/ioport.h>
#include <linux/avm_debug.h>
#include <linux/sched.h>

#include <asm/mach_avm.h>
#include "profile.h"
#include "dect_if.h"


/*--- #define DBG_TRC(arg...) printk(arg)  ---*/
#define DBG_TRC(arg...)
#define DBG_ERR(arg...) printk(arg)

#define MAX_ADRESSSIZE   (0x10000 * 3) 
#define MAX_HEXFILESIZE  (MAX_ADRESSSIZE * 2)
#define FIRSTLOADER_STARTADDRESS    0x10080
#define SECONDLOADER_STARTADDRESS   0x0000

#define PATCH_ADDRESS_14488      0xF0000
#define PATCH_ADDRESS_14441      0x0

#define ADDR_RANGE_SEGMENTED 0x1

#if defined(__KERNEL__)
static unsigned int gRequestDect_ok;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource piglet_dectressource[] = {
{
    .name  = "piglet_dectuart(base)",
    .flags = IORESOURCE_IO	| IORESOURCE_BUSY,		 
    .start = -1,
    .end   = -1
},
{
    .name  = "piglet_dectresetgpio(func)",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
},
{
    .name  = "piglet_dect_rdgpio(func)",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
},
};

#endif/*--- #if defined(__KERNEL__) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __inline void host_to_msb(unsigned char *dst, unsigned int val) {
    if(dst) {
#ifdef __BIG_ENDIAN
        dst[0] = ((unsigned char *)&val)[0];
        dst[1] = ((unsigned char *)&val)[1];
        dst[2] = ((unsigned char *)&val)[2];
        dst[3] = ((unsigned char *)&val)[3];
#else/*--- #ifdef __BIG_ENDIAN ---*/
        dst[0] = ((unsigned char *)&val)[3];
        dst[1] = ((unsigned char *)&val)[2];
        dst[2] = ((unsigned char *)&val)[1];
        dst[3] = ((unsigned char *)&val)[0];
#endif/*--- #else ---*//*--- #ifdef __BIG_ENDIAN ---*/
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __inline unsigned int msb_to_host(unsigned char *src) {
    return 
        (src[0] << 24) | 
        (src[1] << 16) | 
        (src[2] <<  8) | 
        (src[3] <<  0);
}
#if defined(__KERNEL__)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int loadihexfile(char *file, unsigned char *buffer, unsigned int MaxSize) {
    struct file *fp;
    int totalBytesRead = 0;
    mm_segment_t oldfs;  

    fp = filp_open(file, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        DBG_ERR(KERN_ERR "[piglet] Failed: Could not open Hexfile '%s'\n", file);
        return 0;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (fp->f_op->read == NULL) {
        DBG_ERR(KERN_ERR "[piglet] Failed: Could not read Hexfile\n");
        filp_close(fp, NULL);
        return 0;
    }
    /* Disable parameter checking */
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    fp->f_pos = 0;
    totalBytesRead = fp->f_op->read(fp, buffer, MaxSize, &fp->f_pos);
    if(totalBytesRead < 0) {
        totalBytesRead = 0;
    }
    set_fs(oldfs);

    /* Close the file */
    filp_close(fp, NULL);
    return totalBytesRead;
}
#else/*--- #if defined(__KERNEL__) ---*/
#define vfree(a)       free(a)
#define vmalloc(a)     malloc(a)
#define DBG_ERR(a...)  printf(a)
#define DBG_TRC(a...)  printf(a)
#define KERN_ERR       "error:"
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int loadihexfile(char *file, unsigned char *buffer, unsigned int MaxSize) {
    unsigned int totalBytesRead = 0;
    FILE *fp;
    fp = fopen(file, "rb");
    if(fp == NULL) {
        DBG_ERR("Can't load file %s\n", file);
        return 0;
    }
    totalBytesRead = fread(buffer, 1, MaxSize, fp);
    fclose(fp);
    return totalBytesRead;
}
#endif/*--- #else ---*//*--- #if defined(__KERNEL__) ---*/
/*--------------------------------------------------------------------------------*\
 * -1: Fehler
\*--------------------------------------------------------------------------------*/
static inline unsigned int nibbletohex(unsigned char val) {
    unsigned int ret;
    if((val >= '0') && (val <= '9')) {
        ret = (val - '0');
    } else if((val >= 'A') && (val <= 'F')) {
        ret = (val - 'A') +10;
    } else if((val >= 'a') && (val <= 'f')) {
        ret = (val - 'a') + 10;
    } else {
        ret = (unsigned int)-1;
    }
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int valtohex(unsigned char **val, unsigned int is16Bit, unsigned int *len) {
    unsigned int ret, ret2, ret3;
    unsigned char *sign = *val;

    if(*len < 2 * (is16Bit +1)) {
        return -1;
    }
    ret = nibbletohex(*sign++);
    if(ret == (unsigned int)-1) {
        return ret;
    }
    ret2 = nibbletohex(*sign++);
    if(ret2 == (unsigned int)-1) {
        return ret2;
    }
    ret3 = (ret << 4) | ret2;
    if(is16Bit == 0) {
        *val += 2;
        *len -= 2;
        return ret3;
    }
    ret = nibbletohex(*sign++);
    if(ret == (unsigned int)-1) {
        return ret;
    }
    ret2 = nibbletohex(*sign);
    if(ret2 == (unsigned int)-1) {
        return ret2;
    }
    *val += 4;
    *len -= 4;
    return (ret3 << 8) | (ret << 4) | ret2; 
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned char calculate_crc(unsigned char *buffer, unsigned int datalen) {
    unsigned char crc = 0;
    unsigned int i;
    for(i = 0; i < datalen; i++) {
        crc ^= buffer[i];
    }
    return crc;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void setblock_header(unsigned char **pblock_header, unsigned int *block_len, unsigned int *block_address) {
    if(*pblock_header) {
        char *p = *pblock_header;
        DBG_TRC("finalize block: addr=%x len=%d\n", *block_address, *block_len);
        host_to_msb(p, *block_address);
        host_to_msb(&p[4], *block_len);
        *block_address = 0;
        *block_len     = 0;
        *pblock_header = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * Intelhex: 
 * ":dd aaaa rr nnnnnnnnn .... pp"
 *  
 *  dd   - Datenlaenge
 *  aaaa - Adresse
 *  rr   - Recordtype
 *  nn   - Daten
 *  pp   - Pruefsumme
 *
 *  zwei Modi der Umwandlung hex in loadfile:
 *   
 *  if ( pflags & ADDR_RANGE_SEGMENTED )  // dectfw_secondlevel.hex
 *  // segmentierte Daten (durch Adresslücken im Hex-File) werden blockweise mit jeweils eigenem Header übertragen
 *  | total_len (word32) | 
 *  | block_addr (word32) | block_len (word32) | block_data ...
 *  | block_addr (word32) | block_len (word32) | block_data ...
 *  ...
 *  | checksum (byte)
 *  Achtung: total_len, block_addr und block_len jetzt BIGENDIAN und 32 Bit !!
 *
 *  else // dectfw_firstlevel.hex
 *  // Adresslücken im Hexfile werden mit 0 gefüllt übertr., nur ein Block ohne Header, Dest-Adresse ist fix
 *
 *  | total_len (word16) | 
 *  | block_data ...
 *  ...
 *  | checksum (byte)
  *
 *
 *  total_len: alle bytes excl. total_len und checksum
 *  checksum: XOR über alle Datenbytes (incl. Block-Header) excl. total_len
 *  
\*--------------------------------------------------------------------------------*/
static unsigned char *ihex2bin(char *file, unsigned int StartAddress, unsigned int *len, unsigned int pflags) {
    unsigned char *buffer, *ihexbuf, *ihexstart, *p_binbuf;
    unsigned int ihexlen, data, datalen = 0, total_len = 0, addr = 0, next_record_offset = StartAddress, rectype, addr_offset = 0, lastrecord = 0;
    unsigned int last_addr = StartAddress, offset = 0;
    unsigned char checksum = 0, crc;
    enum {linestart, get_datalen, get_addr, get_recordtype, get_data, get_segmentoffset, get_startadress, endofline, hexerror } state;
    unsigned int block_len = 0, block_addr = 0;
    unsigned char *pblock_header = NULL;

    buffer = vmalloc(MAX_ADRESSSIZE + 5);
    if(buffer == NULL) {
        DBG_ERR(KERN_ERR "[ihex2bin] Failed: no memory\n");
        return NULL;
    }
    ihexbuf = vmalloc(MAX_HEXFILESIZE);
    if(ihexbuf == NULL) {
        vfree(buffer);
        DBG_ERR(KERN_ERR "[ihex2bin] Failed: no memory\n");
        return NULL;
    }
    ihexstart = ihexbuf;
    memset(buffer, 0x0, MAX_ADRESSSIZE + 5);
    if (pflags & ADDR_RANGE_SEGMENTED) {
        p_binbuf = &buffer[4];  /* offset for total length */ 
    } else {
        p_binbuf = &buffer[2];  /* First-Loader: offset for total length */ 
    }
    state = linestart;
    ihexlen = loadihexfile(file, ihexbuf, MAX_HEXFILESIZE);
    DBG_TRC("ihex2bin: hexlen=%d\n", ihexlen);
    while(ihexlen) {
#if 0
        DBG_TRC("ihex2bin: hexlen=%d state=%s '%c'\n", ihexlen, state == linestart ? "linestart" : 
                                                                state == get_datalen ? "get_datalen" :
                                                                state == get_addr ? "get_addr" :
                                                                state == get_startadress ? "get_startadress" :
                                                                state == get_recordtype ? "get_recordtype" :
                                                                state == get_data ? "get_data" : 
                                                                state == get_segmentoffset ? "get_segmentoffset" :
                                                                state == endofline ? "endofline" : 
                                                                state == hexerror ? "hexerror" : "?", *ihexbuf);
#endif
        switch(state) {
            case endofline:
                ihexlen--;
                if((*ihexbuf != '\n') && (*ihexbuf != '\r')) {
                    ihexbuf++;
                    break;
                }
                ihexbuf++;
                state = linestart;
                break;
            case linestart:
                ihexlen--;
                if(*ihexbuf++ != ':') {
                    break;
                }
                state = get_datalen;
                break;
            case get_datalen:
                datalen = valtohex(&ihexbuf, 0, &ihexlen);
                if(datalen == (unsigned int)-1) {
                    DBG_ERR("ihex2bin: error %s:%d\n", __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                /*--- DBG_TRC("ihex2bin: datalen=%d\n", datalen); ---*/
                checksum = datalen;
                state = get_addr;
                break;
            case get_addr:
                addr = valtohex(&ihexbuf, 1 , &ihexlen);
                if(addr == (unsigned int)-1) {
                    DBG_ERR("ihex2bin: error %s:%d\n", __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                /*--- DBG_TRC("ihex2bin: addr=%d\n", addr); ---*/
                checksum += addr >> 8;
                checksum += addr & 0xFF;
                state = get_recordtype;
                break;
            case get_recordtype:
                rectype = valtohex(&ihexbuf, 0, &ihexlen);
                /*--- DBG_TRC("ihex2bin: rectype =%d\n", rectype); ---*/
                switch(rectype) {
                    default:
                    case 3: /*--- StartSegmentrecord ---*/
                    case -1:
                        DBG_ERR("ihex2bin: error unsupported  rectype %d %s:%d\n", rectype, __FILE__, __LINE__);
                        state = hexerror;
                        break;
                    case 5: /*--- Start Linaer-Address-Record ---*/
                        state = get_startadress;
                        break;
                    case 1: /*--- letzte record der Uebertragung ---*/
                        lastrecord = 1;
                        state = get_data;
                        if (pflags & ADDR_RANGE_SEGMENTED) {
                            setblock_header(&pblock_header, &block_len, &block_addr);
                        }
                        break ;
                    case 0: /*--- record enthaelt daten ---*/
                        state = get_data;
                        if (pflags & ADDR_RANGE_SEGMENTED) {
                            if (addr != next_record_offset) {
                                setblock_header(&pblock_header, &block_len, &block_addr);
                            }
                            if(pblock_header == NULL) {
                                /*--- Addresse des Headers merken und zu total_len hinzu ---*/
                                block_addr    = addr + addr_offset;
                                pblock_header = p_binbuf;
                                p_binbuf     += 8;
                                total_len    += 8;
                                DBG_TRC("ihex2bin: new block addr=%x\n", block_addr);
                            }
                            block_len         += datalen;
                            next_record_offset = addr + datalen;
                        }
                        total_len += datalen;
                        break;
                    case 2: /*--- erweiterter Segmentadressrecord ---*/
                        if (pflags & ADDR_RANGE_SEGMENTED) {
                            setblock_header(&pblock_header, &block_len, &block_addr);
                        }
                        state  = get_segmentoffset;
                        offset = 0;
                        break;
                    case 4: /*--- Erweiterter Linaer-Address-Record ---*/
                        if (pflags & ADDR_RANGE_SEGMENTED) {
                            setblock_header(&pblock_header, &block_len, &block_addr);
                        }
                        state = get_segmentoffset;
                        offset = 0x10;
                        break;
                }
                /*--- DBG_TRC("ihex2bin: %02x: %04x :%02x\n", datalen, addr, rectype); ---*/
                checksum += rectype;
                break;
            case get_startadress:
                data = valtohex(&ihexbuf, 1 , &ihexlen);
                checksum += data & 0xFF, checksum += data >> 8;
                StartAddress = data << 16;
                data = valtohex(&ihexbuf, 1 , &ihexlen);
                checksum += data & 0xFF, checksum += data >> 8;
                StartAddress |= data;
                DBG_TRC("ihex2bin: startadress: %08x\n", StartAddress);
                datalen = 0;
                state = get_data;
                break;
            case get_segmentoffset:
                data = valtohex(&ihexbuf, 1 , &ihexlen);
                if(data == (unsigned int)-1) {
                    DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                checksum += data & 0xFF, checksum += data >> 8;
                addr_offset &= ~(0xFFFF << offset);
                addr_offset |= data << offset;
                DBG_TRC("ihex2bin: addr_offset =%x\n", addr_offset);
                datalen = 0;
                state = get_data;
                break;
            case get_data:
                if(datalen == 0) {  /* new record */ 
                    if((addr + addr_offset) > last_addr) {
                        last_addr = (addr + addr_offset);
                    }
                    data = valtohex(&ihexbuf, 0 , &ihexlen);
                    if(data == (unsigned int)-1) {
                        DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                        state = hexerror;
                        break;
                    }
                    checksum += data;
                    if(checksum != 0) {
                        DBG_ERR("ihex2bin: checksum error %s:%d data=%x\n",  __FILE__, __LINE__, data);
                        state = hexerror;
                        break;
                    }
                    if(lastrecord) {
                        ihexlen = 0;
                        break;
                    }
                    state = endofline;
                    break;
                }
                data = valtohex(&ihexbuf, 0 , &ihexlen);
                if(data == (unsigned int)-1) {
                    DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                checksum += data;
                if((p_binbuf - buffer) >= MAX_ADRESSSIZE) {
                    DBG_ERR("ihex2bin: error bufsize ovr %d %s:%d\n",  (p_binbuf - buffer), __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                *p_binbuf++ = data; 
                addr++;
                datalen--;
                break;
            case hexerror:
                ihexlen   = 0;
                last_addr = StartAddress;
                break;
        }
    }
    vfree(ihexstart);
    if(total_len == 0) {
        DBG_ERR("ihex2bin: invalid datalen\n" );
        vfree(buffer);
        return NULL;
    }
    if (pflags & ADDR_RANGE_SEGMENTED) {
        crc = calculate_crc(&buffer[4], total_len);
        host_to_msb(buffer, total_len);
        DBG_TRC("ihex2bin: len %x (%x %x %x %x)\n", total_len, buffer[0], buffer[1], buffer[2], buffer[3]);
        buffer[total_len + 4] = crc;
        *len = total_len + 5;
    } else {
        crc = calculate_crc(&buffer[2], total_len); 
        buffer[0] = total_len & 0xFF;
        buffer[1] = total_len >> 8;
        buffer[total_len + 2] = crc;
        *len = total_len + 3;
    }
    return buffer;
}
/*--------------------------------------------------------------------------------*\
 * ermittelt die Bufferadresse anhand der DECT-Adresse 
\*--------------------------------------------------------------------------------*/
static unsigned char *get_bufaddr_from_dectaddr(unsigned char *buffer, unsigned int buflen, unsigned int dect_addr, unsigned dect_addr_range) {
    unsigned int block_addr, block_len;
    for(;;) {
        if(buflen >= 8) {
            block_addr = msb_to_host(&buffer[0]);
            block_len  = msb_to_host(&buffer[4]);
            DBG_TRC("blk found: %x %d(%x)\n", block_addr, block_len, block_len);
            buffer   += 8;
            buflen   -= 8;
            if(block_len > buflen) {
                return NULL;
            }
            if((dect_addr >= block_addr) && (dect_addr <= (block_addr + block_len - dect_addr_range))) {
                return buffer + dect_addr - block_addr;
            }
            buffer += block_len;
            buflen -= block_len;
            continue;
        }
        break;
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *next_tag(unsigned char *taglist, unsigned int *taglistlen) {
    if(*taglistlen > 1) {
        taglist++, *taglistlen -= 2;
        if(*taglistlen < *taglist) {
            return NULL;
        }
        taglist      += *taglist + 1;
        *taglistlen  -= *taglist;
        return taglist;
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * tag-Aufbau: <tag><len><content>
\*--------------------------------------------------------------------------------*/
int replace_tag(unsigned char *taglist, unsigned int taglistlen, unsigned char *tag) {
    unsigned int taglen;
    if(*tag == 0) {
        return 1;
    }
    while(taglistlen > 1) {
        if(*taglist == *tag) {
            tag++, taglist++, taglistlen -= 2;
            taglen = *tag;
            if(taglen > taglistlen) {
                printk("dectpatch: error tag %d to great (len %d > %d)\n", *(tag-1), taglen, taglistlen);
                return 2;
            }
            if(taglen == *taglist) {
                tag++, taglist++;
                memcpy(taglist, tag, taglen);
                /*--- printk("dectpatch: replace tag %d len %d\n", *(tag-2), taglen); ---*/
                return 0;
            } else {
                printk("dectpatch: conflict tag %d (invalid len %d != %d)\n", *(tag-1), taglen, *taglist);
                return 1;
            }
        }
        taglist++, taglistlen -= 2;
        if(taglistlen < *taglist) {
            printk("dectpatch: error tag %d to great (len %d > %d)\n", *(tag-1), *tag, taglistlen);
            return 1;
        }
        taglist     += *taglist + 1;
        taglistlen  -= *taglist;
        if(*taglist == 0) {
            break;
        }
    }
    printk("dectpatch: tag %d not found -> ignore\n", *tag);
    return 1;
}
/*--- #define PATCHTEST ---*/
#if defined(PATCHTEST)
/*--- aus 7270 ---*/
/*--- unsigned char dectpatchval[17+4] = { 0x01, 0x02, 0x00, 0x11, 0x01, 0x05, 0x01, 0x2F, 0x2C, 0x77, 0xF0, 0x02, 0x02, 0x00, 0x03, 0x03, 0x01, 0x25, 0x04, 0x01, 0x07 }; ---*/
/*--- aus 7320 ---*/
unsigned char dectpatchval[17+4] = { 0x02, 0x01, 0x00, 0x11, 0x01, 0x05, 0x01, 0x47, 0xa1, 0x28, 0x50, 0x02, 0x02, 0x0b, 0x02, 0x03, 0x01, 0x28, 0x04, 0x01, 0x09 };

#endif/*--- #if defined(PATCHTEST) ---*/
/*--------------------------------------------------------------------------------*\
 * im Block patchaddr_segment:
 *            Adresse 0: Patchaddress (32 Bit)
 *            Adresse 4: MaxPatchlen (16 Bit)
 * MaxPatchlen anschliessend mit tatsaechlich gepatchten Werten beschreiben
 * dectmode: Bit 0: PCM-BusMaster sonst PCM-BusSlave
 *           Bit 1: X-Frame-Error per GPIO
 *           Bit 2: shared Uart (Wasp) benutzbar machen
\*--------------------------------------------------------------------------------*/
static int patch_dectfw(unsigned char *buf, unsigned int dectmode, unsigned int patchaddr_segment) {
    static unsigned char dect_patchbuffer[128 + sizeof(struct wlan_dect_config) + 3];
    struct wlan_dect_config *dect_config;
    unsigned int totallen    = msb_to_host(buf);
    unsigned int patchaddress;
    unsigned short maxpatchlen;
    unsigned int val, ppatchsrc_len;
    unsigned char crc;
    unsigned char *ppatchbuf, *pbin, *ppatchheader, *ppatchsrc;

    memset(dect_patchbuffer, 0, sizeof(dect_patchbuffer));
    dect_config =  (struct wlan_dect_config *)dect_patchbuffer;
    val = get_wlan_dect_config(DECT, dect_patchbuffer, sizeof(dect_patchbuffer) - 3);
    if(val) {
        DBG_ERR("patch_dectfw: can't get patch error %d(%x)\n", val, totallen);
#if defined(PATCHTEST)
        DBG_ERR("patch_dectfw: use patchtest values");
        memcpy(dect_patchbuffer, dectpatchval, sizeof(dectpatchval));
        dect_config->Len     = sizeof(dectpatchval);
#else
        if(dectmode == 0) {
            crc = calculate_crc(&buf[4], totallen);
            buf[4+totallen] = crc;
            return -2;
        }
        dect_config->Len     = 0;
        dect_config->Version = 0;
#endif
    }
    DBG_ERR("patch_dectfw: %p, totallen = %u(%x)\n", buf, totallen, totallen);
    /* find patchaddr in buffer */ 
    pbin = &buf[4];
    ppatchheader = get_bufaddr_from_dectaddr(pbin, totallen, patchaddr_segment, 6);
    if(ppatchheader == NULL) {
        DBG_ERR("patch_dectfw: invalid hexfile no patchaddress found\n");
        return -3;
    }
    patchaddress  = (ppatchheader[3] << 24) | (ppatchheader[2] << 16) | (ppatchheader[1] << 8) | (ppatchheader[0] << 0);
    maxpatchlen   = (ppatchheader[5] << 8)  | (ppatchheader[4] << 0);
    DBG_ERR("patch_dectfw: patch_adress: %x max_len: %d with Version %d Len: %d\n", patchaddress, maxpatchlen, dect_config->Version, dect_config->Len);
    ppatchbuf = get_bufaddr_from_dectaddr(pbin, totallen, patchaddress, maxpatchlen);
    if(ppatchbuf == NULL) {
        DBG_ERR("patch_dectfw: invalid patchaddress %x\n", patchaddress);
        return -4;
    }
    ppatchsrc     = &dect_patchbuffer[sizeof(struct wlan_dect_config)];
    ppatchsrc_len = dect_config->Len;
    do {
        replace_tag(ppatchbuf, maxpatchlen, ppatchsrc);
    } while((ppatchsrc = next_tag(ppatchsrc, &ppatchsrc_len))); 
    if(dectmode) {
        /*--- patch dectmode into firmware: ---*/
        unsigned char dectmodetag[3];
        dectmodetag[0] = 7, dectmodetag[1] = 1, dectmodetag[2] = (unsigned char)dectmode;
        /*--- DBG_ERR("patch_dectfw: dectmode %x\n", dectmodetag[2]); ---*/
        replace_tag(ppatchbuf, maxpatchlen, dectmodetag);
    }
#if 0
    {
    int i;
    for(i = 0; i < maxpatchlen; i++) {
        DBG_ERR("%02x ", ppatchbuf[i]);
    }
    }
#endif
    crc = calculate_crc(&buf[4], totallen); 
    buf[4+totallen] = crc;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_setinit(int fastmode) {
    unsigned long flags = piglet_lock();

    dect_gpio_rd(0);
    if(fastmode == 0) {
        /*--- rx des DECT-UART auf 0 ziehen um serial zu enablen ---*/
        dect_gpio_rd(1);
        /*--- DECT Reset GPIO ---*/
    }
    dect_gpio_r(1);
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_reset(unsigned int reset, int fastmode) {
    if(reset == 0) {
        /*--- DECT Reset GPIO: auf 1 ---*/
        dect_gpio_r(0);
        msleep(15); /*--- der DECT latcht selber den Reset, deshalb hier warten ---*/
        dect_gpio_rd(0);
    } else {
        /*--- DECT Reset GPIO: auf Output(0) ---*/
        dect_gpio_r(1);
        msleep(10);
        if(fastmode) {
            dectuart_init(115200, 0);
        } else {
            dectuart_init(9600, 0);
        }
    }
}
#define UART_TIMEOUT 500        /* msec - ca. alle 200 - 400 msec wird ein STX emfangen */
#define UART_POLL_TIMEOUT 0     /* msec */
/*--------------------------------------------------------------------------------*\
 * ret = 0: ok
 * flag: Bit0: firstloader
 *       Bit1: starte firstloader im slowmode (9600) / verwende secondloader mit 115200
\*--------------------------------------------------------------------------------*/
static int dect_loader(unsigned char *buf, unsigned int len, unsigned flag) {
    unsigned int try_cnt, try_cnt_local, idx = 0, crc, val, stx_violation = 0, error;
    enum { dect_reset_s, dect_wait_for_stx, dect_wait_for_ack, dect_sendcode} state = dect_reset_s; 
    unsigned int firstloader = flag & 0x1;

    try_cnt = firstloader ? (14 + 2) : (3 + 2);
    do {
        switch(state) {
            case dect_reset_s:
                DBG_TRC("dect_loader144xx(%s): dect_reset try_cnt %d \n", firstloader ? "first" : "second", try_cnt);
                if(firstloader) {
                    int slow = (flag >> 1) & 1;
                    int fastmode = try_cnt > 10 ? !slow : slow;
                    printk("dect_loader: %s-bootmode\n", fastmode ? "fast" : "slow");
                    dect_setinit(fastmode);
                    dect_reset(1, fastmode);
                    dect_reset(0, fastmode);
                } else {
                    int slow = (flag >> 1) & 1;
                    msleep(50);  /*--- wichtige Zwangspause ---*/
                    if(slow) {
                        dectuart_init(115200, 0);
                    } else {
                        dectuart_init(230400, 0);
                    }
                }
                state = dect_wait_for_stx;
                break;
            case dect_wait_for_stx:
                try_cnt--;
                if(try_cnt == 0) {
                    break;
                }
                for(try_cnt_local = 5; try_cnt_local > 0; try_cnt_local--){
                    val =  dectuart_getchar(UART_TIMEOUT);
                    if(val == 0x2) { /*--- STX received ---*/
                        idx   = 0;
                        dectuart_putchar(0x1);    /*--- send SOH ---*/
                        dectuart_putchar(buf[idx++]);
                        dectuart_putchar(buf[idx++]);
                        if(firstloader == 0) {
                            dectuart_putchar(buf[idx++]);
                            dectuart_putchar(buf[idx++]);
                        }
                        if(firstloader == 0) {
                            DBG_TRC("dect_loader144xx: STX received - send SOH and len 0x%02x%02x%02x%02x\n", buf[0], buf[1], buf[2], buf[3]);
                        } else {
                            DBG_TRC("dect_loader144xx: STX received - send SOH and len 0x%02x%02x\n", buf[1], buf[0]);
                        }
                        state         = dect_wait_for_ack;
                        try_cnt_local = 0;
                        break;
                    }
                }
                if(state != dect_wait_for_ack){
                    state = dect_reset_s;
                    DBG_TRC("dect_loader144xx: false answer received '%x'\n", val);
                }
                break;
            case dect_wait_for_ack:
                val =  dectuart_getchar(UART_TIMEOUT);
                switch(val) {
                    case 0x6: /*--- ACK received (length ok) ---*/
                        DBG_TRC("dect_loader144xx: ACK received - send data\n");
                        state = dect_sendcode;
                        break;
                    case 0x2: /*--- STX after SOH -> first ignore ---*/
                        if(stx_violation) {
                            if(try_cnt)try_cnt--;
                        }
                        stx_violation = 1;
                        break;
                    case 0x15:
                        if (firstloader) {
                          DBG_ERR("dect_loader144xx(first): NACK received %x %x -> wait for stx\n", 
                              dectuart_getchar(UART_TIMEOUT), dectuart_getchar(UART_TIMEOUT) );
                        } else {
                          DBG_ERR("dect_loader144xx(first): NACK received 0x%02x%02x%02x%02x -> wait for stx\n", 
                              dectuart_getchar(UART_TIMEOUT), 
                              dectuart_getchar(UART_TIMEOUT),
                              dectuart_getchar(UART_TIMEOUT), 
                              dectuart_getchar(UART_TIMEOUT));
                        }
                        state = dect_wait_for_stx;
                        break;
                    default:
                        if(try_cnt)try_cnt--;
                        DBG_ERR("dect_loader144xx(%s): unknown %x in state dect_wait_for_ack received\n", firstloader ? "first" : "second", val);
                        break;
                    case 0xFFFFFFFF:
                        DBG_ERR("dect_loader144xx(%s): timeout in state dect_wait_for_ack\n", firstloader ? "first" : "second");
                        state = dect_reset_s;
                        break;
                }
                break;
            case dect_sendcode:
                if(idx < (len-1)) {
                    dectuart_putchar(buf[idx++]);
                    if((idx & 0x1FF) == 0) DBG_ERR("*");
                    if ( ! firstloader ) {
                        error = dectuart_getchar(UART_POLL_TIMEOUT);
                        if (error != ( unsigned int )-1) {
                            if ( error == 0x15) {
                                error = dectuart_getchar(UART_TIMEOUT);
                                DBG_ERR("error: %d\n", error );
                            } else {
                                DBG_ERR("error: no error code received\n" );
                            }
                            state = dect_reset_s;
                        }
                    }
                    break;
                }
                DBG_ERR("\n");
                crc = dectuart_getchar(UART_TIMEOUT);
                if(crc == buf[idx]) {
                    dectuart_putchar(0x6);    /*--- send ACK ---*/
                    DBG_TRC("dect_loader144xx(%s): crc ok\n", firstloader ? "first" : "second");
                    return 0;
                } else if (crc == 0x15) {
                    unsigned char err = dectuart_getchar(UART_TIMEOUT);
                    DBG_ERR("dect_loader144xx(%s): NACK, err %u\n", firstloader ? "first" : "second", err);
                    state = dect_reset_s;
                } else {
                    dectuart_putchar(0x15);    /*--- send NACK ---*/
                    DBG_ERR("dect_loader144xx(%s): crc failure (%04x) %x %x\n", firstloader ? "first" : "second", idx, crc, buf[idx]);
                    /*--- state = dect_wait_for_stx; ---*/
                    state = dect_reset_s;
                }
                break;
        }
        if(state != dect_sendcode) {
            schedule();
        }
    } while(try_cnt);
    return 1;
}
/*--------------------------------------------------------------------------------*\
 * dectmode Byte0: Bitmaske: Bit0: Switch to Mastermode (7212)
 *          Byte1: start with slowbootmode
 *          Achtung der Name vom secondloaderfile ist wichtig, da daran das Memorylayout (14441 oder 14448)
 *          fuer den Patch festgemacht wird!
\*--------------------------------------------------------------------------------*/
int dect14488_file_process(char *firstloaderfile, char *secondloaderfile, unsigned int dectmode) {
    unsigned char *buf_first, *buf_second;
    unsigned int first_len, second_len, try_cnt = 10;
    unsigned int patchaddr_segment = (unsigned int) -1;
    char *ptest;
    int ret = -3;
    int second_slow = 0;

    dect_uartcontext(1);
    if(strstr(secondloaderfile, "441")) {
        patchaddr_segment = PATCH_ADDRESS_14441;
    } else if(strstr(secondloaderfile, "488")) {
        patchaddr_segment = PATCH_ADDRESS_14488;
    } else {
        /*--- DBG_ERR("warning: dect144xx_file_process: unsupported memory-layout for patch: '%s'\n", secondloaderfile); ---*/
        /*--- fuer reload ---*/
        patchaddr_segment = PATCH_ADDRESS_14488;
    }
    if(strstr(firstloaderfile, "_slow")) {
        second_slow = 0x2;
    }
    buf_first = ihex2bin(firstloaderfile, FIRSTLOADER_STARTADDRESS, &first_len, 0);
    if(buf_first == NULL) {
        dect_uartcontext(0);
        DBG_ERR("dect144xx_file_process: invalid format of '%s'\n", firstloaderfile);
        return -1;
    }
    buf_second = ihex2bin(secondloaderfile, SECONDLOADER_STARTADDRESS, &second_len, ADDR_RANGE_SEGMENTED);
    if(buf_second == NULL) {
        vfree(buf_first);
        dect_uartcontext(0);
        DBG_ERR("dect144xx_file_process: invalid format of '%s'\n", secondloaderfile);
        return -2;
    }
    ptest = prom_getenv("ptest");
    if((ptest == NULL) || (strstr(ptest, "dect=cal") == NULL)) {
        if(patch_dectfw(buf_second, dectmode & 0xFF, patchaddr_segment)) { 
            DBG_ERR("dect144xx_file_process: error on patch '%s'\n", secondloaderfile);
        }
    }
    for(try_cnt = 0; try_cnt < 3; try_cnt++) {
        int slowmode = ((dectmode >> 8) & 1) << 1;
        if(dect_loader(buf_first, first_len, 1 | slowmode)) {
            DBG_ERR("dect144xx_file_process: error on upload firstloader '%s'\n", firstloaderfile);
            break;
        }
        if(dect_loader(buf_second, second_len, second_slow) == 0) {
            DBG_ERR("dect144xx_file_process: upload of '%s' successfull\n", secondloaderfile);
            ret = 0;
            break;
        } 
    }
    dect_uartcontext(0);
    vfree(buf_first);
    vfree(buf_second);
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * notwendige Ressourcen (Uart/div. GPIO's) fuer DECT belegen
\*--------------------------------------------------------------------------------*/
int dect14488_requestinit(void) {
    if(gRequestDect_ok == 0) {
        /*--- patchen des DECT-Uarts---*/
        if(DECT_UART_INT != (unsigned int)-1) {
#if defined(CONFIG_MIPS)
            piglet_dectressource[0].start = CPHYSADDR((unsigned int)DECT_UART_BASE);
            piglet_dectressource[0].end   = (CPHYSADDR((unsigned int)DECT_UART_BASE)) + HW_UARTREGBASESIZE;
#elif defined(CONFIG_ARCH_PUMA5)
            piglet_dectressource[0].start = IO_VIRT2PHY((unsigned int)DECT_UART_BASE);
            piglet_dectressource[0].end   = (IO_VIRT2PHY((unsigned int)DECT_UART_BASE)) + HW_UARTREGBASESIZE;
#else/*--- #if defined(CONFIG_MIPS) ---*/

            piglet_dectressource[0].start = (unsigned int)DECT_UART_BASE;
            piglet_dectressource[0].end   = ((unsigned int)DECT_UART_BASE) + HW_UARTREGBASESIZE;
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS) ---*/
        }
        /*--- patchen des DECT-Reset-Pins ---*/
        piglet_dectressource[1].start = GPIO_DECTRESET();
        piglet_dectressource[1].end   = GPIO_DECTRESET();

        piglet_dectressource[2].start = GPIO_DECT_RD();
        piglet_dectressource[2].end   = GPIO_DECT_RD();
#ifndef CONFIG_LANTIQ
        {
        unsigned int i;
        for(i = 0; i < sizeof(piglet_dectressource) / sizeof(struct resource); i++) {
            if(piglet_dectressource[i].start != (unsigned int)-1) {
                if(request_resource(i == 0 ? &iomem_resource : &gpio_resource, &piglet_dectressource[i])) {
                    while(i) {
                        i--;
                        if(piglet_dectressource[i].start != (unsigned int)-1) {
                            release_resource(&piglet_dectressource[i]);
                        }
                    }
                    printk(KERN_ERR"[piglet_init]ERROR: piglet-resource %d param %x-%x not available\n", i, (unsigned int)piglet_dectressource[i].start, (unsigned int)piglet_dectressource[i].end);  
                    return 1;
                }
            }
        }
        }
#endif /*--- #ifndef CONFIG_LANTIQ ---*/
        dect_gpioinit();
        gRequestDect_ok = 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dect14488_requestrelease(void) {
    if(gRequestDect_ok) {
        dectuart_exit();
        dect_gpioexit();
#ifndef CONFIG_LANTIQ
        {
        unsigned int i;
        for(i = 0; i < sizeof(piglet_dectressource) / sizeof(struct resource); i++) {
            if(piglet_dectressource[i].start == (unsigned int)-1) {
                continue;
            }
            release_resource(&piglet_dectressource[i]);
        }
        }
#endif /*--- #ifndef CONFIG_LANTIQ ---*/
        gRequestDect_ok = 0;
    }
}
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
