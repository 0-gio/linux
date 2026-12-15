/*-------------------------------------------------------------------------------------*\
  d3n_bchannel_debug.h generated from d3n_bchannel.h by mk_debug.exe (c) AVM Berlin   Martin Pommerenke 
\*-------------------------------------------------------------------------------------*/
#ifndef _d3n_bchannel_debug_h_
#define _d3n_bchannel_debug_h_

#ifdef __cplusplus
extern "C" {
#endif /*--- #ifdef __cplusplus ---*/

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_BChannel_t_(enum BChannel_t_ Value);
#else
char *Name_BChannel_t_(enum BChannel_t_ Value) {
	return
	Value == B1Channel ? "B1Channel" : 
	Value == B2Channel ? "B2Channel" : 
	"BChannel_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_BChannelState_t_(enum D3N_BChannelState_t_ Value);
#else
char *Name_D3N_BChannelState_t_(enum D3N_BChannelState_t_ Value) {
	return
	Value == D3N_BCS_free ? "D3N_BCS_free" : 
	Value == D3N_BCS_reserved ? "D3N_BCS_reserved" : 
	Value == D3N_BCS_suspended ? "D3N_BCS_suspended" : 
	Value == D3N_BCS_in_use_setup_to_user ? "D3N_BCS_in_use_setup_to_user" : 
	Value == D3N_BCS_in_use ? "D3N_BCS_in_use" : 
	"D3N_BChannelState_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_Direction_t_(enum D3N_Direction_t_ Value);
#else
char *Name_D3N_Direction_t_(enum D3N_Direction_t_ Value) {
	return
	Value == D3N_NetworkToUser ? "D3N_NetworkToUser" : 
	Value == D3N_UserToNetwork ? "D3N_UserToNetwork" : 
	"D3N_Direction_t__unknown";
}
#endif

#ifdef __cplusplus
}
#endif /*--- #ifdef __cplusplus ---*/

#endif /*--- #ifndef _d3n_bchannel_debug_h_ ---*/
