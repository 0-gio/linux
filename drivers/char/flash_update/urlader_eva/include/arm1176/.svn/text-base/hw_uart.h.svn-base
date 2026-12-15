/*------------------------------------------------------------------------------------------*\
 *
 *  $Id: hw_uart.h 1.2 2004/03/29 13:24:07Z mpommerenke Exp $
 *
 *  $Log: hw_uart.h $
 *  Revision 1.2  2004/03/29 13:24:07Z  mpommerenke
 *  Revision 1.1  2004/01/29 12:29:24Z  mpommerenke
 *  Initial revision
 *
\*------------------------------------------------------------------------------------------*/
#ifndef _hw_uart_h_
#define _hw_uart_h_

/*--- fifo Control Register ---*/
#define FCR_FIFO_EN         (1<<0)		/* Fifo enable */
#define FCR_RXCLR           (1<<1)		/* Receiver soft reset */
#define FCR_TXCLR           (1<<2)		/* Transmitter soft reset */
#define DMA_MODE            (1<<3)

/*--- line Control Register ---*/
#define LCR_WLS_MSK	        0x03		/* character length slect mask */
#define LCR_WLS_5	        0		            /* 5 bit character length */
#define LCR_WLS_6	        (1<<0) 		        /* 6 bit character length */
#define LCR_WLS_7	        (1<<1)		        /* 7 bit character length */
#define LCR_WLS_8	        ((1<<0)+(1<<1))		/* 8 bit character length */
#define LCR_STB		        (1<<2)		/* Number of stop Bits, off = 1, on = 1.5 or 2) */
#define LCR_PEN		        (1<<3)		/* Parity eneble */
#define LCR_EPS		        (1<<4)		/* Even Parity Select */
#define LCR_STKP	        (1<<5)		/* Stick Parity */
#define LCR_SBRK	        (1<<6)		/* Set Break */
#define LCR_BKSE	        (1<<7)		/* Bank select enable */

/*--- modem Control Register ---*/
#define MCR_DTR             (1<<0)      /*--- no used ---*/ 
#define MCR_RTS             (1<<1)      /*--- rts/cts Control enable ---*/
#define MCR_LOOP            (1<<4)      /*--- loop-back-mode enable ---*/
#define MCR_AFE             (1<<5)      /*--- Autoflow enable ---*/

/*--- line Status Register ---*/
#define LSR_DR		        (1<<0)		/* Data ready */
#define LSR_OE		        (1<<1)		/* Overrun */
#define LSR_PE		        (1<<2)		/* Parity error */
#define LSR_FE		        (1<<3)		/* Framing error */
#define LSR_BI		        (1<<4)		/* Break */
#define LSR_THRE	        (1<<5)		/* Xmit holding register empty */
#define LSR_TEMT	        (1<<6)		/* Xmitter empty */
#define LSR_ERR		        (1<<7)		/* Error */

#define MODE_X_DIV 16

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef EB
#define BEO 3
#else
#define BEO 0
#endif

