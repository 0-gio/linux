
#ifndef __arch_avm_reboot_status_puma6a_h__
#define __arch_avm_reboot_status_puma6a_h__

#define UPDATE_REBOOT_STATUS_TEXT            "(c) AVM 2016, Reboot Status is: Firmware-Update" \
                                             "(c) AVM 2016, Reboot Status is: Firmware-Update" \
                                             "(c) AVM 2016, Reboot Status is: Firmware-Update"
#define SOFT_REBOOT_STATUS_TEXT              "(c) AVM 2016, Reboot Status is: Software-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Software-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Software-Reboot"
#define NMI_REBOOT_STATUS_TEXT               "(c) AVM 2016, Reboot Status is: NMI-Watchdog" \
                                             "(c) AVM 2016, Reboot Status is: NMI-Watchdog" \
                                             "(c) AVM 2016, Reboot Status is: NMI-Watchdog"
#define SOFTWATCHDOG_REBOOT_STATUS_TEXT      "(c) AVM 2016, Reboot Status is: Software-Watchdog" \
                                             "(c) AVM 2016, Reboot Status is: Software-Watchdog" \
                                             "(c) AVM 2016, Reboot Status is: Software-Watchdog"
#define POWERON_REBOOT_STATUS_TEXT           "(c) AVM 2016, Reboot Status is: Power-On-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Power-On-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Power-On-Reboot"
#define TEMP_REBOOT_STATUS_TEXT              "(c) AVM 2016, Reboot Status is: Temperature-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Temperature-Reboot" \
                                             "(c) AVM 2016, Reboot Status is: Temperature-Reboot"

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *arch_get_mailbox(void){
    return NULL;
}
#endif /*--- #ifndef __arch_avm_reboot_status_puma6a_h__ ---*/
