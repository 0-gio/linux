/* $Header:   J:/sw/MODULES/Dect/Minigap/MACFP/NATIONAL/LMX_4169/vcs/bmcprg_f.c_v   1.16   15 Feb 2007 15:43:06   jbl  $   */     
#pragma constseg=DIP_CODE

const unsigned char bmcprg_fp_AbsBMCprogram[] = {
0x00     , 0x00,
WT       , 0x01,

JMPF     , ADPCMSYNCSTART & 0xff,

// FP_SLOT_0
WT       , 0x01,    // TX_SLOT_OFFSET_SET_BK
WT       , 0x01,    // TX_SLOT_OFFSET_SA_FIELD
WT       , 0x01,    // TX_SLOT_OFFSET_DSP_INT
WT       , 0x01,    // TX_SLOT_OFFSET_AUDIO
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,    // TX_SLOT_OFFSET_PREP
WT       , 0x01,

// FP_SLOT_1
WT       , 0x01,    // TX_SLOT_OFFSET_AFTER_WORK
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_2
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,
WT       , 0x01,

// FP_SLOT_3
WT       , 0x01,
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_4
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,
WT       , 0x01,

// FP_SLOT_5
WT       , 0x01,            /* insg. 480 Symbole */
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_6
WT       , 0x01,        
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,
WT       , 0x01,

// FP_SLOT_7
WT       , 0x01,
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_8
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,
WT       , 0x01,

// FP_SLOT_9
WT       , 0x01,
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_10
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
BK_C     , SUPER_BANK_0, /* Data RAM Start 0x0 */
// BK_C     , 0x00, /* Data RAM Start 0x0 */
JMPF     , RX_SYNT & 0xff,      /* routine takes 446 symbols */

// FP_SLOT_11
WT       , 0x01,            /* need this for WRITE_TX_STATUS patch */
JMP      , WAIT_FRAMESYNC,

// FP_SLOT_12
BK_C     , SUPER_BANK_0,
// BK_C     , 0x00,
JMP      , RX_SA_FIELD,      /* routine takes 127 symbols  */
U_VINT   , ( ( ( 0 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01, 
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT), /* Data RAM Start 0x2f8 */
// BK_C     , 0x5f, /* Data RAM Start 0x2f8 */
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF), /* rx full unprotected B, B-CRC, Z at adr 0x2f8 */
// B_BRFU   , 0xf8, /* rx full unprotected B, B-CRC, Z at adr 0x2f8 */
JMP      , WAIT_325,
BK_C     , SUPER_BANK_0,
// BK_C     , 0x00,
JMP      , READ_FULL_RX_STATUS,
BK_C     , SUPER_BANK_1, /* Data RAM Start 0x40 */
// BK_C     , 0x08, /* Data RAM Start 0x40 */
JMPF     , RX_SYNT & 0xff,

// FP_SLOT_13
BK_C     , SUPER_BANK_0,
// BK_C     , 0x00,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
WT       , 0x01,

// FP_SLOT_14
BK_C     , SUPER_BANK_1,
// BK_C     , 0x08,
JMP      , RX_SA_FIELD,
U_VINT   , ( ( ( 1 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT), /* Data RAM Start 0x2f8 */
// BK_C     , 0x5f, /* Data RAM Start 0x2f8 */
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF), /* rx full unprotected B, B-CRC, Z at adr 0x2f8 */
// B_BRFU   , 0xf8, /* rx full unprotected B, B-CRC, Z at adr 0x2f8 */
JMP      , WAIT_325,
BK_C     , SUPER_BANK_1,
// BK_C     , 0x08,
JMP      , READ_FULL_RX_STATUS,
BK_C     , SUPER_BANK_2,
// BK_C     , 0x10,
JMPF     , RX_SYNT & 0xff,

// FP_SLOT_15
BK_C     , SUPER_BANK_1,
// BK_C     , 0x08,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
WT       , 0x01,

// FP_SLOT_16
BK_C     , SUPER_BANK_2,
// BK_C     , 0x10,
JMP      , RX_SA_FIELD,
U_VINT   , ( ( ( 2 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),
// BK_C     , 0x5f,
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF),
// B_BRFU   , 0xf8,
JMP      , WAIT_325,
BK_C     , SUPER_BANK_2,
// BK_C     , 0x10,
JMP      , READ_FULL_RX_STATUS,
BK_C     , SUPER_BANK_3,
// BK_C     , 0x18,
JMPF     , RX_SYNT & 0xff,

// FP_SLOT_17
BK_C     , SUPER_BANK_2,
// BK_C     , 0x10,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
WT       , 0x01,

// FP_SLOT_18
BK_C     , SUPER_BANK_3,
// BK_C     , 0x18,
JMP      , RX_SA_FIELD,
U_VINT   , ( ( ( 3 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),
// BK_C     , 0x5f,
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF),
// B_BRFU   , 0xf8,
JMP      , WAIT_325,
BK_C     , SUPER_BANK_3,
// BK_C     , 0x18,
JMP      , READ_FULL_RX_STATUS,
BK_C     , SUPER_BANK_4,
// BK_C     , 0x20,
JMPF     , RX_SYNT & 0xff,

// FP_SLOT_19
BK_C     , SUPER_BANK_3,
// BK_C     , 0x18,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
WT       , 0x01,

// FP_SLOT_20
BK_C     , SUPER_BANK_4,
// BK_C     , 0x20,
JMP      , RX_SA_FIELD,
U_VINT   , ( ( ( 4 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),
// BK_C     , 0x5f,
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF),
// B_BRFU   , 0xf8,
JMP      , WAIT_325,
BK_C     , SUPER_BANK_4,
// BK_C     , 0x20,
JMP      , READ_FULL_RX_STATUS,

BK_C     , SUPER_BANK_5,
// BK_C     , 0x28,
JMPF     , RX_SYNT & 0xff,

// FP_SLOT_21
BK_C     , SUPER_BANK_4,
// BK_C     , 0x20,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
WT       , 0x01,

// FP_SLOT_22
BK_C     , SUPER_BANK_5,
// BK_C     , 0x28,
JMP      , RX_SA_FIELD,
U_VINT   , ( ( ( 5 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
// WT       , 0x01,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),
// BK_C     , 0x5f,
B_BRFU   , ( SCRATCHBUFFER_OFS & 0x0FF),        /* rx full unprot B, B-CRC, Z */
// B_BRFU   , 0xf8,        /* rx full unprot B, B-CRC, Z */
JMP      , WAIT_325,
BK_C     , SUPER_BANK_5,
// BK_C     , 0x28,
JMP      , READ_FULL_RX_STATUS,
WT       , 0x01,
WT       , 0x01,

// FP_SLOT_23
BK_C     , SUPER_BANK_5,
// BK_C     , 0x28,
JMP      , READ_RX_RSSI,
WNT      , 0x01,
BR       , FP_SLOT_0,   /* Hauptschleife zuende */

BR       , 1,           /* unused */

///////////////////////////////////////////////////////////////////////////

// TX_SA_FIELD (takes 94 symbols)
/* 150 */
B_ST2    , 0x00,        /* S-Feld senden */
WT       , 0x02,        /* 2 Symbole warten */
D_LDK    , 0x23,        /* Multiframe, IV und Cipher Key in DCS */
WT       , 0x04,        /* insgesamt 16 Bytes laden */
M_WRS    , 0x26,        /* ControlDataField.IV32 nochmal laden */
M_WRS    , 0x26,        /* ControlDataField.IV32 nochmal laden */
M_WRS    , 0x26,        /* ControlDataField.IV32 nochmal laden */
WT       , 0x09,        /* letztes IV32 Byte und 8 Byte Cipher Key */
D_LDK    , 0x00,        /* Laden der Encryption Daten stoppen */
D_PREP2  , 0x00,        /* Preprocessing der Encryption Daten starten */
/* 160 */
WT       , 0x09,        /* Wartezeit */
D_PREP2  , 0x00,        /* Preprocessing beenden */
B_AT2    , 0x32,        /* A-Feld und A-CRC senden */
WT       , 0x0b,        /* 11 Symbole warten */
WT       , 0x31,        /* 49 Symbole warten */
RTN      , 0x00,        /* Rueckkehr */


// TX_LONG_SLOT         /* takes 655 */
WT       , 0x2F,        /* two less than sitel for the jmp to here and to LONG_SLOT_CRC */
JMP      , LONG_SLOT_CRC,       /* takes 577 */
B_XON    , 0x00,
/* 170 */
WT       , 0x0C,
B_XT     , 0x00,
WT       , 0x0E,        /* my be less, but according to spec: 8 + 5 + 1 */
B_RST    , 0x00,
WT       , 0x1D,        /* Ausgleich fuer laengeres long rx */
RTN      , 0x00,

// RX_LONG_SLOT         /* takes 645 */
WT       , 0x2C,        // two less than sitel for the jmp to here and to LONG_SLOT_CRC
JMP      , LONG_SLOT_CRC,       /* takes 577 */
B_XON    , 0x00,
WT       , 0x0F,
/* 180 */
B_XR     , 0x00,
WT       , 0x05,        // one less and we will loose Z-Field */
RTN      , 0x00,

BR       , 0x01,        /* unused */
// WAIT_778
WT       , 0x67,
// WAIT_675
WT       , 0x48,
WT       , 0xcc,
// WAIT_399
WT       , 0x43,
// WAIT_332
WT       , 0x07,        
// WAIT_325
WT       , 0xB1,        /* 177 */
// WAIT_148
WT       , 0x93,        /* 147 */
RTN      , 0x00,        /* Rueckkehr */

// RX_SA_FIELD       (takes 123 Symbols)
WT       , 0x0D,        /* 13 Symbole warten */
/* 190 */
B_XON    , 0x00,        /* X-CRC Berechnung im BMC einschalten */
B_SR     , 0x00,        /* S-Feld empfangen */
WT       , 0x21,        /* insgesamt 46 Symbole warten, einer weniger: SiTel an-d-093_diff1442814434.pdf */
D_LDS    , 0x32,        /* Intermediate EncryptStatus */
WT       , 0x0b,        /* 11 Bytes einlesen */
D_LDS    , 0x00,        /* Stop loading Intermediate Encrypt Status */
B_AR2    , 0x17,        /* A-Feld und A-Feld CRC empfangen */
WT       , 0x3c,        /* 60 Symbole warten */
RTN      , 0x00,        /* Rueckkehr */

// WAIT_FRAMESYNC
WNT      , 0x01,
/* 200 */
RTN      , 0x00,


// READ_LONG_RX_STATUS
B_WRS    , 0x11,        /* BMC Status info nach DRAM Adr 0x11 schreiben */
WT       , 0x03,        /* 4 Byte Status info (wg. naechsten 2 Instruktionen) */
U_INT0   , 0x00,        /* Interupt zum CR16C generieren */
D_RST    , 0x00,        /* reset Keystream generator */
B_RST    , 0x00,        /* BMC in Powerdown/Schreiben beenden */
RTN      , 0x00,

// TX_FULL_SLOT
#ifdef SIMUL_LONG_TX
JMP      , WAIT_332,
B_RST    , 0x00,
JMP      , WAIT_348,
#else
JMP      , WAIT_332,    /* 330 possible, but we follow spec: 328 + 5 + 1 */
B_RST    , 0x00,
WNT      , 0x01,
#endif
/* 210 */
RTN      , 0x00,

// READ_FULL_RX_STATUS 
B_WRS    , 0x11,        /* BMC Status info nach DRAM Adr 0x11 schreiben */
WT       , 0x03,        /* 4 Byte Status info (wg. naechsten 2 Instruktionen) */
U_INT0   , 0x00,        /* Interupt zum CR16C generieren */
D_RST    , 0x00,        /* reset Keystream generator */
B_RST    , 0x00,        /* BMC in Powerdown/Schreiben beenden */
WNT      , 0x01,
RTN      , 0x00,

// READ_RX_RSSI
M_WR     , 0x0c,        /* Register RSSI_REG einstellen */
WT       , 0x01,        /* 1 Symbol warten */
/* 220 */
MEN1     , 0x00,        /* Microwire lesen vorbereiten (MEN1n/LE auf 1) */
M_RD     , 0x0d,        /* Microwire nach RssiData.RxHalf einlesen */
WT       , 0x03,        /* 2 Bytes einlesen */
MEN1N    , 0x00,        /* Microwire lesen beenden (MEN1n/LE auf 0) */
M_RST    , 0x00,        /* Lesen beenden */
RTN      , 0x00,

BR       , 1,           /* unused */

// CLOCK_ON_AND_WAIT
P_LDH    , 0x40,        /* pin 6 high */
WT       , 0x12,
RTN      , 0x00,


// LONG_SLOT_CRC    (takes 577)
/* 230 */
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
//WT       , 1,
//WT       , 1,
//WT       , 1,
//WT       , 1,
//WT       , 1,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
RTN      , 0x00,
/* fall-through */

// LONG_SLOT_PART_CRC   (takes 63)
/* 240 */
B_XON    , 0x00,
WT       , 0x0F,
B_XOFF   , 0x00,
WT       , 0x2D,
RTN      , 0x00,

// WRITE_TX_STATUS       (takes 17 cycles)
D_WRS    , 0x32,        /* write encription status (11 bytes) */
WT       , 0x0b,
D_WRS    , 0x00,        /* switch off write */
WT       , 0x01,        /* ??? */
D_RST    , 0x00,
/* 250 */
WNT      , 0x01,
RTN      , 0x00,

// CLOCK_OFF_AND_WAIT
P_LDL    , 0x40,        /* pin 6 low */
WT       , 0x12,
RTN      , 0x00,

BR       , 0x01,        /* unused */


// BANK1PROGRAM
WT       , 0x01,

BR       , 0x01,        /* unused */

// TX_SYNT              (took 446 symbols before)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* Register BURST_MODE_CTRL_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x09,        /* Register TX_SI_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
/* 10 */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
B_RC     , 0x1d,        /* ControlDataField in BMC schreiben */
WT       , 0x09,        /* 8 Bytes schreiben (9-1) */
B_RST    , 0x00,        /* BMC in Powerdown */
WT       , 0x01,        /* prolonged preamble neetless into preamble (cmd65) */
B_PPT    , 0x00,        /* Preamble starten */
RTNF     , 0x00,        /* far return */

/*--- BR       , 0x01, ---*/        /* unused */

// NIC_AND_WAIT_324
B_NIC    , 0,           /* 1 */
WT       , 0xB0,        /* 176 */
/* 20 */
WT       , 0x93,        /* 147 */
RTNF     , 0x00,        /* Rueckkehr */

BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */

// RX_SYNT_TX_RSSI      (will be used)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* DRAM Adr 0x0 to SO Pin */
WT       , 0x03,        /* 3 Bytes schreiben */
BR       , RX_SYNT_CONTINUE & 0xff,

// RX_SYNT              (takes 467)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x00,        /* DRAM Adr 0x0 to SO Pin */
/* 30 */
WT       , 0x04,        /* 3 Bytes schreiben */

// RX_SYNT_CONTINUE     (took 444)
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x06,        /* Register RX_SI_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben */

M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
WT       , 0x06,        /* 6 Symbole warten */
B_RC     , 0x1d,        /* ControlDataField in BMC schreiben */
/* 40 */
WT       , 0x05,        /* insgesamt 9-1 Bytes */
M_WRS    , 0x2f,        /* Trick: Aendern des Shared Ram Ptr fuer Zugriff auf ControlDataField2 */
WT       , 0x03,        /* 3 Symbole warten / x Bytes schreiben */
B_RST    , 0x00,        /* BMC in Powerdown */
RTNF     , 0x00,        /* return far */

// NIC_AND_TX_FULL_SLOT
B_NIC    , 0x00,
WT       , 0xB8,        /* 184 */
WT       , 0x93,        /* 147 */
B_RST    , 0x00,
WNT      , 0x01,
/* 50 */
RTNF     , 0x00,

// BR       , 0x01,        /* unused */
// BR       , 0x01,        /* unused */
// BR       , 0x01,        /* unused */
// BR       , 0x01,        /* unused */
// BR       , 0x01,        /* unused */
/* 50 */
// BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */

// ADPCMSYNCSTART       (will be used)
WNT      , 0x01,
//SLOTZERO , 0x00,
WT       , 0xf0,    /* new */
//WT       , 0xc8,    /* Wait n Time symbols */ 
//WT       , 0xc0,
A_LDR    , ( FP_DECT_RX_ADPCM_BUFFER_0_OFS & 0x00FF),    /* Initialise start address of ADPCM channel 0 read buffer */ 
A_LDW    , ( FP_DECT_TX_ADPCM_BUFFER_0_OFS & 0x00FF),    /* Initialise start address of ADPCM channel 0 write buffer */ 
A_LDR1   , ( FP_DECT_RX_ADPCM_BUFFER_1_OFS & 0x00FF),    /* ExtSpeechBuffer3 0x228 */
A_LDW1   , ( FP_DECT_TX_ADPCM_BUFFER_1_OFS & 0x00FF),    /* ExtSpeechBuffer2 0x200 */
A_LDR2   , ( FP_DECT_RX_ADPCM_BUFFER_2_OFS & 0x00FF),
/* 60 */
A_LDW2   , ( FP_DECT_TX_ADPCM_BUFFER_2_OFS & 0x00FF),
A_LDR3   , ( FP_DECT_RX_ADPCM_BUFFER_3_OFS & 0x00FF),    /* 0xc8 */
A_LDW3   , ( FP_DECT_TX_ADPCM_BUFFER_3_OFS & 0x00FF),    /* 0xa0 */
// A_LDR    , 0xa8,    /* Initialise start address of ADPCM channel 0 read buffer */ 
// A_LDW    , 0x80,    /* Initialise start address of ADPCM channel 0 write buffer */ 
// A_LDR1   , 0x28,    /* ExtSpeechBuffer3 0x228 */
// A_LDW1   , 0x00,    /* ExtSpeechBuffer2 0x200 */
// A_LDR2   , 0x78,
/* 60 */
// A_LDW2   , 0x50,
// A_LDR3   , 0xc8,    /* 0xc8 */
// A_LDW3   , 0xa0,    /* 0xa0 */
A_NORM   , 0x00,    /* The A_NORM instruction activates only those ADPCM channels, */ 
//A_STOFF  , 0x00,    /* ADPCM Side Tone Off ( */ 
//A_RCV0   , 0x00,    /* ADPCM Receive Volume, 0 dB */ 
WT       , 0xd8,    /* new */
WNT      , 0x01,    /* new */
SLOTZERO , 0x00,    /* new */
WSC      , 0x00,    /* new */
WNTM1    , 0x0,    /* wait a complete frame */ 
WNT      , 0x1,    /* wait a complete frame */ 
WNTM1    , 0x0,    /* wait a complete frame */ 
WNT      , 0x1,    /* wait a complete frame */ 
WNTM1    , 0x0,    /* wait a complete frame */ 
WNT      , 0x1,    /* wait a complete frame */ 
WNTM1    , 0x0,    /* wait a complete frame */ 
WNT      , 0x1,    /* wait a complete frame */ 
WNTM1    , 0x0,    /* wait a complete frame */ 
WNT      , 0x14,    /* wait a complete frame */ 
RTNF     , 0x00,     /* return far */ 

/* 70 */
BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */
BR       , 0x01,        /* unused */

// RSSI_SCAN_FULL_SLOT
WT       , 0x08,
M_WR     , 0x0c,        /* Register RSSI_REG auswaehlen */
WT       , 0x01,
MEN1     , 0x00,
M_RD     , 0x0f,        /* Microwire nach RssiData.TxHalf einlesen */
WT       , 0x03,        /* 2 Bytes */
/* 90 */
MEN1N    , 0x00,
M_RST    , 0x00,
WNT      , 0x01,
RTNF     , 0x00,

// TX_LONG_SLOT_SYNC         /* takes 684 */
WT       , 0x2F,        /* two less than sitel for the jmp to here and to LONG_SLOT_CRC */
JMP      , (LONG_SLOT_CRC_SYNC & 0xff),       /* takes 577 */
B_XON    , 0x00,
WT       , 0x0C,
B_XT     , 0x00,
WT       , 0x0E,        /* my be less, but according to spec: 8 + 5 + 1 */
B_RST    , 0x00,
WT       , 0x1D,        /* Ausgleich fuer laengeres long rx */
RTNF     , 0x00,

// LONG_SLOT_CRC_SYNC
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_SYNC & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
JMP      , (LONG_SLOT_PART_CRC_2 & 0xff),
RTN      , 0x00,

// LONG_SLOT_PART_CRC_2   (takes 63)
B_XON    , 0x00,
WT       , 0x0F,
B_XOFF   , 0x00,
WT       , 0x2D,
RTN      , 0x00,

// LONG_SLOT_PART_CRC_SYNC   (takes 63)
B_XON    , 0x00,
WT       , 0x0F,
B_XOFF   , 0x00,
WT       , 0x18,
U_VINT   , 0xFF,
WT       , 0x14,
RTN      , 0x00,

// TX_SYNT_EXT          (took 446 symbols before)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* Register BURST_MODE_CTRL_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x09,        /* Register TX_SI_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x3D,        /* Register auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

B_RC     , 0x1d,        /* ControlDataField in BMC schreiben */
WT       , 0x09,        /* 8 Bytes schreiben (9-1) */
B_RST    , 0x00,        /* BMC in Powerdown */
WT       , 0x01,        /* prolonged preamble neetless into preamble (cmd65) */
B_PPT    , 0x00,        /* Preamble starten */
RTNF     , 0x00,        /* far return */

/*T*/
// RX_SA_FIELD_LOCK_NEW
UNLCK       , 0x00,                                     // reset LOCKED
JMP1        , ( RX_SA_FIELD_UNLOCK_DUMMY & 0xFF),       // reset S_DETECT if set
WT          , 0x10,
B_XON       , 0x00,
B_SR        , 0x00,
WNT         , 0x02,                                     // wait 2 slots for valid s-field, that brings state to LOCKED
JMP1        , ( RX_SA_FIELD_LOCKED_CONTINUED & 0xFF),
RTNF        , 0x00,

// RX_SA_FIELD_LOCKED_CONTINUED
D_LDS       , 0x32,                                     /* Intermediate Encrypt Status aus DRAM Adr 0x32 */
WT          , 0x0B,
D_LDS       , 0x00,                                     /* Stop loading Intermediate Encrypt Status */
B_AR2       , 0x17,                                     /* A-Feld und A-Feld CRC empfangen */
WT          , 0x3B,                                     /* 59 Symbole warten */
RTN         , 0x00,                                     /* Rueckkehr */

// RX_SA_FIELD_UNLOCK_DUMMY
RTN         , 0x00,
/*T*/

// MainProgramEnd

/////////////////////////////////////////////////////////////////////////////

// InitBMCprogram
WT       , 0x01,      /* wait 1 symbol */ 
WT       , 0x01,
MEN1     , 0x00,      /* latch enable */ 
WT       , 0x01,
P_SC     , 0x00,      /* set pin control register */ 
P_EN     , 0x00,      /* Enable PD pins from 3-state to active 1 */ 
M_RST    , 0x00,      /* Stop command M_WR or M_RD */ 
D_RST    , 0x00,      /* Reset keystream generator  */ 
B_RST    , 0x00,      /* Set BMC in power down mode. */ 
A_RST    , 0x00,      /* Reset ADPCM channel 0 */ 
/* 10 */
A_RST1   , 0x00,
A_RST2   , 0x00,
A_RST3   , 0x00,
M_CON    , 0x03,      /* Set Microwire clock speed */ 
WNT      , 0x02,       /* Wait until start of timeslot(s) */ 
BK_MA    , 0x00,      /* Set main memory bank for ADPCM channels to 0x8000 */ 
BK_A     , ( FP_DECT_BUFFER_BASE_2 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 0 to 0x8000 + 0x100 */ 
BK_A1    , ( FP_DECT_BUFFER_BASE_2 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 1 to 0x8000 + 0x200 */
BK_A2    , ( FP_DECT_BUFFER_BASE_3 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 2 to 0x8000 + 0x200 */
BK_A3    , ( FP_DECT_BUFFER_BASE_3 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 3 to 0x8000 + 0x200 */
// BK_A     , 0x20,      /* Set memory bank for ADPCM channel 0 to 0x8000 + 0x100 */ 
// BK_A1    , 0x40,      /* Set memory bank for ADPCM channel 1 to 0x8000 + 0x200 */
// BK_A2    , 0x40,      /* Set memory bank for ADPCM channel 2 to 0x8000 + 0x200 */
// BK_A3    , 0x40,      /* Set memory bank for ADPCM channel 3 to 0x8000 + 0x200 */
/* 20 */
P_LDL     ^ INF_PASW_REVERSED, (INF_PA_ON_BIT),    /* Set marked PD pins to 0. */ 
WT       , 0xc8,
WT       , 0xe6,
P_LDH     ^ INF_PASW_REVERSED, (INF_PA_ON_BIT),
WT       , 0xe6,
RFEN     , 0x00,                                            /* Enable RF clock */ 
BK_C     , ( FP_DECT_RX_DATA_BUFFER_4_OFS >> BKC_SHIFT),    /* Set memory bank for burst mode controller init */ 
// BK_C     , 0x60,                                            /* Set memory bank for burst mode controller, micro wire, codec and encryption to 0x8300 */ 
LD_PTR   , 0x00,                                            /* Load pointer for indirect Data Ram access */ 
JMP      , InitSenduWire,
LD_PTR   , 0x03,
/* 30 */
JMP      , InitSenduWire,
LD_PTR   , 0x06,
JMP      , InitSenduWire,
LD_PTR   , 0x09,
JMP      , InitSenduWire,
LD_PTR   , 0x0c,
JMP      , InitSenduWire,
/* 40 */
LD_PTR   , 0x0f,
JMP      , InitSenduWire,
LD_PTR   , 0x12,
JMP      , InitSenduWire,
LD_PTR   , 0x15,
JMP      , InitSenduWire,
LD_PTR   , 0x18,
JMP      , InitSenduWire,
LD_PTR   , 0x1b,
JMP      , InitSenduWire,
/* 50 */
LD_PTR   , 0x1e,
JMP      , InitSenduWire,
LD_PTR   , 0x21,
JMP      , InitSenduWire,
LD_PTR   , 0x24,
JMP      , InitSenduWire,
LD_PTR   , 0x27,
JMP      , InitSenduWire,
LD_PTR   , 0x2a,
JMP      , InitSenduWire,
/* 60 */
LD_PTR   , 0x2d,
JMP      , InitSenduWire,
LD_PTR   , 0x30,
JMP      , InitSenduWire,
LD_PTR   , 0x33,
JMP      , InitSenduWire,
LD_PTR   , 0x36,
JMP      , InitSenduWire,
LD_PTR   , 0x39,
JMP      , InitSenduWire,
/* 70 */
LD_PTR   , 0x3c,
JMP      , InitSenduWire,
LD_PTR   , 0x3f,
JMP      , InitSenduWire,
LD_PTR   , 0x42,
JMP      , InitSenduWire,
LD_PTR   , 0x45,
JMP      , InitSenduWire,
LD_PTR   , 0x48,
JMP      , InitSenduWire,
/* 80 */
LD_PTR   , 0x4b,
JMP      , InitSenduWire,
LD_PTR   , 0x4e,
JMP      , InitSenduWire,
LD_PTR   , 0x51,
JMP      , InitSenduWire,
LD_PTR   , 0x54,
JMP      , InitSenduWire,
LD_PTR   , 0x57,
JMP      , InitSenduWire,
/* 90 */
LD_PTR   , 0x5a,
JMP      , InitSenduWire,
LD_PTR   , 0x5d,
JMP      , InitSenduWire,
LD_PTR   , 0x60,
JMP      , InitSenduWire,
LD_PTR   , 0x63,
JMP      , InitSenduWire,
LD_PTR   , 0x66,
JMP      , InitSenduWire,
/* 100 */
LD_PTR   , 0x69,
JMP      , InitSenduWire,
LD_PTR   , 0x6c,
JMP      , InitSenduWire,
LD_PTR   , 0x6f,
JMP      , InitSenduWire,
LD_PTR   , 0x72,
JMP      , InitSenduWire,
LD_PTR   , 0x75,
JMP      , InitSenduWire,
/* 110 */
LD_PTR   , 0x78,
JMP      , InitSenduWire,
LD_PTR   , 0x7b,
JMP      , InitSenduWire,
LD_PTR   , 0x7e,
JMP      , InitSenduWire,
LD_PTR   , 0x81,
JMP      , InitSenduWire,
LD_PTR   , 0x84,
JMP      , InitSenduWire,
/* 120 */
LD_PTR   , 0x87,
JMP      , InitSenduWire,
LD_PTR   , 0x8a,
JMP      , InitSenduWire,
LD_PTR   , 0x8d,
JMP      , InitSenduWire,
LD_PTR   , 0x90,
JMP      , InitSenduWire,
LD_PTR   , 0x93,
JMP      , InitSenduWire,
/* 130 */
LD_PTR   , 0x96,
JMP      , InitSenduWire,
LD_PTR   , 0x99,
JMP      , InitSenduWire,
LD_PTR   , 0x9c,
JMP      , InitSenduWire,
LD_PTR   , 0x9f,
JMP      , InitSenduWire,
LD_PTR   , 0xa2,
JMP      , InitSenduWire,
/* 140 */
LD_PTR   , 0xa5,
JMP      , InitSenduWire,
LD_PTR   , 0xa8,
JMP      , InitSenduWire,
LD_PTR   , 0xab,
JMP      , InitSenduWire,
LD_PTR   , 0xae,
JMP      , InitSenduWire,
LD_PTR   , 0xb1,
JMP      , InitSenduWire,
/* 150 */
LD_PTR   , 0xb4,
JMP      , InitSenduWire,
LD_PTR   , 0xb7,
JMP      , InitSenduWire,
LD_PTR   , 0xba,
JMP      , InitSenduWire,
LD_PTR   , 0xbd,
JMP      , InitSenduWire,
LD_PTR   , 0xc0,
JMP      , InitSenduWire,
/* 160 */
LD_PTR   , 0xc3,
JMP      , InitSenduWire,
LD_PTR   , 0xc6,
JMP      , InitSenduWire,
LD_PTR   , 0xc9,
JMP      , InitSenduWire,
LD_PTR   , 0xcc,
JMP      , InitSenduWire,
LD_PTR   , 0xcf,
JMP      , InitSenduWire,
/* 170 */
LD_PTR   , 0xd2,
JMP      , InitSenduWire,
LD_PTR   , 0xd5,
JMP      , InitSenduWire,
LD_PTR   , 0xd8,
JMP      , InitSenduWire,
LD_PTR   , 0xdb,
JMP      , InitSenduWire,
LD_PTR   , 0xde,
JMP      , InitSenduWire,
/* 180 */
LD_PTR   , 0xe1,
JMP      , InitSenduWire,
LD_PTR   , 0xe4,
JMP      , InitSenduWire,
LD_PTR   , 0xe7,
JMP      , InitSenduWire,
LD_PTR   , 0xea,
JMP      , InitSenduWire,
LD_PTR   , 0xed,
JMP      , InitSenduWire,
LD_PTR   , 0xf0,
JMP      , InitSenduWire,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),    /* Memory Bank fuer BMC/Codec/Encryption auf 0x8200 */
// BK_C     , 0x40,    /* Memory Bank fuer BMC/Codec/Encryption auf 0x8200 */
/* 190 */
B_SR     , 0x00,    /* S-Feld empfangen */
B_AR     , ( SCRATCHBUFFER_OFS & 0x0FF),    /* A-Feld empfangen in 0x82f8 (ScratchBuffer) */
B_BR     , ( SCRATCHBUFFER_OFS & 0x0FF),    /* B-Feld empfangen in 0x82f8 (ScratchBuffer) */
B_WRS    , ( SCRATCHBUFFER_OFS & 0x0FF),    /* BMC Status info nach 0x82f8 (ScratchBuffer) schreiben */
// B_AR     , 0xf8,    /* A-Feld empfangen in 0x82f8 (ScratchBuffer) */
// B_BR     , 0xf8,    /* B-Feld empfangen in 0x82f8 (ScratchBuffer) */
// B_WRS    , 0xf8,    /* BMC Status info nach 0x82f8 (ScratchBuffer) schreiben */
WT       , 0x14,    /* 19 Byte Statusinfo einlesen */
B_RST    , 0x00,    /* BMC in Powerdown */
WT       , 0x04,    /* 4 Symbole warten */
/* 200 */
BR       , 0x01,    /* Sprung an PreAnfang in Endlosschleife */

// InitSenduWire
MEN1     , 0x00,    /* Schreiben vorbereiten (MEN1/LE auf 0) */
M_WR     , 0xff,    /* DRAM Adr LOAD Ptr schreiben */
WT       , 0x04,    /* 4 Symbole warten (3 Bytes schreiben) */
M_RST    , 0x00,    /* Schreiben beenden */
MEN1N    , 0x00,    /* Schreiben abschliessen (MEN1/LE auf 1) */
WT       , 0xc8,    /* 200 Symbole warten */
RTN      , 0x00,    /* return */

// InitBMCprogramEnd

//////////////////////////////////////////////////////////////////////////

// StopBMCprogram

BK_C     , 0x00,
RFDIS    , 0x00,
WT       , 0x01,
WT       , 0x01,
MEN1     , 0x00,

WT       , 0x01,
A_RST    , 0x00,
A_RST1   , 0x00,
A_RST2   , 0x00,
A_RST3   , 0x00,

M_RST    , 0x00,
B_RST    , 0x00,
D_RST    , 0x00,
U_PSC    , 0x00,            /* Prescaler nur fuer CR16C auf 16 */

BR       , 0x01,            /* Sprung an PreAnfang in Endlosschleife */
// StopBMCprogramEnd

};

#pragma constseg=default
