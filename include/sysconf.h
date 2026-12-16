/* Copyright (C) 2006 Ikanos Communications 
 * See IKANOS_PROP_LICENSE.txt for license information. */


#ifndef  SYSCONF_E_E_R_H
#define  SYSCONF_E_E_R_H
#include <linux/autoconf.h>
#define AP_BUFFER_SIZE  2304    
#define YES		1
#define NO		0
#define IS_NETPRO         YES      
#define CHIP_NAME         ad6843   
#define USE_RTOS				NO	
#define BRIDGE_THRU_AP  NO      
#define BUF_CPY_THRU_DMA  YES      
#define AP_IPQOS        YES
#define AVDSL_NO_MODULE			0
#define AVDSL_ADSL_MODULE		1
#define AVDSL_VDSL_MODULE		2
#define NUM_NETPRO_ATM_VCC_SUPPORTED 12 
#if defined(CONFIG_ATM) && (CONFIG_ATM)
#define IS_EAGLEPLUS			YES	
#define MUXED_BUS_EAGLEPLUS		YES	
#define ADSL            YES 
#define ATM             YES
#define SNDCP           YES
#define ATM_AP          YES     
#define ATM_UPSTREAM_THRU_HOST NO 
#define ATM_UPSTREAM_THRU_HOST_NETFILTER_BYPASS YES 
#define PCR_LIMIT_IN_UBR	1
#define UBR_RR_PCR          1
#define MINIMUM_CELL_RATE_UBR_PLUS  	1
#define OPTN_VALUES	   YES 	   DSL_MO
#define ANNEX_A            YES     
#define ADIEAGLE_FW_VER    42E2EA14_A 
#define EAGLE_VER_42E2EA14_A  YES
#define ITU_VENDOR_ID_STR  "ANDV"  
#define DYING_GASP_ENABLE    NO    
#define DEFAULT_ADSL_MODE   YES
  #if defined(DEFAULT_ADSL_MODE) && (DEFAULT_ADSL_MODE)
    #define ADSL_MODE   1        
  #endif
#endif 
#if defined(CONFIG_FUSIV_AT300)
#define VENDOR_NAME     KILIMANJARO
#define IS_AT200        YES
#define IS_AT300        YES
#define NUM_EMAC_PORTS  1       
#endif
#if defined(CONFIG_FUSIV_KERNEL_PERI_AP) || defined(CONFIG_FUSIV_KERNEL_PERI_AP_MODULE)
#define ETH_WLAN_HDR_CONVERT 1
#endif
#if defined(CONFIG_FUSIV_VX160)
#define VENDOR_NAME     VOX160
#define IS_AT200        YES
#define IS_VX160        YES
#define WRITE_BACK_CACHE      0    
#define WRITE_THROUGH_CACHE   1    
#define CACHE_LINE_SIZE       32   
#define NUM_EMAC_PORTS  2       
#endif
#if defined(CONFIG_FUSIV_VX200)
#define VENDOR_NAME     VOX200          
#define WRITE_BACK_CACHE      0    
#define WRITE_THROUGH_CACHE   1    
#define CACHE_LINE_SIZE       32   
#define NUM_EMAC_PORTS  2       
#endif
#if defined(CONFIG_FUSIV_VX180)
#if defined(CONFIG_FUSIV_VX180_WRITE_BACK) && (CONFIG_FUSIV_VX180_WRITE_BACK)
#define WRITE_BACK_CACHE    1       
#else
#define WRITE_THROUGH_CACHE   1    
#endif
#define CACHE_LINE_SIZE     32      
#define VENDOR_NAME     VOX180          
#define NUM_EMAC_PORTS  2       
#define IS_VX180        YES

#if defined(CONFIG_ATM)
#if !defined (CONFIG_FUSIV_KERNEL_VX180_AVDSL_MODULE)
#define VX180A          1
#define IS_AT200        YES
#endif
#endif

#if defined(CONFIG_FUSIV_KERNEL_BME_DRIVER_VX180) || defined(CONFIG_FUSIV_KERNEL_BME_DRIVER_VX180_MODULE)
#define VDSL_AP         YES
#endif
#endif

#if defined(IS_VX160)						

#if defined(CONFIG_FUSIV_KERNEL_ACL) || defined(CONFIG_FUSIV_KERNEL_ACL_MODULE)
#define ACL_AP					1	
#endif
#if defined(ACL_AP)						
	#undef CONFIG_ATM
	#if defined(ATM_AP)
		#undef  ATM_AP			
		#define ATM_AP 			0
	#endif
	#define ACL_USING_ATM	1	
	#ifndef ACL_USING_ATM
		#error "You need to change the interrupt in acl_ap_driver.c 'dev->irq = EMAC3_INT' to correct interrupt!"
		#error "You will likely have to change acl_ap_driver.c acl_ap_probe() as it inits the ATM AP clocks"
	#endif
#endif 
#endif

#if defined(IS_VX180)
#if defined(CONFIG_FUSIV_KERNEL_ACL) || defined(CONFIG_FUSIV_KERNEL_ACL_MODULE)
#define ACL_AP          1

#endif

#if defined(ACL_AP) && (ACL_AP)

#if defined(CONFIG_FUSIV_KERNEL_ACL_EMAC3)
#define ACL_USING_Vx180_EMAC3  1
#elif defined(CONFIG_FUSIV_KERNEL_ACL_SPA) 
#define ACL_USING_Vx180_SPA    1
#endif 

#endif 

#endif 
#define SECAP_NO_MODULE			0
#define SECAP_MODULE			1

#endif 

