#if defined( SC14434)
    #define SC_MICROWIRE_RSSI
#endif
#if defined( SC14488) || defined( SC14441)
    #define SC_INTERNAL_RADIO_CALIBRATION
#endif

#define SC_DIP_SYNTH_OFFSET_TIME                        320

#define SC_SequencerMainProgramStart                    0x2
#define SC_SLOT_DIP_SPACE                               8
#define SC_TEMPORARY_IDLE_SLOT_ADDRESS                  ( ( SC_SequencerMainProgramStart + 1) + ( SC_NUMBER_OF_SLOTS * SC_SLOT_DIP_SPACE))
// #define SC_TEMPORARY_IDLE_SLOT_ADDRESS_2                ( ( SC_SequencerMainProgramStart + 1) + ( ( SC_NUMBER_OF_SLOTS + 1) * SC_SLOT_DIP_SPACE))

#ifdef SC_INTERNAL_RADIO_CALIBRATION
    #define SC_CalibrationSubroutineProgramStart            ( SC_TEMPORARY_IDLE_SLOT_ADDRESS + SC_SLOT_DIP_SPACE)
    #define SC_MODCAL_START                                 SC_CalibrationSubroutineProgramStart
    #define SC_MODCAL_WNT_LABEL                             ( SC_MODCAL_START + 48)
    #define SC_MODCAL_RETURN_LABEL                          ( SC_MODCAL_WNT_LABEL + 3)
#endif // SC_INTERNAL_RADIO_CALIBRATION

#define SC_SequencerSubroutineProgramStart              0x100
#define SC_TX_SA_FIELD_LOAD_AND_PREP_KEY                SC_SequencerSubroutineProgramStart
#define SC_TX_SA_FIELD_LOAD_INTERMEDIATE_RESULT         ( SC_TX_SA_FIELD_LOAD_AND_PREP_KEY + 18)
#define SC_TX_STATUS_GENERIC_SLOT                       ( SC_TX_SA_FIELD_LOAD_INTERMEDIATE_RESULT + 10)
// #define SC_TX_STATUS_GENERIC_SLOT                       ( SC_TX_SA_FIELD_LOAD_AND_PREP_KEY + 18)
#define SC_TX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH     ( SC_TX_STATUS_GENERIC_SLOT + 2)
#define SC_TX_STATUS_LONG_SLOT                          ( SC_TX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH + 3)

/*
#define SC_TX_FULL_SLOT                                 ( SC_TX_STATUS_LONG_SLOT + 3)
#define SC_RX_FULL_SLOT                                 ( SC_TX_FULL_SLOT + 7)
*/

#define SC_TX_LONG_SLOT                                 ( SC_TX_STATUS_LONG_SLOT + 3)
// #define SC_TX_LONG_SLOT                                 ( SC_RX_FULL_SLOT + 7)
#define SC_RX_LONG_SLOT                                 ( SC_TX_LONG_SLOT + 7)
#define SC_NIC_AND_WAIT_328                             ( SC_RX_LONG_SLOT + 7)
#define SC_NIC_AND_WAIT_321                             ( SC_NIC_AND_WAIT_328 + 2)
#define SC_WAIT_592                                     ( SC_NIC_AND_WAIT_321 + 2)
#define SC_WAIT_480                                     ( SC_WAIT_592 + 1)                 // 0xB7
#define SC_WAIT_479                                     ( SC_WAIT_480 + 1)                 // 0xB8
#define SC_WAIT_329                                     ( SC_WAIT_479 + 1)                 // 0xB9
#define SC_WAIT_327                                     ( SC_WAIT_329 + 1)                 // 0xB9
#define SC_WAIT_325                                     ( SC_WAIT_327 + 1)                 // 0xB9
#define SC_WAIT_323                                     ( SC_WAIT_325 + 1)                 // 0xB9
#define SC_WAIT_322                                     ( SC_WAIT_323 + 1)                 // 0xB9
#define SC_WAIT_321                                     ( SC_WAIT_322 + 1)                 // 0xB9
#define SC_WAIT_320                                     ( SC_WAIT_321 + 1)                 // 0xB9
#define SC_WAIT_319                                     ( SC_WAIT_320 + 1)                 // 0xBA
// #define SC_WAIT_323                                     ( SC_WAIT_325 + 1)                 // 0xB9
// #define SC_WAIT_319                                     ( SC_WAIT_323 + 1)                 // 0xBA

