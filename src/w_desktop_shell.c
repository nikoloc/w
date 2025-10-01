#include "w_desktop_shell.h"

#include "alloc.h"
#include "macros.h"

static void
handle_surface_configure(void *data, struct xdg_surface *xdg_surface, u32 serial) {
    struct w_toplevel *toplevel = data;

    xdg_surface_ack_configure(xdg_surface, serial);
    if(toplevel->pending_width != toplevel->width || toplevel->pending_height != toplevel->height) {
        toplevel->width = toplevel->pending_width;
        toplevel->height = toplevel->pending_height;

        if(toplevel->impl->resize) {
            toplevel->impl->resize(toplevel->data, toplevel, toplevel->width, toplevel->height);
        }
    }
}

static const struct xdg_surface_listener surface_listener = {
        .configure = handle_surface_configure,
};

static void
handle_toplevel_configure(void *data, struct xdg_toplevel *xdg_toplevel, i32 width, i32 height,
        struct wl_array *states) {
    unused(data), unused(xdg_toplevel), unused(states);

    struct w_toplevel *toplevel = data;

    toplevel->pending_width = width == 0 ? toplevel->default_width == 0 ? 1024 : toplevel->default_width : width;
    toplevel->pending_height = height == 0 ? toplevel->default_height == 0 ? 1024 : toplevel->default_height : height;
}

static void
handle_toplevel_configure_bounds(void *data, struct xdg_toplevel *xdg_toplevel, i32 width, i32 height) {
    unused(data), unused(xdg_toplevel), unused(width), unused(height);
}

static void
handle_toplevel_close(void *data, struct xdg_toplevel *xdg_toplevel) {
    unused(xdg_toplevel);

    struct w_toplevel *toplevel = data;
    if(toplevel->impl->close) {
        toplevel->impl->close(toplevel->data, toplevel);
    }
}

static void
handle_toplevel_wm_capabilities(void *data, struct xdg_toplevel *xdg_toplevel, struct wl_array *capabilities) {
    unused(data), unused(xdg_toplevel), unused(capabilities);
}

static const struct xdg_toplevel_listener xdg_toplevel_listener = {
        .configure = handle_toplevel_configure,
        .configure_bounds = handle_toplevel_configure_bounds,
        .close = handle_toplevel_close,
        .wm_capabilities = handle_toplevel_wm_capabilities,
};

static void
handle_ping(void *data, struct xdg_wm_base *xdg_wm_base, u32 serial) {
    unused(xdg_wm_base);

    struct w_desktop_shell *shell = data;
    xdg_wm_base_pong(shell->xdg_shell, serial);
}

static struct xdg_wm_base_listener xdg_wm_base_listener = {
        .ping = handle_ping,
};

struct w_desktop_shell *
w_desktop_shell_create(struct w_connection *conn) {
    struct w_interface *interface = w_connection_get_interface(conn, "xdg_wm_base");
    if(interface == NULL) {
        return NULL;
    }

    struct w_desktop_shell *shell = alloc(sizeof(*shell));
    shell->xdg_shell = wl_registry_bind(conn->wl_registry, interface->name, &xdg_wm_base_interface, interface->version);
    xdg_wm_base_add_listener(shell->xdg_shell, &xdg_wm_base_listener, shell);

    return shell;
}

void
w_desktop_shell_destroy(struct w_desktop_shell *shell) {
    xdg_wm_base_destroy(shell->xdg_shell);

    free(shell);
}

struct w_toplevel *
w_toplevel_create(struct w_desktop_shell *shell, struct w_surface *surface, struct w_toplevel_impl *impl, void *data) {
    struct w_toplevel *toplevel = alloc(sizeof(*toplevel));

    toplevel->surface = surface;
    toplevel->shell = shell;
    toplevel->impl = impl;
    toplevel->data = data;

    toplevel->xdg_surface = xdg_wm_base_get_xdg_surface(shell->xdg_shell, surface->wl_surface);
    xdg_surface_add_listener(toplevel->xdg_surface, &surface_listener, toplevel);
    toplevel->xdg_toplevel = xdg_surface_get_toplevel(toplevel->xdg_surface);
    xdg_toplevel_add_listener(toplevel->xdg_toplevel, &xdg_toplevel_listener, toplevel);

    wl_surface_commit(surface->wl_surface);

    return toplevel;
}

void
w_toplevel_destroy(struct w_toplevel *toplevel) {
    xdg_toplevel_destroy(toplevel->xdg_toplevel);
    xdg_surface_destroy(toplevel->xdg_surface);

    free(toplevel);
}
