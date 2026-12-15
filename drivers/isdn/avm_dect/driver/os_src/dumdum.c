#include <linux/module.h>
#include "driver/os_src/projcfg.h"
#include "driver/dect_src/idspctrl.h"
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include "driver/os_src/dect_debug.h"
#endif


//***************************************
//*
//***************************************
#if !defined(NDEBUG)
#define EMTPY_TASK( ti, t, d)\
        void ti(void){} \
        void t(uint8 *MailPtr){printk("Empty Task called %s. Primitive=%s\n", d, get_primitive_name((MailPtr[1] << 8) | MailPtr[0]));}
#else
#define EMTPY_TASK( ti, t, d)\
        void ti(void){} \
        void t(uint8 *MailPtr){MailPtr = MailPtr;}
#endif
//#ifdef PROJCFG_SMS_INCLUDED
// EMTPY_TASK( SmsStorageTaskInit ,  SmsStorageTask     , "SmsStorageTask"     )
// EMTPY_TASK( SmsCtrlTaskInit    ,  SmsCtrlTask        , "SmsCtrlTask"        )
// EMTPY_TASK( SmsTlTaskInit      ,  SmsTlTask          , "SmsTlTask"          )
// EMTPY_TASK( SmsDllTaskInit     ,  SmsDllTask         , "SmsDllTask"         )
// EMTPY_TASK( SmsTl2TaskInit     ,  SmsTl2Task         , "SmsTl2Task"         )
// EMTPY_TASK( SmsDll2TaskInit    ,  SmsDll2Task        , "SmsDll2Task"        )
// EMTPY_TASK( FskDrvTaskInit     ,  FskDrvTask         , "FskDrvTask"         )
// EMTPY_TASK( SmsPP2FPTaskInit   ,  SmsPP2FPTask       , "SmsPP2FPTask"       )
//#endif
 EMTPY_TASK(BsMmiTaskInit       ,  BsMmiTask          , "BsMmiTask"          )
 EMTPY_TASK(PageTaskInit        ,  PageTask           , "PageTask"           )
// EMTPY_TASK( KeyboardTaskInit   ,  KeyboardTask       , "KeyboardTask"       )
// EMTPY_TASK( Led_TaskInit       ,  Led_Task           , "Led_Task"           )
//#ifndef AVM_STUB
// EMTPY_TASK( FpAudiotaskInit    ,  FpAudioTask        , "FpAudioTask"        )
// EMTPY_TASK( PhbTaskInit        ,  PhbTask            , "PhbTask"            )
//#endif
//#if defined(USE_CHARGER)
// EMTPY_TASK( FpChargerTaskInit  ,  FpChargerTask      , "FpChargerTask"      )
//#endif
// EMTPY_TASK( SpeakerPhoneInit   ,  SpeakerPhone       , "SpeakerPhone"       )
