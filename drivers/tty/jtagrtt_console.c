// SPDX-License-Identifier: GPL-2.0-only
/*
 *  jtagrtt console & tty driver
 *  based on intel's PTI driver (gpl 2.0), see drivers/misc/pti.c.
 */
#define pr_fmt(x) "jtagrtt: " x

#include <linux/console.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/libfdt.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_fdt.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/tty.h>
#include <linux/tty_driver.h>
#include <linux/tty_flip.h>

#define DRIVER_NAME       "jtagrtt"
#define TTY_NAME          "ttyRTT"
#define DRIVER_COMPATIBLE "avm,jtagrtt-console"

/* timeout starting when we detect a full write buffer after which we assume the link is dead */
#define JTAGRTT_UPCHAN_FULL_MSEC   200
#define JTAGRTT_WRITE_RETRY_UDELAY 3
#define JTAGRTT_TTY_MINOR_START   0
#define JTAGRTT_TTY_CONSOLE_MINOR JTAGRTT_TTY_MINOR_START
/* number of TTY devices to make available, must be backed by up+down channels */
#define JTAGRTT_TTY_MINOR_NUM     1
/* control block ID length in bytes, including the trailing null-terminator */
#define JTAGRTT_CONTROL_BLOCK_LEN 16

static const char CONTROL_BLOCK_ID[] = "FRITZ! RTT\0\0\0\0\0";
static_assert(ARRAY_SIZE(CONTROL_BLOCK_ID) == JTAGRTT_CONTROL_BLOCK_LEN, "control block ID must be 16 bytes long");
static const int CONSOLE_UP_CHANNEL_INDEX = 0;
static const int CONSOLE_DOWN_CHANNEL_INDEX = 0;
static const char CONSOLE_CHANNEL_NAME[] = "Console";

struct rtt_control {
	/* control block identifier, this must include a trailing '\0' */
	char id[JTAGRTT_CONTROL_BLOCK_LEN];
	uint32_t num_up_channels;
	uint32_t num_down_channels;
};
static_assert(sizeof(struct rtt_control) == 24, "header of JTAG-RTT control block must be 24 bytes long");

/*
 * RTT channel, may be either an up or down channel.
 * The array of channels this is part of determines which type it is.
 */
struct rtt_channel {
	/* physical address of channel name string. */
	phys_addr_t name_addr;
	/* physical address of buffer used to transmit data. */
	phys_addr_t buffer_addr;
	/* size of data buffer in bytes. */
	uint32_t size;
	/* write position within the buffer in bytes. */
	volatile uint32_t write_pos;
	/* read position within the buffer in bytes. */
	volatile uint32_t read_pos;
	/*
	 * buffer flags.
	 * Segger's JTAG-RTT "specification" tells us the following:
	 *   Flags[31:24]:	Used for validity check, must be zero.
	 *   Flags[23:2]:	Reserved for future use.
	 *   Flags[1:0]:	RTT operating mode.
	 * The operating mode can be set to:
	 *   0 = mustn't block during write, stop immediately
	 *   1 = mustn't block during write, write until full and stop
	 *   2 = block during write, write everything.
	 * (denoted by rtt_write_mode below.)
	 */
	uint32_t flags;
};
static_assert(sizeof(struct rtt_channel) == 24, "JTAG-RTT channel descriptor must be 24 bytes long");
struct rtt_up_channel { struct rtt_channel c; };
struct rtt_down_channel { struct rtt_channel c; };

enum rtt_write_mode {
	RTT_MODE_SKIP  = 0,
	RTT_MODE_TRIM  = 1,
	RTT_MODE_BLOCK = 2,
	RTT_MODE_MASK  = 3,
};

struct jtagrtt_driver_data {
	/* memory mapping */
	phys_addr_t control_block_phys;
	uint32_t control_block_size;
	struct rtt_control __iomem *control_block;
	/* tty stuff */
	struct tty_port port[JTAGRTT_TTY_MINOR_NUM];
	struct timer_list poll_timer;

