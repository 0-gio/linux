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
#include <linux/mtd/mtd.h>
#include <linux/efi.h>
#include <linux/ucs2_string.h>
#include <linux/ctype.h>
#include <linux/zlib.h>
#include <linux/tffs.h>
#include <linux/mtd/mtd.h>
#include <linux/genhd.h>
#include "../char/tffs/tffs_local.h"

#define PLATFORM_MTD        "Platform Data"

#define FDR_MAGIC           0x0FF0A55Au
#define FDR_MAGIC_OFF       0x10u
#define FDR_SECTIONS_OFF    0x40u
#define FDR_SECTIONS_NUM    5u
#define FDR_SECTION_DESC    0u
#define FDR_SECTION_BIOS    1u
#define FDR_SECTION_ME      2u
#define FDR_SECTION_GBE     3u
#define FDR_SECTION_PDR     4u

// PDR Image Directory Entry in the first page of PDR
typedef struct __packed {
    uint32_t id;
    uint32_t offset;
    uint32_t size;
    uint32_t reserved;
} pdr_image_dir;

#define SECTOR_SIZE            0x1000u
#define PDR_IMAGE_DIR_MAX_CNT  (SECTOR_SIZE / sizeof(pdr_image_dir))
#define PDR_IMAGE_ID_IMG_DIR   0x1d000000u
#define PDR_IMAGE_ID_AID0      0x0000A1D0u
#define PDR_IMAGE_ID_AID1      0x0000A1D1u
#define PDR_IMAGE_ID_OEMD0     0x00000ED0u
#define PDR_IMAGE_ID_END       0xFFFFFFFFu

enum env_var_type {
    env_once,
    env_overwrite
};

struct __packed env_var {
    uint32_t type;
    uint32_t data_len;
    unsigned char data[];
};

struct config_data {
    struct wlan_dect_config hdr;
    loff_t offset;
    char *data;
};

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

#define EFI_TFFS_TOKENSPACE \
    EFI_GUID( 0x692cccd4, 0xd3b9, 0x5e94, 0xba, 0x7e, 0x50, 0xaa, 0xac, 0xd8, 0xa3, 0x8d )

#define MAX_NAME_LEN    64U
#define MAX_VAL_LEN     256U
#define MAX_DATA_LEN    0xffffU

#define DUMMY_WLAN_CAL  1

#if defined(DUMMY_WLAN_CAL)
#include "wlan_eeprom1.h"
#include "wlan_eeprom2.h"

void add_dummy_calibration(enum wlan_dect_type type)
{
    unsigned char *data;
    struct wlan_dect_config hdr;

    data = NULL;
    if(cfg_data[type].data == NULL){
        switch(type){
        case WLAN:
            data = wlan_eeprom1;
            break;
        case WLAN2:
            data = wlan_eeprom2;
            break;
        default:
            break;
        }
    }

    if(data == NULL){
        goto err_out;
    }

    pr_info("Adding dummy configuration for %s\n", category_str[type]);
    memcpy(&hdr, data, sizeof(hdr));
    cfg_data[type].hdr.Type = hdr.Type;
    cfg_data[type].hdr.Version = hdr.Version;
    cfg_data[type].hdr.Len = be16_to_cpu(hdr.Len);
    cfg_data[type].data = &(data[sizeof(hdr)]);
    cfg_data[type].offset = -1;

err_out:
    return;
}
#endif

static void ascii2utf(const char *ascii, efi_char16_t *utf, size_t len)
{
    while(*ascii != '\0' && len > 1){
        *utf++ = *ascii++;
        --len;
    }

    *utf = '\0';
}

static struct efivar_entry efi_var; // too big, place in BSS

