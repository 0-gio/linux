/*
 * $Id: cipher.h,v 1.9 2001/10/31 14:52:49 calle Exp $
 *
 * $Log: cipher.h,v $
 * Revision 1.9  2001/10/31 14:52:49  calle
 * - Neue HASH-Algos: sha2-256, sha2-384 und sha3-512
 * - Diverse Warnungen entfernt.
 * - LZS geht nicht mehr gegen CISCO :-(
 *
 * Revision 1.8  2001/10/31 11:00:13  calle
 * Neue Funktionen:
 *   HMAC_keylen(), CIPHER_keylen(), HASH_Init, HASH_Update, HASH_Final
 * Strukturumbenennung:
 *   MD_ENV -> HASH_ENV
 *   MD_CTX -> HASH_ENV
 *
 * Revision 1.7  2001/10/30 18:42:23  calle
 * - IPSEC jetzt mit AES (komplett ungetestet)
 *
 * Revision 1.6  2001/10/30 15:54:22  calle
 * - DES in Unterverzeichnis gepackt.
 *
 * Revision 1.5  2001/10/25 10:36:56  calle
 * Neue statische Lib fuer Verschluesselungsalgorithmen.
 *
 * Revision 1.4  2001/10/24 11:36:30  calle
 * - Hashalgos nach hmac und Cipheralgos nach cipher bewegt.
 *
 * Revision 1.3  2001/07/11 15:06:35  calle
 * - Auf .def-File umgestellt (Leichter fuer netways umsetzbar).
 * - Die encap/decap Funktion melden jetzt einen Fehlercode.
 *
 * Revision 1.2  2001/06/12 15:53:45  mdrieske
 * - Anpassung NTMPRI und IKAAPI (IPSEC)
 *
 * Revision 1.1  2001/03/15 17:24:56  calle
 * - Abstraktion der Verschluesselungsalgos
 * - ESP Encapsulierung
 *
 *
 */
#ifndef __CIPHER_H__
#define __CIPHER_H__

#include "des/des.h"
#include "aes/aes-api.h"

#ifdef  __cplusplus
extern "C" {
#endif

/* --------------------------------------------------------------- */

typedef union union_cipher_ctx {
   des_key_schedule des_ks;
   struct {
       des_key_schedule ks;
	   des_cblock       inw;
	   des_cblock       outw;
   } desx_cbc;
   struct {
       des_key_schedule ks1;
       des_key_schedule ks2;
       des_key_schedule ks3;
   } des_ede;
   struct {
      keyInstance    key;
      cipherInstance cipher;
   } aes;
} UNION_CIPHER_CTX;

#define MAX_IV_LENGTH    16

typedef struct cipher_ctx {
   struct cipher_env *cipher;
   int                encrypt;
   int                buf_len;
   unsigned char      oiv[MAX_IV_LENGTH];
   unsigned char      iv[MAX_IV_LENGTH];
   unsigned char      buf[MAX_IV_LENGTH];
   int                num;
   void              *app_data;
   int                key_len;
   int                iv_len;
   int                pad_align;
   UNION_CIPHER_CTX   c;
} CIPHER_CTX;

typedef struct cipher_env {
	int block_size;
	int key_len;
	int iv_len;
	unsigned long flags;
    int (*init)(CIPHER_CTX *ctx, unsigned char *key,
	             unsigned char *iv, int enc);
    int (*do_cipher)(CIPHER_CTX *ctx, unsigned char *out,
	             unsigned char *in, unsigned int inl);
    int (*cleanup)(CIPHER_CTX *ctx);
} CIPHER_ENV;


/* --------- e_des.c --------------------------------------------- */

CIPHER_ENV *DES_Environ(void);

/* --------- e_3des.c -------------------------------------------- */

CIPHER_ENV *DES3_Environ(void);

/* --------- e_null.c -------------------------------------------- */

CIPHER_ENV *NULL_Environ(void);

/* --------- e_aes.c --------------------------------------------- */

CIPHER_ENV *AES128_Environ(void);
CIPHER_ENV *AES192_Environ(void);
CIPHER_ENV *AES256_Environ(void);

/* --------------------------------------------------------------- */

int CIPHER_Init(CIPHER_CTX *ctx, CIPHER_ENV *cipher,
	     unsigned char *key, unsigned char *iv, int enc);
int CIPHER_Update(CIPHER_CTX *ctx, unsigned char *out, int *outl,
	     unsigned char *in, int inl);
int CIPHER_Final(CIPHER_CTX *ctx, unsigned char *out, int *outl);
int CIPHER_Cleanup(CIPHER_CTX *ctx);

int CIPHER_keylen(CIPHER_ENV *cipher);

/* --------------------------------------------------------------- */

#ifdef  __cplusplus
}
#endif

#endif
