/*
 * $Id: loadcodex.c,v 1.3 2006-03-31 14:49:55 whenze Exp $
 *
 * $Log: loadcodex.c,v $
 * Revision 1.3  2006-03-31 14:49:55  whenze
 * Unnoetiges Space aus Meldung raus.
 *
 * Revision 1.2  2006/03/22 12:50:08  calle
 * Speex in eigener Lib.
 *
 * Revision 1.1  2006/03/22 11:05:58  calle
 * Loader fuer Codex in Sharedobjekts.
 *
 *
 */

#include "config.h"
#include "utillib.h"

#define EXPORT_MODULE
#include "loadcodex.h"
#undef EXPORT_MODULE

#if !defined(LIBPLATFORM) && defined(WIN32)
#define LIBPLATFORM
#include <windows.h>
#endif
#if !defined(LIBPLATFORM) && defined(__linux__)
#define LIBPLATFORM
#include <dlfcn.h>
#endif

#ifndef LIBPLATFORM
#error not implemented for this platform
#endif

struct codexsharedlib SpeexLib  = { "speex", "Speex" };

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
static void detach_lib(struct codexsharedlib *so)
{
    so->encoder_ctor = 0;
    so->decoder_ctor = 0;
    so->error = 0;
	if (so->handle)
		FreeLibrary(so->handle);
	so->handle = 0;
}

static int attach_lib(struct codexsharedlib *so)
{
    char libname[128];
    char symbol[128];
    int lerr;

    if (so->error)
       return -1;
	if (so->handle != NULL)
	   return 0;

    snprintf(libname, sizeof(libname), "%s.dll", so->libname);
    if ((so->handle = LoadLibrary(libname)) == NULL) {
        lerr = GetLastError();
		if (lerr != ERROR_MOD_NOT_FOUND && lerr != ERROR_DLL_NOT_FOUND)
		   winerror("shared lib %s not loaded", libname);
        so->error = 1;
		return -1;
    }
    snprintf(symbol, sizeof(symbol), "SAudioEncoder%s_ctor", so->codecname);
    if ((so->encoder_ctor = (void (*)(struct SAudioEncoder *))GetProcAddress(so->handle, symbol)) == 0) {
	   errmsg("function %s not found in %s", symbol, libname);
	   so->error = 1;
    } else {
      snprintf(symbol, sizeof(symbol), "SAudioDecoder%s_ctor", so->codecname);
      if ((so->decoder_ctor = (void (*)(struct SAudioDecoder *))GetProcAddress(so->handle, symbol)) == 0) {
	     errmsg("function %s not found in %s", symbol, libname);
	     so->error = 1;
      }
    }
    if (so->error) {
	   detach_lib(so);
	   return -1;
	}
	return 0;
}
#endif

#ifdef __linux__

static char emsg[] = "Couldn't load shared library";

static void detach_lib(struct codexsharedlib *so)
{
    so->encoder_ctor = 0;
    so->decoder_ctor = 0;
    so->error = 0;
	if (so->handle)
		dlclose(so->handle);
	so->handle = 0;
}

static int attach_lib(struct codexsharedlib *so)
{
    char libname[128];
    char symbol[128];
	const char *err;

    if (so->error)
       return -1;
	if (so->handle != NULL)
	   return 0;

    snprintf(libname, sizeof(libname), "lib%s.so", so->libname);
	so->handle = dlopen(libname, RTLD_NOW);
	if (so->handle == 0) {
       so->error = 1;
       if ((err = dlerror()) == 0) {
          syserror("%s %s", emsg, libname);
       } else {
          syserror("%s %s - %s", emsg, libname, err);
       }
	   return -1;
	}
    snprintf(symbol, sizeof(symbol), "SAudioEncoder%s_ctor", so->codecname);
    if ((so->encoder_ctor = dlsym(so->handle, symbol)) == 0) {
	   errmsg("function %s not found in %s", symbol, libname);
	   so->error = 1;
    } else {
      snprintf(symbol, sizeof(symbol), "SAudioDecoder%s_ctor", so->codecname);
      if ((so->decoder_ctor = dlsym(so->handle, symbol)) == 0) {
	     errmsg("function %s not found in %s", symbol, libname);
	     so->error = 1;
      }
    }
    if (so->error) {
	   detach_lib(so);
	   return -1;
	}
	return 0;
}
#endif

int codec_load(struct codexsharedlib *so)
{
   return attach_lib(so);
}

void codec_unload(struct codexsharedlib *so)
{
   detach_lib(so);
}

#ifdef __cplusplus
}
#endif
