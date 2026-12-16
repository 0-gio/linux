
/****************************************************************************
*  Program/file: <BMCDISS.C>
*   
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: <FM>
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*   
*   
*  DESCRIPTION:
*   
*   
*   
*   
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info                                  
*****************************************************************************

$Author:   LHJ1  $
$Date:   23 Apr 2004 15:03:04  $
$Revision:   1.6  $
$Modtime:   23 Apr 2004 14:47:40  $
$Archive:   J:/sw/MODULES/DECT/MINIGAP/macfp/NATIONAL/vcs/bmcdiss.c_v  $

*/

/****************************************************************************
*                               Include files                                 
****************************************************************************/

#if defined(DIP_DUMP)

#include <string.h>

// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

#include <kernel.h>
#include <bmcpindef.h>
#include <serial.h>
#include <irtxeai.h>

static uint16 TotalOffset;
#if defined(SC14488) || defined(SC14441)
__no_init uint16 DumpBuf[0x200]; 
#else
#pragma dataseg=SEG_DIP_DUMP_BUF
__no_init uint16 DumpBuf[0x98]; 
#pragma dataseg=default
#endif

typedef enum {
  OPC_INDEX_UNKNOWN = 0,
  OPC_INDEX_BR,
  OPC_INDEX_JMP,
  OPC_INDEX_JMP1,
  OPC_INDEX_RTN,
  OPC_INDEX_BK_A1,
  OPC_INDEX_WNTM1,
  OPC_INDEX_WNTP1,
  OPC_INDEX_WNT,
  OPC_INDEX_WT,
  OPC_INDEX_RFDIS,
  OPC_INDEX_RFEN,
  OPC_INDEX_LD_PTR,
  OPC_INDEX_SLOTZERO,
  OPC_INDEX_BK_A,
  OPC_INDEX_BK_C,
  OPC_INDEX_BR_B0,
  OPC_INDEX_BR_B1,
  OPC_INDEX_JMPF,
  OPC_INDEX_RTNF,
  OPC_INDEX_BK_A3,
  OPC_INDEX_BK_MA,
  OPC_INDEX_BK_A2,
  OPC_INDEX_B_RST,
  OPC_INDEX_B_ST2,
  OPC_INDEX_B_PPT,
  OPC_INDEX_B_BTFM,
  OPC_INDEX_B_XT,
  OPC_INDEX_B_BTFU,
  OPC_INDEX_B_XOFF,
  OPC_INDEX_B_XON,
  OPC_INDEX_UNLCK,
  OPC_INDEX_B_SR,
  OPC_INDEX_B_BRFD,
  OPC_INDEX_B_XR,
  OPC_INDEX_EN_SL_ADJ,
  OPC_INDEX_B_BRFU,
  OPC_INDEX_B_RINV,
  OPC_INDEX_B_RON,
  OPC_INDEX_B_ST,
  OPC_INDEX_B_AT,
  OPC_INDEX_B_RC,
  OPC_INDEX_B_BT,
  OPC_INDEX_B_BTFP,
  OPC_INDEX_B_AT2,
  OPC_INDEX_B_WRS,
  OPC_INDEX_B_AR,
  OPC_INDEX_B_BR,
  OPC_INDEX_B_BRFP,
  OPC_INDEX_B_AR2,
  OPC_INDEX_D_RST,
  OPC_INDEX_D_PREP,
  OPC_INDEX_D_PREP2,
  OPC_INDEX_WSC,
  OPC_INDEX_A_RX,
  OPC_INDEX_A_TX,
  OPC_INDEX_U_VNMI,
  OPC_INDEX_B_DIV4,
  OPC_INDEX_B_DIV2,
  OPC_INDEX_B_DIV1,
  OPC_INDEX_D_LDK,
  OPC_INDEX_D_LDS,
  OPC_INDEX_D_WRS,
  OPC_INDEX_U_PSC,
  OPC_INDEX_U_INT0,
  OPC_INDEX_U_VINT,
  OPC_INDEX_B_WB_OFF,
  OPC_INDEX_B_WB_ON,
  OPC_INDEX_U_INT1,
  OPC_INDEX_U_INT2,
  OPC_INDEX_BRK,
  OPC_INDEX_U_INT3,
  OPC_INDEX_B_BTDU,
  OPC_INDEX_B_BTDP,
  OPC_INDEX_B_BRDU,
  OPC_INDEX_B_BRDP,
#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LD0,
  OPC_INDEX_R_LDL0,
#else
  OPC_INDEX_A_RCV0,
  OPC_INDEX_A_RCV36,
#endif
  OPC_INDEX_A_RCV30,
#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LD1,
  OPC_INDEX_R_LDH1,
  OPC_INDEX_R_LDL1,
#else
  OPC_INDEX_A_RCV24,
  OPC_INDEX_A_RCV18,
  OPC_INDEX_A_RCV12,
#endif
  OPC_INDEX_A_RCV6,
#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LDL2,
#else
  OPC_INDEX_A_RCV33,
#endif
  OPC_INDEX_A_RCV27,
  OPC_INDEX_A_RCV21,
  OPC_INDEX_A_RCV15,
  OPC_INDEX_A_RCV9,
  OPC_INDEX_A_RCV3,
  OPC_INDEX_M_INI0,
  OPC_INDEX_M_INI1,
  OPC_INDEX_MEN1N,
  OPC_INDEX_MEN1,
  OPC_INDEX_M_RST,
  OPC_INDEX_M_CON,
  OPC_INDEX_M_WRS,
  OPC_INDEX_M_WR,
  OPC_INDEX_M_RD,
  OPC_INDEX_A_RST,
  OPC_INDEX_A_MUTE,
  OPC_INDEX_A_STOFF,
  OPC_INDEX_A_NORM,
  OPC_INDEX_A_LDR,
  OPC_INDEX_A_LDW,
  OPC_INDEX_A_MTOFF,
  OPC_INDEX_A_MUTE1,
  OPC_INDEX_A_MTOFF1,
  OPC_INDEX_A_STON,
  OPC_INDEX_A_LDR1,
  OPC_INDEX_A_LDW1,
  OPC_INDEX_A_RST2,
  OPC_INDEX_A_MUTE2,
  OPC_INDEX_A_LDR2,
  OPC_INDEX_A_LDW2,
  OPC_INDEX_A_MTOFF2,
  OPC_INDEX_A_MUTE3,
  OPC_INDEX_A_MTOFF3,
  OPC_INDEX_A_LDR3,
  OPC_INDEX_A_LDW3,
  OPC_INDEX_A_RST3,
  OPC_INDEX_P_FAD,
  OPC_INDEX_P_ANT,
  OPC_INDEX_P_LD,
  OPC_INDEX_P_EN,
  OPC_INDEX_P_SC,
  OPC_INDEX_A_RST1,
  OPC_INDEX_P_LDL,
  OPC_INDEX_P_LDH,

} opcode_index_t;

