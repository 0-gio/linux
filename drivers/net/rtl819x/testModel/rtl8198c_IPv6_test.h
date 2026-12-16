/*
* Copyright c                  Realtek Semiconductor Corporation, 2002  
* All rights reserved.
* 
* Program : Header File for IC-specific Function
* Abstract : 
* Author : Louis Yung-Chieh Lo (yjlou@realtek.com.tw)               
* $Id: rtl865xc_testModel_L34_test.h,v 1.3 2012/10/24 04:49:06 ikevin362 Exp $
*/

#ifndef _RTL8198C_IPv6_TEST_
#define _RTL8198C_IPv6_TEST_


#include <net/rtl/rtl_types.h>
#include "../AsicDriver/rtl865x_asicL3.h"
#include "rtl865xc_testModel_L34_test.h"


int32 rtl8198c_dumpRegs( void );
int32 rtl8198C_testFillTable(void);
int32 rtl8198C_testL2learnLimit(void);

//int32 rtl8198C_testL2UnknowSADA(void);
//int32 testabc(void);




#endif