struct _hw_uart {
    union _hw_data {
        struct _hw_rx_data {
#ifdef LITTLE_ENDIAN
            volatile unsigned int data : 8;
            unsigned int reserved : 24;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 24;
            volatile unsigned int data : 8;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } rx;
        struct _hw_tx_data {
#ifdef LITTLE_ENDIAN
            volatile unsigned int data : 8;
            unsigned int reserved : 24;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 24;
            volatile unsigned int data : 8;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } tx;
        volatile unsigned int Register;
    } data;
    union _hw_ie {
        struct __hw_ie {
#ifdef LITTLE_ENDIAN
            volatile unsigned int erbi : 1;  /*--- rx data avail ---*/
            volatile unsigned int etbei : 1;  /*--- transmitter holöding register empty ---*/
            volatile unsigned int elsi : 1;  /*--- line status interrupt ---*/
            volatile unsigned int eddsi : 1;  /*--- modem status interrupt ---*/
            volatile unsigned int reserved : 4;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 28;
            volatile unsigned int eddsi : 1;  /*--- modem status interrupt ---*/
            volatile unsigned int elsi : 1;  /*--- line status interrupt ---*/
            volatile unsigned int etbei : 1;  /*--- transmitter holöding register empty ---*/
            volatile unsigned int erbi : 1;  /*--- rx data avail ---*/
#endif /*--- #ifdef IG_ENDIAN ---*/
        } Bits;
        volatile unsigned int Register;
    } ie;
    union _hw_iir_fcr {
        struct _hw_fcr {    /*--- write only ---*/
#ifdef LITTLE_ENDIAN
            volatile unsigned int fen : 1;  /*--- enable Fifo ---*/
            volatile unsigned int rxrst : 1;  /*--- reset rx ---*/
            volatile unsigned int txrst : 1; /*--- reset tx ---*/
            volatile unsigned int dmam : 1;  /*--- dma mode ---*/
            volatile int reserved1      : 2;
            volatile unsigned int rxtrg : 2; /*--- rx trigger level for fifo ---*/
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 24;
            volatile unsigned int rxtrg : 2; /*--- rx trigger level for fifo ---*/
            volatile int reserved1      : 2;
            volatile unsigned int dmam  : 1;  /*--- dma mode ---*/
            volatile unsigned int txrst : 1; /*--- reset tx ---*/
            volatile unsigned int rxrst : 1;  /*--- reset rx ---*/
            volatile unsigned int fen   : 1;  /*--- enable Fifo ---*/
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits_fcr;
        struct _hw_iir {    /*--- read only ---*/
#ifdef LITTLE_ENDIAN
            volatile unsigned int no_int : 1;  /*--- no interrupt pending ---*/
            volatile unsigned int int_id : 4;
            volatile unsigned int reserved : 2;
            volatile unsigned int fifo_en : 1;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved2 : 24;
            volatile unsigned int c : 2;
            volatile unsigned int reserved : 2;
            volatile unsigned int int_id : 3;
            volatile unsigned int no_int : 1;  /*--- no interrupt pending ---*/
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits_iir;
        volatile unsigned int Register;
    } iir_fcr;
    union _hw_lc {
        struct __hw_lc {
#ifdef LITTLE_ENDIAN
            volatile unsigned int ws : 2;
            volatile unsigned int stb : 1;
            volatile unsigned int pen : 1;
            volatile unsigned int eps : 1;
            volatile unsigned int spb : 1;
            volatile unsigned int bcb : 1;
            volatile unsigned int dlab : 1;
            unsigned int reserved : 24;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 24;
            volatile unsigned int dlab : 1;
            volatile unsigned int bcb : 1;
            volatile unsigned int spb : 1;
            volatile unsigned int eps : 1;
            volatile unsigned int pen : 1;
            volatile unsigned int stb : 1;
            volatile unsigned int ws : 2;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits;
        volatile unsigned int Register;
    } lc;
    union _hw_mc {
        struct __hw_mc {
#ifdef LITTLE_ENDIAN
            volatile unsigned int dtr : 1;
            volatile unsigned int rts : 1;
            volatile unsigned int out1 : 1;
            volatile unsigned int out2 : 1;
            volatile unsigned int loop : 1;
            volatile unsigned int afe : 1;
            volatile unsigned int reserved : 2;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved : 26;
            volatile unsigned int afe : 1;
            volatile unsigned int loop : 1;
            volatile unsigned int out2 : 1;
            volatile unsigned int out1 : 1;
            volatile unsigned int rts : 1;
            volatile unsigned int dtr : 1;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits;
        volatile unsigned int Register;
        volatile unsigned int data : 8;
        unsigned int reserved : 24;
    } mc;
/* LSR status */
#define SIO_LS_RX            0x01    /* Character ready             */
#define SIO_LS_OE            0x02    /* RX-ERROR: Overrun           */
#define SIO_LS_PE            0x04    /* RX-ERROR: Parity            */
#define SIO_LS_FE            0x08    /* RX-ERROR: Framing (stop bit)*/
#define SIO_LS_BI            0x10    /* 'BREAK' detected            */
#define SIO_LS_TE            0x20    /* Transmit Holding empty      */
#define SIO_LS_TI            0x40    /* Transmitter empty (IDLE)    */
#define SIO_LS_FIFOERR       0x80    /* RX-ERROR: FIFO              */
    union __hw_ls {
        struct _hw_ls {
#ifdef LITTLE_ENDIAN
            volatile unsigned int rx : 1;
            volatile unsigned int oe : 1;
            volatile unsigned int pe : 1;
            volatile unsigned int fe : 1;
            volatile unsigned int bi : 1;
            volatile unsigned int thre : 1;
            volatile unsigned int temt : 1;
            volatile unsigned int rxfifoe : 1;
            volatile unsigned int reserved : 24;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            volatile unsigned int reserved : 24;
            volatile unsigned int rxfifoe : 1;
            volatile unsigned int temt : 1;
            volatile unsigned int thre : 1;
            volatile unsigned int bi : 1;
            volatile unsigned int fe : 1;
            volatile unsigned int pe : 1;
            volatile unsigned int oe : 1;
            volatile unsigned int rx : 1;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits;
        volatile unsigned int Register;
    } ls;
/* MSR status */
#define SIO_MS_CTS           0x10    /* Clear to send               */
#define SIO_MS_DSR           0x20    /* Data Set Ready              */
#define SIO_MS_RI            0x40    /* Ring Indicator              */
#define SIO_MS_DCD           0x80    /* Data carrier detect         */
    union __hw_ms {
        struct _hw_ms {
#ifdef LITTLE_ENDIAN
            unsigned int reserved : 4;
            volatile unsigned int cts : 1;
            volatile unsigned int dsr : 1;
            volatile unsigned int ri : 1;
            volatile unsigned int dcd : 1;
            unsigned int reserved2 : 24;
#endif /*--- #ifdef LITTLE_ENDIAN ---*/
#ifdef BIG_ENDIAN
            unsigned int reserved2 : 28;
            volatile unsigned int dcd : 1;
            volatile unsigned int ri : 1;
            volatile unsigned int dsr : 1;
            volatile unsigned int cts : 1;
#endif /*--- #ifdef BIG_ENDIAN ---*/
        } Bits;
        volatile unsigned int Register;
    } ms;
};




#endif /*--- #ifndef _hw_uart_h_ ---*/
