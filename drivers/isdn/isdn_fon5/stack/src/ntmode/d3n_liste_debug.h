/*-------------------------------------------------------------------------------------*\
  d3n_liste_debug.h generated from d3n_liste.h by mk_debug.exe (c) AVM Berlin   Martin Pommerenke 
\*-------------------------------------------------------------------------------------*/
#ifndef _d3n_liste_debug_h_
#define _d3n_liste_debug_h_

#ifdef __cplusplus
extern "C" {
#endif /*--- #ifdef __cplusplus ---*/

#ifndef IMPLEMENT_DEBUG_FUNCTIONS
char *Name_LI_Position(enum LI_Position Value);
#else
char *Name_LI_Position(enum LI_Position Value) {
	return
	Value == LI_START ? "LI_START" : 
	Value == LI_END ? "LI_END" : 
	Value == LI_BEFORE ? "LI_BEFORE" : 
	Value == LI_AFTER ? "LI_AFTER" : 
	Value == LI_FIRST ? "LI_FIRST" : 
	Value == LI_LAST ? "LI_LAST" : 
	Value == LI_ACTUAL ? "LI_ACTUAL" : 
	"LI_Position_unknown";
}
#endif

#ifdef __cplusplus
}
#endif /*--- #ifdef __cplusplus ---*/

#endif /*--- #ifndef _d3n_liste_debug_h_ ---*/
