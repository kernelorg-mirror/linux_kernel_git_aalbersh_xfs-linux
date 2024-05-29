// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 Red Hat, Inc.
 */
#ifndef __XFS_FSVERITY_H__
#define __XFS_FSVERITY_H__

#include "xfs_platform.h"
#include "xfs_verity.h"
#include <linux/iomap.h>
#include <linux/fsverity.h>
#include <linux/mempool.h>

#ifdef CONFIG_FS_VERITY
extern const struct fsverity_operations xfs_fsverity_ops;
int xfs_fsverity_init(void);
void xfs_fsverity_exit(void);
bool xfs_fsverity_is_file_data(const struct xfs_inode *ip, loff_t offset);
#else
static inline int xfs_fsverity_init(void)
{
	return 0;
}
static inline void xfs_fsverity_exit(void)
{
}
static inline bool xfs_fsverity_is_file_data(const struct xfs_inode *ip,
					    loff_t offset)
{
	return false;
}
#endif	/* CONFIG_FS_VERITY */

struct xfs_fsverity_ioend {
	struct iomap_ioend	*ioend;
	struct work_struct	work;
};

extern struct kmem_cache *xfs_fsverity_ioend_cache;
extern mempool_t xfs_fsverity_ioend_pool;

#endif	/* __XFS_FSVERITY_H__ */