	/* only for upchannel 0 so far */
	unsigned long up_channel_full_timeout;
};
static struct jtagrtt_driver_data driver_data;

struct jtagrtt_tty_data {
	struct jtagrtt_driver_data *driver_data;
};

static struct rtt_up_channel __iomem *jtagrtt_up_channel(struct rtt_control *control_block, uint32_t index)
{
	uint32_t offset;

	if (index >= ioread32(&control_block->num_up_channels))
		return ERR_PTR(-ENODEV);

	offset = sizeof(struct rtt_control) + index * sizeof(struct rtt_channel);
	return (struct rtt_up_channel __iomem *) ((uintptr_t) control_block + offset);
}

static struct rtt_down_channel __iomem *jtagrtt_down_channel(struct rtt_control *control_block, uint32_t index)
{
	uint32_t offset;

	if (index >= ioread32(&control_block->num_down_channels))
		return ERR_PTR(-ENODEV);

	offset = sizeof(struct rtt_control) +
		 (ioread32(&control_block->num_up_channels) + index) * sizeof(struct rtt_channel);
	return (struct rtt_down_channel __iomem *) ((uintptr_t) control_block + offset);
}

static int jtagrtt_channel_read(struct jtagrtt_driver_data *drv, struct rtt_down_channel __iomem *chan_, char *buf,
				int count)
{
	struct rtt_channel __iomem *chan = &chan_->c;
	uint32_t chansize = ioread32(&chan->size);
	phys_addr_t phys_chanaddr = (uintptr_t) ioread32(&chan->buffer_addr);
	void __iomem *chanaddr = (void __iomem *) drv->control_block + (phys_chanaddr - drv->control_block_phys);
	uint32_t remaining = count;

	if (count <= 0)
		return 0;

	while (remaining > 0) {
		uint32_t read_pos_now  = ioread32(&chan->read_pos);
		uint32_t write_pos_now = ioread32(&chan->write_pos);

		if (read_pos_now == write_pos_now)
			break;

		*buf = ioread8(chanaddr + read_pos_now);

		buf += 1;
		remaining -= 1;
		iowrite32((read_pos_now + 1) % chansize, &chan->read_pos);
	}

	return count - remaining;
}

static int jtagrtt_channel_write(struct jtagrtt_driver_data *drv, struct rtt_up_channel __iomem *chan_, const char *buf,
				 int count)
{
	struct rtt_channel __iomem *chan = &chan_->c;
	uint32_t chansize = ioread32(&chan->size);
	phys_addr_t phys_chanaddr = (uintptr_t) ioread32(&chan->buffer_addr);
	/* reading this here assumes that the mode will not change while writing. */
	enum rtt_write_mode mode = ioread32(&chan->flags) & RTT_MODE_MASK;
	void __iomem *chanaddr = (void __iomem *) drv->control_block + (phys_chanaddr - drv->control_block_phys);
	uint32_t remaining = count;

	if (!(mode == RTT_MODE_TRIM || mode == RTT_MODE_BLOCK))
		return 0;

	if (count <= 0)
		return 0;

	while (remaining > 0) {
		uint32_t read_pos_now  = ioread32(&chan->read_pos);
		uint32_t write_pos_now = ioread32(&chan->write_pos);

		if ((write_pos_now + 1) % chansize == read_pos_now) {
			/* no more space to write. use mode to decide what to do. */
			if (mode == RTT_MODE_TRIM) {
				break;
			} else if (mode == RTT_MODE_BLOCK) {
				cpu_relax();
				continue;
			}
		}

		iowrite8(*buf, chanaddr + write_pos_now);

		buf += 1;
		remaining -= 1;
		iowrite32((write_pos_now + 1) % chansize, &chan->write_pos);
	}

	return count - remaining;
}

