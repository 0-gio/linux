#include <linux/module.h>
#include <linux/slab.h>
#include <linux/efi.h>
#include <linux/ucs2_string.h>
#include <linux/list.h>

#define EFI_TFFS_TOKENSPACE \
    EFI_GUID( 0x692cccd4, 0xd3b9, 0x5e94, 0xba, 0x7e, 0x50, 0xaa, 0xac, 0xd8, 0xa3, 0x8d )

LIST_HEAD(efi_vars);
DEFINE_SPINLOCK(efi_vars_lock);

static void ascii2utf(char *ascii, efi_char16_t *utf, size_t len)
{
    while(*ascii != '\0' && len > 1){
        *utf++ = *ascii++;
        --len;
    }

    *utf = '\0';
}

char *prom_getenv(char *var)
{
    struct efivar_entry *entry;
    efi_char16_t var_name[ARRAY_SIZE(entry->var.VariableName)];
    char *value;
    int result;
    unsigned long flags;

    result = 0;
    value = NULL;

    pr_err("[%s] request: %s\n", __func__, var);

    if(strnlen(var, ARRAY_SIZE(var_name)) >= ARRAY_SIZE(var_name)){
        result = -EINVAL;
        goto err_out;
    }

    memset(&(var_name[0]), 0x0, sizeof(var_name));
    ascii2utf(var, &(var_name[0]), ARRAY_SIZE(var_name));

    spin_lock_irqsave(&efi_vars_lock, flags);
    list_for_each_entry(entry, &efi_vars, list){
        if(!ucs2_strncmp(var_name, entry->var.VariableName, ucs2_strlen(var_name) + 1)){
            break;
        }
    }
    spin_unlock_irqrestore(&efi_vars_lock, flags);

    if(&(entry->list) == &efi_vars){
        entry = vmalloc(sizeof(*entry));
        if(entry == NULL){
            result = -ENOMEM;
            goto err_out;
        }

        memset(entry, 0x0, sizeof(*entry));
        INIT_LIST_HEAD(&(entry->list));
        memcpy(entry->var.VariableName, var_name, sizeof(var_name));

        entry->var.VendorGuid = EFI_TFFS_TOKENSPACE;
        entry->var.DataSize = sizeof(entry->var.Data);
        result = efivar_entry_get(entry,
                                  &(entry->var.Attributes),
                                  &(entry->var.DataSize),
                                  &(entry->var.Data[0]));
        if(result != 0){
            vfree(entry);
            goto err_out;
        }

        spin_lock_irqsave(&efi_vars_lock, flags);
        list_add(&(entry->list), &efi_vars);
        spin_unlock_irqrestore(&efi_vars_lock, flags);
    }

    value = entry->var.Data;
    pr_err("[%s] value: %s\n", __func__, value);
err_out:
    return value;
}
EXPORT_SYMBOL(prom_getenv);

MODULE_AUTHOR("AVM GmbH");
MODULE_DESCRIPTION("AVM prom_getenv() using EFI variables");
MODULE_LICENSE("GPL");
