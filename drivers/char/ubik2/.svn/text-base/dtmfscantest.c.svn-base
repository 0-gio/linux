/*--------------------------------------------------------------------------------*\
 * DTMF-Scan-Tester
 *
    ITU-T Q.23
                                                           NOTES
1          ITU-T Recommendation Q.23 was published in Fascicle VI.1 of the Blue Book. This file is an extract from the
Blue Book. While the presentation and layout of the text might be slightly different from the Blue Book version, the
contents of the file are identical to the Blue Book version and copyright conditions remain unchanged (see below).
2          In this Recommendation, the expression “Administration” is used for conciseness to indicate both a
telecommunication administration and a recognized operating agency.
                                                     © ITU 1988, 1993
All rights reserved. No part of this publication may be reproduced or utilized in any form or by any means, electronic or
mechanical, including photocopying and microfilm, without permission in writing from the ITU.
Recommendation Q.23
Fascicle VI.1 - Rec. Q.23
                                     TECHNICAL FEATURES OF PUSH-BUTTON TELEPHONE SETS
1                       The introduction of push-buttons on telephone sets may have an effect on the operation of international
circuits:
                      a)    owing to the greater dialling speed, the post-dialling may be longer, since national and international
                            networks will only be gradually adapted to allow for this greater speed;
                      b)    when pressing the buttons after an international call has been set up, the signalling frequencies for push-
                            button sets may cause interference to foreign signalling systems on the connection. However, the
                            subscriber can be warned of the possible disadvantages of touching the buttons in conditions different
                            from those prescribed.
2                       There can be no doubt that, owing to the high dialling speed which can be obtained with push-button sets,
their use is bound to spread widely and rapidly and it is desirable for the signalling methods for such sets to be
internationally standardized.
                      One factor in favour of such standardization is the advantage it offers for countries which have to import their
equipments from various other countries. This argument, admittedly, applies to any type of telephone equipment.
                      Other advantages of standardization are:
                      -     the possibility of using the push-button of such sets for signalling directly from one subscriber to another
                            subscriber via a national and/or international connection;
                      -     the standardized allocation of signalling frequencies for push-button sets facilitates the choice of
                            signalling frequencies in the frequency band of a telephone circuit for any other use (data transmission,
                            telephone signalling system, etc.) for which provision might have to be made. The risk of mutual
                            interference among the signalling systems (see Recommendation Q.25) makes it necessary to have an
                            orderly arrangement of the spectrum of frequencies used for signalling.
3                       The general use of push-button sets for purposes other than telephone dialling is envisaged by some
Administrations. However, some Administrations observe that it would seem advisable to reserve such uses for a
network of relatively limited extent; in their view the reliability of standards for data transmission should not make any
demands on the push-button set system other than those required for the transmission of telephone numerical
information to the local exchange, if the design of push-button sets is to remain within economical limits compatible
with their widespread use.
                      However, the CCITT considered, at Mar del Plata in 1968 that, even if the transmission of data from a push-
button telephone set is at present to be envisaged in international traffic on a limited scale only, it would nonetheless be
wise not to rule out the possibility of such transmission of data on a general scale.
4                       In choosing a signalling system for push-button sets, Administrations may be guided by conditions which
vary considerably from one country to another. Economic considerations may, for instance, lead them to prefer a direct
current system which might be less expensive than a voice-frequency system. The numerical dialling information
would then be transmitted only as far as the telephone exchange to which the subscriber is connected. There are no
tones that could affect the connection after its establishment. Data would not be transmitted from the push-button sets
unless a suitable converter were used in the exchange.
                      Standardization of a direct current system for signalling from push-button sets does not seem justified at the
international level; it may depend on the conditions peculiar to the local networks of the country concerned.
5                       The signalling system for push-button sets recommended by the CCITT applies solely to voice-frequency
signals.
                                                                                                    Fascicle VI.1 - Rec. Q.23        1
         A multifrequency code for such signalling is recommended in which the dialling signal is composed of two
frequencies emitted simultaneously when a button is pressed. It is planned to have 10 decimal digits and 6 reserve
signals, making 16 signals in all. The two frequencies composing each signal are taken from two mutually exclusive
frequency groups of four frequencies each, a code known as the "2 (1/4) code".
6          The low group frequencies of this 2 (1/4) code are:
                                                   697, 770, 852, 941 Hz.
         The high group frequencies are:
                                             1209, 1336, 1477 and 1633 Hz.
         The allocation of frequencies to the various digits and symbols of a push-button set appears in Figure 1/Q.23.
7          The frequency variation tolerances and the permissible intermodulation products are defined as follows:
7.1        each transmitted frequency must be within ± 1.8% of the nominal frequency;
7.2        the total distortion products (resulting from harmonics or intermodulation) must be at least 20 dB below the
fundamental frequencies.
8          The CCITT determined, at Mar del Plata in 1968, that it was not practicable to specify a standardization of
the levels for the frequencies transmitted when a push-button is pressed, as these level conditions depend essentially on
national transmission plans which are not the same in all countries.
         However, the sending level conditions must be such that on an international connection they do not exceed the
values specified in Recommendation Q.16 (maximum permissible value for the absolute power level of a signalling
pulse).
\*--------------------------------------------------------------------------------*/

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include <math.h>
#include <stdio.h>

