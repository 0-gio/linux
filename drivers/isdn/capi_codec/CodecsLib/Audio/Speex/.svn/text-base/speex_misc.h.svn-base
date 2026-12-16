/* Copyright (C) 2002 Jean-Marc Valin */
/**
   @file misc.h
   @brief Various compatibility routines for Speex
*/
/*
   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:
   
   - Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
   
   - Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
   
   - Neither the name of the Xiph.org Foundation nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.
   
   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR
   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
   EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
   PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
   NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef MISC_H
#define MISC_H

#include <typedef.h>
#include "config.h"


#ifndef SPEEX_VERSION
#define SPEEX_MAJOR_VERSION 1
#define SPEEX_MINOR_VERSION 1
#define SPEEX_MICRO_VERSION 10
#define SPEEX_EXTRA_VERSION ""
#define SPEEX_VERSION "speex-1.1.11.1"
#endif

#include "speex_arch.h"

spx_uint32_t SHLIB_LOCAL_SYMBOL be_int(spx_uint32_t i);
spx_uint32_t SHLIB_LOCAL_SYMBOL le_int(spx_uint32_t i);

/** Speex wrapper for calloc. To do your own dynamic allocation, all you need to do is replace this function, speex_realloc and speex_free */
SHLIB_LOCAL_SYMBOL void *speex_alloc (int size);

/** Same as speex_alloc, except that the area is only needed inside a Speex call (might cause problem with wideband though) */
SHLIB_LOCAL_SYMBOL void *speex_alloc_scratch (int size);

/** Speex wrapper for realloc. To do your own dynamic allocation, all you need to do is replace this function, speex_alloc and speex_free */
SHLIB_LOCAL_SYMBOL void *speex_realloc (void *ptr, int size, int old_size);

/** Speex wrapper for calloc. To do your own dynamic allocation, all you need to do is replace this function, speex_realloc and speex_alloc */
void SHLIB_LOCAL_SYMBOL speex_free (void *ptr);

/** Same as speex_alloc, except that the area is only needed inside a Speex call (might cause problem with wideband though) */
void SHLIB_LOCAL_SYMBOL speex_free_scratch (void *ptr);

/** Speex wrapper for mem_move */
SHLIB_LOCAL_SYMBOL void *speex_move (void *dest, void *src, int n);

void SHLIB_LOCAL_SYMBOL speex_memcpy_bytes(char *dst, char *src, int nbytes);
void SHLIB_LOCAL_SYMBOL speex_memset_bytes(char *dst, char src, int nbytes);

void SHLIB_LOCAL_SYMBOL speex_error(const char *str);

void SHLIB_LOCAL_SYMBOL speex_warning(const char *str);

void SHLIB_LOCAL_SYMBOL speex_warning_int(const char *str, int val);

void SHLIB_LOCAL_SYMBOL speex_rand_vec(float std, spx_sig_t *data, int len);

spx_word32_t SHLIB_LOCAL_SYMBOL speex_rand(spx_word16_t std, spx_int32_t *seed);

void SHLIB_LOCAL_SYMBOL _speex_putc(int ch, void *file);

#endif
