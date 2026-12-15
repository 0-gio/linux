/****************************************************************************
* Program/file: IINFOELE.C
*
*  Copyright (C) by AVM GmbH, Germany
*
*  Programmer: JBA
*
*  MODULE: IINFOELE
*  CONTROLLING DOCUMENT: ETS 300 175-5
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: dealing with IEs
*
*
*
*
*
****************************************************************************/


/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

// Kernel includes
#include "driver/os_src/kernel.h"
#include "driver/os_src/linux_debug.h"
#include <linux/string.h>

// local includes
#define CATIQ
#include "driver/dect_src/idect.h"
#include "driver/dect_src/ccfp.h"

#include "driver/os_src/dect_debug.h"

extern int g_mail_log_active;

struct IdentifierNameStringRelation
{
    WORD identifierValue;
    char identifierNameString[40];
};

struct IdentifierNameStringRelation messageTypeStrings[] = { 
    // CC messages
    { CC_ALERTING,                      "ALERTING"                      },
    { CC_CALL_PROC,                     "CALL_PROCEEDING"               },
    { CC_SETUP,                         "SETUP"                         },
    { CC_CONNECT,                       "CONNECT"                       }, 
    { CC_SETUP_ACK,                     "SETUP_ACK"                     },
    { CC_CONNECT_ACK,                   "CONNECT_ACK"                   },
    { CC_RELEASE,                       "RELEASE"                       },   
    { CC_RELEASE_COM,                   "RELEASE_COMPLETE"              }, 
    { CC_IWU_INFO,                      "IWU_INFO"                      },
    { CC_NOTIFY,                        "NOTIFY"                        }, 
    { CC_INFO,                          "INFO"                          },
    { CC_SERVICE_CHANGE,                "SERVICE_CHANGE"                },
    { CC_SERVICE_ACCEPT,                "SERVICE_ACCEPT"                },
    { CC_SERVICE_REJECT,                "SERVICE_REJECT"                },
    // MM messages
    { MM_AUTHENTICATION_REQ,            "AUTHENTICATION_REQ"            },
    { MM_AUTHENTICATION_REP,            "AUTHENTICATION_REP"            },
    { MM_KEY_ALLOCATE,                  "KEY_ALLOCATE"                  },
    { MM_AUTHENTICATION_REJ,            "AUTHENTICATION_REJ"            },
    { MM_ACCESS_RIGHTS_REQ,             "ACCESS_RIGHTS_REQ"             },
    { MM_ACCESS_RIGHTS_ACC,             "ACCESS_RIGHTS_ACC"             },
    { MM_ACCESS_RIGHTS_REJ,             "ACCESS_RIGHTS_REJ"             },
    { MM_ACC_RIGHTS_TERMINATE_REQ,      "ACCESS_RIGHTS_TERMINATE_REQ"   },
    { MM_ACC_RIGHTS_TERMINATE_ACC,      "ACCESS_RIGHTS_TERMINATE_ACC"   },
    { MM_ACC_RIGHTS_TERMINATE_REJ,      "ACCESS_RIGHTS_TERMINATE_REJ"   },
    { MM_CIPHER_REQ,                    "CIPHER_REQ"                    },
    { MM_CIPHER_SUG,                    "CIPHER_SUG"                    },
    { MM_CIPHER_REJ,                    "CIPHER_REJ"                    },
    { MM_INFO_REQ,                      "INFO_REQ"                      },
    { MM_INFO_ACC,                      "INFO_ACC"                      },
    { MM_INFO_SUG,                      "INFO_SUG"                      },
    { MM_INFO_REJ,                      "INFO_REJ"                      },
    { MM_LOC_REQ,                       "LOCATE_REQ"                    },
    { MM_LOC_ACC,                       "LOCATE_ACC"                    }, 
    { MM_DETACH_REQ,                    "DETACH_REQ"                    },
    { MM_LOC_REJ,                       "LOCATE_REJ"                    },
    { MM_IDENTITY_REQ,                  "IDENTITY_REQ"                  },
    { MM_IDENTITY_REP,                  "IDENTITY_REQ"                  }, 
    { MM_TEMPORARY_IDENTITY_ASSIGN,     "TEMPORARY_IDENTITY_ASSIGN"     },
    { MM_TEMPORARY_IDENTITY_ASSIGN_ACK, "TEMPORARY_IDENTITY_ASSIGN_ACK" }, 
    { MM_TEMPORARY_IDENTITY_ASSIGN_REJ, "TEMPORARY_IDENTITY_ASSIGN_REJ" },
    { 0xFFFF,                           ""                              }};

