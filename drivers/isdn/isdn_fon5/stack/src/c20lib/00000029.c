#include "capi20.h"
unsigned DATA_B3_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,void __far* Data
		,_cword DataLength
		,_cword DataHandle
		,_cword Flags
        ) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x86,0x82,Messagenumber,adr);
	cmsg->DataLength = DataLength;
	cmsg->DataHandle = DataHandle;
	cmsg->Flags = Flags;
#if defined(C_PLATFORM_64)
	cmsg->Data64 = (_cqword)Data;
	cmsg->Data = 0;
#else
	cmsg->Data = (_cdword)Data;
#endif
	return CAPI_PUT_CMSG (cmsg);
	}
