#ifndef W_KEYBOARD_H
#define W_KEYBOARD_H

#include <stdbool.h>
#include <wayland-client-protocol.h>
#include <xkbcommon/xkbcommon.h>

#include "w_connection.h"
#include "w_surface.h"

struct w_keyboard;

struct w_keyboard_listener {
    void (*enter)(struct w_keyboard *keyboard);
    void (*leave)(struct w_keyboard *keyboard);
    void (*key)(struct w_keyboard *keyboard, struct w_surface *surface, uint32_t raw, enum wl_keyboard_key_state state);
    void (*layout)(struct w_keyboard *keyboard, uint32_t index);
};

struct w_keyboard {
    struct wl_keyboard *wl_keyboard;

    struct w_keyboard_listener *listener;

    int repeat_rate, repeat_delay;
    uint32_t group;

    struct xkb_context *context;
    struct xkb_keymap *keymap;
    struct xkb_state *state;

    struct w_surface *surface;

    // free data field
    void *data;
};

struct w_keyboard *
w_keyboard_create(struct w_connection *conn);

void
w_keyboard_add_listener(struct w_keyboard *keyboard, struct w_keyboard_listener *listener);

void
w_keyboard_destroy(struct w_keyboard *keyboard);

uint32_t
w_keyboard_get_utf32(struct w_keyboard *keyboard, uint32_t raw);

void
w_keyboard_get_utf8(struct w_keyboard *keyboard, uint32_t raw, char buffer[static 8]);

#endif
