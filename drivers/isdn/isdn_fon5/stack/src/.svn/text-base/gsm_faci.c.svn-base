/*---------------------------------------------------------------------------*\
    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/gsm_faci.c 1.15 2006/02/16 18:00:26Z strevisany Exp $

    $Id: gsm_faci.c 1.15 2006/02/16 18:00:26Z strevisany Exp $

    $Log: gsm_faci.c $
    Revision 1.15  2006/02/16 18:00:26Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.14  2005/03/02 14:15:01Z  MPlein
    -MP: dss1\d3n_etsi.h nach d3_etsi.h
    Revision 1.13  2004/04/27 12:38:29Z  klinde
    Änderungen für Linux-Umgebung
    Revision 1.12  2001/07/26 13:30:21Z  mbahr
    mbahr: Fix: NetlistRead, NetListChange Index: long -> short
    Revision 1.11  2001/06/19 13:24:26Z  mbahr
    mbahr: Fix: GSM-Netlist Indication
    Revision 1.9  2001/03/16 15:07:30Z  mbahr
    mbahr: neue Faci-Req's/Ind  für Netzliste
    Revision 1.8  2000/07/10 14:22:48Z  HJOrtmann
    - HJO: assert in basetype.h verlagert
    Revision 1.7  2000/03/28 09:09:43Z  MPommerenke
    dtmf.h entfernt
    Revision 1.6  2000/03/27 10:31:52Z  OStoyke
    DFriedel/OStoyke: Linux-Anpassungen (Slash)
    Revision 1.5  1999/06/01 12:43:07Z  HJOrtmann
    - HJO/MaPom: AT_C Unterstüzung
    Revision 1.4  1998/01/07 08:45:00  HJOrtmann
    - MaPom: strcuct durch cstruct ersetzt (wg. @@)
    Revision 1.3  1997/10/24 12:33:50  hjortmann
    - HJO/MaPom: KVP Prüfen auf Ebene1 Bereitschaft
    Revision 1.2  1997/08/27 09:15:53  HJOrtmann
    - HJO/MP: S10 für M1/2 vorbereitet
    Revision 1.1  1997/08/22 13:42:21  HJOrtmann
    Erste Revision
\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include <memory.h>

#include "capi20.h"
#include "err20.h"
#include "utils/lower.h"

#include "queues.h"
#include "d3_data.h"
#include "d3data.h"
#include "d3_cr.h"

#include "cap20.h"
#include "cap20d.h"
#include "cap20b.h"
#include "cip.h"
#include "cap_pro.h"
#include "mem_sub.h"
#include "e1.h"
#include "v42bis.h"
#include "d3_etsi.h"
#include "debug.h"
#include "gsm.h"


#if ! (defined(MOBILE) || defined(AT_C))
#if !defined(__linux__) 
static int MODULE_NOT_USED;
#endif/*--- #if !defined(__linux__) ---*/ 
#else

#if !defined(NDEBUG)
#define DEBUG_GSM_FACI_C
#endif

/*---- #define CHECK_M1_MEM ----*/
extern unsigned char *InFile;
extern unsigned int   InLine;
#define MARK()    InFile = __FILE__; InLine = __LINE__

#if defined(CHECK_M1_MEM)
#define CA_MALLOC(x)        _CA_MALLOC(x, __FILE__, __LINE__);
#define CA_FREE(x)            _CA_FREE(x, __FILE__, __LINE__);
void *_CA_MALLOC(unsigned int, unsigned char *, unsigned int);
void _CA_FREE(void *, unsigned char *, unsigned int);
#endif /*--- #if defined(CHECK_M1_MEM) ---*/

static unsigned int SMS_Flags = GSM_SERVICE_GSM_CALLS;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
__inline void _add_memory(unsigned char *Dest, unsigned char *ptr, unsigned char len) {
	unsigned char *Start = Dest + Dest[0] + 1;
	memcpy(Start, ptr, (unsigned int)len);
	Dest[0] = (unsigned char)(Dest[0] + len);
}

__inline void _add_ulong(unsigned char *Dest, unsigned long l) {
	_add_memory(Dest, (unsigned char *)&l, sizeof(unsigned long));
}

__inline void _add_ushort(unsigned char *Dest, unsigned short s) {
	_add_memory(Dest, (unsigned char *)&s, sizeof(unsigned short));
}

__inline void _add_uchar(unsigned char *Dest, unsigned char c) {
	_add_memory(Dest, &c, sizeof(unsigned char));
}

#define ADD_ULONG(s)      _add_ulong(i.Indication, (unsigned long)s)
#define ADD_USHORT(s)     _add_ushort(i.Indication, (unsigned short)s)
#define ADD_UCHAR(s)      _add_uchar(i.Indication, (unsigned char)s)

#define ADD_STRUCT(s, l)  _add_uchar(i.Indication, (unsigned char)l); _add_memory(i.Indication, s, (unsigned char)l);
#define ADD_CSTRUCT(s)    { unsigned char c = *((unsigned char *)s); \
                            _add_uchar(i.Indication, c); \
			                _add_memory(i.Indication, (unsigned char *)s + 1, c); \
                          }

