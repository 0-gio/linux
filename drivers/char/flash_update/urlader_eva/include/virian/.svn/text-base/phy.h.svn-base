#ifndef _PHY_H
#define _PHY_H

/*
 * This file defines the interface between MAC and various phy switches.
 */
#define phy_reg_read(base, addr, reg)                    \
    ag7240_miiphy_read(ag7240_unit2name(base), addr, reg);
#define phy_reg_write(base, addr, reg, data)                   \
        ag7240_miiphy_write(ag7240_unit2name(base), addr, reg, data);

#endif
