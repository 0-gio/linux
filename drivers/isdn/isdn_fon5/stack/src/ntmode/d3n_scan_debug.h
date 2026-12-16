/*-------------------------------------------------------------------------------------*\
  d3n_scan_debug.h generated from d3n_scan.h by mk_debug.exe (c) AVM Berlin   Martin Pommerenke 
\*-------------------------------------------------------------------------------------*/
#ifndef _d3n_scan_debug_h_
#define _d3n_scan_debug_h_

#ifdef __cplusplus
extern "C" {
#endif /*--- #ifdef __cplusplus ---*/

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_D3N_ScanResult_t_(enum D3N_ScanResult_t_ Value);
#else
char *Name_D3N_ScanResult_t_(enum D3N_ScanResult_t_ Value) {
	return
	Value == D3N_SCAN_OK ? "D3N_SCAN_OK" : 
	Value == D3N_SCAN_IGNORE_MSG ? "D3N_SCAN_IGNORE_MSG" : 
	Value == D3N_SCAN_UNKNOWN_MSG ? "D3N_SCAN_UNKNOWN_MSG" : 
	Value == D3N_SCAN_UNKNOWN_ELEMENT ? "D3N_SCAN_UNKNOWN_ELEMENT" : 
	Value == D3N_SCAN_INVALID_ELEMENT ? "D3N_SCAN_INVALID_ELEMENT" : 
	Value == D3N_SCAN_INVALID_MANDATORY_ELEMENT ? "D3N_SCAN_INVALID_MANDATORY_ELEMENT" : 
	Value == D3N_SCAN_MISSING_MANDATORY_ELEMENT ? "D3N_SCAN_MISSING_MANDATORY_ELEMENT" : 
	"D3N_ScanResult_t__unknown";
}
#endif

#ifdef __cplusplus
}
#endif /*--- #ifdef __cplusplus ---*/

#endif /*--- #ifndef _d3n_scan_debug_h_ ---*/
