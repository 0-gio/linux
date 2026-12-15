#ifndef DECT_DEBUG_H
#define DECT_DEBUG_H

#include "driver/os_src/linux_debug.h"

// avm_dect debug level 
// Bit 0: DEB_ERR
// Bit 1: DEB_WARN
// Bit 2: DEB_INFO
// Bit 3: DEB_TRC
// Bit 4: DEB_INFOELE
// Bit 5: DEB_PROTRACE
// Bit 6: DEB_KSOCK_TCP
// Bit 7: DEB_DLC
// Bit 8: DEB_CATIQ
// Bit 9: DEB_PCM
extern uint32 g_debug_level;

// Global Trace
#define DEB_ERR(args...)            if(g_debug_level & 0x1){ avm_DebugPrintf( "[DECTDRV_ERR] " args);}
#define DEB_WARN(args...)           if(g_debug_level & 0x2){ avm_DebugPrintf( "[DECTDRV_WARN] " args);}
#if defined(DEBUG)
    #define DEB_INFO(args...)       if(g_debug_level & 0x4){ avm_DebugPrintf( "[DECTDRV_INFO] " args);}
    #define DEB_TRC(args...)        if(g_debug_level & 0x8){ avm_DebugPrintf( "[DECTDRV_TRC] " args);}
    #define DEB_INFOELE( args...)   if(g_debug_level & 0x10){ avm_DebugPrintf( "[DECT_INFOELE] " args);}
    #define DEB_PROTRACE( args...)  if(g_debug_level & 0x20){ avm_DebugPrintf( "[DECT_PROTRACE] " args);}
    #define DEB_KSOCK_TCP( args...) if(g_debug_level & 0x40){ avm_DebugPrintf( "[DECT_KSOCK_TCP] " args);}
    #define DEB_DLC( args...)       if(g_debug_level & 0x80){ avm_DebugPrintf( "[DECT_DLC] " args);}
    #define TRC_CATIQ( args... )    if(g_debug_level & 0x100){ avm_DebugPrintf( "[DECT_CATIQ] " args);}
    #define PRINTF_PCMDRV( args...) if(g_debug_level & 0x200){ avm_DebugPrintf( "[DECT_PCM] " args);}
#else 
    #define DEB_INFO(args...)
    #define DEB_TRC(args...)
    #define DEB_INFOELE( args...)
    #define DEB_PROTRACE( args...)
    #define DEB_KSOCK_TCP( args...)
    #define DEB_DLC( args...)
    #define TRC_CATIQ( args...)
    #define PRINTF_PCMDRV( args... )
#endif 
#include <linux/avm_debug.h>
#define DBG_ENTRY( id ) { id, #id }
#define ASSERT( x ) (!(( x ) || ( printk(KERN_EMERG "[DECTDRV_ERROR_ASSERT]: %s at %s (%d)\n", #x, __FILE__, __LINE__ ), 0 )))

#define HEADER "[DECTDRV] "
#define PRINTF( args... ) avm_DebugPrintf( HEADER args )

typedef struct 
{
    int id;
    const char *p_name;
} dbg_table_t;

#if !defined(NDEBUG)
extern dbg_table_t g_primitive_names[]; 
#endif

const char *get_task_name( unsigned short task_id );
int print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len );
char *trim_left( char *p_src_str, const char *p_whitespaces );
char *trim_right( char *p_src_str, const char *p_whitespaces );
void trim_str( char *p_src_str, const char *p_whitespaces );
void dbg_dump_buf( const char *header, uint8 *p_buf, uint16 len );
#if !defined(NDEBUG)
const char *get_primitive_name( PrimitiveType primitive );
#endif

void print_dect_config( unsigned char *p_config, unsigned int len );
#if defined(USE_PCM_STATUS)
void print_pcm_status( void );
#endif
void print_startup_info( void );
void avm_dect_debug_register( void );
void avm_dect_debug_exit( void );
void dbg_trace_mail( char *header, uint8 *p_mail, char *p_txt ); 

#if defined(USE_SUPPORT_DATA)
void avm_support_register( void );
void avm_support_exit( void );
#endif


#if !defined(NDEBUG)
/* #define USE_TRACE_MAIL */
#define USE_MAIL_LOG
#define MAIL_LOG_DUMP_COMPLETE


#define DUMP_BUF( c, b, l ) dbg_dump_buf( c, b, l )
#else 
#define DUMP_BUF( c, b, l )
#endif
#if defined(USE_TRACE_MAIL)
#define TRACE_MAIL( p_mail, txt ) dbg_trace_mail( p_mail, txt )
#else
#define TRACE_MAIL( p_mail, txt ) 
#endif

#if defined(USE_MAIL_LOG)
void mail_log_init( void );
void mail_log( uint8 sender, uint8 receiver, uint8 *p_mail_body, uint16 len, char *comment );
void mail_log_set_prim( PrimitiveType primitive, uint8 flags );
void mail_log_set_task( uint8 task_id, uint8 flags );
#endif
#endif
