/*
 * Copyright 2011, Realtek Semiconductor Corp.
 *
 * arch/rlx/bsp/rtl_usb_phy.c
 *
 * $Author: kehsieh $
 * 
 * USB PHY access and USB MAC identification
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <asm/delay.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/platform_device.h>
#include <bspchip.h>
#include <rtl_usb_phy.h>

#define PADDR(addr)  ((addr) & 0x1FFFFFFF)
static u64 bsp_usb_dmamask = 0xFFFFFFFFUL;
/* USB Host Controller */
#ifdef CONFIG_USB_OHCI_HCD
static struct resource bsp_usb_ohci_resource[] = {
        [0] = {
                .start = PADDR(BSP_OHCI_BASE),
                .end   = PADDR(BSP_OHCI_BASE) + BSP_OHCI_SIZE - 1,
                .flags = IORESOURCE_MEM,
        },
        [1] = {
                .start = BSP_USB_H_IRQ,
                .end   = BSP_USB_H_IRQ,
                .flags = IORESOURCE_IRQ,
        }
};

static struct platform_device bsp_usb_ohci_device = {
        .name          = "rtl86xx-ohci",
        .id            = -1,
        .num_resources = ARRAY_SIZE(bsp_usb_ohci_resource),
        .resource      = bsp_usb_ohci_resource,
        .dev           = {
                .dma_mask = &bsp_usb_dmamask,
                .coherent_dma_mask = 0xFFFFFFFFUL,
        }
};
#endif
#ifdef CONFIG_USB_EHCI_HCD
static struct resource bsp_usb_ehci_resource[] = {
        [0] = {
                .start = PADDR(BSP_EHCI_BASE),
                .end   = PADDR(BSP_EHCI_BASE) + BSP_EHCI_SIZE - 1,
                .flags = IORESOURCE_MEM,
        },
        [1] = {
                .start = BSP_USB_H_IRQ,
                .end   = BSP_USB_H_IRQ,
                .flags = IORESOURCE_IRQ,
        }
};



static struct platform_device bsp_usb_ehci_device = {
        .name          = "rtl86xx-ehci",
        .id            = -1,
        .num_resources = ARRAY_SIZE(bsp_usb_ehci_resource),
        .resource      = bsp_usb_ehci_resource,
        .dev           = {
                .dma_mask = &bsp_usb_dmamask,
                .coherent_dma_mask = 0xFFFFFFFFUL,
        }
};
#endif

static struct platform_device *bsp_usb_devs[] __initdata = {
        #ifdef CONFIG_USB_OHCI_HCD
        &bsp_usb_ohci_device,
        #endif
        #ifdef CONFIG_USB_EHCI_HCD
        &bsp_usb_ehci_device,
        #endif
};



/* ============== EHCI ============ */
#define LOOP_LIMIT 100000
#define UTMI_NOP   (1<<12)
#define UTMI_LOAD  (0<<12)
#define BUILD_CMD(vp,vctrl) (((vp)&0xf)<<13)|(((vctrl)&0xf)<<8)
#define UTMI_BUSY(x) (x&(1<<17))
static u32 utmi_wait(void) {
	u32 __reg, __c = 0;
	do { 
		__c++; 
		__reg = le32_to_cpu(REG32(BSP_EHCI_UTMI_CTRL));	
		if (unlikely(__c>LOOP_LIMIT)) { 
			printk("utmi_wait timeout\n"); 
			return 0;
		}
	} while (UTMI_BUSY(__reg));
	return __reg;
}

static void utmi_set(u32 v) {
	utmi_wait();
	REG32(BSP_EHCI_UTMI_CTRL) = cpu_to_le32(v);	
}

static u32 utmi_get(void) {	
	u32 reg;
	reg = utmi_wait();
	return reg;
}

static int ehci_phy_get(struct rtk_usb_phy *phy, u8 port, u8 reg, u8 *data) {
		
	// send [3:0]
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_NOP);
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_LOAD);
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_NOP);
	
	// send [7:4]
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_NOP);
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_LOAD);
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_NOP);
	
	*data = utmi_get() & 0xff;
	
	return 0;
}


static int ehci_is_valid_param(u8 port, u8 reg) {	
	if (port > 1)
		return 0;
	
	if (((reg >= 0xe0) && (reg <= 0xe7)) ||
	   ((reg >= 0xf0) && (reg <= 0xf7)) ||
	   ((reg >= 0xb0) && (reg <= 0xb7)))
			return 1;
	
	return 0;
}

