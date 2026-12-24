/*--------------------------------------------------------------------------------------*\

    $Id: ab_arm.c 1.12 2005/03/14 12:49:24Z strevisany Exp $

    $Log: ab_arm.c $
    Revision 1.12  2005/03/14 12:49:24Z  strevisany
    Revision 1.11  2004/07/05 09:25:51Z  ugillieron
    Revision 1.10  2004/06/07 14:12:16Z  ugillieron
    Revision 1.9  2003/03/06 18:17:40Z  strevisany
    Revision 1.8  2003/03/06 12:46:57Z  strevisany
    Revision 1.7  2002/11/26 15:58:49Z  strevisany
    - V23 jetzt auch bei DuSlic von 'Hand'
    Revision 1.6  2002/11/20 12:10:23Z  strevisany
    - Workaround für BT-SP: Keine XSC's schalten!
    Revision 1.5  2002/02/13 09:59:50Z  mpommerenke
    - MaPom: malloc -> BT_Alloc, free -> BT_Free
    Revision 1.4  2001/11/19 14:45:35Z  MPommerenke
    - Mapom/Sven: Task Controll
    Revision 1.3  2001/10/01 16:49:47Z  strevisany
    Revision 1.2  2001/10/01 16:47:37Z  strevisany
    Revision 1.1  2001/08/15 11:17:06Z  Strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#include "card.h"
#if defined(ALADIN3) || (defined(BT_ACCESS) && !defined(AP_UBIK2))
#include "ubik.h"
#endif
#include "nucleus.h"
#include "system.h"
#include "debug.h"
#include "assert.h"
#include "capidef.h"
#include "analogab.h"
#include "critical.h"
#include "memory.h"


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
NU_TASK         _Analog_Task;
NU_SEMAPHORE    Analog_Sema;
static int InitDone;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_Task(void) {
    STATUS Status;
    for( ;; ) {
        Status = NU_Obtain_Semaphore(&Analog_Sema, 1); /*--- 1 time tick == 10ms timeout ---*/
        assert(Status == NU_SUCCESS || Status == NU_TIMEOUT);
        HandleAnalog();
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if 0
void Analog_Codec_Int(void) {
    if (InitDone == 0x0815aa55) {
        STATUS Status;
        Status = NU_Release_Semaphore(&Analog_Sema);
        assert(Status == NU_SUCCESS);
    }
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Init(void) {
    void     *Pointer;
    STATUS    Status;

    if (InitDone != 0x0815aa55) {
        InitDone = 0x0815aa55;

        Status = NU_Create_Semaphore(&Analog_Sema, "S_DUSLIC", 0, NU_PRIORITY);
        assert(Status == NU_SUCCESS);

        Pointer = BT_Malloc(DUSLIC_TASK_STACK_SIZE);
        assert(Pointer);

        Status = NU_Create_Task(&_Analog_Task, "T_DUSLIC", (VOID (*)(UNSIGNED, VOID *))Analog_Task,
                                0, NULL, Pointer, DUSLIC_TASK_STACK_SIZE, DUSLIC_TASK_PRIO, 0, NU_PREEMPT, NU_START);
        assert(Status == NU_SUCCESS);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Activate(void) {
}

#if defined(ALADIN3) || (defined(BT_ACCESS) && !defined(AP_UBIK2))
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define FIRST_FREE_XSC 0x06
#define MAX_USEABLE_XSC 2
unsigned int Analog_CPU_InitXSC(unsigned int Codec_Slots) {
    if (Codec_Slots > 0) {
        /* switch B1 from Master to Slave and back*/
        *UBIK_XSC(0) = 0x02000100;
        *UBIK_XSC(1) = 0x01000200;
        /* switch B2 from Master to Slave and back*/
        *UBIK_XSC(2) = 0x02010101;
        *UBIK_XSC(3) = 0x01010201;
        /* switch Slot2 (MON0) from Master to Slave*/
        *UBIK_XSC(4) = 0x02020102;
    } else {
        /* switch off */
        *UBIK_XSC(0) = 0x00000000;
        *UBIK_XSC(1) = 0x00000000;
        *UBIK_XSC(2) = 0x00000000;
        *UBIK_XSC(3) = 0x00000000;
        *UBIK_XSC(4) = 0x00000000;
    }
    /* switch off */
    *UBIK_XSC(5) = 0x00000000;
    *UBIK_XSC(6) = 0x00000000;
    *UBIK_XSC(7) = 0x00000000;
    return MAX_USEABLE_XSC;
}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Off(char XSC_Slot) {
    *UBIK_XSC(XSC_Slot + FIRST_FREE_XSC) = 0x00000000;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Write(unsigned char Rx, unsigned char Tx, char XSC_Slot) {
    *UBIK_XSC(XSC_Slot + FIRST_FREE_XSC) = (unsigned int)(SC_DESTINATION_MASTER |
                                            (((unsigned long)Tx) << SC_DESTINATION_SLOTSHIFT) |
                                            SC_SOURCE_MASTER |
                                            (((unsigned long)Rx) << SC_SOURCE_SLOTSHIFT));
}

#endif
