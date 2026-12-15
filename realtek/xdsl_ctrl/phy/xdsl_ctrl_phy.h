#ifndef __XDSL_CTRL_PHY_H__
#define __XDSL_CTRL_PHY_H__
#include "../xdsl_ctrl.h"


extern int xdsl_ctrl_phy_set(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern int xdsl_ctrl_phy_get(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern ctrl_pkt_t *get_ctrl_pkt_by_phy(void *data);
extern int xdsl_ctrl_phy_free(void *data);
extern struct sk_buff* alloc_ctrl_phy_packet(ctrl_pkt_t *ctrlp);
extern int xdsl_ctrl_phy_setup(void);
#endif
