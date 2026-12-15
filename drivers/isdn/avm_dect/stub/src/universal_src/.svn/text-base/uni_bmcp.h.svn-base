const unsigned char SC_SequencerSubroutineProgram[] =
{
// SC_TX_SA_FIELD_LOAD_AND_PREP_KEY                     (takes 96 symbols)
B_PPT       , 0x00,                                     /* verlaengerte Preambel senden */
WT          , 0x01,                                     /* ... Symbole warten */
B_ST2       , 0x00,                                     /* S-Feld senden */
WT          , 0x02,                                     /* 2 Symbole warten */
D_LDK       , 0x23,                                     /* Encryption Data von DRAM Adr 0x23 laden */
WT          , 0x04,                                     /* 4 Symbole warten */
M_WRS       , 0x26,                                     /* vermutlich DRAM Adr 0x26 irgendwohin schreiben */
M_WRS       , 0x26,                                     /* vermutlich DRAM Adr 0x26 irgendwohin schreiben */
M_WRS       , 0x26,                                     /* vermutlich DRAM Adr 0x26 irgendwohin schreiben */
WT          , 0x09,                                     /* 9 Symbole warten */
D_LDK       , 0x00,                                     /* Laden der Encryption Daten stoppen */
D_PREP2     , 0x00,                                     /* Preprocessing der Encryption Daten starten */
WT          , 0x09,                                     /* Wartezeit */
D_PREP2     , 0x00,                                     /* Preprocessing beenden */
B_AT2       , 0x17,                                     /* A-Feld und A-CRC senden */
WT          , 0x0b,                                     /* 11 Symbole warten */
WT          , 0x31,                                     /* 49 Symbole warten */
RTNF        , 0x00,                                     /* Rueckkehr */

// SC_TX_SA_FIELD_LOAD_INTERMEDIATE_RESULT              (takes 96 symbols)
B_PPT       , 0x00,                                     /* verlaengerte Preambel senden */
WT          , 0x01,                                     /* ... Symbole warten */
B_ST2       , 0x00,                                     /* S-Feld senden */
D_LDS       , 0x32,                                     /* Intermediate Encrypt Status aus DRAM Adr 0x32 */
WT          , 0x0B,                                     /* 11 Symbole warten */
D_LDS       , 0x00,                                     /* Stop loading Intermediate Encrypt Status */
WT          , 0x12,
B_AT2       , 0x17,                                     /* A-Feld und A-CRC senden */
WT          , 0x3C,                                     /* 60 Symbole warten */
RTNF        , 0x00,                                     /* Rueckkehr */

// SC_TX_STATUS_GENERIC_SLOT                            // takes 18 symbols
JMP         , ( SC_TX_STATUS_CONTINUED & 0xFF),         // 1 + 16 symbols
RTNF        , 0x00,                                     // 1 symbol

// SC_TX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH          // takes skip + 319 symbols
JMP         , ( SC_TX_STATUS_CONTINUED & 0xFF),         // 1 + 16 symbols
WNT         , 0x01,                                     // next slot
BR          , ( SC_WAIT_319 & 0xFF),                    // 1 + 319 symbols

// SC_TX_STATUS_LONG_SLOT                               // takes 43 symbols
JMP         , ( SC_TX_STATUS_CONTINUED & 0xFF),         // 1 + 16 symbols
WT          , 0x19,                                     // 25 symbols
RTNF        , 0x00,                                     // 1 symbol

#ifdef undef
// SC_TX_FULL_SLOT                                      (takes 332 symbols)
WT          , 0x2F,                                     // 47 symbols, two less than sitel for the jmp to here and to LONG_SLOT_CRC
JMP         , ( SC_FULL_SLOT_CRC & 0xFF),               // 1 + 257
B_XON       , 0x00,
WT          , 0x0C,                                     // 12 symbols
B_XT        , 0x00,
WT          , 0x0C,                                     // 12 symbols
RTNF        , 0x00,                                     // 1 symbol

// SC_RX_FULL_SLOT                                      (takes 326 symbols)
WT          , 0x2C,                                     // 44 symbols, two less than sitel for the jmp to here and to LONG_SLOT_CRC
JMP         , ( SC_FULL_SLOT_CRC & 0xFF),               // 1 + 257 symbols
B_XON       , 0x00,
WT          , 0x0F,                                     // 15 symbols
B_XR        , 0x00,
WT          , 0x06,                                     // 6 symbols
RTNF        , 0x00,
#endif

// SC_TX_LONG_SLOT                                      (takes 652 symbols)
WT          , 0x2F,                                     // 47 symbols, two less than sitel for the jmp to here and to LONG_SLOT_CRC
JMP         , ( SC_LONG_SLOT_CRC & 0xFF),               // 1 + 577
B_XON       , 0x00,
WT          , 0x0C,                                     // 12 symbols
B_XT        , 0x00,
WT          , 0x0C,                                     // 12 symbols
RTNF        , 0x00,                                     // 1 symbol

// SC_RX_LONG_SLOT                                      (takes 646 symbols) ... minus 3 !!!
WT          , 0x2C,                                     // 44 symbols, two less than sitel for the jmp to here and to LONG_SLOT_CRC
JMP         , ( SC_LONG_SLOT_CRC & 0xFF),               // 1 + 577 symbols
B_XON       , 0x00,
WT          , 0x0F,                                     // 15 symbols
B_XR        , 0x00,
WT          , 0x03,                                     // 3 symbols
RTNF        , 0x00,

// SC_NIC_AND_WAIT_328
B_NIC    , 0x00,
BR       , ( SC_WAIT_327 & 0xff),
// SC_NIC_AND_WAIT_321
B_NIC    , 0x00,
BR       , ( SC_WAIT_320 & 0xff),
// SC_WAIT_592
WT          , 0x70,
// SC_WAIT_480
WT          , 0x01,
// SC_WAIT_479
WT          , 0x96,
// SC_WAIT_329
WT          , 0x02,
// SC_WAIT_327
WT          , 0x02,
// SC_WAIT_325
WT          , 0x02,
// SC_WAIT_323
WT          , 0x01,
// SC_WAIT_322
WT          , 0x01,
// SC_WAIT_321
WT          , 0x01,
// SC_WAIT_320
WT          , 0x01,
// SC_WAIT_319
WT          , 0xA9,                                     /* 169 symbols */
// SC_WAIT_150
WT          , 0x02,
// SC_WAIT_148
WT          , 0x34,
// SC_WAIT_96
WT          , 0x5F,
RTNF        , 0x00,                                     /* Rueckkehr */

// SC_RX_SA_FIELD_LOAD_INTERMEDIATE_RESULT              (takes 124 symbols)
WT          , 0x0D,                                     /* 13 Symbole warten */
B_XON       , 0x00,                                     /* X-CRC Berechnung im BMC einschalten */
B_SR        , 0x00,                                     /* S-Feld empfangen */ 
WT          , 0x01,                                     /* 1 Symbole warten */
WT          , 0x02,                                     /* 2 Symbol warten */
WT          , 0x1f,                                     /* 31 Symbole warten */
D_LDS       , 0x32,                                     /* Intermediate Encrypt Status aus DRAM Adr 0x32 */
WT          , 0x0b,                                     /* 11 Symbole warten */
D_LDS       , 0x00,                                     /* Stop loading Intermediate Encrypt Status */
B_AR2       , 0x17,                                     /* A-Feld und A-Feld CRC empfangen */
WT          , 0x3c,                                     /* 60 Symbole warten */
RTNF        , 0x00,                                     /* Rueckkehr */

// SC_RX_SA_FIELD_ADJUSTED_LOAD_AND_PREP_KEY            (takes ... symbols)
WT          , 0x0D,                                     /* 13 Symbole warten */
B_XON       , 0x00,                                     /* X-CRC Berechnung im BMC einschalten */
B_SR        , 0x00,                                     /* S-Feld empfangen */ 
EN_SL_ADJ   , 0x00,
WT          , 0x02,
JMP         , ( SC_LOAD_ENCRYPTION_KEY & 0xFF),         // 1 + 30 symbols 
WT          , 0x01,
WT          , 0x0B,                                     /* 11 Symbole warten */
WT          , 0x01,
B_AR2       , 0x17,                                     /* A-Feld und A-Feld CRC empfangen */
WT          , 0x3c,                                     /* 60 Symbole warten */
RTNF        , 0x00,                                     /* Rueckkehr */

// SC_RX_SA_FIELD_LOCK_NEW
UNLCK       , 0x00,                                     // reset LOCKED
JMP1        , ( SC_RX_SA_FIELD_UNLOCK_DUMMY & 0xFF),    // reset S_DETECT2 if set
WT          , 0x10,
B_XON       , 0x00,
B_SR        , 0x00,
WNT         , 0x04,                                     // wait 4 slots for valid s-field, that brings state to LOCKED
JMP1        , ( SC_RX_SA_FIELD_LOCKED_CONTINUED & 0xFF),
RTNF        , 0x00,

// SC_RX_SA_FIELD_LOCKED_CONTINUED
// D_LDS       , 0x32,                                     /* Intermediate Encrypt Status aus DRAM Adr 0x32 */
WT          , 0x01,
WT          , 0x0B,
WT          , 0x01,
// D_LDS       , 0x00,                                     /* Stop loading Intermediate Encrypt Status */
B_AR2       , 0x17,                                     /* A-Feld und A-Feld CRC empfangen */
WT          , 0x3B,                                     /* 59 Symbole warten */
RTN         , 0x00,                                     /* Rueckkehr */

// SC_RX_SA_FIELD_UNLOCK_DUMMY
RTN         , 0x00,

// SC_RX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH          (takes ... symbols) 
JMP         , ( SC_RX_STATUS_CONTINUED & 0xFF),         // 1 + 18 symbols 
WNT         , 0x01,                                     // next slot
BR          , ( SC_WAIT_319 & 0xFF),                    // 1 + 319 symbols

// SC_RX_STATUS_LONG_SLOT                               (takes 22 symbols)
JMP         , ( SC_RX_STATUS_CONTINUED & 0xFF),         // 1 + 18 symbols
WT          , 0x02,                                     // 2 symbols
RTNF        , 0x00,                                     // 1 symbol

#ifdef undef
// SC_RX_STATUS_GENERIC_SLOT                            (takes 20 symbols)
JMP         , ( SC_RX_STATUS_CONTINUED & 0xFF),         // 1 + 18 symbols
RTNF        , 0x00,                                     // 1 symbol
#endif

// SC_RX_STATUS_CONTINUED                               (takes 21 symbols)
D_WRS       , 0x32,
WT          , 0x0b,
D_WRS       , 0x00,
B_WRS       , 0x11,
#ifndef SC_MICROWIRE_RSSI
U_INT0      , 0x00,                                     // Interupt zum CR16C generieren (will be done in SC_RX_STATUS_PART_2 if applicable)
#endif
#ifdef SC_MICROWIRE_RSSI
WT          , 0x01,
#endif
D_RST       , 0x00,
WT          , 0x03,
B_RST       , 0x00,
RTN         , 0x00,
#ifdef undef    // 18 symbols
B_WRS       , 0x11,                                     /* BMC Status info nach DRAM Adr 0x11 schreiben */
WT          , 0x03,                                     /* 4 Byte Status info (wg. naechsten 2 Instruktionen) */
U_INT0      , 0x00,                                     /* Interupt zum CR16C generieren */
D_RST       , 0x00,                                     /* reset Keystream generator */
B_RST       , 0x00,                                     /* BMC in Powerdown/Schreiben beenden */
WT          , 0x01,                                     /* 1 Symbol warten */
M_WR        , 0x0c,                                     /* Data RAM Adr 0x0 über SO PIN */
WT          , 0x01,                                     /* 1 Symbol warten */
MEN1        , 0x00,                                     /* Microwire lesen vorbereiten (MEN1n/LE auf 1) */
M_RD        , 0x0d,                                     /* Microwire nach Data RAM Adr 0xd einlesen */
WT          , 0x03,                                     /* 2 Bytes einlesen */
MEN1N       , 0x00,                                     /* Microwire lesen beenden (MEN1n/LE auf 0) */
M_RST       , 0x00,                                     /* Lesen beenden */
RTN         , 0x00,
#endif

// SC_CLOCK_ON_AND_WAIT                                 JMPF = 1 BT
WT       , 0x01,                                        // P_LDH, 0x40, // 1 BT, pin 6 high
WT       , 0x11,                                        // ...old 0x12
RTNF     , 0x00,                                        // + 1 BT = 20 BT

// SC_LONG_SLOT_CRC                                     (takes 577 symbols)
JMP      , ( SC_SLOT_PART_CRC & 0xFF),                  // 1 + 63 symbols 
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
// SC_FULL_SLOT_CRC
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
JMP      , ( SC_SLOT_PART_CRC & 0xFF),
RTN      , 0x00,

// SC_SLOT_PART_CRC                                     (takes 63 symbols)
B_XON    , 0x00,
WT       , 0x0F,                                        // 15 symbols
B_XOFF   , 0x00,
WT       , 0x2D,                                        // 45 symbols
RTN      , 0x00,

// SC_TX_STATUS_CONTINUED                               (takes 16 cycles)
D_WRS    , 0x32,                                        /* write encription status (11 bytes) */
WT       , 0x0B,
D_WRS    , 0x00,                                        /* switch off write */
D_RST    , 0x00,
B_RST    , 0x00,
RTN      , 0x00,

// SC_CLOCK_OFF_AND_WAIT                                JMPF = 1 BT
WT       , 0x01,                                        // P_LDL, 0x40, // 1 BT, pin 6 low
WT       , 0x11,                                        // ...old 0x12
RTNF     , 0x00,                                        // + 1 BT = 20 BT

// SC_TX_SYNTH                                          (takes 457 symbols)
MEN1     , 0x00,                                        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x09,                                        /* DRAM Adr 0x09 to SO Pin */
WT       , 0x04,                                        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,                                        /* read und write stoppen */
MEN1N    , 0x00,                                        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,                                        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x03,                                        /* DRAM Adr 0x03 to SO Pin */
WT       , 0x04,                                        /* 3 Bytes schreiben (4-1) */
M_RST    , 0x00,                                        /* Schreiben stoppen */
MEN1N    , 0x00,                                        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

B_RC     , 0x1d,                                        /* Control Byte aus DRAM Adr 0x1d in BMC schreiben */
WT       , 0x05,                                        // 5 Symbole warten
M_WRS    , 0x2f,                                        // vermutlich DRAM Adr + 0x2f irgendwo hinschreiben
WT       , 0x03,                                        // 3 Symbole warten / x Bytes schreiben

B_RST    , 0x00,                                        /* BMC in Powerdown */
RTNF     , 0x00,

// SC_RX_SYNTH_TX_RSSI                                  (takes 457 symbols)
LD_PTR   , 0x03,                                        // 1 symbol
BR       , ( SC_RX_SYNTH_CONTINUE & 0xff),              // 1 + 455 symbols

// SC_RX_SYNTH                                          (takes 457 symbols)
LD_PTR   , 0x00,                                        /* LOAD_PTR auf 0 */
WT       , 0x01,                                        /* 1 Symbol warten */
/* fall-through */

// SC_RX_SYNTH_CONTINUE                                 (takes 455 symbols)
MEN1     , 0x00,                                        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0x06,                                        /* DRAM Adr 0x06 to SO Pin */
WT       , 0x04,                                        /* 3 Bytes schreiben */
M_RST    , 0x00,                                        /* Schreiben stoppen */
MEN1N    , 0x00,                                        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

MEN1     , 0x00,                                        /* Microwire schreiben vorbereiten (MEN1n/LE auf 1) */
M_WR     , 0xFF,                                        /* DRAM Adr 0x0 (LOAD_PTR) to SO Pin */
WT       , 0x04,                                        /* 3 Bytes schreiben */
M_RST    , 0x00,                                        /* Schreiben stoppen */
MEN1N    , 0x00,                                        /* Microwire schreiben beenden (MEN1n/LE auf 0) */

WT       , 0x06,                                        /* 6 Symbole warten */
B_RC     , 0x1d,                                        /* Adressbasis auf 0xe8 */
WT       , 0x09,                                        // 9 Symbole warten
B_RST    , 0x00,                                        /* BMC in Powerdown */
D_RST    , 0x00,                                        /* reset Keystream generator */
RTNF     , 0x00,                                        /* return far */

// SC_ADPCMSYNCSTART                                    (will be used)
WNT      , 0x01,
// SC_SLOTZERO , 0x00,
WT       , 0xf0,                                        /* new */
//WT       , 0xc8,                                        /* Wait n Time symbols */ 
//WT       , 0xc0,
A_LDR    , 0xa8,                                        /* Initialise start address of ADPCM channel 0 read buffer */ 
A_LDW    , 0x80,                                        /* Initialise start address of ADPCM channel 0 write buffer */ 
A_LDR1   , 0x28,                                        /* 0x28 */
A_LDW1   , 0x00,                                        /* 0x00 */
A_LDR2   , 0x78,
A_LDW2   , 0x50,
A_LDR3   , 0xc8,                                        /* 0xc8 */
A_LDW3   , 0xa0,                                        /* 0xa0 */
A_NORM   , 0x00,                                        /* The A_NORM instruction activates only those ADPCM channels, */ 
//A_STOFF  , 0x00,                                        /* ADPCM Side Tone Off ( */ 
//A_RCV0   , 0x00,                                        /* ADPCM Receive Volume, 0 dB */ 
WT       , 0xd8,                                        /* new */
WNT      , 0x01,                                        /* new */
SLOTZERO , 0x00,                                        /* new */
WSC      , 0x00,                                        /* new */
WNT      , 0x18,                                        /* wait a complete frame */ 
RTNF     , 0x00,                                        /* return far */ 

BR       , 0x01,                                        // unused
BR       , 0x01,                                        // unused
BR       , 0x01,                                        // unused
BR       , 0x01,                                        // unused

#ifdef undef
// SC_RSSI_SCAN_EXT_SLOT                                (takes 498 symbols)
WT       , 0x08,
M_WR     , 0x0c,
WT       , 0x01,
MEN1     , 0x00,
M_RD     , 0x0f,
WT       , 0x03,
MEN1N    , 0x00,
M_RST    , 0x00,
JMP      , ( SC_WAIT_479_BANK1 & 0xff),
RTNF     , 0x00,

// SC_RSSI_SCAN_FULL_SLOT                               // takes 10 symbols
M_WR     , 0x0c,
WT       , 0x01,
MEN1     , 0x00,
M_RD     , 0x0f,
WT       , 0x03,
MEN1N    , 0x00,
M_RST    , 0x00,
RTNF     , 0x00,
#endif

// SC_WAIT_330_BANK1                                    (330 symbols)
WT       , 0xB6,                                        // 182 symbols

// SC_WAIT_148_BANK1                                    (148 symbols)
WT       , 0x93,                                        /* 147 */
RTN      , 0x00,                                        /* Rueckkehr */

// SC_WAIT_479_BANK1                                    (479 symbols)
WT       , 0xF0,                                        /* 240 */
WT       , 0xEE,                                        /* 238 */
RTN      , 0x00,                                        /* Rueckkehr */

// SC_LOAD_ENCRYPTION_KEY                               ( takes jmp + 30 symbols)
D_LDK    , 0x23,                                        /* Multiframe, IV und Cipher Key in DCS */
WT       , 0x04,                                        /* insgesamt 16 Bytes laden */
M_WRS    , 0x26,                                        /* ControlDataField.IV32 nochmal laden */
M_WRS    , 0x26,                                        /* ControlDataField.IV32 nochmal laden */
M_WRS    , 0x26,                                        /* ControlDataField.IV32 nochmal laden */
WT       , 0x09,                                        /* letztes IV32 Byte und 8 Byte Cipher Key */
D_LDK    , 0x00,                                        /* Laden der Encryption Daten stoppen */
D_PREP2  , 0x00,                                        /* Preprocessing der Encryption Daten starten */
WT       , 0x09,                                        /* Wartezeit */
D_PREP2  , 0x00,                                        /* Preprocessing beenden */
RTN      , 0x00,

#ifdef SC_INTERNAL_RADIO_CALIBRATION
// SC_MODCAL_DO_CAL
// takes 3 + 4 * waittime (3 + 4 * 73 = 295)
R_LDH0   , 0x10,
// SC_MODCAL_WT
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
WT       , 0x01,
R_LDL0   , 0x10,
RTNF     , 0x00,

// SC_MODCAL_READ_RF_REG
// takes 10 Symbols
M_WR     , 0xff,
WT       , 0x01,
MEN1     , 0x00,
M_RD     , 0xff,
WT       , 0x03,
MEN1N    , 0x00,
M_RST    , 0x00,
RTNF     , 0x00,

// SC_MODCAL_WRITE_RF_REG
// takes 9 Symbols
MEN1     , 0x00,
M_WR     , 0xff,
WT       , 0x04,
M_RST    , 0x00,
MEN1N    , 0x00,
RTNF     , 0x00,
#endif // SC_INTERNAL_RADIO_CALIBRATION

#ifdef SC_MICROWIRE_RSSI
// SC_RX_STATUS_PART_2
M_WR     , 0x0C,        /* Register RSSI_REG einstellen */
WT       , 0x01,        /* 1 Symbol warten */
MEN1     , 0x00,        /* Microwire lesen vorbereiten (MEN1n/LE auf 1) */
M_RD     , 0x0D,        /* Microwire nach RssiData.RxHalf einlesen */
WT       , 0x03,        /* 2 Bytes einlesen */
MEN1N    , 0x00,        /* Microwire lesen beenden (MEN1n/LE auf 0) */
M_RST    , 0x00,        /* Lesen beenden */
U_INT0   , 0x00,        // Interupt zum CR16C generieren
RTNF     , 0x00,
#endif // SC_MICROWIRE_RSSI
};

