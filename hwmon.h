// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_HWMON_H
#define KC71_HWMON_H

#if IS_ENABLED(CONFIG_HWMON)

#include <linux/init.h>

int  __init kc71_hwmon_setup(void);
void        kc71_hwmon_cleanup(void);

#else

static inline int kc71_hwmon_setup(void)
{
	return 0;
}

static inline void kc71_hwmon_cleanup(void)
{

}

#endif

#endif /* KC71_HWMON_H */