/* use this for debugging eg. during early boot or with other consoles enabled. */
#if 0
void status(uint32_t val)
{
	if (!driver_data.control_block)
		return;

	iowrite32(val, (void *) driver_data.control_block + 24 * 4);
	dmb();
	invalidate_kernel_vmap_range(driver_data.control_block, driver_data.control_block_size);
}
EXPORT_SYMBOL(status);
#endif

static struct tty_driver *jtagrtt_tty_driver;

static int jtagrtt_tty_open(struct tty_struct *tty, struct file *filp)
{
	if (!tty->driver_data)
		return -ENODEV;

	if (!((struct jtagrtt_tty_data *) tty->driver_data)->driver_data)
		return -ENODEV;

	return tty_port_open(tty->port, tty, filp);
}

static void jtagrtt_tty_close(struct tty_struct *tty, struct file *filp)
{
	tty_port_close(tty->port, tty, filp);
}

static int jtagrtt_tty_write(struct tty_struct *tty, const unsigned char *buf, int len)
{
	struct jtagrtt_tty_data *tty_data = tty->driver_data;
	struct jtagrtt_driver_data *driver_data;
	struct rtt_up_channel *upchan;
	int written;

	if (len < 0)
		return -EINVAL;

	if (!tty_data)
		return -EFAULT;

	driver_data = tty_data->driver_data;

	if (!driver_data)
		return -EFAULT;

	upchan = jtagrtt_up_channel(driver_data->control_block, CONSOLE_UP_CHANNEL_INDEX);
	if (IS_ERR(upchan))
		return PTR_ERR(upchan);

	written = jtagrtt_channel_write(driver_data, upchan, buf, len);

	return written;
}

static int jtagrtt_tty_write_room(struct tty_struct *tty)
{
	struct jtagrtt_tty_data *tty_data = tty->driver_data;
	struct jtagrtt_driver_data *driver_data;
	struct rtt_up_channel *upchan;
	uint32_t chansize, write_room;

	if (!tty_data)
		return -EFAULT;

	driver_data = tty_data->driver_data;

	if (!driver_data)
		return -EFAULT;

	upchan = jtagrtt_up_channel(driver_data->control_block, CONSOLE_UP_CHANNEL_INDEX);

	if (IS_ERR(upchan))
		return PTR_ERR(upchan);

	/*
	 * This is dangerous:
	 *  - The tty layer expects us to keep to the value we return here, but
	 *    concurrent contexts (eg. console driver) might also write to the ring
	 *    buffer, decreasing our write room.
	 *  - We also cannot easily communicate to the rest of the driver that we
	 *    promised the below amount of write room from here
	 *  - There is no a-priori way of locking this buffer in the section
	 *      `tty_write_room()` ... `tty_write()`
	 *    to exclude other writers from this buffer.
	 *  Thus, we are left with nothing but hoping for the best here.
	 */
	chansize = ioread32(&upchan->c.size);

	write_room = (ioread32(&upchan->c.read_pos) - ioread32(&upchan->c.write_pos) - 1 + chansize) % chansize;

	/* The write buffer has been full long enough. Looks like there's no
	 * probe connected. Signal write room to the tty subsystem anyways because
	 * the system would hang otherwise.
	 */
	if (!write_room &&
	    driver_data->up_channel_full_timeout &&
	    time_after(jiffies, driver_data->up_channel_full_timeout)) {
		return 8;
	}

	if (write_room > 0)
		driver_data->up_channel_full_timeout = 0;
	else if (!driver_data->up_channel_full_timeout)
		driver_data->up_channel_full_timeout = jiffies + msecs_to_jiffies(JTAGRTT_UPCHAN_FULL_MSEC);

	return write_room;
}

