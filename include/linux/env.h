#ifndef _ENV_H_
#define _ENV_H_
#include <linux/types.h>

enum _env_location {
	ENV_LOCATION_FLASH = 0,
	ENV_LOCATION_PHY_RAM = 1,
	ENV_LOCATION_VIRT_RAM = 2
};

#if IS_ENABLED(CONFIG_AVM_PROM_ENVIRONMENT)

extern char *prom_getenv(char *envname);
extern char *getcmdline(void);

#if IS_ENABLED(CONFIG_AVM_PROM_PLAT)
extern int avm_prom_tffs_sync(void);
extern int copy_wlan_dect_config2user(char *buffer, size_t bufferlen);
extern int test_wlan_dect_config(char *buffer, size_t *bufferlen);
#endif /* CONFIG_AVM_PROM_PLAT */

#else
#warning AVM PROM environment support is NOT enabled!
#endif

#if IS_ENABLED(CONFIG_AVM_PROM_GETENV_VIA_EFI)
int avm_prom_env_init(void);
#else
static inline int avm_prom_env_init(void) {}
#endif

#ifdef CONFIG_AVM_EFIVAR
struct avm_efivar_resource;

/* One-shot variants */
int avm_efivar_get_one(const char *varname, uint8_t *val, size_t valsize);

int _avm_efivar_set_one(const char *varname,
			uint8_t *val,
			size_t valsize,
			bool mayblock);
static inline int avm_efivar_set_one(const char *varname,
				     uint8_t *val,
				     size_t valsize)
{
	return _avm_efivar_set_one(varname, val, valsize, true);
}
static inline int avm_efivar_set_one_atomic(const char *varname,
					    uint8_t *val,
					    size_t valsize)
{
	return _avm_efivar_set_one(varname, val, valsize, false);
}

/* ... and bulk */
struct avm_efivar_resource *avm_efivar_resource_create(void);
uint8_t *avm_efivar_get(struct avm_efivar_resource *res,
			const char *varname,
			size_t *valsize);
int _avm_efivar_set(struct avm_efivar_resource *res,
		    const char *varname,
		    uint8_t *value,
		    size_t valsize,
		    bool mayblock);
static inline int avm_efivar_set(struct avm_efivar_resource *res,
				 const char *varname,
				 uint8_t *val,
				 size_t valsize)
{
	return _avm_efivar_set(res, varname, val, valsize, true);
}

static inline int avm_efivar_set_atomic(struct avm_efivar_resource *res,
					const char *varname,
					uint8_t *val,
					size_t valsize)
{
	return _avm_efivar_set(res, varname, val, valsize, false);
}

int avm_efivar_resource_attach_var(struct avm_efivar_resource *res,
				   const char *varname);
void avm_efivar_resource_destroy(struct avm_efivar_resource *res);
#endif /* CONFIG_AVM_EFIVAR */

/*---------------------------------------------------------------------------*\
 * Header WLAN - DECT - Config
\*---------------------------------------------------------------------------*/
#define AVM_MAX_CONFIG_ENTRIES  8

enum wlan_dect_type {
    WLAN            = 0,
    DECT            = 1,
    WLAN2           = 2,
    ZERTIFIKATE     = 3,
    DOCSIS          = 4,
    DSL             = 5,
    PROLIFIC        = 6,
    WLAN_ZIP        = 7,
    WLAN2_ZIP       = 8,
    ZERTIFIKATE2    = 9,
    ZERTIFIKATE3    = 10,
    ZERTIFIKATE4    = 11,
    FINAL           = 12,
    PRODCERT1       = 13,
    PRODCERT2       = 14,
    PRODCERT3       = 15,
    PRODCERT4       = 16,
    PRODENV         = 17,
    MAX_TYPE,
    EMPTY           = 0xFF
};

struct __packed wlan_dect_config {
	unsigned char Version;			/* z.Z. 2 */
	enum wlan_dect_type Type:8;		/* 0 - WLAN; 1 - DECT */
	unsigned short Len;			/* 384 - WLAN, 128 - DECT */
};

static void compiletime_assertions(void) __attribute__((used));
static void compiletime_assertions(void)
{
	compiletime_assert(sizeof(struct wlan_dect_config) == 4,
			   "(struct wlan_dect_config) is not packed correctly");
}

extern int set_wlan_dect_config_address(unsigned int *pConfig);
extern int get_wlan_dect_config(enum wlan_dect_type Type, unsigned char *buffer,
				unsigned int len);

extern size_t wlan_dect_config_get_len(struct wlan_dect_config *c);
extern ssize_t get_wlan_dect_config_chunk(enum wlan_dect_type type, char *buff,
                                          size_t len, loff_t offset,
                                          size_t *remain);

#if IS_ENABLED(CONFIG_AVM_ENHANCED) && IS_ENABLED(CONFIG_MIPS)
#include <asm/prealloc_memory.h>
#endif

#endif
