/*=====================================================================*\

v.17 Transmitter :

SIGNALFREQUENZ		1800
BAUDFREQUENZ		2400
SAMPLEFREQUENZ		8000

ohne Start und Stopbits

\*=====================================================================*/

#include "T30Modem.h"
#include "txhspeed.h"

/*---------------------------------------------------------------------*/
/*----- Phasenkodierung -----------------------------------------------*/
/*---------------------------------------------------------------------*/

#define v17TRAIN_A 0
#define v17TRAIN_B 1
#define v17TRAIN_C 2
#define v17TRAIN_D 3

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static void	tx14400  ( T3x *tp );
static void	tx12000  ( T3x *tp );
static void	tx9600  ( T3x *tp );
static void	tx7200  ( T3x *tp );

static int scramble_14400 ( TXHSPEED *ax, int bits5 );
static int scramble_12000 ( TXHSPEED *ax, int bits5 );
static int scramble_9600 ( TXHSPEED *ax, int bits4 );
static int scramble_7200 ( TXHSPEED *ax, int bits4 );
static int diff_dec_14400 ( TXHSPEED *ax, int bits, int *TX0 );
static int diff_dec_12000 ( TXHSPEED *ax, int bits, int *TX0 );
static int diff_dec_9600 ( TXHSPEED *ax, int bits, int *TX0 );
static int diff_dec_7200 ( TXHSPEED *ax, int bits, int *TX0 );

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
static	int	DIFFC[] =
{
	/* inp | prev - out */
	/* 1 2 | 1 2  - 1 2 */
	/*-----+------------*/
	/* 0 0 | 0 0  - 0 0 */	0x00,
	/* 0 0 | 0 1  - 0 1 */	0x10,
	/* 0 0 | 1 0  - 1 0 */	0x20,
	/* 0 0 | 1 1  - 1 1 */	0x30,

	/* 0 1 | 0 0  - 0 1 */	0x10,
	/* 0 1 | 0 1  - 0 0 */	0x00,
	/* 0 1 | 1 0  - 1 1 */	0x30,
	/* 0 1 | 1 1  - 1 0 */	0x20,

	/* 1 0 | 0 0  - 1 0 */	0x20,
	/* 1 0 | 0 1  - 1 1 */	0x30,
	/* 1 0 | 1 0  - 0 1 */	0x10,
	/* 1 0 | 1 1  - 0 0 */	0x00,

	/* 1 1 | 0 0  - 1 1 */	0x30,
	/* 1 1 | 0 1  - 1 0 */	0x20,
	/* 1 1 | 1 0  - 0 0 */	0x00,
	/* 1 1 | 1 1  - 0 1 */	0x10,
};

