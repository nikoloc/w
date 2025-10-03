#ifndef W_KEYBOARD_H
#define W_KEYBOARD_H

#include <stdbool.h>
#include <wayland-client-protocol.h>
#include <xkbcommon/xkbcommon.h>

#include "ints.h"
#include "w_connection.h"
#include "w_surface.h"

struct w_keyboard_impl {
    void (*key)(void *data, struct w_surface *surface, u32 raw, enum wl_keyboard_key_state state);
};

struct w_keyboard {
    struct wl_keyboard *wl_keyboard;

    int repeat_rate, repeat_delay;

    struct xkb_context *context;
    struct xkb_keymap *keymap;
    struct xkb_state *state;

    struct w_surface *surface;

    struct w_keyboard_impl *impl;
    void *data;
};

struct w_keyboard *
w_keyboard_create(struct w_connection *conn, struct w_keyboard_impl *impl, void *data);

void
w_keyboard_destroy(struct w_keyboard *keyboard);

u32
w_keyboard_get_utf32(struct w_keyboard *keyboard, u32 raw);

void
w_keyboard_get_utf8(struct w_keyboard *keyboard, u32 raw, char buffer[static 8]);

#endif
