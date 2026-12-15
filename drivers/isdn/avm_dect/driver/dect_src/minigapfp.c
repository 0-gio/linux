


#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

#include "driver/os_src/portdef.h"

// Kernel
#include "driver/os_src/kernel.h"
#include "driver/os_src/eeprom.h"
#include <linux_avm_dect_api.h>
#ifdef USE_DECT_MONITOR
#include <dect_monitor.h>
#endif
#include <apiintf.h>

// MiniGap interface
#include "driver/dect_src/iinfoele.h"
#include "driver/dect_src/iminigap.h"
#include "driver/dect_src/prot_int_fp.h"
#include "driver/dect_src/infoseek.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"

#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"

#include <linux/string.h>


#ifdef MINIGAPFP_TEST

// Protocol interface functions
void FpMnccSetupInd(uint8 *MailPtr, minigap_CallClassType *CallClass, uint8 *bIwuLength, uint8 **bIwuPtr)
{
   uint8 *InfoPtr;

   InfoPtr = infoseek_GetInfoElement(IE_BASIC_SER, ((FpMnccGeneralDataType*) MailPtr)->bData, (uint16) (((FpMnccGeneralDataType*)MailPtr)->bPacketLength));

   if(InfoPtr == NULL)
   {
       DEB_ERR("No InfoElement found\n");
       return;
   }

   if(*(InfoPtr+1) == 0x80)
   {
      *CallClass = CALLCLASS__EXT;
   }
   else if(*(InfoPtr+1) == 0x90)
   {
      *CallClass = CALLCLASS__INT;
   }
   else if(*(InfoPtr+1) == 0xB0)
   {
      *CallClass = CALLCLASS_SERVICE;
   }
   #ifdef MINIGAP_DATA
   else if(*(InfoPtr+1) == 0xBF)
   {
      *CallClass = CALLCLASS_EXT_DATA;
   }
   #endif
   #ifdef PROTOCOL_MULTI_BEARER
   else
   {
      *CallClass = *(InfoPtr+1);
   }
   #endif


   // Iwu to iwu
   InfoPtr = infoseek_GetInfoElement(IE_IWU_TO_IWU, ((FpMnccGeneralDataType*) MailPtr)->bData, (uint16) (((FpMnccGeneralDataType*)MailPtr)->bPacketLength));
   if(InfoPtr == NULL)
   {
      *bIwuLength = 0;
      *bIwuPtr = NULL;
   }
   else
   {
      *bIwuLength = *(InfoPtr+1);
      *bIwuPtr = (InfoPtr+2);
   }
}

void FpSendMnccSetupReq(uint8 bPpNr, minigap_CallClassType Type, uint8 bCallingPartyNumberLength, uint8 *bCallingPartyNumber, uint8 bIwuLength, uint8 *bIwuPtr)
{
   FpMnccGeneralDataType *NewMailPtr;
   uint8 bInfoLength;
   uint8 *DataPtr;

   bInfoLength = sizeof(IePortableIdentityIpuiType) + sizeof(IeFixedIdentityType) + sizeof(IeBasicSerType) + sizeof(IeSignalType);
   if(bIwuLength)
      bInfoLength += (uint8) (2 + bIwuLength);

   if(bCallingPartyNumberLength)
      bInfoLength += (uint8) (sizeof(IeCallingPartyNo2Type) - 1 + bCallingPartyNumberLength);

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, (uint16) (sizeof(FpMnccGeneralDataType) - 1 + bInfoLength));

   NewMailPtr->PrimitiveIdentifier = FP_MNCC_SETUP_REQ;
   NewMailPtr->bLocalNo = bPpNr;
   NewMailPtr->bPacketLength = bInfoLength;