#define GET_MEMORY(param, w, len) memcpy((unsigned char *)&w, (unsigned char *)param, len); param += (unsigned char)len;

#define GET_ULONG(param, w)  { unsigned long l;  GET_MEMORY(param, l, sizeof(unsigned long));  w = l; }
#define GET_USHORT(param, w) { unsigned short s; GET_MEMORY(param, s, sizeof(unsigned short)); w = s; }
#define GET_UCHAR(param, w)  { unsigned char c;  GET_MEMORY(param, c, sizeof(unsigned char));  w = c; }


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cap20_appl *GetApplWithRegisterMap(unsigned int Map);
static BOOL GSM_RegisterGSMSupport(_cmsg *cmsg, unsigned int *RegisterMask);
BOOL GSM_Facility_Request (_cmsg *cmsg);
extern unsigned int IsHandyDisConnected(void); /*--- in E1 (m1_inter) definiert ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cap20_appl *GetApplWithRegisterMap(unsigned int Map) {
    _cap20_appl      *pAppl;
    __ApplsFirstNext afn[1];

    CA_APPLDATA_FIRST(afn);
    do {
        pAppl = (void *)afn->Buffer;
        assert (pAppl != NULL);
        if (pAppl->inuse) {
            if(pAppl->GSMServiceMask & Map)
            return pAppl;
        }
    } while (CA_APPLDATA_NEXT(afn) != NULL);

    return (_cap20_appl *)0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL GSM_RegisterGSMSupport(_cmsg *cmsg, unsigned int *RegisterMask) {
    unsigned long    Mask;
    _cap20_appl      *pAppl;
    __ApplsFirstNext afn[1];
    unsigned int     ApplCount;

#if defined(DEBUG_GSM_FACI_C)
    CA_PRINTF("GSM_RegisterGSMSupport(RegisterMask=%x)\n", *RegisterMask);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

    CA_APPLDATA_FIRST(afn);
    Mask      = 0;
    ApplCount = 0;
    do {
    pAppl = (void *)afn->Buffer;
    assert (pAppl != NULL);
    if (pAppl->inuse)
        Mask |= pAppl->GSMServiceMask;
        ApplCount++;
    } while (CA_APPLDATA_NEXT(afn) != NULL);

#if defined(DEBUG_GSM_FACI_C)
    CA_PRINTF("used RegisterMask=%x (by other appls)\n", Mask);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

    /*--- hat schon jemand SIEMENS SERVICE registriert ---*/
    if(Mask & GSM_SERVICE_SIEMENS_SERVICE) {
        *RegisterMask = 0;
        return INF_NoError;
    }

    /*--- einige für alle zulassen ---*/
    Mask &= ~(GSM_SERVICE_STATE_IND    | GSM_SERVICE_SUPLEMENTARY);

    /*--- keine andrese Applikation überhaupt zulassen ---*/
    if(ApplCount > 1)
        *RegisterMask &= ~GSM_SERVICE_SIEMENS_SERVICE;

    pAppl = (_cap20_appl *) CA_APPLDATA (cmsg->ApplId);
    if (!pAppl) {
        *RegisterMask = 0;
        return ERR_IllegalApplicationNumber;
    }

    *RegisterMask = pAppl->GSMServiceMask = (GSM_SERVICE_POSSIBLE & *RegisterMask) & ~Mask;

    return INF_NoError;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL GSM_Facility_Request (_cmsg *cmsg) {
    _cap20_appl   *pAppl;
    unsigned int  ParamLen;
    unsigned int  Function;
    unsigned char *Param;
    unsigned int  Handle;
    unsigned int  Info;
    unsigned int  Typ;
    unsigned int  Len;
    unsigned int  Index;
    unsigned int  Baud;
    unsigned int  RegisterMask;
    unsigned char PhoneBook[3];
    unsigned char *Number;
    unsigned char *Text;
    struct _GSMNetListEntry *GSMNetListEntry = NULL;

    static     struct {
        unsigned char Indication[256]; /*----- return value !, für confirm benutzt -----*/
    } i;


    pAppl = (_cap20_appl *) CA_APPLDATA (cmsg->ApplId);
    if (!pAppl) {
        cmsg->Info = ERR_IllegalApplicationNumber;
        return TRUE;
    }

    if ((!FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0]) || (FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0] < sizeof(_cword))) {
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return TRUE;
    }

    Param = FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg);

    GET_UCHAR(Param, ParamLen); /*--- Voraussetzung daß der Parameter nie über 255 Zeichen lang ist ---*/
    GET_USHORT(Param, Function);
    ParamLen -= sizeof(unsigned short);

