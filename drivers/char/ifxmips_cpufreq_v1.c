/******************************************************************************
**
** FILE NAME    : amazon_s_cpufreq.c
** PROJECT      : Amazon_S
** MODULES      : cpufreq
**
** DATE         : 10 NOV 2008
** AUTHOR       : WU QI MING
** DESCRIPTION  : Power control management unit driver
** COPYRIGHT    :   Copyright (c) 2006
**      Infineon Technologies AG
**      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 10 NOV 2008  Wu Qi Ming      Initial Version, to comply with COC
*******************************************************************************/

#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/proc_fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/semaphore.h>
#include <asm/uaccess.h>
#include <linux/interrupt.h>
#include <ifx_clk.h>
#include <ifx_pmcu_v1.h>

//#define AR9_R
//#define CONFIG_COC_AR9_V

extern u32 cgu_set_clock(u32 cpu_clk, u32 ddr_clk, u32 fpi_clk);

static int cpu_freq=0;
static int ddr_freq=0;
void do_cpufreq_tasklet(unsigned long);
DECLARE_TASKLET(cpufreq_tasklet,do_cpufreq_tasklet,0);

typedef struct
{
   int cpu_freq; /*cpu freqency in MHz*/
   int ddr_freq; /*ddr freqency in MHz*/
}IFX_CPUFREQ_STAT_t;

IFX_CPUFREQ_STAT_t cpufreq_state[]={
#ifdef CONFIG_COC_AR9_V
  {393,196},
  {0,0}, /*D1, not defined*/
  {196,196},
  {131,131}
#else /*CONFIG_COC_AR9_V*/
  {333,166},
  {0,0}, /*D1, not defined*/
  {166,166},
  {111,111}
#endif
};




IFX_PMCU_STATE_t CPU_state_get(IFX_uint8_t pmcuModuleNr)
{
  int i;
  cpu_freq=(int)cgu_get_cpu_clock()/1000000;
  ddr_freq=(int)cgu_get_io_region_clock()/1000000;
  //printk("cpu_freq=%dM, ddr_freq=%dM\n",cpu_freq,ddr_freq);

  for(i=0;i<4;i++)
   {
      if(cpufreq_state[i].cpu_freq==cpu_freq && cpufreq_state[i].cpu_freq==cpu_freq)
      return i;
   }

  return IFX_PMCU_STATE_D0;
}


IFX_uint32_t  CPU_state_set(IFX_uint8_t pmcuModuleNr, IFX_PMCU_STATE_t pmcuState)
{
   IFX_PMCU_INFO_t pmcuInfo;
   
   if(pmcuState==IFX_PMCU_STATE_D1) return IFX_ERROR; /*state not defined*/
   	
   	
   memset (&pmcuInfo, 0, sizeof(pmcuInfo));
   printk("setting cpu_freq=%d,ddr_freq=%d\n",\
   cpufreq_state[pmcuState].cpu_freq,cpufreq_state[pmcuState].ddr_freq);
   cgu_set_clock(cpufreq_state[pmcuState].cpu_freq,cpufreq_state[pmcuState].ddr_freq,\
   cpufreq_state[pmcuState].ddr_freq);

   tasklet_schedule(&cpufreq_tasklet);
   return IFX_SUCCESS;
}



void do_cpufreq_tasklet(unsigned long unused)
{
    IFX_PMCU_INFO_t pmcuInfo;
    pmcuInfo.pmcuModule=IFX_PMCU_MODULE_CPU;
    pmcuInfo.pmcuModuleNr=0;
    pmcuInfo.pmcuState=CPU_state_get(0);
    ifx_pmcu_info ( &pmcuInfo );
}

int __init amazon_s_cpufreq_init(void)
{
     IFX_PMCU_REGISTER_t pmcuRegister;
     IFX_PMCU_INFO_t pmcuInfo;
     memset (&pmcuRegister, 0, sizeof(pmcuRegister));
     memset (&pmcuInfo, 0, sizeof(pmcuInfo));
     pmcuRegister.pmcuModule=IFX_PMCU_MODULE_CPU;
     pmcuRegister.pmcuModule=0;
     /* Functions used to change CPU state */
     /* and to get actual CPU state */
     pmcuRegister.ifx_pmcu_state_req=CPU_state_set;
     pmcuRegister.ifx_pmcu_state_get=CPU_state_get;
     ifx_pmcu_register ( &pmcuRegister );


#if 0
     /* This is required to program PMCU with initial CPU state */
     pmcuInfo.pmcuModule=IFX_PMCU_MODULE_CPU;
     pmcuInfo.pmcuModuleNr=0;
     pmcuInfo.pmcuState=CPU_state_get(0);
     ifx_pmcu_info ( &pmcuInfo );
#endif
   return 0;
}

static void __exit
amazon_s_cpufreq_exit (void)
{

}

module_init (amazon_s_cpufreq_init);
module_exit(amazon_s_cpufreq_exit);