static signed char const SigTab14400[132*2] = {
	/*----- TRAIN ---------------------------------------------------------*/
	/*- AAAAAAAA    0  -*/   -6,    -2,
	/*- BBBBBBBB    1  -*/    2,	-6,
	/*- CCCCCCCC    2  -*/    6,	 2,
	/*- DDDDDDDD    3  -*/   -2,     6,
	/*- 0000000 ð  0+4 -*/   -8,	-3,
	/*- 0000001 ð   1  -*/    9,     2,
	/*- 0000010 ð   2  -*/    2,	-9,
	/*- 0000011 ð   3  -*/   -3,	 8,
	/*- 0000100 ð   4  -*/    8,     3,
	/*- 0000101 ð   5  -*/   -9,    -2,
	/*- 0000110 ð   6  -*/   -2,     9,
	/*- 0000111 ð   7  -*/    3,    -8,
	/*- 0001000 ð   8  -*/   -8,	 1,
	/*- 0001001 ð   9  -*/    9,    -2,
	/*- 0001010 ð  10  -*/   -2,    -9,
	/*- 0001011 ð  11  -*/    1,     8,
	/*- 0001100 ð  12  -*/    8,    -1,
	/*- 0001101 ð  13  -*/   -9,     2,
	/*- 0001110 ð  14  -*/    2,     9,
	/*- 0001111 ð  15  -*/   -1,    -8,
	/*- 0010000 ð  16  -*/   -4,	-3,
	/*- 0010001 ð  17  -*/    5,     2,
	/*- 0010010 ð  18  -*/    2,    -5,
	/*- 0010011 ð  19  -*/   -3,     4,
	/*- 0010100 ð  20  -*/    4,	 3,
	/*- 0010101 ð  21  -*/   -5,	-2,
	/*- 0010110 ð  22  -*/   -2,	 5,
	/*- 0010111 ð  23  -*/    3,	-4,
	/*- 0011000 ð  24  -*/   -4,	 1,
	/*- 0011001 ð  25  -*/    5,	-2,
	/*- 0011010 ð  26  -*/   -2,	-5,
	/*- 0011011 ð  27  -*/    1,	 4,
	/*- 0011100 ð  28  -*/    4,	-1,
	/*- 0011101 ð  29  -*/   -5,	 2,
	/*- 0011110 ð  30  -*/    2,	 5,
	/*- 0011111 ð  31  -*/   -1,	-4,
	/*- 0100000 ð  32  -*/    4,	-3,
	/*- 0100001 ð  33  -*/   -3,	 2,
	/*- 0100010 ð  34  -*/    2,	 3,
	/*- 0100011 ð  35  -*/   -3,	-4,
	/*- 0100100 ð  36  -*/   -4,	 3,
	/*- 0100101 ð  37  -*/    3,	-2,
	/*- 0100110 ð  38  -*/   -2,    -3,
	/*- 0100111 ð  39  -*/    3,	 4,
	/*- 0101000 ð  40  -*/    4,	 1,
	/*- 0101001 ð  41  -*/   -3,	-2,
	/*- 0101010 ð  42  -*/   -2,	 3,
	/*- 0101011 ð  43  -*/    1,    -4,
	/*- 0101100 ð  44  -*/   -4,    -1,
	/*- 0101101 ð  45  -*/    3,	 2,
	/*- 0101110 ð  46  -*/    2,    -3,
	/*- 0101111 ð  47  -*/   -1,	 4,
	/*- 0110000 ð  48  -*/    0,	-3,
	/*- 0110001 ð  49  -*/    1,	 2,
	/*- 0110010 ð  50  -*/    2,	-1,
	/*- 0110011 ð  51  -*/   -3,	 0,
	/*- 0110100 ð  52  -*/    0,	 3,
	/*- 0110101 ð  53  -*/   -1,	-2,
	/*- 0110110 ð  54  -*/   -2,	 1,
	/*- 0110111 ð  55  -*/    3,	 0,
	/*- 0111000 ð  56  -*/    0,	 1,
	/*- 0111001 ð  57  -*/    1,	-2,
	/*- 0111010 ð  58  -*/   -2,	-1,
	/*- 0111011 ð  59  -*/    1,	 0,
	/*- 0111100 ð  60  -*/    0,	-1,
	/*- 0111101 ð  61  -*/   -1,     2,
	/*- 0111110 ð  62  -*/    2,	 1,
	/*- 0111111 ð  63  -*/   -1,	 0,
	/*- 1000000 ð  64  -*/    8,	-3,
	/*- 1000001 ð  65  -*/   -7,	 2,
	/*- 1000010 ð  66  -*/    2,	 7,
	/*- 1000011 ð  67  -*/   -3,	-8,
	/*- 1000100 ð  68  -*/   -8,	 3,
	/*- 1000101 ð  69  -*/    7,	-2,
	/*- 1000110 ð  70  -*/   -2,    -7,
	/*- 1000111 ð  71  -*/    3,	 8,
	/*- 1001000 ð  72  -*/    8,	 1,
	/*- 1001001 ð  73  -*/   -7,    -2,
	/*- 1001010 ð  74  -*/   -2,     7,
	/*- 1001011 ð  75  -*/    1,    -8,
	/*- 1001100 ð  76  -*/   -8,	-1,
	/*- 1001101 ð  77  -*/    7,	 2,
	/*- 1001110 ð  78  -*/    2,    -7,
	/*- 1001111 ð  79  -*/   -1,	 8,
	/*- 1010000 ð  80  -*/   -4,    -7,
	/*- 1010001 ð  81  -*/    5,	 6,
	/*- 1010010 ð  82  -*/    6,	-5,
	/*- 1010011 ð  83  -*/   -7,     4,
	/*- 1010100 ð  84  -*/    4,	 7,
	/*- 1010101 ð  85  -*/   -5,	-6,
	/*- 1010110 ð  86  -*/   -6,     5,
	/*- 1010111 ð  87  -*/    7,    -4,
	/*- 1011000 ð  88  -*/   -4,	 5,
	/*- 1011001 ð  89  -*/    5,    -6,
	/*- 1011010 ð  90  -*/   -6,	-5,
	/*- 1011011 ð  91  -*/    5,	 4,
	/*- 1011100 ð  92  -*/    4,    -5,
	/*- 1011101 ð  93  -*/   -5,	 6,
	/*- 1011110 ð  94  -*/    6,	 5,
	/*- 1011111 ð  95  -*/   -5,	-4,
	/*- 1100000 ð  96  -*/    4,    -7,
	/*- 1100001 ð  97  -*/   -3,     6,
	/*- 1100010 ð  98  -*/    6,	 3,
	/*- 1100011 ð  99  -*/   -7,	-4,
	/*- 1100100 ð 100  -*/   -4,	 7,
	/*- 1100101 ð 101  -*/    3,	-6,
	/*- 1100110 ð 102  -*/   -6,	-3,
	/*- 1100111 ð 103  -*/    7,	 4,
	/*- 1101000 ð 104  -*/    4,	 5,
	/*- 1101001 ð 105  -*/   -3,	-6,
	/*- 1101010 ð 106  -*/   -6,	 3,
	/*- 1101011 ð 107  -*/    5,	-4,
	/*- 1101100 ð 108  -*/   -4,	-5,
	/*- 1101101 ð 109  -*/    3,	 6,
	/*- 1101110 ð 110  -*/    6,	-3,
	/*- 1101111 ð 111  -*/   -5,	 4,
	/*- 1110000 ð 112  -*/    0,	-7,
	/*- 1110001 ð 113  -*/    1,	 6,
	/*- 1110010 ð 114  -*/    6,	-1,
	/*- 1110011 ð 115  -*/   -7,	 0,
	/*- 1110100 ð 116  -*/    0,	 7,
	/*- 1110101 ð 117  -*/   -1,	-6,
	/*- 1110110 ð 118  -*/   -6,	 1,
	/*- 1110111 ð 119  -*/    7,	 0,
	/*- 1111000 ð 120  -*/    0,	 5,
	/*- 1111001 ð 121  -*/    1,    -6,
	/*- 1111010 ð 122  -*/   -6,    -1,
	/*- 1111011 ð 123  -*/    5,	 0,
	/*- 1111100 ð 124  -*/    0,	-5,
	/*- 1111101 ð 125  -*/   -1,	 6,
	/*- 1111110 ð 126  -*/    6,	 1,
	/*- 1111111 ð 127  -*/   -5,	 0
};


