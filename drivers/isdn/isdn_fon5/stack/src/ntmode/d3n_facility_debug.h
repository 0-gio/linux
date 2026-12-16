/*-------------------------------------------------------------------------------------*\
  d3n_facility_debug.h generated from d3n_facility.h by mk_debug.exe (c) AVM Berlin   Martin Pommerenke 
\*-------------------------------------------------------------------------------------*/
#ifndef _d3n_facility_debug_h_
#define _d3n_facility_debug_h_

#ifdef __cplusplus
extern "C" {
#endif /*--- #ifdef __cplusplus ---*/

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_SupplServices_t_(enum D3N_SupplServices_t_ Value);
#else
char *Name_D3N_SupplServices_t_(enum D3N_SupplServices_t_ Value) {
	return
	Value == D3N_FAC_AOC ? "D3N_FAC_AOC" : 
	Value == D3N_FAC_3PTY ? "D3N_FAC_3PTY" : 
	Value == D3N_FAC_CCBS ? "D3N_FAC_CCBS" : 
	Value == D3N_FAC_CCNR ? "D3N_FAC_CCNR" : 
	Value == D3N_FAC_CF ? "D3N_FAC_CF" : 
	Value == D3N_FAC_ECT ? "D3N_FAC_ECT" : 
	Value == D3N_FAC_MCID ? "D3N_FAC_MCID" : 
	Value == D3N_FAC_MWI ? "D3N_FAC_MWI" : 
	Value == D3N_FAC_CNIP ? "D3N_FAC_CNIP" : 
	Value == D3N_FAC_none ? "D3N_FAC_none" : 
	Value == D3N_FAC_NumSupplServices ? "D3N_FAC_NumSupplServices" : 
	Value == D3N_FAC_unknown ? "D3N_FAC_unknown" : 
	"D3N_SupplServices_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_BasicService_t_(enum D3N_FAC_BasicService_t_ Value);
#else
char *Name_D3N_FAC_BasicService_t_(enum D3N_FAC_BasicService_t_ Value) {
	return
	Value == D3N_FAC_BS_allServices ? "D3N_FAC_BS_allServices" : 
	Value == D3N_FAC_BS_speech ? "D3N_FAC_BS_speech" : 
	Value == D3N_FAC_BS_unrestrictedDigitalInformation ? "D3N_FAC_BS_unrestrictedDigitalInformation" : 
	Value == D3N_FAC_BS_audio3k1Hz ? "D3N_FAC_BS_audio3k1Hz" : 
	Value == D3N_FAC_BS_unrestrictedDigitalInformationWithTonesAndAnnouncements ? "D3N_FAC_BS_unrestrictedDigitalInformationWithTonesAndAnnouncements" : 
	Value == D3N_FAC_BS_multirate ? "D3N_FAC_BS_multirate" : 
	Value == D3N_FAC_BS_telephony3k1Hz ? "D3N_FAC_BS_telephony3k1Hz" : 
	Value == D3N_FAC_BS_teletex ? "D3N_FAC_BS_teletex" : 
	Value == D3N_FAC_BS_telefaxGroup4Class1 ? "D3N_FAC_BS_telefaxGroup4Class1" : 
	Value == D3N_FAC_BS_videotexSyntaxBased ? "D3N_FAC_BS_videotexSyntaxBased" : 
	Value == D3N_FAC_BS_videotelephony ? "D3N_FAC_BS_videotelephony" : 
	Value == D3N_FAC_BS_telefaxGroup2And3 ? "D3N_FAC_BS_telefaxGroup2And3" : 
	Value == D3N_FAC_BS_telephony7kHz ? "D3N_FAC_BS_telephony7kHz" : 
	Value == D3N_FAC_BS_euroFileTransfer ? "D3N_FAC_BS_euroFileTransfer" : 
	Value == D3N_FAC_BS_fileTransferAndAccessManagement ? "D3N_FAC_BS_fileTransferAndAccessManagement" : 
	Value == D3N_FAC_BS_videoconference ? "D3N_FAC_BS_videoconference" : 
	Value == D3N_FAC_BS_audioGraphicConference ? "D3N_FAC_BS_audioGraphicConference" : 
	"D3N_FAC_BasicService_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_GenerallyApplicableErrors_t_(enum D3N_FAC_GenerallyApplicableErrors_t_ Value);
#else
char *Name_D3N_FAC_GenerallyApplicableErrors_t_(enum D3N_FAC_GenerallyApplicableErrors_t_ Value) {
	return
	Value == D3N_FAC_notSubscribed ? "D3N_FAC_notSubscribed" : 
	Value == D3N_FAC_notAvailable ? "D3N_FAC_notAvailable" : 
	Value == D3N_FAC_notImplemented ? "D3N_FAC_notImplemented" : 
	Value == D3N_FAC_invalidServedUserNr ? "D3N_FAC_invalidServedUserNr" : 
	Value == D3N_FAC_invalidCallState ? "D3N_FAC_invalidCallState" : 
	Value == D3N_FAC_basicServiceNotProvided ? "D3N_FAC_basicServiceNotProvided" : 
	Value == D3N_FAC_notIncomingCall ? "D3N_FAC_notIncomingCall" : 
	Value == D3N_FAC_supplementaryServiceInteractionNotAllowed ? "D3N_FAC_supplementaryServiceInteractionNotAllowed" : 
	Value == D3N_FAC_resourceUnavailable ? "D3N_FAC_resourceUnavailable" : 
	"D3N_FAC_GenerallyApplicableErrors_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_ComponentType_t_(enum D3N_FAC_ComponentType_t_ Value);
#else
char *Name_D3N_FAC_ComponentType_t_(enum D3N_FAC_ComponentType_t_ Value) {
	return
	Value == D3N_FAC_InvokeComponent ? "D3N_FAC_InvokeComponent" : 
	Value == D3N_FAC_ReturnResultComponent ? "D3N_FAC_ReturnResultComponent" : 
	Value == D3N_FAC_ReturnErrorComponent ? "D3N_FAC_ReturnErrorComponent" : 
	Value == D3N_FAC_RejectComponent ? "D3N_FAC_RejectComponent" : 
	"D3N_FAC_ComponentType_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_ProblemType_t_(enum D3N_FAC_ProblemType_t_ Value);
#else
char *Name_D3N_FAC_ProblemType_t_(enum D3N_FAC_ProblemType_t_ Value) {
	return
	Value == D3N_FAC_GeneralProblem ? "D3N_FAC_GeneralProblem" : 
	Value == D3N_FAC_InvokeProblem ? "D3N_FAC_InvokeProblem" : 
	Value == D3N_FAC_ReturnResultProblem ? "D3N_FAC_ReturnResultProblem" : 
	Value == D3N_FAC_ReturnErrorProblem ? "D3N_FAC_ReturnErrorProblem" : 
	"D3N_FAC_ProblemType_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_GeneralProblem_t_(enum D3N_FAC_GeneralProblem_t_ Value);
#else
char *Name_D3N_FAC_GeneralProblem_t_(enum D3N_FAC_GeneralProblem_t_ Value) {
	return
	Value == D3N_FAC_unrecognizedComponent ? "D3N_FAC_unrecognizedComponent" : 
	Value == D3N_FAC_mistypedComponent ? "D3N_FAC_mistypedComponent" : 
	Value == D3N_FAC_badlyStructuredComponent ? "D3N_FAC_badlyStructuredComponent" : 
	"D3N_FAC_GeneralProblem_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_InvokeProblem_t_(enum D3N_FAC_InvokeProblem_t_ Value);
#else
char *Name_D3N_FAC_InvokeProblem_t_(enum D3N_FAC_InvokeProblem_t_ Value) {
	return
	Value == D3N_FAC_duplicateInvocation ? "D3N_FAC_duplicateInvocation" : 
	Value == D3N_FAC_unrecognizedOperation ? "D3N_FAC_unrecognizedOperation" : 
	Value == D3N_FAC_mistypedArgument ? "D3N_FAC_mistypedArgument" : 
	Value == D3N_FAC_resourceLimitation ? "D3N_FAC_resourceLimitation" : 
	Value == D3N_FAC_initiatorReleasing ? "D3N_FAC_initiatorReleasing" : 
	Value == D3N_FAC_unrecognizedLinkedID ? "D3N_FAC_unrecognizedLinkedID" : 
	Value == D3N_FAC_linkedResponseUnexpected ? "D3N_FAC_linkedResponseUnexpected" : 
	Value == D3N_FAC_unexpectedChildOperation ? "D3N_FAC_unexpectedChildOperation" : 
	"D3N_FAC_InvokeProblem_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_ReturnResultProblem_t_(enum D3N_FAC_ReturnResultProblem_t_ Value);
#else
char *Name_D3N_FAC_ReturnResultProblem_t_(enum D3N_FAC_ReturnResultProblem_t_ Value) {
	return
	Value == D3N_FAC_unrecognizedInvocation ? "D3N_FAC_unrecognizedInvocation" : 
	Value == D3N_FAC_resultResponseUnexpected ? "D3N_FAC_resultResponseUnexpected" : 
	Value == D3N_FAC_mistypedResult ? "D3N_FAC_mistypedResult" : 
	"D3N_FAC_ReturnResultProblem_t__unknown";
}
#endif

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_FAC_ReturnErrorProblem_t_(enum D3N_FAC_ReturnErrorProblem_t_ Value);
#else
char *Name_D3N_FAC_ReturnErrorProblem_t_(enum D3N_FAC_ReturnErrorProblem_t_ Value) {
	return
	Value == D3N_FAC_unrecognizedInvocation_ ? "D3N_FAC_unrecognizedInvocation_" : 
	Value == D3N_FAC_errorResponseUnexpected ? "D3N_FAC_errorResponseUnexpected" : 
	Value == D3N_FAC_unrecognizedError ? "D3N_FAC_unrecognizedError" : 
	Value == D3N_FAC_unexpectedError ? "D3N_FAC_unexpectedError" : 
	Value == D3N_FAC_mistypedParameter ? "D3N_FAC_mistypedParameter" : 
	"D3N_FAC_ReturnErrorProblem_t__unknown";
}
#endif

#ifdef __cplusplus
}
#endif /*--- #ifdef __cplusplus ---*/

#endif /*--- #ifndef _d3n_facility_debug_h_ ---*/