static const signed short sinus_5hz_32767[] = {
         32,    160,    289,    418,    546,    675,    804,    932,   1061,   1190,   1318,   1447,   1575,   1704,   1832,   1961,
       2089,   2218,   2346,   2474,   2603,   2731,   2859,   2987,   3115,   3243,   3371,   3499,   3627,   3755,   3883,   4011,
       4138,   4266,   4394,   4521,   4648,   4776,   4903,   5030,   5157,   5284,   5411,   5538,   5665,   5792,   5918,   6045,
       6171,   6298,   6424,   6550,   6676,   6802,   6928,   7053,   7179,   7305,   7430,   7555,   7680,   7805,   7930,   8055,
       8180,   8304,   8429,   8553,   8677,   8801,   8925,   9049,   9172,   9296,   9419,   9542,   9665,   9788,   9911,  10034,
      10156,  10278,  10400,  10522,  10644,  10766,  10887,  11008,  11130,  11250,  11371,  11492,  11612,  11732,  11853,  11972,
      12092,  12212,  12331,  12450,  12569,  12688,  12806,  12925,  13043,  13161,  13278,  13396,  13513,  13630,  13747,  13864,
      13981,  14097,  14213,  14329,  14444,  14560,  14675,  14790,  14905,  15019,  15133,  15247,  15361,  15475,  15588,  15701,
      15814,  15926,  16039,  16151,  16263,  16374,  16486,  16597,  16707,  16818,  16928,  17038,  17148,  17258,  17367,  17476,
      17585,  17693,  17801,  17909,  18017,  18124,  18231,  18338,  18444,  18551,  18657,  18762,  18868,  18973,  19077,  19182,
      19286,  19390,  19494,  19597,  19700,  19802,  19905,  20007,  20109,  20210,  20311,  20412,  20513,  20613,  20713,  20812,
      20911,  21010,  21109,  21207,  21305,  21403,  21500,  21597,  21693,  21790,  21886,  21981,  22077,  22171,  22266,  22360,
      22454,  22548,  22641,  22734,  22826,  22918,  23010,  23102,  23193,  23283,  23374,  23464,  23553,  23643,  23732,  23820,
      23908,  23996,  24084,  24171,  24257,  24344,  24430,  24515,  24600,  24685,  24770,  24854,  24937,  25021,  25104,  25186,
      25268,  25350,  25431,  25512,  25593,  25673,  25753,  25832,  25911,  25990,  26068,  26146,  26223,  26300,  26376,  26453,
      26528,  26604,  26679,  26753,  26827,  26901,  26974,  27047,  27119,  27191,  27263,  27334,  27405,  27475,  27545,  27615,
      27684,  27752,  27820,  27888,  27956,  28023,  28089,  28155,  28221,  28286,  28351,  28415,  28479,  28542,  28605,  28668,
      28730,  28791,  28853,  28913,  28974,  29034,  29093,  29152,  29211,  29269,  29326,  29383,  29440,  29496,  29552,  29608,
      29663,  29717,  29771,  29825,  29878,  29930,  29982,  30034,  30085,  30136,  30186,  30236,  30285,  30334,  30383,  30431,
      30478,  30525,  30572,  30618,  30663,  30709,  30753,  30797,  30841,  30884,  30927,  30969,  31011,  31053,  31093,  31134,
      31174,  31213,  31252,  31290,  31328,  31366,  31403,  31439,  31475,  31511,  31546,  31581,  31615,  31648,  31681,  31714,
      31746,  31778,  31809,  31839,  31870,  31899,  31928,  31957,  31985,  32013,  32040,  32067,  32093,  32119,  32144,  32169,
      32193,  32217,  32240,  32263,  32285,  32307,  32328,  32349,  32369,  32389,  32408,  32427,  32445,  32463,  32480,  32497,
      32513,  32529,  32544,  32559,  32573,  32587,  32600,  32613,  32625,  32637,  32648,  32659,  32669,  32679,  32688,  32697,
      32705,  32713,  32720,  32726,  32733,  32738,  32743,  32748,  32752,  32756,  32759,  32762,  32764,  32766,  32767,  32767,
      32767    
};
/*--------------------------------------------------------------------------------*\
 * 5 Hz-Schritte
\*--------------------------------------------------------------------------------*/

