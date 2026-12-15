#include "capi20.h"
unsigned CONNECT_ACTIVE_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cstruct ConnectedNumber
		,_cstruct ConnectedSubaddress
		,_cstruct LLC) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x03,0x82,Messagenumber,adr);
	cmsg->ConnectedNumber = ConnectedNumber;
	cmsg->ConnectedSubaddress = ConnectedSubaddress;
	cmsg->LLC = LLC;
	return CAPI_PUT_CMSG (cmsg);
	}