struct IdentifierNameStringRelation infoElementTypeStrings[] = { 
    { IE_ALPHA_NUM      , "Alpha Numeric"},
    { IE_AUTH           , "Authenticate"},
    { IE_ALLOC          , "Allocate"},
    { IE_BASIC_SER      , "Basic Service"},
    { IE_CALL_ID        , "Call ID"},
    { IE_CALL_ATTRIB    , "Call Attribute"},
    { IE_CALLED_PAR_NO  , "Called Party Number"},
    { IE_CALLED_SUBADDR , "Called Party Subaddress"},
    { IE_CALLING_PAR_NO , "Calling Party Number"},
    { IE_CALLING_PAR_NAME , "Calling Party Name"},
    { IE_CIPH_INFO      , "Cipher Info"},
    { IE_CONN_ATTRIB    , "Connextion Attribute"},
    { IE_CONNECTION_ID  , "Connection ID"},
    { IE_DATA           , "Data"},
    { IE_DECT_DUR_ELEM  , "DECT Duration Element"},
    { IE_DELIMIT_REQ    , "Delimit Req"},
    { IE_DURATION       , "Duration"},
    { IE_END_TO_END     , "End To End"},
    { IE_ESCAPE         , "Escape"},
    { IE_ESC_TO_PROP    , "Escape To Proprietary"},
    { IE_ESC_FOR_EXTENT , "Escape For Extension"},
    { IE_FACILITY       , "Facility"},
    { IE_FEAT_ACT       , "Feature Activation"},
    { IE_FEAT_IND       , "Feature Indication"},
    { IE_FIXED_ID       , "Fixed ID"},
    { IE_IDENTITY_TYPE  , "Identity Type"},
    { IE_INFO_TYPE      , "Info Type"},
    { IE_IWU_ATTRIB     , "IWU Attribute"},
    { IE_IWU_PACKET     , "IWU Packet"},
    { IE_IWU_TO_IWU     , "IWU To IWU"},
    { IE_KEY_INFO       , "Key Info"},
    { IE_LOC_AREA       , "Local Area"},
    { IE_MMS_GEN_HEADER , "MMS Generic Header"},
    { IE_MMS_OBJ_HEADER , "MMS Object Header"},
    { IE_MMS_EXT_HEADER , "MMS Extended Header"},
    { IE_MODEL_ID		, "Model ID"},
    { IE_MULTI_DISP     , "Multi Disp"},
    { IE_MULTI_KEYPAD   , "Multi Keypad"},
    { IE_NETW_ASSIGN_ID , "Network Assigned ID"},
    { IE_NETW_PARAM     , "Network Paramter"},
    { IE_PORT_ID        , "Port ID"},
    { IE_PROGRESS_IND   , "Progress Ind"},
    { IE_RAND           , "Rand"},
    { IE_RATE_PARM      , "Rate Parameter"},
    { IE_RES            , "Res"},
    { IE_REJ_REASON     , "Reject Reason"},
    { IE_REL_REASON     , "Release Reason"},
    { IE_REPEAT_IND     , "Repeat Ind"},
    { IE_RS             , "RS"},
    { IE_SEGM_INFO      , "Segment Info"},
    { IE_SENDING_COMP   , "Sending Complete"},
    { IE_SERVICE_CHANGE_INFO , "Service Change Info"},
    { IE_SER_CLASS      , "Service Class"},
    { IE_SETUP_CAP      , "Setup Capability"},
    { IE_SHIFT          , "Shift"},
    { IE_SIGNAL         , "Signal"},
    { IE_SEGMENT_INFO   , "Segment Info"},
    { IE_SINGLE_DISP    , "Single Disp"},
    { IE_SINGLE_KEYPAD  , "Single Keypad"},
    { IE_TERM_CAP       , "Terminal Capability"},
    { IE_TEST_HOOK_CTRL , "Test Hook Control"},
    { IE_TIMER_DATE     , "Timer Date"},
    { IE_TIMER_RESTART  , "Timer Restart"},
    { IE_TRANSIT_DELAY  , "Transit Delay"},
    { IE_WINDOW_SIZE    , "Windows Size"},
    { IE_ZAP            , "ZAP"},
    { IE_CODEC_LIST     , "Codec List"},
    { 0xFFFF            , ""}};

