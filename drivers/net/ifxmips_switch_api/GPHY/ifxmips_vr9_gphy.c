/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************

   \file ifxmips_vr9_gphy.c
   \remarks implement GPHY driver on VR9 platform
 *****************************************************************************/

#include <linux/module.h>
#include <linux/kernel.h> /* printk() */
#include <linux/moduleparam.h>
#include <linux/types.h>  /* size_t */
#include <linux/netdevice.h>   /* struct device, and other headers */
#include <linux/ethtool.h>
#include <linux/mii.h>
#include <linux/if_ether.h>
#include <linux/etherdevice.h> /* eth_type_trans */
#include <asm/delay.h>
#include <linux/init.h>
#include <asm/uaccess.h>
#include <linux/proc_fs.h>
#include <asm/io.h>
#include <asm/irq.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include <ifx_pmu.h>
#include <ifx_dma_core.h>

//#include "ifxmips_eth.h"
#if defined(CONFIG_VR9)
#include "switch_api/ifxmips_sw_reg.h"
#include "switch_api/ifxmips_gphy_sw.h"
#include "switch_api/gphy_fw_ge.h"
#include "switch_api/gphy_fw_fe.h"
#endif /*CONFIG_VR9*/

#if defined(CONFIG_GE_MODE)
#define IFX_GPHY_DEFAULT_FW             1
#define IFX_GPHY_MODE                   "GE Mode"
#endif /*CONFIG_GE_MODE*/

#if defined(CONFIG_FE_MODE)
#define IFX_GPHY_DEFAULT_FW             0
#define IFX_GPHY_MODE                   "FE Mode"
#endif /*CONFIG_FE_MODE*/

#define IFX_DRV_MODULE_NAME             "ifxmips_vr9_gphy"
#define IFX_DRV_MODULE_VERSION          "0.5.0"
#define IFX_GPHY_INITCLK                "25MHz"
#define PROC_DATA_LENGTH                12

static char version[] __devinitdata = IFX_DRV_MODULE_NAME ":v" IFX_DRV_MODULE_VERSION "";
static char ver[] __devinitdata =":v" IFX_DRV_MODULE_VERSION "";
static char GPHY_CLK[] __devinitdata = IFX_GPHY_INITCLK;

static char gphy_fw_dma[GPHY_FW_LEN_D];

struct proc_data_t {
      char name[PROC_DATA_LENGTH + 1];
      char gphyNum[PROC_DATA_LENGTH + 1];
      char value[PROC_DATA_LENGTH + 1];

};

struct proc_data_t  mdio_data_0, mdio_data_1, mdio_data_2, mdio_data_3, mode_0, mode_1;
struct proc_data_t  reset_data_0, power_data_0, reset_data_1, power_data_1;
static struct proc_dir_entry*   ifx_gphy_dir=NULL;
static struct proc_dir_entry*   ifx_gphy_0=NULL;
static struct proc_dir_entry*   ifx_gphy_1=NULL;


/** Driver version info */
static inline int gphy_drv_ver(char *buf)
{
    return sprintf(buf, "IFX GPHY driver %s, version %s,(c)2009 Infineon Technologies AG\n", IFX_GPHY_MODE, version);
}

/** Driver version info for procfs */
static inline int gphy_ver(char *buf)
{
    return sprintf(buf, "IFX GPHY driver, version %s,(c)2009 Infineon Technologies AG\n", ver);
}

/** Displays the MODE select status of GPHY module via proc file */
static int gphy_proc_reset_gphy1_write(struct file *file, const IFX_char_t *buf,
                                    unsigned long count, void *data)
{
    int buffer_size = 0;
    unsigned int phy;
    struct proc_data_t *reset_data = (struct proc_data_t *)data;

		buffer_size = count;
    if (buffer_size > PROC_DATA_LENGTH)
      buffer_size = PROC_DATA_LENGTH;

    if (copy_from_user(reset_data->value, buf, buffer_size)) {
        return IFX_ERROR;
    }

    reset_data->value[buffer_size] = '\0';

    if (reset_data->value[0] == '1')
    {
      phy = 1;

      /* RESET GPHY */
      vr9_gphy_reset(phy);

      /* Wait 2ms */
      ifxmips_mdelay(200);

      /* RESET GPHY */
      vr9_gphy_reset_released(phy);

      /* take note on PMU register */
      /* HW init of the GPHY */
      vr9_phy_hw_init();
    }
		reset_data->value[0] = 0;
		
    return buffer_size;
}