#define SC_WAIT_150                                     ( SC_WAIT_319 + 1)                 // 0xBB
#define SC_WAIT_148                                     ( SC_WAIT_150 + 1)                 // 0xBC
#define SC_WAIT_96                                      ( SC_WAIT_148 + 1)
#define SC_RX_SA_FIELD_LOAD_INTERMEDIATE_RESULT         ( SC_WAIT_96 + 2)
#define SC_RX_SA_FIELD_ADJUSTED_LOAD_AND_PREP_KEY       ( SC_RX_SA_FIELD_LOAD_INTERMEDIATE_RESULT + 12)
#define SC_RX_SA_FIELD_LOCK_NEW                         ( SC_RX_SA_FIELD_ADJUSTED_LOAD_AND_PREP_KEY + 12)
#define SC_RX_SA_FIELD_LOCKED_CONTINUED                 ( SC_RX_SA_FIELD_LOCK_NEW + 8)
#define SC_RX_SA_FIELD_UNLOCK_DUMMY                     ( SC_RX_SA_FIELD_LOCKED_CONTINUED + 6)
#define SC_RX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH     ( SC_RX_SA_FIELD_UNLOCK_DUMMY + 1)
#define SC_RX_STATUS_LONG_SLOT                          ( SC_RX_STATUS_FULL_SLOT_PLUS_OFFSET_TO_SYNTH + 3)
// #define SC_WAIT_469_X                                     ( SC_RX_STATUS_LONG_SLOT + 3)
// #define SC_WAIT_468_X                                     ( SC_WAIT_469_X + 1)
// #define SC_RX_STATUS_GENERIC_SLOT                       ( SC_WAIT_468_X + 2)
// #define SC_RX_STATUS_GENERIC_SLOT                       ( SC_RX_STATUS_LONG_SLOT + 3)
#define SC_RX_STATUS_CONTINUED                          ( SC_RX_STATUS_LONG_SLOT + 3)

#define SC_CLOCK_ON_AND_WAIT                            ( SC_RX_STATUS_CONTINUED + 9)
// #define SC_CLOCK_ON_AND_WAIT                            ( SC_RX_STATUS_CONTINUED + 14)

#define SC_LONG_SLOT_CRC                                ( SC_CLOCK_ON_AND_WAIT + 3)
#define SC_FULL_SLOT_CRC                                ( SC_LONG_SLOT_CRC + 5)
#define SC_SLOT_PART_CRC                                ( SC_FULL_SLOT_CRC + 5)
#define SC_TX_STATUS_CONTINUED                          ( SC_SLOT_PART_CRC + 5)
#define SC_CLOCK_OFF_AND_WAIT                           ( SC_TX_STATUS_CONTINUED + 6)
#define SC_TX_SYNTH                                     ( SC_CLOCK_OFF_AND_WAIT + 3)       // 0x102
#define SC_RX_SYNTH_TX_RSSI                             ( SC_TX_SYNTH + 16)                // 0x117
#define SC_RX_SYNTH                                     ( SC_RX_SYNTH_TX_RSSI + 2)         // 0x11A
#define SC_RX_SYNTH_CONTINUE                            ( SC_RX_SYNTH + 2)                 // 0x11C
#define SC_ADPCMSYNCSTART                               ( SC_RX_SYNTH_CONTINUE + 16)       // 0x135
/*
#define SC_RSSI_SCAN_EXT_SLOT                           ( SC_ADPCMSYNCSTART + 21)          // 0x14A
#define SC_RSSI_SCAN_FULL_SLOT                          ( SC_RSSI_SCAN_EXT_SLOT + 10)      // 0x154
*/
#define SC_WAIT_330_BANK1                               ( SC_ADPCMSYNCSTART + 21)      // 0x15D
// #define SC_WAIT_330_BANK1                               ( SC_RSSI_SCAN_FULL_SLOT + 8)      // 0x15D
/*T*/
#define SC_WAIT_148_BANK1                               ( SC_WAIT_330_BANK1 + 1)
#define SC_WAIT_479_BANK1                               ( SC_WAIT_148_BANK1 + 2)           // 0x15D
#define SC_LOAD_ENCRYPTION_KEY                          ( SC_WAIT_479_BANK1 + 3)

#ifdef SC_INTERNAL_RADIO_CALIBRATION
    // calibration subroutines
    #define SC_MODCAL_DO_CAL                                ( SC_LOAD_ENCRYPTION_KEY + 11)
    #define SC_MODCAL_WT                                    ( SC_MODCAL_DO_CAL + 1)
    #define SC_MODCAL_READ_RF_REG                           ( SC_MODCAL_WT + 6)
    #define SC_MODCAL_WRITE_RF_REG                          ( SC_MODCAL_READ_RF_REG + 8)
#endif // SC_INTERNAL_RADIO_CALIBRATION

#ifdef SC_MICROWIRE_RSSI
    #define SC_RX_STATUS_PART_2                             ( SC_LOAD_ENCRYPTION_KEY + 11)
#endif // SC_MICROWIRE_RSSI