static signed char const SigTab12000[68*2] = {
    /*----- TRAIN ---------------------------------------------------------*/
	/*- AAAAAAAA   0  -*/    -6, -2,
	/*- BBBBBBBB   1  -*/     2, -6,
	/*- CCCCCCCC   2  -*/     6,  2,
	/*- DDDDDDDD   3  -*/    -2,  6,
	/*- 000000 ð   0+4  -*/   7,  1,
	/*- 000001 ð   1  -*/    -5, -1,
	/*- 000010 ð   2  -*/    -1,  5,
	/*- 000011 ð   3  -*/     1, -7,
	/*- 000100 ð   4  -*/    -7, -1,
	/*- 000101 ð   5  -*/     5,  1,
	/*- 000110 ð   6  -*/     1, -5,
	/*- 000111 ð   7  -*/    -1,  7,
	/*- 001000 ð   8  -*/     3, -3,
	/*- 001001 ð   9  -*/    -1,  3,
	/*- 001010 ð  10  -*/     3,  1,
	/*- 001011 ð  11  -*/    -3, -3,
	/*- 001100 ð  12  -*/    -3,  3,
	/*- 001101 ð  13  -*/     1, -3,
	/*- 001110 ð  14  -*/    -3, -1,
	/*- 001111 ð  15  -*/     3,  3,
	/*- 010000 ð  16  -*/     7, -7,
	/*- 010001 ð  17  -*/    -5,  7,
	/*- 010010 ð  18  -*/     7,  5,
	/*- 010011 ð  19  -*/    -7, -7,
	/*- 010100 ð  20  -*/    -7,  7,
	/*- 010101 ð  21  -*/     5, -7,
	/*- 010110 ð  22  -*/    -7, -5,
	/*- 010111 ð  23  -*/     7,  7,
	/*- 011000 ð  24  -*/    -1, -7,
	/*- 011001 ð  25  -*/     3,  7,
	/*- 011010 ð  26  -*/     7, -3,
	/*- 011011 ð  27  -*/    -7,  1,
	/*- 011100 ð  28  -*/     1,  7,
	/*- 011101 ð  29  -*/    -3, -7,
	/*- 011110 ð  30  -*/    -7,  3,
	/*- 011111 ð  31  -*/     7, -1,
	/*- 100000 ð  32  -*/     3,  5,
	/*- 100001 ð  33  -*/    -1, -5,
	/*- 100010 ð  34  -*/    -5,  1,
	/*- 100011 ð  35  -*/     5, -3,
	/*- 100100 ð  36  -*/    -3, -5,
	/*- 100101 ð  37  -*/     1,  5,
	/*- 100110 ð  38  -*/     5, -1,
	/*- 100111 ð  39  -*/    -5,  3,
	/*- 101000 ð  40  -*/    -1,  1,
	/*- 101001 ð  41  -*/     3, -1,
	/*- 101010 ð  42  -*/    -1, -3,
	/*- 101011 ð  43  -*/     1,  1,
	/*- 101100 ð  44  -*/     1, -1,
	/*- 101101 ð  45  -*/    -3,  1,
	/*- 101110 ð  46  -*/     1,  3,
	/*- 101111 ð  47  -*/    -1, -1,
	/*- 110000 ð  48  -*/    -5,  5,
	/*- 110001 ð  49  -*/     7, -5,
	/*- 110010 ð  50  -*/    -5, -7,
	/*- 110011 ð  51  -*/     5,  5,
	/*- 110100 ð  52  -*/     5, -5,
	/*- 110101 ð  53  -*/    -7,  5,
	/*- 110110 ð  54  -*/     5,  7,
	/*- 110111 ð  55  -*/    -5, -5,
	/*- 111000 ð  56  -*/    -5, -3,
	/*- 111001 ð  57  -*/     7,  3,
	/*- 111010 ð  58  -*/     3, -7,
	/*- 111011 ð  59  -*/    -3,  5,
	/*- 111100 ð  60  -*/     5,  3,
	/*- 111101 ð  61  -*/    -7, -3,
	/*- 111110 ð  62  -*/    -3,  7,
	/*- 111111 ð  63  -*/     3, -5
};

