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
#include <linux/ctype.h>
#include <linux/uaccess.h>


struct config_data {
    struct wlan_dect_config hdr;
    char *data;
};

static bool initialised = false;
struct config_data cfg_data[MAX_TYPE];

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

static inline bool prom_category_is_valid(enum wlan_dect_type type)
{
    return ((type >= 0) && (type < MAX_TYPE));
}

static const char *prom_calibration_type_str(enum wlan_dect_type type)
{
    return prom_category_is_valid(type) ? category_str[type] : NULL;
}
extern ssize_t mrpc_avmcfg_get_chunk(enum wlan_dect_type type,
                              char *buff,
                              size_t len,
                              loff_t offset,
                              size_t *remain);

static int fetch_data(enum wlan_dect_type type)
{
    int result;
    struct wlan_dect_config hdr;
    struct config_data *cfg;
    ssize_t read;
    size_t remain, len;
    loff_t offset;

    cfg = &(cfg_data[type]);
    result = 0;
    read = mrpc_avmcfg_get_chunk(type, (char *)&hdr, sizeof(hdr), 0, &remain);
    if(read < 0){
        if(read != -ENOENT){
            pr_err("[%s] Header read failed for type %s: %d\n", __func__, category_str[type], read);
        }
        result = read;
        goto err_out;
    }

    if(read < sizeof(hdr)){
        pr_err("[%s] Short header read for type %s\n", __func__, category_str[type]);
        result = -ENOENT;
        goto err_out;
    }

    len = be32_to_cpu(hdr.Len);
    if(len > 0){
        cfg->data = vmalloc(len);
        if(cfg->data == NULL){
            result = -ENOMEM;
            goto err_out;
        }

        cfg->hdr.Type = type;
        cfg->hdr.Len = len;
        cfg->hdr.Version = hdr.Version;
    }

    remain = len;
    offset = 0;
    while(offset < len && remain > 0){
        read = mrpc_avmcfg_get_chunk(type, &(cfg->data[offset]), remain, offset + sizeof(cfg->hdr), &remain);
        if(read < 0){
            pr_err("[%s] Data read failed for type %s at offset 0x%llx\n", __func__, category_str[type], offset);
            result = -EIO;
            goto err_out;
        }

        offset += read;
    }

    if(offset != len){
        pr_err("[%s] length mismatch for type %s: expected 0x%x, received 0x%llx\n", __func__, category_str[type], len, offset);
        result = -EIO;
    }

err_out:
    return result;
}

static int check_initialised(void)
{
    int result;
    unsigned int type;

    result = 0;
    if(initialised == true){
        goto err_out;
    }

    for(type = WLAN; type < MAX_TYPE; ++type){
        result = fetch_data(type);
        if(result != 0 && result != -ENOENT){
            break;
        }
    }

    initialised = true;

err_out:
    return result;
}

int test_wlan_dect_config(char *buffer, size_t *bufferlen)
{
    enum wlan_dect_type type;
    char *p;
    size_t len, newlen;
    int result;

    len = *bufferlen;
    newlen = 0;
    result = 0;

    result = check_initialised();
    if(result != 0){
        goto err_out;
    }

    memset(buffer, 0x0, len);
    *bufferlen = 0;

    /* copy names of all available data types to buffer */
    for(type = WLAN; type < MAX_TYPE; ++type){
        if(cfg_data[type].data != NULL){
           newlen = strlcat(buffer, category_str[type], len);

           /* check if string would have been too long. Remember that we
            * will add a newline at the end  */
           if(newlen >= len - 1){
               result = -EOVERFLOW;
               goto err_out;
           }

           /* add newline */
           buffer[newlen] = '\n';
           ++newlen;
        }
    }

    /* turn category names into upper case */
    p = buffer;
    while(*p != '\0'){
        if(isalpha(*p)){
            *p = toupper(*p);
        }
        ++p;
    }

    *bufferlen = newlen;

err_out:
    return result;
}
EXPORT_SYMBOL(test_wlan_dect_config);

