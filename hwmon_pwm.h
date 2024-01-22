// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_HWMON_PWM_H
#define KC71_HWMON_PWM_H

#include <linux/init.h>

int  __init kc71_hwmon_pwm_setup(void);
void        kc71_hwmon_pwm_cleanup(void);

#endif /* KC71_HWMON_PWM_H */
