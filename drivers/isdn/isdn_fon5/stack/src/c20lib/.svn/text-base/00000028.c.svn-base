#include "capi20.h"
unsigned CONNECT_B3_T90_ACTIVE_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cstruct NCPI) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x88,0x82,Messagenumber,adr);
	cmsg->NCPI = NCPI;
	return CAPI_PUT_CMSG (cmsg);
	}
