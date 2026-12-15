#include "capi20.h"
unsigned FACILITY_CONF (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword Info
		,_cword FacilitySelector
		,_cstruct FacilityConfirmationParameter) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x80,0x81,Messagenumber,adr);
	cmsg->Info = Info;
	cmsg->FacilitySelector = FacilitySelector;
	cmsg->FacilityConfirmationParameter = FacilityConfirmationParameter;
	return CAPI_PUT_CMSG (cmsg);
	}
