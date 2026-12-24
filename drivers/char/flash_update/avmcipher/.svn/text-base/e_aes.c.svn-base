/*
 * $Id: e_aes.c,v 1.3 2002/01/21 13:56:31 mdrieske Exp $
 *
 * $Log: e_aes.c,v $
 * Revision 1.3  2002/01/21 13:56:31  mdrieske
 * - die Input Länge in den Fkt. rijndael_blockEncrypt und
 *   rijndael_blockDecrypt mit 8 multipliziert so das in den fkt.
 *   die Anzahl der Bit verwendet wird.
 *
 * - copieren des iv wurde an einer Stelle beim Verschlüsseln vergessen
 *
 * Revision 1.2  2001/11/02 12:11:43  calle
 * - Umstellung zum Kompilieren fuer den NETWAYS/KEN!/FRITZ!WEB Treiber.
 * - des_ecb_encryt in die avmcipher lib aufgenommen (wegen MSCHAP).
 *
 * Revision 1.1  2001/10/30 18:42:23  calle
 * - IPSEC jetzt mit AES (komplett ungetestet)
 *
 */
#include <linux/string.h>
#include "cipher.h"

static int aes_init_key(CIPHER_CTX *ctx, 
                        unsigned char *key, unsigned char *iv, int enc)
{
    if (key) {
       (void)rijndael_makeKey(&ctx->c.aes.key,
	                 (word8)(enc ? DIR_ENCRYPT : DIR_DECRYPT),
                     ctx->cipher->key_len*8,
					 (char *)key);
    }
    if (iv) memcpy(ctx->oiv, iv, ctx->iv_len);
    memcpy(ctx->iv, ctx->oiv, ctx->iv_len);
	(void)rijndael_cipherInit(&ctx->c.aes.cipher, MODE_CBC, (char *)ctx->iv);
	return 1;
}

static int aes_cipher(CIPHER_CTX *ctx,
                      unsigned char *out,
			          unsigned char *in, unsigned int inl)
{
    if (ctx->encrypt)
       (void)rijndael_blockEncrypt(&ctx->c.aes.cipher,&ctx->c.aes.key,in,(int)(inl*8),out);
    else 
       (void)rijndael_blockDecrypt(&ctx->c.aes.cipher,&ctx->c.aes.key,in,(int)(inl*8),out);
	return 1;
}


/*
 * bits: block_size, key_len, iv_len
 * 128 : 16          16       16
 * 192 : 16          24       16
 * 256 : 16          32       16
 */

static CIPHER_ENV aes128_env = {
	16, 16, 16, 0,
    aes_init_key,
    aes_cipher,
    0 /* cleanup */
};
static CIPHER_ENV aes192_env = {
	16, 24, 16, 0,
    aes_init_key,
    aes_cipher,
    0 /* cleanup */
};
static CIPHER_ENV aes256_env = {
	16, 32, 16, 0,
    aes_init_key,
    aes_cipher,
    0 /* cleanup */
};

CIPHER_ENV *AES128_Environ(void)
{
    return &aes128_env;
}

CIPHER_ENV *AES192_Environ(void)
{
    return &aes192_env;
}

CIPHER_ENV *AES256_Environ(void)
{
    return &aes256_env;
}
