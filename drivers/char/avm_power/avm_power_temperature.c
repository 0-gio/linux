/*------------------------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2013 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
 *
\*------------------------------------------------------------------------------------------*/
#include <linux/version.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/avm_power.h>
#include <linux/simple_proc.h>
#include "avm_power.h"

static void TemperaturSensor_Statistic(struct seq_file *seq, void *_complete);
static void  *temperature_eventhandle;

#if defined(CONFIG_AR10) || defined(CONFIG_VR9)
extern int ifx_ts_get_temp(int *p_temp);
/*--------------------------------------------------------------------------------*\
 * CPU-Temperatur verwenden
\*--------------------------------------------------------------------------------*/
static inline int arch_get_temperature(void) {
    int temperature, rest;
    if(ifx_ts_get_temp(&temperature)){
        return 0;
    }
    rest = temperature % 10;
    temperature /= 10;
    if(rest >= 5)  {
        /*--- aufrunden ---*/
        rest = 1;
    } else {
        /*--- unter Null Grad wird der Chip sowieso nicht arbeiten ... ---*/
        rest = 0;
    }
    /*--- printk(KERN_INFO"[avm_power]temp %d\n", temperature + rest); ---*/
    return temperature + rest; 
}
#elif defined(CONFIG_X86)
#if defined(CONFIG_MACH_PUMA7)
#define TEMPERATUR_DEVICE_NAME  "/sys/devices/platform/coretemp.0/temp2_input"
#else/*--- #if defined(CONFIG_MACH_PUMA7) ---*/
#define TEMPERATUR_DEVICE_NAME  "/sys/devices/platform/coretemp.0/temp1_input"
#endif/*--- #else ---*//*--- #if defined(CONFIG_MACH_PUMA7) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int arch_get_temperature(void) {
    char buf[128];
    int temperature;
    if(avm_power_read_from_file(TEMPERATUR_DEVICE_NAME, buf, sizeof(buf))) {
        sscanf(buf, "%d", &temperature);
        temperature /= 1000;
    }
    return temperature;
}
#elif defined(CONFIG_SOC_GRX500) 
#include <asm/mach_avm.h>
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int arch_get_temperature(void) {
    int rest, chan;
    int max_temperature = -40;

    for(chan = 0; chan < 2; chan++) {
        int temperature = grx_get_chip_temperature(chan);
        if(max_temperature < temperature) {
            max_temperature = temperature;
        }
    }
    rest = max_temperature % 4;
    max_temperature /= 4;
    if(rest >= 2)  {
        /*--- aufrunden ---*/
        rest = 1;
    } else {
        /*--- unter Null Grad wird der Chip sowieso nicht arbeiten ... ---*/
        rest = 0;
    }
    /*--- printk(KERN_INFO"[avm_power]temp %d\n", max_temperature + rest); ---*/
    return max_temperature + rest;
}
#elif defined(CONFIG_BCM963138)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int arch_get_temperature(void) {
    char buf[128];
    int temperature;
    if(avm_power_read_from_file("/sys/power/bpcm/select0", buf, sizeof(buf))) {
        sscanf(buf, "%d", &temperature);
        temperature /= 1000;
    }
    return temperature;
}
#elif defined(CONFIG_MACH_PUMA6) || (defined(CONFIG_MACH_PUMA7) && defined(CONFIG_ARM))
/*--------------------------------------------------------------------------------*\
 * Temperatursensor nicht unterstuetzt
 * bei Puma6 liefert Remote-Device ueber powerdevice_temperature die Temperatur
\*--------------------------------------------------------------------------------*/
static inline int arch_get_temperature(void) {
	return pm_ressourceinfo.deviceinfo[powerdevice_temperature].power_rate;
}
#else
/**--------------------------------------------------------------------------------**\
 * nutze generische Loesung
\**--------------------------------------------------------------------------------**/
static inline int arch_get_temperature(void) {
    int value = 0;
    if(TemperatureSensorGetCurrentTemp(0, NULL, &value) < 0) {
        return 0;
    }
    return value / 10;
}
#endif

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int avm_power_temperature(void) {
    return arch_get_temperature();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void avmevent_temperature_notify(void *context __attribute__((unused)), enum _avm_event_id id) {
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE) 
    struct _avm_event_temperature *event;
    int handled;

	if(id != avm_event_id_temperature){
        printk(KERN_WARNING "[%s]unknown event: %d\n", __func__, id);
        return;
    }
	event = (struct _avm_event_temperature *)kmalloc(sizeof(struct _avm_event_temperature), GFP_ATOMIC);
    if(event == NULL) {
        printk(KERN_WARNING "[%s]can't alloc event: %d\n", __func__, id);
        return;
    }
	event->event_header.id = id;
	event->temperature     = avm_power_temperature();

    if(avm_power_disp_loadrate & 8) {
        printk(KERN_ERR "[%s]temperature event: %d\n", __func__, event->temperature);
    }
	handled = avm_event_source_trigger(temperature_eventhandle, id, sizeof(struct _avm_event_temperature), event);
    if(handled == 0) {
        printk(KERN_WARNING "[%s]event: %d not handled\n", __func__, id);
    }
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int avm_power_temperature_init(void){
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE) 
	struct _avm_event_id_mask id_mask;
    temperature_eventhandle =  avm_event_source_register( "temperature",
												   avm_event_build_id_mask(&id_mask, 1, avm_event_id_temperature),
                                                   avmevent_temperature_notify,
                                                   NULL
                                                   );
    if(temperature_eventhandle == NULL) {
        printk(KERN_ERR"[%s] avm event temperature register failed !\n", __func__);
        return -1;
	}
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
    PowerManagmentRessourceInfo(powerdevice_temperature, 0);
	add_simple_proc_file( "avm/temp_sensors", NULL, TemperaturSensor_Statistic, NULL);
    return 0;
}
/**--------------------------------------------------------------------------------**\
 * Generisches Temperatur-Sensor-Modell
\**--------------------------------------------------------------------------------**/

