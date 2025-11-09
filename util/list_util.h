#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>
#include <wayland-util.h>

static inline int
wl_list_is_first(struct wl_list *list, struct wl_list *elm) {
    return list->prev == elm;
}

static inline int
wl_list_is_last(struct wl_list *list, struct wl_list *elm) {
    return list->next == elm;
}

#endif
