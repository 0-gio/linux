#include "cpphy_types.h"

cpmac_product_struct cpmac_products = {
    39,
    {
        { /* Fritz_Box_DECT_W920V */
            .hwrev = "135 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_SpeedportW503V */
            .hwrev = "136 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_3270 */
            .hwrev = "137 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7270_16 */
            .hwrev = "139 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7270_AnnexA */
            .hwrev = "141 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7240 */
            .hwrev = "144 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7270plus */
            .hwrev = "145 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7570 */
            .hwrev = "146 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_EasyboxA802R */
            .hwrev = "147 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_EasyboxA602 */
            .hwrev = "148 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_EasyboxA402 */
            .hwrev = "149 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_SpeedportW722V */
            .hwrev = "152 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 15,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7570_HN */
            .hwrev = "153 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_TANTOS,
                    .config                = CPMAC_PHY_MODE_VINAX7,
                    .ports                 = 0x6f,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7212 */
            .hwrev = "154 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ADM7001,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7390 */
            .hwrev = "156 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8316,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 15,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_Puma */
            .hwrev = "157 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8316,
                    .config                = CPMAC_PHY_MODE_MAGPIE,
                    .ports                 = 0x3f,
                    .reset_pin             = 28,
                    .mii_portmask          = 0x20,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_SpeedportW504V */
            .hwrev = "160 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_504avm */
            .hwrev = "164 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7541 */
            .hwrev = "165 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 15,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7270v4 */
            .hwrev = "167 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8226,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_3270v3 */
            .hwrev = "168 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_503avm */
            .hwrev = "170 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8216,
                    .config                = CPMAC_PHY_MODE_AR8216,
                    .ports                 = 0x1f,
                    .reset_pin             = 26,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7340 */
            .hwrev = "171 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_VITESSE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 15,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_VITESSE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7320 */
            .hwrev = "172 ",
            .phys  = 3,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ARX188,
                    .config                = CPMAC_PHY_MODE_ARX188,
                    .ports                 = 0x7,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 34,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 36,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 1
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_Neon */
            .hwrev = "173 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_3370 */
            .hwrev = "175 ",
            .phys  = 4,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_6312 */
            .hwrev = "176 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 28,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_6840 */
            .hwrev = "177 ",
            .phys  = 4,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7313 */
            .hwrev = "178 ",
            .phys  = 3,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ARX188,
                    .config                = CPMAC_PHY_MODE_ARX188,
                    .ports                 = 0x5,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 34,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7322 */
            .hwrev = "179 ",
            .phys  = 3,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ARX188,
                    .config                = CPMAC_PHY_MODE_ARX188,
                    .ports                 = 0x7,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_AR8035,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 36,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 34,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 1
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_7360 */
            .hwrev = "181 ",
            .phys  = 4,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x13
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x11
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 37,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 44,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x1
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW182 */
            .hwrev = "182 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 28,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW183 */
            .hwrev = "183 ",
            .phys  = 4,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x13
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x11
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 37,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 44,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x1
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW185 */
            .hwrev = "185 ",
            .phys  = 5,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x13
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x11
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8035,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 44,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_AR8035,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 37,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x1
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_WASP,
                    .config                = CPMAC_PHY_MODE_WASP,
                    .ports                 = 0x1,
                    .reset_pin             = 21,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x7
                }
            }
,
        { /* Fritz_Box_HW187 */
            .hwrev = "187 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_AR8316,
                    .config                = CPMAC_PHY_MODE_MAGPIE,
                    .ports                 = 0x3f,
                    .reset_pin             = 28,
                    .mii_portmask          = 0x20,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW188 */
            .hwrev = "188 ",
            .phys  = 3,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ARX188,
                    .config                = CPMAC_PHY_MODE_ARX188,
                    .ports                 = 0x7,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_AR8035,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 36,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 34,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 1
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW189 */
            .hwrev = "189 ",
            .phys  = 2,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_ARX188,
                    .config                = CPMAC_PHY_MODE_ARX188,
                    .ports                 = 0x5,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 34,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 0,
                    .connected_to_instance = 0,
                    .mdio_address          = 0x0
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }
,
        { /* Fritz_Box_HW196 */
            .hwrev = "196 ",
            .phys  = 4,
                .phy[0] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x13
                },
                .phy[1] = {
                    .type                  = CPMAC_PHY_TYPE_11G,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 65535,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x11
                },
                .phy[2] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 37,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                },
                .phy[3] = {
                    .type                  = CPMAC_PHY_TYPE_AR8030,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 44,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x1
                },
                .phy[4] = {
                    .type                  = CPMAC_PHY_TYPE_NONE,
                    .config                = CPMAC_PHY_MODE_DEFAULT,
                    .ports                 = 0x1,
                    .reset_pin             = 0xffff,
                    .mii_portmask          = 0x0,
                    .is_an_instance        = 1,
                    .connected_to_instance = 0x0,
                    .mdio_address          = 0x0
                }
            }

    }
};
