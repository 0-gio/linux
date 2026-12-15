#include <linux/module.h>
#include "driver/os_src/projcfg.h"
#include "driver/os_src/osdef.h"
#include <linux_avm_dect_api.h>
#include <primitiv.h>
#include "driver/os_src/kernel.h"
#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/dect_debug.h"
#include <linux/semaphore.h>
#include <linux/slab.h>
#include "driver/os_src/main.h"
#endif
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
typedef void (*avm_uicp_rx_routine) (unsigned char* Data, unsigned int Length);
avm_uicp_rx_routine             UicpRxCallback = 0;
#endif //PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#if 0
void Hexdump
( char*                         Header,
  unsigned char*                Buffer,
  unsigned int                  Length
)
{
    unsigned int                Index;

    DEB_TRC("[DECT_UICP]:%s (Len=%d)\n[DECT_UICP]:", Header, Length);
    for (Index=0; Index < Length; Index++)
    {
        DEB_TRC("%02x ", Buffer[Index]);
    }
    DEB_TRC("\n");
}
#else
#define Hexdump(Header, Buffer, Length)
#endif

//******************************************************************************************
//* return 0: Erfolgreich
//*        -1: ProgramId != 0x00
//*        -2: Parameter Länge & Busmail-Länge stimmen nicht
//*        -3: BusMail-Länge < 4 Byte
//*        -4: ProgramId != 0x00
//*        -5: Keine Initialisierung bisher
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
unsigned int avm_dect_if_tx
( unsigned char*                Data,
  unsigned int                  Length
)
{
    TaskIdentifier              ZielTaskId;
    TaskIdentifier              OrgCurrentTask = CurrentTask;

    Hexdump("AvmDectIfTx()", Data, Length);
    if (! UicpRxCallback)
    {
        return -5;
    }
    ZielTaskId = *Data++;
    Length--;
    // Was für eine Task bin ich?
    CurrentTask = LINETASK;
    Hexdump("SendMail()", Data, Length);
    SendMail(ZielTaskId, Length, Data);
    CurrentTask = OrgCurrentTask;
    avm_dect_trigger_thread (AVM_DECT_SIGNAL_SRC_FROM_USER);
    return 0;
}
#endif //PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
void DspSendMailToHost
( uint8*                        Data,
  uint32                        Length
)
{
//    DEB_TRC("[DECT_UICP] MAIL from %s Primitive=%s(%02x)\n", get_task_name(CurrentTask), get_primitive_name((HostMail[1] << 8) | HostMail[0]), (HostMail[1] << 8) | HostMail[0]);
    // BUSMail(FrameChar + Length + Header) + Mail(MailLength) + BUSMail(Checksum)
    if (UicpRxCallback == 0)
    {
        Free(Data);
        return;
    }
    // BusMail(FrameChar + Length + Header) + Mail(ProgramId + TaskId + MailbodyWithPrimitive) + BusMail(Checksum)
    Hexdump("DspSendMailToHostRxCallback()", Data, Length);
    (*UicpRxCallback)(Data, Length);
    Free(Data);
}
#endif // PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
unsigned int avm_dect_if_init
(avm_uicp_rx_routine            AvmUicpRxCallback)
{
    UicpRxCallback = AvmUicpRxCallback;
    return 0;
}
#endif // PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
void avm_dect_if_deinit(void)
{
    UicpRxCallback = 0;
}
#endif // PROTOCOL_AVM_EXT
//******************************************************************************************
//*
//******************************************************************************************
#ifdef PROTOCOL_AVM_EXT
EXPORT_SYMBOL (avm_dect_if_init);
EXPORT_SYMBOL (avm_dect_if_deinit);
EXPORT_SYMBOL (avm_dect_if_tx);
#endif // PROTOCOL_AVM_EXT
