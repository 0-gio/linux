// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de>
 *
 * Custom support for the QCA7550 in AVM Powerline products.
 *
 * Implements the necessary control of the QCA7550's reset (NOT its PHY reset!)
 * during runtime, bound to the status of the associated network interface.
 *
 * Requires a `reset-gpio` to be given in the associated `ethernet-phy` node.
 */

#include <linux/mdio.h>
#include <linux/module.h>
#include <linux/netdevice.h>
#include <linux/phy.h>

// OUI=0x002834 Model=0x11 Revision=0x0
#define PHY_ID_QCA7550 0x28340110

static int avm_qca7550_probe(struct phy_device *phydev)
{
	struct mdio_device *mdiodev = &phydev->mdio;

	if (!mdiodev->reset_gpio && !mdiodev->reset_ctrl) {
		phydev_err(phydev, "No reset_gpio or reset_ctrl configured\n");
		return -EINVAL;
	}

	return 0;
}

static int avm_qca7550_read_status(struct phy_device *phydev)
{
	struct net_device *netdev = phydev->attached_dev;
	bool old_link = phydev->link;
	int r;

	r = genphy_read_status(phydev);
	if (r)
		return r;

	/* Always signal that there is a physical link when the attached
	 * interface is up---even when genphy_read_status() indicated that
	 * there is no physical link.
	 *
	 * The PLC chip might currently be booting the previously transferred
	 * firmware, which for a moment results in a missing physical link that
	 * we need to hide. A few important messages exchanged between PLC chip
	 * and plchost tool will be lost otherwise.
	 */
	if (netif_running(netdev) && !phydev->link) {
		if (old_link)
			netdev_err(netdev, "No link to PLC PHY while interface is up, force-indicating a physical link\n");
		phydev->link = 1;
	}
	return 0;
}

static int avm_qca7550_resume(struct phy_device *phydev)
{
	struct net_device *netdev = phydev->attached_dev;

	/* Bring the PLC chip out of reset if the PHY is started
	 * (again)---which happens when the interface is brought up.
	 */
	netdev_err(netdev, "Bringing PLC PHY out of reset\n");
	phy_device_reset(phydev, false);

	return 0;
}

static int avm_qca7550_suspend(struct phy_device *phydev)
{
	struct net_device *netdev = phydev->attached_dev;

	/* Bring the PLC chip into reset if the PHY was stopped---which happens
	 * when the interface is brought down.
	 */
	netdev_err(netdev, "Bringing PLC PHY into reset\n");
	phy_device_reset(phydev, true);

	return 0;
}

static struct phy_driver avm_qca7550_driver[] = {
	{
		PHY_ID_MATCH_EXACT(PHY_ID_QCA7550),
		.name = "QCA7550",
		.probe = avm_qca7550_probe,
		.read_status = avm_qca7550_read_status,
		.resume = avm_qca7550_resume,
		.suspend = avm_qca7550_suspend,
	},
};
module_phy_driver(avm_qca7550_driver);

static const struct mdio_device_id __maybe_unused avm_qca7550_tbl[] = {
	{ PHY_ID_MATCH_EXACT(PHY_ID_QCA7550) },
	{},
};
MODULE_DEVICE_TABLE(mdio, avm_qca7550_tbl);

MODULE_DESCRIPTION("AVM-custom QCA7550 PHY driver");
MODULE_AUTHOR("Jörn-Thorben Hinz <jt.hinz@avm.de>");
MODULE_LICENSE("GPL");
