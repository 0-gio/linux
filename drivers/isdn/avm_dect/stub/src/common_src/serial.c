#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>
#include <interrup.h>
#include <serial.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <icclbutl.h>  /* formated write */ 
// Kernel
#include <kernel.h>
#include <serial.h>

#ifdef AVM_STUB_DEBUG

/****************************************************************************
*                              Macro definitions
****************************************************************************/

#define UART_GetByte()      ((uint8)P0_UART_RX_REG)
#define UART_PutByte(x)     {P0_UART_TX_REG = (uint8)x;}
#define UART_ClearTxInt()   {P0_CLEAR_TX_INT_REG = 0xff;}
#define UART_ClearRxInt()   {P0_CLEAR_RX_INT_REG = 0xff;}
#define UART_IsTxInt()      ( UART_TX_INTERRUPT &  P0_UART_CTRL_REG )
#define UART_IsRxInt()      ( UART_RX_INTERRUPT &  P0_UART_CTRL_REG )
#define UART_EnableRx()     {ENABLE_UART_RX;}
#define UART_DisableRx()    {DISABLE_UART_RX;}
#define UART_EnableTx()     {P0_UART_CTRL_REG |= UART_TX_ENABLE;}
#define UART_DisableTx()    {DISABLE_UART_TX;}


static uint16 Size = AVM_MAX_SERIAL_RINGBUF;
static uint16 ReadIndex, WriteIndex;
/* 1 Byte Ueberlauf fuer Ausgaben aus parallelen Int-Handlern */
#if defined(CODE_OVERLAY)
#pragma dataseg=SEG_DEBUG_BUF_OVERLAY
__no_init uint8 SerialRingBuf[AVM_MAX_SERIAL_RINGBUF + 1]; 
#pragma dataseg=default
uint16 is_initialized = 0;
#else
#pragma dataseg=SEG_DEBUG_BUF
__no_init uint8 SerialRingBuf[AVM_MAX_SERIAL_RINGBUF + 1]; 
#pragma dataseg=default
#endif

/****************************************************************************
****************************************************************************/


void SerialInit (serial_bitrate_t BitRate) @ "LOWLEVELINIT_2"
{
  UART_DisableRx();

#if defined(CODE_OVERLAY)
  /*--- nicht Resten, da wir uns sonst selbst killen ---*/
  /*--- memset( &SerialRingBuf[0], 0x00, AVM_MAX_SERIAL_RINGBUF + 1 ); ---*/
#endif

  // Set P0[0] to output 
#if defined(SC14434)
  P0_DIR_REG |= BIT0;
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
  P0_DIR_REG |= BIT1 | BIT0;
#endif

  // Clear any pending interrupts
  UART_ClearRxInt();
  CLEAR_PENDING_UART_TI_INTERRUPT;
  CLEAR_PENDING_UART_RX_INTERRUPT;

#if defined(SC14434)
  P0_MODE_REG &= ~UTX_EN;                           // Enable Tx via P00
  P0_MODE_REG |= UTX_EN & 1;                        
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
  P0_MODE_REG |= UTX_EN;
#else
#error "serial.c: either SC14434 or 14480 or SC14488 must be defined"
#endif
  
  P0_UART_CTRL_REG &= ~(BIT2|BIT3|BIT4); // Clear previous baudrate setting
  switch (BitRate) {
    case SERIAL_9600:
      P0_UART_CTRL_REG |= UART_RX_ENABLE | BAUDRATE_9600;
      break;
    case SERIAL_19200:
      P0_UART_CTRL_REG |= UART_RX_ENABLE | BAUDRATE_19200;
      break;
    case SERIAL_57600:
      P0_UART_CTRL_REG |= UART_RX_ENABLE | BAUDRATE_57600;
      break;
    case SERIAL_115200:
      P0_UART_CTRL_REG |= UART_RX_ENABLE | BAUDRATE_115200;
      break;
  }
  UART_EnableTx();             // Enable UART transmitter
#if defined(CODE_OVERLAY)
  is_initialized = 1;
#endif
}

