/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#include <linux/version.h>
#include <linux/module.h>
#undef printk
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/autoconf.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/file.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <asm/delay.h>

#include <linux/mman.h>
#include <linux/vmalloc.h>

#include <linux/dcache.h>
#include <linux/mm.h>

#include <linux/delay.h>
#if defined(CONFIG_MIPS_OHIO)
#include <asm/mach_avm.h>
#include <asm/mach-ohio/hw_gpio.h>                  /*--- auf Profi-Voip soll die 2.CPU resettet werden ---*/
#endif
#if defined(CONFIG_MIPS_AR7)
#include <asm/mach_avm.h>
#include <asm/mach-ar7/hw_gpio.h>
#endif
#if defined(CONFIG_MIPS_UR8)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mips-boards/ur8.h>
#else
#include <ur8.h>
#endif
#include <asm/mach-ur8/hw_gpio.h>
#endif
#include "cksum.h"
#include "flash16.h"

#define CRC_LEN 4
extern unsigned int myatox(char *str, unsigned int *num);
extern void DebugPrintf(const char * fmt, ...);
extern int printk(const char * fmt, ...);

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <linux/avm_led.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
#include <linux/avm_led_event.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/

#include "flash_update.h"
#include "urlader_eva/include/led.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("FLASH_UPDATE 'Low-Level-Channel-Driver for FLASH_UPDATE support'");
MODULE_LICENSE("\n(C) Copyright 2004, 2005, AVM\n");

/*--- format fuer Updatefile: "filename,Address,len,crc" -> "/var/tmp/file,0x90000000,0x255,crc=1" ---*/

static int  parameter_number[5];

static char *flash_update_file0[4];
static char *flash_update_file1[4];
static char *flash_update_file2[4];
static char *flash_update_file3[4];
static char *flash_update_file4[4];

module_param_array(flash_update_file0, charp, &parameter_number[0], S_IRUGO);
module_param_array(flash_update_file1, charp, &parameter_number[1], S_IRUGO);
module_param_array(flash_update_file2, charp, &parameter_number[2], S_IRUGO);
module_param_array(flash_update_file3, charp, &parameter_number[3], S_IRUGO);
module_param_array(flash_update_file4, charp, &parameter_number[4], S_IRUGO);
MODULE_PARM_DESC(flash_update_file1, "flashupdatefile mtd0");   /*--- filesystem ---*/
MODULE_PARM_DESC(flash_update_file2, "flashupdatefile mtd1");   /*--- kernel oder kernel+filesystem ---*/ 
MODULE_PARM_DESC(flash_update_file3, "flashupdatefile mtd2");   /*--- urlader ---*/
MODULE_PARM_DESC(flash_update_file4, "flashupdatefile mtd3");   /*--- tffs ---*/
MODULE_PARM_DESC(flash_update_file5, "flashupdatefile mtd4");   /*--- tffs ---*/