static int jtagrtt_tty_install(struct tty_driver *driver, struct tty_struct *tty)
{
	int ret, idx = tty->index;
	struct jtagrtt_tty_data *tty_data;

	tty_data = kmalloc(sizeof(*tty_data), GFP_KERNEL);
	if (!tty_data)
		return -ENOMEM;

	tty_data->driver_data = &driver_data;
	tty->driver_data = tty_data;

	/*
	 * this takes a kref on `driver` that we don't free anywhere.
	 * on the other hand, the standard implementations for cleanup, remove etc. in
	 * the linux tty layer also don't seem to free this, so let's hope it's fine.
	 */
	ret = tty_port_install(&driver_data.port[idx], driver, tty);
	if (ret)
		goto err;

	return 0;
err:
	tty->driver_data = NULL;
	kfree(tty_data);
	return ret;
}

static void jtagrtt_tty_cleanup(struct tty_struct *tty)
{
	struct jtagrtt_tty_data *tty_data = tty->driver_data;

	if (!tty_data)
		return;

	kfree(tty_data);
	tty->driver_data = NULL;
}

static const struct tty_operations jtagrtt_tty_driver_ops = {
	.open       = jtagrtt_tty_open,
	.close      = jtagrtt_tty_close,
	.write      = jtagrtt_tty_write,
	.write_room = jtagrtt_tty_write_room,
	.install    = jtagrtt_tty_install,
	.cleanup    = jtagrtt_tty_cleanup,
};

static struct console jtagrtt_console; /* forward decl */
static int jtagrtt_tty_port_activate(struct tty_port *port, struct tty_struct *tty)
{
	if (!port->tty->driver_data)
		return -ENODEV;
	if (port->tty->index == JTAGRTT_TTY_CONSOLE_MINOR)
		console_start(&jtagrtt_console);
	return 0;
}

static void jtagrtt_tty_port_shutdown(struct tty_port *port)
{
	if (port->tty->index == JTAGRTT_TTY_CONSOLE_MINOR)
		console_stop(&jtagrtt_console);
}

static const struct tty_port_operations tty_port_ops = {
	.activate = jtagrtt_tty_port_activate,
	.shutdown = jtagrtt_tty_port_shutdown,
};

/* TODO: make this configurable or a parameter this if we want to poll more ports! */
static const int default_poll_tty_port = CONSOLE_DOWN_CHANNEL_INDEX;
static void jtagrtt_default_up_poll(struct jtagrtt_driver_data *drv)
{
	struct tty_struct *tty;
	int i, n, count;
	char buf[16];
	int read_total = 0;

	/* No tty attached, just skip */
	tty = tty_port_tty_get(&drv->port[default_poll_tty_port]);
	if (tty == NULL)
		goto bail;

	/* Now check if we can get data (are we throttled ?) */
	if (tty_throttled(tty))
		goto out;

	/* Read data if any */
	count = tty_buffer_request_room(&drv->port[default_poll_tty_port], ARRAY_SIZE(buf));

	/* If flip is full, just reschedule a later read */
	if (count == 0) {
		/*
		 * TODO is this okay? we will be polled again in a few msecs.
		 *      will the tty buffer drain in a meaningful way until then?
		 */
		goto out;
	}

	n = jtagrtt_channel_read(drv, jtagrtt_down_channel(drv->control_block, default_poll_tty_port), buf, count);
	if (n == 0)
		goto out;

	for (i = 0; i < n; ++i)
		tty_insert_flip_char(&drv->port[default_poll_tty_port], buf[i], 0);
	tty_flip_buffer_push(&drv->port[default_poll_tty_port]);
	read_total += n;

out:
	/* Wakeup write queue */
	tty_wakeup(tty);

	tty_kref_put(tty);
bail:
	if (read_total)
		tty_flip_buffer_push(&drv->port[default_poll_tty_port]);
}

static void jtagrtt_poll_callback(struct timer_list *timer)
{
	struct jtagrtt_driver_data *drv_data = container_of(timer, struct jtagrtt_driver_data, poll_timer);

	jtagrtt_default_up_poll(drv_data);
	/* this reads human input; delays of up to 20ms probably won't be noticed */
	mod_timer(timer, jiffies + msecs_to_jiffies(20));
}