static const uint8 OpcodeIndex [256] = {
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_BR,
  OPC_INDEX_JMP,
  OPC_INDEX_JMP1,
  OPC_INDEX_RTN,
  OPC_INDEX_BK_A1,
  OPC_INDEX_WNTM1,
  OPC_INDEX_WNTP1,
  OPC_INDEX_WNT,
  OPC_INDEX_WT,
  OPC_INDEX_RFDIS,
  OPC_INDEX_RFEN,
  OPC_INDEX_LD_PTR,
  OPC_INDEX_SLOTZERO,
  OPC_INDEX_BK_A,
  OPC_INDEX_BK_C,

  OPC_INDEX_BR_B0,
  OPC_INDEX_BR_B1,
  OPC_INDEX_JMPF,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_RTNF,
  OPC_INDEX_BK_A3,
  OPC_INDEX_BK_MA,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_BK_A2,
  OPC_INDEX_UNKNOWN,

  OPC_INDEX_B_RST,
  OPC_INDEX_B_ST2,
  OPC_INDEX_B_PPT,
  OPC_INDEX_B_BTFM,
  OPC_INDEX_B_XT,
  OPC_INDEX_B_BTFU,
  OPC_INDEX_B_XOFF,
  OPC_INDEX_B_XON,
  OPC_INDEX_UNLCK,
  OPC_INDEX_B_SR,
  OPC_INDEX_B_BRFD,
  OPC_INDEX_B_XR,
  OPC_INDEX_EN_SL_ADJ,
  OPC_INDEX_B_BRFU,
  OPC_INDEX_B_RINV,
  OPC_INDEX_B_RON,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_ST,
  OPC_INDEX_B_AT,
  OPC_INDEX_B_RC,
  OPC_INDEX_B_BT,
  OPC_INDEX_B_BTFP,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_AT2,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_WRS,
  OPC_INDEX_B_AR,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_BR,
  OPC_INDEX_B_BRFP,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_AR2,

  OPC_INDEX_D_RST,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_D_PREP,
  OPC_INDEX_D_PREP2,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_WSC,
  OPC_INDEX_A_RX,
  OPC_INDEX_A_TX,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_U_VNMI,
  OPC_INDEX_B_DIV4,
  OPC_INDEX_B_DIV2,
  OPC_INDEX_B_DIV1,

  OPC_INDEX_D_LDK,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_D_LDS,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_D_WRS,

  OPC_INDEX_U_PSC,
  OPC_INDEX_U_INT0,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_U_VINT,
  OPC_INDEX_B_WB_OFF,
  OPC_INDEX_B_WB_ON,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_U_INT1,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_U_INT2,
  OPC_INDEX_BRK,
  OPC_INDEX_U_INT3,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_BTDU,
  OPC_INDEX_B_BTDP,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_B_BRDU,
  OPC_INDEX_B_BRDP,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LD0,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_R_LDL0,
#else
  OPC_INDEX_A_RCV0,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_RCV36,
#endif
  OPC_INDEX_A_RCV30,
#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LD1,
  OPC_INDEX_R_LDH1,
  OPC_INDEX_R_LDL1,
#else
  OPC_INDEX_A_RCV24,
  OPC_INDEX_A_RCV18,
  OPC_INDEX_A_RCV12,
#endif
  OPC_INDEX_A_RCV6,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
#if defined(SC14488) || defined(SC14441)
  OPC_INDEX_R_LDL2,
#else
  OPC_INDEX_A_RCV33,
#endif
  OPC_INDEX_A_RCV27,
  OPC_INDEX_A_RCV21,
  OPC_INDEX_A_RCV15,
  OPC_INDEX_A_RCV9,
  OPC_INDEX_A_RCV3,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

  OPC_INDEX_M_INI0,
  OPC_INDEX_M_INI1,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_MEN1N,
  OPC_INDEX_MEN1,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_M_RST,
  OPC_INDEX_M_CON,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_M_WRS,
  OPC_INDEX_M_WR,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_M_RD,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

  OPC_INDEX_A_RST,
  OPC_INDEX_A_MUTE,
  OPC_INDEX_A_STOFF,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_NORM,
  OPC_INDEX_A_LDR,
  OPC_INDEX_A_LDW,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_MTOFF,
  OPC_INDEX_A_MUTE1,
  OPC_INDEX_A_MTOFF1,
  OPC_INDEX_A_STON,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_LDR1,
  OPC_INDEX_A_LDW1,

  OPC_INDEX_A_RST2,
  OPC_INDEX_A_MUTE2,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_LDR2,
  OPC_INDEX_A_LDW2,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_MTOFF2,
  OPC_INDEX_A_MUTE3,
  OPC_INDEX_A_MTOFF3,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_LDR3,
  OPC_INDEX_A_LDW3,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_A_RST3,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_P_FAD,
  OPC_INDEX_P_ANT,
  OPC_INDEX_P_LD,
  OPC_INDEX_P_EN,
  OPC_INDEX_P_SC,
  OPC_INDEX_A_RST1,
  OPC_INDEX_P_LDL,
  OPC_INDEX_P_LDH,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,
  OPC_INDEX_UNKNOWN,

};
  
