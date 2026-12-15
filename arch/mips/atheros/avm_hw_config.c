#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <asm/prom.h>
#include <linux/avm_hw_config.h>


/*------------------------------------------------------------------------------------------*\
 * FRITZ!WLAN Repeater 300E (Virian)
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw173[] = {
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw173);


/*------------------------------------------------------------------------------------------*\
 * FRITZ!Box ATH DB120
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw96[] = {
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw96);


/*------------------------------------------------------------------------------------------*\
 * FRITZ!Box 6810 LTE (ab C-Karten)
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw180[] = {
    { .name = "gpio_avm_button_wlan",    .value = 4,  .param = avm_hw_param_gpio_in_active_low },
    { .name = "gpio_avm_button_dect",    .value = 16, .param = avm_hw_param_gpio_in_active_low },
    { .name = "gpio_avm_led_power",      .value = 18, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_dect",       .value = 19, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_wlan",       .value = 20, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_internet",   .value = 22, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_info",       .value = 21, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_dect_reset",     .value = 11 },
    { .name = "gpio_avm_dect_rd",        .value = 9  },
    { .name = "gpio_slic_pcm_fs",        .value = 12 },
    { .name = "gpio_slic_pcm_clk",       .value = 13 },
    { .name = "gpio_slic_pcm_do",        .value = 14 },
    { .name = "gpio_slic_pcm_di",        .value = 15 },
    { .name = "usb_hub_available",       .value = 1  },
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw180);


/*------------------------------------------------------------------------------------------*\
 * FRITZ!Box 6841 LTE
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw184[] = {
    { .name = "gpio_avm_button_wlan",   .value = 4,  .param = avm_hw_param_gpio_in_active_low },
    { .name = "gpio_avm_button_dect",   .value = 16, .param = avm_hw_param_gpio_in_active_low },
    { .name = "gpio-usb_reset",         .value = 19, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_shift_clk",     .value = 20, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_shift_din",     .value = 22, .param = avm_hw_param_gpio_in_active_low  },
    { .name = "shift_register_size",    .value = 8 }, 
    { .name = "gpio_avm_led_power",     .value = 107 },
    { .name = "gpio_avm_led_power_red", .value = 106 },
    { .name = "gpio_avm_led_internet",  .value = 105 },
    { .name = "gpio_avm_led_dect",      .value = 104 },
    { .name = "gpio_avm_led_wlan",      .value = 103 },
    { .name = "gpio_avm_led_info",      .value = 101 },
    { .name = "gpio_avm_led_info_red",  .value = 102 },
    { .name = "gpio_avm_extphy1_reset", .value = 18 },
    { .name = "gpio_avm_usb_reset",     .value = 19 },
    { .name = "gpio_avm_dect_reset",    .value = 21 },
    { .name = "gpio_avm_dect_rd",       .value = 9  },
    { .name = "gpio_slic_pcm_fs",       .value = 12 },
    { .name = "gpio_slic_pcm_clk",      .value = 13 },
    { .name = "gpio_slic_pcm_do",       .value = 14 },
    { .name = "gpio_slic_pcm_di",       .value = 15 },
    { .name = "usb_hub_available",      .value = 1  },
    { .name = "usb_hub_external_port1", .value = 3  },
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw184);

/*------------------------------------------------------------------------------------------*\
 * FRITZ!Powerline 546E
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw190[] = {
    { .name = "gpio_avm_button_wlan",       .value = 21, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_button_power",      .value = 14, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_button_plc",        .value = 16, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_power",         .value = 17, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_wlan",          .value = 13, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_plc",           .value = 19, .param = avm_hw_param_gpio_out_active_high },
    { .name = "gpio_avm_relay",             .value = 12 },
    { .name = "gpio_avm_prolific_ac_mode",  .value =  4 },
    { .name = "gpio_avm_prolific_ac_reset", .value = 15 },
    { .name = "gpio_avm_reset_plc",         .value = 20 },
    { .name = "uart_enable_ath_hi",         .value =  2 },
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw190);


/*------------------------------------------------------------------------------------------*\
 * FRITZ!Repeater 310
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw194[] = {
    { .name = "gpio_avm_button_wlan",   .value = 22, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi0",      .value = 13, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi1",      .value = 14, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi2",      .value = 15, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi3",      .value = 16, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi4",      .value = 17, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_wlan",      .value = 19, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_power",     .value = 20, .param = avm_hw_param_gpio_out_active_low },
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw194);

/*------------------------------------------------------------------------------------------*\
 * FRITZ!Box 6842 LTE
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw195[] = {
    { .name = "gpio_avm_button_wlan",   .value = 4,  .param = avm_hw_param_gpio_in_active_low },
    { .name = "gpio_avm_button_dect",   .value = 16, .param = avm_hw_param_gpio_in_active_low },

    /*--- Shift Register: ---*/
    { .name = "gpio_avm_shift_clk",     .value = 20, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_shift_din",     .value = 22, .param = avm_hw_param_gpio_in_active_low  },
    { .name = "gpio_avm_led_power",     .value = 107 },
    { .name = "gpio_avm_led_power_red", .value = 106 },
    { .name = "gpio_avm_led_internet",  .value = 104 },
    { .name = "gpio_avm_led_info",      .value = 103 },
    { .name = "gpio_avm_led_dect",      .value = 105 },
    { .name = "gpio_avm_led_wlan",      .value = 101 },
    { .name = "gpio_avm_led_wlan_red",  .value = 102 },
    { .name = "gpio_avm_extphy1_reset", .value = 109 },
    { .name = "gpio-usb_reset",         .value = 110, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_usb_reset",     .value = 110 },
    { .name = "gpio_avm_dect_reset",    .value = 111 },
    { .name = "gpio_avm_lte_ant_a",     .value = 112 },
    { .name = "gpio_avm_lte_ant_b",     .value = 113 },
    { .name = "shift_register_size",    .value = 16 },

    { .name = "gpio_avm_dect_rd",       .value = 9  },
    { .name = "gpio_slic_pcm_fs",       .value = 12 },
    { .name = "gpio_slic_pcm_clk",      .value = 13 },
    { .name = "gpio_slic_pcm_do",       .value = 14 },
    { .name = "gpio_slic_pcm_di",       .value = 15 },
    { .name = "usb_hub_available",      .value = 1  },
    { .name = "usb_hub_external_port1", .value = 3  },
    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw195);


/*------------------------------------------------------------------------------------------*\
 * Fritz!Repeater 450
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config avm_hardware_config_hw200[] = {
    { .name = "gpio_avm_button_wlan",   .value = 21,  .param = avm_hw_param_gpio_in_active_low },

    { .name = "gpio_avm_extphy1_irq",   .value = 11 },
    { .name = "gpio_avm_extphy1_reset", .value = 12 },

    { .name = "gpio_avm_led_fsi0",      .value = 13, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi1",      .value = 14, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi2",      .value = 15, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi3",      .value = 16, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_fsi4",      .value = 17, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_lan",       .value = 18, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_wlan",      .value = 19, .param = avm_hw_param_gpio_out_active_low },
    { .name = "gpio_avm_led_power",     .value = 20, .param = avm_hw_param_gpio_out_active_low },

    { .name = NULL }
};
EXPORT_SYMBOL(avm_hardware_config_hw200);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config_table avm_hw_config_tables[] = {
    { .hwrev = 173, .table = avm_hardware_config_hw173 }, /*--- FRITZ!WLAN Repeater 300E (Virian) ---*/
    { .hwrev =  96, .table = avm_hardware_config_hw96  }, /*--- FRITZ!Box ATH DB120 ---*/
    { .hwrev = 180, .table = avm_hardware_config_hw180 }, /*--- FRITZ!Box 6810 LTE (ab C-Karten) ---*/
    { .hwrev = 184, .table = avm_hardware_config_hw184 }, /*--- FRITZ!Box 6841 LTE ---*/
    { .hwrev = 190, .table = avm_hardware_config_hw190 }, /*--- FRITZ!Powerline 546E ---*/
    { .hwrev = 194, .table = avm_hardware_config_hw194 }, /*--- FRITZ!Repeater 310 ---*/
    { .hwrev = 195, .table = avm_hardware_config_hw195 }, /*--- FRITZ!Box 6842 LTE ---*/
    { .hwrev = 200, .table = avm_hardware_config_hw200 }, /*--- FRITZ!Repeater 450 ---*/
};
EXPORT_SYMBOL(avm_hw_config_tables);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _avm_hw_config *avm_current_hw_config = NULL;
EXPORT_SYMBOL(avm_current_hw_config);

struct _avm_hw_config *avm_get_hw_config_table(void)
{
    unsigned int hwrev, i;
    char *s;

    s = prom_getenv("HWRevision");
    if (s) {
        hwrev = simple_strtoul(s, NULL, 10);
    } else {
        hwrev = 0;
    }    
    if(hwrev == 0) {
        printk("[%s] error: no HWRevision detected in environment variables\n", __FUNCTION__);
        BUG_ON(1);
        return NULL;
    }
    for(i = 0; i < sizeof(avm_hw_config_tables)/sizeof(avm_hw_config_tables[0]); i++) {
        if(avm_hw_config_tables[i].hwrev == hwrev) 
            return avm_hw_config_tables[i].table;
    }
    printk("[%s] error: No hardware configuration defined for HWRevision %d\n", __FUNCTION__, hwrev);
    BUG_ON(1);
    return NULL;
}
EXPORT_SYMBOL(avm_get_hw_config_table);

