/*
 * $Id: e_des.c,v 1.7 2003/04/25 16:42:09 calle Exp $
 *
 * $Log: e_des.c,v $
 * Revision 1.7  2003/04/25 16:42:09  calle
 * #include "string.h" for BLACKFIN.
 *
 * Revision 1.6  2001/10/25 10:36:56  calle
 * Neue statische Lib fuer Verschluesselungsalgorithmen.
 *
 * Revision 1.5  2001/10/24 11:36:31  calle
 * - Hashalgos nach hmac und Cipheralgos nach cipher bewegt.
 *
 * Revision 1.4  2001/09/07 15:28:30  calle
 * - Umstellung der Basistypen von BYTE/USHORT/ULONG auf u8,u16,u32.
 * - Die Datapipe-Module haben jetzt keine init/exit Funktionen mehr.
 * - Der Kontext der Module ist jetzt in der struct datapipe.
 * - Es gibt jetzt Fragmentierungsmodule fuer das unter und das obere
 *   Ende, der Datapipe.
 * - ipmasq-Module halb fertig.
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
#if !defined(__KERNEL__)
#include <memory.h>
#include <string.h>
#else/*--- #if !defined(__KERNEL__) ---*/
#include <linux/string.h>
#endif/*--- #else ---*//*--- #if !defined(__KERNEL__) ---*/
#include "cipher.h"

static int des_init_key(CIPHER_CTX *ctx, 
                        unsigned char *key, unsigned char *iv, int enc)
{
	des_cblock *deskey = (des_cblock *)key;

    if (deskey) {
       des_set_key_unchecked(deskey,ctx->c.des_ks);
    }
    if (iv) memcpy(ctx->oiv, iv, ctx->iv_len);
    memcpy(ctx->iv, ctx->oiv, ctx->iv_len);
    enc = enc;
	return 1;
}

static int des_cbc_cipher(CIPHER_CTX *ctx,
                          unsigned char *out,
			              unsigned char *in, unsigned int inl)
{
	des_ncbc_encrypt(in, out, (long)inl, ctx->c.des_ks,
			 (des_cblock *)ctx->iv, ctx->encrypt);
	return 1;
}

static CIPHER_ENV des_env = {
	8, 8, 8, 0,
    des_init_key,
    des_cbc_cipher,
    0 /* cleanup */
};

CIPHER_ENV *DES_Environ(void)
{
    return &des_env;
}
