#ifndef _TARGET_H_
#define _TARGET_H_

#include "env.h"
#if defined(CONFIG_MIPS_AR7)
#include "xmac.h"
#include "ar7.h"
#elif defined(CONFIG_MIPS_UR8)
#include "xmac.h"
#include "ur8.h"
#elif defined(CONFIG_MIPS_IKANOS)
#include "xmac.h"
#include "ikanos.h"
#elif defined(CONFIG_MIPS_AR9)
#include "ar9_mac.h"
#include "ar9.h"
#elif defined(CONFIG_MIPS_AR7242)
#include "virian_mac.h"
#include "virian.h"
#elif defined(CONFIG_MIPS_AR9344)
#include "virian_mac.h"
#include "wasp.h"
#elif defined(CONFIG_MIPS_VR9)
#include "vr9_mac.h"
#include "vr9.h"
#elif defined(ARM926)
#include "xmac.h"
#include "arm926.h"
#elif defined(ARM946e)
#include "arm946e.h"
#include "asm/hardware.h"
#elif defined(ARM1176)
#include "xmac.h"
#include "arm1176.h"
#endif

#endif