/** Displays the MODE select status of GPHY module via proc file */
static int gphy_proc_reset_gphy0_write(struct file *file, const IFX_char_t *buf,
                                    unsigned long count, void *data)
{
    int buffer_size = 0;
    unsigned int phy;
    struct proc_data_t *reset_data = (struct proc_data_t *)data;

		buffer_size = count;
    if (buffer_size > PROC_DATA_LENGTH)
      buffer_size = PROC_DATA_LENGTH;

    if (copy_from_user(reset_data->value, buf, buffer_size)) {
        return IFX_ERROR;
    }

    reset_data->value[buffer_size] = '\0';

    if (reset_data->value[0] == '1')
    {
      phy = 0;

      /* RESET GPHY */
      vr9_gphy_reset(phy);

      /* Wait 2ms */
      ifxmips_mdelay(200);

      /* RESET GPHY */
      vr9_gphy_reset_released(phy);

      /* take note on PMU register */
      /* HW init of the GPHY */
      vr9_phy_hw_init();
    }
		
		reset_data->value[0] = 0;

    return buffer_size;
}


/** Displays the MODE select status of GPHY module via proc file */
static int gphy_proc_reset_read(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    struct proc_data_t *reset_data = (struct proc_data_t *)data;

    len += sprintf(buf + len," %s\n", reset_data->value );
    /* No sanity check cos length is smaller than one page */

    *eof = 1;
    return len;
}


/** Turn the POWER of GPHY module via proc file */
static int gphy_proc_power_write(struct file *file, const IFX_char_t *buf,
                                    unsigned long count, void *data)
{
    int len = 0;
    unsigned int phy, reg = 0x0;
    unsigned short pdata;
    struct proc_data_t *pwr_data = (struct proc_data_t *)data;

    if (count > PROC_DATA_LENGTH)
      len = PROC_DATA_LENGTH;
    else
      len = count;

    if (copy_from_user(pwr_data->value, buf, len));
        return IFX_ERROR;

    if (pwr_data->value[0] == '0')
      pdata = 1;
    else
      pdata = 0;

    if (pwr_data->gphyNum[0] == '0')
      phy = 0x11;
    else
      phy = 0x13;

    pdata = vr9_read_mdio(phy, reg);

    /* POWER DOWN */
    pdata |= (1 << 11);

    vr9_write_mdio(phy, reg, pdata);

    pwr_data->value[len] = '\0';

    return len;
}

/** Displays the POWER status of GPHY module via proc file */
static int gphy_proc_power_read(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    struct proc_data_t *pwr_data = (struct proc_data_t *)data;

    len = sprintf(buf," %s\n", pwr_data->value );
    /* No sanity check cos length is smaller than one page */

    *eof = 1;
    return len;
}

/** Displays the PHY address status of GPHY module via proc file */
static int gphy_proc_mdio_write(struct file *file, const IFX_char_t *buf,
                                    unsigned long count, void *data)
{
    int len = 0;

    return len;

}


/** Displays the PHY address status of GPHY module via proc file */
static int gphy_proc_mdio_read(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    struct proc_data_t *mdio_data = (struct proc_data_t *)data;

    len = sprintf(buf," %s\n", mdio_data->value );
    /* No sanity check cos length is smaller than one page */

    *eof = 1;
    return len;
}

/** Displays the PHY address status of GPHY module via proc file */
static int gphy_proc_mode_write(struct file *file, const IFX_char_t *buf,
                                    unsigned long count, void *data)
{
    int len = 0;
    struct proc_data_t *mdio_data = (struct proc_data_t *)data;

    if (count > PROC_DATA_LENGTH)
      len = PROC_DATA_LENGTH;
    else
      len = count;

    if (copy_from_user(mdio_data->value, buf, len));
        return IFX_ERROR;

    if (mdio_data->value[0] == 'G')
    {
      if (mdio_data->gphyNum[0] == '0')
        /* Load GPHY0 firmware module  */
        SW_WRITE_REG32( virt_to_phys(gphy_ge_fw_data), GFS_ADD0);
      else
        /* Load GPHY1 firmware module  */
        SW_WRITE_REG32( virt_to_phys(gphy_ge_fw_data), GFS_ADD1);
    }
    else
    {
      if (mdio_data->gphyNum[0] == '0')
        /* Load GPHY0 firmware module  */
        SW_WRITE_REG32( virt_to_phys(gphy_fe_fw_data), GFS_ADD0);
      else
        /* Load GPHY1 firmware module  */
        SW_WRITE_REG32( virt_to_phys(gphy_fe_fw_data), GFS_ADD1);
    }

    mdio_data->value[len] = '\0';

    return len;
}


