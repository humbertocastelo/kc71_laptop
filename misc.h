// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_MISC_H
#define KC71_MISC_H

#include <linux/types.h>

/* ========================================================================== */

int kc71_rfkill_get_wifi_state(void);

int kc71_fn_lock_get_state(void);
int kc71_fn_lock_set_state(bool state);

#endif /* KC71_MISC_H */
