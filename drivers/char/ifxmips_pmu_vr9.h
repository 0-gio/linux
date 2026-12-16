/******************************************************************************
**
** FILE NAME    : ifxmips_pmu_vr9.h
** PROJECT      : IFX UEIP
** MODULES      : PMU
**
** DATE         : 02 Sep 2009
** AUTHOR       : Lei Chuanhua
** DESCRIPTION  : IFX PMU vr9 specific header file
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 02 Sep 2009  Lei Chuanhua    The first UEIP release
*******************************************************************************/
/*!
  \file ifxmips_pmu_vr9.h
  \ingroup IFX_PMU
  \brief PMU driver VRX specific file
*/
#ifndef IFXMIPS_PMU_VR9_H
#define IFXMIPS_PMU_VR9_H

#define IFX_PMU_MODULE_ID_IDX_MIN  IFX_PMU_MODULE_USB0_PHY
#define IFX_PMU_MODULE_ID_IDX_MAX  IFX_PMU_MODULE_DDR_CKE

static ifx_pmu_t g_ifx_pmu = {
    .pmu_pwdcr[0]  = IFX_PMU_PWDCR,
    .pmu_pwdcr[1]  = IFX_PMU_PWDCR1,
    .pmu_sr[0]     = IFX_PMU_SR,
    .pmu_sr[1]     = IFX_PMU_SR1,
    .module        = {
                    {0, "USB0-PHY", 1},
                    {0, "FPIS",     1},  
                    {0, "DFEV0",    1},
                    {0, "DFEV1",    1},      
                    {0, "PCI",      0},
                    {0, "DMA",      1},  
                    {0, "USB0-CTRL",1},
                    {0, "USIF",     1}, 
                    {0, "SPI",      1},
                    {0, "DSL-DFE",  1},  
                    {0, "EBU",      1},
                    {0, "LEDC",     1}, 
                    {0, "GPTC",     1},
                    {0, "AHBS",     1},  
                    {0, "FPIM",     1},
                    {0, "AHBM",     1},     
                    {0, "SDIO",     1},
                    {0, "UART1",    1},  
                    {0, "PPE-QSB",  1},
                    {0, "PPE-SSL01",1},      
                    {0, "DEU",      1},
                    {0, "PPE-TC",   1},  
                    {0, "PPE-EMA",  1},
                    {0, "PPE-DPLUSM",1}, 
                    {0, "PPE-DPLUSS",1},
                    {0, "TDM",      1},  
                    {0, "USB1-PHY", 1},
                    {0, "USB1-CTRL",1}, 
                    {0, "SWITCH",   1},
                    {0, "PPE-TOP",  1},  
                    {0, "GPHY",     1},
                    {0, "PCIE_L0_CLK",1}, 
                    {0, "PCIE-PHY", 1},
                    {0, "PCIE-CTRL",1},  
                    {0, "",         0},
                    {0, "",         0},      
                    {0, "PDI",      1},
                    {0, "MSI",      1},  
                    {0, "DDR_CKE",  1},
                    {0, "",         0},
                    },
};
#endif /* IFXMIPS_PMU_VR9_H */

