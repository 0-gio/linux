/* SPDX-License-Identifier: GPL-2.0-only */

#include <linux/types.h>
#include <linux/bitops.h>
enum hwmon_sensor_types {
	hwmon_chip,
	hwmon_temp,
	hwmon_in,
	hwmon_curr,
	hwmon_power,
	hwmon_energy,
	hwmon_humidity,
	hwmon_fan,
	hwmon_pwm,
};

enum hwmon_chip_attributes {
	hwmon_chip_temp_reset_history,
	hwmon_chip_in_reset_history,
	hwmon_chip_curr_reset_history,
	hwmon_chip_power_reset_history,
	hwmon_chip_register_tz,
	hwmon_chip_update_interval,
	hwmon_chip_alarms,
};


#define HWMON_C_REGISTER_TZ     BIT(hwmon_chip_register_tz)
#define HWMON_C_UPDATE_INTERVAL     BIT(hwmon_chip_update_interval)

enum hwmon_temp_attributes {
	hwmon_temp_input = 0,
	hwmon_temp_type,
	hwmon_temp_lcrit,
	hwmon_temp_lcrit_hyst,
	hwmon_temp_min,
	hwmon_temp_min_hyst,
	hwmon_temp_max,
	hwmon_temp_max_hyst,
	hwmon_temp_crit,
	hwmon_temp_crit_hyst,
	hwmon_temp_emergency,
	hwmon_temp_emergency_hyst,
	hwmon_temp_alarm,
	hwmon_temp_lcrit_alarm,
	hwmon_temp_min_alarm,
	hwmon_temp_max_alarm,
	hwmon_temp_crit_alarm,
	hwmon_temp_emergency_alarm,
	hwmon_temp_fault,
	hwmon_temp_offset,
	hwmon_temp_label,
	hwmon_temp_lowest,
	hwmon_temp_highest,
	hwmon_temp_reset_history,
};

#define HWMON_T_INPUT       BIT(hwmon_temp_input)

enum hwmon_curr_attributes {
	hwmon_curr_input,
	hwmon_curr_min,
	hwmon_curr_max,
	hwmon_curr_lcrit,
	hwmon_curr_crit,
	hwmon_curr_average,
	hwmon_curr_lowest,
	hwmon_curr_highest,
	hwmon_curr_reset_history,
	hwmon_curr_label,
	hwmon_curr_alarm,
	hwmon_curr_min_alarm,
	hwmon_curr_max_alarm,
	hwmon_curr_lcrit_alarm,
	hwmon_curr_crit_alarm,
};

#define HWMON_C_INPUT       BIT(hwmon_curr_input)

enum hwmon_humidity_attributes {
	hwmon_humidity_input,
	hwmon_humidity_label,
	hwmon_humidity_min,
	hwmon_humidity_min_hyst,
	hwmon_humidity_max,
	hwmon_humidity_max_hyst,
	hwmon_humidity_alarm,
	hwmon_humidity_fault,
};

#define HWMON_H_INPUT           BIT(hwmon_humidity_input)

/**
 * struct hwmon_ops - hwmon device operations
 * @is_visible: Callback to return attribute visibility. Mandatory.
 *      Parameters are:
 *      @const void *drvdata:
 *          Pointer to driver-private data structure passed
 *          as argument to hwmon_device_register_with_info().
 *      @type:  Sensor type
 *      @attr:  Sensor attribute
 *      @channel:
 *          Channel number
 *      The function returns the file permissions.
 *      If the return value is 0, no attribute will be created.
 * @read:       Read callback. Optional. If not provided, attributes
 *      will not be readable.
 *      Parameters are:
 *      @dev:   Pointer to hardware monitoring device
 *      @type:  Sensor type
 *      @attr:  Sensor attribute
 *      @channel:
 *          Channel number
 *      @val:   Pointer to returned value
 *      The function returns 0 on success or a negative error number.
 * @write:  Write callback. Optional. If not provided, attributes
 *      will not be writable.
 *      Parameters are:
 *      @dev:   Pointer to hardware monitoring device
 *      @type:  Sensor type
 *      @attr:  Sensor attribute
 *      @channel:
 *          Channel number
 *      @val:   Value to write
 *      The function returns 0 on success or a negative error number.
 */
struct hwmon_ops {
	umode_t (*is_visible)(const void *drvdata, enum hwmon_sensor_types type,
				  u32 attr, int channel);
	int (*read)(struct device *dev, enum hwmon_sensor_types type,
			u32 attr, int channel, long *val);
	int (*write)(struct device *dev, enum hwmon_sensor_types type,
			 u32 attr, int channel, long val);
};

/**
 * Channel information
 * @type:   Channel type.
 * @config: Pointer to NULL-terminated list of channel parameters.
 *      Use for per-channel attributes.
 */
struct hwmon_channel_info {
	enum hwmon_sensor_types type;
	const u32 *config;
};

#define HWMON_CHANNEL_INFO(stype, ...)  \
	(&(struct hwmon_channel_info) { \
		.type = hwmon_##stype,  \
		.config = (u32 []) {    \
			__VA_ARGS__, 0  \
		}           \
	})

/**
 * Chip configuration
 * @ops:    Pointer to hwmon operations.
 * @info:   Null-terminated list of channel information.
 */
struct hwmon_chip_info {
	const struct hwmon_ops *ops;
	const struct hwmon_channel_info **info;
};