//   ((uint8*) NewMailPtr) += sizeof(FpMnccGeneralDataType) - 1;
   DataPtr = NewMailPtr->bData;

   // Portable identity
   ((IePortableIdentityIpuiType*) DataPtr)->bMessageType = IE_PORT_ID;
   ((IePortableIdentityIpuiType*) DataPtr)->bInfoLength = sizeof(IePortableIdentityIpuiType) - 2;
   ((IePortableIdentityIpuiType*) DataPtr)->bType = 0x80 | 0x00;  // IPUI
   ((IePortableIdentityIpuiType*) DataPtr)->bLength = 0x80 | 40;
   EepromRead((uint16) (EEPROM_IPUI_1 + 5*(bPpNr-1)), 5, ((IePortableIdentityIpuiType*) DataPtr)->bIpui);
   //((uint8*) DataPtr) += sizeof(IePortableIdentityIpuiType);
   // Changed because of stupid IAR compiler
   DataPtr = ((uint8*) DataPtr) + sizeof(IePortableIdentityIpuiType);


   // Fixed Identity
   ((IeFixedIdentityType*) DataPtr)->bMessageType = IE_FIXED_ID;
   ((IeFixedIdentityType*) DataPtr)->bInfoLength = sizeof(IeFixedIdentityType) - 2;
	((IeFixedIdentityType*) DataPtr)->bType = 0x80 | 0x20;
   ((IeFixedIdentityType*) DataPtr)->bLength = 0x80 | (36 + 1);
   EepromRead(EEPROM_RFPI, 5, ((IeFixedIdentityType*) DataPtr)->bPark);
   //((uint8*) DataPtr) += sizeof(IeFixedIdentityType);
   // Changed because of stupid IAR compiler
   DataPtr = ((uint8*) DataPtr) + sizeof(IeFixedIdentityType);
   // Basic service.
   ((IeBasicSerType*) DataPtr)->bMessageType = IE_BASIC_SER;
   switch(Type)
   {
      case CALLCLASS__EXT:
        ((IeBasicSerType*) DataPtr)->bCallClassBasicServ = 0x80;
        break;
      case CALLCLASS__INT:
        ((IeBasicSerType*) DataPtr)->bCallClassBasicServ = 0x90;
        break;
      case CALLCLASS_EXT_DATA:
         #ifdef MINIGAP_DATA
         ((IeBasicSerType*) DataPtr)->bCallClassBasicServ = 0xBF;
         break;
         #endif
      case CALLCLASS_SERVICE:
      case CALLCLASS_EMERGENCY:
      case CALLCLASS_EXTHANDOVER:
      case CALLCLASS_INT_DATA:
        ((IeBasicSerType*) DataPtr)->bCallClassBasicServ = 0;
         break;
   }
   //((uint8*) DataPtr) += sizeof(IeBasicSerType);
   // Changed because of stupid IAR compiler
   DataPtr = ((uint8*) DataPtr) + sizeof(IeBasicSerType);

   ((IeSignalType*) DataPtr)->bMessageType = IE_SIGNAL;
   ((IeSignalType*) DataPtr)->bSignalValue = ALERTING_ON_PATTERN0;
   //((uint8*) DataPtr) += sizeof(IeSignalType);
   // Changed because of stupid IAR compiler
   DataPtr = ((uint8*) DataPtr) + sizeof(IeSignalType);

   // Calling party number.
   if(bCallingPartyNumberLength)
   {
      ((IeCallingPartyNo2Type*) DataPtr)->bMessageType = IE_CALLING_PAR_NO;
      ((IeCallingPartyNo2Type*) DataPtr)->bInfoLength = (uint8) (sizeof(IeCallingPartyNo2Type) - 3 + bCallingPartyNumberLength);
      ((IeCallingPartyNo2Type*) DataPtr)->bNumberType = 0x49;
      ((IeCallingPartyNo2Type*) DataPtr)->bPresentScreeningType = 0x80;
      memcpy(((IeCallingPartyNo2Type*) DataPtr)->bCallingPartyAddr, bCallingPartyNumber, bCallingPartyNumberLength);
      //((uint8*) DataPtr) += (sizeof(IeCallingPartyNo2Type) - 1 + bCallingPartyNumberLength);
      // Changed because of stupid IAR compiler
      DataPtr = ((uint8*) DataPtr) + (sizeof(IeCallingPartyNo2Type) - 1 + bCallingPartyNumberLength);
   }

   // Iwu to Iwu
   if(bIwuLength)
   {
      ((IeIwuToIwuType*) DataPtr)->bMessageType = IE_IWU_TO_IWU;
      ((IeIwuToIwuType*) DataPtr)->bInfoLength = bIwuLength;
      memcpy(&((IeIwuToIwuType*) DataPtr)->bIeProtDisc, bIwuPtr, bIwuLength);
   }
   DeliverMail((uint8*) NewMailPtr);
}

