// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_HWMON_FAN_H
#define KC71_HWMON_FAN_H

#include <linux/init.h>

int  __init kc71_hwmon_fan_setup(void);
void        kc71_hwmon_fan_cleanup(void);

#endif /* KC71_HWMON_FAN_H */
