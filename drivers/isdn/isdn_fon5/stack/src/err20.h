/*---------------------------------------------------------------------------*\

 * $Id: err20.h 1.6 2002/09/06 11:47:08Z klinde Exp $

 * $Log: err20.h $
 * Revision 1.6  2002/09/06 11:47:08Z  klinde
 * - KL: TROJA incl. Overlap Sending & Call Forwarding
 * Revision 1.5  1998/02/13 10:29:05Z  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.4  1997/05/05 14:42:52  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.3  1997/03/14 14:48:41  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.2  1996/04/16 13:01:06  DFRIEDEL
 * Aufnahme Fehlerwert ERR_AnotherApplicationGotTheCall
 * Revision 1.1  1996/03/08 16:21:50  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef ERR20_H
#define ERR20_H


#ifdef __cplusplus
extern "C" {
#endif



#define     INF_NoError                     0x0000
#define     INF_NCPINotSupported		    0x0001
#define     INF_FlagsNotSupported		    0x0002
#define     INF_ALERTAlreadySent		    0x0003

#define     ERR_IllegalApplicationNumber	    0x1101
#define     ERR_IllegalCommandOrSubCommand	    0x1102
#define     ERR_QueueFull			    0x1103
#define     ERR_QueueIsEmpty			    0x1104
#define     ERR_QueueOverflow			    0x1105
#define     ERR_UnknownNotificationParameter	    0x1106
#define     ERR_InternalBusyCondition		    0x1107
#define     ERR_OSResource			    0x1108
#define     ERR_CAPIIsNotInstalled		    0x1109
#define     ERR_NoExternalEquipment		    0x110A
#define     ERR_OnlyExternalEquipment		    0x110B

#define     ERR_MessageNotSupportedInCurrentState   0x2001
#define     ERR_IllegalController		    0x2002
#define     ERR_IllegalPLCI			    0x2002
#define     ERR_IllegalNCCI			    0x2002
#define     ERR_OutOfPLCI			    0x2003
#define     ERR_OutOfNCCI			    0x2004
#define     ERR_OutOfLISTEN			    0x2005
#define     ERR_OutOfFaxResources		    0x2006
#define     ERR_IllegalMessageParameterCoding	    0x2007

#define     ERR_B1ProtocolNotSupported		    0x3001
#define     ERR_B2ProtocolNotSupported		    0x3002
#define     ERR_B3ProtocolNotSupported		    0x3003
#define     ERR_B1ProtocolParameterNotSupported     0x3004
#define     ERR_B2ProtocolParameterNotSupported     0x3005
#define     ERR_B3ProtocolParameterNotSupported     0x3006
#define     ERR_BProtocolCombinationNotSupported    0x3007
#define     ERR_NCPINotSupported		    0x3008
#define     ERR_CIPValueUnknown 		    0x3009
#define     ERR_FlagsNotSupported		    0x300A
#define     ERR_FacilitiesNotSupported		    0x300B
#define     ERR_DataLengthNotSupported		    0x300C
#define     ERR_ResetProcedureNotSupported	    0x300D
#define     ERR_SupplServicesNotSupported	    0x300E

#define     ERR_RequestNotAllowedInThisState	    0x3010

#define     ERR_AnotherApplicationGotCall           0x3304
#define     ERR_CallControlSupervision              0x3305

#ifdef __cplusplus
}
#endif

#endif
