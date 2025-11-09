#include "w_connection.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "macros.h"
#include "w_output.h"

static void
destroy_interface(struct w_interface *interface) {
    free(interface->protocol);
    free(interface);
}

static void
registry_handle_global(void *data, struct wl_registry *registry, uint32_t name, const char *protocol,
        uint32_t version) {
    struct w_connection *conn = data;

    printf("%s\n", protocol);

    struct w_interface *interface = calloc(1, sizeof(*interface));
    if(!interface) {
        return;
    }

    interface->name = name;
    interface->protocol = strdup(protocol);
    interface->version = version;

    wl_list_insert(conn->interfaces.prev, &interface->link);

    // we directly bind to some usual factory interfaces that should be accessable with just the connection object
    if(strcmp(protocol, "wl_compositor") == 0) {
        conn->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
    } else if(strcmp(protocol, "wl_subcompositor") == 0) {
        conn->subcompositor = wl_registry_bind(registry, name, &wl_subcompositor_interface, version);
    } else if(strcmp(protocol, "wl_shm") == 0) {
        conn->shm = wl_registry_bind(registry, name, &wl_shm_interface, version);
    } else if(strcmp(protocol, "wl_seat") == 0) {
        conn->seat = wl_registry_bind(registry, name, &wl_seat_interface, version);
    } else if(strcmp(protocol, "wp_cursor_shape_manager_v1") == 0) {
        conn->cursor_shape_manager = wl_registry_bind(registry, name, &wp_cursor_shape_manager_v1_interface, version);
    } else if(strcmp(protocol, "zwp_relative_pointer_manager_v1") == 0) {
        conn->relative_pointer_manager =
                wl_registry_bind(registry, name, &zwp_relative_pointer_manager_v1_interface, version);
    } else if(strcmp(protocol, "zwp_pointer_constraints_v1") == 0) {
        conn->pointer_constraints_manager =
                wl_registry_bind(registry, name, &zwp_pointer_constraints_v1_interface, version);
    } else if(strcmp(protocol, "wl_output") == 0 && conn->output_manager) {
        struct w_output *output = w_output_create(conn, interface);
        wl_list_insert(&conn->output_manager->outputs, &output->link);

        // if there is a handler call it
        if(conn->output_manager->listener && conn->output_manager->listener->new_output) {
            conn->output_manager->listener->new_output(conn->output_manager, output);
        }
    }
}

static void
registry_handle_global_remove(void *data, struct wl_registry *registry, uint32_t name) {
    unused(registry);

    struct w_connection *conn = data;

    struct w_interface *interface, *interface_temp;
    wl_list_for_each_safe(interface, interface_temp, &conn->interfaces, link) {
        if(interface->name == name) {
            wl_list_remove(&interface->link);

            if(conn->output_manager && strcmp(interface->protocol, "wl_output") == 0) {
                // if its an output and the user let us manage it through the `w_output_manager` we find it, remove
                // it from the list and call the handler if provided
                struct w_output *output, *output_temp;
                wl_list_for_each_safe(output, output_temp, &conn->output_manager->outputs, link) {
                    if(interface->name == output->name) {
                        wl_list_remove(&output->link);
                        w_output_destroy(output);
                    }
                }
            }

            destroy_interface(interface);
            return;
        }
    }
}

static const struct wl_registry_listener registry_listener = {
        .global = registry_handle_global,
        .global_remove = registry_handle_global_remove,
};

static void
seat_handle_capabilities(void *data, struct wl_seat *seat, uint32_t capabilities) {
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
    if(!display) {
        goto err;
    }

    struct w_connection *conn = calloc(1, sizeof(*conn));
    if(!conn) {
        goto err_conn;
    }

    conn->display = display;
    wl_list_init(&conn->interfaces);

    conn->registry = wl_display_get_registry(display);
    wl_registry_add_listener(conn->registry, &registry_listener, conn);
    wl_display_roundtrip(display);

    if(conn->seat) {
        wl_seat_add_listener(conn->seat, &seat_listener, conn);
    }

    return conn;

err_conn:
    wl_display_disconnect(display);
err:
    return NULL;
}

void
w_connection_close(struct w_connection *conn) {
    conn->should_close = true;
}

void
w_connection_listen(struct w_connection *conn) {
    while(wl_display_dispatch(conn->display) != -1 && !conn->should_close) {
        // do nothing
    }
}

void
w_connection_destroy(struct w_connection *conn) {
    struct w_interface *interface, *interface_temp;
    wl_list_for_each_safe(interface, interface_temp, &conn->interfaces, link) {
        free(interface->protocol);
        free(interface);
    }

    wl_registry_destroy(conn->registry);
    if(conn->compositor) {
        wl_compositor_destroy(conn->compositor);
    }
    if(conn->subcompositor) {
        wl_subcompositor_destroy(conn->subcompositor);
    }
    if(conn->seat) {
        wl_seat_destroy(conn->seat);
    }
    if(conn->shm) {
        wl_shm_destroy(conn->shm);
    }
    if(conn->cursor_shape_manager) {
        wp_cursor_shape_manager_v1_destroy(conn->cursor_shape_manager);
    }
    if(conn->relative_pointer_manager) {
        zwp_relative_pointer_manager_v1_destroy(conn->relative_pointer_manager);
    }
    if(conn->pointer_constraints_manager) {
        zwp_pointer_constraints_v1_destroy(conn->pointer_constraints_manager);
    }

    wl_display_disconnect(conn->display);
    free(conn);
}

struct w_interface *
w_connection_get_interface(struct w_connection *conn, char *protocol) {
    struct w_interface *interface;
    wl_list_for_each(interface, &conn->interfaces, link) {
        if(strcmp(interface->protocol, protocol) == 0) {
            return interface;
        }
    }

    return NULL;
}
