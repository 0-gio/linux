#include "capi20.h"
unsigned INFO_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword InfoNumber
		,_cstruct InfoElement) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x08,0x82,Messagenumber,adr);
	cmsg->InfoNumber = InfoNumber;
	cmsg->InfoElement = InfoElement;
	return CAPI_PUT_CMSG (cmsg);
	}
