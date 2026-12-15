#include <linux/compiler.h>
#include <linux/debugfs.h>
#include <linux/env.h>
#include <linux/errno.h>
#include <linux/file.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>

static const char * const category_str[] = {
    [WLAN]          = "wlan",
    [DECT]          = "dect",
    [WLAN2]         = "wlan2",
    [ZERTIFIKATE]   = "zertifikate",
    [DOCSIS]        = "docsis",
    [DSL]           = "dsl",
    [PROLIFIC]      = "prolific",
    [WLAN_ZIP]      = "wlan_zip",
    [WLAN2_ZIP]     = "wlan2_zip",
    [ZERTIFIKATE2]  = "zertifikate2",
    [ZERTIFIKATE3]  = "zertifikate3",
    [ZERTIFIKATE4]  = "zertifikate4",
    [FINAL]         = "final",
    [PRODCERT1]     = "prodcert1",
    [PRODCERT2]     = "prodcert2",
    [PRODCERT3]     = "prodcert3",
    [PRODCERT4]     = "prodcert4",
    [PRODENV]       = "prodenv",
};

static void compiletime_checks(void) __attribute__((used));
static void compiletime_checks(void)
{
	compiletime_assert(sizeof(category_str) == (sizeof(*category_str) *
						    MAX_TYPE),
			   "category_str[] is out-of-sync with (enum wlan_dect_type)");
}


struct calib_data_buf {
	void *data;
	size_t size;
	enum wlan_dect_type type;
};

static char calib_data_path[256] = "/nvram/calibration";


static inline bool prom_category_is_valid(enum wlan_dect_type type)
{
	return ((type >= 0) && (type < MAX_TYPE));
}

static const char *prom_calibration_type_str(enum wlan_dect_type type)
{
	return prom_category_is_valid(type) ? category_str[type] : NULL;
}

static inline struct wlan_dect_config *prom_calib_header(struct calib_data_buf
							 *const info)
{
	return !info ? NULL : info->data;
}

static inline void *prom_calib_effective_data(struct calib_data_buf *const b)
{
	struct wlan_dect_config *header = prom_calib_header(b);

	return !b ? NULL : &header[1];
}

static inline ssize_t prom_calib_effective_size(struct calib_data_buf *const b)
{
	struct wlan_dect_config *header = prom_calib_header(b);
	size_t size = b ? wlan_dect_config_get_len(header) : 0;

	return !b ? -EINVAL : size - sizeof(*header);
}

/*
 * Typical usage is that passing 'avm-prom.path=$CUSTOMIZED_PATH' from kernel
 * command line because avm-prom is generally built in kernel instead of module.
 */
/*
module_param_string(path, calib_data_path, sizeof(calib_data_path), 0644);
MODULE_PARM_DESC(path, "AVM calibration data file path");
*/

/* Initially cloned from drivers/base/firmware_class.c */
/* Don't inline this: 'struct kstat' is biggish */
static noinline_for_stack long fw_file_size(struct file *file)
{
	struct kstat st;
	if (vfs_getattr(&file->f_path, &st))
		return -1;
	if (!S_ISREG(st.mode))
		return -1;
	if (st.size != (long)st.size)
		return -1;
	return st.size;
}

/* Initially cloned from drivers/base/firmware_class.c */
static int prom_read_file_contents(struct file *file,
				   struct calib_data_buf *calib_data_buf)
{
	long size;
	char *buf;
	int ret;

	size = fw_file_size(file);
	if (size <= 0) {
		pr_debug("%s: unable to determine file size, guessing 8196\n",
			 __func__);
		return -ERANGE;
	}
	buf = vmalloc(size);
	if (!buf)
		return -ENOMEM;

	ret = kernel_read(file, 0, buf, size);
	if (ret < 0) {
		vfree(buf);
		pr_debug("%s: kernel_read: %d\n", __func__, ret);
		return ret;
	}

	pr_debug("%s: read %d bytes\n", __func__, ret);
	calib_data_buf->data = buf;
	calib_data_buf->size = ret;

	return 0;
}

static struct file *prom_file_open(enum wlan_dect_type category, int write)
{
	struct file *file;
	char *path = __getname();

	snprintf(path, PATH_MAX, "%s/%s", calib_data_path,
		 prom_calibration_type_str(category));

	file = filp_open(path, O_RDONLY, 0);
	if (IS_ERR(file))
		pr_debug("%s: %s: Unable to open (%ld)\n",
			 __func__, path, PTR_ERR(file));

	__putname(path);

	return file;
}

static void prom_file_close(struct file *file)
{
	fput(file);
}

