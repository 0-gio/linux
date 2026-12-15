/**************************************************
 *
 * IAR EMBEDDED WORKBENCH TUTORIAL
 * Print the Fibonacci numbers using an interrupt handler
 * for the CR16C Microcontroller.
 *
 * Note: This tutorial is intended to use the CLI library.
 *       If you want to use DLIB, see instructions in the
 *       Utilities.h file
 *
 * Note: RBUF maps to URBUF
 *       Interrupt vector UARTR_VECTOR maps to USART_RX
 *
 * Copyright 2001-2006 IAR Systems. All rights reserved.
 *
 * $Revision: 1.2 $
 *
 **************************************************/

// enable use of extended keywords
#pragma language=extended

#include <stdio.h>
#include <intrinsics.h>

#include "Utilities.h"
#include "iolmx5100.h"




/*-------------------------------------------------------------------
 DESCRIPTION: This routine initialises the USART on the CR16C FPGA
              board. On this board the USART RX and TX lines are 
              connected to port G. Therefore the alternative functions
              of these pins must be enabled. In this application the 
              baudrate is set to 9600, with 8-bits, no parity and 1
              stop bit.
 INPUTS:      None.
 OUTPUTS:     USART setup registers are modified, as well as port G
              alternative functions.
 RETURNS:     None.
---------------------------------------------------------------------*/
void InitUsart( void )
{
  // Set alternate function of USART TX and RX line
  PGALT = 0x06; 
  
  UFRS   = 0x0;         // 8-bits, no parity, 1 stop bit
  UMDSL1 = 0x0;         // asynchronous mode, flow control disabled
  UPSR   = 0x78;        // UPSC = 01111  | Baud rate 9600 @ 5MHz
  UBAUD  = 0x03;        // UBAUD = 3     | BR divisor 4, PS factor 6.5
  UICTRL_bit.UERI = 1;  // Enable USART receive interrupts
}


// The showstopper
int callCount = 0;


// to have something to do, while waiting for interrupts
void do_foreground_process( void )
{
  putchar ( '.' );
}


// define the interrupt handler
#pragma vector=USART_RX
__interrupt void usartReceiveHandler( void ) 
{
  unsigned int fib;
  
  // read fib value from USART
  fib = URBUF;
  put_fib( fib );

  // increment the show stopper
  ++callCount;
}


// Main program for tutor2.
//   Prints the Fibonacci numbers.

void main( void )
{ 
  // initalize the USART and Fibonacci numbers
  InitUsart();
  init_fib();

  /* enable interrupts */
  IENAM1_bit.IENA17 = 1;
  
  __set_PSR_I_bit();
  __enable_interrupt();

  /* now loop 'forever', taking input when interrupted */  
  while( callCount < MAX_FIB )
  {
    do_foreground_process();
  }
}
