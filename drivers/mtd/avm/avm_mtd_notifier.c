#include <linux/module.h>
#include "avm_mtd_helper.h"

static __init int avm_mtd_notifier_init(void)
{
	register_mtd_user(&avm_mtd_rootfs_notifier);
	register_mtd_user(&avm_mtd_rename_fw_notifier);

#if IS_ENABLED(CONFIG_MTD_UBI_GLUEBI)
	register_mtd_user(&avm_mtd_rename_ubi_notifier);
#endif


	return 0;
}
subsys_initcall(avm_mtd_notifier_init);
