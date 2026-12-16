/*------------------------------------------------------------------------------------------*\
 *
 *  $Id$
 *
 *  $Log$
 *
\*------------------------------------------------------------------------------------------*/
#ifndef _dev_host_mcsp_h_
#define _dev_host_mcsp_h_

#if !defined(MASK_MCBSP_RX_INTERRUPTS) 
#define MASK_MCBSP_RX_INTERRUPTS        (1 << 3)
#define MASK_MCBSP_TX_INTERRUPTS        (1 << 4)
#endif /*--- #if !defined(MASK_MCBSP_RX_INTERRUPTS) ---*/

void mcsp_handle_rx_interrupt(void);
void mcsp_handle_tx_interrupt(void);
void mcsp_init(tidsl_t *);
unsigned int mcsp_activate(unsigned int Buffsize, void (*from_mcsp_handler)(unsigned char *), void (*to_mcsb_handler)(unsigned char **));
void mcsp_deactivate(void);
void mcsp_exit(void);

#endif /*--- #ifndef _dev_host_mcsp_h_ ---*/