static signed char const	 SigTab9600[36*2] = {
    /*----- TRAIN ---------------------------------------------------------*/
	/*- AAAAAAA   0  -*/    -6, -2,
	/*- BBBBBBB   1  -*/     2, -6,
	/*- CCCCCCC   2  -*/     6,  2,
	/*- DDDDDDD   3  -*/    -2,  6,
	/*- 00000 ð   0+4 -*/   -8,	 2,
	/*- 00001 ð   1  -*/   -6,  -4,
	/*- 00010 ð   2  -*/   -4,   6,
	/*- 00011 ð   3  -*/    2,   8,
	/*- 00100 ð   4  -*/    8,  -2,
	/*- 00101 ð   5  -*/    6,	 4,
	/*- 00110 ð   6  -*/    4,  -6,
	/*- 00111 ð   7  -*/   -2,	-8,
	/*- 01000 ð   8  -*/    0,	 2,
	/*- 01001 ð   9  -*/   -6,   4,
	/*- 01010 ð  10  -*/    4,	 6,
	/*- 01011 ð  11  -*/    2,	 0,
	/*- 01100 ð  12  -*/    0,	-2,
	/*- 01101 ð  13  -*/    6,  -4,
	/*- 01110 ð  14  -*/   -4,  -6,
	/*- 01111 ð  15  -*/   -2,   0,
	/*- 10000 ð  16  -*/    0,  -6,
	/*- 10001 ð  17  -*/    2,	-4,
	/*- 10010 ð  18  -*/   -4,	-2,
	/*- 10011 ð  19  -*/   -6,	 0,
	/*- 10100 ð  20  -*/    0,   6,
	/*- 10101 ð  21  -*/   -2,	 4,
	/*- 10110 ð  22  -*/    4,	 2,
	/*- 10111 ð  23  -*/    6,   0,
	/*- 11000 ð  24  -*/    8,	 2,
	/*- 11001 ð  25  -*/    2,   4,
	/*- 11010 ð  26  -*/    4,  -2,
	/*- 11011 ð  27  -*/    2,  -8,
	/*- 11100 ð  28  -*/   -8,	-2,
	/*- 11101 ð  29  -*/   -2,  -4,
	/*- 11110 ð  30  -*/   -4,   2,
	/*- 11111 ð  31  -*/   -2,	 8
};

static signed char const	 SigTab7200[20*2] = {
    /*----- TRAIN ---------------------------------------------------------*/
	/*- AAAAAA    0  -*/    -6, -2,
	/*- BBBBBB    1  -*/     2, -6,
	/*- CCCCCC    2  -*/     6,  2,
	/*- DDDDDD    3  -*/    -2,  6,
	/*- 0000 ð   0+4 -*/     6, -6,
	/*- 0001 ð   1  -*/     -2,  6,
	/*- 0010 ð   2  -*/      6,  2,
	/*- 0011 ð   3  -*/     -6, -6,
	/*- 0100 ð   4  -*/     -6,  6,
	/*- 0101 ð   5  -*/      2, -6,
	/*- 0110 ð   6  -*/     -6, -2,
	/*- 0111 ð   7  -*/      6,  6,
	/*- 1000 ð   8  -*/     -2,	 2,
	/*- 1001 ð   9  -*/      6, -2,
	/*- 1010 ð  10  -*/     -2, -6,
	/*- 1011 ð  11  -*/      2,	 2,
	/*- 1100 ð  12  -*/      2,	-2,
	/*- 1101 ð  13  -*/     -6,  2,
	/*- 1110 ð  14  -*/      2,  6,
	/*- 1111 ð  15  -*/     -2, -2
};

#if 0
static const short RRCF[RRCF_LEN]=
{   // >> 14
    -1, 3, -4, 9, -16, 19, -29, 30, 22, -44,
    240, -1534, 3924, 11133, 3811, -1445, 219, -39, 19, 25,
    -22, 14, -11, 6, -3, 2
};
#endif

static const short RRCF[RRCF_LEN]=
{   // >> 15
     22,   28,   33,   37,   36,   26,    3,  -38,  -97, -170,
   -248, -317, -359, -353, -279, -120,  132,  479,  906, 1392,
   1902, 2397, 2835, 3176, 3388, 3453, 3363, 3128, 2770, 2324,
   1829, 1328,  857,  449,  123, -111, -254, -318, -319, -278,
   -214, -145,  -81,  -32,    2,   21,   29,   31,   29,   26
};

/*---------------------------------------------------------------------*/
static	short	const SINV17[40] =
{   // >> 12 
	0,   641,	 1266,  1860,  2408,  2896,  3314,  3650,  3896,  4046,
 4096,  4046,	 3896,  3650,  3314,  2896,  2408,  1860,  1266,   641,
    0,  -641,	-1266, -1860, -2408, -2896, -3314, -3650, -3896, -4046,
-4096, -4046,   -3896, -3650, -3314, -2896, -2408, -1860, -1266,  -641
};

/*---------------------------------------------------------------------------*\
  \*---------------------------------------------------------------------------*/
