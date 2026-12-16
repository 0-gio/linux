/*---------------------------------------------------------------------------*\

 * $Id: x25_psel.c 1.9 2006/02/16 18:00:46Z strevisany Exp $

 * $Log: x25_psel.c $
 * Revision 1.9  2006/02/16 18:00:46Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.8  2000/03/10 13:38:21Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.7  1998/05/08 13:44:38Z  HJOrtmann
 * - HJO/MP: X.31 incoming call Problem gelˆst
 * Revision 1.6  1998/01/16 15:26:10  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/06/03 14:25:06  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.4  1997/04/24 12:45:32  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.3  1996/09/27 10:44:28  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/09/24 15:36:09  HJORTMANN
 * - HJO/MP: X25Pm_GetNcci hat sich erledigt ?!
 * Revision 1.1  1996/03/08 16:22:15  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include "x25_rmac.h"
/*-------------------------------------------------------------------------*\
 * Sucht die PMachine, die ChannelNumber enthÑlt.
 * Return : NULL, wenn es keine PMachine mit angegebenen ChannelNumber gibt
 *          PMachine sonst
\*-------------------------------------------------------------------------*/
X25TPm_Machine *X25Pm_FindMachineWithChannelNumber
               (X25TBu_ChannelNumber ChannelNumber)
{
    X25TPm_Machine           *X25Pm_Current;

    /* Mache erste PMachine temporÑr zur aktuellen PMachine */
    X25Pm_Current = Liste_SelectFirst(X25VRm_PMachine);
    while (X25Pm_Current != NULL)
    {
        /* EnthÑlt die temporÑre aktuelle PMachine gesuchten ChannelNumber */
        if (X25VPm_ChannelNumber == ChannelNumber)
        {
            /* PMAchine gefunden. */
            return X25Pm_Current;
        }
        /* NÑchste temporÑre PMachine selektieren */
        X25Pm_Current = (X25TPm_Machine *) Liste_SelectNext(X25Pm_Current);
    }
    /* PMachine nicht gefunden */
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Sucht die PMachine, die ChannelNumber enthÑlt und nicht im Zustand
 * (X25BPm_StateUnknown, X25BPm_StateWaitDlReleaseInd) ist.
 * Return : TRUE/FALSE  ob PMachine mit angegebenen ChannelNumber gefunden
\*-------------------------------------------------------------------------*/
BOOL X25Pm_SelectMachineWithChannelNumber
     (X25TBu_ChannelNumber   ChannelNumber)
{
    X25TPm_Machine           *Pm_OldMachine;

    Pm_OldMachine = X25Pm_Current;
    /* Suche die PMachine mit dem ChannelNumber */
    X25Pm_Current = X25Pm_FindMachineWithChannelNumber(ChannelNumber);
    if ((X25Pm_Current == NULL) || (X25VPm_State == X25BPm_StateUnknown))
    {
        /* PMachine existiert nicht -> alte PMachine bleibt weiter aktuell */
        X25Pm_Current = Pm_OldMachine;
        return FALSE;
    }
    /* PMachine existiert */
    return TRUE;
}
/*-------------------------------------------------------------------------*\
 * Sucht die PMachine, die NCCI enthÑlt.
 * Return : NULL     wenn es gibt keine PMachine mit angegebenen Ncci gibt
 *          PMachine sonst
\*-------------------------------------------------------------------------*/
static X25TPm_Machine *X25Pm_FindMachineWithNcci
       (NCCI                 Ncci)
{
    X25TPm_Machine           *X25Pm_Current;

    /* Mache erste PMachine temporÑr zur aktuellen PMachine */
    X25Pm_Current = Liste_SelectFirst(X25VRm_PMachine);
    while (X25Pm_Current != NULL)
    {
        /* enthÑlt die temporÑre aktuelle PMachine den gesuchten Ncci */
        if ((X25VPm_Ncci == Ncci) && (X25VPm_State != X25BPm_StateUnknown))
        {
            /* PMAchine gefunden. */
            return X25Pm_Current;
        }
        /* NÑchste temporÑre PMachine selektieren */
        X25Pm_Current = (X25TPm_Machine *) Liste_SelectNext(X25Pm_Current);
    }
    /* PMachine nicht gefunden */
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Sucht die PMachine, die NCCI enthÑlt und nicht im Zustand
 * (X25BPm_StateUnknown, X25BPm_StateWaitDlReleaseInd) ist.
 * Return : TRUE/FALSE  ob PMachine mit angegebenen NCCI gefunden
\*-------------------------------------------------------------------------*/
BOOL X25Pm_SelectMachineWithNcci
     (NCCI                   Ncci)
{
    X25TPm_Machine           *Pm_OldMachine;

    Pm_OldMachine = X25Pm_Current;
    /* Suche die PMachine mit dem Ncci */
    X25Pm_Current = X25Pm_FindMachineWithNcci(Ncci);
    if (X25Pm_Current == NULL)
    {
        /* PMachine existiert nicht -> alte PMachine bleibt weiter aktuell */
        X25Pm_Current = Pm_OldMachine;
        return FALSE;
    }
    /* PMachine existiert */
    return TRUE;
}
/*-------------------------------------------------------------------------*\
 * Ermittelt Anzahl lebender PMachinen. Dabei werden PMachinen mit State
 * X25BPm_StateUnknown nicht mitgezÑhlt. Diese sind nur noch wegen evtl.
 * B2-SendeauftrÑgen vorhanden.
\*-------------------------------------------------------------------------*/
USHORT X25Pm_GetCountLivingPMachine(void)
{
    X25TPm_Machine           *X25Pm_Current;
    USHORT                   CountLivingPMachinen;

    /* Noch nix gefunden */
    CountLivingPMachinen = 0;
    /* Mache erste PMachine temporÑr zur aktuellen PMachine */
    X25Pm_Current = Liste_SelectFirst(X25VRm_PMachine);
    while (X25Pm_Current != NULL)
    {
        /* Ist da noch irgenwie Leben in der Machine ? */
        if (X25VPm_State != X25BPm_StateUnknown)
        {
            /* Wieder lebende Machine gefunden */
            CountLivingPMachinen++;
        }
        /* NÑchste temporÑre PMachine selektieren */
        X25Pm_Current = (X25TPm_Machine *) Liste_SelectNext(X25Pm_Current);
    }
    return CountLivingPMachinen;
}
/*-------------------------------------------------------------------------*\
 * Es wird ein neuer ChannelNumber unter BerÅcksichtigung der Werte in Ltc,
 * Htc, Loc, Hoc ermittelt.
 *-------------------------------------------------------------------------*/
X25TBu_ChannelNumber X25Pm_FindFreeChannelNumber(void)
{
    X25TBu_ChannelNumber     ChannelNumber;
    X25TPm_Machine           *X25Pm_Current;

    /* Wenn Loc != 0 dann ist Intervall [LOC, HOC] in Betracht zu ziehen */
    /* Durch For-Schleife, braucht HOC nicht auf 0 geprÅft werden. */
    if (X25VRm_Loc != X25CRm_ChannelNumber)
    {
        /* Selektiere absteigend alle Werte aus [LOC, HOC] (mîglichst */
        /* hohen ChannelNumber finden (wegen Kollisionsvermeidung) */
        for ( ChannelNumber = X25VRm_Hoc; ChannelNumber >= X25VRm_Loc;
              ChannelNumber--
            )
        {
            X25Pm_Current = X25Pm_FindMachineWithChannelNumber(ChannelNumber);
            /* Gibt es eine PMachine die den ChannelNumber besitzt */
            if ( (X25Pm_Current == NULL)
                 || (X25VPm_State == X25BPm_StateUnknown)
               )
            {
                /* Keine PMachine mit ChannelNumber gefunden -> habe freien */
                /* ChannelNumber im erlaubten Intervall [LOC, HOC] gefunden */
                return ChannelNumber;
            }
        }
    }
    /* Wenn Ltc != 0  und Htc != 0, dann ist Intervall [LTC, HTC] in */
    /* Betracht zu ziehen. Hier mu· HTC geprÅft werden, da forschleife */
    /* bei DCE nicht implizit prÅft. */
    if ( (X25VRm_Ltc != X25CRm_ChannelNumber)
         && (X25VRm_Htc != X25CRm_ChannelNumber)
       )
    {
        /* Wenn DTE dann absteigend zu suchen, bei DCE aufsteigend suchen */
        if (X25VRm_DceDte == X25CRm_IsDte)
        {
            /* Selektiere absteigend alle Werte aus [LTC, HTC] (mîglichst */
            /* hohen ChannelNumber finden (wegen Kollisionsvermeidung) */
            for ( ChannelNumber = X25VRm_Htc; ChannelNumber >= X25VRm_Ltc;
                  ChannelNumber--
                )
            {
                X25Pm_Current = X25Pm_FindMachineWithChannelNumber
                                (ChannelNumber);
                /* Gibt es eine PMachine die den ChannelNumber besitzt */
                if ( (X25Pm_Current == NULL)
                     || (X25VPm_State == X25BPm_StateUnknown)
                   )
                {
                    /* Keine PMachine mit ChannelNumber gefunden -> freien */
                    /* ChannelNumber im erlaubten Intervall [LTC, HTC] */
                    /* gefunden */
                    return ChannelNumber;
                }
            }
        }
        else
        {
            /* Selektiere aufsteigend alle Werte aus [LTC, HTC] (mîglichst */
            /* niedrigen ChannelNumber finden (wegen Kollisionsvermeidung) */
            for ( ChannelNumber = X25VRm_Ltc; ChannelNumber <= X25VRm_Htc;
                  ChannelNumber++
                )
            {
                /* Gibt es eine PMachine die den ChannelNumber besitzt */
                X25Pm_Current = X25Pm_FindMachineWithChannelNumber
                                (ChannelNumber);
                /* Gibt es eine PMachine die den ChannelNumber besitzt */
                if ( (X25Pm_Current == NULL)
                     || (X25VPm_State == X25BPm_StateUnknown)
                   )
                {
                    /* Keine PMachine mit ChannelNumber gefunden -> freien */
                    /* ChannelNumber im erlaubten Intervall [LTC, HTC] */
                    /* gefunden */
                    return ChannelNumber;
                }
            }
        }
    }
    /* Alle erlaubten ChannelNumber fÅr PMachinen zugeordnet. Intervall */
    /* [LIC, HIC] wird nicht berÅcksichtig, wenn selbst gesendet wird. */
    return X25CRm_ChannelNumber;
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25PSEL_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