static void restore_finalization(struct config_data *cfg)
{
    struct env_var entry;
    enum env_var_type type;
    char *name;
    char *value;
    size_t offset;
    int result;

    if(cfg->hdr.Type != FINAL && cfg->hdr.Type != PRODENV){
        pr_emerg("Invalid configuration data type %d\n", cfg->hdr.Type);
        BUG();
    }

    offset = 0;
    while(offset < cfg->hdr.Len){
        memcpy(&entry, &(cfg->data[offset]), sizeof(entry));
        name = &(cfg->data[offset + sizeof(entry)]);
        value = name + strlen(name) + 1;
        if((strlen(name) + strlen(value) + 2) != be32_to_cpu(entry.data_len)){
            pr_err("Environment data corrupt!\n");
            goto err_out;
        }

        memset(&efi_var, 0x0, sizeof(efi_var));
        ascii2utf(name, efi_var.var.VariableName, ARRAY_SIZE(efi_var.var.VariableName));

        efi_var.var.VendorGuid = EFI_TFFS_TOKENSPACE;
        efi_var.var.DataSize = sizeof(efi_var.var.Data);
        result = efivar_entry_get(&efi_var,
                                  &(efi_var.var.Attributes),
                                  &(efi_var.var.DataSize),
                                  &(efi_var.var.Data[0]));

        if(result != 0 && result != -ENOENT){
            pr_err("[%s] Error reading EFI variable %s\n", __func__, name);
            goto err_out;
        }

        /* production/default environment never overrides present variables */
        if(cfg->hdr.Type == PRODENV){
            type = env_once;
        } else {
            type = be32_to_cpu(entry.type);
        }

        if((result == -ENOENT)
           || (type == env_overwrite
               && strncmp(value, &(efi_var.var.Data[0]), strlen(value) + 1)))
        {
            pr_info("[%s] Restoring %s -> %s (%s)\n", __func__, name, value,
                    (be32_to_cpu(entry.type) == env_overwrite) ? "overwrite"
                                                               : "once");

            memset(&efi_var, 0x0, sizeof(efi_var));
            ascii2utf(name, efi_var.var.VariableName,
                      ARRAY_SIZE(efi_var.var.VariableName));

            result = efivar_entry_set_safe(efi_var.var.VariableName,
                                           EFI_TFFS_TOKENSPACE,
                                           (EFI_VARIABLE_NON_VOLATILE
                                            | EFI_VARIABLE_RUNTIME_ACCESS
                                            | EFI_VARIABLE_BOOTSERVICE_ACCESS),
                                           true,
                                           strlen(value) + 1,
                                           value);

            if(result != 0){
                pr_err("Error restoring value for %s\n", name);
            }
        }

        offset += be32_to_cpu(entry.data_len) + sizeof(entry);
    }

err_out:
    return;
}

static void unpack_entry_data(struct config_data cfg[], enum wlan_dect_type src, enum wlan_dect_type dst)
{
    char *buff;
    z_stream stream;
    unsigned short data_len;
    int result;

    result = 0;
    buff = NULL;
    memset(&stream, 0x0, sizeof(stream));

    pr_info("[%s] Unpacking %s to %s\n", __func__, category_str[src], category_str[dst]);

    if(cfg[src].data == NULL){
        pr_err("[%s] No source data available for %s\n", __func__, category_str[dst]);
        goto err_out;
    }

    if(cfg[dst].data != NULL){
        pr_err("[%s] %s already present\n", __func__, category_str[dst]);
        goto err_out;
    }

    buff = vmalloc(MAX_DATA_LEN);
    if(buff == NULL){
        pr_err("[%s] Buffer memory allocation failed for entry %s\n", __func__, category_str[dst]);
        result = -ENOMEM;
        goto err_out;
    }

    stream.workspace = vmalloc(zlib_inflate_workspacesize());
    if(stream.workspace == NULL){
        pr_err("[%s] no space for workspace\n", __func__);
        result = -ENOMEM;
        goto err_out;
    }

    stream.data_type = Z_BINARY;
    stream.next_in  = cfg[src].data;
    stream.avail_in = cfg[src].hdr.Len;
    stream.next_out  = buff;
    stream.avail_out = MAX_DATA_LEN;

    result = zlib_inflateInit(&stream);
    if(result != Z_OK){
        pr_err("[%s] Inflate init failed for entry %s: %s\n", __func__, category_str[src], stream.msg);
        result = -EINVAL;
        goto err_out;
    }

    result = zlib_inflate(&stream, Z_FINISH);
    if(result != Z_STREAM_END){
        pr_err("[%s] Inflate failed for entry %s: %s\n", __func__, category_str[src], stream.msg);
        result = -EINVAL;
        goto err_out;
    }

    data_len = MAX_DATA_LEN - stream.avail_out;
    zlib_inflateEnd(&stream);

    if(data_len == 0){
        pr_err("[%s] Unpacked entry %s is empty.\n", __func__, category_str[src]);
        result = -EINVAL;
        goto err_out;
    }

    cfg[dst].data = vmalloc(data_len);
    if(cfg[dst].data == NULL){
        pr_err("[%s] Memory allocation failed for entry %s\n", __func__, category_str[dst]);
        result = -ENOMEM;
        goto err_out;
    }

    memcpy(cfg[dst].data, buff, data_len);
    cfg[dst].hdr.Version = cfg[src].hdr.Version;
    cfg[dst].hdr.Type = dst;
    cfg[dst].hdr.Len = data_len;
    cfg[dst].offset = -1;

err_out:
    if(buff != NULL){
        vfree(buff);
    }

    if(stream.workspace != NULL){
        vfree(stream.workspace);
    }
}