struct IdentifierNameStringRelation codecTypeStrings[] = { 
    { CODEC_ID_USER_SPEC_32KBIT, "User specific 32 kBit/sec" },
    { CODEC_ID_726,              "G.726"                     }, 
    { CODEC_ID_722,              "G.722"                     },
    { CODEC_ID_711_ALAW,         "G.711 aLaw"                },
    { CODEC_ID_711_ULAW,         "G.711 uLaw"                },
    { CODEC_ID_729,              "G.729"                     },
    { CODEC_ID_MPEG4_32,         "MPEG-4 32 kBit/sec"        },
    { CODEC_ID_MPEG4_64,         "MPEG-4 64 kBit/sec"        },
    { CODEC_ID_USER_SPEC_64,     "User specific 64 kBit/sec" },
    { 0xFFFF,                    ""                          }};

struct IdentifierNameStringRelation callClassTypeStrings[] = {
    { MESSAGE_CALL_SETUP,               "Message call setup"               },
    { DECT_ISDN_IIP,                    "DECT ISDN IIP"                    },
    { NORMAL_CALL_SETUP,                "Normal call setup"                },
    { INTERNAL_CALL_SETUP,              "Internal call setup"              },
    { EMERGENCY_CALL_SETUP,             "Emergenca call setup"             },
    { SERVICE_CALL_SETUP,               "Service call setup"               },
    { EXTERNAL_HAND_OVER_CALL_SETUP,    "External hand over call setup"    },
    { SUPPLEMENTARY_SERVICE_CALL_SETUP, "Supplementary service call setup" },
    { OA_M_CALL_SETUP,                  "OAM call setup"                   },
    { CALL_CLASS_RESERVED,              "Call class reserved"              },
    { 0xFFFF,                           ""                                 }};

struct IdentifierNameStringRelation basicServiceTypeStrings[] = {
    { BASIC_SPEECH,             "Basic speech"             },
    { DECT_GSM_IWP,             "DECT GSM IWP"             },
    { LRMS_E_PROFILE,           "LRMS E profile"           },
    { GSM_IWP_SMS,              "GSM IWP SMS"              },
    { DECT_IIP_IWU,             "DECT IIP IWU"             },
    { WIDEBAND_SPEECH_DEFAULTS, "Wideband speech defaults" },
    { OTHER,                    "Other"                    },
    { 0xFFFF,                   ""                         }};

WORD IE_GetInfoElementTotalLength( BYTE *ieElementPtr)
{
    if ( ieElementPtr)
    {
        if ( ieElementPtr[0] & IE_FIXED_LENGTH_MASK)
        {
            // fixed octet IE
            if ( ( ieElementPtr[0] & IE_FIXED_LENGTH_DOUBLE_OCTET_MASK) == IE_FIXED_LENGTH_DOUBLE_OCTET_MASK)
                // double octet IE
                return 2;
            else
                // single octet IE
                return 1;
        }
        else
            // variable length IE
            return ( 2 + ieElementPtr[1]);
    }
    return 0;
}