/** Displays the MODE select status of GPHY module via proc file */
static int gphy_proc_mode_read(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;

#if 0
    if (IFX_GPHY_DEFAULT_FW == 1)
      len += sprintf(buf + len, "MODE:GE\n");
    else
      len += sprintf(buf + len, "MODE:SE\n");

    /* No sanity check cos length is smaller than one page */
#else
    struct proc_data_t *mode_data = (struct proc_data_t *)data;

    len = sprintf(buf," %s\n", mode_data->value );
    /* No sanity check cos length is smaller than one page */

#endif
    *eof = 1;
    return len;
}

/** Displays the led status of GPHY module via proc file */
static int gphy_proc_led(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    int value = 0;

    /* No sanity check cos length is smaller than one page */
    len += sprintf(buf + len, "LED:%d\n", value);
    *eof = 1;

    return len;
}

/** Displays the clock status of GPHY module via proc file */
static int gphy_proc_clk(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;

    /* No sanity check cos length is smaller than one page */
    len += sprintf(buf + len, "%s\n", GPHY_CLK);
    *eof = 1;

    return len;
}

/** Displays the version of GPHY module via proc file */
static int gphy_proc_version(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    /* No sanity check cos length is smaller than one page */
    len += gphy_ver(buf + len);
    *eof = 1;

    return len;
}

