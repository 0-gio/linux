/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#undef __mips_dsp
#undef __armv6_dsp
#define G722_UNOPTIMIZED_REFERENCE
#include "basop.h"
#include "basopG722.h"

#include "basopfunc.h"
#define ACTUAL  ref
#include "basoptest.h"

