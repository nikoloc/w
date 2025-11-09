#include "w_pointer.h"

#include <wayland-util.h>

#include "macros.h"

static void
handle_enter(void *data, struct wl_pointer *wl_pointer, uint32_t serial, struct wl_surface *surface, wl_fixed_t x,
        wl_fixed_t y) {
    unused(wl_pointer);

    struct w_pointer *pointer = data;
    pointer->surface = wl_surface_get_user_data(surface);
    pointer->last_enter_serial = serial;
    pointer->x = wl_fixed_to_double(x);
    pointer->y = wl_fixed_to_double(y);

    if(pointer->listener && pointer->listener->enter) {
        pointer->listener->enter(pointer, pointer->surface, pointer->x, pointer->y);
    }
}

static void
handle_leave(void *data, struct wl_pointer *wl_pointer, uint32_t serial, struct wl_surface *surface) {
    unused(wl_pointer), unused(serial), unused(surface);

    struct w_pointer *pointer = data;
    pointer->surface = NULL;
    pointer->last_enter_serial = 0;

    if(pointer->listener && pointer->listener->leave) {
        pointer->listener->leave(pointer, pointer->surface);
    }
}

static void
handle_motion(void *data, struct wl_pointer *wl_pointer, uint32_t time, wl_fixed_t x, wl_fixed_t y) {
    unused(wl_pointer), unused(time);

    struct w_pointer *pointer = data;
    pointer->x = wl_fixed_to_double(x);
    pointer->y = wl_fixed_to_double(y);

    if(pointer->listener && pointer->listener->motion) {
        pointer->listener->motion(pointer, pointer->surface, pointer->x, pointer->y);
    }
}

static void
handle_button(void *data, struct wl_pointer *wl_pointer, uint32_t serial, uint32_t time, uint32_t button,
        uint32_t state) {
    unused(data), unused(wl_pointer), unused(serial), unused(time), unused(button), unused(state);

    struct w_pointer *pointer = data;

    if(pointer->listener && pointer->listener->click) {
        pointer->listener->click(pointer, pointer->surface, pointer->x, pointer->y, button, state);
    }
}

static void
handle_axis(void *data, struct wl_pointer *wl_pointer, uint32_t time, uint32_t axis, wl_fixed_t value) {
    unused(wl_pointer), unused(time);

    struct w_pointer *pointer = data;
    if(axis == WL_POINTER_AXIS_VERTICAL_SCROLL) {
        pointer->axis_y += wl_fixed_to_double(value);
    } else {
        pointer->axis_x += wl_fixed_to_double(value);
    }
}

static void
handle_frame(void *data, struct wl_pointer *wl_pointer) {
    unused(wl_pointer);

    struct w_pointer *pointer = data;

    if((pointer->axis_x != 0 || pointer->axis_y != 0) && pointer->listener && pointer->listener->axis) {
        pointer->listener->axis(pointer, pointer->axis_x, pointer->axis_y);
        pointer->axis_x = pointer->axis_y = 0;
    }
}

static void
handle_axis_source(void *data, struct wl_pointer *pointer, uint32_t axis_source) {
    unused(data), unused(pointer), unused(axis_source);
}

static void
handle_axis_stop(void *data, struct wl_pointer *pointer, uint32_t time, uint32_t axis) {
    unused(data), unused(pointer), unused(time), unused(axis);
}

static void
handle_axis_discrete(void *data, struct wl_pointer *pointer, uint32_t axis, int32_t discrete) {
    unused(data), unused(pointer), unused(axis), unused(discrete);
}

static void
handle_axis_value120(void *data, struct wl_pointer *pointer, uint32_t axis, int32_t value120) {
    unused(data), unused(pointer), unused(axis), unused(value120);
}

static void
handle_axis_relative_direction(void *data, struct wl_pointer *pointer, uint32_t axis, uint32_t direction) {
    unused(data), unused(pointer), unused(axis), unused(direction);
}

static const struct wl_pointer_listener pointer_listener = {
        .enter = handle_enter,
        .leave = handle_leave,
        .motion = handle_motion,
        .button = handle_button,
        .axis = handle_axis,
        .frame = handle_frame,
        .axis_source = handle_axis_source,
        .axis_stop = handle_axis_stop,
        .axis_discrete = handle_axis_discrete,
        .axis_value120 = handle_axis_value120,
        .axis_relative_direction = handle_axis_relative_direction,
};

void
handle_relative_motion(void *data, struct zwp_relative_pointer_v1 *zwp_relative_pointer_v1, uint32_t utime_hi,
        uint32_t utime_lo, wl_fixed_t dx, wl_fixed_t dy, wl_fixed_t dx_unaccel, wl_fixed_t dy_unaccel) {
    unused(zwp_relative_pointer_v1), unused(utime_hi), unused(utime_lo);
    struct w_pointer *pointer = data;

    if(pointer->listener && pointer->listener->relative_motion) {
        pointer->listener->relative_motion(pointer, pointer->surface, dx, dy, dx_unaccel, dy_unaccel);
    }
}

