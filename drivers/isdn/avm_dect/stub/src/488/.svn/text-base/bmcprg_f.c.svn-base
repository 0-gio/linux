/* $Header:   J:/sw/MODULES/Dect/Minigap/MACFP/NATIONAL/LMX_4169/vcs/bmcprg_f.c_v   1.16   15 Feb 2007 15:43:06   jbl  $   */     
const unsigned char bmcprg_fp_AbsBMCprogram[] = {
0x00     , 0x00,
WT       , 0x01,

JMPF     , ADPCMSYNCSTART & 0xff,

// FP_SLOT_0
WT       , 0x01,            // TX_SLOT_OFFSET_SET_BK
WT       , 0x01,            // TX_SLOT_OFFSET_SA_FIELD
WT       , 0x01,            // TX_SLOT_OFFSET_DSP_INT
WT       , 0x01,            // TX_SLOT_OFFSET_AUDIO
WT       , 0x01,
#ifdef SIMUL_LONG_TX
JMP      , WAIT_778,
#else
JMP      , WAIT_FRAMESYNC,
#endif
WT       , 0x01,            // TX_SLOT_OFFSET_PREP
WT       , 0x01,

// FP_SLOT_1
WT       , 0x01,            // TX_SLOT_OFFSET_AFTER_WORK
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
WNT      , 0x01,            /* WAIT_FRAMESYNC */

// A_NORM_COMMAND
WT       , 0x01,

// FP_SLOT_12
BK_C     , SUPER_BANK_0,
// BK_C     , 0x00,
JMP      , RX_SA_FIELD,      /* routine takes 127 symbols  */
LD_PTR   , ( ( ( 0 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
LD_PTR   , ( ( ( 1 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
LD_PTR   , ( ( ( 2 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
LD_PTR   , ( ( ( 3 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
LD_PTR   , ( ( ( 4 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
LD_PTR   , ( ( ( 5 + 1) << 1) | DIP_INT_VECTOR_MASK_RX),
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
// FP_SLOT_LOOP_BR
BR       , FP_SLOT_0,   /* Hauptschleife zuende */

///////////////////////////////////////////////////////////////////////////

// TX_SA_FIELD (takes 94 symbols)
/* 150 */
/*--- JMPF     , TX_SET_BMC_CTRL & 0xff, ---*/  /* Prolonged Preambel */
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
WT       , 0x01,
WT       , 0x3b,        /* 60 Symbole warten */
/*--- WT       , 0x3c, ---*/        /* 60 Symbole warten */
RTN      , 0x00,        /* Rueckkehr */


// TX_LONG_SLOT         /* takes 684 */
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

BRK      , 0x00,        /* unused */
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
/*--- WT       , 0x12, ---*/        /* 13 Symbole warten */
WT       , 0x0D,        /* 13 Symbole warten */
/* 190 */
B_XON    , 0x00,        /* X-CRC Berechnung im BMC einschalten */
B_SR     , 0x00,        /* S-Feld empfangen */
WT       , 0x22,        /* insgesamt 46 Symbole warten */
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
U_VINT   , 0xff,        /* Interupt zum CR16C generieren */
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

BRK      , 0,           /* unused */

// READ_FULL_RX_STATUS 
B_WRS    , 0x11,        /* BMC Status info nach ->ReceiveData schreiben */
WT       , 0x03,        /* 4 Byte Status info (wg. naechsten 2 Instruktionen) */
U_VINT   , 0xFF,        /* Interupt zum CR16C generieren */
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

BRK      , 0,           /* unused */
BRK      , 0,           /* unused */
BRK      , 0,           /* unused */


// LONG_SLOT_CRC    (takes 577)
/* 230 */
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
JMP      , LONG_SLOT_PART_CRC,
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

BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */


// BANK1PROGRAM
WT       , 0x01,

BRK      , 0x00,        /* unused */

// TX_SYNT              (took 446 symbols before)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x09,        /* Register TX_SI_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* Register BURST_MODE_CTRL_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
/* 10 */
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

/*--- RTNF     , 0x00, ---*/
WT       , 0x01,        /* testing!!! */
// TX_SET_BMC_CTRL
B_RC     , 0x1d,        /* ControlDataField in BMC laden */
WT       , 0x07,        /* Wartezeit (Schutz) */
/*--- B_RST    , 0x00, ---*/
RTNF     , 0x00,        /* far return */

// TX_PP
/*--- B_PPT    , 0x00, ---*/        /* prolonged preamble neetless into preamble (cmd65) */
WT       , 0x02,
RTNF     , 0x00,

// NIC_AND_WAIT_324
B_NIC    , 0x00,        /* 1 */
WT       , 0xB0,        /* 176 */
/* 20 */
WT       , 0x93,        /* 147 */
RTNF     , 0x00,        /* Rueckkehr */

// RX_SYNT_TX_RSSI      (will be used)
LD_PTR   , 0x03,        /* FpSuperBankType.bTxFreqArr parametrisieren */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x06,        /* FpSuperBankType.bRxSlotLength (Register RX_SI_REG) auswaehlen */
WT       , 0x03,        /* 2+1 Bytes schreiben */
BR       , RX_SYNT_CONTINUE & 0xff,

// RX_SYNT              (takes 467)
LD_PTR   , 0x00,        /* FpSuperBankType.bRxFreqArr parametrisieren */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x06,        /* FpSuperBankType.bRxSlotLength (Register RX_SI_REG) auswaehlen */
/* 30 */
WT       , 0x04,        /* 3 Bytes schreiben */

// RX_SYNT_CONTINUE     (took 444)
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0xff,        /* DRAM Adr */
WT       , 0x04,        /* 3 Bytes schreiben */

M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
WT       , 0x06,        /* 6 Symbole warten */
B_RC     , 0x1d,        /* ControlDataField in BMC schreiben */
/* 40 */
WT       , 0x05,        /* insgesamt 9-1 Bytes */
M_WRS    , 0x2f,        /* Trick: Aendern des Shared Ram Ptr fuer Zugriff auf ControlDataField2 */
WT       , 0x03,        /* 3 Symbole warten / x Bytes schreiben */
WT       , 0x01,
/*--- B_RST    , 0x00, ---*/        /* BMC in Powerdown */
RTNF     , 0x00,        /* return far */

// NIC_AND_TX_FULL_SLOT
B_NIC    , 0x00,
WT       , 0xB8,        /* 184 */
WT       , 0x93,        /* 147 */
B_RST    , 0x00,
WNT      , 0x01,
/* 50 */
RTNF     , 0x00,

BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */

// ADPCMSYNCSTART       (will be used)
WNT      , 0x01,
SLOTZERO , 0x00,
WSC      , 0, 
/*--- WNTM1    , 0, ---*/ 
/*--- WNT      , 1, ---*/ 
/*--- WNTM1    , 0, ---*/ 
/*--- WNT      , 1, ---*/ 
WNT      , 0x18,    /* wait a complete frame */ 
RTNF     , 0x00,     /* return far */ 
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */

/* 60 */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */

// RX_SYNT_TX_RSSI_2
WT       , 0x01,
/*--- LD_PTR   , 0x03, ---*/        /* FpSuperBankType.bTxFreqArr parametrisieren */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x06,        /* FpSuperBankType.bRxSlotLength (Register RX_SI_REG) auswaehlen */
WT       , 0x04,        /* 2+1 Bytes schreiben */

/* 70 */
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* DRAM Adr */
WT       , 0x04,        /* 3 Bytes schreiben */
M_RST    , 0x00,        /* Schreiben stoppen */

MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */
RTNF     , 0x00,        /* neu: return far */
/*--- WT       , 0x06, ---*/        /* alt: 6 Symbole warten */
B_RC     , 0x1d,        /* ControlDataField in BMC schreiben */

WT       , 0x05,        /* insgesamt 9-1 Bytes */
/* 80 */
M_WRS    , 0x2f,        /* Trick: Aendern des Shared Ram Ptr auf ControlDataField2(-1) */
WT       , 0x03,        /* 3 Symbole warten / x Bytes schreiben */
/*--- WT       , 0x01, ---*/
B_RST    , 0x00,        /* BMC in Powerdown */
RTNF     , 0x00,        /* return far */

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

BRK      , 0x00,        /* unused */
BRK      , 0x00,        /* unused */

// MODCAL_START
B_RST    , 0x00,
BK_C     , ( SC14488_MODCAL_DATA_OFS >> BKC_SHIFT), /* Bank 7 */
LD_PTR   , 0x1e,        /* StopRf */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x0c,        /* SetBmcwShadow1 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x0f,        /* SetBmcwShadow2 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x18,        /* SetSynthCtrl1 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x00,        /* PllFzero */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
R_LDH0   , 0x02,
R_LDH0   , 0x05,
WT       , 0x0a,
R_LDH0   , 0x08,        /* 65 Bits */
WT       , 0x12,
R_LDL0   , 0x08,
WT       , 0x0a,        /* 94 Bits */
JMP      , (MODCAL_DO_CAL & 0xff),     /* 389 Bits */ 
LD_PTR   , 0x21,        /* GaussGainResultFzero */
JMP      , (MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x23,        /* GaussGainMSBFzero */
JMP      , (MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x03,        /* PllFmax */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),    /* 421 Bits */
JMP      , (MODCAL_DO_CAL & 0xff),      /* 810 Bits */ 
LD_PTR   , 0x25,        /* GaussGainResultFmax */
JMP      , (MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x27,        /* GaussGainMSBFmax */
JMP      , (MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x06,        /* PllFmin */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),/* 842 Bits */
JMP      , (MODCAL_DO_CAL & 0xff),      /* 1137 Bits */
LD_PTR   , 0x29,        /* GaussGainResultFmin */
JMP      , (MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x2b,        /* GaussGainMSBFmin */
JMP      , (MODCAL_READ_RF_REG & 0xff),
R_LDL0   , 0x05,
R_LDL0   , 0x02,
LD_PTR   , 0x12,        /* ResetBmcwShadow1 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x15,        /* ResetBmcwShadow2 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x09,        /* ResetPll */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x1b,        /* ResetSynthCtrl1 */
JMP      , (MODCAL_WRITE_RF_REG & 0xff),    /* 1201 */ 

// MODCAL_RETURN_LABEL
WNT      , 0x01,
BR_B0    , FP_SLOT_5,
BRK      , 0x00,
BRK      , 0x00,

// MODCAL_DO_CAL
// takes 3 + 4 * waittime (3 + 4 * 73 = 295)
R_LDH0   , 0x10,

// MODCAL_WT
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
R_LDL0   , 0x10,
RTN      , 0x00,

// MODCAL_READ_RF_REG
// takes 10 Symbols
M_WR     , 0xff,
WT       , 0x01,
MEN1     , 0x00,
M_RD     , 0xff,
WT       , 0x03,
MEN1N    , 0x00,
M_RST    , 0x00,
RTN      , 0x00,

// MODCAL_WRITE_RF_REG
// takes 9 Symbols
MEN1     , 0x00,
M_WR     , 0xff,
WT       , 0x04,
M_RST    , 0x00,
MEN1N    , 0x00,
RTN      , 0x00,

// MODCAL_END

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

// TX_FULL_SLOT_SYNC
#ifdef SIMUL_LONG_TX
JMP      , (FWAIT_282 & 0xff),    /* 332 = 282 + 1 + 49 */
U_VINT   , 0xFF,
WT       , 0x31,         /* 49 */
B_RST    , 0x00,
JMP      , (FWAIT_348 & 0xff),
#else
JMP      , (FWAIT_282 & 0xff),    /* 332 = 282 + 1 + 49 */
U_VINT   , 0xFF,
WT       , 0x31,         /* 49 */
B_RST    , 0x00,
WNT      , 0x01,
#endif
/* 210 */
RTNF     , 0x00,

// FWAIT_348
WT       , 0x42,
// FWAIT_282
WT       , 0x1C,
WT       , 0xFE,
RTN      , 0x00,

// TX_SYNT_EXT          (took 446 symbols before)
MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x09,        /* Register TX_SI_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,        /* Register BURST_MODE_CTRL_REG auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* Schreiben stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x3D,        /* Register auswaehlen */
WT       , 0x04,        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,        /* read und write stoppen */
MEN1N    , 0x00,        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

B_RC     , 0x1d,        /* ControlDataField in BMC laden */
WT       , 0x07,        /* Wartezeit (Schutz) */

RTNF     , 0x00,        /* far return */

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

// MainProgramEnd

/////////////////////////////////////////////////////////////////////////////

// InitBMCprogram
WT       , 0x01,      /* wait 1 symbol */ 
WT       , 0x01,
MEN1     , 0x00,      /* latch enable */ 
WT       , 0x01,
WT       , 0x01,      /* P_SC     , 0x00,  */    /* set pin control register */ 
WT       , 0x01,      /* was: P_EN     , 0x00,   */   /* Enable PD pins from 3-state to active 1 */ 
M_RST    , 0x00,      /* Stop command M_WR or M_RD */ 
/* 10 */
D_RST    , 0x00,      /* Reset keystream generator  */ 
B_RST    , 0x00,      /* Set BMC in power down mode. */ 
WT       , 0x01,      /* was: A_RST    , 0x00,   */   /* Reset ADPCM channel 0 */ 
WT       , 0x01,      /* was: A_RST1   , 0x00,   */
WT       , 0x01,      /* was: A_RST2   , 0x00,   */
WT       , 0x01,      /* was: A_RST3   , 0x00,   */
M_CON    , 0x03,      /* Set Microwire clock speed */ 
WNT      , 0x02,      /* Wait until start of timeslot(s) */ 
BK_MA    , 0x00,      /* Set main memory bank for ADPCM channels to 0x8000 */ 
BK_A     , ( FP_DECT_BUFFER_BASE_2 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 0 to 0x8000 + 0x100 */ 
/* 20 */
BK_A1    , ( FP_DECT_BUFFER_BASE_2 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 1 to 0x8000 + 0x200 */
BK_A2    , ( FP_DECT_BUFFER_BASE_3 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 2 to 0x8000 + 0x200 */
BK_A3    , ( FP_DECT_BUFFER_BASE_3 >> BKC_SHIFT),      /* Set memory bank for ADPCM channel 3 to 0x8000 + 0x200 */
/* 20 */
WT       , 0x01,      /* was: P_LDL     ^ INF_PASW_REVERSED, (INF_PA_ON_BIT), */   /* Set marked PD pins to 0. */ 
WT       , 0xc8,
WT       , 0xe6,
WT       , 0x01,      /* was: P_LDH     ^ INF_PASW_REVERSED, (INF_PA_ON_BIT), */
WT       , 0xe6,
RFEN     , 0x00,       /* Enable RF clock */ 
BK_C     , ( FP_DECT_RX_DATA_BUFFER_4_OFS >> BKC_SHIFT),    /* Set memory bank for burst mode controller init */ 
/* 30 */
LD_PTR   , 0x00,       /* Load pointer for indirect Data Ram access */ 
JMP      , InitSenduWire,
LD_PTR   , 0x03,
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
/* 190 */
LD_PTR   , 0xf0,
JMP      , InitSenduWire,
BK_C     , ( SCRATCHBUFFER_OFS >> BKC_SHIFT),    /* Memory Bank fuer BMC/Codec/Encryption auf 0x8200 */
B_SR     , 0x00,    /* S-Feld empfangen */
B_AR     , ( SCRATCHBUFFER_OFS & 0x0FF),    /* A-Feld empfangen in 0x82f8 (ScratchBuffer) */
B_BR     , ( SCRATCHBUFFER_OFS & 0x0FF),    /* B-Feld empfangen in 0x82f8 (ScratchBuffer) */
B_WRS    , ( SCRATCHBUFFER_OFS & 0x0FF),    /* BMC Status info nach 0x82f8 (ScratchBuffer) schreiben */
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
//WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
MEN1     , 0x00,
WT       , 0x01,
WT       , 0x01,    /* was: A_RST    , 0x00, */
WT       , 0x01,    /* was: A_RST1   , 0x00, */
WT       , 0x01,    /* was: A_RST2   , 0x00, */
WT       , 0x01,    /* was: A_RST3   , 0x00, */
M_RST    , 0x00,
B_RST    , 0x00,
D_RST    , 0x00,
U_PSC    , 0x00,            /* Prescaler nur fuer CR16C auf 16 */
BR       , 0x01,            /* Sprung an PreAnfang in Endlosschleife */
// StopBMCprogramEnd
};

