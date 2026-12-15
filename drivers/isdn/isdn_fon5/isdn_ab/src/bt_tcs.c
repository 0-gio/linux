/*----------------------------------------------------------------------------*\
    $Id: bt_tcs.c 1.26 2005/03/04 10:19:26Z ugillieron Exp $

    $Log: bt_tcs.c $
    Revision 1.26  2005/03/04 10:19:26Z  ugillieron
    Revision 1.25  2005/03/02 10:47:25Z  ugillieron
    Revision 1.24  2005/02/11 14:52:47Z  ugillieron
    Revision 1.23  2005/02/11 14:22:35Z  ugillieron
    Revision 1.22  2004/02/13 15:35:58Z  ugillieron
    Time & Date fuer Bluetooth durchschleifen
    Revision 1.21  2004/01/29 11:29:26Z  ugillieron
    Revision 1.20  2003/11/20 11:01:57Z  strevisany
    Revision 1.19  2003/11/05 09:42:00Z  strevisany
    Revision 1.18  2003/03/06 12:46:58Z  strevisany
    Revision 1.17  2003/02/26 14:31:21Z  ugillieron
    Revision 1.16  2003/02/26 13:54:08Z  strevisany
    
    Revision 1.15  2002/11/25 14:51:58Z  strevisany
    Revision 1.14  2002/11/06 14:32:19Z  strevisany
    Revision 1.13  2002/11/06 12:45:23Z  strevisany
    Revision 1.12  2002/11/05 16:51:40Z  strevisany
    Revision 1.11  2002/11/04 14:00:14Z  strevisany
    Revision 1.10  2002/10/30 12:51:48Z  strevisany
    Revision 1.9  2002/10/29 10:01:21Z  strevisany
    Revision 1.8  2002/10/28 13:38:00Z  strevisany
    Revision 1.7  2002/10/25 13:45:57Z  strevisany
    Revision 1.6  2002/10/22 10:38:34Z  strevisany
    Revision 1.5  2002/10/21 14:41:18Z  strevisany
    Revision 1.4  2002/10/21 14:11:40Z  strevisany
    Revision 1.3  2002/10/21 11:17:49Z  strevisany
    Revision 1.2  2002/10/21 11:12:59Z  strevisany
    Revision 1.1  2002/10/17 08:07:32Z  strevisany
    Initial revision

\*----------------------------------------------------------------------------*/

#include "string.h"
#include "debug.h"
#include "assert.h"
#include "nucleus.h"
#include "system.h"
#include "bt_tcs.h"
#include "bt_telefon_if.h"
/*--- #include "hs_init.h" ---*/

#include "ab_cpu.h"
#include "capidef.h"
#include "analogab.h"

#define ERR DEBUG_LEVEL_ERROR 
#define WARN DEBUG_LEVEL_WARNING 
#define INFO DEBUG_LEVEL_INFO 
#define TRC DEBUG_LEVEL_TRACE 
#define DEB(a,b) D_PRINTF_TELEFON(DEBUG_SUBID_TELEFON_BTTCS, a, b); D_PRINTF_TELEFON(DEBUG_SUBID_TELEFON_BTTCS, a, ("\n\r"))

#if defined(BT_ACCESS)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define max_BT_Dialbuffer 32 /* 2^x */
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef enum _ConnState {
    BT_TCS_Disconnected,
    BT_TCS_Ring,
    BT_TCS_ConnectPending,
    BT_TCS_Connected
} ConnState;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct BT_Telefon_IF_S {
    struct BT_Telefon_Telefon_Callback *BT_IF_CB; 
    unsigned int                        BT_IF_Handle; 
    unsigned char                       BD_Address[6];
    unsigned char                      *Device_Name;
    unsigned char                       Dial_Nr[max_BT_Dialbuffer];
    unsigned int                        In_Nr;
    unsigned int                        Out_Nr;
    ConnState                           State;
    BT_Telefon_Tone_t                   BT_Tone;
    int                                 RxTimeSlot;
    int                                 TxTimeSlot;
    int                                 UsedSlot; 
    unsigned int                        Registered;
} BT_Telefon_IF[TEL_IF_MAX_BT_SLOTS];

