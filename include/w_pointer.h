#ifndef W_POINTER_H
#define W_POINTER_H

#include <stdbool.h>
#include <wayland-client-protocol.h>

#include "ints.h"
#include "w_connection.h"
#include "w_surface.h"

struct w_pointer_impl {
    void (*motion)(void *data, struct w_surface *surface, float x, float y);
    void (*click)(void *data, struct w_surface *surface, float x, float y, u32 button,
            enum wl_pointer_button_state state);
    void (*relative_motion)(void *data, struct w_surface *surface, float dx, float dy);
};

struct w_pointer {
    struct wl_pointer *wl_pointer;

    // current position of the pointer
    struct w_surface *surface;
    float x, y;

    struct w_pointer_impl *impl;
    void *data;
};

struct w_pointer *
w_pointer_create(struct w_connection *conn, struct w_pointer_impl *impl, void *data);

void
w_pointer_destroy(struct w_pointer *pointer);

bool
w_pointer_has_relative_motion(struct w_pointer *pointer);

#endif
