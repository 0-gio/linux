/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manusup.c 1.7 2005/04/25 06:38:59Z strevisany Exp $

    $Id: manusup.c 1.7 2005/04/25 06:38:59Z strevisany Exp $

    $Log: manusup.c $
    Revision 1.7  2005/04/25 06:38:59Z  strevisany
    Revision 1.6  2004/08/20 08:44:39Z  NPansch
    - NP: 64-Bit: Typecast-Warnings beseitigt; es wird angenommen, dass
          Pointer-Differenzen immer in "unsigned int" passen
    Revision 1.5  2004/07/21 13:09:47Z  klinde
    Trace: gleichzeitige Aktivierung von D3 und anderen Layern möglich
    Revision 1.4  2003/06/20 09:11:44Z  NPansch
    - NP: StructLen() wird in manuhard.c immer benötigt
    Revision 1.3  2003/05/27 10:05:49Z  strevisany
    - 16 Bit angepasst (Es gibt sie noch die I186-er Fritz-X-en!)
    Revision 1.2  2003/02/14 15:52:15Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:07Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUSUP_C
#define MANUSUP_C

#include "manusupi.h"

/*---------------------------------------------------------------------------*\
 * Printk-Ausgaben statt D2/D3Traces
\*---------------------------------------------------------------------------*/
//#define TRACE_VIA_PRINTK
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cword StructLen(_cstruct *Source)
{
    _cword       len;

    if (*Source == NULL) {
        info (*Source != NULL);
        *Source = (_cstruct)"";
        return 0;
    }
    if (*Source[0] == 0xff) {
        *Source += sizeof(_cbyte);
        len = (_cword)EXTRACT_WORD(*Source);
        *Source += sizeof(_cword);
}
    else {
        len = (_cword) *Source[0];
        *Source += sizeof(_cbyte);
    }
    return len;
}

#if defined(BLUETOOTH) || defined(TROJA)
/*---------------------------------------------------------------------------*\
 Randbedingungen: SetStructLen geht davon aus, das an der Stelle p schon ein
 Byte Platz für die Länge vorhanden ist. Sollte die Länge in ein Byte passen
 wird sie dort eingetragen und als Returnwert 1 zurückgegeben. Sollte die
 Längenerweiterung notwendig sein, wird der Bereich ab p + 1 um zwei Byte nach
 hinten verschoben, die Länge erweitert eingetragen und als Returnwert 3
 zurückgegeben.
\*---------------------------------------------------------------------------*/
unsigned SetStructLen(unsigned char *p, unsigned len)
{
    if (len < 255) {
        *p = (unsigned char)len;
        return 1;
    }
    else {
        *p = 255;
        memmove(p + 3, p + 1, len);
        SET_WORD(p + 1, (unsigned short)len);
        return 3;
    }
}
#endif /* #if defined(BLUETOOTH) || defined(TROJA) */

