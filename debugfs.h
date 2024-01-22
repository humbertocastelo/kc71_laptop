// SPDX-License-Identifier: GPL-2.0
#ifndef KC71_DEBUGFS_H
#define KC71_DEBUGFS_H

#if IS_ENABLED(CONFIG_DEBUG_FS)

#include <linux/init.h>

int  __init kc71_debugfs_setup(void);
void        kc71_debugfs_cleanup(void);

#else

static inline int kc71_debugfs_setup(void)
{
	return 0;
}

static inline void kc71_debugfs_cleanup(void)
{

}

#endif

#endif /* KC71_DEBUGFS_H */
