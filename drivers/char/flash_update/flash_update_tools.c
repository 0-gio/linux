#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

#include <linux/fs.h>
#include <linux/file.h>

#include <linux/env.h>
#include "flash_update.h"
#include "srloader.h"
#include "crc32-8.h"
#include "cksum.h"

#ifndef NDEBUG
#define DBG(args...)        DebugPrintf(args)
#else
#define DBG(args...)        /*--- DebugPrintf(args) ---*/
#endif

extern void DebugPrintf(const char * fmt, ...);
extern unsigned int myatox(char *str, unsigned int *num);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dump_parameter(struct _flash_update_parameter_ *p) {

    DebugPrintf("[flash_update] file %s address 0x%x len %d", p->file, p->address, p->len);
    if (p->crc)
        DebugPrintf(" crc 0x%x\n", p->crc);
    else
        DebugPrintf("\n");

    return;
}

/*------------------------------------------------------------------------------------------*\
 * der Name des Updatefiles muss mit urlader. anfangen sonst wird es nicht akzeptiert
\*------------------------------------------------------------------------------------------*/
enum sort test_for_urlader(char *filename) {

    char *urlader_version;

    if (strstr(filename, "urlader.")) {
        urlader_version = prom_getenv("bootloaderVersion");
        if (urlader_version) {
            if (!strcmp(urlader_version, "0.18.01")) {
                return urlader_adam2;
            } else if ((urlader_version[0] == '1') && (urlader_version[1] == '.')) {
                return urlader_eva;
            }
        }
    }
    return firmware;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int detect_hardware(void) {

    char buffer[64];
    char *q;
    char *p = prom_getenv("HWRevision");
    int  HWRevision;

    buffer[0] = 0;
    q = buffer;

    if (p) {
        strcat(buffer, p);
        while (*q) {
            if (*q == '.')
                *q = 0;
            q++;
        }
        if (!myatox(buffer, &HWRevision)) {
            DebugPrintf("[flash_update] ERROR no HWRevision %s\n", buffer);
            return 0;
        }
        return HWRevision;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * das Dummyfile hat folgende Form:
 * Kennung beliebige Zeichen Kennung
 * in der Kennung steht die Gesamtlänge des Files - die muss mit der ermittelten Filelänge 
 * übereinstimmen
 * wir müssen byteweise suchen! die Kennung muss nicht aligned sein
\*------------------------------------------------------------------------------------------*/
unsigned int search_dsp_kennung(unsigned char *filebuffer, unsigned int len, unsigned char **start, unsigned char **end) {

    /*--- so sieht die Kennung aus -> '\xab\xcd\xef[DSL-3234234]\x01\x23\x45' ---*/
    char   *Kennung_start = "\xab\xcd\xef[DSL-";      
    char   *Kennung_end   = "]\x01\x23\x45";
    unsigned char *pbuffer_start = filebuffer;
    unsigned char *pbuffer_end = filebuffer + len;
    unsigned char *start_tmp, *end_tmp;
    unsigned int dummyfilelen;
    char    buffer[32];

    memset(buffer, 0, sizeof(buffer));

    while(pbuffer_start < pbuffer_end) {
        if (!memcmp(pbuffer_start, Kennung_start, strlen(Kennung_start))) {
            /*--- wir haben die Start-Kennung des Dummyfiles gefunden und suchen jetzt die Länge des Files ---*/
            DBG("[patch_dspfw] found Start-Kennung strlen(Kennung) %d\n", strlen(Kennung_start));
            *start = pbuffer_start;
            start_tmp = pbuffer_start + strlen(Kennung_start);
            while ((pbuffer_start - start_tmp) < 32) {
                if (!memcmp(pbuffer_start, Kennung_end, strlen(Kennung_end))) {
                    /*--- wir haben auch die End-Kennung gefunden ---*/
                    end_tmp = pbuffer_start;
                    *end = pbuffer_start + strlen(Kennung_end);
                    memcpy(buffer, start_tmp, end_tmp - start_tmp);
                    DBG("[patch_dspfw] Kennung found %s\n", buffer);
                    if (!myatox(buffer, &dummyfilelen)) {
                        DebugPrintf("[patch_dspfw] ERROR no filelength found %s\n", buffer);
                        return 0;
                    }
                    return dummyfilelen;
                }
                pbuffer_start++;
            }
            break;
        }
        pbuffer_start++;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wir wollen in die "neue" FW die "alte" dsp-firmware kopieren
 * 1. "alte" dsp-firmware öffenen, länge feststellen
 * 2. platzhalter in "neuer" FW suchen, länge feststellen
 * 3. umkopieren... fertig
\*------------------------------------------------------------------------------------------*/
#include <linux/mman.h>
int patch_dspfw(struct _flash_update_parameter_ *parameter) {

    char            *filename = "/var/firmware-dsl.bin";
    struct file     *fp = 0;
    unsigned int    dspfilelen, dummy_filelen[2], bytesRead;
    unsigned char   *found_start = 0, *found_end = 0, *dummy;

    /*--- zuerst das DSP-File öffnen ---*/
    DBG("[dspfw] dspfile %s\n", filename);
    fp = filp_open( filename, O_RDONLY, FMODE_READ);
    if(IS_ERR(fp)) {
        DebugPrintf("[dspfw] ERROR: Could not open file %s\n", filename);
        goto open_error;
    }

    if (fp->f_op->read == NULL) {   /*--- Lesezugriff auf File(system) erlaubt? ---*/
        DebugPrintf("[dspfw] ERROR: Could not read file %s\n", filename);
        goto read_error;
    }

    dspfilelen = fp->f_dentry->d_inode->i_size;
    DBG("[dspfw] filelen %d 0x%x\n", dspfilelen, parameter->filebuffer);

    /*--- das Dummyfile in der FW suchen ---*/
    dummy_filelen[0] = search_dsp_kennung(parameter->filebuffer, parameter->filelen, &found_start, &dummy);
    if (dummy_filelen[0]) {
        /*--- wir suchen dann noch die 2. Kennung am Ende des Dummyfiles ---*/
        dummy_filelen[1] = search_dsp_kennung(dummy, dummy_filelen[0], &dummy, &found_end);
    }
        
    if ( !dummy_filelen[0] || (dummy_filelen[0] != dummy_filelen[1]) || (dummy_filelen[0] != (found_end - found_start))) {
        DebugPrintf("[dspfw] ERROR filelength not equal filelen[0] %d filelen[1] %d filelen %d\n", 
                dummy_filelen[0], dummy_filelen[1], found_end - found_start);
        goto read_error;
    }

    DBG("[dspfw] found_start 0x%x found_end 0x%x len %d\n", found_start, found_end, found_end - found_start);

    if (dummy_filelen[0] < (dspfilelen + 16)) {
        DebugPrintf("[dspfw] ERROR file too small dspfw %d file %d\n", dspfilelen + 16, dummy_filelen[0]);
        goto read_error;
    }

    /*--- soweit so gut, wir haben alles, zuerst wird die Länge der alten DSL-Firmware in die "neue" geschrieben ---*/
    memset(found_start, 0, 16);         /*--- die ersten 16 Bytes zeigen die orginale Länge des DSP-Files ---*/
    sprintf(found_start, "%d", dspfilelen);
    fp->f_pos = 0;
    bytesRead = fp->f_op->read(fp, found_start + 16, dspfilelen, &fp->f_pos);
    if (bytesRead != dspfilelen) {
        DebugPrintf("[dspfw] ERROR read dspfw %d\n", bytesRead);
        goto read_error;
    }

    /*--- zu guter Letzt muss die CRC neu berechnet werden ---*/
    if (parameter->crc) {
        parameter->crc = cs_calc_start();
        parameter->crc = cs_calc_buf_sum(parameter->crc, parameter->filebuffer, parameter->filelen);
        parameter->crc = cs_calc_finish(parameter->crc, parameter->filelen);      /*--- die CRC-Berechnung abschließen ---*/
    }
 
    return 0;

read_error:
    if (!IS_ERR(fp))
        fput(fp);   /*--- Datei schließen ---*/
open_error:
    return -1;

}

/*------------------------------------------------------------------------------------------*\
 * ACHTUNG: dieser code funktioniert nicht mit squasfs V3
 * die AVM-Version würde geändert svn - r28
\*------------------------------------------------------------------------------------------*/
extern unsigned int get32(unsigned char *p);
int calculate_crc(unsigned char *start_address, unsigned int size) {

    unsigned int kernel_len; 
    unsigned int *filesystem_start, *filesystem_end, filesystem_len;
    unsigned char buffer[2*sizeof(unsigned int *)];
    unsigned int *p = (unsigned int *)buffer;
    unsigned int crc32;

    init_crc32();
    if (get32((unsigned char *)(start_address + sizeof(unsigned int))) != (-1)) {
        kernel_len = get32((unsigned char *)(start_address + sizeof(unsigned int)));
        kernel_len = ((kernel_len + 3)>>2)<<2;      /*--- align ---*/
        DBG("[make_checksum] kernel_len 0x%x\n",kernel_len);

        filesystem_start = (unsigned int *)(start_address + kernel_len + (2*3*sizeof(unsigned int)));
        filesystem_end   = (unsigned int *)(start_address + size);      /*--- Ende des mtd1 ---*/

        DBG("[make_checksum] kernel_end 0x%x max_filesystem_end 0x%x\n",filesystem_start, filesystem_end);
        while ((*filesystem_start != SQUASHFS_MAGIC) && (filesystem_start < filesystem_end))              
            filesystem_start++;                                         /*--- auf der Suche nach dem Squashfs ---*/

        filesystem_len = *(filesystem_start + 2);   /*--- entspricht bytes_used aus struct squashfs_super_block ---*/

        if ((*filesystem_start != SQUASHFS_MAGIC) || !filesystem_len) {
            DebugPrintf("[make_checksum] no filesystem_len found\n");
            return 1;
        }
    
        DBG("[make_checksum] filesystem_start 0x%x len 0x%x\n", filesystem_start, filesystem_len);
        crc32 = crc32_check((unsigned char *)filesystem_start, (unsigned char *)filesystem_start+filesystem_len);
        DBG("[make_checksum] crc32 0x%x\n", crc32);

        *p++ = CRC32_MAGIC_NUMBER;
        *p   = crc32;
        DBG("[make_checksum] 0x%x\n", (filesystem_start - 2));
        memcpy((unsigned char *)(filesystem_start - 2), buffer, 2*sizeof(unsigned int *));
        return 0;
    }
    return 1;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int make_firmware_crc(struct _flash_update_parameter_ *parameter) {

    return calculate_crc(parameter->filebuffer, parameter->filelen);

}