#endif

#ifdef CATIQ
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void FpSendMnccMessageUniversalResponse( uint8         bPpNr, 
                                         PrimitiveType Prim,
                                         uint8         sendProgressIndication,
                                         uint8         signalValue,
                                         uint8         IwuLength, 
                                         uint8         *IwuData,
                                         uint8         codec_list,
                                         uint8         lineId,
                                         uint8         callId,
                                         uint8         delayType,
                                         uint8         callState)
{
    FpMnccGeneralDataType *NewMailPtr;
    uint8                 *p_data;
    uint8                 n_codecs, ie_codeclist_len = 0, len = 0; 
    IeProgressIndication  *progressIndicationPtr;
    IeSignalType          *signalTypePtr;
    
    if ( sendProgressIndication)
        len += sizeof( IeProgressIndication);
    
    if ( signalValue != 0xFF)
        len += sizeof( IeSignalType);
    if (lineId != 0xFF || callId != 0xFF || delayType != 0xFF || callState  != 0xFF)
        len += 2;
    if (lineId != 0xFF)
        len += 3;
    if(callId != 0xFF)
        len += 3;
    if(delayType != 0xFF)
        len += 3;
    if(callState  != 0xFF)
        len += 3;
    
    len += IwuLength;
                    
    n_codecs = GET_N_CODECS( codec_list);
    ie_codeclist_len = n_codecs ?  sizeof( codec_def_t) * n_codecs + sizeof( IeCodecListType) : 0;
    len += ie_codeclist_len;

    DEB_TRC( "CATIQ: IWU-length = %u\n", IwuLength );
    DEB_TRC( "CATIQ: n_codecs: %u, ie_codeclist_len: %u, len: %u\n", n_codecs, ie_codeclist_len, len );
    
    NewMailPtr = ( FpMnccGeneralDataType *)AllocateMailPacket( FP_CC_TASK, ( uint16)( sizeof( FpMnccGeneralDataType) - 1 + len));  
    NewMailPtr->PrimitiveIdentifier = Prim;
    NewMailPtr->bLocalNo            = bPpNr;
    NewMailPtr->bPacketLength       = len;
    p_data = &NewMailPtr->bData[0];
    
    if ( sendProgressIndication)
    {
        progressIndicationPtr = ( IeProgressIndication *)p_data;
        progressIndicationPtr->bMessageType       = IE_PROGRESS_IND;
        progressIndicationPtr->bInfoLength        = sizeof( IeProgressIndication) - 2;
        progressIndicationPtr->Coding_Location    = 0x80;
        progressIndicationPtr->ProgressIndication = 0x88;
        p_data += sizeof( IeProgressIndication);
    }

    if ( signalValue != 0xFF)
    {
        signalTypePtr = ( IeSignalType *)p_data;
        signalTypePtr->bMessageType = IE_SIGNAL;
        signalTypePtr->bSignalValue = signalValue;
        p_data += sizeof( IeSignalType);
    }
    
    if(lineId != 0xFF || callId != 0xFF || delayType != 0xFF || callState  != 0xFF)
    {
        uint8 i = 0;
        p_data[i++] = 0x7E;    // IE <<CALL-INFORMATION>>
        p_data[i++] = 0x0;     // initial legth of IE
        if(lineId != 0xFF)              // Line Id
        {
            p_data[i++] = 0x0;
            p_data[i++] = 0x0;
            p_data[i++] = lineId | 0x80;
        }   
        if(callId != 0xFF)              // Call Id
        {
            p_data[i++] = 0x1;
            p_data[i++] = 0x0;
            p_data[i++] = callId | 0x80;
        }
        if(delayType != 0xFF)           // network delay type
        {
            p_data[i++] = 0x0;
            p_data[i++] = 0x5;
            p_data[i++] = delayType | 0x80;
        }
        if(callState != 0xFF)           // Call status
        {
            p_data[i++] = 0x2;
            p_data[i++] = 0x1;
            p_data[i++] = callState | 0x80;
        }
        p_data[1] += i - 2;             // final length of IE
        p_data += i;
    }
   
    // copy nothing if element is not available
    memcpy( p_data, IwuData, IwuLength);
    p_data += IwuLength; 

    if ( n_codecs)
    {
        byte_to_codec_list_ie( codec_list, ( IeCodecListType *)p_data);
        p_data += ie_codeclist_len;
    }
    DeliverMail( ( uint8 *)NewMailPtr);
}

