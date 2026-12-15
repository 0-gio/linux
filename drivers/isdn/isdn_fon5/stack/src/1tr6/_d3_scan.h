/*---------------------------------------------------------------------------*\

 * $Id: _d3_scan.h 1.3 1996/10/30 18:45:16Z HJORTMANN Rel $

 * $Log: _d3_scan.h $
 * Revision 1.3  1996/10/30 18:45:16Z  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.2  1996/07/09 18:09:15  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.1  1996/03/08 16:22:22  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _INC__D3SCAN

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * zu verarbeitende Messages vom Netz, Kodierung 1TR6
\*---------------------------------------------------------------------------*/
#define _D3_PROTOCOLL_N1        0x41    /* protocol discriminator */

#define _D3_MSG_ALERT           0x01
#define _D3_MSG_CALL_SENT       0x02
#define _D3_MSG_SETUP		0x05
#define _D3_MSG_CONN		0x07
#define _D3_MSG_SETUP_ACK	0x0D
#define _D3_MSG_CONN_ACK        0x0F
#define _D3_MSG_DISC            0x45
#define _D3_MSG_REL		0x4D
#define _D3_MSG_REL_ACK         0x5A
#define _D3_MSG_INFO            0x6D
#define _D3_MSG_FAC_REJ 	0x65

/*---------------------------------------------------------------------------*\
 * In diesen Messages vorkommende W-Elemente, Kodierung lt. 1TR6
\*---------------------------------------------------------------------------*/
#define _WSHIFT 		0x90
#define _WSHIFT_SINGLE		0x08
#define _WSHIFT_CODESET 	0x07

/*----- Codesatz 0 -----*/
#define _W_CAU                  0x08
#define _W_CAD			0x0c
#define _W_CHI			0x18
#define _W_NSF                  0x20
#define _W_DSP                  0x28
#define _W_OAD                  0x6c
#define _W_DAD                  0x70

/*-----  Codesatz 6 -----*/
#define _W_CIF			0x02
#define _W_DTE			0x03
#define _W_SIN			0x01
#define _W_CLS			0x07
#define _W_FSE                  0x05

/*---------------------------------------------------------------------------*\
 * Timerwerte fÅr die verschiedenen ZustÑnde
\*---------------------------------------------------------------------------*/
#define D3_T303                 4
#define D3_T304                 20
#define D3_T310                 120
#define D3_T313                 4
#define D3_T305                 4
#define D3_T308                 4
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define _INC__D3SCAN
#endif
