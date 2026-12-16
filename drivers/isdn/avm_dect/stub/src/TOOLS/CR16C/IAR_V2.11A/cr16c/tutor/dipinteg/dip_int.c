/*
 *-----------------------------------------------------------------------------
 *                    NNN
 *           NN     N   NN
 *         NNNNN   N    NNN
 *        NNNNNNN       NNN      N a t i o n a l
 *       NNNN NNNN     NNNN
 *      NNNN   NNNN   NNNN     S e m i c o n d u c t o r   B. V.   (S i t e l)
 *     NNNN     NNNN NNNN
 *     NNN       NNNNNNN     T h e   N e t h e r l a n d s
 *     NNN    N   NNNNN
 *      NNN  N     NN
 *        NNN
 *
 * (C) Copyright National Semiconductor B.V., unpublished work, created 1998.
 * This computer program includes Confidential, Proprietary Information and
 * is a Trade Secret of National Semiconductor B.V.
 * All use, disclosure, and/or reproduction is prohibited unless authorized
 * in writing. All Rights Reserved.
 *
 *
 * $Workfile:   DIP_INT.C  $
 * =========================
 *
 * Created:   11/10/99 12:15      By : Michiel Helsloot
 * $Modtime      $
 * $Author       $
 * $Revision     $
 *
 *                
 * Module description:
 *    DIP_INT.C - Example project for new UDB & IAR users, showing integration
 *                of a DIP project into a CR16 project.
 *                
 *                While the DIP is running the DIP example program DIP_EXAM
 *                (toggles PD1 pin and generates interrupt after every toggle
 *                cycle), the CR16 reacts on the DIP interrupt by changing
 *                the length of the wait-cycles in the DIP code.
 *                The result is a sweeping square-waveform on PD1.
 *
 *                In this project there is also a macro-file inluded to
 *                illustrate the use of a couple of different user- and 
 *                system-macros available in the IAR C-SPY debugger.
 *                This macro-file will initialize C-SPY and the UDB so that 
 *                Realtime watching is enabled and the DIP will keep running
 *                when C-SPY freezes the CR16.
 *                This behaviour can be verified: when C-SPY freezes the CR16,
 *                The squarewave on PD1 will continue, but it will stop 
 *                sweeping, since this function is added by the CR16's ISR.
 *                
 *
 * Record of changes:
 * 
 * 11/10/99 12:15 - Michiel Helsloot : Version 1.0 - Original
 * $Log: dip_int.c $
 * Revision 1.7  2003/05/06 08:16:23Z  Mikael
 * Revision 1.6  2002/10/03 10:39:43  IDAH
 * Revision 1.5  2002/09/06 15:47:23  Herbertjan te Ronde
 * Revision 1.4  2001/11/29 10:58:57Z  Mikael
 * Revision 1.3  2001/11/29 09:14:26  Mikael
 * Revision 1.2  2001/11/29 06:39:38  Mikael
 * Revision 1.2  2000/05/28 09:41:04  IPEH
 *
 *-----------------------------------------------------------------------------
 */


/*========================== Include files ==================================*/
//#include "io.h"
#include "iosc14428.h"
#include "intrinsics.h"

#define BYTE unsigned char
#define WORD unsigned short
#define BOOL unsigned char
#define ADDR unsigned long

#define FALSE 0
#define TRUE  1

#ifdef USE_VIRTUAL_IO      // Defined in Project->Options->ICCCR16->#define
#include "stdio.h"
#endif /* USE_VIRTUAL_IO */


/*========================== Local macro definitions ========================*/
#define WNT    0x08
#define P_LDH  0xED

/*========================== Extern DIP symbols (from DIP assembler code) ===*/
extern WORD WAIT_H;
extern WORD WAIT_L;

extern WORD DIP_INIT_ROM;
extern WORD DIP_INIT;
extern WORD DIP_START;
extern WORD DIP_END;

/*========================== Local function prototypes ======================*/
void Init_Dip(void);

/*========================== Local data definitions =========================*/



static BYTE counter;       // Contains wait-time that is patched into DIP code
static BOOL int_occurred;


