/**************************************************
 *
 * IAR EMBEDDED WORKBENCH TUTORIAL
 * C tutorial. Print the Fibonacci numbers.
 *
 * Copyright 2001 - 2006 IAR Systems. All rights reserved.
 *
 * $Revision: 1.3 $
 *
 **************************************************/


#include "Tutor.h"


  /* Global call counter */
int call_count;

/*
    Increase the 'call_count' variable by one.
*/
void next_counter(void)
{
  call_count += 1;      /* from d_f_p */
}

/*
    Increase the 'call_count' variable.
    Get and print the assiciated Fibonacci number.
*/
void do_foreground_process(void)
{
  unsigned int fib;

  next_counter();

  fib = get_fib( call_count );

  put_fib( fib );
}

/*
    Main program.
    Prints the Fibonacci numbers.
*/
void main(void)
{
  call_count = 0;

  init_fib();

  while (  call_count < MAX_FIB )
  {
    do_foreground_process();
  }
}

