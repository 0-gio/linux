#include <linux/delay.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include "../xdsl_ctrl.h"
#include "xdsl_ctrl_nfbi.h"

//
#define OWNBYMASTER		1
#define OWNBYSLAVE		0


spinlock_t data_lock;

extern uint8   dslcmd_rxbuf[ DSL_MAX_BUF_SIZE ];

#if defined(CONFIG_RTL867X_NFBI_MASTER)
int xdsl_ctrl_nfbi_get(ctrl_pkt_t *ctrlp, unsigned char sleep)
{
	int ret = 0;

	ret = nfbi_get(ctrlp->devnum, ctrlp, sizeof(ctrl_pkt_t) - DSL_RXBUF_MAX_SIZE, dslcmd_rxbuf, sleep); 

	return ret;
}

int xdsl_ctrl_nfbi_set(ctrl_pkt_t *ctrlp, unsigned char sleep)
{
	nfbi_set((unsigned char)ctrlp->devnum, ctrlp, sizeof(ctrl_pkt_t) - DSL_RXBUF_MAX_SIZE, sleep);
	return 0;
}

int xdsl_ctrl_nfbi_return_slave(ctrl_pkt_t *ctrlp, unsigned char sleep)
{
	nfbi_return_slave(1, (char*)ctrlp, sizeof(ctrl_pkt_t), sleep);

	return 0;
}

#endif

#if defined(CONFIG_RTL867X_NFBI_SLAVE)
int return_data_by_nfbi(ctrl_pkt_t *ctrlp)
{
	nfbi_return((char*)ctrlp,sizeof(ctrl_pkt_t));

	return 0;
}

int xdsl_ctrl_nfbi_free(void *data)
{
	return 0;
}

int nfbi_set_master_extern(ctrl_pkt_t *ctrlp, unsigned char sleep)
{
	//ERB data is stored in rxbuf, so we need to transmit the whole ctrlp
	if (ctrlp->protocol == XDSL_ERB_SET) {
		nfbi_set_master(ctrlp, sizeof(ctrl_pkt_t), sleep);
	}	
	else
		nfbi_set_master(ctrlp, sizeof(ctrl_pkt_t) - DSL_RXBUF_MAX_SIZE, sleep);
	
	return 0;
}

int  nfbi_get_master_extern(ctrl_pkt_t *ctrlp, unsigned char sleep)
{
	int ret=0;
	ret = nfbi_get_master(ctrlp, sizeof(ctrl_pkt_t) - DSL_RXBUF_MAX_SIZE, dslcmd_rxbuf, sleep); 
	return ret;
}
#endif

void xdsl_ctrl_nfbi_ret(char type)
{
	if (type == XDSL_CMD_SET || type == XDSL_CMD_GET || type == XDSL_ERB_SET || type == PTM_CMD_SET || type == PTM_CMD_GET){
		#if defined(CONFIG_RTL867X_NFBI_MASTER)
		change_ctrl_buf2_ownbit(OWNBYSLAVE);
		#endif

		#if defined(CONFIG_RTL867X_NFBI_SLAVE)
		change_ctrl_buf_ownbit(OWNBYMASTER);
		#endif
	} 
	else if (type == SLAVE_XDSL_UP || type == SLAVE_XDSL_DOWN || type == SLAVE_RX_FIFO_FULL || type == SLAVE_RX_FIFO_CHECK){
		
	} else {
		printk("[%s] Invalid type!!\n", __func__);
	}
}



int xdsl_ctrl_nfbi_recv(void* buf, int len)
{
	extern void xdsl_ctrl_receive( void *recv_pkt, unsigned long size);
	xdsl_ctrl_receive(buf, len);
	return 0;
}

ctrl_pkt_t *get_ctrl_pkt_by_nfbi(void *data)
{
	ctrl_pkt_t *ctrlp;
	char *tmp;
	tmp= (char*)(data);
	ctrlp = (ctrl_pkt_t*)(tmp);

	return ctrlp;
}

int xdsl_ctrl_nfbi_setup(void)
{
	extern int (*xdsl_ctrl_nfbi_recv_hook)(volatile void*, int);

	nfbi_setup();

	xdsl_ctrl_nfbi_recv_hook = xdsl_ctrl_nfbi_recv;

	return 0 ;
}

