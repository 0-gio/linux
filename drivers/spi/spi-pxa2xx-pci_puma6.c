/*
 * CE4100's SPI device is more or less the same one as found on PXA
 *
 */
#include <linux/pci.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/spi/spi.h>
#include <linux/module.h>
#include <linux/spi/pxa2xx_spi.h>

#define CE4200_NUM_SPI_MASTER 1
#define CE4200_NUM_CHIPSELECT 4
#define CE4X00_SPI_MAX_SPEED  1843200
#define CE5X00_SPI_MAX_SPEED  5000000


#define GEN3_BOARD_INFO_CONFIG

#ifdef  SPI_CE_DEBUG
#define spi_dbg(fmt, args...) do \
                             { \
                               printk(KERN_INFO fmt, ##args); \
                              } while(0)
#else
#define spi_dbg(fmt,args...) do {} while(0)
#endif
#ifdef CONFIG_GEN3_SPI
#ifdef GEN3_BOARD_INFO_CONFIG
struct spi_board_info CE4X00_spi_devices[]={
  {
    .modalias = "spidev",
    .chip_select = 0,
    .max_speed_hz = CE4X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 1,
    .max_speed_hz = CE4X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 2,
    .max_speed_hz = CE4X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 3,
    .max_speed_hz = CE4X00_SPI_MAX_SPEED,
    .bus_num = 0,
  }
};

struct spi_board_info CE5X00_spi_devices[]={
  {
    .modalias = "spidev",
    .chip_select = 0,
    .max_speed_hz = CE5X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 1,
    .max_speed_hz = CE5X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 2,
    .max_speed_hz = CE5X00_SPI_MAX_SPEED,
    .bus_num = 0,
  },
  {
    .modalias = "spidev",
    .chip_select = 3,
    .max_speed_hz = CE5X00_SPI_MAX_SPEED,
    .bus_num = 0,
  }
};

static void add_spi_dev_devices(void)
{
  unsigned int id;

        spi_dbg("add CE SPI board info\n");
        intelce_get_soc_info(&id, NULL);
        switch (id)
        {
                case CE5300_SOC_DEVICE_ID:
                        spi_register_board_info(CE5X00_spi_devices,ARRAY_SIZE(CE5X00_spi_devices));
                break;
                case CE4200_SOC_DEVICE_ID:
                default:
                        spi_register_board_info(CE4X00_spi_devices,ARRAY_SIZE(CE4X00_spi_devices));
                        break;
        }
}
static void remove_spi_dev_devices(void)
{
  unsigned int id;

        spi_dbg("remove CE SPI board info\n");
        intelce_get_soc_info(&id, NULL);
        switch (id)
        {
                case CE5300_SOC_DEVICE_ID:
                        spi_unregister_board_info(CE5X00_spi_devices, ARRAY_SIZE(CE5X00_spi_devices));
                        break;
                case CE4200_SOC_DEVICE_ID:
                default:
                        spi_unregister_board_info(CE4X00_spi_devices, ARRAY_SIZE(CE4X00_spi_devices));
                        break;
        }
}

#endif
#endif

static int ce4100_spi_probe(struct pci_dev *dev,
		const struct pci_device_id *ent)
{
	struct platform_device_info pi;
	int ret;
	struct platform_device *pdev;
	struct pxa2xx_spi_master spi_pdata;
	struct ssp_device *ssp;
        unsigned int id;

	ret = pcim_enable_device(dev);
	if (ret)
		return ret;

	ret = pcim_iomap_regions(dev, 1 << 0, "PXA2xx SPI");
	if (ret)
		return ret;

	memset(&spi_pdata, 0, sizeof(spi_pdata));
	spi_pdata.num_chipselect = dev->devfn;
	spi_pdata.num_chipselect = CE4200_NUM_CHIPSELECT;
	ssp = &spi_pdata.ssp;
	ssp->phys_base = pci_resource_start(dev, 0);
	ssp->mmio_base = pcim_iomap_table(dev)[0];
	if (!ssp->mmio_base) {
		dev_err(&dev->dev, "failed to ioremap() registers\n");
		return -EIO;
	}
	ssp->irq = dev->irq;
	ssp->port_id = dev->devfn;
	ssp->port_id = CE4200_NUM_SPI_MASTER-1;
        intelce_get_soc_info(&id, NULL);
        switch (id)
        {
                case CE5300_SOC_DEVICE_ID:
                        ssp->type = CE5X00_SSP;
                        printk("ssp type is CE5X00 SSP\n");
                        break;
                case CE4200_SOC_DEVICE_ID:
                default:
                        ssp->type = CE4100_SSP;
                        printk("ssp type is CE4100 SSP\n");
                        break;
        }

	memset(&pi, 0, sizeof(pi));
	pi.parent = &dev->dev;
	pi.name = "pxa2xx-spi";
	pi.id = ssp->port_id;
	pi.data = &spi_pdata;
	pi.size_data = sizeof(spi_pdata);

	pdev = platform_device_register_full(&pi);
	if (IS_ERR(pdev))
		return PTR_ERR(pdev);
#ifdef CONFIG_OF
        pdev->dev.of_node = dev->dev.of_node;
#endif
#ifdef CONFIG_GEN3_SPI
#ifdef GEN3_BOARD_INFO_CONFIG
        add_spi_dev_devices();
#endif
#endif

	pci_set_drvdata(dev, pdev);

	return 0;
}

static void ce4100_spi_remove(struct pci_dev *dev)
{
	struct platform_device *pdev = pci_get_drvdata(dev);
#ifdef CONFIG_GEN3_SPI
#ifdef GEN3_BOARD_INFO_CONFIG
        remove_spi_dev_devices();
#endif
#endif

	platform_device_unregister(pdev);
}
#ifdef CONFIG_PM
static int ce4XXX_spi_suspend(struct pci_dev *dev, pm_message_t state)
{
        spi_dbg("Start to do spi pci suspend\n");
        pci_save_state(dev);
        pci_set_power_state(dev, pci_choose_state(dev, state));
        return 0;
}

static int ce4XXX_spi_resume(struct pci_dev *dev)
{
        spi_dbg("Start to do spi pci resume\n");
        pci_set_power_state(dev, PCI_D0);
        pci_restore_state(dev);

        return 0;
}
#endif

static DEFINE_PCI_DEVICE_TABLE(ce4100_spi_devices) = {
	{ PCI_DEVICE(PCI_VENDOR_ID_INTEL, 0x2e6a) },
	{ },
};
MODULE_DEVICE_TABLE(pci, ce4100_spi_devices);

static struct pci_driver ce4100_spi_driver = {
	.name           = "ce4100_spi",
	.id_table       = ce4100_spi_devices,
	.probe          = ce4100_spi_probe,
	.remove         = ce4100_spi_remove,
#ifdef CONFIG_PM
        .suspend        = ce4XXX_spi_suspend,
        .resume         = ce4XXX_spi_resume,
#endif

};

module_pci_driver(ce4100_spi_driver);

MODULE_DESCRIPTION("CE4100 PCI-SPI glue code for PXA's driver");
MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("Sebastian Andrzej Siewior <bigeasy@linutronix.de>");