void ResetTxIQ(T3x *tp) {
    TXIQ *txiq = &tp->txiq;
	memset (txiq,0,sizeof(TXIQ));
    txiq->ov_cnt = 49;
	switch( tp->pModemFactory->pCurr->rate )
	{
    case 7200:
        msgNoArg("reset tx 7200");
        txiq->scramble = scramble_7200;
        txiq->diff_dec = diff_dec_7200;
        txiq->tx_data = tx7200;
        txiq->SigTab = SigTab7200;
        txiq->len_ones = 0x7; 
        break;
    case 9600:
        msgNoArg("reset tx 9600");
        txiq->scramble = scramble_9600;
        txiq->diff_dec = diff_dec_9600;
        txiq->tx_data = tx9600;
        txiq->SigTab = SigTab9600;
        txiq->len_ones = 0xf; 
        break;
 	case 12000:
        msgNoArg("reset tx 12000");
        txiq->scramble = scramble_12000;
        txiq->diff_dec = diff_dec_12000;
        txiq->tx_data = tx12000;
        txiq->SigTab = SigTab12000;
        txiq->len_ones = 0x1f; 
        break;
 	case 14400:
    default:
        msgNoArg("reset tx 14400");
        txiq->scramble = scramble_14400;
        txiq->diff_dec = diff_dec_14400;
        txiq->tx_data = tx14400;
        txiq->SigTab = SigTab14400;
        txiq->len_ones = 0x3f; 
    }
}

/* QAM für 12000 */
void TxgenIQ(T3x *tp, int bits){
    int i,k,outRe,outIm;
    int flag = 1;
    unsigned short rrcf_cnt;
    TXIQ *txiq = &tp->txiq;

    if (!txiq->SigTab)
        return; // todo co besser?
    for(i = 0; i < 10; i++) {
        // I,Q oder Nullen einfügen
        if(flag) {
            txiq->TxReTDL[txiq->t_cnt] = ((int) txiq->SigTab[bits << 1]);
            txiq->TxImTDL[txiq->t_cnt] = ((int) txiq->SigTab[(bits << 1) + 1]);
            flag = 0;
            txiq->t_cnt--;
            if (txiq->t_cnt < 0)
                txiq->t_cnt = 4;
        }
        txiq->ov_cnt = (txiq->ov_cnt + 1) % RRCF_LEN;
        // Decimation jeder 3. Wert 
        if(txiq->decimator) { 
            txiq->decimator++; 
            if(txiq->decimator == 3) txiq->decimator = 0; 
            continue;
        }
        txiq->decimator++; 
        // Filter
        outRe = outIm =0;
        rrcf_cnt = txiq->ov_cnt;
        for(k = 0; k < RRCF_LEN_NZ_V17; k++) {
            outRe += txiq->TxReTDL[k] * RRCF[rrcf_cnt];
            outIm += txiq->TxImTDL[k] * RRCF[rrcf_cnt];
            rrcf_cnt = (rrcf_cnt + 10) % RRCF_LEN;
        }
        // I*cos + Q*sin
        outRe *= SINV17[txiq->phi];
        outIm *= SINV17[(txiq->phi + 10) % 40];
        outRe = (outRe  + outIm ) >> 14;    // todo co 15
        txiq->phi = (txiq->phi + 9) % 40;
        //infomsg("%d  \n",outRe);
        txAnalENQshort(tp, outRe); 
    }    
}

/*=====================================================================*\
\*=====================================================================*/
static	void txV17_SEX( T3x *tp, int TX0 )
{
    TxgenIQ(tp, TX0);
}

/* Scrambler für 14400 */
static int	scramble_14400 ( TXHSPEED *ax, int bits6 )
{
    int SI;
	SI	     = ax->ScramBuf;
	bits6	     = (int) ((( SI >> 12 ) ^ ( SI >> 17 ) ^ bits6 ) & 0x3f );
	ax->ScramBuf = ( SI << 6 ) | bits6;
    return bits6;
}

/* Scrambler für 12000 */
static int	scramble_12000 ( TXHSPEED *ax, int bits5 )
{
    int SI;
	SI	     = ax->ScramBuf;
	bits5	     = (int) ((( SI >> 13 ) ^ ( SI >> 18 ) ^ bits5 ) & 0x1f );
	ax->ScramBuf = ( SI << 5 ) | bits5;
    return bits5;
}

/* Scrambler für 9600 */
static int	scramble_9600 ( TXHSPEED *ax, int bits4 )
{
    int SI;
	SI	     = ax->ScramBuf;
	bits4	     = (int) ((( SI >> 14 ) ^ ( SI >> 19 ) ^ bits4 ) & 0x0f );
	ax->ScramBuf = ( SI << 4 ) | bits4;
    return bits4;
}

/* Scrambler für 7200 */
static int	scramble_7200 ( TXHSPEED *ax, int bits3 )
{
    int SI;
	SI	     = ax->ScramBuf;
	bits3	     = (int) ((( SI >> 15 ) ^ ( SI >> 20 ) ^ bits3 ) & 0x07 );
	ax->ScramBuf = ( SI << 3 ) | bits3;
    return bits3;
}

/* Differential decoder für 14400 */
static int diff_dec_14400 ( TXHSPEED *ax, int bits, int *TX0)
{
    *TX0 = DIFFC[ (( bits & 0x30 ) >> 2) | ax->DY1 ];
	ax->DY1 = *TX0 >> 4;
	bits = ( bits & 0x0f ) | (*TX0) | ( ax->r1 << 6 );
    return REVBYTE[bits] >> 1;
}

