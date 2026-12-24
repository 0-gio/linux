/*---------------------------------------------------------------------------*\
 * Modul : irqmgt.h created at Tue 19-Aug-1997 10:22:27 by Diego
 *
 * $Id: irqmgt.h 1.1 1997/12/18 09:01:58Z HJOrtmann Rel $
 *
 * $Log: irqmgt.h $
 * Revision 1.1  1997/12/18 09:01:58Z  HJOrtmann
 * Initial Revision
 *
 * Funktionen zur Kontrolle der Erzeugung der Timer-Irqs
\*---------------------------------------------------------------------------*/
#ifndef _irqmgt_h_
#define _irqmgt_h_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
    E: CM_Activate erfolgreich aufgerufen
    A: die vom Stack kontrollierte Hardware erzeugt keine Timer-Irqs mehr,
       bei einkommenden D-Kanal-Nachrichten (D2/D3) wird der
       Timer-Irq automatisch wieder gestartet
\*---------------------------------------------------------------------------*/
void CM_DisableHardwareIrqs (void);

/*---------------------------------------------------------------------------*\
    A: die vom Stack kontrollierte Hardware erzeugt wieder Timer-Irqs
\*---------------------------------------------------------------------------*/
void CM_EnableHardwareIrqs (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
