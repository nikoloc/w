#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

struct list {
    struct list *prev;
    struct list *next;
};

static inline void
list_init(struct list *list) {
    list->prev = list;
    list->next = list;
}

static inline void
list_insert(struct list *list, struct list *elm) {
    elm->prev = list;
    elm->next = list->next;
    list->next = elm;
    elm->next->prev = elm;
}

static inline void
list_remove(struct list *elm) {
    elm->prev->next = elm->next;
    elm->next->prev = elm->prev;
    elm->next = NULL;
    elm->prev = NULL;
}

static inline int
list_length(struct list *list) {
    int count = 0;
    struct list *e = list->next;
    while(e != list) {
        e = e->next;
        count++;
    }

    return count;
}

static inline bool
list_is_empty(struct list *list) {
    return list->next == list;
}

static inline bool
list_is_first(struct list *list, struct list *elm) {
    return list->prev == elm;
}

static inline bool
list_is_last(struct list *list, struct list *elm) {
    return list->next == elm;
}

static inline void
list_insert_list(struct list *list, struct list *other) {
    if(list_is_empty(other))
        return;

    other->next->prev = list;
    other->prev->next = list->next;
    list->next->prev = other->prev;
    list->next = other->next;
}

#define container_of(ptr, type, member) (type *)((char *)(ptr) - offsetof(type, member))

#define list_for_each(type, it, head, member)                                       \
    for(type *it = container_of((head)->next, type, member); &it->member != (head); \
            it = container_of(it->member.next, type, member))

#define list_for_each_safe(type, it, head, member)                                                                    \
    for(type *it = container_of((head)->next, type, member), *it##_tmp = container_of(it->member.next, type, member); \
            &it->member != (head); it = it##_tmp, it##_tmp = container_of(it->member.next, type, member))

#define list_for_each_reverse(type, it, head, member)                               \
    for(type *it = container_of((head)->prev, type, member); &it->member != (head); \
            it = container_of(it->member.prev, type, member))

#define list_for_each_reverse_safe(type, it, head, member)                                                            \
    for(type *it = container_of((head)->prev, type, member), *it##_tmp = container_of(it->member.prev, type, member); \
            &it->member != (head); it = it##_tmp, it##_tmp = container_of(it->member.prev, type, member))

#endif
