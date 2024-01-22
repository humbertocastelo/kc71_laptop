// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_PR_H
#define KC71_PR_H

#define pr_fmt(fmt) KBUILD_MODNAME "/" KBUILD_BASENAME ": %s: " fmt, __func__

#include <linux/printk.h>

#endif /* KC71_PR_H */