/*
 * This function will be called from lots of interesting contexts (eg. rte,
 * hardirq, ...) where blocking is a risky endeavor. We thus need to minimize
 * the time we spend not doing useful work here. However, if the other side of
 * the link is not emptying the channel buffer quickly enough, we would like to
 * tolerate that using a small delay. To fit this together, we define a timeout
 * JTAGRTT_UPCHAN_FULL_MSEC after which we consider the link dead.
 * When entering jtagrtt_console_write we try writing to the channel at least once
 * to check room in the buffer became available since the last try.
 * If the write was non successful we either immediately abort when we see that
 * the timeout did already elapse (which indicated no probe being connected)
 * otherwise we retry until the timeout elapses.
 */
static void jtagrtt_console_write(struct console *c, const char *buf, unsigned int len)
{
	struct jtagrtt_driver_data *driver_data = c->data;
	struct rtt_up_channel *upchan;
	unsigned int written = 0;
	int retries = 0;
	bool carriage_return_done = false;

	if (!driver_data)
		return;

	upchan = jtagrtt_up_channel(driver_data->control_block, CONSOLE_UP_CHANNEL_INDEX);
	if (IS_ERR(upchan))
		return;

	do {
		bool ok;

		/*
		 * The check for carriage_return_done is necessary here because we may be in
		 * a retry that occured in the following way: We failed to write a newline,
		 * but managed to write the carriage return that goes in front of it. If we
		 * didn't record that in carriage_return_done, we would try to write another
		 * carriage return here.
		 */
		if (*(buf + written) == '\n' && !carriage_return_done) {
			if (jtagrtt_channel_write(driver_data, upchan, "\r", 1) > 0) {
				carriage_return_done = true;
			} else {
				goto retry;
			}
		}
		ok = jtagrtt_channel_write(driver_data, upchan, buf + written, 1) > 0;

		if (!ok) {
retry:
			retries++;
			if (driver_data->up_channel_full_timeout && time_after(jiffies, driver_data->up_channel_full_timeout))
				return;

			if (!driver_data->up_channel_full_timeout)
				driver_data->up_channel_full_timeout = jiffies + msecs_to_jiffies(JTAGRTT_UPCHAN_FULL_MSEC);
		} else {
			retries = 0;
			driver_data->up_channel_full_timeout = 0;
			carriage_return_done = false;
			written += 1;
		}

		if (written == len)
			return;

		cpu_relax();
		udelay(JTAGRTT_WRITE_RETRY_UDELAY);
	} while (retries < JTAGRTT_UPCHAN_FULL_MSEC * 1000 / JTAGRTT_WRITE_RETRY_UDELAY);
}

static struct tty_driver *jtagrtt_console_device(struct console *c, int *index)
{
	if (!driver_data.control_block)
		return NULL;

	*index = c->index;
	return jtagrtt_tty_driver;
}

static int jtagrtt_console_setup(struct console *c, char *opts)
{
	return 0;
}

static struct console jtagrtt_console = {
	.name       = TTY_NAME,
	.write      = jtagrtt_console_write,
	.device     = jtagrtt_console_device,
	.setup      = jtagrtt_console_setup,
	.flags      = CON_PRINTBUFFER,
	.index      = 0,
	.data       = NULL,
};

static void jtagrtt_up_channel_setup(struct rtt_up_channel __iomem *chan_, phys_addr_t channel_name, phys_addr_t buffer,
				     uint32_t size)
{
	struct rtt_channel __iomem *chan = &chan_->c;

	iowrite32(channel_name, &chan->name_addr);
	iowrite32(buffer, &chan->buffer_addr);
	iowrite32(size, &chan->size);
	iowrite32(0, &chan->write_pos);
	iowrite32(0, &chan->read_pos);
	iowrite32(RTT_MODE_TRIM, &chan->flags);
}

