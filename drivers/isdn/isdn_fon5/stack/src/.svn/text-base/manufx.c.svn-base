/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manufx.c 1.37 2006/07/18 10:38:04Z strevisany Exp $

    $Id: manufx.c 1.37 2006/07/18 10:38:04Z strevisany Exp $

    $Log: manufx.c $
    Revision 1.37  2006/07/18 10:38:04Z  strevisany
    - CalledPartyNumber national/international bei VOIP/POTS richtig auswerten
    Revision 1.36  2006/04/19 06:33:23Z  strevisany
    Revision 1.35  2006/02/16 18:00:28Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.34  2005/08/23 15:26:18Z  strevisany
    Revision 1.33  2005/08/22 10:15:34Z  strevisany
    Revision 1.32  2005/08/17 09:11:52Z  strevisany
    Revision 1.31  2005/07/11 12:01:01Z  strevisany
    Revision 1.30  2005/06/13 14:45:35Z  strevisany
    Revision 1.29  2005/05/18 13:31:24Z  strevisany
    Revision 1.28  2005/03/17 13:38:41Z  strevisany
    Revision 1.27  2005/03/17 13:00:06Z  strevisany
    Revision 1.26  2005/03/16 15:26:05Z  strevisany
    Revision 1.25  2005/03/12 20:53:09Z  strevisany
    Revision 1.24  2005/03/12 19:37:09Z  strevisany
    Revision 1.23  2005/03/10 17:13:04Z  strevisany
    Revision 1.22  2005/03/03 07:30:58Z  strevisany
    Revision 1.21  2005/02/28 09:33:28Z  strevisany
    Revision 1.20  2005/02/25 07:27:49Z  strevisany
    Revision 1.19  2005/02/24 19:10:07Z  strevisany
    - Analog_ab_Ind _Handler verschoben
    Revision 1.18  2005/02/24 15:48:28Z  strevisany
    Revision 1.17  2005/02/24 13:53:00Z  strevisany
    Revision 1.16  2005/02/24 13:50:25Z  strevisany
    - neue Codec-Schnittstelle für POTS und Ubik2
    Revision 1.15  2005/02/23 07:20:39Z  strevisany
    Revision 1.14  2004/12/09 07:01:25Z  strevisany
    Revision 1.13  2004/07/14 15:53:50Z  strevisany
    Revision 1.12  2004/06/17 07:06:35Z  strevisany
    Revision 1.10  2004/03/16 14:24:08Z  strevisany
    Revision 1.9  2004/03/11 10:47:30Z  strevisany
    Revision 1.8  2004/03/02 10:10:29Z  strevisany
    Revision 1.7  2004/03/02 09:44:43Z  strevisany
    Revision 1.6  2004/01/20 11:00:56Z  strevisany
    - ST: MANU_ID bei Analog_ab Indication's
    Revision 1.5  2003/06/11 11:10:32Z  strevisany
    - CLIP Offhook dazu
    Revision 1.4  2003/03/24 13:02:02Z  strevisany
    Revision 1.3  2003/02/28 14:58:18Z  mpommerenke
    Revision 1.2  2003/02/14 15:52:14Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:02Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUFX_C
#define MANUFX_C

#include "manuint.h"

#if defined(FRITZX)
#include "manufxi.h"

#if defined(__linux__)
#include "blk.h"
#endif

#include "manufx.h"
#if defined(TROJA) || defined(SIP)
unsigned char Troja_Country = _COUNTRY_DEFAULT_; 
#endif /*--- #if defined(TROJA) || defined(SIP) ---*/

#if (CONFIG_FBOX_UBIK2 == 1) 
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int InitAnalog(void) {
	return 0;
}

void ExitAnalog(void) {
	if (AnalogApplID != 0xffff)
        BLK_SendAnalogAB(AnalogReset, NULL, 0);
}

void Set_POTS_OHState(int Slot, int Offhook) {
	unsigned char Data[3];
	Data[0] = 2;
	Data[1] = (unsigned char)Slot;
	Data[2] = (unsigned char)Offhook;
	BLK_SendAnalogAB((unsigned short)POTSSet_OHState, (unsigned char*)Data, (unsigned int)sizeof(Data));
}

void Set_POTS_Timeslot(int Slot, char R_Timeslot, char X_Timeslot) {
	unsigned char Data[4];
	Data[0] = 3;
	Data[1] = (unsigned char)Slot;
	Data[2] = (unsigned char)R_Timeslot;
	Data[3] = (unsigned char)X_Timeslot;
	BLK_SendAnalogAB((unsigned short)POTSSet_Timeslot, (unsigned char*)Data, (unsigned int)sizeof(Data));
}

