#include "w_connection.h"

#include <stdbool.h>
#include <string.h>

#include "alloc.h"
#include "ints.h"
#include "macros.h"

static void
registry_handle_global(void *data, struct wl_registry *registry, u32 name, const char *protocol, u32 version) {
    struct w_connection *conn = data;

    // we directly bind to some usual factory interfaces that should be accessable with just the connection, instead of
    // by creating an interface object
    if(strcmp(protocol, "wl_compositor") == 0) {
        conn->wl_compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
    } else if(strcmp(protocol, "wl_subcompositor") == 0) {
        conn->wl_subcompositor = wl_registry_bind(registry, name, &wl_subcompositor_interface, version);
    } else if(strcmp(protocol, "wl_seat") == 0) {
        conn->wl_seat = wl_registry_bind(registry, name, &wl_seat_interface, version);
    } else {
        // else add it to the list of interfaces, to be used later, either by using w's wrapper, or directly if w does
        // not implement such a wrapper
        struct w_interface *interface = alloc(sizeof(*interface));
        interface->name = name;
        interface->protocol = strdup(protocol);
        interface->version = version;

        list_insert(conn->interfaces.prev, &interface->link);
    }
}

static void
registry_handle_global_remove(void *data, struct wl_registry *registry, u32 name) {
    unused(data), unused(registry), unused(name);
}

static const struct wl_registry_listener registry_listener = {
        .global = registry_handle_global,
        .global_remove = registry_handle_global_remove,
};

static void
seat_handle_capabilities(void *data, struct wl_seat *seat, u32 capabilities) {
    unused(seat);

    struct w_connection *conn = data;
    conn->seat_capabilities = capabilities;
}

static void
seat_handle_name(void *data, struct wl_seat *seat, const char *name) {
    unused(data), unused(seat), unused(name);
}

static const struct wl_seat_listener seat_listener = {
        .capabilities = seat_handle_capabilities,
        .name = seat_handle_name,
};

struct w_connection *
w_connection_create(char *path) {
    struct wl_display *display = wl_display_connect(path);
    if(display == NULL) {
        return NULL;
    }

    struct w_connection *conn = alloc(sizeof(*conn));
    conn->wl_display = display;
    list_init(&conn->interfaces);

    conn->wl_registry = wl_display_get_registry(display);
    wl_registry_add_listener(conn->wl_registry, &registry_listener, conn);
    wl_display_roundtrip(display);

    if(conn->wl_seat) {
        wl_seat_add_listener(conn->wl_seat, &seat_listener, conn);
    }

    return conn;
}

void
w_connection_close(struct w_connection *conn) {
    conn->should_close = true;
}

void
w_connection_listen(struct w_connection *conn) {
    while(wl_display_dispatch(conn->wl_display) != -1 && !conn->should_close) {
        // do nothing
    }
}

void
w_connection_destroy(struct w_connection *conn) {
    list_for_each_safe(struct w_interface, iter, &conn->interfaces, link) {
        free(iter->protocol);
        free(iter);
    }

    wl_registry_destroy(conn->wl_registry);
    if(conn->wl_compositor != NULL) {
        wl_compositor_destroy(conn->wl_compositor);
    }
    if(conn->wl_subcompositor != NULL) {
        wl_subcompositor_destroy(conn->wl_subcompositor);
    }
    if(conn->wl_seat != NULL) {
        wl_seat_destroy(conn->wl_seat);
    }

    wl_display_disconnect(conn->wl_display);

    free(conn);
}

struct w_interface *
w_connection_get_interface(struct w_connection *conn, char *protocol) {
    list_for_each(struct w_interface, iter, &conn->interfaces, link) {
        if(strcmp(iter->protocol, protocol) == 0) {
            return iter;
        }
    }

    return NULL;
}
