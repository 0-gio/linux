/****************************************************************************
 * sicofiio.h                                                               *                   
 * Headerfile Ein und Ausgabe fuer SICOFI uC                                * 
 ****************************************************************************
 * Autor: Sven Trevisany                                                    *
 * Datum: 2.3.96                                                            *
 * $Id: sicofiio.h 1.8 2005/01/28 14:34:45Z broesicke Draft $

 * $Log: sicofiio.h $
 * Revision 1.8  2005/01/28 14:34:45Z  broesicke
 * NL: DTMF CLIP
 * Revision 1.7  2001/01/22 10:52:19Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.6  2000/11/27 09:30:28Z  Strevisany
 * Revision 1.5  2000/11/07 14:16:40Z  Strevisany
 * Revision 1.4  2000/11/07 13:44:20Z  Strevisany
 * DUSLIC Unterstützung
 * Revision 1.3  1998/07/13 12:00:36Z  ooseven
 * Init Fehler bei abhehobenen Hoerer behoben
 * Revision 1.2  1998/06/11 15:11:08  ooseven
 * Versions ID's eingefuehrt
 ****************************************************************************/

#ifndef _PEB2466_H_
#define _PEB2466_H_

#if defined(_USE_SICOFI_uC_)
#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)
    /************************************************************************
     * Nur für QVOX1
     ************************************************************************/
    extern void UBto24V(int Slot); /*Polrev OHT aber Spannung auf 24V*/
#endif /*#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)*/
extern int Init_SICOFI(void);
extern int Start_SICOFI(void);
extern unsigned char __far*GetSlicError_SICOFI(void);
extern void Reset_SICOFI(void);
extern unsigned int Handle_Ints_SICOFI(int PendingInt);
extern unsigned int GetLMR_SICOFI(int Slot, int DetectLevel);
extern unsigned char GetDTMF_SICOFI(int Slot);
extern int SetDTMF_TGS_SICOFI(int Slot, char DTMFTone);
extern void ChangeState_SICOFI(int Slot, unsigned int NewState);
extern void Set_Timeslot_SICOFI(int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot);
extern void SetStatusLED_SICOFI(unsigned int StatusLED, char OnOff);
#ifdef AnalogDEBUG
    extern char *ReadRegister_SICOFI(void);
#endif

#endif /*#if defined(_USE_SICOFI_uC_)*/
#endif /*#ifndef _PEB2466_H_*/
