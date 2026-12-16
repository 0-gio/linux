#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/version.h>

/* do NOT include kmemory.h here, otherwise kzalloc & co get redefined in here too */
#include "old_logging.h"

void* __kmem_kzalloc(const char* func, unsigned line, unsigned len, unsigned flag)
{
	void *p = kzalloc(len, flag);
	print_raw("%s:%d kzalloc len %u -> 0x%p", func, line, len, p);
	return p;
}

void* __kmem_kmalloc(const char* func, unsigned line, unsigned len, unsigned flag)
{
	void *p = kmalloc(len, flag);
	print_raw("%s:%d kmallac len %u -> 0x%p", func, line, len, p);
	return p;
}

void __kmem_kfree(const char* func, unsigned line, const void* p)
{
	print_raw("%s:%d free 0x%p", func, line, p);
	kfree(p);
	return;
}