static const char *OpcodeNames [] =
{
  "UNKNOWN",    // 0
  "BR",         // 1
  "JMP",        // 2
  "JMP1",       // 3
  "RTN",        // 4
  "BK_A1",      // 5
  "WNTM1",      // 6
  "WNTP1",      // 7
  "WNT",        // 8
  "WT",         // 9
  "RFDIS",      //0x0a
  "RFEN",       //0x0b
  "LD_PTR",     //0x0c
  "SLOTZERO",   //0x0d
  "BK_A",       //0x0e
  "BK_C",       //0x0f
  "BR_B0",      //0x10
  "BR_B1",      //0x11
  "JMPF",       //0x12
  "RTNF",       //0x14
  "BK_A3",      //0x15
  "BK_MA",      //0x16
  "BK_A2",      //0x1E
  "B_RST",      //0x20
  "B_ST2",      //0x21
  "B_PPT",      //0x22
  "B_BTFM",     //0x23
  "B_XT",       //0x24
  "B_BTFU",     //0x25
  "B_XOFF",     //0x26
  "B_XON",      //0x27
  "UNLCK",      //0x28
  "B_SR",       //0x29
  "B_BRFD",     //0x2a
  "B_XR",       //0x2b
  "EN_SL_ADJ",  //0x2c
  "B_BRFU",     //0x2d
  "B_RINV",     //0x2e
  "B_RON",      //0x2f
  "B_ST",       //0x31
  "B_AT",       //0x32
  "B_RC",       //0x33
  "B_BT",       //0x34
  "B_BTFP",     //0x35
  "B_AT2",      //0x37
  "B_WRS",      //0x39
  "B_AR",       //0x3a
  "B_BR",       //0x3c
  "B_BRFP",     //0x3d
  "B_AR2",      //0x3f
  "D_RST",      //0x40
  "D_PREP",     //0x44
  "D_PREP2",    //0x45
  "WSC",        //0x48
  "A_RX",       //0x49
  "A_TX",       //0x4a
  "U_VNMI",     //0x4c
  "B_DIV4",     //0x4d
  "B_DIV2",     //0x4e
  "B_DIV1",     //0x4f

  "D_LDK",      //0x50
  "D_LDS",      //0x57
  "D_WRS",      //0x5f

  "U_PSC",      //0x60
  "U_INT0",     //0x61
  "U_VINT",     //0x63
  "B_WB_OFF",   //0x64
  "B_WB_ON",    //0x65
  "U_INT1",     //0x6b
  "U_INT2",     //0x6d
  "BRK",        //0x6e
  "U_INT3",     //0x6f

  "B_BTDU",     //0x71
  "B_BTDP",     //0x72
  "B_BRDU",     //0x79
  "B_BRDP",     //0x7a

#if defined(SC14488) || defined(SC14441)
  "R_LD0",      //0x80
  "R_LDL0",     //0x82
#else
  "A_RCV0",     //0x80
  "A_RCV36",    //0x82
#endif
  "A_RCV30",    //0x83
#if defined(SC14488) || defined(SC14441)
  "R_LD1",
  "R_LDH1",
  "R_LDL1",
#else
  "A_RCV24",    //0x84
  "A_RCV18",    //0x85
  "A_RCV12",    //0x86
#endif
  "A_RCV6",     //0x87
#if defined(SC14488) || defined(SC14441)
  "R_LDL2",
#else
  "A_RCV33",    //0x8a
#endif
  "A_RCV27",    //0x8b
  "A_RCV21",    //0x8c
  "A_RCV15",    //0x8d
  "A_RCV9",     //0x8e
  "A_RCV3",     //0x8f

  "M_INI0",     //0xa0
  "M_INI1",     //0xa1
  "MEN1N",      //0xa4
  "MEN1",       //0xa5
  "M_RST",      //0xa9
  "M_CON",      //0xaa

  "M_WRS",      //0xb8
  "M_WR",       //0xb9
  "M_RD",       //0xbc

  "A_RST",      //0xc0
  "A_MUTE",     //0xc1
  "A_STOFF",    //0xc2
  "A_NORM",     //0xc5
  "A_LDR",      //0xc6
  "A_LDW",      //0xc7
  "A_MTOFF",    //0xc9
  "A_MUTE1",    //0xca  
  "A_MTOFF1",   //0xcb
  "A_STON",     //0xcc
  "A_LDR1",     //0xce
  "A_LDW1",     //0xcf

  "A_RST2",     //0xd0
  "A_MUTE2",    //0xd1
  "A_LDR2",     //0xd6
  "A_LDW2",     //0xd7
  "A_MTOFF2",   //0xd9
  "A_MUTE3",    //0xda
  "A_MTOFF3",   //0xdb
  "A_LDR3",     //0xde
  "A_LDW3",     //0xdf

  "A_RST3",     //0xe3
  "P_FAD",      //0xe6
  "P_ANT",      //0xe7
  "P_LD",       //0xe8
  "P_EN",       //0xe9
  "P_SC",       //0xea
  "A_RST1",     //0xeb
  "P_LDL",      //0xec
  "P_LDH",      //0xed
};

void DipDumpInit (uint16 TotalLen, uint16 Offset)
{
  TotalLen <<= 1;   /* BMC_SRam has short opcodes */
  if (TotalLen > sizeof (DumpBuf)) {
    TotalLen = sizeof (DumpBuf);
  }
  TotalOffset = Offset;
  memcpy (DumpBuf, (uint8 *)&BMC_SRam[Offset], TotalLen);
}

void DipDump (uint16 Len, uint16 Offset)
{
  uint16 i, Opcode;

  for (i=0; (i<Len) && (((Offset - TotalOffset) << 1) < 
      sizeof (DumpBuf)); i++, Offset++) {

      Opcode = DumpBuf[Offset-TotalOffset];
      PRINTF( "Dip Adr [%*B]:%s\t%*B\n", 2, (uint8 *)&Offset, OpcodeNames[OpcodeIndex[Opcode >> 8]], 1, (uint8 *)&Opcode );
  }
}

#endif
 
