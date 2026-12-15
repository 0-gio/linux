#include <linux/kernel.h>
#include <linux/avm_kernel_config.h>
#include <asm/prom.h>

/* TODO: This is a hack to get TFFS panic log compiling.
 *       Still needs to be fully implemented. */
struct _avm_kernel_config **avm_kernel_config = NULL;
struct _avm_kernel_version_info *avm_kernel_version_info = NULL;

/* vim: set noexpandtab sw=8 ts=8 sts=0: */
