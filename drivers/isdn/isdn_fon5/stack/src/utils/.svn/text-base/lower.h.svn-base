/*---------------------------------------------------------------------------*\

 * $Id: lower.h 1.17 2006/05/30 10:12:40Z strevisany Exp $

 * $Log: lower.h $
 * Revision 1.17  2006/05/30 10:12:40Z  strevisany
 * - Sourceabgleich
 * Revision 1.16  2004/09/14 12:59:38Z  strevisany
 * - Es gibt auch noch 16Bit Plattform!
 * Revision 1.15  2004/09/14 09:57:35Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung für den CAPI-Filter-Treiber
 * Revision 1.14  2004/08/06 10:57:42Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.13  2003/07/16 09:20:42Z  mpommerenke
 * Revision 1.12  2002/11/19 08:18:52Z  mpommerenke
 * - MaPom: Anpassungen für BLKFN
 * Revision 1.11  2002/11/15 12:17:37Z  mpommerenke
 * - MaPom: Anpassungen für DSL_2AB
 * Revision 1.10  2001/10/11 14:02:20Z  MPommerenke
 * Revision 1.9  2000/10/25 11:45:40Z  MPommerenke
 * - MaPom: add CA_Wakeup()
 * Revision 1.8  2000/03/08 08:57:13Z  HJOrtmann
 * - HJO/MaPom: für _transputer neu: CA_PREPARE_NCCI
 * Revision 1.7  2000/02/15 10:41:42Z  HJOrtmann
 * - HJO: CA_Malloc im Debugfall mit Sourceangabe
 * Revision 1.6  1999/09/08 10:24:48Z  MPommerenke
 * - MaPom: RTOS korrektur
 * Revision 1.5  1999/09/06 14:27:21Z  MPommerenke
 * - MaPom: defines für C4 in RTOS/C4 geändert
 * Revision 1.4  1999/06/11 13:10:38Z  MPommerenke
 * - MaPom: printf prüfungen bei CA_PRINTF (nur C4)
 * Revision 1.3  1996/10/28 15:59:43  HJORTMANN
 * - HJO/JOSH: neue b1nie lib Version
 * Revision 1.2  1996/09/09 11:07:14  HJORTMANN
 * - HJO/JOSH: CA_NEW_NCCI erh„lt zus„tzlich die Blocksize
 * Revision 1.1  1996/03/08 16:22:37  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _lower20_h
#define _lower20_h

#ifdef __cplusplus
extern "C" {
#endif

#if defined(C4)
/*---------------------------------------------------------------------------*\
 * Aufwecken des Hosts
\*---------------------------------------------------------------------------*/
void CA_Wakeup(void);
#endif /*--- #if defined(C4) ---*/

/*-----------------------------##########################*/
void CA_INIT (unsigned Len, void (* Register) (void *adata, unsigned ApplId),
                            void (* Release) (void * adata),
                            void (* Down) (void));

char __far * CA_PARAMS (void);

/*-----------------------------##########################*/
#if defined(AMA_OS)
void CA_IndicateVersion(char* Version);
int CA_GET_MESSAGE_EX (unsigned char __far * Msg, unsigned int MaxLen);
#else
int CA_GET_MESSAGE (unsigned char __far * Msg);
#endif 
void CA_PUT_MESSAGE (unsigned char __far * Msg);

unsigned char __far *CA_NEW_DATA_B3_IND (unsigned ApplId, unsigned long NCCI, unsigned Index);
void CA_FREE_DATA_B3_REQ (unsigned ApplId, unsigned char __far *data);

#if defined(_transputer)
void *CA_PREPARE_NCCI(unsigned int ApplId);
void CA_UNPREPARE_NCCI(unsigned int ApplId, void* PreparedNCCI);
int CA_NEW_NCCI (unsigned ApplId, unsigned long NCCI, unsigned WindowSize, unsigned BlkSize, void *PreparedNCCI);
#else
int CA_NEW_NCCI (unsigned ApplId, unsigned long NCCI, unsigned WindowSize, unsigned BlkSize);
#endif
void CA_FREE_NCCI (unsigned ApplId, unsigned long NCCI);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if (defined(ARM) || defined(BLKFN)) && !defined(C4)
#define WAKEEVENT_TIMER           0x01
#define WAKEEVENT_MESSAGEFROM_OS  0x02
#define WAKEEVENT_MESSAGEFROM_BLK 0x04

void CA_Schedule_Init(void);
void CA_Schedule_Event(unsigned int);
unsigned int CA_Schedule_Wait(void);

#endif /*--- #if (defined(ARM) || defined(BLKLFN)) && !defined(C4) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined (NDEBUG)
void *_CA_MALLOC (unsigned size, char *file, int line);
void _CA_FREE (void *p, char *file, int line);
#define CA_MALLOC(s)	_CA_MALLOC(s,__FILE__, __LINE__)
#define CA_FREE(p)	_CA_FREE(p,__FILE__, __LINE__)
#else
void *CA_MALLOC (unsigned);
void CA_FREE (void *);
#endif

#ifndef MSEC_PER_SEC
#define MSEC_PER_SEC 1000l
#endif/*--- #ifndef MSEC_PER_SEC ---*/
unsigned long CA_MSEC (void);

/*-----------------------------##########################*/
unsigned CA_KARTE (void);
unsigned CA_BLOCKSIZE (unsigned ApplId);
unsigned CA_WINDOWSIZE (unsigned ApplId);

/*-----------------------------##########################*/
void *CA_APPLDATA (unsigned ApplId);
typedef struct {
    unsigned Nr;
    char *Buffer;
    } __ApplsFirstNext;
typedef __ApplsFirstNext *_ApplsFirstNext;
_ApplsFirstNext CA_APPLDATA_FIRST (_ApplsFirstNext s);
_ApplsFirstNext CA_APPLDATA_NEXT (_ApplsFirstNext s);

/*-----------------------------##########################*/
void CA_PUTS (char *);
void CA_PUTI (int);
void CA_PUTL (long);
void CA_PUTC (char);
void CA_PUTNL (void);

#if !defined(__linux__)
#if defined(RTOS) && !defined(_transputer) && defined(ARM)
#pragma check_printf_formats
void CA_PRINTF (char *, ...);
#pragma no_check_printf_formats
#else /*--- #if defined(RTOS) && !defined(_transputer) && defined(ARM) ---*/
void CA_PRINTF (const char *, ...);
#endif /*--- #else ---*/ /*--- #if defined(RTOS) && !defined(_transputer) && defined(ARM) ---*/
#endif/*--- #if !defined(__linux__) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#ifndef _CA_RESTARTTIMER_T_
#define _CA_RESTARTTIMER_T_
typedef enum {
    CA_TIMER_END = 0,
    CA_TIMER_RESTART = 1
} CA_RESTARTTIMER;
#endif /*--- #ifndef _CA_RESTARTTIMER_T_ ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int CA_TIMER_NEW (unsigned MaxTimer);
void CA_TIMER_DELETE (void);
int CA_TIMER_START (unsigned index,
                    unsigned long TimeoutValue,
                    void __far *     param,
                    CA_RESTARTTIMER (*f)(void __far * param));
int CA_TIMER_STOP (unsigned index);
void CA_TIMER_POLL (void);

#ifdef __cplusplus
}
#endif
#endif
