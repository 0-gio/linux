#include "capi20.h"
unsigned FACILITY_IND (_cmsg __far *cmsg, _cword ApplId, _cword Messagenumber
		,_cdword adr
		,_cword FacilitySelector
		,_cstruct FacilityIndicationParameter) {
	CAPI_CMSG_HEADER (cmsg,ApplId,0x80,0x82,Messagenumber,adr);
	cmsg->FacilitySelector = FacilitySelector;
	cmsg->FacilityIndicationParameter = FacilityIndicationParameter;
	return CAPI_PUT_CMSG (cmsg);
	}