#if defined(DEBUG_GSM_FACI_C)
    CA_PRINTF("GSM_Facility_Request(Len=%d Function=%x ApplID=%d mask=%X)\n", ParamLen, Function, cmsg->ApplId, pAppl->GSMServiceMask);
    CA_PRINTF("Param(%d bytes)=[", ParamLen);
    for(Index = 0 ; Index < ParamLen ; Index++)
        CA_PRINTF("%X ", ((unsigned char *)Param)[Index]);
    CA_PRINTF("]\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

    i.Indication[0] = 0;
    FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct)&i;

    if((Info = IsHandyDisConnected()) != 0) {
#if defined(DEBUG_GSM_FACI_C)
        CA_PRINTF("no external equipment (Info=%X)\n", Info);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
        ADD_USHORT(Function);
        cmsg->Info = (unsigned short)Info;
        return TRUE;
    }

    switch(Function) {
        case GSM_FACI_SIEMENS_OPEN:
            /*--- Bausrate aus cmsg heausholen ---*/
            GET_ULONG(Param, Baud);
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_SIEMENS_SERVICE) {
                cmsg->Info = (unsigned short)SiemensServiceOpen(cmsg->ApplId, Baud, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_SIEMENS_OPEN);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_SIEMENS_CLOSE:
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_SIEMENS_SERVICE) {
                cmsg->Info = (unsigned short)SiemensServiceClose(cmsg->ApplId, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_SIEMENS_CLOSE);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_SIEMENS_WRITE:
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_SIEMENS_SERVICE) {
                cmsg->Info = (unsigned short)SiemensServiceWrite(cmsg->ApplId, Param, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_SIEMENS_WRITE);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_PIN:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Typ);
            cmsg->Info = (unsigned short)GSM_SendPIN(cmsg->ApplId, Typ, Param);
            ADD_USHORT(GSM_FACI_PIN);
            return TRUE;

        case GSM_FACI_REGISTER_GSM_SUPPORT:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, RegisterMask);
            cmsg->Info = (unsigned short)TestRegisterMask(RegisterMask);
            if(cmsg->Info != INF_NoError) {
                RegisterMask = 0;
            } else {
                cmsg->Info = (unsigned short)GSM_RegisterGSMSupport(cmsg, &RegisterMask);
                if(RegisterMask & GSM_SERVICE_SMS_READ)
                    GSM_InitSMSReceive(cmsg->ApplId, TRUE);
                else
                    GSM_InitSMSReceive(cmsg->ApplId, FALSE);
            }
            ADD_USHORT(GSM_FACI_REGISTER_GSM_SUPPORT);
            ADD_ULONG(RegisterMask);
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSMRegister: return mask=%X\n", RegisterMask);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            return TRUE;

        case GSM_FACI_SEND_SMS:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SMS_SEND) {
                cmsg->Info = (unsigned short)SendSMS(cmsg->ApplId, (_cstruct)Param, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info = 0xFF;
            }
            ADD_USHORT(GSM_FACI_SEND_SMS);
            ADD_USHORT(Info);
            return TRUE;

        case GSM_FACI_RECEIVE_SMS:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Handle);
            /*--- Info (cause) aus cmsg heausholen ---*/
            GET_USHORT(Param, Info);
            if(pAppl->GSMServiceMask & GSM_SERVICE_SMS_READ) {
                cmsg->Info = (unsigned short)ConfirmReceivedSMS(cmsg->ApplId, &Handle, Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_RECEIVE_SMS);
            ADD_ULONG(Handle);
            return TRUE;

        case GSM_FACI_LIST_PHONE_BOOK:
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)ListPhoneBook(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_LIST_PHONE_BOOK);
            return TRUE;

        case GSM_FACI_OPEN_PHONE_BOOK:
            GET_UCHAR(Param, PhoneBook[0]);
            GET_UCHAR(Param, PhoneBook[1]);
            PhoneBook[2] = '\0';
            Handle = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)OpenPhoneBook(cmsg->ApplId, PhoneBook, &Handle);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_OPEN_PHONE_BOOK);
            ADD_ULONG(Handle);
            return TRUE;

        case GSM_FACI_CLOSE_PHONE_BOOK:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Handle);
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)ClosePhoneBook(cmsg->ApplId, &Handle, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info = 0xFF;
            }
            ADD_USHORT(GSM_FACI_CLOSE_PHONE_BOOK);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_READ_PHONE_BOOK:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Handle);
            /*--- Index aus cmsg heausholen ---*/
            GET_ULONG(Param, Index);
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)ReadPhoneBook(cmsg->ApplId, &Handle, &Info, Index);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info = 0xFF;
            }
            ADD_USHORT(GSM_FACI_READ_PHONE_BOOK);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_WRITE_PHONE_BOOK:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Handle);
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                /*--- Index aus cmsg heausholen ---*/
                GET_ULONG(Param, Index);
                /*--- Typ aus cmsg heausholen ---*/
                GET_ULONG(Param, Typ);
                /*--- Number aus cmsg heausholen ---*/
                GET_UCHAR(Param, Len);
                Number = CA_MALLOC(Len + 2);
                memcpy(Number, (unsigned char *)Param, Len);
                Number[Len] = '\0';
                Param += Len;
                /*--- Text aus cmsg heausholen ---*/
                GET_UCHAR(Param, Len);
                Text = CA_MALLOC(Len + 2);
                memcpy(Text, (unsigned char *)Param, Len);
                Text[Len] = '\0';
                Param += Len;
                Info = 0;
                cmsg->Info = (unsigned short)WritePhoneBook(cmsg->ApplId, &Handle, &Info, Index, Number, Typ, Text);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info   = GSM_ERROR_PHONE_BUSY;
                Number = 0;
                Text   = 0;
            }
            ADD_USHORT(GSM_FACI_WRITE_PHONE_BOOK);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            if(Number)
                CA_FREE(Number);
            if(Text)
                CA_FREE(Text);
            return TRUE;

        case GSM_FACI_CLEAR_PHONE_BOOK:
            /*--- Handle aus cmsg heausholen ---*/
            GET_ULONG(Param, Handle);
            /*--- Index aus cmsg heausholen ---*/
            GET_ULONG(Param, Index);
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)ClearPhoneBook(cmsg->ApplId, &Handle, &Info, Index);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info = 0xFF;
            }
            ADD_USHORT(GSM_FACI_CLEAR_PHONE_BOOK);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_DAIL_PHONE_BOOK:
            if(pAppl->GSMServiceMask & GSM_SERVICE_PHONE_BOOK) {
                cmsg->Info = (unsigned short)DailPhoneBook(cmsg->ApplId, Param);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_DAIL_PHONE_BOOK);
            return TRUE;

        case GSM_FACI_CHANGE_CHARGE:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMGebuehrenInfo(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_CHANGE_CHARGE);
            return TRUE;

        case GSM_FACI_RX_LEVEL:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMRxLevel(cmsg->ApplId); /*--- Ebene 1 Function ---*/
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_RX_LEVEL);
            return TRUE;

        case GSM_FACI_BATTERIE_LEVEL:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMBatterieStatus(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_BATTERIE_LEVEL);
            return TRUE;

        case GSM_FACI_HANDY_SERIAL_NUMBER:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMSerial(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_HANDY_SERIAL_NUMBER);
            return TRUE;

        case GSM_FACI_HANDY_VERSION:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMVersion(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_HANDY_VERSION);
            return TRUE;

        case GSM_FACI_HANDY_MODEL:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
            cmsg->Info = (unsigned short)GetGSMModel(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_HANDY_MODEL);
            return TRUE;

        case GSM_FACI_HANDY_MANUFACTURER:
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GetGSMManufacturer(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_HANDY_MANUFACTURER);
            return TRUE;

        case GSM_FACI_HANDY_NETZ_STATUS:
            if(pAppl->GSMServiceMask & GSM_SERVICE_STATE_IND) {
                cmsg->Info = (unsigned short)GetGSMNetzStatus(cmsg->ApplId);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_HANDY_NETZ_STATUS);
            return TRUE;

        case GSM_FACI_AT_COMMAND:
