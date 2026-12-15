#include "cpphy_types.h"

cpmac_product_struct cpmac_products = {
    33,
    {
        { /* Fritz_Box_Eumex300IP */
            "78 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_INTERNAL,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7170 */
            "94 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_ADM6996FC,
                    CPMAC_PHY_MODE_7170,
                    0x2f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7170_AnnexA */
            "127 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_ADM6996FC,
                    CPMAC_PHY_MODE_7170,
                    0x2f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_SpeedportW503V */
            "136 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7270_16 */
            "139 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_TANTOS,
                    CPMAC_PHY_MODE_VINAX7,
                    0x6f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7240 */
            "144 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7270plus */
            "145 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_EasyboxA802R */
            "147 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_EasyboxA602 */
            "148 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_EasyboxA402 */
            "149 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_SpeedportW722V */
            "152 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    15,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7390 */
            "156 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8316,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    15,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_Puma */
            "157 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8316,
                    CPMAC_PHY_MODE_MAGPIE,
                    0x3f,
                    28,
                    0x20
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_SpeedportW504V */
            "160 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_504avm */
            "164 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7541 */
            "165 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    15,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7270v4 */
            "167 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8226,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_3270v3 */
            "168 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_503avm */
            "170 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_AR8216,
                    CPMAC_PHY_MODE_AR8216,
                    0x1f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7340 */
            "171 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_VITESSE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    15,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_VITESSE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7320 */
            "172 ",
            0,
            {
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        },
        { /* Fritz_Box_7170_HN */
            "174 ",
            2,
            {
                {
                    CPMAC_PHY_TYPE_ADM6996FC,
                    CPMAC_PHY_MODE_7170,
                    0x2f,
                    26,
                    0x0
                },
                {
                    CPMAC_PHY_TYPE_NONE,
                    CPMAC_PHY_MODE_DEFAULT,
                    0x0,
                    0xffff,
                    0x0
                }
            }
        }
    }
};
