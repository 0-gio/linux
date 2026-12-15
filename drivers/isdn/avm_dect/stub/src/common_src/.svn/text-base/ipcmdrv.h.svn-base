/****************************************************************************
*  Program/file: acceedrv.c
\****************************************************************************/

#ifndef _PCMDRV_H_
#define _PCMDRV_H_

#if defined(NDEBUG)
#define DPRINTF( cmd )
#else
/* #define DEBUG_PCMDRV */
#define DPRINTF( cmd )  cmd
/* #define DPRINTF( cmd ) */
#endif

#define N_PCM_CHANNELS      4
#define N_PCM_CTRL_CHNS     1              /* number of pcm channels used concatenated as control channel */ 

#define TX_IDLE_PATTERN  ((uint16)(0xffff))
#define RX_IDLE_PATTERN  ((uint16)(0))
#define SYNC_WORD ((uint16)(0x55AA))

 /* IRQ-Bit (bit15) of mode word in buffer algorithm == IRQSize - ( WritePtr - ReadPtr )
  * if set mode becomes negativ on DSP-side
  */
#define DSP_PCM_BUFFER_IDLE 0x8000        
#define NO_LOOP_TEST

#if defined(USE_PCM_CHECKSUM)
#define CS_SIZE 2
#else
#define CS_SIZE 0
#endif

extern void pcmdrv_init( void );
extern void pcmdrv_hw_init( void );
extern void pcmdrv_cfg_startup( void );
extern void pcmdrv_rx_int_handler( void );
extern void pcmdrv_tx_int_handler( void );
extern void pcmdrv_tx_write( uint8 *p_data, uint16 len );
extern void pcmdrv_trigger_tx( void );
uint16 pcmdrv_tx_get_free( void );
void pcmdrv_tx_lock( void );
void pcmdrv_tx_unlock( void );

#define DSP_PCM_TX_INT_HANDLER pcmdrv_tx_int_handler
#define DSP_PCM_RX_INT_HANDLER pcmdrv_rx_int_handler

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
extern uint8 ee_id_mode;
#endif

#endif /* _PCMDRV_H_ */ 
