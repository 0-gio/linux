/*
* <:copyright-BRCM:2025:DUAL/GPL:standard
* 
*    Copyright (c) 2025 Broadcom 
*    All Rights Reserved
* 
* Unless you and Broadcom execute a separate written software license
* agreement governing use of this software, this software is licensed
* to you under the terms of the GNU General Public License version 2
* (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
* with the following added to such license:
* 
*    As a special exception, the copyright holders of this software give
*    you permission to link this software with independent modules, and
*    to copy and distribute the resulting executable under terms of your
*    choice, provided that you also meet, for each linked independent
*    module, the terms and conditions of the license of that module.
*    An independent module is a module which is not derived from this
*    software.  The special exception does not apply to any modifications
*    of the software.
* 
* Not withstanding the above, under no circumstances may you combine
* this software in any way with any other Broadcom software provided
* under a license other than the GPL, without Broadcom's express prior
* written consent.
*
:>
*/

#ifndef __bcm_asan_h__
#define __bcm_asan_h__

/* Buffer structure for collecting string-formatted data
* using bcm_bprintf() API.
* Use bcm_binit() to initialize before use
*/

typedef struct bcmstrbuf {
	char *buf;	/* pointer to current position in origbuf */
	unsigned int size;	/* current (residual) size in bytes */
	char *origbuf;	/* unmodified pointer to orignal buffer */
	unsigned int origsize;	/* unmodified orignal buffer size in bytes */
} bcmstrbuf_t;

#define BCMSTRBUF_LEN(b)	((b)->size)
#define BCMSTRBUF_BUF(b)	((b)->buf)
#define BCMSTRBUF_ORIGBUF(b)	((b)->origbuf)

typedef unsigned long uptr;
typedef struct __asan_global {
	uptr beg;			// The address of the global.
	uptr size;			// The original size of the global.
	uptr size_with_redzone;		// The size with the redzone.
	const char *name;		// Name as a C string.
	const char *module_name;	// Module name as a C string. This pointer is a
					// unique identifier of a module.
	uptr has_dynamic_init;		// Non-zero if the global has dynamic initializer.
} __asan_global;

typedef enum {
	DASAN_LOAD = 0,
	DASAN_STORE = 1,
	DASAN_MAX_TYPES
} dasan_type;

#if IS_ENABLED(CONFIG_BCM_HEATMAP)

void __aeabi_unwind_cpp_pr0(void);
void __aeabi_unwind_cpp_pr1(void);
void __asan_init(void);
extern int __asan_option_detect_stack_use_after_return;
void __asan_poison_stack_memory(void* addr, long int size);
void __asan_register_globals(void* globals, long int n);
void __asan_unregister_globals(void* a, long int b);
void __asan_version_mismatch_check_v8(void);
void __asan_version_mismatch_check_v8(void);

void __asan_load1(void* p);
void __asan_load2(void* p);
void __asan_load4(void* p);
void __asan_load8(void* p);
void __asan_load16(void* p);
void __asan_loadN(void* p, long int sz);

void __asan_store1(void* p);
void __asan_store2(void* p);
void __asan_store4(void* p);
void __asan_store8(void* p);
void __asan_store16(void* p);
void __asan_storeN(void* p, long int sz);

void __asan_report_load1(void* p);
void __asan_report_load2(void* p);
void __asan_report_load4(void* p);
void __asan_report_load8(void* p);
void __asan_report_load16(void* p);
void __asan_report_load_n(void* p, long int sz);

void __asan_report_store1(void* p);
void __asan_report_store2(void* p);
void __asan_report_store4(void* p);
void __asan_report_store8(void* p);
void __asan_report_store16(void* p);
void __asan_report_store_n(void* p, long int sz);

void __asan_stack_free_0(uptr, size_t);
void __asan_stack_free_1(uptr, size_t);
void __asan_stack_free_2(uptr, size_t);
void __asan_stack_free_3(uptr, size_t);
void __asan_stack_free_4(uptr, size_t);
void __asan_stack_free_5(uptr, size_t);
void __asan_stack_free_6(uptr, size_t);
void __asan_stack_free_7(uptr, size_t);

uptr __asan_stack_malloc_0(size_t);
uptr __asan_stack_malloc_1(size_t);
uptr __asan_stack_malloc_2(size_t);
uptr __asan_stack_malloc_3(size_t);
uptr __asan_stack_malloc_4(size_t);
uptr __asan_stack_malloc_5(size_t);
uptr __asan_stack_malloc_6(size_t);
uptr __asan_stack_malloc_7(size_t);

void __asan_unpoison_stack_memory(void* addr, long int size);
void __asan_allocas_unpoison(void *, size_t);
void __asan_alloca_poison(void *, size_t);
void __asan_handle_no_return(void);

/* dongle API, with dasan name space (no relation to H2O) */
void dasan_register(uptr base, size_t len, const char *name, uint16_t namelen);
void dasan_register_st(uptr base, size_t len, const char *name, uint16_t namelen);
void dasan_unregister(uptr base);
void dasan_mark_offset(uint16_t off, uint16_t sz, const char *name, uint16_t namelen,
		const char *mark, uint16_t marklen);
int dasan_dump(struct bcmstrbuf *b, char *name, uint16_t namelen, dasan_type t);
void dasan_dump_info(struct bcmstrbuf *b);
void dasan_set(bool enable);
void dasan_clr(char *name, uint16_t namelen);
int bcm_asan_dump_heatmap(char *buf, struct bcmstrbuf *b);

#else //!IS_ENABLED(CONFIG_BCM_HEATMAP)

static inline void dasan_register(uptr base, size_t len, const char *name, uint16_t namelen) {}
static inline void dasan_register_st(uptr base, size_t len, const char *name, uint16_t namelen) {}
static inline void dasan_unregister(uptr base) {}
static inline void dasan_mark_offset(uint16_t off, uint16_t sz, const char *name, uint16_t namelen,
		const char *mark, uint16_t marklen) {}
static inline int dasan_dump(struct bcmstrbuf *b, char *name, uint16_t namelen, dasan_type t)
{ return 0; }
static inline void dasan_dump_info(struct bcmstrbuf *b) {}
static inline void dasan_set(bool enable) {}
static inline void dasan_clr(char *name, uint16_t namelen) {}
static inline int bcm_asan_dump_heatmap(char *buf, struct bcmstrbuf *b) {return 0;}

#endif //!IS_ENABLED(CONFIG_BCM_HEATMAP)

#endif /* __bcm_asan_h__ */
