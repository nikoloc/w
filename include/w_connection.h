#ifndef W_CONNECTION_H
#define W_CONNECTION_H

#include <stdbool.h>
#include <wayland-client-protocol.h>
#include <wayland-util.h>

#include "cursor_shape_v1_protocol.h"
#include "pointer_constraints_unstable_v1_protocol.h"
#include "relative_pointer_unstable_v1_protocol.h"

struct w_interface {
    uint32_t name;
    char *protocol;
    int version;

    struct wl_list link;
};

struct w_connection {
    struct wl_display *display;
    struct wl_registry *registry;

    // these are some basic interfaces that we are currently binding in advance
    // todo: maybe bind only when its used for the first time
    struct wl_compositor *compositor;
    struct wl_subcompositor *subcompositor;
    struct wl_shm *shm;
    struct wp_cursor_shape_manager_v1 *cursor_shape_manager;
    struct zwp_relative_pointer_manager_v1 *relative_pointer_manager;
    struct zwp_pointer_constraints_v1 *pointer_constraints_manager;

    struct wl_seat *seat;
    uint32_t seat_capabilities;

    struct w_output_manager *output_manager;

    struct wl_list interfaces;

    bool should_close;
};

struct w_connection *
w_connection_create(char *path);

void
w_connection_listen(struct w_connection *conn);

void
w_connection_close(struct w_connection *conn);

void
w_connection_destroy(struct w_connection *connection);

struct w_interface *
w_connection_get_interface(struct w_connection *conn, char *protocol);

#endif
