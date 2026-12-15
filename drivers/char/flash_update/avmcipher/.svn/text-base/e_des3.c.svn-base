/*
 * $Id: e_des3.c,v 1.8 2003/04/25 16:42:09 calle Exp $
 *
 * $Log: e_des3.c,v $
 * Revision 1.8  2003/04/25 16:42:09  calle
 * #include "string.h" for BLACKFIN.
 *
 * Revision 1.7  2001/11/02 12:11:43  calle
 * - Umstellung zum Kompilieren fuer den NETWAYS/KEN!/FRITZ!WEB Treiber.
 * - des_ecb_encryt in die avmcipher lib aufgenommen (wegen MSCHAP).
 *
 * Revision 1.6  2001/10/31 11:00:13  calle
 * Neue Funktionen:
 *   HMAC_keylen(), CIPHER_keylen(), HASH_Init, HASH_Update, HASH_Final
 * Strukturumbenennung:
 *   MD_ENV -> HASH_ENV
 *   MD_CTX -> HASH_ENV
 *
 * Revision 1.5  2001/10/25 10:36:56  calle
 * Neue statische Lib fuer Verschluesselungsalgorithmen.
 *
 * Revision 1.4  2001/10/24 11:36:31  calle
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
 */
#include <linux/string.h>
#include "cipher.h"

static int des_ede3_init_key(CIPHER_CTX *ctx, unsigned char *key,
			     unsigned char *iv, int enc)
{
	des_cblock *deskey = (des_cblock *)key;

    if (deskey) {
	   des_set_key_unchecked(&deskey[0],ctx->c.des_ede.ks1);
	   des_set_key_unchecked(&deskey[1],ctx->c.des_ede.ks2);
	   des_set_key_unchecked(&deskey[2],ctx->c.des_ede.ks3);
    }
    if (iv) memcpy(ctx->oiv, iv, ctx->iv_len);
    memcpy(ctx->iv, ctx->oiv, ctx->iv_len);
    enc = enc;
	return 1;
}

static int des_ede_cbc_cipher(CIPHER_CTX *ctx, unsigned char *out,
			      unsigned char *in, unsigned int inl)
{
	des_ede3_cbc_encrypt(in, out, (long)inl,
			ctx->c.des_ede.ks1, ctx->c.des_ede.ks2, ctx->c.des_ede.ks3,
 								(des_cblock *)ctx->iv, ctx->encrypt);
	return 1;
}

static CIPHER_ENV des3_env = {
	8, 24, 8, 0,
    des_ede3_init_key,
    des_ede_cbc_cipher,
    0 /* cleanup */
};

CIPHER_ENV *DES3_Environ(void)
{
    return &des3_env;
}
