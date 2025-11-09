#include "w_keyboard.h"

#include <linux/input-event-codes.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-protocol.h>
#include <xkbcommon/xkbcommon.h>

#include "macros.h"
#include "w_connection.h"

static void
keyboard_handle_keymap(void *data, struct wl_keyboard *wl_keyboard, uint32_t format, int32_t fd, uint32_t size) {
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
    if(!context) {
        goto error_map;
    }

    struct xkb_keymap *keymap =
            xkb_keymap_new_from_string(context, map, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
    if(!keymap) {
        goto error_context;
    }

    struct xkb_state *state = xkb_state_new(keymap);
    if(!state)
        goto error_keymap;

    if(keyboard->state) {
        xkb_state_unref(keyboard->state);
        xkb_keymap_unref(keyboard->keymap);
        xkb_context_unref(keyboard->context);
    }

    keyboard->context = context;
    keyboard->keymap = keymap;
    keyboard->state = state;

    if(keyboard->listener && keyboard->listener->layout) {
        keyboard->listener->layout(keyboard, 0);
    }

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
keyboard_handle_enter(void *data, struct wl_keyboard *wl_keyboard, uint32_t serial, struct wl_surface *surface,
        struct wl_array *keys) {
    unused(wl_keyboard), unused(serial), unused(surface), unused(keys);

    struct w_keyboard *keyboard = data;
    keyboard->surface = wl_surface_get_user_data(surface);

    if(keyboard->listener && keyboard->listener->enter) {
        keyboard->listener->enter(keyboard);
    }
}

static void
keyboard_handle_leave(void *data, struct wl_keyboard *wl_keyboard, uint32_t serial, struct wl_surface *surface) {
    unused(wl_keyboard), unused(serial), unused(surface);

    struct w_keyboard *keyboard = data;
    keyboard->surface = NULL;

    if(keyboard->listener && keyboard->listener->leave) {
        keyboard->listener->leave(keyboard);
    }
}

static void
keyboard_handle_key(void *data, struct wl_keyboard *wl_keyboard, uint32_t serial, uint32_t time, uint32_t key,
        uint32_t state) {
    unused(wl_keyboard), unused(serial), unused(time);

    struct w_keyboard *keyboard = data;

    if(keyboard->listener && keyboard->listener->key) {
        keyboard->listener->key(keyboard, keyboard->surface, key, state);
    }
}

static void
keyboard_handle_modifiers(void *data, struct wl_keyboard *wl_keyboard, uint32_t serial, uint32_t mods_depressed,
        uint32_t mods_latched, uint32_t mods_locked, uint32_t group) {
    unused(wl_keyboard), unused(serial);

    struct w_keyboard *keyboard = data;
    xkb_state_update_mask(keyboard->state, mods_depressed, mods_latched, mods_locked, 0, 0, group);

    if(group != keyboard->group) {
        keyboard->group = group;
        if(keyboard->listener && keyboard->listener->layout) {
            keyboard->listener->layout(keyboard, group);
        }
    }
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
w_keyboard_create(struct w_connection *conn) {
    if(!conn->seat || conn->seat_capabilities & WL_SEAT_CAPABILITY_KEYBOARD) {
        return NULL;
    }

    struct w_keyboard *keyboard = calloc(1, sizeof(*keyboard));
    if(!keyboard) {
        return NULL;
    }

    keyboard->wl_keyboard = wl_seat_get_keyboard(conn->seat);

    wl_keyboard_add_listener(keyboard->wl_keyboard, &keyboard_listener, keyboard);

    return keyboard;
}

void
w_keyboard_add_listener(struct w_keyboard *keyboard, struct w_keyboard_listener *listener) {
    keyboard->listener = listener;
}

void
w_keyboard_destroy(struct w_keyboard *keyboard) {
    if(keyboard->state) {
        xkb_state_unref(keyboard->state);
        xkb_keymap_unref(keyboard->keymap);
        xkb_context_unref(keyboard->context);
    }

    wl_keyboard_destroy(keyboard->wl_keyboard);
    free(keyboard);
}

uint32_t
w_keyboard_get_utf32(struct w_keyboard *keyboard, uint32_t raw) {
    uint32_t keycode = raw + 8;
    return xkb_state_key_get_utf32(keyboard->state, keycode);
}

void
w_keyboard_get_utf8(struct w_keyboard *keyboard, uint32_t raw, char buffer[static 8]) {
    uint32_t keycode = raw + 8;
    xkb_state_key_get_utf8(keyboard->state, keycode, buffer, 8);
}
