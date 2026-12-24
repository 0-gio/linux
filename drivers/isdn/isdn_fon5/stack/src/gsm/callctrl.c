/*-------------------------------------------------------------------------*\

    $Id: callctrl.c 1.7 1999/03/02 13:02:17Z HJOrtmann Exp $

    $Log: callctrl.c $
    Revision 1.7  1999/03/02 13:02:17Z  HJOrtmann
    - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
    Revision 1.6  1998/10/01 09:40:41  HJOrtmann
    - MAPOM: Bugfix bei ungeraden Rufnummernlängen
    Revision 1.5  1998/08/28 08:02:22  HJOrtmann
    - HJO/MaPom: Aktualisierung MOBILE

\*-------------------------------------------------------------------------*/

#include "basetype.h"
#include <stdio.h>
#include <stdlib.h>
#include "queues.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_scan.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "dss1\_d3cause.h"
#include "channel.h"
#include "utils/lower.h"
#include "mytimer.h"
#include "cip.h"
#include "gsm.h"



#if !defined(NDEBUG) 
#define DEBUG_CALL_CTRL_C 
#endif /*--- #if !defined(NDEBUG) ---*/

/*---------------------------------------------------------------------------*\
    DSS1 BC-Elemente
\*---------------------------------------------------------------------------*/
#define MOBILE_BC_UDI        ((unsigned char *)"\x06\x88\x90\x21\x48\x40\xBB\x00")
#define MOBILE_BC_MODEM        ((unsigned char *)"\x03\x80\x90\xA3\x00")
#define MOBILE_BC_FAX         ((unsigned char *)"\x03\x90\x90\xA3\x00")

/*---------------------------------------------------------------------------*\
            pInfo->BC
            pInfo->HLC
            pInfo->CalledPartyNumber
            pInfo->CallingPartyNumber,
            pInfo->CalledPartySubaddress
            pInfo->CallingPartySubaddress
            pInfo->ConnectedPartyNumber
            pInfo->ConnectedPartySubaddress
\*---------------------------------------------------------------------------*/

static unsigned char *MakeGSMBCElement(unsigned int mode);
static int Convert_GSM_2_DSS1_Repeat_Indicator(D3_INFO *pInfo, unsigned char *RI);
static int Convert_GSM_2_DSS1_LLC_Element(D3_INFO *pInfo, unsigned char *LLC);
static int Convert_GSM_2_DSS1_HLC_Element(D3_INFO *pInfo, unsigned char *HLC);
static int Convert_GSM_2_DSS1_BC_Element(D3_INFO *pInfo, unsigned char *BC);
static int Convert_GSM_2_DSS1_Facility_Element(D3_INFO *pInfo, unsigned char *FE);
static int Convert_GSM_2_DSS1_Progress_Indicator(D3_INFO *pInfo, unsigned char *PI);
static int Convert_GSM_2_DSS1_User_User_Data(D3_INFO *pInfo, unsigned char *UUD);
static int Convert_GSM_2_DSS1_Signal(D3_INFO *pInfo, unsigned char *SI);
static int Convert_GSM_2_DSS1_Calling_Party_Number(D3_INFO *pInfo, unsigned char *CP);
static int Convert_GSM_2_DSS1_Calling_Party_Subaddress(D3_INFO *pInfo, unsigned char *CP);
static int Convert_GSM_2_DSS1_Called_Party_Number(D3_INFO *pInfo, unsigned char *CP);
static int Convert_GSM_2_DSS1_Called_Party_Subaddress(D3_INFO *pInfo, unsigned char *CP);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned int RepeatIndicatorPressent = FALSE;

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine repeat indicator
\*---------------------------------------------------------------------------*/

