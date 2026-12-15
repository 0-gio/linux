/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
/*--- Achtung ! Es muss das echte printk verwendet werden wegen Updates alte 2.6er auf neue - flash_update läuft auf alltem Kernel! ---*/
#undef printk
#include <linux/string.h>
#include <linux/vmalloc.h>
#include <linux/random.h>
#include <linux/tffs.h>
#include "avmcipher/cipher.h"

/*--- #define DEBUG_AR7_LICENCE ---*/

#if defined(DEBUG_AR7_LICENCE)
#define DBG_ERR(args...)    printk(KERN_ERR args) 
#define DBG_TRC(args...)    printk(KERN_ERR args) 
#else /*--- #if !defined(DEBUG_AR7_LICENCE) ---*/
#define DBG_TRC(args...)
#define DBG_ERR(args...)
#endif/*--- #else ---*//*--- #if defined(DEBUG_AR7_LICENCE) ---*/

extern int printk(const char * fmt, ...);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GetCipherKey(unsigned char *key, unsigned char *MacAddress, size_t len) {
    len =  min(16, (int)(strlen((const char *)MacAddress) - 1));
	memcpy(key, "VoIP ist so toll", 16);
	memcpy(key, &MacAddress[1], len);
    len = len;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void GetCipherIV(unsigned char *iv, size_t len) {
	memcpy(iv, "Ha!l3lujah5ag1ch", 16);
    len = len;
}

/*--- HwId nicht als String: ein wenig Reengineeringschutz ---*/
#define PRIMITIV_CRYPT(a,b,c)   ((((unsigned char)((a) + 'A')) << 16) | (((unsigned char)((b) + 'V')) << 8) | (((unsigned char)((c) + 'M')) << 0))

#define PRIMITIV_ENCRYPT(a, string)   string[0] = ((((a) >> 16) & 0xFF) - 'A'), \
                                      string[1] = ((((a) >> 8) & 0xFF) - 'V'), \
                                      string[2] = ((((a) >> 0) & 0xFF) - 'M'), \
                                      string[3] = 0
#define M_G729                  "G729"
static unsigned int SupportedHwRev[] = {
                                    PRIMITIV_CRYPT('1','0','1'),
                                    PRIMITIV_CRYPT('1','0','2'),
                                    };

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline unsigned int my_isdigit(char p) {
    return p >= '0' && p <= '9';
}

/*-------------------------------------------------------------------------------------*\
 * testet ob CODEC-Lizenz vorhanden
 * wenn nein: Schreibe Codeclizenz, wenn HwRevision == SupportedHwRev
\*-------------------------------------------------------------------------------------*/
void ConditionalWriteCodecLicence(void) {
	int i, size_with_padding, outlen, Found;
    unsigned char MacAddr[32];
    unsigned int MacAddrLen;
    char HwRevision[32];
    unsigned int HwRevisionLen;
    unsigned char Value[32];
    unsigned int ValueLen;
    unsigned char CryptLicence[32];
    unsigned int CryptLicenceLen;
	unsigned char key[16], iv[16];
	unsigned char *clear, *cipher;
	CIPHER_ENV *cenv;
	CIPHER_CTX ctx;

    HwRevisionLen = sizeof(HwRevision) - 1;
    memset(HwRevision, 0, sizeof(HwRevision));
    if(TFFS_Read(NULL, FLASH_FS_HWREVISION, HwRevision, &HwRevisionLen)) {
        DBG_ERR("ConditionalWriteCodecLicence: can't read hwrevision\n");
        return;
    }
    Found = 0;
    for(i = 0; i < sizeof(SupportedHwRev) / sizeof(unsigned int); i++) {
        char hwtestrev[4];
        PRIMITIV_ENCRYPT(SupportedHwRev[i], hwtestrev);
        if((strstr(HwRevision, hwtestrev) == HwRevision) && !my_isdigit(HwRevision[strlen(hwtestrev)])) {
            DBG_TRC("ConditionalWriteCodecLicence: supported HwRevision found %s - %s\n", hwtestrev, HwRevision);
            Found = 1;
            break;
        }
    }
    if(Found == 0) {
        DBG_ERR("ConditionalWriteCodecLicence: no supported HwRevision found %s\n", HwRevision);
        return;
    }
    MacAddrLen = sizeof(MacAddr) -1;
    if(TFFS_Read(NULL, FLASH_FS_MAC_A, MacAddr, &MacAddrLen)) {
        DBG_ERR("ConditionalWriteCodecLicence: can't read macaddr\n");
        return;
    }
    CryptLicenceLen= sizeof(CryptLicence) - 1;
    if(TFFS_Read(NULL, 0x408, CryptLicence, &CryptLicenceLen) == 0) {
        DBG_ERR("ConditionalWriteCodecLicence: compare cryptkey\n");
        cenv = AES128_Environ();
        GetCipherKey(key, MacAddr, sizeof(key));
        GetCipherIV(iv, sizeof(iv));
        memset(&ctx, 0, sizeof(ctx));
        CIPHER_Init(&ctx, cenv, key, iv, 0);
        outlen = 0;
        ValueLen = sizeof(Value) - 1;
        if(!CIPHER_Update(&ctx, Value, &outlen, CryptLicence, ValueLen)) {
            DBG_ERR("ConditionalWriteCodecLicence: CIPHER_Update() failed\n");
        }
        CIPHER_Cleanup(&ctx);
        Value[outlen] = '\0';
        if(strcmp(Value, M_G729) == 0) {
            DBG_ERR("ConditionalWriteCodecLicence: Codeclicence exist - no update\n");
            return;
        }
    }
    DBG_TRC("ConditionalWriteCodecLicence: Codeclicence not exist - write\n");
	cenv = AES128_Environ();
    GetCipherKey(key, MacAddr, sizeof(key));
    GetCipherIV(iv, sizeof(iv));
	size_with_padding = (sizeof(M_G729) + cenv->block_size - 1) / cenv->block_size * cenv->block_size;
	clear = vmalloc(size_with_padding * 2);
	if(clear == NULL) {
        DBG_ERR("ConditionalWriteCodecLicence: vmalloc failed\n");
		return;
    }
    cipher = clear + size_with_padding;

    get_random_bytes(clear, size_with_padding);
	memcpy(clear, M_G729, sizeof(M_G729));

    DBG_TRC("ConditionalWriteCodecLicence(Len=%u)\n", size_with_padding); 
	memset(&ctx, 0, sizeof(ctx));
	CIPHER_Init(&ctx, cenv, key, iv, 1);
	if(!CIPHER_Update(&ctx, cipher, &outlen, clear, size_with_padding)) {
        DBG_ERR("ConditionalWriteCodecLicence: CIPHER_Update() failed\n");
		vfree(clear);
		return;
	}
	CIPHER_Cleanup(&ctx);
    if(TFFS_Write(NULL, 0x408, (char *)cipher, outlen, 0)) {
        DBG_ERR("ConditionalWriteCodecLicence: TFSS-Write() failed\n");
    }
	vfree(clear);
	return;
}
