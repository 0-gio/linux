/*
 * $Id: loadcodex.h,v 1.2 2006-03-22 12:50:08 calle Exp $
 *
 * $Log: loadcodex.h,v $
 * Revision 1.2  2006-03-22 12:50:08  calle
 * Speex in eigener Lib.
 *
 * Revision 1.1  2006/03/22 11:05:58  calle
 * Loader fuer Codex in Sharedobjekts.
 *
 */

#ifndef __LOADCODEX_H__
#define __LOADCODEX_H__

#include "import.h"

#ifdef __cplusplus
extern "C" {
#endif

struct SAudioEncoder;
struct SAudioDecoder;

struct codexsharedlib {
   char *libname;
   char *codecname;
   void (*encoder_ctor)(struct SAudioEncoder *enc);
   void (*decoder_ctor)(struct SAudioDecoder *enc);
   int error;
   void *handle;
};

NOEXPORT int codec_load(struct codexsharedlib *so);
NOEXPORT void codec_unload(struct codexsharedlib *so);

NOEXPORT extern struct codexsharedlib SpeexLib;

#ifdef __cplusplus
}
#endif

#endif /* __LOADCODEX_H__ */