static struct zwp_relative_pointer_v1_listener relative_pointer_listener = {
        .relative_motion = handle_relative_motion,
};

struct w_pointer *
w_pointer_create(struct w_connection *conn) {
    if(!conn->seat || conn->seat_capabilities & WL_SEAT_CAPABILITY_POINTER) {
        return NULL;
    }

    struct w_pointer *pointer = calloc(1, sizeof(*pointer));
    if(!pointer) {
        return NULL;
    }

    pointer->conn = conn;
    pointer->wl_pointer = wl_seat_get_pointer(conn->seat);
    if(conn->cursor_shape_manager) {
        pointer->cursor_shape = wp_cursor_shape_manager_v1_get_pointer(conn->cursor_shape_manager, pointer->wl_pointer);
    }
    if(conn->relative_pointer_manager) {
        pointer->relative_pointer = zwp_relative_pointer_manager_v1_get_relative_pointer(conn->relative_pointer_manager,
                pointer->wl_pointer);
        zwp_relative_pointer_v1_add_listener(pointer->relative_pointer, &relative_pointer_listener, pointer);
    }

    wl_pointer_add_listener(pointer->wl_pointer, &pointer_listener, pointer);

    return pointer;
}

void
w_pointer_add_listener(struct w_pointer *pointer, struct w_pointer_listener *listener) {
    pointer->listener = listener;
}

bool
w_pointer_has_relative_motion(struct w_pointer *pointer) {
    return pointer->relative_pointer;
}

bool
w_pointer_has_server_cursors(struct w_pointer *pointer) {
    return pointer->cursor_shape;
}

void
w_pointer_set_server_cursor(struct w_pointer *pointer, enum wp_cursor_shape_device_v1_shape shape) {
    if(!w_pointer_has_server_cursors(pointer) || !pointer->last_enter_serial) {
        return;
    }

    wp_cursor_shape_device_v1_set_shape(pointer->cursor_shape, pointer->last_enter_serial, shape);
}

void
w_pointer_set_cursor_surface(struct w_pointer *pointer, struct w_surface *surface, int hotspot_x, int hotspot_y) {
    if(!pointer->surface) {
        return;
    }

    wl_pointer_set_cursor(pointer->wl_pointer, pointer->last_enter_serial, surface->wl_surface, hotspot_x, hotspot_y);
}

void
w_pointer_hide_cursor(struct w_pointer *pointer) {
    if(!pointer->surface) {
        return;
    }

    wl_pointer_set_cursor(pointer->wl_pointer, pointer->last_enter_serial, NULL, 0, 0);
}

bool
w_pointer_can_be_locked(struct w_pointer *pointer) {
    return pointer->conn->pointer_constraints_manager;
}
void
handle_locked(void *data, struct zwp_locked_pointer_v1 *zwp_locked_pointer_v1) {
    unused(data), unused(zwp_locked_pointer_v1);
}

void
handle_unlocked(void *data, struct zwp_locked_pointer_v1 *zwp_locked_pointer_v1) {
    unused(zwp_locked_pointer_v1);

    struct w_pointer *pointer = data;
    zwp_locked_pointer_v1_destroy(pointer->lock);
    pointer->lock = NULL;
}

static struct zwp_locked_pointer_v1_listener lock_listener = {
        .locked = handle_locked,
        .unlocked = handle_unlocked,
};

void
w_pointer_lock(struct w_pointer *pointer, int x, int y) {
    if(!pointer->surface || pointer->lock) {
        return;
    }

    pointer->lock = zwp_pointer_constraints_v1_lock_pointer(pointer->conn->pointer_constraints_manager,
            pointer->surface->wl_surface, pointer->wl_pointer, NULL, ZWP_POINTER_CONSTRAINTS_V1_LIFETIME_ONESHOT);
    if(x != -1) {
        zwp_locked_pointer_v1_set_cursor_position_hint(pointer->lock, wl_fixed_from_double(x), wl_fixed_from_double(y));
    }
    zwp_locked_pointer_v1_add_listener(pointer->lock, &lock_listener, pointer);

    wl_surface_commit(pointer->surface->wl_surface);
}

void
w_pointer_unlock(struct w_pointer *pointer) {
    if(!pointer->lock) {
        return;
    }

    zwp_locked_pointer_v1_destroy(pointer->lock);
    pointer->lock = NULL;
}

void
w_pointer_destroy(struct w_pointer *pointer) {
    if(pointer->cursor_shape) {
        wp_cursor_shape_device_v1_destroy(pointer->cursor_shape);
    }
    if(pointer->relative_pointer) {
        zwp_relative_pointer_v1_destroy(pointer->relative_pointer);
    }
    if(pointer->lock) {
        zwp_locked_pointer_v1_destroy(pointer->lock);
    }

    wl_pointer_destroy(pointer->wl_pointer);
    free(pointer);
}
