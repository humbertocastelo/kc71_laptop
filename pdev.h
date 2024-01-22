// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_PDEV_H
#define KC71_PDEV_H

#include <linux/init.h>
#include <linux/platform_device.h>

/* ========================================================================== */

extern struct platform_device *kc71_platform_dev;

/* ========================================================================== */

int  __init kc71_pdev_setup(void);
void        kc71_pdev_cleanup(void);

#endif /* KC71_PDEV_H */
