/*
 * Netlink audio
 * - Session management and sending of audio-data via netlink-socket -
 *
 * Shared definitions between userspace and kernel.

 * Jens Braeuer, AVM GmbH, 2009
 */
#ifndef _AUDIONL_H_
#define _AUDIONL_H_

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
#if !defined(_NLAUDIO_I_H_) && !defined(_LIBNLAUDIO_H_)
#warning "You shall not include this header :-)"
#warning "use libnlaudio.h or nlaudio_i.h"
#endif

#include <linux/netlink.h>

/* should go into linux/netlink.h */
#if !defined(NETLINK_AUDIO)
#define NETLINK_AUDIO 25
#define NETLINK_AUDIO_MAXPAYLOAD 3086
#endif

/*----------------------------------------------------------------------------*\
 * Attribute type for struct nlattr-encoded payload of netlink messages
\*----------------------------------------------------------------------------*/
#define NETLINK_AUDIO_ATTR_MNGT_BASE	0x100
#define NETLINK_AUDIO_ATTR_SESSION	0x101 /* Body: struct nlaudio_session */

#define NETLINK_AUDIO_ATTR_INFO_BASE	0x200
#define NETLINK_AUDIO_ATTR_INFO_DATA	0x201 /* Body: struct nlaudio_datainfo */

#define NETLINK_AUDIO_ATTR_PCM_PARAM	0x301 /* Body: struct nlaudio_pcmparam */

#define NETLINK_AUDIO_ATTR_PAYLOAD_BASE 0x400
#define NETLINK_AUDIO_ATTR_PAYLOAD_MP3	0x401 /* Body: mp3-frame */
#define NETLINK_AUDIO_ATTR_PAYLOAD_RAW  0x402 /* Body: raw/transparent/binary-frame */


/*----------------------------------------------------------------------------*\
 * Session: Create|Delete|...
 * TODO: put session elements int struct nlattrs
\*----------------------------------------------------------------------------*/

/* nlmsg types */
#define SESSION_BASE 0x100
#define SESSION_NEW  0x101	/* Requests a new session to be created.
				 * Body: struct nlaudio_session */
#define SESSION_DEL  0x102	/* Delete session. Body: struct nlaudio_session */
#define SESSION_INFO 0x103	/* Answer to _NEW|_DEL. Body: struct nlaudio_session */

/* nlaudio_session status */
enum {
	NETLINK_AUDIO_OK = 200,
	NETLINK_AUDIO_CREATED = 201,
	NETLINK_AUDIO_BADREQUEST = 400,
	NETLINK_AUDIO_NOTACCEPTABLE = 406,
	NETLINK_AUDIO_GONE = 410,
	NETLINK_AUDIO_INTERNALERROR = 500,
};

/* nlaudio_session type */
enum {
	NETLINK_TRANSPARENT = 0xffb,
};

struct nlaudio_session {
	unsigned short nlaudio_status;	/* NETLINK_AUDIO_OK|CREATED|... */
	unsigned short nlaudio_type;	/* Session type (mp3, wav, etc)  */
	unsigned nlaudio_sid;		/* Session id. Used in nlmsghr as _sender_ pid */
};

/*
 * Requests with base SESSION are structured as followed:
 * - Session informations, wrapped in struct nlattr (type NETLINK_AUDIO_ATTR_SESSION)
 *
 * This is an example how SESSION_NEW is structured:
 *
 *   +---------------------------+
 *   |        Session            |
 *   | (struct nlaudio_session)  |
 *   | (as struct nlattr)        |
 *   +---------------------------+
 *    <---- nlattr->nla_len ---->
 *   ------------ nlmsg_len ----->
 */

/*----------------------------------------------------------------------------*\
 * Data: Sending sound-data via netlink socket
\*----------------------------------------------------------------------------*/
#define DATA_BASE 0x200

#define AUDIODATA_BASE 0x210
#define AUDIODATA_PUT  0x211	/* Write audiodata.   Body: Sequence of struct nlattr */
#define AUDIODATA_GET  0x212	/* Request audiodata. Body: Sequence of struct nlattr */