DWORD IE_GetInfoElementByIndex( WORD ieIndex,
                                BYTE *ieBufferPtr,
                                WORD ieBufferLength,
                                BYTE **ieElementPtr,
                                WORD *ieElementValidGivenLength,
                                BYTE *ieElementType,
                                WORD *ieElementStructureType,
                                BYTE **ieElementContentPtr,
                                WORD *ieElementContentValidGivenLength,
                                WORD *ieElementContentInheritAnnouncedLength)
{
    WORD  ieElementIndex;
    WORD  ieBufferIndex;

    ieElementIndex = 0;
    ieBufferIndex  = 0;
    if ( ieBufferPtr)
    {
        while ( ieBufferIndex < ieBufferLength)
        {
            if ( ieElementPtr)
                *ieElementPtr = &ieBufferPtr[ieBufferIndex];
            if ( ieElementType)
                *ieElementType = ieBufferPtr[ieBufferIndex];
            if ( ieBufferPtr[ieBufferIndex] & IE_FIXED_LENGTH_MASK)
            {
                // fixed octet IE
                if ( ( ieBufferPtr[ieBufferIndex] & IE_FIXED_LENGTH_DOUBLE_OCTET_MASK) == IE_FIXED_LENGTH_DOUBLE_OCTET_MASK)
                {
                    // double octet IE
                    if ( ieElementStructureType)
                        *ieElementStructureType = IE_SCAN_STRUCTURE_TYPE_DOUBLE_OCTET;
                    if ( ieElementContentInheritAnnouncedLength)
                        *ieElementContentInheritAnnouncedLength = 1;
                    if ( ( ieBufferIndex + 1) < ieBufferLength)
                    {
                        // IE second octet is inherit valid in total message length
                        if ( ieElementValidGivenLength)
                            *ieElementValidGivenLength = 2;
                        if ( ieElementContentValidGivenLength)
                            *ieElementContentValidGivenLength = 1;
                        if ( ieElementContentPtr)
                            *ieElementContentPtr = &ieBufferPtr[ieBufferIndex+1];
                        ieBufferIndex += 2;
                    }
                    else
                    {
                        // failure! IE second octet is inherit NOT valid in total message length
                        if ( ieElementValidGivenLength)
                            *ieElementValidGivenLength = 1;
                        if ( ieElementContentValidGivenLength)
                            *ieElementContentValidGivenLength = 0;
                        if ( ieElementContentPtr)
                            *ieElementContentPtr = &ieBufferPtr[ieBufferIndex]; // point to last valid octet of message
                        return IE_SCAN_LENGTH_INTEGRITY_FAILURE;
                    }
                }
                else
                {
                    // single octet IE
                    if ( ieElementStructureType)
                        *ieElementStructureType = IE_SCAN_STRUCTURE_TYPE_SINGLE_OCTET;
                    if ( ieElementValidGivenLength)
                        *ieElementValidGivenLength = 1;
                    if ( ieElementContentInheritAnnouncedLength)
                        *ieElementContentInheritAnnouncedLength = 1;
                    if ( ieElementContentValidGivenLength)
                        *ieElementContentValidGivenLength = 1;
                    if ( ieElementContentPtr)
                        *ieElementContentPtr = &ieBufferPtr[ieBufferIndex]; // IE content is part of IE type !!!
                    ieBufferIndex++;
                }
            }
            else
            {
                // variable length IE
                if ( ieElementStructureType)
                    *ieElementStructureType = IE_SCAN_STRUCTURE_TYPE_VARIABLE_LENGTH;
                if ( ( ieBufferIndex + 1) < ieBufferLength)
                {
                    // IE length octet is contained in total message length
                    if ( ieElementContentInheritAnnouncedLength)
                        *ieElementContentInheritAnnouncedLength = ieBufferPtr[ieBufferIndex+1];
                    if ( ( ieBufferIndex + 2 + ieBufferPtr[ieBufferIndex+1]) <= ieBufferLength)
                    {
                        // IE annouced length is inherit valid in total message length
                        if ( ieElementValidGivenLength)
                            *ieElementValidGivenLength = ieBufferPtr[ieBufferIndex+1] + 2;
                        if ( ieElementContentValidGivenLength)
                            *ieElementContentValidGivenLength = ieBufferPtr[ieBufferIndex+1];
                        if ( ieElementContentPtr)
                            *ieElementContentPtr = &ieBufferPtr[ieBufferIndex+2];
                        ieBufferIndex += ( 2 + ieBufferPtr[ieBufferIndex+1]);
                    }
                    else
                    {
                        // failure! IE announced length is inherit NOT valid in total message length 
                        if ( ieElementValidGivenLength)
                            *ieElementValidGivenLength = ieBufferLength - ieBufferIndex;
                        if ( ieElementContentValidGivenLength)
                            *ieElementContentValidGivenLength = ieBufferLength - ( ieBufferIndex + 2);
                        if ( ieElementContentPtr)
                            *ieElementContentPtr = &ieBufferPtr[ieBufferIndex+2];
                        return IE_SCAN_LENGTH_INTEGRITY_FAILURE;
                    }
                }
                else
                {
                    // failure! IE length octet is NOT contained in total message length
                    if ( ieElementValidGivenLength)
                        *ieElementValidGivenLength = 1;
                    if ( ieElementContentValidGivenLength)
                        *ieElementContentValidGivenLength = 0;
                    if ( ieElementContentPtr)
                        *ieElementContentPtr = &ieBufferPtr[ieBufferIndex]; // point to last valid octet of message
                    return IE_SCAN_LENGTH_INTEGRITY_FAILURE;
                }
            }
            if ( ieIndex == ieElementIndex)
                return IE_SCAN_OK;
            ieElementIndex++;
        }
        return IE_SCAN_NOT_FOUND;
    }
    return IE_SCAN_INVALID_PARAMETER;
}

