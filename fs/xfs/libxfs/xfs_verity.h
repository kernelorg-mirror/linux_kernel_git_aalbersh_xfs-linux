// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 Red Hat, Inc.
 */
#ifndef __XFS_VERITY_H__
#define __XFS_VERITY_H__

#include "xfs_platform.h"
#include <linux/fsverity.h>

loff_t xfs_fsverity_metadata_offset(const struct xfs_inode *ip);

#endif	/* __XFS_VERITY_H__ */
