// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 Red Hat, Inc.
 */
#include "xfs_platform.h"
#include "xfs_fs.h"
#include "xfs_shared.h"
#include "xfs_format.h"
#include "xfs_log_format.h"
#include "xfs_trans_resv.h"
#include "xfs_mount.h"
#include "xfs_inode.h"
#include "xfs_fsverity.h"
#include <linux/fsverity.h>
#include <linux/iomap.h>

struct kmem_cache *xfs_fsverity_ioend_cache;
mempool_t xfs_fsverity_ioend_pool;

#define XFS_FSVERITY_IOEND_POOL_MIN	128

/*
 * Back the fsverity ioend allocations with a mempool so that read I/O
 * completion always makes forward progress and cannot deadlock
 */
int
xfs_fsverity_init(void)
{
	return mempool_init_slab_pool(&xfs_fsverity_ioend_pool,
			XFS_FSVERITY_IOEND_POOL_MIN, xfs_fsverity_ioend_cache);
}

void
xfs_fsverity_exit(void)
{
	mempool_exit(&xfs_fsverity_ioend_pool);
}

bool
xfs_fsverity_is_file_data(
	const struct xfs_inode	*ip,
	loff_t			offset)
{
	return fsverity_active(VFS_IC(ip)) &&
			offset < xfs_fsverity_metadata_offset(ip);
}
