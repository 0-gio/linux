#include "capi20.h"
unsigned DISCONNECT_B3_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword Reason_B3
		,_cstruct NCPI) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x84,0x82,Messagenumber,adr);
	cmsg->Reason_B3 = Reason_B3;
	cmsg->NCPI = NCPI;
	return CAPI_PUT_CMSG (cmsg);
	}
