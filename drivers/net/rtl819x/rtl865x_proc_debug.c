/*
* Copyright c                  Realtek Semiconductor Corporation, 2008  
* All rights reserved.                                                    
* 
* Program : just for driver debug
* Abstract :                                                           
* Author : Hyking Liu (Hyking_liu@realsil.com.tw)               
* -------------------------------------------------------
*/
#include <net/rtl/rtl_types.h>
#include <net/rtl/rtl_glue.h>
#include "rtl865x_proc_debug.h"
#include <linux/kernel.h>
#include <linux/delay.h>

#include <net/rtl/rtl865x_netif.h>
#if defined(CONFIG_RTL8676) || defined(CONFIG_RTL8676S) || !defined(CONFIG_RTL_IVL_SUPPORT)
#include <net/rtl/rtl865x_fdb_api.h>
#endif
#include "common/rtl865x_netif_local.h"
#include "common/rtl865x_eventMgr.h"
#include "common/rtl_utils.h"

#include "l2Driver/rtl865x_fdb.h"

#ifdef CONFIG_RTL_LAYERED_DRIVER_L3
#include <net/rtl/rtl865x_ppp.h>
#include "l3Driver/rtl865x_ppp_local.h"
#include "l3Driver/rtl865x_route.h"
#include "l3Driver/rtl865x_nexthop.h"
#include <net/rtl/rtl865x_arp_api.h>
#endif
#include "testModel/testModel.h"



#include "AsicDriver/rtl865x_asicBasic.h"
#include "AsicDriver/rtl865x_asicCom.h"
#include "AsicDriver/rtl865x_asicL2.h"	
#ifdef CONFIG_RTL_LAYERED_ASIC_DRIVER_L3
#include "AsicDriver/rtl865x_asicL3.h"
#endif
#if defined(CONFIG_RTL_LAYERED_ASIC_DRIVER_L4)
#include "AsicDriver/rtl865x_asicL4.h"
#endif

#include "AsicDriver/rtl865xc_asicregs.h"
#include "AsicDriver/rtl865xC_hs.h"
#if defined (CONFIG_RTL_IGMP_SNOOPING)
#include <net/rtl/rtl865x_igmpsnooping.h>
#endif

#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
#include <net/rtl/rtl865x_outputQueue.h>
#endif



#include "rtl865xc_swNic.h"
#if defined(CONFIG_RTL_ETH_PRIV_SKB_DEBUG)
#include <linux/netdevice.h>
#include <linux/inetdevice.h>
#include <linux/if.h>
#include <net/rtl/rtl_nic.h>
#endif

#ifdef CONFIG_RTL_8367B
#include "../rtl8367b/port.h"
#endif

#if defined(CONFIG_RTL_SWITCH_NEW_DESCRIPTOR)
#include "rtl819x_swNic.h"
#endif

int RTL_DEBUG_LEVEL=0;
#if !defined(CONFIG_XDSL_NEW_HWNAT_DRIVER) //we have same var 
char mt_watch_tmp[];
#endif

struct proc_dir_entry *rtl865x_proc_dir=NULL;

static uint32 queue_bandwidth_record_portmask = 0;

#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
int32 rtl_dumpSwMulticastInfo(void);
#endif

/* //move to net/bridge/br.c
#if defined (CONFIG_RTL_IGMP_SNOOPING) 
static struct proc_dir_entry *igmp_entry;
#endif
*/
#define	PROC_READ_RETURN_VALUE		0

extern int32 rtl865x_sw_napt_proc_read( char *page, char **start, off_t off, int count, int *eof, void *data );
extern int32  rtl865x_sw_napt_proc_write( struct file *filp, const char *buff,unsigned long len, void *data );


#ifdef CONFIG_RTL_LAYERED_DRIVER
#ifdef CONFIG_RTL_LAYERED_DRIVER_L2
extern int32 rtl865x_sw_l2_proc_read(struct seq_file *s, void *v);
extern int32 rtl865x_sw_l2_proc_write( struct file *filp, const char *buff,unsigned long len, void *data );
#endif
#endif

#ifdef CONFIG_RTL865X_ROMEPERF
static struct proc_dir_entry *perf_dump;
extern int32 rtl865x_perf_proc_read( char *page, char **start, off_t off, int count, int *eof, void *data );
extern int32 rtl865x_perf_proc_write(struct file *file, const char *buffer, unsigned long count, void *data);
#endif

int RTL_DUMP_RXRING_MASK = 0xff;
int RTL_DUMP_TXRING_MASK = 0xff;

#if 0
int vlan_show(void)
{
		int i, j;
		
		for ( i = 0; i < RTL865XC_VLAN_NUMBER; i++ )
		{
			rtl865x_tblAsicDrv_vlanParam_t vlan;

			if ( rtl8651_getAsicVlan( i, &vlan ) == FAILED )
				continue;
			
			printk("  VID[%d] ", i);
			printk("\n\tmember ports:");

			for( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if ( vlan.memberPortMask & ( 1 << j ) )
					printk( "%d ", j);
			}

			printk("\n\tUntag member ports:"); 			

			for( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if( vlan.untagPortMask & ( 1 << j ) )
					printk("%d ", j);
			}

			printk("\n\tFID:\t%d\n",vlan.fid);
		}

		return SUCCESS;

}
#endif

int rtl_net_aton(const char *cp, unsigned int *ipaddr)
{
	unsigned int addr;
	int value;
	int part;

	addr = 0;
	for (part = 1; part <= 4; part++) {

		if (!isdigit(*cp))
			return 0;

		value = 0;
		while (isdigit(*cp)) {
		value *= 10;
		value += *cp++ - '0';
		if (value > 255)
			return 0;
		}

		if (part < 4) {
			if (*cp++ != '.')
				return 0;
		} else {
			char c = *cp++;
			if (c != '\0' && !isspace(c))
			return 0;
		}

		addr <<= 8;
		addr |= value;
	}

	if (ipaddr) {
		*ipaddr = htonl(addr);
	}

	return 1;
}
#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
static int32 strToMac(uint8 *pMac, int8 *pStr)
{
        int8 *ptr;
        uint32 k;

        assert (pMac != NULL);
        assert (pStr != NULL);

        bzero(pMac, sizeof(ether_addr_t));
        ptr = pStr;

        for ( k = 0 ; *ptr ; ptr ++ )
        {
                if (*ptr == ' ')
                {
                } else if ( (*ptr == ':') || (*ptr == '-') )
                {
                        k ++;
                } else if ( ('0' <= *ptr) && (*ptr <= '9') )
                {
                        pMac[k] = (pMac[k]<<4) + (*ptr-'0');
                } else if ( ('a' <= *ptr) && (*ptr <= 'f') )
                {
                        pMac[k] = (pMac[k]<<4) + (*ptr-'a'+10);
                } else if( ('A' <= *ptr) && (*ptr <= 'F') )
                {
                        pMac[k] = (pMac[k]<<4) + (*ptr-'A'+10);
                } else
                {
                        break;
                }
        }

        if (k != 5)
        {
                return -1;
        }

        return 0;
}
#endif
//static int32 vlan_read( char *page, char **start, off_t off, int count, int *eof, void *data )
static int32 vlan_single_show(struct seq_file *s, void *v)

{
	seq_printf(s,"%s\n", "ASIC VLAN Table:");

	{
		int i, j;
		
		for ( i = 0; i < RTL865XC_VLAN_NUMBER; i++ )
		{
			rtl865x_tblAsicDrv_vlanParam_t vlan;

#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
			if ( rtl8651_getAsicVlan( i, &vlan ) == FAILED )
				continue;
			
			seq_printf(s, "  VID[%d] ", i);
#else
			rtl865xc_tblAsic_vlanTable_t entry;
			_rtl8651_readAsicEntry(TYPE_VLAN_TABLE, i, &entry);
			if ((entry.extMemberPort | entry.memberPort) == 0)
				continue;
			vlan.memberPortMask = (entry.extMemberPort<<RTL8651_PORT_NUMBER) | entry.memberPort;
			vlan.untagPortMask = (entry.extEgressUntag<<RTL8651_PORT_NUMBER) |entry.egressUntag;
			vlan.fid = entry.fid;
			seq_printf(s, "  VID[%d] ", entry.vid);
#endif
			seq_printf(s, "\n\tmember ports:");

			for( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if ( vlan.memberPortMask & ( 1 << j ) )
					seq_printf(s,"%d ", j);
			}

			seq_printf(s,"\n\tUntag member ports:");				

			for( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if( vlan.untagPortMask & ( 1 << j ) )
					seq_printf(s,"%d ", j);
			}

			seq_printf(s,"\n\tFID:\t%d\n",vlan.fid);
		}

	}	

	return 0;
}

#if defined(CONFIG_RTL_DYNAMIC_IRAM_MAPPING_FOR_WAPI)
extern int switch_iram(uint32 addr);
#endif

int vlan_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, vlan_single_show, NULL));
}



struct file_operations vlan_single_seq_file_operations = {
        .open           = vlan_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


#ifdef CONFIG_RTL_LAYERED_ASIC_DRIVER
#define RTL8651_ACLTBL_DROP_ALL RTL865X_ACLTBL_DROP_ALL
#define RTL8651_ACLTBL_PERMIT_ALL RTL865X_ACLTBL_PERMIT_ALL
#define RTL8651_ACLTBL_ALL_TO_CPU RTL865X_ACLTBL_ALL_TO_CPU
#endif

#ifdef CONFIG_RTL_JUMBO_FRAME
uint32 	jumboFrameFlag=0;
static uint32 	jumboFrameSize=0;
#define JUMBO_FRAME_SIZE_NORMAL	1536
#define JUMBO_FRAME_SIZE_9K 	9000
#define JUMBO_FRAME_SIZE_16K	16000

static int32 jumbo_frame_support_read(struct seq_file *s, void *v)
{   
	seq_printf(s, "%d %d\n", jumboFrameFlag, jumboFrameSize);
	return 0;
}

extern int32 rtl865x_set_jumbo_frame_size(uint32 size, int op_mode);

static int32 jumbo_frame_support_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 		tmpbuf[32];
	int32	size;
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		sscanf(tmpbuf,"%d %d",&jumboFrameFlag,&jumboFrameSize);
		if(jumboFrameFlag){
			switch(jumboFrameSize){
				case 1500:
					size = JUMBO_FRAME_SIZE_NORMAL;
					break;
				case 9000:
					size = JUMBO_FRAME_SIZE_9K;
					break;
				case 16000:
					size = JUMBO_FRAME_SIZE_16K;
					break;
				default:
					printk("Wrong Jumbo frame size:%d\n",jumboFrameSize);
					return len;				
			}
			rtl865x_set_jumbo_frame_size(size, 1);
		}
		else{
			rtl865x_set_jumbo_frame_size(JUMBO_FRAME_SIZE_NORMAL, 1);
		}
	}
	
	return len;	
}

int jumbo_frame_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, jumbo_frame_support_read, NULL));

}
static ssize_t jumbo_frame_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return jumbo_frame_support_write(file, userbuf,count, off);
}
struct file_operations jumbo_frame_proc_fops= {
        .open           = jumbo_frame_single_open,
        .write		= jumbo_frame_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif


#if defined(CONFIG_ETHWAN)
#if defined(CONFIG_ETHWAN_MODE_SWITCH)
extern int ethwan_port;
static int etherwan_mode_read(struct seq_file *s, void *v)
{
	  extern int ethwan_mode;
      if (ethwan_mode){
	      seq_printf(s, "Ethwan Mode: Enable, Ethwan Port: %d\n", ethwan_port);
      }	else {
	      seq_printf(s, "Ethwan Mode: Disable\n");
	  }
		
      return 0;
}


int etherwan_mode_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, etherwan_mode_read, NULL));
}

extern ssize_t etherwan_mode_write(struct file *file, const char __user *buffer,
		        size_t count, loff_t *data);

static struct file_operations etherwan_mode_fops = {
	.open           = etherwan_mode_single_open,
	.write          = etherwan_mode_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

#endif
#endif

#if defined(CONFIG_RTL_XDSL_WIFI_IPI)
extern int rtk_xdsl_smp_wlanTx_ipi_enable;
extern int rtk_xdsl_smp_wlanRx_ipi_enable;
extern unsigned short RTK_XDSL_SMP_WIFI_IPI_SMD_ID;
static int wlanIPI_read(struct seq_file *s, void *v)
{
      seq_printf(s, "WiFi IPI Tx:%s Rx:%s [CPU:%d] \n", rtk_xdsl_smp_wlanTx_ipi_enable==1?"Enabled":"Disabled", rtk_xdsl_smp_wlanRx_ipi_enable==1?"Enabled":"Disabled",RTK_XDSL_SMP_WIFI_IPI_SMD_ID);
		
      return 0;
}


int wlanIPI_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, wlanIPI_read, NULL));
}

extern ssize_t wlanIPI_write(struct file *file, const char __user *buffer,
		        size_t count, loff_t *data)
{

	char	tmpbuf[512];
	char	*strptr;
	char	*tokptr;
	int	isEnable;
	int	*target;
	  
	if (buffer && !copy_from_user(tmpbuf, buffer, count))
	{
		tmpbuf[count] = '\0';

		strptr=tmpbuf;
	 
		/* type */ 
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strncmp(tokptr,"help",4) || ! strncmp(tokptr,"?",1))
			goto help;
		if(!strncmp(tokptr,"rx",2))
			target = &rtk_xdsl_smp_wlanRx_ipi_enable;
		else if(!strncmp(tokptr,"tx",2))
			target = &rtk_xdsl_smp_wlanTx_ipi_enable;
		else
			goto errout;

		/*isEnable*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		isEnable = simple_strtol(tokptr,NULL,0);

		if(isEnable==0)
			*target = 0;
		else
			*target = 1;

		/*CPU ID*/
		tokptr = strsep(&strptr," ");
		if (tokptr != NULL)
			RTK_XDSL_SMP_WIFI_IPI_SMD_ID = simple_strtol(tokptr,NULL,0);
	  
		printk("WiFI IPI Tx:%s Rx:%s [CPU:%d] \n", rtk_xdsl_smp_wlanTx_ipi_enable==1?"Enabled":"Disabled", rtk_xdsl_smp_wlanRx_ipi_enable==1?"Enabled":"Disabled",RTK_XDSL_SMP_WIFI_IPI_SMD_ID);
	}
	else
	{
errout:
		printk("[error input]\n");
help:
		printk("Usage:\n");
		printk("	  echo rx [1|0] <CPU ID> > /proc/rtl865x/wlanIPI \n");
		printk("	  echo tx [1|0] <CPU ID> > /proc/rtl865x/wlanIPI \n");
	}
	return count;
}

static struct file_operations wlanIPI_fops = {
	.open           = wlanIPI_single_open,
	.write          = wlanIPI_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

static int dump_trap2CPU_hs_read(struct seq_file *s, void *v)
{      
	  extern int DumpTrapCPUHs_debug;
	  seq_printf(s, "Dump Rx hs table : %s\n", DumpTrapCPUHs_debug?"Enable":"Disable");
      
      return 0;
}

static int dump_trap2CPU_hs_write(struct file *file, const char *buffer,
		      unsigned long count, void *data)
{

	char	tmpbuf[512];
	char	*strptr;
	char	*tokptr;
	int		isEnable;
	extern int DumpTrapCPUHs_debug;
	extern int DumpTrapCPUHs_debug_LIMIT;
	  
	if (buffer && !copy_from_user(tmpbuf, buffer, count))
	{
	  tmpbuf[count] = '\0';

	  strptr=tmpbuf;
	  
	  /*isEnable*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
		{
			  goto errout;
      	}
	  isEnable = simple_strtol(tokptr,NULL,0);

	  if(isEnable==0)
	  	DumpTrapCPUHs_debug = 0;
	  else
	  	DumpTrapCPUHs_debug = 1;

	  /*chkNumber*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
		DumpTrapCPUHs_debug_LIMIT = 1000;
	  else
	  	DumpTrapCPUHs_debug_LIMIT = simple_strtol(tokptr,NULL,0);

	  printk("Dump Rx hs table : %s Trace packet number:%d \n", DumpTrapCPUHs_debug?"Enable":"Disable",DumpTrapCPUHs_debug_LIMIT);
	}
	else
	{
	errout:

	  printk("[error input]\n");
	  printk("Usage:\n");
	  printk("	  echo [1|0] <traceing packet number> > /proc/rtl865x/dump_trap2CPU_hs \n");
	}
	return count;
}

//extern struct proc_dir_entry proc_root;
static int dump_trap2CPU_hs_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, dump_trap2CPU_hs_read, NULL));
}

static ssize_t dump_trap2CPU_hs_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return dump_trap2CPU_hs_write(file, userbuf,count, off);
}

static struct file_operations fops_dump_trap2CPU_hs = {
	.open           = dump_trap2CPU_hs_single_open,
	.write          = dump_trap2CPU_hs_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static int dump_trap2CPU_pkt_read(struct seq_file *s, void *v)
{      
	  extern int DumpTrapCPUpkt_debug;
	  seq_printf(s, "Dump pkt trapped to CPU  : %s\n", DumpTrapCPUpkt_debug?"Enable":"Disable");
      
      return 0;
}

static int dump_trap2CPU_pkt_write(struct file *file, const char *buffer,
		      unsigned long count, void *data)
{

	char	tmpbuf[512];
	char	*strptr;
	char	*tokptr;
	int 	isEnable;
	extern int DumpTrapCPUpkt_debug;
	extern int DumpTrapCPUpkt_debug_LIMIT;
	  
	if (buffer && !copy_from_user(tmpbuf, buffer, count))
	{
	  tmpbuf[count] = '\0';

	  strptr=tmpbuf;
	  
	  /*isEnable*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
		{
			  goto errout;
      	}
	  isEnable = simple_strtol(tokptr,NULL,0);

		if(isEnable==0)
			DumpTrapCPUpkt_debug = 0;
		else
			DumpTrapCPUpkt_debug = 1;

	  /*chkNumber*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
		DumpTrapCPUpkt_debug_LIMIT = 1000;
	  else
		DumpTrapCPUpkt_debug_LIMIT = simple_strtol(tokptr,NULL,0);
			
	  printk("Dump pkt trapped to CPU : %s Trace packet number:%d \n", DumpTrapCPUpkt_debug?"Enable":"Disable",DumpTrapCPUpkt_debug_LIMIT);
	}
	else
	{
	errout:

	  printk("[error input]\n");
	  printk("Usage:\n");
	  printk("	  echo [1|0] <traceing packet number> > /proc/rtl865x/dump_trap2CPU_pkt \n");
	}
	return count;
}


//extern struct proc_dir_entry proc_root;
static int dump_trap2CPU_pkt_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, dump_trap2CPU_pkt_read, NULL));
}

static ssize_t dump_trap2CPU_pkt_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return dump_trap2CPU_pkt_write(file, userbuf,count, off);
}

static struct file_operations fops_dump_trap2CPU_pkt = {
	.open           = dump_trap2CPU_pkt_single_open,
	.write          = dump_trap2CPU_pkt_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

char* debug_str[]={"0-NETIF","1-VLAN","2-MultiWAN","3-OutputQueue","4-QoSRule","5-ACL","6-HWACC_API","7-HWACC_ADD","8-HWACC_DEL","9-HWIPQoS","10-Route","11-ARP","12-MCAST","13-NEXTHOP","14-FDB"};

static int debug_level_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "DEBUG LEVEL:\n");
	for(i=0;i<sizeof(debug_str)/sizeof(debug_str[0]);i++)
	{
		seq_printf(s, "\033[30;93m  %-14s\033[m[%s]\n",debug_str[i],(RTL_DEBUG_LEVEL&(1<<i))?"\033[32;40mEnabled\033[m":"\033[31;40mDisabled\033[m");
	}
	printk("Usage:\n");
	printk("	echo <debug_level_id_0> <debug_level_id_1> ... > /proc/rtl865x/debug_level\n");
	printk("	echo all > /proc/rtl865x/debug_level\n");
	return PROC_READ_RETURN_VALUE;
}

static int32 debug_level_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char            tmpbuf[512];
	char            *strptr;
	char            *tokptr;
	int		dbg_id;
	int 		i;
//	int enable;
	int dbg_num = sizeof(debug_str)/sizeof(debug_str[0]);

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
	        tmpbuf[len] = '\0';

	        strptr=tmpbuf;

	        /*dbg_str*/
		tokptr = strsep(&strptr," ");
	        if (tokptr==NULL)
        	{
	                goto errout;
        	}
		if(!strncmp(tokptr,"all",3))
        	{
			RTL_DEBUG_LEVEL = (~RTL_DEBUG_LEVEL)&((1<<dbg_num)-1);
			RTL_DEBUG_LEVEL &= ~RTL_DEBUG_LEVEL_ACL;
        	}
		else
		{
			while(tokptr)
			{
		        dbg_id = simple_strtol(tokptr,NULL,0);
			{
				for(i=0;i<sizeof(debug_str)/sizeof(debug_str[0]);i++)
				{
					if(i==dbg_id)
					{
						if(RTL_DEBUG_LEVEL & (1<<i))
							RTL_DEBUG_LEVEL &= ~(0x1<<i);
						else
							RTL_DEBUG_LEVEL |= (0x1<<i);
					}
				}
			}
				tokptr = strsep(&strptr," ");
			}
		}

        	printk("DEBUG LEVEL:\n");
	        for(i=0;i<sizeof(debug_str)/sizeof(debug_str[0]);i++)
		{
			printk("\033[30;93m  %-14s\033[m[%s]\n",debug_str[i],(RTL_DEBUG_LEVEL&(1<<i))?"\033[32;40mEnabled\033[m":"\033[31;40mDisabled\033[m");
		}
	}
	else
	{
errout:

        	printk("[error input]\n");
		printk("Usage:\n");
		printk("    echo <debug_level_id_0> <debug_level_id_1> ... > /proc/rtl865x/debug_level\n");
		printk("	echo all > /proc/rtl865x/debug_level\n");
	}

	return len;
}


//extern struct proc_dir_entry proc_root;
static int debug_level_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, debug_level_read, NULL));
}

static ssize_t debug_level_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return debug_level_write(file, userbuf, count, off);
}

static struct file_operations debug_level_proc_fops = {
	.open           = debug_level_single_open,
	.write          = debug_level_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


/* voip_qos_setup */
int voip_qos_setup_enable = 0;
int voip_qos_setup_rtpPort_start = -1;
int voip_qos_setup_rtpPort_end = -1;
#ifdef CONFIG_RTL_HW_QOS_SUPPORT
extern int rtl_setup_voip_rx_qos(int enable, int rtp_port_start, int rtp_port_end);
#endif
static int voip_qos_setup_read( struct seq_file* s, void* v )
{
	printk("[VoIP QoS: %d]\n",voip_qos_setup_enable);
	printk("[VoIP RTP Port: %d-%d]\n",voip_qos_setup_rtpPort_start,voip_qos_setup_rtpPort_end);

	return PROC_READ_RETURN_VALUE;
}

static int32 voip_qos_setup_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
#ifdef CONFIG_RTL_HW_QOS_SUPPORT
	char            tmpbuf[512];
	char            *strptr;
	char            *tokptr;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';

		strptr=tmpbuf;

		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		if(!strncmp(tokptr,"?",1) || !strncmp(tokptr,"help",4))
			goto usage;
		else
		{
			int tmp;
			tmp = simple_strtol(tokptr,NULL,0);
			if(tmp == 0 || tmp == 1)
				voip_qos_setup_enable = tmp;
			else
				goto errout;
			if(voip_qos_setup_enable == 1)
			{
				int tmp1,tmp2;
				tokptr = strsep(&strptr," ");
				if(tokptr)
					tmp1 = simple_strtol(tokptr,NULL,0);
				else
					goto errout;

				if(tmp1 < 0 || tmp1 >65535)
					goto errout;

				tokptr = strsep(&strptr," ");
				if(tokptr)
					tmp2 = simple_strtol(tokptr,NULL,0);
				else
					goto errout;

				if(tmp2 < 0 || tmp2 >65535)
					goto errout;

				voip_qos_setup_rtpPort_start = tmp1;
				voip_qos_setup_rtpPort_end = tmp2;
			}
		}

		printk("voip_qos_setup_enable:%d \n",voip_qos_setup_enable);
		rtl_setup_voip_rx_qos(voip_qos_setup_enable,voip_qos_setup_rtpPort_start,voip_qos_setup_rtpPort_end);
		return len;
	}

errout:
	printk("Error input!\n");
usage:
	printk("echo 1 <#rtp_port_start> <#rtp_port_end> > /proc/rtl865x/voip_qos_setup\n");
	printk("    Enable voip rtp traffic QoS with RTP port range from #rtp_port_start to #rtp_port_end.\n");
	printk("echo 0 > /proc/rtl865x/voip_qos_setup\n");
	printk("    Disable voip rtp traffic QoS.\n");
#endif		
	return len;
}
static int voip_qos_setup_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, voip_qos_setup_read, NULL));
}

static ssize_t voip_qos_setup_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return voip_qos_setup_write(file, userbuf, count, off);
}

static struct file_operations voip_qos_setup_proc_fops = {
	.open           = voip_qos_setup_single_open,
	.write          = voip_qos_setup_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


static int dump_swNicTxRx_pkt_read(struct seq_file *s, void *v)
{      
	  extern int DumpSwNicTxRx_debug;
      seq_printf(s, "Dump swNIC RxTx Info  : %s\n", DumpSwNicTxRx_debug?"Enable":"Disable");      
	  
      return 0;
}

static int dump_swNicTxRx_pkt_write(struct file *file, const char *buffer,
		      unsigned long count, void *data)
{

	char	tmpbuf[512];
	char	*strptr;
	char	*tokptr;
	int 	isEnable;
	extern int DumpSwNicTxRx_debug;
	extern int DumpSwNicTxRx_debug_LIMIT;
	  
	if (buffer && !copy_from_user(tmpbuf, buffer, count))
	{
	  tmpbuf[count] = '\0';

	  strptr=tmpbuf;

	  /*isEnable*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
	  {
			  goto errout;
	  }
	  isEnable = simple_strtol(tokptr,NULL,0);

	  if(isEnable!=0)
	  	DumpSwNicTxRx_debug = 1;
	  else
	  	DumpSwNicTxRx_debug = 0;

	  /*chkNumber*/
	  tokptr = strsep(&strptr," ");
	  if (tokptr==NULL)
	  {
		DumpSwNicTxRx_debug_LIMIT = 500;
	  }
	  else
		{
		DumpSwNicTxRx_debug_LIMIT = simple_strtol(tokptr,NULL,0);
      	}
			
	  printk("Dump swNIC RxTx Info : %s Trace packet number:%d \n", DumpSwNicTxRx_debug?"Enable":"Disable",DumpSwNicTxRx_debug_LIMIT);
	}
	else
	{
	errout:

	  printk("[error input]\n");
	  printk("Usage:\n");
	  printk("	  echo [1|0] <traceing packet number> > /proc/rtl865x/dump_swNicTxRx_pkt \n");
	}
	return count;
}

static int dump_swNicTxRx_pkt_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, dump_swNicTxRx_pkt_read, NULL));
}

static ssize_t dump_swNicTxRx_pkt_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return dump_swNicTxRx_pkt_write(file, userbuf,count, off);
}

static struct file_operations fops_dump_swNicTxRx_pkt = {
	.open           = dump_swNicTxRx_pkt_single_open,
	.write          = dump_swNicTxRx_pkt_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

#if defined(CONFIG_APOLLO)
static int dump_protocolStackRx_pkt_read(struct seq_file* s, void* v)
{
      extern int DumpProtocolStackRx_debug;
      seq_printf(s, "Dump Protocol Stack Rx Info  : %s\n", DumpProtocolStackRx_debug?"Enable":"Disable");

      return 0;
}

static int dump_protocolStackRx_pkt_write(struct file *file, const char *buffer,
                      unsigned long count, void *data)
{

    unsigned char chartmp;
    extern int DumpProtocolStackRx_debug;

    if (count > 1) {    //call from shell
        if (buffer && !copy_from_user(&chartmp, buffer, 1))
                {
                DumpProtocolStackRx_debug = chartmp - '0';
                        printk("Dump Protocol Stack RxTx Info  : %s\n", DumpProtocolStackRx_debug?"Enable":"Disable");
        }

        }
        else{
                printk("write fail\n");
                return -EFAULT;
        }
        return count;
}

//extern struct proc_dir_entry proc_root;
static int dump_protocolStackRx_pkt_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, dump_protocolStackRx_pkt_read, NULL));
}

static ssize_t dump_protocolStackRx_pkt_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return dump_protocolStackRx_pkt_write(file, userbuf, count, off);
}

static struct file_operations fops_dump_protocolStackRx_pkt = {
	.open           = dump_protocolStackRx_pkt_single_open,
	.write          = dump_protocolStackRx_pkt_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

static int cvlan_read(struct seq_file* s, void* v)
{
      return 0;
}


static int32 cvlan_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 vid,member,untag,fid;
	rtl865x_tblAsicDrv_vlanParam_t vlan;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*cvlan*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		vid = simple_strtol(tokptr,NULL,0);
		
		memset(&vlan,0,sizeof(rtl865x_tblAsicDrv_vlanParam_t));
		if ( rtl8651_getAsicVlan( vid, &vlan ) == FAILED )
			printk("Get vid:%d error!\n",vid);
		else
			printk("Get vid[%d] member[0x%x] untag[0x%x] fid[%d]\n",vid,vlan.memberPortMask,vlan.untagPortMask,vlan.fid);

		/*member*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		member = simple_strtol(tokptr,NULL,0);

		/*untag*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		untag = simple_strtol(tokptr,NULL,0);

		/*fid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		fid = simple_strtol(tokptr,NULL,0);

		printk("Set vid[%d] member[0x%x] untag[0x%x] fid[%d]\n",vid,member,untag,fid);
		vlan.memberPortMask=member;
		vlan.fid=fid;
		vlan.untagPortMask=untag;
		if ( rtl8651_setAsicVlan( vid, &vlan ) == FAILED )
			printk("Set vid:%d error!\n",vid);		
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int cvlan_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, cvlan_read, NULL));
}


static ssize_t cvlan_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return cvlan_write(file, userbuf, count, off);
}


static struct file_operations cvlan_proc_fops = {
	.open           = cvlan_single_open,
	.write          = cvlan_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
int vlan_passthru_enable = 0;
int vlan_passthru_adslup = 0;

static int vlan_passthru_read(struct seq_file* s, void* v)
{
	printk("[VLAN passthru: %s]\n", (vlan_passthru_enable == 1 && vlan_passthru_adslup == 0)?"Enable":"Disable");
	return 0;
}


static int32 vlan_passthru_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	int isEnable = 0;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*isEnable*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
	  
		if(!strncmp(tokptr,"help",4) || !strncmp(tokptr,"?",1))
			goto usage;
	  
		isEnable = simple_strtol(tokptr,NULL,0);		
		
		if(isEnable != 0 && isEnable != 1)
			goto errout;
		
		if (isEnable) 
		{
			vlan_passthru_enable = 1;
			if(!vlan_passthru_adslup)
				rtl865x_setDefACLForNetDecisionMiss(RTL865X_ACLTBL_PERMIT_ALL,RTL865X_ACLTBL_PERMIT_ALL,RTL865X_ACLTBL_PERMIT_ALL,RTL865X_ACLTBL_PERMIT_ALL);
				}
		else
		{
			vlan_passthru_enable = 0;	
			rtl865x_setDefACLForNetDecisionMiss(RTL865X_ACLTBL_ALL_TO_CPU,RTL865X_ACLTBL_ALL_TO_CPU,RTL865X_ACLTBL_ALL_TO_CPU,RTL865X_ACLTBL_ALL_TO_CPU);
		}
		printk("[VLAN passthru: %s]\n", (vlan_passthru_enable == 1 && vlan_passthru_adslup == 0)?"Enable":"Disable");
		return len;
	}
	else
	{
errout:
		printk("error input\n");
	}
usage:
	printk("echo [1|0] > /proc/rtl865x/hwVlanPassthru\n");
	printk("  1: Enable hardware vlan passthru function.\n");
	printk("  0: Disable hardware vlan passthru function.\n");

	return len;
}


int vlan_passthru_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, vlan_passthru_read, NULL));
}


static ssize_t vlan_passthru_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return vlan_passthru_write(file, userbuf, count, off);
}


static struct file_operations vlan_passthru_proc_fops = {
	.open           = vlan_passthru_single_open,
	.write          = vlan_passthru_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

#ifdef CONFIG_RTL_UNKN_UNICAST_STORM_CONTROL
extern RTL_UNKN_UNICAST_RATE[];
static int32 unkn_uc_rate_limit_read( char *page, char **start, off_t off, int count, int *eof, void *data )
{
	int i;
	printk("Unknown Unicast Storm Control:\n");
	for(i=0;i<MAX_PORT_NUMBER;i++)
		printk("Port:%d rate:%d Kbps.\n",i,RTL_UNKN_UNICAST_RATE[i]);
	return PROC_READ_RETURN_VALUE;
}

static int32 unkn_uc_rate_limit_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
		char		tmpbuf[512];
		char		*strptr;
		char		*tokptr;
		int port,rate;

		if (buff && !copy_from_user(tmpbuf, buff, len))
		{
			tmpbuf[len] = '\0';
			
			strptr=tmpbuf;
	
			/*Port*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			port = simple_strtol(tokptr,NULL,0);

			/*Rate Limit*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			rate = simple_strtol(tokptr,NULL,0);

			if(rate<100)
			{
				printk("[ERROR] Storm control rate < 100!\n");
				goto errout;
			}
			
			RTL_UNKN_UNICAST_RATE[port]=rate;
		}
		else
		{
	errout:
			printk("error input\n");
		}
	
		return len;

}
#endif

#ifdef CONFIG_PTMWAN
static int dump_ERB_pkt_write(struct file *file, const char *buffer,
		      unsigned long count, void *data)
{

    unsigned char chartmp; 
	extern int DumpERBpacket_debug;
	  
    if (count > 1) {	//call from shell
      	if (buffer && !copy_from_user(&chartmp, buffer, 1)) 
		{
	    	DumpERBpacket_debug = chartmp - '0';				
			printk("Dump swNIC RxTx Info  : %s\n", DumpERBpacket_debug?"Enable":"Disable");	
      	}
			
	}
	else{	
		printk("write fail\n");		
		return -EFAULT;
	}
	return count;
}

static int dump_ERB_pkt_read(struct seq_file *s, void *v)
{	      
	extern int DumpERBpacket_debug;
    seq_printf(s, "Dump swNIC RxTx Info  : %s\n", DumpERBpacket_debug?"Enable":"Disable");

    return 0;
}

static int dump_ERB_pkt_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, dump_ERB_pkt_read, NULL));
}

static ssize_t dump_ERB_pkt_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	return dump_ERB_pkt_write(file, userbuf,count, off);
}

static struct file_operations fops_dump_ERB_pkt = {
    .open           = dump_ERB_pkt_single_open,
	.write		    = dump_ERB_pkt_single_write,
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};
#endif

static int32 netif_read(struct seq_file *s, void *v)
{
	int8	*pst[] = { "DIS/BLK",  "LIS", "LRN", "FWD" };
	uint8 *mac;
	int32 i, j, retVal;

	seq_printf(s, "%s\n", "ASIC Network Interface Table:");
	for ( i = 0; i < RTL865XC_NETIFTBL_SIZE; i++ )
	{
		rtl865x_tblAsicDrv_intfParam_t intf;
		rtl865x_tblAsicDrv_vlanParam_t vlan;

		if ( rtl8651_getAsicNetInterface( i, &intf ) == FAILED )
			continue;

		if ( intf.valid )
		{
			mac = (uint8 *)&intf.macAddr.octet[0];
			seq_printf(s, "[%d]  VID[%d] %x:%x:%x:%x:%x:%x", 
				i, intf.vid, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
			seq_printf(s, "  Routing %s ",
				intf.enableRoute==TRUE? "enabled": "disabled" );
#if defined(CONFIG_RTL_8685S_HWNAT)
			seq_printf(s, " Ipv6 Routing %s \n",intf.enablev6Route==TRUE? "enabled": "disabled" );
#endif
			seq_printf(s, "      ingress ");

			if ( RTL8651_ACLTBL_DROP_ALL <= intf.inAclStart )
			{
				if ( intf.inAclStart == RTL8651_ACLTBL_PERMIT_ALL )
					seq_printf(s, "permit all,");
				if ( intf.inAclStart == RTL8651_ACLTBL_ALL_TO_CPU )
					seq_printf(s, "all to cpu,");
				if ( intf.inAclStart == RTL8651_ACLTBL_DROP_ALL )
					seq_printf(s, "drop all,");
			}
			else
				seq_printf(s, "ACL %d-%d, ", intf.inAclStart, intf.inAclEnd);

			seq_printf(s, "  egress ");

#if !defined(CONFIG_TRAP_PTM_TCP_US_TRAFFIC)
			if ( RTL8651_ACLTBL_DROP_ALL <= intf.outAclStart )
			{
				if ( intf.outAclStart == RTL8651_ACLTBL_PERMIT_ALL )
					seq_printf(s, "permit all,");
				if ( intf.outAclStart==RTL8651_ACLTBL_ALL_TO_CPU )
					seq_printf(s, "all to cpu,");
				if ( intf.outAclStart==RTL8651_ACLTBL_DROP_ALL )
					seq_printf(s, "drop all,");
			}
			else
#endif
				seq_printf(s, "ACL %d-%d, ", intf.outAclStart, intf.outAclEnd);

#if defined(CONFIG_RTL_8685S_HWNAT)
			seq_printf(s, "\n      %d MAC Addresses,  (v4MTU:%d) (v6MTU:%d)Bytes\n", intf.macAddrNumber, intf.mtu,intf.v6mtu);
#else
			seq_printf(s, "\n	   %d MAC Addresses, MTU %d Bytes\n", intf.macAddrNumber, intf.mtu);
#endif

			retVal = rtl8651_getAsicVlan( intf.vid, &vlan );
			if(retVal != SUCCESS)
				printk(KERN_INFO "rtl8651_getAsicVlan get failed\n");

			seq_printf(s, "\n      Untag member ports:");

			for ( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if ( vlan.untagPortMask & ( 1 << j ) )
					seq_printf(s, "%d ", j);
			}
			seq_printf(s, "\n      Active member ports:");

			for ( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if ( vlan.memberPortMask & ( 1 << j ) )
					seq_printf(s, "%d ", j);
			}
			
			seq_printf(s, "\n      Port state(");

			for ( j = 0; j < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum; j++ )
			{
				if ( ( vlan.memberPortMask & ( 1 << j ) ) == 0 )
					continue;
				if ((( READ_MEM32( PCRP0 + j * 4 ) & STP_PortST_MASK) >> STP_PortST_OFFSET ) > 4 )
					seq_printf(s, "--- ");
				else
					seq_printf(s, "%d:%s ", j, pst[(( READ_MEM32( PCRP0 + j * 4 ) & STP_PortST_MASK) >> STP_PortST_OFFSET )]);

			}
			seq_printf(s, ")\n");

			seq_printf(s, "\n");


#if defined(CONFIG_RTL_HWNAT_TESTMODEL)
			{
				uint32 *entryAddr;
				extern uint32 _rtl8651_asicTableSize[];
				entryAddr = (uint32 *) ((uint32) rtl8651_asicTableAccessAddrBase(TYPE_NETINTERFACE_TABLE) + (i<<5 /*RTL8651_ASICTABLE_ENTRY_LENGTH*/) ) ;
				seq_printf(s,"\n[%d]ADDR:0x%p \n",i,entryAddr);
				seq_printf(s,"%08x %08x %08x %08x\n",*(entryAddr + 0),*(entryAddr + 1),*(entryAddr + 2),*(entryAddr + 3));
				seq_printf(s,"%08x %08x %08x %08x\n",*(entryAddr + 4),*(entryAddr + 5),*(entryAddr + 6),*(entryAddr + 7));
				if(_rtl8651_asicTableSize[TYPE_NETINTERFACE_TABLE]>8){
					seq_printf(s,"[>256]ADDR:0x%p \n",entryAddr+8192);
					seq_printf(s,"%08x %08x %08x \n",*(entryAddr + 8192),*(entryAddr + 8193),*(entryAddr + 8194));
				}
				seq_printf(s,"\n");
			}
#endif

		
		}

	}

	return 0;
}


static int32 netif_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	int 		isEnabled;
	rtl865x_netif_local_t *netif = NULL;
	int v4Route=0,v6Route=0;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
			
		strptr=tmpbuf;
	
		/*netif*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strncmp(tokptr,"?",1) || !strncmp(tokptr,"help",4))
			goto usage;
		netif = _rtl865x_getSWNetifByName(tokptr);

		/*field*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strncmp(tokptr,"v4Route",7))
			v4Route = 1;
		else if(!strncmp(tokptr,"v6Route",7))
			v6Route = 1;

		/*isEnabled*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		isEnabled = simple_strtol(tokptr,NULL,0);

		if(netif!=NULL)
		{
			if(isEnabled==0 && v4Route)
				rtl865x_disableNetifRouting(netif,0);
			if(isEnabled==0 && v6Route)
				rtl865x_disableNetifRouting(netif,1);
			if(isEnabled==1 && v4Route)
				rtl865x_enableNetifRouting(netif,0);
			if(isEnabled==1 && v6Route)
				rtl865x_enableNetifRouting(netif,1);
			return len;
		}
	}
	else
	{
errout:
		printk("error input\n");
	}
usage:
	printk("Usage:\n");
	printk("	echo <netifName> [v4Route|v6Route] [0(disable)|1(enable)] > /proc/rtl865x/netif \n");
	
	return len;
}

/*netif*/
int netif_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, netif_read, NULL));
}

static ssize_t netif_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{

	return netif_write(file, userbuf,count, off);
}

struct file_operations netif_proc_fops= {
	.open           = netif_single_open,
	.write          = netif_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


#ifdef CONFIG_RTL_MULTI_ETH_WAN
static int32 sw_netif_read( struct seq_file* s, void* v )
{
	rtl865x_netif_local_t *tbl;
	int i;
	extern rtl865x_netif_local_t * getNetifTbl(void);

	tbl = getNetifTbl();
	seq_printf(s, "%s\n", "SW Network Interface Table:");
	for(i = 0; i < NETIF_SW_NUMBER; i++)
	{
		if (tbl[i].valid) {
			seq_printf(s, "%3d vid %-4d %-6s %-7s ", i, tbl[i].vid, (tbl[i].if_type==IF_NONE)?"NONE":((tbl[i].if_type==IF_ETHER)?"ETH":"PPPOE"), 
				tbl[i].name);
			if (tbl[i].is_slave)
				seq_printf(s, "SLAVE dev, MASTER is %s. ", tbl[i].master?(char *)(tbl[i].master->name):"NULL");
			else
				seq_printf(s, "MASTER dev. (asic idx:%d)",tbl[i].asicIdx);
			if (tbl[i].is_wan)
				seq_printf(s, "WAN  ");
			else
				seq_printf(s, "LAN  ");
			if (tbl[i].is_defaultWan)
				seq_printf(s, "(default WAN)  ");
#ifdef CONFIG_RTL_LAYERED_DRIVER_ACL
			seq_printf(s, "ACL chain list head addr:%p  "
				,tbl[i].NetifAclChainListHEAD_ptr);			
#endif //CONFIG_RTL_LAYERED_DRIVER_ACL
			seq_printf(s, "inACL:%d-%d outACL:%d-%d",tbl[i].inAclStart,tbl[i].inAclEnd,tbl[i].outAclStart,tbl[i].outAclEnd);
			#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
				seq_printf(s, " enableRoute:%d enablev6Route:%d \n\n",tbl[i].enableRoute,tbl[i].enablev6Route);
			#else
			if (tbl[i].enableRoute)
				seq_printf(s, "enableRoute : TRUE \n\n");
			else
				seq_printf(s, "enableRoute : FALSE \n\n");
			#endif
		}
	}

	return 0;
}


static int32 sw_netif_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

/*netif*/
int sw_netif_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, sw_netif_read, NULL));
}

static ssize_t sw_netif_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{

	return sw_netif_write(file, userbuf, count, off);
}

struct file_operations sw_netif_proc_fops= {
	.open           = sw_netif_single_open,
	.write          = sw_netif_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

#endif

#if 0
static int32 acl_read( char *page, char **start, off_t off, int count, int *eof, void *data )
{
	int len;
	int8 *actionT[] = { "permit", "redirect to ether", "drop", "to cpu", "legacy drop", 
					"drop for log", "mirror", "redirect to pppoe", "default redirect", "mirror keep match", 
					"drop rate exceed pps", "log rate exceed pps", "drop rate exceed bps", "log rate exceed bps","priority "
					};
#ifdef CONFIG_RTL_LAYERED_DRIVER
	rtl865x_AclRule_t asic_acl;
#else
	_rtl8651_tblDrvAclRule_t asic_acl;
#endif
	rtl865x_tblAsicDrv_intfParam_t asic_intf;
	uint32 acl_start, acl_end;

	uint16 vid;
	int8 outRule;


	
	len = sprintf(page, "%s\n", "ASIC ACL Table:");
	for(vid=0; vid<8; vid++ ) 
	{
		/* Read VLAN Table */
		if (rtl8651_getAsicNetInterface(vid, &asic_intf) == FAILED)
			continue;
		if (asic_intf.valid==FALSE)
			continue;

		outRule = FALSE;
		acl_start = asic_intf.inAclStart; acl_end = asic_intf.inAclEnd;
		len += sprintf(page+len, "\nacl_start(%d), acl_end(%d)", acl_start, acl_end);
	again:
		if (outRule == FALSE)
			len += sprintf(page+len, "\n<<Ingress Rule for Netif  %d: (VID %d)>>\n", vid,asic_intf.vid);
		else
			len += sprintf(page+len, "\n<<Egress Rule for Netif %d (VID %d)>>:\n", vid,asic_intf.vid);

#ifdef CONFIG_RTL_LAYERED_DRIVER

		for(; acl_start<= acl_end;acl_start++)
		{
			if ( _rtl865x_getAclFromAsic(acl_start, &asic_acl) == FAILED)
				rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
		
			switch(asic_acl.ruleType_)
			{
			case RTL865X_ACL_MAC:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Ethernet", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tether type: %x   ether type mask: %x\n", asic_acl.typeLen_, asic_acl.typeLenMask_);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n",
						asic_acl.dstMac_.octet[0], asic_acl.dstMac_.octet[1], asic_acl.dstMac_.octet[2],
						asic_acl.dstMac_.octet[3], asic_acl.dstMac_.octet[4], asic_acl.dstMac_.octet[5],
						asic_acl.dstMacMask_.octet[0], asic_acl.dstMacMask_.octet[1], asic_acl.dstMacMask_.octet[2],
						asic_acl.dstMacMask_.octet[3], asic_acl.dstMacMask_.octet[4], asic_acl.dstMacMask_.octet[5]
						);
				
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n",
						asic_acl.srcMac_.octet[0], asic_acl.srcMac_.octet[1], asic_acl.srcMac_.octet[2],
						asic_acl.srcMac_.octet[3], asic_acl.srcMac_.octet[4], asic_acl.srcMac_.octet[5],
						asic_acl.srcMacMask_.octet[0], asic_acl.srcMacMask_.octet[1], asic_acl.srcMacMask_.octet[2],
						asic_acl.srcMacMask_.octet[3], asic_acl.srcMacMask_.octet[4], asic_acl.srcMacMask_.octet[5]
					);
				break;

			case RTL865X_ACL_IP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   ipProto: %x   ipProtoM: %x   ipFlag: %x   ipFlagM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.ipProto_, asic_acl.ipProtoMask_, asic_acl.ipFlag_, asic_acl.ipFlagMask_
					);
				
				len += sprintf(page+len, "\t<FOP:%x> <FOM:%x> <http:%x> <httpM:%x> <IdentSdip:%x> <IdentSdipM:%x> \n",
						asic_acl.ipFOP_, asic_acl.ipFOM_, asic_acl.ipHttpFilter_, asic_acl.ipHttpFilterM_, asic_acl.ipIdentSrcDstIp_,
						asic_acl.ipIdentSrcDstIpM_
						);
				len += sprintf(page+len, "\t<DF:%x> <MF:%x>\n", asic_acl.ipDF_, asic_acl.ipMF_); 
					break;
					
			case RTL865X_ACL_IP_RANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IP Range", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   ipProto: %x   ipProtoM: %x   ipFlag: %x   ipFlagM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.ipProto_, asic_acl.ipProtoMask_, asic_acl.ipFlag_, asic_acl.ipFlagMask_
						);
				len += sprintf(page+len, "\t<FOP:%x> <FOM:%x> <http:%x> <httpM:%x> <IdentSdip:%x> <IdentSdipM:%x> \n",
						asic_acl.ipFOP_, asic_acl.ipFOM_, asic_acl.ipHttpFilter_, asic_acl.ipHttpFilterM_, asic_acl.ipIdentSrcDstIp_,
						asic_acl.ipIdentSrcDstIpM_
						);
					len += sprintf(page+len, "\t<DF:%x> <MF:%x>\n", asic_acl.ipDF_, asic_acl.ipMF_); 
					break;			
			case RTL865X_ACL_ICMP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "ICMP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x   code: %x   codeM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.icmpType_, asic_acl.icmpTypeMask_, 
						asic_acl.icmpCode_, asic_acl.icmpCodeMask_);
				break;
			case RTL865X_ACL_ICMP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "ICMP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x   code: %x   codeM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.icmpType_, asic_acl.icmpTypeMask_, 
						asic_acl.icmpCode_, asic_acl.icmpCodeMask_);
				break;
			case RTL865X_ACL_IGMP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IGMP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x\n", asic_acl.tos_, asic_acl.tosMask_,
						asic_acl.igmpType_, asic_acl.igmpTypeMask_
						);
				break;


			case RTL865X_ACL_IGMP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IGMP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x\n", asic_acl.tos_, asic_acl.tosMask_,
						asic_acl.igmpType_, asic_acl.igmpTypeMask_
						);
				break;

			case RTL865X_ACL_TCP:
					len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "TCP", actionT[asic_acl.actionType_]);
					len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.tcpSrcPortLB_, asic_acl.tcpSrcPortUB_,
						asic_acl.tcpDstPortLB_, asic_acl.tcpDstPortUB_
						);
				len += sprintf(page+len, "\tflag: %x  flagM: %x  <URG:%x> <ACK:%x> <PSH:%x> <RST:%x> <SYN:%x> <FIN:%x>\n",
						asic_acl.tcpFlag_, asic_acl.tcpFlagMask_, asic_acl.tcpURG_, asic_acl.tcpACK_,
						asic_acl.tcpPSH_, asic_acl.tcpRST_, asic_acl.tcpSYN_, asic_acl.tcpFIN_
						);
				break;
			case RTL865X_ACL_TCP_IPRANGE:
					len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "TCP IP RANGE", actionT[asic_acl.actionType_]);
					len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
					len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
					len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.tcpSrcPortLB_, asic_acl.tcpSrcPortUB_,
						asic_acl.tcpDstPortLB_, asic_acl.tcpDstPortUB_
						);
					len += sprintf(page+len, "\tflag: %x  flagM: %x  <URG:%x> <ACK:%x> <PSH:%x> <RST:%x> <SYN:%x> <FIN:%x>\n",
						asic_acl.tcpFlag_, asic_acl.tcpFlagMask_, asic_acl.tcpURG_, asic_acl.tcpACK_,
						asic_acl.tcpPSH_, asic_acl.tcpRST_, asic_acl.tcpSYN_, asic_acl.tcpFIN_
					);
				break;

			case RTL865X_ACL_UDP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start,"UDP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.udpSrcPortLB_, asic_acl.udpSrcPortUB_,
						asic_acl.udpDstPortLB_, asic_acl.udpDstPortUB_
						);
				break;				
			case RTL865X_ACL_UDP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "UDP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.udpSrcPortLB_, asic_acl.udpSrcPortUB_,
						asic_acl.udpDstPortLB_, asic_acl.udpDstPortUB_
					);
				break;				

			
			case RTL865X_ACL_SRCFILTER:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Source Filter", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.srcFilterMac_.octet[0], asic_acl.srcFilterMac_.octet[1], asic_acl.srcFilterMac_.octet[2], 
						asic_acl.srcFilterMac_.octet[3], asic_acl.srcFilterMac_.octet[4], asic_acl.srcFilterMac_.octet[5],
						asic_acl.srcFilterMacMask_.octet[0], asic_acl.srcFilterMacMask_.octet[1], asic_acl.srcFilterMacMask_.octet[2],
						asic_acl.srcFilterMacMask_.octet[3], asic_acl.srcFilterMacMask_.octet[4], asic_acl.srcFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tsvidx: %d   svidxM: %x   sport: %d   sportM: %x   ProtoType: %x\n",
						asic_acl.srcFilterVlanIdx_, asic_acl.srcFilterVlanIdxMask_, asic_acl.srcFilterPort_, asic_acl.srcFilterPortMask_,
						(asic_acl.srcFilterIgnoreL3L4_==TRUE? 2: (asic_acl.srcFilterIgnoreL4_ == 1? 1: 0))
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d   sipM: %d.%d.%d.%d\n", (asic_acl.srcFilterIpAddr_>>24),
						((asic_acl.srcFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddr_&0xff), (asic_acl.srcFilterIpAddrMask_>>24),
						((asic_acl.srcFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsportL: %d   sportU: %d\n", asic_acl.srcFilterPortLowerBound_, asic_acl.srcFilterPortUpperBound_);
				break;

			case RTL865X_ACL_SRCFILTER_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Source Filter(IP RANGE)", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.srcFilterMac_.octet[0], asic_acl.srcFilterMac_.octet[1], asic_acl.srcFilterMac_.octet[2], 
						asic_acl.srcFilterMac_.octet[3], asic_acl.srcFilterMac_.octet[4], asic_acl.srcFilterMac_.octet[5],
						asic_acl.srcFilterMacMask_.octet[0], asic_acl.srcFilterMacMask_.octet[1], asic_acl.srcFilterMacMask_.octet[2],
						asic_acl.srcFilterMacMask_.octet[3], asic_acl.srcFilterMacMask_.octet[4], asic_acl.srcFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tsvidx: %d   svidxM: %x   sport: %d   sportM: %x   ProtoType: %x\n",
						asic_acl.srcFilterVlanIdx_, asic_acl.srcFilterVlanIdxMask_, asic_acl.srcFilterPort_, asic_acl.srcFilterPortMask_,
						(asic_acl.srcFilterIgnoreL3L4_==TRUE? 2: (asic_acl.srcFilterIgnoreL4_ == 1? 1: 0))
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d   sipL: %d.%d.%d.%d\n", (asic_acl.srcFilterIpAddr_>>24),
						((asic_acl.srcFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddr_&0xff), (asic_acl.srcFilterIpAddrMask_>>24),
						((asic_acl.srcFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsportL: %d   sportU: %d\n", asic_acl.srcFilterPortLowerBound_, asic_acl.srcFilterPortUpperBound_);
				break;

			case RTL865X_ACL_DSTFILTER:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Deatination Filter", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.dstFilterMac_.octet[0], asic_acl.dstFilterMac_.octet[1], asic_acl.dstFilterMac_.octet[2], 
						asic_acl.dstFilterMac_.octet[3], asic_acl.dstFilterMac_.octet[4], asic_acl.dstFilterMac_.octet[5],
						asic_acl.dstFilterMacMask_.octet[0], asic_acl.dstFilterMacMask_.octet[1], asic_acl.dstFilterMacMask_.octet[2],
						asic_acl.dstFilterMacMask_.octet[3], asic_acl.dstFilterMacMask_.octet[4], asic_acl.dstFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tdvidx: %d   dvidxM: %x  ProtoType: %x   dportL: %d   dportU: %d\n",
						asic_acl.dstFilterVlanIdx_, asic_acl.dstFilterVlanIdxMask_, 
						(asic_acl.dstFilterIgnoreL3L4_==TRUE? 2: (asic_acl.dstFilterIgnoreL4_ == 1? 1: 0)), 
						asic_acl.dstFilterPortLowerBound_, asic_acl.dstFilterPortUpperBound_
						);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d   dipM: %d.%d.%d.%d\n", (asic_acl.dstFilterIpAddr_>>24),
						((asic_acl.dstFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddr_&0xff), (asic_acl.dstFilterIpAddrMask_>>24),
						((asic_acl.dstFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddrMask_&0xff)
						);
				break;
			case RTL865X_ACL_DSTFILTER_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Deatination Filter(IP Range)", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.dstFilterMac_.octet[0], asic_acl.dstFilterMac_.octet[1], asic_acl.dstFilterMac_.octet[2], 
						asic_acl.dstFilterMac_.octet[3], asic_acl.dstFilterMac_.octet[4], asic_acl.dstFilterMac_.octet[5],
						asic_acl.dstFilterMacMask_.octet[0], asic_acl.dstFilterMacMask_.octet[1], asic_acl.dstFilterMacMask_.octet[2],
						asic_acl.dstFilterMacMask_.octet[3], asic_acl.dstFilterMacMask_.octet[4], asic_acl.dstFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tdvidx: %d   dvidxM: %x  ProtoType: %x   dportL: %d   dportU: %d\n",
						asic_acl.dstFilterVlanIdx_, asic_acl.dstFilterVlanIdxMask_, 
						(asic_acl.dstFilterIgnoreL3L4_==TRUE? 2: (asic_acl.dstFilterIgnoreL4_ == 1? 1: 0)), 
						asic_acl.dstFilterPortLowerBound_, asic_acl.dstFilterPortUpperBound_
						);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d   dipL: %d.%d.%d.%d\n", (asic_acl.dstFilterIpAddr_>>24),
						((asic_acl.dstFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddr_&0xff), (asic_acl.dstFilterIpAddrMask_>>24),
						((asic_acl.dstFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddrMask_&0xff)
					);
				break;

				default:
					len += sprintf(page+len, "asic_acl.ruleType_(0x%x)\n", asic_acl.ruleType_);

		}


				/* Action type */
		switch (asic_acl.actionType_) 
		{

			case RTL865X_ACL_PERMIT:
			case RTL865X_ACL_REDIRECT_ETHER:
			case RTL865X_ACL_DROP:
			case RTL865X_ACL_TOCPU:
			case RTL865X_ACL_LEGACY_DROP:
			case RTL865X_ACL_DROPCPU_LOG:
			case RTL865X_ACL_MIRROR:
			case RTL865X_ACL_REDIRECT_PPPOE:
			case RTL865X_ACL_MIRROR_KEEP_MATCH:
				len += sprintf(page+len, "\tnetifIdx: %d   pppoeIdx: %d   l2Idx:%d  ", asic_acl.netifIdx_, asic_acl.pppoeIdx_, asic_acl.L2Idx_);
				break;

			case RTL865X_ACL_PRIORITY: 
				len += sprintf(page+len, "\tprioirty: %d   ", asic_acl.priority_) ;
				break;
				
			case RTL865X_ACL_DEFAULT_REDIRECT:
				len += sprintf(page+len,"\tnextHop:%d  ", asic_acl.nexthopIdx_);
				break;

			case RTL865X_ACL_DROP_RATE_EXCEED_PPS:
			case RTL865X_ACL_LOG_RATE_EXCEED_PPS:
			case RTL865X_ACL_DROP_RATE_EXCEED_BPS:
			case RTL865X_ACL_LOG_RATE_EXCEED_BPS:
				len += sprintf(page+len, "\tratelimitIdx: %d  ", asic_acl.ratelimtIdx_);
				break;
			default: 
				;
			
			}
			len += sprintf(page+len, "pktOpApp: %d\n", asic_acl.pktOpApp_);
			
		}
#else
		for( ; acl_start<=acl_end; acl_start++) 
		{
			if (rtl8651_getAsicAclRule(acl_start, &asic_acl) == FAILED)
				rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
		
			switch(asic_acl.ruleType_)
			{
			case RTL8651_ACL_MAC:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Ethernet", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tether type: %x   ether type mask: %x\n", asic_acl.typeLen_, asic_acl.typeLenMask_);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n",
						asic_acl.dstMac_.octet[0], asic_acl.dstMac_.octet[1], asic_acl.dstMac_.octet[2],
						asic_acl.dstMac_.octet[3], asic_acl.dstMac_.octet[4], asic_acl.dstMac_.octet[5],
						asic_acl.dstMacMask_.octet[0], asic_acl.dstMacMask_.octet[1], asic_acl.dstMacMask_.octet[2],
						asic_acl.dstMacMask_.octet[3], asic_acl.dstMacMask_.octet[4], asic_acl.dstMacMask_.octet[5]
						);
				
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n",
						asic_acl.srcMac_.octet[0], asic_acl.srcMac_.octet[1], asic_acl.srcMac_.octet[2],
						asic_acl.srcMac_.octet[3], asic_acl.srcMac_.octet[4], asic_acl.srcMac_.octet[5],
						asic_acl.srcMacMask_.octet[0], asic_acl.srcMacMask_.octet[1], asic_acl.srcMacMask_.octet[2],
						asic_acl.srcMacMask_.octet[3], asic_acl.srcMacMask_.octet[4], asic_acl.srcMacMask_.octet[5]
					);
				break;

			case RTL8651_ACL_IP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   ipProto: %x   ipProtoM: %x   ipFlag: %x   ipFlagM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.ipProto_, asic_acl.ipProtoMask_, asic_acl.ipFlag_, asic_acl.ipFlagMask_
					);
				
				len += sprintf(page+len, "\t<FOP:%x> <FOM:%x> <http:%x> <httpM:%x> <IdentSdip:%x> <IdentSdipM:%x> \n",
						asic_acl.ipFOP_, asic_acl.ipFOM_, asic_acl.ipHttpFilter_, asic_acl.ipHttpFilterM_, asic_acl.ipIdentSrcDstIp_,
						asic_acl.ipIdentSrcDstIpM_
						);
				len += sprintf(page+len, "\t<DF:%x> <MF:%x>\n", asic_acl.ipDF_, asic_acl.ipMF_); 
					break;
					
			case RTL8652_ACL_IP_RANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IP Range", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   ipProto: %x   ipProtoM: %x   ipFlag: %x   ipFlagM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.ipProto_, asic_acl.ipProtoMask_, asic_acl.ipFlag_, asic_acl.ipFlagMask_
						);
				len += sprintf(page+len, "\t<FOP:%x> <FOM:%x> <http:%x> <httpM:%x> <IdentSdip:%x> <IdentSdipM:%x> \n",
						asic_acl.ipFOP_, asic_acl.ipFOM_, asic_acl.ipHttpFilter_, asic_acl.ipHttpFilterM_, asic_acl.ipIdentSrcDstIp_,
						asic_acl.ipIdentSrcDstIpM_
						);
					len += sprintf(page+len, "\t<DF:%x> <MF:%x>\n", asic_acl.ipDF_, asic_acl.ipMF_); 
					break;			
			case RTL8651_ACL_ICMP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "ICMP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x   code: %x   codeM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.icmpType_, asic_acl.icmpTypeMask_, 
						asic_acl.icmpCode_, asic_acl.icmpCodeMask_);
				break;
			case RTL8652_ACL_ICMP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "ICMP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x   code: %x   codeM: %x\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.icmpType_, asic_acl.icmpTypeMask_, 
						asic_acl.icmpCode_, asic_acl.icmpCodeMask_);
				break;
			case RTL8651_ACL_IGMP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IGMP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x\n", asic_acl.tos_, asic_acl.tosMask_,
						asic_acl.igmpType_, asic_acl.igmpTypeMask_
						);
				break;


			case RTL8652_ACL_IGMP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "IGMP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos: %x   TosM: %x   type: %x   typeM: %x\n", asic_acl.tos_, asic_acl.tosMask_,
						asic_acl.igmpType_, asic_acl.igmpTypeMask_
						);
				break;

			case RTL8651_ACL_TCP:
					len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "TCP", actionT[asic_acl.actionType_]);
					len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.tcpSrcPortLB_, asic_acl.tcpSrcPortUB_,
						asic_acl.tcpDstPortLB_, asic_acl.tcpDstPortUB_
						);
				len += sprintf(page+len, "\tflag: %x  flagM: %x  <URG:%x> <ACK:%x> <PSH:%x> <RST:%x> <SYN:%x> <FIN:%x>\n",
						asic_acl.tcpFlag_, asic_acl.tcpFlagMask_, asic_acl.tcpURG_, asic_acl.tcpACK_,
						asic_acl.tcpPSH_, asic_acl.tcpRST_, asic_acl.tcpSYN_, asic_acl.tcpFIN_
						);
				break;
			case RTL8652_ACL_TCP_IPRANGE:
					len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "TCP IP RANGE", actionT[asic_acl.actionType_]);
					len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
					len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
					len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.tcpSrcPortLB_, asic_acl.tcpSrcPortUB_,
						asic_acl.tcpDstPortLB_, asic_acl.tcpDstPortUB_
						);
					len += sprintf(page+len, "\tflag: %x  flagM: %x  <URG:%x> <ACK:%x> <PSH:%x> <RST:%x> <SYN:%x> <FIN:%x>\n",
						asic_acl.tcpFlag_, asic_acl.tcpFlagMask_, asic_acl.tcpURG_, asic_acl.tcpACK_,
						asic_acl.tcpPSH_, asic_acl.tcpRST_, asic_acl.tcpSYN_, asic_acl.tcpFIN_
					);
				break;

			case RTL8651_ACL_UDP:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start,"UDP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d dipM: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d sipM: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.udpSrcPortLB_, asic_acl.udpSrcPortUB_,
						asic_acl.udpDstPortLB_, asic_acl.udpDstPortUB_
						);
				break;				
			case RTL8652_ACL_UDP_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "UDP IP RANGE", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d dipL: %d.%d.%d.%d\n", (asic_acl.dstIpAddr_>>24),
						((asic_acl.dstIpAddr_&0x00ff0000)>>16), ((asic_acl.dstIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstIpAddr_&0xff), (asic_acl.dstIpAddrMask_>>24), ((asic_acl.dstIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.dstIpAddrMask_&0x0000ff00)>>8), (asic_acl.dstIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d sipL: %d.%d.%d.%d\n", (asic_acl.srcIpAddr_>>24),
						((asic_acl.srcIpAddr_&0x00ff0000)>>16), ((asic_acl.srcIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcIpAddr_&0xff), (asic_acl.srcIpAddrMask_>>24), ((asic_acl.srcIpAddrMask_&0x00ff0000)>>16),
						((asic_acl.srcIpAddrMask_&0x0000ff00)>>8), (asic_acl.srcIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tTos:%x  TosM:%x  sportL:%d  sportU:%d  dportL:%d  dportU:%d\n",
						asic_acl.tos_, asic_acl.tosMask_, asic_acl.udpSrcPortLB_, asic_acl.udpSrcPortUB_,
						asic_acl.udpDstPortLB_, asic_acl.udpDstPortUB_
					);
				break;				

			case RTL8651_ACL_IFSEL:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "UDP", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tgidxSel: %x\n", asic_acl.gidxSel_);
				break;
			case RTL8651_ACL_SRCFILTER:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Source Filter", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.srcFilterMac_.octet[0], asic_acl.srcFilterMac_.octet[1], asic_acl.srcFilterMac_.octet[2], 
						asic_acl.srcFilterMac_.octet[3], asic_acl.srcFilterMac_.octet[4], asic_acl.srcFilterMac_.octet[5],
						asic_acl.srcFilterMacMask_.octet[0], asic_acl.srcFilterMacMask_.octet[1], asic_acl.srcFilterMacMask_.octet[2],
						asic_acl.srcFilterMacMask_.octet[3], asic_acl.srcFilterMacMask_.octet[4], asic_acl.srcFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tsvidx: %d   svidxM: %x   sport: %d   sportM: %x   ProtoType: %x\n",
						asic_acl.srcFilterVlanIdx_, asic_acl.srcFilterVlanIdxMask_, asic_acl.srcFilterPort_, asic_acl.srcFilterPortMask_,
						(asic_acl.srcFilterIgnoreL3L4_==TRUE? 2: (asic_acl.srcFilterIgnoreL4_ == 1? 1: 0))
						);
				len += sprintf(page+len, "\tsip: %d.%d.%d.%d   sipM: %d.%d.%d.%d\n", (asic_acl.srcFilterIpAddr_>>24),
						((asic_acl.srcFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddr_&0xff), (asic_acl.srcFilterIpAddrMask_>>24),
						((asic_acl.srcFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsportL: %d   sportU: %d\n", asic_acl.srcFilterPortLowerBound_, asic_acl.srcFilterPortUpperBound_);
				break;

			case RTL8652_ACL_SRCFILTER_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Source Filter(IP RANGE)", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tSMAC: %x:%x:%x:%x:%x:%x  SMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.srcFilterMac_.octet[0], asic_acl.srcFilterMac_.octet[1], asic_acl.srcFilterMac_.octet[2], 
						asic_acl.srcFilterMac_.octet[3], asic_acl.srcFilterMac_.octet[4], asic_acl.srcFilterMac_.octet[5],
						asic_acl.srcFilterMacMask_.octet[0], asic_acl.srcFilterMacMask_.octet[1], asic_acl.srcFilterMacMask_.octet[2],
						asic_acl.srcFilterMacMask_.octet[3], asic_acl.srcFilterMacMask_.octet[4], asic_acl.srcFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tsvidx: %d   svidxM: %x   sport: %d   sportM: %x   ProtoType: %x\n",
						asic_acl.srcFilterVlanIdx_, asic_acl.srcFilterVlanIdxMask_, asic_acl.srcFilterPort_, asic_acl.srcFilterPortMask_,
						(asic_acl.srcFilterIgnoreL3L4_==TRUE? 2: (asic_acl.srcFilterIgnoreL4_ == 1? 1: 0))
						);
				len += sprintf(page+len, "\tsipU: %d.%d.%d.%d   sipL: %d.%d.%d.%d\n", (asic_acl.srcFilterIpAddr_>>24),
						((asic_acl.srcFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddr_&0xff), (asic_acl.srcFilterIpAddrMask_>>24),
						((asic_acl.srcFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.srcFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.srcFilterIpAddrMask_&0xff)
						);
				len += sprintf(page+len, "\tsportL: %d   sportU: %d\n", asic_acl.srcFilterPortLowerBound_, asic_acl.srcFilterPortUpperBound_);
				break;

			case RTL8651_ACL_DSTFILTER:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Deatination Filter", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.dstFilterMac_.octet[0], asic_acl.dstFilterMac_.octet[1], asic_acl.dstFilterMac_.octet[2], 
						asic_acl.dstFilterMac_.octet[3], asic_acl.dstFilterMac_.octet[4], asic_acl.dstFilterMac_.octet[5],
						asic_acl.dstFilterMacMask_.octet[0], asic_acl.dstFilterMacMask_.octet[1], asic_acl.dstFilterMacMask_.octet[2],
						asic_acl.dstFilterMacMask_.octet[3], asic_acl.dstFilterMacMask_.octet[4], asic_acl.dstFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tdvidx: %d   dvidxM: %x  ProtoType: %x   dportL: %d   dportU: %d\n",
						asic_acl.dstFilterVlanIdx_, asic_acl.dstFilterVlanIdxMask_, 
						(asic_acl.dstFilterIgnoreL3L4_==TRUE? 2: (asic_acl.dstFilterIgnoreL4_ == 1? 1: 0)), 
						asic_acl.dstFilterPortLowerBound_, asic_acl.dstFilterPortUpperBound_
						);
				len += sprintf(page+len, "\tdip: %d.%d.%d.%d   dipM: %d.%d.%d.%d\n", (asic_acl.dstFilterIpAddr_>>24),
						((asic_acl.dstFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddr_&0xff), (asic_acl.dstFilterIpAddrMask_>>24),
						((asic_acl.dstFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddrMask_&0xff)
						);
				break;
			case RTL8652_ACL_DSTFILTER_IPRANGE:
				len += sprintf(page+len, " [%d] rule type: %s   rule action: %s\n", acl_start, "Deatination Filter(IP Range)", actionT[asic_acl.actionType_]);
				len += sprintf(page+len, "\tDMAC: %x:%x:%x:%x:%x:%x  DMACM: %x:%x:%x:%x:%x:%x\n", 
						asic_acl.dstFilterMac_.octet[0], asic_acl.dstFilterMac_.octet[1], asic_acl.dstFilterMac_.octet[2], 
						asic_acl.dstFilterMac_.octet[3], asic_acl.dstFilterMac_.octet[4], asic_acl.dstFilterMac_.octet[5],
						asic_acl.dstFilterMacMask_.octet[0], asic_acl.dstFilterMacMask_.octet[1], asic_acl.dstFilterMacMask_.octet[2],
						asic_acl.dstFilterMacMask_.octet[3], asic_acl.dstFilterMacMask_.octet[4], asic_acl.dstFilterMacMask_.octet[5]
						);
				len += sprintf(page+len, "\tdvidx: %d   dvidxM: %x  ProtoType: %x   dportL: %d   dportU: %d\n",
						asic_acl.dstFilterVlanIdx_, asic_acl.dstFilterVlanIdxMask_, 
						(asic_acl.dstFilterIgnoreL3L4_==TRUE? 2: (asic_acl.dstFilterIgnoreL4_ == 1? 1: 0)), 
						asic_acl.dstFilterPortLowerBound_, asic_acl.dstFilterPortUpperBound_
						);
				len += sprintf(page+len, "\tdipU: %d.%d.%d.%d   dipL: %d.%d.%d.%d\n", (asic_acl.dstFilterIpAddr_>>24),
						((asic_acl.dstFilterIpAddr_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddr_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddr_&0xff), (asic_acl.dstFilterIpAddrMask_>>24),
						((asic_acl.dstFilterIpAddrMask_&0x00ff0000)>>16), ((asic_acl.dstFilterIpAddrMask_&0x0000ff00)>>8),
						(asic_acl.dstFilterIpAddrMask_&0xff)
					);
				break;

				default:
					len += sprintf(page+len, "asic_acl.ruleType_(0x%x)\n", asic_acl.ruleType_);

		}


				/* Action type */
		switch (asic_acl.actionType_) 
		{

			case RTL8651_ACL_PERMIT: /* 0x00 */
			case RTL8651_ACL_REDIRECT: /* 0x01 */
			case RTL8651_ACL_CPU: /* 0x03 */
			case RTL8651_ACL_DROP: /* 0x02, 0x04 */
			case RTL8651_ACL_DROP_LOG: /* 0x05 */
			case RTL8651_ACL_MIRROR: /* 0x06 */
			case RTL8651_ACL_REDIRECT_PPPOE: /* 0x07 */
			case RTL8651_ACL_MIRROR_KEEP_MATCH: /* 0x09 */
				len += sprintf(page+len, "\tdvidx: %d   hp: %d   pppoeIdx: %d   nxtHop:%d  ", asic_acl.dvid_, asic_acl.priority_,
						asic_acl.pppoeIdx_, asic_acl.nextHop_);
				break;

			case RTL8651_ACL_POLICY: /* 0x08 */
				len += sprintf(page+len, "\thp: %d   nxtHopIdx: %d  ", asic_acl.priority_, asic_acl.nhIndex);
				break;

			case RTL8651_ACL_PRIORITY: /* 0x08 */
				len += sprintf(page+len, "\tprioirty: %d   ", asic_acl.priority) ;
				break;

			case RTL8651_ACL_DROP_RATE_EXCEED_PPS: /* 0x0a */
			case RTL8651_ACL_LOG_RATE_EXCEED_PPS: /* 0x0b */
			case RTL8651_ACL_DROP_RATE_EXCEED_BPS: /* 0x0c */
			case RTL8651_ACL_LOG_RATE_EXCEED_BPS: /* 0x0d */
				len += sprintf(page+len, "\trlIdx: %d  ", asic_acl.rlIndex);
				break;
			default: 
				;
			
			}
			len += sprintf(page+len, "pktOpApp: %d\n", asic_acl.pktOpApp);
			
		}

#endif

		if (outRule == FALSE) 
		{
			acl_start = asic_intf.outAclStart; acl_end = asic_intf.outAclEnd;
			outRule = TRUE;
			goto again;
		}
	}

	if (len <= off+count) *eof = 1;
	*start = page + off;
	len -= off;
	if (len>count)
		len = count;
	if (len<0)
	  	len = 0;

	return len;
}

static int32 acl_write( struct file *filp, const char *buff,unsigned long len, void *data )
{

#if RTL_LAYERED_DRIVER_DEBUG
	char 	tmpbuf[32];
	int32 testNo;
	
	if (buff && !copy_from_user(tmpbuf, buff, len)) 
	{
		tmpbuf[len] = '\0';
		testNo = tmpbuf[0]-'0';		
		rtl865x_acl_test(testNo);
	}
#endif
	return len;
}

#endif

int acl_all_show(struct seq_file *s, void *v)
{
	rtl865x_AclRule_t asic_acl;
	uint32 acl_start;

	
	printk("%s\n", "ASIC ACL Table:");


	for(acl_start=0; acl_start<RTL8651_ACLHWTBL_SIZE ;acl_start++)	
	{
		if ( _rtl865x_getAclFromAsic(acl_start, &asic_acl) == FAILED)
			rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);	
		
		rtl865x_showACL(&asic_acl);		
	}

	return 0;
	
}


int acl_show(struct seq_file *s, void *v)
{

	rtl865x_AclRule_t asic_acl;
	rtl865x_tblAsicDrv_intfParam_t asic_intf;
	uint32 acl_start, acl_end;

	uint16 vid;
	int8 outRule;

	
	printk("%s\n", "ASIC ACL Table:");
	for(vid=0; vid<8; vid++ ) 
	{
		/* Read VLAN Table */
		if (rtl8651_getAsicNetInterface(vid, &asic_intf) == FAILED)
			continue;
		if (asic_intf.valid==FALSE)
			continue;

		outRule = FALSE;
		acl_start = asic_intf.inAclStart; 
		acl_end = asic_intf.inAclEnd;
		printk("	\nacl_start(%d), acl_end(%d)", acl_start, acl_end);
	again:
		if (outRule == FALSE)
			printk("\n<<Ingress Rule for Netif  %d: (VID %d)>>\n", vid,asic_intf.vid);
		else
			printk("\n<<Egress Rule for Netif %d (VID %d)>>:\n", vid,asic_intf.vid);

		for(; acl_start<= acl_end;acl_start++)
		{
			if ( _rtl865x_getAclFromAsic(acl_start, &asic_acl) == FAILED)
				rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
			if(asic_acl.pktOpApp_ == 0)
				continue;

			rtl865x_showACL(&asic_acl);

			#if defined(CONFIG_RTL_HWNAT_TESTMODEL)
			{
				uint32 *entryAddr;
				extern uint32 _rtl8651_asicTableSize[];
				entryAddr = (uint32 *) ((uint32) rtl8651_asicTableAccessAddrBase(TYPE_ACL_RULE_TABLE) + (acl_start<<5 /*RTL8651_ASICTABLE_ENTRY_LENGTH*/) ) ;
				#if 0
				printk("\n[%d]ADDR:0x%p \n",acl_start,entryAddr);
				printk("%08x %08x %08x %08x\n",*(entryAddr + 0),*(entryAddr + 1),*(entryAddr + 2),*(entryAddr + 3));
				printk("%08x %08x %08x %08x\n",*(entryAddr + 4),*(entryAddr + 5),*(entryAddr + 6),*(entryAddr + 7));
				if(_rtl8651_asicTableSize[TYPE_ACL_RULE_TABLE]>8){
					printk("[>256]ADDR:0x%p \n",entryAddr+8192);
					printk("%08x %08x %08x \n",*(entryAddr + 8192),*(entryAddr + 8193),*(entryAddr + 8194));
				}
				printk("\n");
				#endif
			}
			#endif

			
		}	
		

		if (outRule == FALSE) 
		{
			acl_start = asic_intf.outAclStart; acl_end = asic_intf.outAclEnd;
			outRule = TRUE;
			goto again;
		}

		#if defined(CONFIG_RTL_MULTI_WAN_SHARE_ACL)
		if(vid > 0)
			break;
		#endif
	}
	
	/* default ACL */
	printk("\n<<Deault ACL rules>>\n");
	if ( _rtl865x_getAclFromAsic(RTL865X_ACL_MAX_NUMBER, &asic_acl) == FAILED)
		rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
	rtl865x_showACL(&asic_acl);
	if ( _rtl865x_getAclFromAsic(RTL865X_ACL_MAX_NUMBER+1, &asic_acl) == FAILED)
		rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
	rtl865x_showACL(&asic_acl);
	if ( _rtl865x_getAclFromAsic(RTL865X_ACL_MAX_NUMBER+2, &asic_acl) == FAILED)
		rtlglue_printf("=============%s(%d): get asic acl rule error!\n",__FUNCTION__, __LINE__);
	rtl865x_showACL(&asic_acl);
	return 0;
}

int acl_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, acl_show, NULL));
}

struct file_operations acl_single_seq_file_operations = {
        .open           = acl_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

int acl_all_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, acl_all_show, NULL));
}


struct file_operations acl_all_single_seq_file_operations = {
        .open           = acl_all_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

//#ifdef CONFIG_RTL_IGMP_SNOOPING
#if 0 /*move to net/bridge/br.c*/
extern int igmp_show(struct seq_file *s, void *v);


int igmp_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, igmp_show, NULL));
}

struct file_operations igmp_single_seq_file_operations = {
        .open           = igmp_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

int priority_decision_show(struct seq_file *s, void *v)
{	
	uint32	regData;
	uint8 	port,queue,acl_priotity,priority_8021p;	

	printk("\n----------------------- Priority policy's weight ------------------------\n");	
	regData = READ_MEM32(QIDDPCR);
	printk("NAPT[%d] ACL[%d] DSCP[%d] 8021Q[%d] PortBase[%d]\n",
		(regData & NAPT_PRI_MASK) >> NAPT_PRI_OFFSET, 
		(regData & ACL_PRI_MASK) >> ACL_PRI_OFFSET, 
		(regData & DSCP_PRI_MASK) >> DSCP_PRI_OFFSET, 
		(regData & BP8021Q_PRI_MASK) >> BP8021Q_PRI_OFFSET, 
		(regData & PBP_PRI_MASK) >> PBP_PRI_OFFSET);

	printk("\n----------------------- Acl priority, Qidx mapping ------------------------\n");
	for(queue=0;queue<RTL8651_OUTPUTQUEUE_SIZE;queue++)
	{


/*queueModify Boyce 2014-06-18*/
#if defined(CONFIG_RTL_8685_8PRIQUE)
		if((queue+1) ==QNUM7 )
		{
			regData = READ_MEM32(UPTCMCR6);
		}else if ((queue+1) ==QNUM8)
		{
			regData = READ_MEM32(UPTCMCR7);
		}else{
			regData = READ_MEM32(UPTCMCR0+(queue<<2));
		}
#else
		regData = READ_MEM32(UPTCMCR0+(queue<<2));
#endif

		printk("Queue number %d:\n", (queue+1));
		printk("Piority[0~7] Mapping to Queue[ %d %d %d %d %d %d %d %d ]\n",
			regData&0x7, (regData>>3)&0x7, (regData>>6)&0x7, (regData>>9)&0x7, 
			(regData>>12)&0x7, (regData>>15)&0x7, (regData>>18)&0x7, (regData>>21)&0x7);
	}

	printk("\n--------------input pkt's 802.1p , Acl priority mapping -------------\n");
	for(priority_8021p=PRI0;priority_8021p<=PRI7;priority_8021p++)
	{
		enum PRIORITYVALUE acl_priority;
		rtl8651_getAsicDot1qAbsolutelyPriority(priority_8021p,&acl_priority);	
		printk("802.1p=%d    acl_priority=%d\n",priority_8021p,acl_priority);
	}
	printk("\n");
	

	printk("\n----------------output pkt's 802.1p Remark info--------------------\n");	
	
	regData = READ_MEM32(RLRC);
	printk("Remarking layer : %s%s%s \n",(regData&RMLC_8021P_L4)?"L4 ":""
		,(regData&RMLC_8021P_L3)?"L3 ":"",(regData&RMLC_8021P_L2)?"L2":"");
	
	printk("Enable port :");
	regData = READ_MEM32(RMCR1P);
	for(port = PHY0 ; port <= PHY5 ; port++)
	{
		if(regData & (1<<RM1P_EN_OFFSET<< (port-PHY0)) )
			printk("p%d ",port-PHY0);
	}
	for(port = EXT1 ; port <= EXT3 ; port++)
	{
		if(regData & (1<<RM1P_EN_OFFSET << (PHY5-PHY0+1) << (port-EXT1)) )
			printk("ext%d ",port-EXT1+1);
	}
	printk("\n");	

	for(acl_priotity=0;acl_priotity<TOTAL_VLAN_PRIORITY_NUM;acl_priotity++)
	{
		uint8 value_8021p;
		regData = READ_MEM32(RMCR1P);
		value_8021p = (regData>>(3*acl_priotity))&0x7;
		printk("ACL priority %d:  b'%s%s%s\n",acl_priotity,(value_8021p&0x4)?"1":"0",(value_8021p&0x2)?"1":"0",(value_8021p&0x1)?"1":"0");
	}


	printk("\n----------------output pkt's DSCP Remark info--------------------\n");	
	
	regData = READ_MEM32(RLRC);
	printk("Remarking layer : %s%s%s \n",(regData&RMLC_DSCP_L4)?"L4 ":""
		,(regData&RMLC_DSCP_L3)?"L3 ":"",(regData&RMLC_DSCP_L2)?"L2":"");
	
	printk("Enable port :");
	regData = READ_MEM32(DSCPRM1);
	for(port = PHY0 ; port <= PHY5 ; port++)
	{
		if(regData & (1<<DSCPRM_EN_OFFSET<< (port-PHY0)) )
			printk("p%d ",port-PHY0);
	}
	for(port = EXT1 ; port <= EXT2 ; port++)
	{
		if(regData & (1<<DSCPRM_EN_OFFSET << (PHY5-PHY0+1) << (port-EXT1)) )
			printk("ext%d ",port-EXT1+1);
	}
	regData = READ_MEM32(DSCPRM0);
	{
		if(regData & RM1P_EN_8 )
			printk("ext%d ",EXT3-EXT1+1);
	}
	printk("\n");	
	

	for(acl_priotity=0;acl_priotity<=4;acl_priotity++)
	{
		uint8 value_dscp;
		regData = READ_MEM32(DSCPRM0);
		value_dscp = (regData>>(6*acl_priotity))&0x3f;
		printk("ACL priority %d:  b'%s%s%s%s%s%s\n",acl_priotity,(value_dscp&0x20)?"1":"0",(value_dscp&0x10)?"1":"0",(value_dscp&0x08)?"1":"0"
			,(value_dscp&0x04)?"1":"0",(value_dscp&0x02)?"1":"0",(value_dscp&0x01)?"1":"0");
	}
	for(acl_priotity=5;acl_priotity<TOTAL_VLAN_PRIORITY_NUM;acl_priotity++)
	{
		uint8 value_dscp;
		regData = READ_MEM32(DSCPRM1);
		value_dscp = (regData>>(6*(acl_priotity-5)))&0x3f;
		printk("ACL priority %d:  b'%s%s%s%s%s%s\n",acl_priotity,(value_dscp&0x20)?"1":"0",(value_dscp&0x10)?"1":"0",(value_dscp&0x08)?"1":"0"
			,(value_dscp&0x04)?"1":"0",(value_dscp&0x02)?"1":"0",(value_dscp&0x01)?"1":"0");
	}


	printk("\n----------------------- Port setting------------------------\n");	
	for(port=PHY0;port<=PHY5;port++)
	{		
		uint32 queue_number,remark_1p_enalbe,remark_dscp_enalbe;
		
		
		regData = READ_MEM32(QNUMCR);
		rtl8651_getAsicOutputQueueNumber(port,&queue_number);
		
		regData = READ_MEM32(RMCR1P);	
		remark_1p_enalbe = regData & (1<<RM1P_EN_OFFSET<< (port-PHY0));
		
		regData = READ_MEM32(DSCPRM1);	
		remark_dscp_enalbe = regData & (1<<DSCPRM_EN_OFFSET<< (port-PHY0));

		
		printk("[  Port  %d ] \n", port);
		printk("Queue number:	%d\n", queue_number);
		printk("802.1p Remark:	%s\n", remark_1p_enalbe?"Enable":"Disabled");
		printk("dscp    Remark:	%s\n", remark_dscp_enalbe?"Enable":"Disabled");
		printk("Port base ACL priority  : %d\n",rtl8651_getAsicPortDefaultPriority(port));

		for(acl_priotity=0;acl_priotity<TOTAL_VLAN_PRIORITY_NUM;acl_priotity++)
		{
			int queue_idx;
			uint32 remark_8021p;
			uint32 remark_dscp;
			uint32 flow_control;
			uint32 data0, data1;
			

/*queueModify Boyce 2014-06-18*/
#if defined(CONFIG_RTL_8685_8PRIQUE)
		if(queue_number==QNUM7){
			regData = READ_MEM32(UPTCMCR6);	
		}else if (queue_number==QNUM8){
			regData = READ_MEM32(UPTCMCR7);	

		}else{
			regData = READ_MEM32(UPTCMCR0+((queue_number-1)<<2));	
		}
			queue_idx = (regData>>(acl_priotity*3))&0x7;	
#else
			regData = READ_MEM32(UPTCMCR0+((queue_number-1)<<2));			
			queue_idx = (regData>>(acl_priotity*3))&0x7;	
#endif
			
			regData = READ_MEM32(RMCR1P);
			remark_8021p = (regData>>(acl_priotity*3))&0x7;

			if(acl_priotity<=4)
			{
				regData = READ_MEM32(DSCPRM0);
				remark_dscp = (regData>>(acl_priotity*6))&0x3f;
			}
			else
			{
				regData = READ_MEM32(DSCPRM1);
				remark_dscp = (regData>>((acl_priotity-5)*6))&0x3f;
			}
			
			/* Info of acl_priority mapping */
			printk("ACL priority %d <-----> Queue idx %d   ", acl_priotity,queue_idx);
			if(remark_1p_enalbe)
				printk("802.1p Remark:0x%X   ", remark_8021p);
			if(remark_dscp_enalbe)
				printk("DSCP Remark:0x%X ", remark_dscp);
			printk("\n");	

			/* Info of Queue */
			rtl8651_getAsicQueueFlowControlConfigureRegister(port, queue_idx, &flow_control);
			printk("	==>Queue%d Flow Control %s | ", queue_idx, flow_control?"Enabled":"Disabled");

			rtl8651_getAsicQueueWeight(port, queue_idx, &data0, &data1);
			if (data0 == STR_PRIO)			
				printk("Type: STR\n");			
			else			
				printk("Type: WFQ [weight:%d]\n", data1+1);			
			
			regData = READ_MEM32(P0Q0RGCR+(queue_idx<<2)+((port*6)<<2));
			data1 = (regData&L1_MASK)>>L1_OFFSET;

			if(data1==(L1_MASK>>L1_OFFSET))			
				printk("	    BurstSize UnLimit | ");			
			else			
				printk("	    BurstSize[%dKbps] | ", data1);			

			data0 = (regData&APR_MASK)>>APR_OFFSET;
			data1 = (regData&PPR_MASK)>>PPR_OFFSET;
			if(data0!=(APR_MASK>>APR_OFFSET))
			{
				data0++;
				if (data0<16)
					printk("Engress: avgRate[%dKbps], peakRate[%d]\n", data0<<6, 1<<data1);
				else
					printk("Engress: avgRate[%d.%3dMbps], peakRate[%d]\n", data0>>4, (data0&0xf)<<6, 1<<data1);
			}
			else
				printk("Egress: avgRate & peakRateFullSpeed\n");
			
		}		
	
	}	

	return 0;
}


int priority_decision_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, priority_decision_show, NULL));
}


struct file_operations priority_decision_single_seq_file_operations = {
        .open           = priority_decision_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 portIsolation_read( struct seq_file* s, void* v )
{
	int val[3];
	int phyPortMember[6];
	int extPortMember[3];
	int i;

	seq_printf(s, "Usage:\n   echo <port> <member port mask> > /proc/rtl865x/portIsolation \n");
	seq_printf(s, "   where port value range from 0~5 is for physical port 0~5, 7~9 is for extension port 1~3.\n");

	val[0] = READ_MEM32(PIR0);
	val[1] = READ_MEM32(PIR1);
	val[2] = READ_MEM32(PIR2);
	
	phyPortMember[0] = val[0]&0x1ff;
	phyPortMember[1] = (val[0]>>10)&0x1ff;
	phyPortMember[2] = (val[0]>>20)&0x1ff;
	phyPortMember[3] = val[1]&0x1ff;
	phyPortMember[4] = (val[1]>>10)&0x1ff;
	phyPortMember[5] = (val[1]>>20)&0x1ff;
	extPortMember[0] = val[2]&0x1ff;
	extPortMember[1] = (val[2]>>10)&0x1ff;
	extPortMember[2] = (val[2]>>20)&0x1ff;

	seq_printf(s, "\n[Port Isolation Setting]\n");
	for(i = PHY0 ;i < CPU ; i++)
		seq_printf(s, "port:%d member[0x%x] \n",i,phyPortMember[i]);
	for(i = EXT1 ; i <= EXT3 ; i++)
		seq_printf(s, "extension port:%d member[0x%x] \n",i-CPU,extPortMember[i-CPU-1]);

	return PROC_READ_RETURN_VALUE;
}

static int32 portIsolation_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	int port,member;
	int reg,value;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);

		if((port < PHY0) || (port > EXT3) || (port == CPU))
		{
			printk("[Input Error] port[%d] incorrect!\n",port);
			return FAILED;
		}

		/*member*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		member = simple_strtol(tokptr,NULL,0);

		if((member < 0) || (member > 0x1ff))
		{
			printk("[Input Error] member[0x%x] incorrect!\n",member);
			return FAILED;
		}
		
		if(port<PHY3)
			reg = PIR0;
		else if(port<CPU)
			reg = PIR1;
		else
			reg = PIR2;

		value = READ_MEM32(reg);
		if(port>=EXT1 && port<=EXT3)
		{
			value &= ~(0x1ff<<(((port-1)%3)*10));
			value |= (member&0x1ff)<<(((port-1)%3)*10);
		}
		else
		{
			value &= ~(0x1ff<<((port%3)*10));
			value |= (member&0x1ff)<<(((port%3)*10));
		}
		WRITE_MEM32(reg,value);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}

int port_isolation_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, portIsolation_read, NULL));
}

static ssize_t port_isolation_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return portIsolation_write (file, userbuf,count, off);
}

struct file_operations port_isolation_single_seq_file_operations = {
        .open           = port_isolation_single_open,
        .write		= port_isolation_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


#if	defined(CONFIG_RTL_HW_QOS_SUPPORT)
int sw_priority_decision_show(struct seq_file *s, void *v)
{	
	rtl865x_qosShowDebugInfo();			
	return 0;
}


int sw_priority_decision_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, sw_priority_decision_show, NULL));
}


struct file_operations sw_priority_decision_single_seq_file_operations = {
        .open           = sw_priority_decision_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosPrioritySource_read( struct seq_file* s, void* v )
{
	int val;
	seq_printf(s, "Usage:\n   echo <pri_of_port> <pri_of_1p> <pri_of_dscp> <pri_of_acl> <pri_of_napt> > /proc/rtl865x/qosPrioritySource\n\nPriority range from 0(lowest)~15(highest).\n");

	seq_printf(s, "##### QoS Priority Source Assignment Setting #####\n");
	val = READ_MEM32(QIDDPCR);
	seq_printf(s, "Priority Source Decision:\n Port[%d] 1p[%d] DSCP[%d] ACL[%d] NAPT[%d].\n",val&0xf,(val>>4)&0xf,(val>>8)&0xf,(val>>12)&0xf,(val>>16)&0xf);

	return PROC_READ_RETURN_VALUE;
}

static int32 qosPrioritySource_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	int portpri,dot1qpri,dscppri,aclpri,natpri;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*portpri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		portpri = simple_strtol(tokptr,NULL,0);

		if((portpri < 0) || (portpri > 0xF))
		{
			printk("[Input Error] portpri[%d] incorrect!\n",portpri);
			return FAILED;
		}

		/*dot1qpri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		dot1qpri = simple_strtol(tokptr,NULL,0);

		if((dot1qpri < 0) || (dot1qpri > 0xF))
		{
			printk("[Input Error] dot1qpri[%d] incorrect!\n",dot1qpri);
			return FAILED;
		}

		/*dscppri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		dscppri = simple_strtol(tokptr,NULL,0);

		if((dscppri < 0) || (dscppri > 0xF))
		{
			printk("[Input Error] dscppri[%d] incorrect!\n",dscppri);
			return FAILED;
		}	

		/*aclpri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		aclpri = simple_strtol(tokptr,NULL,0);

		if((aclpri < 0) || (aclpri > 0xF))
		{
			printk("[Input Error] aclpri[%d] incorrect!\n",aclpri);
			return FAILED;
		}
		
		/*natpri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		natpri = simple_strtol(tokptr,NULL,0);
		
		if((natpri < 0) || (natpri > 0xF))
		{
			printk("[Input Error] natpri[%d] incorrect!\n",natpri);
			return FAILED;
		}

		rtl8651_setAsicPriorityDecision(portpri,dot1qpri,dscppri,aclpri,natpri);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosPrioritySource_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosPrioritySource_read, NULL));
}


static ssize_t qosPriotirySource_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosPrioritySource_write (file, userbuf,count, off);
}



struct file_operations qosPrioritySource_operations = {
        .open           = qosPrioritySource_single_open,
        .write		    = qosPriotirySource_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qosQueueNum_read( struct seq_file* s, void* v )
{
	int j;
	seq_printf(s, "Usage:\n   echo <port> <#Queue> > /proc/rtl865x/qosQueueNum\n   Number Range from 1~6\n\n");

	seq_printf(s, "##### QoS Queue Number Setting #####\n");
	for(j=0;j<=CPU;j++)
	{
		enum QUEUENUM qnum=0;
		rtl8651_getAsicOutputQueueNumber(j,&qnum);
		seq_printf(s, "Port:%d QueueNumber:%d\n", j, qnum);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosQueueNum_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port;
	enum QUEUENUM qnum;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);
		if(port>CPU)
		{
			printk("[Input Error] Port[%d] incorrect!\n",port);
			return FAILED;
		}

		/*qnum*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		qnum = simple_strtol(tokptr,NULL,0);
		if((qnum<QNUM1) || (qnum>QNUM6)) goto errout;
		
		if(rtl8651_setAsicOutputQueueNumber(port,qnum)!=SUCCESS)
		{
			printk("[Error] Set Port[%d] QueueNumber[%d] failed!\n",port,qnum);
			return FAILED;
		}
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosQueueNum_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosQueueNum_read, NULL));
}


static ssize_t qosQueueNum_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosQueueNum_write (file, userbuf,count, off);
}

struct file_operations qosQueueNum_proc_fops = {
        .open           = qosQueueNum_single_open,
        .write		    = qosQueueNum_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qosPriToQueueMapping_read( struct seq_file* s, void* v )
{
	int i,j;
	int uptcmcr0;
	seq_printf(s, "Usage:\n   echo <intPri> <qid> > /proc/rtl865x/qosPriToQueueMapping\n   intPri from 0~7. qid from 0~5.\n\n");

	seq_printf(s, "-- QoS internal priority to Queue Mapping --\n");
	#if defined(CONFIG_RTL_8685_8PRIQUE)
	uptcmcr0 = READ_MEM32(UPTCMCR7);
	#else
	uptcmcr0 = READ_MEM32(UPTCMCR5);
	#endif
	for(j=0;j<PRIMAX;j++)
	{
		seq_printf(s, "IntPri:%d mapping to Queue%d\n",j,(uptcmcr0>>(j*3))&0x7);
	}

	for(i = CPU; i <= EXT3; i++)
	{
		unsigned int reg;
		if(i==CPU)
		{
			seq_printf(s, "-- [CPU] QoS internal priority to Queue Mapping --\n");
		}
		else
		{
			seq_printf(s, "-- [EXT:%d] QoS internal priority to Queue Mapping --\n",i-CPU);
		}
		reg = CPUQIDMCR0+((i-CPU)<<2);

		for(j=0;j<PRIMAX;j++)
		{
			seq_printf(s, "IntPri:%d mapping to Queue%d\n",j,((READ_MEM32(reg))>>(j<<2))&0x7);
		}
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosPriToQueueMapping_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 intPri;
	enum QUEUEID qid;
	enum QUEUENUM qnum;
	int i;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*intPri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		intPri = simple_strtol(tokptr,NULL,0);
		if(intPri>=PRIMAX)
		{
			printk("[Input Error] intPri[%d] incorrect!\n",intPri);
			return FAILED;
		}

		/*qid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		qid = simple_strtol(tokptr,NULL,0);
		#if defined(CONFIG_RTL_8685_8PRIQUE)
		if((qid<QUEUE0) || (qid>QUEUE7)) goto errout;
		for(qnum=QNUM1;qnum<=QNUM8;qnum++)
		{
			if(rtl8651_setAsicPriorityToQIDMappingTable(qnum,intPri,qid)!=SUCCESS)
			{
				printk("[Error] Set intPri[%d] mapping to Qid%d failed!\n",intPri,qid);
				return FAILED;
			}
		}
		#else
		if((qid<QUEUE0) || (qid>QUEUE5)) goto errout;
		for(qnum=QNUM1;qnum<=QNUM6;qnum++)
		{
			if(rtl8651_setAsicPriorityToQIDMappingTable(qnum,intPri,qid)!=SUCCESS)
			{
				printk("[Error] Set intPri[%d] mapping to Qid%d failed!\n",intPri,qid);
				return FAILED;
			}
		}
		#endif
		for(i = CPU; i <= EXT3; i++)
			rtl8651_setAsicCPUPriorityToQIDMappingTable(i,intPri,qid);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosPriToQueueMapping_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosPriToQueueMapping_read, NULL));
}


static ssize_t qosPriToQueueMapping_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosPriToQueueMapping_write (file, userbuf,count, off);
}


struct file_operations qosPriToQueueMapping_proc_fops = {
        .open           = qosPriToQueueMapping_single_open,
        .write		    = qosPriToQueueMapping_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qosWeight_read( struct seq_file* s, void* v )
{
	int i,j;
	seq_printf(s, "Usage:\n   echo <port> <weight_queue_0> <weight_queue_1> ... <weight_queue_5> > /proc/rtl865x/qosWeight\n	  Set weight_queue_n=0(n=0~5) to configure queue n as strictly priority scheduling.\n   The Rang of weight is 0~127.\n\n");

	seq_printf(s, "##### QoS Weight Scheduling Setting #####\n");
	for(j=0;j<=CPU;j++)
	{
		enum QUEUETYPE qtype=0;
		int weight=0;
		#if defined(CONFIG_RTL_8685_8PRIQUE)
		seq_printf(s, "Port:%d: Weight of Queue0~Queue7\n",j);
		for(i=QUEUE0;i<=QUEUE7;i++)
		#else
		seq_printf(s, "Port:%d: Weight of Queue0~Queue5\n",j);
		for(i=QUEUE0;i<=QUEUE5;i++)
		#endif
		{
			rtl8651_getAsicQueueWeight(j,i,&qtype,&weight);
			if(qtype == WFQ_PRIO)
				seq_printf(s, " <%d> ",weight+1);
			else
				seq_printf(s, " <%d> ",weight);
		}
		seq_printf(s, "\n\n");
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosWeight_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port,weight[QNUMMAX]={0},i;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);
		if(port>CPU)
		{
			printk("[Input Error] Port[%d] incorrect!\n",port);
			return FAILED;
		}

		/*weight*/
		#if defined(CONFIG_RTL_8685_8PRIQUE)
		for(i=QUEUE0;i<=QUEUE7;i++)
		#else
		for(i=QUEUE0;i<=QUEUE5;i++)
		#endif
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			weight[i] = simple_strtol(tokptr,NULL,0);
		}
		
		/* Set scheduling */
		#if defined(CONFIG_RTL_8685_8PRIQUE)
		for(i=QUEUE0;i<=QUEUE7;i++)
		#else
		for(i=QUEUE0;i<=QUEUE5;i++)
		#endif
		{
			int ret;
			if(weight[i]==0)
				ret = rtl8651_setAsicQueueWeight(port,i,STR_PRIO,0);
			else
				ret = rtl8651_setAsicQueueWeight(port,i,WFQ_PRIO,weight[i]);
				
			if(ret!=SUCCESS)
				printk("Config port[%d] queue[%d] weight failed!\n",port,i);
		}

	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosWeight_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosWeight_read, NULL));
}


static ssize_t qosWeight_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosWeight_write (file, userbuf,count, off);
}


struct file_operations qosWeight_proc_fops = {
        .open           = qosWeight_single_open,
        .write		    = qosWeight_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosPortBasedPriority_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "Usage:\n   echo <port> <intPri> > /proc/rtl865x/qosPortBasedPriority\n\n");
	
	seq_printf(s, "##### QoS Port mapping to internal priority Setting #####\n");
	for(i=0;i<RTL8651_PORT_NUMBER;i++)
		seq_printf(s, "Port%d default priority intPri[%d]\n", i, rtl8651_getAsicPortDefaultPriority(i));
	return PROC_READ_RETURN_VALUE;
}

static int32 qosPortBasedPriority_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port,intPri;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);
		if(port<0 || port>=RTL8651_PORT_NUMBER)
		{
			printk("[Input Error] port[%d] incorrect!\n",port);
			return -1;
		}
		
		/*intPri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		intPri = simple_strtol(tokptr,NULL,0);
		if(intPri<PRI0 || intPri>=PRIMAX)
		{
			printk("[Input Error] Internal Priority value[%d] incorrect!\n",intPri);
			return -1;
		}

		/* Set 1Q to queue mapping */
		if(rtl8651_setAsicPortDefaultPriority(port,intPri)!=SUCCESS)
		{
			printk("Config Port default priority failed!\n");
		}

	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosPortBasedPriority_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosPortBasedPriority_read, NULL));
}


static ssize_t qosPortBasedPriority_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosPortBasedPriority_write (file, userbuf, count, off);
}


struct file_operations qosPortBasedPriority_proc_fops = {
        .open           = qosPortBasedPriority_single_open,
        .write		    = qosPortBasedPriority_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qos1pRemapping_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "Usage:\n   echo <802.1p> <intPri> > /proc/rtl865x/qos1pRemapping\n\n");
	
	seq_printf(s, "##### QoS 1p remapping to internal priority Setting #####\n");
	for(i=PRI0;i<PRIMAX;i++)
	{
		enum PRIORITYVALUE  pri=0;
		rtl8651_getAsicDot1qAbsolutelyPriority(i,&pri);
		seq_printf(s, "1p[%d] mapping to intPri[%d]\n",i,pri);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qos1pRemapping_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 val1p,intPri;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*1p*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		val1p = simple_strtol(tokptr,NULL,0);
		if(val1p<PRI0 || val1p>=PRIMAX)
		{
			printk("[Input Error] 802.1p value[%d] incorrect!\n",val1p);
			return -1;
		}
		
		/*intPri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		intPri = simple_strtol(tokptr,NULL,0);
		if(intPri<PRI0 || intPri>=PRIMAX)
		{
			printk("[Input Error] Internal Priority value[%d] incorrect!\n",intPri);
			return -1;
		}

		/* Set 1Q to queue mapping */
		if(rtl8651_setAsicDot1qAbsolutelyPriority(val1p,intPri)!=SUCCESS)
		{
			printk("Config 802.1Q priority to linear priority Transfer mapping failed!\n");
		}

	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qos1pRemapping_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qos1pRemapping_read, NULL));
}


static ssize_t qos1pRemapping_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qos1pRemapping_write (file, userbuf, count, off);
}


struct file_operations qos1pRemapping_proc_fops = {
        .open           = qos1pRemapping_single_open,
        .write		    = qos1pRemapping_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qosDscpRemapping_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "Usage:\n   echo <DSCP> <intPri> > /proc/rtl865x/qosDscpRemapping\n\n Just L3/L34 packet forwarding will work.\n ");

	seq_printf(s, "##### QoS DSCP remapping to internal priority Setting #####\n");
	for(i=0;i<64;i++)
	{
		seq_printf(s, " DSCP[%d]->Pri%d ",i,(READ_MEM32(DSCPCR0+((i/0xa)<<2))>>((i%0xa)*3))&0x7);
		if((i%8)==7) seq_printf(s, "\n");
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosDscpRemapping_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 dscp,intPri,val;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*DSCP*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		dscp = simple_strtol(tokptr,NULL,0);
		if(dscp<0 || dscp>=64)
		{
			printk("[Input Error] dscp value[%d] incorrect!\n",dscp);
			return -1;
		}
		
		/*intPri*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		intPri = simple_strtol(tokptr,NULL,0);
		if(intPri<QUEUE0 || intPri>=QUEUEMAX)
		{
			printk("[Input Error] Internal priority value[%d] incorrect!\n",intPri);
			return -1;
		}

		/* Set 1Q to queue mapping */
		val = READ_MEM32(DSCPCR0+((dscp/0xa)<<2)) & ~(0x7<<((dscp%0xa)*3));
		WRITE_MEM32(DSCPCR0+((dscp/0xa)<<2),val | (intPri<<((dscp%0xa)*3)));

	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosDscpRemapping_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosDscpRemapping_read, NULL));
}


static ssize_t qosDscpRemapping_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosDscpRemapping_write (file, userbuf, count, off);
}


struct file_operations qosDscpRemapping_proc_fops = {
        .open           = qosDscpRemapping_single_open,
        .write		    = qosDscpRemapping_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qos1pRemarkEnable_read( struct seq_file* s, void* v )
{
	int i;
	int rmk;
	seq_printf(s, "Usage:\n   echo <port mask> > /proc/rtl865x/qos1pRemarkEnable\n\n");

	seq_printf(s, "##### QoS 1p Remarking Enable #####\n");
	for(i=PHY0;i<=CPU;i++)
	{
		rmk = ((READ_MEM32(RMCR1P)>>24)>>i)&0x1;
		seq_printf(s, "port[%d] 1p remarking [%s]\n",i,rmk?"Enabled":"Disabled");
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qos1pRemarkEnable_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 pmsk;
	int i;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*pmsk*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		pmsk = simple_strtol(tokptr,NULL,0);
		if(pmsk<0 || pmsk>=(0x1<<CPU))
		{
			printk("[Input Error] pmsk value[0x%x] incorrect!\n",pmsk);
			return -1;
		}

		for(i=PHY0;i<=CPU;i++)
		{
			if(pmsk & (0x1<<i))
				rtl8651_EnablePortRemark_8021p(i);
			else
				rtl8651_DisablePortRemark_8021p(i);
		}
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qos1pRemarkEnable_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qos1pRemarkEnable_read, NULL));
}


static ssize_t qos1pRemarkEnable_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qos1pRemarkEnable_write (file, userbuf, count, off);
}


struct file_operations qos1pRemarkEnable_proc_fops = {
        .open           = qos1pRemarkEnable_single_open,
        .write		    = qos1pRemarkEnable_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qos1pRemarkSetting_read( struct seq_file* s, void* v )
{
	int i;
	int rmk;
	seq_printf(s, "Usage:\n   echo <priority> <1p remark> > /proc/rtl865x/qos1pRemarkSetting\n\n");

	seq_printf(s, "##### QoS 1p Remarking Setting #####\n");
	for(i=PRI0;i<PRIMAX;i++)
	{
		rmk = ((READ_MEM32(RMCR1P)>>(i*3))&0x7);
		seq_printf(s, "Priority[%d] 1p remarking [%d]\n",i,rmk);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qos1pRemarkSetting_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 pri,rmk;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*priority*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		pri = simple_strtol(tokptr,NULL,0);
		if(pri<PRI0 || pri>=PRIMAX)
		{
			printk("[Input Error] pri value[%d] incorrect!\n",pri);
			return -1;
		}

		/*1p remarking*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		rmk = simple_strtol(tokptr,NULL,0);
		if(rmk<PRI0 || rmk>=PRIMAX)
		{
			printk("[Input Error] rmk value[%d] incorrect!\n",rmk);
			return -1;
		}

		WRITE_MEM32(RMCR1P,READ_MEM32(RMCR1P) | (rmk<<(pri*3)));
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qos1pRemarkSetting_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qos1pRemarkSetting_read, NULL));
}


static ssize_t qos1pRemarkSetting_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qos1pRemarkSetting_write (file, userbuf, count, off);
}


struct file_operations qos1pRemarkSetting_proc_fops = {
        .open           = qos1pRemarkSetting_single_open,
        .write		    = qos1pRemarkSetting_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosDscpRemarkEnable_read( struct seq_file* s, void* v )
{
	int i;
	int rmk;
	seq_printf(s, "Usage:\n   echo <port mask> > /proc/rtl865x/qosDscpRemarkEnable\n\n");

	seq_printf(s, "##### QoS DSCP Remarking Enable #####\n");
	for(i=PHY0;i<=CPU;i++)
	{
		rmk = ((READ_MEM32(DSCPRM1)>>23)>>i)&0x1;
		seq_printf(s, "port[%d] DSCP remarking [%s]\n",i,rmk?"Enabled":"Disabled");
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosDscpRemarkEnable_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 pmsk;
	int i;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*pmsk*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		pmsk = simple_strtol(tokptr,NULL,0);
		if(pmsk<0 || pmsk>=(0x1<<CPU))
		{
			printk("[Input Error] pmsk value[0x%x] incorrect!\n",pmsk);
			return -1;
		}

		for(i=PHY0;i<=CPU;i++)
		{
			if(pmsk & (0x1<<i))
				rtl8651_EnablePortRemark_dscp(i);
			else
				rtl8651_DisablePortRemark_dscp(i);
		}
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosDscpRemarkEnable_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosDscpRemarkEnable_read, NULL));
}


static ssize_t qosDscpRemarkEnable_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosDscpRemarkEnable_write (file, userbuf, count, off);
}


struct file_operations qosDscpRemarkEnable_proc_fops = {
        .open           = qosDscpRemarkEnable_single_open,
        .write		    = qosDscpRemarkEnable_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosDscpRemarkSetting_read( struct seq_file* s, void* v )
{
	int i;
	int rmk;
	seq_printf(s, "Usage:\n   echo <priority> <Dscp remark> > /proc/rtl865x/qosDscpRemarkSetting\n\n");

	seq_printf(s, "##### QoS DSCP Remarking Setting #####\n");
	for(i=PRI0;i<PRIMAX;i++)
	{
		if(i<=PRI4)
			rmk = ((READ_MEM32(DSCPRM0)>>(i*6))&0x3f);
		else
			rmk = ((READ_MEM32(DSCPRM1)>>((i-PRI5)*6))&0x3f);
		seq_printf(s, "Priority[%d] DSCP remarking [%d]\n",i,rmk);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosDscpRemarkSetting_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 pri,rmk;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*priority*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		pri = simple_strtol(tokptr,NULL,0);
		if(pri<PRI0 || pri>=PRIMAX)
		{
			printk("[Input Error] pri value[%d] incorrect!\n",pri);
			return -1;
		}

		/*DSCP remarking*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		rmk = simple_strtol(tokptr,NULL,0);
		if(rmk<0 || rmk>=64)
		{
			printk("[Input Error] rmk value[%d] incorrect!\n",rmk);
			return -1;
		}

		if(pri<=PRI4)
			WRITE_MEM32(DSCPRM0,(READ_MEM32(DSCPRM0)&(~(0x3f<<(pri*6)))) | (rmk<<(pri*6)));
		else
			WRITE_MEM32(DSCPRM1,(READ_MEM32(DSCPRM1)&(~(0x3f<<((pri-PRI5)*6)))) | (rmk<<((pri-PRI5)*6)));
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosDscpRemarkSetting_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, qosDscpRemarkSetting_read, NULL));
}


static ssize_t qosDscpRemarkSetting_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosDscpRemarkSetting_write (file, userbuf, count, off);
}


struct file_operations qosDscpRemarkSetting_proc_fops = {
        .open           = qosDscpRemarkSetting_single_open,
        .write		    = qosDscpRemarkSetting_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosQueueRateLimit_read( struct seq_file* s, void* v )
{
	int i,j;
#if defined(CONFIG_RTL_8685S_HWNAT)
	seq_printf(s, "Usage:\n   echo <port> <queue> <rate (in kbps)> > /proc/rtl865x/qosQueueRateLimit\n   The Step unit is 1 kbps.\n\n");
#else
	seq_printf(s, "Usage:\n   echo <port> <queue> <rate (in 64 kbps)> > /proc/rtl865x/qosQueueRateLimit\n	 The Step unit is 64 kbps.\n\n");
#endif
	seq_printf(s, "##### QoS Rate Limit Setting #####\n");
	for(i=PHY0;i<=CPU;i++)
	{
		uint32 pprTime,aprBurstSize,apr,rate;
		seq_printf(s, "Port:%d:\n",i);
		for(j=QUEUE0;j<QUEUEMAX;j++)
		{
			rtl8651_getAsicQueueRate(i,j,&pprTime,&aprBurstSize,&apr);
			#if defined(CONFIG_RTL_8685S_HWNAT)
			rate = apr;
			#else
			rate = (apr+1)*64;
			rate = (rate>1048576)?1028576:rate;
			#endif
			seq_printf(s, "Queue[%d] Rate[%d kbps]\n",j,rate);
		}
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosQueueRateLimit_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port,queue,rate;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);
		/*queue*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		queue = simple_strtol(tokptr,NULL,0);
		/*rate*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		rate = simple_strtol(tokptr,NULL,0);
		#if defined(CONFIG_RTL_8685S_HWNAT)
		if(rate==0) rate=1024*1024;
		rtl8651_setAsicQueueRate(port,queue,0,0,rate);
		#else
		if(rate==0) rate=0x3fff;
		else if((rate/64)<=0) rate=0;
		else rate=(rate/64)-1;
		rtl8651_setAsicQueueRate(port,queue,0,1,rate);
		#endif
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


int qosQueueRateLimit_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, qosQueueRateLimit_read, NULL));
}


static ssize_t qosQueueRateLimit_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosQueueRateLimit_write (file, userbuf, count, off);
}


struct file_operations qosQueueRateLimit_proc_fops = {
        .open           = qosQueueRateLimit_single_open,
        .write		= qosQueueRateLimit_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 qosEgressPortRateLimit_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "Usage:\n   echo <port> <rate (in kbps)> > /proc/rtl865x/qosEgressPortRateLimit\n   The Step unit is kbps.\n\n");

	seq_printf(s, "##### QoS Rate Limit Setting #####\n");
	for(i=PHY0;i<=CPU;i++)
	{
		uint32 rate;
		rtl8651_getAsicPortEgressBandwidth(i,&rate);
		seq_printf(s, "Port:%d Rate:%d kbps.\n",i,rate/1024);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosEgressPortRateLimit_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port,rate;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strncmp(tokptr,"help",4) || !strncmp(tokptr,"?",1))
        	{
			goto usage;
        	}
		port = simple_strtol(tokptr,NULL,0);
		/*rate*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		rate = simple_strtol(tokptr,NULL,0);

		if(rate <= 0 || rate >= (1024*1024*1024))
			rtl8651_setAsicPortEgressBandwidth(port,1024*1024*1024-1);
		else
			rtl8651_setAsicPortEgressBandwidth(port,rate*1024);
		return len;
	}
	else
	{
errout:
		printk("error input\n");
	}
usage:
	printk("Usage:\n");
	printk("  echo help|? > /proc/rtl865x/qosEgressPortRateLimit\n");
	printk("  echo <port> <rate> > /proc/rtl865x/qosEgressPortRateLimit\n");
	printk("    where rate is in kbps.\n");

	return len;
}


int qosEgressPortRateLimit_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, qosEgressPortRateLimit_read, NULL));
}


static ssize_t qosEgressPortRateLimit_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosEgressPortRateLimit_write (file, userbuf, count, off);
}


struct file_operations qosEgressPortRateLimit_proc_fops = {
        .open           = qosEgressPortRateLimit_single_open,
        .write		    = qosEgressPortRateLimit_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 qosIngressPortRateLimit_read( struct seq_file* s, void* v )
{
	int i;
	seq_printf(s, "Usage:\n   echo <port> <rate (in kbps)> > /proc/rtl865x/qosIngressPortRateLimit\n   The Step unit is kbps.\n\n");

	seq_printf(s, "##### QoS Rate Limit Setting #####\n");
	for(i=PHY0;i<=CPU;i++)
	{
		uint32 rate;
		rtl8651_getAsicPortIngressBandwidth(i,&rate);
		seq_printf(s, "Port:%d Rate:%d kbps.\n",i,rate);
	}
	return PROC_READ_RETURN_VALUE;
}

static int32 qosIngressPortRateLimit_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port,rate;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strncmp(tokptr,"help",4) || !strncmp(tokptr,"?",1))
        	{
			goto usage;
        	}
		port = simple_strtol(tokptr,NULL,0);
		/*rate*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		rate = simple_strtol(tokptr,NULL,0);

		if(rate<=0)
			rtl8651_setAsicPortIngressBandwidth(port,1000000);
		else
			rtl8651_setAsicPortIngressBandwidth(port,rate);
		return len;
	}
	else
	{
errout:
		printk("error input\n");
	}
usage:
	printk("Usage:\n");
	printk("  echo help|? > /proc/rtl865x/qosIngressPortRateLimit\n");
	printk("  echo <port> <rate> > /proc/rtl865x/qosIngressPortRateLimit\n");
	printk("    where rate is in kbps.\n");

	return len;
}

int qosIngressPortRateLimit_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, qosIngressPortRateLimit_read, NULL));
}


static ssize_t qosIngressPortRateLimit_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return qosIngressPortRateLimit_write (file, userbuf, count, off);
}


struct file_operations qosIngressPortRateLimit_proc_fops = {
        .open           = qosIngressPortRateLimit_single_open,
        .write		    = qosIngressPortRateLimit_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

extern void sw_qos_mark2prio_set_enable(int en);
extern void sw_qos_mark2prio_get_enable(int *en);
static int32 swqos_read( struct seq_file* s, void* v )
{
        int en;
	sw_qos_mark2prio_get_enable(&en);
        seq_printf(s,"S/W Qos:%s\n",en==1?"ENABLED":"DISABLED");
        return PROC_READ_RETURN_VALUE;
}

static int32 swqos_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
        char            tmpbuf[512];
        char            *strptr;
        char            *tokptr;
        uint32 en;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                /*port*/
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        goto errout;
                }
                en = simple_strtol(tokptr,NULL,0);
		sw_qos_mark2prio_set_enable(en);
        }
        else
        {
errout:
                printk("error input\n");
        }
	return len;
}


int swqos_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, swqos_read, NULL));
}


static ssize_t swqos_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return swqos_write (file, userbuf, count, off);
}


struct file_operations swqos_proc_fops = {
        .open           = swqos_single_open,
        .write		    = swqos_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

#endif

#ifdef CONFIG_RTL_LAYERED_DRIVER
int aclChains_show(struct seq_file *s, void *v)
{
#ifdef CONFIG_RTL_LAYERED_DRIVER_ACL
	rtl865x_show_allAclChains();
#endif
	return 0;
}

int aclChains_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, aclChains_show, NULL));
}

struct file_operations aclChains_single_seq_file_operations = {
        .open           = aclChains_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
int qosRule_show(struct seq_file *s, void *v)
{
	rtl865x_show_allQosAcl();
	return 0;
}

int qosRule_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, qosRule_show, NULL));
}

struct file_operations qosRule_single_seq_file_operations = {
        .open           = qosRule_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

#endif

static int32 hs_read(struct seq_file *s, void *v)
{
	hsb_param_t *hsb_r, dummy_hsb_r;
	hsa_param_t *hsa_r, dummy_hsa_r;
	ipaddr_t addr;
	char addr_s[100];

	hsb_r = &dummy_hsb_r;
	hsa_r = &dummy_hsa_r;
	memset((void*)hsb_r,0,sizeof(hsb_param_t));
	memset((void*)hsa_r,0,sizeof(hsa_param_t));
	
	rtl865xC_virtualMacGetHsb( hsb_r );
	{
		seq_printf(s,"HSB(");
		seq_printf(s,"\ttype:%d",hsb_r->type);
		
		seq_printf(s,"\tspa:%d",hsb_r->spa);
		seq_printf(s,"\tlen:%d",hsb_r->len);
		seq_printf(s,"\tvid :%d\n",hsb_r->vid);
		seq_printf(s,"\tpppoe:%d",hsb_r->pppoeif);
		
		/* Protocol contents */
		seq_printf(s,"\ttagif:%d\tpppoeId:%d",hsb_r->tagif,hsb_r->pppoeid);
		seq_printf(s,"\tethrtype:0x%04x\n",hsb_r->ethtype);
		seq_printf(s,"\tllc_other:%d\tsnap:%d\n",hsb_r->llcothr,hsb_r->snap);
		seq_printf(s,"\tda:%02x-%02x-%02x-%02x-%02x-%02x",hsb_r->da[0],hsb_r->da[1],hsb_r->da[2],hsb_r->da[3],hsb_r->da[4],hsb_r->da[5]);
		seq_printf(s,"\tsa:%02x-%02x-%02x-%02x-%02x-%02x\n",hsb_r->sa[0],hsb_r->sa[1],hsb_r->sa[2],hsb_r->sa[3],hsb_r->sa[4],hsb_r->sa[5]);
		
		addr = ntohl( hsb_r->sip);
		inet_ntoa_r(addr, addr_s);
		seq_printf(s,"\tsip:%s(hex:%08x)   ",addr_s,hsb_r->sip);
		seq_printf(s,"\tsprt:%d (hex:%x)\n ",(int)hsb_r->sprt,hsb_r->sprt);
		addr  = ntohl(hsb_r->dip);
		inet_ntoa_r(addr, addr_s);
		seq_printf(s,"\tdip:%s(hex:%08x) ",addr_s,hsb_r->dip);;		
		seq_printf(s,"\tdprt:%d(hex:%08x)\n",hsb_r->dprt,hsb_r->dprt);
		
		seq_printf(s,"\tipptl:%d,",(int)hsb_r->ipptl);
		seq_printf(s,"\tipflg:%d,",hsb_r->ipfg);
		seq_printf(s,"\tiptos:%d,",hsb_r->iptos);
		seq_printf(s,"\ttcpflg:%d\n",hsb_r->tcpfg);
		
		seq_printf(s,"\tdirtx:%d,",hsb_r->dirtx);
		seq_printf(s,"\tprtnmat:%d",hsb_r->patmatch);
	       
		seq_printf(s,"\tudp_nocs:%d",hsb_r->udpnocs);
		seq_printf(s,"\tttlst:0x%x\n",hsb_r->ttlst);

		
		seq_printf(s,"\thp:%d",hsb_r->hiprior);
		seq_printf(s,"\tl3csok:%d\tl4csok:%d\tipfragif:%d\n",hsb_r->l3csok,hsb_r->l4csok,hsb_r->ipfo0_n);
		
	 	seq_printf(s,"\textspa:%d",hsb_r->extspa);
		
#if defined(CONFIG_RTL_8685S_HWNAT)
		seq_printf(s,"\turlmch:%d\n",hsb_r->urlmch);


		seq_printf(s,"\t ipv4_opt:%d",hsb_r->ipv4_opt);
		seq_printf(s,"\t cpuTagIf:%d",hsb_r->cpuTagIf);
		seq_printf(s,"\t v6Ext:%d\n",hsb_r->v6Ext);
		seq_printf(s,"\t v6fragmOffs:%d",hsb_r->v6fragmOffs);	
		seq_printf(s,"\t v6Flag:%d",hsb_r->v6Flag);	
		seq_printf(s,"\t qpri:%d\n",hsb_r->qpri);	
		seq_printf(s,"\t ptpPkt:%d",hsb_r->ptpPkt);	
		seq_printf(s,"\t ptpVer:%d",hsb_r->ptpVer);	
		seq_printf(s,"\t ptpTyp:%d",hsb_r->ptpTyp);	
		seq_printf(s,"\t ipVerFirst:%d\n",hsb_r->ipVerFirst);	

		seq_printf(s,"\t Sipv6:\t%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\n"
		                ,hsb_r->v6Sip.s6_addr32[0]>>16,hsb_r->v6Sip.s6_addr32[0]&0xFFFF
		        		,hsb_r->v6Sip.s6_addr32[1]>>16,hsb_r->v6Sip.s6_addr32[1]&0xFFFF
		        		,hsb_r->v6Sip.s6_addr32[2]>>16,hsb_r->v6Sip.s6_addr32[2]&0xFFFF
		        		,hsb_r->v6Sip.s6_addr32[3]>>16,hsb_r->v6Sip.s6_addr32[3]&0xFFFF);		

		seq_printf(s,"\t Dipv6:\t%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\n"
						,hsb_r->v6Dip.s6_addr32[0]>>16,hsb_r->v6Dip.s6_addr32[0]&0xFFFF
						,hsb_r->v6Dip.s6_addr32[1]>>16,hsb_r->v6Dip.s6_addr32[1]&0xFFFF
						,hsb_r->v6Dip.s6_addr32[2]>>16,hsb_r->v6Dip.s6_addr32[2]&0xFFFF
						,hsb_r->v6Dip.s6_addr32[3]>>16,hsb_r->v6Dip.s6_addr32[3]&0xFFFF);	
		
		seq_printf(s,"\t v6HopLimit:%d",hsb_r->v6HopLimit);
		seq_printf(s,"\t v6TafficClass:%d",hsb_r->v6TafficClass);
		seq_printf(s,"\t v6FlowLabel:%d",hsb_r->v6FlowLabel);
		seq_printf(s,"\t v6NxtHdr:%d\n",hsb_r->v6NxtHdr);
		seq_printf(s,"\t v4PktHdr:%d",hsb_r->v4PktHdr);
		seq_printf(s,"\t v6PktHdr:%d",hsb_r->v6PktHdr);
		seq_printf(s,"\t innerIpLen:%d",hsb_r->innerIpLen);
		if(IS_AFTER_RL6405)
		{
			seq_printf(s,"\t tunnelLen:%d\n",hsb_r->tunnelLen);
			seq_printf(s,"\t l3ChecksumOfflad:%d l4ChecksumOfflad:%d  innIpHeaderLen:%d \n\t swredPktFlag:%d  swredPktFlag:%d",
							hsb_r->l3ChecksumOfflad,hsb_r->l4ChecksumOfflad,hsb_r->innIpHeaderLen,hsb_r->swredPktFlag,hsb_r->swredPktType);
			seq_printf(s,"  l3Checksum:%d l4Checksum:%d \n)\n",
							hsb_r->l3Checksum,hsb_r->l4Checksum);
		}
		else

		{
			seq_printf(s,"\t tunnelLen:%d\n)\n",hsb_r->tunnelLen);
		}	


#else /* CONFIG_RTL_8685S_HWNAT */
		seq_printf(s,"\turlmch:%d\n)\n",hsb_r->urlmch);

#endif /* CONFIG_RTL_8685S_HWNAT */

	}

	rtl865xC_virtualMacGetHsa( hsa_r );
	{
		seq_printf(s,("HSA("));
		seq_printf(s,"\tmac:%02x-%02x-%02x-%02x-%02x-%02x\n",hsa_r->nhmac[0],hsa_r->nhmac[1],hsa_r->nhmac[2],hsa_r->nhmac[3],hsa_r->nhmac[4],hsa_r->nhmac[5]);

		addr =ntohl( hsa_r->trip);
		inet_ntoa_r(addr, addr_s);
		seq_printf(s,"\ttrip:%s(hex:%08x)",addr_s,hsa_r->trip);	
		seq_printf(s,"\tprt:%d\tipmcast:%d\n",hsa_r->port,hsa_r->ipmcastr);
		seq_printf(s,"\tl3cs:%d",hsa_r->l3csdt);
		seq_printf(s,"\tl4cs:%d",hsa_r->l4csdt);
		seq_printf(s,"\tInternal NETIF:%d",hsa_r->egif);
		seq_printf(s,"\tl2tr:%d,\n ",hsa_r->l2tr);
		seq_printf(s,"\tl34tr:%d",hsa_r->l34tr);
		seq_printf(s,"\tdirtx:%d",hsa_r->dirtxo);
		seq_printf(s,"\ttype:%d",hsa_r->typeo);
		seq_printf(s,"\tsnapo:%d",hsa_r->snapo);
		seq_printf(s,"\twhy2cpu 0x%x (%d)\n",hsa_r->why2cpu,hsa_r->why2cpu);
		seq_printf(s,"\tpppif:%d",hsa_r->pppoeifo);
		seq_printf(s,"\tpppid:%d",hsa_r->pppidx);
		seq_printf(s,"\tttl_1:0x%x",hsa_r->ttl_1if);
		seq_printf(s,"\tdpc:%d,",hsa_r->dpc);

		seq_printf(s,"\tleno:%d(0x%x)\n",hsa_r->leno,hsa_r->leno);

		seq_printf(s,"\tl3CrcOk:%d",hsa_r->l3csoko);
		seq_printf(s,"\tl4CrcOk:%d",hsa_r->l4csoko);
		seq_printf(s,"\tfrag:%d",hsa_r->frag);
		seq_printf(s,"\tlastFrag:%d\n",hsa_r->lastfrag);



		seq_printf(s,"\tsvid:0x%x",hsa_r->svid);
		seq_printf(s,"\tdvid:%d(0x%x)",hsa_r->dvid,hsa_r->dvid);
		seq_printf(s,"\tdestination interface :%d\n",hsa_r->difid);
		seq_printf(s,"\trxtag:%d",hsa_r->rxtag);
		seq_printf(s,"\tdvtag:0x%x",hsa_r->dvtag);
		seq_printf(s,"\tspa:%d",hsa_r->spao);
		seq_printf(s,"\tdpext:0x%x\thwfwrd:%d\n",hsa_r->dpext,hsa_r->hwfwrd);
		seq_printf(s,"\tspcp:%d",hsa_r->spcp);
		seq_printf(s,"\tpriority:%d",hsa_r->priority);
		
		seq_printf(s,"\tdp:0x%x\n",hsa_r->dp);

#if defined(CONFIG_RTL_8685S_HWNAT)

		seq_printf(s,"\t mirrort:%d",hsa_r->mirrort);
		seq_printf(s,"\t v4First:%d",hsa_r->v4First);
		seq_printf(s,"\t cpuTag:%d\n",hsa_r->cpuTag);
		seq_printf(s,"\t ptpPkt:%d",hsa_r->ptpPkt);
		seq_printf(s,"\t ptpV2:%d",hsa_r->ptpV2);
		seq_printf(s,"\t ptpType:%d\n",hsa_r->ptpType);
		seq_printf(s,"\t routeModeDstPort:%d",hsa_r->routeModeDstPort);
		seq_printf(s,"\t dPri:%d",hsa_r->dPri);
		seq_printf(s,"\t ipMdf:%d\n",hsa_r->ipMdf);

		seq_printf(s,"\t Sipv6(6rd/dslite):\t%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\n"
						,hsa_r->sip.s6_addr32[0]>>16,hsa_r->sip.s6_addr32[0]&0xFFFF
						,hsa_r->sip.s6_addr32[1]>>16,hsa_r->sip.s6_addr32[1]&0xFFFF
						,hsa_r->sip.s6_addr32[2]>>16,hsa_r->sip.s6_addr32[2]&0xFFFF
						,hsa_r->sip.s6_addr32[3]>>16,hsa_r->sip.s6_addr32[3]&0xFFFF);

		seq_printf(s,"\t Dipv6(6rd/dslite):\t%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\n"
						,hsa_r->dip.s6_addr32[0]>>16,hsa_r->dip.s6_addr32[0]&0xFFFF
						,hsa_r->dip.s6_addr32[1]>>16,hsa_r->dip.s6_addr32[1]&0xFFFF
						,hsa_r->dip.s6_addr32[2]>>16,hsa_r->dip.s6_addr32[2]&0xFFFF
						,hsa_r->dip.s6_addr32[3]>>16,hsa_r->dip.s6_addr32[3]&0xFFFF);

		seq_printf(s,"\t ipLen:%d",hsa_r->ipLen);
		seq_printf(s,"\t v4Id:%d",hsa_r->v4Id);
		seq_printf(s,"\t v4pkt:%d",hsa_r->v4pkt);
		seq_printf(s,"\t v6pkt:%d\n",hsa_r->v6pkt);
		seq_printf(s,"\t tunnelLen:%d",hsa_r->tunnelLen);
		seq_printf(s,"\t v6Multicast:%d",hsa_r->v6Multicast);
		seq_printf(s,"\t addipPri:%d\n",hsa_r->addipPri);
		
		if(IS_AFTER_RL6405)
		{
			seq_printf(s,"\t l3ChecksumOfflad:%d  l4ChecksumOfflad:%d  innIpHeaderLen:%d  \n\t swredPktFlag:%d  swredPktType:%d \n"
							,hsa_r->l3ChecksumOfflad,hsa_r->l4ChecksumOfflad,hsa_r->innIpHeaderLen,hsa_r->swredPktFlag,hsa_r->swredPktType);
		}

#else /* CONFIG_RTL_8685S_HWNAT */
		seq_printf(s,"\t fragpkt:%d",hsa_r->fragpkt);
#endif /* CONFIG_RTL_8685S_HWNAT */

		
		seq_printf(s,")\n");
	}

	return 0;
}

static int32 hs_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

#if defined(RTL_DEBUG_NIC_SKB_BUFFER)
int nic_mbuf_show(struct seq_file *s, void *v)
{
	rtl819x_debug_skb_memory();
	return 0;
}

int nic_mbuf_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, nic_mbuf_show, NULL));
}


struct file_operations nic_mbuf_single_seq_file_operations = {
        .open           = nic_mbuf_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

int rxRing_show(struct seq_file *s, void *v)
{
	RTL_dumpRxRing(s);
	return 0;
}

int rxRing_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rxRing_show, NULL));
}

static int32 rxRing_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
        char            tmpbuf[512];
        char            *strptr;
        char            *tokptr;
        uint32 ringIdxMask;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                /*Ring index mask*/
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        goto errout;
                }
                ringIdxMask = simple_strtol(tokptr,NULL,0);
		RTL_DUMP_RXRING_MASK = ringIdxMask;
        }
        else
        {
errout:
                printk("error input\n");
        }
	return len;
}

static ssize_t rxRing_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return rxRing_write (file, userbuf, count, off);
}

struct file_operations rxRing_single_seq_file_operations = {
        .open           = rxRing_single_open,
        .write		= rxRing_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

int txRing_show(struct seq_file *s, void *v)
{
	RTL_dumpTxRing(s);
	return 0;
}

int txRing_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, txRing_show, NULL));
}

static int32 txRing_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
        char            tmpbuf[512];
        char            *strptr;
        char            *tokptr;
        uint32 ringIdxMask;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                /*Ring index mask*/
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        goto errout;
                }
                ringIdxMask = simple_strtol(tokptr,NULL,0);
		RTL_DUMP_TXRING_MASK = ringIdxMask;
        }
        else
        {
errout:
                printk("error input\n");
        }
	return len;
}

static ssize_t txRing_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return txRing_write (file, userbuf, count, off);
}

struct file_operations txRing_single_seq_file_operations = {
        .open           = txRing_single_open,
        .write		= txRing_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

int mbuf_show(struct seq_file *s, void *v)
{
	RTL_dumpMbufRing(s);
	return 0;
}

int mbuf_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, mbuf_show, NULL));
}

struct file_operations mbuf_single_seq_file_operations = {
        .open           = mbuf_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

static int32 pvid_read(struct seq_file *s, void *v)
{
	uint32 vidp[9];
	int32  i;

	char *rule_string[]={"","IPX","NetBIOS","PPPoE Control","PPPoE Session","user-defined 1","user-defined 2"};

	for(i=0; i<RTL8651_PORT_NUMBER+rtl8651_totalExtPortNum; i++)
	{
		if (rtl8651_getAsicPVlanId(i, &vidp[i]) != SUCCESS)
		{
			seq_printf(s,"ASIC PVID get failed.\n");
		}
	}
	seq_printf(s,">> PVID Reg:\n");
	for(i=0; i<RTL8651_PORT_NUMBER+rtl8651_totalExtPortNum; i++)
		seq_printf(s,"p%d: %d,", i, vidp[i]);
	seq_printf(s,"\n");

	seq_printf(s,">> Port and protocol based Reg:\n");
	for(i=1;i<RTL8651_PBV_RULE_MAX;i++)
	{
		int port;	
		uint32 vid;
		uint8 valid;
		seq_printf(s," --  %s  --\n",rule_string[i]);

		for(port=0;port<RTL8651_AGGREGATOR_NUMBER;port++)
		{
			rtl8651_getProtocolBasedVLAN(i,port,&valid,&vid);
			seq_printf(s,"port %d  \t valid:%d \t vid:%d \n",port,valid,vid);
		}	
	}		

	return 0;
}

static int32 pvid_write( struct file *filp, const char *buff,unsigned long len, void *data )
{

	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port, vid;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);

		/*cvlan*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		vid = simple_strtol(tokptr,NULL,0);

		rtl8651_setAsicPvid(port,vid);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}

#ifdef CONFIG_RTL_8676PN_VLAN_BINDING
static int32 vlanbinding_write( struct file *filp, const char *buff,unsigned long len, void *data )
{

	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	uint32 port, vid, bindingPort, bindingVid;
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*port*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port = simple_strtol(tokptr,NULL,0);

		/*vid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		vid = simple_strtol(tokptr,NULL,0);

		/*bindingPort*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		bindingPort = simple_strtol(tokptr,NULL,0);

		/*bindingVid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		bindingVid = simple_strtol(tokptr,NULL,0);

		rtl8367b_vlan_binding_set(port,bindingPort,vid,bindingVid);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}
#endif

static int32 mirrorPort_read(struct seq_file *s, void *v)
{
	uint32 mirrorRx, mirrorTx, mirrorPort;

	rtl8651_getAsicPortMirror(&mirrorRx, &mirrorTx, &mirrorPort);
	seq_printf(s,">>Mirror Control Register:\n\n");
	seq_printf(s,"  Mirror Rx: 0x%x\n", mirrorRx);
	seq_printf(s,"  Mirror Tx: 0x%x\n", mirrorTx);
	seq_printf(s,"  Mirror Port: 0x%x\n", mirrorPort);
	
	return 0;
}

static char RTL_MIRROR_VLAN_UNTAGSET[4096];
static void _sync_mirrorPort_vlanSetting(unsigned int mirrorTxMask, unsigned int mirrorPortMask)
{
	int i;
	int port,designateMirrorTx = -1;
	rtl865x_netif_local_t *tbl;
	extern rtl865x_netif_local_t * getNetifTbl(void);
	rtl865x_tblAsicDrv_vlanParam_t vlan;
	int untagsetPortMask;

	for (port = 0 ; port < RTL8651_PORT_NUMBER; port ++)
	{
		if((0x1<<port) & mirrorTxMask)
		{
			designateMirrorTx = port;
			break;
		}
	}

	tbl = getNetifTbl();
	//Scan all interface
	for(i = 0; i < NETIF_SW_NUMBER; i++)
	{
		if(tbl[i].valid)
		{
			if ( rtl8651_getAsicVlan( tbl[i].vid, &vlan ) == FAILED )
				continue;

			//Remember original vlan settings
			if(RTL_MIRROR_VLAN_UNTAGSET[tbl[i].vid] == -1)
			{
				if(vlan.memberPortMask & (0x1<<designateMirrorTx))
					RTL_MIRROR_VLAN_UNTAGSET[tbl[i].vid] = vlan.untagPortMask;
			}
			else
			{
				//Restore original vlan settings
				printk("Sync. vlan:%d untagset:0x%02x\n",tbl[i].vid,RTL_MIRROR_VLAN_UNTAGSET[tbl[i].vid]);
				rtl865x_modVlanPortMember(tbl[i].vid,vlan.memberPortMask,RTL_MIRROR_VLAN_UNTAGSET[tbl[i].vid]);
			}

			untagsetPortMask = RTL_MIRROR_VLAN_UNTAGSET[tbl[i].vid];
			if(vlan.memberPortMask & (0x1<<designateMirrorTx))
			{
				int isUntag = 0;
				if((0x1<<designateMirrorTx) & vlan.untagPortMask)
					isUntag = 1;

				for (port = 0 ; port < RTL8651_PORT_NUMBER; port ++)
				{
					if((0x1<<port)&mirrorPortMask)
					{
						if(isUntag)
							untagsetPortMask |= (0x1<<port);
						else
							untagsetPortMask &= ~(0x1<<port);
					}
				}
				printk("Modify vlan:%d untagset:0x%02x\n",tbl[i].vid,untagsetPortMask);
				rtl865x_modVlanPortMember(tbl[i].vid,vlan.memberPortMask,untagsetPortMask);
			}
		}
	}
	return;
}

static int32 mirrorPort_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	//uint32	*mem_addr, mem_data, mem_len;
	uint32	rx_mask,tx_mask,port_mask;
	char		*strptr, *cmd_addr;
	char		*tokptr;

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
		printk("cmd %s\n", cmd_addr);
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		if (!memcmp(cmd_addr, "mirror", 6))
		{
			rx_mask=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			tx_mask = simple_strtol(tokptr,NULL,0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			port_mask = simple_strtol(tokptr, NULL, 0);
			printk("mirror rx port mask(0x%x) tx port mask(0x%x), mirror port mask(0x%x)\n",rx_mask,tx_mask,port_mask);
			rtl8651_setAsicPortMirror(rx_mask,tx_mask,port_mask);
			_sync_mirrorPort_vlanSetting(tx_mask,port_mask);
		}		
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("Mirror port configuration only support \"mirror\"as the first parameter\n");		
		printk("mirror: \"mirror rx_portmask tx_portmask mirror_portmask\"\n");
	}

	return len;
}

static int32 proc_mem_read(struct seq_file *s, void *v)
{
	return PROC_READ_RETURN_VALUE;
}

static int32 proc_mem_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 		tmpbuf[64];
	uint32	*mem_addr, mem_data, mem_len;
	char		*strptr, *cmd_addr;
	char		*tokptr;

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
		printk("cmd %s\n", cmd_addr);
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		if (!memcmp(cmd_addr, "read", 4))
		{
			mem_addr=(uint32*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "");
		}
		else if (!memcmp(cmd_addr, "write", 5))
		{
			mem_addr=(uint32*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_data=simple_strtol(tokptr, NULL, 0);

			if((mem_len != 1) && (mem_len != 2) && (mem_len != 4))
			{
				printk("the length only support 1, 2 and 4\n\n");
				goto errout;
			}else{
				if(mem_len == 4)
				{
					WRITE_MEM32(mem_addr, mem_data);
					printk("Write memory 0x%p dat 0x%8x: 0x%8x\n", mem_addr, mem_data, READ_MEM32(mem_addr));
				}
				else if(mem_len == 2)
				{
					WRITE_MEM16(mem_addr, mem_data);
					printk("Write memory 0x%p dat 0x%4x: 0x%4x\n", mem_addr, mem_data, READ_MEM16(mem_addr));
				}
				else if(mem_len == 1)
				{
					WRITE_MEM8(mem_addr, mem_data);
					printk("Write memory 0x%p dat 0x%2x: 0x%2x\n", mem_addr, mem_data, READ_MEM8(mem_addr));
				}
			}
			
		}
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("Memory operation only support \"read\" and \"write\" as the first parameter\n");
		printk("Read format:	\"read mem_addr length\"\n");
		printk("Write format:	\"write mem_addr length mem_data\"\n");
	}

	return len;
}

#if defined(CONFIG_RTL_SW_FDB_LEARNING)
extern rtl_hwnat_l2Tbl_data_t *rtl_hwnat_l2Tbl[];
#endif
static int32 l2_read(struct seq_file *s, void *v)
{
	rtl865x_tblAsicDrv_l2Param_t asic_l2;
 	uint32 row, col, port, m=0;
	#if defined(CONFIG_RTL_SW_FDB_LEARNING)
	rtl_hwnat_l2Tbl_data_t *pL2data;
	int idx;
	#endif
	
	seq_printf(s,"%s\n", "ASIC L2 Table:");
	for(row=0x0; row<RTL8651_L2TBL_ROW; row++)
	{
		for(col=0; col<RTL8651_L2TBL_COLUMN; col++)
		{
			memset((void*)&asic_l2, 0, sizeof(asic_l2));
			if (rtl8651_getAsicL2Table(row, col, &asic_l2) == FAILED)
			{
				continue;
			}

			seq_printf(s,"%4d.[%3d,%d] %02x:%02x:%02x:%02x:%02x:%02x FID:%x mbr(",m, row, col, 
					asic_l2.macAddr.octet[0], asic_l2.macAddr.octet[1], asic_l2.macAddr.octet[2], 
					asic_l2.macAddr.octet[3], asic_l2.macAddr.octet[4], asic_l2.macAddr.octet[5],asic_l2.fid
			);

			m++;

			for (port = 0 ; port < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum ; port ++)
			{
				if (asic_l2.memberPortMask & (1<<port))
				{
					seq_printf(s,"%d ", port);
				}
			}

			seq_printf(s,")");
			seq_printf(s,"%s %s %s %s age:%d ",asic_l2.cpu?"CPU":"FWD", asic_l2.isStatic?"STA":"DYN",  asic_l2.srcBlk?"BLK":"", asic_l2.nhFlag?"NH":"", asic_l2.ageSec);

			if (asic_l2.auth)
			{
				seq_printf(s,"AUTH:%d",asic_l2.auth);
			}
			else
			{
				seq_printf(s,"AUTH:0");
			}
			
			seq_printf(s,"\n");
		}
	}

	#if defined(CONFIG_RTL_SW_FDB_LEARNING)
	seq_printf(s,"\n%s\n", "Associated Info:");
	for(row=0x0; row<RTL8651_L2TBL_ROW; row++)
	{
		for(col=0; col<RTL8651_L2TBL_COLUMN; col++)
		{
			idx = ((row<<2) | col);
			pL2data = rtl_hwnat_l2Tbl[idx];
			if(pL2data) 
			{
				seq_printf(s,"   idx:%4d mac:%pM [timeout:%4d] [dev:%s] \n",idx,&pL2data->macAddr.octet[0],pL2data->timeout,pL2data->dev?pL2data->dev->name:"NULL");
			}
		}
	}
	#endif
	
	return 0;
}

static int32 l2_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
        char    tmpbuf[512];
        char            *strptr;
        char            *cmdptr;
	ether_addr_t mac = { {0xff, 0xff, 0xff, 0xff, 0xff, 0xff} };
	ether_addr_t cpu_mac = { {0x00, 0x00, 0x0a, 0x00, 0x00, 0x0f} };
	int fid;
	int retval;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                if(strlen(strptr)==0)
                {
                        goto errout;
                }

                cmdptr = strsep(&strptr," ");
                if (cmdptr==NULL)
                {
                        goto errout;
                }

                /*parse command*/
                if(strncmp(cmdptr, "addbc",5) == 0)
                {
#ifdef CONFIG_RTL_MULTI_LAN_DEV
			uint32 portmask=0x0; /* in ETHWAN, we let broadcast pkts up to cpu */
#else
			uint32 portmask=0xffffffff;
#endif

			for(fid=0;fid<4;fid++)
			{
				#ifndef CONFIG_RTL_IVL_SUPPORT
				if(fid != RTL_LAN_FID)
					continue;
				#endif

				retval = _rtl865x_addFilterDatabaseEntry(RTL865x_L2_TYPEII, fid, &mac,0x3, portmask	, TRUE, FALSE);
				retval = _rtl865x_addFilterDatabaseEntry(RTL865x_L2_TYPEII, fid, &cpu_mac, 0x3, 0	, TRUE, FALSE);
			}		

			assert(retval == SUCCESS);
                }
                else if(strncmp(cmdptr, "delbc",5) == 0)
                {
			for(fid=0;fid<4;fid++)
			{
				#ifndef CONFIG_RTL_IVL_SUPPORT
				if(fid != RTL_LAN_FID)
					continue;
				#endif

				retval = _rtl865x_delFilterDatabaseEntry(RTL865x_L2_TYPEII, fid, &mac);
				retval = _rtl865x_delFilterDatabaseEntry(RTL865x_L2_TYPEII, fid, &cpu_mac);
			}		
                }
		else
			goto errout;
		return len;
errout:
		printk("Ivalid command!\n");
	}

	return len;
}

extern uint32 _rtl865x_getAddMcastOpCnt(void);
extern uint32 _rtl865x_getDelMcastOpCnt(void);
extern uint32 _rtl865x_getForceAddMcastOpCnt(void);
#if defined(CONFIG_RTL_HARDWARE_MULTICAST)
static int32 rtl865x_proc_hw_mcast_read( struct seq_file* s, void* v )
{
	rtl865x_tblAsicDrv_multiCastParam_t asic;
	uint32 entry;
	
	seq_printf(s, "%s\n", "ASIC Multicast Table:");
	for(entry=0; entry<RTL8651_MULTICASTTBL_SIZE; entry++) 
	{
			if (rtl8651_getAsicIpMulticastTable(entry, &asic) != SUCCESS) {
				/*printk("\t[%d]  (INVALID)dip(%d.%d.%d.%d) sip(%d.%d.%d.%d) mbr(0x%x)\n", entry,
					asic.dip>>24, (asic.dip&0x00ff0000)>>16, (asic.dip&0x0000ff00)>>8, (asic.dip&0xff), 
					asic.sip>>24, (asic.sip&0x00ff0000)>>16, (asic.sip&0x0000ff00)>>8, (asic.sip&0xff),
					asic.mbr);
				printk("\t       svid:%d, spa:%d, extIP:%d, age:%d, cpu:%d\n", asic.svid, asic.port, asic.extIdx,
					asic.age, asic.cpu);*/
				continue;
			}
			else
			{
				seq_printf(s, "\t[%d]  (OK)dip(%d.%d.%d.%d) sip(%d.%d.%d.%d) mbr(0x%x)\n", entry,
				asic.dip>>24, (asic.dip&0x00ff0000)>>16, (asic.dip&0x0000ff00)>>8, (asic.dip&0xff), 
				asic.sip>>24, (asic.sip&0x00ff0000)>>16, (asic.sip&0x0000ff00)>>8, (asic.sip&0xff),
				asic.mbr);
				seq_printf(s, "\t       svid:%d, spa:%d, extIP:%d, age:%d, cpu:%d\n", asic.svid, 
					asic.port, asic.extIdx,	asic.age, asic.cpu);
#if defined(CONFIG_RTL_8685S_HWNAT)
				if(IS_AFTER_RL6405)
				{
					seq_printf(s, "\tdestIf=%d\n",asic.difidx);
				}
#endif

			}
	}

	seq_printf(s, "\n\t TotalOpCnt:AddMcastOpCnt:%d\tDelMcastOpCnt:%d\tForceAddMcastOpCnt:%d\t \n", 
				_rtl865x_getAddMcastOpCnt(),_rtl865x_getDelMcastOpCnt(),_rtl865x_getForceAddMcastOpCnt());
	
	return 0;
}

static int32 rtl865x_proc_hw_mcast_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	char		*dotPtr;
	rtl865xc_tblAsic_ipMulticastTable_t entry;		
	int16 age;
	uint32 idx;
	uint32 sip,dip;
	uint32 srcPort,svid,mbr;
	int32	i;

	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		bzero(&entry, sizeof(entry));
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*valid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		entry.valid = simple_strtol(tokptr, NULL, 0);
		
		/*destination ip*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		dip=0;
		for(i=0;i<4;i++)
		{
			dotPtr=strsep(&tokptr,".");
			if(dotPtr==NULL)
			{
				break;
			}
			dip=(dip<<8)|simple_strtol(dotPtr, NULL, 0);
		}
		
		entry.destIPAddrLsbs= dip & 0xfffffff;
		
		
		/*source ip*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		
		sip=0;
		for(i=0;i<4;i++)
		{
			dotPtr=strsep(&tokptr,".");
			if(dotPtr==NULL)
			{
				break;
			}
			sip=(sip<<8)|simple_strtol(dotPtr, NULL, 0);
		}
		
		entry.srcIPAddr=sip;
		
		
		/*mbr*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		mbr= simple_strtol(tokptr, NULL, 0);
		entry.portList 			= mbr & (RTL8651_PHYSICALPORTMASK);
#if (defined (CONFIG_RTL8196C_REVISION_B) || defined (CONFIG_RTL8198_REVISION_B)) && !defined(CONFIG_RTL_8685S_HWNAT)
#else
		entry.extPortList 		= mbr >> RTL8651_PORT_NUMBER;
#endif

		/*svid*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		svid= simple_strtol(tokptr, NULL, 0);
#if defined (CONFIG_RTL8196C_REVISION_B) || defined (CONFIG_RTL8198_REVISION_B) 
#else
		entry.srcVidH 			= ((svid)>>4) &0xff;
		entry.srcVidL 			= (svid)&0xf;
#endif

		/*spa*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}		
		srcPort= simple_strtol(tokptr, NULL, 0);
#if defined (CONFIG_RTL8196C_REVISION_B) || defined (CONFIG_RTL8198_REVISION_B) 
#else

		if (srcPort>= RTL8651_PORT_NUMBER) 
		{

			/* extension port */
			entry.srcPortExt = 1;
			entry.srcPort 			= (srcPort-RTL8651_PORT_NUMBER);
		}
		else 
		{
			entry.srcPortExt = 0;
			entry.srcPort 			= srcPort;
		}
#endif
		/*extIP*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		entry.extIPIndex = simple_strtol(tokptr, NULL, 0);
		
		/*age*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		age=simple_strtol(tokptr, NULL, 0);
	
		
		entry.ageTime			= 0;
		while ( age > 0 )
		{
			if ( (++entry.ageTime) == 7)
				break;
			age -= 5;
		}

		/*to cpu*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		entry.toCPU = simple_strtol(tokptr, NULL, 0);

		idx = rtl8651_ipMulticastTableIndex(sip,dip);
		_rtl8651_forceAddAsicEntry(TYPE_MULTICAST_TABLE, idx, &entry);
			
			
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}

static int32 rtl865x_proc_sw_mcast_read( struct seq_file* s, void* v )
{
	int len=0;
		
	rtl_dumpSwMulticastInfo();
	
	return len;
}

static int32 rtl865x_proc_sw_mcast_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	
	return len;
}
#endif

int l2_all_show(struct seq_file *s, void *v)
{
	rtl865x_tblAsicDrv_l2Param_t asic_l2;
 	uint32 row, col, port, m=0;
	
	printk("ASIC L2 (ALL) Table:\n");
	for(row=0x0; row<RTL8651_L2TBL_ROW; row++)
	{
		for(col=0; col<RTL8651_L2TBL_COLUMN; col++)
		{
			memset((void*)&asic_l2, 0, sizeof(asic_l2));
			if (rtl8651_getAsicL2Table_ALL(row, col, &asic_l2) == FAILED)
			{
				continue;
			}
			
			if (asic_l2.isStatic && asic_l2.ageSec==0 && asic_l2.cpu && asic_l2.memberPortMask == 0 &&asic_l2.auth==0)
			{
				continue;
			}

				printk("%4d.[%3d,%d] %02x:%02x:%02x:%02x:%02x:%02x FID:%x mbr(",m, row, col, 
					asic_l2.macAddr.octet[0], asic_l2.macAddr.octet[1], asic_l2.macAddr.octet[2], 
					asic_l2.macAddr.octet[3], asic_l2.macAddr.octet[4], asic_l2.macAddr.octet[5],asic_l2.fid
			);

			m++;

			for (port = 0 ; port < RTL8651_PORT_NUMBER + rtl8651_totalExtPortNum ; port ++)
			{
				if (asic_l2.memberPortMask & (1<<port))
				{
					printk("%d ", port);
				}
			}

			printk(")");
			printk("%s %s %s %s age:%d ",asic_l2.cpu?"CPU":"FWD", asic_l2.isStatic?"STA":"DYN",  asic_l2.srcBlk?"BLK":"", asic_l2.nhFlag?"NH":"", asic_l2.ageSec);

			if (asic_l2.auth)
			{		
				printk("AUTH:%d",asic_l2.auth);
			}
			else
			{
				printk("AUTH:0");
			}
			
			printk("\n");
		}
	}

	return 0;
}

int l2_all_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, l2_all_show, NULL));
}


struct file_operations l2_all_single_seq_file_operations = {
        .open           = l2_all_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};



#ifdef CONFIG_RTL_LAYERED_DRIVER_L3	
int sw_arp_show(struct seq_file *s, void *v)
{
	rtl865x_dumpAll_swArp();
	return 0;
}

int sw_arp_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, sw_arp_show, NULL));
}


struct file_operations sw_arp_single_seq_file_operations = {
        .open           = sw_arp_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


int sw_nexthop_show(struct seq_file *s, void *v)
{
	int entryIdx;
	rtl865x_nextHopEntry_t *entry;
	rtl865x_nextHopEntry_t* NexthopTables = rtl865x_getNexthopList();	

	int8 *NextHopT[] = { "IF_NONE", "IF_ETHER", "IF_PPPOE", "IF_PPTP", "IF_L2TP"};
	

	printk("SW Nexthop Table:\n");	

	for(entryIdx = 0; entryIdx < NXTHOP_ENTRY_NUM; entryIdx++)
	{
		if(NexthopTables[entryIdx].valid != 0)
		{
			entry = &NexthopTables[entryIdx];

			if(entry->nextHopType==IF_ETHER)
				printk("[%d] asic_idx:%d   Type:%s   nexthop_ip:%pI4  "
				,entryIdx,entry->entryIndex,NextHopT[entry->nextHopType],&(entry->nexthop));
			else
				printk("[%d] asic_idx:%d   Type:%s   sesstion_id:%u  "
				,entryIdx,entry->entryIndex,NextHopT[entry->nextHopType],entry->nexthop);


			printk("attr:%s   netif:%s   srcIp:%pI4  refCnt:%d\n"
				,(entry->flag== NEXTHOP_L3)?"For Routing":"For ACL",entry->dstNetif,&(entry->srcIp),entry->refCnt);
				
		}
	}
	return 0;
}

int sw_extip_show(struct seq_file *s, void *v)
{
	rtl865x_extIP_show();
	return 0;
}


int sw_nexthop_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, sw_nexthop_show, NULL));
}


struct file_operations sw_nexthop_single_seq_file_operations = {
        .open           = sw_nexthop_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

int sw_extip_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, sw_extip_show, NULL));
}

struct file_operations sw_extip_single_seq_file_operations = {
        .open           = sw_extip_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 testModel_read( struct seq_file* s, void* v)
{
	return 0;
}


static int32 testModel_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 	tmpbuf[512];
	char		*strptr;
	char		*cmdptr;
	uint32	test_id=0,test_id_end=0,repeatTimes=1;
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		if(strlen(strptr)==0)
		{
			goto errout;
		}
		
		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		
		/*parse command*/	
		if(strncmp(cmdptr, "test",4) == 0)
		{
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}					
			test_id = simple_strtol(cmdptr, NULL, 0);

			cmdptr = strsep(&strptr," ");
			if(cmdptr && strncmp(cmdptr, " ",1) != 0)
			{
				test_id_end = simple_strtol(cmdptr, NULL, 0);

				cmdptr = strsep(&strptr," ");
				if(cmdptr && strncmp(cmdptr, " ",1) != 0){
					repeatTimes=simple_strtol(cmdptr, NULL, 0);
				}
#if defined(CONFIG_RTL_HWNAT_TESTMODEL)	
				rtl_testModel_run_range(test_id,test_id_end,repeatTimes);
#endif
			}
			else{
#if defined(CONFIG_RTL_HWNAT_TESTMODEL)	
				rtl_testModel_run(test_id);
#endif
			}
		}
		else
		{
			goto errout;
		}
		
	}
	else
	{
errout:
		printk("error input  ()\n");
	}

	return len;
}


int testModel_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, testModel_read, NULL));
}

static ssize_t testModel_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return testModel_write(file, userbuf,count, off);
}

struct file_operations testModel_proc_fops= {
	.open           = testModel_single_open,
	.write          = testModel_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static int32 arp_read( struct seq_file *s, void *v )
{
	rtl865x_tblAsicDrv_routingParam_t asic_l3;
	rtl865x_tblAsicDrv_arpParam_t asic_arp;
	rtl865x_tblAsicDrv_l2Param_t asic_l2;
	
	uint32	i, j, port;
	ipaddr_t ipAddr;
	int8 ipBuf[sizeof"255.255.255.255"];

		
	printk("%s\n", "ASIC Arp Table:\n");
	for(i=0; i<RTL8651_ARPTBL_SIZE; i++) 
	{
		if (rtl8651_getAsicArp(i,  &asic_arp) == FAILED)
			continue;
		for(j=0; j<RTL8651_ROUTINGTBL_SIZE; j++) 
		{
			if (rtl8651_getAsicRouting(j, &asic_l3) == FAILED || asic_l3.process!= 0x02 /*RT_ARP*/)
				continue;
			if(asic_l3.arpStart <= (i>>3) &&  (i>>3) <= asic_l3.arpEnd)
			{
				ipAddr = (asic_l3.ipAddr & asic_l3.ipMask) + (i - (asic_l3.arpStart<<3));
				if(rtl8651_getAsicL2Table_Patch(asic_arp.nextHopRow, asic_arp.nextHopColumn, &asic_l2) == FAILED)
				{
					inet_ntoa_r(ipAddr, ipBuf);
					seq_printf(s, "[%d]%-16s [%3d,%d] ", i,ipBuf ,asic_arp.nextHopRow, asic_arp.nextHopColumn);
				}
				else 
				{
					inet_ntoa_r(ipAddr, ipBuf);
					seq_printf(s, "%-16s %02x-%02x-%02x-%02x-%02x-%02x (", ipBuf, asic_l2.macAddr.octet[0], 
									asic_l2.macAddr.octet[1], asic_l2.macAddr.octet[2], asic_l2.macAddr.octet[3], 
									asic_l2.macAddr.octet[4], asic_l2.macAddr.octet[5]);

					for(port=0; port< RTL8651_PORT_NUMBER+rtl8651_totalExtPortNum; port++){
						if(asic_l2.memberPortMask& (1<<port))
							seq_printf(s, "%d ", port);
						else
							seq_printf(s, "  ");
					}							
					seq_printf(s, ") %us", asic_l2.ageSec);
				}
				continue;
			}
		}

		seq_printf(s, " ARP:%3d  L2:%3d,%d,aging:%d\n", i, 
								asic_arp.nextHopRow, asic_arp.nextHopColumn,asic_arp.aging);

	}

	return 0;		
}

static int32 arp_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

static int32 nexthop_read( struct seq_file *s, void *v )
{
	rtl865x_tblAsicDrv_nextHopParam_t asic_nxthop;

	uint32 idx, refcnt, rt_flag;

	seq_printf(s, "%s\n", "ASIC Next Hop Table:\n");
	for(idx=0; idx<RTL8651_NEXTHOPTBL_SIZE; idx++) {
		refcnt = rt_flag = 0;
		if (rtl8651_getAsicNextHopTable(idx, &asic_nxthop) == FAILED)
			continue;
		seq_printf(s,"  [%d]  type(%s) IPIdx(%d) dstVid(%d) pppoeIdx(%d) nextHop(%d,%d) rf(%d) rt(%d)\n", idx,
			(asic_nxthop.isPppoe==TRUE? "pppoe": "ethernet"), asic_nxthop.extIntIpIdx, 
			asic_nxthop.dvid, asic_nxthop.pppoeIdx, asic_nxthop.nextHopRow,asic_nxthop.nextHopColumn, refcnt, rt_flag);
	}

	return 0;
}

static int32 nexthop_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

static int32 l3_read( struct seq_file *s, void *v )
{
	rtl865x_tblAsicDrv_routingParam_t asic_l3;
	int8 *str[] = { "PPPoE", "L2", "ARP", " ", "CPU", "NxtHop", "DROP", " " };
	int8 *strNetType[] = { "WAN", "DMZ", "LAN",  "RLAN"};
	uint32 idx, mask;
	int netIdx;

	seq_printf(s, "%s\n", "ASIC L3 Routing Table:\n");
	for(idx=0; idx<RTL8651_ROUTINGTBL_SIZE; idx++)
	{
		if (rtl8651_getAsicRouting(idx, &asic_l3) == FAILED)
		{
			seq_printf(s,"\t[%d]  (Invalid)\n", idx);
			continue;
		}
		if (idx == RTL8651_ROUTINGTBL_SIZE-1)
			mask = 0;
		else for(mask=32; !(asic_l3.ipMask&0x01); asic_l3.ipMask=asic_l3.ipMask>>1)
				mask--;
		netIdx = asic_l3.internal<<1|asic_l3.DMZFlag;
		seq_printf(s, "\t[%d]  %d.%d.%d.%d/%d process(%s) %s \n", idx, (asic_l3.ipAddr>>24),
			((asic_l3.ipAddr&0x00ff0000)>>16), ((asic_l3.ipAddr&0x0000ff00)>>8), (asic_l3.ipAddr&0xff), 
			mask, str[asic_l3.process],strNetType[netIdx]);

#if defined(CONFIG_RTL_8685S_HWNAT)
		seq_printf(s, "     DSLiteEgress(%d)  DSLiteIdx(%d)\n", asic_l3.DSLiteEgress, asic_l3.DSLiteIdx);
#endif
		
		switch(asic_l3.process) 
		{
		case 0x00:	/* PPPoE */
			seq_printf(s, "\t           dvidx(%d)  pppidx(%d) nxthop(%d,%d)\n", asic_l3.vidx, asic_l3.pppoeIdx, asic_l3.nextHopRow,asic_l3.nextHopColumn);
			break;
			
		case 0x01:	/* L2 */
			seq_printf(s, "              dvidx(%d) nexthop(%d)\n", asic_l3.vidx, (asic_l3.nextHopRow<<2)+asic_l3.nextHopColumn);
			break;

		case 0x02:	/* ARP */
			seq_printf(s, "             dvidx(%d) ARPSTA(%d) ARPEND(%d) IPIDX(%d)\n", asic_l3.vidx, asic_l3.arpStart<<3, ((asic_l3.arpEnd+1)<<3)-1, asic_l3.arpIpIdx);
			break;

		case 0x03:	/* Reserved */
			;

		case 0x04:	/* CPU */
			seq_printf(s, "             dvidx(%d)\n", asic_l3.vidx);
			break;

		case 0x05:	/* NAPT Next Hop */
			seq_printf(s, "              NHSTA(%d) NHNUM(%d) NHNXT(%d) NHALGO(%d) IPDOMAIN(%d)\n", asic_l3.nhStart, asic_l3.nhNum, asic_l3.nhNxt, asic_l3.nhAlgo, asic_l3.ipDomain);
			break;

		case 0x06:	/* DROP */
			seq_printf(s, "             dvidx(%d)\n", asic_l3.vidx);
			break;

		case 0x07:	/* Reserved */
			/* pass through */
		default: 
		;
		}
	}

	return 0;
}

static int32 l3_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
        char            *cmdptr;
	char		*strptr;
	int 		l3Idx,processId;
	rtl865x_tblAsicDrv_routingParam_t rt;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                if(strlen(strptr)==0)
                {
                        goto errout;
                }

                cmdptr = strsep(&strptr," ");
                if (cmdptr==NULL)
                {
                        goto errout;
                }

		/*parse command*/
		if(!strncmp(cmdptr, "?",1) || !strncmp(cmdptr, "help", 4))
		{
			goto usage;
		}
		else if(!strncmp(cmdptr, "set", 3))
		{
			//index
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			l3Idx = simple_strtol(cmdptr, NULL, 0);
			if(l3Idx < 0 || l3Idx > 7)
				goto errout;

			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}

			memset(&rt,0,sizeof(rt));
			rtl8651_getAsicRouting(l3Idx, &rt);
			if(!strncmp(cmdptr,"process",7))
			{
				//process
				cmdptr = strsep(&strptr," ");
				if (cmdptr==NULL)
				{
					goto errout;
				}
				printk("Set l3:%d process:%s \n",l3Idx,cmdptr);
				if(!strncmp(cmdptr,"PPPoE",5))
					processId = 0;
				else if(!strncmp(cmdptr,"ARP",3))
					processId = 0x2;
				else if(!strncmp(cmdptr,"Nexthop",7))
					processId = 0x5;
				else if(!strncmp(cmdptr,"Trap",4))
					processId = 0x4;
				else if(!strncmp(cmdptr,"Drop",4))
					processId = 0x6;
				else
					goto errout;

				rt.process = processId;
				rtl8651_setAsicRouting(l3Idx, &rt);
				return len;
			}
			else
				goto errout;

		}
		else
			goto errout;
        }
        else
        {
errout:
                printk("error input  ()\n");
usage:
		printk("Usage:\n");
		printk("   echo set asic <l3 index> process [PPPoE|ARP|Nexthop|Trap|Drop] > /proc/rtl865x/l3 \n");
        }
	return len;
}


#if defined(CONFIG_RTL_8685S_HWNAT)

/* IPv6 l3 Table read/write*/
static int32 v6L3_read( struct seq_file* s, void* v )
{
	rtl8198C_tblAsicDrv_ipv6routingParam_t asic_v6L3;
	int8 *str[] = { "PPPoE", "L2", "ARP", " ", "CPU", "NxtHop", "DROP", " " };
	uint32 idx;


	seq_printf(s, "%s\n", "ASIC IPv6 L3 Routing Table:\n");
	for(idx=0; idx<RTL8651_ROUTINGTBL_SIZE; idx++)
	{
		if (rtl8198C_getAsicIpv6Routing(idx, &asic_v6L3) == FAILED)
		{
			seq_printf(s, "[%d]  (Invalid)\n", idx);
			continue;
		}


		seq_printf(s, "[%d]  ipv6Addr(%08x:%08x:%08x:%08x/%d) \n     process(%s) v6rdeg(%d) v6rdIdx(%d)\n", idx,asic_v6L3.ipAddr.s6_addr32[0],
			asic_v6L3.ipAddr.s6_addr32[1],asic_v6L3.ipAddr.s6_addr32[2],asic_v6L3.ipAddr.s6_addr32[3],
			asic_v6L3.ipMaskNum+1, str[asic_v6L3.process],asic_v6L3.v6rdeg,asic_v6L3.v6rdIdx);


		switch(asic_v6L3.process) 
		{
		case 0x00:	/* PPPoE */
			seq_printf(s, "     netif(%d)  pppidx(%d) nxthop(%d)\n", asic_v6L3.netif, asic_v6L3.pppoeIdx,  (asic_v6L3.nextHopRow<<2)+asic_v6L3.nextHopColumn);
			break;
	
		case 0x01:	/* L2 */
			seq_printf(s, "     netif(%d) nexthop(%d)\n", asic_v6L3.netif, (asic_v6L3.nextHopRow<<2)+asic_v6L3.nextHopColumn);
			break;

		case 0x02:	/* ARP */
			seq_printf(s, "     netif(%d) subnetIdx(%d)\n", asic_v6L3.netif,asic_v6L3.subnetIdx);
			break;

		case 0x03:	/* Reserved */
			;

		case 0x04:	/* CPU */
			seq_printf(s, "     dvidx(%d)\n", asic_v6L3.netif);
			break;

		case 0x05:	/* NAPT Next Hop */
			seq_printf(s, "     NHSTA(%d) NHNUM(%d) NHNXT(%d) NHALGO(%d) \n", asic_v6L3.nhStart,
				asic_v6L3.nhNum, asic_v6L3.nhNxt, asic_v6L3.nhAlgo);
			break;

		case 0x06:	/* DROP */
			seq_printf(s, "     netif(%d)\n",asic_v6L3.netif);
			break;
				
		case 0x07:	/* Reserved */
			/* pass through */
		default: 
		;
		}
	}

	return 0;
}


static int32 v6L3_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

static int v6L3_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, v6L3_read, NULL));
}

static ssize_t v6L3_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return v6L3_write(file, userbuf,count, off);
}

static struct file_operations v6L3_proc_fops = {
	.open           = v6L3_single_open,
	.write          = v6L3_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


/* IPv6 ARP Table read/write */
static int32 v6Neigh_read( struct seq_file* s, void* v )
{
	uint32 idx;
	rtl8198C_tblAsicDrv_v6NeighParam_t asic_v6Neigh;
	uint8 hId[8];
	seq_printf(s, "%s\n", "ASIC IPv6 ARP Table:\n");

	for(idx=0; idx<RTL8198C_V6NEIGHTBL_SIZE; idx++)
	{

		if (rtl8198C_getAsicArp6(idx, &asic_v6Neigh) == FAILED)
		{
//			len += sprintf(page + len,"[%d]  (Invalid)\n", idx);
			continue;
		}


		seq_printf(s, "[%d]  subnetIdx(%d)  AGE(%d)   nxthop(%d,%d)\n",idx,asic_v6Neigh.subnetIdx, asic_v6Neigh.age,
			(asic_v6Neigh.nextHopRow),asic_v6Neigh.nextHopColumn);
		memcpy(hId,&(asic_v6Neigh.hostID),sizeof(hId));
		seq_printf(s, "      HOST_ID( ---- %02x%02x:%02x%02x:%02x%02x:%02x%02x )\n",
			hId[0],hId[1],hId[2],hId[3],hId[4],hId[5],hId[6],hId[7]);


	}
	
	return 0;

}


static int32 v6Neigh_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
        char            *cmdptr;
	char		*strptr;
	char		*hostptr;
	uint32 i,subnetIdx,l2Idx,age;
	uint16 hostId[4];
	rtl8198C_tblAsicDrv_v6NeighParam_t asicArpEntry;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                if(strlen(strptr)==0)
                {
                        goto errout;
                }

                cmdptr = strsep(&strptr," ");
                if (cmdptr==NULL)
                {
                        goto errout;
                }

		/*parse command*/
		if(strncmp(cmdptr, "add",3) == 0)
		{
			//subnetIdx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			subnetIdx = simple_strtol(cmdptr, NULL, 0);
			//hostId
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			hostptr = cmdptr;
			for(i=0;i<4;i++)
			{
				cmdptr = strsep(&hostptr,":");
				if (cmdptr==NULL)
				{
					goto errout;
				}
				hostId[i] = simple_strtol(cmdptr, NULL, 16);
			}
			//l2Idx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			l2Idx = simple_strtol(cmdptr, NULL, 0);
			//age
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			age = simple_strtol(cmdptr, NULL, 0);

			//Write to ASIC
			asicArpEntry.valid		= 1;
			asicArpEntry.age                = 0x1f;
			asicArpEntry.nextHopRow		= l2Idx>>2;
			asicArpEntry.nextHopColumn      = l2Idx&0x3;
			memcpy(&asicArpEntry.hostID,&hostId[0],sizeof(uint64));
			asicArpEntry.subnetIdx = subnetIdx;
			rtl8198C_setAsicArp6(&asicArpEntry);
			return len;
                }
                if(strncmp(cmdptr, "del",3) == 0)
                {
			int idx;
			//idx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			idx = simple_strtol(cmdptr, NULL, 0);
			//Write to ASIC
			rtl8198C_delAsicArp6(idx);
			return len;
		}
                else
                {
                        goto errout;
                }
        }
        else
        {
errout:
                printk("error input  ()\n");
		printk("Usage:\n");
		printk("   echo add <subnetIdx> <hostId64> <l2Idx> <age> > /proc/rtl865x/v6Neigh \n");
		printk("   echo del <subnetIdx> <hostId64> > /proc/rtl865x/v6Neigh \n");
        }
	return len;
}

static int v6Neigh_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, v6Neigh_read, NULL));
}

static ssize_t v6Neigh_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return v6Neigh_write(file, userbuf,count, off);
}

static struct file_operations v6Neigh_proc_fops = {
	.open           = v6Neigh_single_open,
	.write          = v6Neigh_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

		
/* IPv6 6RD Table read/write */
static int32 v6rd_read( struct seq_file* s, void* v )
{
	uint32 idx;
	rtl8198C_tblAsicDrv_v6RDParam_t asic_v6rd;
	uint8 v6rdPrefix[8];
	seq_printf(s, "%s\n", "ASIC IPv6 6RD Table:\n");

	for(idx=0; idx<RTL8198C_IPv6RDTBL_SIZE; idx++)
		{
		
		if (rtl8198C_getAsicV6Rd(idx, &asic_v6rd) == FAILED)
		{
			seq_printf(s, "[%d]  (Invalid)\n", idx);
			continue;
		}
		
		memcpy(v6rdPrefix,&(asic_v6rd.v6rdPrefix),sizeof(v6rdPrefix));

		seq_printf(s, "[%d]	ipCE(%d.%d.%d.%d)  ipMaskCENum(%d)  \n",idx,(asic_v6rd.ipCE)>>24,(asic_v6rd.ipCE&0x00ff0000)>>16,
			(asic_v6rd.ipCE&0x0000ff00)>>8,asic_v6rd.ipCE&0xff,asic_v6rd.ipMaskCENum);
			
		seq_printf(s, "      6rdPrefix(%02x%02x:%02x%02x:%02x%02x:%02x%02x -----) maskPrefixNum(%d)\n",
			v6rdPrefix[0],v6rdPrefix[1],v6rdPrefix[2],v6rdPrefix[3],v6rdPrefix[4],v6rdPrefix[5],v6rdPrefix[6],v6rdPrefix[7],asic_v6rd.maskPrefixNum);
		
		
		seq_printf(s, " 	ipBR(%d.%d.%d.%d)  maskBRNum(%d)	v6RDmtu(%u) \n",asic_v6rd.ipBR>>24,(asic_v6rd.ipBR&0x00ff0000)>>16,
			(asic_v6rd.ipBR&0x0000ff00)>>8,asic_v6rd.ipBR&0xff,asic_v6rd.maskBRNum,asic_v6rd.v6RDmtu);

	}

	return 0;
}

	
static int32 v6rd_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

static int v6rd_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, v6rd_read, NULL));
}

static ssize_t v6rd_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return v6rd_write(file, userbuf, count, off);
}

static struct file_operations v6rd_proc_fops = {
	.open           = v6rd_single_open,
	.write          = v6rd_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


/* IPv6 DS-Lite Table read/write */
static int32 dslite_read( struct seq_file* s, void* v )
{
	uint32 idx;
	rtl8198C_tblAsicDrv_DSLiteParam_t asic_dslite;
	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	rtl_xdsl_dslite_t * dslp = NULL;
	extern rtl_xdsl_dslite_t * rtl_xdsl_getDSLiteList(void);
	#endif
	seq_printf(s, "%s\n", "ASIC IPv6 DSLite Table:\n");
		
	for(idx=0; idx<RTL8198C_DSLITETBL_SIZE; idx++)
				{

		if (rtl8198C_getAsicDSLite(idx, &asic_dslite) == FAILED)
		{
			seq_printf(s, "[%d]  (Invalid)\n", idx);
				continue;
		}

		seq_printf(s, "[%d]   hostIP :%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x   hostIPMaskNum(%d)\n",idx,asic_dslite.hostIP.s6_addr16[0],asic_dslite.hostIP.s6_addr16[1],
			asic_dslite.hostIP.s6_addr16[2],asic_dslite.hostIP.s6_addr16[3],asic_dslite.hostIP.s6_addr16[4],asic_dslite.hostIP.s6_addr16[5],
			asic_dslite.hostIP.s6_addr16[6],asic_dslite.hostIP.s6_addr16[7],asic_dslite.hostIPMaskNum);


		seq_printf(s, "       AFTRIP :%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x  ipMaskAFTRNum(%d)\n",asic_dslite.ipAFTR.s6_addr16[0],asic_dslite.ipAFTR.s6_addr16[1],
			asic_dslite.ipAFTR.s6_addr16[2],asic_dslite.ipAFTR.s6_addr16[3],asic_dslite.ipAFTR.s6_addr16[4],asic_dslite.ipAFTR.s6_addr16[5],
			asic_dslite.ipAFTR.s6_addr16[6],asic_dslite.ipAFTR.s6_addr16[7],asic_dslite.ipMaskAFTRNum);


		seq_printf(s, " 	dslMtu(%d)\n",asic_dslite.dslMtu);

	}

	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	seq_printf(s, "\n%s\n", "S/W IPv6 DSLite Table:\n");
	dslp = rtl_xdsl_getDSLiteList();
	while(dslp)
	{
		seq_printf(s, "valid:%d tunnel:%s remote:%pI6  local:%pI6 dev:%s asicIdx:%d \n",dslp->valid,dslp->tunnelName,dslp->remote.s6_addr32,dslp->local.s6_addr32, dslp->ifName, dslp->asicIdx);
		dslp = dslp->next;
	}
	#endif

	return 0;		
}


static int32 dslite_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	int dsLiteIdx;
	rtl8198C_tblAsicDrv_DSLiteParam_t dsLite;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
			
		strptr=tmpbuf;
	
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		
		if(!strncmp(tokptr,"?",1) || !strncmp(tokptr,"help",4))
			goto usage;
		else if(!strncmp(tokptr,"add",3))
		{
			memset(&dsLite,0,sizeof(dsLite));
			/*index*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			dsLiteIdx = simple_strtol(tokptr, NULL, 0);

			/*localIP*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			in6_pton(tokptr,-1,dsLite.hostIP.s6_addr,-1,NULL);

			/*localIP prefix length*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			dsLite.hostIPMaskNum = simple_strtol(tokptr, NULL, 0)-1;

			/*remoteIP*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			in6_pton(tokptr,-1,dsLite.ipAFTR.s6_addr,-1,NULL);

			/*remoteIP prefix length*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			dsLite.ipMaskAFTRNum = simple_strtol(tokptr, NULL, 0)-1;

			printk("Add dslite:%d local:%pI6/%d remote:%pI6/%d\n",dsLiteIdx,&dsLite.hostIP.s6_addr,dsLite.hostIPMaskNum+1,&dsLite.ipAFTR.s6_addr,dsLite.ipMaskAFTRNum+1);
			dsLite.valid = 1;
			rtl8198C_setAsicDSLite(dsLiteIdx,&dsLite);
			
			return len;
		}
		else if(!strncmp(tokptr,"del",3))
		{
			/*index*/
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			dsLiteIdx = simple_strtol(tokptr, NULL, 0);

			rtl8198C_delAsicDSLite(dsLiteIdx);

			return len;
		}
	}
	else
	{
errout:
		printk("error input\n");
	}
usage:
	printk("Usage:\n");
	printk("	echo <netifName> <localIP/localIP_prefix_len> <remoteIP/remoteIP_prefix_len> > /proc/rtl865x/dslite \n");
	
	return len;
}


static int dslite_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, dslite_read, NULL));
}

static ssize_t dslite_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return dslite_write(file, userbuf,count, off);
}

static struct file_operations dslite_proc_fops = {
	.open           = dslite_single_open,
	.write          = dslite_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/* IPv6 Multicast read/write */
static int32 hw6Mcast_read( struct seq_file* s, void* v )
{
	uint32 idx;
	rtl8198C_tblAsicDrv_IPv6multiCastParam_t asic_v6mcast;
	seq_printf(s, "%s\n", "ASIC IPv6 Mcast Table:\n");
	
	for(idx=0; idx<RTL8198C_IPv6MCASTTBL_SIZE; idx++)
	{

		if (rtl8198C_getAsicIpv6MulticastTable(idx, &asic_v6mcast) == FAILED)
		{
//			len += sprintf(page + len,"[%d]  (Invalid)\n", idx);
			continue;
		}

		
	seq_printf(s, "[%d]  srcIPAddr :%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x \n",idx,asic_v6mcast.srcIPAddr.s6_addr16[0],asic_v6mcast.srcIPAddr.s6_addr16[1],
		asic_v6mcast.srcIPAddr.s6_addr16[2],asic_v6mcast.srcIPAddr.s6_addr16[3],asic_v6mcast.srcIPAddr.s6_addr16[4],asic_v6mcast.srcIPAddr.s6_addr16[5],
		asic_v6mcast.srcIPAddr.s6_addr16[6],asic_v6mcast.srcIPAddr.s6_addr16[7]);

	seq_printf(s, " 	destIPAddr :%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x \n",asic_v6mcast.destIPAddr.s6_addr16[0],asic_v6mcast.destIPAddr.s6_addr16[1],
		asic_v6mcast.destIPAddr.s6_addr16[2],asic_v6mcast.destIPAddr.s6_addr16[3],asic_v6mcast.destIPAddr.s6_addr16[4],asic_v6mcast.destIPAddr.s6_addr16[5],
		asic_v6mcast.destIPAddr.s6_addr16[6],asic_v6mcast.destIPAddr.s6_addr16[7]);

	seq_printf(s, " 	sourcePort(%d) portMember(0x%x) extPortMember(0x%x) v6rdEngress(%d) v6rdTbIdx(%d) toCPU(%d) ageTime(%d)\n",
		asic_v6mcast.srcPort,asic_v6mcast.portMember,asic_v6mcast.extPortMember,
		asic_v6mcast.v6rdEngress,asic_v6mcast.v6rdTbIdx,asic_v6mcast.toCPU,asic_v6mcast.ageTime);
#if defined(CONFIG_RTL_8685S_HWNAT)
		if(IS_AFTER_RL6405)
		{
			seq_printf(s, " 	destIfidx(%d)\n",asic_v6mcast.difidx);
		}
#endif

	}

	return 0;
}

static int32 hw6Mcast_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

int hw6Mcast_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, hw6Mcast_read, NULL));
}

static ssize_t hw6Mcast_single_write(struct file * file, const char __user * userbuf,
             size_t count, loff_t * off)
{
	return hw6Mcast_write(file, userbuf, count, off);
}

struct file_operations hw6Mcast_proc_fops= {
	.open           = hw6Mcast_single_open,
	.write          = hw6Mcast_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/* IPv6 l3 Table read/write */
static int32 v6nexthop_read( struct seq_file* s, void* v )
{

	uint32 idx;
	rtl8198C_tblAsicDrv_v6NexthopParam_t asic_v6nexthop;
	seq_printf(s, "%s\n", "ASIC IPv6 6RD Table:\n");
	
	for(idx=0; idx<RTL8198C_V6NEXTHOPTBL_SIZE; idx++)
	{

		if (rtl8198C_getAsicNexthop6(idx, &asic_v6nexthop) == FAILED)
		{
//			len += sprintf(page + len,"[%d]  (Invalid)\n", idx);
			continue;
		}

		seq_printf(s, "[%d]  %s  nexthop[%d,%d] pppTbIdx(%d) destVlanIdx(%d)\n",idx,(asic_v6nexthop.isPppoe==TRUE? "pppoe": "ethernet") ,
		asic_v6nexthop.nextHopRow,asic_v6nexthop.nextHopColumn,asic_v6nexthop.pppTbIdx,asic_v6nexthop.destVlanIdx);

	}

	return 0;
}

static int32 v6nexthop_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
        char            *cmdptr;
	char		*strptr;
	uint32 v6NexthopIdx,type,dvidx,pppidx,l2idx;
	rtl8198C_tblAsicDrv_v6NexthopParam_t asic;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                if(strlen(strptr)==0)
                {
                        goto errout;
                }

                cmdptr = strsep(&strptr," ");
                if (cmdptr==NULL)
                {
                        goto errout;
                }

		/*parse command*/
		if(strncmp(cmdptr, "add",3) == 0)
		{
			//IPv6 Nexthop Index
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			v6NexthopIdx = simple_strtol(cmdptr, NULL, 0);
			//type
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			type = simple_strtol(cmdptr, NULL, 0);
			//dvidx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			dvidx = simple_strtol(cmdptr, NULL, 0);
			//pppidx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			pppidx = simple_strtol(cmdptr, NULL, 0);
			//l2idx
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			l2idx = simple_strtol(cmdptr, NULL, 0);

			//Write to ASIC
			memset(&asic,0,sizeof(asic));
			asic.isPppoe = (type==1?0:1);
			asic.pppTbIdx = pppidx;
			asic.destVlanIdx = dvidx;
			asic.nextHopRow = l2idx>>2;
			asic.nextHopColumn = l2idx&0x3;
			rtl8198C_setAsicNexthop6(v6NexthopIdx,  &asic);
			return len;
                }
                if(strncmp(cmdptr, "del",3) == 0)
                {
			//IPv6 Nexthop Index
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			v6NexthopIdx = simple_strtol(cmdptr, NULL, 0);

			//Write to ASIC
			memset(&asic,0,sizeof(asic));
			rtl8198C_setAsicNexthop6(v6NexthopIdx,  &asic);
			return len;
		}
                else
                {
                        goto errout;
                }
        }
        else
        {
errout:
                printk("error input  ()\n");
		printk("Usage:\n");
		printk("   echo add <index> <0(ethernet)|1(pppoe)> <dvidx> <pppidx> <l2index> > /proc/rtl865x/v6Nexthop \n");
		printk("   echo del <index> > /proc/rtl865x/v6Nexthop \n");
        }

	return len;
}

int v6nexthop_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, v6nexthop_read, NULL));
}

static ssize_t v6nexthop_single_write(struct file * file, const char __user * userbuf,
             size_t count, loff_t * off)
{
	return v6nexthop_write(file, userbuf, count, off);
}

struct file_operations v6nexthop_proc_fops= {
	.open           = v6nexthop_single_open,
	.write          = v6nexthop_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif /* CONFIG_RTL_8685S_HWNAT */

#ifdef CONFIG_RTL_MULTI_ETH_WAN
static int32 sw_l3_read( struct seq_file* s, void* v )
{
	rtl865x_route_t *head;
	#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
	rtl8198C_v6route_t *v6Head=NULL;
	#endif
	int8 *str[] = { "PPPoE", "L2", "ARP", " ", "CPU", "NxtHop", "DROP", " " };
	uint32 mask;
	ipaddr_t ipMask;

	seq_printf(s, "\n%s", "SW L3 Routing Table:\n");
	head = rtl865x_getRouteList();

	while (head)
	{
		ipMask = head->ipMask;
		
		if (ipMask)
		{
			for(mask=32; !(ipMask&0x01); ipMask=ipMask>>1)
				mask--;
		}
		else
			mask = 0;

		seq_printf(s, "\t[%d]  %d.%d.%d.%d/%d srcIP:%d.%d.%d.%d process(%s)  needInAsic:%d  netif:%s  addr:0x%x\n", 
			head->asicIdx, (head->ipAddr>>24), ((head->ipAddr&0x00ff0000)>>16), ((head->ipAddr&0x0000ff00)>>8), (head->ipAddr&0xff), 
			mask, (head->srcIp>>24), ((head->srcIp&0x00ff0000)>>16), ((head->srcIp&0x0000ff00)>>8), (head->srcIp&0xff), 
			str[head->process], head->needInAsic, head->dstNetif,(unsigned int)head);

	
		head = head->next;
	}

	#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
	seq_printf(s, "\n%s", "SW v6L3 Routing Table:\n");
	v6Head = rtl8685x_getv6RouteList();

	while (v6Head)
	{
		seq_printf(s, "\t[%d]  %pI6/%d process(%s)  needInAsic:%d  netif:%s  address:0x%x\n", 
			v6Head->asicIdx, v6Head->ipAddr.s6_addr32, v6Head->prefix_len,  
			str[v6Head->process], v6Head->needInAsic, v6Head->dstNetif,(unsigned int)v6Head);

	
		v6Head = v6Head->next;
	}
	#endif

	return 0;
}

static int32 sw_l3_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}

int sw_l3_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, sw_l3_read, NULL));
}

static ssize_t sw_l3_single_write(struct file * file, const char __user * userbuf,
             size_t count, loff_t * off)
{
	return sw_l3_write(file, userbuf, count, off);
}

struct file_operations sw_l3_proc_fops= {
	.open           = sw_l3_single_open,
	.write          = sw_l3_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

static int32 ip_read(struct seq_file *s, void *v)
{
	rtl865x_tblAsicDrv_extIntIpParam_t asic_ip;
	int32	i;
	int8 intIpBuf[sizeof"255.255.255.255"];
	int8 extIpBuf[sizeof"255.255.255.255"];

	seq_printf(s, "%s\n", "ASIC IP Table:\n");

	for(i=0; i<RTL8651_IPTABLE_SIZE; i++)
	{
		if (rtl8651_getAsicExtIntIpTable(i,  &asic_ip) == FAILED)
		{
			seq_printf(s, "  [%d] (Invalid)\n", i);
			continue;
		}
		inet_ntoa_r(asic_ip.intIpAddr, intIpBuf);
		inet_ntoa_r(asic_ip.extIpAddr,extIpBuf);			
		seq_printf(s, "  [%d] intip(%-14s) extip(%-14s) type(%s) nhIdx(%d)\n",
					i, intIpBuf,extIpBuf,
					(asic_ip.localPublic==TRUE? "LP" : (asic_ip.nat==TRUE ? "NAT" : "NAPT")), asic_ip.nhIndex);
	}

	return 0;
}

static int32 ip_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	char		*dotPtr;
	int32	i;
	char  ifname[10];
	unsigned int ip32;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		/*interface names*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		strcpy(ifname,tokptr);
		
		/*destination ip*/
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		ip32=0;
		for(i=0;i<4;i++)
		{
			dotPtr=strsep(&tokptr,".");
			if(dotPtr==NULL)
			{
				break;
			}
			ip32=(ip32<<8)|simple_strtol(dotPtr, NULL, 0);
		}
		
		rtl8676_add_napt_extIp(ifname,ip32);
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}

static int32 pppoe_read(struct seq_file *s, void *v)
{
	rtl865x_tblAsicDrv_pppoeParam_t asic_pppoe;
	int32	i;

	seq_printf(s, "%s\n", "ASIC PPPOE Table:\n");
	for(i=0; i<RTL8651_PPPOETBL_SIZE; i++) 
	{
		if (rtl8651_getAsicPppoe(i,  &asic_pppoe) == FAILED)
			continue;
		seq_printf(s, "\t[%d]  sessionID(%d)  ageSec(%d)\n", i, asic_pppoe.sessionId, asic_pppoe.age);
	}
	return 0;
}

static int32 pppoe_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
        char            tmpbuf[512];
        char            *strptr;
        char            *tokptr;
        unsigned int pppIdx,sid;
	rtl865x_tblAsicDrv_pppoeParam_t asicPpp;

        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                /* PPPoE index */
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        goto errout;
                }
                pppIdx = simple_strtol(tokptr, NULL, 0);

                /* PPPoE session Id */
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        goto errout;
                }
                sid = simple_strtol(tokptr, NULL, 0);

		bzero(&asicPpp, sizeof(rtl865x_tblAsicDrv_pppoeParam_t));
		asicPpp.sessionId = sid;
		asicPpp.age = 300;
	
		rtl8651_setAsicPppoe(pppIdx, &asicPpp);
        }
        else
        {
errout:
                printk("error input\n");
		printk("Usage:\n");
		printk("  echo <pppIdx> <sid> /proc/rtl865x/pppoe");
        }

        return len;
}

#endif

#if defined(CONFIG_RTL_LAYERED_DRIVER_L4)
extern struct nat_table *getSwNAPTTbl(void);
int32 napt_show(struct seq_file *s, void *v)
{

	int len;	
	rtl865x_tblAsicDrv_naptTcpUdpParam_t asic_tcpudp;
	uint32 idx, entry=0;

	len = seq_printf(s, "%s\n", "ASIC NAPT TCP/UDP Table:\n");

	for(idx=0; idx<RTL8651_TCPUDPTBL_SIZE; idx++) {
		if (rtl8651_getAsicNaptTcpUdpTable(idx, &asic_tcpudp) == FAILED)
			continue;

		if (asic_tcpudp.isValid == 1 || asic_tcpudp.isDedicated == 1 ) {
			len += seq_printf(s, "[%4d] %d.%d.%d.%d:%d {V,D}={%d,%d} col1(%d) col2(%d) static(%d) tcp(%d)\n",
			       idx,
			       asic_tcpudp.insideLocalIpAddr>>24, (asic_tcpudp.insideLocalIpAddr&0x00ff0000) >> 16,
			       (asic_tcpudp.insideLocalIpAddr&0x0000ff00)>>8, asic_tcpudp.insideLocalIpAddr&0x000000ff,
			       asic_tcpudp.insideLocalPort, 
			       asic_tcpudp.isValid, asic_tcpudp.isDedicated,
			       asic_tcpudp.isCollision, asic_tcpudp.isCollision2, asic_tcpudp.isStatic, asic_tcpudp.isTcp );

			len += seq_printf(s, "   age(%d) offset(%d) tcpflag(%d) SelEIdx(%d) SelIPIdx(%d) priValid:%d pri(%d)\n",
			        asic_tcpudp.ageSec, asic_tcpudp.offset<<10, asic_tcpudp.tcpFlag, 
#if defined(CONFIG_RTL_HW_NAPT_4KENTRY)
					(asic_tcpudp.selEIdxExt<<10) | asic_tcpudp.selEIdx, asic_tcpudp.selExtIPIdx,asic_tcpudp.priValid,asic_tcpudp.priority );
#else
			        asic_tcpudp.selEIdx, asic_tcpudp.selExtIPIdx,asic_tcpudp.priValid,asic_tcpudp.priority );
#endif
#if defined(CONFIG_RTL_8685S_HWNAT)
#if defined(CONFIG_RTL_HW_NAPT_4KENTRY)
			len += seq_printf(s, "	dscpRmkValid(%d) dscpRmkValue(%d) ",
					asic_tcpudp.dscpRmkValid,asic_tcpudp.dscpRmkValue);
#endif
			len += seq_printf(s, "	nhIdxValid(%d) nhIdx(%d) \n",
					asic_tcpudp.nhIdxValid,asic_tcpudp.nhIdx);
#endif
			entry++;
		}
	}
	len += seq_printf(s, "Total entry: %d\n", entry);	
	
	return 0;
}

int napt_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, napt_show, NULL));
}

struct file_operations napt_single_seq_file_operations = {
        .open           = napt_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

#include "./l4Driver/rtl865x_nat_local.h"
extern int MAX_NAPT_HW_NUMBER;
extern int MAX_FASTPATH_NUMBER;
int32 naptNum_show(struct seq_file *s, void *v)
{
	int swInNum=0,swOutNum=0;
	int hwInNum=0,hwOutNum=0;
	int i;
	struct nat_table *nat_tbl = getSwNAPTTbl();

	rtl865x_tblAsicDrv_naptTcpUdpParam_t asic_nat;
	for(i=0;i<RTL8651_TCPUDPTBL_SIZE;i++)
	{
		memset(&asic_nat,0,sizeof(asic_nat));
		rtl8651_getAsicNaptTcpUdpTable(i, &asic_nat);
		if(nat_tbl->nat_bucket[i].flags&NAT_OUTBOUND)
		{
			swOutNum++;
			if(asic_nat.isValid)
			{
				if(asic_nat.tcpFlag==0x3)
					hwOutNum++;
				else
					printk("[NAPT:%d] s/w outbound existed but h/w tcpFlag:0x%x . @ %s %d\n",i,asic_nat.tcpFlag,__func__,__LINE__);
			}
			else
				printk("[NAPT:%d] h/w not existed but s/w existed. @ %s %d\n",i,__func__,__LINE__);
		}
		else if(nat_tbl->nat_bucket[i].flags&NAT_INBOUND)
		{
			swInNum++;
			if(asic_nat.isValid)
			{
				if(asic_nat.tcpFlag==0x2)
					hwInNum++;
				else
					printk("[NAPT:%d] s/w inbound existed but h/w tcpFlag:0x%x. @ %s %d\n",i,asic_nat.tcpFlag,__func__,__LINE__);
			}
			else
				printk("[NAPT:%d] h/w inbound not existed but s/w inbound existed. @ %s %d\n",i,__func__,__LINE__);
		}
		else if(asic_nat.isValid){
				printk("[NAPT:%d] h/w (tcpFlag:0x%x) existed but s/w not existed. @ %s %d\n",i,asic_nat.tcpFlag,__func__,__LINE__);
                        	memset(&asic_nat,0,sizeof(asic_nat));
                	        rtl8651_setAsicNaptTcpUdpTable(1,i,&asic_nat);
		}
	}	
	printk("Used HW NAPT entries:%d[in:%d out:%d] SW NAPT entries:%d[in:%d out:%d] FastPath entries:%d\n",MAX_NAPT_HW_NUMBER,hwInNum,hwOutNum,swInNum+swOutNum,swInNum,swOutNum,MAX_FASTPATH_NUMBER);

	return 0;
}

int naptNum_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, naptNum_show, NULL));
}

struct file_operations naptNum_single_seq_file_operations = {
        .open           = naptNum_single_open,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

#if defined(CONFIG_RTL_LAYERED_DRIVER_L4)
extern int32 rtl865x_sw_napt_seq_read(struct seq_file *s, void *v);
extern int32 rtl865x_sw_napt_seq_write( struct file *filp, const char *buff,unsigned long len, loff_t *off );

int sw_napt_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtl865x_sw_napt_seq_read, NULL));
}

static ssize_t sw_napt_proc_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	return rtl865x_sw_napt_seq_write(file, userbuf,count, off);
}

struct file_operations sw_napt_single_seq_file_operations = {
        .open           = sw_napt_single_open,
	 .write		=sw_napt_proc_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

static int32 diagnostic_read(struct seq_file *s, void *v)
{
	uint32	regData, regData1;
	#if defined (CONFIG_RTL_8685S_HWNAT)
	uint32	regData2;
	uint32 qnMaxUsedCnt[8];
	#endif
	int		port, regIdx;
	uint32	mask, offset;

	seq_printf(s, "Diagnostic Register Info:\n");

	regData = READ_MEM32(GDSR0);
	seq_printf(s, "MaxUsedDescriptor: %d CurUsed Descriptor: %d\n",
		(regData&MaxUsedDsc_MASK)>>MaxUsedDsc_OFFSET,
		(regData&USEDDSC_MASK)>>USEDDSC_OFFSET);
	seq_printf(s, "DescRunOut: %s TotalDescFC: %s ShareBufFC: %s\n",
		(regData&DSCRUNOUT)?"YES":"NO", (regData&TotalDscFctrl_Flag)?"YES":"NO", (regData&SharedBufFCON_Flag)?"YES":"NO");

	for(regIdx = 0; regIdx<2; regIdx++)
	{
		regData = READ_MEM32(PCSR0+(regIdx<<2));

		for(port=0; port<4; port++)
		{


/*queueModify Boyce 2014-06-27*/
			if(port+(regIdx<<2) >6)
				break;
		
			switch(port)
			{
				case 0:
					mask = P0OQCgst_MASK;
					offset = P0OQCgst_OFFSET;
					break;
				case 1:
					mask = P1OQCgst_MASK;
					offset = P1OQCgst_OFFSET;
					break;
				case 2:
					mask = P2OQCgst_MASK;
					offset = P2OQCgst_OFFSET;
					break;
				default:
					mask = P3OQCgst_MASK;
					offset = P3OQCgst_OFFSET;
					break;
			}
			regData1 = (regData&mask)>>offset;
			if (regData1==0)
				seq_printf(s, "Port%d not congestion\n", port+(regIdx<<2));
			else
			{
				seq_printf(s, "Port%d queue congestion mask 0x%x\n", port+(regIdx<<2), regData1);
			}
		}
	}

	for(port=0;port<=CPU;port++)
	{

/*queueModify Boyce 2014-06-27*/
#if defined(CONFIG_RTL_8685_8PRIQUE)
		seq_printf(s, "Port%d each queue used descriptor: Queue[0~7]: [ ", port);
		for(regIdx=0; regIdx<4; regIdx++)
		{
			if(regIdx==3){
				
#if defined (CONFIG_RTL_8685S_HWNAT)
				regData = READ_MEM32(P0_DCR3+(port<<4));
				regData1 = READ_MEM32(P0_QMDCR0+(port*12)+8);
				qnMaxUsedCnt[6]= (regData1>>Pn_q6_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[7]= (regData1>>Pn_q7_maxdesc_offset)&Pn_qm_maxdesc_mask;
				seq_printf(s, "%d(%d) %d(%d) ",(regData>>10)&0x3ff, qnMaxUsedCnt[6],(regData>>20)&0x3ff, qnMaxUsedCnt[7] );
#else
				regData = READ_MEM32(P0_DCR3+(port<<4));
				seq_printf(s, "%d %d ",(regData>>10)&0x3ff ,(regData>>20)&0x3ff );
#endif

			}else{
		
#if defined (CONFIG_RTL_8685S_HWNAT)
				regData = READ_MEM32(P0_DCR0+(port<<4)+(regIdx<<2));
				regData1 = READ_MEM32(P0_QMDCR0+(port*12));
				regData2 = READ_MEM32(P0_QMDCR0+(port*12)+4);
				qnMaxUsedCnt[0]= (regData1>>Pn_q0_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[1]= (regData1>>Pn_q1_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[2]= (regData1>>Pn_q2_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[3]= (regData2>>Pn_q3_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[4]= (regData2>>Pn_q4_maxdesc_offset)&Pn_qm_maxdesc_mask;
				qnMaxUsedCnt[5]= (regData2>>Pn_q5_maxdesc_offset)&Pn_qm_maxdesc_mask;
				seq_printf(s, "%d(%d) %d(%d) ", 
					((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET), 
					(regIdx==0?qnMaxUsedCnt[0]:(regIdx==1?qnMaxUsedCnt[2]:qnMaxUsedCnt[4])),
					((regData&Pn_OQDSCR_MASK)>>Pn_ODD_OQDSCR_OFFSET),
					(regIdx==0?qnMaxUsedCnt[1]:(regIdx==1?qnMaxUsedCnt[3]:qnMaxUsedCnt[5])));
#else
				regData = READ_MEM32(P0_DCR0+(port<<4)+(regIdx<<2));
				seq_printf(s, "%d %d ", 
					((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET), 
					((regData&Pn_OQDSCR_MASK)>>Pn_ODD_OQDSCR_OFFSET));
#endif
			}
		}

		regData = READ_MEM32(P0_DCR3+(port<<4));
		seq_printf(s, "]  Input queue [%d]\n", 
				((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET));

#else
		seq_printf(s, "Port%d each queue used descriptor: Queue[0~5]: [ ", port);
		for(regIdx=0; regIdx<3; regIdx++)
		{
			regData = READ_MEM32(P0_DCR0+(port<<4)+(regIdx<<2));
			#if defined (CONFIG_RTL_8685S_HWNAT)
			regData = READ_MEM32(P0_DCR0+(port<<4)+(regIdx<<2));
			regData1 = READ_MEM32(P0_QMDCR0+(port*12));
			regData2 = READ_MEM32(P0_QMDCR0+(port*12)+4);
			qnMaxUsedCnt[0]= (regData1>>Pn_q0_maxdesc_offset)&Pn_qm_maxdesc_mask;
			qnMaxUsedCnt[1]= (regData1>>Pn_q1_maxdesc_offset)&Pn_qm_maxdesc_mask;
			qnMaxUsedCnt[2]= (regData1>>Pn_q2_maxdesc_offset)&Pn_qm_maxdesc_mask;
			qnMaxUsedCnt[3]= (regData2>>Pn_q3_maxdesc_offset)&Pn_qm_maxdesc_mask;
			qnMaxUsedCnt[4]= (regData2>>Pn_q4_maxdesc_offset)&Pn_qm_maxdesc_mask;
			qnMaxUsedCnt[5]= (regData2>>Pn_q5_maxdesc_offset)&Pn_qm_maxdesc_mask;
			seq_printf(s, "%d(%d) %d(%d) ",
				((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET),
				((regIdx==0)?qnMaxUsedCnt[0]:((regIdx==1)?qnMaxUsedCnt[2]:qnMaxUsedCnt[4])),
				((regData&Pn_OQDSCR_MASK)>>Pn_ODD_OQDSCR_OFFSET),
				((regIdx==0)?qnMaxUsedCnt[1]:((regIdx==1)?qnMaxUsedCnt[3]:qnMaxUsedCnt[5])));
			#else
			seq_printf(s, "%d %d ",
				((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET),
				((regData&Pn_OQDSCR_MASK)>>Pn_ODD_OQDSCR_OFFSET));
			#endif
		}

		regData = READ_MEM32(P0_DCR3+(port<<4));
		seq_printf(s, "]  Input queue [%d]\n",
				((regData&Pn_EQDSCR_MASK)>>Pn_EVEN_OQDSCR_OFFSET));
#endif

	}

	return 0;
}

static int32 diagnostic_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char            tmpbuf[512];
	char            *strptr;
	char            *cmdptr;
        if (buff && !copy_from_user(tmpbuf, buff, len))
        {
                tmpbuf[len] = '\0';

                strptr=tmpbuf;

                if(strlen(strptr)==0)
                {
                        goto errout;
                }

                cmdptr = strsep(&strptr," ");
                if (cmdptr==NULL)
                {
                        goto errout;
                }

                /*parse command*/
                if(!strncmp(cmdptr, "help",4) || !strncmp(cmdptr, "?", 1))
			goto usage;
		#if defined (CONFIG_RTL_8685S_HWNAT)
                else if(strncmp(cmdptr, "clear",5) == 0)
                {
                        WRITE_MEM32(PQMDCR,0x7f7f);
			return len;
                }
		#endif
		goto usage;
	}
errout:
	printk("Cmd error!\n");
usage:
	printk("Usage: show HWNAT mib counter.\n");
	#if defined (CONFIG_RTL_8685S_HWNAT)
	printk("echo clear > /proc/rtl865x/diagnostic\n");
	printk(" -- Clear diagnostic counters.\n");
	#endif
	return len;
}

static int32 port_bandwidth_read(struct seq_file *s, void *v)
{
	uint32	regData;
	uint32	data0, data1;
	int		port;
//	int 		pBandwidth;
	
	seq_printf(s, "Dump Port Bandwidth Info:\n");

	for(port=0;port<=CPU;port++)
	{
#if defined (CONFIG_RTL_8685S_HWNAT)

		regData = READ_MEM32(IBCR0+((port>>1)<<2));
		if(port&1)
		{
			data0 = (regData&IBWC_ODDPORT_MASK)>>IBWC_ODDPORT_OFFSET;
			data0 = data0 | ((READ_MEM32(IBCR3)>>(port*4)&0xf)<<16);
		}
		else
		{
			data0 = (regData&IBWC_EVENPORT_MASK)>>IBWC_EVENPORT_OFFSET;
			data0 = data0 | ((READ_MEM32(IBCR3)>>(port*4)&0xf)<<16);
		
		}
		
		regData = READ_MEM32(WFQRCRP0+((port*3)<<2));
		data1 = (regData&APR_MASK)>>APR_OFFSET;	
		
		if(port == CPU)
		{
			//do nothing
		}else{

			if (data0)
			{
				if (data0<1024)
					seq_printf(s, "Port%d Ingress:[%dKbps]	", port,data0);
				else
					seq_printf(s, "Port%d Ingress:[%d.%03dMbps]	", port, data0/1024, data0%1024);
			}
			else
			{
				seq_printf(s, "Port%d Ingress:FullSpeed(Line Speed)	", port);
			}

		}


		if(data1!=(APR_MASK>>APR_OFFSET))
		{
			data1++;
			
			if (data1<1024)
				seq_printf(s, "Engress:[%dKbps]\n", data1);
			else
				seq_printf(s, "Engress:[%d.%03dMbps]\n", data1/1024, (data1%1024));

		}
		else
			seq_printf(s, "Egress:FullSpeed\n");


#else /* CONFIG_RTL_8685S_HWNAT */
		regData = READ_MEM32(IBCR0+((port>>1)<<2));
		if(port&1)
		{
			data0 = (regData&IBWC_ODDPORT_MASK)>>IBWC_ODDPORT_OFFSET;
		}
		else
		{
			data0 = (regData&IBWC_EVENPORT_MASK)>>IBWC_EVENPORT_OFFSET;
		}
		
		regData = READ_MEM32(WFQRCRP0+((port*3)<<2));
		data1 = (regData&APR_MASK)>>APR_OFFSET;
		
		if(port == CPU)
		{
			//do nothing
		}else{
		
		if (data0)
		{
				data0++;
			if (data0<64)
				seq_printf(s, "Port%d Ingress:[%dKbps]	", port, (data0<<4)/1000);
			else
				seq_printf(s, "Port%d Ingress:[%d.%03dMbps]	", port, (data0<<14)/1000000, ((data0<<14)%1000000)/1000);
		}
		else
		{
				seq_printf(s, "Port%d Ingress:FullSpeed(Line Speed)	", port);
		}

		}



		if(data1!=(APR_MASK>>APR_OFFSET))
		{
			data1++;
			
			if (data1<16)
				seq_printf(s, "Engress:[%dKbps]\n", (data1<<16)/1000);
			else
				seq_printf(s, "Engress:[%d.%03dMbps]\n", (data1<<16)/1000000, ((data1<<16)%1000000)/1000);

		}
		else
			seq_printf(s, "Egress:FullSpeed\n");


#endif /* CONFIG_RTL_8685S_HWNAT */

	}
	
	return 0;
}

static int32 port_bandwidth_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
        char tmpbuf[16], *tokptr, *strptr;
        int     port,rate,unit=1;

        memset(tmpbuf, 0, 16);

        if (buff && !copy_from_user(tmpbuf, buff, len)) {
                tmpbuf[len] = '\0';
                strptr = tmpbuf;

                /* portID */
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        return len;
                }
                port=(uint32)simple_strtol(tokptr, NULL, 0);
                if(port<0 || port>6) goto error;

                /* rate */
                tokptr = strsep(&strptr," ");
                if (tokptr==NULL)
                {
                        return len;
                }
				
                rate=(uint32)simple_strtol(tokptr, NULL, 0);
                if(rate<0)
                        rate = -1; /* disable limit */


				tokptr = strsep(&strptr," ");
				
				if(tokptr!=NULL && (*tokptr=='M' || *tokptr=='m' || *tokptr=='K' || *tokptr=='k') )
				{
					if(*tokptr=='M' || *tokptr=='m')
						unit=1024*1024; // Mbps
					else
						unit=1024;		// Kbps
				}


				printk("set port %d rate %d bps \n",port,rate*unit);
                rtl865x_qosSetBandwidth((0x1<<port),rate*unit);

                return len;
        }
error:
        printk("Usage:\n");
		printk(" [#rate(in bps  1M=1024*1024=1048576bps  10M=10*1024*1024=10485760bps  1k=1024bps , if(rate<0) disable rate limit ] \n");
        printk("  echo [#port] [#rate(in bps)] [unit(k/m)]> /proc/rtl865x/port_bandwidth \n");

#endif
        return len;
}

static int32 queue_bandwidth_read(struct seq_file *s, void *v)
{
	uint32	regData;
	uint32	data0, data1;
	int		port, queue;
#if !defined(CONFIG_RTL_8685S_HWNAT)
	extern unsigned int BSP_SYSCLK;	
#endif

	if (queue_bandwidth_record_portmask==0)
	{
		seq_printf(s, "Please set the dump mask firstly.\n");
		return 0;
	}
	seq_printf(s, "Dump Queue Bandwidth Info:\n");

	for(port=PHY0;port<=CPU;port++)
	{
		uint32 queue_number;
		
		if ((queue_bandwidth_record_portmask&(1<<port))==0)
			continue;
		
		regData = READ_MEM32(QNUMCR);
		rtl8651_getAsicOutputQueueNumber(port,&queue_number);
		seq_printf(s, "Port%d Queue number:	%d\n", port, queue_number);
		
		#if defined(CONFIG_RTL_8685_8PRIQUE)
		for(queue=QUEUE0;queue<=QUEUE7;queue++)
		#else
		for(queue=QUEUE0;queue<=QUEUE5;queue++)
		#endif
		{
			rtl8651_getAsicQueueFlowControlConfigureRegister(port, queue, &data0);
			seq_printf(s, "	==>Queue%d FC %s | ", queue, data0?"Enabled":"Disabled");

			rtl8651_getAsicQueueWeight(port, queue, &data0, &data1);
			if (data0 == STR_PRIO)
			{
				seq_printf(s, "Type: STR\n");
			}
			else
			{
				seq_printf(s, "Type: WFQ [weight:%d]\n", data1+1);
			}
			
			regData = READ_MEM32(P0Q0RGCR+(queue<<2)+((port*6)<<2));
			data1 = (regData&L1_MASK)>>L1_OFFSET;

			if(data1==(L1_MASK>>L1_OFFSET))
			{
				seq_printf(s, "	    BurstSize UnLimit | ");
			}
			else
			{
				seq_printf(s, "	    BurstSize[%dKbps] | ", data1);
			}

			data0 = (regData&APR_MASK)>>APR_OFFSET;
			data1 = (regData&PPR_MASK)>>PPR_OFFSET;
			if(data0!=(APR_MASK>>APR_OFFSET))
			{
				int scale;
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S)	|| defined(CONFIG_RTL8685SB)
				scale=2;
#else
				scale=4;
#endif
				data0++;

#if !defined(CONFIG_RTL_8685S_HWNAT)
				data0=data0*((BSP_SYSCLK/1000000)/200);
#endif
/*				
				if (data0<16)
					seq_printf(s, "Engress: avgRate[%dKbps], peakRate[%d]\n", (data0<<6), 1<<data1);
				else
*/				
					seq_printf(s, "Engress: avgRate[%d.%3dMbps], peakRate[%d]\n", data0>>scale, (data0&0xf)<<6, 1<<data1);

			}
			else
				seq_printf(s, "Egress: avgRate & peakRateFullSpeed\n");
			
		}		
	}
	
	return 0;
}

static int32 queue_bandwidth_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char tmpbuf[16], *tokptr, *strptr;
	int	port;

	memset(tmpbuf, 0, 16);
	
	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len] = '\0';
		strptr = tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			return len;
		}
		queue_bandwidth_record_portmask=(uint32)simple_strtol(tokptr, NULL, 0);

		printk("Dump info of: ");
		for(port=PHY0;port<=CPU;port++)
		{
			if ((1<<port)&queue_bandwidth_record_portmask)
				printk("port%d ", port);
		}
		printk("\n");
	}

	return len;
}

#if defined(CONFIG_RTL_ETH_PRIV_SKB_DEBUG)
static int32 rtl819x_proc_privSkbInfo_read(struct seq_file *s, void *v)
{
	int cpu_queue_cnt,rxRing_cnt,txRing_cnt,wlan_txRing_cnt,wlan_txRing_cnt1, mbuf_pending_cnt;
	int rx_skb_queue_cnt,poll_buf_cnt;
	unsigned long flags=0;

	seq_printf(s, "original eth private buf total(%d)\n",MAX_ETH_SKB_NUM);

	SMP_LOCK_ETH(flags);
	mbuf_pending_cnt = get_mbuf_pending_times();
	cpu_queue_cnt = get_cpu_completion_queue_num();
	rxRing_cnt = get_nic_rxRing_buf();
	txRing_cnt = get_nic_txRing_buf();
#if defined(CONFIG_RTL8192CD)
	wlan_txRing_cnt = get_nic_buf_in_wireless_tx("wlan0");
	wlan_txRing_cnt1 = get_nic_buf_in_wireless_tx("wlan1");
#else
	wlan_txRing_cnt = 0;
	wlan_txRing_cnt1 = 0;
#endif
	rx_skb_queue_cnt = get_buf_in_rx_skb_queue();
	poll_buf_cnt = get_buf_in_poll();
	SMP_UNLOCK_ETH(flags);

	seq_printf(s,"cpu completion cnt(%d)\nnic rxring cnt(%d)\nnic txring cnt(%d)\nwlan0 txring cnt(%d)\nwlan1 txring cnt(%d)\nrx skb queue cnt(%d)\npool buf cnt(%d)\nmbuf pending times(%d)\nsum(%d)\n",
	cpu_queue_cnt,rxRing_cnt,txRing_cnt,wlan_txRing_cnt,wlan_txRing_cnt1, rx_skb_queue_cnt,poll_buf_cnt,mbuf_pending_cnt,
	cpu_queue_cnt+rxRing_cnt+txRing_cnt+wlan_txRing_cnt+wlan_txRing_cnt1+rx_skb_queue_cnt+poll_buf_cnt);

	return 0;
}

static int32 rtl819x_proc_privSkbInfo_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}
#else
static int32 rtl819x_proc_privSkbInfo_read(struct seq_file *s, void *v)
{
	return PROC_READ_RETURN_VALUE;
}

static int32 rtl819x_proc_privSkbInfo_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	#if 0
	char  tmpbuf[32];
	if(len>32)
	{
		goto errout;
	}
	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len -1] = '\0';
		if(tmpbuf[0] == '1') {
			rtl_dumpIndexs();
		}
	}
	else
	{
errout:
		rtlglue_printf("error input\n");
	}
	#endif
	return len;
}
#endif


static int32 port_status_read(struct seq_file *s, void *v)
{	
	uint32	regData;
	uint32	data0;
	int		port;
	
	seq_printf(s, "Dump Port Status:\n");

	for(port=PHY0;port<=CPU;port++)
	{
		regData = READ_MEM32(PSRP0+((port)<<2));

		if (port==CPU)
			seq_printf(s, "CPUPort ");
		else
			seq_printf(s, "Port%d ", port);
		data0 = regData & PortStatusLinkUp;
		
		if (data0)
			seq_printf(s, "LinkUp | ");
		else
		{
			seq_printf(s, "LinkDown\n\n");
			continue;
		}
		data0 = regData & PortStatusNWayEnable;
		seq_printf(s, "NWay Mode %s\n", data0?"Enabled":"Disabled");
		data0 = regData & PortStatusRXPAUSE;
		seq_printf(s, "	RXPause %s | ", data0?"Enabled":"Disabled");
		data0 = regData & PortStatusTXPAUSE;
		seq_printf(s, "TXPause %s\n", data0?"Enabled":"Disabled");
		data0 = regData & PortStatusDuplex;
		seq_printf(s, "	Duplex %s | ", data0?"Enabled":"Disabled");
		data0 = (regData&PortStatusLinkSpeed_MASK)>>PortStatusLinkSpeed_OFFSET;
		seq_printf(s, "Speed %s\n\n", data0==PortStatusLinkSpeed100M?"100M":
			(data0==PortStatusLinkSpeed1000M?"1G":
				(data0==PortStatusLinkSpeed10M?"10M":"Unkown")));
	}

	return 0;
}

static int32 port_status_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	uint32	port_mask;
	char		*strptr, *cmd_addr;
	char		*tokptr;
	int 	type;
	int 		port;
	int forceMode = 0;
	int forceLink = 0;
	int forceLinkSpeed = 0;
	int forceDuplex = 0;
	uint32 advCapability = 0;

#define SPEED10M 	0
#define SPEED100M 	1
#define SPEED1000M 	2

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len-1] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		if (!memcmp(cmd_addr, "port", 4))
		{
			port_mask=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			
			if(strcmp(tokptr,"10_half") == 0)
				type = HALF_DUPLEX_10M;
			else if(strcmp(tokptr,"100_half") == 0)
				type = HALF_DUPLEX_100M;
			else if(strcmp(tokptr,"10_full") == 0)
				type = DUPLEX_10M;
			else if(strcmp(tokptr,"100_full") == 0)
				type = DUPLEX_100M;
			else
				type = PORT_AUTO;

			switch(type)
			{
				case HALF_DUPLEX_10M:
				{
					forceMode=TRUE;
					forceLink=TRUE;
					forceLinkSpeed=SPEED10M;
					forceDuplex=FALSE;
					advCapability=(1<<HALF_DUPLEX_10M);
					break;
				}
				case HALF_DUPLEX_100M:
				{
					forceMode=TRUE;
					forceLink=TRUE;
					forceLinkSpeed=SPEED100M;
					forceDuplex=FALSE;
					advCapability=(1<<HALF_DUPLEX_100M);
					break;
				}				
				case DUPLEX_10M:
				{
					forceMode=TRUE;
					forceLink=TRUE;
					forceLinkSpeed=SPEED10M;
					forceDuplex=TRUE;
					advCapability=(1<<DUPLEX_10M);
					break;
				}
				case DUPLEX_100M:
				{
					forceMode=TRUE;
					forceLink=TRUE;
					forceLinkSpeed=SPEED100M;
					forceDuplex=TRUE;
					advCapability=(1<<DUPLEX_100M);
					break;
				}				
				default:	
				{
					forceMode=FALSE;
					forceLink=TRUE;
					/*all capality*/
					advCapability=(1<<PORT_AUTO);		
				}
			}
				
			
			for(port = 0; port < CPU; port++)
			{
				if((1<<port) & port_mask)
				{
					rtl865xC_setAsicEthernetForceModeRegs(port, forceMode, forceLink, forceLinkSpeed, forceDuplex);
							
					/*Set PHY Register*/
					rtl8651_setAsicEthernetPHYSpeed(port,forceLinkSpeed);
					rtl8651_setAsicEthernetPHYDuplex(port,forceDuplex);
					rtl8651_setAsicEthernetPHYAutoNeg(port,forceMode?FALSE:TRUE);
					rtl8651_setAsicEthernetPHYAdvCapability(port,advCapability);
					rtl8651_restartAsicEthernetPHYNway(port);
				}
			}
			
		}		
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("port status only support \"port\" as the first parameter\n");
		printk("format: \"port port_mask 10_half/100_half/10_full/100_full/1000_full/auto\"\n");
	}
	return len;
}

static int32 port_phyreset_read(struct seq_file *s, void *v)
{	
	return 0;
}

static int32 port_phyreset_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	uint32		port_mask;
	char		*strptr, *cmd_addr;
	char		*tokptr;
	int 		port;

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len-1] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		if (!memcmp(cmd_addr, "port", 4))
		{
			port_mask=simple_strtol(tokptr, NULL, 0);

			for(port = 0; port < CPU; port++)
			{
				if((1<<port) & port_mask)
				{
					rtl8651_setAsicEthernetPHYReset(port);
				}
			}
			
		}		
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("port phy reset only support \"port\" as the first parameter\n");
		printk("format: \"port port_mask\"\n");
	}
	return len;
}


#ifdef CONFIG_RTL_LAYERED_DRIVER_L2
 /*sw_l2*/
int sw_l2_single_open(struct inode *inode, struct file *file)
{
	printk("sw_l2_single_open\n");
	return(single_open(file, rtl865x_sw_l2_proc_read, NULL));
}

static ssize_t sw_l2_single_write(struct file * file, const char __user * userbuf,
             size_t count, loff_t * off)
{
	return rtl865x_sw_l2_proc_write(file, userbuf,count, off);
}

struct file_operations sw_l2_proc_fops= {
	.open           = sw_l2_single_open,
	.write          = sw_l2_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

#if defined (CONFIG_RTL_ENABLE_RATELIMIT_TABLE)
static int32 rate_limit_read( char *page, char **start, off_t off, int count, int *eof, void *data )
{
	int		len;
	rtl865x_tblAsicDrv_rateLimitParam_t asic_rl;
	uint32 entry;

	len = sprintf(page, "Dump rate limit table:\n");
	for(entry=0; entry<RTL8651_RATELIMITTBL_SIZE; entry++) {
		if (rtl8651_getAsicRateLimitTable(entry, &asic_rl) == SUCCESS) {
			len += sprintf(page+len, " [%d]  Token(%u)  MaxToken(%u)  remainTime Unit(%u)  \n\trefillTimeUnit(%u)  refillToken(%u)\n",
				entry, asic_rl.token, asic_rl.maxToken, asic_rl.t_remainUnit, asic_rl.t_intervalUnit, asic_rl.refill_number);
		}
		else len += sprintf(page+len, " [%d]  Invalid entry\n", entry);
	}
	len += sprintf(page+len, "\n");

	return len;
}

static int32 rate_limit_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	return len;
}
#endif

static int32 rtl865x_proc_mibCounter_read(struct seq_file *s, void *v)
{
	rtl865xC_dumpAsicDiagCounter();
	return 0;
}

static int32 rtl865x_proc_mibCounter_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 		tmpbuf[512];
	char		*strptr;
	char		*cmdptr;
	uint32	portNum=0xFFFFFFFF;
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		
		strptr=tmpbuf;

		if(strlen(strptr)==0)
		{
			goto errout;
		}
		
		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		
		/*parse command*/
		if(strncmp(cmdptr, "clear",5) == 0)
		{
			rtl8651_clearAsicCounter();
		}
		else if(strncmp(cmdptr, "dump",4) == 0)
		{
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			
			if(strncmp(cmdptr, "port",4) != 0)
			{
				goto errout;
			}
			
			cmdptr = strsep(&strptr," ");
			if (cmdptr==NULL)
			{
				goto errout;
			}
			portNum = simple_strtol(cmdptr, NULL, 0);
		
				
			if((portNum>=0) && (portNum<=RTL8651_PORT_NUMBER))
			{
				extern int32 rtl8651_returnAsicCounter(uint32 offset); 
				extern uint64 rtl865xC_returnAsicCounter64(uint32 offset);
				uint32 addrOffset_fromP0 = portNum * MIB_ADDROFFSETBYPORT;
				
				if ( portNum == RTL8651_PORT_NUMBER )
					printk("<CPU port (extension port included)>\n");
				else
					printk("<Port: %d>\n", portNum);

				printk("Rx counters\n");
				printk("   Rcv %llu bytes, Drop %u pkts, CRCAlignErr %u, FragErr %u, JabberErr %u\n", 
					rtl865xC_returnAsicCounter64( OFFSET_IFINOCTETS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT1DTPPORTINDISCARDS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3STATSFCSERRORS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSFRAGMEMTS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSJABBERS_P0 + addrOffset_fromP0 ));
				printk("   Unicast %u pkts, Multicast %u pkts, Broadcast %u pkts\n", 
					rtl8651_returnAsicCounter( OFFSET_IFINUCASTPKTS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSMULTICASTPKTS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSBROADCASTPKTS_P0 + addrOffset_fromP0 ));
				printk("   < 64: %u pkts, 64: %u pkts, 65 -127: %u pkts, 128 -255: %u pkts\n", 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSUNDERSIZEPKTS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS64OCTETS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS65TO127OCTETS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS128TO255OCTETS_P0 + addrOffset_fromP0 ));
				printk("   256 - 511: %u pkts, 512 - 1023: %u pkts, 1024 - 1518: %u pkts\n", 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS256TO511OCTETS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS512TO1023OCTETS_P0 + addrOffset_fromP0), 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS1024TO1518OCTETS_P0 + addrOffset_fromP0 ) );
				printk("   oversize: %u pkts, Control unknown %u pkts, Pause %u pkts\n", 
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSOVERSIZEPKTS_P0 + addrOffset_fromP0 ),
					rtl8651_returnAsicCounter( OFFSET_DOT3CONTROLINUNKNOWNOPCODES_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3INPAUSEFRAMES_P0 + addrOffset_fromP0 ));
				
				printk("Output counters\n");
				printk("   Snd %llu bytes, Unicast %u pkts, Multicast %u pkts\n",
					rtl865xC_returnAsicCounter64( OFFSET_IFOUTOCTETS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_IFOUTUCASTPKTS_P0 + addrOffset_fromP0 ),
					rtl8651_returnAsicCounter( OFFSET_IFOUTMULTICASTPKTS_P0 + addrOffset_fromP0 ));
				printk("   Broadcast %u pkts, Late collision %u, Deferred transmission %u \n",
					rtl8651_returnAsicCounter( OFFSET_IFOUTBROADCASTPKTS_P0 + addrOffset_fromP0 ),
					rtl8651_returnAsicCounter( OFFSET_DOT3STATSLATECOLLISIONS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3STATSDEFERREDTRANSMISSIONS_P0 + addrOffset_fromP0 ));
				printk("   Collisions %u Single collision %u Multiple collision %u pause %u\n",
					rtl8651_returnAsicCounter( OFFSET_ETHERSTATSCOLLISIONS_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3STATSSINGLECOLLISIONFRAMES_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3STATSMULTIPLECOLLISIONFRAMES_P0 + addrOffset_fromP0 ), 
					rtl8651_returnAsicCounter( OFFSET_DOT3OUTPAUSEFRAMES_P0 + addrOffset_fromP0 ));
				
			}
			else
			{
				goto errout;
			}
		}
		else
		{
			goto errout;
		}
		
	}
	else
	{
errout:
		printk("error input\n");
	}

	return len;
}


static int32 proc_phyReg_read(struct seq_file *s, void *v)
{
	return PROC_READ_RETURN_VALUE;
}

#ifdef CONFIG_RTL_8198
void getPhyByPortPage(int port, int page)
{
	uint32	regData;
	int reg;

	//change page num
	//rtl8651_setAsicEthernetPHYReg(port, 31, page);
	if (page>=31)
	{	
		rtl8651_setAsicEthernetPHYReg( port, 31, 7  );
		rtl8651_setAsicEthernetPHYReg( port, 30, page  );
	}
	else if (page>0)
	{
		rtl8651_setAsicEthernetPHYReg( port, 31, page  );
	}
					
	for(reg=0;reg<32;reg++)
	{
		rtl8651_getAsicEthernetPHYReg( port, reg, &regData);	
		printk("port:%d,page:%d,regId:%d,regData:0x%x\n",port,page,reg,regData);
	}
	//if(page!=3)
	//{
		printk("------------------------------------------\n");
	//}

	//change back to page 0
	rtl8651_setAsicEthernetPHYReg(port, 31, 0 );

}

static const int _8198_phy_page[] = {	0, 1, 2, 3,     		4, 5, 6, 32, 
								  	33, 34, 35, 36,	40, 44, 45, 46, 
								  	64, 65, 66, 69,	70, 80, 81, 161 };
#endif


static int32 proc_phyReg_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char 		tmpbuf[64];
	uint32	phyId, pageId,regId, regData;
	char		*strptr, *cmd_addr;
	char		*tokptr;
	int32 	ret;
	int 		i, j;

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
	
		if (!memcmp(cmd_addr, "read", 4))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			phyId=simple_strtol(tokptr, NULL, 0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);
			
			ret=rtl8651_getAsicEthernetPHYReg(phyId, regId, &regData); 
			if(ret==SUCCESS)
			{
				printk("read phyId(%d), regId(%d),regData:0x%x\n", phyId, regId, regData);
			}
			else
			{
				printk("error input!\n");
			}
		}
		else if (!memcmp(cmd_addr, "write", 5))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			phyId=simple_strtol(tokptr, NULL, 0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regData=simple_strtol(tokptr, NULL, 0);
		
			ret=rtl8651_setAsicEthernetPHYReg(phyId, regId, regData);
			if(ret==SUCCESS)
			{
				printk("Write phyId(%d), regId(%d), regData:0x%x\n", phyId, regId, regData);
			}
			else
			{
				printk("error input!\n");
			}
		}
#ifdef CONFIG_8198_PORT5_RGMII
		else if (!memcmp(cmd_addr, "8370read", 8))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 16);
			ret = rtl8370_getAsicReg(regId, &regData); 
			
			if(ret==0)
			{
				printk("rtl8370_getAsicReg: reg= %x, data= %x\n", regId, regData);
			}
			else
			{
				printk("get fail %d\n", ret);
			}
		}
		else if (!memcmp(cmd_addr, "8370write", 9))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 16);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regData=simple_strtol(tokptr, NULL, 16);
		
			ret = rtl8370_setAsicReg(regId, regData);

			if(ret==0)
			{
				printk("rtl8370_setAsicReg: reg= %x, data= %x\n", regId, regData);
			}
			else
			{
				printk("set fail %d\n", ret);
			}
		}
#endif
		else if (!memcmp(cmd_addr, "extRead", 7))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			phyId=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			pageId=simple_strtol(tokptr, NULL, 0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);

			//switch page
			if (pageId>=31)
			{	
				rtl8651_setAsicEthernetPHYReg( phyId, 31, 7  );
				rtl8651_setAsicEthernetPHYReg( phyId, 30, pageId  );
			}
			else if (pageId>0)
			{
				rtl8651_setAsicEthernetPHYReg( phyId, 31, pageId  );
			}
	
			ret=rtl8651_getAsicEthernetPHYReg(phyId, regId, &regData);
			
			if(ret==SUCCESS)
			{
				printk("extRead phyId(%d), pageId(%d), regId(%d), regData:0x%x\n", phyId,pageId, regId, regData);
			}
			else
			{
				printk("error input!\n");
			}

			//change back to page 0
			rtl8651_setAsicEthernetPHYReg(phyId, 31, 0);
			
		}
		else if (!memcmp(cmd_addr, "extWrite", 8))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			phyId=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			pageId=simple_strtol(tokptr, NULL, 0);
			
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regData=simple_strtol(tokptr, NULL, 0);

			//switch page
			if (pageId>=31)
			{	
				rtl8651_setAsicEthernetPHYReg( phyId, 31, 7  );
				rtl8651_setAsicEthernetPHYReg( phyId, 30, pageId  );
			}
			else if (pageId>0)
			{
				rtl8651_setAsicEthernetPHYReg( phyId, 31, pageId  );
			}
	
			ret=rtl8651_setAsicEthernetPHYReg(phyId, regId, regData);
			
			if(ret==SUCCESS)
			{
				printk("extWrite phyId(%d), pageId(%d), regId(%d), regData:0x%x\n", phyId, pageId, regId, regData);
			}
			else
			{
				printk("error input!\n");
			}
			
			//change back to page 0
			rtl8651_setAsicEthernetPHYReg(phyId, 31, 0);
		}
		else if (!memcmp(cmd_addr, "snr", 3))
		{
			uint32 	sum;
			for (i=0;i<5;i++) 
			{
				if (REG32(PSRP0 + (i * 4)) & PortStatusLinkUp) 
				{
					for (j=0, sum=0;j<10;j++) 
					{
						rtl8651_getAsicEthernetPHYReg(i, 29, &regData);
						sum += regData;
						mdelay(10);
					}
					sum /= 10;
					//db = -(10 * log(sum/262144));
					//printk("  port %d SNR = %d dB\n", i, db);
					printk("  port %d SUM = %d\n", i, sum);
				}
				else 
				{
					printk("  port %d is link down\n", i);
				}
			}
		}
		else if (!memcmp(cmd_addr, "dumpAll", 7))
		{
			int port;
#ifdef CONFIG_RTL_8196C
			int page,reg;
#endif
			for (port=0; port<5; port++)
			{
				printk("==========================================\n");
				
#ifdef CONFIG_RTL_8196C
				for(page=0;page<4;page++)
				{
					//change page num
					rtl8651_setAsicEthernetPHYReg(port, 31, page);
					for(reg=0;reg<32;reg++)
					{
						rtl8651_getAsicEthernetPHYReg( port, reg, &regData);	
						printk("port:%d,page:%d,regId:%d,regData:0x%x\n",port,page,reg,regData);
					}
					if(page!=3)
					{
						printk("------------------------------------------\n");
					}
					//change back to page 0
					rtl8651_setAsicEthernetPHYReg(port, 31, 0 );
				}
#elif defined(CONFIG_RTL_8198)
				//set pageNum {0 1 2 3 4 5 6 32 33 34 35 36 40 44 45 46 64 65 66 69 70 80 81 161}       
				for (i=0; i<24; i++)
					getPhyByPortPage(port,  _8198_phy_page[i]);
#endif				
			}
		}
	}
	else
	{
errout:
		printk("error input!\n");
	}

	return len;
}



static int32 storm_read(struct seq_file *s, void *v)
{
	uint32	regData;
	uint32 port;
	uint32 totalExtPortNum=3;	
	seq_printf(s, "Dump storm control info:\n");

	regData = READ_MEM32(BSCR);
	seq_printf(s, "rate(%d)\n",regData*100/30360);

	for ( port = 0; port < RTL8651_PORT_NUMBER + totalExtPortNum; port++ )
	{
		regData = READ_MEM32(PCRP0+port*4);
		seq_printf(s, "port%d, %s BCSC, %s BC, %s MC\n", port,regData&ENBCSC?"enable":"disable",regData&BCSC_ENBROADCAST?"enable":"disable",
					regData&BCSC_ENMULTICAST?"enable":"disable");
	}

	return 0;
}

static int32 storm_write(struct file *file, const char *buffer,
		      unsigned long count, void *data)
{
	uint32 tmpBuf[32];
	uint32 stormCtrlType=0x3;//mc & bc
	uint32 enableStormCtrl=FALSE;
	uint32 percentage=0;
	uint32 uintVal;

	if (buffer && !copy_from_user(tmpBuf, buffer, count))
	{
		tmpBuf[count-1]=0;
		uintVal=simple_strtoul((char *)tmpBuf, NULL, 0);
		printk("%s(%d) uintval(%u) \n",__FUNCTION__,__LINE__,uintVal);//Added for test
		if(uintVal>100)
		{
			enableStormCtrl=FALSE;
			percentage=0;
		}
		else
		{
			enableStormCtrl=TRUE;
			percentage=uintVal;
		}
		//printk("%s(%d),enableStormCtrl=%d,percentage=%d\n",__FUNCTION__,__LINE__,
		//	enableStormCtrl,percentage);//Added for test
		rtl865x_setStormControl(stormCtrlType,enableStormCtrl,percentage);
		return count;
	}
	return -EFAULT;
}


/*storm_control*/
int storm_control_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, storm_read, NULL));
}

static ssize_t storm_control_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return storm_write(file, userbuf,count, off);
}

struct file_operations storm_control_proc_fops= {
	.open           = storm_control_single_open,
	.write          = storm_control_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

 /*hs*/
int hs_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, hs_read, NULL));
}

static ssize_t hs_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return hs_write(file, userbuf,count, off);
}

struct file_operations hs_proc_fops= {
	.open           = hs_single_open,
	.write          = hs_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/*pvid*/
int pvid_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, pvid_read, NULL));
}

static ssize_t pvid_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return pvid_write(file, userbuf,count, off);
}

struct file_operations pvid_proc_fops= {
	.open           = pvid_single_open,
	.write          = pvid_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/*mirrorPort*/
int mirrorPort_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, mirrorPort_read, NULL));
}

static ssize_t mirrorPort_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return mirrorPort_write(file, userbuf,count, off);
}

struct file_operations mirrorPort_proc_fops= {
	.open           = mirrorPort_single_open,
	.write          = mirrorPort_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

 /*l2*/
int l2_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, l2_read, NULL));
}

static ssize_t l2_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return l2_write(file, userbuf,count, off);
}

struct file_operations l2_proc_fops= {
	.open           = l2_single_open,
	.write          = l2_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};


/*port_bandwidth*/
int port_bandwidth_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, port_bandwidth_read, NULL));
}
static ssize_t port_bandwidth_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return port_bandwidth_write(file, userbuf,count, off);
}
struct file_operations port_bandwidth_proc_fops= {
        .open           = port_bandwidth_single_open,
        .write		    = port_bandwidth_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

/*queue_bandwidth*/
int queue_bandwidth_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, queue_bandwidth_read, NULL));
}
static ssize_t queue_bandwidth_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return queue_bandwidth_write(file, userbuf,count, off);
}
struct file_operations queue_bandwidth_proc_fops= {
        .open           = queue_bandwidth_single_open,
        .write		    = queue_bandwidth_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


#if defined(CONFIG_RTL_LAYERED_DRIVER) && defined(CONFIG_RTL865X_EVENT_PROC_DEBUG)
/*eventMgr*/
int eventMgr_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, rtl865x_event_proc_read, NULL));
}
static ssize_t eventMgr_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtl865x_event_proc_write(file, userbuf,count, off);
}
struct file_operations eventMgr_proc_fops= {
        .open           = eventMgr_single_open,
        .write		    = eventMgr_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

#ifdef CONFIG_RTL_LAYERED_DRIVER_L3
/*arp*/
int arp_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, arp_read, NULL));
}
static ssize_t arp_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return arp_write(file, userbuf,count, off);
}
struct file_operations arp_proc_fops= {
        .open           = arp_single_open,
        .write		    = arp_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*nexthop*/
int nexthop_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, nexthop_read, NULL));
}	
static ssize_t nexthop_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return nexthop_write(file, userbuf,count, off);
}
struct file_operations nexthop_proc_fops= {
        .open           = nexthop_single_open,
        .write		    = nexthop_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*l3*/
int l3_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, l3_read, NULL));
}	
static ssize_t l3_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return l3_write(file, userbuf,count, off);
}
struct file_operations l3_proc_fops= {
        .open           = l3_single_open,
        .write		    = l3_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*ip*/
int ip_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, ip_read, NULL));
}
static ssize_t ip_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return ip_write(file, userbuf,count, off);
}
struct file_operations ip_proc_fops= {
        .open           = ip_single_open,
        .write		    = ip_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*pppoe*/
int pppoe_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, pppoe_read, NULL));
}
static ssize_t pppoe_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return pppoe_write(file, userbuf,count, off);
}
struct file_operations pppoe_proc_fops= {
        .open           = pppoe_single_open,
        .write		    = pppoe_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

/*hwMCast*/
#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
int hwMCast_single_open(struct inode *inode, struct file *file)
{
	return (single_open(file, rtl865x_proc_hw_mcast_read, NULL));
}

static ssize_t hwMCast_single_write(struct file * file, const char __user * userbuf,
					size_t count, loff_t * off)
{
	return rtl865x_proc_hw_mcast_write(file, userbuf,count, off);
}

struct file_operations hwMCast_proc_fops= {
	.open           = hwMCast_single_open,
	.write          = hwMCast_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/*swMCast*/
int swMCast_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, rtl865x_proc_sw_mcast_read, NULL));
}

static ssize_t swMCast_single_write(struct file * file, const char __user * userbuf,
			size_t count, loff_t * off)
{
	return rtl865x_proc_sw_mcast_write(file, userbuf,count, off);
}

struct file_operations swMCast_proc_fops= {
	.open           = swMCast_single_open,
	.write          = swMCast_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif


#if defined(CONFIG_RTL_PROC_DEBUG)||defined(CONFIG_RTL_DEBUG_TOOL)
/*privSkbInfo*/
int privSkbInfo_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtl819x_proc_privSkbInfo_read, NULL));
}
static ssize_t privSkbInfo_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtl819x_proc_privSkbInfo_write(file, userbuf,count, off);
}
struct file_operations privSkbInfo_proc_fops= {
        .open           = privSkbInfo_single_open,
        .write		    = privSkbInfo_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*memory*/
int memory_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, proc_mem_read, NULL));
}
static ssize_t memory_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return proc_mem_write(file, userbuf,count, off);
}
struct file_operations memory_proc_fops= {
        .open           = memory_single_open,
        .write		    = memory_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*diagnostic*/
int diagnostic_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, diagnostic_read, NULL));
}
static ssize_t diagnostic_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return diagnostic_write(file, userbuf,count, off);
}
struct file_operations diagnostic_proc_fops= {
        .open           = diagnostic_single_open,
        .write		    = diagnostic_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*port_status*/
int port_status_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, port_status_read, NULL));
}
static ssize_t port_status_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return port_status_write(file, userbuf,count, off);
}
struct file_operations port_status_proc_fops= {
        .open           = port_status_single_open,
        .write		    = port_status_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*port_phyreset*/
int port_phyreset_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, port_phyreset_read, NULL));
}
static ssize_t port_phyreset_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return port_phyreset_write(file, userbuf,count, off);
}
struct file_operations port_phyreset_proc_fops= {
        .open           = port_phyreset_single_open,
        .write		    = port_phyreset_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};

/*phyReg*/
int phyReg_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, proc_phyReg_read, NULL));
}
static ssize_t phyReg_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return proc_phyReg_write(file, userbuf,count, off);
}
struct file_operations phyReg_proc_fops= {
        .open           = phyReg_single_open,
        .write		    = phyReg_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
/*asicCounter*/
int asicCounter_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtl865x_proc_mibCounter_read, NULL));
}
static ssize_t asicCounter_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtl865x_proc_mibCounter_write(file, userbuf,count, off);
}
struct file_operations asicCounter_proc_fops= {
        .open           = asicCounter_single_open,
        .write		    = asicCounter_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif
#endif

#if defined(CONFIG_RTL_8685S_HWNAT)

static int32 ext_storm_read(struct seq_file *s, void *v)
{
	uint32	regData;
	uint32 port;
	int i;
	uint32 meterTimeUnit[4];
	printk("Dump extend storm control info:\n");

	for(port=0;port<6;port++)
	{
		regData = READ_MEM32(SCR0 + ((port>>1)<<2));
		regData = regData>>((port&0x1)*16);
		printk("P%d:",port);
		printk(" UNKN_DA[sel:%s meter:%d] ",((regData>>0)&0x1) ==1?"EN ":"DIS",(regData>>6)&0x3);
		printk(" UNKN_MC[sel:%s meter:%d] ",((regData>>1)&0x1) ==1?"EN ":"DIS",(regData>>8)&0x3);
		printk(" ARP[sel:%s meter:%d] ",((regData>>2)&0x1) ==1?"EN ":"DIS",(regData>>10)&0x3);
		printk(" DHCP[sel:%s meter:%d] ",((regData>>3)&0x1) ==1?"EN ":"DIS",(regData>>12)&0x3);
		printk(" IGMP_MLD[sel:%s meter:%d] \n",((regData>>4)&0x1) ==1?"EN ":"DIS",(regData>>14)&0x3);
	}

	for(i=0;i<4;i++){
		switch(((READ_MEM32(SCR3)>>16)>>(i*2))&0x3){
			case 0:
				meterTimeUnit[i]=25000;
				break;
			case 1:
				meterTimeUnit[i]=2500;
				break;

			case 2:
				meterTimeUnit[i]=250;
				break;

			case 3:
				meterTimeUnit[i]=500;
				break;

		}
	}

	printk("\nmeter0:%d timeUnit0_sel=%d bps0=%dkbps\nmeter1:%d timeUnit1_sel=%d bps1=%dkbps\nmeter2:%d timeUnit2_sel=%d bps2=%dkbps\nmeter3:%d timeUnit3_sel=%d bps3=%dkbps\n"
		,(READ_MEM32(SCR4)&STORM_MTR_THR0_MASK)
		,((READ_MEM32(SCR3)>>16))&0x3
		,(READ_MEM32(SCR4)&STORM_MTR_THR0_MASK)*64*1000/(meterTimeUnit[0])
		,((READ_MEM32(SCR4)>>16)&STORM_MTR_THR0_MASK)
		,((READ_MEM32(SCR3)>>16)>>2)&0x3
		,((READ_MEM32(SCR4)>>16)&STORM_MTR_THR0_MASK)*64*1000/(meterTimeUnit[1])
		,(READ_MEM32(SCR5)&STORM_MTR_THR0_MASK)
		,((READ_MEM32(SCR3)>>16)>>4)&0x3
		,(READ_MEM32(SCR5)&STORM_MTR_THR0_MASK)*64*1000/(meterTimeUnit[2])
		,((READ_MEM32(SCR5)>>16)&STORM_MTR_THR0_MASK)
		,((READ_MEM32(SCR3)>>16)>>6)&0x3
		,((READ_MEM32(SCR5)>>16)&STORM_MTR_THR0_MASK)*64*1000/(meterTimeUnit[3]));
	return 0;
}

static int32 ext_storm_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	char		*tokptr,*strptr,*mode;
	int port,type,enable,meter,rate,timeunit;

	if (buff && !copy_from_user(tmpbuf, buff, len)) 
	{
		tmpbuf[len] = '\0';
		strptr=tmpbuf;

		mode = strsep(&strptr," ");
		if(strcmp(mode,"port")==0){

			/* port */
			tokptr = strsep(&strptr," ");
			port=simple_strtol(tokptr, NULL, 0);
			if(port<0 || port>6) goto Error;

			/* type */
			tokptr = strsep(&strptr," ");
			type=simple_strtol(tokptr, NULL, 0);
			if(type<0 || type >4) goto Error;

			/* enable/disable */
			tokptr = strsep(&strptr," ");
			enable=simple_strtol(tokptr, NULL, 0);
			if(enable!=0 && enable!=1) goto Error;

			/* meter */
			tokptr = strsep(&strptr," ");
			meter=simple_strtol(tokptr, NULL, 0);
			if(meter<0 || meter>3) goto Error;
			if(rtl819x_perPortExtStormControl(type,meter,port,enable)==FAILED)
				goto Error;
		}else if (strcmp(mode,"meterValue")==0){

			/* meter */
			tokptr = strsep(&strptr," ");
			meter=simple_strtol(tokptr, NULL, 0);
			if(meter<0 || meter>3) goto Error;
			
			/* rate */
			tokptr = strsep(&strptr," ");
			rate=simple_strtol(tokptr, NULL, 0);

			if(rtl819x_setExtStormCtrlRate(meter,rate)==FAILED)
				goto Error;

		}else if(strcmp(mode,"timeUnit")==0){

			/* meter */
			tokptr = strsep(&strptr," ");
			meter=simple_strtol(tokptr, NULL, 0);
			if(meter<0 || meter>3) goto Error;
			
			/* timeunit */
			tokptr = strsep(&strptr," ");
			timeunit=simple_strtol(tokptr, NULL, 0);
			if(rtl819x_setExtStormCtrl_TimeUnit(meter,timeunit)==FAILED)
				goto Error;
		}else{
			goto Error;
		}
		
		return len;
	}
Error:
	printk("[ERROR]\n");
	printk("mode -- [port/meterValue/timeUnit]\n");
	printk("Usage: mode\n");
	printk(" port:  Port[0~6] Type[0~4](0:UNKN_DA 1:UNKN_MC 2:ARP 3:DHCP 4:IGMP_MLD) Enable/Disable[0/1] Meter[0~3] \n");
	printk(" meterValue:  Meter[0~3] meterValue[0-65535]\n");
	printk(" timeUnit :  Meter[0~3] timeUnit[0-3]\n\n");
	
	return len;
}

static int32 swred_read(struct seq_file *s, void *v)
{
	uint32	regData,regData2;
	uint32 port,queue,dscp,dp;
	printk("Dump SWRED info:\n");

	regData = READ_MEM32(SWREDCR0);
	printk("\n  -- dpsel:%s dei_outer:%s dei0_dp:%d dei1_dp:%d -- \n",(((0x1<<8)&regData)==0)?"DSCP":"DEI",(((0x1<<9)&regData)==0)?"INNER":"OUTER",(regData>>16)&0x3,(regData>>18)&0x3);
	for(port=0;port<6;port++)
	{
		printk("\n  Port%d:SWRED %s. thres0:[%d-%d] thres1:[%d-%d] thres2:[%d-%d]\n",port,((regData&(0x1<<port))==0)?"dis":"en"
			,READ_MEM32(P0G0SRDCR+(port*12))&0xff,(READ_MEM32(P0G0SRDCR+(port*12))>>16)&0xff,READ_MEM32(P0G0SRDCR+(port*12)+4)&0xff,(READ_MEM32(P0G0SRDCR+(port*12)+4)>>16)&0xff,READ_MEM32(P0G0SRDCR+(port*12)+8)&0xff,(READ_MEM32(P0G0SRDCR+(port*12)+8)>>16)&0xff);
		
		for(queue=0;queue<8;queue++)
		{
			if(port<4) regData2=(READ_MEM32(SWREDCR1)>>(port<<3))&0xff;
			else regData2=(READ_MEM32(SWREDCR2)>>((port-4)<<3))&0xff;
			printk("     Q%d:%s",queue,((regData2&(0x1<<queue))==0)?"dis":"en");
		}
		
		printk("\n     Queue thres0:[%d-%d] thres1:[%d-%d] thres2:[%d-%d]\n"
			,READ_MEM32(QSRDCRP0G0+(port*12))&0xff,(READ_MEM32(QSRDCRP0G0+(port*12))>>16)&0xff,READ_MEM32(QSRDCRP0G0+(port*12)+4)&0xff,(READ_MEM32(QSRDCRP0G0+(port*12)+4)>>16)&0xff,READ_MEM32(QSRDCRP0G0+(port*12)+8)&0xff,(READ_MEM32(QSRDCRP0G0+(port*12)+8)>>16)&0xff);
		printk("\n");
	}

	printk(" DSCP to DP Mapping:\n");
	for(dscp=0;dscp<64;dscp++)
	{
		if(dscp<16)
			dp = READ_MEM32(SWREDDPMAPCR0)>>(dscp*2);
		else if(dscp<32)
			dp = READ_MEM32(SWREDDPMAPCR0+4)>>((dscp-16)*2);
		else if(dscp<48)
			dp = READ_MEM32(SWREDDPMAPCR0+8)>>((dscp-32)*2);
		else
			dp = READ_MEM32(SWREDDPMAPCR0+12)>>((dscp-48)*2);

		dp &= 0x3;
		if((dscp%8)==0)printk("\n");
		
		printk(" dscp%d:%d ",dscp,dp);
	}
	printk("\n");

	printk("\n SWRED Status:\n");
	printk(" port[6-0] stats=%06x\n",(READ_MEM32(SWREDDROPSTAT1)>>24)&0x3f);
	printk(" port[0] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT0)>>0)&0xff);
	printk(" port[1] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT0)>>8)&0xff);
	printk(" port[2] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT0)>>16)&0xff);
	printk(" port[3] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT0)>>24)&0xff);
	printk(" port[4] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT1)>>0)&0xff);
	printk(" port[5] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT1)>>8)&0xff);
	printk(" port[6] per queue[7-0] status : %08x\n",(READ_MEM32(SWREDDROPSTAT1)>>16)&0xff);


	return 0;
}

static int32 swred_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	char		*tokptr,*strptr;
	int regData;
	char *type,*mode,*queueMode,*inout,*sel;
	int port,queue=-1,enable,thres0_min,thres0_max,thres1_min,thres1_max,thres2_min,thres2_max,dp,dscp;

	if (buff && !copy_from_user(tmpbuf, buff, len)) 
	{
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		type = strsep(&strptr," ");

		/* name */
		if(strcmp(type,"mode")==0)
		{
			/* mode */
			mode = strsep(&strptr," ");
			if((strncmp(mode,"port",4)!=0) && ((strncmp(mode,"queue",5)!=0)))
			{
				printk("Parameter mode error!\n");
				goto Error;
			}

			/* port */
			tokptr = strsep(&strptr," ");
			port=simple_strtol(tokptr, NULL, 0);
			if(port<0 || port>6)
			{
				printk("Parameter port error!\n");
				goto Error;
			}

			/* queue (option)*/
			queueMode = strsep(&strptr," ");
			tokptr = queueMode;//strsep(&strptr," ");
			if(strncmp(queueMode,"queue",5)==0)
			{
				tokptr = strsep(&strptr," ");
				queue=simple_strtol(tokptr, NULL, 0);
				if(queue<0 || queue>8)
				{
					printk("Parameter queue error!\n");
					goto Error;
				}
				tokptr = strsep(&strptr," "); //enable point
			}else{
				queueMode=NULL;
			}

			/* enable */
			enable=simple_strtol(tokptr, NULL, 0);
			if(enable<0 || enable>1)
			{
				printk("Parameter enable error!\n");
				goto Error;
			}

			/* thres */
			tokptr = strsep(&strptr," ");
			thres0_min=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			thres0_max=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			thres1_min=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			thres1_max=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			thres2_min=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			thres2_max=simple_strtol(tokptr, NULL, 0);
			if(thres0_min<0 || thres0_max<0 || thres1_min<0 || thres1_max<0 || thres2_min<0 || thres2_max<0)
			{
				printk("Parameter thres %d %d %d %d %d %d error!\n",thres0_min,thres0_max,thres1_min,thres1_max,thres2_min,thres2_max);
				goto Error;
			}
			
			if(strncmp(mode,"port",4)==0 && queueMode==NULL)
			{
				if(rtl819x_setPerPortSwred(port,enable,thres0_min,thres0_max,thres1_min,thres1_max,thres2_min,thres2_max)==FAILED)
					goto Error;
				
			}
			else if(queueMode && (strncmp(queueMode,"queue",5)==0))
			{
				if(rtl819x_setPerQueuePerPortSwred(port,enable,queue,thres0_min,thres0_max,thres1_min,thres1_max,thres2_min,thres2_max)==FAILED)
					goto Error;
			}
			else
				goto Error;
		}
		else if(strcmp(type,"dei0_dp")==0)
		{
			/* DP */
			tokptr = strsep(&strptr," ");
			dp=simple_strtol(tokptr, NULL, 0);
			if(dp<0 || dp>2) goto Error;

			regData = READ_MEM32(SWREDCR0);
			regData &= ~(0x3<<16);
			regData |= (dp<<16);
			WRITE_MEM32(SWREDCR0,regData);
		}
		else if(strcmp(type,"dei1_dp")==0)
		{
			/* DP */
			tokptr = strsep(&strptr," ");
			dp=simple_strtol(tokptr, NULL, 0);
			if(dp<0 || dp>2) goto Error;

			regData = READ_MEM32(SWREDCR0);
			regData &= ~(0x3<<18);
			regData |= (dp<<18);
			WRITE_MEM32(SWREDCR0,regData);
		}
		else if(strcmp(type,"dei_outer")==0)
		{
			regData = READ_MEM32(SWREDCR0);
			regData &= ~(0x1<<9);
			/* outer/inner */
			inout = strsep(&strptr," ");
			if(strncmp(inout,"in",2)==0)
				WRITE_MEM32(SWREDCR0,regData);
			else if(strncmp(inout,"out",3)==0)
				WRITE_MEM32(SWREDCR0,regData|(0x1<<9));
			else goto Error;
				
		}
		else if(strcmp(type,"dscp_dp")==0)
		{
			/* DSCP */
			tokptr = strsep(&strptr," ");
			dscp=simple_strtol(tokptr, NULL, 0);
			if(dscp<0 || dscp>63) goto Error;

			/* DP */
			tokptr = strsep(&strptr," ");
			dp=simple_strtol(tokptr, NULL, 0);
			if(dp<0 || dp>2) goto Error;

			if(rtl819x_setSwredDscpToDP(dscp,dp)==FAILED)
				goto Error;

		}
		else if(strcmp(type,"swred_sel")==0)
		{
			regData = READ_MEM32(SWREDCR0);
			regData &= ~(0x1<<8);
			/* dscp/dei */
			sel = strsep(&strptr," ");
			if(strncmp(sel,"dscp",4)==0)
			{
				WRITE_MEM32(SWREDCR0,regData);
			}
			else if(strncmp(sel,"dei",3)==0)
			{
				WRITE_MEM32(SWREDCR0,regData|(0x1<<8));
			}
			else
			{
				printk("Parameter swred_sel error !\n");
				goto Error;
			}
		}
		else 
		{
			printk("Parameter type error !\n");
			goto Error;
		}

		return len;
	}
Error:
	printk("[ERROR]\n");
	printk("Usage:\n   ");
	printk("  echo [mode|dei0_dp|dei1_dp|dei_outer|dscp_dp|swred_sel]\n");
	printk("  Parameter:\n");
	printk("     mode : [port] [0~6](#port) [queue(option)] ([0~7](#queue)) [0|1](disabled|enabled) [thres0-min] [thres0-max] [thres1-min] [thres1-max] [thres2-min] [thres2-max]\n");
	printk("     dei0_dp : [0~2]\n");
	printk("     dei1_dp : [0~2]\n");
	printk("     dei_outer : [in|out]\n");
	printk("     dscp_dp : [0~63] [0~2(dp)]\n");
	printk("     swred_sel : [dscp|dei]\n");

	
	return len;
}


#if defined(CONFIG_RTL_HWNAT_TESTMODEL)
extern int directIxia;
extern unsigned int bandwidth; //unit kbps
extern int pakcet_size; //safe range 64-1400
static int32 directIxia_read(struct seq_file *s, void *v)
{
	if(directIxia==1)
		printk("directIxia:enable  bandwidth:%ukbps  packet _size=%d  PPS=%d\n",bandwidth,pakcet_size,bandwidth/8*1000/pakcet_size);
	else
		printk("directIxia:disable\n");

	return 0;
}


static int32 directIxia_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	char		*tokptr,*strptr;


	if (buff && !copy_from_user(tmpbuf, buff, len)) 
	{
		tmpbuf[len] = '\0';
		strptr=tmpbuf;

		tokptr = strsep(&strptr," ");
		directIxia=simple_strtol(tokptr, NULL, 0);
		tokptr = strsep(&strptr," ");
		bandwidth=simple_strtol(tokptr, NULL, 0);
		tokptr = strsep(&strptr," ");
		pakcet_size=simple_strtol(tokptr, NULL, 0);

		if(directIxia==1)
			directIxia_init();

		return len;
	}
	
	return len;
}
#endif


#endif


#if defined(CONFIG_RTL_8367B)
static int32 rtl8367b_proc_mibCounter_read( struct seq_file* s, void* v )
{
	int len=0;
	show_rtl8367b_PortStat(0);
	show_rtl8367b_PortStat(1);
	show_rtl8367b_PortStat(2);
	show_rtl8367b_PortStat(3);
	show_rtl8367b_PortStat(4);
	show_rtl8367b_PortStat(6);//cpu port
	
	return len;
}

static int32 rtl8367b_proc_mibCounter_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	reset_rtl8367b_PortStat();
	return len;
}

int rtl8367b_proc_mibCounter_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtl8367b_proc_mibCounter_read, NULL));
}

static ssize_t rtl8367b_proc_mibCounter_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtl8367b_proc_mibCounter_write(file, userbuf,count, off);
}

struct file_operations rtl8367b_mibCounter_proc_fops= {
        .open           = rtl8367b_proc_mibCounter_single_open,
        .write		    = rtl8367b_proc_mibCounter_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};


static int32 rtl8367b_proc_reg_read( struct seq_file* s, void* v )
{
	return PROC_READ_RETURN_VALUE;
}

static int32 rtl8367b_proc_reg_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char		tmpbuf[64];
	uint32		regId, regData;
	char		*strptr, *cmd_addr;
	char		*tokptr;

	if (buff && !copy_from_user(tmpbuf, buff, len)) {
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
	
		if (!memcmp(cmd_addr, "read", 4))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);
			
			RL6000_read(regId, &regData);
			printk("rtl8367b read REG0x%x: 0x%04X\n", regId, regData);
		}
		else if (!memcmp(cmd_addr, "write", 5))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regId=simple_strtol(tokptr, NULL, 0);

			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			regData=simple_strtol(tokptr, NULL, 0);
		
			RL6000_write(regId, regData&0xffff);
			printk("rtl8367b write REG0x%x: 0x%04X\n", regId, regData);
			RL6000_read(regId, &regData);
			printk("rtl8367b read REG0x%x: 0x%04X\n", regId, regData);
		}
	}
	else
	{
errout:
		printk("error input!\n");
	}

	return len;
}

int rtl8367b_proc_reg_single_open(struct inode *inode, struct file *file)
{
        return(single_open(file, rtl8367b_proc_reg_read, NULL));
}

static ssize_t rtl8367b_proc_reg_single_write(struct file * file, const char __user * userbuf,
		     size_t count, loff_t * off)
{
	    return rtl8367b_proc_reg_write(file, userbuf,count, off);
}
struct file_operations rtl8367b_reg_proc_fops= {
        .open           = rtl8367b_proc_reg_single_open,
        .write		    = rtl8367b_proc_reg_single_write,
        .read           = seq_read,
        .llseek         = seq_lseek,
        .release        = single_release,
};
#endif

#ifdef CONFIG_SWCORE_DEBUG_PROC
struct swcore_stats_s swcore_stats;

static int stats_read(struct seq_file* s, void* v) {		
	seq_printf(s, "      rx_rbf: %8u\n", swcore_stats.rx_rbf);
	seq_printf(s, " rx_buf_fail: %8u\n", swcore_stats.rx_buf_fail);
	seq_printf(s, "rx_csum_fail: %8u\n", swcore_stats.rx_csum_fail);
	
	seq_printf(s, "rx_skb_queue: %8u\n", get_buf_in_rx_skb_queue());
	seq_printf(s, "poll_buf_cnt: %8u\n", get_buf_in_poll());
		
	return 0;
}

static int stats_single_open(struct inode *inode, struct file *file)
{
    return(single_open(file, stats_read, NULL));
}

static struct file_operations stats_proc_fops= {
    .open           = stats_single_open,        
    .read           = seq_read,
    .llseek         = seq_lseek,
    .release        = single_release,
};
#endif 

#if defined(CONFIG_RTL8685) || defined (CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
static int mark2prio_read(struct seq_file* s, void* v)
{
	int i;
	struct qos_mark2prio_s qos;
	
	sw_qos_mark2prio_get_enable(&i);	
	seq_printf(s, "%s\n", (i ? "enabled" : "disabled"));
	for (i=0; i<4; i++) {
		if (sw_qos_get_mark2prio(i, &qos))
			break;
		if (!qos.en)
			continue;			
		seq_printf(s, "%d  %08x/%08x -> %d\n", i, qos.mark, qos.mask, qos.prio);
	}
	
	return 0;
}

static int32 mark2prio_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char input[32];
	int i, prio;
	u32 mark, mask;
	extern void rtl865x_mask2prio_hack(int enable);

	if (copy_from_user(input, buff, sizeof(input)))
		return -EFAULT;
		
	if (!strncmp(input, "enable", 6)) {
		sw_qos_mark2prio_set_enable(1);
	} else if (!strncmp(input, "disable", 7)) {
		sw_qos_mark2prio_set_enable(0);
	} else if (3 == sscanf(input, "add 0x%x 0x%x %d", &mark,&mask,&prio)) {
		sw_qos_add_mark2prio(mark,mask,prio);
	} else if (1 == sscanf(input, "del %d", &i)) {
		sw_qos_del_mark2prio(i);
	} else 
		return -EINVAL;	

	return len;
}

//extern struct proc_dir_entry proc_root;
static int mark2prio_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, mark2prio_read, NULL));
}

static ssize_t mark2prio_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return mark2prio_write(file, userbuf,count, off);
}

static struct file_operations mark2prio_proc_fops = {
	.open           = mark2prio_single_open,
	.write          = mark2prio_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#endif

/*hwCounter proc, display asicCounter in columns port by port */
static void hwCounter_get_tx_bytes(int port, uint64 *bytes) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*bytes = rtl865xC_returnAsicCounter64( OFFSET_IFOUTOCTETS_P0 + addrOffset_fromP0 );
}

static void hwCounter_get_rx_bytes(int port, uint64 *bytes) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*bytes = rtl865xC_returnAsicCounter64( OFFSET_IFINOCTETS_P0 + addrOffset_fromP0 );
}

static void hwCounter_get_tx_pkts_info(int port, uint32 *total, uint32 *ucast, uint32 *mcast, uint32 *bcast) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*ucast = rtl8651_returnAsicCounter( OFFSET_IFOUTUCASTPKTS_P0 + addrOffset_fromP0 );
	*mcast = rtl8651_returnAsicCounter( OFFSET_IFOUTMULTICASTPKTS_P0 + addrOffset_fromP0 );
	*bcast = rtl8651_returnAsicCounter( OFFSET_IFOUTBROADCASTPKTS_P0 + addrOffset_fromP0 );
	*total = *ucast + *mcast + *bcast;
}

static void hwCounter_get_tx_stats_info(int port, uint32 *deferred, uint32 *colln, uint32 *lcolln, uint32 *scolln, uint32 *mcolln, uint32 *pause) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*deferred = rtl8651_returnAsicCounter( OFFSET_DOT3STATSDEFERREDTRANSMISSIONS_P0 + addrOffset_fromP0 );
	*colln = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSCOLLISIONS_P0 + addrOffset_fromP0 );
	*lcolln = rtl8651_returnAsicCounter( OFFSET_DOT3STATSLATECOLLISIONS_P0 + addrOffset_fromP0 );
	*scolln = rtl8651_returnAsicCounter( OFFSET_DOT3STATSSINGLECOLLISIONFRAMES_P0 + addrOffset_fromP0 );
	*mcolln = rtl8651_returnAsicCounter( OFFSET_DOT3STATSMULTIPLECOLLISIONFRAMES_P0 + addrOffset_fromP0 );
	*pause = rtl8651_returnAsicCounter( OFFSET_DOT3OUTPAUSEFRAMES_P0 + addrOffset_fromP0 );
}

static void hwCounter_get_rx_pkts_info(int port, uint32 *total, uint32 *ucast, uint32 *mcast, uint32 *bcast) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*ucast = rtl8651_returnAsicCounter( OFFSET_IFINUCASTPKTS_P0 + addrOffset_fromP0 );
	*mcast = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSMULTICASTPKTS_P0 + addrOffset_fromP0 );
	*bcast = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSBROADCASTPKTS_P0 + addrOffset_fromP0 );
	*total = *ucast + *mcast + *bcast;
}

static void hwCounter_get_rx_err_info(int port, uint32 *port_discards, uint32 *drop_event, uint32 *crc, uint32 *frag, uint32 *jabber) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*port_discards = rtl8651_returnAsicCounter( OFFSET_DOT1DTPPORTINDISCARDS_P0 + addrOffset_fromP0 );
	*drop_event = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSDROPEVENTS_P0 + addrOffset_fromP0 );
	*crc = rtl8651_returnAsicCounter( OFFSET_DOT3STATSFCSERRORS_P0 + addrOffset_fromP0 );
	*frag = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSFRAGMEMTS_P0 + addrOffset_fromP0 );
	*jabber = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSJABBERS_P0 + addrOffset_fromP0 );
}

static void hwCounter_get_rx_pkts_info_details(
	int port, uint32 *less64, uint32 *pkt64, uint32 *pkt127, 
	uint32 *pkt255, uint32 *pkt511, uint32 *pkt1023, uint32 *pkt1518, uint32 *over1518) 
{
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*less64 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSUNDERSIZEPKTS_P0 + addrOffset_fromP0 );
	*pkt64 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS64OCTETS_P0 + addrOffset_fromP0 );
	*pkt127 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS65TO127OCTETS_P0 + addrOffset_fromP0 );
	*pkt255 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS128TO255OCTETS_P0 + addrOffset_fromP0 );
	*pkt511 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS256TO511OCTETS_P0 + addrOffset_fromP0 );
	*pkt1023 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS512TO1023OCTETS_P0 + addrOffset_fromP0 );
	*pkt1518 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSPKTS1024TO1518OCTETS_P0 + addrOffset_fromP0 );
	*over1518 = rtl8651_returnAsicCounter( OFFSET_ETHERSTATSOVERSIZEPKTS_P0 + addrOffset_fromP0 );
}

static void hwCounter_get_rx_ctrl_info(int port, uint32 *unknown, uint32 *pause) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*unknown = rtl8651_returnAsicCounter( OFFSET_DOT3CONTROLINUNKNOWNOPCODES_P0 + addrOffset_fromP0 );
	*pause = rtl8651_returnAsicCounter( OFFSET_DOT3INPAUSEFRAMES_P0 + addrOffset_fromP0 );
}

#if defined(CONFIG_RTL_8685S_HWNAT)	
static void hwCounter_get_extra_info(int port, uint32 *in_rxdv_cnt, uint32 *qmdiscard_cnt) {
	uint32 addrOffset_fromP0;

	addrOffset_fromP0 = port * MIB_ADDROFFSETBYPORT;

	*in_rxdv_cnt = rtl8651_returnAsicCounter( OFFSET_INRXDVCNT_P0 + addrOffset_fromP0 );
	*qmdiscard_cnt = rtl8651_returnAsicCounter( OFFSET_QMDISCARDCNT_P0 + addrOffset_fromP0 );
}
#endif

#define HW_COUNTER_VERSION		"1.1.0"
#define HW_COUNTER_RELEASE_DATE		"2018-07-10"
#define PORT_CNT 7
#define OUTPUT_HWCOUNTER_INFO(title, entry); 	seq_printf(f, "\n%-15s", title);\
						for(port = 0; port < PORT_CNT; port++) {\
							if ((1 << port) & mask) {\
								seq_printf(f, "%-15u", entry[port]);\
							}\
						}

#define OUTPUT_HWCOUNTER_INFO_BYTE(title, entry); 	seq_printf(f, "\n%-15s", title);\
							for(port = 0; port < PORT_CNT; port++) {\
								if ((1 << port) & mask) {\
									seq_printf(f, "%-15llu", entry[port]);\
								}\
							}											
											
unsigned int show_mask = 0x7f;
static void print_hardware_counter(struct seq_file *f, unsigned int mask) {
	extern int32 rtl8651_returnAsicCounter(uint32 offset);
	extern uint64 rtl865xC_returnAsicCounter64(uint32 offset);

	uint64 tx_bytes[PORT_CNT], rx_bytes[PORT_CNT];
	uint32 tx_pkts[PORT_CNT], tx_ucast[PORT_CNT], tx_mcast[PORT_CNT], tx_bcast[PORT_CNT];
	uint32 tx_deferred[PORT_CNT], tx_colln[PORT_CNT], tx_lcolln[PORT_CNT], tx_scolln[PORT_CNT], tx_mcolln[PORT_CNT], tx_pause[PORT_CNT];
	uint32 rx_pkts[PORT_CNT], rx_ucast[PORT_CNT], rx_mcast[PORT_CNT], rx_bcast[PORT_CNT]; 
	uint32 rx_port_discards[PORT_CNT], rx_drop_event[PORT_CNT], rx_crc[PORT_CNT], rx_frags[PORT_CNT], rx_jabber[PORT_CNT];
	uint32 rx_64[PORT_CNT], rx_127[PORT_CNT], rx_255[PORT_CNT], rx_511[PORT_CNT], rx_1023[PORT_CNT], rx_1518[PORT_CNT];
	uint32 rx_less64[PORT_CNT], rx_over1518[PORT_CNT];
	uint32 rx_ctrl_unkwn[PORT_CNT], rx_pause[PORT_CNT];
#if defined(CONFIG_RTL_8685S_HWNAT)		
	uint32 in_rxdv[PORT_CNT], qmdiscard[PORT_CNT];
#endif	
	int port;

	//get asic counter info and print out port title
	seq_printf(f, "%-15s", " ");
	for(port = 0; port < PORT_CNT; port++) {
		hwCounter_get_tx_bytes(port, &tx_bytes[port]);
		hwCounter_get_rx_bytes(port, &rx_bytes[port]);
		hwCounter_get_tx_pkts_info(port, &tx_pkts[port], &tx_ucast[port], &tx_mcast[port], &tx_bcast[port]);
		hwCounter_get_tx_stats_info(port, &tx_deferred[port], &tx_colln[port], &tx_lcolln[port], 
								&tx_scolln[port], &tx_mcolln[port], &tx_pause[port]);
								
		hwCounter_get_rx_pkts_info(port, &rx_pkts[port], &rx_ucast[port], &rx_mcast[port], &rx_bcast[port]);
		hwCounter_get_rx_err_info(port, &rx_port_discards[port], &rx_drop_event[port], &rx_crc[port], &rx_frags[port], &rx_jabber[port]);
		hwCounter_get_rx_pkts_info_details(port, &rx_less64[port], &rx_64[port], &rx_127[port], &rx_255[port], 
										&rx_511[port], &rx_1023[port], &rx_1518[port], &rx_over1518[port]);
		hwCounter_get_rx_ctrl_info(port, &rx_ctrl_unkwn[port], &rx_pause[port]);
		if((rx_bytes[port] + tx_bytes[port]) == 0)
		{
			mask &= ~(1<<port);
			
		}
#if defined(CONFIG_RTL_8685S_HWNAT)		
		hwCounter_get_extra_info(port, &in_rxdv[port], &qmdiscard[port]);
#endif		
		if ((1 << port) & mask) {
			seq_printf(f, "%s%-10d", "Port ", port);
		}
	}

	seq_printf(f, "\n----------");
	for(port = 0; port < PORT_CNT; port++) {
		if ((1 << port) & mask) {
			seq_printf(f, "---------------");
		}
	}	
	
	//Total
	OUTPUT_HWCOUNTER_INFO("TxPkts", tx_pkts);  
	OUTPUT_HWCOUNTER_INFO_BYTE("TxBytes", tx_bytes);
	OUTPUT_HWCOUNTER_INFO("RxPkts", rx_pkts);
	OUTPUT_HWCOUNTER_INFO_BYTE("RxBytes", rx_bytes);
	
	//Details
	seq_printf(f, "\n");
	OUTPUT_HWCOUNTER_INFO("TxUcast", tx_ucast);
	OUTPUT_HWCOUNTER_INFO("TxMcast", tx_mcast);
	OUTPUT_HWCOUNTER_INFO("TxBcast", tx_bcast);
	OUTPUT_HWCOUNTER_INFO("TxDeferred", tx_deferred);
	OUTPUT_HWCOUNTER_INFO("TxColln", tx_colln);
	OUTPUT_HWCOUNTER_INFO("TxLateColln", tx_lcolln);
	OUTPUT_HWCOUNTER_INFO("TxSingleColln", tx_scolln);
	OUTPUT_HWCOUNTER_INFO("TxMultiColln", tx_mcolln);
	OUTPUT_HWCOUNTER_INFO("TxPause", tx_pause);
	seq_printf(f, "\n");
	OUTPUT_HWCOUNTER_INFO("RxUcast", rx_ucast);
	OUTPUT_HWCOUNTER_INFO("RxMcast", rx_mcast);
	OUTPUT_HWCOUNTER_INFO("RxBcast", rx_bcast);
	OUTPUT_HWCOUNTER_INFO("RxPortDisacrds", rx_port_discards);
	OUTPUT_HWCOUNTER_INFO("RxDropEvent", rx_drop_event);
	OUTPUT_HWCOUNTER_INFO("RxCRC", rx_crc);
	OUTPUT_HWCOUNTER_INFO("RxFrag", rx_frags);
	OUTPUT_HWCOUNTER_INFO("RxJabber", rx_jabber);
	OUTPUT_HWCOUNTER_INFO("RxCtrlUnkwn", rx_ctrl_unkwn);
	OUTPUT_HWCOUNTER_INFO("RxPause", rx_pause);
	OUTPUT_HWCOUNTER_INFO("Rx < 64", rx_less64);
	OUTPUT_HWCOUNTER_INFO("Rx = 64", rx_64);
	OUTPUT_HWCOUNTER_INFO("Rx 65-127", rx_127);
	OUTPUT_HWCOUNTER_INFO("Rx 128-255", rx_255);
	OUTPUT_HWCOUNTER_INFO("Rx 255-511", rx_511);
	OUTPUT_HWCOUNTER_INFO("Rx 512-1023", rx_1023);
	OUTPUT_HWCOUNTER_INFO("Rx 1024-1518", rx_1518);
	OUTPUT_HWCOUNTER_INFO("Rx > 1518", rx_over1518);

	//Extra Info.
#if defined(CONFIG_RTL_8685S_HWNAT)	
	OUTPUT_HWCOUNTER_INFO("In Rxdv", in_rxdv);
	OUTPUT_HWCOUNTER_INFO("QMDiscard", qmdiscard);
#endif
	seq_printf(f, "\n");
}

static int hwCounter_proc_read(struct seq_file *f, void *data) {

	print_hardware_counter(f, show_mask);
	return 0;
}

int hwCounter_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count+1];
	char *strptr;
	char *cmdptr;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if (cmdptr==NULL)
	{
		goto errout;
	}

	/*parse command*/
	if (strncmp(cmdptr, "clear",5) == 0) {
		rtl8651_clearAsicCounter();
	}
	else if (strncmp(cmdptr, "version",7) == 0) {
		printk("\nhwCounter proc version %s (%s)\n", HW_COUNTER_VERSION, HW_COUNTER_RELEASE_DATE);
		printk("Display AsicCounter in Columns Port by Port\n");
	} 
	else if (strncmp(cmdptr, "mask",4) == 0) {
		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
			goto errout;

		show_mask = simple_strtol(cmdptr, NULL, 0);
		printk("show mask: 0x%x\n", show_mask);
	} 
	else goto errout;

	return count;

errout:
	printk("Invalid args!\n\n");
	printk("hwCounter proc v%s (%s)\n", HW_COUNTER_VERSION, HW_COUNTER_RELEASE_DATE);
	printk("Usage:\n");
	printk("echo clear > hwCounter: reset hardware counter\n");
	printk("echo mask [VALUE] > hwCounter: show hardware counter of ports under the mask\n");
	return count;
}	


static int read_proc_open_hwCounter(struct inode *inode, struct file *file) {
	return(single_open(file, hwCounter_proc_read, NULL));
}

static ssize_t write_proc_hwCounter(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return hwCounter_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_hwCounter = {
	.open     = read_proc_open_hwCounter,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_hwCounter,
};
/*end of hwCounter proc*/

#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
/* HWNAT QoS */
static int nSPQueue, nWRRQueue, defaultQueue, ceil[8],ratio[8];
extern int IPQos_Mode;
extern int IPQos_SP_Num;
extern int IPQos_WFQ_Num;
extern int IPQos_Ceil[];
extern int IPQos_Rate[];
extern int IPQos_Default_Queue;

static int qosEnable_read( struct seq_file* s, void* v )
        {
	char qosMode[20];
	switch(IPQos_Mode)
                {
		case IPQos_Disable:
			strcpy(qosMode,"Disabled");
			break;
		case IPQos_SP:
			strcpy(qosMode,"SP");
			break;
		case IPQos_WRR:
			strcpy(qosMode,"WFQ");
			break;
		case IPQos_SP_WRR:
			strcpy(qosMode,"SP/WFQ Mixed");
			break;
		default:
			strcpy(qosMode,"Undefined");
                        break;

}
	seq_printf(s, "[Mode:%s] [SP:%d] [WRR:%d] [default:%d] ceil:(%d,%d,%d,%d) ratio(%d,%d,%d,%d) \n",
		qosMode,IPQos_SP_Num,IPQos_WFQ_Num,IPQos_Default_Queue,
		IPQos_Ceil[0],IPQos_Ceil[1],IPQos_Ceil[2],IPQos_Ceil[3],
		IPQos_Rate[0],IPQos_Rate[1],IPQos_Rate[2],IPQos_Rate[3]);
	return PROC_READ_RETURN_VALUE;
}

static int32 qosEnable_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char            tmpbuf[512];
	char            *strptr;
	char            *tokptr;
	int 		i;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
	        tmpbuf[len] = '\0';

	        strptr=tmpbuf;

		tokptr = strsep(&strptr," ");
	        if (tokptr==NULL)
        	{
	                goto errout;
        	}
		if(!strncmp(tokptr,"help",4) || !strncmp(tokptr,"?",1))
        	{
			goto usage;
        	}
		else
		{
			int totalWeight = 0;

		        nSPQueue = simple_strtol(tokptr,NULL,0);
			tokptr = strsep(&strptr," ");
			if(tokptr == NULL && nSPQueue == 0)
			{
				rtl8676_IPQos_Disable();
				return len;
			}

		        nWRRQueue = simple_strtol(tokptr,NULL,0);

			if((nSPQueue+nWRRQueue) == 0)
			{
				rtl8676_IPQos_Disable();
				return len;
			}
			if(nSPQueue > 6 || nSPQueue < 0)
					goto errout;
			if(nWRRQueue > 6 || nWRRQueue < 0)
				goto errout;

			tokptr = strsep(&strptr," ");
			if(tokptr == NULL)
				goto errout;

		        defaultQueue = simple_strtol(tokptr,NULL,0);

			if(defaultQueue < 0 || defaultQueue > 6)
				goto errout;

			ceil[0] = ceil[1] = ceil[2] = ceil[3] = 0;
			ceil[4] = ceil[5] = ceil[6] = ceil[7] = 0;
			if(nWRRQueue > 0)
			{
				for(i=0;i<nWRRQueue;i++)
				{
					tokptr = strsep(&strptr," ");
					if(tokptr == NULL)
						goto errout;
		        		ceil[i] = simple_strtol(tokptr,NULL,0);
				}
	
				for(i=0;i<nWRRQueue;i++)
				{
					tokptr = strsep(&strptr," ");
					if(tokptr == NULL)
						goto errout;
		        		ratio[i] = simple_strtol(tokptr,NULL,0);
				}
			}

			for(i=0;i<nWRRQueue;i++)
				totalWeight += ceil[i];

			if(totalWeight==0)
				rtl8676_IPQos_Enable(nSPQueue, nWRRQueue, NULL, ratio, defaultQueue);
			else
				rtl8676_IPQos_Enable(nSPQueue, nWRRQueue, ceil, ratio, defaultQueue);
		}
	}
	else
	{
errout:
        	printk("[error input]\n");
usage:
		printk("Usage:\n");
		printk("  Enable IPQoS:\n");
		printk("    echo <#sp_queue> <#wrr_queue> <default_sw_qid> <ceil_1> ... <ceil_6> <ratio1> ... <ratio_6> > /proc/rtl865x/qosEnable\n");
		printk("    where : 1. #sp_queue + #wrr_queue must less or equal than 6.\n");
		printk("               #sp_queue is Strict priority queue number;\n");
		printk("               #wrr_queue is Weight Fair Queue priority queue number;\n");
		printk("            2. default_sw_qid is the default egress queue while packet doest not have any priority assignment.\n");
		printk("               qid 0 is the hightest priorityqueue and qid (#sp_queue+#wrr_queue) is the lowest priority queue id.\n");
		printk("            3. ceil_n is the egress queue bandwidth. 0 means no rate limit.\n");
		printk("               (Only need to configure when #wrr_queue != 0)\n");
		printk("            4. ratio_n is the ratio for WRR queue scheduling.\n");
		printk("               (Only need to configure when #wrr_queue != 0)\n");
		printk("  Disable IPQoS:\n");
		printk("    echo 0 > /proc/rtl865x/qosEnable \n");
	}

	return len;
}


static int qosEnable_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, qosEnable_read, NULL));
}

static ssize_t qosEnable_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return qosEnable_write(file, userbuf, count, off);
}

static struct file_operations qosEnable_proc_fops = {
	.open           = qosEnable_single_open,
	.write          = qosEnable_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

//QoS Rule
extern int RTL_1P_REMARK_ENABLE;
extern int RTL_DSCP_REMARK_ENABLE;
static int32 qosRule_write( struct file *filp, const char *buff,unsigned long len, void *data )
{
	char tmpbuf[512];
	char *strptr;
	char *tokptr;
	int qid,dot1pRmk,dscpRmk,vid,rule_index;
	rtl867x_hwnat_qos_rule_t rule;

	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
	        tmpbuf[len] = '\0';

	        strptr=tmpbuf;

		tokptr = strsep(&strptr," ");
	        if (tokptr==NULL)
        	{
	                goto errout;
        	}
		if(!strncmp(tokptr,"help",4) || !strncmp(tokptr,"?",1))
        	{
			goto usage;
        	}
		else if(!strncmp(tokptr,"clear",5))
		{
			rtl8676_IPQos_CleanRule();
			return len;
		}
		else if(!strncmp(tokptr,"landev",6))
		{
			memset(&rule,0,sizeof(rule));
			rule.rule_type = RTL867x_IPQos_Format_srcPort;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				strcpy(rule.match_field.PHY._lan_netifname,tokptr);
			else
				goto errout;

			goto qos_common;
		}
		else if(!strncmp(tokptr,"ethernet",8))
		{
			memset(&rule,0,sizeof(rule));
			rule.rule_type = RTL867x_IPQos_Format_Ethernet;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				strToMac(&rule.match_field.L2._srcMac.octet[0],tokptr);
			else
				goto errout;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				strToMac(&rule.match_field.L2._srcMacMask.octet[0],tokptr);
			else
				goto errout;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				strToMac(&rule.match_field.L2._dstMac.octet[0],tokptr);
			else
				goto errout;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				strToMac(&rule.match_field.L2._dstMacMask.octet[0],tokptr);
			else
				goto errout;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				rule.match_field.L2._ethType = simple_strtol(tokptr,NULL,0);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rule.match_field.L2._ethTypeMask = simple_strtol(tokptr,NULL,0);
			else
				goto errout;

			goto qos_common;
		}
		else if(!strncmp(tokptr,"8021p",5))
		{
			memset(&rule,0,sizeof(rule));
			rule.rule_type = RTL867x_IPQos_Format_8021p;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				rule.match_field.L2._8021p = simple_strtol(tokptr,NULL,0);
			else
				goto errout;
			goto qos_common;
		}
		else if(!strncmp(tokptr,"ipRange",7)  || !strncmp(tokptr,"tcpRange",8) || !strncmp(tokptr,"udpRange",8))
		{
			int ipType=0;
			memset(&rule,0,sizeof(rule));
			if(!strncmp(tokptr,"ipRange",7))
			{
				ipType = 1;
				rule.rule_type = RTL867x_IPQos_Format_IP_Range;
			}
			else if(!strncmp(tokptr,"tcpRange",8))
				rule.rule_type = RTL867x_IPQos_Format_TCP_Range;
			else if(!strncmp(tokptr,"udpRange",8))
				rule.rule_type = RTL867x_IPQos_Format_UDP_Range;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.range._sip_start);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.range._sip_end);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.range._dip_start);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.range._dip_end);
			else
				goto errout;
	
			if(ipType)
				goto ip_common;
			else
				goto l4_common;
		}
		else if(!strncmp(tokptr,"ip",2) || !strncmp(tokptr,"tcp",3) || !strncmp(tokptr,"udp",3))
		{
			int ipType = 0;
			memset(&rule,0,sizeof(rule));
			if(!strncmp(tokptr,"ip",2))
			{
				ipType = 1;
				rule.rule_type = RTL867x_IPQos_Format_IP;
			}
			else if(!strncmp(tokptr,"tcp",3))
				rule.rule_type = RTL867x_IPQos_Format_TCP;
			else if(!strncmp(tokptr,"udp",3))
				rule.rule_type = RTL867x_IPQos_Format_UDP;

			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.mask._sip);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.mask._sipMask);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.mask._dip);
			else
				goto errout;
			tokptr = strsep(&strptr," ");
			if(tokptr)
				rtl_net_aton(tokptr,&rule.match_field.L3.ip.mask._dipMask);
			else
				goto errout;

			if(ipType)	
				goto ip_common;
			else
				goto l4_common;
		}
		else
		{
			goto errout;
		}
ip_common:
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L3._tos = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L3._tosMask = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L3._ipProto = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L3._ipProtoMask = simple_strtol(tokptr,NULL,0);
		else
			goto errout;

		goto qos_common;

l4_common:
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L4._sport_start = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L4._sport_end = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L4._dport_start = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
			rule.match_field.L4._dport_end = simple_strtol(tokptr,NULL,0);
		else
			goto errout;

		goto qos_common;

qos_common:
		tokptr = strsep(&strptr," ");
		if(tokptr)
		       	qid = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
		       	vid = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
		       	dot1pRmk = simple_strtol(tokptr,NULL,0);
		else
			goto errout;
		tokptr = strsep(&strptr," ");
		if(tokptr)
		       	dscpRmk = simple_strtol(tokptr,NULL,0);
		else
			goto errout;

		if(rtl8676_IPQos_AddRule(&rule,qid,vid,dot1pRmk,dscpRmk,&rule_index)==0)
			rtl865x_qosPriorityMappingGet(qid,dot1pRmk,dscpRmk);

		if(dot1pRmk>0 && dot1pRmk<8)
			RTL_1P_REMARK_ENABLE=1;
		if(dscpRmk>0 && dscpRmk<64)
			RTL_DSCP_REMARK_ENABLE=1;
		rtl865x_Qos_SetRemarking(RTL_1P_REMARK_ENABLE,RTL_DSCP_REMARK_ENABLE);
		return len;
	}
	else
	{
errout:
        	printk("[error input]\n");
usage:
		printk("Usage:\n");
		printk("Clear all IPQoS Rules:\n");
		printk("  echo clear > /proc/rtl865x/qosRule\n");
		printk("Add IPQoS Rule:\n");
		printk(" [LAN Device]");
		printk(" -- Classify traffic according to LAN device\n");
		printk("  echo landev <device_name> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk(" [Ethernet]");
		printk(" -- Classify traffic according to Ethernet type\n");
		printk("  echo ethernet <smac> <smac_mask> <dmac> <dmac_mask> <etype> <etype_mask> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk(" [802.1p]");
		printk(" -- Classify traffic according to VLAN tag 802.1p value\n");
		printk("  echo 8021p <1p> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk(" [IP/IP Range]");
		printk(" -- Classify traffic according to IP/IP Range/TOS/Protocol\n");
		printk("  echo ip <sip> <sip_mask> <dip> <dip_mask> <tos> <tos_mask> <proto> <proto_mask> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk("  echo ipRange <sip_lb> <sip_ub> <dip_lb> <dip_ub> <tos> <tos_mask> <proto> <proto_mask> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk(" [TCP/TCP Range]");
		printk(" -- Classify traffic according to IP/IP Range/TCP port range\n");
		printk("  echo tcp <sip> <sip_mask> <dip> <dip_mask> <sport_lb> <sport_ub> <dport_lb> <dport_ub> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk("  echo tcpRange <sip_lb> <sip_ub> <dip_lb> <dip_ub> <sport_lb> <sport_ub> <dport_lb> <dport_ub> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk(" [UDP/UDP Range]");
		printk(" -- Classify traffic according to IP/IP Range/UDP port range\n");
		printk("  echo udp <sip> <sip_mask> <dip> <dip_mask> <sport_lb> <sport_ub> <dport_lb> <dport_ub> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk("  echo udpRange <sip_lb> <sip_ub> <dip_lb> <dip_ub> <sport_lb> <sport_ub> <dport_lb> <dport_ub> <qid> <vid> <1pRmk> <dscpRmk> > /proc/rtl865x/qosRule\n");
		printk("\n where <qid> denote the egress priroty queue id.\n");
		printk("       <vid> denote the egress vlan id. -1 means do not change packet vlan id.\n");
		printk("       <1pRmk> denote the egress 802.1p remarking value. -1 means do not remark 1p.\n");
		printk("       <dscpRmk> denote the egress DSCP remarking value. -1 means do not remark DSCP.\n");
		printk("       <device_name> denote the ingress net device name. e.g., eth0.2\n");
		printk("       <smac> <smac_mask> denote the packet source mac address and source mac address care bits mask.\n");
		printk("       <dmac> <dmac_mask> denote the packet destination mac address and destination mac address care bits mask.\n");
		printk("       please input mac address in two hexadecimal digits separated by colons (:)- xx:xx:xx:xx:xx:xx.\n");
		printk("       <etype> <etype_ mask> denote the packet ether type and ether type care bits mask.\n");
		printk("       <1p> denote the ingress packet 802.1p value.\n");
		printk("       <sip> <sip_mask> denote the packet's source ip address and source ip address care bits mask.\n");
		printk("       <dip> <dip_mask> denote the packet's destination ip address and destination ip address care bits mask.\n");
		printk("       <tos> <tos_mask> denote the packet's ip header TOS and ip header TOS care bits mask.\n");
		printk("       <proto> <proto_mask> denote the packet's ip header proto and ip header proto care bits mask.\n");
		printk("       <sip_lb> <sip_ub> denote the source ip lower bound and the source ip upper bound respectively.\n");
		printk("       <dip_lb> <dip_ub> denote the destination ip lower bound the and destination ip upper bound respectively.\n");
		printk("       <sport_lb> <sport_ub> denote the TCP/UDP source port lower bound and the source port upper bound respectively.\n");
		printk("       <dip_lb> <dip_ub> denote the TCP/UDP destination port lower bound and the destination port upper bound respectively.\n");
	}

	return len;
}

static ssize_t qosRule_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return qosRule_write(file, userbuf, count, off);
}

static struct file_operations qosRule_proc_fops = {
	.open           = qosRule_single_open,
	.write          = qosRule_single_write,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};
/* end of HWNAT QoS */
#endif

/*start of hwNatStats proc*/
int RTL_HWSTATS_RSNC[4][4096];
int RTL_HWSTATS_TXPKTS_OVERFLOW[RTL8651_PORT_NUMBER];
int RTL_HWSTATS_RXPKTS_OVERFLOW[RTL8651_PORT_NUMBER];
int RTL_HWSTATS_TXPKTS[RTL8651_PORT_NUMBER];
int RTL_HWSTATS_RXPKTS[RTL8651_PORT_NUMBER];
int RTL_HWSTATS_CPU_TXPKTS_OVERFLOW = 0;
int RTL_HWSTATS_CPU_RXPKTS_OVERFLOW = 0;
int RTL_HWSTATS_CPU_TXPKTS = 0;
int RTL_HWSTATS_CPU_RXPKTS = 0;
//#include <linux/math64.h>
static void print_hwnat_stats(struct seq_file *f) 
{
	int i,j;
	unsigned int cnt,rxcnt,ratio;
	//Packet counts
	seq_printf(f, "\n%-15s ", "\n -- Packets Statistics -- ");
	rxcnt = 0;
	for(i=0;i<RTL8651_PORT_NUMBER;i++)
		rxcnt += (RTL_HWSTATS_RXPKTS[i] + 4194304*RTL_HWSTATS_RXPKTS_OVERFLOW[i]);
	seq_printf(f, "\n%-15s %d", "RxPkts", rxcnt);

	cnt = 0;
	for(i=0;i<RTL8651_PORT_NUMBER;i++)
		cnt += (RTL_HWSTATS_TXPKTS[i] + 4194304*RTL_HWSTATS_TXPKTS_OVERFLOW[i]);
	seq_printf(f, "\n%-15s %d", "TxPkts", cnt);

	cnt = (RTL_HWSTATS_CPU_TXPKTS + 4194304*RTL_HWSTATS_CPU_TXPKTS_OVERFLOW);
	seq_printf(f, "\n%-15s %d", "Trap to CPU", cnt);
	if(rxcnt==0)
	{
		ratio = 0;
	}
	else
	{
		//ratio = do_div(cnt,rxcnt);
		ratio = (cnt*100)/rxcnt;
	}
	seq_printf(f, "\n%-15s %d(%d\%%)", "", cnt,(unsigned int)ratio);

	//Reason
	seq_printf(f, "\n%-15s ", "\n -- Reason Statistics -- ");
	for(i=0;i<4;i++)
	{
		for(j=0;j<4096;j++)
		{
			if(RTL_HWSTATS_RSNC[i][j] == 0)
				continue;

			switch(i)
			{
				case 0:
					if(j==0x0)
						seq_printf(f, "\n[%04x]%-40s %d",1,"CPU direct Tx",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x10)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"more than 2 IPv4/IPv6 header",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x20)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"chksum error in tunnel(1st) IPv4 header",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x30)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"extension hdr or option in tunnel IP hdr",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x40)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"frag. in the tunneling IP header",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x50)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"IPv4 pkt with checksum error",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x60)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"pkt with extension header or option field",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x70)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"PPPoE ID unmatched",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x80)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"L4 checksum error",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xff0)==0x90)
						seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"fragment pkt",RTL_HWSTATS_RSNC[i][j]);
					else if((j&0xf00)==0x0)
					{
						if((j&0x8)==0x8)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"DMAC=GMAC but don't do L3 routing",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0x7)==0x1)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"DA is reserved MAC or disable L2 ",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0x7)==0x2)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"Realtek Protocol",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0x7)==0x3)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"PTP pkt",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0x7)==0x4)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"Trap to CPU by ACL ingress rule",RTL_HWSTATS_RSNC[i][j]);
					}
					else if((j&0xfe0)==0x800)
					{
						if(j&0x10)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"NAPT pkts but not L4 pkt",RTL_HWSTATS_RSNC[i][j]);
						else if(j&0x8)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"NAPTR pkts but not L4 pkt",RTL_HWSTATS_RSNC[i][j]);
						else if(j&0x4)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"Routing decision to CPU",RTL_HWSTATS_RSNC[i][j]);
						else if(j&0x2)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"IPv4/6 multicast trap to CPU",RTL_HWSTATS_RSNC[i][j]);
						else if(j&0x1)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"Pattern match trap to CPU",RTL_HWSTATS_RSNC[i][j]);
					}
					else if((j&0xfc0)==0xc00)
					{
						if((j&0x30)==0x20)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"L4 flow to CPU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0x30)==0x30)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"Trap to CPU by ACL egress ACL",RTL_HWSTATS_RSNC[i][j]);
					}
					else if((j&0xfc0)==0xc00)
					{
						if((j&0xf)==1)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"L3 process = to CPU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==2)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"TTL/hop limit = 1",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==3)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"ARP miss",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==4)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"pkt size is larger than MTU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==5)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"pkt size is larger than tunnel MTU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==6)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"IPM table lookup result is to CPU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==7)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"pkt size is larger than IP multicast MTU",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==8)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"IP/SPA unmatch",RTL_HWSTATS_RSNC[i][j]);
						else if((j&0xf)==9)
							seq_printf(f, "\n[%04x]%-40s %d",j&0xffff,"L2 to CPU or multicast to CPU",RTL_HWSTATS_RSNC[i][j]);
					}
					break;
				case 1:
					seq_printf(f, "\n[4%03x]%s#%-28d %d",j&0xffff,"Ingress ACL",j&0xff,RTL_HWSTATS_RSNC[i][j]);
					break;
				case 2:
					seq_printf(f, "\n[8%03x]%s#%-29d %d",j&0xffff,"Egress ACL",j&0xff,RTL_HWSTATS_RSNC[i][j]);
					break;
				case 3:
					if(j&0x100)
						seq_printf(f, "\n[c%03x]%-40s %d",j&0xffff,"IPv6 but version isn't 6",RTL_HWSTATS_RSNC[i][j]);
					else if(j&0x80)
						seq_printf(f, "\n[c%03x]%-40s %d",j&0xffff,"BC error/CRC error/RX error",RTL_HWSTATS_RSNC[i][j]);
					else if(j&0x3c)
						seq_printf(f, "\n[c%03x]%-40s%d %d",j&0xffff,"ipv4 length=",(j&0x3c)>>2,RTL_HWSTATS_RSNC[i][j]);
					else if(j&0x2)
						seq_printf(f, "\n[c%03x]%-40s %d",j&0xffff,"IPv4 but ver isn't 4 or hlen<5",RTL_HWSTATS_RSNC[i][j]);
					else if(j&0x1)
						seq_printf(f, "\n[c%03x]%-40s %d",j&0xffff,"VLAN CFI=1",RTL_HWSTATS_RSNC[i][j]);
					break;
			}
		}
	}
	seq_printf(f,"\n\n");
}

static int hwNatStats_proc_read(struct seq_file *f, void *data) {

	print_hwnat_stats(f);
	return 0;
}

int hwNatStats_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count+1];
	char *strptr;
	char *cmdptr;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if (cmdptr==NULL)
	{
		goto errout;
	}

	/*parse command*/
	if (strncmp(cmdptr, "help",4) == 0)
		goto help;	
	if (strncmp(cmdptr, "?",1) == 0)
		goto help;
	if (strncmp(cmdptr, "clear",5) == 0)
	{
		int i,j;
		for(i=0;i<4;i++)
		{
			for(j=0;j<4096;j++)
				RTL_HWSTATS_RSNC[i][j] = 0;
		}
		for(i=0;i<RTL8651_PORT_NUMBER;i++)
		{
			RTL_HWSTATS_TXPKTS_OVERFLOW[i] = 0;
			RTL_HWSTATS_RXPKTS_OVERFLOW[i] = 0;
			RTL_HWSTATS_TXPKTS[i] = 0;
			RTL_HWSTATS_RXPKTS[i] = 0;
		}
		RTL_HWSTATS_CPU_TXPKTS_OVERFLOW = 0;
		RTL_HWSTATS_CPU_RXPKTS_OVERFLOW = 0;
		RTL_HWSTATS_CPU_TXPKTS = 0;
		RTL_HWSTATS_CPU_RXPKTS = 0;
		rtl8651_clearAsicCounter();
	}

	return count;

errout:
	printk("Invalid args!\n\n");
help:
	printk("Usage:\n");
	printk("echo clear > hwNatStats: reset statistics \n");
	return count;
}

static int read_proc_open_hwNatStats(struct inode *inode, struct file *file) {
	return(single_open(file, hwNatStats_proc_read, NULL));
}

static ssize_t write_proc_hwNatStats(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return hwNatStats_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_hwNatStats = {
	.open     = read_proc_open_hwNatStats,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_hwNatStats,
};
/*end of hwNatStats proc*/

#if defined(CONFIG_RTL_8685S_HWNAT)

static int ext_storm_control_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, ext_storm_read, NULL));
}

static ssize_t ext_storm_control_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return ext_storm_write(file, userbuf, count, off);
}

static struct file_operations ext_storm_control_proc_fops = {
	.open			= ext_storm_control_single_open,
	.write			= ext_storm_control_single_write,
	.read			= seq_read,
	.llseek 		= seq_lseek,
	.release		= single_release,
};

static int swred_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, swred_read, NULL));
}

static ssize_t swred_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return swred_write(file, userbuf, count, off);
}

static struct file_operations swred_proc_fops = {
	.open			= swred_single_open,
	.write			= swred_single_write,
	.read			= seq_read,
	.llseek 		= seq_lseek,
	.release		= single_release,
};


#if defined(CONFIG_RTL_HWNAT_TESTMODEL)

static int directIxia_single_open(struct inode *inode, struct file *file)
{
	return(single_open(file, directIxia_read, NULL));
}

static ssize_t directIxia_single_write(struct file * file, const char __user * userbuf,
				size_t count, loff_t * off)
{
	return directIxia_write(file, userbuf, count, off);
}

static struct file_operations directIxia_proc_fops = {
	.open			= directIxia_single_open,
	.write			= directIxia_single_write,
	.read			= seq_read,
	.llseek 		= seq_lseek,
	.release		= single_release,
};

#endif //end defined(CONFIG_RTL_HWNAT_TESTMODEL)

#endif //end (CONFIG_RTL_8685S_RL6405_HWNAT)

int32 rtl865x_proc_debug_init(void)
{
	int32 retval = SUCCESS;
	struct proc_dir_entry *entry;
	if(rtl865x_proc_dir==NULL)
		rtl865x_proc_dir = proc_mkdir(RTL865X_PROC_DIR_NAME, NULL);

	if(rtl865x_proc_dir)
	{
		#if defined(CONFIG_RTL8685) || defined (CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
        entry = proc_create_data("mark2prio", 0, rtl865x_proc_dir, &mark2prio_proc_fops, NULL);
		if (!entry) {
				rtlglue_printf("can't create proc entry for mark2prio\n");
				retval = FAILED;
				goto out;
		}
		#endif 
		/*  dump_trap2CPU_hs  */
		{
			entry = proc_create_data("dump_trap2CPU_hs", 0, rtl865x_proc_dir, &fops_dump_trap2CPU_hs, NULL);
			if (!entry)	{
				rtlglue_printf("can't create proc entry for dump_trap2CPU_hs");
				retval = FAILED;
				goto out;
			}
		}
		/*  dump_trap2CPU_pkt  */
		{
            entry = proc_create_data("dump_trap2CPU_pkt", 0, rtl865x_proc_dir, &fops_dump_trap2CPU_pkt, NULL);
			if (!entry)	{
				rtlglue_printf("can't create proc entry for dump_trap2CPU_pkt");
				retval = FAILED;
				goto out;
			}
		}

		/* dump_swNicTxRx_pkt */
		{
			entry = proc_create_data("dump_swNicTxRx_pkt",0,rtl865x_proc_dir,&fops_dump_swNicTxRx_pkt,NULL);
			if (!entry)	{
				rtlglue_printf("can't create proc entry for dump_swNicTxRx_pkt");
				retval = FAILED;
				goto out;
			}
		}
#if defined(CONFIG_APOLLO)
		/* dump_swNicTxRx_pkt */
		{
			entry = proc_create_data("dump_protocolStackRx_pkt",0,rtl865x_proc_dir,&fops_dump_protocolStackRx_pkt,NULL);
			if (!entry)	{
				rtlglue_printf("can't create proc entry for dump_protocolStackRx_pkt");
				retval = FAILED;
				goto out;
			}
		}
#endif

		/* debug_level */
		{
			entry = proc_create_data("debug_level", 0, rtl865x_proc_dir, &debug_level_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for debug_level");
				retval = FAILED;
				goto out;
			}
		}
		/* voip_qos_setup */
		{
			entry = proc_create_data("voip_qos_setup", 0, rtl865x_proc_dir, &voip_qos_setup_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for voip_qos_setup");
				retval = FAILED;
				goto out;
			}
		}
#ifdef CONFIG_RTL_UNKN_UNICAST_STORM_CONTROL
				/* Unknown Unicast Storm Control */
				{
					unkn_uc_rate_limit = create_proc_entry("sw_StormCtrl_UNKN_UC",0,rtl865x_proc_dir);
					if(unkn_uc_rate_limit != NULL)
					{
						unkn_uc_rate_limit->read_proc = unkn_uc_rate_limit_read;
						unkn_uc_rate_limit->write_proc= unkn_uc_rate_limit_write;
		
						retval = SUCCESS;				
					}
					else
					{
						rtlglue_printf("can't create proc entry for unkn_uc_rate_limit");
						retval = FAILED;
						goto out;
					}
				}
#endif
#ifdef CONFIG_PTMWAN
		/* dump_ERB_pkt */
		{
			entry = proc_create_data("dump_ERB_pkt",0,rtl865x_proc_dir,&fops_dump_ERB_pkt,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for dump_ERB_pkt");
				retval = FAILED;
				goto out;
			}
		}
#endif


#if defined(CONFIG_RTL_JUMBO_FRAME)
		{
			entry = proc_create_data("jumbo_frame_support",0,rtl865x_proc_dir,&jumbo_frame_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for jumbo_frame_support");
				retval = FAILED;
				goto out;
			}
		}
#endif
		/*vlan*/
		{
            entry = proc_create_data("vlan",0,rtl865x_proc_dir,&vlan_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for vlan");
				retval = FAILED;
				goto out;
			}
		}

		/*netif*/
		{
            entry = proc_create_data("netif",0,rtl865x_proc_dir,&netif_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for netif");
				retval = FAILED;
				goto out;
			}
		}

#ifdef CONFIG_RTL_MULTI_ETH_WAN
		/*sw_netif*/
		{
            entry = proc_create_data("sw_netif", 0, rtl865x_proc_dir, &sw_netif_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for netif");
				retval = FAILED;
				goto out;
			}
		}
#endif

		/*acl*/
		{
            entry = proc_create_data("acl", 0, rtl865x_proc_dir, &acl_single_seq_file_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for acl");
				retval = FAILED;
				goto out;
			}
		}

		/*acl_all*/
		{
            entry = proc_create_data("acl_all",0,rtl865x_proc_dir,&acl_all_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for acl_all");
				retval = FAILED;
				goto out;
			}
		}

		/*storm control*/
		{
            entry = proc_create_data("storm_control", 0, rtl865x_proc_dir, &storm_control_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for storm control");
				retval = FAILED;
				goto out;
			}
		}

#if defined(CONFIG_RTL_8685S_HWNAT)
		/*Extend storm control*/
		{
			entry = proc_create_data("ext_storm_control",0,rtl865x_proc_dir,&ext_storm_control_proc_fops,NULL);
			if(!entry)
			{
				rtlglue_printf("can't create proc entry for extend storm control");
				retval = FAILED;
				goto out;
			}
		}

		/* SWRED */
		{
			entry = proc_create_data("swred",0,rtl865x_proc_dir,&swred_proc_fops,NULL);
			if(!entry)
			{
				rtlglue_printf("can't create proc entry for SWRED");
				retval = FAILED;
				goto out;
			}
		}

#if defined(CONFIG_RTL_HWNAT_TESTMODEL)
	/* directIxia */
	{
		entry = proc_create_data("directIxia",0,rtl865x_proc_dir,&directIxia_proc_fops,NULL);
		if(!entry)
		{
			rtlglue_printf("can't create proc entry for directIxia");
			retval = FAILED;
			goto out;
		}		 
	}
#endif //end defined(CONFIG_RTL_HWNAT_TESTMODEL)

#endif //end defined(CONFIG_RTL_8685S_RL6405_HWNAT)


#ifdef CONFIG_RTL_LAYERED_DRIVER
		/*soft acl chains*/
		{
            entry = proc_create_data("sw_aclChains",0,rtl865x_proc_dir,&aclChains_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for aclChains");
				retval = FAILED;
				goto out;
			}
		}
#endif

#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
		/*qos rules*/
		{
            entry = proc_create_data("soft_qosRules",0,rtl865x_proc_dir,&qosRule_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for aclChains");
				retval = FAILED;
				goto out;
			}
		}
#endif
		/*hs*/
		{
            entry = proc_create_data("hs",0,rtl865x_proc_dir,&hs_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for hs");
				retval = FAILED;
				goto out;
			}
		}
#if defined(RTL_DEBUG_NIC_SKB_BUFFER)
		/*nic mbuf*/
		{
            entry = proc_create_data("nic_mbuf",0,rtl865x_proc_dir,&nic_mbuf_single_seq_file_operations,NULL);
			if (!entry) {
				printk("can't create nic_mbuf entry for hs");
				retval = FAILED;
				goto out;
			}
		}
#endif
		/*rx ring*/
		{
            entry = proc_create_data("rxRing",0,rtl865x_proc_dir,&rxRing_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create rxRing entry for hs");
				retval = FAILED;
				goto out;
			}
		}

		/*tx ring*/
		{
            entry = proc_create_data("txRing",0,rtl865x_proc_dir,&txRing_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create txRing entry for hs");
				retval = FAILED;
				goto out;
			}
		}

		/*rx ring*/
		{
            entry = proc_create_data("mbufRing",0,rtl865x_proc_dir,&mbuf_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create mbuf entry for hs");
				retval = FAILED;
				goto out;
			}
		}
		
		/*pvid*/
		{
            entry = proc_create_data("pvid",0,rtl865x_proc_dir,&pvid_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for pvid");
				retval = FAILED;
				goto out;
			}
		}

			/*pvid*/
		{
            entry = proc_create_data("mirrorPort",0,rtl865x_proc_dir,&mirrorPort_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for mirrorPort");
				retval = FAILED;
				goto out;
			}
		}
		memset(&RTL_MIRROR_VLAN_UNTAGSET[0],-1,sizeof(char)*4096);

		/*memory*/
		{
            entry = proc_create_data("memory", 0, rtl865x_proc_dir, &memory_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for memory");
				retval = FAILED;
				goto out;
			}
		}

		/*vlan*/
		{
            entry = proc_create_data("cvlan", 0, rtl865x_proc_dir, &cvlan_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for cvlan\n");
				retval = FAILED;
				goto out;
			}
		}

#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)		
		/*vlan passthru*/
		{
            entry = proc_create_data("hwVlanPassthru", 0, rtl865x_proc_dir, &vlan_passthru_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for vlan_passthru\n");
				retval = FAILED;
				goto out;
			}
		}
#endif
			
		/*l2*/
		{
            entry = proc_create_data("l2",0,rtl865x_proc_dir,&l2_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for l2");
				retval = FAILED;
				goto out;
			}
		}

		/*l2_all*/
		{
            entry = proc_create_data("l2_all",0,rtl865x_proc_dir,&l2_all_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for l2_all");
				retval = FAILED;
				goto out;
			}
		}
		
#if defined (CONFIG_RTL_HARDWARE_MULTICAST)		
        entry = proc_create_data("hwMCast",0,rtl865x_proc_dir,&hwMCast_proc_fops,NULL);
		if(!entry)
		{
			rtlglue_printf("can't create proc entry for hwMCast\n");
			retval = FAILED;
			goto out;
		}
		
        entry = proc_create_data("swMCast",0,rtl865x_proc_dir,&swMCast_proc_fops,NULL);
		if(!entry)
		{
			rtlglue_printf("can't create proc entry for swMCast\n");
			retval = FAILED;
			goto out;
		}
#endif	

#ifdef CONFIG_RTL_LAYERED_DRIVER_L3

		/*sw_arp*/
		{
    	    entry = proc_create_data("sw_arp", 0, rtl865x_proc_dir, &sw_arp_single_seq_file_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_arp");
				retval = FAILED;
				goto out;
			}
		}

		/*sw_nexthop*/
		{
    	    entry = proc_create_data("sw_nexthop", 0, rtl865x_proc_dir, &sw_nexthop_single_seq_file_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_nexthop");
				retval = FAILED;
				goto out;
			}
		}

		/*sw_extip*/
		{
            entry = proc_create_data("sw_ip", 0, rtl865x_proc_dir, &sw_extip_single_seq_file_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_ip");
				retval = FAILED;
				goto out;
			}
		}


		/*arp*/
		{
            entry = proc_create_data("arp",0,rtl865x_proc_dir,&arp_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for arp");
				retval = FAILED;
				goto out;
			}
		}
		
		/*nextHop*/
		{
            entry = proc_create_data("nexthop",0,rtl865x_proc_dir,&nexthop_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for nexthop");
				retval = FAILED;
				goto out;
			}
		}

		/*l3*/
		{
            entry = proc_create_data("l3",0,rtl865x_proc_dir,&l3_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for l3");
				retval = FAILED;
				goto out;
			}
		}

#if defined(CONFIG_RTL_8685S_HWNAT)
		/*IPv6 l3 Routing*/
		{
            entry = proc_create_data("v6L3", 0, rtl865x_proc_dir, &v6L3_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for v6L3_entry");
				retval = FAILED;
				goto out;
			}
		}

		/*IPv6 ARP table*/
		{
            entry = proc_create_data("v6Neigh", 0, rtl865x_proc_dir, &v6Neigh_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for v6Neigh_entry");
				retval = FAILED;
				goto out;
			}
		}
		

		/*IPv6 6RD table*/
		{
            entry = proc_create_data("v6rd", 0, rtl865x_proc_dir, &v6rd_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for v6rd_entry");
				retval = FAILED;
				goto out;
			}
		}


		/*IPv6 DS-lite table*/
		{
            entry = proc_create_data("dslite", 0, rtl865x_proc_dir, &dslite_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for dslite_entry");
				retval = FAILED;
				goto out;
			}
		}


		/*IPv6  Multicast table*/
		{
            entry = proc_create_data("hw6Mcast", 0, rtl865x_proc_dir, &hw6Mcast_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for hw6Mcast_entry");
				retval = FAILED;
				goto out;
			}
		}


		/*IPv6	Nexthop table*/
		{
            entry = proc_create_data("v6Nexthop", 0, rtl865x_proc_dir, &v6nexthop_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for v6Nexthop");
				retval = FAILED;
				goto out;
			}
		}



#endif /* CONFIG_RTL_8685S_HWNAT */

		/* test_model */
		{
            entry = proc_create_data("testModel", 0, rtl865x_proc_dir, &testModel_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for testModel");
				retval = FAILED;
				goto out;
			}
		}
		
		#ifdef CONFIG_RTL_MULTI_ETH_WAN
		/*sw_l3*/
		{
            entry = proc_create_data("sw_l3", 0, rtl865x_proc_dir, &sw_l3_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_l3");
				retval = FAILED;
				goto out;
			}
		}
		#endif
		/*ip*/
		{
            entry = proc_create_data("ip",0,rtl865x_proc_dir,&ip_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for ip");
				retval = FAILED;
				goto out;
			}
		}

		/*pppoe*/
		{
            entry = proc_create_data("pppoe",0,rtl865x_proc_dir,&pppoe_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for pppoe");
				retval = FAILED;
				goto out;
			}
		}

#endif
//#if defined(CONFIG_RTL_LAYERED_DRIVER_L4) && defined(CONFIG_RTL_8198)
#if defined(CONFIG_RTL_LAYERED_DRIVER_L4)
		/*napt*/
		{
            entry = proc_create_data("napt",0,rtl865x_proc_dir,&napt_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for napt");
				retval = FAILED;
				goto out;
			}
		}
		
		/*software napt*/
//#if defined(CONFIG_RTL_LAYERED_DRIVER_L4) && defined(CONFIG_RTL_8198)
#if defined(CONFIG_RTL_LAYERED_DRIVER_L4)
		{
            entry = proc_create_data("sw_napt",0,rtl865x_proc_dir,&sw_napt_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_napt");
				retval = FAILED;
				goto out;
			}
		}

		{
            entry = proc_create_data("naptNum",0,rtl865x_proc_dir,&naptNum_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for naptNum");
				retval = FAILED;
				goto out;
			}
		}
#endif

#endif

#ifdef CONFIG_RTL_LAYERED_DRIVER_L2
		/*software l2*/
		{
            entry = proc_create_data("sw_l2",0,rtl865x_proc_dir,&sw_l2_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_l2");
				retval = FAILED;
				goto out;
			}
		}
#endif

#ifdef CONFIG_RTL865X_ROMEPERF
		/*rome perf dump*/
		{
			rtl8651_romeperfInit();
            entry = proc_create_data("perf_dump",0,rtl865x_proc_dir,&perf_dump_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for dump_perf");
				retval = FAILED;
				goto out;
			}
		}
#endif
		/*diagnostic*/
		{
            entry = proc_create_data("diagnostic",0,rtl865x_proc_dir,&diagnostic_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for diagnostic");
				retval = FAILED;
				goto out;
			}
		}

		/*port_bandwidth*/
		{
            entry = proc_create_data("port_bandwidth", 0, rtl865x_proc_dir, &port_bandwidth_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for port_bandwidth");
				retval = FAILED;
				goto out;
			}
		}

		/*queue_bandwidth*/
		{
            entry = proc_create_data("queue_bandwidth",0,rtl865x_proc_dir,&queue_bandwidth_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for queue_bandwidth");
				retval = FAILED;
				goto out;
			}
		}
		
		/*port_status*/
		{
            entry = proc_create_data("port_status",0,rtl865x_proc_dir,&port_status_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for port_status");
				retval = FAILED;
				goto out;
			}
		}

		/*port_phyreset*/
		{
            entry = proc_create_data("port_phyreset",0,rtl865x_proc_dir,&port_phyreset_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for port_phyreset");
				retval = FAILED;
				goto out;
			}
		}

		/*phy*/
		{
            entry = proc_create_data("phyReg",0,rtl865x_proc_dir,&phyReg_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for phyTeg");
				retval = FAILED;
				goto out;
			}
		}

			/*priority_decision*/
		{
            entry = proc_create_data("priority_decision",0,rtl865x_proc_dir,&priority_decision_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for priority_decision");
				retval = FAILED;
				goto out;
			}
		}

		{
            entry = proc_create_data("portIsolation",0,rtl865x_proc_dir,&port_isolation_single_seq_file_operations,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for portIsolation");
				retval = FAILED;
				goto out;
			}
		}
#if	defined(CONFIG_RTL_HW_QOS_SUPPORT)
		/*sw_priority_decision*/
		{
            entry = proc_create_data("sw_priority_decision" , 0, rtl865x_proc_dir, 
								&sw_priority_decision_single_seq_file_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for sw_priority_decision");
				retval = FAILED;
				goto out;
			}
		}

		/*Priority Source Decision*/
		{
            entry = proc_create_data("qosPrioritySource", 0, rtl865x_proc_dir, &qosPrioritySource_operations, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosPrioritySource");
				retval = FAILED;
				goto out;
			}
		}

		/*Queue Number*/
		{
            entry = proc_create_data("qosQueueNum", 0, rtl865x_proc_dir, &qosQueueNum_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosQueueNum");
				retval = FAILED;
				goto out;
			}
		}

		/*Priority to Queue Mapping*/
		{

            entry = proc_create_data("qosPriToQueueMapping", 0, rtl865x_proc_dir, &qosPriToQueueMapping_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosPriToQueueMapping");
				retval = FAILED;
				goto out;
			}
		}

		/*qosWeight*/
		{
            entry = proc_create_data("qosWeight", 0, rtl865x_proc_dir, &qosWeight_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosWeight");
				retval = FAILED;
				goto out;
			}
		}
		/*Port Based Priority*/
		{
			entry = proc_create_data("qosPortBasedPriority", 0, rtl865x_proc_dir, &qosPortBasedPriority_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosPortBasedPriority");
				retval = FAILED;
				goto out;
			}
		}

		/*1pRemapping*/
		{
			entry = proc_create_data("qos1pRemapping", 0, rtl865x_proc_dir, &qos1pRemapping_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for 1pRemapping");
				retval = FAILED;
				goto out;
			}
		}

		/*DSCP Remapping*/
		{
			entry = proc_create_data("qosDscpRemapping", 0, rtl865x_proc_dir, &qosDscpRemapping_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosDscpRemapping");
				retval = FAILED;
				goto out;
			}
		}
		
		/*1p Remarking Enable*/
		{
			entry = proc_create_data("qos1pRemarkEnable", 0, rtl865x_proc_dir, &qos1pRemarkEnable_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qos1pRemarkEnable");
				retval = FAILED;
				goto out;
			}
		}

		/*1p Remarking Setting*/
		{
			entry = proc_create_data("qos1pRemarkSetting", 0, rtl865x_proc_dir, &qos1pRemarkSetting_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qos1pRemarkSetting");
				retval = FAILED;
				goto out;
			}
		}

		/*DSCP Remarking Enable*/
		{
			entry = proc_create_data("qosDscpRemarkEnable", 0, rtl865x_proc_dir, &qosDscpRemarkEnable_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosDscpRemarkEnable");
				retval = FAILED;
				goto out;
			}
		}

		/*DSCP Remarking Setting*/
		{
			entry = proc_create_data("qosDscpRemarkSetting", 0, rtl865x_proc_dir, &qosDscpRemarkSetting_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosDscpRemarkSetting");
				retval = FAILED;
				goto out;
			}
		}

		/*Qos Queue Rate Limit*/
		{
			entry = proc_create_data("qosQueueRateLimit", 0, rtl865x_proc_dir, &qosQueueRateLimit_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosQueueRateLimit");
				retval = FAILED;
				goto out;
			}
		}

		/*Qos Egress Port Rate Limit*/
		{
			entry = proc_create_data("qosEgressPortRateLimit", 0, rtl865x_proc_dir, &qosEgressPortRateLimit_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosEgressPortRateLimit");
				retval = FAILED;
				goto out;
			}
		}

		/*S/W Qos Enable/Disable*/
		{
			entry = proc_create_data("swqos", 0, rtl865x_proc_dir, &swqos_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for swqos");
				retval = FAILED;
				goto out;
			}
		}
#endif

#if defined (CONFIG_RTL_ENABLE_RATELIMIT_TABLE)
		/* rate limit table */
		{
            entry = proc_create_data("rateLimit",0,rtl865x_proc_dir,&rateLimit_proc_fops,NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for rate limit table");
				retval = FAILED;
				goto out;
			}
		}
#endif
		#if defined(CONFIG_RTL_LAYERED_DRIVER) && defined(CONFIG_RTL865X_EVENT_PROC_DEBUG)
        entry = proc_create_data("eventMgr",0,rtl865x_proc_dir,&eventMgr_proc_fops,NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for eventMgr\n");
			retval = FAILED;
			goto out;
		}
		#endif
			
        entry = proc_create_data("asicCounter",0,rtl865x_proc_dir,&asicCounter_proc_fops,NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for asicCounter\n");
			retval = FAILED;
			goto out;
		}

		/*hwCounter proc, display asicCounter in columns port by port*/
		proc_create_data("hwCounter", 0644, rtl865x_proc_dir, &fops_hwCounter, NULL);
		/*end of hwCounter*/

	/*hwNatStats proc, display asicCounter in columns port by port*/
	proc_create_data("hwNatStats", 0644, rtl865x_proc_dir, &fops_hwNatStats, NULL);
	/*end of hwNatStats*/

#ifdef CONFIG_RTL_8676PN_VLAN_BINDING
		/*vlan binding*/
		{
			vlanbinding = create_proc_entry("vlanbinding",0,rtl865x_proc_dir);
			if(pvid_entry != NULL)
			{
				//pvid_entry->read_proc = vlanbinding_show;
				vlanbinding->write_proc= vlanbinding_write;

				retval = SUCCESS;				
			}
			else
			{
				rtlglue_printf("can't create proc entry for pvid");
				retval = FAILED;
				goto out;
			}
		}
#endif

#if 0// defined CONFIG_RTL_IGMP_SNOOPING
		igmp_entry=create_proc_entry("igmp", 0, rtl865x_proc_dir);
		if(igmp_entry != NULL)
		{
			/*
			igmp_entry->read_proc = rtl865x_proc_igmpsnooping_read;
			igmp_entry->write_proc = rtl865x_proc_igmpsnooping_write;
			igmp_entry->owner = THIS_MODULE;
			*/
			igmp_entry->proc_fops = &igmp_single_seq_file_operations;
			retval = SUCCESS;
		}
#endif

#if defined(CONFIG_RTL_8367B)
		
        entry = proc_create_data("rtl8367b_counter", 0, rtl865x_proc_dir, &rtl8367b_mibCounter_proc_fops, NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for rtl8367b_counter\n");
			retval = FAILED;
			goto out;
		}


        entry = proc_create_data("rtl8367b_reg", 0, rtl865x_proc_dir, &rtl8367b_reg_proc_fops, NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for rtl8367b_reg\n");
			retval = FAILED;
			goto out;
		}
#endif
#if defined(CONFIG_SWCORE_DEBUG_PROC)
		entry = proc_create_data("stats", 0, rtl865x_proc_dir, &stats_proc_fops, NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for stats\n");
			retval = FAILED;
			goto out;
		}
#endif 
#if defined(CONFIG_RTL_HW_QOS_SUPPORT)
		/* IPQoS */
		{
			entry = proc_create_data("qosEnable", 0, rtl865x_proc_dir, &qosEnable_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosEnable");
				retval = FAILED;
				goto out;
			}
		}
		{
			entry = proc_create_data("qosRule", 0, rtl865x_proc_dir, &qosRule_proc_fops, NULL);
			if (!entry) {
				rtlglue_printf("can't create proc entry for qosRule");
				retval = FAILED;
				goto out;
			}
		}
#endif
#if defined(CONFIG_ETHWAN_MODE_SWITCH)
		entry = proc_create_data("ethwan_mode", 0, rtl865x_proc_dir, &etherwan_mode_fops, NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for ethwan_mode\n");
			retval = FAILED;
			goto out;
		}
#endif

#if defined(CONFIG_RTL_XDSL_WIFI_IPI)
		entry = proc_create_data("wlanIPI", 0, rtl865x_proc_dir, &wlanIPI_fops, NULL);
		if (!entry)
		{
			rtlglue_printf("can't create proc entry for ethwan_mode\n");
			retval = FAILED;
			goto out;
		}
#endif

	}
	else
	{
		retval = FAILED;
	}
out:
	if(retval == FAILED)
		rtl865x_proc_debug_cleanup();
	
	return retval;	
	
}

int32 rtl865x_proc_debug_cleanup(void)
{
	if(rtl865x_proc_dir)
	{
        remove_proc_entry("vlan",rtl865x_proc_dir);
		remove_proc_entry("netif",rtl865x_proc_dir);
		remove_proc_entry("acl",rtl865x_proc_dir);
		remove_proc_entry("advRt",rtl865x_proc_dir);
		remove_proc_entry("soft_aclChains",rtl865x_proc_dir);
		remove_proc_entry("soft_qosRules",rtl865x_proc_dir);
		remove_proc_entry("hs",rtl865x_proc_dir);
		remove_proc_entry("nic_mbuf",rtl865x_proc_dir);
		remove_proc_entry("rxRing",rtl865x_proc_dir);
		remove_proc_entry("txRing",rtl865x_proc_dir);
		remove_proc_entry("mbufRing",rtl865x_proc_dir);
		remove_proc_entry("l2",rtl865x_proc_dir);
		remove_proc_entry("arp",rtl865x_proc_dir);
		remove_proc_entry("nexthop",rtl865x_proc_dir);
		remove_proc_entry("l3",rtl865x_proc_dir);
		remove_proc_entry("ip",rtl865x_proc_dir);
		remove_proc_entry("pppoe",rtl865x_proc_dir);
		remove_proc_entry("napt",rtl865x_proc_dir);
		remove_proc_entry("port_bandwidth",rtl865x_proc_dir);
		remove_proc_entry("queue_bandwidth",rtl865x_proc_dir);
		remove_proc_entry("priority_decision",rtl865x_proc_dir);
		remove_proc_entry("sw_napt",rtl865x_proc_dir);
		remove_proc_entry("sw_l2",rtl865x_proc_dir);
		remove_proc_entry("perf_dump",rtl865x_proc_dir);
		remove_proc_entry("eventMgr",rtl865x_proc_dir);
		remove_proc_entry("hwMCast",rtl865x_proc_dir);
		remove_proc_entry("swMCast",rtl865x_proc_dir);
		remove_proc_entry("igmp",rtl865x_proc_dir);
		remove_proc_entry("rateLimit",rtl865x_proc_dir);
		remove_proc_entry("stats",rtl865x_proc_dir);
		remove_proc_entry("privSkbInfo",rtl865x_proc_dir);
		remove_proc_entry("memory",rtl865x_proc_dir);
		remove_proc_entry("diagnostic",rtl865x_proc_dir);
		remove_proc_entry("port_status",rtl865x_proc_dir);
		remove_proc_entry("port_phyreset",rtl865x_proc_dir);
		remove_proc_entry("phyReg",rtl865x_proc_dir);
		remove_proc_entry("asicCounter",rtl865x_proc_dir);
		remove_proc_entry("mac",rtl865x_proc_dir);
		remove_proc_entry("stats",rtl865x_proc_dir);
#if defined(CONFIG_ETHWAN_MODE_SWITCH)
		remove_proc_entry("ethwan_mode",rtl865x_proc_dir);
#endif
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
		remove_proc_entry("hwVlanPassthru",rtl865x_proc_dir);
#endif
		remove_proc_entry(RTL865X_PROC_DIR_NAME, NULL);		
		rtl865x_proc_dir = NULL;
				
	}

	return SUCCESS;	
}


