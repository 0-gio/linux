#ifndef __SPU_TEST_IOCTL_H_INCLUDED__
#define __SPU_TEST_IOCTL_H_INCLUDED__
/*
<:copyright-BRCM:2025:DUAL/GPL:standard

   Copyright (c) 2025 Broadcom
   All Rights Reserved

Unless you and Broadcom execute a separate written software license
agreement governing use of this software, this software is licensed
to you under the terms of the GNU General Public License version 2
(the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
with the following added to such license:

   As a special exception, the copyright holders of this software give
   you permission to link this software with independent modules, and
   to copy and distribute the resulting executable under terms of your
   choice, provided that you also meet, for each linked independent
   module, the terms and conditions of the license of that module.
   An independent module is a module which is not derived from this
   software.  The special exception does not apply to any modifications
   of the software.

Not withstanding the above, under no circumstances may you combine
this software in any way with any other Broadcom software provided
under a license other than the GPL, without Broadcom's express prior
written consent.

:>
*/

/*
 *******************************************************************************
 * File Name : spu_test_ioctl.h
 *
 *******************************************************************************
 */


#define SPU_TEST_DEV_NAME	"spu_test"
#define SPU_TEST_DRV_DEV_NAME	"/dev/" SPU_TEST_DEV_NAME

#define MAX_CRYPTO_KEY_SIZE	256
#define MAX_AAD_SIZE		32
#define MAX_INIT_VEC_SIZE	32
#define MAX_PAYLOAD_SIZE	2048

typedef struct {
	int encrypt;
	int is_aead;
	int protocol;
	int cipher_alg;
	int cipher_type;
	int cipher_mode;
	int hash_alg;
	int hash_mode;
	int cipher_keylen;
	uint8_t cipher_keys[MAX_CRYPTO_KEY_SIZE];
	int hash_keylen;
	uint8_t hash_keys[MAX_CRYPTO_KEY_SIZE];
	int iv_size;
	uint8_t iv[MAX_INIT_VEC_SIZE];
	int aad2_size;
	uint8_t aad2[MAX_AAD_SIZE];
	int payloadlen;
	uint8_t payload[MAX_PAYLOAD_SIZE];
	int auth_first;
	int digestsize;
	int return_iv_len;
	int return_iv_offset;

} spu_test_data_t;

#endif

