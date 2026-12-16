/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_hscx.h 1.3 2001/11/08 09:29:04Z NPansch Exp $
 *
 * $Log: blk_hscx.h $
 * Revision 1.3  2001/11/08 09:29:04Z  NPansch
 * - NP: F!PCMCIA: Endlosschleife bei Hot-Unplug vermeiden, weil dabei das
 *       STAR-Register fest auf 0xFF steht
 * Revision 1.2  1999/11/17 11:37:07Z  NPansch
 * - NP: Ergänzungen für FRITZ!Card PCMCIA eingefügt
 * Revision 1.1  1999/08/06 13:29:08Z  NPansch
 *
\*---------------------------------------------------------------------------*/

#ifndef _BLK_HSCX_H
#define _BLK_HSCX_H

#if defined(CONTROLLER_B1)
#define MEM_ADJUST(q) (q<<2)
#endif
#if defined(CONTROLLER_FCC) || defined(CONTROLLER_FPCMCIA)
#define MEM_ADJUST(q) (q)
#endif

/*---------------------------------------------------------------------------*\
 * Register-Zugriff
\*---------------------------------------------------------------------------*/
#define HSCX_READ_REG(c,r)    (READ_REG(Block_RegBase[(c)] + (r)))
#define HSCX_WRITE_REG(c,r,v) (WRITE_REG((Block_RegBase[(c)] + (r)), (v)))
#define HSCX_WRITE_CMD(c,v)   { while ((HSCX_READ_REG((c), HSCX_STAR) & (STAR_XDOV | STAR_CEC)) == STAR_CEC) {}; \
                                if (!(HSCX_READ_REG((c), HSCX_STAR) & STAR_CEC)) \
                                    HSCX_WRITE_REG((c), HSCX_CMDR, (v)); }

#define HSCX_FIFO_SIZE        32

/*---------------------------------------------------------------------------*\
 * Register
\*---------------------------------------------------------------------------*/
#define    HSCX_ISTA   (MEM_ADJUST(0x00))
#define    HSCX_MASK   (MEM_ADJUST(0x00))
#define    HSCX_STAR   (MEM_ADJUST(0x01))
#define    HSCX_CMDR   (MEM_ADJUST(0x01))	
#define    HSCX_MODE   (MEM_ADJUST(0x02))
#define    HSCX_TIMR   (MEM_ADJUST(0x03))
#define    HSCX_EXIR   (MEM_ADJUST(0x04))
#define    HSCX_XAD1   (MEM_ADJUST(0x04))
#define    HSCX_RBCL   (MEM_ADJUST(0x05))
#define    HSCX_XAD2   (MEM_ADJUST(0x05))
#define    HSCX_RSTA   (MEM_ADJUST(0x07))
#define    HSCX_RAH2   (MEM_ADJUST(0x07))
#define    HSCX_RAL1   (MEM_ADJUST(0x08))
#define    HSCX_RHCR   (MEM_ADJUST(0x09))
#define    HSCX_RAL2   (MEM_ADJUST(0x09))
#define    HSCX_XBCL   (MEM_ADJUST(0x0A))
#define    HSCX_BGR	   (MEM_ADJUST(0x0B))
#define    HSCX_CCR2   (MEM_ADJUST(0x0C))
#define    HSCX_RLCR   (MEM_ADJUST(0x0E))
#define    HSCX_CCR1   (MEM_ADJUST(0x0F))
#define    HSCX_TSAX   (MEM_ADJUST(0x10))
#define    HSCX_TSAR   (MEM_ADJUST(0x11))
#define    HSCX_XCCR   (MEM_ADJUST(0x12))
#define    HSCX_RCCR   (MEM_ADJUST(0x13))

/*---------------------------------------------------------------------------*\
 * Register-Flags
\*---------------------------------------------------------------------------*/

/*--- interrupt status register (r) ---*/
#define HSCX_ISTA_ICA		0x04
#define HSCX_ISTA_EXA		0x02
#define HSCX_ISTA_EXB		0x01

/*--- extended interrupt register (r) ---*/
#define HSCX_EXIR_CSC		0x08
#define HSCX_EXIR_RFS		0x04

/*--- mode register (r/w) ---*/
#define HSCX_MODE_MDS1		0x80
#define HSCX_MODE_MDS0		0x40
#define HSCX_MODE_ADM		0x20
#define HSCX_MODE_TMD		0x10
#define HSCX_MODE_RAC		0x08
#define HSCX_MODE_RTS		0x04
#define HSCX_MODE_TRS		0x02
#define HSCX_MODE_TLP		0x01

#define HSCX_MODE_TRANSP    MODE_MDS1						   /* transp. mode */
#define HSCX_MODE_XTRANSP0  (MODE_MDS1 | MODE_MDS0)	   /* extended transp mode */
#define HSCX_MODE_XTRANSP1  (MODE_MDS1 | MODE_MDS0 | MODE_ADM)
#define HSCX_MODE_NOAUTO    MODE_MDS0					 /* non auto HDLC mode */
#define HSCX_MODE_TWOBYTES  MODE_ADM		   /* HDLC 2 byte address mode */
#define HSCX_MODE_HIBYTE    MODE_ADM 			/* transp. hi byte recognition */

/*--- channel configuration register 2 (r/w) ---*/
#define CCR2_SOC1			0x80
#define CCR2_SOC0			0x40
#define CCR2_XCS0			0x20
#define CCR2_RCS0			0x10
#define CCR2_TIO			0x08
#define CCR2_CIE			0x04
#define CCR2_RIE			0x02
#define CCR2_DIV			0x01

/*----- channel configuration register 0 (r/w) -----*/
#define CCR1_PU 			0x80
#define CCR1_SC1			0x40
#define CCR1_SC0			0x20
#define CCR1_ODS			0x10
#define CCR1_ITF			0x08
#define CCR1_CM2			0x04
#define CCR1_CM1			0x02
#define CCR1_CM0			0x01

#define CCR1_CM5            (CCR1_CM2 | CCR1_CM0)       /* Clock mode 5 */

/*--- time-slot assignment transmit register (w) ---*/
#define TSAX_XCS2           0x02
#define TSAX_XCS1           0x01

/*--- time-slot assignment receive register (w) ---*/
#define TSAR_RCS2           0x02
#define TSAR_RCS1           0x01


#endif /* _BLK_HSCX_H */
