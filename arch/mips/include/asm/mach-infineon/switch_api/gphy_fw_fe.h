/****************************************************************************
                              Copyright (c) 2010
                            Lantiq Deutschland GmbH
                     Am Campeon 3; 85579 Neubiberg, Germany

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file gphy_fw_fe.h
   \remarks implement GPHY driver firmware in VR9 platform
   \Track bin : gphy_fw_fe.bin  [ 0915-2010 ]
 *****************************************************************************/
#ifndef __GPHY_IP_22F_FW__
#define __GPHY_IP_22F_FW__

#include "gphy_fw.h"

#if !defined(fw_len)
#define fw_len 65536
#endif

#include "vr9_phy22f_a1x.h"
#include "vr9_phy22f_a2x.h"

// keep backward compatibility
#define gphy_fe_fw_data         vr9_phy22f_a1x_bin
#define gphy_fe_fw_data_a12     vr9_phy22f_a2x_bin

#endif  /*__GPHY_IP_22F_FW__ */
