#ifndef __KERNEL__
#include <stdlib.h>
#endif

#include "FreqDrift.h"

/* NSamples = size of src */
/* dim of dst must be NSamples+1 */
size_t FreqDrift_InsertSample( __int16 *d, const __int16 *s, size_t NSamples )
{
	int i;
	int n = (int)(NSamples);
	int n2 = n>>1;
	int wl = 1;
	int wr = n-1;
	int left, right;
	d[0] = s[0];
	right = s[0];
	for( i=1 ; i<n   ; i++ ) {
		left = right;
		right = s[i];
		d[i]  = (left*wl + right*wr +n2) / n;
		wl++;
		wr--;
	}
	d[i] = right;
	return NSamples+1;
}

/* NSamples = size of src */
/* dim of dst must be NSamples-1 */
size_t FreqDrift_DropSample( __int16 *d, const __int16 *s, size_t NSamples )
{
	int i;
	int n = (int)(NSamples);
	int n2 = n>>1;
	int wl = n-1;
	int wr = 1;
	int left, right;
	left = s[0];
	for( i=0 ; i<n-1 ; i++ ) {
		right = s[i+1];
		d[i]  = (left*wl + right*wr +n2) / n;
		left = right;
		wl--;
		wr++;
	}
	return NSamples-1;
}
