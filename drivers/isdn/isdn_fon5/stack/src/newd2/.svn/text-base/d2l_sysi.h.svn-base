/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_sysi.h 1.5 2006/02/20 15:46:50Z broesicke Draft $

    $Id: d2l_sysi.h 1.5 2006/02/20 15:46:50Z broesicke Draft $

    $Log: d2l_sysi.h $
    Revision 1.5  2006/02/20 15:46:50Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.4  2006/02/16 18:00:32Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.3  2005/06/29 08:38:45Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:33Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:35Z  broesicke
    Initial revision
    Revision 1.5  2005/03/17 09:14:29Z  broesicke
    Revision 1.4  2005/03/17 09:09:32Z  broesicke
    Revision 1.3  2005/03/16 06:51:59Z  broesicke
    dtrace
    Revision 1.2  2005/02/10 10:11:53Z  MPlein
    Neu von Bernd/Nils

\*-------------------------------------------------------------------------------------*/
#ifndef D1_D2L_H
#define D1_D2L_H

#ifdef __cplusplus
extern "C" {
#endif

#include "queues.h"
#include "li.h"
#include "_nqueue.h"
#include "mem_sub.h"

#if defined(D2L_NT)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _transfer_header {
    struct _kanal_transfer *Previous;  /*  */ 
    struct _kanal_transfer *Next;
    unsigned int      DataLength;
    unsigned int      Link;
    unsigned char     Kanal;     
};

struct _kanal_transfer {
    struct _transfer_header Header;
    unsigned char Data[0x10]; /*--- 16 + Blocksize ---*/
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Init(unsigned int BSize, unsigned int DSize);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Exit( void );
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (TRANSFER_DEBUG) && !defined (NDEBUG)
struct _kanal_transfer *_Transfer_Alloc(char *file, unsigned line);
#else
struct _kanal_transfer *Transfer_Alloc(void);
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Link(struct _kanal_transfer *Transfer);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Transfer_Unlink(struct _kanal_transfer *Transfer);

#else

#if defined(KILL_NT_MODE)
struct _transfer_header {
    struct _kanal_transfer *Previous;  /*  */ 
    struct _kanal_transfer *Next;
    unsigned int      DataLength;
    unsigned int      Link;
    unsigned char     Kanal;     
};

struct _kanal_transfer {
    struct _transfer_header Header;
    unsigned char Data[0x10]; /*--- 16 + Blocksize ---*/
};
#else
#include "transfer.h"
#endif

#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(KILL_NT_MODE)
struct _kanal_transfer *alloc_transfer_buf( void );
#endif


#ifdef __cplusplus
}
#endif

#endif    
