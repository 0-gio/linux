#include "capi20.h"
unsigned DISCONNECT_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword Reason) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x04,0x82,Messagenumber,adr);
	cmsg->Reason = Reason;
	return CAPI_PUT_CMSG (cmsg);
	}
