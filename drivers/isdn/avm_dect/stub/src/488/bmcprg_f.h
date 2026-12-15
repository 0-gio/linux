#define SLOT_BANK_BASE_OFS              0x000
#define SLOT_BANK_SIZE                  0x40

#define FP_DECT_BUFFER_BASE_0           0x000

#define FP_DECT_BUFFER_BASE_1           ( FP_DECT_BUFFER_BASE_0 + 0x100)    // 0x100
#define FP_DECT_TX_DATA_BUFFER_6_OFS    ( FP_DECT_BUFFER_BASE_1 + 0x0A0)    

#define FP_DECT_BUFFER_BASE_2           ( FP_DECT_BUFFER_BASE_1 + 0x100)    // 0x200
// #define FP_DECT_TX_ADPCM_BUFFER_0_OFS   FP_DECT_BUFFER_BASE_2
// #define FP_DECT_TX_ADPCM_BUFFER_1_OFS   ( FP_DECT_BUFFER_BASE_2 + 0x028)
#define FP_DECT_RX_MUTE_BUFFER_OFS      ( FP_DECT_BUFFER_BASE_2 + 0x050) 
#define FP_DECT_RX_DATA_BUFFER_1_OFS    ( FP_DECT_BUFFER_BASE_2 + 0x0A0) 

#define FP_DECT_BUFFER_BASE_3           ( FP_DECT_BUFFER_BASE_2 + 0x100)    // 0x300
// #define FP_DECT_TX_ADPCM_BUFFER_2_OFS   FP_DECT_BUFFER_BASE_3
// #define FP_DECT_TX_ADPCM_BUFFER_3_OFS   ( FP_DECT_BUFFER_BASE_3 + 0x028)
#define FP_DECT_RX_DATA_BUFFER_2_OFS    ( FP_DECT_BUFFER_BASE_3 + 0x050) 
#define FP_DECT_RX_DATA_BUFFER_3_OFS    ( FP_DECT_BUFFER_BASE_3 + 0x0A0) 

#define FP_DECT_BUFFER_BASE_4           ( FP_DECT_BUFFER_BASE_3 + 0x100)    // 0x400
#define FP_DECT_RX_DATA_BUFFER_4_OFS    FP_DECT_BUFFER_BASE_4
#define FP_DECT_RX_DATA_BUFFER_5_OFS    ( FP_DECT_BUFFER_BASE_4 + 0x050)
#define FP_DECT_RX_DATA_BUFFER_6_OFS    ( FP_DECT_BUFFER_BASE_4 + 0x0A0)

#define FP_DECT_BUFFER_BASE_5           ( FP_DECT_BUFFER_BASE_4 + 0x100)    // 0x500
#define FP_DECT_TX_MUTE_BUFFER_OFS      FP_DECT_BUFFER_BASE_5
#define FP_DECT_TX_DATA_BUFFER_1_OFS    ( FP_DECT_BUFFER_BASE_5 + 0x050)
#define FP_DECT_TX_DATA_BUFFER_2_OFS    ( FP_DECT_BUFFER_BASE_5 + 0x0A0)

#define FP_DECT_BUFFER_BASE_6           ( FP_DECT_BUFFER_BASE_5 + 0x100)    // 0x600
#define FP_DECT_TX_DATA_BUFFER_3_OFS    FP_DECT_BUFFER_BASE_6
#define FP_DECT_TX_DATA_BUFFER_4_OFS    ( FP_DECT_BUFFER_BASE_6 + 0x050)
#define FP_DECT_TX_DATA_BUFFER_5_OFS    ( FP_DECT_BUFFER_BASE_6 + 0x0A0)

#define FP_DECT_BUFFER_BASE_7           ( FP_DECT_BUFFER_BASE_6 + 0x100)    // 0x700
#define SC14488_MODCAL_DATA_OFS         FP_DECT_BUFFER_BASE_7

#define SCRATCHBUFFER_OFS               FP_DECT_RX_MUTE_BUFFER_OFS

#define TX_SLOT_OFFSET_SET_BK           0
#define TX_SLOT_OFFSET_SA_FIELD         1
#define TX_SLOT_OFFSET_DSP_INT          2
#define TX_SLOT_OFFSET_AUDIO            3
#define TX_SLOT_OFFSET_WORK             5
#define TX_SLOT_OFFSET_PREP             6
#define TX_SLOT_OFFSET_AFTER_WORK       8

#define RX_SLOT_OFFSET_SET_BK           0
#define RX_SLOT_OFFSET_SA_FIELD         1
#define RX_SLOT_OFFSET_DSP_INT          2
#define RX_SLOT_OFFSET_AUDIO            3
#define RX_SLOT_OFFSET_STATUS           7
#define RX_SLOT_OFFSET_PREP             8
#define RX_SLOT_OFFSET_AFTER_WORK       10

