// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_LED_LIGHTBAR_H
#define KC71_LED_LIGHTBAR_H

#if IS_ENABLED(CONFIG_LEDS_CLASS)

#include <linux/init.h>

int  __init kc71_led_lightbar_setup(void);
void        kc71_led_lightbar_cleanup(void);

#else

static inline int kc71_led_lightbar_setup(void)
{
	return 0;
}

static inline void kc71_led_lightbar_cleanup(void)
{

}

#endif

#endif /* KC71_LED_LIGHTBAR_H */
