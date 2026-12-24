#include "capi20.h"
unsigned DATA_B3_CONF (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword DataHandle
		,_cword Info) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x86,0x81,Messagenumber,adr);
	cmsg->DataHandle = DataHandle;
	cmsg->Info = Info;
	return CAPI_PUT_CMSG (cmsg);
	}