static void jtagrtt_down_channel_setup(struct rtt_down_channel __iomem *chan_, phys_addr_t channel_name,
				       phys_addr_t buffer, uint32_t size)
{
	struct rtt_channel __iomem *chan = &chan_->c;

	iowrite32(channel_name, &chan->name_addr);
	iowrite32(buffer, &chan->buffer_addr);
	iowrite32(size, &chan->size);
	iowrite32(0, &chan->write_pos);
	iowrite32(0, &chan->read_pos);
	iowrite32(RTT_MODE_TRIM, &chan->flags);
}

/*
 * In order to make it possible to keep the console the first-stage bootloader
 * was using online from the kernel without interruptions, it was determined
 * that the control structures and channel 0 will have to fit into 0x1000 byte.
 * We can then place these 0x1000 byte into a SoC-internal page of SRAM.
 * This page will be laid out as follows:
 *
 * +-------+-------------------------+
 * | 0x000 | control block           | 24 byte     (= sizeof (struct rtt_control))
 * +-------+-------------------------+
 * | 0x018 | up   descriptors        | x * 24 byte (= sizeof (struct rtt_channel))
 * +-------+-------------------------+
 * |       | down descriptors        | y * 24 byte (= sizeof (struct rtt_channel))
 * +-------+-------------------------+
 * | 0x3f0 | down channel 0          | 16 byte
 * +-------+-------------------------+
 * | 0x400 | up   channel 0          | 1024 byte
 * +-------+-------------------------+
 * | 0x800 | reserved for future use | 2048 byte
 * +-------+-------------------------+
 *
 * This layout also implicitly limits the combined number of up + down channels
 * to 41 (x + y <= 41).
 */
static void jtagrtt_control_region_setup(void __iomem *virt_mapping, phys_addr_t phys_region, uint32_t phys_region_size)
{
	int i;
	struct rtt_control __iomem *control_block = virt_mapping;
	struct rtt_up_channel __iomem *upchan;
	struct rtt_down_channel __iomem *downchan;
	char prev_id_buf[JTAGRTT_CONTROL_BLOCK_LEN];

	memcpy_fromio(prev_id_buf, virt_mapping, ARRAY_SIZE(prev_id_buf));
	if (!memcmp(prev_id_buf, CONTROL_BLOCK_ID, ARRAY_SIZE(prev_id_buf))) {
		/* control block already present, keep using it. */
		if (ioread32(&control_block->num_up_channels) == 0)
			goto bad;
		if (ioread32(&control_block->num_down_channels) == 0)
			goto bad;
		for (i = 0; i < ioread32(&control_block->num_up_channels); i++) {
			upchan = jtagrtt_up_channel(control_block, i);
			if (!ioread32(&upchan->c.name_addr) || !ioread32(&upchan->c.buffer_addr) ||
			    !ioread32(&upchan->c.size))
				goto bad;
		}
		for (i = 0; i < ioread32(&control_block->num_down_channels); i++) {
			downchan = jtagrtt_down_channel(control_block, i);
			if (!ioread32(&downchan->c.name_addr) || !ioread32(&downchan->c.buffer_addr) ||
			    !ioread32(&downchan->c.size))
				goto bad;
		}
		return;
	}
bad:

	/* build new control block from scratch, according to the layout above. */
	/*
	 * TODO: this is breaks right now when i >= 0xc00, since our OCIMEM page is
	 * is not writable beyond that offset. wait for a fix in arm_trustzone ..
	 * for (i = 0; i < phys_region_size; i++)
	 * 	iowrite8(0, virt_mapping + i);
	 */

	memcpy_toio(&control_block->id, CONTROL_BLOCK_ID, ARRAY_SIZE(CONTROL_BLOCK_ID));
	iowrite32(1, &control_block->num_up_channels);
	iowrite32(1, &control_block->num_down_channels);

	upchan = jtagrtt_up_channel(control_block, CONSOLE_UP_CHANNEL_INDEX);
	jtagrtt_up_channel_setup(upchan, virt_to_phys(CONSOLE_CHANNEL_NAME), phys_region + 0x400, 0x400);

	downchan = jtagrtt_down_channel(control_block, CONSOLE_DOWN_CHANNEL_INDEX);
	jtagrtt_down_channel_setup(downchan, virt_to_phys(CONSOLE_CHANNEL_NAME), phys_region + 0x400 - 16, 16);
}

