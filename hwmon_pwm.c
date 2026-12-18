// SPDX-License-Identifier: GPL-2.0
#include "pr.h"

#include <linux/device.h>
#include <linux/hwmon.h>
#include <linux/hwmon-sysfs.h>
#include <linux/init.h>
#include <linux/lockdep.h>
#include <linux/moduleparam.h>
#include <linux/mutex.h>
#include <linux/sysfs.h>
#include <linux/types.h>

#include "fan.h"
#include "features.h"
#include "hwmon_pwm.h"
#include "pdev.h"
#include "util.h"

/* ========================================================================== */

static struct device *kc71_hwmon_pwm_dev;

/*
 * The EC "fan_boost" support bit (SUPPORT_1 0x0765 BIT7) is unreliable: several
 * Uniwill/Tongfang units (incl. the XMG FUSION 15 / XFU15M22) support manual PWM
 * fan control even though the EC reports the bit as 0. See pobrn/qc71_laptop
 * issues #13 and #18. This param force-registers the PWM hwmon node regardless.
 */
static bool force_pwm;
module_param(force_pwm, bool, 0444);
MODULE_PARM_DESC(force_pwm,
	"expose PWM fan control (pwm1/pwm2) even if the EC does not advertise fan_boost (default=false)");

/* ========================================================================== */

static umode_t kc71_hwmon_pwm_is_visible(const void *data, enum hwmon_sensor_types type,
					 u32 attr, int channel)
{
	if (type != hwmon_pwm && attr != hwmon_pwm_enable)
		return 0;

	return 0644;
}

static int kc71_hwmon_pwm_read(struct device *device, enum hwmon_sensor_types type,
			       u32 attr, int channel, long *value)
{
	int err;

	switch (type) {
	case hwmon_pwm:
		switch (attr) {
		case hwmon_pwm_enable:
			err = kc71_fan_get_mode();
			if (err < 0)
				return err;

			*value = err;
			break;
		case hwmon_pwm_input:
			err = kc71_fan_get_pwm(channel);
			if (err < 0)
				return err;

			*value = err;
			break;
		default:
			return -EOPNOTSUPP;
		}
		break;
	default:
		return -EOPNOTSUPP;
	}

	return 0;
}

static int kc71_hwmon_pwm_write(struct device *device, enum hwmon_sensor_types type,
			    u32 attr, int channel, long value)
{
	switch (type) {
	case hwmon_pwm:
		switch (attr) {
		case hwmon_pwm_enable:
			if (value < 0 || value > 2)
				return -EINVAL;

			return kc71_fan_set_mode(value);
		case hwmon_pwm_input:
			if (value < 0 || value > U8_MAX)
				return -EINVAL;

			return kc71_fan_set_pwm(channel, value);
		default:
			return -EOPNOTSUPP;
		}
	default:
		return -EOPNOTSUPP;
	}

	return 0;
}

static const struct hwmon_channel_info *kc71_hwmon_pwm_ch_info[] = {
	HWMON_CHANNEL_INFO(pwm, HWMON_PWM_ENABLE),
	HWMON_CHANNEL_INFO(pwm, HWMON_PWM_INPUT, HWMON_PWM_INPUT),
	NULL
};

static const struct hwmon_ops kc71_hwmon_pwm_ops = {
	.is_visible  = kc71_hwmon_pwm_is_visible,
	.read        = kc71_hwmon_pwm_read,
	.write       = kc71_hwmon_pwm_write,
};

static const struct hwmon_chip_info kc71_hwmon_pwm_chip_info = {
	.ops  = &kc71_hwmon_pwm_ops,
	.info =  kc71_hwmon_pwm_ch_info,
};

/* ========================================================================== */

int __init kc71_hwmon_pwm_setup(void)
{
	int err = 0;

	if (!kc71_features.fan_boost && !force_pwm)
		return -ENODEV;

	kc71_hwmon_pwm_dev = hwmon_device_register_with_info(
		&kc71_platform_dev->dev, KBUILD_MODNAME ".hwmon.pwm", NULL,
		&kc71_hwmon_pwm_chip_info, NULL);

	if (IS_ERR(kc71_hwmon_pwm_dev))
		err = PTR_ERR(kc71_hwmon_pwm_dev);

	return err;
}

void kc71_hwmon_pwm_cleanup(void)
{
	if (!IS_ERR_OR_NULL(kc71_hwmon_pwm_dev))
		hwmon_device_unregister(kc71_hwmon_pwm_dev);
}