DWORD IE_GetInfoElementByElementType( BYTE ieElementTypeRequested,
                                      BYTE *ieBufferPtr,
                                      WORD ieBufferLength,
                                      BYTE **ieElementPtr,
                                      WORD *ieElementValidGivenLength,
                                      BYTE **ieElementContentPtr,
                                      WORD *ieElementContentValidGivenLength,
                                      WORD *ieElementContentInheritAnnouncedLength)
{
    WORD  ieElementIndex;
    BYTE  ieElementTypeCurrent;
    WORD  ieElementStructureType;
    BYTE  *tempIeElementPtr;
    WORD  tempIeElementValidGivenLength;
    BYTE  *tempIeElementContentPtr;
    WORD  tempIeElementContentValidGivenLength;
    WORD  tempIeElementContentInheritAnnouncedLength;
    DWORD returnCode;

    ieElementIndex = 0;
    if ( ieBufferPtr)
    {
        do
        {
            returnCode = IE_GetInfoElementByIndex( ieElementIndex,
                                                   ieBufferPtr,
                                                   ieBufferLength,
                                                   &tempIeElementPtr,
                                                   &tempIeElementValidGivenLength,
                                                   &ieElementTypeCurrent,
                                                   &ieElementStructureType,
                                                   &tempIeElementContentPtr,
                                                   &tempIeElementContentValidGivenLength,
                                                   &tempIeElementContentInheritAnnouncedLength);
            if ( ( ( returnCode == IE_SCAN_OK)
                || ( returnCode == IE_SCAN_LENGTH_INTEGRITY_FAILURE))
              && ( ieElementTypeCurrent == ieElementTypeRequested))
            {
                if ( ieElementPtr)
                    *ieElementPtr = tempIeElementPtr;
                if ( ieElementValidGivenLength)
                    *ieElementValidGivenLength = tempIeElementValidGivenLength;
                if ( ieElementContentPtr)
                    *ieElementContentPtr = tempIeElementContentPtr;
                if ( ieElementContentValidGivenLength)
                    *ieElementContentValidGivenLength = tempIeElementContentValidGivenLength;
                if ( ieElementContentInheritAnnouncedLength)
                    *ieElementContentInheritAnnouncedLength = tempIeElementContentInheritAnnouncedLength;
                return returnCode;
            }
            ieElementIndex++;
        } while ( returnCode == IE_SCAN_OK);

        return returnCode;
    }
    return IE_SCAN_INVALID_PARAMETER;
}

DWORD IE_CodecList_GetCodecByIndex( WORD        codecIndex,
                                    BYTE        *ieCodecListBufferPtr,
                                    WORD        ieCodecListBufferLength,
                                    BYTE        *negotiationIndicatorOctet,
                                    codec_def_t **codecEntryPtr,
                                    WORD        *codecEntryValidGivenLength)
{
    WORD codecEntryIndex;
    WORD ieCodecListBufferIndex;

    codecEntryIndex = 0;
    if ( ieCodecListBufferPtr
      && ( ieCodecListBufferLength >= 3))
    {
        ieCodecListBufferIndex = 3;
        if ( negotiationIndicatorOctet)
            *negotiationIndicatorOctet = ( ( IeCodecListType *)ieCodecListBufferPtr)->bNegotiationIndicator;
        while ( ieCodecListBufferIndex < ieCodecListBufferLength)
        {
            if ( codecEntryPtr)
                *codecEntryPtr = ( codec_def_t *)&ieCodecListBufferPtr[ieCodecListBufferIndex];
            if ( ( ieCodecListBufferIndex + sizeof( codec_def_t)) <= ieCodecListBufferLength)
            {
                if ( codecEntryValidGivenLength)
                    *codecEntryValidGivenLength = sizeof( codec_def_t);
                ieCodecListBufferIndex += sizeof( codec_def_t);
            }
            else
            {
                if ( codecEntryValidGivenLength)
                    *codecEntryValidGivenLength = ieCodecListBufferLength - ( ieCodecListBufferIndex + sizeof( codec_def_t));
                return IE_SCAN_LENGTH_INTEGRITY_FAILURE;
            }
            if ( codecIndex == codecEntryIndex)
                return IE_SCAN_OK;
            codecEntryIndex++;
        }
        return IE_SCAN_NOT_FOUND;
    }
    return IE_SCAN_INVALID_PARAMETER;
}

char *IE_GetIdentifierNameByValue( BYTE                                identifierValue,
                                   struct IdentifierNameStringRelation *identifierRelation)
{
    WORD indexTable;

    indexTable = 0;
    if ( identifierRelation)
    {
        while ( ( identifierRelation[indexTable].identifierValue != 0xFFFF)
             && ( identifierRelation[indexTable].identifierValue != identifierValue))
            indexTable++;
        return identifierRelation[indexTable].identifierNameString;
    }
    return 0;
}

