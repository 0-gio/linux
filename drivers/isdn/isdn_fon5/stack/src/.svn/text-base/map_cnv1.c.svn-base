/*---------------------------------------------------------------------------*\

 * $Id: map_cnv1.c 1.11 2004/08/06 11:19:46Z MPlein Exp $

 * $Log: map_cnv1.c $
 * Revision 1.11  2004/08/06 11:19:46Z  MPlein
 * -MP: Wanring entfernt, Umstellung 64-Bit Plattform
 * Revision 1.10  2003/06/25 10:32:55Z  Mplein
 * -MP:Compilerwarnings B1
 * Revision 1.9  2000/07/10 14:22:51Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.8  2000/03/27 10:41:01Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (Slash)
 * Revision 1.7  1999/06/09 07:42:15Z  MPommerenke
 * - MaPom: korrektur wegen CAPI20_ONLY
 * Revision 1.6  1999/06/03 10:12:34  HJOrtmann
 * - HJO: CAPI_Index not used
 * Revision 1.5  1997/01/30 14:59:59  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.4  1996/09/09 15:09:28  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.3  1996/09/09 10:48:42  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.2  1996/07/23 10:09:34  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.1  1996/03/08 16:21:56  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

/*--- #include <memory.h> ---*/
#include "basetype.h"

#if defined (CAPI20_ONLY)
extern int Map_CnvNurFuerDenCompiler;
int Map_CnvNurFuerDenCompiler = 0;
#else

#include "utils/lower.h"

#include "mapper11/api-defs.h"
#include "mapper11/msg-nrs.h"
#include "mapper11/capitype.h"
#include "mapper11/constcia.h"
#include "map_libf.h"