/*
 * Requests with base DATA are structured as followed:
 * - Session informations, wrapped in struct nlattr (type NETLINK_AUDIO_ATTR_SESSION)
 * - multiple attributes
 * - Payload follows also as struct nlattr (type NETLINK_AUDIO_ATTR_PAYLOAD)
 *
 * This is an example how AUDIODATA_PUT is structured:
 *
 *   +---------------------------+-----------------------------+---------------------+
 *   |        Session            |         Data Info           |   Payload	     |
 *   | (struct nlaudio_session)  | (struct nlaudio_datainfo)   |		     |
 *   | (as struct nlattr)        | (as struct nlattr)	       | (as struct nlattr)  |
 *   +---------------------------+-----------------------------+---------------------+
 *    <---- nlattr->nla_len ----> <---- nlattr->nla_len ------> <- nlattr->nla_len ->
 *   ------------ nlmsg_len -------------------------------------------------------->
 *
 * This is an example how AUDIODATA_GET is structured:
 *
 * I) Request for data, from Userspace to Kernel. MUST have NLM_F_REQUEST flag set.
 *   +---------------------------+
 *   |        Session            |
 *   | (struct nlaudio_session)  |
 *   | (as struct nlattr)        |
 *   +---------------------------+
 *    <---- nlattr->nla_len ---->
 *   ------------ nlmsg_len ----->
 *
 * II) Answer from Kernel to Userspace.
 *   +---------------------------+-----------------------------+---------------------+
 *   |        Session            |         Data Info           |   Payload	     |
 *   | (struct nlaudio_session)  | (struct nlaudio_datainfo)   |		     |
 *   | (as struct nlattr)        | (as struct nlattr)	       | (as struct nlattr)  |
 *   +---------------------------+-----------------------------+---------------------+
 *    <---- nlattr->nla_len ----> <---- nlattr->nla_len ------> <- nlattr->nla_len ->
 *   ------------ nlmsg_len -------------------------------------------------------->
 */

enum {
	NETLINK_AUDIO_DATAINFO_MP3 = 0x1,
	NETLINK_AUDIO_DATAINFO_PCM = 0x2,
};

struct nlaudio_datainfo {
	unsigned type;
	union {
		struct {
			unsigned char version;		/* 1, 2, 25 */
			unsigned char layer;		/* 1, 2, 3 */
			unsigned short bitrate;	/* 32 - 448 in Kilobits, kilo = 1000 */
			unsigned short samplerate;	/* 8000 - 48000 */
		} mp3;
		struct {
			unsigned short bitspersample;
			unsigned short samplerate;
			unsigned short channels;
		} pcm;
	};
};

/*----------------------------------------------------------------------------*\
 * Device/Drain specific stuff
\*----------------------------------------------------------------------------*/

#define PARAM_BASE 0x300
#define PARAM_PCM  0x301	/* Set PCM-Link handle */

/*
 * Requests with base PARAM are structured as followed:
 * - Session informations, wrapped in struct nlattr (type NETLINK_AUDIO_ATTR_SESSION)
 * - multiple attributes
 *
 * This is an example how PCM_PARAM is structured:
 *
 *   +---------------------------+-----------------------------+
 *   |        Session            |         Parm info           |
 *   | (struct nlaudio_session)  | (struct nlaudio_pcmparam)   |
 *   | (as struct nlattr)        | (as struct nlattr)	       |
 *   +---------------------------+-----------------------------+
 *    <---- nlattr->nla_len ----> <---- nlattr->nla_len ------>
 *   ------------ nlmsg_len ---------------------------------->
 *
 * If NLM_F_REQUEST is set, kernel will answer replay the message, but with an updated
 * slothandle-number.
 *
 */

enum {
	NLAUDIO_PCMPARAM_OP_OPEN = 1,
	NLAUDIO_PCMPARAM_OP_CLOSE = 2
};

struct nlaudio_pcmparam {
	int op;			/* 1=open, 2=close */
	unsigned long handle;
	unsigned long slothandle;	/* used by kernel only */
};

#endif /* _AUDIONL_H_ */
