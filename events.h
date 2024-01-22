// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_WMI_EVENTS_H
#define KC71_WMI_EVENTS_H

#if IS_ENABLED(CONFIG_LEDS_CLASS)

#include <linux/init.h>

int  __init kc71_wmi_events_setup(void);
void        kc71_wmi_events_cleanup(void);

#else

static inline int kc71_wmi_events_setup(void)
{
	return 0;
}

static inline void kc71_wmi_events_cleanup(void)
{

}

#endif

#endif /* KC71_WMI_EVENTS_H */