/* Differential decoder für 12000 */
static int diff_dec_12000 ( TXHSPEED *ax, int bits, int *TX0)
{
    *TX0 = DIFFC[ (( bits & 0x18 ) >> 1 ) | ax->DY1 ];
	ax->DY1 = *TX0 >> 4;
	bits = ( bits & 0x07 ) | (*TX0 >> 1) | ( ax->r1 << 5 );
    return REVBYTE[bits] >> 2;
}

/* Differential decoder für 9600 */
static int diff_dec_9600 ( TXHSPEED *ax, int bits, int *TX0)
{
    *TX0 = DIFFC[ (( bits & 0xc )) | ax->DY1 ];
	ax->DY1 = *TX0 >> 4;
	bits = ( bits & 0x03 ) | (*TX0 >> 2) | ( ax->r1 << 4 );
    return REVBYTE[bits] >> 3;
}

/* Differential decoder für 7200 */
static int diff_dec_7200 ( TXHSPEED *ax, int bits, int *TX0)
{
    *TX0 = DIFFC[ (( bits & 0x6 ) << 1) | ax->DY1 ];
	ax->DY1 = *TX0 >> 4;
	bits = ( bits & 0x01 ) | (*TX0 >> 3) | ( ax->r1 << 3 );
    return REVBYTE[bits] >> 4;
}

/*=====================================================================*\
Scrambler Polynom x-18 ^ x-23
\*=====================================================================*/
static	void	txV17_Scram ( T3x *tp, TXHSPEED *ax, int bits )
{
	int	DY1, DY2, TX0, TX1, TX2;
    TXIQ *txiq = &tp->txiq;

	/*----- Scrambler -----------------------------------------------------*/
    if (txiq->scramble)
        bits = txiq->scramble(ax, bits);
	/*----- Differential Encoder( 2 MS-Bits ) -----------------------------*/
    if (txiq->diff_dec) {
        bits = txiq->diff_dec(ax, bits, &TX0);  

        /*----- Register updaten ----------------------------------------------*/
        DY1 = ( TX0 >> 5 ) & 0x01;
        DY2 = ( TX0 >> 4 ) & 0x01;
        TX1  = ax->r2;
        TX2  = ax->r3;
        ax->r3 = ax->r1;
        ax->r2 = (  TX2 ^ ( DY1 ^ DY2) ^ (ax->r1 & (ax->r2 ^ DY2)) );
        ax->r1 = (( TX1 ^   DY2 ) ^ ( DY1 & ax->r1 ) );
    }    
    TxgenIQ(tp, bits + 4);
}

/*=====================================================================*\
Trainscrambler Vorbesetzung  010.1010  0x2a
Scrambler Polynom x-18 ^ x-23 fr Training
Vorbesetzung : 0x2ecdd5l
\*=====================================================================*/
static int	trainSegV17	( unsigned long *scram, int di )
{
	int sex;

	/*---------------------------------------------------------------------*/
	sex    = (int) ((( *scram >> 16 ) ^ ( *scram >> 21 ) ^ di ) & 0x03 );
	*scram = ( *scram << 2 ) | sex;
	return( sex );
}
/*=====================================================================*\
Trainingsphase
!! keine breaks notwendig
\*=====================================================================*/
static	unsigned char TSIG1[4]= { v17TRAIN_C, v17TRAIN_D, v17TRAIN_B, v17TRAIN_A};

/*----- static	unsigned char Bridge[8] = { 00, 00, 00, 02, 00, 02, 00, 02 }; -----*/
static	unsigned char Bridge[8] = { 00, 00, 00, 01, 00, 01, 00, 01 };
static	unsigned char BridgeZ[64] =
{
	v17TRAIN_B, v17TRAIN_B, v17TRAIN_C, v17TRAIN_D, v17TRAIN_D, v17TRAIN_A, v17TRAIN_D, v17TRAIN_B, v17TRAIN_A, v17TRAIN_C,
	v17TRAIN_A, v17TRAIN_D, v17TRAIN_A, v17TRAIN_C, v17TRAIN_D, v17TRAIN_B, v17TRAIN_C, v17TRAIN_A, v17TRAIN_A, v17TRAIN_C,
	v17TRAIN_D, v17TRAIN_A, v17TRAIN_D, v17TRAIN_C, v17TRAIN_B, v17TRAIN_C, v17TRAIN_B, v17TRAIN_C, v17TRAIN_B, v17TRAIN_B,
	v17TRAIN_A, v17TRAIN_C, v17TRAIN_B, v17TRAIN_D, v17TRAIN_C, v17TRAIN_C, v17TRAIN_A, v17TRAIN_D, v17TRAIN_C, v17TRAIN_B,
	v17TRAIN_C, v17TRAIN_D, v17TRAIN_D, v17TRAIN_C, v17TRAIN_A, v17TRAIN_C, v17TRAIN_C, v17TRAIN_C, v17TRAIN_A, v17TRAIN_D,
	v17TRAIN_C, v17TRAIN_A, v17TRAIN_D, v17TRAIN_C, v17TRAIN_C, v17TRAIN_B, v17TRAIN_C, v17TRAIN_A, v17TRAIN_A, v17TRAIN_A,
	v17TRAIN_D, v17TRAIN_D, v17TRAIN_A, v17TRAIN_A
};
/*=====================================================================*\
\*=====================================================================*/
#define RUHE_FIFO_SIZE 64

