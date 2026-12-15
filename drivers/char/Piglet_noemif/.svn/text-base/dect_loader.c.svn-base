/*--------------------------------------------------------------------------------*\
 * Dect-Loader nur fuer UR8 in Kombination mit 14434
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT)
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/addrspace.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/avm_event.h>
#include <linux/delay.h>
#include <linux/ioport.h>
#include <linux/avm_debug.h>

#include <asm/mach_avm.h>
#include "profile.h"
#include "dect_if.h"

/* #define DBG_TRC(arg...) printk(arg) */
#define DBG_TRC(arg...)
#define DBG_ERR(arg...) printk(arg)

#define MAX_ADRESSSIZE   0x10000
#define MAX_HEXFILESIZE  0x20000
#define FIRSTLOADER_STARTADDRESS    0x8080
#define SECONDLOADER_STARTADDRESS   0x0000

#define ADDR_RANGE_SEGMENTED 0x1

static unsigned int gRequestDect_ok;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource piglet_dectressource[] = {
{
    .name  = "piglet_dectuart(base)",
    .flags = IORESOURCE_IO	| IORESOURCE_BUSY,		 
    .start = 0,
    .end   = 0,
},
{
    .name  = "piglet_dectresetgpio(func)",
    .flags = IORESOURCE_IO,		 
    .start = GPIO_BIT_MII2TD2,
    .end   = GPIO_BIT_MII2TD2
},
{
    .name  = "piglet_dectuartgpio(func)",
    .flags = IORESOURCE_IO,		 
    .start = GPIO_BIT_UARTB_TD,
    .end   = GPIO_BIT_UARTB_RD         	
}
};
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
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void block_handle_end( block_ctrl_t *p_block_ctrl )
{
    if ( NULL == p_block_ctrl->p_dst )
        return ;
    *p_block_ctrl->p_dst = p_block_ctrl->header;
    DBG_TRC("(%d) block_handle_end: end of block  %04x/%04x\n", p_block_ctrl->cnt, 
            p_block_ctrl->header.addr, p_block_ctrl->header.len );
    p_block_ctrl->state = INITIAL; 
    p_block_ctrl->header = ( block_header_t ) { 0, 0 }; 
    /* DBG_TRC("(%d) block_handle_end: PENDING -> INITIAL\n", block_ctrl.cnt ); */
    p_block_ctrl->cnt++;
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
 *  | total_len (word) | 
 *  | block_addr (word) | block_len (word) | block_data ...
 *  | block_addr (word) | block_len (word) | block_data ...
 *  ...
 *  | checksum (byte)
 *
 *  else // dectfw_firstlevel.hex
 *  // Adresslücken im Hexfile werden mit 0 gefüllt übertr., nur ein Block ohne Header, Dest-Adresse ist fix
 *
 *  | total_len (word) | 
 *  | block_data ...
 *  ...
 *  | checksum (byte)
  *
 *
 *  total_len: alle bytes excl. total_len und checksum
 *  checksum: XOR über alle Datenbytes (incl. Block-Header) excl. total_len
 *  
\*--------------------------------------------------------------------------------*/
static unsigned char *ihex2bin(char *file, unsigned int StartAddress, unsigned int *len, unsigned int pflags, unsigned *maxaddr) {
    unsigned char *buffer, *ihexbuf, *ihexstart, *p_binbuf;
    unsigned int ihexlen, data, datalen = 0, total_len = 0, addr = 0, rectype, addr_offset = 0, lastrecord = 0;
    unsigned int last_addr = StartAddress, offset = 0;
    unsigned char checksum = 0, crc;
    enum {linestart, get_datalen, get_addr, get_recordtype, get_data, get_segmentoffset, endofline, hexerror } state;
    block_ctrl_t block_ctrl = { INITIAL, 0, 0, { 0, 0 }, NULL }; 

    if(maxaddr) *maxaddr = last_addr;
    buffer = vmalloc(MAX_ADRESSSIZE + 3);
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
    memset(buffer, 0x0, MAX_ADRESSSIZE + 3);
    p_binbuf = &buffer[2];  /* offset for total length */ 
    state = linestart;
    ihexlen = loadihexfile(file, ihexbuf, MAX_HEXFILESIZE);
    DBG_TRC("ihex2bin: hexlen=%d\n", ihexlen);
    while(ihexlen) {
        /*--- DBG_TRC("ihex2bin: hexlen=%d state=%d '%c'\n", ihexlen, state, *ihexbuf); ---*/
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
                if(datalen == (unsigned int)(-1)) {
                    DBG_ERR("ihex2bin: error %s:%d\n", __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                /* DBG_TRC("ihex2bin: datalen=%d\n", datalen); */
                checksum = datalen;
                state = get_addr;
                break;
            case get_addr:
                addr = valtohex(&ihexbuf, 1 , &ihexlen);
                if(addr == (unsigned int)(-1)) {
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
                    case 5: /*--- Start Linaer-Address-Record ---*/
                    case 3: /*--- StartSegmentrecord ---*/
                    case -1:
                        DBG_ERR("ihex2bin: error unsupported  rectype %d %s:%d\n", rectype, __FILE__, __LINE__);
                        state = hexerror;
                        break;
                    case 1: /*--- letzte record der Uebetragung ---*/
                        lastrecord = 1;
                        state = get_data;
                        if ( pflags & ADDR_RANGE_SEGMENTED )
                            block_handle_end( &block_ctrl );
                        break ;
                    case 0: /*--- record enthaelt daten ---*/
                        state = get_data;
                        if ( pflags & ADDR_RANGE_SEGMENTED )
                        {
                            if ( block_ctrl.state == PENDING )
                            {
                                if ( addr != block_ctrl.next_record_offset )
                                    block_handle_end( &block_ctrl );
                            }
                            if ( block_ctrl.state == INITIAL )
                            {
                                block_ctrl.p_dst = ( block_header_t * ) p_binbuf;
                                p_binbuf += sizeof( block_header_t );
                                block_ctrl.header.addr = addr;
                                block_ctrl.state = PENDING;
                                /* DBG_TRC("(%d) block_handle_data_record: INITIAL -> PENDING \n", block_ctrl.cnt ); */
                            }
                            block_ctrl.header.len += datalen;
                            block_ctrl.next_record_offset = addr + datalen;
                            /* DBG_TRC("block_handle_data_record: %04x %04x %04x\n",  */
                                    /* block_ctrl.cnt, block_ctrl.header.addr, block_ctrl.header.len );  */
                        }
                        total_len += datalen;
                        break;
                    case 2: /*--- erweiterter Segmentadressrecord ---*/
                        if ( pflags & ADDR_RANGE_SEGMENTED )
                            block_handle_end( &block_ctrl );
                        state  = get_segmentoffset;
                        offset = 0;
                        break;
                    case 4: /*--- Erweiterter Linaer-Address-Record ---*/
                        if ( pflags & ADDR_RANGE_SEGMENTED )
                            block_handle_end( &block_ctrl );
                        state = get_segmentoffset;
                        offset = 0x10;
                        break;
                }
                /*--- DBG_TRC("ihex2bin: %02x: %04x :%02x\n", datalen, addr, rectype); ---*/
                checksum += rectype;
                break;
            case get_segmentoffset:
                data = valtohex(&ihexbuf, 1 , &ihexlen);
                if(data == (unsigned int)(-1)) {
                    DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                checksum += data;
                addr_offset &= ~(0xFFFF << offset);
                addr_offset |= data << offset;
                /*--- DBG_TRC("ihex2bin: addr_offset =%d\n", addr_offset); ---*/
                datalen = 0;
                state = get_data;
                break;
            case get_data:
                if(datalen == 0) {  /* new record */ 
                    data = valtohex(&ihexbuf, 0 , &ihexlen);
                    if(data == (unsigned int)(-1)) {
                        DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                        state = hexerror;
                        break;
                    }
                    checksum += data;
                    if(checksum != 0) {
                        DBG_ERR("ihex2bin: checksum error %s:%d\n",  __FILE__, __LINE__);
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
                if(data == (unsigned int)(-1)) {
                    DBG_ERR("ihex2bin: error %s:%d\n",  __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                checksum += data;
                if((addr + addr_offset) < StartAddress) {
                    DBG_ERR("ihex2bin: error addr(%x) < StartAddress(%x) %s:%d\n",  addr + addr_offset, StartAddress, __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                if((addr + addr_offset) > MAX_ADRESSSIZE) {
                    DBG_ERR("ihex2bin: error addr(%x) > %x %s:%d\n",  addr + addr_offset, MAX_ADRESSSIZE, __FILE__, __LINE__);
                    state = hexerror;
                    break;
                }
                *p_binbuf++ = data; 
                addr++;
	        if((addr + addr_offset) > last_addr) {
		    last_addr = (addr + addr_offset);
	        }
                datalen--;
                break;
            case hexerror:
                ihexlen   = 0;
                last_addr = StartAddress;
                break;
        }
    }
    vfree(ihexstart);
    if ( total_len == 0 )
    {
        DBG_ERR("ihex2bin: invalid datalen\n" );
        vfree(buffer);
        return NULL;
    }
    if ( pflags & ADDR_RANGE_SEGMENTED )
        total_len += block_ctrl.cnt * ( 2 * sizeof( unsigned short ));
    crc = calculate_crc(&buffer[2], total_len); 
    DBG_TRC("ihex2bin: block_cnt=%x, total_len=%x crc=%x last_addr=%x\n", block_ctrl.cnt, total_len, crc, last_addr);
    buffer[0] = total_len & 0xFF;
    buffer[1] = total_len >> 8;
    buffer[total_len + 2] = crc;
    *len = total_len + 3;
    if(maxaddr) *maxaddr = last_addr;
    return buffer;
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_init(void) {
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
    unsigned long flags = piglet_lock();
    R->Bits.uart1_unreset = 1;
    hw_gpio->Direction.Bits.uart1_td = GPIO_OUTPUT_PIN, hw_gpio->Enable.Bits.uart1_td = FUNCTION_PIN;
    /*--- rx des DECT-UART auf 0 ziehen um serial zu enablen ---*/
    hw_gpio->Direction.Bits.uart1_rd = GPIO_OUTPUT_PIN, hw_gpio->Enable.Bits.uart1_rd = GPIO_PIN;
    hw_gpio->OutputData.Bits.uart1_rd = 0;
    /*--- DECT Reset GPIO ---*/
    hw_gpio->Direction.Bits.mii2td2 = GPIO_OUTPUT_PIN, hw_gpio->Enable.Bits.mii2td2 = GPIO_PIN;
    /*--- hw_gpio->Direction.Bits.mii2td2 = GPIO_INPUT_PIN, hw_gpio->Enable.Bits.mii2td2 = GPIO_PIN; ---*/
    /*--- hw_gpio->OutputData.Bits.mii2td2 = 0; ---*/
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioreset(unsigned int reset) {
    volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
    if(reset == 0) {
        unsigned long flags = piglet_lock();
        hw_gpio->OutputData.Bits.mii2td2 = 1;
        piglet_unlock(flags);
        msleep(15); /*--- der DECT latcht selber den Reset, deshalb hier warten ---*/
        /*--- rx UART Functionpin ---*/
        flags = piglet_lock();
        hw_gpio->Enable.Bits.uart1_rd = FUNCTION_PIN;
        piglet_unlock(flags);
    } else {
        unsigned long flags = piglet_lock();
        hw_gpio->OutputData.Bits.mii2td2 = 0; /*--- DECT-Reset ---*/
        piglet_unlock(flags);
        msleep(10);
        dectuart_init(9600, 0);
    }
}
#define UART_TIMEOUT 500        /* msec - ca. alle 200-400 msec wird ein SOF emfangen */
#define UART_POLL_TIMEOUT 0     /* msec */
/*--------------------------------------------------------------------------------*\
 * ret = 0: ok
\*--------------------------------------------------------------------------------*/
static int dect_loader(unsigned char *buf, unsigned int len, unsigned firstloader) {
    unsigned int try_cnt, try_cnt_local, idx = 0, crc, val, stx_violation = 0, error;
    enum { dect_reset_s, dect_wait_for_stx, dect_wait_for_ack, dect_sendcode} state = dect_reset_s; 
    
    try_cnt = firstloader ? (10 + 2) : (3 + 2);
    do {
        switch(state) {
            case dect_reset_s:
                DBG_TRC("dect_loader(%s): dect_reset try_cnt %d \n", firstloader ? "first" : "second", try_cnt);
                if(firstloader) {
                    dect_init();
                    dect_gpioreset(1);
                    dect_gpioreset(0);
                } else {
                    msleep(50);  /*--- wichtige Zwangspause ---*/
                    dectuart_init(115200, 0);
                }
                state = dect_wait_for_stx;
                break;
            case dect_wait_for_stx:
                try_cnt--;
                if(try_cnt == 0) {
                    break;
                }
                val =  dectuart_getchar(UART_TIMEOUT);
                for(try_cnt_local = 5; try_cnt_local > 0; try_cnt_local--){
                    val =  dectuart_getchar(UART_TIMEOUT);
                    if(val == 0x2) { /*--- STX received ---*/
                        idx   = 0;
                        dectuart_putchar(0x1);    /*--- send SOH ---*/
                        dectuart_putchar(buf[idx++]);
                        dectuart_putchar(buf[idx++]);
                        DBG_TRC("dect_loader: STX received - send SOH and len %x %x\n", buf[0], buf[1]);
                        state = dect_wait_for_ack;
                        try_cnt_local = 0;
                        break;
                    }
                }
                if(state != dect_wait_for_ack){
                    state = dect_reset_s;
                    DBG_TRC("dect_loader: false answer received '%x'\n", val);
                }
                /*--- DBG_TRC("dect_loader: false answer received '%x'\n", val); ---*/
                break;
            case dect_wait_for_ack:
                val =  dectuart_getchar(UART_TIMEOUT);
                switch(val) {
                    case 0x6: /*--- ACK received (length ok) ---*/
                        DBG_TRC("dect_loader: ACK received - send data\n");
                        state = dect_sendcode; 
                        break;
                    case 0x2: /*--- STX after SOH -> first ignore ---*/
                        if(stx_violation) {
                            if(try_cnt)try_cnt--;
                        }
                        stx_violation = 1;
                        break;
                    case 0x15:
                        DBG_ERR("dect_loader(%s): NACK received %x %x -> wait for stx\n", firstloader ? "first" : "second", dectuart_getchar(UART_TIMEOUT), dectuart_getchar(UART_TIMEOUT) );
                        state = dect_wait_for_stx;
                        break;
                    default:
                        if(try_cnt)try_cnt--;
                        DBG_ERR("dect_loader(%s): unknown %x in state dect_wait_for_ack received\n", firstloader ? "first" : "second", val);
                        break;
                    case 0xFFFFFFFF:
                        DBG_ERR("dect_loader(%s): timeout in state dect_wait_for_ack\n", firstloader ? "first" : "second");
                        state = dect_reset_s;
                        break;
                }
                break;
            case dect_sendcode:
                if(idx < (len-1)) {
                    dectuart_putchar(buf[idx++]);
                    if((idx & 0x1FF) == 0) DBG_ERR("*");
                    if (! firstloader) {
                        error = dectuart_getchar(UART_POLL_TIMEOUT);
                        if (( unsigned int ) -1 != error) {
                            if ( 0x15 == error ) {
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
                    DBG_TRC("dect_loader(%s): crc ok\n", firstloader ? "first" : "second");
                    dectuart_putchar(0x6);    /*--- send ACK ---*/
                    return 0;
                } else {
                    DBG_ERR("dect_loader(%s): crc failure (%04x) %x %x\n", 
                            firstloader ? "first" : "second", idx, crc, buf[idx]);
                    dectuart_putchar(0x15);    /*--- send NACK ---*/
                    /*--- state = dect_wait_for_stx; ---*/
                    state = dect_reset_s;
                }
                break;
        }
    } while(try_cnt);
    return 1;
}
/*--------------------------------------------------------------------------------*\
 * Definiert: 
 *            Adresse 0: Patchaddress (32 Bit)
 *            Adresse 4: MaxPatchlen (16 Bit)
 * MaxPatchlen anschliessend mit tatsächlich gepatchten Werten beschreiben
\*--------------------------------------------------------------------------------*/
static int patch_dectfw(unsigned char *buf, unsigned int maxaddr) {
    static unsigned char dect_patchbuffer[128 + sizeof(struct wlan_dect_config)];
    struct wlan_dect_config *dect_config;
    unsigned short datalen     = (buf[1] << 8)  | (buf[0] << 0);
    unsigned int patchaddress  = (buf[5+4] << 24) | (buf[4+4] << 16) | (buf[3+4] << 8) | (buf[2+4] << 0);
    unsigned short maxpatchlen = (buf[7+4] << 8)  | (buf[6+4] << 0);
    unsigned int val;
    unsigned int patchedlen = 0;
    unsigned char crc;
    block_header_t *p_header = ( block_header_t * ) &buf[2], *p_header_next;
    unsigned char *p_patch_buf;
    unsigned int block_no = 0;

    val = get_wlan_dect_config(DECT, dect_patchbuffer, sizeof(dect_patchbuffer));
    if(val) {
        DBG_ERR("patch_dectfw: can't get patch error %d\n", val);
        crc = calculate_crc(&buf[2], datalen);
        buf[2+datalen] = crc;
        return -2;
    }
    dect_config =  (struct wlan_dect_config *)dect_patchbuffer;
    DBG_ERR("patch_dectfw: patch_adress: %x max_len: %d with Version %d Len: %d\n", patchaddress, maxpatchlen, dect_config->Version, dect_config->Len);
    patchedlen = dect_config->Len > maxpatchlen  ? maxpatchlen : dect_config->Len;
    if(patchaddress + patchedlen > maxaddr) {
        DBG_ERR("patch_dectfw:  invalid address for patchbuffer %x\n", patchaddress);
        return -3;
    }
    DBG_ERR("patch_dectfw: %p, datalen = %u, \n", buf, datalen );
    /* find patchaddr in buffer */ 
    p_header_next = ( block_header_t * ) (( unsigned char * ) p_header + sizeof( block_header_t ) + p_header->len );
    if ( p_header_next >= ( block_header_t * )(( unsigned int ) &buf[2] + datalen )) /* just one block */ 
        p_header_next = NULL;
    while ( 1 )
    {  /* find block wich contains the patchaddr. */ 
        if ( p_header->addr <= patchaddress && ( p_header_next == NULL || p_header_next->addr > patchaddress ))
        {  /* is in current block */ 
            if ( patchaddress > ( p_header->addr + p_header->len ))
            {
                DBG_ERR("patch_dectfw: error, patchaddress (0x%04x) exceeds block range -> not handled, \n", patchaddress );
                return -4;
            }
            /* patching */ 
            p_patch_buf = ( unsigned char * )(( unsigned char * ) p_header + 
                    sizeof( block_header_t ) + 
                    ( patchaddress - p_header->addr ));
            DBG_TRC("patch_dectfw: patched data before [%*B]\n", patchedlen, p_patch_buf ); 
            DBG_TRC("patch_dectfw: patched data [%*B]\n", patchedlen, &dect_patchbuffer[sizeof(struct wlan_dect_config)] ); 
            memcpy( p_patch_buf, &dect_patchbuffer[sizeof(struct wlan_dect_config)], patchedlen );
            DBG_TRC("patch_dectfw: patched %d bytes in block %d at addr: 0x%04x (0x%04x)\n", 
                    patchedlen, block_no, patchaddress, p_patch_buf - buf );
            break;
        }
        /* get next block */ 
        if ( p_header_next == NULL )
        {   /* last block done */ 
            DBG_ERR("patch_dectfw: error, patchaddress (0x%04x) not found, \n", patchaddress );
            return -4;
        }
        p_header = p_header_next;
        p_header_next = ( block_header_t * ) (( unsigned char * ) p_header + sizeof( block_header_t ) + p_header->len );
        if ( p_header_next >= ( block_header_t * )(( unsigned int ) &buf[2] + datalen )) /* just one block */ 
            p_header_next = NULL;
        block_no++;
    }
    buf[7+4] = patchedlen >> 8, buf[6+4] = (unsigned char)patchedlen; /*--- Anzahl der gepatchen Werte ---*/
    crc = calculate_crc(&buf[2], datalen); 
    buf[2+datalen] = crc;
    return 0;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int dect_file_process(char *firstloaderfile, char *secondloaderfile, unsigned int dummy __attribute__((unused))) {
    unsigned char *buf_first, *buf_second;
    unsigned int first_len, second_len, try_cnt = 10, max_addr;
    char *ptest;
    int ret = -3;
    buf_first = ihex2bin(firstloaderfile, FIRSTLOADER_STARTADDRESS, &first_len, 0, NULL);
    if(buf_first == NULL) {
        DBG_ERR("dect_file_process: invalid format of '%s'\n", firstloaderfile);
        return -1;
    }
    buf_second = ihex2bin(secondloaderfile, SECONDLOADER_STARTADDRESS, &second_len, ADDR_RANGE_SEGMENTED, &max_addr);
    if(buf_second == NULL) {
        vfree(buf_first);
        DBG_ERR("dect_file_process: invalid format of '%s'\n", secondloaderfile);
        return -2;
    }
    ptest = prom_getenv("ptest");
    if((ptest == NULL) || (strstr(ptest, "dect=cal") == NULL)) {
        if(patch_dectfw(buf_second, max_addr)) { 
            DBG_ERR("dect_file_process: error on patch '%s'\n", secondloaderfile);
        }
    }
    for(try_cnt = 0; try_cnt < 3; try_cnt++) {
        if(dect_loader(buf_first, first_len, 1)) {
            DBG_ERR("dect_file_process: error on upload firstloader '%s'\n", firstloaderfile);
            break;
        }
        if(dect_loader(buf_second, second_len, 0) == 0) {
            DBG_ERR("dect_file_process: upload of '%s' successfull\n", secondloaderfile);
            ret = 0;
            break;
        } 
    }
    vfree(buf_first);
    vfree(buf_second);
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int dect_requestinit(void) {
    unsigned int i;
    if(gRequestDect_ok == 0) {
        piglet_dectressource[0].start = CPHYSADDR((unsigned int)DECT_UART_BASE);
        piglet_dectressource[0].end   = CPHYSADDR((unsigned int)DECT_UART_BASE) + sizeof(struct _hw_uart);
        for(i = 0; i < sizeof(piglet_dectressource) / sizeof(struct resource); i++) {
            if(request_resource(i == 0 ? &iomem_resource : &gpio_resource, &piglet_dectressource[i])) {
                while(i) release_resource(&piglet_dectressource[--i]);
                printk(KERN_ERR"[piglet_init]ERROR: piglet-resource %d gpio %u-%u not available\n", i, (unsigned int)piglet_dectressource[i].start, (unsigned int)piglet_dectressource[i].end);  
                return 1;
            }
        }
        gRequestDect_ok = 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dect_requestrelease(void) {
    unsigned int i;
    if(gRequestDect_ok) {
        dectuart_exit();
        for(i = 0; i < sizeof(piglet_dectressource) / sizeof(struct resource); i++) {
            release_resource(&piglet_dectressource[i]);
        }
        gRequestDect_ok = 0;
    }
}
#endif/*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT) ---*/


