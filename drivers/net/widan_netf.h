#ifndef __WIDAN_NETFILTER___
#define __WIDAN_NETFILTER__

#define NIPQUAD(addr) \
               ((unsigned char *)&addr)[0], \
  ((unsigned char *)&addr)[1], \
  ((unsigned char *)&addr)[2], \
  ((unsigned char *)&addr)[3]

#define MAC_FMT "%02x:%02x:%02x:%02x:%02x:%02x"
#define MAC_ARG(x) ((u8*)(x))[0],((u8*)(x))[1],((u8*)(x))[2],((u8*)(x))[3],((u8*)(x))[4],((u8*)(x))[5]

typedef struct {
    struct list_head list;
    struct sk_buff *ret_skb;
} PPA_SKB_PARAMS;


typedef struct {
    bool      ppa_dp_registered;
    PPA_NETIF *net_dev;
    int       reg_ppa_if;
    PPA_DIRECTPATH_CB callback;
} PPA_REG;
#endif
