// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_PORT_H
#define SGC_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

static inline int sgc_lock(void) {
    return 0;
}

static inline void sgc_unlock(int sgc_lock_state) {
    (void)sgc_lock_state;
}

#ifdef __cplusplus
}
#endif

#endif
