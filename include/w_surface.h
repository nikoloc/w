#ifndef W_SURFACE_H
#define W_SURFACE_H

#include <wayland-client-protocol.h>

#include "w_buffer.h"
#include "w_connection.h"

struct w_surface;
typedef void (*w_surface_frame_callback_func)(struct w_surface *surface, float dt);

struct w_surface {
    struct wl_surface *wl_surface;

    // may be NULL
    struct w_buffer *buffer;

    struct {
        struct wl_callback *source;
        w_surface_frame_callback_func func;
        uint32_t requested_at;
    } frame_callback;

    int width, height;
    float scale;

    // free data field
    void *data;
};

struct w_surface *
w_surface_create(struct w_connection *connection);

void
w_surface_destroy(struct w_surface *surface);

void
w_surface_request_frame(struct w_surface *surface, w_surface_frame_callback_func callback);

void
w_surface_cancel_frame(struct w_surface *surface);

void
w_surface_set_buffer(struct w_surface *surface, struct w_buffer *buffer);

void
w_surface_commit(struct w_surface *surface);

#endif