/****************************************************************************
****************************************************************************/
void SerialHandler (void)
{
  uint8 Char;

#if defined(CODE_OVERLAY)
  if ( ! is_initialized )
     return ;
#endif

  while ((WriteIndex != ReadIndex) && UART_IsTxInt()) {
    Char = SerialRingBuf[ReadIndex];
    if(++ReadIndex >= Size) {
      ReadIndex = 0;
    }
    UART_PutByte(Char);
    UART_ClearTxInt();
  }
}

/****************************************************************************
****************************************************************************/
uint8 SerialIsEmpty (void)
{
  return (WriteIndex == ReadIndex);
}

/****************************************************************************
****************************************************************************/
void SerialPutChar (uint8 Char)
{
#if defined(CODE_OVERLAY)
  if ( ! is_initialized )
     return ;
#endif

  IrqSaveRegister(flags);
  DisableIrqSave(flags);
  if (((WriteIndex + 1) & (AVM_MAX_SERIAL_RINGBUF-1)) != ReadIndex) {
    SerialRingBuf[WriteIndex] = Char;
    if (++WriteIndex >= Size) {
      WriteIndex = 0;
    }
  }
  EnableIrqSave(flags);
}

/****************************************************************************
****************************************************************************/
void SerialPutString (const char *String, ...)
{
  while (*String) {
    SerialPutChar (*String++);
  }
}
static void _putchar( char c, void *secret_pointer )
{
    SerialPutChar( c );
}

#if defined(USE_AVM_PRINTF)

const char mod_ignored[] = "0123456789+-#lLh.";

