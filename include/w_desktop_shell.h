#ifndef W_DESKTOP_SHELL_H
#define W_DESKTOP_SHELL_H

#include "w_connection.h"
#include "w_surface.h"
#include "xdg_shell_protocol.h"

struct w_desktop_shell {
    struct xdg_wm_base *xdg_shell;
};

struct w_toplevel;

struct w_toplevel_listener {
    void (*configure)(struct w_toplevel *toplevel);
    void (*close)(struct w_toplevel *toplevel);
};

struct w_toplevel_state {
    int width, height;
    int bounds_width, bounds_height;

    bool is_maximized, is_fullscreen, is_resizing, is_activated, is_tiled_left, is_tiled_right, is_tiled_bottom,
            is_tiled_top, is_suspended, is_constrained_left, is_constrained_right, is_constrained_bottom,
            is_constrained_top;
    bool can_have_window_menu, can_be_maximized, can_be_fullscreened, can_be_minimized;
};

struct w_toplevel {
    struct w_desktop_shell *shell;

    struct w_toplevel_listener *listener;

    struct w_surface *surface;
    struct xdg_surface *xdg_surface;
    struct xdg_toplevel *xdg_toplevel;

    int default_width, default_height;
    int min_width, min_height, max_width, max_height;
    struct w_toplevel_state current, pending;

    // you are free to keep whatever you want in this field
    void *data;
};

struct w_desktop_shell *
w_desktop_shell_create(struct w_connection *conn);

void
w_desktop_shell_destroy(struct w_desktop_shell *shell);

struct w_toplevel *
w_toplevel_create(struct w_desktop_shell *shell, struct w_surface *surface);

void
w_toplevel_set_default_size(struct w_toplevel *toplevel, int width, int height);

void
w_toplevel_set_min_size(struct w_toplevel *toplevel, int width, int height);

void
w_toplevel_set_max_size(struct w_toplevel *toplevel, int width, int height);

void
w_toplevel_add_listener(struct w_toplevel *toplevel, struct w_toplevel_listener *listener);

void
w_toplevel_destroy(struct w_toplevel *toplevel);

#endif
