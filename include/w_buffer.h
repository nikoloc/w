#ifndef W_BUFFER_H
#define W_BUFFER_H

#include <wayland-client-protocol.h>

#include "w_connection.h"

struct w_buffer {
    struct wl_buffer *wl_buffer;

    uint32_t *data;
    bool busy;
};

struct w_buffer_pool {
    struct w_connection *conn;
    struct wl_shm_pool *wl_shm_pool;

    int fd;
    int width, height;

    int count;
    struct w_buffer *buffers;
};

struct w_buffer_pool *
w_buffer_pool_create(struct w_connection *conn, int width, int height, int count);

void
w_buffer_pool_destroy(struct w_buffer_pool *pool);

struct w_buffer *
w_buffer_pool_get_buffer(struct w_buffer_pool *pool);

#endif
