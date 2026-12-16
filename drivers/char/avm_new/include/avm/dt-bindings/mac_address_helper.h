/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _AVM_DT_BINDINGS_MAC_ADDRESS_HELPER_H
#define _AVM_DT_BINDINGS_MAC_ADDRESS_HELPER_H

#include <avm/dt-bindings/mac_address.h>
#ifdef AVM_MAC_ADDR_USE_HARDCODED
#include <avm/dt-bindings/mac_address_hardcoded.h>
#endif

#ifndef __stringify
#define __stringify_1(x...)	#x
#define __stringify(x...)	__stringify_1(x)
#endif

#ifndef __concat
#define __concat_1(x, y...)	x ## y
#define __concat(x, y...)	__concat_1(x, y)
#endif

#ifdef AVM_MAC_ADDR_USE_HARDCODED
# define AVM_MAC_ADDR_HARDCODED(NAME) [ AVM_MAC_ADDR_HARDCODED_ ## NAME ]
#else
# define AVM_MAC_ADDR_HARDCODED(NAME) [ 00 00 00 00 00 00 ]
#endif

#define AVM_MAC_ADDR_LABEL(NAME) __concat(avm_mac_addr_, NAME)

#define AVM_MAC_ADDR_PROPERTY_TYPED(TYPE)			avm,mac-type = <AVM_MAC_ADDR_TYPE_ ## TYPE>;
#define AVM_MAC_ADDR_PROPERTY_UNTYPED(TYPE)

#define AVM_MAC_ADDR_PROPERTY_MAYBE_TYPED(IS_TYPED, TYPE)	AVM_MAC_ADDR_PROPERTY_ ## IS_TYPED (TYPE)

#define AVM_MAC_ADDR_PROPERTIES_INT(IS_TYPED, TYPE, NAME)			\
			avm,mac-name = __stringify(NAME);			\
			AVM_MAC_ADDR_PROPERTY_MAYBE_TYPED(IS_TYPED, TYPE)	\
										\
			mac-address = AVM_MAC_ADDR_HARDCODED(NAME)

#define AVM_MAC_ADDR_NODE_INT(IS_TYPED, TYPE, NAME)				\
		AVM_MAC_ADDR_LABEL(NAME): NAME {				\
			AVM_MAC_ADDR_PROPERTIES_INT(IS_TYPED, TYPE, NAME);	\
		}

#define AVM_MAC_ADDR_PROPERTIES(TYPE, NAME)	AVM_MAC_ADDR_PROPERTIES_INT(TYPED, TYPE, NAME)
#define AVM_MAC_ADDR_PROPERTIES_NOTYPE(NAME)	AVM_MAC_ADDR_PROPERTIES_INT(UNTYPED,, NAME)

#define AVM_MAC_ADDR_NODE(TYPE, NAME)		AVM_MAC_ADDR_NODE_INT(TYPED, TYPE, NAME)
#define AVM_MAC_ADDR_NODE_NOTYPE(NAME)		AVM_MAC_ADDR_NODE_INT(UNTYPED,, NAME)

#endif