static struct _temperatursensor_priv *gTemperaturSensor_anchor;
static struct _temperatursensor_priv *gTemperaturSensor_last;
static DEFINE_SPINLOCK(gTemperaturSensor_lock);
struct _temperatursensor_priv {
    void       *context;
    TemperaturSensorReadTemperatureCallback_t callback;
    char name[64];
    struct _temperatursensor_priv *next;
    atomic_t used;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void TemperaturSensor_Statistic(struct seq_file *seq, void *_complete __attribute__((unused))){
    int value;
    int ret;
    struct _temperatursensor_priv *ptsensor;

    spin_lock_bh(&gTemperaturSensor_lock);
    ptsensor = gTemperaturSensor_anchor;

    while(ptsensor) {
        atomic_inc(&ptsensor->used);
        spin_unlock_bh(&gTemperaturSensor_lock);

        ret = ptsensor->callback(ptsensor, ptsensor->context, &value);
        if(ret == 0) {
            seq_printf(seq, "%-64s: %d.%u °C\n",ptsensor->name, value/ 10, value % 10);
        } else {
            seq_printf(seq, "%-64s: error=%d\n",ptsensor->name, ret);
        }
        atomic_dec(&ptsensor->used);
        spin_lock_bh(&gTemperaturSensor_lock);
        ptsensor = ptsensor->next;
    }
    spin_unlock_bh(&gTemperaturSensor_lock);
}
/**--------------------------------------------------------------------------------**\
 * Temperatur-Sensor anmelden
\**--------------------------------------------------------------------------------**/
void *TemperaturSensorRegister(const char *name, TemperaturSensorReadTemperatureCallback_t callback, void *context){
    struct _temperatursensor_priv *ptsensor;
    if((name == NULL) || (callback == NULL)) {
        printk(KERN_ERR"%s invalid parameter\n", __func__);
        return NULL;
    }
    ptsensor = kzalloc(sizeof(struct _temperatursensor_priv), GFP_ATOMIC);
    if(ptsensor == NULL) {
        printk(KERN_ERR"%s can't get memory\n", __func__);
        return NULL;
    }
    strlcpy(ptsensor->name, name, sizeof(ptsensor->name));
    ptsensor->callback = callback;
    ptsensor->context  = context;
    atomic_set(&ptsensor->used, 1);

    spin_lock_bh(&gTemperaturSensor_lock);
    if(gTemperaturSensor_anchor == NULL) {
        gTemperaturSensor_anchor = ptsensor;
    } else {
        gTemperaturSensor_last->next = ptsensor;
    }
    gTemperaturSensor_last   = ptsensor;
    spin_unlock_bh(&gTemperaturSensor_lock);
    return ptsensor;
}
EXPORT_SYMBOL(TemperaturSensorRegister);
/**--------------------------------------------------------------------------------**\
 * Temperatur-Sensor abmelden
\**--------------------------------------------------------------------------------**/
void TemperaturSensorDeregister(void *handle){
    struct _temperatursensor_priv *ptsensor, *last = NULL;

    spin_lock_bh(&gTemperaturSensor_lock);
    ptsensor = gTemperaturSensor_anchor;
    while(ptsensor) {
        if(ptsensor == handle) {
            if(last) {
                last->next = ptsensor->next;
                if(ptsensor == gTemperaturSensor_last) {
                    gTemperaturSensor_last = last;
                }
            } else {
                gTemperaturSensor_anchor = ptsensor->next;
                if(gTemperaturSensor_anchor == NULL) {
                    gTemperaturSensor_last = NULL;
                }
            }
            ptsensor->next = NULL;
            atomic_dec(&ptsensor->used);
            spin_unlock_bh(&gTemperaturSensor_lock);
            while(atomic_read(&ptsensor->used)) ;
            kfree(ptsensor);
            return;
        }
        last     = ptsensor;
        ptsensor = ptsensor->next;
    }
    spin_unlock_bh(&gTemperaturSensor_lock);
    printk(KERN_ERR"%s invalid handle %p\n", __func__, handle);
}
EXPORT_SYMBOL(TemperaturSensorDeregister);
/**--------------------------------------------------------------------------------**\
  \\brief liefere Temperatur entsprechend angemeldeten Sensor
 
    index: z.Z. auf 0 setzten
    name:  liefert einen Zeiger auf den Namen.
    value: liefert die Temperatur in 1/10°C
\**--------------------------------------------------------------------------------**/
int TemperatureSensorGetCurrentTemp(const int index, const char const **name, int *value){
    int ret;
    int idx_cnt = index;
    struct _temperatursensor_priv *ptsensor;
    if(name) {
        *name = NULL;
    }
    if(value == NULL)  {
        return -EINVAL;
    }
    spin_lock_bh(&gTemperaturSensor_lock);
    for (ptsensor = gTemperaturSensor_anchor; ptsensor; ptsensor = ptsensor->next) {
        if(!idx_cnt--) {
            atomic_inc(&ptsensor->used);
            spin_unlock_bh(&gTemperaturSensor_lock);
            if(name) {
                *name = ptsensor->name;
            }
            ret = ptsensor->callback(ptsensor, ptsensor->context, value);
            atomic_dec(&ptsensor->used);
            return ret;
        }
    }
    spin_unlock_bh(&gTemperaturSensor_lock);
#if !defined(CONFIG_ARCH_IPQ40XX)
    /*--- Dakota: Temperatur-Sensor im WLAN-Part: Ausgabe nervt, wenn Wlan aus  ---*/
    /*--- printk(KERN_TRC"%s idx %d not registered\n", __func__, index); ---*/
#endif/*--- #if !defined(CONFIG_ARCH_IPQ40XX)  ---*/
    return -ENOENT;
}
#ifdef CONFIG_AVM_POWER_MODULE
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void avm_power_temperature_exit(void){
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE) 
    if(temperature_eventhandle) {
      avm_event_source_release(temperature_eventhandle);
      temperature_eventhandle = NULL;
    }
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
    remove_simple_proc_file( "avm/temp_sensors");
}
#endif/*--- #ifdef CONFIG_AVM_POWER_MODULE ---*/