/* Initially cloned from drivers/base/firmware_class.c */
static int prom_get_calibration_data(struct calib_data_buf *calib_data_buf)
{
	struct file *file;
	char *path = __getname();
	int res = 0;

	file = prom_file_open(calib_data_buf->type, 0);
	if (IS_ERR(file))
		return PTR_ERR(file);

	res = prom_read_file_contents(file, calib_data_buf);
	if (res) {
		pr_debug("%s: %s: Unable to read calibration data (error: %d)\n",
			 __func__, path, res);
		res = (res > 0) ? -ENODATA : res;
	}

	prom_file_close(file);

	if (!res)
		pr_info("avm-prom: loaded calibration data %s\n",
			prom_calibration_type_str(calib_data_buf->type));

	return res;
}

static int check_calibration_data_constraints(struct calib_data_buf *buf,
					      enum wlan_dect_type category)
{
	struct wlan_dect_config *calib_header = buf->data;
	const size_t calib_header_size = sizeof(struct wlan_dect_config);
	const size_t calib_len = wlan_dect_config_get_len(calib_header);

	if (buf->size < calib_header_size) {
		pr_info("%s: calibration data %s does not contain a valid header\n",
			 __func__, prom_calibration_type_str(buf->type));
		return -EBADFD;
	}

	if (calib_header->Type != category) {
		pr_info("%s: calibration data type mismatch: %s vs. %s\n",
			 __func__,
			 prom_calibration_type_str(calib_header->Type),
			 prom_calibration_type_str(category));
		return -EBADFD;
	}

	if (calib_len != (buf->size - calib_header_size)) {
		pr_info("%s: calibration data %s header: 'Len' (%zu) mismatches actual length (%zu)\n",
			 __func__, prom_calibration_type_str(buf->type),
			 calib_len, buf->size - calib_header_size);
		return -EBADFD;
	}

	return 0;
}

int get_wlan_dect_config(enum wlan_dect_type category, unsigned char *p,
			 unsigned int len)
{
	const size_t calib_header_size = sizeof(struct wlan_dect_config);
	struct calib_data_buf buf = {
		.type = category,
	};
	int result = 0;

	if (!p || !prom_category_is_valid(category) ||
	    (len < calib_header_size))
		return -EINVAL;

	result = prom_get_calibration_data(&buf);
	if (result) {
		pr_err("avm-prom: unable to load calibration data %s (error %d)\n",
			prom_calibration_type_str(buf.type), result);
		return result;
	}

	result = check_calibration_data_constraints(&buf, category);
	if (result) {
		pr_err("avm-prom: calibration data constraints mismatch\n");
		goto out;
	}

	memset(p, 0, len);
	memcpy(p, buf.data, len < buf.size ? len : buf.size);

	if (len < buf.size) {
		pr_debug("%s: requested %zu bytes, but calibration data has %zu bytes (EOVERFLOW)\n",
			 __func__, len, buf.size);
		result = -EOVERFLOW;
	}

out:
	if (buf.data)
		vfree(buf.data);

	return result;
}
EXPORT_SYMBOL(get_wlan_dect_config);


static int prom_debugfs_calibration_data_open(struct inode *inode,
					      struct file *file)
{
	struct calib_data_buf *info;
	void *data;
	const size_t data_len = 8 * PAGE_SIZE;

	info = vmalloc(sizeof(*info));
	data = vmalloc(data_len);

	if (!info || !data) {
		if (info)
			vfree(info);
		if (data)
			vfree(file->private_data);
		return -ENOMEM;
	}

	*info = (struct calib_data_buf) {
		.type = (enum wlan_dect_type)inode->i_private,
		.size = data_len,
		.data = data,
	};
	file->private_data = info;

	return get_wlan_dect_config(info->type, info->data, info->size);
}

static ssize_t prom_debugfs_calibration_data_output(struct file *file,
						    char __user *user_buf,
						    size_t len,
						    loff_t *offset)
{
	struct calib_data_buf *info = file->private_data;
	const size_t data_len =
		wlan_dect_config_get_len(prom_calib_header(info));

	return simple_read_from_buffer(user_buf, data_len,
				       offset, info->data, len);
}

static int prom_debugfs_calibration_data_close(struct inode *inode,
					       struct file *file)
{
	struct calib_data_buf *info = file->private_data;

	vfree(info->data);
	vfree(info);
	return 0;
}

static const struct file_operations prom_debugfs_fops = {
	.read = prom_debugfs_calibration_data_output,
	.open = prom_debugfs_calibration_data_open,
	.release = prom_debugfs_calibration_data_close,
};

static struct dentry *debugfs_dir;

static int __init prom_debugfs_init(void)
{
	enum wlan_dect_type type;

	debugfs_dir = debugfs_create_dir("avm-prom", NULL);

	for (type = 0; type < MAX_TYPE; type++) {
		char *name;

		name = __getname();
		snprintf(name, PATH_MAX, "%s",
			 prom_calibration_type_str(type));

		debugfs_create_file(name, 0444, debugfs_dir, (void *)type,
				    &prom_debugfs_fops);
		__putname(name);
	}

	return 0;
}
module_init(prom_debugfs_init);

static void __exit prom_debugfs_exit(void)
{
	debugfs_remove_recursive(debugfs_dir);
}

module_exit(prom_debugfs_exit);
