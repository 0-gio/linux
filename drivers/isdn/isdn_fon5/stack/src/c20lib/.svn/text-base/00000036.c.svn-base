#include "capi20.h"
unsigned ALERT_CONF (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword Info) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x01,0x81,Messagenumber,adr);
	cmsg->Info = Info;
	return CAPI_PUT_CMSG (cmsg);
	}