void FpSendMnccMessageServiceChangeRequest( uint8 bPpNr, uint8 codec_list, uint8 changeModeMasterSlave)
{
    FpMnccGeneralDataType *signalingMessageMailPtr;
    uint8                 *ieBufferPtr;
    uint16                ieBufferLength;

    ieBufferLength = sizeof( IePortableIdentityIpuiType);
    ieBufferLength += sizeof( IeServiceChangeInfoType);
    ieBufferLength += ( GET_N_CODECS( codec_list) ? sizeof( IeCodecListType) + ( sizeof( codec_def_t) *  GET_N_CODECS( codec_list)) : 0);

    signalingMessageMailPtr = ( FpMnccGeneralDataType *)AllocateMailPacket( FP_CC_TASK, ( uint16)( sizeof( FpMnccGeneralDataType) - 1 + ieBufferLength));  
    signalingMessageMailPtr->PrimitiveIdentifier = FP_MNCC_SERVICE_CHANGE;
    signalingMessageMailPtr->bLocalNo            = bPpNr;
    signalingMessageMailPtr->bPacketLength       = ieBufferLength;
    ieBufferPtr = &signalingMessageMailPtr->bData[0];

    // Portable Identity
    ( ( IePortableIdentityIpuiType *)ieBufferPtr)->bMessageType = IE_PORT_ID;
    ( ( IePortableIdentityIpuiType *)ieBufferPtr)->bInfoLength  = sizeof( IePortableIdentityIpuiType) - 2;
    ( ( IePortableIdentityIpuiType *)ieBufferPtr)->bType        = 0x80 | 0x00;  // IPUI
    ( ( IePortableIdentityIpuiType *)ieBufferPtr)->bLength      = 0x80 | 40;
    EepromRead( (uint16)( EEPROM_IPUI_1 + 5 * ( bPpNr - 1)), 5, ( ( IePortableIdentityIpuiType *)ieBufferPtr)->bIpui);
    ieBufferPtr += sizeof( IePortableIdentityIpuiType);

    // Service Change Info
    ( ( IeServiceChangeInfoType *)ieBufferPtr)->bMessageType = IE_SERVICE_CHANGE_INFO;
    ( ( IeServiceChangeInfoType *)ieBufferPtr)->bInfoLength  = sizeof( IeServiceChangeInfoType) - 2;
    ( ( IeServiceChangeInfoType *)ieBufferPtr)->changeMode   = IE_OCTET_EA
                                                             | changeModeMasterSlave // IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER
                                                             | IE_SERVICE_CHANGE_INFO_AUDIO_CODEC_CHANGE;
    ( ( IeServiceChangeInfoType *)ieBufferPtr)->attributes   = IE_OCTET_EA;
    ieBufferPtr += sizeof( IeServiceChangeInfoType);
    
    // Codec List
    byte_to_codec_list_ie( codec_list, ( IeCodecListType *)ieBufferPtr);
    ieBufferPtr += ( GET_N_CODECS( codec_list) ? sizeof( IeCodecListType) + ( sizeof( codec_def_t) *  GET_N_CODECS( codec_list)) : 0);

    DeliverMail( ( uint8 *)signalingMessageMailPtr);
}