#ifdef SC_INTERNAL_RADIO_CALIBRATION
uint8 SC_CalibrationSubroutineProgram[] =
{
// SC_MODCAL_START
B_RST    , 0x00,
BK_C     , ( SC14488_MODCAL_DATA_OFS >> BKC_SHIFT), /* Bank 7 */
LD_PTR   , 0x1e,        /* StopRf */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x0c,        /* SetBmcwShadow1 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x0f,        /* SetBmcwShadow2 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x18,        /* SetSynthCtrl1 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x00,        /* PllFzero */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
R_LDH0   , 0x02,
R_LDH0   , 0x05,
WT       , 0x0a,
R_LDH0   , 0x08,        /* 65 Bits */
WT       , 0x12,
R_LDL0   , 0x08,
WT       , 0x0a,        /* 94 Bits */
JMPF     , ( SC_MODCAL_DO_CAL & 0xff),     /* 389 Bits */ 
LD_PTR   , 0x21,        /* GaussGainResultFzero */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x23,        /* GaussGainMSBFzero */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x03,        /* PllFmax */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),    /* 421 Bits */
JMPF     , ( SC_MODCAL_DO_CAL & 0xff),      /* 810 Bits */ 
LD_PTR   , 0x25,        /* GaussGainResultFmax */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x27,        /* GaussGainMSBFmax */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x06,        /* PllFmin */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),/* 842 Bits */
JMPF     , ( SC_MODCAL_DO_CAL & 0xff),      /* 1137 Bits */
LD_PTR   , 0x29,        /* GaussGainResultFmin */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
LD_PTR   , 0x2b,        /* GaussGainMSBFmin */
JMPF     , ( SC_MODCAL_READ_RF_REG & 0xff),
R_LDL0   , 0x05,
R_LDL0   , 0x02,
LD_PTR   , 0x12,        /* ResetBmcwShadow1 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x15,        /* ResetBmcwShadow2 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x09,        /* ResetPll */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),
LD_PTR   , 0x1b,        /* ResetSynthCtrl1 */
JMPF     , ( SC_MODCAL_WRITE_RF_REG & 0xff),    /* 1201 */ 

// SC_MODCAL_WNT_LABEL
WNT      , 0x01,
// wait SC_DIP_SYNTH_OFFSET_TIME to proceed to next slot synth
WT       , 0x00,    // 0 = 256
WT       , ( ( SC_DIP_SYNTH_OFFSET_TIME - 1) % 256),
// SC_MODCAL_RETURN_LABEL
BR       , 0x00,    // template for back jump to main program loop
};
#endif // SC_INTERNAL_RADIO_CALIBRATION