#define QUANT_FREQ(a) (((a)+3) / 5)
#define SINTAB_QUADRANT() (sizeof(sinus_5hz_32767)/ sizeof(short) -1)
#define SINTAB(a) (sinus_5hz_32767[a])

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline signed short freqval(unsigned short tonefreq, unsigned short *startfreq) {
    unsigned int actfreq;
    if(tonefreq == 0) {
        /*--- DC-frei ---*/
        return 0;
    }
    actfreq = *startfreq;
    *startfreq += tonefreq;
    if(*startfreq >= (SINTAB_QUADRANT() * 4)) {
        *startfreq -= (SINTAB_QUADRANT() * 4);
    }
    /*--- actfreq = *startfreq; ---*/
    /*--- printf("freqval(%d, %d, %ld)\n", tonefreq, actfreq, SINTAB_QUADRANT()); ---*/
    if(actfreq < SINTAB_QUADRANT()) {
        return SINTAB(actfreq);  /*--- erste Quadrant ---*/
    } else if(actfreq < (SINTAB_QUADRANT() * 2)) {
        /*--- printf("quad2(%d, %d)\n", 2 * SINTAB_QUADRANT() - actfreq, SINTAB(2 * SINTAB_QUADRANT() - actfreq)); ---*/
        return SINTAB(2 * SINTAB_QUADRANT() - actfreq); /*--- zweite Quadrant ---*/
    } else if(actfreq < (SINTAB_QUADRANT() * 3)) {
        /*--- printf("quad3(%d)\n", actfreq - (2 * SINTAB_QUADRANT())); ---*/
        return -SINTAB(actfreq - (2 * SINTAB_QUADRANT()));  /*--- dritte Quadrant ---*/
    } else if(actfreq < (SINTAB_QUADRANT() * 4)) {
        /*--- printf("quad4(%d)\n", 4 * SINTAB_QUADRANT() - actfreq ---*/
        return -SINTAB(4 * SINTAB_QUADRANT() - actfreq); /*--- vierte Quadrant ---*/
    }
    assert(0);
    return 0;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _dtmftonestruct {
    unsigned short tonefreq1;   
    unsigned short tonefreq2;   
} gdtmftone[20] = {
    {QUANT_FREQ(697), QUANT_FREQ(1209)},   /*--- 1 ---*/
    {QUANT_FREQ(697), QUANT_FREQ(1336)},   /*--- 2 ---*/
    {QUANT_FREQ(697), QUANT_FREQ(1477)},   /*--- 3 ---*/

    {QUANT_FREQ(770), QUANT_FREQ(1209)},   /*--- 4 ---*/
    {QUANT_FREQ(770), QUANT_FREQ(1336)},   /*--- 5 ---*/
    {QUANT_FREQ(770), QUANT_FREQ(1477)},   /*--- 6 ---*/

    {QUANT_FREQ(852), QUANT_FREQ(1209)},   /*--- 7 ---*/
    {QUANT_FREQ(852), QUANT_FREQ(1336)},   /*--- 8 ---*/
    {QUANT_FREQ(852), QUANT_FREQ(1477)},   /*--- 9 ---*/

    {QUANT_FREQ(941), QUANT_FREQ(1336)},   /*--- 0 ---*/

    {QUANT_FREQ(941), QUANT_FREQ(1209)},   /*--- * ---*/
    {QUANT_FREQ(941), QUANT_FREQ(1477)},   /*--- # ---*/

    {QUANT_FREQ(697), QUANT_FREQ(1633)},   /*--- A ---*/
    {QUANT_FREQ(770), QUANT_FREQ(1633)},   /*--- B ---*/
    {QUANT_FREQ(852), QUANT_FREQ(1633)},   /*--- C ---*/
    {QUANT_FREQ(941), QUANT_FREQ(1633)},   /*--- D ---*/

    {QUANT_FREQ(2130),QUANT_FREQ(2750)},   /*--- T ---*/
    {QUANT_FREQ(0),   QUANT_FREQ(425)},    /*--- p ---*/
    {QUANT_FREQ(0),   QUANT_FREQ(450)},    /*--- q ---*/
    {QUANT_FREQ(425), QUANT_FREQ(450)},    /*--- s ---*/
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void ced_testtone(int abweich, int gain, unsigned short *startfreq, signed short *buffer, unsigned int length) {
    unsigned int i;
    for (i = 0; i < length / sizeof(short); i++) {
        signed int val;
        val =  freqval(QUANT_FREQ(2100) + (abweich * QUANT_FREQ(2100)) / 1000 , startfreq);
        buffer[i] =  (short)((long)(val * gain) / 1000);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dtmf_testtone(struct _dtmftonestruct *pdtmf, int abweich, int gain, unsigned short *startfreq1, unsigned short *startfreq2, signed short *buffer, unsigned int length) {
    unsigned int i;
    for (i = 0; i < length / sizeof(short); i++) {
        signed int val1, val2;
        val1 =  freqval(pdtmf->tonefreq1 + (abweich * pdtmf->tonefreq1) / 1000 , startfreq1);
        val2 =  freqval(pdtmf->tonefreq2 + (abweich * pdtmf->tonefreq2) / 1000 , startfreq2);
        val2 += val2 / 4; 
        val1 -= val1 / 32; 
        buffer[i] =  (short)((long)((val1 + val2) * gain) / 1000);
    }
}
int digit;
int solldtmf;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmf_indication(unsigned char slot_idx, unsigned char dtmf){
    digit = dtmf;
}
/*-------------------------------------------------------------------------------------*\
 * Wandelt Tabellenentry + 1 in ASSCI_wert
 * Fehler: Space
\*-------------------------------------------------------------------------------------*/
char pcmroute_dtmf_getchar(unsigned char dtmf_id) {
    char id = ' ';
    
    if(dtmf_id >= 1 && dtmf_id <= 9) {
        id = dtmf_id + '0';
    } else if(dtmf_id == 10){
        id = '0';
    } else if(dtmf_id == 11){
        id = '*';
    } else if(dtmf_id == 12){
        id = '#';
    } else if ( dtmf_id >= 13 && dtmf_id <= 16 ) {
        id = dtmf_id + 'A' - 13 ;
    } else if(dtmf_id == 17) {
        id = 'T';
    } else if(dtmf_id == 18) {
        id = 'P';
    } else if(dtmf_id == 19) {
        id = 'Q';
    } else if(dtmf_id == 20) {
        id = 'S';
    }
    return id;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int cedtest(char *file, int abweich, int gain) {
    struct _pcmroute_dtmfscan dtmfscan;
    unsigned char rxbuf[LIN_TRANSFER_SIZE];
    unsigned short StartFreq = 0, SampleIdx = 0;
    memset(&dtmfscan, 0, sizeof(dtmfscan));
    FILE *fw;
    fw = fopen(file, "wb");
    solldtmf = 'Y';
    digit = 0;
    dtmfscan.CodecParam   = (uint32)-1;
    while(SampleIdx < 3400 * 8) {
        unsigned short rxlen = LIN_TRANSFER_SIZE;
        unsigned char *prxbuf = rxbuf;
        if(SampleIdx < 3000 * 8) {
            ced_testtone(abweich, gain, &StartFreq, (short *)rxbuf, sizeof(rxbuf));
        } else {
            memset(rxbuf, 0, sizeof(rxbuf));
        }
        SampleIdx += LIN_TRANSFER_SIZE / sizeof(short);
        if(fw)fwrite(rxbuf, LIN_TRANSFER_SIZE, 1, fw);
        pcmroute_dtmfscan(&dtmfscan, SLOT_LIN, &prxbuf, &rxlen);
    }
    /*--- printf("out: %c %c\n", digit, solldtmf); ---*/
    return digit != solldtmf;
}
/*--------------------------------------------------------------------------------*\
 * msec Genauigkeit  +-8msec 
\*--------------------------------------------------------------------------------*/
static int dtmftest(unsigned int idx, int abweich, int gain, int msec) {
    struct _pcmroute_dtmfscan dtmfscan;
    unsigned char rxbuf[LIN_TRANSFER_SIZE];
    unsigned short StartFreq1 = 0, StartFreq2 = 0, SampleIdx = 0;
    memset(&dtmfscan, 0, sizeof(dtmfscan));

static FILE *fw;
if(fw == NULL) fw = fopen("dtmf_out.pcm", "wb");
    dtmfscan.CodecParam   = (uint32)-1;
    digit = 0;
    solldtmf  = pcmroute_dtmf_getchar(idx+1);
    if(solldtmf == ' ') {
        return -1;
    }  
    while(SampleIdx < msec * 8) {
        unsigned short rxlen = LIN_TRANSFER_SIZE;
        unsigned char *prxbuf = rxbuf;
        dtmf_testtone(&gdtmftone[idx], abweich, gain, &StartFreq1, &StartFreq2, (short *)rxbuf, sizeof(rxbuf));
        SampleIdx += LIN_TRANSFER_SIZE / sizeof(short);
if(fw)fwrite(rxbuf, LIN_TRANSFER_SIZE, 1, fw);
        pcmroute_dtmfscan(&dtmfscan, SLOT_LIN, &prxbuf, &rxlen);
    }
    printf("%c/%c\n", digit, solldtmf);
    return digit != solldtmf;
}
unsigned int gVerbose;
/*--------------------------------------------------------------------------------*\
gcc -Wall dtmfscantest.c pcmroute_ced.c pcmroute_dtmfscan.c pcmroute_dtmfgen.c dtmf_decoder.c -DMAINTEST -DPCMROUTE_SUPPORT_DTMFSCAN -o dtmfscantest -lm
\*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]){
    int abweich, neg_abweich, gain, min_gain, max_time, min_time, time_cnt;
    int i, start = 0, end = 16;
    double db_gain, db_mingain;
    printf("Checke DTMF-Scanner\n");
    if(argc > 1) {
        start = atoi(argv[1]);
        end = start +1;
    }
    for(i = start; i < end; i++) {
        for(abweich = 0; abweich < 1000; abweich++) {
            if(dtmftest(i, abweich, 150, 100)) {
                /*--- gVerbose = 1; ---*/
                dtmftest(i, abweich, 150, 100);
                if(abweich)abweich--;
                dtmftest(i, abweich, 150, 100);
                gVerbose = 0;
                printf("abweich: %d\n", abweich);
                break;
            }
        }
        for(gain = 150; gain < 1000; gain++) {
            if(dtmftest(i, 0, gain, 100)) {
                gain--;
                printf("gain: %d\n", gain);
                break;
            }
        }
        for(time_cnt = 0; time_cnt < 300; time_cnt += 8) {
            if(dtmftest(i, 0, 150, 100 + time_cnt)) {
                gVerbose = 0;
                /*--- printf("abweich: %d\n", abweich); ---*/
                break;
            }
            max_time = 100 + time_cnt;
        }
        for(neg_abweich = 0; neg_abweich > -1000; neg_abweich--) {
            if(dtmftest(i, neg_abweich, 150, 100)) {
                gVerbose = 1;
                dtmftest(i, neg_abweich, 150, 100);
                if(neg_abweich)neg_abweich++;
                dtmftest(i, neg_abweich, 150, 100);
                gVerbose = 0;
                /*--- printf("neg_abweich: %d\n", neg_abweich); ---*/
                break;
            }
        }
        for(min_gain = 150; min_gain > 0; min_gain--) {
            if(dtmftest(i, 0, min_gain, 100)) {
                min_gain++;
                /*--- printf("min_gain: %d\n", min_gain); ---*/
                break;
            }
        }
        for(time_cnt = 0; time_cnt < 100; time_cnt += 8) {
            if(dtmftest(i, 0, 150, 100 - time_cnt)) {
                gVerbose = 0;
                /*--- printf("abweich: %d\n", abweich); ---*/
                break;
            }
            min_time = 100 - time_cnt;
        }
        db_gain = 20 * log10( (double)gain / 1000);
        db_mingain = 20 * log10( (double)min_gain / 1000);
        printf("DTMF-Scanner freq %d %d gain: %f dB - %f dB abweich %4d.%01d %% - %4d.%01d %% %d - %d msec Soll '%c'\n", 
                gdtmftone[i].tonefreq1 * 5,
                gdtmftone[i].tonefreq2 * 5,
                db_mingain, db_gain, neg_abweich / 10, -neg_abweich %10, abweich / 10, abweich % 10, 
                min_time, max_time,
                solldtmf
                );
    }
    printf("Checke CED-Tonescanner\n");
    for(abweich = 0; abweich < 1000; abweich++) {
        if(cedtest("ced_abweich.pcm", abweich, 150)) {
            abweich--;
            cedtest("ced_abweich_ok.pcm", abweich, 150);
            /*--- printf("#f abweich: %d\n", abweich); ---*/
            break;
        }
    }
    for(gain = 150; gain < 1000; gain++) {
        if(cedtest("ced_gain.pcm", 0, gain)) {
            gain--;
            cedtest("ced_gain_ok.pcm", 0, gain);
            /*--- printf("#f:gain: %d\n", gain); ---*/
            break;
        }
    }
    for(neg_abweich = 0; neg_abweich > -1000; neg_abweich--) {
        if(cedtest("ced_negabweich.pcm", neg_abweich, 150)) {
            neg_abweich++;
            cedtest("ced_negabweich_ok.pcm", neg_abweich, 150);
            /*--- printf("#f:neg_abweich: %d\n", neg_abweich); ---*/
            break;
        }
    }
    for(min_gain = 150; min_gain > 0; min_gain--) {
        if(cedtest("ced_mingain.pcm", 0, min_gain)) {
            min_gain++;
            cedtest("ced_mingain_ok.pcm", 0, min_gain);
            min_gain++;
            /*--- printf("#f: min_gain: %d\n", min_gain); ---*/
            break;
        }
    }
    db_gain = 20 * log10( (double)gain / 1000);
    db_mingain = 20 * log10( (double)min_gain / 1000);
    printf("CED-Scanner gain: %f dB - %f dB abweich %4d.%01d %% - %4d.%01d %% Soll '%c'\n", db_mingain, db_gain, neg_abweich / 10, -neg_abweich %10, abweich / 10, abweich % 10, solldtmf);
    return 0;
}
