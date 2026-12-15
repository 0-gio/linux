#ifndef __XDSL_CTRL_NFBI_H__
#define __XDSL_CTRL_NFBI_H__
#include "../xdsl_ctrl.h"

typedef struct {
        unsigned char data[sizeof(ctrl_pkt_t)];
} nfbi_dsl_ctrl_set_buf_t;

typedef struct {
        unsigned char data[sizeof(ctrl_pkt_t)];
} nfbi_dsl_ctrl_get_buf_t;



#if defined(CONFIG_RTL867X_NFBI_MASTER)
extern int nfbi_setup(void);
extern int nfbi_set(unsigned char devnum, ctrl_pkt_t *ctrlp, int buflen, unsigned char sleep);
extern int nfbi_get(unsigned char devnum, ctrl_pkt_t *ctrlp, unsigned int buflen, char* retbuf, unsigned char sleep);
extern int xdsl_ctrl_nfbi_setup(void);
extern int xdsl_ctrl_nfbi_set(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern int xdsl_ctrl_nfbi_get(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern ctrl_pkt_t *get_ctrl_pkt_by_nfbi(void *data);
extern void change_ctrl_buf2_ownbit(int own);
extern int nfbi_return_slave(unsigned char devnum, char *buf, int buflen, unsigned char sleep);
#endif


#if defined(CONFIG_RTL867X_NFBI_SLAVE)
extern int nfbi_setup(void);
extern int nfbi_return(ctrl_pkt_t *ctrlp, int buflen);
extern ctrl_pkt_t *get_ctrl_pkt_by_nfbi(void *data);
extern int xdsl_ctrl_nfbi_setup(void);
extern int xdsl_ctrl_nfbi_set(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern int xdsl_ctrl_nfbi_free(void *data);
extern int return_data_by_nfbi(ctrl_pkt_t *ctrlp);
extern void change_ctrl_buf_ownbit(int own);
extern int nfbi_set_master(ctrl_pkt_t *ctrlp, int buflen, unsigned char sleep);
extern int nfbi_get_master(ctrl_pkt_t *ctrlp, int buflen, char *retbuf, unsigned char sleep);
extern int nfbi_set_master_extern(ctrl_pkt_t *ctrlp, unsigned char sleep);
extern int nfbi_get_master_extern(ctrl_pkt_t *ctrlp, unsigned char sleep);
#endif

extern void xdsl_ctrl_nfbi_ret(char type);
#endif
