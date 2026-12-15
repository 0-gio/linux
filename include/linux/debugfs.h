/*
 *  debugfs.h - a tiny little debug file system
 *
 *  Copyright (C) 2004 Greg Kroah-Hartman <greg@kroah.com>
 *  Copyright (C) 2004 IBM Inc.
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU General Public License version
 *	2 as published by the Free Software Foundation.
 *
 *  debugfs is for people to use instead of /proc or /sys.
 *  See Documentation/DocBook/filesystems for more details.
 */

#ifndef _DEBUGFS_H_
#define _DEBUGFS_H_

#include <linux/fs.h>
#include <linux/seq_file.h>

#include <linux/types.h>

struct device;
struct file_operations;

struct debugfs_blob_wrapper {
	void *data;
	unsigned long size;
};

struct debugfs_reg32 {
	char *name;
	unsigned long offset;
};

struct debugfs_regset32 {
	const struct debugfs_reg32 *regs;
	int nregs;
	void __iomem *base;
#if defined(CONFIG_AVM_ENHANCED)
	uint32_t (*reg_read_fn)(void *, uint32_t);
	uint32_t (*reg_write_fn)(void *, uint32_t, uint32_t);
	void *rw_context;
#endif
};

extern struct dentry *arch_debugfs_dir;

#if defined(CONFIG_DEBUG_FS)

/* declared over in file.c */
extern const struct file_operations debugfs_file_operations;
extern const struct inode_operations debugfs_link_operations;

struct dentry *debugfs_create_file(const char *name, umode_t mode,
				   struct dentry *parent, void *data,
				   const struct file_operations *fops);

struct dentry *debugfs_create_file_size(const char *name, umode_t mode,
					struct dentry *parent, void *data,
					const struct file_operations *fops,
					loff_t file_size);

struct dentry *debugfs_create_dir(const char *name, struct dentry *parent);

struct dentry *debugfs_create_symlink(const char *name, struct dentry *parent,
				      const char *dest);

struct dentry *debugfs_create_automount(const char *name,
					struct dentry *parent,
					struct vfsmount *(*f)(void *),
					void *data);

void debugfs_remove(struct dentry *dentry);
void debugfs_remove_recursive(struct dentry *dentry);

struct dentry *debugfs_rename(struct dentry *old_dir, struct dentry *old_dentry,
                struct dentry *new_dir, const char *new_name);

struct dentry *debugfs_create_u8(const char *name, umode_t mode,
				 struct dentry *parent, u8 *value);
struct dentry *debugfs_create_u16(const char *name, umode_t mode,
				  struct dentry *parent, u16 *value);
struct dentry *debugfs_create_u32(const char *name, umode_t mode,
				  struct dentry *parent, u32 *value);
struct dentry *debugfs_create_u64(const char *name, umode_t mode,
				  struct dentry *parent, u64 *value);
struct dentry *debugfs_create_x8(const char *name, umode_t mode,
				 struct dentry *parent, u8 *value);
struct dentry *debugfs_create_x16(const char *name, umode_t mode,
				  struct dentry *parent, u16 *value);
struct dentry *debugfs_create_x32(const char *name, umode_t mode,
				  struct dentry *parent, u32 *value);
struct dentry *debugfs_create_x64(const char *name, umode_t mode,
				  struct dentry *parent, u64 *value);
struct dentry *debugfs_create_size_t(const char *name, umode_t mode,
				     struct dentry *parent, size_t *value);
struct dentry *debugfs_create_atomic_t(const char *name, umode_t mode,
				     struct dentry *parent, atomic_t *value);
struct dentry *debugfs_create_bool(const char *name, umode_t mode,
				  struct dentry *parent, u32 *value);

struct dentry *debugfs_create_blob(const char *name, umode_t mode,
				  struct dentry *parent,
				  struct debugfs_blob_wrapper *blob);

struct dentry *debugfs_create_regset32(const char *name, umode_t mode,
				     struct dentry *parent,
				     struct debugfs_regset32 *regset);

void debugfs_print_regs32(struct seq_file *s, const struct debugfs_reg32 *regs,
			  int nregs, void __iomem *base, char *prefix);

struct dentry *debugfs_create_u32_array(const char *name, umode_t mode,
					struct dentry *parent,
					u32 *array, u32 elements);

struct dentry *debugfs_create_devm_seqfile(struct device *dev, const char *name,
					   struct dentry *parent,
					   int (*read_fn)(struct seq_file *s,
							  void *data));

