/*---------------------------------------------------------------------------*\

 * $Id: map.h 1.2 1996/07/09 18:09:12Z DFRIEDEL Rel $

 * $Log: map.h $
 * Revision 1.2  1996/07/09 18:09:12Z  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.1  1996/03/08 16:22:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _map_h_
#define _map_h_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#include "map_trns.h"

#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Map2SI (BYTE *BC, BYTE *LLC, BYTE *HLC, BYTE *Service, BYTE *ServiceAdd);
void MapSI2BC (BYTE Service, BYTE ServiceAdd, BYTE *BC, BYTE *LLC, BYTE *HLC);

/*----- void BuildCauseInfoInd (BYTE *DSS1Cause, BYTE *TR6Cause); -----*/
void BuildDateTimeInfoInd (BYTE *DSS1Date, BYTE *TR6Date);
void BuildDisplayInfoInd (BYTE *DSS1Display, BYTE *TR6Display);
int  BuildProgressInfoInd (USHORT *DSS1MessageType, USHORT TR6MessageType);
void BuildChargingUnitsInfoInd (USHORT *ChargingUnits, BYTE *CIF);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