struct mtd_info *platform_mtd = NULL;
#define AVM_PART_TFFS1_UUID "58f796b7-2cd3-5a0a-ba8c-e009dc6db3a7"

void avm_prom_tffs_sync(void)
{
    char *name, *value, *tffs_val;
    int result;

    const struct _TFFS_Name_Table *nametable;

    if(platform_mtd == NULL){
        /* DEBUG */
        pr_info("[%s] Called, not complete\n", __func__);
        return;
    }

    /* DEBUG */
    pr_info("[%s] called\n", __func__);

    /* Traverse config in evi and compare it to stuff in tffs.
     * Update TFFS if necessary. */
    nametable = avm_urlader_get_nametable();
    name = NULL;
    tffs_val = NULL;
    for(; nametable != NULL && nametable->id != 0; ++nametable){
        if(     nametable->Name[0] == '\0' ||
                nametable->id == FLASH_FS_TABLE_VERSION ||
                nametable->id == FLASH_FS_NAME_TABLE){
            ++nametable;
            continue;
        }

        /* A clean way to deal with avm_urlader_env_set_variable
         * expecting parameters that are not const. */
        kfree(name);
        kfree(tffs_val);
        name = kstrdup(nametable->Name, GFP_KERNEL);
        tffs_val = NULL;
        if(name == NULL){
            pr_err("[%s] oom\n", __func__);
            return;
        }

        memset(&efi_var, 0x0, sizeof(efi_var));
        ascii2utf(nametable->Name, efi_var.var.VariableName,
                ARRAY_SIZE(efi_var.var.VariableName));

        efi_var.var.VendorGuid = EFI_TFFS_TOKENSPACE;
        efi_var.var.DataSize = sizeof(efi_var.var.Data);
        result = efivar_entry_get(&efi_var,
                                  &(efi_var.var.Attributes),
                                  &(efi_var.var.DataSize),
                                  &(efi_var.var.Data[0]));

        if(result != 0 && result != -ENOENT){
            pr_err("[%s] Error reading EFI variable %s\n", __func__,
                    nametable->Name);
            goto out;
        }

        value = efi_var.var.Data;
        if(value != NULL && value[0] == '\0'){
            value = NULL;
        }
        /* First get urlader env and only write if urlader env and EFI differ.
         */
        tffs_val = avm_urlader_env_get_value(name);
        if((value == NULL && tffs_val == NULL) ||
                (value != NULL && tffs_val != NULL &&!strcmp(tffs_val, value)))
        {
            continue;
        }

        /* Found something in EFI that is not yet in tffs. Write it. */
        /* DEBUG */
        pr_info("[%s] Set urlader env '%s' to '%s'\n", __func__, name,
                value);
        result = avm_urlader_env_set_variable(name, value);
        if(result != 0){
            pr_err("[%s] Setting urlader env failed: %d\n", __func__,
                    result);
            /* TODO: Error out here? */
        }
    }

out:
    kfree(name);
    kfree(tffs_val);
    return;
}
EXPORT_SYMBOL(avm_prom_tffs_sync);

static void tffs_cache_panic_vars(void)
{
    /* FIXME: Need to do this to make sure this is in efi entry list if we
     * panic. Otherwise prom_getenv crashes when calling vmalloc.
     */
    prom_getenv("firmware_info");
    prom_getenv("HWRevision");
    prom_getenv("HWSubRevision");
}

static int mtd_add_tffs(struct mtd_info *mtd)
{
    struct hd_struct *part;
    struct gendisk *disk;
    int partno;
    int result = -ENODEV;

    if (!mtd->dev.parent)
        return -ENODEV;

    disk = get_gendisk(mtd->dev.parent->devt, &partno);
    if (!disk)
        return -ENODEV;

    part = disk_get_part(disk, partno);
    if (!strcmp(part->info->uuid, AVM_PART_TFFS1_UUID)) {
        pr_info("%s: tffs partition found\n", __func__);

        TFFS3_Register_NAND(mtd);

        if (mtd->avm_sync_io_init) {
            tffs_cache_panic_vars();
            TFFS3_Register_Panic_CB(mtd, mtd->avm_sync_io_init);
        } else {
            pr_warning("mtd device %s has no panic-mode support\n",
                    mtd->name);
        }

        TFFS3_Backend_Ready();
        result = 0;
    }
    disk_put_part(part);

    return result;
}