bool debugfs_initialized(void);

#if defined(CONFIG_AVM_ENHANCED)

#define SD_MAX_INPUT_BUF 8192

int add_simple_debugfs_file( const char* fname, struct dentry *parent,
			     int (*kernel_input)(char *, void *),
			     void (*kernel_output)(struct seq_file *, void *),
			     void *priv_data);

void remove_simple_debugfs_file( struct dentry *this );

struct dentry *debugfs_create_atomic_t(const char *name, umode_t mode,
				struct dentry *parent, atomic_t *value);

#endif /* CONFIG_AVM_ENHANCED */
#else

#include <linux/err.h>

/*
 * We do not return NULL from these functions if CONFIG_DEBUG_FS is not enabled
 * so users have a chance to detect if there was a real error or not.  We don't
 * want to duplicate the design decision mistakes of procfs and devfs again.
 */

static inline struct dentry *debugfs_create_file(
			const char *name __maybe_unused,
			umode_t mode __maybe_unused,
			struct dentry *parent __maybe_unused,
			void *data __maybe_unused,
			const struct file_operations *fops __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_file_size(const char *name __maybe_unused, umode_t mode __maybe_unused,
					struct dentry *parent __maybe_unused, void *data __maybe_unused,
					const struct file_operations *fops __maybe_unused,
					loff_t file_size __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_dir(const char *name __maybe_unused,
						struct dentry *parent __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_symlink(
				const char *name __maybe_unused,
				struct dentry *parent __maybe_unused,
				const char *dest __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline void debugfs_remove(struct dentry *dentry __maybe_unused)
{ }

static inline void debugfs_remove_recursive(struct dentry *dentry __maybe_unused)
{ }

static inline struct dentry *debugfs_rename(
				struct dentry *old_dir __maybe_unused,
				struct dentry *old_dentry __maybe_unused,
				struct dentry *new_dir __maybe_unused,
				char *new_name __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_u8(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u8 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_u16(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u16 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_u32(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u32 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_u64(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u64 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_x8(
			       const char *name __maybe_unused,
			       umode_t mode __maybe_unused,
			       struct dentry *parent __maybe_unused,
			       u8 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_x16(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u16 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_x32(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				u32 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_x64(const char *name __maybe_unused, umode_t mode __maybe_unused,
						struct dentry *parent __maybe_unused,
						u64 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_size_t(const char *name __maybe_unused, umode_t mode __maybe_unused,
				     struct dentry *parent __maybe_unused,
				     size_t *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_atomic_t(const char *name __maybe_unused, umode_t mode __maybe_unused,
				     struct dentry *parent __maybe_unused, atomic_t *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_bool(const char *name __maybe_unused, umode_t mode,
						 struct dentry *parent __maybe_unused,
						 u32 *value __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_blob(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				struct debugfs_blob_wrapper *blob __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_regset32(
				const char *name __maybe_unused,
				umode_t mode __maybe_unused,
				struct dentry *parent __maybe_unused,
				struct debugfs_regset32 *regset __maybe_unused)
{
	return ERR_PTR(-ENODEV);
}

static inline void debugfs_print_regs32(struct seq_file *s, const struct debugfs_reg32 *regs,
			 int nregs, void __iomem *base, char *prefix)
{
}

static inline bool debugfs_initialized(void)
{
	return false;
}

static inline struct dentry *debugfs_create_u32_array(const char *name, umode_t mode,
					struct dentry *parent,
					u32 *array, u32 elements)
{
	return ERR_PTR(-ENODEV);
}

static inline struct dentry *debugfs_create_devm_seqfile(struct device *dev,
							 const char *name,
							 struct dentry *parent,
					   int (*read_fn)(struct seq_file *s,
							  void *data))
{
	return ERR_PTR(-ENODEV);
}

#if defined(CONFIG_AVM_ENHANCED)

static inline int add_simple_debugfs_file(
		const char *fname __maybe_unused,
		struct dentry *parent __maybe_unused,
		int (*kernel_input) (char *, void *) __maybe_unused,
		void (*kernel_output) (struct seq_file *, void *) __maybe_unused,
		void *priv_data __maybe_unused)
{
	return 0;
}

static inline void remove_simple_debugfs_file(
					struct dentry *this __maybe_unused)
{
	return;
}

#endif /* CONFIG_AVM_ENHANCED */

#endif /* CONFIG_DEBUG_FS */

#endif /* _DEBUGFS_H_ */
