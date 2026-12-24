#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/resource.h>

#include <linux/console.h>
#include <asm/serial.h>

#include <linux/tty.h>
#include <linux/time.h>
#include <linux/serial_core.h>
#include <linux/serial.h>
#include <linux/serial_8250.h>
#include <linux/miscdevice.h>

#include <asm/delay.h>

#include <atheros.h>

u32
ath_otp_read(u32 addr)
{
	u32	rdata, i = 0;

	if (addr >= ATH_OTP_SIZE)
		return 0xdeadbeef;

	rdata = ath_reg_rd(ATH_OTP_MEM_ADDRESS + addr);

	do {
		if (i++ > 65536)
			return 0xdeadbeef;

		udelay(1);

		rdata = ath_reg_rd(ATH_OTP_STATUS0_ADDRESS);

	} while(OTP_STATUS0_EFUSE_ACCESS_BUSY_GET(rdata) ||
		!OTP_STATUS0_EFUSE_READ_DATA_VALID_GET(rdata));

	return (ath_reg_rd(ATH_OTP_STATUS1_ADDRESS));

}
EXPORT_SYMBOL(ath_otp_read);

u32
ath_otp_write(u32 addr, u32 data)
{
	u32	rdata;

	if (addr >= ATH_OTP_SIZE)
		return 0xdeadbeef;

#define ATH_OTP_MAGIC		0x10ad079

	ath_reg_wr(ATH_OTP_LDO_CONTROL, 1);

	while ((ath_reg_rd(ATH_OTP_LDO_STATUS) & 1) == 0);

	ath_reg_wr(ATH_OTP_INTF0_ADDRESS, ATH_OTP_MAGIC);

	ath_reg_wr(ATH_OTP_MEM_ADDRESS + addr, data);
	udelay(500);

	ath_reg_wr(ATH_OTP_LDO_CONTROL, 0);

	while ((ath_reg_rd(ATH_OTP_LDO_STATUS) & 1) != 0);

	return 0;

}
EXPORT_SYMBOL(ath_otp_write);

static ssize_t
ath_otp_fop_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	unsigned int	val, i, pos = (unsigned int)*ppos;

	for (i = 0; i < count; i += sizeof(val), pos += sizeof(val)) {

		val = ath_otp_read(pos);

		if (val == 0xdeadbeef)
			break;

		if (copy_to_user(buf + i, &val, sizeof(val)))
			return -EFAULT;
	}

 	*ppos += i;
 	return i;
}

static struct file_operations ath_otp_fops = {
	.read		= ath_otp_fop_read,
};

static struct miscdevice ath_otp_miscdev = {
	ATH_OTP_MINOR,
	"otp",
	&ath_otp_fops
};


static int __init
ath_otp_init(void)
{
	u32	tdata;

	printk("%s: Registering OTP ", __func__);

	if ((tdata = misc_register(&ath_otp_miscdev))) {
		printk("failed %d\n", tdata);
		return tdata;
	} else {
		printk("success\n");
	}

	return 0;
}

late_initcall(ath_otp_init);