static int __ehci_phy_read(struct rtk_usb_phy *phy, u8 port, u8 reg, u16 *val) {
	int ret = 0;	
	u8 data;
	
	//printk("%s(%d): %02x %02x %d\n",__func__,__LINE__,port,reg,ehci_is_valid_param(port, reg));
	if (!ehci_is_valid_param(port, reg))
		return -EINVAL;
	
	if (!((reg >= 0xb0) && (reg <= 0xb7)))
		reg -= 0x20;
	
	ehci_phy_get(phy, 0xff, reg, &data);

	*val = data;

	return ret;
}

static int __ehci_phy_write(struct rtk_usb_phy *phy, u8 port, u8 reg, u16 val) {
	
	if (!ehci_is_valid_param(port, reg))
		return -EINVAL;
	
	if (port)
		REG32(BSP_USB_PHY_CTRL) = (REG32(BSP_USB_PHY_CTRL) & ~0xff0000) | ((val & 0xff) << 16);
	else
		REG32(BSP_USB_PHY_CTRL) = (REG32(BSP_USB_PHY_CTRL) & ~0xff) | (val & 0xff);
	
	// send [3:0]
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_NOP);
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_LOAD);
	utmi_set(BUILD_CMD(phy->vport,reg&0xf)|UTMI_NOP);
	
	// send [7:4]
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_NOP);
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_LOAD);
	utmi_set(BUILD_CMD(phy->vport,reg>>4)|UTMI_NOP);
	
	return 0;
	
}

static int __ehci_phy_get_next(struct rtk_usb_phy *phy, u8 port, int *reg) {
	if (port > 1)
		return -EINVAL;
	
	if (*reg < 0)
		*reg = 0xe0;
	else if ((*reg >= 0xe0) && (*reg <= 0xe6))
		*reg += 1;
	else if (*reg == 0xe7)
		*reg = 0xf0;
	else if ((*reg >= 0xf0) && (*reg <= 0xf6))
		*reg += 1;
	else
		return -EINVAL;	

	return 0;
}

