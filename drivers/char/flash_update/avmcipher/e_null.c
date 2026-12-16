/*
 * $Id: e_null.c,v 1.6 2001/11/02 12:11:43 calle Exp $
 *
 * $Log: e_null.c,v $
 * Revision 1.6  2001/11/02 12:11:43  calle
 * - Umstellung zum Kompilieren fuer den NETWAYS/KEN!/FRITZ!WEB Treiber.
 * - des_ecb_encryt in die avmcipher lib aufgenommen (wegen MSCHAP).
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

static int null_init_key(CIPHER_CTX *ctx, 
                        unsigned char *key,
			            unsigned char *iv, int enc)
{
	memset(&ctx->c, 0, sizeof(ctx->c));
    enc = enc;
    iv  = iv;
    key = key;
	return 1;
}

static int null_cipher(CIPHER_CTX *ctx,
                       unsigned char *out,
			           unsigned char *in, unsigned int inl)
{
	if (in != out)
	   memcpy(out, in, inl);
    ctx = ctx;
	return 1;
}

static CIPHER_ENV null_env = {
	1, 0, 0, 0,
    null_init_key,
    null_cipher,
    0 /* cleanup */
};

CIPHER_ENV *NULL_Environ(void)
{
    return &null_env;
}
