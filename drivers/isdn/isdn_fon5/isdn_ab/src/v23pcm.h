/*---------------------------------------------------------------------------*\
   V.23 Sender ( Linear Phasen Codierung )     1200 baud
   fÅr ONHOOK senden
   created by mb
 * $Id: v23pcm.h 1.16 2005/01/28 16:10:17Z strevisany Exp $

 * $Log: v23pcm.h $
 * Revision 1.16  2005/01/28 16:10:17Z  strevisany
 * - Clip per SW-Workaround auch bei Linux
 * Revision 1.15  2004/10/08 10:06:27Z  strevisany
 * Revision 1.14  2003/06/30 12:47:10Z  strevisany
 * - CLIP Offhook nacht ETS 300659-2 implementiert
 * Revision 1.13  2003/05/12 08:02:32Z  strevisany
 * Revision 1.12  2003/05/08 16:20:45Z  strevisany
 * Revision 1.11  2002/11/27 11:44:27Z  strevisany
 * Revision 1.10  2002/11/26 16:31:05Z  strevisany
 * Revision 1.9  2001/08/15 11:42:39Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.8  2000/11/07 13:44:22Z  Strevisany
 * DUSLIC Unterst¸tzung
 * Revision 1.7  2000/03/02 13:09:52Z  Strevisany
 * CLIP mit Uhrzeit
 * Revision 1.6  1998/11/06 17:10:06Z  ooseven
 * CLIP V23 jetzt besser
 * Revision 1.5  1998/11/05 14:11:53  ooseven
 * Revision 1.4  1998/07/23 10:02:07  ooseven
 * def's geaendert
 * Revision 1.3  1998/06/11 15:11:12  ooseven
 * Versions ID's eingefuehrt
\*---------------------------------------------------------------------------*/
#ifndef _V23PCM_H_
#define _V23PCM_H_


#if defined(_V23CLIP_)
#if defined(BLKFN) || defined(__linux__)
#define _END_V23_       1 
#define _NOTEND_V23_    0
#define _V23_RET_       unsigned int 
#else /*--- #if defined(BLKFN) ---*/
#define _END_V23_
#define _NOTEND_V23_
#define _V23_RET_ void
#endif /*--- #else ---*/ /*--- #if defined(BLKFN) || defined(__linux__) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(_USE_UBIK2_AB_)
extern unsigned int V23PCM_Firq;
#endif /*--- #if defined(_USE_UBIK2_AB_) ---*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(ARM) || defined(BLKFN) || defined(__linux__)
extern _V23_RET_ V23sendFSK(void);
#endif /*--- #if defined(ARM) || defined(BLKFN) || defined(__linux__) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Sendstart(int Slotindex, unsigned char *data, int CLIP_OFFHOOK);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(_M_I86)
void V23SendstartTimer(void);
#endif /*--- #if defined(_M_I86) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int V23Sendrunning(int Slotindex);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Sendstop(int Slotindex);
#define V23SendstopAll() V23Deinit()

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int V23Init(void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void V23Deinit(void);
#endif /*--- #if defined(_V23CLIP_) ---*/

#if defined(_USE_FPGA_)
/*--------------------------------------------------------------------------------*\
 * CLIP V23 Callback in Routertabelle 
\*--------------------------------------------------------------------------------*/
unsigned short PCMRoute_v23_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void PCMRoute_v23_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
void PCMRoute_v23_boost(unsigned int boost);
#endif/*--- #if defined(_USE_FPGA_) ---*/
#endif /*_V23PCM_H_*/

