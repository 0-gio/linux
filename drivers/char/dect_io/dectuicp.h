/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 * 
 * Kernelschnittstelle für SPI-Übertragung des UICP (User Interface Control Protocol)
 *
\*-------------------------------------------------------------------------------------------------------------------*/

#ifndef _DECTUICP_H
#define _DECTUICP_H

/*-------------------------------------------------------------------------------------------------------------------*\
 * type of rx callback function
\*-------------------------------------------------------------------------------------------------------------------*/
typedef void (*avm_uicp_rx_routine) (unsigned char* Data, unsigned int Length);

/*-------------------------------------------------------------------------------------------------------------------*\
 * register for UICP service
 * param 1: callback function for rx data
 * return value: == 0 success (rx callback function can be called)
 *               != 0 failed, not registered
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int avm_dect_if_init(avm_uicp_rx_routine rx_callback);

/*-------------------------------------------------------------------------------------------------------------------*\
 * quit UICP service
 * param 1: callback function for rx data
 * return value: == 0 success (rx callback won't be called any more)
 *               != 0 failed, not registered
\*-------------------------------------------------------------------------------------------------------------------*/
void avm_dect_if_deinit(void);

/*-------------------------------------------------------------------------------------------------------------------*\
 * send UICP tx data
 *   (call only when registered)
 * param 1: pointer to data buffer
 * param 2: lenght of data buffer
 * return value: == 0 success
 *               != 0 failed, data not sent
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int avm_dect_if_tx(unsigned char* data, unsigned int length);

#endif /* _DECTUICP_H */