void txV17Train( T3x *tp )
{
	TXHSPEED    *pAX = &tp->ms.txh;
	int			di, toSend;
	short	RUHE_FIFO[ RUHE_FIFO_SIZE ];

	assert( tp->TRAIN_PHASE >= 0 );
	assert( tp->TRAIN_PHASE <= 8 );
	assert( tp->TRAIN_PHASE != 1 );
	assert( tp->TRAIN_PHASE != 2 );

	switch( tp->TRAIN_PHASE )
	{
	case 0 :
        ResetTxIQ(tp);
		txHighInit( tp );
		pAX->SINP		= 0;
		//pAX->DataLen	= tp->TRAIN_TCF ? 25 * 8  : 80 * 8;
		pAX->DataLen	= 75 * 8; // 75 ms Pause
		//tp->TRAIN_PHASE = 1;
		tp->TRAIN_PHASE = 3;	// Peter: without case 1 and case 3, no echo protecotor tone, we could not
								//  not successfullyl implement it 
		infomsg( "txV17Train %d Baud %s", tp->pModemFactory->pCurr->rate, tp->TRAIN_TCF ? "TCF\n" : "\n" );

#if 0  	// Peter
	case 1 : // Ruhe
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > nMSIZE ) return 1;
			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   2;
		pAX->DataLen	= 200 * 8; // 250 bis 400 msec EchoProtector

	case 2: // Echo Protector Tone raus
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > nMSIZE ) return 1;
			GenEchoProtectorTone( tp, &pAX->SINP, RUHE_FIFO, RUHE_FIFO_SIZE );
			pAX->DataLen -= RUHE_FIFO_SIZE;
		}
		pAX->SINP		= 0;
		pAX->DataLen	= 25 * 8;
		tp->TRAIN_PHASE = 3;
#endif

		/*------- 25 msec kein Träger -> 48 SymbolIntervalle ------------------*/
	case 3 :
		memset( RUHE_FIFO, 0, sizeof( RUHE_FIFO ));
		while( pAX->DataLen > 0 )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
                return;
			toSend = pAX->DataLen;
			if(toSend > RUHE_FIFO_SIZE) 
                toSend = RUHE_FIFO_SIZE;
			txAnalENQ( tp, RUHE_FIFO, toSend );
			pAX->DataLen -= toSend;
		}
		tp->TRAIN_PHASE =   4;
		pAX->DataLen	= 256;

/*------- 256 Wechsel A/B -----------------------------------------------*/
	case 4 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
			{
                return;
			}
			txV17_SEX( tp, v17TRAIN_A );
			txV17_SEX( tp, v17TRAIN_B );
			pAX->DataLen -= 2;
		}
		pAX->ScramBuf	= 0x2ecdd5l;
		tp->TRAIN_PHASE = 5;
		pAX->DataLen	= tp->TRAIN_TCF ? 2976 : 38;

		/*------- 2976 Equalizer training signal ------------------------------*/
	case 5 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT )
               return;
			di = trainSegV17(	&pAX->ScramBuf, 0x03 );
			txV17_SEX( tp, TSIG1[ di ] );

			pAX->DataLen--;
		}
		tp->TRAIN_PHASE = 6;
		pAX->DataLen	= tp->TRAIN_TCF ? 64 : 0;
		pAX->COSP       = 0;

		/*------- 8 * 16 Bit Bridge signal ------------------------------------*/
	case 6 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
                return;
			di = trainSegV17( &pAX->ScramBuf, Bridge[ pAX->COSP & 0x07 ] );
			txV17_SEX( tp, BridgeZ[ pAX->COSP++ ] );
			pAX->DataLen--;
		}
		pAX->DataLen		 = 48;
		tp->TRAIN_PHASE =  7;
		pAX->r1 = pAX->r2 = pAX->r3 =  0;
		pAX->DY1 = tp->TRAIN_TCF ? 2 : 0; /*----- !!! (mb) -----*/

		/*------- 48 Scrambled ones -------------------------------------------*/
	case 7 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
                return;
			txV17_Scram( tp, pAX, tp->txiq.len_ones);
			pAX->DataLen--;
		}
		//pAX->DataLen		 = tp->TRAIN_TCF ? 3300 : 0;		// Hier mehr als 3300
		pAX->DataLen		 = tp->TRAIN_TCF ? 3400 : 0;
		tp->TRAIN_PHASE = 8;

		/*------- TCF 1.5 sec ñ 10% scrambled 0s -> 3600 SEXTBITS - 10 % -----*/
	case 8 :
		while( pAX->DataLen )
		{
			if( AQDataFILL(tp) > AQ_SETPOINT ) 
                return;
			txV17_Scram( tp, pAX, 0x00 );
			pAX->DataLen--;
		}
		/*---------------- Training finished ----------------------------------*/ 
		if( tp->TRAIN_TCF ) 
		{
			txFUNC_Off( tp, CDS( "txTrain(), end of long training" ) );
			infomsg( "TCF %d finished TX-FUNC : NULL!!", tp->pModemFactory->pCurr->rate);

			Call( tp, T30_TXTRAIN_END, CDS( "txTrain() T30_TXTRAIN_END" ) );

		}
		else
		{
			txFUNC_Set( tp, tp->txiq.tx_data, CDS( "tp->txiq.tx_data, txV17Train" ) );

#if 0
			if( !tp->actualCaps.ECM )
			{
				infomsg( "TX-FUNC : TX%d! ohne ECM", tp->pModemFactory->pCurr->rate);
				/* Peter Voigt: Auf Andreas' Anraten herausgenommen */
                 
				memset( RUHE_FIFO, 0x00, sizeof( RUHE_FIFO ) ); // Zeit kompensieren bis Gateway Daten hat !!
				for( i = 0; i < 10; i++ )
                    TXDataENQU( tp, RUHE_FIFO,  sizeof( RUHE_FIFO ) );
			}
			else infomsg( "TX-FUNC : TX%d! mit ECM", tp->pModemFactory->pCurr->rate);
#endif
            if (tp->txFUNC)
                tp->txFUNC( tp );
		}
	}
    return;
}

