/*---------------------------------------------------------------------------*\

 * $Id: x25_base.h 1.7 2001/01/23 10:18:11Z HJOrtmann Exp $

 * $Log: x25_base.h $
 * Revision 1.7  2001/01/23 10:18:11Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.6  1999/03/01 16:36:56Z  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.5  1998/01/16 15:25:39  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1997/01/30 16:14:42  HJORTMANN
 * - HJO: second try ...
 * Revision 1.3  1997/01/30 15:00:03  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.2  1996/07/18 16:39:59  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.1  1996/03/08 16:22:10  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* Globale X25 - Vereinbarungen */

#ifndef _X25_BASE_H
#define _X25_BASE_H

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_irq.h"
/*-------------------------------------------------------------------------*\
 * BitMaske um das Kommandobyte bei Rr, Rnr, Rej analysieren zu kînnen.
 * Hier mÅssen die P(R)-Bits zu Null werden, bevor der Scanner das Kommando
 * interpretiert.
\*-------------------------------------------------------------------------*/
#define X25B_RrRnrRej        0x1f
/*-------------------------------------------------------------------------*\
 * Unterscheidet zwischen Datenpaket
\*-------------------------------------------------------------------------*/
#define X25B_DataId          0x01
/*-------------------------------------------------------------------------*\
 * Bitmasken fÅr das L, Q, D, M-Bit und den Modulomode
\*-------------------------------------------------------------------------*/
#define X25B_No_QDL_Bits     0x00
#define X25B_BitL            0x80
#define X25B_BitQ            0x80
#define X25B_BitD            0x40
#define X25B_BitM            0x10
#define X25B_BitMod8         0x10
#define X25B_BitMod128       0x20
/*-------------------------------------------------------------------------*\
 * Maximalwerte fÅr WindowSize und PaketSize
\*-------------------------------------------------------------------------*/
#define X25C_MaxWindowSize   7
/* 4096 wird nicht unterstÅtzt */
#define X25C_MaxPaketSize    2048
/*-------------------------------------------------------------------------*\
 * Defaultwerte fÅr WindowSize und PaketSize
\*-------------------------------------------------------------------------*/
        /* Default Grî·e eines UserDataPaketes (nicht mit Iframe) */
        /* verwechseln */
#define X25C_DefaultPaketSize  128
        /* Default Anzahl UnbestÑtigte Pakete */
#define X25C_DefaultWindowSize 2
/*-------------------------------------------------------------------------*\
 * Alle X25 - Pakete
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25C_CallReq_IncomingCall    = 0x0b,
    X25C_RestartReqInd           = 0xfb,
    X25C_CallConnectedAccepted   = 0x0f,
    X25C_ClearReqInd             = 0x13,
    X25C_ResetReqInd             = 0x1b,
    X25C_RestartConf             = 0xff,
    X25C_ClearConf               = 0x17,
    X25C_ResetConf               = 0x1f,
    X25C_RegistrationReq         = 0xf3, /* not supported */
    X25C_RegistrationConf        = 0xf7, /* not supported */
    X25C_Diagnostic              = 0xf1, /* not supported */
    X25C_Data                    = 0x00, /* Bit 1 only */
    X25C_Rr                      = 0x01,
    X25C_Rnr                     = 0x05,
    X25C_Rej                     = 0x09,
    X25C_Interrupt               = 0x23, /* not supported */
    X25C_InterruptConf           = 0x27, /* not supported */
    /* unused odd value to prevent collision with data-Pakets */
    X25C_Empty                   = 0x4f
} X25T_PaketTyp;
/*-------------------------------------------------------------------------*\
 * Facility Indicationbits. Zeigt an, welche Information empfangen wurde
 * bzw. gesendet wird.
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25B_FacilityNoIndication = 0x00,
    X25B_FacilityPaketSize    = 0x01,
    X25B_FacilityWindowSize   = 0x02
} X25T_FacilityIndication;
/*-------------------------------------------------------------------------*\
 * Facility-Informationen
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25C_TestWithCapiNcpi,
    X25C_TestWithMaxNcpi
} X25T_NcpiTestMode;
typedef struct
{
    /* Laenge des FacilityFeldes */
    USHORT                   Length;
    /* Zeigt an, um was es sich dabei handelt. */
    X25T_FacilityIndication  Indication;
    /* ws from DXE (incoming) */
    BYTE                     TxWindowSize;
    /* ws towards DXE (outgoing)  */
    BYTE                     RxWindowSize;
    /* ps from DXE (incoming) */
    USHORT                   TxPaketSize;
    /* ps towards DXE (outgoing)  */
    USHORT                   RxPaketSize;
} X25T_Facility;
#define X25V_FacIndication   X25_Facility->Indication
#define X25V_TxWinSize       X25_Facility->TxWindowSize
#define X25V_RxWinSize       X25_Facility->RxWindowSize
#define X25V_TxPaketSize     X25_Facility->TxPaketSize
#define X25V_RxPaketSize     X25_Facility->RxPaketSize
/*-------------------------------------------------------------------------*\
 * Facility Bitmasken
\*-------------------------------------------------------------------------*/
#define X25B_FacilityClassMask  0xc0
#define X25B_FacilityCodeMask   0x3f
/*-------------------------------------------------------------------------*\
 * Bitmasken fÅr die Facility-Informationen
\*-------------------------------------------------------------------------*/
#define X25B_FacilityCodePaketSize  0x42
#define X25B_FacilityCodeWindowSize 0x43
/*-------------------------------------------------------------------------*\
 * Selektion der Facilityklassen (wieviel Bytes gehîren zu einer Facility-
 * Information). Wichtig beim Åberlesen, nicht implementierter Facilitys.
\*-------------------------------------------------------------------------*/
        /* LÑnge der A-Klasse = 1 Byte */
#define X25B_FacilityClassA 0x00
        /* LÑnge der B-Klasse = 2 Byte */
#define X25B_FacilityClassB 0x40
        /* LÑnge der C-Klasse = 3 Byte */
#define X25B_FacilityClassC 0x80
        /* LÑnge der D-Klasse = steht im paket kodiert */
#define X25B_FacilityClassD 0xc0

#endif /* X25 */

#endif /* _X25_BASE_H */

