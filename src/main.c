#include <assert.h>

#include "llog.h"
#include "w_connection.h"
#include "w_desktop_shell.h"
#include "w_keyboard.h"
#include "w_pointer.h"

static struct w_pointer_impl pointer_impl = {
        .motion = NULL,
        .click = NULL,
        .relative_motion = NULL,
};

static struct w_keyboard_impl keyboard_impl = {
        .key = NULL,
};

static void
handle_resize(void *data, struct w_toplevel *toplevel, int width, int height) {
    static bool first = true;

    if(first) {
        first = false;

        struct w_buffer_pool *pool = data;
        struct w_buffer *buffer = w_buffer_pool_get_buffer(pool, width, height, 1.0f);
        for(int i = 0; i < width; i++) {
            for(int j = 0; j < height; j++) {
                buffer->data[j * width + i] = 0xff0000ff;
            }
        }
        w_surface_set_buffer(toplevel->surface, buffer);
    }
}

static struct w_toplevel_impl toplevel_impl = {
        .resize = handle_resize,
        // .close = handle_close,
};

int
main(void) {
    struct w_connection *conn = w_connection_create(NULL);
    if(conn == NULL) {
        llog(LOG_ERROR, "couldn't connect to a wayland server!");
        goto err;
    }

    struct w_pointer *pointer = w_pointer_create(conn, &pointer_impl, NULL);
    struct w_keyboard *keyboard = w_keyboard_create(conn, &keyboard_impl, NULL);

    struct w_buffer_pool *buffer_pool = w_buffer_pool_create(conn, 4);
    assert(buffer_pool);

    struct w_desktop_shell *desktop_shell = w_desktop_shell_create(conn);
    assert(desktop_shell);

    struct w_surface *surface = w_surface_create(conn);
    w_toplevel_create(desktop_shell, surface, &toplevel_impl, buffer_pool);

    w_connection_listen(conn);

    if(pointer) {
        w_pointer_destroy(pointer);
    }
    if(keyboard) {
        w_keyboard_destroy(keyboard);
    }

    w_desktop_shell_destroy(desktop_shell);
    w_connection_destroy(conn);
err:
    return 0;
}
