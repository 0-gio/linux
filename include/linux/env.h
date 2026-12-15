#ifndef _ENV_H_
#define _ENV_H_

enum _env_location {
	ENV_LOCATION_FLASH = 0,
	ENV_LOCATION_PHY_RAM = 1,
	ENV_LOCATION_VIRT_RAM = 2
};

#if IS_ENABLED(CONFIG_AVM_PROM_ENVIRONMENT)

extern void env_init(int *penv, enum _env_location);
extern char *prom_getenv(char *envname);
extern char *getcmdline(void);

#if IS_ENABLED(CONFIG_AVM_PROM_MRPC)
extern int avm_prom_tffs_sync(void);
extern int copy_wlan_dect_config2user(char *buffer, size_t bufferlen);
extern int test_wlan_dect_config(char *buffer, size_t *bufferlen);
#endif

#else
#warning AVM PROM environment support is NOT enabled!
#endif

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


#if IS_ENABLED(CONFIG_AVM_ENHANCED) && IS_ENABLED(CONFIG_MIPS)
#include <asm/prealloc_memory.h>
#endif

#endif
