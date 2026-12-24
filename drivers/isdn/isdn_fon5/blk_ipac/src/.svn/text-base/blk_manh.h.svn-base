/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_manh.h 1.1 2004/02/12 10:58:29Z NPansch Exp NPansch $
 *
 * $Log: blk_manh.h $
 * Revision 1.1  2004/02/12 10:58:29Z  NPansch
 * Initial revision
 * Revision 1.2  2000/08/04 09:23:13Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.1  1999/08/06 13:31:55Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

#ifndef _BLK_MANH_H
#define _BLK_MANH_H

/*---------------------------------------------------------------------------*\
 * Register-Zugriff
\*---------------------------------------------------------------------------*/
#if defined(CONTROLLER_FCPCI)
extern unsigned long CommandReg[2];
#endif

#define MANH_FIFO_32  32
#define MANH_FIFO_128 128

/*---------------------------------------------------------------------------*\
 * Register
\*---------------------------------------------------------------------------*/
#define MANH_RML       0x01    /* read  */

#define MANH_CMD       0x00    /* write */
#define MANH_XML       0x01
#define MANH_CNF       0x02

/*---------------------------------------------------------------------------*\
 * Register-Flags
\*---------------------------------------------------------------------------*/
/*--- status register (r) ---*/
#define MANH_STAT_XPR  0x00000080L    /* transmit pool ready       */
#define MANH_STAT_XDU  0x00000040L    /* transmit data underrun    */
#define MANH_STAT_RPR  0x00000020L    /* receive pool ready        */
#define MANH_STAT_RDO  0x00000010L    /* receive data overflow     */
#define MANH_STAT_RAB  0x00000008L    /* receive message aborted   */
#define MANH_STAT_VFR  0x00000004L    /* valid frame               */
#define MANH_STAT_CRC  0x00000002L    /* CRC check                 */
#define MANH_STAT_RME  0x00000001L    /* receive message end       */

/*--- receive message length register (r) ---*/
#define MANH_RML_MASK  0x0000FF00L    /* Bereich der Empfangslänge (RML) */

/*--- command register (w) ---*/
#define MANH_CMD_MASK  0x000000FFL    /* Bereich der Kommandos     */
#define MANH_CMD_XRS   0x00000080L    /* transmitter reset         */
#define MANH_CMD_RRS   0x00000020L    /* receiver reset            */
#define MANH_CMD_XME   0x00000001L    /* transmit message end      */

/*--- transmit message length register (r) ---*/
#define MANH_XML_MASK  0x0000FF00L    /* Bereich der Sendelänge (XML) */

/*--- config register (r/w) ---*/
#define MANH_CNF_MASK  0x00FF0000L    /* Konfigurations-Flags      */
#define MANH_CNF_FS1   0x00000020L    /* FIFO-Size:                */
#define MANH_CNF_FS0   0x00000010L    /*   00 = 32 ; 10 = 128      */
#define MANH_CNF_CCR1  0x00000008L    /* channel capacity register */
#define MANH_CNF_CCR0  0x00000004L    /*                           */
#define MANH_CNF_MDS   0x00000002L    /* mode select               */
#define MANH_CNF_ITF   0x00000001L    /* interframe time fill      */


#endif /* _BLK_MANH_H */
