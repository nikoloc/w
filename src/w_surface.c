#include "w_surface.h"

#include <limits.h>

#include "alloc.h"
#include "ints.h"
#include "macros.h"
#include "time_util.h"

static void
handle_enter(void *data, struct wl_surface *wl_surface, struct wl_output *output) {
    unused(data), unused(wl_surface), unused(output);
}

static void
handle_leave(void *data, struct wl_surface *wl_surface, struct wl_output *output) {
    unused(data), unused(wl_surface), unused(output);
}

static void
handle_buffer_scale(void *data, struct wl_surface *wl_surface, i32 factor) {
    unused(wl_surface);

    struct w_surface *surface = data;
    // todo: override this with the fractional scale
    surface->scale = factor;
}

static void
handle_buffer_transform(void *data, struct wl_surface *wl_surface, u32 transform) {
    unused(data), unused(wl_surface), unused(transform);
}

static struct wl_surface_listener surface_listener = {
        .enter = handle_enter,
        .leave = handle_leave,
        .preferred_buffer_scale = handle_buffer_scale,
        .preferred_buffer_transform = handle_buffer_transform,
};
struct w_surface *
w_surface_create(struct w_connection *conn) {
    struct w_surface *surface = alloc(sizeof(*surface));
    surface->wl_surface = wl_compositor_create_surface(conn->wl_compositor);
    surface->scale = 1.0f;

    wl_surface_add_listener(surface->wl_surface, &surface_listener, surface);

    return surface;
}

void
w_surface_destroy(struct w_surface *surface) {
    wl_surface_destroy(surface->wl_surface);
    if(surface->frame_callback.source) {
        wl_callback_destroy(surface->frame_callback.source);
    }

    free(surface);
}

void
w_surface_set_buffer(struct w_surface *surface, struct w_buffer *buffer) {
    surface->buffer = buffer;

    wl_surface_damage_buffer(surface->wl_surface, 0, 0, INT32_MAX, INT32_MAX);
    wl_surface_attach(surface->wl_surface, buffer->wl_buffer, 0, 0);

    // todo: should we do this auto, or let the user do it explicitly?
    wl_surface_commit(surface->wl_surface);
}

static void
handle_frame(void *data, struct wl_callback *wl_callback, u32 callback_data) {
    unused(wl_callback), unused(callback_data);

    struct w_surface *surface = data;
    wl_callback_destroy(surface->frame_callback.source);
    surface->frame_callback.source = NULL;

    surface->frame_callback.func(surface->frame_callback.data, surface,
            time_now_ms() - surface->frame_callback.requested_at);
}

static const struct wl_callback_listener frame_listener = {
        .done = handle_frame,
};

void
w_surface_request_frame(struct w_surface *surface, w_surface_frame_callback_func callback, void *data) {
    if(surface->frame_callback.source) {
        // there is already a callback scheduled
        return;
    }

    surface->frame_callback.source = wl_surface_frame(surface->wl_surface);
    wl_callback_add_listener(surface->frame_callback.source, &frame_listener, surface);

    surface->frame_callback.func = callback;
    surface->frame_callback.data = data;
    surface->frame_callback.requested_at = time_now_ms();

    wl_surface_commit(surface->wl_surface);
}

void
w_surface_cancel_frame(struct w_surface *surface) {
    if(!surface->frame_callback.source) {
        return;
    }

    wl_callback_destroy(surface->frame_callback.source);
    surface->frame_callback.source = NULL;
}
