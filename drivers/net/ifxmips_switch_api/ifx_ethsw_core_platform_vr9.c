/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************

   \file ifx_ethsw_core_platform_vr9.c
   \remarks implement VR9 platform specify routine
 *****************************************************************************/

#include <linux/module.h>
#include <ifx_rcu.h>
#include <switch_api/ifx_ethsw_core_platform.h>

IFX_int32_t platform_device_reset_trigger(IFX_void_t)
{
	unsigned int reg;

	reg = ifx_rcu_rst_req_read();
	/* Reset Switch RD21 */
	reg |= ( 1 << 21 );
	ifx_rcu_rst_req_write(reg, reg);
	return IFX_SUCCESS;
}

IFX_int32_t platform_device_reset_release(IFX_void_t)
{
	/* Empty */
	return IFX_SUCCESS;
}

IFX_int32_t platform_device_init(IFX_void_t)
{
    IFX_uint32_t PHY_ID, Reg_value;
    printk(KERN_ERR "[%s]\n", __func__);

	/* Read out the PHY ID and program to switch register */
	PHY_ID = VR9_REG_ACCESS(GFMDIO_ADD);

	/* PHY 2 */
	Reg_value = VR9_REG_ACCESS(PHY_ADDR_2);
	Reg_value &= ~(0x1F);
	Reg_value |= (PHY_ID & 0x1F);
	VR9_REG_ACCESS(PHY_ADDR_2) = Reg_value ;

	/* PHY 3 */
	Reg_value = VR9_REG_ACCESS(PHY_ADDR_3);
	Reg_value &= ~(0x1F);
	Reg_value |= ((PHY_ID >> 5) & 0x1F);
	VR9_REG_ACCESS(PHY_ADDR_3) = Reg_value ;

	/* PHY 4 */
	Reg_value = VR9_REG_ACCESS(PHY_ADDR_4);
	Reg_value &= ~(0x1F);
	Reg_value |= ((PHY_ID >> 10) & 0x1F);
	VR9_REG_ACCESS(PHY_ADDR_4) = Reg_value ;
#if defined(CONFIG_FE_MODE)
	/* PHY 5 */
	Reg_value = VR9_REG_ACCESS(PHY_ADDR_5);
	Reg_value &= ~(0x1F);
	Reg_value |= ((PHY_ID  >> 15) & 0x1F);
	VR9_REG_ACCESS(PHY_ADDR_5) = Reg_value ;
#endif
	if (VR9_CHIP_ID_MAGIC_NUMBER == VR9_REG_ACCESS(MPS_CHIPID)) {
		Reg_value = 0;
		/* Set Port 6 RBUF_BYPASS mode */
		Reg_value = VR9_REG_ACCESS(MAC_PDI_CTRL_6);
		VR9_REG_ACCESS(MAC_PDI_CTRL_6) = Reg_value | ( 1 << 6);
		/* Set PMAC inter-packet-GAP-counter */
		Reg_value = 0;
		/* Set Port 6 RBUF_BYPASS mode */
		Reg_value = VR9_REG_ACCESS(PMAC_RX_IPG);
		VR9_REG_ACCESS(PMAC_RX_IPG) = Reg_value | 0xb;
	}
	return IFX_SUCCESS;
}