static const struct of_device_id jtagrtt_of_match[] = {
	{ .compatible = DRIVER_COMPATIBLE, },
	{},
};

static int jtagrtt_platform_probe(struct platform_device *pdev)
{
	unsigned int i;
	int ret;
	struct jtagrtt_driver_data *drv = &driver_data;

	if (!drv->control_block) {
		pr_err("rtt region is not mapped, cannot attach ttys to it\n");
		ret = -ENODEV;
		goto err;
	}

	drv->up_channel_full_timeout = 0;

	platform_set_drvdata(pdev, drv);

	/*
	 * TODO does properly destructing these require unregistering all the
	 *      devices handed out by tty_port_register_device (in reverse order) ???
	 */
	for (i = 0; i < JTAGRTT_TTY_MINOR_NUM; i++) {
		struct tty_port *port = &drv->port[i];
		struct device *tty_dev;

		tty_port_init(port);
		port->ops = &tty_port_ops;

		tty_dev = tty_port_register_device(port, jtagrtt_tty_driver, i, &pdev->dev);
		if (IS_ERR(tty_dev)) {
			ret = PTR_ERR(tty_dev);
			goto err;
		}
	}

	timer_setup(&drv->poll_timer, jtagrtt_poll_callback, /* flags = */ 0);
	mod_timer(&drv->poll_timer, jiffies + msecs_to_jiffies(1));

	dev_info(&pdev->dev, "tty driver attached.\n");
	return 0;
err:
	dev_err(&pdev->dev, "rtt console setup failed with %d\n", ret);
	return ret;
}

static int jtagrtt_platform_remove(struct platform_device *pdev)
{
	struct jtagrtt_driver_data *driver_data = platform_get_drvdata(pdev);
	unsigned int i;

	del_timer_sync(&driver_data->poll_timer);

	for (i = 0; i < JTAGRTT_TTY_MINOR_NUM; i++) {
		tty_unregister_device(jtagrtt_tty_driver, i);
		tty_port_destroy(&driver_data->port[i]);
	}

	dev_info(&pdev->dev, "removed console and unmapped rtt region.\n");

	return 0;
}