/** create proc for debug  info, \used ifx_eth_module_init */
static int gphy_proc_create(void)
{
    /* procfs */
    ifx_gphy_dir = proc_mkdir ("driver/ifx_gphy", NULL);
    if (ifx_gphy_dir == NULL) {
        printk(KERN_ERR "%s: Create proc directory (/driver/ifx_gphy) failed!!!\n", __func__);
        return IFX_ERROR;
    }
    create_proc_read_entry("version", 0, ifx_gphy_dir, gphy_proc_version,  NULL);
    create_proc_read_entry("clk", 0, ifx_gphy_dir, gphy_proc_clk,  NULL);
    create_proc_read_entry("led", 0, ifx_gphy_dir, gphy_proc_led,  NULL);

    /* gphy0 proc */
    ifx_gphy_dir = proc_mkdir ("driver/ifx_gphy/gphy0", NULL);
    if (ifx_gphy_dir == NULL) {
        printk(KERN_ERR "%s: Create proc directory (/driver/ifx_gphy/gphy0) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    ifx_gphy_0 = create_proc_entry("mode", 0, ifx_gphy_dir);
    if (ifx_gphy_0 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (mode) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(mode_0.name, "mode");
    strcpy(mode_0.value, "GE");
    strcpy(mode_0.gphyNum, "0");
    ifx_gphy_0->data = &mode_0;
    ifx_gphy_0->read_proc = gphy_proc_mode_read;
    ifx_gphy_0->write_proc = gphy_proc_mode_write;
 //   create_proc_read_entry("mode", 0, ifx_gphy_dir, gphy_proc_mode,  NULL);

    ifx_gphy_0 = create_proc_entry("phy0_mdio", 0, ifx_gphy_dir);
    if (ifx_gphy_0 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (phy0_mdio) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(mdio_data_0.name, "phy0_mdio");
    strcpy(mdio_data_0.value, "0xB");
    strcpy(mdio_data_0.gphyNum, "0");
    ifx_gphy_0->data = &mdio_data_0;
    ifx_gphy_0->read_proc = gphy_proc_mdio_read;
    ifx_gphy_0->write_proc = gphy_proc_mdio_write;

    if (IFX_GPHY_DEFAULT_FW == 0)
    {
      ifx_gphy_0 = create_proc_entry("phy1_mdio", 0, ifx_gphy_dir);
      if (ifx_gphy_0 == NULL) {
          printk(KERN_ERR "%s: Create proc directory (phy1_mdio) failed!!!\n", __func__);
          return IFX_ERROR;
      }

      strcpy(mdio_data_1.name, "phy1_mdio");
      strcpy(mdio_data_1.value, "0xC");
      strcpy(mdio_data_0.gphyNum, "0");
      ifx_gphy_0->data = &mdio_data_1;
      ifx_gphy_0->read_proc = gphy_proc_mdio_read;
      ifx_gphy_0->write_proc = gphy_proc_mdio_write;
    }

    ifx_gphy_0 = create_proc_entry("reset", 0, ifx_gphy_dir);
    if (ifx_gphy_0 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (reset) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(reset_data_0.name, "reset");
    strcpy(reset_data_0.value, "0");
    strcpy(mdio_data_0.gphyNum, "0");
    ifx_gphy_0->data = &reset_data_0;
    ifx_gphy_0->read_proc = gphy_proc_reset_read;
    ifx_gphy_0->write_proc = gphy_proc_reset_gphy0_write;

    ifx_gphy_0 = create_proc_entry("power", 0, ifx_gphy_dir);
    if (ifx_gphy_0 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (reset) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(power_data_0.name, "power");
    strcpy(power_data_0.value, "1");
    strcpy(mdio_data_0.gphyNum, "0");
    ifx_gphy_0->data = &power_data_0;
    ifx_gphy_0->read_proc = gphy_proc_power_read;
    ifx_gphy_0->write_proc = gphy_proc_power_write;

    /* gphy1 proc */
    ifx_gphy_dir = proc_mkdir ("driver/ifx_gphy/gphy1", NULL);
    if (ifx_gphy_dir == NULL) {
        printk(KERN_ERR "%s: Create proc directory (/driver/ifx_gphy/gphy1) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    ifx_gphy_1 = create_proc_entry("mode", 0, ifx_gphy_dir);
    if (ifx_gphy_1 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (mode) failed!!!\n", __func__);
        return IFX_ERROR;
    }
    strcpy(mode_1.name, "mode");
    strcpy(mode_1.value, "GE");
    strcpy(mode_1.gphyNum, "1");
    ifx_gphy_1->data = &mode_1;
    ifx_gphy_1->read_proc = gphy_proc_mode_read;
    ifx_gphy_1->write_proc = gphy_proc_mode_write;
//    create_proc_read_entry("mode", 0, ifx_gphy_dir, gphy_proc_mode,  NULL);

    ifx_gphy_1 = create_proc_entry("phy0_mdio", 0, ifx_gphy_dir);
    if (ifx_gphy_1 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (phy0_mdio) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(mdio_data_2.name, "phy0_mdio");
    strcpy(mdio_data_2.value, "0xD");
    strcpy(mdio_data_0.gphyNum, "1");
    ifx_gphy_1->data = &mdio_data_2;
    ifx_gphy_1->read_proc = gphy_proc_mdio_read;
    ifx_gphy_1->write_proc = gphy_proc_mdio_write;

    if (IFX_GPHY_DEFAULT_FW == 0)
    {
      ifx_gphy_1 = create_proc_entry("phy1_mdio", 0, ifx_gphy_dir);
      if (ifx_gphy_1 == NULL) {
          printk(KERN_ERR "%s: Create proc directory (phy1_mdio) failed!!!\n", __func__);
          return IFX_ERROR;
      }

      strcpy(mdio_data_3.name, "phy1_mdio");
      strcpy(mdio_data_3.value, "0xE");
      strcpy(mdio_data_0.gphyNum, "1");
      ifx_gphy_1->data = &mdio_data_3;
      ifx_gphy_1->read_proc = gphy_proc_mdio_read;
      ifx_gphy_1->write_proc = gphy_proc_mdio_write;
    }

    ifx_gphy_1 = create_proc_entry("reset", 0, ifx_gphy_dir);
    if (ifx_gphy_1 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (reset) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(reset_data_1.name, "reset");
    strcpy(reset_data_1.value, "0");
    strcpy(mdio_data_0.gphyNum, "1");
    ifx_gphy_1->data = &reset_data_1;
    ifx_gphy_1->read_proc = gphy_proc_reset_read;
    ifx_gphy_1->write_proc = gphy_proc_reset_gphy1_write;

    ifx_gphy_1 = create_proc_entry("power", 0, ifx_gphy_dir);
    if (ifx_gphy_0 == NULL) {
        printk(KERN_ERR "%s: Create proc directory (reset) failed!!!\n", __func__);
        return IFX_ERROR;
    }

    strcpy(power_data_1.name, "power");
    strcpy(power_data_1.value, "1");
    strcpy(mdio_data_0.gphyNum, "1");
    ifx_gphy_1->data = &power_data_1;
    ifx_gphy_1->read_proc = gphy_proc_power_read;
    ifx_gphy_1->write_proc = gphy_proc_power_write;


    return IFX_SUCCESS;
}

/** remove of the proc entries, \used ifx_eth_module_exit */
static void gphy_proc_delete(void)
{

    #if 0
    remove_proc_entry("version", gphy_drv_ver);
    remove_proc_entry("clk", gphy_drv_ver);
    remove_proc_entry("led", gphy_drv_ver);

    remove_proc_entry("mode", gphy_drv_ver);
    remove_proc_entry("phy0_mdio", gphy_drv_ver);
    remove_proc_entry("phy1_mdio", gphy_drv_ver);
    remove_proc_entry("gphy1_reset", gphy_drv_ver);
    remove_proc_entry("gphy1_power", gphy_drv_ver);
    remove_proc_entry("driver/ifx_gphy/gphy0",  NULL);
    remove_proc_entry("driver/ifx_gphy/gphy1",  NULL);
    remove_proc_entry("driver/ifx_gphy",  NULL);
    #endif
}

int vr9_gphy_firmware_load(void)
{
    int i;
    unsigned int value, value2;
    char *ptr;

    value = (u32)gphy_fw_dma;
    value2 = (value & 0xFFFF);

    value2 = 65536 - value2;

    memset(gphy_fw_dma, 0, sizeof(gphy_fw_dma));
    ptr = gphy_fw_dma;

    /** just backup when want to cleanup the module */

    ptr += value2;
    for(i=0;i<65536;i++)
    {
if (IFX_GPHY_DEFAULT_FW == 1)    	
       *(ptr+i) = gphy_ge_fw_data[i];
else if (IFX_GPHY_DEFAULT_FW == 0)
       *(ptr+i) = gphy_fe_fw_data[i];
else
       *(ptr+i) = gphy_ge_fw_data[i];
    }

    value = (u32)gphy_fw_dma;
    value = value & 0xFFFF0000;
    value = value + 0x10000;
    value = value & 0xFFFFFF;
    printk("GPHY FIRMWARE LOAD SUCCESSFULLY AT ADDR : %x\n",value);

  if (IFX_GPHY_DEFAULT_FW == 1)
  {
    /* Load GPHY0 firmware module  */
    SW_WRITE_REG32( value, GFS_ADD0);

    /* Load GPHY1 firmware module  */
    SW_WRITE_REG32( value, GFS_ADD1);
  }

  if (IFX_GPHY_DEFAULT_FW == 0)
  {
    /* Load GPHY0 firmware module  */
    SW_WRITE_REG32( value, GFS_ADD0);

    /* Load GPHY1 firmware module  */
    SW_WRITE_REG32( value, GFS_ADD1);
  }

  return 0;
}


/** Initilization GPHY module */
int ifx_phy_module_init (void)
{
  int gphy_numbers;
  char ver_str[128] = {0};

  gphy_numbers = 2;

#if defined(CONFIG_VR9)
    /* RESET GPHY */

    if(vr9_gphy_reset(gphy_numbers) == 1)
    	printk(KERN_ERR "GPHY driver init RESET FAILED !!\n");

    /* Load GPHY firmware */
    vr9_gphy_firmware_load();

    /* Wait 2s */
    ifxmips_mdelay(200);

    /* RESET GPHY */
    if(vr9_gphy_reset_released(gphy_numbers) == 1)
    	printk(KERN_ERR "GPHY driver init RELEASE FAILED !!\n");

    /* take note on PMU register */
    /* HW init of the GPHY */
    vr9_phy_hw_init();


#endif /* CONFIG_VR9*/

    /* Create proc entry */
    gphy_proc_create();

    /* Print the driver version info */
    gphy_drv_ver(ver_str);
    printk(KERN_INFO "%s", ver_str);

    return  0;

}


void  ifx_phy_module_exit (void)
{
 #if 0
    int i;

    /*Unregister with DMA core driver */
    dma_setup_uninit();
    /* unregister the network devices */
    for (i=0; i< NUM_ETH_INF ; i++) {
        unregister_netdev(ifx_eth_dev[i]);
        free_netdev(ifx_eth_dev[i]);
    }
  #endif
    gphy_proc_delete();
}

module_init(ifx_phy_module_init);
module_exit(ifx_phy_module_exit);

MODULE_AUTHOR("Sammy Wu");
MODULE_DESCRIPTION("IFX GPHY driver (Supported VR9)");
MODULE_LICENSE("GPL");
MODULE_VERSION(IFX_DRV_MODULE_VERSION);