#define JMPF_ADPCMSYNCSTART             0x2
#define FP_SLOT_0                       0x3
#define FP_SLOT_1                       0xB
#define FP_SLOT_2                       0xD
#define FP_SLOT_3                       0x15
#define FP_SLOT_4                       0x17
#define FP_SLOT_5                       0x1F
#define FP_SLOT_6                       0x21
#define FP_SLOT_7                       0x29
#define FP_SLOT_8                       0x2B
#define FP_SLOT_9                       0x33
#define FP_SLOT_10                      0x35
#define FP_SLOT_11                      0x3D
#define FP_SLOT_12                      0x40
#define FP_SLOT_13                      0x4A
#define FP_SLOT_14                      0x4E
#define FP_SLOT_15                      0x58
#define FP_SLOT_16                      0x5C
#define FP_SLOT_17                      0x66
#define FP_SLOT_18                      0x6A
#define FP_SLOT_19                      0x74
#define FP_SLOT_20                      0x78
#define FP_SLOT_21                      0x82
#define FP_SLOT_22                      0x86
#define FP_SLOT_23                      0x90
#define FP_SLOT_LOOP_BR                 0x93

#define FP_MainProgramStart                 0x2
#define A_NORM_COMMAND                      0x3F
#define A_RCV_COMMAND                       0x4B
#define TX_SA_FIELD                         0x94
#define TX_LONG_SLOT                        0xA4
#define RX_LONG_SLOT                        0xAD
#define WAIT_778                            0xB5
#define WAIT_675                            0xB6
#define WAIT_399                            0xB8
#define WAIT_332                            0xB9
#define WAIT_325                            0xBA
#define WAIT_148                            0xBB
#define RX_SA_FIELD                         0xBD
#define WAIT_FRAMESYNC                      0xC7
#define READ_LONG_RX_STATUS                 0xC9
#define TX_FULL_SLOT                        0xCF
#define READ_FULL_RX_STATUS                 0xD4
#define READ_RX_RSSI                        0xDB
#define LONG_SLOT_CRC                       0xE6
#define LONG_SLOT_PART_CRC                  0xF0
#define WRITE_TX_STATUS                     0xF5
#define TX_SYNT                             0x102
#define TX_SET_BMC_CTRL                     0x10d
#define TX_PP                               0x110
#define NIC_AND_WAIT_324                    0x112
/*--- #define RX_SYNT_TX_RSSI                     0x116 ---*/
#define RX_SYNT                             0x11B
#define RX_SYNT_CONTINUE                    0x11F
#define NIC_AND_TX_FULL_SLOT                0x12D
#define ADPCMSYNCSTART                      0x135
#define RX_SYNT_TX_RSSI                     0x142
#define RSSI_SCAN_FULL_SLOT                 0x154
#define MODCAL_START                        0x160
#define MODCAL_RETURN_LABEL                 0x190
#define MODCAL_DO_CAL                       0x194
#define MODCAL_WT                           0x195
#define MODCAL_READ_RF_REG                  0x19B
#define MODCAL_WRITE_RF_REG                 0x1A3
#define MODCAL_END                          0x1A9
#define TX_LONG_SLOT_SYNC                   0x1A9
#define LONG_SLOT_CRC_SYNC                  0x1B2
#define LONG_SLOT_PART_CRC_2                0x1BC
#define LONG_SLOT_PART_CRC_SYNC             0x1C1
#define TX_FULL_SLOT_SYNC                   0x1C8
#define FWAIT_348                           0x1CE
#define FWAIT_282                           0x1CF
#define TX_SYNT_EXT                         ( FWAIT_282 + 3)
#define RX_SA_FIELD_LOCK_NEW                ( TX_SYNT_EXT + 18)
#define RX_SA_FIELD_LOCKED_CONTINUED        ( RX_SA_FIELD_LOCK_NEW + 8)
#define RX_SA_FIELD_UNLOCK_DUMMY            ( RX_SA_FIELD_LOCKED_CONTINUED + 6)
#define MainProgramEnd                      ( RX_SA_FIELD_UNLOCK_DUMMY + 1) // 0x1D2

#define InitSenduWire                       0x0C9
#define InitBMCprogram                      MainProgramEnd          // 0x1D2
#define InitBMCprogramEnd                   ( InitBMCprogram + 205) // 0x29F
#define StopBMCprogram                      ( InitBMCprogramEnd)    // 0x29F
#define StopBMCprogramEnd                   ( StopBMCprogram + 15)  // 0x2AE

