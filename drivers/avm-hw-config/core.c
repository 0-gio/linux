#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/avm_hw_config.h>
#include <asm/mach_avm.h>

int avm_get_hw_config(unsigned int version, const char *name, int *p_value,
		      enum _avm_hw_param *p_param)
{
	unsigned i;

	if (version != AVM_HW_CONFIG_VERSION)
		return -EFAULT;

	if (!avm_current_hw_config) {
		avm_current_hw_config = avm_get_hw_config_table();
		if (!avm_current_hw_config) {
			pr_alert("%s: avm_current_hw_config is not set\n",
				 __func__);
			return -ENOENT;
		}
	}

	for (i = 0; avm_current_hw_config[i].name; i++) {
		if (strcmp(avm_current_hw_config[i].name, name) == 0) {
			if (p_value)
				*p_value = avm_current_hw_config[i].value;
			if (p_param)
				*p_param = avm_current_hw_config[i].param;
			return 0;
		}
	}

	return -ENOENT;
}
EXPORT_SYMBOL(avm_get_hw_config);

int avm_initialize_hw_gpio(void)
{
	unsigned i;
	unsigned ii;

	if (!avm_current_hw_config) {
		avm_current_hw_config = avm_get_hw_config_table();
		if (!avm_current_hw_config) {
			pr_alert("%s: avm_current_hw_config is not set\n",
				 __func__);
			return -ENOENT;
		}
	}
	for (i = 0; avm_current_hw_config[i].name; i++) {
		struct _avm_hw_config *phw_gpio = &avm_current_hw_config[i];

		pr_err("%s: %s gpio_nr=%u param=%u\n", __func__, phw_gpio->name,
		       phw_gpio->value, phw_gpio->param);

		/* Disable Invert gpio
		 * The GPIO can be used in function or GPIO mode.
		 * In GPIO mode the invert field has to be set to 0.
		 * Currently some GPIOs are configured via bios in function mode
		 * with enabled invert mode.
		 */
		avm_gpio_pinctrl(phw_gpio->value, INVERT_RXTX_PINCTRL, 0x0);

		/* set special pin-ctrls */
		for(ii = 0;
		    ii < ARRAY_SIZE(phw_gpio->manufactor_hw_config.puma7.pinctrl);
		    ii++) {
			unsigned int ctrl =
				phw_gpio->manufactor_hw_config.puma7.pinctrl[ii];

			if (!VALID_PINCTRL(ctrl))
				continue;
			avm_gpio_pinctrl(phw_gpio->value, GET_PINCTRL(ctrl),
					 GET_PINCTRLVAL(ctrl));
		}

		switch (phw_gpio->param) {
		case avm_hw_param_no_param:
		case avm_hw_param_last_param:
			break;
		case avm_hw_param_gpio_out_active_low:
			avm_gpio_ctrl(phw_gpio->value, GPIO_PIN,
				      GPIO_OUTPUT_PIN);
			break;
		case avm_hw_param_gpio_out_active_high:
			avm_gpio_ctrl(phw_gpio->value, GPIO_PIN,
				      GPIO_OUTPUT_PIN);
			break;
		case avm_hw_param_gpio_in_active_low:
			avm_gpio_ctrl(phw_gpio->value, GPIO_PIN,
				      GPIO_INPUT_PIN);
			break;
		case avm_hw_param_gpio_in_active_high:
			avm_gpio_ctrl(phw_gpio->value, GPIO_PIN,
				      GPIO_INPUT_PIN);
			break;
		case avm_hw_param_in_pinmux1:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL_PIN,
				      GPIO_INPUT_PIN);
			break;
		case avm_hw_param_in_pinmux2:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL2_PIN,
				      GPIO_INPUT_PIN);
			break;
		case avm_hw_param_in_pinmux3:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL3_PIN,
				      GPIO_INPUT_PIN);
			break;
		case avm_hw_param_out_pinmux1:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL_PIN,
				      GPIO_OUTPUT_PIN);
			break;
		case avm_hw_param_out_pinmux2:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL2_PIN,
				      GPIO_OUTPUT_PIN);
			break;
		case avm_hw_param_out_pinmux3:
			avm_gpio_ctrl(phw_gpio->value, FUNCTIONAL3_PIN,
				      GPIO_OUTPUT_PIN);
			break;
		}
	}
	return 0;
}

subsys_initcall(avm_initialize_hw_gpio);

/* vim: set ts=8 sw=8 noet cino=>8\:0l1(0: */
