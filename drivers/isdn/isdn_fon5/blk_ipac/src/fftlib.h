#ifndef FFTLIB_H_INCLUDED
#define FFTLIB_H_INCLUDED

#include "ffttypes.h"

#define PI 3.14159265359

tFft *FftInit( int max_N, int real );
void ForwardFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N );
void InverseFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N );
void ForwardRFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N );
void InverseRFft( tFft *fft, COMPLEX *DataOut, COMPLEX *DataIn, int N );

/* void FPFT128( COMPLEX *DataOut, COMPLEX *DataIn );
void IPFT128( COMPLEX *DataOut, COMPLEX *DataIn );
*/

#endif
