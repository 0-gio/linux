#include "capi20.h"
unsigned MANUFACTURER_CONF (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cdword ManuID
		,_cdword Class
		,_cdword Function
		,_cstruct ManuData) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0xff,0x81,Messagenumber,adr);
	cmsg->ManuID = ManuID;
	cmsg->Class = Class;
	cmsg->Function = Function;
	cmsg->ManuData = ManuData;
	return CAPI_PUT_CMSG (cmsg);
	}
