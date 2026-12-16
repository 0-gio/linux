/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_manh.c 1.1 2004/02/12 10:58:30Z NPansch Exp NPansch $
 *
 * $Log: blk_manh.c $
 * Revision 1.1  2004/02/12 10:58:30Z  NPansch
 * Initial revision
 * Revision 1.4  2000/08/04 09:22:41Z  NPansch
 * - NP: Definition von assert() jetzt in basetype.h;
 *       Umbau / Ergänzungen für F!C PCI II
 * Revision 1.3  2000/06/30 07:32:07Z  NPansch
 * - NP: channel allocation (Festverbindung) vollständig implementiert
 * Revision 1.2  2000/04/06 08:01:19Z  NPansch
 * - NP: Einführung der Port-IO-Schnittstelle
 * Revision 1.1  1999/08/06 13:31:55Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "blk_manh.h"
#include "critical.h"
#include "debug.h"

#if defined(CONTROLLER_FCPCI)
unsigned long CommandReg[2];
#endif

/*---------------------------------------------------------------------------*\
 * Initialisierung des Manhattan
\*---------------------------------------------------------------------------*/
void Block_MANHInit(void)
{
    unsigned int ChanCnt;

    EnterCritical();
    for (ChanCnt = 0; ChanCnt < 2; ChanCnt++)
    {
        SET_DEVICE_WINDOW(CHANB_TO_DEVICE(ChanCnt));
#if defined(CONTROLLER_FCPCI)
        CommandReg[ChanCnt] = (MANH_CMD_RRS | MANH_CMD_XRS); /* Rx/Tx-IR aus */
        WRITE_DW_REG(Block_RegBase[ChanCnt], CommandReg[ChanCnt]);
#endif
#if defined(CONTROLLER_FCPNP)
        WRITE_REG(Block_RegBase[ChanCnt], (MANH_CMD_RRS | MANH_CMD_XRS));
#endif
    }
    LeaveCritical();

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: MANHATTAN init done\n");
#endif
}

/*---------------------------------------------------------------------------*\
 * Sender eines Kanals zurücksetzen
 * - muß geschützt (high priority) aufgerufen werden
\*---------------------------------------------------------------------------*/
void Block_MANHResetTx(unsigned int Chan)
{
    EnterCritical();
    SET_DEVICE_WINDOW(CHANB_TO_DEVICE(Chan));

#if defined(CONTROLLER_FCPCI)
    assert(Chan == 0 || Chan == 1);    /* Indizierung CommandReg sichern */
    CommandReg[Chan] |= MANH_CMD_XRS;    
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]);
    CommandReg[Chan] &= ~(MANH_CMD_XRS);
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]);
#endif
#if defined(CONTROLLER_FCPNP)
    WRITE_REG(Block_RegBase[Chan] + MANH_CMD, MANH_CMD_XRS);
    WRITE_REG(Block_RegBase[Chan] + MANH_CMD, 0);
#endif
    LeaveCritical();

    Block_TxBusy[Chan] = FALSE;       /* Tx ist nach Reset bereit zum Senden */
}

/*---------------------------------------------------------------------------*\
 * Sender / Empfänger eines Kanals zurücksetzen
\*---------------------------------------------------------------------------*/
void Block_MANHResetRxTx(unsigned int Chan)
{
    EnterCritical();
    SET_DEVICE_WINDOW(CHANB_TO_DEVICE(Chan));

#if defined(CONTROLLER_FCPCI)
    assert(Chan == 0 || Chan == 1);    /* Indizierung CommandReg sichern */
    CommandReg[Chan] |= (MANH_CMD_RRS | MANH_CMD_XRS);   
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]);
    CommandReg[Chan] &= ~(MANH_CMD_RRS | MANH_CMD_XRS);
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]);
#endif
#if defined(CONTROLLER_FCPNP)
    WRITE_REG(Block_RegBase[Chan] + MANH_CMD, (MANH_CMD_RRS | MANH_CMD_XRS));
    WRITE_REG(Block_RegBase[Chan] + MANH_CMD, 0);
#endif
    LeaveCritical();

    Block_TxBusy[Chan] = FALSE;       /* Tx ist nach Reset bereit zum Senden */
}

/*---------------------------------------------------------------------------*\
 * Betriebsart einstellen
\*---------------------------------------------------------------------------*/
static void SetMode(unsigned int   Chan, 
                    unsigned int   IdleFlags,
                    unsigned long* Mode)
{
    switch(Block_Proto[Chan])
    {
        case BLK_PROTO_TRANSP:
            /* Betriebsmodus: bittransparent */
            *Mode |= MANH_CNF_MDS;        /* MDS = 1 */
            break;

        case BLK_PROTO_HDLC:
            /* Betriebsmodus: transparent mit HDLC-Rahmen */
            *Mode &= ~(MANH_CNF_MDS);     /* MDS = 0 */
            if (IdleFlags == TRUE)
                *Mode |= MANH_CNF_ITF;    /* ITF = 1 */
            break;
    }  
}

/*---------------------------------------------------------------------------*\
 * Öffnen eines Kanals
\*---------------------------------------------------------------------------*/
void Block_MANHActivate(unsigned int Chan, unsigned int ChannelAlloc)
{
    unsigned long Mode = 0;

    EnterCritical();
    SetMode(Chan, TRUE, &Mode);
    /* channel allocation setzen:                          */
    /* CCR0 = 0: 64 kBit/s (default)   CCR0 = 1: 56 kBit/s */
    if (ChannelAlloc == 0x7F)          
    {
        Mode |= MANH_CNF_CCR0;    /* CCR0 = 1 */
    } 
    SET_DEVICE_WINDOW(CHANB_TO_DEVICE(Chan));
#if defined(CONTROLLER_FCPCI)
    if (Block_FCPCI2 == TRUE)
    {
        Mode |= MANH_CNF_FS1;    /* 128 Byte FIFO */
    }
    CommandReg[Chan] &= ~(MANH_CNF_MASK);                  /* reset config   */
    CommandReg[Chan] |= ((Mode << 16) & MANH_CNF_MASK);    /* Mode eintragen */
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]); 
#endif
#if defined(CONTROLLER_FCPNP)
    WRITE_REG(Block_RegBase[Chan] + MANH_CNF, (Mode & 0xFF));       
#endif
    LeaveCritical();
}

/*---------------------------------------------------------------------------*\
 * Schließen eines Kanals
\*---------------------------------------------------------------------------*/
void Block_MANHDeactivate(unsigned int Chan)
{
    unsigned long Mode = 0;

    EnterCritical();
    SetMode(Chan, FALSE, &Mode);
    SET_DEVICE_WINDOW(CHANB_TO_DEVICE(Chan));
#if defined(CONTROLLER_FCPCI)
    CommandReg[Chan] &= ~(MANH_CNF_MASK);                  /* reset config   */
    CommandReg[Chan] |= ((Mode << 16) & MANH_CNF_MASK);    /* Mode eintragen */
    WRITE_DW_REG(Block_RegBase[Chan], CommandReg[Chan]); 
#endif
#if defined(CONTROLLER_FCPNP)
    WRITE_REG(Block_RegBase[Chan] + MANH_CNF, (Mode & 0xFF));
#endif
    Block_MANHResetRxTx(Chan);
    LeaveCritical();
}

