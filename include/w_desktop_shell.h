#ifndef W_DESKTOP_SHELL_H
#define W_DESKTOP_SHELL_H

#include <xdg-shell-protocol.h>

#include "w_connection.h"
#include "w_surface.h"

struct w_desktop_shell {
    struct xdg_wm_base *xdg_shell;
};

struct w_toplevel;

struct w_toplevel_impl {
    void (*resize)(void *data, struct w_toplevel *toplevel, int width, int height);
    void (*close)(void *data, struct w_toplevel *toplevel);
};

struct w_toplevel {
    struct w_desktop_shell *shell;

    struct w_toplevel_impl *impl;
    void *data;

    struct w_surface *surface;
    struct xdg_surface *xdg_surface;
    struct xdg_toplevel *xdg_toplevel;

    int pending_width, pending_height, width, height;

    int default_width, default_height;
};

struct w_desktop_shell *
w_desktop_shell_create(struct w_connection *conn);

void
w_desktop_shell_destroy(struct w_desktop_shell *shell);

struct w_toplevel *
w_toplevel_create(struct w_desktop_shell *shell, struct w_surface *surface, struct w_toplevel_impl *impl, void *data);

void
w_toplevel_destroy(struct w_toplevel *toplevel);

#endif