/*========================== Local function definitions =====================*/
/*
 *-----------------------------------------------------------------------------
 *
 * Syntax      void main(void)
 *
 * Description main()
 *                                  Intializes system and keeps checking if
 *                                  the ISR was called.
 *
 * Inputs      None
 *
 * Outputs     None
 *
 * Returns     None
 *
 * Notes       None
 *
 *-----------------------------------------------------------------------------
 */
void main(void)
{
   CLK_DIV_REG_bit.CLK_DIV     = 0x01;
   SET_FREEZE_REG_bit.FRZ_WDOG = 0x01;

   counter = 0;
   int_occurred = FALSE;
   
   Init_Dip();   

   /* Idle loop */ 
   for(;;)
   {
      if(int_occurred)
      {
         int_occurred = FALSE;
#ifdef USE_VIRTUAL_IO
         putchar('.');
#endif /* USE_VIRTUAL_IO */
      }
   }
}



/*
 *-----------------------------------------------------------------------------
 *
 * Syntax      void Init_Dip(void)
 *
 * Description Init_Dip()
 *                                  Intializes DIP, downloads DIP code into
 *                                  Sequencer Memory and starts DIP.
 *
 * Inputs      None
 *
 * Outputs     None
 *
 * Returns     None
 *
 * Notes       TmpDipData[] is an array containing DIP Code in hex form. The DIP
 *             code is linked to mem_address.
 *
 *-----------------------------------------------------------------------------
 */
void Init_Dip(void)
{
   volatile BYTE  dummy_read;
   WORD *mem_address;
   WORD *dip_address;
   WORD  index; 

   WORD size = ((long)&DIP_END - (long)&DIP_START) + 2;
   __disable_interrupt();

   /* Reset DIP */
   DIP_CTRL_REG_bit.URST = 1;
   
   /* Download DIP Code */   
   mem_address = (WORD*)&DIP_INIT_ROM;
   dip_address = (WORD*)&DIP_INIT;   
   
   for(index = 0; index < size; index += 1)
   {
     dip_address[index] = mem_address[index];
   }

   /* Clear Interrupt sources */
   dummy_read  = DIP_CTRL_REG_bit.DIP_INT_VEC;
   RESET_INT_PENDING_REG = 0xFF;
   
   /* Set priority */
   INT0_PRIORITY_REG_bit.DIP_INT_PRIO=0x07;
   
   /* Enable Interrupts */
   __set_PSR_I_bit();
   __enable_interrupt();
   
   /* Start DIP */
   DIP_CTRL_REG_bit.URST = 0;
}


/*
 *-----------------------------------------------------------------------------
 *
 * Syntax      __interrupt [DIP] void Dip_Isr(void)
 *
 * Description Dip_Isr()
 *                                  Interrupt Service Routine (ISR) for DIP
 *                                  interrupts. Increases number of slot-wait
 *                                  cycles for the DIP by patching WNT command
 *                                  into DIP code over the old WNT commands.
 *
 * Inputs      None
 *
 * Outputs     None
 *
 * Returns     None
 *
 * Notes       The WAIT_H_OFFS and WAIT_L_OFFS are inherited from the dip_exam 
 *             assembler file. 
 *
 *-----------------------------------------------------------------------------
 */

#pragma vector=DIP_INT
__interrupt void Dip_Isr(void)
{
   volatile BYTE dummy_read;
   WORD patchOpcode;
   
   RESET_INT_PENDING_REG_bit.DIP_INT_PEND = 1;
   /* 
    * Clear DIP Interrupt Vector bits with
    * dummy read, otherwise no more interrupts
    * will come through
    */
   dummy_read  = DIP_CTRL_REG_bit.DIP_INT_VEC;
         
   counter = (counter + 1) & 0x3f;

   if( counter >= 0x3f )   
     counter = 0;
     
   int_occurred = TRUE;

   /* create the opcode to patch */
   patchOpcode = (WNT<<8) | counter;
   
   /* Patch first WNT instruction in DIP code */
   WAIT_H = patchOpcode;


   /* Patch second WNT instruction in DIP code */
   WAIT_L = patchOpcode;
}

