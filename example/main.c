#include <assert.h>
#include <linux/input-event-codes.h>

#include "macros.h"
#include "w_connection.h"
#include "w_desktop_shell.h"
#include "w_keyboard.h"
#include "w_output.h"
#include "w_pointer.h"

static const uint32_t colors[] = {0xffff0000, 0xff00ff00, 0xff0000ff};

struct app {
    struct w_connection *conn;
    struct w_buffer_pool *buffer_pool;

    struct w_pointer *pointer;
    struct w_keyboard *keyboard;

    bool initial;
    struct w_toplevel *toplevel;

    int color_index;
} app;

static void
draw(void) {
    printf("frame\n");

    int width = app.toplevel->current.width;
    int height = app.toplevel->current.height;

    if(!app.buffer_pool) {
        app.buffer_pool = w_buffer_pool_create(app.conn, width, height, 3);
    } else if(width != app.buffer_pool->width || height != app.buffer_pool->height) {
        w_buffer_pool_destroy(app.buffer_pool);
        app.buffer_pool = w_buffer_pool_create(app.conn, width, height, 3);
    }

    struct w_buffer *buffer = w_buffer_pool_get_buffer(app.buffer_pool);
    if(!buffer) {
        return;
    }
    for(int i = 0; i < width; i++) {
        for(int j = 0; j < height; j++) {
            buffer->data[j * width + i] = colors[app.color_index];
        }
    }

    w_surface_set_buffer(app.toplevel->surface, buffer);
    w_surface_commit(app.toplevel->surface);
}

static void
pointer_handle_enter(struct w_pointer *pointer, struct w_surface *surface, float x, float y) {
    unused(surface), unused(x), unused(y);

    // you can check if there are server cursors by calling `w_pointer_has_server_cursors()`
    w_pointer_set_server_cursor(pointer, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_CROSSHAIR);
}

static void
pointer_handle_leave(struct w_pointer *pointer, struct w_surface *surface) {
    unused(pointer), unused(surface);

    printf("pointer: leave\n");
}

static void
pointer_handle_motion(struct w_pointer *pointer, struct w_surface *surface, float x, float y) {
    unused(pointer), unused(surface);

    printf("pointer: motion %f, %f\n", x, y);
}

static void
pointer_handle_click(struct w_pointer *pointer, struct w_surface *surface, float x, float y, uint32_t button,
        enum wl_pointer_button_state state) {
    unused(pointer), unused(surface), unused(x), unused(y);

    printf("pointer: click %u, %u\n", button, state);
}

static void
pointer_handle_relative_motion(struct w_pointer *pointer, struct w_surface *surface, float dx, float dy,
        float dx_unaccel, float dy_unaccel) {
    unused(pointer), unused(surface);

    printf("pointer: relative motion %f, %f, %f, %f\n", dx, dy, dx_unaccel, dy_unaccel);
}

static void
pointer_handle_axis(struct w_pointer *pointer, float axis_x, float axis_y) {
    unused(pointer);

    printf("pointer: axis %f %f\n", axis_x, axis_y);
}

static struct w_pointer_listener pointer_listener = {
        .enter = pointer_handle_enter,
        .leave = pointer_handle_leave,
        .motion = pointer_handle_motion,
        .click = pointer_handle_click,
        .relative_motion = pointer_handle_relative_motion,
        .axis = pointer_handle_axis,
};

void
keyboard_handle_key(struct w_keyboard *keyboard, struct w_surface *surface, uint32_t raw,
        enum wl_keyboard_key_state state) {
    unused(keyboard), unused(surface);

    if(state == WL_KEYBOARD_KEY_STATE_PRESSED) {
        return;
    }

    if(raw == KEY_L) {
        if(app.pointer->lock) {
            w_pointer_unlock(app.pointer);
            w_pointer_set_server_cursor(app.pointer, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_CROSSHAIR);
        } else {
            w_pointer_lock(app.pointer, app.toplevel->current.width / 2, app.toplevel->current.height / 2);
            w_pointer_hide_cursor(app.pointer);
        }
    } else if(raw == KEY_C) {
        app.color_index++;
        app.color_index %= 3;
        draw();
    }
}

