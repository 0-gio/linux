#ifndef _LINUX_AVM_PA_ARBITER_H
#define _LINUX_AVM_PA_ARBITER_H

#include <linux/types.h>
#include <linux/list.h>
#include <linux/kernel.h>
#include <linux/avm_pa.h>
#include <linux/avm_pa_intern.h>
#include <linux/avm_pa_hw.h>

#define HW_PA_CAPABILITY_BRIDGING (1 << 0)
#define HW_PA_CAPABILITY_ROUTING  (1 << 1)
#define HW_PA_CAPABILITY_LAN2WAN  (1 << 2)
#define HW_PA_CAPABILITY_LAN2LAN  (1 << 3)
#define HW_PA_DISABLED  		  (1 << 4)

struct avm_hardware_pa_instance {
    struct list_head list;
    unsigned long features;
    char *name;
    int (*add_session)(struct avm_pa_session *avm_session);
    int (*change_session)(struct avm_pa_session *avm_session);
    int (*remove_session)(struct avm_pa_session *avm_session);
};

void avm_pa_multiplexer_register_instance( struct avm_hardware_pa_instance *hw_pa_instance );
void avm_pa_multiplexer_unregister_instance( struct avm_hardware_pa_instance *hw_pa_instance );
void avm_pa_multiplexer_init(void);

#endif
