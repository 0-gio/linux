/*---------------------------------------------------------------------------*\

 * $Id: b3_queue.c 1.9 2004/06/02 07:57:30Z MPlein Exp $

 * $Log: b3_queue.c $
 * Revision 1.9  2004/06/02 07:57:30Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.8  2001/08/30 16:17:13Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.7  1998/11/11 16:14:06Z  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.6  1998/01/16 15:25:15  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/04/09 13:39:25  JSchieberlein.sw.avm
 * - JOSH: T1 Spezialfall fÅr B3_IND und B3_CONF hinzugefÅgt
 * Revision 1.4  1996/10/29 18:11:04  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.3  1996/09/27 10:44:21  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:21:34  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "queues.h"
#include "b3_queue.h"
#include "b3_data.h"
#if defined (T1_B)
#include "bdata.h"
#include "rpc_tb.h"
#endif
#include "debug.h"
#include "mdebug.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B3Qu_ToCapi
         ( USHORT            Message,
           int32             Param1,
           int32             Param2
         )
{
#   if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi
    MMd_B3NoX25QueueToCapi();
#   endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi */
#   if defined(T1_B)
    switch (Message)
    {
        case NL_DATA_IND:
            {
            PBYTE  pData;
            USHORT pDataLength;
            USHORT pDataHandle;
            USHORT pFlags;
            BDATA_GetDataB3IndParams(Param1, Param2, &pData, &pDataLength, &pDataHandle, &pFlags);
            CAPI_BEnqueue32Ind (Message, Param1, Param2, B3_BChan, pDataLength, pDataHandle, pFlags, pData);
            }
            break;
        case NL_INVAL_DATA_CONF:
        case NL_DATA_CONF:
            {
            PBYTE  Data;
            USHORT Messagenumber;
            USHORT DataHandle;
            BDATA_GetDataB3ConfParams(Param1, &Data, &Messagenumber, &DataHandle);
            CAPI_BEnqueue32Conf (Message, Param1, 0, B3_BChan, Messagenumber, DataHandle, Data);
            }
            break;
        default:
            CAPI_BEnqueue32(Message, Param1, Param2, B3_BChan);
            break;
        }
#   else /* defined(T1_B) */
    CAPI_BEnqueue32(Message, Param1, Param2, B3_BChan);
#   endif /* defined(T1_B) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B3Qu_ToLayerB2
         ( USHORT            Message,
           int32             Param1,
           int32             Param2
         )
{
#   if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2
    MMd_B3NoX25QueueToB2();
#   endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2 */
    B2_Enqueue32(Message, Param1, Param2, B3_BChan);
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