#if defined(DEBUG_GSM_FACI_C)
            Len = *Param;
            CA_PRINTF("GSM_FACI_AT_COMMAND: len=%d at='%s'\n", Len, (unsigned char *)Param + 1);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            if(pAppl->GSMServiceMask & GSM_SERVICE_AT_COMMAND) {
                cmsg->Info = (unsigned short)GSMSendAT(cmsg->ApplId, (_cstruct)Param);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_AT_COMMAND);
            return TRUE;

#if defined(SAPI_1_INFO)
        case GSM_FACI_SAPI_0x01:
            if(pAppl->GSMServiceMask & GSM_SERVICE_AT_COMMAND) {
                cmsg->Info = (unsigned short)GSMSendDebugInfo(cmsg->ApplId, (_cstruct)Param);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_SAPI_0x01);
            return TRUE;
#endif /*--- #if defined(SAPI_1_INFO) ---*/

        case GSM_FACI_NETLIST_OPEN:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("\nGSM_FACI_NETLIST_OPEN");
#endif/*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            Handle = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GSMNetListOpen(cmsg->ApplId, &Handle);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
            }
            ADD_USHORT(GSM_FACI_NETLIST_OPEN);
            ADD_ULONG(Handle);
            return TRUE;

        case GSM_FACI_NETLIST_READ:
            GET_ULONG(Param, Handle);
            GET_USHORT(Param, Index);
            Info = 0;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("\nGSM_FACI_NETLIST_READ: Index=%d", Index);
