#ifndef _RTK_SGMII_H_
#define _RTK_SGMII_H_

#define SYSREG_SDS_TOP0		0xb8000050
#define SYSREG_SDS_TOP1		0xb8000054

enum Serdes_Port_MODE{
	P4_NORMAL=0,
	P4_SGMII,
	P5_VDSL,
	P5_SGMII,
	PX_NONE
};

#ifndef DBG_PRK
#define DBG_PRK(fmt, arg...) \
do {\
                if(DEBUG_LEVEL)\
                {\
                      printk("[RTK SERDES]line %d:"fmt, __LINE__, ## arg);\
                } \
} while(0);
#endif


#endif /*_RTK_SGMII_H_*/
