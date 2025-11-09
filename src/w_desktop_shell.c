#include "w_desktop_shell.h"

#include "macros.h"

static void
handle_surface_configure(void *data, struct xdg_surface *xdg_surface, uint32_t serial) {
    xdg_surface_ack_configure(xdg_surface, serial);

    struct w_toplevel *toplevel = data;

    toplevel->current = toplevel->pending;
    if(toplevel->listener && toplevel->listener->configure) {
        toplevel->listener->configure(toplevel);
    }
}

static const struct xdg_surface_listener surface_listener = {
        .configure = handle_surface_configure,
};

static void
handle_toplevel_configure(void *data, struct xdg_toplevel *xdg_toplevel, int32_t width, int32_t height,
        struct wl_array *states) {
    unused(xdg_toplevel);

    struct w_toplevel *toplevel = data;

    toplevel->pending.width = width == 0 ? toplevel->default_width == 0 ? 1024 : toplevel->default_width : width;
    toplevel->pending.height = height == 0 ? toplevel->default_height == 0 ? 576 : toplevel->default_height : height;

    uint32_t *state;
    wl_array_for_each(state, states) {
        switch(*state) {
            case XDG_TOPLEVEL_STATE_MAXIMIZED:
                toplevel->pending.is_maximized = true;
                break;
            case XDG_TOPLEVEL_STATE_FULLSCREEN:
                toplevel->pending.is_fullscreen = true;
                break;
            case XDG_TOPLEVEL_STATE_RESIZING:
                toplevel->pending.is_resizing = true;
                break;
            case XDG_TOPLEVEL_STATE_ACTIVATED:
                toplevel->pending.is_activated = true;
                break;
            case XDG_TOPLEVEL_STATE_TILED_LEFT:
                toplevel->pending.is_tiled_left = true;
                break;
            case XDG_TOPLEVEL_STATE_TILED_RIGHT:
                toplevel->pending.is_tiled_right = true;
                break;
            case XDG_TOPLEVEL_STATE_TILED_TOP:
                toplevel->pending.is_tiled_top = true;
                break;
            case XDG_TOPLEVEL_STATE_TILED_BOTTOM:
                toplevel->pending.is_tiled_bottom = true;
                break;
            case XDG_TOPLEVEL_STATE_SUSPENDED:
                toplevel->pending.is_suspended = true;
                break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_LEFT:
                toplevel->pending.is_constrained_left = true;
                break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_RIGHT:
                toplevel->pending.is_constrained_right = true;
                break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_TOP:
                toplevel->pending.is_constrained_top = true;
                break;
            case XDG_TOPLEVEL_STATE_CONSTRAINED_BOTTOM:
                toplevel->pending.is_constrained_bottom = true;
                break;
        }
    }
}

static void
handle_toplevel_configure_bounds(void *data, struct xdg_toplevel *xdg_toplevel, int32_t width, int32_t height) {
    unused(data), unused(xdg_toplevel);

    struct w_toplevel *toplevel = data;

    toplevel->pending.bounds_width = width;
    toplevel->pending.bounds_height = height;
}

static void
handle_toplevel_close(void *data, struct xdg_toplevel *xdg_toplevel) {
    unused(xdg_toplevel);

    struct w_toplevel *toplevel = data;
    if(toplevel->listener && toplevel->listener->close) {
        toplevel->listener->close(toplevel);
    }
}

static void
handle_toplevel_wm_capabilities(void *data, struct xdg_toplevel *xdg_toplevel, struct wl_array *capabilities) {
    unused(data), unused(xdg_toplevel), unused(capabilities);

    struct w_toplevel *toplevel = data;

    uint32_t *cap;
    wl_array_for_each(cap, capabilities) {
        switch(*cap) {
            case XDG_TOPLEVEL_WM_CAPABILITIES_WINDOW_MENU:
                toplevel->pending.can_have_window_menu = true;
                break;
            case XDG_TOPLEVEL_WM_CAPABILITIES_MAXIMIZE:
                toplevel->pending.can_be_maximized = true;
                break;
            case XDG_TOPLEVEL_WM_CAPABILITIES_FULLSCREEN:
                toplevel->pending.can_be_fullscreened = true;
                break;
            case XDG_TOPLEVEL_WM_CAPABILITIES_MINIMIZE:
                toplevel->pending.can_be_minimized = true;
                break;
        }
    }
}

static const struct xdg_toplevel_listener xdg_toplevel_listener = {
        .configure = handle_toplevel_configure,
        .configure_bounds = handle_toplevel_configure_bounds,
        .close = handle_toplevel_close,
        .wm_capabilities = handle_toplevel_wm_capabilities,
};

static void
handle_ping(void *data, struct xdg_wm_base *xdg_wm_base, uint32_t serial) {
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

    struct w_desktop_shell *shell = calloc(1, sizeof(*shell));
    if(!shell) {
        return NULL;
    }

    shell->xdg_shell = wl_registry_bind(conn->registry, interface->name, &xdg_wm_base_interface, interface->version);
    xdg_wm_base_add_listener(shell->xdg_shell, &xdg_wm_base_listener, shell);

    return shell;
}

void
w_desktop_shell_destroy(struct w_desktop_shell *shell) {
    xdg_wm_base_destroy(shell->xdg_shell);

    free(shell);
}

struct w_toplevel *
w_toplevel_create(struct w_desktop_shell *shell, struct w_surface *surface) {
    struct w_toplevel *toplevel = calloc(1, sizeof(*toplevel));
    if(!toplevel) {
        return NULL;
    }

    toplevel->surface = surface;
    toplevel->shell = shell;

    toplevel->xdg_surface = xdg_wm_base_get_xdg_surface(shell->xdg_shell, surface->wl_surface);
    xdg_surface_add_listener(toplevel->xdg_surface, &surface_listener, toplevel);
    toplevel->xdg_toplevel = xdg_surface_get_toplevel(toplevel->xdg_surface);
    xdg_toplevel_add_listener(toplevel->xdg_toplevel, &xdg_toplevel_listener, toplevel);

    wl_surface_commit(surface->wl_surface);

    return toplevel;
}

void
w_toplevel_set_default_size(struct w_toplevel *toplevel, int width, int height) {
    toplevel->default_width = width;
    toplevel->default_height = height;
}

void
w_toplevel_set_min_size(struct w_toplevel *toplevel, int width, int height) {
    toplevel->min_width = width;
    toplevel->min_height = height;

    xdg_toplevel_set_min_size(toplevel->xdg_toplevel, width, height);
}

void
w_toplevel_set_max_size(struct w_toplevel *toplevel, int width, int height) {
    toplevel->max_width = width;
    toplevel->max_height = height;

    xdg_toplevel_set_max_size(toplevel->xdg_toplevel, width, height);
}

void
w_toplevel_add_listener(struct w_toplevel *toplevel, struct w_toplevel_listener *listener) {
    toplevel->listener = listener;
}

void
w_toplevel_destroy(struct w_toplevel *toplevel) {
    xdg_toplevel_destroy(toplevel->xdg_toplevel);
    xdg_surface_destroy(toplevel->xdg_surface);

    free(toplevel);
}