void FpSendMnccMessageIWUInfoRequest( uint8 bPpNr, uint8 codec_list)
{
    FpMnccGeneralDataType *signalingMessageMailPtr;
    uint8                 *ieBufferPtr;
    uint16                ieBufferLength;

    ieBufferLength = ( GET_N_CODECS( codec_list) ? sizeof( IeCodecListType) + ( sizeof( codec_def_t) *  GET_N_CODECS( codec_list)) : 0);

    signalingMessageMailPtr = ( FpMnccGeneralDataType *)AllocateMailPacket( FP_CC_TASK, ( uint16)( sizeof( FpMnccGeneralDataType) - 1 + ieBufferLength));  
    signalingMessageMailPtr->PrimitiveIdentifier = FP_MNCC_IWU_INFO_REQ;
    signalingMessageMailPtr->bLocalNo            = bPpNr;
    signalingMessageMailPtr->bPacketLength       = ieBufferLength;
    ieBufferPtr = &signalingMessageMailPtr->bData[0];

    // Codec List
    byte_to_codec_list_ie( codec_list, ( IeCodecListType *)ieBufferPtr);
    ieBufferPtr += ( GET_N_CODECS( codec_list) ? sizeof( IeCodecListType) + ( sizeof( codec_def_t) *  GET_N_CODECS( codec_list)) : 0);

    DeliverMail( ( uint8 *)signalingMessageMailPtr);
}
#endif

void FpSendMnccMessageWithIwu (uint8 bPpNr, PrimitiveType Prim,
    uint8 IwuLength, uint8 *IwuData)
{
   // e.g. escape to proprietary
   FpMnccGeneralDataType *NewMailPtr;

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, 
       (uint16) (sizeof(FpMnccGeneralDataType) - 1 + IwuLength));

   NewMailPtr->PrimitiveIdentifier = Prim;
   NewMailPtr->bLocalNo = bPpNr;
   NewMailPtr->bPacketLength = IwuLength;

   memcpy (NewMailPtr->bData, IwuData, IwuLength);
   DeliverMail((uint8*) NewMailPtr);
}

void FpSendMnccMessageWithProgress(uint8 bPpNr, PrimitiveType Prim)
{
   FpMnccGeneralDataType *NewMailPtr;
   IeProgressIndication *InfoPtr;

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, (uint16) (sizeof(FpMnccGeneralDataType) - 1 + sizeof(IeProgressIndication) + 18));

   NewMailPtr->PrimitiveIdentifier = Prim;
   NewMailPtr->bLocalNo = bPpNr;
   NewMailPtr->bPacketLength = sizeof(IeProgressIndication);
   InfoPtr = (IeProgressIndication*) NewMailPtr->bData;
   InfoPtr->bMessageType = IE_PROGRESS_IND;
   InfoPtr->bInfoLength = sizeof(IeProgressIndication) - 2;
   InfoPtr->Coding_Location = 0x80;
   InfoPtr->ProgressIndication = 0x88;
   DeliverMail((uint8*) NewMailPtr);
}

void FpSendMnccSignal(uint8 bPpNr, uint8 bSignal)
{
   FpMnccGeneralDataType *NewMailPtr;
   IeSignalType *InfoPtr;

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, (uint16) (sizeof(FpMnccGeneralDataType) - 1 + sizeof(IeSignalType)));

   NewMailPtr->PrimitiveIdentifier = FP_MNCC_INFO_REQ;
   NewMailPtr->bLocalNo = bPpNr;
   NewMailPtr->bPacketLength = sizeof(IeSignalType);

   InfoPtr = (IeSignalType*) NewMailPtr->bData;
   InfoPtr->bMessageType = IE_SIGNAL;
   InfoPtr->bSignalValue = bSignal;
   DeliverMail((uint8*) NewMailPtr);
}