static int __init jtagrtt_console_init(void)
{
	int ret;
	void __iomem *virt_mapping;
	struct jtagrtt_driver_data *drv = &driver_data;
	struct device_node *driver_np;
	phys_addr_t control_block_phys;
	uint32_t control_block_size;

	pr_info("initializing jtag-rtt console driver\n");

	jtagrtt_tty_driver = tty_alloc_driver(JTAGRTT_TTY_MINOR_NUM, TTY_DRIVER_REAL_RAW | TTY_DRIVER_DYNAMIC_DEV);
	if (IS_ERR(jtagrtt_tty_driver)) {
		ret = PTR_ERR(jtagrtt_tty_driver);
		pr_err("tty driver allocation failed (%d)\n", ret);
		goto put_tty;
	}

	jtagrtt_tty_driver->driver_name  = DRIVER_NAME;
	jtagrtt_tty_driver->name         = TTY_NAME;
	jtagrtt_tty_driver->major        = 0;
	jtagrtt_tty_driver->minor_start  = JTAGRTT_TTY_MINOR_START;
	jtagrtt_tty_driver->type         = TTY_DRIVER_TYPE_SYSTEM;
	jtagrtt_tty_driver->subtype      = SYSTEM_TYPE_SYSCONS;
	jtagrtt_tty_driver->init_termios = tty_std_termios;

	tty_set_operations(jtagrtt_tty_driver, &jtagrtt_tty_driver_ops);

	ret = tty_register_driver(jtagrtt_tty_driver);
	if (ret) {
		pr_err("tty driver registration failed (%d)\n", ret);
		goto put_tty;
	}

	driver_np = of_find_compatible_node(NULL, NULL, DRIVER_COMPATIBLE);
	if (!driver_np)
		goto put_tty;
	if (!of_device_is_available(driver_np)) {
		of_node_put(driver_np);
		goto put_tty;
	}
	of_property_read_u32_index(driver_np, "reg", 1, &control_block_phys);
	of_property_read_u32_index(driver_np, "reg", 3, &control_block_size);
	of_node_put(driver_np);

	if (control_block_phys == 0 ||
	    control_block_size < sizeof(struct rtt_control) + 2 * sizeof(struct rtt_channel)) {
		pr_err("rtt control block region %#x-%#x is invalid!\n", control_block_phys, control_block_size);
		ret = -EINVAL;
		goto put_tty;
	} else {
		drv->control_block_phys = control_block_phys;
		drv->control_block_size = control_block_size;
	}

	virt_mapping = ioremap_wc(drv->control_block_phys, drv->control_block_size);
	if (!virt_mapping) {
		ret = -ENOMEM;
		pr_err("could not ioremap_wc(%x, %x) rtt region.\n",
					drv->control_block_phys,
					drv->control_block_size);
		goto unreg_tty;
	} else {
		pr_info("mapped physical rtt region %x to %p\n", drv->control_block_phys, virt_mapping);
	}

	jtagrtt_control_region_setup(virt_mapping, drv->control_block_phys, drv->control_block_size);
	drv->control_block = virt_mapping;
	dmb(); /* make our newly set up control structs visible before enabling console */

	pr_info("enabling and registering console ..\n");

	jtagrtt_console.data = drv;
	jtagrtt_console.flags |= CON_ENABLED;
	register_console(&jtagrtt_console);

	pr_info("rtt console set up successfully\n");

	return 0;
unreg_tty:
	tty_unregister_driver(jtagrtt_tty_driver);
put_tty:
	put_tty_driver(jtagrtt_tty_driver);
	jtagrtt_tty_driver = NULL;
	return ret;
}
console_initcall(jtagrtt_console_init);

static struct platform_driver jtagrtt_platform_driver = {
	.probe  = jtagrtt_platform_probe,
	.remove = jtagrtt_platform_remove,
	.driver = {
		.name           = DRIVER_NAME,
		.of_match_table = jtagrtt_of_match,
	},
};

static int __init jtagrtt_module_init(void)
{
	int ret;

	ret = platform_driver_register(&jtagrtt_platform_driver);
	if (ret) {
		pr_err("platform driver registration failed (%d)\n", ret);
		return ret;
	}

	pr_info("platform driver registered successfully\n");

	return 0;
}
module_init(jtagrtt_module_init);

static void __exit jtagrtt_exit(void)
{
	int ret;

	ret = unregister_console(&jtagrtt_console);
	if (ret)
		pr_err("failed to unregister console (%d)!\n", ret);

	iounmap(driver_data.control_block);
	driver_data.control_block = NULL;

	ret = tty_unregister_driver(jtagrtt_tty_driver);
	if (ret) {
		/* this might lead to a bad deref later on since we `put_tty_driver()` below */
		pr_err("failed to unregister tty driver (%d)!\n", ret);
	}

	put_tty_driver(jtagrtt_tty_driver);
	platform_driver_unregister(&jtagrtt_platform_driver);
}
module_exit(jtagrtt_exit);
