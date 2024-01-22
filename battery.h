// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_BATTERY_H
#define KC71_BATTERY_H

#if IS_ENABLED(CONFIG_ACPI_BATTERY)

#include <linux/init.h>

int  __init kc71_battery_setup(void);
void        kc71_battery_cleanup(void);

#else

static inline int kc71_battery_setup(void)
{
	return 0;
}

static inline void kc71_battery_cleanup(void)
{

}

#endif

#endif /* KC71_BATTERY_H */
