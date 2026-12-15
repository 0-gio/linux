#ifndef VADGLOBALS_INCLUDED
#define VADGLOBALS_INCLUDED

#ifdef WIN32
	#include <assert.h>
#endif

#define LOCAL_OVERFLOW					1
#define ANNEX_A_OPTS_TESTED				1		
#define NEVER_USE_THIS					0	/* for functions which shall never be compiled*/
#define STEP_G729A						5   /* Step between position of the same pulse.              */
#define	REPLACED_BY_G729A				0	/* 0 if a function is replaced by the corresponding G.729A function*/
#define CONFLICT_WITH_TEST_VECTOR		0	/* if 1: a code is activated which does not reproduce the test vectors */
											/*  correctly*/

#define COMPILE_FOR_BOX_ONLINE			1	/* 1 for online operation, 0 for g729ftest (performance test)*/

#define PETERS_DEACTIVATE_CODER			0	/* 0 when the encoder is deactivated*/
#define	CALL_VAD_NOT_EVERY_TIME			1
#define	OMIT_COD_CNG					0	/* 0 if Cod_cng() is omitted*/
#define	COMPILE_FOR_G729FTEST       	0

#define CODER_ONLY						PETERS_DEACTIVATE_CODER	/* for functions which shall never be compiled*/


#endif /*VADGLOBALS_INCLUDED*/