DWORD IE_CodecList_GetCompatibleCodec( WORD        ieCompatibleIndex,
                                       BYTE        *ieFirstCodecListBufferPtr,
                                       WORD        ieFirstCodecListBufferLength,
                                       BYTE        *ieSecondCodecListBufferPtr,
                                       WORD        ieSecondCodecListBufferLength,
                                       codec_def_t **firstCompatibleCodecEntryPtr)
{
    WORD        codecIndexFirst;    
    WORD        codecIndexSecond;
    codec_def_t *codecEntryFirstPtr;
    codec_def_t *codecEntrySecondPtr;
    char        debugString[256];

    UNUSED_PARAM(ieCompatibleIndex);
    if ( ieFirstCodecListBufferPtr 
      && ( ieFirstCodecListBufferLength >= 3)
      && ieSecondCodecListBufferPtr 
      && ( ieSecondCodecListBufferLength >= 3))
    {
        if ( ( ( ( ( IeCodecListType *)ieFirstCodecListBufferPtr)->bNegotiationIndicator & IE_CODEC_LIST_CODEC_NEGOTIATION_INDICATOR_MASK) == IE_CODEC_LIST_CODEC_NEGOTIATION_ON)
          && ( ( ( ( IeCodecListType *)ieSecondCodecListBufferPtr)->bNegotiationIndicator & IE_CODEC_LIST_CODEC_NEGOTIATION_INDICATOR_MASK) == IE_CODEC_LIST_CODEC_NEGOTIATION_ON))
        {
            codecIndexFirst = 0;
            while ( IE_CodecList_GetCodecByIndex( codecIndexFirst,
                                                  ieFirstCodecListBufferPtr,
                                                  ieFirstCodecListBufferLength,
                                                  0,
                                                  &codecEntryFirstPtr,
                                                  0) == IE_SCAN_OK)
            {
                codecIndexSecond = 0;
                while ( IE_CodecList_GetCodecByIndex( codecIndexSecond,
                                                      ieSecondCodecListBufferPtr,
                                                      ieSecondCodecListBufferLength,
                                                      0,
                                                      &codecEntrySecondPtr,
                                                      0) == IE_SCAN_OK)
                {
                    if ( codecEntryFirstPtr->codec_id == codecEntrySecondPtr->codec_id)
                    {
                        sprintf( debugString, " Compatible Codec Entry : %s", IE_GetIdentifierNameByValue( codecEntryFirstPtr->codec_id, codecTypeStrings));
                        DEB_INFOELE( "%s\n", debugString);
                        if ( firstCompatibleCodecEntryPtr)
                            *firstCompatibleCodecEntryPtr = codecEntryFirstPtr;
                        return IE_SCAN_OK;
                    }
                    codecIndexSecond++;
                }
                codecIndexFirst++;
            }
            return IE_SCAN_NOT_FOUND;
        }
        return IE_SCAN_NO_NEGOTIATION;
    }
    return IE_SCAN_INVALID_PARAMETER;
}

DWORD IE_InsertInfoElementByIndex( WORD ieIndex,
                                   BYTE *ieBufferPtr,
                                   WORD *ieBufferLengthCurrent,
                                   WORD ieBufferLengthMax,
                                   BYTE *ieNewElementPtr,
                                   BYTE **ieNewElementPtrInplace)
{
    if ( ieBufferPtr 
      && ieBufferLengthCurrent
      && ieNewElementPtr)
    {
        if ( ieIndex == IE_SYNTH_INDEX_APPEND)
        {
            if ( ( *ieBufferLengthCurrent + IE_GetInfoElementTotalLength( ieNewElementPtr)) <= ieBufferLengthMax)
            {
                memcpy( &ieBufferPtr[*ieBufferLengthCurrent], ieNewElementPtr, IE_GetInfoElementTotalLength( ieNewElementPtr));
                if ( ieNewElementPtrInplace)
                    *ieNewElementPtrInplace = &ieBufferPtr[*ieBufferLengthCurrent];
                *ieBufferLengthCurrent += IE_GetInfoElementTotalLength( ieNewElementPtr);
                return IE_SYNTH_OK;
            }
            return IE_SYNTH_LENGTH_FAILURE;
        }
        return IE_SYNTH_UNSUPPORTED_MODE;
    }
    return IE_SYNTH_INVALID_PARAMETER;
}

                                
void IE_PrintHexString( char *string, BYTE *hexBuffer, WORD hexLength)
{
    WORD indexHexBuffer;
    char hexString[256];

    string[0] = '\x0';
    for ( indexHexBuffer = 0; indexHexBuffer < hexLength; indexHexBuffer++)
    {
        sprintf( hexString, "%02X ", hexBuffer[indexHexBuffer]);
        strcat( string, hexString);
    }
}

void RandomGenerator( uint8 *DataPtr);
                
