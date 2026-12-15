// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_SHEADER_H__
#define __UAPI_SHEADER_H__

/**
 * \file  sHeader.h
 * \brief This file is secure header file used for secure boot.
 * \author ECONET
 * \date     2020-12-02
 * \version  A001
 * \copyright EcoNet Inc
 */

#define I2C_MAGIC (0x12345678)
#define FLASH_MAGIC (0x23456789)

typedef enum {
	AES_MODE_DISABLE = 0,
	AES_MODE_ECB,
	AES_MODE_MAX
} AES_MODE_T;

typedef struct {
	unsigned char iv[16];
	unsigned char hmac_sha256[32];
} AES_INFO;

typedef struct {
	unsigned int magic;
	unsigned int version;
	unsigned int header_len;
	unsigned int image_len;
	unsigned char sig[512];
	unsigned char rsa_pub[512];
	AES_MODE_T aes_mode;
	unsigned char aes_img_key[256];
	AES_INFO aes_img_key_info;
	union {
		AES_INFO aes_efuse_info;
		AES_INFO aes_bootram_info;
		AES_INFO aes_kernel_info;
	};
	AES_INFO aes_spram_info;
	AES_INFO aes_lzma_info;
	AES_INFO aes_verify_info;
	unsigned int i2c_flash_magic;
	unsigned char resv3[500];
	unsigned int crc;
} SECURE_HEADER_V2;

typedef struct {
	unsigned int magic;
	unsigned int version;
	unsigned char sig[256];
	unsigned int image_len;
	unsigned int resv2;
	unsigned int crc;
} SECURE_HEADER_V1;

typedef struct {
	union {
		SECURE_HEADER_V1 v1;
		SECURE_HEADER_V2 v2;
	};
} SECURE_HEADER;

typedef enum {
	SIGNATURE_VERIFY_STATUS_CORRECT = 0,
	SIGNATURE_VERIFY_INCORRECT
} SIGNATURE_VERIFY_STATUS_T;

typedef struct secure_img {
	SECURE_HEADER *sHeader;
	unsigned char *start;
	unsigned int len;
	unsigned int crc;
} SECURE_IMG_T;

#endif /* __SHEADER_H__ */
