#ifndef _KMEMORY_H_
#define _KMEMORY_H_

#ifdef MEMTRACE

#ifndef __KERNEL__
#warning "Dont use this header in userspace"
#endif
#warning "Kernel memory tracing enabled"

void* __kmem_kzalloc(const char* func, unsigned line, unsigned len, unsigned flag);
#define kzalloc(len, flag) __kmem_kzalloc(__func__, __LINE__, (len), (flag))

void* __kmem_kmalloc(const char* func, unsigned line, unsigned len, unsigned flag);
#define kmalloc(len, flag) __kmem_kmalloc(__func__, __LINE__, (len), (flag))

void __kmem_kfree(const char* func, unsigned line, const void* p);
#define kfree(x) __kmem_kfree(__func__, __LINE__, (x))

#else /*  MEMTRACE */

#endif /*  MEMTRACE */

#endif /* _KMEMORY_H_ */
