#ifndef __LPAL_DIRECTPATH
#define __LPAL_DIRECTPATH

#include <net/lpal_api.h>

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	extern int32_t(*ppa_hook_directpath_ex_register_dev_fn) (PPA_SUBIF *
								 subif,
								 PPA_NETIF *
								 dev,
							PPA_DIRECTPATH_CB
								 *
								 pDirectpathCb,
								 uint32_t
								 flags);

	extern int32_t(*ppa_hook_directpath_ex_send_fn) (PPA_SUBIF *subif,
							 PPA_BUF *buf,
							 int32_t len,
							 uint32_t flags);

	extern PPA_BUF *(*ppa_hook_directpath_alloc_skb_fn) (PPA_SUBIF *psubif,
							     int32_t len,
							     uint32_t flags);

    extern int32_t (*ppa_hook_directpath_enable_wifi_pdsp) (PPA_SUBIF *psubif,
                                 uint32_t enablePdsp);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* __LPAL_DIRECTPATH */
