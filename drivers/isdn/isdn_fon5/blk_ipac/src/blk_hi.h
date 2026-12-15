/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_hi.h 1.3 2001/11/08 09:29:03Z NPansch Exp $
 *
 * $Log: blk_hi.h $
 * Revision 1.3  2001/11/08 09:29:03Z  NPansch
 * - NP: F!PCMCIA: Endlosschleife bei Hot-Unplug vermeiden, weil dabei das
 *       STAR-Register fest auf 0xFF steht
 * Revision 1.2  1999/11/17 11:37:07Z  NPansch
 * - NP: Ergänzungen für FRITZ!Card PCMCIA eingefügt
 * Revision 1.1  1999/08/06 13:27:21Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * gemeinsame Konstantendefinitionen, die bei HSCX und ISAC gleich sind
\*---------------------------------------------------------------------------*/ 

#ifndef _BLK_HI_H
#define _BLK_HI_H

#ifndef MEM_ADJUST
#if defined(CONTROLLER_B1)
#define MEM_ADJUST(q) (q<<2)
#endif 
#if defined(CONTROLLER_FCC) || defined(CONTROLLER_FPCMCIA)
#define MEM_ADJUST(q) (q)
#endif
#endif

/*---------------------------------------------------------------------------*\
 * Register-Zugriff
\*---------------------------------------------------------------------------*/
#define HI_READ_REG(c,r)    (READ_REG(Block_RegBase[(c)] + (r)))
#define HI_WRITE_REG(c,r,v) (WRITE_REG(Block_RegBase[(c)] + (r), (v)))
#define HI_WRITE_CMD(c,v)   { while (((c) != CHAN_D) && (HI_READ_REG((c), HI_STAR) & (STAR_XDOV | STAR_CEC)) == STAR_CEC) {}; \
                                if (((c) == CHAN_D) || !(HI_READ_REG((c), HI_STAR) & STAR_CEC)) \
                                    HI_WRITE_REG((c), HI_CMDR, (v)); }
#define HI_READ_FIFO(c)     (READ_REG(Block_FifoBase[(c)]))
#define HI_WRITE_FIFO(c,v)  (WRITE_REG(Block_FifoBase[(c)], (v)))

#define HI_FIFO_SIZE        32

/*---------------------------------------------------------------------------*\
 * Register
\*---------------------------------------------------------------------------*/
#define HI_ISTA     (MEM_ADJUST(0x00))    /* interupt status                 */
#define HI_STAR     (MEM_ADJUST(0x01))    /* status                          */
#define HI_CMDR     (MEM_ADJUST(0x01))    /* command                         */
#define HI_EXIR     (MEM_ADJUST(0x04))    /* extended interupt               */
#define HI_RBCL     (MEM_ADJUST(0x05))    /* receive byte count low          */
#define HI_RSTA     (MEM_ADJUST(0x07))    /* receive status                  */

/*---------------------------------------------------------------------------*\
 * Register-Flags
\*---------------------------------------------------------------------------*/

/*--- interrupt status register (r) ---*/
#define ISTA_RME    0x80
#define ISTA_RPF    0x40
#define ISTA_RSC    0x20
#define ISTA_XPR    0x10

/*--- interrupt mask register (rw) ---*/
#define MASK_RME    0x80
#define MASK_RPF    0x40
#define MASK_RSC    0x20
#define MASK_XPR    0x10

/*--- status register (r) ---*/
#define STAR_XDOV	0x80
#define STAR_XFW	0x40
#define STAR_XRNR	0x20
#define STAR_RRNR	0x10
#define STAR_CEC	0x04

/*--- command register (rw) ---*/
#define CMDR_RMC	0x80
#define CMDR_RRES	0x40
#define CMDR_RNR	0x20 
#define CMDR_STI	0x10
#define CMDR_XTF	0x08
#define CMDR_XIF	0x04
#define CMDR_XME	0x02
#define CMDR_XRES	0x01

/*--- extended interrupt register (r) --*/
#define EXIR_XMR    0x80
#define EXIR_XDU    0x40
#define EXIR_PCE    0x20
#define EXIR_RFO    0x10

/*--- receive status register (r) ---*/
#define RSTA_VFR    0x80
#define RSTA_RDO	0x40
#define RSTA_CRC    0x20
#define RSTA_RAB	0x10

#endif /* _BLK_HI_H */
