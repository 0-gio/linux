#ifndef _SERIAL_H_
#define _SERIAL_H_

#if defined (SC14488)
#define AVM_MAX_SERIAL_RINGBUF (1<<12)
#elif defined (SC14441)
#define AVM_MAX_SERIAL_RINGBUF (1<<9)
#else
#define AVM_MAX_SERIAL_RINGBUF (1<<8)
#endif

typedef enum {
  SERIAL_9600,
  SERIAL_19200,
  SERIAL_57600,
  SERIAL_115200 
} serial_bitrate_t;

void SerialInit (serial_bitrate_t BitRate);
void SerialHandler (void);
void SerialPutChar (uint8 Char);
void SerialPutString (const char *String, ...);
uint8 SerialIsEmpty (void);

void serial_printf( const char *format, ... );
/* void dbg_dump_buf( const char *header, uint8 *p_buf, uint16 len ); */
/* int print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len ); */
 
#ifdef DEBUG
#define PRINTF serial_printf
#else
#define PRINTF( ... )
#endif

#if defined(AVM_STUB_DEBUG)

#define DUMP_MAIL( text, p_mail, len ) PRINTF( text "[%*B]\n", len, p_mail )
#define DUMP_BUF( text, p_buf, len ) PRINTF( text "[%*B]\n", len, p_buf )
/* #define dbg_dump_mail(a,b,c)  PRINTF( a "[%*B]\n",c,b ) */

#else 

#define DUMP_MAIL( text, p_mail, len )
#define DUMP_BUF( text, p_mail, len )
#define dbg_dump_mail(a,b,c)

#endif

#endif