static int ignore_char( char c )
{
    int i;
    for ( i=0; i<sizeof( mod_ignored )-1; i++ )
    {
        if ( mod_ignored[i] == c )
            return 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_formatted_write(const char *format,
                     void put_one_char(char, void *),
                     void *secret_pointer,
                     va_list ap)
{
    char format_flag, c;
    char *p_str;
    unsigned int ui;
    int tmp, i, started;
    char hex[] = "0123456789ABCDEF";

    for (;;)    /* Until full format string read */
    {
        while (( format_flag = *format++ ) != '%')    /* Until '%' or '\0' */
        {
          if (!format_flag)
            return ;
          put_one_char(format_flag, secret_pointer);
        }
        while ( ignore_char( *format ))    /* ignore all flags */
        {
            format++;
            if ( *format == 0 )
                return;
        }
        if ( *format == 's' ) 
        {
          format++;
          p_str = va_arg( ap, char * );
          while (( c = *p_str++ ))
            put_one_char( c, secret_pointer );
          continue;
        }
        else if ( *format == 'u' || *format == 'd' )
        {   /* only unsigned */ 
            uint16 div = 10000;
            uint8 tmp;
            format++;
            ui = ( unsigned int ) va_arg( ap, unsigned int );
            started = 0;
            while ( ui )
            {
                tmp = ( uint8 )( ui / div );
                if ( tmp )
                {
                    started = 1;
                    ui %= div;
                }
                if ( started )
                    put_one_char( tmp + '0', secret_pointer );
                div /= 10;
            }
            if (( 0 == started ) || (1 == div))
                put_one_char( '0', secret_pointer );
        }    
        else if ( *format == 'x' || *format == 'X' )
        { /* alles hex */ 
          if ( *format != 'x' )
          {
              put_one_char( '0', secret_pointer );
              put_one_char( 'x', secret_pointer );
          }
          format++;
          ui = ( unsigned int ) va_arg( ap, unsigned int );
          started = 0;
          for (i=12; i>=0; i-=4) {
            tmp = (ui >> i) & 0xf;
            if (started || tmp) {
              started = 1;
              put_one_char (hex[tmp], secret_pointer);
            }
          }
          if ( 0 == started )
              put_one_char( hex[0], secret_pointer );
          continue;
        }
        else if ( *format == '*' )
        {
           format++;
           if ( *format == 'B' )
           {  /* buffer hex dump */ 
               unsigned char *p_buf;
               unsigned int len;

               format++;
               len = (unsigned int) va_arg( ap, unsigned int);  /* len */ 
               p_buf = (unsigned char *) va_arg( ap, unsigned char *);
               if ( NULL == p_buf ) /* FIXME */ 
               {
                   /* SerialPutString( "NULL" ); */
                   return ;
               }
               ui = 0xffff;
               while ( len-- )
               {
                   if ( ui != 0xffff )
                       put_one_char( ' ', secret_pointer );
                   ui = *p_buf++;
                   
                   put_one_char( hex[ui >> 4], secret_pointer );
                   put_one_char( hex[ui & 0xf], secret_pointer );
               }
           }
           else
           {
               put_one_char( '*', secret_pointer );
               continue;
           }
        }
        else 
        {
          put_one_char( '%', secret_pointer );
          put_one_char( *format, secret_pointer );
          format++;
        }
    }
}

#else

#define MEM_ATTRIBUTE
#define FRMWRI_BUFSIZE 134
#define VAPTR(T) (va_arg(ap, T *))

/*-------------------------------------------------------------------------------------*\
 * redefined here ( orginally in clib frmwri.c )in order to implement *B facility
\*-------------------------------------------------------------------------------------*/
int _formatted_write(const char *format,
                     void put_one_char(char, void *),
                     void *secret_pointer,
                     va_list ap)
{
  MEM_ATTRIBUTE char format_flag;
  MEM_ATTRIBUTE int precision;
  MEM_ATTRIBUTE int n;
  MEM_ATTRIBUTE int field_width, nr_of_chars;
  MEM_ATTRIBUTE char plus_space_flag, left_adjust, l_L_modifier;
  MEM_ATTRIBUTE char h_modifier, alternate_flag;
  MEM_ATTRIBUTE char nonzero_value;
  MEM_ATTRIBUTE unsigned long ulong, div_factor;

  MEM_ATTRIBUTE char *buf_pointer;
  MEM_ATTRIBUTE char *ptr, *hex;
  MEM_ATTRIBUTE char zeropad;
  MEM_ATTRIBUTE char buf[FRMWRI_BUFSIZE];

  nr_of_chars = 0;
  for (;;)    /* Until full format string read */
  {
    while ((format_flag = *format++) != '%')    /* Until '%' or '\0' */
    {
      if (!format_flag)
        return nr_of_chars;
      put_one_char(format_flag, secret_pointer);
      nr_of_chars++;
    }
    if (*format == '%')    /* %% prints as % */
    {
      format++;
      put_one_char('%',secret_pointer);
      nr_of_chars++;
      continue;
    }

    plus_space_flag = left_adjust = alternate_flag = zeropad = 0;
    ptr = buf_pointer = &buf[0];
    hex = "0123456789ABCDEF";
    /*===================================================*/
    /* check for leading '-', '+', ' ','#' or '0' flags  */
    /*===================================================*/
    for (;;)
    {
      switch (*format)
      {
      case ' ':
        if (plus_space_flag)
          goto NEXT_FLAG;
      case '+':
        plus_space_flag = *format;
        goto NEXT_FLAG;
      case '-':
        left_adjust++;
        goto NEXT_FLAG;
      case '#':
        alternate_flag++;
        goto NEXT_FLAG;
      case '0':
        zeropad++;
        goto NEXT_FLAG;
      }
      break;
NEXT_FLAG:
      format++;
    }

    /*===================================*/
    /* Optional field width (may be '*') */
    /*===================================*/
    if (*format == '*')
    {
      field_width = va_arg(ap, int);
      if (field_width < 0)
      {
        field_width = -field_width;
        left_adjust++;
      }
      format++;
    }
    else
    {
      field_width = 0;
      while (*format >= '0' && *format <= '9')
        field_width = field_width * 10 + (*format++ - '0');
    }

    if (left_adjust)
      zeropad = 0;
    /*=============================*/
    /* Optional precision (or '*') */
    /*=============================*/
    if (*format=='.')
    {
      if (*++format == '*')
      {
        precision = va_arg(ap, int);
        format++;
      }
      else
      {
        precision = 0;
        while (*format >= '0' && *format <= '9')
          precision = precision * 10 + (*format++ - '0');
      }
    }
    else
      precision = -1;

    /*======================================================*/
    /* At this point, "left_adjust" is nonzero if there was */
    /* a sign, "zeropad" is 1 if there was a leading zero   */
    /* and 0 otherwise, "field_width" and "precision"       */
    /* contain numbers corresponding to the digit strings   */
    /* before and after the decimal point, respectively,    */
    /* and "plus_space_flag" is either 0 (no flag) or con-  */
    /* tains a plus or space character. If there was no     */
    /* decimal point, "precision" will be -1.               */
    /*======================================================*/

    l_L_modifier = h_modifier = 0;
    /*==================================*/
    /* Optional 'l','L' r 'h' modifier? */
    /*==================================*/
    switch (*format)
    {
    case 'l':
    case 'L':
      l_L_modifier++;
      format++;
      break;
    case 'h':
      h_modifier++;
      format++;
      break;
    }

    /*===================================================*/
    /* At exit from the following switch, we will emit   */
    /* the characters starting at "buf_pointer" and      */
    /* ending at "ptr"-1                     */
    /*===================================================*/
    switch (format_flag = *format++)
    {

    case 'n':
      if (sizeof(short) == sizeof(long))
      {
        *VAPTR(int) = nr_of_chars;
      }
      else if (sizeof(short) != sizeof(int))
      {
        if (sizeof(int) != sizeof(long))
        {
          if (h_modifier)
            *VAPTR(short) = nr_of_chars;
          else if (l_L_modifier)
            *VAPTR(long) = nr_of_chars;
          else
            *VAPTR(int) = nr_of_chars;
        }
        else
        {
          if (h_modifier)
            *VAPTR(short) = nr_of_chars;
          else
            *VAPTR(int) = nr_of_chars;
        }
      }
      else
      {
        if (l_L_modifier)
          *VAPTR(long) = nr_of_chars;
        else
          *VAPTR(int) = nr_of_chars;
      }
      continue;

    case 'c':
      buf[0] = va_arg(ap, int);
      ptr++;
      break;

    case 's':
      if ( !(buf_pointer = VAPTR(char)) )
        buf_pointer = "(null pointer)";
      if (precision < 0)
        precision = 10000;
      for (n=0; *buf_pointer++ && n < precision; n++)
        ;
      ptr = --buf_pointer;
      buf_pointer -= n;
      break;

    case 'o':
      if (alternate_flag && !precision)
        precision++;
    case 'x':
      hex = "0123456789abcdef";
    case 'u':
    case 'p':
    case 'X':
      if (format_flag == 'p')
        ulong = (long)VAPTR(char);
      else if (sizeof(short) == sizeof(long))
        ulong = va_arg(ap,unsigned int);
      else if (sizeof(short) == sizeof(int))
        ulong = l_L_modifier ?
          va_arg(ap,long) : va_arg(ap,unsigned int);
      else
        ulong = h_modifier ?
          (unsigned short) va_arg(ap, int) : va_arg(ap, int);
      div_factor = (format_flag == 'o') ?
        8 : (format_flag == 'u') ? 10 : 16;
      plus_space_flag = 0;
      goto INTEGRAL_CONVERSION;

    case 'd':
    case 'i':
      if (sizeof(short) == sizeof(long))
      {
        if ( (long)(ulong = va_arg(ap,long)) < 0)
        {
          plus_space_flag = '-';
          ulong = -ulong;
        }
      }
      else if (sizeof(short) == sizeof(int))
      {
        if ( (long)(ulong = l_L_modifier ?
                    va_arg(ap,long) : (long) va_arg(ap,int)) < 0)
        {
          plus_space_flag = '-';
          ulong = -ulong;
        }
      }
      else
      {
        if ( (long)(ulong = (long) (h_modifier ?
            (short) va_arg(ap, int) : va_arg(ap,int))) < 0)
        {
          plus_space_flag = '-';
          ulong = -ulong;
        }
      }
      div_factor = 10;

      /*=======================*/
      /* now convert to digits */
      /*=======================*/
INTEGRAL_CONVERSION:
      ptr = buf_pointer = &buf[FRMWRI_BUFSIZE - 1];
      nonzero_value = (ulong != 0);
      if (precision != 0 || nonzero_value)
                                      /* No char if zero and zero precision */
        do
          *--buf_pointer = hex[ulong % div_factor];
        while (ulong /= div_factor);
      if (precision < 0)            /* "precision" takes precedence */
        if (zeropad)
          precision = field_width - (plus_space_flag != 0);
      while (precision > ptr - buf_pointer)
        *--buf_pointer = '0';
      if (alternate_flag && nonzero_value)
      {
        if (format_flag == 'x' || format_flag == 'X')
        {
          *--buf_pointer = format_flag;
          *--buf_pointer = '0';
        }
        else if ((format_flag == 'o') && (*buf_pointer != '0'))
        {
          *--buf_pointer = '0';
        }
      }
      break;

    case 'g':
    case 'G':
    case 'f':
    case 'e':
    case 'E':
      ptr = buf_pointer = "FLOATS? wrong formatter installed!";
      while (*ptr)
        ptr++;
      break;
    case 'B':
      buf_pointer = &buf[FRMWRI_BUFSIZE - 1];
      if (!(ptr = VAPTR(char)))
         ptr = NULL;
      if ( ptr )
      {
          unsigned int len;
          div_factor = 16;
          ptr += field_width - 1;
          len = field_width;
          while ( len )
          {
              ulong = ( unsigned char ) *ptr--;
              do
                  *--buf_pointer = hex[ulong % div_factor];
              while (ulong /= div_factor);
              *--buf_pointer = ' ';
              len--;
          }
          if ( buf_pointer < &buf[FRMWRI_BUFSIZE - 1] )
              buf_pointer++;
      }
      else 
          buf_pointer = "NULL           ";
      ptr = &buf[FRMWRI_BUFSIZE - 1];
      break;
    case '\0':    /* Really bad place to find NUL in */
      format--;

    default:
      /*=======================*/
      /* Undefined conversion! */
      /*=======================*/
      ptr = buf_pointer = "???";
      ptr += 3;
      break;

    }

    /*===========================================================*/
    /* This part emittes the formatted string to "put_one_char". */
    /*===========================================================*/

    /* If field_width == 0 then nothing should be written. */
    precision = ptr - buf_pointer;

    if (precision > field_width)
    {
      n = 0;
    }
    else
    {
      n = field_width - precision - (plus_space_flag != 0);
    }

    /*=================================*/
    /* emit any leading pad characters */
    /*=================================*/
    if (!left_adjust)
      while (--n >= 0)
      {
        put_one_char(' ', secret_pointer);
        nr_of_chars++;
      }

    /*===============================*/
    /* emit flag characters (if any) */
    /*===============================*/
    if (plus_space_flag)
    {
      put_one_char(plus_space_flag, secret_pointer);
      nr_of_chars++;
    }

    /*========================*/
    /* emit the string itself */
    /*========================*/
    while (--precision >= 0)
    {
      put_one_char(*buf_pointer++, secret_pointer);
      nr_of_chars++;
    }

    /*================================*/
    /* emit trailing space characters */
    /*================================*/
    if (left_adjust)
      while (--n >= 0)
      {
        put_one_char(' ', secret_pointer);
        nr_of_chars++;
      }
  }
}
#undef MEM_ATTRIBUTE
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void serial_printf( const char *format, ... )
{
    va_list ap;
    va_start( ap, format );
#if defined(USE_AVM_PRINTF)
    avm_formatted_write( format,_putchar, (void *) 0, ap);
#else
    ( void ) _formatted_write(format, _putchar, (void *) 0, ap);
#endif
    va_end(ap);
}
#else 

void serial_printf( const char *format, ... )
{
    return ;
}

#endif
