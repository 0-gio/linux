/*----------------------------------------------------------------------------*\
    $Id: bt_tcs.h 1.8 2004/02/13 15:36:04Z ugillieron Exp $

    $Log: bt_tcs.h $
    Revision 1.8  2004/02/13 15:36:04Z  ugillieron
    Time & Date fuer Bluetooth durchschleifen
    Revision 1.7  2003/11/05 09:42:01Z  strevisany
    Revision 1.6  2002/10/30 12:51:48Z  strevisany
    Revision 1.5  2002/10/29 11:45:51Z  strevisany
    Revision 1.4  2002/10/29 10:01:21Z  strevisany
    Revision 1.3  2002/10/25 08:06:45Z  strevisany
    Revision 1.2  2002/10/21 14:11:40Z  strevisany
    Revision 1.1  2002/10/17 08:07:32Z  strevisany
    Initial revision

\*----------------------------------------------------------------------------*/
#ifndef _BT_TCS_H_
#define _BT_TCS_H_
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Init(void);
char BT_Telefon_GetDTMF(char Slotindex); 
void BT_Telefon_Ring(char Slotindex, unsigned char Faktor, unsigned char *Number, unsigned char *TimeDate); 
void BT_Telefon_SetTimeSlot(char Slotindex, char RxSlot, char TxSlot);
void BT_Telefon_Connected(char Slotindex);
void BT_Telefon_Set_Tone(char Slotindex, unsigned int Tone);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#endif
