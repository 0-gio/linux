/*--------------------------------------------------------------------------------*\
 * fuer Verwendung im NonLinux-Kontext (Yield)
\*--------------------------------------------------------------------------------*/
#ifndef __simple_mempool_h__
#define __simple_mempool_h__

#if defined(CONFIG_AVM_IPI_YIELD)
void *__simplemempool_alloc_init(char *pool_name, unsigned int pool_size, void *reserved_mem);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void *simplemempool_alloc_init(char *pool_name, unsigned int pool_size) {
    return __simplemempool_alloc_init(pool_name, pool_size, NULL);
}
void simplemempool_alloc_exit(void *pmp);

void *simplemempool_alloc(void *_pmp, unsigned int size, int zero, void *caller);
void simplemempool_free(void *memhandle, const void *ptr, void *caller);
int simplemempool_size(void *_pmp, const void *ptr);

int simplemempool_checkmemory_ptr(char *prefix, const void *ptr);

/*--- #define MY_TESTMEMPOOL ---*/
#if defined(MY_TESTMEMPOOL)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *my_kmalloc(unsigned int size, int flag, unsigned long caller);
int my_kfree(const void *ptr, unsigned long caller);
int my_ksize(const void *ptr);
void *my_krealloc(const void *p, size_t new_size, gfp_t flags, unsigned long caller);
#endif/*--- #if defined(MY_TESTMEMPOOL) ---*/

#endif/*--- #if defined(CONFIG_AVM_IPI_YIELD) ---*/

#endif/*--- #ifndef __simple_mempool_h__ ---*/
