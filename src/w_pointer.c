#include "w_pointer.h"

#include "alloc.h"
#include "macros.h"

static void
handle_enter(void *data, struct wl_pointer *wl_pointer, u32 serial, struct wl_surface *surface, wl_fixed_t x,
        wl_fixed_t y) {
    unused(wl_pointer), unused(serial);

    struct w_pointer *pointer = data;
    pointer->surface = wl_surface_get_user_data(surface);
    pointer->x = wl_fixed_to_double(x);
    pointer->y = wl_fixed_to_double(y);

    if(pointer->impl->motion) {
        pointer->impl->motion(pointer->data, pointer->surface, pointer->x, pointer->y);
    }
}

static void
handle_leave(void *data, struct wl_pointer *wl_pointer, u32 serial, struct wl_surface *surface) {
    unused(wl_pointer), unused(serial), unused(surface);

    struct w_pointer *pointer = data;
    pointer->surface = NULL;
}

static void
handle_motion(void *data, struct wl_pointer *wl_pointer, u32 time, wl_fixed_t x, wl_fixed_t y) {
    unused(wl_pointer), unused(time);

    struct w_pointer *pointer = data;
    pointer->x = wl_fixed_to_double(x);
    pointer->y = wl_fixed_to_double(y);
    if(pointer->impl->motion) {
        pointer->impl->motion(pointer->data, pointer->surface, pointer->x, pointer->y);
    }
}

static void
handle_button(void *data, struct wl_pointer *wl_pointer, u32 serial, u32 time, u32 button, u32 state) {
    unused(data), unused(wl_pointer), unused(serial), unused(time), unused(button), unused(state);

    struct w_pointer *pointer = data;

    if(pointer->impl->click) {
        pointer->impl->click(pointer->data, pointer->surface, pointer->x, pointer->y, button, state);
    }
}

// todo: make a strategy so the best possible axis source is used, and only report that one in a unified format
static void
handle_axis(void *data, struct wl_pointer *pointer, u32 time, u32 axis, wl_fixed_t value) {
    unused(data), unused(pointer), unused(time), unused(axis), unused(value);
}

static void
handle_frame(void *data, struct wl_pointer *pointer) {
    unused(data), unused(pointer);
}

static void
handle_axis_source(void *data, struct wl_pointer *pointer, u32 axis_source) {
    unused(data), unused(pointer), unused(axis_source);
}

static void
handle_axis_stop(void *data, struct wl_pointer *pointer, u32 time, u32 axis) {
    unused(data), unused(pointer), unused(time), unused(axis);
}

static void
handle_axis_discrete(void *data, struct wl_pointer *pointer, u32 axis, i32 discrete) {
    unused(data), unused(pointer), unused(axis), unused(discrete);
}

static void
handle_axis_value120(void *data, struct wl_pointer *pointer, u32 axis, i32 value120) {
    unused(data), unused(pointer), unused(axis), unused(value120);
}

static void
handle_axis_relative_direction(void *data, struct wl_pointer *pointer, u32 axis, u32 direction) {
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

struct w_pointer *
w_pointer_create(struct w_connection *conn, struct w_pointer_impl *impl, void *data) {
    struct w_interface *interface = w_connection_get_interface(conn, "wl_pointer");
    if(interface == NULL) {
        return NULL;
    }

    struct w_pointer *pointer = alloc(sizeof(*pointer));
    pointer->wl_pointer =
            wl_registry_bind(conn->wl_registry, interface->name, &wl_pointer_interface, interface->version);
    pointer->impl = impl;
    pointer->data = data;

    wl_pointer_add_listener(pointer->wl_pointer, &pointer_listener, pointer);

    return pointer;
}

bool
w_pointer_has_relative_motion(struct w_pointer *pointer) {
    unused(pointer);

    // todo
    return false;
}

void
w_pointer_destroy(struct w_pointer *pointer) {
    wl_pointer_destroy(pointer->wl_pointer);
    free(pointer);
}