void FpSendReleaseReject(uint8 bPpNr, PrimitiveType Prim, ReleaseReasonType Reason)
{
   FpMnccGeneralDataType *NewMailPtr;
   IeReleaseReasonType *InfoPtr;

   DEB_INFO( "ReleaseReject %d, %d\n", bPpNr, Reason);

   NewMailPtr = (FpMnccGeneralDataType*) AllocateMailPacket(FP_CC_TASK, (uint16) (sizeof(FpMnccGeneralDataType) - 1 + sizeof(IeReleaseReasonType)));
   NewMailPtr->PrimitiveIdentifier = Prim;
   NewMailPtr->bLocalNo = bPpNr;
   NewMailPtr->bPacketLength = (uint8) (sizeof(IeReleaseReasonType));

   InfoPtr = (IeReleaseReasonType*) NewMailPtr->bData;
   InfoPtr->bMessageType = IE_REL_REASON;
   InfoPtr->bReason = Reason;
   DeliverMail((uint8*) NewMailPtr);
}

#if defined(CATIQ)

/* diese Liste legt die unterstützten Codecs und ihre Reihenfolge bei der Aushandlung fest */ 
uint8 g_fp_codec_list[] = { CODEC_ID_722, CODEC_ID_726 };  

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int get_codec_idx( uint8 codec_id )
{
    uint16 i = 0;

    for ( i=0; i<sizeof(g_fp_codec_list); i++ )
    {
        if ( g_fp_codec_list[i] == codec_id )
            return i; 
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
 * handles info element codec_list 
 * negotiated codec_list is copied to p_dst
\*-------------------------------------------------------------------------------------*/
int fp_handle_codec_list( uint8 *p_ie, uint8 *p_dst, uint16 dst_len )
{
    int negotioate;
    unsigned int i, j, n_codecs; 
    codec_def_t *p_codec_def = NULL;
    codec_def_t *codec_list[sizeof(g_fp_codec_list)];
    int idx = 0;

    if ( p_dst == NULL )
    {
        DEB_TRC( "error: no destination -> ignored\n" );
        return REJ_NO_REJECT_REASON; 
    }
    if ( p_dst[0] != 0 )
    {
        DEB_TRC( "error: codec_list not empty -> aborted\n" );
        return REJ_NO_REJECT_REASON; 
    }
    if ( p_ie == NULL || p_ie[0] != IE_CODEC_LIST )
    {
        DEB_TRC( "no codec list info element -> ignored\n" );
        return REJ_NO_REJECT_REASON; 
    }
    /* check length */ 
    if ( p_ie[1] < ( 1 + 3 ))
    {
        DEB_TRC( "invalid info element length\n" );
        return REJ_INVALID_IE_CONTENTS; 
    }
    /* element available and contains codecs ... */ 
    memset( p_dst, 0, dst_len );
    n_codecs = ( p_ie[1] - 1 ) / 3;
    memcpy( p_dst, p_ie, 3 );  /* copy header  */ 
    negotioate = ( p_ie[2] & 0xf0 ) >> 4;
    p_codec_def = ( codec_def_t * ) &p_ie[3]; 

    if ( 0 == negotioate )
    {  /* first in list has to accepted */ 
       if ( -1 == get_codec_idx( p_codec_def[0].codec_id ))
       {
           DEB_TRC( "error: no valid codec in list -> ignored\n" );
           return REJ_INCOMPATIBLE_SERVICE;
       }
       else
       {
           memcpy( p_dst, p_ie, p_ie[1] - 1 );  /* copy as is */ 
           return REJ_NO_REJECT_REASON;
       }
    }
    /* negotiation */ 
    memset( &codec_list[0], 0, sizeof( codec_list ));
    for ( i=0; i<n_codecs; i++ )
    {
        idx = get_codec_idx( p_codec_def[i].codec_id );
        if ( -1 == idx )
        {
            DEB_TRC( "codec id not supported: 0x%02x\n", p_codec_def[i].codec_id & 0x7f );
            continue;
        }
        codec_list[idx] = &p_codec_def[i];
    }
    /* copy available codecs in right order */ 
    j = 0;
    for ( i=0; i < sizeof( codec_list ) / sizeof( codec_def_t * ); i++ )
    {
        if ( NULL != codec_list[i] )
        {
            memcpy( &p_dst[3 + j*3 ], ( void * ) codec_list[i], 3 );
            j++;
        }
    }
    /* correct length to really found number of codecs */ 
    p_dst[1] = 1 + 3 * j;

    DEB_TRC( "1st codec: %s, codecs copied: %u\n", 
            p_ie[3] == CODEC_ID_722 ? "G722" :
            p_ie[3] == CODEC_ID_726 ? "G726" : "???", j );

    /*--- DUMP_BUF( __func__, p_dst, j * 3 + 3 ); ---*/

    return REJ_NO_REJECT_REASON; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
uint8 codec_list_ie_to_byte( IeCodecListType *p_ie_codec_list )
{
    uint16 i, n_codecs;
    uint8 codec_list = 0;

    if ( NULL == p_ie_codec_list )
    {
        DEB_WARN( "warning: no info. ele. \n" );
        return 0;
    }
    if ( p_ie_codec_list->bMessageType != IE_CODEC_LIST )
    {
        DEB_TRC( "warning: infoelement not set ...\n" );
        return 0;
    }
    n_codecs = ( p_ie_codec_list->bInfoLength - 1 ) / 3;
    /* DUMP_BUF( __func__, ( uint8 * ) p_ie_codec_list, 3 + n_codecs * 3 ); */
    if ( n_codecs == 0 || n_codecs > 3 )
    {
        DEB_TRC( "error: invalid number of codecs in infoele %u\n", n_codecs );
        /*--- DUMP_BUF( __func__, ( uint8 * ) p_ie_codec_list, 3 + n_codecs ); ---*/
        return 0;
    }
    for ( i=0; i<n_codecs; i++ )
    {
        SET_CODEC( codec_list, i, CODEC_ID_AVM( p_ie_codec_list->codecs[i].codec_id ));
    }
    codec_list |= ( n_codecs << 6 ) & 0xc0;
    DEB_TRC( "{%s} 0x%02x\n", __func__, codec_list );
    return codec_list;
}

static codec_def_t ie_codec_list_table[] = 
{
    { CODEC_ID_722, { 0x00, 0x01 }}, 
    { CODEC_ID_726, { 0x00, 0x04 }}, // old 0x84; fix: insert EA-bit in codec list synthesisation
    { 0xff, { 00, 00 }}, 
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static uint8 *get_codec_data( uint8 codec_id )
{
    uint16 i = 0;
    while ( ie_codec_list_table[i].codec_id != 0xff )
    {
        if ( codec_id == ie_codec_list_table[i].codec_id )
        {
            return ie_codec_list_table[i].data;
        }
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
uint8 byte_to_codec_list_ie( uint8 codec_list, IeCodecListType *p_ie_codec_list )
{
    uint16 i, n_codecs;
    uint8 *p_data;

    if ( NULL == p_ie_codec_list )
    {
        ASSERT( NULL == "warning: no info. ele. destination\n" );
        return 0;
    }
    memset( p_ie_codec_list, 0, sizeof( IeCodecListType ));
    n_codecs = GET_N_CODECS( codec_list );
    if ( 0 == n_codecs )
    {
        DEB_WARN( "no codecs in codec_list: 0x%02x\n", codec_list );
        return 0; 
    }
    /* build info element */ 
    p_ie_codec_list->bMessageType = IE_CODEC_LIST;
    p_ie_codec_list->bInfoLength = 1 + n_codecs * sizeof( codec_def_t );
    p_ie_codec_list->bNegotiationIndicator = 1 << 4 | 0x80;  /* negotiation possible */ 

    for ( i=0; i<n_codecs; i++ )
    {
        p_ie_codec_list->codecs[i].codec_id = CODEC_ID( GET_CODEC( i, codec_list ));
        p_data = get_codec_data( p_ie_codec_list->codecs[i].codec_id );
        if ( NULL == p_data )
        {
            DEB_WARN( "invalid codec_id: 0x%02x\n", GET_CODEC( i, codec_list ));
            continue;
        }
        memcpy( &p_ie_codec_list->codecs[i].data[0], p_data, 2 );

        // insert EA-bit in last codec
        if ( ( i + 1) == n_codecs)
            p_ie_codec_list->codecs[i].data[1] |= 0x80;
    }
    return n_codecs;
}
#endif  