/*-------------------------------------------------------------------------------------*\
{
    BT_Telefon_IF_Ring_t                BT_Telefon_IF_Ring;
    BT_Telefon_IF_Set_Timeslot_t        BT_Telefon_IF_Set_Timeslot;
    BT_Telefon_IF_Set_Tone_t            BT_Telefon_IF_Set_Tone;
    BT_Telefon_IF_Connected_t           BT_Telefon_IF_Connected;
    BT_Telefon_IF_Disconnected_t        BT_Telefon_IF_Disconnected;
}
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Init(void) {
    static unsigned int InitDone;
    unsigned int i; 
    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        BT_Telefon_IF[i].Out_Nr = 0;
        BT_Telefon_IF[i].In_Nr = 0;
        BT_Telefon_IF[i].BT_Tone = BT_Telefon_INTERNAL_OFF_TONE;
        BT_Telefon_IF[i].State = BT_TCS_Disconnected;
        if (InitDone == FALSE) {
            memset((void *)BT_Telefon_IF[i].BD_Address, 0, 6);
            BT_Telefon_IF[i].UsedSlot = -1;
            BT_Telefon_IF[i].Registered = FALSE;
        }
        if ((unsigned int)(BT_Telefon_IF[i].UsedSlot) < (unsigned int)maxSlots) {
            BT_Telefon_IF[i].RxTimeSlot = OFFTIMESLOT;
            BT_Telefon_IF[i].TxTimeSlot = (-128 + (int)BT_IOM_OFFSET + BT_Telefon_IF[i].UsedSlot);
            StateSL_Analog[BT_Telefon_IF[i].UsedSlot] = BT_CODEC_ONHOOK;
        }
    }
    InitDone = TRUE;
#ifdef ENABLE_HEADSET
    HsInitInit();
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int BT_Telefon_Register(unsigned int IF_Handle, unsigned int BtSlot, struct BT_Telefon_Telefon_Callback* Callback,
    unsigned char *BD_Address, unsigned char *Device_Name) {
    unsigned int i; 
    int Slotindex;

        for (i=0; i < TEL_IF_MAX_BT_SLOTS; i++) {
        DEB (TRC, ("Register, Slot %u", i));
        if (BT_Telefon_IF[i].Registered == FALSE) {
            DEB (TRC, ("Register, Slot %u not registered", i));
            if (!memcmp((void *)BT_Telefon_IF[i].BD_Address, (void *)BD_Address, 6)) {
                Slotindex = BT_Telefon_IF[i].UsedSlot;
                goto FreeEntry;
            } else if (BT_Telefon_IF[i].UsedSlot == -1) {
                for (Slotindex = 0; Slotindex < maxSlots; Slotindex++) {
                    if (StateSL_Analog[Slotindex] & NOSLIC) {
FreeEntry:
                        if (Callback != NULL) { /* Test only!!! */
                            BT_Telefon_IF[i].BT_IF_CB = Callback;
                            BT_Telefon_IF[i].BT_IF_Handle = IF_Handle;
                            memcpy((void *)BT_Telefon_IF[i].BD_Address, (void *)BD_Address, 6);
                            BT_Telefon_IF[i].Device_Name = Device_Name;
                            BT_Telefon_IF[i].In_Nr = 0;
                            BT_Telefon_IF[i].Out_Nr = 0;
                            BT_Telefon_IF[i].BT_Tone = BT_Telefon_INTERNAL_OFF_TONE;
                            BT_Telefon_IF[i].State = BT_TCS_Disconnected;
                            BT_Telefon_IF[i].RxTimeSlot = OFFTIMESLOT;
                            BT_Telefon_IF[i].TxTimeSlot = (-128 + (int)BT_IOM_OFFSET + Slotindex);
                            BT_Telefon_IF[i].UsedSlot = Slotindex;
                            BT_Telefon_IF[i].Registered = TRUE;
                            StateSL_Analog[Slotindex] = BT_CODEC_ONHOOK;
                        }
                        return i;
                    } else {
                        DEB (TRC, ("Register, Slotindex %u slic (%x)", Slotindex,
                          StateSL_Analog[Slotindex]));
                    }
                }
            } else {
                DEB (TRC, ("Register, Slot %u used slot", i));
            }
        }
    }
    if (BtSlot != -1) {
        if (BtSlot < TEL_IF_MAX_BT_SLOTS) {
            i = BtSlot;
            if (!BT_Telefon_IF[i].Registered) {
                if (BT_Telefon_IF[i].UsedSlot != -1) {
                    Slotindex = BT_Telefon_IF[i].UsedSlot;
                    goto FreeEntry;
                }
            }
        }
    }
    return INVALID_REGISTER_HANDLE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Release(unsigned int Handle) {
    if (Handle < TEL_IF_MAX_BT_SLOTS) {
        BT_Telefon_IF[Handle].Registered = FALSE;
        BT_Telefon_Disconnect(Handle, 0x3490);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Dial(unsigned int Handle,
                     unsigned char *CalledNumber,
                     unsigned char *CallingNumber) {

    if (Handle < TEL_IF_MAX_BT_SLOTS) {
        int Slotindex = BT_Telefon_IF[Handle].UsedSlot;
        unsigned int i;
        StateSL_Analog[Slotindex] = BT_CODEC_OFFHOOK;
        i = *CalledNumber;
        CalledNumber += 2;
        while (i) { 
            i--;
            if (((BT_Telefon_IF[Handle].In_Nr + 1) & (max_BT_Dialbuffer-1)) != BT_Telefon_IF[Handle].Out_Nr) {
                BT_Telefon_IF[Handle].Dial_Nr[BT_Telefon_IF[Handle].In_Nr] = *CalledNumber++;
                BT_Telefon_IF[Handle].In_Nr = (BT_Telefon_IF[Handle].In_Nr + 1) & (max_BT_Dialbuffer-1);
            } else {
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_DTMF(unsigned int Handle, unsigned char Digit) {
    if (Handle < TEL_IF_MAX_BT_SLOTS) {
        switch (Digit) {
        default:
            return;
        case BT_Telefon_DIGIT_FLASH:
        case 'f': /* Olympia Telefon */
            break;
        case '*':
            break;
        case '#':
            break;
        case '0':
            break;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            break;
        }
        if (((BT_Telefon_IF[Handle].In_Nr + 1) & (max_BT_Dialbuffer-1)) != BT_Telefon_IF[Handle].Out_Nr) {
            BT_Telefon_IF[Handle].Dial_Nr[BT_Telefon_IF[Handle].In_Nr] = Digit;
            BT_Telefon_IF[Handle].In_Nr = (BT_Telefon_IF[Handle].In_Nr + 1) & (max_BT_Dialbuffer-1);
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Accept(unsigned int Handle, BT_Telefon_AcceptStatus_t Status) {
    if (Handle < TEL_IF_MAX_BT_SLOTS) {
        switch (Status) {
        case BT_Telefon_CallReject:
            BT_Telefon_Disconnect(Handle, 0x3490 /*Normal Call clearing*/);
            break;
        case BT_Telefon_CallAlerting:
            break;
        case BT_Telefon_CallAccept:
            StateSL_Analog[BT_Telefon_IF[Handle].UsedSlot] = BT_CODEC_OFFHOOK;
            break;
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Disconnect(unsigned int Handle, unsigned int Reason) {
    if (Handle < TEL_IF_MAX_BT_SLOTS) {
        int Slotindex = BT_Telefon_IF[Handle].UsedSlot;
        RingFaktor_Analog[Slotindex] = 0;
        if ((StateSL_Analog[Slotindex] == BT_CODEC_OFFHOOK) && (BT_Telefon_IF[Handle].State == BT_TCS_Disconnected)) {
            /*--- Sonderfall bei ganz schnellem disconnect nach Dial, 2. Disconect kann später noch nach kommen ---*/
            NU_Sleep(2); /* a/b Part Zeit geben, auf das OFFHOOK zu reagieren */
        }
        StateSL_Analog[Slotindex] = BT_CODEC_ONHOOK;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char BT_Telefon_GetDTMF(char Slotindex) {

    unsigned int i; 
    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        if (BT_Telefon_IF[i].UsedSlot != Slotindex) continue;
        if (BT_Telefon_IF[i].In_Nr != BT_Telefon_IF[i].Out_Nr) {
            int Digit;
            Digit = BT_Telefon_IF[i].Dial_Nr[BT_Telefon_IF[i].Out_Nr];
            BT_Telefon_IF[i].Out_Nr = (BT_Telefon_IF[i].Out_Nr + 1) & (max_BT_Dialbuffer-1);
            switch (Digit) {
            default:
                return 0;
            case BT_Telefon_DIGIT_FLASH:
            case 'f': /* Olympia Telefon */
                return -1;
            case '*':
                Digit = 11;
                break;
            case '#':
                Digit = 12;
                break;
            case '0':
                Digit = 10;
                break;
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                Digit = Digit - '0';
                break;
            }
            return (char)Digit;
        }
    }
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_AdjustNumber(unsigned char *CalledPartyNumber, unsigned char *CallingPartyNumber, unsigned char *Number, unsigned char Slotindex) 
{
    CalledPartyNumber[0] = 2;
    CalledPartyNumber[1] = 0x80;
    CalledPartyNumber[2] = '1' + Slotindex; 
    CalledPartyNumber[3] = 0;

    CallingPartyNumber[0] = 2;
    CallingPartyNumber[1] = 0;
    strncpy((char *)&CallingPartyNumber[3], (char *)Number, 31);
    CallingPartyNumber[3+31] = 0;
    if (Number[0] == 'D') {
        CallingPartyNumber[2] = 0xC0; /* Number n/a */
    } else  if (Number[0] == 'Z') {
        CallingPartyNumber[2] = 0xA0; /* Number presentation restricted */
    } else {
        CallingPartyNumber[0] += strlen((char *)&CallingPartyNumber[3]);
        CallingPartyNumber[2] = 0x80;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Ring(char Slotindex, unsigned char Faktor, unsigned char *Number, unsigned char *TimeDate) {

    unsigned int i; 
    unsigned char CalledPartyNumber[4];
    unsigned char CallingPartyNumber[32 + 3];

    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        if (BT_Telefon_IF[i].UsedSlot != Slotindex) continue;

        if (Faktor) {
            if (BT_Telefon_IF[i].Registered == FALSE) {
                if (BT_Telefon_IF[i].State == BT_TCS_Disconnected) {
                    /* we want only one new entry in the call log */
                    BT_Telefon_IF[i].State = BT_TCS_Ring;
                    BT_Telefon_AdjustNumber (CalledPartyNumber, CallingPartyNumber,
                      Number, Slotindex);
                    /* support call log list for olympia handset */
                    BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Ring(0xffffffff,
                        (BT_Telefon_RingCallType_t)((Faktor == 1) ? BT_Telefon_EXTERNAL_CALL : 
                        (Faktor == 2) ? BT_Telefon_INTERNAL_CALL :
                        BT_Telefon_2ND_EXTERNAL_CALL), CalledPartyNumber, 
                        CallingPartyNumber, TimeDate ? TimeDate : (unsigned char *)"");
                }
                RingFaktor_Analog[Slotindex] = 0;
                break;
            }
            if ((BT_Telefon_IF[i].State == BT_TCS_Disconnected) || 
                ((BT_Telefon_IF[i].State == BT_TCS_Connected) && (Faktor == 3)) ) {
                BT_Telefon_AdjustNumber (CalledPartyNumber, CallingPartyNumber,
                    Number, Slotindex);
                if (Faktor != 3) BT_Telefon_IF[i].State = BT_TCS_Ring;
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Ring(BT_Telefon_IF[i].BT_IF_Handle,
                                                              (BT_Telefon_RingCallType_t)(
                                                               (Faktor == 1) ? BT_Telefon_EXTERNAL_CALL : 
                                                               (Faktor == 2) ? BT_Telefon_INTERNAL_CALL :
                                                                               BT_Telefon_2ND_EXTERNAL_CALL
                                                                                          ),
                                                              CalledPartyNumber, CallingPartyNumber, TimeDate ? TimeDate : (unsigned char *)"");
            }
        } else /* if (BT_Telefon_IF[i].State != BT_TCS_Disconnected) */ { /*--- machen wir sicherheitshalber immer! ---*/
            BT_Telefon_IF[i].State = BT_TCS_Disconnected;
            BT_Telefon_IF[i].In_Nr = 0;
            BT_Telefon_IF[i].Out_Nr = 0;
            BT_Telefon_IF[i].RxTimeSlot = OFFTIMESLOT;
            BT_Telefon_IF[i].TxTimeSlot = (-128 + (int)BT_IOM_OFFSET + BT_Telefon_IF[i].UsedSlot);
            if (BT_Telefon_IF[i].Registered) {
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Disconnected(BT_Telefon_IF[i].BT_IF_Handle,
                                                                      0x3490 /*Normal Call clearing*/);
            }
        }
        break;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_SetTimeSlot(char Slotindex, char RxTimeSlot, char TxTimeSlot) {
    unsigned int i; 
    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        if (BT_Telefon_IF[i].UsedSlot != Slotindex) continue;
        if (BT_Telefon_IF[i].Registered) {
            if (RxTimeSlot != -1) {
                BT_Telefon_IF[i].RxTimeSlot = (RxTimeSlot < 0) ? RxTimeSlot + (int)BT_IOM_OFFSET
                                                               : RxTimeSlot; 
            }
            if (TxTimeSlot != -1) {
                BT_Telefon_IF[i].TxTimeSlot = (TxTimeSlot < 0) ? TxTimeSlot + (int)BT_IOM_OFFSET
                                                               : TxTimeSlot; 

            }
            switch (BT_Telefon_IF[i].State) {
            case BT_TCS_Ring:
                break;
            case BT_TCS_Disconnected:
                if ((TxTimeSlot == -1) || (BT_Telefon_IF[i].RxTimeSlot == OFFTIMESLOT)) break;
                BT_Telefon_IF[i].State = BT_TCS_ConnectPending;
            case BT_TCS_ConnectPending:
            case BT_TCS_Connected:
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Set_Timeslot(BT_Telefon_IF[i].BT_IF_Handle, 
                                                                      BT_Telefon_IF[i].RxTimeSlot,
                                                                      BT_Telefon_IF[i].TxTimeSlot);
                break;
            }
        }
        break;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Connected(char Slotindex) {
    unsigned int i; 
    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        if (BT_Telefon_IF[i].UsedSlot != Slotindex) continue;
        if (BT_Telefon_IF[i].Registered) {
            switch (BT_Telefon_IF[i].State) {
            case BT_TCS_Disconnected:
            case BT_TCS_Ring:
                BT_Telefon_IF[i].State = BT_TCS_ConnectPending;
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Set_Timeslot(BT_Telefon_IF[i].BT_IF_Handle, 
                                                                      BT_Telefon_IF[i].RxTimeSlot,
                                                                      BT_Telefon_IF[i].TxTimeSlot);
            case BT_TCS_ConnectPending:
                BT_Telefon_IF[i].State = BT_TCS_Connected;
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Connected(BT_Telefon_IF[i].BT_IF_Handle);
            case BT_TCS_Connected:
                break;
            }
        }
        break;
    }
 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void BT_Telefon_Set_Tone(char Slotindex, unsigned int Tone) {
    unsigned int i; 
    for (i=0; i<TEL_IF_MAX_BT_SLOTS; i++) {
        if (BT_Telefon_IF[i].UsedSlot != Slotindex) continue;
        if (BT_Telefon_IF[i].Registered) {
            BT_Telefon_Tone_t BT_Tone;
            if ((Tone & (CODEC_TGLOOP | CODEC_TG1ON)) == (CODEC_TGLOOP | CODEC_TG1ON)) {
                BT_Tone = BT_Telefon_EXTERNAL_TONE_450HZ;
                if (BT_Telefon_IF[i].State == BT_TCS_Ring) {
                    BT_Telefon_IF[i].State = BT_TCS_ConnectPending;
                    BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Set_Timeslot(BT_Telefon_IF[i].BT_IF_Handle, 
                                                                          BT_Telefon_IF[i].RxTimeSlot,
                                                                          BT_Telefon_IF[i].TxTimeSlot);
                }
            } else {
                switch (Tone) {
                case CODEC_TG1ON:
                    BT_Tone = BT_Telefon_INTERNAL_TONE_450HZ;
                    break;
                case CODEC_TG2ON:
                    BT_Tone = BT_Telefon_INTERNAL_TONE_425HZ;
                    break;
                case CODEC_TG1ON_TG2ON:
                    BT_Tone = BT_Telefon_INTERNAL_TONE_425HZ_450HZ;
                    break;
                default:
                    BT_Tone = BT_Telefon_INTERNAL_OFF_TONE;
                    break;
                }
                if ((BT_Telefon_IF[i].State == BT_TCS_Disconnected) &&
                    (BT_Telefon_IF[i].BT_Tone != BT_Telefon_INTERNAL_OFF_TONE)) {
                    BT_Telefon_IF[i].State = BT_TCS_ConnectPending;
                    BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Set_Timeslot(BT_Telefon_IF[i].BT_IF_Handle, 
                                                                          BT_Telefon_IF[i].RxTimeSlot,
                                                                          BT_Telefon_IF[i].TxTimeSlot);
                }
            }
            if (BT_Telefon_IF[i].BT_Tone != BT_Tone) {
                BT_Telefon_IF[i].BT_Tone = BT_Tone;
                BT_Telefon_IF[i].BT_IF_CB->BT_Telefon_IF_Set_Tone(BT_Telefon_IF[i].BT_IF_Handle, BT_Tone);
            }
        }
        break;
    }
 
}

#endif /*--- #if defined(BT_ACCESS) ---*/

