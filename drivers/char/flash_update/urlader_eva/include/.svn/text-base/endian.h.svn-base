#ifndef _ENDIAN_H_
#define _ENDIAN_H_


#if defined(__LITTLE_ENDIAN)
#include "little_endian.h"
#define crc32(crc, p, len) crc32_le(crc, p, len)
#endif /*--- #if defined(__LITTLE_ENDIAN) ---*/

#if defined(__BIG_ENDIAN)
#include "big_endian.h"
#define crc32(crc, p, len) crc32_be(crc, p, len)
#endif /*--- #if defined(__BIG_ENDIAN) ---*/


#endif /*--- #ifndef _ENDIAN_H_ ---*/