uint8 randomMask[8];

DWORD IE_CheckInfoElementBuffer( WORD  ieInformationSource,
                                 WORD  ieTrailerMessageDirection,
                                 BYTE  ieTrailerMessageType,
                                 DWORD associatedContext,
                                 BYTE  *ieBufferOriginalPtr,
                                 WORD  ieBufferLength)
{
    WORD        ieBufferIndex;
    char        debugString[256];
    BYTE        ieBufferCopy[256];
    char        tempString[256];
    WORD        ieElementIndex;
    BYTE        *ieElementPtr;
    WORD        ieElementLength;
    BYTE        ieElementType;
    WORD        ieElementStructureType;
    BYTE        *ieElementContentPtr;
    WORD        ieElementContentValidGivenLength;
    WORD        ieElementContentInheritAnnouncedLength;
    WORD        codecIndex;
    BYTE        negotiationIndicatorOctet;
    codec_def_t *codecEntryPtr;
    WORD        codecEntryValidGivenLength;
    DWORD       returnCode;

    returnCode = IE_SCAN_OK;
    if (!g_mail_log_active) {
        /* Mail Tracing aus, dann auch keine NWL Traces */
        return returnCode;    
    }
    switch ( ieInformationSource)
    {
        case IE_INFORMATION_SOURCE_CALL_CONTROL :
            sprintf( debugString, "CC ccei:%ld", associatedContext);
            break;
        case IE_INFORMATION_SOURCE_MOBILITY_MANAGEMENT :
            sprintf( debugString, "MM mmei:%ld", associatedContext);
            break;
        default :
            sprintf( debugString, "__");
            break;
    }
    
    switch ( ieTrailerMessageDirection)
    {
        case IE_TRAILER_MESSAGE_DIRECTION_INBOUND :
            strcat( debugString, " IN");
            break;
        case IE_TRAILER_MESSAGE_DIRECTION_OUTBOUND :
            strcat( debugString, " OUT");
            break;
        default :
            strcat( debugString, " ___");
            break;
    }
    
    // make a buffer copy to manipulate
    memcpy( ieBufferCopy, ieBufferOriginalPtr, ieBufferLength);

    // manipulate all the secure IEs
    RandomGenerator( randomMask);
    returnCode = IE_GetInfoElementByElementType( IE_DATA,
                                                 ieBufferCopy,
                                                 ieBufferLength,
                                                 &ieElementPtr,
                                                 &ieElementLength,
                                                 &ieElementContentPtr,
                                                 &ieElementContentValidGivenLength,
                                                 &ieElementContentInheritAnnouncedLength);
    if ( ( returnCode == IE_SCAN_OK) || ( returnCode == IE_SCAN_LENGTH_INTEGRITY_FAILURE))
    {
        for ( ieBufferIndex = 0; ieBufferIndex < ieElementContentValidGivenLength; ieBufferIndex++)
            ieElementContentPtr[ieBufferIndex] ^= randomMask[(7-ieBufferIndex)&0x07];
    }
    returnCode = IE_GetInfoElementByElementType( IE_RAND,
                                                 ieBufferCopy,
                                                 ieBufferLength,
                                                 &ieElementPtr,
                                                 &ieElementLength,
                                                 &ieElementContentPtr,
                                                 &ieElementContentValidGivenLength,
                                                 &ieElementContentInheritAnnouncedLength);
    if ( ( returnCode == IE_SCAN_OK) || ( returnCode == IE_SCAN_LENGTH_INTEGRITY_FAILURE))
    {
        for ( ieBufferIndex = 0; ieBufferIndex < ieElementContentValidGivenLength; ieBufferIndex++)
            ieElementContentPtr[ieBufferIndex] ^= randomMask[(7-ieBufferIndex)&0x07];
    }
    returnCode = IE_GetInfoElementByElementType( IE_RES,
                                                 ieBufferCopy,
                                                 ieBufferLength,
                                                 &ieElementPtr,
                                                 &ieElementLength,
                                                 &ieElementContentPtr,
                                                 &ieElementContentValidGivenLength,
                                                 &ieElementContentInheritAnnouncedLength);
    if ( ( returnCode == IE_SCAN_OK) || ( returnCode == IE_SCAN_LENGTH_INTEGRITY_FAILURE))
    {
        for ( ieBufferIndex = 0; ieBufferIndex < ieElementContentValidGivenLength; ieBufferIndex++)
            ieElementContentPtr[ieBufferIndex] ^= randomMask[(7-ieBufferIndex)&0x07];
    }

    sprintf( tempString, " %s ", IE_GetIdentifierNameByValue( ieTrailerMessageType, messageTypeStrings));
    strcat( debugString, tempString);
    IE_PrintHexString( tempString, ieBufferCopy, ieBufferLength);
    strlcat( debugString, tempString, sizeof(debugString));
    DEB_INFOELE( "%s\n", debugString);

    ieElementIndex = 0;
    while ( IE_GetInfoElementByIndex( ieElementIndex,
                                      ieBufferCopy,
                                      ieBufferLength,
                                      &ieElementPtr,
                                      &ieElementLength,
                                      &ieElementType,
                                      &ieElementStructureType,
                                      &ieElementContentPtr,
                                      &ieElementContentValidGivenLength,
                                      &ieElementContentInheritAnnouncedLength) == IE_SCAN_OK)
    {
        switch ( ieElementStructureType)
        {
            case IE_SCAN_STRUCTURE_TYPE_SINGLE_OCTET :
                sprintf( debugString, "  IE Sin");
                break;
            case IE_SCAN_STRUCTURE_TYPE_DOUBLE_OCTET :
                sprintf( debugString, "  IE Dub");
                break;
            default :
                sprintf( debugString, "  IE Var");
                break;
        }
        
        sprintf( tempString, 
                 " %02X %s : Len %d : Content ", 
                 ieElementType, 
                 IE_GetIdentifierNameByValue( ieElementType, infoElementTypeStrings),
                 ieElementContentValidGivenLength);
        strlcat( debugString, tempString, sizeof(debugString));
        IE_PrintHexString( tempString, ieElementContentPtr, ieElementContentValidGivenLength);
        strlcat( debugString, tempString, sizeof(debugString));
        DEB_INFOELE( "%s\n", debugString);

        switch ( ieElementType)
        {
            case IE_BASIC_SER :
                sprintf( debugString, "    Call Class \"%s\"", 
                         IE_GetIdentifierNameByValue( ieElementContentPtr[0] & CALL_CLASS_MASK, callClassTypeStrings));
                DEB_INFOELE( "%s\n", debugString);
                sprintf( debugString, "    Basic Service Type \"%s\"", 
                        IE_GetIdentifierNameByValue( ieElementContentPtr[0] & BASIC_SERVICE_MASK, basicServiceTypeStrings));
                DEB_INFOELE( "%s\n", debugString);
                break;
            case IE_IWU_TO_IWU :
                break;
            case IE_CODEC_LIST :
                codecIndex = 0;
                while ( IE_CodecList_GetCodecByIndex( codecIndex,
                                                      ieElementPtr,
                                                      ieElementLength,
                                                      &negotiationIndicatorOctet,
                                                      &codecEntryPtr,
                                                      &codecEntryValidGivenLength) == IE_SCAN_OK)
                {
                    sprintf( debugString, "    Codec Entry : %s", IE_GetIdentifierNameByValue( codecEntryPtr->codec_id, codecTypeStrings));
                    DEB_INFOELE( "%s\n", debugString);
                    codecIndex++;
                }
                break;
            case IE_SERVICE_CHANGE_INFO :
                if ( ieElementContentValidGivenLength >= 1)
                {
                    switch ( ieElementContentPtr[0] & IE_SERVICE_CHANGE_INFO_CHANGE_MASK)
                    {
                        case IE_SERVICE_CHANGE_INFO_AUDIO_CODEC_CHANGE :
                            sprintf( debugString, "    Change Info : Audio Codec Change"); 
                            DEB_INFOELE( "%s\n", debugString);
                            break;
                        default :
                            sprintf( debugString, "    Change Info : Other Change 0x%02X", ieElementContentPtr[0] & IE_SERVICE_CHANGE_INFO_CHANGE_MASK); 
                            DEB_INFOELE( "%s\n", debugString);
                            break;
                    }

                    switch ( ieElementContentPtr[0] & IE_SERVICE_CHANGE_INFO_MASTER_SLAVE_MASK)
                    {
                        case IE_SERVICE_CHANGE_INFO_INITIATING_SIDE_IS_MASTER :
                            sprintf( debugString, "    Change Info Master : Initiating Side is Master"); 
                            DEB_INFOELE( "%s\n", debugString);
                            break;
                        case IE_SERVICE_CHANGE_INFO_RECEIVING_SIDE_IS_MASTER :
                            sprintf( debugString, "    Change Info Master : Receiving Side is Master"); 
                            DEB_INFOELE( "%s\n", debugString);
                            break;
                    }
                }
                break;
        }
        ieElementIndex++;
    }

    return returnCode;
}

