#ifndef W_POINTER_H
#define W_POINTER_H

#include <stdbool.h>
#include <wayland-client-protocol.h>

#include "cursor_shape_v1_protocol.h"
#include "pointer_constraints_unstable_v1_protocol.h"
#include "relative_pointer_unstable_v1_protocol.h"
#include "w_connection.h"
#include "w_surface.h"

struct w_pointer;

struct w_pointer_listener {
    void (*enter)(struct w_pointer *pointer, struct w_surface *surface, float x, float y);
    void (*leave)(struct w_pointer *pointer, struct w_surface *surface);
    void (*motion)(struct w_pointer *pointer, struct w_surface *surface, float x, float y);
    void (*click)(struct w_pointer *pointer, struct w_surface *surface, float x, float y, uint32_t button,
            enum wl_pointer_button_state state);
    void (*relative_motion)(struct w_pointer *pointer, struct w_surface *surface, float dx, float dy, float dx_unaccel,
            float dy_unaccel);

    void (*axis)(struct w_pointer *pointer, float axis_x, float axis_y);
};

struct w_pointer {
    struct wl_pointer *wl_pointer;
    struct zwp_relative_pointer_v1 *relative_pointer;
    struct wp_cursor_shape_device_v1 *cursor_shape;
    struct zwp_locked_pointer_v1 *lock;

    struct w_pointer_listener *listener;

    struct w_connection *conn;

    // current position of the pointer
    struct w_surface *surface;
    float x, y;

    float axis_x, axis_y;

    uint32_t last_enter_serial;

    // free data field
    void *data;
};

struct w_pointer *
w_pointer_create(struct w_connection *conn);

void
w_pointer_add_listener(struct w_pointer *pointer, struct w_pointer_listener *listener);

void
w_pointer_destroy(struct w_pointer *pointer);

bool
w_pointer_has_relative_motion(struct w_pointer *pointer);

bool
w_pointer_has_server_cursors(struct w_pointer *pointer);

void
w_pointer_set_server_cursor(struct w_pointer *pointer, enum wp_cursor_shape_device_v1_shape shape);

void
w_pointer_set_cursor_surface(struct w_pointer *pointer, struct w_surface *surface, int hotspot_x, int hotspot_y);

void
w_pointer_hide_cursor(struct w_pointer *pointer);

bool
w_pointer_can_be_locked(struct w_pointer *pointer);

// `x` and `y` is the position of the pointer to be locked at, relative to the current focused surface. if -1 is passed
// the current pointer position will be used
void
w_pointer_lock(struct w_pointer *pointer, int x, int y);

void
w_pointer_unlock(struct w_pointer *pointer);

#endif
