#include "w_keyboard.h"

#include <linux/input-event-codes.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-protocol.h>
#include <xkbcommon/xkbcommon.h>

#include "alloc.h"
#include "ints.h"
#include "macros.h"
#include "w_connection.h"

static void
keyboard_handle_keymap(void *data, struct wl_keyboard *wl_keyboard, u32 format, i32 fd, u32 size) {
    unused(wl_keyboard);

    struct w_keyboard *keyboard = data;

    if(format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1) {
        goto error_fd;
    }

    char *map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if(map == MAP_FAILED) {
        goto error_fd;
    }

    struct xkb_context *context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    if(context == NULL) {
        goto error_map;
    }

    struct xkb_keymap *keymap =
            xkb_keymap_new_from_string(context, map, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
    if(keymap == NULL) {
        goto error_context;
    }

    struct xkb_state *state = xkb_state_new(keymap);
    if(state == NULL)
        goto error_keymap;

    if(keyboard->state != NULL) {
        xkb_state_unref(keyboard->state);
        xkb_keymap_unref(keyboard->keymap);
        xkb_context_unref(keyboard->context);
    }

    keyboard->context = context;
    keyboard->keymap = keymap;
    keyboard->state = state;

    munmap(map, size);
    close(fd);
    return;

error_keymap:
    xkb_keymap_unref(keymap);
error_context:
    xkb_context_unref(context);
error_map:
    munmap(map, size);
error_fd:
    close(fd);
}

static void
keyboard_handle_enter(void *data, struct wl_keyboard *wl_keyboard, u32 serial, struct wl_surface *surface,
        struct wl_array *keys) {
    unused(wl_keyboard), unused(serial), unused(surface), unused(keys);

    struct w_keyboard *keyboard = data;
    keyboard->surface = wl_surface_get_user_data(surface);
}

static void
keyboard_handle_leave(void *data, struct wl_keyboard *wl_keyboard, u32 serial, struct wl_surface *surface) {
    unused(wl_keyboard), unused(serial), unused(surface);

    struct w_keyboard *keyboard = data;
    keyboard->surface = NULL;
}

static void
keyboard_handle_key(void *data, struct wl_keyboard *wl_keyboard, u32 serial, u32 time, u32 key, u32 state) {
    unused(wl_keyboard), unused(serial), unused(time);

    struct w_keyboard *keyboard = data;

    if(keyboard->impl->key != NULL) {
        keyboard->impl->key(keyboard->data, keyboard->surface, key, state);
    }
}

static void
keyboard_handle_modifiers(void *data, struct wl_keyboard *wl_keyboard, u32 serial, u32 mods_depressed, u32 mods_latched,
        u32 mods_locked, u32 group) {
    unused(wl_keyboard), unused(serial);

    struct w_keyboard *keyboard = data;
    xkb_state_update_mask(keyboard->state, mods_depressed, mods_latched, mods_locked, 0, 0, group);
}

static void
keyboard_handle_repeat_info(void *data, struct wl_keyboard *wl_keyboard, int rate, int delay) {
    unused(wl_keyboard);

    struct w_keyboard *keyboard = data;
    keyboard->repeat_rate = rate;
    keyboard->repeat_delay = delay;
}

static const struct wl_keyboard_listener keyboard_listener = {
        .keymap = keyboard_handle_keymap,
        .enter = keyboard_handle_enter,
        .leave = keyboard_handle_leave,
        .key = keyboard_handle_key,
        .modifiers = keyboard_handle_modifiers,
        .repeat_info = keyboard_handle_repeat_info,
};

struct w_keyboard *
w_keyboard_create(struct w_connection *conn, struct w_keyboard_impl *impl, void *data) {
    struct w_interface *interface = w_connection_get_interface(conn, "wl_keyboard");
    if(interface == NULL) {
        return NULL;
    }

    struct w_keyboard *keyboard = alloc(sizeof(*keyboard));
    keyboard->wl_keyboard =
            wl_registry_bind(conn->wl_registry, interface->name, &wl_keyboard_interface, interface->version);
    keyboard->impl = impl;
    keyboard->data = data;

    wl_keyboard_add_listener(keyboard->wl_keyboard, &keyboard_listener, keyboard);

    return keyboard;
}

void
w_keyboard_destroy(struct w_keyboard *keyboard) {
    if(keyboard->state != NULL) {
        xkb_state_unref(keyboard->state);
        xkb_keymap_unref(keyboard->keymap);
        xkb_context_unref(keyboard->context);
    }

    wl_keyboard_destroy(keyboard->wl_keyboard);
    free(keyboard);
}

u32
w_keyboard_get_utf32(struct w_keyboard *keyboard, u32 raw) {
    u32 keycode = raw + 8;
    return xkb_state_key_get_utf32(keyboard->state, keycode);
}

void
w_keyboard_get_utf8(struct w_keyboard *keyboard, u32 raw, char buffer[static 8]) {
    u32 keycode = raw + 8;
    xkb_state_key_get_utf8(keyboard->state, keycode, buffer, 8);
}