#include "map_cnv1.h"
#include "map_adap.h"

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void ConvertRequest_m11_to_c11(BYTE __far *msg11, CAPI11data *c11) {

    assert (msg11 != NULL);
    assert (c11 != NULL);

    switch (c11->Command) {
    case CONNECT:
	c11->Controller 	= CONNECT_REQ_CONTROLLER(msg11);
	c11->BChannel		= CONNECT_REQ_B_CHANNEL(msg11);
	c11->InfoMask		= CONNECT_REQ_INFO_MASK(msg11);
	c11->OutgoingService	= CONNECT_REQ_OUTGOING_SERVICE(msg11);
	c11->OutgoingServiceAdd = CONNECT_REQ_OUTGOING_SERVICE_ADD(msg11);
	c11->SourceEAZ		= CONNECT_REQ_SOURCE_EAZ(msg11);
	c11->DestinationAddress = CONNECT_REQ_DESTINATION_ADDRESS(msg11);
	break;
    case CONNECT_INFO:
        c11->MAP_PLCI           = CONNECT_INFO_REQ_PLCI(msg11);
	c11->DestinationAddress = CONNECT_INFO_REQ_DESTINATION_ADDRESS(msg11);
	break;
    case DISCONNECT:
        c11->MAP_PLCI           = DISCONNECT_REQ_PLCI(msg11);
	break;
    case LISTEN:
	c11->Controller 	= LISTEN_REQ_CONTROLLER(msg11);
	c11->InfoMask		= LISTEN_REQ_INFO_MASK(msg11);
	c11->ServicedEAZMask	= LISTEN_REQ_SERVICED_EAZ_MASK(msg11);
	c11->ServicedSIMask	= LISTEN_REQ_SERVICED_SI_MASK(msg11);
	break;
    case GET_PARAMS:
        c11->MAP_PLCI           = GET_PARAMS_REQ_PLCI(msg11);
	break;
    case INFO:
        c11->MAP_PLCI           = INFO_REQ_PLCI(msg11);
	c11->InfoMask		= INFO_REQ_INFO_MASK(msg11);
	break;
    case DATA:
        c11->MAP_PLCI           = DATA_REQ_PLCI(msg11);
	c11->UserData		= DATA_REQ_USER_DATA(msg11);
	break;
    case SELECT_B2_PROTOCOL:
        c11->MAP_PLCI           = SELECT_B2_PROTOCOL_REQ_PLCI(msg11);
        c11->B2protocol         = SELECT_B2_PROTOCOL_REQ_B2_PROTO(msg11);
	c11->DLPD		= SELECT_B2_PROTOCOL_REQ_DLPD(msg11);
	break;
    case SELECT_B3_PROTOCOL:
        c11->MAP_PLCI           = SELECT_B3_PROTOCOL_REQ_PLCI(msg11);
        c11->B3protocol         = SELECT_B3_PROTOCOL_REQ_B3_PROTO(msg11);
	c11->NCPD		= SELECT_B3_PROTOCOL_REQ_NCPD(msg11);
	break;
    case LISTEN_B3:
        c11->MAP_PLCI           = LISTEN_B3_REQ_PLCI(msg11);
	break;
    case CONNECT_B3:
        c11->MAP_PLCI           = CONNECT_B3_REQ_PLCI(msg11);
	c11->NCPI		= CONNECT_B3_REQ_NCPI(msg11);
	break;
    case DISCONNECT_B3:
        c11->MAP_NCCI           = DISCONNECT_B3_REQ_NCCI(msg11);
	c11->NCPI		= DISCONNECT_B3_REQ_NCPI(msg11);
	break;
    case GET_B3_PARAMS:
        c11->MAP_NCCI           = GET_B3_PARAMS_REQ_NCCI(msg11);
	break;
    case DATA_B3:
        c11->MAP_NCCI           = DATA_B3_REQ_NCCI(msg11);
	c11->DataLength 	= DATA_B3_REQ_DATA_LENGTH(msg11);
	c11->Data		= (void *) DATA_B3_REQ_DATA(msg11);
	c11->Number		= DATA_B3_REQ_NUMBER(msg11);
	c11->Flags		= DATA_B3_REQ_FLAGS(msg11);
	break;
    case RESET_B3:
        c11->MAP_NCCI           = RESET_B3_REQ_NCCI(msg11);
	break;
    case MANUFACTURER:
	if (MANUFACTURER_REQ_IDENT(msg11) != 0x4142) {
	    /*----- old style ?! -----*/
	    msg11--;
	    c11->Controller	= (unsigned char) -1;
	} else {
	    c11->Controller	= MANUFACTURER_REQ_CONTROLLER(msg11);
	}
	c11->Ident		= MANUFACTURER_REQ_IDENT(msg11);
	c11->ManuCommand	= MANUFACTURER_REQ_COMMAND(msg11);
	c11->Params		= MANUFACTURER_REQ_PARAMS(msg11);
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void ConvertResponse_m11_to_c11(BYTE __far *msg11, CAPI11data *c11) {

    assert (msg11 != NULL);
    assert (c11 != NULL);

    switch (c11->Command) {
    case CONNECT:
        c11->MAP_PLCI           = CONNECT_RESP_PLCI(msg11);
	c11->Reject		= CONNECT_RESP_REJECT(msg11);
	break;
    case CONNECT_ACTIVE:
        c11->MAP_PLCI           = CONNECT_ACTIVE_RESP_PLCI(msg11);
	break;
    case DISCONNECT:
        c11->MAP_PLCI           = DISCONNECT_RESP_PLCI(msg11);
	break;
    case INFO:
        c11->MAP_PLCI           = INFO_RESP_PLCI(msg11);
	break;
    case DATA:
        c11->MAP_PLCI           = DATA_RESP_PLCI(msg11);
	break;
    case CONNECT_B3:
        c11->MAP_NCCI           = CONNECT_B3_RESP_NCCI(msg11);
	c11->Reject		= CONNECT_B3_RESP_REJECT(msg11);
	c11->NCPI		= CONNECT_B3_RESP_NCPI(msg11);
	break;
    case CONNECT_B3_ACTIVE:
        c11->MAP_NCCI           = CONNECT_B3_ACTIVE_RESP_NCCI(msg11);
	break;
    case DISCONNECT_B3:
        c11->MAP_NCCI           = DISCONNECT_B3_RESP_NCCI(msg11);
	break;
    case DATA_B3:
        c11->MAP_NCCI           = DATA_B3_RESP_NCCI(msg11);
	c11->Number		= DATA_B3_RESP_NUMBER(msg11);
	break;
    case RESET_B3:
        c11->MAP_NCCI           = RESET_B3_RESP_NCCI(msg11);
	break;
    case HANDSET:
        c11->MAP_PLCI           = HANDSET_RESP_PLCI(msg11);
	break;
    case MANUFACTURER:
	if (MANUFACTURER_RESP_IDENT(msg11) != 0x4142) {
	    /*----- old style ?! -----*/
	    msg11--;
	    c11->Controller	= (unsigned char) -1;
	} else {
	    c11->Controller	= MANUFACTURER_RESP_CONTROLLER(msg11);
	}
	c11->Ident		= MANUFACTURER_RESP_IDENT(msg11);
	c11->ManuCommand	= MANUFACTURER_RESP_COMMAND(msg11);
	c11->Params		= MANUFACTURER_RESP_PARAMS(msg11);
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_Convert_m11_to_c11(BYTE __far *msg11, CAPI11data *c11) {

    assert (msg11 != NULL);
    assert (c11 != NULL);

    c11->ApplID        = CIA_APPL_ID(msg11);
    c11->Command       = CIA_COMMAND(msg11);
    c11->Subcommand    = CIA_SUBCOMMAND(msg11);
    c11->Messagenumber = CIA_MESSAGE_NR(msg11);
    switch (c11->Subcommand) {
    case CIA_REQUEST:
	ConvertRequest_m11_to_c11(msg11, c11);
	break;
    case CIA_RESPONSE:
	ConvertResponse_m11_to_c11(msg11, c11);
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void ConvertConfirmation_c11_to_m11(CAPI11data *c11, BYTE __far *msg11) {

    assert (c11 != NULL);
    assert (msg11 != NULL);

    CA_MAP_SetNextMessageNumber(c11->Messagenumber);
    switch (c11->Command) {
    case CONNECT:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case CONNECT_INFO:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT_INFO,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case DISCONNECT:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DISCONNECT,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case LISTEN:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     LISTEN,
		     CIA_CONFIRMATION,
		     "bw",
		     c11->Controller,
		     c11->Info);
	break;
    case GET_PARAMS:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     GET_PARAMS,
		     CIA_CONFIRMATION,
		     "wbbwbbbbs",
                     c11->MAP_PLCI,
		     c11->Controller,
		     c11->BChannel,
		     c11->Info,
		     c11->B3LinkCount,
		     c11->Service,
		     c11->ServiceAdd,
		     c11->ServicedEAZ,
		     (void __far *)c11->ConnectedAddressNear);
	break;
    case INFO:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     INFO,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case DATA:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DATA,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case SELECT_B2_PROTOCOL:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     SELECT_B2_PROTOCOL,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case SELECT_B3_PROTOCOL:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     SELECT_B3_PROTOCOL,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case LISTEN_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     LISTEN_B3,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case CONNECT_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT_B3,
		     CIA_CONFIRMATION,
		     "www",
                     c11->MAP_PLCI,
                     c11->MAP_NCCI,
		     c11->Info);
	break;
    case DISCONNECT_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DISCONNECT_B3,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_NCCI,
		     c11->Info);
	break;
    case GET_B3_PARAMS:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     GET_B3_PARAMS,
		     CIA_CONFIRMATION,
		     "www",
                     c11->MAP_NCCI,
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case DATA_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DATA_B3,
		     CIA_CONFIRMATION,
		     "wbw",
                     c11->MAP_NCCI,
		     c11->Number,
		     c11->Info);
	break;
    case RESET_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     RESET_B3,
		     CIA_CONFIRMATION,
		     "ww",
                     c11->MAP_NCCI,
		     c11->Info);
	break;
    case MANUFACTURER:
	if (c11->Controller != -1) {
	    CA_MAP_API_LIB_FUNC(msg11,
			 c11->ApplID,
			 MANUFACTURER,
			 CIA_CONFIRMATION,
			 "bwwws",
			 c11->Controller,
			 c11->Ident,
			 c11->ManuCommand,
			 c11->Info,
			 c11->Params);
	}
	else {
	    /*----- old style -----*/
	    CA_MAP_API_LIB_FUNC(msg11,
			 c11->ApplID,
			 MANUFACTURER,
			 CIA_CONFIRMATION,
			 "wwws",
			 c11->Ident,
			 c11->ManuCommand,
			 c11->Info,
			 c11->Params);
	}
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void ConvertIndication_c11_to_m11(CAPI11data *c11, BYTE __far *msg11) {

    assert (c11 != NULL);
    assert (msg11 != NULL);

    switch (c11->Command) {
    case CONNECT:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT,
		     CIA_INDICATION,
		     "wbbbbs",
                     c11->MAP_PLCI,
		     c11->Controller,
		     c11->RequestedService,
		     c11->RequestedServiceAdd,
		     c11->RequestedEAZ,
		     c11->CallerAddress);
	break;
    case CONNECT_ACTIVE:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT_ACTIVE,
		     CIA_INDICATION,
		     "ws",
                     c11->MAP_PLCI,
		     (void __far *)c11->ConnectedAddressNear);
	break;
    case DISCONNECT:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DISCONNECT,
		     CIA_INDICATION,
		     "ww",
                     c11->MAP_PLCI,
		     c11->Info);
	break;
    case INFO:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     INFO,
		     CIA_INDICATION,
		     "wws",
                     c11->MAP_PLCI,
		     c11->InfoNumber,
		     c11->InfoElement);
	break;
    case DATA:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DATA,
		     CIA_INDICATION,
		     "ws",
                     c11->MAP_PLCI,
		     c11->UserData);
	break;
    case CONNECT_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT_B3,
		     CIA_INDICATION,
		     "wws",
                     c11->MAP_NCCI,
                     c11->MAP_PLCI,
		     c11->NCPI);
	break;
    case CONNECT_B3_ACTIVE:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     CONNECT_B3_ACTIVE,
		     CIA_INDICATION,
		     "ws",
                     c11->MAP_NCCI,
		     c11->NCPI);
	break;
    case DISCONNECT_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DISCONNECT_B3,
		     CIA_INDICATION,
		     "wws",
                     c11->MAP_NCCI,
		     c11->Info,
		     c11->NCPI);
	break;
    case DATA_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     DATA_B3,
		     CIA_INDICATION,
		     "wwdbw",
                     c11->MAP_NCCI,
		     c11->DataLength,
		     c11->Data,
		     c11->Number,
		     c11->Flags);
	break;
    case RESET_B3:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     RESET_B3,
		     CIA_INDICATION,
		     "w",
                     c11->MAP_NCCI);
	break;
    case HANDSET:
        CA_MAP_API_LIB_FUNC(msg11,
		     c11->ApplID,
		     HANDSET,
		     CIA_INDICATION,
		     "wbb",
                     c11->MAP_PLCI,
		     c11->Controller,
		     c11->Status);
	break;
    case MANUFACTURER:
	if (c11->Controller != -1) {
	    CA_MAP_API_LIB_FUNC(msg11,
			 c11->ApplID,
			 MANUFACTURER,
			 CIA_INDICATION,
			 "bwwws",
			 c11->Controller,
			 c11->Ident,
			 c11->Command,
			 c11->Info,
			 c11->Params);
	} else {
	    /*----- old styled -----*/
	    CA_MAP_API_LIB_FUNC(msg11,
			 c11->ApplID,
			 MANUFACTURER,
			 CIA_INDICATION,
			 "wwws",
			 c11->Ident,
			 c11->Command,
			 c11->Info,
			 c11->Params);
	}
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
    in msg11 wird ein Zeiger auf einen genÅgend gro·en Speicherbereich
    Åbergeben
\*--------------------------------------------------------------------------*/
void CA_MAP_Convert_c11_to_m11(CAPI11data *c11, BYTE __far *msg11) {

    assert (c11 != NULL);
    assert (msg11 != NULL);

    switch (c11->Subcommand) {
    case CIA_CONFIRMATION:
	ConvertConfirmation_c11_to_m11(c11, msg11);
	break;
    case CIA_INDICATION:
	ConvertIndication_c11_to_m11(c11, msg11);
	break;
    default:
	assert (1 == 0);
    }
}

#endif /* defined (CAPI20_ONLY) */


#ifdef __cplusplus
}
#endif
