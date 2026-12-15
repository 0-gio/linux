#include <linux/stddef.h>
#include <linux/avm_kernel_config.h>

/* TODO: This is a hack to get TFFS panic log compiling.
 *       Still needs to be fully implemented. */
struct _avm_kernel_version_info *avm_kernel_version_info = NULL;
