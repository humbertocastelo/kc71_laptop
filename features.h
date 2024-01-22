// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_FEATURES_H
#define KC71_FEATURES_H

#include <linux/init.h>
#include <linux/types.h>

struct kc71_features_struct {
	bool super_key_lock    : 1;
	bool lightbar          : 1;
	bool fan_boost         : 1;
	bool fn_lock           : 1;
	bool batt_charge_limit : 1;
	bool fan_extras        : 1; /* duty cycle reduction, always on mode */
};

/* ========================================================================== */

extern struct kc71_features_struct kc71_features;

/* ========================================================================== */

int __init kc71_check_features(void);

#endif /* KC71_FEATURES_H */