/*=====================================================================*\
\*=====================================================================*/
static void	tx14400  ( T3x *tp )
{
	TXHSPEED  *Pax = &tp->ms.txh;
	int b1, b2;
	int bTxDataQFilled	= 1;

    /*---------------------------------------------------------------------*/
    while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
    {
        b1 = ( TXDataDEQ1( tp ) );
        if( b1 < 0 )
        {
            bTxDataQFilled	= 0;
            TxRate_OnTxDataQEmpty( tp );
			return;
        }

		b1 &= 0x0ff;
		txV17_Scram( tp, Pax,	b1 >> 2 );

		b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b1 & 0x03 ) << 4 )
			| (( b2 & 0xf0 ) >> 4 ) );

		b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b2 & 0x0f ) << 2 )
			| (( b1 & 0xc0 ) >> 6 ) );
		txV17_Scram( tp, Pax,	 b1 );

	}
}
/*=====================================================================*\
\*=====================================================================*/
static void	tx12000  ( T3x *tp)
{
	TXHSPEED  *Pax = &tp->ms.txh;
	int b1, b2;
	int bTxDataQFilled	= 1;

    /*---------------------------------------------------------------------*/
    while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
    {
        b1 = ( TXDataDEQ1( tp ) );
        if( b1 < 0 )
        {
            bTxDataQFilled	= 0;
            TxRate_OnTxDataQEmpty( tp );
			return;
        }

		b1 &= 0x0ff;
		txV17_Scram( tp, Pax,	b1 >> 3 );

		b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b1 & 0x07 ) << 2 )
			| (( b2 & 0xc0 ) >> 6 ) );
		txV17_Scram( tp, Pax,	(b2 & 0x3e) >> 1);

		b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b2 & 0x01 ) << 4 )
			| (( b1 & 0xf0 ) >> 4 ) );

		b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b1 & 0x0f ) << 1 )
			| (( b2 & 0x80 ) >> 7 ) );
		txV17_Scram( tp, Pax,	(b2 >> 2) & 0x1f );

		b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b2 & 0x03 ) << 3 )
			| (( b1 & 0xe0) >> 5 ) );
		txV17_Scram( tp, Pax,	 b1 );
	}
}

/*=====================================================================*\
  \*=====================================================================*/
static void	tx9600  ( T3x *tp )
{
    TXHSPEED  *Pax = &tp->ms.txh;
    int b1;
	int bTxDataQFilled	= 1;

    /*---------------------------------------------------------------------*/
    while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
    {
        b1 = ( TXDataDEQ1( tp ) );
        if( b1 < 0 )
        {
            bTxDataQFilled	= 0;
            TxRate_OnTxDataQEmpty( tp );
			return;
        }

        b1 &= 0x0ff;
        txV17_Scram( tp, Pax,	b1 >> 4 );
        txV17_Scram( tp, Pax,	 b1  );
    }
}

/*=====================================================================*\
  \*=====================================================================*/
static void	tx7200  ( T3x *tp )
{
    TXHSPEED  *Pax = &tp->ms.txh;
    int b1, b2;
	int bTxDataQFilled	= 1;

    /*---------------------------------------------------------------------*/
    while( ( AQDataFILL(tp) < AQ_SETPOINT ) && bTxDataQFilled )
    {
        b1 = ( TXDataDEQ1( tp ) );
        if( b1 < 0 )
        {
            bTxDataQFilled	= 0;
            TxRate_OnTxDataQEmpty( tp );
			return;
        }

        b1 &= 0x0ff;
        txV17_Scram( tp, Pax,	b1 >> 5 );
        txV17_Scram( tp, Pax,	b1 >> 2 );
		b2 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b1 & 0x03 ) << 1 )
			| (( b2 & 0x80 ) >> 7 ) );

        txV17_Scram( tp, Pax,	 b2 >> 4 );
        txV17_Scram( tp, Pax,	 b2 >> 1 );
		b1 = ( TXDataDEQ1( tp ) ) & 0x0ff;
		txV17_Scram( tp, Pax, (( b2 & 0x01 ) << 2 )
			| (( b1 & 0xc0 ) >> 6 ) );
        txV17_Scram( tp, Pax,	b1 >> 3 );
        txV17_Scram( tp, Pax,	b1 );
    }
}