#endif/*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GSMNetListRead(cmsg->ApplId, &Handle, &Info, &GSMNetListEntry, Index);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info       = 0xFF;
            }
            ADD_USHORT(GSM_FACI_NETLIST_READ);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            if(GSMNetListEntry) {
                ADD_UCHAR(GSMNetListEntry->Status);
                if(GSMNetListEntry->longalpha) {
                    ADD_CSTRUCT(GSMNetListEntry->longalpha);
                    CA_FREE(GSMNetListEntry->longalpha);  /*--- ist von E1 alloc, also freigeben ---*/
                } else {
                    ADD_UCHAR(0);
                }
                if(GSMNetListEntry->shortalpha) {
                    ADD_CSTRUCT(GSMNetListEntry->shortalpha);
                    CA_FREE(GSMNetListEntry->shortalpha);  /*--- ist von E1 alloc, also freigeben ---*/
                } else {
                    ADD_UCHAR(0);
                }
                ADD_ULONG(GSMNetListEntry->numeric);
                CA_FREE((void *)GSMNetListEntry);                    /*--- ist von E1 alloc, also freigeben ---*/
            }else {
                ADD_UCHAR(0);
                ADD_UCHAR(0);
                ADD_UCHAR(0);
                ADD_ULONG(0);
            }

            return TRUE;

        case GSM_FACI_NETLIST_CHANGENET:
            GET_ULONG(Param, Handle);
            GET_USHORT(Param, Index);
            Info = 0;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("\nGSM_FACI_NETLIST_CHANGENET Index=%d", Index);
#endif/*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GSMNetListChangeNet(cmsg->ApplId,  &Handle, &Info, Index);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info       = 0xFF;
            }
            ADD_USHORT(GSM_FACI_NETLIST_CHANGENET);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            return TRUE;

        case GSM_FACI_NETLIST_CLOSE:
            GET_ULONG(Param, Handle);
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("\nGSM_FACI_NETLIST_CLOSE");
#endif/*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            Info = 0;
            if(pAppl->GSMServiceMask & GSM_SERVICE_SUPLEMENTARY) {
                cmsg->Info = (unsigned short)GSMNetListClose(cmsg->ApplId, &Handle, &Info);
            } else {
                cmsg->Info = ERR_FacilitiesNotSupported;
                Info       = 0xFF;
            }
            ADD_USHORT(GSM_FACI_NETLIST_CLOSE);
            ADD_ULONG(Handle);
            ADD_ULONG(Info);
            return TRUE;
            break;

        default:
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            return TRUE;
    }
