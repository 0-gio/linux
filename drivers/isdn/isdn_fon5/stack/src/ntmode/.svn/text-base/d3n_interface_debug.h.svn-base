/*-------------------------------------------------------------------------------------*\
  d3n_interface_debug.h generated from d3n_interface.h by mk_debug.exe (c) AVM Berlin   Martin Pommerenke 
\*-------------------------------------------------------------------------------------*/
#ifndef _d3n_interface_debug_h_
#define _d3n_interface_debug_h_

#ifdef __cplusplus
extern "C" {
#endif /*--- #ifdef __cplusplus ---*/

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_Error_(enum D3N_Error_ Value);
#else
char *Name_D3N_Error_(enum D3N_Error_ Value) {
	return
	Value == D3NERR_ok ? "D3NERR_ok" : 
	Value == D3NERR_call_has_been_released ? "D3NERR_call_has_been_released" : 
	Value == D3NERR_init_error ? "D3NERR_init_error" : 
	Value == D3NERR_facility_error ? "D3NERR_facility_error" : 
	Value == D3NERR_unhandled_state ? "D3NERR_unhandled_state" : 
	Value == D3NERR_unhandled_event ? "D3NERR_unhandled_event" : 
	Value == D3NERR_unknown_call_reference ? "D3NERR_unknown_call_reference" : 
	Value == D3NERR_unknown_info_element_coding ? "D3NERR_unknown_info_element_coding" : 
	Value == D3NERR_alloc_error ? "D3NERR_alloc_error" : 
	Value == D3NERR_dl_send_error ? "D3NERR_dl_send_error" : 
	Value == D3NERR_internal_error ? "D3NERR_internal_error" : 
	"D3N_Error__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_ProgressDescription_t_(enum ProgressDescription_t_ Value);
#else
char *Name_ProgressDescription_t_(enum ProgressDescription_t_ Value) {
	return
	Value == D3_PD_CALL_IS_NOT_END_TO_END_ISDN ? "D3_PD_CALL_IS_NOT_END_TO_END_ISDN" : 
	Value == D3_PD_DESTINATION_ADDRESS_IS_NON_ISDN ? "D3_PD_DESTINATION_ADDRESS_IS_NON_ISDN" : 
	Value == D3_PD_ORIGINATION_ADDRESS_IS_NON_ISDN ? "D3_PD_ORIGINATION_ADDRESS_IS_NON_ISDN" : 
	Value == D3_PD_CALL_HAS_RETURNED_TO_THE_ISDN ? "D3_PD_CALL_HAS_RETURNED_TO_THE_ISDN" : 
	Value == D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE ? "D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE" : 
	"ProgressDescription_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_NotificationIndicator_t_(enum NotificationIndicator_t_ Value);
#else
char *Name_NotificationIndicator_t_(enum NotificationIndicator_t_ Value) {
	return
	Value == D3_NI_USER_SUSPENDED ? "D3_NI_USER_SUSPENDED" : 
	Value == D3_NI_USER_RESUMED ? "D3_NI_USER_RESUMED" : 
	Value == D3_NI_BEARER_SERVICE_CHANGE ? "D3_NI_BEARER_SERVICE_CHANGE" : 
	Value == D3_NI_REMOTE_HOLD ? "D3_NI_REMOTE_HOLD" : 
	Value == D3_NI_REMOTE_RETRIEVAL ? "D3_NI_REMOTE_RETRIEVAL" : 
	"NotificationIndicator_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_TIMER_t_(enum D3N_TIMER_t_ Value);
#else
char *Name_D3N_TIMER_t_(enum D3N_TIMER_t_ Value) {
	return
	Value == T301 ? "T301" : 
	Value == T302 ? "T302" : 
	Value == T303 ? "T303" : 
	Value == T304 ? "T304" : 
	Value == T305 ? "T305" : 
	Value == T306 ? "T306" : 
	Value == T307 ? "T307" : 
	Value == T308 ? "T308" : 
	Value == T309 ? "T309" : 
	Value == T310 ? "T310" : 
	Value == T312 ? "T312" : 
	Value == TSupplService ? "TSupplService" : 
	Value == TCallForwarding ? "TCallForwarding" : 
	Value == D3N_MAX_TIMER ? "D3N_MAX_TIMER" : 
	Value == AnyTimer ? "AnyTimer" : 
	"D3N_TIMER_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_MessageIndex_t_(enum MessageIndex_t_ Value);
#else
char *Name_MessageIndex_t_(enum MessageIndex_t_ Value) {
	return
	Value == D3N_MSG_ALERTING ? "D3N_MSG_ALERTING" : 
	Value == D3N_MSG_CALL_PROCEEDING ? "D3N_MSG_CALL_PROCEEDING" : 
	Value == D3N_MSG_CONNECT ? "D3N_MSG_CONNECT" : 
	Value == D3N_MSG_CONNECT_ACKNOWLEDGE ? "D3N_MSG_CONNECT_ACKNOWLEDGE" : 
	Value == D3N_MSG_DISCONNECT ? "D3N_MSG_DISCONNECT" : 
	Value == D3N_MSG_FACILITY ? "D3N_MSG_FACILITY" : 
	Value == D3N_MSG_HOLD ? "D3N_MSG_HOLD" : 
	Value == D3N_MSG_HOLD_ACKNOWLEDGE ? "D3N_MSG_HOLD_ACKNOWLEDGE" : 
	Value == D3N_MSG_HOLD_REJECT ? "D3N_MSG_HOLD_REJECT" : 
	Value == D3N_MSG_INFORMATION ? "D3N_MSG_INFORMATION" : 
	Value == D3N_MSG_NOTIFY ? "D3N_MSG_NOTIFY" : 
	Value == D3N_MSG_PROGRESS ? "D3N_MSG_PROGRESS" : 
	Value == D3N_MSG_RELEASE ? "D3N_MSG_RELEASE" : 
	Value == D3N_MSG_RELEASE_COMPLETE ? "D3N_MSG_RELEASE_COMPLETE" : 
	Value == D3N_MSG_RESTART ? "D3N_MSG_RESTART" : 
	Value == D3N_MSG_RESTART_ACKNOWLEDGE ? "D3N_MSG_RESTART_ACKNOWLEDGE" : 
	Value == D3N_MSG_RESUME ? "D3N_MSG_RESUME" : 
	Value == D3N_MSG_RESUME_ACKNOWLEDGE ? "D3N_MSG_RESUME_ACKNOWLEDGE" : 
	Value == D3N_MSG_RESUME_REJECT ? "D3N_MSG_RESUME_REJECT" : 
	Value == D3N_MSG_RETRIEVE ? "D3N_MSG_RETRIEVE" : 
	Value == D3N_MSG_RETRIEVE_ACKNOWLEDGE ? "D3N_MSG_RETRIEVE_ACKNOWLEDGE" : 
	Value == D3N_MSG_RETRIEVE_REJECT ? "D3N_MSG_RETRIEVE_REJECT" : 
	Value == D3N_MSG_SETUP ? "D3N_MSG_SETUP" : 
	Value == D3N_MSG_SETUP_ACKNOWLEDGE ? "D3N_MSG_SETUP_ACKNOWLEDGE" : 
	Value == D3N_MSG_STATUS ? "D3N_MSG_STATUS" : 
	Value == D3N_MSG_STATUS_ENQUIRY ? "D3N_MSG_STATUS_ENQUIRY" : 
	Value == D3N_MSG_SUSPEND ? "D3N_MSG_SUSPEND" : 
	Value == D3N_MSG_SUSPEND_ACKNOWLEDGE ? "D3N_MSG_SUSPEND_ACKNOWLEDGE" : 
	Value == D3N_MSG_SUSPEND_REJECT ? "D3N_MSG_SUSPEND_REJECT" : 
	Value == D3N_MSG_USER_INFORMATION ? "D3N_MSG_USER_INFORMATION" : 
	Value == D3N_MSG_ANZAHL ? "D3N_MSG_ANZAHL" : 
	Value == D3N_MSG_UNKNOWN ? "D3N_MSG_UNKNOWN" : 
	Value == D3N_MSG_CONGESTION_CONTROL ? "D3N_MSG_CONGESTION_CONTROL" : 
	Value == D3N_MSG_REGISTER ? "D3N_MSG_REGISTER" : 
	Value == D3N_MSG_SEGMENT ? "D3N_MSG_SEGMENT" : 
	"MessageIndex_t__unknown";
}
#endif

#ifdef __cplusplus
}
#endif /*--- #ifdef __cplusplus ---*/

#endif /*--- #ifndef _d3n_interface_debug_h_ ---*/