static int Convert_GSM_2_DSS1_Repeat_Indicator(D3_INFO *pInfo, unsigned char *RI) {
    unsigned int len, Aushandeln = 0;
    unsigned char *ri;

    if((*RI & 0xF0) != 0xD0)    
        return -1; /*--- octet 1 ---*/
#if defined(DEBUG_CALL_CTRL_C)
    CA_PUTS("RI: ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    switch(*RI & 0x0F) {
        case 1:
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("mode 1 altenative mode 2\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            break;
        case 3:
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("mode 1 then mode 2\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            break;
        default:
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("unknown mode 1, mode 2 spezification\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            return 0;
    }

    RepeatIndicatorPressent = TRUE;
    return 1;
}

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine BC Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_LLC_Element(D3_INFO *pInfo, unsigned char *LLC) {
    unsigned int len, Aushandeln = 0;
    unsigned char *llc;

    if(*LLC != 0x7C)    return -1; /*--- octet 1 ---*/
#if defined(DEBUG_CALL_CTRL_C)
    CA_PUTS("LLC: ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    llc = LLC + 1;
    len = *(llc++);


    return len + 2;
}


/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine BC Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_HLC_Element(D3_INFO *pInfo, unsigned char *HLC) {
    unsigned int len, Aushandeln = 0;
    unsigned char *hlc;

    if(*HLC != 0x7D)    return -1; /*--- octet 1 ---*/
#if defined(DEBUG_CALL_CTRL_C)
    CA_PUTS("HLC: ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    hlc = HLC + 1;
    len = *(hlc++);


    return len + 2;
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char GSM_BC_Element[12];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char *GetNewGSMBCElement(void) {
    return GSM_BC_Element;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char octet2        = 0xFF;
static unsigned char octet3        = 0xFF;
static unsigned char octet3a    = 0xFF;
static unsigned char octet4        = 0xFF;
static unsigned char octet5        = 0xFF;
static unsigned char octet6        = 0xFF;
static unsigned char octet6a    = 0xFF;
static unsigned char octet6b    = 0xFF;
static unsigned char octet6c    = 0xFF;
static unsigned char octet7        = 0xFF;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PresetBC(void) {
    octet2    = 0xFF;
    octet3    = 0xFF;
    octet3a    = 0xFF;
    octet4    = 0xFF;
    octet5    = 0xFF;
    octet6    = 0xFF;
    octet6a    = 0xFF;
    octet6b    = 0xFF;
    octet6c    = 0xFF;
    octet7    = 0xFF;
    return;
}

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine BC Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_BC_Element(D3_INFO *pInfo, unsigned char *BC) {
    unsigned int len, Aushandeln = 0;
    unsigned char *bc;
    unsigned int IsFAXCall = FALSE;

    if(*BC != 0x04)    return -1; /*--- octet 1 ---*/
#if defined(DEBUG_CALL_CTRL_C)
    CA_PUTS("BC: ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    PresetBC();

    GSM_BC_Element[0] = 0;
    GSM_BC_Element[1] = 0;

    BC++;
    len = octet2 = *(BC++);
    if(len == 0) goto BCAuswerten; else len--;

    octet3 = *(BC++);
    if(len == 0) goto BCAuswerten; else len--;

    if((octet3 & 0x80) == 0) {
        octet3a = *(BC++);
        if(len == 0) goto BCAuswerten; else len--;
        /*--- octet3b darf es nicht geben ---*/
    }
    octet4 = *(BC++);
    if(len == 0) goto BCAuswerten; else len--;

    octet5 = *(BC++);
    if(len == 0) goto BCAuswerten; else len--;

    octet6 = *(BC++);
    if(len == 0) goto BCAuswerten; else len--;

    if((octet6 & 0x80) == 0) {
        octet6a = *(BC++);
        if(len == 0) goto BCAuswerten; else len--;
        if((octet6a & 0x80) == 0) {
            octet6b = *(BC++);
            if(len == 0) goto BCAuswerten; else len--;
            if((octet6b & 0x80) == 0) {
                octet6c = *(BC++);
                if(len == 0) goto BCAuswerten; else len--;
            }
        }
    }
    if(len == 0) goto BCAuswerten; else len--;
    octet7 = *(BC++);

BCAuswerten:
#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("AnalyseBC: \n");
    CA_PRINTF("   2 : %X\n", octet2);
    CA_PRINTF("   3 : %X\n", octet3);
    CA_PRINTF("   3a: %X\n", octet3a);
    CA_PRINTF("   4 : %X\n", octet4);
    CA_PRINTF("   5 : %X\n", octet5);
    CA_PRINTF("   6 : %X\n", octet6);
    CA_PRINTF("   6a: %X\n", octet6a);
    CA_PRINTF("   6b: %X\n", octet6b);
    CA_PRINTF("   6c: %X\n", octet6c);
    CA_PRINTF("   7 : %X\n", octet7);
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
    /*--------------- AUSWERTEN ---------------*/
    if(octet3 != 0xFF) {
        if((octet3 & 0x07) == 0x00)        { 
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("speech\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            if(RepeatIndicatorPressent == FALSE) 
                return -2; /*--- speech call ablehnen ---*/
            Aushandeln = FALSE;
        } else if((octet3 & 0x07) == 0x01) { 
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("udi ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            memcpy(pInfo->BC, MOBILE_BC_UDI, MOBILE_BC_UDI[0] + 1);
            bc = MakeGSMBCElement(1);
        } else if((octet3 & 0x07) == 0x02) { 
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("modem ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            memcpy(pInfo->BC, MOBILE_BC_MODEM, MOBILE_BC_MODEM[0] + 1);
            bc = MakeGSMBCElement(2);
        } else if((octet3 & 0x07) == 0x03) { 
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("fax ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            memcpy(pInfo->BC, MOBILE_BC_FAX, MOBILE_BC_FAX[0] + 1);
            bc = MakeGSMBCElement(3);
            IsFAXCall = TRUE;
        } else {
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("code errors\n);");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            return 0; /*--- codierungsfehler, call ablehnen ---*/
        }
    }

    if(octet6c != 0xFF) {
        if((octet6c & 0x60) == 0) {
            if(IsFAXCall == TRUE) {
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("FAX is transparent ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            } else {
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("transparent only, ignore\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
                return 0; /*--- transparent call ablehenen ---*/
            }
        } else if((octet6c & 0x60) == 0x20) {   /*--- non transparent ---*/
            /*--- das wollen wir ---*/
#if defined(DEBUG_CALL_CTRL_C)
            CA_PUTS("non transparent ");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
            if(IsFAXCall == TRUE) { /*--- kein non transparent fax ---*/
                return 0;
            }
        } else if(((octet6c & 0x60) == 0x40) || /*--- both, transparent prefered ---*/
                ((octet6c & 0x60) == 0x60)) { /*--- both, non transparent prefered ---*/
            /*--- das wollen wir ---*/
            Aushandeln = TRUE;
#if defined(DEBUG_CALL_CTRL_C)
            if(IsFAXCall == TRUE) { /*--- kein non transparent fax ---*/
                CA_PUTS("transparent aushandeln ");
            } else {
                CA_PUTS("non transparent aushandeln ");
            }
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
        }
    }    

    if(Aushandeln == TRUE) {
        memcpy(GSM_BC_Element, bc, bc[1] + 2);
    } else {
        GSM_BC_Element[0] = 0;
        GSM_BC_Element[1] = 0;
    }

#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("ende, ok, skip %d bytes\n", octet2 + 2);
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
    return octet2 + 2;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char *MakeGSMBCElement(unsigned int mode) {
    static unsigned char BC[12];
    unsigned char *bc = BC;
#if defined(DEBUG_CALL_CTRL_C)
    unsigned int i;
    CA_PUTS("make gsm bc element\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/
    
    *(bc++) = 0x04; /*--- IEI, octet 1 ---*/
    *(bc++) = 0x00; /*--- lanege, octet 2 ---*/
    /*--- octet 3 ---*/
    *(bc++) = 0x80 | /*--- kein octet 3a ---*/
              0x20 | /*--- nur full rate ---*/
              0x00 | /*--- standart GSM ---*/
              0x00 | /*--- nicht packet mode 0x80 ---*/
              (mode == 0 ? 0x00 : /*--- speech ---*/
               mode == 1 ? 0x01 : /*--- UDI ---*/
               mode == 2 ? 0x02 : /*--- Modem ---*/
               mode == 3 ? 0x03 : 0xFF /*--- FAX ---*/
              );
    /*--- octet 4 ---*/
    *(bc++) = 0x80 | /*--- keine octet 4a ---*/
              0x00 | /*--- no data compression possible, 0x40 ---*/
              (octet4 & 0x30) | /*--- service data unit int. 0x30 ---*/
              0x08 | /*--- full duplex ---*/
              0x00 | /*--- point to point ---*/
              0x00 | /*--- spare ---*/
              0x00;  /*--- demand ---*/
    /*--- octet 5 ---*/
    *(bc++) = octet5; /* übernehmen */
    /*--- octet 6 ---*/
    *(bc++) = octet6; /* übernehmen */
    /*--- octet 6a ---*/
    *(bc++) = octet6a; /* übernehmen */
    /*--- octet 6b ---*/
    *(bc++) = octet6b; /* übernehmen */
    /*--- octet 6c ---*/
    if(mode == 3) { /*--- FAX ---*/
        *(bc++) = (octet6c  & ~0x60) | 0x00; /*--- nur transparent mode ---*/
    } else {
        *(bc++) = (octet6c  & ~0x60) | 0x20; /*--- nur transparent mode ---*/
    }
    /*--- octet 7 ---*/
    if(octet7 != 0xFF)
        *(bc++) = octet7; /* übernehmen */

    BC[1] = (bc - BC) - 2;

#if defined(DEBUG_CALL_CTRL_C)
    CA_PUTS("gsm bc=[");
    for(i = 0 ; i < BC[1] + 2 ; i++)
        CA_PRINTF("%X ", BC[i]);
    CA_PUTS("\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    return BC;
}


/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Facility_Element(D3_INFO *pInfo, unsigned char *FE) {
    int len;
    if(*(FE++) != 0x1C) return -1;
    len = *(FE++);

    return len + 2;
}
    

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Progress_Indicator(D3_INFO *pInfo, unsigned char *PI) {
    int len;
    if(*(PI++) != 0x1E) return -1;
    len = *(PI++);

    return len + 2;
}
    

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_User_User_Data(D3_INFO *pInfo, unsigned char *UUD) {
    int len;
    if(*(UUD++) != 0x7E) return -1;
    len = *(UUD++);

    return len + 2;
}
    

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Signal(D3_INFO *pInfo, unsigned char *SI) {
    if(*(SI++) != 0x34) return -1;

    return 2;
}

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Calling_Party_Number(D3_INFO *pInfo, unsigned char *CP) {
    int len, i, n;
    if(*(CP++) != 0x5C) /*--- octect 1 ---*/
        return -1; 

    n = len = *(CP++); /*--- octect 2 ---*/

    i = 1;
    pInfo->CallingPartyNumber[i++] = *CP; /*--- octet 3 ---*/
    if((*CP & 0x80) == 0x00) { /*--- gibt es ein octet 3a ---*/
       CP++; 
       n--; 
       pInfo->CallingPartyNumber[i++] = *CP; /*--- octect 3a ---*/
    }
    CP++;
    n--; 

    while(n) {
           pInfo->CallingPartyNumber[i++] = (*CP & 0x0F) + '0';
           pInfo->CallingPartyNumber[i++] = (*CP >> 4)   + '0';
        CP++;
        n--;
    }
    /*--- bei ungraden anzahl von ziffern ist das letzte Feld mit 0x0F gefüllt ---*/
    if(pInfo->CallingPartyNumber[i - 1] == '\0' + 0x0F) {
        i--;
    }
    pInfo->CallingPartyNumber[0] = i - 1;
    pInfo->CallingPartyNumber[i] = '\0';
#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("CallingPartyNumber, skip %d bytes, Number=[%s]", len + 2, pInfo->CallingPartyNumber + 2);
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
    return len + 2;
}
    

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Calling_Party_Subaddress(D3_INFO *pInfo, unsigned char *CP) {
    int len, i, n;
    if(*(CP++) != 0x5D) return -1;
    n = len = *(CP++);

    i = 1;
    n--;
    pInfo->CallingPartySubaddress[i++] = *(CP++); /*--- octet 3 ---*/

    while(n) {
           pInfo->CallingPartySubaddress[i++] = (*CP & 0x0F) + '0';
           pInfo->CallingPartySubaddress[i++] = (*CP >> 4)   + '0';
        n--, CP++;
    }
    /*--- bei ungraden anzahl von ziffern ist das letzte Feld mit 0x0F gefüllt ---*/
    if(pInfo->CallingPartySubaddress[i - 1] == '\0' + 0x0F) {
        i--;
    }
    pInfo->CallingPartySubaddress[0] = i - 1;
    pInfo->CallingPartySubaddress[i] = '\0';
#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("CallingPartySubaddress, skip %d bytes, Number=[%s]", len + 2, pInfo->CallingPartySubaddress + 1);
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
    return len + 2;
}

/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Called_Party_Number(D3_INFO *pInfo, unsigned char *CP) {
    int len, i, n;
    if(*(CP++) != 0x5E) return -1;
    n = len = *(CP++); /*--- octet 2 ---*/

    n--; 
    i = 1;
    pInfo->CalledPartyNumber[i++] = *(CP++); /*--- octet 3 ---*/

    while(n) {
           pInfo->CalledPartyNumber[i++] = (*CP & 0x0F) + '0';
           pInfo->CalledPartyNumber[i++] = (*CP >> 4)   + '0';
        CP++;
        n--;
    }
    /*--- bei ungraden anzahl von ziffern ist das letzte Feld mit 0x0F gefüllt ---*/
    if(pInfo->CalledPartyNumber[i - 1] == '\0' + 0x0F) {
        i--;
    }
    pInfo->CalledPartyNumber[0] = i - 1;
    pInfo->CalledPartyNumber[i] = '\0';
#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("CalledPartyNumber, skip %d bytes, Number=[%s]", len + 2, pInfo->CalledPartyNumber + 1);
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
    return len + 2;
}
    
/*---------------------------------------------------------------------------*\
    Returnwerte:
            positive Werte        alles OK, increment
             0                     call ablehnen
            -1                    keine Facility Element
\*---------------------------------------------------------------------------*/
static int Convert_GSM_2_DSS1_Called_Party_Subaddress(D3_INFO *pInfo, unsigned char *CP) {
    int len, i, n;
    if(*(CP++) != 0x6D) return -1;
    n = len = *(CP++);

    i = 1;
    n--;
    pInfo->CalledPartySubaddress[i++] = *(CP++); /*--- octet 3 ---*/

    while(n) {
           pInfo->CalledPartySubaddress[i++] = (*CP & 0x0F) + '0';
           pInfo->CalledPartySubaddress[i++] = (*CP >> 4)   + '0';
        n--, CP++;
    }
    /*--- bei ungraden anzahl von ziffern ist das letzte Feld mit 0x0F gefüllt ---*/
    if(pInfo->CalledPartySubaddress[i - 1] == '\0' + 0x0F) {
        i--;
    }
    pInfo->CalledPartySubaddress[0] = i - 1;
    pInfo->CalledPartySubaddress[i] = '\0';
#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF("CalledPartySubaddress, skip %d bytes, Number=[%s]", len + 2, pInfo->CalledPartySubaddress + 1);
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
    return len + 2;
}

/*---------------------------------------------------------------------------*\
    return: 0 ok
            1 ignore call
\*---------------------------------------------------------------------------*/
unsigned int AnalyseSetupMessage(D3_INFO *pInfo, unsigned char *msg, unsigned int msg_len) {
    unsigned int i, len = msg_len;
    int ret;

#if defined(DEBUG_CALL_CTRL_C)
    CA_PRINTF(" prozess: %d bytes [", msg_len);
    for(i = 0 ; i < msg_len; i++)
        CA_PRINTF("%X ", msg[i]);
    CA_PUTS("]\n");
#endif /*----- #ifdef DEBUG_CALL_CTRL_C -----*/

    if((msg[0] & 0x0F) != 0x03) {
#if defined(DEBUG_CALL_CTRL_C)
        CA_PRINTF("not call connect\n");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
        return 1; /*--- not call connect ---*/
    }

    if(msg[1] != 0x05) {
#if defined(DEBUG_CALL_CTRL_C)
        CA_PRINTF("not setup \n");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
        return 1; /*--- not a setup message ---*/
    }

    msg += 2;
    len -= 2;
    RepeatIndicatorPressent = FALSE;

    while(len) {
#if defined(DEBUG_CALL_CTRL_C)
        CA_PRINTF("Next Element %X, len = %d\n", *msg, len);
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
        
        switch(*msg) {
            case 0x04: /*--- BC Element ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("BC Element:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_BC_Element(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                if(ret == -2) return 2; /*--- ignore speech call ---*/
                msg += ret;
                len -= ret;
                break;

            case 0x1C: /*--- Facility ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("Facitity:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Facility_Element(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x1E: /*--- progress indicator ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("progress indicator:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Progress_Indicator(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x34: /*--- signal ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("signal:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Signal(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x5C: /*--- calling party number ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("calling party number:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Calling_Party_Number(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x5D: /*--- calling party subaddress ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("calling party subaddress:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Calling_Party_Subaddress(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x5E: /*--- called party number ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("called party number:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Called_Party_Number(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x6D: /*--- called party subaddress ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("called party subaddress:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_Called_Party_Subaddress(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x7C: /*--- LLC ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("LLC:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_LLC_Element(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x7D: /*--- HLC ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("HLC:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_HLC_Element(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            case 0x7E: /*--- user user data ---*/
#if defined(DEBUG_CALL_CTRL_C)
                CA_PUTS("user user data:");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                ret = Convert_GSM_2_DSS1_User_User_Data(pInfo, msg);
                if(ret == 0 || ret == -1) return 1;
                msg += ret;
                len -= ret;
                break;

            default:
                if((*msg & 0xF0) == 0xD0) {
#if defined(DEBUG_CALL_CTRL_C)
                    CA_PUTS("repeat indicator: ");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                    ret = Convert_GSM_2_DSS1_Repeat_Indicator(pInfo, msg);
                    if(ret == 0 || ret == -1) return 1;
                    msg += ret;
                    len -= ret;
                    break;
                } else {
#if defined(DEBUG_CALL_CTRL_C)
                    CA_PUTS("error, unknown\n");
#endif /*--- #if defined(DEBUG_CALL_CTRL_C) ---*/
                    return 1;
                }
        }
    }

    return 0;
}