static void mtd_add_notifier(struct mtd_info *mtd)
{
    pdr_image_dir *pdr;
    struct wlan_dect_config hdr;
    loff_t cfg_start, offset;
    size_t readlen, pdr_size, cfg_size;
    unsigned int idx;
    int result;

    result = 0;

    if (!mtd_add_tffs(mtd))
        return;

    pdr_size = sizeof(*pdr) * PDR_IMAGE_DIR_MAX_CNT;
    pdr = (pdr_image_dir *) vmalloc(pdr_size);
    if(pdr == NULL){
        result = -ENOMEM;
        goto err_out;
    }

    if(platform_mtd != NULL
       || strncmp(mtd->name, PLATFORM_MTD, strlen(PLATFORM_MTD) + 1))
    {
        goto err_out;
    }

    result = mtd_read(mtd, 0, pdr_size, &readlen, (u_char *) &(pdr[0]));
    if(result != 0
       || readlen != pdr_size
       || le32_to_cpu(pdr[0].id) != PDR_IMAGE_ID_IMG_DIR)
    {
        pr_warn("No valid PDR in mtd %s\n", mtd->name);
        result = result != 0 ? result : -EILSEQ;
        goto err_out;
    }

    pr_info("[%s] Found valid PDR\n", __func__);

    cfg_start = -1;
    cfg_size = 0;
    for(idx = 0;
        idx < PDR_IMAGE_DIR_MAX_CNT && le32_to_cpu(pdr[idx].id) != PDR_IMAGE_ID_END;
        ++idx)
    {
        if(le32_to_cpu(pdr[idx].id) == PDR_IMAGE_ID_OEMD0){
            cfg_start = le32_to_cpu(pdr[idx].offset);
            cfg_size = le32_to_cpu(pdr[idx].size);

            if(cfg_start < sizeof(pdr) || cfg_size >= mtd->size - sizeof(pdr)){
                pr_warn("Bogus PDR in mtd %s\n", mtd->name);
                result = -EILSEQ;
                goto err_out;
            }

            pr_info("[%s] Found valid OEM data\n", __func__);
            break;
        }
    }

    if(cfg_start < 0 || cfg_size == 0){
        pr_err("No OEM data found in mtd %s\n", mtd->name);
        result = -EINVAL;
        goto err_out;
    }

    offset = cfg_start;
    while(offset < (cfg_start + cfg_size)){
        result = mtd_read(mtd, offset, sizeof(hdr), &readlen, (u_char *) &hdr);
        if(result != 0 || readlen != sizeof(hdr)){
            pr_err("Error parsing OEM data in mtd %s\n", mtd->name);
            result = result != 0 ? result : -EILSEQ;
            goto err_out;
        }

        if(hdr.Type != EMPTY){
            if(hdr.Type < MAX_TYPE){
                cfg_data[hdr.Type].hdr.Version = hdr.Version;
                cfg_data[hdr.Type].hdr.Type = hdr.Type;
                cfg_data[hdr.Type].hdr.Len = be16_to_cpu(hdr.Len);
                cfg_data[hdr.Type].offset = offset;
                cfg_data[hdr.Type].data = vmalloc(cfg_data[hdr.Type].hdr.Len);
                if(cfg_data[hdr.Type].data == NULL){
                    pr_err("Out of memory while parsing OEM data\n");
                    result = -ENOMEM;
                    goto err_out;
                }

                result = mtd_read(mtd, offset + sizeof(hdr),
                                   cfg_data[hdr.Type].hdr.Len,
                                   &readlen, cfg_data[hdr.Type].data);

                if(result != 0 || readlen != cfg_data[hdr.Type].hdr.Len){
                    pr_err("Error reading OEM data: %d\n", result);
                    result = result != 0 ? result : -EILSEQ;
                    goto err_out;
                }

                pr_info("[%s] found OEM data %s at offset 0x%llx len 0x%x\n", __func__, category_str[hdr.Type], offset, cfg_data[hdr.Type].hdr.Len);
            }else{
                pr_warn("Ignoring unknown config type %d in OEM data\n", hdr.Type);
            }

            offset += be16_to_cpu(hdr.Len) + sizeof(hdr);
            if(hdr.Type >= PRODCERT1 && hdr.Type <= PRODENV){
                offset = ALIGN(offset, mtd->erasesize);
            }
        }else{
            offset = ALIGN(offset + 1, mtd->erasesize);
        }
    }

    result = 0;
    platform_mtd = mtd;

    if(cfg_data[FINAL].data != NULL){
        restore_finalization(&(cfg_data[FINAL]));
    }

    if(cfg_data[PRODENV].data != NULL){
        restore_finalization(&(cfg_data[PRODENV]));
    }

    if(cfg_data[WLAN].data == NULL && cfg_data[WLAN_ZIP].data != NULL){
        unpack_entry_data(cfg_data, WLAN_ZIP, WLAN);
    }

    if(cfg_data[WLAN2].data == NULL && cfg_data[WLAN2_ZIP].data != NULL){
        unpack_entry_data(cfg_data, WLAN2_ZIP, WLAN2);
    }

#if defined(DUMMY_WLAN_CAL)
    {
        char *val;
        unsigned int subrev;

        /* add dummy calibration for early development cards */
        subrev = 1;
        val = prom_getenv("HWSubRevision");
        if(val != NULL){
            result = kstrtouint(val, 10, &subrev);
            if(result != 0){
                pr_err("[%s] Error parsing HWSubRevision: %s\n", __func__, val);
                subrev = 1;
            }
        }

        if(subrev <= 2){
            /* only set dummy calibration for SubRevs <= 2 */
            if(cfg_data[WLAN].data == NULL){
                add_dummy_calibration(WLAN);
            }
            if(cfg_data[WLAN2].data == NULL){
                add_dummy_calibration(WLAN2);
            }
        }
    }
#endif

err_out:
    if(pdr != NULL){
        vfree(pdr);
    }

    if(result != 0){
        for(idx = 0; idx < MAX_TYPE; ++idx){
            if(cfg_data[idx].data != NULL){
                vfree(cfg_data[idx].data);
            }
        }

        memset(&(cfg_data[0]), 0x0, sizeof(cfg_data));
    }

    return;
}

