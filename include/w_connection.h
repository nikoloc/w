#ifndef W_CONNECTION_H
#define W_CONNECTION_H

#include <stdbool.h>
#include <wayland-client-protocol.h>

#include "ints.h"
#include "list.h"

struct w_interface {
    int name;
    char *protocol;
    int version;

    struct list link;
};

struct w_connection {
    struct wl_display *wl_display;
    struct wl_registry *wl_registry;

    // these are some basic interfaces that i dont feel like wrapping explicitly
    struct wl_compositor *wl_compositor;
    struct wl_subcompositor *wl_subcompositor;

    struct wl_seat *wl_seat;
    u32 seat_capabilities;

    struct list interfaces;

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