static char **flash_update_files[5] = {
    flash_update_file0,
    flash_update_file1,
    flash_update_file2,
    flash_update_file3,
    flash_update_file4
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static struct _flash_update_parameter_ flash_file_parameter[5];
static int  HWRevision;

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
int  led_handle[MAX_HANDLE_LEDS];
int  all_leds_handle[MAX_ALL_LEDS];
#endif /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/

#if defined(CONFIG_MIPS_UR8)
static volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
#endif

#if defined(BIG_ENDIAN)
unsigned int be_lfix(unsigned int i) {
    return (((i >> 24) & 0xFF) <<  0) |
           (((i >> 16) & 0xFF) <<  8) |
           (((i >>  8) & 0xFF) << 16) |
           (((i >>  0) & 0xFF) << 24);
}
#else
unsigned int be_lfix(unsigned int i) {
    return i;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int set_flash_file_parameter(int *num, char *module_param[4], struct _flash_update_parameter_ *flash_parameter) {

    int i, nr_parameter = 0;

    for (i=0;i<4;i++) {
        if (module_param[i]) {
            nr_parameter++;
            switch (i) {
                case 0:
                    flash_parameter->file = module_param[0];
                    break;
                case 1:
                    if (!myatox(module_param[1], &flash_parameter->address)) {
                        DebugPrintf("[flash_update] ERROR Moduleparameter wrong address %s", module_param[1]);
                        nr_parameter = 0;
                    }
                    break;
                case 2:
                    if (!myatox(module_param[2], &flash_parameter->len)) {
                        DebugPrintf("[flash_update] ERROR Moduleparameter wrong len %s", module_param[2]);
                        nr_parameter = 0;
                    }
                    break;
                case 3:
                    if (strlen(module_param[3]) > 4) {
                        if (!myatox(&module_param[3][4], &flash_parameter->crc)) {
                            DebugPrintf("[flash_update] ERROR Moduleparameter wrong crc %s", module_param[3]);
                            nr_parameter = 0;
                        }
                    } else
                        flash_parameter->crc = 0;
                    break;
            }
        }
    }
                   
    if (nr_parameter && (nr_parameter < 3)) {
        DebugPrintf("[flash_update] ERROR wrong Moduleparameter %d", nr_parameter);
        *num = 0;
        return -1;
    }

    *num = nr_parameter;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * einlesen des Flashfiles und in Bufferqueue speichern, dabei CRC mitberechnen
\*------------------------------------------------------------------------------------------*/
int flash_read_file(struct _flash_update_parameter_ *parameter) {

    struct file     *fp = 0;
    unsigned long   crc = cs_calc_start();
    
    fp = filp_open(parameter->file, O_RDWR, FMODE_READ|FMODE_WRITE);
    if(IS_ERR(fp)) {
        DebugPrintf("[flash_read_file] ERROR: Could not open file %s\n", parameter->file);
        goto open_error;
    }

    if (fp->f_op->read == NULL) {   /*--- Lesezugriff auf File(system) erlaubt? ---*/
        DebugPrintf("[flash_read_file] ERROR: Could not read file %s\n", parameter->file);
        goto read_error;
    }

    fp->f_pos = 0;
    parameter->filelen = fp->f_dentry->d_inode->i_size;
    DebugPrintf("[flash_read_file] filelen %d\n", parameter->filelen);

    /*--- die Datei in den Speicher mappen ---*/
    parameter->filebuffer = (unsigned char *)do_mmap(fp, 0, parameter->filelen, PROT_READ|PROT_WRITE, MAP_SHARED, 0);
    parameter->pfilebuffer = parameter->filebuffer;

    if (IS_ERR(parameter->filebuffer)) {
        DebugPrintf("[flash_read_file] ERROR: do_mmap failed\n");
        goto read_error;
    }

    parameter->filelen -= 8;            /*--- die letzten 8 Bytes sind die CRC-Checksumme, gehoeren nicht zur CRC-Summe ---*/
    memcpy(&parameter->crc, &parameter->filebuffer[parameter->filelen + 4], 4);     /*--- lesen der CRC ---*/
    crc = cs_calc_buf_sum(crc, parameter->filebuffer, parameter->filelen);
    crc = cs_calc_finish(crc, parameter->filelen);
    crc = be_lfix(crc);
    DebugPrintf("[flash_read_file] read %d crc 0x%x 0x%x\n", parameter->filelen, crc, parameter->crc);
    
    if (parameter->crc && (crc != parameter->crc)) {
        DebugPrintf("[flash_read_file] ERROR: crc failed\n");
        goto error;
    }

    return 0;

error:
read_error:
    if (!IS_ERR(fp))
        fput(fp);   /*--- Datei schließen ---*/
open_error:
    return -1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int handle_led(struct _flash_update_parameter_ *parameter, unsigned int led_status) {

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
    switch (HWRevision) {
        case 103:
        case 104:       /*--- Profi-VoiP hat keine INFO-Led - wir nehmen POWER ---*/
            avm_led_action_with_handle(led_handle[HANDLE_POWER], (led_status++) & 1);
            break;
        case 131:       /*--- 5130 soll keine LED blinken ---*/
        case 134:       /*--- auf der 721 die INFO-LED dauerhaft einschalten ---*/
        case 135:       /*--- auf der W920 die STATUS-LED dauerhaft einschalten ---*/
        case 146:       /*--- auf der 7570 die UPDATE-LED dauerhaft einschalten ---*/
            break;
        case 136:       /*--- Lauflicht ---*/
            avm_led_action_with_handle(all_leds_handle[led_status],1);  /*--- nächste LED einschalten ---*/
            if (!led_status) {
                avm_led_action_with_handle(all_leds_handle[MAX_ALL_LEDS-1],0);  /*--- letzte LED ausschalten ---*/
            } else {
                avm_led_action_with_handle(all_leds_handle[led_status-1],0);    /*--- letzte LED ausschalten ---*/
            }
            led_status++;
            if (led_status == MAX_ALL_LEDS)
                led_status = 0;
            break;
#if defined(CONFIG_MIPS_UR8)
        case 138:
            /*--- der FPGA muss im Reset sein ---*/
            if (led_status++ & 1) {
                hw_gpio->OutputData.Register |=  (1<<21);
            } else {
                hw_gpio->OutputData.Register &= ~(1<<21);
            }
            break;
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/
        default:
            avm_led_action_with_handle(led_handle[HANDLE_INFO], (led_status++) & 1);
            break;
    }
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
    switch (HWRevision) {
        default:
            if (led_event_action) {
                led_event_action(LED_EVENT_VERSION, event_update_led1, (led_status++) & 1);
            } 
            break;
    }
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
    return led_status;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void register_leds(unsigned int HWRev) {

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
    /*--- led_handle registrieren ---*/
    led_handle[HANDLE_POWER] = avm_led_alloc_handle("power", 0, NULL);
    led_handle[HANDLE_ERROR] = avm_led_alloc_handle("error", 0, NULL);      /*--- Instanz 0 für GPIOs < 32 ---*/
    led_handle[HANDLE_ERROR1] = avm_led_alloc_handle("error", 1, NULL);     /*--- Instanz 1 für GPIOs > 31 ---*/
    led_handle[HANDLE_INFO] = avm_led_alloc_handle("info",  0, NULL);
    led_handle[HANDLE_UPDATE] = avm_led_alloc_handle("update",  0, NULL);


    if (HWRev == 136) {
        all_leds_handle[0] = avm_led_alloc_handle("power", 0, NULL);
        all_leds_handle[1] = avm_led_alloc_handle("pppoe", 0, NULL);
        all_leds_handle[2] = avm_led_alloc_handle("wlan", 0, NULL);
        all_leds_handle[3] = avm_led_alloc_handle("voip_con", 0, NULL);
        all_leds_handle[4] = avm_led_alloc_handle("ab", 3, NULL);
    }
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
    /*--- erstmal nichts zu erledigen ---*/
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_leds(unsigned int HWRev) {

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
    int i;
    /*--- die LEDs erst hier umsetzen, damit keiner mehr dazwischenfunkt ---*/
    if (led_handle[HANDLE_ERROR])                                          /*--- alle Led's schalten und walten ---*/
        avm_led_action_with_handle(led_handle[HANDLE_ERROR], LED_OFF);     /*--- alle LEDs aus ---*/
    if (led_handle[HANDLE_ERROR1])
        avm_led_action_with_handle(led_handle[HANDLE_ERROR1], LED_OFF);    /*--- alle LEDs aus ---*/
    if (led_handle[HANDLE_POWER])
        avm_led_action_with_handle(led_handle[HANDLE_POWER], LED_ON);      /*--- power dauerhaft ein ---*/

    for (i=0;i<5;i++) {     /*--- es müssen alle flash_file_parameter gesetzt werden ---*/
        switch (HWRev) {
            case 134:
                avm_led_action_with_handle(led_handle[HANDLE_INFO], LED_ON);   /*--- auf der 721 die INFO-LED dauerhaft einschalten ---*/
                break;
            case 135:
            case 146:
                if (led_handle[HANDLE_UPDATE])
                    avm_led_action_with_handle(led_handle[HANDLE_UPDATE], LED_ON);   /*--- auf der W920 die STATUS-LED dauerhaft einschalten ---*/
                break;
#if defined(CONFIG_MIPS_UR8)
            case 138:       /*--- das Nachtlicht ---*/
#if 0
#if (CONFIG_AVM_PIGLET_NOEMIF_PROG < 32)
                if (hw_gpio->Direction.Register & (1 << CONFIG_AVM_PIGLET_NOEMIF_PROG)) {
#else
                if (hw_gpio->Direction2.Register & (1 << (CONFIG_AVM_PIGLET_NOEMIF_PROG % 32))) {
#endif
                    GPIO->Direction.Register &= ~((1<<1) | (1<<21));    /*--- hier ist die LED angeschlossen ---*/
                } else {
                    goto exit_reboot;   /*--- das Entladen des Pigletfiles hat nicht funktioniert ---*/
                }
#endif
                hw_gpio->Direction.Register  &= ~((1<<1) | (1<<21));    /*--- hier ist die LED angeschlossen ---*/
                hw_gpio->OutputData.Register |= (1<<1);
                break;
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/
        }
    }
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
        /*--- alle aus ---*/
    if (led_event_action) {
        led_event_action(LED_EVENT_VERSION, event_update_no_action, 1);
        led_event_action(LED_EVENT_VERSION, event_update_led1, 0);
        led_event_action(LED_EVENT_VERSION, event_update_led2, 0);
        led_event_action(LED_EVENT_VERSION, event_update_led3, 0);
        led_event_action(LED_EVENT_VERSION, event_update_led4, 0);
        led_event_action(LED_EVENT_VERSION, event_update_led5, 1);  /*--- Power-Led ---*/
    }
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/

}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int __init flash_update_init(void) {

    int i, test = 0; 

    HWRevision = detect_hardware();

    if (platform_init(HWRevision)) {
        goto exit;
    }

    DebugPrintf("FLASH_UPDATE\n");
#if defined(WRITE_CODEC_LICENCE)
    ConditionalWriteCodecLicence();
#endif

    register_leds(HWRevision);

#if defined(CONFIG_MIPS_OHIO)
    /*--- auf der Profi-VoIP wollen wir nur die 2. CPU resetten um ggf. den Urlader zu updaten ---*/
    /*--- im aktuellen Layout ist kein Urlader-Update mehr möglich, da die CPU2 über VLYNQ gestartet wird ---*/
    for (i=0;i<5;i++) {
        if (parameter_number[i]) {
            if (!strcmp(*flash_update_files[i], "reset_CPU2")) {
                DebugPrintf("<reset CPU2>\n");
                ohio_gpio_ctrl(GPIO_BIT_EPHY_FDUPLEX, GPIO_PIN, GPIO_OUTPUT_PIN);
                ohio_gpio_out_bit(GPIO_BIT_EPHY_FDUPLEX, 0);           /*--- in den RESET ---*/
                mdelay(2);
                ohio_gpio_out_bit(GPIO_BIT_EPHY_FDUPLEX, 1);           /*--- aus dem RESET ---*/
                return 0;
            }
        }
    }
#endif

    /*--- die übergebenen Parameter auswerten ---*/
    for (i=0;i<5;i++) {
        if (set_flash_file_parameter(&parameter_number[i], flash_update_files[i], &flash_file_parameter[i]))
            goto exit;
        if (parameter_number[i]) {
            dump_parameter(&flash_file_parameter[i]);
            /*--- wir müssen hier schon überprüfen, ob ein Urlader geflasht werden soll ---*/
            /*--- wir können später nicht mehr auf prom_getenv zugreifen ---*/
            if (flash_file_parameter[i].file) {
                flash_file_parameter[i].fw_sort = test_for_urlader(flash_file_parameter[i].file);
            }
        }
    }

    /*--- zuerst alle Files lesen ---*/
    for (i=0;i<5;i++) {
        if (parameter_number[i]) {
            if (flash_file_parameter[i].crc == 2)   /*--- wenn crc=2 wird ramtest durchgeführt ---*/
                test = 1;
            if (flash_read_file(&flash_file_parameter[i])) {
                DebugPrintf("[flash_update] ERROR: readfile\n");
                goto exit;
            }
            if (flash_file_parameter[i].crc == 3) {
                if (patch_dspfw(&flash_file_parameter[0])) {
                    DebugPrintf("[flash_update] can`t save DSP-Firmware\n");
                }
            }
        }
    }

    DebugPrintf("[flash_update] disable Interrupts\n");
    local_irq_disable();            

    init_leds(HWRevision);

    /*--- alle files sind eingelesen nun kann geflasht werden ---*/
    if (init_flash_device()) {      /*--- den flash testen ---*/
        DebugPrintf("[flash_update] error no Flash found\n");
        goto exit;
    }
    print_flash_info();
    DebugPrintf("\n");

    if (platform_exec(test)) {
        DebugPrintf("[flash_update] platform_exec\n");
        goto exit;
    }

    /*--- nun endlich das FW-Update ---*/ 
    for (i=0;i<5;i++) {
        if (parameter_number[i]) {
            if (flash_file_parameter[i].fw_sort == firmware) {
                make_firmware_crc(&flash_file_parameter[i]);
            }
            if (flash_file(&flash_file_parameter[i])) {
                DebugPrintf("[flash_update] ERROR: flash_file\n");
                goto exit_reboot;
            }
        }
    }

    platform_exit(test);
    
exit_reboot:
    while(1) {
        delay(10000);
        flash_update_reboot();           /*--- reboot !!! ---*/
    }

exit:
    local_irq_enable();
    return 1;
}

module_init(flash_update_init);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static void __exit flash_update_cleanup(void) {
    return;
}
module_exit(flash_update_cleanup);