static void mtd_rm_notifier(struct mtd_info *mtd)
{
    pr_debug("[%s] ignore %s\n", __func__, mtd->name);
}

struct mtd_notifier puma_mtd_notifier = {
    add: mtd_add_notifier,
    remove: mtd_rm_notifier
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int __init puma_mtd_init(void)
{
    pr_debug("Registering Platform Data MTD notifier\n");

    memset(&(cfg_data[0]), 0x0, sizeof(cfg_data));
    register_mtd_user(&puma_mtd_notifier);

    return 0;
}
fs_initcall(puma_mtd_init);

static inline bool prom_category_is_valid(enum wlan_dect_type type)
{
    return ((type >= 0) && (type < MAX_TYPE));
}

static const char *prom_calibration_type_str(enum wlan_dect_type type)
{
    return prom_category_is_valid(type) ? category_str[type] : NULL;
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

ssize_t get_wlan_dect_config_chunk(enum wlan_dect_type type,
                                   char *buff,
                                   size_t len,
                                   loff_t offset,
                                   size_t *remain)
{
    struct wlan_dect_config hdr;
    size_t chunk, copied, total;
    ssize_t result;

    if(platform_mtd == NULL){
        result = -ENODEV;
        goto err_out;
    }

    if(buff == NULL || !prom_category_is_valid(type)){
        result = -EINVAL;
        goto err_out;
    }

    if(cfg_data[type].data == NULL){
        result = -ENOENT;
        goto err_out;
    }

    memset(buff, 0x0, len);

    *remain = 0;
    total = cfg_data[type].hdr.Len + sizeof(hdr);
    if(offset >= total){
        result = 0;
        goto err_out;
    }

    copied = 0;
    /* special treatment if read starts inside the header */
    if(offset < sizeof(hdr)){
        /* create big-endian copy of cached header */
        chunk = min_t(ssize_t, sizeof(hdr) - offset, len);
        hdr.Type = cfg_data[type].hdr.Type;
        hdr.Version = cfg_data[type].hdr.Version;
        hdr.Len = cpu_to_be16(cfg_data[type].hdr.Len);

        memcpy(buff, ((char *) &hdr) + offset, chunk);
        copied = chunk;
        len -= chunk;
    }

    if(len > 0){
        chunk = min_t(ssize_t, total - offset, len);
        memcpy(buff + copied, &(cfg_data[type].data[offset + copied - sizeof(hdr)]), chunk);
        copied += chunk;
    }

    *remain = total - offset - copied;
    result = copied;

err_out:
    return result;
}
EXPORT_SYMBOL(get_wlan_dect_config_chunk);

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
        if(!strnicmp(category_str[type], cat, strlen(category_str[type]) + 1)){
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

/* vim: set sw=4 ts=4 et ai cc=80 : */