#if defined(DEBUG_GSM_FACI_C)
    CA_PRINTF("GSM_Facility_Request: Function=%x not supported\n",  Function);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

    cmsg->Info = ERR_FacilitiesNotSupported;
    return TRUE;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL GSMFacilityInd (_cmsg *cmsg, unsigned int Function, unsigned int Param) {

    static     struct {
        unsigned char Indication[256]; /*----- return value ! -----*/
    } i;
    struct _facility_header      *header;
    struct _GSMReceiveSMS        *GSMReceiveSMS;
    struct _GSMSendSMSConfirm    *GSMSendSMSConfirm;
    struct _GSMRxLevelQuality    *GSMRxLevelQuality;
    struct _GSMBatterieLevel     *GSMBatterieLevel;
    struct _GSMHandySerial       *GSMHandySerial;
    struct _GSMHandyVersion      *GSMHandyVersion;
    struct _GSMHandyModel        *GSMHandyModel;
    struct _GSMHandyManufacturer *GSMHandyManufacturer;
    struct _GSMNetzStatus        *GSMNetzStatus;
    struct _GSMATCommand         *GSMATCommand;
    struct _GSMGebuehrenInfo     *GSMGebuehrenInfo;
    struct _GSMPhoneBookCtrl     *GSMPhoneBookCtrl;
    struct _GSMPhoneBookEntry    *GSMPhoneBookEntry;
    struct _GSMError             *GSMError;
    struct _GSMSendPIN           *GSMSendPIN;
    struct _GSMNetListCtrl       *GSMNetListCtrl;
    struct _GSMNetListChange     *GSMNetListChange;

    _cap20_appl                  *pAppl;

    header = (struct _facility_header *)Param;
#if defined(DEBUG_GSM_FACI_C)
    CA_PRINTF("GSMFacilityInd(Function=%d, Param=%x, ApplId=%d)\n", Function, Param, header->ApplID);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

    FACILITY_IND_HEADER(cmsg, header->ApplID, 0, (_cdword)(_cword)(CAPI_INDEX+1));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = GSM_FACILITY_SELECT;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = (_cstruct)&i;

    switch(Function) { /*--- gründe für ind ---*/
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_ERROR:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_ERROR:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            pAppl = GetApplWithRegisterMap(GSM_SERVICE_ERROR);
            i.Indication[0] = 0;
            GSMError = (struct _GSMError *)Param;
            if(!pAppl) { /*--- ignore ---*/
                if(GSMError->Cause != GSM_ERROR_NO_MEMORY)
                    CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("ignore, nobody is watching\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                return FALSE; /*--- ignore, nobody is watching ---*/
            }
            FACILITY_IND_HEADER(cmsg, pAppl->ApplId, 0, (_cdword)(_cword)(CAPI_INDEX+1));
            FACILITY_IND_FACILITYSELECTOR(cmsg) = GSM_FACILITY_SELECT;
            FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = (_cstruct)&i;
            ADD_USHORT(GSM_FACI_ERROR);
            ADD_ULONG(GSMError->Function);
            ADD_ULONG(GSMError->Cause);
            ADD_STRUCT(GSMError->explain, strlen((char *)GSMError->explain));
            if(GSMError->Cause != GSM_ERROR_NO_MEMORY)
                CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;

        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_SIEMENS_READ:
            i.Indication[0] = 0;
            GSMATCommand = (struct _GSMATCommand *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_SIEMENS_READ: ApplId=%d\n", header->ApplID);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_SIEMENS_READ);
            if(GSMATCommand->AT) {
                ADD_CSTRUCT(GSMATCommand->AT);
                CA_FREE(GSMATCommand->AT);                 /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;

        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_RECEIVE_SMS:
            i.Indication[0] = 0;
            GSMReceiveSMS = (struct _GSMReceiveSMS *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_RECEIVE_SMS:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            pAppl = GetApplWithRegisterMap(GSM_SERVICE_SMS_READ);
            if(!pAppl) { /*--- ignore ---*/
                if(GSMReceiveSMS->SMSData)
                    CA_FREE(GSMReceiveSMS->SMSData);    /*--- ist von E1 alloc, also freigeben ---*/
                CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("ignore, nobody is watching\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                return FALSE; /*--- ignore, nobody is watching ---*/
            }
            FACILITY_IND_HEADER(cmsg, pAppl->ApplId, 0, (_cdword)(_cword)(CAPI_INDEX+1));
            FACILITY_IND_FACILITYSELECTOR(cmsg) = GSM_FACILITY_SELECT;
            FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = (_cstruct)&i;
            ADD_USHORT(GSM_FACI_RECEIVE_SMS);
            ADD_ULONG(GSMReceiveSMS->Handle);
            ADD_ULONG(GSMReceiveSMS->Status);
            if(GSMReceiveSMS->SMSData) {
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("ReceiveSMS(%d Bytes, ApplId=%d)\n", *((unsigned char *)GSMReceiveSMS->SMSData), pAppl->ApplId);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                ADD_CSTRUCT(GSMReceiveSMS->SMSData);    /*--- SMS PDU ---*/
                CA_FREE(GSMReceiveSMS->SMSData);        /*--- ist von E1 alloc, also freigeben ---*/
            } else {
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("ReceiveSMS(0 Byte, no pointer, ApplId=%d)\n", pAppl->ApplId);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_PIN:
            i.Indication[0] = 0;
            GSMSendPIN = (struct _GSMSendPIN *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_PIN:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_PIN);
            ADD_USHORT(GSMSendPIN->Info);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_SEND_SMS:
            i.Indication[0] = 0;
            GSMSendSMSConfirm = (struct _GSMSendSMSConfirm *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_SEND_SMS: Handle=%d Source=%d Reason=%d\n",
                GSMSendSMSConfirm->Handle, GSMSendSMSConfirm->Source, GSMSendSMSConfirm->Reason);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_SEND_SMS);
            ADD_ULONG(GSMSendSMSConfirm->Handle); /*--- Message ID ---*/
            ADD_USHORT(GSMSendSMSConfirm->Source);
            ADD_USHORT(GSMSendSMSConfirm->Reason);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_LIST_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookCtrl = (struct _GSMPhoneBookCtrl *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_LIST_PHONE_BOOK:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_LIST_PHONE_BOOK);
            ADD_USHORT(GSMPhoneBookCtrl->Info);
            if(GSMPhoneBookCtrl->List) {
                ADD_CSTRUCT(GSMPhoneBookCtrl->List);
                CA_FREE(GSMPhoneBookCtrl->List);
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_OPEN_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookCtrl = (struct _GSMPhoneBookCtrl *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_OPEN_PHONE_BOOK:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_OPEN_PHONE_BOOK);
            ADD_ULONG(GSMPhoneBookCtrl->Handle);
            ADD_USHORT(GSMPhoneBookCtrl->Info);
            ADD_USHORT(GSMPhoneBookCtrl->Anzahl);
            ADD_USHORT(GSMPhoneBookCtrl->MaxTelefonLength);
            ADD_USHORT(GSMPhoneBookCtrl->MaxNameLength);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_CLOSE_PHONE_BOOK:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_CLOSE_PHONE_BOOK: ignore\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            return FALSE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_READ_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookEntry = (struct _GSMPhoneBookEntry *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_READ_PHONE_BOOK: Info=%d Index=%d Handle=%d\n",
                GSMPhoneBookEntry->Info, GSMPhoneBookEntry->Index, GSMPhoneBookEntry->Handle);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_READ_PHONE_BOOK);
            ADD_ULONG(GSMPhoneBookEntry->Handle);
            ADD_USHORT(GSMPhoneBookEntry->Info);
            ADD_ULONG(GSMPhoneBookEntry->Index);
            ADD_ULONG(GSMPhoneBookEntry->Typ);
            if(GSMPhoneBookEntry->Number) {
                ADD_CSTRUCT(GSMPhoneBookEntry->Number);
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("GSM_FACI_READ_PHONE_BOOK: Nummer='%s' len=%d\n", GSMPhoneBookEntry->Number + 1, GSMPhoneBookEntry->Number[0]);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                CA_FREE(GSMPhoneBookEntry->Number);
            } else {
                ADD_UCHAR(0);
            }
            if(GSMPhoneBookEntry->Text) {
                ADD_CSTRUCT(GSMPhoneBookEntry->Text);
#if defined(DEBUG_GSM_FACI_C)
                CA_PRINTF("GSM_FACI_READ_PHONE_BOOK: Name='%s' len=%d\n", GSMPhoneBookEntry->Text + 1, GSMPhoneBookEntry->Text[0]);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
                CA_FREE(GSMPhoneBookEntry->Text);
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_WRITE_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookCtrl = (struct _GSMPhoneBookCtrl *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_WRITE_PHONE_BOOK:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_WRITE_PHONE_BOOK);
            ADD_ULONG(GSMPhoneBookCtrl->Handle);
            ADD_ULONG(GSMPhoneBookCtrl->Info);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_CLEAR_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookCtrl = (struct _GSMPhoneBookCtrl *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_CLEAR_PHONE_BOOK:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_CLEAR_PHONE_BOOK);
            ADD_ULONG(GSMPhoneBookCtrl->Handle);
            ADD_ULONG(GSMPhoneBookCtrl->Info);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_DAIL_PHONE_BOOK:
            i.Indication[0] = 0;
            GSMPhoneBookCtrl = (struct _GSMPhoneBookCtrl *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_DAIL_PHONE_BOOK:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_DAIL_PHONE_BOOK);
            ADD_ULONG(GSMPhoneBookCtrl->Info);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_CHANGE_CHARGE:
            GSMGebuehrenInfo = (struct _GSMGebuehrenInfo *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_CHANGE_CHARGE: Info=%X\n", GSMGebuehrenInfo->Info);
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_CHANGE_CHARGE);
            ADD_USHORT((unsigned short)(GSMGebuehrenInfo->Info & 0xFF));
            ADD_UCHAR((unsigned char)GSMGebuehrenInfo->charging_info_change.PUCT[0]);
            ADD_UCHAR((unsigned char)GSMGebuehrenInfo->charging_info_change.PUCT[1]);
            ADD_UCHAR((unsigned char)GSMGebuehrenInfo->charging_info_change.PUCT[2]);
            ADD_UCHAR((unsigned char)GSMGebuehrenInfo->charging_info_change.PUCT[3]);
            ADD_UCHAR((unsigned char)GSMGebuehrenInfo->charging_info_change.PUCT[4]);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.UnitsPerInterval);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.SecondsPerInterval);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.ScalingFactor);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.UnitIncrement);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.UnitsPerDataInterval);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.SegmentsDataPerInterval);
            ADD_USHORT((unsigned short)GSMGebuehrenInfo->charging_info_change.u.GSM224.InitialSecondsInterval);
            ADD_ULONG((unsigned long)GSMGebuehrenInfo->charging_info_change.ACM);
            ADD_ULONG((unsigned long)GSMGebuehrenInfo->charging_info_change.ACMmax);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_RX_LEVEL:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_RX_LEVEL:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMRxLevelQuality = (struct _GSMRxLevelQuality *)Param;
            ADD_USHORT(GSM_FACI_RX_LEVEL);
            ADD_UCHAR(GSMRxLevelQuality->RxLevel);
            ADD_UCHAR(GSMRxLevelQuality->RxQuality);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_BATTERIE_LEVEL:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_BATTERIE_LEVEL:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMBatterieLevel = (struct _GSMBatterieLevel *)Param;
            ADD_USHORT(GSM_FACI_BATTERIE_LEVEL);
            ADD_UCHAR(GSMBatterieLevel->Status);
            ADD_UCHAR(GSMBatterieLevel->Prozent);
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_HANDY_SERIAL_NUMBER:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_HANDY_SERIAL_NUMBER:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMHandySerial = (struct _GSMHandySerial *)Param;
            ADD_USHORT(GSM_FACI_HANDY_SERIAL_NUMBER);
            ADD_USHORT(GSMHandySerial->Info);
            if(GSMHandySerial->Serial) {
                ADD_CSTRUCT(GSMHandySerial->Serial);
                CA_FREE(GSMHandySerial->Serial);        /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_HANDY_VERSION:
            i.Indication[0] = 0;
            GSMHandyVersion = (struct _GSMHandyVersion *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_HANDY_VERSION: Info=%d Version=%s\n",
                GSMHandyVersion->Info,
                GSMHandyVersion->Version[0] == 0 ? "no version" : (char *)GSMHandyVersion->Version + 1
            );
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_HANDY_VERSION);
            ADD_USHORT(GSMHandyVersion->Info);
            if(GSMHandyVersion->Version) {
                ADD_CSTRUCT(GSMHandyVersion->Version);
                CA_FREE(GSMHandyVersion->Version);      /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_HANDY_MODEL:
            i.Indication[0] = 0;
            GSMHandyModel = (struct _GSMHandyModel *)Param;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_HANDY_MODEL: Info=%d Model=%s\n",
                GSMHandyModel->Info,
                GSMHandyModel->Model[0] == 0 ? "no model" : (char *)GSMHandyModel->Model + 1
            );
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_HANDY_MODEL);
            ADD_USHORT(GSMHandyModel->Info);
            if(GSMHandyModel->Model) {
                ADD_CSTRUCT(GSMHandyModel->Model);
                CA_FREE(GSMHandyModel->Model);      /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_HANDY_MANUFACTURER:
            i.Indication[0] = 0;
            GSMHandyManufacturer = (struct _GSMHandyManufacturer *)Param;
#if defined(DEBUG_GSM_FACI_C)  && 0
            CA_PRINTF("GSM_FACI_HANDY_MANUFACTURER: Info=%d Manufacturer=%s",
                GSMHandyManufacturer->Info,
                GSMHandyManufacturer->Manufacturer[0] == 0 ? "no manufacturer" : GSMHandyManufacturer->Manufacturer + 1
            );
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            ADD_USHORT(GSM_FACI_HANDY_MANUFACTURER);
            ADD_USHORT(GSMHandyManufacturer->Info);
            if(GSMHandyManufacturer->Manufacturer) {
                ADD_CSTRUCT(GSMHandyManufacturer->Manufacturer);
                CA_FREE(GSMHandyManufacturer->Manufacturer); /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_HANDY_NETZ_STATUS:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_HANDY_NETZ_STATUS:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMNetzStatus = (struct _GSMNetzStatus *)Param;
            ADD_USHORT(GSM_FACI_HANDY_NETZ_STATUS);
            ADD_UCHAR(GSMNetzStatus->Status);
            ADD_USHORT(*((unsigned short *)GSMNetzStatus->Location));
            ADD_USHORT(*((unsigned short *)GSMNetzStatus->CellID));
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_AT_COMMAND:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_AT_COMMAND:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMATCommand = (struct _GSMATCommand *)Param;
            ADD_USHORT(GSM_FACI_AT_COMMAND);
            if(GSMATCommand->AT) {
                ADD_CSTRUCT(GSMATCommand->AT);
                CA_FREE(GSMATCommand->AT);                 /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
#if defined(SAPI_1_INFO)
        case GSM_FACI_SAPI_0x01:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_SAPI_0x01:\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            i.Indication[0] = 0;
            GSMSAPI0x01 = (struct _GSMSAPI0x01 *)Param;
            ADD_USHORT(GSM_FACI_SAPI_0x01);
            if(GSMSAPI0x01->DebugData) {
                ADD_CSTRUCT(GSMSAPI0x01->DebugData);
                CA_FREE(GSMSAPI0x01->DebugData);         /*--- ist von E1 alloc, also freigeben ---*/
            } else {
                ADD_UCHAR(0);
            }
            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;
#endif /*--- #if defined(SAPI_1_INFO) ---*/
        /*---------------------------------------------------------------------------*\
        \*---------------------------------------------------------------------------*/
        case GSM_FACI_NETLIST_OPEN:
            i.Indication[0] = 0;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_NETLIST_OPEN\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/

            GSMNetListCtrl = (struct _GSMNetListCtrl *)Param;
            ADD_USHORT(GSM_FACI_NETLIST_OPEN);
            ADD_ULONG(GSMNetListCtrl->Handle);
            ADD_USHORT(GSMNetListCtrl->Anzahl);

            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;

        case GSM_FACI_NETLIST_READ:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_NETLIST_READ ignore\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            return FALSE;


        case GSM_FACI_NETLIST_CHANGENET:
            i.Indication[0] = 0;
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_NETLIST_CHANGENET\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            GSMNetListChange = (struct _GSMNetListChange *)Param;
            ADD_USHORT(GSM_FACI_NETLIST_CHANGENET);
            ADD_ULONG(GSMNetListChange->Handle);
            ADD_UCHAR(GSMNetListChange->Status);

            CA_FREE((void *)Param);                    /*--- ist von E1 alloc, also freigeben ---*/
            return TRUE;

        case GSM_FACI_NETLIST_CLOSE:
#if defined(DEBUG_GSM_FACI_C)
            CA_PRINTF("GSM_FACI_NETLIST_CLOSE ignore\n");
#endif /*--- #if defined(DEBUG_GSM_FACI_C) ---*/
            return FALSE;
    }
    return FALSE;
}

#endif/*--- #if defined(MOBILE) || defined(AT_C) ---*/
