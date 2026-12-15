#ifndef __RTPDEF_H_
#define __RTPDEF_H_


#if defined(__cplusplus)
extern "C" {
#endif

#ifdef __linux__
#   include <linux/types.h>
#   include <asm/byteorder.h>
#   ifndef __KERNEL__
typedef __u8	u8;
typedef __u16	u16;
typedef __u32	u32;
typedef __u64	u64;
#   endif
#else
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
#endif

#define RTP_HDR_MAX_CSRC   16

struct rtp_header {
#ifdef __BIG_ENDIAN
   u8    version:2,
	 padbit:1,
	 extbit:1,
	 cc:4;
   u8    markbit:1,
	 paytype:7;
#else
   u8    cc:4,
	 extbit:1,
	 padbit:1,
	 version:2;
   u8    paytype:7,
         markbit:1;
#endif
   u16   seq_number;
   u32   timestamp;
   u32   ssrc;
   u32   csrc[RTP_HDR_MAX_CSRC];
};

#if defined(__cplusplus)
}
#endif


#endif /* __RTPDEF_H_ */
