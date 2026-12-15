#ifndef RXV17_H
#define RXV17_H

#define _SIG_THRES_ON  25
#define _SIG_THRES_OFF 15

#define _EqzDelay 12
#define _EqzLen   25


#define TRN_INIT   -1
#define TRN0	    0
#define TRN1	    1
#define TRN2	    2
#define TRN2a	    21
#define TRN3	    3
#define TRN4	    4
#define TRN5	    5
#define TRN6	    6
#define TRN7	    7
#define TRN8	    8
#define _ENDE_TCF   9
#define _CHECK_TCF  10
#define _TRNDUMM    19
#define _DATAPHASE  20

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
void	V17InitTrellisDecoder( RXV17 *RxV );
int	V17TrellisDecoder( RXV17 *RxV );
void	V17Decision (RXV17 *RxV);

extern int const V17Signr14400[144];
extern int const V17Signr12000[64];
extern int const V17Signr9600[36];
extern int const V17Signr7200[16];
#endif

