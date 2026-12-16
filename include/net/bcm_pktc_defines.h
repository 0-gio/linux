#ifndef _BCM_PKTC_DEFINES_H_
#define _BCM_PKTC_DEFINES_H_

#pragma message ( "\x1B[31m bcm_pktc_defines.h includiert\x1B[0m" )
/* kopiert aus bcmdrivers/broadcom/net/wl/shared/impl1/wl_pktc.h
 * damit man den Kernel bauen kann ohne die Sourcen des WLAN Treibers
 * zu benötigen. */

#define PKTC_TBL_UPDATE			4    /* To update pktc_tbl entry */
#define PKTC_TBL_GET_TX_MODE		7    /* To get pktc tx mode: enabled=0, disabled=1 */
#define PKTC_INVALID_CHAIN_IDX	0x3FFE
#define PKTC_WFD_IDX_BITMASK	(0xC000)
#define PKTC_WFD_IDX_BITPOS	14

#endif /* BCM_PKTC_DEFINES_H_ */