int get_wlan_dect_config(enum wlan_dect_type type,
                         unsigned char *p,
                         unsigned int len)
{
    int result = 0;

    result = check_initialised();
    if(result != 0){
        goto err_out;
    }

    if(!p
       || !prom_category_is_valid(type)
       || len < sizeof(struct wlan_dect_config))
    {
        result = -EINVAL;
        goto err_out;
    }

    if(cfg_data[type].data == NULL){
        result = -ENOENT;
        goto err_out;
    }

    if(len < cfg_data[type].hdr.Len + sizeof(struct wlan_dect_config)){
        result = -EOVERFLOW;
        goto err_out;
    }

    memset(p, 0x0, len);
    memcpy(p, &(cfg_data[type].hdr), sizeof(cfg_data[type].hdr));
    memcpy(p + sizeof(cfg_data[type].hdr), cfg_data[type].data, cfg_data[type].hdr.Len);

err_out:
    return result;
}
EXPORT_SYMBOL(get_wlan_dect_config);

int copy_wlan_dect_config2user(char *buffer, size_t bufferlen)
{
    enum wlan_dect_type type;
    mm_segment_t fs;
    char *cat, *path, *line, *data;
    struct file *fp;
    loff_t pos;
    size_t total;
    ssize_t written, len;
    int result;

    result = 0;
    fp = NULL;

    result = check_initialised();
    if(result != 0){
        goto err_out;
    }

    /* make sure input is terminated */
    buffer[bufferlen - 1] = '\0';

    /* strip leading and trailing whitespace */
    line = strim(buffer);
    if(line == NULL){
        result = -EINVAL;
        goto err_out;
    }

    /* first token is category */
    cat = strsep(&line, " \t");
    if(cat == NULL){
        result = -EINVAL;
        goto err_out;
    }

    /* second token is the path to write to */
    path = strim(line);
    if(path == NULL){
        result = -EINVAL;
        goto err_out;
    }

    /* remove control characters at end of  */
    len = strlen(path);
    while(len >= 0 && iscntrl(path[len])){
        path[len] = '\0';
        --len;
    }

    if(strlen(path) == 0){
        result = -EINVAL;
        goto err_out;
    }

    for (type = WLAN; type < MAX_TYPE; ++type) {
        if(!strncasecmp(category_str[type], cat, strlen(category_str[type]) + 1)){
            break;
        }
    }

    if(type >= MAX_TYPE){
        pr_err("ERROR: Type %s unknown\n", cat);
        result = -ENOENT;
        goto err_out;
    }

    if(cfg_data[type].data == NULL){
        pr_err("ERROR: no config for %s found\n", cat);
        result = -ENOENT;
        goto err_out;
    }

    /* switch FS segment */
    fs = get_fs();
    set_fs(get_ds());

    fp = filp_open(path, O_CREAT|O_RDWR|O_TRUNC, S_IRUSR|S_IWUSR);  /*--- open read/write ---*/
    if(IS_ERR(fp)) {
        pr_err("ERROR: Could not open file %s\n", path);
        result = PTR_ERR(fp);
        goto err_out_fs;
    }

    pos = 0;
    total = 0;
    data = cfg_data[type].data;
    while(total < cfg_data[type].hdr.Len){
        written = vfs_write(fp, &(data[total]), cfg_data[type].hdr.Len - total, &pos);
        if(written < 0){
            pr_err("Error writing config %s to file %s\n", cat, path);
            result = (int) written;
            goto err_out_fs;
        }

        total += written;
    }

err_out_fs:
    if(!IS_ERR_OR_NULL(fp)){
        filp_close(fp, NULL);
    }
    set_fs(fs);

err_out:
    return result;
}
EXPORT_SYMBOL(copy_wlan_dect_config2user);

static int
prom_debugfs_calibration_data_open(struct inode *inode, struct file *file)
{
    int result;

    result = 0;
    result = check_initialised();
    if(result != 0){
        goto err_out;
    }

    if(cfg_data[(enum wlan_dect_type) inode->i_private]. data == NULL){
        result = -ENOENT;
        goto err_out;
    }

    file->private_data = &(cfg_data[(enum wlan_dect_type) inode->i_private]);

err_out:
    return result;
}

static ssize_t
prom_debugfs_calibration_data_output(struct file *file,
                                     char __user *user_buf,
                                     size_t len,
                                     loff_t *offset)
{
    struct config_data *cfg = file->private_data;

    return simple_read_from_buffer(user_buf, len, offset,
                                   cfg->data, cfg->hdr.Len);
}

static int
prom_debugfs_calibration_data_close(struct inode *inode, struct file *file)
{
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

    for(type = 0; type < MAX_TYPE; type++){
        char *name;

        name = __getname();
        snprintf(name, PATH_MAX, "%s",
                 prom_calibration_type_str(type));

        debugfs_create_file(name, 0444, debugfs_dir, (void *) type,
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