#ifdef TRACE
/*-------------------------------------------------------------------------------------*\
 * Aufbau eines Trace MANUFACTURER_REQ (AVM, Class 0, Function 1)
 *  _cbyte  0x04  len of struct
 *  _cword  layers (bitmask)
 *      0x0102 D3Rx
 *      0x0202 D3Tx
 *      0x04xx AllRx (D/B)    xx: channel number
 *      0x08xx AllTx (D/B)    xx: channel number
 *  _cword  output
 *      0x00  Signalisierung ber MANUFACTURER_IND
 *      0x01  Signalisierung ber CA_PRINTF und Linkausgabe
 *
 * Aufbau eines Trace MANUFACTURER_CONF (AVM, Class 0, Function 1)
 *  <wie Request>
 *
 * Aufbau eines Trace MANUFACTURER_IND (AVM, Class 0, Function 1)
 *  _cword  layer
 *      0x0102 D3Rx
 *      0x0202 D3Tx
 *      0x04xx IrqRx    xx: channel number
 *      0x08xx IrqTx    xx: channel number
 *
 *  byte[]  <data>
 *
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_TRACE(void)
{
    int i;
    Trace_Init();
    for (i = 0; i < D_MAXCHANNEL; i++)
        traceinfo[i].ApplIdNo = 0;
}

/*-------------------------------------------------------------------------------------*\
 * Tracing fuer eine Applikation kofnigurieren                                         *
 * Parameter: controller - der zu ueberwachende Controller                             *
 *            ApplId     - Application ID                                              *
 *            Data       - Layer-Information in der ManuData-Struktur                  *
\*-------------------------------------------------------------------------------------*/
_cstruct _TraceInit(unsigned controller, _cword ApplId, _cstruct Data)
{
    unsigned int i, layer;

    layer = EXTRACT_WORD(Data+1);

    /* Suche nach der angegebenen ApplId */
    for(i = 0; i < traceinfo[controller].ApplIdNo; i++)
        if(traceinfo[controller].ApplId[i] == ApplId)
           break;

    /* Sofern das Tracing fuer eine nicht mehr vermerkte ApplId beendet werden soll,  *\
     * kann die Funktion unverzueglich beendet werden. Wenn andererseits Tracing      *
     * stattfinden soll, die gewuenschte ApplId aber noch nicht vermerkt und kein     *
     * Platz mehr dafuer vorhanden ist, wird ebenfalls das Ende des Tracings          *
    \* mitgeteilt.                                                                    */
    if((!layer && (traceinfo[controller].ApplIdNo == i))
       || (layer && (TRACE_MAX_APPLIDS == i)))
    {
        SET_WORD(Data+1, 0);
        return Data;
    }

    /* Soll Tracing aktiviert werden? */
    if(layer)
    {
        traceinfo[controller].ApplId[i] = ApplId;
        traceinfo[controller].Layer[i] = layer;
        if(i == traceinfo[controller].ApplIdNo)
            traceinfo[controller].ApplIdNo++;
    }
    /* Deaktivieren des Tracings */
    else
    {
        traceinfo[controller].ApplId[i]
            = traceinfo[controller].ApplId[traceinfo[controller].ApplIdNo - 1];
        traceinfo[controller].Layer[i]
            = traceinfo[controller].Layer[traceinfo[controller].ApplIdNo - 1];
        traceinfo[controller].ApplIdNo--;
    }

    layer = 0;

    for(i = 0; i < traceinfo[controller].ApplIdNo; i++)
        layer |= traceinfo[controller].Layer[i];

    TraceInit(controller, layer);

    return Data;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(TRACE_VIA_PRINTK)
static void TraceViaPrintk(unsigned controller, unsigned layer, const BYTE *buf, int len)
{
    int Index;

    printk
    ( "MANUFACTURER_IND->Capi[8%x]%s: ", controller,
     ((layer & 0x0800) || (layer & 0x0200)) ? "Tx" : "Rx"
    );
    for (Index = 0; Index < len; Index++)
    {
        printk("%02x ", buf[Index]);
    }
    printk("\n");
}
#else /* defined(TRACE_VIA_PRINTK) */
#define TraceViaPrintk(controller, layer, buf, len)
#endif /* defined(TRACE_VIA_PRINTK) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CAP_MTraceInd(unsigned controller, unsigned layer, const BYTE *buf, int len)
{
    _cmsg    cmsg[1];
    BYTE    *p;
    _cword  *pi;
    unsigned i;

    if (len > TraceMaxSize - 10) len = TraceMaxSize - 10;
    if ((sizeof(_cword)+len) > 254) {
        TraceBuffer[0] = 0xff;
        pi = (_cword *)&TraceBuffer[1];
        SET_WORD( pi, (_cword)(sizeof(_cword)+len) );
        pi++;
        SET_WORD( pi, (_cword)layer );
        pi++;
        p = (BYTE *)pi;
    }
    else {
        TraceBuffer[0] = (BYTE) (sizeof(_cword)+len);
        pi = (_cword *) &TraceBuffer[1];
        SET_WORD( pi, (_cword)layer );
        pi++;
        p = (BYTE *)pi;
    }
    memcpy (p, buf, len);

    for(i = 0; i < traceinfo[controller].ApplIdNo; i++)
    {
        if (((traceinfo[controller].Layer[i] & layer) == layer) ||
            /* D3 passt auch auf Maske 0x0300 ohne das untere 0x02 Byte bei Aktivierung mehrerer Layer */
            (((layer == 0x0102) || (layer == 0x0202)) &&
                     ((traceinfo[controller].Layer[i] & (layer & 0x0300)) == (layer & 0x0300))))
        {
            TraceViaPrintk(controller, layer, buf, len);
            MANUFACTURER_IND ( cmsg, traceinfo[controller].ApplId[i], 0,
            (_cword)(CAPI_INDEX+1+controller),
            AVM_ID,
            0,
            1,
            TraceBuffer);
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_TRACE(_cword ApplId)
{
    unsigned int i, j, layer;

    for (i = 0; i < D_MAXCHANNEL; i++)
    {
        layer = 0;
        for (j = 0; j < traceinfo[i].ApplIdNo; )
        {
            if(traceinfo[i].ApplId[j] == ApplId)
            {
                traceinfo[i].ApplId[j] = traceinfo[i].ApplId[traceinfo[i].ApplIdNo - 1];
                traceinfo[i].Layer[j] = traceinfo[i].Layer[traceinfo[i].ApplIdNo - 1];
                traceinfo[i].ApplIdNo--;
            }
            else
            {
                layer |= traceinfo[i].Layer[j];
                j++;
            }
        }
        TraceInit(i, layer);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Manu_SaveData_TRACE(unsigned char *Dest, unsigned MaxLen)
{
    unsigned char *p;

    p = Dest;

    assert(MaxLen >= sizeof(traceinfo) + sizeof(TraceBuffer));
    if (MaxLen < sizeof(traceinfo) + sizeof(TraceBuffer))
        return 0;

    memcpy(p, &traceinfo, sizeof(traceinfo));
    p += sizeof(traceinfo);
    memcpy(p, &TraceBuffer, sizeof(TraceBuffer));
    p += sizeof(TraceBuffer);

    return (unsigned)(p - Dest);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Manu_RestoreData_TRACE(unsigned char *Source, unsigned DataLen)
{
    unsigned char *p;
    NOT_USED(DataLen);

    p = Source;

    memcpy(&traceinfo, p, sizeof(traceinfo));
    p += sizeof(traceinfo);
    memcpy(&TraceBuffer, p, sizeof(TraceBuffer));
    p += sizeof(TraceBuffer);

    return (unsigned)(p - Source);
}

#endif  /*----- TRACE -----*/

#if defined(CAPIDEBUGGER) && !defined(C_PASSIV)
/*---------------------------------------------------------------------------*\
 * Aufbau eines CAPIDebugger MANUFACTURER_REQ/CONF (AVM, Class 0, Function 6)
 *      _cstruct parameter
 *          _cword   Command
 *                      0: read BYTE
 *                      1: read WORD
 *                      2: read DWORD
 *                      3: write BYTE
 *                      4: write WORD
 *                      5: write DWORD
 *          _cdword  Mempointer
 *          _cdword  Memrepeat
 *          _cbyte[] Daten   (Länge wird über die Structlänge festgelegt)
\*---------------------------------------------------------------------------*/
void CAPIDebugger(_cmsg *cmsg)
{
    unsigned    len;
    unsigned    count;
    _cbyte      *p, *s;
    _cdword     cmd;
    void        *memptr;
    _cdword     memrepeat;
    _cbyte      *buffer = 0;
    _cword      worddummy;
    _cdword     dworddummy;

    p = MANUFACTURER_REQ_MANUDATA(cmsg);
    if (*p < 0xff) {
        len = *p - 12; /* Länge Struct - Parameterblock */
        p++;
    } else {
        /* Längenerweiterung */
        len = EXTRACT_WORD(&p[1]) - 12; /* Länge Struct - Parameterblock */
        p += 3;
    }
    s = p; /* in s wird die Adresse des ersten Parameters gemerkt für späteres kopieren */

    /* Parameter auslesen */
    cmd = EXTRACT_DWORD(&p[0]);
    memptr = (_cbyte *)EXTRACT_DWORD(&p[4]);
    memrepeat = EXTRACT_DWORD(&p[8]);
    /* CA_PRINTF("CAPIDebugger: CMD %d  memptr %x  memrepeat %d\n", cmd, (unsigned long)memptr, memrepeat);*/
    p += 12; /* p zeigt jetzt auf den Anfang der Daten (bei write Commands), bei read ist hier Schluß */
    if (cmd <= 2) {
        /* read Commands */
        len = (unsigned)((1lu << cmd) * memrepeat); /* Länge der Daten */
        buffer = (_cbyte *)CA_MALLOC( len + 12 + 3 ); /* Buffer für Daten + Parameterblock + Structlänge */
        p = buffer;
        if ( (len + 12) <= 254 ) {
            *(p++) = len + 12;
        } else {
            *p = 0xff;
            SET_WORD(&p[1], (_cword)(len + 12));
            p += 3;
        }
        /* den Parameterblock dazu kopieren */
        memcpy(p, s, 12);
        p += 12;
        MANUFACTURER_CONF_MANUDATA(cmsg) = buffer;
    }
    else if (cmd <= 5) {
        /* write Commands */
        if (len != (1lu << (cmd - 3)) * memrepeat) {
            /* TODO: Fehler, Längen stimmen nicht überein */
        }
    }
    switch (cmd) {
    case 0:     /* read BYTE */
        memcpy(p, memptr, len);
        break;
    case 1:     /* read WORD */
        memptr = (void *)((unsigned long)memptr & ~0x1lu);
        SET_DWORD(p-8, (_cdword)memptr);
        for (count=0; count<memrepeat; count++) {
            worddummy = ((_cword *)memptr)[count];
            SET_WORD(&((_cword *)p)[count], worddummy);
        }
        break;
    case 2:     /* read DWORD */
        memptr = (void *)((unsigned long)memptr & ~0x3lu);
        SET_DWORD(p-8, (_cdword)memptr);
        for (count=0; count<memrepeat; count++) {
            dworddummy = ((_cdword *)memptr)[count];
            SET_DWORD((_cbyte *)&((_cdword *)p)[count], dworddummy);
        }
        break;
    case 3:     /* write BYTE */
        memcpy(memptr, p, len);
        break;
    case 4:     /* write WORD */
        memptr = (void *)((unsigned long)memptr & ~0x1lu);
        SET_DWORD(s+4, (_cdword)memptr);
        for (count=0; count<memrepeat; count++) {
            worddummy = EXTRACT_WORD( &((_cword *)p)[count] );
            ((_cword *)memptr)[count] = worddummy;
        }
        break;
    case 5:     /* write DWORD */
        memptr = (void *)((unsigned long)memptr & ~0x3lu);
        SET_DWORD(s+4, (_cdword)memptr);
        for (count=0; count<memrepeat; count++) {
            dworddummy = EXTRACT_DWORD( (_cbyte *)&((_cdword *)p)[count] );
            ((_cdword *)memptr)[count] = dworddummy;
        }
        break;
    default:
        /* TODO: unbekanntes Command */
        break;
    }

    CAPI_CMSG_ANSWER (cmsg);
    CAPI_PUT_CMSG (cmsg);
    if (buffer) CA_FREE(buffer);
}
#endif /* defined(CAPIDEBUGGER) && !defined(C_PASSIV) */
#endif /*--- #ifndef MANUSUP_C ---*/

