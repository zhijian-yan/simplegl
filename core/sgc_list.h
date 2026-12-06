// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_LIST_H
#define SGC_LIST_H

#include "sgc_types.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define sgc_container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#define SGC_LIST_HEAD_INIT(name) {&(name), &(name)}
#define SGC_LIST_HEAD(name)      struct sgc_list_head name = SGC_LIST_HEAD_INIT(name)

static inline void sgc_init_list_head(struct sgc_list_head *list) {
    list->next = list;
    list->prev = list;
}

static inline void sgc_list_add_internal(struct sgc_list_head *node,
                                         struct sgc_list_head *prev,
                                         struct sgc_list_head *next) {
    next->prev = node;
    node->next = next;
    node->prev = prev;
    prev->next = node;
}

static inline void sgc_list_add(struct sgc_list_head *node,
                                struct sgc_list_head *head) {
    sgc_list_add_internal(node, head, head->next);
}

static inline void sgc_list_add_tail(struct sgc_list_head *node,
                                     struct sgc_list_head *head) {
    sgc_list_add_internal(node, head->prev, head);
}

static inline void sgc_list_del_internal(struct sgc_list_head *prev,
                                         struct sgc_list_head *next) {
    next->prev = prev;
    prev->next = next;
}

static inline void sgc_list_del(struct sgc_list_head *entry) {
    sgc_list_del_internal(entry->prev, entry->next);
    entry->next = entry;
    entry->prev = entry;
}

static inline int sgc_list_is_first(const struct sgc_list_head *list,
                                    const struct sgc_list_head *head) {
    return list->prev == head;
}

static inline int sgc_list_is_last(const struct sgc_list_head *list,
                                   const struct sgc_list_head *head) {
    return list->next == head;
}

static inline int sgc_list_is_head(const struct sgc_list_head *list,
                                   const struct sgc_list_head *head) {
    return list == head;
}

static inline int sgc_list_empty(const struct sgc_list_head *head) {
    return head->next == head;
}

#define sgc_list_entry(ptr, type, member) sgc_container_of(ptr, type, member)

#define sgc_list_first_entry(ptr, type, member) \
    sgc_list_entry((ptr)->next, type, member)

#define sgc_list_last_entry(ptr, type, member) \
    sgc_list_entry((ptr)->prev, type, member)

#define sgc_list_next_entry(pos, type, member) \
    sgc_list_entry((pos)->member.next, type, member)

#define sgc_list_prev_entry(pos, type, member) \
    sgc_list_entry((pos)->member.prev, type, member)

#define sgc_list_for_each(pos, head) \
    for (pos = (head)->next; !sgc_list_is_head(pos, (head)); pos = pos->next)

#define sgc_list_for_each_safe(pos, n, head)                                \
    for (pos = (head)->next, n = pos->next; !sgc_list_is_head(pos, (head)); \
         pos = n, n = pos->next)

#define sgc_list_entry_is_head(pos, head, member) \
    sgc_list_is_head(&pos->member, (head))

#define sgc_list_for_each_entry(pos, type, head, member) \
    for (pos = sgc_list_first_entry(head, type, member); \
         !sgc_list_entry_is_head(pos, head, member);     \
         pos = sgc_list_next_entry(pos, type, member))

#ifdef __cplusplus
}
#endif

#endif
