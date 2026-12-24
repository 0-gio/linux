/****************************************************************************
*                               Include files
****************************************************************************/
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/portdef.h"
#include "driver/os_src/interrup.h"
#include <linux/string.h>
#include <linux/jiffies.h>
#include "driver/os_src/kernel.h"
#include "driver/os_src/ierror.h"
#include "driver/os_src/error.h"
#include "driver/os_src/eedef.h"
#include "driver/os_src/rdbg.h"
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#if defined(USE_PCM_STATUS)
#define MAX_TRANSMIT_ERROR_COUNT 5          /*count of trasmit errors*/
#define TRANSMIT_ERROR_WINDOW (60*HZ)            /* in seconds */
#define MAX_DISCONTINUE_ERROR_COUNT 5      /*count of trasmit errors*/
#define DISCONTINUE_ERROR_WINDOW (60*60*HZ)          /* in seconds, if set to zero no window enabled, only max count relevance)*/
#endif
/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/



/****************************************************************************
*                            Global variables/const
****************************************************************************/

/****************************************************************************
*                            Local variables/const
****************************************************************************/

#if defined(USE_PCM_STATUS)
static uint16 usTransmitErrorCount = 0;
static uint32 ulTrasmitErrorTime = 0;
static uint16 usDiscontinueErrorCount = 0;
static uint32 ulDiscontinueErrorTime = 0;
static bool TransmitErrorMailTriggert = false;
static bool DiscontinueErrorMailTriggert = false;
#endif
/****************************************************************************
*                          Local Function prototypes
****************************************************************************/


/****************************************************************************
*                                Implementation
****************************************************************************/

#if defined(USE_PCM_STATUS)

void TransmitError(PanicReason reason)
{
    uint16 *errorCnt, maxErrorCnt;
    uint32 *startErroCapturing, errorWindow;

    switch(reason)
    {
        case TranferDisturbed:
            maxErrorCnt = MAX_TRANSMIT_ERROR_COUNT;
            errorWindow = TRANSMIT_ERROR_WINDOW;
            errorCnt = &usTransmitErrorCount;
            startErroCapturing = &ulTrasmitErrorTime;
            break;
        case MissingStatusMail:
            maxErrorCnt = MAX_DISCONTINUE_ERROR_COUNT;
            errorWindow = DISCONTINUE_ERROR_WINDOW;
            errorCnt = &usDiscontinueErrorCount;
            startErroCapturing = &ulDiscontinueErrorTime;
            break;
        default:
            DEB_ERR("Wrong Panic reason\n");
            return;
    }

    // start error capturing
    if(*errorCnt == 0)
    {
        *startErroCapturing = jiffies;
//         DEB_ERR("New run: Window:%u cnt:%d/%d\n", errorWindow, *errorCnt, maxErrorCnt);
    }

//     DEB_ERR("%s: current delta %u > window %u cnt: %d/%d %s\n",
//             reason == TranferDisturbed ? "TranferDisturbed":"MissingStatusMail",
//             jiffies - *startErroCapturing,
//             (*startErroCapturing + errorWindow) - *startErroCapturing,
//             *errorCnt,
//             maxErrorCnt,
//             DiscontinueErrorMailTriggert ? "mail triggerd":"");

    if(jiffies - *startErroCapturing >= errorWindow)
    {
//         DEB_ERR("%s: Restart capturing \n",reason == TranferDisturbed ? "TranferDisturbed":"MissingStatusMail");
        *startErroCapturing = jiffies;
        // 
        if(*errorCnt >= maxErrorCnt)
        {
            // make panic
            switch(reason)
            {
                case TranferDisturbed:
                    DEB_ERR("Disrupted communication to the STUB, probable reasons are: Mailchecksum wrong / Maillength wrong / missing Mail\n");
                    if(TransmitErrorMailTriggert)
                    {
                        TransmitErrorMailTriggert = false;
                        DEB_ERR("PANIC!!!!\n");
                        PANIC("PANIC: Disrupted communication to the STUB, probable reasons are: Mailchecksum wrong / Maillength wrong / missing Mail\n");
                    }
                    else
                    {
//                         DEB_ERR("Send Mail!!!!\n");
                        TransmitErrorMailTriggert = true;
                        print_pcm_status();
                        avm_DebugSignal(0);      /*--- "pushmail 2" -> ctlmgr ---*/
                    }
                    break;
                case MissingStatusMail:
                    DEB_ERR("Disrupted communication to the STUB, probable reasons are: no Status eMail from Stub received\n");
                    if(DiscontinueErrorMailTriggert)
                    {
                        DiscontinueErrorMailTriggert = false;
                        DEB_ERR("PANIC!!!!\n");
                        PANIC("PANIC: Disrupted communication to the STUB, probable reasons are: no Status eMail from Stub received\n");
                    }
                    else
                    {
//                         DEB_ERR("Send Mail!!!!\n");
                        DiscontinueErrorMailTriggert = true;
                        print_pcm_status();
                        avm_DebugSignal(0);      /*--- "pushmail 2" -> ctlmgr ---*/
                    }
                    break;
            }
            DEB_ERR("If next time the error count exceeds the threshold value, a panic will be triggerd.\n");
            *errorCnt = 0;
        }
        else
        {
            *errorCnt = 0;
            switch(reason)
            {
                case TranferDisturbed:
                    DEB_ERR("Disrupted communication to the STUB, probable reasons are: Mailchecksum wrong / Maillength wrong / missing Mail\n");
                    break;
                case MissingStatusMail:
                    DEB_ERR("Disrupted communication to the STUB, probable reasons are: no Status eMail from Stub received\n");
                    break;
            }
            print_pcm_status();
            avm_DebugSignal(0);      /*--- "pushmail 2" -> ctlmgr ---*/
//             DEB_ERR("%s: Error count not reached\n",reason == TranferDisturbed ? "TranferDisturbed":"MissingStatusMail");
        }
    }
    else
    {
        (*errorCnt)++;
//         DEB_ERR("%s: Error in window\n",reason == TranferDisturbed ? "TranferDisturbed":"MissingStatusMail");
    }
}
#endif /*USE_PCM_STATUS*/