void
keyboard_handle_enter(struct w_keyboard *keyboard) {
    unused(keyboard);

    printf("keyboard: enter\n");
}

void
keyboard_handle_leave(struct w_keyboard *keyboard) {
    unused(keyboard);

    printf("keyboard: leave\n");
}

void
keyboard_handle_layout(struct w_keyboard *keyboard, uint32_t index) {
    unused(keyboard);

    printf("keyboard: layout %s\n", xkb_keymap_layout_get_name(keyboard->keymap, index));
}

static struct w_keyboard_listener keyboard_listener = {
        .enter = keyboard_handle_enter,
        .leave = keyboard_handle_leave,
        .layout = keyboard_handle_layout,
        .key = keyboard_handle_key,
};

static void
toplevel_handle_frame(struct w_surface *surface, float dt) {
    unused(surface), unused(dt);

    draw();
}

static void
toplevel_handle_configure(struct w_toplevel *toplevel) {
    unused(toplevel);

    printf("toplevel: configure\n");

    if(app.initial) {
        app.initial = false;
        draw();
    } else {
        w_surface_request_frame(app.toplevel->surface, toplevel_handle_frame);
    }
}

static void
toplevel_handle_close(struct w_toplevel *toplevel) {
    unused(toplevel);

    printf("toplevel: close\n");
    w_connection_close(app.conn);
}

static struct w_toplevel_listener toplevel_listener = {
        .configure = toplevel_handle_configure,
        .close = toplevel_handle_close,
};

static void
output_handle_update(struct w_output *output) {
    printf("output: update %s %d %d %d\n", output->current.name, output->current.width, output->current.height,
            output->current.refresh);
}

static void
output_handle_destroy(struct w_output *output) {
    unused(output);

    printf("output: destroy\n");
}

static struct w_output_listener output_listener = {
        .update = output_handle_update,
        .destroy = output_handle_destroy,
};

static void
handle_output(struct w_output_manager *manager, struct w_output *output) {
    unused(manager);

    w_output_add_listener(output, &output_listener);

    printf("output_manager: new_output\n");
}

static struct w_output_manager_listener output_manager_listener = {
        .new_output = handle_output,
};

int
main(void) {
    app.conn = w_connection_create(NULL);
    if(app.conn == NULL) {
        printf("couldn't connect to a wayland server!\n");
        return 1;
    }

    app.pointer = w_pointer_create(app.conn);
    w_pointer_add_listener(app.pointer, &pointer_listener);

    app.keyboard = w_keyboard_create(app.conn);
    w_keyboard_add_listener(app.keyboard, &keyboard_listener);

    struct w_desktop_shell *desktop_shell = w_desktop_shell_create(app.conn);
    assert(desktop_shell);

    struct w_surface *surface = w_surface_create(app.conn);

    app.initial = true;
    app.toplevel = w_toplevel_create(desktop_shell, surface);
    w_toplevel_add_listener(app.toplevel, &toplevel_listener);

    w_toplevel_set_default_size(app.toplevel, 1024, 576);
    w_toplevel_set_min_size(app.toplevel, 1024, 576);
    w_toplevel_set_max_size(app.toplevel, 1024, 576);

    struct w_output_manager *output_manager = w_output_manager_create(app.conn);
    w_output_manager_add_listener(output_manager, &output_manager_listener);

    w_connection_listen(app.conn);

    if(app.pointer) {
        w_pointer_destroy(app.pointer);
    }
    if(app.keyboard) {
        w_keyboard_destroy(app.keyboard);
    }
    if(app.buffer_pool) {
        w_buffer_pool_destroy(app.buffer_pool);
    }
    w_toplevel_destroy(app.toplevel);
    w_surface_destroy(surface);
    w_desktop_shell_destroy(desktop_shell);
    w_output_manager_destroy(output_manager);
    w_connection_destroy(app.conn);

    return 0;
}