void Dial_POTS(int Slot, char *number, int len) {
	unsigned char Data[3+32];
	if ((unsigned int)len > 32) len = 32;
	Data[0] = len + 2;
	Data[1] = (unsigned char)Slot;
	Data[2] = (unsigned char)len;
	if (len) memcpy(&(Data[3]), number, len);
	BLK_SendAnalogAB((unsigned short)POTSDial, (unsigned char*)Data, (unsigned int)(len+3));
}
#endif /* CONFIG_FBOX_UBIK2 */

#if (CONFIG_FBOX_UBIK2 == 1) || (CONFIG_FBOX_UBIK2 == 2) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5)
void Set_NTTone(int Chan, enum NTTones Tone) {
	unsigned char  Data[2];
    unsigned short Function;

    Function = (Tone == NTTone_Dial) ? NT_TONE_DIAL : 
               (Tone == NTTone_Alert) ? NT_TONE_ALERT : 
               (Tone == NTTone_Busy) ? NT_TONE_BUSY : NT_TONE_OFF;

	Data[0] = 1;
	Data[1] = (unsigned char)Chan;

#if (CONFIG_FBOX_UBIK2 == 1) 
	BLK_SendAnalogAB(Function, (unsigned char*)Data, (unsigned int)sizeof(Data));
#else
	{
		unsigned char *pData = Data;
		AnalogCodecReq(Function, (unsigned char __far **)&(pData));
	}
#endif
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int ManuREQHandler_FRITZX(_cmsg *cmsg)
{
    _cstruct Data;
	unsigned int Function = (unsigned int)MANUFACTURER_REQ_FUNCTION(cmsg);
    Data = MANUFACTURER_REQ_MANUDATA(cmsg);
    if ((AnalogApplID == cmsg->ApplId) || (Function == AnalogInit) )
    {
        switch (Function)
        {
          case (AnalogInit):
            if (AnalogApplID == 0xffff)
            {
#if defined(TROJA) || defined(SIP)
            	if ((Data == NULL) || (*Data == 0x00)) {
					Troja_Country = _COUNTRY_DEFAULT_; 
            	} else {
                	Troja_Country = (unsigned char)Data[1];
				}
#endif /*--- #if defined(TROJA) || defined(SIP) ---*/
                AnalogController = MANUFACTURER_REQ_CONTROLLER(cmsg);
                AnalogApplID = cmsg->ApplId;
            } else {
				return 0; /* conf in manumain senden */
            }
            break;
          case (AnalogReset):
            AnalogApplID = 0xffff;
            MANUFACTURER_REQ_CLASS(cmsg) = 0;
            break;
#if       defined(__linux__)
          case (AnalogSetMOH):
            if (Data[0] >= 2) {
            	unsigned int offset;
            	offset = EXTRACT_WORD(Data+1);
            	if (offset < MOH_BUFFER_SIZE) {
    				int i;
            		i = (unsigned int)Data[0];
            		if ((offset + i) >= MOH_BUFFER_SIZE) {
            			i = MOH_BUFFER_SIZE - offset;
            		}
					memcpy(&(MOH_BUFFER[offset]), &Data[3], i);
				}
	            MANUFACTURER_REQ_CLASS(cmsg) = 0;
				Data[0] = 2;
			}
			return 0; /* conf in manumain senden */
#         endif
          default:
			break;
        }
#if CONFIG_FBOX_UBIK2 == 1
		{
        	unsigned int Length = 0;
        	if (Data != NULL)
        	{
        	    Length = (((unsigned int)Data[0]) + 1);
        	}
        	BLK_SendAnalogAB((unsigned short)Function, (unsigned char*)Data, Length);
			if (MANUFACTURER_REQ_CLASS(cmsg) == CLASSab) return 1; /* conf kommt spaeter */
		}
#else /* CONFIG_FBOX_UBIK2 */
		MANUFACTURER_REQ_CLASS(cmsg) = (_cdword)AnalogCodecReq(Function, (unsigned char __far **)&(MANUFACTURER_REQ_MANUDATA(cmsg)));
		if (Function == AnalogInit) {
			if (MANUFACTURER_REQ_CLASS(cmsg) != 0) {
				/*--- Da ging was nicht ---*/
				AnalogApplID = 0xffff;
#if defined (NT_D_CHANNEL)
#if CONFIG_FBOX_UBIK2 != 5 /* nicht bei Profivoip */
			} else {
				extern void D2L_NT_TEI_Remove( unsigned int DChan );
				int i;
				for (i = NT_D_CHANNEL; i<=NT_D_CHANNEL_MAX; i++) { 
					D2L_NT_TEI_Remove(ChM_CreateChanId(ChC_DChanId, i));
				}
#endif /*--- #if CONFIG_FBOX_UBIK2 != 5 ---*/ /* nicht bei Profivoip */
#endif /* #if defined (NT_D_CHANNEL) */
			}
		}
#endif /* CONFIG_FBOX_UBIK2 */
    }
	return 0; /* conf in manumain senden */
}

/*-------------------------------------------------------------------------------------*\
 * Indication Handler füer Anlogfunktionen der Fritz!X                                 *
\*-------------------------------------------------------------------------------------*/
#if CONFIG_FBOX_UBIK2 == 1
void ManuINDHandlerUBIK2(unsigned char* Data)
{
    _cmsg cmsg[1];

    if (AnalogApplID != 0xffff)
    {
        unsigned int Function = (unsigned int)((unsigned int)Data[0] + (((unsigned int)Data[1]) << 8));
		switch (Function & 0xFF00) {
		case FunctionAB: /* Conf */
			/* 3. Byte Returnwert, ab 4. Byte evt. Daten als cstruct */
			MANUFACTURER_CONF_HEADER(cmsg, AnalogApplID, 0, AnalogController);
			MANUFACTURER_CONF_MANUID(cmsg) = AVM_ID;
			MANUFACTURER_CONF_CLASS(cmsg) = (_cdword)(Data[2]);
			MANUFACTURER_CONF_FUNCTION(cmsg) = (_cdword)Function;
			MANUFACTURER_CONF_MANUDATA(cmsg) = (_cstruct)&(Data[3]);
			if ((Function == AnalogInit) && (MANUFACTURER_CONF_CLASS(cmsg) != 0)) {
                /*--- Da ging was nicht ---*/
            	AnalogApplID = 0xffff;
			}
			break;
		case INDAB: /* IND */
			/* ab 3. Byte evt. Daten als cstruct */
			MANUFACTURER_IND_HEADER(cmsg, AnalogApplID, 0, AnalogController);
			MANUFACTURER_IND_MANUID(cmsg) = AVM_ID;
			MANUFACTURER_IND_CLASS(cmsg) = CLASSab;
			MANUFACTURER_IND_FUNCTION(cmsg) = Function;
			MANUFACTURER_IND_MANUDATA(cmsg) = (_cstruct)&(Data[2]);
			break;
#if defined(POTS_D_CHANNEL)
		case INDPOTS:
			switch (Function ) {
			case POTSEstablishConf:
				if (Data[2] >= 3) {
					/* 1. Byte Slot wird ignoriert */
        			unsigned Cause = (unsigned)(Data[4] + (((unsigned)Data[5]) << 8));
					POTS_EstablishConf(Cause);
				}
				return;
			case POTSIncomingInd:
				if (Data[2] >= 2) {
					/* 1. Byte Slot wird ignoriert */
					POTS_IncomingInd((char *)(&Data[4]));
				}
				return;
			case POTSIncomingCLID:
				if (Data[2] >= 2) {
					POTS_IncomingCLID((int)Data[3], (char *)(&Data[4]));
				}
				return;
			}
		case FunctionPOTS: /* interessiert uns nicht */
		        return;
#endif
		default:
			return;
		}
        CAPI_PUT_CMSG(cmsg);
    }
}
#else /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/
static void ManuINDCodec(unsigned int Function, unsigned char* Data)
{
    _cmsg cmsg[1];
    /*--- switch (Function & 0xFF00) { ---*/
    /*--- case INDAB: ---*/ /* IND */
		MANUFACTURER_IND_HEADER(cmsg, AnalogApplID, 0, AnalogController);
		MANUFACTURER_IND_MANUID(cmsg) = AVM_ID;
		MANUFACTURER_IND_CLASS(cmsg) = CLASSab;
		MANUFACTURER_IND_FUNCTION(cmsg) = Function;
		MANUFACTURER_IND_MANUDATA(cmsg) = (_cstruct)Data;
        /*--- break; ---*/
    /*--- case FunctionAB: ---*/ /* Conf */
    /*--- case FunctionPOTS: ---*/
    /*--- case INDPOTS: ---*/
    /*--- default: ---*/
        /*--- return; ---*/ /* gibts bei dem Concept nicht */
    /*--- } ---*/
	CAPI_PUT_CMSG(cmsg);
}
#endif /* CONFIG_FBOX_UBIK2 */

void ManuINDHandler(void)
{
#if (CONFIG_FBOX_UBIK2 == 1)
#else /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/
    if (AnalogApplID != 0xffff) {
		AnalogCodecInd(ManuINDCodec);
	}
#endif /* CONFIG_FBOX_UBIK2 */
}
#endif /*--- #if defined(FRITZX) ---*/
#endif /*--- #ifndef MANUFX_C ---*/

