/*---------------------------------------------------------------------------*\
 * Modul : avmmsgapi.h created at 03.09.2002 14:40 by MStroh
 *
 * $Id: a_msgapi.h 1.1 2004/09/14 10:45:09Z NPansch Exp $
 *
 * $Log: a_msgapi.h $
 * Revision 1.1  2004/09/14 10:45:09Z  NPansch
 * Initial revision
 * Revision 1.4  2003/03/28 11:44:54Z  MPlein
 * -MP: Schnittstellenänderung AMA
 * Revision 1.1.1.3  2002/12/03 10:06:25Z  mstroh
 * neue Schnitstellendefintion umgesetzt
 * Revision 1.1.1.2  2002/09/27 14:02:10Z  mstroh
 * "i"nvalid
 * Revision 1.1  2002/09/12 09:20:12Z  mstroh
 * Initial revision

    All operating systems support the following AVM_MSG_API operations:

        AMA_PUT_MESSAGE
        AMA_GET_MESSAGE
        AMA_REGISTER
        AMA_RELEASE
        AMA_GET_MANUFACTURER
        AMA_GET_VERSION
        AMA_GET_SERIAL_NUMBER
        AMA_GET_PROFILE

    Depending on the operating system, the following AVM_MSG_API operations may also be available:

        AMA_WAIT_FOR_SIGNAL
\*---------------------------------------------------------------------------*/
#ifndef _avmmsgapi_h_
#define _avmmsgapi_h_

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef void* AMA_HANDLE;
#define AMA_HANDLE_INVALID              0

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef void* AMA_MSG_BUFFER;

/*
**  PUT
*/
/*---------------------------------------------------------------------------*\
    E: Handle:      identifiziert das Interface
    E: nApplId:     ApplId von AMA_REGISTER
    E: Message:     Messagebuffer
    A: !=0:         errcode issued by AVM_MSG_API (cf. CAPI)
    A: ==0:         No error.

    NOTE 1: Message gets invalid on AMA_RELEASE()
    NOTE 2: Message gets invalid on return of AMA_PUT_MESSAGE().
\*---------------------------------------------------------------------------*/
unsigned int AMA_PUT_MESSAGE (AMA_HANDLE        Handle,
                                      unsigned int              nApplId,
                                      AMA_MSG_BUFFER    Message);

/*
**  GET
*/
/*---------------------------------------------------------------------------*\
    E: Handle:      identifiziert das Interface
    E: nApplId:     ApplId von AMA_REGISTER
    E: Message:         Pointer to the memory location where AVM_MSG_API should place
                    the pointer to the retrieved message
    E: pLen:            Pointer to the memory location where AVM_MSG_API should place
                                the length of the retrieved message
    A: !=0:         errcode issued by AVM_MSG_API (cf. CAPI)
    A: ==0:         No error.


    NOTE 1: *Message gets invalid on AMA_RELEASE().
    NOTE 2: *Message is valid until next AMA_GET_MESSAGE().
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_MESSAGE    (AMA_HANDLE     Handle,
                                         unsigned int           nApplId,
                                         AMA_MSG_BUFFER *pMessage,
                                         unsigned int *pLen);

/*
** SONSTIGE
*/
/*---------------------------------------------------------------------------*\
    E: Handle:              identifiziert das Interface
    E: MessageBufferSize:   Size of Message Buffer
    E: maxLogicalConnection:Maximum number of logical connections
    E: maxBDataBlocks:      Number of data blocks available simultaneously
    E: maxBDataLen:         Maximum size of a data block
    E: pApplId:             Pointer to the location where AVM_MSG_API should place
                            the assigned ApplId
    A: !=0:                 errcode issued by AVM_MSG_API (cf. CAPI)
    A: ==0:                 Success
\*---------------------------------------------------------------------------*/
unsigned int AMA_REGISTER   (AMA_HANDLE Handle,
                                     unsigned int       MessageBufferSize,
                                     unsigned int       maxLogicalConnection,
                                     unsigned int       maxBDataBlocks,
                                     unsigned int       maxBDataLen,
                                     unsigned int       *pApplId);

/*---------------------------------------------------------------------------*\
    E: Handle:  identifiziert das Interface
    E: nApplId: ApplId von AMA_REGISTER
    A: !=0:     errcode issued by AVM_MSG_API (cf. CAPI)
    A: ==0:     Success
\*---------------------------------------------------------------------------*/
unsigned int AMA_RELEASE    (AMA_HANDLE Handle,
                                     unsigned int       nApplId);

/*---------------------------------------------------------------------------*\
    E: Handle:     identifiziert das Interface
    E: pSzBuffer:   64-byte buffer passed by the calling App,
\*---------------------------------------------------------------------------*/
void AMA_GET_MANUFACTURER   (AMA_HANDLE Handle,
                                     void               *pSzBuffer, unsigned nLen);

/*---------------------------------------------------------------------------*\
    E: Handle:                  identifiziert das Interface
    E: pAVM_MSG_APIMajor:       Pointer to a DWORD which will receive the AVM_MSG_API major version number: 2
    E: pAVM_MSG_APIMinor:       Pointer to a DWORD which will receive the AVM_MSG_API minor version number: 0
    E: pManufactuererMajor:     Pointer to a DWORD which will receive the manufacturer-specific major number
    E: pManufactuererMinor:     Pointer to a DWORD which will receive the manufacturer-specific minor number
    A: ==0:                     No error, version numbers have been copied.
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_VERSION    (AMA_HANDLE    Handle,
                                         unsigned int          *pAVM_MSG_APIMajor,
                                         unsigned int          *pAVM_MSG_APIMinor,
                                         unsigned int          *pManufactuererMajor,
                                         unsigned int          *pManufactuererMinor);

/*---------------------------------------------------------------------------*\
    E: Handle:     identifiziert das Interface
    E: pSzBuffer:   Pointer to a buffer of 8 bytes (zero-terminated ASCII string of up to seven digits)
    A: ==0:         No error
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_SERIAL_NUMBER  (AMA_HANDLE Handle,
                                             char               *pSzBuffer, unsigned nLen);

/*---------------------------------------------------------------------------*\
    E: Handle:      identifiziert das Interface
    E: pSzBuffer:   Pointer to a buffer of 64 bytes
    A: ==0:         No error
    A: !=0:         errcode issued by AVM_MSG_API (cf. CAPI)
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_PROFILE        (AMA_HANDLE Handle,
                                             void               *pSzBuffer, unsigned nLen);


/*---------------------------------------------------------------------------*\
    -wait for an asynchronous event from AVM_MSG_API-

    E: Handle: identifiziert das Interface
    E: nApplId: ApplId von AMA_REGISTER
    A: ==0:     No error
    A: !=0:     errcode issued by AVM_MSG_API (cf. CAPI)
\*---------------------------------------------------------------------------*/
unsigned int AMA_WAIT_FOR_SIGNAL    (AMA_HANDLE Handle,
                                             unsigned int       nApplId);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif // _avmmsgapi_h_

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
