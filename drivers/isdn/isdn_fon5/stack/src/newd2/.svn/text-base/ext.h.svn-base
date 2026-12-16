/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/ext.h 1.7 2006/10/16 11:25:23Z broesicke Exp $

    $Id: ext.h 1.7 2006/10/16 11:25:23Z broesicke Exp $

    $Log: ext.h $
    Revision 1.7  2006/10/16 11:25:23Z  broesicke
    Revision 1.6  2006/06/02 08:12:19Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.5  2005/07/04 09:44:57Z  strevisany
    Revision 1.4  2005/06/29 08:38:46Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:35Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/23 12:02:46Z  strevisany
    Revision 1.1  2005/03/17 09:50:37Z  broesicke
    Initial revision
    Revision 1.3  2005/02/10 10:12:01Z  MPlein
    Neu von Bernd/Nils
    Revision 1.8  2004/12/10 11:45:34Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.7  2004/11/18 14:14:08Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.6  2004/08/27 12:00:41Z  strevisany
    Revision 1.5  2004/06/01 11:49:32Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.4  2004/05/26 08:13:46Z  broesicke
    Revision 1.3  2004/05/25 11:31:29Z  broesicke
    Revision 1.2  2004/05/25 11:25:48Z  ugillieron
    Revision 1.1  2004/05/24 08:35:28Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _EXT_H
#define _EXT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "basetype.h"
#include  "channel.h"
#include "zugriff.h"
#include "memory.h"
#if defined(__linux__)
#include <linux/string.h>
#else
#include "string.h"
#endif
#ifdef ARM
#include "nucleus.h"
#define SCHED_WAIT( a ) NU_Sleep(a)
#define INLINE __inline
#else
#define         NU_SUSPEND                      0xFFFFFFFFUL
#define INLINE 
#endif

#if !defined(ALADIN4) && !defined(C_PASSIV)
#include "card.h"
#endif

#if !defined(PARAM_NOT_USED)
#define PARAM_NOT_USED(p) (p) = (p)
#endif

#if !defined(C_PASSIV)
#include "transfer.h"
#endif

#if !defined(ALADIN4) && !defined(C_PASSIV)
#include "clock.h"
#endif
#include "debug.h"

#define EOT (( unsigned ) -1 )
#define INVALID (( DWORD )( -1 ))

#define TRUE 1
#define FALSE 0

/* #define _USE_PRINTK_ */

#if !defined(C_PASSIV)
#define MALLOC  malloc
#define FREE free 
#else
#define MALLOC  CA_MALLOC
#define FREE    CA_FREE
#endif

#define MEMCPY memcpy
#define MEMSET memset
#define STRCPY strcpy

#define CALLBACK

#if defined( _USE_PRINTK_ ) 
#   undef min                       /* wird in include/linux/kernel.h definiert */ 
#   include <linux/kernel.h>
#   undef  D_PRINTF_D2L
#   define D_PRINTF_D2L( subid, level, params ) if ( BT_DebugLevel[DEBUG_ID_D2L][subid] >= (level)) printk params
#   define ASSERT( x ) ( void )(( x ) || ( printk( KERN_EMERG "assert: %s at %s (%d)\n", #x, __FILE__, __LINE__ ), 0 )) 
#else
#   define ASSERT( x ) ( void )(( x ) || ( CA_PRINTF( "assert: %s at %s (%d)\n", #x, __FILE__, __LINE__ ), 0 )) 
#endif

typedef ULONG  DWORD;
/* typedef ULONG  D2_HANDLE; */


#ifdef __cplusplus
}
#endif
#endif /* _EXT_H */