static void __ehci_phy_init(struct rtk_usb_phy *phy) {
	
	REG32(0xb8021094) = 0x80008000; 
	/* port 0&1 */
	if(IS_RTL8685) {
#if 1
		if (phy->port==0) {
			__ehci_phy_write(phy, 0, 0xE0, 0x9C);
			__ehci_phy_write(phy, 0, 0xE1, 0xAC);
			__ehci_phy_write(phy, 0, 0xE2, 0x9A);
			__ehci_phy_write(phy, 0, 0xE3, 0xC1);
			__ehci_phy_write(phy, 0, 0xE4, 0x01);
			__ehci_phy_write(phy, 0, 0xE5, 0x9D);
			__ehci_phy_write(phy, 0, 0xE6, 0x98);
			__ehci_phy_write(phy, 0, 0xE7, 0x1D);
			__ehci_phy_write(phy, 0, 0xF0, 0xFC);
			__ehci_phy_write(phy, 0, 0xF1, 0x8C);
			__ehci_phy_write(phy, 0, 0xF2, 0x00);
			__ehci_phy_write(phy, 0, 0xF3, 0x11);
			__ehci_phy_write(phy, 0, 0xF4, 0xFB);
			__ehci_phy_write(phy, 0, 0xF5, 0xD2);
			__ehci_phy_write(phy, 0, 0xF6, 0x00);
		} else {
			__ehci_phy_write(phy, 1, 0xE0, 0x9C);
			__ehci_phy_write(phy, 1, 0xE1, 0xAC);
			__ehci_phy_write(phy, 1, 0xE2, 0x99);
			__ehci_phy_write(phy, 1, 0xE3, 0xC1);
			__ehci_phy_write(phy, 1, 0xE4, 0x01);
			__ehci_phy_write(phy, 1, 0xE5, 0x9D);
			__ehci_phy_write(phy, 1, 0xE6, 0x98);
			__ehci_phy_write(phy, 1, 0xE7, 0x1D);
			__ehci_phy_write(phy, 1, 0xF0, 0xFC);
			__ehci_phy_write(phy, 1, 0xF1, 0x8C);
			__ehci_phy_write(phy, 1, 0xF2, 0x00);
			__ehci_phy_write(phy, 1, 0xF3, 0x11);
			__ehci_phy_write(phy, 1, 0xF4, 0xFB);
			__ehci_phy_write(phy, 1, 0xF5, 0xD2);
			__ehci_phy_write(phy, 1, 0xF6, 0x00);
		}
#else
		__ehci_phy_write(phy, 0, 0xE0, 0x99);
		__ehci_phy_write(phy, 0, 0xE1, 0xA8);
		__ehci_phy_write(phy, 0, 0xE2, 0x9A);
		__ehci_phy_write(phy, 0, 0xE3, 0xC1);
		__ehci_phy_write(phy, 0, 0xE4, 0x01);
		__ehci_phy_write(phy, 0, 0xE5, 0x9D);
		__ehci_phy_write(phy, 0, 0xE6, 0x98);
		__ehci_phy_write(phy, 0, 0xE7, 0x1D);
		__ehci_phy_write(phy, 0, 0xF0, 0xFC);
		__ehci_phy_write(phy, 0, 0xF1, 0x8C);
		__ehci_phy_write(phy, 0, 0xF2, 0x00);
		__ehci_phy_write(phy, 0, 0xF3, 0x11);
		__ehci_phy_write(phy, 0, 0xF4, 0xFB);
		__ehci_phy_write(phy, 0, 0xF5, 0xD2);
		__ehci_phy_write(phy, 0, 0xF6, 0x00);

        __ehci_phy_write(phy, 1, 0xE0, 0x99);
        __ehci_phy_write(phy, 1, 0xE1, 0xA8);
        __ehci_phy_write(phy, 1, 0xE2, 0x9A);
        __ehci_phy_write(phy, 1, 0xE3, 0xC1);
        __ehci_phy_write(phy, 1, 0xE4, 0x01);
        __ehci_phy_write(phy, 1, 0xE5, 0x9D);
        __ehci_phy_write(phy, 1, 0xE6, 0x98);
        __ehci_phy_write(phy, 1, 0xE7, 0x1D);
        __ehci_phy_write(phy, 1, 0xF0, 0xFC);
        __ehci_phy_write(phy, 1, 0xF1, 0x8C);
        __ehci_phy_write(phy, 1, 0xF2, 0x00);
        __ehci_phy_write(phy, 1, 0xF3, 0x11);
        __ehci_phy_write(phy, 1, 0xF4, 0xFB);
        __ehci_phy_write(phy, 1, 0xF5, 0xD2);
        __ehci_phy_write(phy, 1, 0xF6, 0x00);
#endif		

	}	
}

static struct rtk_usb_phy ehci_phy0 = {
	.name = "ehci-phy0",	
	.port = 0,
	.vport = 1,
	.phy_init = __ehci_phy_init,
	.phy_read = __ehci_phy_read,
	.phy_write = __ehci_phy_write,
	.phy_get_next = __ehci_phy_get_next,
};

static struct rtk_usb_phy ehci_phy1 = {
	.name = "ehci-phy1",	
	.port = 1,
	.vport = 2,
	.phy_init = __ehci_phy_init,
	.phy_read = __ehci_phy_read,
	.phy_write = __ehci_phy_write,
	.phy_get_next = __ehci_phy_get_next,
};

unsigned char ehci_phy_read(unsigned char phy_port, unsigned char reg) {
	
	u16 data;
	struct rtk_usb_phy *phy = phy_port ? &ehci_phy1 : &ehci_phy0;
		
	if (!__ehci_phy_read(phy, phy_port, reg, &data))
		return data;
	else
		return  0;
}

void ehci_phy_write(unsigned char phy_port, unsigned char reg, unsigned char val) {
	struct rtk_usb_phy *phy = phy_port ? &ehci_phy1 : &ehci_phy0;
	__ehci_phy_write(phy, phy_port, reg, val);
}


extern int rtk_usb_phy_register(struct rtk_usb_phy *phy);
static int __init bsp_usb_init(void)
{
        int ret;

	#if defined(CONFIG_USB_EHCI_HCD) || defined(CONFIG_USB_OHCI_HCD)	
	rtk_usb_phy_register(&ehci_phy0);
	rtk_usb_phy_register(&ehci_phy1);
	#endif 

    ret = platform_add_devices(bsp_usb_devs, ARRAY_SIZE(bsp_usb_devs));
    if (ret < 0) {
            printk("ERROR: unable to add devices\n");
            return ret;
    }

    return 0;
}

module_init(bsp_usb_init);
