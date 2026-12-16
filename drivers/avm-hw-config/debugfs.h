/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __AVM_HW_CONFIG_DEBUGFS_H__
#define __AVM_HW_CONFIG_DEBUGFS_H__

#if IS_ENABLED(CONFIG_DEBUG_FS)
extern int init_debugfs(void);
#else
static int init_debugfs(void) { return 0; }
#endif /* CONFIG_DEBUG_FS */

#endif /* __AVM_HW_CONFIG_DEBUGFS_H__ */

